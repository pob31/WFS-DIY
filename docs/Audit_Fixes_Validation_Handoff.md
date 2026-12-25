# Validation handoff: audit fixes, before merging and releasing

For a Claude Code session on the Windows dev machine, with a Mac attached.
Written 2026-12-25 by the cloud session that made the fixes. It was all
tested on Linux only (section 5): nothing has run on Windows, macOS, a real GPU,
in a DAW or with a real controller. CI only builds on Windows and macOS.

- App: [pob31/WFS-DIY#28](https://github.com/pob31/WFS-DIY/pull/28), branch `claude/epic-tesla-bzcaiz`
- spatcore: [pob31/spatcore#41](https://github.com/pob31/spatcore/pull/41) is merged. One later commit,
  the realtime priority fallback, is on spatcore's branch `claude/epic-tesla-bzcaiz`
  and **not on its main yet**. The app branch pins it.
- What was fixed, and why: `Documentation/WFS-DIY-audit_20261225.md`, sections 1
  (Status) and 7. User-visible list: `Documentation/change_log.md`, Unreleased.

## Ground rules

- Work on a **copy** of any real show folder. Several tests load, save and
  restore projects.
- The control-replay drivers start by closing any running WFS-DIY.
- Ask the user before anything that makes sound on a connected PA, disables a
  device, or installs a plugin for all users.
- Report a failure with its output. Do not `--update` a baseline or a golden to
  make it pass, except the ones named below.
- Do not merge, tag or release without the user.

## 1. Get the code

```powershell
git fetch origin
git switch claude/epic-tesla-bzcaiz
git pull
git submodule sync --recursive
git submodule update --init --recursive
git submodule status
```

`git submodule status` must show no `+` or `-` in front of a line.

## 2. Windows, automatic

Build the app (Developer PowerShell; Release is what the user will ship, Debug
turns on JUCE's assertions; do both):

```powershell
msbuild Builds\VisualStudio2022\WFS-DIY.sln -p:Configuration=Debug -p:Platform=x64 -m
```

```powershell
msbuild Builds\VisualStudio2022\WFS-DIY.sln -p:Configuration=Release -p:Platform=x64 -m
```

### 2.1 spatcore tests

```powershell
cmake -S spatcore/tests/standalone -B build/spatcore-win -G "Visual Studio 18 2026"
```

```powershell
cmake --build build/spatcore-win --config Release --target spatcore-tests
```

Run the `spatcore-tests.exe` it made, from the repository root. Expected:
`spatcore-tests: all tests passed`. `testRenderersPlayAtSmallBlocks` runs in
real time, so do not load the machine meanwhile.

### 2.2 Plugin test

```powershell
cmake -S Plugin -B build/plugins-win -G "Visual Studio 18 2026" -A x64
```

```powershell
cmake --build build/plugins-win --config Debug --target WFSPluginLinkTest
```

Run `build\plugins-win\WFSPluginLinkTest_artefacts\Debug\WFSPluginLinkTest.exe`.
Expected: `All passed`. It uses ports 45641 to 45643 on this machine; if every
check fails, look at the firewall first. A leaked `DynamicLibrary` at exit is
the plugins' bridge loader and is known.

### 2.3 Control replay

From `tools\validation\control-replay`, one at a time (they share ports). Each
takes `--exe <path>`; without it they use the build they find.

| Driver | Expected |
|---|---|
| `osc_replay.py` | 0 |
| `osc_routing_check.py` | 0 (new) |
| `oscquery_echo_check.py` | 0 |
| `tracking_check.py` | 0 |
| `remote_tablet_mock.py` | 0 |
| `session_roundtrip.py` | 0 |
| `fade_ramp_check.py` | 0 |
| `network_threads_check.py` | 0 |
| `mcp_coverage_check.py` | 0 |
| `mcp_replay.py` | 0. On Linux it differed **only** by the temp path in the golden, so any difference here is a finding |
| `midi_snapshot_check.py` | 0. **Never run on these changes** (Windows only) |

### 2.4 Self-tests

```powershell
python run_selftest.py --env WFS_TEST_VALUE_GATES
```

The same for `WFS_TEST_CHANNEL_LIST`, `WFS_TEST_MUTES_PERSIST`,
`WFS_TEST_ARRAY_ATTEN_PERSIST`, `WFS_TEST_LS_PERSIST`, `WFS_TEST_MAP_SHAPES` and
`WFS_TEST_STEREO_GEOMETRY`. The engine one starts processing on an audio device,
so ask first which to use:

```powershell
python run_selftest.py --env WFS_TEST_AUTOSTART_PROCESSING,WFS_TEST_ENGINE_RECONFIG --device "<type>|<name>"
```

Expected: `SELF-TEST RESULT: ALL PASS`.

### 2.5 Offline renders

Build as described at the top of `tools/validation/offline-render/CMakeLists.txt`,
then check against this machine's files in `tools/validation/offline-render/baselines`:

1. `--path cpu --check` on the CPU baseline: **every hash must match**.
2. `--path gpu --check` on the GPU baseline: every hash must match. The kernels
   did not change.
3. `--path effects --check`: exactly `effects/delay` and `effects/engine` differ,
   from the delay glide fix. If so, and only then, run it again with `--update`
   and commit the file.

The Mac has its own baselines (`mac-m4pro*.json`): same three steps there.

## 3. Mac, automatic

1. `tools/apply-macos-juce-patches.sh`, then build the app with Xcode or
   `xcodebuild` as in `.github/workflows/ci.yml`.
2. `spatcore-tests` as in 2.1 (`-G Xcode`), and once under ThreadSanitizer as in
   `docs/Metal_Validation.md` part A. The GPU pipeline, the reverb engine and
   both CPU renderers changed how they start their threads.
3. Plugin test as in 2.2, with `-G Ninja` or `-G Xcode`. Worth a ThreadSanitizer
   build too (`-DCMAKE_CXX_FLAGS=-fsanitize=thread`). On Linux it still reported
   races in the stand-in's own server, one inside asio when a connection closes
   as it opens, and lock-order warnings in the plugin bridge. Anything naming
   `OscQueryClient`, `MasterProcessor`, `RateLimiter` or `TrackProcessor` as the
   racing code is new.
4. Offline renders, section 2.5.
5. The control-replay drivers are written for Windows. Do not port them for
   this; run the self-tests by setting their variable to 1 in the app's
   environment and reading the session log.

## 4. By hand, with the user

### DAW plugins (Windows and macOS; the least tested part)

Install the plugins **and** use the app from this branch; a mixed pair is not
what will ship. One Master, two Tracks (one cylindrical or spherical, one ADM).

1. Open a saved project in WFS-DIY, **then** connect the Master. Each Track must
   show the app's values, not its own.
2. Touch one position control. The source must move on that axis only.
3. Recall a snapshot in the app. The Tracks follow. Reload the project: same.
4. Automate attenuation to -10 dB, let it play, set -40 dB in the app, play the
   same automation again: the app must go back to -10 dB.
5. Change a Track's Input ID while connected, also by scrolling quickly: no
   freeze, and the new input's values appear.
6. Disconnect, reconnect, and remove the Master from the project within a second
   of connecting, several times: no crash, no freeze.
7. Close the DAW project while connected.

Known and not a finding: cylindrical and spherical angles read mirrored against
the app's (network-N20).

### Audio

1. Save a show with each of the four algorithms, restart, reopen: each must come
   back with its own.
2. Output Buffer at 32 and 48 samples plays (it was silent).
3. Leave an effect delay alone for five minutes, change it: it glides over the
   Glide time.
4. GPU loss while processing. Only on a machine whose display does not depend on
   that GPU, and with the user's agreement: disable it in Device Manager. The
   app must go on with the CPU version within a moment and say so in the status
   bar and the session log. Enable it again afterwards.

### Controllers

1. Space Mouse on the Inputs tab moves that source only, not the last cluster.
   Unplug it while pushed: the source stops.
2. Stream Deck: the Map's Inputs button opens the Inputs tab on the selected
   channel.

### Show data

1. System Config: change three things, Ctrl+Z takes back one. Changing the
   output or reverb count can't be undone and clears the history; that is
   intended.
2. Open show A, then show B: no map shape, sampler set or network target of A
   remains.
3. Two real shows of the user's (copies): open, look, save, reopen. Look at the
   session log for refused values.

## 5. What has been tested (Linux)

Self-tests, drivers (except `midi_snapshot_check.py`), `spatcore-tests` in
Release as root and as an ordinary user and (before the
realtime fallback) under Address- and UndefinedBehaviorSanitizer, the plugin test plain and under ThreadSanitizer, a
plugin against the running app, offline CPU renders, GPU loss with a stand-in
plug-in that fails on command.

## 6. Then

1. Report to the user: a table of what passed, failed and was not run.
2. Fixes go on `claude/epic-tesla-bzcaiz`, spatcore first when it is concerned.
3. Merge spatcore's branch, then pin its main in the app
   (`tools\bump-spatcore.ps1`), then merge the app's pull request.
4. Release, when the user says so:
   - App: a version-bump commit like `4de2fa2` (changelog section, `.jucer`,
     `JuceHeader.h` and the generated projects). The tag must equal
     `versionString`, or `release.yml` stops.
   - Plugins: they changed too, so they need their own release. Three places to
     bump and the `plugins-v*` tag: see `Plugin/README.md`, CI and releases.
   - Say in both release notes that app and plugins should be updated together.
