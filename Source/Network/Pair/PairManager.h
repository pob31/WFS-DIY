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

    THE LINK DOES NOT DEPEND ON THE MESSAGE THREAD. The hello is said by the
    link's thread the moment a connection is made, and the beats by its
    writer, from what this class keeps in atomics. A machine that is opening a
    show, or laying a window out, for longer than the timeout is still there:
    it was found with two real computers that a link beaten from the message
    thread fell at every such moment, and left two mains behind. Each beat
    says how long ago the message thread last ran, which is the last moment
    that machine can have acted on anything.

    The frames of this stage (wire W1):
      /pair/hello ,issiiii  link version, app version, role, sending, fresh,
                            UDP receive port, OSCQuery port
      /pair/beat  ,iii      counter, sending, milliseconds since this machine's
                            message thread last ran: every 20 ms, both ways
      /pair/lead  ,s        "I send now", and why
      /pair/hold  ,s        "I hold now", and why
      /pair/ask   ,s        "hold" or "lead": an operator's command on the other
                            machine, for this one
      /pair/osc   ,isiiib   the stream (stage R3, PairStream.h): one control
                            message the leader acted on, for the one that follows
      /pair/tree  ,ib       the mirror (stage R4, PairTreeMirror.h): local
                            edits of one machine's state, for the other; both ways
      /pair/cmd   ,is...    the same for what is not in the state tree: counter,
                            a name, its numbers (sendCommand)
      /pair/file  ,issb     a show file one machine wrote or removed: counter,
                            "put" or "delete", its path inside the show's
                            folder, its bytes packed
      /pair/seat  ,iiiisb   the whole show, from the leader (stage R5,
                            PairShow.h): counter, part, parts, array mutes and
                            switches as bits, the show folder's name, bytes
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
enum class Alarm { none, twoMains, waiting, peerLost, sameRole, linkVersion, noPeerAddress, peerStalled, differs, cannotListen, peerSilent };

/** Why the computer that follows makes no sound while the one that leads does. */
enum class PeerSilence { none, deviceGone, switchedOff, noSound };

inline juce::String describe (PeerSilence silence, const juce::String& device)
{
    switch (silence)
    {
        case PeerSilence::deviceGone:   return "The other computer makes no sound: its audio interface (" + device + ") is gone.";
        case PeerSilence::switchedOff:  return "Processing was switched off on the other computer: it would take over in silence.";
        case PeerSilence::noSound:      return "The other computer makes no sound: its processing does not run.";
        case PeerSilence::none:         break;
    }
    return {};
}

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

    // Whether the two hold the same show (stage R5). On the one that follows:
    // what it found. On the one that leads: what the other one told it.
    // Go.dot's words for its own pair: "in step" is the live state, "show
    // match" is the show itself (its folder, its media files).
    int inStep = -1;                // 1 yes, 0 no, -1 not known (not compared yet: one of the two is not at rest)
    juce::String differs;           // the sections that differ, when they do
    bool showMatch = true;          // the same show folder, and every media file of the leader's
    juce::String showDiffers;       // what is not, in one sentence
    int peerInStep = -1;
    juce::String peerDiffers;
    int peerShowMatch = -1;
    juce::String peerShowDiffers;
    int peerProcessing = -1;        // the other machine's audio engine runs: 1, 0, -1 not known
    PeerSilence peerSilence = PeerSilence::none;    // for some seconds now
    juce::String peerSilentDevice;  // the interface it has lost, for deviceGone
    bool differsToo = false;        // the alarm is about that, and the shows have differed for long enough for one as well

    // Where the other machine takes its control messages (stage R7): for the
    // controllers that are told where both processors are
    juce::String peerHost;
    int peerUdpPort = 0, peerQueryPort = 0;

    /** What is not the same on the two, as the one that follows found it or
        told it: the live state first, then the show itself. Empty when all is. */
    juce::String whatDiffers() const
    {
        const bool follows = state == State::following;
        const auto& live = follows ? differs : peerDiffers;
        const auto& show = follows ? showDiffers : peerShowDiffers;
        const int in = follows ? inStep : peerInStep;
        return in == 0 && live.isNotEmpty() ? live : show;
    }

    bool paired() const noexcept    { return role != Role::none; }
    bool sending() const noexcept   { return sends (state); }
};

class Manager : private juce::Timer
{
public:
    Manager()
    {
        link.onHelloOnLinkThread = [this] (int connection) { return helloOnLinkThread (connection); };
        link.onBeatOnWriterThread = [this] { return beatOnWriterThread(); };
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
    void setOwnPorts (const juce::String& controlHost, int udpReceivePort, int oscQueryPort)
    {
        // Said again at once when it changes (`/pair/ports`, from the timer)
        if (controlHost != ownHost || ownUdpPort.load() != udpReceivePort || ownQueryPort.load() != oscQueryPort)
            portsSaidMs = 0;

        ownHost = controlHost;
        ownUdpPort.store (udpReceivePort);
        ownQueryPort.store (oscQueryPort);
        ownPortsKnown = true;
    }

    /** When this machine's seat last changed (juce::Time::getMillisecondCounter), 0 never. */
    juce::uint32 getSeatChangedMs() const noexcept      { return seatChangedMs; }

    void start (const Settings& toUse)
    {
        // What was done here before this computer was made the backup of
        // another is what the operator gives up by making it one
        if (settings.role == Role::none && toUse.role == Role::backup && ! everLinked)
            acted = false;

        stop();
        differsSinceMs = 0;
        differsAlarmed = false;

        settings = toUse;
        status = Status();
        status.role = settings.role;
        status.state = atLaunch (settings.role);
        refusal = Alarm::none;
        refusalText.clear();
        connectionAnnounced = false;
        announcedConnection = 0;
        relinking = false;

        // everLinked and acted are kept: they are the machine's since it was
        // launched, not this start's. A main that changes one of its settings
        // while it carries the show must not come back fresh and step down.
        if (acted || everLinked)
            status.state = settings.role == Role::none ? State::alone
                         : wasSendingAtStop ? State::alone : atLaunch (settings.role);

        saySeat (juce::Time::getMillisecondCounter());
        roleSaid.store (settings.role);
        publishSaid();
        messageThreadRanMs.store (juce::Time::getMillisecondCounter());

        startedMs = juce::Time::getMillisecondCounter();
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
        // Other addresses among which is the one it is linked to: writing the
        // backup's address down on a main that has its backup breaks nothing
        const auto linkedTo = link.getPeerAddress();
        const bool sameLink = next.peers == settings.peers
                              || (status.linked && (Link::isOneOf (next.peers, linkedTo) || (next.role == Role::main && next.peers.isEmpty())));

        if (next.role == settings.role && next.port == settings.port && sameLink)
        {
            link.setPeers (next.peers);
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
        // A break being mended: the seats are held as they were until the new
        // connection's hello, which would undo whatever was decided now
        if (relinking)
        {
            WFSLogger::getInstance().logWarning ("Pair: " + juce::String (toString (what))
                                                 + " refused: the link is being made again, try in a moment");
            return "not-linked";
        }

        // A machine that stops following acts on what arrived since the other
        // one last acted, which is "now" unless that one is held up
        if (status.linked && status.state == State::following)
            replaySinceMs = peerActedAtMs.load();

        auto outcome = onCommand (status.role, status.state, status.linked, what);

        // Handed to a machine that acts on nothing, the show would have nobody
        if (what == Command::handOver && ! outcome.refused() && peerStalledSaid)
            outcome.refusal = "peer-stalled";

        if (outcome.refused())
        {
            replaySinceMs.reset();
            WFSLogger::getInstance().logWarning ("Pair: " + juce::String (toString (what)) + " refused: " + outcome.refusal);
            return outcome.refusal;
        }

        // The order matters to the other machine: what it is asked, then what this one does
        if (outcome.askPeerToHold)   sendAsk ("hold");
        if (outcome.askPeerToLead)   sendAsk ("lead");

        // An operator gave the show to this machine: it is at work, and does not
        // step down for one that is switched on later
        if (sends (outcome.state))
            acted = true;

        setState (outcome.state, toString (what));
        return nullptr;
    }

    /** This machine applied something of its own while it sends: a control
        message, an edit. From then on it has something to lose, and no longer
        steps down for a machine that is already at work.

        `heard`: something of the network. A main that is started again in the
        middle of a show hears its controllers before its backup has dialled it,
        and would come back as a second main: what it hears counts once it has
        listened for as long as a backup with two addresses takes between two
        tries. (Its backup acts on the same messages meanwhile.) */
    void noteActed (bool heard = false) noexcept
    {
        if (heard && status.role == Role::main && ! everLinked && ! connectionAnnounced
            && static_cast<juce::int32> (juce::Time::getMillisecondCounter() - startedMs) < heardCountsAfterMs)
            return;

        if (sends (status.state) && ! acted)
        {
            acted = true;
            publishSaid();
        }
    }

    /** The leader's half of the stream: one control message this machine is
        about to act on goes to the one that follows it. Message thread; does
        nothing unless this machine leads a linked pair. Never waits. */
    void stream (const juce::MemoryBlock& bytes, const juce::String& senderIP, int senderPort, int port, bool tcp)
    {
        if (status.state != State::leading || ! (status.linked || relinking))
            return;

        // The local edits made before this message go before it
        flushTree();

        // While a break is being mended the records go on the connection
        // there is: the other machine still follows, and takes them
        const auto frame = StreamCodec::encode (static_cast<juce::int32> (++streamCounter), senderIP, senderPort, port, tcp,
                                                bytes.getData(), bytes.getSize());
        if (link.sendFrame (frame.getData(), frame.getSize(), relinking ? link.currentConnection() : announcedConnection))
            ++streamedTotal;
    }

    /** The mirror (stage R4): a local edit of this machine's state, for the
        other one. Message thread. Kept for a moment and sent in batches (a
        snapshot recalled at the screen is thousands of them); nothing unless
        the pair is linked with one machine sending. */
    void sendTree (const juce::MemoryBlock& change)
    {
        if (! mirrors())
            return;

        const auto size = static_cast<juce::uint32> (change.getSize());
        const char length[4] = { static_cast<char> (size >> 24), static_cast<char> (size >> 16),
                                 static_cast<char> (size >> 8), static_cast<char> (size) };
        treeBatch.write (length, 4);
        treeBatch.write (change.getData(), change.getSize());

        if (treeBatch.getDataSize() >= treeBatchBytes)
            flushTree();
    }

    /** Whether local edits are taken now (see mirrors). Message thread. */
    bool mirrorsNow() const noexcept { return mirrors(); }

    /** A frame beside the counted records: the leader's summary of its show
        and the verdict of the one that follows (stage R5). Said twice a
        second, each one whole: one that is lost is the next one. Message
        thread; nothing while there is no settled link. */
    bool sendBeside (const juce::OSCMessage& message)
    {
        return status.linked && ! relinking && link.send (message, announcedConnection);
    }

    /** `/pair/summary` and `/pair/verdict` of the other machine. Message thread. */
    std::function<void (const juce::OSCMessage&)> onStepFrame;

    /** `/pair/presses` of the other machine: what is pressed at its screen,
        each control as its place in the window (the second seat). Beside the
        counted records, whole each time, both ways. Message thread. */
    std::function<void (const juce::OSCMessage&)> onPressFrame;

    /** What this machine found when it compared (the one that follows), and
        what the other one said it found (the one that leads). */
    void setStep (int inStep, const juce::String& differs, bool showMatch, const juce::String& showDiffers)
    {
        if (status.inStep == inStep && status.differs == differs && status.showMatch == showMatch && status.showDiffers == showDiffers)
            return;
        status.inStep = inStep;
        status.differs = differs;
        status.showMatch = showMatch;
        status.showDiffers = showDiffers;
        noteDiffering();
        changed();
    }

    void setPeerStep (int inStep, const juce::String& differs, int showMatch, const juce::String& showDiffers, int processing)
    {
        if (status.peerInStep == inStep && status.peerDiffers == differs && status.peerShowMatch == showMatch
            && status.peerShowDiffers == showDiffers && status.peerProcessing == processing)
            return;
        status.peerInStep = inStep;
        status.peerDiffers = differs;
        status.peerShowMatch = showMatch;
        status.peerShowDiffers = showDiffers;
        status.peerProcessing = processing;
        noteDiffering();
        changed();
    }

    void setPeerSilence (PeerSilence silence, const juce::String& device)
    {
        if (status.peerSilence == silence && status.peerSilentDevice == device)
            return;
        status.peerSilence = silence;
        status.peerSilentDevice = device;
        refreshAlarm();
        changed();
    }

    /** Sends what sendTree has kept. Also from the timer, every 20 ms, and
        before a record of the stream so that the two stay in order. */
    void flushTree()
    {
        if (treeBatch.getDataSize() == 0)
            return;

        if (mirrors())
        {
            const auto frame = TreeCodec::encode (static_cast<juce::int32> (++streamCounter),
                                                  treeBatch.getData(), treeBatch.getDataSize());
            if (link.sendFrame (frame.getData(), frame.getSize(), relinking ? link.currentConnection() : announcedConnection))
                ++treeBatchesSent;
        }

        treeBatch.reset();
    }

    /** A batch of the other machine's local edits, a command or a file of
        its, ON THE LINK'S THREAD: the whole frame, for the queue that keeps
        it in order with the stream. Set once, before start(). */
    std::function<void (const juce::MemoryBlock& frame)> onTreeRecord;

    /** Something one machine did that is not in the state tree, for the
        other one to do too (stage R4): `fill` adds what follows the counter.
        In order with the local edits and the stream. Message thread; nothing
        unless the pair is linked with one machine sending. */
    template <typename Fill>
    bool sendCommand (const char* address, Fill&& fill)
    {
        if (! mirrors())
            return false;

        flushTree();

        juce::OSCMessage message (address);
        message.addInt32 (static_cast<juce::int32> (++streamCounter));
        fill (message);

        const auto frame = spatcore::control::osc::OSCSerializer::serializeMessage (message);
        return link.sendFrame (frame.getData(), frame.getSize(), relinking ? link.currentConnection() : announcedConnection);
    }

    juce::uint64 getTreeBatchesSentTotal() const noexcept   { return treeBatchesSent; }

    /** The follower's half: a record of the leader's stream, ON THE LINK'S
        THREAD. Set once, before start(). Returns whether it was taken (it is
        not when this machine does not follow). */
    std::function<bool (const StreamRecord&)> onStreamRecord;

    juce::uint64 getStreamedTotal() const noexcept          { return streamedTotal; }
    juce::uint64 getStreamTakenTotal() const noexcept       { return streamTaken.load(); }
    juce::uint64 getStreamGapsTotal() const noexcept        { return streamGaps.load(); }

    /** Breaks mended while this machine followed: records may be missing after each. */
    int getStreamBreaksTotal() const noexcept               { return streamBreaks; }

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

    /** Local edits travel while the two are a pair with one that sends: from
        the leader down and from the follower up. Not between two mains, each
        of which keeps its own. */
    bool mirrors() const noexcept
    {
        return (status.linked || relinking) && (status.state == State::leading || status.state == State::following);
    }

    /** What the hello and the beats say of this machine, for the threads that
        say it. After anything it is made of has changed. */
    void publishSaid() noexcept
    {
        sendingNow.store (sends (status.state));
        freshNow.store (isFresh());
        takesTree.store (status.state == State::leading || status.state == State::following);
    }

    //==========================================================================
    // The link's own thread: the hello of a connection just made
    juce::MemoryBlock helloOnLinkThread (int connection)
    {
        const bool sending = sendingNow.load();
        const bool fresh = freshNow.load();

        juce::OSCMessage hello ("/pair/hello");
        hello.addInt32 (Link::protocolVersion);
        hello.addString (ProjectInfo::versionString);
        hello.addString (toString (roleSaid.load()));
        hello.addInt32 (sending ? 1 : 0);
        hello.addInt32 (fresh ? 1 : 0);
        hello.addInt32 (ownUdpPort.load());
        hello.addInt32 (ownQueryPort.load());

        // What this side declared on that connection: the seat is worked out
        // from the two declarations, by the message thread when it gets there
        saidOnConnection.store ((static_cast<juce::uint64> (static_cast<juce::uint32> (connection)) << 2)
                                | (sending ? 2u : 0u) | (fresh ? 1u : 0u));

        return spatcore::control::osc::OSCSerializer::serializeMessage (hello);
    }

    // The writer's thread: the beat
    juce::MemoryBlock beatOnWriterThread()
    {
        const auto age = static_cast<juce::int32> (juce::Time::getMillisecondCounter() - messageThreadRanMs.load());

        juce::OSCMessage beat ("/pair/beat");
        beat.addInt32 (static_cast<juce::int32> (++beatCounter));
        beat.addInt32 (sendingNow.load() ? 1 : 0);
        beat.addInt32 (juce::jmax (0, age));
        return spatcore::control::osc::OSCSerializer::serializeMessage (beat);
    }

    //==========================================================================
    // The link's own thread: the stream's records end here, read from their bytes
    /** The counter of the records goes up by one, for the stream and the
        mirror together. False for one seen already; a jump is records that
        never came, which only the show check can mend (R5). */
    bool countRecord (juce::int32 counter)
    {
        if (streamCounterKnown)
        {
            const auto step = static_cast<juce::int32> (static_cast<juce::uint32> (counter)
                                                        - static_cast<juce::uint32> (lastStreamCounter));
            if (step <= 0)
                return false;
            if (step > 1)
                streamGaps += static_cast<juce::uint64> (step - 1);
        }

        streamCounterKnown = true;
        lastStreamCounter = counter;
        return true;
    }

    bool rawFrameOnLinkThread (const char* data, int size)
    {
        if (TreeCodec::isRecord (data, size))
        {
            lastHeardMs.store (juce::Time::getMillisecondCounter());

            juce::int32 counter = 0;
            const char* batch = nullptr;
            int batchSize = 0;

            if (! TreeCodec::decode (data, size, counter, batch, batchSize))
                ++streamGaps;
            else if (countRecord (counter) && takesTree.load() && onTreeRecord)
                onTreeRecord (juce::MemoryBlock (data, static_cast<size_t> (size)));
            return true;
        }

        // A command or a file: rare, and read as the OSC message it is
        if ((size > 10 && std::memcmp (data, "/pair/cmd", 10) == 0) || (size > 11 && std::memcmp (data, "/pair/file", 11) == 0)
            || (size > 11 && std::memcmp (data, "/pair/seat", 11) == 0))
        {
            lastHeardMs.store (juce::Time::getMillisecondCounter());

            try
            {
                int pos = 0;
                const auto message = spatcore::control::osc::OSCParser::parseMessage (data, size, pos);

                if (message.size() >= 1 && message[0].isInt32() && countRecord (message[0].getInt32())
                    && takesTree.load() && onTreeRecord)
                    onTreeRecord (juce::MemoryBlock (data, static_cast<size_t> (size)));
            }
            catch (const juce::OSCFormatError&)
            {
                ++streamGaps;
            }
            return true;
        }

        if (! StreamCodec::isRecord (data, size))
            return false;

        lastHeardMs.store (juce::Time::getMillisecondCounter());

        StreamRecord record;
        if (! StreamCodec::decode (data, size, record))
        {
            ++streamGaps;
            return true;    // a record that does not read: dropped, and counted as one missing
        }

        if (! countRecord (record.counter))
            return true;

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
        {
            streamCounterKnown = false;
            peerActedAtMs.store (now);
            peerAgeMs.store (0);
            helloArrivedOn.store (link.currentConnection());    // for the watchdog: it came, whenever it is acted on
        }

        if (address == "/pair/beat")
        {
            // How long ago the other machine's message thread last ran: the
            // last moment it can have acted on anything, on this clock
            const int age = message.size() >= 3 && message[2].isInt32() ? juce::jmax (0, message[2].getInt32()) : 0;
            peerAgeMs.store (age);
            peerActedAtMs.store (now - static_cast<juce::uint32> (age));
            return true;
        }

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
            status.peer = peer;
            helloHeard = false;

            // The hello went out from the link's thread when the connection was
            // made, perhaps a while ago if this thread was busy. What it
            // declared is what the seat is worked out from, not what this
            // machine is by now: the other side worked its seat out from it.
            const auto said = saidOnConnection.load();
            helloSaid = static_cast<int> (said >> 2) == connection ? Side { (said & 2u) != 0, (said & 1u) != 0 }
                                                                    : Side { sends (status.state), isFresh() };
            return;
        }

        if (status.linked || relinking)
        {
            // A break that the link has mended already (its thread dials, or
            // is dialled, at once) is not a machine lost: the seats stay as
            // they are and the new connection's hello is waited for. What
            // this machine declared on it was said before this thread heard
            // of the break, so it is still what the seat stands on. With no
            // hello in two seconds that connection is dropped (the timer), and
            // this comes back: then the link is lost, whatever was made since.
            // Once only: something that takes connections and never says
            // hello must not keep this machine waiting for ever.
            if (! relinking && link.isConnected() && link.currentConnection() != connection)
            {
                if (status.linked)
                    WFSLogger::getInstance().logWarning ("Pair: link to " + status.peer
                                                         + " lost (the connection ended); another is made already, its hello is waited for");
                status.linked = false;
                relinking = true;
            }
            else
            {
                const bool wasLinked = status.linked;
                relinking = false;
                status.linked = true;       // for linkLost, which ends it
                linkLost (droppedForSilence != 0 ? "silent for " + juce::String (settings.timeoutMs) + " ms"
                          : juce::String (wasLinked ? "the connection ended" : "the connection ended, and the one after it"));
            }
        }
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

            // A break was mended and this machine went on following: what the
            // other one acted on while there was no connection never came.
            // Said here; mended by the show check (R5).
            if (relinking && status.state == State::following)
            {
                ++streamBreaks;
                WFSLogger::getInstance().logWarning ("Pair: the connection broke and was made again: what the other computer"
                                                     " acted on meanwhile may be missing here");
            }

            helloHeard = true;
            relinking = false;
            droppedForSilence = 0;
            lastHeardMs.store (juce::Time::getMillisecondCounter());
            status.linked = true;
            status.peerSending = number (3) != 0;

            // Where it takes its control messages comes next (`/pair/ports`):
            // not the link's address, which may be a cable between the two
            // that no controller is on
            status.peerHost.clear();
            status.peerUdpPort = 0;
            status.peerQueryPort = 0;
            portsSaidMs = 0;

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

        if (address == "/pair/summary" || address == "/pair/verdict" || address == "/pair/patch")
        {
            if (onStepFrame)
                onStepFrame (message);
            return;
        }

        if (address == "/pair/presses")
        {
            if (onPressFrame)
                onPressFrame (message);
            return;
        }

        if (address == "/pair/ports")
        {
            // Where the other machine takes its control messages: the address
            // of the network it is controlled on, which need not be the link's
            // An address a controller can be pointed at, or the link's own
            const auto host = text (0).substring (0, 64);
            const bool usable = juce::IPAddress (host).toString() == host && ! host.startsWith ("127.") && ! host.startsWith ("0.")
                                && host != "255.255.255.255";
            const auto said = usable ? host : status.peer;
            const int udp = juce::jlimit (0, 65535, number (1)), query = juce::jlimit (0, 65535, number (2));

            if (said != status.peerHost || udp != status.peerUdpPort || query != status.peerQueryPort)
            {
                status.peerHost = said;
                status.peerUdpPort = udp;
                status.peerQueryPort = query;
                WFSLogger::getInstance().logInfo ("Pair: the other computer takes its control messages at " + said + ", UDP port "
                                                  + juce::String (udp) + (query > 0 ? ", OSCQuery port " + juce::String (query)
                                                                                    : juce::String (", no OSCQuery")));
                changed();
            }
            return;
        }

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
        // This thread ran: the beats say so
        messageThreadRanMs.store (juce::Time::getMillisecondCounter());

        flushTree();

        if (const bool cannot = link.isUnableToListen(); cannot != cannotListen)
        {
            cannotListen = cannot;
            refreshAlarm();
            changed();
        }
        if (const bool another = link.isPeerAMainToo(); another != peerIsAMainToo)
        {
            peerIsAMainToo = another;
            if (another)
                WFSLogger::getInstance().logWarning ("Pair: the computer given as this main's backup is set as a main too: one must be the backup");
            refreshAlarm();
            changed();
        }

        // Only a connection this thread has been told of
        if (! link.isConnected() || ! connectionAnnounced)
            return;

        if (status.linked)
        {
            // Where this machine takes its control messages: when the link is
            // made, when it changes, and every five seconds
            const auto nowMs = juce::Time::getMillisecondCounter();
            if (! relinking && ownPortsKnown && (portsSaidMs == 0 || nowMs - portsSaidMs > 5000))
            {
                portsSaidMs = juce::jmax (juce::uint32 (1), nowMs);
                juce::OSCMessage ports ("/pair/ports");
                ports.addString (ownHost);
                ports.addInt32 (ownUdpPort.load());
                ports.addInt32 (ownQueryPort.load());
                link.send (ports, announcedConnection);
            }

            // The other machine is there and its message thread is not
            // running: it acts on nothing meanwhile. Said, and left to the
            // operator: it may be opening a show.
            const int peerAge = peerAgeMs.load();
            if (! peerStalledSaid && peerAge > stalledAfterMs)
            {
                peerStalledSaid = true;
                WFSLogger::getInstance().logWarning ("Pair: the other computer is there but has acted on nothing for "
                                                     + juce::String (peerAge / 1000.0, 1) + " s");
                refreshAlarm();
                changed();
            }
            else if (peerStalledSaid && peerAge < 500)
            {
                peerStalledSaid = false;
                WFSLogger::getInstance().logInfo ("Pair: the other computer acts again");
                refreshAlarm();
                changed();
            }

            // A difference that stays: an alarm once it has outlived the show
            // that mends most of them (asked for the moment it is seen)
            if (differsSinceMs != 0 && ! differsAlarmed && nowMs - differsSinceMs > differsAlarmAfterMs)
            {
                differsAlarmed = true;
                refreshAlarm();
                changed();
            }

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
            if (silentMs > settings.timeoutMs && status.state == State::following)
            {
                // Its connection is given up, and what comes of that decides:
                // the link's thread tries every address once, at once. With a
                // second path to the machine that leads, the seats stay; taken
                // for lost here, it was found again 150 ms later, as a second main.
                if (std::exchange (droppedForSilence, announcedConnection) != announcedConnection)
                    link.dropConnection ("the other computer was silent");
            }
            else if (silentMs > settings.timeoutMs)
            {
                linkLost ("silent for " + juce::String (settings.timeoutMs) + " ms");
                link.dropConnection ("the other computer was silent");
                changed();
            }
        }
        else if (! helloHeard && helloArrivedOn.load() != announcedConnection
                 && static_cast<juce::int32> (now - connectedAtMs)
                        > (relinking && droppedForSilence != 0 ? 500 : juce::jmax (2000, settings.timeoutMs)))   // (it was silent for its time already)
        {
            // Something connected and never said hello: not the other machine.
            // NOT a hello that came and waits for this thread to get to it: a
            // computer that is busy for two seconds as the link is made (its
            // show being opened, its audio devices listed) dropped a good
            // connection here, and was a second or two late to link for it.
            connectedAtMs = now;
            link.dropConnection ("no hello came on it");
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
        link.dropConnection ("the other computer was refused");
        changed();
    }

    void linkLost (const juce::String& why)
    {
        // What the controllers sent here since the other machine last acted
        // (its message thread last ran, by its own beats) is this one's to
        // act on: nobody else did
        replaySinceMs = peerActedAtMs.load();
        peerStalledSaid = false;
        relinking = false;
        droppedForSilence = 0;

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
        if (differs)
            seatChangedMs = juce::jmax (juce::uint32 (1), juce::Time::getMillisecondCounter());
        status.state = next;
        publishSaid();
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

        status.differsToo = false;
        if (status.role == Role::none)                  set (Alarm::none, {});
        else if (status.state == State::bothSending)    set (Alarm::twoMains, "Two mains! Both computers are sending.");
        else if (refusal != Alarm::none && ! status.linked)
                                                        set (refusal, refusalText);
        else if (status.role == Role::backup && settings.peers.isEmpty())
                                                        set (Alarm::noPeerAddress, "A backup needs the address of its main.");
        else if (cannotListen && ! status.linked)       set (Alarm::cannotListen, "Another program holds the link's port ("
                                                                                      + juce::String (settings.port) + "): the backup cannot reach this computer.");
        else if (peerIsAMainToo && ! status.linked)     set (Alarm::sameRole, "The other computer is set as main, as this one is: one must be the main, one the backup");
        else if (status.state == State::waiting)        set (Alarm::waiting, "Waiting for the main. This computer sends nothing.");
        else if (status.state == State::alone && everLinked)
                                                        set (Alarm::peerLost, "The other computer is lost. This one is sending.");
        else if (status.linked && peerStalledSaid)      set (Alarm::peerStalled, "The other computer is there but acts on nothing.");
        else if (status.state == State::leading && status.linked && status.peerSilence != PeerSilence::none)
        {
            status.differsToo = differsAlarmed && status.whatDiffers().isNotEmpty();
            set (Alarm::peerSilent, describe (status.peerSilence, status.peerSilentDevice)
                                        + (status.differsToo ? " " + differsInWords() : juce::String()));
        }
        else if (status.linked && differsAlarmed && status.whatDiffers().isNotEmpty())
                                                        set (Alarm::differs, differsInWords());
        else                                            set (Alarm::none, {});
    }

    juce::String differsInWords() const { return "The two computers do not hold the same show: " + status.whatDiffers(); }

    /** After the two were compared: since when they differ, if they do. */
    void noteDiffering()
    {
        const bool differing = status.linked && status.whatDiffers().isNotEmpty();

        if (differing && differsSinceMs == 0)
            differsSinceMs = juce::jmax (juce::uint32 (1), juce::Time::getMillisecondCounter());
        else if (! differing)
        {
            differsSinceMs = 0;
            differsAlarmed = false;
        }

        refreshAlarm();     // gone at once when they agree again; its words follow what differs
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

    static constexpr int heardCountsAfterMs = 3000;
    juce::uint32 startedMs = 0;
    int droppedForSilence = 0;      // the connection a machine that follows gave up for its silence
    bool cannotListen = false;
    bool peerIsAMainToo = false;
    bool ownPortsKnown = false;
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
    std::atomic<juce::uint32> beatCounter { 0 };
    std::atomic<juce::uint32> lastHeardMs { 0 };
    std::atomic<int> helloArrivedOn { 0 };      // the connection the last hello came on, as the link's thread saw it

    // What the link's threads say of this machine, and hear of the other
    static constexpr int stalledAfterMs = 3000;
    std::atomic<bool> sendingNow { true }, freshNow { true };
    std::atomic<Role> roleSaid { Role::none };
    std::atomic<juce::uint32> messageThreadRanMs { 0 };
    std::atomic<juce::uint64> saidOnConnection { 0 };       // connection << 2 | sending << 1 | fresh
    std::atomic<juce::uint32> peerActedAtMs { 0 };          // when the other machine's message thread last ran, on this clock
    std::atomic<int> peerAgeMs { 0 };
    bool peerStalledSaid = false;
    bool relinking = false;         // the connection ended with the next one made already: its hello is waited for
    int streamBreaks = 0;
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

    // The mirror: local edits kept for a moment, then sent as one record
    static constexpr size_t treeBatchBytes = 32 * 1024;
    juce::MemoryOutputStream treeBatch;
    juce::uint64 treeBatchesSent = 0;
    std::atomic<bool> takesTree { false };
    juce::uint64 streamGapsLogged = 0;
    juce::uint32 streamGapsLoggedMs = 0;

    std::atomic<int> ownUdpPort { 0 }, ownQueryPort { 0 };
    juce::String ownHost;               // this machine's address on the network it is controlled on, empty when not known
    juce::uint32 seatChangedMs = 0;     // when the state last became another
    juce::uint32 differsSinceMs = 0;    // since when the two are known to differ; 0: they do not
    bool differsAlarmed = false;        // for long enough to be an alarm
    static constexpr juce::uint32 differsAlarmAfterMs = 5000;
    juce::uint32 portsSaidMs = 0;       // when `/pair/ports` last went; 0: due

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Manager)
};

} // namespace Pair
