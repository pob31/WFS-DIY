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
  silence          a macro that leaves a channel on no output asks first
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
                     check_what_is_gone, check_silence, check_tracking_ids):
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
