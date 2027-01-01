#!/usr/bin/env python3
"""What only Linux has: no display at all, a second launch handed over by a file,
a JACK server that goes, copies onto a full disk (audit 2026-12-31).

  env HOME=<a folder of the tests> python3 linux_check.py --exe <WFS-DIY> [--only name,name]

JUCE takes the settings from $HOME/.config, so it runs with a HOME of its own and
refuses the account's. It starts an Xvfb and a dummy JACK server for itself, and
stops what it started. Needs Xvfb, jackd (jack2) and gcc.
"""

from __future__ import annotations

import argparse
import os
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

if not sys.platform.startswith("linux"):
    sys.exit("linux_check.py runs on Linux only")

import pwd

import common

HOME = Path(os.environ["HOME"])
CONFIG = HOME / ".config" / "WFS-DIY"
LOGS = CONFIG / "logs"
WORK = HOME / "linux_check"
DISPLAY = ":96"
JACK = "wfscheck"

SETTINGS = """<?xml version="1.0" encoding="UTF-8"?>

<PROPERTIES>
  <VALUE name="audioDeviceType" val="JACK"/>
  <VALUE name="audioDeviceName" val="system"/>
  <VALUE name="audioDeviceState" val="&lt;DEVICESETUP deviceType=&quot;JACK&quot; audioOutputDeviceName=&quot;system&quot; audioInputDeviceName=&quot;system&quot;/&gt;"/>
</PROPERTIES>
"""

# write() fails as on a full disk for files in a folder named "backups"
FULL_DISK = r"""
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
ssize_t write (int fd, const void* data, size_t size)
{
    static ssize_t (*real) (int, const void*, size_t);
    if (real == NULL) real = dlsym (RTLD_NEXT, "write");
    char link[64], path[4096];
    snprintf (link, sizeof link, "/proc/self/fd/%d", fd);
    ssize_t n = readlink (link, path, sizeof path - 1);
    if (n > 0 && (path[n] = 0, strstr (path, "/backups/") != NULL)) { errno = ENOSPC; return -1; }
    return real (fd, data, size);
}
"""

failures: list[str] = []


def check(ok: bool, what: str) -> None:
    print(("PASS " if ok else "FAIL ") + what, flush=True)
    if not ok:
        failures.append(what)


class App:
    """One launch, with its log. `display` None: no DISPLAY in its environment."""

    def __init__(self, exe: Path, args: list[str], display: str | None = DISPLAY, **env: str):
        CONFIG.mkdir(parents=True, exist_ok=True)
        (CONFIG / "WFS-DIY.settings").write_text(SETTINGS, encoding="utf-8")
        shutil.rmtree(LOGS, ignore_errors=True)
        full = dict(os.environ, JACK_DEFAULT_SERVER=JACK, JACK_NO_START_SERVER="1", **env)
        for name in ("DISPLAY", "WAYLAND_DISPLAY", "XAUTHORITY", "DBUS_SESSION_BUS_ADDRESS"):
            full.pop(name, None)
        if display is not None:
            full["DISPLAY"] = display
        self.env = full
        self.exe = exe
        self.proc = subprocess.Popen([str(exe), *args], env=full, stdin=subprocess.DEVNULL,
                                     stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    def text(self) -> str:
        return "".join(f.read_text(encoding="utf-8", errors="replace") for f in sorted(LOGS.glob("WFS-DIY_*.log")))

    def wait(self, needle: str, seconds: float = 25.0) -> bool:
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if needle in self.text():
                return True
            if self.proc.poll() is not None:
                break
            time.sleep(0.2)
        return needle in self.text()

    def how(self) -> str:
        code = self.proc.poll()
        return "running" if code is None else f"ended with {code}"

    def alive(self, after: float = 0.0) -> bool:
        time.sleep(after)
        return self.proc.poll() is None

    def second(self, *args: str) -> None:
        subprocess.run([str(self.exe), *args], env=self.env, stdin=subprocess.DEVNULL,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=20)

    def close(self) -> None:
        if self.proc.poll() is None:
            self.proc.send_signal(signal.SIGINT)
            try:
                self.proc.wait(8)
            except subprocess.TimeoutExpired:
                self.proc.kill()
                self.proc.wait()


def show(name: str, change: dict[str, tuple[str, str]] | None = None) -> Path:
    """A copy of the golden project under this name; change: file -> (old, new)."""
    folder = WORK / name
    shutil.rmtree(folder, ignore_errors=True)
    shutil.copytree(common.FIXTURE_DIR, folder)
    for file, (old, new) in (change or {}).items():
        text = (folder / file).read_text(encoding="utf-8")
        assert old in text, (file, old)
        (folder / file).write_text(text.replace(old, new, 1), encoding="utf-8")
    return folder / "golden-project.wfs"


def start_jack() -> subprocess.Popen:
    server = subprocess.Popen(["/usr/bin/jackd", "-n", JACK, "-d", "dummy", "-r", "48000", "-p", "480", "-C", "8", "-P", "16"],
                              stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(1.5)
    return server


# -- the cases ---------------------------------------------------------------

def no_display(exe: Path) -> None:
    for display in (None, ":95"):       # none, and one nobody answers on
        said = "no DISPLAY" if display is None else "a DISPLAY nobody answers on"
        app = App(exe, ["--unattended", str(show("headless"))], display)
        try:
            opened = app.wait("Configuration reloaded")
            check(opened and app.alive(3.0), f"launch-C1: with {said} the app opens its show and stays ({app.how()})")
        finally:
            app.close()


def no_display_box(exe: Path) -> None:
    # A GPU algorithm that cannot start: the box would come from the start of the engine
    gpu = show("gpu", {"system.xml": ('algorithmDSP="0"', 'algorithmDSP="3"')})
    app = App(exe, ["--unattended", str(gpu)], None, WFS_TEST_AUTOSTART_PROCESSING="1")
    try:
        said = app.wait("No display for this message: GPU")
        check(said and app.alive(3.0), f"launch-C2: a GPU algorithm that cannot start is logged, and the app stays ({app.how()})")
        check("falling back to CPU" in app.text(), "launch-C2: ...and it goes on with the CPU")
    finally:
        app.close()

    # A show whose files disagree, opened by somebody
    pair = show("pair", {"inputs.xml": ('<Input id="8" ', '<Input id="9" ')})
    app = App(exe, [str(pair)], None)
    try:
        said = app.wait("No display for this message")
        check(said and app.alive(3.0), f"launch-C2: the question about a show whose files disagree is logged ({app.how()})")
        check("Load anyway confirmed" not in app.text() and "Configuration reloaded" not in app.text(),
              "launch-C2: ...and answered with Cancel")
    finally:
        app.close()


def show_during_start(exe: Path) -> None:
    lock = CONFIG / "WFS-DIY-show-handover.txt"
    CONFIG.mkdir(parents=True, exist_ok=True)
    lock.write_text("\"/nonexistent/left from before.wfs\"\n", encoding="utf-8")
    wanted = show("during_start")
    app = App(exe, [])
    try:
        # The first one holds the lock by now, and builds its window for some time yet
        app.wait("Session started", 10)
        check(not lock.exists(), "launch-C4: a file left from before is dropped")
        early = "Audio devices" not in app.text()
        app.second(str(wanted))
        opened = app.wait("Loading complete config from " + str(wanted.parent))
        check(early and opened, f"launch-C4: a show opened while the app starts is opened by it (asked early: {early})")
        check("left from before" not in app.text(), "launch-C4: ...and not the one of the old file")
    finally:
        app.close()


def jack_goes(exe: Path, jack: list) -> None:
    app = App(exe, [str(show("jack"))])
    try:
        opened = app.wait("Configuration reloaded") and app.wait("Audio device changed: system @ 48000", 10)
        check(opened, "audio-C11: (set-up) a show on JACK")
        jack[0].kill()
        jack[0].wait()
        time.sleep(2.0)
        check(app.alive(), f"audio-C11: the JACK server goes ({app.how()})")
        app.second(str(show("jack_2")))
        again = app.wait("Loading complete config from " + str(WORK / "jack_2"))
        check(again and app.alive(4.0), f"audio-C11: a show is opened without it, and the app stays ({app.how()})")
    finally:
        app.close()
        jack[0] = start_jack()


def full_disk(exe: Path) -> None:
    source, shim = WORK / "full_disk.c", WORK / "full_disk.so"
    source.write_text(FULL_DISK, encoding="utf-8")
    subprocess.run(["gcc", "-shared", "-fPIC", "-o", str(shim), str(source), "-ldl"], check=True)
    wanted = show("full")
    for full in (False, True):
        env = {"WFS_MCP_AI_ENABLED": "1"}
        if full:
            env["LD_PRELOAD"] = str(shim)
        app = App(exe, [str(wanted)], **env)
        try:
            app.wait("Configuration reloaded")
            client = common.App.__new__(common.App)     # its MCP calls only
            client.proc, client._rpc_id = app.proc, 0
            client.wait_for_mcp(30)
            before = (wanted.parent / "system.xml").read_bytes()
            _, answer = client.tool_confirmed("session_save", {})
            copies = list((wanted.parent / "backups").glob("*.xml"))
            empty = [f.name for f in copies if f.stat().st_size == 0]
            failed = bool(common.envelope_result(answer).get("isError"))
            if full:
                check(not empty, f"state-C14: no empty backup is left by a full disk ({len(empty)} of {len(copies)})")
                check(failed and (wanted.parent / "system.xml").read_bytes() == before,
                      "state-C14: ...and the save stops, the show as it was")
            else:
                check(len(copies) >= 5 and not empty and not failed, f"state-C14: (control) a save makes its backups ({len(copies)})")
        finally:
            app.close()
        shutil.rmtree(wanted.parent / "backups", ignore_errors=True)


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", required=True)
    p.add_argument("--only", default="")
    args = p.parse_args()
    if HOME == Path(pwd.getpwuid(os.getuid()).pw_dir):
        print("HOME is the account's own: run it with a folder of the tests, its settings are replaced", file=sys.stderr)
        return 2

    exe = Path(args.exe).resolve()
    WORK.mkdir(parents=True, exist_ok=True)
    screen = subprocess.Popen(["Xvfb", DISPLAY, "-screen", "0", "1920x1200x24"], stdin=subprocess.DEVNULL,
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    jack = [start_jack()]
    cases = {"no_display": no_display, "no_display_box": no_display_box, "show_during_start": show_during_start,
             "jack_goes": lambda e: jack_goes(e, jack), "full_disk": full_disk}
    try:
        for name, case in cases.items():
            if not args.only or name in args.only.split(","):
                case(exe)
    finally:
        jack[0].terminate()
        screen.terminate()
        shutil.rmtree(WORK, ignore_errors=True)
    print("ALL PASS" if not failures else f"{len(failures)} FAILED")
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
