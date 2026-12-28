#pragma once

#include <JuceHeader.h>
#include <atomic>
#include <functional>
#include <optional>

#include "PairLink.h"
#include "PairSeat.h"
#include "PairStream.h"
#include "../../AppSettings.h"
#include "../../Helpers/LaunchOptions.h"
#include "../../WFSLogger.h"

/**
    A main and a backup processor: this machine's part in the pair.

    Holds the settings (the computer's, never the show's), the link to the other
    machine and the seat, and says what it is and what it does. Stage R1 of
    Documentation/redundancy-plan.md: the two find each other and agree on who
    sends. Stage R2: what the seat asks of the network side is said through
    onSeat (the gate and the hold, Network/Pair/PairGate.h). The stream comes
    with the stages after.

    On the message thread, except where said.

    The frames of this stage (wire W1):
      /pair/hello ,issiiii  link version, app version, role, sending, fresh,
                            UDP receive port, OSCQuery port
      /pair/beat  ,ii       counter, sending: every 20 ms, both ways
      /pair/lead  ,s        "I send now", and why
      /pair/hold  ,s        "I hold now", and why
      /pair/ask   ,s        "hold" or "lead": an operator's command on the other
                            machine, for this one
      /pair/osc   ,isiiib   the stream (stage R3, PairStream.h): one control
                            message the leader acted on, for the one that follows
*/
namespace Pair
{

struct Settings
{
    Role role = Role::none;
    juce::StringArray peers;        // a backup's: the main's addresses, "host" or "host:port"
    int port = Link::defaultPort;   // a main listens on it; a backup dials it where a peer names none
    int timeoutMs = 1000;           // silence that loses the link
    bool takePatch = true;          // a backup takes the main's audio patch (stage R5)

    /** This computer's settings file, then what the launch says over it:
        --role=main|backup|none, --peer="address[:port] address2", --link-port=N,
        --link-timeout=seconds. A value that does not read is said in the log
        and left out: a mistyped role must not quietly mean no pair at all. */
    static Settings load()
    {
        Settings s;
        s.role = roleFromString (AppSettings::getPairRole());
        s.peers = juce::StringArray::fromTokens (AppSettings::getPairPeers(), " ,;", "");
        s.port = AppSettings::getPairPort();
        s.timeoutMs = AppSettings::getPairTimeoutMs();
        s.takePatch = AppSettings::getPairTakePatch();

        const auto& launch = LaunchOptions::ofThisLaunch();
        auto notRead = [] (const char* option, const juce::String& value)
        {
            WFSLogger::getInstance().logWarning ("Pair: --" + juce::String (option) + "=" + value
                                                 + " does not read, left out");
        };

        if (launch.values.containsKey ("role"))
        {
            const auto text = launch.values["role"].trim().toLowerCase();
            if (text == "main" || text == "backup" || text == "none")   s.role = roleFromString (text);
            else                                                        notRead ("role", launch.values["role"]);
        }

        if (launch.values.containsKey ("peer"))
            s.peers = juce::StringArray::fromTokens (launch.values["peer"], " ,;", "");

        if (launch.values.containsKey ("link-port"))
        {
            const auto text = launch.values["link-port"].trim();
            const int port = text.getIntValue();
            if (text.containsOnly ("0123456789") && port > 0 && port <= 65535)  s.port = port;
            else                                                                notRead ("link-port", text);
        }

        if (launch.values.containsKey ("link-timeout"))
        {
            const auto text = launch.values["link-timeout"].trim().replaceCharacter (',', '.');
            const double seconds = text.getDoubleValue();
            if (text.isNotEmpty() && text.containsOnly ("0123456789.") && seconds > 0.0)
                s.timeoutMs = juce::roundToInt (seconds * 1000.0);
            else
                notRead ("link-timeout", launch.values["link-timeout"]);
        }

        // Addresses as numbers only: see Link::isNumericAddress
        s.peers.removeEmptyStrings();
        for (int i = s.peers.size(); --i >= 0;)
        {
            if (! Link::isNumericAddress (s.peers[i]))
            {
                WFSLogger::getInstance().logWarning ("Pair: the address " + s.peers[i]
                                                     + " is left out, an IPv4 address in numbers is needed");
                s.peers.remove (i);
            }
        }

        if (s.port <= 0 || s.port > 65535)
            s.port = Link::defaultPort;
        s.timeoutMs = juce::jlimit (100, 30000, s.timeoutMs);
        return s;
    }
};

/** What the operator has to know, as a kind: the screen says it in its own
    language, the log and the wire in English (Status::alarm). */
enum class Alarm { none, twoMains, waiting, peerLost, sameRole, linkVersion, noPeerAddress };

/** What the screen, the log and (stage R7) the controllers are told. */
struct Status
{
    Role role = Role::none;
    State state = State::alone;
    bool linked = false;
    juce::String peer;              // who is at the other end, empty when nobody
    bool peerSending = false;
    Alarm alarmKind = Alarm::none;
    juce::String alarm;             // the same in English, empty when nothing

    bool paired() const noexcept    { return role != Role::none; }
    bool sending() const noexcept   { return sends (state); }
};

class Manager : private juce::Timer
{
public:
    Manager()
    {
        link.onRawFrameOnLinkThread = [this] (const char* data, int size) { return rawFrameOnLinkThread (data, size); };
        link.onFrameOnLinkThread = [this] (const juce::OSCMessage& m) { return frameOnLinkThread (m); };
        link.onMessage = [this] (const juce::OSCMessage& m, int connection) { handleMessage (m, connection); };
        link.onConnection = [this] (bool connected, const juce::String& peer, int connection)
        {
            handleConnection (connected, peer, connection);
        };
    }

    ~Manager() override { stop(); }

    /** What this machine's own show ports are, for the hello: the other machine
        tells Go.dot and the plugins where both processors are (stage R7). */
    void setOwnPorts (int udpReceivePort, int oscQueryPort)
    {
        ownUdpPort = udpReceivePort;
        ownQueryPort = oscQueryPort;
    }

    void start (const Settings& toUse)
    {
        stop();

        settings = toUse;
        status = Status();
        status.role = settings.role;
        status.state = atLaunch (settings.role);
        refusal = Alarm::none;
        refusalText.clear();
        connectionAnnounced = false;
        announcedConnection = 0;

        // everLinked and acted are kept: they are the machine's since it was
        // launched, not this start's. A main that changes one of its settings
        // while it carries the show must not come back fresh and step down.
        if (acted || everLinked)
            status.state = settings.role == Role::none ? State::alone
                         : wasSendingAtStop ? State::alone : atLaunch (settings.role);

        saySeat (juce::Time::getMillisecondCounter());

        if (settings.role == Role::none)
            return;

        WFSLogger::getInstance().logInfo ("Pair: this computer is the " + juce::String (toString (settings.role))
                                          + (settings.role == Role::main
                                                 ? ", listening on TCP port " + juce::String (settings.port)
                                                 : ", its main at " + (settings.peers.isEmpty() ? juce::String ("(no address set)")
                                                                                                : settings.peers.joinIntoString (" "))
                                                       + " (port " + juce::String (settings.port) + " where none is named)")
                                          + ", link lost after " + juce::String (settings.timeoutMs) + " ms of silence");

        if (settings.role == Role::backup && settings.peers.isEmpty())
            WFSLogger::getInstance().logWarning ("Pair: a backup needs the address of its main");

        refreshAlarm();
        logSeat ("launch");

        link.start (settings.role, settings.peers, settings.port);
        startTimer (beatIntervalMs);
        changed();
    }

    /** New settings. The link is only made again when what it stands on has
        changed (the role, the addresses, the port): a change of timeout or of
        the patch switch is taken as it is, with the show where it was. */
    void applySettings (const Settings& next)
    {
        if (next.role == settings.role && next.peers == settings.peers && next.port == settings.port)
        {
            settings = next;
            refreshAlarm();
            changed();
            return;
        }

        start (next);
    }

    void stop()
    {
        wasSendingAtStop = sends (status.state);
        stopTimer();
        link.stop();
        status.linked = false;
    }

    const Status& getStatus() const noexcept    { return status; }
    const Settings& getSettings() const noexcept { return settings; }

    /** An operator's command. Returns why it was refused, or nullptr when done. */
    const char* command (Command what)
    {
        const auto outcome = onCommand (status.role, status.state, status.linked, what);

        if (outcome.refused())
        {
            WFSLogger::getInstance().logWarning ("Pair: " + juce::String (toString (what)) + " refused: " + outcome.refusal);
            return outcome.refusal;
        }

        // The order matters to the other machine: what it is asked, then what this one does
        if (outcome.askPeerToHold)   sendAsk ("hold");
        if (outcome.askPeerToLead)   sendAsk ("lead");

        setState (outcome.state, toString (what));
        return nullptr;
    }

    /** This machine applied something of its own while it sends: a control
        message, an edit. From then on it has something to lose, and no longer
        steps down for a machine that is already at work. */
    void noteActed() noexcept
    {
        if (sends (status.state))
            acted = true;
    }

    /** The leader's half of the stream: one control message this machine is
        about to act on goes to the one that follows it. Message thread; does
        nothing unless this machine leads a linked pair. Never waits. */
    void stream (const juce::MemoryBlock& bytes, const juce::String& senderIP, int senderPort, int port, bool tcp)
    {
        if (! status.linked || status.state != State::leading)
            return;

        const auto frame = StreamCodec::encode (static_cast<juce::int32> (++streamCounter), senderIP, senderPort, port, tcp,
                                                bytes.getData(), bytes.getSize());
        if (link.sendFrame (frame.getData(), frame.getSize(), announcedConnection))
            ++streamedTotal;
    }

    /** The follower's half: a record of the leader's stream, ON THE LINK'S
        THREAD. Set once, before start(). Returns whether it was taken (it is
        not when this machine does not follow). */
    std::function<bool (const StreamRecord&)> onStreamRecord;

    juce::uint64 getStreamedTotal() const noexcept          { return streamedTotal; }
    juce::uint64 getStreamTakenTotal() const noexcept       { return streamTaken.load(); }
    juce::uint64 getStreamGapsTotal() const noexcept        { return streamGaps.load(); }

    /** Called after anything in the status changed. */
    std::function<void()> onChanged;

    /** What the seat asks of the network side (OSCManager::setPairSeat), at
        start and whenever one of the two changes.
        holds: this machine does not send (it follows, or it waits).
        follows: it acts on the other machine's stream only.
        replaySinceMs: for a machine that stops following, the last moment the
        other one is known to have been at work (the clock of
        juce::Time::getMillisecondCounter): what the controllers sent here
        since then is this machine's to act on. */
    std::function<void (bool holds, bool follows, juce::uint32 replaySinceMs)> onSeat;

private:
    static constexpr int beatIntervalMs = 20;

    bool isFresh() const noexcept { return ! everLinked && ! acted; }

    //==========================================================================
    // The link's own thread: the stream's records end here, read from their bytes
    bool rawFrameOnLinkThread (const char* data, int size)
    {
        if (! StreamCodec::isRecord (data, size))
            return false;

        lastHeardMs.store (juce::Time::getMillisecondCounter());

        StreamRecord record;
        if (! StreamCodec::decode (data, size, record))
        {
            ++streamGaps;
            return true;    // a record that does not read: dropped, and counted as one missing
        }

        // The counter goes up by one. One seen already is dropped; a jump is
        // records that never came, which only the show check can mend (R5).
        if (streamCounterKnown)
        {
            const auto step = static_cast<juce::int32> (static_cast<juce::uint32> (record.counter)
                                                        - static_cast<juce::uint32> (lastStreamCounter));
            if (step <= 0)
                return true;
            if (step > 1)
                streamGaps += static_cast<juce::uint64> (step - 1);
        }

        streamCounterKnown = true;
        lastStreamCounter = record.counter;

        // A controller on the leader's own computer: the leader saw it under
        // a loopback address, this machine sees it under the leader's
        if (record.senderIP.startsWith ("127."))
            record.senderIP = link.getPeerAddress();

        if (onStreamRecord && onStreamRecord (record))
            ++streamTaken;
        return true;
    }

    // The link's own thread: every frame counts as heard, the beats end here
    bool frameOnLinkThread (const juce::OSCMessage& message)
    {
        const auto now = juce::Time::getMillisecondCounter();
        const auto address = message.getAddressPattern().toString();
        lastHeardMs.store (now);

        // Each connection's stream counts from where its leader is
        if (address == "/pair/hello")
            streamCounterKnown = false;

        if (address == "/pair/beat")
            return true;

        // When the other machine said what changes the seat: the message
        // thread acts on it a moment later, and the gate opens from here
        if (address == "/pair/ask" || address == "/pair/hold" || address == "/pair/lead")
            seatFrameMs.store (now);
        return false;
    }

    void handleConnection (bool connected, const juce::String& peer, int connection)
    {
        // What the link's thread queued for a connection that is gone by now
        // is not about the one there is: a held-up message thread can find
        // several waiting, the hello of one would go out on the next
        if (connected ? connection != link.currentConnection() : connection != announcedConnection)
            return;

        connectionAnnounced = connected;
        announcedConnection = connected ? connection : 0;

        if (connected)
        {
            connectedAtMs = juce::Time::getMillisecondCounter();
            lastHeardMs.store (connectedAtMs);
            status.peer = peer;
            helloHeard = false;

            juce::OSCMessage hello ("/pair/hello");
            hello.addInt32 (Link::protocolVersion);
            hello.addString (ProjectInfo::versionString);
            hello.addString (toString (status.role));
            hello.addInt32 (sends (status.state) ? 1 : 0);
            hello.addInt32 (isFresh() ? 1 : 0);
            hello.addInt32 (ownUdpPort);
            hello.addInt32 (ownQueryPort);
            link.send (hello, announcedConnection);

            // What this side declared: the seat is worked out from the two declarations
            helloSaid = { sends (status.state), isFresh() };
            return;
        }

        if (status.linked)
            linkLost ("the connection ended");
        else
            status.peer.clear();

        changed();
    }

    void handleMessage (const juce::OSCMessage& message, int connection)
    {
        if (connection != announcedConnection)
            return;     // from a connection that is gone

        const auto address = message.getAddressPattern().toString();

        auto text = [&message] (int i) { return i < message.size() && message[i].isString() ? message[i].getString() : juce::String(); };
        auto number = [&message] (int i) { return i < message.size() && message[i].isInt32() ? message[i].getInt32() : 0; };

        if (address == "/pair/hello")
        {
            const int version = number (0);
            const auto peerRole = roleFromString (text (2));

            if (version != Link::protocolVersion)
            {
                refuseLink (Alarm::linkVersion,
                            "it speaks link version " + juce::String (version) + ", this one " + juce::String (Link::protocolVersion)
                                + ": update both to the same version");
                return;
            }

            if (peerRole == status.role || peerRole == Role::none)
            {
                refuseLink (Alarm::sameRole,
                            "it is set as " + juce::String (toString (peerRole)) + ", as this one is: one must be the main, one the backup");
                return;
            }

            refusal = Alarm::none;
            lastRefusalLogged.clear();

            helloHeard = true;
            status.linked = true;
            status.peerSending = number (3) != 0;
            peerUdpPort = number (5);
            peerQueryPort = number (6);

            const Side peerSaid { status.peerSending, number (4) != 0 };
            const auto seat = atLinkUp (status.role, helloSaid, peerSaid);
            everLinked = true;

            WFSLogger::getInstance().logInfo ("Pair: linked to " + status.peer + " (WFS-DIY " + text (1) + ", "
                                              + toString (peerRole) + ", " + (peerSaid.sending ? "sending" : "holding") + ")");
            setState (seat, "link up", true);
            changed();
            return;
        }

        if (! status.linked)
            return;     // nothing means anything before the hello

        if (address == "/pair/ask")
        {
            const auto what = text (0);
            if (what != "hold" && what != "lead")
                return;     // nothing asked: no moment kept for a later change of seat

            replaySinceMs = seatFrameMs.load();
            setState (what == "hold" ? onAskedToHold() : onAskedToLead(), "asked by the other computer");
            return;
        }

        if (address == "/pair/lead" || address == "/pair/hold")
        {
            replaySinceMs = seatFrameMs.load();
            status.peerSending = address == "/pair/lead";
            WFSLogger::getInstance().logInfo ("Pair: the other computer " + juce::String (status.peerSending ? "sends" : "holds")
                                              + " now (" + text (0) + ")");
            setState (atPeerSaid (status.role, status.state, status.peerSending), "the other computer's seat");
            changed();
        }
    }

    //==========================================================================
    void timerCallback() override
    {
        // Only a connection this thread has been told of: the link's thread
        // makes it first, and its hello is not out until handleConnection ran
        if (! link.isConnected() || ! connectionAnnounced)
            return;

        if (status.linked)
        {
            juce::OSCMessage beat ("/pair/beat");
            beat.addInt32 (static_cast<int> (++beatCounter));
            beat.addInt32 (sends (status.state) ? 1 : 0);
            link.send (beat, announcedConnection);

            // Records that never came: said once a second at most, while it lasts
            const auto gaps = streamGaps.load();
            if (gaps != streamGapsLogged
                && static_cast<juce::int32> (juce::Time::getMillisecondCounter() - streamGapsLoggedMs) > 1000)
            {
                WFSLogger::getInstance().logWarning ("Pair: " + juce::String (static_cast<juce::int64> (gaps - streamGapsLogged))
                                                     + " record(s) of the other computer's stream are missing");
                streamGapsLogged = gaps;
                streamGapsLoggedMs = juce::Time::getMillisecondCounter();
            }
        }

        // The last frame first, then the clock: the link's thread can store a
        // later time while this runs, and "now - later" as an unsigned number
        // is four billion milliseconds of silence. Signed, it is none.
        const auto heard = lastHeardMs.load();
        const auto now = juce::Time::getMillisecondCounter();
        const auto silentMs = static_cast<juce::int32> (now - heard);

        if (status.linked)
        {
            if (silentMs > settings.timeoutMs)
            {
                linkLost ("silent for " + juce::String (settings.timeoutMs) + " ms");
                link.dropConnection();
                changed();
            }
        }
        else if (! helloHeard && static_cast<juce::int32> (now - connectedAtMs) > juce::jmax (2000, settings.timeoutMs))
        {
            // Something connected and never said hello: not the other machine
            connectedAtMs = now;
            link.dropConnection();
        }
    }

    void refuseLink (Alarm kind, const juce::String& why)
    {
        // Said once for the same peer and reason: it dials again every second
        const auto said = status.peer + "|" + why;
        if (said != lastRefusalLogged)
            WFSLogger::getInstance().logWarning ("Pair: " + status.peer + " is not taken as the other computer: " + why);
        lastRefusalLogged = said;
        refusal = kind;
        refusalText = "The other computer is not taken: " + why;
        helloHeard = true;      // heard, and refused: no retry storm on the timer
        refreshAlarm();
        link.dropConnection();
        changed();
    }

    void linkLost (const juce::String& why)
    {
        // What the controllers sent here since the other machine was last
        // heard is this one's to act on: nobody else did
        replaySinceMs = lastHeardMs.load();

        status.linked = false;
        status.peerSending = false;
        WFSLogger::getInstance().logWarning ("Pair: link to " + status.peer + " lost (" + why + ")");
        status.peer.clear();
        setState (atLinkLost (status.state), "link lost");
    }

    void sendAsk (const char* what)
    {
        juce::OSCMessage ask ("/pair/ask");
        ask.addString (what);
        link.send (ask, announcedConnection);
    }

    /** The other machine is told whenever this one starts or stops sending,
        except for the seat both worked out from the same two hellos. */
    void setState (State next, const juce::String& why, bool fromHello = false)
    {
        const bool wasSending = sends (status.state);
        const bool differs = next != status.state;
        status.state = next;
        refreshAlarm();

        // From where the gate opens: what the caller knows, else now
        const auto since = replaySinceMs.value_or (juce::Time::getMillisecondCounter());
        replaySinceMs.reset();
        saySeat (since);

        if (! differs)
            return;

        logSeat (why);

        if (status.linked && ! fromHello && wasSending != sends (next))
        {
            juce::OSCMessage said (sends (next) ? "/pair/lead" : "/pair/hold");
            said.addString (why);
            link.send (said, announcedConnection);
        }

        changed();
    }

    void saySeat (juce::uint32 sinceMs)
    {
        const bool paired = status.role != Role::none;
        const bool holds = paired && ! sends (status.state);
        const bool follows = paired && status.state == State::following;

        if (seatSaid && holds == saidHolds && follows == saidFollows)
            return;

        seatSaid = true;
        saidHolds = holds;
        saidFollows = follows;

        if (onSeat)
            onSeat (holds, follows, sinceMs);
    }

    void refreshAlarm()
    {
        auto set = [this] (Alarm kind, const juce::String& text) { status.alarmKind = kind; status.alarm = text; };

        if (status.role == Role::none)                  set (Alarm::none, {});
        else if (status.state == State::bothSending)    set (Alarm::twoMains, "Two mains! Both computers are sending.");
        else if (refusal != Alarm::none && ! status.linked)
                                                        set (refusal, refusalText);
        else if (status.role == Role::backup && settings.peers.isEmpty())
                                                        set (Alarm::noPeerAddress, "A backup needs the address of its main.");
        else if (status.state == State::waiting)        set (Alarm::waiting, "Waiting for the main. This computer sends nothing.");
        else if (status.state == State::alone && everLinked)
                                                        set (Alarm::peerLost, "The other computer is lost. This one is sending.");
        else                                            set (Alarm::none, {});
    }

    void logSeat (const juce::String& why)
    {
        WFSLogger::getInstance().logInfo ("Pair: " + describe (status.role, status.state) + " [" + toString (status.state) + "] (" + why + ")");
    }

    void changed()
    {
        if (onChanged)
            onChanged();
    }

    Settings settings;
    Status status;
    Link link;

    bool everLinked = false;        // the other machine was met since launch
    bool acted = false;             // something of this machine's own was applied
    bool helloHeard = false;
    Alarm refusal = Alarm::none;        // why the peer that last dialled was not taken
    juce::String refusalText;
    bool connectionAnnounced = false;   // handleConnection (true) ran for the connection there is
    int announcedConnection = 0;        // its number (Link::currentConnection)
    bool wasSendingAtStop = false;      // what this machine did when its settings were last changed
    juce::String lastRefusalLogged;
    Side helloSaid;
    juce::uint32 connectedAtMs = 0;
    juce::uint32 beatCounter = 0;
    std::atomic<juce::uint32> lastHeardMs { 0 };
    std::atomic<juce::uint32> seatFrameMs { 0 };    // when the peer's last /pair/ask, hold or lead arrived
    std::optional<juce::uint32> replaySinceMs;      // for the next change of seat: from where the gate opens
    bool seatSaid = false, saidHolds = false, saidFollows = false;

    // The stream. The leader's counter is the message thread's; what the
    // follower keeps of it is the link's thread's alone.
    juce::uint32 streamCounter = 0;
    juce::uint64 streamedTotal = 0;
    bool streamCounterKnown = false;                // link's thread
    juce::int32 lastStreamCounter = 0;              // link's thread
    std::atomic<juce::uint64> streamTaken { 0 }, streamGaps { 0 };
    juce::uint64 streamGapsLogged = 0;
    juce::uint32 streamGapsLoggedMs = 0;

    int ownUdpPort = 0, ownQueryPort = 0;
    int peerUdpPort = 0, peerQueryPort = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Manager)
};

} // namespace Pair
