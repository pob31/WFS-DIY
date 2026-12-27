#pragma once

#include <juce_data_structures/juce_data_structures.h>
#include <juce_core/juce_core.h>
#include <map>
#include <memory>
#include <mutex>
#include <vector>
#include "PluginAdmMapping.h"

namespace wfs::plugin
{
    enum class ProfileFlow      { Bidirectional, SendOnly };
    enum class CoordTarget      { WfsCartMeters, AdmNormalizedXyz, AdmAed, CustomPerAxis };

    /** A user-facing target processor configuration.
        Decides UI fields, connection flow, address translation, and (for ADM)
        the normalisation/scale used when crossing between metres and [-1, 1]. */
    struct TargetProfile
    {
        juce::String id;
        juce::String displayName;
        ProfileFlow  flow              { ProfileFlow::Bidirectional };
        bool         showHttpField     { true };
        bool         showAdmRxField    { true };
        bool         admEchoEnabled    { false };  // SendOnly profiles can opt in to receiving ADM echoes

        CoordTarget  coordTarget       { CoordTarget::WfsCartMeters };

        PluginAdmMapping::CartesianMappingConfig admCart;
        PluginAdmMapping::PolarMappingConfig     admPolar;

        // For Custom profile: param name -> address template (with {id} placeholder).
        // Reserved keys: "positionX", "positionY", "positionZ" (per-axis 1f),
        //                "positionXYZ" (combined 3f), "positionAed" (combined 3f).
        std::map<juce::String, juce::String> paramAddressMap;
    };

    /** Holds three built-in profiles plus tracks the active one.
        Persists into a small ValueTree node alongside the APVTS state. */
    class TargetProfileRegistry
    {
    public:
        static constexpr const char* kIdWfsDiy  = "wfs-diy";
        static constexpr const char* kIdAdmOsc  = "adm-osc";
        static constexpr const char* kIdCustom  = "custom";

        TargetProfileRegistry();

        // The message thread's side: read, and change through edit().
        const TargetProfile& get (const juce::String& id) const;
        const TargetProfile& active() const  { return get (activeId); }
        juce::String getActiveId() const     { return activeId; }
        juce::StringArray allIds() const;

        void setActive (const juce::String& id);

        /** Change a profile: `change` gets it, and what it made of it is what is
            translated from then on. */
        template <typename Change>
        void edit (const juce::String& id, Change&& change)
        {
            {
                const std::lock_guard<std::mutex> sl (lock);
                change (find (id));
            }
            publish();
        }

        juce::ValueTree toState() const;
        void            fromState (const juce::ValueTree&);

        /** Any thread, the audio thread included, where automation plays back: the
            active profile as it stood when it was last changed. It stays whole for
            as long as it is held, whatever is edited meanwhile. */
        std::shared_ptr<const TargetProfile> snapshot() const;

    private:
        TargetProfile& find (const juce::String& id);
        void publish();

        mutable std::mutex lock;      // the two below: hosts save and load from their own threads
        std::map<juce::String, TargetProfile> profiles;
        juce::String activeId { kIdWfsDiy };

        mutable juce::SpinLock publishedLock;
        std::shared_ptr<const TargetProfile> published;
        std::vector<std::shared_ptr<const TargetProfile>> retired;   // freed here, not by the reader
    };

    /** One outbound OSC event ready for the transport. */
    struct OutEvent
    {
        bool         isThreeFloat { false };
        juce::String path;
        int          channelId    { 0 };  // below 0 when the path names it: it is then not sent
        float        v1           { 0.0f };
        float        v2           { 0.0f };
        float        v3           { 0.0f };
    };

    /** Converts incoming (Track-side) OSC events to outgoing events shaped for
        the active profile. Maintains a small per-channel position cache so
        per-axis updates can be re-projected as combined ADM triples, and so
        that switching profiles mid-session preserves the last known position. */
    class TargetProfileTranslator
    {
    public:
        explicit TargetProfileTranslator (TargetProfileRegistry& r) : registry (r) {}

        void setVariantTag   (int channelId, const juce::String& tag);
        void clearVariantTag (int channelId);

        /** One axis (0 X, 1 Y, 2 Z) as the app reports it. A single-axis send
            carries the other two from this cache, which started at zero. */
        void noteRemotePosition (int channelId, int axis, float value) { updateCacheAxis (channelId, axis, value); }
        void clearAll();

        /** Single-float events from the bridge (typically /wfs/input/<param>). */
        void translate1f (const juce::String& path, int channelId, float value,
                          std::vector<OutEvent>& out);

        /** Three-float events from the bridge (typically /adm/obj/<id>/xyz|aed). */
        void translate3f (const juce::String& path, float v1, float v2, float v3,
                          std::vector<OutEvent>& out);

    private:
        struct CachedPos { float x = 0.0f; float y = 0.0f; float z = 0.0f; bool valid = false; };

        void updateCacheAxis (int channelId, int axis, float value);
        void updateCacheXYZ  (int channelId, float x, float y, float z);
        CachedPos getCache   (int channelId);

        static OutEvent oneFloat (const juce::String& addressTemplate, int channelId, float value);
        static OutEvent threeFloats (const juce::String& addressTemplate, int channelId, float v1, float v2, float v3);
        static void emitCustomPosition (const TargetProfile& profile, int channelId,
                                        const CachedPos& pos, std::vector<OutEvent>& out);
        void emitPositionForActive (int channelId, std::vector<OutEvent>& out);
        void emitNonPosition       (const juce::String& paramName, int channelId, float value,
                                    std::vector<OutEvent>& out);

        static juce::String substituteId (const juce::String& tmpl, int channelId);

        TargetProfileRegistry& registry;
        std::mutex             stateLock;
        std::map<int, CachedPos>     positionCache;
        std::map<int, juce::String>  variantTags;
    };
}
