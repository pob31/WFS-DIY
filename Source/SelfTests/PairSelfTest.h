#pragma once

#include <JuceHeader.h>
#include <functional>

#include "../Network/OSCConnection.h"
#include "../Helpers/ControlClock.h"
#include "../Network/Pair/PairDigest.h"
#include "../Network/Pair/PairGate.h"
#include "../Network/Pair/PairManager.h"
#include "../Network/Pair/PairSeat.h"
#include "../Network/Pair/PairShow.h"
#include "../Network/Pair/PairStream.h"
#include "../Network/Pair/PairTreeMirror.h"

/** The seat rules of a main and a backup processor (Network/Pair/PairSeat.h),
    pure: what each machine concludes, and that the two always conclude things
    that fit. Then the gate of a machine that follows (Network/Pair/PairGate.h):
    what it holds back, what it lets by, what goes by when it opens.
    WFS_TEST_PAIR=1 runs it (MainComponent::runPairSelfTest). */
namespace PairSelfTest
{

using Check = std::function<void (bool ok, const juce::String& what)>;

/** An OSC message's bytes: the address, padded, and ",i" with a number. */
inline juce::MemoryBlock datagram (const char* address, int number)
{
    juce::MemoryOutputStream out;
    auto padded = [&out] (const char* text)
    {
        const auto length = std::strlen (text);
        out.write (text, length);
        for (size_t i = length; i < ((length / 4) + 1) * 4; ++i)
            out.writeByte (0);
    };
    padded (address);
    padded (",i");
    out.writeIntBigEndian (number);
    return out.getMemoryBlock();
}

/** The switch itself: a connection that is held sends the handshake and
    nothing else, to a socket of this test's own. */
inline void runHold (const Check& check)
{
    juce::DatagramSocket listener;
    if (! listener.bindToPort (0, "127.0.0.1"))
    {
        check (false, "the hold: a UDP port to listen on");
        return;
    }

    WFSNetwork::TargetConfig config;
    config.ipAddress = "127.0.0.1";
    config.port = listener.getBoundPort();
    config.protocol = WFSNetwork::Protocol::OSC;
    config.mode = WFSNetwork::ConnectionMode::UDP;
    config.txEnabled = true;

    WFSNetwork::OSCConnection connection (0);
    connection.configure (config);
    connection.connect();

    // The address of the next datagram, empty when none comes
    auto heard = [&listener]() -> juce::String
    {
        if (listener.waitUntilReady (true, 300) != 1)
            return {};
        char bytes[512] = {};
        const int size = listener.read (bytes, sizeof (bytes) - 1, false);
        return size > 0 ? juce::String (juce::CharPointer_UTF8 (bytes)) : juce::String();
    };

    auto message = [] (const char* address) { juce::OSCMessage m (address); m.addInt32 (1); return m; };

    check (connection.send (message ("/wfs/input/positionX")) && heard() == "/wfs/input/positionX",
           "a connection that is not held sends");

    connection.setHeld (true);
    const auto errorsBefore = connection.getSendErrors();
    check (! connection.send (message ("/wfs/input/positionX")) && ! connection.send (message ("/remote/dumpBegin"))
               && heard().isEmpty() && connection.getSendErrors() == errorsBefore,
           "held, it sends nothing of the show, and counts no error");

    juce::OSCBundle bundle;
    bundle.addElement (message ("/remote/ping"));
    check (! connection.send (bundle) && heard().isEmpty(), "held, no bundle goes out, whatever it carries");

    check (connection.send (message ("/remote/ping")) && heard() == "/remote/ping"
               && connection.send (message ("/remote/heartbeat")) && heard() == "/remote/heartbeat",
           "held, the tablet's handshake still goes out");

    connection.setHeld (false);
    check (connection.send (message ("/wfs/input/positionX")) && heard() == "/wfs/input/positionX",
           "released, it sends again");
}

/** The stream: a record's bytes there and back, and what a record does to
    the ring of the machine that follows. */
inline void runStream (const Check& check)
{
    using namespace Pair;
    using Mode = Gate::ConnectionMode;

    // The record on the wire
    const auto inner = datagram ("/wfs/input/positionX", 7);
    const auto frame = StreamCodec::encode (42, "192.168.1.20", 53001, 8000, true, inner.getData(), inner.getSize());
    const auto* bytes = static_cast<const char*> (frame.getData());
    const int size = static_cast<int> (frame.getSize());

    StreamRecord back;
    check (StreamCodec::isRecord (bytes, size) && StreamCodec::decode (bytes, size, back)
               && back.counter == 42 && back.senderIP == "192.168.1.20" && back.senderPort == 53001
               && back.port == 8000 && back.tcp && back.bytes == inner,
           "a record reads back as it was written");
    check ((size & 3) == 0 && juce::String (juce::CharPointer_UTF8 (bytes)) == "/pair/osc",
           "and is an OSC message on the wire, /pair/osc");

    {
        // The same bytes through the app's own OSC reader: the wire is OSC, not only this codec's
        int pos = 0;
        bool reads = false;
        try
        {
            const auto message = spatcore::control::osc::OSCParser::parseMessage (bytes, size, pos);
            reads = message.size() == 6 && message[0].isInt32() && message[0].getInt32() == 42
                    && message[1].isString() && message[1].getString() == "192.168.1.20"
                    && message[5].isBlob() && message[5].getBlob() == inner;
        }
        catch (const juce::OSCFormatError&) {}
        check (reads, "the app's OSC reader reads it the same");
    }

    {
        StreamRecord none;
        const auto beat = datagram ("/pair/beat", 1);
        const auto odd = StreamCodec::encode (1, "10.0.0.1", 1, 2, false, inner.getData(), 3);     // a blob that is not padded to four
        StreamRecord oddBack;
        check (! StreamCodec::isRecord (static_cast<const char*> (beat.getData()), static_cast<int> (beat.getSize()))
                   && ! StreamCodec::decode (bytes, size - 4, none)
                   && ! StreamCodec::decode (bytes, 12, none)
                   && StreamCodec::decode (static_cast<const char*> (odd.getData()), static_cast<int> (odd.getSize()), oddBack)
                   && oddBack.bytes.getSize() == 3,
               "another frame is not a record, a record cut short does not read, an odd length does");
    }

    // What a record does to the ring
    juce::Array<int> passed;
    auto numberOf = [] (const juce::MemoryBlock& data)
    {
        return static_cast<int> (juce::ByteOrder::bigEndianInt (static_cast<const char*> (data.getData()) + data.getSize() - 4));
    };

    Gate gate;
    gate.setPass ([&] (juce::MemoryBlock data, juce::String, int, Mode, int) { passed.add (numberOf (data)); });
    gate.setKeepMs (3000);

    auto from = [&gate] (const char* ip, juce::uint32 at, const char* address, int number)
    {
        gate.receiveAt (at, datagram (address, number), ip, 8000, Mode::UDP, 5000);
    };
    int taken = 0;
    auto record = [&gate, &taken] (const char* ip, juce::uint32 at, const char* address, int number)
    {
        const auto data = datagram (address, number);
        return gate.stream (data.getData(), data.getSize(), ip, at, [&taken] { ++taken; });
    };
    auto openAll = [&gate] (juce::uint32 since) { gate.open (since); return gate.pump (1 << 30); };

    check (! record ("10.0.0.1", 1000, "/wfs/input/positionX", 1) && taken == 0,
           "an open gate takes no record: this machine does not follow");

    gate.close();
    from ("10.0.0.1", 2000, "/wfs/input/positionX", 1);
    from ("10.0.0.2", 2001, "/wfs/input/positionX", 2);
    from ("10.0.0.1", 2002, "/wfs/input/positionX", 3);
    from ("10.0.0.1", 2003, "/wfs/input/positionX", 4);
    from ("10.0.0.2", 2004, "/wfs/input/positionX", 5);
    check (record ("10.0.0.1", 2010, "/wfs/input/positionX", 3) && taken == 1 && gate.getNumHeld() == 3 && gate.getConfirmedTotal() == 2,
           "a record takes its copy out of the ring, and what the same address sent before it");
    check (openAll (0) == 3 && passed == juce::Array<int> { 2, 4, 5 },
           "what another address sent, and what came after, stay, in their order");

    // Two equal steps are two records: each takes one copy
    gate.close();
    passed.clear();
    from ("10.0.0.1", 3000, "/remoteInput/positionX", 9);
    from ("10.0.0.1", 3001, "/remoteInput/positionX", 9);
    record ("10.0.0.1", 3010, "/remoteInput/positionX", 9);
    check (gate.getNumHeld() == 1, "of two equal messages, one record takes the first only");
    record ("10.0.0.1", 3011, "/remoteInput/positionX", 9);
    check (gate.getNumHeld() == 0, "and the second record the second");

    // The record first, its copy after: the copy is not held
    record ("10.0.0.1", 4000, "/wfs/input/positionY", 11);
    from ("10.0.0.1", 4005, "/wfs/input/positionY", 11);
    check (gate.getNumHeld() == 0, "a copy that arrives after its record is not held");
    from ("10.0.0.1", 4006, "/wfs/input/positionY", 11);
    check (gate.getNumHeld() == 1, "but the next equal one is: one record, one copy");
    record ("10.0.0.1", 5000, "/wfs/input/positionY", 12);
    from ("10.0.0.1", 5400, "/wfs/input/positionY", 12);
    check (gate.getNumHeld() == 2, "nor is a copy let off by a record that came long before it");

    // The same bytes from another address are another message
    record ("10.0.0.7", 5401, "/wfs/input/positionY", 12);
    check (gate.getNumHeld() == 2, "the same bytes from another address are not this record's copy");

    // Not while the gate opens
    gate.open (0);
    const int before = taken;
    check (! record ("10.0.0.1", 5500, "/wfs/input/positionY", 12) && taken == before && gate.getNumHeld() == 2,
           "a gate that is opening takes no record: what waits goes by as this machine's own");
    gate.pump (1 << 30);

    // The record first, then its copy: what that sender sent before goes with it
    gate.close();
    passed.clear();
    from ("10.0.0.1", 6000, "/wfs/input/positionX", 20);      // merged away on the leader
    from ("10.0.0.2", 6001, "/wfs/input/positionX", 21);
    record ("10.0.0.1", 6002, "/wfs/input/positionX", 22);
    from ("10.0.0.1", 6003, "/wfs/input/positionX", 22);
    check (openAll (0) == 1 && passed == juce::Array<int> { 21 },
           "a copy that arrives after its record takes that sender's older ones with it");

    // A controller on one of the two computers: a loopback address on the
    // machine it runs on, a network address on the other
    gate.setLocalAddresses ({ "192.168.1.11" });
    gate.close();
    passed.clear();
    from ("127.0.0.1", 7000, "/wfs/input/positionX", 30);
    from ("192.168.1.11", 7001, "/wfs/input/positionX", 31);
    from ("192.168.1.99", 7002, "/wfs/input/positionX", 32);
    check (record ("192.168.1.11", 7003, "/wfs/input/positionX", 30) && gate.getNumHeld() == 2,
           "a copy from a loopback address is the record's from this computer's network address");
    check (record ("127.0.0.1", 7004, "/wfs/input/positionX", 31) && gate.getNumHeld() == 1,
           "and the other way round");
    check (openAll (0) == 1 && passed == juce::Array<int> { 32 }, "another computer's stays another sender");

    // Closed for something of the caller's own to go first, with nothing held
    gate.close();
    passed.clear();
    check (gate.open (0, nullptr, true) == 0 && gate.isClosed() && gate.isDraining(),
           "asked to, a gate with nothing held stays closed after opening");
    from ("10.0.0.1", 8000, "/wfs/input/positionX", 40);
    check (gate.pump (0) == 0 && gate.isClosed() && passed.isEmpty(), "and through a pump that is given no room");
    check (gate.pump (16) == 1 && ! gate.isClosed() && passed == juce::Array<int> { 40 },
           "until one that is: what arrived meanwhile goes by, and it is open");

    // What waited in the queue when the gate closed is taken back
    {
        const auto inQueue = datagram ("/wfs/input/positionX", 50);
        const auto pong = datagram ("/remote/pong", 51);
        check (! gate.takeBack (inQueue, "10.0.0.1", 8000, Mode::UDP, 5000), "an open gate takes nothing back");
        gate.close();
        passed.clear();
        check (gate.takeBack (inQueue, "10.0.0.1", 8000, Mode::UDP, 5000) && gate.getNumHeld() == 1,
               "a closed one takes back what was about to be acted on");
        check (! gate.takeBack (pong, "10.0.0.1", 8000, Mode::UDP, 5000) && gate.getNumHeld() == 1,
               "but not a tablet's answer, which is this machine's own");
        check (record ("10.0.0.1", juce::Time::getMillisecondCounter(), "/wfs/input/positionX", 50) && gate.getNumHeld() == 0,
               "and the leader's record of it takes it out again");
        from ("10.0.0.1", 9000, "/wfs/input/positionX", 52);
        gate.open (0);
        check (gate.isDraining() && ! gate.takeBack (inQueue, "10.0.0.1", 8000, Mode::UDP, 5000),
               "a gate that is opening takes nothing back: what it let by is on its way to be acted on");
        gate.pump (1 << 30);
    }
}

/** The mirror of local edits: what one tree's listener hands on, applied to
    another tree that was built the same way, or nearly. */
inline void runMirror (const Check& check)
{
    using namespace Pair;
    using spatcore::control::osc::OriginTag;
    using spatcore::control::osc::OriginTagScope;

    // A show in small: two inputs with an id each (not in the same order on
    // the two machines), a band with an id, sections without, and parts of
    // the tree that are the computer's
    auto build = [] (bool swapped)
    {
        juce::ValueTree show ("WFSProcessor");
        juce::ValueTree config ("Config"), io ("IO"), stage ("Stage"), ui ("UI"), inputs ("Inputs"), patch ("AudioPatch");
        io.setProperty ("algorithmDSP", 0, nullptr);
        stage.setProperty ("stageWidth", 10.0, nullptr);
        ui.setProperty ("colorScheme", 0, nullptr);
        config.appendChild (io, nullptr);
        config.appendChild (stage, nullptr);
        config.appendChild (ui, nullptr);
        patch.setProperty ("patchData", "1,0;0,1", nullptr);

        auto input = [] (int id)
        {
            juce::ValueTree in ("Input"), position ("Position"), eq ("EQ");
            in.setProperty ("id", id, nullptr);
            position.setProperty ("inputPositionX", 0.0, nullptr);
            position.setProperty ("inputSolo", 0, nullptr);
            for (int band = 1; band <= 2; ++band)
            {
                juce::ValueTree b ("Band");
                b.setProperty ("id", band, nullptr);
                b.setProperty ("gain", 0.0, nullptr);
                eq.appendChild (b, nullptr);
            }
            in.appendChild (position, nullptr);
            in.appendChild (eq, nullptr);
            return in;
        };

        inputs.appendChild (input (swapped ? 12 : 7), nullptr);
        inputs.appendChild (input (swapped ? 7 : 12), nullptr);
        show.appendChild (config, nullptr);
        show.appendChild (inputs, nullptr);
        show.appendChild (patch, nullptr);
        return show;
    };

    auto here = build (false), there = build (true);
    TreeMirror from (here), to (there);

    std::vector<juce::MemoryBlock> sent;
    juce::StringArray shapes;
    from.onLocalChange = [&sent] (const juce::MemoryBlock& change) { sent.push_back (change); };
    from.onShapeChanged = [&shapes] (const juce::String& what) { shapes.add (what); };

    int echoed = 0;
    to.onLocalChange = [&echoed] (const juce::MemoryBlock&) { ++echoed; };

    auto input = [] (juce::ValueTree show, int id)
    {
        return show.getChildWithName ("Inputs").getChildWithProperty ("id", id);
    };
    auto applyAll = [&] ()
    {
        int failed = 0;
        for (const auto& change : sent)
        {
            juce::String why;
            if (! to.apply (change.getData(), change.getSize(), why))
                ++failed;
        }
        sent.clear();
        return failed;
    };

    // A value on a channel: by its number, wherever the channel is in the list
    input (here, 12).getChildWithName ("Position").setProperty ("inputPositionX", 2.5, nullptr);
    check (sent.size() == 1 && applyAll() == 0
               && static_cast<double> (input (there, 12).getChildWithName ("Position")["inputPositionX"]) == 2.5
               && static_cast<double> (input (there, 7).getChildWithName ("Position")["inputPositionX"]) == 0.0,
           "a local edit reaches the channel of that number on the other machine, wherever it is in its list");
    check (echoed == 0, "and what is applied there is not sent back");

    // A node with an id inside a node with an id; a section without one
    input (here, 7).getChildWithName ("EQ").getChildWithProperty ("id", 2).setProperty ("gain", -3.0, nullptr);
    here.getChildWithName ("Config").getChildWithName ("Stage").setProperty ("stageWidth", 14.0, nullptr);
    check (sent.size() == 2 && applyAll() == 0
               && static_cast<double> (input (there, 7).getChildWithName ("EQ").getChildWithProperty ("id", 2)["gain"]) == -3.0
               && static_cast<double> (input (there, 7).getChildWithName ("EQ").getChildWithProperty ("id", 1)["gain"]) == 0.0
               && static_cast<double> (there.getChildWithName ("Config").getChildWithName ("Stage")["stageWidth"]) == 14.0,
           "a band by its number, a section by its name");

    // The kind of value travels as it is; a property taken away is taken away
    auto stage = here.getChildWithName ("Config").getChildWithName ("Stage");
    stage.setProperty ("stageShape", "dome", nullptr);
    stage.setProperty ("stageSteps", 3, nullptr);
    stage.removeProperty ("stageWidth", nullptr);
    const auto stageThere = there.getChildWithName ("Config").getChildWithName ("Stage");
    check (applyAll() == 0 && stageThere["stageShape"].isString() && stageThere["stageShape"].toString() == "dome"
               && stageThere["stageSteps"].isInt() && static_cast<int> (stageThere["stageSteps"]) == 3
               && ! stageThere.hasProperty ("stageWidth"),
           "text stays text, a whole number stays one, a property taken away is taken away");

    // Not the computer's own
    here.getChildWithName ("Config").getChildWithName ("UI").setProperty ("colorScheme", 2, nullptr);
    here.getChildWithName ("Config").getChildWithName ("IO").setProperty ("algorithmDSP", 1, nullptr);
    here.getChildWithName ("AudioPatch").setProperty ("patchData", "0,1;1,0", nullptr);
    input (here, 7).getChildWithName ("Position").setProperty ("inputSolo", 1, nullptr);
    check (sent.empty(), "what belongs to the computer is not sent: its screen, its engine, its patch, its monitoring");

    // Not what comes from the network, nor what each machine works out for itself
    {
        const NetworkWriteScope fromNetwork;
        input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.0, nullptr);
    }
    {
        const OriginTagScope tracking { OriginTag::Tracking };
        input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.1, nullptr);
    }
    {
        const OriginTagScope moving { OriginTag::Move };
        input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.2, nullptr);
    }
    check (sent.empty(), "nor a write that comes from the network, a tracker or a movement under way");
    {
        const OriginTagScope assistant { OriginTag::MCP };
        input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.3, nullptr);
    }
    input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.4, nullptr);     // no tag: a dial, an undo
    check (sent.size() == 2 && applyAll() == 0
               && static_cast<double> (input (there, 7).getChildWithName ("Position")["inputPositionX"]) == 1.4,
           "an assistant's edit and an untagged one (a dial, an undo) are sent");

    // A show's files read into the state are not edits: told once, not sent
    {
        const int toldBefore = shapes.size();
        const ShowLoadScope readingTheShow;
        input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 9.0, nullptr);
        input (here, 12).getChildWithName ("Position").setProperty ("inputPositionX", 9.5, nullptr);
        check (sent.empty() && shapes.size() == toldBefore + 1,
               "a show's files opened here are not sent as edits, and it is told once");
    }
    shapes.clear();
    input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.4, nullptr);
    sent.clear();

    // Nobody takes the changes: none is made
    {
        bool wanted = false;
        const auto sentBefore = from.getSentTotal();
        from.isWanted = [&wanted] { return wanted; };
        input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.5, nullptr);
        check (sent.empty() && from.getSentTotal() == sentBefore, "with nobody to take them, no change is made at all");
        wanted = true;
        input (here, 7).getChildWithName ("Position").setProperty ("inputPositionX", 1.4, nullptr);
        check (sent.size() == 1, "and again when somebody does");
        sent.clear();
        from.isWanted = nullptr;
    }

    // How many channels there are is the tree's shape too, and a value that
    // is not a plain one does not travel
    here.getChildWithName ("Config").getChildWithName ("IO").setProperty ("inputChannels", 3, nullptr);
    here.getChildWithName ("Config").getChildWithName ("Stage").setProperty ("list", juce::var (juce::Array<juce::var> { 1, 2 }), nullptr);
    check (sent.empty() && shapes.size() == 1, "the number of channels is told as a change of shape; a list is not sent");
    shapes.clear();

    // The shape of the tree is told, not sent
    juce::ValueTree extra ("Input");
    extra.setProperty ("id", 20, nullptr);
    here.getChildWithName ("Inputs").appendChild (extra, nullptr);
    here.getChildWithName ("Inputs").moveChild (0, 1, nullptr);
    input (here, 12).setProperty ("id", 13, nullptr);
    check (sent.empty() && shapes.size() == 3, "a channel added, moved or renumbered is told, and not sent");

    // An edit for a node the other machine does not have
    extra.setProperty ("inputName", "new", nullptr);
    juce::String why;
    check (sent.size() == 1 && ! to.apply (sent[0].getData(), sent[0].getSize(), why) && why.contains ("Input#20")
               && to.getUnplacedTotal() == 1,
           "an edit for a channel the other machine does not have is refused there, and says which");
    sent.clear();

    // Forged changes: a count, a node's number, no name, a list of two thousand million elements
    {
        auto forged = [] (const char* property, const std::function<void (juce::MemoryOutputStream&)>& value)
        {
            juce::MemoryOutputStream out;
            out.writeByte (1); out.writeByte (1); out.writeByte (2);
            out.writeString ("Config"); out.writeByte (0); out.writeInt (0);
            out.writeString ("Stage"); out.writeByte (0); out.writeInt (0);
            out.writeString (property);
            value (out);
            return out.getMemoryBlock();
        };
        auto number = [] (juce::MemoryOutputStream& out) { juce::var (5).writeToStream (out); };
        auto hugeList = [] (juce::MemoryOutputStream& out)
        {
            out.writeCompressedInt (9);     // "nine bytes follow"
            out.writeByte (7);              // an array
            out.writeCompressedInt (0x7fffffff);
        };
        const auto stageNow = there.getChildWithName ("Config").getChildWithName ("Stage");
        const int propertiesBefore = stageNow.getNumProperties();
        const auto count = forged ("inputChannels", number), renumber = forged ("id", number),
                   nameless = forged ("", number), list = forged ("stageShape", hugeList), fine = forged ("stageSteps", number);
        juce::String w1, w2, w3, w4, w5;
        check (! to.apply (count.getData(), count.getSize(), w1) && ! to.apply (renumber.getData(), renumber.getSize(), w2)
                   && ! to.apply (nameless.getData(), nameless.getSize(), w3) && ! to.apply (list.getData(), list.getSize(), w4)
                   && stageNow.getNumProperties() == propertiesBefore && stageNow["stageShape"].toString() == "dome",
               "a forged count, number, nameless property or endless list is refused, and nothing is written");
        check (to.apply (fine.getData(), fine.getSize(), w5) && static_cast<int> (stageNow["stageSteps"]) == 5,
               "while the same change with a plain value is applied");
    }

    // What is not a change is refused, and a row of the computer is never written from outside
    const char junk[] = { 9, 1, 0 };
    check (! to.apply (junk, sizeof (junk), why) && ! to.apply (junk, 0, why), "bytes that are not a change are refused");
    {
        juce::MemoryOutputStream forged;
        forged.writeByte (1); forged.writeByte (1); forged.writeByte (2);
        forged.writeString ("Config"); forged.writeByte (0); forged.writeInt (0);
        forged.writeString ("IO"); forged.writeByte (0); forged.writeInt (0);
        forged.writeString ("algorithmDSP");
        juce::var (5).writeToStream (forged);
        check (! to.apply (forged.getData(), forged.getDataSize(), why)
                   && static_cast<int> (there.getChildWithName ("Config").getChildWithName ("IO")["algorithmDSP"]) == 0,
               "a change that names a row of this computer is not applied, whoever sent it");
    }

    // The record on the wire: a batch of changes there and back
    {
        juce::MemoryOutputStream batch;
        for (const char* text : { "first", "second change" })
        {
            const auto length = static_cast<juce::uint32> (std::strlen (text));
            const char size[4] = { 0, 0, 0, static_cast<char> (length) };
            batch.write (size, 4);
            batch.write (text, length);
        }
        const auto frame = TreeCodec::encode (77, batch.getData(), batch.getDataSize());
        juce::int32 counter = 0;
        const char* inside = nullptr;
        int insideSize = 0;
        juce::StringArray read;
        const bool ok = TreeCodec::decode (static_cast<const char*> (frame.getData()), static_cast<int> (frame.getSize()),
                                           counter, inside, insideSize)
                        && TreeCodec::forEachChange (inside, insideSize, [&read] (const char* bytes, size_t size)
                                                     { read.add (juce::String (juce::CharPointer_UTF8 (bytes), size)); });
        check (ok && counter == 77 && read == juce::StringArray { "first", "second change" }
                   && ! StreamCodec::isRecord (static_cast<const char*> (frame.getData()), static_cast<int> (frame.getSize()))
                   && ! TreeCodec::forEachChange (inside, insideSize - 3, [] (const char*, size_t) {}),
               "a batch of changes reads back in order; one cut short says so");
    }
}

/** The seat: the leader's whole show taken by the one that follows. */
inline void runShow (const Check& check)
{
    using namespace Pair;

    auto build = [] (int inputs, double x, int scheme, const char* patch)
    {
        juce::ValueTree show ("WFSProcessor"), config ("Config"), io ("IO"), stage ("Stage"), ui ("UI"),
                        list ("Inputs"), audioPatch ("AudioPatch"), inputPatch ("InputPatch");
        io.setProperty ("inputChannels", inputs, nullptr);
        io.setProperty ("algorithmDSP", scheme, nullptr);
        stage.setProperty ("stageWidth", 10.0, nullptr);
        ui.setProperty ("colorScheme", scheme, nullptr);
        config.appendChild (io, nullptr);
        config.appendChild (stage, nullptr);
        config.appendChild (ui, nullptr);
        inputPatch.setProperty ("patchData", patch, nullptr);
        inputPatch.setProperty ("activeHardwareInputs", 2 + scheme, nullptr);
        audioPatch.appendChild (inputPatch, nullptr);

        for (int i = 1; i <= inputs; ++i)
        {
            juce::ValueTree in ("Input"), position ("Position"), eq ("EQ");
            in.setProperty ("id", i, nullptr);
            in.setProperty ("inputName", "In " + juce::String (i), nullptr);
            position.setProperty ("inputPositionX", x + i, nullptr);
            position.setProperty ("inputSolo", scheme, nullptr);
            for (int band = 1; band <= 2; ++band)
            {
                juce::ValueTree b ("Band");
                b.setProperty ("id", band, nullptr);
                b.setProperty ("gain", 0.5 * band, nullptr);
                eq.appendChild (b, nullptr);
            }
            in.appendChild (position, nullptr);
            in.appendChild (eq, nullptr);
            list.appendChild (in, nullptr);
        }

        show.appendChild (config, nullptr);
        show.appendChild (list, nullptr);
        show.appendChild (audioPatch, nullptr);
        return show;
    };

    auto positionOf = [] (const juce::ValueTree& show, int id)
    {
        return show.getChildWithName ("Inputs").getChildWithProperty ("id", id).getChildWithName ("Position");
    };

    // The sampler's controller: of the show is whether the pads are the tablet's
    {
        const juce::Identifier pads ("SamplerControllerMode");
        const auto withPads = [&] (int mode)
        {
            auto show = build (1, 1.0, 1, "1");
            show.getChildWithName ("Config").getChildWithName ("IO").setProperty (pads, mode, nullptr);
            return show;
        };
        const auto modeOf = [&] (const juce::ValueTree& show) { return static_cast<int> (show.getChildWithName ("Config").getChildWithName ("IO")[pads]); };
        juce::String taken;
        bool agree = true, saidSame = true;
        for (int theirs = 0; theirs <= 2; ++theirs)
            for (int here = 0; here <= 2; ++here)
            {
                auto mine = withPads (here);
                const auto other = withPads (theirs);
                const bool same = Digest::of (mine, nullptr) == Digest::of (other, nullptr);
                saidSame = saidSame && same == ((here == 2) == (theirs == 2));
                Show::Applied applied;
                Show::applyDifferences (mine, other, false, applied);
                agree = agree && Digest::of (mine, nullptr) == Digest::of (other, nullptr);
                taken << modeOf (mine);
            }
        check (taken == "010" "010" "222" && agree && saidSame,
               "the tablet's pads are taken and given up with the show, a Lightpad stays its computer's (" + taken + ")");
    }

    // A snapshot's file and the identifiers of its Go.dot cues
    {
        const auto folder = juce::File::createTempFile ({});
        folder.createDirectory();
        const auto file = [&] (const char* name, const juce::MemoryBlock& bytes)
        {
            const auto f = folder.getChildFile (name);
            f.replaceWithData (bytes.getData(), bytes.getSize());
            return Show::fingerprintOf (f);
        };
        juce::XmlElement snapshot ("InputSnapshot");
        for (int i = 0; i < 6; ++i)
            snapshot.setAttribute ("anAttributeOfTheRoot" + juce::String (i), "a value of some length > " + juce::String (i));
        snapshot.createNewChildElement ("Inputs")->setAttribute ("x", 1);
        const auto asBytes = [] (const juce::XmlElement& xml) { const auto text = xml.toString(); return juce::MemoryBlock (text.toRawUTF8(), text.getNumBytesAsUTF8()); };
        const auto plain = file ("a.xml", asBytes (snapshot));

        // As the computer that exports writes it, and as the other one keeps it
        auto exported = std::make_unique<juce::XmlElement> (snapshot);
        exported->setAttribute ("godotCueId", "ABCD1234");
        const auto withId = file ("b.xml", asBytes (*exported));
        juce::StringPairArray kept;
        kept.set ("godotCueId", "ABCD1234");
        const auto spliced = Show::withCueIds (asBytes (snapshot), kept);
        const auto keptPrint = file ("c.xml", spliced);
        const auto reread = juce::parseXML (spliced.toString());
        check (reread != nullptr && reread->isEquivalentTo (exported.get(), true), "the identifiers a computer kept are in the file it is sent");
        check (withId == keptPrint && ! Show::isTheOthersWanted (withId, plain) && ! Show::isTheOthersWanted (withId, keptPrint)
                   && Show::isTheOthersWanted (plain, withId),
               "two copies that differ by a cue's identifier alone are the same, but the one without it asks for it");
        snapshot.getFirstChildElement()->setAttribute ("x", 2);
        check (Show::isTheOthersWanted (withId, file ("d.xml", asBytes (snapshot))), "and one that holds something else is asked for");
        folder.deleteRecursively();
    }

    // Worked on before it was given a role
    {
        Manager manager;
        Settings settings;
        manager.start (settings);
        manager.noteActed();
        settings.role = Role::backup;
        manager.start (settings);
        const auto asBackup = manager.getStatus().state;
        settings.role = Role::none;
        manager.start (settings);
        check (asBackup == State::waiting, "a computer that was worked on and is then made the backup waits for its main, and does not send");
    }

    // There and back: text, as a show file
    const auto leader = build (3, 1.0, 0, "1,0;0,1");
    const auto packed = Show::pack (leader);
    const auto taken = Show::unpack (packed.getData(), packed.getSize());
    check (taken.isValid() && taken.getType() == leader.getType()
               && taken.getChildWithName ("Inputs").getNumChildren() == 3
               && positionOf (taken, 2)["inputPositionX"].isString()
               && Show::sameValue (positionOf (taken, 2)["inputPositionX"], positionOf (leader, 2)["inputPositionX"]),
           "a show packed and unpacked holds what it held, as a show file's text");
    {
        const char junk[] = "not a show";
        check (! Show::unpack (junk, sizeof (junk)).isValid() && ! Show::unpack (junk, 0).isValid(), "what is not a packed show gives none");
    }

    // The same layout: in step, nothing is written
    auto follower = build (3, 1.0, 2, "0,1;1,0");
    check (Show::sameLayout (follower, taken), "two shows with the same channels have the same layout");
    {
        Show::Applied applied;
        Show::applyDifferences (follower, taken, false, applied);
        check (applied.values == 0 && applied.reshaped == 0, "a show taken by one that is in step writes nothing");
        check (static_cast<int> (follower.getChildWithName ("Config").getChildWithName ("UI")["colorScheme"]) == 2
                   && static_cast<int> (follower.getChildWithName ("Config").getChildWithName ("IO")["algorithmDSP"]) == 2
                   && follower.getChildWithName ("AudioPatch").getChildWithName ("InputPatch")["patchData"].toString() == "0,1;1,0"
                   && static_cast<int> (positionOf (follower, 1)["inputSolo"]) == 2,
               "and what is this computer's is not looked at: its screen, its engine, its patch, its monitoring");
    }

    // Values that differ: those and no others
    {
        auto changed = build (3, 1.0, 0, "1,0;0,1");
        positionOf (changed, 2).setProperty ("inputPositionX", 7.5, nullptr);
        changed.getChildWithName ("Config").getChildWithName ("Stage").setProperty ("stageShape", "dome", nullptr);
        changed.getChildWithName ("Config").getChildWithName ("Stage").removeProperty ("stageWidth", nullptr);
        const auto p = Show::pack (changed);
        const auto incoming = Show::unpack (p.getData(), p.getSize());

        Show::Applied applied;
        Show::applyDifferences (follower, incoming, false, applied);
        const auto stage = follower.getChildWithName ("Config").getChildWithName ("Stage");
        check (applied.values == 3 && applied.reshaped == 0
                   && static_cast<double> (positionOf (follower, 2)["inputPositionX"]) == 7.5
                   && static_cast<double> (positionOf (follower, 1)["inputPositionX"]) == 2.0
                   && stage["stageShape"].toString() == "dome" && ! stage.hasProperty ("stageWidth"),
               "values that differ are taken, the ones that are gone are taken away, and nothing else is written");
    }

    // The patch, when this computer is set to take it: the patch itself, not the device
    {
        Show::Applied applied;
        Show::applyDifferences (follower, taken, true, applied);
        const auto patch = follower.getChildWithName ("AudioPatch").getChildWithName ("InputPatch");
        check (patch["patchData"].toString() == "1,0;0,1" && static_cast<int> (patch["activeHardwareInputs"]) == 4,
               "set to take the main's patch, a backup takes the patch and keeps what its own device opened");
    }

    // A part that is not channels and differs in its children: replaced
    {
        auto changed = build (3, 1.0, 0, "1,0;0,1");
        auto eq = changed.getChildWithName ("Inputs").getChildWithProperty ("id", 3).getChildWithName ("EQ");
        juce::ValueTree third ("Band");
        third.setProperty ("id", 3, nullptr);
        third.setProperty ("gain", 9.0, nullptr);
        eq.appendChild (third, nullptr);
        const auto p = Show::pack (changed);
        const auto incoming = Show::unpack (p.getData(), p.getSize());

        check (Show::sameLayout (follower, incoming), "a band more is not another layout of channels");
        Show::Applied applied;
        Show::applyDifferences (follower, incoming, false, applied);
        const auto eqNow = follower.getChildWithName ("Inputs").getChildWithProperty ("id", 3).getChildWithName ("EQ");
        check (applied.reshaped == 1 && eqNow.getNumChildren() == 3
                   && Show::sameValue (eqNow.getChildWithProperty ("id", 3)["gain"], 9.0),
               "a part whose pieces differ is replaced by the other computer's");

        Show::Applied again;
        Show::applyDifferences (follower, incoming, false, again);
        check (again.values == 0 && again.reshaped == 0, "and the same show taken again writes nothing");
    }

    // A replaced part never brings the other computer's own rows with it
    {
        auto mine = build (2, 1.0, 2, "0,1;1,0");
        auto theirs = build (2, 1.0, 0, "1,0;0,1");
        // The two inputs' pieces differ: theirs has a piece more, with a row of the computer in it
        juce::ValueTree extra ("Sampler");
        extra.setProperty ("inputSolo", 7, nullptr);
        extra.setProperty ("samplerGain", 0.5, nullptr);
        theirs.getChildWithName ("Inputs").getChildWithProperty ("id", 1).appendChild (extra, nullptr);
        const auto p = Show::pack (theirs);
        const auto incoming = Show::unpack (p.getData(), p.getSize());

        Show::Applied applied;
        Show::applyDifferences (mine, incoming, false, applied);
        const auto input1 = mine.getChildWithName ("Inputs").getChildWithProperty ("id", 1);
        check (applied.reshaped == 1
                   && Show::sameValue (input1.getChildWithName ("Position")["inputSolo"], 2)
                   && ! input1.getChildWithName ("Sampler").hasProperty ("inputSolo")
                   && Show::sameValue (input1.getChildWithName ("Sampler")["samplerGain"], 0.5),
               "a replaced part keeps this computer's own rows where it had them, and takes none of the other's");
    }

    // The root and its sections stay the nodes they are, whatever the other
    // computer's show has more or less of them: the tabs hold on to them
    {
        auto mine = build (2, 1.0, 2, "0,1;1,0");
        auto theirs = build (2, 4.0, 0, "1,0;0,1");
        juce::ValueTree newSection ("Shapes"), newPart ("Clock"), onlyMine ("Legacy");
        newSection.setProperty ("count", 3, nullptr);
        newPart.setProperty ("rate", 25, nullptr);
        theirs.appendChild (newSection, nullptr);
        theirs.getChildWithName ("Config").appendChild (newPart, nullptr);
        mine.appendChild (onlyMine, nullptr);

        const auto configBefore = mine.getChildWithName ("Config");
        const auto inputsBefore = mine.getChildWithName ("Inputs");
        const auto stageBefore = configBefore.getChildWithName ("Stage");
        const auto p = Show::pack (theirs);
        const auto incoming = Show::unpack (p.getData(), p.getSize());

        Show::Applied applied;
        Show::applyDifferences (mine, incoming, true, applied);
        check (mine.getChildWithName ("Config") == configBefore && mine.getChildWithName ("Inputs") == inputsBefore
                   && configBefore.getParent() == mine && stageBefore.getParent() == configBefore
                   && mine.getChildWithName ("Legacy").isValid(),
               "a show with other sections leaves this one's sections the nodes they were");
        check (applied.reshaped == 2 && Show::sameValue (mine.getChildWithName ("Shapes")["count"], 3)
                   && Show::sameValue (configBefore.getChildWithName ("Clock")["rate"], 25)
                   && Show::sameValue (positionOf (mine, 2)["inputPositionX"], 6.0)
                   && mine.getChildWithName ("AudioPatch").getChildWithName ("InputPatch")["patchData"].toString() == "1,0;0,1"
                   && Show::sameValue (configBefore.getChildWithName ("UI")["colorScheme"], 2),
               "the sections it has more are added, the values of the ones both have are taken, and the patch when set to");

        Show::Applied again;
        Show::applyDifferences (mine, incoming, true, again);
        check (again.values == 0 && again.reshaped == 0, "and taken again it writes nothing");
    }

    // The same sections in another order (one of them was made later on one
    // computer): put in the other computer's order, each still the node it was
    {
        auto mine = build (2, 1.0, 2, "0,1;1,0");
        auto theirs = build (2, 1.0, 0, "1,0;0,1");
        auto config = mine.getChildWithName ("Config");
        const auto io = config.getChildWithName ("IO"), stage = config.getChildWithName ("Stage");
        config.moveChild (config.indexOf (stage), 0, nullptr);          // Stage, IO, UI
        mine.moveChild (mine.indexOf (mine.getChildWithName ("Inputs")), 0, nullptr);
        const auto p = Show::pack (theirs);
        const auto incoming = Show::unpack (p.getData(), p.getSize());

        Show::Applied applied;
        Show::applyDifferences (mine, incoming, false, applied);
        check (config.getChild (0) == io && config.getChild (1) == stage && config.getParent() == mine
                   && mine.getChild (0) == config && mine.getChild (1).hasType ("Inputs") && applied.values == 0 && applied.reshaped == 2,
               "sections in another order are put in the other computer's order, each still the node it was");

        Show::Applied again;
        Show::applyDifferences (mine, incoming, false, again);
        check (again.values == 0 && again.reshaped == 0, "and then nothing is left to do");
    }

    // Other channels: another layout, and the show is taken whole, keeping the computer's own
    {
        auto more = build (4, 5.0, 0, "1,0,0;0,1,0");
        auto reordered = build (3, 1.0, 0, "1,0;0,1");
        reordered.getChildWithName ("Inputs").moveChild (0, 2, nullptr);
        auto stereo = build (3, 1.0, 0, "1,0;0,1");
        stereo.getChildWithName ("Inputs").getChild (1).setProperty ("inputChannelType", "stereo", nullptr);
        check (! Show::sameLayout (follower, more) && ! Show::sameLayout (follower, reordered) && ! Show::sameLayout (follower, stereo),
               "a channel more, the channels in another order, a channel of another kind: another layout");

        const auto p = Show::pack (more);
        auto incoming = Show::unpack (p.getData(), p.getSize());
        auto mine = build (3, 1.0, 2, "0,1;1,0");
        Show::keepThisComputers (incoming, mine, false);
        const auto patch = incoming.getChildWithName ("AudioPatch").getChildWithName ("InputPatch");
        check (incoming.getChildWithName ("Inputs").getNumChildren() == 4
                   && Show::sameValue (positionOf (incoming, 4)["inputPositionX"], 9.0)
                   && Show::sameValue (incoming.getChildWithName ("Config").getChildWithName ("UI")["colorScheme"], 2)
                   && Show::sameValue (incoming.getChildWithName ("Config").getChildWithName ("IO")["algorithmDSP"], 2)
                   && Show::sameValue (incoming.getChildWithName ("Config").getChildWithName ("IO")["inputChannels"], 4)
                   && patch["patchData"].toString() == "0,1;1,0"
                   && Show::sameValue (positionOf (incoming, 1)["inputSolo"], 2)
                   && ! positionOf (incoming, 4).hasProperty ("inputSolo"),
               "a show taken whole keeps this computer's screen, engine, patch and monitoring, has the other's channels, "
               "and none of the other computer's own rows on a channel this one did not have");

        auto withPatch = Show::unpack (p.getData(), p.getSize());
        Show::keepThisComputers (withPatch, mine, true);
        const auto taken2 = withPatch.getChildWithName ("AudioPatch").getChildWithName ("InputPatch");
        check (taken2["patchData"].toString() == "1,0,0;0,1,0" && Show::sameValue (taken2["activeHardwareInputs"], 4),
               "and, set to take the main's patch, has the main's patch on its own device");
    }
}

inline void runClock (const Check& check)
{
    // A movement lasts what it says, whatever the timer does
    auto about = [] (double a, double b) { return std::abs (a - b) < 1.0e-4; };

    {
        ControlClock clock;
        double total = 0.0, now = 1000.0;
        bool steady = true;
        for (int i = 0; i < 500; ++i, now += 20.0)
        {
            const float step = clock.advance (now);
            steady = steady && about (step, 0.02);
            total += step;
        }
        check (steady && about (total, 10.0), "ticks that come every 20 ms each stand for 20 ms");
    }
    {
        // A timer that runs slow by a tenth, as a busy computer's does
        ControlClock clock;
        double total = 0.0, now = 5000.0;
        for (int i = 0; i < 455; ++i, now += 22.0)
            total += clock.advance (now);
        check (about (total, 0.02 + 454 * 0.022), "ticks that come late stand for the time that passed: ten seconds are ten seconds");
    }
    {
        // A stall of half a second: no jump of half a second, and nothing lost
        ControlClock clock;
        double now = 0.0, total = 0.0;
        float most = 0.0f;
        for (int i = 0; i < 10; ++i, now += 20.0)
            total += clock.advance (now);
        now += 500.0;
        int ticksToCatchUp = 0;
        for (int i = 0; i < 20; ++i, now += 20.0)
        {
            const float step = clock.advance (now);
            most = juce::jmax (most, step);
            total += step;
            if (step > 0.021f)
                ++ticksToCatchUp;
        }
        check (about (most, 0.1) && ticksToCatchUp >= 5 && ticksToCatchUp <= 8 && about (total, (now - 20.0) * 0.001 + 0.02),
               "a stall of half a second is caught up over the next ticks, a tenth of a second at most at once");
    }
    {
        // The computer slept: nothing to catch up on
        ControlClock clock;
        clock.advance (0.0);
        const float after = clock.advance (60000.0);
        const float next = clock.advance (60020.0);
        check (about (after, 0.02) && about (next, 0.02), "a minute of sleep is not a minute of movement");
    }
}

inline void runDigest (const Check& check)
{
    using namespace Pair;

    // A value is what it is worth, however it is held
    check (Digest::ofValue (1) == Digest::ofValue (1.0) && Digest::ofValue (1) == Digest::ofValue ("1")
               && Digest::ofValue (1) == Digest::ofValue ("1.0") && Digest::ofValue (true) == Digest::ofValue (1)
               && Digest::ofValue (static_cast<double> (0.1f)) == Digest::ofValue ("0.1")
               && Digest::ofValue (-2.5) == Digest::ofValue ("-2.50")
               && Digest::ofValue (2.9999999999999996) == Digest::ofValue ("3.0") && Digest::ofValue (-0.0) == Digest::ofValue (0),
           "a number counts the same as a whole number, as a decimal one, as a show file's text, as a slider's float, "
           "as the sum that falls a hair short of it");
    check (Digest::ofValue (1) != Digest::ofValue (2) && Digest::ofValue (0.1) != Digest::ofValue (0.2)
               && Digest::ofValue ("0,1") != Digest::ofValue ("0.1") && Digest::ofValue ("abc") != Digest::ofValue ("abd")
               && Digest::ofValue (16777217) != Digest::ofValue (16777216) && Digest::ofValue ("1-2") != Digest::ofValue (1)
               && Digest::ofValue ("") != Digest::ofValue (0) && Digest::ofValue ("1.2.3") != Digest::ofValue (1.2),
           "and two values that differ count differently: a mute list is not a number, a name with digits neither");

    auto build = [] (double x, int scheme)
    {
        juce::ValueTree show ("WFSProcessor"), config ("Config"), io ("IO"), ui ("UI"), list ("Inputs"), outputs ("Outputs"), patch ("AudioPatch");
        io.setProperty ("inputChannels", 3, nullptr);
        io.setProperty ("algorithmDSP", scheme, nullptr);
        ui.setProperty ("colorScheme", scheme, nullptr);
        config.appendChild (io, nullptr);
        config.appendChild (ui, nullptr);
        patch.setProperty ("patchData", scheme == 0 ? "1,0;0,1" : "0,1;1,0", nullptr);

        for (int i = 1; i <= 3; ++i)
        {
            juce::ValueTree in ("Input"), position ("Position"), directivity ("Directivity");
            in.setProperty ("id", i, nullptr);
            position.setProperty ("inputPositionX", x + i, nullptr);
            position.setProperty ("inputPositionY", 0.5f * static_cast<float> (i), nullptr);
            position.setProperty ("inputOffsetX", 0.0, nullptr);
            position.setProperty ("inputTrackingActive", i == 3 ? 1 : 0, nullptr);
            position.setProperty ("inputSolo", scheme, nullptr);
            directivity.setProperty ("inputRotation", 0, nullptr);
            in.appendChild (position, nullptr);
            in.appendChild (directivity, nullptr);
            list.appendChild (in, nullptr);
        }

        juce::ValueTree out ("Output");
        out.setProperty ("id", 1, nullptr);
        out.setProperty ("outputName", "Left", nullptr);
        outputs.appendChild (out, nullptr);

        show.appendChild (config, nullptr);
        show.appendChild (list, nullptr);
        show.appendChild (outputs, nullptr);
        show.appendChild (patch, nullptr);
        return show;
    };

    // The app's own rule: what a tracker writes on an input that follows one
    const Digest::LeftOut tracked = [] (const juce::ValueTree& node, const juce::Identifier& property)
    {
        return Digest::isATrackersValue (node, property);
    };

    auto rotationOf = [] (const juce::ValueTree& show, int id)
    {
        return show.getChildWithName ("Inputs").getChildWithProperty ("id", id).getChildWithName ("Directivity");
    };

    auto positionOf = [] (const juce::ValueTree& show, int id)
    {
        return show.getChildWithName ("Inputs").getChildWithProperty ("id", id).getChildWithName ("Position");
    };

    // The same show on two computers: one made it, the other took it as text
    auto leader = build (1.0, 0);
    const auto packed = Show::pack (leader);
    auto follower = Show::unpack (packed.getData(), packed.getSize());
    follower.getChildWithName ("Config").getChildWithName ("UI").setProperty ("colorScheme", 2, nullptr);
    follower.getChildWithName ("Config").getChildWithName ("IO").setProperty ("algorithmDSP", 2, nullptr);
    follower.getChildWithName ("AudioPatch").setProperty ("patchData", "0,1;1,0", nullptr);
    positionOf (follower, 1).setProperty ("inputSolo", 1, nullptr);
    positionOf (follower, 3).setProperty ("inputOffsetX", 99.0, nullptr);       // its own tracker's
    rotationOf (follower, 3).setProperty ("inputRotation", 45, nullptr);

    ShowDigest mine (leader), theirs (follower);
    mine.leftOut = tracked;
    theirs.leftOut = tracked;

    check (mine.get().names == juce::StringArray ({ "Config", "Inputs", "Outputs" }) && mine.get().sums.size() == 3,
           "a show's numbers: one for each section, none for the computer's own parts");
    check (mine.get().differingFrom (theirs.get()).isEmpty(),
           "the same show on two computers comes to the same numbers: text or numbers, whatever is the computer's own, "
           "wherever its own tracker puts an input");
    check (mine.get().sums[1] == Digest::of (leader.getChildWithName ("Inputs"), tracked),
           "a section's number is the number of the whole of it");

    // A tracked input's own position is the show's, and so is the offset of one that follows no tracker
    positionOf (follower, 3).setProperty ("inputPositionX", 50.0, nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Inputs" }), "the position a tracked input has in the show counts");
    positionOf (follower, 3).setProperty ("inputPositionX", 4.0, nullptr);
    positionOf (follower, 1).setProperty ("inputOffsetX", 0.5, nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Inputs" }), "and the offset of an input that follows no tracker");
    positionOf (follower, 1).setProperty ("inputOffsetX", 0.0, nullptr);
    check (mine.get().differingFrom (theirs.get()).isEmpty(), "put back, the two agree");

    // One value: its section, and only the channel it is in is worked out again
    const auto before = theirs.getItemsWorkedOut();
    positionOf (follower, 2).setProperty ("inputPositionX", 7.25, nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Inputs" }) && theirs.getItemsWorkedOut() == before + 1,
           "a value that differs is its section's, and one channel is worked out again for it");
    positionOf (leader, 2).setProperty ("inputPositionX", "7.25", nullptr);
    check (mine.get().differingFrom (theirs.get()).isEmpty(), "the same value on the other computer, and the two agree again");

    // What does not count does not move anything, and is not a change either
    const auto worked = theirs.getItemsWorkedOut();
    juce::Thread::sleep (30);
    const auto quietBefore = theirs.quietForMs();
    positionOf (follower, 3).setProperty ("inputOffsetX", -4.0, nullptr);
    rotationOf (follower, 3).setProperty ("inputRotation", 90, nullptr);
    positionOf (follower, 1).setProperty ("inputSolo", 0, nullptr);
    follower.getChildWithName ("AudioPatch").setProperty ("patchData", "1,1;1,1", nullptr);
    follower.getChildWithName ("AudioPatch").appendChild (juce::ValueTree ("InputPatch"), nullptr);
    check (mine.get().differingFrom (theirs.get()).isEmpty() && theirs.getItemsWorkedOut() == worked && theirs.quietForMs() >= quietBefore,
           "a tracked input moved and turned by its tracker, a solo, the patch: nothing is worked out again, and the show is still at rest");

    // An input that stops following its tracker counts where the tracker left it
    positionOf (follower, 3).setProperty ("inputTrackingActive", 0, nullptr);
    positionOf (leader, 3).setProperty ("inputTrackingActive", 0, nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Inputs" }),
           "an input that no longer follows a tracker counts where the tracker left it");
    positionOf (follower, 3).setProperty ("inputOffsetX", 0.0, nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Inputs" }), "its rotation too");
    rotationOf (follower, 3).setProperty ("inputRotation", 0, nullptr);
    check (mine.get().differingFrom (theirs.get()).isEmpty() && theirs.quietForMs() < 1000, "and what is written to it then is a change");

    // What is left out changed for the whole show: all of it is worked out again
    const auto all = theirs.getItemsWorkedOut();
    theirs.everythingChanged();
    check (theirs.quietForMs() < 1000 && mine.get().differingFrom (theirs.get()).isEmpty() && theirs.getItemsWorkedOut() >= all + 4,
           "tracking switched for the whole show: every number is worked out again");

    // The order of the channels counts; a channel more does; a section more is named
    follower.getChildWithName ("Inputs").moveChild (0, 2, nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Inputs" }), "the channels in another order are not the same show");
    follower.getChildWithName ("Inputs").moveChild (2, 0, nullptr);
    check (mine.get().differingFrom (theirs.get()).isEmpty(), "back in order, they are");

    juce::ValueTree more ("Output");
    more.setProperty ("id", 2, nullptr);
    follower.getChildWithName ("Outputs").appendChild (more, nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Outputs" }), "a channel more is its section's");
    follower.getChildWithName ("Outputs").removeChild (more, nullptr);

    follower.appendChild (juce::ValueTree ("Clusters"), nullptr);
    check (mine.get().differingFrom (theirs.get()) == juce::StringArray ({ "Clusters" })
               && theirs.get().differingFrom (mine.get()) == juce::StringArray ({ "Clusters" }),
           "a section only one of the two has is named, whichever of the two asks");
}

inline void runGate (const Check& check)
{
    using namespace Pair;
    using Mode = Gate::ConnectionMode;

    // What went by, as "address-bytes' number" in order
    juce::Array<int> passed;
    juce::StringArray passedFrom;

    auto numberOf = [] (const juce::MemoryBlock& data)
    {
        return static_cast<int> (juce::ByteOrder::bigEndianInt (static_cast<const char*> (data.getData()) + data.getSize() - 4));
    };

    Gate gate;
    gate.setPass ([&] (juce::MemoryBlock data, juce::String senderIP, int, Mode, int senderPort)
    {
        passed.add (numberOf (data));
        passedFrom.add (senderIP + ":" + juce::String (senderPort));
    });
    gate.setKeepMs (3000);

    auto send = [&gate] (juce::uint32 at, const char* address, int number)
    {
        gate.receiveAt (at, datagram (address, number), "10.0.0.9", 8000, Mode::UDP, 5000 + number);
    };

    // Opens from a moment and lets everything that waits go by at once
    auto openAll = [&gate] (juce::uint32 since)
    {
        const int waiting = gate.open (since);
        const int gone = gate.pump (1 << 30);
        return waiting == gone ? gone : -1;
    };

    // Open: it is not there
    send (1000, "/wfs/input/positionX", 1);
    check (passed == juce::Array<int> { 1 } && gate.getNumHeld() == 0 && passedFrom[0] == "10.0.0.9:5001",
           "an open gate lets everything by, with where it came from");

    // Closed: held, but for a tablet's answers and the machine's own commands
    gate.close();
    passed.clear();
    send (2000, "/wfs/input/positionX", 2);
    send (2010, "/remote/pong", 3);
    send (2020, "/remote/heartbeatAck", 4);
    send (2030, "/remote/disconnect", 5);
    send (2040, "/wfs/pair/takeOver", 6);
    send (2050, "/remote/pongs", 7);
    send (2060, "/remoteInput/positionX", 8);
    send (2070, "/remote/requestResync", 9);
    check (passed == juce::Array<int> { 3, 4, 5, 6 }, "a closed gate lets by a tablet's handshake answers and /wfs/pair/, nothing else");
    check (gate.getNumHeld() == 4 && gate.getHeldTotal() == 4, "the rest is held");

    {
        juce::MemoryOutputStream bundle;
        bundle.write ("#bundle", 8);
        bundle.writeInt64BigEndian (1);
        const auto inner = datagram ("/remote/pong", 10);
        bundle.writeIntBigEndian (static_cast<int> (inner.getSize()));
        bundle.write (inner.getData(), inner.getSize());
        const auto bytes = bundle.getMemoryBlock();
        check (! Gate::passesWhileClosed (static_cast<const char*> (bytes.getData()), static_cast<int> (bytes.getSize()))
                   && ! Gate::passesWhileClosed ("/remote/pong", 12)
                   && ! Gate::passesWhileClosed ("", 0),
               "a bundle is held whatever it carries; an address that is not ended is not one");
    }

    // Opens from a moment: what arrived since goes by, in order, the rest is forgotten
    passed.clear();
    const int replayed = openAll (2055);
    check (replayed == 2 && passed == juce::Array<int> { 8, 9 } && gate.getNumHeld() == 0 && ! gate.isClosed(),
           "opening lets by what was held since the moment given, in the order it arrived");
    check (passedFrom[passedFrom.size() - 1] == "10.0.0.9:5009", "what goes by late still says where it came from");

    send (2100, "/wfs/input/positionX", 11);
    check (passed.getLast() == 11 && gate.getNumHeld() == 0, "then it is open");

    // Too old goes; that is not a loss
    gate.close();
    passed.clear();
    send (10000, "/wfs/input/positionX", 20);
    send (12000, "/wfs/input/positionX", 21);
    send (13500, "/wfs/input/positionX", 22);
    check (gate.getNumHeld() == 2 && gate.getForgottenTotal() == 0, "what is older than the time kept leaves the ring, and is not counted lost");
    {
        bool lost = true;
        const int waiting = gate.open (11000, &lost);
        check (waiting == 2 && ! lost, "opening from after the ones that went: nothing wanted is missing");
        check (gate.pump (1 << 30) == 2 && passed == juce::Array<int> { 21, 22 }, "what is left goes by");
    }

    // The same, opened from before the one that went: that is said
    gate.close();
    passed.clear();
    send (30000, "/wfs/input/positionX", 23);
    send (34000, "/wfs/input/positionX", 24);
    {
        bool lost = false;
        const int waiting = gate.open (29000, &lost);
        check (waiting == 1 && lost, "opening from before one that was taken for too old says that something is missing");
        gate.pump (1 << 30);
    }

    // In slices: what arrives meanwhile goes behind, nothing overtakes
    gate.close();
    passed.clear();
    for (int i = 0; i < 5; ++i)
        send (40000 + static_cast<juce::uint32> (i), "/wfs/input/positionX", 40 + i);
    check (gate.open (40000) == 5 && gate.isClosed() && gate.isDraining() && passed.isEmpty(),
           "opening lets nothing by itself: the gate is still closed while what waits goes by");
    check (gate.pump (2) == 2 && passed == juce::Array<int> { 40, 41 } && gate.isDraining(), "two at a time: the two oldest");
    send (40010, "/wfs/input/positionX", 45);
    send (99000, "/wfs/input/positionX", 46);
    check (passed == juce::Array<int> { 40, 41 } && gate.getNumHeld() == 5,
           "what arrives while it opens waits behind, however late");
    check (gate.pump (0) == 0 && gate.pump (4) == 4 && gate.isClosed(), "the next four, and one still waits");
    check (gate.pump (10) == 1 && passed == juce::Array<int> { 40, 41, 42, 43, 44, 45, 46 }
               && ! gate.isClosed() && ! gate.isDraining(),
           "the last one gone, the gate is open, and everything went in the order it arrived");
    check (gate.pump (10) == 0, "an open gate has nothing to let by");

    // Closed again before the end: the rest stays held
    gate.close();
    passed.clear();
    send (50000, "/wfs/input/positionX", 50);
    send (50001, "/wfs/input/positionX", 51);
    gate.open (50000);
    gate.pump (1);
    gate.close();
    check (gate.pump (10) == 0 && passed == juce::Array<int> { 50 } && gate.getNumHeld() == 1 && ! gate.isDraining(),
           "closed again before the end, what still waited stays held");
    check (openAll (50000) == 1 && passed == juce::Array<int> { 50, 51 }, "and goes by at the next opening");

    // The clock wraps
    gate.close();
    passed.clear();
    send (0xffffff00u, "/wfs/input/positionX", 30);
    send (0xfffffff0u, "/wfs/input/positionX", 31);
    send (0x00000010u, "/wfs/input/positionX", 32);
    check (gate.getNumHeld() == 3 && openAll (0xfffffff0u) == 2 && passed == juce::Array<int> { 31, 32 },
           "the millisecond counter going round changes nothing");

    // No room: the oldest go, and that is counted
    gate.close();
    passed.clear();
    for (int i = 0; i < static_cast<int> (Gate::maxHeld) + 5; ++i)
        send (20000, "/wfs/input/positionX", 100 + i);
    check (gate.getNumHeld() == static_cast<int> (Gate::maxHeld) && gate.getForgottenTotal() == 5,
           "the ring is bounded: the oldest go for want of room, and are counted");
    {
        bool lost = false;
        gate.open (20000, &lost);
        gate.pump (1 << 30);
        check (lost, "and the opening says that something it wanted is missing");
    }
    check (passed.getFirst() == 105 && passed.size() == static_cast<int> (Gate::maxHeld), "and the newest are the ones kept");

    runHold (check);
    runStream (check);
    runMirror (check);
    runShow (check);
    runDigest (check);
    runClock (check);

    // What a machine that holds still says
    check (sendsWhileHolding ("/remote/ping") && sendsWhileHolding ("/remote/heartbeat") && sendsWhileHolding ("/remote/disconnect")
               && sendsWhileHolding ("/remote/pair")
               && sendsWhileHolding ("/findDevice")
               && ! sendsWhileHolding ("/remote/dumpBegin") && ! sendsWhileHolding ("/wfs/input/positionX")
               && ! sendsWhileHolding ("/godot/cmd/mount/declare"),
           "a machine that holds says the tablets' handshake and nothing else");
}

inline void run (const Check& check)
{
    using namespace Pair;

    // At launch
    check (atLaunch (Role::main) == State::alone,     "a main starts alone, sending");
    check (atLaunch (Role::backup) == State::waiting, "a backup starts waiting, holding");
    check (atLaunch (Role::none) == State::alone && sends (atLaunch (Role::none)), "a computer with no role sends, as ever");
    check (! sends (State::following) && ! sends (State::waiting)
               && sends (State::alone) && sends (State::leading) && sends (State::bothSending),
           "following and waiting hold; alone, leading and bothSending send");

    // Link up: every pair of declarations gives two seats that fit
    int unfit = 0;
    for (int m = 0; m < 4; ++m)
        for (int b = 0; b < 4; ++b)
        {
            const Side main { (m & 1) != 0, (m & 2) != 0 }, backup { (b & 1) != 0, (b & 2) != 0 };
            const auto ofMain = atLinkUp (Role::main, main, backup);
            const auto ofBackup = atLinkUp (Role::backup, backup, main);

            const bool oneSends = sends (ofMain) != sends (ofBackup)
                                  && (ofMain == State::leading || ofMain == State::following)
                                  && (ofBackup == State::leading || ofBackup == State::following);
            const bool bothSay = ofMain == State::bothSending && ofBackup == State::bothSending;

            if (! (oneSends || bothSay))
                ++unfit;
        }
    check (unfit == 0, "link up: the two seats fit for all 16 pairs of declarations (" + juce::String (unfit) + " do not)");

    const Side sendingFresh { true, true }, sendingAtWork { true, false }, holdingFresh { false, true }, holdingAtWork { false, false };

    check (atLinkUp (Role::main, sendingFresh, holdingFresh) == State::leading
               && atLinkUp (Role::backup, holdingFresh, sendingFresh) == State::following,
           "link up, the ordinary start: the main leads, the backup follows");
    check (atLinkUp (Role::main, sendingFresh, sendingAtWork) == State::following
               && atLinkUp (Role::backup, sendingAtWork, sendingFresh) == State::leading,
           "link up, a main that restarts while its backup carries the show follows it straight away");
    check (atLinkUp (Role::main, sendingAtWork, sendingAtWork) == State::bothSending
               && atLinkUp (Role::backup, sendingAtWork, sendingAtWork) == State::bothSending,
           "link up after both were at work on their own: two mains, until an operator chooses");
    check (atLinkUp (Role::main, sendingAtWork, holdingFresh) == State::leading
               && atLinkUp (Role::backup, holdingFresh, sendingAtWork) == State::following,
           "link up, a backup that restarts follows the main at work");
    check (atLinkUp (Role::main, holdingAtWork, holdingAtWork) == State::leading
               && atLinkUp (Role::backup, holdingAtWork, holdingAtWork) == State::following,
           "link up with nobody sending: the main takes it");

    // Link lost
    check (atLinkLost (State::following) == State::alone,   "link lost: the one that followed takes the show");
    check (atLinkLost (State::leading) == State::alone,     "link lost: the one that led goes on alone");
    check (atLinkLost (State::bothSending) == State::alone, "link lost between two mains: each alone");
    check (atLinkLost (State::waiting) == State::waiting,   "a backup that never saw its main keeps waiting");

    // Commands
    auto refusal = [] (Role role, State state, bool linked, Command command)
    {
        const auto o = onCommand (role, state, linked, command);
        return juce::String (o.refused() ? o.refusal : "");
    };

    check (refusal (Role::none, State::alone, false, Command::takeOver) == "not-paired",       "a command with no role: not-paired");
    check (refusal (Role::main, State::leading, true, Command::takeOver) == "not-holding",     "takeOver on the one that sends: not-holding");
    check (refusal (Role::backup, State::following, true, Command::handOver) == "not-sending", "handOver on the one that holds: not-sending");
    check (refusal (Role::main, State::alone, false, Command::handOver) == "not-linked",       "handOver with nobody there: not-linked");
    check (refusal (Role::main, State::leading, true, Command::keep) == "not-both-sending",    "keep outside two mains: not-both-sending");

    {
        const auto o = onCommand (Role::backup, State::following, true, Command::takeOver);
        check (! o.refused() && o.state == State::leading && o.askPeerToHold && ! o.askPeerToLead,
               "takeOver while linked: this one leads, the other is asked to hold");
    }
    {
        const auto o = onCommand (Role::backup, State::waiting, false, Command::takeOver);
        check (! o.refused() && o.state == State::alone && ! o.askPeerToHold,
               "takeOver by a backup that waits, nobody there: it sends alone");
    }
    {
        const auto o = onCommand (Role::main, State::leading, true, Command::handOver);
        check (! o.refused() && o.state == State::following && o.askPeerToLead && ! o.askPeerToHold,
               "handOver: this one follows, the other is asked to lead");
    }
    {
        const auto o = onCommand (Role::backup, State::bothSending, true, Command::keep);
        check (! o.refused() && o.state == State::leading && o.askPeerToHold,
               "keep between two mains: this one leads, the other is asked to hold");
    }

    check (onAskedToHold() == State::following && onAskedToLead() == State::leading, "asked to hold: following; asked to lead: leading");

    // What the other says, while linked
    check (atPeerSaid (Role::main, State::leading, true) == State::bothSending,   "the other says it sends while this one leads: two mains");
    check (atPeerSaid (Role::main, State::leading, false) == State::leading,      "the other says it holds while this one leads: leading");
    check (atPeerSaid (Role::backup, State::following, true) == State::following, "the other says it sends while this one follows: following");
    check (atPeerSaid (Role::main, State::following, false) == State::leading,    "both would hold: the main takes it");
    check (atPeerSaid (Role::backup, State::following, false) == State::following, "both would hold: the backup leaves it to the main");
    check (atPeerSaid (Role::backup, State::bothSending, false) == State::leading, "the other of two mains holds: this one leads");

    // Words
    check (describe (Role::main, State::alone) == "Main - alone"
               && describe (Role::main, State::leading) == "Main - sending"
               && describe (Role::main, State::following) == "Main - following"
               && describe (Role::backup, State::following) == "Backup - following"
               && describe (Role::backup, State::waiting) == "Backup - waiting"
               && describe (Role::backup, State::leading) == "Backup - sending"
               && describe (Role::backup, State::alone) == "Backup - sending"
               && describe (Role::backup, State::bothSending) == "Two mains!"
               && describe (Role::none, State::alone) == "not paired",
           "the words beside the transport are Go.dot's");

    check (juce::String (toString (State::bothSending)) == "bothSending" && roleFromString (" Backup ") == Role::backup
               && roleFromString ("x") == Role::none,
           "the state words on the wire, and a role read from text");

    runGate (check);
}

} // namespace PairSelfTest
