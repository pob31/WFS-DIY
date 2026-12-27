"""ADM-OSC input (audit 2026-12-26, network-R5, and the app side of plugin-R3).

A show with an ADM-OSC target that receives on port 4001, beside the main port
8000. Right after it opens, with nothing edited:

  - a position sent to 4001 moves the input (the port used to stay closed until
    another Network field was edited);
  - ADM on the main port goes through the mapping of the input it names, a 40 m
    polar one here: what an ADM Track in a DAW sends;
  - OSCQuery reports each input's position in the units of its mapping
    (/wfs/input/<n>/admPosition), and nothing for an input without one.

Usage:
  python adm_osc_check.py [--exe path] [--keep-temp]

Exit codes: 0 pass, 1 fail, 3 app failed to start.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import re
import shutil
import time
import urllib.request
from pathlib import Path

import common

ADM_PORT = 4001


def patch(project: Path, show: str = "old") -> None:
    """`old`: ADM's front at the audience, as beta75 saved it. `new`: the mappings a new show gets."""
    network = project / "network.xml"
    text = network.read_text(encoding="utf-8")
    target = (f'<Target id="1" networkTSname="desk" networkTSdataMode="0" networkTSip="127.0.0.1" networkTSport="{ADM_PORT}" '
              'networkTSrxEnable="1" networkTStxEnable="0" networkTSProtocol="3" networkTSqlabPatch="1"/>\n    </Network>')
    text = text.replace("</Network>", target, 1)
    text = text.replace('admPolarDistMax="10.0"', 'admPolarDistMax="40.0"', 1)
    if show == "old":
        text = text.replace(' admFront="upstage"', "").replace('admCartAxisSwap="1" admCartSignFlip="0"', 'admCartAxisSwap="1" admCartSignFlip="1"')
    else:
        text = re.sub(r"\s*<ADMOSC.*</ADMOSC>", "", text, flags=re.DOTALL)
    network.write_text(text, encoding="utf-8")

    inputs = project / "inputs.xml"
    text = inputs.read_text(encoding="utf-8")
    text = text.replace('inputAdmMapping="-1"', 'inputAdmMapping="0"', 1)    # input 1: the first Cartesian mapping
    text = text.replace('inputAdmMapping="-1"', 'inputAdmMapping="4"', 1)    # input 2: the first polar one
    inputs.write_text(text, encoding="utf-8")


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("--exe", default=None)
    p.add_argument("--keep-temp", action="store_true")
    args = p.parse_args()
    exe = common.find_exe(args.exe)
    root = Path(os.environ.get("TEMP", ".")) / "wfs-control-replay" / "adm_osc"
    settings = Path(os.environ["APPDATA"]) / "WFS-DIY" / "WFS-DIY.settings"
    saved = settings.read_bytes() if settings.exists() else None
    failures: list[str] = []

    def check(what: str, got: object, ok: bool) -> None:
        print(f"[adm] {'PASS' if ok else 'FAIL'}  {what}" + ("" if ok else f": got {got}"))
        if not ok:
            failures.append(what)

    def position(channel: int) -> list[float]:
        return [round(float(common.oscquery_get(f"/wfs/input/{channel}/position{a}")[0]), 3) for a in "XYZ"]

    def adm(channel: int) -> list | None:
        with urllib.request.urlopen(f"http://127.0.0.1:{common.OSCQUERY_HTTP_PORT}/wfs/input", timeout=5.0) as reply:
            tree = json.loads(reply.read().decode("utf-8"))
        node = tree["CONTENTS"][str(channel)]["CONTENTS"].get("admPosition")
        return node["VALUE"] if node else None

    def near(got: list, want: list) -> bool:
        return len(got) == len(want) and all(abs(g - w) < 0.01 for g, w in zip(got, want))

    project = common.copy_fixture_to_temp(root)
    patch(project)
    common.kill_stale_instances()
    try:
        app = common.App(exe, common.fixture_wfs(project), ai_enabled=True)
        try:
            app.wait_for_oscquery()
            time.sleep(1.5)

            desk = common.OSCSender(port=ADM_PORT, delay=0.1)
            desk.send("/adm/obj/1/xyz", [("f", 0.5), ("f", -0.3), ("f", 0.2)])
            desk.close()
            time.sleep(0.4)
            check(f"port {ADM_PORT} is open once the show is", position(1), near(position(1), [5.0, 3.0, 2.0]))

            # 0 degrees faces the audience and positive turns to stage left (+X)
            daw = common.OSCSender(delay=0.1)
            daw.send("/adm/obj/2/aed", [("f", -90.0), ("f", 0.0), ("f", 0.125)])
            daw.close()
            time.sleep(0.4)
            check("ADM on the main port uses the input's 40 m mapping", position(2), near(position(2), [-5.0, 0.0, 0.0]))

            # Azimuth, elevation and distance one message at a time land where all
            # three together do, also from the centre, which has no direction,
            # and from the edge of the stage, which holds what lies past it.
            move = common.OSCSender(delay=0.05)
            for target in ((20.0, 0.0, 0.1), (-150.0, 10.0, 0.2)):
                move.send("/adm/obj/2/aed", [("f", v) for v in target])
                time.sleep(0.3)
                want = position(2)
                for start in ((0.0, 0.0, 0.0), (10.0, 0.0, 0.0)):
                    for axis, metres in zip("XYZ", start):
                        move.send(f"/wfs/input/position{axis}", [("i", 2), ("f", metres)])
                    time.sleep(0.3)
                    for name, v in zip(("azim", "elev", "dist"), target):
                        move.send(f"/adm/obj/2/{name}", [("f", v)])
                    time.sleep(0.3)
                    check(f"{target} axis by axis from {start} lands on {want}", position(2), near(position(2), want))
            move.send("/adm/obj/2/aed", [("f", -90.0), ("f", 0.0), ("f", 0.125)])
            move.close()
            time.sleep(0.3)

            value = adm(1) or [None]
            check("OSCQuery has input 1 as xyz", value, value[0] == "xyz" and near(value[1:], [0.5, -0.3, 0.2]))
            value = adm(2) or [None]
            check("...and input 2 as aed", value, value[0] == "aed" and near(value[1:], [-90.0, 0.0, 0.125]))
            check("...and nothing for input 3, which has no mapping", adm(3), adm(3) is None)

            app.wait_for_mcp()
            app.tool_confirmed("session_save", {})
        finally:
            app.close()

        # Saved, the old show says that the front is upstage, and is not turned again
        text = (project / "network.xml").read_text(encoding="utf-8")
        check("the saved show says where the front is", text.count("admFront"), text.count('admFront="upstage"') == 1)
        check("its polar mappings are turned by half a circle", re.findall('admPolarAzimuthOffset="[^"]*"', text),
              len(re.findall(r'admPolarAzimuthOffset="180(\.0)?"', text)) == 4)

        def front_left(what: str, project: Path, sign: int) -> None:
            """Front left as /xyz and as /aed; `sign` is that of X in the second and of Y in both."""
            app = common.App(exe, common.fixture_wfs(project), ai_enabled=False)
            try:
                app.wait_for_oscquery()
                time.sleep(1.5)
                osc = common.OSCSender(delay=0.1)
                for channel in (1, 2):      # the audience is past the edge of this stage
                    osc.send("/wfs/input/constraintY", [("i", channel), ("i", 0)])
                osc.send("/adm/obj/1/xyz", [("f", -0.2), ("f", 0.2), ("f", 0.0)])
                osc.send("/adm/obj/2/aed", [("f", 45.0), ("f", 0.0), ("f", 0.1)])
                osc.close()
                time.sleep(0.4)
                check(f"{what}: front left as xyz", position(1), near(position(1), [-2.0, 2.0 * sign, 0.0]))
                got = position(2)
                check(f"{what}: front left as aed", got, abs(got[0]) > 0.5 and near(got, [-sign * abs(got[0]), sign * abs(got[0]), 0.0]))
            finally:
                app.close()

        front_left("the old show, saved and opened again", project, -1)
        shutil.rmtree(root, ignore_errors=True)
        project = common.copy_fixture_to_temp(root)
        patch(project, "new")
        front_left("a new show", project, 1)
    finally:
        if saved is not None:
            settings.write_bytes(saved)
        if not args.keep_temp:
            shutil.rmtree(root, ignore_errors=True)

    print("[adm] ALL PASS" if not failures else f"[adm] {len(failures)} FAILED")
    return common.EXIT_PASS if not failures else common.EXIT_MISMATCH


if __name__ == "__main__":
    raise SystemExit(main())
