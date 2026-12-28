"""Unattended launch: the app started with nobody at the screen.

Each case launches the app once on a temp copy of the golden fixture, reads
the session log that launch created and counts the windows it put up, then
closes it. What must hold:

  plain        no option, setting off: no show is opened (as before)
  open-last    --open-last opens the show the settings name as the last one
  setting      openLastShowAtLaunch=true in the settings does the same
  no-last      --open-last with no last show: says so, opens nothing
  late-show    --open-last while the last show's folder is not there yet (a
               disk that mounts late): looked for again, opened once there
  unknown      an option this version does not know is said and ignored, and
               the show named beside it still opens
  asked        a show whose system.xml and inputs.xml disagree, attended: the
               question is put (a second window) - the control for the next
  declined     the same show with --unattended: no question, nothing opened,
               the log says why
  late         --unattended with the device "not ready" twice
               (WFS_TEST_AUDIO_DEVICE_LATE=2): two further tries, the third
               opens it. Needs --device.
  late-once    attended, not ready once: one try, no further one
  late-processing  processing asked for before the late device is there
               (WFS_TEST_AUTOSTART_PROCESSING): the engine starts when the
               device opens. Needs --device. The app is killed at the end,
               since it asks before quitting with processing on.
  second-asked     a second launch naming the broken show, attended: its
               show reaches the first instance and the question is put
  second-declined  the same with --unattended on the second launch: declined

The audio device is never the saved one: --device "type|name" is opened, or,
without it, a device that does not exist (and `late` is skipped).

The settings file (%APPDATA%/WFS-DIY/WFS-DIY.settings) is backed up and put
back around the whole run.

Usage:
  python unattended_check.py --exe path [--device "Windows Audio|<endpoint>"]
                             [--only case,case]

Exit codes: 0 pass, 1 mismatch, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import sys
import time
from pathlib import Path
from xml.sax.saxutils import quoteattr

import common
from run_selftest import inject_device

APPDATA = Path(os.environ["APPDATA"]) / "WFS-DIY"
SETTINGS = APPDATA / "WFS-DIY.settings"
LOG_DIR = APPDATA / "logs"
WORK_ROOT = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "unattended"

NO_DEVICE = "ASIO|No Such Device"


def set_value(text: str, key: str, value: str | None) -> str:
    """One <VALUE name=key val=value/> of a JUCE PropertiesFile; None removes it."""
    text = re.sub(r'[ \t]*<VALUE name="' + re.escape(key) + r'" val="[^"]*"/>\r?\n?', "", text)
    if value is None:
        return text
    return text.replace("</PROPERTIES>",
                        '  <VALUE name="' + key + '" val=' + quoteattr(value) + "/>\n</PROPERTIES>", 1)


def write_settings(base: str, device: str, last_folder: Path | None, open_last: bool) -> None:
    text = set_value(base, "lastProjectFolder", str(last_folder) if last_folder else None)
    text = set_value(text, "openLastShowAtLaunch", "1" if open_last else None)
    text = re.sub(r'\s*<VALUE name="audioDeviceState">.*?</VALUE>', "", text, flags=re.S)
    text = set_value(text, "audioDeviceState", None)
    for key in ("audioDeviceType", "audioDeviceName"):
        if '<VALUE name="' + key + '"' not in text:
            text = set_value(text, key, "")
    SETTINGS.write_text(text, encoding="utf-8")
    inject_device(SETTINGS, device)
    written = SETTINGS.read_text(encoding="utf-8")
    saved_device = re.sub(r'<VALUE name="lastProjectFolder"[^>]*>', "", written)
    assert "MADIface" not in saved_device, "the saved MADIface must never be opened"


def break_pair(project: Path) -> None:
    """inputs.xml names an input that system.xml's channel list does not."""
    inputs = project / "inputs.xml"
    text = inputs.read_text(encoding="utf-8")
    assert '<Input id="8" ' in text
    inputs.write_text(text.replace('<Input id="8" ', '<Input id="9" ', 1), encoding="utf-8")


class Launch:
    """One launch: its log text and how many windows it showed."""

    def __init__(self, exe: Path, args: list[str], wfs: Path | None,
                 env: dict[str, str], wait_for: list[str], timeout: float,
                 second: tuple[list[str], Path] | None = None,
                 force_close: bool = False,
                 after: tuple[str, object] | None = None):
        """second: (options, show) of a second launch made once the first is
        up; it hands them to the first and ends. force_close: the app is left
        with processing running, which asks before it quits. after: (text,
        function), the function is called once when the log holds the text."""
        logs_before = set(LOG_DIR.glob("WFS-DIY_*.log"))
        for k, v in env.items():
            os.environ[k] = v
        self.text = ""
        self.windows = 0
        app = None
        try:
            app = common.App(exe, wfs, ai_enabled=False, extra_args=args)
            if second is not None:
                # The window must be up to be handed a second launch
                up = time.monotonic() + 30.0
                while time.monotonic() < up and not common._enum_windows_for_pid(app.proc.pid):
                    time.sleep(0.25)
                time.sleep(3.0)
                other = common.App(exe, second[1], ai_enabled=False, extra_args=second[0])
                try:
                    other.proc.wait(timeout=20.0)
                except Exception:
                    other.force_kill()
            deadline = time.monotonic() + timeout
            log = None
            while time.monotonic() < deadline and app.alive():
                fresh = [f for f in LOG_DIR.glob("WFS-DIY_*.log") if f not in logs_before]
                if fresh:
                    # The first one made: the instance this launch started
                    log = min(fresh, key=lambda f: f.stat().st_ctime)
                    self.text = log.read_text(encoding="utf-8", errors="replace")
                    if after is not None and after[0] in self.text:
                        after[1]()
                        after = None
                    if all(w in self.text for w in wait_for):
                        break
                time.sleep(0.5)
            # Let a dialog that is on its way come up before the windows are counted
            time.sleep(2.5)
            if log is not None:
                self.text = log.read_text(encoding="utf-8", errors="replace")
            self.windows = len(common._enum_windows_for_pid(app.proc.pid)) if app.alive() else 0
            self.exited_early = not app.alive()
        finally:
            for k in env:
                os.environ.pop(k, None)
            if app is not None and force_close:
                app.force_kill()
            elif app is not None and not app.close():
                print("[unattended] WARNING: the app did not close gracefully", file=sys.stderr)
            time.sleep(1.5)

    def has(self, needle: str) -> bool:
        return needle in self.text

    def count(self, needle: str) -> int:
        return self.text.count(needle)


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--device", default=None, help='"type|name" of an audio device that opens here')
    p.add_argument("--only", default="", help="comma-separated case names")
    args = p.parse_args()

    exe = common.find_exe(args.exe)
    only = {c for c in args.only.split(",") if c}
    device = args.device or NO_DEVICE

    backup = Path(os.environ.get("TEMP", ".")) / "wfs-unattended-settings.bak"
    shutil.copy2(SETTINGS, backup)
    base = SETTINGS.read_text(encoding="utf-8")

    failures = 0
    ran = 0

    def check(ok: bool, what: str) -> None:
        nonlocal failures
        if not ok:
            failures += 1
        print(("PASS " if ok else "FAIL ") + what, flush=True)

    def wanted(name: str) -> bool:
        return not only or name in only

    def fresh_project() -> Path:
        return common.copy_fixture_to_temp(WORK_ROOT)

    opening = "Opening project from: "

    try:
        common.kill_stale_instances()

        if wanted("plain"):
            ran += 1
            project = fresh_project()
            write_settings(base, device, project, open_last=False)
            run = Launch(exe, [], None, {}, ["Channels:"], 30.0)
            check(not run.exited_early, "plain: the app stays up")
            check(not run.has(opening), "plain: no show is opened by a launch that names none")
            check(not run.has("Unattended launch"), "plain: the launch is not unattended")
            check(run.windows == 1, f"plain: one window ({run.windows})")

        if wanted("open-last"):
            ran += 1
            project = fresh_project()
            write_settings(base, device, project, open_last=False)
            run = Launch(exe, ["--open-last"], None, {}, [opening], 40.0)
            check(run.has(opening + str(project)), "open-last: the last show is opened, from the copy")
            check(run.has("Unattended launch"), "open-last: the launch is unattended")
            check(not run.has("Project not opened"), "open-last: nothing refused")
            check(run.windows == 1, f"open-last: one window ({run.windows})")

        if wanted("setting"):
            ran += 1
            project = fresh_project()
            write_settings(base, device, project, open_last=True)
            run = Launch(exe, [], None, {}, [opening], 40.0)
            check(run.has(opening + str(project)), "setting: openLastShowAtLaunch opens the last show")
            check(run.has("Unattended launch"), "setting: the launch is unattended")

        if wanted("no-last"):
            ran += 1
            fresh_project()
            write_settings(base, device, None, open_last=False)
            run = Launch(exe, ["--open-last"], None, {}, ["there is no last show"], 30.0)
            check(run.has("there is no last show to open"), "no-last: says there is no last show")
            check(not run.has(opening), "no-last: opens nothing")
            check(run.has("Unattended launch"), "no-last: unattended all the same, the computer starts by itself")

        if wanted("late-show"):
            ran += 1
            fresh_project()
            late = WORK_ROOT / "late" / common.FIXTURE_DIR.name
            write_settings(base, device, late, open_last=False)
            run = Launch(exe, ["--open-last"], None, {}, [opening], 40.0,
                         after=("yet, next look in 3 s",
                                lambda: shutil.copytree(common.FIXTURE_DIR, late)))
            check(run.has("Launch: no show at " + str(late) + " yet"),
                  "late-show: the last show's folder is not there, the log says so")
            check(run.has(opening + str(late)), "late-show: it is opened once it is there")

        if wanted("unknown"):
            ran += 1
            project = fresh_project()
            write_settings(base, device, None, open_last=False)
            run = Launch(exe, ["--frobnicate=1"], common.fixture_wfs(project), {}, [opening], 40.0)
            check(run.has("Launch option --frobnicate is not known"), "unknown: the option is named in the log")
            check(run.has(opening + str(project)), "unknown: the show beside it still opens")

        if wanted("asked"):
            ran += 1
            project = fresh_project()
            break_pair(project)
            write_settings(base, device, None, open_last=False)
            run = Launch(exe, [], common.fixture_wfs(project), {}, [opening], 40.0)
            check(run.windows == 2, f"asked: attended, the question is put up as a second window ({run.windows})")
            check(not run.has("question not asked"), "asked: attended, nothing is declined")

        if wanted("declined"):
            ran += 1
            project = fresh_project()
            break_pair(project)
            write_settings(base, device, None, open_last=False)
            run = Launch(exe, ["--unattended"], common.fixture_wfs(project), {}, ["Project not opened"], 40.0)
            check(run.has("Project not opened: its system.xml and inputs.xml disagree"),
                  "declined: the log says the show was not opened and why")
            check(run.has("Channel list question not asked (unattended)"), "declined: the question is not put")
            check(run.windows == 1, f"declined: no second window ({run.windows})")
            check(not run.has("Loading network config"), "declined: nothing of the show is loaded")

        if wanted("late"):
            if args.device is None:
                print("SKIP late: needs --device, an audio device that opens here", flush=True)
            else:
                ran += 1
                project = fresh_project()
                write_settings(base, device, None, open_last=False)
                run = Launch(exe, ["--unattended"], common.fixture_wfs(project),
                             {"WFS_TEST_AUDIO_DEVICE_LATE": "2"}, ["opened at try 3"], 60.0)
                check(run.count("did not open") == 2, f"late: two tries find nothing ({run.count('did not open')})")
                check(run.has("next try in 3 s") and run.has("next try in 6 s"),
                      "late: the tries are 3 s then 6 s apart")
                check(run.has("opened at try 3"), "late: the third try opens the device")
                check(run.has("Audio device changed: "), "late: the device then reports itself open")

        if wanted("late-processing"):
            if args.device is None:
                print("SKIP late-processing: needs --device, an audio device that opens here", flush=True)
            else:
                ran += 1
                project = fresh_project()
                write_settings(base, device, None, open_last=False)
                run = Launch(exe, ["--unattended"], common.fixture_wfs(project),
                             {"WFS_TEST_AUDIO_DEVICE_LATE": "2", "WFS_TEST_AUTOSTART_PROCESSING": "1"},
                             ["Starting audio engine:"], 60.0, force_close=True)
                refused = run.text.find("startAudioEngine: no audio device available")
                opened = run.text.find("opened at try 3")
                started = run.text.find("Starting audio engine:")
                check(refused >= 0, "late-processing: processing asked for with no device does not start the engine")
                check(opened > refused >= 0, "late-processing: the device opens after that")
                check(run.has("processing was already on, starting the engine") and started > opened >= 0,
                      "late-processing: the engine starts once the device is there")

        if wanted("second-asked"):
            ran += 1
            project = fresh_project()
            break_pair(project)
            write_settings(base, device, None, open_last=False)
            run = Launch(exe, [], None, {}, [opening], 40.0,
                         second=([], common.fixture_wfs(project)))
            check(run.has(opening + str(project)), "second-asked: a second launch hands its show to the first")
            check(run.windows == 2, f"second-asked: attended, the question is put up ({run.windows})")

        if wanted("second-declined"):
            ran += 1
            project = fresh_project()
            break_pair(project)
            write_settings(base, device, None, open_last=False)
            run = Launch(exe, [], None, {}, ["Project not opened"], 40.0,
                         second=(["--unattended"], common.fixture_wfs(project)))
            check(run.has("Project not opened: its system.xml and inputs.xml disagree"),
                  "second-declined: --unattended on the second launch is kept, the show is not opened")
            check(run.windows == 1, f"second-declined: no second window ({run.windows})")

        if wanted("late-once"):
            ran += 1
            project = fresh_project()
            write_settings(base, device, None, open_last=False)
            run = Launch(exe, [], common.fixture_wfs(project),
                         {"WFS_TEST_AUDIO_DEVICE_LATE": "1"}, ["did not open"], 40.0)
            check(run.count("did not open") == 1, "late-once: attended, one try")
            check(run.has("select one in the Audio Interface window"), "late-once: the operator is told where")
            check(not run.has("next try in"), "late-once: no further try is announced")

    finally:
        shutil.copy2(backup, SETTINGS)
        shutil.rmtree(WORK_ROOT, ignore_errors=True)
        print("[unattended] settings restored", flush=True)

    print(f"RESULT: {'ALL PASS' if failures == 0 and ran else 'FAIL'} ({ran} cases, {failures} failures)", flush=True)
    return common.EXIT_PASS if failures == 0 and ran else common.EXIT_MISMATCH


if __name__ == "__main__":
    raise SystemExit(main())
