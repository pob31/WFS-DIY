"""Every OSC address the app gives out must be one it takes.

Two places give addresses: the tool manifest (`osc_path` of
mcp_describe_parameters, which an assistant copies into QLab and Companion
cues) and the status bar, which shows the address of the control under the
pointer in its OSC mode. A cue made from an address the app refuses does
nothing (audit 2026-12-31, build-C2 and build-C3).

Sends each address once, with a channel, a band and a value where it has them,
to a temp copy of the fixture, and reads what the session log says was refused
because the address is unknown or something it needs was left out.

Usage:  python osc_paths_check.py [--exe path] [--keep-temp]
Exit codes: 0 pass, 1 mismatch, 2 usage, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import sys
import time
from pathlib import Path

import common

LOGS = Path(os.environ["APPDATA"]) / "WFS-DIY" / "logs"
# (the log's words for both; a value out of range is not what is asked here)
REFUSED = re.compile(r"(/[\w/]+)(?: is not an address of this app| needs |: .*(?:needs|missing))")


def from_the_manifest() -> dict[str, list]:
    manifest = json.loads((common.REPO_ROOT / "Source/Network/MCP/generated_tools.json").read_text(encoding="utf-8"))
    paths: dict[str, list] = {}
    for tool in manifest["tools"]:
        path = tool.get("internal_osc_path", "")
        if not path:
            continue
        has = tool["parameters"]["properties"]
        args = [("i", 1)] if any(name.endswith("_id") for name in has) else []
        args += [("i", 1)] if "band" in has or "tap" in has else []
        paths[path] = args + [("f", 0.5)]
    return paths


def from_the_status_bar() -> dict[str, list]:
    paths: dict[str, list] = {}
    for source in sorted((common.REPO_ROOT / "Source/gui").rglob("*.h")):
        for path, rest in re.findall(r'oscMethodMap\s*\[[^\n]*?\]\s*=\s*"(/[^" ]+)([^"]*)";', source.read_text(encoding="utf-8")):
            args: list = []
            for word in re.findall(r"<[^>]+>|\[[^\]]+\]", rest):
                args.append(("f", 0.5) if word in ("<value>", "[value]") else ("i", 1))
            paths.setdefault(path, args)
    return paths


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--keep-temp", action="store_true")
    args = p.parse_args()

    exe = common.find_exe(args.exe)
    common.kill_stale_instances()
    work_root = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "osc_paths"
    project = common.copy_fixture_to_temp(work_root)

    given = {"the tool manifest": from_the_manifest(), "the status bar": from_the_status_bar()}
    before = set(LOGS.glob("WFS-DIY_*.log"))
    failures = 0
    app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
    try:
        app.wait_for_mcp()
        app.wait_for_oscquery()
        log = max((f for f in LOGS.glob("WFS-DIY_*.log") if f not in before), key=lambda f: f.stat().st_mtime)
        osc = common.OSCSender(delay=0.004)

        for where, paths in given.items():
            refused: dict[str, str] = {}
            sent = sorted(paths.items())
            for start in range(0, len(sent), 15):
                seen = log.stat().st_size
                for path, values in sent[start:start + 15]:
                    osc.send(path, values)
                time.sleep(0.3)
                with open(log, "rb") as f:
                    f.seek(seen)
                    lines = f.read().decode("utf-8", "replace").splitlines()
                found = [(m.group(1), line) for line in lines if (m := REFUSED.search(line))]
                refused.update({path: line for path, line in found if path in paths})
                time.sleep(sum("OSC refused" in line for line in lines) / 5.0)     # the log takes five refusals a second for good

            for path, line in sorted(refused.items()):
                print(f"[osc-paths] FAIL {where} gives {path}: {line.split('] ', 2)[-1][:160]}")
            print(f"[osc-paths] {'PASS' if not refused else 'FAIL'} {len(paths)} addresses of {where}, {len(refused)} refused")
            failures += len(refused)
        osc.close()
    finally:
        app.close()
        if not args.keep_temp:
            shutil.rmtree(work_root, ignore_errors=True)

    print(f"[osc-paths] RESULT: {'ALL PASS' if failures == 0 else f'{failures} FAILED'}")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
