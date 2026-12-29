#pragma once

#include <JuceHeader.h>
#include <cstring>

/**
    The stream of control messages from the machine that sends to the one that
    follows. Stage R3 of Documentation/redundancy-plan.md, wire W1.

    One record is one message (or bundle) the leader has acted on, as it took
    it from its ingest queue: past its filters, after its coalescing, in the
    order it dispatched. The follower acts on the records and on nothing else.

      /pair/osc ,isiiib   counter, sender's address, sender's port, the port
                          it arrived on, transport (0 UDP, 1 TCP), the bytes

    Written and read by hand: a record is made for every message of the show,
    and read on the link's thread, so nothing here allocates more than the
    record itself.
*/
namespace Pair
{

struct StreamRecord
{
    juce::int32 counter = 0;        // one more for each record the leader sends
    juce::String senderIP;
    int senderPort = 0;
    int port = 0;                   // the leader's port the message arrived on
    bool tcp = false;
    juce::MemoryBlock bytes;        // the message or bundle, as it was on the wire
};

namespace StreamCodec
{
    inline constexpr char address[] = "/pair/osc";
    inline constexpr char typeTags[] = ",isiiib";

    inline int padded (int length) noexcept     { return (length + 4) & ~3; }       // a string and its ending zeros
    inline int padded4 (int length) noexcept    { return (length + 3) & ~3; }       // a blob

    inline void putInt (char* at, juce::int32 value) noexcept
    {
        const auto v = static_cast<juce::uint32> (value);
        at[0] = static_cast<char> (v >> 24);
        at[1] = static_cast<char> (v >> 16);
        at[2] = static_cast<char> (v >> 8);
        at[3] = static_cast<char> (v);
    }

    inline juce::int32 getInt (const char* at) noexcept
    {
        const auto* u = reinterpret_cast<const unsigned char*> (at);
        return static_cast<juce::int32> ((static_cast<juce::uint32> (u[0]) << 24) | (static_cast<juce::uint32> (u[1]) << 16)
                                         | (static_cast<juce::uint32> (u[2]) << 8) | static_cast<juce::uint32> (u[3]));
    }

    /** Whether a frame is a record, from its first bytes. */
    inline bool isRecord (const char* data, int size) noexcept
    {
        const int length = static_cast<int> (sizeof (address));     // with its zero
        return size >= length && std::memcmp (data, address, static_cast<size_t> (length)) == 0;
    }

    /** One record as an OSC message's bytes (the link adds the length). */
    inline juce::MemoryBlock encode (juce::int32 counter, const juce::String& senderIP, int senderPort, int port,
                                     bool tcp, const void* bytes, size_t numBytes)
    {
        const auto ip = senderIP.toRawUTF8();
        const int ipLength = static_cast<int> (std::strlen (ip));
        const int addressSize = padded (static_cast<int> (sizeof (address)) - 1);
        const int tagsSize = padded (static_cast<int> (sizeof (typeTags)) - 1);
        const int blobSize = padded4 (static_cast<int> (numBytes));
        const int total = addressSize + tagsSize + 4 + padded (ipLength) + 4 + 4 + 4 + 4 + blobSize;

        juce::MemoryBlock out (static_cast<size_t> (total), true);     // zeroed: the padding is in place
        auto* at = static_cast<char*> (out.getData());

        std::memcpy (at, address, sizeof (address) - 1);                at += addressSize;
        std::memcpy (at, typeTags, sizeof (typeTags) - 1);              at += tagsSize;
        putInt (at, counter);                                           at += 4;
        std::memcpy (at, ip, static_cast<size_t> (ipLength));           at += padded (ipLength);
        putInt (at, senderPort);                                        at += 4;
        putInt (at, port);                                              at += 4;
        putInt (at, tcp ? 1 : 0);                                       at += 4;
        putInt (at, static_cast<juce::int32> (numBytes));               at += 4;
        if (numBytes > 0)
            std::memcpy (at, bytes, numBytes);

        return out;
    }

    /** Reads a record. False for anything that is not exactly one. */
    inline bool decode (const char* data, int size, StreamRecord& record)
    {
        if (! isRecord (data, size))
            return false;

        int pos = padded (static_cast<int> (sizeof (address)) - 1);
        const int tagsLength = static_cast<int> (sizeof (typeTags)) - 1;

        if (size < pos + padded (tagsLength) || std::memcmp (data + pos, typeTags, static_cast<size_t> (tagsLength) + 1) != 0)
            return false;
        pos += padded (tagsLength);

        if (size < pos + 4)
            return false;
        record.counter = getInt (data + pos);
        pos += 4;

        // The sender's address: a string that ends inside the frame
        const auto* end = static_cast<const char*> (std::memchr (data + pos, 0, static_cast<size_t> (size - pos)));
        if (end == nullptr)
            return false;
        const int ipLength = static_cast<int> (end - (data + pos));
        if (ipLength > 64)
            return false;
        record.senderIP = juce::String (juce::CharPointer_UTF8 (data + pos), static_cast<size_t> (ipLength));
        pos += padded (ipLength);

        if (size < pos + 16)
            return false;
        record.senderPort = getInt (data + pos);
        record.port = getInt (data + pos + 4);
        record.tcp = getInt (data + pos + 8) != 0;
        const int numBytes = getInt (data + pos + 12);
        pos += 16;

        if (numBytes <= 0 || numBytes > size - pos)
            return false;

        record.bytes = juce::MemoryBlock (data + pos, static_cast<size_t> (numBytes));
        return true;
    }
}

/** The mirror's records (stage R4, PairTreeMirror.h):

      /pair/tree ,ib   counter (the same count as /pair/osc: one order for
                       both), a batch of changes, each a 4-byte length (big
                       end first) and the bytes TreeMirror::apply reads
*/
namespace TreeCodec
{
    inline constexpr char address[] = "/pair/tree";
    inline constexpr char typeTags[] = ",ib";

    inline bool isRecord (const char* data, int size) noexcept
    {
        const int length = static_cast<int> (sizeof (address));     // with its zero
        return size >= length && std::memcmp (data, address, static_cast<size_t> (length)) == 0;
    }

    inline juce::MemoryBlock encode (juce::int32 counter, const void* batch, size_t batchSize)
    {
        const int addressSize = StreamCodec::padded (static_cast<int> (sizeof (address)) - 1);
        const int tagsSize = StreamCodec::padded (static_cast<int> (sizeof (typeTags)) - 1);
        const int total = addressSize + tagsSize + 4 + 4 + StreamCodec::padded4 (static_cast<int> (batchSize));

        juce::MemoryBlock out (static_cast<size_t> (total), true);
        auto* at = static_cast<char*> (out.getData());
        std::memcpy (at, address, sizeof (address) - 1);            at += addressSize;
        std::memcpy (at, typeTags, sizeof (typeTags) - 1);          at += tagsSize;
        StreamCodec::putInt (at, counter);                          at += 4;
        StreamCodec::putInt (at, static_cast<juce::int32> (batchSize)); at += 4;
        if (batchSize > 0)
            std::memcpy (at, batch, batchSize);
        return out;
    }

    /** The counter and where the batch is inside the frame. False for anything else. */
    inline bool decode (const char* data, int size, juce::int32& counter, const char*& batch, int& batchSize) noexcept
    {
        if (! isRecord (data, size))
            return false;

        int pos = StreamCodec::padded (static_cast<int> (sizeof (address)) - 1);
        const int tagsLength = static_cast<int> (sizeof (typeTags)) - 1;

        if (size < pos + StreamCodec::padded (tagsLength) + 8
            || std::memcmp (data + pos, typeTags, static_cast<size_t> (tagsLength) + 1) != 0)
            return false;
        pos += StreamCodec::padded (tagsLength);

        counter = StreamCodec::getInt (data + pos);
        batchSize = StreamCodec::getInt (data + pos + 4);
        pos += 8;

        if (batchSize <= 0 || batchSize > size - pos)
            return false;

        batch = data + pos;
        return true;
    }

    /** Calls `each (bytes, size)` for every change of a batch; false when the batch is cut short. */
    template <typename Each>
    bool forEachChange (const char* batch, int batchSize, Each&& each)
    {
        int pos = 0;
        while (pos < batchSize)
        {
            if (batchSize - pos < 4)
                return false;
            const int length = StreamCodec::getInt (batch + pos);
            pos += 4;
            if (length <= 0 || length > batchSize - pos)
                return false;
            each (batch + pos, static_cast<size_t> (length));
            pos += length;
        }
        return true;
    }
}

} // namespace Pair
