"""Two tablets at once, each on an input of its own (audit 2026-12-27, oscman-2).

Which input's parameters go out was one number for all the tablets and the
desktop: the tablet that had selected first heard nothing more of its input.
And what one tablet changed, the other was never told.

  own input     each hears of the input it has selected, not of the other's
  shared input  a value one tablet sets reaches the other, and does not come
                back to the one that set it
  positions     the same for the map, whichever input is selected
  cluster       an input of a cluster too, without an echo to the finger on it
  full dump     a resync carries the detail of the asking tablet's input

Usage:
  python two_tablets_check.py [--exe path] [--second-host ip] [--keep-temp]

--second-host: an address of this computer other than 127.0.0.1. On macOS
127.0.0.2 is none of them; its address on the network does.

Exit codes: 0 pass, 1 fail, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import shutil
import socket
import sys
import tempfile
import time
from pathlib import Path

import common
import remote_tablet_mock as mock

HOSTS = ["127.0.0.1", "127.0.0.2"]
LEVEL = "/remoteInput/attenuation"


class Tablet(mock.MockTablet):
    """One at an address of its own: the app knows a tablet by it."""

    def __init__(self, host: str) -> None:
        bound = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        bound.bind((host, 0))
        self.host = host
        self._listen_on(host)
        self.tx.sock.close()
        self.tx.sock = bound
        self.tx.addr = (host, self.tx.addr[1])

    def _listen_on(self, host: str) -> None:
        real = socket.socket

        class Here(real):       # the mock binds to 127.0.0.1
            def bind(self, address):
                super().bind((host, address[1]))

        socket.socket = Here
        try:
            super().__init__()
        finally:
            socket.socket = real

    def values(self, mark: int, address: str, channel: int) -> list[float]:
        return [round(float(a[1]), 2) for adr, _t, a in self.since(mark) if adr == address and len(a) > 1 and a[0] == channel]


def add_tablets(project: Path) -> None:
    mock.add_remote_target(project)
    net = project / "network.xml"
    text = net.read_text(encoding="utf-8")
    first = text[text.index('<Target id="1" networkTSname="mock-tablet"'):]
    first = first[:first.index("/>") + 2]
    second = first.replace('id="1"', 'id="2"', 1).replace(HOSTS[0], HOSTS[1]).replace("mock-tablet", "mock-tablet-2")
    net.write_text(text.replace(first, first + "\n      " + second, 1), encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe")
    parser.add_argument("--second-host", default=HOSTS[1])
    parser.add_argument("--keep-temp", action="store_true")
    args = parser.parse_args()
    HOSTS[1] = args.second_host
    exe = common.find_exe(args.exe)
    root = Path(tempfile.mkdtemp(prefix="wfs_tablets_"))
    project = common.copy_fixture_to_temp(root)
    add_tablets(project)
    failures: list[str] = []

    def check(ok: bool, what: str, got: object = "") -> None:
        print(f"[tablets] {'PASS' if ok else 'FAIL'}  {what}" + ("" if ok else f": {got}"))
        if not ok:
            failures.append(what)

    common.kill_stale_instances()
    a, b = Tablet(HOSTS[0]), Tablet(HOSTS[1])
    osc = common.OSCSender(delay=0.05)
    app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
    try:
        app.wait_for_oscquery()
        app.wait_for_mcp()
        for tablet in (a, b):
            if not tablet.wait_for(lambda m: any(adr == "/remote/stateComplete" for adr, _t, _a in m), timeout=20.0):
                print(f"[tablets] FAIL  no dump for {tablet.host}")
                return 1
        time.sleep(1.5)

        def select(tablet: Tablet, channel: int) -> None:
            tablet.tx.send("/remoteInput/inputNumber", [("i", channel)])
            time.sleep(0.6)

        def marks() -> tuple[int, int]:
            return a.mark(), b.mark()

        def heard(at: tuple[int, int], address: str, channel: int) -> tuple[list[float], list[float]]:
            time.sleep(0.6)
            return a.values(at[0], address, channel), b.values(at[1], address, channel)

        def moved(at: tuple[int, int]) -> tuple[list[float], list[float]]:
            """Input 5 on the map, moved by the second tablet: that one is told where
            the input went once it has let go (250 ms), into its cluster's place or
            no further than the stage."""
            b.wait_for(lambda m: any(adr == "/remoteInput/positionXY" and arg[0] == 5 for adr, _t, arg in m), timeout=3.0, mark=at[1])
            return heard(at, "/remoteInput/positionXY", 5)

        select(a, 1)
        select(b, 2)
        at = marks()
        osc.send("/wfs/input/attenuation", [("i", 1), ("f", -7.0)])
        osc.send("/wfs/input/attenuation", [("i", 2), ("f", -9.0)])
        one, two = heard(at, LEVEL, 1), heard(at, LEVEL, 2)
        check(one == ([-7.0], []), "the first tablet still hears of its input, the second does not", one)
        check(two == ([], [-9.0]), "and the other way round", two)

        # The label and the angle are on every tablet's map, for every input
        at = marks()
        osc.send("/wfs/input/rotation", [("i", 6), ("i", 90)])
        app.tool_confirmed("wfs_set_parameter", {"variable": "inputName", "channel_id": 6, "value": "Cello"})
        got = heard(at, "/remoteInput/rotation", 6)
        names = [[arg[1] for adr, _t, arg in t.since(m) if adr == "/remoteInput/inputName" and arg[0] == 6] for t, m in zip((a, b), at)]
        check(got == ([90.0], [90.0]), "an input neither is on: its angle reaches both", got)
        check(all(n and n[-1] == "Cello" for n in names), "...and its name", names)

        at = marks()
        a.tx.send("/remote/requestResync", [])
        a.wait_for(lambda m: any(adr == "/remote/stateComplete" for adr, _t, _a in m), timeout=10.0, mark=at[0])
        detail = {arg[0] for adr, _t, arg in a.since(at[0]) if adr == "/remoteInput/directivity" and arg}
        check(1 in detail, "a full dump has the detail of the input that tablet is on", detail)

        select(a, 2)
        at = marks()
        a.tx.send(LEVEL, [("i", 2), ("f", -3.0)])
        got = heard(at, LEVEL, 2)
        check(got == ([], [-3.0]), "a value one sets reaches the other, not itself", got)
        check(abs(float(common.oscquery_get("/wfs/input/2/attenuation")[0]) + 3.0) < 0.01, "and the show")

        at = marks()
        b.tx.send("/remoteInput/positionXY", [("i", 5), ("f", 1.25), ("f", 2.5)])
        got = moved(at)
        check(got[0] != [] and got[0][-1] == 1.25, "so does a move on the map", got)
        check(got[1] == [1.25], "...and the tablet that made it is told once where the input went", got)

        _, reply = app.tool_confirmed("wfs_set_parameter", {"variable": "inputCluster", "channel_id": 5, "value": 3})
        time.sleep(0.5)
        check(float(common.oscquery_get("/wfs/input/5/cluster")[0]) == 3, "(set-up) input 5 is in cluster 3", str(reply)[:200])
        at = marks()
        b.tx.send("/remoteInput/positionXY", [("i", 5), ("f", 1.75), ("f", 2.0)])
        got = moved(at)
        check(got[1] == [1.75] and got[0] != [] and got[0][-1] == 1.75, "...of an input in a cluster as well", (got, str(reply)[:200]))
        print(f"[tablets] {'OK' if not failures else str(len(failures)) + ' failed'}")
        return 1 if failures else 0
    except TimeoutError as error:
        print(f"[tablets] app failed to start: {error}")
        return 3
    finally:
        osc.close()
        a.close()
        b.close()
        app.close()
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
