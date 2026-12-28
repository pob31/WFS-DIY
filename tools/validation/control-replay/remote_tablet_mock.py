"""Mock Android tablet for the Remote protocol (v4) — end-to-end checks.

Impersonates the WFS Control tablet over UDP against a live app instance and
asserts the remote-protocol contract:

  1. handshake     /remote/ping arrives as ",ii" (seq, version 4)
  2. dump shape    after pong: /remote/dumpBegin first, /remote/stateComplete
                   last with a matching dump seq; the dump carries a
                   /remote/channelList inventory whose numbers are EXACTLY
                   the channels the body names — no more, no less — and every
                   one of them has a name + position; the selected-channel
                   detailed block (~80 msgs for channel 1) precedes the marker
  3. race          a gesture blast while a full dump is being collected/sent
                   must not swallow the dump (regression for the old
                   incomingProtocol early-return in sendMessagesAsBundles)
  4. resync        /remote/requestResync {1,5} resends those channels;
                   an empty requestResync yields a full dump with a fresh
                   dumpBegin seq (same code path as the project-load re-dump)
  5. shared load   the fixture is patched into an "old project": cluster 1 in
                   Shared Position mode with members 1+2 at diverged positions;
                   load-time invariant enforcement must dump them coincident
  6. release echo  after a /cluster/positionXY drag, the final
                   /remoteInput/positionXY release write must be echoed back
                   for EVERY member (release coords differ from the last drag
                   step, so only the release echo can carry them)
  7. vis mirror    v3 /remote/vis/* contract: config + outputArrays +
                   selection + a delays/levels row pair for the selected
                   channel arrive after connect; /remote/vis/pin N answers
                   with channel N's rows without triggering a channel dump;
                   moving a source refreshes rows at <= ~10 Hz;
                   /remote/vis/request [pin] is answered to the asking
                   tablet with that same state (plus the restated pin's
                   rows) with no dump and no selection change; and a full
                   resync (checked in 5) is followed by the selection and a
                   row pair within ~300 ms of its /remote/stateComplete.
                   On a quiet scene the state also repeats every 2 s
                   (checked in 5); each answer check starts just after a
                   repeat or a drain, so its window closes before the next
                   repeat. A desktop edit of a channel the tablet has
                   NOT selected still reaches it for the state its map
                   draws for every channel — stereo width, axis offset,
                   axis lock and colour — typed by the parameter (",if" /
                   ",ii"). Last before 9, the rig grows over MCP to the
                   desktop maxima (128 outputs + 32 reverbs): the counts
                   and rows are carried in full, and no /remote/vis/*
                   datagram exceeds a 1472 B UDP payload (no IP fragments)
  8. inventory     v4 /remote/channelList: ",i…i" = live count N followed by
                   N interleaved (number, isStereo) pairs in DISPLAY order,
                   a full-replacement snapshot carrying no sequence number.
                   Arity, ranges and number uniqueness are validated, and the
                   fixture is loaded with two channel nodes swapped so the
                   numbers are NOT in ascending order — the count stopped
                   being an enumeration and 1..N is no longer a valid guess.
                   One node is typed stereo, so a flag half hardcoded to 0
                   fails here instead of silently hiding the Stereo Width /
                   Stereo Axis dials on every pair. Both are patched into the
                   project on disk because neither is drivable live:
                   moveInputChannel and the mono/stereo type have no OSC
                   address and no MCP tool, only the channel-list dialog
  9. structural    a delete over MCP retires a permanent number: a standalone
                   /remote/channelList replaces the inventory, the gap it
                   leaves survives into the next full dump, and the highest
                   live number now runs past the live count
 10. array atten   the ten per-input array levels (/remoteInput/arrayAtten1..10,
                   ",if"), seeded on disk for channels 4 and 6: the full dump,
                   a per-channel resync and the selection dump carry all ten
                   at their file values; a tablet write lands in the state
                   (read back over OSCQuery), is range-checked, clamps on
                   dec, reaches the plain-OSC target as /wfs/input/arrayAttenN
                   and is not echoed to the tablet; a desktop edit of the
                   selected channel reaches the tablet; and after a snapshot
                   store + recall no number reaches the tablet as ",is" (the
                   recalled values are text in the tree) before the resync
                   dump. Runs after 7f, before the rig grows in 7g
 11. array mute    session array mutes: the dump carries /remote/array/mute
                   (count 10, then 0/1 per array) all unmuted; it repeats
                   every 2 s; /arrayAdjust/mute 3 1 comes back at once with
                   array 3 alone muted (sent just after a repeat, so only
                   the change broadcast fits the window); array 0 / 11 and a
                   text state are ignored; an input snapshot recall keeps
                   the mute (its resync dump still carries it); a float 0.0
                   unmutes; the plain-OSC target never sees the state. Runs
                   after 10, before 7g
 13. tablet map    the fixture's system.xml carries three drawn Map shapes
                   (a dashed labelled rectangle, an ellipse, a 150-point open
                   line) and outputs.xml hides output 3 on the map: a full
                   dump carries /remote/map/speakers chunks listing exactly
                   the 15 visible outputs and /remote/map/shapes + every
                   /remote/map/shape part (ellipse flattened to 48 closed
                   points, the line open with all 150 in 2 parts, the
                   rectangle's style and label), all under one revision that
                   /remote/map/rev states; no /remote/map/* datagram tops
                   1472 B; /remote/map/rev repeats every 2 s;
                   /remote/map/request 3 is answered with both sets and no
                   dump; and an MCP move of output 1 reaches the tablet as a
                   new speakers revision. Runs after 11, before 7g (it needs
                   the fixture's 16 outputs)
 12. added pair    a stereo channel added over MCP while the tablet is
                   connected arrives listed stereo AND with its stereo image
                   (width, axis offset, axis lock) — the per-channel dump the
                   desktop now sends for every channel that is new or retyped
                   in the inventory, not only the name/position burst — with
                   no full dump; and the inventory repeats every 2 s on a
                   quiet scene, so a lost push heals. Runs last, after 9: it
                   adds a channel

Stdlib-only, follows the control-replay harness conventions (common.py).
Exit codes: 0 pass, 1 mismatch, 2 usage, 3 app failed to start.

Usage:
  python remote_tablet_mock.py [--exe <path-to-WFS-DIY.exe>] [--keep-temp]
"""

from __future__ import annotations

import argparse
import re
import shutil
import socket
import struct
import sys
import tempfile
import threading
import time
from pathlib import Path

from common import (EXIT_MISMATCH, EXIT_PASS, App, OSCSender,
                    copy_fixture_to_temp, find_exe, fixture_wfs,
                    kill_stale_instances, oscquery_get, tool_payload)

EXPECTED_PROTOCOL_VERSION = 4
MOCK_LISTEN_PORT = 9020        # the Remote target's networkTSport in the fixture
APP_RX_PORT = 8000             # networkRxUDPport in the fixture
MAX_CHANNEL_NUMBER = 64        # WFSParameterDefaults::maxInputChannels
MAX_OUTPUTS = 128              # WFSParameterDefaults::maxOutputChannels
MAX_REVERBS = 32               # WFSParameterDefaults::maxReverbChannels
UDP_PAYLOAD_MAX = 1472         # 1500 B Ethernet MTU - 20 B IPv4 - 8 B UDP
VIS_KEEPALIVE_S = 2.0          # MainComponent::visKeepaliveIntervalMs
ARRAY_COUNT = 10               # ArrayMuteState::numArrays
ARRAY_MUTE_REPEAT_S = 2.0      # OSCManager::arrayMuteRepeatIntervalMs (500 ms timer)
MAP_REV_REPEAT_S = 2.0         # OSCManager::remoteMapRevRepeatIntervalMs
MAP_HIDDEN_OUTPUT = 3          # hidden on the map in the patched outputs.xml
MAP_LINE_POINTS = 150          # the open line seeded in system.xml: 2 parts of <= 80
FIXTURE_OUTPUTS = 16

# Fixture channels swapped on disk to make the display order non-ascending,
# the one typed stereo, and the channel deleted at the end. The swap may not
# touch 1 or 2 (the shared-cluster members, picked out of inputs.xml by
# document order); the delete may not touch 1, 2 or 5 (the vis pin target),
# which every later check still addresses by number; the stereo channel must
# survive the delete, so it may not be DELETED_CHANNEL.
REORDER_SWAP = (5, 7)
STEREO_CHANNEL = 7
DELETED_CHANNEL = 3

# Array levels seeded on disk, (channel, array) -> dB; every other level of
# every channel stays at the fixture's 0.0. Channels 4 and 6 are touched by no
# other patch or check. ARRAY_CHANNEL is the one section 10 selects and edits.
ARRAY_SEEDS = {(4, 3): -12.25, (4, 7): -3.5, (6, 10): -60.0}
ARRAY_CHANNEL = 4
OSC_TARGET_PORT = 9010         # the fixture's plain-OSC target ("replay-target")


# ---------------------------------------------------------------------------
# Minimal OSC decoding (messages + #bundle), big-endian per spec
# ---------------------------------------------------------------------------

def _read_padded_string(data: bytes, pos: int) -> tuple[str, int]:
    end = data.index(b"\x00", pos)
    s = data[pos:end].decode("utf-8", errors="replace")
    pos = (end + 4) & ~3
    return s, pos


def decode_packet(data: bytes) -> list[tuple[str, str, list]]:
    """Flatten a datagram into [(address, typetags, args), ...]."""
    out: list[tuple[str, str, list]] = []
    if data.startswith(b"#bundle\x00"):
        pos = 16  # header + timetag
        while pos + 4 <= len(data):
            (size,) = struct.unpack(">i", data[pos:pos + 4])
            pos += 4
            if size <= 0 or pos + size > len(data):
                break
            out.extend(decode_packet(data[pos:pos + size]))
            pos += size
        return out
    try:
        address, pos = _read_padded_string(data, 0)
        if not address.startswith("/"):
            return out
        typetags = ""
        args: list = []
        if pos < len(data) and data[pos:pos + 1] == b",":
            typetags, pos = _read_padded_string(data, pos)
            for tag in typetags[1:]:
                if tag == "i":
                    (v,) = struct.unpack(">i", data[pos:pos + 4]); pos += 4
                elif tag == "f":
                    (v,) = struct.unpack(">f", data[pos:pos + 4]); pos += 4
                elif tag == "s":
                    v, pos = _read_padded_string(data, pos)
                else:
                    return out  # unknown tag — bail on this message
                args.append(v)
        out.append((address, typetags, args))
    except (ValueError, struct.error, IndexError):
        pass
    return out


# ---------------------------------------------------------------------------
# Mock tablet: receive loop with auto ping/heartbeat replies
# ---------------------------------------------------------------------------

class MockTablet:
    def __init__(self, listen_port: int = MOCK_LISTEN_PORT):
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.sock.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 262144)
        self.sock.bind(("127.0.0.1", listen_port))
        self.sock.settimeout(0.2)
        self.tx = OSCSender(port=APP_RX_PORT, delay=0.0)
        self.messages: list[tuple[str, str, list]] = []
        # time.monotonic() at receipt, index for index with self.messages
        # (a parallel list so every (address, typetags, args) unpacking of
        # the log keeps working).
        self.recv_times: list[float] = []
        # (index of its first message in self.messages, UDP payload bytes) for
        # every datagram that carried a /remote/vis/* message: the size is a
        # property of the datagram, which the flattened log no longer has.
        self.vis_datagrams: list[tuple[int, int]] = []
        # Same, for /remote/map/* datagrams.
        self.map_datagrams: list[tuple[int, int]] = []
        self.lock = threading.Lock()
        self.ping_typetags: str | None = None
        self.ping_version: int | None = None
        self.auto_pong = True
        self._stop = threading.Event()
        self.thread = threading.Thread(target=self._run, daemon=True)
        self.thread.start()

    def _run(self) -> None:
        while not self._stop.is_set():
            try:
                data, _addr = self.sock.recvfrom(65536)
            except socket.timeout:
                continue
            except OSError:
                break
            # One receive time per datagram: a bundle's messages arrived
            # together.
            received = time.monotonic()
            msgs = decode_packet(data)
            with self.lock:
                start = len(self.messages)
                self.messages.extend(msgs)
                self.recv_times.extend([received] * len(msgs))
                if any(address.startswith("/remote/vis/")
                       for address, _tt, _a in msgs):
                    self.vis_datagrams.append((start, len(data)))
                if any(address.startswith("/remote/map/")
                       for address, _tt, _a in msgs):
                    self.map_datagrams.append((start, len(data)))
            for address, typetags, args in msgs:
                if address == "/remote/ping" and args:
                    if self.ping_typetags is None:
                        self.ping_typetags = typetags
                        self.ping_version = args[1] if len(args) >= 2 else 1
                    if self.auto_pong:
                        self.tx.send("/remote/pong",
                                     [("i", args[0]),
                                      ("i", EXPECTED_PROTOCOL_VERSION)])
                elif address == "/remote/heartbeat" and args:
                    self.tx.send("/remote/heartbeatAck", [("i", args[0])])

    # -- queries over the accumulated message log ---------------------------

    def snapshot(self) -> list[tuple[str, str, list]]:
        with self.lock:
            return list(self.messages)

    def mark(self) -> int:
        with self.lock:
            return len(self.messages)

    def since(self, mark: int) -> list[tuple[str, str, list]]:
        with self.lock:
            return list(self.messages[mark:])

    def timed_since(self, mark: int) -> list[tuple[float, str, str, list]]:
        """since(mark) with each message's receive time (time.monotonic())
        in front: (time, address, typetags, args)."""
        with self.lock:
            return [(t,) + m for t, m in zip(self.recv_times[mark:],
                                             self.messages[mark:])]

    def vis_datagram_sizes_since(self, mark: int) -> list[int]:
        """UDP payload size of every /remote/vis/* datagram received after
        mark (a mark() taken earlier)."""
        with self.lock:
            return [size for start, size in self.vis_datagrams
                    if start >= mark]

    def map_datagram_sizes_since(self, mark: int) -> list[int]:
        """UDP payload size of every /remote/map/* datagram after mark."""
        with self.lock:
            return [size for start, size in self.map_datagrams
                    if start >= mark]

    def wait_for(self, predicate, timeout: float, mark: int = 0):
        """Poll the log until predicate(messages_since_mark) returns a truthy
        value; None on timeout."""
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            result = predicate(self.since(mark))
            if result:
                return result
            time.sleep(0.1)
        return None

    def wait_for_vis_repeat(self, timeout: float) -> float | None:
        """Wait for the next whole vis state — /remote/vis/config followed by
        a selection and a delays/levels pair — and return the config's
        receive time; None on timeout. On a quiet scene with no request
        pending that is the desktop's repeat, which restarts its keepalive,
        so the next one is VIS_KEEPALIVE_S away: a request sent at once gets
        an answer window the repeat cannot reach."""
        mark = self.mark()
        wanted = {"/remote/vis/selection", "/remote/vis/delays",
                  "/remote/vis/levels"}

        def repeat(_msgs):
            timed = self.timed_since(mark)
            start = next((k for k, (_t, adr, _tt, _a) in enumerate(timed)
                          if adr == "/remote/vis/config"), None)
            if start is None or not wanted <= {adr for _t, adr, _tt, _a
                                               in timed[start + 1:]}:
                return None
            return {"t": timed[start][0]}
        got = self.wait_for(repeat, timeout=timeout, mark=mark)
        return got["t"] if got else None

    def close(self) -> None:
        self._stop.set()
        self.thread.join(2.0)
        self.sock.close()
        self.tx.close()


# ---------------------------------------------------------------------------
# Fixture prep: add a Remote target pointing at the mock
# ---------------------------------------------------------------------------

def add_remote_target(project_dir: Path) -> None:
    net = project_dir / "network.xml"
    text = net.read_text(encoding="utf-8")
    marker = ('networkTSProtocol="1" networkTSqlabPatch="1"/>')
    insert = (marker + '\n'
              '      <Target id="1" networkTSname="mock-tablet" '
              'networkTSdataMode="0" networkTSip="127.0.0.1" '
              f'networkTSport="{MOCK_LISTEN_PORT}" networkTSrxEnable="1" '
              'networkTStxEnable="1" networkTSProtocol="2" '
              'networkTSqlabPatch="1"/>')
    if marker not in text:
        print("[remote-mock] fixture network.xml layout changed; "
              "cannot insert Remote target", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    net.write_text(text.replace(marker, insert, 1), encoding="utf-8")


def make_diverged_shared_cluster(project_dir: Path) -> None:
    """Patch the temp fixture into an 'old project': cluster 1 becomes Shared
    Position (mode 2) and inputs 1+2 join it while keeping their diverged
    fixture positions (-2.0, 1.5) and (2.0, 1.5) — the state an older app
    version could have saved before the invariant existed."""
    system = project_dir / "system.xml"
    text = system.read_text(encoding="utf-8")
    marker = '<Cluster id="1" clusterReferenceMode="0"'
    if marker not in text:
        print("[remote-mock] fixture system.xml layout changed; "
              "cannot set cluster 1 to Shared Position", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    system.write_text(
        text.replace(marker, '<Cluster id="1" clusterReferenceMode="2"', 1),
        encoding="utf-8")

    inputs = project_dir / "inputs.xml"
    text = inputs.read_text(encoding="utf-8")
    if text.count('inputCluster="0"') < 2:
        print("[remote-mock] fixture inputs.xml layout changed; "
              "cannot assign inputs 1+2 to cluster 1", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    # First two occurrences belong to inputs 1 and 2 (document order).
    text = text.replace('inputCluster="0"', 'inputCluster="1"', 2)
    inputs.write_text(text, encoding="utf-8")


# The opening tag carries attributes after the id since the channel model
# (inputChannelType, and the hwInputs fingerprint a save stamps), so match up
# to the tag's own '>' rather than a bare <Input id="N">.
_INPUT_NODE_RE = re.compile(r'[ \t]*<Input id="(\d+)"[^>]*>.*?</Input>\r?\n',
                            re.S)

# system.xml's <InputChannelList> states the same list as the <Input> nodes —
# number, type and display order. A project load cross-checks the two files
# and stops on a confirmation dialog, which nothing here can answer, as soon
# as they disagree beyond order, so every patch to the nodes is mirrored in
# the inventory. Only an input's entry has a type: the outputs' list is beside it.
_INVENTORY_CH_RE = re.compile(r'<Ch n="(\d+)" type=[^>]*/>')


def _swap_spans(text: str, m1: re.Match, m2: re.Match) -> str:
    first, second = sorted((m1, m2), key=lambda m: m.start())
    return (text[:first.start()] + second.group(0)
            + text[first.end():second.start()] + first.group(0)
            + text[second.end():])


def reorder_input_channels(project_dir: Path, a: int, b: int) -> list[int]:
    """Swap two <Input> nodes in the temp fixture, and the matching entries of
    system.xml's channel inventory, and return the resulting display order.
    Tree order IS the display order while the permanent numbers stay put, so
    the loaded project's channel list is not in ascending order — the state a
    desktop drag-reorder saves.

    Patched on disk because nothing can drive a live reorder: moveInputChannel
    is reachable only from the channel-list dialog, with no OSC address and no
    MCP tool behind it.

    Must run AFTER make_diverged_shared_cluster, which picks inputs 1 and 2 out
    of inputs.xml by document order — so neither of them may be swapped."""
    inputs = project_dir / "inputs.xml"
    text = inputs.read_text(encoding="utf-8")
    nodes = list(_INPUT_NODE_RE.finditer(text))
    order = [int(m.group(1)) for m in nodes]
    if a in (1, 2) or b in (1, 2) or a not in order or b not in order:
        print(f"[remote-mock] cannot swap inputs {a} and {b}: not both live "
              f"outside the cluster-1 pair (inputs.xml order {order})",
              file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)

    ia, ib = order.index(a), order.index(b)
    inputs.write_text(_swap_spans(text, nodes[ia], nodes[ib]),
                      encoding="utf-8")

    system = project_dir / "system.xml"
    text = system.read_text(encoding="utf-8")
    entries = list(_INVENTORY_CH_RE.finditer(text))
    listed = [int(m.group(1)) for m in entries]
    if listed != order:
        print(f"[remote-mock] fixture system.xml channel inventory {listed} "
              f"does not match inputs.xml order {order}; cannot mirror the "
              "swap", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    system.write_text(_swap_spans(text, entries[ia], entries[ib]),
                      encoding="utf-8")

    order[ia], order[ib] = b, a
    return order


def _retag(text: str, tag: re.Match, attr: str, value: str) -> str:
    """Set attr="value" on the tag `tag` matched: replaced in place when the
    tag carries it, added at the end otherwise."""
    old = tag.group(0)
    new, n = re.subn(rf'\b{attr}="[^"]*"', f'{attr}="{value}"', old)
    if n == 0:
        end = len(old) - (2 if old.endswith("/>") else 1)
        new = f'{old[:end]} {attr}="{value}"{old[end:]}'
    return text[:tag.start()] + new + text[tag.end():]


def make_stereo_input_channel(project_dir: Path, number: int) -> None:
    """Type one <Input> node stereo in the temp fixture, and its entry in
    system.xml's channel inventory. An all-mono fixture cannot tell a correct
    isStereo flag from one hardcoded to 0, and the flag is the tablet's only
    source of truth for showing the Stereo Width / Stereo Axis dials and the
    picker's pair badge.

    Patched on disk for the same reason as the reorder — the type is settable
    only from the channel-list dialog."""
    inputs = project_dir / "inputs.xml"
    text = inputs.read_text(encoding="utf-8")
    tag = re.search(rf'<Input id="{number}"[^>]*>', text)
    if tag is None:
        print(f'[remote-mock] fixture inputs.xml has no <Input id="{number}">; '
              "cannot type it stereo", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    inputs.write_text(_retag(text, tag, "inputChannelType", "stereo"),
                      encoding="utf-8")

    system = project_dir / "system.xml"
    text = system.read_text(encoding="utf-8")
    entry = re.search(rf'<Ch n="{number}" type=[^>]*/>', text)
    if entry is None:
        print(f'[remote-mock] fixture system.xml has no <Ch n="{number}"/> '
              "inventory entry; cannot type it stereo", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    system.write_text(_retag(text, entry, "type", "stereo"), encoding="utf-8")


def seed_array_sends(project_dir: Path) -> None:
    """Give a few array levels non-default values in the temp fixture's
    inputs.xml (ARRAY_SEEDS), so the dump checks can tell a value loaded from
    the file from the 0.0 default a dropped or zeroed level would read."""
    inputs = project_dir / "inputs.xml"
    text = inputs.read_text(encoding="utf-8")
    for (channel, array), db in ARRAY_SEEDS.items():
        node = next((m for m in _INPUT_NODE_RE.finditer(text)
                     if int(m.group(1)) == channel), None)
        mutes = (re.search(r"<Mutes\b[^>]*>", node.group(0))
                 if node is not None else None)
        if mutes is None or f'inputArrayAtten{array}="' not in mutes.group(0):
            print(f"[remote-mock] fixture inputs.xml has no <Mutes "
                  f"inputArrayAtten{array}> on <Input id=\"{channel}\">; "
                  "cannot seed the array levels", file=sys.stderr)
            raise SystemExit(EXIT_MISMATCH)
        start = node.start() + mutes.start()
        tag = re.compile(r"<Mutes\b[^>]*>").match(text, start)
        text = _retag(text, tag, f"inputArrayAtten{array}", f"{db:.2f}")
    inputs.write_text(text, encoding="utf-8")


def seed_map_shapes(project_dir: Path) -> None:
    """Draw three shapes into the temp fixture's system.xml and hide output
    MAP_HIDDEN_OUTPUT on the map (outputs.xml). Loading them goes through
    applyConfigSection's lift-and-replace, so arriving at all checks that."""
    line = ";".join(f"{i * 0.05 - 3.7:.4f},{0.5 * ((i % 7) - 3) / 3:.4f}"
                    for i in range(MAP_LINE_POINTS))
    block = (
        '    <MapShapes>\n'
        '      <MapShape msType="0" msPosX="1.0" msPosY="2.0" msRotation="0.0"'
        ' msScaleX="2.0" msScaleY="1.0" msColour="ffffc107" msLineWidth="2.0"'
        ' msDashed="1" msLabel="Stage edge"/>\n'
        '      <MapShape msType="1" msPosX="-3.0" msPosY="0.0" msRotation="0.0"'
        ' msScaleX="1.5" msScaleY="1.0" msColour="ff26c6da" msLineWidth="3.0"'
        ' msDashed="0"/>\n'
        '      <MapShape msType="3" msPosX="0.0" msPosY="-2.0" msRotation="0.0"'
        ' msScaleX="1.0" msScaleY="1.0" msColour="ffffffff" msLineWidth="1.0"'
        f' msDashed="0" msVertices="{line}"/>\n'
        '    </MapShapes>\n')
    system = project_dir / "system.xml"
    text = system.read_text(encoding="utf-8")
    if text.count("</Config>") != 1:
        print("[remote-mock] fixture system.xml has no single </Config>; "
              "cannot seed the map shapes", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    # The fixture carries an empty <MapShapes/> since PR #24 (692fc6b1), and a
    # load reads the FIRST MapShapes child: appending a second one left the
    # seeded shapes unread, so the empty node is replaced, not added to.
    text, n = re.subn(r"[ \t]*<MapShapes\s*/>\r?\n", "", text)
    if n > 1 or "<MapShapes>" in text:
        print("[remote-mock] fixture system.xml carries a populated or repeated "
              "<MapShapes>; cannot seed the map shapes", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    text = text.replace("  </Config>", block + "  </Config>")
    system.write_text(text, encoding="utf-8")

    outputs = project_dir / "outputs.xml"
    text = outputs.read_text(encoding="utf-8")
    node = re.search(r'<Output id="%d">.*?</Output>' % MAP_HIDDEN_OUTPUT, text, re.S)
    tag = (re.search(r'outputMapVisible="1"', node.group(0))
           if node is not None else None)
    if tag is None:
        print(f"[remote-mock] fixture outputs.xml has no outputMapVisible on "
              f"<Output id=\"{MAP_HIDDEN_OUTPUT}\">", file=sys.stderr)
        raise SystemExit(EXIT_MISMATCH)
    at = node.start() + tag.start()
    text = text[:at] + 'outputMapVisible="0"' + text[at + len(tag.group(0)):]
    outputs.write_text(text, encoding="utf-8")


def map_speakers(messages):
    """The latest complete /remote/map/speakers set: {"rev", "total",
    "speakers": [(number, array, x, y, orientation)]}, or None."""
    chunks = [a for adr, _tt, a in messages
              if adr == "/remote/map/speakers" and len(a) >= 4]
    if not chunks:
        return None
    rev = chunks[-1][0]
    mine = {a[1]: a for a in chunks if a[0] == rev}
    count = chunks[-1][2]
    if sorted(mine) != list(range(count)):
        return None
    speakers = []
    for c in range(count):
        a = mine[c]
        body = a[4:]
        if len(body) % 5:
            return None
        speakers += [tuple(body[i:i + 5]) for i in range(0, len(body), 5)]
    if len(speakers) != chunks[-1][3]:
        return None
    return {"rev": rev, "total": chunks[-1][3], "speakers": speakers}


def map_shapes(messages):
    """The latest complete shape set: {"rev", "shapes": [{closed, colour,
    dashed, width, label, points}]}, or None."""
    manifests = [a for adr, _tt, a in messages
                 if adr == "/remote/map/shapes" and len(a) >= 2]
    if not manifests:
        return None
    rev, count = manifests[-1][0], manifests[-1][1]
    parts: dict[int, dict[int, list]] = {}
    for adr, _tt, a in messages:
        if adr == "/remote/map/shape" and len(a) >= 11 and a[0] == rev:
            parts.setdefault(a[1], {})[a[2]] = a
    shapes = []
    for index in range(count):
        got = parts.get(index)
        if not got:
            return None
        part_count = next(iter(got.values()))[3]
        if sorted(got) != list(range(part_count)):
            return None
        first = got[0]
        coords = []
        for k in range(part_count):
            coords += got[k][11:]
        shapes.append({"closed": first[4], "colour": first[5] & 0xFFFFFFFF,
                       "dashed": first[6], "width": first[7],
                       "label": first[10],
                       "points": list(zip(coords[0::2], coords[1::2])),
                       "parts": part_count})
    return {"rev": rev, "shapes": shapes}


def map_revs(messages):
    revs = [a for adr, _tt, a in messages
            if adr == "/remote/map/rev" and len(a) >= 2]
    return tuple(revs[-1][:2]) if revs else None


# ---------------------------------------------------------------------------
# Dump analysis helpers
# ---------------------------------------------------------------------------

_ARRAY_ATTEN_RE = re.compile(r"/remoteInput/arrayAtten(\d+)$")


def array_levels(messages, channel: int) -> dict[int, tuple[str, object]]:
    """{array: (typetags, value)} of the last /remoteInput/arrayAttenN seen
    for `channel` (last one wins, like the tablet)."""
    levels: dict[int, tuple[str, object]] = {}
    for address, typetags, args in messages:
        m = _ARRAY_ATTEN_RE.match(address)
        if m and len(args) >= 2 and args[0] == channel:
            levels[int(m.group(1))] = (typetags, args[1])
    return levels


def wrong_array_levels(levels: dict[int, tuple[str, object]],
                       channel: int) -> list[int]:
    """Arrays of `channel` whose level is missing, not ",if", or not the
    seeded / default value."""
    return [n for n in range(1, 11)
            if n not in levels or levels[n][0] != ",if"
            or not isinstance(levels[n][1], float)
            or abs(levels[n][1] - ARRAY_SEEDS.get((channel, n), 0.0)) > 1e-3]

def find_dump(messages, after_seq: int | None = None):
    """Locate a complete dumpBegin..stateComplete cycle. Returns dict or None."""
    begin = None
    for i, (address, _tt, args) in enumerate(messages):
        if address == "/remote/dumpBegin" and len(args) >= 2:
            if after_seq is not None and args[0] <= after_seq:
                continue
            begin = (i, args[0], args[1])
        elif address == "/remote/stateComplete" and len(args) >= 2 and begin:
            bi, bseq, bcount = begin
            if args[1] == bseq:
                return {"seq": bseq, "count_begin": bcount,
                        "count_complete": args[0],
                        "body": messages[bi + 1:i]}
    return None


def channel_of(args: list) -> int | None:
    return args[0] if args and isinstance(args[0], int) else None


def parse_channel_list(args: list) -> list[tuple[int, int]] | None:
    """Decode /remote/channelList — arg 0 is the live channel count N, then N
    interleaved (number, isStereo) pairs IN DISPLAY ORDER. Returns
    [(number, is_stereo), ...] or None when the payload is malformed.

    Arity, ranges and number uniqueness are all rejected here rather than
    half-applied: the message is a full-replacement snapshot with no sequence
    number, so a receiver that keeps its previous inventory on None degrades to
    stale, while one that applies a truncated list loses channels outright."""
    if not args or not all(isinstance(a, int) for a in args):
        return None
    n = args[0]
    if n < 0 or len(args) != 1 + 2 * n:
        return None
    entries: list[tuple[int, int]] = []
    seen: set[int] = set()
    for k in range(n):
        number, is_stereo = args[1 + 2 * k], args[2 + 2 * k]
        if not 1 <= number <= MAX_CHANNEL_NUMBER:
            return None
        if is_stereo not in (0, 1) or number in seen:
            return None
        seen.add(number)
        entries.append((number, is_stereo))
    return entries


def latest_channel_list(messages):
    """(entries, raw_args) of the LAST /remote/channelList in `messages` —
    last-one-wins, like the receiver. entries is None when that payload failed
    validation; both are None when the message never arrived."""
    raw = None
    for address, _tt, args in messages:
        if address == "/remote/channelList":
            raw = args
    if raw is None:
        return None, None
    return parse_channel_list(raw), raw


def analyze_dump(body) -> dict:
    names, positions = set(), set()
    per_channel_addresses: dict[int, set] = {}
    for address, _tt, args in body:
        ch = channel_of(args)
        if ch is None:
            continue
        if address == "/remoteInput/inputName":
            names.add(ch)
        elif address in ("/remoteInput/positionXY", "/remoteInput/positionX",
                         "/remoteInput/positionY", "/marker/positionXY"):
            positions.add(ch)
        if address.startswith("/remoteInput/"):
            per_channel_addresses.setdefault(ch, set()).add(address)
    return {"names": names, "positions": positions,
            "per_channel": per_channel_addresses}


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe")
    ap.add_argument("--keep-temp", action="store_true")
    opts = ap.parse_args()

    exe = find_exe(opts.exe)
    failures: list[str] = []

    def check(cond: bool, label: str) -> bool:
        print(("[remote-mock] PASS " if cond else "[remote-mock] FAIL ") + label)
        if not cond:
            failures.append(label)
        return cond

    kill_stale_instances()
    work_root = Path(tempfile.mkdtemp(prefix="wfs-remote-mock-"))
    project_dir = copy_fixture_to_temp(work_root / "work")
    add_remote_target(project_dir)
    make_diverged_shared_cluster(project_dir)
    display_order = reorder_input_channels(project_dir, *REORDER_SWAP)
    make_stereo_input_channel(project_dir, STEREO_CHANNEL)
    seed_array_sends(project_dir)
    seed_map_shapes(project_dir)
    print(f"[remote-mock] fixture display order {display_order}, "
          f"channel {STEREO_CHANNEL} stereo, array levels {ARRAY_SEEDS}")

    tablet = MockTablet()
    # The fixture's plain-OSC target, to see what the desktop sends OSC
    # controllers (a MockTablet only for its logging: nothing pings there)
    osc_target = MockTablet(listen_port=OSC_TARGET_PORT)
    app = App(exe, fixture_wfs(project_dir))
    try:
        app.wait_for_mcp()

        # ---- 1. handshake ------------------------------------------------
        got_ping = tablet.wait_for(
            lambda msgs: tablet.ping_typetags is not None, timeout=30.0)
        check(got_ping is not None, "ping received")
        if got_ping:
            check(tablet.ping_typetags == ",ii",
                  f"ping typetags ,ii (got {tablet.ping_typetags})")
            check(tablet.ping_version == EXPECTED_PROTOCOL_VERSION,
                  f"ping version {EXPECTED_PROTOCOL_VERSION} "
                  f"(got {tablet.ping_version})")

        # ---- 2. connect-time dump shape ---------------------------------
        dump = tablet.wait_for(lambda msgs: find_dump(msgs), timeout=30.0)
        check(dump is not None, "connect dump (dumpBegin..stateComplete)")
        if dump:
            n = dump["count_complete"]
            check(n == dump["count_begin"],
                  f"dumpBegin/stateComplete channel count agree ({n})")
            info = analyze_dump(dump["body"])

            # The inventory, not the count, says which channels exist: numbers
            # are permanent, so they carry gaps and are not sorted. Expanding
            # range(1, n + 1) here is exactly the bug this message exists to
            # kill — it demands channels that were deleted and hides channels
            # numbered above the count.
            inventory, raw_list = latest_channel_list(dump["body"])
            check(raw_list is not None, "dump carries a /remote/channelList")
            check(raw_list is None or inventory is not None,
                  f"channelList payload validates (1 + 2N ints, numbers "
                  f"1..{MAX_CHANNEL_NUMBER} unique, isStereo in 0/1): "
                  f"{raw_list}")
            if inventory is not None:
                numbers = [c for c, _s in inventory]
                check(len(inventory) == raw_list[0] == n,
                      f"inventory length, its own arg 0 and the dump count "
                      f"agree ({len(inventory)} / {raw_list[0]} / {n})")
                check(numbers == display_order,
                      f"inventory is the fixture's display order, numbers not "
                      f"ascending (got {numbers}, expected {display_order})")
                # Both halves of every pair, or a flag stuck at 0 passes: the
                # tablet reads nothing else to decide a channel is a pair.
                # Keyed by number, not by position, so an order regression is
                # reported by the check above alone and not twice.
                flags = dict(inventory)
                check(flags.get(STEREO_CHANNEL) == 1
                      and all(s == 0 for c, s in flags.items()
                              if c != STEREO_CHANNEL),
                      f"isStereo is 1 for channel {STEREO_CHANNEL} and 0 for "
                      f"every mono channel ({inventory})")
                unlisted = sorted(info["names"] - set(numbers))
                unnamed = [c for c in numbers if c not in info["names"]]
                check(not unlisted and not unnamed,
                      f"inventory is exactly the set the dump names "
                      f"(named but not listed: {unlisted}, listed but not "
                      f"named: {unnamed})")
                missing_pos = [c for c in numbers if c not in info["positions"]]
                check(not missing_pos,
                      f"all {len(numbers)} listed channels have a position "
                      f"(missing: {missing_pos})")
            ch1 = len(info["per_channel"].get(1, set()))
            check(ch1 >= 40,
                  f"channel 1 selected-channel detailed block present "
                  f"({ch1} distinct addresses)")

        last_seq = dump["seq"] if dump else -1

        # ---- 5. shared-cluster load-time invariant enforcement ----------
        # The fixture was patched so cluster 1 is Shared Position with members
        # 1 (-2.0, 1.5) and 2 (2.0, 1.5) diverged on disk; load-time
        # enforcement must snap member 2 onto member 1. The connect dump can
        # interleave with the post-load re-dump (two detached paced senders),
        # so analyze a dedicated quiescent full resync instead — and do it
        # BEFORE the gesture checks below move the cluster.
        def last_position(msgs, ch):
            pos = None
            for adr, _tt, a in msgs:
                if adr == "/remoteInput/positionXY" and len(a) >= 3 and a[0] == ch:
                    pos = (a[1], a[2])
                elif adr == "/remoteInput/positionX" and len(a) >= 2 and a[0] == ch:
                    pos = (a[1], pos[1] if pos else None)
                elif adr == "/remoteInput/positionY" and len(a) >= 2 and a[0] == ch:
                    pos = (pos[0] if pos else None, a[1])
            return pos

        eps = 1e-3
        time.sleep(1.5)  # let any post-load re-dump drain first
        # The resync goes out right after a quiet-scene repeat, so the next
        # one is a full keepalive interval away and cannot be what passes the
        # vis check below. Seeing the repeat at all checks the keepalive.
        repeat_t = tablet.wait_for_vis_repeat(timeout=VIS_KEEPALIVE_S + 0.5)
        check(repeat_t is not None,
              f"a quiet scene repeats the vis config, selection and a row "
              f"pair (every {VIS_KEEPALIVE_S:.0f} s)")
        mark = tablet.mark()
        tablet.tx.send("/remote/requestResync", [])
        dump5 = tablet.wait_for(
            lambda msgs: find_dump(msgs, after_seq=last_seq),
            timeout=20.0, mark=mark)
        if dump5:
            last_seq = dump5["seq"]
            # v3: every full dump must embed the vis config with counts taken
            # from the actual channel trees (the Config/IO *properties* can
            # drift in sessions saved by older versions — a dump announcing
            # 0 outputs wedges the tablet on "waiting for data").
            dump_cfgs = [a for adr, _tt, a in dump5["body"]
                         if adr == "/remote/vis/config" and len(a) >= 2]
            check(bool(dump_cfgs) and dump_cfgs[-1][0] == 16,
                  f"resync dump embeds vis config with real output count "
                  f"({dump_cfgs})")
            p1 = last_position(dump5["body"], 1)
            p2 = last_position(dump5["body"], 2)
            coincident = (p1 is not None and p2 is not None and
                          None not in p1 and None not in p2 and
                          abs(p1[0] - (-2.0)) < eps and abs(p1[1] - 1.5) < eps and
                          abs(p2[0] - p1[0]) < eps and abs(p2[1] - p1[1]) < eps)
            check(coincident,
                  f"shared cluster loads coincident at (-2.0, 1.5) "
                  f"(ch1={p1}, ch2={p2})")

            # The dump carries only the vis config, so a tablet that lost the
            # connect-time vis burst kept blank bars through every resync; a
            # full resync must now be followed by the selection and a row
            # pair. Timed from this dump's own /remote/stateComplete, and the
            # window also closes before the repeat after repeat_t is due, so
            # that repeat cannot be what satisfies it.
            def vis_after_dump(_msgs, since=mark, seq=dump5["seq"],
                               window=0.3, repeat_t=repeat_t):
                timed = tablet.timed_since(since)
                end = next((k for k, (_t, adr, _tt, a) in enumerate(timed)
                            if adr == "/remote/stateComplete"
                            and len(a) >= 2 and a[1] == seq), None)
                if end is None:
                    return None
                t_end = timed[end][0]
                limit = t_end + window
                if repeat_t is not None:
                    limit = min(limit, repeat_t + VIS_KEEPALIVE_S - 0.05)
                first: dict[str, float] = {}
                for t, adr, _tt, _a in timed[end + 1:]:
                    if t <= limit and adr in (
                            "/remote/vis/selection", "/remote/vis/delays",
                            "/remote/vis/levels"):
                        first.setdefault(adr, t - t_end)
                # A dict, not the bare delay: 0.0 would read as "not yet".
                return ({"s": max(first.values()), "end": t_end}
                        if len(first) == 3 else None)
            tail = tablet.wait_for(vis_after_dump, timeout=1.0, mark=mark)
            timing = "not seen"
            if tail:
                timing = f"{tail['s'] * 1000:.0f} ms"
                if repeat_t is not None:
                    timing += (f"; stateComplete "
                               f"{(tail['end'] - repeat_t) * 1000:.0f} ms "
                               f"after the repeat")
            check(tail is not None,
                  "full resync is followed by vis selection + a row pair "
                  "within 300 ms of its stateComplete, before the next "
                  f"quiet-scene repeat ({timing})")
        else:
            check(False, "shared-cluster load check: no quiescent dump")

        # ---- 3. race: gesture blast during a full re-dump ---------------
        mark = tablet.mark()
        blast_stop = threading.Event()

        def blast() -> None:
            gesture = OSCSender(port=APP_RX_PORT, delay=0.0)
            x = 0.0
            while not blast_stop.is_set():
                x = (x + 0.01) % 2.0
                gesture.send("/remoteInput/positionXY",
                             [("i", 2), ("f", 1.0 + x), ("f", 2.0)])
                time.sleep(0.005)  # ~200 Hz
            gesture.close()

        blaster = threading.Thread(target=blast, daemon=True)
        blaster.start()
        time.sleep(0.3)  # gestures already in flight when the dump starts
        tablet.tx.send("/remote/requestResync", [])
        dump2 = tablet.wait_for(
            lambda msgs: find_dump(msgs, after_seq=last_seq),
            timeout=20.0, mark=mark)
        blast_stop.set()
        blaster.join(2.0)
        check(dump2 is not None,
              "full dump survives concurrent gesture blast (race regression)")
        if dump2:
            check(dump2["seq"] > last_seq,
                  f"re-dump has fresh seq ({dump2['seq']} > {last_seq})")
            last_seq = dump2["seq"]

        # ---- 4. per-channel resync --------------------------------------
        mark = tablet.mark()
        tablet.tx.send("/remote/requestResync", [("i", 1), ("i", 5)])

        def got_channels(msgs):
            names = {channel_of(a) for adr, _t, a in msgs
                     if adr == "/remoteInput/inputName"}
            return {1, 5} <= names
        check(tablet.wait_for(got_channels, timeout=15.0, mark=mark) is not None,
              "requestResync {1,5} resends channels 1 and 5")

        # ---- 6. release write echoes the whole shared cluster ------------
        # Simulate the tablet's drag: throttled /cluster/positionXY steps,
        # then the single /remoteInput/positionXY release write at coords
        # that differ from the last drag step. Only the fix-B echo can carry
        # the release coords for the NON-dragged member (channel 2).
        mark = tablet.mark()
        for i in range(5):
            tablet.tx.send("/cluster/positionXY",
                           [("i", 1), ("f", -1.0 + 0.7 * i), ("f", 2.0 + 0.4 * i)])
            time.sleep(0.04)
        release = (3.0, 4.0)
        tablet.tx.send("/remoteInput/positionXY",
                       [("i", 1), ("f", release[0]), ("f", release[1])])

        def release_echoed(msgs):
            got1 = got2 = False
            for adr, _tt, a in msgs:
                if adr == "/remoteInput/positionXY" and len(a) >= 3:
                    at_release = (abs(a[1] - release[0]) < eps and
                                  abs(a[2] - release[1]) < eps)
                    if a[0] == 1 and at_release:
                        got1 = True
                    elif a[0] == 2 and at_release:
                        got2 = True
            return got1 and got2
        check(tablet.wait_for(release_echoed, timeout=10.0, mark=mark) is not None,
              f"release write echoed for both members at {release}")

        # ---- 7. v3 visualisation mirroring ------------------------------
        # 7a. connect-time init: config + outputArrays + selection + a
        # delays/levels pair for the selected channel, with row float counts
        # matching the announced channel counts.
        def find_vis_init(msgs):
            cfg = arrays = sel = delays = levels = None
            for adr, _tt, a in msgs:
                if adr == "/remote/vis/config" and len(a) >= 2:
                    cfg = (a[0], a[1])
                elif adr == "/remote/vis/outputArrays" and a:
                    arrays = a
                elif adr == "/remote/vis/selection" and len(a) >= 3:
                    sel = a
                elif adr == "/remote/vis/delays" and len(a) >= 3:
                    delays = a
                elif adr == "/remote/vis/levels" and len(a) >= 3:
                    levels = a
            if cfg and arrays and sel and delays and levels:
                return {"cfg": cfg, "arrays": arrays, "sel": sel,
                        "delays": delays, "levels": levels}
            return None

        vis = tablet.wait_for(lambda _msgs: find_vis_init(tablet.snapshot()),
                              timeout=10.0)
        check(vis is not None,
              "vis init (config + outputArrays + selection + row pair)")
        if vis:
            n_out, n_rev = vis["cfg"]
            check(n_out > 0, f"vis config numOutputs > 0 ({n_out})")
            check(vis["arrays"][0] == n_out and
                  len(vis["arrays"]) == 1 + n_out,
                  f"outputArrays carries {n_out} array ids")
            for label, row in (("delays", vis["delays"]),
                               ("levels", vis["levels"])):
                ch, ro, rr = row[0], row[1], row[2]
                check(ro == n_out and rr == n_rev and
                      len(row) == 3 + n_out + n_rev,
                      f"vis {label} row self-describes {n_out}+{n_rev} floats "
                      f"(ch {ch})")
            check(all(-60.0 <= v <= 0.0 for v in vis["levels"][3:]),
                  "vis levels are dB in [-60, 0]")

        # 7b. pin: rows for channel 5 arrive, no channel dump is triggered,
        # and the desktop selection (vis selection primary) is untouched.
        mark = tablet.mark()
        tablet.tx.send("/remote/vis/pin", [("i", 5)])

        def pinned_rows(msgs):
            got_d = got_l = False
            for adr, _tt, a in msgs:
                if adr == "/remote/vis/delays" and a and a[0] == 5:
                    got_d = True
                elif adr == "/remote/vis/levels" and a and a[0] == 5:
                    got_l = True
            return got_d and got_l
        check(tablet.wait_for(pinned_rows, timeout=10.0, mark=mark) is not None,
              "pin 5 answered with channel 5 delays+levels rows")
        time.sleep(1.0)
        pin_msgs = tablet.since(mark)
        check(not any(adr == "/remote/dumpBegin" for adr, _tt, _a in pin_msgs),
              "pin did not trigger a dump")
        check(not any(adr == "/remote/vis/selection" and a and a[0] == 5
                      for adr, _tt, a in pin_msgs),
              "pin did not move the desktop selection")

        # 7c. moving a source refreshes rows, throttled to <= ~10 Hz.
        mark = tablet.mark()
        drag = OSCSender(port=APP_RX_PORT, delay=0.0)
        drag_seconds = 1.5
        t0 = time.monotonic()
        x = 0.0
        while time.monotonic() - t0 < drag_seconds:
            x = (x + 0.02) % 2.0
            drag.send("/remoteInput/positionXY",
                      [("i", 1), ("f", -1.0 + x), ("f", 1.0)])
            time.sleep(0.01)  # ~100 Hz gesture
        drag.close()
        time.sleep(0.5)  # trailing-edge send
        moved = [a for adr, _tt, a in tablet.since(mark)
                 if adr == "/remote/vis/delays" and a and a[0] == 1]
        check(len(moved) >= 1, f"drag produced fresh vis rows ({len(moved)})")
        check(len(moved) <= int(drag_seconds * 10) + 4,
              f"vis rows throttled to <= ~10 Hz ({len(moved)} in "
              f"{drag_seconds}s)")
        cfg_repeats = [a for adr, _tt, a in tablet.since(mark)
                       if adr == "/remote/vis/config"]
        check(len(cfg_repeats) >= 1,
              f"vis config repeats with updates ({len(cfg_repeats)} during "
              "drag) - a tablet that lost the connect-time config recovers")

        # 7d. unpin stops pinned-channel rows.
        tablet.tx.send("/remote/vis/pin", [("i", 0)])
        time.sleep(0.3)
        mark = tablet.mark()
        drag2 = OSCSender(port=APP_RX_PORT, delay=0.0)
        for i in range(20):
            drag2.send("/remoteInput/positionXY",
                       [("i", 1), ("f", -0.5 + 0.02 * i), ("f", 1.2)])
            time.sleep(0.02)
        drag2.close()
        time.sleep(0.5)
        after_unpin = [a for adr, _tt, a in tablet.since(mark)
                       if adr == "/remote/vis/delays" and a and a[0] == 5]
        check(not after_unpin, "unpin stops channel 5 rows")

        # 7e. /remote/vis/request: answered to the asking tablet with config +
        # outputArrays + selection + a row pair, with no dump and the desktop
        # selection untouched. Sent ~0.4 s after 7d's trailing drain on a
        # static scene, so nothing else is due inside the 0.8 s window — a
        # >= 2 s quiet-scene repeat included.
        mark = tablet.mark()
        tablet.tx.send("/remote/vis/request", [("i", 0)])
        req = tablet.wait_for(find_vis_init, timeout=0.8, mark=mark)
        check(req is not None,
              "vis request answered (config + outputArrays + selection + "
              "row pair)")
        time.sleep(0.5)
        req_msgs = tablet.since(mark)
        check(not any(adr == "/remote/dumpBegin" for adr, _tt, _a in req_msgs),
              "vis request did not trigger a dump")
        if req and vis:
            check(req["sel"][0] == vis["sel"][0] and req["cfg"] == vis["cfg"],
                  f"vis request left selection/config unchanged (primary "
                  f"{req['sel'][0]} vs {vis['sel'][0]}, cfg {req['cfg']} vs "
                  f"{vis['cfg']})")

        # The optional int restates the tablet's pin — the repair for a pin a
        # re-handshake cleared without the tablet noticing — so [i 5] answers
        # with channel 5's rows too. Every repeat carries a restated pin's
        # rows as well, so the request goes out right after one, and the 1 s
        # window closes long before the next. That also leaves the first
        # request well clear of the 250 ms per-tablet rate limit.
        tablet.wait_for_vis_repeat(timeout=VIS_KEEPALIVE_S + 0.5)
        mark = tablet.mark()
        tablet.tx.send("/remote/vis/request", [("i", 5)])
        check(tablet.wait_for(pinned_rows, timeout=1.0, mark=mark) is not None,
              "vis request restating pin 5 answers with channel 5 rows")
        # Back to follow mode before the structural checks below.
        tablet.tx.send("/remote/vis/pin", [("i", 0)])
        time.sleep(0.3)

        # 7f. The tablet draws every channel's stereo spread bar and marker
        # colour on its map, so a desktop edit of a channel it has NOT
        # selected (1 here: no /remoteInput/inputNumber has been sent yet;
        # section 10, next, is the first to select a channel)
        # must still reach it, typed by the parameter rather than by the
        # stored var: width ",if", axis offset, axis lock and colour ",ii".
        # They used to follow the selection only. Sent as plain OSC, the
        # stand-in for a desktop edit: the echo skips the protocol a write
        # arrived on, so a /remoteInput/ write would reach no tablet at all.
        mark = tablet.mark()
        map_edit = OSCSender(port=APP_RX_PORT, delay=0.0)
        map_edit.send("/wfs/input/stereoWidth",
                      [("i", STEREO_CHANNEL), ("f", 6.5)])
        map_edit.send("/wfs/input/stereoAxisOffset",
                      [("i", STEREO_CHANNEL), ("i", 45)])
        map_edit.send("/wfs/input/stereoAxisLock",
                      [("i", STEREO_CHANNEL), ("i", 1)])
        map_edit.send("/wfs/input/colour", [("i", 5), ("i", 0x346DC5)])
        map_edit.close()
        # address -> (channel, typetags, value)
        want_map_state = {
            "/remoteInput/stereoWidth": (STEREO_CHANNEL, ",if", 6.5),
            "/remoteInput/stereoAxisOffset": (STEREO_CHANNEL, ",ii", 45),
            "/remoteInput/stereoAxisLock": (STEREO_CHANNEL, ",ii", 1),
            "/remoteInput/inputColour": (5, ",ii", 0x346DC5),
        }

        def last_map_state(msgs):
            seen = {}
            for adr, tt, a in msgs:
                if (adr in want_map_state and len(a) >= 2
                        and a[0] == want_map_state[adr][0]):
                    seen[adr] = (tt, a[1])
            return seen

        def map_state_echoed(msgs):
            seen = last_map_state(msgs)
            ok = all(adr in seen and seen[adr][0] == tags
                     and isinstance(seen[adr][1], (int, float))
                     and abs(seen[adr][1] - value) < eps
                     for adr, (_ch, tags, value) in want_map_state.items())
            return seen if ok else None
        echoed = tablet.wait_for(map_state_echoed, timeout=3.0, mark=mark)
        check(echoed is not None,
              f"stereo width/axis/lock of channel {STEREO_CHANNEL} and the "
              f"colour of channel 5, neither selected, reach the tablet as "
              f"numbers (,if / ,ii / ,ii / ,ii; got "
              f"{echoed or last_map_state(tablet.since(mark))})")

        # ---- 10. per-input array attenuation ----------------------------
        # Runs here, before 7g grows the rig and 9 deletes a channel, and
        # after every check that relies on no channel being selected.
        def oscquery_level(array: int) -> float | None:
            try:
                value = oscquery_get(f"/wfs/input/{ARRAY_CHANNEL}/arrayAtten{array}")
                # A value loaded from XML can come back as a string
                return float(value[0]) if isinstance(value, list) and value else None
            except (OSError, ValueError, TypeError, IndexError):
                return None

        def wait_level(array: int, expected: float, timeout: float = 3.0):
            deadline = time.monotonic() + timeout
            level = oscquery_level(array)
            while time.monotonic() < deadline:
                if level is not None and abs(level - expected) < eps:
                    return level
                time.sleep(0.1)
                level = oscquery_level(array)
            return level

        # 10a. Every channel's ten levels ride the full dump as ",if", the
        # seeded ones at their inputs.xml values, and a per-channel resync.
        if dump5:
            inv5, _raw5 = latest_channel_list(dump5["body"])
            numbers5 = [c for c, _s in inv5] if inv5 else display_order
            wrong = {ch: w for ch in numbers5
                     if (w := wrong_array_levels(array_levels(dump5["body"], ch), ch))}
            check(not wrong,
                  f"full dump carries arrayAtten1..10 as ,if for every channel, "
                  f"the seeded ones at their file values (wrong arrays: {wrong})")
        mark = tablet.mark()
        tablet.tx.send("/remote/requestResync", [("i", 4), ("i", 6)])
        resent = tablet.wait_for(
            lambda msgs: (msgs if len(array_levels(msgs, 4)) == 10
                          and len(array_levels(msgs, 6)) == 10 else None),
            timeout=10.0, mark=mark)
        check(resent is not None
              and not wrong_array_levels(array_levels(resent, 4), 4)
              and not wrong_array_levels(array_levels(resent, 6), 6),
              "requestResync [4, 6] resends both channels' ten levels as ,if")

        # 10b. Selecting a channel sends its ten levels with the rest.
        time.sleep(0.5)
        mark = tablet.mark()
        tablet.tx.send("/remoteInput/inputNumber", [("i", ARRAY_CHANNEL)])
        selected = tablet.wait_for(
            lambda msgs: (msgs if len(array_levels(msgs, ARRAY_CHANNEL)) == 10
                          else None),
            timeout=10.0, mark=mark)
        check(selected is not None
              and not wrong_array_levels(array_levels(selected, ARRAY_CHANNEL),
                                         ARRAY_CHANNEL),
              f"selecting channel {ARRAY_CHANNEL} sends its ten levels as ,if "
              f"({array_levels(tablet.since(mark), ARRAY_CHANNEL)})")
        time.sleep(0.5)  # let the selection dump drain

        # 10c. A tablet write lands, reaches OSC controllers, is not echoed to
        # tablets, is range-checked, and a dec clamps at the floor.
        mark = tablet.mark()
        mark_osc = osc_target.mark()
        tablet.tx.send("/remoteInput/arrayAtten5",
                       [("i", ARRAY_CHANNEL), ("f", -18.5)])
        level = wait_level(5, -18.5)
        check(level is not None and abs(level + 18.5) < eps,
              f"a tablet write of arrayAtten5 -18.5 on channel {ARRAY_CHANNEL} "
              f"lands in the desktop state (OSCQuery reads {level})")
        forwarded = osc_target.wait_for(
            lambda msgs: any(adr == "/wfs/input/arrayAtten5" and tt == ",if"
                             and a[0] == ARRAY_CHANNEL and abs(a[1] + 18.5) < eps
                             for adr, tt, a in msgs),
            timeout=3.0, mark=mark_osc)
        check(forwarded is not None,
              f"and reaches the plain-OSC target as /wfs/input/arrayAtten5 ,if "
              f"{ARRAY_CHANNEL} -18.5")
        time.sleep(0.6)
        check(not any(adr == "/remoteInput/arrayAtten5"
                      for adr, _tt, _a in tablet.since(mark)),
              "and is not echoed back to the tablet")
        for refused in (-75.0, 3.0):
            tablet.tx.send("/remoteInput/arrayAtten5",
                           [("i", ARRAY_CHANNEL), ("f", refused)])
        time.sleep(0.6)
        level = oscquery_level(5)
        check(level is not None and abs(level + 18.5) < eps,
              f"tablet writes of -75 and +3 are refused (still {level})")
        tablet.tx.send("/remoteInput/arrayAtten5",
                       [("i", ARRAY_CHANNEL), ("s", "dec"), ("f", 100.0)])
        level = wait_level(5, -60.0)
        check(level is not None and abs(level + 60.0) < eps,
              f"a tablet dec of 100 dB clamps at -60 ({level})")

        # 10d. A desktop-side edit of the selected channel reaches the tablet
        # (plain OSC stands in for it, as in 7f), and an OSC-origin edit goes
        # back to no OSC target.
        mark = tablet.mark()
        mark_osc = osc_target.mark()
        desk = OSCSender(port=APP_RX_PORT, delay=0.0)
        desk.send("/wfs/input/arrayAtten2", [("i", ARRAY_CHANNEL), ("f", -7.25)])
        echo = tablet.wait_for(
            lambda msgs: array_levels(msgs, ARRAY_CHANNEL).get(2), timeout=3.0,
            mark=mark)
        check(echo is not None and echo[0] == ",if" and abs(echo[1] + 7.25) < eps,
              f"a desktop edit of channel {ARRAY_CHANNEL}'s arrayAtten2 reaches "
              f"the tablet as ,if -7.25 ({echo})")
        time.sleep(0.5)
        check(not any(adr == "/wfs/input/arrayAtten2"
                      for adr, _tt, _a in osc_target.since(mark_osc)),
              "an OSC-origin edit is not sent back to the OSC target")

        # 10e. A snapshot recall writes the stored values into the tree as
        # text; the selected channel's echoes must still carry numbers (",is"
        # used to reach the tablet as 0) before the resync dump that follows
        # the recall. The snapshot file on disk is the ground truth.
        desk.send("/wfs/input/attenuation", [("i", ARRAY_CHANNEL), ("f", -12.5)])
        time.sleep(0.3)
        desk.send("/wfs/input/snapshot/store", [("s", "aa-mock")])
        snap_file = project_dir / "snapshots" / "inputs" / "aa-mock.xml"
        deadline = time.monotonic() + 5.0
        while not snap_file.exists() and time.monotonic() < deadline:
            time.sleep(0.1)
        stored = {}
        if snap_file.exists():
            time.sleep(0.2)  # let the write finish
            snap_text = snap_file.read_text(encoding="utf-8")
            node = next((m.group(0) for m in _INPUT_NODE_RE.finditer(snap_text)
                         if int(m.group(1)) == ARRAY_CHANNEL), "")
            for attr in ("inputAttenuation", "inputArrayAtten2"):
                m = re.search(rf'\b{attr}="([^"]*)"', node)
                stored[attr] = float(m.group(1)) if m else None
        check(stored.get("inputAttenuation") == -12.5
              and stored.get("inputArrayAtten2") == -7.25,
              f"/wfs/input/snapshot/store saves channel {ARRAY_CHANNEL}'s "
              f"attenuation and arrayAtten2 ({snap_file.name}: {stored})")

        desk.send("/wfs/input/attenuation", [("i", ARRAY_CHANNEL), ("f", 0.0)])
        desk.send("/wfs/input/arrayAtten2", [("i", ARRAY_CHANNEL), ("f", 0.0)])
        time.sleep(0.5)
        mark = tablet.mark()
        desk.send("/wfs/input/snapshot/load", [("s", "aa-mock")])
        desk.close()
        dump10 = tablet.wait_for(
            lambda msgs: find_dump(msgs, after_seq=last_seq), timeout=20.0,
            mark=mark)
        if dump10:
            last_seq = dump10["seq"]
        recall = tablet.since(mark)
        begin = next((k for k, (adr, _tt, _a) in enumerate(recall)
                      if adr == "/remote/dumpBegin"), len(recall))
        echoes = recall[:begin]
        as_text = [(adr, a) for adr, tt, a in echoes
                   if adr.startswith("/remoteInput/") and tt == ",is"
                   and adr not in ("/remoteInput/inputName",
                                   "/remoteInput/mutes",
                                   "/remoteInput/muteMacro")]
        check(dump10 is not None and not as_text,
              f"the recall's echoes before its resync carry no number as ,is "
              f"({len(echoes)} messages; as text: {as_text[:6]})")

        def last_echo(address):
            got = None
            for adr, tt, a in echoes:
                if adr == address and len(a) >= 2 and a[0] == ARRAY_CHANNEL:
                    got = (tt, a[1])
            return got
        att = last_echo("/remoteInput/attenuation")
        lvl = last_echo("/remoteInput/arrayAtten2")
        check(att is not None and att[0] == ",if" and abs(att[1] + 12.5) < eps
              and lvl is not None and lvl[0] == ",if" and abs(lvl[1] + 7.25) < eps,
              f"and bring channel {ARRAY_CHANNEL}'s attenuation -12.5 and "
              f"arrayAtten2 -7.25 back as ,if (got {att} / {lvl})")
        level = oscquery_level(2)
        check(level is not None and abs(level + 7.25) < eps,
              f"the recall restored arrayAtten2 -7.25 in the desktop state "
              f"(OSCQuery reads {level})")

        # ---- 11. array mute (session state) -----------------------------
        # /arrayAdjust/mute <array> <0/1> sets a whole array's session mute;
        # the desktop tells every tablet /remote/array/mute <10> <10 x 0/1>:
        # in the dump, right after a change, and every 2 s. Each change is sent
        # just after a repeat, so the next repeat is at least
        # ARRAY_MUTE_REPEAT_S away and only the change broadcast can answer
        # inside the window.
        def array_mute_state(msgs):
            """(typetags, args) of the last /remote/array/mute in msgs."""
            got = None
            for adr, tt, a in msgs:
                if adr == "/remote/array/mute":
                    got = (tt, a)
            return got

        def mutes(*muted_arrays):
            return [ARRAY_COUNT] + [1 if a in muted_arrays else 0
                                    for a in range(1, ARRAY_COUNT + 1)]

        def wait_array_mute_repeat():
            m = tablet.mark()
            return tablet.wait_for(array_mute_state,
                                   timeout=ARRAY_MUTE_REPEAT_S + 1.0, mark=m)

        def mute_answer(expected):
            """(mark, predicate) for a /remote/array/mute carrying expected
            after now; the predicate returns its latency. Take it just
            before sending."""
            m, t0 = tablet.mark(), time.monotonic()

            def hit(_msgs):
                for t, adr, _tt, a in tablet.timed_since(m):
                    if adr == "/remote/array/mute" and a == expected:
                        return {"dt": t - t0}
                return None
            return m, hit

        in_dump = array_mute_state(dump["body"]) if dump else None
        check(in_dump is not None and in_dump[0] == ",i" + "i" * ARRAY_COUNT
              and in_dump[1] == mutes(),
              f"the connect dump carries /remote/array/mute, all "
              f"{ARRAY_COUNT} arrays unmuted (got {in_dump})")

        check(wait_array_mute_repeat() is not None,
              f"/remote/array/mute repeats on a quiet scene "
              f"(every {ARRAY_MUTE_REPEAT_S:.0f} s)")
        mark_osc = osc_target.mark()
        m, hit = mute_answer(mutes(3))
        tablet.tx.send("/arrayAdjust/mute", [("i", 3), ("i", 1)])
        got = tablet.wait_for(hit, timeout=1.0, mark=m)
        check(got is not None,
              f"/arrayAdjust/mute 3 1 mutes array 3 alone, and the tablet "
              f"hears it at once ({got})")

        # Out of range and non-numeric: no change and nothing broken.
        tablet.tx.send("/arrayAdjust/mute", [("i", 0), ("i", 1)])
        tablet.tx.send("/arrayAdjust/mute", [("i", 11), ("i", 1)])
        tablet.tx.send("/arrayAdjust/mute", [("i", 4), ("s", "on")])
        rep = wait_array_mute_repeat()
        check(rep is not None and rep[1] == mutes(3),
              f"array 0, array 11 and a text state are ignored (next repeat "
              f"{rep})")

        # An input snapshot recall is a cue, not a load: the mute survives it,
        # and so the resync dump that follows the recall still carries it.
        desk = OSCSender(port=APP_RX_PORT, delay=0.0)
        m = tablet.mark()
        desk.send("/wfs/input/snapshot/load", [("s", "aa-mock")])
        desk.close()
        dump11 = tablet.wait_for(
            lambda msgs: find_dump(msgs, after_seq=last_seq), timeout=20.0,
            mark=m)
        if dump11:
            last_seq = dump11["seq"]
        after_recall = array_mute_state(dump11["body"]) if dump11 else None
        check(after_recall is not None and after_recall[1] == mutes(3),
              f"an input snapshot recall keeps array 3 muted (its resync dump "
              f"carries {after_recall})")

        wait_array_mute_repeat()
        m, hit = mute_answer(mutes())
        tablet.tx.send("/arrayAdjust/mute", [("i", 3), ("f", 0.0)])
        got = tablet.wait_for(hit, timeout=1.0, mark=m)
        check(got is not None,
              f"/arrayAdjust/mute 3 0.0 (a float state) unmutes array 3 "
              f"({got})")
        check(not any(adr == "/remote/array/mute"
                      for adr, _tt, _a in osc_target.since(mark_osc)),
              "the array mute state goes to tablets only, not to the plain-OSC "
              "target")

        # ---- 13. tablet map: speakers + drawn shapes ---------------------
        # Additive, still v4 (RemoteMapGeometry.h). Runs here, before 7g grows
        # the rig, so the speaker set is the fixture's 16 outputs.
        time.sleep(1.5)  # let 11's resync drain
        mark = tablet.mark()
        tablet.tx.send("/remote/requestResync", [])
        dump13 = tablet.wait_for(
            lambda msgs: find_dump(msgs, after_seq=last_seq),
            timeout=20.0, mark=mark)
        check(dump13 is not None, "full dump for the tablet map checks")
        spk13 = shp13 = None
        if dump13:
            last_seq = dump13["seq"]
            body = dump13["body"]
            spk13 = map_speakers(body)
            check(spk13 is not None,
                  "the dump carries a complete /remote/map/speakers set")
            if spk13:
                numbers = sorted(sp[0] for sp in spk13["speakers"])
                expected = [n for n in range(1, FIXTURE_OUTPUTS + 1)
                            if n != MAP_HIDDEN_OUTPUT]
                check(numbers == expected,
                      f"speakers are exactly the visible outputs, output "
                      f"{MAP_HIDDEN_OUTPUT} hidden (got {numbers})")
            shp13 = map_shapes(body)
            check(shp13 is not None and len(shp13["shapes"]) == 3,
                  f"the dump carries all three drawn shapes, every part "
                  f"({None if shp13 is None else len(shp13['shapes'])})")
            if shp13 and len(shp13["shapes"]) == 3:
                rect, ell, line = shp13["shapes"]
                check(rect["closed"] == 1 and len(rect["points"]) == 4
                      and rect["dashed"] == 1 and rect["label"] == "Stage edge"
                      and rect["colour"] == 0xFFFFC107
                      and abs(rect["width"] - 2.0) < 1e-6,
                      f"rectangle: 4 closed points, dashed, amber, width 2, "
                      f"label 'Stage edge' ({rect['closed']}, "
                      f"{len(rect['points'])}, {rect['dashed']}, "
                      f"{rect['colour']:#x}, {rect['width']}, {rect['label']!r})")
                xs = [x for x, _y in rect["points"]]
                ys = [y for _x, y in rect["points"]]
                check(abs(min(xs) + 1.0) < 1e-4 and abs(max(xs) - 3.0) < 1e-4
                      and abs(min(ys) - 1.0) < 1e-4 and abs(max(ys) - 3.0) < 1e-4,
                      f"rectangle points are origin-relative stage metres "
                      f"(x {min(xs):.3f}..{max(xs):.3f}, y {min(ys):.3f}..{max(ys):.3f})")
                check(ell["closed"] == 1 and len(ell["points"]) == 48,
                      f"ellipse flattened to 48 closed points "
                      f"({ell['closed']}, {len(ell['points'])})")
                check(line["closed"] == 0
                      and len(line["points"]) == MAP_LINE_POINTS
                      and line["parts"] == 2,
                      f"open line keeps all {MAP_LINE_POINTS} points in 2 "
                      f"parts ({line['closed']}, {len(line['points'])}, "
                      f"{line['parts']})")
            revs = map_revs(body)
            check(revs is not None and spk13 is not None and shp13 is not None
                  and revs == (spk13["rev"], shp13["rev"]),
                  f"/remote/map/rev states the dump's revisions ({revs})")
        sizes = tablet.map_datagram_sizes_since(mark)
        check(bool(sizes) and max(sizes) <= UDP_PAYLOAD_MAX,
              f"no /remote/map/* datagram above {UDP_PAYLOAD_MAX} B "
              f"({len(sizes)} seen, largest {max(sizes) if sizes else None} B)")

        time.sleep(1.0)
        mark = tablet.mark()
        rep_rev = tablet.wait_for(lambda msgs: map_revs(msgs),
                                  timeout=MAP_REV_REPEAT_S + 1.0, mark=mark)
        check(rep_rev is not None,
              f"/remote/map/rev repeats on a quiet scene ({rep_rev})")
        check(not any(adr in ("/remote/map/speakers", "/remote/map/shape")
                      for adr, _tt, _a in tablet.since(mark)),
              "a quiet scene repeats only the revision, not the sets")

        mark = tablet.mark()
        tablet.tx.send("/remote/map/request", [("i", 3)])
        answered = tablet.wait_for(
            lambda msgs: (map_speakers(msgs) and map_shapes(msgs)) or None,
            timeout=1.5, mark=mark)
        check(answered is not None,
              "/remote/map/request 3 is answered with both sets")
        check(not any(adr == "/remote/dumpBegin"
                      for adr, _tt, _a in tablet.since(mark)),
              "the map request triggers no full dump")

        mark = tablet.mark()
        app.tool("output_position_set_x", {"output_id": 1, "value": 4.25})

        def moved(msgs):
            got = map_speakers(msgs)
            if got is None:
                return None
            one = [sp for sp in got["speakers"] if sp[0] == 1]
            return got if one and abs(one[0][2] - 4.25) < 1e-4 else None
        t0 = time.monotonic()
        spk_moved = tablet.wait_for(moved, timeout=2.0, mark=mark)
        check(spk_moved is not None
              and (spk13 is None or spk_moved["rev"] != spk13["rev"]),
              f"an MCP move of output 1 reaches the tablet as a new speakers "
              f"revision ({time.monotonic() - t0:.2f} s)")

        # 7g. The desktop maxima, 128 outputs + 32 reverbs: the vis state
        # carries the counts in full, and no /remote/vis/* datagram is larger
        # than one UDP payload on a 1500 B Ethernet MTU. At this size the
        # delays + levels pair used to travel as one 1704 B bundle, which
        # Wi-Fi delivers as two IP fragments or not at all. Grown over MCP
        # output_create / reverb_create (tier 2, refused while processing);
        # each count change reaches the tablet through the vis broadcast in
        # handleChannelCountChange. A count change also rebuilds the tabs, so
        # the growth goes in batches that keep every call well inside
        # common.py's 30 s HTTP timeout. Runs just before 9: it changes the
        # output and reverb set.
        mark = tablet.mark()
        latest = find_vis_init(tablet.snapshot())
        start_counts = latest["cfg"] if latest else (16, 1)
        grow_batch = 32
        for kind, have, want in (("output", start_counts[0], MAX_OUTPUTS),
                                 ("reverb", start_counts[1], MAX_REVERBS)):
            calls, slowest, payload = 0, 0.0, None
            while have < want:
                step = min(grow_batch, want - have)
                t0 = time.monotonic()
                _, created = app.tool_confirmed(f"{kind}_create",
                                                {"count": step})
                slowest = max(slowest, time.monotonic() - t0)
                calls += 1
                payload = tool_payload(created)
                if not (isinstance(payload, dict)
                        and payload.get("total") == have + step):
                    break
                have += step
            check(have == want,
                  f"MCP {kind}_create grows the rig to {want} {kind}s "
                  f"({calls} call{'' if calls == 1 else 's'}, slowest "
                  f"{slowest:.1f} s"
                  + ("" if have == want else f"; stopped at {have}: {payload}")
                  + ")")

        def full_rig_vis(msgs):
            v = find_vis_init(msgs)
            full = [MAX_OUTPUTS, MAX_REVERBS]
            if (v and v["cfg"] == tuple(full) and v["delays"][1:3] == full
                    and v["levels"][1:3] == full):
                return v
            return None
        big = tablet.wait_for(full_rig_vis, timeout=10.0, mark=mark)
        check(big is not None,
              f"vis config and rows follow the rig to {MAX_OUTPUTS} outputs "
              f"+ {MAX_REVERBS} reverbs")
        if big:
            check(big["arrays"][0] == MAX_OUTPUTS
                  and len(big["arrays"]) == 1 + MAX_OUTPUTS,
                  f"outputArrays carries all {MAX_OUTPUTS} array ids "
                  f"({len(big['arrays']) - 1})")
            row_len = 3 + MAX_OUTPUTS + MAX_REVERBS
            check(len(big["delays"]) == row_len
                  and len(big["levels"]) == row_len,
                  f"delays and levels rows each carry 3 + "
                  f"{MAX_OUTPUTS + MAX_REVERBS} values "
                  f"({len(big['delays'])} / {len(big['levels'])})")
        # Read after the full-size rows arrived: a datagram's size is logged
        # under the same lock as its messages.
        sizes = tablet.vis_datagram_sizes_since(mark)
        check(bool(sizes) and max(sizes) <= UDP_PAYLOAD_MAX,
              f"no /remote/vis/* datagram above {UDP_PAYLOAD_MAX} B "
              f"({len(sizes)} seen, largest "
              f"{max(sizes) if sizes else None} B)")

        # ---- 9. structural change: a delete retires a number -------------
        # Runs last: it changes the channel set every check above addresses.
        # Deleting a MIDDLE channel is the case a count cannot express — the
        # survivors keep their numbers, so the live set gains a permanent gap
        # and the highest number outruns the count.
        expected_after = [c for c in display_order if c != DELETED_CHANNEL]
        mark = tablet.mark()
        _, deletion = app.tool_confirmed("input_delete",
                                         {"input_id": DELETED_CHANNEL})
        payload = tool_payload(deletion)
        check(isinstance(payload, dict)
              and payload.get("deleted_channel_id") == DELETED_CHANNEL
              and payload.get("total") == len(expected_after),
              f"MCP input_delete retired channel {DELETED_CHANNEL} ({payload})")

        # A standalone push and a re-dump that embeds one are equally valid
        # deliveries — the snapshot is last-one-wins either way — so this only
        # requires that a fresh list arrives at all.
        pushed = tablet.wait_for(
            lambda msgs: latest_channel_list(msgs)[1] is not None,
            timeout=15.0, mark=mark)
        check(pushed is not None,
              "structural change delivers a fresh /remote/channelList")
        after, raw_after = latest_channel_list(tablet.since(mark))
        if raw_after is not None:
            check(after is not None,
                  f"pushed channelList payload validates ({raw_after})")
        if after is not None:
            after_numbers = [c for c, _s in after]
            check(after_numbers == expected_after,
                  f"inventory drops {DELETED_CHANNEL} and keeps the display "
                  f"order of the rest (got {after_numbers}, expected "
                  f"{expected_after})")
            check(sorted(after_numbers)
                  != list(range(1, len(after_numbers) + 1)),
                  f"live numbers are NOT dense 1..N - the retired number "
                  f"stays a gap ({after_numbers})")
            # The push builds its payload independently of the dump, so the
            # type has to be re-checked here and not only in section 2.
            check(dict(after).get(STEREO_CHANNEL) == 1,
                  f"pushed inventory still types channel {STEREO_CHANNEL} "
                  f"stereo ({after})")

        # The gap must survive a full dump too, not just the push: the tablet
        # rebuilds from whichever of the two arrives last.
        time.sleep(1.5)  # let the delete's own re-dump drain first
        mark = tablet.mark()
        tablet.tx.send("/remote/requestResync", [])
        dump9 = tablet.wait_for(
            lambda msgs: find_dump(msgs, after_seq=last_seq),
            timeout=20.0, mark=mark)
        check(dump9 is not None, "full dump after the delete")
        if dump9:
            info9 = analyze_dump(dump9["body"])
            inv9, raw9 = latest_channel_list(dump9["body"])
            check(inv9 is not None,
                  f"post-delete dump carries a valid channelList ({raw9})")
            if inv9 is not None:
                numbers9 = [c for c, _s in inv9]
                check(numbers9 == expected_after,
                      f"post-delete dump inventory matches the push (got "
                      f"{numbers9}, expected {expected_after})")
                check(len(inv9) == raw9[0] == dump9["count_complete"],
                      f"post-delete inventory length, its arg 0 and the dump "
                      f"count agree ({len(inv9)} / {raw9[0]} / "
                      f"{dump9['count_complete']})")
                check(set(numbers9) == info9["names"],
                      f"post-delete dump names exactly the listed channels "
                      f"(listed {sorted(numbers9)}, named "
                      f"{sorted(info9['names'])})")

        # ---- 12. a stereo pair added while connected arrives whole -------
        # The tablet draws a stereo pair's spread bar from its width, axis
        # offset and axis lock. A channel added mid-session used to reach it
        # only as the name / position / cluster burst of the channel-count
        # hook; the rest travels in the channel's own dump, which a tablet has
        # no reason to ask for, so the new pair drew no bar until the next
        # full resync. The inventory push now carries the dump of every
        # channel that is new or retyped. Added over MCP input_create, which
        # reaches the same handleChannelCountChange funnel as the Inputs
        # tab's channel list. Runs last: it adds a channel.
        time.sleep(1.5)  # let 9's resync and its trailing vis refresh drain
        mark = tablet.mark()
        _, creation = app.tool_confirmed("input_create",
                                         {"count": 1, "type": "stereo"})
        payload = tool_payload(creation)
        new_ids = (payload.get("created_channel_ids")
                   if isinstance(payload, dict) else None)
        check(isinstance(new_ids, list) and len(new_ids) == 1,
              f"MCP input_create added one stereo channel ({payload})")
        if isinstance(new_ids, list) and len(new_ids) == 1:
            new_pair = new_ids[0]
            stereo_image = {"/remoteInput/stereoWidth",
                            "/remoteInput/stereoAxisOffset",
                            "/remoteInput/stereoAxisLock"}

            def pair_state(msgs):
                return {adr for adr, _tt, a in msgs
                        if adr.startswith("/remoteInput/") and a
                        and a[0] == new_pair}

            def pair_arrived_whole(msgs):
                inventory, _raw = latest_channel_list(msgs)
                listed_stereo = (inventory is not None
                                 and dict(inventory).get(new_pair) == 1)
                seen = pair_state(msgs)
                return seen if listed_stereo and stereo_image <= seen else None
            whole = tablet.wait_for(pair_arrived_whole, timeout=5.0, mark=mark)
            check(whole is not None,
                  f"stereo channel {new_pair}, added while connected, arrives "
                  f"listed stereo with its width, axis offset and axis lock "
                  f"(got {sorted(pair_state(tablet.since(mark)))})")
            check(not any(adr == "/remote/dumpBegin"
                          for adr, _tt, _a in tablet.since(mark)),
                  "adding it sent no full dump, so only a per-channel push can "
                  "carry the stereo image")

            # The push is one datagram, sent into the burst a structural edit
            # makes; a tablet that lost it never saw the new pair until a
            # reconnect. The inventory now repeats every 2 s on a quiet scene.
            def repeat_lists_pair(msgs):
                inventory, _raw = latest_channel_list(msgs)
                if inventory is not None and dict(inventory).get(new_pair) == 1:
                    return inventory
                return None
            mark = tablet.mark()
            repeated = tablet.wait_for(repeat_lists_pair, timeout=3.0, mark=mark)
            check(repeated is not None,
                  f"the inventory repeats on a quiet scene, still listing "
                  f"{new_pair} stereo ({repeated})")

        return EXIT_PASS if not failures else EXIT_MISMATCH
    finally:
        graceful = app.close()
        tablet.close()
        osc_target.close()
        if not opts.keep_temp and graceful and not failures:
            shutil.rmtree(work_root, ignore_errors=True)
        else:
            print(f"[remote-mock] temp kept at {work_root}")
        if failures:
            print(f"[remote-mock] {len(failures)} failure(s):", file=sys.stderr)
            for f in failures:
                print(f"  - {f}", file=sys.stderr)


if __name__ == "__main__":
    sys.exit(main())
