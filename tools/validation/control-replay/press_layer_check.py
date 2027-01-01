"""The press layer: what is pressed is dimmed and boxed.

The app is launched once on a temp copy of the golden fixture with
WFS_TEST_PRESS_LAYER=<folder>. On every main tab it presses one control of each
kind with a touch injected inside the app (the mouse is never moved), renders
the window around it to a PNG while the press lasts, and writes what was boxed
to the session log. This driver reads the log. The app's window stays on top
of the others for the minute the run lasts: JUCE gives a press only to the
window that is on top where it lands.

Behind a locked screen JUCE gives a press to no window at all. The app then
hands the layer the component under the finger itself: every check below still
runs, but the way through JUCE's mouse sources is not exercised, and the run
says so (and the pressed controls are not drawn pressed in the pictures).

What must hold:

  heard      every injected press was heard by the layer
  buttons    a press on a button boxes that button
  parts      a press on a part of a widget (the label inside a combo box)
             boxes the whole widget
  text       a label that only shows text takes no box
  typing     a label that is typed in keeps its box while its field is open
  wheel      the wheel over a slider or a dial boxes it; over a button, a combo
             box, the joystick or the Z slider (which it does not change), no
  linked     the joystick of the input shown boxes the X and Y fields of its
             position with it, the Z slider the Z field; a press on the input's
             marker on the Map boxes X and Y (not run behind a locked screen:
             the Map must be given the press itself); a band held on the
             outputs' EQ graph boxes its frequency slider and gain dial, the
             wheel over the graph its Q dial
  seat       what the other computer of a pair holds: a control's place is
             found again from its own words; held there, it is boxed here and
             a press on it lands on the layer and makes no box of this
             computer's; let go there, a press reaches the control again
  surfaces   nothing larger than 8 % of the window is ever boxed (the Map,
             the EQ curves and the patch matrix are surfaces, not controls)
  pictures   one PNG per press
  gone       once nothing is pressed the layer is hidden again

The pictures stay in %TEMP%/wfs-control-replay/press-layer/pictures for a look
by eye. Launch through a neutral audio device, as for the other drivers.

Usage:
  python press_layer_check.py --exe path
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import sys
import time
from pathlib import Path

import common

APPDATA = Path(os.environ["APPDATA"]) / "WFS-DIY"
LOG_DIR = APPDATA / "logs"
WORK_ROOT = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "press-layer"

LINE = re.compile(r"PRESS-LAYER (t(\d+)-(\d+)-(.+?)) at (\d+) (\d+) (\d+) (\d+): "
                  r"landed on (.+?), boxed (.+?)(?: (\d+) (\d+) (\d+) (\d+))?\s*$")


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    args = p.parse_args()
    exe = common.find_exe(args.exe)

    common.kill_stale_instances()
    project = common.copy_fixture_to_temp(WORK_ROOT / "show")
    pictures = WORK_ROOT / "pictures"
    shutil.rmtree(pictures, ignore_errors=True)

    logs_before = set(LOG_DIR.glob("WFS-DIY_*.log"))
    os.environ["WFS_TEST_PRESS_LAYER"] = str(pictures)
    app = common.App(exe, common.fixture_wfs(project))
    os.environ.pop("WFS_TEST_PRESS_LAYER", None)

    text = ""
    deadline = time.monotonic() + 600.0     # a Debug build on a screen without a graphics card takes over four minutes, and misses what lasts a second: take a Release build there
    try:
        while time.monotonic() < deadline and app.alive():
            fresh = [f for f in LOG_DIR.glob("WFS-DIY_*.log") if f not in logs_before]
            if fresh:
                log = min(fresh, key=lambda f: f.stat().st_ctime)
                text = log.read_text(encoding="utf-8", errors="replace")
                if "PRESS-LAYER done" in text:
                    break
            time.sleep(1.0)
    finally:
        if not app.close():
            print("the app did not close by itself")

    failures: list[str] = []
    checks = 0

    def check(ok: bool, what: str) -> None:
        nonlocal checks
        checks += 1
        print(("  ok    " if ok else "  FAIL  ") + what)
        if not ok:
            failures.append(what)

    window = re.search(r"PRESS-LAYER window (\d+) (\d+), presses (injected|handed)", text)
    done = re.search(r"PRESS-LAYER done, (\d+) presses seen, layer (\w+)", text)
    presses = [m for m in (LINE.search(line) for line in text.splitlines()) if m]
    typing = re.findall(r"PRESS-LAYER (\S.*?) typing: field (\w+), layer (\w+)", text)
    tabs = re.findall(r"PRESS-LAYER tab (\d+) (.*?): (\d+) kinds", text)

    check(window is not None and done is not None, "the run reached its end")
    if window is None or done is None:
        print(text[-3000:])
        return 1

    whole = int(window.group(1)) * int(window.group(2))
    injected = window.group(3) == "injected"
    print("  presses injected as touches" if injected
          else "  SCREEN LOCKED: presses handed to the layer, JUCE's mouse sources not exercised")
    for tab, name, kinds in tabs:
        print(f"  tab {tab} {name}: {kinds} kinds")
    for m in presses:
        box = f" {m.group(13)}x{m.group(14)}" if m.group(11) else ""
        print(f"    {m.group(1)}: landed on {m.group(9)}, boxed {m.group(10)}{box}")

    # heard: every press made a line that names what it landed on
    unheard = [m.group(1) for m in presses if m.group(9) == "-"]
    check(len(presses) >= 20 and not unheard, f"heard: {len(presses)} presses, all heard {unheard or ''}")
    check(int(done.group(1)) >= len(presses), "heard: the layer counted as many presses as were made")

    def boxed(m) -> bool:
        return m.group(10) not in ("nothing", "-")

    buttons = [m for m in presses if "Button" in m.group(4) and m.group(9) == m.group(4)]
    check(bool(buttons) and all(m.group(10) == m.group(4) for m in buttons),
          f"buttons: {len(buttons)} kinds of button pressed, each boxed")

    parts = [m for m in presses if boxed(m) and m.group(9) != m.group(10)]
    check(bool(parts), f"parts: {len(parts)} presses on a part boxed the whole widget "
                       f"({', '.join(sorted({m.group(9) + ' -> ' + m.group(10) for m in parts}))})")

    plain = [m for m in presses if m.group(4).endswith("(text)") and "Label" in m.group(9)]
    check(bool(plain) and not any(boxed(m) for m in plain), f"text: {len(plain)} plain labels pressed, none boxed")

    check(bool(typing) and all(field == "open" and layer == "showing" for _, field, layer in typing),
          f"typing: {len(typing)} typed-in labels, field open and still boxed")

    # wheel: by the kind of what the press landed on (a target under something else says nothing)
    wheel = dict(re.findall(r"PRESS-LAYER (t\d+-\d+-.+?) wheel: boxed (.+?) \(over .*?\)\s*$", text, flags=re.M))
    reached = [m for m in presses if m.group(9) == m.group(4) and m.group(1) in wheel]
    turns = [m for m in reached if re.search(r"Wfs\w*(Slider|Dial)", m.group(4))
             and "AutoCenter" not in m.group(4) and "LFO" not in m.group(4)]
    still = [m for m in reached if m not in turns]
    wrong = [m.group(1) for m in turns if wheel[m.group(1)] != m.group(4)]
    check(len(turns) >= 8 and not wrong, f"wheel: {len(turns)} sliders and dials boxed by the wheel {wrong or ''}")
    wrong = [m.group(1) + " -> " + wheel[m.group(1)] for m in still if wheel[m.group(1)] != "nothing"]
    check(len(still) >= 20 and not wrong, f"wheel: {len(still)} other controls not boxed by it {wrong or ''}")

    linked = dict(re.findall(r"PRESS-LAYER linked (\w+): (.+?)\s*$", text, flags=re.M))
    check(linked.get("joystick") == "X 1 Y 1 Z 0 offset 0", f"linked: the joystick boxes X and Y ({linked.get('joystick')})")
    check(linked.get("z") == "X 0 Y 0 Z 1 offset 0", f"linked: the Z slider boxes Z ({linked.get('z')})")
    check(linked.get("eq") == "freq 1 gain 1 q 0", f"linked: a band held on the EQ graph boxes its frequency and gain ({linked.get('eq')})")
    check(linked.get("eqwheel") == "freq 0 gain 0 q 1", f"linked: the wheel over the EQ graph boxes the band's Q ({linked.get('eqwheel')})")
    if injected:
        check(linked.get("map") == "X 1 Y 1 Z 0 offset 0", f"linked: a marker held on the Map boxes X and Y ({linked.get('map')})")
    else:
        print("  ----  linked: the Map not run (" + str(linked.get("map")) + ")")

    seat = re.search(r"PRESS-LAYER seat place (\S+) found (\d)", text)
    held = re.search(r"PRESS-LAYER seat held: (\d+) boxed for the other, a press on one landed on (\S+), own boxes (\d+)", text)
    free = re.search(r"PRESS-LAYER seat let go: a press lands on (\S+), own boxes (\d+)", text)
    check(seat is not None and seat.group(2) == "1" and seat.group(1).startswith("T"),
          f"seat: the joystick's place is found again from its words ({seat.group(1) if seat else None})")
    order = re.search(r"PRESS-LAYER seat order: with another child brought to the front, the same place (\d), found (\d)", text)
    check(order is not None and order.group(1) == "1" and order.group(2) == "1",
          "seat: a child of the tab brought to the front (a help card opening) does not move the joystick's place")
    check(held is not None and held.group(1) == "2" and "PressLayer" in held.group(2) and held.group(3) == "0",
          f"seat: held at the other computer, two are boxed here and a press on one goes to the layer ({held.group(0)[18:] if held else None})")
    check(free is not None and "Joystick" in free.group(1) and int(free.group(2)) >= 1,
          f"seat: let go there, a press reaches the control again ({free.group(0)[12:] if free else None})")

    large = [m.group(1) for m in presses if m.group(11) and int(m.group(13)) * int(m.group(14)) > 0.08 * whole]
    check(not large, f"surfaces: nothing large boxed {large or ''}")
    unboxed = sorted({m.group(4) for m in presses if not boxed(m)})
    print("    not boxed: " + ", ".join(unboxed))

    made = len(list(pictures.glob("*.png"))) if pictures.exists() else 0
    check(made >= len(presses), f"pictures: {made} PNG for {len(presses)} presses in {pictures}")
    check(done.group(2) == "hidden", "gone: the layer is hidden once nothing is pressed")

    print(f"\n{checks - len(failures)} of {checks} checks pass"
          + ("" if injected else " (screen locked: run again unlocked for the way through the mouse sources)"))
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
