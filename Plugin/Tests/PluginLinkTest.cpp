// The Master and Track processors, as a DAW holds them, against a stand-in for
// the app: its OSCQuery HTTP and WebSocket server and its OSC input. Only the
// processors' public interface is used.
//
//   cmake --build <build> --target WFSPluginLinkTest && <build>/WFSPluginLinkTest
//   WFSPluginLinkTest --live <host> <oscPort> <httpPort> <input>    shows what a
//       Cartesian Track holds after connecting to a running app
//   WFSPluginLinkTest --live-pair <host> <backupHost> <oscPort> <httpPort> <input> <seconds>
//       the same against a main and a backup processor, a line a second: which
//       one the values are taken from, and a height (positionZ) the Track moves
//       by 0.1 m every second, which both processors should follow

#include "../Source/Master/MasterProcessor.h"
#include "../Source/Track/TrackProcessor.h"
#include <array>
#include <iostream>

using namespace wfs::plugin;

namespace
{
    int failures = 0;

    void check (bool ok, const juce::String& what)
    {
        std::cout << (ok ? "  ok    " : "  FAIL  ") << what << std::endl;
        if (! ok)
            ++failures;
    }

    VariantConfig variant (const char* tag, AddressingScheme scheme,
                           const char* a, const char* b, const char* c, float limit)
    {
        return { "test", "test", tag, scheme,
                 {{ { a, a, "", -limit, limit, 0.0f, "", true },
                    { b, b, "", -limit, limit, 0.0f, "", true },
                    { c, c, "", -limit, limit, 0.0f, "", true } }},
                 true };
    }
    VariantConfig cartesian()    { return variant ("cartesian", AddressingScheme::NativeWFS, "positionX", "positionY", "positionZ", 50.0f); }
    VariantConfig admCartesian() { return variant ("adm-cartesian", AddressingScheme::AdmOsc, "admX", "admY", "admZ", 1.0f); }

    VariantConfig admPolar()     { return variant ("adm-polar", AddressingScheme::AdmOsc, "admAzimuth", "admElevation", "admDistance", 180.0f); }

    VariantConfig cylindrical()  { return variant ("cylindrical", AddressingScheme::NativeWFS, "positionR", "positionTheta", "positionZ", 180.0f); }

    void setParam (TrackProcessor& t, const char* id, float value)
    {
        auto* p = t.getState().getParameter (id);
        p->setValueNotifyingHost (p->convertTo0to1 (value));
    }
    float getParam (TrackProcessor& t, const char* id) { return t.getState().getRawParameterValue (id)->load(); }

    void pump (int ms) { juce::MessageManager::getInstance()->runDispatchLoopUntil (ms); }

    template <typename Condition>
    bool eventually (Condition&& condition, int ms = 4000)
    {
        for (const auto end = juce::Time::getMillisecondCounter() + (juce::uint32) ms;
             juce::Time::getMillisecondCounter() < end;)
        {
            if (condition())
                return true;
            pump (10);
        }
        return condition();
    }

    //==========================================================================
    class FakeApp : public SimpleWebSocketServerBase::RequestHandler,
                    public SimpleWebSocketServerBase::Listener,
                    public juce::OSCReceiver,
                    public juce::OSCReceiver::Listener<juce::OSCReceiver::RealtimeCallback>
    {
    public:
        explicit FakeApp (int http = httpPort, int osc = oscPort)
        {
            for (const int input : { 1, 2 })
            {
                const auto at = [&] (const char* leaf) { return "/wfs/input/" + juce::String (input) + "/" + leaf; };
                values[at ("attenuation")] = "-6.0";    // text, as after loading a project
                values[at ("rotation")]    = 30;
                values[at ("positionX")]   = "1.5";
                values[at ("positionY")]   = -2.5;
                values[at ("positionZ")]   = input == 1 ? "3.25" : "4.25";
                values[at ("name")]        = "Voice";
                values[at ("channelType")] = "mono";
                values[at ("admPosition")] = input == 1 ? juce::Array<juce::var> { "xyz", 0.25, -0.5, 0.75 }
                                                        : juce::Array<juce::var> { "aed", 30.0, 10.0, 0.5 };
            }
            server.addHTTPRequestHandler (this);
            server.addWebSocketListener (this);
            server.start (http, "", "", true);
            juce::OSCReceiver::connect (osc);
            juce::OSCReceiver::addListener (this);
            juce::Thread::sleep (200);
        }
        ~FakeApp() override
        {
            juce::OSCReceiver::removeListener (this);
            juce::OSCReceiver::disconnect();
            server.removeWebSocketListener (this);
            server.removeHTTPRequestHandler (this);
            server.stop();
        }

        bool handleHTTPRequest (std::shared_ptr<HttpServer::Response> response,
                                std::shared_ptr<HttpServer::Request> request) override
        {
            const juce::String path (request->path), query (request->query_string);
            const auto body = query == "HOST_INFO" ? juce::String ("{\"NAME\":\"test\"}") : describe (path);
            if (query != "HOST_INFO")
            {
                ++requests;
                juce::Thread::sleep (delayMs.load());    // the reply is that old when it arrives
            }
            response->write (body.toStdString());
            return true;
        }

        void messageReceived (const juce::String& id, const juce::String& message) override
        {
            const auto json = juce::JSON::parse (message);
            const std::lock_guard<std::mutex> sl (lock);
            if (json["COMMAND"].toString() == "LISTEN")
            {
                listening.insert (json["DATA"].toString());
                client = id;
            }
            else if (json["COMMAND"].toString() == "OSC_SOURCE")
            {
                sourcePort = json["DATA"].toString().getIntValue();
                toldBeforeListening = listening.empty();
            }
        }

        void oscMessageReceived (const juce::OSCMessage& m) override
        {
            const auto address = m.getAddressPattern().toString();
            const std::lock_guard<std::mutex> sl (lock);
            if (m.size() == 2)
            {
                received.push_back ({ address + " " + juce::String (m[0].getInt32()), m[1].getFloat32() });

                // Kept, as the app does: a fetch made after this holds it.
                values["/wfs/input/" + juce::String (m[0].getInt32())
                       + address.fromFirstOccurrenceOf ("/wfs/input", false, false)] = m[1].getFloat32();
            }
            else if (m.size() == 1 && m[0].isFloat32())
                received.push_back ({ address, m[0].getFloat32() });
            else if (m.size() == 3)
            {
                received.push_back ({ address, m[0].getFloat32() });
                lastTriple[address] = { m[0].getFloat32(), m[1].getFloat32(), m[2].getFloat32() };
            }
            else if (m.size() == 4 && m[0].isInt32())
            {
                const auto whose = address + " " + juce::String (m[0].getInt32());
                received.push_back ({ whose, m[1].getFloat32() });
                lastTriple[whose] = { m[1].getFloat32(), m[2].getFloat32(), m[3].getFloat32() };
            }
        }

        /** What an operator or a snapshot does: the value changes and is pushed. */
        void change (const juce::String& path, float value)
        {
            juce::MemoryOutputStream s;
            const auto padded = [&s] (const char* text)
            {
                s.write (text, std::strlen (text) + 1);
                while (s.getDataSize() % 4 != 0) s.writeByte (0);
            };
            padded (path.toRawUTF8());
            padded (",f");
            s.writeFloatBigEndian (value);

            juce::String to;
            {
                const std::lock_guard<std::mutex> sl (lock);
                values[path] = value;
                if (listening.count (path) == 0)
                    return;
                to = client;
            }
            server.sendTo (s.getMemoryBlock(), to);
        }

        void structureChanged() { server.send (juce::String (R"({"COMMAND":"PATH_CHANGED","DATA":"/wfs/input"})")); }

        int count (const juce::String& what)
        {
            const std::lock_guard<std::mutex> sl (lock);
            return (int) std::count_if (received.begin(), received.end(), [&] (const auto& r) { return r.first == what; });
        }
        float last (const juce::String& what)
        {
            const std::lock_guard<std::mutex> sl (lock);
            for (auto r = received.rbegin(); r != received.rend(); ++r)
                if (r->first == what)
                    return r->second;
            return -999.0f;
        }
        bool tripleIs (const juce::String& address, float a, float b, float c)
        {
            const std::lock_guard<std::mutex> sl (lock);
            const auto t = lastTriple.find (address);
            return t != lastTriple.end() && std::abs (t->second[0] - a) < 0.005f
                && std::abs (t->second[1] - b) < 0.005f && std::abs (t->second[2] - c) < 0.005f;
        }
        bool isListening (const juce::String& path)
        {
            const std::lock_guard<std::mutex> sl (lock);
            return listening.count (path) != 0;
        }

        void remove (const juce::String& path)
        {
            const std::lock_guard<std::mutex> sl (lock);
            values.erase (path);
        }

        /** A value the app holds, without a push: what a fetch then finds. */
        void set (const juce::String& path, const juce::var& value)
        {
            const std::lock_guard<std::mutex> sl (lock);
            values[path] = value;
        }

        static constexpr int httpPort = 45641, oscPort = 45642;
        std::atomic<int> delayMs { 0 }, requests { 0 }, sourcePort { 0 };
        std::atomic<bool> toldBeforeListening { false };

    private:
        juce::String describe (const juce::String& path)
        {
            const std::lock_guard<std::mutex> sl (lock);
            if (const auto leaf = values.find (path); leaf != values.end())
            {
                auto* node = new juce::DynamicObject();
                node->setProperty ("VALUE", juce::Array<juce::var> { leaf->second });
                return juce::JSON::toString (juce::var (node));
            }

            std::map<juce::String, juce::DynamicObject::Ptr> channels;
            for (const auto& [full, value] : values)
            {
                if (! full.startsWith ("/wfs/input/"))
                    continue;       // what is beside the inputs (the pair's nodes) is asked for by name
                const auto parts = juce::StringArray::fromTokens (full, "/", "");
                auto& channel = channels[parts[3]];
                if (channel == nullptr)
                    channel = new juce::DynamicObject();
                auto* node = new juce::DynamicObject();
                node->setProperty ("VALUE", value.isArray() ? value : juce::var (juce::Array<juce::var> { value }));
                channel->setProperty (parts[4], juce::var (node));
            }
            auto* contents = new juce::DynamicObject();
            for (const auto& [number, leaves] : channels)
            {
                auto* channel = new juce::DynamicObject();
                channel->setProperty ("CONTENTS", juce::var (leaves.get()));
                contents->setProperty (number, juce::var (channel));
            }
            auto* root = new juce::DynamicObject();
            root->setProperty ("CONTENTS", juce::var (contents));
            return juce::JSON::toString (juce::var (root));
        }

        SimpleWebSocketServer server;
        std::mutex lock;
        std::map<juce::String, juce::var> values;
        std::set<juce::String> listening;
        juce::String client;
        std::vector<std::pair<juce::String, float>> received;
        std::map<juce::String, std::array<float, 3>> lastTriple;
    };

    bool connect (MasterProcessor& master)
    {
        return master.connectToApp ("127.0.0.1", FakeApp::oscPort, FakeApp::httpPort, 45643);
    }

    int millisecondsFor (const std::function<void()>& work)
    {
        const auto start = juce::Time::getMillisecondCounter();
        work();
        return (int) (juce::Time::getMillisecondCounter() - start);
    }

    //==========================================================================
    void initialValues()
    {
        std::cout << "Initial values" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        check (connect (master), "connects");

        check (eventually ([&] { return std::abs (getParam (track, "attenuation") + 6.0f) < 0.01f; }),
               "a value the app publishes as text arrives");
        check (eventually ([&] { return std::abs (getParam (track, "positionX") - 1.5f) < 0.01f
                                     && std::abs (getParam (track, "positionY") + 2.5f) < 0.01f
                                     && std::abs (getParam (track, "positionZ") - 3.25f) < 0.01f; }),
               "all three position axes arrive");
        pump (300);
        check (app.count ("/wfs/input/positionX 1") == 0, "receiving them sends nothing back");
        check (app.requests.load() <= 3, "in a request or two, not one per parameter (" + juce::String (app.requests.load()) + ")");

        setParam (track, "positionX", 2.0f);
        check (eventually ([&] { return app.count ("/wfs/input/positionX 1") > 0; }), "moving one axis sends it");
        pump (100);
        const auto leftAt = [&] (const char* path, float where)
        {
            return app.count (path) == 0 || std::abs (app.last (path) - where) < 0.01f;
        };
        check (leftAt ("/wfs/input/positionY 1", -2.5f) && leftAt ("/wfs/input/positionZ 1", 3.25f),
               "the other two stay where the app has them");
    }

    void twoProcessors()
    {
        std::cout << "Two processors, a main and a backup" << std::endl;
        constexpr int backupHttp = 45651, backupOsc = 45652;
        auto main = std::make_unique<FakeApp>();
        FakeApp backup (backupHttp, backupOsc);
        main->set ("/wfs/pair/sending", 1);
        backup.set ("/wfs/pair/sending", 0);
        backup.set ("/wfs/input/1/attenuation", -12.0);     // so that whose values a Track holds can be told

        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        const auto backupAt = "127.0.0.1:" + juce::String (backupOsc) + ":" + juce::String (backupHttp);
        check (master.connectToApp ("127.0.0.1", FakeApp::oscPort, FakeApp::httpPort, 45643, backupAt), "connects, with a backup");
        check (eventually ([&] { return std::abs (getParam (track, "attenuation") + 6.0f) < 0.01f; }) && master.getFeedbackSource() == 0,
               "the values are those of the main, which sends");
        check (master.getConnectionStatus() == "Connected (the main sends)", "and the status says so (" + master.getConnectionStatus() + ")");

        setParam (track, "positionX", 5.0f);
        check (eventually ([&] { return main->count ("/wfs/input/positionX 1") > 0 && backup.count ("/wfs/input/positionX 1") > 0; }),
               "a move goes to both");
        check (std::abs (main->last ("/wfs/input/positionX 1") - 5.0f) < 0.01f && std::abs (backup.last ("/wfs/input/positionX 1") - 5.0f) < 0.01f,
               "the same to each");

        // A hand over: the main holds, the backup sends
        main->set ("/wfs/pair/sending", 0);
        backup.set ("/wfs/pair/sending", 1);
        check (eventually ([&] { return master.getFeedbackSource() == 1; }, 9000), "the backup sends now: values are taken from it");
        check (eventually ([&] { return std::abs (getParam (track, "attenuation") + 12.0f) < 0.01f; }), "and they are the backup's");
        check (eventually ([&] { return backup.isListening ("/wfs/input/1/attenuation"); }), "which is subscribed to");
        check (eventually ([&] { return backup.sourcePort.load() > 0; }) && backup.sourcePort.load() == main->sourcePort.load(),
               "and told the same port as the main was: the moves leave from one port for both ("
                   + juce::String (main->sourcePort.load()) + ", " + juce::String (backup.sourcePort.load()) + ")");
        backup.change ("/wfs/input/1/attenuation", -20.0f);
        check (eventually ([&] { return std::abs (getParam (track, "attenuation") + 20.0f) < 0.05f; }), "its changes arrive");
        main->change ("/wfs/input/1/attenuation", -30.0f);
        pump (500);
        check (std::abs (getParam (track, "attenuation") + 20.0f) < 0.05f, "the main's no longer do");
        setParam (track, "positionX", 6.0f);
        check (eventually ([&] { return std::abs (main->last ("/wfs/input/positionX 1") - 6.0f) < 0.01f
                                     && std::abs (backup.last ("/wfs/input/positionX 1") - 6.0f) < 0.01f; }),
               "moves still go to both");

        // Both say they send (two mains): the values stay where they come from
        main->set ("/wfs/pair/sending", 1);
        pump (5000);
        check (master.getFeedbackSource() == 1, "two that both send: nothing moves");

        // And back
        backup.set ("/wfs/pair/sending", 0);
        check (eventually ([&] { return master.getFeedbackSource() == 0; }, 9000), "handed back: values are the main's again");

        // A reply nested far deeper than any of ours (the host typed in may be any
        // HTTP server): not read, nothing breaks, and that host counts as one that
        // says nothing of a pair
        juce::var nested = 1;
        for (int depth = 0; depth < 1500; ++depth)
            nested = juce::Array<juce::var> { nested };
        main->set ("/wfs/pair/sending", 0);
        backup.set ("/wfs/pair/sending", nested);
        check (eventually ([&] { return master.getFeedbackSource() == 1; }, 9000),
               "a reply nested far too deep is not read, and its host counts as a plain processor");
        backup.set ("/wfs/pair/sending", 0);
        main->set ("/wfs/pair/sending", 1);
        check (eventually ([&] { return master.getFeedbackSource() == 0; }, 9000), "then the main sends again");

        // The main dies; the backup takes over
        backup.set ("/wfs/pair/sending", 1);
        main.reset();
        check (eventually ([&] { return master.getFeedbackSource() == 1; }, 12000), "the main gone, the backup sending: values are taken from the backup");
        check (eventually ([&] { return master.getConnectionStatus() == "Connected (the backup sends)"; }), "and the status says so");
        setParam (track, "positionX", 7.0f);
        check (eventually ([&] { return std::abs (backup.last ("/wfs/input/positionX 1") - 7.0f) < 0.01f; }), "a move reaches the backup");

        const int ms = millisecondsFor ([&] { master.disconnectFromApp(); });
        check (ms < 2500, "disconnecting does not wait long for the watcher (" + juce::String (ms) + " ms)");

        // A backup that is not half of a pair (an older WFS-DIY): the main is listened to, as before
        FakeApp plain;
        backup.remove ("/wfs/pair/sending");
        check (master.connectToApp ("127.0.0.1", FakeApp::oscPort, FakeApp::httpPort, 45643, backupAt), "connects to two that say nothing of a pair");
        pump (5000);
        check (master.getFeedbackSource() == 0, "and stays with the first one");
        const int again = millisecondsFor ([&] { master.disconnectFromApp(); });
        check (again < 2500, "disconnects at once (" + juce::String (again) + " ms)");

        // A backup host that is the main's own, or does not read: the main alone, and it says so
        check (master.connectToApp ("127.0.0.1", FakeApp::oscPort, FakeApp::httpPort, 45643, "127.0.0.1"), "connects with its own address as the backup's");
        check (eventually ([&] { return master.getConnectionStatus() == "Connected"; }),
               "which is used once (" + master.getConnectionStatus() + ")");
        master.disconnectFromApp();

        // The main by a name that nobody knows while it is off, as a .local one
        // after a takeover: the backup alone, at once
        backup.set ("/wfs/pair/sending", 1);
        check (master.connectToApp ("no-such-main.invalid", FakeApp::oscPort, FakeApp::httpPort, 45643, backupAt),
               "a main whose name nobody knows: connects to the backup");
        check (eventually ([&] { return master.getConnectionStatus() == "Connected (the backup sends)"; }) && master.isConnected(),
               "and says so (" + master.getConnectionStatus() + ")");
        setParam (track, "positionX", 8.0f);
        check (eventually ([&] { return std::abs (backup.last ("/wfs/input/positionX 1") - 8.0f) < 0.01f; }), "a move reaches it");
        backup.change ("/wfs/input/1/attenuation", -33.0f);
        check (eventually ([&] { return std::abs (getParam (track, "attenuation") + 33.0f) < 0.05f; }), "its changes arrive");
        master.disconnectFromApp();
        check (! master.isConnected(), "and it disconnects");
        check (! master.connectToApp ("no-such-main.invalid", FakeApp::oscPort, FakeApp::httpPort, 45643, "no-such-backup.invalid")
                   && ! master.isConnected(),
               "two names nobody knows: no connection");
    }

    void nameWithAnotherAddress()
    {
        std::cout << "A processor given by name gets another address while the DAW runs" << std::endl;
        auto app = std::make_unique<FakeApp>();
        MasterProcessor master;
        master.prepareToPlay (48000.0, 512);
        std::atomic<bool> moved { false };
        std::atomic<int> lookups { 0 };
        master.nameLookup.everyMs = 0;
        master.nameLookup.addressesOf = [&] (const juce::String&)
        {
            ++lookups;
            return juce::StringArray { moved.load() ? "127.0.0.2" : "127.0.0.1" };
        };
        const auto said = [&] (const juce::String& what)
        {
            return master.getDiagnosticLog().snapshot().joinIntoString ("\n").contains (what);
        };
        check (master.connectToApp ("localhost", FakeApp::oscPort, FakeApp::httpPort, 45643), "connects to one processor given by name");
        pump (4500);
        check (lookups.load() == 0 && master.getConnectionStatus() == "Connected", "while it answers, its name is not looked up again");
        app.reset();
        check (eventually ([&] { return lookups.load() > 0; }, 12000), "it has gone: its name is looked up");
        check (! said ("no longer at"), "and while the name says the same address, nothing changes");
        moved = true;
        check (eventually ([&] { return said ("is at 127.0.0.2 now, and no longer at 127.0.0.1"); }, 12000), "once it says another one, the plugin goes there");
        master.disconnectFromApp();
    }

    void secondTrack()
    {
        std::cout << "A second Track joining an input just as the first moves it" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor first (cartesian()), second (cartesian());
        master.prepareToPlay (48000.0, 512);
        first.prepareToPlay (48000.0, 512);
        connect (master);
        eventually ([&] { return std::abs (getParam (first, "positionZ") - 3.25f) < 0.01f; });
        pump (300);

        setParam (first, "positionX", 5.0f);    // the stand-in goes on reporting 1.5
        second.prepareToPlay (48000.0, 512);
        check (eventually ([&] { return std::abs (getParam (second, "positionZ") - 3.25f) < 0.01f; })
                   && std::abs (getParam (second, "positionX") - 5.0f) < 0.01f, "it gets the app's values and the move");
        check (std::abs (getParam (first, "positionX") - 5.0f) < 0.01f, "the move is not undone");
        check (eventually ([&] { return app.count ("/wfs/input/positionX 1") == 1; })
                   && std::abs (app.last ("/wfs/input/positionX 1") - 5.0f) < 0.01f, "and reaches the app");
    }

    void returnToSentValue()
    {
        std::cout << "A value the app has changed since" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        connect (master);
        eventually ([&] { return app.isListening ("/wfs/input/1/attenuation"); });
        pump (500);

        const juce::String atten = "/wfs/input/attenuation 1";
        setParam (track, "attenuation", -10.0f);
        check (eventually ([&] { return app.count (atten) == 1; }), "automation sets -10 dB");
        app.change ("/wfs/input/1/attenuation", -40.0f);
        check (eventually ([&] { return std::abs (getParam (track, "attenuation") + 40.0f) < 0.05f; }), "the operator sets -40 dB");
        setParam (track, "attenuation", -10.0f);
        check (eventually ([&] { return app.count (atten) == 2; }, 1500)
                   && std::abs (app.last (atten) + 10.0f) < 0.05f, "automation returns to -10 dB and it is sent");
        setParam (track, "attenuation", -20.0f);
        setParam (track, "attenuation", -10.0f);
        pump (300);
        check (app.count (atten) == 2, "a repeat of what the app has is still dropped");

        master.disconnectFromApp();
        app.change ("/wfs/input/1/attenuation", -30.0f);
        const int before = app.count (atten);
        connect (master);
        eventually ([&] { return std::abs (getParam (track, "attenuation") + 30.0f) < 0.05f; });
        setParam (track, "attenuation", -10.0f);
        check (eventually ([&] { return app.count (atten) > before; }, 1500), "and after a reconnection");
    }

    void admReturn()
    {
        std::cout << "An ADM Track returning to where the app had put it" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (admCartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        connect (master);
        eventually ([&] { return std::abs (getParam (track, "admZ") - 0.75f) < 0.01f; });
        juce::OSCSender sender;
        sender.connect ("127.0.0.1", 45643);
        sender.send (juce::OSCAddressPattern ("/adm/obj/1/xyz"), 0.5f, 0.0f, 0.0f);
        check (eventually ([&] { return std::abs (getParam (track, "admX") - 0.5f) < 0.01f; }), "the app moves it to 0.5");
        pump (100);
        const juce::String x = "/adm/obj/1/xyz";    // the app applies the input's mapping
        check (app.count (x) == 0, "which is not echoed");
        setParam (track, "admX", 0.8f);
        check (eventually ([&] { return app.count (x) == 1; }), "the DAW moves it to 0.8");
        setParam (track, "admX", 0.5f);
        check (eventually ([&] { return app.count (x) == 2; }, 1500), "and back to 0.5");

        setParam (track, "admX", 0.8f);
        eventually ([&] { return app.count (x) == 3; }, 1500);
        const int before = app.count (x);
        sender.send (juce::OSCAddressPattern ("/adm/obj/1/xyz"), 0.2f, 0.0f, 0.0f);
        eventually ([&] { return std::abs (getParam (track, "admX") - 0.2f) < 0.01f; });
        setParam (track, "admX", 0.8f);
        check (eventually ([&] { return app.count (x) > before; }, 1500), "the app moves it again, the DAW returns to 0.8");

        // The same source, moved in the app without any ADM output from it.
        pump (100);
        app.change ("/wfs/input/1/positionX", 3.0f);
        pump (200);
        check (std::abs (getParam (track, "admX") - 0.8f) < 0.01f, "metres are not taken for an ADM value");
        const int beforeY = app.count (x);
        setParam (track, "admY", 0.3f);
        check (eventually ([&] { return app.count (x) > beforeY; }, 1500), "the next move sends the whole position again");
        check (app.count ("/wfs/input/positionX 1") == 0, "and no metres were sent");
    }

    void admStart()
    {
        std::cout << "An ADM Track that connects" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor cart (admCartesian()), polar (admPolar());
        master.prepareToPlay (48000.0, 512);
        cart.prepareToPlay (48000.0, 512);
        polar.prepareToPlay (48000.0, 512);
        setParam (polar, "inputId", 2.0f);
        connect (master);
        check (eventually ([&] { return std::abs (getParam (cart, "admX") - 0.25f) < 0.01f
                                     && std::abs (getParam (cart, "admY") + 0.5f) < 0.01f
                                     && std::abs (getParam (cart, "admZ") - 0.75f) < 0.01f; }), "takes the app's position, Cartesian");
        check (eventually ([&] { return std::abs (getParam (polar, "admAzimuth") - 30.0f) < 0.01f
                                     && std::abs (getParam (polar, "admDistance") - 0.5f) < 0.01f; }), "and polar");
        pump (100);
        check (app.count ("/adm/obj/1/xyz") == 0 && app.count ("/adm/obj/2/aed") == 0, "without sending it back");

        setParam (polar, "admAzimuth", 40.0f);
        check (eventually ([&] { return app.tripleIs ("/adm/obj/2/aed", 40.0f, 10.0f, 0.5f); }, 1500),
               "the first touch of one axis keeps the other two");
        setParam (cart, "admY", 0.1f);
        check (eventually ([&] { return app.tripleIs ("/adm/obj/1/xyz", 0.25f, 0.1f, 0.75f); }, 1500), "...and each axis is its own");

        // An input nobody assigned a mapping to: the Track keeps what it has
        app.remove ("/wfs/input/1/admPosition");
        setParam (polar, "inputId", 1.0f);
        pump (600);
        check (std::abs (getParam (polar, "admAzimuth") - 40.0f) < 0.01f, "an input without a mapping moves nothing");
    }

    /** The Master names the port its OSC leaves from, which is how the app knows
        our changes from QLab's on the same computer. */
    void sourcePort()
    {
        std::cout << "The port we send from" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        check (connect (master), "connects");
        check (eventually ([&] { return app.sourcePort.load() > 0; }), "the app is told");
        check (app.toldBeforeListening, "before anything is subscribed to");

        pump (300);
        setParam (track, "attenuation", -21.0f);
        check (eventually ([&] { return std::abs (app.last ("/wfs/input/attenuation 1") + 21.0f) < 0.1f; }), "messages arrive");
        master.disconnectFromApp();
        app.sourcePort = 0;
        check (connect (master) && eventually ([&] { return app.sourcePort.load() > 0; }), "told again on reconnecting");

        // A plain socket in the app's place sees where a message really comes from
        master.disconnectFromApp();
        app.sourcePort = 0;
        juce::DatagramSocket ear;
        check (ear.bindToPort (0) && master.connectToApp ("127.0.0.1", ear.getBoundPort(), FakeApp::httpPort, 45643), "connects to a plain socket");
        pump (300);
        setParam (track, "attenuation", -22.0f);
        juce::String from;
        int port = 0;
        char bytes[512];
        check (eventually ([&] { return ear.waitUntilReady (true, 0) == 1 && ear.read (bytes, sizeof (bytes), false, from, port) > 0; }), "a message comes in");
        check (port > 0 && port == app.sourcePort.load(), "from the port the app was told (" + juce::String (port) + ", told " + juce::String (app.sourcePort.load()) + ")");
    }

    /** Azimuth 0 is upstage, as in the app; a session saved when it was the
        audience goes on that way, and keeps saying so when saved again. */
    void azimuthZero()
    {
        std::cout << "Azimuth 0" << std::endl;
        FakeApp app;
        MasterProcessor master;
        master.prepareToPlay (48000.0, 512);

        juce::MemoryBlock session;
        for (const bool old : { false, true })
        {
            TrackProcessor track (cylindrical());
            if (old)
                track.setStateInformation (session.getData(), (int) session.getSize());
            track.prepareToPlay (48000.0, 512);
            if (! old)
                check (connect (master), "connects");

            pump (300);
            setParam (track, "positionR", 5.0f);
            setParam (track, "positionTheta", 0.0f);
            pump (300);
            setParam (track, "positionR", 4.0f);
            check (eventually ([&] { return std::abs (app.last ("/wfs/input/positionY 1") - (old ? -4.0f : 4.0f)) < 0.01f; }, 1500),
                   old ? "a session of 0.0.12 or before: 0 degrees towards the audience" : "0 degrees is upstage");

            // Saved again it says which one it is; saved by 0.0.12 it did not
            juce::MemoryBlock saved;
            track.getStateInformation (saved);
            auto xml = juce::AudioProcessor::getXmlFromBinary (saved.getData(), (int) saved.getSize());
            check (xml != nullptr && xml->getStringAttribute ("azimuthZero") == (old ? "audience" : "upstage"), "and the session says so");
            xml->removeAttribute ("azimuthZero");
            juce::AudioProcessor::copyXmlToBinary (*xml, session);
        }
    }

    /** ADM's front is upstage and its left is -X, sent as xyz or as aed. What was
        saved when the front was the audience keeps doing what it did. */
    void admFront()
    {
        std::cout << "ADM's front" << std::endl;
        const auto lands = [] (PluginAdmMapping::Vec3 a, float x, float y) { return std::abs (a.x - x) < 0.01f && std::abs (a.y - y) < 0.01f; };

        TargetProfileRegistry fresh;
        const auto& profile = fresh.get (TargetProfileRegistry::kIdAdmOsc);
        check (lands (PluginAdmMapping::applyCartesianMapping (-0.25f, 0.5f, 0.0f, profile.admCart), -2.5f, 5.0f), "xyz: front left is upstage, -X");
        check (lands (PluginAdmMapping::applyPolarMapping (45.0f, 0.0f, 0.5f, profile.admPolar), -3.5355f, 3.5355f), "aed: so it is");

        // As 0.0.12 saved it: Y inverted, no marker
        auto old = fresh.toState();
        old.removeProperty (PluginAdmMapping::frontMarker, nullptr);
        for (auto child : old)
        {
            child.getChildWithName ("AdmCart").getChild (1).setProperty ("signFlip", 1, nullptr);
            child.getChildWithName ("AdmPolar").setProperty ("azimuthOffset", 20.0f, nullptr);
        }
        TargetProfileRegistry loaded, again;
        loaded.fromState (old);
        again.fromState (loaded.toState());
        for (const auto* registry : { &loaded, &again })
        {
            const auto& was = registry->get (TargetProfileRegistry::kIdAdmOsc);
            bool same = lands (PluginAdmMapping::applyCartesianMapping (-0.25f, 0.5f, 0.0f, was.admCart), -2.5f, -5.0f);
            for (float az = -180.0f; az <= 180.0f; az += 15.0f)
            {
                const float then = juce::degreesToRadians (180.0f - (az + 20.0f));
                const auto now = PluginAdmMapping::applyPolarMapping (az, 0.0f, 0.5f, was.admPolar);
                float a = 0.0f, e = 0.0f, d = 0.0f;
                PluginAdmMapping::inversePolarMapping (now.x, now.y, now.z, was.admPolar, a, e, d);
                same = same && lands (now, 5.0f * std::sin (then), 5.0f * std::cos (then))
                            && std::abs (std::remainder (a - az, 360.0f)) < 0.01f;
            }
            check (same, registry == &loaded ? "a project of 0.0.12 lands where it did, and reads back" : "also once saved again");
        }
    }

    void admOscProfile()
    {
        std::cout << "The ADM-OSC profile" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (cartesian());

        // A project saved by 0.0.11 or before: every axis reading X
        auto& registry = master.getProfileRegistry();
        registry.edit (TargetProfileRegistry::kIdAdmOsc, [] (TargetProfile& p)
        {
            for (auto& axis : p.admCart.axes)
            {
                axis.axisSwap = 0;
                axis.signFlip = false;
            }
        });
        juce::MemoryBlock saved;
        master.getStateInformation (saved);
        auto xml = juce::AudioProcessor::getXmlFromBinary (saved.getData(), (int) saved.getSize());
        xml->getChildByName ("TargetProfileState")->removeAttribute (PluginAdmMapping::frontMarker);
        juce::AudioProcessor::copyXmlToBinary (*xml, saved);
        master.setStateInformation (saved.getData(), (int) saved.getSize());

        registry.setActive (TargetProfileRegistry::kIdAdmOsc);
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        connect (master);
        setParam (track, "positionX", 1.0f);
        setParam (track, "positionY", 2.0f);
        setParam (track, "positionZ", 3.0f);
        const juce::String xyz = "/adm/obj/1/xyz";
        check (eventually ([&] { return app.tripleIs (xyz, 0.1f, -0.2f, 0.3f); }, 1500), "an old project sends each axis on its own, Y towards the audience as before");

        // The half-widths are what is typed: 5 m is the edge of the field
        {
            std::unique_ptr<juce::AudioProcessorEditor> editor (master.createEditor());
            juce::Array<juce::TextEditor*> widths;
            for (auto* child : editor->getChildren())
                if (auto* field = dynamic_cast<juce::TextEditor*> (child); field != nullptr && field->isVisible() && field->getText() == "10.0")
                    widths.add (field);
            check (widths.size() == 4, "the default field reads 10 m to each side (" + juce::String (widths.size()) + " fields)");
            for (auto* field : widths)
                field->setText ("5");
            pump (50);
            setParam (track, "positionX", 1.5f);
            check (eventually ([&] { return app.tripleIs (xyz, 0.3f, -0.4f, 0.6f); }, 1500), "a half-width of 5 m puts 1.5, 2, 3 m at 0.3, -0.4, 0.6");
            for (auto* field : widths)
                field->setText ("10");
            pump (50);
        }

        pump (100);
        const int before = app.count (xyz);
        for (int i = 0; i < 1000; ++i)
        {
            setParam (track, "positionX", (float) (i % 100) * 0.1f);
            if (i % 5 == 0)
                pump (5);
        }
        pump (100);
        const int sent = app.count (xyz) - before;
        check (sent > 10 && sent < 120, "1000 moves in about a second leave at 50 a second (" + juce::String (sent) + ")");
        check (app.tripleIs (xyz, 0.99f, -0.2f, 0.3f), "and the last one arrives");

        const int still = app.count (xyz);
        setParam (track, "positionX", 9.8f);
        setParam (track, "positionX", 9.9f);
        pump (100);
        check (app.count (xyz) == still, "a move away and back within a tick sends nothing");
    }

    void customProfile()
    {
        std::cout << "The Custom profile" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (cartesian());
        auto& registry = master.getProfileRegistry();
        registry.edit (TargetProfileRegistry::kIdCustom, [] (TargetProfile& p)
        {
            p.paramAddressMap["positionXYZ"] = "/src/{id}/xyz";
            p.paramAddressMap["attenuation"] = "/src/{id}/gain";
            p.paramAddressMap["rotation"]    = "/src/rotation";
        });
        registry.setActive (TargetProfileRegistry::kIdCustom);
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        connect (master);
        setParam (track, "positionX", 1.0f);
        setParam (track, "positionY", 2.0f);
        setParam (track, "positionZ", 3.0f);
        setParam (track, "attenuation", -6.0f);
        setParam (track, "rotation", 45.0f);
        check (eventually ([&] { return app.tripleIs ("/src/1/xyz", 1.0f, 2.0f, 3.0f); }, 1500), "sends the position to the row that has an address, in metres");
        pump (200);
        check (app.count ("/wfs/input/positionX 1") == 0, "and nowhere else");
        check (std::abs (app.last ("/src/1/gain") + 6.0f) < 0.05f, "a channel named in the address is not sent before the value");
        check (std::abs (app.last ("/src/rotation 1") - 45.0f) < 0.05f, "one that is not, is");

        // Two Tracks at once, to one address: each says whose position it is
        TrackProcessor second (cartesian());
        setParam (second, "inputId", 2.0f);
        second.prepareToPlay (48000.0, 512);
        registry.edit (TargetProfileRegistry::kIdCustom, [] (TargetProfile& p) { p.paramAddressMap["positionXYZ"] = "/src/xyz"; });
        setParam (track, "positionX", 4.0f);
        setParam (second, "positionX", 5.0f);
        check (eventually ([&] { return app.tripleIs ("/src/xyz 1", 4.0f, 2.0f, 3.0f); }, 1500), "a position whose address does not name the channel says whose it is");
        check (eventually ([&] { return app.count ("/src/xyz 2") > 0; }, 1500), "and one Track's does not take the place of another's");

        // OSC throws for these, and nothing in a DAW catches it
        for (const auto* bad : { "src/x", "/two words", "s", "" })
        {
            registry.edit (TargetProfileRegistry::kIdCustom, [bad] (TargetProfile& p)
            {
                for (const auto* key : { "positionX", "positionXYZ", "positionAed", "attenuation" })
                    p.paramAddressMap[key] = bad;
            });
            setParam (track, "positionX", 6.0f + (float) juce::String (bad).length());
            setParam (track, "attenuation", -10.0f - (float) juce::String (bad).length());
            pump (60);
        }
        registry.edit (TargetProfileRegistry::kIdCustom, [] (TargetProfile& p) { p.paramAddressMap["positionX"] = "/src/x"; });
        setParam (track, "positionX", 8.0f);
        check (eventually ([&] { return std::abs (app.last ("/src/x 1") - 8.0f) < 0.05f; }, 1500), "an address with a mistake in it is sent nothing, and the corrected one works");

        // The same in the editor, where it is typed
        registry.edit (TargetProfileRegistry::kIdCustom, [] (TargetProfile& p) { p.paramAddressMap.clear(); p.paramAddressMap["positionX"] = "/old"; });
        const auto stored = [&] { return std::as_const (registry).get (TargetProfileRegistry::kIdCustom).paramAddressMap.at ("positionX"); };
        std::unique_ptr<juce::AudioProcessorEditor> editor (master.createEditor());
        std::function<juce::TextEditor* (juce::Component&)> find = [&find] (juce::Component& parent) -> juce::TextEditor*
        {
            for (auto* child : parent.getChildren())
            {
                if (auto* field = dynamic_cast<juce::TextEditor*> (child); field != nullptr && field->getText() == "/old")
                    return field;
                if (auto* inside = find (*child))
                    return inside;
            }
            return nullptr;
        };
        auto* field = find (*editor);
        check (field != nullptr, "the editor shows the address");
        if (field == nullptr)
            return;
        field->setText ("/ne");
        pump (30);
        check (stored() == "/old", "an address is not used while it is typed");
        field->setText ("/new");
        field->onReturnKey();
        check (stored() == "/new", "but on Return");
        field->setText ("/newer");
        pump (30);
        editor.reset();
        check (stored() == "/newer", "and when the window is closed over it");

        // Undo in the DAW, or another project, with the window open: what it still
        // shows is not to be written over it when it closes
        const auto addressNow = [&] { registry.edit (TargetProfileRegistry::kIdCustom, [] (TargetProfile& p) { p.paramAddressMap["positionX"] = "/old"; }); };
        addressNow();
        juce::MemoryBlock project;
        master.getStateInformation (project);
        for (const bool atOnce : { true, false })
        {
            editor.reset (master.createEditor());
            field = find (*editor);
            check (field != nullptr, "(set-up) the row is there");
            if (field == nullptr)
                return;
            field->setText ("/changed");
            field->onReturnKey();
            check (stored() == "/changed", "(set-up) an address typed is taken");
            field->setText ("/changed again");
            pump (30);
            master.setStateInformation (project.getData(), (int) project.getSize());
            if (! atOnce)
                check (eventually ([&] { return find (*editor) != nullptr; }, 1500), "an open window shows what the DAW restored");
            editor.reset();
            check (stored() == "/old", juce::String ("closing the window leaves what the DAW restored") + (atOnce ? ", at once" : ""));
        }

        // The same with another profile in use: its rows had never been filled in
        registry.setActive (TargetProfileRegistry::kIdWfsDiy);
        editor.reset (master.createEditor());
        registry.edit (TargetProfileRegistry::kIdCustom, [] (TargetProfile& p) { p.paramAddressMap.clear(); });
        master.setStateInformation (project.getData(), (int) project.getSize());
        registry.setActive (TargetProfileRegistry::kIdWfsDiy);
        editor.reset();
        check (stored() == "/old", "nor does it erase them while another profile is in use");
    }

    /** On Windows this very name has an IPv6 address first. */
    void hostByName()
    {
        std::cout << "The app's computer given by name" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        check (master.connectToApp ("localhost", FakeApp::oscPort, FakeApp::httpPort, 0), "connects");
        eventually ([&] { return std::abs (getParam (track, "positionZ") - 3.25f) < 0.01f; });
        setParam (track, "positionX", 5.0f);
        check (eventually ([&] { return std::abs (app.last ("/wfs/input/positionX 1") - 5.0f) < 0.01f; }, 1500), "and the moves arrive");
        master.disconnectFromApp();
        check (! master.connectToApp ("no-such-computer.invalid", FakeApp::oscPort, FakeApp::httpPort, 0), "a name nobody knows is not a connection");
    }

    void masterState()
    {
        std::cout << "What a DAW project keeps of the Master" << std::endl;
        juce::MemoryBlock saved, old;
        {
            MasterProcessor master;
            master.getStateInformation (old);
            master.setConnectionSettings ({ "192.168.1.20", 9000, 9005, 0, "192.168.1.21" });
            master.getStateInformation (saved);
        }
        MasterProcessor master;
        std::unique_ptr<juce::AudioProcessorEditor> editor (master.createEditor());
        const auto fields = [&]
        {
            juce::StringArray texts;
            for (auto* child : editor->getChildren())
                if (auto* field = dynamic_cast<juce::TextEditor*> (child))
                    texts.add (field->getText());
            texts.removeRange (5, texts.size());     // the profile's own come after
            return texts.joinIntoString (" ");
        };
        // The host, the backup host (none), then the three ports
        const auto* theDefaults = "127.0.0.1  8000 5005 4001";
        check (fields() == theDefaults, "a new Master shows the defaults (" + fields() + ")");
        master.setStateInformation (saved.getData(), (int) saved.getSize());
        const auto where = master.getConnectionSettings();
        check (where.host == "192.168.1.20" && where.oscPort == 9000 && where.httpPort == 9005 && where.admRxPort == 0
                   && where.backupHost == "192.168.1.21",
               "the address, the backup's and the ports come back with the project");
        check (eventually ([&] { return fields() == "192.168.1.20 192.168.1.21 9000 9005 0"; }, 1000),
               "...into an editor that is open (" + fields() + ")");
        editor.reset (master.createEditor());
        check (fields() == "192.168.1.20 192.168.1.21 9000 9005 0", "...and one opened later");
        for (auto* child : editor->getChildren())
            if (auto* field = dynamic_cast<juce::TextEditor*> (child); field != nullptr && field->getText() == "9000")
                field->setText ("9100");
        pump (50);
        check (master.getConnectionSettings().oscPort == 9100 && master.getConnectionSettings().backupHost == "192.168.1.21",
               "a port typed is kept, and the backup's address with it");
        master.setStateInformation (old.getData(), (int) old.getSize());
        check (master.getConnectionSettings().host == "127.0.0.1" && master.getConnectionSettings().backupHost.isEmpty(),
               "another project brings its own, and no backup when it has none");
    }

    void switchedOff()
    {
        std::cout << "Enabled off, and a bypassed Track" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor first (cartesian()), second (cartesian()), adm (admCartesian());
        master.prepareToPlay (48000.0, 512);
        first.prepareToPlay (48000.0, 512);
        second.prepareToPlay (48000.0, 512);
        setParam (adm, "inputId", 2.0f);
        adm.prepareToPlay (48000.0, 512);
        connect (master);
        eventually ([&] { return std::abs (getParam (second, "positionZ") - 3.25f) < 0.01f; });
        pump (300);

        const juce::String x = "/wfs/input/positionX 1", y = "/wfs/input/positionY 1", xyz = "/adm/obj/2/xyz";
        auto* enabled = master.getState().getParameter ("enabled");
        enabled->setValueNotifyingHost (0.0f);
        setParam (first, "positionX", 7.0f);
        setParam (adm, "admX", 0.6f);
        pump (200);
        check (app.count (x) == 0 && app.count (xyz) == 0, "nothing leaves while Enabled is off");
        enabled->setValueNotifyingHost (1.0f);
        pump (200);
        check (app.count (x) == 0, "switching it on moves nothing by itself");
        setParam (first, "positionY", 1.0f);
        check (eventually ([&] { return app.count (x) == 1 && std::abs (app.last (x) - 7.0f) < 0.01f; }, 1500),
               "the next move sends the position as it stands");

        auto* bypass = second.getBypassParameter();
        check (bypass != nullptr, "a Track has a bypass the host can drive");
        if (bypass == nullptr)
            return;
        bypass->setValueNotifyingHost (1.0f);
        const int before = app.count (y);
        setParam (second, "positionY", -8.0f);
        setParam (second, "attenuation", -50.0f);
        pump (200);
        check (app.count (y) == before && app.count ("/wfs/input/attenuation 1") == 0, "a bypassed Track sends nothing");
        setParam (first, "positionY", 2.0f);
        check (eventually ([&] { return std::abs (app.last (y) - 2.0f) < 0.01f; }, 1500), "while the other on its input goes on");
        setParam (second, "positionY", -8.0f);
        bypass->setValueNotifyingHost (0.0f);
        check (eventually ([&] { return std::abs (app.last (y) + 8.0f) < 0.01f; }, 1500), "taking over, it says where its source is");
    }

    void slowApp()
    {
        std::cout << "An app that is slow to answer" << std::endl;
        FakeApp app;
        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        connect (master);
        check (eventually ([&] { return std::abs (getParam (track, "positionZ") - 3.25f) < 0.01f; }), "connected");

        app.delayMs = 700;
        const int idChange = millisecondsFor ([&] { setParam (track, "inputId", 2.0f); });
        check (idChange < 200, "changing the Input ID does not wait for it (" + juce::String (idChange) + " ms)");

        // While the reply is on its way: it holds the old value.
        pump (300);
        setParam (track, "attenuation", -33.0f);
        check (eventually ([&] { return std::abs (getParam (track, "positionZ") - 4.25f) < 0.01f; }), "the new input's values arrive");
        check (std::abs (getParam (track, "attenuation") + 33.0f) < 0.05f, "without undoing a move made meanwhile");

        // A reply already on its way knows nothing of what changed before the
        // Track pointed there.
        setParam (track, "inputId", 1.0f);
        pump (1200);
        app.structureChanged();
        pump (250);
        app.change ("/wfs/input/2/positionZ", 9.0f);
        setParam (track, "inputId", 2.0f);
        check (eventually ([&] { return std::abs (getParam (track, "positionZ") - 9.0f) < 0.01f; }, 2500),
               "a reply older than the subscription is not the last word");

        // There and back, sooner than old traffic is forgotten.
        app.delayMs = 0;
        app.change ("/wfs/input/2/positionZ", 10.0f);
        eventually ([&] { return std::abs (getParam (track, "positionZ") - 10.0f) < 0.01f; });
        setParam (track, "inputId", 1.0f);
        eventually ([&] { return std::abs (getParam (track, "positionZ") - 3.25f) < 0.01f; }, 1000);
        setParam (track, "inputId", 2.0f);
        check (eventually ([&] { return std::abs (getParam (track, "positionZ") - 10.0f) < 0.01f; }, 1500),
               "an Input ID stepped away and back gets its values again");

        master.releaseResources();
        app.change ("/wfs/input/2/positionZ", 11.0f);
        pump (100);
        master.prepareToPlay (48000.0, 512);
        check (eventually ([&] { return std::abs (getParam (track, "positionZ") - 11.0f) < 0.01f; }, 1500),
               "a Master stopped and started catches up");

        app.delayMs = 1500;
        app.structureChanged();
        pump (200);
        const int leaving = millisecondsFor ([&] { master.disconnectFromApp(); });
        check (leaving < 600, "disconnecting does not wait for it (" + juce::String (leaving) + " ms)");

        // The case that killed a thread inside the DAW: the socket just open,
        // the initial values still being asked for.
        for (int i = 0; i < 3; ++i)
        {
            const auto clean = master.connectToApp ("127.0.0.1", FakeApp::oscPort, FakeApp::httpPort, 0);
            pump (i * 150);
            const int took = millisecondsFor ([&] { master.disconnectFromApp(); });
            check (clean && took < 700, "nor just after connecting (" + juce::String (took) + " ms)");
        }
        pump (1600);
    }
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;

    if (argc == 8 && juce::String (argv[1]) == "--live-pair")
    {
        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        setParam (track, "inputId", juce::String (argv[6]).getFloatValue());
        if (! master.connectToApp (argv[2], juce::String (argv[4]).getIntValue(), juce::String (argv[5]).getIntValue(), 0, argv[3]))
            return 1;
        const int seconds = juce::String (argv[7]).getIntValue();
        for (int i = 0; i < seconds; ++i)
        {
            pump (1000);
            const float height = 1.0f + 0.1f * (float) i;
            setParam (track, "positionZ", height);
            std::cout << i << " s  " << master.getConnectionStatus() << "  source " << master.getFeedbackSource()
                      << "  sent positionZ " << height << "  positionX " << getParam (track, "positionX") << std::endl;
        }
        master.disconnectFromApp();
        return 0;
    }

    if (argc == 6 && juce::String (argv[1]) == "--live")
    {
        MasterProcessor master;
        TrackProcessor track (cartesian());
        master.prepareToPlay (48000.0, 512);
        track.prepareToPlay (48000.0, 512);
        setParam (track, "inputId", juce::String (argv[5]).getFloatValue());
        if (! master.connectToApp (argv[2], juce::String (argv[3]).getIntValue(), juce::String (argv[4]).getIntValue(), 0))
            return 1;
        for (int i = 0; i < 6; ++i)
        {
            pump (1000);
            std::cout << master.getConnectionStatus();
            for (const auto* id : { "attenuation", "rotation", "positionX", "positionY", "positionZ" })
                std::cout << "  " << id << " " << getParam (track, id);
            std::cout << std::endl;
        }
        return 0;
    }

    initialValues();
    twoProcessors();
    nameWithAnotherAddress();
    secondTrack();
    azimuthZero();
    sourcePort();
    returnToSentValue();
    admReturn();
    admStart();
    admFront();
    admOscProfile();
    customProfile();
    hostByName();
    masterState();
    switchedOff();
    slowApp();
    std::cout << (failures == 0 ? "All passed" : juce::String (failures) + " FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
