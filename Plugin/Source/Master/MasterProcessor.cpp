#include "../../../spatcore/control/osc/HostLookup.h"     // first

#include <thread>
#if ! defined (_WIN32)
 #include <dlfcn.h>
#endif

#include "MasterProcessor.h"
#include "MasterEditor.h"

namespace wfs::plugin
{
    juce::String MasterProcessor::getBuildStamp()
    {
        return juce::String (__DATE__) + " " + juce::String (__TIME__);
    }
    const std::vector<juce::String>& MasterProcessor::sharedNonPositionPaths()
    {
        static const std::vector<juce::String> paths = {
            "/wfs/input/attenuation",
            "/wfs/input/attenuationLaw",
            "/wfs/input/distanceAttenuation",
            "/wfs/input/distanceRatio",
            "/wfs/input/commonAtten",
            "/wfs/input/directivity",
            "/wfs/input/rotation",
            "/wfs/input/tilt",
            "/wfs/input/HFshelf",
            "/wfs/input/LFOactive",
            // Stereo image. Subscribed for every channel, mono included: the nodes
            // exist on both (the app publishes its whole input address map per
            // channel) and it is the Track, not the subscription, that decides
            // whether they apply. Width is METRES (0-50, default 4) since the app
            // dropped the old 0-100% law; axis is degrees, -179..180.
            "/wfs/input/stereoWidth",
            "/wfs/input/stereoAxisOffset"
        };
        return paths;
    }

    const std::vector<juce::String>& MasterProcessor::positionPathsFor (const juce::String& variantTag)
    {
        // All native variants exchange positions with the app in Cartesian
        // X/Y/Z — the app's OSC router only accepts those, and its OSCQuery
        // tree only publishes those. Tracks convert to/from their native
        // coordinate system locally before/after sending.
        static const std::vector<juce::String> none;
        static const std::vector<juce::String> nativeXYZ = {
            "/wfs/input/positionX",
            "/wfs/input/positionY",
            "/wfs/input/positionZ"
        };
        // An ADM Track has its position as ADM. The metres are heard for it too,
        // to know that the source has moved in the app: what the Track sent last
        // is then no longer a repeat.
        if (variantTag == "cartesian"
            || variantTag == "cylindrical"
            || variantTag == "spherical"
            || variantTag.startsWith ("adm-"))
            return nativeXYZ;
        return none;
    }

    void MasterProcessor::dispatchOutEvent (const OutEvent& evt)
    {
        if (evt.isThreeFloat)
        {
            {
                std::lock_guard<std::mutex> sl (lock);
                lastSent[evt.path] = { juce::Time::getMillisecondCounter(), evt.v1 };
            }
            rateLimiter.postTriple (evt.path, evt.channelId, evt.v1, evt.v2, evt.v3, 0.0001f);
        }
        else
        {
            if (evt.path.startsWith ("/wfs/input/"))
            {
                const auto fullPath = "/wfs/input/" + juce::String (evt.channelId)
                                      + evt.path.fromFirstOccurrenceOf ("/wfs/input", false, false);
                std::lock_guard<std::mutex> sl (lock);
                lastSent[fullPath] = { juce::Time::getMillisecondCounter(), evt.v1 };
            }

            const auto epsilon = 0.0001f;
            rateLimiter.post (evt.path, evt.channelId, evt.v1, epsilon);
        }
    }

    void MasterProcessor::bridgeOutboundCallback (void* user, const char* oscPath, int channelId, double value)
    {
        if (user == nullptr)
            return;
        auto* self = static_cast<MasterProcessor*> (user);
        if (! self->isSending())
            return;
        const auto path = juce::String::fromUTF8 (oscPath);

        std::vector<OutEvent> events;
        events.reserve (4);
        self->translator.translate1f (path, channelId, static_cast<float> (value), events);
        for (const auto& e : events)
            self->dispatchOutEvent (e);
    }

    void MasterProcessor::bridgeOutbound3fCallback (void* user, const char* oscPath,
                                                    double v1, double v2, double v3)
    {
        if (user == nullptr)
            return;
        auto* self = static_cast<MasterProcessor*> (user);
        if (! self->isSending())
            return;

        std::vector<OutEvent> events;
        events.reserve (2);
        self->translator.translate3f (juce::String::fromUTF8 (oscPath),
                                      static_cast<float> (v1),
                                      static_cast<float> (v2),
                                      static_cast<float> (v3),
                                      events);
        for (const auto& e : events)
            self->dispatchOutEvent (e);
    }

    void MasterProcessor::bridgeLifecycleCallback (void* user, int inputId,
                                                   const char* variantTag, int isRegister)
    {
        if (user == nullptr)
            return;
        auto* self = static_cast<MasterProcessor*> (user);
        const juce::String tag = variantTag != nullptr ? juce::String::fromUTF8 (variantTag) : juce::String();
        if (isRegister)
            self->onTrackRegistered (inputId, tag);
        else
            self->onTrackUnregistered (inputId);
    }

    juce::AudioProcessorValueTreeState::ParameterLayout MasterProcessor::buildLayout()
    {
        using namespace juce;
        AudioProcessorValueTreeState::ParameterLayout layout;
        layout.add (std::make_unique<AudioParameterBool> ("enabled", "Enabled", true));
        return layout;
    }

    MasterProcessor::MasterProcessor()
        : AudioProcessor (BusesProperties()
                              .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                              .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
          state (*this, nullptr, "MasterState", buildLayout())
    {
        admReceiver.onMessage = [this] (const juce::OSCMessage& message) { dispatchAdmInbound (message); };
        enabled = state.getRawParameterValue ("enabled");
        state.addParameterListener ("enabled", this);
        rateLimiter.setSendFunction ([this] (const juce::String& path, int chan, float value)
        {
            if (isSending())        // a value may have been waiting for its turn
            {
                transport.sendFloat (path, chan, value);
                if (backupTransport.isConnected())
                    backupTransport.sendFloat (path, chan, value);
            }
        });
        rateLimiter.setSendTripleFunction ([this] (const juce::String& path, int chan, float v1, float v2, float v3)
        {
            if (isSending())
            {
                transport.sendFloats3 (path, chan, v1, v2, v3);
                if (backupTransport.isConnected())
                    backupTransport.sendFloats3 (path, chan, v1, v2, v3);
            }
        });
        query.setOscCallback ([this] (const juce::String& path, float value)
        {
            onQueryOscPush (path, value);
        });
        query.setConnectionCallback ([this] (bool open) { onQueryConnectionChanged (open); });
        query.setStructureCallback ([this] (const juce::String& containerPath)
        {
            onQueryStructureChanged (containerPath);
        });
    }

    MasterProcessor::~MasterProcessor()
    {
        // See ~TrackProcessor: without a releaseResources call (LV2) the bridge
        // kept this Master registered, Tracks kept calling it, and no new
        // Master could register until the host restarted.
        MasterProcessor::releaseResources();
        state.removeParameterListener ("enabled", this);

        disconnectFromApp();
        // disconnectFromApp has joined the worker, which holds a reference to
        // *this and must be gone before any member dies.
        jassert (! inventoryWorker.isThreadRunning());
        jassert (! pairWatcher.isThreadRunning());
    }

    void MasterProcessor::parameterChanged (const juce::String&, float newValue)
    {
        // The app did not get what the Tracks did meanwhile, so nothing they
        // send now is a repeat. Nothing is sent for it: the rig stays where it
        // is until something moves.
        if (newValue >= 0.5f)
            rateLimiter.forgetSentValues();
    }

    MasterProcessor::ConnectionSettings MasterProcessor::getConnectionSettings() const
    {
        const juce::ScopedLock sl (connectionLock);
        return connection;
    }

    void MasterProcessor::setConnectionSettings (const ConnectionSettings& settings)
    {
        const juce::ScopedLock sl (connectionLock);
        connection = settings;
    }

    void MasterProcessor::prepareToPlay (double, int)
    {
        auto& loader = BridgeLoader::getInstance();
        if (loader.ensureLoaded() && bridgeHandle == nullptr)
        {
            bridgeHandle = loader.masterRegister (this,
                                                  &bridgeOutboundCallback,
                                                  &bridgeLifecycleCallback);
            if (bridgeHandle != nullptr && loader.masterSetOutbound3f != nullptr)
                loader.masterSetOutbound3f (bridgeHandle, &bridgeOutbound3fCallback);

            // The Tracks already there registered during that call, before there
            // was a handle to answer them through, and heard nothing while the
            // Master was released.
            requestCurrentValues();
        }
    }

    void MasterProcessor::releaseResources()
    {
        auto& loader = BridgeLoader::getInstance();
        if (bridgeHandle != nullptr && loader.isLoaded())
            loader.masterUnregister (bridgeHandle);
        bridgeHandle = nullptr;
    }

    bool MasterProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
    {
        const auto& in  = layouts.getMainInputChannelSet();
        const auto& out = layouts.getMainOutputChannelSet();
        if (in != out) return false;
        if (in == juce::AudioChannelSet::disabled()) return false;
        return in == juce::AudioChannelSet::mono()
            || in == juce::AudioChannelSet::stereo();
    }

    void MasterProcessor::processBlock (juce::AudioBuffer<float>& /*buffer*/, juce::MidiBuffer&)
    {
        // Stereo audio passes through unchanged — Master has no DSP.
    }

    juce::AudioProcessorEditor* MasterProcessor::createEditor()
    {
        return new MasterEditor (*this);
    }

    void MasterProcessor::getStateInformation (juce::MemoryBlock& destData)
    {
        auto root = state.copyState();
        // Strip any prior profile child so we don't accumulate duplicates.
        root.removeChild (root.getChildWithName ("TargetProfileState"), nullptr);
        root.appendChild (profileRegistry.toState(), nullptr);

        root.removeChild (root.getChildWithName ("Connection"), nullptr);
        const auto where = getConnectionSettings();
        root.appendChild (juce::ValueTree ("Connection", { { "host", where.host },
                                                           { "oscPort", where.oscPort },
                                                           { "httpPort", where.httpPort },
                                                           { "admRxPort", where.admRxPort },
                                                           { "backupHost", where.backupHost } }), nullptr);
        if (auto xml = root.createXml())
            copyXmlToBinary (*xml, destData);
    }

    void MasterProcessor::setStateInformation (const void* data, int sizeInBytes)
    {
        if (auto xml = getXmlFromBinary (data, sizeInBytes))
        {
            auto restored = juce::ValueTree::fromXml (*xml);
            const auto profileNode = restored.getChildWithName ("TargetProfileState");
            if (profileNode.isValid())
            {
                profileRegistry.fromState (profileNode);
                restored.removeChild (profileNode, nullptr);
            }

            // Projects saved before 0.0.12 have none, and connect to the defaults
            const auto node = restored.getChildWithName ("Connection");
            ConnectionSettings where;
            where.host      = node.getProperty ("host", where.host).toString();
            where.oscPort   = node.getProperty ("oscPort", where.oscPort);
            where.httpPort  = node.getProperty ("httpPort", where.httpPort);
            where.admRxPort = node.getProperty ("admRxPort", where.admRxPort);
            where.backupHost = node.getProperty ("backupHost", where.backupHost).toString();
            setConnectionSettings (where);
            ++connectionRevision;
            restored.removeChild (node, nullptr);

            state.replaceState (restored);
        }
    }

    bool MasterProcessor::connectToApp (const juce::String& host, int udpPort, int httpPort, int admRxPort,
                                        const juce::String& backupHost)
    {
        // (it borrows the main one's socket: gone before that one is made anew)
        backupTransport.disconnect();

        // A name can be known only while the computer that has it is on (.local):
        // with a backup to go on with, that is no reason not to connect
        const bool mainFound = transport.connect (host, udpPort);
        if (! mainFound && (backupHost.trim().isEmpty() || ! transport.open()))
        {
            diagLog.add ("Cannot send to " + host + ":" + juce::String (udpPort) + " - is the host name right?");
            return false;
        }

        // The backup processor of a pair: the same moves, to it too. With the
        // main's ports unless it is written "host:oscPort:httpPort". One that
        // cannot be had is said, and the main alone is used.
        feedbackFrom.store (0);
        destinations[0] = { transport.getAddress(), httpPort, spatcore::control::osc::HostLookup::isAddress (host.trim()) ? juce::String() : host.trim(), udpPort };
        destinations[1] = {};
        if (backupHost.trim().isNotEmpty())
        {
            const auto parts = juce::StringArray::fromTokens (backupHost.trim(), ":", "");
            const auto portOr = [&parts] (int index, int otherwise)
            {
                const int port = parts.size() > index ? parts[index].getIntValue() : 0;
                return port > 0 && port <= 65535 ? port : otherwise;
            };
            const int backupUdp = portOr (1, udpPort), backupHttp = portOr (2, httpPort);

            // From the port the main's moves leave from: whichever of the two
            // reports them back knows them for this plugin's own
            const bool reachable = parts[0].isNotEmpty() && parts.size() <= 3
                                   && backupTransport.connectSharing (transport, parts[0], backupUdp);

            if (reachable && mainFound && backupTransport.getAddress() == transport.getAddress() && backupUdp == udpPort)
            {
                backupTransport.disconnect();
                diagLog.add ("The backup host is the main one: it is used once");
            }
            else if (reachable)
            {
                destinations[1] = { backupTransport.getAddress(), backupHttp, spatcore::control::osc::HostLookup::isAddress (parts[0]) ? juce::String() : parts[0], backupUdp };
                diagLog.add ("Backup processor at " + parts[0] + ":" + juce::String (backupUdp)
                             + (mainFound ? juce::String (": every move goes to both")
                                          : ": every move goes to it alone. Nobody knows the main one, \"" + host.trim()
                                                + "\", just now: it gets them too once its name is found"));
            }
            else
            {
                const bool isAName = parts[0].isNotEmpty() && parts.size() <= 3;
                if (isAName)
                    destinations[1] = { {}, backupHttp, parts[0], backupUdp };
                diagLog.add ("Cannot send to the backup processor at \"" + backupHost.trim()
                             + "\" - a name or an IPv4 address is expected. The main one alone is used"
                             + (isAName ? " until that name is found." : "."));
            }
        }

        if (! mainFound && ! backupTransport.isConnected())
        {
            transport.disconnect();
            diagLog.add ("Cannot send to " + host + ":" + juce::String (udpPort) + " - is the host name right?");
            return false;
        }

        rateLimiter.forgetSentValues();

        const auto held = profileRegistry.snapshot();
        const auto& profile = *held;
        const bool wantOscQuery = (profile.flow == ProfileFlow::Bidirectional);
        const bool wantAdmRx    = (profile.flow == ProfileFlow::Bidirectional)
                                || (profile.flow == ProfileFlow::SendOnly && profile.admEchoEnabled);

        if (wantOscQuery)
        {
            query.setOscSourcePort (transport.getSourcePort());
            // At the address the moves leave for: the app knows them by it, and by
            // name this one could go to another (IPv6), and hear its moves again
            if (! mainFound || ! query.connect (transport.getAddress(), httpPort))
            {
                // The main does not answer: with a backup that does, this is a
                // project opened after a takeover, and the backup is the one
                // to listen to
                bool onBackup = false;
                if (backupTransport.isConnected())
                    onBackup = query.connect (destinations[1].address, destinations[1].httpPort);

                if (! onBackup)
                {
                    backupTransport.disconnect();
                    transport.disconnect();
                    return false;
                }

                feedbackFrom.store (1);
                diagLog.add ("The main processor does not answer: values are taken from the backup");
            }

            // Seed the inventory now. connect() has already proved HTTP works
            // (it fetched HOST_INFO over it), and fetchNamespace is HTTP too, so
            // this does not have to wait for the WebSocket to finish opening.
            // Thereafter PATH_CHANGED keeps it current, via the worker.
            inventoryWorker.startThread();
            inventoryWorker.trigger();
        }
        else
        {
            diagLog.add ("Open-loop profile (" + profile.displayName
                         + ") - skipping OSCQuery handshake");
        }

        // ADM-OSC isn't exposed over OSCQuery, so we need a dedicated UDP
        // receiver for inbound /adm/obj/N/... messages from the app. For
        // SendOnly profiles this is opt-in via TargetProfile::admEchoEnabled.
        if (wantAdmRx && admRxPort > 0)
        {
            if (admReceiverOpen)
            {
                admReceiver.disconnect();
                admReceiverOpen = false;
            }
            if (admReceiver.connect (admRxPort))
            {
                admReceiverOpen = true;
                diagLog.add ("ADM-OSC listening on port " + juce::String (admRxPort));
            }
            else
            {
                diagLog.add ("ADM-OSC bind FAILED on port " + juce::String (admRxPort));
            }
        }

        // Re-subscribe for any Tracks that registered before we connected.
        // The lifecycle callback fired at bridge-register time recorded their
        // variant tags; push the subscriptions now that WebSocket is up.
        if (wantOscQuery)
        {
            std::map<int, juce::String> knownTracks;
            {
                std::lock_guard<std::mutex> sl (lock);
                knownTracks = subscribedInputs;
                subscribedInputs.clear();
            }
            for (auto& [inputId, tag] : knownTracks)
                subscribeInput (inputId, tag);
        }

        // Two processors: which one sends is asked of both from now on. One that
        // was given by name is looked for when nobody knew it, or when it does
        // not answer: it may have another address by now
        watchesFeedback.store (wantOscQuery);
        lastLookupMs = juce::Time::getMillisecondCounter();
        if ((wantOscQuery && backupTransport.isConnected())
            || destinations[0].name.isNotEmpty() || destinations[1].name.isNotEmpty())
        {
            pairWatcher.cancel.store (false);
            pairWatcher.startThread();
        }
        return true;
    }

    bool MasterProcessor::answers (int which, juce::var* sending)
    {
        const auto& where = destinations[which];
        if (where.address.isEmpty())
            return false;

        juce::var value;
        bool answered = false;
        if (OscQueryClient::fetchValueFrom (where.address, where.httpPort, "/wfs/pair/sending", value, 500, 1000,
                                            &pairWatcher.cancel, &answered))
        {
            if (sending != nullptr)
                *sending = value;
            return true;
        }
        return answered && ! pairWatcher.cancel.load();
    }

    bool MasterProcessor::sendsAt (int which)
    {
        // 1: it sends. 0: it holds. No such node: a processor that is not
        // half of a pair, or an older WFS-DIY, which sends. No answer: it is
        // not there. No answer in time is not "no such node": a processor that
        // is busy for a second has not become one with no role.
        juce::var sending;
        return answers (which, &sending) && (sending.isVoid() || static_cast<int> (sending) != 0);
    }

    void MasterProcessor::resubscribeAll()
    {
        // A copy, and the list left as it is: a Track that leaves or changes
        // its variant meanwhile must find itself in it
        std::map<int, juce::String> knownTracks;
        {
            std::lock_guard<std::mutex> sl (lock);
            knownTracks = subscribedInputs;
            lastHeard.clear();
            lastSent.clear();
        }
        for (auto& [inputId, tag] : knownTracks)
        {
            {
                std::lock_guard<std::mutex> sl (lock);
                const auto still = subscribedInputs.find (inputId);
                if (still == subscribedInputs.end() || still->second != tag)
                    continue;       // gone, or another variant by now: its own call sees to it
            }
            subscribeInput (inputId, tag);
        }
    }

    void MasterProcessor::moveFeedbackTo (int which)
    {
        diagLog.add (juce::String ("The ") + (which == 1 ? "backup" : "main")
                     + " processor is the one that sends now: values are taken from it");

        if (pairWatcher.cancel.load())
            return;     // the plugin is disconnecting: nothing is connected again

        // A fetch in flight is for the other one: it fails, and is tried again
        // on the new connection
        query.cancelRequests();
        query.setOscSourcePort (transport.getSourcePort());

        const bool connected = query.connect (destinations[which].address, destinations[which].httpPort);

        // connect() lets requests through again: not if the plugin began to
        // disconnect meanwhile, which would then wait for them
        if (pairWatcher.cancel.load())
        {
            query.cancelRequests();
            return;
        }

        if (! connected)
        {
            diagLog.add ("...but it does not take the connection; tried again in a moment");
            return;
        }

        feedbackFrom.store (which);
        rateLimiter.forgetSentValues();
        resubscribeAll();
        inventoryWorker.trigger();
    }

    /** HostLookup::addressesOf, given up when `cancel` is set. The lookup itself
        cannot be stopped and may take many seconds, for which the DAW would
        stand still while a project is closed: it is on a thread left behind, and
        the plugin's code stays loaded for as long as that thread runs. */
    static juce::StringArray addressesUnlessCancelled (const juce::String& host, const std::atomic<bool>& cancel)
    {
        using namespace spatcore::control::osc;

       #if ! JUCE_WINDOWS     // there the C runtime holds the module of each thread it starts
        static const bool codeStays = []
        {
            Dl_info info {};
            return dladdr (reinterpret_cast<const void*> (&addressesUnlessCancelled), &info) != 0 && info.dli_fname != nullptr
                   && dlopen (info.dli_fname, RTLD_NOW | RTLD_NOLOAD | RTLD_NODELETE) != nullptr;
        }();
        if (! codeStays)
            return HostLookup::addressesOf (host);
       #endif

        struct Lookup { juce::StringArray addresses; std::atomic<bool> done { false }; };
        const auto lookup = std::make_shared<Lookup>();
        std::thread ([lookup, name = host.toStdString()]
        {
            lookup->addresses = HostLookup::addressesOf (juce::String::fromUTF8 (name.c_str()));
            lookup->done = true;
        }).detach();

        while (! lookup->done)
        {
            if (cancel.load())
                return {};
            juce::Thread::sleep (20);
        }
        return lookup->addresses;
    }

    void MasterProcessor::lookUpNames()
    {
        // Now and then: a lookup nobody answers can take seconds
        const auto now = juce::Time::getMillisecondCounter();
        if (now - lastLookupMs < nameLookup.everyMs)
            return;
        lastLookupMs = now;

        for (int which = 0; which < 2; ++which)
        {
            auto& where = destinations[which];
            if (where.name.isEmpty() || pairWatcher.cancel.load())
                continue;

            // One that answers is where it was. An open-loop profile asks the
            // app for nothing: there the name alone says it.
            const bool wasKnown = where.address.isNotEmpty();
            if (wasKnown && watchesFeedback.load() && answers (which))
                continue;

            const auto found = nameLookup.addressesOf ? nameLookup.addressesOf (where.name)
                                                      : addressesUnlessCancelled (where.name, pairWatcher.cancel);
            lastLookupMs = juce::Time::getMillisecondCounter();
            if (found.isEmpty() || found.contains (where.address) || pairWatcher.cancel.load())
                continue;

            const auto& other = destinations[1 - which];
            if (found[0] == other.address && where.udpPort == other.udpPort)
            {
                if (! wasKnown)
                    diagLog.add ("\"" + std::exchange (where.name, juce::String()) + "\" is the other processor's address: it is used once");
                continue;
            }
            if (! (which == 0 ? transport.connectHere (found[0], where.udpPort)
                              : backupTransport.connectSharing (transport, found[0], where.udpPort)))
                continue;

            const auto before = std::exchange (where.address, found[0]);
            rateLimiter.forgetSentValues();
            diagLog.add (juce::String (which == 0 ? "The main" : "The backup") + " processor \"" + where.name + "\" is at " + found[0]
                         + (wasKnown ? " now, and no longer at " + before : juce::String (": every move goes to both now")));

            if (wasKnown && watchesFeedback.load() && feedbackFrom.load() == which)
                moveFeedbackTo (which);
        }
    }

    void MasterProcessor::PairWatcher::run()
    {
        juce::uint32 connectingSinceMs = 0;     // 0: it is not being made

        while (! threadShouldExit())
        {
            wait (2000);
            if (threadShouldExit() || cancel.load())
                break;

            owner.lookUpNames();
            if (threadShouldExit() || cancel.load())
                break;
            if (! owner.watchesFeedback.load())
                continue;       // an open-loop profile takes no values

            const int current = owner.feedbackFrom.load();
            const int other = 1 - current;

            // A connection that is being made is not one that was lost; one that
            // has been for five seconds is: a computer that goes just then leaves
            // it waiting for a quarter of an hour
            const auto state = owner.query.getState();
            if (state == OscQueryClient::State::Connecting || state == OscQueryClient::State::Handshaking)
            {
                const auto now = juce::jmax (juce::uint32 (1), juce::Time::getMillisecondCounter());
                if (connectingSinceMs == 0)
                    connectingSinceMs = now;
                if (now - connectingSinceMs < 5000)
                    continue;
            }
            connectingSinceMs = 0;

            // The one listened to is asked first, and the other one only when
            // it no longer sends: two that both say they send, or a backup
            // that says nothing of a pair, leave the values where they come from
            const bool currentSends = owner.sendsAt (current);
            if (threadShouldExit() || cancel.load())
                break;

            if (currentSends)
            {
                if (state != OscQueryClient::State::Ready)
                    owner.moveFeedbackTo (current);     // it sends, and the connection to it was lost: made again
            }
            else if (owner.sendsAt (other) && ! cancel.load())
            {
                owner.moveFeedbackTo (other);
            }
        }
    }

    void MasterProcessor::disconnectFromApp()
    {
        if (admReceiverOpen)
        {
            admReceiver.disconnect();
            admReceiverOpen = false;
        }
        // Stopped before the inventory is cleared, so a fetch in flight cannot
        // repopulate what we are about to discard. Without a time limit: JUCE
        // kills a thread that overruns one, and this one runs inside the DAW.
        // Cancelled, it returns within 100 ms, or 2 s if it is still connecting.
        // The watcher first: it is the one that would connect again
        pairWatcher.cancel.store (true);
        pairWatcher.signalThreadShouldExit();
        pairWatcher.notify();
        query.cancelRequests();
        pairWatcher.stopThread (-1);
        query.cancelRequests();     // again: a connection the watcher was making let requests through
        inventoryWorker.stopThread (-1);

        query.disconnect();
        backupTransport.disconnect();   // first: it sends through the main one's socket
        transport.disconnect();
        feedbackFrom.store (0);

        // Forget the inventory rather than let it go stale: reconnecting may be to
        // a different session entirely. Tracks are told nothing until the next
        // fetch, which is how publishChannelInfo reports "we don't know yet".
        {
            std::lock_guard<std::mutex> sl (lock);
            channelInventory.clear();
            inventoryKnown = false;
            inputsAwaitingValues.clear();
            lastHeard.clear();
            lastSent.clear();
        }
        rateLimiter.forgetSentValues();
    }

    bool MasterProcessor::isConnected() const
    {
        return transport.isConnected() || backupTransport.isConnected();
    }

    bool MasterProcessor::isOpenLoop() const
    {
        return profileRegistry.snapshot()->flow == ProfileFlow::SendOnly;
    }

    int MasterProcessor::getRegisteredTrackCount() const
    {
        auto& loader = BridgeLoader::getInstance();
        return loader.isLoaded() && loader.trackCount ? loader.trackCount() : 0;
    }

    juce::String MasterProcessor::getConnectionStatus() const
    {
        if (profileRegistry.snapshot()->flow == ProfileFlow::SendOnly)
            return isConnected() ? "Open loop (one-way)" : "Disconnected";

        switch (query.getState())
        {
            case OscQueryClient::State::Idle:        return "Disconnected";
            case OscQueryClient::State::Connecting:  return juce::String::fromUTF8 ("Connecting\xe2\x80\xa6");
            case OscQueryClient::State::Handshaking: return juce::String::fromUTF8 ("Handshaking\xe2\x80\xa6");
            case OscQueryClient::State::Ready:
                // With two processors: which one the values come from
                return ! backupTransport.isConnected() ? "Connected"
                     : feedbackFrom.load() == 1        ? "Connected (the backup sends)"
                                                       : "Connected (the main sends)";
            case OscQueryClient::State::Error:       return "Connection error";
        }
        return {};
    }

    void MasterProcessor::subscribeInput (int inputId, const juce::String& variantTag)
    {
        {
            std::lock_guard<std::mutex> sl (lock);
            auto [it, inserted] = subscribedInputs.emplace (inputId, variantTag);
            if (! inserted)
                it->second = variantTag;
            inputsAwaitingValues.insert (inputId);

            // This Track has heard none of what the app said of the input before.
            for (const auto& path : fullPathsFor (inputId, variantTag))
                lastHeard.erase (path);
            for (const char* kind : { "xyz", "aed" })
                lastHeard.erase ("/adm/obj/" + juce::String (inputId) + "/" + kind);
        }

        // OscQueryClient::listen() records the path and sends the LISTEN
        // command lazily once the WebSocket is ready, so we can safely call
        // it regardless of current connection state.
        for (const auto& path : fullPathsFor (inputId, variantTag))
            query.listen (path);

        // The app doesn't push a value on LISTEN, so fetch it. On the worker:
        // this can be the thread a Track's Input ID was changed on, the host's
        // UI or audio thread, and it used to wait here for fifteen requests.
        inventoryWorker.trigger();
    }

    std::vector<juce::String> MasterProcessor::fullPathsFor (int inputId, const juce::String& variantTag) const
    {
        std::vector<juce::String> paths;
        for (const auto* bases : { &sharedNonPositionPaths(), &positionPathsFor (variantTag) })
            for (const auto& base : *bases)
                paths.push_back ("/wfs/input/" + juce::String (inputId)
                                 + base.fromFirstOccurrenceOf ("/wfs/input", false, false));
        return paths;
    }

    void MasterProcessor::unsubscribeInput (int inputId)
    {
        juce::String tag;
        {
            std::lock_guard<std::mutex> sl (lock);
            auto it = subscribedInputs.find (inputId);
            if (it == subscribedInputs.end())
                return;
            tag = it->second;
            subscribedInputs.erase (it);
            inputsAwaitingValues.erase (inputId);
        }

        for (const auto& path : fullPathsFor (inputId, tag))
            query.ignore (path);
    }

    void MasterProcessor::onQueryConnectionChanged (bool open)
    {
        // Another session of the app, or the same one after we missed changes.
        rateLimiter.forgetSentValues();
        if (! open)
            return;

        // The subscriptions are in place now, so whatever changes after this
        // fetch arrives as a push.
        requestCurrentValues();
    }

    void MasterProcessor::requestCurrentValues()
    {
        {
            std::lock_guard<std::mutex> sl (lock);
            for (const auto& [inputId, tag] : subscribedInputs)
                inputsAwaitingValues.insert (inputId);
        }
        inventoryWorker.trigger();
    }

    void MasterProcessor::onQueryStructureChanged (const juce::String& containerPath)
    {
        // A channel was added, removed, dragged to a new display position or
        // retyped. Only the input container matters to us; outputs and reverbs
        // are addressed positionally and no Track points at them.
        if (containerPath == "/wfs/input")
            inventoryWorker.trigger();
    }

    void MasterProcessor::InventoryWorker::run()
    {
        while (! threadShouldExit())
        {
            if (pending.exchange (false) && ! owner.refreshChannelInventory())
            {
                // Tried again while there is something to try: Tracks would keep
                // showing their own values as if they were the app's.
                if (owner.query.getState() == OscQueryClient::State::Ready)
                {
                    wait (2000);
                    pending = true;
                    continue;
                }
            }

            // Coalesces a second notification that lands mid-fetch: the flag is
            // set again and this returns immediately rather than waiting.
            wait (-1);
        }
    }

    bool MasterProcessor::refreshChannelInventory()
    {
        const auto fetchStarted = juce::Time::getMillisecondCounter();

        // Taken before the request. An input added while it is under way may have
        // changed after this reply was made and before its subscription was in
        // place; it waits for the next one.
        std::set<int> toFill;
        {
            std::lock_guard<std::mutex> sl (lock);
            toFill.swap (inputsAwaitingValues);
        }
        const auto failed = [&]
        {
            std::lock_guard<std::mutex> sl (lock);
            inputsAwaitingValues.insert (toFill.begin(), toFill.end());
            return false;
        };

        // HTTP, not the WebSocket — so this works from the moment connect()
        // succeeds, without waiting for the socket to open. One request for the
        // whole subtree rather than one per leaf.
        juce::var tree;
        if (! query.fetchNamespace ("/wfs/input", tree))
        {
            // Leave the last known inventory in place rather than declaring every
            // channel missing on a transient HTTP failure: a Track reporting "no
            // such channel" because a fetch timed out would be a worse lie than a
            // slightly stale name.
            diagLog.add ("Channel inventory fetch failed - keeping last known list");
            return failed();
        }

        const auto contents = tree.getProperty ("CONTENTS", juce::var());
        if (! contents.isObject())
            return failed();

        std::map<int, ChannelInfo> fresh;
        const auto* channels = contents.getDynamicObject();
        for (const auto& entry : channels->getProperties())
        {
            // The key IS the permanent channel number — the app names these nodes
            // by number, not by position, so gaps and non-ascending order are both
            // normal and neither needs handling here.
            const int number = entry.name.toString().getIntValue();
            if (number <= 0)
                continue;

            const auto channelContents = entry.value.getProperty ("CONTENTS", juce::var());
            if (! channelContents.isObject())
                continue;

            const auto firstValue = [&] (const char* leaf) -> juce::String
            {
                const auto node = channelContents.getProperty (leaf, juce::var());
                const auto value = node.getProperty ("VALUE", juce::var());
                if (! value.isArray() || value.getArray()->isEmpty())
                    return {};
                return value.getArray()->getReference (0).toString();
            };

            ChannelInfo info;
            info.name   = firstValue ("name");
            info.stereo = (firstValue ("channelType") == "stereo");
            fresh[number] = info;
        }

        {
            std::lock_guard<std::mutex> sl (lock);

            // A channel that was not there before is another channel, even under
            // a number a Track already points at, and none of its values changed
            // as far as the app is concerned, so none was pushed.
            if (inventoryKnown)
                for (const auto& [number, info] : fresh)
                    if (channelInventory.count (number) == 0 && subscribedInputs.count (number) != 0)
                    {
                        rateLimiter.forgetSentValues (number);
                        toFill.insert (number);
                    }

            channelInventory.swap (fresh);
            inventoryKnown = true;
        }

        // First: a Track drops the stereo parameters until it knows its channel.
        publishChannelInfoToAllTracks();
        publishCurrentValues (contents, toFill, fetchStarted);
        return true;
    }

    void MasterProcessor::publishCurrentValues (const juce::var& inputTree, const std::set<int>& inputs,
                                                juce::uint32 fetchStarted)
    {
        // The limiter's 20 ms and the network, for a value sent just before.
        static constexpr int inTransitMs = 200;   // static: MSVC wants a capture otherwise
        const auto isRecent = [fetchStarted] (juce::uint32 time)
        {
            return static_cast<int> (time - fetchStarted) > -inTransitMs;
        };

        for (const int inputId : inputs)
        {
            juce::String tag;
            {
                std::lock_guard<std::mutex> sl (lock);
                const auto it = subscribedInputs.find (inputId);
                if (it == subscribedInputs.end())
                    continue;
                tag = it->second;
            }

            const auto leaves = inputTree.getProperty (juce::Identifier (juce::String (inputId)), juce::var())
                                         .getProperty ("CONTENTS", juce::var());
            for (const auto& path : fullPathsFor (inputId, tag))
            {
                float value = 0.0f;
                const auto leaf = path.fromLastOccurrenceOf ("/", false, false);
                if (! OscQueryClient::numericValue (leaves.getProperty (juce::Identifier (leaf), juce::var()), value))
                    continue;

                const juce::ScopedLock inbound (inboundLock);
                bool overtaken = false;
                {
                    std::lock_guard<std::mutex> sl (lock);
                    if (const auto heard = lastHeard.find (path); heard != lastHeard.end() && isRecent (heard->second))
                        continue;
                    if (const auto sent = lastSent.find (path); sent != lastSent.end() && isRecent (sent->second.time))
                    {
                        overtaken = true;
                        value = sent->second.value;
                    }
                }

                // Another Track on this input has just moved it: that is the
                // value to show. Not noted as the app's, which may not have it yet.
                if (overtaken)
                    sendToTracks (inputId, "/wfs/input/" + leaf, value);
                else
                    applyAppValue (path, value);
            }

            if (tag.startsWith ("adm-"))
                publishAdmPosition (inputId, leaves.getProperty ("admPosition", juce::var()), isRecent);
        }
    }

    void MasterProcessor::publishAdmPosition (int inputId, const juce::var& node,
                                              const std::function<bool (juce::uint32)>& isRecent)
    {
        const auto value = node.getProperty ("VALUE", juce::var());
        if (! value.isArray() || value.size() != 4)
        {
            diagLog.add ("Input " + juce::String (inputId) + " has no ADM mapping in the app: "
                         "assign one on its Network tab, or ADM Tracks cannot move it");
            return;
        }

        const auto path = "/adm/obj/" + juce::String (inputId) + "/" + value[0].toString();
        const juce::ScopedLock inbound (inboundLock);
        {
            // Overtaken by a move made since the reply was: the Track has that
            std::lock_guard<std::mutex> sl (lock);
            if (const auto heard = lastHeard.find (path); heard != lastHeard.end() && isRecent (heard->second))
                return;
            if (const auto sent = lastSent.find (path); sent != lastSent.end() && isRecent (sent->second.time))
                return;
        }

        auto& loader = BridgeLoader::getInstance();
        if (loader.isLoaded() && loader.masterDispatch3f != nullptr && bridgeHandle != nullptr)
            loader.masterDispatch3f (bridgeHandle, inputId, path.toRawUTF8(),
                                     static_cast<double> (value[1]), static_cast<double> (value[2]), static_cast<double> (value[3]));
    }

    void MasterProcessor::publishChannelInfo (int inputId)
    {
        bool known = false;
        bool exists = false;
        ChannelInfo info;
        {
            std::lock_guard<std::mutex> sl (lock);
            known = inventoryKnown;
            auto it = channelInventory.find (inputId);
            exists = (it != channelInventory.end());
            if (exists)
                info = it->second;
        }

        // Until the first successful fetch we know nothing, and silence is the
        // honest answer: a Track that has not heard otherwise shows no verdict
        // rather than accusing a perfectly good channel of not existing.
        if (! known)
            return;

        auto& loader = BridgeLoader::getInstance();
        if (loader.masterDispatch == nullptr || bridgeHandle == nullptr)
            return;

        loader.masterDispatch (bridgeHandle, inputId, "/wfs/input/channelExists", exists ? 1.0 : 0.0);
        loader.masterDispatch (bridgeHandle, inputId, "/wfs/input/channelType",
                               (exists && info.stereo) ? 1.0 : 0.0);

        if (loader.masterDispatchText != nullptr)
            loader.masterDispatchText (bridgeHandle, inputId, "/wfs/input/name",
                                       exists ? info.name.toRawUTF8() : "");
    }

    void MasterProcessor::publishChannelInfoToAllTracks()
    {
        std::vector<int> ids;
        {
            std::lock_guard<std::mutex> sl (lock);
            ids.reserve (subscribedInputs.size());
            for (const auto& [id, tag] : subscribedInputs)
                ids.push_back (id);
        }
        for (const int id : ids)
            publishChannelInfo (id);
    }

    void MasterProcessor::onTrackRegistered (int inputId, const juce::String& variantTag)
    {
        translator.setVariantTag (inputId, variantTag);
        subscribeInput (inputId, variantTag);

        // A Track that appears — or changes its Input ID, which re-registers —
        // gets the current verdict straight away rather than waiting for the next
        // structural change in the app.
        publishChannelInfo (inputId);
    }

    void MasterProcessor::onTrackUnregistered (int inputId)
    {
        translator.clearVariantTag (inputId);
        unsubscribeInput (inputId);
    }

    void MasterProcessor::dispatchAdmInbound (const juce::OSCMessage& msg)
    {
        const juce::String addr = msg.getAddressPattern().toString();
        if (! addr.startsWith ("/adm/obj/"))
            return;

        // /adm/obj/<id>/<param>
        const auto tail = addr.fromFirstOccurrenceOf ("/adm/obj/", false, false);
        const int slashIdx = tail.indexOf ("/");
        if (slashIdx <= 0)
            return;
        const juce::String idStr = tail.substring (0, slashIdx);
        if (! idStr.containsOnly ("0123456789"))
            return;
        const int inputId = idStr.getIntValue();
        const juce::String param = tail.substring (slashIdx + 1);

        const juce::ScopedLock inbound (inboundLock);

        // The app has moved this source: nothing sent before is a repeat now
        rateLimiter.forgetSentValues (inputId);
        {
            std::lock_guard<std::mutex> sl (lock);
            lastHeard[addr] = juce::Time::getMillisecondCounter();
        }

        auto argFloat = [] (const juce::OSCArgument& a) -> float
        {
            if (a.isFloat32())  return a.getFloat32();
            if (a.isInt32())    return static_cast<float> (a.getInt32());
            return 0.0f;
        };

        auto& loader = BridgeLoader::getInstance();
        if (! loader.isLoaded() || bridgeHandle == nullptr)
            return;

        // Combined triples first.
        if ((param == "xyz" || param == "aed") && msg.size() >= 3 && loader.masterDispatch3f != nullptr)
        {
            diagLog.add ("Rx /adm/obj/" + juce::String (inputId) + "/" + param
                         + " (" + juce::String (argFloat (msg[0]), 3)
                         + ", " + juce::String (argFloat (msg[1]), 3)
                         + ", " + juce::String (argFloat (msg[2]), 3) + ")");
            loader.masterDispatch3f (bridgeHandle, inputId, addr.toRawUTF8(),
                                     argFloat (msg[0]),
                                     argFloat (msg[1]),
                                     argFloat (msg[2]));
            return;
        }

        if (param == "xy" && msg.size() >= 2 && loader.masterDispatch3f != nullptr)
        {
            loader.masterDispatch3f (bridgeHandle, inputId, addr.toRawUTF8(),
                                     argFloat (msg[0]),
                                     argFloat (msg[1]),
                                     0.0f);
            return;
        }

        // Per-axis individual messages fall through to the 1f dispatcher so
        // tracks can update single axes piecemeal.
        if (msg.size() >= 1 && loader.masterDispatch != nullptr)
        {
            loader.masterDispatch (bridgeHandle, inputId, addr.toRawUTF8(),
                                   static_cast<double> (argFloat (msg[0])));
        }
    }

    void MasterProcessor::onQueryOscPush (const juce::String& oscPath, float value)
    {
        const juce::ScopedLock inbound (inboundLock);
        {
            std::lock_guard<std::mutex> sl (lock);
            lastHeard[oscPath] = juce::Time::getMillisecondCounter();
        }
        applyAppValue (oscPath, value);
    }

    void MasterProcessor::applyAppValue (const juce::String& oscPath, float value)
    {
        // Server pushes in OSCQuery canonical form: /wfs/input/<id>/<param>.
        // Strip the input id out so Track plugins receive the generic path that
        // matches their parameter table.
        if (! oscPath.startsWith ("/wfs/input/"))
            return;

        const auto tail = oscPath.fromFirstOccurrenceOf ("/wfs/input/", false, false);
        const int slashIdx = tail.indexOf ("/");
        if (slashIdx <= 0)
            return;

        const juce::String idStr = tail.substring (0, slashIdx);
        if (! idStr.containsOnly ("0123456789"))
            return;
        const int inputId = idStr.getIntValue();
        const juce::String genericPath = "/wfs/input/" + tail.substring (slashIdx + 1);

        // Before the Tracks hear of it: a host can answer the change with the
        // same value, which is then no news to the app.
        rateLimiter.noteRemoteValue (genericPath, inputId, value);
        const int axis = genericPath == "/wfs/input/positionX" ? 0
                       : genericPath == "/wfs/input/positionY" ? 1
                       : genericPath == "/wfs/input/positionZ" ? 2 : -1;
        if (axis >= 0)
        {
            translator.noteRemotePosition (inputId, axis, value);
            rateLimiter.forgetSentTriples (inputId);
        }

        sendToTracks (inputId, genericPath, value);
    }

    void MasterProcessor::sendToTracks (int inputId, const juce::String& genericPath, float value)
    {
        auto& loader = BridgeLoader::getInstance();
        if (! loader.isLoaded() || loader.masterDispatch == nullptr || bridgeHandle == nullptr)
            return;

        loader.masterDispatch (bridgeHandle, inputId,
                               genericPath.toRawUTF8(),
                               static_cast<double> (value));
    }
}
