#pragma once

#include <JuceHeader.h>
#include <atomic>
#include <functional>

#include "PairLink.h"
#include "PairSeat.h"
#include "../../AppSettings.h"
#include "../../Helpers/LaunchOptions.h"
#include "../../WFSLogger.h"

/**
    A main and a backup processor: this machine's part in the pair.

    Holds the settings (the computer's, never the show's), the link to the other
    machine and the seat, and says what it is and what it does. Stage R1 of
    Documentation/redundancy-plan.md: the two find each other and agree on who
    sends. What a machine that holds does about it (the gate, the hold, the
    stream) comes with the stages after; until then the seat is shown and logged,
    and nothing else depends on it.

    On the message thread, except where said.

    The frames of this stage (wire W1):
      /pair/hello ,issiiii  link version, app version, role, sending, fresh,
                            UDP receive port, OSCQuery port
      /pair/beat  ,ii       counter, sending: every 20 ms, both ways
      /pair/lead  ,s        "I send now", and why
      /pair/hold  ,s        "I hold now", and why
      /pair/ask   ,s        "hold" or "lead": an operator's command on the other
                            machine, for this one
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
        --role=main|backup|none, --peer="host[:port] host2", --link-port=N,
        --link-timeout=seconds. */
    static Settings load()
    {
        Settings s;
        s.role = roleFromString (AppSettings::getPairRole());
        s.peers = juce::StringArray::fromTokens (AppSettings::getPairPeers(), " ,;", "");
        s.port = AppSettings::getPairPort();
        s.timeoutMs = AppSettings::getPairTimeoutMs();
        s.takePatch = AppSettings::getPairTakePatch();

        const auto& launch = LaunchOptions::ofThisLaunch();

        if (launch.values.containsKey ("role"))
            s.role = roleFromString (launch.values["role"]);
        if (launch.values.containsKey ("peer"))
            s.peers = juce::StringArray::fromTokens (launch.values["peer"], " ,;", "");
        if (launch.values.containsKey ("link-port"))
            s.port = launch.values["link-port"].getIntValue();
        if (launch.values.containsKey ("link-timeout"))
            s.timeoutMs = juce::roundToInt (launch.values["link-timeout"].getDoubleValue() * 1000.0);

        s.peers.removeEmptyStrings();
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
        link.onFrameOnLinkThread = [this] (const juce::OSCMessage& m) { return frameOnLinkThread (m); };
        link.onMessage = [this] (const juce::OSCMessage& m) { handleMessage (m); };
        link.onConnection = [this] (bool connected, const juce::String& peer) { handleConnection (connected, peer); };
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
        everLinked = false;
        acted = false;
        refusal = Alarm::none;
        refusalText.clear();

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

    void stop()
    {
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

    /** Called after anything in the status changed. */
    std::function<void()> onChanged;

private:
    static constexpr int beatIntervalMs = 20;

    bool isFresh() const noexcept { return ! everLinked && ! acted; }

    //==========================================================================
    // The link's own thread: every frame counts as heard, the beats end here
    bool frameOnLinkThread (const juce::OSCMessage& message)
    {
        lastHeardMs.store (juce::Time::getMillisecondCounter());
        return message.getAddressPattern().toString() == "/pair/beat";
    }

    void handleConnection (bool connected, const juce::String& peer)
    {
        connectionAnnounced = connected;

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
            link.send (hello);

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

    void handleMessage (const juce::OSCMessage& message)
    {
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
            if (what == "hold")         setState (onAskedToHold(), "asked by the other computer");
            else if (what == "lead")    setState (onAskedToLead(), "asked by the other computer");
            return;
        }

        if (address == "/pair/lead" || address == "/pair/hold")
        {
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

        const auto now = juce::Time::getMillisecondCounter();

        if (status.linked)
        {
            juce::OSCMessage beat ("/pair/beat");
            beat.addInt32 (static_cast<int> (++beatCounter));
            beat.addInt32 (sends (status.state) ? 1 : 0);
            link.send (beat);

            if (now - lastHeardMs.load() > static_cast<juce::uint32> (settings.timeoutMs))
            {
                linkLost ("silent for " + juce::String (settings.timeoutMs) + " ms");
                link.dropConnection();
                changed();
            }
        }
        else if (! helloHeard && now - connectedAtMs > static_cast<juce::uint32> (juce::jmax (2000, settings.timeoutMs)))
        {
            // Something connected and never said hello: not the other machine
            connectedAtMs = now;
            link.dropConnection();
        }
    }

    void refuseLink (Alarm kind, const juce::String& why)
    {
        WFSLogger::getInstance().logWarning ("Pair: " + status.peer + " is not taken as the other computer: " + why);
        refusal = kind;
        refusalText = "The other computer is not taken: " + why;
        helloHeard = true;      // heard, and refused: no retry storm on the timer
        refreshAlarm();
        link.dropConnection();
        changed();
    }

    void linkLost (const juce::String& why)
    {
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
        link.send (ask);
    }

    /** The other machine is told whenever this one starts or stops sending,
        except for the seat both worked out from the same two hellos. */
    void setState (State next, const juce::String& why, bool fromHello = false)
    {
        const bool wasSending = sends (status.state);
        const bool differs = next != status.state;
        status.state = next;
        refreshAlarm();

        if (! differs)
            return;

        logSeat (why);

        if (status.linked && ! fromHello && wasSending != sends (next))
        {
            juce::OSCMessage said (sends (next) ? "/pair/lead" : "/pair/hold");
            said.addString (why);
            link.send (said);
        }

        changed();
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
    Side helloSaid;
    juce::uint32 connectedAtMs = 0;
    juce::uint32 beatCounter = 0;
    std::atomic<juce::uint32> lastHeardMs { 0 };

    int ownUdpPort = 0, ownQueryPort = 0;
    int peerUdpPort = 0, peerQueryPort = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Manager)
};

} // namespace Pair
