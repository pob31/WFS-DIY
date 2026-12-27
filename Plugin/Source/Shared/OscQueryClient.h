#pragma once

#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <vector>
#include <juce_core/juce_core.h>
#include <juce_simpleweb/juce_simpleweb.h>

namespace wfs::plugin
{
    class OscQueryClient  : private SimpleWebSocketClientBase::Listener
    {
    public:
        enum class State { Idle, Connecting, Handshaking, Ready, Error };

        using OscCallback = std::function<void (const juce::String& /*oscPath*/,
                                                float /*value*/)>;

        /** Fired when the server reports that a container's contents changed
            (OSCQuery PATH_CHANGED) — a channel added, removed, dragged to a new
            display position, or retyped mono<->stereo. The path is the container,
            e.g. "/wfs/input"; refetch it to see what it now holds. */
        using StructureCallback = std::function<void (const juce::String& /*oscPath*/)>;

        /** Fired on the WebSocket's thread when the connection opens (true) and
            when it closes or fails (false). Must not block: disconnect() waits
            for that thread, and only for a second. */
        using ConnectionCallback = std::function<void (bool /*open*/)>;

        OscQueryClient();
        ~OscQueryClient() override;

        void setOscCallback (OscCallback cb);
        void setStructureCallback (StructureCallback cb);
        void setConnectionCallback (ConnectionCallback cb);

        /** The port our OSC leaves from, told to the app when the connection
            opens: it then holds back only the changes we made ourselves, and
            sends us those of other programs on this computer. 0 says nothing. */
        void setOscSourcePort (int port) noexcept { oscSourcePort.store (port); }

        bool connect (const juce::String& host, int httpPort);
        void disconnect();

        bool listen (const juce::String& oscPath);
        bool ignore (const juce::String& oscPath);

        /** HTTP-GET a whole container and return its parsed OSCQuery JSON —
            FULL_PATH/CONTENTS/VALUE and the rest. One request for a subtree: the
            app builds its whole tree for every request, so one per parameter
            stalled its message thread, and the plugin, for seconds. Blocks; for
            a worker thread. */
        bool fetchNamespace (const juce::String& oscPath, juce::var& outJson);

        /** A node's VALUE as a number. False for a node without one, and for
            text that is not a number. An app that has loaded a project may
            publish its numbers as text. */
        static bool numericValue (const juce::var& node, float& outValue);

        /** Make a fetch in progress on another thread return, and the next ones
            fail, until connect(). Within 100 ms, or the 2 s of a connection
            attempt to a host that does not answer. */
        void cancelRequests() noexcept { cancelled.store (true); }

        State         getState() const        { return state.load(); }
        juce::String  getLastHostInfo() const;

    private:
        void connectionOpened() override;
        void messageReceived (const juce::String&) override;
        void dataReceived    (const juce::MemoryBlock&) override;
        void connectionClosed (int status, const juce::String& reason) override;
        void connectionError  (int status, const juce::String& message) override;

        bool httpGet (const juce::String& pathAndQuery, juce::String& outBody);
        void sendCommand (const juce::String& command, const juce::String& path);
        bool decodeOscPacket (const juce::MemoryBlock& data,
                              juce::String& outPath,
                              float& outValue);

        void setState (State s);

        std::atomic<State> state { State::Idle };
        OscCallback       oscCallback;
        StructureCallback structureCallback;
        ConnectionCallback connectionCallback;
        std::atomic<bool> cancelled { false };
        std::atomic<int>  oscSourcePort { 0 };

        std::mutex lock;
        juce::String currentHost;
        int          currentHttpPort { 0 };
        juce::String cachedHostInfo;
        std::vector<juce::String> subscribedPaths;

        std::shared_ptr<SimpleWebSocketClient> ws;     // guarded by lock
    };
}
