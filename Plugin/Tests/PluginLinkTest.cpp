// The Master and Track processors, as a DAW holds them, against a stand-in for
// the app: its OSCQuery HTTP and WebSocket server and its OSC input. Only the
// processors' public interface is used.
//
//   cmake --build <build> --target WFSPluginLinkTest && <build>/WFSPluginLinkTest
//   WFSPluginLinkTest --live <host> <oscPort> <httpPort> <input>    shows what a
//       Cartesian Track holds after connecting to a running app

#include "../Source/Master/MasterProcessor.h"
#include "../Source/Track/TrackProcessor.h"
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
        FakeApp()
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
            }
            server.addHTTPRequestHandler (this);
            server.addWebSocketListener (this);
            server.start (httpPort, "", "", true);
            juce::OSCReceiver::connect (oscPort);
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
            else if (m.size() == 3)
                received.push_back ({ address, m[0].getFloat32() });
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
        bool isListening (const juce::String& path)
        {
            const std::lock_guard<std::mutex> sl (lock);
            return listening.count (path) != 0;
        }

        static constexpr int httpPort = 45641, oscPort = 45642;
        std::atomic<int> delayMs { 0 }, requests { 0 };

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
                const auto parts = juce::StringArray::fromTokens (full, "/", "");
                auto& channel = channels[parts[3]];
                if (channel == nullptr)
                    channel = new juce::DynamicObject();
                auto* node = new juce::DynamicObject();
                node->setProperty ("VALUE", juce::Array<juce::var> { value });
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
        check (app.count (atten) <= 4, "a repeat of what the app has is still dropped");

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
        juce::OSCSender sender;
        sender.connect ("127.0.0.1", 45643);
        sender.send (juce::OSCAddressPattern ("/adm/obj/1/xyz"), 0.5f, 0.0f, 0.0f);
        check (eventually ([&] { return std::abs (getParam (track, "admX") - 0.5f) < 0.01f; }), "the app moves it to 0.5");
        pump (100);
        const juce::String x = "/wfs/input/positionX 1";    // the WFS-DIY profile sends metres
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
    secondTrack();
    returnToSentValue();
    admReturn();
    slowApp();
    std::cout << (failures == 0 ? "All passed" : juce::String (failures) + " FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
