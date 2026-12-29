#include "OscQueryClient.h"
#include <cmath>
#include "../../../spatcore/control/osc/NetworkJson.h"

#if ! JUCE_WINDOWS
 #include <sys/socket.h>
 #include <sys/types.h>
#endif

namespace
{
    // juce::StreamingSocket::write without SIGPIPE: MSG_NOSIGNAL on Linux, SO_NOSIGPIPE on
    // macOS. A plain send() to a peer that has closed raises SIGPIPE, which would kill the
    // DAW hosting this plugin; a plugin must not touch its host's signal handlers, so the
    // write itself has to be the one that cannot raise it.
    // See docs/SIGPIPE_TCP_Writes_Handoff.md.
    int writeNoSignal (juce::StreamingSocket& socket, const void* data, int size) noexcept
    {
       #if JUCE_WINDOWS
        return socket.write (data, size);
       #else
        const auto handle = socket.getRawSocketHandle();

        if (handle < 0 || ! socket.isConnected())
            return -1;

        #if defined (MSG_NOSIGNAL)
        return (int) ::send (handle, data, (size_t) size, MSG_NOSIGNAL);
        #else
        const int on = 1;
        (void) ::setsockopt (handle, SOL_SOCKET, SO_NOSIGPIPE, &on, (socklen_t) sizeof (on));
        return (int) ::send (handle, data, (size_t) size, 0);
        #endif
       #endif
    }
}

namespace wfs::plugin
{
    OscQueryClient::OscQueryClient() = default;

    OscQueryClient::~OscQueryClient()
    {
        disconnect();
    }

    void OscQueryClient::setOscCallback (OscCallback cb) { oscCallback = std::move (cb); }

    void OscQueryClient::setStructureCallback (StructureCallback cb) { structureCallback = std::move (cb); }

    void OscQueryClient::setConnectionCallback (ConnectionCallback cb) { connectionCallback = std::move (cb); }

    juce::String OscQueryClient::getLastHostInfo() const
    {
        return cachedHostInfo;
    }

    void OscQueryClient::setState (State s)
    {
        // State is an atomic — consumers poll getState() on their own schedule.
        // Avoid async callbacks here because the callback could outlive the
        // owning AudioProcessor during host-scan teardown and dangle.
        state.store (s);
    }

    bool OscQueryClient::httpGet (const juce::String& pathAndQuery, juce::String& outBody)
    {
        // juce::URL would re-encode OSCQuery's bare `?HOST_INFO` query as
        // `?HOST_INFO=` (key-with-empty-value form), which the server
        // doesn't match. Send the request over a raw TCP socket so the
        // path+query reach the server exactly as written.
        juce::String host;
        int port = 0;
        {
            std::lock_guard<std::mutex> sl (lock);
            host = currentHost;
            port = currentHttpPort;
        }

        return httpGetFrom (host, port, pathAndQuery, outBody, &cancelled, 2000, 3000);
    }

    bool OscQueryClient::fetchValueFrom (const juce::String& host, int httpPort, const juce::String& oscPath,
                                         juce::var& outValue, int connectMs, int readMs, const std::atomic<bool>* cancel,
                                         bool* outAnswered)
    {
        // `outAnswered`: whether the host answered at all, with this node or
        // without (a 404, a 204). No answer in time is not "no such node".
        juce::String body;
        int status = 0;
        const bool got = httpGetFrom (host, httpPort, oscPath + "?VALUE", body, cancel, connectMs, readMs, &status);
        if (outAnswered != nullptr)
            *outAnswered = status > 0;
        if (! got)
            return false;

        // {"VALUE":[x]} or the bare [x]. Read as every other reply from the
        // network is: a reply nested without end must not take the DAW down
        // (the host typed in may be any HTTP server at all).
        const auto json = spatcore::control::osc::parseNetworkJson (body);
        const auto* values = json.isArray() ? json.getArray() : json["VALUE"].getArray();
        if (values == nullptr || values->isEmpty())
            return false;

        outValue = values->getFirst();
        return true;
    }

    bool OscQueryClient::answersAt (const juce::String& host, int httpPort, int connectMs, int readMs,
                                    const std::atomic<bool>* cancel)
    {
        juce::String body;
        return httpGetFrom (host, httpPort, "/?HOST_INFO", body, cancel, connectMs, readMs);
    }

    bool OscQueryClient::httpGetFrom (const juce::String& host, int port, const juce::String& pathAndQuery,
                                      juce::String& outBody, const std::atomic<bool>* cancel, int connectMs, int readMs,
                                      int* outStatus)
    {
        if (outStatus != nullptr)
            *outStatus = 0;
        const auto isCancelled = [cancel] { return cancel != nullptr && cancel->load(); };

        juce::StreamingSocket socket;
        if (isCancelled() || ! socket.connect (host, port, connectMs))
            return false;

        const juce::String request =
            "GET " + pathAndQuery + " HTTP/1.1\r\n"
            "Host: " + host + ":" + juce::String (port) + "\r\n"
            "Connection: close\r\n"
            "User-Agent: WFS-DIY-Plugin/1.0\r\n"
            "\r\n";

        const auto utf8 = request.toRawUTF8();
        const int reqLen = static_cast<int> (std::strlen (utf8));
        if (writeNoSignal (socket, utf8, reqLen) != reqLen)
            return false;

        // The app's whole OSCQuery tree is about 750 kB; a reply past 8 MB
        // is not one of ours and is dropped rather than buffered.
        constexpr size_t maxReplyBytes = 8u * 1024u * 1024u;

        juce::MemoryBlock raw;
        char buffer[4096];
        const juce::uint32 deadline = juce::Time::getMillisecondCounter() + static_cast<juce::uint32> (readMs);

        while (juce::Time::getMillisecondCounter() < deadline)
        {
            if (isCancelled())
                return false;
            const int ready = socket.waitUntilReady (true, 100);
            if (ready < 0)
                break;
            if (ready == 0)
                continue;
            const int n = socket.read (buffer, sizeof (buffer), false);
            if (n <= 0) break;
            raw.append (buffer, static_cast<size_t> (n));
            if (raw.getSize() > maxReplyBytes)
            {
                socket.close();
                return false;
            }
        }
        socket.close();

        if (raw.getSize() == 0)
            return false;

        const auto responseStr = juce::String::fromUTF8 (
            static_cast<const char*> (raw.getData()),
            static_cast<int> (raw.getSize()));

        const int headerEnd = responseStr.indexOf ("\r\n\r\n");
        if (headerEnd < 0)
            return false;

        const auto statusLine = responseStr.upToFirstOccurrenceOf ("\r\n", false, false);
        const int statusCode = statusLine.fromFirstOccurrenceOf (" ", false, false)
                                         .upToFirstOccurrenceOf (" ", false, false)
                                         .getIntValue();
        if (outStatus != nullptr)
            *outStatus = statusCode;
        if (statusCode < 200 || statusCode >= 300)
            return false;

        outBody = responseStr.substring (headerEnd + 4);
        return outBody.isNotEmpty();
    }

    bool OscQueryClient::connect (const juce::String& host, int httpPort)
    {
        disconnect();

        {
            std::lock_guard<std::mutex> sl (lock);
            currentHost     = host;
            currentHttpPort = httpPort;
        }

        cancelled.store (false);
        setState (State::Connecting);

        juce::String body;
        if (! httpGet ("/?HOST_INFO", body))
        {
            setState (State::Error);
            return false;
        }
        cachedHostInfo = body;

        setState (State::Handshaking);

        auto socket = std::make_shared<SimpleWebSocketClient>();
        socket->addWebSocketListener (this);
        {
            std::lock_guard<std::mutex> sl (lock);
            ws = socket;
        }
        // SocketClientBase (Simple-Web-Server) parses this as "host:port/path";
        // passing a `ws://` prefix would make it read "ws:" as the host.
        socket->start (host + ":" + juce::String (httpPort));
        return true;
    }

    void OscQueryClient::disconnect()
    {
        std::shared_ptr<SimpleWebSocketClient> socket;
        {
            std::lock_guard<std::mutex> sl (lock);
            socket.swap (ws);
            subscribedPaths.clear();
        }

        if (socket != nullptr)
        {
            // Its thread first: it may be calling us at this moment.
            socket->stop();
            socket->removeWebSocketListener (this);
        }

        setState (State::Idle);
    }

    void OscQueryClient::sendCommand (const juce::String& command, const juce::String& path)
    {
        std::shared_ptr<SimpleWebSocketClient> socket;
        {
            std::lock_guard<std::mutex> sl (lock);
            socket = ws;
        }
        if (socket == nullptr || ! socket->isConnected)
            return;

        auto obj = new juce::DynamicObject();
        obj->setProperty ("COMMAND", command);
        obj->setProperty ("DATA",    path);
        const juce::String payload = juce::JSON::toString (juce::var (obj), true);
        socket->send (payload);
    }

    bool OscQueryClient::listen (const juce::String& oscPath)
    {
        {
            std::lock_guard<std::mutex> sl (lock);
            if (std::find (subscribedPaths.begin(), subscribedPaths.end(), oscPath) != subscribedPaths.end())
                return true;
            subscribedPaths.push_back (oscPath);
        }
        sendCommand ("LISTEN", oscPath);
        return true;
    }

    bool OscQueryClient::ignore (const juce::String& oscPath)
    {
        {
            std::lock_guard<std::mutex> sl (lock);
            subscribedPaths.erase (std::remove (subscribedPaths.begin(),
                                                subscribedPaths.end(),
                                                oscPath),
                                   subscribedPaths.end());
        }
        sendCommand ("IGNORE", oscPath);
        return true;
    }

    bool OscQueryClient::numericValue (const juce::var& node, float& outValue)
    {
        const auto values = node.getProperty ("VALUE", juce::var());
        if (! values.isArray() || values.getArray()->isEmpty())
            return false;

        const auto& first = values.getArray()->getReference (0);
        if (first.isString())
        {
            const auto text = first.toString().trim();
            if (text.isEmpty() || ! text.containsOnly ("0123456789+-.eE"))
                return false;
        }
        else if (! (first.isDouble() || first.isInt() || first.isInt64() || first.isBool()))
        {
            return false;
        }

        outValue = static_cast<float> (static_cast<double> (first));
        return std::isfinite (outValue);
    }

    bool OscQueryClient::fetchNamespace (const juce::String& oscPath, juce::var& outJson)
    {
        juce::String body;
        if (! httpGet (oscPath, body))
            return false;

        outJson = spatcore::control::osc::parseNetworkJson (body);
        return outJson.isObject();
    }

    void OscQueryClient::connectionOpened()
    {
        setState (State::Ready);

        // An app from before this ignores it, and goes by our address alone
        if (const int port = oscSourcePort.load(); port > 0)
            sendCommand ("OSC_SOURCE", juce::String (port));

        std::vector<juce::String> toResubscribe;
        {
            std::lock_guard<std::mutex> sl (lock);
            toResubscribe = subscribedPaths;
        }
        for (auto& path : toResubscribe)
            sendCommand ("LISTEN", path);

        // The server doesn't push current values on LISTEN. The owner fetches
        // them, on a thread of its own: doing it here kept this thread for as
        // long as it took, and disconnect() kills it after a second - inside
        // the DAW, with whatever lock it held.
        if (connectionCallback)
            connectionCallback (true);
    }

    void OscQueryClient::messageReceived (const juce::String& message)
    {
        // The only JSON command the server sends us is PATH_CHANGED. Anything
        // else on this socket is status chatter and is ignored, as it always was.
        const auto parsed = spatcore::control::osc::parseNetworkJson (message);
        if (! parsed.isObject())
            return;

        if (parsed.getProperty ("COMMAND", juce::var()).toString() != "PATH_CHANGED")
            return;

        const auto path = parsed.getProperty ("DATA", juce::var()).toString();
        if (path.isNotEmpty() && structureCallback)
            structureCallback (path);
    }

    void OscQueryClient::dataReceived (const juce::MemoryBlock& data)
    {
        juce::String path;
        float value = 0.0f;
        if (! decodeOscPacket (data, path, value))
            return;
        if (oscCallback)
            oscCallback (path, value);
    }

    void OscQueryClient::connectionClosed (int /*status*/, const juce::String& /*reason*/)
    {
        setState (State::Idle);
        if (connectionCallback)
            connectionCallback (false);
    }

    void OscQueryClient::connectionError (int /*status*/, const juce::String& /*message*/)
    {
        setState (State::Error);
        if (connectionCallback)
            connectionCallback (false);
    }

    namespace
    {
        uint32_t readBigEndianU32 (const uint8_t* p) noexcept
        {
            return (uint32_t (p[0]) << 24) | (uint32_t (p[1]) << 16)
                 | (uint32_t (p[2]) << 8)  |  uint32_t (p[3]);
        }

        int32_t readBigEndianI32 (const uint8_t* p) noexcept
        {
            return static_cast<int32_t> (readBigEndianU32 (p));
        }

        float readBigEndianFloat (const uint8_t* p) noexcept
        {
            const uint32_t raw = readBigEndianU32 (p);
            float f;
            std::memcpy (&f, &raw, sizeof (float));
            return f;
        }

        size_t paddedLength (size_t n) noexcept
        {
            return (n + 4u) & ~size_t (3);
        }
    }

    bool OscQueryClient::decodeOscPacket (const juce::MemoryBlock& data,
                                          juce::String& outPath,
                                          float& outValue)
    {
        const auto* bytes = static_cast<const uint8_t*> (data.getData());
        const size_t size = data.getSize();
        if (bytes == nullptr || size < 8)
            return false;

        size_t addrLen = 0;
        while (addrLen < size && bytes[addrLen] != 0)
            ++addrLen;
        if (addrLen == 0 || addrLen >= size)
            return false;

        outPath = juce::String::fromUTF8 (reinterpret_cast<const char*> (bytes), static_cast<int> (addrLen));
        const size_t addrBlock = paddedLength (addrLen);
        if (addrBlock + 4 > size)
            return false;

        const char* tagStart = reinterpret_cast<const char*> (bytes + addrBlock);
        if (tagStart[0] != ',')
            return false;
        const char typeCode = tagStart[1];

        const size_t tagBlock = paddedLength (1 + 1);
        const size_t argPos   = addrBlock + tagBlock;
        if (argPos + 4 > size)
            return false;

        switch (typeCode)
        {
            case 'f':
                outValue = readBigEndianFloat (bytes + argPos);
                return true;
            case 'i':
                outValue = static_cast<float> (readBigEndianI32 (bytes + argPos));
                return true;
            case 'T':
                outValue = 1.0f;
                return true;
            case 'F':
                outValue = 0.0f;
                return true;
            default:
                return false;
        }
    }
}
