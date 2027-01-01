#include "../../../spatcore/control/osc/HostLookup.h"     // first

#include "OscTransport.h"

namespace wfs::plugin
{
    OscTransport::OscTransport() = default;

    OscTransport::~OscTransport()
    {
        disconnect();
    }

    bool OscTransport::connect (const juce::String& host, int udpPort)
    {
        // By name, JUCE would send to the first address it finds, which can be an
        // IPv6 one: nothing arrives, and nothing says so
        const auto addresses = spatcore::control::osc::HostLookup::addressesOf (host.trim());
        if (addresses.isEmpty())
        {
            disconnect();
            return false;
        }

        if (open() && connectHere (addresses[0], udpPort))
            return true;
        disconnect();
        return false;
    }

    bool OscTransport::open()
    {
        std::lock_guard<std::mutex> sl (lock);
        if (connected.exchange (false))
            sender.disconnect();
        address.clear();

        // Our own socket, as juce::OSCSender would make it, to know its port
        socket = std::make_unique<juce::DatagramSocket> (true);
        const bool ok = socket->bindToPort (0);
        sourcePort.store (ok ? juce::jmax (0, socket->getBoundPort()) : 0);
        if (! ok)
            socket.reset();
        return ok;
    }

    bool OscTransport::connectHere (const juce::String& numericAddress, int udpPort)
    {
        std::lock_guard<std::mutex> sl (lock);
        if (socket == nullptr)
            return false;
        if (connected.exchange (false))
            sender.disconnect();

        const bool ok = sender.connectToSocket (*socket, numericAddress, udpPort);
        address = ok ? numericAddress : juce::String();
        connected.store (ok);
        return ok;
    }

    bool OscTransport::connectSharing (OscTransport& first, const juce::String& host, int udpPort)
    {
        const auto addresses = spatcore::control::osc::HostLookup::addressesOf (host.trim());
        if (addresses.isEmpty() || &first == this)
        {
            disconnect();
            return false;
        }

        std::scoped_lock sl (lock, first.lock);
        if (connected.load())
            sender.disconnect();
        socket.reset();     // the other one's is used, and stays its own

        const bool ok = first.socket != nullptr
                        && sender.connectToSocket (*first.socket, addresses[0], udpPort);
        sourcePort.store (ok ? first.sourcePort.load() : 0);
        connected.store (ok);
        address = ok ? addresses[0] : juce::String();
        return ok;
    }

    void OscTransport::disconnect()
    {
        std::lock_guard<std::mutex> sl (lock);
        if (connected.exchange (false))
            sender.disconnect();
        socket.reset();
        sourcePort.store (0);
        address.clear();
    }

    bool OscTransport::isAddress (const juce::String& oscPath)
    {
        try
        {
            juce::OSCAddressPattern pattern (oscPath);
            return true;
        }
        catch (const juce::OSCException&)
        {
            return false;
        }
    }

    template <typename... Values>
    bool OscTransport::sendTo (const juce::String& oscPath, Values... values)
    {
        if (! connected.load())
            return false;
        try
        {
            return sender.send (juce::OSCAddressPattern (oscPath), values...);
        }
        catch (const juce::OSCException&)
        {
            return false;
        }
    }

    bool OscTransport::sendInt (const juce::String& oscPath, int channelId, int value)
    {
        std::lock_guard<std::mutex> sl (lock);
        return sendTo (oscPath, channelId, value);
    }

    bool OscTransport::sendFloat (const juce::String& oscPath, int channelId, float value)
    {
        std::lock_guard<std::mutex> sl (lock);
        return channelId < 0 ? sendTo (oscPath, value) : sendTo (oscPath, channelId, value);
    }

    bool OscTransport::sendFloat (const juce::String& oscPath, int channelId, float value, float rampSeconds)
    {
        std::lock_guard<std::mutex> sl (lock);
        return sendTo (oscPath, channelId, value, rampSeconds);
    }

    bool OscTransport::sendFloats3 (const juce::String& oscPath, int channelId, float v1, float v2, float v3)
    {
        std::lock_guard<std::mutex> sl (lock);
        return channelId < 0 ? sendTo (oscPath, v1, v2, v3) : sendTo (oscPath, channelId, v1, v2, v3);
    }
}
