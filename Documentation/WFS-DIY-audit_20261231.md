# WFS-DIY: audit of beta76 to beta78, and of edge cases in the rest of the code (2026-12-31)

`main` @ `7468c86` (after v1.0.0beta78), spatcore @ `8145022`, JUCE 9.0.6 @ `654bdbc`. Follows `WFS-DIY-audit_20261227.md`, which ended at `8569f78`. **Nothing in the code was changed by the audit itself;** what has been fixed since is under Status, in section 1.

Two parts:

- **What changed since then:** pull requests #32 to #41, that is beta76, beta77, beta78 and the unreleased commits, with spatcore `6f3e6d7`..`8145022`. The largest piece is the main and backup pair, which no written audit had covered.
- **Edge cases in the rest of the code:** project files, movements and sampler, controllers, the audio engine and the effects, build and packages.

**For the session that makes the fixes:** start with section 2. It has the decisions to take, the order, and the fixes that do harm when made alone. In section 9, read "Before fixing" under each entry: the second reader often found that the obvious fix is incomplete.

## 1. Summary

**158 findings: 17 High, 61 Medium, 80 Low. No Critical.** 59 came with the changes audited here, 34 of them with the pair. The rest is older, much of it in code that earlier audits had listed as not covered.

What matters most:

- **A show can be lost by following the app's own advice (state-C1, state-C2).** Add an input, quit without Store: the show no longer opens unattended. Opened by hand, a dialog says "Cancel and store the complete config once". Doing that writes the empty default session over the show. Reload Complete Config. Backup brings it back, once.
- **The app crashes at launch on Linux with no display (launch-C1).** The changelog of beta78 lists this as fixed.
- **The pair is not ready for a show.** Its link is sound: thousands of random orders of cuts, restarts and commands never left it without a sender for good. But the two computers can say "same show" while the backup has another patch (pair-C4, C6) or still sends to the old network targets (pair-C3), and there are ways in which one takes over the other's show or files unasked (pair-C1, C2, C5, C7, C8).
- **Digital silence can overload the computer (audio-C1).** On Intel, inputs that go to exact zeros after sound cost up to 17 times the CPU. In a test with ten inputs on 32 speakers held to two cores, a third of the blocks had holes. The change that cures it was decided in August ("9c") and never made.
- **Start can play old sound on the PA (audio-C3, audio-C12)**, and crashes the app when the audio device has gone (audio-C2).

**Recent fixes:** most hold. Section 6 lists the 21 fixes and promises that do not, or that leave a neighbouring case open.

Security findings are not in this file. They are reported to the maintainer separately.

### Status: what has been fixed since

2026-12-31 and 2027-01-01, branch `fix/audit-2026-12-31` in the app and in spatcore. **All 158 are fixed**, four of them in part (below). What changed for a user is in the change log.

- **Decided by the maintainer:** a recall wins over a movement (state-C4); a substitute output is held silent until somebody agrees (audio-C9); shape edits are refused at the computer that follows, to be carried later, and a snapshot recalled there goes up as a command (pair-C8); the mute clicks were cured together with audio-C1, C4 and C5 (audio-C6).
- **Taken as suggested, not asked:** a show whose files list different channels opens, and the log and the status bar say so (state-C3); a backup waits 400 ms with `/wfs/pair/keep` (pair-C14).
- **On the Linux computer, 2027-01-01:** launch-C1, launch-C2, launch-C4, state-C11, state-C14, build-C10 to build-C14, and audio-C11 with a JACK server that goes. The new driver `linux_check.py` fails on the code of before for launch-C1, launch-C4 and state-C14, and passes now; launch-C2 could not be reached before, audio-C11 was fixed already. `uninstall.sh` also goes on when sudo is refused, and leaves the udev rules when another installation is there. The offline-render references of Linux are up to date: on the old code the computer gave the old ones bit for bit.
- **Fixed otherwise than proposed:**
  - pair-C28: a main that is alone looks whether its peer's address listens on the link's port, instead of saying hello.
  - audio-C16: both parts, the newest block at a start and the slow shrink (after 5 s in which the extra blocks were not needed).
  - audio-C23: the tracked member goes along, as on the Map.
- **Closed with less than the finding describes:**
  - audio-C24: the change log says that the rule is for reverbs on the CPU. A GPU reverb that keeps answering late still leaves a hole each time.
  - pair-C28: two computers both set as backup are not told; each says that it waits.
  - mcp-C3: an undo still steps over what cannot be undone, and now names it.
  - gui-C14: the labels are right. The moment of wrong routing when a show of the same size but another order is opened during processing (read by both readers, never heard) is as it was.
- **The fixes were read again** the same day by three readers who had not written them, one part of the code each. They found 23 defects in them, all fixed. The one that mattered: an interface that is listed and does not open was tried over and over without a pause (audio-C9; now `WFS_TEST_DEVICE_LOSS`). Because of what the two computers of a pair now compare, a main and its backup have to be updated together: the link's version is 2.
- **Not tried by hand:** a real interface pulled out during a show (tried with a made-up one), a Stream Deck, a Lightpad, a Space Mouse beside another 3Dconnexion device, tablets, QLab and Go.dot (their stand-ins only), a DAW, two real computers as a pair, listening. The Windows installers compile, and the runtime check was run on a computer that has the runtime; the installation of the runtime itself was not.

## 2. Order of work

### Decisions for the maintainer

| | Question | Suggestion |
|---|---|---|
| state-C4 | A snapshot is recalled while AutomOtion moves the input. Which wins? The help card says a movement wins over position edits; it does not mention recalls. | The recall, for the inputs whose position is in its scope, and only from the recall itself. Opening a show stops every movement in any case. |
| state-C3 | `system.xml` and `outputs.xml` disagree about the outputs. Ask, refuse, or say so? | Open the show and say so in the log and the status bar. Refusing would leave a backup computer without a show. Ask only when somebody is at the screen. |
| pair-C8 | Map shapes, gradient shapes, sampler sets and targets edited at the following computer are undone. Carry them, or refuse them? | Refuse with a message now; carry them later. A snapshot recalled there should go up as a command. |
| pair-C14 | `/wfs/pair/keep` sent to both computers lets timing decide. | Keep the plain command (the tablet needs it). A backup that gets it waits a few hundred milliseconds and leaves it if the main has kept meanwhile. |
| audio-C9 | The interface disappears during a show and JUCE opens the built-in output. Play on through it? | Hold it silent until the operator agrees, and say it on the screen. |
| audio-C6 | Mutes click on the CPU algorithms at buffers from 256 samples up. The cure changes the offline-render baselines. | Do it together with audio-C1, C4 and C5, since the same lines change. |

### Fixes that do harm when made alone

- **audio-C1 without audio-C4.** Flush-to-zero on the worker threads alone, which is how "9c" is worded, makes the workers skip muted routes, and then audio-C4 (a source that drifts back for minutes) appears at every buffer size instead of only above 35 ms. Reset the two smoothers in the skip branch in the same change.
- **pair-C3 without pair-C17.** Once network settings that come from the other computer are applied, each change of a target also moves the receive port to the partner's. Take the ports out of what is mirrored first.
- **audio-C2: do not put the Processing button back to OFF** when there is no device. The launch retries and the pair rely on the request staying on. Guard the reverb engine, start nothing, and say it.
- **audio-C25: do not limit the trim to the last sample** as the GPU version does. The CPU reverb then plays the dry input. Leave at least 0.1 s, or load the silent response.
- **audio-C15: `reset()` in `setParameters()` is not enough.** Switching a speaker's whole EQ off and on still gives the full burst. The bank has to clear a channel that goes from off to on.
- **launch-C2: a message box must not answer 0** when there is no display. In the channel list question, 0 is the first button, "Load anyway".
- **mcp-C3: do not refuse** when the newest record cannot be undone. That blocks the undo again, which mcp-B2 had mended. Say in the reply what was stepped over.

### Order

1. **state-C1, state-C2, state-C3, state-C6, pair-C7.** One cause: `system.xml` is written alone while the other files have another channel list. Keep the lists, counts and patch rows of the file on disk when they differ from the live ones. Ask before Store when the show in the folder was never opened, and correct the text of the dialog.
2. **launch-C1 with launch-C2.** A few lines.
3. **Start and Stop:** audio-C2, audio-C3, audio-C12, then audio-C11.
4. **The CPU workers in one change:** audio-C1, C4, C5, and C6 if wanted. Add the reverb return mix in the audio callback to the places for flush-to-zero: there it hits the callback itself, with every algorithm.
5. **The pair, before anybody relies on it:** who follows (pair-C2, C10 and C24 are all about when a computer counts as having acted); what is applied (pair-C3 with C17 and network-C4); the patch (pair-C4, C5, C6); the late show at launch (pair-C1); then pair-C8, C9, C12 and C15. pair-C15 is one call: make a backup before a snapshot file is replaced.
6. **The Stream Deck:** gui-C1, C2 and C3 are three missing synchronisations.
7. state-C4 once decided, network-C6 (it also mends most of pair-C20), network-C1, mcp-C1.
8. The other Mediums, then the Lows. build-C7 comes before build-C2 to C8: without it a corrected vocabulary does not reach the tool manifest.

## 3. High

"Since": the version that brought it. "Older" is before `8569f78`; "gap" means that it is listed as fixed or promised.

| ID | Since | Where | Issue |
|---|---|---|---|
| launch-C1 | gap, beta78 | `Source/Main.cpp:376` | Started on a computer with no display, the app crashes at once, also with --unattended |
| state-C1 | older | `Source/gui/SystemConfigTab.h:4536` | Storing when the show was never opened in this session replaces the show on disk with the empty default session, and one of the app's own dialogs tells the operator to do that |
| state-C2 | older; closed at an unattended launch since beta78 | `Source/MainComponent.cpp:18612` | After an input is added or deleted and the app is closed without Store, the show no longer opens at an unattended launch, and an attended one asks the question of state-C1 |
| state-C3 | beta77 | `Source/Parameters/WFSFileManager.cpp:4354` | An output deleted but not stored with Store Complete Config is back at the next launch, on another hardware output |
| state-C4 | older | `Source/Automation/AutomOtionProcessor.h:1118` | A snapshot recalled, or a show opened, while an AutomOtion movement runs loses its position: the input ends where the old movement was going |
| audio-C1 | older; decided as 9c, not done | `spatcore/wfs/InputBufferProcessor.h:297` | On Intel processors, inputs that go to digital silence cost up to 17 times the CPU of inputs with sound, and a larger show drops out |
| audio-C2 | older | `Source/MainComponent.cpp:20218` | Pressing Start with no audio device open crashes the app if processing has run before in the session and the show has a reverb node |
| audio-C3 | older | `Source/MainComponent.cpp:23148` | A sample previewed, or a pad touched, while processing is off plays on the PA as soon as processing is started; so does a sample that was playing at Stop |
| gui-C1 | older | `Source/MainComponent.cpp:950` | With a Stream Deck, opening the Clusters tab leaves the deck on another cluster than the one on screen: the one with the number of the last selected input or output |
| pair-C1 | beta78 | `Source/Main.cpp:442` | An unattended launch that waits for its show's folder opens that show later over whatever is there by then: over the main's show on a backup, or over a running engine |
| pair-C2 | beta78 | `Source/Network/Pair/PairManager.h:333` | A backup whose operator pressed Take over because the main was off gives the show back, unasked, when the main is switched on |
| pair-C3 | beta78 | `Source/gui/NetworkTab.h:4683` | Network settings that reach the other computer are stored there and never applied: after a takeover the backup sends to the old targets and does not receive the tracking |
| pair-C4 | beta78 | `Source/Network/Pair/PairTreeMirror.h:165` | A patch changed on the main after the two have linked does not reach the backup, and both say "same show" |
| pair-C5 | beta78 | `Source/MainComponent.cpp:16628` | A main that comes back and follows takes the backup's own audio patch, although the backup was told to keep a patch of its own |
| pair-C6 | beta78 | `Source/Parameters/WFSValueTreeState.cpp:4117` | With the backup on its own patch, moving an input in the list on the main shifts the backup's input patch: the inputs between the two places get their neighbour's hardware input |
| pair-C7 | beta78 | `Source/MainComponent.cpp:17697` | After the backup has taken a show with other channels, one patch edit or one single-section Store on the main leaves the backup with a show folder that no longer opens |
| pair-C8 | beta78 | `Source/Network/Pair/PairTreeMirror.h:352` | What adds or removes a piece at the following computer is undone within two seconds (map and gradient shapes, sampler sets, network targets), and a snapshot recalled there leaves a mix of two scenes on both computers |

## 4. Medium

| ID | Since | Where | Issue |
|---|---|---|---|
| pair-C9 | beta78 | `Source/Network/Pair/PairManager.h:943` | With two addresses given for the main (two network paths), losing the first path still makes two mains, although the second path works |
| pair-C10 | beta78 | `Source/Network/Pair/PairManager.h:333` | A main restarted while its backup carries the show can come back as a second main, because a controller's message reaches it before the backup dials |
| pair-C11 | beta78 | `Source/gui/RedundancyPanel.h:421` | A slip in the address field of the Redundancy section erases the address without a word, breaks a linked pair, and leaves a main that any computer may link to |
| pair-C12 | beta78 | `Source/Network/Pair/PairLink.h:365` | With a third computer set as backup of the same main, the real backup cannot link again after any break |
| pair-C13 | beta78 | `Source/Network/Pair/PairGate.h:251` | `/wfs/pair/takeOver` in an OSC bundle is never acted on by the computer that follows, the one it is meant for, and nothing says so there |
| pair-C14 | beta78 | `Source/Network/Pair/PairSeat.h:207` | `/wfs/pair/keep` sent to both computers of two mains lets the network's timing decide which one keeps the show, and the other one's live state is then replaced |
| pair-C15 | beta78 | `Source/MainComponent.cpp:17746` | At the first link the main's snapshot files replace the backup's files of the same name with no copy kept, so work done on the backup before linking is gone for good |
| pair-C16 | beta78 | `Source/Network/OSCParameterRamper.h:103` | A show that arrives on the backup during a timed fade stops that fade there: the source stays where it was on the way until the main has been at rest for a second or two, then jumps |
| pair-C17 | beta78 | `Source/Network/Pair/PairTreeMirror.h:177` | The UDP and TCP receive ports are treated as the show's: changing the port on the backup changes it in the main's show, and the main stops listening on its own port at the next change of a network setting |
| pair-C18 | beta78 | `Source/Network/Pair/PairTreeMirror.h:165` | The tablet's sampler pads do not work on the backup when they were set up on the main: the pad mode, the sampler master switch and the pad-to-input assignment are never sent nor compared |
| pair-C19 | beta78 | `Source/gui/ReverbTab.h:4561` | An impulse response imported at the following computer's screen silences the main's IR reverb: the name goes up, the file does not, and neither computer says so |
| pair-C20 | beta78 | `Source/MainComponent.cpp:19370` | With a backup linked, an input whose sampler set is changed by a cue can be put back to the set's base place on the main: the position the cue sends 25 to 40 ms later is overwritten by the backup |
| pair-C21 | beta78 | `Source/MainComponent.cpp:17540` | A snapshot written to Go.dot from the second seat makes a new Go.dot cue each time it is stored and exported again, and the cue already in the show keeps the old values |
| pair-C22 | beta78 | `Source/MainComponent.h:157` | A backup that has processed once in the session and has lost its audio device tells the main that it is processing, so nobody learns that the backup is silent |
| network-C1 | older | `spatcore/control/osc/OSCRateLimiter.cpp:229` | When the computer's clock is set back while the app runs, nothing goes out to the OSC targets and the tablets lose their heartbeat until the clock has caught up again |
| network-C2 | beta76 | `Source/Network/OSCConnection.cpp:89` | A tablet or a UDP target given by name is looked up once: when its address changes, the app goes on sending to the old one, and only switching Tx off and on helps |
| network-C3 | older | `Source/Network/OSCManager.cpp:1665` | A tablet that puts an input into a Shared Position cluster, moves the height of a member, or drags past the stage limit is not told where the inputs really went, and shows them in the wrong place |
| network-C4 | older | `Source/gui/NetworkTab.h:4852` | A UDP or TCP receive port typed in the Network tab is shown and saved but not opened: the app goes on listening on the old port until a target is edited or the show is opened again, and nothing says so |
| network-C5 | older; the change of seat beta78 | `Source/Network/OSCManager.cpp:7702` | When QLab stops answering, or this computer stops sending, part-way through an export, the app still ends with "QLab export complete" and the full number of cues |
| network-C6 | older | `Source/MainComponent.cpp:19370` | On a single computer, a position sent together with a change of sampler set is lost: the input goes to the set's base place instead of the place the cue gave it |
| network-C7 | older | `Source/Network/OSCManager.cpp:3790` | Switching a gradient-map layer on or off over OSC changes the switch on the screen and not the sound |
| plugin-C1 | beta78 | `Plugin/Source/Master/MasterProcessor.cpp:311` | With the main given by name in the DAW Master, Connect fails when the main is off and its name no longer resolves, even though the backup is there and sending; no move reaches the backup |
| mcp-C1 | older | `tools/mcp/wfs_codegen_config.py:534` | When an assistant is asked to change the decay, the algorithm, the post EQ or the wet level of one reverb, it changes them for all reverbs, and the answer and the AI history name only that one |
| launch-C2 | older | `Source/gui/WfsLookAndFeel.h:509` | On a computer with no display, the first message box crashes the app, once the known crash at launch is fixed |
| audio-C4 | beta76 | `spatcore/wfs/InputBufferProcessor.h:450` | With the CPU Input Buffer algorithm and a device buffer of about 35 ms or more (2048 at 44.1 or 48 kHz, DirectSound's 2560), a source that is muted, moved and unmuted plays from its old place and drifts to the new one over minutes |
| audio-C5 | older; Output Off since beta77 | `Source/MainComponent.cpp:23268` | On Intel processors, a route that is muted or switched off while processing runs costs about 6 times the CPU of one that plays, from about 5 s after the mute |
| audio-C6 | older; Output On/Off since beta77 | `Source/MainComponent.cpp:23067` | With the CPU algorithms, muting or unmuting an input, or switching an output on or off, clicks: the level goes down or up in steps of one device buffer, 19 % of the signal at 512 samples and 57 % at 2048 |
| audio-C7 | older | `Source/MainComponent.cpp:19804` | One NaN sample on one input makes every speaker output NaN until the audio device is restarted; Stop and Start does not help |
| audio-C8 | older | `spatcore/effects/LoopGuard.h:398` | The loop guard does not catch short sounds: in a loop of effect channels with a gain above 1, a click or a drum hit grows without limit and the guard never trips, or trips very late |
| audio-C9 | older | `Source/MainComponent.cpp:18857` | When the audio interface disappears during a show, the screen says nothing and goes on showing 'Processing: ON', and the sound does not come back when the interface does |
| audio-C10 | older | `Source/MainComponent.cpp:25150` | After the interface was lost during a show, the next launch without the interface opens the substitute output with no warning and no further try, and quitting then forgets the interface for good |
| audio-C11 | older | `Source/MainComponent.cpp:20549` | With a JACK server that has gone, opening or reloading a show crashes the app, even if processing never ran |
| audio-C12 | older | `Source/MainComponent.cpp:20256` | At Start, the speakers first play the last 45 to 55 ms of what was playing at the last Stop, at full level, however long ago that was |
| audio-C13 | older | `Source/MainComponent.cpp:22592` | The binaural monitor goes silent after a change of buffer size, sample rate or device made while processing is stopped, until processing is switched on and off again |
| audio-C14 | older | `spatcore/dsp/OutputEQBiquadFilter.h:103` | At device rates below 40 kHz, an EQ band set above half the sample rate becomes unstable and sends full-scale values and infinity to the speaker |
| audio-C15 | older | `spatcore/dsp/OutputEQBiquadFilter.h:61` | Switching an EQ band back on plays a burst of what was in it when it was switched off, even in complete silence |
| audio-C16 | older | `Source/DSP/BinauralProcessor.h:161` | The headphones come out up to three audio blocks late, another amount each time they are switched on while processing runs, or after an interruption |
| audio-C17 | older | `spatcore/binaural/SofaLoader.h:153` | With SOFA files that give the ear delays in the Data.Delay table per direction, sounds come from the wrong side in the headphones, because the delays are taken as seconds although they are in samples |
| audio-C18 | older | `Source/MainComponent.cpp:21547` | A snapshot recall holds the app up while it reads every sampler file again and redraws every gradient map, which is noticed with blurred shapes or many samples |
| audio-C19 | older | `Source/Sampler/SamplerData.h:207` | A sampler set starts again at its first cell whenever any snapshot is recalled and at every step of the set's Level, position or pressure controls; each of those steps also reads all the input's files from disk again |
| audio-C20 | older | `spatcore/dsp/InputSpeedLimiter.h:166` | Path Mode follows a drawn path at 50 to 80 % of the speed of the hand, whatever the speed limit, and the source stands still at every second step |
| audio-C21 | older | `spatcore/dsp/InputSpeedLimiter.h:120` | With Path Mode, the rest of a drawn path outlives what replaces it: a cue's position is reached only after the old path has been walked to its end, and switching Max Speed off and on again sends the source back along the old path |
| audio-C22 | older | `Source/DSP/LFOAxis.h:73` | With the Random shape, turning an LFO phase down throws the source by up to the full amplitude at every degree |
| audio-C23 | older | `Source/Automation/AutomOtionProcessor.h:1053` | In a Shared Position cluster, an audio-triggered movement, or a movement while one member is tracked, takes some members away from the shared point; the next edit of any member throws them back in one step |
| state-C5 | beta77 | `Source/Helpers/OutputAutoPatch.h:48` | A speaker added after another was taken out of the middle of the list is patched past the interface's last output, and is silent, although the hardware output just freed is there |
| state-C6 | older | `Source/Parameters/WFSFileManager.cpp:4303` | Reload Input Config after deleting an input, or "Load anyway" on a mismatched show, puts every input after the re-created one on its neighbour's hardware input |
| state-C7 | older | `Source/gui/SystemConfigTab.h:4517` | Saving a show into a new folder leaves its impulse response, samples, SOFA files and snapshots behind without saying so, and the convolution reverb goes silent as soon as the folder is picked |
| state-C8 | older | `Source/Parameters/EffectsSnapshotScope.h:295` | Recalling a snapshot made before an input was added switches off and resets that input's sends to the effects |
| gui-C2 | beta77; inputs older | `Source/Controllers/DialsAndButtons/pages/InputsTabPages.h:86` | When channels are moved, deleted or added while their tab is on screen, the Stream Deck goes on editing the old place: another channel than the one shown |
| gui-C3 | older | `Source/MainComponent.cpp:2775` | When the input selected on the hidden Inputs tab is deleted, the Stream Deck page of the tab on screen changes to that number, and the dials edit another output than the one shown |
| gui-C4 | beta77 | `Source/gui/OutputArrayHelperWindow.cpp:1556` | If the Wizard of OutZ is left open while outputs are rearranged, Apply puts the array on other speakers than the starting output it shows |
| gui-C5 | beta77 | `Source/gui/effects/EffectsModulePanel.h:1421` | After the effect on screen is deleted, or a fresh session renumbers, the EQ graph shows the curve of another channel while its handles write to the one selected |
| gui-C6 | Unreleased | `spatcore/ui/sends/SendMatrixComponent.cpp:181` | In the Effects Matrix, Enter switches the send on when the level field has just closed by itself, or when Enter is pressed twice |
| gui-C7 | older | `Source/gui/SamplerSubTab.h:1788` | On the Sampler tab, pressure mapping edits of a set are lost when a cell is then added to the set with Ctrl+click, or the set is renamed |
| gui-C8 | older | `Source/gui/MapTab.h:1114` | Dragging several inputs on the Map makes sources jump by twice their X or Y when one of them has Flip X or Flip Y on |
| gui-C9 | older | `Source/gui/MapTab.h:1595` | Cluster gestures on the Map treat the position constraints the wrong way round: dragging a barycentre ignores constraints that are on, and pinching or turning pulls inputs whose constraints are off back inside the stage |
| gui-C10 | older | `Source/gui/ClustersTab.h:3110` | After an input is dragged to another place in the channel list, the Clusters tab goes on showing and moving the inputs that used to be in those places |
| gui-C11 | older | `Source/gui/MapTab.h:3627` | When the first input of a cluster with a stored order leaves it, the Map leads the cluster with another input than the Clusters tab, the LFO and the store do |
| gui-C12 | the cut note older, the dead finger beta76 | `spatcore/controllers/lightpad/LightpadManager.h:433` | Two fingers on one Lightpad zone: when the first one lifts, the note of the second is cut and the second finger does nothing any more |
| gui-C13 | older | `Source/MainComponent.cpp:2413` | The Lightpad split stored in a show is not applied when the show is opened: the Setup window shows the pad as split, but it works as one zone |
| build-C1 | older | `Installer/WFS-DIY-Installer.iss:53` | The Windows installers neither bring nor check for the Visual C++ runtime, so on a computer without it the app does not start after a successful installation |

## 5. Low

| ID | Since | Where | Issue |
|---|---|---|---|
| pair-C23 | beta78 | `Source/Network/Pair/PairManager.h:272` | Typing the backup's address on a main that is already linked to it makes both computers send until an operator chooses |
| pair-C24 | beta78 | `Source/Network/Pair/PairManager.h:228` | A backup that took over because there was no main goes back to 'waiting' and stops sending to its targets when its Redundancy settings are changed |
| pair-C25 | beta78 | `Source/Network/Pair/PairGate.h:193` | A message whose copy reaches the backup later than the main's record of it is acted on twice if a takeover falls in between |
| pair-C26 | beta78 | `Source/Network/Pair/PairManager.h:634` | With the link on a cable of its own, steps and commands from a controller running on the main's own computer are acted on a second time at takeover (the last half second of them) |
| pair-C27 | beta78 | `Source/Network/Pair/PairSeat.h:200` | Hand over is accepted when the other computer is known to act on nothing, and then nobody sends |
| pair-C28 | beta78 | `Source/Network/Pair/PairManager.h:760` | Two computers both set as Main both send and are never told; the "same role" alarm cannot appear between two real apps |
| pair-C29 | beta78 | `Source/Network/Pair/PairLink.h:350` | A main that cannot open its link port says so only in the session log; the screen shows an ordinary "Main - alone" |
| pair-C30 | beta78 | `Source/gui/PressLayer.h:767` | A field in which the caret was left is reported to the other computer as held for as long as its value is moved from outside, so it cannot be pressed there |
| pair-C31 | beta78 | `Source/gui/InputsTab.h:549` | Turning the wheel over the joystick or the Z slider of the Inputs tab boxes the position fields although nothing moves |
| pair-C32 | beta78 | `Source/MainComponent.cpp:17890` | The operator at the second seat is never told that a QLab export ended, done or failed, when it takes more than 30 seconds, which is about 160 cues |
| pair-C33 | beta78 | `Source/MainComponent.cpp:17890` | What Go.dot answers to a small cue asked at the second seat is on that screen for about 50 ms, then replaced by "WFS-DIY is declared in Go.dot" |
| pair-C34 | beta78 | `Source/MainComponent.cpp:17180` | A backup that starts tells its main wrong ports until its show is open (no OSCQuery, and the default UDP port), and the main passes them to Go.dot at once |
| network-C8 | gap, beta76 | `Source/Network/OSCConnection.cpp:508` | A TCP target that accepts and closes at once is still tried many times a second while the app has much to send (the network-B10 fix does not hold) |
| network-C9 | older | `Source/Network/OSCManager.cpp:2584` | A tablet whose app was restarted hears no more changes of input 1, which it shows, but those of the input it had selected before |
| network-C10 | older | `Source/Network/OSCManager.cpp:3640` | Many OSC messages that cannot be acted on are still dropped without a word in the log: a channel that does not exist, a channel number sent as text, incomplete cluster messages, 64-bit numbers |
| network-C11 | gap, beta76 | `Source/MainComponent.cpp:720` | When QLab does not answer, a snapshot load cue ends without a message, and a sampler set or LFO preset cue is said to be created |
| network-C12 | beta76 | `Source/Network/OSCManager.cpp:7584` | Quitting while an export to two QLabs is looking up the name of one on a DNS server that does not answer ends in an abort |
| plugin-C2 | beta78 | `Plugin/Source/Master/MasterProcessor.cpp:538` | The DAW Master stays at "Handshaking" and never moves to the backup when the main stops answering between the first reply and the opening of the WebSocket |
| audio-C24 | beta77 | `spatcore/reverb/ReverbEngine.h:1499` | The rule "one device block later after the third late block" does not cover a GPU reverb: a GPU that keeps answering late leaves a hole each time, for as long as the show lasts, and the change log does not say so |
| audio-C25 | older | `spatcore/reverb/ReverbIRAlgorithm.h:200` | With the CPU convolution reverb, a Trim at or past the end of the IR file is ignored when it is set, and leaves the reverb silent, without a word in the log, the next time the show is opened |
| audio-C26 | older | `Source/MainComponent.cpp:21313` | With floor reflections on and the CPU algorithms, the reflection of a source that is moved once after standing still can glide to its new delay for as long as the source had stood still |
| audio-C27 | older | `Source/MainComponent.cpp:22609` | At the first Start, and after every device restart or change of channel count, a muted effect channel is heard for about 45 ms, and the others play without their effects |
| audio-C28 | older | `Source/MainComponent.cpp:23105` | After the audio device is reopened, its dropouts are missing from the session log until there are more of them than before |
| audio-C29 | older | `ThirdParty/libmysofa/src/hrtf/loudness.c:51` | A SOFA file whose lowest measurement is empty or NaN makes the headphone output NaN, and the SOFA mode stays broken after a good set is chosen again |
| audio-C30 | older | `spatcore/controllers/lightpad/LightpadManager.h:81` | If a Lightpad's split is switched while a finger is on the pad, the input keeps moving after the finger is lifted and does not stop |
| audio-C31 | older | `ThirdParty/libmysofa/src/hrtf/neighbors.c:121` | A SOFA file with odd distances or an odd sampling rate can load for ever, and no other SOFA file can be loaded until the app is restarted |
| audio-C32 | older | `Source/MainComponent.cpp:26388` | A SOFA file that cannot be used is accepted without a message: the menu shows the new file while the headphones play the previous set |
| audio-C33 | gap, beta76 | `spatcore/controllers/lightpad/LightpadManager.h:141` | A finger that stays on the Lightpad while a show is opened moves the new show's input, when the zone belongs to the same place in both shows |
| audio-C34 | older | `spatcore/controllers/lightpad/LightpadManager.h:118` | When a touched Lightpad zone is given to another input, the finger moves that input too, and the sampler note of the first input is not ended |
| audio-C35 | older | `Source/Sampler/SamplerEngine.h:391` | A pad struck while the previous cell still sounds cuts it at once, without its out time, which gives a click |
| audio-C36 | older | `Source/DSP/LFOAxis.h:73` | A Random LFO switched on for the first time does not move anything during its whole first period |
| audio-C37 | older | `Source/Automation/AutomOtionProcessor.h:1318` | Relative movements that stay add up without a limit and store positions far outside the 50 m the parameter allows |
| audio-C38 | older | `Source/Automation/AutomOtionProcessor.h:1080` | Switching an input's sampler on while AutomOtion moves it does not stop the movement: the input leaves the set's base position at once and ends at the movement's destination |
| audio-C39 | older | `Source/MainComponent.cpp:850` | The Sampler tab's Preview is silent for a set whose Level mapping is turned to '-' |
| audio-C40 | older | `Source/Automation/AutomOtionProcessor.h:1331` | An input whose Tracking button is on cannot be moved by AutomOtion even when tracking is switched off for the whole show, and the status bar says that tracking is active on it |
| audio-C41 | older | `Source/gui/SamplerSubTab.h:656` | While processing runs, about one press in ten on the Sampler tab's Preview puts the button back to 'Preview' at once although the cell plays, so it can no longer be stopped with it |
| state-C9 | beta77 | `Source/gui/InputsTab.h:8324` | After the output count was lowered on a rearranged list, one click on a mute of the Inputs tab erases the mutes kept for the outputs that went, so those outputs play that input when they come back |
| state-C10 | older; effects beta77 | `Source/gui/snapshots/SnapshotSession.h:469` | If channels are moved or deleted while the Snapshot Scope window is open, its choices are saved for other channels than the ones it shows |
| state-C11 | older | `Source/gui/SystemConfigTab.h:4811` | On Linux, exporting a configuration under a name with a dot in it cuts the name there, and so replaces an earlier export without a question |
| state-C12 | older | `Source/gui/snapshots/SnapshotSession.h:242` | A snapshot whose name was typed with a space at the end cannot be recalled by OSC, QLab or Go.dot |
| state-C13 | older | `spatcore/control/state/XmlPersistence.cpp:126` | On macOS and Linux, a snapshot or scope template whose name starts with "~" has its backups written outside the show, or cannot be stored over at all |
| state-C14 | older | `spatcore/control/state/XmlPersistence.cpp:126` | On Linux a save on a full disk leaves empty backup files that count as good, and Reload Complete Config. Backup then has nothing it can load |
| state-C15 | older | `Source/Parameters/WFSFileManager.cpp:940` | Opening a show whose system.xml is missing writes the previous show's system configuration into it at quit |
| state-C16 | older | `Source/MainComponent.cpp:21384` | An AI assistant's undo reaches into the show that is open now with changes it made in the previous one |
| state-C17 | older | `Source/MainComponent.cpp:18611` | When the show's folder is not reachable, unsaved patch edits are dropped at quit without a line in the log |
| state-C18 | older | `Source/MainComponent.cpp:20954` | After another folder is chosen with Select Project Folder, the window title goes on naming the previous show, also after Store has written into the new folder |
| state-C19 | older | `Source/gui/snapshots/SnapshotSession.h:742` | When no project folder is open, an assistant that stores a snapshot is told that the name is unusable, although the name is fine |
| gui-C14 | older; outputs beta77 | `Source/gui/LevelMeterWindow.h:491` | After a show of the same size but another order is opened, the Level Meter window keeps the old numbers, and its Solo button solos another input than the number above it |
| gui-C15 | beta77 | `Source/gui/InputEffectSendsSubTab.h:306` | After effects are moved, the OSC address in the status bar for an input's effect sends names another effect |
| gui-C16 | Unreleased | `Source/gui/InputEffectSendsSubTab.h:306` | A send level being typed on the Inputs tab is written to another effect when the effects are rearranged meanwhile |
| gui-C17 | older | `spatcore/ui/TypedValue.h:51` | A typed level with a space or a long dash after or for the minus is read as positive and sets the level to 0 dB |
| gui-C18 | older | `Source/gui/InputsTab.h:3127` | After Pause All and then Stop All, the Pause All button goes on saying 'Resume All', and the next press meant as a pause does not pause |
| gui-C19 | older | `Source/GradientMap/GradientMapEditor.h:2945` | Pressing Delete while a corner, the rotation handle or a gradient handle of a gradient-map shape is dragged goes on resizing the next shape |
| gui-C20 | older | `Source/gui/MapTab.h:5456` | A drag on the Map ends, and the selection is lost, whenever a gradient shape or a sampler set of any input is removed, a snapshot recall included |
| gui-C21 | older | `spatcore/controllers/streamdeck/StreamDeckManager.h:482` | If the Stream Deck comes unplugged while a dial is held down, that dial works as if it were pressed after it is plugged in again, until it is pressed once |
| gui-C22 | older | `spatcore/controllers/streamdeck/StreamDeckDevice.h:218` | Changing the Stream Deck's brightness at the moment its cable comes out can crash the app |
| gui-C23 | older | `spatcore/controllers/spacemouse/SpaceMouseDevice.h:107` | With another 3Dconnexion device connected, for example a CadMouse or a keyboard, the app can open that one, and the Space Mouse then does nothing |
| gui-C24 | beta77 | `Source/gui/OutputsTab.h:606` | On the Outputs tab, the Tab key in the name field skips outputs or stays on the same one when the output numbers have gaps |
| launch-C3 | beta78 | `Source/Main.cpp:461` | Several launches that open no show say nothing, neither on the screen nor in the log |
| launch-C4 | older | `Source/Helpers/ShowHandover.h:35` | Linux: a show opened from the file manager while the app is still starting is lost without a message |
| mcp-C2 | gap, beta76 | `Source/Network/MCP/tools/MuteTools.h:131` | An assistant can still mute a channel on every speaker without being asked for a confirmation, in four ways |
| mcp-C3 | older | `Source/Network/MCP/MCPUndoEngine.cpp:828` | After an AI change that cannot be undone, or after outputs or effects were moved or deleted, "undo the last AI change" takes back an older, unrelated change instead |
| mcp-C4 | beta76 | `Source/Network/MCP/MCPUndoEngine.cpp:792` | An assistant's undo of a mute is refused after an output was added, with a wrong reason, and stays in the way of every earlier undo |
| mcp-C5 | beta77; inputs older | `Source/Network/MCP/tools/ChannelLifecycleTools.h:674` | output_delete, effect_delete and input_delete remove the highest-numbered channel when the id they are given is not a valid number, and that cannot be undone |
| mcp-C6 | older | `Source/Network/MCP/tools/UndoTools.h:140` | mcp_undo_last_ai_change takes back the OLDEST change in the assistant's history, and every later one of the same channel and group, when the client sends record_index as null or as text |
| mcp-C7 | older | `Source/Network/MCP/MCPUndoEngine.cpp:710` | When an operator changes the same parameter on several channels the assistant had set, the assistant is told of the last one only |
| mcp-C8 | older | `Source/Network/MCP/tools/NetworkTargetTools.h:25` | network_targets_list gives no protocol name for a QLab or a Go.dot target |
| build-C2 | older | `tools/mcp/wfs_codegen_config.py:27` | The assistant is told an OSC address for 526 parameters, and the app refuses 122 of them as "not an address of this app", among them the master level, the stage and every binaural, ADM, tracking and network setting |
| build-C3 | older | `Source/gui/ReverbTab.h:2208` | The status bar shows OSC addresses that the app refuses: the post EQ of the reverb without its band, and five addresses that do not exist |
| build-C4 | older | `tools/mcp/wfs_codegen_config.py:238` | The assistant is told that the gradient map parameters do not affect the sound, although one of them can take a source down by 92 dB, and its filter for floor reflections finds nothing |
| build-C5 | older | `Documentation/WFS-UI_input.csv:132` | 22 rows of WFS-UI_input.csv have their help text one column too far left, so the assistant's gradient map tools have lost their units and the meaning of their numbers |
| build-C6 | older | `Documentation/WFS-UI_output.csv:37` | The output EQ's Q is documented, and offered to the assistant, up to 20, but the app stops at 10; the bounds audit says there is no drift |
| build-C7 | older | `spatcore/tools/codegen/generate_mcp_tools.py:1280` | A change of the assistant's vocabulary file does not reach the tool manifest: the generator says "up-to-date" and keeps the old one |
| build-C8 | older; effect numbers beta77 | `spatcore/control/mcp/MCPPromptRegistry.cpp:108` | Texts for the assistant name tools and controls that do not exist, and say that effect numbers have no gaps |
| build-C9 | older | `Resources/lang/en.json:3533` | The help card and the README say that critical AI actions stay allowed for 10 minutes; they close after 5 |
| build-C10 | older | `tools/linux/build-app-tarball.sh:465` | uninstall.sh of the Linux app archive does not know --user and --system, and without an argument it reports a removal that did not happen after a system-wide installation |
| build-C11 | older | `tools/linux/build-app-tarball.sh:367` | Installing a Linux archive over an older one leaves GPU plugins that the new archive does not have, and the app loads them |
| build-C12 | older | `tools/linux/build-app-tarball.sh:363` | A Linux package made without GPU plugins shows raw text keys and has no assistant tools when it is started by its name in a terminal |
| build-C13 | older | `tools/linux/build-app-tarball.sh:310` | The Linux menu entry does not start the app when the home folder has a space in its path |
| build-C14 | older | `.github/workflows/release.yml:135` | The Windows release job does not notice when the libraries that its plugins need are missing from the installer |

## 6. Recent fixes and promises that do not hold

| Item | Said | What is left | Here |
|---|---|---|---|
| beta78 | "A launch on a computer that reports no display at all no longer reads a display that is not there" | The window that holds the main component still reads it | launch-C1 |
| beta78 | Edits made at either computer reach the other one | Network settings arrive and are not applied; pieces added or removed at the second seat are undone | pair-C3, pair-C8 |
| beta78 (plan, decision 3) | The backup takes the main's patch, and the main is told when the two differ | Only with the next whole show; nobody is told | pair-C4 |
| beta76, network-B10 | A TCP target that closes at once is tried less and less often | Not when messages are sent in bursts: about two tries a second on average | network-C8 |
| beta76, network-B8 | A misspelt or incomplete OSC message is refused in the log | Missing channels, channels sent as text, doubles and several families are still dropped without a word | network-C10 |
| beta76, network-B3 | A QLab that does not answer is reported | Only for snapshot exports, and only if it is silent from the first question on | network-C5, network-C11 |
| beta76, mcp-B6 | An assistant asks before any mute that leaves the channel on no output | Four ways round it | mcp-C2 |
| beta76, gui-B3 | A finger still on the Lightpad moves nothing after a show load | It does when the zone has the same place in both shows | audio-C33 |
| beta76, audio-N4 | A muted route keeps the delay of its geometry | At buffers of 35 ms and more it plays from the old place after the unmute | audio-C4 |
| audio-N3 | A step after a rest does not glide for as long as the rest was | It does for the floor reflection | audio-C26 |
| audio-N1 | A filter starts again after a value that is not finite | The air absorption shelf of each route does not | audio-C7 |
| audio-R5 | No old reverb tail at the next Start | The direct sound and the effect returns still play what they held | audio-C12 |
| audio-R8 | Level changes do not click | The direct path does, on the CPU algorithms | audio-C6 |
| state-N9 | A recall leaves what was added since alone | Not the sends of a new input to the effects | state-C8 |
| s5-state-6 | A snapshot scope stays with its channels | Not while the Scope window is open | state-C10 |
| re-audit R6 | A name that starts with "~" is safe | Not for the backup of the file | state-C13 |
| gui-R13 | Clusters outside the stage are not pulled back in | Turning and scaling on the Map still do it | gui-C9 |
| gui-N12 | Delete during a drag does not go on with the next shape | It does in the gradient map editor | gui-C19 |
| network-R24 | Documented OSC addresses are received or corrected | 122 addresses given to the assistant and five in the status bar are refused | build-C2, build-C3 |
| s5-state-7, s5-mcp-2 | Listed as fixed | The output EQ's Q is still documented up to 20; the assistant is still told of the last change only | build-C6, mcp-C7 |

## 7. Checked and found right

**The pair's link**

- A random walk with the real `PairManager.h` (6000 runs of up to 12 cuts, kills, restarts, freezes and commands, the counter's wrap at 49.7 days included) always ended with one sending and one following, or with both saying "two mains". Never with nobody sending for good.
- At a takeover, every message is acted on exactly once when the two copies arrive within 3 ms (about 150 runs of each kind).
- About 930,000 damaged frames through the parsers under the address sanitizer, and about 24,000 into the running app: no error. Paths that lead out of the show's folder are refused.
- The app under the thread sanitizer with five pair cases: no race in the new code but one in JUCE's socket, when it is closed while the writer uses it.
- 411 to 428 parameters set on the main, then on the backup: the same on the other side, nothing sent back.

**Sound**

- The rule for late reverb blocks on the CPU, the changes of impulse response under load, and the reverb on time again after a hold-up: they hold at blocks of 16 to 4096 samples.
- 657 random shows with some outputs switched off give the same matrices as shows without those outputs, and 143 shows changed 25 times while running equal new ones.
- Every effect module, about 2800 random configurations with one NaN or infinity each: they recover. The app at 44.1 to 192 kHz and 32 to 4096 samples, on devices with fewer channels than the show: no crash.

**Order and numbers of outputs and effects**

- With the order 3, 1, 7, 2, OSC, MCP, OSCQuery, mutes, patch, EQ, movements and cue exports all reach the right channel. The cases that do not are gui-C2 to C5, C14 and C15.

**Files, network, assistant**

- Damaged, empty or impossible project files are refused whole, and change nothing. Saves on a full disk or a read-only folder leave the old files as they were. The clean-up of backups cannot delete the only good copy.
- Polar addresses and fades through 0, two tablets on one value, confirmation tokens, and undo and redo of about 490 generated tools.

**Build**

- Every compiled file is in all three project files, the versions agree everywhere, no translation lost a placeholder, and the committed tool manifest is what the generator makes.
- The red macOS jobs on `main` (2026-12-28 to 30) are not failures of the code: GitHub had no Mac runner free and cancelled them.

**Reported and then refuted:** on a rearranged list, an output count that is lowered and raised again gives new numbers. That is the documented rule. What stood of it is state-C9.

## 8. What was run, and what was not

Twenty-four readers: twelve areas, one to find and one to disprove each finding, by reading and with programs or runs of their own. Of 153 first findings one was refuted, two could be neither shown nor broken here (build-C1, build-C14), and 19 changed their severity. The second readers added 21; some of those turned out to be the same as others, and duplicates are merged. Every High was looked at a third time: launch-C1, state-C1 to C4, audio-C1 and mcp-C1 were run again, the others were followed in the code. Findings that only one reader has seen say so in section 9.

Everything ran on Linux, on copies, each run in a network, a home folder and a display of its own.

| Check | Result |
|---|---|
| App (Debug), `spatcore-tests`, `WFSPluginLinkTest` | Build and pass. No first-party warning but the known one in `WindowUtils.h` |
| Every `WFS_TEST_*` self-test that ends by itself; `ENGINE_RECONFIG` on a dummy JACK device (64 in, 64 out) | Pass |
| `pair_check.py`, 25 cases | Pass |
| The other control-replay drivers, some adapted to Linux | Pass, but for the three below. `midi_snapshot_check` and `network_threads_check` need Windows and were not run |
| `tcp_target_check` | Its "closes" case fails: 226 tries in 25 s. It is the app: network-C8 |
| `press_layer_check` | 19 of 21. The two are fixed waits in the test that are too short on this slow computer; the same path passes in `pair_check presses` |
| `mcp_replay` | Differs from its golden only in the temp folder's path, as before |
| App under the address and undefined-behaviour sanitizers: pair cases `seat`, `mirror` and `gate`, about 13,600 damaged frames on the pair's link, 8381 packets of the OSC fuzzer | No report |
| App under the thread sanitizer: pair cases `backup`, `follow`, `lead`, `gate`, `mirror` | No new report but the socket one in section 7; the web-socket server's (old-4) are known |
| Kernel hashes, spatcore dependencies, Experiments paths, MCP generator | Pass |

**Only the real machines can check:**

- Windows and macOS: everything on them comes from reading. That goes for build-C1 (the Visual C++ runtime) and for what happens when an interface disappears; for the second, JUCE's own device manager was run with a made-up device.
- Processors other than Intel for audio-C1 and audio-C5. AMD pays less for denormals and Apple Silicon next to nothing.
- Real GPUs, interfaces, Stream Deck, Lightpad, Space Mouse, tablets, QLab, Go.dot, a DAW, and trackers. Stand-ins were used.
- Two real computers for the pair. Two real apps were linked over separate networks on one machine.

**Not covered:** the Metal, HIP and CUDA code beyond its host side, the webcam head tracker, the specs under `Documentation/MCP/specs`, the meaning of the translations, and a pair of two different app versions.

## 9. Details

"Check" is what the reader who found it did, "Second reader" what the one who tried to disprove it did. The Lows are shorter.

### High

#### launch-C1: Started on a computer with no display, the app crashes at once, also with --unattended

`Source/Main.cpp:376`, `Source/MainComponent.cpp:3312`, `ThirdParty/JUCE/modules/juce_gui_basics/detail/juce_ComponentHelpers.h:201`. Since: gap, beta78.

- **Mechanism:** `MainComponent` now takes 1920 x 1080 when `getPrimaryDisplay()` gives nothing (`MainComponent.cpp:3309-3314`), and the changelog of beta78 lists the case as fixed. One line after it returns, its window calls `centreWithSize (getWidth(), getHeight())`, and JUCE reads `getPrimaryDisplay()->userBounds` there without a check.
- **Trigger:** Linux with no X server: a backup computer or a rig that starts the app from a service, or before the desktop is up. The plan's own test, "launch the NUC with no display", meets it.
- **Check:** Run, app of HEAD with `--unattended` and a show: signal 11 with `DISPLAY` unset, and signal 11 with a `DISPLAY` nobody answers on. Backtrace: `Rectangle<float>::toNearestInt (this=0x34)`, `ComponentHelpers::getParentOrMainMonitorBounds`, `Component::centreWithSize`, `MainWindow::MainWindow` (`Main.cpp:376`), `WFSDIYApplication::initialise`.
- **Fix:** Call `centreWithSize` only when there is a primary display. A copy with only that line guarded starts with no display, opens the last show, creates channels, stores, and takes a second launch. launch-C2 is the next thing it meets and belongs in the same change.
- **Not verified:** Whether Windows or macOS ever report an empty display list. A computer whose X server runs with no monitor connected.

#### state-C1: Storing when the show was never opened in this session replaces the show on disk with the empty default session, and one of the app's own dialogs tells the operator to do that

`Source/gui/SystemConfigTab.h:4536`, `Source/Parameters/WFSFileManager.cpp:448`, `Source/Parameters/WFSFileManager.cpp:940`, `Source/MainComponent.cpp:380`, `Resources/lang/en.json:419`, `Source/gui/ChannelIdentityGate.h:343`, `Source/Network/MCP/tools/SessionTools.h:150`. Since: older.

- **Mechanism:** A plain launch restores the last project folder without loading the show (MainComponent.cpp:380). systemConfigSynced stays false, and the auto-save respects it: "Never clobber an existing system.xml the user hasn't loaded" (autoSaveSystemConfig). saveCompleteConfig and the Store buttons do not look at it, so Store Complete Configuration and the MCP tool session_save write the 8 default inputs over the show, without a question.

  The dialog for a show whose system.xml and inputs.xml disagree makes it worse. Its advice is "Cancel and store the complete config once to bring them back in step". At launch the session behind that dialog is the empty default one, so following the advice destroys the show.
- **Trigger:** (a) Start the app without opening the show, then press Store Complete Configuration, or let an assistant call session_save. (b) Open a show by its .wfs file, get the dialog "Channel list differs from the file", press Cancel, then Store Complete Configuration, as the dialog says. The dialog itself appears after an ordinary quit, see state-C2. Choosing an existing show with Select Project Folder and then storing should do the same, because that button does not open the show.
- **Check:** Both done on the running app with a copy of golden-project. (a) Plain launch with lastProjectFolder set, then session_save with its confirmation: the inputs.xml names went from 'Vocal, Input 2, ...' to 'Mono 1, Mono 2, ...', and the answer was saved: true. (b) Real dialog, Cancel and Store pressed with xdotool: inputs.xml then held Mono 1 to Mono 8 at the default positions. One complete backup set was made each time, so the show can be recovered with Reload Complete Config. Backup.
- **Second reader:** Own drivers. (a) Plain launch with lastProjectFolder set, then session_save with its confirmation: inputs.xml went from 'Vocal, Input 2 ...' to 'Mono 1 ... Mono 8', answer saved: true. (b) Show opened, input 5 deleted, quit without Store, show opened again by its .wfs file: the dialog appeared. I pressed Cancel and held Store Complete Configuration, as the dialog says. inputs.xml then held Mono 1 to Mono 8. The only guard is systemConfigSynced in autoSaveSystemConfig (WFSFileManager.cpp:948). saveCompleteConfig, saveSystemConfig, the single-section Store buttons (InputsTab.h:6830, OutputsTab.h:2487) and SessionTools.h:156 do not look at it. No document or earlier audit lists it.
- **Fix:** When the folder holds section files and isSystemConfigSynced() is false, ask before Store Complete Configuration ("The show in this folder has not been opened. Replace it with the current session?"). Refuse session_save in that state, with the reason. Do the same for the single-section Store buttons. Change pairAdvice in every language: load anyway, check the channels, then store.
- **Before fixing:** The effect is worse than described. On Cancel the project folder does not switch (openProjectFromFile: 'The folder switches only once the load is confirmed'). If the show opened by its .wfs file is not the one that was open last, the advised Store goes to the folder of the last show. I ran it: lastProjectFolder = ShowA, ShowB.wfs opened, Cancel, Store. ShowA, which the operator never touched, was overwritten with the default session, and ShowB was left as it was.

  Recovery: one press of Reload Complete Config. Backup, then Load anyway, brought all eight inputs back. The button only ever takes backups[0], so after a second Store the good set can only be restored by hand. That was read, not run.

  The Store buttons need a long press and the MCP tool asks for a confirmation, but neither says that the show in the folder was never opened.

  Fix: isSystemConfigSynced() alone is not a usable test. holdAutoSaves() sets the same flag to false on a backup processor that took the main's show, and there Store is the documented way out. It needs its own flag, or the question must leave that case out. Refusing session_save on that flag would block it on every follower.
- **Not verified:** The single-section Store buttons and the Select Project Folder case were only read.

#### state-C2: After an input is added or deleted and the app is closed without Store, the show no longer opens at an unattended launch, and an attended one asks the question of state-C1

`Source/MainComponent.cpp:18612`, `Source/MainComponent.cpp:23972`, `Source/Parameters/WFSFileManager.cpp:904`, `Source/Parameters/WFSFileManager.cpp:940`, `Source/gui/ChannelIdentityGate.h:299`. Since: older; closed at an unattended launch since beta78.

- **Mechanism:** ~MainComponent and the save 3 s after a patch edit call autoSaveSystemConfig(). That writes the whole system.xml, with the live InputChannelList and the live patch. inputs.xml and outputs.xml are not written. The folder then holds two files that disagree, and the project-pair check refuses them.

  The maintainer knows this state: redundancy-plan.md:230 calls it "a project that refuses to open at the next unattended launch", and holdAutoSaves() prevents it for a show taken from the pair. An ordinary session has no such protection.

  Outputs have no such check, so a deleted output comes back without a word, on another hardware output.
- **Trigger:** Open a show, add or delete one input (System Config, Arrange, or an assistant), quit without Store. The next launch with --open-last, openLastShowAtLaunch or --unattended opens nothing. An attended launch shows the dialog of state-C1. With output_delete 5 instead, output 5 is back after the relaunch.
- **Check:** Run on copies of golden-project. After input_create and a normal quit, system.xml listed inputs 1 to 9 and inputs.xml 1 to 8. The next start with --open-last logged "Project not opened: its system.xml and inputs.xml disagree about the channel list (conflicting; ... removed 1 ...)" and the session stayed on the defaults. After output_delete 5, quit, relaunch and save, output 5 was live again and patched to hardware output 17 instead of 5, with no message.
- **Second reader:** Own drivers. After input_create and a normal quit, system.xml listed inputs 1 to 9 with 9 patch rows, inputs.xml 1 to 8. The next start with --open-last logged 'Project not opened: its system.xml and inputs.xml disagree about the channel list (conflicting; ... removed 1 ...)' and the session stayed on Mono 1 to Mono 8. The same after input_delete 5 ('added 1'). An attended launch showed the dialog. After output_delete 5, quit and --open-last, output 5 was live again. session_save then wrote its row on hardware output 17, with no message. redundancy-plan.md:230 describes this state only for a show taken from the pair. No audit lists it for an ordinary session.
- **Fix:** The auto-save should not write a channel list that the other section files do not have. Two ways: keep the inventories, counts and patch rows of the system.xml on disk when the live channel list differs from the last loaded or stored one, or skip the auto-save then and log it, as holdAutoSaves() does for the pair. Asking at quit whether to store a changed channel list would also help the operator.
- **Before fixing:** Only a channel that was added or deleted does it. After moving an input and quitting, the show opened at --open-last with the right hardware inputs. A changed value is harmless too. The show is not damaged: Load anyway opens it, with the defect of state-C6 when an input had been deleted.

  Fix: skipping the auto-save also drops the other System Config edits and patch edits of that session, which knowledge_session_concepts.md:36 promises are stored when the app closes. Keeping the inventories, counts and patch rows of the file on disk is the better of the two ways. Whichever is taken, that page needs the exception.
- **From the other finding on this (Source/MainComponent.cpp:18611):** Open a show, create or delete one input, close the app normally without Store, start it again with --open-last (or with openLastShowAtLaunch=1). Deleted inputs are now run as well and do the same. The trigger is wider than quitting: any patch edit saves system.xml by itself about 3 s later (MainComponent.cpp:23972), so after an added input and a patch edit a power cut leaves the same pair of files (read, not run). The mismatch written at exit is older than beta78; that nobody is asked is beta78.
  Fix: skipping the auto-save at exit also drops patch edits that are kept today, so it should be said in the log. A way out for the unattended launch is there already: the save makes a backup of system.xml first, so the newest backup of system.xml that agrees with inputs.xml can be opened instead.
- **Not verified:** The patch auto-save calls the same function; a crash right after it was not tried.

#### state-C3: An output deleted but not stored with Store Complete Config is back at the next launch, on another hardware output

`Source/Parameters/WFSFileManager.cpp:4354`, `Source/Parameters/WFSFileManager.cpp:4372`, `Source/Parameters/WFSFileManager.cpp:4383`, `Source/MainComponent.cpp:18612`, `Source/Parameters/WFSFileManager.cpp:904`, `Source/Helpers/OutputAutoPatch.h:48`. Since: beta77.

- **Mechanism:** The save at exit (and the debounced save after a patch edit, and Store System Config) writes system.xml alone, with the new OutputChannelList and the new patch rows. outputs.xml still has the old list. On the next open, system.xml builds the new list and its patch. applyOutputsSection then merges outputs.xml by number and never removes: the deleted output is appended again. It has no patch row any more, so normalizeOutputPatchRows gives it the next free hardware output after the last one in use. arrangeOutputsByNumber then restores the old order. The inputs have a gate for two files that disagree about the list. The outputs and effects have none, so nothing is said, not even on an --unattended launch. A deleted effect comes back in the same way. Up to beta76 only the last output could go, and the shared offset of the rows gave it its own hardware output back (read, not run).
- **Trigger:** A stored show with outputs 1 to 16 on hardware 1 to 16. In the Arrange window add two outputs at the top, remove output 5, close the app. Open the show again. The order is 1 to 18 again, and output 5 is back on hardware output 19: line 5 is silent, and its feed goes to line 19, or nowhere on a 16-output interface. If nothing was deleted, only the new order is lost.
- **Check:** Run on the app, edits made over MCP, window closed normally. Files after closing: system.xml 17,18,1,2,3,4,6..16 and outputs.xml 1..16. After opening again: order 1..18, '5: [19]' where it was '5: [5]', effects [1,2,3] instead of [3,2]. No warning in the session log.
- **Second reader:** Two own drivers on the unmodified app. (1) Nothing added or moved, only output 5 deleted, window closed normally. system.xml then lists 1-4,6-16 and outputs.xml 1-16. Opened again with --unattended: output 5 is back and patched to hardware output 17 (it was on 5), with no warning in the session log. The next close writes that into system.xml. (2) Output 16 moved first, output 5 and effect 1 deleted, then a real long press on Store System Configuration, then the process killed so that no exit save took part. Opened again: order 1..16, output 5 on hardware 17, effects 1,2,3. So the button on the same tab as Arrange is enough by itself. No guard found: preflightProjectChannelIdentity compares only the inputs. The 20261226 audit mentions that only system.xml is saved automatically, but no audit lists this effect.
- **Fix:** Compare OutputChannelList and EffectChannelList with the numbers in outputs.xml and effects.xml before a complete load, as preflightProjectChannelIdentity does for the inputs: ask, or at least say it, and keep an unattended launch closed. Or write outputs.xml and effects.xml together with system.xml whenever their list has changed since the last store. Simply dropping what system.xml does not list would lose the outputs of a show where only Store Output Config was used.
- **Before fixing:** The trigger is wider than written: deleting one output from the middle is enough, no adding or moving is needed. The Store System Config route, listed as not verified, is now verified with the real button. Comparison run: deleting the LAST output also brings it back, but on its own hardware output, so the return itself is older than beta77; the other hardware output and the lost order are new. The lost order when nothing was deleted is the same for the inputs, where isChannelIdentitySafe (projectPair) accepts orderOnly on purpose. Fix: since the exit save always runs, refusing to open an unattended show on an output mismatch would leave a backup computer with no show after every arrange that was not stored; a warning in the log and status bar with the show opened is safer there. A question is fine when somebody is at the screen. The fix of state-C5 would also put the returned output on the free hardware output when the device is known.
- **Not verified:** The Store System Config button was not pressed: it calls the same saveSystemConfig() (SystemConfigTab.h:4678). Not listened to on a real interface. Reload Output Config after a delete takes the same path (read).

#### state-C4: A snapshot recalled, or a show opened, while an AutomOtion movement runs loses its position: the input ends where the old movement was going

`Source/Automation/AutomOtionProcessor.h:1118`, `Source/MainComponent.cpp:20984`, `Source/MainComponent.cpp:21547`. Since: older.

- **Mechanism:** Movements are kept per channel node, and a recall or a load writes new values into the same nodes. Nothing in recallSnapshotByName, handleConfigReloaded or openProjectFromFile stops or re-bases a movement. Its next step writes start + path over the position just loaded, with no undo entry, up to its own destination.
- **Trigger:** Cue 1 starts a 4 s movement of input 2 to x = 8. After 1 s cue 2 recalls a snapshot that stores input 2 at x = -5. Input 2 shows -5 for a moment, is back on the path at x = 4.6 a quarter of a second later, and stays at x = 8. Opening a show during a movement does the same to the show just opened.
- **Check:** Ran in the app: snapshot recalled as an OSC cue is, and the show opened again with openProjectFromFile. Log: 'snapshot with x -5 recalled: (-5.00, 1.00)', '0.5 s later (4.62, 1.00) active 1', 'at the end (8.00, 1.00)'. For the show: saved at x = -5, ended at x = 8.
- **Second reader:** Own run with recallSnapshotByName(.., fromOsc). Stay: before (2.10), right after the recall (-5.00), 0.3 s later (3.28) active, end (8.00). Return: right after (-5.00), end (0.00), the start of the old movement, so the recalled position is lost there too. Recall while paused and then resumed: -5.00 until the resume, then 8.00. Opening a DIFFERENT show with openProjectFromFile: input 2 of the new show at 2.51 and moving 0.3 s after the load, 8.00 at the end; the new show's own positions were -1, -2, -3. The default snapshot scope includes the position. No document, comment or earlier audit says that the movement should win.
- **Fix:** When a recall includes the position of an input, stop its movement (and its cluster's) before the values are written. On opening a show, stop every movement, effects included. The first stopMotion must not write a position.
- **Before fixing:** The different-show case, which the first reader had not tried, does it as well. Better lines: the write is Source/Automation/AutomOtionProcessor.h:1096-1100 and 1316-1324, and for Return :1149; line 1118 only updates the display copy. About the fix: stop only the inputs whose position the scope restores (the test already exists at MainComponent.cpp:21073), and not the whole cluster, or members that are not in the scope stop half-way. stopMotion writes no position for inputs, as required. It also tells the other processor of a pair (onTransportAsked), which should be thought through for a recall made at the screen.
- **From the other finding on this (Source/Automation/AutomOtionProcessor.h:1008):** Cue 1 starts a movement of 10 s or more on an input. Cue 2, fired before it ends, recalls a snapshot that has the input's position in scope. Or: open another show while a movement runs (movements last up to an hour). There is a text that covers part of this, and the finding says there is none. The in-app help card for AutomOtion (Resources/lang/en.json:3425) says: 'Input position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.' knowledge_source_movements.md:23 says the same. I checked that a plain OSC write of positionX and positionY during the movement is overwritten in the same way. So the movement winning is the stated rule for position writes. The text does not mention recalls, and the app answers 'Snapshot loaded'. That is why I rate it Medium: for the recall, the maintainer has to decide which one wins. The case of another show being opened is a defect without that doubt, but it is rarer.

  Fix: stopping the movement whenever the position is in scope has a side effect. Snapshots have everything in scope by default, so any cue fired during a long movement would end it, also a cue meant for other inputs. The takeover test in processInput would also let OSC, tablet and cluster position writes end a movement, which contradicts the help card. If the recall is to win, stop it from the recall only. Do it as the processor's own doing (++transportDepth, as for tracking), or the other processor of a pair is told of a stop nobody asked for. Stopping all movements on a show load is safe.
- **Note:** The two second readers differ on the severity (High and Medium). The help card for AutomOtion says that a position cannot be changed during a movement, so for a recall the maintainer has to say which one wins (section 2). For another show being opened there is no such doubt: the wrong position is then stored into the new show. Checked a third time: recalled to -5.0, 0.3 s later 2.67, at the end 8.0.
- **Not verified:** No document says what a recall should do to a running movement; if it is meant to win, the documentation should say so. Opening a different show was not tried, only the same one again; the nodes are kept in both cases by the merge.

#### audio-C1: On Intel processors, inputs that go to digital silence cost up to 17 times the CPU of inputs with sound, and a larger show drops out

`spatcore/wfs/InputBufferProcessor.h:297`, `spatcore/wfs/OutputBufferProcessor.h:331`, `spatcore/dsp/WFSHighShelfFilter.h:53`, `spatcore/reverb/ReverbEngine.h:725`, `spatcore/reverb/ReverbFeedThread.h:168`. Since: older; decided as 9c, not done.

- **Mechanism:** The worker threads of the direct sound, the reverb feed and the reverb run without flush-to-zero. When exact zeros follow sound, the recursive state of each air-absorption shelf (one per input and speaker) decays into denormal numbers and stays there, where each operation is far slower. Only the effects threads and the binaural block have juce::ScopedNoDenormals. Known in the documents as a decision that was not carried out: effects-channels-plan.md (Q7: 'yes', an own change '9c', right after Phase 3) and spatcore/docs/open-questions-audio.md Q5. No audit report lists it and nothing has been measured until now.
- **Trigger:** Inputs that carried sound and then receive exact zeros: channels muted on a digital desk that feeds the app over MADI, Dante or ADAT, a sampler cell that ends, a player that stops. An analogue input with noise does not do it, nor does an input that never had a signal.
- **Check:** Intel Xeon. (1) Running app (Debug), 8 inputs, 16 outputs: 43 % of a core with noise, 152 to 154 % after the inputs went back to zero, constant over 15 s. (2) The real InputBufferAlgorithm in a release build, 4 inputs, 32 outputs, 256 samples: 13 % of a core with sound, 105 % in silence; each worker went from 19 to 330 microseconds per 64 samples of the 1333 available, which is about a quarter of a core per silent input. The same with an air absorption of 0 dB. (3) With flush-to-zero set: 13 % in both states. (4) Reverb after 24 s of silence, 8 nodes, 256 samples (5333 microseconds available): FDN 742 to 20554 microseconds per block, SDN 173 to 4931. With flush-to-zero both stay as they were.
- **Second reader:** Own programs, Release, Intel Xeon 2.3 GHz. (1) 4 inputs x 32 outputs at 256 samples: InputBuffer 13 % of a core with sound, 109 % in silence; OutputBuffer 61 % and 176 %. With flush-to-zero there is no rise, and an air absorption of 0 dB makes no difference. (2) Dropouts provoked: 10 inputs x 32 outputs held to two cores, one input playing and nine gone to exact zeros. 217 of 690 blocks had a hole at speaker 1; 0 with sound on all inputs, and 0 with flush-to-zero. (3) The real ReverbEngine in real time, FDN with 8 nodes: from 15 to 30 s of silence 4112 of 22496 node blocks were missing, and 104 of 1496 in the first second after the sound came back. (4) Worse than reported: the audio callback itself is hit. ReverbReturnProcessor::mixToOutputs() runs one shelf per node and speaker in the callback. Engine plus return mix in real time, 8 nodes x 32 speakers: about 300 us per block with sound, about 9000 us after 24 s of silence, against 5333 us available, so 375 of 375 blocks were over budget. SDN does the same. 4 nodes x 16 speakers: 3280 us. With flush-to-zero: about 280 us.
- **Fix:** A juce::ScopedNoDenormals at the start of run() in InputBufferProcessor, OutputBufferProcessor, ReverbFeedThread and ReverbEngine, inside the items of their AudioParallelFor pools, and in getNextAudioBlock(). The last bits of render baselines may change, as the plan says.
- **Before fixing:** Add spatcore/reverb/ReverbReturnProcessor.h:164 to the places. The proposed list leaves it out, and it matters most. A guard in getNextAudioBlock() is needed for the callback's own share, and one inside the items of mixPool for its workers. This part runs with every algorithm, the GPU ones included. The trigger for it is that everything that feeds the reverb is digitally silent for about 24 s at an RT60 of 1.5 s, while something without a reverb send plays on. The ORTF path of Source/DSP/BinauralProcessor.h has no guard either (small cost). Known to the maintainer: effects-channels-plan.md Q7 decided the change ('9c, right after Phase 3') and it was not carried out. No audit lists it, so it is not 'known already' by the brief's rule, but the report should say that it is a decided item whose cost is now measured. The effect depends on the processor: Intel only here.
- **From the other finding on this (spatcore/wfs/InputBufferProcessor.h:539):** CPU Input Buffer or Output Buffer algorithm, Intel CPU. Any source whose silence is digital: a sampler that has stopped, a playback program or DAW on a virtual sound card or an audio network between two cues, a channel muted on a digital console. Inputs that have been at digital silence since the start cost nothing extra, and an input from a converter has noise. `juce::ScopedNoDenormals` at the top of run() in both CPU workers, and on the reverb feed, reverb engine and return threads, as the plan has it. Tested for the Input Buffer worker by starting its thread with those flags. This makes the workers skip muted routes, because a denormal level then compares equal to 0, so the reset of audio-C4 has to go in with it: without it, audio-C4 appears at 512 samples too.
- **Note:** Checked a third time with the shelf filter alone, 32 inputs on 32 outputs: 0.14 cores with sound, 3.48 in digital silence, 0.11 with flush-to-zero.
- **Not verified:** AMD processors have a smaller penalty and Apple Silicon has practically none; neither was measured. No dropout was provoked with a full-size show: about 8 cores for 32 silent inputs into 32 speakers is worked out from the figure per input. The Output Buffer workers and the feed thread were read, not measured.

#### audio-C2: Pressing Start with no audio device open crashes the app if processing has run before in the session and the show has a reverb node

`Source/MainComponent.cpp:20218`, `Source/MainComponent.cpp:20252`, `Source/MainComponent.cpp:23645`, `Source/MainComponent.cpp:22648`, `spatcore/reverb/ReverbEngine.h:139`, `spatcore/reverb/ReverbEngine.h:150`, `spatcore/reverb/ReverbEngine.h:746`. Since: older.

- **Mechanism:** When the device stops, releaseResources() calls ReverbEngine::releaseResources(), which clears nodeInputBuffers and nodeOutputBuffers but leaves numReverbNodes as it was. audioEngineStarted stays true. If no other device opens, prepareToPlay() does not run again. The next Start takes the 'audioEngineStarted' branch of handleProcessingChange() and calls reverbEngine->startProcessing() without looking at the device. ReverbEngine::run() then loops 'for (i < numReverbNodes) nodeInputBuffers[i]->getAvailableData()' over an empty vector: freed memory is read. startAudioEngine() refuses a null device, but this branch does not go through it. startAudioEngine() also accepts a device that reports 0 Hz and a block of 0 (a JACK server that has gone), and crashes in the same way.
- **Trigger:** Run processing, stop it, then lose the device: in the Audio Interface window choose a device type with no devices, a device that does not open, or a sample rate or buffer size it refuses (the last two fail without a message, only a DBG line). Press Start. Also: the interface goes away while the show runs, no other device takes its place, and the operator presses Stop, then Start. On a backup of a pair, the main's Start takes the same path.
- **Check:** Running app (Debug, Linux, JACK dummy), four times. (1) Start, Stop, device type JACK to ALSA (no card in the container: 'no device available'), Start: signal 11. (2) jackd killed while processing runs, then Stop, Start: signal 11. (3) jackd killed while stopped, then Start at '0 Hz, buffer 0': signal 11. (4) jackd killed while the show was loading with autostart: signal 8. A handler loaded into the app gave the same stack for (1), (2) and (3): LockFreeRingBuffer::getAvailableData from ReverbEngine::run, ReverbEngine.h:746. A test program with prepareToPlay, releaseResources, startProcessing gives a heap-use-after-free under AddressSanitizer at the same line.
- **Second reader:** Running app on JACK with my own driver. Processing ran once and was stopped, jackd was killed, then Start: signal 11. The same show without its reverb node survives the same steps, so the reverb is the cause. As the backup of a pair (mock main, link up): the main's 'processing 1' started and stopped it once, jackd was killed, and the next 'processing 1' crashed it with signal 11. The path through a pair is therefore run now, not only read. My own AddressSanitizer program (prepareToPlay, start, stop, releaseResources, startProcessing) gives a heap-use-after-free at ReverbEngine.h:746. I found no guard: handleProcessingChange() tests only audioEngineStarted. The line numbers are right. The code is older than 8569f78.
- **Fix:** In ReverbEngine::startProcessing(), return when there are fewer rings than nodes: prepareToPlay() is always followed by a start (compiled and run in a copy). In handleProcessingChange(true) and startAudioEngine(), refuse to start without a device, or with a rate or block of 0, say so in the status bar and put the button back to OFF, as is done already when the engine does not prepare.
- **Before fixing:** The guard in ReverbEngine::startProcessing() works: in a copy there is no fault, and the reverb plays again after the next prepareToPlay(). The second half of the fix does harm: do NOT put the button back to OFF when there is no device. openSavedAudioDevice() relies on processingEnabled staying on, and starts the engine when the device opens (MainComponent.cpp:18748, promised in CLAUDE.md:119). In a pair, OFF is sent to the backup (pollPairProcessing), so a main that has lost its interface would silence the backup at the operator's Start. Leave the request ON, start nothing, say it in the status bar, and let prepareToPlay() bring everything up. startAudioEngine() should return early for a rate or block of 0, as it does for a null device. The signal 8 of case (4) is a different fault, traced to SofaHrtfRenderer.h:63 through handleChannelCountChange(). It needs neither Start nor an earlier run, and this fix does not cover it: see audio-C11.
- **Not verified:** Windows and macOS: read only. There JUCE usually opens another output when the interface disappears, so the likely route is a device or a setting that does not open. The path through a pair was read, not run. The signal 8 of case (4) was not traced to a line.

#### audio-C3: A sample previewed, or a pad touched, while processing is off plays on the PA as soon as processing is started; so does a sample that was playing at Stop

`Source/MainComponent.cpp:23148`, `Source/MainComponent.cpp:855`, `Source/MainComponent.cpp:2388`, `Source/MainComponent.cpp:3187`, `Source/gui/SamplerSubTab.h:655`, `Source/Sampler/SamplerEngine.h:131`, `Source/Sampler/SamplerManager.h:113`. Since: older.

- **Mechanism:** The callback runs a sampler engine only while processing (or the headphones) is on. The preview button, the Lightpad and the tablet pads push their events into the engine's queue of 63 whatever the processing state. Nothing empties the queue, or ends a note under way, at Stop or at Start: requestReset() is called only when an input's sampler is switched on. For a preview, the tab's timer sees that nothing plays, puts the button back to 'Preview' and never sends the note-off, so the queued note has no end. For pads, moves and pressure fill the queue, so the release no longer fits. A note under way at Stop stays frozen and goes on at Start.
- **Trigger:** Input 1 has its sampler on. With processing off, press Preview on a cell: nothing is heard and the button goes back to 'Preview'. Press Start Processing: the cell plays in full, at full pressure. The same after a pad was tapped three times while stopped, and when Stop is pressed while a long sample plays and Start is pressed later.
- **Check:** Ran in the app (copy with a test hook, dummy JACK device, 30 s cells). 1.5 s after Start the engine was playing cell 4 at 1.5 s and the input meter showed -18 dB, after a preview pressed while stopped. Same result for 3 taps of a pad while stopped, and for a note held across Stop and Start (went on from 0.5 s).
- **Second reader:** Own hook in my own link of the app (jackd dummy, 48 kHz/512 and /2048), using the tab's real Preview button and the real Start/Stop. Control: nothing pressed, Start: engine not playing, speaker feed -100 dB. Preview pressed while stopped: the button is back to 'Preview' after 0.6 s; 1.5 s after Start the engine plays cell 4 at 1.50 s, input meter -6 dB, strongest signal in wfsOutputBuffer -12 dB; still playing at 3 s. Stop for 2 s and Start: the note goes on from 3.11 s. The same with requestReset() called before Start: silent, so the proposed fix works. No guard found: prepare() calls reset() but does not empty the FIFO either, and setChannelActive resets only on off to on.
- **Fix:** At Stop, or at Start before the callback is let in, call requestReset() on every engine. Also refuse preview and pad events while nothing processes the engine, and say so on the Sampler tab. In the tab's timer, send the note-off when it gives up the preview.
- **Before fixing:** For pads it depends on how long the pad was held while stopped. One or two taps of 0.24 s leave only a blip of about 20 ms at Start, because the note-on and note-off are drained in the same block. It took three such taps (78 events, more than the queue's 63) before the release was lost and the cell played on. One touch held longer than about 0.6 s should do it as well (reckoned from two events per 20 ms, not run). Side effect of the fix: a requestReset() at Start also cuts a sample being heard on the headphones-only path at that moment; that is probably wanted, but should be a decision. All line numbers are right. Since: older (present in 8569f78).
- **Not verified:** With a real Lightpad or tablet; the same calls were made directly. The binaural-only path was only read.

#### gui-C1: With a Stream Deck, opening the Clusters tab leaves the deck on another cluster than the one on screen: the one with the number of the last selected input or output

`Source/MainComponent.cpp:950`, `Source/MainComponent.cpp:1856`, `Source/MainComponent.cpp:1964`, `Source/Controllers/DialsAndButtons/pages/ClustersTabPages.h:141`, `spatcore/controllers/streamdeck/StreamDeckManager.h:122`. Since: older.

- **Mechanism:** On a change of tab, Inputs, Outputs, Reverb and Effects give the deck their channel through syncNavigation. The Clusters tab goes through the last branch, setMainTab, which leaves the deck's channel as it was. The page builder then takes that channel number as the cluster number. The page does not name its cluster, so nothing on the deck shows it. Selecting a cluster on the screen puts it right.
- **Trigger:** A Stream Deck is connected. Select input 3, open the Clusters tab (the screen shows cluster 1), press LFO On on the deck or turn a dial: cluster 3 is changed. With a number above 10 the page does nothing.
- **Check:** Run in my own copy of the app with a command reader added to it; tabs and channels were changed through the app's own functions and the presses and clicks given to the deck's callbacks. Input 3 selected, Clusters tab opened: the screen shows cluster 1, the deck's channel is 3. Turning the Period dial changed the period of cluster 3, and LFO On switched on cluster 3. After cluster 2 was selected on the screen the deck worked on 2. Output 12 selected, Clusters opened: the button and the dial changed nothing.
- **Fix:** In tabbedComponent.onTabChanged add a case for the Clusters tab: syncNavigation (tabIndex, 0, clustersTab->getSelectedCluster()). Tried in the copy: the deck then works on the cluster on screen in all these cases.
- **Note:** Found by the second reader. Checked a third time in the code: every tab with channels calls `syncNavigation` in `onTabChanged`, Clusters falls into the last branch, `setMainTab`, which keeps the old channel (`MainComponent.cpp:936-950`).
- **Not verified:** No Stream Deck was connected. What is heard depends on the other cluster: its sources start to move only if it has members and its LFO shapes and amplitudes are set; otherwise its stored LFO values are changed unseen. No earlier audit lists it.

#### pair-C1: An unattended launch that waits for its show's folder opens that show later over whatever is there by then: over the main's show on a backup, or over a running engine

`Source/Main.cpp:442`, `Source/Main.cpp:467`, `Source/MainComponent.h:167`, `Source/Parameters/WFSFileManager.h:65`, `Source/MainComponent.cpp:16333`. Since: beta78.

- **Mechanism:** openLaunchShow() retries after 3, 6, 12, 24, 48 and 96 s. Before opening, its only check is mainComp->isShowOpen(), which is WFSFileManager::isSystemConfigSynced(). That flag is true only for a show loaded from or stored into the project folder. It is false for a show taken from the other processor of a pair, and holdAutoSaves() sets it to false as well. It is also false for a show the operator is building and has not stored. Whether processing runs is not checked, although a second launch with --unattended does check it. So the late open replaces everything and handleConfigReloaded() stops processing. On a follower, pollPairProcessing() then takes that stop for the operator's own (pairProcessingKeptHere = true). When the main's show is sent again, processing stays off 'until the other computer's processing changes'. No alarm on the screen says so, only the log.
- **Trigger:** The rig powers on. The backup starts with --open-last and its show is on a share that mounts 10 s late. The main is up and processing. The backup links, takes the main's show and starts processing. Then its share mounts. Second case: nobody is linked, an operator starts building a show on the empty app, and the disk with the last show is plugged in within three minutes.
- **Check:** Run on the app, with a dummy JACK device and pair_check's mock main. (1) Main alive (6 of 6 runs): log 'show taken whole', 'Starting audio engine ... 9 in', 'Opening project from .../Yesterday', 'The reload changes the channel layout - reconfiguring and stopping processing', 'Pair: processing was switched off at this computer ... It stays so here until the other computer's processing changes'. After the main's show came again: 'Pair: processing is kept off here'. (2) Main killed first: 'Pair: Backup - sending [alone]', then 'Opening project from ...', '... stopping processing', and input 9 is gone. (3) No pair: three inputs created and input 1 renamed while the launch waited; the late show replaced them with no question. Prototype: '|| mainComp->isProcessingActive()' added at Main.cpp:442 stops (1): 'Launch: its own show is left out'.
- **Second reader:** I tried to break it with my own driver (dummy JACK device, mock main, a 9-input show captured from the app itself). Four runs.
  (1) Main alive, the late folder holds another channel layout: 'show taken whole', 'Starting audio engine ... 9 in', then 'Opening project from .../Yesterday', 'The reload changes the channel layout - reconfiguring and stopping processing', 'Pair: processing was switched off at this computer'. After the main's show came again: 'Pair: processing is kept off here'. pair_get_status then says following, alarm '', processing 0. The status bar stays green, 'Backup - following'.
  (2) Main killed first: state 'alone', sending 1, processing 1. After the late open: processing 0, input 9 gone.
  (3) Main alive, the late folder holds the SAME layout: the show is opened over the main's, the backup asks again, the main's show is back 4 s later, and processing goes on.
  (4) No pair: an operator added effects, renamed input 1 and switched processing on in the empty app while the launch waited. The late folder was opened with no question, the edits were gone and processing stopped. A second launch with --unattended is refused in exactly that case (Main.cpp:337).
  The only guard is Main.cpp:442. No document says that this is wanted; CLAUDE.md line 120 only names shows 'loaded or stored meanwhile'.
- **Fix:** In openLaunchShow, leave the launch's show out also when processing is active, when a show was taken from the pair or this computer follows a linked leader, and when the session is no longer fresh (channel list, names or values edited). Say so in the log and in the status bar. Separately, a stop caused by a change of the channel layout should not set pairProcessingKeptHere.
- **Before fixing:** Trigger: processing only stops when the late show has other channel counts or another stereo layout than what is running. With the same layout the old values are in place for a few seconds until the main's show has come again. 'For good' means until the main's processing changes, the link is made again, or somebody presses Start on the backup. The main's show itself does come back (the follower asks for it). Worse than reported: it needs no pair, see run (4), where a running engine was stopped without a question.
  Places: the flag is set at Source/MainComponent.cpp:16338 (16333 is the comment above it).
  Fix: leaving the launch's show out on a follower has a side effect. The backup then has no show folder, so it takes no snapshot files and no Store from the main (MainComponent.cpp:17500, 16739), and a snapshot cue after a takeover finds nothing (read, not run). On a follower the second half of the fix is the better one: open the folder, let the main's show come again, and do not count a stop made by a layout change as the operator's (pairProcessingKeptHere). Leaving the show out is right for a computer that sends and is processing, or whose session is no longer fresh.
- **Not verified:** Not run with two real computers. Test (2) needs the main to fail within about three minutes of the backup's launch. In test (1) the damage lasts until the main's processing is switched.

#### pair-C2: A backup whose operator pressed Take over because the main was off gives the show back, unasked, when the main is switched on

`Source/Network/Pair/PairManager.h:333`, `Source/Network/Pair/PairManager.h:297`, `Source/Network/Pair/PairManager.h:501`, `Source/Network/Pair/PairSeat.h:127`, `Source/MainComponent.cpp:1037`. Since: beta78.

- **Mechanism:** Who follows at link up depends on `fresh` (never linked, nothing applied since launch). `acted` is only set by noteActed(), and its only caller is OSCManager::onControlMessageDispatched, so only OSC control messages count. Edits at the screen, over MCP, by MIDI or a controller do not, and neither does the Take over command itself. Documentation/CLAUDE.md:132 says "local edits join in R4"; they never did. A backup that waited, was told to take over and is worked from its own screen therefore still declares sending=1, fresh=1. A main just switched on declares the same. Both sending and both fresh falls to `return myRole == Role::main ? State::leading : State::following`, so the backup follows. It then asks for the main's whole show, and applyPairProcessing(false) stops its processing. The plan promises the opposite: "A machine that has just started and finds the other sending follows straight away". The same happens when both are running but could not reach each other and the operator took over at the backup: when the cable is plugged in, the backup steps down without the "Two mains" alarm.
- **Trigger:** 1. Main off. Start the backup: "Backup - waiting". 2. Press Take over, start processing, edit at the screen; no OSC controller in use. 3. Switch the main on.
- **Check:** Two real apps in two network namespaces. At the backup: takeOver, input 1 X set to -5 over MCP, processing switched on, then the main launched. Backup log: "Backup - following [following] (link up)", "2 value(s) and 0 part(s) taken from the other computer's show: ... inputPositionX (-5.0 -> -2.0)". In every run: "Pair: processing switched off, as on the other computer".
- **Second reader:** Own run with two real apps, for the variant the first reader only described: both running, cable out, Take over at the backup by /wfs/pair/takeOver, input 1 X set to -5 over MCP, processing switched on, cable in. Backup log: 'Backup - following [following] (link up)', '2 value(s) ... taken from the other computer's show: ... inputPositionX (-5.0 -> -2.0)', 'processing switched off, as on the other computer'. Final alarm empty on the backup; no 'Two mains' in either log. The same with the real Pair::Manager alone: after Take over the backup follows a main switched on later; after one noteActed() it leads. noteActed() has one caller, MainComponent.cpp:1037 through OSCManager.cpp:2485 and 2773. The /wfs/pair/ commands return before that call. PairSelfTest.h has no line that names 'both sending, both fresh' as wanted, and redundancy-plan.md:52-53 promises the opposite.
- **Fix:** Set `acted` (and call publishSaid) when a Take over is done in command(). Also call noteActed() for local edits, where the tree mirror sees them, and for processing started by the operator. Add a case to pair_check.py: takeOver while waiting, then a main that says sending=1, fresh=1; the backup must lead.
- **Before fixing:** The gap is wider than said. (1) Without a Take over in the count: a main worked for an hour at its own screen, with no OSC, is still fresh. If its unreachable backup took over and heard one OSC message, the main steps down silently when they link and takes the backup's show. So the first half of the fix (acted set in command()) is not enough; local edits must count too. (2) The same missing flag makes a backup that took over go back to 'waiting' when its settings are changed: see pair-C24. Fix: setting acted in command() is safe, since a linked computer is not fresh anyway. For local edits, note that the mirror only looks while linked (isWanted = mirrorsNow), so it needs a hook of its own. A main left alone for 25 s after opening its show produced no such edit (0 changes), so a restarted main should stay fresh; not tried with an audio device or a tracker.
- **Not verified:** No audio device in the container, so the silence itself was not heard; the processing switch was seen in the log.

#### pair-C3: Network settings that reach the other computer are stored there and never applied: after a takeover the backup sends to the old targets and does not receive the tracking

`Source/gui/NetworkTab.h:4683`, `Source/gui/NetworkTab.h:4688`, `Source/Network/Pair/PairTreeMirror.h:138`, `Source/MainComponent.cpp:16703`. Since: beta78.

- **Mechanism:** Every handler of the Network tab writes the tree and then applies by hand (updateOSCManagerConfig, updateTrackingReceiver, the OSCQuery server). A write that comes by the tree alone is applied only when its origin tag is MCP: `return WFSNetwork::getCurrentOriginTag() == WFSNetwork::OriginTag::MCP;`. TreeMirror::apply sets the property under PeerWriteScope with no such tag, so noteExternalNetworkWrite returns at once. The seat has the same hole: with the same channels it calls handleConfigReloaded only when `applied.reshaped > 0` or the patch changed, and a target's address or a tracking switch is a plain value. OSCManager keeps its old targets, the tracking receiver is not started. By reading, the list of allowed senders of the OSC source filter stays old too. The digest compares the tree, so both computers say 'same show'.
- **Trigger:** (1) Main and backup linked. On the main, change a target's port or address, or switch Tracking on. Let the main die. (2) Or: the backup's copy of the show is older and holds another target address; the two link, the seat corrects the value; the main dies. (3) Or: change a target's port at the backup's screen: the main shows the new port and goes on sending to the old one.
- **Check:** Reproduced with two real apps in two network namespaces. Target 9010 -> 9020 on the main: the main sends to 9020; after the main is killed the backup's target list says 9020 and its datagrams arrive on 9010 ({9010: 4, 9020: 0}). Edit at the backup's screen: both shows say 9010, the main still sends to 9020. Backup launched with 9011 in its file: log 'networkTSport (9011 -> 9010)', its list says 9010, after the takeover it sends to 9011. Tracking on at the main: the main opens UDP 7000, the backup never does, not after the takeover either; inStep 1 all along.
- **Second reader:** My own harness: two real apps in two network namespaces. (1) Backup's network.xml held target port 9333, the main's 9010. After the link the backup's log says 'networkTSport (9333 -> 9010)' and its target list says 9010. The port was then set to 9020 on the main; both lists say 9020, inStep 1, and the main sends to 9020 (7 datagrams). After the main is killed the backup's list says 9020 and its datagrams go to 9333, the value it read at launch ({9010:0, 9020:0, 9333:5}). So neither the seat nor the edit was applied. (2) Tracking protocol and switch set on the main: the main opens UDP 7000, the backup never does, not after the takeover either, though its show says tracking on. (3) The source filter, which the first reader only read: RegisteredOnly set on the main, the main refuses a stranger's message, the backup after the takeover accepts it (X became 4.4). Code: NetworkTab.h:4683-4691 returns unless the origin tag is MCP; MainComponent.cpp:16703 calls handleConfigReloaded only for reshaped > 0 or a changed patch. No other path applies them. beta78's change log promises that edits reach the other computer. Not in the earlier audits.
- **Fix:** Let NetworkTab treat a write under Pair::isPeerWrite() as external (isExternalWrite), and call the same applyExternalChange after a seat that changed anything under Network or Tracking. A pair_check case: change a target on the mock main, take over, look at where the datagrams go.
- **Before fixing:** The backup's screen does not change either: only the UDP and TCP port boxes follow the tree (NetworkTab.h:4633-4639). After the edit on the main the backup's Network tab still shows 9010. This has a second effect: saveTargetToValueTree (NetworkTab.h:5852) writes the whole row from those stale fields. One press on Rx in that row at the backup put the port back from 9020 to 9010 in the show of BOTH computers. PairTreeMirror.h:138 is a comment; the write under PeerWriteScope is at 146-151. The fix works, and isExternalWrite() alone covers the seat too, because the seat also runs under PeerWriteScope; no separate call is needed. Side effect to handle: applyExternalChange calls updateOSCManagerConfig, which also applies the receive ports from the tree. With this fix alone, every target change on one computer makes the other one move to a receive port that came from its partner. Fix pair-C17 together with it. The OSCQuery switch and port were not run.
- **Not verified:** The OSC source filter's allowed list and the OSCQuery switch were read, not run.

#### pair-C4: A patch changed on the main after the two have linked does not reach the backup, and both say "same show"

`Source/Network/Pair/PairTreeMirror.h:165`, `Source/Network/Pair/PairShow.h:89`, `Source/Network/Pair/PairDigest.h:153`, `Source/MainComponent.cpp:16416`. Since: beta78.

- **Mechanism:** AudioPatch is a part 'of this computer' for the mirror, so a patch edit is not sent; nothing asks for a seat when it changes (the callers of pairWantSeat are shape changes, asks and Realign); and it is left out of the digests whatever the switch says. The patch travels only when some other event brings a seat. The plan's decision 3 ('take the main's ... The main is told when the two differ') is not met either.
- **Trigger:** Default settings ('Audio patch: the main's'). Link, then repatch an input or an output on the main in the patch window, as one does at a sound check. Start. Later the main dies.
- **Check:** Reproduced with two real apps: patch_set input 1 -> hardware 20 on the main; 12 s later the main has 20, the backup still 1, inStep 1 on the backup, peerInStep 'yes' on the main, no alarm, nothing in the log.
- **Second reader:** With default settings: on the main input 1 -> hardware 20 and output 2 -> 30. At 5, 10 and 15 s the backup still has 1 and 2, inStep 1, the main's peerInStep 'yes', nothing in either log. After Realign the backup takes both ('patchData (the patch)' twice). I also did it with a real click in the Input Patch window: main {1:[20]}, backup {1:[1]}. So the path the first reader had not run behaves the same. The digest leaves AudioPatch out (PairDigest.h:119, 209, 316), the mirror refuses it (PairTreeMirror.h:165), and no caller of pairWantSeat looks at the patch. The plan promises the opposite: 'Audio patch: down the link only with the backup's switch on' and 'The main is told when the two differ'. It is not in the plan's 'Not done' list.
- **Fix:** On the leader, a change of patchData asks for a seat (debounced); with the switch on, the follower counts the patch in its comparison; with it off, say it is another patch rather than 'same show'.
- **Before fixing:** PairDigest.h:153 is the class constructor; the places that leave the patch out are 119, 209 and 316. Workarounds that hold: press Realign, or anything that causes a seat (a new link, a channel added). The fix works. A patch taken while this computer's own processing runs (kept on at its own screen, pairProcessingKeptHere) would change the routing live, so it should wait or be refused in that case.
- **Not verified:** The patch was changed through patch_set, not by a click in the patch window; both write the same property.

#### pair-C5: A main that comes back and follows takes the backup's own audio patch, although the backup was told to keep a patch of its own

`Source/MainComponent.cpp:16628`, `Source/gui/RedundancyPanel.h:350`, `Source/Network/Pair/PairManager.h:67`. Since: beta78.

- **Mechanism:** applyPairSeat reads `const bool takePatch = pairManager.getSettings().takePatch;` whatever this computer's role is. The setting is described as the backup's ('a backup takes the main's audio patch'), it is true by default, and the button is enabled for a backup only (`takePatchButton.setEnabled (backup)`), so a main always has it on and cannot switch it off. The computer that leads does not say in its seat that its patch is its own.
- **Trigger:** Backup set to 'Audio patch: its own' because it has another interface. The main is quit and started again while the backup carries the show, or the operator uses Hand over. The main follows and gets the backup's show, patch included. Then Take over on the main.
- **Check:** Reproduced with two real apps. Main inputs 1-3 on hardware 1-3, outputs 1-2 on 1-2; backup, own patch, inputs 1-3 on 9-11, outputs 1-2 on 33-34. After the restart of the main its log says '2 value(s) ... taken from the other computer's show: InputPatch# patchData (the patch); OutputPatch# patchData (the patch)', and patch_get on the main gives inputs 1-3 on 9-11 and outputs 1-2 on 33-34. After /wfs/pair/takeOver it leads with that patch, and its system.xml holds it after it is closed (a backup copy of the file is in backups/).
- **Second reader:** Backup with pairTakePatch=0 and its own patch stored (inputs 2, 3 on hardware 10, 11; outputs 1, 2 on 33, 34); main inputs 1-3 on 1-3, outputs 1-2 on 1-2. The main is closed, the backup sends, the main is started again and follows. Main's log: '2 value(s) and 0 part(s) taken from the other computer's show: InputPatch# patchData (the patch); OutputPatch# patchData (the patch)'. The main's patch is then inputs 2, 3 on 10, 11 and outputs 1, 2 on 33, 34. After /wfs/pair/takeOver it leads with that patch; after it is closed its system.xml has been saved again (two files in backups/). Code: MainComponent.cpp:16628 reads takePatch with no look at the role. The help text and decision 3 of the plan describe the switch as the backup's only. Nothing in the documents says a main takes the backup's patch.
- **Fix:** Take the patch only when this computer's role is backup and its switch is on; for a main that follows, only when the backup's switch says the two patches are the same one (send the switch in the hello or with the seat).
- **Before fixing:** 'A main cannot switch it off' is true of the button in the Main role (RedundancyPanel.h:350), but there is a way round: choose Backup, press the button, choose Main again. apply() keeps the switch whatever the role is (line 433). pairTakePatch=0 in the settings file does the same. The proposed fix is right. The short form (take the patch only when this computer's role is backup and its switch is on) already removes the harm. The cost is that a patch changed on the backup while the main was away does not come back to the main.

#### pair-C6: With the backup on its own patch, moving an input in the list on the main shifts the backup's input patch: the inputs between the two places get their neighbour's hardware input

`Source/Parameters/WFSValueTreeState.cpp:4117`, `Source/Parameters/WFSFileManager.cpp:1030`, `Source/MainComponent.cpp:16267`. Since: beta78.

- **Mechanism:** The show is taken whole through loadCompleteConfigFromFolder (folder, false), on the ground that 'the channel lists carry each row with its channel, by number'. For inputs that is not so when only the order differs: applyInputChannelInventory ends with `inputs.moveChild (from, target, nullptr);`, and its comment says why the patch rows are not moved: 'the rows are about to be overwritten wholesale by the file's own patchData'. With leavingAudioPatchOut nothing overwrites them. Outputs are right: they go through moveOutputChannelNodeAndRow.
- **Trigger:** Backup with 'Audio patch: its own'. On the main, drag input 1 to place 8 (or link two shows whose inputs are not in the same order).
- **Check:** Reproduced with two real apps. Before, input n is on hardware n on both. After input_move 1 -> 8 on the main: main {2:[2], 3:[3] ... 1:[1]}, backup {2:[1], 3:[2], 4:[3], 5:[4], 6:[5], 7:[6], 8:[7], 1:[8]}. The outputs, moved in the same run, are right on both. In step: yes, no alarm.
- **Second reader:** Backup with pairTakePatch=0, both patched n on n. input_move 1 -> 8 on the main. Main afterwards {2:[2],3:[3],4:[4],5:[5],6:[6],7:[7],8:[8],1:[1]}, backup {2:[1],3:[2],4:[3],5:[4],6:[5],7:[6],8:[7],1:[8]}; inStep 1, no alarm. output_move 1 -> 5 in the same run is right on both. Code: applyInputChannelInventory moves the nodes only (WFSValueTreeState.cpp:4116-4117), its comment counts on the file's patchData to overwrite the rows, and importSystemConfig leaves that out when leavingAudioPatchOut (WFSFileManager.cpp:1030). CLAUDE.md states the wrong assumption ('the channel lists carry the rows by number'). loadCompleteConfigFromFolder(folder, false) is new in beta78.
- **Fix:** When the patch is left out, move each input's row with its node (the way moveInputChannel does), or rebuild the rows by channel number from a copy taken before the load. Extend pair_check's own-patch case, which removes a channel, with a reorder.
- **Before fixing:** The fix works in the form 'move the row with the node when the patch is left out'. The flag has to be passed to applyInputChannelInventory, which does not know it today. Moving the rows always would be wrong for ordinary loads, as the comment there says. Only backups set to keep their own patch are affected, which is not the default. I keep High because every input between the two places is wrong after a takeover and both screens say 'same show'.

#### pair-C7: After the backup has taken a show with other channels, one patch edit or one single-section Store on the main leaves the backup with a show folder that no longer opens

`Source/MainComponent.cpp:17697`, `Source/MainComponent.cpp:16122`, `Source/Parameters/WFSFileManager.cpp:3529`, `Source/Parameters/WFSFileManager.cpp:936`. Since: beta78.

- **Mechanism:** After a take whole the backup's files are deliberately left alone and holdAutoSaves keeps the new channel list out of system.xml until the show is stored. The 'store' command goes round that: with fewer than six names it calls saveSystemConfig or saveInputConfig directly, so system.xml and inputs.xml come from two channel lists. saveSystemConfig also sets systemConfigSynced again, which ends the hold. The command is sent for every section file the main writes, so by reading the main's own auto-save of system.xml, 3 s after a patch edit, does the same with nobody pressing Store.
- **Trigger:** The main's show has nine inputs, stored whole. The backup has last week's copy with eight. They link; the backup takes the show whole. On the main press Store Input Config on the Inputs tab, or Store System Configuration. Restart the backup with --unattended while the main is off.
- **Check:** Reproduced with two real apps, with the long press on the real buttons. Store System Configuration: backup's files afterwards 9 channels in system.xml, 8 in inputs.xml. Store Input Config: 8 and 9. The main's own folder is consistent both times. The backup's next launch: 'Project not opened: its system.xml and inputs.xml disagree about the channel list ... Load cancelled'.
- **Second reader:** Main stored with 9 inputs, backup's folder with 8, linked, taken whole (backup's files still 8/8). Long press on the real buttons: Store System Configuration -> backup system.xml 9, inputs.xml 8. Store Input Config -> system.xml 8, inputs.xml 9. The main's folder is 9/9 each time. Next unattended launch of the backup without the main: 'Project not opened: its system.xml and inputs.xml disagree about the channel list ... Load cancelled'. Also run, which the first reader had only read: one click in the main's Input Patch window with nobody pressing Store. Three seconds later the main auto-saves system.xml, the backup logs 'Saving system config' and 'stored as the other computer did (system.xml)', and its folder is 9/8 and does not open.
- **Fix:** While the backup's files do not match its state (systemConfigSynced false), answer any 'store' by saving all six files, or by none and saying so.
- **Before fixing:** A single patch edit on the main is enough, with no Store at all. The path through the main's auto-save is shown by this. A later Store Complete Configuration on the main repairs the folder, and the previous files are in the backup's backups/. The fix (all six files, or none and say so, while isSystemConfigSynced() is false) works. A folder chosen on the backup and never loaded also has that flag false; saving six files there would replace files nobody read, so 'none, and say so' is the safer choice when no show was taken from the main.
- **Not verified:** The path through the main's auto-save after a patch edit was read, not run.

#### pair-C8: What adds or removes a piece at the following computer is undone within two seconds (map and gradient shapes, sampler sets, network targets), and a snapshot recalled there leaves a mix of two scenes on both computers

`Source/Network/Pair/PairTreeMirror.h:352`, `Source/MainComponent.cpp:3480`, `Source/Parameters/WFSFileManager.cpp:3324`, `Source/GradientMap/GradientMapEditor.h:2929`. Since: beta78.

- **Mechanism:** The mirror sends values only. A child added or removed on the follower calls onShapeChanged, which asks for the leader's show, and the seat replaces the pieces with the leader's. The rule is meant for channels, but it takes everything that is a child node. The gradient-map editor removes and appends all shapes at every edit, so moving one shape is lost too. A snapshot recall writes values, which go up, and copies the gradient layers and the sampler with copyPropertiesAndChildrenFrom, which do not: positions of the new scene, gradient maps and sampler sets of the old one, on the main as well. The change log promises that 'Edits made at either computer's own screen ... reach the other one' and calls the follower 'a second seat'. Only an INFO line in the follower's log says anything.
- **Trigger:** At the backup's screen while it follows: draw a rectangle on the Map, add a gradient shape, add a network target; or Reload Snapshot on a snapshot whose gradient map is not the present one.
- **Check:** Reproduced with two real apps. `map_shape_add`, input_gradient_shape_add and network_target_create at the backup, all three answered as done, all gone on the backup and never on the main; log '0 value(s) and 3 part(s) taken from the other computer's show'. With the real Reload Snapshot button at the backup: snapshot X = -4 and no gradient shape, present state X = 4 and one shape; afterwards X = -4 and one shape on both, inStep 1.
- **Second reader:** At the following backup map_shape_add, input_gradient_shape_add, network_target_create and input_sampler_create_set, each answered as done. 0.4 s later all four are gone on the backup and never on the main; a renamed input in the same run did go up. Log: '0 value(s) and 4 part(s) taken from the other computer's show: Network# (its pieces); MapShapes# (its pieces); GradientLayer#1 (its pieces); Sampler# (its pieces)'. The same shape added on the main reaches the backup. With the real Reload Snapshot button at the backup: the snapshot holds X -4 and 1 gradient shape, the present state X 4 and 2 shapes. Afterwards X -4 and 2 shapes on both computers, inStep 1. Control, the same button at the main: X -4 and 1 shape on both.
- **Fix:** Carry these lists: send the new content of the parent node (GradientLayer, MapShapes, Sampler, Network) as one change, or let the follower send such a part up whole. A snapshot recalled at the follower could go up as a command that the main carries out from its own file. Until then refuse the edit on the follower, with a message on screen.
- **Before fixing:** The sampler set at the follower was run as well and is lost too. The rule itself is documented in the plan and in CLAUDE.md ('the tree's SHAPE is not mirrored', the follower asks for the leader's show), but only for channels as its reason; the change log promises that edits at either screen reach the other one. The edits usually vanish in well under two seconds. WFSFileManager.cpp:3329 is the line that copies the layer (3324 is its comment). High is for the snapshot case, which leaves a wrong scene on the computer that is sounding; the lost shapes alone would be Medium, since the operator sees them go.
- **Not verified:** Sampler sets at the follower and the recall by MIDI note there were read, not run.

### Medium

#### pair-C9: With two addresses given for the main (two network paths), losing the first path still makes two mains, although the second path works

`Source/Network/Pair/PairManager.h:943`, `Source/Network/Pair/PairManager.h:946`, `Source/Network/Pair/PairLink.h:319`, `Source/Network/Pair/PairSeat.h:123`. Since: beta78.

- **Mechanism:** A break is mended without a change of seat only when the socket itself fails. When a path goes silent (a switch, or a cable at the far end), the timer calls linkLost() first and link.dropConnection() after. The backup is then "alone" and sending. The link's thread dials the second address and is linked 150 ms later, but both computers now declare sending and not fresh, so the result is bothSending until an operator chooses. The field's help text offers this set-up: "Two addresses separated by a space for two network paths".
- **Trigger:** Backup with Main's address "10.9.0.2 192.168.77.2", linked over the first. Cut the first network somewhere other than at the backup's own port.
- **Check:** Two real apps joined by two veth networks, with iptables dropping everything on the first. Backup log: 46:36.999 "lost (silent for 1000 ms)", "Backup - sending [alone]"; 46:37.150 "linked to 192.168.77.2", "Two mains! [bothSending]". With the backup's own interface taken down instead, the socket fails at once, the link is mended over the second path and no seat moves.
- **Second reader:** Two processes with the real Pair::Manager in two network namespaces joined by two cables. Path 1 swallowing everything: backup 'lost (silent for 1000 ms)' and 'Backup - sending [alone]', 150 ms later 'linked to 192.168.77.2', 'Two mains! [bothSending]' on both. The help text (Resources/lang/en.json:3739) offers 'Two addresses separated by a space for two network paths'.
- **Fix:** When the silence is up and more than one address is known, drop the connection first and treat it as a break: keep the seat while the link's thread tries every address once (150 ms each). Take over only if none answers, or if no hello comes. Either way, say in the help text what a second address does and does not protect against.
- **Before fixing:** The trigger is wider: the cut need not be 'somewhere other than at the backup's own port'. With the far end of the cable taken down, so that the backup only sees its carrier go (what a pulled cable does on Linux), it is two mains as well. Only an interface switched off by the administrator on the backup is mended without a change of seat. It also happens the other way round, with the backup leading and the main following. Fix tried on a copy: when a computer that FOLLOWS finds the link silent, do not call linkLost(); only dropConnection() once for that connection, and let the existing break logic decide. Do it for a main that follows too, not only 'when more than one address is known': it knows no addresses, and its accept already waits 300 ms. Result: seats kept in both directions; when the leader is really gone the takeover comes after about 1.31 s instead of 1.0 s. A main whose process is frozen while its system still accepts connections would be waited for up to 2 s more.
- **Not verified:** Windows and macOS were not tried.

#### pair-C10: A main restarted while its backup carries the show can come back as a second main, because a controller's message reaches it before the backup dials

`Source/Network/Pair/PairManager.h:333`, `Source/Network/Pair/PairLink.h:260`. Since: beta78.

- **Mechanism:** The restarted main sends from launch and is fresh only until the first control message is dispatched. The backup dials once a second, or once in two or more seconds when a first address does not answer. If the main's OSC port opens and a controller is heard before that dial, its hello says sending and not fresh, and the pair is "Two mains!" instead of the main following. The only margin is the time the main takes to open its show, since OSC listening starts after the network section is loaded.
- **Trigger:** The main crashes in a show with controllers sending all the time and is started again; the backup's dial comes late.
- **Check:** Real Debug app started with 40 to 50 messages a second arriving. OSC began to listen 2.4 s after the link did. A mock backup that dialled up to 2.5 s after the link opened found it fresh and it followed; one that dialled at 3.5 s got "Two mains!". With a dial once a second, all 6 restarts were still fresh.
- **Second reader:** Real app as main, started again and again with 100 control messages a second arriving; the backup a real Pair::Manager that sends, not fresh, dialling as the app does. One address: 'Two mains! [bothSending]' in 3 of 68 restarts. In the one failing run where the dial was timed, it came 0.96 s after the main began to listen. Two addresses, the first path dead, so a dial about every 2 s: two mains in 7 of 12 restarts; every dial later than about 1.0 s failed and every earlier one was followed.
- **Fix:** Let a restarted main wait a short time (about 2 to 3 s, or until a first dial) before what it hears counts as having acted. Or declare in the hello how long the computer has been up and at work, and let one that has just started follow.
- **Before fixing:** Raised to Medium. It happens with the backup's normal one-second dial, which the first reader had not seen, and in more than half the restarts when the backup has two addresses and the first does not answer, a set-up the help text offers. On a machine at rest the main's OSC opens 0.7 s after its link even in a Debug build, not 2.4 s, and the main stops being fresh at about 1.0 s, so the margin is no longer than one dial interval. A Release build was not measured: it should be quicker and so worse, while an audio device that is slow to open makes it better. The first fix is good: nothing heard counts as having acted until the link has listened for about 3 s or a first connection has come. A fixed 1 to 2 s would not cover two addresses.
- **Not verified:** Not reproduced with the backup's normal one-second dial. The time between link and OSC on a Release build was not measured; it will be shorter, so the chance is larger there.

#### pair-C11: A slip in the address field of the Redundancy section erases the address without a word, breaks a linked pair, and leaves a main that any computer may link to

`Source/gui/RedundancyPanel.h:421`, `Source/gui/RedundancyPanel.h:438`, `Source/gui/RedundancyPanel.h:180`. Since: beta78.

- **Mechanism:** apply() runs when the field loses the focus. It removes every address that is not a complete IPv4 address and saves what is left, possibly nothing. The port and the timeout keep their old value when the text is wrong; the addresses do not. The settings then differ from before, so the pair is started again and the link drops. On a main an empty list means 'take whichever computer asks'. Nothing is logged or shown about the address left out.
- **Trigger:** On a main linked to its backup, click into Backup's address, type one character too many (127.0.0.1.) or an unfinished address, and click elsewhere, for example to look the address up.
- **Check:** Run on the app as main with a linked mock backup. After the click elsewhere the field was empty, WFS-DIY.settings held pairPeers="", the link was closed, and the seat went from 'Main - sending, linked to 127.0.0.1' to 'Main - alone - not linked - The other computer is lost'. The log says nothing about the address.
- **Second reader:** Run with two real apps joined by a veth pair, which the first reader had not done. Main linked to its backup at 10.9.0.2; one '.' typed at the end of Backup's address, then a click elsewhere. WFS-DIY.settings holds pairPeers="". Main: 'Main - alone', 1.4 s later 'linked to 10.9.0.2 (backup, sending)', 'Two mains! [bothSending]'. Backup: 'link lost', 'Backup - sending [alone]', then 'Two mains!'. Neither log says anything about the address left out, although PairManager.h:123 does log it for one read at launch.
- **Fix:** As for the port: when any part of the text is not an address, put the stored addresses back, change nothing, and say in the status bar that an IPv4 address in numbers is needed.
- **Before fixing:** What a real backup does is now known: it takes over at once, the link comes back by itself, and both computers send until an operator chooses. The red alarm and its button mend that. The erased address is not mended and is not mentioned anywhere.
  The break itself is the documented rule for a change of address (redundancy-plan.md line 146), so any correct change of the address does the same: see pair-C23. The fix proposed is right.
- **Not verified:** What a real backup does at that moment was not run. By the rules it takes over when the link is lost, and the two then both send until somebody chooses.

#### pair-C12: With a third computer set as backup of the same main, the real backup cannot link again after any break

`Source/Network/Pair/PairLink.h:365`, `Source/Network/Pair/PairLink.h:333`, `Source/Network/Pair/PairLink.h:260`. Since: beta78.

- **Mechanism:** While the main serves its backup it accepts nothing else, so the other computer's connections wait in the system's accept queue. That computer gives each up after 2 s without a hello and dials again, so dead connections pile up, one every two seconds or so. After a break the main takes them oldest first. Each one ends at once, and a connection that did not last costs `wait (1000)`. The backup's new connection waits behind them, is given up after 2 s, and becomes one more dead entry. The queue grows as fast as it is emptied. A main that names its backup's address refuses the stranger, but by reading it pays the same second for each (return nullptr, then wait (1000) at line 260).
- **Trigger:** Main and backup linked. A spare computer still set as Backup with the same main's address is switched on. After 40 s, restart the backup.
- **Check:** Test program with three real Managers on loopback. After 40 s with the spare on and a restart of the backup: "NOT linked for good after 60.0 s: alone / waiting / spare waiting". Without the spare: linked after 3.1 s, which includes the 3 s the test waits to be sure.
- **Second reader:** Three real Managers in three namespaces. With the spare on for 40 s the main's accept queue held 20 dead connections (ss Recv-Q). The backup was then restarted: not linked again in 60 s; the main took one dead connection a second. Without the spare: linked after 0.1 s.
- **Fix:** When a connection is wanted, empty the accept queue and keep the newest one from a known address. Do not wait a second after a refused or already dead connection. Also accept and close strangers at once while linked, with one log line naming them.
- **Before fixing:** The case the first reader only read is real: a main that names its backup's address is hit just the same (20 in the queue, not linked in 60 s), so naming the address is no protection. After the break the restarted backup says 'waiting', and if the main then fails it takes nothing over. On the fix: emptying the queue and keeping the newest connection works when the main names its backup (linked after 0.1 s). With no address named, the newest one was the spare's: the main took the spare and the real backup stayed 'waiting'. So prefer the address of the last linked peer, or tell the operator to name the backup. 'Accept and close strangers at once while linked' must not close a connection from the backup's second address, or the fix of pair-C9 cannot work. Windows and macOS were not tried.
- **Note:** Mend this one before giving the main an address to dial (pair-C28).
- **Not verified:** The case of a main that names its backup's address was only read.

#### pair-C13: `/wfs/pair/takeOver` in an OSC bundle is never acted on by the computer that follows, the one it is meant for, and nothing says so there

`Source/Network/Pair/PairGate.h:251`, `Source/Network/OSCManager.cpp:2764`, `Documentation/redundancy-plan.md:283`. Since: beta78.

- **Mechanism:** handleIncomingBundle has a branch for the pair's commands, with the comment "as outside a bundle (Go.dot sends its cues' messages in bundles)", and the plan says "Alone or inside a bundle, the same". But on a computer that follows the gate is closed, and Gate::passesWhileClosed only looks at a plain message: a bundle goes to the ring and is not read. So takeOver, which only applies to a computer that holds, does not work in a bundle on a computer that follows. handOver in a bundle works, because the leader's gate is open.
- **Trigger:** A Go.dot cue with several messages, one of them /wfs/pair/takeOver, or any controller that sends bundles, while the backup follows.
- **Check:** Run on the app as backup under a stand-in main. takeOver in a bundle of two messages: state still following, no line in the log. takeOver alone in a bundle: the same. takeOver as a plain message: leading. handOver in a bundle on the computer that then leads: following.
- **Second reader:** Run with two real apps, each datagram sent to both. takeOver in a bundle with a position: main leading, backup following, no line in the backup's log. takeOver alone in a bundle: the same. takeOver as a plain message: backup leading, main following. handOver in a bundle: seats change back. Read: Gate::passesWhileClosed (PairGate.h:251) only compares the first bytes with a plain address, and its comment says 'A bundle never passes: none of these is sent in one', against OSCManager.cpp:2764 '(Go.dot sends its cues' messages in bundles)'. The leader's stream cannot bring it either: pairCommandArrived returns when dispatchingFromPair (OSCManager.cpp:1028).
- **Fix:** In the gate, let the pair's commands out of a bundle: when a bundle is held, look for messages under /wfs/pair/ and pass those on as plain messages. At the least log that a command came in a bundle and was held back, and correct the plan.
- **Before fixing:** The plan's sentence is at redundancy-plan.md:284 (the end of the list item that begins at 283). The only trace is on the leader, whose log says 'takeOver ... refused (not-holding)', which points the reader the wrong way. handOver, and realign in a bundle, work because the leader's gate is open: handOver to both is the workaround while the main is alive. The proposed fix has no harmful side effect that I found: the copy left in the ring can be replayed at the takeover, but its command is then refused because the seat has just changed.
- **From the other finding on this (Source/Network/Pair/PairGate.h:250):** Pair linked, backup following. Send the bundle [/wfs/pair/takeOver] to the backup, as a Go.dot cue with Bundles on would. The plan says two things: line 160 (R2, written first) says of the gate 'never a bundle', line 283 promises that bundles work. The handling of bundled commands came later (3f5c26e, with the comment about Go.dot) and the gate was not changed with it. realign in a bundle is ignored by the follower too, but there the leader acts on it. The fix is sound: takeBack() uses the same test, so both places stay consistent, and a mixed bundle replayed after the takeover has its takeOver refused, since the seat has just changed. Correct the comment at PairGate.h:250.
- **Note:** Found by two readers independently.
- **Not verified:** Whether Go.dot sends a cue with a single message as a bundle or as a plain message.

#### pair-C14: `/wfs/pair/keep` sent to both computers of two mains lets the network's timing decide which one keeps the show, and the other one's live state is then replaced

`Source/Network/Pair/PairSeat.h:207`, `Source/MainComponent.cpp:17944`, `Documentation/redundancy-plan.md:101`. Since: beta78.

- **Mechanism:** The plan says a command sent to both is acted on only by the machine it applies to. That holds for takeOver and handOver. With two mains both are bothSending, so `keep` applies to both. The first to get its copy keeps the show and asks the other to hold; the other's copy is then refused because the seat has just changed. If both act on their copies, each asks the other to hold, both follow for a moment, and the rule by role gives it to the main. Go.dot sends every message to both hosts, so an operator cannot say which computer is meant. The one that loses takes the other's whole show.
- **Trigger:** The link comes back after both computers worked on their own ("Two mains!"). A Go.dot or QLab cue with both processors as targets sends /wfs/pair/keep.
- **Check:** Run on the app as main in bothSending against a stand-in backup. The backup's copy acted on first: the main ends following. Both copies acted on at once: the main goes leading, following, leading within 10 ms.
- **Second reader:** Run with two real apps. The link was cut, input 1's X set to 2.0 at the main and 3.0 at the backup, the link brought back: bothSending on both. /wfs/pair/keep then sent to both, one datagram after the other. Six runs: in three the backup kept the show and the main took its state (X 3.0 on both), although the main's copy had been sent first; in three the main kept it (X 2.0 on both). The other computer's copy was refused with 'the seat has just changed'. Read: PairSeat.h:207 lets keep through on any machine that is bothSending; the plan's line 101 ('Sent to both, only the machine they apply to acts') cannot hold for it.
- **Fix:** Refuse `keep` without an argument over the network, and take the role to be kept as an argument (`/wfs/pair/keep "main"`), so that both computers read the same choice. Say in the plan and the node's description that the plain form must go to one computer only.
- **Before fixing:** The first fix proposed has a side effect: refusing keep without an argument over the network breaks the tablet, whose 'Make this the main' button sends the plain command to the one processor it names (redundancy-plan.md, W2, W3 and T2 to T4). Keep the plain form. A way that serves both: a backup that gets a plain keep waits a few hundred milliseconds and leaves it if the main has kept meanwhile, so that sent to both the main always keeps, and sent to the backup alone it still works. The role as an optional argument can come on top. The double change of seat (both acting at once) was not seen in my six runs.
- **Not verified:** Not run with two real apps, nor with a real Go.dot; that it sends to both hosts is from the plan.

#### pair-C15: At the first link the main's snapshot files replace the backup's files of the same name with no copy kept, so work done on the backup before linking is gone for good

`Source/MainComponent.cpp:17746`, `Source/MainComponent.cpp:17491`, `Source/Parameters/WFSFileManager.cpp:2225`. Since: beta78.

- **Mechanism:** applyPairSnapshotList asks for every snapshot whose fingerprint is not the main's, and applyPairFile writes it with target.replaceWithData. Every other way of replacing a snapshot first makes a copy in backups/snapshots (createBackupIn). Which file is the newer one is not looked at, and only the folder's name says that it is the same show, so another show in a folder of the same name loses its snapshots of the same names too. The plan's first wording had 'Its files are set aside in backups/ first'.
- **Trigger:** Prepare scenes on the backup computer at home, in a copy of the show; at the venue the two link before the folder was copied back to the main.
- **Check:** Reproduced with two real apps: 'Scene 1' on the backup with other content than on the main. 3 s after the link the backup's file is the main's, and no file under its show folder holds its own version any more. Log: '1 snapshot file(s) asked of the other computer', 'snapshots/inputs/Scene 1.xml written, as on the other computer'.
- **Second reader:** 'Act 1' stored on each computer with other content, the backup's file the newer one. Six seconds after the launch of the linked backup its file is byte for byte the main's; no file under its show folder holds its own version, and backups/ has no copy. Log: '1 snapshot file(s) asked of the other computer', 'snapshots/inputs/Act 1.xml written, as on the other computer'. Control: storing over the same name on the main leaves 'backups/snapshots/Act 1_<date>.xml' there. applyPairFile (MainComponent.cpp:17721-17755) calls neither createBackupIn for 'put' nor for 'delete'.
- **Fix:** Call createBackupIn (target, getSnapshotBackupFolder()) before the write and before a delete, and say on screen how many snapshots were replaced.
- **Before fixing:** It is the same for every later Store or Update on the main while linked: the backup keeps no copy of its own then either (the control run shows it), only not at the first link. It also works the other way round: a restarted main that follows has its files replaced by the backup's. The fix works. createBackupIn returns false when the copy cannot be made; the write should then be left out and said.

#### pair-C16: A show that arrives on the backup during a timed fade stops that fade there: the source stays where it was on the way until the main has been at rest for a second or two, then jumps

`Source/Network/OSCParameterRamper.h:103`, `Source/MainComponent.cpp:16700`, `Source/Network/Pair/PairShow.h:277`. Since: beta78.

- **Mechanism:** Main and backup run the fade each on its own. applyDifferences writes the main's value of that moment, a few centimetres off, and the ramper's takeover rule ('the newer write wins - drop the ramp') takes it for somebody's hand. Fade steps are not mirrored, and the two are compared only when the main's show is at rest, so nothing mends it before the end, and 'same show' stays displayed. A seat comes in the middle of a show whenever a piece is added or removed on the main (map shape, gradient shape, sampler set), on Realign, and after a break of the link that was mended.
- **Trigger:** `/wfs/input/positionX 2 5.0 10.0`, and after 3 s draw a shape on the main's Map. If the main dies before the end of the fade, the backup takes over with the source left on the way for good.
- **Check:** Reproduced with two real apps: fade from -5 to 5 in 10 s, map shape at 3 s. Main 0.68, 2.86, 5.00; backup -1.34 from second 3 to second 12, then a jump to 5.00. inStep 1 during those nine seconds.
- **Second reader:** `/wfs/input/positionX 2 5.0` over 8 s from -5. With no event the two agree within 0.03 m all the way. Map shape added on the main at 2.5 s: main -0.50, 0.62, 1.78 ... 5.00; backup stands at -0.99 from 3.6 s to 9 s, then jumps to 5.00; inStep 1 during that time. Realign at 2.5 s: the same, backup held at -1.61. Main killed during the fade after a Realign: the backup stands at -1.86 eight seconds later, state 'alone'. The ramper's takeover rule (OSCParameterRamper.h:95-110) drops the ramp because the seat wrote the main's value of that moment.
- **Fix:** Leave out of applyDifferences a parameter that is being faded here (isRamping), or send the running fades with the seat (target and time left) and start them again.
- **Before fixing:** Only timed fades. A movement by AutomOtion of 8 s went on through the same seat (backup within 0.1 m of the main to the end). The write is PairShow.h:241 (277 is the reordering of sections) and the call MainComponent.cpp:16699. Editing a gradient map on the main sends a seat at each edit, so it is a trigger as well. The first fix (leave a parameter with isRamping out of applyDifferences) works; if the main's fade had been stopped by hand, the backup's goes on to its target and the show check mends it afterwards.
- **Not verified:** A fade already running when the backup links is not carried either, by the same reading; not run.

#### pair-C17: The UDP and TCP receive ports are treated as the show's: changing the port on the backup changes it in the main's show, and the main stops listening on its own port at the next change of a network setting

`Source/Network/Pair/PairTreeMirror.h:177`, `Source/gui/NetworkTab.h:3370`, `Source/Network/OSCManager.cpp:332`. Since: beta78.

- **Mechanism:** isOfThisComputer lists networkInterface and networkCurrentIP but not networkRxUDPport and networkRxTCPport, though the plan's own survey has 'the ports' among what is not to be mirrored, and /pair/ports exists because the two may differ. The edit goes up and sits in the main's tree. updateOSCManagerConfig reads the port from the tree each time any target changes, sees another port, and closes and opens the receiver. The seat does the same the other way: the main's port is written over one chosen on the backup.
- **Trigger:** On the backup port 8000 is held by another program; type 8010 in its Network tab. Later rename a target on the main, or store the show and restart it.
- **Check:** Reproduced with two real apps, typing in the backup's field. After the edit the main's show says 8010 and it still listens on 8000; after a target's name is changed on the main its log says 'OSC stopped listening', 'OSC listening: UDP 8010', and a message sent to port 8000 no longer moves the input.
- **Second reader:** 8010 typed with the keyboard in the backup's UDP Port field. The main's show then says 8010 while it listens on 8000, inStep 1, and a message to port 8000 still works. After a target is renamed on the main its sockets are [8010], its log says 'OSC stopped listening', 'OSC listening: UDP 8010, TCP 8001', and a message to port 8000 is no longer taken. isOfThisComputer (PairTreeMirror.h:169-180) has networkInterface and networkCurrentIP but no port. The plan's survey lists 'the ports' among what is not to be mirrored, and /pair/ports exists because they may differ.
- **Fix:** Add networkRxUDPport, networkRxTCPport and the OSCQuery port to TreeMirror::isOfThisComputer (mirror, seat and digest then all leave them alone).
- **Before fixing:** On the backup itself the typed port is not opened either until a target row changes or the show is opened again. That is an older defect of the Network tab, see additional: network-C4. The fix works. It should come with the one for pair-C3, which otherwise makes this one appear more often.
- **Note:** Fix it together with pair-C3.

#### pair-C18: The tablet's sampler pads do not work on the backup when they were set up on the main: the pad mode, the sampler master switch and the pad-to-input assignment are never sent nor compared

`Source/Network/Pair/PairTreeMirror.h:165`, `Source/Network/Pair/PairTreeMirror.h:179`, `Source/MainComponent.cpp:3154`, `Source/MainComponent.cpp:19559`. Since: beta78.

- **Mechanism:** SamplerControllerMode, samplerEnabled, RemotePadGridLayout and lightpadSensitivity are under the UI node, and lightpadZoneId is in the list of the computer's rows, because a Lightpad is plugged into one computer. The same properties drive the tablet's pads, which are the show's: /remote/pad/touch is streamed to the follower, which looks the pad up in its own mode and its own zones and drops it. After a takeover it also tells the tablet that there are no pads (sendRemotePadConfig (false, ...)). samplerEnabled also decides whether a snapshot recall takes the sampler part (isSamplerMasterOn). Both computers say 'same show'.
- **Trigger:** Main and backup linked. On the main choose Sampler: Remote and give input 1 a pad zone (or start the backup with an older copy of the show, or with none). Press the pad on the tablet, or let the main die and press it.
- **Check:** Reproduced with two real apps for the mode: SamplerControllerMode Remote and zone 0 set on the main, inStep 1; the touch sent to the main is refused on the backup with 'Sampler: remote pad touch ignored - controller mode is 0, not Remote (2)'.
- **Second reader:** SamplerControllerMode Remote, layout 5x3 and pad zone 1 for input 1 set on the main while linked. Six seconds later the backup has mode 0 and layout 0, inStep 1, showMatch 1. A /remote/pad/touch sent to the main reaches the backup by the stream and is refused there: 'remote pad touch ignored - controller mode is 0, not Remote (2)'. After the takeover the backup refuses a touch sent to it directly for the same reason. The values are part of the show's files (the <UI> node in system.xml).
- **Fix:** Carry these with the show when the mode is Remote, or split them: the tablet's pads in the show, the Lightpad's on the computer.
- **Before fixing:** The plan lists the UI node and lightpadZoneId as not to be mirrored, so leaving them out is a decision; that the tablet's pads depend on the same properties is what was missed. A backup whose folder was copied after the pads were set up is right, and the pads can be set at the backup's own screen while it follows. Storing on the main does not help: the backup stores its own values. My touch was for a zone with no input on the main (zone 0), so I did not compare the sound of a cell either.
- **Not verified:** What the tablet shows after the takeover and the effect of samplerEnabled on a recall were read, not run. In the run the main itself had no cell to play, so the sound was not compared.

#### pair-C19: An impulse response imported at the following computer's screen silences the main's IR reverb: the name goes up, the file does not, and neither computer says so

`Source/gui/ReverbTab.h:4561`, `Source/MainComponent.cpp:17401`, `Source/MainComponent.cpp:24827`. Since: beta78.

- **Mechanism:** The import copies the file into the backup's own ir/ folder and writes reverbIRfile, which the mirror sends up. The main looks for that name in its ir/ folder, does not find it, and takes the previous response out. The comparison of media files goes one way only: the follower looks for what the leader has and it lacks (`for (const auto& entry : pairMediaTheirs)`), so a file only the follower has is not mentioned, and showMatch stays yes on both.
- **Trigger:** At the backup's screen, Reverb tab, algorithm IR, Import an impulse response while the main is processing. A sample loaded into a cell there goes the same way, by reading.
- **Check:** Reproduced with two real apps processing on a dummy JACK device, the file being only in the backup's ir/ folder and the two parameters set at the backup. Main's log: 'Reverb algorithm changed to IR', 'Reverb IR "hall.wav" not loaded: the file does not exist'. showMatch 1 on the backup, peerShowMatch 'yes' and no alarm on the main.
- **Second reader:** Both apps processing on dummy JACK devices, algorithm IR with old.wav present and loaded on both. hall.wav put in the backup's ir/ folder only and reverbIRfile set to it at the backup, which is what the import does (ReverbTab.h:4552-4561). Main's log at once: 'Reverb IR "hall.wav" not loaded: the file does not exist'. 18 s later: backup inStep 1, showMatch 1, main peerInStep 'yes', no alarm, peerShowDiffers empty. ReverbIRLoader.h:118-123 calls engine.unloadIR() in that case, so the response that was sounding is taken out.
- **Fix:** Until files are fetched (R9), refuse an import at the follower with 'do it on the other computer', or have the leader check the names its show uses and say which file is missing on it.
- **Before fixing:** 'Neither computer says so' is true of the screens only: the main's session log has the warning above. The plan says media files are compared and not fetched until R9, but only the follower's missing files are looked for (MainComponent.cpp:17401). The output was not measured; the silence follows from unloadIR(). The case of a sample in a cell was not run by me either.
- **Not verified:** That the reverb is silent follows from the loader's comment ('an empty File there takes the previous IR out') and the warning; the output was not measured. The sampler case was not run.

#### pair-C20: With a backup linked, an input whose sampler set is changed by a cue can be put back to the set's base place on the main: the position the cue sends 25 to 40 ms later is overwritten by the backup

`Source/MainComponent.cpp:19370`, `Source/MainComponent.cpp:19438`, `Source/MainComponent.cpp:23740`, `Source/Network/Pair/PairTreeMirror.h:281`. Since: beta78.

- **Mechanism:** SamplerStateWatcher queues an input whose active set changed; drainSamplerSync, from the timer, then writes the set's position with setInputParam, outside every scope. On the backup that write is caused by the main's stream or mirror but is made later with no mark, so the backup's mirror takes it for an operator's edit and sends it up. The main has already written the same position itself; if anything moved the input in between, the backup's late copy puts it back. The main applies it under PeerWriteScope and does not send it on, so main and backup now differ, the backup asks for the show, and the wrong position ends up on both. This is what PairWriteScopes.h warns of ('lands on the other machine after the values the same cue set next, and puts them back').
- **Trigger:** Input with its sampler on and two sets. `/wfs/input/samplerSet 1 2`, then 25 to 40 ms later `/wfs/input/positionX 1 5.0`. The app's own QLab export writes them in that order as separate cues (QLabCueBuilder.h: 'The position goes last ... Its three cues can arrive apart'). The window is the backup's delay: longer over a network or when its message thread is busy.
- **Check:** Reproduced with two real apps on a dummy JACK device. 25 ms after the set: in 5 of 6 tries the main ended at 0.0, the set's base, instead of 5.0; 40 ms: 4 of 6. The main alone: 5.0 in 18 of 18 at 25, 40 and 60 ms. 8 s later both computers are at 0.0, log 'inputPositionX (5.0 -> 0.0)'. A relay between the two shows the frame the backup sends up 37 ms after the set: ('Inputs/Input#1/Position', 'inputPositionX', 0.0).
- **Second reader:** Two apps on dummy JACK devices, sampler on, two sets with their base at 0. samplerSet, then positionX/Y/Z after a delay, 10 tries each; how often the main kept 5.0. Linked: 10 ms 3 of 10, 20 ms 1 of 10, 30 ms 6 of 10, 40 ms 6 of 10, 60 ms 10 of 10, 100 ms 10 of 10. The main alone: 10 ms 6 of 10, and 10 of 10 from 20 ms up. Six seconds after a lost one both computers are at 0.0 and inStep is 1. Code: drainSamplerSync (MainComponent.cpp:19370, called from the timer at 23740) writes outside every scope, so TreeMirror::isLocalEdit is true on the follower.
- **Fix:** Remember in samplerSyncPending whether the change came from the network or from the peer, and make the later write under the same scope. In general, a write deferred by a listener must keep the scope of the write that caused it.
- **Before fixing:** Lowered to Medium. The pair adds a loss only when the position arrives about 10 to 50 ms after a change of set, on a wired link. Cues of one QLab group leave almost together, and at 0 to 3 ms the position is already lost on a single computer (see additional: network-C6). The window grows when the backup is busy. The proposed fix stops the echo but is not enough: the backup's late write can still cover the position on the backup itself, and the two then differ until the show check. Better: apply the set's base at the moment the set changes, or skip it when the position was written after the set. That mends both defects. The mark on the deferred write is still worth having.
- **Note:** The same fix as network-C6 mends most of it.
- **Not verified:** At 10 ms the position is sometimes lost on a single computer as well, because the base is written on the next timer tick; that is outside this area and was not followed.

#### pair-C21: A snapshot written to Go.dot from the second seat makes a new Go.dot cue each time it is stored and exported again, and the cue already in the show keeps the old values

`Source/MainComponent.cpp:17540`, `Source/MainComponent.cpp:16093`, `Source/MainComponent.cpp:21191`, `Source/Parameters/WFSFileManager.cpp:2493`, `Source/Parameters/WFSFileManager.cpp:2250`. Since: beta78.

- **Mechanism:** The leader handles `/pair/cmd export` inside applyPairCommand, under `const Pair::PeerWriteScope fromPeer`. The export makes the Go.dot cue identifier and writes it into the leader's snapshot file (goDotCueIdFor -> setSnapshotGoDotCueId). pairShowFileChanged then returns at once because `Pair::isPeerWrite()` is true, so the file with the identifier never goes to the computer that follows. That computer still has the file without it. At its next store the re-save carries over only the attributes of its own old file, the file goes up, and applyPairFile replaces the leader's file whole. The identifier is gone and the next export makes a new one. CLAUDE.md (Go.dot Export) says the next export updates the same cue. The same export at the leader's own screen works: the file does go to the other computer. The load cue's identifier (godotLoadCueId) takes the same path.
- **Trigger:** Main leading, backup following, a Go.dot target. At the backup's screen: store a snapshot with Write to Go.dot, change something, update it with Write to Go.dot again.
- **Check:** Run on the app as main with a stand-in Go.dot and a stand-in backup. The stand-in sent the snapshot file as the second seat stores it, then `/pair/cmd export snapshot`, three times. Three captures with three identifiers (GGSGTBSN, 7VA3NFZD, ECSJT1ZF), each answered "created", and no `/pair/file` came back to the backup. Exported at the main itself, the same cue was updated, and a new identifier made there was sent to the backup.
- **Second reader:** Run with TWO REAL apps (main and backup in two network namespaces) and a stand-in Go.dot. Snapshot stored at the backup, exported at the backup, stored again, three times. Captures: J2TV30Q9 (created), then B774QW3M, JQYKF61E and ER6HQ269, all new. After each export the main's file has godotCueId and the backup's has none; after each store at the backup the main's file has none again. At the end the stand-in held four cues all named 'Snapshot "S2"'. The reload cue does the same: three exports of 'loadCue' after a fresh file gave YWYNRSR7, 7A6538Y2, KTCH04CE, each 'created', and no /pair/file came back (stand-in backup). Control: once the main had stored the snapshot itself, the identifier reached the backup, and a further store and export from the backup kept ER6HQ269. Read: applyPairCommand holds PeerWriteScope (MainComponent.cpp:17540), pairShowFileChanged returns under it (16093), applyPairFile replaces the file whole, and the re-save copies only the attributes of its own old file (WFSFileManager.cpp:2250). CLAUDE.md:2349 promises the update.
- **Fix:** Send the snapshot file to the follower after the identifier is written for an export asked by the other seat: do not run pairExportForTheOther under PeerWriteScope, or call pairSendSnapshotFile after it. As a second guard, let applyPairFile keep godotCueId and godotLoadCueId of the file it replaces when the new one has none.
- **Before fixing:** Trigger as written holds, and it is now shown with two real apps. The fault ends for a snapshot once its file has reached the backup by another way: a store at the main, or a seat after which the snapshot files are compared. Fix: the second guard alone (applyPairFile keeps godotCueId and godotLoadCueId of the file it replaces when the new one has none) already covers the case with no extra traffic. Sending the file back is still useful, so that the backup has the identifier after a takeover.
- **Not verified:** Not run with two real apps, nor with a real Go.dot. That the follower's re-save has no identifier is from reading saveInputSnapshotWithExtendedScope. A new link or a realign compares the snapshot files and should bring the identifier over; not run.

#### pair-C22: A backup that has processed once in the session and has lost its audio device tells the main that it is processing, so nobody learns that the backup is silent

`Source/MainComponent.h:157`, `Source/MainComponent.cpp:16355`, `Source/MainComponent.cpp:17450`, `Source/MainComponent.cpp:16866`. Since: beta78.

- **Mechanism:** isProcessingActive() is 'processingEnabled && audioEngineStarted'. audioEngineStarted stays true when the device closes. 2.5 s after a start asked by the main, the backup checks isProcessingActive(), finds true and sends no refusal. Its verdict says processing 1 twice a second. The verdict also carries a flag for the device, but the main only stores it (pairPeerDevice) and nothing reads it. /wfs/pair/peerProcessing then says 'yes'. redundancy-plan.md promises the refusal 'no audio device is open' (stage R6).
- **Trigger:** The backup of a pair has processed, its audio server or interface goes away, and the main starts processing again. In a show with a reverb node the backup crashes instead (audio-C2), so this shows in a show without one, and in every show once audio-C2 is fixed in the reverb engine alone.
- **Check:** Running app as backup on JACK with the mock main of pair_check.py, show without reverb. Main on: verdict processing 1. Main off, jackd killed, main on again: 6 s later the app is alive, the verdict says processing 1 with the device 'system', and no processingRefused was sent. The log only says 'Processing enabled'.
- **Second reader:** none; found by the second reader of the area and run by them.
- **Fix:** For the pair (the check after a start, and the verdict) ask also for a device that is open and playing: device != nullptr && device->isPlaying(). Send the refusal also when the device goes while processing runs, and show it on the main.
- **Not verified:** The fix was not built. On Windows and macOS JUCE usually opens another output, and the backup then really does process, on the wrong device; that case would need the name of the device compared.

#### network-C1: When the computer's clock is set back while the app runs, nothing goes out to the OSC targets and the tablets lose their heartbeat until the clock has caught up again

`spatcore/control/osc/OSCRateLimiter.cpp:229`, `spatcore/control/osc/OSCRateLimiter.cpp:198`, `Source/Network/OSCManager.cpp:1938`, `Source/Network/OSCManager.cpp:2028`, `Source/Network/OSCManager.cpp:2083`. Since: older.

- **Mechanism:** canSendToTarget() compares juce::Time::currentTimeMillis() with the time of the last send. After a step back the difference is negative, so it is below the interval, and the target's queue is not sent until the wall clock passes the old value. Every message of OSCManager::sendMessage goes through it: plain OSC targets, the tablets' parameters, /remote/ping and /remote/heartbeat. The handshake in timerCallback() uses the same clock, so no ping is even queued meanwhile. Positions of single inputs and the array mutes go round the limiter and still leave. The change log says the same fault was fixed for the tablet's Visualisation ("The tablet Visualisation throttle runs on the monotonic clock"); the limiter that carries everything else was left.
- **Trigger:** The app is running and the system corrects the time backwards: a show computer whose clock ran fast, or was wrong after a flat battery, gets a network and a time server after the app was started at login. It lasts as long as the step, so one hour for one hour. Nothing is logged and the targets stay "Connected".
- **Check:** Run on the built app with a preloaded library that shifts the wall clock. About 5 edits a second by wfs_set_parameter. Before: 12 edits, 11 datagrams at the OSC target, 11 at the tablet, heartbeats arrive. After setting the clock back 30 s: 0 datagrams and 0 heartbeats for more than 24 s, with about 100 edits made. Then 3 of 26, then all again.
- **Second reader:** My own preloaded clock library and driver. Clock right: 13 edits, 13 datagrams at the plain OSC target, 13 at the tablet, 2 heartbeats. Clock set 15 s back: for 12 s 48 edits of a level and as many moves gave 0 datagrams at the OSC target, 0 levels and 0 heartbeats at the tablet. Between 12 and 16 s it came back by itself. The session log had no line. I found no other path: every OSCManager::sendMessage goes through rateLimiter.queueMessage (OSCManager.cpp:655), and canSendToTarget compares wall-clock values (OSCRateLimiter.cpp:234-237). No earlier audit names it. The change log lists the same fault as fixed for the tablet's Visualisation only.
- **Fix:** Use juce::Time::getMillisecondCounter() with unsigned subtraction in OSCRateLimiter (lastSendTime and canSendToTarget), and the same counter for lastPingSentTime and lastPongReceivedTime in OSCManager. The Go.dot timers (OSCManager.cpp:1935, 7757, 7836, 7907, 8011) have the same pattern.
- **Before fixing:** The positions that still leave are only the combined X/Y messages to the tablets. A plain OSC target gets no positions either (0 of 48), nor do ADM-OSC targets. A step forward of more than 6 s also shows: the tablets are taken for lost once, sent /remote/disconnect and dumped again (seen with +3600 s). Trap in the fix: `now` at OSCManager.cpp:1938 is also compared with goDotPairSentRepeatMs and goDotChannelsChangedMs. These two, and the places that set them (2144, 7836), must move to the same counter in the same change. The compared values are at OSCRateLimiter.cpp:121, 198, 222 and 234; line 229 is only the function's head. The limiter is in spatcore, so its pin moves too.
- **Not verified:** Only on Linux with a shifted clock, not with a real time server on Windows or macOS.

#### network-C2: A tablet or a UDP target given by name is looked up once: when its address changes, the app goes on sending to the old one, and only switching Tx off and on helps

`Source/Network/OSCConnection.cpp:89`, `Source/Network/OSCConnection.cpp:438`, `Source/Network/OSCConnection.cpp:449`, `Source/Network/OSCManager.cpp:6926`, `Source/Network/OSCManager.cpp:1979`. Since: beta76.

- **Mechanism:** After the first successful lookup run() sets wantedNow to nothing and the sender keeps the numeric address. connect() returns at once while `senderName == config.ipAddress + ":" + port`, so a new connect of the same target does not look the name up again. For a tablet the answers are refused as well: findRemoteTargetByIP() compares with the addresses found the first time. The handshake that times out pings the old address for ever. TCP targets do look the name up at each attempt. Next to it: a name that nobody knows is reported ("no address found for") only for targets that are not tablets, because the test sits in the branch `config.protocol != Protocol::Remote`; the change log of beta76 says that a name that is not known is reported.
- **Trigger:** A tablet entered by its name, which one does because its address is not fixed, leaves the Wi-Fi and comes back with another address (DHCP).
- **Check:** Run on the built app with a private /etc/hosts and mock tablets. Name -> 127.0.0.2: connected. Name changed to 127.0.0.3 and the first tablet gone: in 25 s, 31 datagrams went to 127.0.0.2 and none to 127.0.0.3. An edit of the target's name field changed nothing. Tx off and on: connected within 6 s. With an unknown name the session log said nothing in 4 s.
- **Second reader:** My own run with a private /etc/hosts, one plain UDP target and one tablet, both by name. After both names pointed to new addresses, 20 s gave 63 datagrams to the old desk address and 0 to the new, 72 to the old tablet address and 0 to the new. Two further edits of the Network tab's data changed nothing. Tx off and on: both arrive, the tablet with its whole state. After two unknown names, the log had one line for the plain target and none for the tablet.
- **Fix:** Look the name up again, on the connection's own thread, when a tablet times out or every so often while it does not answer, and for the other UDP targets every minute or so; swap the sender when the address differs. Move the "no address found" warning out of the non-tablet branch.
- **Before fixing:** The trigger is wider than given: the tablet need not leave. It is enough that the first lookup returned an old address, for example because the router still has yesterday's lease when the app starts before the tablet joins. The tablet then never connects until Tx is switched. Since: beta76 for plain UDP targets. For tablets it is beta77: before that a tablet given by name did not connect at all (findRemoteTargetByIP got isAddressOf in beta77). TCP targets look the name up at each attempt. In the fix, the warning cannot simply be moved: the tablets' branch does not poll the connection's status, so it needs its own "already said" flag or it repeats every 500 ms.
- **Not verified:** With a real DNS server or mDNS names; how WFS Control behaves when its address changes.

#### network-C3: A tablet that puts an input into a Shared Position cluster, moves the height of a member, or drags past the stage limit is not told where the inputs really went, and shows them in the wrong place

`Source/Network/OSCManager.cpp:1665`, `Source/Network/OSCManager.cpp:6953`, `Source/Network/OSCManager.cpp:4315`, `Source/Network/OSCManager.cpp:4433`, `Source/Network/OSCManager.cpp:4635`. Since: older.

- **Mechanism:** While an edit of a tablet is applied, everything that changes is kept from that tablet, not only the value it sent. An assignment to a Shared Position cluster moves the input, a height or a single axis moves all the members, and a constraint limits the value. Only handleRemotePositionXY() sends the members of a shared cluster back to the tablet that moved them.
- **Trigger:** On the tablet, assign input 4 to a Shared Position cluster. The other tablets and the Map show it at the cluster's place, this one where it was. Dragging it from there then moves the whole cluster to that place.
- **Check:** Run on the built app with two mock tablets. Tablet A sends /remoteInput/cluster 4 5: input 4 goes to (0.9, 1.5, 0.7), B hears its new X, Y and Z, A hears nothing. A sends positionZ 2 0.7: inputs 2 and 3 move, B hears both, A none. A sends positionXY 4 40 2.5: the app stores X = 6, B hears 6, A nothing.
- **Second reader:** Two mock tablets. A puts input 4 into a Shared Position cluster: 4 goes from (-3, 1, 0.2) to (1, 1, 0.2), B hears it, A nothing. A sets Z of member 2, then X: all three members move, B hears three messages, A none. A then sends positionXY for input 4 from where it was before: the whole cluster goes from x = 1.4 to -2.9. A drags input 4 to x = 40: stored 6, B hears 6, A nothing; Z 40 is stored as 8, the same.
- **Fix:** Tag the write with the input and the parameter the tablet named and hold back only that one, when it was stored as sent; let every other change through to it. Or, after the guard ends, send the tablet the positions of all inputs whose stored place differs from what it was last told.
- **Before fixing:** What is proven is that the app does not tell the tablet that made the edit. That the tablet shows the wrong place depends on WFS Control, which may work out the cluster's place or the stage limits itself. The comment at OSCManager.cpp:4621-4628 says that for the end of a drag it does rely on the echo. If it does not work out the assignment, the jump of the whole cluster at the next touch is real, which is why Medium stands. No repeat corrects it: it lasts until the next dump, or until somebody else moves the input. In the fix, a correction sent back during a drag past the limit would arrive at the rate of the drag, under the finger: send it when the gesture ends or at a low rate.
- **Not verified:** Whether WFS Control works out the cluster's place or the limits by itself. The jump at the next drag follows from the absolute positions it sends; I did not run it.

#### network-C4: A UDP or TCP receive port typed in the Network tab is shown and saved but not opened: the app goes on listening on the old port until a target is edited or the show is opened again, and nothing says so

`Source/gui/NetworkTab.h:4852`, `Source/gui/NetworkTab.h:3370`, `Source/gui/NetworkTab.h:4698`. Since: older.

- **Mechanism:** commitNumericEditor writes networkRxUDPport or networkRxTCPport to the tree and returns. The tracking port next to it calls updateTrackingReceiver, but these two never call updateOSCManagerConfig, the only place that hands the ports to OSCManager::applyGlobalConfig. The two names are also missing from the list in noteExternalNetworkWrite, so by reading an assistant's tool has the same gap.
- **Trigger:** With a show open, type 8010 in the UDP Port field and press Return. Point a controller at port 8010.
- **Check:** Run with one real app without a role, typing in the real field. The show says 8010, the open sockets still have 8000. A message to 8010 does nothing, a message to 8000 still moves the input. After Rx is pressed on a target's row the log says 'OSC stopped listening', 'OSC listening: UDP 8010, TCP 8001'. The code is the same at 8569f78. Not found in the earlier audits.
- **Second reader:** none; found by the second reader of the area and run by them.
- **Fix:** Call updateOSCManagerConfig() after the two setConfigParam calls in commitNumericEditor, and add the two properties to the condition in noteExternalNetworkWrite.
- **Not verified:** The TCP field and the assistant's tool were read, not run (the tool was blocked by the critical-actions switch in my run).

#### network-C5: When QLab stops answering, or this computer stops sending, part-way through an export, the app still ends with "QLab export complete" and the full number of cues

`Source/Network/OSCManager.cpp:7702`, `Source/Network/OSCManager.cpp:7726`, `Source/Network/OSCManager.cpp:7554`. Since: older; the change of seat beta78.

- **Mechanism:** exportToQLab returns 0, which is what sendToQLab counts as a failure, only when the GROUP cue gets no answer. For each later cue a uniqueID that never comes only skips the move (`++cueIndex; continue;`), and cueIndex, the full count, is returned. The beta76 fix of network-B3 (onQLabExportFailed) looks at `made == 0` only, so its change log line 'A QLab that does not answer is reported, instead of "export complete"' holds for the first question alone. No pair is needed. It is the same code as network-C5, reached another way, and one fix serves both.
- **Trigger:** Store an ordinary snapshot with Write to QLab (half a minute to several minutes), and close QLab, or lose the network to it, before the end.
- **Check:** Run on the app with a stand-in QLab that stops answering after 3 cues of 8, with no change of seat: after 11.5 s 'QLab export complete: 8 cues created'; the stand-in had made 4 cues and moved 3 into the group.
- **Second reader:** none; found by the second reader of the area and run by them.
- **Fix:** Count the cues whose uniqueID came back. End the export after the first one or two that did not, instead of waiting 2 s for each of the rest, and report the target through onQLabExportFailed with how many cues were written.
- **From the other finding on this (Source/Network/OSCManager.cpp:7526):** The main writes a snapshot into QLab (an ordinary one takes from half a minute to several). Meanwhile the seat changes: Hand over, or Take over at the other computer. Two parts with different age. The silent drop at a change of seat is beta78. The false 'complete' with the full count when answers stop part-way is older and needs no pair: with one computer and a QLab that stops answering after 3 of 8 cues, the app also said 'QLab export complete: 8 cues created' (4 made, 3 moved). See additional finding network-C5. The fix should count a cue whose uniqueID never came as failed, and stop on pairHolding; that covers both. onQLabExportFailed must be set for every export kind first (network-C11).
- **Not verified:** Not run with a real QLab.

#### network-C6: On a single computer, a position sent together with a change of sampler set is lost: the input goes to the set's base place instead of the place the cue gave it

`Source/MainComponent.cpp:19370`, `Source/MainComponent.cpp:19380`, `Source/MainComponent.cpp:19438`, `Source/Network/QLabCueBuilder.h:293`. Since: older.

- **Mechanism:** SamplerStateWatcher only queues the input when its active set changes. The set's base position is written on the next timer tick by drainSamplerSync -> syncSamplerChannel (..., SamplerPosition::apply), whatever was written to the position in between. A position that arrives in the same few milliseconds is applied first and then overwritten. The app's own QLab export sends the set among the settings and the position last ('The position goes last'), so a cue group exported from a snapshot meets this whenever it changes the set. The recall of a snapshot inside the app is right: it leaves a stored position alone.
- **Trigger:** Input with its sampler on and two sets, the second one active. Send /wfs/input/samplerSet 1 1 and straight after it /wfs/input/positionX 1 5.0, positionY 1 3.0, positionZ 1 1.0, as the cues of one QLab group do.
- **Check:** Run with one real app on a dummy JACK device, 10 tries for each delay between the set and the position. Position kept: 0 of 10 at 0 ms, 2 of 10 at 3 ms, 6 of 10 at 10 ms, 10 of 10 from 20 ms up. The function is the same at 8569f78. Audio-R7 of the 2026-12-26 audit was about recalls and device restarts, not about this path.
- **Second reader:** none; found by the second reader of the area and run by them.
- **Fix:** Apply the set's base when the set changes, in the order of the writes, and leave only the loading of the cells to the timer. Or remember in samplerSyncPending the position at the moment of the change and leave the position alone when it is another one by the time the queue is drained.
- **Not verified:** Not tried from QLab itself: the datagrams were sent by a test program.

#### network-C7: Switching a gradient-map layer on or off over OSC changes the switch on the screen and not the sound

`Source/Network/OSCManager.cpp:3790`, `Source/GradientMap/GradientMapEditor.h:679`, `Source/GradientMap/GradientMapEvaluator.h:63`, `Source/MainComponent.cpp:785`. Since: older.

- **Mechanism:** The sound reads the evaluator's cached copy of the layer, enabled flag included, and that is renewed only by rebuildGradientMapForInput. It is called by the on-screen editor, by the MCP tools, on a load and on a stage change. The OSC handler of gmLayer0Enabled to gmLayer2Enabled only sets the property. setLayerEnabled, used by the deck, calls the callback for the active layer but not for the other two.
- **Trigger:** Input 1 has a shape of -30 dB on layer 0. A cue sends /wfs/input/gmLayer0Enabled 1 0 (documented in WFS-UI_input.csv:129): the input stays 30 dB down until somebody edits that map or a snapshot is recalled. The other way round, switching the layer on does nothing.
- **Check:** Ran in the app with OSC sent to port 8000. 1.5 s after '1 1': stored 1, engine 0.0 dB; after a rebuild -30.0 dB; 1.5 s after '1 0': stored 0, engine still -30.0 dB. The deck's call for a layer not shown: stored 1, engine 0.0 dB.
- **Second reader:** OSC sent to port 8000, -30 dB shape on layer 0 of input 1. 1.5 s after '1 1': stored 1, the on-screen power button is on, evaluator 0.0 dB, strongest output level -9.5 dB, unchanged after the input was moved. After rebuildGradientMapForInput: -30.0 dB and -39.5 dB. 1.5 s after '1 0': stored 0, button off, evaluator still -30.0 dB, output still -39.5 dB. Nothing in the timer or in a listener rebuilds the raster.
- **Fix:** Rebuild from one place: a tree listener (or the drain in the timer, as for the sampler) that rebuilds the input whose GradientLayer or GradientShape changed. The smallest fix is the same callback the MCP tools get, given to the OSC handler, and the missing onGradientMapsChanged() in setLayerEnabled.
- **Before fixing:** The first reader also named the Stream Deck; that does not hold. The deck's Enable key belongs to the section shown, and choosing a section calls editor->switchToLayer (GradientMapPages.h:440-446): section 2 pressed gave editor layer 2. A layer chosen on the screen moves the deck's section (MainComponent.cpp:795-803). So the key always acts on the active layer, which does rebuild. The missing callback in setLayerEnabled (GradientMapEditor.h:679-681) is real, but I found no way for an operator to reach it. The callback itself is at MainComponent.cpp:786-792. The tree-listener fix is the better of the two: it would also cover layer values written straight into the tree by the mirror of a main and backup pair, where I found no rebuild call either (read only). It has to coalesce, because one editor save writes six properties and all the shapes.
- **Not verified:** The deck itself: its function was called, not a button pressed.

#### plugin-C1: With the main given by name in the DAW Master, Connect fails when the main is off and its name no longer resolves, even though the backup is there and sending; no move reaches the backup

`Plugin/Source/Master/MasterProcessor.cpp:311`, `Plugin/Source/Shared/OscTransport.cpp:17`. Since: beta78.

- **Mechanism:** connectToApp looks the main's name up first and returns false when it is not known (`if (! transport.connect (host, udpPort)) ... return false`), before the backup is looked at. The case the plan promises ("A main that does not answer when Connect is pressed, with a backup that does: the backup is listened to from the start") only works for a main given by address. The backup's transport borrows the main one's socket, so it cannot be used alone as the code stands. A `.local` name stops resolving when the computer is off.
- **Trigger:** Host "foh-main.local", Backup host set. The main dies, the backup takes over, the DAW project is reopened (or Disconnect then Connect).
- **Check:** Test program with the plugin's own classes and the stand-in app of PluginLinkTest. By a name that does not resolve: connectToApp false, status Disconnected, log "Cannot send to foh-main.local:45642 - is the host name right?", 0 moves at the backup. By address with nothing listening there: connected, values from the backup, moves arrive.
- **Second reader:** Own test program with MasterProcessor and TrackProcessor, against own HTTP/WebSocket/UDP stand-ins. Host 'foh-main.local' (does not resolve), backup there and sending: connectToApp false after 1 ms, status Disconnected, 0 moves at the backup in 4 s. The same with the main as an address where nothing listens: connectToApp true, 'Connected (the backup sends)', 6 moves at the backup. Read: MasterProcessor.cpp:311 returns before the backup is looked at, for open-loop profiles too. The plan's PL1 section promises that a main that does not answer at Connect leaves the backup listened to from the start.
- **Fix:** When the main's name does not resolve and a backup is given that does, go on with the backup: open the shared socket without the main and say so in the log. Look the missing name up again from the PairWatcher; the same for a backup whose name did not resolve at Connect, which today is left out until the next Connect.
- **Before fixing:** In OscTransport.cpp the lookup and the return are lines 18 to 23 (17 is the comment above). The trigger needs a name that nobody answers for while the computer is off (.local / mDNS); a name held by a DNS server or a hosts file still resolves and works. The user sees Disconnected and the log line, and can type the backup's address as the host. For the fix: isConnected() and the send functions stand on `transport`, so a connection with the backup alone needs those looked at too, not only connectSharing.
- **From the other finding on this (Plugin/Source/Master/MasterProcessor.cpp:312):** Main host "mac-mini.local", a backup host given. The main dies, the backup takes over, the DAW project is opened again and Connect is pressed. A .local name is answered only by the computer that has it, so with that one off the lookup finds nothing. When the main's name is not found and a backup is given, connect the first transport to the backup and use it alone, say so in the log, and show "the backup sends" in the status. The main then gets the moves again only after the next Connect, so say that too, or keep the main's place and look its name up again from PairWatcher.
- **Note:** Found by two readers independently.
- **Not verified:** Not run in a DAW. That a .local name is unknown while the computer is off is general knowledge, not run here (no DNS in the test environment).

#### mcp-C1: When an assistant is asked to change the decay, the algorithm, the post EQ or the wet level of one reverb, it changes them for all reverbs, and the answer and the AI history name only that one

`tools/mcp/wfs_codegen_config.py:534`, `Documentation/WFS-UI_reverb.csv:40`, `Source/Network/MCP/generated_tools.json`. Since: older.

- **Mechanism:** 30 rows of WFS-UI_reverb.csv describe settings that exist once for the whole reverb engine; their OSC addresses are /wfs/config/reverb/... without a channel. They are the algorithm, the pre-compressor, the post EQ, the post-expander and the wet level. The generator gives every row of that file a required reverb_id, except those named in GLOBAL_ROWS_IN_CHANNEL_CSVS, and only reverbsMapVisible is named there. The reverb_id is then ignored. The descriptions do not say that the setting is common, and mcp_describe_parameters reports scope "reverb", which its own help calls per-channel. The same fault was corrected for reverbsMapVisible alone (change_log.md: "no longer demands a reverb_id it then ignores"). In the 2026-12-26 audit the second reader's note to mcp-R9 mentions the needless reverb_id of the post EQ, but only for reading a value back.
- **Trigger:** "Make reverb 3 longer": the assistant calls reverb_algorithm_set_rt60 with reverb_id 3 and value 6. It is tier 1, so it applies at once, to every reverb.
- **Check:** Run on the app with 3 reverbs: reverb_algorithm_set_rt60 {reverb_id 3, value 6} answers channel_id 3, value 6, before 1.5, and reading reverb 1 then gives 6. The undo record reads "Undid: Set reverbRT60 for reverb 3 to 6.0". reverb_id 7, which does not exist, is accepted as well. Without a reverb_id the tool refuses. A script counted 30 such tools, all with a required reverb_id.
- **Fix:** Add the 30 variables to GLOBAL_ROWS_IN_CHANNEL_CSVS (the band rows with their <band>), and regenerate with --force, see build-C7. Tried on a copy and in the running app: the tools take no reverb_id any more, and setting, reading back without an id and undoing work for reverbRT60 and reverbPostEQgain. An assistant that still sends a reverb_id from an older tool list was not tried.
- **Note:** Checked a third time: RT60 set to 6 for reverb 2, reverb 1 then reads 6 as well.
- **Not verified:** What a given assistant tells the operator. Undo puts the old value back.

#### launch-C2: On a computer with no display, the first message box crashes the app, once the known crash at launch is fixed

`Source/gui/WfsLookAndFeel.h:509`, `Source/MainComponent.cpp:22757`, `Source/MainComponent.cpp:22811`, `Source/gui/ChannelIdentityGate.h:221`. Since: older.

- **Mechanism:** juce::AlertWindow lays itself out from getParentWidth(), which reads getDisplayForRect(...)->userBounds with no check. With no display that pointer is null. The app puts up such boxes with nobody asking: when the GPU algorithm cannot start (also with --unattended), and when a show's files disagree on a launch without --unattended.
- **Trigger:** A headless computer whose show uses a GPU algorithm that cannot start there. Start processing, for a backup because its main starts. Or launch a show whose files disagree, without --unattended.
- **Check:** Reach of the known crash first: a copy of the app with only Source/Main.cpp:376 guarded starts with no display, opens the last show, creates channels, stores and takes a second launch. So that line is the only crash of the launch itself. With the same copy: GPU algorithm in the show, processing started: 'Native GPU init failed ... falling back to CPU InputBuffer', then signal 11. Backtrace: Component::getParentMonitorArea <- AlertWindow::updateLayout <- WfsLookAndFeel::createAlertWindowForOptions. A mismatched show without --unattended: signal 11. With --unattended it is declined and the app lives.
- **Second reader:** Own driver, with the first reader's copy of the app (I compared the trees: only Source/Main.cpp:376 and :442 differ). Backup with no display, show with algorithm 3, a mock main whose processing is on: 'Pair: processing switched on, as on the other computer', 'Starting audio engine', 'Native GPU init failed: No GPU backend available ... falling back to CPU InputBuffer', then exit code -11. The kernel log gives the same address as the crash at launch (Rectangle::toNearestInt). Controls: algorithm 1 with no display stays alive; algorithm 3 with a display stays alive. JUCE: Component::getParentMonitorArea reads getDisplayForRect(...)->userBounds with no check (juce_Component.cpp:1127).
- **Fix:** In one place before a box is made (a small helper, or WfsLookAndFeel::createAlertWindowForOptions): with no display, write title and message to the log and resolve the box as its cancel or last button.
- **Before fixing:** At HEAD nobody can meet it: with no display the app already crashes at Main.cpp:376. It belongs with the mending of that crash, which would be incomplete without it.
  The place proposed for the fix is dangerous in one form. If createAlertWindowForOptions returns nullptr, JUCE asserts and answers 0 (runAsync). In ChannelIdentityGate the buttons are numbered from 0, so 0 is the FIRST button: 'Load anyway', or the renumbering, not Cancel. Take the helper before the box, and in ChannelIdentityGate treat 'no display' as unattended.
- **Not verified:** Only on Linux with no X display. Whether Windows and macOS report an empty display list on a headless computer was not checked. The app's own windows (Audio Interface, Level Meters, Map, Network Log and others) call centreWithSize as well and would crash the same way if something opened them there; read, not run.

#### audio-C4: With the CPU Input Buffer algorithm and a device buffer of about 35 ms or more (2048 at 44.1 or 48 kHz, DirectSound's 2560), a source that is muted, moved and unmuted plays from its old place and drifts to the new one over minutes

`spatcore/wfs/InputBufferProcessor.h:450`, `spatcore/dsp/DelayTargetSmoother.h:169`, `Source/DSP/WFSCalculationEngine.cpp:1779`, `Source/MainComponent.cpp:23268`. Since: beta76.

- **Mechanism:** The worker skips a route whose level is exactly 0 (InputBufferProcessor.h:450) and then does not call `smootherDirect.observe()`. While a route is muted, its delay now follows the source. When the route opens again, the smoother sees one step from the delay at the mute to the present one. The next ramp lasts as long as the time since the last change: `newDuration = max (elapsedSinceLast, windowSamples_)`. The speaker workers give no longest ramp, because `their targets arrive as a dense series already` ("Steps after a rest"), and that is no longer true here. The elapsed time counts from the last change of the delay, not from the mute: a source that stood still for an hour takes an hour. Jumps above 30 ms are taken at once (teleport), smaller ones are not. The level only reaches exactly 0 when a callback is longer than about 35 ms (factor of the one-pole above 0.5). With shorter ones it sticks just above 0 (see audio-C5) and the route is never skipped, which hides this. The Output Buffer worker calls observe() for every input and is right.
- **Trigger:** Processing Algorithm = Input Buffer (CPU), device buffer of 35 ms or more. An input plays, is muted (on all or some outputs) or its outputs are switched off for more than about 5 s, is moved meanwhile so that a delay changes by less than 30 ms, stands still, and is unmuted. Effect returns go the same way.
- **Check:** 1) Running app (Debug, isolated, jackd -d dummy at 48 kHz, golden project, clicks on input 1, outputs recorded over JACK): input 1 muted, moved from Y=1 to Y=6 after 8 s, unmuted after 16 s. At 2048 samples, output 5 has the click at 88.85 ms 0.8 s after the unmute, 94.79 ms after 9 s, 99.54 ms after 15 s, and is at its place (102.83 ms) only 20 s later. At 512 samples it is right at once. 2) The real InputBufferProcessor with the callback's smoothing, 2048 samples, 5 minutes of standing still, 12 s of mute, 10 ms to 25 ms: 10.02 ms at the unmute, 11.94 ms after 40 s, 12.90 ms after 60 s.
- **Second reader:** My own rig: the real InputBufferAlgorithm with the callback's one-pole smoothing in front. A source rests 60 s, is muted, its delay is moved by 12 ms while muted, and it is unmuted after 18 s.
  - 2048 samples: the level is exactly 0 at the unmute. The click is heard at 95.4 ms just after the unmute, 96.2 ms after 5 s, 98.4 ms after 20 s, 102.4 ms after 45 s, 107.1 ms after 75 s. Its place is 107.33 ms.
  - 512 samples: right at once, because the level ends at 2.8e-45 and the route is not skipped.
  - An unmuted route moved at the same time, and a muted route that was not moved, are right in both.

  I looked for a guard and found none. `resizeRoutingMatrices()` is the only place that resets the levels. The FR engage reset covers the reflection only. `prepare()` of the workers does not run at a mute. The Output Buffer worker calls observe() for every input whatever the level (first loop of its processBlock), so it is right. No earlier audit lists this. It is the counterpart of the audio-N4 fix.

  I kept Medium because the wrong place can last as long as the source had stood still. It is at the lower end: buffers of 35 ms or more are rare in live use.
- **Fix:** In the skip branch, forget the past of the route: `smootherDirect[outChannel].reset(); smootherFR[outChannel].reset();`. The next observe() then starts in place, as AcousticTap does for a cell that opens. Tried on a copy, together with a level that ends at exactly 0: right from the first click after the unmute at 512 and 2048 samples, with and without flush-to-zero. This has to be done before, or with, audio-C5 and the planned app-wide flush-to-zero guard (effects-channels-plan.md, 9c): as soon as muted levels really reach 0, this fault appears at every buffer size.
- **Before fixing:**

  - WFSCalculationEngine.cpp:1779 is an empty line; the statement is at :1784 (`const bool silent = routingMuted || ...`).
  - Commit 3e5b732 is an ancestor of 8569f78, so by the brief's wording it is "older"; it first shipped in beta76.
  - The remark on the planned flush-to-zero guard needs to be exact. With flush-to-zero on the callback as well, the level stops at 5.7e-38 and the route is still not skipped, so the fault does not appear. With flush-to-zero on the worker threads only, `directLevel == 0.0f` is true for the denormal level, the route is skipped, and the fault is there at 512 samples. I ran that: 31.4 ms after the unmute, 34.5 ms after 20 s, 43.1 ms after 75 s, its place being 43.33 ms. Plan item 9c names the "existing gather/scatter/reverb threads", so it would do exactly this.
  - The proposed fix works. On a copy with reset() of both smoothers in the skip branch, together with a level that ends at 0, the source is in its place from the first click at 512 and at 2048 samples. sampleCounter goes on in the skip branch, so nothing else is needed.
- **Note:** Must be fixed before or with audio-C1.
- **Not verified:** DirectSound at 2560 samples itself was not run (Linux); the program gives the same result at 2560 as at 2048.

#### audio-C5: On Intel processors, a route that is muted or switched off while processing runs costs about 6 times the CPU of one that plays, from about 5 s after the mute

`Source/MainComponent.cpp:23268`, `Source/MainComponent.cpp:23269`, `spatcore/wfs/InputBufferProcessor.h:450`, `spatcore/wfs/OutputBufferProcessor.h:501`, `Source/DSP/WFSCalculationEngine.cpp:1500`. Since: older; Output Off since beta77.

- **Mechanism:** `levels[i] += (targetLevels[i] - levels[i]) * levelSmoothingFactor` never arrives at 0 for callbacks shorter than about 35 ms. It stops at 2.8e-45, the smallest denormal numbers, because the last step rounds to nothing. The workers skip a route only at `== 0.0f`, so every muted route is still computed, and every multiplication with a denormal number is slow on Intel. The comment at WFSCalculationEngine.cpp:1500 (`With no level on any of its routes the processors skip them`) does not hold for an output switched off while running. With flush-to-zero on the audio thread the value stops at 5.7e-38 instead, is not skipped either, and costs the same in the workers.
- **Trigger:** CPU Input Buffer or Output Buffer algorithm, any buffer below 35 ms, Intel CPU. Mute inputs or switch outputs off while processing runs, by hand, by a cue or a macro. Routes that were muted before Start are at exactly 0 and cost nothing.
- **Check:** 1) Running app at 512 samples, noise on 8 inputs, 16 outputs: 50 % of a core playing, 52 % in the first seconds after muting the 8 inputs, 95 % from 8 s after, 55 % when unmuted (Debug build, 128 routes). 2) The real workers in an -O3 build, 64 routes at 48 kHz: Input Buffer 3.9 % of a core playing, 1.1 % at level 0, 25.2 % at the level the smoothing leaves; Output Buffer 2.1 %, 0.7 %, 22.1 %. In proportion, 32 inputs muted on 32 outputs take about 4 cores instead of half of one.
- **Second reader:** CPU time of the worker thread alone, real InputBufferProcessor, -O3, one input to 32 outputs:

  | Block | playing | level 0 | muted |
  |---|---|---|---|
  | 64 | 2.2 % | 1.0 % | 14.1 % |
  | 256 | 1.7 % | 0.7 % | 9.0 % |
  | 512 | 1.5 % | 0.5 % | 9.0 % |

  The level stops at 2.7e-44, 5.6e-45 and 2.8e-45, about 5 s after the mute. Output Buffer worker with 32 inputs at 512 samples: 1.2 %, 0.5 %, 6.8 %.

  Running app (Debug, JACK dummy, 512 samples, noise on 8 inputs, 16 outputs): the workers take 34 % of a core, 77 % from 8 s after all outputs are switched off with `/wfs/output/enabled`, 33 % when they are on again.

  `Documentation/CLAUDE.md` promises "Muted routings skip calculation entirely (level = 0, no processing)". That does not hold for a route muted while running.
- **Fix:** End the fade: when the target is 0 and the level is below about 1e-6, store 0 (the same for frLevels). Tried in the test program: 0 after 0.7 s, and the routes are skipped. Only together with the fix of audio-C4. An app-wide flush-to-zero alone (decided in effects-channels-plan.md as 9c, not done yet) does not bring the skip back.
- **Before fixing:**

  - The factor is about 6 at ordinary buffer sizes, and about 9 when the callback has flush-to-zero and the workers have not (14 to 15 % at 256 and 512 samples). 32 muted inputs on 32 outputs come to about 3 cores here, not 4, against half of one while playing.
  - Stopping processing does not end it. `levels` is reset only in resizeRoutingMatrices(), and handleProcessingChange() does not touch it, so after Stop and Start the muted routes cost the same again (read, not run). A route muted while stopped, after the first Start, fades from its old level at the next Start and ends the same way. Only routes muted since the show was opened, before the first Start, are at exactly 0.
  - "An app-wide flush-to-zero alone does not bring the skip back" is true only when the callback has it too. The cost is then that of a playing route (1.5 %). In the workers alone it does bring the skip back (0.5 %), and with it audio-C4 at every buffer size.
  - The denormal guard is a known gap: plan item Q7 / 9c, decided in August and not done. That muted routes are never skipped is new.
  - Unmuted routes have the same trouble after a digital silence, see audio-C1 below. That one is wider, and the fix proposed here does not cure it.
  - The fix (store 0 when the target is 0 and the level is below 1e-6) works: tried at 512 samples together with the reset of audio-C4.
- **Not verified:** Measured on an Intel Xeon only. AMD processors pay less for denormals and Apple Silicon next to nothing; neither was measured. Whether macOS or an ASIO driver sets flush-to-zero on the callback was not checked.

#### audio-C6: With the CPU algorithms, muting or unmuting an input, or switching an output on or off, clicks: the level goes down or up in steps of one device buffer, 19 % of the signal at 512 samples and 57 % at 2048

`Source/MainComponent.cpp:23067`, `Source/MainComponent.cpp:23268`, `spatcore/wfs/InputBufferProcessor.h:446`, `spatcore/wfs/OutputBufferProcessor.h:501`. Since: older; Output On/Off since beta77.

- **Mechanism:** The 50 ms one-pole runs once per callback, and the workers read the level once per 64 samples and hold it (`float directLevel = sharedLevels[routingIndex];`). A mute therefore starts with a jump to 81 % at 512 samples, and to 43 % at 2048, between one sample and the next, followed by smaller ones. The GPU kernels run a ramp from the previous gain to the present one within the block (CudaWfsKernels.h:15) and do not do this. Neither do array mutes and output attenuation, which ramp per sample.
- **Trigger:** CPU Input Buffer or Output Buffer. A sustained low or tonal sound, and a mute, unmute, Mute All, Output On/Off, or a cue that does it. Louder the larger the buffer: up to 2.6 % at 64 samples, 10 % at 256, 19 % at 512, 35 % at 1024, 57 % at 2048. Every other step of level (a jump of the fader or of a position) goes the same way.
- **Check:** Running app over dummy JACK, 100 Hz tone on input 1, output 5 recorded. Largest difference between two samples as a part of the tone's peak: 0.013 while it plays. At 512 samples 0.190 for five mutes and unmutes and 0.190 for all outputs switched off and on. At 2048 samples 0.499 and 0.547. The worker alone gives the same.
- **Second reader:** My own program, in lock step with the real InputBufferProcessor, with the callback's one-pole in front: 100 Hz tone, 20 mutes and unmutes. Largest step between two samples, as a part of the tone's peak, is 0.013 while it plays. To judge how audible it is, I also measured the peak of what lies above 1 kHz, relative to the tone:

  | Block | largest step when muting | above 1 kHz |
  |---|---|---|
  | playing | 0.013 | -62 dB |
  | 64 | 0.029 | -35 dB |
  | 128 | 0.052 | -29 dB |
  | 256 | 0.102 | -23 dB |
  | 512 | 0.192 | -18 dB |
  | 1024 | 0.347 | -13 dB |
  | 2048 | 0.571 | -8 dB |

  The same 50 ms one-pole computed per sample gives -59 dB, a 20 ms linear ramp -54 dB. So at 512 samples the click is about 40 dB above what the fade itself would make.

  No earlier audit lists it. audio-R8 (2026-12-26) used the direct path as the good example ("The direct path runs the same kind of level through a 50 ms smoother"). The array mute is documented as click-free and is ramped per sample. In CudaWfsKernels.h the ramp per block from the previous to the present gain is there (:15, :215).
- **Fix:** Ramp the gain per sample in the workers. AcousticTapCell has what is needed (setGainTarget() / nextGain(), a linear ramp that ends at exactly the target): fed with targetLevels it replaces the one-pole and also cures audio-C5. With it, a cell is skipped only once its ramp is over, and its smoother is reset then (audio-C4).
- **Before fixing:** The severity depends on the buffer. At 64 to 128 samples it is close to inaudible, from 256 up it is a click on sustained low sounds.

  Points to watch in the proposed fix (ramp in the workers with AcousticTapCell):
  - The one-pole on `levels` has to stay for the GPU algorithms, which are given the same `levels.data()`.
  - AcousticTapCell settles its gain at once on the first block after prepare(). At Start the direct sound would then begin at full level, where it fades in today.
  - It closes a cell at -80 dB, while the levels of the direct path go down to -92 dB.
  - The offline-render baselines change.
  - Its reset of the smoother when a cell opens is what audio-C4 needs.
- **Not verified:** Not listened to. The GPU algorithms were read, not run.

#### audio-C7: One NaN sample on one input makes every speaker output NaN until the audio device is restarted; Stop and Start does not help

`Source/MainComponent.cpp:19804`, `Source/MainComponent.cpp:19920`, `spatcore/wfs/InputBufferProcessor.h:405`, `spatcore/dsp/WFSHighShelfFilter.h:53`, `Source/Sampler/SamplerFileOps.h:57`. Since: older.

- **Mechanism:** Nothing checks the inputs. The sample goes into the input's delay line and from there through one air-absorption shelf per speaker. WFSHighShelfFilter is recursive and has no way back: once y1 is NaN, every later output is NaN. OutputEQBiquadFilter and ReverbBiquadFilter start again from rest after a non-finite sample since the earlier audit (audio-N1), but this filter and WFSBiquadFilter do not. Every speaker sums all inputs, so all of them are lost. Processor state is only cleared when the device restarts. The effects chains are not the problem: they recover.
- **Trigger:** An input that arrives as float from another program and carries one bad sample: a DAW with a faulty plugin feeding WFS-DIY through JACK, BlackHole, Loopback, VB-Cable or a similar virtual device; or a 32-bit float file with a NaN or infinity in a sampler cell. An interface that converts from integers cannot send one.
- **Check:** Running app on JACK, 8 inputs and 16 outputs. A small client sent noise and one single NaN on input 1 after 8 s. Outputs 1, 4, 9 and 16 were at about -4 to 0 dBFS before. 9 s after the NaN, all four gave NaN in every half second measured. After Stop and Start: still NaN. After a device restart: normal levels. Same result with the CPU Input Buffer and with the CPU Output Buffer algorithm.
- **Second reader:** Own test program with the real algorithms, 4 inputs and 16 outputs: one NaN on input 2 makes 16 of 16 outputs NaN, still so 4 s later and after setProcessingEnabled(false/true), and gone after releaseResources and reprepare. Same result for InputBufferAlgorithm and OutputBufferAlgorithm. Running app with my own JACK client: outputs 1, 4, 9 and 16 all NaN 4 s after one NaN on input 1, after Stop and Start, and 5 s later. I looked for a finite check in applyInputPatch, the meters, the workers and the callback: there is none on the audio samples.
- **Fix:** Clean the render-source rows once, before the rings and the renderers read them. meterRenderSourceInputs() already walks every sample and sums the squares: when the sum is not finite, clear that row for the block, and log it once from the message thread. That covers hardware inputs, the sampler, stereo and effect returns. It must also run on the binaural-only path, which it does.
- **Before fixing:** Lowered to Medium. The effect is as bad as described, but it needs another program (or a float file) to send a non-finite sample, which users will rarely meet. The place for the fix is good today: the stereo decomposition runs before meterRenderSourceInputs(), and its only backend is a stateless pass-through (spatcore/dsp/StereoDecomposer.h:126). When a backend with state comes, stereoRawBuffer must be cleaned before it. If Stop also resets the workers (audio-C12), Stop and Start becomes a way out as well, because reset() clears these filters.
- **Note:** Checked a third time with the filter alone: after one NaN, 480,000 of 480,000 good samples come out not finite.
- **Not verified:** The fix was not built. The sampler file route was read, not run. What an interface plays when it is given NaN depends on its driver: silence or full scale.

#### audio-C8: The loop guard does not catch short sounds: in a loop of effect channels with a gain above 1, a click or a drum hit grows without limit and the guard never trips, or trips very late

`spatcore/effects/LoopGuard.h:398`, `spatcore/effects/LoopGuard.h:406`. Since: older.

- **Mechanism:** A trip needs the effect-to-effect feed to stay above the ceiling (+6 dBFS) for 60 ms without a break: one block below the ceiling sets the timer to 0. A short sound that travels round a loop is above it for one or two blocks per turn, with silence in between. It gets louder with every turn and the timer starts again every time. The class comment promises to stop 'a building loop from reaching the speakers', and the guard is on by default. There is no limiter after it.
- **Trigger:** Two effect channels that feed each other with a total gain above 1 (a compressor's makeup, a distortion's output), or a delay in the loop, and percussive material.
- **Check:** Test program with the real EffectsEngineCore: input to effect 1, 1 to 2, 2 to 1, +6 dB of makeup in the loop, one hit at -20 dBFS. A 5 ms hit with no delay in the loop: the guard never trips at 64, 256, 512 or 1024 samples, +184 dBFS when the test stopped. A 40 ms hit with a 250 ms delay in the loop: trips about 2 s after passing the ceiling, at +48 to +66 dBFS (64 to 512 samples). A 5 ms hit with that delay: +84 to +102 dBFS. A 120 ms hit is caught in time (+14 to +38 dBFS). With the fix below, every one of the 24 cases stays at or below +23 dBFS.
- **Second reader:** Own rig with the real EffectsEngineCore: effect 1 is a 300 ms delay, effect 2 has gain, all sends at 0 dB. A 5 ms hit with +6 dB of makeup: trips 3.5 s after passing the ceiling at 128 samples, at +77 dBFS; at 512 samples +60 dBFS. A 40 ms hit with one EQ band at +6 dB, 128 samples: no trip in 20 s, +121 dBFS. A drum pattern of two hits a second with +6 dB: trips at +76 and +51 dBFS. The same hit over a -80 dBFS noise floor, as a microphone gives: still +53 dBFS at the trip. A held tone is caught at +8 dBFS. The plan says the guard 'trips only when the feed peak holds above the ceiling' and that it 'catches runaway, not recirculation'. These cases are runaway, so the documents do not excuse them.
- **Fix:** Trip at once when the feed is far above the ceiling (tested at 12 dB above: '|| ! (feedPeak <= ceilingLinear * 4.0f)' next to the time test). Better still, let the timer run down slowly on a calm block instead of setting it to 0.
- **Before fixing:** The trigger is a little narrower than written. Send levels stop at 0 dB, so the gain must come from a module. A distortion limits itself: a loop through one at +12 dB of output stops at +16 dBFS. A compressor left on at its defaults does not limit short hits (+120 dBFS), because its attack is longer than the hit. The fix (trip at once at 12 dB above the ceiling) works in my cases, but '+23 dBFS at most' is not general: the bound is the ceiling plus 12 dB plus the gain of one turn, +33 dBFS with 18 dB of makeup.
- **Not verified:** Not run in the app. How often operators build a loop above unity gain is not known.

#### audio-C9: When the audio interface disappears during a show, the screen says nothing and goes on showing 'Processing: ON', and the sound does not come back when the interface does

`Source/MainComponent.cpp:18857`, `Source/MainComponent.cpp:18739`, `Source/MainComponent.cpp:20213`. Since: older.

- **Mechanism:** changeListenerCallback() writes a line in the session log and nothing else. The saved device is tried again only at launch (openSavedAudioDevice). JUCE's audioDeviceListChanged() closes the lost device and opens the system's default output, with prepareToPlay(), so on a laptop the show goes on through the built-in speakers. That one is still available when the interface returns, so nothing switches back. If no other device opens, nothing is tried again at all. To mend it, the operator must find out, stop processing (the Audio Interface window cannot be opened while it runs), choose the device again and start. If no device is open at that moment, Start crashes (audio-C2).
- **Trigger:** A USB cable that is touched, an interface that restarts, a JACK server that restarts, while processing runs.
- **Check:** Running app on JACK: jackd killed while processing ran, started again 3 s later. The log says 'Audio device changed: system @ 0 Hz, buffer 0 ... not playing'. A screenshot 3 s after jackd was back shows 'Processing: ON', the Audio Interface button greyed out and no message. The app had no ports in the new server.
- **Second reader:** Running app on JACK, server killed while processing ran and started again: 25 s later the app had 0 ports in it, the screenshot shows 'Processing: ON', the Audio Interface button greyed out and no message. For Windows and macOS I ran JUCE 9.0.6's own AudioDeviceManager and the app's DeviceHost with a made-up device type. When the interface leaves the list, releaseResources and prepareToPlay run on 'Built-in'. When the interface is listed again, the current device stays 'Built-in'. So that part no longer rests on reading alone. No status message exists in changeListenerCallback(). Retries exist only at launch.
- **Fix:** Show the loss in the status bar until a device plays again. When the device that ran the show is listed again, open it with deviceHost.openNamedDevice, as at launch. Consider not playing the show through a substitute output that nobody chose: with processing on, hold the output silent until the operator agrees.
- **Before fixing:** The fix should not use openNamedDevice(): it opens at the device's default rate and buffer size (setDeviceAllChannels sets both to 0). After the loss, deviceManager.createStateXml() still names the lost interface (seen in my test), so deviceHost.restoreFromXml() with that state brings back the rate and buffer of the show. A second consequence, the substitute being saved as the device's name, is reported as audio-C10.
- **Not verified:** What happens on Windows and macOS (the switch to the default output, no return) comes from reading JUCE 9.0.6, not from a run. ASIO devices stay listed when unplugged, so there it depends on the driver.

#### audio-C10: After the interface was lost during a show, the next launch without the interface opens the substitute output with no warning and no further try, and quitting then forgets the interface for good

`Source/MainComponent.cpp:25150`, `Source/MainComponent.cpp:23721`, `Source/MainComponent.cpp:18706`, `Source/MainComponent.cpp:18605`. Since: older.

- **Mechanism:** When the interface disappears, JUCE opens the default output. The check once per second sees another device name and calls saveSettings(). That writes the substitute's type and name; the saved XML state still names the interface. The guard deviceRestoreComplete, whose comment says 'to avoid saving fallback device', only covers the launch. At the next launch, if the interface is not ready, tryOpenSavedAudioDevice() fails with the XML state, then opens the device by the saved type and name: the substitute. That counts as opened, so nothing is logged as a warning and the retries of an unattended launch never start. The substitute is now the chosen device, and saveSettings() at quit writes it into the XML state too.
- **Trigger:** The USB interface drops out during a show and nobody chooses it again; at the next start the computer is up before the interface. Worst for a backup or a rig started with --unattended.
- **Check:** Two parts. (1) JUCE 9.0.6's AudioDeviceManager with a made-up device type: after the loss the current device is 'Built-in' while createStateXml() still names 'Interface'. (2) Running app, --unattended, with settings in that state (XML state 'Interface', name 'system'): it opens 'system' at once, no warning, no retry; after a normal quit the XML state names 'system'. Control with the name 'Interface': warnings and tries after 3, 6 and 12 s, and the settings are kept.
- **Second reader:** none; found by the second reader of the area and run by them.
- **Fix:** Take type and name in saveSettings() from the same XML state, or do not save from the once-per-second check while the open device is not the one the state names.
- **Not verified:** The fix was not built. The step in between, saveSettings() writing the substitute's name, was read and not run, because no audio system here changes its device list. The two parts around it were run.

#### audio-C11: With a JACK server that has gone, opening or reloading a show crashes the app, even if processing never ran

`Source/MainComponent.cpp:20549`, `Source/MainComponent.cpp:20556`, `Source/MainComponent.cpp:24484`, `spatcore/binaural/SofaHrtfRenderer.h:63`. Since: older.

- **Mechanism:** A JACK device whose server has gone stays the current device and reports 0 Hz and a block of 0. handleChannelCountChange() takes both numbers from any device that is not null and prepares the binaural processor with them, whether binaural is on or not. SofaHrtfRenderer::prepare() divides by the block size: (kMaxHrirTaps + blockSize - 1) / blockSize. Switching the binaural renderer on with such a device takes the same path. This is the signal 8 that audio-C2 left untraced, and refusing Start does not cure it.
- **Trigger:** JACK stops or restarts while the app is open, and then a show is opened or reloaded, or a channel count is changed. As backup of a pair, a show taken whole from the main goes the same way.
- **Check:** Running app on JACK, processing never started: jackd killed, long press on 'Reload Complete Configuration': signal 8. A handler loaded into the app gave the stack SofaHrtfRenderer.h:63, BinauralEngine.h:49, BinauralProcessor.h:122, MainComponent.cpp:20556. Same stack when jackd dies while the app is starting with a show.
- **Second reader:** none; found by the second reader of the area and run by them.
- **Fix:** In handleChannelCountChange() (also for the reverb buffers at 20477) and where binaural is switched on, use the device's rate and block only when both are above 0, otherwise the values used for no device (48000 and 512). prepareToPlay() prepares everything again when a device starts.
- **Not verified:** The fix was not built. Only JACK was seen to report 0; other device types were not checked for it. The binaural switch and the path through a pair were read, not run.

#### audio-C12: At Start, the speakers first play the last 45 to 55 ms of what was playing at the last Stop, at full level, however long ago that was

`Source/MainComponent.cpp:20256`, `spatcore/wfs/InputBufferProcessor.h:205`, `spatcore/wfs/OutputBufferProcessor.h:239`, `spatcore/effects/EffectsEngineCore.h:742`. Since: older.

- **Mechanism:** Stop only puts the workers to sleep. Their delay lines, input rings and output rings keep what they held, and Start wakes them up: every speaker reads the old sound out of the delay line for as long as its delay lasts. clearReverbTails() clears the reverb for exactly this reason (audio-R5 of the 2026-12-26 audit); the direct sound was not covered. The effect returns also keep one block: requestClear() at Stop is only carried out at the next batch, after the first return has been taken from the ring.
- **Trigger:** Press Stop while there is sound, wait until it is quiet, press Start. The longer the distance from source to speaker, or the System Latency, the longer the burst.
- **Check:** Running app on JACK, 8 inputs with noise, all 16 outputs recorded. Stop, noise removed, 3 s of silence, Start: a burst of 45 ms (512 samples, no effects) and 55 ms (1024 samples, 2 effect channels), peak -5 dBFS, against -3 dBFS while running, then silence. Effects engine in a test program: the first return after the clear has the old block at full level (0.50), the next ones are 0.
- **Second reader:** Running app: noise, Stop, 4 s of silence, Start. Three slots of 20 ms with sound on all four recorded outputs, up to -3.9 dBFS (-0.5 dBFS while running), then silence. Own program with both CPU algorithms, 1.5 s between Stop and Start: peak 0.16 against 0.18 while running, for 38 ms at 256 samples and 48 ms at 1024. The Output Buffer algorithm, only read by the finder, does the same. Effects core: the first return after requestClear() is the old block at full level (0.50), the next ones are 0. The comment in clearReverbTails() shows that this behaviour is not wanted.
- **Fix:** On Stop, after setProcessingEnabled(false), stop the workers, call the processors' reset(), fill their head start again (primeOutputs, alignment.prepare) and start them, with the audio callback held out, as clearReverbTails() does for the reverb. In the effects core, let requestClear() for all channels also make pullReturn() throw away what the rings hold.
- **Before fixing:** The fix works for the Input Buffer algorithm: in a copy (stop the threads, reset(), alignment.prepare, primeOutputs, start) the burst is gone, and it takes about 7 ms for 4 inputs. Use the processors' reset() and not prepare(): prepare() puts the floor reflection filters back to their defaults, and pushFloorReflectionFilters() would then have to follow. The GPU algorithms were not looked at.
- **Not verified:** The Output Buffer and the GPU algorithms were read, not run.

#### audio-C13: The binaural monitor goes silent after a change of buffer size, sample rate or device made while processing is stopped, until processing is switched on and off again

`Source/MainComponent.cpp:22592`, `Source/MainComponent.cpp:23042`, `Source/MainComponent.cpp:23549`, `Source/DSP/BinauralProcessor.h:208`. Since: older.

- **Mechanism:** Once processing has run, audioEngineStarted stays true. A device restart then calls setupSharedInputFeed(), which connects the binaural worker to the shared rings whether processing is on or not. With processing off, the callback feeds the monitor through pushInput(), into the worker's private rings, and nobody writes to the shared ones. The worker waits for data that never comes. handleProcessingChange(false) takes care to disconnect the shared rings; the device restart connects them again.
- **Trigger:** Use the headphones to prepare a show: processing on, then off, binaural on, change the buffer size in the Audio Interface window, which can only be opened while processing is stopped.
- **Check:** Running app on JACK, noise on the inputs, binaural on outputs 17 and 18. Processing on, then off: -22 dBFS. Device restarted (a JACK port disconnected, which makes JUCE stop and start the device): -180 dBFS, and still so 2.5 s later. Processing on and off once more: -22 dBFS.
- **Second reader:** Running app, noise on the inputs, binaural on outputs 17 and 18, by a user's own road: the 'Reset Device' button of the Audio Interface window. Processing never run: -21.8 dBFS. On, then off: -20.8 dBFS. After Reset Device: -180 dBFS. Switching binaural off and on again does not help: -180 dBFS. Processing on and off: -21.3 dBFS. clearSharedInputBuffers() is only called by a stop of processing, by the engine teardown and by releaseResources(), so nothing else mends it.
- **Fix:** In setupSharedInputFeed(), call setSharedInputBuffers() only when processingEnabled is true. handleProcessingChange(true) already connects them on Start.
- **Before fixing:** The fix is right. startAudioEngine() and prepareToPlay() while processing still connect the rings, and handleProcessingChange(true) connects them on every later start. Worth adding to the text: switching the binaural renderer off and on does not cure it.
- **Not verified:** The restart was triggered through JACK, not through the buffer size menu; both end in releaseResources() and prepareToPlay().

#### audio-C14: At device rates below 40 kHz, an EQ band set above half the sample rate becomes unstable and sends full-scale values and infinity to the speaker

`spatcore/dsp/OutputEQBiquadFilter.h:103`, `spatcore/dsp/ReverbBiquadFilter.h:120`, `spatcore/effects/modules/DynamicsModule.h:174`. Since: older.

- **Mechanism:** calculateCoefficients() limits the frequency to 20..20000 Hz and does not look at the sample rate. Above half the rate sin(w0) is negative, the poles leave the unit circle and the filter grows without limit. When it reaches infinity the filter starts again from rest, and grows again. DynamicsModule describes this fault in a comment, notes that 32 kHz and 22.05 kHz can be selected in the app, and limits its own two filters to 0.45 of the rate. The speaker EQ, the reverb EQs, the effects EQ, the distortion's high shelves and the delay's feedback shelf use the same class without that limit.
- **Trigger:** An interface at 32 kHz, or a headset at 22.05 or 16 kHz, with a high cut, high shelf or peak above half the rate. Such a show made at 48 kHz is enough.
- **Check:** Running app on JACK, output 1 with a high cut at 18 kHz. At 48 kHz: unchanged, about -3 dBFS. At 32 kHz: output 1 gives infinity in every half second, output 2 stays at -1 dBFS. Test program: at 32 kHz, bands at 17, 18 and 20 kHz put every block over 0 dBFS. The fuzz program found no other instability in any effect module, and none from 44.1 kHz up.
- **Second reader:** Own program through OutputEQProcessor, noise at -20 dBFS. 48 kHz: all finite. 32 kHz: high cut at 18 kHz gives infinity, peak at 17 kHz +213 dBFS. 24 kHz: high shelf at 14 kHz gives infinity. 22.05 and 16 kHz: high cut at 12 kHz gives infinity. The clamp to 0.45 of the rate, tried in a copy, makes every one of these finite and leaves the 48 kHz results as they were. No GPU kernel has a copy of these EQ filters: the speaker EQ and the reverb EQs run on the CPU, and the FDN and SDN crossovers are one-pole filters that stay stable.
- **Fix:** In both calculateCoefficients(), limit the frequency to 0.45 of the sample rate as well. The curve on screen uses the same function, so it will show what is heard. The copies in the GPU kernels, if any, need the same.
- **Before fixing:** The finding misses a third filter with the same fault and a worse effect: WFSBiquadFilter::recalculateCoefficients() (spatcore/dsp/WFSBiquadFilter.h), used for the high shelf of the floor reflections, with an allowed range up to 20 kHz. It has no recovery after infinity. At 32 kHz, a floor reflection shelf at 18 kHz on ONE input makes all speakers NaN. They stay so after the shelf is set back to 3 kHz and after Stop and Start (run with InputBufferAlgorithm). The Output Buffer algorithm and the GPU host code use the same class. So the clamp is needed in three classes, not two. Also: an effect EQ switched on with its default values is enough at 22.05 kHz, because its sixth band is a high cut at 12 kHz.
- **Not verified:** No real interface at 32 kHz. The GPU side was not looked at.

#### audio-C15: Switching an EQ band back on plays a burst of what was in it when it was switched off, even in complete silence

`spatcore/dsp/OutputEQBiquadFilter.h:61`, `spatcore/dsp/OutputEQBiquadFilter.h:236`, `spatcore/dsp/ReverbBiquadFilter.h:72`, `spatcore/dsp/ReverbBiquadFilter.h:244`. Since: older.

- **Mechanism:** A band that is off returns before its history is touched, so x1, x2, y1 and y2 keep the values of the moment it was switched off. Switched on again, the filter goes on from there. MultitapDelayModule describes this and calls reset() before switching its shelves on; DistortionModule resets on the way out. The filter itself, and so the speaker EQ, both reverb EQs and the effects EQ, do not.
- **Trigger:** Switch a band of a speaker's EQ off while there is sound, and on again later, to compare. Switching a whole output EQ off and on does it with all its bands at once.
- **Check:** Test program with the MultiChannelEQBank the speaker EQ uses: 100 Hz at -6 dBFS in, band off, 4 s of silence, band on. The burst out of silence peaks between -5 and -12 dBFS for low cut, low shelf, peak, high shelf and high cut (worst of 40 tries each). With the fix below: exact silence in all seven cases.
- **Second reader:** Own program through OutputEQProcessor::setParameters(), the call the app makes. 1 s of a 90 Hz tone, band off, 5 s of silence, band on: bursts of -4.9 dBFS (low cut), -8.4 (low shelf), -6.3 (peak) and -9.0 (high cut), with -0.2 to -6 dBFS while playing. Switching the whole EQ of a speaker off and on gives the same levels. ReverbBiquadFilter, only read by the finder, was run: -10.8 dBFS.
- **Fix:** In setParameters(), call reset() when the old shape is 0 and the new one is not (tested in a copy of OutputEQBiquadFilter). The same line in ReverbBiquadFilter.
- **Before fixing:** The proposed fix is NOT enough. With reset() in setParameters(), the band switch is silent, but switching the whole EQ of a speaker off and on still gives the full burst (-4.8 to -9.2 dBFS), although the finding names that as a trigger. The reason: a disabled channel is skipped before takePushed(), so its filters never see shape 0. Tried and silent in all cases: MultiChannelEQBank::setChannelEnabled() also marks a channel that goes from off to on, and processChannel() clears its filters before it runs them. The low cut and high shelf of the floor reflections have the same fault: InputBufferProcessor.h:257 only sets a flag and the filter keeps its history. Low cut off during a tone, 2 s of silence, on again: peak 0.48 against 0.27 while playing. OutputBufferProcessor.h:263 and WfsFrHostState.h are written the same way (read).
- **Not verified:** Not measured at the app's outputs. That the band switch of the screen and of the deck writes shape 0 was taken from the interface tables. For ReverbBiquadFilter the same code was read, not run.

#### audio-C16: The headphones come out up to three audio blocks late, another amount each time they are switched on while processing runs, or after an interruption

`Source/DSP/BinauralProcessor.h:161`, `Source/DSP/BinauralProcessor.h:393`, `Source/DSP/BinauralProcessor.h:530`, `Source/DSP/BinauralProcessor.h:726`. Since: older.

- **Mechanism:** When the binaural thread is late, the audio callback plays silence for the missing block. The thread then works through all the waiting input, so the silent block is added to the delay for good. Nothing drops old blocks until the output ring holds three.
- **Trigger:** The binaural thread is held up once for longer than a block, on a busy computer. The amount also changes from one time to the next when binaural is switched off and on. A Binaural Delay set by ear to match the stage is then no longer right.
- **Check:** Run in the copy of the app with the test, dummy JACK device, 512 samples: right after a start the output ring held 1 block. After the thread was held up for 14 ms it held 3.00 blocks, six times out of six, and still 3.00 blocks 3 s later. Ten times off and on gave 1, 1, 1, 3, 1, 2, 2, 3, 3, 3 blocks.
- **Second reader:** Own copy of the app, dummy JACK device, 512 samples. With processing off, holding the worker for 12 ms once raised the output ring from 512 to 1024 samples for good; after 45 ms it held 1535 and still did 5 s later. With processing on, nothing held up and a mostly idle computer: ten times headphones off and on left 1024 to 1535 samples waiting each time, against 512 at first. Stop and Start with the headphones on: 1535 five times out of five.
- **Fix:** When the callback finds more than one block waiting after its read for some time, drop the extra block with a short fade, or let the thread skip input it is late for.
- **Before fixing:** An interruption is only the second cause. The common one is simply switching the headphones on while processing runs, or Stop and Start with the headphones on. The worker's place in the shared input rings is not set to the newest block: setSharedInputBuffers sets it to 0 (BinauralProcessor.h:214), and prepareToPlay leaves it where it was. So the worker first plays whatever is in the ring, and that stays in the output ring as delay: 0 to 3 blocks, another amount each time, up to about 32 ms at 512 samples. The reverb taps already jump to the newest block (BinauralProcessor.h:611). I raised it to Medium because no fault or load is needed. Fix tried for off and on: moving the places to the newest block in prepareToPlay left no extra block five times out of five. Stop and Start needs the same in setSharedInputBuffers (not tried). Do not make the thread skip old input always: the extra block also covers devices that call back in bursts. The proposed slow shrink with a short fade is the safer second part.
- **Not verified:** The computer was heavily loaded by other work during the test, so how often this happens on a normal one is not known.

#### audio-C17: With SOFA files that give the ear delays in the Data.Delay table per direction, sounds come from the wrong side in the headphones, because the delays are taken as seconds although they are in samples

`spatcore/binaural/SofaLoader.h:153`, `spatcore/binaural/SofaLoader.h:176`, `ThirdParty/libmysofa/src/hrtf/resample.c:80`. Since: older.

- **Mechanism:** The loader adds the value from mysofa_getfilter_float to a time in seconds. libmysofa returns the table as it is in the file, and its own resampler scales the table by the rate ratio, which is right only for samples. A delay of 18 samples becomes 18 seconds and is then cut to the 1 s delay line.
- **Trigger:** Choose a SOFA file whose Data.Delay is one value per measurement and ear (M,R) and not zero. Files with zero delays, or with one equal pair for all directions, are not affected; the built-in set is one of these.
- **Check:** Test program with the app's loader and renderer, a file with delays up to 18 samples: the loader reports a largest relative delay of 18.000000 s. A click 1.5 m to the right reaches the left ear at 0.04 ms and the right ear at 7.38 ms; the left ear should be later, at about 7.60 ms. A file written in seconds is wrong too when the device runs at another rate: 0.000375 s became 0.000750 s at 96 kHz.
- **Second reader:** Own test set, 72 directions, delays of up to 24 samples in the table. The loader reports a largest relative delay of 24.000000 s at 48 kHz and 48 s at 96 kHz. A click 1.5 m to the right reaches the left ear at 0.042 ms and the right ear at 4.458 ms. The left ear should be 0.5 ms later than the right. The same table in seconds is right at 48 kHz (4.958 / 4.458 ms) and doubled at 96 kHz, because resample.c:81 scales it by the rate ratio, which is right only for samples.
- **Fix:** Divide the two delays by the set's sampling rate after mysofa_open (hrtf->DataSamplingRate.values[0]) before adding them, and refuse a relative delay above a few milliseconds.
- **Before fixing:** Fix tried: with the two delays divided by hrtf->DataSamplingRate.values[0] after mysofa_open, the left ear comes at 4.958 ms at both 48 and 96 kHz, and the built-in set is unchanged. That the SOFA standard gives the delay in samples is my memory too; no document on this computer says it.
- **Not verified:** That the SOFA standard defines the unit as samples is from memory, since no network was used. The loader and libmysofa contradict each other either way. Not listened to in the app.

#### audio-C18: A snapshot recall holds the app up while it reads every sampler file again and redraws every gradient map, which is noticed with blurred shapes or many samples

`Source/MainComponent.cpp:21547`, `Source/MainComponent.cpp:21573`, `Source/Sampler/SamplerManager.h:127`, `Source/GradientMap/GradientMapEvaluator.h:296`. Since: older.

- **Mechanism:** handleConfigReloaded runs on the message thread at every recall. It calls syncSamplerChannel(ch, true) for all inputs, which loads and mixes down all files of every active sampler, and rebuildAllGradientMaps(), which redraws all layers of all inputs. Neither looks whether the recall changed any of it. A blurred shape is drawn into an image of the whole stage and convolved with a kernel of up to 63 x 63.
- **Trigger:** A show with a few blurred gradient shapes or several inputs with samples; fire any snapshot cue, even one about other inputs. Everything that moves stops for the duration, then catches up five times as fast.
- **Check:** Measured. Optimised build of the evaluator: one shape with 2 m blur takes 200 ms on a 20 x 10 m stage and 950 ms on 50 x 30 m (5 m blur: 320 ms and 2.1 s); without blur under 1 ms. Reading 12 stereo files of 30 s: 130 to 170 ms from the disk cache. In the app (Debug, busy computer): reload 1.0 s with neither, 3.8 s with those 12 files, 2.6 s with one blurred shape on 4 inputs.
- **Second reader:** The log shows 'loaded audio for 8/8 cells' at every reload, also for a recall whose scope held attenuations only. Own optimised build, less loaded machine: a 4 x 4 m shape with 2 m blur takes 34 ms on a 12 x 10 m stage, 50 ms on 20 x 10 m and 430 ms on 50 x 30 m. With 5 m blur: 61, 111 and 963 ms. Without blur: under 0.1 ms. 12 stereo 24-bit files of 30 s read and mixed: 56 ms from the disk cache. In the app (Debug), one blurred shape on 4 inputs raised a reload from 0.8-1.0 s to 1.8-2.0 s.
- **Fix:** Keep the file name, size and date with each loaded cell and reuse the buffer when they are the same. Redraw a gradient map only when its nodes or the stage changed. Blur only the shape's own rectangle, in two one-dimensional passes.
- **Before fixing:** Only shows with BLURRED gradient shapes (blur is 0 by default) or many sample files notice it. The first reader's times are two to four times too high, since the machine was loaded. Fair figures: about 50 to 110 ms per blurred shape on a 20 x 10 m stage, 0.4 to 1 s per shape on 50 x 30 m, about 60 ms per 12 files. The code expects a recall to cost 'tens of ms' (MidiSnapshotTrigger.h:53). The catch-up at five times the speed is right (ControlClock: 0.1 s per 20 ms tick), but a stall over 2 s is dropped, not caught up.
- **Not verified:** The total time in a Release build of the app; the parts were timed alone, on a loaded machine.

#### audio-C19: A sampler set starts again at its first cell whenever any snapshot is recalled and at every step of the set's Level, position or pressure controls; each of those steps also reads all the input's files from disk again

`Source/Sampler/SamplerData.h:207`, `Source/Sampler/SamplerEngine.h:100`, `Source/MainComponent.cpp:813`, `Source/MainComponent.cpp:19340`. Since: older.

- **Mechanism:** The place in the sequence (currentIndex, and the shuffled order in round robin) lives in the SamplerSet the engine holds. loadSet replaces it by a new one read from the show, with the index at 0. It is called at every recall (syncSamplerChannel) and, through notifyDataChanged, at every change of a set value. The same callback calls loadChannelCells, although a light updateCellValues exists for the cells' own sliders for exactly this reason.
- **Trigger:** A performer plays a set of four cells in order and has played cells 1 and 2. A cue recalls a snapshot: the next hit plays cell 1 again. The same when the operator touches the set's level fader; with many or long files the app also stutters while the fader is dragged.
- **Check:** Ran in the app. Cells played 0, 1, [snapshot recalled], 0. Cells played 0, 1, [one step of the level slider], 0. The slider step took 1.7 s in the Debug build with 12 files of 30 s; the reading alone is 130 to 170 ms in an optimised build.
- **Second reader:** Next cells asked from the running engine: 0 1 [recall of a snapshot that holds only attenuations] 0 1 [one step of the set's level] 0 1 [one step of a cell's attenuation, the light path] 2. Each recall also logged a full reload of the cells.
- **Fix:** In loadSet, keep currentIndex and shuffledOrder when the cell list and play mode are the same as before. For set values, call loadChannelSetFromTree only, and leave loadChannelCells to changes of a file.
- **Before fixing:** The fix needs one more thing: with loadChannelSetFromTree alone for set values, applySamplerSetPositionIfChanged must still be called, or the set's position boxes no longer move the input. In loadSet the comparison must be made under setLock.

#### audio-C20: Path Mode follows a drawn path at 50 to 80 % of the speed of the hand, whatever the speed limit, and the source stands still at every second step

`spatcore/dsp/InputSpeedLimiter.h:166`, `spatcore/dsp/InputSpeedLimiter.h:191`. Since: older.

- **Mechanism:** One tick goes to at most one waypoint (step = min(maxStep, distance)). The next tick finds itself on it, takes it off the queue and ends without moving. So at most 25 waypoints a second are used, while a drag records up to 50. The documentation (CLAUDE.md:603) says constant speed between waypoints.
- **Trigger:** Max Speed 20 m/s and Path Mode on. Draw a curve on the Map for two seconds at 1 m/s: the source has done half of it when the hand stops and needs two more seconds. After four seconds of drawing the queue of 100 is full and points of the path are dropped.
- **Check:** Test program with the class itself, one waypoint every 20 ms. Finger at 0.5, 1 and 3 m/s, limit 5 and 20 m/s: the source covered 50 % of the way, stood still in 49 or 50 of 100 ticks, and took 1.98 s more to finish.
- **Second reader:** Class run with real time stamps, hand at 1 m/s for 2 s, limit 20 m/s. Mouse every 1 ms: 100 waypoints, source at 49 % of the way, still in 50 of 99 ticks, 1.96 s late. Every 8 ms: 59 %, 1.32 s late. Every 16.7 ms: 82 %, 0.40 s late. Path Mode off: 100 %.
- **Fix:** Spend the whole step in one tick: go to the waypoint, take it off, and carry on towards the next one with what is left of maxStep, until it is used up or the queue is empty.
- **Before fixing:** 'About half' is the worst case. With an ordinary mouse it is 60 to 80 % of the hand's speed. The source stands still at about every second tick in all cases. The capture is limited to one waypoint per 20 ms, but with mouse events every 8 or 16 ms it is one per 24 or 33 ms. The proposed fix is right; anyMoving must stay true while waypoints remain.
- **Not verified:** With a mouse in the app: its events come less evenly, so the factor there is between about a half and three quarters.

#### audio-C21: With Path Mode, the rest of a drawn path outlives what replaces it: a cue's position is reached only after the old path has been walked to its end, and switching Max Speed off and on again sends the source back along the old path

`spatcore/dsp/InputSpeedLimiter.h:120`, `spatcore/dsp/InputSpeedLimiter.h:135`, `spatcore/dsp/InputSpeedLimiter.h:272`, `Source/MainComponent.cpp:24038`. Since: older.

- **Mechanism:** The queue of up to 100 waypoints is emptied only by a new drag or by switching Path Mode itself off and on. While the limit is off, process() copies the target and leaves the queue as it is. A position written by a cue, a recall, OSC or typing only changes the final target, which is used once the queue is empty. No caller in Source clears the waypoints.
- **Trigger:** Max Speed 0.5 m/s and Path Mode on, a path drawn faster than that. (a) The operator switches Max Speed off to let the source arrive, and on again later: the source leaves its place and walks the remaining path again. (b) A cue moves the input while it is still walking: it goes to the end of the old path first and only then to the cue's position.
- **Check:** Test program with the class: a 4 m path drawn in 1.7 s, limit 0.5 m/s, 67 waypoints left. Limit off: source at 4.00. On again 10 s later with nothing else touched: the source runs back to 0.70 and is at 4.00 again after 14.5 s. A new target of -1.00 while it walks: it goes to 4.00 first and arrives after 18.0 s.
- **Second reader:** none; found by the second reader of the area and run by them.
- **Fix:** Clear the waypoints when the limit is switched off, and when the target changes by anything but a recorded drag (for example when setTargetPosition gets a new position while isRecording is false).
- **Not verified:** Run with the class only. That MainComponent does nothing more than pass the target, the limit and the switch at each tick was read.

#### audio-C22: With the Random shape, turning an LFO phase down throws the source by up to the full amplitude at every degree

`Source/DSP/LFOAxis.h:73`, `Source/DSP/LFOAxis.h:83`. Since: older.

- **Mechanism:** Random picks a new target when the phased ramp is smaller than at the last tick, which it takes for the end of a cycle. Turning the phase down makes it smaller too. The bridge that should hide a phase change is worked out after the targets were changed, so it compares two values that both use the new targets and does not see the step. The change log (line 519) promises that no LFO change makes a source jump, a phase included.
- **Trigger:** An input, effect or cluster LFO with shape Random, amplitude 5 m, period 10 s. Drag its phase dial, or the common phase dial, downwards. A preset or a cue that brings a lower phase does it once.
- **Check:** Test program with LFOProcessor, phase changed by one degree per tick. Downwards: biggest step 5.29 m in one tick, 81 of 90 steps above 0.3 m. Upwards: 0.011 m. Sine downwards: 0.026 m.
- **Second reader:** Test program with LFOAxis, amplitude 5 m, period 10 s, one degree per tick for 90 ticks. Random downwards: biggest step 8.99 m, 82 steps above 0.3 m. Upwards: 0.005 m. Sine downwards: 0.023 m. One cue that lowers the phase by 90 degrees: steps of 3.27, 0.01, 0.00, 0.85 and 0.91 m in five trials. It breaks the promise in change_log.md:519.
- **Fix:** Detect the end of a cycle on the axis's own ramp plus the old phase (compare with the previous phase still applied), or work out 'was' before new targets are picked.
- **Before fixing:** The step can reach the peak-to-peak range (twice the amplitude), not only the amplitude. For a single cue the size is a matter of chance. The fix (find the end of a cycle with the previous phase still applied) works: a phase raised across the wrap then no longer picks a target, and the bridge takes the step.

#### audio-C23: In a Shared Position cluster, an audio-triggered movement, or a movement while one member is tracked, takes some members away from the shared point; the next edit of any member throws them back in one step

`Source/Automation/AutomOtionProcessor.h:1053`, `Source/Automation/AutomOtionProcessor.h:1318`. Since: older.

- **Mechanism:** The members share a point because every ordinary position write is copied to the others (propagateSharedClusterPosition). AutomOtion writes with setProperty and leaves that out, relying on each member making the same movement. The audio trigger starts the one input only. startClusterMotion skips a member that is tracked or has its sampler on and moves the rest.
- **Trigger:** Inputs 1 to 4 share (2, 2). Input 3 has an audio trigger to x = 8. A hit moves input 3 alone to x = 8. Later somebody nudges input 1: input 3 jumps from 8 to 2.
- **Check:** Test program with the real store and processor. After the trigger: 2.0 2.0 8.0 2.0; after the next edit of input 1: 2.0 2.0 2.0 2.0. Cluster start with input 2 tracked: -6.0 2.0 -6.0 -6.0.
- **Second reader:** In the app, inputs 1 to 4 sharing (2,2). Input 3 started as the audio trigger starts it (startMotion(2,-1,true)): x = 2, 2, 6, 2. Then input 1 nudged to 2.1: 2.1, 2.1, 2.1, 2.1. Cluster start with input 2's Tracking button on: -5, 2, -5, -5.
- **Fix:** In a Shared Position cluster, let the trigger start the cluster, refuse a start when a member is tracked, and write each step once with the copy to the others.
- **Before fixing:** The second case needs only the input's own Tracking button, not tracking as a whole (see audio-C40). About the fix: refusing the start because one member is tracked goes against the Map, where a tracked member moves with the others and keeps its offset (MapTab.h:3644-3651). Moving the shared position of all members, the tracked one included, fits the rest of the app better.

#### state-C5: A speaker added after another was taken out of the middle of the list is patched past the interface's last output, and is silent, although the hardware output just freed is there

`Source/Helpers/OutputAutoPatch.h:48`, `Source/Parameters/WFSValueTreeState.cpp:4941`, `Source/Parameters/WFSValueTreeState.cpp:5472`. Since: beta77.

- **Mechanism:** Once an output is gone from the middle, or the list has been reordered, the rows no longer share one offset. growRows then takes the first free column after the last one in use and wraps only at the width it is given. That width is the patch's cols, which applyColsPolicy never lets go below 64, whatever the interface has. The patch window's own rule (PatchMatrixComponent) checks isHardwareChannelActive, but it does not run for rows the host manages. Before beta77 a hole could not appear, because outputs only left from the end.
- **Trigger:** 16-output interface, outputs 1 to 16 on hardware 1 to 16. Remove output 5, add an output. The new one is patched to hardware output 17. Hardware output 5 stays unused.
- **Check:** Run on the app with a JACK dummy device of 16 outputs. patch_get says hardware_channels_open 16, and after the delete and the add it says '17: [17]' with 5 free.
- **Second reader:** Own driver on the unmodified app with a JACK dummy device of 16 outputs: patch_get says hardware_channels_open 16; outputs 3 and 9 deleted, three outputs created. They go to hardware 17, 18 and 19, while 3 and 9 inside the device stay free. Read: growRows is given the patch's cols, which applyColsPolicy keeps at 64 or more. The matrix's own rule with isHardwareChannelActive (PatchMatrixComponent.cpp:805 and 816) no longer runs for outputs, because beta77 set hostManagesRows for them.
- **Fix:** When activeHardwareOutputs is known and above 0, look for a free output only below it: after the last one in use, then from the first. If none is free, leave the new output unpatched, as the header of OutputAutoPatch says.
- **Before fixing:** It needs an interface with fewer than 64 outputs whose last output is already in use. On a 64-output interface the search wraps and does find the hole. The proposed fix has a side effect as written: with a small device open (a show prepared on a laptop with 2 outputs) every added output would stay unpatched and be silent at the venue. CLAUDE.md rejects clamping to the opened device for the inputs for that reason. Better: first a free output inside the open device (after the last one in use, then from the first), and if there is none, today's rule.
- **Not verified:** Done over MCP, not in the Arrange window; both call the same functions.

#### state-C6: Reload Input Config after deleting an input, or "Load anyway" on a mismatched show, puts every input after the re-created one on its neighbour's hardware input

`Source/Parameters/WFSFileManager.cpp:4303`, `Source/Parameters/WFSValueTreeState.cpp:4185`, `Source/Parameters/WFSValueTreeState.cpp:4418`, `Source/Parameters/WFSFileManager.cpp:4372`, `Resources/lang/en.json:409`. Since: older.

- **Mechanism:** The merge appends the input that the session lacks, but nothing gives it a patch row. The reorder loop then calls moveInputChannelNodeAndRow (from, target). moveInputPatchRow returns at once because `fromSlot >= rowsArr.size()`, so the node moves and its row does not. All rows from there on belong to the wrong channel, and normalizeInputPatchRows adds the missing row at the end. The code comment promises "the live patch must travel with the channels". The output version does it right: applyOutputsSection calls normalizeOutputPatchRows() first, "the added ones too, before any of them moves".

  The dialog has a general line that moved channels get another channel's inputs, so the operator is warned, but nothing makes it necessary. The same dialog says the input "is created with default settings"; it comes back with the file's settings.
- **Trigger:** Delete input 5 of 8, change your mind and press Reload Input Config on the Inputs tab (deleting cannot be undone, so this is the natural way back), then Load anyway. The same with Load anyway at launch after state-C2.
- **Check:** Run on the app, buttons and dialogs pressed with xdotool, hardware inputs read from a snapshot stored afterwards. Both ways give the same: input 5 on hardware 6, 6 on 7, 7 on 8, 8 on 9. Then I built the app with one added line (see fix): input 5 on 9, and 6, 7, 8 on their own inputs again, in both cases.
- **Second reader:** Own driver, buttons pressed with xdotool, patch read with patch_get. Input 5 deleted, then Reload Input Config and Load anyway: input 5 on hardware 6, 6 on 7, 7 on 8, 8 on 9. The same through quit, attended launch and Load anyway. A stereo input was not tried by the finder, so I ran it: a stereo input 9 in place 3, deleted and reloaded, came back with one hardware input only (3), and all inputs after it moved by one. I ran a build with the proposed two lines (I compared its source with the tree, that is the only difference). It gives 5 on 9 with the rest right, and the stereo input back on 9 and 10 with the rest right, both ways.
- **Fix:** In applyInputsSection, before the reorder loop: `if (channelListFromInventory) valueTreeState.normalizeInputPatchRows();`. Tried, it works. Better still, give the re-created input the hardware inputs its hwInputs attribute names in the file, when they are free. Then drop the line about crossed rows from the dialog for this case and correct "created with default settings".
- **Before fixing:** The dialog is more exact than the finding says. For this case it lists '#5 (Mono) is created with default settings' and 'hardware inputs stay with their row position, so every moved channel gets another channel's inputs'. That is what happens, and the operator confirms it. It is still a defect: the code comment above the loop says the live patch must travel with the channels, the outputs do it, and that line is no longer true where the order alone differs, because there the rows do move. 'Created with default settings' is wrong, the file's settings come back.

  The way back that works today is Reload Complete Configuration, as long as no auto-save has written system.xml since.
- **Not verified:** Stereo inputs were not tried.

#### state-C7: Saving a show into a new folder leaves its impulse response, samples, SOFA files and snapshots behind without saying so, and the convolution reverb goes silent as soon as the folder is picked

`Source/gui/SystemConfigTab.h:4517`, `Source/Parameters/WFSFileManager.cpp:116`, `Source/MainComponent.cpp:24834`, `Source/DSP/ReverbIRLoader.h:109`. Since: older.

- **Mechanism:** The only way to save a show elsewhere is Select Project Folder, then Store Complete Configuration. The first makes empty ir, samples, sofa and snapshots folders in the new place, the second writes the six section files. Nothing copies the media or the snapshots, and the status line says "Complete configuration saved."

  All media paths follow the project folder at once. The 50 Hz push sees the IR under another path, asks the loader for a file that does not exist, and the loader calls engine.unloadIR().
- **Trigger:** With processing on and a convolution reverb in use, press Select Project Folder and choose an empty folder, for example a USB stick for the venue. Then store. Later open the show from the stick.
- **Check:** Run on the app with a dummy JACK device and an IR in ir/hall.wav, processing running, one snapshot stored. Right after the folder was picked the log said: Reverb IR "hall.wav" not loaded: the file does not exist. After Store the new folder held the six section files, with ir/ and snapshots/inputs/ empty.
- **Second reader:** Own driver with a dummy JACK device, processing on, reverb type IR with ir/hall.wav, one snapshot stored. The log had no complaint before. After Select Project Folder with an empty folder it said: Reverb IR "hall.wav" not loaded: the file does not exist. After Store Complete Configuration the new folder held the six section files, a .wfs file and empty ir, samples, sofa, backups and snapshots folders. ReverbIRLoader calls engine.unloadIR() right after that log line. No earlier audit lists it.
- **Fix:** When a folder without section files is chosen while a show is open, ask whether to copy the media and the snapshots, and copy them before the project folder is switched. At the least, say after the store which files the show names and the folder does not have. The pair already compares media files, so that list exists.
- **Before fixing:** The message is in the session log only. The help card 'Session Data' tells the operator to create a new folder for a new project and does not mention the media. Copying the whole folder in the file manager and opening the copy keeps everything, and that is the workaround. The audio was not recorded by me either.
- **Not verified:** The silent reverb was concluded from the log line and ReverbIRLoader; the audio was not recorded. Samples and SOFA files were only read.

#### state-C8: Recalling a snapshot made before an input was added switches off and resets that input's sends to the effects

`Source/Parameters/EffectsSnapshotScope.h:295`, `Source/Parameters/WFSValueTreeState.cpp:290`. Since: older.

- **Mechanism:** The send rows effectSendLevels and effectSendOns always have 64 columns, one per possible input number. A snapshot therefore stores "off, 0 dB" for inputs that did not exist when it was made, and the recall writes the whole row. Everything else of the new input is left alone, because the snapshot has no <Input> entry for it. For mutes of added outputs this was fixed in beta76 (state-N9: "Outputs added since it was stored keep their mutes"). The sends between effects have the same fixed width.
- **Trigger:** A show with an effect and a list of cues. Add input 9, send it to effect 1, then fire any older cue that has the effect's "From Inputs" item in scope (the default).
- **Check:** Run on the app: snapshot "Old cue" stored with 8 inputs and one effect, then input_create, then input 9 switched on to effect 1. After recalling "Old cue", input_get_effect_sends for input 9 said on: false. In a second run its level went from -3 to 0.
- **Second reader:** Own driver. Snapshot 'Old cue' stored with 8 inputs and one effect, then input 9 created, its send to effect 1 switched on at -3 dB. After recalling 'Old cue' over OSC, input_get_effect_sends for input 9 said on: false, level 0.0, while input 2's send came back as stored. mergePackedRow keeps only the columns the snapshot does not name, and a send row always names all 64.
- **Fix:** At recall, keep the live value in the columns of live inputs that have no <Input> entry in the same snapshot file. For the rows between effects, use the <Effect> entries in the same way.
- **Before fixing:** The proposed test is sound. A store writes an <Input> entry for every live input whatever the scope is (extractInputWithExtendedScope is called for each slot and always writes id and name), and it keeps the entries of deleted numbers. A missing entry therefore means that the input did not exist.
- **Not verified:** The rows between effects were only read.

#### gui-C2: When channels are moved, deleted or added while their tab is on screen, the Stream Deck goes on editing the old place: another channel than the one shown

`Source/Controllers/DialsAndButtons/pages/InputsTabPages.h:86`, `Source/Controllers/DialsAndButtons/pages/OutputsTabPages.h:82`, `Source/Controllers/DialsAndButtons/pages/EffectsTabPages.h:107`, `spatcore/controllers/streamdeck/StreamDeckManager.h:146`, `Source/MainComponent.cpp:1914`, `Source/MainComponent.cpp:1924`, `Source/MainComponent.cpp:20374`, `Source/MainComponent.cpp:21384`. Since: beta77; inputs older.

- **Mechanism:** A page keeps the place (slot) of its channel from the moment it was built. The deck's setChannel does nothing when the channel number has not changed, and neither handleChannelCountChange nor handleConfigReloaded asks for the page again. When the shown number no longer exists, the page builder returns and the old page stays.
- **Trigger:** The Inputs, Outputs or Effects tab is on screen with a Stream Deck connected, and the AI assistant moves or deletes a channel, or another show with another channel order is opened. The deck is right again after the channel or the sub-tab is changed. The Arrange windows are opened from System Config, so leaving that tab builds the page again.
- **Check:** Run in a copy of the app with a test added to it. It makes the same calls as a move or delete and applies one click to dial 1 of the deck's page. Inputs, screen on #1, #1 moved to place 3: the click changed #2 (-10.0 to -11.0). Outputs, same move: #2 changed. Then the first output (#2) deleted: #3 changed. Effects, #1 moved to place 2: #2 changed.
- **Second reader:** In a copy of the app the second reader drove the assistant's real tools over MCP and gave the clicks to the deck's own callback. Inputs tab, screen on #1: input_move of #1 to place 3, then one click on dial 1 changed #2. output_move: the click changed #2 with #1 on screen. effect_move: the same. After another channel was selected and #1 again, the click changed #1. grep finds no refreshCurrentPage in handleChannelCountChange or handleConfigReloaded. The Arrange windows are modal, so they are not a trigger.
- **Fix:** Call the deck's refresh at the end of handleChannelCountChange and handleConfigReloaded. When the number is dead, show an empty page instead of keeping the old one.
- **Before fixing:** The case "the shown number no longer exists" does not go wrong for the tab on screen. The tab moves to the nearest live number, tells the deck, and the page was right (output_delete of the shown #1: screen and deck on #2). Deleting a channel that stands before the shown one is what goes wrong. One more trigger, from reading: on the computer of a pair that follows, a move made on the main one arrives through handleConfigReloaded (MainComponent.cpp:16657 and :16704). Fix tried (refreshCurrentPage at the end of both functions): all three cases right. Side effect: every snapshot recall then also ends a browse on the deck and redraws the page.
- **From the other finding on this (Source/MainComponent.cpp:1928):** Outputs tab on output 3, Stream Deck connected. The list had been rearranged and not stored. Press Reload Output Config on that same tab, then turn Attenuation: output 5 is attenuated. The same happens when an assistant calls output_move, output_delete, effect_move or effect_delete, or another show is opened, while the tab is shown. The inputs' page has the same pattern and is older. The trigger is narrow: a Stream Deck connected and a list change that does not come from the Arrange window. That is close to Low; I keep Medium because the dial writes to another speaker while the tab shows nothing of it. The inputs' page has the same fault and is older (now run, not only read). Fix: handleConfigReloaded also runs at every snapshot recall, and refreshCurrentPage() leaves a list that is being browsed on the deck. Refresh only when the slot of the shown channel has changed. No device was connected: the dial's getValue was read, setValue was not called.
- **From the other finding on this (Source/Controllers/DialsAndButtons/pages/EffectsTabPages.h:971):** A show without effects, the Effects tab on screen, and effects are added by the assistant or by a show that is opened. Same cause as gui-C2. With the refresh tried there, the page appeared at once.
- **Note:** Found by two readers independently.
- **Not verified:** No Stream Deck was connected; the click was given to the bound page. The assistant's own tools were not called; the test used the functions behind them.

#### gui-C3: When the input selected on the hidden Inputs tab is deleted, the Stream Deck page of the tab on screen changes to that number, and the dials edit another output than the one shown

`Source/MainComponent.cpp:2775`, `Source/MainComponent.cpp:2852`, `Source/gui/ChannelSelector.h:640`. Since: older.

- **Mechanism:** The Inputs tab's onChannelSelected calls setChannel on the deck without asking whether the Inputs tab is on screen. The Outputs, Reverb and Effects handlers have that check. The channel selector fires it by itself when its input is no longer there.
- **Trigger:** The Outputs tab is on screen with a deck connected. The input that is selected on the Inputs tab is deleted by the assistant, or another show without that input number is opened.
- **Check:** Run in the copy of the app with the test: Outputs tab showing output #3, input #8 selected on the Inputs tab and then deleted. The deck's channel became 7, and one click on dial 1 changed output #7 (-10.0 to -10.5), not #3.
- **Second reader:** Own copy of the app: Outputs tab on screen with #3, input #8 selected on the hidden Inputs tab, then input_delete #8 by the assistant. The deck's channel became 7 and one click changed output #7, with #3 still on screen. Only the Inputs handler (MainComponent.cpp:2775) lacks the check of the current tab.
- **Fix:** Add the same check of the current tab as in the Outputs handler; the tab change already sends the channel when the Inputs tab is shown.
- **Before fixing:** The Clusters tab can be hit in the same way (reading). Fix tried (the check of the current tab in the Inputs handler): the deck stayed on #3. Keep sendVisualisationToRemotes() outside the check.
- **Not verified:** No Stream Deck was connected; the click was given to the bound page.

#### gui-C4: If the Wizard of OutZ is left open while outputs are rearranged, Apply puts the array on other speakers than the starting output it shows

`Source/gui/OutputArrayHelperWindow.cpp:1556`, `Source/gui/OutputArrayHelperWindow.cpp:678`, `Source/gui/OutputsTab.h:2589`. Since: beta77.

- **Mechanism:** applyToOutputs uses the index of the selected item as the slot. The list of the selector is filled only when the window is opened from its button. The window is not modal and stays open, so after an Arrange, an add or a delete the item index belongs to the old order.
- **Trigger:** Outputs in the order 8,1,2..7. Open the wizard and select starting output 8 (first item). In System Config, arrange them back to 1..8. The window still shows 8. Apply: the array is written from output 1 on, over positions, angles, array number and options of outputs that were not meant. With the right slot, the call would have been refused for lack of outputs. Ctrl+Z on the Outputs tab brings them back.
- **Check:** Test code in a copy of the app, with the real window: 'order 1 2 3 4 5 6 7 8, window still shows 8', then 'array 9 went to outputs 1 2 3 4 5 6 7 8; status: Applied 8 speakers to Array 9'.
- **Second reader:** Run on the unmodified app with real mouse clicks. Outputs 1..16, wizard opened and left at its default, starting output 1. Two outputs created and put first over MCP. The window still says 1. A click on Apply wrote array 1 and the positions to outputs 17,18,1,2,3,4,5,6 instead of 1 to 8. Ctrl+Z on the Outputs tab brought everything back. Nothing else refreshes the selector: refreshOutputChannels is called only from openArrayPositionHelper.
- **Fix:** Take the slot from the selected number: getSlotForOutputNumber(startOutputSelector.getSelectedId()). Call refreshOutputChannels() from OutputsTab::refreshFromValueTree.
- **Before fixing:** The ordinary case is simpler than the one described: add front fills at the top while the wizard is open with starting output 1. Fix: getSlotForOutputNumber returns -1 for a starting output that has been deleted. That passes the check startOutput + N > numOutputs, and the array would then be written from the second speaker on to the first outputs of the list. It needs a refusal. The advance to the next array also goes by item index, so refreshing the selector is needed as well, not as an alternative.
- **Not verified:** Driven by function calls, not by mouse.

#### gui-C5: After the effect on screen is deleted, or a fresh session renumbers, the EQ graph shows the curve of another channel while its handles write to the one selected

`Source/gui/effects/EffectsModulePanel.h:1421`, `Source/gui/OutputsTab.h:1955`. Since: beta77.

- **Mechanism:** The graph is bound to the EQ node of one channel and is rebuilt only when a key changes. On the Effects tab the key is the slot. When the effect at slot 0 is deleted, the next one takes slot 0, and the graph stays on the deleted node. On the Outputs tab the key is the number. In a fresh session a drag gives number 1 to another node, and the graph stays on the old one. The dials beside it are right. A band dragged on the graph is written to the selected channel, and the graph does not follow.
- **Trigger:** Effects 1, 2, 3 and the Effects tab on effect 1, which is the default. Remove effect 1 in the Arrange window. The tab shows effect 2 with the EQ curves of the deleted effect 1, until another effect is selected. For outputs: a new show that was never saved, tab on output 1, drag output 2 to the top.
- **Check:** Test code in a copy of the app: 'tab shows effect 2, graph is bound to effect (DELETED), graph gain 3.0, own gain 6.0'. A band set to -12 dB on the graph wrote -12 to effect 2, and the graph kept 3.0. Fresh session: 'tab shows output 1, graph is bound to output 2, graph gain 9.0, own gain -9.0'. Selecting another effect and coming back cures it.
- **Second reader:** Run on the unmodified app. Effects 1, 2, 3 with band 3 of EQ 1 at +18, -18 and +6 dB, Effects tab on effect 1, Chain, EQ 1. After effect 1 is deleted the tab shows effect 2 by name, its gain dial says -18.0 dB, and the graph still draws the +18 dB curve. Read: loadEq rebuilds only when eqDisplayChannel != ctx.slot(). For the outputs, compactOutputNumbersToDisplayOrder gives number 1 to another node while lastEqDisplayChannel stays 1.
- **Fix:** Compare the node the graph is bound to with the wanted eqTree, instead of the slot or number.
- **Before fixing:** The effects case is not limited to the first slot: it happens whenever the nearest live number lands in the same slot, for example deleting 5 out of 1, 5, 6. The output case in a fresh session was read by me, not run. The fix is right; also compare when the wanted node is invalid.

#### gui-C6: In the Effects Matrix, Enter switches the send on when the level field has just closed by itself, or when Enter is pressed twice

`spatcore/ui/sends/SendMatrixComponent.cpp:181`, `spatcore/ui/sends/SendMatrixComponent.cpp:717`, `spatcore/ui/sends/SendMatrixComponent.cpp:928`. Since: Unreleased.

- **Mechanism:** When the field closes, endCellEdit() gives the keyboard to the matrix with the same cell selected. There Enter and Space switch the send, and '+' and '-' move its level. refresh() closes an open field without a word when the name of its row or column changes. The rest of what the operator types then goes to the matrix. The click that closes the field is guarded against switching a live send; the keyboard is not.
- **Trigger:** (a) The operator types -18 into a cell. After '-1', somebody else renames that effect (assistant, OSC, the other processor of a pair). He goes on with '8' and Enter. (b) He types -6 and presses Enter twice.
- **Check:** Run on the app with xdotool. (a) Before: Effect 3 at 0.0 dB, off. After: level 0.0 dB, send ON, so a send at full level instead of -18 dB. (b) Effect 2: -6.0 dB, ON; it was off. With the effect moved instead of renamed (M1), Enter switched on the send of the effect that had taken its place.
- **Second reader:** Own drivers. (b) '-6' and one Enter: Effect 2 at -6.0 dB, off. A second Enter 0.6 s later: ON. A third: off again. (a) '-1' typed into Effect 3, then the effect renamed: the field closes with nothing said and the level is still 0.0 dB. '8' and Enter: level 0.0 dB, send ON. Also with a rename of the row's input over plain OSC (/wfs/input/name): '-2', rename, '0', Enter gives level 0.0 dB, ON. Control: another effect renamed leaves the field open and -18 is applied. The help text of the matrix names the click, the drag, the right click and the wheel, not Enter or Space.
- **Fix:** After the field closes, do not let the matrix act on Enter, Space, '+' or '-' until an arrow key or a click has chosen a cell again. When refresh() closes a field with typed text in it, say so in the status bar. Consider keeping the field open on a rename and comparing permanent numbers instead of names.
- **Before fixing:** The rename may come from any OSC sender and may be of the row's input too, not only of the effect. Holding Enter down also switches the send several times, since the key repeats.
  Fix: keeping Enter, Space, '+' and '-' off until an arrow key or a click would also stop 'type the level, then Space to switch it on'. A smaller change is enough: ignore Enter for a short time after the field has closed, and after a close by refresh() ignore those four keys until a cell is chosen again. Comparing permanent numbers instead of names removes case (a).

#### gui-C7: On the Sampler tab, pressure mapping edits of a set are lost when a cell is then added to the set with Ctrl+click, or the set is renamed

`Source/gui/SamplerSubTab.h:1788`, `Source/gui/SamplerSubTab.h:443`, `Source/gui/SamplerSubTab.h:264`, `Source/gui/SamplerSubTab.h:1563`. Since: older.

- **Mechanism:** The tab keeps its own copy of the sets. saveCurrentSetProperty writes the enable, direction and curve of Level, Height and HF, and the XY switch and scale, to the show only, not to that copy. saveSetToValueTree, used by Ctrl+click and Rename, writes the whole set from the copy, so the old values go back into the show and the engine. Choosing another set and coming back shows the old values too.
- **Trigger:** Switch the Level mapping of a set off and set the XY scale to 20 cm. Ctrl+click a cell (the way the tab's own guide gives to assign cells). The Level mapping is on again and the scale is 5 cm.
- **Check:** Ran in the app through the tab's own controls. Stored after the edits: 0 and 0.2. After Ctrl+click on cell 6: 1 and 0.05.
- **Second reader:** Through the tab's own controls. Before: level mapping 1, curve 0.5, XY scale 0.05, cells 0,1. After the edits: 0, 0.75, 0.2. After Ctrl+click on cell 6: 1, 0.5, 0.05, cells 0,1,6. The Rename path, which the first reader had only read, also ran: mapping switched off, set renamed, mapping back to 1 and scale back to 0.05.
- **Fix:** Update the copy in saveCurrentSetProperty, for example by calling sets[activeSetIndex].loadFromValueTree(child) after the write, or write only the property that changed in saveSetToValueTree.
- **Before fixing:** Copying a set (onCopy, SamplerSubTab.h:1627) takes the same stale copy, so a pasted set lacks the pressure edits too (read). The fix in saveCurrentSetProperty covers all three. All line numbers are right.
- **Not verified:** Rename was read, not run: it calls the same function.

#### gui-C8: Dragging several inputs on the Map makes sources jump by twice their X or Y when one of them has Flip X or Flip Y on

`Source/gui/MapTab.h:1114`, `Source/gui/MapTab.h:1477`, `Source/gui/MapTab.h:1493`, `Source/gui/MapTab.h:860`. Since: older.

- **Mechanism:** Markers are drawn and hit at the stored position, without the flip. mouseDown stores the start of each selected input with the flip applied, and mouseDrag writes start + mouse movement back as the stored position. For one input the error cancels out. For several it does not. For an input that is tracked, or moved by AutomOtion, the drag writes the offset, and there the error does not cancel even for one input. The touch path has the same start value for tracked inputs.
- **Trigger:** Input 1 at x = 3 with Flip X, input 2 at x = 1 without. Select both and drag input 1 by one pixel: input 2 goes to x = 6. Drag by input 2: input 1 goes to x = -3. Input 1 alone while AutomOtion moves it: its offset becomes 3 m.
- **Check:** Ran in the app by giving the Map the mouse events. Results as in the trigger; without Flip X nothing jumps.
- **Second reader:** Mouse events given to the real Map, 1 px = 0.033 m, constraints off. Input 1 at x = 3 with Flip X, input 2 at x = 1. No flip: 3.03 / 1.03. Flip, dragged by input 1: 3.03 / 7.03. Flip, dragged by input 2: -2.97 / 1.03. Both flipped: 3.03 / 5.03. Alone with flip: 3.03. Alone with flip while AutomOtion moves it: offset 6.03 (0.03 without flip). The marker is drawn at the raw position (MapTab.h:4715-4717).
- **Fix:** Store the raw position as the start value in the four places that apply the flip (two for the mouse, two for touch).
- **Before fixing:** With constraints off the offset error is the full twice X (6.03 m for x = 3); 3 m is what remains when the stage limits it. The four places are 866-870, 896-900, 1111-1114 and 1152-1156. For touch only tracked inputs are wrong (read, not run).
- **Not verified:** The touch path for a tracked input was read, not run.

#### gui-C9: Cluster gestures on the Map treat the position constraints the wrong way round: dragging a barycentre ignores constraints that are on, and pinching or turning pulls inputs whose constraints are off back inside the stage

`Source/gui/MapTab.h:1595`, `Source/gui/MapTab.h:2198`, `Source/gui/MapTab.h:2685`, `Source/gui/MapTab.h:2769`. Since: older.

- **Mechanism:** The barycentre drag (mouse and touch) writes member + delta without WFSConstraints::constrainPosition, which the drag by the first input does call. applyClusterScale and applyClusterRotation always clamp every member to the stage bounds, whatever its Constraint X and Y say; the Stream Deck, the Space Mouse and the two-finger gesture all end there. gui-R13 fixed the same pull for the deck's position dials only.
- **Trigger:** Constraints off, cluster members outside a 12 m wide stage at x = 9 and x = 12: a turn of one degree on the Map or the deck puts both at x = 6, one on top of the other. Constraints on: drag the barycentre past the edge and a member is stored 7 m outside.
- **Check:** Ran in the app. Turn by 1 degree on the Map: (9, 5) and (12, 5) became (6, 5.16) and (6, 5.21); the Clusters tab's own rotation gives (9, 5.16) and (12, 5.21). Barycentre drag with Constraint X on: a member at x = 13.33 on a stage that ends at 6; the same drag by the first input stops at 6.
- **Second reader:** Stage x from -6 to 6. Constraints off, members at 9 and 12: one degree of rotation puts both at x = 6.00; a scale of 1.001 does the same; the Clusters tab's rotation leaves them at 9.00 and 11.98. Constraints on: the barycentre dragged by 8 m with the mouse stores x = 8, 12 and 13. The same drag by the first input with the mouse stops at 6. CLAUDE.md:2494 says constraints are enforced only when enabled, and :288 that map drag and cluster movement honour them. Constraints are on by default, so the barycentre case is met with default settings.
- **Fix:** Use constrainPosition for each member in all four places instead of nothing and instead of the fixed clamp.
- **Before fixing:** There are more places than four. moveClusterWithReference (MapTab.h:3739-3767; touch drag by the first input, and the deck) does not constrain the members either: constraints on, +3 m gave members at 7 and 8. moveClusterRefFromStreamDeck in barycentre mode (:409-425) gave the same. By reading: the member loops of a tracked reference (:2145-2157 and :3721-3735). The Clusters tab's own rotation and scale (ClustersTab.h:2849-2930) never look at the constraints: with them on, a scale of 3 stored x = 12 and 17.7. The Space Mouse moves through moveInputByDelta and was not checked for scale or turn. gui-R13 of 2026-12-26 is the deck dials only, as said.
- **Not verified:** The two-finger gesture itself; it calls the same two functions.

#### gui-C10: After an input is dragged to another place in the channel list, the Clusters tab goes on showing and moving the inputs that used to be in those places

`Source/gui/ClustersTab.h:3110`, `Source/gui/ClustersTab.h:2361`. Since: older.

- **Mechanism:** The tab keeps its member list by place (slot). valueTreeChildOrderChanged is empty, and handleChannelCountChange, which follows a reorder, does not refresh the tab. It is refreshed only by luck, when the selected cluster has a stored input order, because rewriting that order is a property change. By default there is none.
- **Trigger:** Cluster 2 has inputs 5 and 6 and is the one selected. Move input 8 to the top of the list. On the Clusters tab, the list names the wrong inputs, and the joystick moves an input that is not in the cluster and leaves one member behind, until a cluster button is pressed.
- **Check:** Ran in the app: moveInputChannel, then handleChannelCountChange, as the channel list editor does. Members were slots 5 and 6, the tab listed 4 and 5, and its position control moved slots 4 and 5.
- **Second reader:** Did what the channel list editor does: moveInputChannel, then the System Config tab's notifyChannelCountChanged and loadParametersToUI, then changed to the Clusters tab and waited. The members are slots 5 and 6, the tab lists 4 and 5, and a move of +1 m moved slots 4 and 5: a stranger moved and one member stayed behind. Changing tabs does not refresh it.
- **Fix:** Do in valueTreeChildOrderChanged what valueTreeChildAdded does.
- **Before fixing:** It is also put right by any later change of a cluster assignment or of tracking, by a channel added or removed, and by a snapshot recall or a load (refreshFromValueTree), not only by a cluster button. The fix is right.

#### gui-C11: When the first input of a cluster with a stored order leaves it, the Map leads the cluster with another input than the Clusters tab, the LFO and the store do

`Source/gui/MapTab.h:3627`, `Source/Parameters/WFSValueTreeState.cpp:8464`. Since: older.

- **Mechanism:** The stored order keeps an input that left. MapTab::getClusterReferenceInput looks at the first entry only and falls back to the lowest place; getFirstClusterMember goes on to the next entry that is still a member.
- **Trigger:** Cluster 1 in First Input mode with the order 4, 3, 2, 1. Take input 4 out. The Clusters tab shows input 3 as the first. On the Map, dragging input 3 moves only itself, dragging input 1 moves the whole cluster, and a pinch turns it around input 1.
- **Check:** Ran in the app: with the order '3,2,1,0' and slot 3 taken out, the Map leads with slot 0, the store with slot 2, the tab lists 2 1 0.
- **Second reader:** Order '3,2,1,0', slot 3 taken out: Map reference 0, getFirstClusterMember 2, the tab lists 2 1 0. Dragging slot 2 on the Map moved only slot 2.
- **Fix:** Call getFirstClusterMember in MapTab after the check for a tracked member.
- **Before fixing:** The same first-entry-only code is in OSCManager.cpp:4797-4806 (absolute cluster move over OSC or from a tablet) and :5120-5130 (pivot of scale and rotation, commented 'same logic as MapTab'), so tablets lead and turn the cluster with the wrong input too. Fix all three with getFirstClusterMember; it is the store's own function, used by the cluster LFO (ClustersTab.h:2016).

#### gui-C12: Two fingers on one Lightpad zone: when the first one lifts, the note of the second is cut and the second finger does nothing any more

`spatcore/controllers/lightpad/LightpadManager.h:433`, `spatcore/controllers/lightpad/LightpadManager.h:424`, `Source/Sampler/SamplerEngine.h:373`. Since: the cut note older, the dead finger beta76.

- **Mechanism:** Touches are kept per zone, not per finger. The first lift erases the zone's touch and sends the release, and a release ends whatever note sounds. Since beta76 a move of a zone without a touch is ignored (the guard for a finger still down after a load), so the second finger moves nothing until it is lifted and put down again. Before beta76 it carried on.
- **Trigger:** Play an unsplit pad with two fingers in turn so that they overlap, as in a trill or a roll. Each second note is cut after its release time. With the sampler off, the source stops following the second finger.
- **Check:** Ran LightpadManager's touch function in the app with recorded callbacks: start, start, move, first lifts: end; second goes on: nothing; second lifts: nothing. SamplerEngine in a test program: finger 1 down, finger 2 down, finger 1 up: not playing.
- **Second reader:** LightpadManager's handler with recorded callbacks: start, start, move; first lifts: end; second moves: nothing; second lifts: nothing. LightpadDevice passes the zone and drops touch.index. SamplerEngine starts the fade-out for any NoteOff. The guard came with spatcore dd81ebf (2026-12-27, in beta76); before it the state was made again by the second finger's next move.
- **Fix:** Pass the finger's index to handleZoneTouch, keep the touches per zone and finger, and end the note only when the last finger of the zone lifts.
- **Before fixing:** The two effects have different ages. The cut note, which is the one that is heard, is older. Only the dead second finger is from beta76. The engine is monophonic by design, so the older half is about whose release counts. In the fix, move the input by the latest finger only, or two fingers on one zone move it twice as fast; endTouches and assignZones have to end every finger of a zone.
- **Not verified:** With a real Lightpad. That the note was cut is older than beta76; that the second finger goes dead is new in beta76.

#### gui-C13: The Lightpad split stored in a show is not applied when the show is opened: the Setup window shows the pad as split, but it works as one zone

`Source/MainComponent.cpp:2413`, `Source/MainComponent.cpp:2422`, `Source/MainComponent.cpp:558`, `Source/MainComponent.cpp:21384`, `Source/gui/SystemConfigTab.h:3454`. Since: older.

- **Mechanism:** setPadSplit is called in two places only: in the constructor, before any show is open, and from the Setup window. handleConfigReloaded starts the pads and assigns the zones but does not apply the split. The Setup window reads the split from the show, so it shows the stored state. setSensitivity has the same gap: the constructor is its only caller.
- **Trigger:** Split a pad, save, then open the show again. The other three zones of the pad do not answer. Switching the split off and on in the Setup window repairs it.
- **Check:** Run in the copy of the app with the test: a show with pad 1 split and sensitivity 0.2 was saved and loaded. After the load the show says split = 1, and the pads work with split = 0; the sensitivity in the show is 0.2, in use 0.05.
- **Second reader:** Own copy of the app: pad 1 split and sensitivity 0.2 in the show, saved, loaded again. The show says split 1 and sensitivity 0.2, the pads work with split 0 and sensitivity 0.05. I then closed the app and opened the same show at launch: the same result.
- **Fix:** Move the restore block at MainComponent.cpp:2405-2424 into a function and call it also from handleConfigReloaded, before assignZones.
- **Before fixing:** The launch case is no longer open: the split is lost at every launch, not only when a show is opened later. So a stored split never takes effect by itself. The pads' sensitivity stays at its default whatever the show says.
- **Not verified:** No pad was connected. From reading, the show that the app opens by itself at launch takes the same path, so the split would be lost at each launch too; that was not run.

#### build-C1: The Windows installers neither bring nor check for the Visual C++ runtime, so on a computer without it the app does not start after a successful installation

`Installer/WFS-DIY-Installer.iss:53`, `Builds/VisualStudio2022/WFS-DIY_App.vcxproj:132`, `Plugin/Installer/WFS-DIY-Plugins.iss:49`, `README.md:138`. Since: older.

- **Mechanism:** The Release build uses the dynamic runtime (MultiThreadedDLL), and so do the GPU plugins (/MD), the head tracker, opencv_world4100.dll and the DAW plugins (CMake's default). The installers have no redistributable among their files, no [Run] step and no [Code] check. The README of the repository names it as required, but the user of the installer sees that only afterwards, as README.txt in the program folder; Plugin/README.md does not mention it. An older runtime is a second case: programs built with Visual Studio 2022 17.10 or later and then run with an msvcp140.dll from before that are known to crash at the first std::mutex lock, and the app is built with v145 and uses std::mutex (ReverbIRLoader, ReverbEngine, AudioParallelFor).
- **Trigger:** A fresh Windows 11 computer, a backup machine for example, on which nothing has installed the runtime yet. Windows says that MSVCP140.dll or VCRUNTIME140.dll was not found.
- **Check:** Reading only: both .iss files, the .vcxproj, the build scripts, the two READMEs and Documentation/Beta_Distribution_Checklist.md:27, where the question is still an open box.
- **Second reader:** Reading only. The Release configuration is MultiThreadedDLL (WFS-DIY_App.vcxproj:132) with toolset v145. build-gpu-plugins.ps1 forces /MD and explains that app and plugin must share one heap. tools/headtrack and Plugin use CMake's default, which is /MD. Neither .iss file has a redistributable, a [Run] section or a check in [Code]. Nothing in the tree defines _DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR, and std::mutex is used in the app, in spatcore and in the plugins, so the second case (an older msvcp140.dll) also has no guard.
- **Fix:** Have both installers include vc_redist.x64.exe and run it with /install /quiet /norestart when HKLM\\SOFTWARE\\Microsoft\\VisualStudio\\14.0\\VC\\Runtimes\\x64 is missing or older than the toolset. Or place the runtime DLLs beside the exe, as is done for CUDA.
- **Before fixing:** The requirement is documented: README.md:138 lists the redistributable as "Required", with a link that fits the toolset. What is missing is that the installer brings it or says so. Windows names the missing DLL when the app is started, so a user can find the way out. Documentation/Beta_Distribution_Checklist.md:27 is an open box from the first beta plan, not a decision.

  Of the two fixes only the first covers everything. DLLs placed beside the exe do not help the VST3s, which are loaded by the DAW. A static runtime is not possible for the app because of the shared heap with the GPU plugins. vc_redist.x64.exe is part of the Visual Studio installation on the build machine, so CI needs no extra download.
- **Note:** Read only: nothing was run on Windows.
- **Not verified:** Nothing was run on Windows. The crash with an older runtime is known behaviour of the Microsoft library, not observed with this app.

### Low

#### pair-C23: Typing the backup's address on a main that is already linked to it makes both computers send until an operator chooses

`Source/Network/Pair/PairManager.h:272`, `Source/Network/Pair/PairManager.h:283`, `Source/Network/Pair/PairManager.h:238`. Since: beta78.

- **Mechanism:** applySettings() calls start() when the peers or the port changed, and start() begins with stop(), which closes the connection and the listener. The backup sees the end and redials within 150 ms, but nothing listens, so it takes over. The main comes back as "alone" and not fresh. When they link again both are sending and at work: bothSending. The plan recommends giving the main its backup's address when the source filter is used, and only says that such a change breaks the link. The same change on the backup is harmless.
- **Trigger:** Main and backup linked, main leading. On the main, Network tab, Redundancy: enter the backup's address, or change the port on the main and then on the backup.
- **Check:** run by two readers.
- **Fix:** For a change of peers on a main, keep the connection and the listener if the connected peer is on the new list. Otherwise tell the other computer before closing that the link is being made again, so that it waits for the new connection (as `relinking` does), and keep the listener open when the port is unchanged.
- **Before fixing:** Lowered to Low. redundancy-plan.md:146 says a change of role, address or port breaks the link and that the computer does not come back fresh, so the break is documented; only the two mains that follow are not said. It happens when the pair's own settings are edited, is shown at once on both screens, and one press mends it. The call is at PairManager.h:282 (283 is the closing brace). There is a much smaller fix than keeping the connection: the backup's one redial after a break is refused at once because the main needs about 2 ms to listen again. Repeating that redial every 10 ms for the 150 ms it is allowed (redialMs) kept the seats in 5 of 5 runs. The price is a takeover about 150 ms after a main's process dies instead of at once. A change of port cannot be mended this way.
- **From the other finding on this (Source/Network/Pair/PairManager.h:274):** On a main, when only the list of addresses changed and the linked computer is allowed by the new list (or the list is now empty), give the link the new list, under a lock since its thread reads it, and leave the connection as it is. This also takes the break out of pair-C11.

#### pair-C24: A backup that took over because there was no main goes back to 'waiting' and stops sending to its targets when its Redundancy settings are changed

`Source/Network/Pair/PairManager.h:228`, `Source/Network/Pair/PairManager.h:238`, `Source/Network/Pair/PairManager.h:282`. Since: beta78.

- **Mechanism:** start() puts the seat back to atLaunch (role), which is 'waiting' for a backup. It keeps the earlier seat only `if (acted || everLinked)`. A backup that was told to take over with no main in sight and received no OSC control message has neither set, so applySettings() makes it hold again. The comment above the test says that a computer that carries the show must not step down when one of its settings changes. It has the same cause as pair-C2: Take over does not count as having acted.
- **Trigger:** 1. Backup running, no main: 'Backup - waiting'. 2. Press Take over: 'Backup - sending'. Work from the screen, no OSC controller. 3. On the Network tab, Redundancy, type another address for the main (for example that of a replacement computer) or another port.
- **Check:** run by one reader.
- **Fix:** Set `acted` when a Take over is done in command(), as for pair-C2. The test in start() then keeps the seat.

#### pair-C25: A message whose copy reaches the backup later than the main's record of it is acted on twice if a takeover falls in between

`Source/Network/Pair/PairGate.h:193`, `Source/Network/Pair/PairGate.h:112`. Since: beta78.

- **Mechanism:** A record that arrives before this computer's own copy is remembered in `early` for 300 ms, so that the copy is dropped when it comes. Gate::open() clears `early`, and an open gate does not look at it. A copy still on its way when the gate opens is acted on although the stream brought it already.
- **Trigger:** A controller whose datagram reaches the backup some 10 to 25 ms after the main (a tablet on Wi-Fi), stepping a value at the moment of a takeover or hand-over.
- **Check:** run by two readers.
- **Fix:** Do not clear `early` in open(). In receiveAt(), when the gate is open and `early` is not empty, drop a copy that matches an entry younger than earlyKeepMs.
- **Before fixing:** No correction to the mechanism or the lines. Fix tried on a copy: early is kept through open(), and an open gate looks at it only while an atomic flag says it is not empty. The second action is gone and the ordinary path takes no lock. One small price: a new, identical step sent within 300 ms after the takeover, whose earlier copy was lost on the way, is dropped once.

#### pair-C26: With the link on a cable of its own, steps and commands from a controller running on the main's own computer are acted on a second time at takeover (the last half second of them)

`Source/Network/Pair/PairManager.h:634`, `Source/Network/Pair/PairGate.h:301`. Since: beta78.

- **Mechanism:** The main sees such a controller as 127.0.0.1, and the follower replaces that with `link.getPeerAddress()`. When the link runs on its own cable, that is the cable's address, while the follower's own copy came from the main's address on the control network. The two never match, so the copies stay in the ring. At takeover everything from the last 500 ms goes by although it was already acted on through the stream. Absolute values are harmless; steps (inc/dec), movement starts and snapshot recalls happen twice. The plan expects this wiring ("The link may run on a cable of its own"), and the right address is already known from /pair/ports (status.peerHost).
- **Trigger:** Link on 10.9.0.x, controllers on 192.168.77.x. A controller on the main's computer sends /remoteInput/positionX 1 inc 0.01 twenty times a second to 127.0.0.1 and to the backup. Take over at the backup.
- **Check:** run by two readers.
- **Fix:** Give the gate the set of the leader's addresses (the link's peer address and the host said in /pair/ports) and treat them as one sender, as setLocalAddresses does for this computer. A record from a loopback address then matches a copy from any of them.
- **Before fixing:** Lowered to Low. It needs four things together: a cable for the link alone, a controller on the main's own computer that calls it 127.0.0.1, steps or commands in the last 500 ms, and a change of seat. The effect is at most half a second of steps, or one command repeated. pair-C25 has the same effect and is Low. The fix is right. status.peerHost belongs to the message thread and the record is read on the link's thread, so hand the address to the gate under its lock, as setLocalAddresses does.

#### pair-C27: Hand over is accepted when the other computer is known to act on nothing, and then nobody sends

`Source/Network/Pair/PairSeat.h:200`, `Source/Network/Pair/PairManager.h:297`. Since: beta78.

- **Mechanism:** onCommand refuses handOver only when there is no link. The beats come from the writer's thread, so a computer whose message thread is held up (opening a show, or hung) stays linked. The leader follows at once, without waiting for the other's /pair/lead. Until the other's message thread runs again, both hold: no control message is acted on and nothing goes to the targets. If it never runs again, nothing takes the show back but the operator, since the link is not lost.
- **Trigger:** The alarm says "The other computer is there but acts on nothing." Press Hand over, or send /wfs/pair/handOver.
- **Check:** run by two readers.
- **Fix:** Refuse handOver while peerStalledSaid is set or peerAgeMs is over about a second, with a refusal of its own. Or take the show back if no /pair/lead comes within a second or two.
- **Before fixing:** One thing makes it more likely than said: the status bar puts the alarm 'The other computer is there but acts on nothing.' beside a command button, and on the computer that leads that button is Hand over (PairText::commandFor, Source/gui/RedundancyPanel.h). The change log says alarms come 'with what mends it (Take over, Realign)'. So the one button offered beside this alarm is the wrong one. Hide it there as well as refusing the command. Processing goes on in both computers; only control and what is sent to the targets stop.

#### pair-C28: Two computers both set as Main both send and are never told; the "same role" alarm cannot appear between two real apps

`Source/Network/Pair/PairManager.h:760`, `Source/Network/Pair/PairLink.h:255`. Since: beta78.

- **Mechanism:** Alarm::sameRole needs a hello from a peer of the same role. A main only listens and a backup only dials, so two mains never connect to each other, and neither do two backups. The alarm and its text in 17 languages can only be reached by the mock in pair_check.py. Two mains each show "Main - alone" with no alarm. Two backups both wait, which is at least shown.
- **Trigger:** Set both computers to Main, each with the other's address in the Redundancy section.
- **Check:** run by two readers.
- **Fix:** A main that has its backup's address could dial that address now and then while it is alone, only to say hello and read the other's role.
- **Before fixing:** The proposed fix (a main that dials the address it was given now and then) needs pair-C12 mended first. If the other main is linked to its real backup, such a dial waits in its accept queue and is one of the dead connections that keep the backup out after a break.

#### pair-C29: A main that cannot open its link port says so only in the session log; the screen shows an ordinary "Main - alone"

`Source/Network/Pair/PairLink.h:350`. Since: beta78.

- **Mechanism:** acceptOne() logs "cannot listen on TCP port N, still trying" once and tries again every second. Nothing reaches Pair::Status, so there is no alarm on the screen, on the tablets or under /wfs/pair/alarm. The backup waits for ever. The other ports of the app go through OSCManager::portUnavailable, which does tell the operator.
- **Trigger:** Another program holds TCP 8002 (or the port chosen) on the main.
- **Check:** run by two readers.
- **Fix:** Add an Alarm kind for it, set and cleared from the link through onConnection or an atomic.

#### pair-C30: A field in which the caret was left is reported to the other computer as held for as long as its value is moved from outside, so it cannot be pressed there

`Source/gui/PressLayer.h:767`, `Source/gui/PressLayer.h:231`, `Source/gui/TypedTextField.h:87`. Since: beta78.

- **Mechanism:** heldForTheOtherSeat() reports a field as held for eight seconds after its last change. refresh() finds the change by comparing the text of the focused TextEditor with the text it saw last. It cannot tell typing from an update: EditTracker::show() writes the stored value into a focused field that nobody has typed in. Every OSC, tracker or fade step therefore renews the eight seconds. The comment above says the opposite is wanted: 'not for as long as the caret is left in it'.
- **Trigger:** Two linked processors. The operator of one clicks into Position X of an input and leaves the caret there. A cue fade, a tracker or a controller then moves that input. On the other computer, showing the same input, the field is boxed in amber and takes no press until eight seconds after the movement ends.
- **Check:** run by two readers.
- **Fix:** Count a field as typed in only when the operator changed it: listen for textEditorTextChanged (the loads use setText(..., false), which does not notify), or for key presses, instead of comparing texts.
- **Before fixing:** Lowered to Low. Only the fields filled through EditTracker::show are concerned: the three position fields, the three offset fields and the name of an input (InputsTab.h:5574, 5636-5638, 7086-7100, 7727-7729). While the field is blocked, something else is writing that same value, so a number typed there would be overwritten at once. The amber box says why it is blocked, the joystick and the Map stay free, and the block ends 8 s after the movement. A tracker with the caret left in an offset field keeps it for as long as the tracker runs.
  Place: EditTracker::show is Source/gui/TypedTextField.h:80-84, not 87. The proposed fix works: every load uses setText (..., false), which does not notify.

#### pair-C31: Turning the wheel over the joystick or the Z slider of the Inputs tab boxes the position fields although nothing moves

`Source/gui/InputsTab.h:549`, `Source/gui/PressLayer.h:564`. Since: beta78.

- **Mechanism:** For a wheel turn the layer asks the parents with fingers = 0. InputsTab::addControlsChangedBy() ignores that number and names the fields a drag would move. The wheel does not move the joystick or this slider.
- **Trigger:** Inputs tab, pointer over the X/Y joystick or the Z slider, turn the wheel.
- **Check:** run by two readers.
- **Fix:** In InputsTab::addControlsChangedBy return when fingers is 0.
- **Before fixing:** The hold at the other computer, given as read only, does happen: both frames were sent. PressLinks.h defines fingers = 0 as the wheel, so returning at 0 in InputsTab::addControlsChangedBy is the intended use and has no side effect.

#### pair-C32: The operator at the second seat is never told that a QLab export ended, done or failed, when it takes more than 30 seconds, which is about 160 cues

`Source/MainComponent.cpp:17890`, `Source/MainComponent.cpp:3426`. Since: beta78.

- **Mechanism:** pairExportForTheOther sets `pairExportRelayUntilMs` to now + 30000, "for as long as a large snapshot takes to be written into QLab". Nothing renews it. One cue takes about 180 ms (four messages, the uniqueID query and the move, 30 ms after each), so 30 s is about 160 cues. The change log says the computer that sends "says back what came of it".
- **Trigger:** At the backup's screen, write a snapshot of more than about 160 values into QLab: with 8 inputs, ten scope items are half of that and twenty are the limit. The full scope of a show is hundreds of cues.
- **Check:** run by two readers.
- **Fix:** Tie the relay to the export instead of a fixed time: remember that the running export was asked by the other computer and send its completion or failure back whenever it comes.
- **Before fixing:** Severity lowered to Low: the cues are written and only the closing message is missing at the second seat. The failure that is reported at all (no answer to the group) comes about 2 s after the start, so it is inside the 30 s, unless the export waited behind another one or a second QLab row fails after a long first one. The same timer also passes on unrelated messages of the main's operator during those 30 s ('Snapshot 'S' stored.' was seen); tying the relay to the export mends both.

#### pair-C33: What Go.dot answers to a small cue asked at the second seat is on that screen for about 50 ms, then replaced by "WFS-DIY is declared in Go.dot"

`Source/MainComponent.cpp:17890`, `Source/MainComponent.cpp:3423`, `Source/MainComponent.cpp:2968`. Since: beta78.

- **Mechanism:** For 30 s every temporary message of the leader's status bar is relayed, whatever it is about. The snapshot's file that came just before makes the leader refresh its lists and declare itself to Go.dot again (about 150 ms later), and that answer is shown and relayed after the cue's result. A refusal ("locked", for example) would be lost the same way.
- **Trigger:** At the backup's screen, store a snapshot of a few values with Write to Go.dot.
- **Check:** run by two readers.
- **Fix:** Relay only what the export itself says (started, done, refused), and not the declare's answers while an export's result is on show.
- **Before fixing:** Only when the export follows the snapshot's file within about 150 ms, which is what the store button with Write to Go.dot does. The second half is older and not of the pair: for a store and export at the main's own screen the result was at +0.004 s and was replaced by 'Go.dot read ... parameters' at +0.37 s. With a Go.dot that reads the tree after each declare, a lone computer loses the result line too. The fix should therefore keep any answer about a declare off the status line while an export's result is on show, on the main as well, not only in the relay.

#### pair-C34: A backup that starts tells its main wrong ports until its show is open (no OSCQuery, and the default UDP port), and the main passes them to Go.dot at once

`Source/MainComponent.cpp:17180`, `Source/Network/Pair/PairManager.h:790`, `Source/Network/Pair/PairManager.h:831`, `Source/Network/OSCManager.cpp:7784`. Since: beta78.

- **Mechanism:** /pair/ports goes out as soon as the link is up. Before the show's network settings are read, the UDP port is the default 8000 and OSCQuery is not running (port 0). The main takes the values, showPairStatus calls setPairForGoDot, and that sends /godot/cmd/mount/pair on every change. By the plan Go.dot writes the other host into its show when it differs, so each start of the backup is two edits of a show that was right already (or two refusals when it is locked), and a wrong port in between. With a show on a slow disk that lasts for as long as the show takes to open.
- **Trigger:** Main leading, Go.dot connected. Restart the backup.
- **Check:** run by two readers.
- **Fix:** Do not send /pair/ports before the launch's show is open or known to be absent, or have the receiver leave a query port of 0 aside for a few seconds when it already knew another.
- **Before fixing:** The trigger is narrower than 'restart the backup'. With the show named at launch and its folder there, the show is opened in the same turn of the message loop as the link comes up and nothing wrong was told in 4 of 4 runs; the first reader saw one 50 ms slip (query port 0) with a stand-in main. It is certain when the backup is up before its show is: a folder that mounts late, a backup started without a show, or a show opened by hand. 'With a show on a slow disk that lasts for as long as the show takes to open' is not right: the opening holds the message thread, which is also the one that sends /pair/ports.

#### network-C8: A TCP target that accepts and closes at once is still tried many times a second while the app has much to send (the network-B10 fix does not hold)

`Source/Network/OSCConnection.cpp:508`, `Source/Network/OSCConnection.cpp:309`. Since: gap, beta76.

- **Mechanism:** This settles the lead: it is the app, not the container. The retry time does grow, but `wait (juce::jmax (500, retryMs))` is a wait on the thread's event, and queueForTCP() calls notify(). A message queued during the short time the connection was up leaves the event signalled, so the next wait returns at once and the target is dialled again. In a burst of messages this repeats.
- **Trigger:** A TCP target that takes the connection and closes it, while many values change (the whole rig being moved).
- **Check:** run by two readers.
- **Fix:** Wait in a loop until the time is up, the generation has changed or the thread must exit (tried).
- **Before fixing:** The growth of the waiting time does hold: with steady single messages, even one every 50 us, there were 6 tries in 16 s with growing gaps, and between two groups of tries the full 15 s passes. It fails only for messages sent in bursts. There the average is about two tries a second, which is what network-B10 reported. The code is the same in beta76 (b1b5e3b), so 'since beta76' is right. A wait in a loop until the time is up, the generation has changed or the thread must exit is the right fix; setWanted() and quitting both still wake it.

#### network-C9: A tablet whose app was restarted hears no more changes of input 1, which it shows, but those of the input it had selected before

`Source/Network/OSCManager.cpp:2584`, `Source/Network/OSCManager.cpp:6197`, `Source/Network/OSCManager.cpp:391`, `Source/Network/OSCManager.h:1532`. Since: older.

- **Mechanism:** selectedChannel is set to 1 only when the target gets another address. The header says "A tablet starts on 1, and says so only when somebody picks another one", and the handler of /remote/disconnect names the app's restart as its case, but neither it nor onRemoteConnected() touches the selection.
- **Trigger:** Select input 5 on the tablet, close and start WFS Control (or the tablet restarts). It shows input 1. The dump at the connection is right; levels and other parameters of input 1 changed later at the desk, over OSC or by a cue are not shown until somebody picks another input and comes back.
- **Check:** run by two readers.
- **Fix:** The app cannot tell a restarted tablet from one that only lost its connection, and since the two processors a tablet also sends /remote/disconnect while it stays on its input. Best is that the tablet says its input after every handshake, as it already restates its pin with /remote/vis/request. Until then, after a handshake send it the changes of input 1 as well as those of the last one selected, until it selects one.
- **Before fixing:** The dump at the connection is not quite right either. It ends with the detail of the last selected input, so coordinateMode, constraintDistance, constraintDistanceMin and constraintDistanceMax come for input 5 and not for input 1 (83 addresses against 79). Low: positions, names, rotation, clusters, stereo image and colours of every input still arrive. What is stale are the other parameters of input 1, only while the tablet stays on input 1 after a restart and somebody else changes them, and picking any input puts it right. That WFS Control starts on input 1 and does not say so rests on the comments at OSCManager.h:1531 and in the dump code; it is another repository. The simple remedy, sending the changes and the detail of input 1 as well until the tablet selects one, is safe: the dump already gives a tablet the values of every input.

#### network-C10: Many OSC messages that cannot be acted on are still dropped without a word in the log: a channel that does not exist, a channel number sent as text, incomplete cluster messages, 64-bit numbers

`Source/Network/OSCManager.cpp:3640`, `Source/Network/OSCManager.cpp:3830`, `Source/Network/OSCMessageRouter.cpp:1413`, `Source/Network/OSCManager.cpp:2431`, `Source/Network/OSCManager.cpp:4707`, `Source/Network/OSCMessageRouter.cpp:1243`, `Source/Network/OSCManager.cpp:3492`. Since: older.

- **Mechanism:** (1) An input, output or reverb number that no channel has gives a slot of -1 and the message ends there; only the effects and the AutomOtion verbs say so. With permanent output numbers a cue for a deleted output is now such a message. (2) A value may be text ("QLab custom messages may type every argument as a string"), but the channel is read with extractInt(), which gives 0 for text, so a message with both as text does nothing. The polar addresses do read it. (3) A type tag the parser does not know (d, h, N, [ ) ends in a DBG line, and in a bundle it takes the other messages with it. (4) /cluster/move, positionXY, scale, rotation and scaleRotation with a missing argument or a cluster outside 1 to 10, everything under /arrayAdjust/ and /adm/obj/, /wfs/reverb/ without a value or a band, /wfs/config/ without a value, samplerSet and mutes for a set or output that is not there: only a counter goes up. (5) A fade time on a polar address is ignored without the line other addresses get. (6) A blob as the value counts as 0, so a level goes to 0 dB.
- **Trigger:** A QLab cue whose arguments are all quoted; a cue for an output that was deleted; a patch in Max or a script that sends doubles.
- **Check:** run by two readers.
- **Fix:** Read the channel with extractFloatLenient and refuse what is not a whole number. Call logRefusalToSession where the slot is -1, in the cluster, array and ADM handlers, in parseReverbMessage and parseConfigMessage, and in the catch of dispatchIngestedItem with the address. Take d and h as numbers. Refuse a value that is neither a number nor text.
- **Before fixing:** Three details. (a) /wfs/input/samplerSet for a set that is not there is not dropped: 9 and 16 were stored and published on an input with two sets, and by the code the engine then plays the last set there is (clampSamplerSetIndex, MainComponent.cpp:19357). A cue for a deleted set therefore selects another one. (b) "Fade time ignored" for other addresses goes to the Network log only, not to the session log; so does the refusal of a mute for an output that is not there. (c) A value sent as text with the channel as a number works. Severity rests on QLab sending unquoted numbers as numbers. The app's own comments say the opposite (OSCMessageRouter.cpp:1231, 1746, 2260); if they were right, no exported input cue would work, so check it once with a real QLab and correct the comments. Trap in the fix: a controller that sends to all 64 inputs of a show with 16 would write up to five lines a second into the session log for the whole evening. Say an unknown channel once per address and number.
- **From the other finding on this (Source/Network/OSCManager.cpp:3830):** Not quite without a word: handleIncomingMessage passes every message to logReceivedWithDetails, so the Network log should list it as received, looking like one that was accepted (read, window not opened). What is missing is the refusal. The silent branch itself is older; beta77 only makes missing output numbers an ordinary case. The mute form /wfs/input/mutes with a missing output is refused in the network log only, not in the session log; use the same treatment there, and for inputs and reverbs.

#### network-C11: When QLab does not answer, a snapshot load cue ends without a message, and a sampler set or LFO preset cue is said to be created

`Source/MainComponent.cpp:720`, `Source/MainComponent.cpp:757`, `Source/Network/OSCManager.cpp:7563`. Since: gap, beta76.

- **Mechanism:** oscManager->onQLabExportFailed is only set inside the snapshot export callback. sendToQLab calls it instead of the completion callback when a target fails, so before the first snapshot export a failed load cue has nobody to call: no success, no failure. A sampler set or a cluster LFO preset cue has no group and asks QLab nothing, so with QLab closed it always reads "QLab cue created". Since beta78 the second seat gets the same silence or the same wrong success.
- **Trigger:** QLab closed or unreachable. Write a load cue as the first export of the session, or a sampler set cue.
- **Check:** run by two readers.
- **Fix:** Set onQLabExportFailed once, where the other OSCManager callbacks are set. For a cue without a group, ask for the uniqueID once after it is made and count it as failed with no answer.
- **Before fixing:** Since is beta76, not older. onQLabExportFailed does not exist at 8569f78 and is there at b1b5e3b: it is the fix of network-B3 (audit 20261227). Before it a failed load cue was reported as created; since it nothing is said. So a listed fix, and the beta76 change log line 'A QLab that does not answer is reported, instead of "export complete"', hold only after a snapshot export in the same session, and never for sampler set and LFO preset cues.
- **From the other finding on this (Source/MainComponent.cpp:720):** The load cue was read by both of us, not run: buildSnapshotLoadCue has a group, so 0 comes back, and with onQLabExportFailed empty neither message is shown; the Network log has "failed to get group cue uniqueID". The "created" message for sampler and LFO cues is older than beta76. New in beta76 is the promise, and that a load cue to an absent QLab now says nothing where it used to say "created".

#### network-C12: Quitting while an export to two QLabs is looking up the name of one on a DNS server that does not answer ends in an abort

`Source/Network/OSCManager.cpp:7584`, `Source/Network/OSCManager.cpp:319`. Since: beta76.

- **Mechanism:** With more than one QLab target, exportToQLab() calls HostLookup::addressesOf() on the export pool's own thread. The destructor waits 5 s for the job, then the pool kills the thread, and on Linux that aborts the app. The connections avoid this with a lookup on a thread that is left behind (OSCConnection::lookUp), and the change log says that quitting during a lookup no longer ends in a crash.
- **Trigger:** Two QLab targets, one by name, a DNS server that does not answer, a snapshot export, then quit within the time of the lookup.
- **Check:** run by two readers.
- **Fix:** Take the addresses the target's own connection has found already (a getter next to isAddressOf), or run the lookup as OSCConnection::lookUp does and give up when the job is to end.
- **Before fixing:** It needs a lookup longer than about 10 s, so on a computer with one name server and default settings it is a slow quit and not an abort. The settings file is complete and marked as a clean shutdown, so nothing is lost and the next start asks nothing. The first fix (the addresses the connection has found) is the better one; when it has none yet, count the target as failed at once.

#### plugin-C2: The DAW Master stays at "Handshaking" and never moves to the backup when the main stops answering between the first reply and the opening of the WebSocket

`Plugin/Source/Master/MasterProcessor.cpp:538`, `ThirdParty/juce_simpleweb/SimpleWebSocketClient.h:31`. Since: beta78.

- **Mechanism:** PairWatcher does nothing while the connection is Connecting or Handshaking (`continue`). The WebSocket client is started with a request time-out of 1000 seconds, so with a main that is gone without closing the connection the state stays Handshaking for up to 16 minutes, whatever the backup says. Moves still go to both.
- **Trigger:** The main's computer loses power or its cable within the few milliseconds of the WebSocket's opening: at Connect, or when the watcher makes a lost connection again.
- **Check:** run by two readers.
- **Fix:** Give the watcher a limit: a handshake older than about 5 s counts as a lost connection. Or start the socket with a time-out of a few seconds.
- **Before fixing:** The 16 minutes are the upper limit, for a main that disappears after its system has acknowledged the upgrade request. If the request itself is not acknowledged, the system's own TCP limit ends it earlier, and the watcher then moves on (by reading, not run). The window is a few milliseconds of a connection being made.

#### audio-C24: The rule "one device block later after the third late block" does not cover a GPU reverb: a GPU that keeps answering late leaves a hole each time, for as long as the show lasts, and the change log does not say so

`spatcore/reverb/ReverbEngine.h:1499`, `spatcore/gpu/GpuAsyncPipeline.h:56`, `Documentation/change_log.md:53`. Since: beta77.

- **Mechanism:** noteLateBlock() counts holes in the engine's own output rings. A late GPU block leaves silence one level below, in GpuAsyncPipelineT::popOutput(). The engine then writes a whole block of silence in time, so nothing is counted, getExtraDelayMs() stays 0 and the depth of the pipeline stays at 20 ms.
- **Trigger:** FDN, SDN or IR on a GPU whose answer is now and then later than the pipeline holds (21 ms at 512 samples and 48 kHz), for example a GPU shared with the display or with the speaker algorithm.
- **Check:** run by two readers.
- **Fix:** Either count the pipeline's underruns in the same way and let it keep one block of what arrives late (in popOutput(), as pullNodeOutput() does with `kept`), or say in the change log that the rule is for reverbs on the CPU.
- **Before fixing:**

  - The place in the pipeline is popOutput(), GpuAsyncPipeline.h:186 (`lateSamples += numSamples;` at :199, the skip at :205); :56 is depthFor().
  - The log does show it in another way: "Reverb GPU pump: ... underruns +N", once a second (MainComponent.cpp:23887). The status bar's dropout message does not appear, because the engine counts no dropout.
  - Side effect of the first proposed fix: the same pipeline template carries the speaker algorithms, whose backend subtracts the fixed depth from the delays. A block kept there would make the direct sound late. The rule must be switched on for the reverb pipelines only, and getLatencyMs() should then include the kept block.

#### audio-C25: With the CPU convolution reverb, a Trim at or past the end of the IR file is ignored when it is set, and leaves the reverb silent, without a word in the log, the next time the show is opened

`spatcore/reverb/ReverbIRAlgorithm.h:200`, `spatcore/reverb/ReverbIRAlgorithmGPU.h:228`, `Source/gui/ReverbTab.h:1704`. Since: older.

- **Mechanism:** applyIRToConvolvers() returns when nothing is left after the trim (`if (numToUse <= 0) return;`). A running reverb keeps the IR it had, with the old trim. A reverb that is built anew has only the silent IR it starts with. The GPU version plays the last sample instead (`jlimit (0, totalSamples - 1, ...)`), so CPU and GPU differ too.
- **Trigger:** The Trim slider at its right end (it goes to exactly the length of the file), or a trim sent over OSC, by an assistant, or stored in the show that is longer than the file: the parameter allows 30 s for any file. Also an IR file replaced on disk by a shorter one.
- **Check:** run by two readers.
- **Fix:** Limit the start to the last sample as the GPU version does, or load the silent IR in both cases. Log it when the trim leaves nothing.
- **Before fixing:**

  - The line in the GPU version is :230, not :228.
  - The slider's right end does not always leave nothing. Over 200,000 random file lengths, float rounding left nothing in 79 % and one single sample in 21 %.
  - With one sample left, the CPU reverb plays the dry input. The sample is normalised to a gain of 0.125, so the reverb gives back what goes in at -18 dB, about as loud as the real reverb: at 999.985 ms the output was 0.0361, which is 0.289 x 0.125.
  - For that reason the first fix proposed, limiting the start to the last sample as the GPU version does, would be worse than silence, and it is what audio-R1 was about. By reading, the GPU version does the same when its last sample is above about -80 dB. Better: leave at least the shortest IR length of the parameter (reverbIRlengthMin, 0.1 s) or load the silent IR, the same in both versions, and write a line in the log. The slider and the typed value should stop at the file's length less that minimum.

#### audio-C26: With floor reflections on and the CPU algorithms, the reflection of a source that is moved once after standing still can glide to its new delay for as long as the source had stood still

`Source/MainComponent.cpp:21313`, `spatcore/wfs/InputBufferProcessor.h:130`, `spatcore/wfs/OutputBufferProcessor.h:147`, `spatcore/dsp/DelayTargetSmoother.h:169`. Since: older.

- **Mechanism:** The fix of audio-N3 gave a longest ramp to the smoothers whose targets come unsmoothed, and left the speaker workers without one because `their targets arrive as a dense series already`. That holds for the direct delay, which the callback smooths. It does not hold for the extra delay of the reflection: publishCalculatedMatrix() copies it as it is (`frDelayTimesMs[dstIdx] = calcFRDelays[srcIdx];`). The workers add it to the direct delay and give the sum to smootherFR. When the direct delay does not change, the smoother sees one single step, and its ramp lasts as long as the time since the last change: `newDuration = max (elapsedSinceLast, windowSamples_)`. When the direct delay changes too, the dense series that follows corrects it within a block.
- **Trigger:** Floor reflection on (it is off by default). The source is moved once, by a cue, a snapshot, OSC or a typed value, so that the direct delay to a speaker stays the same and the reflection's delay changes by less than 30 ms. Two ordinary cases: a height factor of 0 and a change of Z; or Minimal Latency, where the nearest speaker always has a direct delay of 0. A move with a slider or a finger sends many values and does not show it.
- **Check:** run by one reader.
- **Fix:** Give the reflection's smoothers the longest ramp the other unsmoothed callers have: `smootherFR.prepare (windowSamples, DelayTargetSmoother::longestRamp (sampleRate))` in both CPU workers. Tried on a copy of the Input Buffer worker: the reflection is in place at the first click after the step. Smoothing frDelayTimesMs in the callback instead would bring back the slide at the engage of the reflection that the worker's reset avoids.

#### audio-C27: At the first Start, and after every device restart or change of channel count, a muted effect channel is heard for about 45 ms, and the others play without their effects

`Source/MainComponent.cpp:22609`, `Source/MainComponent.cpp:24700`, `Source/DSP/EffectsHost.h:222`. Since: older.

- **Mechanism:** setupSharedInputFeed() prepares the effects engine, gives it the real send levels and starts its thread. The channels' own parameters are only published by the next 50 Hz tick. Until then the chains run on the defaults: not muted, every module bypassed. The input passes through at unity gain, and the mute then fades in.
- **Trigger:** A show with an effect channel that is muted, or whose chain changes the level or is fully wet, and sound on the inputs when processing starts.
- **Check:** run by two readers.
- **Fix:** Call effectsHost->publishDirty() between prepare() and startRealtimeThread(). The first set of parameters a chain sees is then the real one, and its modules take it without a glide.
- **Before fixing:** The proposed fix is not enough, and its reason is wrong. With the parameters published before the first batch, a muted channel is still heard for 37 to 53 ms, with a peak of 0.37 for an input of 0.50: EffectChain::prepare() sets the mute, bypass and order envelopes to 1, and the first applyParams() only gives them a target, so they fade. In addition, EffectChain::process() must call reset() after applyParams() when it was not primed yet (EffectChain.h:138). reset() puts the envelopes and the order in place at once. With both changes the output is exact silence from the first sample (tried in a copy).

#### audio-C28: After the audio device is reopened, its dropouts are missing from the session log until there are more of them than before

`Source/MainComponent.cpp:23105`, `Source/MainComponent.h:916`. Since: older.

- **Mechanism:** getNextAudioBlock() logs a dropout when getXRunCount() is higher than lastXRunCount. The JUCE devices set their count back to 0 when they open; lastXRunCount is never set back.
- **Trigger:** A session with some dropouts, then a change of buffer size to cure them: the log then looks clean although dropouts go on.
- **Check:** run by one reader.
- **Fix:** Set lastXRunCount to 0 in prepareToPlay().
- **Before fixing:** Do not set lastXRunCount to 0 in prepareToPlay(), but to the device's getXRunCount() at that moment. JACK also calls prepareToPlay() when a port is connected or disconnected, without a new open() and so without a reset of the count: with 0, all the old dropouts would be logged once more.

#### audio-C29: A SOFA file whose lowest measurement is empty or NaN makes the headphone output NaN, and the SOFA mode stays broken after a good set is chosen again

`ThirdParty/libmysofa/src/hrtf/loudness.c:51`, `spatcore/binaural/SofaLoader.h:154`, `spatcore/binaural/SofaHrtfRenderer.h:327`. Since: older.

- **Mechanism:** The set is scaled by sqrtf(2 / loudness of the frontal filter). With an all-zero frontal filter that is infinity, and zero times infinity gives NaN in the filters. The loader does not check that the result is finite. The renderer's air shelf filter keeps the NaN in its state, and swapping the set does not clear that state.
- **Trigger:** Choose a file whose frontal measurement is all zero or holds a NaN. Then choose the built-in set again: still no usable sound in SOFA mode. Switching binaural off and on repairs it.
- **Check:** run by two readers.
- **Fix:** In SofaLoader refuse a set whose filters or delays are not finite. When a new set is adopted, reset the renderer's filter states, or reset the air shelf when its output is not finite.
- **Before fixing:** The measurement that matters is not the frontal one. loudness.c:38 takes the smallest azimuth + elevation, which in a set with low elevations is the lowest one (azimuth 0, elevation -90 in the built-in set). With the true frontal measurement set to zero, the output was normal. I lowered it to Low: the trigger is a damaged or padded file, only the headphones are affected, and off and on repairs it. If the filter states are reset, clear the delay lines too, because they still hold NaN and would poison the shelf filter again. With the loader refusing sets that are not finite (tried, works), no reset is needed.

#### audio-C30: If a Lightpad's split is switched while a finger is on the pad, the input keeps moving after the finger is lifted and does not stop

`spatcore/controllers/lightpad/LightpadManager.h:81`, `spatcore/controllers/lightpad/LightpadManager.h:424`, `spatcore/controllers/lightpad/LightpadDevice.h:115`. Since: older.

- **Mechanism:** The zone of a touch is worked out from the current split. The finger went down in one zone and is lifted in another, so the end does not match the running touch, and the 50 Hz timer goes on moving the input. setPadSplit does not end the touches of the pad, as assignZones does.
- **Trigger:** In the Setup window, switch Split for a pad while somebody holds a finger on it off centre.
- **Check:** run by two readers.
- **Fix:** In setPadSplit, when the value changes, call endTouches for that pad's zones before the devices are switched.
- **Before fixing:** "A new touch did not stop it" depends on the place. After switching the split on, a tap in the top left quarter stops it; a tap elsewhere does not. After switching it off, no tap stops it, only turning the split on again and touching that quarter, or switching the controller off. A finger in the top left quarter is not affected. I lowered it to Low because it needs the Setup window operated while a finger is held on that pad, off centre. The fix works as described: end that pad's touches before the devices are switched.

#### audio-C31: A SOFA file with odd distances or an odd sampling rate can load for ever, and no other SOFA file can be loaded until the app is restarted

`ThirdParty/libmysofa/src/hrtf/neighbors.c:121`, `ThirdParty/libmysofa/src/hrtf/neighbors.c:135`, `Source/MainComponent.cpp:26362`, `Source/MainComponent.cpp:26368`. Since: older.

- **Mechanism:** The neighbour search walks through the distance in steps of 0.01 up to the largest one in the file. With a very large distance the float no longer grows and the loop does not end. sofaLoadInProgress then stays set, and every later choice is ignored without a message.
- **Trigger:** Choose a file with two distances, one of them wrong by a large factor (1.5 and 1,000,000 in the test). A file with 1,000 and 2,000 (millimetres in place of metres) and 720 measurements took 26 s to load; the same in metres took 0.1 s.
- **Check:** run by two readers.
- **Fix:** Refuse distances outside about 0.01 to 100 m and rates outside 8,000 to 384,000 Hz, or set all distances to 1 before the search, since the renderer uses only the direction.
- **Before fixing:** The fix has to be inside libmysofa (for example in mysofa_check) or on the result of mysofa_load, because the search runs inside mysofa_open. Do not set all distances to 1 as an alternative: in a set with two distances per direction it makes doubles, and the interpolation then mixes near and far measurements.

#### audio-C32: A SOFA file that cannot be used is accepted without a message: the menu shows the new file while the headphones play the previous set

`Source/MainComponent.cpp:26388`, `Source/MainComponent.cpp:26391`, `spatcore/binaural/SofaLoader.h:78`, `spatcore/binaural/SofaHrtfRenderer.h:350`, `spatcore/binaural/SofaHrtfRenderer.h:377`. Since: older.

- **Mechanism:** A failed load is written to the log only. The loader also accepts filters of up to 8,192 taps, but the renderer uses the first 4,096 and does not say so.
- **Trigger:** Import a file of another kind (another convention, one ear, a truncated copy) and listen.
- **Check:** run by one reader.
- **Fix:** Show the loader's status text in System Config, or in the status bar, when a load fails or a set is shortened.
- **Before fixing:** The first audit already asked for the load failure to be shown in the binaural section, as part of the fix of build-N1 (audit 2026-12-25, line 916). That part was not done. The menu itself was read, not looked at. The 4,096-tap limit is also reached by a 4,096-tap file at 48 kHz on a 96 kHz device, because the resampler doubles its length.

#### audio-C33: A finger that stays on the Lightpad while a show is opened moves the new show's input, when the zone belongs to the same place in both shows

`spatcore/controllers/lightpad/LightpadManager.h:141`, `spatcore/controllers/lightpad/LightpadManager.h:422`, `Source/MainComponent.cpp:21467`. Since: gap, beta76.

- **Mechanism:** assignZones returns at once when the new zone list equals the old one, and the list holds places, not shows. The running touch is not ended, so the input at that place in the new show goes on moving. The change log says that such a finger moves nothing until it is put down again.
- **Trigger:** Hold a finger off centre on a pad while a show is opened that gives the pad's zones to the same places as the show before.
- **Check:** run by two readers.
- **Fix:** End all touches when a show is loaded, before assignZones, whether the list has changed or not.
- **Before fixing:** The early return in assignZones is older than the last audit; what beta76 brought is the promise in the change log (change_log.md:151) that it does not keep. The fix must not go into handleConfigReloaded as it is. That function also runs for every snapshot recall and for changes from the other computer of a pair, so a cue would cut a pad that is being held and its sample. End the touches only where another show is opened.

#### audio-C34: When a touched Lightpad zone is given to another input, the finger moves that input too, and the sampler note of the first input is not ended

`spatcore/controllers/lightpad/LightpadManager.h:118`, `spatcore/controllers/lightpad/LightpadManager.h:155`. Since: older.

- **Mechanism:** assignZoneToInput and unassignZone change the list without ending the running touch, as assignZones does. The end of the touch then goes to the new input.
- **Trigger:** On the Sampler tab, or through the assistant, choose the zone for another input while a finger is on it.
- **Check:** run by two readers.
- **Fix:** End the touch of the zone, and of the input's former zone, before the list is changed.
- **Before fixing:** Choosing 'none' for the zone (assignZoneToInput with -1) leaves the first input's note on as well (reading): the zone has no input any more when the finger is lifted. The proposed fix covers it.

#### audio-C35: A pad struck while the previous cell still sounds cuts it at once, without its out time, which gives a click

`Source/Sampler/SamplerEngine.h:391`. Since: older.

- **Mechanism:** triggerCell replaces the buffer and sets the envelope to full from one sample to the next. The out time is used only by a release.
- **Trigger:** A set of sustained sounds played legato.
- **Check:** run by two readers.
- **Fix:** Let the old note run out over a few milliseconds next to the new one (a second read position and envelope), or fade it before the new one starts.
- **Before fixing:** The size of the step depends on where the two waveforms meet. A fade-in on the new cell does not help, since the old one is still cut. That a new pad ends the old note is by design (monophonic); only the hard edge is the defect.

#### audio-C36: A Random LFO switched on for the first time does not move anything during its whole first period

`Source/DSP/LFOAxis.h:73`. Since: older.

- **Mechanism:** The two random targets start at 0 and the first new one is picked at the first wrap of the ramp.
- **Trigger:** Shape Random, period 30 s, LFO on: the source stands still for 30 s. With 120 s or a low rate it looks broken.
- **Check:** run by two readers.
- **Fix:** Pick a first target in restart(), or when the fade starts from 0.
- **Before fixing:** restart() is not reached when an axis of a running LFO is changed to Random, so take the second half of the proposed fix (when the fade starts from 0) as well.

#### audio-C37: Relative movements that stay add up without a limit and store positions far outside the 50 m the parameter allows

`Source/Automation/AutomOtionProcessor.h:1318`. Since: older.

- **Mechanism:** writePositionToValueTree writes with setProperty and skips the store's bounds and the input's constraints. The engine limits what is heard, so the source is heard at the edge while the stored position goes on.
- **Trigger:** An audio trigger with a relative destination of +5 m and Stay: after 30 hits the input is stored at x = 150 and its marker is far off the Map. It takes as many steps back before anything is heard to move.
- **Check:** run by two readers.
- **Fix:** Limit the target to the position's range in startMotion.
- **Before fixing:** None. After the fix a further trigger at the edge does not travel and is refused quietly, which the trigger code already handles (AutomOtionProcessor.h:1054-1062).

#### audio-C38: Switching an input's sampler on while AutomOtion moves it does not stop the movement: the input leaves the set's base position at once and ends at the movement's destination

`Source/Automation/AutomOtionProcessor.h:1080`. Since: older.

- **Mechanism:** startMotion refuses an input whose sampler is on. processInput checks only tracking during a movement, not the sampler.
- **Trigger:** Start a movement of 10 s, then switch the sampler on: the set's position is applied and overwritten 20 ms later.
- **Check:** run by two readers.
- **Fix:** Stop the movement when the sampler is on, as for tracking.
- **Before fixing:** The missing test belongs at AutomOtionProcessor.h:1078, next to the tracking one, with the same transportDepth guard.

#### audio-C39: The Sampler tab's Preview is silent for a set whose Level mapping is turned to '-'

`Source/MainComponent.cpp:850`, `Source/Sampler/SamplerData.h:118`. Since: older.

- **Mechanism:** The preview plays at full pressure, and the reversed mapping makes full pressure level 0.
- **Trigger:** Press the '+' next to Level to make it '-', then Preview: the cell lights up and nothing is heard.
- **Check:** run by two readers.
- **Fix:** Leave the pressure mappings out of a preview, or send the pressure that gives full level.
- **Before fixing:** The preview's pressure is set at MainComponent.cpp:849 and the reversal is at SamplerData.h:116 (118 is the closing brace).

#### audio-C40: An input whose Tracking button is on cannot be moved by AutomOtion even when tracking is switched off for the whole show, and the status bar says that tracking is active on it

`Source/Automation/AutomOtionProcessor.h:1331`, `Source/Automation/AutomOtionProcessor.h:388`, `Source/Automation/AutomOtionProcessor.h:1018`, `Source/Automation/AutomOtionProcessor.h:1078`. Since: older.

- **Mechanism:** isTrackingActive reads only the input's inputTrackingActive. Everywhere else (Map, Clusters tab, OSC, the arrow keys in MainComponent.cpp:25453-25458) tracking counts as active only when the global switch, the protocol and the input's button are all on, as Documentation/CLAUDE.md:2360-2363 says.
- **Trigger:** A show with tracked performers. The tracking system fails, or there is none at the rehearsal, and the operator switches tracking off on the Network tab. Every AutomOtion cue and every audio trigger of these inputs is refused until each input's own Tracking button is switched off. In a cluster start these members are left behind.
- **Check:** run by one reader.
- **Fix:** Use the same three conditions in isTrackingActive: read trackingEnabled and trackingProtocol from getTrackingState() as well.

#### audio-C41: While processing runs, about one press in ten on the Sampler tab's Preview puts the button back to 'Preview' at once although the cell plays, so it can no longer be stopped with it

`Source/gui/SamplerSubTab.h:656`, `Source/gui/SamplerSubTab.h:1353`. Since: older.

- **Mechanism:** The tab's 50 ms timer ends the preview state when nothing plays. If it fires between the press and the next audio block, the note is not playing yet, so previewingCellIndex goes to -1 and no note-off will be sent. The next press starts the cell again; only the one after that stops it.
- **Trigger:** Processing on, a long sample. Press Preview: the sample plays on the PA and the button says 'Preview'. Pressing it to stop the sample starts it again from the beginning. The larger the device buffer, the more often.
- **Check:** run by one reader.
- **Fix:** End the preview state only after the cell has been seen playing once, or after a short time-out, and send the note-off when giving up. The note-off is also needed for audio-C3.

#### state-C9: After the output count was lowered on a rearranged list, one click on a mute of the Inputs tab erases the mutes kept for the outputs that went, so those outputs play that input when they come back

`Source/gui/InputsTab.h:8324`, `Source/gui/effects/EffectsChannelPanel.h:1016`, `Source/Parameters/WFSValueTreeState.cpp:977`. Since: beta77.

- **Mechanism:** saveMuteStates writes perOutputRowWithSlots ({}, muted). With an empty row every column up to the highest live number that has no live output becomes 0. CLAUDE.md says that lowering the count keeps the mute columns of the outputs that go. On a list nobody rearranged those columns lie above the highest live number and survive the merge; with a high number first in the list they lie below it and are cleared. The reverb tab and the Set All Inputs window pass the stored row and are not affected.
- **Trigger:** Outputs in the order 8,1,2..7, input 1 muted on 6 and 7, show stored. Set the output count to 6, click one mute of input 1 on the Inputs tab, then Reload System Config to get the outputs back. Outputs 6 and 7 are there again, and input 1 is no longer muted on them.
- **Check:** run by one reader.
- **Fix:** Pass the stored row instead of {} in both tabs, as ReverbTab.h:4591 and SetAllInputsWindow.h:887 do.

#### state-C10: If channels are moved or deleted while the Snapshot Scope window is open, its choices are saved for other channels than the ones it shows

`Source/gui/snapshots/SnapshotSession.h:469`, `Source/gui/snapshots/SnapshotSession.h:517`, `Source/gui/snapshots/SnapshotSession.h:534`, `Source/gui/snapshots/SnapshotSession.h:596`. Since: older; effects beta77.

- **Mechanism:** The window edits a copy of the scope that is keyed by slot. inputChannelsMoved() and effectChannelsMoved() rearrange only the session's own scope, not the open window's copy, and the window keeps its old column numbers. OK and Update Snapshot Scope then write that copy against the new order. With "When Saving", the stored data of the wrong input is also trimmed from the snapshot (a backup is kept).

  Beta76 fixed the same for the scope of the next snapshot ("stays with its channels when they are deleted or moved"); the open window was missed.
- **Trigger:** Open Edit Scope on a snapshot, exclude input 3, move input 3 to the top of the list (the window is not modal), then hold Update Snapshot Scope.
- **Check:** run by two readers.
- **Fix:** Keep the working copy reachable from the session and rearrange it with the others, and rebuild the window's columns. Or close the window, as Cancel does, when the channel list or the project folder changes.
- **Before fixing:** I rate it Low. The channel list has to change while the window is open, and it is then confirmed with a long press. The earlier audit rated the wider form of the same fault (s5-state-6, the scope of the next snapshot, which every later store used) Low. A backup of the snapshot is made. By reading I agree with the part that was not verified: projectFolderChanged() clears the cached scopes but leaves the window open.
- **From the other finding on this (Source/gui/snapshots/SnapshotSession.h:534):** The input half, listed as read only, is now run and has the same fault. inputChannelsMoved is already there at 8569f78, so older for the inputs and beta77 for the effects is right. Closing the window when channels move is the simpler fix; rearranging the working copy also needs new headers.

#### state-C11: On Linux, exporting a configuration under a name with a dot in it cuts the name there, and so replaces an earlier export without a question

`Source/gui/SystemConfigTab.h:4811`, `Source/gui/InputsTab.h:6966`, `Source/gui/OutputsTab.h:2572`, `Source/gui/NetworkTab.h:5831`, `Source/gui/ClustersTab.h:1658`. Since: older.

- **Mechanism:** `if (!result.hasFileExtension(".xml")) result = result.withFileExtension(".xml");` replaces what stands after the last dot instead of adding .xml. The file chooser has asked about the typed name, not about the one that is written.
- **Trigger:** Export System Configuration as "Rig v1.2", later as "Rig v1.3". Both are written to "Rig v1.xml". The same with a date such as 2026.12.31.
- **Check:** run by two readers.
- **Fix:** Append instead: `result = result.getSiblingFile (result.getFileName() + ".xml")`, and ask when that file exists.
- **Before fixing:** This looks like a Linux fault only, so I lower it to Low. JUCE hands the filter to the system: on Windows as the default extension (juce_FileChooser_windows.cpp:241 and :504), on macOS as the allowed file types (juce_FileChooser_mac.mm:107). There the dialog should add .xml by itself. That is read, not run.

  'The file chooser has asked about the typed name' is not so for the app's part. None of these five choosers passes warnAboutOverwriting, which the re-audit of 2026-09-29 (section 7.2, S2) already lists. The name that is cut at the dot is new.

  Fix: build the path with getParentDirectory().getChildFile ("./" + name + ".xml"), because getSiblingFile reads a leading '~' as an absolute path. The question before overwriting has to come from the app, since the system dialog has seen another name.

#### state-C12: A snapshot whose name was typed with a space at the end cannot be recalled by OSC, QLab or Go.dot

`Source/gui/snapshots/SnapshotSession.h:242`, `Source/Network/OSCManager.cpp:3448`, `Source/MainComponent.cpp:21017`. Since: older.

- **Mechanism:** The store dialog takes the name as typed. The OSC handler trims the name it receives, then looks for an exact match. The load cue that the app writes for such a snapshot fails for the same reason.
- **Trigger:** Store a snapshot as "Intro " (with the space) on the Inputs tab, then send /wfs/input/snapshot/load "Intro ".
- **Check:** run by two readers.
- **Fix:** Trim the name in SnapshotSession::storeNamed, as the MCP store does. For files that exist already, try the untrimmed name first in the OSC handler.
- **Before fixing:** One more effect: an OSC store with the name 'Intro ' does not update that snapshot, it makes a second file, 'Intro.xml'. Reload at the screen and a MIDI note use the exact name and work. The case about upper and lower case on Windows and macOS was not checked by me.

#### state-C13: On macOS and Linux, a snapshot or scope template whose name starts with "~" has its backups written outside the show, or cannot be stored over at all

`spatcore/control/state/XmlPersistence.cpp:126`, `Source/Parameters/WFSFileManager.cpp:3585`. Since: older.

- **Mechanism:** backUpFile builds the copy with backupFolder.getChildFile (name + "_" + timestamp + ...). JUCE takes a leading '~' as an absolute path, which here ends up in the program's current folder. getNamedXmlFile avoids this with "./" (re-audit item R6); the backup does not. If the current folder cannot be written, the backup fails and with it the save.
- **Trigger:** Store a snapshot named "~intro" twice.
- **Check:** run by two readers.
- **Fix:** In backUpFile, use getChildFile ("./" + name), as getNamedXmlFile does.
- **Before fixing:** It is a gap in re-audit item R6, which is listed as fixed. Nothing else can be reached this way, because names with '/', '\\' or ':' are refused before.

#### state-C14: On Linux a save on a full disk leaves empty backup files that count as good, and Reload Complete Config. Backup then has nothing it can load

`spatcore/control/state/XmlPersistence.cpp:126`, `Source/gui/SystemConfigTab.h:4631`. Since: older.

- **Mechanism:** JUCE's File::copyFileTo on Linux does not notice failed writes (OutputStream::writeFromInputStream ignores them), so backUpFile reports success for an empty copy. The section files themselves stay intact, because their write is checked. But the newest backup set is now the empty one, and the button only ever takes the newest set.
- **Trigger:** Store with the disk full, then free some space and press Reload Complete Config. Backup.
- **Check:** run by two readers.
- **Fix:** In backUpFile, compare the copy's size with the source's and delete it when they differ. In reloadCompleteConfigBackup, take the newest set that can be read.
- **Before fixing:** The refusal by the button, which the finding had only read, is now shown. The change log (line 594) promises that a save stops when its backup cannot be made. On Linux it does not stop there. The next successful Store makes a good set again.

#### state-C15: Opening a show whose system.xml is missing writes the previous show's system configuration into it at quit

`Source/Parameters/WFSFileManager.cpp:940`. Since: older.

- **Mechanism:** The load is partial and the operator is told. But autoSaveSystemConfig takes a folder without system.xml as "safe to initialise", although the folder holds the other files of a show. The next launch finds a complete show, with the stage, patch, clusters and master level of another one, and no message.
- **Trigger:** With show A open, open show B whose system.xml was lost or has not been synchronised yet. Quit.
- **Check:** run by two readers.
- **Fix:** Skip the auto-save when the folder has section files and system.xml is not among them, and log it.
- **Before fixing:** The partial load itself is decided and reported (state-N4 in the audit of 2026-12-25). Only the file written at quit is new. The patch auto-save goes through the same function.

  Fix: do not test only whether the folder has section files at the moment of the auto-save. In a new folder where the operator has stored just the input config, the auto-save at quit is today what writes system.xml, and that test would stop it. Remember instead that the show was opened with system.xml missing.

#### state-C16: An AI assistant's undo reaches into the show that is open now with changes it made in the previous one

`Source/MainComponent.cpp:21384`, `Source/Network/MCP/MCPUndoEngine.cpp:1`. Since: older.

- **Mechanism:** Every load clears the operator's undo histories, but not the assistant's change records. Undo is refused only when the present value differs from what the assistant wrote. When the new show happens to have the same value, the undo is applied to it.
- **Trigger:** The assistant sets input 3 to -6 dB in show A. The operator opens show B, where input 3 is at -6 dB by design. mcp_undo_last_ai_change sets it to 0 dB.
- **Check:** run by two readers.
- **Fix:** Clear the assistant's records, or mark them as belonging to another show, when a show is opened (not on a snapshot recall).
- **Before fixing:** Marking the records as not undoable is better than clearing them, because the history window also serves as the record of what the assistant did. handleConfigReloaded is also the path of every snapshot recall, so it must not be done there without telling the two apart.

#### state-C17: When the show's folder is not reachable, unsaved patch edits are dropped at quit without a line in the log

`Source/MainComponent.cpp:18611`, `Source/MainComponent.cpp:23971`. Since: older.

- **Mechanism:** Both auto-saves treat a missing folder as "skipped", the same as a config that was never loaded. Only "failed" is logged and tried again every minute. An unplugged disk or a lost network share gives "skipped", so nothing is said and nothing is tried again.
- **Trigger:** The show is on a USB disk or a share. It goes away, the operator edits the patch and quits.
- **Check:** run by two readers.
- **Fix:** When a config was loaded from the folder and the folder is gone, count it as failed: log it, and let the patch auto-save try again.
- **Before fixing:** The edit is lost only when the folder is still away at quit, or after a crash. If it is back by then, the save at exit writes everything.

#### state-C18: After another folder is chosen with Select Project Folder, the window title goes on naming the previous show, also after Store has written into the new folder

`Source/MainComponent.cpp:20954`, `Source/gui/SystemConfigTab.h:4517`. Since: older.

- **Mechanism:** The title is set in one place only, when a show is opened from its .wfs file (openProjectFromFile). Select Project Folder, Reload Complete Configuration and Store Complete Configuration do not touch it. On a plain launch the title is just 'WFS-DIY', although the last show's folder is already the one Store writes into. The operator has nothing on the main screen that says where a Store will go. This makes state-C1 easier to run into.
- **Trigger:** Open show Venue by its .wfs file, press Select Project Folder and choose NewShow, then Store Complete Configuration. The title still reads 'WFS-DIY - Venue'.
- **Check:** run by one reader.
- **Fix:** Set the title from the project folder in onProjectFolderChanged (MainComponent.cpp:369), once the window exists, and say in it when the show in that folder has not been opened.

#### state-C19: When no project folder is open, an assistant that stores a snapshot is told that the name is unusable, although the name is fine

`Source/gui/snapshots/SnapshotSession.h:742`, `Source/Parameters/WFSFileManager.cpp:2217`. Since: older.

- **Mechanism:** The Store button and the OSC store check hasValidProjectFolder() first. storeForMcp does not. saveInputSnapshotWithExtendedScope then gets an empty File from getNamedXmlFile, because there is no folder, and reports it as a bad name.
- **Trigger:** Start the app for the first time, or with the last show's folder missing, and call snapshot_store with the name 'S1'.
- **Check:** run by one reader.
- **Fix:** In saveInputSnapshotWithExtendedScope, when the folder is empty set the error fileManager.errors.noProjectFolder, as saveScopeTemplate already does.

#### gui-C14: After a show of the same size but another order is opened, the Level Meter window keeps the old numbers, and its Solo button solos another input than the number above it

`Source/gui/LevelMeterWindow.h:491`, `Source/gui/LevelMeterWindow.h:472`, `Source/MainComponent.cpp:20542`, `Source/MainComponent.cpp:22259`, `Source/MainComponent.cpp:21384`. Since: older; outputs beta77.

- **Mechanism:** The labels are written only by rebuildMeters, and the only call from outside the window is in handleChannelCountChange. Opening a show with the same number of channels does not go through it, and showing the window again does not either.
- **Trigger:** The Level Meter window has been opened once. A show with the same channel counts but another channel order or other numbers is opened.
- **Check:** run by two readers.
- **Fix:** Call levelMeterWindow->rebuildMeters() in handleConfigReloaded, and when the window is shown again.
- **Before fixing:** The effect labels (LevelMeterWindow.h:472 and :474) have the same gap. The output labels are at :532 in the present file and show the permanent number since beta77. I did not run outputs or effects in another order.
- **From the other finding on this (Source/MainComponent.cpp:21384):** The moment of wrong routing was read by both of us, not heard: treat that half as plausible. Reload Complete Config from the System Config tab is not affected, because it goes through notifyChannelCountChanged; openProjectFromFile and Reload Output Config are. The output EQ is not left on the wrong speaker, updateOutputEQ runs on the 50 Hz tick. Fix: handling a changed order as a shape change stops processing at that reload, as a count change does. If that is not wanted, rebuildMeters() alone cures the labels. outputsTab->onConfigReloaded also lacks the forgetOpenOutputs() call that the Inputs and System Config callbacks have.

#### gui-C15: After effects are moved, the OSC address in the status bar for an input's effect sends names another effect

`Source/gui/InputEffectSendsSubTab.h:306`, `Source/gui/InputEffectSendsSubTab.h:607`. Since: beta77.

- **Mechanism:** setupHelpText, which writes the addresses, runs only when the strips are rebuilt, and they are rebuilt only when their number changes. The strip headers do follow a move.
- **Trigger:** Effects 1, 2, 3; move 3 to the top. Hovering the strip headed 'Fx 3' shows /wfs/effect/sendLevel 1 <ID> <value>. Typed into a cue, it sets effect 1.
- **Check:** run by two readers.
- **Fix:** Call setupHelpText() from refresh(), or build the address at the moment of the hover.
- **Before fixing:** The text stays wrong until the number of effects changes or the app is restarted. Calling setupHelpText() from refresh() is safe: it only rebuilds two maps and adds listeners that are already there.

#### gui-C16: A send level being typed on the Inputs tab is written to another effect when the effects are rearranged meanwhile

`Source/gui/InputEffectSendsSubTab.h:306`, `Source/gui/InputEffectSendsSubTab.h:382`, `Source/gui/InputEffectSendsSubTab.h:398`. Since: Unreleased.

- **Mechanism:** A strip stands for a place in the list (effectIndex), not for an effect. When the order changes and the count does not, rebuildStripsIfNeeded() keeps the strips, loadValues() gives them the headers of the effects now at those places, and leaves an open level field alone. The rebuild after the change takes the focus from the field, the field applies its text, and applyTypedLevel() writes it to strip.effectIndex, which is another effect by then. The Effects Matrix guards against this with editedCellName; the strips have no such check.
- **Trigger:** Effects 1 Hall, 2 Delay, 3 Chorus. The operator opens the level under Hall and types -20. Before Enter, an assistant moves Hall to the third place (effect_move). Any reorder of the effects from outside this window that reaches the tab does the same.
- **Check:** run by two readers.
- **Fix:** Remember the effect's permanent number when the field opens. In refresh(), close the field without applying when the strip no longer shows that number, as SendMatrixComponent::refresh() does. Write by number.
- **Before fixing:** Lowered to Low: somebody else has to rearrange the effects in the few seconds in which a level stands typed and not entered. The operator's own rearranging takes the focus first, which applies the level before the move. A comparable case (gui-B4, a typed position written to the set that became active meanwhile) was rated Low in the audit of 2026-12-27.
  The same path is open when another show with the same number of effects is loaded while the field is open: the strips are kept there too (read, not run). Remembering the effect's permanent number covers a reorder; a show load should close the field as well.

#### gui-C17: A typed level with a space or a long dash after or for the minus is read as positive and sets the level to 0 dB

`spatcore/ui/TypedValue.h:51`. Since: older.

- **Mechanism:** number() takes a minus as the start of a number only when a digit or a point follows at once. In '- 12' it skips the minus and reads 12, which the range then turns into 0 dB, the loudest value. An en dash pasted from a text ('–12') is not known as a minus either; only U+2212 is.
- **Trigger:** Type '- 12' into a cell of the Effects Matrix, or into another level field that uses the same reader, and press Enter.
- **Check:** run by two readers.
- **Fix:** Let a minus count when only spaces stand between it and the digits, and treat U+2013 and U+2014 as a minus.
- **Before fixing:** Not only the send levels: every click-to-type level that uses TypedValue::number, the input's own attenuation included (run). The en dash is now run too. Add to the fix: a minus followed by a point needs a digit after the point. I tried the proposed rule on 17 texts, '2 - 3', '10-20' and '--12' among them: only the wrong ones changed; '-.' still needs the extra test. The number test is at spatcore/ui/TypedValue.h:51-53.

#### gui-C18: After Pause All and then Stop All, the Pause All button goes on saying 'Resume All', and the next press meant as a pause does not pause

`Source/gui/InputsTab.h:3127`, `Source/gui/effects/EffectsMovementsPanel.h:780`. Since: older.

- **Mechanism:** The button acts on its own toggle state. Nothing sets it back when the paused movements are stopped, end, or are resumed over OSC. The OSC command asks the processor instead.
- **Trigger:** Pause All, Stop All, start a new movement, press the button: it calls resumeAllMotion and the movement goes on. A second press pauses.
- **Check:** run by two readers.
- **Fix:** Take the state from isAnyPaused() in the timer, as the single pause button's latch does, on both tabs.

#### gui-C19: Pressing Delete while a corner, the rotation handle or a gradient handle of a gradient-map shape is dragged goes on resizing the next shape

`Source/GradientMap/GradientMapEditor.h:2945`, `Source/GradientMap/GradientMapEditor.h:1470`, `Source/GradientMap/GradientMapEditor.h:565`. Since: older.

- **Mechanism:** deleteSelectedShapes clears the selection but not the handle under way, which is kept as an index into the list. The next shape has that index now. This is gui-N12, fixed for the Map's shapes, in the other editor. forgetEdits, called on a load or a recall, leaves the same handles in place.
- **Trigger:** Two shapes. Take a corner of the first, press Delete, move the mouse: the second shape takes the size of the drag, and the release saves it.
- **Check:** run by two readers.
- **Fix:** End every gesture in deleteSelectedShapes, forgetEdits, undo and redo: scale, rotate, vertex, gradient and origin handles.
- **Before fixing:** Better lines: 1462-1478 (rotation), 1481-1517 (scale) and 1519-1546 (gradient); 1470 is an empty line. The undo of the drag's start still brings the shapes back.

#### gui-C20: A drag on the Map ends, and the selection is lost, whenever a gradient shape or a sampler set of any input is removed, a snapshot recall included

`Source/gui/MapTab.h:5456`. Since: older.

- **Mechanism:** valueTreeChildRemoved hears every node below Inputs and calls clearSelection for all but drawn map shapes. An edit of a gradient layer or of a sampler set removes and adds nodes, and so does a recall that restores them.
- **Trigger:** Hold a source on the Map while a cue recalls a snapshot of a show with a gradient shape: the marker stops following the mouse until it is pressed again. With the Map in its own window, every edit in the gradient editor clears the selection.
- **Check:** run by two readers.
- **Fix:** Clear the selection only when the parent of the removed node is the Inputs, Outputs, Reverbs or Effects list.
- **Before fixing:** A recall does it for sampler sets only when the sampler is switched on in System Config, because otherwise the recall leaves the sampler out; with it off my drag survived. The fix is right.

#### gui-C21: If the Stream Deck comes unplugged while a dial is held down, that dial works as if it were pressed after it is plugged in again, until it is pressed once

`spatcore/controllers/streamdeck/StreamDeckManager.h:482`, `spatcore/controllers/streamdeck/StreamDeckManager.h:594`, `spatcore/controllers/streamdeck/StreamDeckDevice.h:478`. Since: older.

- **Mechanism:** The pressed state of the dials is kept in the manager and in the device class. Neither clears it when the connection is lost or comes back.
- **Trigger:** Pull the cable, or lose the USB hub, with a dial pressed. Then turn that dial without pressing it.
- **Check:** run by two readers.
- **Fix:** Clear dialPressed, the previous press state and the button states in handleConnectionChanged and when the device is opened.
- **Before fixing:** The first press after the reconnect does nothing by itself, because previousDialPressState still says pressed; only its release puts things right. So a dial whose press acts, such as a list, ignores that press.

#### gui-C22: Changing the Stream Deck's brightness at the moment its cable comes out can crash the app

`spatcore/controllers/streamdeck/StreamDeckDevice.h:218`, `spatcore/controllers/streamdeck/StreamDeckDevice.h:227`, `spatcore/controllers/streamdeck/StreamDeckDevice.h:371`. Since: older.

- **Mechanism:** setBrightness checks the connection before it takes the lock and not again after it. The reader thread closes the device under that lock and sets the handle to null, and the null handle is then passed to the HID library. The other writes check again inside the lock.
- **Trigger:** The brightness is changed in System Config or on the deck while the reader thread is closing the device. The window is short.
- **Check:** run by two readers.
- **Fix:** Check deviceHandle again after the lock is taken, as the other writes do.
- **Before fixing:** The window is only the time the reader thread holds the lock while it closes, so in practice the brightness would have to be turning at that very moment. The line in question is StreamDeckDevice.h:227. The fix is right and has no side effect.

#### gui-C23: With another 3Dconnexion device connected, for example a CadMouse or a keyboard, the app can open that one, and the Space Mouse then does nothing

`spatcore/controllers/spacemouse/SpaceMouseDevice.h:107`, `spatcore/controllers/spacemouse/SpaceMouseDevice.h:115`, `Source/Controllers/PositionControl/ControllerManager.h:322`. Since: older.

- **Mechanism:** The search takes any product of the maker and keeps the first path that opens. It does not check that the device is a six-axis controller, and it does not go on when no profile fits.
- **Trigger:** Two 3Dconnexion devices are connected and the system lists the other one first.
- **Check:** run by two readers.
- **Fix:** Skip devices whose HID usage is not page 1, usage 8 (multi-axis controller), or whose product has no profile, and try the next one.
- **Before fixing:** Documentation/SpaceMouse_HID_Integration.md describes 'open the first path that opens', so this is as written, but the case of two devices is not considered there. On Windows it can repeat (reading): hidapi opens a mouse without read access (windows/hid.c:948-953), the read then fails, and the search two seconds later starts with the same path. The order in which a real system lists the devices stays unknown. The usage fields the fix needs are filled in by the vendored hidapi 0.14.

#### gui-C24: On the Outputs tab, the Tab key in the name field skips outputs or stays on the same one when the output numbers have gaps

`Source/gui/OutputsTab.h:606`, `Source/gui/ChannelSelector.h:870`, `Source/gui/ChannelSelector.h:707`. Since: beta77.

- **Mechanism:** The next output is computed as (number modulo count) + 1, as if the numbers were 1 to N. The result is then moved to the nearest number that exists. The selector has adjacentChannel for this, which the Inputs and Effects tabs use.
- **Trigger:** Outputs 1, 2, 4, 5, 6, 7 and 8 (3 was deleted). Typing names with Tab: from 2 it stays on 2, from 7 it goes to 1, and 8 is never reached.
- **Check:** run by one reader.
- **Fix:** Use channelSelector.adjacentChannel(+1 or -1).
- **Before fixing:** With outputs in another order, Tab also goes by number and not by the order of the list; adjacentChannel corrects that too. The first line of the calculation is OutputsTab.h:604.

#### launch-C3: Several launches that open no show say nothing, neither on the screen nor in the log

`Source/Main.cpp:461`, `Source/Main.cpp:297`, `Source/Main.cpp:316`. Since: beta78.

- **Mechanism:** (1) openLaunchShow() only speaks when the text given ends in .wfs; a folder, or a file whose extension is misspelt, is taken for something a launcher added, and is not looked for again either. (2) anotherInstanceStarted() returns at once when the show named by a second launch is not found. (3) A second launch naming the launch's own show is dropped within ten seconds of its open, meant for macOS's second delivery, also when that open was declined and a person now asks for the show. Where the log does speak ('no show at ...' after the last retry, 'there is no last show to open'), nothing is shown on the screen for the operator who comes to look.
- **Trigger:** (1) WFS-DIY --unattended /shows/Tour/ or .../Tour.wf . (2) With the app running, a second launch with a misspelt path, a folder, or a show that was moved. (3) --unattended with a show whose files disagree, then a double-click on that show within ten seconds.
- **Check:** run by two readers.
- **Fix:** Log a warning and show a status bar message whenever a launch names something and nothing is opened. Accept a show folder as a show. Leave the ten-second rule to macOS, or drop it when the first open was declined.
- **Before fixing:** Since: parts (1) and (3) are beta78 (2902b2b). Part (2) is older: anotherInstanceStarted returned without a word for a path that is no show at 8569f78 too.

#### launch-C4: Linux: a show opened from the file manager while the app is still starting is lost without a message

`Source/Helpers/ShowHandover.h:35`, `Source/Main.cpp:183`. Since: older.

- **Mechanism:** The first instance holds the lock from the very start, so the second one leaves its show in the hand-over file and ends. The first one calls handover.listen() only after its window is built, and listen() deletes the file unread, taking it for one left from an earlier session.
- **Trigger:** Start the app (or let it start at login) and double-click a show within the seconds until the window is up.
- **Check:** run by two readers.
- **Fix:** Delete the stale file when the lock is taken (isFirst), not in listen(). Then read whatever is there when listening starts.
- **Before fixing:** The version it came with is beta76 (3448baf, before 8569f78), so 'older' is right by the brief. The fix works if the stale file is deleted only at the moment the lock is first taken: isFirst() may be called again later, and must not delete a file left meanwhile.

#### mcp-C2: An assistant can still mute a channel on every speaker without being asked for a confirmation, in four ways

`Source/Network/MCP/tools/MuteTools.h:131`, `Source/Network/MCP/tools/InputTools.h:238`, `Source/Network/MCP/tools/MuteTools.h:183`, `Source/Network/MCP/MCPGeneratedToolLoader.cpp:1238`, `Source/Network/MCP/tools/MuteTools.h:241`, `Source/Network/MCP/generated_tools.json:1815`. Since: gap, beta76.

- **Mechanism:** The change log says the assistant asks before "any mute that leaves the channel on no output, whatever it is called". (1) input_set_output_mute, reverb_set_output_mute and effect_set_output_mute are always tier 1: muting the last open output is not looked at. (2) effect_channel_set_mute, the mute of the whole effects channel, is tier 1. (3) For a whole row (input_set_mutes, effect_return_set_mutes) isEverythingMuted() judges the text alone. Since beta77 the row has an entry per output number, so with output 3 deleted the row "1,1,0,1,..." mutes every live output and is not "everything". It is also exactly what the app gives back as the row of a channel muted everywhere. (4) macroSilencesTheChannel() counts outputs that are switched off for the show as still open.
- **Trigger:** "Mute input 3 on outputs 1 to 16" done as single calls; "mute effect 1"; a whole row in a show with a deleted output; mute_array on the only array that is switched on.
- **Check:** run by two readers.
- **Fix:** One function that takes the row as it will be and says whether a live, switched-on output is left, used by all of them through tierByState(): the single mute, the row, the macros. Give effect_channel_set_mute a tierForArgs that asks for MUTE.
- **Before fixing:** Low, as mcp-B6 itself was rated: what happens is what was asked for, it can be undone, and only the extra question is missing. Two of the four ways are narrower than they read. effect_channel_set_mute and the whole-row tools are not in tools/list (generated tier 1 and 2 tools are hidden, MCPGeneratedToolLoader.cpp:50). The documented way to the same values, wfs_set_parameter, is tier 2 and asks (checked for inputMutes). The single mute and mute_array are listed and are the ones an assistant will use. The fix must not ask when the channel was already silent, as macroSilencesTheChannel does.
- **From the other finding on this (Source/Network/MCP/tools/MuteTools.h:183):** No rearranging is needed, one deleted output is enough. For the switched-off outputs the letter of the description holds (they are not muted), but not the code's own comment, 'whether the macro would silence a channel that is still heard somewhere'. input_set_output_mute on the last open output never asks, by its description, so confirmation was never a complete barrier. Fix: the generated tool's tierForArgs runs on the server's thread and today reads only text. Reading the outputs there needs tierByState, as the macro tool does. It should judge the stored row merged with the proposed one.

#### mcp-C3: After an AI change that cannot be undone, or after outputs or effects were moved or deleted, "undo the last AI change" takes back an older, unrelated change instead

`Source/Network/MCP/MCPUndoEngine.cpp:828`, `Source/Network/MCP/MCPUndoEngine.cpp:849`, `Source/Network/MCP/MCPUndoEngine.cpp:576`, `Source/Network/MCP/tools/UndoTools.h:122`. Since: older.

- **Mechanism:** undoLast() steps over every record that is not undoable and reverses the next one below. The code comment gives session_save as the reason, but the same goes for changes one does want back: channels_shift, stage_scale_inputs, cluster_transform, map shapes, patch_set, the array geometry, and since the channel numbers are permanent also every record of an output or effect once one of them was moved or deleted (forgetRecordsOf). The tool's own description says that without arguments it "reverses only the most recent state-modifying tool call", and the reply does not say that something was stepped over.
- **Trigger:** The assistant sets a level, later shifts or rotates a group of inputs, and the operator says "undo that": the shift stays and the level jumps back.
- **Check:** run by two readers.
- **Fix:** Without a record_index, refuse when the newest record that changed the show cannot be undone, and name it ("the last change, X, cannot be undone; the one before it is Y, give its index to undo it"). Step over silently only what changes nothing in the show, such as session_save and snapshot files. At least say in the reply what was stepped over.
- **Before fixing:** Stepping over is a documented decision, not an oversight. MCPChangeRecords.h says the engine "must step over it". The change log of session_save says so. knowledge_tool_catalog.md:81 tells the assistant "Undo steps over records that document irreversible actions such as a save". The descriptions of channels_shift, stage_scale_inputs, cluster_transform and the others say "Not undoable", the history marks them undoable:false, and the reply names the change that was taken back, which one redo restores. So for those tools this is a proposal to change a decision. What is left as a defect: the text of the undo tool ("reverses only the most recent state-modifying tool call") contradicts it, and records of an output or effect that could be undone when made stop being so after any output or effect is moved or deleted, without a word. The proposed refusal is harmful as written: a record whose object is gone is marked not undoable so that the next undo gets past it (fix of mcp-B2, checked by mcp_undo_check.py:232-238), and a refusal would block there again. Take the last sentence of the fix only: say in the reply what was stepped over, and correct the description.

#### mcp-C4: An assistant's undo of a mute is refused after an output was added, with a wrong reason, and stays in the way of every earlier undo

`Source/Network/MCP/MCPUndoEngine.cpp:792`, `Source/Network/MCP/tools/MuteTools.h:154`. Since: beta76.

- **Mechanism:** Adding an output makes every mute row one entry longer. The undo compares the stored row as text with the one the record left ("0,1,0,..." of 16 against 17 entries), finds a difference and answers that the value was "changed since". A refused record goes back to the top of the history.
- **Trigger:** The assistant mutes input 6 on output 2, then an output is added, by the assistant or in System Config, then undo.
- **Check:** run by two readers.
- **Fix:** Compare the three mute rows entry by entry, a missing entry counting as 0, and write back only over the entries the record had.
- **Before fixing:** The second line reference is wrong: MuteTools.h:154 is an unrelated error return. The width is taken at MuteTools.h:71, and the row that is compared is written by the state when the output is added (WFSValueTreeState.cpp:4762 onwards). The same comparison serves the redo, so the entry-by-entry comparison must cover both directions.

#### mcp-C5: output_delete, effect_delete and input_delete remove the highest-numbered channel when the id they are given is not a valid number, and that cannot be undone

`Source/Network/MCP/tools/ChannelLifecycleTools.h:674`, `Source/Network/MCP/tools/ChannelLifecycleTools.h:311`, `Source/Network/MCP/tools/ChannelLifecycleTools.h:301`. Since: beta77; inputs older.

- **Mechanism:** `requestedNumber = static_cast<int> (obj->getProperty (idArg))` turns a name, null, 0 or a negative number into 0 or below, which stands for "omitted = highest". 2.7 becomes 2. The confirmation text does not say which channel will go. The other new tools read their ids with Args::wholeNumber, this one does not.
- **Trigger:** The assistant passes a name, as in output_delete {"output_id": "Front Left"}. Processing has to be stopped, and the call has to be confirmed.
- **Check:** run by two readers.
- **Fix:** When the argument is there, read it with Args::wholeNumber (1 to the maximum) and refuse anything else. Name the channel in the question.
- **Before fixing:** With Args::wholeNumber alone, null needs a decision: Args::missing counts it as omitted, which is documented as "the highest". The confirmation text is the dispatcher's common one, so naming the channel there is a change for all tools. Better to refuse the bad id.

#### mcp-C6: mcp_undo_last_ai_change takes back the OLDEST change in the assistant's history, and every later one of the same channel and group, when the client sends record_index as null or as text

`Source/Network/MCP/tools/UndoTools.h:140`, `Source/Network/MCP/tools/UndoTools.h:143`, `Source/Network/MCP/tools/UndoTools.h:247`. Since: older.

- **Mechanism:** The handler asks only whether the property is there (`obj->hasProperty ("record_index")`) and casts it: `static_cast<int> (obj->getProperty ("record_index"))`. null, "" and "last" become 0, and 0 is the oldest record. undoByIndex(0) then reverses it with all later records that depend on it. The other hand-written tools use Args::missing, which counts null as not given, and Args::wholeNumber. `limit: null` in mcp_get_ai_change_history has the same cause and returns an empty history.
- **Trigger:** A client that fills optional arguments with null, or an assistant that writes "last". The operator says "undo that", and a change made much earlier in the session goes back instead.
- **Check:** run by one reader.
- **Fix:** Take a record_index that Args::missing reports as missing for "not given", read any other with Args::wholeNumber from 0 upwards, and refuse the rest. The same for limit.

#### mcp-C7: When an operator changes the same parameter on several channels the assistant had set, the assistant is told of the last one only

`Source/Network/MCP/MCPUndoEngine.cpp:710`. Since: older.

- **Mechanism:** A new note replaces a waiting one of the same parameter name; the channel is not compared.
- **Trigger:** The assistant sets the levels of inputs 1 and 2, the operator changes both before the assistant's next call.
- **Check:** run by two readers.
- **Fix:** Compare channel_id as well as parameter.
- **Before fixing:** Not new: item s5-mcp-2 of the audit of 2026-12-25 names it ("pending notifications are de-duplicated by name"). It is counted as fixed by the status section of 2026-12-26 ("Section 6: every Medium"). So this is the part of that fix that was left out. For a value with a band or a tap, compare the place and not the channel alone; the engine has placeKey for it.

#### mcp-C8: network_targets_list gives no protocol name for a QLab or a Go.dot target

`Source/Network/MCP/tools/NetworkTargetTools.h:25`. Since: older.

- **Mechanism:** The list of names has "QLab" at place 4, while the stored values are 7 for QLab and 10 for Go.dot, as network_set_ts_protocol writes them. protocol_name is then left out, and a value of 4 would be called QLab.
- **Trigger:** An assistant asks which targets there are in a show with a QLab target.
- **Check:** run by two readers.
- **Fix:** Take the name from the Protocol enum, as the tool that sets it does.
- **Before fixing:** The tool's description repeats the error and has to be corrected too: "3 ADM-OSC, 4 QLab, and the newer ones by number" (NetworkTargetTools.h:55). An assistant that follows it and writes 4 is refused with the list of valid values (tried), so nothing worse comes of it.

#### build-C2: The assistant is told an OSC address for 526 parameters, and the app refuses 122 of them as "not an address of this app", among them the master level, the stage and every binaural, ADM, tracking and network setting

`tools/mcp/wfs_codegen_config.py:27`, `spatcore/tools/codegen/generate_mcp_tools.py:1051`, `Source/Network/MCP/tools/DescribeParametersTool.h:160`, `Documentation/WFS-UI_input.csv`. Since: older.

- **Mechanism:** WFS-UI_config.csv and WFS-UI_network.csv have no OSC path column. For them the generator builds an address by convention: /wfs/config/<variable> and /wfs/network/<variable>. The app has no such addresses. `mcp_describe_parameters` with mode="full" returns them as `osc_path`. The other part comes from rows of the CSVs whose documented address was never received: network-R24 of 2026-12-26, listed as fixed. Its fix corrected two names and logs the refusals; the other rows were neither implemented nor marked as having no address. Refused, by prefix: 40 under /wfs/config/ (39 invented, plus reverb/irFile from the CSV), 50 under /wfs/network/ (all invented), 27 under /wfs/input/ (mapLocked, mapVisible, 8 samplerCell*, 17 samplerSet*), 3 under /wfs/output/ (mapVisible, arrayMapVisible, coordinateMode), 2 under /wfs/reverb/ (mapVisible, coordinateMode). The status bar also shows /wfs/output/coordinateMode and /wfs/reverb/coordinateMode for their controls (Source/gui).
- **Trigger:** An operator asks the assistant which OSC message sets the master level, the Haas delay or the stage width, to write a QLab or Companion cue. The answer is /wfs/config/masterLevel, haasEffect or stageWidth. The cue does nothing.
- **Check:** run by two readers.
- **Fix:** Remove OSC_PATH_CONVENTION, so that these parameters have no osc_path. Empty the OSC path cell of the CSV rows the app does not receive, or mark them "no OSC". Regenerate with --force (see build-C7). A small check that sends every osc_path of the manifest and reads the log would keep it so.
- **Before fixing:** Low, not Medium: the app does nothing wrong, one text is wrong. It appears only with mode="full", and the refused message is named in the Network log and in the session log.

  The unfinished part of network-R24 is larger than the 122: five more CSV rows, for which no tool is made, still list an address the app refuses. They are /wfs/input/selected (WFS-UI_input.csv:2), /wfs/input/samplerMidiZoneQuadrant (:149), /wfs/output/selected (WFS-UI_output.csv:6, where the address sits in the "Array value" column), /wfs/reverb/editOnMap (WFS-UI_reverb.csv:3) and /wfs/reverb/selected (:7).

  Fix: OSC_PATH_CONVENTION cannot be removed, because configure() stops when the name is missing (generate_mcp_tools.py:52-54 and its missing-key check). Make it an empty dict. The test test_goldenE_network_protocol_12col_layout (tools/mcp/test_generate_mcp_tools.py:289) asserts the convention and must change, and so must the two spec lines. Tried on a copy: with the empty dict masterLevel has no osc_path in the running app, 28 of the 29 generator tests pass and only that one fails. For the coordinateMode labels in the GUI see build-C3 under additional.

#### build-C3: The status bar shows OSC addresses that the app refuses: the post EQ of the reverb without its band, and five addresses that do not exist

`Source/gui/ReverbTab.h:2208`, `Source/gui/ReverbTab.h:2167`, `Source/gui/ReverbTab.h:2176`, `Source/gui/InputsTab.h:7426`, `Source/gui/OutputsTab.h:2653`, `Source/gui/OutputsTab.h:2667`. Since: older.

- **Mechanism:** In OSC mode the status bar shows the address of the control under the pointer. For frequency, gain and Q of the four post EQ bands it shows /wfs/config/reverb/postEQfreq, postEQgain and postEQq with <value> only. Since the correction of network-N10 of 2026-12-25 the app requires <band> <value> and refuses the short form; the text was not changed with it. The channel selectors of three tabs show /wfs/input/selected, /wfs/output/selected and /wfs/reverb/selected, and the coordinate menus show /wfs/output/coordinateMode and /wfs/reverb/coordinateMode. The app receives none of these five. The same names were in network-R24 of 2026-12-26, listed as fixed.
- **Trigger:** Switch the status bar to OSC, hover the gain dial of a post EQ band, and copy /wfs/config/reverb/postEQgain <value> into a cue. The cue changes nothing.
- **Check:** run by one reader.
- **Fix:** Show "/wfs/config/reverb/postEQgain " + (i + 1) + " <value>", and the same for the other two. Take the five other entries out, or let the app receive them; /wfs/effect/selected exists already.

#### build-C4: The assistant is told that the gradient map parameters do not affect the sound, although one of them can take a source down by 92 dB, and its filter for floor reflections finds nothing

`tools/mcp/wfs_codegen_config.py:238`, `tools/mcp/wfs_codegen_config.py:240`, `Source/Network/MCP/tools/DescribeParametersTool.h:58`, `Source/DSP/WFSCalculationEngine.cpp:1690`, `Documentation/MCP/resources/knowledge_tool_catalog.md:102`. Since: older.

- **Mechanism:** The rule ("input", "map", visualisation_only) is a substring match on the CSV section, so it also takes the section "Gradient Map". 15 parameters (gmLayer0Enabled to gmLayer2Enabled, gmLayerWhite, gmLayerBlack, gmLayerCurve, gmShape*) carry the tag visualisation_only. The tool describes that tag as "map / lock toggles that don't affect audio", and wfs_synthesis as "only params that change what the WFS speakers emit". The gradient map's attenuation is added to the input's level in WFSCalculationEngine.cpp:1690 and :2754. The other rule looks for a section "hackoustics", but the CSV section is called "Floor Reflections": no parameter has the tag floor_reflections, which both the tool's schema and the tool catalog offer.
- **Trigger:** The assistant looks for what is safe to change, or for what makes a source quiet. With domain="wfs_synthesis" it does not see the gradient maps; with domain="visualisation_only" they are listed as harmless. The dedicated tools are tier 1, so a layer value is written without a confirmation. With domain="floor_reflections" it gets an empty list and may say the app has no such settings.
- **Check:** run by two readers.
- **Fix:** Put ("input", "gradient", ["wfs_synthesis"]) before the "map" rule, change "hackoustics" to "floor reflections", regenerate with --force. A test that every value of the domain enum has at least one parameter would have found the second.
- **Before fixing:** Low: a wrong tag in a filter, no wrong behaviour of the app itself.

  The trigger is narrow: a layer without shapes is not evaluated at all (GradientMapEvaluator.h:69), so -92 on white or black does nothing until the layer has a shape. The knowledge page on gradient maps also says plainly that the maps change level, height and HF.

  What supports the finding: inputAttenuation, with the same range and effect, is tier 2, while gmLayerWhite and gmLayerBlack are tier 1.

  The proposed fix works. Tried on a copy and in the running app: visualisation_only falls to the 6 real toggles, and floor_reflections returns 9.

#### build-C5: 22 rows of WFS-UI_input.csv have their help text one column too far left, so the assistant's gradient map tools have lost their units and the meaning of their numbers

`Documentation/WFS-UI_input.csv:132`, `Documentation/WFS-UI_input.csv:136`, `Documentation/WFS-UI_input.csv:37`. Since: older.

- **Mechanism:** In rows 37 to 44 and 132 to 146 without 139 a cell is missing before the help text, which lands in "OSC remote path" instead of "Hover help text". The generator reads the empty cell. gmLayerWhite, whose text says "attenuation layer -92..0 dB, height layer -50..50 m, HF layer -24..0 dB", is described as "Layer White Value." with a range of -92 to 50; gmShapeType is "Shape Type.", 0 to 2, without 0=Rectangle, 1=Ellipse, 2=Polygon; gmShapeBlur reads "Enum: m". The generator warns about it: 11 of its 13 warnings are these rows, and they are stored in generated_tools.json. In rows 37 to 44 (the polar positions) the OSC address is in the Notes column too; no tool is made from those.
- **Trigger:** The assistant is asked to turn a gradient map shape into an ellipse, or to raise the height layer by 3 m, and has to guess the number and the unit.
- **Check:** run by two readers.
- **Fix:** Insert the missing tab in the 22 rows and regenerate. Let the generator fail when an "OSC path" or "OSC remote path" cell of a row holds text that is not an address; the output table uses that column for arrayAdjust/..., which would have to be allowed.
- **Before fixing:** The assistant does not have to guess when it draws a new shape: the hand-written tool input_gradient_shape_add takes "rectangle", "ellipse" or "polygon" and metres. The gap concerns changing an existing shape, and the units of white and black.

  The fix is not the same for all rows. In 132-146 the missing cell goes before the help text; in 37-44 it goes before the address, that is before Notes. Tried on a copy: 2 warnings are left (reverbCommonAtten, reverbDistanceAttenuation) and the descriptions are right.

  The missing cell does not explain "Enum: m". In rows 139 (gmShapeRotation, "Enum: deg") and 144 (gmShapeBlur) the unit stands in the enum column and has to move one cell to the left. Row 139 therefore needs a correction too, although its help text is in place.

#### build-C6: The output EQ's Q is documented, and offered to the assistant, up to 20, but the app stops at 10; the bounds audit says there is no drift

`Documentation/WFS-UI_output.csv:37`, `Source/Parameters/WFSParameterDefaults.h:837`, `tools/audit_param_bounds.py`. Since: older.

- **Mechanism:** This is s5-state-7 of the earlier audits, listed as fixed: the other values were corrected, eqQ was not. Over OSC a value above 10 is refused; over MCP the schema allows 20 and the app stores 10. audit_param_bounds.py compares names as they are written, so a CSV row called eqQ<band> never meets the constant eqQMax. All 15 band rows (output, reverb pre and post EQ) are listed as "no C++ enforcement" and their constants as "orphans", while the first section says "None found".
- **Trigger:** /wfs/output/EQq 1 1 20 from a cue made after the table: the old Q stays. Or output_eq_set_q with value 20: the Q becomes 10.
- **Check:** run by two readers.
- **Fix:** Write 10 in the CSV and correct its slider formula (0.099 instead of 0.21, as in OutputsTab.h:1242), then regenerate. Strip <band> from the names in audit_param_bounds.py.
- **Before fixing:** The proposed fix is right. The slider formula 0.1+0.099*(100^x-1) reaches 9.9 at the end, as the dial in the app does.

#### build-C7: A change of the assistant's vocabulary file does not reach the tool manifest: the generator says "up-to-date" and keeps the old one

`spatcore/tools/codegen/generate_mcp_tools.py:1280`, `tools/mcp/wfs_codegen_config.py`. Since: older.

- **Mechanism:** hash_inputs covers the CSVs, the two override files and the generator's own source. The comment there says why its source is in it: otherwise old text stays on disk until somebody edits a spreadsheet. The descriptions, domain rules, channel ranges and tier keywords have since moved to tools/mcp/wfs_codegen_config.py, which is not hashed. The Visual Studio prebuild step runs the generator without --force and ignores its result.
- **Trigger:** Correcting a domain rule or a channel description in wfs_codegen_config.py, building, and releasing: the package has the old manifest. It concerns the fixes proposed here for the domains, the addresses and the effect numbers.
- **Check:** run by two readers.
- **Fix:** Add the configuration module's file to hash_inputs.
- **Before fixing:** For the fix: configure() accepts any object, so take the file from getattr(config, "__file__", None). The input_hash in the committed manifest changes with it. Regenerate and commit in the same step, otherwise the Visual Studio prebuild step rewrites the file on the next build. Other applications that use the spatcore generator have to regenerate once as well.

#### build-C8: Texts for the assistant name tools and controls that do not exist, and say that effect numbers have no gaps

`spatcore/control/mcp/MCPPromptRegistry.cpp:108`, `spatcore/control/mcp/MCPPromptRegistry.cpp:187`, `Documentation/MCP/prompts/MCP_PROMPTS.md:246`, `Documentation/MCP/resources/knowledge_gradient_maps.md:70`, `tools/mcp/wfs_codegen_config.py:309`. Since: older; effect numbers beta77.

- **Mechanism:** The prompt snapshot_management tells the assistant to confirm and then execute snapshot_load. There is no such tool, by decision: the tool catalog says that a recall is the operator's. The prompt troubleshoot_localization names get_session_state; the tool is session_get_state. The page on gradient maps describes Load, Clear ("removes the loaded image"), Flip X/Y and Invert buttons, diamonds, triangles, hexagons and stars, and normalized coordinates; the editor has rectangles, ellipses and polygons, placed in metres. The argument effect_id of 297 generated tools is described as "1-based, dense like reverbs", while effects have kept their numbers, with gaps, since beta77.
- **Trigger:** The prompt snapshot_management with intent "restore": the assistant offers a recall it cannot make. Or an effect was deleted, and an assistant that counts takes the wrong number; it is refused if that number is the gap, and changes another effect if it is not.
- **Check:** run by two readers.
- **Fix:** Correct the two prompts (restore: name the snapshot and let the operator recall it), rewrite the "Gradient map editor" and "Controls" sections of the page, and describe effect_id and output_id as permanent numbers that may have gaps, as input_id is.
- **Before fixing:** The 297 are 173 setters and 124 nudge variants. The same description ends with "Must be a LIVE effect: session_get_state lists them", so a wrong count is unlikely and is usually refused.

  Three more places to correct in the same pass:
  - Source/Network/MCP/tools/SnapshotTools.h:127 answers channel_id_kind "effect (dense, 1-based)".
  - knowledge_gradient_maps.md:20-23 gives white = full attenuation as the default, while both values default to 0 dB, as the page itself says further down.
  - MCPPromptRegistry.cpp:136 (rehearsal prompt) counts "snapshot load" among the tier 2 actions.

#### build-C9: The help card and the README say that critical AI actions stay allowed for 10 minutes; they close after 5

`Resources/lang/en.json:3533`, `README.md:171`, `spatcore/control/mcp/MCPTierEnforcement.h:119`. Since: older.

- **Mechanism:** kSafetyGateLifetimeSec is 300. The button's own tooltip and the text for the assistant say 5 minutes. The help card help.mcp.body and the README say 10. The translated help cards say 10 as well: de, es, fr, it, pt and zh, in both translation levels.
- **Trigger:** The operator opens the window for a longer piece of work with the assistant; after 5 minutes the tools are refused again.
- **Check:** read only.
- **Fix:** Write 5 in README.md and in help.mcp.body of all language files.
- **Before fixing:** The Japanese and Korean cards are affected as well: help.mcp.body has "10分間" in ja.json and "10분 동안" in ko.json, in both translation levels. So it is all nine languages. The files in Documentation/proofreading quote the text and have to be made again after the change.

#### build-C10: uninstall.sh of the Linux app archive does not know --user and --system, and without an argument it reports a removal that did not happen after a system-wide installation

`tools/linux/build-app-tarball.sh:465`, `tools/linux/build-app-tarball.sh:458`, `tools/linux/build-app-tarball.sh:397`. Since: older.

- **Mechanism:** install.sh takes --user or --system, and so does the uninstall.sh of the plugin archive. This one takes a folder as its first argument. "--system" becomes the prefix: it asks for the password and stops at "rm: unrecognized option '--system/bin/WFS-DIY'". Without an argument it works on ~/.local and says "Uninstalled WFS-DIY", whatever was there. Second point, read only: for a system-wide installation the installer prints "To uninstall: sudo .../uninstall.sh", and that script leaves out the GNOME touch-gesture hold when it runs as root, so WFS-DIY stays registered and the extension stays installed in the user's account.
- **Trigger:** ./uninstall.sh --system in the unpacked archive.
- **Check:** run by two readers.
- **Fix:** Accept --user, --system and a folder, and say so when there is nothing at that place. For a system-wide installation print the command without sudo: the script asks for it itself.
- **Before fixing:** install.sh prints the path of the right uninstaller at the end, and that one works. The README of the archive does not mention uninstall.sh. The trigger is therefore somebody who starts the copy in the unpacked archive.

  The GNOME point is right by reading, but its effect is small: after `sudo .../uninstall.sh` a registration for an app that is no longer there remains, and it holds the gestures only while such an app is open. gesture-hold.sh says itself that it must not run as root, so printing the command without sudo is the right fix.

#### build-C11: Installing a Linux archive over an older one leaves GPU plugins that the new archive does not have, and the app loads them

`tools/linux/build-app-tarball.sh:367`, `spatcore/gpu/GpuBackendFactory.h:91`. Since: older.

- **Mechanism:** install.sh replaces lang, MCP, SOFA, gnome-shell and gpu, and copies the archive's libwfs_*.so over the installed ones. It never removes a libwfs_*.so of the version before. The app looks for the plugins beside its binary and has no version check for them (tools/windows/prebuilt/README.md calls it "the stale-DLL trap"). A CPU-only package over a GPU one also leaves WFS-DIY.bin and the gpu folder.
- **Trigger:** Install the -rocm archive of one release, then the standard archive of a later one on the same computer, with ROCm installed: libwfs_hip.so of the older release stays and runs its older kernels with the new app.
- **Check:** run by two readers.
- **Fix:** rm -f "$APP_DIR"/libwfs_*.so "$APP_DIR"/WFS-DIY.bin "$APP_DIR"/WFS-DIY and rm -rf "$APP_DIR/gpu" before copying.
- **Before fixing:** The old AMD plugin runs only when ROCm is installed on the computer: the new archive replaces the gpu folder, and with it the bundled AMD libraries. Without ROCm the plugin does not load and the app uses the CPU, as intended.

  The fix is right and needs $SUDO in front for --system. It also means that a user who installs the standard archive over the -rocm one goes from the GPU to the CPU. The README of the archive says so already; one line in install.sh would help.

#### build-C12: A Linux package made without GPU plugins shows raw text keys and has no assistant tools when it is started by its name in a terminal

`tools/linux/build-app-tarball.sh:363`, `Source/MainComponent.cpp:113`, `Source/MainComponent.cpp:54`. Since: older.

- **Mechanism:** In such a package ~/.local/bin/WFS-DIY is a link to the binary. When the shell finds it through PATH, argv[0] is "WFS-DIY", and JUCE's currentExecutableFile makes the current folder plus that name of it. lang, MCP and SOFA are then looked for around the current folder. The published archive has the GPU plugins and starts through a script that gives the full path, so it is not affected.
- **Trigger:** Build the package on a computer without CUDA or ROCm, as the README describes, run ./install.sh --user, open a terminal in any folder and type WFS-DIY.
- **Check:** run by two readers.
- **Fix:** Use the launcher script for both kinds of package, or take the folder from /proc/self/exe (JUCE: hostApplicationPath on Linux), as spatcore's PlatformDynLib already does.
- **Before fixing:** The published archive is not affected, as the first reader says; neither is the menu entry, nor the path that install.sh prints.

  Of the two fixes the launcher script for both kinds of package is the smaller one. The other touches seven places that use currentExecutableFile or currentApplicationFile: MainComponent.cpp:54, :113 and :1052, LocalizationManager.cpp:269, :272 and :276, and WFSFileManager.cpp:222.

#### build-C13: The Linux menu entry does not start the app when the home folder has a space in its path

`tools/linux/build-app-tarball.sh:310`. Since: older.

- **Mechanism:** Exec=__PREFIX__/bin/WFS-DIY is written without quotes. A desktop file splits it at the space.
- **Trigger:** ./install.sh --user with a home folder such as /home/Front of House.
- **Check:** run by two readers.
- **Fix:** Exec="__PREFIX__/bin/WFS-DIY"
- **Before fixing:** Very rare: the usual tools for making accounts do not allow a space in a user name, so it takes a home folder placed by hand. The quotes are enough for a space.

#### build-C14: The Windows release job does not notice when the libraries that its plugins need are missing from the installer

`.github/workflows/release.yml:135`, `.github/workflows/release.yml:151`, `Installer/WFS-DIY-Installer.iss:73`, `spatcore/tools/gpu/build-gpu-plugins.ps1:64`. Since: older.

- **Mechanism:** The job checks for wfs_cuda.dll, wfs_headtrack.dll and the face model. cudart64_*.dll, nvrtc64_*.dll, nvrtc-builtins64_*.dll, opencv_world4100.dll and opencv_videoio_msmf4100_64.dll are "skipifsourcedoesntexist" in the installer. build-gpu-plugins.ps1 copies the CUDA ones by a filter that may match nothing, and then prints "staged CUDA runtime DLLs" all the same. Without them the plugin does not load on a computer that has only the driver, and the app falls back to the CPU. The Linux job is stricter: its packaging script checks with ldd that the plugins' libraries are there, though not libnvrtc-builtins, which is loaded later.
- **Trigger:** A CUDA version that keeps its DLLs elsewhere, or a change of the install action. Nothing says that it has happened with the pinned 12.9.
- **Check:** read only.
- **Fix:** In the job, throw unless cudart64_*.dll, nvrtc64_*.dll, nvrtc-builtins64_*.dll and opencv_world4100.dll are in the App folder. In build-app-tarball.sh, check for libnvrtc-builtins when libwfs_cuda.so was built.
- **Before fixing:** Not true for opencv_world4100.dll. build-headtrack-plugin.ps1 runs with ErrorActionPreference "Stop" and copies that file without silencing errors, so the job already stops when it is missing. Only opencv_videoio_msmf4100_64.dll is copied silently.

  The job also prints a table of the cudart and nvrtc DLLs it found, so the log shows a gap, though nothing fails.

  Nothing goes wrong with the pinned CUDA 12.9 as far as can be seen: this is a missing check, not a defect that a user meets today. For the fix, test for cudart64_*, nvrtc64_* without .alt, and nvrtc-builtins64_*.
