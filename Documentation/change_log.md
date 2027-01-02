# Changelog

All notable changes to WFS DIY are documented in this file, organized by release tag (newest first). Sections marked "also tagged" note commits that carry more than one tag (e.g. a plugin-track tag and an app beta tag landing on the same commit). A leading **Unreleased** section, when present, collects work that has landed but not yet been tagged; it is renamed to the tag at release.

## Unreleased

Most of what follows comes from two audits of 2027-01-02: of the fixes of beta79 (`WFS-DIY-reaudit_20270102.md`), and of the GPU code and the head trackers (`WFS-DIY-audit_20270102.md`).

### Changed
- **The webcam head tracker reads a turn as it is.** 30 degrees read as 39, 40 as 65, and everything from 45 on as 90; each turn also read as looking down. Who is used to that finds the turns smaller now.
- **The webcam tracker stays with one person.** With two in the picture it went from one head to the other. It follows the largest face first, and that one for as long as it is there; gone for a second, the largest again.
- **Main and backup on one MIDI controller:** the note of a snapshot recalls it once. The backup's goes to the main marked as MIDI, and the main leaves it out when it has a MIDI input of its own. Since beta79 the main recalled twice, which ended a movement or a fade that the same cue had started. A note that comes while the main falls silent is recalled by the backup.

### Added
- **Speaker systems of other makers come in from their own file.** Outputs > Import System: open a d&b ArrayCalc project (`.dbpr`), the PDF report of an L-Acoustics Soundvision project (the project itself is encrypted), or a Holophonix preset (`.hol`). Its groups become output arrays and its speakers outputs, with name, position, orientation and pitch. A line array is one output, spaced speakers are one each; with a DS100 in the project its matrix outputs decide. Before anything is written, groups and speakers can be left out, merged, split, regrouped, reordered and renamed, and the whole turned, moved or mirrored; a plan shows the result. Each group is level or tilted as its speakers hang: an output plays the sources behind it, so an array that looks down at the audience has to be level to cover the stage; only a dome comes in as hung. Outputs are added when the show has too few.
- **New boards become head trackers from within the app.** System Config > Head Tracking > Set up boards: connect a Seeed XIAO nRF52840 Sense, press its reset button twice, and choose dongle or head unit. The app writes the firmware it brings (0.3.0) and then says whether the board works, or why it may not be heard. It also shows the firmware of the connected dongle and of the head units that are heard.
- **The main says when its backup would take over in silence:** the backup's audio interface is gone (with its name), its processing was switched off there, or does not run.
- **An input interface of its own that disappears is named, and the show can go on without it.** The message named the output, which stops along with it, and offered nothing. Another buffer size or sample rate chosen meanwhile no longer makes what is open the chosen device.

### Fixed
- A reverb deleted without Store Complete Config came back at the next opening, and one added and not stored came back with default settings, without a word. The count of reverbs is now kept as the other channel lists are.
- SDN reverb, processor and GPU: two blocks were wrong, 5 to 18 dB below the signal, while a path of more than about 57 m (14 m at scale 4) changed its length.
- GPU convolution reverb: an impulse response at a higher rate than the show's is converted with a low-pass filter, as on the processor. What lay above the show's range was folded into the sound.
- While the show plays on another output in place of an interface that is gone, that output is watched too: one that stops asking for sound is closed and opened again.
- GPU, output buffer algorithm on AMD: the first block after Start took 22 ms with 48 inputs and outputs under Windows, longer than the cushion for it; 11 now.
- Webcam tracker: a camera that is unplugged is opened again when it is back, with its zero. Opening and closing it no longer holds up the app, which a camera without a picture did for seconds at each try. It uses one or two processor cores and not all of them, also with a camera that sends large pictures. Set Zero without a face in the picture is forgotten after two seconds. On Linux a camera that opens and sends no picture is given up after one wait of its driver, so that quitting does not have to wait for it.
- Windows: installed in a folder whose name has letters outside the system's code page, the app found neither the GPU plugins nor the webcam tracker. When the tracker's plugin is there and cannot be loaded, the log says why.
- USB head tracker: a dongle of another protocol version is no longer opened again every two seconds, and a short break can no longer disturb the connection after it. On macOS and Linux a dongle that hangs no longer keeps the app from quitting.
- After the computer's clock was set back: paths drawn in Path Mode, held peaks on the meters, the long press for a network reset, the sampler's play mark and spoken messages go on at once.
- OSC: a delay's tap pattern and a tap time sent in two messages could leave the delay on its own taps.
- DAW plugins: the Master follows a processor that was given by name to another address.
- Reload Complete Config. Backup loads the backup it asked about, also when the show is stored while the question is open.
- An assistant's undo that is refused names the newer changes it went past.

### Head tracker firmware 0.3 (head units and dongle)
- **Flash the dongle and every head unit together:** 0.3 and older versions do not hear each other. The app does it, see above; `docs/FLASHING.md` in github.com/pob31/headtracker_v1 says how to do it without the app.
- A unit that is worn drops out far less: it sends with full power and at a rate that is still received when the signal is weak. On a turning head, 0.7 % of the samples were lost instead of 6.2 %.
- Two head units at a time no longer silence each other for several samples in a row. They still overlap, one sample at a time.
- Wear the unit flat on the headband with the antenna end, opposite the USB plug, in free air. Put the dongle in view of the head, and not on the lid of a laptop.
- The head position no longer stands still for a tenth of every second while the unit listens for the dongle.
- After a standby the unit could turn several times too far until it was switched off.
- The dongle sends again after the computer has slept. The battery voltage in the log was a radio counter; it is left out.

## v1.0.0beta79 — 2027-01-01 (also tagged plugins-v0.0.16)

Most of what follows comes from an audit of beta76 to beta78 and of edge cases in the rest of the code (`WFS-DIY-audit_20261231.md`).

### Added
- **Effect send levels can be typed.** On the Inputs tab's Effect Sends sub-tab, click the value under a fader; Tab goes on to the next effect. In the Effects Matrix, right-click a cell: Enter, or a click anywhere else, applies the level and Esc leaves it. A left click still switches the send, except the click that closes the field, which does only that. Enter does nothing for a second after the field has closed: pressed twice, it switched the send.
- **An audio interface that disappears is said, and comes back.** The output the system opens in its place is held silent and the status bar offers to play on there. When the interface is back it is opened again, at the show's rate and buffer, and the sound returns. It stays the saved device. So is one whose driver stops asking for sound, or closes it, without a word.
- **Saving a show into another folder offers to copy its files.** Select Project Folder asks whether to take along the impulse responses, samples, SOFA files and snapshots, and changes the folder once they are there. They used to stay behind without a word, and the convolution reverb went silent.
- **Store asks first when the folder holds a show that was not opened in this session.** Right after launch it replaced the last show with an empty one. The window's title says which show is open.
- The Windows installers, of the app and of the DAW plugins, bring the Microsoft Visual C++ runtime and install it when it is missing or too old.
- A launch can name the folder of a show as well as its `.wfs` file.

### Changed
- **A main and its backup have to be updated together.** beta78 and this version do not take each other as the other computer, and both screens say so.
- **A recalled snapshot wins over a movement.** A recall that places an input ends the AutomOtion movement it is in, and opening a show ends all of them. The input used to go on to where the old movement was heading.
- **Main and backup:** what adds, moves or removes a piece (map shapes, gradient shapes, sampler sets, network targets) is refused at the computer that follows, with a message; it was undone two seconds later without one. A snapshot recalled there is asked of the computer that sends. Receive ports belong to each computer. `/wfs/pair/keep` sent to two mains at once: the one set as main keeps the show.
- AI assistants ask before any mute that leaves a channel on no output that plays, also one output at a time, and before muting a whole effect channel. An undo names the newer changes it could not take back. Changes made in the last show cannot be undone in the next.
- `/wfs/input/samplerSet` for a set the input does not have is refused; it chose the last one.
- In a Shared Position cluster, a movement takes all the members along, also a tracked one and one that has a sampler, and an audio trigger on one of them moves the cluster.
- AutomOtion takes an input as tracked only when tracking is on for the show as well.
- The cells of the Effects Matrix show one decimal when the level is not a whole number of dB.

### Fixed

**Sound**
- Start with no audio device open could crash the app. It now waits for a device.
- Start no longer plays what sounded at the last Stop, nor a sample that was previewed meanwhile.
- Mutes and Output On/Off no longer click.
- Digital silence, and muted routes, cost an Intel processor many times what sound does, and a large show dropped out.
- One sample that is not a number, on one input, made every speaker silent until the device was restarted.
- EQ: a band above half the sample rate became unstable (devices under 40 kHz), and a band switched on again played a burst of old sound.
- The loop guard of the effects catches short sounds too: a click in a loop with gain could grow without limit.
- A muted effect channel was heard for a moment at the first Start.
- Path Mode follows a drawn path as fast as the hand drew it, where the speed limit allows. It went at 50 to 80 % of that, and stopped at every second step. A cue that places the input is no longer kept waiting until the old path has been walked.
- LFO, Random: turning the phase down no longer throws the source about, and the first period moves.
- Headphones: no more extra delay of up to three blocks after they are switched on during a show. SOFA files with their own table of ear delays put sounds on the wrong side. A damaged SOFA file could silence the headphones, or load for ever; one that cannot be used is now said.
- SOFA files that are damaged or incomplete are refused before anything is computed from them, and the message says why. One without a table of ear delays (Data.Delay) could end the app, also each time a show that had it stored was opened.
- Windows: a SOFA file loads from a show whose folder, or a folder above it, has an accent in its name.
- Impulse responses: a Trim at the end of the file left the reverb silent, or gave back the dry sound. The last tenth of a second is always kept.
- Sampler: a recall no longer reads every file again or starts the set from its first cell; a cue that sends a set and a position together keeps the position; pads struck during another cell do not click.
- Relative movements that stay no longer add up past 50 m.

**Shows and channels**
- A show whose channels were changed and not stored did not open again unattended: its files disagreed about the channel list. A deleted output came back on another hardware output.
- Reload Input Config after deleting an input put the inputs after it on their neighbours' hardware inputs.
- A new speaker takes a free output of the interface before one it does not have.
- Recalling a snapshot no longer resets the effect sends of inputs and effects that were added after it was stored.
- Exporting a configuration asks before it replaces a file, and keeps the whole name that was typed: on Linux "Rig v1.2" and "Rig v1.3" were both written to "Rig v1.xml".
- Reload Complete Config. Backup takes the newest backup that can be read, and says so when it is not the newest one.
- A click on a mute of the Inputs or Effects tab keeps the mutes of outputs that are not there just now.
- A snapshot's name is stored without the spaces typed around it: OSC, QLab and Go.dot could not recall it. On macOS, one that starts with `~` has its backups in the show's folder.

**Map, tabs and controllers**
- Dragging several inputs on the Map when one of them has Flip X or Flip Y made the others jump.
- Cluster gestures (Map, tablet, Stream Deck, Clusters tab) keep each input's own constraints: a drag by the barycentre ignored them, and a turn or a pinch pulled inputs back into the stage whose constraints were off.
- After channels are moved or deleted: the Clusters tab and the Stream Deck go on with the right channel, the EQ graph shows the curve of the one selected, the Wizard of OutZ writes to the outputs it shows, and the Level Meter window shows the right numbers.
- When the first input of a cluster has left it, the Map and the tablets lead the cluster with the same input as the Clusters tab.
- Pressure mapping edits of a sampler set were lost when a cell was added to the set, or the set renamed or copied.
- Lightpad: two fingers on one pad no longer cut each other's note, and the split and sensitivity stored in a show are used.
- A typed "- 12" was read as 12, the loudest a level goes.
- Pause All after Stop All pauses again. A recall no longer drops what is being dragged on the Map. The output channel picker takes the new colours at once when outputs change arrays.
- Stream Deck: a dial held when the cable came out no longer counts as held when it is back. With another 3Dconnexion device connected, the Space Mouse is found.

**Network**
- Nothing went out, for as long as the difference, after the computer's clock was set back.
- A tablet or a target given by name is looked up again now and then: its address may have changed.
- Receive ports typed in the Network tab are opened at once.
- A QLab export that stopped half-way was reported as complete.
- Switching a gradient layer over OSC changed the switch and not the sound.
- Tablets are told where an input really went when the show held it back, and one whose app was restarted follows the input it shows.
- The session log names messages that cannot be acted on: a channel the show does not have, an incomplete message of a cluster, an array or an ADM object, a fade time where there is no fade. Once for each.
- OSC: 64-bit numbers are taken, as Max and scripts send them. Binary data is refused; as a level it was read as 0 dB. One message that cannot be read no longer takes the rest of its bundle with it.

**AMD graphics on Windows**
- Adjusting the length or trim of an impulse response no longer cuts its tail. The other systems and graphics cards have had this since beta76.

**Linux**
- The app starts, opens its show and goes on with no display at all, as a service or before the desktop is up. What a message box would have said there is in the session log, and its question is answered with Cancel.
- A show opened from the file manager while the app is still starting is opened; it was lost without a word.
- With a JACK server that has gone, opening a show ended the app.
- A save on a full disk left empty backup files that counted as good. It now stops, and the show stays as it was.
- The archive: an installation over an older one leaves no graphics plugins of the older one behind; `uninstall.sh` takes `--user`, `--system` or a folder, says when there is nothing to remove, and goes on when the udev rules cannot be removed; the menu entry works from a home folder with a space in its path; an archive built without graphics plugins finds its texts and the assistant's tools when it is started by name.

**Main and backup**
- With two network paths, losing the first no longer makes two mains; nor does a main that comes back while its backup carries the show, or a third computer set as backup by mistake.
- Two computers both set as main are told so.
- A patch changed on the main reaches the backup, and a backup told to keep its own keeps it.
- Fades go on when the show arrives on the backup during one. Snapshot files it replaces are backed up first. The tablet's sampler pads work on the backup. Take over in an OSC bundle is acted on. A backup that lost its audio device says so.
- An address with a mistake in it is refused and changes nothing. A main whose link port is taken says so on the screen.
- A computer that was worked on before it was set as Backup waits for its main; it came up as a second main.
- Switching the sampler from the tablet's pads to a Lightpad on the main takes the tablet's pads off on the backup too.
- What became of a cue written from the second seat is shown there however long it takes, and stays on the line.

**AI assistants**
- Reverb decay, algorithm, post EQ and wet level belong to all the reverbs, and the assistant is now told so.
- OSC addresses that the app does not take are no longer given out, in the status bar either.
- An undo with an index that is no number took back the oldest change; a delete with a wrong id removed the last channel. Both are refused.
- Gradient maps are listed among what changes the sound, with their units.

**DAW plugins**
- The Master connects to the backup alone when the main is given by a name that nobody knows while it is off, and looks for the name again. It no longer waits a quarter of an hour for a main that goes away during the connection.

### Chore / Internal
- spatcore: the send matrix has a field to type a level in (`beginCellEdit`). Self-test phase SL.
- New self-tests `WFS_TEST_SHOW_FILES` and `WFS_TEST_DEVICE_LOSS` (two made-up audio interfaces: one goes, refuses to open, comes back, stops asking for sound), new driver `osc_paths_check.py` (every OSC address the app gives out must be one it takes). The drivers end only the build they test, never another WFS-DIY that is open.
- New driver `linux_check.py` for what only Linux has (no display, a show handed over during the start, JACK gone, a full disk). Message boxes open through `MessageBoxes`, exports through `exportAsXml`. The Linux offline-render reference is up to date and has the stereo and effects scenarios; `linux-780m-gpu.json` is the one of an AMD card (HIP).
- `wfs_hip.dll` is rebuilt from the current sources and tested on a Radeon 780M under Windows (`win-780m-gpu.json`).
- `Installer/vc-runtime.iss` and `tools/windows/stage-vc-redist.ps1`: run the script once before compiling an installer by hand.

## v1.0.0beta78 — 2026-12-29 (also tagged plugins-v0.0.15)

### Added
- **The app can start with nobody at the screen**, for a backup computer or a rig that powers on with the venue. `--open-last` on the command line, or `openLastShowAtLaunch` set to `1` in the settings file, opens the show that was open last. `--unattended` leaves no question waiting on the screen: a show whose files disagree about the channel list stays closed, and the session log says why. On such a launch a saved audio device that is not there yet is tried again six times over about three minutes, for an interface or a driver that comes up after the login; if processing was switched on meanwhile, the engine starts when the device opens. A show whose folder is not there yet (a disk or a share that mounts late) is looked for again in the same way. Processing still never starts by itself. A second launch with `--unattended` that names a show asks nothing either, and never replaces a show that is playing. The README says how to start the app at login on each system.
- **A main and a backup processor, first version.** It has run between two computers here and has not been on a show: try it on your rig before you rely on it. Two computers set as Main and Backup find each other over a link of their own and agree on which one sends (Network tab, Redundancy; the status bar, which also says what there is to know and offers the button that mends it). A computer that follows does not act on what controllers send it directly and says nothing to its targets except the tablets' handshake; instead it acts on what the main sends it of each control message the main acts on. When its main falls silent it acts on what the main had not got to, and gives the tablets its whole state. Edits made at either computer's own screen, by a controller, by MIDI or by an assistant reach the other one, with array mutes, the reverb and effects mute and solo switches, movements started at the screen, Store and snapshot files. The backup takes the main's whole show when the two link, when channels are added, removed or reordered, and whenever it could not follow; snapshot files are compared and fetched. The backup's processing starts and stops with the main's, and it tells the main when it could not start. Twice a second the two compare what their shows come to: the Redundancy line says "same show" or what differs on both computers, a difference that stays is mended by the main's show where it can be, and a media file (IR, sample, SOFA) the backup lacks is said. A leader that is there but acts on nothing, and a difference that stays, show an alarm with what mends it (Take over, Realign). Controllers can read the pair under `/wfs/pair/` (OSCQuery) and send `/wfs/pair/takeOver`, `handOver`, `keep` and `realign`; the processor tells its tablets (`/remote/pair`) and Go.dot (`/godot/cmd/mount/pair`) what it is and where the other one is. The tablet (WFS Control 1.0-beta_17) and the DAW plugins' Master (0.0.15) can be given both computers: the Master sends every move to both (a Backup host field, saved with the DAW project) and takes the values it shows from the one that sends. Go.dot takes the two as one device from its next version. The computer that follows is a second seat: what is pressed at either screen is boxed in amber on the other, where it shows the same tab and channel, and cannot be pressed there until it is let go (a marker moved on the Map is ringed on the other Map); what is edited at its screen reaches the other, and a cue asked for there (a snapshot, a sampler set, a cluster LFO preset) is written into QLab or Go.dot by the computer that sends, which says back what came of it. The section only shows on a computer where a role was set (`pairRole` in the settings file, or `--role` at launch).
- **What you press is shown.** A button, slider, dial, list or field that is pressed with the mouse or a finger is dimmed a little and gets a box around it until it is let go, each finger its own; a field keeps its box while it is typed in; the wheel boxes the slider or dial it turns. It confirms that a press or a touch was taken. The joystick and the Z slider of an input box the position or offset fields they move, and so does a drag of the input on the Map when the Map is in its own window; a band dragged on an EQ graph boxes its frequency and gain, the wheel over the graph its Q. Round controls get a circle. In the main window, on every tab.
- With several QLab rows in the Network tab, each row's cues are made with its own QLab network patch; they were all made with the first row's.
- The session log says when a network target cannot be sent to, with the system's reason, once for each. On macOS a computer that is there and cannot be sent to ("No route to host") is WFS-DIY not allowed on the local network, and the line says where to allow it (System Settings > Privacy & Security > Local Network). Until now only the network log window said "Send failed".
- Launch options go before or after the show. One this version does not know is named in the session log and ignored; it is no longer read as part of the show's path.

### Changed
- The session log says when the saved audio device did not open at launch, and why.

### Fixed
- A launch on a computer that reports no display at all no longer reads a display that is not there.
- macOS: a show named on the command line was loaded twice.

### Chore / Internal
- New control-replay drivers `unattended_check.py`, `pair_check.py` (42 cases, with a mock of the other computer) and `press_layer_check.py`; self-test `WFS_TEST_PAIR`. `WFSPluginLinkTest` covers the Master's two hosts.
- spatcore unchanged (main 7387fca).

## v1.0.0beta77 — 2026-12-28 (also tagged plugins-v0.0.14)

### Added
- **Arrange the outputs** (System Config, next to the output count). Drag outputs to another place in the list, several at a time if you select them, remove any one, or add one. Mutes and the hardware patch stay with their speaker: front fills added for one venue can go first without shifting the muted subs of the voices by as many speakers.
- **Arrange the effects channels,** next to their count, in the same way. The sends of every input and effect, the mutes and the chain stay with their channel.
- AI assistants can move an output or an effects channel (`output_move`, `effect_move`) and delete any one of them (`output_delete`, `effect_delete` with its number).
- **Outputs can be switched off for the whole show** (Output On / Output Off on the Outputs tab, and a switch on each row of the Arrange window, which also switches a whole selection). For a rig that travels with every speaker it may have and plays a date with fewer. An output that is off gets no signal from the inputs, the reverb or the effects, does not count as the nearest speaker for Minimal Latency or Common Attenuation, and is not shown on the Map, on the tablet's map or in the input visualisation. It keeps its number, its hardware output and its place in every mute list, so snapshots and cues are untouched, and it still takes what its array is given and the mutes that are set, so that it matches the others when it is switched back on. Saved with the outputs; a show from an older version has every output on. Also over OSC (`/wfs/output/enabled <ID> <0/1>`) and, after a confirmation, for AI assistants. An older version ignores the switch and plays every output.

### Changed
- **Outputs and effects channels keep their number for good**, as inputs do, once the session is in use. A new one gets the next free number and can go anywhere in the list; a deleted one leaves a gap. OSC, cues, snapshots and AI assistants name them by number, so they still reach the same speaker or effect after a change. In a session nobody has saved, patched or addressed from outside yet, the numbers follow the order of the list.
- **Mute lists have one entry per output number** (`/wfs/input/mutes`, cues, snapshots). For the shows you have, nothing changes: their outputs are numbered in order. **Do not open a show with rearranged outputs or effects in an older version:** it reads those lists by place again.
- Mute Odd and Mute Even go by the output's number.
- The patch window colours each output row by its array. The rows were always grey.
- **A reverb whose blocks keep arriving just too late plays one device block later.** A block that is late once still leaves one hole, and the reverb is on time again. After the third within a minute, the reverb plays one device block later from then on and has no more holes, until the device set-up changes. The log says so once, with the time in milliseconds. (For reverbs computed on the CPU. On a GPU the time is fixed: one that keeps answering late leaves a hole each time, and the log counts them as "Reverb GPU pump: ... underruns".)
- **Each tablet follows its own input.** Which input's parameters are sent was one choice for all the tablets and the desktop. An edit on one tablet reaches the others, and not the one that made it. Names and rotations of every input go to every tablet, for its map.
- A new IR Length or Trim is applied once the value has rested for a quarter of a second.

### Fixed

**Sound**
- **Moving IR Length or Trim could crash the app.**
- The reverb has no holes after the engine was held up. They stayed until the next Stop and Start.
- The reverb is no longer a little late after some starts, until the next one.
- **Mute All leaves the sends to the reverb and the effects as they were.** With Common Attenuation below 100 %, they dropped by up to 17 dB once the input was muted on every output.
- An output taken out of Minimal Latency no longer counts as the nearest speaker.
- A muted route keeps its HF and the delay of its floor reflection while the level fades, stereo inputs included. The end of the sound was bright, or chirped.
- A change to an output reaches the effect returns.

**Tablets and OSC**
- A tablet given by host name connects, and its messages are accepted.
- When a tablet turns a Shared Position cluster, the new offsets of its inputs are sent out.
- Polar addresses (`/wfs/input/offsetR`, `positionTheta`, `positionRsph` and the others): a negative radius keeps its side, and a fade through 0 its direction, while the height moves in between. Turning along the edge of the stage no longer pulls the source in. A spherical address after a cylindrical one uses the elevation there is now, and straight overhead stays overhead.

**AI assistant**
- Undo finds its map shape or its sampler set after others were added or deleted. It changed the next one in the list, or was refused and blamed the operator.
- Undoing a value that was not there before takes it away again.
- Position changes stay quick however long the assistant's history is.
- A refused undo names the assistant when a later call of its own changed the value, and shows values as the assistant knows them.

**DAW plugins**
- Closing the Master's window no longer overwrites or erases the Custom addresses that the DAW restored meanwhile. An open window shows the restored project, ADM values included.
- With the app's computer given by name, the moves arrive. They went to its first address, often an IPv6 one. A name nobody knows is reported.

### Chore / Internal
- New control-replay drivers `channel_order_check.py` and `two_tablets_check.py`; self-test `WFS_TEST_CHANNEL_ORDER` (outputs O1 to O28, effects F1 to F9) and Y3b. `spatcore-tests` covers IR changes while the reverb's nodes run in parallel, holes after a hold-up and late blocks.
- CI: the load test of the head-tracker plugin starts its test app itself, without `perl`, so that the job also passes on a Mac of our own.
- spatcore pinned to 7387fca.

## v1.0.0beta76 — 2026-12-27 (also tagged plugins-v0.0.13)

### Changed
- **Minimal Latency and Common Attenuation go by the speakers the show has.** The app always worked with 128 outputs and 32 reverb nodes, and the ones a show does not have counted as speakers and nodes standing at the origin. The nearest speaker could play late and the loudest one too quiet. With front fills near the origin, the difference is small, about 1 dB; with every speaker several metres away from it, it is more. Outputs that are in the show and were never positioned still count: mute them, or take them out of Minimal Latency, which works now.
- **Shows whose FDN reverb has a Size other than 1 sound different.** The stored Size was ignored until the engine was restarted; it is used from the start now. Moving it is heard after a quarter of a second, behind a short fade.
- **The reverb post-EQ over OSC takes its band:** `/wfs/config/reverb/postEQgain <band 1-4> <value>`, as documented. The band number used to be taken as the value and written to all four bands. A message without a band is refused.
- **Sampler sets are numbered from 1 everywhere.** The app sent and published them from 0 and received them from 1.
- **MQTT tags belong to the channel, not to its place in the list,** so they follow it when channels are reordered or deleted. The table of an older show is converted when it is opened.
- **DAW plugins:** in cylindrical and spherical coordinates, azimuth 0 is upstage, as in the app; it was the audience. Existing DAW sessions, and their automation, keep the old direction. The parameter tables, the OSC and MCP descriptions of the position azimuths said "audience" as well and are corrected: a position counts from upstage, an orientation from the audience.
- **New shows place ADM-OSC objects as the standard has them.** The front is upstage and the left is -X, whether an object is sent as `/xyz` or as `/aed`. Up to beta75 the front was the audience, and the two messages disagreed on left and right. **Existing shows keep their behaviour:** their Y inversion is saved, and their polar azimuth offsets read 180° more than before, which means the same. A long press on Reset, or Y Invert off and an azimuth offset of 0, gives an existing show the standard placement. The same goes for the ADM-OSC and Custom profiles of the DAW plugins: a new Master follows the standard, a saved one keeps what it had. In the polar panel the line now points to where an azimuth of 0 lands.
- **An AI assistant asks before it mutes a channel everywhere or changes a network target.** That covers any mute that leaves the channel on no output, whatever it is called, and a target's address, port, protocol, mode and Rx/Tx switches, and the MQTT host of the tracking. Partial mutes and unmuting still apply at once.
- **Old backups are deleted.** A save keeps the backups of the last 24 hours, the newest 50 of each file, and the last one of each day for the newest 50 days. The complete sets that Reload Backup offers stay or go whole. Snapshot and template backups follow the same rule, each name for itself. Files in the backups folder that a save has not named are left alone.
- **DAW plugins hear of changes made by other programs on the same computer.** With QLab and the DAW on one machine, the plugins kept showing the values from before a cue, and could leave out a move they thought already made. The Master now tells the app which port it sends from. It takes the app and the plugins of this version; with an older one of either, it works as before.
- Opening a show from Explorer, the Finder or a file manager asks first when the engine is running.
- **Sampler: a file recorded at another sample rate than the device's plays at its own pitch and length.** A 44.1 kHz file used to play about 9 % fast at 48 kHz. Files longer than 30 minutes are not loaded.
- **DAW plugins, Custom profile:** only the rows with an address are sent. An empty profile used to send positions to `/wfs/input/...` addresses. An address that contains `{id}` is no longer followed by the channel number as well, and one that does not has the number in front of the three values of a position too. A row is used on Return or when it is left, not at every letter.
- **DAW plugins:** the label next to Theta says which side 0° is on, because a Track inserted in an older project counts from the other side than its neighbours.

### Fixed

**Sound**
- Muting or unmuting a route no longer sweeps its pitch, nor does muting a whole input in Minimal Latency.
- **Output Buffer algorithm on the CPU:** a speaker whose delay works out at 0 played one second late, at full level. In Minimal Latency that was the nearest speaker of every source.
- Array mutes, output attenuation and output EQ are in place from the first block after an audio device restarts.
- **GPU:** a late block no longer leaves one input or speaker a block behind the others for good, and an underrun no longer adds latency that stays. Adjusting the length or trim of an impulse response no longer cuts its tail.
- A speaker or an input whose thread was late comes back in line with the others instead of staying behind.
- The reverb feed catches up after a delay, and the reverb is on time again afterwards, instead of late until the next Stop and Start.
- GPU reverbs work at device buffers above 1024 samples.
- After a change of buffer size, the SOFA binaural set, the Live Source Tamer and the output meters use the new one. The output meters see every peak at buffers of 64 samples or less.
- The audio thread no longer allocates memory or waits for the sampler to be edited.
- The output EQ changes between two blocks, never in the middle of one.
- Sampler: an input added while the device is open can use it, and one that is moved keeps its cells.
- At 96 kHz and above, reverb returns are smooth from one block to the next.
- **AutomOtion:** the audio trigger works again after a manual move or a stopped one. Pausing during the return fade no longer leaves the source silent. A movement stays with its input when channels are deleted or reordered.

**Network and tracking**
- **A TCP target that is off or stops reading no longer freezes the app, and one that comes back is connected again by itself.**
- After a restart, the MCP and OSCQuery ports open again at once on Linux and macOS.
- An OSCQuery request costs only the part of the tree it asks for.
- **UDP targets given by a computer's name work.** On Windows their messages mostly went nowhere, without an error. A name is looked up without holding the app up, and one that is not known is reported.
- With two QLab targets, each gets its own complete group of cues, one given by name too. A QLab that does not answer is reported, instead of "export complete".
- Tablet: selecting a channel no longer holds the app up. The last step of a pinch counts, and a lost end-of-pinch no longer makes the next one jump. Two tablets work side by side: each can move a cluster and select a channel, and one that disconnects leaves the other's pinch alone.
- Polar positions and offsets accept numbers sent as text. A negative offset radius is the opposite way, however often it is sent, and a fade through 0 keeps its direction.
- Tracking IDs go up to 64, as the channel numbers do.
- A TCP message that arrives in pieces, over a poor Wi-Fi link for one, is read whole; the connection used to be closed.
- A port that another program holds is reported in the status bar and the log, the ADM-OSC and tracking ports included. **The app no longer shares its OSC port with another program:** both had it open before, and only one of them got the messages.
- A TCP target that takes a connection and closes it at once is tried less and less often, and no longer fills the log. Quitting while a target's name is being looked up no longer ends in a crash.
- QLab and the DAW can write different axes of one input at the same moment, and each hears of the other's.
- A misspelt or incomplete OSC message is refused in the log, instead of looking accepted. The cluster LFO accepts `LFO` as well as `lfo`, and the documented addresses of the Clusters tab are the real ones.
- OSCQuery: the gradient map switches have a value and send their changes.
- MQTT: tags stay with their performers when the channels are renumbered. A very large message no longer disturbs the ones after it. The Find My Remote password is not written in the log.
- Cancelling the tracking conflict dialog leaves the receivers and their ports as they were, and after either answer the input shows what is stored.
- DAW plugins, Custom profile: an address with a typing mistake in it no longer takes the DAW down. It is shown in red, and nothing is sent to it.

**Snapshots, clusters and undo**
- Recalling a snapshot no longer moves or untracks inputs because of who was in a cluster halfway through the recall. Outputs added since it was stored keep their mutes, and its values are checked as those of a show file are.
- The cluster LFO turns around the first input of the cluster's order. Imported LFO presets are checked, and a file with fewer than 16 leaves the others at their defaults.
- Ctrl+Z after switching a cluster to Shared Position brings its members back, not only the mode.
- A QLab patch number above 16 stays as typed after a reload or a recall.
- The scope chosen for the next snapshot stays with its channels when they are deleted or moved.
- A reverb EQ slope stored above 1 loads as 1. Backups made in the hour that comes twice at the end of summer time are listed.

**Windows and controllers**
- Lightpad: unplugging or switching off a block that is being touched stops its movement, and zones stay with their inputs when channels change. A finger still down when a show is loaded moves nothing until it is put down again.
- Stream Deck: it stays on the sub-tab in use when Inputs or Outputs is shown again, and leaves browse mode when the page changes.
- Patch matrix: the keyboard and the Stream Deck no longer patch onto columns that are reserved or closed. Channels patched above column 64 keep their patch, and so does a binaural pair above 64.
- After Start and Stop, the output test window shows what is playing.
- Sampler: Load and Import go to the input they were opened for. A value or a set name being typed goes to the cell or set it was typed for, also when a cue changes the set meanwhile.
- Pressing Delete while a map shape is dragged no longer moves another one.
- Typed whole numbers are stored as typed; some ended up one lower.
- System Config: Escape cancels in every field, and a value changed by a cue no longer erases what is being typed. Set All Inputs applies the value it shows when Enter is pressed.
- Ctrl+Z on the reverb post-EQ, compressor and expander keeps the redo step. Undoing an ADM mapping edit updates its graph.
- Importing an impulse response or an HRTF set of the same name as another keeps both, and a failed copy is reported.
- Effects: Edit on Map shows the returns when it is switched on from the Stream Deck or OSC, and the button on the deck follows.
- Stream Deck, patch window: it returns to the tab on screen, and Tone brings its Frequency.
- Spoken names work in Japanese and Chinese, and the control the pointer stops on is named.
- A snapshot stored, updated or deleted by an AI assistant leaves the operator's selection alone.
- The window no longer repaints as a whole 20 times a second. A webcam head tracker that fails to start is retried less and less often.

**AI assistants (MCP)**
- **Undo puts back everything a change moved, and only that:** the other speakers of an array, the sound an effect preset or mode replaced, and the right EQ band. That includes the positions of inputs put into Shared Position, and what you hear of a gradient map or a sampler set. Undo and redo are refused, with the reason, when the value has been changed since or no longer exists.
- Positions sent to other inputs no longer slow the app down after an assistant has placed some.
- `channels_shift` moves everything or nothing. A tool that gave up waiting no longer runs later, and one that changed nothing leaves no undo step.
- EQ values with a missing or wrong band are refused, and so are sampler sets that do not exist. The cluster input order is given in channel numbers, everywhere.
- An EQ band can be switched off with `wfs_set_parameter`. Up to 128 outputs and 32 reverbs can be set. Numbers that are not numbers, or out of range, are refused.
- The help pages for gradient maps and tracking said the opposite of what the app does in two places.
- `session_save` and `input_set_effect_send_level` accept the confirmation they ask for. `output_apply_array_geometry` without an orientation turns the speakers square to their line, instead of to -1 degree.

**Installation**
- The Windows installer and the Linux archive include the built-in HRTF set. The Linux `install.sh` no longer nests folders on an upgrade.
- Linux: starting WFS-DIY with a show while it is running opens the show in the running one, for each account of the computer. A system-wide install appears in the applications menu. VST3 and LV2 plugins share one Master. The touchscreen udev rule is gone: the app does not need it.
- The licences and third-party notices are in every package, with NVIDIA's runtime listed.

### Chore / Internal
- Releases build the tag they are started for, stop when the GPU libraries or the head tracker are missing, and use third-party actions pinned by commit. The OpenCV installer, Inno Setup and `wfs_hip.dll` are checked against their hashes: Inno Setup is version 6.7.4, whatever the build machine has.
- New control-replay drivers `qlab_export_check.py`, `tcp_target_check.py`, `mcp_undo_check.py` and `edge_cases_check.py`; self-test E12. `spatcore-tests` covers late GPU blocks, worker alignment, the reverb feed, FDN size and buffer-size changes; `WFSPluginLinkTest` covers the azimuth and the addresses of the Custom profile. `spatcore-tests` also covers short delays in the Output Buffer worker, GPU reverbs at large buffers, and the time of the reverb after a hold-up.
- spatcore pinned to c218bd4.
- `wfs_hip.dll` is still the one built before the impulse-response fix above, so on AMD GPUs adjusting the length or trim of an impulse response can still cut its tail. It is to be rebuilt on an AMD machine.

## v1.0.0beta75 — 2026-12-26 (also tagged plugins-v0.0.12)

### Changed
- **Shows with a stored pitch sound different.** The pitch of a speaker, a reverb node or an effect feed tilted its directivity the wrong way: a speaker aimed down played as if aimed up. +90 is straight up now, as documented. Check the pitches that were set by ear.
- **An ADM Track no longer moves an input that has no ADM mapping, which is the default.** Assign one to the input on the Network tab. The plugins send the ADM position as it is and the app applies that input's mapping; they used to convert with a fixed 10 m field.
- **Update the app and the plugins together.** An ADM Track reads its starting position from an address older versions of the app do not have.
- **QLab effect cues need exporting again.** They now name the effect in the address, so that several sent together all arrive.
- **One Ctrl+Z takes back one edit.** Buttons, menus, typed values, arrow keys, Set All Inputs and finger drags on the Map joined the last fader drag, and one undo took them all back.
- Stream Deck: Height Factor 0 / 100 % is on a button, and the effect send is switched only by its own button. Both were also on the press of a dial, whose press-and-turn is the fine step.
- MCP: the bypass menus of the reverb compressor and expander read Active / Bypassed.

### Fixed

**Sound**
- **The convolution reverb no longer plays the dry signal, louder than the reverb, while its impulse response loads,** or for good when there is none. After Stop and Start the old tail no longer resumes. "No IR loaded" unloads it, and a show with its own `hall.wav` no longer plays the last show's.
- **Floor reflections** keep their distance from the direct sound with Haas, latency trims and Minimal Latency. Their filters and diffusion are there from the start, and a cue that only switches them works without a source moving.
- Reverb sends, reverb returns and effect sends fade over 20 ms when they are muted or switched, instead of clicking.
- Outputs added to a show go to free hardware outputs, never to one in use or to the headphones' pair. Closing the patch window in any way stops a held test signal.
- A recall, a change of audio device or a cell edit no longer moves an input with an active sampler back to its set's position. Edited cell times, offsets and levels are heard. A set deleted or a show reopened no longer leaves the sampler silent.
- Gradient maps and sidelines follow a change of stage size, shape or origin at once.
- A show keeps its GPU algorithm when it is opened on a computer without that GPU, or after the GPU has failed. The CPU stands in for the session, and the menu says so.
- macOS: restarting the engine with a GPU algorithm no longer keeps the memory of the one before.

**Tracking, OSC and cues**
- **RTTrP tracking works.** Packets were not read as the specification lays them out.
- **PSN** receives on the chosen interface on macOS and Linux too, the interface is remembered, and rotations are read in radians.
- **MQTT:** the show's tag table and JSON names are used, and switching it off while the broker is unreachable no longer freezes the app.
- Receivers follow the show that is opened, and inputs added while they run are smoothed.
- ADM-OSC input ports open with the show. Azimuth, elevation and distance sent one by one end where all three together do.
- **Cues fired together keep their order:** a level sent right after a snapshot load stays, a fade starts from the value set just before it, and X and Y are limited together.
- QLab and Go.dot exports carry the polar AutomOtion destination, the reverb send mute and all EQ bands and delay taps. Go.dot hears of added and removed channels before a cue names them.
- Several quick steps from the tablet all count.
- `/wfs/input/muteMacro`, `/wfs/reverb/muteMacro` and `/wfs/effect/muteMacro <ID> <1-25>` apply the macro. They were accepted and did nothing.

**Clusters**
- **A Shared Position cluster moves by as much as it is moved.** From the Clusters tab, the Space Mouse, the Stream Deck, the arrow keys or the AI it moved once per member. Rotation, scale and the tablet's pinch turn and scale its offsets, and one undo brings every member back.
- The Clusters tab follows changes made by OSC, a preset cue, the Stream Deck or the AI. Reload Input Config keeps the order of the members.

**DAW plugins**
- ADM Tracks start from the position the app has, and their positions are limited to 50 a second. The ADM-OSC profile no longer sends X on all three axes, and its half-widths are half-widths; existing projects keep their field and show its real size.
- The Master's address and ports are saved with the project. Enabled off sends nothing.
- A bypassed Track sends nothing, so several can be stacked on one input. The one that takes over sends its position.

**Files and undo**
- Files that list more channels than the app has are loaded up to its limits.
- A show saved before effects existed no longer opens with the last show's effects. Opening a show no longer erases its headphones pair or saves the last show's patch into it, and the Sampler tab shows its sets.
- Undo in the gradient map editor belongs to the input on screen. Undoing an ADM mapping edit no longer changes the master level too.
- Adding a channel no longer lays out inputs again that the AI or OSC had placed.

**Windows and controllers**
- Position, offset and name boxes can be typed into while the input is tracked.
- A click on an EQ marker selects the band and no longer changes it.
- A two-finger scroll on the patch matrix no longer patches. Patch edits reach the headphones at once.
- Lock and Enable on several gradient shapes no longer give them all the same fill, and clicking into a value box no longer switches the layer on.
- Snapshot scope: the channel numbers and parameter names stay with the grid when it scrolls, and the grid is complete on tall screens.
- Selecting a reverb node on the Map no longer aims it and its neighbour at the centre.
- After a change of origin, inputs, outputs and reverbs are each shifted once.
- Choosing another impulse response shows the tail length in use. After Clear Solo the output meters show the outputs again. A removed network target is disconnected at once.
- An audio device that has outputs only can be opened, and one that does not open says why.
- Effects "Mute Group" mutes the group when any of its members plays.
- Stream Deck: EQ bands switched off and on keep their shape (on the tabs too); reverb dials follow "Apply to all nodes"; reverb EQ and dynamics can be undone; buttons go dark when switched off; the reverb Algorithm page stays while a dial is turned; position dials leave a source outside the stage where it is, unless it is constrained.

**AI assistants (MCP)**
- Menus for the gyrophone, the target protocol and the binaural output store what they say.
- Undo leaves alone a channel that has taken over the number of a deleted one, a refused undo no longer blocks the next one, and the history gives the index that a targeted undo takes.
- The assistant is no longer told that changes save themselves.

**Installation**
- macOS releases include the webcam head tracking. The build of its plugin had been failing unnoticed.
- Windows: libraries and tools are looked up in the app's folder and the system's only, not in the folder of the show being opened.
- Linux: uninstalling the plugins for the current user leaves the app's launcher. The uninstallers already released still delete it; running the app's `install.sh` again brings it back.

### Chore / Internal
- DAW plugins 0.0.12: the plugin changes above.
- New control-replay drivers `tracking_protocols_check.py`, `shared_cluster_check.py`, `adm_osc_check.py` and `cue_order_check.py`; self-tests G17 to G23, N15 and E11; `WFSPluginLinkTest` covers ADM Tracks, the Master's saved state, Enabled and bypass.
- The five Metal backends are compiled with ARC (`metalArc` compiler flag scheme in the `.jucer`).
- spatcore pinned to main b5172c6 (PR #43). Offline renders: every CPU speaker and reverb path and every effects module unchanged; `effects/engine` changed as intended, because sends glide to a new level (the Windows baseline is updated, others are recorded on their machines).
- CI builds the head-tracker plugin as the release does, and a failure there stops a release.

## v1.0.0beta74 — 2026-12-25 (also tagged plugins-v0.0.11)

### Fixed
- **Output EQ over OSC reaches the band it names.** `/wfs/output/EQgain <ID> <band> <value>` and its siblings always wrote band 1, and several bands sent together kept only one. A band outside 1 to 6 is now refused. The app also sends EQ changes with their band, one message per band, so another WFS-DIY can follow them. The same burst fix covers the reverb pre-EQ.
- **An AutomOtion start uses the destination sent just before it.** Sent together, as a QLab group does, the start could run first and fly to the previous cue's destination. The next cue's values, sent right after a start, no longer reach it either.
- **ADM-OSC messages for single axes no longer undo each other** when they arrive together (`/x` and `/y`, or `/azim`, `/elev` and `/dist`).
- **OSC targets listed after a tablet receive X and Y positions.** They received everything else.
- **A steep reverb EQ shelf can no longer silence the reverb and the outputs it feeds.** Slopes above 1, which OSC and MCP accepted, made the filter unstable or gave it no valid settings at all. The slope now stops at 1, and an EQ band that receives an invalid sample recovers by itself.
- **The Space Mouse moves only what is on screen.** On the Inputs tab it also moved the whole cluster last selected on the Clusters tab. Cluster handles selected on the Map now follow it, and on the Clusters tab it moves the cluster shown there.
- **A Space Mouse unplugged or switched off while pushed stops moving its source.**
- **Stream Deck: the Map's Inputs button opens the Inputs tab on the selected channel.**
- The Getting Started wizard ends on the Map, not on the Clusters tab.
- **Undo on System Config and Network takes back one edit.** One Ctrl+Z took back every edit since the last load, output and reverb counts and the Processing button included, while the audio engine kept running as it was. Changing the output or reverb count is now like changing the input count: it cannot be undone, and it clears the undo history. Undo now also leaves alone the settings it could only change on screen: processing, the algorithm, the project folder, tracking, and the controller and sampler device choices.
- **Opening a show no longer keeps parts of the one before it.** Extra gradient map shapes, sampler sets and network targets of the previous show stayed, the targets still connected, and were saved into the new show. The same goes for reloading a show over unsaved additions.
- **Sampler sets are no longer lost on reload** after one is deleted and another added. A project saved in that state loads with all its sets, as long as it has not been loaded and saved again since.
- **A damaged project file no longer leaves half of one show and half of another.** Opening or reloading a project first checks that its files can be read; if one cannot, the status bar names it and nothing changes. With a file missing, the others still load, the audio engine now follows them, and the status bar says what is missing.
- **Reload Complete Backup works.** It always answered that there were no backups. It brings back the files as they were before the last complete save, from existing backup folders too.
- **A show reopens with the algorithm it was saved with.** Only the CPU Input Buffer came back: Output Buffer and both GPU algorithms were refused on load as out of range, with nothing but a log line, and the show ran on the CPU Input Buffer.
- **Output Buffer plays with audio buffers under 64 samples.** With 32 or 48 samples it was silent, with no message. At 16 samples both CPU algorithms were.
- **A single change of an effect delay glides for the Glide time** (at least 100 ms), not for as long as the delay had been still: after five minutes at one value the next change took five minutes to arrive. The same goes for the binaural monitor and the reverb and effects feeds when a source jumps a short way.
- **A GPU that stops no longer leaves the PA silent.** When the GPU fails while running, or does not come back after a change of buffer size or device, WFS-DIY switches to the CPU version of the same algorithm, restarts processing, and says so in the status bar and the session log. A GPU reverb is replaced by its CPU version in the same way. Check that the CPU can carry the show before relying on it.
- **Linux: the app plays for a user without realtime rights.** Where the system refuses realtime priority, no audio worker started and every algorithm was silent, with no message. They now run at normal priority, and the session log says so.
- **DAW plugins show the app's values after a project is opened.** They could not read the values of a loaded project, nor follow a snapshot recall, and kept their own. The first touch of one position control then sent all three axes, and the source jumped. Both the app and the plugins are corrected; plugins of this version also read an older app when they connect.
- **DAW automation returning to a value it has already sent is sent again** when the operator, a snapshot or a restart of the app has changed it in between. The channel stayed where the operator had left it. The same goes for an ADM Track returning to the position the app last gave it.
- **Disconnecting or removing the Master plugin right after connecting no longer risks crashing the DAW**, and changing a Track's Input ID no longer freezes it while the app is slow to answer. The plugins now ask for all current values in one request, in the background.

### Changed
- Reverb pre-EQ and post-EQ slopes range from 0.1 to 1 (was 20). The app has no dial for it; only OSC, MCP and project files could set it. A higher value in a project file is not loaded (the band keeps 0.7 in a new session), and the session log says so.

### Chore / Internal
- DAW plugins 0.0.11: the three plugin fixes above.
- spatcore pinned to main 3aba869 (PRs #40 to #42): OSC ingest in arrival order with sub-indexed and barrier addresses, shelf slope limit, controller disconnect event, load validator applied to appended nodes, optional longest ramp in `DelayTargetSmoother`, GPU failure reporting. Offline renders: every speaker and reverb path is bit-identical; `effects/delay` and `effects/engine` change with the glide fix, so each machine's baseline needs `offline-render --path effects --check <file> --update`.
- New plugin test `WFSPluginLinkTest` (CMake target, not in the packages): the Master and Track processors against a stand-in for the app.
- New control-replay driver `osc_routing_check.py`; `osc_replay.py` covers EQ bands and AutomOtion order.

## v1.0.0beta73 — 2026-12-18

### Fixed
- **Scrolling an open help card no longer zooms the Map.** With the Map's help card open, the mouse wheel zoomed the map behind it even while the card's text was scrolling, and again once the text reached its top or bottom. An open help card now keeps the wheel (and a trackpad pinch) to itself, on every tab. While a card is open, the wheel elsewhere on the Map zooms at its normal speed again instead of twice as fast.

### Chore / Internal
- spatcore unchanged (main 99c32ce).

## v1.0.0beta72 — 2026-11-29

### Fixed
- **USB touch screens work in WFS-DIY on macOS again.** Since beta68 a touch screen could do nothing in WFS-DIY while still working as a mouse in macOS, which looked like a missing permission. WFS-DIY remembers which display each touch screen covers, and it used a number macOS gives each display; macOS can renumber a display when cables, ports or a restart change, and the touch screen then matched no display and every touch was dropped. A touch screen now finds its display by the display's own identity, and with a single display connected it always goes to it. Settings already saved work as they are.

### Chore / Internal
- spatcore pinned to main 99c32ce (PR #39).

## v1.0.0beta71 — 2026-11-29

### Fixed
- **The status bar's OSC mode works on the Effects tab.** Hovering an Effects control now shows its OSC address, with the effect, band or tap number filled in. Before, the whole tab showed nothing. The addresses come from the same tables the OSC router uses, so what the status bar shows is what the app accepts. Rows that take a packed value spell out what to send: the chain tiles show the channel's current module order as a ready-to-send string plus the hovered tile's own token, and the output mutes and the All Sends On/Off rows say what each value is (0 or 1 per output, input or effect).
- **More Effects controls have help text in the status bar**: Channel Parameters, the send matrix, the sub-tab bar, the help card buttons and the EQ graph, whose help never showed.
- **Help panels scroll long text and stay inside the window.** Long help texts were squashed or ran off the edge of the window. A scrollbar now appears when the text doesn't fit (a touch drag scrolls too). A card that would run past the top or bottom of the visible area is moved and limited in height, and grows back when there is room again.
- **The status bar's Help/OSC menu shows both choices in full screen.** Near the bottom of the screen, a dropdown menu lost an item behind a scroll arrow. It now opens above its box at full height.

### Chore / Internal
- spatcore unchanged (main 7bdf4ab).

## v1.0.0beta70 — 2026-11-24

### Changed
- **On macOS, full screen stays on the current desktop.** The green button used to send a window to a Space of its own, so the other windows and displays slid away. Now it, Ctrl+Cmd+F and the system full-screen shortcut make the window fill its whole display where it is, with the menu bar and Dock hidden while it covers a display that has them. The window keeps its title bar, so the green button (or the same keys) brings back its previous size and place, from a mouse or a touch panel. While full screen it can't be moved or resized. This works for every resizable window: main, Map, Level Meters, Network Log, Snapshot Scope, Array Helper, Audio Interface and AI history.

### Fixed
- **A full-screen window can still be minimised on macOS** (Cmd+M or the app's own minimise): it leaves full screen and minimises as a window. Closing, hiding or minimising a full-screen window, or unplugging its display, gives the menu bar and Dock back as they were, including a menu bar set to hide itself.

### Chore / Internal
- spatcore unchanged (main 7bdf4ab).

## v1.0.0beta69 — 2026-11-24

### Added
- **AI assistants (MCP) can work with the effects channels.** Every effect parameter has its own tool, including the EQ bands, the two dynamics stages and the delay taps. New tools read a whole effect (`effect_get`), set the module order and switch modules on and off, set one effect feeding another, flush an effect's tails (`effect_clear`) and create or delete effect channels. A reverb type selected over MCP expands into its preset as it does from the panel. A new knowledge resource explains what effects channels are for, with the steps for each use.
- **AI assistants can draw on the Map.** They can list, add, change and delete the outline shapes of the Map tab.
- **AI assistants can rearrange the inputs** (`input_move`, `input_reorder`) and, behind the operator's safety gate, renumber them (`input_renumber`). They see which inputs are stereo in the session summary, and the summary now lists the effect channels.
- **More settings are reachable over MCP**: the Live Source Tamer peak and slow compressor switches (without them its thresholds and ratios did nothing), the AutomOtion destination mode (so polar movements work), each input's ADM-OSC mapping, the binaural renderer's HRTF settings (render mode, SOFA file, listener offset and ear height, head size, head turn and tracker), the Remote pad layout, and which pad zone plays an input.
- **AI assistants (MCP) can prepare shows further**: store, update and delete snapshots and edit their scope and MIDI trigger; write snapshot and sampler-set cues into QLab and Go.dot; store and read cluster LFO presets; move, rotate and scale a whole cluster; draw, remove and stack gradient-map shapes; rescale or shift positions after a stage change; reset the effect return positions; read and change the audio patch while processing is stopped; and lay out speaker arrays as the Wizard of OutZ does.

### Changed
- **MCP no longer starts or stops anything time-sensitive.** Snapshot recall, AutomOtion transport, LFO on/off, LFO preset recall and sampler playback stay with the operator, because an assistant's response time is no cue timing. The tools that switched an LFO on or off or paused an AutomOtion were removed; their settings can still be prepared.

### Fixed
- **Network settings changed by an AI assistant (MCP) take effect at once.** A target's address, port, protocol or switches, the OSC source filter, tracking and OSC Query used to change only after the project was reopened, while the assistant was told the change was made. Assistants can now also add and remove network targets, and a target is found by its row even after one was removed.
- **Output changes made over MCP follow Apply to Array**, as they do in the Outputs tab, and undo puts every array member back. An assistant can still change one output alone.
- **Reverb and effect mutes can be set over MCP**, one output at a time or with the tabs' mute macros (mute all, invert, odd/even, one array); the old macro tools set a number and changed nothing.
- **Gradient maps over MCP use real units**: a layer's white and black in dB or metres as in the editor, and shapes placed and sized in stage metres (they were limited to 0-1 and about 2 m).
- **Sampler over MCP**: a set's cells can be chosen, and choosing the sampler controller switches the sampler on as the System Config selector does.
- **All 16 cluster LFO preset slots can be renamed over MCP** (only 1-10 could, through a tool that claimed to name a cluster).
- **The binaural HRTF settings and the Remote pad layout are part of every session.** A project that had never had them set had no place to store them, so OSC and MCP writes to them were dropped; they now start at their defaults.
- **EQ shapes set by name over MCP land on the shape named.** Choosing "LowCut" for an output or reverb EQ band wrote the band's OFF value and the other shapes landed on the wrong shape, because the label's position in the list was written instead of its value. Numbers sent for these shapes are now checked against the real shape values too.

### Chore / Internal
- spatcore pinned to main 7bdf4ab (PR #37: a keyed, linked entry in the dynamics module; PR #38: the MCP knowledge resource for the effects channels).
- MCP coverage audit with its findings and decisions: `Documentation/MCP/mcp-coverage-audit-2026-11-24.md`; new control-replay driver `mcp_coverage_check.py`.

## v1.0.0beta68 — 2026-11-22

### Fixed
- **Windows: F3 and several numpad keys no longer open the wrong prompt or tab.** Since beta67, F3 started a Reverb channel selection (instead of link group 3 on the Effects tab), and numpad 9, /, 3, -, . and 8 acted as the I, O, C, M, N and H shortcuts. The letter shortcuts now match only the letter keys themselves, still in either case (Linux).
- **The multitap delay's panel follows its own Taps and Tap Mode.** Changing the number of taps or switching between Pattern and Manual left the tap rows dimmed as they were, so Manual looked as if it did nothing (the sound did change). The rows now follow at once; in Manual mode the base Delay Time and the Pattern dim instead, since only the tap times are used, and Feedback Tap offers only live taps.

### Changed
- **The multitap delay's Pattern mode shows its own tap times, and Manual starts from them.** In Pattern mode the tap rows show the times the pattern plays (following Delay Time and Pattern as you move them). Switching to Manual, or grabbing a tap time while in Pattern, copies those times into the taps first and then switches to Manual, so nothing jumps. Linked channels each start from their own pattern; OSC and the Stream Deck do the same.
- **Chorus / Flanger sets the modulation's Delay to that voicing's starting point**: 2 ms for flanger, 15 ms for chorus.
- **Effects tab: the link Group is in the header**, where the Inputs tab has its Cluster, so it is visible on every sub-tab. Link mode and Mute Group stay on Channel Parameters.
- **Effects tab: "Post-Processing" is now "Effects Matrix"** (the sends matrix), on the tab, its help card and the Stream Deck page.
- **Effects tab: the header, the sub-tab strip and the content sit at the same height as on the Inputs, Outputs and Reverb tabs.**
- **Effects Settings: "Re-layout Effects" is now "Reset Return Positions"**, under its own heading so it no longer reads as part of the link groups. It does the same thing: put every effect return back on the default ring.

## v1.0.0beta67 — 2026-11-19 (also tagged plugins-v0.0.10)

### Added
- **Draw shapes on the Map as visual aids.** The new **Edit Shapes** button opens a drawing panel: lines (they may stay open), polygons, rectangles, ellipses and freehand outlines, each with its own colour, line width, dashes and a label. Shapes are outlines only, never affect the sound, and are saved with the system configuration. While the panel is open the inputs are locked so a show cannot be moved by accident; pan and zoom still work. Hold Shift to draw horizontal or vertical segments. Shapes copy to and from the gradient maps and keep their position; an open line copied to a gradient map is closed with a straight edge.
- **The tablet map shows the speakers and the drawn shapes.** WFS Control 2 1.0-beta_15 draws the speakers (orientation, array colour and number, hidden ones left out) and the shapes exactly where the desktop does. Both follow every change, and the tablet has its own switches to hide them. Older tablets ignore the new messages.

### Fixed
- **On Linux the letter shortcuts now work.** *I*, *O*, *R*, *N*, *C* and *M* (open a tab), *H* (help cards), *L* (stereo lock on the Map) and Ctrl+Z / Ctrl+Y / Ctrl+Shift+Z (undo, redo) did nothing on Linux, because JUCE reports letters there as the character typed (lower case) where Windows and macOS report the upper-case key code. They now match either case. The F keys were never affected.
- **EQ shelves and filters at low frequencies now have the gain you set.** The output EQ, the reverb EQ, the effects EQ and the effects modules built on the same filters computed in single precision, which put a 20 Hz shelf's level up to 0.8 dB off (more the deeper the cut) by an amount that depended on the computer. They now compute in double precision.

### Changed
- **Gradient maps copy every selected shape, not just the first**, take Ctrl/Cmd+C and Ctrl/Cmd+V, and a pasted layer can now be undone.

### Chore / Internal
- DAW plugins 0.0.10: the same plugins built on JUCE 9.0.6, which fixes memory leaks in the AU wrapper, a possible crash in the VST3 wrapper when the host offers no context menu, plugin window scaling on Windows (REAPER included), and plugin editors on macOS in hosts that run plugins in a separate process (Logic on Apple Silicon).
- spatcore pinned to main a5713e8 (PR #35: the shared biquads in double precision). offline-render: win-dev-nvidia effects hashes re-baselined (CPU WFS and reverb renders unchanged).
- JUCE 9.0.6 (from 9.0.5). No code changes needed: the Projucer resave only moves the version stamp. The release fixes popup menus, alert boxes and child windows that were ordered wrongly against always-on-top windows on macOS, Windows and Linux (X11), WASAPI devices with inputs only that received no input, and file paths on Windows network shares (UNC) and drive-relative paths. It also improves PopupMenu and TreeView accessibility. spatcore pinned to main af6bdf4 (PR #36: its minimal-app example moves to 9.0.6; no source change).

## v1.0.0beta66 — 2026-11-11 (also tagged plugins-v0.0.9)

### Fixed
- **On macOS and Linux, WFS-DIY no longer quits silently when a TCP peer hangs up.** Writing to a TCP connection the other side had just closed (the TCP OSC sender, the MQTT tracking client) raised SIGPIPE, which ended the process without a word. The write now fails, and the existing reconnect paths take over. The DAW master plugin's OSCQuery client gets the same protection without touching its host's signal handlers, so the DAW no longer dies if WFS-DIY closes between connect and write (plugins 0.0.9).
- **The remote-control WebSocket server can no longer be stalled by a malformed frame.** A frame claiming a 64-bit length with the top bit set held a server thread forever while memory filled; it is now refused with a close, as RFC 6455 requires. The WebSocket client no longer crashes on a handshake reply without `Sec-WebSocket-Accept`.
- **The head-tracker dongle search leaves unrelated serial ports alone.** It probed every serial port every 5 s; a port that did not answer as a dongle is now skipped until the port list changes or a 10-60 s back-off expires.

### Changed
- **The log says more about a show that clicks.** Reverb-feed and effects-return underruns are logged once per second; "Audio device changed" carries channel counts, latencies and a diff of the device list. On macOS the log also records the CoreAudio device's clock source, nominal vs measured sample rate, buffer, latencies, running state and exclusive owner, and follows their changes and HAL overloads. The dongle's "lost" message is written once with a repeat count instead of every 5 s.

### Chore / Internal
- DAW plugins 0.0.9: the master plugin's SIGPIPE-safe OSCQuery write, and the juce_simpleweb update below (the plugins link the same vendored copy).
- juce_simpleweb: vendored copy updated to pob31/juce_simpleweb a793281 (the tree Go.dot pins): 338035e (oversized frame length refused), a793281 (upstream 73f6499, `Sec-WebSocket-Accept` checked before use), b72ec94 (`start(0)` reports the bound port). No API change.
- headtracker pinned to 612f6ed (serial-probe back-off).
- release.yml skips `plugins-v*` tags: publishing plugins-v0.0.8 had started the app workflow, whose version gate then failed.

## v1.0.0beta65 — 2026-11-02 (also tagged plugins-v0.0.8)

### Added
- **On Linux with GNOME, multitouch on a touch screen is no longer cut short by GNOME's own gestures.** GNOME Shell takes three-finger swipes and edge drags for itself, even inside a fullscreen application, and WFS-DIY lost those fingers mid-move. The Linux installer now offers a small GNOME Shell extension that turns those gestures off while a WFS-DIY window is open and gives them back when it closes. It comes from spatcore and is shared with Go.dot and later spatcore applications: one copy serves all of them, and uninstalling WFS-DIY leaves it in place while another of them still uses it. Log out and back in once after installing it; `gnome-extensions disable spatcore-touch@spatcore` turns it off.

### Changed
- **The macOS app needs macOS 12 (Monterey) or later.** It ran on 10.13 until now. JUCE 9.0.5 raises the minimum, because Xcode 27 builds nothing older. The DAW plugins still run on 10.13.

### Fixed
- **Malformed project files, OSC packets, JSON requests and audio files can no longer crash WFS-DIY.** JUCE 9.0.5 limits how deeply XML, JSON, ValueTree data and OSC bundles may nest, caps XML entity expansion, no longer reads external DTD files named by an XML document, and checks PNG, GIF, WAV and AIFF headers before trusting them.

### Chore / Internal
- DAW plugins 0.0.8: the same plugins built on JUCE 9.0.5 (its hardening covers the session state they restore and the OSC the master reads; macOS still 10.13).
- JUCE 9.0.5 (from 9.0.4). Message boxes give each button an explicit result code (the codes they had before, so no handler changes meaning) and a Cancel role on their Cancel button; `WfsLookAndFeel` builds alerts through `createAlertWindowForOptions`. The release also fixes some Direct2D presentation, WinMM MIDI, X11 and VST3 hosting issues. spatcore's minimal-app example moves to 9.0.5 on spatcore's own `juce-9.0.5` branch.
- spatcore pinned to main after PR #34: PR #33 (the macOS touch reader takes a display's area from `logicalBounds` instead of the deprecated `totalArea`, which JUCE 9 builds warned about), PR #34 (the GNOME Shell extension and its `gesture-hold.sh` installer helper, under `controllers/touch/linux/gnome-shell/`; WFS-DIY's own copy is gone).

## v1.0.0beta64 — 2026-10-31

### Added
- **Touch screens on macOS are shared with other spatcore applications, Go.dot among them, on the same computer.** A finger on the other application's window is left to it. Only one of them moves the cursor from touches outside both; when it quits, the next one takes over. The last one to quit puts the panels back in mouse mode, and quitting WFS-DIY while Go.dot still runs leaves them in multitouch mode for Go.dot. The screens are placed once for all of them: WFS-DIY no longer offers its circles for a screen already placed in Go.dot. Settings move to `~/Library/Application Support/spatcore/touch/panels.settings`; WFS-DIY's own are copied there on first launch.

### Fixed
- **On macOS, a touch screen is a mouse again after the last touch-enabled application quits.** The panel was reset while WFS-DIY was still reading it, and it came straight back in multitouch mode; the reset now waits until WFS-DIY has let go of it. A touch screen that has no mouse mode of its own (the iiyama's, for one: macOS never uses it as a pointer, with or without WFS-DIY) is left alone, and the log says so.
- **Two identical touch screens each go to their own display.** Two identical monitors can report the same identity, down to the serial number, so both touch screens went to the same display. Each display is now also told apart by the connection macOS gives it; screens placed by an earlier version keep their display wherever it is unambiguous.
- **WFS-DIY no longer asks to identify a touch screen whose display is merely unplugged.** It asks only for a touch screen that was never placed, or whose display can no longer be told apart from another.

### Chore / Internal
- spatcore pinned to main after PR #32: PR #30 (`TouchPanelRegistry`: file locks the system releases even when an application crashes), PR #31 (spatcore-tests links the touch registry), PR #32 (the mouse-mode reset waits for the HID manager to close; identical displays told apart).

## v1.0.0beta63 — 2026-10-31

### Added
- **Two or more touch screens on macOS, each on its own display.** With one display, a touch screen still needs no setup. With two or more, WFS-DIY shows a circle on every display, in a different place on each, the first time a touch screen has no display yet; touch the circle once on each touch screen, and each one is assigned to the display it covers. **System Config > Touch Screens: Set Up...**, in the UI section where Windows has its Screen Rendering row, lists the connected touch screens and lets you choose each one's display, run the identification again, turn off cursor moves from touches outside WFS-DIY, or open a screen exclusively. Assignments follow the display itself, not its place in the list, so they survive rearranging or reconnecting the displays. Tested with a 16" ILITEK and an iiyama touch screen side by side.

### Changed
- **On macOS, touch screens work as a mouse again after WFS-DIY quits.** WFS-DIY switches a touch screen to multitouch mode, in which macOS no longer uses it as a mouse; until now it stayed so until it was unplugged. On quit, WFS-DIY now resets it on USB, and it comes back as macOS's single-pointer touchscreen. Not after a crash or a force-quit: unplug it and plug it back in then. With two touch screens, macOS sends both to the main display; that is how macOS treats touch screens, and WFS-DIY's own handling of them applies only while it runs.

### Fixed
- **The mouse and touch take turns on the Map.** The mouse could take a marker from under a finger, or pan and zoom the view while a finger dragged a marker, which made the marker jump. While a finger is down on the Map, mouse clicks, drags and the scroll wheel do nothing there; while the mouse button is down on it, a finger is ignored. Each works again as soon as the other lets go.
- **A tab no longer hides the Map in the middle of a drag.** Touching or clicking a tab while a marker was held on the Map switched tabs under the finger. While anything is pressed on the Map, the tabs wait; with the Map detached in its own window, they stay free.
- **A detached window fills the display it is on.** The Map, Level Meters, Network Log, Output Array Helper and Audio Interface windows took their largest size from the main display, so on a taller second display (a 16:10 touch screen beside a 1080p main display) a zoomed window stopped short of the bottom. Their largest size now follows the display they are on, and a window dragged onto a smaller display shrinks to fit it.

## v1.0.0beta62 — 2026-10-30

### Added
- **Multitouch on macOS from USB touch screens.** macOS treats an external touch screen as a single mouse, so until now a Mac could not move two sources at once. WFS-DIY now reads the panel itself, and every finger reaches the Map, dials and matrices as a separate touch, as on Windows: ten fingers at once on the 16" ILITEK panel. When the panel connects, WFS-DIY switches it from mouse mode to multitouch mode. From then on macOS no longer uses it as a mouse, until it is unplugged and plugged back in.
  - Touches on a WFS-DIY window's title bar close, minimise, zoom and move it; just outside its sides and bottom, they resize it.
  - The panel needs the **Input Monitoring** permission, which macOS asks for once. For touches outside WFS-DIY to move the cursor, it also needs **Accessibility**; without it they do nothing.
  - With one display, the panel needs no setup.

### Fixed
- **Turning the binaural Orbit dial no longer freezes the window.** Each step of the dial redrew the whole System Config tab, measuring every help card's text, and a touch drag sends steps faster than that, so the window fell further and further behind the finger until it froze. The tab now redraws its layout only when a control is shown or hidden.
- **The ADM-OSC handles can be caught with a finger.** A touch now reaches about 22 points around a handle instead of 10 (3.5 mm on a 16-inch screen), and takes the nearest handle. The mouse is unchanged.

### Chore / Internal
- macOS builds apply a one-line JUCE patch (`canUseTouch()` returns true), shipped by spatcore (PR #28) with the script that applies it: `tools/apply-macos-juce-patches.sh`, run by CI and the release script and again after every JUCE submodule update. `WFS_TEST_TOUCH_INJECT=1` fails on a build without it. `WFS_TOUCH_TRACE=1` logs every finger.

## v1.0.0beta61 — 2026-10-29

### Fixed
- **WFS-DIY no longer freezes with the CPU reverb running.** The reverb's worker threads could lose track of a finished piece of work between two blocks, and the reverb thread then waited for it forever. The screen froze a second later, because the window checks a reverb statistic once a second and waited behind the stuck reverb thread; sound kept playing, so the app had to be force-quit. More inputs, stereo inputs and effects make this likelier, but any CPU reverb (SDN, FDN, IR) could hit it. The workers now keep their count straight, and the window no longer waits on the reverb thread.

### Added
- **The log says when the reverb stops.** If the reverb engine produces no audio block for 2 s while processing runs, the session log records it, and records when it starts again.

## v1.0.0beta60 — 2026-10-19

### Changed
- **The Snapshot Scope window says whose scope it is.** With a snapshot selected, its title reads "Scope of the selected snapshot:" and names it; with none, "Scope for the next snapshot to be stored". OK keeps a scope only for the next snapshot, and a selected snapshot's window opens from its file each time, so a grid edited on a selected snapshot and closed with OK came back unchanged, with nothing on screen to say why.

### Added
- **An [X] clears the snapshot selection, in the Scope window and on the snapshot row.** In the window it sits beside the snapshot's name: the selection goes, and the window reopens in place as the next snapshot's scope, keeping the grid as edited (the MIDI note stays with the snapshot, as with OK). On the snapshot row of the Inputs and Effects tabs it sits right of the selector; with the Scope window open it does the same as the window's [X]. Picking another snapshot while the window is open reopens it on that snapshot's saved grid.

### Fixed
- **Closing the Scope window and opening it again at once no longer closes the new window.** The deferred teardown of the old window could destroy the one opened after it.

### Chore / Internal
- The `WFS_TEST_RENDER_UI` render also draws the Scope window with the project's first snapshot selected, then after its [X], and logs the selection that is left.

## v1.0.0beta59 — 2026-10-18

### Fixed
- **Go.dot sends WFS-DIY's cues as bundles even when WFS-DIY was started first.** Started before Go.dot, WFS-DIY could end up telling Go.dot it does not read OSC bundles, and Go.dot then sent a snapshot cue one message per datagram: a 64-input recall took about 6 s instead of a fraction of a second. When Go.dot answers that shorter declaration, WFS-DIY now says once more that it reads bundles, and a Go.dot from 2026-10-18 or later switches the device's Bundles on. An older Go.dot does not answer, and WFS-DIY keeps to the shorter form.

## v1.0.0beta58 — 2026-10-18

### Fixed
- **A large Go.dot snapshot cue arrives whole.** Firing a Go.dot cue that holds a snapshot of many inputs (72 inputs is about 5,300 messages) lost most of it on the way in: WFS-DIY's network queue held 256 items and dropped the rest without a word. The queue now holds 4,096 items and empties more of them at a time without holding up the screen, the network socket asks the system for a 4 MB buffer, and a dropped message is written to the log at once (it was written only after a thousand). WFS-DIY now tells Go.dot that it reads OSC bundles when it declares itself, so Go.dot sends such a cue a few dozen messages to a datagram, at its own pace. An older Go.dot that does not know this is declared to as before.
- **Exporting a large snapshot to Go.dot no longer loses part of the cue.** Its datagrams leave 5 ms apart, as WFS-DIY's other dumps do, instead of all at once.

### Chore / Internal
- spatcore (PR #25): OSCIngestQueue's FIFO cap and a time budget for each drain tick are settable, and a drop is reported at once and then once a second; OSCReceiverWithSenderIP asks for a 4 MB receive buffer. The tracking queue keeps its bounds.

## v1.0.0beta57 — 2026-10-17

### Fixed
- **Go.dot's answer reaches WFS-DIY when another app shares the computer.** Every cue WFS-DIY writes into Go.dot now names WFS-DIY as its sender, `/wfs`, as the first argument of `/godot/cmd/cue/capture`, and Go.dot answers that device. With S21_HiJack declared in Go.dot from the same computer, one of the two could receive the other's answer, and WFS-DIY then said Go.dot had not answered although the cue was written. Needs a Go.dot from 2026-10-17 or later: an older one refuses these cues ("bad-value").

### Chore / Internal
- The M6d self-test checks the sender on every chunk of a capture, and `godot_mock.py` reads captures with and without it.

## v1.0.0beta56 — 2026-10-14 (also tagged plugins-v0.0.7)

### Fixed
- **Typed numbers read a comma as a decimal point, and a field with no number keeps its value.** In the position, offset, AutomOtion, distance, parallax, reverb, sampler, tracking, ADM mapping, System Config, array helper and gradient map fields, "-2,5" was read as -2, or as -25 m where the field dropped the comma as it was typed. An emptied field, a lone "-" or a stray letter wrote 0: the origin for a position, 0 dB for the master level, a port of 0, a tracking scale that collapsed every tracked source onto the origin. The stored value is now put back instead, and a field clicked into and out of writes nothing. Ports and tracking offsets and scales are written when the field closes, not at each keystroke (typing 5000 bound ports 5, 50 and 500 on the way). The array helper outlines a field with no number in red and does not apply. The DAW plugins' Track value boxes and the Master's ADM widths read numbers the same way.
- **Switching binaural monitoring on no longer silences the PA.** Each time, every output went silent for 15 to 100 ms while the headphone renderer prepared itself.
- **No LFO change makes a source jump.** Switching an axis to Off now fades out the movement it was making; it dropped to the centre at once. Changing a shape, an amplitude or a phase glides into the new movement over a second, and switching the LFO off and on again within its fade carries on instead of restarting. The same goes for the effect returns' LFO and the cluster LFO, whose rotation and scale no longer jump to half their amplitude at Off. A jump of a few metres was heard as a click or a short dropout.
- **AutomOtion movements of whole turns run.** A relative cylindrical or spherical movement of 360° (or 720°, and so on), or an absolute target of the start plus a turn, ends where it starts and was refused as "Relative destination is (0, 0, 0)". A spherical movement whose elevation passes 90° now goes smoothly over the top; it stopped on the pole and then jumped to the other side.
- **Polar AutomOtion destinations sent by OSC are kept as sent.** `/wfs/input/otomoR`, `otomoTheta`, `otomoRsph` and `otomoPhi` were turned into the X/Y/Z destination, which the cylindrical and spherical modes do not use, so a polar movement could not be set up over OSC.
- **Sampler: a cell moves its input only while its note plays.** A preview, a sample played to its end or a very short tap left the input moved by the cell's offset for good. A sampler switched off mid-note no longer holds its input, and the note does not resume when it is switched back on.
- **Sampler: a quick tap on a cell with a long fade-in no longer bursts out at full level**, and the end of a short fade-out no longer lets the rest of the audio block through at full level.
- **Sampler: Height and the set's XY scale take effect.** Height scales the cell's height offset with finger pressure; the XY scale multiplies the Lightpad sensitivity (its default, 0.05, changes nothing). Both were shown and saved but never applied.
- **Sampler set cues are heard.** Choosing a set or switching the sampler on by OSC, the AI assistant, a QLab or Go.dot cue or a snapshot recall changed the setting but not what played. Opening a project or restarting the audio device loaded the first set whatever was stored.
- **Sampler values are held to their ranges** wherever they come from: a project, a snapshot, an imported sampler file, the AI assistant. A level stored as +40 dB played at +40 dB, and a malformed pressure curve could corrupt the audio.
- **Importing a sample never overwrites another one.** With 999 numbered copies of a name already in the samples folder, the next import replaced the last copy, and a failed copy left the cell naming a file that was never written. A failed import now says so. Translated in the eight languages.
- **The AI assistant's sampler and undo tools.** Nudging "set 1" adjusted set 2, and a nudged sampler value never reached the audio. Undoing a change to a sampler cell or set, a gradient map layer or shape, an ADM mapping or a network target reported success and changed nothing. The active set is chosen by its number. A change to a cell no longer moves its input back to the set's position, and the Sampler tab shows the change.
- **A Live Source Tamer radius of 0** with a source exactly on a speaker no longer sends invalid audio to that speaker with GPU rendering; the CPU path silenced it.
- **Impulse responses and sample files are named by file name only.** From the AI assistant, a path made the app open any file, or a network share, which hands it the Windows login. Impulse responses now load in the background, so an unreachable network folder no longer freezes the app, and one longer than 60 s is refused.
- **Network hardening.** The DAW Master plugin's ADM-OSC port and the app's QLab reply port no longer use JUCE's OSC receiver, which a deeply nested bundle could crash. OSC receivers are wired before they listen and disconnected before they are released: a message arriving during a port change could reach freed memory. The update check reads at most 1 MB and only links to the WFS-DIY releases on GitHub. The Master plugin's OSC Query client limits what it reads.

### Chore / Internal
- **Re-audit fixes, tested.** New self-test checks: G10–G15 (`WFS_TEST_VALUE_GATES`; G14 needs an audio device, `run_selftest.py --device`), E10 (`WFS_TEST_ENGINE_RECONFIG`) and O8–O10 (`WFS_TEST_CHANNEL_LIST`). `mcp_replay.py` and `osc_replay.py` gain checks outside their goldens. A mutant with each fix reverted fails the new checks. The stale `WFS_TEST_MUTES_PERSIST` test is updated, and five compiler warnings are fixed.
- **JUCE 9.0.4.** A patch bump of the vendored JUCE, from 9.0.2: the projects are resaved with its Projucer, and spatcore is re-pinned so its minimal app builds against the same JUCE. 9.0.3 was skipped because closing a Windows MIDI input whose device had been unplugged froze the app for about seven seconds. We reported it upstream with two other MIDI issues (JUCE #1756, #1757, #1758), and 9.0.4 carries the fixes. The snapshot MIDI input keeps its own Windows device notifications, since JUCE cannot report a quick unplug and replug on the classic Windows MIDI system. JUCE now builds Opus audio and WebP image support into every app by default; nothing here uses them, so both are switched off in the app and the DAW plugins, which keeps builds shorter and the app the same size. Verified with app Debug and Release, the plugin suite, spatcore's standalone tests, bit-exact offline renders on the CPU, effects and GPU paths, and all eight control-replay drivers, including the MIDI unplug and fast-replug cases.

## v1.0.0beta55 — 2026-10-10

### Added
- **Go.dot as a network client.** The Network tab's protocol menu offers **Go.dot**, beside QLab: Go.dot's address and port (8010), Rx and Tx on. Everything WFS-DIY writes to QLab it then also writes to Go.dot, in Go.dot's own protocol: a snapshot (Write to Go.dot), a snapshot load cue, a sampler set (Q) and a cluster LFO preset (Q). Where QLab gets one network cue per parameter in a playlist group, Go.dot gets **one cue holding every message**, sent in one datagram (or a few, for a large snapshot) instead of hundreds of round trips. **Storing or updating a snapshot again updates the same Go.dot cue** instead of adding another: the snapshot file keeps the cue's identifier. Go.dot answers each cue, and the status line says whether it was created, updated or refused, and why. With a QLab and a Go.dot target both set, the Snapshot Scope window reads "Write to QLab and Go.dot" and both get the cues. Translated in the eight languages.
- **WFS-DIY declares itself to Go.dot**, on connecting, when OSC Query starts and whenever the snapshots change, so Go.dot lists WFS-DIY as a device and reads its OSC Query description to offer its parameters as menus.
- **The OSC Query description lists more of what WFS-DIY accepts**: the snapshot load and store commands with the snapshot names, every effect parameter (`/wfs/effect/<ID>/<name>`), and each cluster's LFO preset recall (`/wfs/cluster/<n>/lfoPresetRecall <preset>`, a new form of `/wfs/cluster/lfoPresetRecall <cluster> <preset>`).

### Changed
- **Input parameters in the OSC Query description are typed by the parameter**: a parameter with no numeric range (a name, a mute list) is always a string. It depended on whether the value had been changed since the project was opened.

## v1.0.0beta54 — 2026-10-07

### Added
- **AutomOtion transport for the effects over OSC**: `/wfs/effect/otomoStart <ID>`, `otomoStop <ID>`, `otomoPause <ID> [0|1]`, `otomoStopAll` and `otomoPauseResumeAll [0|1]`, as on the inputs.

### Fixed
- **The AutomOtion OSC commands now work.** `/wfs/input/otomoStart <ID>`, `otomoStop <ID>`, `otomoPause <ID>`, `otomoStopAll` and `otomoPauseResumeAll`, shown in the Inputs tab's help, did nothing at all, and `/wfs/input/otomoPauseResume` (or `/wfs/effect/otomoPauseResume`) only changed the pause button, while the movement kept going. They now start, stop, pause and resume the movement, the whole cluster for an input in a cluster, as the buttons do. A pause takes 0 (pause) or 1 (resume), or nothing to toggle; `otomoPauseResumeAll` takes the same. Each command, and each refusal (an input that does not exist, a value other than 0 or 1), is written to the session log. The pause buttons on the tabs and the Stream Deck follow each command.
- **The AI assistant's (MCP) pause tool pauses the movement.** `input_automotion_set_otomo_pause_resume` only changed the pause button. Storing the pause value from anywhere (MCP, an OSC parameter write, a QLab cue, an undo) now pauses or resumes the movement, the whole cluster for an input.
- **Stopping a paused movement no longer leaves its pause button lit**, whatever stopped it: the Stop and Stop All buttons, the Stream Deck, OSC. The pause button always shows whether the movement is paused, and a pause sent to a channel with no movement is put back.
- **The Inputs tab's pause button no longer shows "paused" on a channel that is not.** Selecting a channel lit the button the wrong way round.
- **Effect parameters sent inside an OSC bundle are no longer dropped.** Only single messages reached the effects.

## v1.0.0beta53 — 2026-10-01

### Fixed
- **The headphones now hear the Reverb tab's reverb (binaural Structural and SOFA modes).** Since those modes arrived, a project opened after launch, which is every project, sent none of the Reverb tab's nodes to the headphones: cutting the input cut everything, with no tail. The headphone feed was sized for the reverb count at launch, before the project brought its nodes, and never resized. It now follows every change of the reverb count. The reverb reaches the headphones while processing runs, as before. The effect-chain reverbs on the Effects tab were not affected.

## v1.0.0beta52 — 2026-09-30 (also tagged plugins-v0.0.6)

### Added
- **Effect channels and the Effects tab.** Up to 32 effect chains, each fed by inputs and by other effects and returning to the stage as a WFS source. A chain has eleven modules: EQ 1, Dynamics 1, Dynamics 2, Distortion, Bitcrusher, EQ 2, Chorus/Flanger, Tremolo, Phaser, Multitap Delay and Reverb, in that order on a new channel and reordered by dragging. The Effects tab, between Reverb and Inputs, has five sub-tabs: Channel Parameters, Chain (the module strip with its meters, and the selected module's parameters), Post-Processing (the whole sends matrix), Movements (LFO and AutomOtion, as on the Inputs tab) and Settings. Each module has its own colour on its tile and around its parameters. A module that is off greys out but stays editable, so a sound can be set up before it is switched in. Every value can be typed, and a help card explains each sub-tab. The count is set on System Config (Effects Channels), and the level-meter window shows a feed and a return meter per effect. The Channel Parameters sub-tab is translated in the eight languages; the module controls and the other sub-tabs are in English for now. The effects run on the CPU.
- **Link groups for effects.** A channel in a link group shares its chain (order, switches, module parameters) with the other members, according to each member's own link mode (Off, Absolute, Relative). Movements, sends, mutes and position stay its own. Ctrl-drag edits one channel alone. F1 to F8 put the shown effect in link group 1 to 8 and F11 takes it out; Space and Shift+Space step through the effect channels.
- **Effect returns on the Map**, as teal rounded squares, draggable in Edit on Map. A return has an LFO (the input LFO without the gyrophone) on top of its AutomOtion, and its own array attenuations.
- **An Effect Sends sub-tab on the Inputs tab**, while the session has effect channels: one strip per effect with this input's send level and an ON / OFF switch that keeps the level, plus All Sends On / Off. They are the cells of the Effects tab's Post-Processing matrix, seen from the input. Translated in the eight languages.
- **Reverb models in the effects chain**: FDN (the reverb the module always had), Plate (after Dattorro), Modulated Hall, and Shimmer, the hall with a pitch shift in its loop so the tail climbs by an octave, a fifth or another interval on each pass. All share the same decay controls and sit at about the same level, so switching model keeps the decay you set. **Early reflections** (Room, Chamber, Hall, Cathedral) with their own level go in front of any model. Each channel's reverb and reflections differ slightly from the next, so several returns of one source spread instead of combing.
- **22 reverb presets that set the whole room**: the model, the early reflections and the room at once. The five original rooms are there, and 17 new ones: rooms, halls, a chamber, a cathedral, plates and four shimmers. Editing a value a preset sets turns the menu to Custom. New channels start on Medium Hall, which has the old default values. **Changing reverb does not cut its tail**: the old reverb rings out under the new one, as a hardware reverb does on a program change.
- **Snapshots carry the effects.** One snapshot stores and recalls the inputs and the effect channels, so a MIDI note, `/wfs/input/snapshot/load` or Reload recalls both. The Snapshot Scope window has an Inputs grid and an Effects grid, and the Effects tab shows the same snapshot row as the Inputs tab. A snapshot stored before this version leaves the effects alone. **Write to QLab** exports the effects too, one cue per parameter in scope.
- **OSC and MCP for the effects.** Effect parameters have `/wfs/effect/...` addresses, as input parameters do, including the send matrix (`/wfs/effect/sendLevel <FX> <ID> <value>`, `/wfs/effect/sendOn <FX> <ID> <0|1>`), and `/wfs/effect/selected`, `editOnMap`, `clear` and `clearAll`. Three MCP tools read an input's effect sends and set them.
- **Stream Deck pages** for every Effects sub-tab and for the Effect Sends sub-tab. The Chain page steps through the modules in the chain's order, twelve controls at a time, and every edit reaches the link group.
- **Stream Deck dials speed up when turned fast.** A slow turn still moves one step per click and press + turn is still the fine step, but a quick turn takes bigger steps: two fast flicks cross a wide range such as a delay or a position. Dials with a small range, dials that pick an item, and the Patch window's test signal level keep one step per click.
- **A Screen Rendering setting, for video calls (Windows).** Sharing only the WFS-DIY window in Zoom showed the first tab and nothing after it. **System Config > UI > Screen Rendering: Compatible** draws on the CPU, so a one-window share stays live, menus included. It starts on Accelerated at every launch; sharing the whole screen works on Accelerated. Translated in the eight languages.

### Changed
- **A speaker's front mute cone now works at any Angle On below 180°.** From 90° up, the output and reverb-feed cone laws counted every direction as inside the On zone, so the red front cone the dial draws muted nothing: at On 90 / Off 90 a source straight in front of the speaker played at full level, and On 120 / Off 40 muted nothing instead of a 40° cone. **A show with an Angle On of 90° or more will sound different**: those speakers now mute what is in their front cone, as the dial shows.
- **Snapshot and template names that Windows cannot hold are refused on every platform** (`<>"|?*`, CON, NUL, COM1 and the like), so a project moves between computers intact.
- **The Snapshot Scope window is titled "Snapshot Scope"** and names the Gradient Maps, Sampler and ADM-OSC sections instead of their internal ids. The snapshot row and the Scope window use the one-snapshot wording in all eight languages.

### Fixed
- **A malformed OSC bundle can no longer crash or freeze the app.** A single 28-byte packet sent to any OSC port (UDP or TCP, ADM-OSC, tracking) crashed the app before its IP filter could refuse it, and a 1.4 kB packet of empty bundles froze it. Each bundle is now read strictly within its own bytes, and bundles nested more than 16 deep are refused.
- **One OSC message with a huge angle can no longer hang the app.** `/wfs/input/positionTheta 1 1e10`, an ADM-OSC azimuth that large, or one typed into a field froze the app for good (it ignored even Close). Angles of any size now wrap exactly, and one that is not a number reads as 0.
- **A value sent as text can no longer push a gain out of range.** Over OSC, `/wfs/output/attenuation 1 "60"` played output 1 at +60 dB and `"inf"` gave it an infinite gain; reverb returns took the same, the tablet protocol did it to inputs, and `inc` sent to `/wfs/input/attenuation` jumped the input to 0 dB. A number sent as text still works (QLab sends unquoted arguments that way) and is checked against the parameter's range; other text, NaN and infinity are refused, and every refusal reaches the session log.
- **A snapshot name can no longer write outside the snapshots folder.** `/wfs/input/snapshot/store "../../system"` overwrote the project's system.xml, and a full path wrote wherever it pointed. A snapshot or template name containing `/`, `\` or `:` is now refused with a message.
- **A tracker sending a value that is not a number no longer freezes an input.** One such sample from OSC, PSN, RTTrP or MQTT tracking made every later position not-a-number until the tag changed. Those samples are now dropped, and tracked positions are held to the offset range (-50..50 m).
- **Cluster LFO values sent over OSC are checked like every other value.** `/wfs/cluster/lfoAmplitudeX 1 1e30` was stored as sent, and a NaN rate or amplitude passed. They are now refused with a reason in the session log.
- **An AI assistant (MCP) can no longer set a position or a gain to a value that is not a number.** `db: "inf"` set an input to 0 dB and `x: "inf"` moved a speaker to 50 m. The tools now refuse anything that is not a finite number, and a missing coordinate, with an error naming the argument.
- **A web page open on the show computer can no longer control the app through the AI server (MCP), and one request can no longer crash it.** Any page could call every AI tool, and a request made of nested brackets crashed the app whether AI was on or off. The server now refuses a request addressed to a name other than 127.0.0.1, localhost or [::1], one carrying a web page's origin, and a POST whose body is not JSON, and says which in the Network Log. JSON nested more than 64 levels deep is refused there and on the OSCQuery WebSocket, MQTT tracking and QLab's replies. AI clients need no change.
- **Undoing an AI assistant's channel create, delete or count change no longer leaves the engine out of step.** Undo replayed only the count: the engine kept its old shape while the GUI showed the new one, the next snapshot recall stopped processing mid-show, and undoing a delete added a new default channel instead of the deleted one. These changes now stay in the AI History marked as not undoable; the opposite tool reverses them.
- **Saves no longer lose a file or a version.** On a full disk or a pulled USB stick, a save swapped the project file or snapshot for a truncated one and still reported success. A save now writes beside the old file, checks that every byte reached the disk, and only then replaces it. Every save backs up first and now stops, with a message naming the file and the backups folder, when the backup cannot be made; a complete save takes all six backups before it writes anything. Two saves within one second no longer replace the first one's backup. Storing a snapshot or saving a template over an existing one now backs the old file up (into `backups/snapshots` and `backups/templates`). With Write to QLab on, a Store or Update whose save fails no longer exports a cue or clears the modified marks. A failed write, autosave or sampler export is now logged, and a file left half-written by a crash no longer takes its snapshot's MIDI note. Translated in the eight languages.
- **Changing the engine's shape while audio runs no longer risks a crash.** A channel-count change, a reload with a different layout, or an algorithm or GPU-depth change could resize the engine's buffers while an audio block was still using them. Each now holds the audio out until it is complete (a moment of silence); a snapshot recall never pauses the audio.
- **A TCP OSC client or an MQTT tracking broker that closes its connection no longer keeps a CPU core busy.** Each closed TCP client left a thread spinning for as long as the app ran, and after 16 of them new clients were refused; a broker that closed spun the same way and never reconnected. The connection now ends, and MQTT reconnects.
- **A flood of tracking OSC no longer grows the app's memory without limit**, and turning tracking off or changing its port during one no longer risks a crash. Tracking OSC now has the bounded queue the main OSC ports have, and reports drops in the session log.
- **OSCQuery replies are built on the app's main thread**, no longer from network threads reading the session while it changes.
- **Quitting no longer touches data that is already gone**, which could crash on quit on macOS.
- **DAW plugins: a deleted Track or Master plugin no longer stays registered** (plugins v0.0.6). A host may delete a plugin without releasing it first; the bridge kept it, so the next message called into freed memory, and a deleted Master blocked any new Master until the host restarted.
- **A relatively linked array follows an orientation across ±180°.** Turning a member from 179° to -179° sent every other member -358° and parked them all at -180°.
- **The MIDI snapshot input reconnects after any unplug (Windows).** A controller that dropped off and came back within a split second stayed disconnected, and a USB stick coming or going reopened the MIDI port. The app now follows Windows' own MIDI device notifications, and checks a disconnected port again every 2 seconds.
- **One Ctrl+Z takes back one push of the Space Mouse or one drag of a joystick**, and **one Stream Deck gesture** (a run of turns of one dial, or one press). Before, their edits merged into whatever undo step was open, so one Ctrl+Z could take back several.
- **Fast turns of a Stream Deck dial no longer drop clicks or come out the wrong way.** The deck sends the clicks of a quick turn together and only one of them counted, so a flick followed by a small correction could end up on the wrong side of where it started.
- **A cluster's scale dial on the Map (Stream Deck) returns to the same size when turned back and forth.** Each click scaled by 1.05 one way and 0.95 the other, so the cluster slowly shrank.
- **The binaural Orbit dial works while binaural is off**, like the other binaural parameters, so the seat can be placed before the rendering is switched on.
- **Dismissing the Snapshot Scope window no longer switches Write to QLab off.** Cancel or the close box saved both QLab toggles as off, whatever they showed.
- **Opening a project from a `.wfs` file no longer marks everything it loads as modified** in the Snapshot Scope window.
- **A typed value is read the way the field shows it.** The value fields kept only the digits of what was typed: an AutomOtion duration shown as 2m 30s and edited to 2m 45s became 245 s, a Reverb or Output EQ frequency edited from 2.5 kHz to 3.0 kHz gave 20 Hz, the Reverb expander ratio 1:2.0 edited to 1:3.0 became 13, a number typed over a Latency value became a delay, and a word typed by mistake set the value to 0 (full level on an attenuation). Every field now reads units and prefixes, a comma as a decimal point, 1.2k as 1200, ratios either way round, and durations such as 90, 1m 30s, 2 min or 1:30. The Delay/Latency fields open on the signed number (negative for a latency), and text with no number leaves the value as it was.
- **Gain-reduction meters are visible in the OLED Black theme.**

### Chore / Internal
- **spatcore** PRs #12 to #23, pinned at main `1216077`: the effects engine and the send matrix (v0.3.3), the reverb models, early reflections, presets and spillover (v0.4.0), Stream Deck dial acceleration, the shared typed-value reader, and the audit fixes.
- **DAW plugins v0.0.6**: the bridge fix above, and JUCE 9.0.2, which the app already uses.
- **Two code audits**: `Documentation/WFS-DIY-audit_20260928.md` and `Documentation/WFS-DIY-reaudit_20260929.md`. The re-audit also records what was fixed, how it was checked, and what is still open.
- The Chain sub-tab's module panels are generated from `Documentation/WFS-UI_effects.csv` by `tools/gen_effects_module_ui.py`. The snapshot row moved to `Source/gui/snapshots/`, shared by the Inputs and Effects tabs.
- **Tests:** new self-tests (`WFS_TEST_VALUE_GATES`, `WFS_TEST_ENGINE_RECONFIG`, and phases for the effects, snapshots, reverb presets and Stream Deck), `run_selftest.py` to run any of them headless, the new drivers `tracking_check.py` and `network_threads_check.py`, and more cases in `osc_replay.py`, `mcp_replay.py` and `session_roundtrip.py`. `WFS_TEST_RENDER_UI=<folder>` renders every tab to PNG files offscreen. `offline-render --audition <dir>` renders listening reels and a measured sheet for every reverb preset.

## v1.0.0beta51 — 2026-09-15

### Fixed
- **The Network Log's filters can be changed while logging is on.** With logging on and traffic flowing, clicking a filter checkbox — Incoming, Outgoing, UDP, TCP, a protocol or a client IP — did nothing; logging had to be switched off first. The window recreated every checkbox each time a new message arrived, up to 20 times a second, so the one being clicked was replaced between press and release. The checkboxes are now kept, and only a new client IP or a change of filter mode adds or removes one. **Hide heartbeat** and the filter mode selector were not affected.
- **A MIDI cue pressed while the previous recall is still loading is no longer lost.** A snapshot recall keeps the app busy for a moment: tens of milliseconds on a small rig, more on a large one. A different bound note that arrived in that time was parked for the next tick, and then thrown away, because every recall ends by rebuilding the MIDI binding index, and the rebuild cleared the parked note. The earlier cue stayed live, with nothing on screen or in speech about the second one, the opposite of the documented rule that the later of two cues wins. The same happened to a note landing during an OSC or button recall. A parked note now survives the rebuild, unless the rebuild gave its note to another snapshot or unbound it, and is recalled as soon as the running recall ends. If several arrive meanwhile, the latest wins.
  - The index is also updated slot by slot now: it used to be cleared and refilled, and a note arriving in between read as unbound for a few microseconds.
- **A MIDI controller that drops off the bus and comes straight back keeps working.** A brief cable contact loss, a hub power glitch or a device reset removes and re-adds the controller within the 500 ms the system's device-change notice is held back for, so the device list reads the same before and after. WFS-DIY kept the port it had opened on the device that disappeared, and no note reached it again until the controller was unplugged for longer, or the app restarted. Nothing showed it: the selector still listed the device as selected. The MIDI input is now reopened after every device change the system reports, which takes a few milliseconds.
- **A MIDI input held by another application no longer looks armed.** On Windows a MIDI port can usually be opened by one application only. When it could not be opened, the failure went only to a debug log. The Audio Interface selector showed the device selected as usual, and nothing retried once the other application let go. Now:
  - the selector adds **(unavailable — in use?)** to its name;
  - the status bar and the log say it could not be opened;
  - it is retried every 2 s, and the status bar says so when it connects.
  - An input that is unplugged is reported the same way, and so is its return.
- **Two MIDI controllers with the same name: the one chosen stays the one used.** When the chosen controller was absent at startup or unplugged, the trigger found another input with the same name and saved that one's identifier over the choice. It then kept using the other unit even after the chosen one came back, including after a restart. The fallback still opens a same-named input when the chosen one is missing, but it no longer saves over the choice, and it switches back as soon as the chosen one reappears.
- **Snapshots renamed, copied, restored or edited outside the app are picked up within a second.** The binding index was rebuilt only by actions in WFS-DIY. So a snapshot renamed in Explorer failed with "not found" on every hit of its note, and a bound file copied into the folder did nothing until something unrelated rescanned. That broke the promise that a note follows its file. The snapshot folder's listing is now checked once a second, and the index is rebuilt when it changed. A MIDI recall that finds its snapshot gone also rebuilds it at once.
- **A note claimed twice on disk is reported at launch, and only once.** When the project was restored at startup without a config reload, a collision already on disk was resolved with no warning: the warning callback was connected just after the first index build. The warning then appeared on the next recall, where the recall's own status line replaced it at once, and it went to the log again on every recall after that. It is now logged and shown when the collision first appears, and not repeated.
  - **The winner is the same on every machine.** The first in snapshot-name order, ignoring case, wins. The order used to depend on the operating system, case-insensitive on Windows and macOS but not on Linux. It also included the `.xml` extension, which put an Explorer copy ("Cue - Copy") ahead of its original ("Cue") and gave it the original's note.
- **A half-written MIDI binding counts as unbound.** A hand-edited snapshot with `midiChannel` but no `midiNote`, or a note written as `C4`, read as note 0, a valid note, and armed it. Both attributes must now be present and plain numbers; the Scope window reads them with the same rule.
- **A snapshot recall that fails now says so.** A snapshot whose file cannot be read (a truncated copy, a hand edit gone wrong) used to fail with no message at all. That applied to MIDI, OSC and the **Reload Snapshot** button alike; the button had shown the error before 1.0.0beta42. Now the status bar and the log carry the reason, and a MIDI cue that fails, or names a snapshot that no longer exists, is also announced.
- **MIDI recall announcements are no longer dropped.** The spoken "recalled by MIDI" message went through the screen-reader rate limit, which drops an announcement made within 500 ms of another. So the second of two quick cues, or a cue right after a hover or tab announcement, was never spoken. It now takes priority.
- **Update Snapshot and the Scope window read the snapshot from its file.** The Inputs tab cached each snapshot's scope the first time it was used, and the cache was never refreshed. After opening another project with a snapshot of the same name, a long press on **Update Snapshot** wrote the previous project's scope and MIDI note into it, past the Scope window's collision check. After a channel was deleted or the channels reordered, it wrote the scope shifted onto other channels. Both now read the snapshot's file each time, and the cache is cleared when the project changes.
- **Storing over an existing snapshot keeps its MIDI note when the name differs only in letter case.** On Windows and macOS, storing "scene 3" replaces "Scene 3". The check that carries the existing note over was case-sensitive, so it missed the match and the note was dropped. It now asks the filesystem, as the write does.
- **A cue can no longer redirect a snapshot button you are holding.** **Reload**, **Update** and **Delete Snapshot** act on the snapshot in the dropdown when the long press is released. A MIDI or OSC cue that landed during the hold moved the dropdown to the cue's snapshot, so the release acted on the cue's snapshot: a Delete meant for one snapshot deleted the one the cue had just recalled. A cue that changes the selection now cancels the held button, and the status line says so.
- **The Scope window's MIDI conflict message names the owner first**, and its whole text is in a tooltip. At the window's default width the message was cut off before the name of the snapshot that holds the note.
- **The MIDI snapshot-recall strings are translated** in all eight languages: the Scope window's MIDI row, the Audio Interface selector and its tooltip, and every status message. They were English everywhere.
  - **Full translation level:** a message the full-level file has not caught up with yet now shows the translation from the standard level, not English. 63 messages were affected (64 in French), among them the snapshot patch-mismatch and skipped-channel warnings.
- **The Translation setting explains itself in the language you just chose.** System Config's **Translation** dropdown says how much of the interface is translated, and its help line is the only place that says what its two choices mean — but at the **Help & messages** level, the default, the help line and the choices themselves were English, because the standard-level files carry no translation for them. The help line was also read once when the tab was built, so after changing language it kept the previous language until the next restart: the one text a user needs in order to choose a language setting was the last to follow it. Both are now taken from the full-level file whatever level is selected, and read when they are shown: the choices become **Aide et messages** / **Tout** the moment French is picked, and hovering the dropdown puts the French explanation in the status bar, which quotes those same names. The confirmation message after a change follows the same rule. Every other control's help line still speaks the language of the last restart, as before.
- **The Arrange... button keeps its English name at the Help & messages level.** It read **Organiser...** in French, **Anordnen...** in German and so on, the one control on System Config that did: its label had been written into the standard-level files, where only prose belongs. The label now lives in the full-level files, so it is translated at the **Everything** level and English at **Help & messages**, like every other control. The dialog it opens is unchanged — its title, its drag hints and its messages are prose and stay translated at both levels, as does **Edit** elsewhere in the app, which is a different string.
- **Opening another project and pressing Cancel keeps the show you had.** When a project's channel lists disagree, opening it asks to confirm. The folder already switched before that question: on Cancel, the snapshot list, the MIDI note bindings and the folder restored at the next launch all belonged to the project that was not opened, while the previous show stayed loaded. While the question was on screen, a MIDI cue could even recall that project's snapshot onto the running show. The folder now switches only once the load is confirmed.
- **Input mutes survive QLab snapshot cues and OSC.** An input's mutes are one list with an entry per output. Three ways of writing them put a single number in its place: the QLab cues exported from a snapshot, `/wfs/input/mutes <ID> <output> <value>` (the form the Inputs tab's OSC hint shows, which did not exist), and MCP's "unmute" / "MUTE". The input was then unmuted on every output but the first, the next **Store** saved that to inputs.xml, and the mute grid kept showing the old mutes. Now:
  - QLab cues carry the whole list, quoted, and are named after the muted outputs ("Input 3 Mutes: 2, 4-6"). With a single output, the cue mutes or unmutes output 1. **Cues exported before this version still carry one number: export them again.** WFS-DIY now refuses them and logs it, instead of clearing the mutes.
  - `/wfs/input/mutes <ID> <output> <0|1>` mutes or unmutes one output, and `/wfs/input/mutes <ID> "0,1,0,…"` sets them all. A lone number is refused and logged. Several of these for one input at once (a QLab group) all apply, in the order sent. The OSC input queue holds 256 messages, so a control surface that changes many outputs at once should send the whole list instead of hundreds of single-output messages.
  - MCP has `input_set_output_mute` for one output. `input_set_mutes` and `wfs_set_parameter` take only the whole list, one entry per output.
  - A project or snapshot already saved with the damage keeps it: set those mutes again and store.
- **The mute grid shows the selected input's own mutes.** When an input's list was shorter than the output count, the buttons past its end kept the previously shown input's state, and the next click saved them onto this one. The grid also wrote every one of its 128 buttons, hidden ones included, and the mute macros set them all, so an output added later could arrive muted. The grid now shows and writes one entry per output, and a macro saves once instead of once per button. When the output count grows, a list written by the old grid starts its new outputs unmuted; any other list keeps its entries for them.
  - The **Mute Macros** selector no longer shows an OSC address in the status bar: `/wfs/input/muteMacro` never applied a macro.
- **QLab snapshot cues for the Live Source Tamer, floor reflections, LFO, coordinate mode and sampler set apply.** The Live Source on/off, peak and slow compressor on/off, floor-reflection on/off, LFO on/off and coordinate-mode cues used addresses WFS-DIY did not accept, so it dropped them without a word; it now accepts them. The sampler-set cue recalled the set before the stored one, and nothing for the first set; it now sends the set number as the Sampler tab shows it.
- **Shift + Space Mouse widens a stereo image the way the map's pinch does: pull up to spread, push down to narrow.** It was the other way round, the one place where pulling the puck up did not match spreading two fingers: pulling up already raises a source, grows a cluster and zooms the map in, as a pinch-out does. The twist already turned the image the same way as the second finger, and is unchanged.
- **On the Inputs tab, the Space Mouse acts on the channel shown, and only on it.** With inputs still selected on the Map tab, the twist turned those inputs, and Shift + twist or pull/push shaped their stereo images, while moving the puck moved the channel on screen. Every axis now acts on the channel shown; inputs selected on the map are left alone.

### Changed
- **A MIDI or OSC cue clears the undo history.** These recalls add no undo entry, so a cue-driven show does not bury the operator's own edits. But the history they left behind was recorded against the state the cue had just replaced. Ctrl+Z after a cue set values neither the operator nor the cue had chosen. After a **Reload Snapshot**, it could also remove and insert gradient-map shapes at stale positions, leaving a mix of two snapshots' shapes. Undo now starts from the cue. The **Reload Snapshot** button still adds its own undo entry, as before. MCP's undo of AI changes is separate and already refused to apply over values changed since.
- **Auto-preselect modified parameters shapes new snapshots only.** In the Scope window, the option also replaced an existing snapshot's grid with the recently modified parameters when the window opened. Saving a MIDI note there takes a long press on **Update Snapshot Scope**, which writes the whole grid. For a **When Saving** snapshot that also deleted the stored values outside it. A backup was kept, but the cue lost them. An existing snapshot's scope now opens as saved, and **Select Modified** is there to apply the modified set on purpose.
- **Closing the Scope window with OK says when a MIDI note was not saved.** OK keeps the grid only as the default for the next new snapshot, as before. A note set in the window is saved only by a long press on **Update Snapshot Scope**. OK used to drop it without a word; the status line now says so, and says how to save it.
- **The Getting Started walkthrough covers stereo inputs.** Its input step only asked for a number of input channels, although System Config splits them into **Mono Inputs** and **Stereo Inputs**. The step is now "Set Mono and Stereo Inputs": its spotlight covers both counts, the **Arrange...** button and the render-source total, and its card says which sources suit a stereo input, what a pair gains (one channel, moved, clustered and recalled as one source, played as two sources spread by its **Width**) and what it gives up (the image holds best near the middle of the audience, the whole mix moves together, no floor reflections, Live Source Tamer, gradient maps or sampler, 8 pairs at most). It also warns that each stereo input is rendered as 6 sources, so it costs about the CPU of 6 mono inputs.
  - The card grows with its text, up to 60% of the window height, and widens before it gets there. Its description area used to stop at a fixed 200 pixels (scaled with the window), too short for this step.
  - **Full translation level:** the step is translated in all eight languages, and the System Config labels it points at are too. The mono count still read "Input Channels" in the full-level files, and **Stereo Inputs** and the render-source total were in English; the mono count's help text is now the current one there as well.

### Chore / Internal
- `LocalizationManager::getFullTier(key)` reads `lang/full/<locale>.json` on its own — parsed beside the standard file whenever the standard level is loaded — and falls back to `get()` when the full file has no such key, so nothing it returns can be a raw key path that `get()` would not have produced. It is for the tier control alone; every other string stays on `LOC()`. `get()` and `hasKey()` now share one path walk. In `SystemConfigTab`, `helpTextFor()` resolves the tier's help line on hover instead of caching it in `helpTextMap`, and `updateTranslationTierTexts()` re-selects by tier rather than by `ComboBox::getSelectedId()`, which returns 0 once the shown text no longer matches its item's — that left the dropdown blank after a language change, caught in the GUI, not by the build.
- `tools/validation/control-replay/midi_snapshot_check.py` drives snapshot recall through a real MIDI port. With `vmidi.py` it creates the port with the teVirtualMIDI driver that loopMIDI installs, unplugs and replugs it at will, and checks recall through OSCQuery. It covers the documented contract and the MIDI fixes above, except the ones only the GUI can reach: the held-button cancel, the case-insensitive store, the Scope window changes, the undo barrier and the cancelled project open. It also cannot test the refused port, because the driver lets several applications open one port. Against 1.0.0beta50, 12 of its checks fail.
- JUCE 9.0.2's `ump::Endpoints::removeListener()` calls `addListener()` (`juce_UMPEndpoints.cpp:186`), so a listener cannot be detached. The raw device-change listener behind the replug fix is therefore one object that lives as long as the process and only raises a flag.
- The mute list's format has one home, `WFSValueTreeState::normaliseMuteList`, and the store's write interceptor fits every string write of `inputMutes` to the output count and ignores a bare number. spatcore's `OSCIngestQueue::Classifier` takes `bypassAddresses`, exact addresses that are never coalesced; the app lists `/wfs/input/mutes`. The parameter CSV types `inputMutes` as a string list, so the generated `input_set_mutes` takes the list and `inputMutes` stays in the MCP registry.
  - File loads, snapshot recalls and undo write the list as stored, so it can run past the live output count. `setNumOutputChannels` keeps that tail, except for the old grid's full-length lists (exactly 128 entries, or 64 from before the cap was raised), whose entries for the outputs being added are cleared. `applyOutputsSection` passes the output count from before its merge, so an output-config load follows the same rule.
  - The MCP dispatcher does not enforce a schema's `required` list, so `input_set_output_mute` checks its own arguments: without `muted` it would have unmuted.
- `WFS_TEST_MUTES_PERSIST=1` takes the mute lists through the list format, an export and import, a snapshot store and recall, the OSC argument forms and output count changes (the old grid's tail cleared, a real tail kept), and parses every QLab cue built from a snapshot back through the OSC router (784 on a default session), plus a one-output cue. `osc_replay.py` checks the OSC forms live, including two single-output mutes sent back to back; against the previous build it reads `0.0` and `7.0` where the lists should be.

## v1.0.0beta50 — 2026-09-15

### Added
- **The tablet can ask for the Visualisation data.** The desktop sent WFS Control 2's Visualisation bars only when something changed, and the tablet had no way to ask. A tablet that lost the burst sent at connection kept "Waiting for data…" or blank bars on a static scene until a source moved. The new `/remote/vis/request` fixes that.
  - **When the tablet asks.** WFS Control 2 1.0-beta_13 asks when its Visualisation tab opens, on every reconnect while the tab is shown, and every 2 s while data is still missing.
  - **What the desktop answers.** Channel counts, array assignments, selection and bars, to that tablet only. There is no state dump and the desktop selection is untouched. The request can also restate the tablet's pinned channel, restoring a pin the desktop dropped on a re-handshake the tablet never noticed. A tablet's requests less than 250 ms apart are dropped; the tablet retries.
  - **After a full resync.** A resync the tablet requests is now followed by the selection and bars too; the dump itself carries only the channel counts and array assignments. After a session load they now also arrive once the dump has gone out, instead of only racing it.
  - **Compatibility.** Still protocol v4: the change is additive. Older tablets never ask, and older desktops ignore the request at their catch-all.
- **WFS Control 2 can set each input's Array Attenuation.** The ten levels that decide how much of an input each speaker array plays, 0 to −60 dB, can now be set from the tablet: WFS Control 2 1.0-beta_13 shows them in a new **Array Attenuation** section of its Input Parameters tab, right after the input's main controls, as ten dials in the arrays' colours. As on the Inputs tab, the dial of an array with no output is dimmed but still works.
  - **Protocol.** `/remoteInput/arrayAtten1` to `/remoteInput/arrayAtten10` (`,if`: channel number, dB), both ways. The tablet sets a level outright or with `inc`/`dec`; values outside −60..0 are refused. The desktop sends all ten in the state dump, in a resync, when the tablet selects a channel, and when the selected channel's levels change on the desktop. As with every other parameter, a change made on a tablet is not echoed back to tablets.
  - **Compatibility.** Still protocol v4: the addresses are additive. Older tablets ignore them. An older desktop never sends them, and WFS Control 2 1.0-beta_13 then keeps the section's dials disabled, with a note that the computer needs WFS-DIY 1.0.0beta50 or later.
- **Mute a whole speaker array.** A new **Mute Array** button sits next to the **Array** dropdown at the top of the Outputs tab. It silences every output of the selected output's array, and turns orange and reads **Array Muted** while the array is muted. For a Single output, which belongs to no array, it is disabled.
  - **What it silences.** Everything the array's speakers play, the reverb returns included. The mute fades in and out over 50 ms, so it does not click. An output moved into a muted array falls silent at once, and one moved out to Single plays again. The Binaural renderer is not affected.
  - **Session only.** The mute is not saved with the project, cannot be undone, and is not part of a snapshot. Loading a project or an output configuration starts with every array audible. Recalling an input snapshot, from a cue for instance, leaves the mutes alone.
  - **From the tablet.** WFS Control 2 1.0-beta_13 shows a **MUTE** column before the TIME, LEVEL and parallax columns of its Array Adjust tab, one toggle per array, lit red while the array is muted. A tap on the tablet and a click on the desktop act on the same mute, and every tablet follows.
  - **Protocol.** The tablet sends `/arrayAdjust/mute` (`,ii`: array 1–10, 0/1), an absolute state beside the other `/arrayAdjust/` steps. The desktop sends `/remote/array/mute` (the count, 10, then 0/1 per array) in the state dump, to every tablet after any change, and every 2 s so a lost message heals. The 2 s repeat is kept out of the Network Log.
  - **Compatibility.** Still protocol v4: the addresses are additive. Older tablets ignore the state. An older desktop never sends it, and WFS Control 2 1.0-beta_13 then keeps the MUTE column disabled; it would count the tablet's message as a parse error, with no other effect.

### Changed
- **The Lock on Map padlock turns red when the input is locked.** The padlock in front of **Lock on Map** at the top of the Inputs tab was an emoji, which the system always draws in its own yellow, so a locked input looked almost the same as an unlocked one. It is now drawn by the app: open and yellow when unlocked, closed and red when locked, so a locked input stands out at a glance. Screen readers announce the button as a locked / unlocked toggle.

### Fixed
- **The tablet's Visualisation bars come back on a quiet scene.** The desktop sent WFS Control 2's Visualisation data only when something moved, so a tablet that lost a send — the burst at connection on lossy Wi-Fi, or any later one — kept "Waiting for data…" or stale bars until a source moved. The desktop now repeats the channel counts, array assignments, selection and bars to every tablet once 2 s pass with nothing sent. Tablets already in use benefit too, within the rig size limit below.
  - **Network Log.** The repeat logs only the channel counts and array assignments (`/remote/vis/config`, `/remote/vis/outputArrays`), not the unchanged selection and bars, so it does not bury the messages you are looking for.
  - **Cost.** Nothing during a drag, which already refreshes the bars 10 times a second. At rest, a few hundred bytes per tablet every 2 s on a small rig; about 110 KB on a 128-output rig with 64 channels selected.
- **Large rigs: the bars no longer travel in fragmented datagrams.** At 128 outputs and 32 reverbs, each channel's delays and levels went out as one 1704-byte bundle, more than the 1472 bytes a UDP datagram can carry on a standard 1500-byte network without being split. Wi-Fi then had to deliver both IP fragments, or the whole bundle was lost. The delays and the levels now go as two datagrams of at most 860 bytes each; tablets already handled them separately.
  - **Tablets up to 1.0-beta_12 still show "Waiting for data…" above 64 outputs or 16 reverbs.** They drop the channel counts, array assignments and bars of any larger rig, however they arrive. WFS Control 2 1.0-beta_13 accepts the desktop's full range of 128 outputs and 32 reverbs: update the tablet. The desktop deliberately does not trim what it sends for older tablets, because partial bars on a large rig would mislead more than none.
- **A selected channel that no longer exists no longer blanks the tablet's bars.** When the Inputs tab's selected channel had been deleted, the desktop told the tablet its selection was channel 0, and WFS Control 2 up to 1.0-beta_12 drops such a selection entirely, leaving the bars blank. The desktop now falls back to the first live channel.
- **Stereo width, axis, axis lock and input colours changed on the desktop now reach every tablet.** They went to WFS Control 2 only for the channel the tablet had selected, but the tablet uses them for every channel: each map marker wears its input's colour (1.0-beta_11 on), and 1.0-beta_13 draws every stereo pair's spread bar. An edit of any other channel — from the Inputs tab, the Map, OSC, MCP or a snapshot recall — left its marker or bar stale until the next full resync. All four now go to every tablet for every channel.
  - **Always as numbers.** They are now typed by the parameter, as the state dump already was: width as a float, the other three as ints. After a session load or a snapshot recall the stored value is a string, and it went out as a string argument, which the tablet reads as 0 — a pair collapsed to 0 m, a black marker. That hit the selected channel too.
  - **Compatibility.** Still protocol v4. Tablets up to 1.0-beta_12 apply the width, axis and colour, and drop the axis lock, which they do not know yet, with no side effect. Edits made on a tablet are still not echoed back to tablets.
- **A stereo pair added while a tablet is connected shows its spread bar on the tablet's map.** When a channel was added — from the Inputs tab's channel list, over MCP — or changed between mono and stereo, WFS Control 2 received the new channel list and the channel's name and position, but none of the rest of its state. WFS Control 2 1.0-beta_13 draws a stereo pair's spread bar from its width, axis offset and axis lock, so a pair added mid-session showed no bar until the next reconnect. The same went for the channel's colour and array levels. Every channel that is new, or whose type changed, is now followed by its whole state, the same set a tablet gets when it asks for one channel, to every connected tablet.
  - **Compatibility.** Still protocol v4: nothing new on the wire. WFS Control 2 1.0-beta_13 also asks for the channel's state itself when a stereo pair's width or axis offset has not arrived, which covers a desktop older than this one and a lost message.
- **A channel added while a tablet is connected no longer fails to appear on it.** The desktop tells WFS Control 2 about an added, removed or retyped channel with a single channel-list message. On an input count change it sent that list straight after a burst of every channel's name, position, offsets and cluster, eight separate datagrams per channel. A busy or power-saving tablet's Wi-Fi could drop the end of that burst, which is where the list was, and the tablet then kept its old channel list until it reconnected.
  - **The list now repeats every 2 s**, so a lost one heals within 2 s. The repeat stays out of the Network Log.
  - **The burst now goes as paced bundles**, the way the state dump does, instead of one datagram per message.
  - **Compatibility.** Still protocol v4: the list is a full-replacement snapshot, so a tablet that already has it applies the repeat as a no-op. WFS Control 2 1.0-beta_13 also asks for a new channel's name, position and stereo image itself if they have not arrived.
- **The Visualisation bar values change colour when an output changes array.** The Inputs tab's Visualisation writes each output's values in its array's colour, but the bars read the assignment only when they were built — at startup, on a channel count change or a session load. After an output was moved to another array, on the Outputs tab, over OSC or MCP, or by an undo, its values kept the old array's colour (or plain text, for an output that was Single), while WFS Control 2 already showed the new one. They now recolour in the same coalesced pass that re-dims the Array Attenuation dials.
- **Patch matrix: Single outputs are no longer painted in Array 10's colour.** The output patch matrix colours each row by its output's array, and a Single output (no array) went through the same palette lookup, where 0 falls on the same hue as Array 10. Single rows are now grey, the colour the matrix already used for an output it cannot find.
- **macOS: the Local Network prompt says why, and the Network tab says when sends to the tablet fail.** macOS 15 and later ask before an app may reach devices on the local network, and WFS-DIY gave no reason, so an accidental **Don't Allow** was easy. macOS remembers it across updates, and from then on nothing reaches WFS Control 2 — a red status dot, "Waiting for data…" on its Visualisation tab — while the desktop showed only a yellow **Connecting…** row whose tooltip suggested an outdated tablet app. The prompt now explains that WFS-DIY exchanges OSC with the WFS Control tablet and other controllers on the local network.
  - **Sends refused.** When a Remote target has not answered for about 10 s and the system refused nearly every ping outright, rather than sending it unanswered, its row turns red and the tooltip says where to re-allow WFS-DIY: System Settings › Privacy & Security › Local Network. The row also turns red when this computer cannot send to that address at all, for instance with no network connection. It goes back to yellow as soon as a ping gets out, for instance once WFS-DIY is allowed again while the tablet is still unreachable. Only pings count: parameter changes still sent to a tablet that has not answered cannot turn the row red. The Network Log already listed each refused ping as `Send failed`.
  - **Sends unanswered.** The tooltip now points at the tablet's IP and port, and at WFS Control running and up to date, instead of blaming an outdated tablet app first. Both tooltips are translated in every language.
  - **After an edit.** Changing a Remote target's IP or port, on the Network tab or by loading a session, now starts a fresh connection attempt: a tablet at the new address gets its handshake and state dump at once, and the tooltips judge the new address alone. Any edit on the Network tab used to clear a waiting row's tooltip until the tablet answered or Tx was switched off and on; it now comes back within 2 s.
- **Updating a "When Saving" snapshot's scope trims the channels it names.** A long press on **Update Snapshot Scope** in the scope window writes the edited scope into the selected snapshot and, for a snapshot whose scope applies When Saving, deletes the stored values the new scope leaves out. It paired each stored channel with the scope of channel number − 1, which is only right while the channel numbers follow display order without gaps. After a channel had been deleted or the channels reordered, each stored channel was trimmed with another channel's choices: values meant to be left out stayed in the file and came back at every recall, and values meant to be kept were deleted. Each stored channel is now trimmed with the scope of the live channel carrying its number, as a recall already paired them. A stored channel whose number no longer exists is left untouched; a recall skips it too.
- **Array Attenuation edits reach a channel added from an older inputs.xml.** A channel that a session load or an input-config import has to add from the file, because the running session has no channel with its number, is copied exactly as the file describes it. From an `inputs.xml` saved before the per-array attenuation existed (December 2025), that channel had none of the ten values, and every edit of them — from the Inputs tab, over OSC, from WFS Control 2 or MCP — was dropped without a word: the dial moved, the sound did not, and the dial read 0.0 dB again once the channel was reselected. Such a write now creates the value in the channel's mutes section, as Coordinate Mode and the reverb-send mute already did. Until it is edited, the channel keeps playing at 0 dB on every array, as before.
- **A value restored by an undo, a snapshot recall or a session load reaches the tablet as a number.** After any of the three the desktop holds the restored value as text, and for the channel WFS Control 2 has selected it echoed that text as it was, which the tablet reads as 0: the sliders and dials of its Input Parameters tab jumped to the bottom of their range, Attenuation to −92 dB. After a recall or a load, the state dump that follows put them right about a second later; after an undo nothing did until the channel was selected again. The echo now carries the number, typed by the parameter as the state dump already was. Only names and mute lists still travel as text.
  - **Compatibility.** Still protocol v4. WFS Control 2 1.0-beta_13 also reads a number sent as text, which covers it against older desktops.
- **Array Attenuation now reaches OSC controllers and QLab.** An input's ten per-array levels were the one set of input parameters the desktop never sent out. A change — from the Inputs tab, WFS Control 2, MCP, a fade, a snapshot recall or a session load — sent nothing to OSC targets, and a snapshot written to QLab left them out, so its cues did not restore them while a recall in WFS-DIY did. They were always saved, loaded and recalled with the rest of the input; only these outputs were missing.
  - **OSC.** OSC targets now receive `/wfs/input/arrayAttenN <input> <dB>` whenever a level changes, like the other input parameters. As for those, a change that arrived over OSC is not sent back to OSC targets, except the steps of a fade.
  - **QLab.** **Write to QLab** now adds a network cue for each level the snapshot's scope includes, up to ten more per channel. At about 0.2 s per cue that is roughly 2 s more per channel; untick **Array Attens** under Mutes in the scope to leave them out.
  - **OSCQuery.** Each `/wfs/input/<n>/arrayAttenN` node now publishes its −60..0 dB range.
- **MCP can set and read each input's Array Attenuation.** The ten levels were the one input parameter family MCP could not reach. The tool generator folds them into one tool, `input_set_array_attenuation`, whose `array` argument (1–10) picks the level, and names what it writes with a template (`inputArrayAtten{array}`) instead of a parameter name. The app skipped any tool without a plain name, so that tool was never registered. The parameter registry listed the template itself as a parameter, so `wfs_set_parameter` and `wfs_get_parameter` rejected `inputArrayAtten1` to `inputArrayAtten10` as unknown.
  - **The tool** now writes the level its `array` argument names, as a tier-2 change confirmed like the other levels. An `array` outside 1–10 or not a whole number, and a value outside −60..0 dB, are refused.
  - **The generic tools** know the ten by name. `wfs_set_parameter`, `wfs_set_parameter_batch` and `wfs_get_parameter(s)` read and write them, `mcp_undo_last_ai_change` takes a write back, and `mcp_describe_parameters` lists all ten. In `mode="full"` each names `input_set_array_attenuation` and the `tool_args` that make it write that level (`{"array": 3}` for `inputArrayAtten3`). Like every tier-2 parameter, they cannot be nudged with `wfs_nudge_parameter`.
  - **Audits.** The startup surface audit and `WFS_TEST_MCP_SURFACE` used to skip the family ("1 templated"); they now check all ten for writability. The OSCQuery audit checks the ten `/wfs/input/<n>/arrayAttenN` nodes instead of a stem no node is named after. A family the generator produces later is handled the same way.

### Chore / Internal
- **The remote tablet mock checks a stereo pair added while it is connected.** A new, final section 12 adds a stereo channel over MCP `input_create` and checks that it arrives listed stereo with its width, axis offset and axis lock, and with no full dump. Against the build before, the channel arrives with only its name, position, offsets and cluster, and the check fails. It then checks that the channel list repeats on a quiet scene, still listing the new pair as stereo; against the build before the repeat, that check fails.
- **The remote tablet mock checks the array mute.** A new section 11: the state dump carries `/remote/array/mute` with every array unmuted; the state repeats on a quiet scene; `/arrayAdjust/mute 3 1`, sent just after a repeat so only the change broadcast fits the 1 s window, comes back with array 3 alone muted; array 0, array 11 and a text state are ignored; an input snapshot recall keeps the mute, which its resync dump still carries; a float 0.0 unmutes; and the plain-OSC target never receives the state.
- **The remote tablet mock runs again, and checks the new request.** `remote_tablet_mock.py` had been failing on main since the golden fixture was refreshed to the current schema: its fixture patches (two channels swapped, one typed stereo) no longer matched the typed `<Input>` tags, and system.xml's channel inventory now has to be patched along with inputs.xml, or the project load stops on the channel-list confirmation. It also checks that a full resync is followed by the selection and bars within 300 ms, and that `/remote/vis/request` is answered without a dump or a selection change.
- **The tablet Visualisation throttle runs on the monotonic clock.** It timed its sends with the wall clock, so setting the system clock back (by hand, or an NTP correction) held the tablet's bars until the clock caught up. It now uses the millisecond counter with a wrap-safe unsigned comparison, as the head-tracker re-bind probe does.
- **The remote tablet mock checks the desktop maxima.** It records the size of every `/remote/vis/*` datagram, grows the rig to 128 outputs and 32 reverbs over MCP (`output_create`, `reverb_create`), and checks that the channel counts, the 128 array ids and the 160-value rows arrive in full with no Visualisation datagram above 1472 bytes. Against the beta49 build it fails at 1704 bytes.
- **The remote tablet mock checks the map state of unselected channels.** Plain-OSC edits of the stereo channel's width, axis offset and axis lock, and of another channel's colour, neither of them the tablet's selection, must reach the tablet as `,if` / `,ii` / `,ii` / `,ii`; against the beta49 build nothing arrives. `OSC-Remote_InputParameterTab.csv` gains the missing `stereoAxisLock` row, and its axis-offset formula now reads `x*359-179`, the range the tablet actually maps (it said `(x*360)-180`, which reaches −180, a value the desktop rejects).
- **A self-test takes the array attenuation through every store and recall.** Launched with `WFS_TEST_ARRAY_ATTEN_PERSIST=1`, the app exports and re-imports an input config with five distinct levels on two channels and checks that a file value outside −60..0 is refused. It stores and recalls a snapshot with and without the levels in scope, stores one When Saving, and checks the scope trim's number-to-slot pairing with a moved and a deleted channel. It also writes to a channel missing a level, and checks how the tablet echo types a value held as text. 36 checks, all passing. It restores what it changed, but a snapshot store latches the channel numbers, so run it in a throwaway session.
- **The remote tablet mock checks the array attenuation.** Its new section 10 seeds levels for two channels in the fixture and checks the following:
  - the full dump, a per-channel resync and a channel selection carry all ten levels as `,if`, at their file values;
  - a tablet write lands (read back over OSCQuery), is range-checked, clamps on `dec`, reaches the plain-OSC target and is not echoed to the tablet;
  - a desktop edit of the selected channel reaches the tablet;
  - after a snapshot store and recall, no number reaches the tablet as text before the resync.

  Against the build before these changes, 10 of its checks fail, the recalled Attenuation arriving as `,is "-12.5"` among them; 70 pass on this one.
- **The MCP replay checks the array attenuation.** `mcp_replay.py` writes levels through `input_set_array_attenuation`, `wfs_set_parameter` and `wfs_set_parameter_batch`, reads them and their neighbours back, checks that an out-of-range array or value is refused and that `mcp_describe_parameters` lists all ten with their `tool_args`, then undoes the batch and the single write. The golden gains those steps; the registered-but-hidden tool count goes from 384 to 385, and the registry from 333 to 342 parameters (ten members in place of one template). Against the build before, every array-attenuation check fails and every other check passes.
- **The remote tablet mock checks the Visualisation repeat, which can no longer pass the answer checks for the desktop.** The resync check accepted the selection and bars in the 300 ms after the dump, and the 2 s quiet-scene repeat landed in that window about one run in seven, so a desktop that stopped following a resync with them could still pass. The resync, and the request that restates pin 5, now go out right after a repeat, and the resync window closes before the next one is due. Against a build with the post-dump refresh removed, the resync check now fails. Seeing the repeat at all is a check of its own.

## v1.0.0beta49 — 2026-09-11

### Added
- **A "2nd Finger" button on the Map suspends every second-finger edit.** With a marker held, a second finger nearby turns the input's directivity and pinches its height, turns and widens a stereo image with Shift, or rotates and scales a cluster — handy, but easy to trigger by accident on a busy touch screen. The new button under **Show Levels** switches all of those off (it lights up orange and reads **2nd Finger: OFF**) and back on; two-finger pan and zoom on an empty map, reverb pair mirroring and the mouse wheel keep working.
  - **Session-only.** It is not saved in the project or the preferences, so every launch starts with the second finger live.
  - **Mid-gesture.** Switching it off while a second finger is already turning something stops the edit at once.
  - **Status bar.** Hovering the button explains what it suspends, and the Map help card has a line about it.
  - **WFS Control 2** gets the same toggle on its map: a button next to the fit buttons, and the header line turns amber while the second finger is off.

### Fixed
- **A long press on a map marker no longer jumps to its tab after the marker was dragged away and back.** The long press — releasing 0.7 to 1.2 s after touching an input, cluster, output or reverb marker — only compared where the pointer went down with where it came up, so a quick drag that ended near its start opened the item's tab as if the marker had been held still. A press now counts as a drag as soon as the pointer has strayed, even if it comes back.
  - **Tolerance.** 5 px with the mouse, as before; about 10 px with a finger, so a resting fingertip's roll does not cancel a real long press.
  - **3 s cooldown.** No long press navigates within 3 s of editing a marker on the map — dragging it, a second-finger edit, a double-click offset reset, or a wheel or arrow-key edit of the selection — so grabbing a marker again to fine-tune it keeps you on the map. An edit made while the press is held (the wheel or the arrow keys with the button down) cancels it.
  - **One pointer.** Another pointer going down during the hold — a second finger, the mouse, or a tap on one of the map's buttons — cancels it.
- **The map's buttons no longer act on the map itself.** The map listens to its overlay buttons to show their status-bar help, and so also received their presses, in the button's own coordinates: a click on **Fit Stage to Screen**, **Show Levels** and the others cleared the selection, a double-click could reset the offsets of an input near the map's top-left corner, a second finger on a button while holding a marker started a rotation/height edit, and the wheel zoomed twice over a button. The buttons also no longer take keyboard focus, so the arrow keys keep moving the selection after a click on one.

### Chore / Internal
- **JUCE 9.0.2.** A patch bump of the vendored JUCE: the projects are resaved with its Projucer, and spatcore is re-pinned so its minimal app builds against the same JUCE. Nothing changes on screen — JUCE now builds MP3 decoding into its basic audio formats, but the sampler and IR file choosers keep their own extension lists, so no new file type is offered. Verified with app Debug and Release, the plugin suite, spatcore's standalone tests and bit-exact offline renders on both the CPU and GPU paths.

## v1.0.0beta48 — 2026-09-11

### Fixed
- **Reverb nodes placed automatically now face away from the origin, like the ones you drag.** The default layout put every node on an arc around the stage but left its feed orientation at 0°, so on a fresh session the upstage half of the nodes had their feed side turned away from the stage. Dragging a node on the Map already turned it to face away from the origin; the automatic layout now applies the same bearing, both when a reverb channel is created and when the nodes are laid out again.

## v1.0.0beta47 — 2026-09-11

### Fixed
- **A session saved with the Live Source Tamer on now reloads with it on.** It used to come back off, and not just on screen: the audio was off too. The tamer's three toggles — **Active**, **Peak Comp** and **Slow Comp** (`inputLSactive`, `inputLSpeakEnable`, `inputLSslowEnable`) — were on the same never-persisted list as `runDSP` and `binauralEnabled`, so no save ever wrote them and no load ever read them. They were put there in March to avoid a toggle showing on while the DSP was off. That can no longer happen: the tamer reads its enable from the state on every 50 Hz tick, every reader parses the string value a loaded file hands back, and nothing is switched on from the button alone that a load would skip. The toggles now persist in `inputs.xml` and in input snapshots.
  - **Snapshots respect scope.** The **Live Source Tamer › Enable** scope item was always on offer and did nothing; it now recalls the tamer's on/off state, and the **Peak Comp** / **Slow Comp** items recall their enables alongside threshold and ratio.
  - **Processing and Binaural still always start off.** A project must never boot making noise, so `runDSP` and `binauralEnabled` stay unsaved.
  - Projects saved since March carry no tamer toggles, so loading one leaves them as they are — off in a fresh session, exactly as before. Older projects that still carry them start applying them again.
- **Peak Comp and Slow Comp OFF now really bypass the compressor.** Their buttons only gated the gain-reduction meters: with the tamer on, both reductions were always multiplied in, so an input compressed at the default −20 dB, 2:1 while both compressors read OFF. Each reduction now fades in and out with its enable over the same 500 ms as the tamer's own switch, so turning a compressor off mid-reduction does not click. One change covers every algorithm, CPU and GPU, since the reduction reaches all of them through the shared level matrix.
  - **Sessions that relied on the hidden compression will sound less compressed** until Peak Comp or Slow Comp is switched on — both default to off.
- **MCP refuses enum values that do not fit in an int.** The enum check on both MCP write paths only tested that a number was whole before converting it, and `1e300` or an infinity passes that test. The conversion is undefined behaviour for them, not a clamp. Both paths now share one `MCPValidation::isExactInt`, which also requires the number to be finite and within int range, so the named tools and the generic setter fail the same way. Nothing legitimate is refused: enum values are ints by construction.

### Chore / Internal
- **`WFS_TEST_LS_PERSIST=1`** exports the input config with the three tamer toggles on, checks they are in the file, clears them, imports the file back, and checks they return — so they cannot drift back onto the never-persisted list unnoticed.

## v1.0.0beta46 — 2026-09-05

### Fixed
- **The OSCQuery WebSocket server could hang while shutting down, and some clients had their handshake refused.** Both arrive from upstream `juce_simpleweb`, whose fixes the vendored copy had been missing (see *Chore / Internal*). The deadlock is the one that mattered: stopping the server while it waited on the MessageManager lock hung the app at exactly the moment everything is being torn down, which in a theatre is during get-out. The handshake bug was an unnecessary string conversion that sometimes computed the WebSocket accept key wrong, so a client that verified it walked away — the DAW plugins reach the app through this server. Two smaller ones come with them: the transport's error code is now passed to `connectionError`, and `SimpleWebSocketClient::start` takes an optional request timeout.
  - The error code changed a virtual's signature, so `OSCQueryServer::connectionError` and the plugins' `OscQueryClient` moved with it. Both log or ignore the status rather than acting on it — every error on a WebSocket ends the same way, the client is gone — but the number is what separates "they closed the tab" from "the network ate the connection" when reading a log after a show. Both were marked `override`, so the mismatch was a compile error rather than a silently orphaned callback, which is how the two of them were found.

### Chore / Internal
- **`juce_simpleweb` stopped being a fork of a fork with no repository behind it.** The vendored copy was old upstream plus three local Windows/TLS patches that existed in no git repository anywhere, while `benkuper/juce_simpleweb` had moved nine commits ahead with fixes we did not have — neither tree a superset of the other, and XOA carrying a byte-identical copy of the same private lineage. Both now track `pob31/juce_simpleweb` master (`b953ada`), which is upstream master plus those three patches, this time committed and pushed rather than living only in a copied directory. The local diff is gone, so the next update is a copy rather than an archaeology exercise.
- **spatcore has a licence.** Its README said the core "follows the consumer projects' licensing", which reads as a sensible deferral and is not one: a repository with no licence file grants nobody any rights. It now says GPL-3.0-or-later and ships the text, matching where the code came from and every project that consumes it. The submodule bump carries that commit and no code change.
- **The Fontana parametrized SDN paper joins the reference set**, next to `ENSLL_SON_GUESNEY_2020.pdf` in `Documentation/` as a plain blob — reference reading for the SDN reverb algorithm, alongside the geometric reverb path.

## v1.0.0beta45 — 2026-09-04

### Added
- **A stereo pair's image orientation can be locked, and the mouse wheel now aims it.** Two ways of shaping a stereo image that were missing on a machine with no touch screen and no Space Mouse.
  - **`inputStereoAxisLock`** (0/1, per channel, default off) drops the automatic tangential term entirely. With it on, the pair spreads along the fixed world axis turned by **Stereo Axis**, so that dial stops being a rotation applied to a reference that moves with the source and becomes an absolute bearing off house left/right — the image holds still while the source walks, which is the whole point. It has a toggle under the Axis dial on the Inputs tab, `/wfs/input/stereoAxisLock` with its `/remoteInput/` twin, an OSCQuery node, a QLab label, and it joins the existing **Stereo Image** snapshot scope group so a cue can recall it alongside width and axis. Deliberately **not** a rampable parameter: a boolean has no useful transition time. While the lock is on the axis follower is pinned to the locked orientation rather than left to go stale, so unlocking glides back onto the live tangential axis under the rate limit below instead of snapping to wherever the source has since travelled.
  - **`L` on the Map** toggles the lock for every selected stereo pair. A mixed selection converges rather than flipping each channel past the others: the target state is the inverse of the first one found. The key falls through when nothing stereo is selected, and `MainComponent::keyPressed` claims no `L` of its own, so it stays free everywhere else.
  - **The wheel turns the image axis** whenever stereo inputs are selected on the Map — 5° a notch, matching `WfsRotationDial`'s own wheel step, and 1° with Shift held, the same "Shift is the fine step" rule the arrow keys already use. The sub-degree remainder is carried between events, as the Space Mouse's is, because the parameter is an integer and a trackpad delivers a fraction of a notch at a time; rounding each event on its own would throw a slow scroll away entirely. **Ctrl/Cmd forces the zoom through**, so a selection that outlives the edit does not cost the wheel — Ctrl is otherwise only read on reverb drags, so nothing collides. Zoom is also still on right-drag, left+right drag, middle-click reset and pinch, and Escape clears the selection.
  - The DAW plugin suite does **not** reach the lock: a third Track parameter needs a `plugins-v*` release of its own.

### Changed
- **A channel's colour no longer disappears when the tile grid closes, and the Array and Cluster dropdowns now wear the colour they assign.** The colours that identify an input on the map and in the selector grid, and an array on the output tiles and the speaker membranes, were computed in six places and shown in none of the three places an operator actually works from: the collapsed channel-selector button in either tab header was plain, and the Outputs tab's **Array** and the Inputs tab's **Cluster** dropdowns were uncoloured even though the assignment they make is exactly what colours everything else. The collapsed button now carries the selected channel's own colour — its input hue on the Inputs tab, its array hue on the Outputs tab, and the tiles' dark grey for an output set to Single — and both dropdowns carry the selected index's colour, with every entry in the open list chipped in its own.
  - **Array and cluster colours stay derived, and stay unpickable.** They encode *membership* — which array an output belongs to, which cluster an input is in — rather than identity, so there is nothing for an operator to choose: the number decides the colour. Ten array hues are already close to the limit of what stays mutually distinguishable, and a free choice would have cost the one thing these colours are for. Nothing is stored for them, and the Android remote keeps recomputing the identical HSL formula on its own side rather than being told, so it cannot drift out of step. (Inputs *are* pickable — see below — because an input's colour is a label for a source, not a statement about grouping.)
  - **Arrays and clusters have always shared a palette** — `getArrayColor(n)` *is* `getMarkerColor(n, true)`, which is what the map's cluster markers and the Clusters tab's buttons use — so cluster 3 and array 3 are the same colour. That is pre-existing; putting both on coloured dropdowns only makes it visible. The two selectors are driven by one shared `Source/gui/ColouredIndexComboBox.h`, since both are the same "none, then 1-10" shape.
  - The tint lives in `ChannelSelectorButton` and reuses the `channelColorProvider` / `textColorProvider` the popup tiles were already given, rather than being restated per tab — so each tab's existing contrast rule carries over untouched and the **Reverb tab, which installs no providers, clears the overrides and renders exactly as before**. Refresh is the interesting part: an output's array can move without the selection moving (OSC, MCP, the Array Helper, a project load, undo — but *not* "apply to array", which does not carry `outputArray`), so `refreshChannelColour()` runs from `loadChannelParameters` **and** from the combobox's own edit path — the latter because `saveOutputParam` writes under the `isSelfWriting` gate, which suppresses the listener reload and would otherwise leave the tab's own edit unpainted. The Cluster box refreshes on the tracking-conflict revert too, which reverts with `dontSendNotification` and so never reaches `onChange`.
  - The dropdown rows are `PopupMenu::CustomComponent`s installed through `ComboBox::getRootMenu()`, carrying their label as the item title — `addCustomItem` stores it as `Item::text`, which is what `getItemText` / `setSelectedId` / `getText()` read, so selection and the TTS announcements are unchanged. They are stateless by construction: `showPopup()` copies the root menu on every open and `PopupMenu::Item`'s copy constructor *shares* the reference-counted component rather than cloning it, so the same instance is reused and anything cached at first paint would show a stale tick on the next open.

- **An input channel can now be given a colour of its own.** A round swatch in the channel selector's popup, between the title and the close button, opens a colour wheel; the chosen colour replaces the hue the app derives from the channel number, and does so everywhere that hue was used — the selector tiles and the collapsed selector button, the map marker and its live-source radius gradient, the stereo spread bar, and the patch matrix row. **Auto** puts a channel back on its derived hue. It lives in the popup rather than beside the collapsed channel button because that button is already painted in the channel's colour — a swatch next to it said the same thing twice — and because the grid is where every other channel's colour is visible to choose against. The grid stays open behind the wheel, and its tiles recolour as you drag. Output and cluster colours are deliberately untouched: they encode array and cluster membership rather than identity, so they stay fixed and unpickable.
  - **Stored as 24-bit RGB in a positive int, with −1 meaning auto** — not as an ARGB. `ValueTree::fromXml` types every property as a string and `WFSVar::toInt` resolves that through `String::getIntValue()`, a *signed* 32-bit parse, so an opaque `0xFF……` written back as unsigned decimal (up to 4.29e9) would not have survived a save: the exact "works when new, broken when saved" failure `VarCoercion.h` exists to warn about. Alpha is always opaque for a channel colour, so dropping it costs nothing and keeps the value inside a signed int, legible in the XML, and a natural int32 on the wire. −1 is the default, so every existing project and every untouched channel looks exactly as it did.
  - **It is identity, not show state.** `inputColour` sits on `<Channel>` beside `inputName`, is excluded from cluster propagation, and is listed as deliberately not snapshotted — so recalling a cue never repaints the rig, and a Shift-drag on a clustered channel cannot smear one colour across its siblings. That last one is load-bearing rather than tidy: `ClusterParamEdit` resolves anything numeric to *relative* mode, and `inputName` escapes only by being a String, so an INT without the exclusion would have offset every member's colour by the drag delta.
  - Reachable from OSC (`/wfs/input/colour`), OSCQuery, MCP and the tablet's `/remoteInput/inputColour`. **No `kRemoteProtocolVersion` bump**: the addition is additive and a v4 tablet drops unknown addresses at its catch-all, the precedent `sendRemoteChannelList` set. **WFS Control 2 follows it as of 1.0-beta_11**, on its map markers — the desktop sends the *stored* value, so the tablet keeps owning the −1 fallback and goes on deriving the hue for any channel that has no picked colour. There is no picker on the tablet: colours are chosen on the desktop and only mirrored.
  - **The black/white text rule was wrong, and free colours made it matter.** `getContrastingTextColor` switched to white below luminance 0.4, but the point where black and white contrast equally is 0.179 — so every mid-tone background got white at about 2.4:1 where black gives about 8.6:1. Corrected. Nothing moves; text flips from white to black on array/cluster tiles 6-10, roughly nine of the thirty-two derived input hues, and the matching patch-matrix cells, always in the direction of more contrast.
  - The patch matrix needed a repaint hook of its own: it reads row colours through a provider evaluated at paint time, but its ValueTree listener only branches on the patch data, so a colour change reached it with nothing to trigger a redraw. The map already coalesces its own repaint and the selector tiles are rebuilt on every open.

### Fixed
- **A stereo pair's image stopped following the source near the edge of the stage, then snapped to catch up.** The automatic spread axis is tangential to the origin→source bearing, which turns at `v/r` — undefined at the origin and sweeping 180° over a few centimetres near it. That was handled by holding the last axis computed outside a 1 m `kAxisFreezeRadius` disc, and the header argued the handover was continuous by construction. It is, but only for a **radial** approach and retreat. A source that drives *through* the disc enters at one bearing and leaves at the opposite one: inside, the image does not follow at all; at the exit boundary it snaps through the entire sweep at once. That is not the corner case it reads as either — `originDepthDefault` is `-stageDepth/2`, "downstage centre", so on a stage left at its default the disc sits at the **front edge**, exactly where performers walk.
  - `WFSStereoImage::followAxis()` replaces the hold with an angular **rate limit**: the axis chases the live bearing at no more than 360 °/s (7.2° per 50 Hz tick) on a *measured* interval, not a hardcoded 20 ms — a fixed step would under-rotate precisely when the message thread has stalled, which is when the anchor has moved furthest. Crossing the reference point now sweeps the image round over about half a second instead of jumping, and there is no longer any radius inside which it stops following.
  - **It costs nothing where it does not apply**, and that is load-bearing rather than an optimisation. When the target is within one step it is assigned *exactly* rather than routed through a `cos`/`sin` pair, so at any stage distance the axis is the same float a build with no limiter at all computes — which is what the width-0 null and the width-invariance sweep rest on. A source 5 m out moving at a brisk 3 m/s turns its bearing at 34 °/s, an order of magnitude inside the cap.
  - An **unprimed** follower, and an anchor that moved more than 1 m in a single tick (50 m/s — a recall, a project load, a flung drag at minimum zoom), snap instead of gliding: nothing travelled there, so there is no motion to smooth. The array is cleared on every render-source rebuild, which now means "snap on the next tick" rather than "reset to +X", so a reorder or a type flip no longer hands a pair the previous occupant's orientation. Do not reintroduce a hold on top of this: a held axis is a discontinuity waiting for an exit.
  - The self-test (`WFS_TEST_STEREO_GEOMETRY=1`) drops the two latch tests and gains four: the per-tick turn cap across a traverse through the origin, unit length across a limited sweep, bit-exact settling once clear, bit-exact agreement with an unlimited build at stage distances, both snap paths and their sub-threshold counter-case, and the locked axis being anchor-independent.
- **The stereo axis stuck at −179° instead of wrapping to +180°.** `wrapPhaseDegrees` passes anything already in `[-180, 180]` through untouched, because an LFO phase of −180 is a legitimate value — but `inputStereoAxisOffset` runs from −179, so the ValueTree write clamped the −180 straight back to −179 and a 1° decrement could never cross the boundary. A Space Mouse twist simply stopped there. New `wrapAxisDegrees` folds −180 onto +180 (they name the same bearing) and is used by the Space Mouse path, the map's two-finger rotation and the new wheel; `wrapPhaseDegrees` is left alone for the LFO.
- **The Outputs EQ's dials, sliders and value labels stopped following the EQ graph.** Dragging a band marker on the output EQ display moved the curve and the audio, but that band's frequency slider, gain and Q dials, shape box, toggle and its three value labels stayed where they were until the channel was reselected — so the numbers under the graph disagreed with the graph, and with what was being rendered. The reverb pre- and post-EQ displays were never affected. The cause was `ownerPersistsValue`, set on the output display in beta22 so that graph edits would route through `saveEqBandParam` and so reach the rest of an output array in relative mode — correct, but that write happens inside the `isSelfWriting` scope, which is precisely what tells `valueTreePropertyChanged` to skip the reload that refreshes the controls. The graph became the one edit path that persisted without ever announcing itself to the tab. The reverb displays leave `ownerPersistsValue` at its default, so `EQDisplayComponent` writes the band tree itself *before* any self-write scope exists and their reload still fires; that asymmetry is why only one of the three EQs showed it.
  - The per-band control update is now a named `refreshEqBandControls()` rather than a loop body inside `loadChannelParameters`, so the graph callback and a channel load cannot drift apart about what a band's controls should read. The graph refreshes **only the band that moved**, instead of queueing a full channel reload per drag event, and it reads the band back out of the ValueTree rather than trusting the value it was handed — so a relative array write displays the value that actually landed. It runs under `isLoadingParameters` for the same reason the load loop does: `WfsSliderBase::setValue` and `WfsBasicDial::setValue` both fire `onValueChanged`, and without the guard the refresh would write straight back into the tree it just read.
- **The Inputs tab's Array Attenuation dials kept greying out arrays that had just been populated.** The ten dials dim to alpha 0.3 for arrays no output belongs to, but `outputArray` is edited on the *Outputs* tab, and the Inputs tab only ever re-evaluated the dimming inside `setMutesVisible` — reached on a sub-tab switch or a channel load. Assigning outputs to an array therefore left that array's dial greyed until a different input was selected and the whole sub-tab was rebuilt, and emptying an array left its dial bright for just as long. The dimming is now its own `updateArrayAttenDimming()`, driven from the ValueTree listener on `outputArray` — the same seam that already re-runs the per-input feature warnings when a speaker capability changes on the Outputs tab, which had simply never been extended to the array assignment. It is coalesced behind a pending flag, because "Apply to array" and a config load both write `outputArray` once per output.

## v1.0.0beta44 — 2026-08-28

### Removed
- **Live Source attenuation on reverb feeds (`reverbLSenable`), and the vestigial `inputReverbSend`.** The feed toggle had a button on the Reverb tab's Channel Parameters, a Stream Deck key, an OSC address, an OSCQuery node and an MCP tool — and did nothing: the Live Source Tamer computes its gains per (input, *speaker*) from speaker positions, and the reverb feed matrix never read them (the engine's own comment said "reserved for future use"). Rather than extend the Tamer to nodes, it is dropped: a reverb node close enough to a live microphone to feed back is placed wrong, and the fix is to move it. The per-output `outputLSattenEnable` and everything on the input→output path are untouched. `inputReverbSend` was a dB send level with a `/wfs/input/reverbSend` address, OSCQuery bounds, a QLab label and a fuzz case, and no ValueTree writer — the send became a per-input toggle (`inputMuteReverbSends`) in July and every input feeds every node, shaped only by geometry. An old `reverbs.xml` carrying `reverbLSenable` loads cleanly: the attribute is stripped on load rather than carried along and re-saved.

### Fixed
- **The reverb was level-only matrixing in both directions; it is a real acoustic path now.** `WFSCalculationEngine` has always produced three matrices per direction — delay, level, HF attenuation — for input→reverb-feed and reverb-return→output, computed with the same geometry, the same minimal-latency alignment and the same Haas / system-latency / render-latency terms as the direct path. Only the **levels** were ever consumed. `ReverbFeedThread` summed a flat gain per (source, node); the return was one scalar `addWithMultiply` per (node, speaker). `getReverbOutputDelayTimesMs()` and `getReverbOutputHFAttenuationDb()` had **zero call sites anywhere in the repo**, and the input-side twins were read only by the Inputs > Visualisation sub-tab and the tablet mirror — so the GUI drew delay and air-absorption bars for reverb feeds that the audio never applied. Moving a source away from a node made it quieter and, if angular attenuation applied, narrower; it never made it arrive later or darker. Same class of defect as the beta35 output/reverb attenuation sliders that were "stored, editable via the GUI, and synced over OSC, but never read by the DSP engine".
  - **One cell, three sites.** `spatcore/dsp/AcousticTap.h` is the (smoothed fractional delay-line read → 800 Hz/Q 0.3 air-absorption shelf → level, accumulated) unit the direct path has always run per (input, output) pair, factored out of `InputBufferProcessor`'s inner loop. Three hand-copied fractional-delay reads is three places for the interpolation to drift apart. It is JUCE-free, so it is directly unit-testable, which is the other half of why it exists.
  - **Send**: `ReverbFeedThread` keeps a one-second delay line per source and a tap cell per (source, node), and taps at **device rate, before** the SR-ratio decimation so the fractional resolution is full. It parallelises across **nodes** — each worker owns one feed row and its own cell column, and the delay lines are written once before the sweep and read-only during it. The lines are fed even while pre-muted, so unmuting cannot replay stale history.
  - **Return**: new `spatcore/reverb/ReverbReturnProcessor.h`, the mirror image, parallelised across **output channels** rather than nodes — node-parallelism would need a scratch output buffer per node or race on the shared speaker buffer, and output-parallelism needs neither. Each node's wet block enters its delay line exactly where the old matrix took it: post node trim, post upsample, device rate, and **after** the `sharedReverbReturnBuffers` tap, so the binaural monitor's input is byte-for-byte unchanged. Post-mute pushes silence through the lines rather than skipping them, so lifting the mute cannot tap stale wet audio at a non-zero return delay.
  - **A cell whose HF damping is effectively zero skips the biquad** rather than running it at unity. That is not only the cheap path: it makes the result **bit-exact** against the plain gain matrix it replaced, which is what `testAcousticTapNullIdentity` asserts. `reverbHFdamping` defaults to 0.0 dB/m, so an untouched project changes only by the geometric delay it was always supposed to have.
  - **Cost.** The per-sample loop at the maximum configuration (32 nodes × 128 speakers = 4096 return cells) measured 5.9 ms per 256-sample block single-threaded against a 5.3 ms budget. A static source between 50 Hz matrix updates has a settled delay for nearly every block, and `DelayTargetSmoother::isSteadyFrom` now says so — conservatively, only once both the C1 transition zone and the delayed ramp have finished, so a yes means the general loop would have produced exactly that constant. The tap then walks the ring in contiguous runs at a fixed fractional offset: **5881 → 78 µs** at 32×128, **3555 → 97 µs** for the 104×32 send at 96 kHz. With air absorption on every pair the biquad's serial recurrence bounds it at 66 % single-threaded for 32×128, which the 4-way pool takes to ~17 %. The first cut of that run-walker read one sample late — a delay of 141.6 fetched the sample 140.4 back — and `testAcousticTapFastPathMatchesGeneral`, which holds the general loop up as the oracle at deliberately fractional delays, caught it at 0.017 of signal; it is 7e-6 now.
  - **What this makes audible, having been dead controls with full GUI, OSC, OSCQuery, Stream Deck and MCP surfaces:** `reverbHFdamping` (−6…0 dB/m on the send), `reverbDelayLatency` (±100 ms), `reverbMiniLatencyEnable` on both legs, `outputHFdamping` applied to the returns, and the input directivity and gradient-map HF offsets the engine already folded into the send HF. The Visualisation reverb rows and the Android remote's mirror of them become truthful rather than aspirational.
  - **Unchanged on purpose:** the GPU reverb backends (they implement the node-in/node-out `ReverbAlgorithm` contract; the feed and return matrices are CPU-side and above it), the binaural monitor (which was already the only path spatialising the returns, as HRTF point sources at their return positions), and all 15 CPU `offline-render` goldens — those drive the SDN/FDN/IR algorithms directly, below these matrices, and pass byte-identical.
  - **Not wired, and removed instead** — see *Removed* below for `reverbLSenable` and `inputReverbSend`.

## v1.0.0beta43 — 2026-08-27

### Added
- **The DAW plugin suite reaches a stereo input's width and axis, and finally says which channel an Input ID refers to** (also tagged `plugins-v0.0.5`). The plugin was the last surface still unaware of the app's stereo channels: `stereoWidth` and `stereoAxisOffset` had no automation lane in any DAW, and there was no way for the plugin to learn a channel's type — `inputChannelType` was published on no wire at all. Both Track parameters now exist on all five variants, exactly as Common Attenuation was rolled out: width in **metres** (0-50, default 4, the app's current law — not the 0-100 % it superseded), axis on the same rotary dial and the same -179/+180 range as Rotation.
  - **They are gated on the channel's type, at the send.** On a mono channel the section is not merely greyed but absent, and the editor shrinks back so a mono Track costs nothing it did not cost before. Hiding the controls would not have been enough on its own: a host automation lane keeps writing whatever the editor happens to show, so the outbound guard lives in the processor. This is the same defect the Stream Deck had when a displayed channel was retyped underneath it, in the one place where an automation lane makes it likelier rather than less.
  - **A Track now shows what its Input ID points at** — `#12 "Kick" (stereo)`, the app's own channel format, or `#7 - no such channel`. Channel numbers are permanent and deletions leave gaps, so a number *below* the channel count can still name nothing; the app drops those writes silently, which until now looked like a broken connection. Before the Master has actually read the app's channel list the line is blank: a plugin that has not been told anything says nothing rather than accusing a good channel of being absent.
  - Nothing about the plugin's **addressing** changed, and nothing had to: `/wfs/input/<n>/…` was always resolved by permanent number, never by index, so a saved DAW session has always kept pointing at the same channel across a reorder. The `1..64` range on Input ID is likewise still exactly the live number space — `addInputChannel` refuses a number above 64 on both its paths.
  - The Master learns the inventory from **one** OSCQuery request (`GET /wfs/input`) rather than a subscription per fact, refetched whenever the app reports `PATH_CHANGED`, and forwards it to each Track over the bridge. Two bridge entry points were added for the channel *name*, which is the only string on an interface where everything else is a double; they are **optional resolves and the ABI version stays 1**, following the ADM 3f precedent — `BridgeLoader` requires an exact version match, so a bump would reject every previously installed bridge outright instead of degrading. An older bridge simply yields no name.
  - Documentation: `WFS-UI_plugins.md` gains a section on what a permanent channel number means for a Track, including that **any Track output latches the app's numbering** — correct by design, since the plugin holds numbers, but it means a session a DAW has talked to never re-flows again. The shared-parameter table was also two entries out of date: it claimed 9 and omitted `commonAtten`, which shipped in beta35.

- **Shift is now the stereo image layer on the Space Mouse and on the map's second finger.** A stereo input's width and axis were reachable only from the Inputs tab dials and OSC; the two hardware gestures that already turn and lift a source had no way to shape its image. With Shift held, a Space Mouse twist rotates `inputStereoAxisOffset` and push/pull changes `inputStereoWidth` (push down to spread, pull up to narrow) while X/Y keep moving the source; on the map, a second finger placed near a touched stereo input with Shift held rotates the image axis and pinches the width instead of the directivity and height. Both apply only to stereo targets — on a mono input the two redirected axes do nothing rather than silently falling back to height and rotation — and neither touches the Clusters tab or the map's cluster-reference path. The map touch follows the live Shift state, as the Space Mouse does: pressing or releasing Shift mid-gesture switches layer and re-baselines the finger geometry on the current values, so height, width, rotation and axis can be adjusted back and forth without lifting the second finger. The map help card lists both gestures in every locale and grew to fit; it is now also clamped to the map height instead of running off a small window.
- **The Stream Deck+ can now reach a stereo input's width and axis, and stops driving them on a channel that is no longer stereo.** `inputStereoWidth` and `inputStereoAxisOffset` were reachable from the Inputs tab, OSC, the Space Mouse and the map, but not from the Stream Deck: its Inputs > Parameters page had no stereo awareness at all. The *Attenuation & Delay* section gains a fourth bottom-row key, **Stereo Parameters**, that swaps the two right-hand dials -- Distance Attenuation (or Ratio, under the 1/d law) becomes **Stereo Width** (±0.5 m per detent, ±0.1 m push+turn) and Common Attenuation becomes **Stereo Axis** (±5°, ±1° push+turn) -- and toggles them back off again. Attenuation Law stays live underneath: hiding a real parameter behind a display mode would be worse than a momentarily opaque key.
  - **Mono channels are untouched by construction.** The key is simply left unfilled there, and an unfilled binding is inert on every path (the key paints flat black, presses early-return, the refresh poll skips it), so a mono layout is byte-for-byte what it was. The mode flag is shared across channels like the Constraint/Flip flag beside it, and gated on the channel's type at both ends -- so it can be left on without ever showing through on a mono input.
  - The half that is a **fix**: nothing refreshed the Stream Deck when a channel's type flipped in place. `setChannel()` early-returns when the selected number has not moved, and the Inputs tab handled `inputChannelType` for its own controls only -- so retyping the displayed channel stereo -> mono would have left dials still bound to the stereo parameters, silently writing them onto a mono `<Input>` node. The tab now reports the changed channel's permanent **number**, and the Stream Deck rebuilds only when that is the channel it is actually showing and the Patch window does not own the surface. The number is what keeps a burst cheap: `inputChannelType` is written one channel at a time in a loop, so an unfiltered refresh would rebuild the page and push twelve images over USB HID once per channel on a stereo-count change or a config load.
  - The axis dial **clamps at -179°/+180° rather than wrapping**, unlike every other surface, which wraps via `wrapPhaseDegrees`. `DialBinding::applyStep` ends in a `jlimit` and the struct has no wrap mode, so this is the only behaviour reachable without changing spatcore; it matches the Stream Deck's own LFO Phase dial, which has the identical range and step shape. Width keeps its full 0-50 m range, which leaves its LCD bar reading low around the 4 m default -- the alternative put wide settings out of reach from the surface, and the exponential taper the GUI knob uses is unavailable here because `applyStep` guards it on a positive minimum.

### Fixed
- **`transition_seconds` is gone from the MCP surface, because nothing ever honoured it.** 44 tools advertised it and their descriptions promised "smooth interpolation", while the MCP dispatch has no ramper at all and jumped instantly. The CSV column it came from describes what the **OSC address** accepts, and the generator was copying that promise onto the MCP tool as well. Ramping stays an OSC capability — MCP round-trips are not timed tightly enough for a fade to mean much — so the honest answer is not to offer one.
- **`reverb_header_set_reverbs_map_visible` no longer demands a `reverb_id` it then ignores.** It is a Header-section display toggle stored on `Config/Master`; being in `WFS-UI_reverb.csv` earned it a channel argument it cannot use.
- **Sampler sets can be created and deleted over MCP, and are numbered from 1 like everywhere else.** The 17 `input_sampler_set_set_*` tools address a set by number, but there was no way to make one — `onAddSet` is a GUI button — so on a fresh input every one of them failed and stayed failed. New `input_sampler_create_set` / `input_sampler_delete_set` (tier 2, capped at 16 sets) close that; the defaults for a new set are read off a default-constructed `SamplerData::SamplerSet` rather than written out again, so they cannot drift from what the Sampler tab creates.
  - **The base mismatch is fixed.** The Sampler tab dropdown, the OSC `samplerSet` address and QLab cues all number sets from 1; MCP was the only surface counting from 0, so "set 1" meant different things depending which door you came through. `set_id` and `inputSamplerActiveSet` are both 1-based now and converted at the boundary. Existing MCP callers that passed 0-based set numbers need to add one.
- **The startup auditor stops drowning its own signal, and gained the check that matters.** It compared each tool's declared path against the live OSCQuery tree, but tools declare a channel-LESS path (`/wfs/input/attenuation`) while OSCQuery publishes channel-INDEXED ones (`/wfs/input/1/attenuation`) — so every per-channel tool read as drift: 354 of 383 "missing", the 20-line cap filled with false positives, and the few real ones never printed. Indexing the live set by its channel-stripped form as well takes that to 163.
  - Those 163 are then **reported as information, not error** — a correction rather than a softening. `internal_osc_path` is a convention string the generator synthesises and never validates against the router, whole namespaces (`/wfs/cluster`, `/wfs/network`) have no OSCQuery subtree at all, and an MCP call sends no OSC packet anyway. A missing path has never been why an MCP tool failed; it means the parameter has no OSC route, which matters to an OSC client and not to this one.
  - The auditor now also runs the **writability** check — the one that finds actually-broken tools — sharing its implementation with the `WFS_TEST_MCP_SURFACE` self-test (`MCPSurfaceAudit.h`) so the two cannot drift apart about what counts as dead.
- `session_get_global_state` gained a `ui` section, so `<UI>` can be inspected like every other config section.
- **The last three dead families reach their nodes: ADM-OSC (16 tools), the sampler (25 setters + 14 nudges) and network targets (8).** All three carried no index for the thing they addressed. ADM has four Cartesian mappings of three axes each and four Polar mappings; the sampler has 36 cells and a list of sets per input; the Network tab has six target slots. The CSVs enumerate every instance — `WFS-UI_network.csv` alone has 130 ADM rows — but the generator collapses rows sharing a Variable into one tool, with a comment asserting that per-instance selection is "handled by the C++ dispatcher at call time". It was not, and could not be: the tool had no argument naming which instance to write. That comment was the origin of the whole family of bugs and is corrected.
  - New accessors, each replacing a find-by-id scan that existed in two or three places: `getADMCartMapping`, `getADMPolarMapping`, `getADMCartAxis`, `getInputSamplerCell`, `getInputSamplerSet`. ADM identity is a **property** (`id`, `admCartAxisId`), never child position — Cartesian and Polar mappings are siblings under `<ADMOSC>`, so an ordinal walk runs off the end of one kind into the other. Sampler cells match on `id` (they are pre-created and never removed) while sampler **sets** match by ordinal, because deleting a set does not renumber the survivors.
  - **The nudge path learned about sub-trees too.** It had none, so the 14 sampler nudge variants would have read a value of 0 from nowhere and written it back to nowhere. Anything else that grows a nudge variant without being wired here is refused rather than allowed to do that.
  - **A sampler write now reloads that channel's cells and set.** `SamplerManager` keeps its own copy and the tree is not what the audio thread reads; the only existing reload path is the Sampler tab's callback, which reloads whichever channel the tab is showing. `samplerCellFile` is the one that matters most — without the reload the named audio file is never actually read.
  - `admPolarDistBreakpoint/Inner/Outer/Center` are deliberately **not** stamped as defaults, unlike the stray properties fixed earlier in this series: `ADMOSCMapping::loadPolarConfig` uses the absence of `admPolarDistInner` to decide whether to migrate a legacy min/max pair, so stamping them would send every pre-existing file down the new-style branch with default widths and quietly discard its real polar mapping.
- **The 15 gradient-map MCP tools reach the layer they name, instead of nothing at all.** `gm*` parameters live two and three levels below `<Input>` — `GradientMaps > GradientLayer > GradientShape` — and the generated tools carried only `input_id`, so they named a parameter they had no way to point at. (They never even reached the Input branch of the resolver: `gm*` does not start with `input`, so it defaulted to `Config` and fell off the end of that search.)
  - The generator can now attach extra index arguments to a row (`SUB_INDEX_RULES`, added to the shared codegen core in spatcore as an **optional** key, so a config that does not mention it behaves exactly as before). The three per-layer tools gained a `layer` argument; the nine per-shape tools gained `layer` and `shape`.
  - `gmLayer0Enabled` / `1` / `2` are the exception and keep taking no index: they are **routing tokens, not stored properties** — the layer is in the name and the property written is `gmLayerEnabled`. OSC ingress has done that translation by hand since the aliases were introduced; the MCP dispatch now does the same one, in the place every other surface goes through.
  - **A gradient write now re-rasterises the map for the channel that changed.** The rasterised map is a cache, and the only thing that rebuilt it was the editor's own save callback — which rebuilds whichever channel the Inputs tab happens to be showing. That is the right answer for an operator edit and the wrong one for a remote write, so the tree and the editor would change while the audio offsets kept coming from the old raster.
  - An index that names nothing is a clear error rather than a silent miss: a fresh layer has no shapes at all until someone draws one, and the tool says so.
- **16 more MCP tools reach parameters that previously existed only after the GUI had written them once.** `networkOscQueryEnabled/Port`, `networkOscSourceFilter`, the nine `tracking*` MQTT/OSC/PSN fields and `SamplerControllerMode` were stamped by no `createXSection` at all. They came into being the first time an operator touched the control, and `setConfigParamBySection` put them wherever its prefix tests led — which for a lowercase name like `trackingMqttHost` is none of them, so they landed in `<IO>`, the fallback drawer. Everything worked, because `getConfigParam` searches every section and takes the first hit; but before that first GUI write there was nothing to address, so every generic writer was writing into the void. They are stamped in their proper sections now, with the defaults the GUI already falls back to, so nothing an operator can see changes.
  - **`colorScheme` was two properties.** The GUI wrote it under the unmapped name `"ColorScheme"`, which became a *different* identifier on `<IO>`, while the MCP surface advertised the real one, `colorScheme`. Neither could see the other. `"ColorScheme"` now maps to the real identifier, which is stamped in `<UI>`.
  - **Older files are migrated rather than left with two copies.** A file written before this change carries the real value in `<IO>`, and the schema backfill would add a fresh default in the proper section — both lookups take the first hit in the same order, so nothing would break, but the duplicate is exactly the sort of thing that bites later when someone edits the copy nobody reads. `migrateStrayConfigProperties` moves each value across and drops the stray, including the `ColorScheme` → `colorScheme` rename, and runs *before* `ensureCompleteSchema` so no default is stamped over a real value.
- **`input_set_mute_macro` is gone from the MCP surface, because it never did anything.** Applying a mute macro is `InputsTab::applyMuteMacro`, and the selector resets to its first entry immediately afterwards; the parameter write only recorded which macro had run, and `inputMuteMacro` is not stamped on `<Mutes>`, so even the GUI's own write was dropped. There is no non-GUI implementation to route a tool to, so advertising one set a number and changed no mutes. Excluded with that reason, the way the generator's ignore list already handles parameters with no backing.
- **35 more MCP tools stop being inert: the binaural, cluster and `reverbsMapVisible` families now reach the parameters they name.** All three failed in `WFSValueTreeState::getParameterScope`, which guesses a parameter's home from its NAME PREFIX into an enum that had no member for Binaural or Clusters. Anything unmatched defaulted to `Config`, whose search probes a hardcoded seven-child list, so the write fell off the end and was dropped in silence.
  - **Binaural (7 tools)** — the seven `binaural*` parameters live on `Config/Binaural`, which that list never included. The GUI writes them through dedicated typed setters and was never affected; every generic caller was. This also revives `/wfs/config/binaural*` over plain **OSC**, which was being dropped the same way.
  - **Cluster (27 tools)** — `cluster*` and `clusterLFO*` reach a new `ParameterScope::Cluster`. The index was always plumbed (`cluster_id` becomes the channel index), only the scope was missing. Two traps handled: `clusterReferenceMode` / `clusterInputOrder` / `clusterInputsVisible` sit on the `<Cluster>` node while `clusterLFO*` sit on its `<ClusterLFO>` child; and the live LFO shares every property NAME with the stored presets, so the live cluster is resolved first and only `clusterLFOPresetName` — the one property unique to the preset list — addresses a preset. Note `getClusterState` takes a **one-based** cluster index while the dispatcher hands over a zero-based one; the conversion is now explicit at the boundary, which is what the first cut of this fix got wrong.
  - **`reverbsMapVisible`** — a Master-section display toggle that merely LOOKS like a per-reverb parameter. The `reverb` prefix sent it to the Reverb branch, which searches `<Reverb>` channel nodes and never finds it. Now named explicitly, like the channel counts, because the prefix lies about where the property lives.
  - **`samplerMidiZoneQuadrant`** — `sampler*` names never matched the `input` prefix despite hanging off an `<Input>`, so they defaulted to `Config` too. They now route to Input scope, which fixes the one that lives on `<Channel>`, a direct child. The cell and set properties live on grandchildren and still refuse until they get a sub-index.
  - Measured with `WFS_TEST_MCP_SURFACE=1`: **129 unwritable registrations down to 94** (115 distinct parameters down to 80). Each write was read back out of the live tree rather than merely observed to stop erroring.
- **The two input channel-count MCP tools now do what their names say, and no structural tool can restructure the session mid-show.** `system_i_o_set_stereo_input_channels` wrote `stereoInputChannels`, which `setParameter` has ignored outright since a channel's type became per-channel — so it spent the operator's tier-3 safety gate, wrote an undo entry, reported success and changed nothing. `system_i_o_set_input_channels` is labelled **"Mono Inputs"** but set the **total**, and removed by highest NUMBER while the System Config field of the same name removes the last channel of that type in **display order** — on a dragged list, a different channel. Both are now hand-written tools that call `setInputChannelCounts`, the same API the GUI field calls, with the same clamp: setting one axis leaves the other alone, and a reduction returns `removed_channels` naming exactly what went, from the same prediction the GUI's confirmation dialog shows.
  - **Channel counts are now refused while the audio engine is running** — from MCP as well as from the GUI. Structural edits have always been stopped-only, but that rule was enforced *nowhere* except by greying the System Config controls, so a remote caller could resize the routing matrices and release the algorithm underneath a live audio callback. `input_create`, `input_delete` and their output and reverb siblings are guarded too; all of them read the same `runDSP` flag the GUI greys on, so the two cannot disagree. The guard is deliberately not inside `WFSValueTreeState`: the config-load path calls `setNumInputChannels` directly, and a guard there would refuse to load a project whenever the engine happened to be running.
  - **A channel-count write re-prepares the engine.** No generated tool ever fired the topology callback — only the hand-written create/delete pair did — so `system_i_o_set_output_channels` and `set_reverb_channels` changed the tree and left the renderer, routing matrices, patch rows and meters describing a channel list that no longer existed. They appeared to work, which is worse than the stereo one that visibly did nothing.
  - Verified by five new self-test phases (W1-W8) rather than over the wire, because these two tools are tier 3 and the safety gate is deliberately UI-only. W7 drives the **real tool handler**, not the logic underneath it — a project fixture cannot help here either, since `runDSP` is a transient toggle `stripTransientToggles` removes on save, so a project can never load with DSP flagged running.
  - The CSV rows behind these two tools still described the abolished model — *"the LAST N input channels become stereo pairs"* — and are corrected, along with `CLAUDE.md` and two header comments that still called `setNumInputChannels` "the OSC/MCP path". It is the config-load path now.
- **An MCP tool that cannot write anything now says so, instead of reporting success.** The generic write seam had no failure channel: `TreeParameterStore::setParameter` is `if (tree.isValid()) write(...)` with no `else` and a `void` return, so a parameter `WFSValueTreeState` cannot resolve was dropped in total silence — and `dispatchGenericSet` then answered `ok` with the value the caller had *asked for*, echoed back, rather than the one that landed. The two together meant a tool could be completely inert and indistinguishable from a working one. A new `WFSValueTreeState::canWriteParameter` is consulted before the write by the generated setters, the generated nudges, `wfs_set_parameter` and `wfs_set_parameter_batch` (in its validation pass, so a batch fails before applying anything rather than half-way through), and a dropped write is now an `unwritable_parameter` error. Successful writes report the value that actually landed, plus `requested` when the state clamped it to something else.
  - **This is a diagnosis, not yet a cure.** Running the new `WFS_TEST_MCP_SURFACE=1` self-test against the app's own manifest reports **129 unwritable registrations covering 115 distinct parameters** — the entire `cluster*`, `sampler*`, `gm*`, `adm*`, `binaural*`, `networkTS*` and `tracking*` families among them. They have been inert for a long time and nobody could tell, which is the point. Those tools now fail honestly and are enumerated; making them work follows in later changes.
  - The self-test refuses to judge what the session cannot support: a per-channel parameter is only asked about when a channel of that kind exists (a default session has no reverb channels, and judging reverb against slot 0 would indict every reverb parameter in the app), and templated numeric-suffix families are skipped rather than looked up under their `{array}` placeholder. It says how many it skipped and why.
  - The four-way search for `generated_tools.json` was lifted out of the MCP setup into a shared helper, so the server and the self-test cannot disagree about which manifest they are talking about.
- **The app told OSCQuery clients nothing when a channel was retyped, and shouted when many changed at once.** `PATH_CHANGED` fired on a channel being added, removed or dragged, but an in-place mono↔stereo flip changes no node's existence and no mapped parameter, so it fell out at the reverse-map lookup and reached nobody — a client caching the channel list could not learn a channel had become stereo. It now rides the same structural notification, since that is what it is. In the same pass those notifications became **coalesced onto the existing 30 ms flush**: every structural edit arrives one channel at a time (`setInputChannelCounts` is a loop over add/remove, and `inputChannelType` is written per channel by the stereo split and by the inventory apply path), so a client that refetches on the notification — which is the point of it — was being charged one full namespace fetch per channel on a count change or a config load.
- **`/wfs/input/<n>/channelType` is new**, read-only. It is deliberately *not* an entry in `getInputAddressMap()`: `inputChannelType` lives on the `<Input>` node rather than in a subsection, so `getParameter` would have returned an empty var, and a map entry would have advertised a structural property as writable — a channel's type resizes patch rows and render sources and belongs to `setInputChannelType`, never to a parameter write.
- **Loading a config onto a channel list it does not describe is now refused, explained, and repairable — instead of silently crossing channels.** A user rebuilt an arrangement by hand until it matched a saved config — same monos and stereo pairs in the same places — and the load still produced mono channels carrying stereo parameter sets, with patch and snapshot references crossed the same way. It could never have worked: `mergeTreeRecursive` matches `<Input>` children by permanent **number**, the inventory rebuilds the list by number (retyping a live channel to whatever the file's same-numbered channel is), and `patchData` rows land by **position**. When a session's (position ↔ number ↔ type) relation differs from a file's, parameter data lands wrong by number while the patch lands wrong by slot — opposite directions at once — and dragging cannot fix it, because dragging changes position and the merge reads number. It happens on a fresh session as much as a latched one.
  - Every load now goes through a **channel identity gate**. A file's channel list is read *without* applying it and compared against the session; a safe load proceeds untouched, and an unsafe one is refused by the import primitive itself unless the operator confirmed — so no caller, present or future, can bypass it. The dialog names every affected channel by number, name and type and offers the fix that fits: **Take the file's numbers** (every channel keeps its place, settings and hardware inputs; only its number changes, so snapshots and cues written against the file reach the right channels), **Rearrange first**, or **Load anyway** with the exact list of what would be retyped, removed, created or cross-patched. Complete project loads check the one thing that can go wrong there — `system.xml` disagreeing with `inputs.xml`, which storing either on its own produces.
  - `inputs.xml` and snapshots now carry each channel's **hardware-input fingerprint**. It is never used to repatch; it lets a file saved under one patching be recognised before it is applied to another, and when it yields a clean one-to-one match it drives the renumbering suggestion without needing the arrangement to match at all. A manual *Reload Snapshot* whose fingerprint disagrees with the live patch gets a dialog (fix the numbers first / proceed, it's on purpose / cancel); a cue-driven recall never blocks — it is applied and reported in the log, the status bar and, from MIDI, spoken. Recall also stops being silent about entries with no live channel.
  - The Arrange window gains **From file…**, which pulls a saved channel list (numbers or order) onto the session without loading anything else — the "one-time reorder of the internal channel ID" the user asked for.
  - The three dormant load wrappers in `WfsParameters` are deleted: no callers, and each was a way to reach a primitive around the dialog by accident.
- **Reload Input Config silently mis-patched every channel moved since the last save.** The display-order restore in `applyInputsSection` raw-moved the node and left the patch row behind. That is correct for a *complete* load, where the file's own patch overwrites every row afterwards; loading `inputs.xml` on its own loads no patch, so the live rows stayed in the old order while the nodes took the new one. Rows now follow their nodes whenever they are known to be aligned with them.
- **The count-reduction dialog named the wrong channel.** It predicted victims by *highest number* while `setInputChannelCounts` removed the *last in display order* — identical until a latched list is dragged, after which the dialog promised #12 and the code removed #9; the function's own comment claimed the rule it did not implement. The display-order rule stays (the bottom of the Arrange list is something the operator can see); the prediction now comes from the same walk the removal runs, captured by slot before anything mutates, and the dialog names each channel by name, number and type and says that the edit clears every tab's undo history. Verified to fail under the old prediction.
- **The Arrange window now says what reordering does**, because it means two different things either side of the latch and the user's own model of the latched case was wrong twice over: a drag moves the node *and* its patch row together (no manual re-patch), and numbers are permanent (no snapshot mess). The mess they saw came from loading across a mismatch, which felt like the same gesture.
- **Reloading a project could pivot a cluster around the wrong source.** `clusterInputOrder` is a CSV of 0-based **slot** indices, persisted in `system.xml` while the slot space it indexes is defined by `inputs.xml`. `applyConfigSection` merges `<Clusters>` and only *then* reconciles the channel inventory, so the CSV was rewritten against a frame of reference it was never expressed in: deletions ran `remapClusterInputOrders` and shifted tokens, while the display-order restore — a raw `moveChild` — did not remap at all. Half-corrected, and therefore worse than either extreme. With Reference Mode = *First Input*, the default, the first token picks the pivot for cluster drag and rotate from the Map, OSC and the Remote, so a reloaded show pivoted around the wrong channel, silently, and wrote the damage back on the next store.
  - This was a regression introduced alongside the channel inventory below. The old `setNumInputChannels` path shrank by removing the highest-*numbered* channel, which on the ordinary "launch, then load" path is also the highest slot — nothing beneath it shifted. The inventory's reconciliation removes by set membership and can delete a **low** slot.
  - The file now carries permanent channel **numbers**, marked `<Clusters inputOrderKey="number">`, converted at the boundary exactly as snapshot scope already does. The CSVs are lifted off the file *before* the merge (afterwards, "the file had none" and "the file had empty" are indistinguishable — every live cluster carries `clusterInputOrder=""`) and materialised *last*, once the prune and the reorder have finished moving slots. Files written before the marker are read as slots and restored verbatim, which is correct because by then the live slot space is the one they were saved against; they become number-keyed on the next save. Gated by a self-test phase that deletes a **low** slot specifically — verified to fail without the fix, because a grow-then-reload test passes on the broken code.
- **Three snapshot parameters were never captured, in a way no round-trip test could reveal.** A `ScopeItem`'s `sectionId` is a display grouping that mirrors the GUI tab layout rather than the ValueTree, but the save, recall and trim loops all matched on it. So `inputJitter` (on `<Position>`, shown under LFO), `inputMuteReverbSends` (on `<Mutes>`, shown under Hackoustics) and `inputAdmMapping` (on `<Position>`, under a pseudo-section with no node at all) were skipped on **both** sides — symmetrically, so storing and recalling round-tripped nothing perfectly. `inputAdmMapping` had never been written to a snapshot in the feature's lifetime. The loops now use `hasProperty` as the sole discriminator, which is exact because no paramId exists on two different `<Input>` child nodes; grid rows stay where operators expect them and the on-disk format is untouched, since `sectionId` was never serialized.
- **Map lock, map visibility and the Lightpad pad-zone assignment now survive a snapshot recall.** `<Channel>` was the only one of nine sections that opted out of the generic loops, and it did so as *three* independently hand-written allowlists — extract, apply, trim — with no coupling: forget one and a property is never stored, or stored and never recalled, or left on disk after being scoped out. They are one table now. `inputSolo` stays out deliberately (transient monitoring), and so does `inputHiddenByCluster`, a cache of `(inputCluster, clusterInputsVisible)` that `ClustersTab` recomputes for every channel in a `callAsync` *after* a recall completes — restoring it would be overwritten a message-loop tick later. Snapshots stored before this change restore nothing new, because the apply path is `hasProperty`-guarded; only re-stored snapshots carry the new properties.
  - A partially scoped recall can leave two channels claiming one pad zone, which `buildZoneToInputMap` would resolve by silently keeping the highest slot. Lowest slot keeps it, later claimants are cleared and logged — the same rule as the input-patch column dedupe, so a half-repaired session cannot contradict itself — and the corrected mapping is pushed to the hardware, which no recall path did before.
- **Seven reads silently fell back to their defaults on any loaded project.** `ValueTree::fromXml` types every property as a string, so a read guarded by `isInt()`/`isDouble()` works on a fresh tree and defaults on a loaded one — and snapshot recall re-injects those string vars into the live tree, so this was never limited to project load. The consequences ranged from cosmetic to serious: **all twenty per-array reverb mute macros did nothing** (every output read array 0 while the macros target 1-10); remote/OSC path-mode waypoint capture was dead; **relative OSC commands jumped to the delta instead of nudging**, the current value having read as 0; **snapshot recall emitted no OSC at all** on the plain-OSC branch, a recalled string failing the numeric test that gates egress; the `/remoteInput/*` dump flipped every integer parameter's type tag from `i` to `f`; and OSCQuery advertised `"s"` for every numeric parameter and pushed `,s` over WebSocket. The coercing helpers that already existed for exactly this were file-static inside `OSCManager.cpp` and now live in `Source/Parameters/VarCoercion.h`. Where a type tag is involved the answer comes from the **parameter**, via the bounds table, never from the var. Genuine wire-value type checks — OSC arguments, MQTT payload fields, MCP JSON-RPC arguments — are deliberately untouched.
- **AutomOtion's polar destination was not carried by snapshots, and half-applied on recall.** `inputOtomoCoordinateMode`, `inputOtomoR`, `inputOtomoTheta`, `inputOtomoRsph` and `inputOtomoPhi` were in no scope item, while `inputOtomoZ` — shared with the cylindrical form — was. So recalling a cue in cylindrical mode restored the destination's height and left R and theta at their live values, producing a destination matching neither the snapshot nor the state before the recall. `AutomOtionProcessor` reads the mode and the polar targets at trigger time, so this was real motion, not a display detail. All three representations now belong to the one "Destination" item.
  - The omission survived the feature's entire life because save and recall consult the **same** tables: an absent parameter is skipped symmetrically, so storing and recalling it round-trips perfectly. A new self-test phase now walks every property on every `<Input>` child node and fails unless it is either carried by a scope item or named on an explicit not-snapshotted list with a reason — the five current exclusions being `inputName`, `inputSolo`, `inputOtomoPauseResume`, `inputHiddenByCluster` and `samplerMidiZoneQuadrant`. It also asserts the reverse, so an exclusion that quietly becomes covered is caught too.
- `/cluster/inputOrder` shipped raw **slot** indices on the wire, while `/cluster/trackedInput` in the very same loops converted to permanent channel numbers. A client matching the order list against the `/remoteInput/*` ids it already holds would have found nothing, and one that did not notice would draw the wrong channels after any reorder. Nothing consumes the address today — which is why it was free to be wrong — so this changes no observable behaviour and is fixed before something starts to rely on it.
- The cluster tracking-conflict dialog named channels by `slot + 1`, so after any deletion or reorder it sent the operator to check a live but unrelated input. It was the last survivor of that family — the two in the Inputs tab were fixed earlier. Its header and per-cluster line were also hardcoded English while the lines around them used `LOC`; both now have keys in all nine languages. The two Map-drag undo labels carried the same slot-vs-number confusion and are fixed alongside.
- **Reloading a session rebuilt every stereo input as mono, and left mono channels holding two hardware inputs.** `<IO inputChannels>` is a **sum**. Under the stable-number model the mono/stereo split and the display order live nowhere but the per-channel `inputChannelType` and child position on each `<Input>` node — and those are written to `inputs.xml`, not `system.xml`. So `applyConfigSection` read "22" and called `setNumInputChannels(22)`, which appends *default mono* channels: both stereo pairs gone. The patch in the very same file then loaded on top, and `patchData` rows are positional and **do** load in file order, so the two rows that legitimately held two hardware inputs each landed on channels that were now mono. That is the reported symptom, and the file describes it exactly: 22 rows, rows 1 and 22 two columns wide, and not one word about which channels are stereo.
  - A full project load *partly* hid it, because `inputs.xml` is applied afterwards and restores the types. **Reload System Config on its own never was** — and neither was a project whose `inputs.xml` was missing or unparseable, since `loadCompleteConfig` continues past that failure and the show came up silently all-mono with no error naming the loss.
  - The system config now carries an explicit **channel inventory** — `<IO><InputChannelList><Ch n= type=/>`, one entry per live channel in display order. Two counts would not have done: mono and stereo interleave freely (the file that prompted this has stereo at slot 1 *and* slot 22), so the arrangement has to be recorded per channel rather than tallied — and the inventory is a superset anyway, yielding both counts, the interleaving, the permanent numbers and their gaps. It is a **file artifact**, derived at save time and evicted from the live tree on load, so it cannot drift from the `<Input>` nodes that remain the single source of truth; and like `channelNumbersUserOwned` it is deliberately kept out of the schema template, or `ensureCompleteSchema` would back-fill an empty one onto a legacy file and make absence ambiguous. Absent still means "legacy, fall back to the sum".
- **A loaded patch was never validated at all.** `applyAudioPatchSection` is a bare `mergeTreeRecursive`: no parse, no row-count check, no per-row capacity check, no column-uniqueness check. The three repair helpers that would have caught the mono row with two hardware inputs existed, but ran only from `handleChannelCountChange` — `handleConfigReloaded`, the funnel every load actually goes through, called `loadAudioPatches()` and nothing else. So the damage was baked straight into the runtime maps, where it was invisible: a duplicate column resolved last-writer-wins into `inputPatchMap` while **both** rows kept it in `inputPatchPrimaryHw`, a row past the live channel count was written and only filtered later in `applyInputPatch`, and a third column on a row was dropped without trace.
  - `repairInputPatchAfterLoad()` is now the one definition of the repair order — row count → mono capacity → column uniqueness → stereo R companion — and runs from **both** funnels, on the load path immediately before `loadAudioPatches()`. Every step is idempotent and a provable no-op on a re-flowed diagonal, so neither caller has to know whether the other already ran it.
  - `dedupeInputPatchColumns()` is new: a hardware input may feed at most one channel, an invariant the interactive editor upholds and a merged-in string does not. Lowest row wins, matching `sanitizeMonoPatchRows`' within-row rule so a half-repaired patch keeps a consistent answer about which hardware input survives.
  - Both column-dropping repairs now **log a warning naming the channel**. A show's patch must not change under the operator with no record of it — the older silent rewrite was findable only by noticing the sound was wrong.
  - A half-patched stereo row is left half-patched (a legal, displayed state — the yellow `[L3 R?]` badge) rather than stealing a column from a neighbour to complete it.
- **A saved channel-number gap could resurrect a deleted channel.** `mergeTreeRecursive` matches `<Input>` children by type + id and never removes a target child the source lacks, so the legacy sum path's dense 1..N guess left a ghost: save 6 channels numbered 1,2,3,4,5,7, the guess makes 1..6, the merge appends 7, and 6 survives — a default channel eating a render source and, because patch rows are positional, shifting every row after it. These are now pruned, under two guards: only when the config section had **no** inventory, and only when the file's channel count **equals** what that section left behind. That equality is the ghost's signature. Unequal counts mean the two files disagree about the size of the show — a system config stored on its own, say — and there the shorter file must not silently delete the operator's channels.
- **The ORTF (legacy) binaural mode aimed its virtual capsules the wrong way as soon as the listener was moved off the stage axis.** The two capsule POSITIONS rotated correctly with the listener's seat but their FACINGS were built from `-listenerAngle`, so the pair counter-rotated against the head it was strapped to — a pointing error of exactly twice the seat angle. It vanished at 0° and 180°, which is why it survived: those are the two angles anyone checks. Everywhere else the keystone pattern quietly ate the stage. A source at the stage origin measured 1.000/0.668 across the two capsules at 30° (a 3.5 dB pull to the left, where the correct geometry gives a flat 1.000/1.000 at every angle), the right capsule fell to 0.001 — effectively muted — at 67.5°, and at ±90° a centred source came out 7.7 dB down in both ears. Worse than the level error, the image could invert: at 90° a source 3 m to the listener's *right* rendered 14.7 dB louder in the LEFT channel. The delay cue was never wrong, because it derives from the positions — so the two cues actively fought each other, which is the kind of thing that sounds "off" without sounding broken.
  - This is the one change here that alters existing audio, and only in ORTF mode at a non-zero Orbit. The previous behaviour was a sign error, not a voicing, and there was nothing to preserve: the corrected geometry is rotation-invariant, so the stage now sounds the same from every seat, as it always should have.
- **Input level meters were dead whenever the WFS engine was not running, and froze rather than falling when it stopped.** Every branch of `LevelMeteringManager::updateLevels()` sourced input levels from a WFS processing *algorithm*, and the manager held no reference to the binaural renderer at all — so binaural-only monitoring, the exact case the binaural renderer exists for, showed nothing. The algorithm enum says which algorithm is *configured*, never whether one is *running*: it is a persisted user setting, no stop path clears it, and the algorithm pointers are addresses of member objects that are never null. So a stopped engine kept reading its idle detectors, either at −200 dB or frozen at the last pre-stop value, and the Map cannot tell either from silence.
  - An input level is a property of the **input**. It is now measured on `patchedInputBuffer`, per render source, from one helper called at the single point both audio paths share — right after stereo decomposition, in the WFS branch and the binaural-only branch alike. Post-patch, post-sampler, post-decomposition, so it sees sampler-driven preproduction and stereo slices, neither of which a hardware-side meter can.
  - The tap is a like-for-like *relocation*, not a new measurement — the algorithms' detectors read the very same samples one stage later. What changes is the envelope, deliberately: those detectors exist for the Live Source Tamer and carry a compressor's ballistics. Peak keeps its 100 ms release. RMS was a true 200 ms sliding window, and a one-pole matches a rectangular window of length T at τ = T/2 while converging to the identical steady-state value, so RMS is a **symmetric** 100 ms one-pole on the mean square — an instant-attack RMS would leap to near the peak on every transient.
  - Both taps now carry a per-block freshness stamp and report silence past 250 ms, substituted at read time so the message thread never races the audio thread's state. This also fixes the Input Patch header tint, which stayed lit at the last block's levels forever once the audio device closed.
  - Output levels and thread performance genuinely *are* per-algorithm, so they keep the switch — but they gained the not-running guard they were missing, or they freeze for the same reason.
  - Related: with processing on but no outputs patched yet, `OutputBufferAlgorithm::processBlock` returned on `outputProcessors.empty()` *before* notifying the input-analysis thread. That no longer affects metering, but it starved the **Live Source Tamer's** detectors, so gain reduction silently did nothing while a rig was being set up. The notify moved above the early return.
- **AutomOtion's audio trigger had the same root cause and is fixed with it.** It read input levels from the same idle algorithms, so level-triggered motion never fired in binaural-only mode. It now reads the shared input levels. Trigger ballistics shift slightly, since the new envelope is a display meter's rather than the tamer detector's.
- **A head tracker that blinked rotated the scene instead of holding it.** A webcam losing your face for 300 ms, or a dropped USB frame, made the renderer substitute the *manual* yaw/pitch/roll for that block. That was never a click — the ITD smoother and the shadow-coefficient ramp absorb the step — but it aimed somewhere else: with any non-zero manual yaw the whole room swung to a different heading and back on every hiccup. A selected tracker now holds its last good attitude; the manual angles are the fallback for "no tracker selected", which is what they mean.
- **`WfsRotationDial` ignored `setEnabled()` entirely.** `juce::Component::hitTest` never consults `isEnabled()`, and a bare Component does no disabled painting, so a dial its owner had disabled stayed at full brightness and fully draggable — the operator dragging the one control that still looked live in a greyed-out section. Both callers already assumed otherwise. It now dims and stops accepting input.
- The Listener Geometry panel's editors (Yaw/Pitch/Roll, Listener X, ear height, head radius) never got the numeric-editor setup every other field in the tab receives, so they had no input filter and no select-all-on-focus: clicking a Yaw field showing `0` and typing `45` produced `450`, which clamped to 180 — a half-turn from a keystroke that looked correct.
- The Orbit dial truncated toward zero instead of rounding, losing up to a degree on every write and leaving a 2°-wide dead band across 0 where the dot moved but nothing changed. The Stream Deck mirror of the same parameter already rounded.
- `binauralListenerX` was added to world X after the angular placement, so the "lateral" offset was only lateral at Orbit 0 — at 90° it moved the listener fore/aft instead of sideways, and at 180° it moved them to their left. It now rides the listener's own right-ear axis at every seat.

### Changed
- **"Listener Angle" is now "Orbit", because that is what it does.** It was the only rotation-shaped control in the binaural panel and it was documented as *"horizontal rotation of binaural listener view"* — but it is a **seat placement**: it moves the listener around a circle of Listener Distance about the stage origin, and they face the origin from wherever it lands. The scene never rotates. What changes is the distance to every source, and with the HRTF distance law clamping at 1 m that is worth up to +14 dB, landing differently on every source. Turning it read as the renderer misbehaving — "something happens but it mostly makes things much louder" — which is exactly right when you have been walked into the middle of the band and nothing on screen says so. The stored parameter, its id and its OSC path are unchanged; the label, the help text and the MCP tool description now describe the orbit honestly, and the MCP description no longer promises fractional degrees it never supported.
- **A Head Yaw dial sits beside Orbit**, driving the manual yaw that actually turns the head on the spot. Yaw is seat-relative — 0 faces the origin from any seat, which is also what a tracker's Set Zero establishes — so turning Orbit re-aims a tracker's zero along with the seat, and the help text now says so. While a tracker is active the dial mirrors the tracked yaw and is locked: a tracker *replaces* the manual yaw rather than offsetting it, so leaving the dial draggable would let the operator fight a control that cannot win. Mirroring it also gives the panel a second, far more legible sign that tracking is alive; until now only a small text readout moved.
- **The Orbit dial reads like the Map**: 0° at the bottom — the audience side, where Orbit 0 actually seats you — running counter-clockwise, instead of 0° at the top running clockwise. This is opt-in per dial; the LFO phase, input phase and stereo axis dials keep the default, since a phase has no plan view to agree with.
- **The Map draws the binaural listener** as a head glyph with a facing indicator, dimmed when the renderer is off. Nothing on screen used to show where the listener was, which is most of why moving them read as a malfunction. The glyph also makes a tracked head turn visible, and shows the listener translating on a legacy↔HRTF switch (legacy pins ear height at 1.5 m and ignores the sideways offset). Its position and facing come from a shared `WFSBinauralListener` helper so the Map can never draw a listener the renderer is not rendering — the same reasoning, and the same shape, as `StereoImageGeometry`.
- **ORTF (legacy) mode no longer holds the webcam.** That mode's renderer returns before head orientation is read at all, but the tracker selection was resolved with no reference to the render mode — so selecting the webcam and switching to legacy left the camera open, LED on and unavailable to other applications, with zero effect on the audio. The persisted selection is untouched, so the tracker re-engages on the way back to an HRTF mode.

## v1.0.0beta42 — 2026-08-18

### Added
- **Snapshots can be recalled from a MIDI keyboard or pad controller.** The input device is chosen in *Audio Interface ▸ Device Settings*; the channel and note are bound per snapshot in its Scope window; a note-on **above velocity 64** recalls it through the same scope-aware path as the *Reload Snapshot* button and `/wfs/input/snapshot/load`. Velocity ≤ 64, note-offs and velocity-0 note-ons are ignored outright rather than given a second meaning — a second gesture on the same key is a trap in a show, where the only thing that matters is that a firm hit fires the cue and nothing else does. A held pad or a MIDI echo cannot fire the same note twice inside 250 ms; when two *different* bound notes land inside one 5 ms tick the later wins, because a recall costs tens of milliseconds and queueing them would make the app chase cues the operator has already moved past.
  - *Why the binding lives on the `<InputSnapshot>` **root*** rather than inside `<ExtendedScope>`: it makes "who owns note 60" an outer-element XML parse — a few hundred bytes per file regardless of snapshot size — instead of a full read of every snapshot's channel data, which is what funds the live conflict check while you type. It also keeps notes out of scope **templates** for free, since those share the scope serializer; otherwise a template would hand the same note to every snapshot built from it. And it makes the binding follow the file: copy, rename or restore a snapshot and its note comes with it, where a project-level table would need a hook on each of those and still could not see a rename done in Explorer.
  - *Why the listener lives in `MainComponent`* and not in the Audio Interface window, which has been stopped-only since beta41 — a listener owned by that window would be absent during a show, the only time this feature matters. The window owns the selector; `MainComponent` owns the port and the index. For the same reason the trigger owns its `juce::MidiInput` directly instead of going through `AudioDeviceManager::setMidiInputDeviceEnabled`, whose selection is replayed only on the device-state fast path: the `openNamedDevice` fallback never calls `initialise()`, so MIDI would have died on exactly the launches where the audio device failed and the show most needs to keep running. MIDI recall works with no audio device open at all.
  - *Why the MIDI thread never touches the app*: a velocity test, one relaxed load from a 16×128 atomic table and one store of a packed key. No `callAsync` allocating on a high-priority thread, no captured `this` to outlive anything — the existing 200 Hz timer polls the parked key and does the work on the message thread.
  - The device selection is machine-local and remembers **identifier and name**, because a MIDI identifier's format is the OS's and is not promised stable across reboots. An unplugged device stays listed as "(not connected)" rather than silently reverting to Off, and re-opens itself when it returns — including across a restart, since the selection lives in `WFS-DIY.settings` and not in the audio device blob.
  - A channel+note already claimed by another snapshot is **refused**: the *Update Snapshot Scope* button is withheld and a red label names the owner. A collision that arrives on disk instead — a copied file, hand-edited XML, a restored backup — cannot be refused, so it resolves first-wins in file-name order (deterministic and identical on every machine) with a logged and status-bar warning naming both.
  - **The connection is snapshot recall and nothing else**, which the UI says outright — the selector is labelled *"MIDI snapshot recall:"* and its tooltip leads with "Snapshot recall only". The port is opened for input alone, the app never sends to it, and the only messages it acts on are note-ons that recall a snapshot; everything else falls through. ROLI Lightpad Blocks keep their own independent connection and are unaffected (a Lightpad's port does appear in the selector and should not be chosen — on Windows a MIDI port cannot be opened twice).
  - Bindings are for **input** snapshots only. MIDI Learn, Program Change and MIDI Show Control are deliberately out of scope; the trigger is shaped so Learn drops in later without changing anything else.

### Fixed
- **Recalling an input snapshot cleared the snapshot selector and greyed out its own buttons.** `refreshSnapshotList()` rebuilt the dropdown with `clear()` + `addItem()` and never restored the selection, and `ComboBox::clear()` leaves the selected index at −1 — so the box went fully blank, not even falling back to the "Select Snapshot…" placeholder, and `updateSnapshotButtonStates()` then disabled Load, Update, Delete and Reload-without-scope. Pressing *Load* twice in a row was impossible without reopening the dropdown. The rebuild is reached from the recall path (`onConfigReloaded` → `handleConfigReloaded` → `refreshFromValueTree`), so the action that most needs the selection was the one that destroyed it. Three more symptoms had the same single cause: opening the dropdown and pressing Escape cleared the selection *and* left the buttons stale-enabled, because that path never called `updateSnapshotButtonStates()`; an OSC snapshot store cleared the GUI selection even when it named a different snapshot; and Delete left the box blank instead of showing the placeholder. The list now remembers, rebuilds, and reselects — the idiom `SnapshotScopeWindow::refreshTemplateList()` and `SystemConfigTab::rebuildBinauralTrackerList()` already used; `refreshSnapshotList()` was the only rebuild in the codebase that dropped its selection.
- Four snapshot buttons compared the selector's text against the hardcoded English literal `"Select Snapshot..."`, which would have silently passed the placeholder through in any other language once the box started resting on it. They now test `getSelectedId() <= 1`, which needs no string at all and cannot drift from the localisation table.
- The `<ExtendedScope>` sample in `Documentation/CLAUDE.md` documented a format the code neither writes nor reads (`applyMode="1"`, `<Item id=… included=…/>` children, `version="1.0"`). Corrected, with a note that `version` is written but read nowhere and that `fullChannels` is write-only — a live example of why a written attribute must not be assumed to round-trip.

### Changed
- **There is now one snapshot recall path instead of two.** The Inputs long-press and the OSC address had drifted apart — the OSC one validated the project folder and the snapshot name and refreshed the Inputs tab twice; the UI one used a per-tab scope cache and validated nothing. Both now call `MainComponent::recallSnapshotByName()`, which is also where the MIDI trigger lands rather than becoming a third copy. It is non-reentrant, because `ParameterDirtyTracker`'s suppression flag is a plain bool with no nesting counter and an inner release would mark the outer recall's remaining writes as operator edits. An externally-triggered recall now also moves the snapshot dropdown to what it actually loaded, so the operator can see which cue is live.
- **MIDI- and OSC-triggered recalls no longer create undo entries.** A cue-driven show would otherwise push one entry per cue and bury the operator's own edits under them. The mechanism already existed for MCP-origin writes — `getActiveUndoManager()` returning nullptr, which every write path already tolerates — and is now reachable as `spatcore`'s `TreeParameterStore::ScopedUndoSuppression`. It has to be an explicit flag rather than an origin tag: a snapshot load opens its own `OriginTagScope { Snapshot }` internally, which replaces whatever the caller set, so by the time the writes happen the origin can no longer tell a MIDI recall from a button press. The *Reload Snapshot* button keeps its undo entry. `undo()`, `redo()` and `clearUndoHistory()` gained the null guards they had been missing.
- **The head tracker calibrates itself instead of waiting for you to press a button.** Set Zero used to perform a capture-instant full-pose tare, which was only ever as good as the wearer's posture at the moment they clicked, and did nothing about yaw drift afterwards. The tracker library's new `htk::Stabilizer` replaces it with continuous estimation, built on one observation: **body-frame gravity is invariant under any yaw manipulation** — drift, recenter, the firmware's rest yaw-hold — so it is the one signal that yaw bookkeeping provably cannot corrupt.
  - **Auto-level** derives the pitch/roll mounting tilt from a ~120 s average of body-frame gravity taken while the unit is worn, re-anchoring yaw on each refinement so the output never jumps. A **wear gate** decides when to trust it: worn heads show micro-motion (breathing, sway) where a desk is dead still, and a large gravity step reads as pick-up/put-down and immediately distrusts the estimate. That is what stops headphones parked at an angle from teaching a wrong level.
  - Mount **azimuth** is not observable from gravity — a puck twisted about vertical looks identical — so yaw still needs a human action. **Set Zero now means recenter (yaw only)**, which is the user-visible change: it can no longer bake in the pitch of someone who happened to be looking down when they pressed it. The head unit's new **double-tap** does the same thing without reaching for the mouse, which for a listener already wearing headphones is the better affordance.
  - **Auto-center is deliberately left off.** It would leak yaw toward the long-term mean heading, which suits a desk user facing a monitor but not a WFS scene, and the library's own default agrees.
  - `headtrackUsbWearThresholdDeg` joins the machine-local settings. It is the one constant the library ships explicitly unvalidated — a desk reads about 1e-3° and a worn head 0.05–0.5°, so the 0.02° default sits between them by estimate rather than measurement. Too high and auto-level never engages; too low and a desk looks worn. Exposed so it can be calibrated against real captures without rebuilding on three OSes.
  - The app log now reports worn / not-worn, auto-level engagement with the estimated mount tilt and confidence, and each double-tap. Those transitions are the readout the threshold is calibrated against, and a tap has no on-device feedback beyond an LED blip, so confirming it landed matters.
  - Picked up with the tracker submodule bump, which also brings two **additive** ORIENT flags (`REST`, `TAP`) and firmware drift machinery: a converged-bias definition, a five-condition rest gate, and a slew-limited yaw-hold servo that cancels residual rest drift without being able to eat a genuine head turn. Additive per the protocol's §1.9 contract, so no version bump and no change to the byte-exact test vectors.
- The synthetic `htgen` capture cannot exercise auto-level: it emits a pure yaw sweep with a constant gravity vector, so the wear gate correctly reports "not worn" and the estimator never engages. Discovery, routing, streaming and the tap path are exercised without hardware, but **auto-level and the wear threshold can only be validated on a real head unit**.
  - A later submodule bump carries the hardware tuning that came out of the first bench session, almost all of it firmware: the head unit's raw zero-rate gyro offset exceeded the fusion filter's rest veto, which had been permanently blocking rest detection, bias convergence and `BIAS_OK`. It is now captured at boot across a genuinely quiet second, since the unit is always in someone's hand right after a flash and a motion-polluted capture is worse than none. The measured sample rate also turned out to be 431.6 Hz rather than the nominal 416, a 3.7% scale error in the fusion.
  - Host-side that lands as one behavioural change worth knowing: **a detected tap and an applied recenter are no longer the same event.** A brisk hand jerk could fake a double-tap, so the action is now honoured only for a wearer who has been settled for about two seconds — donning headphones is a wear transition full of tap-like jostles — and is then deferred until the head stops moving, so "front" is never captured mid-swing. The tap is still counted and still reported either way, so the log now says *detected* rather than *recentred*, which is the only thing it can honestly claim.
- Version bumped to 1.0.0beta42 across every generated target: `WFS-DIY.jucer`, the generated `JuceHeader.h`, the vcxproj `JUCE_APP_VERSION`, `resources.rc` (both the string fields and the numeric `FILEVERSION` / `PRODUCTVERSION`), the Linux `Makefile`, and the macOS `Info-App.plist` / `project.pbxproj` — 16 occurrences, by Projucer resave, not by hand.

### Chore / Internal
- `MidiSnapshotTrigger` is a new header-only class next to `AppSettings.h` rather than in `Source/Controllers/`, whose headers are all listed in the `.jucer`. Placing it beside the unlisted headers keeps the version bump as the only Projucer resave in the release.
- Known limitation, recorded deliberately: because the MIDI input selector lives only in the Audio Interface window, which is stopped-only, **MIDI recall cannot be disarmed or verified mid-show** without stopping processing. The workaround is to stop sending the note. A *System Config ▸ Controllers* mirror would be a purely additive follow-up.

## v1.0.0beta41 — 2026-08-17

### Added
- **The binaural monitor is now a real HRTF renderer.** The previous renderer was two virtual microphone capsules 20 cm apart at ±45° — an ORTF-ish delay-and-sum whose stereo image was essentially the 0.58 ms inter-capsule delay, with no head shadow, no elevation cues and no externalization. A **Render Mode** selector now offers three algorithms:
  - **ORTF (legacy)** — the existing code path, byte-for-byte. Old sessions load into it (a missing `binauralRenderMode` reads as 0) and sound identical by construction; it remains the null-test reference.
  - **Structural HRTF** — a parametric spherical-head model rendered per source in the head frame: Woodworth ITD on the existing fractional delay lines (smoothed by `DelayTargetSmoother`), Brown–Duda head-shadow filter with per-sample coefficient interpolation so head rotation cannot zipper, an elevation notch, and 1/r plus the familiar air-absorption shelf. Personalized via a **head radius** control; near-field correction was deliberately left out (sources sit metres away).
  - **SOFA file** — measured HRIRs through a custom uniform-partitioned convolver (one forward FFT per source feeds both ears; direction changes swap pre-FFT'd grid spectra with ~2.5° hysteresis and a one-block crossfade). `juce::dsp::Convolution` was evaluated and rejected — its background loader is built for occasional IR swaps, not per-block direction changes. SOFA sets are baked at load onto a uniform 5°×10° grid with **ITD extracted and HRIRs time-aligned** (interaural cross-correlation plus loud-ear onset split; threshold-only onset detection mis-splits the shadowed ear's creeping-wave pre-arrival), so both render modes share one smoothed-delay ITD path. Ships with the **SADIE II KU100** set — repacked losslessly from 36.3 to 10.6 MB (`tools/repack_sofa.py`: float64 kept because libmysofa's array reader requires it, shuffle+deflate does the shrinking; the IR data is bit-identical) — and user files import into `<project>/sofa/` through an IR-picker-style combo. Reads via vendored **libmysofa** + a zlib inflate subset (`Z_PREFIX`ed to coexist with JUCE's embedded zlib).
  - The HRTF modes add listener X offset and ear height, spatialised reverb (below), and head tracking (below). Everything new lives in **`spatcore/binaural/`** as an app-agnostic engine — per-source direction math deliberately *not* contorted toward HOA; XOA's SH-domain binaural is specified separately in that repo's `Documentation/hoa-binaural-handoff.md`.
- **Head tracking, with a webcam tracker you can use today.** Head *attitude* deliberately bypasses the damped parameter pipeline (tracking that lags the head by the position path's ~100 ms one-pole feels broken): the render worker reads the active `HeadOrientationSource` fresh every block through an `RtSnapshot` fast path, while listener *position* stays on the damped 50 Hz path. Manual yaw/pitch/roll parameters remain the fallback whenever no tracker is active or a tracker goes stale (300 ms without a pose slews back to manual).
  - The **Webcam** source is a per-OS plugin (`wfs_headtrack.dll` — the GPU vendor-plugin split applied to computer vision, so OpenCV never touches the app build) loaded through a **versioned, POD-only C ABI** (`spatcore/binaural/plugin/HeadTrackPluginApi.h`) that fixes the GPU ABI's documented stale-DLL trap. Inside: camera capture with a latest-frame mailbox (frames are dropped, never queued — queueing is accumulated latency), YuNet face detection (vendored 230 KB MIT model), and head angles computed **geometrically from the eye centers and nose tip** with the axes decoupled by construction — roll is the eye-line slope and nothing else, yaw/pitch are the de-rolled nose offset/drop. It is deliberately not a 5-point `solvePnP`: mouth corners are unreliable under facial hair (a nod read as *roll* on a bearded face), `SOLVEPNP_ITERATIVE` without a guess needs six points, and the naive canonical-face frame is improper against the camera frame (mirror solutions at yaw ≈ 180°). Robust to beards, glasses and headphones; ~30–50 ms motion-to-ear; constant biases die in **Set Zero** ("look at the stage, click" — matrix pre-multiplication, never per-angle subtraction, because rotations don't commute; unit-tested). A live yaw/pitch/roll readout under the tracker dropdown is the visible proof tracking is alive — by design no parameter control ever moves with the tracker. Built by `tools/headtrack/build-headtrack-plugin.ps1/.sh`, compile-checked on all three OSes in CI, staged by the Windows release build, shipped optional in the installer (`skipifsourcedoesntexist`, like the GPU plugins). The future USB IMU receiver plugs into the same dropdown, ABI and calibration.
- **The USB hardware head tracker is that second source.** A dongle enumerating as a USB CDC-ACM serial port receives 2.4 GHz ESB broadcasts from any number of nRF52840 head units and multiplexes them onto one stream; every tracker it hears becomes its own entry in the same dropdown, keyed **`usb:<id>`** from the head unit's factory-derived hardware ID — stable across power cycles, so the selection survives in the show file. The protocol, firmware and host client library live in a separate repository (`github.com/pob31/headtracker_v1`, GPLv3), pinned here as `ThirdParty/headtracker`; its five host sources and three protocol C files **compile into the app** the way `hidapi` does, rather than shipping as a second runtime-loaded plugin — unlike the OpenCV-bearing webcam plugin, that library is dependency-free C++17, so the plugin split would buy isolation nobody needs.
  - **Set Zero is a body-side tare, not the camera's.** The webcam pre-multiplies by the inverse of the captured attitude, which is right when what you are cancelling is the *camera's* placement relative to the stage — a world-side rotation. An IMU strapped to a headband carries a *body-side* mounting offset, so the tare has to compose on the other side of the product. Pre-multiplying here would be exact only at the capture pose and would conjugate every later rotation into the tilted mounting axes: under a 25° mount roll, a true 30° head turn would read about 28°, with residual roll. The two are not two implementations of one idea, and the shared smoothing path deliberately excludes the tare so the wrong one cannot be reached for.
  - The quaternion→angle conversion is derived rather than guessed. The tracker's frame (X forward, Y left, Z up, Hamilton, body→world) and the renderer's head frame (x right ear, y facing, z up) are the same physical triad relabelled, so they differ by one fixed change of basis `C = Rz(−90°)`, and `R_offset = CᵀR(q)C` reduces to a signed index shuffle. The equivalent statement — negate the source's Z-Y-X yaw and pitch, keep roll — is pinned as a **unit test** rather than used as the implementation, so the derivation stays checkable instead of becoming three sign constants nobody can re-verify.
  - The zero request is **timestamped**: pressing Set Zero while the dongle is unplugged would otherwise fire minutes later against whatever pose the wearer happened to hold, silently rotating the entire scene. The webcam avoids this only because stopping the camera clears its flag, and a dongle that streams before anything is selected has no equivalent stop.
  - The dongle runs **whenever it is present**, not only while a tracker is selected, because its stream is the only thing the tracker list can be built from. Orientation routing is lock-free over an append-only table; anything touching the source list marshals to the message thread first, since creating a source appends to the vector the render worker holds a pointer into. A tracker that goes quiet stays listed as disconnected rather than disappearing, so the selected object survives an unplug and simply resumes — and a persisted `usb:…` chosen while the dongle was absent re-engages when it returns (gated on an atomic null-check and rate-limited, because that tick runs at 200 Hz and the lookup compares by-value `juce::String`s).
  - **No hardware exists yet** — the firmware compiles but has never been flashed. The whole path is therefore exercised against a synthetic capture: point `headtrackUsbReplayFile` (machine-local, alongside `headtrackUsbEnabled` / `headtrackUsbPort` / `headtrackUsbSmoothingHz`) at a file produced by the library's `htgen` and the app replays it instead of opening a port, driving handshake, discovery and per-tracker streaming end to end. Sign validation against a real head, the motion-to-ear latency budget and the filter tuning all wait for silicon; those constants carry `TODO(hardware)` markers. Smoothing defaults an order of magnitude lighter than the webcam's: 1.5 Hz suits landmark jitter and costs ~106 ms of group delay at rest, which on a fused IMU would make the hardware tracker feel *worse* than the webcam it replaces.
  - Two library-level defects were found and fixed upstream in the process. Quaternion normalisation guarded with `n2 < ε`, which is **false for NaN**, so a frame that passed CRC but carried a non-finite float propagated straight through — and the obvious repair to positive logic still let *infinity* past, because an infinite component makes the squared norm infinite, which clears a lower bound and then yields `inf × (1/√inf) = NaN`. Separately, the bench found that with the puck flat and Set Zero pressed, rolling it onto its side read as a yaw/pitch/roll mixture instead of pure roll: the rotation since capture was being expressed in the fusion's world basis, whose horizontal axes are an arbitrary 6DoF yaw origin. Boresight now re-expresses it in the capture-aligned frame, so Set Zero decomposes into the wearer's axes.
- **The reverb finally reaches headphones.** The binaural monitor used to tap only the dry input rings — reverb was simply absent from the mix it previewed. Node returns are now tapped post node-trim into multi-consumer rings (the SPSC node rings cannot be double-read) and rendered as additional sources at their **return positions**, giving depth on headphones. Studio-preview only — any solo mutes the tap, since a node carries a mix of every input feeding it — and balanced by a dedicated `binauralReverbAttenuation` (−40…+12 dB), because the headphone-appropriate wet level differs from what a room needs through speakers.

### Fixed
- **The update checker would never have offered the first stable release to a beta user.** A version segment's beta suffix is parsed into an int with a release encoded as the sentinel `-1`, and the comparison used that sentinel directly — so `1.0.0` versus `1.0.0beta41` compared `-1 > 41`, concluded the release was *older*, and reported "up-to-date". The comment directly above the line stated the intended rule ("a release beats any beta number"), so this was a straightforward inversion rather than a design disagreement. It is broken symmetrically: a release user would also have been offered a beta as an upgrade. Beta-to-beta ordering was always correct, which is why nine months of beta releases never surfaced it — the defect only bites at the boundary this project has not yet crossed. Releases are now ranked above every beta.
  - Worth recording for whoever cuts 1.0.0: the fix has to ship **in a beta**, not in the stable release. Beta41 users run their own copy of the checker, so a fix delivered only in 1.0.0 could not tell them 1.0.0 exists. Landing it here means beta40 users are offered beta41 by the old (correct in that direction) comparison, and every beta41 user then sees the stable release normally.
- **A degenerate face box snapped the listener's head to "straight ahead", and could poison tracking permanently.** The estimator's guard was `if (eyeDist < 1.0f) return;`, which does not catch a NaN eye distance — every comparison with NaN is false — so a degenerate detection sailed past it and emitted NaN angles. Worse, the angle helper returned `void`: a frame it rejected left the angles at their defaults while the caller still stamped the pose valid, so a lost face read as a confidently level, forward-facing head rather than as no tracking. Landmarks are now finite-checked, the distance test is positive-logic, the angles are validated before they are written, and the helper reports whether it succeeded.
  - The app-side source now drops non-finite poses **at the ABI boundary, before the zero capture and the smoothing filters**. The publish choke point would keep them off the render thread either way, but by then the calibration matrix and the 1-Euro state would be latched non-finite and tracking would never come back — the filters carry their history forward forever. So this guard is about *recovery*, not just safety; a second check on the filter output resets the history rather than publishing a bad value.
  - The renderer treats a non-finite attitude as facing the origin whether it came from a tracker or from the manual parameters: the RT stage does not get to trust its sources, and `juce::jlimit` passes NaN straight through, so a corrupt project file reaches the same code. Yaw wrapping also moved from a subtract-until loop to `fmod` — the unwrapped yaw accumulates without bound over a long show, which would grow the loop count on the tracker's callback thread.
- **Enabling binaural with no audio device open crashed the app.** The enable path skipped `prepareToPlay` when `getCurrentAudioDevice()` was null but started the worker anyway, which ran its block loop straight into null output rings (`LockFreeRingBuffer::write` on a null `this` — first field report came with exactly that stack). Fixed at two layers: the enable path now refuses without a device, logs once, and retries every tick so binaural comes up the moment a device runs; and the worker gates on a `prepared` flag, so any future out-of-order enable is silent instead of fatal. The hole predates the HRTF work — the legacy path had it too.
- **Every hardware channel above 128 was unreachable, on every path.** The patch window's diagnostics were the visible symptom — on a large rig the input matrix never lit up for an incoming signal and the output test tone was inaudible — but the same defect silently dropped *audio*. `MainComponent` is a `juce::AudioAppComponent`, so its callback was JUCE's `AudioSourcePlayer`, which holds `float* channels[128]` and stops compacting once those arrays are full. Anything indexing the buffer by hardware channel number therefore bounds-checked those channels away: the input metering, `applyInputPatch`, `applyOutputPatch`, the binaural direct outs and the test signal. Meanwhile the patch matrix offered columns up to `maxHardwarePatchChannels` (512) and marked them available, so the UI invited routing to channels the audio path could not reach — the failure looked like a broken test feature rather than a routing wall.
  - The app now drives **`spatcore::io::DeviceIoCallback`**, registered with `deviceManager.addAudioCallback`, in place of the `AudioAppComponent` player. It has no cap, and its buffer is indexed by **hardware channel** — which every one of those call sites already assumed. Buffer assembly mirrors `AudioSourcePlayer` (alias the device's output storage, pre-fill from the input, scratch rows elsewhere), so for a contiguous channel mask the source sees a byte-identical buffer. **The 15 offline-render baselines match unchanged**, which is the evidence that the DSP algorithms did not move — that harness drives the DSP headers directly and never instantiates a device callback, so the buffer assembly itself is evidenced by running the app on real hardware, not by the baselines. `AudioSourcePlayer`'s gain stage is not reproduced — it is a verified no-op at unity, the only gain `AudioAppComponent` ever set.
  - `attachAudioCallbacksIfNeeded()` no longer calls `setAudioChannels()`. That call re-opened the device to install the player and, in doing so, re-derived the channel counts from the current setup and froze them as `AudioDeviceManager`'s "channels needed" — the mechanism behind the second half of this bug.
  - **Scope caveat — not verified above 128 channels on hardware.** The dev machine's ASIO drivers (Dante Virtual Soundcard, MADIface, DiGiCo) are installed but none opens without its hardware or service, so the >128 path rests on the unit tests plus a 64-channel real-device run. A large rig should confirm metering and a test tone on a channel above 128 before this is relied on in the field. What *was* verified on a real driver: all 64 channels open, the saved state carries explicit channel masks, the buffer is hardware-indexed at full device width, and a tone renders on the highest output.
  - `spatcore-tests` covers the index translation (contiguous / sparse / empty / clamped), the channel-mask policy, and the generator's pitch, protective ramp and seeded reproducibility. It does **not** drive `DeviceIoCallback` — that needs a live `juce::AudioIODevice`, which cannot be faked headlessly without reimplementing a backend.
- **"Enable all channels" did not enable all channels.** `DeviceSettingsPanel::deviceChanged()` and `enableAllChannels()` built full `BigInteger` masks and handed them to `setAudioDeviceSetup()`, but never cleared `useDefaultInputChannels` / `useDefaultOutputChannels`. While either flag is set, `AudioDeviceManager` **discards the caller's mask** and substitutes `range(0, numInputChansNeeded)` — a count frozen by the `setAudioChannels()` call above at whatever the *startup* device had. Selecting a larger interface mid-session therefore reopened it with the old, smaller channel count, and because a mask is only persisted when the flag is clear, `createStateXml()` wrote no `audioDeviceInChans` at all and the next launch started from the same wrong number. The bug was self-perpetuating and left no trace in the saved state.
  - Device open and restore now go through **`spatcore::io::DeviceHost`**, which writes an explicit mask with both flags cleared on every mutation, and replaces the magic `256` that had been scattered across four call sites with the 512-channel policy limit. Verified against a real driver: the saved `DEVICESETUP` XML now carries explicit `audioDeviceInChans` / `audioDeviceOutChans`.
  - `DeviceHost` also scans the device-type list before opening a named device. Without that, `AudioDeviceManager` takes a silent early exit on an un-initialised manager: it opens nothing and returns an **empty** error string. Caught by pointing the real code at a Dante Virtual Soundcard whose service was down — raw JUCE reported "Error connecting to Dante Virtual Soundcard Manager" where the app reported success.
- **The patch matrix advertised channels the device had never opened.** Its "active" counts came from `device->getInputChannelNames().size()` — the channels the interface *lists* — so with a truncated mask the matrix rendered dead columns as fully patchable and testable. They now come from the channels actually opened (`getActiveInputChannels()`), so what the matrix offers is what the audio path can reach.
- **Three things made all of the above invisible to the operator.** A rejected test click returned silently; nothing was listening to the patch tabs' `onStatusMessage`, so even the existing "choose a test signal" message went nowhere; and a Tone was silent until something happened to call `setFrequency()`, because the phase increment defaulted to zero and `prepare()` never set it. A rejected click now names the channel that is not open, on the mouse and keyboard paths both, the status pipeline is wired to the status bar, and `prepare()` recomputes the phase increment — which also fixes the tone coming back at the wrong pitch after a sample-rate change.

### Changed
- Version bumped to 1.0.0beta41 across every generated target: `WFS-DIY.jucer`, the generated `JuceHeader.h`, the vcxproj `JUCE_APP_VERSION`, `resources.rc` (both the string fields and the numeric `FILEVERSION` / `PRODUCTVERSION`), the Linux `Makefile`, and the macOS `Info-App.plist` / `project.pbxproj`. Unlike beta39 and beta40 this was a **Projucer resave** rather than a hand-edit — the Projucer was rebuilt from the pinned JUCE submodule first, which is required after a JUCE bump and is what those two releases' notes describe going wrong when only some of the occurrences land.
- **The binaural section no longer reshapes itself when the mode changes.** A fixed-height region between the mode row and the distance slider holds the listener-angle dial in legacy mode and the HRTF rows (SOFA set, tracking + Set Zero, attitude readout) in the new modes, so Listener Distance, Binaural Level and Binaural Delay sit at identical positions in every mode. The rarely-touched placement parameters (listener X, ear height, head radius, manual orientation, and — in HRTF modes — the angle dial, which the tracker never replaces since it sets *position on the circle*, not attitude) moved into a **Listener Geometry** overlay card behind a head-silhouette glyph button on the mode row. The glyph is a stroked path drawn the way the app's own buttons draw: LnF background first, content against the same 6 px-trimmed rect — `DrawableButton` was unusable because it re-fits the drawable's bounding box, silently discarding any padding baked into the path.
- **Model, HRTF set and tracker are selectable before the rendering is enabled.** The configuration selectors stay enabled while binaural is off (the live-rendering controls still dim), and selecting the webcam starts the camera immediately — so the tracker can be chosen, verified against the attitude readout and zeroed in silence before any audio runs.
- **The Audio Interface window is now stopped-only.** Patching a live rig is how speakers get destroyed, so starting processing still closes the window, and while processing runs it can no longer be reopened — the attempt reports why in the status bar and to the screen reader. Patch edits made while stopped are now pushed to the audio thread when processing starts; previously they took effect only after a device restart or a config reload, so an edit could sit unapplied with nothing to indicate it.
- **The patch matrix moved to `spatcore/ui/patch/`** — `PatchMatrixComponent` was 2,179 lines app-side; it is now shared, and `Source/gui/PatchMatrixComponent.h` plus `PatchMatrixShim.cpp` are a ~180-line shim holding the app's ValueTree schema, colour scheme, localisation table and screen reader. Behaviour is unchanged; the work was cutting the couplings. What was reached through singletons now arrives through `PatchMatrixConfig`: `ColorScheme::get()` (30 sites) as a palette provider, `LOC` as a translate provider, `TTSManager` as three announce callbacks, `WfsLookAndFeel::uiScale` as a scale provider, `WfsColorUtilities` as row-colour and contrasting-text providers. Providers are invoked where the value is used, never snapshotted, so a theme, language or scale change still lands on the next repaint.
  - The **schema shrank rather than travelling**. The matrix used to walk `Inputs/<n>/Channel` for names and `Outputs/Output<n>/Channel/outputArray` for colours — eighteen identifiers of app knowledge. Those two walks are now `channelNameProvider` and `rowColourProvider`, leaving five property names the host supplies (`patchData`, `rows`, `cols`, `activeHardwareChannels`, `binauralOutputChannel`). That is what makes the component usable by an app with a different tree layout.
  - `spatcore-ui` gains its first real translation unit (it previously compiled only its compile-check anchor) and `juce_audio_basics`, which the test-signal generator it points at needs. It does **not** gain `juce_audio_devices` — the patch UI holds a pointer to the generator and never opens a device, so the driver backends stay behind `SPATCORE_IO`.
  - The app-side file is `PatchMatrixShim.cpp`, not `PatchMatrixComponent.cpp`, deliberately: MSBuild writes every object into one directory, so two sources sharing a basename silently overwrite each other's `.obj` and the link fails with unresolved externals from whichever lost.
  - The patch **tabs and the Audio Interface window are deliberately not shared**. They are mostly layout and widget glue, and lifting them would have dragged `LongPressButton`, `WfsSliderBase` (which carries `TTSManager` *and* OSC origin-tagging from `Network/`) and `HelpCardSVG` — 3,199 generated lines of this app's artwork with `ColorScheme` and `LocalizationManager` baked in — into the shared library. XOA builds its own shell against the shared matrix instead; the specification is in that repo at `Documentation/XOA-AUDIO-DEVICE-AND-PATCH-HANDOFF.md` §7.
  - GUI has no bit-exactness gate, so this one is **not** covered by the offline-render baselines: it needs a manual pass (patch, drag, unpatch, test tones, keyboard navigation, signal tint, theme and language switch) before it is trusted.
- **`TestSignalGenerator` moved to `spatcore/io/`** (`Source/DSP/TestSignalGenerator.h` is now a `using`-alias shim, and the `.cpp` is gone). Its 500 ms fade-in is hearing protection, not polish — a rig under test can be pointed at someone's head at full system gain — and is now regression-tested. It gained an opt-in `setDeterministicSeed()` for reproducible renders.
  - **The ramp now applies to every signal type, not just the continuous ones.** Sweep and Dirac used to start at unity behind their own envelopes; a Dirac at amplitude 2.0 into a rig at full gain is precisely the step the ramp exists to prevent, so the exemption was wrong. The transient envelopes now ride on top of the ramp instead of replacing it. Audible change: the first half-second of a Sweep or Dirac test is quiet where it used to be immediate.
  - New **`SpeakerId`** signal type — a declicked pink burst walking every output in turn (0.75 s on, 0.25 s gap), with `getCurrentSpeakerIndex()` so a UI can name the speaker under test. Ported from XOA into the shared generator rather than left forked. This app does not expose it in the test-signal combo yet; the three combo-sync switches handle it explicitly so a future signal type cannot drift in unnoticed.
- **New spatcore layer `io/` and CMake target `spatcore-io`** (`SPATCORE_IO`, default ON): `HardwareIndexMap`, `DeviceIoCallback`, `DeviceHost`, `TestSignalGenerator`. It is a separate target for the same reason `spatcore-ui` is one — it links `juce_audio_devices`, which pulls in the platform driver backends, and `spatcore-audio` must stay linkable where the *host* owns the device (plugins, offline renderers). The sibling apps XOA and Tight-WFS are the reason it is shared rather than app-local; XOA's adoption is documented in that repo at `Documentation/XOA-AUDIO-DEVICE-AND-PATCH-HANDOFF.md`.
- New `audioPatch.messages` strings (`channelNotAvailable`, `stopProcessingFirst`) in all nine locales across both tiers; proofreading checklists regenerated (which also picked up `snapshotOverwriteWarning`, missing since it was added).
- `systemConfig.labels.binauralNoTracking` reads "no tracking" rather than "no face tracked" — camera-specific wording that a hardware tracker makes wrong. Value only, so no code changed.

### Chore/Internal
- **The spatcore unit tests ran nowhere in CI.** spatcore's own CI builds only its minimal-app example, and the tests cannot run there regardless: the standalone project takes JUCE, hidapi, libmysofa, zlib and the SOFA fixture from the *consumer* repository. Head-frame math, ITD/DC, rotation continuity, zero composition, delay smoothing, the SOFA loader and renderer and the new non-finite-attitude regressions were therefore verified by hand and by nothing else — including one that had just been confirmed to fail without its guard. A regression test nothing executes protects nothing. There is now a Linux job (cheapest runner, and the DSP is platform-independent; the fixture makes the SOFA cases actually run rather than compile-and-skip), ccache-backed, locating the built binary rather than hardcoding an artefact path that differs between single- and multi-config generators.
- **The head-tracker plugin check no longer runs on every push.** Installing OpenCV dominated the job — 122 s of a 290 s macOS run, roughly doubling it — and was paid even on pushes that cannot affect the plugin. It moved to its own path-filtered workflow. The filter is sound rather than merely cheap: the plugin's compile inputs are a closed set (its own sources plus the C ABI header), so nothing in the app can break it, and a spatcore bump lands as a change to the gitlink, which is in the filter, so an ABI edit still triggers all three OSes. The release workflow, which builds the plugin for real, is untouched.
- `cmake --build --parallel` with no count is unbounded `make -j` under the Makefiles generator; the static-OpenCV compile then exhausted the 16 GB Linux release runner and the package step was killed. Capped at the core count.
- `THIRD_PARTY_NOTICES.md` gains `ThirdParty/headtracker` (GPLv3) — its host client library compiles into the app, and every other vendored dependency is listed.

## v1.0.0beta40 — 2026-08-01

### Changed
- Version bumped to 1.0.0beta40 across every generated target: `WFS-DIY.jucer`, the generated `JuceHeader.h`, the vcxproj `JUCE_APP_VERSION`, `resources.rc` (both the string fields and the numeric `FILEVERSION` / `PRODUCTVERSION`), the Linux `Makefile`, and the macOS `Info-App.plist` / `project.pbxproj`. Hand-edited rather than resaved, since this machine has no Projucer binary — the beta39 notes record what happens when only some of those land, so all sixteen occurrences were changed together and verified with a residual grep.
- **The MCP server now negotiates its protocol revision instead of hard-coding one.** It advertised `2024-11-05` unconditionally and never read the client's requested version — a revision that predates the Streamable HTTP transport it actually speaks. It now accepts `2025-06-18` (the new default), `2025-03-26` and `2024-11-05`, echoing back whatever the client asked for when it can honour it and offering its latest otherwise. All three are handled identically, because this server has no sessions, no SSE and no server-initiated requests, so nothing is kept per connection. Clients on the old revision keep working unchanged.
  - The `MCP-Protocol-Version` request header, which clients have been required to send since `2025-06-18`, is now read and validated: an unsupported value is rejected at the transport with **HTTP 400** before the dispatcher sees it, and an absent header falls back to `2025-03-26` as the spec prescribes. It was also added to `Access-Control-Allow-Headers`, without which a browser client would fail preflight.
  - The handler signature changed from `(body, clientIP, clientPort)` to `(body, RequestContext)` so a future transport-level input (a session id, an auth principal) doesn't churn it a third time.
- **`tools/list` shrank from ~240 KB to ~34 KB** — about 60k tokens of model context reclaimed on every connection. The ~393 auto-generated per-parameter tools were all being advertised; tier-1 and tier-2 ones are now **registered but unlisted**. They remain fully callable by name through `tools/call`, and `mcp_describe_parameters` reports each parameter's owning `tool_name`, so nothing became unreachable. The 8 **tier-3** generated tools stay listed deliberately: `wfs_set_parameter` refuses tier-3 writes by design, so hiding them would leave the most destructive operations discoverable only by guesswork. 35 tools are now visible. The policy is one predicate (`shouldListGeneratedTool`) — returning `true` unconditionally restores the old catalog.
- **`wfs_set_parameter` and `wfs_set_parameter_batch` now validate against the parameter registry.** They previously range-checked only against `OSCParameterBounds`, a smaller hand-maintained table that passes anything it doesn't list, and never checked enum membership at all — so `stageShape = 47` or an out-of-range position went through the escape hatch even though the parameter's own generated tool would have refused it. That gap mattered little while every parameter also had a listed tool; with the catalog curated it would have been the primary write path. Registry min/max and enum membership are now enforced first, with `OSCParameterBounds` retained as a second gate for parameters the registry doesn't describe.
- **`mcp_describe_parameters` no longer dumps the whole registry by default.** An unfiltered call returned all 330 records (~150 KB); it now returns a compact map of the 62 parameter groups plus a hint to re-call with a filter. Filtered calls default to a `summary` mode carrying just what a write needs (variable, type, scope, tier, group, unit, min/max, enum) and cap at `limit` (default 50, max 200); `mode="full"` restores descriptions, OSC paths, synonyms and domains — roughly 3.5× larger.
- **`mcp_get_ai_change_history` now returns compact records by default.** It defaulted to full records including `arguments` and before/after state for up to 100 entries, which is far more than a "what did I just do" scan needs. Pass `compact=false` for the full form. Both the schema default and the runtime default were changed — the schema value alone is only a hint to the client.
- The connect-time `instructions` blob went from ~1,750 to ~1,100 characters. The scope/domain enumerations it inlined were already in `mcp_describe_parameters`' own schema, and the tool catalog it recited now lives in a resource.
- The per-tool `confirm` token description in generated schemas was cut from ~320 characters to one line. It is duplicated verbatim into all 36 tier-2/3 schemas, so the wording costs 36× in the manifest; the full handshake rules live in the instructions and the new tool-catalog resource.

### Added
- **`wfs_nudge_parameter`** — a generic relative-adjustment tool (tier 1). Absolute writes always had a generic escape hatch; relative moves did not, so with the 63 generated nudge tools now unlisted, "a bit louder" would have had no discoverable tool. It resolves the parameter through the registry and delegates to the same dispatcher the generated nudges use, inheriting clamping and change-record capture. Numeric, non-EQ, tier-1 parameters only — enums, EQ bands and confirm-gated parameters are refused with a pointer to `wfs_set_parameter`, so a nudge can't be used to walk a gated parameter one step at a time.
- **`wfs://knowledge/tool_catalog`** resource — the tool surface grouped by intent, the scope/domain vocabulary, the tier rules, and an explanation of why the per-parameter tools are unlisted but callable.

### Fixed
- **A failed MCP port bind is no longer reported as success.** `MCPTransport::start` set `running = true` and returned `true` unconditionally, so if port 7400 was already taken (a second WFS-DIY instance, most likely) the Network tab showed a listening server that no client could ever reach. The port is now probed before the server thread is spawned, and on failure `start` logs, leaves `isRunning()` false and returns false, which `MainComponent` logs. It is a pre-bind probe rather than a confirmation from the server thread on purpose: SimpleWeb reports bind errors only via a listener callback on its own thread, and taking that route previously caused a crash at app teardown.
- Silenced the last compiler warning in the app target (`C4459` at `WFSValueTreeState.cpp:1385`): `getNumReverbChannels`'s local `int count` shadowed `WFSParameterIDs::count`, the `juce::Identifier` for the `count` ValueTree property, which the file pulls into scope with a file-level `using namespace`. Renamed to `reverbCount` — in a file where `count` is a property name, a local integer by the same name reads as the wrong thing regardless of the warning. Both configurations now rebuild fully clean.
- **`session_save` now leaves an entry in the AI change history.** Overwriting the operator's project files is among the most consequential things the AI can do and was the one such action that left no trace. The record is flagged non-undoable — a disk write can't be reversed — so undo steps over it to reach the most recent reversible change, and it no longer discards redo history. `mcp_undo_last_ai_change` restores any records it skipped on every exit path, including the staleness and failure paths.

## v1.0.0beta39 — 2026-07-26

### Changed
- **New inputs now default to 1.5 m height instead of 0 m** (`inputPositionZDefault`). Zero put every new source on the floor, which is neither where a performer nor a typical spot source actually is, so the height had to be dialled in by hand on every channel of every new session. 1.5 m is roughly a standing head. The value is absolute rather than origin-relative — the same convention as `ReverbNodePlacement::kDefaultHeight`, and the reason `getDefaultInputPosition` ignores `originH` while it does subtract `originW`/`originD` from X/Y. Existing sessions are unaffected: they store explicit positions, and this only feeds the from-scratch creation path and the engine-owned redistribute-on-count-change path.
- **Input Height Factor now defaults to 100% instead of 0%** (`inputHeightFactorDefault`). At 0% the Z difference was scaled out of the distance calculation entirely, so a source's height had no effect on what was rendered — which, combined with the old 0 m default, meant height was doubly inert out of the box. 100% takes elevation fully into account. Together with the change above, a new session now renders source height meaningfully by default rather than after two deliberate edits. The Set All Inputs window's dial and readout derive their initial value from the constant rather than the hardcoded `0` they carried, so the three stay in step.
- **The default window size is now clamped to 16:9 on ultrawide displays.** The size was 90% of the screen in *both* axes, so a 32:9 monitor opened the app as a ~3.5:1 letterbox strip — a shape the tab layouts were never designed for, and one that puts a screen-width of mouse travel between controls that belong together. Height still drives off 90% of the screen; width is now additionally capped at `height × 16/9`. Only displays wider than 16:9 are affected — on 16:9 and 16:10 the cap never binds and the default size is unchanged — and the window remains freely resizable, so the full width is still one drag away.
- **CPU SDN reverb is now node-parallel** (was strictly single-threaded). The per-sample lockstep is replaced by a chunked node-parallel sweep: within a window of C samples where every *effective* inter-node delay exceeds C, no node can read a delay-line cell another node writes in that window, so the nodes are independent across the whole window rather than only per sample. C is derived per block from the actual geometry — `min over paths of min(D, MAX_DELAY − D)`, using the shorter tap while a path crossfades — and collapses to 1 (reproducing the old lockstep exactly) for degenerate geometry. **Bit-exact**: all 15 CPU goldens pass unchanged, and hashes are identical across 0/3/7/15 workers. Measured at 32 nodes / 48 kHz / 256-sample blocks: **0.935 → 0.460 ms per block (~2×)** on 7 workers, against a 5.33 ms budget. `SDNAlgorithm::setParallelFor` was an empty override, so SDN had been silently ignoring the worker pool the engine already handed it — no engine change was needed to switch it on.
  - Two aliasing hazards the naive form misses are handled explicitly and documented in `chunkSamplesForBlock()`: the crossfade **dual-tap** (both old and new delays are live for ~10 ms after any geometry or `sdnScale` change) and **ring wraparound** (a read at `(base+s−D) mod 8192` aliases a write at `base+s'` once D approaches the 8191 clamp, ~14.3 m at `sdnScale` 4). The old lockstep was immune to the second by program order; a parallel sweep is not.
  - Note this shape was previously removed as buggy (`c3e7ae2`) because sub-block delays made it racy — it returns here with the correct bound rather than an assumption.
- **GPU SDN reverb is now node-parallel on CUDA, and usable at 32 nodes** (it previously was not, on any card). The new `sdn_process_nodes` kernel launches `grid = numNodes, block = 32` — one block per node, so the network finally spreads across SMs instead of occupying a single one. Only the memory traffic is parallelised: the N−1 gather loads and the N−1 scatter read-modify-writes, one path per thread. The accumulations that fix the result (the incoming sum and the Householder output sum) keep their exact path order on a single thread, as does everything recursive across samples (diffusers, tone, DC blocker). Two intra-block barriers per sample.
  - The incoming vector also moved from a per-thread `float[32]` into **shared memory**. A runtime-bounded loop indexes it, so it could never live in registers — the compiler was spilling it to local (global-backed) memory at a cost of N−1 stores and 2·(N−1) loads per node per sample, on top of the gather itself. That spill, not the barrier alone, was a large part of the cost.
  - Measured at 32 nodes / 48 kHz / 256-sample blocks (5.33 ms budget), median/max launch: **RTX 5070 4.52/4.84 → 0.319/0.421 ms (14.2×)**, **Tesla T4 7.01/7.18 → 0.426/0.565 ms (16.4×)**. The T4 goes from 131% of budget to 8%, so GPU SDN at 32 nodes stops being the thing that destabilised the direct WFS path — and on the T4 it is now cheaper than the CPU path while leaving the CPU free.
  - **Bit-exact**: all 15 GPU goldens unchanged on both sm_120 and sm_75, including the `moving` scenario that exercises the crossfade dual-tap. Unchanged hashes are the proof, not a re-baseline.
  - On the GPU a chunk boundary must be a **kernel-launch** boundary (the grid-wide barrier), since `__syncthreads()` only orders one block. The host therefore picks the mapping per block, and the original lockstep kernel is **retained** and selected automatically whenever the geometry is too tight for a parallel window — including before any geometry has arrived, where the delays are still 1. `WFS_SDN_TRACE=1` logs which mapping is live; `WFS_SDN_NODE_PARALLEL=0` forces the lockstep.
  - `CudaSdnBackend::prepare()` now runs a **warmup launch through both kernels** and then wipes the state back to pristine, so the first audible block is bit-identical to a prepare() that never warmed up. Both are needed, not just one: a session starts pre-geometry with every delay at 1, so it opens on the lockstep and only switches to the node-parallel kernel once real geometry arrives — which would otherwise pay a *second* first-launch stall mid-session, with audio already running. **Field-confirmed 2026-07-25**: after the reshape the T4 SDN pump dropped sharply and was stable, with the only remaining xruns at initialisation — which is what this removes.
  - **All three vendors now carry the reshape.** CUDA landed first, the HIP twin followed (`c12f3b6`, with the `WFS_SDN_TRACE` mapping log in `3da516a`), and the Metal twin after that (`a2f1ae4` — `numNodes` threadgroups × 32 lanes). All three are ancestors of the pinned spatcore `d1e6f66`, so this release ships node-parallel SDN on NVIDIA, AMD and Apple alike, each retaining its `grid = 1` lockstep for geometries too tight for a parallel window and each honouring `WFS_SDN_NODE_PARALLEL=0` / `WFS_SDN_TRACE=1`. Measured per vendor at 8 nodes: Windows × CUDA 2.1×, Windows × HIP 2.2×, Linux × HIP 2.4× on launch time, with the SDN peak identical across mappings (0.0633 on both vendors) — timing moves, arithmetic does not.
- The `Reverb GPU pump:` log line now records **which GPU the reverb backend is bound to**. The reverb and the direct-sound path can sit on different devices, so without it a reverb overrun could not be attributed between GPU co-tenancy and host contention — precisely the ambiguity that blocked the 2026-07-25 SDN investigation.
- Version bumped to 1.0.0beta39 everywhere. The earlier bump reached `WFS-DIY.jucer` and the generated `JuceHeader.h` / `resources.rc` string fields only; a Projucer resave has now re-synced the rest, so the **vcxproj `JUCE_APP_VERSION`**, the `resources.rc` numeric `FILEVERSION` / `PRODUCTVERSION`, the Linux `Makefile` and the macOS `Info-App.plist` / `project.pbxproj` all read beta39 too. Until this resave a Windows build compiled `JUCE_APP_VERSION=1.0.0beta38` and stamped a beta38 binary version resource while the About box read beta39 — worth knowing when reading anything built before it.

### Added
- **Position ownership rule** — automatic placement now runs until the user takes over, and never again afterwards. A single persisted, one-way latch (`positionsUserOwned`, on the Stage section, so it travels inside the session file) answers "may the engine still move channel positions?":
  - **Engine-owned** (fresh session, nothing touched): changing the channel counts, or the stage size/shape/origin, silently re-runs the **initial** placement for inputs *and* reverb nodes — both layouts depend on the totals and the stage, so channels created under an earlier count otherwise sit on the wrong grid/arc. Origin changes keep using the delta-shift, which for engine-placed nodes *is* the initial placement re-expressed in the new coordinates, and is the only correct move for outputs (physical speakers must keep their world position).
  - **User-owned** (the Map tab has been opened, or any input/output/reverb position edited): nothing repositions automatically. The explicit scale / fit-to-stage buttons take over, exactly as before.
  - The latch is set inside the parameter setters on position IDs only, so every user-facing path trips it — UI tabs, Map drags, OSC, MCP — while the engine's own layout helpers write via `setProperty` and bypass it. It is deliberately **not undoable**: Ctrl+Z must not re-arm auto-placement. A stage **shape** switch now counts as a placement event too (the layout is shape-dependent: grid bounds, semi-ellipse vs ring), which it previously did not.
  - Replaces the ephemeral visited-flags, which had both failure modes: they **forgot across restarts** (reloading a positioned show re-armed auto-placement on it), and they **false-tripped on a mere Inputs-tab visit** — looking is not positioning. Session files predating the property load engine-owned, matching the previous load behaviour.
- **Default reverb node placement** (`Source/Helpers/ReverbNodePlacement.h`). Reverb nodes previously defaulted to a straight line along X at 1 m spacing with Z = 0 — collinear, on the floor, and mirror-symmetrical about the centre. That is also where the degenerate SDN geometry came from: nodes a metre apart give inter-node delays of ~140 samples, well under the 256-sample internal block, so the node-parallel sweep collapsed to its per-sample lockstep window on a freshly created session. The default is now a **semi-ellipse** (box stages) or a **full ring** (cylinder/dome) at **1.5× the stage extent**, at a **2 m working height**.
  - Symmetry is broken by a jitter of **5% of the stage dimension per axis**. The jitter is **deterministic** (a hash of node index and axis), not `rand()` or a time seed: reverb positions feed the DSP — feed angular attenuation and the perceived return position — so a layout that differed run to run would make the same session render differently and would put nondeterminism into a golden-checked path. A hash is equally asymmetric for this purpose and is reproducible.
  - **De-crowding is on Z only.** Height is the perceptually cheapest axis to move a reverb node, so a user who stacks nodes gets a result that stays close to transparent while the inter-node distance — which is 3-D — recovers the margin the parallel sweep wants. The minimum spacing is derived rather than chosen: **2 m is one 256-sample block at 48 kHz** (256/48000×343 = 1.83 m), rounded up.
  - The height band is clamped to **0.5–8 m**, and that bound is load-bearing: 32 nodes on a small stage cannot all be 2 m apart on the arc, and an unbounded relaxation answers that by flinging nodes to absurd heights. Inside the band the pass does what it can and stops. Partial separation still helps — the chunk bound is recomputed per block from the real geometry, so it takes whatever margin exists, and the lockstep stays correct when there is none.
  - Axis note: X and Y are the floor plan (what the Map tab edits), **Z is height**. The old default's `Y = 2.0` was 2 m of *depth*; the nodes sat at Z = 0.
  - **Scope**: landed as creation-path-only and was then completed within this same release, so the caveat no longer applies. The ownership rule and both re-placement hooks are wired: a channel-count change re-runs placement at `WFSValueTreeState.cpp:1438` and `:1564`, and a stage size/shape/origin change at `SystemConfigTab.h:3373` and `:3394`, each guarded by `! arePositionsUserOwned()`. See *Position ownership rule* above for the latch that switches it off for good once the user takes over.
- **`offline-render --reverb-workers N`** — drives the CPU reverb paths' `AudioParallelFor` pool at a chosen width (default 0 = the sequential baseline the goldens are recorded against). Added to measure how the reverb algorithms scale with worker count and to verify their worker-count invariance; it is what disproved the 7-worker-cap hypothesis below.
- **CUDA graph submission for the GPU WFS gather path** (opt-in, `WFS_GPU_GRAPHS=1` read at engine start): the constant per-block core (input upload → both kernels → output download) is captured once into a CUDA graph at `prepare()` and replayed with a single `cuGraphLaunch` per block; the upload-diet/ping-pong matrix logic stays outside the graph, and the instantiated graph is pre-uploaded so the first block pays no lazy-init stall. **Bit-exact** (gather goldens hash identically with graphs on/off, verified on sm_120 and sm_75; kernel sources untouched — `kernel_hashes.py` clean). Measured at 96 kHz / 64-sample blocks, 64×128: on a compute-mode (MCDM) Tesla T4 this collapses the per-call submission stall tail — depth-1 underruns 82 → 5 per 30 s, p999 2.2 → ~1.0 ms; on the WDDM display RTX 5070 it is neutral (+~30 µs median), so the default stays off. Legacy path fully retained (the toggle doubles as the A/B switch); HIP twin port is a planned follow-up now the pattern is proven on NVIDIA; Metal needs nothing (already single-command-buffer submission).
- **`tools/validation/pipeline-bench`** — real-time latency/underrun harness. Unlike `offline-render` (synchronous, bypasses the async pipeline), it exercises the REAL `GpuAsyncPipelineT` — pump thread, SPSC rings, depth cushion, underrun accounting — driven by a metronomic simulated audio callback (high-resolution waitable timer + short spin to absolute deadlines, MMCSS-elevated). Reports per-depth underruns (pump-failure aware), backend-time distributions (min/med/p99/p999/max vs block budget), callback wake jitter, and a timestamped ≥1 ms spike log; `--depth-sweep 1..8`, `--json` output. Builds with `REVERB_DIAGNOSTICS=1`.
- **`Documentation/Windows_GPU_Latency_Tuning.md`** — measured runbook for the RTX 5070 + Tesla T4 rig: full depth-sweep tables (gather/scatter × both GPUs × legacy/graphs), per-device recommendations (**depth 3-4 is the safe operating point on either card**; 5070 graphs off; T4 graphs on **plus pinned clocks**; scatter and SDN reverb stay off the T4, FDN reverb is a good fit for it), a field-validated known-good split (WFS gather on the 5070 at depth 2 + 32-node FDN on the T4), clock-pinning / HAGS / MPO tuning steps, and the evidence-ranked optimization roadmap (OB graph path, HIP port, kernel occupancy split, prepare-time warmup launch).
- **Field finding — GPU SDN reverb does not scale past low node counts, on any card.** At 32 nodes the SDN reverb pump peaked at **7.5-9.4 ms against its 5.33 ms budget** (~25× the FDN pump's 0.35 ms at the same node count) and, while it ran, the direct WFS pump collapsed from ~0.2 ms to ~5 ms peaks with 2799 underruns in ~6 s; switching back to FDN restored normal operation instantly. Confirmed on the RTX 5070 as well as the T4 — this is the `sdn_process` `grid = 1` shape (one SM on any GPU, plus a per-sample `__syncthreads()` serial chain), so no GPU upgrade fixes it. The runbook now directs high-node-count SDN to the **CPU** SDN path (which spreads nodes across the `AudioParallelFor` pool) and adds a multi-block SDN kernel redesign to the roadmap, alongside a request to log the reverb backend's bound device (its absence made the episode impossible to attribute between GPU co-tenancy and host contention).
- **Field finding — 32-node SDN runs acceptably on the CPU path** (holds "most of the time" on a 9950X, with occasional dropped-reverb-block warnings), confirming the GPU→CPU redirect above. Measured follow-up **rejected** the initial hypothesis that `ReverbEngine.h`'s 7-worker pool cap was the constraint: `ReverbSDNAlgorithm::setParallelFor` is an empty override (SDN runs a synchronous node-lockstep by design — that is what makes it bit-exact with the GPU backend), so SDN never uses the pool and shows *zero* scaling from 0 to 23 workers; FDN scales well but saturates almost exactly at 7 (156 → 149 ms from 7 to 23 workers), so the existing cap is well chosen. **32-node SDN uses ~1.05 ms of its 5.33 ms budget single-threaded (~20%)**, so the residual dropped-reverb-block warnings are jitter, not throughput — CPU idle/power-state tuning is the fix and no code change would help. Also measured: at 32 nodes the CPU beats the GPU for both algorithms (SDN 1.05 ms CPU vs 7.5-9.4 ms GPU peak; FDN 0.20 ms vs 0.35 ms), so GPU reverb at this node count buys offload rather than speed. Worker-count hash invariance verified for both algorithms across 0/3/7/15/23 workers. The runbook also gains a CPU-side tuning section: AMD BIOS *Power Supply Idle Control → Typical Current Idle* + *Global C-state Control → Disabled* (the exact analogue of the GPU P-state finding), Windows minimum processor state 100%, and a note that CCD placement is entirely unmanaged (no affinity pinning exists anywhere in the app).
- **Measured 2x2 — clock pinning and CUDA graphs are redundant, not additive.** T4 gather, post-warmup underruns summed over depths 1-6 (30 s each): free clocks + legacy submission **211**, free + graphs **30**, pinned + legacy **28**, pinned + graphs **25**. Either intervention alone delivers ~7x; both together add almost nothing, so they attack substantially the same stall population (collapsing five submissions per block into one also removes most of the idle→busy transitions that invite power-state churn). Pinned + legacy was the only cell to reach **zero** underruns (depths 5-6). Medians move barely at all (0.174-0.201 ms across every cell) — all of it acts on the tail. Practical consequence: **pin the clocks and `WFS_GPU_GRAPHS` becomes optional on the T4.** Documented with explicit caveats: only the pinned pair is a strict back-to-back A/B, and the mechanism behind the field "max power" setting is unconfirmed (idle `nvidia-smi` read P0/1590 MHz both before and after it).
- **Measured — CPU affinity/CCD placement is not a first-order concern for this workload.** FDN 7-worker pool over 32 nodes under process affinity masks: all 32 logical CPUs 159.6 ms, one CCD 158.2 ms (within noise), one thread per physical core 153.2 ms (~4%, i.e. SMT-sibling contention, not CCD locality). At 0.20 ms of a 5.33 ms budget none of it is operationally relevant. The runbook additionally records why the thermal/boost-vs-cache-locality trade-off does not bind here (~20% duty cycle never saturates a core, so core rotation buys no boost headroom) and warns that pinning to a non-CPPC-preferred core set can *cost* a boost bin.
- **Field finding — GPU clock pinning is the highest-value knob, especially on compute cards.** Real-time audio at 96k/64 is a ~28% duty cycle, so the GPU goes idle thousands of times a second and default power management churns P-states, paying clock-ramp latency on the next block. Forcing the Tesla T4 to maximum power / locked clocks dropped its pump time considerably — to roughly RTX 5070-comparable — which no code change had achieved. This is idle-driven P-state management, **not** thermal throttling. It is not free, though: pinned clocks hold pinned voltage, and the T4 then draws 38.8 W of 70 W at ~11% utilisation (62 °C with its blower at 95%) — the runbook documents raising the clock *floor* (`-lgc 1200,1590`) as a lower-heat alternative to pinning at the ceiling. The runbook's depth-sweep tables were recorded with free clocks and therefore understate the T4; they are now labelled as the unmanaged baseline. Correspondingly the T4's stall tail is attributed to *both* P-state oscillation and MCDM per-call submission overhead (which the graph work addresses), with the caveat that the two were measured against the same symptom at different times, so their relative weight is not cleanly separated.

### Fixed
- The staged `wfs_cuda.dll` in the Windows build output was **stale** (built 2026-07-06, predating the FR diffusion Max-prototype port and the SDN N-invariant output-gain fix) — the app loads whatever plugin DLL is present, so those two DSP changes were silently absent from GPU processing on this machine. Rebuilt from current sources; per-device GPU goldens re-recorded (`baselines/win-rig-5070-gpu.json`, `win-rig-t4-gpu.json`). The runbook now prescribes rebuilding the plugin after pulling GPU-touching commits.

- **Warmup launch in the CUDA OutputBuffer (scatter) backend's `prepare()`**: the first post-prepare `processBlock` paid a measured 25-85 ms lazy-init stall (deferred driver/allocation commit), surfacing as an underrun burst right after every engine (re)start. `prepare()` now runs one silent block on the setup thread, then restores pristine first-launch state (`reset()` + the `frBasePrev` bootstrap) so the first audible block is bit-identical to a fresh prepare — verified against the GPU goldens on both devices. Re-measured at depth 4: RTX 5070 scatter fully clean (0 underruns, no block-0 spike); Tesla T4 scatter 0 post-warmup underruns (was 226 per 30 s), with a residual ~8 ms first block (was ~83 ms) costing ~10 underruns in the first ~10 ms of audio.

- **The level meter window's GPU pipeline strip only appeared when the DIRECT path was on a GPU.** `updateGpuPipelineStats()` early-returned unless the main algorithm was `NativeGpuWfs`/`NativeGpuOutputBuffer`, so GPU reverb with WFS on the CPU showed no GPU telemetry at all — despite the reverb pump being exactly what that configuration needs to watch, and despite reverb-on-a-second-card being a setup the tuning runbook recommends. The two backends are selected independently, so the reverb pump is now sampled unconditionally and only the direct-pump sampling stays gated. Two distinct questions are now asked separately: `isGpuStripRelevant()` (anything on a GPU → show the strip) and `isGpuAlgorithmCurrent()` (direct path on a GPU → the per-channel CPU thread bars are meaningless). Conflating them would also have wrongly *hidden* the per-channel bars as soon as GPU reverb came on; they are now kept whenever the direct path is on the CPU. Stats still clear when nothing is on a GPU, so no stale numbers.
- **The GPU strip shifted the level meters.** It occupied its own row carved above the buttons, while `paint()` draws the section separator at a fixed `getHeight()/2` — so the strip appearing pushed the output meters up over the line. It now shares the controls row to the right of the buttons and carves nothing, which removes the coupling entirely. In the narrower row the status text yields to the bars rather than squeezing them: it appears only once the four cells have their minimum width.
- **`HipSdnBackend`'s host-side params struct was left behind by the CUDA SDN reshape.** HIP compiles `CudaSdnKernels.h` **verbatim**, so the two new fields (`sampleOffset`, `chunkSamples`) were not a build error but a silent struct-layout mismatch — the kernel would have read its sample count off the end of the host struct. Fixed, and the full node-parallel mapping ported alongside it (both kernel handles, per-block selection, chunked launch loop, warmup, `WFS_SDN_NODE_PARALLEL`). **Since validated on real AMD hardware**, so this is no longer compile-verified only: 7/7 on a Radeon 780M (gfx1103) under ROCm 7.1 on Windows and under ROCm 7.1.1 on Linux, with the SDN peak identical across both mappings at 0.0633 — matching CUDA exactly — and launch time improving 2.2× on Windows, 2.4× on Linux. The retuning concern was well founded but did not bite: `block = 32` is one warp on NVIDIA, half a wavefront on GCN/CDNA and a full one on RDNA, yet the shape held on gfx1103 with no adjustment.
- **`build-gpu-plugins.ps1` skipped the HIP plugin on a machine that had the SDK installed.** Detection gated on `Get-Command hipcc`, i.e. on hipcc being on `PATH`, but the Windows HIP SDK installer sets `HIP_PATH` without adding its `bin\` — so the script reported "hipcc not found". Detection now resolves the SDK by root (`HIP_PATH`, then hipcc's own location, then the newest `C:\Program Files\AMD\ROCm\*`) and logs which root it picked.

- **The "CPU SDN is bit-for-bit identical to the GPU" contract is FALSE**, and had never been machine-checked — it was asserted in comments and in `core-boundary-proposal-audio.md`, and was the stated reason the CPU SDN ran a synchronous per-sample lockstep. Measured for the first time (same scenario, identical arguments, CPU `reverb-sdn` vs CUDA `gpu-reverb-sdn`): **94% of samples differ**, max abs diff **2.8×10⁻⁷** (**−123 dBFS** relative to peak), RMS **5.7×10⁻⁸**. That is float32 epsilon accumulated through a recursive network, so the algorithms do agree — their floating-point *association* does not, and no lockstep can fix that: NVRTC contracts to FMA and per-architecture codegen differs, which is why **sm_120 and sm_75 do not match each other either** and why the GPU goldens have always been recorded per-device. The real contract is **numerically equivalent to within float32 rounding**, not bit-identical; the docs now say so. Note this also means the lockstep was never buying the parity it was justified by — the node-parallel sweep gives up nothing that existed.
- **Ctrl-mirroring reverb nodes on the Map tab used the wrong axis and could merge a pair.** At all three sites (mouse drag, touch drag, keyboard nudge) the partner was written as `−x`, which reflects about x = 0 — but stored positions are origin-relative and the origin need not be the stage centre, so a non-zero `originWidth` threw the partner off to one side. Worse, near the axis the pair collapsed onto the same point, which for SDN means an inter-node delay of a few samples and a chunk window of 1. The axis is now the stage centre (`−originWidth`), and the offset is held to half the minimum spacing so a pair can approach the centre line without meeting. The dragged node is clamped as well as its partner — clamping one alone merely lets the other converge on it.
- **`ReverbAutoLayoutTool`'s generators had no minimum-spacing guard**: they place by angle, so a high node count on a small radius crowds nodes arbitrarily close. `applyLayout` now runs the same de-crowding pass as the default placement, on the same axis (separate in Z, leave the operator-visible plan untouched), reusing `ReverbNodePlacement` rather than open-coding a second rule.

### Chore/Internal
- Architecture-doc drift fixed in both mirrored copies of `audio-engine-map.md` and in `CudaWfsBackend.h`: the end-of-block wait is a blocking-sync event (`cudaEventSynchronize`, yields — no spin), not `cudaStreamSynchronize`.

## v1.0.0beta38 — 2026-07-23

### Fixed
- Remote visualisation: **loading a session left the tablet's Visualisation tab empty** ("Waiting for data…") until the next selection change — the reload path re-dumped state to remotes but never sent the visualisation config/selection/rows (the send had been hooked into the channel-count-change handler instead of the config-reload handler, so it only fired when counts were edited in System Config). Session load now mirrors the full visualisation state. This was the root cause of the "works on a fresh session, dead on a reloaded one" reports.
- Remote visualisation hardening against packet loss: the config (channel counts + output array assignments) was a one-shot connect-time send at the tail of the ~70-bundle dump burst — the worst moment on congested Wi-Fi or tablets whose OS caps the UDP receive buffer. It now repeats with every visualisation update (rides the existing ≤10 Hz throttle) and is embedded in the state dump, so `/remote/requestResync` re-delivers it too; the dump copy reads the channel counts from the actual channel trees, not the Config/IO properties, which can drift in sessions saved by older versions. No protocol change; repeated identical config is a no-op on the tablet.

## v1.0.0beta37 — 2026-07-23

### Fixed
- Remote visualisation: selecting the reference input of a **First Assigned** (or Shared Position / tracked-reference) cluster on the map now mirrors all cluster members to the tablet's Visualisation tab, matching barycenter-selection behaviour — previously only the reference channel itself was shown. The single-input map selection is expanded to the member list (with its cluster id) using the same reference-handle resolution the map's drag logic uses.
- Companion fixes on the tablet side (WFS Control 1.0-beta_9, no protocol change): a **single** input selected on the desktop map is now followed by the Visualisation tab (previously only multi-selections switched the display), the follow-mode header shows the channel actually displayed, and the tab moved next to Input Parameters (Map | Lock | View | Input Parameters | [XY Pad] | Visualisation | Clusters | Array Adjust | Settings).

## v1.0.0beta36 — 2026-07-23

### Added
- **Remote protocol v3 — bargraph on the tablet**: the Inputs → Visualisation bargraph (per-speaker delays and levels) is now mirrored to the Android remote (WFS Control 1.0-beta_9), where a new Visualisation tab shows it full-screen — sized for the tablet that already sits by the console. Designed for training: new users can watch the levels and delays react as they move sources in the app.
  - The tab **follows the app's selected channel** — InputsTab selection, the Map tab's temporary multi-selection, and cluster selection are all mirrored (`/remote/vis/selection`). With several channels selected, the tablet shows one metric (all delays or all levels, chosen on the tablet) across the selection.
  - A tablet-side **pin** (`/remote/vis/pin`) locks the display to one channel; it is view-only and never moves the app's selection. Pins are per-tablet and restored automatically on reconnect.
  - Rows (`/remote/vis/delays` + `/remote/vis/levels`, one bundle per channel) are sent on matrix recalculation, throttled to ≤10 Hz with a guaranteed trailing send, and flow even when the app window is minimized. Levels travel as display-ready dB so the tablet's labels match the desktop bargraph exactly. Value labels are tinted by each output's array assignment (`/remote/vis/outputArrays`). HF damping stays desktop-only.
  - Backwards compatible: a v2 tablet ignores the new messages (amber mismatch banner as usual); the new tab on a v3 tablet shows an "update the server" hint against an older app.
- Snapshots: storing a snapshot or scope template under an existing name now warns before overwriting.

### Fixed
- Sampler: samples referenced by absolute path load again, and every silently-gated trigger is now logged so misfiring pads can be diagnosed.
- Help: the Overview "?" aligns with the Diagnostics "?"; the attenuation-curve digit markers are centred on each profile's dip.

### Chore/Internal
- Regenerated the 9-language translation-proofreading checklists (663 → 687 keys).
- `remote_tablet_mock.py` extended to assert the v3 visualisation contract (config/selection/rows after handshake, pin round-trip without a channel dump, ≤10 Hz row rate during a drag).

## v1.0.0beta35 — 2026-07-21

### Added
- Live Source Tamer help card now shows the two attenuation figures (the four attenuation profiles; the zone of influence around the source) in a compact side-by-side layout. The drawings carry numbered markers only; the legends are drawn next to each figure and localized in all 9 languages (source SVGs under `Documentation/svg/`).

### Changed
- **Upgraded JUCE 8.0.14 → 9.0.0** (released the same day):
  - **Linux multitouch is now native** via XInput2 — the bundled JUCE `canUseTouch` patch, the userland evdev touch backend, and the Touchscreens mapping window are retired. Touch needs no root access or udev rules anymore; on multi-display rigs, map a touchscreen to its display at the OS level with `xinput map-to-output`. Linux builds need `libxi-dev` (XInput2 headers).
  - **Windows keeps raw per-finger multi-touch** on all app windows: JUCE 9 switches to OS gesture recognition by default, and the app explicitly opts back in so multi-finger source drags and the hand-rolled pinch zoom (Map, EQ display, patch matrix) keep working. The DAW plugin editors keep the new gesture default.
  - New lunasvg-based SVG engine renders the help-card drawings more faithfully (better line weights).
  - macOS uses JUCE 9's rewritten CoreAudio backend (aggregate-device API).
  - `juce_opengl` removed from the project — it was compiled in but never used, and dropping it avoids JUCE 9's new EGL build dependency on Linux.
- Help cards now size themselves to their content instead of a fixed fraction of the column, fixing the System Tuning card's clipped drawings and a needless scrollbar on the Parallax card under JUCE 9's text engine.

### Fixed
- Buttons that trigger on a plain click (work-folder select, snapshot scope edit) no longer display the long-press triangle affordance.

### Chore/Internal
- CI: the Linux JUCE-patch step is gone from all workflows; `libxi-dev` added to the app and plugin apt lists; `tools/setup.sh` is submodule-init only.
- Upgrade verified: offline-render CPU baselines bit-exact (15/15 combos) against the pre-upgrade renders; all five control-replay E2E drivers pass; app + plugin suite build clean on all three OSes with zero new warnings.

## v1.0.0beta34 — 2026-07-21

### Added
- Snapshots: Scope Templates in the Snapshot Scope window — store the current channel × parameter inclusion grid as a named template, then reload, update, or delete it from a dropdown. Templates are grid-only (the apply mode and QLab/auto-preselect toggles are left untouched on reload) and are saved as XML files in `<project>/snapshots/scopes/`, so they travel with the project. Store is always available; Reload/Update/Delete enable once a template is selected. Channels added after a template was stored default to included on reload.

## v1.0.0beta33 — 2026-07-20

### Added
- Plugins: Common Attenuation parameter added to all five ADM-OSC Track variants, mirroring the app's input Common Attenuation control and kept in sync via app→plugin OSCQuery subscription (plugin version bumped to 0.0.4).
- Snapshots: new "Update Snapshot Scope" long-press action that rewrites a selected snapshot's stored scope in place, without re-capturing live values — useful when you only meant to narrow what a snapshot covers rather than overwrite its captured state.

### Fixed
- Fixed OSC/QLab fades appearing not to work: QLab can send custom-message arguments as OSC strings rather than numbers, and a string-typed fade value was silently treated as an instant jump to 0. Numeric-looking strings for both the value and fade time are now coerced to floats.
- Added fade support for `inputAttenuation`, `inputCommonAtten`, and the `inputArrayAtten1..10` array sends, none of which were OSC-fade-routable before.
- QLab snapshot load/store cues now quote the snapshot name so names containing spaces round-trip correctly.
- Fixed a Shared Position cluster stale-jump on remote release, affecting clusters saved by older project versions: several ValueTree reads across the OSC layer silently defaulted to 0 for freshly loaded string-typed properties, which also caused per-channel remote state dumps to send zeros for every parameter right after a project load.
- Unified the LFO phase controls onto a single -180..180 range with circular wrap; previously three conflicting conventions (0..360 vs -180..180 in different places) meant a typed value like 270 could silently become 180.
- Fixed LFO period value label rounding/truncation and widened the field so values like "100.0" display correctly.
- Fixed a snapshot-recall bug where gradient-map layers were matched positionally instead of by ID, misapplying partially-scoped snapshots to the wrong layer slots.

### Changed
- Floor Reflections diffusion now uses a faithful port of the Max prototype's shimmer model (fast unipolar noise, <= 0.3 ms, 50-300 Hz) in place of the previous slow bipolar wander, fixing reflections that sounded too mellow.

### Chore/Internal
- Refreshed the prebuilt `wfs_hip.dll` with the Max-prototype Floor Reflections diffusion update.
- Added `.gitignore` entries for import-lib/exp byproducts of the prebuilt HIP plugin.

## v1.0.0beta32 — 2026-07-19 (also tagged plugins-v0.0.3)

### Added
- Remote protocol v2: ping/pong now carries a sequence number and protocol version, so a mismatched Android remote is flagged with an amber row and tooltip in the Network tab instead of failing silently, and roughly 10 seconds of unanswered pings now surfaces a "remote not responding" state.
- Full state dumps to the remote are now framed by matched `/remote/dumpBegin` and `/remote/stateComplete` markers (carrying sequence number and channel count) so the tablet can reliably detect partial dumps and reset its completeness tracking on each dump cycle.

### Fixed
- Fixed a race where dump sends running on detached threads could read the incoming-protocol state unsynchronized and silently drop entire state dumps when a tablet gesture was in flight; this state is now atomic and dump sends no longer go through the per-parameter loop-prevention check.
- Fixed channel 1 (the default-selected channel) sometimes being missing from full dumps since it's never re-dumped by a user tap; every full dump now ends with the selected channel's complete parameter block, sharing code with the per-channel dump path so the two can't drift.
- Removed the dead `sendPacedStateDump` code path.

### Chore/Internal
- Added a UDP mock-tablet validation tool (`remote_tablet_mock.py`) covering handshake, dump shape including channel 1, gesture-blast race regression, and per-channel/full resync, used to verify the protocol v2 changes end-to-end. Requires WFS_DIY_remote protocol v2 (1.0-beta_7).
- Bumped version to 1.0.0beta32.

## v1.0.0beta31 — 2026-07-19

### Added
- EQ gain and the AutomOtion curve editor now support a bipolar dial mode, letting values be adjusted symmetrically around a center point.

### Changed
- Output and reverb capability toggles were reframed as Allowed/Excluded switches for clearer, more intuitive control over which outputs/reverbs are permitted.

### Fixed
- GUI buttons and combo boxes now render with crisp, pixel-aligned frames, removing a stray half-pixel line that appeared along their bottom edge.

## v1.0.0beta30 — 2026-07-19

### Added
- Cluster-wide parameter editing in the Inputs tab via keyboard modifiers, allowing edits to apply across multiple channels at once.
- Ctrl/Cmd modifier in the Outputs tab to bypass array propagation when editing a single channel.
- Keyboard shortcuts for the N/C tabs, plus new Keyboard Shortcuts and Diagnostics help cards in configuration.

### Fixed
- Long-press triangle indicator now fades in on hover instead of always being visible.
- Long-press triangle outline and button border rendering crispened up.

### Performance
- Stopped per-write channel reload floods in the Outputs and Reverb tabs.

### Chore/Internal
- Bumped the spatcore submodule (adds a `.gitignore` entry for Python bytecode caches).

## v1.0.0beta29 — 2026-07-18

### Added
- Inputs now warn when a per-input feature can't take effect.
- GUI: input tab gained dimming for inactive items, a long-press affordance, and a cluster clear button.
- CI: added GitHub Actions builds for plugins covering Windows VST3, macOS VST3+AU, and Linux VST3+LV2.

### Fixed
- `system.xml` no longer gets auto-saved over a configuration that hasn't finished loading yet.
- Fixed array toggle inversion bug during relative propagation to outputs.
- "Find My Remote" network discovery now works with an empty password.
- Fixed universal macOS plugin binaries when building with single-config CMake generators.

### Chore/Internal
- Plugin releases built via GitHub Actions are no longer marked as the repo's "latest" release.

## v1.0.0beta28 — 2026-07-18

### Fixed
- Fixed OSCQuery echo-to-sender bug that punched DAW automation playback out of override: the app's WebSocket push was meant to skip the client that originated a value, but the suppression logic was broken across coalesced updates, several parameter categories (special/polar/AutomOtion/EQ/config), and the OSC bundle path, so the plugin received its own automation values back and Ableton treated them as a manual touch. Origin IP is now captured at queue time and threaded through every push path, including fade-time ramp trajectories; the plugin also now ignores inbound values that already match its current parameter as a defense-in-depth check.
- Fixed OSC fade-time ramps (the optional 3rd "transition time" argument on `/wfs/input` messages) running 4-7x longer than requested, because ramps stepped by an assumed fixed 20 ms tick instead of actual wall-clock elapsed time; durations now land within about 2% of the requested time.
- A running ramp is now cancelled when a newer write (instant OSC set, GUI dial, snapshot recall) touches the same parameter, instead of being silently overwritten by the ramp's next tick.
- Interpolated ramp writes are now rounded for integer-typed parameters (rotation, directivity, tilt, heightFactor, FR frequencies, LFO phases), and ramped position X/Y/Z targets are clamped through the same stage-bound constraint path as instant sets.
- Added OSC log messages for ramp start and for fade-time-ignored-on-non-fade-capable-parameter, making ramp behavior diagnosable from the log window.
- Fixed remote `/arrayAdjust/*` output adjustments (delay/latency, attenuation, H/V parallax) being logged but never applied: the inc/dec dialect was not implemented and always produced a zero-delta no-op, the documented `arrayAdjust/level` address for attenuation wasn't recognized (only "attenuation" was), and output matching used a type check that failed for double- or string-typed output array values so no output ever matched. Inc/dec now applies relative per-output offsets correctly, both attenuation addresses are accepted, and output matching is done numerically regardless of stored value type.

### Chore/Internal
- Repaired three rows in `Documentation/WFS-UI_input.csv` (constraintDistanceMin/Max, sidelinesFringe) that had drifted one column left, which had left their generated MCP tools with an empty internal OSC path; removed the fade marker from the four sampler rows since the sampler is pad-pressure driven, bringing the CSV, code whitelist, and regenerated MCP tools back into agreement on 39 fade-capable parameters.
- Added `tools/validation/control-replay/oscquery_echo_check.py` to verify no echo is sent back to the originating sender across all write paths, including ramp trajectories and multi-sender interleaving.

## v1.0.0beta27 — 2026-07-17

### Fixed
- Wizard of OutZ: corrected preview framing and fixed a stale output channel count issue.
- Output Testing mode: the Tone frequency slider no longer lingers on screen after leaving Testing mode.

### Chore/Internal
- Bumped spatcore to v0.1.1-1-gc7dad5c, carrying an SDN (Scattering Delay Network) fix for N-invariant output gain.
- Refreshed the prebuilt `wfs_hip.dll` from spatcore c7dad5c to pick up the SDN gain fix.

## v1.0.0beta26 — 2026-07-07

### Added
- Full multi-vendor GPU backend overhaul: runtime-polymorphic backend interfaces/factories, per-vendor GPU plugins (`.so`/`.dll`) discovered via `dlopen`, a `GpuDeviceManager` for cross-vendor device enumeration, and a CPU-safe default when no GPU plugin is available. Ships with CUDA and HIP/ROCm plugins on Linux and Windows, plus Metal support on macOS.
- Per-role GPU device selection in the UI, so WFS and reverb processing can each be assigned to a different GPU on multi-GPU systems.
- GPU plugins and their runtime kernel compilers are now bundled in the Windows installer and Linux release tarball; a new headless GPU-plugin smoke test (`test-gpu-plugin.cpp`) exercises all 5 kernel families (WFS, OB, IR, FDN, SDN), including a multi-input reduce case.
- gpu-host optimization program (milestones M0-M3): live pipeline telemetry (duty atomics, meter-window strip), blocking event waits in place of spinning stream sync, an "upload diet" (device ping-pong buffers, change detection, scattered FR-tier uploads), and parallel fork-join host-side prep for the CUDA/HIP/Metal pumps, backed by a new JUCE-free `GpuHostWorkPool` and a thread-priority-elevation helper.
- New validation infrastructure: an offline-render harness with bit-exact CPU/GPU gather-scatter gates for the SDN/FDN/IR kernels and a `--bench` mode, a kernel-hash gate, a spatcore dependency lint, and a control-plane replay harness for the OSC/network layer.
- MCP: `WFS_MCP_AI_ENABLED=1` startup hook plus a new `session_save` tool; WFS-UI CSVs now carry an explicit Tier column as the primary source for parameter tiering.

### Changed
- Major internal restructuring: the audio engine — WFS/reverb DSP, GPU stack, OSC/MCP control-plane, controller device layer, binaural engine, and supporting core utilities — has been extracted from the app into a standalone `spatcore` library (Phases 1-5 in-tree, then Phase 6 split into its own repository and mounted back as a submodule).
- Windows toolchain standardized on Visual Studio 2026 (v145) across the project, CI, and docs.
- JUCE updated from 8.0.13 to 8.0.14.
- CUDA kernels are now compiled at runtime via NVRTC to an architecture-exact cubin instead of PTX.
- HIP backends refined: dropped the deprecated primary-context API.
- Removed Xencelabs Quick Keys controller support.

### Fixed
- Duplicate `ADMPolarMapping` nodes created on every `network.xml` load.
- RT-safety: tracking-receiver ValueTree writes are now marshaled to the message thread instead of being touched from the audio thread.
- Binaural engine: eliminated real-time-thread ValueTree access and fixed worker-thread lifecycle races.
- MCP `masterLevel` tier-casing typo (was tier 2, now correctly tier 3).
- Windows/HIP: fixed the `wfs_hip.dll` plugin build (dropped stray CUDA pragmas, linked `hiprtc`).
- Linux/HIP: plugin build was missing a link to `hiprtc`, causing a `dlopen` (RTLD_NOW) failure at load time.
- gpu-host: fixed a cross-generation data race and a phantom-generation bug in `GpuHostWorkPool`, both found during audit.

### Chore/Internal
- Extensive GPU validation runbooks and results recorded: Linux CUDA, Linux HIP/ROCm (gfx1103, all 5 kernels passing), and macOS Metal (including TSan and GPU/CPU power characterization on M4 Pro; SDN clean at 15 nodes).
- CI: dropped a vestigial CUDA install step, keyed the macOS cache on the spatcore pin, added a validation gate step; releases now bundle the MCP tool surface and knowledge base on all three platforms, with CUDA built on Linux CI.
- New architecture maps and runbooks documenting the spatcore extraction and repo split, plus an updated CLAUDE.md reflecting JUCE 8.0.14 and current GPU acceleration status.

## v1.0.0beta25 — 2026-06-14

### Chore/Internal
- Release CI now builds the Windows Inno Setup installer instead of packaging a bare zip.

## v1.0.0beta24 — 2026-06-14

### Fixed
- Windows: the app now launches even without an NVIDIA driver installed, by delay-loading the CUDA DLLs instead of requiring them at startup.
- Reverb: added status-bar help text for "Apply to all nodes" and finished GPU localization for the reverb node.

### Changed
- Windows distribution: dropped the redundant NVRTC `.alt` file (~85 MB smaller) and ship the CUDA DLLs directly in the installer instead.

### Chore/Internal
- Release CI: excluded the NVRTC `.alt` twin from the Windows zip.
- CI: pinned Windows build jobs to windows-2022, deferring the VS2026 upgrade.
- Bumped version to 1.0.0beta24 across all build files.

## v1.0.0beta23 — 2026-06-14

### Added
- Native Metal WFS backend shipped in the app as a third rendering algorithm — SDK-free and field-verified — built on top of a kernel spike that proved correctness at all buffer sizes with ~7x lower dispatch floor.
- Native CUDA WFS backend, the Windows/NVIDIA twin of the Metal algorithm, with CUDA runtime DLLs now bundled in the Windows build and CUDA installed in CI.
- Native GPU reverb algorithms added across the board: SDN, FDN, IR convolution, and OutputBuffer, each with Metal and CUDA implementations.
- GPU WFS gained Floor Reflections with a per-pair HF shelf (CUDA + Metal), plus an accompanying diffusion fix.
- Floor Reflections: enable fix, ramp engaged, and a shared diffusion model across algorithms.
- Live Source Tamer compression now applies to the native GPU algorithms.
- GPU reverb processing decouples its internal block size from the device buffer size and reports pump telemetry.
- New "Apply to all nodes" link toggle for reverb on the Channel Params subtab.
- New GPU pipeline depth dial (1-8, adjustable live) with underrun visibility.
- Live algorithm switching: changing the algorithm selector now restarts the engine automatically.
- Output channel cap raised to 128 and reverb channel cap raised to 32.

### Fixed
- Non-GPU builds: guarded a GPU-enum reference in the startAudioEngine log that was breaking compilation.
- Registered the GPU SDN reverb files in the project after they were left out, breaking the build.
- AutomOtion: fixed the audio trigger never rearming in Absolute + Stay mode.
- Inputs: AutoMotion threshold/reset controls now refresh their dimming state when the channel changes.
- Inputs: shortened the Tracking ID label to "ID" so the collapsed combobox shows the number.
- Floor Reflections diffusion now block-steps and ramps the grain, fixing OutputBuffer hiss.

### Changed / Internal
- Removed the GPU Audio SDK entirely — submodule, dormant v1 code, and all documentation references — now that native Metal/CUDA backends replace it.
- Added a tools/setup.sh bootstrap script so fresh clones get multitouch support automatically.

### CI/Build
- Linux release now built via build-app-tarball.sh, shipping install.sh with the full Linux payload and the multitouch patch applied in workflow.
- Windows release now ships only the exe and fixes a double-"v" in the release zip file name.
- Dropped the CI submodule working-tree cache, keeping ccache and DerivedData caching only.

### Docs
- Added a handover doc for Linux GPU (CUDA) enablement.

## v1.0.0beta22 — 2026-06-10

### Added
- Delay Line sag support for curved speaker installs
- GitHub Actions CI with release automation, including signed/notarized macOS DMG builds alongside Windows and Linux

### Fixed
- Circle preview label overlap
- ValueTree merge no longer collapses repeated id-less children on load
- Reverb feed path now rebuilds on device restart, fixing a stuck dropout banner
- ClustersTab controls now refresh correctly from the ValueTree on recall
- OutputsTab EQ-graph band edits now propagate to the array correctly in relative mode
- Loud crack when adjusting output, master, or reverb levels to/from silence

### Chore/Internal
- CI: macOS release job now points at the WFS-DIY environment instead of the generic 'release' environment
- CI: upgraded to Node 24 action runtimes and added submodule/build caching

## v1.0.0beta21 — 2026-06-08

### Added
- InputsTab now shows OTOMO trigger/reset indicators alongside the rest of the input controls.
- Localization: added a user-selectable translation tier, choosing between translating only Help & messages or translating Everything.
- Localization: the Translation control itself is now translated when the "Everything" tier is selected.
- Localization: help-card titles now show the native feature name underneath the English title.

### Fixed
- Fixed an UpdateChecker shutdown assert and a log-write error that could occur on quick quit.

### Changed
- Localization: the control surface (parameter and control names) stays in English; only prose and help text are translated.
- Localization: translated help text now references parameter names in English for clarity.

### macOS
- Audio threads now join the CoreAudio audio workgroup for coherent P-core scheduling.
- DSP worker threads now run at realtime priority so they land on performance cores.
- App Nap is now disabled so DSP threads stay on performance cores.

### Chore/Internal
- Added tracking for release-entitlements.plist, used for notarized Release builds.
- Regenerated proofreading checklists for the English-UI localization docs.

## v1.0.0beta20 — 2026-05-20

### Fixed
- Fixed input attenuation having no audible effect, caused by a duplicate ValueTree slot for the parameter.
- Fixed common attenuation on reverbs incorrectly cancelling out input attenuation instead of combining with it.
- Fixed missing schema entries not being back-filled when loading a project via wholesale state replacement (`ensureCompleteSchema`).

## v1.0.0beta19 — 2026-05-20

### Fixed
- Fixed jitter in the Shared Position cluster and added per-channel resync for Remote control.
- Linux: fixed LOC()/MCP resource lookup and shipped a working uninstaller.

### Changed
- Upgraded JUCE to 8.0.13 and dropped the ASIOSDK submodule dependency.

## v1.0.0beta17 — 2026-05-19 (also tagged v1.0.0beta18)

### Added
- Added a third "Shared Position" reference mode for clusters.
- Added an MCP `reverb_auto_layout` tool, plus support for batch channel creation.

### Fixed
- Fixed input attenuation having no audible effect.
- Implemented the missing per-output 6-band EQ DSP (Output EQ was previously a no-op).
- Input visualisation bars now refresh correctly when switching channels.

### Changed
- Inputs tab: added a width-based compact mode with tighter position-section paddings.
- Inputs tab: Flip and Constraint buttons now anchor from the right, constraint labels wrap, and Flip/Constraint switch to a compact two-line layout when the aspect ratio is taller than 16:9.

### Chore/Internal
- Bumped app version to 1.0.0beta17 and locked the macOS microphone permission entitlement.

## v1.0.0beta16 — 2026-05-05

### Fixed
- Fixed stale reverb-feed positions being used in the angular muting calculation.
- Fixed a crash when editing AutomOtion text fields while an Android Remote was connected.

### Changed
- Channel selector close button is now circular, with extra top padding for better spacing.
- Sampler sub-tab layout spacing fixes.

### Chore/Internal
- Linux release packaging now reads language and MCP data from the source-of-truth files instead of duplicated copies.
- Restricted the JUCE_JACK option to the Linux export target only.

## v1.0.0beta15 — 2026-05-03 (also tagged VST-AU-LV2_0.0.2)

### Added
- Linux: the standalone app now builds and launches
- Linux: real HIDAPI backend (hidraw + libudev) for hardware I/O, plus language and MCP postbuild steps
- Linux: multitouch support via a userland evdev backend
- Linux plugin builds and release packaging added; app version bumped to 1.0.0beta15
- Plugins: target-profile system for Master; plugin version bumped from 0.0.1 to 0.0.2
- Localization: touchscreen UI strings added to all locales

### Changed
- ADM-OSC: pure-math mapping extracted into Source/Shared for reuse
- SystemConfig: Linux touchscreens row aligned with the section's visual style
- Localization: comprehensive translation pass across 8 languages
- Localization: filled in missing cluster, MQTT, and ADM-OSC translations
- Localization: diagnostic help wired up and the unpatch button widened
- Localization: per-locale proofreading checklists added

### Fixed
- Restored `.gitmodules`, which had been accidentally removed in an earlier commit

## v1.0.0beta14 — 2026-05-02 (also tagged VST_AU_0.0.2)

### Added
- Introduced the MCP (Model Context Protocol) integration: a parameter registry, expanded state reporting, tier-2 batch parameter writes, and enriched tool documentation.
- Added MCP tools for creating and deleting inputs, outputs, and reverb sends (tier 2).
- Added `wfs_set_parameter_batch` for atomic multi-parameter writes recorded as a single undo entry.
- Added `session_get_state_delta`, which diffs session state against the last call across all origins.
- Tagged every MCP parameter with audio-domain hints to aid client tooling.
- MCP v3: read parity with tier-2 writes, enum coercion, a welcome/onboarding response, global-state filtering, and a tighter permission gate.

### Fixed
- Fixed Android remote cluster rotation and position sync for newly created inputs.
- Null-guarded `beginUndoTransaction` in `WFSValueTreeState` for MCP-originated writes.
- Fixed MCP channel-count resize, `channel_full` reverb handling, `get-param` range reporting, and `requested_as` metadata.
- Baked a tier marker into every tier-2/tier-3 MCP tool description, and ordered `tools/list` by tier (descending) then name so tier-3 tools stay visible.
- Fixed MCP tier-3 enforcement: escalation handling, gate semantics, and the tool classifier.

### Chore/Internal
- Regenerated MCP tool/group manifests.
- Replaced em-dashes with ASCII hyphens in C++ string literals (MCP tool descriptions).
- Annotated the MCP tuning-notes and follow-up documentation with shipped status for each item.
- Bumped version to 1.0.0beta14.

## v1.0.0beta13 — 2026-04-30

### Fixed
- Network tab: the MCP help card now fits properly and no longer hides other controls.

### Chore/Internal
- MCP tool generator now produces deterministic output across rebuilds, avoiding spurious diffs.
- MCP tool generator now correctly reports "unchanged" when a write was skipped.

## v1.0.0beta12 — 2026-04-30

### Added
- Introduced a Model Context Protocol (MCP) server (port 7400) that lets AI assistants and other MCP clients connect to WFS DIY and drive it directly, with a JSON-RPC handshake, a change-record ring buffer, and new `Protocol::MCP` / `OriginTag` tracking (including an Origin column in the Network Log) so AI-originated changes are distinguishable from OSC, Snapshot, UI, Move, and Tracking changes.
- Added the first MCP tool set: five hand-written Phase 1 tools, an auto-generated tool surface built from the parameter CSV, nudge (increment/decrement) tools, and a generic `wfs.set_parameter` escape-hatch tool — with the generator wired into the Projucer pre-build so tools regenerate automatically.
- Added an MCP knowledge-resource catalog (`resources/list` / `resources/read`, with resources copied in via a post-build step) and workflow prompts (`prompts/list` / `prompts/get`).
- Implemented real undo/redo for AI-driven changes: execution against the change-record buffer, targeted undo with group-based dependency chasing, origin-tag completion across UI/Move/Tracking, staleness detection, a self-correction flag, and a cross-actor notification side-channel — surfaced through a new AI History window with an undo toast overlay and keyboard shortcuts.
- Added tier enforcement, a safety gate, and a dry-run mode for MCP actions, followed by tier-2 confirmation in the tool schemas with a 10-minute gate window, throttled UI ticks, and a depleting-countdown display on the gate button.
- Added a cross-protocol audit pass that cross-checks OSCQuery and tags hardware/Remote origins.
- Added an MCP section to the Network tab: a help card, a status row with click-to-copy server URL and hover tooltips, and a simple AI on/off toggle (replacing the earlier AI Preview control), defaulting to OFF.
- Added Cartesian setters for output/reverb parameters as part of an MCP schema cleanup.
- Documented MCP server setup for AI clients in the README.

### Changed
- Renamed MCP tools to use underscores for OpenAI-style regex compliance.
- Reworked the MCP dispatcher to validate and coerce enum-tool and generic parameter values, and to route algo-level reverb tools through the correct WFSValueTreeState subtrees.
- Range-gated incoming OSC values with receiver-thread coalescing behind a bounded FIFO, added a file-load value gate, and reconciled parameter bounds across sources.
- Hardened network input parsing and clamped paths against malformed OSC.
- Localized and applied uiScale to all AI-related UI surfaces (history window, toast, MCP row, status bar).
- Adjusted MCP row button layout for even slack distribution.

### Fixed
- Fixed a shutdown crash by severing the NetworkTab MCP listener before the MCP server destructs, and fixed a shutdown heap-corruption bug in MCPTransport caused by concurrent `juce::String` access (a bind-verification listener was reverted while keeping CORS support).
- Fixed an MCP dispatcher use-after-free, tier-2 token handling, range-gate, and undo-recovery issues found during hardening.
- Fixed a startup assertion in MCPPromptRegistry caused by an em-dash in an argument description.
- Fixed several issues found in live MCP testing (Ctrl+Z scope, map refresh, toast polish), and fixed a protocol-toggle bug alongside the Phase 5d AI History Window work.
- Kept the countdown drain active until the gate actually closes rather than until it reads 0 seconds, constrained the drain fill to the visible button shape, and ticked listeners while the gate is open so the depleting countdown repaints correctly.
- Restored section spacing between the port row and the Network Connections table.

### Chore/Internal
- Regenerated MCP tool/group manifests.
- ASCII-ified all `juce::String` literals in the MCP module.
- Split the MCP help card out from the base HelpCard component.
- Dropped the local SimpleWeb OPTIONS patch now that the equivalent fix merged upstream (previously routed OPTIONS through SimpleWeb's default_resource as an interim local patch).
- Bumped version to 1.0.0beta11 and 1.0.0beta12.

## v1.0.0beta10 — 2026-04-25 (also tagged v1.0.0beta11)

### Chore/Internal
- Began work on an MCP (Model Context Protocol) tool generator script, including its initial generated outputs (Phase 0).
- Removed a redundant `.docx` documentation file, keeping the `.pdf` as the single source of reference.

## v1.0.0beta9 — 2026-04-25

### Changed
- Android Remote sync now sends OSC bundles instead of paced individual messages: initial connection/reconnection state dumps that took roughly a second of trickled packets, and per-input tab-switch refreshes that could take up to 1.9s, now complete in a couple of datagrams.
- Cluster member position updates to Android Remote are sent as a single OSC bundle per move instead of per-member throttled messages, removing the 20Hz cluster-move throttle and the resulting choppiness on non-reference cluster members. JUCE-local cluster edits (MapTab, Stream Deck, SpaceMouse, presets) now also reach the tablet atomically.
- Windows installers for both the main app and the VST3 plugins now bundle LICENSE, README, and third-party notices alongside the installed binaries, and show the GPL-3.0 license on the Inno Setup acceptance page.

### Chore/Internal
- Large documentation pass on the planned MCP (Model Context Protocol) server: filled gaps needed to start implementation cold, added AI-facing knowledge resources (help cards, glossary), audited the spec set for drift against the current app, proofread the knowledge base, and renamed "Level Maps" to "Gradient Maps" throughout to match the in-app feature name.

## v1.0.0beta8 — 2026-04-24

### Fixed
- Output attenuation and per-reverb return attenuation sliders now actually affect the audio. Previously these values were stored, editable via the GUI, and synced over OSC, but never read by the DSP engine, so moving them had no audible effect. Both are now wired in as smoothed per-channel gains (-92 dB floor, 50 ms ramp), using the same approach as the master level gain: output attenuation scales the WFS output buffer between the reverb-return mix and master gain, while reverb attenuation scales each reverb's wet signal before it mixes into the outputs.

## v1.0.0beta7 — 2026-04-24

### Fixed
- ADM-OSC round-trip fixes: corrected the default Y-axis flip, auto-enable OSC transmit when the protocol changes, repaint the map on inbound positions, and stripped leftover exploratory debug traces from ADM-OSC message handling.

### Changed
- Renamed all five Track plugin variants to use dashes instead of parentheses ("WFS-DIY Track - X"), so the VST3 bundle names, in-plugin display name, and installer file list agree with each other.

### Documentation
- Refreshed the WFS-UI CSV/Markdown documentation set (config, network, input, output, reverb, audio patch, plus new clusters and array-wizard/plugin references) to match the current app, so the MCP server can be generated from accurate source data.
- Updated the top-level READMEs and CLAUDE.md to reflect current project status, including per-platform code-signing notes, corrected macOS notarization guidance, refreshed GUI structure/core systems status, and links to companion projects.

## VST-AU_0.0.1 — 2026-04-23 (plugin packaging milestone)

### Added
- Wired the ADM-OSC plugin variants (Cartesian/Polar Track) end-to-end with bidirectional messaging to a new dedicated Master UDP receiver, including echo suppression so async parameter updates don't feed back into the app.
- Added a build-stamped, 4-line diagnostic status pane to each plugin editor for inspecting OSC activity without a debugger.
- Cylindrical and Spherical Track plugin variants now exchange position with the app, converting their native display coordinates (R/Theta/Z, R/Theta/Phi) to/from Cartesian at the app boundary while keeping DAW automation in native units.
- Plugins now fetch current values from the OSCQuery server on connect and subscribe, instead of sitting with stale defaults until the user touches something in the app.
- Added attenuation-law controls to the Cartesian Track plugin (switchable Log or 1/d law, each with its own dial), with app-side subscription to the new OSC paths.
- Plugin slider value labels are now double-click editable for direct numeric entry.

### Fixed
- Fixed OSCQuery HTTP requests being mis-encoded (the bare `?HOST_INFO` query was turned into `?HOST_INFO=`) and fixed the plugin WebSocket client failing to connect due to a malformed `ws://host:port` string.
- Corrected the Cartesian position range to -50..+50 m to match the app's center-referenced coordinate system, fixed a zero step interval that made the increment/decrement buttons no-ops, and fixed the value display losing its 2-decimal formatting.
- Fixed a regression where a slider-range override broke slider-to-parameter sync after JUCE 8's attachment setup.
- Changing a Track's input ID now correctly re-registers it with the OSC bridge so both directions of traffic follow the new channel.
- Corrected the app's position/offset X/Y/Z ranges in WFS-UI_input.csv from 0..50 to -50..+50 to match actual behavior.

### Changed
- The Y-axis flip is now the default for Cartesian mappings, and ADM-OSC targets auto-enable transmit on protocol change.
- Renamed the Master UDP field label to "OSC send port (Tx)" for clarity.

### Chore/Internal
- Made the plugin build portable on macOS (Xcode generator fallback when Ninja is unavailable, dropped an unnecessary TLS link dependency, renamed Track products to avoid shell-escaping issues) and added code-signing timestamp support ahead of notarization.
- Proofread and corrected the MCP tool-surface and resources specs (default input count, terminology, azimuth convention, translation coverage).

## v1.0.0beta6 — 2026-04-23

### Added
- New WFS-DIY VST plugin subproject, bringing the wave-field-synthesis engine to a plugin host in addition to the standalone app.
- Per-cluster show/hide toggle for assigned inputs on the Map view, making it easier to declutter dense layouts.

### Fixed
- Fixed dragging a hidden cluster marker and made the selection ring stay visible/persistent afterward.
- Fixed the sampler's pressure-to-level response not reaching true silence at its zero end.

### Changed
- Input and output patch matrices now track the actual sound-card channel count instead of a fixed assumption.

### Chore/Internal
- Bumped version to 1.0.0beta6 and added the Documents folder usage description (for platform permission prompts).

## v1.0.0beta5 — 2026-04-22

### Added
- OSC parameter ramps for smooth transitions on parameter changes, plus a version label in the UI
- Sampler compound marker, synced cluster LFO toggle, and broadcast preset axes
- Signal-presence tint on Input Patch hardware-input headers to show which inputs are live
- Arrow-key cluster moves, with the cluster selection ring now staying visible while editing
- MCP server documentation and a VST control PRD

### Fixed
- Sampler scope leak and loss of scope-window persistence
- Crash (OSCFormatError) when toggling the sampler while Remote was connected
- Help card cycling now visits every card regardless of the starting position
- Light-theme colour regressions across several components
- Crash on HID shutdown caused by a stray `hid_exit` call in device destructors
- Light-theme colours and stale state left over after reloading a project

### Chore/Internal
- Updated THIRD_PARTY_NOTICES.md
- Ignored the Xcode xcuserdata directory in version control

## v1.0.0beta4 — 2026-04-19

### Added
- Cluster LFO state and presets are now sent to the Android Remote.
- Diagnostics panel and update banner gained localization, rescaling, and a dynamic color scheme.

### Fixed
- Added a delay-target smoother to fix Doppler-related jitter.
- Closed a shared-input vector race condition in the binaural processor (thread-safety audit item B5).
- Closed a levels-matrix race condition in the reverb feed thread (thread-safety audit item B1).
- Additional thread-safety audit follow-up fixes across tiers A, B2, C, and D.
- Fixed help cards and snapshot-scope dirty tracking.
- Fixed sampler dirty tracking in snapshot scope, with thread-safe notifications.
- Fixed diagnostics auto-expand to trigger only on crash, and adjusted the overview button position.

### Chore/Internal
- Suppressed a C4459 compiler warning in the third-party ASIO `deadline_timer_service.hpp` header.

## v1.0.0beta1 — 2026-04-08 (also tagged v1.0.0beta2, v1.0.0beta3)

### Added
- Added a diagnostics section with crash detection (also bumps the app version to 1.0.0beta3)
- Added a GitHub release update checker
- Added support for opening `.wfs` project files, plus a Windows installer
- Added an app icon for all platforms

### Chore/Internal
- Removed stale file references from the project
- Added a post-build script to copy language files on Windows Release builds
- Updated the Xcode project with Developer ID signing configuration

## v1.0.0_beta1 — 2026-04-06

This release covers the entire foundational build-out of WFS DIY, from initial project scaffolding through 546 commits to the first beta tag.

### Foundation & Architecture
- Established the core multithreaded N-to-M WFS audio engine, with configurable delay/level routing, CPU monitoring, and dual-algorithm processing refactored into dedicated wrapper classes.
- Introduced a ValueTree-based parameter system underpinning config save/load, snapshots, and per-channel state throughout the app.
- Explored GPU-Audio SDK integration for offloaded processing (later disabled to unblock the build) and added a dedicated WFS input buffer processor architecture.

### Core GUI & Tabs
- Built out the main tabbed interface from scratch — Config/System Config, Network, Input, Output, Reverb, and Audio Interface & Patching tabs/windows — consolidating what were originally separate preview windows into one main window.
- Added the interactive Map tab (2D stage view with drag, multi-select, rubber-band, secondary-touch rotation/Z, keyboard nudging) and Clusters tab for grouping and moving multiple inputs together with shared LFO/scale/rotation.
- Delivered a unified color scheme system (Default, OLED Black, Light themes), proportional UI scaling for 4K and other resolutions, and extensive layout, spacing, and alignment polish across every tab.
- Added Gradient Map and StreamDeck+ Gradient Map systems for layer/shape-based parameter control with vertex/handle editing.

### WFS & Movement DSP
- Implemented the core WFS delay/level/HF calculation matrix and the Wizard of OutZ speaker-array design helper.
- Added Floor Reflections processing, Live Source Tamer feedback prevention, Input Speed Limiter (tanh smoothing), Sidelines automatic edge muting, and Flip X/Y/Z position mirroring.
- Added AutomOtion input-position automation (polar/cylindrical/spherical modes, audio-triggering, path recording, stage-aware repositioning) and LFO-based position modulation for both individual inputs and clusters.
- Added cylindrical/spherical/box/dome stage shape types with center-referenced coordinates and distance constraints.

### Reverb Engine
- Built the ReverbEngine from the ground up, implementing all three algorithms — FDN, SDN, and IR convolution — with pre/post-processing DSP, per-node parallelization, and crossfaded algorithm switching.
- Hardened IR convolution with non-uniform partitioning, buffer trimming/dynamic ranges, two-phase (silent-hold) loading, and dropout handling; added compressor/expander and gain-reduction metering, and fixed numerous reverb crash and state-persistence bugs.

### Binaural Renderer & Sampler
- Added the Binaural Renderer with solo monitoring, studio preview mode, and a custom rotation-dial UI, later moved off the audio callback for performance.
- Added a Sampler engine with grid/sets/pressure mappings, snapshot scope integration, and ROLI Lightpad-driven transient triggering.

### Networking, OSC & Remote Protocol
- Built the OSC networking stack: an OSCQuery discovery server (spec-compliant, WebSocket LISTEN support), source/sender-IP filtering, a network logging window, and QLab cue export/network integration.
- Added tracking-protocol support: generic OSC tracking, PSN (PosiStageNet), RTTrP, and MQTT, plus a 1-Euro adaptive smoothing filter for tracking input positions.
- Implemented the Remote control protocol end-to-end (handshake/heartbeat, full state dump and resync on reconnect, coalesced/rate-limited updates) along with ADM-OSC mapping (interactive Cartesian/Polar panels) and an Android remote app with a visual grid UI as an alternative sampler controller.

### Hardware Controllers
- Added 3Dconnexion SpaceMouse support for positioning inputs and clusters (pan/zoom, twist-to-fit, LED feedback, macOS support).
- Added Elgato Stream Deck+ integration spanning nearly every tab (Map, Movements, Outputs EQ, Network, System Config, Reverb, Patch window) with per-page dial bindings and bidirectional sync.
- Added Xencelabs Quick Keys and ROLI Lightpad Block controller support, including auto-topology and visual zone assignment.

### Accessibility & Localization
- Added a full internationalization framework with translations for French, Italian, German, Chinese, Portuguese, and Korean covering essentially the entire application.
- Added Text-to-Speech accessibility support, announcing parameter names/values on hover and tab changes, enabled by default.
- Built an in-app Help Card system covering every tab plus a spotlight-style Getting Started tutorial wizard.

### Build, Platform & Documentation
- Fixed and hardened the macOS build (app bundling, SSL, hidapi paths, audio permissions, driver handling) alongside the primary Windows build.
- Converted JUCE, the ASIO SDK, ROLI Blocks Basics, and juce_simpleweb into git submodules for easier project sharing, and tracked Projucer-generated JuceLibraryCode so fresh clones build without re-running Projucer.
- Added the GPLv3 license, third-party attribution notices, and academic references; substantially expanded README and CLAUDE.md project documentation throughout development.
- Bumped the version to 1.0.0 ahead of the first beta tag.
