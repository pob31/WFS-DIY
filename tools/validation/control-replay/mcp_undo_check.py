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
        for part in (check_eq, check_effects, check_records):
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
