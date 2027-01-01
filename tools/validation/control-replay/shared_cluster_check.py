"""Shared Position clusters and position ownership over MCP and OSC (audit
2026-12-26, gui-R2, gui-R12, network-R23, mcp-R1, state-R1).

Inputs 1-4 of the golden fixture form cluster 1 in Shared Position mode: they sit
at one point, and the formation (a square, 1 m from the centre) is in their
offsets. Then:

  - cluster_transform moves them by dx once, and turns their offsets;
  - wfs_set_parameter on one member moves the four, and its undo brings them back;
  - a tablet pinch (/cluster/scaleRotation) turns and scales the offsets;
  - in a session nobody has positioned anything in, positions set by the AI, and
    a reverb position sent by OSC, survive a channel being added.

Usage:
  python shared_cluster_check.py [--exe path] [--keep-temp]

Exit codes: 0 pass, 1 fail, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import time
from pathlib import Path

import common

SQUARE = [(1.0, 0.0), (0.0, 1.0), (-1.0, 0.0), (0.0, -1.0)]
MEMBERS = (1, 2, 3, 4)


def make_project(root: Path, shared: bool) -> Path:
    project = common.copy_fixture_to_temp(root)
    if not shared:
        return project

    inputs = project / "inputs.xml"
    parts = re.split(r"(?=<Input\b)", inputs.read_text(encoding="utf-8"))
    head = 1 if not parts[0].startswith("<Input ") else 0
    for i, (ox, oy) in enumerate(SQUARE):
        for name, value in (("inputCluster", 1), ("inputOffsetX", ox), ("inputOffsetY", oy), ("inputPositionX", 0.0), ("inputPositionY", 0.0)):
            parts[head + i], n = re.subn(rf'\b{name}="[^"]*"', f'{name}="{value}"', parts[head + i], count=1)
            assert n == 1, name
    inputs.write_text("".join(parts), encoding="utf-8")

    system = project / "system.xml"
    text, n = re.subn(r'(<Cluster id="1"[^>]*?clusterReferenceMode=")\d+"', r'\g<1>2"', system.read_text(encoding="utf-8"), count=1)
    assert n == 1, "clusterReferenceMode"
    system.write_text(text, encoding="utf-8")
    return project


def read(channel: int, name: str, kind: str = "input") -> float:
    return float(common.oscquery_get(f"/wfs/{kind}/{channel}/{name}")[0])


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--keep-temp", action="store_true")
    args = p.parse_args()
    exe = common.find_exe(args.exe)
    root = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "shared_cluster"
    settings = Path(os.environ["APPDATA"]) / "WFS-DIY" / "WFS-DIY.settings"
    saved = settings.read_bytes() if settings.exists() else None
    failures: list[str] = []

    def check(what: str, got: list[float], want: list[float]) -> None:
        ok = all(abs(g - w) < 0.02 for g, w in zip(got, want))
        print(f"[shared] {'PASS' if ok else 'FAIL'}  {what}" + ("" if ok else f": got {[round(g, 3) for g in got]}, wanted {want}"))
        if not ok:
            failures.append(what)

    def start(shared: bool) -> common.App:
        app = common.App(exe, common.fixture_wfs(make_project(root, shared)), ai_enabled=True)
        app.wait_for_oscquery()
        app.wait_for_mcp()
        time.sleep(1.0)
        return app

    def ask(app: common.App, name: str, arguments: dict) -> None:
        _, reply = app.tool_confirmed(name, arguments)
        if reply.get("error") or reply.get("result", {}).get("isError"):
            failures.append(name)
            print(f"[shared] FAIL  {name} was refused: {str(reply)[:300]}")
        time.sleep(0.2)

    def xs() -> list[float]:
        return [read(m, "positionX") for m in MEMBERS]

    def offsets() -> list[float]:
        return [read(m, axis) for m in MEMBERS for axis in ("offsetX", "offsetY")]

    common.kill_stale_instances()
    try:
        app = start(shared=True)
        try:
            check("the members load at one point", xs(), [0.0] * 4)
            ask(app, "cluster_transform", {"cluster_id": 1, "dx": 1.0})
            check("cluster_transform dx = 1 moves the cluster 1 m", xs(), [1.0] * 4)
            ask(app, "cluster_transform", {"cluster_id": 1, "dx": 0.0, "rotate": 90.0})
            check("cluster_transform rotate turns the offsets", offsets(), [0, 1, -1, 0, 0, -1, 1, 0])
            here = xs()[0]
            ask(app, "wfs_set_parameter", {"variable": "inputPositionX", "channel_id": 2, "value": 2.5})
            check("the AI moving one member moves the four", xs(), [2.5] * 4)
            ask(app, "mcp_undo_last_ai_change", {})
            check("...and its undo brings the four back", xs(), [here] * 4)

            osc = common.OSCSender(delay=0.1)
            before = offsets()
            osc.send("/cluster/scaleRotation", [("i", 1), ("f", 1.2), ("f", -45.0)])
            osc.send("/cluster/scaleRotation", [("i", 1), ("f", 1.5), ("f", -90.0)])   # cumulative: this one counts
            osc.send("/cluster/scaleRotation", [("i", 1), ("f", 0.0), ("f", 0.0)])     # end of the gesture
            osc.close()
            time.sleep(0.5)
            turned = [v for ox, oy in zip(before[::2], before[1::2]) for v in (1.5 * oy, -1.5 * ox)]
            check("a tablet pinch turns and scales the offsets", offsets(), turned)
            check("...and leaves the shared point where it was", xs(), [here] * 4)

            # A movement, with one member tracked: it was left behind, and the
            # next edit threw the others back (audit 2026-12-31, audio-C23)
            for variable, value in (("trackingEnabled", 1), ("trackingProtocol", 1)):
                ask(app, "wfs_set_parameter", {"variable": variable, "value": value})
            ask(app, "wfs_set_parameter", {"variable": "inputTrackingActive", "channel_id": 2, "value": 1})
            for variable, value in (("inputOtomoX", 3.0), ("inputOtomoAbsoluteRelative", 1), ("inputOtomoStayReturn", 0),
                                    ("inputOtomoDuration", 0.5), ("inputOtomoY", 0.0), ("inputOtomoZ", 0.0)):
                ask(app, "wfs_set_parameter", {"variable": variable, "channel_id": 1, "value": value})
            osc = common.OSCSender()
            osc.send("/wfs/input/otomoStart", [("i", 1)])
            time.sleep(1.2)
            check("a movement takes all of them, the tracked one too", xs(), [here + 3.0] * 4)

            # Tracking off for the show: the input's own button holds nothing back
            ask(app, "wfs_set_parameter", {"variable": "trackingEnabled", "value": 0})
            ask(app, "wfs_set_parameter", {"variable": "inputTrackingActive", "channel_id": 1, "value": 1})
            osc.send("/wfs/input/otomoStart", [("i", 1)])
            time.sleep(1.2)
            check("with tracking off for the show, a tracked input moves", xs(), [here + 6.0] * 4)

            # Relative movements that stay end where a position ends
            ask(app, "wfs_set_parameter", {"variable": "inputOtomoX", "channel_id": 1, "value": 45.0})
            for _ in range(2):
                osc.send("/wfs/input/otomoStart", [("i", 1)])
                time.sleep(1.2)
            check("movements that add up stop at 50 m", xs(), [50.0] * 4)
            ask(app, "wfs_set_parameter", {"variable": "inputPositionX", "channel_id": 1, "value": here})
            for m in (1, 2):
                ask(app, "wfs_set_parameter", {"variable": "inputTrackingActive", "channel_id": m, "value": 0})
            osc.close()

            # Two tablets, a cluster each (audit 2026-12-27, network-B4): one of the
            # two moves was lost, and of several relative ones all but the last
            for m in (5, 6):
                ask(app, "wfs_set_parameter", {"variable": "inputCluster", "channel_id": m, "value": 2})
            at = [read(1, "positionX"), read(5, "positionX")]
            together = b"#bundle\0" + bytes(7) + b"\1"
            for _ in range(5):
                for cluster in (1, 2):
                    move = common.encode_message("/cluster/move", [("i", cluster), ("f", 0.1), ("f", 0.0)])
                    together += len(move).to_bytes(4, "big") + move
            osc = common.OSCSender()
            osc.send_raw(together)
            osc.close()
            time.sleep(0.5)
            check("moves of two clusters at once all count", [read(1, "positionX"), read(5, "positionX")], [v + 0.5 for v in at])
        finally:
            app.close()

        time.sleep(3.0)
        app = start(shared=False)
        try:
            osc = common.OSCSender(delay=0.1)
            ask(app, "wfs_set_parameter", {"variable": "inputPositionX", "channel_id": 2, "value": 3.3})
            ask(app, "input_create", {"channel_type": "mono"})
            time.sleep(0.5)
            check("an input the AI placed stays when an input is added", [read(2, "positionX")], [3.3])
            osc.close()
        finally:
            app.close()

        time.sleep(3.0)
        app = start(shared=False)
        try:
            osc = common.OSCSender(delay=0.1)
            osc.send("/wfs/reverb/positionX", [("i", 1), ("f", 2.75)])
            osc.close()
            time.sleep(0.3)
            ask(app, "reverb_create", {})
            time.sleep(0.5)
            check("a reverb placed over OSC stays when a reverb is added", [read(1, "positionX", "reverb")], [2.75])
        finally:
            app.close()
    finally:
        if saved is not None:
            settings.write_bytes(saved)
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)

    print("[shared] ALL PASS" if not failures else f"[shared] {len(failures)} FAILED")
    return common.EXIT_PASS if not failures else common.EXIT_MISMATCH


if __name__ == "__main__":
    raise SystemExit(main())
