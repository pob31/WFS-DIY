"""Where OSC position traffic goes, in and out (audit 2026-12-25).

network-N2: an ADM-OSC /x and /y sent back to back must both take effect. Each
  used to read the position before the other was written, so the second put the
  first one's axis back.
network-N3: a plain OSC target listed AFTER a Remote target must receive X and
  Y. The target loop used to end at the Remote one.
network-N1: an output EQ change must leave with its band, one message per band,
  in the form the app itself accepts.

Runs on a temp copy of the golden fixture whose network targets are rewritten
to a tablet (nobody listening) followed by a plain OSC target on this script.

Usage:  python osc_routing_check.py [--exe path] [--keep-temp]
Exit codes: 0 pass, 1 mismatch, 2 usage, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import socket
import struct
import sys
import time
from pathlib import Path

import common

OSC_TARGET_PORT = 9123


def edit_fixture(project: Path) -> None:
    network = project / "network.xml"
    text = network.read_text(encoding="utf-8")
    target = re.search(r"<Target .*?/>", text, re.S).group(0)

    def variant(index: int, protocol: int, port: int) -> str:
        out = target
        for name, value in (("id", index), ("networkTSProtocol", protocol),
                            ("networkTSport", port), ("networkTSdataMode", 0)):
            out = re.sub(rf'\b{name}="[^"]*"', f'{name}="{value}"', out)
        return out

    network.write_text(text.replace(target, variant(0, 2, 9122) + variant(1, 1, OSC_TARGET_PORT)),
                       encoding="utf-8")

    # Input 2 follows ADM Cartesian mapping 1.
    inputs = project / "inputs.xml"
    text = inputs.read_text(encoding="utf-8")
    head, tail = re.split(r'(?=<Input [^>]*\bid="2")', text, maxsplit=1)
    inputs.write_text(head + tail.replace("<Position ", '<Position inputAdmMapping="0" ', 1),
                      encoding="utf-8")


def parse(data: bytes) -> list[tuple[str, list]]:
    """Messages of a datagram, bundles unpacked; int, float and string args."""
    if data.startswith(b"#bundle\0"):
        out, pos = [], 16
        while pos + 4 <= len(data):
            size = struct.unpack_from(">i", data, pos)[0]
            out += parse(data[pos + 4:pos + 4 + size])
            pos += 4 + size
        return out

    def text(pos: int) -> tuple[str, int]:
        end = data.index(b"\0", pos)
        return data[pos:end].decode(), (end + 4) & ~3

    address, pos = text(0)
    types, pos = text(pos)
    args: list = []
    for t in types[1:]:
        if t == "s":
            value, pos = text(pos)
        elif t in "if":
            value = struct.unpack_from(">" + t, data, pos)[0]
            pos += 4
        else:
            break
        args.append(value)
    return [(address, args)]


def collect(sock: socket.socket, seconds: float) -> list[tuple[str, list]]:
    out: list[tuple[str, list]] = []
    deadline = time.monotonic() + seconds
    while time.monotonic() < deadline:
        try:
            out += parse(sock.recv(65536))
        except socket.timeout:
            pass
    return out


def position(channel: int) -> tuple[float, float]:
    return tuple(common.oscquery_get(f"/wfs/input/{channel}/position{axis}")[0] for axis in "XY")


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--keep-temp", action="store_true")
    args = p.parse_args()

    exe = common.find_exe(args.exe)
    common.kill_stale_instances()
    work_root = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "osc_routing"
    project = common.copy_fixture_to_temp(work_root)
    edit_fixture(project)

    listener = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    listener.bind(("127.0.0.1", OSC_TARGET_PORT))
    listener.settimeout(0.1)

    failures: list[str] = []

    def check(ok: bool, what: str) -> None:
        print(f"[routing] {'PASS' if ok else 'FAIL'} {what}")
        if not ok:
            failures.append(what)

    def mcp_write(**arguments) -> None:
        common.tool_payload(app.tool_confirmed("wfs_set_parameter", arguments)[1])

    app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
    try:
        app.wait_for_mcp()
        app.wait_for_oscquery()

        adm = common.OSCSender(delay=0.0)
        adm.send("/adm/obj/2/xy", [("f", 0.0), ("f", 0.0)])
        time.sleep(0.5)
        x0, y0 = position(2)
        adm.send("/adm/obj/2/xy", [("f", 0.4), ("f", 0.6)])
        time.sleep(0.5)
        expected = position(2)
        adm.send("/adm/obj/2/xy", [("f", 0.0), ("f", 0.0)])
        time.sleep(0.5)
        adm.send("/adm/obj/2/x", [("f", 0.4)])
        adm.send("/adm/obj/2/y", [("f", 0.6)])
        time.sleep(0.5)
        landed = position(2)
        adm.close()
        check(expected[0] != x0 and expected[1] != y0, f"N2: (set-up) an ADM /xy moves both axes to {expected}")
        check(all(abs(a - b) < 0.001 for a, b in zip(landed, expected)),
              f"N2: /x and /y back to back land where /xy does ({landed}, expected {expected})")

        # A negative radius is the opposite way, however often it is sent
        # (audit 2026-12-27, network-B2: it changed sides at every message)
        def offset(axis: str) -> float:
            payload = common.tool_payload(app.tool("wfs_get_parameter", {"variable": f"inputOffset{axis}", "channel_id": 3}))
            return round(float(payload["value"]), 3)

        polar = common.OSCSender(delay=0.0)
        for start, axis in ((("offsetX", 2.0), "X"), (("offsetY", 3.0), "Y")):
            for name in ("offsetX", "offsetY", "offsetZ"):
                polar.send(f"/wfs/input/{name}", [("i", 3), ("f", start[1] if name == start[0] else 0.0)])
            time.sleep(0.3)
            seen = []
            for radius in (-2.0, -2.0, -2.0, 0.0, 1.0):
                polar.send("/wfs/input/offsetR", [("i", 3), ("f", radius)])
                time.sleep(0.15)
                seen.append(offset(axis))
            check(seen == [-2.0, -2.0, -2.0, 0.0, 1.0], f"B2: offsetR along {axis} keeps its direction, through 0 as well ({seen})")

        # The height moves meanwhile, and says nothing about that direction
        # (audit of the fixes since beta75, oscman-1)
        def put(name: str, value: float) -> None:
            polar.send(f"/wfs/input/{name}", [("i", 3), ("f", value)])
            time.sleep(0.12)

        def at() -> tuple[float, ...]:
            return tuple(round(float(common.oscquery_get(f"/wfs/input/3/position{axis}")[0]), 2) for axis in "XYZ")

        for name, value in (("offsetX", 2.0), ("offsetY", 0.0), ("offsetZ", 0.0)):
            put(name, value)
        seen = []
        for step in range(5):
            put("offsetZ", 0.1 * (step + 1))
            put("offsetR", -2.0)
            seen.append(offset("X"))
        check(seen == [-2.0] * 5, f"offsetR keeps its side while offsetZ moves ({seen})")
        for name in ("offsetX", "offsetZ"):
            put(name, 0.0)

        for name, value in (("positionX", 3.0), ("positionY", 0.0), ("positionZ", 1.0)):
            put(name, value)
        seen = []
        for step, radius in enumerate((3.0, 2.0, 1.0, 0.0, 1.0, 2.0, 3.0)):
            put("positionZ", 1.0 + 0.1 * step)
            put("positionR", radius)
            seen.append(at()[:2])
        check(seen == [(r, 0.0) for r in (3.0, 2.0, 1.0, 0.0, 1.0, 2.0, 3.0)], f"a fade through the origin stays on its line while the height moves ({seen})")

        put("positionZ", 0.0)
        put("positionR", 4.0)
        start = at()
        put("positionTheta", 45.0)
        put("positionR", 200.0)          # past the edge of any stage
        for angle in range(50, 121, 5):
            put("positionTheta", float(angle))
        put("positionR", 4.0)
        put("positionTheta", 90.0)
        check(at() == start, f"turning a source along the edge of the stage does not pull it in ({at()}, {start})")

        put("positionZ", 3.0)
        put("positionR", 4.0)
        put("positionRsph", 6.0)
        x, y, z = at()
        check(abs(z / max(0.01, (x * x + y * y) ** 0.5) - 0.75) < 0.02, f"a spherical radius after a flat one goes along the elevation there is now ({at()})")

        # Straight overhead a source is over no side: it went on below the floor
        for name in ("offsetX", "offsetY", "offsetZ"):
            put(name, 0.0)
        seen = []
        for name, value in (("offsetRsph", 3.0), ("offsetPhi", 90.0), ("offsetTheta", 45.0), ("offsetRsph", 2.0),
                            ("offsetTheta", 30.0), ("offsetPhi", 90.0), ("offsetRsph", 3.0)):
            put(name, value)
            seen.append(offset("Z"))
        check(seen[1:] == [3.0, 3.0, 2.0, 2.0, 2.0, 3.0], f"straight up stays up ({seen})")
        put("offsetPhi", 0.0)
        check(abs(offset("X") - 1.5) < 0.01 and abs(offset("Y") - 2.598) < 0.01, f"...and comes down along its azimuth ({offset('X')}, {offset('Y')})")

        # A negative spherical radius too, while the height moves
        put("offsetTheta", 90.0)
        put("offsetRsph", -3.0)
        seen = [offset("X")]
        for step in range(3):
            put("offsetZ", 0.1 * (step + 1))
            put("offsetRsph", -2.9)
            seen.append(offset("X"))
        check(seen[0] == -3.0 and all(-2.91 < x < -2.85 for x in seen[1:]), f"a negative spherical radius keeps its side while the height moves ({seen})")
        for name in ("offsetX", "offsetY", "offsetZ"):
            put(name, 0.0)
        polar.close()

        # MCP stands in for a desktop edit: OSC would not be echoed to OSC.
        collect(listener, 0.3)
        mcp_write(variable="inputPositionX", channel_id=1, value=1.25)
        mcp_write(variable="inputPositionY", channel_id=1, value=2.5)
        got = collect(listener, 1.0)
        for axis, value in (("X", 1.25), ("Y", 2.5)):
            check((f"/wfs/input/position{axis}", [1, value]) in got,
                  f"N3: the OSC target behind the tablet receives position{axis}")

        mcp_write(variable="eqGain", channel_id=1, band=2, value=-2.5)
        mcp_write(variable="eqGain", channel_id=1, band=5, value=-5.5)
        eq = [a for address, a in collect(listener, 1.0) if address == "/wfs/output/EQgain"]
        check([1, 2, -2.5] in eq and [1, 5, -5.5] in eq,
              f"N1: output EQ changes leave with their band ({eq})")
    finally:
        app.close()
        listener.close()
        if not args.keep_temp:
            shutil.rmtree(work_root, ignore_errors=True)

    if failures:
        print(f"[routing] {len(failures)} failure(s)", file=sys.stderr)
        return common.EXIT_MISMATCH
    print("[routing] all checks passed")
    return common.EXIT_PASS


if __name__ == "__main__":
    raise SystemExit(main())
