"""What an assistant's undo puts back (audit 2026-12-25, mcp-N1 to N11).

  EQ on an array   the trims of the other speakers come back, not the first
                   one's old value; a band that does not exist is refused, and
                   so is an EQ value without a band and a band without one
  reverb EQ        a band of the post-EQ is undone on that band
  effect preset    a hand-tuned Custom reverb comes back whole after a preset
  one effect row   undoing the older of two inputs' sends takes the newer with
                   it, and says so, instead of quietly erasing it
  empty records    making a sampler set, or setting the count there already is,
                   leaves undo working on what came before
  one channel      an operator's change on another output does not block it
  numbers          sampler sets from 1, cluster order in channel numbers
  shift            an unknown kind moves nothing, nor does 200 m
  the operator     (audit 2026-12-27) neither a second undo nor a redo goes over
                   a value set in between
  Shared Position  undoing it, or an assignment to it, brings the inputs back
  what is gone     a shape a recall replaced is undone where it is now; one that
                   was deleted is refused once, and does not block undo or redo
  shifted          a shape is undone as itself after an earlier one was deleted
  overrides        what the assistant is told an operator changed of its own
  arguments        (audit 2026-12-31) an index or a channel that is no number is
                   refused, what an undo steps over is named, and a mute row
                   that has grown by an output is still the same one
  silence          a mute that leaves a channel on no output asks first, by
                   whatever name
  tracking IDs     those above 32 survive a recall

Usage:
  python mcp_undo_check.py [--exe path] [--keep-temp]

Exit codes: 0 pass, 1 fail, 2 usage, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import re
import shutil
import sys
import tempfile
import time
from pathlib import Path

import common
from mcp_coverage_check import Checker


def band(c: Checker, variable: str, number: int, channel: int | None = None):
    args = {"variable": variable, "band": number}
    if channel:
        args["channel_id"] = channel
    return c.ok("wfs_get_parameter", args)["value"]


def write(c: Checker, **args):
    return c.ok("wfs_set_parameter", args, confirm=True)


def check_eq(c: Checker) -> None:
    for o in (1, 2, 3):
        write(c, variable="eqGain", channel_id=o, band=3, value=-float(o))
        write(c, variable="outputArray", channel_id=o, value=1)
        write(c, variable="outputApplyToArray", channel_id=o, value=1)
    c.ok("output_eq_set_gain", {"output_id": 1, "band": 3, "value": -9.0})
    c.expect("Apply to Array carries the band", [band(c, "eqGain", 3, o) for o in (1, 2, 3)] == [-9.0] * 3)
    c.undo()
    c.expect("undo gives each speaker its own trim back", [band(c, "eqGain", 3, o) for o in (1, 2, 3)] == [-1.0, -2.0, -3.0],
             [band(c, "eqGain", 3, o) for o in (1, 2, 3)])
    write(c, variable="eqGain", channel_id=1, band=3, value=-9.0, this_output_only=True)
    c.expect("this output only", [band(c, "eqGain", 3, o) for o in (1, 2, 3)] == [-9.0, -2.0, -3.0])
    c.undo()

    for label, args in {"band 9": dict(variable="eqGain", channel_id=1, band=9, value=0.0),
                        "no band": dict(variable="eqGain", channel_id=1, value=0.0),
                        "a band on another value": dict(variable="outputAttenuation", channel_id=3, band=1, value=-10.0),
                        "a dead output": dict(variable="eqGain", channel_id=120, band=1, value=0.0)}.items():
        c.refused(label, "wfs_set_parameter", args, confirm=True)

    before = band(c, "reverbPostEQgain", 2)
    others = [band(c, "reverbPostEQgain", b) for b in (1, 3, 4)]
    write(c, variable="reverbPostEQgain", band=2, value=-6.0)
    c.expect("post-EQ band written", band(c, "reverbPostEQgain", 2) == -6.0)
    c.undo()
    c.expect("post-EQ band undone", band(c, "reverbPostEQgain", 2) == before)
    c.expect("the other post-EQ bands never moved", [band(c, "reverbPostEQgain", b) for b in (1, 3, 4)] == others)


def check_effects(c: Checker) -> None:
    def reverb() -> dict:
        chain = c.ok("effect_get", {"effect_id": 1})["chain"]
        return next(m for m in chain if any("ReverbRT60" in k for k in str(m.keys()) + str(m)) or "reverb" in str(m.get("module")).lower())

    write(c, variable="effectReverbRT60", channel_id=1, value=3.21)      # hand-tuned: the type is Custom now
    tuned = str(reverb())
    kind = c.ok("mcp_describe_parameters", {"query": "effectReverbType"})
    label = re.search(r"Plate\w*", str(kind))
    write(c, variable="effectReverbType", channel_id=1, value=label.group(0) if label else 2)
    c.expect("the preset changes the reverb", str(reverb()) != tuned)
    c.undo()
    c.expect("undo brings the hand-tuned reverb back whole", str(reverb()) == tuned, f"\n    {tuned}\n    {reverb()}")

    c.ok("input_set_effect_send_on", {"input_id": 1, "effect_id": 2, "on": True}, confirm=True)
    c.ok("input_set_effect_send_on", {"input_id": 3, "effect_id": 2, "on": True}, confirm=True)
    history = c.ok("mcp_get_ai_change_history", {"limit": 2})
    records = history.get("records") or history.get("changes") or history.get("history")
    result = c.ok("mcp_undo_last_ai_change", {"record_index": records[0].get("record_index", records[0].get("index"))})
    c.expect("undoing the older send takes the newer one along", "2" in str(result.get("records_affected", result)), result)


def check_records(c: Checker) -> None:
    write(c, variable="inputAttenuation", channel_id=2, value=-12.0)
    c.ok("input_sampler_create_set", {"input_id": 2}, confirm=True)
    counts = c.ok("session_get_state")["channel_counts"]
    c.undo()
    c.expect("undo reaches past a sampler set made since", c.get("inputAttenuation", 2) != -12.0)

    c.expect("sampler sets count from 1", c.get("inputSamplerActiveSet", 2) == 1, c.get("inputSamplerActiveSet", 2))
    c.ok("input_sampler_create_set", {"input_id": 2}, confirm=True)
    write(c, variable="inputSamplerActiveSet", channel_id=2, value=2)
    c.expect("set 2 is set 2", c.get("inputSamplerActiveSet", 2) == 2)
    c.refused("a set that is not there", "wfs_set_parameter",
              {"variable": "inputSamplerActiveSet", "channel_id": 2, "value": 7}, confirm=True)

    for i in (1, 2, 3):
        write(c, variable="inputCluster", channel_id=i, value=4)
    write(c, variable="clusterInputOrder", channel_id=4, value="3,1,2")
    c.expect("cluster order in channel numbers", c.get("clusterInputOrder", 4) == "3,1,2", c.get("clusterInputOrder", 4))
    batch = c.ok("wfs_set_parameter_batch", {"writes": [{"variable": "clusterInputOrder", "channel_id": 4, "value": "2,3,1"}]}, confirm=True)
    entry = batch["applied"][0] if isinstance(batch, dict) else {}
    c.expect("in the reply of a batch too", (entry.get("before"), entry.get("after")) == ("3,1,2", "2,3,1"), batch)
    c.expect("and in the state dump", "'2,3,1'" in str(c.ok("session_get_global_state", {"sections": ["clusters"]})),
             str(c.ok("session_get_global_state", {"sections": ["clusters"]}))[:300])
    c.refused("an input of another cluster", "wfs_set_parameter",
              {"variable": "clusterInputOrder", "channel_id": 4, "value": "3,5"}, confirm=True)

    write(c, variable="outputDelayLatency", channel_id=5, value=4.0)
    osc = common.OSCSender()
    osc.send("/wfs/output/delayLatency", [("i", 6), ("f", 9.0)])        # an operator, on another output
    time.sleep(0.5)
    osc.close()
    c.undo()
    c.expect("another output's change does not block undo", c.get("outputDelayLatency", 5) != 4.0)

    x = float(c.get("inputPositionX", 1))
    c.refused("an unknown kind", "channels_shift", {"kinds": ["inputs", "speakers"], "dx": 2.0}, confirm=True)
    c.refused("200 m", "channels_shift", {"kinds": ["inputs"], "dx": 200.0}, confirm=True)
    c.expect("neither moved anything", float(c.get("inputPositionX", 1)) == x)
    c.ok("channels_shift", {"kinds": ["inputs", "inputs"], "dx": 1.0}, confirm=True)
    c.expect("a kind named twice moves once", abs(float(c.get("inputPositionX", 1)) - x - 1.0) < 1e-3)


def operator(*messages, wait: float = 0.5) -> None:
    osc = common.OSCSender()
    for address, args in messages:
        osc.send(address, args)
    time.sleep(wait)
    osc.close()


def check_operator(c: Checker) -> None:
    def level() -> float:
        return round(float(c.get("inputAttenuation", 5)), 3)

    def stale(tool: str) -> bool:
        return bool(c.ok(tool).get("is_stale"))

    write(c, variable="inputAttenuation", channel_id=5, value=-10.0)
    operator(("/wfs/input/attenuation", [("i", 5), ("f", -20.0)]))
    write(c, variable="inputAttenuation", channel_id=5, value=-30.0)
    c.undo()
    c.expect("the first undo gives the operator's value back", level() == -20.0, level())
    c.expect("the second one is refused", stale("mcp_undo_last_ai_change"))
    c.expect("and leaves it", level() == -20.0, level())

    write(c, variable="inputAttenuation", channel_id=5, value=-11.0)
    c.undo()
    operator(("/wfs/input/attenuation", [("i", 5), ("f", -21.0)]))
    c.expect("so is a redo over the operator's value", stale("mcp_redo_last_undone_ai_change"))
    c.expect("which stays", level() == -21.0, level())

    for value in (-1.0, -2.0, -3.0):
        write(c, variable="inputAttenuation", channel_id=5, value=value)
    seen = []
    for tool in ["mcp_undo_last_ai_change"] * 3 + ["mcp_redo_last_undone_ai_change"] * 3:
        c.ok(tool)
        seen.append(level())
    c.expect("three in a row undo and redo one by one", seen == [-2.0, -1.0, -21.0, -1.0, -2.0, -3.0], seen)


def check_shared(c: Checker) -> None:
    def xs() -> list[float]:
        return [round(float(c.get("inputPositionX", i)), 3) for i in (6, 7)]

    for i in (6, 7):
        write(c, variable="inputCluster", channel_id=i, value=5)
    write(c, variable="inputPositionX", channel_id=6, value=-4.0)
    write(c, variable="inputPositionX", channel_id=7, value=5.0)
    apart = xs()
    labels = str(c.ok("mcp_describe_parameters", {"query": "clusterReferenceMode"}))
    shared = re.search(r"Shared\w*(?: Position)?", labels)
    write(c, variable="clusterReferenceMode", channel_id=5, value=shared.group(0) if shared else 2)
    c.expect("(set-up) Shared Position puts them on one point", xs()[0] == xs()[1], xs())
    c.undo()
    c.expect("undoing Shared Position takes them apart again", xs() == apart, xs())
    c.ok("mcp_redo_last_undone_ai_change")
    c.expect("and a redo puts them together", xs()[0] == xs()[1], xs())

    write(c, variable="inputPositionX", channel_id=8, value=9.0)
    write(c, variable="inputCluster", channel_id=8, value=5)
    c.expect("(set-up) an input assigned to it goes there", float(c.get("inputPositionX", 8)) != 9.0)
    c.undo()
    c.expect("undoing the assignment brings it back", float(c.get("inputPositionX", 8)) == 9.0, c.get("inputPositionX", 8))


def check_what_is_gone(c: Checker) -> None:
    def fill() -> float:
        shapes = str(c.ok("input_gradient_shapes_list", {"input_id": 4, "layer": 0}))
        return round(float(re.search(r"fill_?value'?\"?: ?([-\d.]+)", shapes, re.IGNORECASE).group(1)), 3)

    c.ok("input_gradient_shape_add", {"input_id": 4, "layer": 0, "type": "ellipse", "x": 0, "y": 0, "width": 2, "height": 2})
    before = fill()
    c.ok("input_gradient_map_set_gm_shape_fill_value", {"input_id": 4, "layer": 0, "shape": 0, "value": 0.2}, confirm=True)
    c.expect("(set-up) the fill", fill() == 0.2, fill())
    # A recall puts other shapes in the place of these
    operator(("/wfs/input/snapshot/store", [("s", "gone")]), wait=1.0)
    operator(("/wfs/input/snapshot/load", [("s", "gone")]), wait=1.0)
    c.undo()
    c.expect("a shape that was replaced is undone where it is now", fill() == before, fill())

    write(c, variable="inputAttenuation", channel_id=4, value=-7.0)
    target = c.ok("network_target_create", {}, confirm=True)["target_id"]
    c.ok("network_set_t_sname", {"target_id": target, "value": "Lost"}, confirm=True)
    c.ok("network_target_delete", {"target_id": target}, confirm=True)
    said = ""
    for _ in range(4):      # what the delete itself left in the history is refused or stepped over
        payload, refused = c.call("mcp_undo_last_ai_change")
        said += str(payload) if refused else ""
        if float(c.get("inputAttenuation", 4)) != -7.0:
            break
    c.expect("undo gets past a target that is gone", float(c.get("inputAttenuation", 4)) != -7.0, said)


def check_shifted(c: Checker) -> None:
    """A record of a sampler set or a shape is of that one, wherever it is in
    its list by now: going by its number, the undo changed the next one."""
    def shapes() -> dict[float, float]:
        found = c.ok("input_gradient_shapes_list", {"input_id": 6, "layer": 0})["shapes"]
        return {s["x"]: round(float(s["fill_value"]), 3) for s in found}

    def fill(shape: int, value: float) -> None:
        c.ok("input_gradient_map_set_gm_shape_fill_value", {"input_id": 6, "layer": 0, "shape": shape, "value": value}, confirm=True)

    def undo_all(times: int) -> str:
        said = ""
        for _ in range(times):
            payload, refused = c.call("mcp_undo_last_ai_change")
            said += f" | {payload}" if refused or "is_stale" in str(payload) else ""
        return said

    for x, value in ((0, 0.9), (1, 0.8), (2, 0.7), (3, 0.6)):
        c.ok("input_gradient_shape_add", {"input_id": 6, "layer": 0, "type": "ellipse", "x": x, "y": 0,
                                          "width": 1, "height": 1, "fill_value": value})
    write(c, variable="inputAttenuation", channel_id=6, value=-3.0)
    write(c, variable="inputAttenuation", channel_id=6, value=-9.0)
    for shape in range(4):      # the same value for all, so that a neighbour looks right
        fill(shape, 0.5)
    c.expect("(set-up) four shapes, one value", shapes() == {0: 0.5, 1: 0.5, 2: 0.5, 3: 0.5}, shapes())
    c.ok("input_gradient_shape_arrange", {"input_id": 6, "layer": 0, "shape": 0, "action": "delete"}, confirm=True)
    said = undo_all(3)
    c.expect("after a shape was deleted, the others get their own values back", shapes() == {1: 0.8, 2: 0.7, 3: 0.6}, f"{shapes()}{said}")
    said = undo_all(2)          # the deleted shape's, which is refused once, and what came before it
    c.expect("...and what came before is undone too", float(c.get("inputAttenuation", 6)) == -3.0, f"{c.get('inputAttenuation', 6)}{said}")
    c.expect("...the neighbour left alone", shapes() == {1: 0.8, 2: 0.7, 3: 0.6}, shapes())

    # A recall replaces the whole list, as the shape editor does at every edit
    def recall(name: str) -> None:
        operator(("/wfs/input/snapshot/load", [("s", name)]), wait=1.0)

    def store(name: str) -> None:
        operator(("/wfs/input/snapshot/store", [("s", name)]), wait=1.0)

    fill(0, 0.55)
    c.ok("input_gradient_shape_add", {"input_id": 6, "layer": 0, "type": "ellipse", "x": 4, "y": 0, "width": 1, "height": 1, "fill_value": 0.3})
    fill(3, 0.35)
    store("four")
    recall("four")
    said = undo_all(2)
    c.expect("replaced since, each is undone in its place, with one more in the list than when it was written",
             shapes() == {1: 0.8, 2: 0.7, 3: 0.6, 4: 0.3}, f"{shapes()}{said}")

    fill(1, 0.45)
    store("four")
    c.ok("input_gradient_shape_arrange", {"input_id": 6, "layer": 0, "shape": 0, "action": "delete"}, confirm=True)
    store("three")
    recall("three")
    said = undo_all(1)
    c.expect("replaced by a shorter list, it is found by what it is", shapes() == {2: 0.7, 3: 0.6, 4: 0.3}, f"{shapes()}{said}")

    fill(0, 0.25)
    recall("three")     # another value there: not the assistant's doing
    said = undo_all(1)
    c.expect("a value a recall brought is not blamed on the AI", "non-MCP" in said and shapes()[2] == 0.45, f"{shapes()}{said}")

    # A longer list comes back, and the neighbour holds the very value
    for shape in range(3):
        fill(shape, 0.5)
    store("whole")
    fill(2, 0.65)
    c.ok("input_gradient_shape_arrange", {"input_id": 6, "layer": 0, "shape": 0, "action": "delete"}, confirm=True)
    fill(1, 0.5)
    recall("whole")
    said = undo_all(1)
    c.expect("replaced by a longer list, it is not taken for the one now in its place",
             shapes() == {2: 0.5, 3: 0.5, 4: 0.65}, f"{shapes()}{said}")

    # Two recalls before anything else runs
    fill(0, 0.15)
    fill(2, 0.25)
    store("twice")
    operator(*[("/wfs/input/snapshot/load", [("s", "twice")])] * 3, wait=1.5)
    said = undo_all(2)
    c.expect("recalled several times over, each is still found", shapes() == {2: 0.5, 3: 0.5, 4: 0.65}, f"{shapes()}{said}")

    # Sampler sets move up too, and go by their numbers
    def level(set_id: int, value: float) -> float:
        reply = c.ok("input_sampler_set_set_level", {"input_id": 6, "set_id": set_id, "value": value}, confirm=True)
        return round(float(reply["before"]), 2)     # what it was

    for number in (1, 2, 3):
        c.ok("input_sampler_create_set", {"input_id": 6}, confirm=True)
    for number in (1, 2, 3):
        level(number, -float(number))
    for number in (1, 2, 3):
        level(number, -12.0)
    c.ok("input_sampler_delete_set", {"input_id": 6, "set_id": 1}, confirm=True)
    said = undo_all(2)
    was = (level(1, 0.0), level(2, 0.0))
    c.expect("sampler sets after an earlier one was deleted get their own levels back", was == (-2.0, -3.0), f"{was}{said}")

    target = c.ok("network_target_create", {}, confirm=True)["target_id"]
    c.ok("network_set_t_sname", {"target_id": target, "value": "First"}, confirm=True)
    c.ok("network_target_delete", {"target_id": target}, confirm=True)
    c.expect("(set-up) the same slot again", c.ok("network_target_create", {}, confirm=True)["target_id"] == target)
    c.ok("network_set_t_sname", {"target_id": target, "value": "First"}, confirm=True)
    undo_all(1)
    payload, refused = c.call("mcp_undo_last_ai_change")
    c.expect("a target made in the slot of one that was deleted is not that one", refused or "no longer exists" in str(payload), payload)


def check_overrides(c: Checker) -> None:
    """What the assistant is told an operator changed."""
    def notes() -> list:
        return c.app.tool("session_get_state", {}).get("result", {}).get("notifications", [])

    def told(parameter: str) -> list:
        return [n for n in notes() if n["parameter"] == parameter]

    was = float(c.get("inputAttenuation", 7))
    write(c, variable="inputAttenuation", channel_id=7, value=was)      # what it is already
    notes()
    operator(("/wfs/input/attenuation", [("i", 8), ("f", -15.0)]))
    c.expect("another channel's change is not reported", told("inputAttenuation") == [])
    operator(("/wfs/input/attenuation", [("i", 7), ("f", -16.0)]))
    heard = told("inputAttenuation")
    c.expect("a value set to what it was is followed too", [n.get("channel_id") for n in heard] == [7], heard)
    write(c, variable="inputAttenuation", channel_id=7, value=-17.0)
    c.undo()
    notes()
    operator(("/wfs/input/attenuation", [("i", 7), ("f", -18.0)]))
    heard = [float(n["ai_value"]) for n in told("inputAttenuation")]
    c.expect("once a change is undone, the one before it counts", len(heard) == 1 and abs(heard[0] - was) < 0.01, heard)

    write(c, variable="inputPositionX", channel_id=7, value=1.5)
    c.ok("channels_shift", {"kinds": ["inputs"], "dx": 1.0}, confirm=True)
    said = str(c.ok("mcp_undo_last_ai_change"))
    c.expect("a value a later call of its own moved is not blamed on the operator",
             "non-MCP" not in said and "later AI call" in said, said[:300])

    # The same parameter of two channels: both are told
    for channel, value in ((5, -4.0), (6, -5.0)):
        write(c, variable="inputAttenuation", channel_id=channel, value=value)
    notes()
    operator(("/wfs/input/attenuation", [("i", 5), ("f", -14.0)]), ("/wfs/input/attenuation", [("i", 6), ("f", -15.0)]))
    heard = told("inputAttenuation")
    c.expect("an operator's change of two channels is told as two", sorted(n.get("channel_id") for n in heard) == [5, 6], heard)


def check_arguments(c: Checker) -> None:
    """An index or a number that is not one is refused: read as 0, it was the
    oldest change of all, or the highest channel."""
    write(c, variable="inputAttenuation", channel_id=5, value=-8.0)
    c.refused("an index that is a word", "mcp_undo_last_ai_change", {"record_index": "last"})
    c.expect("...and nothing was undone", float(c.get("inputAttenuation", 5)) == -8.0)
    c.ok("mcp_undo_last_ai_change", {"record_index": None})
    c.expect("null is 'not given': the last change goes back", float(c.get("inputAttenuation", 5)) != -8.0)
    c.expect("a null limit is all of the history", c.ok("mcp_get_ai_change_history", {"limit": None})["count"] > 0)

    for kind in ("output", "effect", "input"):
        for wrong in ("Front Left", 0, 2.7):
            c.refused(f"{kind}_delete of {wrong!r}", f"{kind}_delete", {f"{kind}_id": wrong}, confirm=True)

    # What is stepped over is named
    write(c, variable="inputAttenuation", channel_id=5, value=-9.0)
    c.ok("channels_shift", {"kinds": ["outputs"], "dx": 0.5}, confirm=True)
    said = c.ok("mcp_undo_last_ai_change")
    c.expect("an undo names the newer change it could not take back", len(said.get("stepped_over", [])) == 1, said)
    c.ok("channels_shift", {"kinds": ["outputs"], "dx": -0.5}, confirm=True)

    # Also when the older change it arrives at cannot go back either
    write(c, variable="inputAttenuation", channel_id=5, value=-9.5)
    c.ok("channels_shift", {"kinds": ["outputs"], "dx": 0.5}, confirm=True)
    operator(("/wfs/input/attenuation", [("i", 5), ("f", -11.0)]))
    said = c.ok("mcp_undo_last_ai_change")
    c.expect("an undo refused for an operator's change names the newer one it went past",
             said.get("is_stale") is True and len(said.get("stepped_over", [])) == 1, said)
    c.ok("channels_shift", {"kinds": ["outputs"], "dx": -0.5}, confirm=True)

    # A row that has grown by an output since is the same row
    c.ok("input_set_output_mute", {"input_id": 6, "output_id": 2, "muted": True})
    c.ok("output_create", {}, confirm=True)
    said = str(c.ok("mcp_undo_last_ai_change"))
    muted = str(c.get("inputMutes", 6)).split(",")
    c.expect("a mute is undone after an output was added", "is_stale" not in said and muted[1] == "0", (said[:200], muted))
    c.ok("output_delete", {}, confirm=True)


def check_silence(c: Checker) -> None:
    def asks(tool: str, args: dict) -> bool:
        return "confirmation_token" in str(c.app.tool(tool, args))

    macro = "input_apply_mute_macro"
    c.ok(macro, {"input_id": 3, "macro": "unmute_all"})
    c.expect("invert on a channel that is on everywhere asks", asks(macro, {"input_id": 3, "macro": "invert"}))
    c.expect("mute_all asks", asks(macro, {"input_id": 3, "macro": "mute_all"}))
    c.expect("mute_odd does not", not asks(macro, {"input_id": 3, "macro": "mute_odd"}))
    c.expect("nor does invert then", not asks(macro, {"input_id": 3, "macro": "invert"}))
    outputs = c.ok("session_get_state")["channel_counts"]["outputs"]
    for o in range(1, outputs + 1):
        write(c, variable="outputArray", channel_id=o, value=2)
    c.ok(macro, {"input_id": 3, "macro": "unmute_all"})
    c.expect("muting the array every speaker is in asks", asks(macro, {"input_id": 3, "macro": "mute_array", "array": 2}))
    c.ok(macro, {"input_id": 3, "macro": "invert"}, confirm=True)
    c.expect("confirmed, it is done", not asks(macro, {"input_id": 3, "macro": "mute_odd"}))   # nothing left to silence

    # One output at a time, an output that is switched off, a whole row, the
    # effect's own mute: other names for the same thing
    one = "input_set_output_mute"
    c.ok(macro, {"input_id": 3, "macro": "unmute_all"})
    for o in range(1, outputs - 1):
        c.ok(one, {"input_id": 3, "output_id": o, "muted": True})
    c.ok(one, {"input_id": 3, "output_id": outputs, "muted": True})
    last = {"input_id": 3, "output_id": outputs - 1, "muted": True}
    c.expect("muting the last output of a channel asks", asks(one, last))
    c.ok(one, {"input_id": 3, "output_id": outputs, "muted": False})
    c.expect("with another one open it does not", not asks(one, last))
    c.ok(one, {"input_id": 3, "output_id": outputs - 1, "muted": False})
    write(c, variable="outputEnabled", channel_id=outputs, value=0)
    c.expect("...unless that one is switched off for the show", asks(one, last))
    c.expect("a row that leaves only that one open asks",
             asks("input_set_mutes", {"input_id": 3, "value": ",".join(["1"] * (outputs - 1) + ["0"])}))
    write(c, variable="outputEnabled", channel_id=outputs, value=1)
    c.expect("with it on again it does not",
             not asks("input_set_mutes", {"input_id": 3, "value": ",".join(["1"] * (outputs - 1) + ["0"])}))
    c.expect("muting a whole effect channel asks", asks("effect_channel_set_mute", {"effect_id": 1, "value": "MUTE"}))
    c.expect("unmuting it does not", not asks("effect_channel_set_mute", {"effect_id": 1, "value": "unmute"}))

    c.refused("true for a level of at most 0 dB", "wfs_set_parameter",
              {"variable": "inputAttenuation", "channel_id": 3, "value": True}, confirm=True)


def check_tracking_ids(c: Checker) -> None:
    ids = [i["id"] if "id" in i else i["input_id"] for i in c.ok("session_get_state")["inputs"]]
    write(c, variable="inputTrackingID", channel_id=ids[-1], value=40)
    write(c, variable="inputTrackingID", channel_id=ids[-2], value=64)
    operator(("/wfs/input/snapshot/store", [("s", "ids")]), wait=1.0)
    operator(("/wfs/input/snapshot/load", [("s", "ids")]), wait=1.0)
    now = [int(c.get("inputTrackingID", i)) for i in ids[-2:]]
    c.expect("tracking IDs above 32 survive a recall", now == [64, 40], now)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe")
    parser.add_argument("--keep-temp", action="store_true")
    args = parser.parse_args()
    exe = common.find_exe(args.exe)
    root = Path(tempfile.mkdtemp(prefix="wfs_undo_"))
    project = common.copy_fixture_to_temp(root)
    common.set_fixture_effect_channels(project, 3)
    common.kill_stale_instances()
    app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
    try:
        app.wait_for_oscquery()
        app.wait_for_mcp()
        c = Checker(app)
        for part in (check_eq, check_effects, check_records, check_operator, check_shared,
                     check_what_is_gone, check_shifted, check_overrides, check_arguments, check_silence, check_tracking_ids):
            try:
                part(c)
            except Exception as error:  # noqa: BLE001 - the other parts still run
                c.fail(f"{part.__name__}: {type(error).__name__}: {error}")
        print(f"[undo] {c.passed} checks passed, {len(c.failures)} failed")
        return 1 if c.failures else 0
    except TimeoutError as error:
        print(f"[undo] app failed to start: {error}")
        return 3
    finally:
        app.close()
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
