"""Cues fired in one burst keep their order (audit 2026-12-26, network-R12, R13,
R16, R17, R18).

Each case is sent as separate datagrams with nothing between them, then again as
one OSC bundle: what a QLab or Go.dot group does.

  - a value sent after a snapshot load lands on top of the snapshot, and one sent
    after a store is not stored, while the one sent before it is;
  - "level -60, then to 0 in 1 s" starts at -60 and arrives at 0;
  - X and Y under a distance limit land where they say;
  - flanger then its delay time keeps the delay; pattern mode survives tap times;
  - four "dec 1" of the tablet take off 4 (network-R10), and a mute macro edits
    the mute row, twice when sent twice (network-R19).

Usage:
  python cue_order_check.py [--exe path] [--keep-temp]

Exit codes: 0 pass, 1 fail, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import os
import shutil
import struct
import time
from pathlib import Path

import common


def bundle(messages: list[bytes]) -> bytes:
    return b"#bundle\0" + struct.pack(">Q", 1) + b"".join(struct.pack(">i", len(m)) + m for m in messages)


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--keep-temp", action="store_true")
    args = p.parse_args()
    exe = common.find_exe(args.exe)
    root = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "cue_order"
    settings = Path(os.environ["APPDATA"]) / "WFS-DIY" / "WFS-DIY.settings"
    saved = settings.read_bytes() if settings.exists() else None
    failures: list[str] = []

    def check(what: str, got: float, want: float, within: float = 0.05) -> None:
        ok = abs(got - want) <= within
        print(f"[order] {'PASS' if ok else 'FAIL'}  {what}" + ("" if ok else f": got {got:.3f}, wanted {want}"))
        if not ok:
            failures.append(what)

    def read(path: str) -> float:
        return float(common.oscquery_get(path)[0])

    def effect_value(app: common.App, variable: str) -> float:
        reply = app.tool("wfs_get_parameter", {"variable": variable, "channel_id": 1})
        return float(common.tool_payload(reply)["value"])

    outputs = 16   # the fixture's

    def muted(app: common.App, family: str, last: bool) -> int:
        """How many outputs the row mutes. The tool that sets one mute is the one
        that shows a row for all three families; it sets the last output to what
        it should be already."""
        reply = app.tool(f"{family}_set_output_mute", {f"{family}_id": 1, "output_id": outputs, "muted": last})
        payload = common.tool_payload(reply)
        if "mutes" in payload:       # the input tool answers with the row itself
            return payload["mutes"].split(",").count("1")
        return len(payload["muted_outputs"])

    osc = common.OSCSender(delay=0.0)

    def fire(as_bundle: bool, *messages: tuple[str, list]) -> None:
        packets = [common.encode_message(address, arguments) for address, arguments in messages]
        if as_bundle:
            osc.send_raw(bundle(packets))
        else:
            for packet in packets:
                osc.send_raw(packet)

    markers = iter(range(1, 10_000))

    def settle() -> None:
        """Until the app has taken all that was sent. A marker sent now is applied
        after it, so this hides no wrong order; a fixed wait was at times shorter
        than the app was busy, and read the state from before the messages."""
        want = -0.5 * (next(markers) % 100)
        fire(False, level(5, want))
        end = time.monotonic() + 3.0
        while abs(read("/wfs/input/5/attenuation") - want) > 0.01 and time.monotonic() < end:
            time.sleep(0.02)

    def put(*messages: tuple[str, list], wait: float = 0.25) -> None:
        """One at a time, each in a tick of its own."""
        for message in messages:
            fire(False, message)
            time.sleep(0.05)
        time.sleep(wait)
        settle()

    def level(channel: int, db: float, seconds: float | None = None) -> tuple[str, list]:
        return "/wfs/input/attenuation", [("i", channel), ("f", db)] + ([("f", seconds)] if seconds else [])

    def effect(name: str, *values: tuple[str, object]) -> tuple[str, list]:
        return f"/wfs/effect/{name}", [("i", 1), *values]

    project = common.copy_fixture_to_temp(root)
    common.set_fixture_effect_channels(project, 2)
    common.kill_stale_instances()
    try:
        app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
        try:
            app.wait_for_oscquery()
            app.wait_for_mcp()
            time.sleep(1.5)

            for as_bundle in (False, True):
                how = "one bundle" if as_bundle else "datagrams"
                scene = "Order B" if as_bundle else "Order A"

                put(level(1, -10.0), level(3, -10.0), ("/wfs/input/snapshot/store", [("s", scene)]), wait=0.8)
                put(level(1, -20.0), level(3, -20.0))
                fire(as_bundle, level(1, -6.0), ("/wfs/input/snapshot/load", [("s", scene)]), level(3, -60.0))
                time.sleep(0.5)
                settle()
                check(f"{how}: a level sent after a snapshot load stays", read("/wfs/input/3/attenuation"), -60.0)
                check(f"{how}: ...and the snapshot replaced the one before it", read("/wfs/input/1/attenuation"), -10.0)

                put(level(3, -20.0))
                fire(as_bundle, level(3, -12.0), ("/wfs/input/snapshot/store", [("s", scene + " stored")]), level(3, -50.0))
                time.sleep(0.5)
                settle()
                check(f"{how}: a level sent after a store is the live one", read("/wfs/input/3/attenuation"), -50.0)
                put(("/wfs/input/snapshot/load", [("s", scene + " stored")]), wait=0.8)
                check(f"{how}: ...and the one before it is the stored one", read("/wfs/input/3/attenuation"), -12.0)

                put(level(1, -10.0))
                fired = time.monotonic()
                fire(as_bundle, level(1, -60.0), level(1, 0.0, 1.0))
                # The first value that is not the old one: a fade from -60 passes below
                # -10 dB, one from -10 dB never does. When it shows up is not the point,
                # and a busy computer can answer a read before it takes the message.
                start = read("/wfs/input/1/attenuation")
                while start == -10.0 and time.monotonic() - fired < 0.8:
                    time.sleep(0.02)
                    start = read("/wfs/input/1/attenuation")
                print(f"[order]       {how}: first seen after {1000 * (time.monotonic() - fired):.0f} ms, at {start:.1f} dB")
                check(f"{how}: a fade starts from the level set just before it", start, -40.0, 20.5)
                time.sleep(1.0)
                # A read can be answered just before the step that ends the fade
                while read("/wfs/input/1/attenuation") != 0.0 and time.monotonic() - fired < 2.5:
                    time.sleep(0.05)
                check(f"{how}: ...and arrives", read("/wfs/input/1/attenuation"), 0.0)

                put(("/wfs/input/constraintDistance", [("i", 2), ("i", 0)]), ("/wfs/input/coordinateMode", [("i", 2), ("i", 1)]),
                    ("/wfs/input/constraintDistanceMin", [("i", 2), ("f", 0.0)]), ("/wfs/input/constraintDistanceMax", [("i", 2), ("f", 3.0)]),
                    ("/wfs/input/positionX", [("i", 2), ("f", 0.0)]), ("/wfs/input/positionY", [("i", 2), ("f", 3.0)]),
                    ("/wfs/input/constraintDistance", [("i", 2), ("i", 1)]))
                fire(as_bundle, ("/wfs/input/positionX", [("i", 2), ("f", 3.0)]), ("/wfs/input/positionY", [("i", 2), ("f", 0.0)]))
                settle()
                check(f"{how}: X and Y under a distance limit land where they say, X", read("/wfs/input/2/positionX"), 3.0)
                check(f"{how}: ...and Y", read("/wfs/input/2/positionY"), 0.0)

                put(effect("modMode", ("i", 0)), effect("modDelay", ("f", 9.0)))
                fire(as_bundle, effect("modMode", ("i", 1)), effect("modDelay", ("f", 5.0)))
                settle()
                check(f"{how}: a flanger keeps the delay sent with it", effect_value(app, "effectModDelay"), 5.0)

                put(effect("delayTapMode", ("i", 0)), effect("delayTapTime", ("i", 2), ("f", 300.0)))
                fire(as_bundle, effect("delayTapMode", ("i", 1)), effect("delayTapTime", ("i", 2), ("f", 480.0)))
                settle()
                check(f"{how}: a delay sent its pattern and a tap time plays the pattern", effect_value(app, "effectDelayTapMode"), 1.0)

                # Two datagrams can arrive far enough apart to be taken one by one
                put(effect("delayTapMode", ("i", 0)), effect("delayTapTime", ("i", 2), ("f", 300.0)))
                put(effect("delayTapMode", ("i", 1)), wait=0.05)
                put(effect("delayTapTime", ("i", 2), ("f", 480.0)))
                check(f"{how}: ...also when the tap time comes a tenth of a second later", effect_value(app, "effectDelayTapMode"), 1.0)
                time.sleep(0.6)
                put(effect("delayTapTime", ("i", 2), ("f", 510.0)))
                check(f"{how}: a tap time sent by itself takes the delay off its pattern", effect_value(app, "effectDelayTapMode"), 0.0)

                put(level(1, -10.0))
                step = ("/remoteInput/attenuation", [("i", 1), ("s", "dec"), ("f", 1.0)])
                fire(as_bundle, step, step, step, step)
                settle()
                check(f"{how}: four steps of -1 dB add up", read("/wfs/input/1/attenuation"), -14.0)

                for family in ("input", "reverb", "effect"):
                    macro = f"/wfs/{family}/muteMacro"
                    put((macro, [("i", 1), ("i", 2)]))
                    fire(as_bundle, (macro, [("i", 1), ("i", 1)]), (macro, [("i", 1), ("i", 3)]), (macro, [("i", 1), ("i", 3)]))
                    settle()
                    check(f"{how}: {family}: mute all, inverted twice, is all muted", muted(app, family, True), outputs)
                    put((macro, [("i", 1), ("i", 4)]))
                    check(f"{how}: {family}: mute odd", muted(app, family, False), (outputs + 1) // 2)
                    put((macro, [("i", 1), ("i", 2)]))
                    check(f"{how}: {family}: unmute all", muted(app, family, False), 0)
            if not app.alive():
                failures.append("the app died")
        finally:
            app.close()
    finally:
        osc.close()
        if saved is not None:
            settings.write_bytes(saved)
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)

    print("[order] ALL PASS" if not failures else f"[order] {len(failures)} FAILED")
    return common.EXIT_PASS if not failures else common.EXIT_MISMATCH


if __name__ == "__main__":
    raise SystemExit(main())
