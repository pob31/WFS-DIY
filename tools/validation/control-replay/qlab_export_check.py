"""Cues written into two QLabs, one of them given by name (audit 2026-12-27,
network-B3): its replies were dropped, because their sender is an address and the
field holds a name, and its group stayed empty.

Two stand-ins answer on 127.0.0.1 (as "localhost") and 127.0.0.2, each with
identifiers of its own. Both must get every cue moved into their own group.

Usage:
  python qlab_export_check.py [--exe path]

Exit codes: 0 pass, 1 fail, 3 app failed to start. Not on macOS, which has no
second loopback address.
"""

from __future__ import annotations

import argparse
import json
import shutil
import socket
import sys
import tempfile
import threading
import time
from pathlib import Path

import common
from oscquery_echo_check import parse_osc

REPLY_PORT = 53001


class QLab(threading.Thread):
    def __init__(self, ip: str, prefix: str) -> None:
        super().__init__(daemon=True)
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.sock.bind((ip, 53000))
        self.prefix, self.made, self.moves = prefix, 0, []
        self.start()

    def run(self) -> None:
        while True:
            try:
                data, sender = self.sock.recvfrom(65536)
            except OSError:
                return
            for address, args in [parse_osc(data)]:
                if address == "/cue/selected/uniqueID":
                    self.made += 1
                    reply = json.dumps({"status": "ok", "data": f"{self.prefix}{self.made}"})
                    self.sock.sendto(common.encode_message("/reply/cue/selected/uniqueID", [("s", reply)]), (sender[0], REPLY_PORT))
                elif address.startswith("/move/"):
                    self.moves.append((address[6:], args[-1]))


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe")
    args = parser.parse_args()
    if sys.platform == "darwin":
        print("[qlab] skipped: no second loopback address")
        return 0
    exe = common.find_exe(args.exe)
    root = Path(tempfile.mkdtemp(prefix="wfs_qlab_"))
    project = common.copy_fixture_to_temp(root)
    network = project / "network.xml"
    text = network.read_text(encoding="utf-8")
    targets = "".join(f'<Target id="{n}" networkTSname="Q{n}" networkTSdataMode="0" networkTSip="{ip}" networkTSport="53000" '
                      f'networkTSrxEnable="1" networkTStxEnable="1" networkTSProtocol="7" networkTSqlabPatch="1"/>'
                      for n, ip in ((1, "localhost"), (2, "127.0.0.2")))
    network.write_text(text.replace("</Network>", targets + "</Network>"), encoding="utf-8")

    failures = []

    def check(ok: bool, what: str) -> None:
        print(f"[qlab] {'PASS' if ok else 'FAIL'}  {what}")
        if not ok:
            failures.append(what)

    common.kill_stale_instances()
    machines = [QLab("127.0.0.1", "A"), QLab("127.0.0.2", "B")]
    app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
    try:
        app.wait_for_mcp()
        app.wait_for_oscquery()

        def ask(tool: str, arguments: dict) -> dict:
            reply = app.tool_confirmed(tool, arguments)[1]
            if common.envelope_result(reply).get("isError"):
                failures.append(tool)
                print(f"[qlab] FAIL  {tool}: {str(reply)[:300]}")
            return common.tool_payload(reply)

        def export(name: str) -> None:
            # The first item of the scope alone: every value of a show is minutes of cues
            ask("snapshot_store", {"name": name})
            scope = ask("snapshot_get_scope", {"name": name})
            items = [(family, item["item"]) for family in ("inputs", "effects") for item in scope[family]["items"]]
            ask("snapshot_set_scope", {"name": name, "changes": [{"family": f, "item": i, "included": False} for f, i in items[1:]]})
            ask("snapshot_export_cues", {"name": name})

        def quiet(seconds: float = 4.0, limit: float = 90.0) -> None:
            end, last, since = time.monotonic() + limit, -1, time.monotonic()
            while time.monotonic() < end and time.monotonic() - since < seconds:
                now = sum(m.made + len(m.moves) for m in machines)
                if now != last:
                    last, since = now, time.monotonic()
                time.sleep(0.1)

        export("Two machines")
        quiet()
        for machine, which in zip(machines, ("the one given by name", "the one given by address")):
            groups = {group for _, group in machine.moves}
            check(len(machine.moves) > 0 and groups == {machine.prefix + "1"},
                  f"{which} gets its cues in its own group ({len(machine.moves)} cues, groups {groups})")
        check(len(machines[0].moves) == len(machines[1].moves), "both get as many")
    finally:
        app.close()
        for machine in machines:
            machine.sock.close()
        shutil.rmtree(root, ignore_errors=True)
    print("[qlab] ALL PASS" if not failures else f"[qlab] {len(failures)} FAILED")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
