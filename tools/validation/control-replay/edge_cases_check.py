"""The edge cases of the 2026-12-26 audit's Low list that show from outside.

  TCP          a message that arrives in pieces 300 ms apart is one message, and
               the connection stays (network-N22)
  addresses    a misspelt name is refused in the session log (network-R24); the
               cluster LFO takes both spellings (network-R26)
  gradient     gmLayer<n>Enabled has a value and is pushed (network-R27)
  MCP          ping, a notification nobody knows (mcp-N15); huge counts, 'nan'
               and polygons out of range (mcp-N12, N13); an EQ band off (mcp-R8);
               a post-EQ band read without a channel (mcp-R9)
  files        a reverb EQ slope from before beta74 loads at the limit (state-R7)
  ports        one taken by another program is reported, and the app goes on
               without it (network-N23)

Usage:
  python edge_cases_check.py [--exe path] [--keep-temp]

Exit codes: 0 pass, 1 fail, 2 usage, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import socket
import struct
import sys
import tempfile
import time
from pathlib import Path

import common
from mcp_coverage_check import Checker
from oscquery_echo_check import WSClient

LOGS = Path(os.environ["APPDATA"]) / "WFS-DIY" / "logs"


def log_since(before: set[Path]) -> str:
    return "\n".join(f.read_text(encoding="utf-8", errors="replace") for f in set(LOGS.glob("WFS-DIY_*.log")) - before)


def soon(condition, seconds: float = 3.0) -> bool:
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if condition():
            return True
        time.sleep(0.05)
    return bool(condition())


def value(path: str):
    return common.oscquery_get(path)[0]


def check_tcp(c: Checker) -> None:
    def framed(address: str, *args) -> bytes:
        body = common.encode_message(address, list(args))
        return struct.pack(">I", len(body)) + body

    with socket.create_connection(("127.0.0.1", 8001), timeout=5.0) as sock:
        whole = framed("/wfs/input/positionX", ("i", 1), ("f", 4.5))
        for piece in (whole[:4], whole[4:20], whole[20:]):
            sock.sendall(piece)
            time.sleep(0.3)
        c.expect("a message in three pieces arrives", soon(lambda: value("/wfs/input/1/positionX") == 4.5))
        sock.sendall(framed("/wfs/input/positionX", ("i", 1), ("f", 5.5)))
        c.expect("and the connection is still there", soon(lambda: value("/wfs/input/1/positionX") == 5.5))


def check_addresses(c: Checker, before: set[Path]) -> None:
    osc = common.OSCSender()
    osc.send("/wfs/input/atenuation", [("i", 1), ("f", -10.0)])
    osc.send("/wfs/output/Eqfreq", [("i", 1), ("i", 1), ("f", 500.0)])
    osc.send("/wfs/config/stageWidht", [("f", 10.0)])
    for name in ("/wfs/input/atenuation", "/wfs/output/Eqfreq", "/wfs/config/stageWidht"):
        c.expect(f"{name} is refused by name", soon(lambda: f"{name} is not an address" in log_since(before)))

    # Dropped without a word until 2026-12-27 (network-B8)
    for address, args, why in (("/wfs/input/snapshot/laod", [("s", "x")], "is not an address"),
                               ("/wfs/input/snapshot/load", [], "needs the name"),
                               ("/wfs/output/1/EQgain", [("f", -3.0)], "needs a band"),
                               ("/wfs/output/EQgain", [("i", 1), ("f", -3.0)], "a band"),
                               ("/wfs/cluster/lfoPeriodd", [("i", 2), ("f", 7.0)], "is not an address"),
                               ("/wfs/cluster/lfoPeriod", [("i", 12), ("f", 7.0)], "no cluster 12"),
                               ("/wfs/inptu/attenuation", [("i", 1), ("f", -10.0)], "is not an address"),
                               ("/cluster/moove", [("i", 1), ("f", 1.0), ("f", 0.0)], "is not an address")):
        osc.send(address, args)
        c.expect(f"{address} {args} is refused by name",
                 soon(lambda: any(address in line and why in line for line in log_since(before).splitlines())))
        time.sleep(0.2)

    # What was dropped, or read as 0, without a word until 2026-12-31 (network-C10)
    def packet(address: str, tags: str, body: bytes) -> bytes:
        padded = [s.encode() + b"\0" * (4 - len(s) % 4) for s in (address, "," + tags)]
        return b"".join(padded) + body

    def level() -> float:
        return round(float(value("/wfs/input/2/attenuation")), 3)

    wide = packet("/wfs/input/attenuation", "hd", struct.pack(">qd", 2, -11.0))
    osc.send_raw(wide)
    c.expect("64-bit numbers are numbers", soon(lambda: level() == -11.0), level())
    osc.send_raw(packet("/wfs/input/attenuation", "ib", struct.pack(">ii", 2, 4) + b"abcd"))
    c.expect("binary data is refused by name", soon(lambda: "binary data at arg 1" in log_since(before)))
    c.expect("...and is not a level of 0 dB", level() == -11.0, level())
    odd = packet("/wfs/input/odd", "t", bytes(8))
    good = packet("/wfs/input/attenuation", "if", struct.pack(">if", 2, -13.0))
    osc.send_raw(b"#bundle\0" + bytes(7) + b"\1" + b"".join(struct.pack(">i", len(m)) + m for m in (odd, good)))
    c.expect("one message that does not read leaves the rest of its bundle", soon(lambda: level() == -13.0), level())
    for address, args, why in (("/wfs/input/positionR", [("i", 1), ("f", 2.0), ("f", 3.0)], "has no fade"),
                               ("/wfs/output/attenuation", [("i", 99), ("f", -3.0)], "output 99"),
                               ("/wfs/reverb/attenuation", [("i", 31), ("f", -3.0)], "reverb 31"),
                               ("/cluster/move", [("i", 1)], "needs a cluster"),
                               ("/arrayAdjust/hfDamping", [("i", 1)], "needs an array"),
                               ("/adm/obj/1/dref", [("f", 1.0)], "needs an object number")):
        osc.send(address, args)
        c.expect(f"{address} {args} is not dropped without a word", soon(lambda: why in log_since(before)))
        time.sleep(0.2)

    for address, number in (("/wfs/cluster/lfoPeriod", 7.0), ("/wfs/cluster/LFOperiod", 9.0)):
        osc.send(address, [("i", 2), ("f", number)])
        c.expect(address, soon(lambda: float(c.get("clusterLFOperiod", 2)) == number))

    path = "/wfs/input/1/gmLayer1Enabled"
    start = value(path)
    c.expect("a gradient layer has a value", start in (0, 1), start)
    # Pushes skip the machine that sent the change, and only Windows and Linux
    # have a second loopback address to watch from
    apart = sys.platform != "darwin"
    client = WSClient("watcher", "127.0.0.2" if apart else "127.0.0.1")
    try:
        client.listen(path)
        time.sleep(0.5)
        osc.send("/wfs/input/gmLayer1Enabled", [("i", 1), ("i", 1 - start)])
        c.expect("it follows", soon(lambda: value(path) == 1 - start))
        c.expect("and is pushed", not apart or soon(lambda: [1 - start] in client.pushes_for(path)), client.snapshot())
    finally:
        client.close()
    osc.close()


def check_mcp(c: Checker) -> None:
    c.expect("ping", c.app.mcp("ping").get("result") == {})
    body = json.dumps({"jsonrpc": "2.0", "method": "notifications/cancelled", "params": {"requestId": 1}}).encode()
    status, _, answer = c.app.mcp_raw([("Host", "127.0.0.1"), ("Content-Type", "application/json")], body)
    c.expect("a notification gets no answer", status < 300 and answer.strip() == "", (status, answer))

    outputs = c.ok("session_get_state") and value("/wfs/config/stage/width") is not None
    c.expect("the session answers", bool(outputs))
    c.refused("two billion outputs", "output_create", {"count": 2147483647}, confirm=True)
    c.refused("a count of nan", "output_create", {"count": "nan"}, confirm=True)
    array = {"array": 1, "start_output": 1, "count": 4, "method": "straight_center",
             "center_x": 0, "center_y": 5, "spacing": 1}
    c.refused("nan damping", "output_apply_array_geometry", {**array, "hf_damping": "nan"}, confirm=True)
    c.refused("a spacing past float", "output_apply_array_geometry", {**array, "spacing": 1e39}, confirm=True)
    placed = c.ok("output_apply_array_geometry", {**array, "spacing": 40}, confirm=True)["speakers"]
    c.expect("the answer gives the places as stored",
             all(abs(float(s["x"]) - float(c.get("outputPositionX", s["output_id"]))) < 1e-4 for s in placed), placed)

    shape = {"input_id": 1, "layer": "attenuation", "type": "polygon", "fill": 1.0}
    c.refused("a polygon of nan", "input_gradient_shape_add", {**shape, "points": [[0, 0], [1, 0], ["nan", 1]]})
    c.refused("a polygon off the map", "input_gradient_shape_add", {**shape, "points": [[0, 0], [1, 0], [1, 500]]})
    c.refused("a polygon of 5000 points", "input_gradient_shape_add",
              {**shape, "points": [[i % 40, i // 200] for i in range(5000)]})

    for variable, args in (("eqShape", {"channel_id": 1}), ("reverbPreEQshape", {"channel_id": 1}), ("reverbPostEQshape", {})):
        c.ok("wfs_set_parameter", {"variable": variable, "band": 3, "value": 3, **args}, confirm=True)
        c.ok("wfs_set_parameter", {"variable": variable, "band": 3, "value": "OFF", **args}, confirm=True)
        got = c.ok("wfs_get_parameter", {"variable": variable, "band": 3, **args})
        c.expect(f"{variable} switched off and read back", str(got["value"]) in ("0", "OFF"), got)


def launch(exe: Path, project: Path) -> common.App:
    common.kill_stale_instances()
    return common.App(exe, common.fixture_wfs(project), ai_enabled=True)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe")
    parser.add_argument("--keep-temp", action="store_true")
    args = parser.parse_args()
    exe = common.find_exe(args.exe)
    root = Path(tempfile.mkdtemp(prefix="wfs_edge_"))
    project = common.copy_fixture_to_temp(root)
    reverbs = project / "reverbs.xml"
    text, n = re.subn(r'(<PostEQBand id="4"[^>]*reverbPostEQslope=")[^"]*"', r'\g<1>4.0"', reverbs.read_text(encoding="utf-8"))
    assert n == 1
    reverbs.write_text(text, encoding="utf-8")

    app, taken = None, []
    try:
        before = set(LOGS.glob("WFS-DIY_*.log"))
        app = launch(exe, project)
        app.wait_for_oscquery()
        app.wait_for_mcp()
        c = Checker(app)
        slope = c.ok("wfs_get_parameter", {"variable": "reverbPostEQslope", "band": 4})["value"]
        c.expect("a slope of 4 loads as 1", float(slope) == 1.0, slope)
        for part in (check_tcp, lambda ch: check_addresses(ch, before), check_mcp):
            try:
                part(c)
            except Exception as error:  # noqa: BLE001 - the other parts still run
                c.fail(f"{type(error).__name__}: {error}")
        app.close()

        for kind, port in ((socket.SOCK_DGRAM, 8000), (socket.SOCK_STREAM, common.OSCQUERY_HTTP_PORT)):
            holder = socket.socket(socket.AF_INET if kind == socket.SOCK_DGRAM else socket.AF_INET6, kind)
            if kind == socket.SOCK_STREAM:      # both families, as the app's own server takes them
                holder.setsockopt(socket.IPPROTO_IPV6, socket.IPV6_V6ONLY, 0)
            if sys.platform != "win32" and kind == socket.SOCK_STREAM:  # the app has only just let go of it
                holder.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            holder.bind(("", port))
            if kind == socket.SOCK_STREAM:
                holder.listen(1)
            taken.append(holder)
        time.sleep(1.0)
        before = set(LOGS.glob("WFS-DIY_*.log"))
        app = launch(exe, project)
        app.wait_for_mcp()
        c.expect("a taken OSC port is reported", soon(lambda: "UDP port 8000 could not be opened" in log_since(before), 10.0))
        c.expect("a taken OSC Query port too",
                 soon(lambda: f"OSC Query: TCP port {common.OSCQUERY_HTTP_PORT} could not be opened" in log_since(before), 10.0))
        c.expect("the log does not claim to listen", "OSC listening" not in log_since(before))
        c.expect("the app goes on", app.alive())
        print(f"[edge] {c.passed} checks passed, {len(c.failures)} failed")
        return 1 if c.failures else 0
    except TimeoutError as error:
        print(f"[edge] app failed to start: {error}")
        return 3
    finally:
        for holder in taken:
            holder.close()
        if app is not None:
            app.close()
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
