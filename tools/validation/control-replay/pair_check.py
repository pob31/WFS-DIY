"""A main and a backup processor: the link and the seats, against a stand-in.

One real WFS-DIY and a mock of the other computer, which speaks wire W1 of
Documentation/redundancy-plan.md over TCP (four bytes of length, one OSC
message): /pair/hello, /pair/beat, /pair/lead, /pair/hold, /pair/ask.

  none        no role set: nothing of the pair starts (a launch as before)
  backup      the app as BACKUP under a mock main: waits, links, follows; the
              main falls silent and the backup takes over after the timeout;
              the main comes back still sending and both say two mains; asked
              to hold, the backup follows again
  backup-cmd  Take over on the backup: the main is asked to hold, the backup leads
  main        the app as MAIN over a mock backup: alone, then leading; the
              connection ends and it goes on alone; the backup comes back
              sending and both say two mains
  main-cmd    Hand over on the main: the backup is asked to lead, the main follows
  refused     a peer set to the same role, and one that speaks another version
              of the link: neither is taken
  stranger    a main that names its backup's address takes no connection from
              another one
  typo        a role that does not read at launch is said in the log, and
              nothing of the pair starts
  gate        the app as BACKUP with a show, a tablet and an OSC controller:
              waiting, it acts on what it is sent and says nothing but the
              tablet's handshake; following, it holds back what the controller
              sends and keeps the handshake; its main falls silent and it acts
              on what arrived since, not on what arrived before, then gives
              the tablet the whole state; then a silence's worth larger
              than the queue behind the gate goes by whole
  hold        the app as MAIN with a show and a tablet: sending, an edit
              reaches the tablet; it hands over and an edit reaches nobody,
              or a plain OSC target, what a controller sends is held back;
              asked to lead again, it
              leaves out what was the other's to act on and gives the tablet
              the whole state

The audio device is never the saved one: --device "type|name", or a device
that does not exist. The settings file is backed up and put back.

Usage:
  python pair_check.py --exe path [--device "Windows Audio|<endpoint>"] [--only case,case]

Exit codes: 0 pass, 1 mismatch, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import socket
import struct
import sys
import tempfile
import threading
import time
from pathlib import Path

import common
from remote_tablet_mock import MockTablet, OSC_TARGET_PORT, add_remote_target, find_dump
from unattended_check import LOG_DIR, NO_DEVICE, SETTINGS, write_settings

PORT = 8102          # not the default 8002: a real pair may be running there
LINK_VERSION = 1


# --- OSC, the little of it the link uses ------------------------------------

def _pad(raw: bytes) -> bytes:
    return raw + b"\0" * (4 - len(raw) % 4)


def encode(address: str, *args) -> bytes:
    tags, body = ",", b""
    for a in args:
        if isinstance(a, int):
            tags += "i"
            body += struct.pack(">i", a)
        else:
            tags += "s"
            body += _pad(str(a).encode("utf-8"))
    return _pad(address.encode("utf-8")) + _pad(tags.encode("utf-8")) + body


def decode(data: bytes) -> tuple[str, list]:
    def string(pos: int) -> tuple[str, int]:
        end = data.index(b"\0", pos)
        return data[pos:end].decode("utf-8"), (end + 4) & ~3
    address, pos = string(0)
    tags, pos = string(pos)
    args: list = []
    for t in tags[1:]:
        if t == "i":
            args.append(struct.unpack(">i", data[pos:pos + 4])[0])
            pos += 4
        elif t == "s":
            s, pos = string(pos)
            args.append(s)
    return address, args


# --- the other computer ------------------------------------------------------

class Peer:
    """The mock: listens as a main would, or dials as a backup would."""

    def __init__(self, as_main: bool):
        self.as_main = as_main
        self.sock: socket.socket | None = None
        self.listener: socket.socket | None = None
        self.frames: list[tuple[str, list]] = []
        self.lock = threading.Lock()
        self.beating = False
        self.sending = 1
        self.open = False
        self._stop = False
        if as_main:
            self.listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            self.listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            self.listener.bind(("127.0.0.1", PORT))
            self.listener.listen(1)
            self.listener.settimeout(0.5)
        threading.Thread(target=self._beat, daemon=True).start()

    def connect(self, timeout: float = 30.0) -> bool:
        """Wait for the app to dial (as main), or dial it (as backup)."""
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            try:
                if self.as_main:
                    s, _ = self.listener.accept()
                else:
                    s = socket.create_connection(("127.0.0.1", PORT), timeout=1.0)
                s.settimeout(0.2)
                self.sock = s
                self.open = True
                threading.Thread(target=self._read, args=(s,), daemon=True).start()
                return True
            except OSError:
                time.sleep(0.3)
        return False

    def send(self, address: str, *args) -> None:
        body = encode(address, *args)
        try:
            self.sock.sendall(struct.pack(">I", len(body)) + body)
        except OSError:
            self.open = False

    def hello(self, role: str, sending: int, fresh: int, version: int = LINK_VERSION) -> None:
        self.sending = sending
        self.send("/pair/hello", version, "mock", role, sending, fresh, 8000, 5005)

    def _beat(self) -> None:
        n = 0
        while not self._stop:
            if self.beating and self.open:
                n += 1
                self.send("/pair/beat", n, self.sending)
            time.sleep(0.02)

    def _read(self, s: socket.socket) -> None:
        buf = b""
        while not self._stop:
            try:
                chunk = s.recv(65536)
            except socket.timeout:
                continue
            except OSError:
                break
            if not chunk:
                break
            buf += chunk
            while len(buf) >= 4:
                size = struct.unpack(">I", buf[:4])[0]
                if len(buf) < 4 + size:
                    break
                frame = decode(buf[4:4 + size])
                buf = buf[4 + size:]
                if frame[0] != "/pair/beat":
                    with self.lock:
                        self.frames.append(frame)
                else:
                    self.beats = getattr(self, "beats", 0) + 1
        if s is self.sock:
            self.open = False

    def wait_frame(self, address: str, timeout: float = 8.0, first_arg=None):
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            with self.lock:
                for i, (a, args) in enumerate(self.frames):
                    if a == address and (first_arg is None or (args and args[0] == first_arg)):
                        return self.frames.pop(i)[1]
            time.sleep(0.05)
        return None

    def wait_closed(self, timeout: float = 8.0) -> bool:
        deadline = time.monotonic() + timeout
        while self.open and time.monotonic() < deadline:
            time.sleep(0.05)
        return not self.open

    def drop(self) -> None:
        try:
            self.sock.close()
        except OSError:
            pass
        self.open = False

    def close(self) -> None:
        self._stop = True
        self.drop() if self.sock else None
        if self.listener:
            self.listener.close()


class Run:
    """One launch of the app and the session log it makes."""

    def __init__(self, exe: Path, args: list[str], env: dict[str, str] | None = None,
                 wfs: Path | None = None, ai: bool = False):
        self.before = set(LOG_DIR.glob("WFS-DIY_*.log"))
        self.env = env or {}
        for k, v in self.env.items():
            os.environ[k] = v
        self.app = common.App(exe, wfs, ai_enabled=ai, extra_args=args)
        self.log: Path | None = None

    def text(self) -> str:
        if self.log is None:
            fresh = [f for f in LOG_DIR.glob("WFS-DIY_*.log") if f not in self.before]
            if fresh:
                self.log = min(fresh, key=lambda f: f.stat().st_ctime)
        return self.log.read_text(encoding="utf-8", errors="replace") if self.log else ""

    def wait(self, needle: str, timeout: float = 15.0) -> bool:
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            if needle in self.text():
                return True
            if not self.app.alive():
                return needle in self.text()
            time.sleep(0.2)
        return False

    def end(self) -> None:
        for k in self.env:
            os.environ.pop(k, None)
        if not self.app.close():
            print("[pair] WARNING: the app did not close gracefully", file=sys.stderr)
        time.sleep(1.5)


HANDSHAKE = {"/remote/ping", "/remote/heartbeat", "/remote/disconnect"}


def show_with_tablet() -> Path:
    """A copy of the fixture show with a Remote target at the mock tablet."""
    work = Path(tempfile.mkdtemp(prefix="wfs-pair-"))
    project = common.copy_fixture_to_temp(work / "work")
    add_remote_target(project)
    return common.fixture_wfs(project)


def value_of(path: str) -> float:
    return round(float(common.oscquery_get(path)[0]), 3)


def wait_value(path: str, wanted: float, timeout: float = 3.0) -> bool:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if abs(value_of(path) - wanted) < 1e-3:
            return True
        time.sleep(0.1)
    return False


def said_beyond_handshake(tablet: MockTablet, mark: int) -> list[str]:
    return sorted({a for a, _tt, _args in tablet.since(mark)} - HANDSHAKE)


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--device", default=None)
    p.add_argument("--only", default="")
    args = p.parse_args()

    exe = common.find_exe(args.exe)
    only = {c for c in args.only.split(",") if c}
    device = args.device or NO_DEVICE

    backup = Path(os.environ.get("TEMP", ".")) / "wfs-pair-settings.bak"
    shutil.copy2(SETTINGS, backup)
    base = SETTINGS.read_text(encoding="utf-8")

    failures = 0
    ran = 0

    def check(ok: bool, what: str) -> None:
        nonlocal failures
        failures += 0 if ok else 1
        print(("PASS " if ok else "FAIL ") + what, flush=True)

    def wanted(name: str) -> bool:
        return not only or name in only

    as_backup = ["--role=backup", "--peer=127.0.0.1", f"--link-port={PORT}"]
    as_main = ["--role=main", f"--link-port={PORT}"]

    try:
        common.kill_stale_instances()
        write_settings(base, device, None, open_last=False)

        if wanted("none"):
            ran += 1
            run = Run(exe, [])
            run.wait("Channels:", 30.0)
            time.sleep(2.0)
            check("Pair:" not in run.text(), "none: with no role, nothing of the pair is said or started")
            probe = socket.socket()
            probe.settimeout(1.0)
            refused = probe.connect_ex(("127.0.0.1", 8002)) != 0
            probe.close()
            check(refused, "none: nothing listens on the pair's port")
            run.end()

        if wanted("backup"):
            ran += 1
            peer = Peer(as_main=True)
            run = Run(exe, as_backup)
            check(run.wait("Pair: Backup - waiting [waiting] (launch)"), "backup: starts waiting, holding")
            check(peer.connect(), "backup: it dials its main")
            hello = peer.wait_frame("/pair/hello")
            check(hello is not None and hello[0] == LINK_VERSION and hello[2] == "backup" and hello[3] == 0 and hello[4] == 1,
                  f"backup: its hello says backup, holding, fresh ({hello})")
            peer.hello("main", sending=1, fresh=1)
            peer.beating = True
            check(run.wait("Pair: linked to 127.0.0.1"), "backup: linked")
            check(run.wait("Pair: Backup - following [following] (link up)"), "backup: follows its main")
            time.sleep(2.5)
            check("link to" not in run.text().split("(link up)")[-1], "backup: the link holds while the main beats")
            check(getattr(peer, "beats", 0) > 50, f"backup: it beats too ({getattr(peer, 'beats', 0)} in about 3 s)")

            # The main falls silent, its socket still open: only the timeout can tell
            peer.beating = False
            t0 = time.monotonic()
            check(run.wait("lost (silent for 1000 ms)", 6.0), "backup: a silent main loses the link after the timeout")
            took = time.monotonic() - t0
            check(run.wait("Pair: Backup - sending [alone] (link lost)"), "backup: it takes over, sending alone")
            check(0.8 <= took <= 2.2, f"backup: within about a second ({took:.2f} s)")
            check(peer.wait_closed(), "backup: it ends the dead connection")

            # The main comes back, still sending, and at work: neither steps down
            check(peer.connect(), "backup: it dials again")
            hello = peer.wait_frame("/pair/hello")
            check(hello is not None and hello[3] == 1 and hello[4] == 0, f"backup: now its hello says sending, at work ({hello})")
            peer.hello("main", sending=1, fresh=0)
            peer.beating = True
            check(run.wait("Pair: Two mains! [bothSending] (link up)"), "backup: two mains, until an operator chooses")

            # The operator keeps the show on the main: the backup is asked to hold
            peer.send("/pair/ask", "hold")
            check(run.wait("Pair: Backup - following [following] (asked by the other computer)"), "backup: asked to hold, it follows")
            said = peer.wait_frame("/pair/hold")
            check(said is not None, f"backup: and says that it holds ({said})")
            run.end()
            peer.close()

        if wanted("backup-cmd"):
            ran += 1
            peer = Peer(as_main=True)
            run = Run(exe, as_backup, {"WFS_TEST_PAIR_COMMAND": "takeOver@9000"})
            check(peer.connect(), "backup-cmd: it dials its main")
            peer.wait_frame("/pair/hello")
            peer.hello("main", sending=1, fresh=1)
            peer.beating = True
            check(run.wait("Pair: Backup - following [following] (link up)"), "backup-cmd: follows")
            ask = peer.wait_frame("/pair/ask", 15.0)
            check(ask == ["hold"], f"backup-cmd: Take over asks the main to hold ({ask})")
            said = peer.wait_frame("/pair/lead")
            check(said == ["takeOver"], f"backup-cmd: and says that it sends, and why ({said})")
            check(run.wait("Pair: Backup - sending [leading] (takeOver)"), "backup-cmd: the backup leads")
            peer.sending = 0
            peer.send("/pair/hold", "asked by the other computer")
            time.sleep(1.0)
            check("[bothSending]" not in run.text(), "backup-cmd: no two mains once the main holds")
            run.end()
            peer.close()

        if wanted("main"):
            ran += 1
            peer = Peer(as_main=False)
            run = Run(exe, as_main)
            check(run.wait("Pair: Main - alone [alone] (launch)"), "main: starts alone, sending")
            check(run.wait(f"listening on TCP port {PORT}"), "main: listens on the pair's port")
            check(peer.connect(), "main: a backup can dial it")
            hello = peer.wait_frame("/pair/hello")
            check(hello is not None and hello[2] == "main" and hello[3] == 1 and hello[4] == 1,
                  f"main: its hello says main, sending, fresh ({hello})")
            peer.hello("backup", sending=0, fresh=1)
            peer.beating = True
            check(run.wait("Pair: Main - sending [leading] (link up)"), "main: leads its backup")

            peer.beating = False
            peer.drop()
            check(run.wait("lost (the connection ended)", 6.0), "main: the backup going away loses the link")
            check(run.wait("Pair: Main - alone [alone] (link lost)"), "main: it goes on alone")

            # The backup had taken over and comes back sending
            check(peer.connect(), "main: the backup can dial again")
            hello = peer.wait_frame("/pair/hello")
            check(hello is not None and hello[3] == 1 and hello[4] == 0, f"main: its hello says sending, at work ({hello})")
            peer.hello("backup", sending=1, fresh=0)
            peer.beating = True
            check(run.wait("Pair: Two mains! [bothSending] (link up)"), "main: two mains")
            run.end()
            peer.close()

        if wanted("main-cmd"):
            ran += 1
            peer = Peer(as_main=False)
            run = Run(exe, as_main, {"WFS_TEST_PAIR_COMMAND": "handOver@9000"})
            check(run.wait(f"listening on TCP port {PORT}"), "main-cmd: listens")
            check(peer.connect(), "main-cmd: a backup dials it")
            peer.wait_frame("/pair/hello")
            peer.hello("backup", sending=0, fresh=1)
            peer.beating = True
            check(run.wait("Pair: Main - sending [leading] (link up)"), "main-cmd: leads")
            ask = peer.wait_frame("/pair/ask", 15.0)
            check(ask == ["lead"], f"main-cmd: Hand over asks the backup to lead ({ask})")
            said = peer.wait_frame("/pair/hold")
            check(said == ["handOver"], f"main-cmd: and says that it holds, and why ({said})")
            check(run.wait("Pair: Main - following [following] (handOver)"), "main-cmd: the main follows")
            run.end()
            peer.close()

        if wanted("refused"):
            ran += 1
            peer = Peer(as_main=False)
            run = Run(exe, as_main)
            check(run.wait(f"listening on TCP port {PORT}"), "refused: listens")
            check(peer.connect(), "refused: a peer dials")
            peer.wait_frame("/pair/hello")
            peer.hello("main", sending=1, fresh=1)
            check(run.wait("is not taken as the other computer: it is set as main"), "refused: a peer with the same role is not taken")
            check(peer.wait_closed(), "refused: and its connection is ended")
            check("[leading]" not in run.text() and "[following]" not in run.text(), "refused: the seat does not move")

            check(peer.connect(), "refused: another peer dials")
            peer.wait_frame("/pair/hello")
            peer.hello("backup", sending=0, fresh=1, version=LINK_VERSION + 1)
            check(run.wait("it speaks link version 2"), "refused: a peer that speaks another version of the link is not taken")
            check(peer.wait_closed(), "refused: and its connection is ended too")
            run.end()
            peer.close()

        if wanted("stranger"):
            ran += 1
            peer = Peer(as_main=False)
            run = Run(exe, as_main + ["--peer=10.99.99.99"])
            check(run.wait(f"listening on TCP port {PORT}"), "stranger: listens")
            check(peer.connect(), "stranger: somebody else dials")
            check(run.wait("a connection from 127.0.0.1 is refused, it is not the backup's address"),
                  "stranger: refused, and the log says who")
            check(peer.wait_closed(), "stranger: its connection is ended")
            check(peer.wait_frame("/pair/hello", 2.0) is None, "stranger: it is told nothing")
            check("[leading]" not in run.text(), "stranger: the seat does not move")
            run.end()
            peer.close()

        if wanted("typo"):
            ran += 1
            run = Run(exe, ["--role=bakcup", "--peer=127.0.0.1", "--link-timeout=1s5"])
            check(run.wait("Pair: --role=bakcup does not read, left out", 30.0), "typo: a role that does not read is said in the log")
            check(run.wait("Pair: --link-timeout=1s5 does not read, left out", 5.0), "typo: so is a timeout that does not read")
            time.sleep(1.5)
            check("this computer is the" not in run.text(), "typo: nothing of the pair starts on a guess")
            run.end()

        if wanted("gate"):
            ran += 1
            tablet = MockTablet()
            peer = None
            osc = common.OSCSender()
            run = Run(exe, as_backup, wfs=show_with_tablet())
            x, y = "/wfs/input/1/positionX", "/wfs/input/1/positionY"
            try:
                run.app.wait_for_oscquery()
                check(run.wait("Pair: this computer holds"), "gate: a backup that waits holds")
                check("Pair: gate closed" not in run.text(), "gate: and its gate is open: it has no main to follow")

                # Waiting: the tablet's handshake and nothing else
                check(tablet.wait_for(lambda msgs: any(a == "/remote/heartbeat" for a, _t, _a in msgs), 30.0) is not None,
                      "gate: waiting, it shakes hands with the tablet (ping, pong, heartbeat)")
                time.sleep(2.0)
                check(said_beyond_handshake(tablet, 0) == [],
                      f"gate: and says nothing else to it, no dump ({said_beyond_handshake(tablet, 0)[:6]})")

                # Waiting: it acts on what it is sent, as a processor alone would
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 1.5)])
                check(wait_value(x, 1.5), "gate: waiting, it acts on what a controller sends it")

                # Following: what the controller sends is held back. The main
                # is only there now: a listener open since the launch would hand
                # over a connection the backup gave up on long ago.
                peer = Peer(as_main=True)
                check(peer.connect(), "gate: it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: Backup - following [following] (link up)"), "gate: follows its main")
                check(run.wait("Pair: gate closed"), "gate: the gate closes")
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 2.5)])
                time.sleep(1.0)
                check(abs(value_of(x) - 1.5) < 1e-3, f"gate: following, what a controller sends is not acted on ({value_of(x)})")

                # The tablet's answers go by: past the timeout of a tablet that
                # does not answer (6 s), it is still a heartbeat and no new ping
                mark = tablet.mark()
                time.sleep(7.5)
                kept = {a for a, _t, _a in tablet.since(mark)}
                check(kept == {"/remote/heartbeat"}, f"gate: the tablet's answers pass the gate, the handshake holds ({sorted(kept)})")

                # The main falls silent. Sent before its last frame: the main's
                # to act on. Sent after: nobody's but this machine's.
                y_before = value_of(y)
                osc.send("/wfs/input/positionY", [("i", 1), ("f", 3.0)])
                time.sleep(0.4)
                peer.beating = False
                time.sleep(0.25)
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 4.5)])
                mark = tablet.mark()
                check(run.wait("Pair: Backup - sending [alone] (link lost)", 6.0), "gate: the main silent, the backup takes over")
                check(run.wait("Pair: gate open, 1 held message(s) acted on, 1 older left out"),
                      "gate: the gate opens on what arrived since the main was last heard")
                check(wait_value(x, 4.5), f"gate: and that is acted on ({value_of(x)})")
                check(abs(value_of(y) - y_before) < 1e-3, f"gate: what arrived before is left to the main ({value_of(y)})")
                check(run.wait("Pair: this computer sends to its targets"), "gate: the hold ends")
                check(tablet.wait_for(find_dump, 10.0, mark) is not None, "gate: the tablet gets the whole state")

                # From then on it is a processor as any
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 5.5)])
                check(wait_value(x, 5.5), "gate: then it acts on what it is sent")

                # A silence's worth larger than the queue behind the gate (4096
                # of what cannot be merged): it goes by in slices, whole, and
                # the last value sent is the one that stands. The main is back
                # first, as one at work, and the backup asked to hold.
                peer.drop()
                check(peer.connect(), "gate: the main is back")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: Two mains! [bothSending] (link up)"), "gate: two mains")
                peer.send("/pair/ask", "hold")
                check(run.wait("Pair: Backup - following [following] (asked by the other computer)"), "gate: asked to hold, it follows")
                time.sleep(0.5)
                peer.beating = False
                time.sleep(0.1)
                burst = 6000
                fast = common.OSCSender(delay=0.0)
                t0 = time.monotonic()
                for i in range(burst):
                    fast.send("/wfs/input/mutes", [("i", 1), ("i", 1), ("i", i % 2)])
                    if i % 50 == 49:
                        time.sleep(0.004)       # paced, so the system's own buffer keeps them all
                fast.send("/wfs/input/positionX", [("i", 1), ("f", 3.5)])      # inside the stage: beyond it is clamped
                fast.close()
                sent_in = time.monotonic() - t0
                check(sent_in < 0.8, f"gate: {burst} messages sent inside the silence ({sent_in:.2f} s)")
                deadline = time.monotonic() + 6.0
                while run.text().count("[alone] (link lost)") < 2 and time.monotonic() < deadline:
                    time.sleep(0.1)
                check(run.text().count("[alone] (link lost)") == 2, "gate: the main silent again, the backup takes over")
                time.sleep(0.3)
                opened = re.findall(r"gate open, (\d+) held message", run.text())
                check(len(opened) >= 2 and int(opened[-1]) > 4096,
                      f"gate: more waits behind the gate than the queue takes at once ({opened[-1] if opened else None})")
                check(wait_value(x, 3.5, 15.0), f"gate: the last of it is acted on ({value_of(x)})")
                check("ingest queue full" not in run.text(), "gate: and the queue behind the gate never overflowed")
                check("is lost" not in run.text().split("gate open")[-1], "gate: nothing of it is reported lost")
            finally:
                run.end()
                if peer is not None:
                    peer.close()
                tablet.close()
                osc.close()

        if wanted("hold"):
            ran += 1
            tablet = MockTablet()
            target = MockTablet(listen_port=OSC_TARGET_PORT)     # the show's plain OSC target; nothing pings it
            peer = Peer(as_main=False)
            osc = common.OSCSender()
            run = Run(exe, as_main, {"WFS_TEST_PAIR_COMMAND": "handOver@40000"}, wfs=show_with_tablet(), ai=True)
            x = "/wfs/input/1/positionX"
            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                check(tablet.wait_for(find_dump, 30.0) is not None, "hold: a main alone gives the tablet its state, as ever")
                check("this computer holds" not in run.text() and "gate closed" not in run.text(),
                      "hold: it neither holds nor gates")
                check(peer.connect(), "hold: a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "hold: leads")

                time.sleep(1.0)
                mark = tablet.mark()
                target_mark = target.mark()
                run.app.tool("output_position_set_x", {"output_id": 1, "value": 4.25})
                check(tablet.wait_for(lambda msgs: any(a.startswith("/remote/map/") for a, _t, _a in msgs), 3.0, mark) is not None,
                      "hold: sending, an edit reaches the tablet")
                check(target.wait_for(lambda msgs: len(msgs) > 0, 3.0, target_mark) is not None,
                      "hold: and the plain OSC target")

                # Hand over: it holds, and gates
                ask = peer.wait_frame("/pair/ask", 60.0)
                check(ask == ["lead"], f"hold: Hand over asks the backup to lead ({ask})")
                peer.sending = 1
                peer.send("/pair/lead", "asked by the other computer")
                check(run.wait("Pair: this computer holds"), "hold: the main holds")
                check(run.wait("Pair: gate closed"), "hold: and its gate closes")

                time.sleep(1.5)     # what was on its way out is out
                mark = tablet.mark()
                target_mark = target.mark()
                run.app.tool("output_position_set_x", {"output_id": 1, "value": 5.25})
                x_before = value_of(x)
                osc.send("/wfs/input/positionX", [("i", 1), ("f", x_before + 1.0)])
                time.sleep(3.0)
                check(said_beyond_handshake(tablet, mark) == [],
                      f"hold: holding, an edit reaches no tablet ({said_beyond_handshake(tablet, mark)[:6]})")
                check(target.since(target_mark) == [],
                      f"hold: nor the plain OSC target ({[a for a, _t, _a in target.since(target_mark)][:4]})")
                check(abs(value_of(x) - x_before) < 1e-3, "hold: and what a controller sends is held back")

                # Asked to lead again: what was sent while the other led stays the other's
                mark = tablet.mark()
                peer.send("/pair/ask", "lead")
                check(run.wait("Pair: Main - sending [leading] (asked by the other computer)"), "hold: asked to lead, it leads")
                check(run.wait("Pair: gate open, 0 held message(s) acted on, 1 older left out"),
                      "hold: the gate opens, leaving out what was the other's to act on")
                check(run.wait("Pair: this computer sends to its targets"), "hold: the hold ends")
                check(tablet.wait_for(find_dump, 10.0, mark) is not None, "hold: the tablet gets the whole state")
                time.sleep(0.5)
                check(abs(value_of(x) - x_before) < 1e-3, "hold: the held message was not acted on late")
                target_mark = target.mark()
                run.app.tool("output_position_set_x", {"output_id": 1, "value": 6.25})
                check(target.wait_for(lambda msgs: len(msgs) > 0, 3.0, target_mark) is not None,
                      "hold: sending again, an edit reaches the plain OSC target")
            finally:
                run.end()
                peer.close()
                tablet.close()
                target.close()
                osc.close()

    finally:
        shutil.copy2(backup, SETTINGS)
        print("[pair] settings restored", flush=True)

    print(f"RESULT: {'ALL PASS' if failures == 0 and ran else 'FAIL'} ({ran} cases, {failures} failures)", flush=True)
    return common.EXIT_PASS if failures == 0 and ran else common.EXIT_MISMATCH


if __name__ == "__main__":
    raise SystemExit(main())
