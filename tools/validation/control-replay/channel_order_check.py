"""Outputs and effects are named by their number, from outside too, whatever their order.

On a temp copy of the golden fixture: two outputs are added and put first in the
list, and one is taken out of the middle. Then, over MCP, OSC and OSCQuery, a
number has to reach the same speaker as before, a number that is gone nobody,
and the mute list and the patch have to say the same. An output is switched off
for the show, which has to write no mute and be saved. A save and the files it
leaves come last. The same with the effects, their sends and a snapshot.

Usage:  python channel_order_check.py [--exe path] [--keep-temp]
Exit codes: 0 pass, 1 mismatch, 2 usage, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import time
import urllib.request
from pathlib import Path

import common
from mcp_coverage_check import Checker

SUB = 7         # an output the input is muted on


def order(c: Checker, family: str) -> list[int]:
    return [entry["id"] for entry in c.ok("session_get_state")[family]]


def muted(c: Checker) -> list[int]:
    row = str(c.get("inputMutes", 1)).split(",")
    return [i + 1 for i, cell in enumerate(row) if cell.strip() == "1"]


def hardware(c: Checker) -> dict[int, list[int]]:
    return {ch["output_id"]: ch["hardware"] for ch in c.ok("patch_get", {"kind": "outputs"})["channels"]}


def published(family: str) -> list[int]:
    url = f"http://127.0.0.1:{common.OSCQUERY_HTTP_PORT}/wfs/{family}"
    with urllib.request.urlopen(url, timeout=5.0) as resp:
        return sorted(int(n) for n in json.loads(resp.read())["CONTENTS"] if n.isdigit())


def check_outputs(c: Checker, project: Path) -> None:
    osc = common.OSCSender(delay=0.1)
    before = order(c, "outputs")
    patch = hardware(c)
    c.expect("(set-up) a list nobody has rearranged", before == list(range(1, len(before) + 1)) and len(before) > SUB, before)
    c.ok("input_apply_mute_macro", {"input_id": 1, "macro": "unmute_all"})
    c.ok("input_set_output_mute", {"input_id": 1, "output_id": SUB, "muted": True})
    c.ok("wfs_set_parameter", {"variable": "outputName", "channel_id": SUB, "value": "Sub"}, confirm=True)

    created = c.ok("output_create", {"count": 2}, confirm=True)["created_channel_ids"]
    c.expect("new outputs get the next numbers", created == [len(before) + 1, len(before) + 2], created)
    c.ok("output_move", {"output_id": created[0], "position": 1}, confirm=True)
    moved = c.ok("output_move", {"output_id": created[1], "position": 2}, confirm=True)
    c.expect("...and go first", [o["id"] for o in moved["order"]] == created + before, moved["order"])
    c.expect("session_get_state lists them in that order", order(c, "outputs") == created + before, order(c, "outputs"))
    c.expect("the same speaker is muted", muted(c) == [SUB], muted(c))
    now = hardware(c)
    c.expect("...on the same hardware output", all(now[n] == patch[n] for n in before), now)

    gone = SUB - 2
    c.ok("output_delete", {"output_id": gone}, confirm=True)
    left = [n for n in created + before if n != gone]
    c.expect("any output can be deleted", order(c, "outputs") == left, order(c, "outputs"))
    c.expect("...and the mute stays", muted(c) == [SUB], muted(c))
    for name, args in (("wfs_get_parameter", {"variable": "outputAttenuation", "channel_id": gone}),
                       ("input_set_output_mute", {"input_id": 1, "output_id": gone, "muted": True}),
                       ("session_get_channel_full", {"channel_type": "output", "channel_id": gone}),
                       ("output_move", {"output_id": gone, "position": 1})):
        c.refused("a number that is gone", name, args, "not", confirm=name == "output_move")

    # OSC, by number
    osc.send("/wfs/output/attenuation", [("i", SUB), ("f", -12.5)])
    osc.send("/wfs/output/attenuation", [("i", gone), ("f", -30.0)])
    osc.send("/wfs/input/mutes", [("i", 1), ("i", created[0]), ("i", 1)])
    time.sleep(0.5)
    c.expect("OSC reaches the output it names", c.get("outputAttenuation", SUB) == -12.5, c.get("outputAttenuation", SUB))
    c.expect("...and no other", all(c.get("outputAttenuation", n) != -30.0 and (n == SUB or c.get("outputAttenuation", n) != -12.5)
                                    for n in left))
    c.expect("...in a mute too", muted(c) == [SUB, created[0]], muted(c))
    c.expect("...and the name is still there", c.get("outputName", SUB) == "Sub", c.get("outputName", SUB))

    # OSCQuery
    names = published("output")
    c.expect("OSCQuery lists the numbers", names == sorted(left), names)
    value = common.oscquery_get(f"/wfs/output/{SUB}/attenuation")
    c.expect("...with their values", value and abs(float(value[0]) + 12.5) < 1e-3, value)

    # The geometry tool lays out the outputs that follow each other in the list
    laid = c.ok("output_apply_array_geometry", {"array": 9, "start_output": created[1], "count": 2, "method": "straight_center",
                                                "center_x": 0, "center_y": 0, "spacing": 1}, confirm=True)
    c.expect("an array goes to outputs that are side by side", [s["output_id"] for s in laid["speakers"]] == [created[1], before[0]], laid)

    # An output switched off for the show: by number, with no mute written, and saved
    off = before[1]
    rows = c.get("inputMutes", 1)
    osc.send("/wfs/output/enabled", [("i", off), ("i", 0)])
    osc.send("/wfs/output/enabled", [("i", gone), ("i", 0)])
    time.sleep(0.5)
    switched = {n: float(c.get("outputEnabled", n)) for n in left}
    c.expect("OSC switches an output off for the show", switched[off] == 0.0, switched)
    c.expect("...and no other", all(v == 1.0 for n, v in switched.items() if n != off), switched)
    c.expect("...which writes no mute", c.get("inputMutes", 1) == rows, c.get("inputMutes", 1))
    c.expect("...and leaves it in the list", order(c, "outputs") == left, order(c, "outputs"))
    value = common.oscquery_get(f"/wfs/output/{off}/enabled")
    c.expect("OSCQuery says so", value and float(value[0]) == 0.0, value)
    c.ok("output_header_set_enabled", {"output_id": off, "value": "ON"}, confirm=True)
    c.expect("an assistant switches it back on, once confirmed", float(c.get("outputEnabled", off)) == 1.0, c.get("outputEnabled", off))
    c.ok("output_header_set_enabled", {"output_id": off, "value": "OFF"}, confirm=True)

    c.ok("session_save", {}, confirm=True)
    system = (project / "system.xml").read_text(encoding="utf-8")
    listed = re.search(r"<OutputChannelList>(.*?)</OutputChannelList>", system, re.S)
    c.expect("system.xml has the numbers in order",
             listed and [int(n) for n in re.findall(r'\bn="(\d+)"', listed.group(1))] == left, listed and listed.group(1))
    outputs = (project / "outputs.xml").read_text(encoding="utf-8")
    c.expect("outputs.xml too", [int(n) for n in re.findall(r'<Output [^>]*\bid="(\d+)"', outputs)] == left)
    saved_off = [int(n) for n in re.findall(r'<Output [^>]*\bid="(\d+)"[^>]*>\s*<Channel [^>]*\boutputEnabled="0"', outputs)]
    c.expect("...with the output that is off", saved_off == [off] and outputs.count("outputEnabled=") == len(left), saved_off)
    osc.close()


def check_effects(c: Checker, project: Path) -> None:
    osc = common.OSCSender(delay=0.1)
    before = order(c, "effects")
    c.expect("(set-up) three effects", before == [1, 2, 3], before)
    c.ok("effect_set_fx_send_on", {"effect_id": 2, "source_effect_id": 3, "on": True})
    c.ok("input_set_effect_send_on", {"input_id": 1, "effect_id": 2, "on": True})
    c.ok("wfs_set_parameter", {"variable": "effectName", "channel_id": 2, "value": "Plate"}, confirm=True)
    c.ok("wfs_set_parameter", {"variable": "effectAttenuation", "channel_id": 2, "value": -4.0}, confirm=True)
    c.ok("snapshot_store", {"name": "order"}, confirm=True)

    c.ok("effect_create", {}, confirm=True)
    moved = c.ok("effect_move", {"effect_id": 4, "position": 1}, confirm=True)
    c.expect("a new effect goes first", [e["id"] for e in moved["order"]] == [4, 1, 2, 3], moved["order"])
    c.ok("effect_delete", {"effect_id": 1}, confirm=True)
    c.expect("any effect can be deleted", order(c, "effects") == [4, 2, 3], order(c, "effects"))

    plate = c.ok("effect_get", {"effect_id": 2})
    c.expect("the same effect answers to the number", plate.get("name") == "Plate", plate.get("name"))
    text = json.dumps(plate)
    c.expect("...fed by the same effect and input", '"effect_id": 3' in text and '"input_id": 1' in text, text[-600:])
    sends = c.ok("input_get_effect_sends", {"input_id": 1})["sends"]
    c.expect("an input's sends name them too", [(s["effect_id"], s["on"]) for s in sends] == [(4, False), (2, True), (3, False)], sends)
    c.refused("a number that is gone", "effect_get", {"effect_id": 1}, "not a live")
    c.refused("a number that is gone", "wfs_set_parameter", {"variable": "effectAttenuation", "channel_id": 1, "value": -1.0},
              "not a live", confirm=True)

    osc.send("/wfs/effect/attenuation", [("i", 3), ("f", -11.0)])
    osc.send("/wfs/effect/attenuation", [("i", 1), ("f", -30.0)])
    osc.send("/wfs/effect/2/attenuation", [("f", -6.0)])
    osc.send("/wfs/effect/fxSendOn", [("i", 4), ("i", 2), ("i", 1)])
    time.sleep(0.5)
    levels = {n: c.get("effectAttenuation", n) for n in (4, 2, 3)}
    c.expect("OSC reaches the effect it names, and no other", levels[3] == -11.0 and levels[2] == -6.0 and levels[4] not in (-30.0, -11.0, -6.0), levels)
    first = json.dumps(c.ok("effect_get", {"effect_id": 4}))
    c.expect("...and the source it names", '"effect_id": 2' in first, first[-400:])
    c.expect("OSCQuery lists the numbers", published("effect") == [2, 3, 4], published("effect"))

    osc.send("/wfs/input/snapshot/load", [("s", "order")])
    until = time.monotonic() + 5.0
    while float(c.get("effectAttenuation", 2)) != -4.0 and time.monotonic() < until:
        time.sleep(0.2)
    c.expect("a snapshot from before finds its effect", float(c.get("effectAttenuation", 2)) == -4.0, c.get("effectAttenuation", 2))
    c.ok("session_save", {}, confirm=True)
    system = (project / "system.xml").read_text(encoding="utf-8")
    listed = re.search(r"<EffectChannelList>(.*?)</EffectChannelList>", system, re.S)
    c.expect("system.xml has the numbers in order", listed and re.findall(r'\bn="(\d+)"', listed.group(1)) == ["4", "2", "3"], listed)
    osc.close()


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--keep-temp", action="store_true")
    args = p.parse_args()

    exe = common.find_exe(args.exe)
    work_root = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "channel_order"
    project = common.copy_fixture_to_temp(work_root)
    common.set_fixture_effect_channels(project, 3)
    common.kill_stale_instances()
    app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
    c = Checker(app)
    try:
        app.wait_for_mcp()
        app.wait_for_oscquery()
        for name, fn in [("outputs", check_outputs), ("effects", check_effects)]:
            print(f"[order] {name}")
            try:
                fn(c, project)
            except Exception as exc:   # one section's crash must not hide the others
                c.fail(f"{name} raised {type(exc).__name__}: {exc}")
    finally:
        app.close()
        if not args.keep_temp:
            shutil.rmtree(work_root, ignore_errors=True)

    print(f"[order] {c.passed} checks passed, {len(c.failures)} failed")
    return common.EXIT_PASS if not c.failures else common.EXIT_MISMATCH


if __name__ == "__main__":
    raise SystemExit(main())
