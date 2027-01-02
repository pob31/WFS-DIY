# WFS-DIY: audit of the beta79 fixes (2027-01-02)

`main` @ `be840c2` (v1.0.0beta79, plugins 0.0.16), spatcore @ `98b8a49`, JUCE 9.0.6. Follows `WFS-DIY-audit_20261231.md` and covers what was done about it: pull request #42, `7468c86`..`be840c2`, with spatcore `8145022`..`98b8a49`. **Nothing in the code was changed by the audit itself;** what has been fixed since is under Status, in section 1.

The question was whether each of the 158 fixes holds and whether the cases next to it are covered too. New findings have IDs with a D. The audit of the GPU code and the head trackers of the same day is another document, `WFS-DIY-audit_20270102.md`; its IDs begin with `gpu-D` and `headtrack-D`.

## 1. Summary

**Of the 158 fixes, 145 hold, 8 hold and leave a case next to them open, and 5 are fixed in part. None has to be taken back, but one brought a new fault with it (pair-C8, now pair-D1). 10 new findings: 2 Medium, 8 Low. No Critical, no High.**

What matters most:

- **A reverb that was deleted can come back without a word (state-D1).** The High finding state-C3 is mended for inputs, outputs and effects. The reverbs were left out.
- **With a main and a backup on one MIDI controller, a note recalls its snapshot twice on the main (pair-D1).** This came with the fix of pair-C8. The second recall stops a movement or a fade that the same cue has started.
- **The three changes that had no second reading hold.** `28192ba` (SOFA files checked as a whole), `ae708cf` (accents in folder names on Windows, by reading only) and `bfabca2` (the Linux part).
- **The four partial fixes are as their Status says** (section 6). One more is partial: pair-C22.
- **The sound is what it was meant to be.** All 36 offline renders for the processor match the Linux references bit for bit.
- **One check is not settled:** `press_layer_check` on a value field that closes by itself, most likely the test and not the app (section 8).

Security findings are not in this file. They are reported to the maintainer separately.

### Status: what has been fixed since

2027-01-02, branch `fix/audit-2027-01-02` in the app and in spatcore. **All 10 are fixed.** What changed for a user is in the change log.

- **Decided by the maintainer, pair-D1:** neither of the two suggestions. The follower's note goes up marked as MIDI, and the leader decides: it leaves the note out when it has a MIDI input of its own open, and recalls when it has none. So one controller on both computers recalls once, and one on the backup alone still works. What is left: a main whose MIDI input is open and does not get the note recalls nothing. A note sent up while the main falls silent is recalled by the backup when it takes over, as OSC cues are.
- **Taken as suggested, state-D1:** the show opens with all the reverbs, and the log and the status bar say so.
- **pair-D2:** the follower also says why it makes no sound (the interface that is gone, switched off there, the engine, a show on its way), and the main has an alarm for it after 3 s (20 s for a beta79 backup, which gives no reason). Shows that differ are said beside it. beta79 and this version still take each other as the other computer.
- **The fixes were read again** the same day by two readers who had not written them. They found 15 defects in them, the webcam's included, all but two fixed. The ones that mattered here: a substitute output that the operator had agreed to went silent when the chosen output came back without its input; on macOS, where the two interfaces are one device, the loss of the input would not have been noticed; and with the show on the output alone nobody watched that output any more.
- **And a third time**, by one reader. Three more, all fixed: the output that the show plays on by the operator's word was closed when it stopped asking for sound and not opened again; an output that had gone on without its input by itself (as Core Audio lets it) and then stopped was opened alone without the operator; and the main said that it had recalled a MIDI note's snapshot also when the recall had not taken place.
- **audio-D1:** the interface that is missing is named. "Go on without input" opens the output alone; the two together stay the chosen device and are opened again when the input is back. An output that then goes too is not covered by that agreement.
- **network-D1:** also the edit steps of the undo and the channel keys. Times that are times of day (files, mouse events, the log) stay so.
- **network-D2:** the reason is the one supposed: a tap time sent a tenth of a second after the pattern always took the delay off it. For half a second after a pattern has come by OSC, a tap time is stored and the pattern stays. By itself it takes the delay off the pattern as before.
- **tools-D1:** the line is printed. On the Windows computer the test itself has 7 failures on beta79 and before, with the cause not found.
- **Small things of section 6:** not changed.
- **New or longer checks:** `WFS_TEST_SHOW_FILES` (SF11, SF12), `WFS_TEST_DEVICE_LOSS` (DL7 to DL12), `pair_check` (`note`, and a silent backup in `processing`), `cue_order_check`, `mcp_undo_check`, the plugin link test, spatcore's tests.
- **Not tried by hand:** two real computers with one MIDI controller, a real input interface pulled out (above all on a Mac), a DAW with a processor that changes its address.

### What was not tried

No real interface, controller, tablet, QLab, Go.dot, DAW or second computer, no GPU, no Windows and no macOS. Where a verdict rests on reading alone, the table says "read".

## 2. Order of work

1. **pair-D1**, before the pair goes on a show with MIDI cues. Until then: give the MIDI controller to one of the two computers, or send the cue over OSC.
2. **state-D1**: one more list in `ShowFileLists.h`, in the shape of the other three.
3. **pair-D2** and **audio-D1**: both are about what the operator is told when an interface goes.
4. **network-D1**, **network-D2**, **plugin-D1**, **state-D2**, **mcp-D1**, **tools-D1**: any time.

### Decisions for the maintainer

| | Question | Suggestion |
|---|---|---|
| pair-D1 | A MIDI note arrives at the computer that follows. Recall there, pass it up, or ignore it? | Ignore it while the other computer leads and is linked, as is done with OSC, and say so in the log. Somebody who has MIDI on the backup alone would lose it, so passing it up when the leader has no MIDI input is the other choice. |
| state-D1 | A reverb in `reverbs.xml` that the list does not count. | As for outputs: open the show, and say it in the log and the status bar. |

## 3. High

None.

## 4. Medium

| ID | Since | Where | Issue |
|---|---|---|---|
| pair-D1 | beta79 (pair-C8) | `MainComponent.cpp:24705`, `:21852`, `:18380`, `:18005` | A MIDI note that reaches both computers of a pair recalls its snapshot twice on the one that leads |
| state-D1 | older | `WFSFileManager.cpp:4589`, `ShowFileLists.h` | A reverb deleted without Store Complete Config comes back at the next opening, and nothing says so |

## 5. Low

| ID | Since | Where | Issue |
|---|---|---|---|
| audio-D1 | beta79 (audio-C9) | `MainComponent.cpp:19408`, `:19484` | When the input is an interface of its own and goes, the app names the output as lost and offers no way to go on without the input |
| pair-D2 | beta78 | `MainComponent.cpp:17180`, `:17915`, `PairManager.h:138` | When the other computer loses its audio interface, or refuses to start, this one's screen says nothing |
| network-D1 | older | `InputSpeedLimiter.h:360`, `MainComponent.cpp:3138`, `:25039` and others | Setting the computer's clock back still stops a few small things until it has caught up, drawn paths among them |
| network-D2 | older | `OSCManager.cpp:3385`, `WFSValueTreeState.cpp:2618` | A delay's tap pattern and a tap time sent in separate datagrams can now and then leave the delay on its own taps |
| plugin-D1 | older | `MasterProcessor.cpp:589` | The DAW Master never looks up again a processor's name that it found once, so a new address is not followed |
| state-D2 | beta79 (state-C14) | `SystemConfigTab.h:4651` | Reload Complete Config. Backup can load another set than the one it asked about, if a save falls in while the question is open |
| mcp-D1 | beta79 (mcp-C3) | `UndoTools.h:72` | An assistant's undo that steps over changes and then fails does not say what it stepped over |
| tools-D1 | older | `MainComponent.cpp` (`WFS_TEST_TOUCH_INJECT`), `run_selftest.py` | The touch self-test passes and is reported as failed, because it never prints its result line |

## 6. Fixes that are partial, and the three changes without a second reading

**The four known partial fixes**

- **audio-C24:** closed by the change log (line 148), which now says that the rule is for reverbs on the processor. A GPU reverb that keeps answering late still leaves a hole each time. The log counts them, the screen does not say it.
- **pair-C28:** a main alone looks whether its peer's address listens on the link's port, and two mains are told. Two computers both set as backup are not: each says that it waits for its main. Nobody sends then, which is seen at once at the first cue.
- **mcp-C3:** an undo steps over what cannot be undone and names it in `stepped_over`, also when nothing is left to undo. Left: mcp-D1.
- **gui-C14:** the labels of the Level Meter are right after a show of another order is opened. The moment of wrong routing while such a show opens during processing is as it was. It has been read and never heard.

**One more**

- **pair-C22:** a backup whose device is gone no longer says that it processes, and a start that fails is refused with the reason. The refusal goes to the main's log only, and a device that goes *while* processing runs sends none. See pair-D2. The backup's own screen does say it.

**The three changes without a second reading**

- **`28192ba`, SOFA files checked as a whole:** holds. Sizes, finite values, distances, rates and the indices of the file's tables are checked before use, and the spatcore tests damage a file in several of these ways. The search tree refuses a depth over 1,500 levels; the deepest tree built from realistic grids, in a program made for this, had 904. Small: that refusal reaches the operator as "libmysofa error N" and not in words.
- **`ae708cf`, accents in a folder's name on Windows:** holds by reading. Not run, since it is for Windows alone. Small: when the file cannot be opened, the error number may be 0.
- **`bfabca2`, the Linux part:** holds. `linux_check` passes: start with no display, a show handed over during start, export names with a dot, a full disk, a JACK server that goes.

## 7. Checked and found right

Cases next to a fix that were looked at and are covered:

- **An assistant's undo at the computer that follows.** Shapes, channels, sets and targets cannot be undone by an assistant at all, so a refused edit has no way in through the undo. Run with a stand-in for the main.
- **Mutes by an assistant (mcp-C2):** the single mute, the row, the macros and the effect all pass one function that looks at the row as it will be.
- **NaN from anywhere (audio-C7):** the rows are cleaned after the sampler, the stereo split and the effect returns are in them. A finite sample so large that its square overflows is cleared too.
- **Equalisers (audio-C14, audio-C15):** three filters, not two, have the limit, and a whole EQ switched on again starts from rest, on the GPU's host side as well.
- **Gradient maps (audio-C18):** a change of the stage draws them again, and an evaluator made anew draws from the start.
- **Devices chosen by hand (audio-C9):** a change of type and a change of device both count as the operator's choice, and no other way to choose one was found.
- **Path Mode (audio-C21):** a cue that changes only the height lets the source finish its drawn path first. The path ends where the cue leaves X and Y, so this was not counted as a fault.
- **Uninstall on Linux (build-C10):** there are two places to install to, and the script looks at the other one before it takes the udev rules away.
- **Parameter bounds:** `audit_param_bounds.py` finds no drift.

## 8. What was run, and what was not

Ubuntu in a container, 4 cores (Intel Xeon), no sound card, no GPU. A dummy JACK server with 64 inputs and outputs at 48 kHz, 480 samples; a virtual screen. Everything was built in a copy outside the repository. The control-replay drivers are written for Windows. They ran through a small wrapper that replaces their Windows calls; no file of the repository was changed for it.

| Check | Result |
|---|---|
| App, Debug, as `ci.yml` builds it on Linux | builds |
| `check_kernel_hashes`, `spatcore_dep_lint`, `experiments_path_lint` | pass |
| spatcore unit tests (Release) | all pass |
| Plugin link test | all pass. At its end it says that one `DynamicLibrary` leaked |
| `test_generate_mcp_tools.py` | 31 pass |
| `audit_param_bounds.py` | 0 drifts |
| offline-render, processor paths, against `linux-gtx1650.json` | 36 of 36 the same |
| Self-tests: VALUE_GATES, PAIR (152), SHOW_FILES (60), DEVICE_LOSS (16), CHANNEL_ORDER (122), LAUNCH_OPTIONS (31), STEREO_GEOMETRY (22), CHANNEL_LIST (1029), MAP_SHAPES, MCP_SURFACE, LS_PERSIST, ARRAY_ATTEN_PERSIST, MUTES_PERSIST, ENGINE_RECONFIG | all pass |
| TOUCH_INJECT | its checks pass, `run_selftest.py` reports a failure (tools-D1) |
| `linux_check`, `osc_routing`, `oscquery_echo`, `adm_osc`, `two_tablets`, `shared_cluster`, `osc_paths`, `channel_order`, `fade_ramp`, `mcp_coverage`, `mcp_undo`, `osc_replay`, `qlab_export`, `tcp_target`, `tracking`, `edge_cases`, `network_threads`, `unattended` | pass. There is no IPv6 in the container, so `edge_cases` used IPv4 for its IPv6 socket |
| `pair_check`, every case | pass. The case "processing" failed first, when several JACK servers ran side by side and it had no device; alone it passes |
| `session_roundtrip` | passes without a device. With 64 channels open, only the two numbers of active channels differ, since the fixture was made without a device |
| `mcp_replay` | differs from its reference only in the path of the temporary folder |
| `cue_order` | passes 3 times of 4 (network-D2) |
| `press_layer_check` | 18 of 21. "linked" (the wheel over an EQ graph) and "seat" fail with the press layer of before these changes too, and the earlier audit had 19 of 21. "typing" (a value field is open and boxed after a press) is not settled, see below |
| Own runs | reverbs that the list does not count (state-D1); edits and undo of an assistant at a following computer; the depth of the SOFA search tree |

**The open question in `press_layer_check`.** On the Inputs and Clusters tabs the value field had closed again before the test looked, in all four complete runs of beta79. With only `PressLayer.h` put back to its beta78 state it was open on both tabs in one run and closed on the Clusters tab in another. Drawing one of these tabs takes about two seconds in this Debug build without a graphics card, longer than the test's fixed wait of 450 ms, and the order of the two decides. By reading, what pair-C30 added to the press layer only listens to a field and cannot close one. So this looks like the test and not the app. To settle it: on a computer with a screen, press a value on the Inputs tab and see that its field stays open.

**Not run:** the four GitHub builds other than Linux's, and the release jobs; the Windows installers and the Linux archive; GPU renders; sanitizers; `midi_snapshot_check` (needs a Windows MIDI driver); `tracking_protocols_check` (needs PowerShell); `RENDER_UI`; the CPU load of audio-C1 and the timing of audio-C16; any listening; any real device. STEREO_COUNTS and PAIR_COUNTED are not tests of their own.

**Not looked at:** the GPU kernels for audio-C26 (a reflection that glides after standing still); an assistant's undo of a change of sampler set (network-C6).

## 9. A verdict for each fix

"By" says what the verdict rests on: a self-test in capitals, a driver of `control-replay` in code type, or reading. **Neighbour open** means that the finding itself is mended and a case next to it is not.

### launch

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| launch-C1 | Started on a computer with no display, the app crashes at once, also with --unattended | Holds | `linux_check` |  |
| launch-C2 | On a computer with no display, the first message box crashes the app, once the known crash at launch is fixed | Holds | `linux_check` |  |
| launch-C3 | Several launches that open no show say nothing, neither on the screen nor in the log | Holds | read, LAUNCH_OPTIONS | A show folder counts as a show; macOS keeps its ten-second rule. |
| launch-C4 | Linux: a show opened from the file manager while the app is still starting is lost without a message | Holds | `linux_check` |  |

### state

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| state-C1 | Storing when the show was never opened in this session replaces the show on disk with the empty default ... | Holds | SHOW_FILES |  |
| state-C2 | After an input is added or deleted and the app is closed without Store, the show no longer opens at an ... | Holds | SHOW_FILES |  |
| state-C3 | An output deleted but not stored with Store Complete Config is back at the next launch, on another hardware output | **Holds, neighbour open** | SHOW_FILES, own run | Inputs, outputs and effects are right. Reverbs are not looked at: **state-D1**. |
| state-C4 | A snapshot recalled, or a show opened, while an AutomOtion movement runs loses its position: the input ends ... | Holds | read | The recall wins for the inputs in its scope. Opening a show drops every movement, effects included, and the drop writes no position. |
| state-C5 | A speaker added after another was taken out of the middle of the list is patched past the interface's last ... | Holds | read, CHANNEL_ORDER |  |
| state-C6 | Reload Input Config after deleting an input, or "Load anyway" on a mismatched show, puts every input after the ... | Holds | SHOW_FILES |  |
| state-C7 | Saving a show into a new folder leaves its impulse response, samples, SOFA files and snapshots behind without ... | Holds | SHOW_FILES |  |
| state-C8 | Recalling a snapshot made before an input was added switches off and resets that input's sends to the effects | Holds | SHOW_FILES |  |
| state-C9 | After the output count was lowered on a rearranged list, one click on a mute of the Inputs tab erases the mutes ... | Holds | read, MUTES_PERSIST |  |
| state-C10 | If channels are moved or deleted while the Snapshot Scope window is open, its choices are saved for other ... | Holds | read |  |
| state-C11 | On Linux, exporting a configuration under a name with a dot in it cuts the name there, and so replaces an ... | Holds | `linux_check` |  |
| state-C12 | A snapshot whose name was typed with a space at the end cannot be recalled by OSC, QLab or Go.dot | Holds | read |  |
| state-C13 | On macOS and Linux, a snapshot or scope template whose name starts with "~" has its backups written outside the ... | Holds | SHOW_FILES | Backups and the copy of a show: a name with `~` stays in the folder. |
| state-C14 | On Linux a save on a full disk leaves empty backup files that count as good, and Reload Complete Config. Backup ... | **Holds, neighbour open** | `linux_check` | The newest set that can be read is used. The set is found again by its place in the list after the question: **state-D2**. |
| state-C15 | Opening a show whose system.xml is missing writes the previous show's system configuration into it at quit | Holds | SHOW_FILES |  |
| state-C16 | An AI assistant's undo reaches into the show that is open now with changes it made in the previous one | Holds | `mcp_undo`, read |  |
| state-C17 | When the show's folder is not reachable, unsaved patch edits are dropped at quit without a line in the log | Holds | SHOW_FILES |  |
| state-C18 | After another folder is chosen with Select Project Folder, the window title goes on naming the previous show, ... | Holds | read |  |
| state-C19 | When no project folder is open, an assistant that stores a snapshot is told that the name is unusable, although ... | Holds | read |  |

### audio

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| audio-C1 | On Intel processors, inputs that go to digital silence cost up to 17 times the CPU of inputs with sound, and a ... | Holds | offline-render, read | All workers, pools and the callback have the guard, `ReverbReturnProcessor` too. The CPU load was not measured again. |
| audio-C2 | Pressing Start with no audio device open crashes the app if processing has run before in the session and the ... | Holds | DEVICE_LOSS, read | Both halves: the rings are checked, and a start without a device waits for one. |
| audio-C3 | A sample previewed, or a pad touched, while processing is off plays on the PA as soon as processing is started; ... | Holds | read |  |
| audio-C4 | With the CPU Input Buffer algorithm and a device buffer of about 35 ms or more (2048 at 44.1 or 48 kHz, ... | Holds | spatcore tests, offline-render |  |
| audio-C5 | On Intel processors, a route that is muted or switched off while processing runs costs about 6 times the CPU of ... | Holds | spatcore tests, offline-render |  |
| audio-C6 | With the CPU algorithms, muting or unmuting an input, or switching an output on or off, clicks: the level goes ... | Holds | spatcore tests, offline-render |  |
| audio-C7 | One NaN sample on one input makes every speaker output NaN until the audio device is restarted; Stop and Start ... | Holds | read | A row that is not finite is cleared before anything reads it, and it is logged. It covers hardware inputs, sampler, stereo and effect returns. |
| audio-C8 | The loop guard does not catch short sounds: in a loop of effect channels with a gain above 1, a click or a drum ... | Holds | spatcore tests |  |
| audio-C9 | When the audio interface disappears during a show, the screen says nothing and goes on showing 'Processing: ... | **Holds, neighbour open** | DEVICE_LOSS | Holds when the output goes. When a separate input interface goes: **audio-D1**. |
| audio-C10 | After the interface was lost during a show, the next launch without the interface opens the substitute output ... | Holds | DEVICE_LOSS |  |
| audio-C11 | With a JACK server that has gone, opening or reloading a show crashes the app, even if processing never ran | Holds | `linux_check` |  |
| audio-C12 | At Start, the speakers first play the last 45 to 55 ms of what was playing at the last Stop, at full level, ... | Holds | spatcore tests, read | Direct sound, effects and headphones. The GPU pipeline restarts from silence by the same call, read only. |
| audio-C13 | The binaural monitor goes silent after a change of buffer size, sample rate or device made while processing is ... | Holds | read |  |
| audio-C14 | At device rates below 40 kHz, an EQ band set above half the sample rate becomes unstable and sends full-scale ... | Holds | spatcore tests | All three filters, the floor reflection shelf included. The limit is 0.46 of the rate. |
| audio-C15 | Switching an EQ band back on plays a burst of what was in it when it was switched off, even in complete silence | Holds | spatcore tests | Also when the whole EQ is switched on again, which the proposed fix missed. |
| audio-C16 | The headphones come out up to three audio blocks late, another amount each time they are switched on while ... | Holds | read | Not timed here. |
| audio-C17 | With SOFA files that give the ear delays in the Data.Delay table per direction, sounds come from the wrong side ... | Holds | spatcore tests | A table that puts the ears more than 3 ms apart is left out, and the status says so. |
| audio-C18 | A snapshot recall holds the app up while it reads every sampler file again and redraws every gradient map, ... | Holds | read | The evaluator keeps a digest of the shapes and the stage it has drawn; a new evaluator draws. |
| audio-C19 | A sampler set starts again at its first cell whenever any snapshot is recalled and at every step of the set's ... | Holds | read |  |
| audio-C20 | Path Mode follows a drawn path at 50 to 80 % of the speed of the hand, whatever the speed limit, and the source ... | Holds | spatcore tests |  |
| audio-C21 | With Path Mode, the rest of a drawn path outlives what replaces it: a cue's position is reached only after the ... | **Holds, neighbour open** | spatcore tests | Holds. The same class still counts with the computer's clock: **network-D1**. |
| audio-C22 | With the Random shape, turning an LFO phase down throws the source by up to the full amplitude at every degree | Holds | read |  |
| audio-C23 | In a Shared Position cluster, an audio-triggered movement, or a movement while one member is tracked, takes ... | Holds | `shared_cluster` |  |
| audio-C24 | The rule "one device block later after the third late block" does not cover a GPU reverb: a GPU that keeps ... | **In part** | read | Closed by a line in the change log, as the earlier Status says. See section 6. |
| audio-C25 | With the CPU convolution reverb, a Trim at or past the end of the IR file is ignored when it is set, and leaves ... | Holds | spatcore tests | One function for the CPU and the GPU. At least 0.1 s is always left. |
| audio-C26 | With floor reflections on and the CPU algorithms, the reflection of a source that is moved once after standing ... | Holds | offline-render, read | Both CPU workers. The GPU kernels were not looked at for this. |
| audio-C27 | At the first Start, and after every device restart or change of channel count, a muted effect channel is heard ... | Holds | spatcore tests (the chain), read |  |
| audio-C28 | After the audio device is reopened, its dropouts are missing from the session log until there are more of them ... | Holds | read |  |
| audio-C29 | A SOFA file whose lowest measurement is empty or NaN makes the headphone output NaN, and the SOFA mode stays ... | Holds | spatcore tests |  |
| audio-C30 | If a Lightpad's split is switched while a finger is on the pad, the input keeps moving after the finger is ... | Holds | read | No Lightpad here. |
| audio-C31 | A SOFA file with odd distances or an odd sampling rate can load for ever, and no other SOFA file can be loaded ... | Holds | spatcore tests |  |
| audio-C32 | A SOFA file that cannot be used is accepted without a message: the menu shows the new file while the headphones ... | Holds | read |  |
| audio-C33 | A finger that stays on the Lightpad while a show is opened moves the new show's input, when the zone belongs to ... | Holds | read | No Lightpad here. |
| audio-C34 | When a touched Lightpad zone is given to another input, the finger moves that input too, and the sampler note ... | Holds | read | No Lightpad here. |
| audio-C35 | A pad struck while the previous cell still sounds cuts it at once, without its out time, which gives a click | Holds | read |  |
| audio-C36 | A Random LFO switched on for the first time does not move anything during its whole first period | Holds | read |  |
| audio-C37 | Relative movements that stay add up without a limit and store positions far outside the 50 m the parameter allows | Holds | read |  |
| audio-C38 | Switching an input's sampler on while AutomOtion moves it does not stop the movement: the input leaves the ... | Holds | read |  |
| audio-C39 | The Sampler tab's Preview is silent for a set whose Level mapping is turned to '-' | Holds | read |  |
| audio-C40 | An input whose Tracking button is on cannot be moved by AutomOtion even when tracking is switched off for the ... | Holds | read |  |
| audio-C41 | While processing runs, about one press in ten on the Sampler tab's Preview puts the button back to 'Preview' at ... | Holds | read |  |

### gui

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| gui-C1 | With a Stream Deck, opening the Clusters tab leaves the deck on another cluster than the one on screen: the one ... | Holds | read | No Stream Deck here. |
| gui-C2 | When channels are moved, deleted or added while their tab is on screen, the Stream Deck goes on editing the old ... | Holds | read | No Stream Deck here. |
| gui-C3 | When the input selected on the hidden Inputs tab is deleted, the Stream Deck page of the tab on screen changes ... | Holds | read | No Stream Deck here. |
| gui-C4 | If the Wizard of OutZ is left open while outputs are rearranged, Apply puts the array on other speakers than ... | Holds | read |  |
| gui-C5 | After the effect on screen is deleted, or a fresh session renumbers, the EQ graph shows the curve of another ... | Holds | read |  |
| gui-C6 | In the Effects Matrix, Enter switches the send on when the level field has just closed by itself, or when Enter ... | Holds | read | Enter is ignored for a second after the field has closed, and a held key switches nothing. |
| gui-C7 | On the Sampler tab, pressure mapping edits of a set are lost when a cell is then added to the set with ... | Holds | read |  |
| gui-C8 | Dragging several inputs on the Map makes sources jump by twice their X or Y when one of them has Flip X or Flip ... | Holds | read |  |
| gui-C9 | Cluster gestures on the Map treat the position constraints the wrong way round: dragging a barycentre ignores ... | Holds | read |  |
| gui-C10 | After an input is dragged to another place in the channel list, the Clusters tab goes on showing and moving the ... | Holds | read, CHANNEL_LIST |  |
| gui-C11 | When the first input of a cluster with a stored order leaves it, the Map leads the cluster with another input ... | Holds | read |  |
| gui-C12 | Two fingers on one Lightpad zone: when the first one lifts, the note of the second is cut and the second finger ... | Holds | read | Touches are kept per finger. No Lightpad here. |
| gui-C13 | The Lightpad split stored in a show is not applied when the show is opened: the Setup window shows the pad as ... | Holds | read |  |
| gui-C14 | After a show of the same size but another order is opened, the Level Meter window keeps the old numbers, and ... | **In part** | read | The labels are right. The moment of wrong routing is as it was. See section 6. |
| gui-C15 | After effects are moved, the OSC address in the status bar for an input's effect sends names another effect | Holds | read |  |
| gui-C16 | A send level being typed on the Inputs tab is written to another effect when the effects are rearranged meanwhile | Holds | read |  |
| gui-C17 | A typed level with a space or a long dash after or for the minus is read as positive and sets the level to 0 dB | Holds | spatcore tests |  |
| gui-C18 | After Pause All and then Stop All, the Pause All button goes on saying 'Resume All', and the next press meant ... | Holds | read |  |
| gui-C19 | Pressing Delete while a corner, the rotation handle or a gradient handle of a gradient-map shape is dragged ... | Holds | read |  |
| gui-C20 | A drag on the Map ends, and the selection is lost, whenever a gradient shape or a sampler set of any input is ... | Holds | read |  |
| gui-C21 | If the Stream Deck comes unplugged while a dial is held down, that dial works as if it were pressed after it is ... | Holds | read | No Stream Deck here. |
| gui-C22 | Changing the Stream Deck's brightness at the moment its cable comes out can crash the app | Holds | read | No Stream Deck here. |
| gui-C23 | With another 3Dconnexion device connected, for example a CadMouse or a keyboard, the app can open that one, and ... | Holds | read | No 3Dconnexion device here. A system that does not say the usage lets the device through. |
| gui-C24 | On the Outputs tab, the Tab key in the name field skips outputs or stays on the same one when the output ... | Holds | read |  |

### pair

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| pair-C1 | An unattended launch that waits for its show's folder opens that show later over whatever is there by then: ... | Holds | `unattended`, `pair_check` |  |
| pair-C2 | A backup whose operator pressed Take over because the main was off gives the show back, unasked, when the main ... | Holds | PAIR, `pair_check`, read |  |
| pair-C3 | Network settings that reach the other computer are stored there and never applied: after a takeover the backup ... | Holds | `pair_check`, read |  |
| pair-C4 | A patch changed on the main after the two have linked does not reach the backup, and both say "same show" | Holds | `pair_check`, read |  |
| pair-C5 | A main that comes back and follows takes the backup's own audio patch, although the backup was told to keep a ... | Holds | PAIR, `pair_check`, read |  |
| pair-C6 | With the backup on its own patch, moving an input in the list on the main shifts the backup's input patch: the ... | Holds | PAIR, `pair_check`, read |  |
| pair-C7 | After the backup has taken a show with other channels, one patch edit or one single-section Store on the main ... | Holds | PAIR, `pair_check`, read |  |
| pair-C8 | What adds or removes a piece at the following computer is undone within two seconds (map and gradient shapes, ... | **Holds, neighbour open** | `pair_check`, own run | Shapes, sets and targets are refused with a message, and a recall goes up. A MIDI note that reaches both computers recalls twice: **pair-D1**. |
| pair-C9 | With two addresses given for the main (two network paths), losing the first path still makes two mains, ... | Holds | PAIR, `pair_check`, read |  |
| pair-C10 | A main restarted while its backup carries the show can come back as a second main, because a controller's ... | Holds | PAIR, `pair_check`, read |  |
| pair-C11 | A slip in the address field of the Redundancy section erases the address without a word, breaks a linked pair, ... | Holds | PAIR, `pair_check`, read |  |
| pair-C12 | With a third computer set as backup of the same main, the real backup cannot link again after any break | Holds | PAIR, `pair_check`, read |  |
| pair-C13 | `/wfs/pair/takeOver` in an OSC bundle is never acted on by the computer that follows, the one it is meant for, ... | Holds | PAIR, `pair_check`, read |  |
| pair-C14 | `/wfs/pair/keep` sent to both computers of two mains lets the network's timing decide which one keeps the show, ... | Holds | PAIR, `pair_check`, read |  |
| pair-C15 | At the first link the main's snapshot files replace the backup's files of the same name with no copy kept, so ... | Holds | PAIR, `pair_check`, read |  |
| pair-C16 | A show that arrives on the backup during a timed fade stops that fade there: the source stays where it was on ... | Holds | PAIR, `pair_check`, read |  |
| pair-C17 | The UDP and TCP receive ports are treated as the show's: changing the port on the backup changes it in the ... | Holds | PAIR, `pair_check`, read |  |
| pair-C18 | The tablet's sampler pads do not work on the backup when they were set up on the main: the pad mode, the ... | Holds | PAIR, `pair_check`, read |  |
| pair-C19 | An impulse response imported at the following computer's screen silences the main's IR reverb: the name goes ... | Holds | PAIR, `pair_check`, read |  |
| pair-C20 | With a backup linked, an input whose sampler set is changed by a cue can be put back to the set's base place on ... | Holds | PAIR, `pair_check`, read |  |
| pair-C21 | A snapshot written to Go.dot from the second seat makes a new Go.dot cue each time it is stored and exported ... | Holds | PAIR, `pair_check`, read |  |
| pair-C22 | A backup that has processed once in the session and has lost its audio device tells the main that it is ... | **In part** | `pair_check`, read | A start that fails is refused and the main hears "no". Nothing on the main's screen says so: **pair-D2**. |
| pair-C23 | Typing the backup's address on a main that is already linked to it makes both computers send until an operator ... | Holds | PAIR, `pair_check`, read |  |
| pair-C24 | A backup that took over because there was no main goes back to 'waiting' and stops sending to its targets when ... | Holds | PAIR, `pair_check`, read |  |
| pair-C25 | A message whose copy reaches the backup later than the main's record of it is acted on twice if a takeover ... | Holds | PAIR, `pair_check`, read |  |
| pair-C26 | With the link on a cable of its own, steps and commands from a controller running on the main's own computer ... | Holds | PAIR, `pair_check`, read |  |
| pair-C27 | Hand over is accepted when the other computer is known to act on nothing, and then nobody sends | Holds | PAIR, `pair_check`, read |  |
| pair-C28 | Two computers both set as Main both send and are never told; the "same role" alarm cannot appear between two ... | **In part** | PAIR, `pair_check`, read | Two mains are told. Two backups are not. See section 6. |
| pair-C29 | A main that cannot open its link port says so only in the session log; the screen shows an ordinary "Main - alone" | Holds | read | `cannotListen` is an alarm of its own, on the screen. |
| pair-C30 | A field in which the caret was left is reported to the other computer as held for as long as its value is moved ... | Holds | `pair_check` (presses), read | One check of `press_layer_check` is not settled, see section 8. |
| pair-C31 | Turning the wheel over the joystick or the Z slider of the Inputs tab boxes the position fields although ... | Holds | `pair_check` (presses), read | One check of `press_layer_check` is not settled, see section 8. |
| pair-C32 | The operator at the second seat is never told that a QLab export ended, done or failed, when it takes more than ... | Holds | PAIR, `pair_check`, read |  |
| pair-C33 | What Go.dot answers to a small cue asked at the second seat is on that screen for about 50 ms, then replaced by ... | Holds | PAIR, `pair_check`, read |  |
| pair-C34 | A backup that starts tells its main wrong ports until its show is open (no OSCQuery, and the default UDP port), ... | Holds | PAIR, `pair_check`, read |  |

### network

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| network-C1 | When the computer's clock is set back while the app runs, nothing goes out to the OSC targets and the tablets ... | **Holds, neighbour open** | read | The OSC limiter, heartbeat and Go.dot timers only go forward now. Others do not: **network-D1**. |
| network-C2 | A tablet or a UDP target given by name is looked up once: when its address changes, the app goes on sending to ... | **Holds, neighbour open** | read, `two_tablets` | Holds in the app. The DAW Master has the same fault: **plugin-D1**. |
| network-C3 | A tablet that puts an input into a Shared Position cluster, moves the height of a member, or drags past the ... | Holds | `two_tablets` |  |
| network-C4 | A UDP or TCP receive port typed in the Network tab is shown and saved but not opened: the app goes on listening ... | Holds | read |  |
| network-C5 | When QLab stops answering, or this computer stops sending, part-way through an export, the app still ends with ... | Holds | `qlab_export`, read | QLab's stand-in only. |
| network-C6 | On a single computer, a position sent together with a change of sampler set is lost: the input goes to the ... | Holds | read, VALUE_GATES | The assistant's undo of a set change was not tried. |
| network-C7 | Switching a gradient-map layer on or off over OSC changes the switch on the screen and not the sound | Holds | read |  |
| network-C8 | A TCP target that accepts and closes at once is still tried many times a second while the app has much to send ... | Holds | `tcp_target` |  |
| network-C9 | A tablet whose app was restarted hears no more changes of input 1, which it shows, but those of the input it ... | Holds | `two_tablets` |  |
| network-C10 | Many OSC messages that cannot be acted on are still dropped without a word in the log: a channel that does not ... | Holds | `edge_cases`, spatcore tests |  |
| network-C11 | When QLab does not answer, a snapshot load cue ends without a message, and a sampler set or LFO preset cue is ... | Holds | `qlab_export`, read | QLab's stand-in only. |
| network-C12 | Quitting while an export to two QLabs is looking up the name of one on a DNS server that does not answer ends ... | Holds | `qlab_export`, read | QLab's stand-in only. |

### plugin

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| plugin-C1 | With the main given by name in the DAW Master, Connect fails when the main is off and its name no longer ... | **Holds, neighbour open** | plugin link test | Holds. A name that was found once is never looked up again: **plugin-D1**. |
| plugin-C2 | The DAW Master stays at "Handshaking" and never moves to the backup when the main stops answering between the ... | Holds | plugin link test, read |  |

### mcp

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| mcp-C1 | When an assistant is asked to change the decay, the algorithm, the post EQ or the wet level of one reverb, it ... | Holds | generator tests, `mcp_coverage` |  |
| mcp-C2 | An assistant can still mute a channel on every speaker without being asked for a confirmation, in four ways | Holds | MCP_SURFACE, read | All four ways ask now: single mute, row, macros, effect. Switching an output off asks by itself. |
| mcp-C3 | After an AI change that cannot be undone, or after outputs or effects were moved or deleted, "undo the last AI ... | **In part** | `mcp_undo`, read | What was stepped over is named on success. Not when the undo then fails: **mcp-D1**. |
| mcp-C4 | An assistant's undo of a mute is refused after an output was added, with a wrong reason, and stays in the way ... | Holds | `mcp_undo`, read |  |
| mcp-C5 | output_delete, effect_delete and input_delete remove the highest-numbered channel when the id they are given is ... | Holds | `mcp_undo`, read |  |
| mcp-C6 | mcp_undo_last_ai_change takes back the OLDEST change in the assistant's history, and every later one of the ... | Holds | `mcp_undo`, read |  |
| mcp-C7 | When an operator changes the same parameter on several channels the assistant had set, the assistant is told of ... | Holds | `mcp_undo`, read |  |
| mcp-C8 | network_targets_list gives no protocol name for a QLab or a Go.dot target | Holds | read |  |

### build

| ID | What it was | Verdict | By | Note |
|---|---|---|---|---|
| build-C1 | The Windows installers neither bring nor check for the Visual C++ runtime, so on a computer without it the app ... | Holds | read | Windows installers were not built. |
| build-C2 | The assistant is told an OSC address for 526 parameters, and the app refuses 122 of them as "not an address of ... | Holds | `osc_paths` |  |
| build-C3 | The status bar shows OSC addresses that the app refuses: the post EQ of the reverb without its band, and five ... | Holds | `osc_paths` |  |
| build-C4 | The assistant is told that the gradient map parameters do not affect the sound, although one of them can take a ... | Holds | generator tests |  |
| build-C5 | 22 rows of WFS-UI_input.csv have their help text one column too far left, so the assistant's gradient map tools ... | Holds | generator tests |  |
| build-C6 | The output EQ's Q is documented, and offered to the assistant, up to 20, but the app stops at 10; the bounds ... | Holds | `audit_param_bounds`, read | 0 drifts. |
| build-C7 | A change of the assistant's vocabulary file does not reach the tool manifest: the generator says "up-to-date" ... | Holds | generator tests |  |
| build-C8 | Texts for the assistant name tools and controls that do not exist, and say that effect numbers have no gaps | Holds | read |  |
| build-C9 | The help card and the README say that critical AI actions stay allowed for 10 minutes; they close after 5 | Holds | read |  |
| build-C10 | uninstall.sh of the Linux app archive does not know --user and --system, and without an argument it reports a ... | Holds | read, script only | The archive was not built or installed here. |
| build-C11 | Installing a Linux archive over an older one leaves GPU plugins that the new archive does not have, and the app ... | Holds | read, script only | The archive was not built or installed here. |
| build-C12 | A Linux package made without GPU plugins shows raw text keys and has no assistant tools when it is started by ... | Holds | read, script only | The archive was not built or installed here. |
| build-C13 | The Linux menu entry does not start the app when the home folder has a space in its path | Holds | read, script only | The archive was not built or installed here. |
| build-C14 | The Windows release job does not notice when the libraries that its plugins need are missing from the installer | Holds | read | The release job was not run. |


## 10. Details

### pair-D1: A MIDI note that reaches both computers of a pair recalls its snapshot twice on the one that leads

`Source/MainComponent.cpp:24705`, `:21852`, `:18380`, `:18005`. Since: beta79, with the fix of pair-C8.

- **Mechanism:** a snapshot recalled at the screen of the computer that follows now goes up as a command, and the leader recalls it. The note's path goes through the same function (`recallSnapshotByName (pending, true)`), and only OSC is kept out of the passing up. The MIDI input is not held back while following. With the controller on both computers, the leader recalls for its own note and then again for the follower's command. The second recall does not know that it came from MIDI.
- **Trigger:** a main and a backup, linked, one MIDI source that feeds both (the usual set-up for a backup), a snapshot with a note.
- **Effect:** the app is held up twice. A second undo step appears. A movement or a timed fade that the same cue or the next one has started on the leader in between is stopped by the second recall, because recalls win over movements since state-C4. Before beta79 both recalled for themselves.
- **Check:** read. There is no MIDI in the container.
- **Fix:** in the timer, take the pending note and drop it with a log line while `status.linked && state == following`. See the decision in section 2.
- **Before fixing:** do not drop it in `recallSnapshotByName`, or the button of the same row stops working at the second seat. The note that is waiting when the follower takes over should count, or be dropped with a word: the leader may not have got it.
- **Not verified:** two real computers with one controller.

### state-D1: A reverb deleted without Store Complete Config comes back at the next opening, and nothing says so

`Source/Parameters/WFSFileManager.cpp:4589` (`applyReverbsSection`), `Source/Parameters/ShowFileLists.h`. Since: older; the case next to state-C3.

- **Mechanism:** the number of reverbs is in `system.xml` and the reverbs are in `reverbs.xml`. `ShowFileLists` compares the two for inputs, outputs and effects, keeps the stored list at an auto-save, and says what differs. Reverbs are in none of its lists. The load merges every `<Reverb>` of the file and then sets the count to what came out.
- **Trigger:** lower the number of reverbs, and quit or use Store System Config. Or raise it: the new nodes come back with their default settings.
- **Check:** run. A show with 1 reverb in `system.xml` and 3 in `reverbs.xml` opens with 3, without a line in the log, and quitting writes `reverbChannels="3"`.
- **Fix:** a fourth list, `ShowFileLists::reverbs()`, `noteListsThatDiffer` in `applyReverbsSection`, and the reverb count among what the auto-save leaves as it is on disk. A case in `ShowFilesSelfTest.h`.
- **Before fixing:** reverbs have a count and no list of numbers, so the comparison is between two counts. An older show whose `reverbs.xml` is missing must stay quiet.

### audio-D1: When the input is an interface of its own and goes, the app names the output as lost and offers no way to go on

`Source/MainComponent.cpp:19408` (`isTheChosenDevice`), `:19484` (`watchAudioDevice`). Since: beta79, the case next to audio-C9.

- **Mechanism:** the name that is followed is the output's, and the input's only when there is no output. When the separate input goes, the device closes, the output is called lost, and opening it again fails as long as the input is missing. The strip on the screen offers to go on with a substitute, not without the input.
- **Trigger:** two interfaces, one for the input and one for the output (seen in the code for Windows; on macOS not followed through), and the input's comes unplugged.
- **Effect:** the message sends the operator to the wrong cable. Sampler cells and reverbs that could still play on a good output are silent until a device is chosen by hand.
- **Check:** read. It was not tried with the made-up devices of `WFS_TEST_DEVICE_LOSS`, which have one name for both.
- **Fix:** compare both names, say which of them is missing, and offer "go on without input".
- **Not verified:** what Windows and macOS do in this case with real interfaces.

### pair-D2: When the other computer loses its audio interface, or refuses to start, this one's screen says nothing

`Source/MainComponent.cpp:17180`, `:17915`, `:16646`, `Source/Network/Pair/PairManager.h:138`. Since: beta78, what is left of pair-C22.

- **Mechanism:** the follower tells its device, its dropouts and its load twice a second. The leader stores them and nothing reads them. A refused start is written to the log. `/wfs/pair/peerProcessing` goes to "no", for a controller that reads it. None of the nine alarms is about the other computer's sound.
- **Trigger:** the backup's interface goes during a show.
- **Effect:** the main says "same show", and a takeover then would be silent. The backup's own screen says it, where nobody may be looking. The change log ("A backup that lost its audio device says so", line 92) reads as if the main said it.
- **Check:** read; `pair_check` shows the refusal arriving.
- **Fix:** an alarm of its own when this computer processes and the other one says for more than about three seconds that it does not, with the device's name when there is one.
- **Before fixing:** a follower whose processing was switched off by hand, or that is taking a show with other channels, also says "no". The first is worth saying in other words, the second is not.

### network-D1: Setting the computer's clock back still stops a few small things until it has caught up

`spatcore/dsp/InputSpeedLimiter.h:360`, `Source/MainComponent.cpp:3138` and `:25039`, `Source/gui/LevelMeterWindow.h:21`, `Source/gui/NetworkTab.h:192`, `Source/gui/SamplerSubTab.h:694`, `Source/Accessibility/TTSManager.h:126`. Since: older; the cases next to network-C1.

- **Mechanism:** network-C1 replaced the clock by a counter in the sending to OSC targets and in the heartbeats. These places still compare times of day.
- **Effect:** a path drawn in Path Mode loses its points until a new drag starts, and one recorded from a tablet is not ended, so that a cue does not clear it. Peaks stay on the meters. The long press for a network reset, the sampler's play mark and the spoken messages wait.
- **Trigger:** a show computer whose clock is corrected while the app runs.
- **Check:** read.
- **Fix:** `juce::Time::getMillisecondCounter()` with unsigned subtraction, as in `OSCRateLimiter.cpp`.

### network-D2: A delay's tap pattern and a tap time sent in separate datagrams can now and then leave the delay on its own taps

`Source/Network/OSCManager.cpp:3385`, `Source/Parameters/WFSValueTreeState.cpp:2618`. Since: older.

- **Mechanism:** by reading, writing a tap time takes the delay off its pattern, and the order of the two is put right only inside one batch of received messages. Two datagrams that fall into two batches are taken one by one.
- **Check:** `cue_order`, case "a delay sent its pattern and a tap time plays the pattern": got 0, wanted 1, once in four runs, on a loaded computer. That the batch boundary is the reason was not proved.
- **Fix:** keep the order rule for a short time across batches, or ask for both in one bundle and say so in the OSC map.
- **Before fixing:** run the case many times under load first, to see the failure and its batches in the log.

### plugin-D1: The DAW Master never looks up again a processor's name that it found once

`Plugin/Source/Master/MasterProcessor.cpp:589` (`lookForMissing`). Since: older; the case next to plugin-C1 and network-C2.

- **Mechanism:** a name is kept to be looked up only while it has no address. Once found it is emptied.
- **Trigger:** the main or the backup is given by name and gets another address while the DAW runs.
- **Effect:** the plugin goes on with the old address until Connect is pressed again. The app does look again since network-C2.
- **Check:** read.
- **Fix:** keep the name, and look again every 20 seconds while that processor does not answer.

### state-D2: Reload Complete Config. Backup can load another set than the one it asked about

`Source/gui/SystemConfigTab.h:4651`. Since: beta79, with the fix of state-C14.

- **Mechanism:** the newest set that can be read is found by its place in the list, then a question may be open for as long as the operator likes, then the set at that place is loaded. A save in between puts a new set first.
- **Trigger:** a Store from a tablet, an assistant or the other computer of a pair while the question is on the screen.
- **Check:** read.
- **Fix:** find the place again by the file's name when the answer comes.

### mcp-D1: An assistant's undo that steps over changes and then fails does not say what it stepped over

`Source/Network/MCP/tools/UndoTools.h:72`. Since: beta79, what is left of mcp-C3.

- **Mechanism:** the names are in the reply of an undo that works, and of one that finds nothing. When the change it arrives at has been overwritten since (`stale_target`), the reply names that one alone.
- **Effect:** the assistant may tell the operator that the last change cannot be undone, when it speaks of an older one.
- **Check:** read.
- **Fix:** add `stepped_over` to the failure too.

### tools-D1: The touch self-test passes and is reported as failed

`WFS_TEST_TOUCH_INJECT` in `Source/MainComponent.cpp`, `run_selftest.py`. Since: older.

- **Mechanism:** the runner waits for a line "SELF-TEST RESULT". This test prints each of its checks and not that line.
- **Check:** run. All checks pass, the runner returns 1.
- **Fix:** print the line, as the others do.
