#pragma once

#include <JuceHeader.h>
#include "../MCPChannelIds.h"
#include "../MCPCompat.h"
#include "../MCPEffectWrites.h"
#include "../../../Parameters/WFSValueTreeState.h"
#include "../../../Parameters/WFSParameterIDs.h"
#include "../../../Parameters/VarCoercion.h"
#include "InputTools.h"
#include "ToolArgs.h"

/*
    Per-output mutes over MCP, for the three families that have them.

    Each channel stores its mutes as one packed row, one "0"/"1" per output.
    The generated tools could not edit one: reverb_set_mutes took a bare
    "MUTE"/"unmute" with no output index, which the row guard refuses (and
    should), and the three *_mute_macro tools wrote a number that nothing reads -
    the macros are applied by the tabs' panels, to their buttons. These tools do
    the two things the panels do: switch one output, and apply a macro to the
    whole row (mute all, unmute all, invert, mute odd / even, mute / unmute one
    output array). input_set_output_mute already covers one input output.

    A write is read-modify-write of the WHOLE row through the family's setter,
    and the record carries the whole row before and after, so undo puts it back
    exactly. The row is never cut back to the live outputs
    (WFSValueTreeState::perOutputRowWidth).
*/
namespace WFSNetwork::Tools::Mutes
{

namespace detail
{
    struct Family
    {
        juce::String kind;           // "input" / "reverb" / "effect"
        juce::String idArg;          // input_id / reverb_id / effect_id
        juce::Identifier rowId;
    };

    inline const Family& family (const juce::String& kind)
    {
        static const Family input  { "input",  "input_id",  WFSParameterIDs::inputMutes };
        static const Family reverb { "reverb", "reverb_id", WFSParameterIDs::reverbMutes };
        static const Family effect { "effect", "effect_id", WFSParameterIDs::effectMutes };
        if (kind == "input")  return input;
        if (kind == "effect") return effect;
        return reverb;
    }

    /** The channel's slot, or -1 with an explanation. */
    inline int resolve (WFSValueTreeState& state, const Family& f, int id, juce::String& message)
    {
        const int live = f.kind == "reverb" ? state.getNumReverbChannels() : 0;
        int slot = MCPChannel::slotOf (state, f.kind, id);
        if (f.kind == "reverb" && slot >= live)
            slot = -1;
        if (slot < 0)
            message = f.idArg + " " + juce::String (id) + " is not a live " + f.kind + " channel"
                    + (f.kind == "reverb" ? " (they are 1-" + juce::String (live) + ")" : juce::String());
        return slot;
    }

    inline juce::String readRow (WFSValueTreeState& state, const Family& f, int slot)
    {
        juce::var raw;
        if (f.kind == "input")       raw = state.getInputParameter  (slot, f.rowId);
        else if (f.kind == "reverb") raw = state.getReverbParameter (slot, f.rowId);
        else                         raw = state.getEffectParameter (slot, f.rowId);
        const int width = WFSValueTreeState::perOutputRowWidth (raw, state.getHighestOutputNumber());
        return WFSValueTreeState::normaliseMuteList (raw, width);
    }

    inline void writeRow (WFSValueTreeState& state, const Family& f, int slot, const juce::String& row)
    {
        if (f.kind == "input")
            state.setInputParameter (slot, f.rowId, row);
        else if (f.kind == "reverb")
            state.setReverbParameter (slot, f.rowId, row);
        else
            MCPEffect::writeChannelValue (state, slot, f.rowId, row);   // Effects undo domain
    }

    inline void fillRecord (ChangeRecord* record, const Family& f, int id, const juce::String& description,
                            const juce::String& before, const juce::String& after)
    {
        if (record == nullptr)
            return;
        record->operatorDescription = description;
        record->affectedParameters.add (f.rowId.toString());
        record->affectedGroups.push_back ({ id, "Mutes" });
        auto b = std::make_unique<juce::DynamicObject>();
        b->setProperty (f.rowId, before);
        record->beforeState = juce::var (b.release());
        auto a = std::make_unique<juce::DynamicObject>();
        a->setProperty (f.rowId, after);
        record->afterState = juce::var (a.release());
    }

    /** The numbers of the live outputs it is muted on, in display order. */
    inline juce::var mutedOutputs (WFSValueTreeState& state, const juce::String& row)
    {
        juce::Array<juce::var> muted;
        const auto bySlot = state.perOutputRowBySlot (row);
        for (size_t slot = 0; slot < bySlot.size(); ++slot)
            if (bySlot[slot] != 0)
                muted.add (state.getOutputChannelNumber (static_cast<int> (slot)));
        return juce::var (muted);
    }
}

inline int tierByState (std::function<bool()> asksFirst);
inline bool outputMuteSilencesTheChannel (WFSValueTreeState& state, const detail::Family& f, const juce::var& args);

/** A <family>_set_output_mute, asking first when it is the last output the
    channel is heard on, as a mute of all of them does. */
inline ToolDescriptor askingForTheLastOutput (WFSValueTreeState& state, const juce::String& kind, ToolDescriptor d)
{
    d.description += " Muting the last output the channel is heard on asks for confirmation: re-call with the token it returns.";
    if (auto* props = d.inputSchema.getProperty ("properties", {}).getDynamicObject())
        props->setProperty ("confirm", Args::confirmArg());
    d.tierForArgs = [&state, kind] (const juce::var& args)
    {
        return tierByState ([&state, kind, args] { return outputMuteSilencesTheChannel (state, detail::family (kind), args); });
    };
    return d;
}

//==============================================================================
// <family>_set_output_mute
//==============================================================================

inline ToolDescriptor describeSetOutputMute (WFSValueTreeState& state, const juce::String& kind)
{
    const auto& f = detail::family (kind);
    ToolDescriptor d;
    d.name        = kind + "_set_output_mute";
    d.description = "Mute or unmute one " + kind + (kind == "input" ? juce::String() : " return")
                  + " on one output (speaker), leaving its other outputs as they are. For example 'mute "
                  + kind + " 2 on output 12'. Undoable.";
    auto props = std::make_unique<juce::DynamicObject>();
    props->setProperty (f.idArg, Args::integerArg ("The " + kind + " channel number (1-based).", 1));
    props->setProperty ("output_id", Args::integerArg ("Output channel number (1-based, permanent).", 1));
    props->setProperty ("muted", Args::booleanArg ("true mutes the output for this channel, false unmutes it."));
    d.inputSchema   = Args::schemaOf (std::move (props), { f.idArg.toRawUTF8(), "output_id", "muted" });
    d.modifiesState = true;
    d.tier          = 1;
    d.handler = [&state, f] (const juce::var& args, ChangeRecord* record) -> ToolResult
    {
        auto* obj = args.getDynamicObject();
        if (obj == nullptr)
            return ToolResult::error ("invalid_args", "Arguments must be a JSON object");
        for (const auto& arg : { f.idArg, juce::String ("output_id"), juce::String ("muted") })
            if (Args::missing (*obj, arg.toRawUTF8()))
                return ToolResult::error ("invalid_args", "Missing required arg: " + arg);

        juce::String code, message;
        const auto id = Args::wholeNumber (obj->getProperty (f.idArg), f.idArg.toRawUTF8(), 1, 128, code, message);
        if (! id.has_value()) return ToolResult::error (code, message);
        const auto out = Args::wholeNumber (obj->getProperty ("output_id"), "output_id", 1, WFSParameterDefaults::maxOutputChannels, code, message);
        if (! out.has_value()) return ToolResult::error (code, message);
        const auto muted = Args::boolean (obj->getProperty ("muted"), "muted", code, message);
        if (! muted.has_value()) return ToolResult::error (code, message);

        const int slot = detail::resolve (state, f, *id, message);
        if (slot < 0) return ToolResult::error ("invalid_args", message);

        const int outputSlot = MCPChannel::slotOf (state, "output", *out);
        if (outputSlot < 0)
            return ToolResult::error ("invalid_args", "output_id is not a live output channel: " + juce::String (*out));

        const auto before = detail::readRow (state, f, slot);
        auto bySlot = state.perOutputRowBySlot (before);
        bySlot[static_cast<size_t> (outputSlot)] = *muted ? 1 : 0;
        detail::writeRow (state, f, slot, state.perOutputRowWithSlots (before, bySlot));
        const auto after = detail::readRow (state, f, slot);

        detail::fillRecord (record, f, *id, juce::String (*muted ? "Muted " : "Unmuted ") + f.kind + " "
                                              + juce::String (*id) + " on output " + juce::String (*out),
                            before, after);

        auto result = std::make_unique<juce::DynamicObject>();
        result->setProperty (f.idArg, *id);
        result->setProperty ("output_id", *out);
        result->setProperty ("muted", *muted);
        result->setProperty ("muted_outputs", detail::mutedOutputs (state, after));
        return ToolResult::ok (juce::var (result.release()));
    };
    return askingForTheLastOutput (state, kind, std::move (d));
}

//==============================================================================
// <family>_apply_mute_macro
//==============================================================================


/** The mutes of the live outputs, by slot, as `macro` leaves them. `inArray`
    counts the outputs a *_array macro found. */
inline std::vector<uint8_t> mutesAfterMacro (WFSValueTreeState& state, const juce::String& row,
                                             const juce::String& macro, int array, int& inArray)
{
    auto bySlot = state.perOutputRowBySlot (row);
    inArray = 0;
    for (size_t slot = 0; slot < bySlot.size(); ++slot)
    {
        auto& muted = bySlot[slot];
        const bool odd = state.getOutputChannelNumber (static_cast<int> (slot)) % 2 == 1;
        if      (macro == "mute_all")   muted = 1;
        else if (macro == "unmute_all") muted = 0;
        else if (macro == "invert")     muted = muted != 0 ? 0 : 1;
        else if (macro == "mute_odd")   muted = odd ? 1 : 0;
        else if (macro == "mute_even")  muted = odd ? 0 : 1;
        else if (WFSVar::toInt (state.getOutputParameter (static_cast<int> (slot), WFSParameterIDs::outputArray)) == array)
        {
            muted = macro == "mute_array" ? 1 : 0;
            ++inArray;
        }
    }
    return bySlot;
}

/** Whether these mutes leave the channel on no output that plays: every live
    output is muted, or switched off for the show. */
inline bool isSilent (WFSValueTreeState& state, const std::vector<uint8_t>& bySlot)
{
    for (size_t slot = 0; slot < bySlot.size(); ++slot)
        if (bySlot[slot] == 0 && state.isOutputEnabled (static_cast<int> (slot)))
            return false;
    return ! bySlot.empty();
}

/** A tool that writes a whole row: judged as it will be stored, over the row that
    is there (entries of outputs that went are not heard, and a short row leaves
    the rest as they are). Message thread. */
inline bool rowSilencesTheChannel (WFSValueTreeState& state, const detail::Family& f, const juce::var& args, const juce::String& rowArg)
{
    juce::String ignored;
    const int slot = detail::resolve (state, f, static_cast<int> (args.getProperty (juce::Identifier (f.idArg), 0)), ignored);
    if (slot < 0)
        return false;
    const auto before = detail::readRow (state, f, slot);
    const auto after = WFSValueTreeState::mergePackedRow (before, args.getProperty (juce::Identifier (rowArg), {}));
    return isSilent (state, state.perOutputRowBySlot (after)) && ! isSilent (state, state.perOutputRowBySlot (before));
}

/** One output: muting the last one a channel is heard on. Message thread. */
inline bool outputMuteSilencesTheChannel (WFSValueTreeState& state, const detail::Family& f, const juce::var& args)
{
    juce::String ignored;
    const int slot = detail::resolve (state, f, static_cast<int> (args.getProperty (juce::Identifier (f.idArg), 0)), ignored);
    const int output = MCPChannel::slotOf (state, "output", static_cast<int> (args.getProperty ("output_id", 0)));
    if (slot < 0 || output < 0 || ! static_cast<bool> (args.getProperty ("muted", false)))
        return false;
    const auto before = state.perOutputRowBySlot (detail::readRow (state, f, slot));
    auto after = before;
    after[static_cast<size_t> (output)] = 1;
    return isSilent (state, after) && ! isSilent (state, before);
}

/** Whether the macro would silence a channel that is still heard somewhere. Any
    of them can: "invert" on one that is muted nowhere,
    "mute_array" when all the speakers are in that array. Not for arguments the
    handler refuses anyway. Message thread. */
inline bool macroSilencesTheChannel (WFSValueTreeState& state, const detail::Family& f, const juce::var& args)
{
    const auto macro = args.getProperty ("macro", {}).toString().trim().toLowerCase();
    if (macro == "mute_all")
        return true;

    juce::String ignored;
    const int slot = detail::resolve (state, f, static_cast<int> (args.getProperty (juce::Identifier (f.idArg), 0)), ignored);
    if (slot < 0)
        return false;

    int inArray = 0;
    const auto before = detail::readRow (state, f, slot);
    const auto after = mutesAfterMacro (state, before, macro, static_cast<int> (args.getProperty ("array", 0)), inArray);
    return isSilent (state, after) && ! isSilent (state, state.perOutputRowBySlot (before));
}

/** A tier is asked for on the server's thread, before the tool runs, and the
    show may only be read on the message thread. No answer in time is a 2: a
    question too many. */
inline int tierByState (std::function<bool()> asksFirst)
{
    if (juce::MessageManager::getInstance()->isThisTheMessageThread())
        return asksFirst() ? 2 : 1;

    struct Answer { std::atomic<int> tier { 2 }; juce::WaitableEvent ready; };
    const auto answer = std::make_shared<Answer>();
    juce::MessageManager::callAsync ([answer, asksFirst = std::move (asksFirst)]
    {
        answer->tier = asksFirst() ? 2 : 1;
        answer->ready.signal();
    });
    answer->ready.wait (2000);
    return answer->tier;
}

inline ToolDescriptor describeApplyMuteMacro (WFSValueTreeState& state, const juce::String& kind)
{
    const auto& f = detail::family (kind);
    static const juce::StringArray macros { "mute_all", "unmute_all", "invert", "mute_odd", "mute_even",
                                            "mute_array", "unmute_array" };
    ToolDescriptor d;
    d.name        = kind + "_apply_mute_macro";
    d.description = "Apply a mute macro to one " + kind + "'s per-output mutes, as the Mute Macro "
                    "selector of its tab does: mute_all, unmute_all, invert, mute_odd (outputs 1, 3, 5...), "
                    "mute_even (2, 4, 6...), or mute_array / unmute_array for the outputs of one output "
                    "array (give array 1-10). Returns the muted outputs. Undoable. mute_all, and any macro that "
                    "would leave the channel muted on every output, asks for confirmation: re-call with the token it returns.";
    auto props = std::make_unique<juce::DynamicObject>();
    props->setProperty (f.idArg, Args::integerArg ("The " + kind + " channel number (1-based).", 1));
    props->setProperty ("macro", Args::enumArg ("The macro to apply.", macros));
    props->setProperty ("array", Args::integerArg ("Output array number (1-10), for mute_array / unmute_array.", 1, 10));
    props->setProperty ("confirm", Args::confirmArg());
    d.inputSchema   = Args::schemaOf (std::move (props), { f.idArg.toRawUTF8(), "macro" });
    d.modifiesState = true;
    d.tier          = 1;
    d.tierForArgs   = [&state, f] (const juce::var& args)
    {
        return tierByState ([&state, f, args] { return macroSilencesTheChannel (state, f, args); });
    };
    d.handler = [&state, f] (const juce::var& args, ChangeRecord* record) -> ToolResult
    {
        auto* obj = args.getDynamicObject();
        if (obj == nullptr)
            return ToolResult::error ("invalid_args", "Arguments must be a JSON object");
        for (const auto& arg : { f.idArg, juce::String ("macro") })
            if (Args::missing (*obj, arg.toRawUTF8()))
                return ToolResult::error ("invalid_args", "Missing required arg: " + arg);

        juce::String code, message;
        const auto id = Args::wholeNumber (obj->getProperty (f.idArg), f.idArg.toRawUTF8(), 1, 128, code, message);
        if (! id.has_value()) return ToolResult::error (code, message);
        const auto macro = obj->getProperty ("macro").toString().trim().toLowerCase();
        if (! macros.contains (macro))
            return ToolResult::error ("invalid_args", "macro must be one of " + macros.joinIntoString (", "));

        int array = 0;
        if (macro.endsWith ("_array"))
        {
            if (Args::missing (*obj, "array"))
                return ToolResult::error ("invalid_args", "Missing required arg for " + macro + ": array");
            const auto a = Args::wholeNumber (obj->getProperty ("array"), "array", 1, 10, code, message);
            if (! a.has_value()) return ToolResult::error (code, message);
            array = *a;
        }

        const int slot = detail::resolve (state, f, *id, message);
        if (slot < 0) return ToolResult::error ("invalid_args", message);

        const auto before = detail::readRow (state, f, slot);
        int inArray = 0;
        const auto mutes = mutesAfterMacro (state, before, macro, array, inArray);
        if (array > 0 && inArray == 0)
            return ToolResult::error ("invalid_args", "No output belongs to array " + juce::String (array));

        detail::writeRow (state, f, slot, state.perOutputRowWithSlots (before, mutes));
        const auto after = detail::readRow (state, f, slot);

        detail::fillRecord (record, f, *id, "Applied " + macro + (array > 0 ? " " + juce::String (array) : juce::String())
                                              + " to the mutes of " + f.kind + " " + juce::String (*id),
                            before, after);

        auto result = std::make_unique<juce::DynamicObject>();
        result->setProperty (f.idArg, *id);
        result->setProperty ("macro", macro);
        result->setProperty ("muted_outputs", detail::mutedOutputs (state, after));
        return ToolResult::ok (juce::var (result.release()));
    };
    return d;
}

} // namespace WFSNetwork::Tools::Mutes
