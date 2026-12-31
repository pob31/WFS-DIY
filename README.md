# WFS-DIY

A Wave Field Synthesis WFS DIY project built with JUCE framework.

## Project Overview

This project is based on the Cycling74's Max8 Prototype found at https://wfs-diy.net

## Companion projects and documentation

- **[DAW Plugin Suite](Plugin/README.md)** — VST3 / AU / Standalone plugins (Master + 5 Track variants: Cartesian / Cylindrical / Spherical / ADM Cartesian / ADM Polar) that drive a running WFS-DIY session from any major DAW. Built from `Plugin/` as a standalone CMake subproject.
- **Android Remote** — companion Android app (WFS Control 2) for touch-based control over OSC. Lives in its own repo: <https://github.com/pob31/WFS-DIY-Android-Remote>.
- **[Documentation/](Documentation/)** — reference material: `CLAUDE.md` (architecture / conventions), `change_log.md` (what changed in each release), the `WFS-UI_*.csv` per-tab parameter inventories, `WFS-UI_arrayWizard.md` (array-wizard preset catalog and geometry formulas), `WFS-UI_plugins.md` (plugin setup guide for OSC / OSCQuery / ADM-OSC), the `MCP/` specs for the MCP server, and the code audits (`WFS-DIY-audit_20260928.md`, `WFS-DIY-reaudit_20260929.md`).

## Features

- **Wave Field Synthesis** of mono and stereo inputs over loudspeaker arrays, with an array wizard for common layouts.
- **Reverb channels** (FDN, SDN, IR) placed in the room and fed from each input's position.
- **Effect channels**: up to 32 chains of eleven modules (EQ, dynamics, distortion, bitcrusher, chorus/flanger, tremolo, phaser, multitap delay, and a reverb with FDN, plate, hall and shimmer models), each returning to the stage as a WFS source.
- **Movement**: clusters, LFOs, AutomOtion trajectories, gradient maps, and position tracking over OSC, PSN, RTTrP and MQTT.
- **Binaural monitoring** on headphones: HRTF rendering from SOFA sets, with head tracking from a webcam or a USB IMU tracker.
- **Snapshots** with a per-parameter scope, recalled by MIDI notes, OSC, or QLab cues the app writes itself.
- **Control**: OSC, OSCQuery and ADM-OSC; the Android remote; DAW plugins (VST3 / AU); Stream Deck, 3Dconnexion SpaceMouse and multitouch screens; an MCP server for AI assistants.
- **GPU acceleration** for the WFS renderers and the reverbs: CUDA, HIP and Metal.
- **Nine interface languages**: English, French, German, Spanish, Italian, Portuguese, Japanese, Korean and Chinese.
- Windows, macOS and Linux.

## Building the Project

### Prerequisites

**Windows:**
1. Install [Git for Windows](https://git-scm.com/download/win)
2. Install [Visual Studio 2026 Community](https://visualstudio.microsoft.com/) (free) — during install, select the **"Desktop development with C++"** workload. The checked-in projects target the v145 toolset (the `Builds/VisualStudio2022` folder name is just the Projucer exporter label; older VS versions can still build with `msbuild -p:PlatformToolset=v143`).

**macOS:**
1. Install [Xcode](https://apps.apple.com/app/xcode/id497799835) from the App Store (free)
2. Git is included with Xcode. If you need it before opening Xcode, run: `xcode-select --install`

**Linux:**
- GCC or Clang with development tools

### Step-by-step build

**1. Clone the repository**

Open a terminal and run:

```bash
git clone --recurse-submodules https://github.com/pob31/WFS-DIY.git
```

Then bootstrap the checkout — this initialises the submodules:

```bash
cd WFS-DIY
./tools/setup.sh
```

> **Important:** Run `./tools/setup.sh` after cloning. It initialises the submodules (JUCE, etc. — without them the build fails). It's idempotent — safe to re-run any time you re-init a submodule. If you cloned without `--recurse-submodules`, `setup.sh` fixes that too.

**2. Open the project and build**

**Windows:**
1. Open `Builds/VisualStudio2022/WFS-DIY.sln` in Visual Studio
2. In the toolbar, set the platform to **x64** (not x86)
3. Select **Debug** or **Release** configuration
4. Build > Build Solution (or press Ctrl+Shift+B)
5. Debug > Start Debugging (or press F5) to run

**macOS:**
1. Apply the macOS JUCE patch (needed for USB touch panels; run it again after every JUCE submodule update):
   ```bash
   tools/apply-macos-juce-patches.sh
   ```
2. Open `Builds/MacOSX/WFS-DIY.xcodeproj` in Xcode
3. Select the **WFS-DIY** target and **My Mac** as destination
4. Product > Build (or press Cmd+B)
5. Product > Run (or press Cmd+R) to run
6. macOS will ask for microphone permission on first run — click Allow (required for audio input)

**Linux:**
1. Install build deps (Debian / Ubuntu):
   ```bash
   sudo apt install build-essential pkg-config libasound2-dev libfreetype6-dev \
       libfontconfig1-dev libgl1-mesa-dev libcurl4-openssl-dev libgtk-3-dev \
       libwebkit2gtk-4.1-dev libudev-dev libxi-dev libjack-jackd2-dev
   ```
   (`libxi-dev` provides the XInput2 headers for JUCE 9's native Linux multitouch.)
2. Build:
   ```bash
   cd Builds/LinuxMakefile && make CONFIG=Release -j$(nproc)
   ```
   The binary lands at `Builds/LinuxMakefile/build/WFS-DIY`. Run it from there: it finds its language files and MCP resources in the repository.
3. **HID controller setup (one-time, optional):** to use Stream Deck or 3Dconnexion SpaceMouse without root, install the bundled udev rules:
   ```bash
   sudo rm -f /etc/udev/rules.d/50-wfs-diy.rules   # remove older filename if present
   sudo cp assets/linux/70-wfs-diy.rules /etc/udev/rules.d/
   sudo udevadm control --reload-rules
   sudo udevadm trigger
   ```
   Then unplug and replug the device. The rules grant access via `uaccess` (active session) and the `plugdev` group fallback.
4. **Touchscreens:** multitouch works out of the box on X11 — JUCE 9 reads it natively via XInput2, no root access, udev rules, or in-app setup needed. On multi-display rigs, map each touchscreen to its display at the OS level: `xinput map-to-output "<device name>" <output>` (e.g. `HDMI-1`); most desktop environments do this automatically for a single touchscreen.

**Linux release tarball:**
Do a clean Release build, then package the app for distribution:
```bash
cd Builds/LinuxMakefile && make clean && make CONFIG=Release -j$(nproc) && cd ../..
tools/linux/build-app-tarball.sh
```
Produces `Builds/LinuxMakefile/release/WFS-DIY-Linux-x86_64-<version>.tar.gz` containing the binary, runtime data, udev rules, and `install.sh` / `uninstall.sh` scripts that support both per-user (`~/.local`) and system (`/opt/wfs-diy`) installs.

### GPU acceleration

Both WFS renderers and all three reverb algorithms (FDN, SDN, IR) can run on the
GPU on every platform: **CUDA** (NVIDIA) and **HIP** (AMD) on Windows/Linux via
runtime-loaded plugin libraries — the app itself links no GPU runtime and falls
back to the CPU cleanly when no device or driver is present — and **Metal**
in-process on macOS (no third-party SDK). Kernels are compiled at runtime
(NVRTC / hipRTC / Metal), and release installers bundle those compiler runtimes,
so NVIDIA users only need their GPU driver. AMD on Windows also needs AMD's HIP
SDK (ROCm 7.x) installed; on Linux, AMD needs the archive whose name ends in
`-rocm`, when a release has one. Devices are selected per engine
in System Config. The CPU path remains the reference implementation and every
GPU path is gated bit-exact against committed render baselines. The effect
channels always run on the CPU.

Building the GPU plugins locally needs the vendor toolkit (CUDA Toolkit for
`wfs_cuda`, AMD HIP SDK / ROCm for `wfs_hip`) — see
`tools/windows/build-gpu-plugins.ps1` / `tools/linux/build-gpu-plugins.sh`.
Release installers deliberately ship the CUDA **12.9** runtime so pre-Turing
NVIDIA GPUs (GTX 9xx/10xx) keep acceleration; developing against newer toolkits
(13.x) works fine.

## Running the Application

### Windows
- **Required**: the Microsoft Visual C++ runtime (x64). The installers of the app and of the DAW plugins bring it and install it when it is missing or too old; for a build of your own, or files copied by hand, it is [on Microsoft's site](https://aka.ms/vs/18/release/vc_redist.x64.exe)
- **Recommended**: ASIO drivers for your audio interface (WASAPI is available as fallback)
- **Video calls**: to show WFS-DIY in Zoom or a similar app, share the whole screen, or set **System Config > UI > Screen Rendering** to **Compatible** before sharing only the WFS-DIY window. Compatible draws on the CPU so that single-window capture sees every change; switch it back to Accelerated for shows (it always starts on Accelerated)

### macOS
- No additional runtime dependencies — all required frameworks ship with macOS 12+
- The official releases (a `.dmg` for the app, a `.pkg` for the DAW plugins) are codesigned with Developer ID and notarized, so Gatekeeper opens them without any warning
- Grant microphone permission when prompted (required for audio input)

### Starting with nobody at the screen
For a computer that has to come up by itself: a backup machine behind a KVM switch, a rig that powers on with the venue.

- **Open the last show at launch.** Start the app with `--open-last`, or set `openLastShowAtLaunch` to `1` in the settings file, and every launch does it. The settings file is `WFS-DIY.settings`, in `%APPDATA%\WFS-DIY` on Windows, `~/Library/WFS-DIY` on macOS and `~/.config/WFS-DIY` on Linux; edit it while the app is closed. A show named on the command line is opened instead, as before.
- **`--unattended`** says that nobody is there to answer. No question is left waiting on the screen: if the show's files disagree about the channel list, the show stays closed and the session log says why (open it from System Config to choose what to do). If the saved audio device is not there yet, it is tried again six times over about three minutes, for an interface or a driver that comes up after the login; so is the show, when its folder is on a disk or a share that mounts late. Opening the last show by itself counts as unattended.
- Options go before or after the show: `WFS-DIY.exe --unattended "D:\Shows\Hall\Hall.wfs"`.
- A launch while the app is running hands its show to the app that is running. With `--unattended` it asks nothing there either, and a show that is playing is never replaced.
- **Processing does not start by itself.** A show never opens making sound.
- **Start at login:**
  - Windows: a shortcut in the Startup folder (`Win+R`, `shell:startup`) whose target is `"C:\Program Files\WFS-DIY\WFS-DIY.exe" --open-last`.
  - macOS: add the app in System Settings > General > Login Items, with `openLastShowAtLaunch` set in the settings file (a login item takes no options).
  - Linux: an autostart entry (`~/.config/autostart/wfs-diy.desktop`) with `Exec=/path/to/WFS-DIY --open-last`.

## AI Control (MCP Server)

WFS-DIY embeds a [Model Context Protocol](https://modelcontextprotocol.io/) (MCP) server so an AI assistant — Claude Desktop, Claude Code, ChatGPT with custom connectors, Cursor, or any MCP-capable client — can read and write the live session: move sources, rename channels, edit arrays, recall snapshots, run guided workflows over the full parameter surface.

The server is enabled by default. It starts automatically with the application and listens on **`http://127.0.0.1:7400/mcp`** (Streamable HTTP transport) bound to loopback only. There is no port fallback: if 7400 is already taken — most often a second copy of WFS-DIY — the MCP server does not start, the **MCP URL** button in the Network tab reads "stopped", and the reason is logged to the Network Log window.

It speaks MCP revisions **2025-06-18** (the default), 2025-03-26 and 2024-11-05, answering with whichever one your client asks for when it is one of those. Clients written against any of the three connect without configuration.

### Operator controls (Network tab, "AI / MCP Server" row)

- **AI: ON / OFF** — master switch. When OFF every AI tool call is refused.
- **AI critical actions: blocked / ALLOWED** — destructive actions (delete snapshots, reset DSP, change channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.
- **MCP URL button** — copies the live endpoint URL to the clipboard.
- **Open AI History** — scrollable timeline of every recent AI change, with per-row undo / redo. `Cmd/Ctrl + Alt + Z` and `Cmd/Ctrl + Alt + Y` undo / redo AI changes without affecting your manual edits (plain `Ctrl+Z` still works as usual on user actions).
- **Help "?" → Copy Config** — copies a ready-to-paste JSON snippet that always matches the live URL.

### Adding the server to your AI assistant

#### Claude Desktop (macOS / Windows)

1. Start WFS-DIY and confirm the **MCP URL** button shows a `http://...` URL (not "stopped").
2. In the Network tab, open the **AI / MCP Server** help card and click **Copy Config**. You'll get a snippet like:
   ```json
   {
     "mcpServers": {
       "wfs-diy": {
         "url": "http://127.0.0.1:7400/mcp"
       }
     }
   }
   ```
3. In Claude Desktop: **Settings → Developer → Edit Config**. This opens `claude_desktop_config.json`.
4. Paste the snippet. If you already have an `mcpServers` block, merge the `"wfs-diy"` entry into it rather than duplicating the parent key.
5. Save and restart Claude Desktop. The server appears as **wfs-diy** in the tools menu.

#### Claude Code (CLI)

With WFS-DIY running, copy the URL shown by the Network tab's **MCP URL** button, then run:
```bash
claude mcp add wfs-diy http://127.0.0.1:7400/mcp -t http
```
Verify with `claude mcp list` and ask Claude to "list inputs" to confirm the connection.

#### Other MCP-capable clients (ChatGPT custom connectors, Cursor, Continue, etc.)

Any client that supports the **Streamable HTTP** MCP transport can connect to the same endpoint. Configure a new server with:

- **Transport:** Streamable HTTP (a single endpoint, not the legacy HTTP+SSE pair)
- **URL:** the value of the MCP URL button (default `http://127.0.0.1:7400/mcp`)
- **Authentication:** none (see *Who can connect* below)

Refer to your client's MCP configuration documentation for the exact UI path.

### Who can connect

The server binds to loopback (`127.0.0.1`), so only software running on the same computer as WFS-DIY can reach it, and there is no authentication. A web page open in a browser on that computer can reach the port too, so the server refuses what only a page sends:

- a request addressed to a host name other than `127.0.0.1`, `localhost` or `[::1]` (DNS rebinding);
- a request with an `Origin` header from anything but a loopback address (every cross-origin request a page makes carries one);
- a POST whose `Content-Type` is not `application/json` (a page can send text or form data without asking the server first, but not JSON).

MCP clients send none of these, so they need no extra configuration. An AI client on another machine cannot connect: there is no setting that binds the server to a network interface. An SSH tunnel to port 7400 does work, as the port in the `Host` header is not checked.

### Troubleshooting

- **MCP URL button shows "stopped".** The server failed to bind and there is no automatic fallback. Open the Network Log window for the reason — nearly always another process holding port 7400, usually a second copy of WFS-DIY. Close whatever owns the port and restart the application.
- **AI assistant reports "tool call refused".** Check the **AI: ON / OFF** toggle and the **AI critical actions** gate. Tier-3 (destructive) tools require both to be permissive.
- **The client gets HTTP 403 or 415.** It sent something only a web page sends (see *Who can connect*): a non-loopback host name, a browser `Origin`, or a body that is not `application/json`. The Network Log window names which.
- **AI looks out of sync after you moved a fader by hand.** Expected. Manual edits take precedence; the AI is notified and re-reads state before its next action.

## Development

This project uses Git for version control and is designed for cross-platform development. Make sure to:

- Test changes on multiple platforms when possible
- Keep build files synchronized across platforms
- Follow JUCE coding conventions

## Contributing

When contributing to this project:

1. Make sure your changes compile on your target platform
2. Test functionality before committing
3. Update documentation as needed
4. Follow the existing code style

## License

This project is licensed under the GNU General Public License v3.0 (GPL-3.0).

Copyright (c) 2026 Pierre-Olivier Boulant

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.

### GPL v3 Key Principles

- **Freedom to use**: You can run the software for any purpose
- **Freedom to study**: You can examine and modify the source code
- **Freedom to distribute**: You can share copies of the software
- **Freedom to distribute modifications**: You can share your modified versions

**Important**: Any derivative works must also be licensed under GPL v3, ensuring the software remains free and open source.
