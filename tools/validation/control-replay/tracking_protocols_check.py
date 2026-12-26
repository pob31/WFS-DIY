"""PSN, RTTrP and MQTT tracking, end to end (audit 2026-12-26, network-R1 to R11).

One WFS-DIY run opens a series of shows, copies of the golden fixture that differ
in their tracking settings, the way Explorer does: by launching the app again
with the .wfs, which hands it to the running instance. The packets are built
here from the published layouts, and the broker is a stand-in.

  rttrp     RTTrPM packets, with and without timestamp, both byte orders, with
            modules the app does not use in between; Euler angles in radians.
  psn       PosiStageNet over multicast, on every interface and on a chosen one;
            the rotation vector is in radians.
  mqtt      The saved tag table and JSON names are used; a second show moves the
            receiver to its own broker; the same show again does not drop it.
  dead      Leaving a show whose broker never answers does not freeze the app.
  added     An input added while tracking runs gets the jump filter.

Usage:
  python tracking_protocols_check.py [--exe path] [--keep-temp]

Exit codes: 0 pass, 1 fail, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import json
import math
import os
import re
import shutil
import socket
import struct
import subprocess
import threading
import time
from pathlib import Path

import common

PSN_GROUP = "236.10.10.10"
OSC_PORT, PSN_PORT, RTTRP_PORT = 7000, 56565, 24220
DEAD_BROKER = "10.255.255.1"     # answers nothing: a connect waits for its timeout
OSC, PSN, RTTRP, MQTT = 1, 2, 3, 4


# -- shows -------------------------------------------------------------------

def make_show(root: Path, name: str, protocol: int, port: int, **attributes: str) -> Path:
    project = common.copy_fixture_to_temp(root / name)
    network = project / "network.xml"
    text = network.read_text(encoding="utf-8")
    values = {"trackingEnabled": "1", "trackingProtocol": str(protocol), "trackingPort": str(port), **attributes}
    for key, value in values.items():
        text, n = re.subn(rf'\b{key}="[^"]*"', lambda _: f'{key}="{value}"', text, count=1)
        assert n == 1, key
    network.write_text(text, encoding="utf-8")

    inputs = project / "inputs.xml"       # input 1 tracks ID 1, unsmoothed
    text = inputs.read_text(encoding="utf-8")
    text = text.replace('inputTrackingActive="0"', 'inputTrackingActive="1"', 1)
    text = text.replace('inputTrackingSmooth="100"', 'inputTrackingSmooth="0"', 1)
    inputs.write_text(text, encoding="utf-8")
    return common.fixture_wfs(project)


# -- packets -----------------------------------------------------------------

def rttrp_packet(x: float, y: float, z: float, yaw: float, *, timestamp: bool, little: bool) -> bytes:
    o = "<" if little else ">"

    def module(kind: int, body: bytes) -> bytes:
        return struct.pack(o + "BH", kind, len(body) + 3) + body

    point = module(0x06, struct.pack(o + "H3dB", 0, 9.0, 9.0, 9.0, 1))
    motion = module(0x20, struct.pack(o + "3d6f", 9.0, 9.0, 9.0, *([9.0] * 6)))
    centroid = module(0x02, struct.pack(o + "H3d", 0, x, y, z))
    euler = module(0x04, struct.pack(o + "HH3d", 0, 0x0123, 0.0, 0.0, yaw))

    def trackable(name: bytes, subs: list[bytes]) -> bytes:
        stamp = struct.pack(o + "I", 123456) if timestamp else b""
        return module(0x51 if timestamp else 0x01,
                      bytes([len(name)]) + name + stamp + bytes([len(subs)]) + b"".join(subs))

    body = trackable(b"Tracker77", [module(0x02, struct.pack(o + "H3d", 0, 8.0, 8.0, 8.0))]) \
        + trackable(b"Tracker1", [point, centroid, motion, euler])
    signatures = b"\x54\x41\x34\x43" if little else b"\x41\x54\x43\x34"
    return signatures + struct.pack(">H", 2) + struct.pack(o + "I", 1) + b"\x00" \
        + struct.pack(o + "HI", 18 + len(body), 0) + b"\x02" + body


def psn_packet(x: float, y: float, z: float, rotation: tuple[float, float, float], frame: int) -> bytes:
    def chunk(ident: int, body: bytes, parent: bool = False) -> bytes:
        return struct.pack("<HH", ident, len(body) | (0x8000 if parent else 0)) + body

    tracker = chunk(1, chunk(0, struct.pack("<3f", x, y, z)) + chunk(2, struct.pack("<3f", *rotation)), True)
    header = chunk(0, struct.pack("<QBBBB", 1000 * frame, 2, 0, frame & 255, 1))
    return chunk(0x6755, header + chunk(1, tracker, True), True)


class Broker:
    """Accepts any subscriber and sends it one tag's position every 100 ms."""

    def __init__(self, topic: str, payload: dict):
        self.connections = 0
        body = json.dumps(payload).encode()
        name = topic.encode()
        rest = struct.pack(">H", len(name)) + name + body
        self.publish = b"\x30" + bytes([len(rest)]) + rest
        self.server = socket.create_server(("127.0.0.1", 0))
        self.port = self.server.getsockname()[1]
        threading.Thread(target=self._accept, daemon=True).start()

    def _accept(self) -> None:
        while True:
            try:
                client, _ = self.server.accept()
            except OSError:
                return
            self.connections += 1
            threading.Thread(target=self._serve, args=(client,), daemon=True).start()

    def _serve(self, client: socket.socket) -> None:
        try:
            client.recv(256)
            client.sendall(b"\x20\x02\x00\x00")
            client.recv(256)
            client.sendall(b"\x90\x03\x00\x01\x00")
            while True:
                client.sendall(self.publish)
                time.sleep(0.1)
        except OSError:
            client.close()


# -- run ---------------------------------------------------------------------

def lan_interfaces() -> list[tuple[str, str]]:
    """(friendly name, IPv4) of the adapters that are up."""
    found = []
    out = subprocess.run(["powershell", "-NoProfile", "-Command",
                          "Get-NetAdapter | Where-Object Status -eq Up | Get-NetIPAddress -AddressFamily IPv4 "
                          "-ErrorAction SilentlyContinue | ForEach-Object { $_.InterfaceAlias + '|' + $_.IPAddress }"],
                         capture_output=True, text=True, encoding="oem", errors="replace").stdout.split("\n")
    for line in out:
        name, _, ip = line.strip().partition("|")
        if ip and not ip.startswith("169.254") and name.isascii() and "&" not in name:
            found.append((name, ip))
    return found


class Check:
    def __init__(self, exe: Path):
        self.exe, self.failures = exe, []

    def report(self, ok: bool, what: str) -> None:
        print(f"[protocols] {'PASS' if ok else 'FAIL'}  {what}")
        if not ok:
            self.failures.append(what)

    @staticmethod
    def read(path: str) -> float | None:
        try:
            value = common.oscquery_get(path)
            return float(value[0])
        except Exception:  # noqa: BLE001
            return None

    def open(self, show: Path, settle: float = 1.5) -> float:
        """Open a show in the running app; returns the longest time an
        OSCQuery read, which the message thread answers, had to wait."""
        subprocess.run([str(self.exe), str(show)], cwd=str(self.exe.parent), timeout=20, check=False)
        longest, end = 0.0, time.monotonic() + settle
        while time.monotonic() < end:
            start = time.monotonic()
            self.read("/wfs/input/1/offsetX")
            longest = max(longest, time.monotonic() - start)
            time.sleep(0.02)
        return longest

    def expect(self, what: str, send, **want: float) -> None:
        """Send until every wanted value is read back, for 3 s at most."""
        end, got = time.monotonic() + 3.0, {}
        while time.monotonic() < end:
            send()
            time.sleep(0.1)
            got = {k: self.read(f"/wfs/input/1/{k}") for k in want}
            if all(v is not None and abs(v - want[k]) < 1e-3 for k, v in got.items()):
                break
        else:
            self.report(False, f"{what}: got {got}, wanted {want}")
            return
        self.report(True, what)


def run(check: Check, root: Path) -> None:
    adapters = lan_interfaces()
    lan = adapters[0] if adapters else None
    topic = "dwm/node/+/uplink/location"
    broker_a = Broker("dwm/node/ab12/uplink/location", {"position": {"px": 1.5, "py": -2.5, "pz": 0.5}})
    broker_b = Broker("dwm/node/cd34/uplink/location", {"x": 3.5, "y": 4.5, "z": 0.25})
    mqtt = {"trackingMqttHost": "127.0.0.1", "trackingMqttTopic": topic}
    shows = {
        "rttrp": make_show(root, "rttrp", RTTRP, RTTRP_PORT),
        "psn": make_show(root, "psn", PSN, PSN_PORT),
        "mqtt_a": make_show(root, "mqtt_a", MQTT, broker_a.port, **mqtt, trackingMqttTagIds="AB12",
                            trackingMqttJsonX="position.px", trackingMqttJsonY="position.py", trackingMqttJsonZ="position.pz"),
        "mqtt_b": make_show(root, "mqtt_b", MQTT, broker_b.port, **mqtt, trackingMqttTagIds="CD34"),
        "dead": make_show(root, "dead", MQTT, 1883, trackingMqttHost=DEAD_BROKER, trackingMqttTopic=topic),
        "osc": make_show(root, "osc", OSC, OSC_PORT),
    }
    if lan:
        shows["psn_lan"] = make_show(root, "psn_lan", PSN, PSN_PORT, trackingPsnInterface=lan[0])

    app = common.App(check.exe, shows["rttrp"], ai_enabled=True)
    udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    frame = [0]

    def rttrp(*args, **kwargs):
        return lambda: udp.sendto(rttrp_packet(*args, **kwargs), ("127.0.0.1", RTTRP_PORT))

    def psn(x, y, z, rotation, via):
        def send():
            frame[0] += 1
            udp.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_IF, socket.inet_aton(via))
            try:
                udp.sendto(psn_packet(x, y, z, rotation, frame[0]), (PSN_GROUP, PSN_PORT))
            except OSError:
                pass    # no route: nobody listens on that interface, and the check fails
        return send

    try:
        app.wait_for_oscquery()
        app.wait_for_mcp()
        time.sleep(1.0)

        check.expect("RTTrP: timestamped trackable, yaw in radians",
                     rttrp(1.0, 2.0, 0.5, math.pi / 2, timestamp=True, little=False), offsetX=1.0, offsetY=2.0, offsetZ=0.5, rotation=90)
        check.expect("RTTrP: without timestamp",
                     rttrp(-1.0, 3.0, 0.25, -math.pi / 4, timestamp=False, little=False), offsetX=-1.0, offsetY=3.0, rotation=-45)
        check.expect("RTTrP: little-endian",
                     rttrp(4.0, 5.0, 0.75, 0.0, timestamp=True, little=True), offsetX=4.0, offsetY=5.0, rotation=0)

        check.open(shows["psn"])
        check.expect("PSN: every interface, rotation vector in radians",
                     psn(1.25, 2.25, 0.5, (0.0, 0.0, math.pi / 2), "127.0.0.1"), offsetX=1.25, offsetY=2.25, rotation=90)
        if lan:
            check.expect(f"PSN: every interface, sent on {lan[0]}",
                         psn(2.5, 1.5, 0.5, (0.0, 0.0, -math.pi / 3), lan[1]), offsetX=2.5, rotation=-60)
            check.open(shows["psn_lan"])
            check.expect(f"PSN: the saved interface ({lan[0]}) is the one used",
                         psn(5.5, 1.5, 0.5, (0.0, 0.0, 0.0), lan[1]), offsetX=5.5, rotation=0)
            if len(adapters) > 1:
                for _ in range(5):
                    psn(9.5, 1.5, 0.5, (0.0, 0.0, 0.0), adapters[1][1])()
                    time.sleep(0.05)
                time.sleep(0.2)
                check.report(check.read("/wfs/input/1/offsetX") == 5.5, f"PSN: ...and what is sent on {adapters[1][0]} is left out")

        check.open(shows["mqtt_a"])
        check.expect("MQTT: the show's tag table and JSON names are used", lambda: None, offsetX=1.5, offsetY=-2.5, offsetZ=0.5)
        check.open(shows["mqtt_b"])
        check.expect("MQTT: another show moves it to its own broker and tags", lambda: None, offsetX=3.5, offsetY=4.5)
        usual = check.open(shows["mqtt_b"])
        check.report(broker_b.connections == 1, f"MQTT: the same show again keeps the connection ({broker_b.connections} made)")

        check.open(shows["osc"])     # another protocol first, so that a receiver starts for the dead broker
        check.open(shows["dead"])
        leaving = check.open(shows["osc"], settle=3.5)
        check.report(leaving < usual + 1.0, f"MQTT: leaving a broker that never answers holds the app {leaving:.2f} s (a load: {usual:.2f} s)")

        app.tool_confirmed("input_create", {"channel_type": "mono"})
        time.sleep(0.5)
        count = 9    # the fixture has eight
        osc = common.OSCSender(delay=0.1)
        osc.send("/wfs/input/trackingActive", [("i", count), ("i", 1)])
        osc.send("/wfs/input/trackingSmooth", [("i", count), ("f", 100.0)])
        osc.send("/wfs/input/trackingID", [("i", count), ("i", count)])
        osc.close()
        tracker = common.OSCSender(port=OSC_PORT, delay=0.1)
        for x in (1.0, 1.0, 40.0):
            tracker.send("/wfs/tracking", [("i", count), ("f", x), ("f", 0.0), ("f", 0.0)])
        tracker.close()
        time.sleep(0.3)
        got = check.read(f"/wfs/input/{count}/offsetX")
        check.report(got is not None and abs(got - 1.0) < 1e-3, f"an input added while tracking runs rejects a jump (offset {got}, wanted 1.0)")
        check.report(app.alive(), "the app is still running")
    finally:
        app.close()


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--keep-temp", action="store_true")
    args = p.parse_args()

    exe = common.find_exe(args.exe)
    root = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "tracking_protocols"
    shutil.rmtree(root, ignore_errors=True)
    # Opening shows stores the last project folder: put the settings back after
    settings = Path(os.environ["APPDATA"]) / "WFS-DIY" / "WFS-DIY.settings"
    saved = settings.read_bytes() if settings.exists() else None

    common.kill_stale_instances()
    check = Check(exe)
    try:
        run(check, root)
    finally:
        if saved is not None:
            settings.write_bytes(saved)
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)

    print("[protocols] ALL PASS" if not check.failures else f"[protocols] {len(check.failures)} FAILED")
    return common.EXIT_PASS if not check.failures else common.EXIT_MISMATCH


if __name__ == "__main__":
    raise SystemExit(main())
