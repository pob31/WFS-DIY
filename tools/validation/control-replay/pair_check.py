"""A main and a backup processor: the link and the seats, against a stand-in.

One real WFS-DIY and a mock of the other computer, which speaks wire W1 of
Documentation/redundancy-plan.md over TCP (four bytes of length, one OSC
message): /pair/hello, /pair/beat, /pair/lead, /pair/hold, /pair/ask, and
the stream's records, /pair/osc.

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
  follow      the app as BACKUP under a mock main that streams: a record is
              acted on, with or without the copy the controller sent here; a
              record seen twice is acted on once and a missing one is said;
              at takeover, what the stream brought is not acted on again, what
              it did not bring is, and what is too old is left out
  lead        the app as MAIN over a mock backup: each control message it
              acts on goes down once, as it came; a bundle whole; a burst on
              one value, merged; never the tablet's handshake; nothing once it
              has handed over
  busy        the app's message thread is held for 2.5 s, as when a show is
              opened: as MAIN and as BACKUP, the link holds, the beats go on
              and say for how long it has not run, and no seat moves
  stalled     the app as BACKUP under a mock main that is there and acts on
              nothing, then dies: the log says so, nothing takes over
              meanwhile, and what arrived since the main last acted is acted on
  mend        the app as a MAIN that follows: a break mended at once leaves it
              following, and it says records may be missing
  mirror      local edits (stage R4), made here through the assistant's
              interface: as MAIN, an edit goes to the backup as a change of
              the tree, a message from the network does not; as BACKUP, a
              change the main sends is applied, and an edit made here goes up
  seat        the whole show (stage R5): as MAIN, the show goes to the backup
              when the link comes up, when it is asked for and when the
              channels change; as BACKUP, a show in step writes nothing, one
              that differs is taken value by value, one with other channels
              whole, and what could not be followed is asked for again
  processing  processing runs with the leader's (stage R6): as BACKUP with no
              audio device, a start asked by the main is tried, and the main
              is told that it did not take; with --device, as MAIN a start and
              a stop at the screen are told and are in the show it sends, and
              as BACKUP the engine starts and stops with the main's
  note        a MIDI note that recalls a snapshot: as BACKUP it goes up, marked
              as one, and is recalled here when the main falls silent just then;
              as MAIN the backup's is acted on, and not when this computer has a
              MIDI input of its own (with the virtual MIDI driver only)
  step        the same show on both (stage R5): as MAIN, twice a second a
              number for each section of its show, which changes with the
              section and with nothing else, and the list of its media files;
              as BACKUP, the same show is said to be the same, a difference
              seen twice at rest is said and mended by the main's show, one
              that the show cannot mend is asked for once, a media file it
              lacks is said
  w2          the pair for its controllers (stage R7): /wfs/pair/* over
              OSCQuery says what this computer is, linked or not, and what the
              one that follows says; each computer tells the other where it
              takes its control messages; /wfs/pair/takeOver, handOver and
              realign over OSC do what the buttons do, and are refused where
              the buttons would be; a computer with no role says so
  w3          the pair for the tablets (stage R7): /remote/pair after every
              ping and heartbeat and on a change, from a backup that waits,
              follows and takes over, with what it is and its alarm; never
              from a computer with no role
  w4          the pair for Go.dot (stage R7): the processor that sends tells
              Go.dot where the other one takes its control messages, after its
              declare and every ten seconds, and takes Go.dot's answer; one
              that follows says nothing to Go.dot; a Go.dot that never answers
              is said to be an older one
  export      the second seat: a cue asked for at the screen of the computer
              that follows is passed to the one that sends, which writes it
              into Go.dot and says back what came of it; a snapshot's cue is
              not written from another show's folder
  presses     the second seat: what is pressed at this computer's screen is
              said to the other one, each control as its place in the window
              (the tab, the channel it shows, the way down to the control),
              several times a second while it is held and once when it is let
              go; what the other one says is found again on this screen, a
              marker by its input, and let go when it stops being said
  stall       the app as MAIN over a mock backup that stops reading: the main
              goes on with the show and gives the link up by itself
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
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

import common
from remote_tablet_mock import MockTablet, OSC_TARGET_PORT, add_remote_target, find_dump
from unattended_check import LOG_DIR, NO_DEVICE, SETTINGS, set_value, write_settings

PORT = 8102          # not the default 8002: a real pair may be running there
LINK_VERSION = 2


# --- OSC, the little of it the link uses ------------------------------------

def _pad(raw: bytes) -> bytes:
    return raw + b"\0" * (4 - len(raw) % 4)


def encode(address: str, *args) -> bytes:
    tags, body = ",", b""
    for a in args:
        if isinstance(a, int):
            tags += "i"
            body += struct.pack(">i", a)
        elif isinstance(a, (bytes, bytearray)):
            tags += "b"
            body += struct.pack(">i", len(a)) + bytes(a) + b"\0" * (-len(a) % 4)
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
        elif t == "b":
            size = struct.unpack(">i", data[pos:pos + 4])[0]
            args.append(data[pos + 4:pos + 4 + size])
            pos += 4 + ((size + 3) & ~3)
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
        self.acted_at: float | None = None  # set: beats say the message thread last ran then (a machine held up)
        self.beat_times: list[float] = []   # when each of the app's beats came
        self.beat_ages: list[int] = []      # and what it said of the app's message thread
        self.reading = True         # False: the socket stays open and nothing more is read
        self.sending = 1
        self.open = False
        self._stop = False
        threading.Thread(target=self._beat, daemon=True).start()

    def listen(self) -> None:
        """A main that can be reached. Only while it is meant to be: a
        listener left open takes the app's connections into its queue with
        nobody to answer them, the app gives each up after two seconds, and
        the next accept hands over one of those. A main that is down refuses."""
        if self.listener is None:
            self.listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            self.listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            self.listener.bind(("127.0.0.1", PORT))
            self.listener.listen(1)
            self.listener.settimeout(0.5)

    def unlisten(self) -> None:
        if self.listener is not None:
            self.listener.close()
            self.listener = None

    def connect(self, timeout: float = 30.0) -> bool:
        """Wait for the app to dial (as main), or dial it (as backup). As
        main it listens for that long and no longer."""
        deadline = time.monotonic() + timeout
        if self.as_main:
            self.listen()
        try:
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
        finally:
            self.unlisten()

    def send(self, address: str, *args) -> None:
        body = encode(address, *args)
        try:
            self.sock.sendall(struct.pack(">I", len(body)) + body)
        except OSError as e:
            if self.open:
                self.ended = f"send of {address}: {type(e).__name__} {e}"
            self.open = False

    def record(self, counter: int, inner: bytes, sender: str = "127.0.0.1", sender_port: int = 0,
               port: int = common.OSC_UDP_PORT, tcp: int = 0) -> None:
        """One record of the stream, as a leader sends it."""
        self.send("/pair/osc", counter, sender, sender_port, port, tcp, inner)

    def records(self) -> list[list]:
        """The records received so far: [counter, sender, sender port, port, tcp, bytes]."""
        with self.lock:
            return [args for a, args in self.frames if a == "/pair/osc"]

    def hello(self, role: str, sending: int, fresh: int, version: int = LINK_VERSION) -> None:
        self.sending = sending
        self.send("/pair/hello", version, "mock", role, sending, fresh, 8000, 5005)

    def _beat(self) -> None:
        n = 0
        while not self._stop:
            if self.beating and self.open:
                n += 1
                if self.acted_at is None:
                    self.send("/pair/beat", n, self.sending)
                else:
                    self.send("/pair/beat", n, self.sending, int((time.monotonic() - self.acted_at) * 1000))
            time.sleep(0.02)

    def _read(self, s: socket.socket) -> None:
        buf = b""
        while not self._stop:
            if not self.reading:
                time.sleep(0.05)
                continue
            try:
                chunk = s.recv(65536)
            except socket.timeout:
                continue
            except OSError as e:
                self.ended = getattr(self, "ended", None) or f"recv: {type(e).__name__} {e}"
                break
            if not chunk:
                self.ended = getattr(self, "ended", None) or "recv: the app closed the connection"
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
                    self.beat_times.append(time.monotonic())
                    self.beat_ages.append(frame[1][2] if len(frame[1]) > 2 else -1)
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
        self.unlisten()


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


HANDSHAKE = {"/remote/ping", "/remote/heartbeat", "/remote/disconnect", "/remote/pair"}


def tree_changes(peer: "Peer") -> list[bytes]:
    """Every change of every /pair/tree batch received so far."""
    out = []
    with peer.lock:
        batches = [args[1] for a, args in peer.frames if a == "/pair/tree"]
    for batch in batches:
        pos = 0
        while pos + 4 <= len(batch):
            size = struct.unpack(">I", batch[pos:pos + 4])[0]
            out.append(batch[pos + 4:pos + 4 + size])
            pos += 4 + size
    return out


def change_of(peer: "Peer", prop: str, value: float, timeout: float = 4.0) -> bytes | None:
    """The change that sets that property to that value, once it has come."""
    name = prop.encode() + b"\0"
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        for change in tree_changes(peer):
            if name in change and (struct.pack("<d", value) in change or struct.pack("<f", value) in change):
                return change
        time.sleep(0.1)
    return None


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

        if wanted("path2"):
            # The main stops answering on the connection there is and is found at
            # once on another (two network paths): no seat moves
            ran += 1
            peer = Peer(as_main=True)
            run = Run(exe, as_backup)
            check(peer.connect(), "path2: it dials its main")
            peer.wait_frame("/pair/hello")
            peer.hello("main", sending=1, fresh=1)
            peer.beating = True
            check(run.wait("[following] (link up)"), "path2: follows")
            time.sleep(2.5)
            peer.listen()               # the other path is there ...
            silent = peer.sock
            peer.beating = False        # ... and this one swallows everything
            check(peer.connect(6.0), "path2: silent, it dials again at once")
            peer.hello("main", sending=1, fresh=0)
            peer.beating = True
            silent.close()
            time.sleep(1.5)
            text = run.text()
            check("[alone]" not in text and "Two mains" not in text, "path2: the backup never took over")
            check(run.wait("the connection broke and was made again"), "path2: it goes on following, on the new connection")
            run.end()
            peer.close()

        if wanted("late-main"):
            # A backup that was told to take over, its main switched on later
            ran += 1
            peer = Peer(as_main=True)
            run = Run(exe, as_backup, {"WFS_TEST_PAIR_COMMAND": "takeOver@3000"})
            check(run.wait("Pair: Backup - sending [alone] (takeOver)"), "late-main: with no main, told to take over, it sends")
            check(peer.connect(), "late-main: the main is switched on")
            hello = peer.wait_frame("/pair/hello")
            check(hello is not None and hello[3] == 1 and hello[4] == 0, f"late-main: its hello says sending, at work ({hello})")
            peer.hello("main", sending=1, fresh=1)
            peer.beating = True
            check(run.wait("Pair: Backup - sending [leading] (link up)"), "late-main: it keeps the show")
            run.end()
            peer.close()

        if wanted("spare"):
            # A third computer dials the same main, for as long as the pair is linked
            ran += 1
            peer = Peer(as_main=False)
            probe = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
            probe.connect(("192.0.2.1", 9))         # sends nothing: which address of this computer is not loopback
            elsewhere = probe.getsockname()[0]
            probe.close()
            run = Run(exe, as_main)
            check(peer.connect(), "spare: the backup dials")
            peer.hello("backup", sending=0, fresh=1)
            peer.beating = True
            check(run.wait("[leading] (link up)"), "spare: the main leads")
            waiting = []
            for _ in range(6):          # each gives up after a while and tries again
                s = socket.create_connection((elsewhere, PORT), timeout=1.0)
                waiting.append(s)
                time.sleep(0.4)
            check(peer.open and "link to" not in run.text().split("(link up)")[-1], "spare: the pair's link stands")
            peer.drop()
            for s in waiting:
                s.close()
            t0 = time.monotonic()
            again = Peer(as_main=False)
            check(again.connect(), "spare: the backup dials again")
            again.hello("backup", sending=0, fresh=1)
            again.beating = True
            hello = again.wait_frame("/pair/hello", 5.0)
            check(hello is not None and time.monotonic() - t0 < 5.0, f"spare: and is linked again at once ({hello})")
            run.end()
            peer.close()
            again.close()

        if wanted("bundle"):
            # What a controller sends in a bundle, and rows that are this computer's
            ran += 1
            peer = Peer(as_main=True)
            run = Run(exe, as_backup, wfs=show_with_tablet())
            try:
                check(peer.connect(), "bundle: it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "bundle: follows")
                time.sleep(2.0)
                inner = encode("/wfs/pair/takeOver")
                other = encode("/wfs/input/positionX", 1, 2.5)
                bundle = b"#bundle\0" + struct.pack(">Q", 1) + b"".join(struct.pack(">I", len(m)) + m for m in (other, inner))
                sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
                sock.sendto(bundle, ("127.0.0.1", common.OSC_UDP_PORT))
                sock.close()
                check(run.wait("Pair: takeOver asked over the network", 5.0) and run.wait("[leading] (takeOver)", 5.0),
                      "bundle: takeOver in a bundle is acted on by the one that follows")
            finally:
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
            check(run.wait(f"it speaks link version {LINK_VERSION + 1}"), "refused: a peer that speaks another version of the link is not taken")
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
                check(kept == {"/remote/heartbeat", "/remote/pair"},
                      f"gate: the tablet's answers pass the gate, the handshake holds ({sorted(kept)})")

                # The main falls silent. Sent well before its last frame and
                # never in its stream (z): the main's to act on, left out.
                # Sent after (x): nobody's but this machine's.
                z = "/wfs/input/1/positionZ"
                z_before = value_of(z)
                osc.send("/wfs/input/positionZ", [("i", 1), ("f", z_before + 1.0)])
                time.sleep(1.4)
                peer.beating = False
                time.sleep(0.25)
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 4.5)])
                mark = tablet.mark()
                check(run.wait("Pair: Backup - sending [alone] (link lost)", 6.0), "gate: the main silent, the backup takes over")
                check(run.wait("Pair: gate open, 1 held message(s) acted on, 2 older left out"),
                      "gate: the gate opens on what arrived since the main was last heard, not on the two before")
                check(wait_value(x, 4.5), f"gate: and that is acted on ({value_of(x)})")
                check(abs(value_of(z) - z_before) < 1e-3, f"gate: what arrived well before is left to the main ({value_of(z)})")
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
                burst = 5200
                fast = common.OSCSender(delay=0.0)
                t0 = time.monotonic()
                for i in range(burst):
                    fast.send("/wfs/input/mutes", [("i", 1), ("i", 1), ("i", i % 2)])
                    if i % 100 == 99:
                        time.sleep(0.003)       # paced, so the system's own buffer keeps them all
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

        if wanted("follow"):
            ran += 1
            peer = None
            osc = common.OSCSender()
            run = Run(exe, as_backup, wfs=show_with_tablet())
            x, y, z = (f"/wfs/input/1/position{a}" for a in "XYZ")
            msg = common.encode_message
            try:
                run.app.wait_for_oscquery()
                peer = Peer(as_main=True)
                check(peer.connect(), "follow: it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "follow: follows, its gate closed")

                # A record with the copy the controller sent here, and one without
                a = msg("/wfs/input/positionX", [("i", 1), ("f", 1.5)])
                osc.send_raw(a)
                time.sleep(0.3)
                check(abs(value_of(x) - 1.5) > 1e-3, "follow: the controller's own copy is not acted on")
                peer.record(1, a)
                check(wait_value(x, 1.5), f"follow: the record of it is ({value_of(x)})")
                peer.record(2, msg("/wfs/input/positionY", [("i", 1), ("f", 2.5)]))
                check(wait_value(y, 2.5), "follow: a record is acted on without a copy of this machine's own")

                # A bundle whole
                bundle = b"#bundle\0" + struct.pack(">q", 1)
                for inner in (msg("/wfs/input/positionX", [("i", 1), ("f", 1.75)]),
                              msg("/wfs/input/positionY", [("i", 1), ("f", 2.75)])):
                    bundle += struct.pack(">i", len(inner)) + inner
                peer.record(3, bundle)
                check(wait_value(x, 1.75) and wait_value(y, 2.75), "follow: a bundle in a record is acted on whole")

                # Seen twice: once. One missing: said.
                peer.record(3, msg("/wfs/input/positionX", [("i", 1), ("f", 5.0)]))
                time.sleep(0.5)
                check(abs(value_of(x) - 1.75) < 1e-3, "follow: a record seen already is not acted on again")
                peer.record(5, msg("/wfs/input/positionX", [("i", 1), ("f", 2.0)]))
                check(wait_value(x, 2.0), "follow: the stream goes on after a missing record")
                check(run.wait("Pair: 1 record(s) of the other computer's stream are missing", 5.0),
                      "follow: and the log says one is missing")

                # Not this machine's seat to act on a record once it leads: at
                # takeover, three messages the controller sent both machines.
                #   old    before the one below, never in the stream: the main
                #          acts in the order of arrival, so it was dealt with
                #          there, and goes with the record that follows it
                #   done   in the stream: acted on once, by the record
                #   late   just before the main fell silent, not in the stream:
                #          the main never got to it, this machine does
                z_before = value_of(z)
                osc.send("/wfs/input/positionZ", [("i", 1), ("f", z_before + 1.0)])        # old
                time.sleep(1.2)
                done = msg("/wfs/input/positionX", [("i", 1), ("f", 3.0)])
                osc.send_raw(done)
                time.sleep(0.05)
                peer.record(6, done)
                check(wait_value(x, 3.0), "follow: the record is acted on")
                osc.send("/wfs/input/positionY", [("i", 1), ("f", 3.25)])                  # late
                time.sleep(0.1)
                peer.beating = False
                check(run.wait("Pair: Backup - sending [alone] (link lost)", 6.0), "follow: the main silent, the backup takes over")
                check(run.wait("Pair: gate open, 1 held message(s) acted on, 0 older left out"),
                      "follow: one message goes by: the one the stream did not bring, not the one it did, not the old one")
                check(wait_value(y, 3.25), f"follow: the late one is acted on ({value_of(y)})")
                check(abs(value_of(z) - z_before) < 1e-3, f"follow: the old one is not ({value_of(z)})")
                check(abs(value_of(x) - 3.0) < 1e-3, "follow: the one the stream brought stands as it was")

                # The main is back, both send: a record is not this machine's to take
                peer.drop()
                check(peer.connect(), "follow: the main is back")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: Two mains! [bothSending] (link up)"), "follow: two mains")
                peer.record(7, msg("/wfs/input/positionX", [("i", 1), ("f", 0.5)]))
                time.sleep(0.6)
                check(abs(value_of(x) - 3.0) < 1e-3, "follow: while it sends, it takes no record")

                # Asked to hold, it follows again and takes the stream where it is
                peer.send("/pair/ask", "hold")
                check(run.wait("Pair: Backup - following [following] (asked by the other computer)"), "follow: asked to hold, it follows")
                peer.record(8, msg("/wfs/input/positionX", [("i", 1), ("f", 0.25)]))
                check(wait_value(x, 0.25), "follow: and takes the stream again")

                # A break mended at once (the backup dials again the moment
                # the connection ends, and the main is there): not a takeover.
                # It says on the new connection that it holds, and goes on
                # following. The new connection's stream counts from its own
                # start, lower than the last one seen.
                links = run.text().count("Pair: linked to")
                time.sleep(2.2)         # a connection that has lasted: its end is a break, not a refusal
                peer.listen()           # the main is there: it is only the connection that breaks
                peer.beating = False
                peer.drop()
                check(run.wait("lost (the connection ended); another is made already", 6.0),
                      "follow: the connection breaks and is made again at once")
                check(peer.connect(), "follow: the main takes it")
                hello = peer.wait_frame("/pair/hello")
                check(hello is not None and hello[3] == 0, f"follow: on it the backup says that it holds ({hello})")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                deadline = time.monotonic() + 8.0
                while run.text().count("Pair: linked to") <= links and time.monotonic() < deadline:
                    time.sleep(0.1)
                after = run.text().split("another is made already")[-1]
                check("Pair: linked to" in after and "[alone]" not in after and "gate open" not in after,
                      "follow: linked again without having taken over")
                peer.record(1, msg("/wfs/input/positionX", [("i", 1), ("f", 0.75)]))
                check(wait_value(x, 0.75), "follow: a new connection's records are taken from its first, whatever its counter")

                # The same break with nobody at the other end: two seconds
                # without a hello, and it is a main lost after all
                time.sleep(2.2)
                peer.listen()           # something takes the connection, and says nothing
                peer.beating = False
                peer.drop()
                check(run.wait("lost (the connection ended, and the one after it)", 8.0),
                      "follow: a connection made again that says nothing is given up, and the link is lost")
                deadline = time.monotonic() + 4.0
                while run.text().count("[alone] (link lost)") < 2 and time.monotonic() < deadline:
                    time.sleep(0.1)
                check(run.text().count("[alone] (link lost)") == 2, "follow: the backup takes over then")
            finally:
                run.end()
                if peer is not None:
                    peer.close()
                osc.close()

        if wanted("lead"):
            ran += 1
            tablet = MockTablet()
            peer = Peer(as_main=False)
            osc = common.OSCSender()
            run = Run(exe, as_main, {"WFS_TEST_PAIR_COMMAND": "handOver@40000"}, wfs=show_with_tablet())
            x = "/wfs/input/1/positionX"
            msg = common.encode_message
            try:
                run.app.wait_for_oscquery()
                check(tablet.wait_for(find_dump, 30.0) is not None, "lead: the tablet is connected")

                # Alone: nothing to stream to
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 1.0)])
                check(wait_value(x, 1.0), "lead: alone, it acts on what it is sent")

                check(peer.connect(), "lead: a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "lead: leads")
                time.sleep(0.5)
                check(peer.records() == [], "lead: nothing of before the link goes down it")

                # One message, one record, as it came
                a = msg("/wfs/input/positionX", [("i", 1), ("f", 2.5)])
                osc.send_raw(a)
                check(wait_value(x, 2.5), "lead: it acts on a message")
                time.sleep(0.3)
                got = peer.records()

                def counted():
                    # Everything that counts, in the order it came: records of the stream, and
                    # whatever else the main sends of its own accord (the list of its media files)
                    with peer.lock:
                        return [args[0] for adr, args in peer.frames
                                if adr in ("/pair/osc", "/pair/seat", "/pair/cmd", "/pair/file", "/pair/tree")]

                check(len(got) == 1 and counted() == list(range(1, len(counted()) + 1)) and got[0][1] == "127.0.0.1"
                      and got[0][3] == common.OSC_UDP_PORT and got[0][4] == 0 and got[0][5] == a,
                      f"lead: and sends one record of it: the next counter, the sender, the port, UDP, "
                      f"the bytes ({[r[:5] for r in got]}; counters {counted()})")
                check(got and got[0][2] == osc.sock.getsockname()[1],
                      f"lead: with the port it was sent from ({got[0][2] if got else None})")

                # A bundle whole
                bundle = b"#bundle\0" + struct.pack(">q", 1)
                for inner in (msg("/wfs/input/positionX", [("i", 1), ("f", 1.75)]),
                              msg("/wfs/input/positionY", [("i", 1), ("f", 2.75)])):
                    bundle += struct.pack(">i", len(inner)) + inner
                osc.send_raw(bundle)
                check(wait_value(x, 1.75), "lead: it acts on a bundle")
                time.sleep(0.3)
                got = peer.records()
                check(len(got) == 2 and got[1][0] > got[0][0] and got[1][5] == bundle, "lead: and sends it whole, as one record")

                # A burst on one value: merged before it is acted on, so fewer
                # records than messages, and the last value last
                fast = common.OSCSender(delay=0.0)
                for i in range(300):
                    fast.send("/wfs/input/positionX", [("i", 1), ("f", round(-3.0 + i * 0.01, 2))])
                last = msg("/wfs/input/positionX", [("i", 1), ("f", -0.01)])
                fast.close()
                check(wait_value(x, -0.01), "lead: it acts on a burst")
                time.sleep(0.4)
                got = peer.records()
                check(2 < len(got) < 302 and got[-1][5] == last,
                      f"lead: a burst on one value goes down merged, its last value last ({len(got) - 2} records for 300 messages)")
                check(counted() == list(range(1, len(counted()) + 1)), f"lead: the counter goes up by one ({len(counted())} counted)")

                # Records larger than the link's send buffer takes at once: none
                # lost, none out of order, each one whole
                before = len(peer.records())
                big = [msg("/x/pad", [("i", i), ("s", chr(48 + i % 75) * 1200)]) for i in range(1500)]
                fast = common.OSCSender(delay=0.0)
                for i, datagram in enumerate(big):
                    fast.send_raw(datagram)
                    if i % 40 == 39:
                        time.sleep(0.004)
                fast.close()
                deadline = time.monotonic() + 15.0
                while len(peer.records()) < before + len(big) and time.monotonic() < deadline:
                    time.sleep(0.1)
                got = peer.records()
                check([r[5] for r in got[before:]] == big,
                      f"lead: 1500 records of 1.2 kB arrive whole and in order ({len(got) - before} of {len(big)})")
                check("link closed" not in run.text() and "lost" not in run.text().split("(link up)")[-1],
                      "lead: and the link holds through them")

                # The tablet's handshake has gone on all along: never in the stream
                inner_addresses = {r[5].split(b"\0", 1)[0].decode() for r in got}
                check(not any(adr.startswith("/remote/") for adr in inner_addresses),
                      f"lead: the tablet's handshake is not in the stream ({sorted(inner_addresses)})")

                # Handed over: it follows, and streams nothing
                ask = peer.wait_frame("/pair/ask", 60.0)
                check(ask == ["lead"], "lead: Hand over")
                peer.sending = 1
                peer.send("/pair/lead", "asked by the other computer")
                check(run.wait("Pair: gate closed"), "lead: it follows")
                count = len(peer.records())
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 0.75)])
                time.sleep(0.8)
                check(len(peer.records()) == count, "lead: following, it streams nothing")
            finally:
                run.end()
                peer.close()
                tablet.close()
                osc.close()

        if wanted("busy"):
            for role_args, peer_role, sending, seat in ((as_main, "backup", 0, "Main - sending [leading] (link up)"),
                                                        (as_backup, "main", 1, "Backup - following [following] (link up)")):
                ran += 1
                who = role_args[0].split("=")[1]
                peer = Peer(as_main=(who == "backup"))
                run = Run(exe, role_args, {"WFS_TEST_PAIR_STALL": "2500@20000"})
                try:
                    check(peer.connect(40.0), f"busy ({who}): the link is made")
                    peer.wait_frame("/pair/hello")
                    peer.hello(peer_role, sending=sending, fresh=1 - sending)
                    peer.beating = True
                    check(run.wait("Pair: " + seat, 20.0), f"busy ({who}): its seat")
                    check("TEST: the message thread is held" not in run.text(),
                          f"busy ({who}): the seat was taken before the hold (else this case tests nothing)")
                    check(run.wait("TEST: the message thread runs again", 60.0), f"busy ({who}): the message thread was held and runs again")
                    time.sleep(2.5)     # past whatever the app's own windows do when it runs again
                    text = run.text()
                    held = text.split("TEST: the message thread is held")[-1]
                    check("lost" not in held and "[alone]" not in held and "[bothSending]" not in held,
                          f"busy ({who}): the link holds and no seat moves")
                    gaps = [b - a for a, b in zip(peer.beat_times, peer.beat_times[1:])][5:] or [99.0]
                    check(max(gaps) < 0.5, f"busy ({who}): the beats go on all the while (longest gap {max(gaps):.2f} s)")
                    ages = peer.beat_ages or [-1]
                    check(max(ages) > 2000 and min(ages[-25:]) < 300,
                          f"busy ({who}): and say how long the message thread has not run "
                          f"(up to {max(ages)} ms, {min(ages[-25:])} ms in the last half second)")
                finally:
                    run.end()
                    peer.close()

        if wanted("busy"):
            # The hello does not wait for the message thread either: a main that
            # appears while the backup's is held is answered at once
            ran += 1
            peer = None
            run = Run(exe, as_backup, {"WFS_TEST_PAIR_STALL": "6000@2000"})
            try:
                check(run.wait("TEST: the message thread is held", 40.0), "busy (hello): the message thread is held")
                peer = Peer(as_main=True)
                check(peer.connect(5.0), "busy (hello): the backup dials a main that appears meanwhile")
                hello = peer.wait_frame("/pair/hello", 1.5)
                check(hello is not None and hello[2] == "backup" and hello[3] == 0 and hello[4] == 1,
                      f"busy (hello): and says hello at once: backup, holding, fresh ({hello})")
                check("TEST: the message thread runs again" not in run.text(), "busy (hello): with its message thread still held")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: Backup - following [following] (link up)", 15.0),
                      "busy (hello): it takes its seat when the message thread runs again")
                check("Pair: link to" not in run.text(), "busy (hello): on that same connection")
            finally:
                run.end()
                if peer is not None:
                    peer.close()

        if wanted("busy"):
            # A hello that came while the message thread was held is not "no hello":
            # the connection is made just before the hold, the main says hello during
            # it, and the hold lasts longer than the two seconds a connection is given
            # to say one. (The watchdog used to judge by what this thread had got to,
            # and dropped the good connection the moment it ran again.)
            import datetime
            ran += 1
            peer = None
            hold_at_ms = 16000
            run = Run(exe, as_backup, {"WFS_TEST_PAIR_STALL": f"2700@{hold_at_ms}"})
            try:
                check(run.wait("Pair: Backup - waiting [waiting] (launch)", 30.0), "busy (late hello): waits for its main")
                stamp = re.search(r"\[(\d{4}-\d\d-\d\d \d\d:\d\d:\d\d\.\d{3})\] \[INFO\] Pair: Backup - waiting", run.text())
                check(stamp is not None, "busy (late hello): the moment it started is in its log")
                if stamp is not None:
                    started = datetime.datetime.strptime(stamp.group(1), "%Y-%m-%d %H:%M:%S.%f")
                    hold = started + datetime.timedelta(milliseconds=hold_at_ms)
                    # The connection in the second and a half before the hold (the backup
                    # dials once a second); no hello yet
                    wait = (hold - datetime.timedelta(milliseconds=1500) - datetime.datetime.now()).total_seconds()
                    check(wait > 0, f"busy (late hello): in time to connect before the hold ({wait:.1f} s)")
                    time.sleep(max(0.0, wait))
                    peer = Peer(as_main=True)
                    connected = peer.connect(1.4)
                    check(connected and "TEST: the message thread is held" not in run.text(),
                          "busy (late hello): the backup dials its main just before its message thread is held")
                    check(run.wait("TEST: the message thread is held", 5.0), "busy (late hello): then it is held")
                    peer.hello("main", sending=1, fresh=0)
                    peer.beating = True
                    check(run.wait("TEST: the message thread runs again", 8.0), "busy (late hello): for longer than a hello is waited for")
                    check(run.wait("Pair: Backup - following [following] (link up)", 6.0),
                          "busy (late hello): the hello that came meanwhile is taken: it follows")
                    time.sleep(1.0)
                    check("no hello came on it" not in run.text() and "Pair: link to" not in run.text(),
                          "busy (late hello): on that same connection, which was not dropped for want of a hello")
            finally:
                run.end()
                if peer is not None:
                    peer.close()

        if wanted("stalled"):
            ran += 1
            peer = None
            osc = common.OSCSender()
            run = Run(exe, as_backup, wfs=show_with_tablet())
            x = "/wfs/input/1/positionX"
            try:
                run.app.wait_for_oscquery()
                peer = Peer(as_main=True)
                check(peer.connect(), "stalled: it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "stalled: follows")
                time.sleep(1.0)

                # The main is there (it beats) and acts on nothing from now on
                peer.acted_at = time.monotonic()
                time.sleep(0.3)
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 1.1)])
                check(run.wait("Pair: the other computer is there but has acted on nothing for", 6.0),
                      "stalled: the log says that the main is there and acts on nothing")
                check("[alone]" not in run.text() and abs(value_of(x) - 1.1) > 1e-3,
                      "stalled: nothing takes over by itself, and what the controller sent waits")

                # It dies. What arrived since it last acted is this machine's,
                # however long ago that was
                peer.beating = False
                check(run.wait("Pair: Backup - sending [alone] (link lost)", 6.0), "stalled: the main gone, the backup takes over")
                check(run.wait("Pair: gate open, 1 held message(s) acted on"),
                      "stalled: the gate opens from the moment the main last acted")
                check(wait_value(x, 1.1), f"stalled: and what arrived since is acted on ({value_of(x)})")
            finally:
                run.end()
                if peer is not None:
                    peer.close()
                osc.close()

        if wanted("mend"):
            ran += 1
            peer = Peer(as_main=False)
            run = Run(exe, as_main)
            try:
                check(run.wait(f"listening on TCP port {PORT}"), "mend: listens")
                check(peer.connect(), "mend: a backup that carries the show dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: Main - following [following] (link up)"), "mend: the fresh main follows")
                time.sleep(2.3)

                # The connection breaks and the backup dials again at once
                peer.beating = False
                peer.drop()
                check(peer.connect(2.0), "mend: the connection breaks and the backup dials again")
                hello = peer.wait_frame("/pair/hello")
                check(hello is not None and hello[2] == "main" and hello[3] == 0,
                      f"mend: on the new connection the main still says that it holds ({hello})")
                peer.hello("backup", sending=1, fresh=0)
                peer.beating = True
                deadline = time.monotonic() + 6.0
                while run.text().count("Pair: linked to") < 2 and time.monotonic() < deadline:
                    time.sleep(0.1)
                text = run.text()
                check(text.count("Pair: linked to") == 2 and "another is made already" in text, "mend: linked again, as a break mended")
                since = text.split("[following] (link up)")[-1]
                check("[alone]" not in since and "[bothSending]" not in since and "gate open" not in since,
                      "mend: it went on following all the while: no two mains")
                check("may be missing here" in text, "mend: and says that records may be missing")

                # With nobody dialling again, the same break is a backup lost
                time.sleep(2.3)
                peer.beating = False
                peer.drop()
                check(run.wait("Pair: Main - alone [alone] (link lost)", 6.0), "mend: a break that nobody mends is a link lost")
            finally:
                run.end()
                peer.close()

        if wanted("mirror"):
            # As MAIN: what is edited here goes to the backup, what the network brings does not
            ran += 1
            peer = Peer(as_main=False)
            osc = common.OSCSender()
            run = Run(exe, as_main, wfs=show_with_tablet(), ai=True)
            captured = None
            ox = "/wfs/output/1/positionX"
            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                run.app.tool("output_position_set_x", {"output_id": 1, "value": 1.25})
                check(peer.connect(), "mirror (main): a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "mirror (main): leads")
                time.sleep(0.5)
                check(tree_changes(peer) == [], "mirror (main): nothing edited before the link goes down it")

                run.app.tool("output_position_set_x", {"output_id": 1, "value": 4.25})
                captured = change_of(peer, "outputPositionX", 4.25)
                check(captured is not None, "mirror (main): an edit made here goes to the backup as a change of the tree")
                check(captured is not None and b"Outputs\0" in captured and b"Output\0" in captured,
                      "mirror (main): naming the output it is on")

                before = len(tree_changes(peer))
                records = len(peer.records())
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 2.5)])
                check(wait_value("/wfs/input/1/positionX", 2.5), "mirror (main): it acts on a message from the network")
                time.sleep(0.6)
                later = tree_changes(peer)[before:]
                check(len(peer.records()) == records + 1 and not any(b"inputPositionX\0" in c for c in later),
                      f"mirror (main): that goes down as a record of the stream, not as a change of the tree "
                      f"({len(peer.records()) - records} record(s), {len(later)} change(s) since)")

                counters = [args[0] for a, args in peer.frames
                            if a in ("/pair/osc", "/pair/tree", "/pair/cmd", "/pair/file", "/pair/seat")]
                check(counters == list(range(1, len(counters) + 1)),
                      f"mirror (main): the stream, the mirror and the show count as one ({counters[-6:]})")

                # A datagram that claims to be one of the link's own frames is
                # not streamed: on the backup it would stand for the main's word
                records = len(peer.records())
                osc.send_raw(encode("/pair/cmd", 1, "arrayMute", 5, 1))
                osc.send_raw(encode("/pair/file", 1, "delete", "golden-project", "snapshots/inputs/x.xml", b""))
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 2.75)])
                check(wait_value("/wfs/input/1/positionX", 2.75), "mirror (main): it goes on acting on the network")
                time.sleep(0.4)
                inner = [r[5].split(b"\0", 1)[0] for r in peer.records()[records:]]
                check(inner == [b"/wfs/input/positionX"], f"mirror (main): a datagram with an address of the link's own is not streamed ({inner})")

                # A snapshot recalled by a message: each machine recalls its own.
                # Sent over as edits too, it would land after the values the
                # same cue sets next, and put them back.
                run.app.tool_confirmed("snapshot_store", {"name": "Pair Recall"})
                run.app.tool("output_position_set_x", {"output_id": 1, "value": 3.25})
                osc.send("/wfs/input/positionX", [("i", 1), ("f", -1.5)])
                check(wait_value("/wfs/input/1/positionX", -1.5), "mirror (main): a value moved away from the snapshot's")
                time.sleep(0.5)
                before = len(tree_changes(peer))
                osc.send("/wfs/input/snapshot/load", [("s", "Pair Recall")])
                check(wait_value("/wfs/input/1/positionX", 2.75, 6.0), "mirror (main): a snapshot recalled by a message is recalled")
                time.sleep(1.0)
                later = tree_changes(peer)[before:]
                check(later == [], f"mirror (main): and none of what it wrote is sent as an edit ({len(later)} change(s))")
            finally:
                run.end()
                peer.close()
                osc.close()

            # As MAIN, what is not in the tree: done at the screen, told to the backup
            ran += 1
            peer = Peer(as_main=False)
            snapshot_file = None
            run = Run(exe, as_main, {"WFS_TEST_PAIR_LOCAL": "arraymute@22000,mutepre@23000,otomostart@24000"},
                      wfs=show_with_tablet(), ai=True)

            def commands(name: str) -> list[list]:
                with peer.lock:
                    return [args for a, args in peer.frames if a == "/pair/cmd" and len(args) > 1 and args[1] == name]

            def files() -> list[list]:
                with peer.lock:
                    return [args for a, args in peer.frames if a == "/pair/file"]

            def wait_for(got, timeout: float = 6.0):
                deadline = time.monotonic() + timeout
                while time.monotonic() < deadline:
                    value = got()
                    if value:
                        return value
                    time.sleep(0.1)
                return None

            try:
                run.app.wait_for_mcp()
                check(peer.connect(), "mirror (beside): a backup dials the main")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "mirror (beside): leads")
                check("TEST: at the screen" not in run.text(), "mirror (beside): linked before anything is done at the screen")

                got = wait_for(lambda: commands("arrayMute"), 40.0)
                check(got is not None and got[0][2:] == [2, 1], f"mirror (beside): an array muted at the screen is told ({got})")
                got = wait_for(lambda: commands("flags"), 10.0)
                check(got is not None and got[-1][2] == 2, f"mirror (beside): the reverb's Mute Pre is told ({got})")
                got = wait_for(lambda: commands("otomo"), 10.0)
                check(got is not None and got[0][2:] == [0, 4, 1],
                      f"mirror (beside): a movement started at the screen is told once, for its cluster, by the input's number ({got})")

                run.app.tool_confirmed("session_save", {})
                got = wait_for(lambda: commands("store"))
                check(got is not None and got[-1][2] == "golden-project"
                      and sorted(got[-1][3:]) == ["effects.xml", "inputs.xml", "network.xml", "outputs.xml", "reverbs.xml", "system.xml"],
                      f"mirror (beside): Store Complete Config is told once, with the show's folder and the six files ({got})")

                run.app.tool_confirmed("snapshot_store", {"name": "Pair Test"})
                got = wait_for(files)
                ok = got is not None and got[-1][1:4] == ["put", "golden-project", "snapshots/inputs/Pair Test.xml"]
                check(ok, f"mirror (beside): a snapshot stored here is sent as its file, with the show folder's name ({[f[1:4] for f in got or []]})")
                if ok:
                    import zlib
                    snapshot_file = zlib.decompress(got[-1][4])
                    check(b"<InputSnapshot" in snapshot_file, f"mirror (beside): the file itself, packed ({len(got[-1][4])} bytes for {len(snapshot_file)})")

                count = len(files())
                run.app.tool_confirmed("snapshot_delete", {"name": "Pair Test"})
                got = wait_for(lambda: files()[count:])
                check(got is not None and got[-1][1:4] == ["delete", "golden-project", "snapshots/inputs/Pair Test.xml"],
                      "mirror (beside): and its removal")

                with peer.lock:
                    counters = [args[0] for a, args in peer.frames
                                if a in ("/pair/osc", "/pair/tree", "/pair/cmd", "/pair/file", "/pair/seat")]
                check(counters == list(range(1, len(counters) + 1)), f"mirror (beside): everything sent counts as one ({counters[-5:]})")
            finally:
                run.end()
                peer.close()

            # As BACKUP, what is not in the tree: told by the main, done here
            ran += 1
            peer = None
            tablet = MockTablet()
            wfs = show_with_tablet()
            run = Run(exe, as_backup, wfs=wfs, ai=True)
            try:
                run.app.wait_for_mcp()
                peer = Peer(as_main=True)
                check(peer.connect(), "mirror (told): it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "mirror (told): follows")

                peer.send("/pair/cmd", 1, "arrayMute", 3, 1)
                check(run.wait("Pair: array 3 muted, as on the other computer"),
                      f"mirror (told): an array is muted as on the main (the stand-in's link: {getattr(peer, 'ended', 'up')})")
                peer.send("/pair/cmd", 2, "flags", 2)
                check(run.wait("Mute Pre on, Mute Post off"), "mirror (told): the reverb's Mute Pre as on the main")
                peer.send("/pair/cmd", 3, "otomo", 0, 4, 1)
                check(run.wait("Pair: movement start (cluster) on input 1, as on the other computer"), "mirror (told): a movement is started as on the main")
                peer.send("/pair/cmd", 4, "otomo", 0, 0, 99)
                check(run.wait("names input 99, which this show does not have"), "mirror (told): one for an input this show does not have is said")

                # The same words inside a record of the stream are a controller's
                # datagram, not the main's word: not acted on
                peer.record(40, encode("/pair/cmd", 41, "arrayMute", 5, 1))
                peer.send("/pair/cmd", 42, "arrayMute", 6, 1)
                check(run.wait("Pair: array 6 muted, as on the other computer"), "mirror (told): the stream goes on")
                check("Pair: array 5 muted" not in run.text(), "mirror (told): a record that carries one of the link's own addresses is not taken for the main's word")

                check(snapshot_file is not None, "mirror (told): a snapshot's file captured from the main to work with")
                if snapshot_file is not None:
                    import zlib
                    peer.send("/pair/file", 44, "put", "another-show", "snapshots/inputs/From Main.xml", zlib.compress(snapshot_file))
                    check(run.wait("of the other computer's show (another-show) is not taken into this one")
                          and not (wfs.parent / "snapshots" / "inputs" / "From Main.xml").exists(),
                          "mirror (told): a snapshot's file from a main that has another show's folder is not taken")
                    peer.send("/pair/file", 45, "put", "golden-project", "snapshots/inputs/From Main.xml", zlib.compress(snapshot_file))
                    target = wfs.parent / "snapshots" / "inputs" / "From Main.xml"
                    check(run.wait("snapshots/inputs/From Main.xml written, as on the other computer") and target.is_file()
                          and target.read_bytes() == snapshot_file,
                          "mirror (told): a snapshot's file from the main is written into this show, byte for byte")
                    names = run.app.tool("snapshot_list", {})
                    check("From Main" in str(names), "mirror (told): and is in the list of snapshots")
                    peer.send("/pair/file", 46, "put", "golden-project", "../outside.xml", zlib.compress(snapshot_file))
                    peer.send("/pair/file", 47, "put", "golden-project", "snapshots/../../outside.xml", zlib.compress(snapshot_file))
                    check(run.wait("is not taken (../outside.xml)") and run.wait("is not taken (snapshots/../../outside.xml)")
                          and not (wfs.parent.parent / "outside.xml").exists() and not (wfs.parent / "outside.xml").exists(),
                          "mirror (told): a file that is not a snapshot inside the show is not taken")
                    peer.send("/pair/file", 48, "delete", "golden-project", "snapshots/inputs/From Main.xml", b"")
                    check(run.wait("snapshots/inputs/From Main.xml removed") and not target.exists(),
                          "mirror (told): and is removed when the main removes it")

                before = (wfs.parent / "inputs.xml").stat().st_mtime
                time.sleep(1.1)
                peer.send("/pair/cmd", 49, "store", "another-show", "system.xml", "network.xml", "inputs.xml", "outputs.xml", "reverbs.xml", "effects.xml")
                check(run.wait("another show: nothing is stored here") and (wfs.parent / "inputs.xml").stat().st_mtime == before,
                      "mirror (told): Store on a main that has another show's folder stores nothing here")
                peer.send("/pair/cmd", 50, "store", "golden-project", "system.xml", "network.xml", "inputs.xml", "outputs.xml", "reverbs.xml", "effects.xml")
                check(run.wait("Pair: stored as the other computer did") and (wfs.parent / "inputs.xml").stat().st_mtime > before,
                      "mirror (told): Store on the main stores this show too")
                with peer.lock:
                    back = [a for a, args in peer.frames if a in ("/pair/cmd", "/pair/file", "/pair/tree")
                            and not (a == "/pair/cmd" and args[1:2] == ["realign"])]
                    asks = [args[2] for a, args in peer.frames if a == "/pair/cmd" and args[1:2] == ["realign"]]
                check(back == [], f"mirror (told): none of it is told back ({back})")
                # (the stand-in never sends its show, so the asking is repeated; an edit the
                # test sends for a channel that is not here asks too)
                check("records of the stream are missing" in asks
                      and set(asks) <= {"linked", "a show's files were opened", "records of the stream are missing",
                                        "no show came for the last asking", "edits that found no place here"},
                      f"mirror (told): the counters this test skipped are records missing: it asks the main for its show ({asks[:3]})")

                # What was muted is muted when this machine speaks to the tablet
                mark = tablet.mark()
                peer.beating = False
                check(run.wait("[alone] (link lost)", 6.0), "mirror (told): the main gone, it takes over")
                dump = tablet.wait_for(find_dump, 10.0, mark)
                mutes = [args for a, _t, args in tablet.since(mark) if a == "/remote/array/mute"]
                check(dump is not None and mutes and mutes[-1][3] == 1 and mutes[-1][1] == 0,
                      f"mirror (told): and tells the tablet that array 3 is muted ({mutes[-1] if mutes else None})")
            finally:
                run.end()
                if peer is not None:
                    peer.close()
                tablet.close()

            # As BACKUP: the main's change is applied; an edit made here goes up
            ran += 1
            peer = None
            run = Run(exe, as_backup, wfs=show_with_tablet(), ai=True)
            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                peer = Peer(as_main=True)
                check(peer.connect(), "mirror (backup): it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "mirror (backup): follows")

                check(captured is not None, "mirror (backup): a change captured from the main to work with")
                if captured is not None:
                    change = captured.replace(struct.pack("<d", 4.25), struct.pack("<d", 3.75))
                    peer.send("/pair/tree", 1, struct.pack(">I", len(change)) + change)
                    check(wait_value(ox, 3.75), f"mirror (backup): a change of the tree from the main is applied ({value_of(ox)})")
                    time.sleep(0.5)
                    check(change_of(peer, "outputPositionX", 3.75, 0.3) is None, "mirror (backup): and not sent back")

                    # For an output this show does not have: refused, and said
                    odd = captured.replace(b"Output\0\x01" + b"1\0", b"Output\0\x01" + b"99\0")
                    if odd != captured:
                        peer.send("/pair/tree", 2, struct.pack(">I", len(odd)) + odd)
                        check(run.wait("of the other computer's edits could not be applied here", 5.0),
                              "mirror (backup): a change for an output this show does not have is said, not applied")

                run.app.tool("output_position_set_x", {"output_id": 1, "value": 2.25})
                check(wait_value(ox, 2.25), "mirror (backup): an edit made here is applied here")
                check(change_of(peer, "outputPositionX", 2.25) is not None, "mirror (backup): and goes up to the main")

                # Another show opened here (a second launch hands it to this
                # one): its saved values are not edits, and none goes up
                other = show_with_tablet()
                outputs = other.parent / "outputs.xml"
                text = outputs.read_text(encoding="utf-8")
                marked = re.sub(r'outputPositionX="[^"]*"', 'outputPositionX="-7.5"', text, count=1)
                assert marked != text, "the fixture's outputs.xml has no outputPositionX to change"
                outputs.write_text(marked, encoding="utf-8")
                time.sleep(0.5)
                before = len(tree_changes(peer))
                subprocess.Popen([str(exe), str(other)], cwd=str(exe.parent)).wait(timeout=30)
                check(run.wait("Opening project from: " + str(other.parent), 15.0), "mirror (backup): another show is opened here")
                check(wait_value(ox, -7.5, 10.0), f"mirror (backup): and is in this machine's state ({value_of(ox)})")
                time.sleep(1.0)
                later = tree_changes(peer)[before:]
                check(later == [], f"mirror (backup): none of what the show's files hold goes up to the main ({len(later)} change(s))")
                check(run.wait("Pair: the layout of the show changed here (a show's files were opened)", 3.0),
                      "mirror (backup): and it says that the two are out of step")
            finally:
                run.end()
                if peer is not None:
                    peer.close()

        if wanted("seat"):
            import zlib

            def seats(p):
                """The shows received so far, each as (xml text, bits, folder)."""
                with p.lock:
                    parts = [args for a, args in p.frames if a == "/pair/seat"]
                out, buf = [], b""
                for _counter, part, count, bits, folder, blob in parts:
                    buf = blob if part == 0 else buf + blob
                    if part + 1 == count:
                        out.append((zlib.decompress(buf).decode("utf-8"), bits, folder))
                return out

            def wait_seats(p, n, timeout=8.0):
                deadline = time.monotonic() + timeout
                while len(seats(p)) < n and time.monotonic() < deadline:
                    time.sleep(0.1)
                return seats(p)

            def named(p, name):
                with p.lock:
                    return [args for a, args in p.frames if a == "/pair/cmd" and len(args) > 1 and args[1] == name]

            # As MAIN: the show goes to the backup
            ran += 1
            peer = Peer(as_main=False)
            show_xml = None
            show_more_xml = None        # the same show with a ninth input, as the app itself sends it
            show_gap_xml = None         # and with its input 2 removed: the number stays a gap
            wfs_main = show_with_tablet()
            run = Run(exe, as_main, wfs=wfs_main, ai=True)
            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                check(run.wait("Configuration reloaded", 30.0), "seat (main): its show is open")
                run.app.tool_confirmed("snapshot_store", {"name": "Seat"})
                check((wfs_main.parent / "snapshots" / "inputs" / "Seat.xml").is_file(), "seat (main): a snapshot stored in it")
                check(peer.connect(), "seat (main): a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "seat (main): leads")

                time.sleep(1.0)
                check(seats(peer) == [], "seat (main): it does not send its show before it is asked: the backup may not be ready to take it")
                peer.send("/pair/cmd", 1, "realign", "linked")
                got = wait_seats(peer, 1)
                ok = len(got) == 1 and got[0][0].startswith("<") and "WFSProcessor" in got[0][0][:200]
                check(ok, f"seat (main): asked by the backup, its show goes to it, whole ({len(got)} show(s))")
                if ok:
                    show_xml = got[0][0]
                    check(show_xml.count("<Input ") == 8 and show_xml.count("<Output ") == 16 and got[0][2] == "golden-project",
                          f"seat (main): eight inputs, sixteen outputs, the show folder's name "
                          f"({show_xml.count('<Input ')}, {show_xml.count('<Output ')}, {got[0][2]}; {len(show_xml)} characters)")
                deadline = time.monotonic() + 5.0
                while not named(peer, "snapshots") and time.monotonic() < deadline:
                    time.sleep(0.1)
                listed = named(peer, "snapshots")
                check(listed and listed[-1][2] == "golden-project" and "snapshots/inputs/Seat.xml" in listed[-1][3:],
                      f"seat (main): and the list of its snapshot files, each with its fingerprint ({listed[-1][2:5] if listed else None})")

                # Asked for a file the backup lacks: sent
                peer.send("/pair/cmd", 2, "want", "snapshots/inputs/Seat.xml", "snapshots/inputs/Nope.xml", "../system.xml")
                deadline = time.monotonic() + 5.0
                files_got = []
                while not files_got and time.monotonic() < deadline:
                    with peer.lock:
                        files_got = [args for a, args in peer.frames if a == "/pair/file"]
                    time.sleep(0.1)
                time.sleep(0.5)
                with peer.lock:
                    files_got = [args[1:4] for a, args in peer.frames if a == "/pair/file"]
                check(files_got == [["put", "golden-project", "snapshots/inputs/Seat.xml"]],
                      f"seat (main): a snapshot file the backup asks for is sent, and nothing that is not one ({files_got})")

                # Asked for the show again: sent again
                peer.send("/pair/cmd", 3, "realign", "the test asks")
                check(len(wait_seats(peer, 2)) == 2, "seat (main): asked for its show, it sends it again")

                # A channel added: the backup cannot follow that by edits, so it gets the show
                run.app.tool_confirmed("input_create", {})
                got = wait_seats(peer, 3, 10.0)
                check(len(got) >= 3 and got[-1][0].count("<Input ") == 9,
                      f"seat (main): a channel added here, the show goes again, with nine inputs "
                      f"({len(got)} show(s), {got[-1][0].count('<Input ') if got else 0} inputs)")
                if len(got) >= 3 and got[-1][0].count("<Input ") == 9:
                    show_more_xml = got[-1][0]

                # A channel removed: the show goes again, with a gap where its number was
                run.app.tool_confirmed("input_delete", {"input_id": 2})
                got = wait_seats(peer, 4, 10.0)
                ok = len(got) >= 4 and got[-1][0].count("<Input ") == 8 and '<Input id="2"' not in got[-1][0]
                check(ok, f"seat (main): a channel removed here, the show goes again, without its input 2 "
                          f"({len(got)} show(s), {got[-1][0].count('<Input ') if got else 0} inputs)")
                if ok:
                    show_gap_xml = got[-1][0]
            finally:
                run.end()
                peer.close()

            # As BACKUP: the main's show is taken
            ran += 1
            peer = None
            wfs = show_with_tablet()
            run = Run(exe, as_backup, wfs=wfs, ai=True)
            ox = "/wfs/output/1/positionX"

            def send_show(p, counter, xml, bits=0, folder="golden-project", step=1 << 20):
                packed = zlib.compress(xml.encode("utf-8"))
                pieces = [packed[i:i + step] for i in range(0, len(packed), step)] or [b""]
                for i, piece in enumerate(pieces):
                    p.send("/pair/seat", counter + i, i, len(pieces), bits, folder, piece)
                return counter + len(pieces)

            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                check(show_xml is not None, "seat (backup): a show captured from the main to work with")
                peer = Peer(as_main=True)
                check(peer.connect(), "seat (backup): it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "seat (backup): follows")

                deadline = time.monotonic() + 6.0
                while not named(peer, "realign") and time.monotonic() < deadline:
                    time.sleep(0.1)
                check(named(peer, "realign") and named(peer, "realign")[0][2] == "linked",
                      f"seat (backup): linked and following, it asks the main for its show ({named(peer, 'realign')[:1]})")

                # A main that sends none (it was not leading yet for its own
                # message thread, and dropped the ask): asked again
                deadline = time.monotonic() + 6.0
                while len(named(peer, "realign")) < 2 and time.monotonic() < deadline:
                    time.sleep(0.1)
                check(len(named(peer, "realign")) >= 2 and named(peer, "realign")[1][2] == "no show came for the last asking",
                      f"seat (backup): no show came, and it asks again ({[a[2] for a in named(peer, 'realign')]})")

                if show_xml is not None:
                    # The same show, in parts of 1500 bytes: in step
                    n = send_show(peer, 1, show_xml, step=1500)
                    check(n > 3, f"seat (backup): the show goes in several parts ({n - 1})")
                    check(run.wait("Pair: in step with the other computer's show"), "seat (backup): the main's show, the same as this one: nothing is written")

                    # A part that does not come: asked for again
                    asked = len(named(peer, "realign"))
                    packed = zlib.compress(show_xml.encode("utf-8"))
                    peer.send("/pair/seat", n, 0, 3, 0, "golden-project", packed[:1000])
                    peer.send("/pair/seat", n + 1, 2, 3, 0, "golden-project", packed[2000:])
                    n += 2
                    deadline = time.monotonic() + 6.0
                    while len(named(peer, "realign")) == asked and time.monotonic() < deadline:
                        time.sleep(0.1)
                    check(len(named(peer, "realign")) > asked and named(peer, "realign")[-1][2] == "a part of the show did not come",
                          "seat (backup): a show with a part missing is not taken, and is asked for again")

                    # One value differs, and a row of the computer: the value is taken, the row is not
                    m = re.search(r'(<Output id="1".*?outputPositionX=")([^"]*)(")', show_xml, re.S)
                    check(m is not None, "seat (backup): output 1's position found in the show")
                    edited = show_xml[:m.start(2)] + "6.5" + show_xml[m.end(2):] if m else show_xml
                    edited = re.sub(r'algorithmDSP="[^"]*"', 'algorithmDSP="77"', edited, count=1)
                    n = send_show(peer, n, edited, bits=(1 << 2) | (2 << 16))
                    check(run.wait("Pair: 1 value(s) and 0 part(s) taken from the other computer's show"),
                          "seat (backup): a show that differs by one value: that value is taken, and not the engine this computer runs")
                    check(wait_value(ox, 6.5), f"seat (backup): and is in this machine's state ({value_of(ox)})")
                    check(run.wait("Pair: array 3 muted, as on the other computer"), "seat (backup): the array mutes come with the show")
                    check(run.wait("Mute Pre on, Mute Post off"), "seat (backup): the mute and solo switches come with the show")
                    check("The reload changes the channel layout" not in run.text().split("gate closed")[-1],
                          "seat (backup): nothing of the engine is rebuilt for it")

                    # Another show's folder: said
                    n = send_show(peer, n, edited, folder="another-show")
                    check(run.wait('Pair: the other computer\'s show folder is "another-show"'),
                          "seat (backup): a main whose show folder has another name is said")
                    n = send_show(peer, n, edited)

                    # A snapshot the main has and this one lacks, or holds another under its name: asked for
                    peer.send("/pair/cmd", n, "snapshots", "golden-project", "snapshots/inputs/Only Main.xml", "12:abc")
                    n += 1
                    deadline = time.monotonic() + 5.0
                    while not named(peer, "want") and time.monotonic() < deadline:
                        time.sleep(0.1)
                    asked = named(peer, "want")
                    check(asked and asked[-1][2:] == ["snapshots/inputs/Only Main.xml"],
                          f"seat (backup): a snapshot file the main has and this one lacks is asked for ({asked})")

                    # Other channels: the main's show with a ninth input, as the
                    # app sent it. Taken whole, and the engine is rebuilt.
                    check(show_more_xml is not None, "seat (backup): a show with nine inputs captured from the main to work with")
                    if show_more_xml is not None:
                        m9 = re.search(r'(<Output id="1".*?outputPositionX=")([^"]*)(")', show_more_xml, re.S)
                        fewer = show_more_xml[:m9.start(2)] + "6.5" + show_more_xml[m9.end(2):]
                        n = send_show(peer, n, fewer)
                        check(run.wait("Pair: the other computer's show taken whole", 15.0),
                              "seat (backup): a show with other channels is taken whole")
                        check(run.wait("Channel count changed: 9 inputs", 10.0), "seat (backup): and the engine is rebuilt for its nine inputs")
                        check(wait_value(ox, 6.5), "seat (backup): the values it had taken before stand")
                        time.sleep(1.5)
                        with peer.lock:
                            back = [a for a, _args in peer.frames if a == "/pair/tree"]
                        check(back == [], f"seat (backup): none of it goes back up as edits ({len(back)})")
                        # The same show again: in step, with its seven inputs
                        steps_before = run.text().count("Pair: in step with the other computer's show")
                        n = send_show(peer, n, fewer)
                        deadline = time.monotonic() + 6.0
                        while run.text().count("Pair: in step with the other computer's show") == steps_before and time.monotonic() < deadline:
                            time.sleep(0.1)
                        check(run.text().count("Pair: in step with the other computer's show") > steps_before,
                              "seat (backup): the same show again finds the two in step: "
                              + ([l.split("] ", 2)[-1] for l in run.text().splitlines() if "value(s) and" in l][-1:] or [""])[0][:160])

                    # An edit for a channel this machine does not have: it asks for the show
                    time.sleep(2.2)
                    asked_before = len(named(peer, "realign"))
                    change = b"\x01\x01\x02" + b"Outputs\0\x00\x00\x00\x00\x00" + b"Output\0\x01" + b"99\0" \
                             + b"outputName\0" + b"\x05\x05abc\0"
                    peer.send("/pair/tree", n, struct.pack(">I", len(change)) + change)
                    n += 1
                    deadline = time.monotonic() + 6.0
                    while len(named(peer, "realign")) == asked_before and time.monotonic() < deadline:
                        time.sleep(0.1)
                    check(len(named(peer, "realign")) > asked_before,
                          f"seat (backup): an edit that finds no place here, and it asks the main for its show ({named(peer, 'realign')[-1:]})")
            finally:
                run.end()
                if peer is not None:
                    peer.close()

            # Closed with the main's nine inputs in memory: its own folder is
            # still one show. The system config saved at exit used to put the
            # main's channel list beside this folder's inputs.xml, a project
            # that no longer opens.
            if show_more_xml is not None:
                project = wfs.parent
                listed = re.search(r"<InputChannelList>(.*?)</InputChannelList>", (project / "system.xml").read_text(encoding="utf-8"), re.S)
                n_listed = listed.group(1).count("<Ch ") if listed else -1
                n_inputs = (project / "inputs.xml").read_text(encoding="utf-8").count("<Input ")
                check(n_listed == n_inputs,
                      f"seat (backup): closed after a show with other channels was taken, its folder still holds one show "
                      f"({n_listed} channels listed in system.xml, {n_inputs} in inputs.xml)")

            # As BACKUP THAT KEEPS ITS OWN PATCH: the main removed a channel.
            # Each channel keeps the hardware input it had here.
            if show_gap_xml is not None:
                ran += 1
                peer = None
                SETTINGS.write_text(set_value(SETTINGS.read_text(encoding="utf-8"), "pairTakePatch", "0"), encoding="utf-8")
                wfs = show_with_tablet()
                run = Run(exe, as_backup, wfs=wfs, ai=True)
                try:
                    run.app.wait_for_mcp()
                    run.app.wait_for_oscquery()
                    peer = Peer(as_main=True)
                    check(peer.connect(), "seat (own patch): it dials its main")
                    peer.wait_frame("/pair/hello")
                    peer.hello("main", sending=1, fresh=0)
                    peer.beating = True
                    check(run.wait("Pair: gate closed"), "seat (own patch): follows")
                    n = send_show(peer, 1, show_gap_xml)
                    check(run.wait("Pair: the other computer's show taken whole", 15.0),
                          "seat (own patch): the main's show without input 2 is taken whole")
                    check(run.wait("Pair: this computer's show files are left as they were"),
                          "seat (own patch): and its own show files are left alone until the show is stored")

                    # The main stores: this one stores too, and its files say what it holds
                    peer.send("/pair/cmd", n, "store", "golden-project", "system.xml", "network.xml", "inputs.xml",
                              "outputs.xml", "reverbs.xml", "effects.xml")
                    n += 1
                    check(run.wait("Pair: stored as the other computer did", 10.0), "seat (own patch): the main stores, and so does this one")
                    text = (wfs.parent / "system.xml").read_text(encoding="utf-8")
                    listed = re.search(r"<InputChannelList>(.*?)</InputChannelList>", text, re.S)
                    order = re.findall(r'<Ch n="(\d+)"', listed.group(1)) if listed else []
                    patch = re.search(r'<InputPatch[^>]*patchData="([^"]*)"', text)
                    rows = patch.group(1).split(";") if patch else []
                    hardware = {ch: [i + 1 for i, v in enumerate(row.split(",")) if v == "1"] for ch, row in zip(order, rows)}
                    check(order == ["1", "3", "4", "5", "6", "7", "8", "9"]
                          and all(hardware.get(c) == [int(c)] for c in ("1", "3", "4", "5", "6", "7", "8")),
                          f"seat (own patch): each channel is still on the hardware input it had here ({hardware})")
                finally:
                    run.end()
                    if peer is not None:
                        peer.close()
                    write_settings(base, device, None, open_last=False)

            # As BACKUP STOPPED AT ITS OWN SCREEN: a show taken does not start
            # it again; the main's next change of processing does
            if show_xml is not None:
                ran += 1
                peer = None
                run = Run(exe, as_backup, {"WFS_TEST_PAIR_LOCAL": "processingoff@32000"}, wfs=show_with_tablet(), ai=True)
                started = "Pair: processing switched on, as on the other computer"
                try:
                    run.app.wait_for_mcp()
                    run.app.wait_for_oscquery()
                    peer = Peer(as_main=True)
                    check(peer.connect(), "seat (kept): it dials its main")
                    peer.wait_frame("/pair/hello")
                    peer.hello("main", sending=1, fresh=0)
                    peer.beating = True
                    check(run.wait("Pair: gate closed"), "seat (kept): follows")
                    n = send_show(peer, 1, show_xml, bits=1 << 20)
                    check(run.wait(started), "seat (kept): the main's show says it is processing, and this one is switched on")
                    check("TEST: at the screen" not in run.text(), "seat (kept): before anything is switched at its own screen")
                    check(run.wait("Pair: processing was switched off at this computer", 45.0),
                          "seat (kept): switched off at its own screen, it says so")
                    n = send_show(peer, n, show_xml, bits=1 << 20)
                    check(run.wait("Pair: processing is kept off here, as switched at this computer"),
                          "seat (kept): the main's show taken again does not switch it back on")
                    time.sleep(1.0)
                    check(run.text().count(started) == 1, "seat (kept): and it is still off")
                    peer.send("/pair/cmd", n, "processing", 0)
                    peer.send("/pair/cmd", n + 1, "processing", 1)
                    deadline = time.monotonic() + 6.0
                    while run.text().count(started) < 2 and time.monotonic() < deadline:
                        time.sleep(0.1)
                    check(run.text().count(started) == 2, "seat (kept): the main stops and starts: this one starts with it again")
                    # Stopped before it is closed: an app that processes asks before it quits
                    peer.send("/pair/cmd", n + 2, "processing", 0)
                    check(run.wait("Pair: processing switched off, as on the other computer"), "seat (kept): and stops with it")
                finally:
                    run.end()
                    if peer is not None:
                        peer.close()

        if wanted("processing"):
            def cmds(p, name):
                with p.lock:
                    return [args for a, args in p.frames if a == "/pair/cmd" and len(args) > 1 and args[1] == name]

            def wait_cmd(p, name, count=1, timeout=8.0):
                deadline = time.monotonic() + timeout
                while len(cmds(p, name)) < count and time.monotonic() < deadline:
                    time.sleep(0.1)
                return cmds(p, name)

            # As BACKUP with no audio device: asked to start, it tries, and says that it could not
            ran += 1
            peer = None
            write_settings(base, NO_DEVICE, None, open_last=False)
            run = Run(exe, as_backup, wfs=show_with_tablet())
            try:
                run.app.wait_for_oscquery()
                check(run.wait("Configuration reloaded", 30.0), "processing (no device): its show is open")
                peer = Peer(as_main=True)
                check(peer.connect(), "processing (no device): it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "processing (no device): follows")
                peer.send("/pair/cmd", 1, "processing", 1)
                check(run.wait("Pair: processing switched on, as on the other computer"), "processing (no device): the main starts, and it is asked to")
                refused = wait_cmd(peer, "processingRefused")
                check(refused and refused[0][2] == "no audio device is open",
                      f"processing (no device): it tells the main that it did not start, and why ({refused})")
                time.sleep(1.2)
                with peer.lock:
                    said = [args for a, args in peer.frames if a == "/pair/verdict"]
                check(said and said[-1][9:] in (["device", ""], ["busy", ""]),
                      f"processing (no device): and goes on saying why it makes no sound ({said[-1][9:] if said else None})")
                peer.send("/pair/cmd", 2, "processing", 0)
                check(run.wait("Pair: processing switched off, as on the other computer"), "processing (no device): the main stops, and so does it")
                check(cmds(peer, "processing") == [], "processing (no device): what it is asked is not told back")
                time.sleep(1.2)
                with peer.lock:
                    said = [args for a, args in peer.frames if a == "/pair/verdict"]
                check(said and said[-1][9:] == ["", ""], "processing (no device): with the main's processing off there is nothing to say")
            finally:
                run.end()
                if peer is not None:
                    peer.close()

            # As MAIN: a backup that makes no sound is on the screen (no device needed here)
            ran += 1
            peer = Peer(as_main=False)
            run = Run(exe, as_main, {"WFS_TEST_PAIR_LOCAL": "processingon@20000"}, wfs=show_with_tablet())
            try:
                run.app.wait_for_oscquery()
                check(peer.connect(), "processing (silent backup): a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "processing (silent backup): leads")

                def verdicts(seconds, heard, why, device_name):
                    until = time.monotonic() + seconds
                    while time.monotonic() < until:
                        peer.send("/pair/verdict", 1, 1, "", heard, 1, "Laptop", 0, 12, "", why, device_name)
                        time.sleep(0.5)

                def alarm():
                    got = common.oscquery_get("/wfs/pair/alarm")
                    return got[0] if isinstance(got, list) else got

                verdicts(4.5, 0, "", "")
                check("makes no sound" not in run.text(), "processing (silent backup): with this one's processing off, nothing is said")
                check(run.wait("TEST: at the screen, processingon", 30.0), "processing (silent backup): processing is switched on")
                verdicts(5.0, 0, "busy", "")
                check("makes no sound" not in run.text(), "processing (silent backup): while it takes a show, nothing is said")
                verdicts(2.0, 0, "device", "Show interface")
                check("makes no sound" not in run.text(), "processing (silent backup): nor for a moment without sound")
                verdicts(2.5, 0, "device", "Show interface")
                gone = "The other computer makes no sound: its audio interface (Show interface) is gone."
                check(run.wait("Pair: " + gone, 3.0) and alarm() == gone, f"processing (silent backup): then it is, with the interface's name ({alarm()})")
                verdicts(1.0, 0, "off", "")
                check(run.wait("Pair: Processing was switched off on the other computer", 3.0), "processing (silent backup): switched off by hand there: said in other words")
                # Shows that differ as well: that is said beside it, not hidden by it
                until = time.monotonic() + 8.0
                while time.monotonic() < until:
                    peer.send("/pair/verdict", 0, 1, "Inputs", 0, 1, "Laptop", 0, 12, "", "off", "")
                    time.sleep(0.5)
                check("switched off" in alarm() and "do not hold the same show: Inputs" in alarm(),
                      f"processing (silent backup): and that the shows differ ({alarm()})")
                verdicts(1.0, 1, "", "")
                check(run.wait("Pair: no more to say of the other computer's sound", 3.0) and alarm() == "", "processing (silent backup): it makes sound, and the alarm goes")
            finally:
                run.end()
                peer.close()
                write_settings(base, device, None, open_last=False)

            if args.device is None:
                print("SKIP processing with an engine: needs --device, an audio device that opens here", flush=True)
            else:
                # As MAIN: a start and a stop at the screen are told
                ran += 1
                peer = Peer(as_main=False)
                run = Run(exe, as_main, {"WFS_TEST_PAIR_LOCAL": "processingon@24000,processingoff@30000"}, wfs=show_with_tablet())
                try:
                    run.app.wait_for_oscquery()
                    check(peer.connect(), "processing (main): a backup dials it")
                    peer.wait_frame("/pair/hello")
                    peer.hello("backup", sending=0, fresh=1)
                    peer.beating = True
                    check(run.wait("Pair: Main - sending [leading] (link up)"), "processing (main): leads")
                    check("TEST: at the screen" not in run.text(), "processing (main): linked before processing is started")

                    got = wait_cmd(peer, "processing", 1, 40.0)
                    check(got and got[0][2] == 1, f"processing (main): started at the screen, and the backup is told ({got})")
                    check(run.wait("Starting audio engine:", 10.0), "processing (main): its engine runs")

                    # The show it sends says so
                    with peer.lock:
                        before = len([1 for a, _args in peer.frames if a == "/pair/seat"])
                    peer.send("/pair/cmd", 1, "realign", "the test asks")
                    deadline = time.monotonic() + 6.0
                    bits = None
                    while bits is None and time.monotonic() < deadline:
                        with peer.lock:
                            shows = [args for a, args in peer.frames if a == "/pair/seat"]
                        if len(shows) > before:
                            bits = shows[-1][3]
                        time.sleep(0.1)
                    check(bits is not None and bits & (1 << 20), f"processing (main): the show it sends says that it is processing ({bits})")

                    got = wait_cmd(peer, "processing", 2, 20.0)
                    check(len(got) == 2 and got[1][2] == 0, f"processing (main): stopped at the screen, and the backup is told ({got})")
                finally:
                    run.end()
                    peer.close()

                # As BACKUP: the engine starts and stops with the main's
                ran += 1
                peer = None
                run = Run(exe, as_backup, wfs=show_with_tablet())
                try:
                    run.app.wait_for_oscquery()
                    check(run.wait("Audio device changed:", 30.0), "processing (backup): its audio device is open")
                    peer = Peer(as_main=True)
                    check(peer.connect(), "processing (backup): it dials its main")
                    peer.wait_frame("/pair/hello")
                    peer.hello("main", sending=1, fresh=0)
                    peer.beating = True
                    check(run.wait("Pair: gate closed"), "processing (backup): follows")
                    check("Starting audio engine:" not in run.text(), "processing (backup): silent until the main says")

                    peer.send("/pair/cmd", 1, "processing", 1)
                    check(run.wait("Pair: processing switched on, as on the other computer") and run.wait("Starting audio engine:", 10.0),
                          "processing (backup): the main starts, and its engine starts")
                    time.sleep(3.5)
                    check(cmds(peer, "processingRefused") == [], "processing (backup): nothing is refused")
                    peer.send("/pair/cmd", 2, "processing", 0)
                    check(run.wait("Pair: processing switched off, as on the other computer") and run.wait("Processing disabled", 6.0),
                          "processing (backup): the main stops, and it stops")
                finally:
                    run.end()
                    if peer is not None:
                        peer.close()

        if wanted("note"):
            def recalls(p):
                with p.lock:
                    return [args[1:] for a, args in p.frames if a == "/pair/cmd" and len(args) > 1 and args[1] == "recall"]

            def answers(p):
                with p.lock:
                    return [args[2] for a, args in p.frames if a == "/pair/cmd" and len(args) > 2 and args[1] == "noteTaken"]

            # As MAIN, without a MIDI input and then with one: the backup's note
            try:
                import vmidi
                port = vmidi.VirtualPort("WFS pair check")
            except Exception as e:  # noqa: BLE001 - no virtual MIDI driver here
                port = None
                print(f"SKIP note with a MIDI input of its own: {e}", flush=True)

            snapshot = None
            for own_input in (False, True):
                if own_input and port is None:
                    continue
                ran += 1
                how = "note (main with a MIDI input)" if own_input else "note (main)"
                if own_input:
                    from midi_snapshot_check import inject_settings      # the port is found by its name
                    inject_settings("pair-check", port.name)
                peer = Peer(as_main=False)
                osc = common.OSCSender()
                wfs_note = show_with_tablet()
                run = Run(exe, as_main, wfs=wfs_note, ai=True)
                try:
                    run.app.wait_for_mcp()
                    run.app.wait_for_oscquery()
                    check(run.wait("Configuration reloaded", 30.0), f"{how}: its show is open")
                    check(peer.connect(), f"{how}: a backup dials it")
                    peer.wait_frame("/pair/hello")
                    peer.hello("backup", sending=0, fresh=1)
                    peer.beating = True
                    check(run.wait("Pair: Main - sending [leading] (link up)"), f"{how}: leads")
                    osc.send("/wfs/input/positionX", [("i", 1), ("f", 2.75)])
                    check(wait_value("/wfs/input/1/positionX", 2.75), f"{how}: a value to store")
                    run.app.tool_confirmed("snapshot_store", {"name": "Pair Note"})
                    osc.send("/wfs/input/positionX", [("i", 1), ("f", -1.5)])
                    check(wait_value("/wfs/input/1/positionX", -1.5), f"{how}: and moved away from")
                    peer.send("/pair/cmd", 1, "recall", "golden-project", "Pair Note", 1, 1)
                    if own_input:
                        check(run.wait("is left out: this one listens to its own MIDI input"), f"{how}: the backup's note is left out")
                        time.sleep(1.0)
                        check(abs(value_of("/wfs/input/1/positionX") + 1.5) < 0.01, f"{how}: and nothing is recalled")
                        peer.send("/pair/cmd", 2, "recall", "golden-project", "Pair Note", 1, 0)
                    check(wait_value("/wfs/input/1/positionX", 2.75, 6.0),
                          f"{how}: " + ("recalled at the backup's screen, it still is here" if own_input else "the backup's note recalls the snapshot"))
                    if not own_input:
                        deadline = time.monotonic() + 5.0
                        while not answers(peer) and time.monotonic() < deadline:
                            time.sleep(0.1)
                        check(answers(peer) == ["Pair Note"], f"{how}: and it says that it did ({answers(peer)})")
                    snapshot = (wfs_note.parent / "snapshots" / "inputs" / "Pair Note.xml").read_bytes()
                finally:
                    run.end()
                    peer.close()
                    osc.close()
                    write_settings(base, device, None, open_last=False)
            if port is not None:
                port.close()

            # As BACKUP: its own note goes up; one that comes while the main falls silent is recalled here
            ran += 1
            peer = None
            wfs_note = show_with_tablet()
            (wfs_note.parent / "snapshots" / "inputs").mkdir(parents=True, exist_ok=True)
            (wfs_note.parent / "snapshots" / "inputs" / "Pair Note.xml").write_bytes(snapshot)
            later = ",".join(f"midinote@{ms}" for ms in range(36000, 44000, 250))
            run = Run(exe, as_backup + ["--link-timeout=1.5"], {"WFS_TEST_PAIR_LOCAL": "midinote@26000," + later}, wfs=wfs_note)
            try:
                run.app.wait_for_oscquery()
                check(run.wait("Configuration reloaded", 30.0), "note (backup): its show is open")
                peer = Peer(as_main=True)
                check(peer.connect(), "note (backup): it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "note (backup): follows")
                check("TEST: at the screen" not in run.text(), "note (backup): linked before the note")
                deadline = time.monotonic() + 30.0
                while not recalls(peer) and time.monotonic() < deadline:
                    time.sleep(0.05)
                check(recalls(peer) == [["recall", "golden-project", "Pair Note", 1, 1]], f"note (backup): a note goes up, marked as one ({recalls(peer)})")
                time.sleep(0.5)
                check(abs(value_of("/wfs/input/1/positionX") - 2.75) > 0.01, "note (backup): and is not recalled here")
                while len(recalls(peer)) < 2 and time.monotonic() < deadline + 15.0:
                    time.sleep(0.02)
                peer.beating = False        # the main dies; the notes go on for longer than the link's timeout
                check(run.wait("came while the other computer fell silent, is recalled here", 10.0), "note (backup): the main silent: the note it was sent last is recalled here")
                check(wait_value("/wfs/input/1/positionX", 2.75, 6.0), "note (backup): with its values")
            finally:
                run.end()
                if peer is not None:
                    peer.close()

        if wanted("step"):
            import zlib

            def of(p, address):
                with p.lock:
                    return [args for a, args in p.frames if a == address]

            def cmd(p, name):
                return [args for args in of(p, "/pair/cmd") if len(args) > 1 and args[1] == name]

            def shows(p):
                out, buf = [], b""
                for _counter, part, count, _bits, _folder, blob in of(p, "/pair/seat"):
                    buf = blob if part == 0 else buf + blob
                    if part + 1 == count:
                        out.append(zlib.decompress(buf).decode("utf-8"))
                return out

            def at_rest(p, least=1200, timeout=8.0):
                """The next summary that says the show has been at rest for a while."""
                deadline = time.monotonic() + timeout
                seen = len(of(p, "/pair/summary"))
                while time.monotonic() < deadline:
                    got = of(p, "/pair/summary")
                    if len(got) > seen and got[-1][0] >= least:
                        return got[-1]
                    time.sleep(0.1)
                return None

            # As MAIN: what its show comes to, twice a second
            ran += 1
            peer = Peer(as_main=False)
            osc = common.OSCSender()
            wfs_main = show_with_tablet()
            (wfs_main.parent / "ir").mkdir(exist_ok=True)
            (wfs_main.parent / "ir" / "Hall.wav").write_bytes(b"x" * 1234)
            (wfs_main.parent / "samples").mkdir(exist_ok=True)
            (wfs_main.parent / "samples" / ".DS_Store").write_bytes(b"left by a file browser")
            run = Run(exe, as_main, {"WFS_TEST_PAIR_COUNTED": "1"}, wfs=wfs_main, ai=True)
            summary_before = summary_after = show_after = None
            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                check(run.wait("Configuration reloaded", 30.0), "step (main): its show is open")
                check(peer.connect(), "step (main): a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "step (main): leads")

                time.sleep(3.2)
                got = of(peer, "/pair/summary")
                check(4 <= len(got) <= 8, f"step (main): it says what its show comes to twice a second ({len(got)} in 3.2 s)")

                # (a first move, which also marks the show's positions as somebody's: a value of its Config)
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 1.5)])
                check(wait_value("/wfs/input/1/positionX", 1.5), "step (main): a first value is moved")
                summary_before = at_rest(peer)
                check(summary_before is not None, "step (main): and for how long the show has been at rest")
                if summary_before is not None:
                    names = summary_before[4::2]
                    check("Inputs" in names and "Outputs" in names and "Config" in names and "AudioPatch" not in names
                          and summary_before[3] == "golden-project" and len(names) == len(set(names)),
                          f"step (main): a number for each section of the show, none for the patch, and its folder's name ({names})")

                    # One value moved: its section's number and no other
                    osc.send("/wfs/input/positionX", [("i", 1), ("f", 2.5)])
                    check(wait_value("/wfs/input/1/positionX", 2.5), "step (main): a value is moved")
                    time.sleep(0.7)
                    moving = of(peer, "/pair/summary")[-1]
                    check(moving[0] < 1200, f"step (main): the show is no longer at rest ({moving[0]} ms)")
                    summary_after = at_rest(peer)
                    check(summary_after is not None, "step (main): then at rest again")
                    if summary_after is not None:
                        before = dict(zip(summary_before[4::2], summary_before[5::2]))
                        after = dict(zip(summary_after[4::2], summary_after[5::2]))
                        changed = [n for n in after if after[n] != before.get(n)]
                        counted = [l.split("Pair: counted ", 1)[1] for l in run.text().splitlines() if "Pair: counted " in l]
                        check(changed == ["Inputs"], f"step (main): the number of its section changed, and no other ({changed}; "
                                                     f"counted: {counted[-6:]})")

                # What the backup answers is said
                peer.send("/pair/verdict", 0, 1, "Inputs", 1, 1, "A device", 0, 12, "")
                check(run.wait("Pair: the other computer's show differs from this one's: Inputs"),
                      "step (main): the backup says its show differs, and this one says so")
                peer.send("/pair/verdict", 1, 1, "", 1, 1, "A device", 0, 12, "")
                check(run.wait("Pair: the other computer holds the same show as this one"),
                      "step (main): the backup says it holds the same show, and this one says so")

                # Its media files go with its show, by name and size
                peer.send("/pair/cmd", 1, "realign", "the test asks")
                deadline = time.monotonic() + 25.0
                while not cmd(peer, "media") and time.monotonic() < deadline:
                    time.sleep(0.2)
                media = cmd(peer, "media")
                check(media and media[-1][2:] == ["golden-project", "ir/Hall.wav|1234"],
                      f"step (main): the list of its media files goes with its show, by name and size ({media[-1][2:] if media else None})")
                deadline = time.monotonic() + 10.0
                while not shows(peer) and time.monotonic() < deadline:
                    time.sleep(0.2)
                got = shows(peer)
                if got:
                    show_after = got[-1]
            finally:
                run.end()
                peer.close()
                osc.close()

            # As BACKUP: compares, says, and asks
            ran += 1
            peer = None
            run = Run(exe, as_backup, wfs=show_with_tablet(), ai=True)
            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                check(run.wait("Configuration reloaded", 30.0), "step (backup): its show is open")
                check(summary_before is not None and summary_after is not None and show_after is not None,
                      "step (backup): the main's numbers and its show captured to work with")
                peer = Peer(as_main=True)
                check(peer.connect(), "step (backup): it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                check(run.wait("Pair: gate closed"), "step (backup): follows")

                counter = [1]

                def send_show(xml):
                    packed = zlib.compress(xml.encode("utf-8"))
                    peer.send("/pair/seat", counter[0], 0, 1, 0, "golden-project", packed)
                    counter[0] += 1

                def say(summary, times, quiet=5000):
                    for _ in range(times):
                        peer.send("/pair/summary", quiet, *summary[1:])
                        time.sleep(0.5)

                def verdict():
                    got = of(peer, "/pair/verdict")
                    return got[-1] if got else None

                def asks(why):
                    return [a for a in cmd(peer, "realign") if a[2] == why]

                if summary_before is not None and summary_after is not None and show_after is not None:
                    # It asked for the main's show when it linked: nothing is compared before that has come
                    say(summary_before, 6)
                    v = verdict()
                    check(v is not None and v[0] == -1 and v[9] == "busy", f"step (backup): nothing is said while the show it asked for has not come ({v})")

                    # The main's show after the move: taken, one value
                    send_show(show_after)
                    check(run.wait("value(s) and 0 part(s) taken from the other computer's show", 10.0),
                          "step (backup): the main's show is taken")
                    say(summary_after, 6)
                    v = verdict()
                    check(v is not None and v[0] == 1 and v[1] == 1 and v[2] == "",
                          f"step (backup): the same show as the main's: it says so ({v})")
                    check(run.wait("Pair: this computer holds the same show as the other one"), "step (backup): and in its log")
                    check(v is not None and len(v) == 11 and v[3] == 0 and isinstance(v[5], str) and v[9] == "",
                          f"step (backup): with its processing, its audio device, its dropouts and its load ({v[3:] if v else None})")

                    # A main that is not at rest is not compared with
                    say(summary_before, 4, quiet=100)
                    check(verdict()[0] == 1, "step (backup): a main whose show is changing is not compared with")

                    # At rest and not the same, twice: said, and the main's show asked for
                    say(summary_before, 5)
                    v = verdict()
                    check(v[0] == 0 and v[2] == "Inputs", f"step (backup): a section that differs twice in a row at rest is said ({v})")
                    check(run.wait("Pair: this computer's show differs from the other one's: Inputs"), "step (backup): and in its log")
                    why = "the two shows differ: Inputs"
                    deadline = time.monotonic() + 5.0
                    while not asks(why) and time.monotonic() < deadline:
                        time.sleep(0.1)
                    check(len(asks(why)) == 1, f"step (backup): it asks the main for its show ({[a[2] for a in cmd(peer, 'realign')]})")

                    # The show comes and mends nothing (the main says numbers that are not its show's):
                    # still said, and not asked for again
                    send_show(show_after)
                    time.sleep(1.0)
                    say(summary_before, 8)
                    v = verdict()
                    check(v[0] == 0 and len(asks(why)) == 1,
                          f"step (backup): a difference the main's show does not mend stays said, and is asked for once ({len(asks(why))})")

                    # The main's true numbers again: the same
                    say(summary_after, 5)
                    check(verdict()[0] == 1, f"step (backup): the main's numbers are this show's again: the same ({verdict()})")

                    # A media file the main has and this computer has not
                    peer.send("/pair/cmd", counter[0], "media", "golden-project", "ir/Hall.wav|1234")
                    counter[0] += 1
                    check(run.wait("Pair: 1 media file(s) of the other computer's show are missing here or are not the same: ir/Hall.wav", 25.0),
                          "step (backup): a media file of the main's show that is not here is said")
                    say(summary_after, 3)
                    v = verdict()
                    check(v[0] == 1 and v[1] == 0 and v[8] == "1 media file(s) missing here or not the same: ir/Hall.wav",
                          f"step (backup): and the verdict says the show is not the main's, in one sentence ({v})")

                    # A main that no longer says what its show comes to: what was found is not
                    # known to hold, and is no longer said
                    time.sleep(33.0)
                    v = verdict()
                    check(v[0] == -1 and v[2] == "", f"step (backup): not compared for half a minute, it no longer says what it found ({v})")
                    check(run.wait("Pair: the two shows have not been compared for", 3.0)
                          and "the other computer does not say what its show comes to" in run.text(),
                          "step (backup): and its log says what is in the way")
            finally:
                run.end()
                if peer is not None:
                    peer.close()

        if wanted("w2"):
            import json
            import urllib.request

            def node(name):
                return common.oscquery_get("/wfs/pair/" + name)[0]

            def wait_node(name, value, timeout=6.0):
                deadline = time.monotonic() + timeout
                while time.monotonic() < deadline:
                    if node(name) == value:
                        return True
                    time.sleep(0.15)
                return False

            # As MAIN over a mock backup
            ran += 1
            peer = Peer(as_main=False)
            osc = common.OSCSender()
            run = Run(exe, as_main, wfs=show_with_tablet(), ai=True)
            try:
                run.app.wait_for_mcp()
                run.app.wait_for_oscquery()
                check(run.wait("Configuration reloaded", 30.0), "w2 (main): its show is open")
                alone = {n: node(n) for n in ("role", "state", "linked", "sending", "peer", "peerInStep", "alarm")}
                check(alone == {"role": "main", "state": "alone", "linked": 0, "sending": 1, "peer": "", "peerInStep": "unknown", "alarm": ""},
                      f"w2 (main): alone, its nodes say so ({alone})")
                with urllib.request.urlopen(f"http://127.0.0.1:{common.OSCQUERY_HTTP_PORT}/wfs/pair", timeout=5.0) as resp:
                    tree = json.loads(resp.read().decode("utf-8"))["CONTENTS"]
                check(tree["role"]["ACCESS"] == 1 and tree["role"]["TYPE"] == "s" and tree["linked"]["TYPE"] == "i"
                      and all(tree[c]["ACCESS"] == 2 and "VALUE" not in tree[c] for c in ("takeOver", "handOver", "keep", "realign"))
                      and len(tree) == 20,
                      f"w2 (main): sixteen read-only nodes and four commands ({len(tree)}: {sorted(tree)})")

                check(peer.connect(), "w2 (main): a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "w2 (main): leads")
                check(wait_node("state", "leading") and node("linked") == 1 and node("peer") == "127.0.0.1" and node("sending") == 1,
                      "w2 (main): linked and leading, its nodes say so")
                told = common.tool_payload(run.app.tool("pair_get_status", {}))
                told = told if isinstance(told, dict) else {}
                told = told.get("result", told) if isinstance(told.get("result", told), dict) else told
                check(told.get("role") == "main" and told.get("state") == "leading" and told.get("sending") == 1 and len(told) >= 16,
                      f"w2 (main): the assistant's interface reads the same ({ {k: told.get(k) for k in ('role', 'state', 'sending')} })")

                # Where each takes its control messages
                # (said when the link is made, and again when what it says changes: the last one counts)
                deadline = time.monotonic() + 8.0
                ports = None
                while time.monotonic() < deadline:
                    with peer.lock:
                        said = [args for a, args in peer.frames if a == "/pair/ports"]
                    ports = said[-1] if said else None
                    if ports is not None and ports[1:] == [common.OSC_UDP_PORT, common.OSCQUERY_HTTP_PORT]:
                        break
                    time.sleep(0.2)
                check(ports is not None and ports[1:] == [common.OSC_UDP_PORT, common.OSCQUERY_HTTP_PORT],
                      f"w2 (main): it tells the backup where it takes its control messages ({ports})")
                peer.send("/pair/ports", "10.0.0.7", 8000, 5005)
                check(run.wait("Pair: the other computer takes its control messages at 10.0.0.7, UDP port 8000, OSCQuery port 5005"),
                      "w2 (main): and takes the backup's")
                peer.send("/pair/ports", "127.0.0.1:99", 8001, 0)
                check(run.wait("Pair: the other computer takes its control messages at 127.0.0.1, UDP port 8001, no OSCQuery"),
                      "w2 (main): an address no controller could be pointed at is replaced by the link's own")

                # What the one that follows says
                for _ in range(3):
                    peer.send("/pair/verdict", 0, 0, "Inputs", 1, 1, "A device", 0, 12, "1 media file(s) missing here or not the same: a.wav")
                    time.sleep(0.4)
                said = {n: node(n) for n in ("peerInStep", "peerDiffers", "peerShowMatch", "peerShowDiffers", "peerProcessing")}
                check(said == {"peerInStep": "no", "peerDiffers": "Inputs", "peerShowMatch": "no",
                               "peerShowDiffers": "1 media file(s) missing here or not the same: a.wav", "peerProcessing": "yes"},
                      f"w2 (main): what the backup says of the two shows is in its nodes ({said})")
                check(wait_node("peerInStep", "unknown", 8.0) and node("peerDiffers") == "",
                      "w2 (main): a backup that says nothing any more is no longer quoted")

                # A difference that stays is an alarm: the banner's, the tablets', the controllers'
                check(node("alarm") == "", f"w2 (main): no alarm for a difference of a second ({node('alarm')})")
                deadline = time.monotonic() + 10.0
                while time.monotonic() < deadline and not node("alarm").startswith("The two computers"):
                    peer.send("/pair/verdict", 0, 1, "Inputs", 1, 1, "A device", 0, 12, "")
                    time.sleep(0.4)
                check(node("alarm") == "The two computers do not hold the same show: Inputs",
                      f"w2 (main): a difference that stays for five seconds is an alarm ({node('alarm')})")
                peer.send("/pair/verdict", 1, 1, "", 1, 1, "A device", 0, 12, "")
                check(wait_node("alarm", "", 3.0), "w2 (main): gone the moment the two agree")

                # A backup that is there and acts on nothing
                peer.acted_at = time.monotonic()
                check(wait_node("alarm", "The other computer is there but acts on nothing.", 8.0),
                      "w2 (main): a backup that is there and acts on nothing is an alarm")
                peer.acted_at = None
                check(wait_node("alarm", "", 5.0), "w2 (main): gone when it acts again")

                # The commands, over OSC
                osc.send("/wfs/pair/takeOver", [])
                check(run.wait("Pair: takeOver asked over the network by 127.0.0.1: refused ("),
                      "w2 (main): Take over on the computer that sends already is refused, as its button would be")
                osc.send("/wfs/pair/dance", [])
                check(run.wait("Pair: dance asked over the network by 127.0.0.1: not a command of the pair"),
                      "w2 (main): what is not a command is said")
                x = "/wfs/input/1/positionX"
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 1.75)])
                check(wait_value(x, 1.75), "w2 (main): (a control message is acted on)")
                with peer.lock:
                    seats = len([1 for a, _args in peer.frames if a == "/pair/seat"])
                osc.send("/wfs/pair/realign", [])
                check(peer.wait_frame("/pair/seat", 8.0) is not None and run.wait("Pair: realign asked over the network by 127.0.0.1"),
                      "w2 (main): Realign sends its show to the backup")

                # Asked twenty times in a row, and once more inside a bundle: one show a second at most
                def shows_sent():
                    with peer.lock:
                        return len([1 for a, args in peer.frames if a == "/pair/seat" and args[1] == 0])
                before = shows_sent()
                for _ in range(20):
                    osc.send("/wfs/pair/realign", [])
                inner = common.encode_message("/wfs/pair/realign", [])
                osc.send_raw(b"#bundle\0" + struct.pack(">q", 1) + struct.pack(">i", len(inner)) + inner)
                time.sleep(2.6)
                sent = shows_sent() - before
                check(1 <= sent <= 3, f"w2 (main): asked twenty-one times in a row, once of them in a bundle, it sends its show once a second at most ({sent} in 2.6 s)")
                asked = run.text().count("realign asked over the network")
                check(asked <= 8, f"w2 (main): and does not fill its log with them ({asked} lines)")

                # The release of a button that said 1 when pressed is nothing
                osc.send("/wfs/pair/handOver", [("i", 0)])
                time.sleep(0.8)
                check(node("state") == "leading", "w2 (main): a command with a 0, the release of a button, does nothing")
                streamed = [r for r in peer.records() if b"/wfs/pair/" in r[5]]
                check(streamed == [], f"w2 (main): a command of the pair is never streamed to the backup ({len(streamed)})")

                osc.send("/wfs/pair/handOver", [])
                check(peer.wait_frame("/pair/hold", 8.0) is not None and run.wait("Pair: Main - following [following] (handOver)"),
                      "w2 (main): Hand over, over the network: the main follows")
                check(wait_node("state", "following") and node("sending") == 0, "w2 (main): and its nodes say so")

                # A controller sends its command to both computers: the copy that arrives on the
                # one whose seat has just changed is not for it
                osc.send("/wfs/pair/takeOver", [])
                check(run.wait("Pair: takeOver asked over the network by 127.0.0.1: refused, the seat has just changed"),
                      "w2 (main): a command that arrives as the seat has just changed is refused: it was the other computer's")
                time.sleep(1.3)
                check(node("state") == "following", "w2 (main): and the seat stays")

                # It follows now, its gate is closed: a command of the pair still gets through
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 2.25)])
                time.sleep(0.6)
                check(abs(value_of(x) - 2.25) > 1e-3, "w2 (main): following, it does not act on a control message")
                osc.send("/wfs/pair/takeOver", [])
                check(run.wait("[leading] (takeOver)", 8.0) and wait_node("sending", 1),
                      "w2 (main): Take over, over the network, on the computer that follows: it sends again")
            finally:
                run.end()
                peer.close()
                osc.close()

            # With no role
            ran += 1
            osc = common.OSCSender()
            run = Run(exe, [], wfs=show_with_tablet())
            try:
                run.app.wait_for_oscquery()
                check(run.wait("Configuration reloaded", 30.0), "w2 (none): its show is open")
                check(node("role") == "none" and node("sending") == 1 and node("linked") == 0,
                      "w2 (none): a computer with no role says so, and that it is the one to listen to")
                osc.send("/wfs/pair/takeOver", [])
                check(run.wait("Pair: takeOver asked over the network by 127.0.0.1: refused, this computer is not half of a pair"),
                      "w2 (none): and refuses the pair's commands")
            finally:
                run.end()
                osc.close()

        if wanted("presses"):
            # The second seat: what is pressed at one screen is said to the other
            # computer, each control as its place in the window, and what the other
            # says is found again on this screen
            ran += 1
            peer = Peer(as_main=False)
            run = Run(exe, as_main, {"WFS_TEST_PAIR_PRESS": "1"}, wfs=show_with_tablet(), ai=True)
            try:
                run.app.wait_for_mcp()
                check(peer.connect(), "presses: a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "presses: leads")

                def said():
                    with peer.lock:
                        return [args for a, args in peer.frames if a == "/pair/presses"]

                # Nine seconds after its launch the app shows its Inputs tab and holds its joystick
                check(run.wait("PAIR-PRESS holds the joystick", 30.0), "presses: (its joystick is held, as by a finger)")
                deadline = time.monotonic() + 3.0
                while time.monotonic() < deadline and not any(said()):
                    time.sleep(0.05)
                held = next((args for args in said() if args), [])
                check(len(held) == 3 and all(isinstance(x, str) and x.startswith("T5|C1|P") for x in held),
                      f"presses: it says three places to the other computer: the joystick and the two fields it moves ({held})")
                check(len({x.rsplit("|", 1)[1] for x in held}) == 2,
                      f"presses: each with its kind, a control of the app's own and two text fields ({[x.rsplit('|', 1)[1] for x in held]})")

                # The same places said back: they are this screen's, and are boxed for the other seat
                peer.send("/pair/presses", *held)
                check(run.wait("PAIR-PRESS 3 heard, 3 on this screen, 0 marker(s)", 4.0),
                      "presses: the places it is told are found again on its own screen")
                time.sleep(1.0)
                again = [args for args in said() if args]
                check(len(again) >= 3, f"presses: while it is held, said again several times a second ({len(again)} frames)")

                check(run.wait("PAIR-PRESS lets the joystick go", 8.0), "presses: (the joystick is let go)")
                deadline = time.monotonic() + 3.0
                while time.monotonic() < deadline and (not said() or said()[-1]):
                    time.sleep(0.05)
                check(said()[-1] == [], "presses: let go, it says that nothing is held")

                # What it is told and nobody says again is let go by itself
                check(run.wait("PAIR-PRESS 0 heard, 0 on this screen, 0 marker(s)", 5.0),
                      "presses: what the other computer stops saying is let go here after a second and a half")

                # A marker moved on the other computer's Map, and a place that is not on this screen
                peer.send("/pair/presses", "M|0|1", "T2|C1|P3:9|Kx0", "nonsense")
                check(run.wait("PAIR-PRESS 3 heard, 2 on this screen, 1 marker(s)", 4.0),
                      "presses: a marker moved there is held here with the two fields of its input; a place of another tab is on no screen here")
                peer.send("/pair/presses")
                check(run.wait("PAIR-PRESS 0 heard, 0 on this screen, 0 marker(s)", 4.0), "presses: and let go when the other says so")
            finally:
                run.end()
                peer.close()

        if wanted("w3"):
            def pairs(t, mark=0):
                return [(tt, args) for a, tt, args in t.since(mark) if a == "/remote/pair"]

            def wait_pair(t, wanted_state, mark=0, timeout=8.0):
                deadline = time.monotonic() + timeout
                while time.monotonic() < deadline:
                    got = [args for _tt, args in pairs(t, mark) if args[1] == wanted_state]
                    if got:
                        return got[-1]
                    time.sleep(0.1)
                return None

            # As BACKUP: waiting, following, taking over
            ran += 1
            tablet = MockTablet()
            peer = None
            run = Run(exe, as_backup, wfs=show_with_tablet())
            try:
                run.app.wait_for_oscquery()
                check(tablet.wait_for(lambda msgs: any(a == "/remote/heartbeat" for a, _t, _a in msgs), 30.0) is not None,
                      "w3 (backup): waiting, it shakes hands with the tablet")
                said = wait_pair(tablet, "waiting")
                check(said is not None and said[0] == "backup" and said[2] == 0 and said[3] == -1 and "main" in said[4].lower(),
                      f"w3 (backup): and tells it that it is a backup that waits, with what to know ({said})")
                check(pairs(tablet) and pairs(tablet)[-1][0].lstrip(",") == "ssiis", f"w3 (backup): as two texts, two numbers and a text ({pairs(tablet)[-1][0]})")

                # After every ping and heartbeat
                mark = tablet.mark()
                time.sleep(4.5)
                later = [a for a, _tt, _args in tablet.since(mark)]
                beats = len([a for a in later if a in ("/remote/heartbeat", "/remote/ping")])
                check(beats >= 1 and later.count("/remote/pair") == beats,
                      f"w3 (backup): once after every ping and heartbeat ({beats} of them, {later.count('/remote/pair')} of it)")
                check(said_beyond_handshake(tablet, 0) == [], f"w3 (backup): and still nothing else ({said_beyond_handshake(tablet, 0)[:5]})")

                # A change is said at once
                peer = Peer(as_main=True)
                check(peer.connect(), "w3 (backup): it dials its main")
                peer.wait_frame("/pair/hello")
                peer.hello("main", sending=1, fresh=0)
                peer.beating = True
                mark = tablet.mark()
                t0 = time.monotonic()
                said = wait_pair(tablet, "following", mark, 6.0)
                at_once = time.monotonic() - t0
                check(said is not None and said[0] == "backup" and said[2] == 1 and said[4] == "",
                      f"w3 (backup): linked, it tells the tablet that it follows ({said})")
                since = [a for a, _tt, _args in tablet.since(mark)]
                first = since.index("/remote/pair") if "/remote/pair" in since else -1
                check(first >= 0 and not any(a in ("/remote/heartbeat", "/remote/ping") for a in since[:first]),
                      f"w3 (backup): at once, without waiting for the next heartbeat ({at_once:.1f} s, after {since[:first]})")

                # The main dies: it sends, and the tablet gets its state
                peer.beating = False
                peer.drop()
                mark = tablet.mark()
                said = wait_pair(tablet, "alone", mark, 8.0)
                check(said is not None and said[2] == 0 and said[4] != "",
                      f"w3 (backup): its main lost, it tells the tablet that it is the one that sends, and why ({said})")
                check(tablet.wait_for(find_dump, 10.0) is not None, "w3 (backup): and gives it its whole state")
            finally:
                run.end()
                if peer is not None:
                    peer.close()
                tablet.close()

            # With no role: never
            ran += 1
            tablet = MockTablet()
            run = Run(exe, [], wfs=show_with_tablet())
            try:
                run.app.wait_for_oscquery()
                check(tablet.wait_for(find_dump, 30.0) is not None, "w3 (none): a tablet connects and gets its dump")
                time.sleep(3.0)
                check(pairs(tablet) == [], f"w3 (none): a computer with no role says nothing of a pair ({len(pairs(tablet))})")
            finally:
                run.end()
                tablet.close()

        if wanted("w4") or wanted("export"):
            from godot_mock import osc_message, parse_message

            class MockGoDot:
                """Go.dot's authoring port: answers a declare, and the pair when it knows of pairs."""

                def __init__(self, knows_pairs: bool):
                    self.knows_pairs = knows_pairs
                    self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
                    self.sock.bind(("127.0.0.1", 8010))
                    self.sock.settimeout(0.3)
                    self.got = []           # (time, address, args)
                    self.lock = threading.Lock()
                    self.stop = False
                    self.thread = threading.Thread(target=self._run, daemon=True)
                    self.thread.start()

                def _run(self):
                    while not self.stop:
                        try:
                            data, (host, _port) = self.sock.recvfrom(65536)
                            address, a = parse_message(data)
                        except socket.timeout:
                            continue
                        except Exception:
                            continue
                        with self.lock:
                            self.got.append((time.monotonic(), address, a))
                        if address == "/godot/cmd/mount/declare" and len(a) >= 2:
                            self.sock.sendto(osc_message("/godot/declared", "MCK00001", "updated"), (host, a[1]))
                        elif address == "/godot/cmd/mount/pair" and self.knows_pairs:
                            self.sock.sendto(osc_message("/godot/paired", "MCK00001", "updated"), (host, common.OSC_UDP_PORT))

                def of(self, address):
                    with self.lock:
                        return [(t, a) for t, adr, a in self.got if adr == address]

                def close(self):
                    self.stop = True
                    self.thread.join(timeout=2.0)
                    self.sock.close()

            def show_with_godot() -> Path:
                wfs = show_with_tablet()
                net = wfs.parent / "network.xml"
                text = net.read_text(encoding="utf-8")
                mine = ('<Target id="1" networkTSname="mock-tablet"', '<Target id="2" networkTSname="mock-godot" networkTSdataMode="0" '
                        'networkTSip="127.0.0.1" networkTSport="8010" networkTSrxEnable="1" networkTStxEnable="1" '
                        'networkTSProtocol="10" networkTSqlabPatch="1"/>\n      ')
                assert mine[0] in text, "the fixture's network.xml is not laid out as expected"
                net.write_text(text.replace(mine[0], mine[1] + mine[0], 1), encoding="utf-8")
                return wfs

            def wait_count(g, address, count, timeout):
                deadline = time.monotonic() + timeout
                while len(g.of(address)) < count and time.monotonic() < deadline:
                    time.sleep(0.2)
                return g.of(address)

            if wanted("export"):
                def says(p):
                    with p.lock:
                        return [args[2] for a, args in p.frames if a == "/pair/cmd" and args[1:2] == ["say"]]

                def captures(g, word):
                    return [a for _t, a in g.of("/godot/cmd/cue/capture") if any(isinstance(x, str) and word in x for x in a)]

                def wait_for(got, timeout=8.0):
                    deadline = time.monotonic() + timeout
                    while time.monotonic() < deadline:
                        if got():
                            return True
                        time.sleep(0.2)
                    return bool(got())

                # As MAIN: what the other computer's operator asks for is written from here
                ran += 1
                godot = MockGoDot(knows_pairs=True)
                peer = Peer(as_main=False)
                run = Run(exe, as_main, wfs=show_with_godot(), ai=True)
                try:
                    run.app.wait_for_mcp()
                    run.app.wait_for_oscquery()
                    check(run.wait("Configuration reloaded", 30.0), "export (main): its show is open")
                    run.app.tool_confirmed("snapshot_store", {"name": "Seat Two"})
                    check(peer.connect(), "export (main): a backup dials it")
                    peer.wait_frame("/pair/hello")
                    peer.hello("backup", sending=0, fresh=1)
                    peer.beating = True
                    check(run.wait("Pair: Main - sending [leading] (link up)"), "export (main): leads")

                    peer.send("/pair/cmd", 1, "export", "loadCue", "golden-project", "Seat Two")
                    check(wait_for(lambda: captures(godot, "Seat Two")),
                          f"export (main): a cue the backup's operator asks for is written into Go.dot from here ({len(godot.of('/godot/cmd/cue/capture'))} capture(s))")
                    check(wait_for(lambda: says(peer), 10.0), f"export (main): and what comes of it is said back to that screen ({says(peer)[:2]})")

                    before = len(godot.of("/godot/cmd/cue/capture"))
                    peer.send("/pair/cmd", 2, "export", "loadCue", "another-show", "Seat Two")
                    check(wait_for(lambda: any("show folders do not have the same name" in s for s in says(peer))),
                          "export (main): a snapshot's cue asked from another show's folder is not written, and it says so")
                    peer.send("/pair/cmd", 3, "export", "snapshot", "golden-project", "No Such Snapshot")
                    check(wait_for(lambda: any("is not on the computer that sends" in s for s in says(peer))),
                          "export (main): nor one for a snapshot this computer does not have")
                    time.sleep(1.0)
                    check(len(godot.of("/godot/cmd/cue/capture")) == before, "export (main): nothing went to Go.dot for either")

                    peer.send("/pair/cmd", 4, "export", "samplerSet", "golden-project", 1, 2, "Set B")
                    check(wait_for(lambda: captures(godot, "Set B")), "export (main): a sampler set's cue is written too")
                finally:
                    run.end()
                    peer.close()
                    godot.close()

                # As BACKUP: asked at this screen, passed to the main
                ran += 1
                godot = MockGoDot(knows_pairs=True)
                peer = None
                run = Run(exe, as_backup, wfs=show_with_godot(), ai=True)
                try:
                    run.app.wait_for_mcp()
                    run.app.wait_for_oscquery()
                    peer = Peer(as_main=True)
                    check(peer.connect(), "export (backup): it dials its main")
                    peer.wait_frame("/pair/hello")
                    peer.hello("main", sending=1, fresh=0)
                    peer.beating = True
                    check(run.wait("Pair: gate closed"), "export (backup): follows")

                    run.app.tool_confirmed("snapshot_store", {"name": "From The Second Seat"})
                    run.app.tool_confirmed("snapshot_export_cues", {"name": "From The Second Seat"})

                    def asked():
                        with peer.lock:
                            return [(i, args) for i, (a, args) in enumerate(peer.frames) if a == "/pair/cmd" and args[1:2] == ["export"]]

                    def files():
                        with peer.lock:
                            return [(i, args) for i, (a, args) in enumerate(peer.frames)
                                    if a == "/pair/file" and args[1] == "put" and "From The Second Seat" in args[3]]

                    check(wait_for(asked), "export (backup): a cue asked for at this screen is passed to the main")
                    got = asked()
                    check(got and got[0][1][2:] == ["snapshot", "golden-project", "From The Second Seat"],
                          f"export (backup): what it is, this show's folder and the snapshot's name ({got[0][1][2:] if got else None})")
                    check(files() and got and files()[0][0] < got[0][0],
                          "export (backup): after the snapshot's file, so that the main has it when it is asked")
                    check(run.wait("is passed to the computer that sends, which writes it"), "export (backup): and its log says so")
                    time.sleep(1.5)
                    check(godot.of("/godot/cmd/cue/capture") == [], "export (backup): nothing goes to Go.dot from the computer that follows")
                    peer.send("/pair/cmd", 1, "say", "Cue written (said by the main)")
                    time.sleep(0.5)
                    check("could not be applied" not in run.text(), "export (backup): what the main says of it is taken")
                finally:
                    run.end()
                    if peer is not None:
                        peer.close()
                    godot.close()

            if wanted("w4"):
                # As MAIN, with a Go.dot that knows of pairs
                ran += 1
                godot = MockGoDot(knows_pairs=True)
                peer = Peer(as_main=False)
                run = Run(exe, as_main, wfs=show_with_godot())
                try:
                    run.app.wait_for_oscquery()
                    check(len(wait_count(godot, "/godot/cmd/mount/declare", 1, 30.0)) >= 1, "w4 (main): it declares itself to Go.dot")
                    time.sleep(1.5)
                    check(godot.of("/godot/cmd/mount/pair") == [], "w4 (main): alone, it says nothing of a pair: there is no other one to name")

                    check(peer.connect(), "w4 (main): a backup dials it")
                    peer.wait_frame("/pair/hello")
                    peer.hello("backup", sending=0, fresh=1)
                    peer.beating = True
                    check(run.wait("Pair: Main - sending [leading] (link up)"), "w4 (main): leads")
                    peer.send("/pair/ports", "10.0.0.7", 8001, 5006)
                    deadline = time.monotonic() + 8.0
                    got = godot.of("/godot/cmd/mount/pair")
                    while not (got and got[-1][1][2] == "10.0.0.7") and time.monotonic() < deadline:
                        time.sleep(0.2)
                        got = godot.of("/godot/cmd/mount/pair")
                    check(got and all(a == ["/wfs", "main", "10.0.0.7", 8001, 5006] for _t, a in got),
                          f"w4 (main): it tells Go.dot where the backup takes its control messages ({[a for _t, a in got][-2:]})")
                    check(run.wait("Pair: Go.dot at 127.0.0.1 answers about the pair of processors: updated"), "w4 (main): and takes Go.dot's answer")

                    # Every ten seconds
                    count = len(godot.of("/godot/cmd/mount/pair"))
                    t0 = time.monotonic()
                    got = wait_count(godot, "/godot/cmd/mount/pair", count + 1, 14.0)
                    check(len(got) > count and 8.0 < got[-1][0] - got[count - 1][0] < 12.5,
                          f"w4 (main): and says it again every ten seconds ({got[-1][0] - got[count - 1][0]:.1f} s)")

                    # It hands over: the one that follows says nothing to Go.dot
                    osc = common.OSCSender()
                    osc.send("/wfs/pair/handOver", [])
                    osc.close()
                    check(run.wait("Pair: Main - following [following] (handOver)"), "w4 (main): handed over, it follows")
                    time.sleep(1.0)
                    count = len(godot.of("/godot/cmd/mount/pair")) + len(godot.of("/godot/cmd/mount/declare"))
                    time.sleep(12.0)
                    after = len(godot.of("/godot/cmd/mount/pair")) + len(godot.of("/godot/cmd/mount/declare"))
                    check(after == count, f"w4 (main): following, it says nothing to Go.dot ({after - count} message(s) in 12 s)")
                finally:
                    run.end()
                    peer.close()
                    godot.close()

                # As MAIN, with a Go.dot that has never heard of pairs
                ran += 1
                godot = MockGoDot(knows_pairs=False)
                peer = Peer(as_main=False)
                run = Run(exe, as_main, wfs=show_with_godot())
                try:
                    run.app.wait_for_oscquery()
                    check(len(wait_count(godot, "/godot/cmd/mount/declare", 1, 30.0)) >= 1, "w4 (older Go.dot): it declares itself")
                    check(peer.connect(), "w4 (older Go.dot): a backup dials it")
                    peer.wait_frame("/pair/hello")
                    peer.hello("backup", sending=0, fresh=1)
                    peer.beating = True
                    check(run.wait("Pair: Main - sending [leading] (link up)"), "w4 (older Go.dot): leads")
                    peer.send("/pair/ports", "10.0.0.7", 8001, 5006)
                    check(len(wait_count(godot, "/godot/cmd/mount/pair", 1, 8.0)) >= 1, "w4 (older Go.dot): it tells Go.dot of the pair")
                    check(run.wait("Pair: Go.dot does not answer about the pair of processors (an older version)", 40.0),
                          "w4 (older Go.dot): no answer: it says that this Go.dot works with one processor")
                    time.sleep(11.0)
                    check(run.text().count("Go.dot does not answer about the pair") == 1, "w4 (older Go.dot): said once")
                finally:
                    run.end()
                    peer.close()
                    godot.close()

                # As MAIN, with no Go.dot there at all: nothing is said of its version
                ran += 1
                peer = Peer(as_main=False)
                run = Run(exe, as_main, wfs=show_with_godot())
                try:
                    run.app.wait_for_oscquery()
                    check(run.wait("Configuration reloaded", 30.0), "w4 (no Go.dot): its show is open")
                    check(peer.connect(), "w4 (no Go.dot): a backup dials it")
                    peer.wait_frame("/pair/hello")
                    peer.hello("backup", sending=0, fresh=1)
                    peer.beating = True
                    check(run.wait("Pair: Main - sending [leading] (link up)"), "w4 (no Go.dot): leads")
                    peer.send("/pair/ports", "10.0.0.7", 8001, 5006)
                    time.sleep(32.0)
                    check("Go.dot does not answer about the pair" not in run.text(),
                          "w4 (no Go.dot): a Go.dot that is not running is not called an older one")
                finally:
                    run.end()
                    peer.close()

        if wanted("stall"):
            ran += 1
            peer = Peer(as_main=False)
            osc = common.OSCSender()
            run = Run(exe, as_main, wfs=show_with_tablet())
            x = "/wfs/input/1/positionX"
            msg = common.encode_message
            try:
                run.app.wait_for_oscquery()
                check(peer.connect(), "stall: a backup dials it")
                peer.wait_frame("/pair/hello")
                peer.hello("backup", sending=0, fresh=1)
                peer.beating = True
                check(run.wait("Pair: Main - sending [leading] (link up)"), "stall: leads")

                def flood(count: int) -> float:
                    """Large messages at some 4000 a second, with one that
                    moves input 1 now and then: the longest the app took to
                    act on one of those."""
                    fast = common.OSCSender(delay=0.0)
                    slowest = 0.0
                    took = []
                    for i in range(count):
                        fast.send_raw(msg("/x/pad", [("i", i), ("s", "U" * 1200)]))
                        if i % 40 == 39:
                            time.sleep(0.01)
                        if i % 1500 == 1499:
                            value = round(-2.0 + (i % 9000) / 6000.0 + count / 100000.0, 2)
                            t0 = time.monotonic()
                            osc.send("/wfs/input/positionX", [("i", 1), ("f", value)])
                            ok = wait_value(x, value, 5.0)
                            slowest = max(slowest, time.monotonic() - t0)
                            took.append(f"{time.strftime('%H:%M:%S')} {time.monotonic() - t0:.2f}")
                            if not ok:
                                slowest = 99.0
                                break
                    fast.close()
                    print("[pair] probes: " + ", ".join(took), flush=True)
                    return slowest

                # With a backup that reads, for comparison
                usual = flood(3000)
                check(usual < 2.0 and "link closed" not in run.text(),
                      f"stall: under a flood the main acts on what it is sent, the backup reading (slowest {usual:.2f} s)")

                # The backup goes on beating and reads nothing more. The main
                # must go on with the show, and give the link up by itself.
                peer.reading = False
                slowest = flood(12000)
                check(slowest < max(2.0, 3.0 * usual),
                      f"stall: and as well when the backup takes nothing (slowest {slowest:.2f} s)")
                check(run.wait("Pair: the other computer does not take what it is sent", 20.0)
                      or "has taken nothing for" in run.text(),
                      "stall: and gives up a link whose other end takes nothing")
                check(run.wait("[alone] (link lost)", 10.0), "stall: it goes on alone")
                osc.send("/wfs/input/positionX", [("i", 1), ("f", 1.25)])
                check(wait_value(x, 1.25), "stall: and still acts on what it is sent")
            finally:
                run.end()
                peer.close()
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
