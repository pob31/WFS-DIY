#include "RTTrPDecoder.h"
#include "../../spatcore/control/osc/NetworkStringUtils.h"

namespace RTTrP
{

bool Decoder::decode(const char* data, size_t size)
{
    if (data == nullptr || size < HEADER_SIZE)
        return false;

    trackables.clear();
    return parsePacket(reinterpret_cast<const uint8_t*>(data), size);
}

bool Decoder::parsePacket(const uint8_t* data, size_t size)
{
    // The two signatures are written big-endian or little-endian, and each tells
    // the byte order of its own kind of field: one for integers, one for floats.
    const auto intSig = static_cast<uint16_t>((data[0] << 8) | data[1]);
    const auto fltSig = static_cast<uint16_t>((data[2] << 8) | data[3]);

    if (intSig != SIGNATURE_INT && intSig != SIGNATURE_INT_LE)
        return false;
    if (fltSig != SIGNATURE_FLOAT && fltSig != SIGNATURE_FLOAT_LE)
        return false;   // RTTrPL (lighting) has its own signature

    intsBigEndian = (intSig == SIGNATURE_INT);
    floatsBigEndian = (fltSig == SIGNATURE_FLOAT);

    // Header: signatures (4), version (2), packet ID (4), format (1),
    // packet size (2), context (4), number of modules (1)
    if (data[10] != 0x00)
        return false;  // 0x00 = raw, the only format read here

    const int numModules = data[17];
    size_t offset = HEADER_SIZE;

    for (int i = 0; i < numModules && offset < size; ++i)
    {
        size_t moduleSize = 0;
        if (!readModuleSize(data, size, offset, moduleSize))
            return false;

        const uint8_t type = data[offset];
        if (type == MOD_TRACKABLE || type == MOD_TRACKABLE_TIMESTAMPED)
            if (!parseTrackable(data + offset, moduleSize, type == MOD_TRACKABLE_TIMESTAMPED))
                return false;

        offset += moduleSize;
    }

    return true;
}

bool Decoder::readModuleSize(const uint8_t* data, size_t size, size_t offset, size_t& moduleSize) const
{
    // Every module starts with its type (1 byte) and its size (2 bytes), and the
    // size counts those three bytes.
    if (offset + MODULE_HEADER_SIZE > size)
        return false;

    moduleSize = readUint16(data + offset + 1);
    return moduleSize >= MODULE_HEADER_SIZE && moduleSize <= size - offset;
}

bool Decoder::parseTrackable(const uint8_t* module, size_t size, bool hasTimestamp)
{
    // Type (1), size (2), name length (1), name, timestamp (4, type 0x51 only),
    // number of sub-modules (1), sub-modules
    size_t offset = MODULE_HEADER_SIZE;
    if (offset >= size)
        return false;

    const size_t nameLen = module[offset++];
    if (offset + nameLen + (hasTimestamp ? 4 : 0) + 1 > size)
        return false;

    Trackable trackable;
    trackable.name = spatcore::control::osc::safeStringFromBytes(reinterpret_cast<const char*>(module + offset), static_cast<int>(nameLen));
    offset += nameLen;

    // The name identifies a trackable, typically "1" or "Tracker1": a leading
    // number, or else the digits found anywhere in it.
    trackable.id = trackable.name.getIntValue();
    if (trackable.id == 0 && !trackable.name.startsWithChar('0'))
    {
        const auto digits = trackable.name.retainCharacters("0123456789");
        if (digits.isNotEmpty())
            trackable.id = digits.getIntValue();
    }

    if (hasTimestamp)
        offset += 4;

    const int numSubMods = module[offset++];
    for (int j = 0; j < numSubMods && offset < size; ++j)
    {
        size_t subSize = 0;
        if (!readModuleSize(module, size, offset, subSize))
            return false;

        const uint8_t* sub = module + offset;
        switch (sub[0])
        {
            case MOD_CENTROID:   if (!parseCentroid(sub, subSize, trackable))   return false; break;
            case MOD_QUATERNION: if (!parseQuaternion(sub, subSize, trackable)) return false; break;
            case MOD_EULER:      if (!parseEuler(sub, subSize, trackable))      return false; break;
            default: break;   // tracked points, accelerations, zones: not used
        }

        offset += subSize;
    }

    trackables[trackable.id] = trackable;
    return true;
}

bool Decoder::parseCentroid(const uint8_t* module, size_t size, Trackable& t) const
{
    // Type (1), size (2), latency (2), X, Y, Z (3 doubles) = 29 bytes
    if (size < 29)
        return false;

    t.position.x = readDouble(module + 5);
    t.position.y = readDouble(module + 13);
    t.position.z = readDouble(module + 21);
    t.hasPosition = true;
    return true;
}

bool Decoder::parseQuaternion(const uint8_t* module, size_t size, Trackable& t) const
{
    // Type (1), size (2), latency (2), Qx, Qy, Qz, Qw (4 doubles) = 37 bytes
    if (size < 37)
        return false;

    t.quaternion.qx = readDouble(module + 5);
    t.quaternion.qy = readDouble(module + 13);
    t.quaternion.qz = readDouble(module + 21);
    t.quaternion.qw = readDouble(module + 29);
    t.hasQuaternion = true;
    return true;
}

bool Decoder::parseEuler(const uint8_t* module, size_t size, Trackable& t) const
{
    // Type (1), size (2), latency (2), order (2), R1, R2, R3 (3 doubles, radians) = 31 bytes
    if (size < 31)
        return false;

    t.euler.order = readUint16(module + 5);
    t.euler.r1 = readDouble(module + 7);
    t.euler.r2 = readDouble(module + 15);
    t.euler.r3 = readDouble(module + 23);
    t.hasEuler = true;
    return true;
}

double Decoder::readDouble(const uint8_t* data) const
{
    uint64_t bits = 0;
    for (int i = 0; i < 8; ++i)
        bits = (bits << 8) | data[floatsBigEndian ? i : 7 - i];

    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

uint16_t Decoder::readUint16(const uint8_t* data) const
{
    return static_cast<uint16_t>(intsBigEndian ? ((data[0] << 8) | data[1])
                                               : ((data[1] << 8) | data[0]));
}

} // namespace RTTrP
