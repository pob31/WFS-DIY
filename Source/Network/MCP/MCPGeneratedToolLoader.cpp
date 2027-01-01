#include "MCPGeneratedToolLoader.h"
#include "MCPGenericDispatch.h"
#include "MCPParameterValidation.h"
#include "MCPCompat.h"
#include "MCPLogger.h"
#include "MCPChannelIds.h"
#include "MCPEffectWrites.h"
#include "MCPNodeChanges.h"
#include "MCPOutputWrites.h"
#include "tools/MuteTools.h"
#include "../../GradientMap/GradientMapData.h"
#include "../../Parameters/WFSValueTreeState.h"
#include "../../Parameters/WFSParameterIDs.h"

namespace WFSNetwork::Tools::Generated
{

// ToolBinding / NudgeBinding and the two dispatch entry points now live in
// namespace Detail (declared in MCPGenericDispatch.h) so hand-written tools
// can share them. Everything below in the anonymous namespace remains
// private to the loader.
using Detail::ToolBinding;
using Detail::NudgeBinding;
using Detail::coerceValue;
using Detail::channelArgToScopeLabel;
using Detail::dispatchGenericSet;
using Detail::dispatchGenericNudge;

namespace
{
    /** Catalog policy: which generated tools appear in tools/list.

        There are ~393 of these, and listing them all made tools/list about
        240KB — roughly 60-70k tokens loaded into a model's context before
        it had been asked anything. Tier-1 and tier-2 entries are therefore
        hidden: `wfs_set_parameter` (and its batch form) covers the same
        parameters, `wfs_nudge_parameter` covers relative moves, and every
        hidden tool remains callable by name for a client that knows it —
        `mcp_describe_parameters` reports the owning `tool_name` for each
        parameter.

        Tier-3 is the deliberate exception. `wfs_set_parameter` refuses
        tier-3 parameters outright, so hiding those eight tools would leave
        the most destructive operations reachable only by guessing an
        unlisted name. They cost ~5KB and stay visible, sorted first, which
        is exactly where an operator-gated action belongs.

        To restore the old full catalog, return true unconditionally — the
        hidden tools are otherwise registered identically. */
    bool shouldListGeneratedTool (int tier) noexcept
    {
        return tier >= 3;
    }

    /** Build a lowercase-keyed lookup of every property name on the live
        ValueTree at startup. Some CSVs declare variables with different
        casing than `WFSParameterIDs.h` (e.g. `StageWidth` vs `stageWidth`);
        this lets the loader resolve to the canonical form before
        constructing `juce::Identifier` (which is case-sensitive). */
    void collectPropertyNamesRecursive (const juce::ValueTree& tree,
                                        std::map<juce::String, juce::String>& out)
    {
        for (int i = 0; i < tree.getNumProperties(); ++i)
        {
            auto canonical = tree.getPropertyName (i).toString();
            out.emplace (canonical.toLowerCase(), canonical);
        }
        for (int i = 0; i < tree.getNumChildren(); ++i)
            collectPropertyNamesRecursive (tree.getChild (i), out);
    }

    std::map<juce::String, juce::String> buildKnownPropertyMap (const WFSValueTreeState& state)
    {
        std::map<juce::String, juce::String> m;
        collectPropertyNamesRecursive (state.getState(), m);
        return m;
    }

    juce::DynamicObject* asObject (const juce::var& v)
    {
        return v.isObject() ? v.getDynamicObject() : nullptr;
    }

    /** Detect which channel-id arg this tool expects (if any). Per-channel
        tools list exactly one of {input_id, output_id, reverb_id, cluster_id}
        in their parameters; global tools list none. */
    juce::String detectChannelArg (const juce::var& parametersSchema)
    {
        auto* obj = asObject (parametersSchema);
        if (obj == nullptr) return {};

        auto props = obj->getProperty ("properties");
        auto* propsObj = asObject (props);
        if (propsObj == nullptr) return {};

        static const juce::StringArray candidates { "input_id", "output_id", "reverb_id", "cluster_id", "effect_id" };
        for (const auto& c : candidates)
            if (propsObj->hasProperty (c))
                return c;
        return {};
    }

    /** Resolve a per-channel tool's 1-based id arg to a 0-based slot; -1 when it
        names no live input, output or effect. */
    int resolveChannelSlot (WFSValueTreeState& state,
                            const juce::String& channelArgName,
                            int displayId)
    {
        return MCPChannel::slotOf (state, channelArgName, displayId);
    }

    /** The node a sub-tree tool writes and the property on it - for the
        setter, and for the undo replay of what it wrote. An error when the
        indices name nothing (a caller error, not an app defect: a fresh
        gradient layer genuinely has no shapes until someone draws one).
        None leaves `node` invalid. */
    ToolResult resolveSubTreeNode (WFSValueTreeState& state, const ToolBinding& binding,
                                   int channelIndex, int subA, int subB,
                                   juce::ValueTree& node, juce::Identifier& property)
    {
        property = juce::Identifier (binding.internalVariable);

        switch (binding.subTree)
        {
        case ToolBinding::SubTree::GradientLayer:
            node = state.getInputGradientLayer (channelIndex, subA);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No gradient-map layer " + juce::String (subA)
                                            + " on that input (layers are 0-2).");
            break;

        case ToolBinding::SubTree::GradientShape:
            node = state.getInputGradientShape (channelIndex, subA, subB);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No shape " + juce::String (subB) + " on gradient-map layer "
                                            + juce::String (subA)
                                            + ". A layer starts with no shapes; they are created in "
                                              "the gradient-map editor.");
            break;

        case ToolBinding::SubTree::GradientAlias:
            // gmLayer0Enabled and friends are routing tokens, not stored
            // properties: the layer is in the name and the property written
            // is gmLayerEnabled. OSC ingress has done this translation by
            // hand since the aliases were introduced; this is the same
            // translation, in the place every other surface goes through.
            node = state.getInputGradientLayer (channelIndex, binding.aliasIndex);
            property = binding.aliasProperty;
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No gradient-map layer " + juce::String (binding.aliasIndex)
                                            + " on that input.");
            break;

        case ToolBinding::SubTree::AdmCartAxis:
            node = state.getADMCartAxis (subA, subB);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No ADM Cartesian mapping " + juce::String (subA)
                                            + " axis " + juce::String (subB)
                                            + " (mappings are 0-3, axes 0=X 1=Y 2=Z).");
            break;

        case ToolBinding::SubTree::AdmPolarMapping:
            node = state.getADMPolarMapping (subA);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No ADM Polar mapping " + juce::String (subA)
                                            + " (mappings are 0-3).");
            break;

        case ToolBinding::SubTree::SamplerCell:
            node = state.getInputSamplerCell (channelIndex, subA);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No sampler cell " + juce::String (subA)
                                            + " on that input (cells are 0-35).");
            break;

        case ToolBinding::SubTree::SamplerSet:
            // set_id is ONE-based on the wire, matching the Sampler tab
            // dropdown, the OSC samplerSet address and QLab cues; the tree
            // stores sets from 0. MCP was the only surface counting from
            // zero, which made "set 1" mean different things depending on
            // which door you came through.
            node = state.getInputSamplerSet (channelIndex, subA - 1);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No sampler set " + juce::String (subA)
                                            + " on that input (sets are numbered from 1). An "
                                              "input starts with no sets; they are created in "
                                              "the Sampler tab.");
            break;

        case ToolBinding::SubTree::NetworkTarget:
            // Slots are 1-6 as the Network tab numbers them; the tree stores
            // them as children from 0.
            node = state.getNetworkTargetState (subA - 1);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No network target " + juce::String (subA)
                                            + " (slots are 1-6, and only configured ones exist).");
            break;

        // Effects: the wire numbers instances, bands and taps from 1, as the
        // Effects tab and OSC do (/wfs/effect/EQgain <fx> <inst> <band> <dB>).
        case ToolBinding::SubTree::EffectInstance:
            node = (property == WFSParameterIDs::effectEQBypass)
                       ? state.getEffectEQSection  (channelIndex, subA - 1)
                       : state.getEffectDynSection (channelIndex, subA - 1);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No module instance " + juce::String (subA)
                                            + " on that effect (instances are 1-2).");
            break;

        case ToolBinding::SubTree::EffectEqBand:
            node = state.getEffectEQBand (channelIndex, subA - 1, subB - 1);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No band " + juce::String (subB) + " on EQ " + juce::String (subA)
                                            + " of that effect (instances are 1-2, bands 1-6).");
            break;

        case ToolBinding::SubTree::EffectTap:
            node = state.getEffectDelayTap (channelIndex, subA - 1);
            if (! node.isValid())
                return ToolResult::error ("invalid_args",
                                          "No delay tap " + juce::String (subA)
                                            + " on that effect (taps are 1-8).");
            break;

        case ToolBinding::SubTree::None:
        default:
            break;
                }

        return ToolResult::ok ({});
    }

    /** Sub-tree tools by name, for the undo replay: their binding, and the
        app hooks a write to them runs (re-audit A4). */
    struct SubTreeTool
    {
        ToolBinding binding;
        const std::function<void (int)>* onSamplerChanged = nullptr;
        const std::function<void (int)>* onGradientMapChanged = nullptr;
    };

    std::map<juce::String, SubTreeTool>& subTreeTools()
    {
        static std::map<juce::String, SubTreeTool> tools;
        return tools;
    }
}  // anonymous namespace

// ---------------------------------------------------------------------------
// Shared dispatch — declared in MCPGenericDispatch.h. Kept in this file so the
// generated-tool path and the hand-written generic tools run identical logic.
// ---------------------------------------------------------------------------
namespace Detail
{
    /** Convert "<scope>_id" → "<scope>" for human-readable descriptions. */
    juce::String channelArgToScopeLabel (const juce::String& argName)
    {
        if (argName == "input_id")   return "input";
        if (argName == "output_id")  return "output";
        if (argName == "reverb_id")  return "reverb";
        if (argName == "cluster_id") return "cluster";
        if (argName == "effect_id")  return "effect";
        return argName;
    }

    /** Is `stored` an accepted value of this enum? The labels' stored values,
        plus 0 for an EQ shape: 0 is the band's OFF, which the parameter range
        allows (eqShapeMin, reverbPreEQshapeMin) though the CSV enum lists only
        the filter shapes. */
    static bool isAcceptedEnumValue (const ToolBinding& binding, int stored)
    {
        if (binding.enumIntValues.contains (stored))
            return true;
        return stored == 0 && binding.internalVariable.containsIgnoreCase ("EQshape");
    }

    /** If the tool's value schema declares an `enum` of strings, map the
        incoming arg from string to its 0-based index in the enum array.
        First try an exact match; if that fails, retry with whitespace
        stripped from both sides — the generator emits "Cluster1" but
        humans / AIs commonly send "Cluster 1" matching the CSV display
        form. On unknown enum values pass through unchanged so the
        validation in dispatchGenericSet can produce a clear error. */
    juce::var coerceValue (const juce::var& incoming, const ToolBinding& binding)
    {
        // The label's STORED value, not its position in the list: the two
        // differ wherever the CSV declares ids (EQ shapes start at 1, reverb
        // models skip 2-3, phaser stages are 4/6/8/12), and the position wrote
        // the wrong value - LowCut landed as OFF.
        auto storedFor = [&binding] (int i)
        {
            return juce::isPositiveAndBelow (i, binding.enumIntValues.size()) ? binding.enumIntValues[i] : i;
        };

        if (binding.enumValues.size() > 0 && incoming.isString())
        {
            const auto s = incoming.toString();
            for (int i = 0; i < binding.enumValues.size(); ++i)
                if (binding.enumValues[i] == s)
                    return juce::var (storedFor (i));

            const auto sNoSpace = s.removeCharacters (" \t");
            for (int i = 0; i < binding.enumValues.size(); ++i)
                if (binding.enumValues[i].removeCharacters (" \t") == sNoSpace)
                    return juce::var (storedFor (i));
        }
        return incoming;
    }

    /** The shared handler logic for every generated setter tool. */
    ToolResult dispatchGenericSet (WFSValueTreeState& state,
                                   const ToolBinding& binding,
                                   const juce::var& args,
                                   ChangeRecord* record)
    {
        if (! args.isObject())
            return ToolResult::error ("invalid_args", "Arguments must be a JSON object");

        // A family tool: resolve the member this call names, then write that
        // member exactly as a tool generated for it alone would
        if (binding.variableTemplate.has_value())
        {
            juce::String errorCode, errorMessage;
            const auto index = MCPToolTemplate::readIndex (*binding.variableTemplate, args,
                                                           errorCode, errorMessage);
            if (! index.has_value())
                return ToolResult::error (errorCode, errorMessage);

            auto member = binding;
            member.internalVariable = binding.variableTemplate->variableFor (*index);
            member.variableTemplate.reset();

            auto result = dispatchGenericSet (state, member, args, record);
            if (result.success)
                if (auto* resultObj = result.value.getDynamicObject())
                    resultObj->setProperty (juce::Identifier (binding.variableTemplate->argName), *index);
            return result;
        }

        auto* argsObj = asObject (args);

        // Resolve channel index (1-based MCP arg → 0-based ValueTree index).
        // input_id is a permanent channel number — the input list may have
        // gaps after deletions, so it resolves through the state lookup.
        int channelIndex = -1;
        int displayId = 0;  // 1-based for descriptions and affected_groups
        if (binding.channelArgName.isNotEmpty())
        {
            if (! argsObj->hasProperty (binding.channelArgName))
                return ToolResult::error ("invalid_args",
                                          "Missing required arg: " + binding.channelArgName);
            displayId = static_cast<int> (argsObj->getProperty (binding.channelArgName));
            channelIndex = resolveChannelSlot (state, binding.channelArgName, displayId);
            if (channelIndex < 0)
                return ToolResult::error ("invalid_args",
                                          binding.channelArgName + " not a live channel: " + juce::String (displayId));
        }

        // Resolve EQ band sub-index (1-based → 0-based)
        int bandIndex = -1;
        if (binding.isEqBand)
        {
            if (! argsObj->hasProperty ("band"))
                return ToolResult::error ("invalid_args", "Missing required arg: band");
            bandIndex = static_cast<int> (argsObj->getProperty ("band")) - 1;
            if (bandIndex < 0)
                return ToolResult::error ("invalid_args", "band out of range");
        }


        // Resolve sub-tree indices. These are zero-based on the wire, unlike the
        // EQ band above, because they index positions the operator sees numbered
        // from zero (layer 0, shape 0) rather than a musician-facing "band 1".
        int subA = -1, subB = -1;
        if (binding.subIndexArgA.isNotEmpty())
        {
            if (! argsObj->hasProperty (binding.subIndexArgA))
                return ToolResult::error ("invalid_args",
                                          "Missing required arg: " + binding.subIndexArgA);
            subA = static_cast<int> (argsObj->getProperty (binding.subIndexArgA));
        }
        if (binding.subIndexArgB.isNotEmpty())
        {
            if (! argsObj->hasProperty (binding.subIndexArgB))
                return ToolResult::error ("invalid_args",
                                          "Missing required arg: " + binding.subIndexArgB);
            subB = static_cast<int> (argsObj->getProperty (binding.subIndexArgB));
        }

        // The node the write actually lands on, when it is not the one
        // getTreeForParameter would pick. Invalid means "that index names
        // nothing", which is a caller error rather than an app defect - a fresh
        // gradient layer genuinely has no shapes until someone draws one.
        juce::ValueTree subTreeNode;
        juce::Identifier subTreeProperty (binding.internalVariable);
        {
            auto resolved = resolveSubTreeNode (state, binding, channelIndex, subA, subB,
                                                subTreeNode, subTreeProperty);
            if (! resolved.success)
                return resolved;
        }

        const bool writesSubTree = subTreeNode.isValid();

        // A gradient layer's white / black are in the layer's own unit, so the
        // schema can only carry the hull (-92..50); the layer decides the rest,
        // as the editor's sliders do (GradientMap::layerValueBounds).
        if (binding.subTree == ToolBinding::SubTree::GradientLayer
            && (binding.internalVariable == "gmLayerWhite" || binding.internalVariable == "gmLayerBlack"))
        {
            const auto raw = argsObj->getProperty (binding.valueArgName);
            const double v = raw.isString() ? raw.toString().getDoubleValue() : static_cast<double> (raw);
            const auto b = GradientMap::layerValueBounds (subA);
            if (! (v >= b.min && v <= b.max))
                return ToolResult::error ("out_of_range",
                                          binding.internalVariable + " " + juce::String (v) + " not in ["
                                            + juce::String (b.min) + ", " + juce::String (b.max) + "] for layer "
                                            + juce::String (subA) + " (0 attenuation dB, 1 height m, 2 HF dB)");
        }

        // Resolve and coerce value. The arg name is "value" for most tools
        // but renamed for self-documenting cases ("name" for renames, "mode"
        // for coordinate-mode dropdowns, etc.) — driven by `value_arg_name`
        // in generated_tools.json.
        if (! argsObj->hasProperty (binding.valueArgName))
            return ToolResult::error ("invalid_args",
                                      "Missing required arg: " + binding.valueArgName);
        juce::var value = coerceValue (argsObj->getProperty (binding.valueArgName), binding);

        {
            auto muteCheck = MCPValidation::validateInputMuteList (binding.internalVariable, value,
                                                                   state.getHighestOutputNumber());
            if (! muteCheck.success)
                return muteCheck;

            auto fileCheck = MCPValidation::validateProjectFileName (binding.internalVariable, value);
            if (! fileCheck.success)
                return fileCheck;
        }

        // Enum validation. After coerceValue (above) has tried both
        // exact and whitespace-tolerant string-to-index lookups, a
        // remaining string can only be valid if it's a numeric literal
        // (loose-typed harnesses sometimes wrap ints in strings). A
        // remaining double must be a whole number. Anything else —
        // "2.7" sent for a cluster selector, fractional doubles, or
        // out-of-range indices — is rejected so the bad value never
        // lands in the ValueTree slot.
        if (! binding.enumValues.isEmpty())
        {
            auto rejectValue = [&] (const juce::String& shown)
            {
                juce::StringArray choices;
                for (int i = 0; i < binding.enumValues.size(); ++i)
                    choices.add (binding.enumValues[i] + "="
                                 + juce::String (juce::isPositiveAndBelow (i, binding.enumIntValues.size())
                                                     ? binding.enumIntValues[i] : i));
                return ToolResult::error ("invalid_enum_value",
                                          "value " + shown.quoted()
                                          + " is not a valid " + binding.internalVariable
                                          + " value (expected one of the labels or its number: "
                                          + choices.joinIntoString (", ") + ")");
            };

            if (value.isString())
            {
                const auto s = value.toString().trim();
                if (s.isEmpty() || ! s.containsOnly ("0123456789.+-eE"))
                    return rejectValue (s);
                const double d = s.getDoubleValue();
                if (! MCPValidation::isExactInt (d))
                    return rejectValue (s);
                value = juce::var (static_cast<int> (d));
            }
            else if (value.isDouble())
            {
                const double d = static_cast<double> (value);
                if (! MCPValidation::isExactInt (d))
                    return rejectValue (juce::String (d));
                value = juce::var (static_cast<int> (d));
            }

            if (! (value.isInt() || value.isInt64()))
                return rejectValue (value.toString());
            const int stored = static_cast<int> (value);
            if (! isAcceptedEnumValue (binding, stored))
                return rejectValue (juce::String (stored));
        }

        // Range gate: the schema declares `minimum`/`maximum` for numeric
        // value args; fail closed on out-of-range so a confirmed AI write
        // can't push outputAttenuation = +1e9 etc. Mirrors the OSC ingress
        // policy in OSCParameterBounds (rejected, not silently clamped).
        // Skipped for enum tools (the string→index path already validated
        // membership in coerceValue).
        // Loose-typed clients (e.g. an MCP harness emitting JSON numbers
        // as strings) get coerced to a numeric var here; the coerced
        // numeric is then both range-checked AND written to the
        // ValueTree, preventing string-in-float-slot corruption.
        if (binding.hasRange && binding.enumValues.isEmpty())
        {
            if (value.isString())
            {
                const auto s = value.toString().trim();
                // Reject empty / non-numeric strings up front
                if (s.isEmpty() || ! s.containsOnly ("0123456789.+-eE"))
                    return ToolResult::error ("invalid_args",
                                              "value not numeric for " + binding.internalVariable
                                              + ": " + s.quoted());
                value = juce::var (s.getDoubleValue());
            }
            if (value.isDouble() || value.isInt() || value.isInt64())
            {
                const double d = static_cast<double> (value);
                if (d < binding.minValue || d > binding.maxValue)
                    return ToolResult::error ("out_of_range",
                                              "value " + juce::String (d, 6)
                                              + " not in [" + juce::String (binding.minValue, 6)
                                              + ", " + juce::String (binding.maxValue, 6) + "] for "
                                              + binding.internalVariable);
            }
        }

        // Type-coerce the var to match the parameter's declared schema type
        // before writing. Stops int-typed vars landing in float ValueTree
        // slots (and vice-versa) when an MCP client sends a numeric of the
        // wrong-but-equivalent type. Skipped for enums (already integer-
        // mapped above) and string-typed params.
        if (binding.isNumericType && binding.enumValues.isEmpty()
            && (value.isDouble() || value.isInt() || value.isInt64()))
        {
            if (binding.isIntegerType)
                value = juce::var (juce::roundToInt (static_cast<double> (value)));
            else
                value = juce::var (static_cast<double> (value));
        }

        const juce::Identifier paramId (binding.internalVariable);

        // The band has to exist: a write to one that does not goes nowhere and
        // used to be reported as done.
        const auto eqFamily = MCPEqBand::familyOf (paramId);
        if (const auto why = MCPEqBand::refuse (state, paramId, channelIndex, bandIndex + 1); why.isNotEmpty())
            return ToolResult::error ("invalid_args", why);
        if (const auto why = MCPValue::toStored (state, paramId, channelIndex, value); why.isNotEmpty())
            return ToolResult::error ("invalid_args", why);
        const auto getBandTree = [&] { return MCPEqBand::node (state, eqFamily, channelIndex, bandIndex); };

        // Refuse before writing, rather than reporting a success we did not earn.
        // The generic path bottoms out in TreeParameterStore::setParameter, which is
        // `if (tree.isValid()) write(...)` with no else and a void return — so a
        // parameter this state cannot resolve is dropped in total silence. Every
        // such tool used to answer ok with the REQUESTED value echoed back, which is
        // why whole families of them were dead for a long time without anyone
        // noticing. EQ bands write their subtree directly and are checked by
        // getBandTree() below, so they are exempt.
        if (! binding.isEqBand && ! writesSubTree && ! state.canWriteParameter (paramId, channelIndex))
        {
            return ToolResult::error ("unwritable_parameter",
                                      "Parameter '" + binding.internalVariable
                                        + "' is advertised but cannot be written: the app "
                                          "has no resolvable home for it. This is an app "
                                          "defect, not a bad argument - please report it.");
        }

        // Capture before-state
        juce::var beforeValue;
        if (binding.isEqBand)
        {
            auto band = getBandTree();
            if (band.isValid())
                beforeValue = band.getProperty (paramId);
        }
        else if (writesSubTree)
        {
            beforeValue = subTreeNode.getProperty (subTreeProperty);
        }
        else
        {
            beforeValue = state.getParameter (paramId, channelIndex);
        }

        // Write. An EQ band, an effect value and a sub-tree value are recorded
        // as whatever changed on the nodes they can reach (MCPNodeChanges.h).
        MCPNodeChanges changes;
        if (binding.isEqBand)
            MCPEqBand::watch (changes, state, eqFamily, channelIndex, bandIndex);
        else if (binding.channelArgName == "effect_id" && MCPEffect::isChannelParameter (paramId))
            changes.watch (state.getEffectState (channelIndex));
        else if (writesSubTree)
            changes.watch (subTreeNode);
        MCPClusterRules::watch (changes, state, paramId, channelIndex);

        if (binding.isEqBand)
        {
            MCPEqBand::write (state, eqFamily, channelIndex, bandIndex, paramId, value, MCPOutput::readBypass (args));
        }
        else if (writesSubTree && binding.channelArgName == "effect_id")
        {
            // An effect module instance, band or tap: the OSC route, with the
            // delay's Pattern take-over (MCPEffectWrites.h).
            MCPEffect::writeSectionValue (state, subTreeNode, subTreeProperty, value);
        }
        else if (writesSubTree)
        {
            // Through the store's write gate (bounds, NaN refusal), like every
            // other MCP write (re-audit section 5).
            state.writeSubTreeProperty (subTreeNode, subTreeProperty, value, state.getActiveUndoManager());
        }
        else if (binding.channelArgName == "effect_id" && MCPEffect::isChannelParameter (paramId))
        {
            // Not setParameter: a reverb type has to expand into its preset and
            // a preset-owned edit has to make the reverb Custom, as over OSC.
            MCPEffect::writeChannelValue (state, channelIndex, paramId, value);
        }
        else if (MCPEffect::isGlobalParameter (paramId))
        {
            WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Effects);
            state.setParameter (paramId, value, channelIndex);
        }
        else if (binding.channelArgName == "output_id" && MCPOutput::isArrayLinked (paramId))
        {
            // Apply to Array, as the Outputs tab (MCPOutputWrites.h); the
            // record gets one sub-write per output that moved.
            MCPOutput::write (state, channelIndex, paramId, value, MCPOutput::readBypass (args), record);
        }
        else
        {
            state.setParameter (paramId, value, channelIndex);
        }
        changes.addTo (record);
        if (writesSubTree)
            MCPNodeChanges::addNode (record, subTreeNode, subTreeProperty, beforeValue);

        // Capture after-state
        juce::var afterValue;
        if (binding.isEqBand)
        {
            auto band = getBandTree();
            if (band.isValid())
                afterValue = band.getProperty (paramId);
        }
        else if (writesSubTree)
        {
            afterValue = subTreeNode.getProperty (subTreeProperty);
        }
        else
        {
            afterValue = state.getParameter (paramId, channelIndex);
        }

        if (record != nullptr)
        {
            record->affectedParameters.addIfNotAlreadyThere (binding.internalVariable);
            record->affectedGroups.push_back ({ displayId, binding.csvSection });

            auto before = std::make_unique<juce::DynamicObject>();
            before->setProperty (paramId, beforeValue);
            record->beforeState = juce::var (before.release());

            auto after = std::make_unique<juce::DynamicObject>();
            after->setProperty (paramId, afterValue);
            record->afterState = juce::var (after.release());

            juce::String desc = "Set " + binding.internalVariable;
            if (binding.channelArgName.isNotEmpty())
            {
                desc += " for " + channelArgToScopeLabel (binding.channelArgName) + " "
                       + juce::String (displayId);
                if (binding.isEqBand)
                    desc += " band " + juce::String (bandIndex + 1);
                // Effects name their module instance / band / tap, which the
                // history would otherwise lose (eq1 and eq2 share every name).
                if (binding.channelArgName == "effect_id" && binding.subIndexArgA.isNotEmpty())
                    desc += " " + binding.subIndexArgA + " " + juce::String (subA);
                if (binding.channelArgName == "effect_id" && binding.subIndexArgB.isNotEmpty())
                    desc += " " + binding.subIndexArgB + " " + juce::String (subB);
            }
            desc += " to " + MCPValue::toClient (state, paramId, value).toString();
            record->operatorDescription = desc;
        }

        auto result = std::make_unique<juce::DynamicObject>();
        result->setProperty ("variable", binding.internalVariable);
        if (binding.channelArgName.isNotEmpty())
            result->setProperty ("channel_id", displayId);
        if (binding.isEqBand)
            result->setProperty ("band", bandIndex + 1);
        // The value that LANDED, not the one that was asked for. They differ whenever
        // the state clamps or re-routes, and reporting the request hid exactly that.
        // `requested` stays alongside so a clamp is visible rather than merely implied.
        result->setProperty ("value", MCPValue::toClient (state, paramId, afterValue));
        if (afterValue != value)
            result->setProperty ("requested", value);
        result->setProperty ("before", MCPValue::toClient (state, paramId, beforeValue));
        if (binding.channelArgName == "output_id" && MCPOutput::isArrayLinked (paramId) && record != nullptr)
            result->setProperty ("array_members_changed", MCPOutput::othersMoved (record, channelIndex));
        return ToolResult::ok (juce::var (result.release()));
    }
}  // namespace Detail

namespace
{
    /** Read min/max from a tool entry's `parameters.properties.value` schema.
        Returns false if the schema doesn't declare a numeric range (e.g.
        string-typed values or enums). */
    bool extractValueRange (const juce::var& parametersSchema, double& outMin, double& outMax)
    {
        auto* paramsObj = asObject (parametersSchema);
        if (paramsObj == nullptr) return false;
        auto props = paramsObj->getProperty ("properties");
        auto* propsObj = asObject (props);
        if (propsObj == nullptr) return false;
        auto valueProp = propsObj->getProperty ("value");
        auto* valueObj = asObject (valueProp);
        if (valueObj == nullptr) return false;

        auto minVar = valueObj->getProperty ("minimum");
        auto maxVar = valueObj->getProperty ("maximum");
        if (! minVar.isDouble() && ! minVar.isInt()) return false;
        if (! maxVar.isDouble() && ! maxVar.isInt()) return false;

        outMin = static_cast<double> (minVar);
        outMax = static_cast<double> (maxVar);
        return true;
    }

    /** Tell the app a sampler cell or set changed on the channel `args` names:
        SamplerManager keeps its own copy, and the audio thread reads that, not
        the tree. The setters did this; the nudges did not, so a nudged sampler
        value never reached the audio (re-audit section 5). */
    void notifySamplerChange (WFSValueTreeState& state, const ToolBinding& binding, const juce::var& args,
                              const std::function<void (int)>* onSamplerChanged)
    {
        if (onSamplerChanged == nullptr || ! *onSamplerChanged)
            return;

        if (auto* argsObj = args.getDynamicObject())
            if (argsObj->hasProperty (binding.channelArgName))
            {
                const int slot = resolveChannelSlot (
                    state, binding.channelArgName,
                    static_cast<int> (argsObj->getProperty (binding.channelArgName)));
                if (slot >= 0)
                    (*onSamplerChanged) (slot);
            }
    }

}  // anonymous namespace

namespace Detail
{
    /** Nudge dispatcher: read-modify-write with clamping. */
    ToolResult dispatchGenericNudge (WFSValueTreeState& state,
                                     const NudgeBinding& binding,
                                     const juce::var& args,
                                     ChangeRecord* record)
    {
        if (! args.isObject())
            return ToolResult::error ("invalid_args", "Arguments must be a JSON object");

        // A family tool: the member this call names, as in dispatchGenericSet
        if (binding.variableTemplate.has_value())
        {
            juce::String errorCode, errorMessage;
            const auto index = MCPToolTemplate::readIndex (*binding.variableTemplate, args,
                                                           errorCode, errorMessage);
            if (! index.has_value())
                return ToolResult::error (errorCode, errorMessage);

            auto member = binding;
            member.internalVariable = binding.variableTemplate->variableFor (*index);
            member.variableTemplate.reset();

            auto result = dispatchGenericNudge (state, member, args, record);
            if (result.success)
                if (auto* resultObj = result.value.getDynamicObject())
                    resultObj->setProperty (juce::Identifier (binding.variableTemplate->argName), *index);
            return result;
        }

        auto* argsObj = asObject (args);

        // Resolve channel index (input_id is a permanent channel number —
        // the input list may have gaps after deletions)
        int channelIndex = -1;
        int displayId = 0;
        if (binding.channelArgName.isNotEmpty())
        {
            if (! argsObj->hasProperty (binding.channelArgName))
                return ToolResult::error ("invalid_args",
                                          "Missing required arg: " + binding.channelArgName);
            displayId = static_cast<int> (argsObj->getProperty (binding.channelArgName));
            channelIndex = resolveChannelSlot (state, binding.channelArgName, displayId);
            if (channelIndex < 0)
                return ToolResult::error ("invalid_args",
                                          binding.channelArgName + " not a live channel: " + juce::String (displayId));
        }

        // Resolve direction
        if (! argsObj->hasProperty ("direction"))
            return ToolResult::error ("invalid_args", "Missing required arg: direction");
        const auto direction = argsObj->getProperty ("direction").toString();
        if (direction != "inc" && direction != "dec")
            return ToolResult::error ("invalid_args", "direction must be 'inc' or 'dec'");

        // Resolve amount (default 1.0). A NaN amount made the nudged value NaN,
        // and the sampler nodes are written directly, past the store's rule.
        double amount = 1.0;
        if (argsObj->hasProperty ("amount"))
        {
            ToolResult notANumber;
            if (! MCPValidation::readFiniteNumber (*argsObj, "amount", amount, notANumber))
                return notANumber;
        }
        const double signedDelta = (direction == "dec") ? -amount : amount;

        const juce::Identifier paramId (binding.internalVariable);

        // A nudge on a sub-tree parameter needs the same node resolution the
        // setter does. Only the sampler families have nudge variants today (the
        // codegen copies every setter argument into them), so this handles those
        // two and refuses anything else that grows one without being wired here,
        // rather than silently nudging a value read as 0 into a node nobody owns.
        juce::ValueTree nudgeNode;
        if (binding.subTree == ToolBinding::SubTree::SamplerCell
            || binding.subTree == ToolBinding::SubTree::SamplerSet)
        {
            if (! argsObj->hasProperty (binding.subIndexArgA))
                return ToolResult::error ("invalid_args",
                                          "Missing required arg: " + binding.subIndexArgA);
            const int subIdx = static_cast<int> (argsObj->getProperty (binding.subIndexArgA));
            const bool isCell = binding.subTree == ToolBinding::SubTree::SamplerCell;
            // Sets are ONE-based on the wire, as in the setter above: the nudge
            // passed the raw id, so "set 1" nudged set 2 and the last set was
            // "not on that input" (re-audit section 5).
            nudgeNode = isCell ? state.getInputSamplerCell (channelIndex, subIdx)
                               : state.getInputSamplerSet  (channelIndex, subIdx - 1);
            if (! nudgeNode.isValid())
                return ToolResult::error ("invalid_args",
                                          isCell ? "No sampler cell " + juce::String (subIdx)
                                                     + " on that input (cells are 0-35)."
                                                 : "No sampler set " + juce::String (subIdx)
                                                     + " on that input (sets are numbered from 1).");
        }
        else if (binding.subTree == ToolBinding::SubTree::EffectInstance
              || binding.subTree == ToolBinding::SubTree::EffectEqBand
              || binding.subTree == ToolBinding::SubTree::EffectTap)
        {
            int subA = -1, subB = -1;
            for (auto* arg : { &binding.subIndexArgA, &binding.subIndexArgB })
                if (arg->isNotEmpty() && ! argsObj->hasProperty (*arg))
                    return ToolResult::error ("invalid_args", "Missing required arg: " + *arg);
            if (binding.subIndexArgA.isNotEmpty()) subA = static_cast<int> (argsObj->getProperty (binding.subIndexArgA));
            if (binding.subIndexArgB.isNotEmpty()) subB = static_cast<int> (argsObj->getProperty (binding.subIndexArgB));

            juce::Identifier property;
            auto resolved = resolveSubTreeNode (state, binding, channelIndex, subA, subB, nudgeNode, property);
            if (! resolved.success)
                return resolved;
        }
        else if (binding.subTree != ToolBinding::SubTree::None)
        {
            return ToolResult::error ("unsupported",
                                      "Relative adjustment is not wired for this parameter's "
                                      "storage. Use the matching set tool.");
        }

        // Same refusal as the setter path: a nudge on an unresolvable parameter
        // reads void as 0, adds the delta and writes nowhere, so the reported
        // before/after are both null and the caller has no idea why.
        if (! nudgeNode.isValid() && ! state.canWriteParameter (paramId, channelIndex))
        {
            return ToolResult::error ("unwritable_parameter",
                                      "Parameter '" + binding.internalVariable
                                        + "' is advertised but cannot be written: the app "
                                          "has no resolvable home for it. This is an app "
                                          "defect, not a bad argument - please report it.");
        }

        // Read current — coerce to double for arithmetic.
        const auto beforeVar = nudgeNode.isValid() ? nudgeNode.getProperty (paramId)
                                                   : state.getParameter (paramId, channelIndex);
        const double beforeValue = static_cast<double> (beforeVar);
        if (! std::isfinite (beforeValue))
            return ToolResult::error ("invalid_state",
                                      "'" + binding.internalVariable + "' does not hold a number "
                                        "to adjust; set it with the matching set tool first.");

        // Apply delta, clamp if range known.
        double newValue = beforeValue + signedDelta;
        if (binding.hasRange)
            newValue = juce::jlimit (binding.minValue, binding.maxValue, newValue);

        // Preserve integer type if the original was int (avoid 0.0 → 0 widening surprises).
        juce::var writeValue;
        if (beforeVar.isInt())
            writeValue = juce::var (juce::roundToInt (newValue));
        else
            writeValue = juce::var (newValue);

        const bool isEffect = binding.channelArgName == "effect_id";
        MCPNodeChanges changes;
        if (isEffect && MCPEffect::isChannelParameter (paramId))
            changes.watch (state.getEffectState (channelIndex));
        else if (nudgeNode.isValid())
            changes.watch (nudgeNode);
        MCPClusterRules::watch (changes, state, paramId, channelIndex);

        if (nudgeNode.isValid() && isEffect)
            MCPEffect::writeSectionValue (state, nudgeNode, paramId, writeValue);
        else if (nudgeNode.isValid())
            state.writeSubTreeProperty (nudgeNode, paramId, writeValue, state.getActiveUndoManager());
        else if (isEffect && MCPEffect::isChannelParameter (paramId))
            MCPEffect::writeChannelValue (state, channelIndex, paramId, writeValue);
        else if (binding.channelArgName == "output_id" && MCPOutput::isArrayLinked (paramId))
            MCPOutput::write (state, channelIndex, paramId, writeValue, MCPOutput::readBypass (args), record);
        else
            state.setParameter (paramId, writeValue, channelIndex);
        changes.addTo (record);
        if (nudgeNode.isValid())
            MCPNodeChanges::addNode (record, nudgeNode, paramId, beforeVar);

        const auto afterVar = nudgeNode.isValid() ? nudgeNode.getProperty (paramId)
                                                  : state.getParameter (paramId, channelIndex);

        if (record != nullptr)
        {
            record->affectedParameters.addIfNotAlreadyThere (binding.internalVariable);
            record->affectedGroups.push_back ({ displayId, binding.csvSection });

            auto before = std::make_unique<juce::DynamicObject>();
            before->setProperty (paramId, beforeVar);
            record->beforeState = juce::var (before.release());

            auto after = std::make_unique<juce::DynamicObject>();
            after->setProperty (paramId, afterVar);
            record->afterState = juce::var (after.release());

            juce::String desc = "Nudged " + binding.internalVariable;
            if (binding.channelArgName.isNotEmpty())
                desc += " for " + channelArgToScopeLabel (binding.channelArgName) + " " + juce::String (displayId);
            const juce::String signedAmount = (signedDelta >= 0 ? "+" : "") + juce::String (signedDelta, 3);
            desc += " by " + signedAmount + " (now " + afterVar.toString() + ")";
            record->operatorDescription = desc;
        }

        auto result = std::make_unique<juce::DynamicObject>();
        result->setProperty ("variable", binding.internalVariable);
        if (binding.channelArgName.isNotEmpty())
            result->setProperty ("channel_id", displayId);
        result->setProperty ("direction", direction);
        result->setProperty ("amount", amount);
        result->setProperty ("before", beforeVar);
        result->setProperty ("after", afterVar);
        return ToolResult::ok (juce::var (result.release()));
    }
}  // namespace Detail

namespace
{
    /** Build the binding metadata for one tool entry. Returns false only on
        truly-malformed entries (missing name, or neither internal_variable nor
        a usable internal_variable_template). When a
        case-only mismatch with the live ValueTree is detected, the canonical
        casing from the tree is used; otherwise the raw `internal_variable`
        from the JSON is preserved so per-channel tools that haven't yet
        materialized a tree property at startup still register. Truly-bogus
        variable names will surface at write time as no-op writes, which is
        no worse than the AI sending an unknown tool name. */
    bool buildBinding (const juce::DynamicObject& toolObj,
                       const std::map<juce::String, juce::String>& knownProps,
                       ToolBinding& outBinding,
                       juce::String& outSkipReason)
    {
        outBinding.name             = toolObj.getProperty ("name").toString();
        auto rawVariable            = toolObj.getProperty ("internal_variable").toString();
        outBinding.csvSection       = toolObj.getProperty ("csv_section").toString();
        const auto valueArgName     = toolObj.getProperty ("value_arg_name").toString();
        if (valueArgName.isNotEmpty())
            outBinding.valueArgName = valueArgName;

        // A family tool carries a template where the variable would be; each
        // call's index argument picks the member (MCPToolTemplate.h). Skipped
        // for that reason alone, the whole array-attenuation family was out of
        // MCP's reach.
        if (rawVariable.isEmpty())
            if ((outBinding.variableTemplate = MCPToolTemplate::read (toolObj)).has_value())
                rawVariable = outBinding.variableTemplate->variableTemplate;

        if (outBinding.name.isEmpty() || rawVariable.isEmpty())
        {
            outSkipReason = toolObj.hasProperty ("internal_variable_template")
                              ? "internal_variable_template names no bounded integer argument"
                              : "missing name or internal_variable";
            return false;
        }

        // Case-correct against the live ValueTree's known property names.
        // Defends against CSV-vs-WFSParameterIDs.h drift (e.g. CSV has
        // `StageWidth` from spreadsheet auto-capitalization but the C++
        // identifier is `stageWidth`). When there's no live-tree match,
        // fall through with the raw value — many params only get a property
        // when their section is materialized, so absence here doesn't mean
        // the variable is bogus.
        auto it = knownProps.find (rawVariable.toLowerCase());
        outBinding.internalVariable = (it != knownProps.end()) ? it->second : rawVariable;

        const auto parameters = toolObj.getProperty ("parameters");
        outBinding.channelArgName = detectChannelArg (parameters);

        if (auto* paramsObj = asObject (parameters))
        {
            const auto props = paramsObj->getProperty ("properties");
            if (auto* propsObj = asObject (props))
            {
                outBinding.isEqBand = propsObj->hasProperty ("band");

                // Sub-tree detection, from the schema rather than a name test,
                // so the codegen stays the single source of truth about which
                // parameters need an extra index. The three gmLayerNEnabled
                // aliases are the exception: they carry no index argument
                // because the layer is baked into the name, and they are not
                // stored properties at all - the OSC path has translated them
                // to (layer N, gmLayerEnabled) by hand for years.
                if (outBinding.channelArgName == "effect_id" && propsObj->hasProperty ("effect_band"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::EffectEqBand;
                    outBinding.subIndexArgA = "instance";
                    outBinding.subIndexArgB = "effect_band";
                }
                else if (outBinding.channelArgName == "effect_id" && propsObj->hasProperty ("instance"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::EffectInstance;
                    outBinding.subIndexArgA = "instance";
                }
                else if (outBinding.channelArgName == "effect_id" && propsObj->hasProperty ("tap"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::EffectTap;
                    outBinding.subIndexArgA = "tap";
                }
                else if (outBinding.internalVariable.startsWith ("samplerCell"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::SamplerCell;
                    outBinding.subIndexArgA = "cell_id";
                }
                else if (outBinding.internalVariable.startsWith ("samplerSet"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::SamplerSet;
                    outBinding.subIndexArgA = "set_id";
                }
                else if (outBinding.internalVariable.startsWith ("networkTS"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::NetworkTarget;
                    outBinding.subIndexArgA = "target_id";
                }
                else if (outBinding.internalVariable.startsWith ("admCart"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::AdmCartAxis;
                    outBinding.subIndexArgA = "mapping";
                    outBinding.subIndexArgB = "axis";
                }
                else if (outBinding.internalVariable.startsWith ("admPolar"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::AdmPolarMapping;
                    outBinding.subIndexArgA = "mapping";
                }
                else if (outBinding.internalVariable.startsWith ("gmShape"))
                {
                    outBinding.subTree      = ToolBinding::SubTree::GradientShape;
                    outBinding.subIndexArgA = "layer";
                    outBinding.subIndexArgB = "shape";
                }
                else if (outBinding.internalVariable.startsWith ("gmLayer"))
                {
                    const auto suffix = outBinding.internalVariable.substring (7);
                    if (suffix.startsWith ("0") || suffix.startsWith ("1") || suffix.startsWith ("2"))
                    {
                        outBinding.subTree      = ToolBinding::SubTree::GradientAlias;
                        outBinding.aliasIndex   = suffix.substring (0, 1).getIntValue();
                        outBinding.aliasProperty = WFSParameterIDs::gmLayerEnabled;
                    }
                    else
                    {
                        outBinding.subTree      = ToolBinding::SubTree::GradientLayer;
                        outBinding.subIndexArgA = "layer";
                    }
                }

                // Look up the enum on the actual value-arg (which may have
                // been renamed to "name"/"mode"/"shape"/"protocol").
                const auto valueProp = propsObj->getProperty (outBinding.valueArgName);
                if (auto* valuePropObj = asObject (valueProp))
                {
                    const auto enumVar = valuePropObj->getProperty ("enum");
                    if (enumVar.isArray())
                        for (const auto& e : *enumVar.getArray())
                            outBinding.enumValues.add (e.toString());

                    // The value each label stores. Positional unless the CSV
                    // declared ids, in which case the manifest carries the map
                    // (the registry reads the same map, MCPParameterRegistry).
                    const auto map = toolObj.getProperty ("enum_string_to_int");
                    for (int i = 0; i < outBinding.enumValues.size(); ++i)
                    {
                        const auto v = map.isObject() ? map.getDynamicObject()->getProperty (
                                                            juce::Identifier (outBinding.enumValues[i]))
                                                      : juce::var();
                        outBinding.enumIntValues.add (v.isInt() || v.isInt64() || v.isDouble()
                                                        ? static_cast<int> (v) : i);
                    }

                    // Pick up the JSON-Schema type so dispatchGenericSet can
                    // write int vs double correctly. Without this, the AI
                    // sending an int for a float param stores int-typed in
                    // the float slot (the same class of corruption that the
                    // string-coercion fix already handles).
                    const auto typeStr = valuePropObj->getProperty ("type").toString();
                    if (typeStr == "integer")
                    {
                        outBinding.isIntegerType = true;
                        outBinding.isNumericType = true;
                    }
                    else if (typeStr == "number")
                    {
                        outBinding.isNumericType = true;
                    }
                }
            }
        }

        return true;
    }
} // anonymous namespace

LoadStats loadGeneratedTools (MCPToolRegistry& registry,
                              WFSValueTreeState& state,
                              const juce::File& jsonPath,
                              MCPLogger& mcpLogger,
                              const std::function<void()>* onTopologyChanged,
                              const std::function<void (int)>* onGradientMapChanged,
                              const std::function<void (int)>* onSamplerChanged)
{
    LoadStats stats;

    if (! jsonPath.existsAsFile())
    {
        stats.errorMessage = "generated_tools.json not found at " + jsonPath.getFullPathName();
        mcpLogger.logError (stats.errorMessage);
        return stats;
    }

    const juce::var rootVar = juce::JSON::parse (jsonPath);
    auto* rootObj = asObject (rootVar);
    if (rootObj == nullptr)
    {
        stats.errorMessage = "generated_tools.json: failed to parse as JSON object";
        mcpLogger.logError (stats.errorMessage);
        return stats;
    }

    const auto toolsArr = rootObj->getProperty ("tools");
    if (! toolsArr.isArray())
    {
        stats.errorMessage = "generated_tools.json: 'tools' is not an array";
        mcpLogger.logError (stats.errorMessage);
        return stats;
    }

    const auto knownProps = buildKnownPropertyMap (state);

    // Side map populated during the tools[] pass and consumed by the
    // nudge_tools[] pass for clamp-range lookup. Keyed by canonical
    // internal_variable so case-corrected nudges still find their range.
    std::map<juce::String, std::pair<double, double>> rangeByVariable;

    for (const auto& toolVar : *toolsArr.getArray())
    {
        auto* toolObj = asObject (toolVar);
        if (toolObj == nullptr) { stats.skipped++; continue; }

        ToolBinding binding;
        juce::String skipReason;
        if (! buildBinding (*toolObj, knownProps, binding, skipReason))
        {
            stats.skipped++;
            DBG ("MCPGeneratedToolLoader: skipping tool '"
                 << toolObj->getProperty ("name").toString() << "': " << skipReason);
            continue;
        }

        // Stash the value range (if any) so the matching nudge variant can
        // clamp during read-modify-write, and also bind it to this set
        // tool so dispatchGenericSet can fail-closed on out-of-range.
        const auto parameters = toolObj->getProperty ("parameters");
        double rmin = 0.0, rmax = 0.0;
        if (extractValueRange (parameters, rmin, rmax))
        {
            rangeByVariable[binding.internalVariable] = { rmin, rmax };
            binding.hasRange = true;
            binding.minValue = rmin;
            binding.maxValue = rmax;
        }

        // Array-linked output parameters take the Ctrl/Cmd bypass as an argument.
        if (binding.channelArgName == "output_id"
            && MCPOutput::isArrayLinked (juce::Identifier (binding.internalVariable)))
            if (auto* props = parameters.getProperty ("properties", {}).getDynamicObject())
                props->setProperty (MCPOutput::bypassArgName, MCPOutput::bypassArgSchema());

        ToolDescriptor d;
        d.name           = binding.name;
        d.description    = toolObj->getProperty ("description").toString();
        d.inputSchema    = parameters;
        d.modifiesState  = true;
        // Phase 6: read tier from generated_tools.json (1 default).
        if (toolObj->hasProperty ("tier"))
            d.tier = juce::jlimit (1, 3, static_cast<int> (toolObj->getProperty ("tier")));
        d.listable = shouldListGeneratedTool (d.tier);

        // A mute row that leaves nothing on asks first, as mute_all does
        if (binding.internalVariable == WFSParameterIDs::inputMutes.toString()
            || binding.internalVariable == WFSParameterIDs::effectMutes.toString()
            || binding.internalVariable == WFSParameterIDs::reverbMutes.toString())
        {
            const auto kind = binding.internalVariable == WFSParameterIDs::inputMutes.toString()  ? juce::String ("input")
                            : binding.internalVariable == WFSParameterIDs::effectMutes.toString() ? juce::String ("effect") : juce::String ("reverb");
            d.tierForArgs = [&state, kind, valueArg = binding.valueArgName] (const juce::var& args)
            {
                return Tools::Mutes::tierByState ([&state, kind, valueArg, args]
                {
                    return Tools::Mutes::rowSilencesTheChannel (state, Tools::Mutes::detail::family (kind), args, valueArg);
                });
            };
            d.description += " A row that leaves the channel on no output that plays asks for confirmation: re-call with the token it returns.";
            if (auto* props = parameters.getProperty ("properties", {}).getDynamicObject())
                props->setProperty ("confirm", Tools::Args::confirmArg());
        }

        // The mute of a whole effect channel is the same thing under another name
        if (binding.internalVariable == WFSParameterIDs::effectMute.toString() && d.tier == 1)
        {
            d.tierForArgs = [&state, valueArg = binding.valueArgName] (const juce::var& args)
            {
                const auto value = args.getProperty (juce::Identifier (valueArg), {}).toString().trim();
                if (! (value.equalsIgnoreCase ("MUTE") || value.equalsIgnoreCase ("true") || value.getIntValue() != 0))
                    return 1;
                return Tools::Mutes::tierByState ([&state, id = static_cast<int> (args.getProperty ("effect_id", 0))]
                {
                    const int slot = state.getSlotForEffectNumber (id);
                    return slot >= 0 && WFSVar::toInt (state.getEffectParameter (slot, WFSParameterIDs::effectMute), 0) == 0;
                });
            };
            d.description += " MUTE asks for confirmation: re-call with the token it returns.";
            if (auto* props = parameters.getProperty ("properties", {}).getDynamicObject())
                props->setProperty ("confirm", Tools::Args::confirmArg());
        }
        // A channel-count write restructures the session; everything else is a
        // value change the engine already follows. Deciding here, from the bound
        // variable, keeps the knowledge in one place rather than in a name test
        // inside the dispatcher.
        // A gradient write changes the tree; the rasterised map that actually
        // feeds the audio offsets is a cache and has to be rebuilt for the
        // channel that changed - not for whichever one the GUI happens to show.
        const bool isGradientWrite =
               binding.subTree == ToolBinding::SubTree::GradientLayer
            || binding.subTree == ToolBinding::SubTree::GradientShape
            || binding.subTree == ToolBinding::SubTree::GradientAlias;

        // Sampler writes have the same shape of problem as gradient writes:
        // SamplerManager keeps its own copy, and the tree is not what the audio
        // thread reads.
        const bool isSamplerWrite =
               binding.subTree == ToolBinding::SubTree::SamplerCell
            || binding.subTree == ToolBinding::SubTree::SamplerSet;

        const bool isChannelCount =
               binding.internalVariable == WFSParameterIDs::inputChannels.toString()
            || binding.internalVariable == WFSParameterIDs::outputChannels.toString()
            || binding.internalVariable == WFSParameterIDs::reverbChannels.toString()
            || binding.internalVariable == WFSParameterIDs::effectChannels.toString();

        if (binding.subTree != ToolBinding::SubTree::None)
            subTreeTools()[binding.name] = { binding, onSamplerChanged, onGradientMapChanged };

        d.handler = [&state, binding, isChannelCount, isGradientWrite, isSamplerWrite,
                     onTopologyChanged, onGradientMapChanged, onSamplerChanged]
                    (const juce::var& args, ChangeRecord* record) -> ToolResult
        {
            // Channel structure is stopped-only. The GUI enforces that by greying
            // its I/O controls; nothing enforced it here, so a remote caller could
            // resize the routing matrices under a live audio callback.
            if (isChannelCount && state.isProcessingEnabled())
                return ToolResult::error ("engine_running",
                                          "Cannot change the channel count while the audio "
                                          "engine is running. Channel structure is "
                                          "stopped-only: stop processing first (System "
                                          "Config > Run DSP), then retry.");

            auto result = dispatchGenericSet (state, binding, args, record);
            if (result.success && isChannelCount
                && onTopologyChanged != nullptr && *onTopologyChanged)
                (*onTopologyChanged)();

            // Filed but not undoable, like the hand-written channel tools
            // (ChannelLifecycleTools::markStructural): undo would write the
            // count into the tree alone, with no processing refusal and no
            // topology callback (re-audit 2026-09-29, M3).
            if (result.success && isChannelCount && record != nullptr)
            {
                record->undoable = false;
                record->operatorDescription += " (structural change - not undoable)";
            }

            if (result.success && isSamplerWrite)
                notifySamplerChange (state, binding, args, onSamplerChanged);

            if (result.success && isGradientWrite
                && onGradientMapChanged != nullptr && *onGradientMapChanged)
            {
                if (auto* argsObj = args.getDynamicObject())
                    if (argsObj->hasProperty (binding.channelArgName))
                    {
                        // Same resolution the write used, so the rebuild lands on
                        // the slot that changed. resolveChannelSlot latches input
                        // numbering, which the dispatch above has already done.
                        const int slot = resolveChannelSlot (
                            state, binding.channelArgName,
                            static_cast<int> (argsObj->getProperty (binding.channelArgName)));
                        if (slot >= 0)
                            (*onGradientMapChanged) (slot);
                    }
            }
            return result;
        };

        registry.registerTool (std::move (d));
        stats.toolsLoaded++;
    }

    // Phase 2 Block 2 — nudge variants. Same binding builder, plus the
    // {min, max} side-map populated above for clamping the read-modify-write.
    const auto nudgeArr = rootObj->getProperty ("nudge_tools");
    if (nudgeArr.isArray())
    {
        for (const auto& toolVar : *nudgeArr.getArray())
        {
            auto* toolObj = asObject (toolVar);
            if (toolObj == nullptr) { stats.skipped++; continue; }

            ToolBinding base;
            juce::String skipReason;
            if (! buildBinding (*toolObj, knownProps, base, skipReason))
            {
                stats.skipped++;
                DBG ("MCPGeneratedToolLoader: skipping nudge '"
                     << toolObj->getProperty ("name").toString() << "': " << skipReason);
                continue;
            }

            NudgeBinding binding;
            static_cast<ToolBinding&> (binding) = base;

            auto rangeIt = rangeByVariable.find (binding.internalVariable);
            if (rangeIt != rangeByVariable.end())
            {
                binding.hasRange = true;
                binding.minValue = rangeIt->second.first;
                binding.maxValue = rangeIt->second.second;
            }
            // No-range nudges still register; clamp is just skipped. Most
            // bool/enum nudges fall in this bucket and rarely make sense
            // anyway, but the AI's call should fail closed at write time
            // rather than at registration.

            auto nudgeParameters = toolObj->getProperty ("parameters");
            if (binding.channelArgName == "output_id"
                && MCPOutput::isArrayLinked (juce::Identifier (binding.internalVariable)))
                if (auto* props = nudgeParameters.getProperty ("properties", {}).getDynamicObject())
                    props->setProperty (MCPOutput::bypassArgName, MCPOutput::bypassArgSchema());

            ToolDescriptor d;
            d.name           = binding.name;
            d.description    = toolObj->getProperty ("description").toString();
            d.inputSchema    = nudgeParameters;
            d.modifiesState  = true;
            if (toolObj->hasProperty ("tier"))
                d.tier = juce::jlimit (1, 3, static_cast<int> (toolObj->getProperty ("tier")));
            d.listable = shouldListGeneratedTool (d.tier);
            const bool isSamplerNudge =
                   binding.subTree == ToolBinding::SubTree::SamplerCell
                || binding.subTree == ToolBinding::SubTree::SamplerSet;
            if (binding.subTree != ToolBinding::SubTree::None)
                subTreeTools()[binding.name] = { static_cast<const ToolBinding&> (binding), onSamplerChanged, nullptr };
            d.handler = [&state, binding, isSamplerNudge, onSamplerChanged]
                        (const juce::var& args, ChangeRecord* record) -> ToolResult
            {
                auto result = dispatchGenericNudge (state, binding, args, record);
                if (result.success && isSamplerNudge)
                    notifySamplerChange (state, binding, args, onSamplerChanged);
                return result;
            };

            registry.registerTool (std::move (d));
            stats.nudgeToolsLoaded++;
        }
    }

    mcpLogger.logInfo ("Loaded " + juce::String (stats.toolsLoaded)
                       + " generated tools + " + juce::String (stats.nudgeToolsLoaded)
                       + " nudge variants (" + juce::String (stats.skipped)
                       + " skipped - see DBG output for variable-name mismatches)");

    return stats;
}

bool replaySubTreeWrite (WFSValueTreeState& state, const juce::String& toolName,
                         const juce::var& arguments, const juce::var& payload, juce::String& error,
                         juce::ValueTree node)
{
    const auto it = subTreeTools().find (toolName);
    if (it == subTreeTools().end())
        return false;   // not a sub-tree tool: the caller's generic path applies

    const auto& tool = it->second;
    const auto& binding = tool.binding;
    auto* argsObj = arguments.getDynamicObject();
    auto* payloadObj = payload.getDynamicObject();
    if (argsObj == nullptr || payloadObj == nullptr)
    {
        error = "Record's arguments or payload are not objects";
        return true;
    }

    int channelIndex = -1;
    if (binding.channelArgName.isNotEmpty())
    {
        channelIndex = resolveChannelSlot (state, binding.channelArgName,
                                           static_cast<int> (argsObj->getProperty (binding.channelArgName)));
        if (channelIndex < 0)
        {
            error = binding.channelArgName + " " + argsObj->getProperty (binding.channelArgName).toString()
                    + " is no longer live";
            return true;
        }
    }

    const int subA = binding.subIndexArgA.isNotEmpty() ? static_cast<int> (argsObj->getProperty (binding.subIndexArgA)) : -1;
    const int subB = binding.subIndexArgB.isNotEmpty() ? static_cast<int> (argsObj->getProperty (binding.subIndexArgB)) : -1;

    juce::ValueTree found;
    juce::Identifier property;      // set whether the node is found or not
    const auto resolved = resolveSubTreeNode (state, binding, channelIndex, subA, subB, found, property);
    if (! node.isValid())
        node = found;
    if (! node.isValid())
    {
        error = resolved.success ? juce::String ("the node this change wrote no longer exists")
                                 : resolved.errorMessage;
        return true;
    }

    // The record keys the value by the tool's variable; an alias writes a
    // different property on the node.
    const auto& props = payloadObj->getProperties();
    for (int i = 0; i < props.size(); ++i)
    {
        const auto key = props.getName (i);
        const auto& target = key.toString() == binding.internalVariable ? property : key;
        if (binding.channelArgName == "effect_id")
            MCPEffect::writeSectionValue (state, node, target, props.getValueAt (i));
        else if (props.getValueAt (i).isVoid())
            node.removeProperty (target, state.getActiveUndoManager());     // it was not there
        else
            state.writeSubTreeProperty (node, target, props.getValueAt (i), state.getActiveUndoManager());
    }

    // The same hooks the write ran: SamplerManager and the gradient raster
    // keep their own copies of what changed.
    const bool isSampler = binding.subTree == ToolBinding::SubTree::SamplerCell
                        || binding.subTree == ToolBinding::SubTree::SamplerSet;
    const bool isGradient = binding.subTree == ToolBinding::SubTree::GradientLayer
                         || binding.subTree == ToolBinding::SubTree::GradientShape
                         || binding.subTree == ToolBinding::SubTree::GradientAlias;
    if (isSampler)
        notifySamplerChange (state, binding, arguments, tool.onSamplerChanged);
    else if (isGradient && channelIndex >= 0 && tool.onGradientMapChanged != nullptr && *tool.onGradientMapChanged)
        (*tool.onGradientMapChanged) (channelIndex);

    return true;
}

bool findSubTreeWrite (WFSValueTreeState& state, const juce::String& toolName, const juce::var& arguments,
                       juce::ValueTree& node, juce::Identifier& property)
{
    const auto it = subTreeTools().find (toolName);
    if (it == subTreeTools().end() || it->second.binding.channelArgName == "effect_id")
        return false;

    const auto& binding = it->second.binding;
    int channelIndex = -1;
    if (binding.channelArgName.isNotEmpty())
    {
        channelIndex = resolveChannelSlot (state, binding.channelArgName, static_cast<int> (arguments[juce::Identifier (binding.channelArgName)]));
        if (channelIndex < 0)
            return true;    // node stays invalid: gone
    }
    const int subA = binding.subIndexArgA.isNotEmpty() ? static_cast<int> (arguments[juce::Identifier (binding.subIndexArgA)]) : -1;
    const int subB = binding.subIndexArgB.isNotEmpty() ? static_cast<int> (arguments[juce::Identifier (binding.subIndexArgB)]) : -1;
    if (! resolveSubTreeNode (state, binding, channelIndex, subA, subB, node, property).success)
        node = {};
    return true;
}

} // namespace WFSNetwork::Tools::Generated
