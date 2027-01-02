# WFS DIY - Development Notes for Claude

## Project Overview
Wave Field Synthesis (WFS) audio application built with JUCE framework for real-time multi-channel audio processing with comprehensive OSC network control.

## Codebase Statistics

| Metric | Value |
|--------|-------|
| **Total Source Files** | 99 files (76 headers, 23 cpp) |
| **Total Lines of Code** | ~55,400 lines |
| **Git Commits** | 185 commits |
| **Development Started** | October 2025 |

### Code Distribution by Module

| Module | Files | Lines | Description |
|--------|-------|-------|-------------|
| GUI | 44 | 31,100 | Tabs, windows, custom components |
| DSP | 29 | 12,500 | Audio processing, calculations, reverb engine |
| Network | 20 | 6,300 | OSC, protocols, logging |
| Parameters | 6 | 5,900 | ValueTree state, file I/O |
| Core | 7 | 3,000 | MainComponent, WfsParameters |
| Helpers | 3 | 800 | Geometry calculations |

---

## Current Implementation Status (As of 2026-04-24)

### Overall Progress: ~85% Complete

The application has established a solid foundation with infrastructure and core UI:
- Complete parameter management system
- Professional GUI framework with tabbed interface
- Bidirectional OSC communication (OSC, Remote, PSN, RTTrP, ADM-OSC with 4+4 mappings, OSC Query for discovery)
- Project-based save/load system with snapshot scope editing
- Interactive multitouch Map view
- Complete Clusters management with per-cluster LFO and 16-slot preset bank
- Network Log window
- Color scheme system (3 themes: Default, OLED Black, Light)
- **DSP Calculation Layer** (delay/level/HF matrices from geometry)
- **Input Visualisation** (real-time DSP matrix display)
- **Live Source Tamer** (per-speaker gain reduction for feedback prevention)
- **Floor Reflections** (simulated floor bounce with filtering and diffusion)
- **Audio Interface & Patching Window** (input/output patch matrices with test signal generation)
- **Snapshot Scope Window** (parameter-level, per-channel granularity for snapshots; one snapshot carries the inputs AND the effects, one grid tab per family)
- **Level Metering System** (floating window with input/output meters and thread performance)
- **Binaural Solo Monitoring** (virtual speaker rendering for headphone monitoring)
- **ADM-OSC bidirectional mapping system** (4 Cartesian + 4 Polar mappings, per-input assignment grid, in-app axis-swap / sign-flip / center / breakpoint / inner-outer-width editing)
- **DAW Plugin Suite** (Master + 5 Track variants VST3/AU/Standalone, all variants functional for their basic parameter set; see `Documentation/WFS-UI_plugins.md`)
- **Sampler subsystem** (6×6 cell grid per input, multiple user-defined Sets per input, Lightpad / Remote-pad pressure mappings)

**Major features still to implement:**
- GPU acceleration — largely complete across all 5 DSP kernels and 3 vendor backends (see the GPU Acceleration section); only Linux CUDA runtime validation remains (low priority)
- MCP Server build-out over the `Documentation/WFS-UI_*.csv` + `.md` docs
- Translation proofreading (9-language JSON bank needs native-speaker review)

---

## Architecture

### Core Components
- **MainComponent** - Main application window, audio engine, and tab container
- **WfsParameters** - Centralized parameter management with ValueTree state
- **WFSCalculationEngine** - DSP calculation engine (delay/level/HF matrices)
- **InputBufferAlgorithm / OutputBufferAlgorithm** - Audio processing algorithms

### GUI Structure
- **SystemConfigTab** - Show info, channel counts, WFS Processor (Algorithm + Processing long-press), Stage geometry & origin, Master Section (Master Level / System Latency / Haas Effect), UI (Color Scheme / Long Press / Language), Controllers (Dials+Buttons / Position / Sampler), Binaural Renderer, Files (project folder, Store/Reload complete/system configs), Diagnostics (version, Export Logs, Copy System Info, Report Issue).
- **NetworkTab** - Network Interface / current IPv4 / Rx UDP+TCP ports / OSC Query (enable + HTTP port) / OSC Source Filter, Network Connections table (up to 6 targets with Protocol: DISABLED/OSC/Remote/ADM-OSC/QLab + per-target QLab Patch), ADM-OSC Mappings panel (4 Cartesian + 4 Polar mappings with per-axis Source/Flip/Center/Breakpoint/Widths and Polar Az-Offset / Az-Flip / El-Flip / Distance controls), Tracking section (Enabled / Protocol DISABLED/OSC/PSN/RTTrP/MQTT / Rx Port / OSC Path / PSN Interface / MQTT Host+Topic+JSON fields+Tag-IDs / Offsets / Scales / Flips), Find My Remote, Store/Reload/Reload-Backup/Import/Export network config.
- **InputsTab** - Header: channel selector, name, Map Lock, Map Visibility, Set All Inputs long-press, Snapshot controls. Sub-tabs include Position/Attenuation/Directivity, Live Source Tamer + Floor Reflections (Hackoustics), Movements (LFO + AutomOtion), Gradient Maps, and the **Sampler sub-tab** (shown when per-input `inputSamplerActive` is ON and global `samplerEnabled` is on — 6×6 cell grid, per-cell Name/File/In-Out/Offset/Attenuation, SamplerSet management with pressure mappings for Lightpad / Remote pad), and the **Effect Sends sub-tab** (only while effect channels exist, then always last, `InputSubTab::EffectSends = 6`, the Inputs tab listens on the effects tree for that, `Source/gui/InputEffectSendsSubTab.h`: one strip per effect with a send-level fader, its click-to-type value and an ON / OFF switch that keeps the level - the same cells as the Effects tab's Effects Matrix, through the typed `setEffectSend*FromInput` accessors; MCP `input_set_effect_send_level` / `input_set_effect_send_on` / `input_get_effect_sends` in `tools/EffectSendTools.h`; Stream Deck page `InputsTabPages::createEffectSendsPage`: four dials = four effects' send levels, the buttons under them switch and keep the level, the top row moves the window by one or four, the window is the shared `inputSendsWindow` and a shift asks MainComponent for a deferred rebuild because the manager does not lay a page out again after a top-row Action; the sub-tab outlines the four strips while the Dials & Buttons device is the Stream Deck; self-test phase ES).
- **OutputsTab** - Header: channel selector, name, Array selector + **Mute Array** (session-only whole-array mute, disabled for Single outputs — see *Array Mute* below), Apply to Array, Map Visibility / Array Map Visibility, Level Meters button, Wizard of OutZ button. Two sub-tabs:
  - "Channel Parameters" (Position/Orientation, Array Assignment, LS/FR enables, parallax, distance attenuation %, HF damping, min latency — Options content is integrated here, not a separate tab)
  - "Output EQ" (6-band parametric EQ with interactive display, per-band enable toggles, Flatten-EQ and Reset-Band long-press buttons)
- **ClustersTab** - 10 cluster radio buttons, Assigned Inputs drag-reorder list, Reference (First Input / Barycenter), Transforms (Position joystick / Z / Attenuation / Rotation / Scale with 50Hz auto-center spring-back; Plane selector XY/XZ/YZ), **Cluster LFO** (per-cluster 5-axis LFO — Shape/Rate/Amplitude/Phase each for X/Y/Z/Rot/Scale, global Period + Phase + Progress), **16 LFO presets** (4×4 tile grid, shared across clusters, with Export/Import/Stop-All/QLab export).
- **ReverbTab** - Header: channel selector, name, Map Visibility, Edit-on-Map, Solo Reverbs (long-press), Mute Pre (long-press), Mute Post (long-press). Four sub-tabs:
  - "Channel Parameters" (3-column layout: Reverb+Position with Coord Mode, Reverb Feed, Reverb Return)
  - "Pre-Processing" (4-band parametric pre-EQ per-channel with Flatten + per-band Reset long-press + interactive EQ display + global pre-compressor with GR meter)
  - "Algorithm" (SDN/FDN/IR selector, decay params, algorithm-specific params, wet level — global, with full DSP engine)
  - "Post-Processing" (4-band parametric post-EQ global + global post-expander with GR meter)
- **EffectsTab** (`Source/gui/effects/`, main tab 4 = `TabIndex::Effects`, between Reverb and Inputs) - Header mirrors the Reverb tab: channel selector, name, Effects Visible on Map, Edit on Map, three engine LEDs (loop guard, cycle, entry point), Solo Effects (long-press), Mute, Solo (long-press), Clear (long-press; Ctrl = every chain). Every GUI write goes through `EffectParamEdit` (the link funnel). Five sub-tabs:
  - "Channel Parameters" (link row: group, mode, Mute Group; then the Reverb tab's 3 columns: attenuation/latency/position + return offset, Effect Feed orientation, Effect Return law/mutes/array attenuation)
  - "Chain" (link badge, chain bypass, latency, the draggable 11-tile strip with engine meters; module panels generated from `WFS-UI_effects.csv` by `tools/gen_effects_module_ui.py`, plus EQ display, GR meter, delay tap rows, reverb presets)
    - The reverb module runs a real model - 0 FDN, 1 Dattorro plate, 4 modulated hall, 5 shimmer; 2 and 3 are reserved ids that run the FDN - behind optional early reflections, and shows only its model's rows: the CSV's `Models` column through `EffectsUi::isVisibleForModel`, the model resolved by `spatcore::effects::resolveReverbModel` (never compare stored ids). Plan §12.10.
    - A reverb PRESET is an action of the state, not of the panel: `WFSValueTreeState::applyEffectReverbPreset` writes the row's fifteen values and then the type (one undo transaction, each linked member runs it itself), and a real edit (beyond 1e-6 relative) to one of those values makes the type Custom first. The funnels and the Stream Deck reach it through `EffectParamEdit`, OSC through `applyExternalEffectEdit` (reverb types drained first); **the effect MCP tools must use `applyExternalEffectEdit` too**. Snapshot recall and loads write raw.
    - The Stream Deck's Chain page shows a module's controls in banks of twelve (`chainPageControls`, a "Page n/N" button, bank reset on a module change); a deck turn that changes the reverb's model asks for a deferred rebuild.
  - "Effects Matrix" (the whole sends matrix: spatcore's `SendMatrixComponent` bound by `EffectsSendMatrixShim.cpp`; left click switches, drag or a right-click field sets the level, and the click that closes that field switches nothing; self-test phase SL)
  - "Movements" (LFO left, AutomOtion right, the Inputs tab's geometry; both are offsets the engine adds)
  - "Settings" (the nine `effectsGlobal*` + long-press Reset Return Positions)
  - Footer: the snapshot row shared with the Inputs tab (`SnapshotRow` over the one `SnapshotSession`; its Edit Scope opens the Scope window on the Effects grid) above the five config long-press buttons.
- **MapTab** - Spatial visualization

### Floating Windows
- **AudioInterfaceWindow** - Audio device settings and input/output patching with test signal generation
- **NetworkLogWindow** - Network traffic monitoring with filtering and export
- **OutputArrayHelperWindow** - "Wizard of OutZ" for speaker array positioning
- **SystemImportWindow** - speaker systems of other makers, read from their files into the outputs (see "Import of speaker systems")
- **SetAllInputsWindow** - Bulk parameter changes across all inputs (long-press access)
- **SnapshotScopeWindow** - Extended scope editing for snapshots (parameter-level, per-channel), an Inputs tab and an Effects tab over one snapshot's two grids; opened from either tab's snapshot row
- **LevelMeterWindow** - Real-time level metering with input/output meters, solo buttons, and thread performance

**Message boxes open through `MessageBoxes::showAsync` / `showMessageBoxAsync`** (`Source/gui/MessageBoxes.h`), never `juce::AlertWindow` directly: with no display at all (Linux as a service) JUCE's box ends the app. There the text goes to the log and the box is answered with its cancel button, or its last one. A box built by hand (`new juce::AlertWindow`) asks `MessageBoxes::canBeShown()` first, and a window is centred with `WindowUtils::centreWithSize`. An export opens its chooser with `exportChooserFlags` and writes through `exportAsXml` (`Source/Helpers/ExportFile.h`), which adds ".xml" and asks about a file that is there. Check: `linux_check.py`, on Linux, with a `HOME` of its own (JUCE takes the settings from `$HOME/.config`, not from `XDG_CONFIG_HOME`).

**Every top-level window follows Screen Rendering** (`Source/gui/ScreenShareRendering.h`). On Windows JUCE 9 draws each window with Direct2D through DirectComposition, which never paints the window's GDI surface, so single-window capture (Zoom's window share) shows the first frame forever. System Config's Screen Rendering toggle (Accelerated / Compatible; session only, Windows only) on Compatible switches every window to the software renderer and opens menus inside their window (`WfsLookAndFeel::getParentComponentForMenuOptions`). A new window calls `ScreenShareRendering::apply (*this)` before its first `setVisible (true)`; a dialog is built with `DialogWindow::LaunchOptions::create()` + `apply` + `enterModalState (true, nullptr, true)` instead of `launchAsync()`, which shows it before returning; a directly built `AlertWindow` calls `apply` before `enterModalState`. Popup menus and `AlertWindow::showAsync` alerts are covered in `WfsLookAndFeel`, and a 4 Hz watcher switches any window that missed its call while Compatible is on. A popup menu wants a target component (`withTargetComponent`) to open inside its window.

### Undo: one history per tab, one step per gesture
- Each main tab has its own history (`UndoDomain` in `WFSValueTreeState.h`; `MainComponent`'s `onTabChanged` sets the active domain; Ctrl+Z / Ctrl+Y act on the active tab only). OSC writes pick their family's domain with `ScopedUndoDomain`; the effects half of a snapshot Reload is undone on the Effects tab.
- A step is a GESTURE: GUI widgets open one in `onGestureStart` (a drag, not a delta), and the Stream Deck's manager announces each hardware gesture through `StreamDeckManager::onEditGestureStart` - a run of turns of one dial (800 ms pause, another dial or any navigation ends it), a button press, a dial press that acts, a confirmed choice; `spatcore/controllers/streamdeck/StreamDeckGestureTracker.h` defines it, `MainComponent` opens the step. Self-test phase SD. A new hardware surface needs the same announcement, or its edits pile into whatever step is open.
- The Space Mouse follows the map's rule too: `ControllerManager` announces a PUSH (`callbacks.onEditGestureStart`: the first moving tick after the puck has rested 300 ms, or after the tab it drives changed) and MainComponent opens the step before the push's queued writes; the joysticks (`WfsJoystickComponent::onGestureStart`) and the auto-centering sliders (`WfsAutoCenterSlider`, which must fire the base class's hook in its own `mouseDown`) open theirs on the press. Self-test phase SM.
- Actions that write many values open their own step (`applyEffectReverbPreset`, `setEffectGroupMute`), so an edit made just before never goes with them.

### Stream Deck dials: every click counts, fast turns go further
- The deck reports a turning dial every 50 ms with the SIGNED CLICKS of that window (up to 16 on a flick); `StreamDeckDevice` passes the count on and the manager counts every click. Measured with `spatcore/tools/streamdeck/dial_capture.py` (read-only, runs beside the app).
- An unpressed report of more than two clicks multiplies the step (`spatcore/controllers/streamdeck/StreamDeckDialAcceleration.h`), up to the dial's ceiling: `DialBinding::maxAcceleration` 0 = from its range (two full-speed flicks sweep it; a small range never speeds up), 1 = never, N = at most N. Press + turn (fine step or `altBinding`) and ComboBox browsing stay one step per click. Self-test phase SA.
- On a new page: `maxAcceleration = 1` on a dial that picks an item (the Patch window's cells, the Clusters preset navigator) or where a jump is unsafe (the test signal level); an explicit cap on a relative dial whose `getValue` is constant (the Map's Move X/Y/Z, cluster scale and rotation: 5). A multiplicative relative dial is exponential, so a turn back undoes a turn forward (the cluster scale).

### Launch options and unattended running
Stage R0 of the main + backup plan (`Documentation/redundancy-plan.md`, which also defines the pair protocols for the tablet, Go.dot and the plugins).
- `Source/Helpers/LaunchOptions.h` reads the command line: `--open-last`, `--unattended`, then the show. An option is `--name` or `--name=value`, the name letters, digits and dashes, taken from the two ENDS of the line only (a word between two words of an unquoted path is the path's); a word quoted whole (`"--peer=a b"`, as JUCE on macOS/Linux, Python and PowerShell rebuild an argument with a space) is read the same. An unknown option is logged and dropped, never glued to the path; `--tour/x.wfs` is a path. `LaunchOptions::ofThisLaunch()` is set in `WFSDIYApplication::initialise` before the window exists.
- A launch is **unattended** when `--unattended` is given, or when it is told to open the last show by itself (`--open-last`, or the machine setting `openLastShowAtLaunch` in `AppSettings`, no screen control yet), whether or not that show is found. Unattended means: no question may wait for an answer.
  - `ChannelIdentityGate::Context::unattended` makes every gate dialog resolve as its last button (Cancel) without showing; the project stays closed and the log says why. Anything new that loads on behalf of nobody must set it.
  - `MainComponent::openSavedAudioDevice` tries a missing saved device again after 3, 6, 12, 24, 48, 96 s (attended: once). It stops for good when a device is open or the operator has asked for the Audio Interface window (`savedDeviceRetriesEnded`), and starts the engine if processing was switched on meanwhile.
  - **An interface that disappears during a show** (`gui/DeviceLossStrip.h` in the status bar): the output the system opens in its place is held silent until the interface is back, at the show's rate and buffer, or somebody presses "Play on here". The interface stays the saved device. Start with no device open leaves the request on: the engine starts when one opens, and a device that says 0 Hz is none.
    - `followAudioDevice` runs on every message of the device manager, `watchAudioDevice` once a second for what no message tells of (a driver that closed its interface and left the object there: `isADeviceOpen`, never `getCurrentAudioDevice() != nullptr`; one that asks for no sound for 5 s).
    - **Every try to open a device, in vain or not, sends that message.** `reopenLostDevice` tries once when the interface is newly listed and from then on by the clock, 5 to 30 s apart (an ASIO driver is always listed and can hold the message thread for seconds), opens the substitute again after a try in vain, and tries three times at most while the show plays on there. A device chosen by hand goes through `deviceChosenByHand` first: what it replaces is not lost.
    - **The app opens something other than what was chosen only by the operator's word** (the strip's button): the output in the interface's place, or the chosen output without an input interface that has gone. What plays by that word is watched like the chosen device, and opened again when it stops (`rememberWhatPlays`, `openWhatPlayedOn`). An output that goes on without its input by itself (Core Audio) is left to play; once it stops, the word is needed (`LostDevice::stillOpen`).
    - Self-test `WFS_TEST_DEVICE_LOSS=1`, with interfaces that do not exist (`SelfTests/FakeAudioDevices.h`): needs no hardware.
  - `WFSDIYApplication::openLaunchShow` (Main.cpp) opens the launch's own show, and on the same schedule looks again for one whose folder is not there yet. It leaves its show out when `MainComponent::isShowOpen()` says one was loaded or stored meanwhile (`WFSFileManager::isSystemConfigSynced`).
- **macOS delivers shows twice over.** A Finder open reaches `anotherInstanceStarted`, never the command line, and AppKit also hands a command-line argument that is a file to it, ahead of the open `initialise` queued. `launchShowPending` / `isSameFolder` drop that copy (also for 10 s after the launch's open, should it come late); the same show named by hand while it waits is opened as somebody's (`launchShowByHand`), unless the launch itself said `--unattended`; a different show opened meanwhile wins over the launch's own.
- A second launch keeps only its show and `--unattended`; unattended, it never replaces a show that is playing.
- Checks: `WFS_TEST_LAUNCH_OPTIONS=1` (parser), `WFS_TEST_AUDIO_DEVICE_LATE=<n>` (first n device tries find nothing), `tools/validation/control-replay/unattended_check.py`.
- On a Mac, a fresh ad-hoc build that opens a device with inputs blocks the message thread inside CoreAudio until the microphone prompt is answered at the screen: test on an output-only device.

### A main and a backup processor (stages R1 to R6: they find each other; the one that follows holds, acts on the leader's stream and edits, takes its whole show, and processes when it does)
`Source/Network/Pair/`, header-only. The plan and the wire are in `Documentation/redundancy-plan.md`; the rules and the words are Go.dot's (its namespace draft, section 58).
- `PairSeat.h` is pure: `atLaunch`, `atLinkUp` (both sides work their seat out from the two hellos and must come to answers that fit: self-test `WFS_TEST_PAIR`), `atLinkLost`, `atPeerSaid`, `onCommand` with Go.dot's refusals. A machine SENDS (alone, leading, bothSending) or HOLDS (following, waiting).
- `PairLink.h`: the main listens, the backup dials, four bytes of length and one OSC message. **Never call `StreamingSocket::waitUntilReady` for writing on a socket another thread reads**: JUCE try-locks the socket's read lock for it and returns -1 while the reader waits, which cost every send. Frames are written straight away.
- `PairManager.h` (message thread): seats, link lost after `pairTimeoutMs` with no frame at all, commands. **The hello and the beats are NOT the message thread's**: `helloOnLinkThread` says the hello the moment a connection is made and `beatOnWriterThread` beats every 20 ms, both from atomics (`sendingNow`, `freshNow`, `roleSaid`, `messageThreadRanMs`; call `publishSaid()` after anything they are made of changes). A beat's third number is how long ago that machine's message thread ran: `peerActedAtMs` is where the gate opens from. With beats from the message thread, a show being opened or a window laid out lost the link and left two mains (found with two real computers). What a machine declared in its hello is `saidOnConnection`: the seat is worked out from that, not from what the machine is when its message thread gets to it. The no-hello watchdog only looks at a connection `handleConnection` has announced.
- A connection that ends with the next one made already is a break: `relinking`, seats kept, one chance and two seconds for the new hello. `Link::run` makes that decidable: a connection that lasted is not told ended before the dialler has tried once more (150 ms) and the listener has waited for it (300 ms). Commands are refused while it lasts; the leader goes on streaming on the connection there is; a follower logs that records may be missing (R5 mends).
- "Fresh" = never linked and nothing applied since launch (`OSCManager::onControlMessageDispatched` -> `noteActed`, for addresses `OSCManager::isControlAddress` takes as control, past the filters; local edits join in R4). Opening a show at launch does not count. `everLinked` / `acted` are the machine's since launch: `Manager::start` keeps them, and `applySettings` only restarts the link when role, addresses or port changed.
- What the link's thread queues carries the connection's number (`Link::currentConnection`): the manager drops whatever is from a connection that is gone. Compare times as SIGNED differences (`int32 (now - heard)`): the link's thread can store a later millisecond than the one the timer just read.
- A main that names its backup (`pairPeers`) takes a connection from that address only. Addresses are numeric IPv4 (`Link::isNumericAddress`): a name that does not resolve blocks the link's thread past what `stop()` waits for.
- A long press acts on the command the button showed when the press began: `showStatus` calls `LongPressButton::cancelPress()` when the fitting command changes.
- The role is the computer's: `pairRole`, `pairPeers`, `pairPort`, `pairTimeoutMs`, `pairTakePatch` in `AppSettings`, or `--role=`, `--peer=`, `--link-port=`, `--link-timeout=`.
- Screen: `gui/RedundancyPanel.h` holds the panel, the banner and `PairText` (seat words, alarm sentences, the command that fits). The banner (`PairBanner`: the alarm and the button that mends it) lives IN THE STATUS BAR, left of the seat (`StatusBar::setPairStrip`), since 2026-12-29: across the top of the window it squashed the tabs each time it came (the user). `Pair::Status::alarmKind` is what the screen translates; `alarm` is the same in English for the log and the wire.
- **The backup mirrors what arrives from the network, what is edited locally, the whole show and processing, and says whether the two hold the same show.** The tablet, Go.dot and the plugins know nothing of the pair yet (R7).
- **In step** (`PairDigest.h`, `MainComponent::pollPairStep`): the leader says twice a second a number for each section of its show (`/pair/summary`), the follower compares with its own and answers (`/pair/verdict`). Both beside the counted records (`Manager::sendBeside`).
  - Compared only when both shows have been at rest for 700 ms; a difference seen twice is said and the leader's show asked for once.
  - `Digest::ofValue` counts a value as what it is worth (1, 1.0 and the text "1.0" are one). **A property each computer writes for itself must be left out** (`TreeMirror::isOfThisComputer`, or `Digest::isATrackersValue` for the offset and rotation a tracker writes), or the two never agree; **a part of the tree made on first use must be made when the pair links** (as the cluster LFO presets in `pollPairStep`), or the one that has it differs for ever; one that ticks by itself keeps the show from coming to rest (the log says which after 30 s; `WFS_TEST_PAIR_COUNTED=1` logs them all).
  - Media files (`ir/`, `samples/`, `sofa/`) are listed on a thread of their own and compared by name and size, never fetched.
- **R6, processing** (`pollPairProcessing`, `applyPairProcessing`): the leader's `processingEnabled` is told on change and with the seat (bit 20); the follower calls `SystemConfigTab::requestStartProcessing` / `requestStopProcessing`. Never sent up from a follower, and a follower switched at its own screen keeps that through the seats it takes (`pairProcessingKeptHere`) until the leader's processing changes. A start that did not take is said to the leader after 2.5 s. The panel is hidden unless a role is set or `pairShowPanel=1`.
- **R2, the gate and the hold** (`PairGate.h`). `Manager::onSeat (holds, follows, replaySinceMs)` -> `OSCManager::setPairSeat`.
  - The gate is closed while the machine FOLLOWS: every receiving thread hands its datagram to `Pair::Gate::receive`, never to the ingest queue. Closed, it keeps them in a ring and lets by only `Gate::passesWhileClosed` (a tablet's `/remote/pong`, `/remote/heartbeatAck`, `/remote/disconnect`, and `/wfs/pair/`). **A new receiver must go through the gate.**
  - The hold is on whenever the machine does not SEND (following or waiting). The switch is `OSCConnection::setHeld`: `send` returns false for all but `Pair::sendsWhileHolding`, with no error counted. `OSCManager::heldBack` / `pairHolding` are early-outs for what would be built for nothing. **A new sender needs nothing; a new path that reports a failed send as an error must ask `isPairHolding()` first.**
  - A waiting backup holds with its gate open. A tablet that answers a holding machine is Connected and gets no dump (`onRemoteConnected`); `startTargetsAfterHold` declares to Go.dot and has `timerCallback` dump to every connected tablet 200 ms or more later, after the replay was applied.
  - `Gate::open (sinceMs)` replays what arrived since, in order, and forgets the rest. The moment comes from the manager: `peerActedAtMs` (when the other machine's message thread last ran, by its beats) for a lost link and for a command, `seatFrameMs` for the peer's `/pair/ask|hold|lead`. All on `juce::Time::getMillisecondCounter`, compared signed.
  - Exports (`sendToQLab`, `sendToGoDot`) are refused while holding, through `onExportHeld`, without their completion callback.
- **R3, the stream** (`PairStream.h`: `/pair/osc ,isiiib`, written and read by hand).
  - Leader: `dispatchIngestedItem` keeps the item in hand (`dispatchingBytes`, `dispatchingSenderPort`, `dispatchingFromPair`); `handleIncomingMessage` / `handleIncomingBundle` call `streamDispatchingItem` once past the source filter, for `isStreamedAddress`. `Pair::Manager::stream` sends only while linked and `leading`. **A new receive path must dispatch through `dispatchIngestedItem`, or what it brings never reaches the follower.**
  - Follower: `Manager::rawFrameOnLinkThread` (the link's thread) -> `OSCManager::pushPairStreamItem` -> `Gate::stream` -> `pairIngestQueue` -> `dispatchIngestedItem (..., fromPair = true)`: no source filter, no second stream. `originOf` reads `dispatchingSenderPort`, whichever queue the item came from.
  - `Gate::stream` takes a record only while the gate is closed and not opening, under the gate's lock with the push to the queue: a record is taken and queued, or neither. It takes the copy out of the ring (first equal bytes from that address, and that address's older entries); `early` covers a record that beats its copy.
  - `setPairSeat` opens the gate from `replaySinceMs - pairReplayAllowanceMs` (500 ms); `pumpPairReplay` waits for `pairStreamWaitingInQueue() == 0` first.
  - **`Link::send` never writes**: it appends to `outbox` for the `Writer` thread, tagged with the connection it is for (the manager passes `announcedConnection`). **The link's socket is non-blocking** (JUCE's `readSocket (..., false)` makes it so, on Windows at every read): `write` returns short or -1 when the send buffer is full, so `writeWhatWaits` offers the rest again until it is taken; never treat a short write as a failure.
  - `Gate::takeBack`: an item that still waited in this machine's queue when its gate closed is not dispatched, it goes to the ring and comes back in the new leader's stream. `Gate::open (..., evenWithNoneWaiting)` keeps the gate closed while records wait in `pairIngestQueue`. `Gate::setLocalAddresses`: every address of this computer is one sender for matching.
  - `MainComponent::showPairStatus` shows the banner 300 ms late: while it was a strip across the top, its `resized()` of the whole window took 957 ms in a Debug build, at the very moment of a takeover. In the status bar it lays out the bar alone; the delay stays.
- **R4, the mirror of local edits** (`PairTreeMirror.h`, `PairWriteScopes.h`; `/pair/tree`, `/pair/cmd`, `/pair/file`).
  - **Origin tags cannot tell a network write from a local one** (only sliders are tagged UI; an OSC handler's deferred writes carry no tag). The mirror's own markers: `Pair::NetworkWriteScope` (in `dispatchIngestedItem`, as a member of `ScopedIncomingProtocol`, around a fade's steps, in `onOtomoTransport`) and `Pair::PeerWriteScope` (while the other machine's edit is applied). **A new deferred write of an OSC handler must sit under a `ScopedIncomingProtocol` or a `NetworkWriteScope`**, or it is sent to the other machine as a local edit. That is not harmless: a snapshot recalled by a cue and sent over as edits lands after the values the same cue set next, and puts them back. Never put a local edit under one: it would not be sent. `Pair::ShowLoadScope` (in every `load…Config` / `import…Config`) keeps a show's files from travelling as edits: a new way of reading show files into the tree needs it.
  - A node is named by type and `id` at each step, never by index. The tree's SHAPE is not mirrored (child added, removed, moved; an `id` or a channel count changed: `isOfTheShape`): `onShapeChanged` says so in the log, and `apply` refuses an edit for a node that is not there. Only plain values travel (`holdsAPlainValue`).
  - **Never stream an address of the link's own** (`isStreamedAddress` refuses `/pair/`), and on the follower the mirror's frames are told from a record's message by `pairMirrorSender()`, not by their address: both go through `pairIngestQueue`.
  - `TreeMirror::isOfThisComputer` is the list of what belongs to the computer (AudioPatch, Binaural, UI, compute devices, interfaces, controllers, `inputSolo`, the receive ports and the OSCQuery port). **A new machine-local property goes in that list.** The tablet's pads are the show's: `samplerEnabled`, `RemotePadGridLayout`, `lightpadZoneId`, and of `SamplerControllerMode` whether it is 2 (`valueTaken`, `valueCounted`). **A change of what is compared or mirrored raises `Link::protocolVersion`**: two versions that count differently would never be in step.
  - **What changes the SHAPE of the show at the follower is refused there** (`MainComponent::pairRefuseShape`: map and gradient shapes, sampler sets, network targets, channels; the assistant's tools through `MCPToolRegistry::wrapHandlers`), with a message, and put back. It used to be undone two seconds later without one. An import of a file (IR, sample) is refused there too: files are not sent.
  - A snapshot recalled at the follower's screen goes up as a command (`pairPassRecallUp`, `/pair/cmd recall`); the leader recalls it for both.
  - Beside the tree: `MainComponent::applyPairCommand` / `pairShowFileChanged` / `pairTransportAsked` / `pollPairFlags`. `Pair::Manager::sendCommand` flushes the pending tree batch first; everything shares one counter and one queue on the receiver, so the order sent is the order applied.
  - `WFSFileManager::onShowFileChanged` fires for every XML the manager writes; only `snapshots/*.xml` is sent as a file (JUCE's "GZIP" streams write zlib framing), and the six section files are told as `store`. Two copies are compared by `Show::fingerprintOf`, which leaves out the identifiers of the Go.dot cues on the first tag: only the computer that exports writes them.
  - `AutomOtionProcessor::onTransportAsked` tells of the outermost transport call only (`TransportScope`); a call the processor makes for itself must raise `transportDepth` first.
- **R5, the seat** (`PairShow.h`, pure; `MainComponent::pairSendSeat` / `applyPairSeat` / `pollPairSeat`).
  - The leader's tree as show-file XML, packed; `sameLayout` decides between `applyDifferences` (values only, nothing rebuilt) and `pairTakeShowWhole` + `handleConfigReloaded` (the engine rebuilt, processing stopped). Applied under `PeerWriteScope` and `ShowLoadScope`.
  - **Never `WFSValueTreeState::replaceState` on the live state**: it swaps `Config`, `Inputs`, `Outputs`... for new nodes, and MapTab, InputsTab, OutputsTab, ClustersTab, NetworkTab and SystemConfigTab took hold of the old ones when they were made. A show comes in through the section-by-section merge only (`loadCompleteConfig`, `loadCompleteConfigFromFolder`).
  - A mirror frame is applied one message-loop turn after it leaves the pair's queue (`dispatchPairItem`, `pairItemsWaiting`): after the deferred writes of the records before it, before the records after it are dispatched.
  - The incoming side is always TEXT: compare with `Show::sameValue`, never `var::equals` alone.
  - `pairWantSeat` (leader) and `pairAskRealign` (follower) are the only two entries; everything that leaves the two out of step calls one of them. The follower asks 2 s apart at most, and asks again while no whole show has come (`pairSeatAwaited`): the leader drops an ask that arrives before its message thread has taken its seat.
  - After a show taken whole, and whenever the leader's folder has another name, the follower's system config is not auto-saved (`WFSFileManager::holdAutoSaves`) until the show is stored: the leader's channel list saved alone beside this folder's `inputs.xml` is a project that no longer opens. With `pairTakePatch` off the take reads no patch from the files (`loadCompleteConfigFromFolder (folder, false)`): the channel lists carry the rows by number, a file's patch lands by position.
  - `applyDifferences` never swaps the root's children or the root itself for copies (`heldByTabs`): the same reason as for `replaceState`.
  - Files go into the follower's show only when its folder has the leader's name (`pairLeaderFolder`).
- **R7, the pair for its controllers** (`MainComponent::showPairStatus` feeds all three; `pairValuesForControllers`).
  - W2: `/wfs/pair/*` read-only OSCQuery nodes (`OSCQueryServer::pairValues`, pushed by `OSCManager::pairValuesChanged`) and the commands `/wfs/pair/takeOver|handOver|keep|realign` (`OSCManager::onPairCommandAsked`, taken at the top of `handleIncomingMessage`: never a parameter, never streamed, not "acted"). `pair_get_status` is the only assistant tool, read-only on purpose. **A command over the network is refused within a second of a change of seat**: controllers send to both computers, and the other one's copy would undo the first (`MainComponent::pairCommandFromNetwork`). In a bundle they pass a closed gate as well (`Gate::commandsIn`). `keep` sent to two mains at once: the one whose role is backup waits 400 ms, so the main keeps the show.
  - W3: `/remote/pair ,ssiis` after every ping and heartbeat and on a change (`OSCManager::setPairForRemotes`), one of what `Pair::sendsWhileHolding` lets out. **A test that lists what a holding machine says to a tablet must allow it.**
  - W4: `/godot/cmd/mount/pair` after each declare and every 10 s (`OSCManager::setPairForGoDot`, `sendGoDotPair`), never while holding.
  - The other machine's control address and ports come by `/pair/ports` (`Pair::Status::peerHost`, `peerUdpPort`, `peerQueryPort`); the link's own address is only the fallback. Not said before the machine listens: until its show is open they are the defaults, and Go.dot writes what it is told into its show.
  - Alarms `peerStalled` and `differs` (after 5 s: `Manager::noteDiffering`) are set in `Manager::refreshAlarm`, which must be called by whatever changes what they stand on.
- **The second seat**: the computer that follows is a second place to work from. Its edits go up (R4), and a cue asked for at its screen is passed to the one that sends, which writes it (`pairPassExportUp` at the top of the four cue-request callbacks, `pairExportForTheOther`, `/pair/cmd export|say`). **A new cue-export callback must begin with `pairPassExportUp`**, or it is refused on the follower with "do it on the other computer", **and say all it has to say through the `exportVoice()` it takes right after**: the voice goes with the export to its end, however long it takes, and also speaks at the computer that asked.
- **What is pressed is dimmed and boxed** (`gui/PressLayer.h`, a child of `MainComponent` over everything; it takes no press itself). It hears presses through the global mouse listener and finds the control from the component pressed, so a new control needs nothing: a JUCE widget is boxed whole from any of its parts, and any other component with nothing inside it is boxed unless it is larger than 8 % of the window (a surface: the Map, the EQ curves, the patch matrix). A custom control made of several child components is not boxed as one: make it one component, or teach `PressLayer::controlFor`. **A new control whose value the wheel changes sets the property `wheelChangesValue`** in its constructor (the sliders' base and the dials do), or the wheel does not box it. A round control sets `roundControl` and gets a circle. **A component that changes values shown in other controls of its tab or panel** (a joystick, an EQ graph) has them boxed with it when a parent of it is a `PressLinks` (`gui/PressLinks.h`) and names them in `addControlsChangedBy`: `InputsTab`, `OutputsTab`, `ReverbTab` and `EffectsModulePanel` do. What crosses windows goes through `PressLayer::linkedControls`, answered in `MainComponent` (a drag on the Map and the Inputs tab's position fields, `MapTab::movedOfInput`). Check: `press_layer_check.py` (`WFS_TEST_PRESS_LAYER`), which behind a locked screen can only hand the layer its components (JUCE gives an injected press to no window then).
- **What is pressed at one computer of a pair is shown at the other, and not to be pressed there** (`MainComponent::pollPairPresses`, `/pair/presses`). A control travels as its place in the window (`pressPlaceOf`: tab, channel the tab shows, child indices with the child counts, kind), so **a tab that shows one channel at a time must be in `pressContextOfTab`**, and children added to a tab on one platform only make the places below them unfindable on the other (nothing is shown; never the wrong control). `PressLayer::setHeldElsewhere` boxes them in amber and takes their presses (`hitTest`); the Map rings its markers by input (`MapTab::setInputsHeldElsewhere`).
- **Movements are stepped by the time that really passed** (`Helpers/ControlClock.h`: the 50 Hz block of `MainComponent::timerCallback`, and `ClustersTab::processAllClusterLFOs`), never by a fixed 0.02: the tick is late on a busy computer and not the same on two. A new processor stepped from that block takes `controlSeconds`.
- **The link's listener is drained** (`PairLink::acceptOne`, `lookForAnother`): of the connections that wait, the one from the backup's address is taken and the others are turned away, also while a link is up; a new connection from the linked backup replaces the old one (its other network path). A main that is alone looks now and then whether its peer's address listens on the link's port: only mains listen, so that one is a main too (`Alarm::sameRole`).
- `Link::readFrames` says in the log why a connection ended (`endedBecause`; `dropConnection (why)` for one closed from another thread).
- **The manager's watchdogs must judge by what the link's thread saw, never by what the message thread has got to**: the "no hello" one dropped a good connection whose hello sat in the queue behind two seconds of show loading (`helloArrivedOn`). JUCE calls the timers that became due during a hold BEFORE the messages that arrived during it.
- Checks: `tools/validation/control-replay/pair_check.py` is the other computer as a stand-in (`Peer`), on port 8102; `seat` is R5, `mirror` is R4; `follow` and `lead` are the stream's two halves; its `gate` and `hold` cases add a show, a mock tablet and a controller. Make the mock main only when the app is to link: a listener open since launch hands over a connection the app gave up on.

### Core Systems Status

| System | Status | Description |
|--------|--------|-------------|
| Parameters | Complete | ValueTree-based hierarchical state management |
| GUI Tabs | 95% | All 7 tabs have UI; Sampler sub-tab of InputsTab live; snapshot-recall polish pending |
| OSC Network | Complete | OSC, Remote, PSN, RTTrP, ADM-OSC (4+4 mapping system), QLab, OSC Query; UDP + TCP both supported |
| Save/Load | 85% | Project folder management, snapshot scope editing complete |
| Audio Engine | 90% | Dual algorithm support with DSP calculation layer + Live Source Tamer + Floor Reflections + Reverb Engine |
| Separate Windows | 95% | Log, Patch, Array Helper, Snapshot Scope windows complete |
| Map View | 90% | Interactive multitouch map complete |
| Data Processing | 90% | WFS delay/level/HF + reverb matrices implemented |
| DSP Algorithms | 95% | Delay/gain/HF/FR filters + Reverb DSP (FDN/SDN/IR) + Pre/Post processing complete |
| Theming | Complete | 3 color schemes with live switching |
| Sampler subsystem | 90% | 6×6 cell grid, SamplerSet management, Lightpad/Remote pressure mappings |
| DAW Plugin Suite | Functional | Master + 5 Track variants (Cart / Cyl / Sph / ADM-Cart / ADM-Polar) all wired for basic parameters; macOS signed + notarized, Windows unsigned (no cert planned) |

---

## DSP Calculation Layer (Source/DSP/)

### Overview
The DSP calculation layer transforms human control parameters into real-time DSP data for Wave Field Synthesis spatial audio processing.

### Core Files
- **WFSCalculationEngine.h/cpp** - Central calculation engine for all WFS DSP parameters
- **LFOProcessor.h** - Low Frequency Oscillator for position/rotation modulation
- **AutomOtionProcessor.h** - Programmed point-to-point position movement with audio triggering
- **WFSHighShelfFilter.h** - High-frequency shelf biquad filter for air absorption
- **WFSBiquadFilter.h** - Generic biquad filter for Floor Reflection low-cut and high-shelf
- **InputBufferProcessor.h** - Per-input threaded audio processor (with FR support)
- **OutputBufferProcessor.h** - Per-output threaded audio processor (with FR support)
- **InputBufferAlgorithm.h** - Manages collection of InputBufferProcessors
- **OutputBufferAlgorithm.h** - Manages collection of OutputBufferProcessors
- **LiveSourceLevelDetector.h** - Per-input audio level detection (peak envelope, short peak, RMS)
- **LiveSourceTamerEngine.h** - Control-rate engine for per-speaker LS gain calculation
- **LevelMeteringManager.h** - Audio level metering for inputs/outputs with thread performance
- **BinauralCalculationEngine.h** - Binaural solo delay/level/HF calculation
- **BinauralProcessor.h** - Binaural solo rendering with delay lines and HF filters
- **InputVisualisationComponent.h** - Real-time DSP matrix visualization
- **ReverbEngine.h** - Multi-channel reverb engine with pre/post processing and algorithm management
- **ReverbAlgorithm.h** - Abstract base class for reverb algorithms (processBlock, prepare, setParallelFor)
- **ReverbFDNAlgorithm.h** - Feedback Delay Network: 16 delay lines per node, Walsh-Hadamard mixing, 3-band decay
- **ReverbSDNAlgorithm.h** - Scattering Delay Network: N*(N-1) inter-node paths, Householder scattering, geometry-based delays
- **ReverbIRAlgorithm.h** - Impulse Response convolution using juce::dsp::Convolution per node
- **ReverbBiquadFilter.h** - Biquad filter for reverb EQ bands (low-shelf, peak, high-shelf)
- **ReverbPreProcessor.h** - Per-channel 4-band parametric EQ + global pre-compressor
- **ReverbPostProcessor.h** - Global 4-band parametric post-EQ + global post-expander (sidechain-keyed)
- **AudioParallelFor.h** - Fork-join thread pool for parallel per-node DSP processing

### Coordinate System
- **X**: Across stage (left-right, positive = right)
- **Y**: Along stage (positive = upstage/back, negative = downstage/front toward audience)
- **Z**: Height (positive = up)
- **Origin**: User-configurable offset from stage center (center-referenced system)

### Coordinate Display Modes
Positions can be displayed and input in three coordinate systems. Data is always stored as Cartesian (X, Y, Z) internally.

| Mode | Components | Description |
|------|------------|-------------|
| **Cartesian** | X, Y, Z (meters) | Default system, used for storage |
| **Cylindrical** | r, θ, Z | Radius, azimuth angle, height |
| **Spherical** | r, θ, φ | Radius, azimuth angle, elevation |

**Angle Conventions:**
- **Azimuth (θ)**: 0° = upstage (+Y), 90° = stage right (+X), ±180° = toward audience (-Y)
  (where a point is, seen from the origin). A speaker's, source's or feed's *orientation* is a different quantity,
  0° = facing the audience. The two zeros point opposite ways on purpose: never "align" one with the other
- **Elevation (φ)**: 0° = horizontal plane, 90° = up (+Z), -90° = down (-Z)

**Conversion Formulas:**

Cartesian to Cylindrical:
```cpp
r = sqrt(x² + y²)
θ = atan2(x, y) * (180/π)    // 0° upstage, 90° stage right
Z = z
```

Cartesian to Spherical:
```cpp
r = sqrt(x² + y² + z²)
θ = atan2(x, y) * (180/π)    // 0° upstage, 90° stage right
φ = asin(z / r) * (180/π)    // 0° horizontal, 90° up
```

**Color Coding (MapTab):**
- **Yellow**: Cartesian mode (X, Y, Z)
- **Light Blue**: Cylindrical mode (r, θ, Z)
- **Light Pink**: Spherical mode (r, θ, φ)

Per-channel coordinate mode is set via the "Coord:" dropdown in each tab (Inputs, Outputs, Reverbs).

### Position Constraints
Input positions can be constrained to stay within stage bounds or distance limits.

**Axis Constraints (Cartesian Mode):**
- **Constraint X/Y/Z** - Per-axis toggles limiting position to stage bounds
- Stage bounds: `[-origin, stageSize - origin]` for each axis
- Applied in: joystick, text editors, map drag, keyboard nudge, OSC, cluster movement

**Distance Constraint (Cylindrical/Spherical Modes):**
When coordinate mode is Cylindrical or Spherical, a radial distance constraint replaces the X/Y axis constraints.

| Mode | Distance Calculation | Affected Axes |
|------|---------------------|---------------|
| **Cylindrical** | `sqrt(x² + y²)` | X, Y (Z unaffected) |
| **Spherical** | `sqrt(x² + y² + z²)` | X, Y, Z |

**Constraint Application:**
```cpp
// Scale position to maintain direction while constraining distance
float targetDist = jlimit(minDist, maxDist, currentDist);
float scale = targetDist / currentDist;
// Cylindrical: x *= scale; y *= scale;
// Spherical: x *= scale; y *= scale; z *= scale;
```

**UI Controls (InputsTab):**
- **Constraint R: ON/OFF** - Toggle button (replaces Constraint X in non-Cartesian modes)
- **Range slider** - Double-thumbed WfsRangeSlider for min/max distance
- **Min/Max editors** - Direct numeric entry (0-50m range)
- Controls are dimmed when constraint is disabled

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputConstraintDistance` | 0/1 | Enable distance constraint |
| `inputConstraintDistanceMin` | 0-50m | Minimum allowed distance from origin |
| `inputConstraintDistanceMax` | 0-50m | Maximum allowed distance from origin |

**OSC Addresses:**
- `/wfs/input/constraintDistance <ID> <value>` (0/1)
- `/wfs/input/constraintDistanceMin <ID> <value>` (meters)
- `/wfs/input/constraintDistanceMax <ID> <value>` (meters)

**Visibility Rules:**
| Coord Mode | X/Y Buttons | Z Button | Distance Controls |
|------------|-------------|----------|-------------------|
| Cartesian | Visible | Visible | Hidden |
| Cylindrical | Hidden | Visible | Visible |
| Spherical | Hidden | Hidden | Visible |

**Snap Behavior:**
- Position snaps immediately when constraint is enabled
- Position snaps when switching to Cylindrical/Spherical mode with constraint active
- Applied to all input paths: joystick, map drag, text editors, OSC, keyboard, cluster movement

### Stage Shapes
Three stage shapes available, selected in SystemConfigTab:

| Shape | Parameters | Description |
|-------|------------|-------------|
| **Box** | Width, Depth, Height (m) | Rectangular stage |
| **Cylinder** | Diameter, Height (m) | Vertical cylinder with circular footprint |
| **Dome** | Diameter, Elevation (1°-360°) | Partial sphere, 180°=hemisphere, 360°=full sphere |

**Origin Offset**: Stage center is at (0,0,0) in the center-referenced system. Origin offsets move the coordinate origin relative to stage center:
- **originWidth** (X offset): 0 = centered, negative = left
- **originDepth** (Y offset): 0 = centered, negative = front/downstage
- **originHeight** (Z offset): 0 = floor level, positive = above floor

**Origin Presets**:
- **Front**: Origin at front-center of stage (typical for frontal setups)
- **Center Ground**: Origin at stage center, floor level (typical for surround/cylinder)
- **Center**: Origin at volumetric center of stage

When changing stage shape, origin automatically resets to Center Ground (0,0,0).

### WFSCalculationEngine
Calculates per input->output pair:
1. **Delay (ms)** - Time alignment based on path length difference
2. **Level (linear 0-1)** - Distance-based attenuation + angular attenuation
3. **HF Shelf attenuation (dB)** - Air absorption based on distance

### Listener Position Calculation
Each speaker has a virtual "listener" position used as reference for delay calculations:
```cpp
float orientationRad = orientation * (PI / 180.0f);
listenerX = speakerX + Hparallax * sin(orientationRad);
listenerY = speakerY - Hparallax * cos(orientationRad);
listenerZ = speakerZ + Vparallax;
```

### Delay Calculation
```cpp
inputToListener = distance3D(inputPosition, listenerPosition)
speakerToListener = distance3D(speakerPosition, listenerPosition)
delayMs = max(0, (inputToListener - speakerToListener) / 343.0f * 1000.0f)
```

### Level Calculation
```cpp
attenuationDb = inputAttenuation + inputDistanceAttenuation * inputToSpeaker * (outputDistAttenPercent / 100.0f)
level = pow(10.0f, attenuationDb / 20.0f) * angularAttenuation
```

### HF Air Absorption
- **Filter**: High shelf at 800 Hz, Q = 0.3
- **Attenuation**: `outputHFattenuation * inputToSpeaker` (dB/m x distance)
- One biquad filter per input->output pair in processor threads

### Angular Attenuation
Based on speaker orientation, pitch, angleOn, and angleOff:
- **Rear axis**: Direction opposite to where speaker points (orientation + 180)
- **angleOn**: Half-angle of the cone behind the speaker (around the rear axis) where inputs are fully reproduced (attenuation = 1.0)
- **angleOff**: Half-angle of the cone in front (around the facing direction) where inputs are muted (attenuation = 0.0)
- **Transition zone**: Linear interpolation between the two cones
- Only angleOn = 180 skips the calculation: any smaller angleOn still has its front mute cone (the shortcut used to fire from 90, re-audit 2026-09-29 F2)

```cpp
// Orientation 0 faces the audience (-Y), so the rear axis points upstage (+Y)
rearAxisX = -sin(orientationRad) * cos(pitchRad)
rearAxisY = cos(orientationRad) * cos(pitchRad)
rearAxisZ = sin(pitchRad)
angle = acos(dot(rearAxis, toInput))         // 0 = straight behind, pi = straight in front

// Zone-based attenuation
if (angle <= angleOn) return 1.0f;           // Full reproduction
muteAngle = pi - angleOff;
if (angle >= muteAngle) return 0.0f;         // Muted
return 1.0f - (angle - angleOn) / (muteAngle - angleOn);  // Transition
```

### Input Muting
- Per-input `inputMutes` parameter: ONE comma-separated string with one `0` (unmuted) or `1` (muted)
  token per output, e.g. `"0,1,0,0"` mutes this input on output 2 of 4. A missing token reads as unmuted.
- Its format lives in `WFSValueTreeState::normaliseMuteList`. The store's write interceptor fits every
  string write to the live output count and ignores a bare number (a number over the list used to unmute
  every output but the first). File merges, snapshot recall and undo write the list raw, so it can be
  longer than the live count; `setNumOutputChannels` keeps such a tail, except for the old grid's
  signature (exactly 128 entries, or 64 from before the cap was raised, longer than the previous count),
  whose entries for the outputs being added are cleared.
- One output: `WFSValueTreeState::setInputOutputMute`; OSC `/wfs/input/mutes <ID> <output> <0|1>`;
  MCP `input_set_output_mute`. The whole list: OSC `/wfs/input/mutes <ID> "<list>"` (QLab snapshot cues
  send this, quoted; with one output they use the one-output form, since a lone "1" is refused). A lone
  number over OSC is refused and logged. `/wfs/input/mutes` bypasses the OSC ingest coalescer so one-output
  edits on one input all arrive, in order, through its 256-slot FIFO.
- A muted routing goes down and up in a straight line over each device block (`spatcore/dsp/BlockGainRamp.h`, in both CPU algorithms), so a mute does not click. Once at 0 it is closed: not processed, its filter and smoother emptied, and it opens again in place. **A new per-route stage must be skipped and emptied with it.**
- Every way an assistant can leave a channel on no output that plays asks first (`tools/MuteTools.h`: `isSilent`, which counts an output that is switched off for the show as closed, and `tierByState`)

### Array Mute (session state, not a parameter)
One flag per output array (`Source/Parameters/ArrayMuteState.h`), held by `WFSValueTreeState`
**beside** the tree (`getArrayMutes()`), so it is never saved, never undoable and never in a
snapshot — like the reverb Mute Pre/Post. An output is silenced while the array it currently
belongs to is muted: moving a speaker into a muted array mutes it, moving it to Single unmutes it.
- **Audio**: `MainComponent::timerCallback` stores a 0 target into `outputAttenuationTargets` for
  those outputs, so the mute rides the 50 ms linear output-gain ramp (click-free) after the
  reverb-return mix — WFS and reverb are silenced together. Binaural is unaffected.
- **Cleared** by `replaceState` (project load) and `importOutputConfig`; deliberately **not** by an
  input snapshot recall, so a cue cannot unmute an array the operator muted mid-show.
- **Controls**: the Outputs tab's **Mute Array** button (next to the Array dropdown, disabled for
  Single outputs) and WFS Control 2's Array Adjust MUTE column. Tablet → desktop
  `/arrayAdjust/mute <array> <0/1>` (absolute, special-cased ahead of the `/arrayAdjust/` delta
  parser); desktop → tablets `/remote/array/mute <10> <10 × 0/1>` in the dump, after every change
  (coalesced through `OSCManager`'s AsyncUpdater, the sender included) and every 2 s (kept out of
  the Network Log). No `/wfs/` address, OSCQuery node or MCP tool — it is not show state.

### Tablet map: speakers + drawn shapes (`/remote/map/*`, additive, still v4)
`Source/Network/RemoteMapGeometry.h` builds the payloads (pure); `OSCManager` owns the state. All
coordinates origin-relative metres.
- `/remote/map/speakers ,iiii rev chunk chunkCount total` + n x `iifff` (number, array, x, y,
  orientation deg): the outputs `MapTab::drawOutputs` shows (single -> `outputMapVisible`, array member ->
  `outputArrayMapVisible`, absent = visible), <= 32 per chunk; an empty set is one chunk with total 0.
- `/remote/map/shapes ,ii rev count` + per shape one or more `/remote/map/shape ,iiiiiiifffs rev index part
  partCount closed colourARGB dashed lineWidth labelX labelY label` + k x `ff`: the outline flattened by
  the desktop (rectangle 4 points, ellipse 48), <= 80 points per part, label in part 0 (<= 96 UTF-8 bytes).
- `/remote/map/rev ,ii speakersRev shapesRev` closes every push and repeats every 2 s (quiet); a tablet
  that holds another revision sends `/remote/map/request ,i mask` (1 speakers, 2 shapes), answered to it
  alone, at most every 250 ms, no dump.
- Change detection only raises atomic dirty flags (output X/Y/orientation/array/map-visibility
  properties, Outputs children, anything under MapShapes); `RemoteMapFlushTimer` (150 ms) rebuilds the
  dirty payloads, bumps a set's revision only when its content changed and pushes the changed sets to
  every connected tablet. Revisions are seeded from the clock, so a restarted desktop never matches
  what a tablet still holds. Both sets ride the full dump (before the vis config).
- Mock section 13 (`remote_tablet_mock.py`) asserts the dump, the hidden output, the parts, datagram
  sizes, the repeat, the request and a live MCP output move.

### Sidelines (Edge Muting)
Automatic position-based muting when sources approach stage edges. Per-channel feature that prevents sound from "spilling" outside the intended performance area.

**Stage Shape Behavior:**
| Shape | Affected Edges | Detection Method |
|-------|---------------|------------------|
| **Box** | Left, Right, Upstage (back) | Min distance to any edge |
| **Cylinder/Dome** | Circular edge | Radial distance from center |

**Note:** Downstage edge (front toward audience) is NOT affected - sound naturally projects toward audience.

**Fringe Zone Logic:**
```
Total Fringe = inputSidelinesFringe (0.1-10.0m)

Distance from edge:
  > fringe        → Full signal (attenuation = 1.0)
  fringe/2 to fringe → Linear fade (0.0 to 1.0)
  0 to fringe/2   → Full mute (attenuation = 0.0)
  < 0 (outside)   → Full mute (attenuation = 0.0)
```

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputSidelinesActive` | 0/1 | Enable sidelines for this input |
| `inputSidelinesFringe` | 0.1-10.0 m | Total fringe zone width |

**OSC Addresses:**
- `/wfs/input/sidelinesEnable <ID> <value>` (0/1)
- `/wfs/input/sidelinesFringe <ID> <value>` (meters)

**Integration:**
- Applied as final linear multiplier in level calculation (after Live Source Tamer)
- UI controls in InputsTab Mutes sub-tab
- Recalculated at 50Hz when position or sidelines parameters change

### Height Factor
- `inputHeightFactor` (0-100%) scales Z contribution in distance calculations
- Affects delay and level calculations, NOT angular calculations
- Useful for situations where vertical distance should have less effect

### Update Rate
- MainComponent calls `recalculateMatrix()` at 50Hz via timer
- Smoothing constant (0.1) for exponential interpolation to avoid Doppler artifacts
- Listener/speaker positions cached, recalculated only on parameter change

### DSP Parameters Used
| Parameter | Section | Purpose |
|-----------|---------|---------|
| `outputPositionX/Y/Z` | Output Position | Speaker location |
| `outputOrientation` | Output Position | Speaker facing direction |
| `outputPitch` | Output Position | Speaker vertical angle |
| `outputHparallax` | Output Options | Horizontal listener offset |
| `outputVparallax` | Output Options | Vertical listener offset |
| `outputDistanceAttenPercent` | Output Options | Distance attenuation scaling |
| `outputHFattenuation` | Output Options | HF loss per meter (dB/m) |
| `outputAngleOn` | Output Options | Rear cone angle (full) |
| `outputAngleOff` | Output Options | Front cone angle (muted) |
| `inputPositionX/Y/Z` | Input Position | Source location |
| `inputAttenuation` | Input Attenuation | Base attenuation (dB) |
| `inputDistanceAttenuation` | Input Attenuation | Distance attenuation factor |
| `inputHeightFactor` | Input Position | Z scaling (0-100%) |
| `inputMutes` | Input Mutes | One 0/1 per output, comma-separated (see Input Muting) |
| `inputCommonAtten` | Input Attenuation | Common attenuation % (see below) |

### Common Attenuation
Prevents upstage sources from losing too much overall level by lifting all attenuations toward the minimum:
- **100%** = Keep full original attenuation (no lift applied)
- **0%** = Apply full lift (all outputs raised to match minimum attenuation)
- Formula: `adjustment = -minAttenuation * (1.0 - commonAttenFactor)`

### Flip X/Y/Z (Position Mirroring)
The flip feature mirrors input positions around the origin on selected axes, useful for symmetric setups.

**Implementation:**
- Applied BEFORE offset and LFO/AutomOtion in the position chain
- Position calculation order: Target → Speed Limit → Flip → Offset → LFO

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputFlipX` | 0/1 | Mirror X around origin |
| `inputFlipY` | 0/1 | Mirror Y around origin |
| `inputFlipZ` | 0/1 | Mirror Z around origin |

**Behavior:**
- Flip negates the position component (e.g., X=-2.5 becomes X=2.5)
- Keyboard nudge acts in opposite direction when flip is engaged
- Map grey dot shows flipped position with all transformations
- Affects WFSCalculationEngine, MapTab, InputsTab joystick/slider controls

### Input Speed Limiter
The InputSpeedLimiter provides smooth speed-limited movement for input positions with tanh-based acceleration/deceleration.

**Core File:** `Source/DSP/InputSpeedLimiter.h`

**Position Chain:**
```
Target Position (from OSC/UI/Tracking)
    ↓
InputSpeedLimiter.process(0.02f)  ← Speed limiting (50Hz)
    ↓
Flip Transformation
    ↓
Regular Offset (inputOffsetX/Y/Z)
    ↓
LFO + AutomOtion Offsets
    ↓
WFSCalculationEngine (distance calculations)
```

**Algorithm (Tanh Smoothing):**
```cpp
float normalizedDist = distance / (maxStep * 5.0f);  // 5.0 = tuning factor
float speedScale = std::tanh(normalizedDist) / normalizedDist;
float step = std::min(distance, maxStep * speedScale);
```

This provides:
- Natural acceleration from rest (soft start)
- Full speed when far from target
- Gradual deceleration when approaching target (soft stop)

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputMaxSpeedActive` | 0/1 | Enable speed limiting for this input |
| `inputMaxSpeed` | 0.01-20 m/s | Maximum movement speed |
| `inputPathModeActive` | 0/1 | Enable path mode (follow drawn path) |

**Path Mode:**
When enabled, the speed-limited marker follows the path drawn during drag operations instead of moving in a straight line to the target.

- **Waypoint capture:** During map drag, waypoints are captured at ~50Hz into a circular buffer (max 100 waypoints)
- **Immediate following:** The marker starts following waypoints immediately during drag, not after release
- **Constant speed:** Movement between waypoints uses constant speed (no deceleration) for smooth path following, and one tick passes as many of them as its step reaches: one a tick was half the speed of the hand
- **Given up** when the target changes by anything but the drag that drew the path (a cue, a recall, a typed value), and when the speed limit is switched off
- **Final deceleration:** Tanh smoothing is only applied when approaching the final target after all waypoints are consumed
- **Per-input toggle:** Path mode can be enabled/disabled independently for each input

**OSC Addresses:**
- `/wfs/input/maxSpeedActive <ID> <value>` (0/1)
- `/wfs/input/maxSpeed <ID> <value>` (m/s)
- `/wfs/input/pathModeActive <ID> <value>` (0/1)

**Integration:**
- Speed limiter runs at 50Hz in MainComponent timer callback
- Speed-limited positions passed to WFSCalculationEngine
- MapTab displays markers at speed-limited positions
- Hit-testing uses speed-limited positions for consistent interaction
- Waypoint callbacks wired from MapTab to InputSpeedLimiter in MainComponent

### LFO Processor (Position Modulation)
The LFOProcessor generates periodic position offsets for each input channel, creating automated movement effects.

**Architecture:**
- Runs at 50Hz (called from MainComponent timer callback)
- Per-input LFO state with independent parameters
- Outputs X/Y/Z position offsets added to base position + offset
- 500ms fade in/out when activating/deactivating

**Waveform Shapes** (all output -1 to +1, scaled by amplitude):
| Shape | Formula |
|-------|---------|
| Off | 0 |
| Sine | `-cos(2π × ramp)` |
| Square | `ramp < 0.5 ? -1 : 1` |
| Sawtooth | `2 × ramp - 1` |
| Triangle | `ramp < 0.5 ? 4×ramp - 1 : 3 - 4×ramp` |
| Keystone | Plateau at ends, ramp in middle (0.25 threshold) |
| Log | `2 × log10(20×ramp + 1) - 1` (normalized) |
| Exp | `pow(3, ramp×2) - 1` (normalized) |
| Random | Smooth ramp to new random target each period |

**Per-Axis Control:**
- Each axis (X/Y/Z) has independent: Shape, Rate multiplier, Amplitude, Phase offset
- Rate multiplier applies to main ramp: `axisRamp = mainRamp × rate + phase`
- Random shape picks new target independently when axis ramp wraps

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputLFOactive` | 0/1 | Enable LFO for this input |
| `inputLFOperiod` | 0.01-120s | Base period for one cycle |
| `inputLFOphase` | -180 to 180° | Global phase offset |
| `inputLFOshapeX/Y/Z` | 0-8 | Waveform shape per axis |
| `inputLFOrateX/Y/Z` | 0.01-100 | Rate multiplier per axis |
| `inputLFOamplitudeX/Y/Z` | 0-50m | Peak amplitude per axis |
| `inputLFOphaseX/Y/Z` | -180 to 180° | Phase offset per axis |

**UI Indicators (InputsTab LFO sub-tab):**
- Progress dial: Shows main ramp position (0→1) as rotating dot
- Output sliders: Bidirectional (-1 to +1) showing current normalized output per axis

### AutomOtion Processor (Programmed Position Movement)
The AutomOtionProcessor provides programmed point-to-point movement for input channel positions, enabling automated source movements.

**Core File:** `Source/Automation/AutomOtionProcessor.h`

**Movement Features:**
- **Coordinates**: Absolute (move to target) or Relative (offset from current)
- **Duration**: 0.1s to 3600s (1 hour)
- **Speed Profile**: 0% = constant speed, 100% = bell curve (gradual acceleration/deceleration)
- **Curve**: -100% to +100% bends path perpendicular to direction in XY plane (Z follows linear)
- **Stay/Return**: At end, stay at destination or return to origin

**Speed Profile Algorithm:**
```cpp
// Bell curve using cosine: (1 - cos(π * t)) / 2
float bellProgress = (1.0f - std::cos(PI * linearProgress)) / 2.0f;
float blend = speedProfile / 100.0f;
return linearProgress * (1.0f - blend) + bellProgress * blend;
```

**Curved Path Calculation:**
```cpp
// Perpendicular vector in XY plane (rotated 90° counter-clockwise)
perpX = -dy / pathLength2D;
perpY = dx / pathLength2D;

// Sine arc peaks at midpoint
arcFactor = sin(π * progress);
displacement = pathLength2D * 0.5f * |curve/100| * arcFactor * sign(curve);
```

**Audio Triggering:**
- **Trigger Mode**: Manual or Audio trigger toggle
- **Trigger Detection**: Short peak hold (5ms release) compared to threshold
- **Reset Detection**: RMS averaging (200ms window) compared to reset threshold
- **One-Shot Behavior**: Movement completes fully before any retriggering
- **Rearm Logic**: After movement completes + RMS drops below reset → rearm
- **Return Behavior**: Instant snap back (no animated return) when audio-triggered
- **Manual Override**: Start button works in audio mode, but waits for current movement

**Trigger State Machine:**
```
Stopped + Audio Mode:
  - If waitingForRearm && RMS < resetThreshold → triggerArmed = true
  - If triggerArmed && shortPeak > triggerThreshold → startMotion()

Playing → Completed:
  - If Return mode (audio trigger): instant snap back, waitingForRearm = true
  - If Return mode (manual): animated return phase
  - If Stay mode: keep final position, set waitingForRearm if audio mode
```

**Constraint**: AutomOtion only works when the input is not tracked: tracking on for the show, a protocol chosen, and the input's own button on (`isTrackingActive`, the same three as everywhere).

**A recall wins.** A snapshot recall that places an input ends its movement (`WFSFileManager::onBeforePositionRecall`), and opening a show ends all of them (`onBeforeShowOpens`): the next step would write over what was just read. Other position writes do not end one.

**Shared Position clusters go together.** An audio trigger on one member starts the cluster; tracking or a sampler on another member does not hold it back (a tracker writes the offset, which goes along); each step is copied to all the members (`propagateSharedClusterPosition`). Positions stop at the parameter's range.

**Global Controls:**
- Stop All / Pause All / Resume All buttons in InputsTab AutomOtion sub-tab

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputOtomoX/Y/Z` | -50 to 50m | Destination coordinates |
| `inputOtomoAbsoluteRelative` | 0/1 | 0=Absolute, 1=Relative |
| `inputOtomoStayReturn` | 0/1 | 0=Stay, 1=Return |
| `inputOtomoDuration` | 0.1-3600s | Movement duration |
| `inputOtomoSpeedProfile` | 0-100% | Speed curve (0=linear, 100=bell) |
| `inputOtomoCurve` | -100 to +100 | Path bend (-=left, +=right) |
| `inputOtomoTrigger` | 0/1 | 0=Manual, 1=Audio |
| `inputOtomoThreshold` | -92 to 0 dB | Audio trigger threshold |
| `inputOtomoReset` | -92 to 0 dB | Rearm threshold (RMS) |

**Integration:**
- Processor runs at 50Hz in MainComponent timer callback
- Audio levels collected from LiveSourceLevelDetector (shortPeak 5ms, RMS 200ms)
- Offsets combined with LFO offsets in WFSCalculationEngine
- Map visualization updates automatically via offset system

### Gyrophone (HF Directivity Rotation)
The Gyrophone feature rotates the HF directivity pattern like a Leslie speaker rotating horn, creating a "brightness swirl" effect.

**Mechanism:**
- Adds rotation offset to input's HF directivity calculation
- Does NOT affect the UI rotation dial display
- Full rotation (2π radians) completes over one LFO period
- Direction: -1 = anti-clockwise, 0 = off, 1 = clockwise

**Implementation:**
```cpp
// In LFOProcessor
if (gyrophone != 0) {
    gyrophoneOffsetRad = gyrophone * ramp * 2π * fadeLevel;
}

// In WFSCalculationEngine (during HF directivity calculation)
rotationRad = inputRotation + gyrophoneOffset;  // Combined rotation for HF calc
```

**Parameter:**
| Parameter | Values | Description |
|-----------|--------|-------------|
| `inputLFOgyrophone` | -1, 0, 1 | Rotation direction (anti-CW, off, CW) |

### Smooth Transition Ramping
WFSCalculationEngine implements smooth transitions for parameter changes that would otherwise cause audible artifacts:

**Minimal Latency Mode Toggle** (`inputMinimalLatency`):
- 1 second linear ramp when switching between Acoustic Precedence and Minimal Latency modes
- Compensates for the instantaneous delay offset change
- Prevents audible delay jumps

**Common Attenuation Changes** (`inputCommonAtten`):
- Ramp time proportional to change magnitude: 1% change = 0.01s, 100% change = 1.0s
- Compensates for the instantaneous level change
- Prevents audible level jumps

Both ramps are updated at 50Hz in `updateDelayModeRamps()` and applied during matrix calculation.

### Live Source Tamer
The Live Source Tamer (LS) reduces speaker levels near live sources (microphones) to prevent feedback and improve clarity. It combines fixed attenuation based on distance/shape with dynamic compression based on audio input levels.

**Core Files:**
- **LiveSourceLevelDetector.h** - Per-input audio level detection (peak envelope + RMS)
- **LiveSourceTamerEngine.h** - Control-rate engine calculating per-speaker LS gains

**Three Attenuation Components:**
1. **Fixed Attenuation** - Distance-based, determined by radius and shape curve
2. **Peak Compressor** - Fast envelope follower (1 sample attack, 100ms release) for transients
3. **Slow Compressor** - RMS averaging (200ms window) for sustained levels

**Activation Conditions:**
- `inputLSactive` must be true (master enable per input)
- Output must be within `inputLSradius` of input position
- `outputLSattenEnable` must be non-zero (per-output bypass)

**Shape Curves** (attenuation profile from center to edge):
| Shape | Formula | Behavior |
|-------|---------|----------|
| Linear | `1 - t` | Constant rate of change |
| Log | `1 - log10(1 + 9*t)` | Gradual near center, steep at edge |
| Square | `1 - t²` | Gradual near center, steep at edge |
| Sine | `0.5 + 0.5*cos(t*π)` | S-curve, smooth at both ends |

Where `t` = normalized distance (0 at center, 1 at edge).

**Gain Calculation:**
```cpp
shapeFactor = calculateShapeFactor(normalizedDistance, shape);  // 1.0 at center, 0.0 at edge
combinedAtten = fixedAttenLinear * peakGR * slowGR;
targetGain = 1.0 - shapeFactor * (1.0 - combinedAtten);
```

**Smooth Enable/Disable Transition:**
- 500ms ramp when enabling or disabling LS
- `rampProgress` goes 0→1 when enabling, 1→0 when disabling
- Final gain: `lsGain = 1.0 + ramp * (targetGain - 1.0)`
- Prevents audible clicks/jumps when toggling

**Level Detection (LiveSourceLevelDetector):**
- **Peak path**: `abs → envelope(1 sample attack, 100ms release) → dB → gainCalc → smooth(2ms/2ms)`
- **Slow path**: `RMS(200ms window) → dB → gainCalc → smooth(2ms/20ms)`
- Soft knee compression with 20dB knee width
- Thread-safe via `std::atomic` for cross-thread communication

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputLSactive` | 0/1 | Enable LS for this input |
| `inputLSradius` | 0.1-50m | Effect radius from input |
| `inputLSshape` | 0-3 | Shape curve (linear/log/square/sine) |
| `inputLSattenuation` | -60-0 dB | Fixed attenuation at center |
| `inputLSpeakThreshold` | -60-0 dB | Peak compressor threshold |
| `inputLSpeakRatio` | 1-20 | Peak compressor ratio |
| `inputLSslowThreshold` | -60-0 dB | Slow compressor threshold |
| `inputLSslowRatio` | 1-20 | Slow compressor ratio |
| `outputLSattenEnable` | 0/1 | Per-output LS bypass |

**Integration:**
- Level detection runs on audio thread (per-sample processing)
- LS engine runs at 50Hz in MainComponent timer callback
- LS gains applied in WFSCalculationEngine during level calculation
- Visualization updates show combined attenuation in InputVisualisationComponent

### Floor Reflections
Floor Reflections (FR) simulate sound bouncing off the floor plane (z=0), creating a secondary reflected signal for each input/output pair.

**Core Files:**
- **WFSBiquadFilter.h** - Generic biquad filter for low-cut and high-shelf
- **WFSCalculationEngine.h/cpp** - FR matrix calculation (delay, level, HF)
- **InputBufferProcessor.h** - Per-input FR signal processing
- **OutputBufferProcessor.h** - Per-output FR signal processing

**Signal Flow:**
```
Input Audio
    |
    +---> Direct Path (existing)
    |         +--> delay --> HF air absorption filter --> level --> Sum to output
    |
    +---> FR Path (only if inputFRactive && z>0 && outputFRenable)
              +--> FR Low-Cut Filter (per-input, removes rumble)
              +--> FR High-Shelf Filter (per-input, simulates floor absorption)
              +--> frDelay + diffusionJitter --> FR HF filter --> frLevel --> Sum to output
```

**Reflected Position Calculation:**
```cpp
// Mirror source across floor plane (z=0)
Position reflected = { inputPos.x, inputPos.y, -inputPos.z };
```
When z ≤ 0, no reflection is generated (source is at or below floor).

**FR Delay Calculation:**
```cpp
float reflectedToListener = distance3D(reflectedPos, listenerPos);
float speakerToListener = distance3D(speakerPos, listenerPos);
float reflectedDelayMs = (reflectedToListener - speakerToListener) / speedOfSound * 1000.0f;
float frExtraDelayMs = reflectedDelayMs - directDelayMs;  // Extra delay beyond direct
```

**FR Level Calculation:**
```cpp
float reflectedToSpeaker = distance3D(reflectedPos, speakerPos);
float directDistance = distance3D(inputPos, speakerPos);
float distanceRatio = reflectedToSpeaker / directDistance;
float distanceAttenDb = -20.0f * log10(distanceRatio);  // Inverse square law
float totalFRAttenDb = inputFRattenuation + distanceAttenDb;
float frLevel = pow(10.0f, totalFRAttenDb / 20.0f) * angularAttenuation;
```

**FR HF Attenuation:**
FR signal passes through BOTH:
1. FR-specific filters (low-cut, high-shelf) - per input, shared across outputs
2. Existing air absorption filter with extra attenuation for longer path

**Time-Varying Diffusion (Floor Roughness Simulation):**
```cpp
// Per-output jitter state with smoothing (~50Hz update rate)
float maxJitterMs = diffusionPercent * 0.05f;  // 5ms max at 100%
float noiseTarget = random(-maxJitter, +maxJitter);
noiseState += (noiseTarget - noiseState) * 0.05f;  // Smooth transition
totalFRDelay = directDelay + frExtraDelay + noiseState;
```

**Activation Conditions:**
- `inputFRactive` = 1 (per-input enable)
- Source z > 0 (above floor)
- `outputFRenable` = 1 (per-output enable)
- Direct signal level > 0 (not muted)

**Parameters:**
| Parameter | Range | Description |
|-----------|-------|-------------|
| `inputFRactive` | 0/1 | Enable FR for this input |
| `inputFRattenuation` | -60 to 0 dB | Base FR attenuation |
| `inputFRlowCutActive` | 0/1 | Enable low-cut filter |
| `inputFRlowCutFreq` | 20-20000 Hz | Low-cut frequency |
| `inputFRhighShelfActive` | 0/1 | Enable high-shelf filter |
| `inputFRhighShelfFreq` | 20-20000 Hz | High-shelf frequency |
| `inputFRhighShelfGain` | -24 to 0 dB | High-shelf attenuation |
| `inputFRhighShelfSlope` | 0.1-0.9 | High-shelf transition slope |
| `inputFRdiffusion` | 0-100% | Floor roughness (jitter amount) |
| `outputFRenable` | 0/1 | Per-output FR bypass |

**Integration:**
- FR matrices (frDelayTimesMs, frLevels, frHFAttenuationDb) calculated at 50Hz
- FR filter parameters updated from ValueTree at 50Hz
- Both InputBufferAlgorithm and OutputBufferAlgorithm support FR
- FR and direct signals summed per output

### Stereo Pair Input Channels + Stable Channel Numbers
Every `<Input>` node carries a **1-based channel number** (its `id` property) and a **per-channel
type** (`inputChannelType`: `"mono"`/`"stereo"`, absent = mono; max 8 stereo). The number is the
external address (OSC `/wfs/input/{N}`, snapshots, QLab cues, DAW plug-in `inputId`, MCP
`input_id`, ADM object id); the child index ("slot") is the internal dense key. **Tree order =
the user's display order**: mono and stereo channels interleave freely. The number becomes
**permanent — never renumbered again — the instant anything outside the channel list could have
observed it**; before that it is recompacted to `slot + 1` after every structural edit, so a
brand-new project cannot end up showing "#21" wedged between "#1" and "#2". See *Fresh-session
compaction* below for the latch that separates the two regimes.
Composition is edited through the System Config "Mono Inputs" / "Stereo Inputs" counts (raising
a count APPENDS channels after the last one with number = highest+1; lowering it removes the LAST channels of that type in DISPLAY order — the bottom of the Arrange list, which the operator can see; `setNumInputChannels`, the blunt one-count entry point, removes by highest number instead and says so - it is the CONFIG-LOAD path now; MCP goes through the two hand-written count tools, which call setInputChannelCounts and so match the GUI exactly — once latched, their numbers retire as permanent gaps),
and arrangement through drag in the "Arrange…" dialog (`WFSValueTreeState::moveInputChannel`
moves the node AND its patch row together, and while unlatched the whole patch is then re-flowed
into a gapless diagonal in display order). There is deliberately NO user-facing type flip: the
channel's data (patch columns, width, decomposition) cannot meaningfully follow a type change.
Structural edits are stopped-only and NOT undoable (tree + patchData edit atomically; undo
history is cleared). Number→slot resolution: `WFSValueTreeState::getSlotForChannelNumber`
(linear scan; every wire/file boundary resolves through it — never `number - 1`). Legacy files:
`migrateInputChannelModel()` stamps types from the old `stereoInputChannels` tail split, then
removes the property; snapshot entries/scope are keyed by number on disk, ghost entries for
deleted numbers are kept across re-saves and apply again if the number is re-created. Each
stereo pair claims two CONSECUTIVE hardware inputs (patch row capacity 2, lower column = L),
deliberately NOT aligned to the interface's odd/even pairs — a pair may legitimately start on
hardware input 11, and forcing alignment would leave holes an operator has no way to fill — and
renders as **six render sources** — the channel's primary slot (slice 0) plus 5 derived slice slots
appended past the visible inputs. Spec: `Documentation/stereo-channel-handoff.md`.

**The system config carries an explicit channel inventory** — `<IO><InputChannelList><Ch n= type=/>`,
one entry per live channel in DISPLAY order, built by
`WFSValueTreeState::buildInputChannelInventory()` and consumed by `applyInputChannelInventory()`.
`inputChannels` is only a SUM: the mono/stereo split and the display order live on the `<Input>`
nodes, which are saved to `inputs.xml`, not `system.xml`. Without the inventory,
`applyConfigSection`'s `setNumInputChannels(sum)` rebuilt every channel as **mono** — and since
`patchData` rows are positional and DO load in file order, a stereo row's two hardware columns
landed on a mono channel. *Reload System Config* on its own was permanently wrong that way, and so
was any project whose `inputs.xml` was missing or unparseable (`loadCompleteConfig` continues past
that failure). Two counts would not have sufficed: mono and stereo interleave freely, so the
arrangement has to be recorded per channel, not tallied. The inventory is a **file artifact** —
derived at save time in `extractConfigSection()`, evicted from the live tree on load — so it cannot
desync from the nodes it describes; and like `channelNumbersUserOwned` it is **deliberately absent
from `createIOSection`**, because `ensureCompleteSchema` would otherwise back-fill an empty one onto
a legacy file and make absence ambiguous. Absent = legacy = fall back to the sum.

`mergeTreeRecursive` never removes a target child the source lacks, so the legacy sum path could
also leave a **ghost**: save 6 channels numbered 1,2,3,4,5,7, the dense guess makes 1..6, the merge
appends 7, and 6 survives as a default channel eating a render source and shifting every patch row
after it. `applyInputsSection` prunes those, under two guards — only when the config section had
**no** inventory, and only when the file's channel count **equals** what that section left behind.
That equality is the ghost's signature; unequal counts mean the two files disagree about the size of
the show (a system config saved on its own, say), and there the shorter file must not silently
delete the operator's channels.

**Position is not identity, and a load is refused when it would cross them.**
`mergeTreeRecursive` matches `<Input>` children by permanent **number**,
`applyInputChannelInventory` rebuilds the list by number (retyping a live channel to
whatever type the file's same-numbered channel has), and `patchData` rows land by
**position**. So loading a file whose (position ↔ number ↔ type) relation differs from
the session's crosses parameter sets by number and hardware inputs by slot, in opposite
directions at once — and a hand-rebuilt arrangement that looks identical is no protection,
because the merge never looks at position. That is what produced "mono channels with
stereo parameter sets" after a careful manual rebuild. It happens whatever the latch says:
a fresh session with dense numbers is exactly the reported case.

The **channel identity gate** answers it in three layers (`Source/Parameters/InputChannelIdentity.h`
is the pure model; `WFSFileManager` owns the preflights and the gate; `Source/gui/ChannelIdentityGate.h`
is the dialog side):
- `preflightChannelIdentity` / `preflightProjectChannelIdentity` / `preflightSnapshotChannelIdentity`
  read a file's channel identity **without applying it** (via the const, stateless
  `persistence.readTreeFromFile` — never `readFromXmlFile`, which poisons `lastError`) and
  classify the difference: identical → order only → *arrangement matches by position, numbers
  differ* → conflicting → no identity (pre-inventory file). `hardwareRelabel` is derived when
  the fingerprints (below) give a clean one-to-one match.
- **The gate inside the three import primitives** (`importSystemConfig`, `importInputConfig`,
  `importCompleteConfig` — every load path reaches one of them) **refuses** an unsafe load
  unless a `ScopedChannelIdentityBypass` is held or the GUI granted a one-shot
  `channelIdentityClearance` for that exact file. Refusal is loud: `lastError` and the log.
  Complete project loads check the **pair** (`system.xml` inventory vs `inputs.xml` nodes —
  the only thing that can go wrong there, and what "Store System Config" alone produces) and
  run their inner loads under a bypass. Order-only is safe for a system config (its own patch
  lands in file order) and for an inputs config only when rows are known to be aligned
  (`channelListFromInventory`); the `applyInputsSection` reorder loop then moves **row with
  node** (`moveInputChannelNodeAndRow`) instead of raw-moving the node — the raw move was
  right for a complete load and silently mis-patched every *Reload Input Config* after a drag.
- **The dialog** names every channel (`describeInputChannel`: `#12 "Kick" (mono)` — number
  first because it is the address, name quoted because "Mono 7" carries a per-type ordinal,
  not the number) and offers the fix that fits: **Take the file's numbers** (`assignInputChannelNumbersBySlot`,
  by position or by hardware fingerprint), **Rearrange first** (`reorderInputChannelsToNumbers`,
  latches first or the moves would recompact under it), **Load anyway** with the retype /
  remove / create / cross list, or Cancel. "Partial load of this order" means exactly: apply
  only the channel identity, never the file's parameters or patch. The Arrange window's
  **From file…** does the same standalone. Cue-driven snapshot recalls never block: a
  fingerprint mismatch is applied and reported (log, status bar, TTS from MIDI); the manual
  *Reload Snapshot* button gets the dialog.

**The hardware-input fingerprint** (`hwInputs="15,16"` on each `<Input>` in `inputs.xml` and
on each snapshot entry, from `getInputPatchHardwareInputs`) is a **guard, never a repatch
source**: it lets a file saved under one patching be recognised before it is applied to
another, and it is what the hardware-derived relabel matches on. Stamped into the saved copy,
evicted from the live tree after a load. Recall also stops being silent about ghost entries.

**The Arrange window states the regime.** Its hint switches on `areChannelNumbersUserOwned()`:
fresh — this order becomes the numbering and the patch is re-flowed to match; in use — numbers
are permanent, a drag moves node **and** patch row together so every channel keeps its
hardware inputs, and snapshots/cues/remotes keep pointing at the same channel. Reorder and
load felt like the same gesture and were not; the mess came from loading across a mismatch.

Self-test phases **I** (identity: identical / order-only / conflict refused / relabel by
position / inputs order-only keeps its row / pair mismatch / fingerprint / hardware relabel)
and **V** (a count reduction names the channel it removes) gate all of this; V was verified to
fail under the old highest-number prediction.

**Outputs have the same two identities** (`getOutputChannelNumber` / `getSlotForOutputNumber`,
section "Output channels" of `WFSValueTreeState.h`): `<Output id>` is a permanent number, the
place in the list is the slot, and `channelNumbersUserOwned` is the one latch for both families.
- **A per-output row (`inputMutes`, `reverbMutes`, `effectMutes`) has a column per output NUMBER**,
  in the tree, in files and snapshots, over OSC and MCP and in cues. Only `perOutputRowBySlot` and
  `perOutputRowWithSlots` go between a row and the slots; nothing else may index one.
- **The hardware patch follows the speaker, latched or not** (`moveOutputChannelNodeAndRow`). There
  is no re-flow for outputs: adding a speaker above another must not change its amplifier. A new
  output is patched by `OutputAutoPatch`.
- Lowering the count keeps the mute columns of the outputs that go; `removeOutputChannel` (the
  Arrange window, MCP) clears its column.
- **An output can be switched off for the show** (`outputEnabled` in its Channel section,
  `isOutputEnabled` / `setOutputEnabled`; absent = on). It is NOT a mute and writes none: the
  engine adds it to every mute row it reads (`mutesBySlot` in `recalculateMatrix`) and leaves it
  out of the `enabled` sets of `findNearestAmong`, so it is silent and no nearest speaker; the
  Map, `RemoteMapGeometry::collectSpeakers` and the input visualisation skip it. Not array-linked,
  while array propagation and mute writes still reach it. `applyOutputsSection` sets it to 1 for
  a file that does not carry it, because the merge keeps what a file does not say.
- `system.xml` carries `<OutputChannelList>`, for the same reason as `<InputChannelList>`. It is
  ignored when it disagrees with `outputChannels`: a version that does not know it carries it along.
- **Effects are the same again** (`getEffectChannelNumber` / `getSlotForEffectNumber`,
  `<EffectChannelList>`). The rows `effectFxSendLevels` / `effectFxSendOns` have a column per
  SOURCE effect number, their forced-off diagonal at the channel's own; the accessors
  (`getEffectFxSendOnFromEffect`, `readEffectSendRows`) take and give slots. What an input sends
  to an effect is kept on the effect and travels with it. A snapshot's `<Effect id>` and its
  `<EffectsScope>` are by number; in memory the scope's grid goes by slot, with a column past
  the slots for each number that is not live (`WFSFileManager::effectScopeColumn`), and
  `MainComponent::followEffectOrder` keeps it in step.
- Reverb nodes are still numbered by their place.
- Self-test: `WFS_TEST_CHANNEL_ORDER=1` (`Source/SelfTests/ChannelOrderSelfTest.h`).

**Three id spaces** (never conflate):
| Space | Range | Owns |
|---|---|---|
| channel NUMBER | 1..64; dense while unlatched, permanent with gaps once latched | OSC, QLab, DAW plugin, MCP, ADM, snapshots, UI labels |
| `inputChannel` slot | `[0, numInputChannels)`, dense | ValueTree child index, patch rows, engine per-channel arrays, Map iteration, meters |
| `renderSource` | `[0, numRenderSources)`, max 104 | WFS matrix rows, `patchedInputBuffer` channels, shared rings, GPU `numInputs` |

Slot layout is a pure function of the per-channel type vector (`spatcore/wfs/RenderSourceMap.h`),
read from the nodes in slot order: derived slices of stereo ordinal k (k-th stereo channel in
slot order) live at `numInputChannels + 5*k + (slice-1)`. Rebuild is config-time only
(`MainComponent::recomputeRenderSourceCount()`, from the channel-list change flow). The stereo
ordinal is valid precisely because structural edits are stopped-only and decomposer history
resets on prepare.

**Fresh-session compaction — `channelNumbersUserOwned`.** A persisted **one-way latch** on the
**`<IO>` node** (`WFSValueTreeState::getIOState()`; the identifier is declared in the
*Config > I/O Section* block of `WFSParameterIDs.h`, **not** the Stage block), modelled on the
`positionsUserOwned` precedent. Accessors `areChannelNumbersUserOwned()` /
`markChannelNumbersUserOwned()` are **non-const** (`getIOState()` is non-const, so a const
overload is impossible) and **message-thread only**; the marker is idempotent and cheap.
Compaction is `WFSValueTreeState::compactChannelNumbersToDisplayOrder()`.

- **Unlatched** — a brand-new session that has never been loaded, opened or addressed:
  `addInputChannel`, `removeInputChannel` and `moveInputChannel` each end with
  `if (! areChannelNumbersUserOwned()) compactChannelNumbersToDisplayOrder();`, renumbering every
  live channel to `slot + 1`. Nothing outside the list can hold a reference yet, so nothing can
  break, and the list reads 1..N in display order. Default names do **not** follow the number and
  the compaction never writes `inputName` — see *Default names* below.
  `setNumInputChannels` / `setInputChannelCounts` are pure loops over add/remove and therefore
  self-compact; `setInputChannelType` is deliberately not hooked *for numbers* — the patch re-flow
  below is.
- **Unlatched, the input patch re-flows too — `compactInputPatchToDisplayOrder()`.** It runs in the
  same `if (! areChannelNumbersUserOwned())` block as the number compaction at the tail of
  `addInputChannel` / `removeInputChannel` / `moveInputChannel`, **plus** at `setInputChannelType`.
  It walks the rows top to bottom handing out **consecutive** hardware input columns — two adjacent
  columns for a stereo row (lower = L), one for a mono row — so the patch is a strictly packed
  diagonal in display order with **no gaps and no odd/even alignment** to the interface's pairs. A
  pair may legitimately start on hardware input 11; N mono + M stereo channels always fit in exactly
  N + 2M inputs. It shares `channelNumbersUserOwned`: there is deliberately **no second,
  patch-specific ownership flag**, because a patch is fresh precisely when the numbers are, and two
  latches would let the pair disagree with no rule to resolve which one wins. Without the re-flow the
  numbers renumber cleanly while the patch keeps whatever columns creation order handed out — 8 monos,
  two stereo pairs, four more monos, then one of the new monos dragged between the pairs leaves Mono 9
  on hardware input 15 and Stereo 2 on 11+12, with holes at 11-14 that no operator action can close.
  The compaction **rebuilds `patchData` from the channel list and discards the stored rows entirely**.
  That is licensed by a call-graph property, not by luck: while unlatched, no operator click and no
  wire message has ever reached `patchData`. The only interactive writer is
  `PatchMatrixComponent::savePatchesToValueTree`, and every USER route into it (cell click, drag
  commit, keyboard/controller cell toggle, Unpatch All) first fires the matrix's
  `onBeforeUserPatchEdit` hook, which the app wires (input matrix only, in
  `MainComponent::openAudioInterfaceWindow()`) to `markChannelNumbersUserOwned ("input patch
  edit")` — so the latch lands **before** the write does, and merely *opening* the window no longer
  spends it. The matrix's programmatic saves (its reactions to channel-count changes) do not fire
  the hook: they re-derive rows the re-flow is about to overwrite anyway, and latching there would
  spend the latch on a refresh no operator authored. Every load path latches on success; MCP lists
  `patchData` under `ignored_parameters`; OSC has no patch address. **Anything future that authors
  a patch must latch first or the re-flow will eat it.** Rebuilding is also self-repairing and idempotent by construction: it
  fixes a stale row count and the ragged row lengths `insertInputPatchRow` leaves behind. The
  `setInputChannelType` asymmetry — patch hooked, numbers not — is deliberate: a type flip changes no
  channel's display position, so the number compaction there is a provable no-op, but it *does* change
  that row's capacity by one column, which shifts every column after it, so the patch is not invariant
  under it. The diagonal may legitimately run **past `activeHardwareInputs`**; `applyColsPolicy` widens
  `cols` and the matrix dims those columns. Clamping to the opened device would make the patch depend
  on which interface happened to be plugged in at edit time — the exact non-determinism the re-flow
  exists to remove. `insertInputPatchRow` / `moveInputPatchRow` / `removeInputPatchRow` are unchanged
  and still run: their result is deliberately overwritten while unlatched, and is the whole story once
  latched.
- **The re-flowed diagonal is a fixed point of the reconfiguration tail**, so the tail can neither
  perturb it nor emit a redundant write: `normalizeInputPatchRows` no-ops (both branches key on
  `rows.size() != total`, and the rebuild has already made those equal), `sanitizeMonoPatchRows`
  no-ops (its guard is `cols[c] == 1 && kept++ > 0` — post-increment, so a row's single 1 compares
  `0 > 0` = false) and `autoPatchStereoRightColumns` no-ops (guard `patchedCount != 1 -> continue`;
  a full pair is 2). Any change to one of those three guards must be re-checked against the diagonal,
  or the tail starts fighting the compaction on every structural edit.
- **Latched** — today's append-only permanent-number regime, unchanged in every detail.
- **Default names — per-type ordinals, independent of the number.**
  `getDefaultInputNameForType (stereo, ordinal)` gives "Mono n" / "Stereo n", counting monos and
  stereos separately in display order. Both shapes are **hard-coded English**: the name is
  persisted into the tree and into project files, so a localised default would silently rewrite a
  stored name on a language switch and the "is this still a default?" test would stop recognising
  names written under another language. `addInputChannel` stamps the new channel's name from the
  highest ordinal any live name of that **shape** already claims, +1 — never from the count of
  channels of that type, which after a latched delete (no resequence ever runs latched) or a
  `setInputChannelType` flip (which renames nothing) would reissue a name a live channel still
  carries. On a dense list of untouched defaults the two are the same value.
  `resequenceDefaultInputNames()` renumbers the defaults to match display order. A name counts as
  still-default only if it is "Input n" (legacy), "Mono n" or "Stereo n" with **any** n — testing
  against the one name a channel *would* have had would freeze every default the reorder displaced
  — so an operator-typed name is never touched. Its only production caller is the **Arrange…
  dialog's modal close callback** (`SystemConfigTab::openChannelListEditor`, which returns early
  when `areChannelNumbersUserOwned()`), deliberately once per arranging session rather than per
  structural edit: running it inside the compaction would clobber the names mid-drag. Legacy
  `getDefaultInputName` ("Input {index+1}", 0-based) has no live caller and survives only so that
  stored legacy names are still recognised as untouched defaults.
- **Latch triggers**, all one-way — the rule is *fresh until the numbers become durable or
  externally observed, never spent by merely looking*: any project/config **load**; any
  **project save** that persists numbering (`saveSystemConfig` — which the session-exit auto-save
  funnels through — and `saveInputConfig`); the **first actual input patch edit** (the matrix's
  `onBeforeUserPatchEdit`, see above — opening the patch window does NOT latch); **storing or
  recalling an input snapshot**; any incoming **OSC / ADM / Remote** message that addresses an
  input channel by number; a **Remote client completing its handshake**; **sending QLab cues**;
  any **MCP tool** addressing an input channel by number, including channel create/delete.
  Deliberately NOT triggers (changed 2026-08-24; they were before): selecting the **Inputs or
  Map tab**, opening the **Level Meter window**, and opening the **patch window** — display-only
  acts, and every structural edit refreshes their views through `handleChannelCountChange`.
  `markChannelNumbersUserOwned (reason)` takes a reason string and logs
  `"Channel numbers latched: <reason>"` once, on the actual fresh→owned transition — the latch
  used to be invisible, and a spent latch is indistinguishable from a broken re-flow without it.
  Network-thread ingress must latch at its existing
  message-thread handoff, never inline: the marker and the compaction both write ValueTree
  properties, which fire synchronous `valueTreePropertyChanged` dispatch through
  `TreeParameterStore`'s listener registry.
- **Backward compatibility — absent == false == fresh, and every load latches.** A session
  written by an older build has no such property; `replaceState` calls
  `markChannelNumbersUserOwned()` **after** `ensureCompleteSchema()` (which is what guarantees the
  `<IO>` node exists on an incomplete or scope-filtered load) and before `clearAllUndoHistories()`,
  so every pre-existing file behaves exactly as it did before this feature.
- **The property is deliberately absent from the schema template** (`createIOSection`).
  `ensureCompleteSchema()` back-fills template properties into every loaded tree, so a templated
  default would stamp `false` — "fresh, renumber at will" — onto a legacy file whose numbers OSC,
  QLab and the DAW plug-in already reference, and that file's correctness would then rest on the
  load path *also* latching a few lines later. Keeping it out of the template makes absence
  unambiguous and leaves `markChannelNumbersUserOwned()` the only writer. Same mechanism, same
  hazard, as the "`migrateInputChannelModel()` MUST precede `ensureCompleteSchema()`" ordering
  note in `replaceState`.
- **Inverted invalid-tree fallback (deliberate, differs from the precedent):**
  `areChannelNumbersUserOwned()` returns **true** when `getIOState()` is invalid, where
  `arePositionsUserOwned()` returns false. "Unowned" licenses rewriting every channel id, so
  malformed or half-built state must fall back to the permanent regime. Do not "fix" this.
- The compaction writes exactly two properties per channel and no others: the node's `id`, then
  the `inputTrackingID` on its `Position` child — and that one only while it still matches the old
  number, so a tracker mapping the user has pointed elsewhere stays put. The order is load-bearing:
  walking ascending, the list can transiently hold the same number twice, and writing the `id`
  first means the synchronous `valueTreePropertyChanged` that the tracking-id write fires resolves
  through `getSlotForChannelNumber`'s fast path onto the node just renumbered. Both are raw
  `setProperty`, never `setParameter`/`setInputParam`: a renumber is bookkeeping and must not carry
  undo entries, dirty-tracking or ownership latches, and the raw write also bypasses the ctor's
  numeric write-interceptor, whose `OSCParameterBounds` clamp would truncate tracking ids above 32
  on channels 33-64.

**Audio path:** `applyInputPatch` splits stereo rows into `stereoRawBuffer`; the decomposition
stage (`Source/DSP/StereoChannelManager.h`, sole writer of the channel's six `patchedInputBuffer`
slots) runs between the AutomOtion fade and the shared-ring publish, in both the WFS and
binaural-only paths. Slot convention: **slice 0 is the centre/anchor feed** — it renders at the
channel's own position, so its row doubles as the channel's reference row (Visualisation shows it).
Phase 0 backend is `spatcore::dsp::PassThroughStereoDecomposer` (slice 0 centre, active but silent;
slice 1 = L, slice 2 = R; zero latency); Phase 1 puts the crossover bass + centre content on
slice 0 behind the same interface. **Hard contract:** Σ slices ≡ L+R within −120 dBFS; inactive
slots cleared every block.

**Engine:** derived rows are computed inside the owning channel's iteration and SHARE its
`minDelay`, `commonAttenAdjustment` and mode/common-atten ramps — per-slice recompute of those
terms comb-filters. Slice geometry is pushed at 50 Hz via `setSliceGeometry()` and computed by the
header-only `Source/Helpers/StereoImageGeometry.h` (namespace `WFSStereoImage`), which the engine
feed and the Map's leg markers both call so the two can never disagree about where a leg is.

- **`inputStereoWidth` is METRES** — 0.0 to 50.0, default 4.0, the full L↔R distance between the
  pair's legs, so a slice at azimuth ±1 sits `width × 0.5` from the anchor. The channel's stored
  position (`inputPositionX/Y/Z`) is the **centre** of the pair; the legs are recomputed at 50 Hz
  and never persisted.
- **Spread direction** is still tangential — perpendicular to the origin→anchor bearing in XY —
  with `inputStereoAxisOffset` (INT, −179 to 180°, default 0 = automatic) rotating that axis.
  Positive is counter-clockwise viewed from above, the same convention as `inputRotation`; ±180 is
  an explicit L/R swap. The rotation is applied in the **world frame** and is deliberately NOT
  mirrored by `inputFlipX/Y`: a flip moves the anchor, the automatic axis already follows the moved
  anchor, and mirroring the offset on top of that would double-mirror.
- **Axis rate limit.** The origin→anchor bearing turns at `v/r`, so it is undefined at the origin
  and sweeps 180° over a few centimetres near it. `WFSStereoImage::followAxis()` chases the live
  bearing at no more than `kAxisMaxRateDegPerSec` (360 °/s, 7.2° per 50 Hz tick) on a **measured**
  interval, and assigns the target *exactly* whenever it is within one step — which is every tick
  at stage distances, so the axis is bit-identical to a build with no limiter and the width-0 null
  survives. An unprimed follower, and an anchor that moved more than `kAxisTeleportMetres` (1 m)
  in one tick, snap instead of gliding: a recall or a load did not travel there.
  **This replaced a hard freeze inside a 1 m disc**, which did not follow at all inside the disc
  and then snapped through the whole sweep at the exit. That was not the corner case it read as:
  `originDepthDefault` is `-stageDepth/2`, so on a default stage the disc — and the snap — sat at
  the downstage edge, where sources walk. Do not reintroduce a hold: a held axis is a
  discontinuity waiting for an exit. State is per channel and message-thread only
  (`MainComponent::stereoAxisState`, no locks — same discipline as `lfoOffsetCallback`).
- **`inputStereoAxisLock`** (INT 0/1, default 0) drops the automatic term entirely: the pair
  spreads along the fixed world axis turned by `inputStereoAxisOffset`, so the offset reads as an
  absolute bearing off house left/right and the image holds still while the source walks. Live on
  `/wfs/input/stereoAxisLock` (+ `/remoteInput/` twin), in the `stereo` snapshot scope group, on
  the Inputs tab beside the Axis dial, and on **L** on the Map for the selected pairs. While it is
  on the follower is pinned to the locked axis, so unlocking glides back under the rate limit
  instead of snapping. Not on the DAW plugin — that needs a `plugins-v*` release of its own.
- **Legs are deliberately NOT clamped** to the array, the stage or the position constraints. A wide
  pair on a small rig puts its legs outside the array, where the low-density array produces no
  focused source — documented behaviour the hover text states, not a case to silently correct.
  Clamping would make the dial's law depend on the rig, which is the coupling removed below.
- **The mapping reads no speaker positions at all.** The rule it replaces was `azimuth ±1 ×
  inputStereoWidth% × usable array X half-span`, and that proxy is one-dimensional: on a circular
  array of radius R the X extent is 2R, so 100% spread ±R regardless of where the source sat; on
  side/surround arrays running along Y it referenced an axis the arrays barely extend along; and on
  a straight array with every speaker at the same X the half-span is 0, so the width dial did
  nothing at any setting — a silent total failure with no error path. Metres have no such failure
  mode and behave identically on straight, curved, circular and side rigs.
- **No migration path exists or is wanted.** `inputStereoWidth` was introduced on this branch and
  has never shipped (no tag, no saved show, snapshot, scope template, QLab cue, MCP client or
  Android remote carries it), so the unit, type, range and default changed in place. Do not add a
  percent→metre converter or a version check.

A render-latency reference
(`setChannelIntrinsicLatency`, max-across-channels, term always ≥ 0) pre-aligns for the Phase-1
STFT latency and is provably zero in Phase 0. FR / Live Source Tamer / Gradient Maps / Sampler are
N/A for stereo channels (sub-tabs removed, engine rows forced off).

**Validation:** `offline-render --stereo-null` (width-0 stereo must hash bit-identical to two mono
channels at the same position) + the baselined `stereo` scenario; reconstruction-invariant tests in
`spatcore/tests/SpatcoreTests.cpp`; in-app structural self-test `WFS_TEST_CHANNEL_LIST=1`
(scripted append/delete-with-gap/reorder/budget sequence, PASS/FAIL lines in the session log,
must end "SELF-TEST RESULT: ALL PASS"). A channel's type has deliberately NO OSC address and is
never carried by snapshots (configuration, not show state; the obsolete `stereoInputChannels`
parameter is rejected on write); `inputStereoWidth` and `inputStereoAxisOffset` are fully live
(`/wfs/input/stereoWidth`, `/wfs/input/stereoAxisOffset`, plus the `/remoteInput/…` twins).

### Level Metering System
The Level Metering System provides real-time audio level visualization for input and output channels, with thread performance monitoring.

**Core Files:**
- **LevelMeteringManager.h** - Central manager for audio level collection and retrieval
- **LevelMeterWindow.h** - Floating window UI with meter bars and controls

**Features:**
- **Input meters** - Peak + RMS levels with peak hold for each input channel
- **Output meters** - Peak + RMS levels with peak hold for each output channel
- **Thread performance bars** - CPU usage percentage per processing thread
- **Solo buttons** - "S" toggle under each input meter (linked to binaural solo)
- **Visual Solo dropdown** - Select single input for contribution visualization
- **Clear Solo button** - Clear all binaural solo states

**Level Measurement:**
```cpp
struct LevelInfo {
    float peakDb;    // Current peak level in dB
    float rmsDb;     // Current RMS level in dB
};
```

**Thread Performance:**
```cpp
struct ThreadPerformance {
    float cpuPercent;           // CPU usage as percentage
    float microsecondsPerBlock; // Processing time per audio block
};
```

**Visual Solo Linking (Single Mode):**
- In Single mode, clicking "S" button also sets Visual Solo dropdown
- In Multi mode, Visual Solo dropdown remains independent
- Output meter highlighting only occurs in Single mode when Visual Solo is active

**Processing Algorithm Modes:**
| Mode | Threads | Performance Display |
|------|---------|---------------------|
| InputBuffer | Per-input threads | Bars under input meters |
| OutputBuffer | Per-output threads | Bars under output meters |

**Meter Window Access:**
- Button in SystemConfigTab: "Level Meter" button
- Metering enabled when window is visible, disabled when closed (saves CPU)

**UI Components:**
- **LevelMeterBar** - Vertical bar showing peak (line) + RMS (filled) with peak hold
- **ThreadPerformanceBar** - Horizontal bar showing CPU % with color coding
- **LevelMeterWindowContent** - Main content with meters, labels, and controls
- **LevelMeterWindow** - DocumentWindow container with dark mode support

**Color Coding:**
| Level | Color |
|-------|-------|
| < -12 dB | Green |
| -12 to -6 dB | Yellow |
| > -6 dB | Red |

| CPU % | Color |
|-------|-------|
| < 50% | Green |
| 50-80% | Yellow |
| > 80% | Red |

### Binaural Solo Monitoring
Binaural Solo Monitoring renders soloed inputs to headphones, simulating the spatial position of sources. Three render modes (`binauralRenderMode`, Binaural ValueTree node):

| Mode | Algorithm | Engine |
|------|-----------|--------|
| 0 — ORTF (legacy) | Virtual speaker pair, delay-and-sum (tables below) | App-side `BinauralProcessor` legacy path, byte-identical to pre-HRTF builds |
| 1 — Structural HRTF | Woodworth ITD + Brown–Duda head shadow + elevation notch; personalized via `binauralHeadRadius` | `spatcore/binaural/StructuralHrtfRenderer.h` |
| 2 — SOFA file | Measured HRIRs, partitioned FFT convolution; built-in SADIE II KU100 (`assets/SOFA`, copied beside the exe) or project files in `<project>/sofa/` (`binauralSofaFile`, IR-picker pattern) | `spatcore/binaural/SofaHrtfRenderer.h` + `SofaLoader.h` (vendored libmysofa + zlib subset, Z_PREFIXed) |

HRTF modes add: listener X offset + ear height (`binauralListenerX`/`binauralListenerHeight`), manual head orientation offsets from facing-origin (`binauralListenerYaw/Pitch/Roll`), a head-orientation source dropdown (`binauralHeadTrackerSource`, "manual" + future USB trackers via `Source/DSP/HeadTrackerManager.h` — tracker attitude bypasses the damped 50 Hz path, read per block through `spatcore/binaural/HeadOrientationSource.h`), and **spatialised reverb**: node returns are tapped post node-trim into multi-consumer rings and rendered as extra sources at their return positions, studio-preview only, balanced by `binauralReverbAttenuation`. Head-frame math and the shared engine live in `spatcore/binaural/` (BinauralTypes/HeadFrame/BinauralEngine), unit-tested in `spatcore/tests/SpatcoreTests.cpp`. The legacy mode below is unchanged:

**Webcam head tracking** (`tools/headtrack/`, see its README): a standalone plugin DLL (`wfs_headtrack.dll` — OpenCV capture + YuNet 5-landmark detection + head angles from eyes and nose), loaded through the versioned C ABI `spatcore/binaural/plugin/HeadTrackPluginApi.h` — the GPU-plugin split applied to CV so OpenCV never touches the app build. App side: `Source/DSP/CameraHeadTrackerSource.h` (dlopen + ABI check, zero-calibration by matrix pre-multiplication, per-angle 1-Euro filtering, 300 ms staleness → manual fallback; the camera is opened, closed and reopened on a thread of the source's own), registered by `HeadTrackerManager` as "Webcam"; camera opens on selection, releases on deselection; **Set Zero** button calibrates while looking at the stage. Camera index: `headtrackCameraIndex` in the machine-local settings file. Built by `tools/headtrack/build-headtrack-plugin.ps1/.sh` (CI compile-checks all 3 OSes; Windows release stages it + OpenCV runtime + model into the installer, all `skipifsourcedoesntexist`).

**Studio Preview Mode:**
When no inputs are soloed, all inputs are rendered through the binaural spatialization, providing a full spatial mix preview on headphones. This enables pre-production work without a full WFS speaker array (home studio, hotel, train, airport).

**Core Files:**
- **BinauralCalculationEngine.h** - Calculates delay, level, and HF for virtual speaker pair
- **BinauralProcessor.h** - Audio processor with delay lines and HF filters

**Virtual Speaker Configuration:**
| Parameter | Value | Description |
|-----------|-------|-------------|
| Speaker spacing | 20cm | ±10cm from listener center |
| Speaker angles | 45° | Left/right from front-facing axis |
| On angle | 135° | Full coverage zone (behind) |
| Off angle | 30° | Mute zone (in front) |
| HF attenuation | -0.3 dB/m | Air absorption simulation |

**User Controls (SystemConfigTab):**
| Control | Range | Default | Description |
|---------|-------|---------|-------------|
| Solo Mode | Single/Multi | Single | Single = one input, Multi = multiple inputs |
| Output Channel | Off, 1-2, 3-4, ... 127-128 | Off | First channel of stereo output pair |
| Listener Distance | 0.5-10m | 2m | Distance from origin |
| Listener Angle | -180° to +180° | 0° | Horizontal rotation |
| Binaural Level | -40 to 0 dB | 0 dB | Overall level offset |
| Binaural Delay | 0-100ms | 0ms | Additional delay offset |

**Solo Mode Behavior:**
- **Single mode**: Only one input can be soloed at a time; clicking "S" clears others
- **Multi mode**: Multiple inputs can be soloed simultaneously
- **No solos**: Full spatial mix rendered to binaural output (studio preview mode)

**Binaural Calculation:**
```cpp
struct BinauralOutput {
    float delayMs;          // Propagation delay
    float level;            // Linear attenuation (0-1)
    float hfAttenuationDb;  // High-frequency loss
};
struct BinauralPair {
    BinauralOutput left;
    BinauralOutput right;
};
```

**Delay Calculation:**
```cpp
float distanceToSpeaker = distance3D(inputPos, virtualSpeakerPos);
float delayMs = (distanceToSpeaker / 343.0f) * 1000.0f + binauralDelay;
```

**Angular Attenuation (Keystone Pattern):**
```cpp
// Calculate angle from speaker's rear axis to input
float angleFromRear = acos(dot(rearAxis, toInput));
if (angle <= onAngle) return 1.0f;    // Full signal
if (angle >= offAngle) return 0.0f;   // Muted
return (offAngle - angle) / (offAngle - onAngle);  // Linear transition
```

**HF Attenuation:**
```cpp
float hfDb = distanceToSpeaker * -0.3f;  // -0.3 dB/m
```

**BinauralProcessor Signal Flow:**
```
Soloed Input Audio
    |
    +--> Delay Line (Left) --> HF Shelf Filter --> Level --> Sum to Left Output
    |
    +--> Delay Line (Right) --> HF Shelf Filter --> Level --> Sum to Right Output
```

**Parameters (ValueTree):**
| Parameter | Type | Description |
|-----------|------|-------------|
| `binauralSoloMode` | int | 0=Single, 1=Multi |
| `binauralOutputChannel` | int | First output channel (-1=disabled) |
| `binauralListenerDistance` | float | Listener distance in meters |
| `binauralListenerAngle` | int | Listener rotation in degrees |
| `binauralAttenuation` | float | Level offset in dB |
| `binauralDelay` | float | Delay offset in ms |
| `inputSoloStates` | string | Comma-separated 0/1 per input |

**API Methods (WFSValueTreeState):**
```cpp
bool isInputSoloed(int inputIndex);
void setInputSoloed(int inputIndex, bool soloed);
void clearAllSoloStates();
int getBinauralSoloMode();  // 0=Single, 1=Multi
```

**Integration:**
- BinauralCalculationEngine uses WFSCalculationEngine for input composite positions
- BinauralProcessor runs after main WFS processing in MainComponent audio callback
- Solo buttons in InputsTab, LevelMeterWindow linked to same ValueTree state
- Clear Solo button in SystemConfigTab, LevelMeterWindow

---

### Reverb Channel Calculations
WFSCalculationEngine handles two additional matrix paths for reverb. Each is a
**full acoustic path** — delay, level and HF attenuation — exactly like the
direct input→output path, and **all three are applied to audio**.

**Input → Reverb Feed** (numInputs × numReverbs):
- Reverb feeds act like simplified outputs (spatial microphones)
- No parallax: `delayMs = inputToReverbFeed / speedOfSound * 1000.0f`
- Uses input's attenuation law (linear or inverse square)
- Receives common attenuation adjustment from outputs (but not included in minimum search)
- HF = `reverbHFdamping × distance` + input directivity shelf + gradient-map offset
- Muted when `inputMuteReverbSends = 1`

**Reverb Return → Output** (numReverbs × numOutputs):
- Reverb returns act like simplified inputs (ambient sources)
- Uses parallax: `delayMs = (returnToListener - speakerToListener) / speedOfSound * 1000.0f`
- Simple dB/m attenuation (no law switching)
- HF = `outputHFdamping × returnToSpeaker` (the speaker's damping; returns carry no directivity)
- Has its own `reverbCommonAtten` parameter (same 0-100% interpretation)
- Per-output mutes via `reverbMutes` array

**Return Position**: `returnPos = feedPos + returnOffset`

**Who consumes them.** Both legs run `spatcore/dsp/AcousticTap.h` — the same
(smoothed fractional delay-line read → 800 Hz/Q 0.3 air-absorption shelf → level,
accumulated) cell the direct path runs per (input, output) pair, factored out of
`InputBufferProcessor`'s inner loop so all three sites share one implementation.

| Leg | Consumer | Thread | Parallelism |
|---|---|---|---|
| input → feed | `spatcore/reverb/ReverbFeedThread.h` | its own realtime thread | across NODES (each worker owns one feed row + its cell column) |
| return → output | `spatcore/reverb/ReverbReturnProcessor.h` | audio callback | across OUTPUT CHANNELS (no scratch buffer, no shared-sample race) |

The feed taps at **device rate, before** the SR-ratio decimation, so fractional
delay resolution is full; the return taps **after** the upsample, for the same
reason. Delay lines are 1 s per source / per node. A cell whose HF damping is
effectively 0 dB skips the biquad rather than running it at unity — which keeps
the default case cheap AND keeps it bit-exact against the plain gain matrix this
replaced (`testAcousticTapNullIdentity` in `spatcore/tests/SpatcoreTests.cpp`).

Until 2026-08-28 **only the levels were consumed**: `ReverbFeedThread` summed a
flat gain, the return was one scalar `addWithMultiply` per (node, speaker), and
`getReverbOutputDelayTimesMs()` / `getReverbOutputHFAttenuationDb()` had zero
call sites while the input-side twins were read only by the Visualisation
sub-tab and the tablet mirror. So `reverbHFdamping`, `reverbDelayLatency` and
`reverbMiniLatencyEnable` were live in the GUI, OSC, OSCQuery, Stream Deck and
MCP and did nothing to audio, and the Visualisation reverb delay/HF bars drew
values the engine never applied. `reverbLSenable` (Live Source attenuation on
reverb feeds) was in the same state and was **removed** rather than wired: the
Tamer's gains are per (input, speaker) and never reached the feed matrix, and a
node near a live mic is a placement problem, not a gain problem. Per-output
`outputLSattenEnable` is untouched. `inputReverbSend` — an OSC-addressable dB
level with no ValueTree writer, superseded by the `inputMuteReverbSends` toggle
— went with it; every input feeds every node, shaped only by geometry.

### Reverb System (Complete — GUI, Parameters & DSP)
The reverb system is fully implemented across 4 sub-tabs with complete DSP processing, including 3 algorithm types, pre/post processing, and parallel per-node computation.

**Signal Flow:**
```
Input Audio → Feed Routing (delay + air absorption + level, ReverbFeedThread)
  → Pre-EQ (per-channel, 4-band parametric)
  → Pre-Compressor (global, ReverbPreProcessor)
  → Algorithm (SDN/FDN/IR — parallel per-node via AudioParallelFor)
  → Post-EQ (global, 4-band parametric)
  → Post-Expander (global, sidechain-keyed, ReverbPostProcessor)
  → Return Routing (delay + air absorption + level, ReverbReturnProcessor) → Output Mix
```

**ReverbEngine** owns the full chain: PreProcessor → Algorithm → PostProcessor. It runs on the audio thread, called from MainComponent's `getNextAudioBlock()`. Algorithm switching uses a fade-out → swap → fade-in crossfade (~50ms each) to avoid clicks.

**Algorithm Types:**
- **SDN (type 0)** — Scattering Delay Network: N*(N-1) inter-node delay paths with Householder scattering matrix. Geometry-based delays from node positions. Decay via per-path biquad filters (3-band RT60). Diffusion via allpass chains per node.
- **FDN (type 1)** — Feedback Delay Network: 16 delay lines per node with Walsh-Hadamard feedback mixing. Co-prime delay lengths scaled by multiplier. 3-band decay filtering (low/mid/high RT60).
- **IR (type 2)** — Impulse Response convolution via juce::dsp::Convolution per node. Supports file loading, trim, and per-node enable.

**Parallelization (AudioParallelFor):**
All 3 algorithms support parallel per-node processing via a fork-join thread pool:
- Worker count: `min(hardware_concurrency() - 2, numNodes - 1)`, max 7
- FDN/IR: trivially parallel (independent per-node processing)
- SDN: **chunked** node-parallel. `readBasePos` is frozen at block start, and the block is swept in windows of C samples where C = `min over paths of min(D, MAX_DELAY − D)` using each path's *effective* delay (the shorter tap while crossfading). Within such a window no node can read a cell another node writes, so nodes are independent; C = 1 degenerates to the old per-sample lockstep. Bit-exact and worker-count invariant (verified by the `reverb-sdn` goldens). **The earlier claim that "minimum delay ~70 samples provides natural temporal separation" was wrong** — 70 < the 256-sample internal block, which is exactly why the naive node-parallel sweep was racy and got reverted in `c3e7ae2`; the bound above is what actually makes it safe.
  - **GPU (CUDA) mirrors this**, with one structural difference: `__syncthreads()` orders only a single block, so a chunk boundary must be a **kernel-launch** boundary. `sdn_process_nodes` runs `grid = numNodes, block = 32` (one block per node, spreading across SMs) and the host picks it per block from `SdnHostConfig::chunkSamplesForBlock`; the original `grid = 1` `sdn_process` lockstep is retained for geometries too tight for a parallel window, and for the pre-geometry state where every delay is still 1. Both kernels are bit-exact with each other and with the CPU. **HIP and Metal now carry the same reshape**: HIP in `c12f3b6` (it compiles `CudaSdnKernels.h` verbatim, so the port was almost entirely host-side) and Metal in `a2f1ae4` (`numNodes` threadgroups × 32 lanes). Both retain the lockstep path for tight geometry and both honour `WFS_SDN_NODE_PARALLEL=0` and `WFS_SDN_TRACE=1`.
- Calling thread participates in work (no idle main thread)

**Pre-Processing (ReverbPreProcessor):**
- 4-band parametric EQ per reverb channel (ReverbBiquadFilter: low-shelf, 2× peak, high-shelf)
- Global pre-compressor: RMS detection, variable knee, configurable attack/release/ratio/threshold

**Post-Processing (ReverbPostProcessor):**
- 4-band parametric EQ global (same filter topology as pre-EQ)
- Global post-expander: sidechain-keyed from pre-algorithm signal, variable knee, downward expansion

**Algorithm Sub-Tab (global parameters):**
- Algorithm selector: SDN (0), FDN (1), IR (2) — `reverbAlgoType`
- Decay section (SDN/FDN): RT60, RT60 Low/High multipliers, crossover frequencies, diffusion
- SDN-specific: inter-node delay scale
- FDN-specific: delay line size multiplier
- IR-specific: file load, trim, length, per-node toggle
- Wet level (always visible)

**Pre-Processing Sub-Tab (per-channel EQ + global compressor):**
- 4-band parametric EQ per reverb channel (reverbPreEQ* parameters)
- Pre-compressor (global): bypass, threshold, ratio, attack, release — WfsBasicDial controls

**Post-Processing Sub-Tab (global EQ + global expander):**
- 4-band parametric EQ global (reverbPostEQ* parameters)
- Post-expander (global): bypass, threshold, ratio, attack, release — WfsBasicDial controls

**ValueTree Structure:**
```
Reverbs
├── Reverb (id=1)          ← per-channel (Channel, Position, Feed, EQ, Return)
├── Reverb (id=2)          ← per-channel
├── ReverbAlgorithm        ← global algorithm params
├── ReverbPreComp          ← global pre-compressor params
├── ReverbPostEQ           ← global post-EQ params (with PostEQBand children)
└── ReverbPostExp          ← global post-expander params
```

**Important:** `getReverbState(channelIndex)` iterates by type (`Reverb`) to find the correct channel, since global sections are interleaved as siblings.

**OSC Paths:**
- Per-channel: `/wfs/reverb/<param> <ID> <value>` (e.g., `/wfs/reverb/preEQfreq 1 2 1000`)
- Global: `/wfs/config/reverb/<param> <value>` (e.g., `/wfs/config/reverb/rt60 1.5`)

### Input Visualisation Component
Real-time display of DSP matrix values in InputsTab "Visualisation" sub-tab:
- **Row 1 (Yellow)**: Delay times (0-350ms)
- **Row 2 (Pink)**: HF attenuation (-24 to 0 dB)
- **Row 3 (Blue)**: Level attenuation (-60 to 0 dB)

Features:
- One vertical slider per output channel + reverb feed
- Updates at 50Hz from WFSCalculationEngine
- Hover tooltips showing "Output X: value unit"
- Gap between output and reverb sections
- Adjusts to user-configured channel counts

---

## Network System (Source/Network/)

### OSC Communication
- **OSCManager** - Central coordinator for all OSC communication
- **OSCConnection** - Individual target connection (UDP/TCP transmission)
- **OSCReceiverWithSenderIP** - Custom UDP receiver exposing sender IP
- **OSCTCPReceiver** - TCP receiver for reliable connections
- **OSCMessageRouter** - Address pattern parsing and routing
- **OSCRateLimiter** - Message throttling with coalescing
- **OSCSerializer** - Header-only OSC message/bundle serialization for TCP transmission
- **OSCParser** - Header-only OSC message/bundle parsing for TCP reception

### TCP Implementation
Full bidirectional TCP support for OSC communication:

**TCP Reception (OSCTCPReceiver):**
- Multi-threaded server using `juce::StreamingSocket`
- Length-prefix framing (4-byte big-endian size before each OSC packet)
- Supports up to 16 simultaneous client connections
- Thread-safe client management with `CriticalSection`
- Async message posting to UI thread

**TCP Transmission (OSCConnection):**
- Uses `juce::StreamingSocket` for outbound connections
- Length-prefix framing matching receiver implementation
- 5 second connection timeout
- Thread-safe via `sendLock` mutex
- Automatic status update to `Disconnected` on send failure

**Framing Protocol:**
```
[4 bytes: big-endian length][N bytes: OSC message/bundle data]
```

### Logging System
- **OSCLogger** - Ring buffer storage for network messages (1000 entries max)
- **LogEntry** - Extended struct with IP, port, transport, protocol, rejected status
- Logging disabled by default to avoid background overhead

### Protocols
- **OSC** - Standard Open Sound Control
- **Remote** - Remote input control protocol
- **ADM-OSC** - Audio Definition Model (placeholder)
- **OSCQuery** - Parameter discovery server
- **PSN** - PosiStageNet tracking protocol (UDP port 56565)
- **RTTrP** - Real-Time Tracking Protocol (UDP port 24220)
- **QLab** - writes snapshot, sampler and LFO preset cues into QLab (port 53000, replies on 53001)
- **Go.dot** - writes the same cues into Go.dot in its own protocol (port 8010); see *Go.dot Export*

### Network Log Window Features
- Independent floating window (for second monitor)
- Master logging switch (disabled by default)
- Filter modes: Transport (UDP/TCP), Protocol, Client IP, Rejected
- Dynamic toggles based on protocols/IPs seen in log
- Color-coded rows by filter mode
- CSV export (filtered or all data)
- Auto-scroll with manual override

### Audio Interface and Patching Window (Source/gui/AudioInterfaceWindow.h/cpp)
Comprehensive audio device configuration and channel patching interface.

**Core Files:**
- **AudioInterfaceWindow.h/cpp** - Main window container with device settings
- **AudioPatchTab.h/cpp** - Input/Output patch tab components with test signal controls
- **spatcore/ui/patch/PatchMatrixComponent.{h,cpp}** - Scrollable patch matrix with visual patching. Shared, so XOA/Tight-WFS can build a patch UI without reimplementing the grid; `Source/gui/PatchMatrixComponent.h` + `PatchMatrixShim.cpp` are the app shim (a derived class plus a `PatchMatrixConfig` factory holding this app's schema, ColorScheme, LOC and TTS). The tabs and the window around it are deliberately NOT shared — see the changelog entry for why.
- **spatcore/io/TestSignalGenerator.h** - Test signal generation (pink noise, tone, sweep, dirac pulse). Lives in spatcore so the sibling apps can share it; `Source/DSP/TestSignalGenerator.h` is a `using`-alias shim. XOA has not adopted it yet — it still ships its own fork with a `SpeakerId` mode the shared class lacks (see XOA's `Documentation/XOA-AUDIO-DEVICE-AND-PATCH-HANDOFF.md`).

**Device layer (spatcore/io/):** the window and the audio callback both sit on `spatcore::io`.
- **DeviceHost** - device open/restore policy over a non-owned `juce::AudioDeviceManager&`. Every mutation writes an explicit channel mask with `useDefaultInput/OutputChannels` cleared — without which `AudioDeviceManager` silently discards the mask and substitutes `range(0, channelsNeeded)`. Also publishes the *opened* channel counts, which is what the matrix gates on.
- **DeviceIoCallback** - the audio callback, registered with `deviceManager.addAudioCallback`. Replaces `AudioAppComponent`'s `AudioSourcePlayer`, whose fixed `float* channels[128]` made every hardware channel from 128 up unreachable. Its buffer is indexed by **hardware channel**, which is what `applyInputPatch` / `applyOutputPatch` / the metering / the test tone already assumed.
- **HardwareIndexMap** - hardware channel → the compacted index the device callback actually uses (the callback arrays hold only enabled channels, packed).

**Window Structure:**
```
AudioInterfaceWindow
├── DeviceInfoBar - Shows current device/sample rate/buffer size
├── DeviceSettingsPanel - Device type, device, sample rate, buffer size controls
└── TabbedComponent
    ├── Input Patch Tab
    │   ├── Mode buttons (Scrolling | Patching)
    │   ├── Unpatch All button
    │   └── PatchMatrixComponent (WFS inputs → hardware inputs)
    └── Output Patch Tab
        ├── Mode buttons (Scrolling | Patching | Testing)
        ├── Unpatch All button
        ├── PatchMatrixComponent (WFS outputs → hardware outputs)
        └── TestSignalControlPanel (signal type, frequency, level, hold)
```

**Patch Matrix Modes:**
| Mode | Behavior |
|------|----------|
| Scrolling | Mouse drag scrolls viewport, no patching allowed |
| Patching | Click cell to patch/unpatch, drag diagonally for sequential 1:1 patches |
| Testing | Click header/row/cell to play test signal on that hardware channel |

**Visual Feedback:**
- **Patched cells** - Filled with WFS channel color
- **Unpatched channels** - Orange text in row headers
- **Active test channel** - Green highlight on header, row, and patch cell
- **Hover highlighting** - White overlay on hovered elements

**Test Signal Types:**
| Type | Description |
|------|-------------|
| Off | No signal |
| Pink Noise | Continuous pink noise |
| Tone | Sine wave at selected frequency (20-20kHz) |
| Sweep | Logarithmic 20Hz-20kHz sweep over 1s, 3s gap, repeats |
| Dirac Pulse | Single sample impulse, repeats every 1s |

**Test Signal Parameters:**
- **Level**: Default -40 dB, range -92 to 0 dB
- **Frequency**: 20-20000 Hz (for Tone mode)
- **Hold**: When enabled, signal continues until another channel clicked

**Safety Features:**
- Test signals stop when: switching tabs, closing window, changing mode, starting WFS processing
- Mode resets to Scrolling when exiting tab or window
- No auto-configuration when clicking in test mode (user must manually set signal type)
- **Every** signal type ramps up from silence over 500 ms, on start, on restart and on a type change. This is hearing protection, not polish — a rig under test can be pointed at someone's head at full system gain, and the ramp is what gives the operator time to stop a too-loud signal before it hurts. No type is exempt: the transient envelopes (Sweep, Dirac) and SpeakerId's burst declick ride **on top of** the ramp rather than replacing it, and any new type gets the same treatment. Regression-tested in `spatcore/tests/SpatcoreTests.cpp`.
- **The window is stopped-only.** Starting processing closes it, and while processing runs it cannot be reopened (status-bar message + TTS). Patching a live rig destroys speakers. Patch edits made while stopped are pushed to the audio thread when processing starts.
- A test click on a channel the device has not opened is refused **with a message naming the channel** — it used to return silently, which was indistinguishable from a tone that played and made no sound.

**Patch Data Storage (ValueTree):**
```
AudioPatch
├── InputPatch
│   ├── rows (WFS input count)
│   ├── cols (hardware columns shown — see the cols policy below)
│   ├── activeHardwareInputs (channels the device actually OPENED — gates patching/testing)
│   └── patchData ("1,0,0,0;0,1,0,0;..." semicolon-separated rows)
└── OutputPatch
    ├── rows (WFS output count)
    ├── cols / activeHardwareOutputs (same meaning)
    └── patchData (same format)
```

In `patchData` the **row index is the input SLOT** — the 0-based child index of the `<Input>` node,
**not** its permanent channel number, which once latched is neither dense nor in display order; the
**column index is a hardware input**, 0-based, displayed to the operator as `col + 1`. Rows are
uniform length immediately after a fresh-session re-flow, but rows written by older builds — and by
`insertInputPatchRow`, which leaves the row it inserts ragged against its neighbours — are not, so
every consumer must iterate `c < cols.size()` over the row it actually holds and never treat the
`cols` property as the length of any given row.

**A loaded patch is repaired before it reaches the audio path.**
`applyAudioPatchSection` is a bare `mergeTreeRecursive`: the file's `patchData` string replaces the
live one with no parse, no row-count check, no per-row capacity check and no column-uniqueness
check. `MainComponent::repairInputPatchAfterLoad()` is the fix-up pass, and the single definition of
its order — `normalizeInputPatchRows()` (row count vs the channel list) → `sanitizeMonoPatchRows()`
(a mono row keeps its lowest column) → `dedupeInputPatchColumns()` (one owner per hardware input,
lowest row wins) → `autoPatchStereoRightColumns()` (a stereo L with no R takes a free R). It runs
from **both** funnels: `handleChannelCountChange` and — this is the one that was missing —
`handleConfigReloaded`, immediately before `loadAudioPatches()`, which covers project open, snapshot
recall and the config-reloaded callback alike. Every step is idempotent and a provable no-op on a
re-flowed diagonal, so both call sites run it unconditionally.

Without that pass `loadAudioPatches` swallowed the damage silently: a duplicate column resolved
last-writer-wins into `inputPatchMap` while **both** rows kept it in `inputPatchPrimaryHw`, a row
past the live channel count was written and only filtered later in `applyInputPatch`, and a third
column on a row was dropped without trace. `dedupeInputPatchColumns` and `sanitizeMonoPatchRows` log
a warning naming the channel for every column they take away — a show's patch must never change
under the operator without a record of it. A half-patched stereo row is left half-patched (it is a
legal, displayed state — the yellow `[L3 R?]` badge) rather than stealing a column from a neighbour.

`cols` is not a constant: `applyColsPolicy` (`WFSValueTreeState.cpp`) sets it to
`clamp(64 .. maxHardwarePatchChannels=512)` of `max(64, device channel count, highest patched
channel + 1)`, so the matrix grows to the interface and never hides an existing patch.
`activeHardwareInputs/Outputs` are the **opened** counts from `DeviceHost`, not the channel-name
counts the device advertises — a channel that was never opened has no slot in the callback buffer,
so metering or testing it is silently impossible and showing it as available is a lie.

**Key Features:**
- Device settings automatically saved and restored on startup
- All available hardware channels automatically enabled when device changes — enforced by `DeviceHost` (explicit mask + `useDefault*Channels` cleared), which is what makes the request actually stick
- Patch matrices persist with project save/load
- Thread-safe test signal injection (after WFS processing in audio callback)
- Hardware channels are addressable up to 512. Nothing in the path is sized *below* that ceiling — the audio callback's buffer, `inputPatchMap` and the hardware-input peak meter (`LevelMeteringManager::MaxHardwareInputs`) all reach 512 — so raising the ceiling means revisiting those, not just the policy constant

---

## GUI Components (Source/gui/)

### Custom Sliders (Source/gui/sliders/)
- **WfsSliderBase** - Base class for all custom sliders, `handlePointer()` protected for derived classes
- **WfsStandardSlider** - Standard 0-1 range slider
- **WfsBidirectionalSlider** - Center-zero slider (-1 to 1 range)
- **WfsAutoCenterSlider** - Returns to center on mouse release, supports 50Hz timer-based polling via `onPositionPolled` callback
- **WfsWidthExpansionSlider** - For angle parameters
- **WfsRangeSlider** - Double-thumbed slider for min/max range selection (crossable thumbs)

### Other Custom Components
- **WfsJoystickComponent** - 2D XY control with auto-center
- **WfsBasicDial** - Rotary dial control
- **WfsRotationDial** - 360 degree rotation control
- **ChannelSelectorButton/Overlay** - Grid-based channel selector
- **EQDisplayComponent** - Interactive parametric EQ visualization

### Bidirectional Slider Usage
When using WfsBidirectionalSlider, formulas must account for -1 to 1 range:
- **Display**: `value = v * maxValue` (e.g., `v * 100.0f` for +/-100ms)
- **Set slider**: `v = value / maxValue` (e.g., `ms / 100.0f`)

---

## Color Scheme System (Source/gui/ColorScheme.h)

### Overview
Centralized theming system with three color schemes: Default (dark gray), OLED Black, and Light. Theme selection persists to XML configuration.

### Core Files
- **ColorScheme.h** - Palette struct, Manager singleton, theme definitions
- **WfsLookAndFeel.h** - Custom LookAndFeel for JUCE widget theming
- **MainComponent.cpp** - Theme change listener and repaint coordination

### Available Themes

| Theme | Background | Text | Description |
|-------|------------|------|-------------|
| Default | 0xFF1E1E1E | White | Dark gray theme (original) |
| OLED Black | 0xFF000000 | 0xFFE8E8E8 | Pure black for OLED displays |
| Light | 0xFFF5F5F5 | 0xFF212121 | Light theme for daytime use |

### Palette Colors

| Semantic Name | Purpose |
|---------------|---------|
| `background` | Main component backgrounds |
| `backgroundAlt` | Alternate/canvas backgrounds |
| `surfaceCard` | Card/panel surfaces |
| `chromeBackground` | Status bar, tab bar background |
| `chromeSurface` | Footer areas |
| `chromeDivider` | Separator lines |
| `textPrimary` | Primary text |
| `textSecondary` | Dimmed/secondary text |
| `textDisabled` | Disabled state text |
| `buttonNormal/Hover/Pressed` | Button states |
| `accentBlue/Red/Green` | Functional accent colors (same across themes) |
| `sliderTrackBg/sliderThumb` | Slider components |
| `listBackground/listSelection` | ListBox colors |
| `tabBackground/tabSelected` | Tab bar colors |

### Usage Pattern

**Accessing colors:**
```cpp
#include "ColorScheme.h"

// In paint() methods
g.fillAll(ColorScheme::get().background);
g.setColour(ColorScheme::get().textPrimary);
```

**Listening for theme changes:**
```cpp
class MyComponent : public ColorScheme::Manager::Listener
{
    MyComponent() {
        ColorScheme::Manager::getInstance().addListener(this);
    }

    void colorSchemeChanged() override {
        repaint();
    }
};
```

**Setting theme programmatically:**
```cpp
ColorScheme::Manager::getInstance().setTheme(1);  // 0=Default, 1=OLED, 2=Light
```

### WfsLookAndFeel Integration
Custom LookAndFeel that:
- Inherits from `juce::LookAndFeel_V4`
- Listens for color scheme changes
- Updates all JUCE widget colors (TextEditor, ComboBox, Slider, Label, etc.)
- Provides font methods for future multilingual support

**Setup in MainComponent:**
```cpp
wfsLookAndFeel = std::make_unique<WfsLookAndFeel>();
juce::LookAndFeel::setDefaultLookAndFeel(wfsLookAndFeel.get());
```

### Theme Persistence
Saved in XML configuration:
```xml
<Config>
  <ColorScheme>1</ColorScheme>  <!-- 0=Default, 1=OLED, 2=Light -->
</Config>
```

### UI Location
Theme selector in SystemConfigTab, third column under "UI" section header.

---

## Internationalization (i18n) System (Source/Localization/)

### Overview
The application supports multiple languages through a JSON-based localization system. All user-facing strings are externalized to translation files, enabling runtime language switching.

### Core Files
- **LocalizationManager.h/cpp** - Singleton manager for loading and retrieving localized strings
- **Resources/lang/*.json** - Translation files (one per language)

### Available Languages (9 total)
| Locale | Language | Native Name | File |
|--------|----------|-------------|------|
| en | English | English | en.json |
| fr | French | Français | fr.json |
| de | German | Deutsch | de.json |
| es | Spanish | Español | es.json |
| it | Italian | Italiano | it.json |
| pt | Portuguese | Português | pt.json |
| ja | Japanese | 日本語 | ja.json |
| zh | Chinese | 中文 | zh.json |
| ko | Korean | 한국어 | ko.json |

### LOC() Macro
Convenience macro for retrieving localized strings:
```cpp
#include "../Localization/LocalizationManager.h"

// Basic usage
label.setText(LOC("systemConfig.labels.showName"), juce::dontSendNotification);

// With parameter substitution
showStatus(LocalizationManager::getInstance().get(
    "systemConfig.messages.languageChanged",
    {{"language", selectedLanguage}}));
```

### JSON File Structure
Translation files use nested JSON with dot-notation keys:
```json
{
  "meta": {
    "language": "English",
    "locale": "en",
    "version": "1.0.0"
  },
  "common": {
    "ok": "OK",
    "cancel": "Cancel",
    "apply": "Apply"
  },
  "systemConfig": {
    "labels": {
      "showName": "Name:",
      "inputChannels": "Input Channels:"
    },
    "messages": {
      "configSaved": "Configuration saved.",
      "error": "Error: {error}"
    }
  }
}
```

### Key Sections in Translation Files
| Section | Purpose |
|---------|---------|
| `meta` | Language metadata (name, locale, version) |
| `common` | Shared strings (OK, Cancel, Yes, No, etc.) |
| `units` | Unit abbreviations (m, dB, ms, Hz, %) |
| `tabs` | Tab names |
| `statusBar` | Status bar labels |
| `systemConfig` | System Config tab strings |
| `inputs` | Inputs tab strings |
| `outputs` | Outputs tab strings |
| `reverbs` | Reverb tab strings |
| `network` | Network tab strings |
| `clusters` | Clusters tab strings |
| `map` | Map tab strings |
| `audioPatch` | Audio Interface window strings |
| `networkLog` | Network Log window strings |
| `arrayHelper` | Wizard of OutZ strings |
| `setAllInputs` | Set All Inputs window strings |
| `snapshotScope` | Snapshot Scope window strings |
| `eq` | EQ component strings |
| `accessibility` | Screen reader strings |

### Parameter Substitution
Strings can contain `{placeholder}` markers for dynamic values:
```cpp
// JSON: "languageChanged": "Language changed to: {language}"
LocalizationManager::getInstance().get(
    "systemConfig.messages.languageChanged",
    {{"language", "Français"}});
// Result: "Language changed to: Français"
```

### Language Selection
- **UI Location**: SystemConfigTab, third column under "UI" section, below Color Scheme
- **Dropdown**: Dynamically populated by scanning `Resources/lang/` directory
- **Display Names**: Native language names from `languageNames` map in SystemConfigTab
- **Persistence**: Saved to XML configuration, loaded on startup

### Adding New Strings
1. Add key to `Resources/lang/en.json` (English reference)
2. Add translations to all other language files
3. Use `LOC("section.subsection.key")` in code
4. For parameterized strings, use `LocalizationManager::getInstance().get()` with substitution map

### Implementation Notes
- Language files are loaded from `Resources/lang/` directory
- `getAvailableLanguages()` scans directory for `*.json` files
- Missing keys fall back to the key itself (visible as untranslated)
- Language change requires application restart for full effect (some UI elements cached at startup)
- **Exception — the translation-tier control explains itself.** The System Config **Translation** dropdown (tier: Minimal = prose only, Full = everything) has its help line, its two choice names and its confirmation message read through `LocalizationManager::getFullTier()`, which looks them up in `lang/full/<locale>.json` whatever tier is selected and falls back to `get()`. They are resolved when shown — the help line on each hover (`SystemConfigTab::helpTextFor`), the choices by `updateTranslationTierTexts()` after a language change — so the control a non-English speaker needs in order to set the level is never in English or in the previous language. Use `getFullTier()` for nothing else: it deliberately defeats the Minimal tier's "control surface stays English" rule. `updateTranslationTierTexts()` must re-select from `getCurrentTier()`, not from `ComboBox::getSelectedId()`, which reads 0 once `changeItemText` has made the shown text differ from its item's.

---

## Snapshot and Scope System (Source/Parameters/WFSFileManager.h, Source/gui/SnapshotScopeWindow.h)

### Overview
The snapshot system allows saving and recalling input AND effect channel configurations with precise control over which parameters and channels are included, using parameter-level, per-channel granularity. **One snapshot file carries both families** (effects plan revision 8, `Documentation/effects-channels-plan.md` §12.9): there is no separate effects snapshot, folder, MIDI table or OSC verb.

### Core Files
- **WFSFileManager.h/cpp** - File I/O and scope data structures (`ExtendedSnapshotScope`, `ScopeMatrix`, `ScopeItemTable`, `ScopeItem`), the input capture/apply loops
- **Parameters/EffectsSnapshotScope.h** - the effects half: `itemIdFor`, the coverage predicate, capture / apply / trim of an `<Effect>` entry
- **gui/snapshots/SnapshotSession.h** - the snapshot row's model and actions (store, reload, update, edit scope, delete, the session scope, the Scope window), one instance owned by MainComponent
- **gui/snapshots/SnapshotRow.h** - the row's seven controls, shown on the Inputs tab and on the Effects tab over the same session
- **SnapshotScopeWindow.h** - UI for editing scope (`ScopeGridComponent`, `ScopeChannelHeader`, `SnapshotScopeContent`), one grid per family behind a tab bar

### Snapshot Storage
Snapshots are stored as XML files in the project folder structure:
```
project_folder/
├── snapshots/
│   ├── inputs/         # Snapshots (*.xml) - inputs AND effects, one file each
│   └── outputs/        # Output snapshots (*.xml)
```

### SnapshotScope (Parameter-Level, Per-Channel)
Fine-grained control over individual parameters for each channel:

**Apply Modes:**
| Mode | Behavior |
|------|----------|
| **OnSave** | Filter parameters when saving snapshot (excluded params not stored) |
| **OnRecall** | Filter parameters when loading snapshot (excluded params not applied) |

**Data Structure:**
```cpp
struct ScopeMatrix {                                   // one family's grid
    const ScopeItemTable* table;                       // its items, section order, headings
    std::map<juce::String, bool> itemChannelStates;    // Key: "itemId_channelIndex", absent == included
};
struct ExtendedSnapshotScope {
    ApplyMode applyMode = ApplyMode::OnRecall;
    int midiChannel, midiNote;                         // on the file's ROOT
    ScopeMatrix inputs;                                // input items x input SLOTS
    ScopeMatrix effects;                               // effect items x DENSE effect indexes
};
```
The old input API (`isIncluded`, `setIncluded`, `getScopeItems()`, ...) survives as forwarders to
`inputs`; `isEquivalentTo (other, numInputs, numEffects)` and `initializeDefaults` cover both grids.

### Scope Items
Parameters are grouped into logical items for easier management. Each scope item contains related parameters:

> **A ScopeItem's `sectionId` is a DISPLAY grouping, not a data one.** The scope
> grid is built from it and it deliberately mirrors the **GUI tab layout**, not the
> ValueTree: `jitter` lives on `<Position>` but is shown under LFO, `reverbSends`
> lives on `<Mutes>` but is shown under Hackoustics, and `admMapping` lives on
> `<Position>` under a pseudo-section with no node of its own. The save/recall/trim
> loops therefore **do not filter on it** — `hasProperty` is the exact
> discriminator, because no paramId exists on two different `<Input>` child nodes.
> They used to match on `sectionId`, which silently skipped those three on *both*
> save and recall; being symmetric, no round-trip test could see it. If you add a
> paramId that lives on two nodes, this breaks — don't.

> **`<Channel>` is table-driven** (`channelSnapshotProperties()` in
> `WFSFileManager.cpp`). It is the only section that cannot use the generic loops:
> `inputName` must always be written whatever the scope says, and `inputSamplerActive`
> / `lightpadZoneId` are gated by an item filed under a different display section.
> It used to be three unrelated hand-written allowlists — extract, apply, trim —
> which failed differently in each direction when they drifted. Add a `<Channel>`
> property to the table, not to a call site. `inputSolo` is deliberately excluded
> (transient monitoring state), and so is `inputHiddenByCluster`: it is a cache of
> `(inputCluster, clusterInputsVisible)` that `ClustersTab` recomputes for every
> channel in a `callAsync` after any `inputCluster` write, so a recalled value is
> overwritten a message-loop tick later. Snapshotting the cluster toggle is the
> real fix and has not been done.

> **Old snapshots are inert w.r.t. new items.** The apply loop is guarded by
> `hasProperty`, so a snapshot stored before a property joined the table restores
> nothing for it. Only re-stored snapshots carry it. (`isIncluded` does default to
> `true` for an unknown item id, but that only affects what a *store* captures.)

| Section | Item ID | Display Name | Parameters |
|---------|---------|--------------|------------|
| **Channel** | `inputAttenuation` | Attenuation | `inputAttenuation` |
| **Channel** | `inputDelay` | Delay/Latency | `inputDelayLatency`, `inputMinimalLatency` |
| **Position** | `position` | Position (XYZ) | `inputPositionX/Y/Z`, `inputCoordinateMode` |
| **Position** | `offset` | Offset (XYZ) | `inputOffsetX/Y/Z` |
| **Position** | `constraints` | Constraints | All constraint params |
| **Position** | `flip` | Flip (XYZ) | `inputFlipX/Y/Z` |
| **Position** | `cluster` | Cluster | `inputCluster` |
| **Position** | `tracking` | Tracking | `inputTrackingActive/ID/Smooth` |
| **Position** | `speedLimit` | Speed Limit | `inputMaxSpeedActive`, `inputMaxSpeed` |
| **Position** | `pathMode` | Path Mode | `inputPathModeActive` |
| **Position** | `heightFactor` | Height Factor | `inputHeightFactor` |
| **Attenuation** | `attenuationLaw` | Attenuation Law | Law, distance atten, ratio |
| **Attenuation** | `commonAtten` | Common Atten | `inputCommonAtten` |
| **Directivity** | `directivity` | Directivity | Directivity, rotation, tilt |
| **Directivity** | `hfShelf` | HF Shelf | `inputHFshelf` |
| **LiveSourceTamer** | `lsEnable` | Enable | `inputLSactive` |
| **LiveSourceTamer** | `lsRadiusShape` | Radius/Shape | Radius, shape params |
| **LiveSourceTamer** | `lsFixedAtten` | Fixed Atten | `inputLSattenuation` |
| **LiveSourceTamer** | `lsPeakComp` | Peak Comp | Threshold, ratio |
| **LiveSourceTamer** | `lsSlowComp` | Slow Comp | Threshold, ratio |
| **Hackoustics** | `frEnable` | Enable | `inputFRactive` |
| **Hackoustics** | `frAttenuation` | Attenuation | `inputFRattenuation` |
| **Hackoustics** | `frLowCut` | Low Cut | Active, frequency |
| **Hackoustics** | `frHighShelf` | High Shelf | All high-shelf params |
| **Hackoustics** | `frDiffusion` | Diffusion | `inputFRdiffusion` |
| **Hackoustics** | `reverbSends` | Reverb Sends | `inputMuteReverbSends` |
| **LFO** | `lfoEnable` | Enable/Period | Active, period, phase, gyrophone |
| **LFO** | `lfoX/Y/Z` | LFO X/Y/Z | Shape, rate, amplitude, phase per axis |
| **LFO** | `jitter` | Jitter | `inputJitter` |
| **AutomOtion** | `otomoDestination` | Destination | X/Y/Z target, absolute/relative |
| **AutomOtion** | `otomoMovement` | Movement | Stay/return, duration, curve, speed |
| **AutomOtion** | `otomoAudioTrigger` | Audio Trigger | Trigger mode, thresholds |
| **Mutes** | `mutes` | Mutes | `inputMutes`, `inputMuteMacro` |
| **Mutes** | `sidelines` | Sidelines | Active, fringe |
| **Mutes** | `arrayAttens` | Array Attens | `inputArrayAtten1-10` |

### Effects Scope Items (`WFSFileManager::effectScopeTable`)

> **The effects grid cannot use the input rule.** `hasProperty` finds an input parameter's node
> because no input property lives on two `<Input>` children. On an `<Effect>` that holds for the
> eight FLAT nodes (Channel, Position, Feed, Return, AutomOtion, LFO, Chain, Sends) and fails for the
> modules: FxEq1/FxEq2 and FxDyn1/FxDyn2 repeat their names, bands and taps repeat theirs by index.
> So the table is a hybrid - property items over the flat nodes, one WHOLE-NODE item per module keyed
> by `ScopeItem::nodeType` - and every consumer (capture, apply, trim, the dirty tracker, the QLab
> export) resolves an item through `EffectsSnapshotScope::itemIdFor (childOfEffect, property)`.
> Apply writes only what the live node already has, children matched by type and id; the five packed
> rows go through `setEffectParameter` (the row guards, the fx diagonal); nothing propagates through
> a link group. Every effects item id starts with `fx`, so both families share the dirty tracker's
> key set. `effectName` is always carried; `effectSolo` and `effectOtomoPauseResume` are in no item
> (self-test phase Q walks every property of a live channel, bands and taps included).

| Section | Item ID | Covers |
|---------|---------|--------|
| **Effect** | `fxLevel` / `fxMute` / `fxLink` | attenuation, delay latency, minimal latency / mute / link group + link mode |
| **Position** | `fxPosition` / `fxReturnOffset` | position XYZ + coordinate mode / return offset XYZ |
| **Feed** | `fxFeed` | orientation, angles on/off, pitch, HF damping, feed min latency, distance atten % |
| **Return** | `fxReturnLaw` / `fxMutes` / `fxArrayAttens` | law, distance atten/ratio, common atten, HF shelf / `effectMutes`, macro, reverb sends / array trims 1-10 |
| **Chain** | `fxChain` | chain order, chain bypass |
| **Modules** | `fxDist` `fxEq1` `fxEq2` `fxDyn1` `fxDyn2` `fxMod` `fxPhaser` `fxTrem` `fxReverb` `fxDelay` `fxCrush` | the whole module node, bands and taps included |
| **Sends** | `fxSendsInputs` / `fxSendsEffects` | the two input-keyed rows / the two effect-keyed rows |
| **LFO** | `fxLfoEnable` / `fxLfoX` / `fxLfoY` / `fxLfoZ` | active, period, phase / shape, rate, amplitude, phase per axis |
| **AutomOtion** | `fxOtomoDestination` / `fxOtomoMovement` / `fxOtomoAudioTrigger` | as the input items, minus Stay/Return |

**Recall and undo.** A recall applies the `<Inputs>` block, then the `<Effects>` block; an `<Effect>`
whose id no live channel carries is skipped, reported and kept in the file. Each half writes into its
own tab's undo history (`ScopedUndoDomain` Input, then Effects, through the ACTIVE manager so
`ScopedUndoSuppression` still wins on MIDI / OSC recalls - never `getUndoManagerForDomain`, which
bypasses it).

### Sections
Input items are organized into these sections:
1. **Channel** - Basic input properties
2. **Position** - Location, offset, constraints, tracking
3. **Attenuation** - Distance attenuation settings
4. **Directivity** - Beam pattern and HF control
5. **LiveSourceTamer** - Feedback prevention settings
6. **Hackoustics** - Floor reflections settings
7. **LFO** - Position modulation oscillator
8. **AutomOtion** - Programmed movement
9. **Mutes** - Output muting and sidelines

### Scope Window UI Components

One window, two tabs (a `TabbedButtonBar`): **Inputs** and **Effects**, each a grid over its own
`ScopeMatrix`. The Inputs tab's snapshot row opens it on the Inputs grid, the Effects tab's on the
Effects grid (or switches the open window there). Everything above the grids - apply mode, QLab,
dirty tracking, templates, the MIDI trigger, OK / Update - belongs to the snapshot and is shared.

**ScopeGridComponent:**
- Scrollable grid with rows (scope items) and columns (channels)
- Section headers expandable/collapsible with triangle icon
- Cells show inclusion state: green (included), grey (excluded), striped (partial)
- Click cell to toggle single item/channel
- Click section header to toggle entire section
- Click item label to toggle item for all channels

**ScopeChannelHeader:**
- Fixed header row with channel numbers
- "ALL" button in corner toggles everything
- Click channel number to toggle entire channel

**Visual Feedback:**
| State | Appearance |
|-------|------------|
| All Included | Solid green fill |
| All Excluded | Grey fill with border |
| Partial | Green/grey diagonal stripes |

### API Usage

**Creating a snapshot with extended scope:**
```cpp
WFSFileManager::ExtendedSnapshotScope scope;
scope.initializeDefaults(numInputChannels);  // All items included
scope.applyMode = ExtendedSnapshotScope::ApplyMode::OnRecall;

// Exclude specific items for specific channels
scope.setIncluded("position", 0, false);     // Exclude position for ch 0
scope.setItemForAllChannels("lfoEnable", false, numChannels);  // Exclude LFO enable for all

fileManager.saveInputSnapshotWithExtendedScope("MySnapshot", scope);
```

**Loading a snapshot:**
```cpp
auto scope = fileManager.getExtendedSnapshotScope("MySnapshot");
fileManager.loadInputSnapshotWithExtendedScope("MySnapshot", scope);
```

**Querying inclusion:**
```cpp
bool included = scope.isIncluded("position", channelIndex);
bool paramIncluded = scope.isParameterIncluded(inputPositionX, channelIndex);
auto state = scope.getChannelState(channelIndex);  // AllIncluded/AllExcluded/Partial
```

### XML Format

**Snapshot file structure:**
```xml
<InputSnapshot version="2.0" name="MySnapshot" midiChannel="1" midiNote="60">
  <ExtendedScope applyMode="OnRecall"           <!-- "OnSave" | "OnRecall" -->
                 fullChannels="1,2"             <!-- 1-based, fully included -->
                 excludedChannels="3,4">        <!-- 1-based, fully excluded -->
    <PartialChannel index="2" excludedItems="position,lfoEnable"/>
    <!-- Channels absent from all three are fully included by default -->
  </ExtendedScope>
  <Inputs>
    <Input id="1">
      <Position x="1.5" y="2.0" z="0.5" coordinateMode="0"/>
      <!-- Parameters filtered by scope if applyMode=OnSave -->
    </Input>
    <!-- More inputs... -->
  </Inputs>
  <Effects>                                     <!-- only when the show has effects (then version="2.1") -->
    <Effect id="1">                             <!-- dense id -->
      <Channel effectName="..." .../> ... <FxEq2 ...><Band id="1" .../>...</FxEq2> ... <Sends .../>
    </Effect>
  </Effects>
</InputSnapshot>
```

The effects grid is a child of `<ExtendedScope>`: `<EffectsScope fullChannels excludedChannels>` with
`<PartialChannel index excludedItems>` children, keyed by dense effect id, written only while the
grid has a column to write. Absent = every effect item included, which is how every earlier file
reads. The columns are the live effects PLUS any ghost id the grid holds keys for: `<Effect>`
entries beyond the live count are carried over on re-store, so their exclusions are read up to
`maxEffectChannels` and written back with them, and a Store over an existing name carries the
previous file's ghost columns wherever the new scope is silent (an excluded effect stays excluded
across a count shrink and regrow). A scope TEMPLATE without `<EffectsScope>` leaves the effects
grid alone on load.

> `version` is written but read nowhere in `Source/`, so it cannot be used as a format switch.
> `fullChannels` is **write-only** — the deserializer relies on "absent = included" and never reads
> it back. Do not assume a written attribute round-trips.

**MIDI snapshot recall** (since 1.0.0beta42)

`midiChannel` (1–16) and `midiNote` (0–127) on the **root** element bind a snapshot to a MIDI note.
Absence of either attribute means unbound, which is how every pre-beta42 file reads back.

- **Root, not `<ExtendedScope>`**, for two reasons: `WFSFileManager::scanSnapshotMidiBindings()` can then
  build the whole-project index with `juce::XmlDocument::getDocumentElement(true)` — an outer-element-only
  parse, a few hundred bytes per file regardless of snapshot size — and scope **templates**, which share
  `serializeExtendedScope`, can never carry a note.
- **Trigger rule:** a note-on with velocity **strictly above 64** on a bound (channel, note) recalls the
  snapshot through the same scope-aware path as the *Reload Snapshot* button. Velocity ≤ 64, note-offs and
  velocity-0 note-ons are ignored outright. The same key is locked out for 250 ms.
- **Threading:** `MidiSnapshotTrigger::handleIncomingMidiMessage` (OS MIDI thread) only does a velocity
  test, one relaxed load from a 16×128 atomic table and one release-store of a packed `(ch<<8)|note` key.
  `MainComponent::timerCallback` (5 ms) polls `takePendingRecall()` and performs the recall on the message
  thread. Deliberately no `callAsync`: a recall costs tens of ms, so the single-slot park gives latest-wins
  coalescing instead of queueing reloads the operator has already moved past.
- **Device selection** is machine-local (`AppSettings::getMidiSnapshotInputId/Name`, stored in
  `WFS-DIY.settings`), chosen in *Audio Interface ▸ Device Settings* under the label
  **"MIDI snapshot recall:"**. Both identifier and name are stored because
  `juce::MidiDeviceInfo::identifier` is OS-formatted and not promised stable across reboots.
- **Scope of the connection:** this port is **snapshot recall only**. It is opened for *input* alone
  (`juce::MidiInput`, no `MidiOutput` anywhere in the path), the app never sends to it, and
  `handleIncomingMidiMessage` acts on nothing but qualifying note-ons — every other message type falls
  through untouched. ROLI Lightpad Blocks open their own ports independently via
  `roli_blocks_basics` and are unaffected; a Lightpad's port appears in this selector but must not be
  chosen, since on Windows a MIDI port cannot be opened twice.
- **Duplicates:** the scope editor refuses to save a binding another snapshot already claims (the
  *Update Snapshot Scope* button is hidden and a red label names the owner). A collision arriving on disk
  — copied file, hand-edited XML, restored backup — is resolved first-wins in file-name order with a
  logged warning.
- **Undo:** externally triggered recalls (MIDI and OSC) run under
  `TreeParameterStore::ScopedUndoSuppression` and create no undo entry, so a cue-driven show does not bury
  the operator's own edits. The *Reload Snapshot* button keeps its undo entry.

### QLab Export

The snapshot scope window offers a **Write to QLab** mode beside save/recall. When selected, storing a snapshot saves its XML file first and then exports its in-scope parameters as QLab network cues (the export re-reads the file it just saved, `SnapshotSession::update` / `storeNamed`).

**How it works:**
- The scope window has three mutually exclusive radio options: *When Saving*, *When Recalling*, and *Write to QLab*
- *Write to QLab* is only available when a QLab (or Go.dot, below) target is configured in the Network tab; the radio's text names which ("Write to QLab", "Write to Go.dot", "Write to QLab and Go.dot")
- The file is always saved; the export follows only a save that landed

**QLab cue structure:**
- A **Group cue** named "Snapshot \<name\>" in playlist mode (mode 6)
- Inside it, one **Network cue** per in-scope parameter/channel
- Each network cue sends an OSC message back to WFS to recall that parameter value
- Network cues are named descriptively: "Input \<id\> \<param name\> \<value\>\<unit\>" (e.g., "Input 1 Volume -6.0 dB")
- The effects half follows the inputs in the same group (`QLabCueBuilder::collectEffectCues`), each value in the shape the `/wfs/effect/` parser expects (`getEffectParamKind`: `<ID> <v>`, `<ID> <instance> <v>`, `<ID> <instance> <band> <v>`, `<ID> <tap> <v>`, `<ID> "<row>"`), named "Effect 2 EQ 2 Band 3 EQ Gain 5.5 dB"; about 275 cues per effect channel
- Compression ratios display as "1:\<value\>" (e.g., "Input 2 LS Ratio 1:4.0")

**Key files:**
- `Source/Network/QLabCueBuilder.h` — Builds `QLabCueSequence` (group + network cue messages)
- `Source/gui/SnapshotScopeWindow.h` — Scope window UI with QLab radio option
- `Source/gui/snapshots/SnapshotSession.h` — `store()` and `update()` handle exclusive save/QLab logic
- `Source/Network/OSCManager.h` — `sendToQLab()` sends the cue sequence with unique-ID-based move commands

**OSC flow (sendToQLab):**
1. Send group cue messages to QLab
2. Query `/cue/selected/uniqueID` on reply port 53001 to get the group's UUID
3. For each network cue: send creation messages, query unique ID, then `/move/<uuid>` into the group
4. Uses 30ms delays between steps for QLab processing

### Go.dot Export

A network target of protocol **Go.dot** (enum 10, default port 8010, Rx and Tx on) makes every QLab export also - or instead - go to Go.dot, the author's own cue player, in its own protocol. The contract is Go.dot's `docs/godot-authoring-protocol-0.1.md` (repository `go.dot`, sibling of this one); `Source/Network/GoDotProtocol.h` is WFS-DIY's half of it.

**What differs from QLab:**
- **One cue, many messages.** A Go.dot OSC cue sends all its messages in one tick, so a snapshot is ONE cue, not a playlist group of ~275 network cues per effect channel.
- **One datagram out, one answer back.** `/godot/cmd/cue/capture` carries WFS-DIY's root `/wfs` first (its sender, since 1.0.0beta57), then the cue's head (where it lands, its identifier, name) and its `address value` pairs; Go.dot answers `/godot/captured <id> created|updated|<reason>` to the device holding `/wfs`, on WFS-DIY's UDP receive port, even when another processor declared in Go.dot shares this computer (Go.dot's namespace draft §56.7). Needs Go.dot from 2026-10-17; an older one refuses the capture (`bad-value`). No thread, no reply port, no 30 ms pacing. A capture over 1200 bytes is sent as chunks (`GoDot::captureMessages`).
- **WFS-DIY keeps the cue's identifier** on the snapshot file's root (`godotCueId`, `godotLoadCueId`; `WFSFileManager::getSnapshotGoDotCueId`), so the next export UPDATES the same Go.dot cue. `saveInputSnapshotWithExtendedScope` carries both attributes over a re-save.
- **WFS-DIY declares itself** (`/godot/cmd/mount/declare "/wfs" <UDP rx port> <OSCQuery port> "WFS-DIY"`) on connect, when OSCQuery starts, and whenever the snapshot list changes (`OSCManager::notifySnapshotsChanged`). Go.dot then fetches the OSCQuery tree (`GET /wfs`) and offers it as cascaded menus in its OSC cue editor.
- **The addresses are the OSCQuery short form**, `/wfs/input/<n>/<name> <value>`, `/wfs/effect/<ID>/<name> [instance] [band|tap] <value>`, `/wfs/cluster/<n>/lfoPresetRecall <preset>` (accepted by `handleClusterLFOMessage` since this change), because Go.dot checks every cue against the tree it fetched. `GoDot::valueTypeTag` types a parameter by its bounds entry ("i"/"f") or "s"; the tree's input and effect nodes and the builder both use it, so they cannot disagree.

**The OSCQuery tree gained, for Go.dot's menus:** `/wfs/input/snapshot/load|store` (write-only, `s`, VALS = the snapshot names), `/wfs/effect/<ID>/<name>` (write-only, typed per `GoDot::effectTypeTags`), `/wfs/cluster/<n>/lfoPresetRecall` (write-only, `i`, 1..16, VALS = the stored presets). Input nodes are now typed by the parameter, never by the var.

**Key files:** `Source/Network/GoDotProtocol.h` (addresses, types, atoms, chunks, answers), `Source/Network/GoDotCueBuilder.h` (the four exports, sharing `QLabCueBuilder::forEachInScopeInputParameter` / `forEachEffectNode`), `OSCManager::sendToGoDot` / `declareToGoDot` / `handleGoDotAnswer`, `MainComponent::exportSnapshotToGoDot`. Bench without Go.dot: `tools/validation/control-replay/godot_mock.py` answers like Go.dot and checks each captured address against the fetched tree. Self-test: `WFS_TEST_MUTES_PERSIST` case M6d.

---

## Tracking System
Tracking is active only when ALL THREE conditions are true:
1. **Global toggle ON** - `trackingEnabled != 0`
2. **Protocol NOT disabled** - `trackingProtocol != 0` (1=OSC, 2=PSN, 3=RTTrP)
3. **Local input toggle ON** - Per-input `trackingActive` parameter

When tracking is active, joystick/remote control Offset X/Y/Z; otherwise Position X/Y/Z.

### Cluster Tracking Constraint
Only one input per cluster can have tracking enabled when global tracking is active.
- Enforced at ValueTree level in `WFSValueTreeState::enforceClusterTrackingConstraint()`
- Catches changes from all sources: UI, OSC, Remote protocol, file loading
- When a second input enables tracking in a cluster, the first is automatically disabled
- UI dialogs (InputsTab, NetworkTab) provide user-friendly warnings for interactive operations

---

## Clusters Tab (Source/gui/ClustersTab.h)
Manages groups of inputs with collective transformations:
- **10 cluster selector buttons** - Switch between clusters (greyed if empty)
- **Assigned inputs list** - Shows inputs in selected cluster (tracked input highlighted at top)
- **Reference mode** - First Input or Barycenter for transformation center
- **Position joystick + Z slider** - Move all inputs (or tracked input's offset)
- **Attenuation slider** - Relative dB change to all inputs in cluster
- **Rotation dial** - Rotate inputs around reference point in selected plane
- **Scale joystick** - Scale inputs relative to reference point
- **Plane selector** - XY, XZ, or YZ plane for rotation/scale operations

All controls use 50Hz timer-based updates with auto-centering behavior.

### `clusterInputOrder` — slot-keyed in memory, NUMBER-keyed on disk

The CSV that gives each cluster its member ordering is 0-based **slot** indices at
runtime, which is right for every live consumer (it indexes `<Inputs>` children
directly). It is **not** right on disk: the CSV is persisted in `system.xml` while
the slot space is defined by `inputs.xml`, so a load that reconciles the channel
list moves the slot space out from under a CSV written against the file's own.

That is not theoretical. `applyConfigSection` merges `<Clusters>` and only then
reconciles the inventory, so the CSV was half-rewritten: deletions ran
`remapClusterInputOrders` (against the wrong frame of reference) and the
display-order restore, a raw `moveChild`, did not remap at all. With Reference
Mode = *First Input* — the default — the first token picks the pivot for cluster
drag and rotate from the Map, OSC and the Remote, so a reloaded show pivoted
silently around the wrong source and re-saved the damage.

The file therefore carries permanent channel **numbers**, marked by
`<Clusters inputOrderKey="number">`, converted at the boundary by
`WFSValueTreeState::convertClusterOrders{SlotsToNumbers,NumbersToSlots}` — the
same shape as `serializeExtendedScope`/`deserializeExtendedScope`, which is proven
correct across a reorder. Load order matters and is load-bearing:

1. **Lift the CSVs off the file BEFORE the merge** (`applyConfigSection`). The live
   tree always carries `clusterInputOrder=""` on all ten clusters, so afterwards
   "the file had none" and "the file had empty" are indistinguishable.
2. **Materialise LAST**, at the tail of `applyInputsSection` — after its prune
   (which remaps) and its display-order restore (which does not) — and before
   `importInputConfig`'s `enforceAllSharedClusterInvariants()`, which reads the
   order. A system config loaded on its own flushes at the tail of
   `applyConfigSection` instead; the flush is idempotent so both may run.
3. `inputOrderKey` is **deliberately absent from `createClustersSection`**:
   `ensureCompleteSchema` back-fills template content into loaded trees and would
   stamp it onto legacy files, destroying the discriminator. Same rule, same
   hazard, as `channelNumbersUserOwned` and `InputChannelList`. Absent = legacy =
   slots, restored verbatim (correct, because by flush time the live slot space is
   the file's) and rewritten as numbers on the next save.

Do **not** try to discriminate legacy files on "does a token equal 0" — slot 0 is
a legitimate legacy token, and `"3,1,2"` is valid under both readings.
`exportCompleteConfig` writes the live tree verbatim and so stays slot-keyed with
no marker; that is self-consistent because `replaceState` swaps `<Clusters>` and
`<Inputs>` together, and it honours the marker if one is present anyway.

### Stage Bounds Constraint Enforcement
Both InputsTab and ClustersTab joystick/slider controls enforce stage bounds when constraint buttons are enabled:
- **Stage bounds**: Min = -origin, Max = stageSize - origin (per axis)
- **InputsTab**: Joystick checks `constraintXButton`/`constraintYButton`, Z slider checks `constraintZButton`
- **ClustersTab**: `applyPositionDelta()` checks each input's individual constraint parameters
- **Every gesture that moves the members of a cluster** (Map, tablet, Stream Deck, Clusters tab; drag, turn, scale) goes through `WFSConstraints::constrainPosition` for each member: its own constraints when they are on, nothing when they are off. Never the stage bounds for all, nor none.
- The first input of a cluster is `WFSValueTreeState::getFirstClusterMember`, which passes over an input that has left but is still in the stored order. Nothing else may read the first entry of `clusterInputOrder`.
- Constraints apply to total position (position + offset) when tracking is active

---

## Map Tab (Source/gui/MapTab.h)
Interactive 2D visualization of the WFS spatial layout:

### Display Elements
- **Grid** - 1m grid lines (dark gray)
- **Stage bounds** - White rectangle (Box) or circle (Cylinder/Dome) showing stage dimensions
- **Origin marker** - White crosshairs at coordinate origin (0,0)
- **Inputs** - Colored circles with channel numbers (interactive, draggable)
- **Outputs** - Trapezoid speaker icons with membrane, showing orientation, color-coded by array
- **Reverbs** - Purple diamond shapes
- **Clusters** - Boundary shapes around grouped inputs
- **Drawn shapes** - Outline-only visual aids drawn by the user (see Drawn Shapes below), under every marker

### Mouse Navigation
- **Mouse wheel** - Zoom in/out (centered on cursor)
- **Right-click drag** - Pan view
- **Left+Right drag** - Zoom (vertical movement)
- **Middle-click** - Reset view to fit stage
- **Left-click** - Select input (yellow ring)
- **Left-drag** - Move selected input position

### Touch Navigation
- **Single touch on input** - Drag input position
- **Single touch on barycenter** - Drag entire cluster
- **Two-finger drag** - Pan view
- **Three-finger drag** - Zoom (vertical movement)

### Secondary Touch (Two-Finger Gestures on Inputs)
When dragging an input with one finger, a second finger on empty space creates a "secondary touch":
- **Target selection** - Affects closest dragged input/cluster not already engaged
- **Pinch/stretch** - Adjusts Z value (ratio-based, or additive if Z near 0)
- **Rotation** - Adjusts inputRotation parameter
- **Visual feedback** - Grey reference line (initial vector) + white active line (current)

| Input State | Pinch/Stretch Effect | Rotation Effect |
|-------------|---------------------|-----------------|
| Tracked (no cluster) | Offset Z | inputRotation |
| Normal (no cluster) | Position Z | inputRotation |
| Tracked + Cluster | Cluster scale (XY) | Cluster rotation |
| Cluster reference | Cluster scale (XY) | Cluster rotation |
| Barycenter | Cluster scale (XY) | Cluster rotation |

Z constraint checking: When `inputConstraintZ` is ON, Z is limited to [0, stageHeight].

**Suspend toggle ("2nd Finger: ON/OFF")** - `secondaryTouchButton`, under Show Levels, sets `secondaryTouchSuspended`. The gate is in the touch `mouseDown` empty-area branch, after the reverb-mirror check and before `findClosestSecondaryTouchTarget` - the only place secondary touches are created - so it suspends every row of the table above plus the Shift stereo-image layer, while two-finger pan/zoom and reverb pair mirroring keep working. Suspending clears `activeSecondaryTouches`: a finger already down stays a `SecondaryTouch` TouchInfo but `applySecondaryTouch` finds nothing, so it is inert until lifted. Session-only (a plain member, never saved); the toggled state is the suspended one, drawn in the mute buttons' orange. WFS Control 2 has the same toggle on its map (a FAB that gates vector-control creation).

### Input Drag Behavior
Markers are drawn, hit and dragged at the STORED position: the flip comes after it, in the engine. A drag that starts from the flipped one jumps by twice X or Y.

Based on input state:
- **Normal input** - Updates Position X/Y
- **Tracked input** - Updates Offset X/Y (position unchanged)
- **Cluster reference** - Moves entire cluster (maintains geometry)
- **Tracked + reference** - Updates offset AND moves cluster members

Stage constraints (inputConstraintX/Y/Z) only enforced when enabled.

### Double-Tap Actions
- **Double-tap on input marker** - Clears position offsets (X, Y, Z) for that input
- **Double-tap on cluster barycenter** - Clears position offsets for all inputs in that cluster

### Long-Press Navigation (700-1200ms)
Long-press on any marker (without moving) navigates to the corresponding tab and selects the channel:
- **Input marker** - Opens Inputs tab, selects that input channel
- **Cluster barycenter** - Opens Clusters tab, selects that cluster
- **Output marker** - Opens Outputs tab, selects that output channel
- **Reverb marker** - Opens Reverb tab, selects that reverb channel

Requirements: release 700-1200 ms after the press (`longPressMinMs` / `longPressMaxMs`); holding longer cancels the action.
- **Movement** - the press must never leave `pressTolerance()` (5 px mouse, `max(10, 10 * uiScale)` px touch) from where it went down. `pointerPresses` latches `travelled` in `mouseDrag` (before the touch early return, so output and plain-reverb presses are covered) and checks the release point too, so a drag away and back still counts as a drag.
- **One pointer** - only the press that armed it (`pointerKey()` = source type + index; the mouse, a pen and the first finger all have index 0) can resolve it. It is refused when another pointer is already down (`Desktop::getNumDraggingMouseSources() > 1`) and cancelled when any pointer goes down during the hold (`Desktop::getMouseButtonClickCounter()` changed), a tap on one of the map's buttons included.
- **Cooldown** - no long press can arm within 3 s (`longPressCooldownMs`) of the last marker edit (`lastMarkerEditMs`, stamped by `noteMarkerEdited()`): a drag that left the tolerance, a second-finger edit, the release of the finger that held the marker for one, a double-click offset reset, or a wheel (stereo axis) / arrow-key / PageUp-Down / L edit of the selection. An edit made while a press is held also cancels that press. Grabbing a marker again to fine-tune it never leaves the map.
- `armLongPress()` / `finishLongPress()` are the only places that arm and resolve it (touch and mouse share them).

### Overlay Button Events
MapTab registers itself as a mouse listener on its overlay buttons (for the status-bar help in `mouseEnter`), so JUCE also hands it the buttons' presses, in button coordinates. `mouseDown`, `mouseDrag`, `mouseUp`, `mouseDoubleClick` and `mouseWheelMove` therefore start with `if (e.eventComponent != this) return;`; `mouseEnter`/`mouseExit` must keep accepting them. The overlay buttons also have `setWantsKeyboardFocus(false)`, so the arrow keys, PageUp/Down, L and Escape keep reaching the map after a click on one.

### Coordinate System
- Stage coordinates in meters, origin at (originWidth, originDepth)
- Screen Y-axis inverted (Y increases downward on screen, upward on stage)
- `stageToScreen()` / `screenToStage()` conversion functions

### Visual Styling
- HSL-based colors for markers (matching Android WFS Control app)
- Inputs: hue = (id * 360 / 32) % 360, saturation 0.9, lightness 0.6
- Arrays/Clusters: hue = (id * 360 / 10) % 360, saturation 0.7, lightness 0.7
- Selected input: Yellow highlight ring
- Locked input: Gray outer circle, red channel number
- LS radius: White circle with 10% opacity when active
- Height indicator: Small triangle when Z != 0

### Speaker Icon Design
Outputs displayed as trapezoid (keystone) shapes representing speakers:
- **Outer trapezoid** - Dark gray stroke, wide base at back, narrow tip pointing toward audience
- **Inner membrane triangle** - Color-filled, base aligned with trapezoid back corners
- **Dimensions** - Height 24px, back width 21px, front width 11px
- **Membrane** - Extends 55% from back toward front
- **Channel number** - Bold 12pt black text at triangle centroid
- **Colors** - Array color (HSL-based) when assigned, light gray when single (array 0)
- **Orientation** - 0 degrees points toward audience (up on screen)

### Drawn Shapes (visual aids)
Outline-only shapes the operator draws on the Map (stage edges, set pieces, zones). Never filled, never
audible, always drawn (`shapeEditor.paintShapes` right after `drawOriginMarker`, under every marker).
- **Model** - `Source/MapShapes/MapShapeData.h` (namespace `MapDrawing`; not `MapShapes`, which is the
  `WFSParameterIDs` node name and would be ambiguous under `using namespace WFSParameterIDs`). Types
  Rectangle / Ellipse / Polygon / Polyline (open). Geometry follows `GradientMap::Shape` exactly (centre
  in origin-relative metres, rotation deg, half-extent scale, shape-local vertices), so copies between
  the Map and a gradient map land in place with no conversion. Style per shape: colour, line width in
  SCREEN pixels (same at every zoom; dp on the tablet), dashed (dash max(4, 3w), gap max(3, 2w), shared
  with the tablet), label (top-centre of the outline's bounds). Caps: 256 shapes, 256 vertices,
  freehand simplified (RDP) to <= 128 points.
- **Storage** - `<Config><MapShapes><MapShape ms*/>` -> system.xml (`createMapShapesSection`, back-filled
  by `ensureCompleteSchema`). It is a LIST: `applyConfigSection` lifts the file's list before the
  generic merge (which keeps extra live children) and replaces the live one wholesale after it,
  sanitised through `MapDrawing::replaceShapes`; a file without one empties it. Not in snapshots, no
  OSC/OSCQuery/MCP address.
- **Editing** - the **Edit Shapes** toggle (under 2nd Finger) shows `MapShapeEditPanel` (tools, 8 colour
  swatches + the input colour wheel, width, dashed, label, copy/paste/delete) and routes the pointer to
  `MapShapesEditor` (`Source/gui/MapShapesEditor.h`, a controller, not a Component). In edit mode inputs,
  clusters and reverbs are locked; right-drag pan, wheel zoom and middle-click reset still work. Touch:
  the first finger edits; a second finger undoes that press and both become a pan/zoom view gesture.
  Tools: Select (stroke-distance hit test, corner scale handles, rotation handle, rubber band, Shift
  toggles/snaps), Edit Points (drag, double-click to delete/insert; a rectangle becomes a polygon on its
  first point drag; Shift keeps the point level/plumb with its neighbour), Line/Polygon (click per
  vertex, Shift = horizontal/vertical from the previous one, double-click/Enter finishes - the duplicate
  is detected on the RAW presses, since Shift snaps them apart - Backspace, Esc),
  Rectangle/Ellipse (drag, Shift = square/circle), Freehand. Keys: Delete, Ctrl/Cmd+C/V/A/Z/Y, arrows
  (0.1 m, Shift 0.01 m), Esc (cancel, else deselect, else leave edit mode).
- **Undo** - a gesture edits an in-memory copy and commits once on release, through the MAP domain's
  UndoManager directly (`getUndoManagerForDomain(UndoDomain::Map)`, not the active one: a detached Map
  sits beside any tab), and MapTab handles Ctrl+Z itself in edit mode (the detached window forwards no
  keys). `valueTreeChildRemoved` must not clear the input selection for a MapShape removal.
- **Clipboard** - `Source/MapShapes/ShapeClipboard.h`, shared with the gradient editor and tagged with its
  source: same-kind paste keeps the +0.5 m offset, Map <-> gradient is in place. Map -> gradient closes an
  open line with a straight edge (a 2-point line is skipped, status-bar message); gradient -> Map drops
  fill/blur and takes the panel style. The gradient editor now copies every selected shape, has
  Ctrl/Cmd+C/V, and its layer paste is undoable.
- **Tablet** - mirrored read-only with the speakers over `/remote/map/*` (Remote section).
- Self-test `WFS_TEST_MAP_SHAPES=1`: pure checks (XML round trip with string vars, replacement,
  conversions, RDP cap, recentre, wire chunk sizes), then 8 s later (after the project load) the editor
  driven through its pointer API on the live tree: every tool, move/scale/rotate, Edit Points, Delete,
  undo/redo in the Map domain, and copy/paste both ways through the real gradient editor. The OS mouse
  and touch routing in MapTab itself is not covered by it.

### Map Visibility & Lock Controls
Per-channel controls in respective tabs:
- **InputsTab** - Lock button + visibility toggle per input
- **OutputsTab** - Visibility toggle (speaker or array visibility based on assignment)
- **ReverbTab** - Global visibility toggle for all reverbs

### Map Display Parameters
```
inputMapLocked      - Lock input position on map (0/1)
inputMapVisible     - Show input on map (0/1)
outputMapVisible    - Show individual speaker on map (0/1)
outputArrayMapVisible - Show array speakers on map (0/1)
reverbsMapVisible   - Show all reverbs on map (0/1, global)
```

---

## Import of speaker systems

Outputs tab, right end of the sub-tab row: "Import System...". Opens a file of another maker, shows its groups (the output arrays to be) and outputs, and writes name, array, position, orientation and pitch to the outputs from a chosen one on. Nothing of the show changes before "Write to the outputs"; that is one undo step of the Output domain. Missing outputs are added first, never while processing runs.

| File | Role |
|---|---|
| `Source/Helpers/SystemImport/ImportedSystem.h` | The model: System > Group > Output > Box, and what the window does to it (tick, merge, split, gather, move, rename) plus the placement. No GUI, no state |
| `SystemImport.h` | `readFile()`: tells the formats apart by content. A new format is a reader and a line here |
| `ArrayCalcReader.cpp` | d&b ArrayCalc / R1 `.dbpr` (SQLite, loaded into memory, read only; `ThirdParty/sqlite`) |
| `HolophonixReader.h` | Holophonix `.hol` (JSON) |
| `SoundvisionReader.h`, `PdfText.h` | The PDF report of an L-Acoustics Soundvision project. The project files (`.xmlp`, `.xmlc`, `.xmls`) are encrypted by their maker and are not read: the window asks for the report. `PdfText` reads only what libHaru writes, text stored as its characters |
| `ImportWriter.h` | Plan (rounding, limits) and the write to `WFSValueTreeState` |
| `Source/gui/SystemImportWindow.h` | List, plan view, placement |
| `Source/SelfTests/SystemImportSelfTest.h` | `WFS_TEST_SYSTEM_IMPORT=1`, or a file path to have its content listed in the log too |

**An output's pitch is not its speaker's tilt.** It turns the field of the sources the output plays (the cone behind it), so a flown array written as it hangs leaves out the front of the stage. `Group::asHung` decides: level (0) by default; as hung in a dome, which is a system with a speaker that looks 60 degrees down or more, for every group but those that look one way (`System::chooseTilts`). The readers keep the real tilt; `poseIn` is what is written and drawn.

Readers deliver our axes (+X house right, +Y upstage, orientation 0 = facing the audience, pitch up positive):

- **ArrayCalc**: `x = Y, y = -X, z = Z`, orientation = horizontal angle, pitch = vertical angle. House right as +Y was concluded from a project with "Jardin" and "Cour" patch devices, not from d&b documentation; it agrees with what the ArrayCAD project found (right-handed, Z up, +X into the audience: https://github.com/stoatworks-labs/arraycad). `SourceGroups.Type`: 1 line array, 2 point sources, 3 sub array, 5 unused amplifier channels. With a DS100, `MatrixOutputs` are the outputs, with d&b's own centre of audio; what it does not feed comes unticked. Without one, a line array is heard from its middle box (within 3 cm of d&b's centre on the project at hand).
- **Holophonix**: azimuth 0 = upstage, clockwise. A speaker faces the origin unless `view3D/autoOrientation` is off. The signs of `pan` and `tilt` are undocumented and were concluded from one preset.
- **Soundvision**: `x = -X, y = -Y, z = Z`, pitch = site, orientation = -azimuth. Right-handed with azimuth 0 facing +Y (seen in the application). That a positive azimuth turns clockwise from above is an assumption: no report at hand has another azimuth than 0.

## Wizard of OutZ (Output Array Helper)
A wizard-style dialog for quickly configuring speaker array positions with preset acoustic defaults.

### Access
- Button in OutputsTab header (right side): "Wizard of OutZ..."

### 7 Array Presets
| Preset | LS | HF dB/m | Dist% | Hp | Vp | EQ |
|--------|-----|---------|-------|-----|-----|-----|
| Near Field Straight | ON | -0.4 | 100 | 2 | 0.5 | LC 80Hz |
| Near Field Curved | ON | -0.4 | 100 | 2 | 0.5 | LC 80Hz |
| Main Flown Straight | OFF | -0.2 | 100 | 10 | -4 | - |
| Sub Bass | OFF | 0 | 50/100* | 0 | 0 | HC 300Hz |
| Surround | OFF | -0.3 | 100 | 3 | -2 | - |
| Delay Line | OFF | -0.15 | 100 | 3 | -2 | - |
| Circle | OFF | -0.3 | 100 | 0 | 0 | - |

*Sub Bass: 50% distance attenuation when N <= 2, otherwise 100%

### Geometry Methods
- **Center + Spacing** - Define center point and speaker spacing
- **Endpoints** - Define start and end points for the array
- **Curved arrays** - Use sag parameter (negative = toward audience)
- **Circle arrays** - Radius, start angle, facing inward/outward
- **Surround pairs** - Width and Y range for left/right mirrored speakers

### Key Features
- **Live preview** - Auto-updates as parameters change, shows stage shape (Box/Cylinder/Dome)
- **Target section** - Select array assignment and starting output
- **Auto-advance** - After Apply, advances to next array (+1) and start-output (+N speakers)
- **Orientation convention** - 0° = facing audience (-Y), 90° = +X (stage right), 180° = upstage (+Y), -90° = -X (stage left). Matches the app-wide convention.
- **Circle preset** - Defaults to center at origin (0,0)
- **Full reference** - See `Documentation/WFS-UI_arrayWizard.md` for the complete preset catalog, per-method geometry formulas, and suggested MCP tool shape.

### Geometry Calculations (Source/Helpers/ArrayGeometryCalculator.cpp)
- `calculateStraightFromCenter()` - Straight line from center point
- `calculateStraightFromEndpoints()` - Straight line between two points
- `calculateCurvedArray()` - Quadratic Bezier curve with sag, auto-fanning toward audience
- `calculateCircleArray()` - Circular arrangement with inward/outward facing
- `calculateSurroundPairs()` - Left/right mirrored pairs

---

## Set All Inputs Window (Source/gui/SetAllInputsWindow.h)
Bulk parameter control window for applying changes to ALL input channels simultaneously.

### Access
- **Long-press button** (2 seconds) in InputsTab header: "Set all Inputs..."
- Progress indicator fills during long-press, triggers on release
- Cancels if pointer moves away from button before release

### Window Design
- **Red warning strip** at top with black bold text: "Changes will apply to ALL inputs"
- Full ColorScheme theming support
- 450×850 pixel window size

### Available Controls

| Control | Type | Action |
|---------|------|--------|
| Coordinate mode | ComboBox | Set XYZ / r θ Z / r θ φ for all inputs |
| Curvature only | ON/OFF buttons | Enable/disable minimal latency mode |
| Flip XYZ > OFF | Action button | Reset all flip toggles to OFF |
| Constraint positions | ON/OFF buttons | Enable/disable X/Y/Z/Distance constraints |
| Height factor | Dial (0-100%) | Set height factor for all inputs |
| All Log | Action button | Set distance attenuation to Log mode |
| All 1/d | Action button | Set distance attenuation to 1/d mode |
| dB/m dial | Dial (-6 to 0 dB/m) | Set Log attenuation rate (visible when Log) |
| ratio dial | Dial (0.1-10x) | Set 1/d ratio (visible when 1/d) |
| common dial | Dial (0-100%) | Set common attenuation for all inputs |
| Reset directivity | Action button | Reset directivity, rotation, tilt, HF shelf to defaults |
| Mute macros | ComboBox | MUTE ALL, UNMUTE ALL, INVERT, ODD/EVEN, per-array |
| Turn OFF Live source atten | Action button | Disable Live Source Tamer on all inputs |
| Sidelines | ON/OFF buttons | Enable/disable sidelines edge muting |
| Fringe dial | Dial (0.1-10m) | Set sidelines fringe distance |
| Turn OFF jitter & LFO | Action button | Disable jitter and LFO on all inputs |
| Floor Reflections | ON/OFF buttons | Enable/disable floor reflections |
| CLOSE WINDOW | Button | Close the window |

### Button Feedback
- Action buttons briefly flash green (200ms) when clicked to confirm the action was applied

### Mute Macros
Applies mute changes to all inputs using comma-separated string format (compatible with InputsTab):
- **MUTE ALL** - Mute all outputs for all inputs
- **UNMUTE ALL** - Clear all mutes for all inputs
- **INVERT MUTES** - Toggle mute state of each output
- **MUTE ODD/EVEN** - Mute odd or even numbered outputs
- **MUTE/UNMUTE ARRAY 1-10** - Mute/unmute outputs assigned to specific array

### Implementation Notes
- Located in InputsTab.h as `SetAllInputsLongPressButton` class
- Window instance managed by InputsTab as `std::unique_ptr<SetAllInputsWindow>`
- Uses `applyToAllInputs()` helper to iterate all input channels
- Attenuation law dial visibility syncs between popup and InputsTab

---

## EQ Display Component (Source/gui/EQDisplayComponent.h)
Reusable interactive parametric EQ visualization for OutputsTab (6 bands) and ReverbTab (4 bands).

### Visual Elements
- **Grid** - Logarithmic frequency scale (20Hz-20kHz), linear dB scale (+/-24dB)
- **Frequency lines** - At 20, 50, 100, 200, 500, 1k, 2k, 5k, 10k, 20k Hz
- **dB lines** - Every 6dB, 0dB emphasized
- **Response curve** - White outline with semi-transparent blue fill
- **Band markers** - Color-coded circles with band numbers

### Mouse Interaction
- **Click** - Select band marker
- **Drag horizontal** - Adjust frequency
- **Drag vertical** - Adjust gain (except Cut/BandPass filters)
- **Mouse wheel** - Adjust Q parameter

### Filter Types Supported
| Type | Shape ID (Output) | Shape ID (Reverb) | Notes |
|------|-------------------|-------------------|-------|
| Off | 0 | 0 | Band inactive |
| Low Cut | 1 | 1 | High-pass with Q resonance |
| Low Shelf | 2 | 2 | Q controls transition steepness |
| Peak/Notch | 3 | 3 | Q controls bandwidth |
| Band Pass | 4 | - | Output EQ only |
| High Shelf | 5 | 4 | Q controls transition steepness |
| High Cut | 6 | 5 | Low-pass with Q resonance |

### Configuration
```cpp
// For Output EQ (6 bands)
EQDisplayConfig::forOutputEQ()

// For Reverb Pre-Processing EQ (4 bands)
EQDisplayConfig::forReverbPreEQ()

// For Reverb Post-Processing EQ (4 bands, global)
EQDisplayConfig::forReverbPostEQ()
```

### Parameter Mapping
| Aspect | Output EQ | Reverb Pre-EQ | Reverb Post-EQ |
|--------|-----------|---------------|----------------|
| Shape ID | `eqShape` | `reverbPreEQshape` | `reverbPostEQshape` |
| Frequency ID | `eqFrequency` | `reverbPreEQfreq` | `reverbPostEQfreq` |
| Gain ID | `eqGain` | `reverbPreEQgain` | `reverbPostEQgain` |
| Q ID | `eqQ` | `reverbPreEQq` | `reverbPostEQq` |
| Q Range | 0.1-10.0 | 0.1-20.0 | 0.1-20.0 |

### Band Colors (Rainbow 8-color palette)
1. Red (#E74C3C), 2. Orange (#E67E22), 3. Yellow (#FFEB3B), 4. Green (#2ECC71),
5. Blue (#3498DB), 6. Purple (#9B59B6), 7. Teal (#1ABC9C), 8. Pink (#E91E63)

### Band Marker Behavior
- **Active bands**: Full color marker at gain/frequency intersection
- **OFF bands**: Darkened marker (60% darker) positioned at frequency on 0dB line
- **Selected band**: White selection ring, larger marker size (28px vs 20px)
- **Band number**: Bold black text centered in marker

### Biquad Calculations
Uses Audio EQ Cookbook formulas matching filterCalc.js:
- **Cut filters**: `alpha = sin(w0) / (2 * Q)`
- **Shelf filters**: `alpha = (sin(w0)/2) * sqrt((A + 1/A) * (1/Q - 1) + 2)`
- **Peak/Notch**: `alpha = sin(w0) / (2 * Q)`

---

## Keyboard Shortcuts
- **F1-F10** - Assign input/output to cluster/array 1-10 (Inputs, Map, Outputs tabs); select cluster 1-10 (Clusters tab)
- **F1-F8** on the Effects tab - Put the effect in link group 1-8 (link groups are separate from input clusters)
- **F11** - Assign to Single (no cluster); on the Effects tab, unlink
- **Space / Shift+Space** - Next/previous channel on the Inputs, Outputs, Reverb and Effects tabs (wraps); next/previous cluster on the Clusters tab
- **Tab / Shift+Tab** in the Inputs or Effects name field - Keep the name and edit the next/previous channel's name
- **Arrows, Page Up/Down** - Nudge the shown input/output/reverb (or the Map's selected input) by 0.1 m in X/Y/Z
- Keyboard dispatch tests the main tab against `TabIndex::` constants (`Source/gui/TabIndex.h`), never literals

---

## Parameter Defaults (Source/Parameters/)
- **WFSParameterIDs.h** - Parameter identifier definitions
- **WFSParameterDefaults.h** - Default values, min/max ranges
- **WFSValueTreeState.cpp** - ValueTree structure and creation

### Reverb EQ Default Frequencies
Band 1: 200 Hz, Band 2: 800 Hz, Band 3: 2000 Hz, Band 4: 5000 Hz

---

## Key Files
- `Source/MainComponent.h/cpp` - Application entry point, keyboard handling, 50Hz DSP timer
- `Source/WfsParameters.h/cpp` - Parameter definitions
- `Source/Parameters/WFSValueTreeState.h/cpp` - State management
- `Source/DSP/WFSCalculationEngine.h/cpp` - WFS delay/level/HF + reverb matrix calculations
- `Source/DSP/LFOProcessor.h` - Position/rotation modulation oscillator
- `Source/Automation/AutomOtionProcessor.h` - Programmed position movement with audio triggering
- `Source/DSP/InputSpeedLimiter.h` - Speed-limited position interpolation with tanh smoothing
- `Source/DSP/WFSHighShelfFilter.h` - HF air absorption biquad filter
- `Source/DSP/WFSBiquadFilter.h` - Generic biquad filter (low-cut, high-shelf for FR)
- `Source/DSP/InputBufferProcessor.h` - Per-input threaded audio processor (with FR)
- `Source/DSP/OutputBufferProcessor.h` - Per-output threaded audio processor (with FR)
- `Source/DSP/LiveSourceLevelDetector.h` - Per-input audio level detection (peak, short peak, RMS)
- `Source/DSP/LiveSourceTamerEngine.h` - Live Source Tamer gain calculation
- `Source/DSP/LevelMeteringManager.h` - Audio level metering with thread performance
- `Source/DSP/BinauralCalculationEngine.h` - Binaural solo delay/level/HF calculation
- `Source/DSP/BinauralProcessor.h` - Binaural solo rendering with delay lines and HF filters
- `Source/Network/OSCManager.h/cpp` - Network coordination
- `Source/Network/OSCConnection.h/cpp` - Target connection with UDP/TCP transmission
- `Source/Network/OSCTCPReceiver.h/cpp` - TCP server for incoming connections
- `Source/Network/OSCSerializer.h` - OSC message/bundle serialization for TCP
- `Source/Network/OSCParser.h` - OSC message/bundle parsing for TCP
- `Source/Network/OSCLogger.h/cpp` - Message logging
- `Source/gui/InputsTab.h` - Input channel controls with joystick
- `Source/gui/SetAllInputsWindow.h` - Bulk parameter changes for all inputs
- `Source/gui/InputVisualisationComponent.h` - DSP matrix visualization sliders
- `Source/gui/ReverbTab.h` - Reverb settings with 4 sub-tabs (Channel Params, Pre-Processing, Algorithm, Post-Processing)
- `Source/gui/NetworkLogWindow.h/cpp` - Log window UI
- `Source/gui/OutputArrayHelperWindow.h/cpp` - Wizard of OutZ window
- `Source/gui/LevelMeterWindow.h` - Level metering floating window with solo buttons
- `Source/gui/ColorScheme.h` - Centralized color scheme system with 3 themes
- `Source/gui/WfsLookAndFeel.h` - Custom LookAndFeel for widget theming
- `Source/gui/sliders/WfsRangeSlider.h` - Double-thumbed range slider for distance constraints
- `Source/gui/SnapshotScopeWindow.h` - Extended scope editing UI for snapshots (Inputs / Effects tabs)
- `Source/gui/snapshots/SnapshotSession.h` / `SnapshotRow.h` - the snapshot row, shared by the Inputs and Effects tabs
- `Source/Helpers/ArrayGeometryCalculator.h/cpp` - Speaker array geometry calculations

---

## GPU Acceleration (Source/DSP/gpu/)

Optional native GPU compute for the heavy DSP kernels; the CPU path remains the reference implementation. All five kernel families are ported: **WFS** delay-and-sum (gather), **OutputBuffer** (scatter), **IR** convolution, **FDN** reverb, and **SDN** reverb. Kernels are compiled **at runtime** (NVRTC for CUDA, hipRTC for HIP) from shared CUDA-C kernel source (valid HIP) — there is no offline kernel-compile step.

### Vendor backends
| Vendor | Runtime | Source |
|--------|---------|--------|
| Metal (Apple) | in-process (compiled into the app) | `Metal*Backend.mm` |
| CUDA (NVIDIA) | `libwfs_cuda.so` / `wfs_cuda.dll` plugin | `Cuda*Backend.cpp` |
| HIP/ROCm (AMD) | `libwfs_hip.so` / `wfs_hip.dll` plugin | `Hip*Backend.cpp` |

On Windows/Linux the app is **CPU-safe**: it links no GPU runtime and `dlopen`s the per-vendor plugin selected at runtime (`GpuBackendFactory` → the C factories in `plugin/GpuVendorPlugin.cpp`). On macOS the Metal backend is compiled directly into the app. Per-role device selection (WFS processor + reverb) is exposed in the UI and persisted (`algorithmDeviceId`, `reverb*GpuDevice`).

### Platform / vendor status
| Platform | CUDA | HIP / ROCm | Metal |
|----------|------|------------|-------|
| **Windows** | ✅ built + bundled (CI + installer) | ✅ built + bundled | — n/a |
| **Linux** | ⏳ builds + links; runtime validation pending (no NVIDIA GPU on dev box) | ✅ built + **hardware-tested** on gfx1103 (Radeon 780M, ROCm 6.4) | — n/a |
| **macOS** | — n/a | — n/a | ✅ in-process reference GPU path |

The Linux HIP path is validated end-to-end via `tools/test-gpu-plugin` (see `Documentation/GPU_Plugin_Smoke_Test.md`): all 5 kernel families hipRTC-compile and produce finite, ~correct output on real AMD hardware. Linux CUDA compiles and links but is not runtime-validated (low priority).

### CUDA graph submission (opt-in) & latency tooling
- **`WFS_GPU_GRAPHS=1`** (env var, read at `prepare()`): the CUDA WFS gather backend captures its constant per-block core (input H2D ×2 → K1 → K2 → output D2H) into a CUDA graph and replays it with one `cuGraphLaunch` per block; the upload-diet/ping-pong matrix logic stays **outside** the graph (graphing the uploads unconditionally was measured 3× worse — don't). Bit-exact vs the legacy path (same kernels, same stream order; verified against the GPU goldens on sm_120 + sm_75). Measured win: Tesla T4 (MCDM) depth-1 underruns 82 → 5 per 30 s at 96k/64 64×128; neutral on the WDDM display GPU → **default off, enable per-device**. HIP port is a planned mechanical follow-up (`hipGraph*` mirrors 1:1); Metal already submits one command buffer per block.
- **`tools/validation/pipeline-bench`** — real-time harness driving the REAL `GpuAsyncPipelineT` (pump thread, rings, depth cushion, underrun accounting) from a metronomic simulated callback; per-depth underruns, p99/p999 backend-time distributions, wake jitter, timestamped spike log. `offline-render` remains the bit-exactness gate (synchronous, bypasses the pipeline).
- **`Documentation/Windows_GPU_Latency_Tuning.md`** — measured depth-sweep tables and per-device tuning guidance for the RTX 5070 + Tesla T4 rig, plus the evidence-ranked GPU optimization roadmap. **Pin GPU clocks before tuning anything else**: audio's ~28% duty cycle makes default P-state management churn, and pinning the T4 to max clocks was field-measured to bring it roughly to 5070 parity (the tables in that doc were recorded with free clocks and understate it). Depth 3-4 is the safe operating point on either card.
- Per-device GPU goldens for this rig: `tools/validation/offline-render/baselines/win-rig-{5070,t4}-gpu.json`. Rebuild `wfs_cuda.dll` (`tools/windows/build-gpu-plugins.ps1`) after pulling GPU-touching commits — the app silently loads a stale plugin DLL.

### Build (Linux)
```bash
make -C Builds/LinuxMakefile CONFIG=Debug   # CPU-safe app (links no GPU runtime)
tools/linux/build-gpu-plugins.sh            # libwfs_hip.so / libwfs_cuda.so (whichever toolchain is present)
```
On Windows, `tools/windows/build-gpu-plugins.ps1` builds `wfs_cuda.dll` / `wfs_hip.dll`; CI and the installer bundle them beside the app.

---

## Build Notes

### Prerequisites & Cloning
```bash
git clone --recurse-submodules https://github.com/pob31/WFS-DIY.git
```
Or if already cloned:
```bash
git submodule update --init --recursive
```

**Dependencies (via submodules in `ThirdParty/`):**
- **JUCE 9.0.6** — `ThirdParty/JUCE` (pinned to tag 9.0.6; ASIO SDK is bundled with JUCE since 8.0.11). Since 9.0.5 every `MessageBoxOptions::withButton()` names its result code: keep the old `(index + 1) % N` codes (action 1, Cancel 0) so handlers read the same, and give a Cancel button `MessageBoxButtonRole::cancel` so Escape and native close still cancel; `WfsLookAndFeel` overrides `createAlertWindowForOptions`. The Projucer default macOS deployment target is 12.0 since 9.0.5 (was 10.13). 9.0.3 was skipped: closing a Windows MIDI input whose device had gone blocked ~7 s (JUCE #1756, fixed in 9.0.4). Opus and WebP support, on by default since 9.0.3, are switched off (`JUCE_USE_OPUS=0`, `JUCE_USE_WEBP=0` in the .jucer and `Plugin/CMakeLists.txt`) because nothing uses them. On macOS the submodule carries one patch, `spatcore/patches/juce/macos/juce-canUseTouch-macos.patch` (spatcore hosts it so every app on spatcore shares it; applied by `tools/apply-macos-juce-patches.sh`, a wrapper round `spatcore/tools/juce-patches/apply-juce-patches.sh`; CI and `scripts/ci/build-macos-release.sh` run it): `canUseTouch()` returns true so the USB touch panel backend can inject one JUCE touch source per finger, and without it every injected event is dropped (`WFS_TEST_TOUCH_INJECT=1` proves it either way). Re-run the script after every JUCE submodule update. Windows and Linux build unpatched: JUCE 9's native XInput2 multitouch replaced the old Linux canUseTouch patch + evdev touch backend (Windows windows opt back into raw multi-touch via `WindowUtils::enableRawMultiTouch`). Linux builds need `libxi-dev`; `juce_opengl` was dropped from the project (unused) so EGL is not required.

- Project file: WFS-DIY.jucer (open in Projucer to re-export build files)
- Builds: Visual Studio 2026 (v145 toolset; the `Builds/VisualStudio2022` folder
  name is the Projucer exporter label), Xcode, Linux Makefile

### Build Commands (Windows)

**MSBuild (Visual Studio 2026, v145 baked into the vcxproj):**
```bash
cd "d:\Dev\WFS_DIY_v1\Builds\VisualStudio2022"
"C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" WFS-DIY.sln -p:Configuration=Release -m
```

For Debug build:
```bash
"C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" WFS-DIY.sln -p:Configuration=Debug -m
```

**Note:** The `-m` flag enables parallel builds for faster compilation.

---

## TODO Summary

1. **MCP Server hardening**: the server itself is built and shipping — the generator pipeline (`tools/generate_mcp_tools.py` → `generated_tools.json`), ~770 registered tools (the effects CSV is generated since 2026-11-24), the three-tier confirmation model, AI-change undo/redo, 17 knowledge resources and 6 workflow prompts are all in place, and the protocol core lives in spatcore (`spatcore/control/mcp/`). **Effects over MCP**: every effect write goes the OSC way through `Source/Network/MCP/MCPEffectWrites.h` (`applyExternalEffectEdit`, typed section accessors, Effects undo domain, no link propagation); per-module values (EQ bands, dynamics stages, delay taps) are reachable only through their generated tools' `instance` / `effect_band` / `tap` arguments, never `band` (the loader reads that as the output EQ). Hand-written: `tools/EffectTools.h`, `tools/MapShapeTools.h` (Map drawn shapes, no UndoManager, add/delete clear the Map undo history), input `input_move` / `input_reorder` / `input_renumber` in `tools/ChannelLifecycleTools.h`. Enum labels write their stored id (`enum_string_to_int`). Gate: `tools/validation/control-replay/mcp_coverage_check.py`. Specs under `Documentation/MCP/`; the reverse-engineered map is `docs/architecture/control-plane-map.md` §5. **Remaining:** there is still **no authentication** on port 7400 — CORS is the only guard, and it does not constrain non-browser clients, so loopback binding is the real boundary. The tier-2 confirm token stops accidents, not an attacker, since a caller simply reads the token from its own response and re-calls; only tier-3 needs a human. Adopting MCP spec revision 2026-07-28 (stateless core, `server/discover`, `resultType`, MRTR — which the tier-2 confirm handshake already resembles) is the other open item.
2. **Proofread translations**: the i18n system ships 9 languages (en / fr / de / es / it / pt / ja / zh / ko) under `Resources/lang/*.json`. Non-English files were generated and need native-speaker review for accuracy, naturalness of audio-engineering terminology, and any pluralization / formatting issues.
3. **GPU acceleration**: all 5 DSP kernel families (WFS gather, OutputBuffer scatter, IR convolution, FDN, SDN) are ported to Metal (macOS), CUDA (NVIDIA) and HIP/ROCm (AMD) under `Source/DSP/gpu/`, with runtime per-role device selection. Windows CUDA + HIP plugins ship in CI/installer; Linux HIP is hardware-tested on gfx1103. **Remaining:** Linux CUDA runtime validation (low priority — no NVIDIA GPU on the dev box). The CPU path remains the reference implementation. See the GPU Acceleration section.

### Completed (Reverb DSP)
- ~~Phase 1-2: GUI, parameters, OSC, localization~~
- ~~Phase 3: ReverbEngine + FDN/SDN/IR algorithms~~
- ~~Phase 4: Pre/Post processing DSP (EQ, compressor, expander)~~
- ~~Parallelization: AudioParallelFor thread pool for all 3 algorithms~~
- ~~Algorithm switching: fade-out → swap → fade-in crossfade~~

### Completed (ADM-OSC)
- ~~Legacy single-mapping offset/scale/flip (superseded)~~
- ~~4 Cartesian + 4 Polar mapping system with per-axis swap/flip/center/breakpoint/widths~~
- ~~Polar azimuth-offset / azimuth-flip / elevation-flip / distance mapping~~
- ~~Per-input `inputAdmMapping` assignment grid~~
- ~~Outbound send (`/adm/obj/<id>/xyz` and `/aed`) and inbound ADM-OSC receive~~
- ADM's front is **upstage**: X, Y, Z are ADM's own axes, and azimuth only changes sign (ADM positive = left, ours positive = +X).
  `<ADMOSC>` and the plugins' `TargetProfileState` carry `admFront="upstage"`; without it (beta75 / 0.0.12 and before) the front was the
  audience, and reading adds 180° to the polar azimuth offsets so that nothing moves (`ADMOSCMapping::keepAudienceFront`)
- ~~Master plugin bridge with ADM Rx on configurable UDP port~~

---

## Documentation Index (MCP source of truth)

These files are the canonical reference for every user-facing parameter, control, and setup flow in the app. They feed the MCP-server generator under `Documentation/MCP/`:

**Tab-by-tab control surface (CSV, 18 or 19 columns):**
- `Documentation/WFS-UI_config.csv` — SystemConfigTab
- `Documentation/WFS-UI_network.csv` — NetworkTab (176 rows, includes full ADM-OSC mapping exhaustive enumeration)
- `Documentation/WFS-UI_input.csv` — InputsTab (191 rows, includes Sampler subsystem)
- `Documentation/WFS-UI_output.csv` — OutputsTab
- `Documentation/WFS-UI_reverb.csv` — ReverbTab
- `Documentation/WFS-UI_effects.csv` — EffectsTab (232 rows; the module rows also GENERATE `Source/gui/effects/EffectsModuleDescriptors.h` and the `effects.*` strings through `tools/gen_effects_module_ui.py`; the last column, `Models`, lists the reverb models that use a control - empty = every model - and becomes `ControlDesc::modelMask`; registered in the bounds audit, NOT yet in codegen - C9)
- `Documentation/WFS-UI_clusters.csv` — ClustersTab
- `Documentation/WFS-UI_audioPatch.csv` — AudioInterfaceWindow (AudioPatchTab + PatchMatrixComponent + TestSignalGenerator)

**Windows and subsystems (Markdown):**
- `Documentation/WFS-UI_arrayWizard.md` — Wizard of OutZ preset catalog + geometry formulas
- `Documentation/WFS-UI_plugins.md` — DAW Plugin Suite (6 plugins) + end-to-end OSC / OSCQuery / ADM-OSC setup guide

**Column conventions:**
- Most CSVs use an 18-column layout (Section, Label, Variable, UI, Type, Min, Max, Default, Tier, Formula, Unit, enum, Notes, Array value, OSC path, OSC remote path, Hover, Keyboard shortcuts).
- `WFS-UI_input.csv` has 19 columns (adds "OSC inc/dec" and "OSC path optional value").
- `WFS-UI_config.csv` uses a compact 13-column layout (no Formula, OSC path, or Keyboard columns).
- `WFS-UI_network.csv` also uses 13 columns to match the config file's compact style.
- The `Tier` column (immediately after `Default`) is the explicit per-parameter MCP confirmation
  tier (1/2/3) and is the **primary source** the generator reads; `tool_tier_overrides.json` +
  the keyword heuristic are fallbacks. Re-snapshot it with `python tools/mcp/populate_tier_column.py`.

When updating these files, preserve the column count and avoid introducing U+FFFD characters (old versions had encoding glitches in curly-quote cells that have been cleaned up). The generator matches columns by header name, so a new column can go anywhere, but keep the layouts consistent for readability.

---

*Last updated: 2026-08-02 (v1.0.0beta40 + unreleased)*
*Session changes: every hardware channel from 128 up was unreachable -- not just for the patch window's diagnostics but for audio. `MainComponent` is a `juce::AudioAppComponent`, so the callback was JUCE's `AudioSourcePlayer` and its `float* channels[128]`; the metering, `applyInputPatch`/`applyOutputPatch`, the binaural direct outs and the test tone all bounds-checked those channels away while the matrix advertised columns to 512. It now drives `spatcore::io::DeviceIoCallback` (uncapped, buffer indexed by hardware channel -- which those call sites already assumed), registered via `addAudioCallback`; `setAudioChannels()` is gone, and with it the device re-open that froze `AudioDeviceManager`'s channel count. Second defect: "enable all channels" never stuck, because the masks were written without clearing `useDefaultInput/OutputChannels`, so JUCE discarded them and reopened at the startup device's count -- and, the flag being set, persisted no mask either, making it self-perpetuating. `spatcore::io::DeviceHost` now owns open/restore and clears both flags on every mutation (it also scans device types first, without which a failed open returns an EMPTY error string -- caught against a real Dante driver). The matrix gates on opened channels rather than advertised ones; a refused test click now names the channel, the patch tabs' `onStatusMessage` is finally wired to the status bar, and `TestSignalGenerator` moved to `spatcore/io/` where `prepare()` now recomputes the phase increment (a Tone was silent until something called `setFrequency`). The Audio Interface window became stopped-only and pending patch edits apply at DSP start. New spatcore target `spatcore-io`; 15/15 offline-render baselines unchanged, so the DSP path did not move. Not yet verified above 128 channels on hardware.*
*JUCE Version: 9.0.0*
*Build: Visual Studio 2022 / Xcode / Linux Makefile, x64 Debug/Release*
