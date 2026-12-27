"""OSC targets over TCP: a machine that is off, absent, back, or not reading
(audit 2026-12-25, network-N12, N13; the 2026-09-28 list, TCP send).

Target 1 is a listener of ours, target 2 an address nothing answers on, target 3
one that closes every connection at once, given by name.

  absent      the app starts, takes writes and answers OSCQuery (its message
              thread) without waiting for either target
  arrives     the listener starts after the app: it is connected to by itself
  framed      a value changed over MCP reaches it as one length-prefixed message
  comes back  the listener closes and opens again: connected to again, by itself
  post-EQ     a reverb post-EQ band goes out as <band, from 1> <value>
  deaf        the listener stops reading while the app has much to send: the
              app still answers at once, gives that connection up, and makes
              another
  closes      target 3 is reached by its name, tried less and less often, and
              does not fill the log

Usage:
  python tcp_target_check.py [--exe path] [--keep-temp]

Exit codes: 0 pass, 1 fail, 2 usage, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import shutil
import socket
import struct
import sys
import tempfile
import threading
import time
from pathlib import Path

import common

PORT = 19101
CLOSER_PORT = 19102
NOBODY = "10.255.255.1"
# A connection attempt or a full socket used to hold the app for two seconds or
# more. Moving the whole rig, which is how this makes traffic, holds it for up to
# half a second by itself on Windows.
HELD = 1.0
failures: list[str] = []


def report(ok: bool, what: str) -> None:
    print(f"[tcp] {'PASS' if ok else 'FAIL'}  {what}")
    if not ok:
        failures.append(what)


def target(number: int, ip: str, port: int = PORT) -> str:
    return (f'<Target id="{number}" networkTSname="T{number}" networkTSdataMode="1" networkTSip="{ip}" '
            f'networkTSport="{port}" networkTSrxEnable="0" networkTStxEnable="1" networkTSProtocol="1" networkTSqlabPatch="1"/>')


class Closer(threading.Thread):
    """Takes every connection and closes it."""

    def __init__(self) -> None:
        super().__init__(daemon=True)
        self.server = socket.create_server(("127.0.0.1", CLOSER_PORT))
        self.times: list[float] = []
        self.start()

    def run(self) -> None:
        while True:
            try:
                client, _ = self.server.accept()
            except OSError:
                return
            self.times.append(time.monotonic())
            client.close()


class Listener:
    def __init__(self) -> None:
        self.server = socket.socket()
        self.server.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 4096)
        if sys.platform != "win32":     # there it would let two listeners share the port
            self.server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self.server.bind(("127.0.0.1", PORT))
        self.server.listen(1)
        self.client: socket.socket | None = None
        self.data = b""

    def accept(self, timeout: float) -> bool:
        self.server.settimeout(timeout)
        try:
            self.client, _ = self.server.accept()
        except OSError:
            return False
        self.client.settimeout(0.05)
        return True

    def messages(self, seconds: float) -> list[bytes]:
        end, found = time.monotonic() + seconds, []
        while time.monotonic() < end:
            try:
                got = self.client.recv(65536)
                if not got:
                    break
                self.data += got
            except (socket.timeout, TimeoutError):
                pass
            while len(self.data) >= 4:
                size = struct.unpack(">I", self.data[:4])[0]
                assert 0 < size < 100000, f"framing lost: length {size}"
                if len(self.data) < 4 + size:
                    break
                found.append(self.data[4:4 + size])
                self.data = self.data[4 + size:]
        return found

    def close(self) -> None:
        if self.client:
            self.client.close()
        self.server.close()


def slowest_answer(app: common.App, seconds: float, writing: bool = True) -> float:
    longest, end, n = 0.0, time.monotonic() + seconds, 0
    while time.monotonic() < end:
        if writing:
            n += 1
            app.tool_confirmed("channels_shift", {"kinds": ["outputs", "inputs"], "dx": 0.1 if n % 2 else -0.1,
                                                  "dy": 0.1 if n % 2 else -0.1})
        start = time.monotonic()
        common.oscquery_get("/wfs/config/stage/width")
        longest = max(longest, time.monotonic() - start)
        time.sleep(0.01)
    return longest


def run(exe: Path, root: Path) -> None:
    project = common.copy_fixture_to_temp(root)
    network = project / "network.xml"
    text = network.read_text(encoding="utf-8")
    assert text.count("</Network>") == 1
    text = text.replace("</Network>", target(1, "127.0.0.1") + target(2, NOBODY) + target(3, "localhost", CLOSER_PORT) + "</Network>")
    network.write_text(text, encoding="utf-8")

    closer = Closer()
    app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
    listener = None
    try:
        app.wait_for_oscquery()
        app.wait_for_mcp()
        slowest = slowest_answer(app, 6.0)
        report(slowest < HELD, f"absent: no write or read waits for a target (slowest {slowest * 1000:.0f} ms)")

        listener = Listener()
        arrived = listener.accept(20.0)
        report(arrived, "arrives: connected to by itself")
        if not arrived:
            return
        listener.messages(0.5)

        changed = common.envelope_result(app.tool("output_eq_set_gain", {"output_id": 3, "band": 2, "value": -7.5}))
        assert not changed.get("isError"), changed
        got = listener.messages(1.5)
        want = b"/wfs/output/EQgain\0\0,iif\0\0\0\0" + struct.pack(">iif", 3, 2, -7.5)
        report(want in got, f"framed: a change arrives whole ({len(got)} message(s))")

        app.tool_confirmed("wfs_set_parameter", {"variable": "reverbPostEQgain", "band": 2, "value": -6.0})
        got = listener.messages(1.5)
        want = struct.pack(">if", 2, -6.0)
        report(any(m.startswith(b"/wfs/config/reverb/postEQgain\0") and m.endswith(want) for m in got),
               f"post-EQ: the band goes with the value ({[m[:32] for m in got]})")

        listener.close()
        time.sleep(1.5)
        listener = Listener()
        report(listener.accept(20.0), "comes back: connected to again by itself")
        # How much a system holds for a deaf peer varies: write until it is full
        deaf, slowest, again, end = listener.client, 0.0, False, time.monotonic() + 90.0
        while not again and time.monotonic() < end:
            slowest = max(slowest, slowest_answer(app, 2.0))
            again = listener.accept(0.01)
        report(slowest < HELD, f"deaf: the app answers while the target does not read (slowest {slowest * 1000:.0f} ms)")
        report(again, "deaf: given up, and connected to again")
        if not again:
            return
        fresh, listener.client, broken = listener.client, deaf, None
        try:
            whole = len(listener.messages(1.0))
        except AssertionError as error:
            whole, broken = 0, error
        report(whole > 0 and broken is None, f"deaf: what did go out is whole ({whole} messages) {broken or ''}")
        deaf.close()
        listener.client, listener.data = fresh, b""
        listener.messages(0.5)
        app.tool("output_eq_set_gain", {"output_id": 3, "band": 2, "value": -8.5})
        arrived, end = False, time.monotonic() + 10.0      # what was waiting goes first
        while not arrived and time.monotonic() < end:
            arrived = any(m.endswith(struct.pack(">iif", 3, 2, -8.5)) for m in listener.messages(0.5))
        report(arrived, "deaf: which carries the next change")
        tried = [t - closer.times[0] for t in closer.times if t - closer.times[0] < 25.0] if closer.times else []
        report(3 <= len(tried) <= 9, f"closes: reached by name, and tried less and less often ({len(tried)} times in 25 s)")
        report(app.alive(), "the app is up")
    finally:
        closer.server.close()
        if listener:
            listener.close()
        app.close()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe")
    parser.add_argument("--keep-temp", action="store_true")
    args = parser.parse_args()
    exe = common.find_exe(args.exe)
    root = Path(tempfile.mkdtemp(prefix="wfs_tcp_"))
    common.kill_stale_instances()
    try:
        run(exe, root)
    except TimeoutError as error:
        print(f"[tcp] app failed to start: {error}")
        return 3
    finally:
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)
    print("[tcp] ALL PASS" if not failures else f"[tcp] {len(failures)} FAILED")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
