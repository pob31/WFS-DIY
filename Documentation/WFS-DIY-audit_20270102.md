# WFS-DIY: audit of beta79, the fixes of 2026-12-31 and what lies next to them (2027-01-02)

`main` @ `be840c2` (v1.0.0beta79, plugins 0.0.16), spatcore @ `98b8a49`, JUCE 9.0.6 @ `654bdbc`. Follows `WFS-DIY-audit_20261231.md`. **Nothing in the code was changed by this audit.**

The question was: are the fixes of the last audit good, and do they cover the neighbouring cases? Every one of its 158 findings was looked at again (section 10), then the code around each fix, then what was left.

**For the session that makes the fixes:** start with section 2. Nearly every entry in section 9 says what can go wrong with the obvious fix.

## 1. Summary

**Of the 158 fixes, 133 hold, 24 hold in part, and 1 does not hold** (network-C6). Section 6 lists the 25.

**76 new findings: 3 High, 25 Medium, 48 Low. No Critical.** 21 came with the fixes themselves; most of the others are the case next to one that was mended.

What matters most:

- **Starting the backup computer can move a source on the main (pair-D12).** An input whose sampler set was changed since the show was stored jumps to the set's base place when a backup links, or when a restarted main comes back. Seen: X from 5.0 to -3.0 on the computer that is sounding. A second later both say "same show".
- **The backup plays the old sampler (pair-D11).** Samples, levels and settings of a set edited on one computer are copied into the other one's show and never reach its sampler. Seen: the main at -42 dB with the new sample, the backup at -12 dB with the old one, both "in step".
- **Renumbered inputs come back on their neighbours' hardware inputs (state-D1).** Renumber, then quit, edit the patch or press Store System Configuration without Store Complete: the next launch opens the show with the inputs shifted, and says nothing. beta78 asked or refused when a gap was closed.
- **Two sound fixes do not reach the case they were made for.** Switching the whole EQ of a speaker off and on still plays a burst of old sound (audio-D1), and so does Start on every speaker that has an EQ (audio-D2). Each takes a few lines (tried).
- **A cue that changes a sampler set still loses its position (network-D1)** as soon as any other setting comes before the set, and that is how the app's own QLab and Go.dot exports are ordered.
- **A cluster cue sent as text now moves the cluster to the centre or folds it into one point (network-D2).** Before the fix it did nothing.

**Until pair-D12 is fixed:** do not start or restart one computer of a pair while the other is sounding and an input with its sampler on is at another set than in the stored show.

Security notes are not in this file. They are given to the maintainer separately.

## 2. Order of work

### Decisions for the maintainer

| | Question | Suggestion |
|---|---|---|
| gui-D2, gui-D3 | A cluster is dragged against the edge of the stage. Does it stop as one, or do its members pile up at the edge and come back? | Keep the members' places at the press and hold each one at its own limit: they come back in formation, as several selected inputs already do. |
| state-D3 | A snapshot is stored before the show of the folder is opened. | Ask at the screen when a snapshot of that name exists; refuse it for the assistant and for OSC, with the reason. New names stay free. |
| mcp-D1 | The help card says deleting snapshots and changing channel counts is blocked for the assistant. It is not. Change the code or the text? | Both: make `snapshot_delete` a blocked action, since no copy is kept, and say in the text that single channels need only a confirmation. |
| pair-D1, pair-D2 | Is a third computer, a spare, something the pair supports? | One backup at a time. A spare waits and never takes a link that is healthy. |
| audio-D6 | A mute changed while stopped: should Start begin with it, or fade to it? | Begin with it. |
| audio-D11 | Does a recall win over the movement of an effect return, as it does for inputs? | Yes, for the same reason. |

### Fixes that do harm when made alone

- **gui-D3 without gui-D2.** Holding each step of a tablet's cluster drag inside the constraints gives the tablet the squashed cluster of gui-D2.
- **state-D1: remembering the old number is not enough.** `clusterInputOrder` in the same file is written by number and needs the same translation. The remembered number must go when a foreign file is imported, a show comes from the pair or the folder changes, and must never be written.
- **pair-D11: do not write the position from the new code.** The other computer has written and mirrored it already; writing it again sends it back up, which is pair-D12.
- **pair-D1: "only when the link is silent" turns away the backup's second network path** when the two computers have different timeouts. Tell computers apart by a number drawn at launch and sent in the hello, not by address.
- **network-D2: refuse text that is not a number, and read the rest.** Reading it leniently alone still gives 0 for a word. The second argument of `/arrayAdjust/` and `/remoteInput/` may be `inc` or `dec`, and two addresses carry names.
- **audio-D3 changes the offline-render baselines** of moving sources at small blocks. At device buffers above 100 ms the longest ramp has to be at least one buffer.
- **state-D5: a hold on the auto-save that never ends loses patch edits** made on a restored backup. End it at the first store or patch edit, and say so.

### Order

1. **pair-D12, then pair-D11.** The first is one line in the watcher plus clearing the mark after a load.
2. **state-D1 with state-D2, D6, D8, D9 and pair-D16.** One cause: patch rows are joined to channels by number alone.
3. **network-D1** (one call, tried: 20 of 20) **and network-D2.**
4. **audio-D1 and audio-D2** (a few lines, tried), then audio-D3, D4, D5, D6, D7.
5. **pair-D1, D2, D4 and D10 in one change,** then pair-D3.
6. state-D3, state-D4, state-D5.
7. gui-D2 with gui-D3, then gui-D1 and gui-D4.
8. pair-D13, D14, D15, network-D3, mcp-D1, then the Lows.

**A test should go in where the app goes in.** The test of audio-C15 drives `MultiChannelEQBank` itself and passes; the app calls `OutputEQProcessor`, which never gets there. The sampler self-test (G14) writes to the store and passes; a cue comes through OSC, where the order is another one.

## 3. High

"Since": the fix that brought it, by its commit. "Older" is before the fixes; "gap" means that the finding named beside it is listed as fixed and leaves this case open.

| ID | Since | Where | Issue |
|---|---|---|---|
| state-D1 | 74ee42f for a closed gap; older for a swap | `Source/Parameters/ShowFileLists.h:126` | After the inputs were renumbered and the show was not stored whole, the next launch opens it with the inputs on their neighbours' hardware inputs and the last one on none, and nothing is said |
| pair-D11 | beta78 | `Source/MainComponent.cpp:20151` | A sampler edited on one computer of a linked pair goes on playing the old sample at the old level on the other, and both say "same show" |
| pair-D12 | beta78; the fix of pair-C20 left the seat out | `Source/MainComponent.cpp:20189` | When a backup links during a show, or a main comes back, a source on another sampler set than in that computer's files jumps to the set's base place on the computer that is sounding |

## 4. Medium

| ID | Since | Where | Issue |
|---|---|---|---|
| state-D2 | gap, state-C3 | `Source/Parameters/WFSFileManager.cpp:4569` | Reload Output Config after deleting a speaker brings it back on another hardware output, says only "Output configuration loaded", and the auto-save then makes it permanent |
| state-D3 | gap, state-C1 | `Source/gui/snapshots/SnapshotSession.h:212` | A snapshot stored or updated right after launch, before the show is opened, replaces the scene with the empty default session, and nobody asks |
| state-D4 | gap, state-C7 | `Source/gui/ShowFilesCopy.h:131` | A show stored a second time onto the USB stick takes none of the new or changed snapshots, impulse responses and samples, and nothing says so |
| state-D5 | older; opens without a question since 74ee42f | `Source/Parameters/WFSFileManager.cpp:833` | Looking at a backup with Reload Complete Config. Backup and quitting without Store leaves a show that is half the backup: old patch and system settings under the new inputs, and an input without hardware |
| state-D6 | 74ee42f | `Source/Parameters/WFSFileManager.cpp:4259` | Reload System Configuration brings a deleted speaker back with default settings on its old hardware output, and removes one that was added, with no question and no word |
| audio-D1 | gap, audio-C15 | `spatcore/dsp/OutputEQProcessor.h:103` | Switching the whole EQ of a speaker off and on again still plays a burst of old sound; the fix of audio-C15 is never reached in the app |
| audio-D2 | gap, audio-C12 | `Source/MainComponent.cpp:21005` | Start still plays a burst of what sounded at the last Stop on every speaker that has an EQ |
| audio-D3 | older | `spatcore/wfs/InputBufferProcessor.h:132` | On both CPU algorithms, at device buffers under 10 ms, a source that is moved at once (cue, snapshot, OSC, typed value) clicks on every speaker; with Output Buffer the clicks are as loud as the sound |
| audio-D4 | older | `Source/MainComponent.cpp:24105` | The return of an AutomOtion movement clicks: its 50 ms fade out and in goes in steps of 40 % of the signal, at every buffer size and with every algorithm |
| pair-D1 | 33fd5e2 | `Source/Network/Pair/PairLink.h:502` | With the backup and a spare both named on the main, switching the spare on makes all three computers send, and the link changes hands every second |
| pair-D2 | 33fd5e2 for the hiccup; gap, pair-C12 for the restart | `Source/Network/Pair/PairLink.h:502` | With no address on the main, a third computer set as its backup takes the real backup's place after 0.3 s of silence or a restart; then the main shows all is well while the real backup sends too, or waits for good |
| pair-D3 | gap, pair-C22 | `Source/gui/RedundancyPanel.h:71` | A backup that is silent for want of an audio device is shown in green on the main's screen |
| pair-D4 | older | `Resources/lang/en.json:3781` | The second network path does not work when the main names only one address of its backup, and nothing says so beforehand |
| pair-D13 | gap, pair-C18 | `Source/MainComponent.cpp:20157` | After a takeover the tablet is told that no pad has an input, and the backup's Inputs tab has no Sampler switch and no Sampler page, when the sampler was set up on the main while linked |
| pair-D14 | gap, pair-C19 | `Source/gui/ReverbTab.h:4499` | An impulse response picked from the list at the following computer, and present only there, takes the main's IR reverb out without a word |
| pair-D15 | 33fd5e2 | `Source/MainComponent.cpp:18005` | A snapshot recalled at the following computer that the main does not have does nothing, and the backup says that it was recalled for both |
| pair-D16 | gap, pair-C6 | `Source/Parameters/WFSValueTreeState.cpp:4003` | With the backup on its own patch, renumbering inputs on the main leaves the backup's inputs on other hardware inputs, and both say "same show" |
| network-D1 | gap, network-C6 | `Source/Network/OSCManager.cpp:3869` | A cue that sends any other setting before the sampler set still loses its position: the input goes to the set's base place |
| network-D2 | 33fd5e2; older when the cluster is a number and the values are text | `Source/Network/OSCMessageRouter.cpp:1125` | A cluster message whose values are sent as text now moves the whole cluster to the centre, or collapses it to one point; before the fix it did nothing |
| network-D3 | gap, network-C3 | `Source/Network/OSCManager.cpp:1672` | A tablet that drags an input past the limit still shows it in the wrong place (network-C3 does not hold for this third of it) |
| mcp-D1 | older | `Resources/lang/en.json:3573`, `Source/Network/MCP/tools/SnapshotTools.h:243` | The help card says that deleting snapshots and changing channel counts is blocked for the AI until the operator allows it; with the gate closed the AI deletes both, and neither can be undone |
| gui-D1 | gap, gui-C2 | `Source/MainComponent.cpp:20114` | On the Map tab the Stream Deck goes on with the old place after inputs are moved or deleted or another show is opened: its page still says "Input 1" and its dials move another source |
| gui-D2 | 33fd5e2 (barycentre, finger, deck); older for the mouse on the first input | `Source/gui/MapTab.h:2144` | A cluster dragged past the edge of the stage and back comes back squashed: its members end on one point or one line |
| gui-D3 | gap, gui-C9 | `Source/Network/OSCManager.cpp:4846` | A cluster dragged on the tablet still goes past its inputs' constraints |
| gui-D4 | older | `Source/gui/MapTab.h:3628` | With a tracked input in the cluster, the deck's cluster dials on the Map move every member but the tracked one, and the dial stays where it was |

## 5. Low

| ID | Since | Where | Issue |
|---|---|---|---|
| state-D7 | gap, state-C10 | `Source/MainComponent.cpp:22326` | The Snapshot Scope window stays open on the old columns when a reload changes the order of the channels but not their number (rest of state-C10) |
| state-D8 | older | `Source/Parameters/WFSFileManager.cpp:4589` | Reverb nodes have no place in the one-list rule: nodes added and not stored come back with default settings and positions |
| state-D9 | 74ee42f | `Source/Parameters/ShowFileLists.h:200` | A channel that comes back without hardware is not told |
| state-D10 | older | `Source/Parameters/WFSFileManager.cpp:1619` | A show whose effects.xml is missing opens with default effects and nothing is said; the quit then removes them from system.xml |
| state-D11 | older | `Source/Parameters/WFSFileManager.cpp:1104` | After choosing a new folder and quitting without Store, the next launch says that system.xml and inputs.xml disagree, though there is no inputs.xml |
| state-D12 | 33fd5e2 | `Source/Main.cpp:308` | "No show is opened: there is none at ..." stands in the status bar while a show is open |
| state-D13 | gap, state-C2 | `Documentation/MCP/resources/knowledge_session_concepts.md:36` | Nobody is told that channels added in a session and not stored are dropped at quit |
| audio-D5 | gap, audio-C12 | `spatcore/reverb/ReverbFDNAlgorithmGPU.h:106` | At Start, a reverb on the GPU plays its last 20 to 40 ms of wet sound from before the Stop at full level |
| audio-D6 | older | `Source/MainComponent.cpp:21088` | What was muted or moved while processing was stopped is heard at Start as it was before the Stop: a muted input starts at its old level and fades, a moved one glides in pitch |
| audio-D7 | 4579ee8 | `spatcore/effects/EffectsEngineCore.h:822` | After a Stop and a Start, each effect return misses its first block, the log warns of it, and at buffers up to 128 samples the effects have one block less in hand than before: the first late batch is a hole |
| audio-D8 | older | `Source/DSP/BinauralProcessor.h:423` | The headphones' ORTF mode, the default one, still has no flush-to-zero: after digital silence 64 sources cost its thread half a core instead of 1.5 % |
| audio-D9 | gap, audio-C16 | `Source/DSP/BinauralProcessor.h:388` | After an interruption the headphones stay up to two blocks late; the slow shrink does not work in the case it was made for |
| audio-D10 | 33fd5e2 | `Source/Automation/AutomOtionProcessor.h:846` | In a Shared Position cluster, a recall that holds the position of a member other than the first stops the whole cluster half-way and places nobody |
| audio-D11 | older | `Source/Parameters/WFSFileManager.cpp:2619` | A recall does not win over the movement of an effect return: it is heard away from both places until the movement ends |
| audio-D12 | gap, audio-C35 | `Source/Sampler/SamplerEngine.h:166` | Two pads struck within one device block still cut the sounding cell with a click |
| audio-D13 | 9fd1c8d | `spatcore/binaural/SofaLoader.h:106` | A SOFA file whose delay table is in seconds now plays with no time difference between the ears, and nothing says so |
| pair-D5 | gap, pair-C1 | `Source/MainComponent.cpp:18413` | A launch's late show still replaces the main's show on a backup that has taken over, when processing is off |
| pair-D6 | 33fd5e2 (the missing question) | `Source/Main.cpp:322` | A show double-clicked while the launch waits for its folder opens only at the next look, up to 96 s later, and then over a running engine without the question |
| pair-D7 | 33fd5e2 | `Source/MainComponent.cpp:18485` | `/wfs/pair/keep` sent to both computers within a second of "Two mains" gives the show to the backup |
| pair-D8 | beta78 | `Source/Network/Pair/PairManager.h:224` | Doing what the "same role" alarm says ends in "Two mains!"; so does Backup, None, Backup |
| pair-D9 | beta78 | `Source/Network/Pair/PairLink.h:335` | A computer that is turned away, or a main with two of them, writes to the session log every second or two; the log stops at 10 MB |
| pair-D10 | beta78 | `Source/Network/Pair/PairManager.h:993` | With the backup leading and the main's timeout shorter than the backup's, losing the first of two paths makes two mains |
| pair-D17 | 33fd5e2 | `Source/MainComponent.cpp:20376` | A stereo input patched on its left side only on the main makes the pair say for good that the two shows differ ("audio patch") |
| pair-D18 | gap, pair-C8; 33fd5e2 for the patch | `Source/MainComponent.cpp:17671`, `Source/Network/MCP/MCPServer.cpp:318` | Three kinds of change made at the following computer are put back with no message on its screen |
| pair-D19 | 33fd5e2 | `Source/GradientMap/GradientMapEditor.h:2918` | At the following computer a gradient layer's own values are taken by both, and the screen says "It is put back" |
| pair-D20 | beta78 | `Source/Network/OSCParameterRamper.h` | A timed fade that runs on the main when the backup links stands still on the backup; if the main then dies, the source stays on the way |
| pair-D21 | beta78 | `Source/Parameters/WFSFileManager.cpp:3986` | With the backup on its own patch, its snapshots from the main count as stored under another hardware configuration |
| pair-D22 | older | `Source/GradientMap/GradientMapEditor.h:1440` | The gradient editor can write outside its list when shapes go while the origin handle is dragged |
| network-D4 | older; wrong at once since network-C4 | `Source/Network/OSCQueryServer.cpp:41` | After the UDP receive port is changed, the OSCQuery server goes on giving the old one |
| network-D5 | gap, network-C10 | `Source/Network/OSCMessageRouter.cpp:1723` | Reverb, config and array messages that lack something are still dropped without a word |
| network-D6 | 33fd5e2 | `Source/Network/OSCManager.cpp:2485` | A program that sends the OSC port something the app cannot read fills the session log, five lines a second for as long as it goes on |
| network-D7 | older | `Source/Network/OSCManager.cpp:336` | A TCP receive port that was in use is not opened when it is typed again after it has become free |
| network-D8 | beta76 | `Source/Network/OSCConnection.cpp:374` | A tablet given by a name that stands for two addresses is only ever tried at the first |
| mcp-D2 | 33fd5e2 | `tools/mcp/wfs_codegen_config.py:27` | Asked for the OSC address of the stage, the assistant now finds none, although the app takes nine |
| mcp-D3 | older | `Source/Network/OSCManager.cpp:2506` | The assistant is told that changes made over OSC came "via Unknown" |
| mcp-D4 | older | `spatcore/control/mcp/MCPTierEnforcement.cpp:126` | If the computer's clock is set back while the AI's critical actions are allowed, they stay allowed for that much longer |
| mcp-D5 | older | `Documentation/WFS-UI_input.csv:129` | The assistant is told that a gradient map layer is on by default; it is off |
| mcp-D6 | older | `README.md:162`, `Resources/lang/en.json:3573` | README and help card promise two things about the AI server that the app does not do |
| gui-D5 | older | `Source/gui/MapTab.h:3302` | A finger that holds a source on the Map goes on with another one when channels are moved or deleted or a show is opened |
| gui-D6 | older | `Source/MainComponent.cpp:2820` | When the last effect goes, or the sampler is switched off by a show, the deck leaves the sub-tab on screen |
| gui-D7 | 33fd5e2 | `Source/gui/OutputArrayHelperWindow.cpp:694` | If the Wizard's starting output is deleted while the window is open, it jumps to the first output without a word, and Apply overwrites the first array |
| gui-D8 | older | `Source/gui/MapTab.h:2066` | On the Map, fingers do less than the mouse: three places |
| gui-D9 | older | `Source/gui/MapTab.h:2447` | The second finger's height ignores the origin's height |
| gui-D10 | older | `Source/GradientMap/GradientMapEditor.h:2810` | Choosing another layer on the deck while a corner of a gradient shape is held resizes a shape of that layer |
| gui-D11 | older | `Source/Controllers/DialsAndButtons/pages/InputsTabPages.h:219` | The deck's dial 3 on Inputs > Parameters stays on the other attenuation law when the law is changed anywhere but on the deck |
| build-D1 | 42736b4 | `tools/validation/control-replay/osc_paths_check.py:32` | The new driver `osc_paths_check.py` passes on the very text of build-C3, and never looks at a third of the status bar |
| build-D2 | older | `Plugin/Installer/build-tarball-linux.sh:195` | Uninstall.sh of the DAW plugin archive for Linux reports a removal when nothing was there |
| build-D3 | bbdc32c | `.github/workflows/plugins-ci.yml:15` | A change of the runtime script is not tried before a release |

## 6. Fixes that do not hold, or hold in part

| Finding | What is left | Here |
|---|---|---|
| state-C1 | The Store buttons and `session_save` ask; storing a snapshot does not | state-D3 |
| state-C2 | Right for channels added, deleted and moved; not after a renumbering. The assistant's page does not say that added channels are dropped | state-D1, state-D13 |
| state-C3 | Right at quit, auto-save and Store System; Reload Output Config and Reload System Configuration still bring a deleted output back elsewhere or empty | state-D2, state-D6 |
| state-C7 | The files are offered for an empty folder, not for one that holds an older copy of the show | state-D4 |
| state-C10 | The Scope window closes for a move, not for a reload that changes the order only | state-D7 |
| audio-C12 | The speaker EQ and a reverb on the GPU still play what they held | audio-D2, audio-D5 |
| audio-C15 | Right for a band, not for the whole EQ of a speaker | audio-D1 |
| audio-C16 | The slow shrink never acts after an interruption | audio-D9 |
| audio-C35 | Two pads within one device block still click | audio-D12 |
| pair-C1 | A late show still replaces the main's on a backup that has taken over with processing off | pair-D5 |
| pair-C6 | Right for moves and deletes; not for a renumbering | pair-D16 |
| pair-C8 | Most are refused with a message; a recall the main cannot do, and three other changes, go without one | pair-D15, pair-D18 |
| pair-C12 | Right when the main names its backup; with no address a spare takes the place | pair-D2 |
| pair-C14 | Within a second of "Two mains" the backup still keeps the show | pair-D7 |
| pair-C18 | The values arrive; the tablet and the Inputs tab of the backup do not hear of them | pair-D13 |
| pair-C19 | Import is refused; picking a file that only the backup has is not | pair-D14 |
| pair-C22 | The verdict is right and reaches the log and OSCQuery, not the main's screen | pair-D3 |
| network-C3 | Right in a cluster; not past the limit of the stage | network-D3 |
| network-C6 | **Does not hold.** Only when the set is the first message of the cue | network-D1 |
| network-C10 | Most is refused by name; reverb, config and array messages are still dropped in silence, and text values now do harm | network-D2, network-D5, network-D6 |
| gui-C2 | Right on the Inputs, Outputs and Effects tabs, not on the Map | gui-D1 |
| gui-C9 | Right on the screen and the deck, not on the tablet; and the new limit squashes clusters | gui-D2, gui-D3 |
| gui-C16 | Right for channels that move; a level being typed while another show opens goes into that show. Very rare, no entry of its own | - |
| gui-C19 | Right for Delete; changing the layer on the deck still does it | gui-D10 |
| build-C8 | The bodies of the prompts are right; one prompt and its description still say that deletion is blocked | mcp-D1, mcp-D6 |

## 7. Checked and found right

**The pair**

- 445 random orders of cuts, restarts, freezes and commands, with one or two network paths: the two computers always ended as a linked pair with one sending, or with both saying "Two mains". 120,000 messages in 3000 takeovers: none acted on twice (3456 before the fixes), none lost.
- 497 of the assistant's tools, half at each computer, and three runs of 105 to 143 random edits from both: in step, and the stored folders the same but for what belongs to each computer. No property was found that is mirrored and not compared, or the reverse.
- The two versions of the link refuse each other and say so, both ways round.

**Sound**

- Both CPU algorithms against a straight reference at twelve buffers from 16 to 4096 samples, fixed and random callbacks: the same. Mutes and Output On/Off give no step at any of them. Digital silence costs no more than sound (55.6 % of a core against 58.6 %).
- 32,400 EQ filters from 8 to 192 kHz: none unstable. Two million random trims of an impulse response: never outside the file.
- 360 SOFA files with damaged metadata under the address sanitizer: 194 loaded, 166 refused, no crash and no hang.

**Shows**

- 1600 random sequences of edits, single stores and auto-saves, ended by a quit or a kill, then opened again: without a renumbering, never a question and never two channel lists. The exceptions on hardware are state-D9 and an input both retyped and repatched.
- Store asks for a show that was not opened, at all seven buttons. Full disk, missing folder, no display, a JACK server that goes: as the change log says.

**Network, assistant, plugins**

- The clock set back an hour and forward two, a tablet whose name moves to another address, ports typed and taken back, bundles with parts that cannot be read, undo across shows: as the change log says.
- 378 generated OSC addresses sent with a legal value and read back: all stored where the tool writes. 331 tools at both documented ends and just beyond: accepted and refused as documented.
- The DAW Master with a main whose name is not known, or that hangs at the handshake: goes on with the backup.

**Build**

- The Linux archives installed, upgraded over the old layout and removed, in every combination, from a home folder with spaces. All 35 new texts are in all nine languages with their placeholders. Project files, versions, hashes and the tool manifest agree.
- The red head-tracker run on `main` of 2027-01-01 is a macOS job that was cancelled; its other jobs passed, and all of them passed on the branch 40 minutes before.

**Looked like a defect and was not:** `press_layer_check` fails 2 or 3 of its 21 checks here with a Debug build, on the code of before the fixes as well. With a Release build it passes 21 of 21, which is what its own comment asks for.

## 8. What was run, and what was not

Eight readers, one part of the code each, every finding tried against a program or a running app where that was possible. All three Highs and eight of the Mediums were then run again, and the other Mediums followed in the code; "Second check" in section 9 says which. Lows were seen by their reader only, unless it says otherwise.

Everything ran on Linux, on copies, each run in a network, a home folder and a display of its own.

| Check | Result |
|---|---|
| App (Debug and Release), `spatcore-tests`, `WFSPluginLinkTest` | Build and pass. No first-party warning but the known one in `WindowUtils.h` |
| 14 self-tests (`WFS_TEST_*`), `ENGINE_RECONFIG` on a dummy JACK device (64 in, 64 out) included | Pass |
| `pair_check.py`, 26 cases | Pass |
| `linux_check.py`, 5 cases | Pass |
| The other control-replay drivers | Pass. Parts of `common`, `tracking_protocols_check`, `edge_cases_check` and `network_threads_check` were adapted to Linux in a copy. `mcp_replay` differs from its golden only in the temp folder's path, as before |
| `offline-render --path cpu` and `--path effects` against `linux-gtx1650.json` | The same bit for bit |
| Kernel hashes, spatcore dependencies, Experiments paths, parameter bounds, MCP generator | Pass |

**Only the real machines can check:** Windows and macOS (the installers, the runtime, the device layer, paths with accents), real GPUs (audio-D5 was seen with a made-up backend), real audio interfaces, Stream Deck, Lightpad, Space Mouse, tablets, QLab, Go.dot, a DAW, head trackers, two real computers as a pair, and listening. `midi_snapshot_check` needs Windows and was not run.

**Not covered:** the Metal, HIP and CUDA code beyond its host side, the meaning of the translations, the detached Map window, and shows at full size.

## 9. Details

"Check" is what the reader who found it did. "Second check" is what was done again afterwards, by other means where possible. In the entries on the pair, A is the main and B the backup; a "seat" is the whole show as the main sends it. File and line are those of `be840c2` and `98b8a49`.

### High

#### state-D1: After the inputs were renumbered and the show was not stored whole, the next launch opens it with the inputs on their neighbours' hardware inputs and the last one on none, and nothing is said

`Source/Parameters/ShowFileLists.h:66`, `:126-133`, `:171-218`; `Source/Parameters/WFSFileManager.cpp:556`, `:589`. Since: 74ee42f when the renumbering closes a gap (beta78 refused to open that folder unattended and asked when attended); older when two numbers are swapped.

- **Mechanism:** The new rule compares and joins the lists by number. A renumbering changes which channel a number means, without changing the channel. `keepListsOfSectionFiles` writes the list of inputs.xml (old numbers) and gives each number the session's row for that number, which is now another channel's. What is left over finds its column taken and becomes an empty row. When the set of numbers is the same (a swap), `sameChannels` is true and system.xml gets the new numbers beside the old inputs.xml. In both cases the pair check at the next open finds nothing wrong.
- **Trigger:** Any of the ways to renumber: Arrange > "From file..." > "Take the file's numbers"; the button that fixes the numbers in the question at Reload Snapshot; MCP `input_renumber`. Then quit, or edit the patch, or press Store System Configuration, without Store Complete.
- **Check (app):** Show with inputs 1 2 4 5 6 7 8 on hardware 1 2 4 5 6 7 8, stored. `input_renumber` [1..7], window closed, `--open-last --unattended`: `1:Vocal>1 2:Input 2>2 4:Input 4>5 5:Input 5>6 6:Input 6>7 7:Input 7>8 8:Input 8>NONE`. No warning in the log of that launch. File layer: swap of 1 and 2 gives I1>2, I2>1, `isChannelIdentitySafe` true. Same folder with the system.xml beta78 would have written: not safe, so it asked. In 300 random runs with renumbering among the steps, 48 opened with inputs on other channels' hardware, none with a question.
- **Fix:** Join by channel, not by its present number: remember for each `<Input>` node the number it has in inputs.xml (set at every load and store of inputs.xml), use that number for the session's side in `keepListsOfSectionFiles` and `bringListIntoSystemFile`, and count "same number, other node" as a difference.
- **What could go wrong:** the remembered number must be cleared on import of a foreign file, on a show taken from the pair and on a change of folder. It must not be written into the files. `clusterInputOrder` in the same file is written by number too and needs the same translation.
- **Not verified:** The two GUI ways to renumber were read (`ChannelIdentityGate.h:131`, `:414`), they call the same function.
- **Second check:** Run again with a script of its own, both forms. Gap: stored `4:Input 4>4 ... 8:Input 8>8`, opened again `4:Input 4>5 5>6 6>7 7>8 8>NONE`. Swap of 1 and 2: `Vocal` on hardware 2, `Input 2` on 1. No warning in either log.

#### pair-D11: A sampler edited on one computer of a linked pair goes on playing the old sample at the old level on the other, and both say "same show"

- Where: `Source/MainComponent.cpp:20151-20170` (SamplerStateWatcher looks only at `inputSamplerActive` and `inputSamplerActiveSet`), `:837-863` and `:1142-1167` (the engine is loaded from the Sampler tab's and the assistant's callbacks only), `Source/gui/SamplerSubTab.h:632` (the tab keeps its own copy and follows only the active set).
- Since: beta78 (the mirror). Not in the old audit. pair-C18's fix extended this same watcher and left it out.
- Mechanism: cell file, in/out, offsets and attenuation, and set level, play mode, base and pressure are plain values: the mirror writes them into the other tree. The engine plays its own copy, loaded by `loadChannelCells` / `loadChannelSetFromTree` / `updateCellValues`, which nothing calls for a peer's write. The digest compares trees, so the two agree.
- Trigger: backup linked. On the main load another sample into a cell, or bring a set down. The main dies, a pad is pressed. The other way too: a set's level changed at the backup's screen shows on the main and is not heard.
- Check (both apps processing on JACK, pad touch sent to A, output 3 of each recorded; "in step" yes at every step):

| after | A plays | B plays |
|---|---|---|
| linked | 1000 Hz, -12 dB | 1000 Hz, -12 dB |
| set level -30 dB, at A | 1000 Hz, -42 dB | 1000 Hz, **-12 dB** |
| cell given the 4000 Hz sample, at A | 4000 Hz, -42 dB | **1000 Hz, -12 dB** |
| set level 0 dB, at B | 4000 Hz, **-42 dB** | 4000 Hz, -12 dB |
- What hides it: adding or removing a piece (set, shape) on the main sends a seat that reloads everything, as does reopening the show on the backup.
- Fix: under `Pair::isPeerWrite()` let the watcher queue the slot for any property of a `SamplerCell` or `SamplerSet`; from the timer reload the tab's copy when it shows that input, then `loadChannelCells` if a `samplerCellFile` changed, else `updateCellValues`, then `loadChannelSetFromTree`. Beware: `loadChannelCells` reads the files on the message thread, so not at each step of a drag; and do not write the position from there (the other computer has written and mirrored it), or it goes back up as in pair-D12.
- Not verified: the edit by a real Load dialog (it writes the same properties, `SamplerSubTab.h:1283-1370`). A real click on the Level slider at B was seen to reach A's tree.
- **Second check:** Run again with two linked apps on JACK. Set at -30 dB and a new sample on the main: the main plays 4000 Hz at -42 dB, the backup the old 1000 Hz at -12 dB, "in step" each time. Read: the watcher returns at once for every property but the two that switch the sampler and the set.

#### pair-D12: When a backup links during a show, or a main comes back, a source on another sampler set than in that computer's files jumps to the set's base place on the computer that is sounding

- Where: `Source/MainComponent.cpp:20189` (the base is not written at once under a show load, rightly, but the slot is not marked), `:20094-20103` (`drainSamplerSync` then applies it from the timer, outside every scope), `:16924-17018` (the values-only seat never reaches `handleConfigReloaded`, the only place that clears the queue, `:22447`).
- Since: beta78 by reading; the fix of pair-C20 / network-C6 mended the mirror's path and left the seat's.
- Mechanism: the seat writes position and active set. A tick later the follower writes the set's base over the position. That write has no mark, so the mirror takes it for an operator's edit and sends it up. The leader applies it, its source jumps, and both are then "in step" at the wrong place.
- Trigger: input with its sampler on and two sets; a cue selects set 2, then moves the input. Start (or restart) the backup, whose stored show has set 1. Same when a main is restarted while the backup carries the show. Also when only `inputSamplerActive` differs (read).
- Check: main with set 2 and X 5.0, backup started from its files: main X 5.0 -> **-3.0** (the set's base) 2.8 s after the link, inStep 1 afterwards. A main restarted under a leading backup: the backup, which is sounding, goes 5.0 -> **-3.0** 3.9 s after the main's launch.
- A sweep of all 353 kinds of value through the seat and 352 through the mirror, with no set base away from the position, found no other value that a follower sends back by itself.
- Fix: in the watcher, insert the slot into `samplerBaseApplied` when `Pair::isShowLoad()`: what was read holds the place. Clear `samplerBaseApplied` together with `samplerSyncPending` at `:22447`. Recalls without a position are handled by `handleConfigReloaded` (`ifSetChanged`) and are not touched by this.
- **Second check:** Run again with two linked apps: main alone at set 2, X 5.0; the backup is started; 1.1 s later the **main** is at X -3.0, and both say "same show" a second after that.

### Medium

#### state-D2: Reload Output Config after deleting a speaker brings it back on another hardware output, says only "Output configuration loaded", and the auto-save then makes it permanent

`Source/Parameters/WFSFileManager.cpp:4535-4575` (`:4569`), `:4392-4398`, `:614-617`. Since: gap; the change log says "A deleted output came back on another hardware output" is fixed.

- **Mechanism:** The merge appends the output and `normalizeOutputPatchRows` gives it the next free column. outputs.xml has no fingerprint as inputs.xml has, system.xml on disk still has its row, and nobody looks there. `noteListsThatDiffer` returns at once outside a complete load. The lists agree again, so the next auto-save writes the wrong row.
- **Trigger:** Interface with more outputs than the show uses (64-channel Dante or MADI). Delete output 5 of 16, change your mind, hold Reload Output Config. Import and Reload Backup take the same path.
- **Check (app, real button, 64 outputs):** `5:Output 5>17`, status bar "Output configuration loaded."; after quit and `--open-last` still 17. On a 16-output device it is right by luck.
- **Inputs, smaller:** Reload Input Config takes the hardware of inputs.xml, which is older than system.xml when the input was repatched since the last Store Input Config. File layer: input 5 repatched to 20 (auto-saved), deleted, reloaded: on 5. If its hardware input is taken meanwhile it goes to the next free one (3 > 7) instead of none.
- **Fix:** When the project's own outputs.xml or inputs.xml is read on its own, give a channel that comes back the row system.xml on disk has for it, if its hardware is free; then the fingerprint; then none for an input. Show the `listsDiffer` note outside complete loads as well.
- **What could go wrong:** only for the project's own file. For an imported file the numbers mean other channels.
- **Second check:** Read: `noteListsThatDiffer` returns when no complete load is under way, and nothing looks at the row system.xml still has.

#### state-D3: A snapshot stored or updated right after launch, before the show is opened, replaces the scene with the empty default session, and nobody asks

`Source/gui/snapshots/SnapshotSession.h:212` (store), `:361` (update), `:777`, `:784` (MCP); `Source/MainComponent.cpp:3004` (OSC). Since: older; the fix of state-C1 stops at the six section files.

- **Mechanism:** The folder of the last show is selected, so its snapshots are listed and armed, while memory holds the defaults. No snapshot path asks `isUnopenedShowInFolder()`.
- **Trigger:** Plain launch, then Update Snapshot on a scene, `/wfs/input/snapshot/store "Scene 1"` from QLab, or an assistant's `snapshot_store` / `snapshot_update`. The assistant's `session_save` is refused in the same state, which makes the gap easy to fall into.
- **Check (app):** Scene 1 stored from the opened show: `Vocal, Input 2, ...`. Plain launch: `session_save` refused, `snapshot_store "Scene 1"` accepted, file then holds `Mono 1 ... Mono 8`. One copy is in `backups/snapshots/`. The button and OSC were read.
- **Fix:** The question of `StoreGuard` for the two buttons, a refusal with the reason for MCP, a log line and a status message for OSC.
- **What could go wrong:** with a linked backup computer the flag is also true where the show came from the main. Ask only when the name exists already, or new scenes of a fresh session would be blocked.
- **Second check:** Run again over MCP: `session_save` refused, `snapshot_store "Scene 1"` accepted, the eight names in the file replaced by `Mono 1` to `Mono 8`.

#### state-D4: A show stored a second time onto the USB stick takes none of the new or changed snapshots, impulse responses and samples, and nothing says so

`Source/gui/ShowFilesCopy.h:131`. Since: 33fd5e2 (the offer), older (the loss).

- **Mechanism:** The offer is skipped when the chosen folder has section files (`hasSectionFiles (to)`). The question at the Store speaks of the show in the folder, not of its media. What is there stays as old as it was.
- **Trigger:** Save the show to a stick (offer, copy, Store). Work on. Choose the same folder again, Store, "Replace it". At the venue the cues recall the old scenes.
- **Check (file layer, real `ShowFilesCopy::offer`):** folder changed at once, nothing said, store asked, stored. On the stick: new `ir/hall.wav` missing, new "Scene 2" missing, "Scene 1" still the old one.
- **Fix:** In that case list `missing (from, to, {})` and ask the same question with the count, naming that files of the same name are replaced.
- **What could go wrong:** the folder may hold another show; its snapshots of the same name must not be replaced without a copy in `backups/snapshots`.
- **Not verified:** not driven through the folder chooser.
- **Second check:** Read: the offer returns at once when the chosen folder has section files.

#### state-D5: Looking at a backup with Reload Complete Config. Backup and quitting without Store leaves a show that is half the backup: old patch and system settings under the new inputs, and an input without hardware

`Source/Parameters/WFSFileManager.cpp:833` (`systemConfigSynced = true`), `:1084`, `:556`. Since: the mix is older; that it opens without a word when the lists differ is 74ee42f (beta78 asked).

- **Mechanism:** A backup load marks memory as the folder's own, so the exit save writes the backup's system.xml over the present one while the other five files stay as they were. With the lists kept, the channel the backup did not know gets its row from disk, and loses it when the backup uses that hardware.
- **Trigger:** Store the show, press Reload Complete Config. Backup to compare, close the app.
- **Check (app, real button):** stored: `1:Vocal>20 ... 9:Mono 9>1`. Backup loaded, app closed, `--open-last --unattended`: `1:Vocal>1 ... 9:Mono 9>NONE`, no warning.
- **Fix:** After a backup load treat the folder as held (`holdAutoSaves()`) until the operator stores, and say in the status bar "store it to keep it". A patch edit made after the load may end the hold.
- **What could go wrong:** with a hold that never ends, patch edits made on a restored backup are lost at quit; say that in the log. Import System Configuration has the same shape but is a deliberate act.
- **Second check:** Read: the backup load sets `systemConfigSynced = true`, which is what lets the save at exit through.

#### state-D6: Reload System Configuration brings a deleted speaker back with default settings on its old hardware output, and removes one that was added, with no question and no word

`Source/Parameters/WFSFileManager.cpp:4259` (`applyOutputChannelInventory`), `:4287` (`applyEffectChannelInventory`), `Source/gui/ChannelIdentityGate.h:196`. Since: 74ee42f makes it the rule (system.xml always keeps the list of outputs.xml); before, an auto-save had already written the session's list.

- **Mechanism:** The gate compares the inputs only. For outputs and effects the list of the file is applied: missing ones are made from the template (position 0/0/0, no array, no EQ), extra ones are deleted with their settings. outputs.xml is not read.
- **Trigger:** Delete output 3, add one, edit the patch. Then hold Reload System Configuration to take back a stage change.
- **Check (file layer):** session `1 2 4 5 6 7`, after the reload `1 2 3 4 5 6`, output 3 named "Output 3" at x = 0.0 (stored: 4.25) on hardware 3, output 7 gone. The same with an effect ("Effect 1" for "F1"). Not pressed in the app; the button calls the same `loadSystemConfig()`.
- **Fix:** In a system load on its own, when outputs or effects differ, ask as for the inputs, or read the missing ones' settings from the section file beside it.
- **What could go wrong:** a complete load goes through the same function and must stay without a question.
- **Second check:** Read: the inventories of outputs and effects are applied with no comparison; only the inputs have the gate.

#### audio-D1: Switching the whole EQ of a speaker off and on again still plays a burst of old sound; the fix of audio-C15 is never reached in the app

`spatcore/dsp/OutputEQProcessor.h:103`, `spatcore/dsp/MultiChannelEQBank.h:173-188`. Since: the fix 4579ee8 (the fault itself is older).
- **Mechanism:** the fix clears a channel's filters in `MultiChannelEQBank::processChannel()` when it was disabled in the block before, which it learns by being called for the disabled channel (`ran = 0`). But `OutputEQProcessor::processBlock()`, the only caller in the app, leaves out disabled channels before it (`if (! bank.isChannelEnabled (c)) continue;`). `ran` stays 1 and the filters go on with what they held. Shape 0, which would reset a band, is not seen either: it is only taken inside processChannel(). The new test (SpatcoreTests.cpp:704) drives the bank directly and so passes.
- **Trigger:** the EQ switch of an output (screen, `/wfs/output/EQenable`, MCP, deck), off while there is sound, on again later. This is the trigger the old finding named, and its "Before fixing" warned of this very case.
- **Check:** (a) the real OutputEQProcessor, low cut 80 Hz, tone at 90 Hz, off, 1 s of silence, on: peak 0.77 for a tone of 1.0; switching the band instead: 0. (b) Running app, 90 Hz at -14 dBFS at the speaker, `/wfs/output/EQenable 2 0`, tone off, 2 s, `EQenable 2 1`: -19.3, -19.3 and -27.1 dBFS out of silence in three tries; the output whose band was switched: exact silence.
- **Fix:** take the two lines out of OutputEQProcessor::processBlock(); processChannel() leaves a disabled channel alone by itself. Tried in a copy: 0 in all three cases. Nothing else changes, a disabled channel is still untouched. A test should go through OutputEQProcessor.
- **Second check:** Run again with a program of its own over the real `OutputEQProcessor`: whole EQ off and on gives -3 to +7 dBFS out of silence for a tone at 0 dBFS, by the shape; the same with only the band switched is exact silence.

#### audio-D2: Start still plays a burst of what sounded at the last Stop on every speaker that has an EQ

`Source/MainComponent.cpp:21005-21035` (clearHeldSound). Since: the fix ea44996/4579ee8 of audio-C12 leaves it out.
- **Mechanism:** clearHeldSound() empties the workers, the effect returns, the reverb, its return lines and the feed, but not `outputEQProcessor`. Its filters keep their last samples through the stop and ring out into the silence of the next Start. The change log says "Start no longer plays what sounded at the last Stop".
- **Trigger:** any speaker with its EQ on (low cut on the tops, shelves, peaks: usual), Stop while there is sound, Start later.
- **Check:** running app, 90 Hz at about -8 dBFS, Stop, tone off, 2 s, Start with silent inputs. Outputs without EQ: exact silence. With a low cut at 80 Hz: -7.7 dBFS (28 ms). Peak 100 Hz, Q 4, +6 dB: -12.2 dBFS (183 ms). High cut 8 kHz: -17.5 dBFS. Program, worst of 40 stops: -4.8 (low cut) to -9.9 dBFS.
- **Fix:** `outputEQProcessor.reset();` in clearHeldSound(): the callback is held out there, and reset() keeps the coefficients. With it the program gives exact silence for all shapes. It covers a change of algorithm during processing too (stopProcessingForConfigurationChange() calls the same function).
- **Second check:** Same program, the EQ left alone between two blocks as a stop does: the same bursts, for low cut, shelf, peak and high cut. `clearHeldSound()` does not name `outputEQProcessor` (read).

#### audio-D3: On both CPU algorithms, at device buffers under 10 ms, a source that is moved at once (cue, snapshot, OSC, typed value) clicks on every speaker; with Output Buffer the clicks are as loud as the sound

`spatcore/wfs/InputBufferProcessor.h:132`, `spatcore/wfs/OutputBufferProcessor.h:149`, `spatcore/dsp/DelayTargetSmoother.h:170-190`. Since: older; no audit lists it.
- **Mechanism:** the smoother's transition formula is continuous only when the ramp before has run for its whole window (10 ms). The callback gives the direct delay a new value every block, so at 32 to 256 samples (to 512 at 96 kHz) each ramp is cut short, and the smoothed delay jumps by up to (half the window) x (change of slope). `observe()` has the correction (it works out `currentSlope_` from where the output stands), but only `if (maxRampSamples_ > 0)`. The reflection got a longest ramp with audio-C26 and is right now; the direct delay, which the class comment says needs none because its targets are "a dense series already", did not. Output Buffer writes ahead of the read position: a delay that jumps by a sample or more leaves a hole or writes a cell twice. The GPU kernels ramp linearly over the block and are not affected.
- **Trigger:** CPU Input Buffer (the default) or Output Buffer, buffer 32 to 256 at 44.1/48 kHz, any move that is not a slow drag. Also, much weaker, each 50 Hz step of a drag.
- **Check:** (a) smoother alone, 10 ms step behind the callback's one-pole: the delay jumps by 4.7 samples from one sample to the next at 32 and 64, 6.7 at 128, 5.2 at 256; 0.18 at 512; 0.08 with a longest ramp. (b) Real workers, 100 Hz tone of 1.0, largest step between two samples (tone alone 0.013) and peak above 1 kHz:

  | move, buffer | Input Buffer | Output Buffer | the same with a longest ramp, IB / OB |
  |---|---|---|---|
  | 1 m, 64 | 0.018, -48 dB | **0.97, -4 dB** | 0.013, -89 dB / 0.024, -37 dB |
  | 1 m, 128 | 0.038, -35 dB | 0.29, -15 dB | 0.013, -88 dB / 0.026, -36 dB |
  | 6.9 m, 128 | 0.18, -19 dB | 0.92, -1 dB | 0.013, -71 dB / 0.15, -19 dB |
  | 6.9 m, 512 | 0.013, -86 dB | 0.32, -13 dB | no change |
  | drag 1 m/s, 64 | 0.013, -81 dB | 0.028, -35 dB | 0.013, -91 dB / 0.014, -50 dB |

  (c) Running app, buffer 128, one OSC message moving input 1 by 3 m, 8 speakers recorded, step as a share of the tone's peak, 0.013 standing still: Input Buffer up to 0.052 on all speakers, Output Buffer 0.32 to 1.24 on all speakers at each of six moves.
- **Fix:** give `smootherDirect` the longest ramp too: `s.prepare (windowSamples, DelayTargetSmoother::longestRamp (sampleRate))` in both workers (that is what the last columns were measured with). To watch: the CPU offline-render baselines with moving sources at blocks under 480 change; at device blocks above 100 ms the longest ramp has to be at least one device block; the class comment ("The WFS processors do not") has to follow. What Output Buffer still shows after the fix (-19 dB for 7 m) is its way of writing a moving delay and is there at every buffer size.
- **Not verified:** not listened to. 96 kHz and real music not measured.
- **Second check:** Run again on the smoother alone: the delay jumps by 3.4, 5.8, 8.1 and 6.2 samples between two samples at buffers of 32, 64, 128 and 256, and by 0.1 with the longest ramp the reflection has.

#### audio-D4: The return of an AutomOtion movement clicks: its 50 ms fade out and in goes in steps of 40 % of the signal, at every buffer size and with every algorithm

`Source/MainComponent.cpp:24105-24150` (getNextAudioBlock), `Source/Automation/AutomOtionProcessor.h:1199-1245`. Since: older; the neighbour of audio-C6 that its fix did not reach.
- **Mechanism:** the fade is worked out by the 50 Hz tick: 1, 0.6, 0.2, 0, then 0, 0.4, 0.8, 1. The callback multiplies whole blocks of the input's row with the value of the moment, so the level jumps five times by up to 0.4 between two samples. This is before the renderers, so the GPU algorithms, the reverb sends, the effect sends and the headphones get it too. Effect returns go the same way (:24137-24149), and always return.
- **Trigger:** a movement with Return (Stay/Return) on an input that sounds; every effect movement.
- **Check:** running app, 480 samples, 87 Hz tone on input 1, movement of 0.3 m in 0.3 s with Return, four times, 4 speakers recorded. Level per 20 ms at the return: 0.208, 0.123, 0.041, 0, 0, 0.086, 0.168, 0.206. Largest step between two samples as a share of the tone's peak: 0.21 to 0.34 on every speaker at every return, 0.011 standing still. (audio-C6 was 0.19 at 512 samples. A 100 Hz tone at 480 samples hides it: each block then starts at a zero crossing.)
- **Fix:** let the callback ramp per sample to the value of the tick over 20 ms, one juce::SmoothedValue per input and effect (`reset (sampleRate, 0.02)`, `setTargetValue (getReturnGain (ch))`), for both raw rows of a stereo channel with the same ramp. The ramp arrives one tick later: the snap of the position has to wait one tick more at 0, or it is heard at 0.2 of the level. A ramp over one callback only is not enough at small buffers.
- **Not verified:** effect movements were read, not run.
- **Second check:** Read: 50 ms in steps of 20 ms is 1, 0.6, 0.2, 0, and each value goes over a whole block.

#### pair-D1: With the backup and a spare both named on the main, switching the spare on makes all three computers send, and the link changes hands every second

`Source/Network/Pair/PairLink.h:502` (`lookForAnother`). Since 33fd5e2.
- **Mechanism:** a linked main looks at its listener every 100 ms and takes any connection from an address in its list, also while the link it has is healthy. The spare dials once a second. The backup's connection is closed for it, the backup redials at once, is on the list too, and throws the spare out. Each loses "its main" and takes over.
- **Trigger:** Network tab, Redundancy, on the main: "Backup's address" = `10.9.1.2 10.9.1.3` (the field takes several). Main and backup linked. Switch on the third computer, set as Backup with the main's address.
- **Check:** ran, 20 s after the spare came on. New: main `bothSending`, 42 changes of state; backup `alone`, 21; spare `bothSending`, 22. Old headers: main leading, backup following, spare waiting; main and backup did not change once. So a set-up that worked in beta78 breaks with the update.
- **Fix:** take a connection from another address than the linked one only when the link there is silent. Tried in a copy (`fix/`, silent for 0.9 of the timeout): main and backup did not change once here, three two-path runs keep their seats, 111 fuzz episodes good.
- **What could go wrong with it:** timeouts are per computer. With main 3 s and backup 1 s, the backup gives up first and its second path would be turned away (the 300 ms of today serve that). The sound way is to tell computers apart and not addresses: a number drawn at launch, at the end of the hello (additive), and the timeout beside it.
- **Second check:** Run again with the reader's program, the headers of now beside those of beta78. Now: 42 changes of state on the main in 20 s, all three sending. Beta78: no change on main or backup, the spare waits.

#### pair-D2: With no address on the main, a third computer set as its backup takes the real backup's place after 0.3 s of silence or a restart; then the main shows all is well while the real backup sends too, or waits for good

`PairLink.h:494`, `:502` (`named.isEmpty() && silent`, 300 ms), `:454-460` (`rankOf`), `run()` after the 300 ms wait. The hiccup part since 33fd5e2; the restart part is what is left of pair-C12.
- **Mechanism:** (a) a silence of 300 ms is taken for a lost link, although the link is only given up after the timeout (1 s by default, up to 30 s). The spare's next dial replaces the connection. The backup's redial is then "another computer is linked already", for good: it takes over. (b) After a restart of the backup the main prefers "the computer it was linked to" only among connections that wait at the same moment; the spare dials every second and is there first.
- **Trigger:** main with an empty "Backup's address" (the default), a spare still set as Backup of the same main. A network hiccup of 0.7 s, or the backup restarted, or its cable out for 5 s.
- **Check:** ran.
  - about 0.7 s of lost packets: new 5 of 7 "main leading / backup alone, not linked / spare following"; old 6 of 7 unharmed, 1 of 7 two mains (with the alarm).
  - backup restarted after 2 s: 15 s later the backup is `waiting`, its connection refused, the main linked to the spare.
  - cable out 5 s: 20 s later the main is `leading`, alarm empty (green); the backup is `alone`: "The other computer is lost. This one is sending."
- **Effect:** after a hiccup or a cable, both send to QLab, Go.dot and the tablets, and no "Two mains" alarm can come, since the two are not linked. After a restart, the real backup protects nothing. The refusal is only in the main's log.
- **Fix:** the same as pair-D1 for (a): prototype 7 of 7 unharmed. For (b), not tried: after a break, for some 30 s take only the computer that was linked, then anybody. Also show on the screen that a computer was turned away.
- **What could go wrong with it:** a replacement backup waits those 30 s; the backup's second path must still count as the same computer (the address of `/pair/ports`, or the number in the hello).
- **Second check:** Read: with no address named, 300 ms without a frame is enough for any caller to replace the link.

#### pair-D3: A backup that is silent for want of an audio device is shown in green on the main's screen

`Source/gui/RedundancyPanel.h` (`PairText::seat`, `step`, `alarm`: no text for it), `Source/MainComponent.cpp:17915` (`processingRefused` is only logged), `PairManager.h:163` (`peerProcessing`, read by nothing on the screen). Rest of pair-C22, whose fix was to "show it on the main". The change log says "A backup that lost its audio device says so."
- **Trigger:** backup without its interface, main processing.
- **Check:** ran, two real apps, the backup with no audio device. Main: `state leading, alarm '', peerProcessing 'no'`, log "processing did not start on the other computer: no audio device is open". The texts of the status bar, banner and section come from `seat`, `step` and `alarm`, none of which knows it (read; the main's window itself was not photographed). The backup's own bar shows "Processing is on, but no audio device is open" as a passing message beside a green "Backup - following" (screenshot).
- **Effect:** the operator at the main learns it when the main fails.
- **Fix:** an alarm kind when this computer leads, processes, and `peerProcessing` has been 0 for about 5 s (a start takes 2.5 s and more).
- **What could go wrong with it:** a backup whose processing was stopped there on purpose would raise it too: word it "does not process", and give the reason of `processingRefused` when there is one.
- **Not verified:** a device that goes while processing runs (by reading: the verdict turns to 0, and no refusal is sent).
- **Second check:** Read: no alarm kind for it; `peerProcessing` reaches OSCQuery only.

#### pair-D4: The second network path does not work when the main names only one address of its backup, and nothing says so beforehand

`PairLink.h:454-460`, `:502`; text `redundancy.help.peersOfBackup` (Resources/lang/en.json:3781). Older; the help text was part of the fix proposed for pair-C9.
- **Mechanism:** the help of the backup's field says "Two addresses separated by a space for two network paths". The help of the main's field says "IP address of the backup computer. With an address here, only that computer may link to this one". The backup comes from another address on its second path, and is refused as a stranger.
- **Trigger:** backup with `10.9.1.1 10.9.2.1`, main with `10.9.1.2`. Cut the first path.
- **Check:** ran,: 4 to 5 s later main and backup are both `alone` and sending, not linked; main's log "a connection from 10.9.2.2 is refused, it is not the backup's address". With both addresses, or none, the seats are kept.
- **Fix:** say in the main's help text that both addresses of the backup belong there. Better: take a second address the backup has told of.
- **Not verified:** the README was searched for "two network paths" and has nothing; the other languages were not read.
- **Second check:** Read: the help text of the main's field asks for one address, that of the backup's field for two.

#### pair-D13: After a takeover the tablet is told that no pad has an input, and the backup's Inputs tab has no Sampler switch and no Sampler page, when the sampler was set up on the main while linked

- Where: `Source/MainComponent.cpp:20157-20168` (`lightpadZoneId` is not looked at; only `applySamplerControllerMode` is called), `Source/Network/OSCManager.cpp:6903-6931` (the dump uses `cachedPadConfig`), `Source/gui/InputsTab.h:984` (`setSamplerMasterEnabled` is called from the screen and from a reload only).
- Since: the fix of pair-C18, which carries the values and not what is made from them.
- Trigger: link; on the main choose Sampler: Remote, then give inputs their pads; the main dies.
- Check: a mock tablet on each side. Zones 0 and 2 given to inputs 1 and 3 at A: A tells its tablet {0: 1, 2: 3}. A killed: B's dump says zone 0 -> 0, 2 -> 0, all grey, although its own tree has the zones. Screenshots `out/t8_inputs_99.png` (main: "Sampler: OFF" button in the Inputs header) and `out/t8_inputs_98.png` (backup: no such button, no Sampler page), in step.
- Also by reading: a zone given at the follower's screen changes the main's tree and its tablet is not told; a Lightpad on the other computer keeps its old assignment (`assignZones` is not called).
- Fix: under a peer's write also watch `lightpadZoneId` and call `resendRemotePadConfig()` and `assignZones (buildZoneToInputMap())`; for the switch and the mode do what the callback at `:563-574` does (`setSamplerMasterEnabled`, mode 0 when the sampler is off).
- Not verified: what the real tablet does with a touch on a pad it was told has no input. The backup's processor itself would take the touch.
- **Second check:** Read: `lightpadZoneId` is not among the properties the watcher looks at, and the dump to a tablet takes `cachedPadConfig`.

#### pair-D14: An impulse response picked from the list at the following computer, and present only there, takes the main's IR reverb out without a word

- Where: `Source/gui/ReverbTab.h:4499-4522`; the guard is on the import only (`:4555`).
- Since: beta78; the fix of pair-C19 covers the Import entry only.
- Trigger: the backup's `ir/` folder holds a file the main's does not (prepared at home, or imported while the backup was alone). Choose it in the Reverb tab of the backup.
- Check: both processing, IR algorithm with `old.wav`. `reverbIRfile` set to `hall.wav` at B, as the list does: A logs `Reverb IR "hall.wav" not loaded: the file does not exist` (the loader then calls `unloadIR()`, `Source/DSP/ReverbIRLoader.h:118-123`). A: peerShowMatch yes, no alarm. B: showMatch 1, inStep 1, nothing logged.
- Fix: at the follower, refuse a name that is not in the leader's media list (`pairMediaTheirs`), with the same message. Better on both sides: the leader says so when a file its own show names is missing on it.
- Not verified: the output level was not measured.
- **Second check:** Read: a file chosen from the list is written at once; only the last entry, Import, goes through the check.

#### pair-D15: A snapshot recalled at the following computer that the main does not have does nothing, and the backup says that it was recalled for both

- Where: `Source/MainComponent.cpp:18005-18030`, `:18379-18400`.
- Since: the fix of pair-C8. Before, the recall at least moved the values.
- Trigger: a snapshot that is only in the backup's folder (the app keeps those on purpose: "1 snapshot(s) are in this computer's show and not in the other's: left as they are"), or two show folders with different names. Long press Reload Snapshot on the backup, or play its MIDI note there.
- Check: real long press. Backup's status bar: "Snapshot HomeScene: asked of the computer that sends, which recalls it for both." Main's: "Snapshot 'HomeScene' not found." Nothing moves. With a stand-in: nothing comes back for a missing snapshot; for another folder name the main has only a log line. The export command answers both cases through `say`; the recall does not.
- Fix: answer with `/pair/cmd say` as `pairExportForTheOther` does (missing file, other folder, failed recall). With other folder names, or a file the main lacks, the follower knows it beforehand and could say "not recalled" itself.
- **Second check:** Read: the main logs "not recalled" for another folder name and answers nothing; the backup has said "recalls it for both" already.

#### pair-D16: With the backup on its own patch, renumbering inputs on the main leaves the backup's inputs on other hardware inputs, and both say "same show"

- Where: `Source/Parameters/WFSValueTreeState.cpp:4003ff` (rows follow the channel's number), `Source/MainComponent.cpp:16927-17016`.
- Since: beta78; neighbour of pair-C6.
- Mechanism: a renumbering arrives as other channels. The rows go by number, so channels that exchange numbers exchange hardware inputs, and new numbers count as new channels and get the next free hardware inputs.
- Trigger: `pairTakePatch` off (the setting for different interfaces); on the main give inputs other numbers in the identity dialog or with `input_renumber`.
- Check: stand-in main, backup with inputs 1..8 on 1, 42, 41, 4, 5, 6, 7, 8. Numbers 1 and 2 exchanged, channels in place: the first channel is now on 42, the second on 1. Numbers 11..18: inputs on **43..50**. Log: "taken whole", no warning.
- Fix: when the incoming list has the same length and the same kinds in the same order, and only numbers differ, keep the rows by place. Otherwise say on the screen which inputs of an own patch were given new hardware. A delete and a create at the same place look like a renumbering, so the message is wanted in both cases.
- Not verified: the renumbering itself on a real main (the tool needs the operator's gate); the show sent was the app's own with other `id`s.
- **Second check:** Read: `applyInputChannelInventory` keeps or makes channels by number, and a row goes with its number. The same cause as state-D1.

#### network-D1: A cue that sends any other setting before the sampler set still loses its position: the input goes to the set's base place

- **Where:** `Source/Network/OSCManager.cpp:3861-3869` (samplerSet by plain `callAsync`), `:3275` and `:3294` (settings and positions join an open batch), `Source/Network/QLabCueBuilder.h:288-305` (settings first, position last).
- **Since:** older; the fix of network-C6 (33fd5e2) covers only a set that is the first message.
- **Mechanism:** the first setting opens a batch and posts it. `samplerSet` is posted after it. The position then joins the batch that is already posted, so it is applied before the set, and the set's base is written over it. Mute macros, movement transports and snapshot recalls use `runInArrivalOrder`, which closes the batch first.
- **Trigger:** the app's own QLab or Go.dot export of a snapshot that changes the set: settings, set, position, all at once. The change log says "a cue that sends a set and a position together keeps the position".
- **Check (real app, 20 tries each):** set then position: kept 20. One setting before the set: **0**; three or nine before: **0**. One setting before, in one bundle: 0; 0.2 ms apart: 1; 1 ms: 9; 3 ms: 7; 8 ms: 20. Control: the set alone moves the input to its base.
- **Fix, tried:** `runInArrivalOrder` instead of `callAsync` at line 3869: 20 of 20 in all five cases.
- **Not verified:** from QLab itself.
- **Second check:** Run again with a script of its own: set then position, kept 12 of 12; one setting before the set, 0 of 12. **Wider than the reader found: a setting of any other input before the set is enough** (0 of 12), so nearly every exported cue that holds a set and a position is hit.

#### network-D2: A cluster message whose values are sent as text now moves the whole cluster to the centre, or collapses it to one point; before the fix it did nothing

- **Where:** `Source/Network/OSCMessageRouter.cpp:1125` (extractInt), `:2562-2564`, `:2595-2596`, `:2372-2374`; `Source/Network/OSCManager.cpp:4846`, `:4970`.
- **Since:** 33fd5e2, the fix of network-C10.
- **Mechanism:** extractInt() now reads a channel sent as text. The values next to it are still read by extractFloat(), which gives 0 for text. These messages used to be refused because the cluster came out as 0. Now they are valid, with 0 as every value.
- **Trigger:** the one the fix was made for: a QLab, Companion or script cue with all arguments quoted. The change log (line 682) even says that QLab sends unquoted arguments as text; if that is so for a version in use, every plain `/cluster/...` cue from it is hit.
- **Check (ran):** cluster 1 at (2,2) (4,2) (3,4).
  - `/cluster/positionXY "1" "1.0" "3.0"` -> (0,0) (2,0) (1,2).
  - `/cluster/scale "1" "1.2"` -> all three at (3.0, 2.667). Nothing in the log.
  - `/remoteInput/positionXY "5" "1.5" "2.5"` -> (0,0).
  - `/cluster/move`, `/cluster/rotation`, `/cluster/scaleRotation`, `/arrayAdjust/attenuation "1" "inc" "-3"`, `/remoteInput/attenuation "1" "dec" "3"`: nothing happens, no word.
  - Older, same cause: `/adm/obj/1/gain "0.5"` -> -92 dB, the source goes silent.
- **Fix:** read the values of the cluster, remote, array and ADM parsers with extractFloatLenient(), and refuse text that is not a number (it also gives 0). Careful: the second argument of `/arrayAdjust/` and `/remoteInput/` may be "inc"/"dec", and `/adm/obj/N/name` and inputName are text.
- **Not verified:** what a real QLab sends for unquoted numbers. That the old code refused them is read from the diff, not run.
- **Second check:** Run again with a script of its own, same results: members at (2,2) (4,2) (3,4) go to (0,0) (2,0) (1,2) with text, to (1,3) (3,3) (2,5) with numbers. New here: the cluster as a number and only the values as text did this before the fix too.

#### network-D3: A tablet that drags an input past the limit still shows it in the wrong place (network-C3 does not hold for this third of it)

- **Where:** `Source/Network/OSCManager.cpp:1672-1685` (noted only when the stored value changes), `:2122-2136` (sent 250 ms after the last change).
- **Since:** 33fd5e2; the fault itself is older. Change log line 74: "Tablets are told where an input really went when the show held it back".
- **Mechanism:** the input is put on the list by valueTreePropertyChanged. Once it stands at the limit, further drag messages store the same value, so nothing fires. The 250 ms run out while the finger is still moving, the correction arrives under it, and the end of the drag brings no other. An input that is at the limit already is never noted at all.
- **Trigger:** drag an input straight off the edge of the stage for more than about half a second, or push one that is at the edge further out; the height likewise.
- **Check (ran, two mock tablets, stage limit x = 6, z = 8):**
  - Drag from 4 to 13.9 at constant y: told (6, 2) at 1.0 s while it was sending 8.9; nothing after the finger went. Tablet's last place 13.9, stored 6.
  - Again from the limit, and a tap at (9, 2): told nothing.
  - Height to 13.4: told 8.0 at 0.8 s, nothing after.
  - With 1 cm of jitter in y: told once after the end, right. With a 3 m distance limit: told during the drag only.
- **Fix:** note the input, and restart the 250 ms, when a position message of that tablet arrives, not when the tree changes. What could go wrong: one correction per drag that was not limited too (harmless, `two_tablets_check.py` expects exactly one).
- **Not verified:** whether WFS Control limits the finger by itself (another repository).
- **Second check:** Read: the place is noted in the tree's own callback, which does not come for a value that is stored already.

#### mcp-D1: The help card says that deleting snapshots and changing channel counts is blocked for the AI until the operator allows it; with the gate closed the AI deletes both, and neither can be undone

- **Where:** `Resources/lang/en.json:3573` (help.mcp.body, and the 16 translations), `README.md:171`, `spatcore/control/mcp/MCPPromptRegistry.cpp:117` and `:247`, `Documentation/MCP/prompts/MCP_PROMPTS.md:158`; against `Source/Network/MCP/tools/SnapshotTools.h:243` (snapshot_delete, tier 2) and `ChannelLifecycleTools.h:591`, `:667` (create, delete, tier 2).
- **Since:** older; the sentence was edited for build-C9 (10 to 5 minutes) and its other half left.
- **Mechanism:** "AI critical actions: blocked" stops tier 3 only. Deleting a snapshot and deleting or adding one channel are tier 2: the app gives the assistant a token, and the assistant sends it back. Only the counts typed as a whole (`system_i_o_set_*_channels`) are tier 3. The third example, "resetting DSP", has no tool. A deleted snapshot file has no copy (`WFSFileManager.cpp:1767`, deleteFile, no backup).
- **Trigger:** Processing stopped, gate closed. The operator, who has read the card, asks an assistant to tidy the snapshots (the prompt `snapshot_management` has an "organize" intent).
- **Check (ran):** gate closed. `snapshot_store "Act 1"`, then `snapshot_delete`: awaiting_confirmation with token, second call deletes, `snapshots/inputs` is empty. `input_delete 8`: 8 to 7 inputs. Undo: "Nothing that can be undone. Not undoable: Deleted input channel 8 ...; Deleted snapshot "Act 1" ...". In the same session `system_i_o_set_input_channels`: "Critical AI actions are blocked".
- **Why not Low:** only a text is wrong, and most AI clients ask before each call; but the text is the promise by which an operator decides to leave the assistant on.
- **Fix:** Decide which is meant. Either make snapshot_delete (and the `*_delete` tools) tier 3, as the prompts say, or write what is true: "changing the channel counts as a whole, the network ports and the master level are blocked; deleting a channel or a snapshot asks the assistant for a confirmation". Raising the tier changes `mcp_replay`/`mcp_coverage` and the workflow of assistants that delete channels now.
- **Not verified:** how a given client (Claude Desktop) presents the confirmation.
- **Second check:** Read: `snapshot_delete` and the delete tools are tier 2; README and help card say blocked.

#### gui-D1: On the Map tab the Stream Deck goes on with the old place after inputs are moved or deleted or another show is opened: its page still says "Input 1" and its dials move another source

`Source/MainComponent.cpp:20114` (refreshDeckIfMoved), `Source/gui/MapTab.h:5369`, `:5381`, `Source/Controllers/DialsAndButtons/pages/MapTabPages.h:252`. Since: older; left out by the fix of gui-C2. The change log says the deck goes on with the right channel.
- **Mechanism:** The Map page keeps the slot of the selected input from when it was made (`const int ch = selInput`). `refreshDeckIfMoved` leaves every tab but Inputs, Outputs and Effects. The Map puts its own selection right (order change) or clears it (removal), but neither calls `onMapSelectionChanged`, which is what makes the page again.
- **Trigger:** Map tab on screen, one input selected, deck connected. An assistant moves or deletes an input, or a show with another order is opened. Opening a show is not refused while sound runs.
- **Check (ran):** #1 selected, moved to place 3. Map selection: slot 2 (right). Deck: "Input 1 | Deselect", X = 1.000, which is #2's. One click on dial 1 moved **#2** (y 1.00 to 1.10). #4 selected, #2 deleted: nothing is selected on the Map any more, the deck still says "Input 4", one click moved **#5**. #1 in place 3 selected, then a show opened with #1 in place 1: page "Input 1", value of #3. The Inputs key of the page goes to the wrong input too.
- **Fix:** In `refreshDeckIfMoved`, for the Map tab, remember the permanent number of the selected input (and that nothing was selected) when the page is made, and make it again when that differs. Or call `onMapSelectionChanged` from the two listener functions: then through `callAsync`, since the tree is in the middle of its change there.
- **Not verified:** a real deck. Multi-selection and cluster modes ask the Map at each turn and are not hit.
- **Second check:** Read: the function names three tabs and the Map is not one of them.

#### gui-D2: A cluster dragged past the edge of the stage and back comes back squashed: its members end on one point or one line

`Source/gui/MapTab.h:2144` (dragClusterBarycenter), `:3662` (moveClusterWithReference), `:403` (deck). Since: the fix of gui-C9 for the barycentre (mouse and finger), for a finger on the first input and for the deck's cluster dials; older for the mouse on the first input (`:1511`), the Clusters joystick and the Space Mouse.
- **Mechanism:** Each step adds the pointer's small movement to where the member is now and holds it at the edge. What the edge took is forgotten, so on the way back every member starts at the edge. Before the fix the barycentre drag kept the formation (and put members outside). A drag of several selected inputs works from the places at the press and does come back.
- **Trigger:** Constraints on, which is the default. Drag a cluster too far towards an edge and correct it, in one drag.
- **Check (ran, real mouse, stage -6 to 6):** x = 0, 1, 3, barycentre 8 m right and back to where it was: **-2.00, -2.00, -2.00**. First input 8 m right and back: **0.00, 0.00, 0.00**; same with a finger. Deck Ref X, members 2 m apart, turned to the right edge and back: all three on one x all the way. The same three inputs selected without a cluster: 0, 1, 3 again.
- **Fix:** Keep the members' places at the press, and write constrain(place at press + whole movement), as `multiDragSnapshots` does. For steps without a press (deck, joystick, Space Mouse) either limit the common step to what the most restricted member can do, or keep the places while the gesture lasts. Limiting the step stops the whole cluster at the edge, also for members whose constraints are off: decide that first. Undo takes the drag back in one step.
- **Second check:** Read: each step is added to the member's present place and cut at the edge; what was cut is kept nowhere.

#### gui-D3: A cluster dragged on the tablet still goes past its inputs' constraints

`Source/Network/OSCManager.cpp:4846` (applyClusterMove), `:4970` (handleClusterScaleRotationMessage). Since: older. The change log of beta79 names the tablet among the gestures that keep the constraints.
- **Mechanism:** Only the cumulative pinch (`applyClusterGesture`, `:5286`) calls `constrainPosition`. `/cluster/positionXY`, `/cluster/move`, `/cluster/barycenter/move`, `/cluster/scale` and `/cluster/rotation` write position + delta. A single input sent by OSC or by the tablet is held.
- **Trigger:** Drag a cluster on the tablet towards the edge, constraints on.
- **Check (ran on the unmodified app,):** members at 0, 2, 4, stage ends at 6. `/cluster/positionXY 1 5 0`: 5, **7, 9**. `/cluster/move 1 5 0`: **10, 12, 14**. `/remoteInput/positionXY 2 30 0`: 6.
- **Fix:** `constrainPosition` for each member before the write, in the shared mode for the one that is written. The echo bundle reads the store, so the tablet is told. Squashes as in gui-D2 unless done from a start place. **Not verified:** whether WFS Control 2 holds the members back itself.
- **Second check:** Run again with a script of its own, stage from -6 to 6: `/cluster/positionXY 1 9 2` puts the members at 9, 11 and 10, `/cluster/move 1 9 0` at 11, 13 and 12; one input alone is held at 6.

#### gui-D4: With a tracked input in the cluster, the deck's cluster dials on the Map move every member but the tracked one, and the dial stays where it was

`Source/gui/MapTab.h:3628` (moveClusterRelative), `:403`. Since: older.
- **Mechanism:** `moveClusterRelative` moves the others and never writes the reference's offset, though its comment says so. Its one caller is the deck. The next click starts from the same value again.
- **Trigger:** Tracking on, a cluster with a tracked member selected on the Map, turn Ref X or Ref Y.
- **Check (ran):** #1 tracked at 0 (offset 1.00), #2 at 3, #3 at 5. Ten clicks right: #1 offset still 1.00, #2 4.00, #3 6.00; the dial still reads 1.000. A finger on #1, 1 m right: offset 1.00 and the others +1.00, which is what the help card says.
- **Fix:** Write the offset through `constrainOffset`, and move the others by what it took.
- **Second check:** Read: the loop leaves the reference out and nothing writes its offset.

### Low

#### state-D7: The Snapshot Scope window stays open on the old columns when a reload changes the order of the channels but not their number (rest of state-C10)

`Source/MainComponent.cpp:22326-22338`, `:21276`. `handleConfigReloaded` calls `handleChannelCountChange` only when a count changes; its other branch takes note of the order and throws `cameFrom` away. Ran: input 3 moved to the top, Edit Scope, Reload Input Config: order 1..8, window still there with columns 3 1 2 4 .... What is then ticked is saved for other inputs. The scope of the next snapshot is not rearranged either. Fix: close the window there when an order changed, on any load that is not a snapshot recall.

#### state-D8: Reverb nodes have no place in the one-list rule: nodes added and not stored come back with default settings and positions

`Source/Parameters/ShowFileLists.h` (three families), `WFSFileManager.cpp:4589`. Since: older. Ran in the app: 1 node stored, 2 added, quit, `--open-last`: 3 nodes, the two new ones as made by default, no message. Inputs, outputs and effects that were not stored are gone in the same case. Nodes removed and not stored are back with their settings. Removed and stored with Store Reverb Config, then a crash: back with default settings (file layer). Fix: `reverbChannels` in system.xml follows reverbs.xml, in both directions, as the three lists do.

#### state-D9: A channel that comes back without hardware is not told

`ShowFileLists.h:200-218`. Since: 74ee42f. Delete input 2, give its hardware input to input 4, quit without Store: next time input 2 is there on no hardware; an output is silent in the same way, and a stereo input can come back with its left side only. Ran (file layer, 1600 random runs: 6 times). Giving way is right. The warning goes to the log of the session before and names no such channel. Fix: name them there, and after opening a show name its channels without hardware in the status bar.

#### state-D10: A show whose effects.xml is missing opens with default effects and nothing is said; the quit then removes them from system.xml

`WFSFileManager.cpp:1619-1656`, `:566-569`. The other four files give "Partial load". Since beta77 system.xml lists the effects, so a missing file can be told from a show that has none. Ran (file layer): system.xml with 2 effects, no effects.xml: load true, no note, "Effect 1", "Effect 2"; after the auto-save and a second open there are none. When the file is back the effects return, with the note. Fix: report it when system.xml counts effects.

#### state-D11: After choosing a new folder and quitting without Store, the next launch says that system.xml and inputs.xml disagree, though there is no inputs.xml

`WFSFileManager.cpp:3961-3984`, `:1104`; `ChannelIdentityGate.h:347`. Since: older. The exit save puts system.xml alone into the new folder, which is now the last show. With other than 8 mono inputs `--open-last` opens nothing. The question's advice ("Load anyway, check the channels, then store") would store default channels. The show is safe in the old folder. Ran (file layer). Fix: do not write the first system.xml of a folder at exit unless something was stored there, or go back to the old folder; and a text of its own for a missing inputs.xml.

#### state-D12: "No show is opened: there is none at ..." stands in the status bar while a show is open

`Source/Main.cpp:308-313`, `fileManager.warnings.noShowAt`. Since: 33fd5e2. Seen: show open, second launch with a wrong path: this text, for 60 s, also after two more shows had been opened. Fix: another text when a show is open, and clear it when one opens.

#### state-D13: Nobody is told that channels added in a session and not stored are dropped at quit

`Documentation/MCP/resources/knowledge_session_concepts.md:36` still says that the system configuration, which holds the channel list and the patch, is stored when the app closes. state-C2 asked for the exception there; it is not in the page or the change log. Read.

#### audio-D5: At Start, a reverb on the GPU plays its last 20 to 40 ms of wet sound from before the Stop at full level

`spatcore/reverb/ReverbFDNAlgorithmGPU.h:106`, `ReverbSDNAlgorithmGPU.h:107`, `ReverbIRAlgorithmGPU.h:117`. Since: older; neighbour of audio-C12, which gave the speaker algorithms `pipeline.restart()` and the reverbs nothing.
- **Mechanism:** reset() only asks the backend to clear itself at its next launch. The pipeline's output rings keep the blocks of the 20 ms cushion that were ready at the Stop.
- **Trigger:** FDN, SDN or IR on a GPU, Stop with a tail sounding, Start.
- **Check:** real ReverbEngine, real ReverbFDNAlgorithmGPU and pipeline, with a made-up backend (no GPU here): playing -5.3 dBFS, after stopProcessing/reset/startProcessing in silence -6.4, -6.3, -6.6 dBFS for 37, 32, 43 ms at 128, 512, 1024. With pipeline.restart() in reset(): exact silence.
- **Fix:** in the three reset(): `if (! pipeline.restart ([this] { backend->requestReset(); })) if (backend) backend->requestReset();`. ReverbEngine::reset() is only called with the engine's thread stopped, as restart() needs. SDN and IR were read, not run.

#### audio-D6: What was muted or moved while processing was stopped is heard at Start as it was before the Stop: a muted input starts at its old level and fades, a moved one glides in pitch

`Source/MainComponent.cpp:21088-21118` (Start), `:24198-24227` (smoothing), `spatcore/effects/EffectChain.h:138-149`. Since: older; the audit mentions it in passing under audio-C5 ("Before fixing") and lists it nowhere. Same kind as audio-C27, which was fixed for the first start only.
- **Mechanism:** `levels`, `delayTimesMs` and `frLevels` keep the values of the last block before the Stop, and the smoothing goes on from there at Start. An effect chain has its mute envelope from the last batch in the same way.
- **Trigger:** Stop; mute an input (or recall another snapshot); Start with sound on it.
- **Check:** running app at 480 samples, tone on input 1, all its outputs muted while stopped, Start: -9.7 dBFS on every speaker in the first 10 ms (playing: about the same), -20 after 70 ms, above -100 dBFS for 521 ms. Source moved by 7 m while stopped: a 300 Hz tone comes at 260 Hz and glides up to 293 Hz over 250 ms. Effect muted while stopped (real EffectsEngineCore): peak 0.43 for an input of 0.50, 36 to 42 ms.
- **Fix:** in handleProcessingChange (true), before processingEnabled goes up (the callback does not smooth then): recalculate and publish the matrix if it is dirty, then copy targetDelayTimesMs, targetLevels and targetFRLevels into the smoothed arrays. At the very first start they begin at 0 (the delay too, so that one glides as well: read); the same copy cures it. For the effects: let requestClear() for all channels make the chain count as not primed. To watch: the sound then starts without the 50 ms fade-in of the first start.

#### audio-D7: After a Stop and a Start, each effect return misses its first block, the log warns of it, and at buffers up to 128 samples the effects have one block less in hand than before: the first late batch is a hole

`spatcore/effects/EffectsEngineCore.h:822-828` (forgetReturns). Since: the fix 4579ee8.
- **Mechanism:** prepare() fills every return ring with `returnCushion` blocks of silence (2 at or below 128 samples, or what the operator set, up to 3). forgetReturns() empties the ring and does not fill it again. The first pull finds nothing (an underrun is counted and the session log says "Effects return underran: n block(s)", n = number of effects), and from then on the ring holds one block where it held two, until a late batch has made the hole the cushion was there to prevent.
- **Check:** real EffectsEngineCore, 64 and 128 samples, one batch a block late: after the first start 0 blocks missed; after forgetReturns() 1 missed at the start and 1 at the late batch. At 256 samples (cushion 1): one missed at the start, otherwise as before. The log line is read (MainComponent.cpp:24886), not seen in a run.
- **Fix:** put the silence back as prepare() does. The rings have one writer, the driver; it may still be in its last batch at a Stop, so either join it first, or leave the last `returnCushion` blocks in the ring and clear those.

#### audio-D8: The headphones' ORTF mode, the default one, still has no flush-to-zero: after digital silence 64 sources cost its thread half a core instead of 1.5 %

`Source/DSP/BinauralProcessor.h:423` (run). Since: older; named in audio-C1's "Before fixing" and left out.
- **Mechanism:** two air-absorption shelves per source run on this thread. The HRTF and SOFA modes have the guard (BinauralEngine.h:108), ORTF returns to none.
- **Check:** the real filter, 2 per source: 64 sources 1.5 % of a core with sound, 53.6 % in silence; 104 sources 2.4 % and 82 %; with flush-to-zero 1.5 and 2.5 % in both. Running app (Debug), 8 inputs, processing off, headphones on: 23 and 19 % with noise, 28 and 29 % in the silence between. No dropout provoked; near 100 render sources on a slower processor the headphones would drop out.
- **Fix:** `const juce::ScopedNoDenormals noDenormals;` at the top of run().

#### audio-D9: After an interruption the headphones stay up to two blocks late; the slow shrink does not work in the case it was made for

- **Where:** `Source/DSP/BinauralProcessor.h:388`, ring sizes `:102`, `:108`.
- **Since:** 33fd5e2.
- **Mechanism:** a ring of 4 blocks holds 4 blocks minus one sample. Once it has been full, 2 blocks minus 1 sample wait after each read; `959 / 480` is 1, minus 1 is 0, and nothing is dropped.
- **Trigger:** the worker is held up for about 25 ms or more once. Switching the headphones off and on mends it (the rings are made anew); in the class test a Stop and Start did not.
- **Check:** class with real threads, block 480, worker held for 25 ms and 45 ms: 959 samples waiting, still 959 after 11 s. Logged at 5.0 s and 10.0 s: looked, dropped nothing. With processing off the input ring keeps a further 479.
- **Fix:** round instead of cutting: `(unusedReserve + numSamples / 2) / numSamples - 1`, never more than is there; or one sample more in the rings.
- **Not verified:** an interruption in the app itself. The machine was loaded.

#### audio-D10: In a Shared Position cluster, a recall that holds the position of a member other than the first stops the whole cluster half-way and places nobody

- **Where:** `Source/Automation/AutomOtionProcessor.h:846`, `Source/Parameters/WFSFileManager.cpp:3391`.
- **Since:** 33fd5e2 (the stop); that the first member's place wins is older.
- **Check:** inputs 1-4 on the way from 2 to 8, at 3.50; recall with the position of input 3 only (-5): all four stay at 3.50. With input 1 in scope: all at -5.
- **Fix:** let the recalled member's place be the cluster's, or stop the movement only when the first member is in scope.

#### audio-D11: A recall does not win over the movement of an effect return: it is heard away from both places until the movement ends

- **Where:** `Source/Parameters/WFSFileManager.cpp:2619` (no hook), `Source/Automation/AutomOtionProcessor.h:1370`.
- **Since:** older; not covered by state-C4. The change log speaks of inputs only, and the help card says that the movement is an offset, so this may be intended.
- **Check:** return at 2 moving to 8 in 4 s, recalled to -5 after 1 s: heard at -3.50, -2.00, up to 0.85, then faded and back at -5. Nothing is lost at the end, but a movement can last an hour.
- **Fix:** the same hook for an effect whose position is in scope; its stop has to set the offset to 0, which `stopMotion` does.

#### audio-D12: Two pads struck within one device block still cut the sounding cell with a click

- **Where:** `Source/Sampler/SamplerEngine.h:166`, `:204`, `:464`.
- **Since:** 33fd5e2. There is one tail; the second strike replaces it with the first strike's start.
- **Check:** biggest step 0.688 of full level against 0.031 for one strike. Needs two strikes inside a block (21 ms at 1024), or tablet taps that arrive together after a stall.
- **Fix:** keep the tail when the note being cut has not rendered a sample yet.

#### audio-D13: A SOFA file whose delay table is in seconds now plays with no time difference between the ears, and nothing says so

- **Where:** `spatcore/binaural/SofaLoader.h:106-110`.
- **Since:** 9fd1c8d. Such a file was right at 48 kHz before (audit, audio-C17). Samples are, from memory, what the standard says, so this is a file out of the standard.
- **Check:** the same table in seconds: 0.000 ms instead of 0.490, loaded without a remark. A table with one damaged row is left out whole, and only the log says it.
- **Fix:** a table that is not zero and whose largest value is under about 0.01 is in seconds; say on the screen when a table is not used.

#### pair-D5: A launch's late show still replaces the main's show on a backup that has taken over, when processing is off

`MainComponent.cpp:18413-18420`. Rest of pair-C1.
- **Mechanism:** the guard knows a running engine, edits made here, and a linked leader. A show that came from the main is none of these once the main is gone.
- **Check:** ran,: backup with `--open-last`, its folder missing; main's show taken, input 1 X = 3.25; main killed; folder back. Log "Opening project from .../Yesterday", X = -2.0.
- **Fix:** also refuse when a show was taken from the pair since launch and this computer sends.

#### pair-D6: A show double-clicked while the launch waits for its folder opens only at the next look, up to 96 s later, and then over a running engine without the question

`Source/Main.cpp:322-330`, `:472`. The wait since 2902b2b; the exemption from the new guard since 33fd5e2.
- **Check:** ran,: `--open-last` with the folder missing; folder back and the show named by a second launch at 12.6 s; processing switched on meanwhile. Opened 11 s later: "reconfiguring and stopping processing", no question. By reading, without the second launch the guard leaves it out.
- **Fix:** when `tries > 0`, treat the second launch as one for any other show (open now, ask when processing) and end the waiting. At try 0 the wait is needed for macOS.

#### pair-D7: `/wfs/pair/keep` sent to both computers within a second of "Two mains" gives the show to the backup

`MainComponent.cpp:18485-18497` stands before the check at `:18513`. Since 33fd5e2; the change log says "the one set as main keeps the show".
- **Mechanism:** the main refuses ("the seat has just changed"); the backup waits its 400 ms and keeps.
- **Check:** ran, real apps: 0.15 s after the alarm, 2 of 2 main following; 1.6 s after, 2 of 2 main leading. A person is rarely that quick; a script that watches `/wfs/pair/state` is.
- **Fix:** put the check of the last second before the delayed branch.

#### pair-D8: Doing what the "same role" alarm says ends in "Two mains!"; so does Backup, None, Backup

`PairManager.h:224`, `:244-246`. The test covers only None to Backup on a computer that was never linked. The change log says "A computer that was worked on before it was set as Backup waits for its main".
- **Check:** ran,: both set as Main and worked on, alarm "one must be the main, one the backup"; the second set to Backup: both `bothSending`. Linked backup set to None and back to Backup: the same.
- **Partly documented:** redundancy-plan.md says that a change of role does not make the computer fresh. One long press mends it.
- **Fix:** a role that becomes Backup by the operator's hand starts as `waiting`, whatever came before.
- **What could go wrong with it:** a main that carries the show and is set to Backup by mistake with no other computer there stops sending. Ask first in that case.

#### pair-D9: A computer that is turned away, or a main with two of them, writes to the session log every second or two; the log stops at 10 MB

`PairLink.h:335-342` (`lastEndLogged`), `:462-473` (`lastStrangerLogged`).
- **Mechanism:** the reason of the end varies between several texts by chance of timing, so "once for each reason" is every second or two. Two strangers take turns in `lastStrangerLogged`.
- **Check:** ran, 20 s: 10 lines at the computer turned away; 40 at a main with two strangers. By arithmetic 10 MB after half a day or so for the latter; then `WFSLogger` writes nothing more (WFSLogger.cpp:131-145, read).
- **Fix:** compare the peer alone, not the reason; keep a small set of strangers already named.

#### pair-D10: With the backup leading and the main's timeout shorter than the backup's, losing the first of two paths makes two mains

`PairManager.h:993-1002`, `PairLink.h` `run()` (`acceptOne (2 * redialMs)`).
- **Mechanism:** the main that follows cannot dial; it waits 300 ms for a backup that has not given up yet.
- **Check:** ran,: main 1 s, backup 3 s: `bothSending`. The other three combinations keep their seats.
- **Fix:** say in the timeout's help that it is the same on both, or send it in the hello.

#### pair-D17: A stereo input patched on its left side only on the main makes the pair say for good that the two shows differ ("audio patch")

- Where: `Source/MainComponent.cpp:20376` (the follower's reload adds the right side), `:17665-17673` (the new comparison). Since: the fix of pair-C4.
- Trigger: in the main's Input Patch window clear the right cell of a stereo input. The window does not repair (`:23043-23053`); the backup's `handleConfigReloaded` does.
- Check: stand-in: three shows in a row, each "1 value(s) ... patchData (the patch)", and B stays on [9, 10] against [9]. With two apps `patch_set` repairs the main as well, so no difference there. The click in the window was read, not run.
- Fix: compare after the same repair on both sides, or do not add a right side to a patch that came from the leader.

#### pair-D18: Three kinds of change made at the following computer are put back with no message on its screen

- A patch edit when "Audio patch: the main's" is on: back after 1.4 s, log only. `MainComponent.cpp:17671`. Since the fix of pair-C4.
- Reload or Import of a section, and opening a show: back after about 2 to 4 s, log only (Reload Input Config: X 6.0 -> 0.0 -> 6.0). `:3486` leaves loads out of `pairRefuseShape`.
- The assistant's count tools (`system_i_o_set_input_channels`, `..._stereo_...`, `..._output_...`, `..._reverb_...`, `effect_i_o_set_channels`) are not in the list of `MCPServer.cpp:318-323`: with the operator's gate open they answer as done (read).
- Fix: a status line for the first two; for the third, add names that end in `_channels`.

#### pair-D19: At the following computer a gradient layer's own values are taken by both, and the screen says "It is put back"

- `Source/GradientMap/GradientMapEditor.h:2918-2950`: every layer edit (on/off, white, black, curve) first writes the value, which goes up, then replaces all shapes, which is refused. Read.

#### pair-D20: A timed fade that runs on the main when the backup links stands still on the backup; if the main then dies, the source stays on the way

- 30 s fade, backup started meanwhile: B stays at -3.79 while A goes on to 2.64, and stays there after A is killed. The old report had this under "Not verified"; Status does not list it as open. Since beta78.
- Fix: send running fades (target, time left) with the seat.

#### pair-D21: With the backup on its own patch, its snapshots from the main count as stored under another hardware configuration

- `WFSFileManager.cpp:3986`, `ChannelIdentityGate.h:367`. Each cue recall on the backup warns "applied despite a hardware-input fingerprint mismatch" (seen in a run); a manual Reload there opens the identity dialog, which can offer to renumber channels. A snapshot stored at such a backup does the same to the main (read). Since beta78.

#### pair-D22: The gradient editor can write outside its list when shapes go while the origin handle is dragged

- `GradientMapEditor.h:1440-1443`: `shapes[selectedShapeIndices[i]]` without the check its neighbours have; the tree listener reloads the shapes and leaves the selection. Trigger: a shape deleted on the main, or a cue that recalls fewer shapes, during that drag. Read. Older than the pair.

#### network-D4: After the UDP receive port is changed, the OSCQuery server goes on giving the old one

- **Where:** `Source/Network/OSCQueryServer.cpp:41`, `:697`, `:1054` (set at start() only); `Source/gui/NetworkTab.h:3359` and `:6001` (not started again while it runs).
- **Since:** older; since network-C4 the port moves at once and the description is wrong from that moment.
- **Trigger:** OSC Query on, type 8010 in UDP Port. A client that takes the port from HOST_INFO sends to 8000.
- **Check (ran):** sockets UDP 8010, 8010 acts, 8000 does not, `HOST_INFO` says `OSC_PORT 8000`. The same after the assistant's 8033. A show that is opened at launch with 8050 gives 8050. Opening another show with another port: by reading the same fault.
- **Fix:** let applyGlobalConfig() tell the running server its port. Restarting the server instead would cut every client.

#### network-D5: Reverb, config and array messages that lack something are still dropped without a word

- **Where:** `OSCMessageRouter.cpp:1701`, `:1724`, `:1736` (return before the reason is set), `:2238-2239` (config without a value); `OSCManager.cpp:3996`, `:4271` (log only when there is a reason); `:4769` (array number not checked).
- **Since:** older; listed in network-C10 (4), change log line 75.
- **Check (ran):** nothing in the session log for `/wfs/reverb/preEQgain 1 -3` (no band), `/wfs/reverb/preEQgain 1 9 -3` (no such band), `/wfs/reverb/attenuation 1`, `/wfs/reverb/1/preEQgain -3`, `/wfs/reverb/1/attenuation`, `/wfs/config/reverb/algoType`, `/arrayAdjust/attenuation 11 1`. Inputs and outputs do say it. `/wfs/input/positionR 5` (no value) is called "not an address of this app", which it is.
- **Fix:** set invalidReason at these returns, as parseOutputMessage does.
- **Second check:** Found by two readers, each with runs.

#### network-D6: A program that sends the OSC port something the app cannot read fills the session log, five lines a second for as long as it goes on

- **Where:** `Source/Network/OSCManager.cpp:2485-2494` (logRefusalToSession, not sayOnceOf; for any address).
- **Since:** 33fd5e2 (it was a debug line).
- **Mechanism:** messages for other apps are left alone by refuseUnknownAddress(), but one with a type the parser does not know (colour, MIDI, nil, array) or a datagram that is no OSC is logged each time, also from an address the IP filter refuses (ran).
- **Check (ran):** `/other/app/colour,r` at 50 a second: 120 lines in 20 s. A readable message for another app: 0 lines. That is about 14 MB in four hours, and the lines that matter are lost in it.
- **Also:** the text says "its values must be i, f, s or b"; b is refused now, d and h are taken.
- **Fix:** sayOnceOf(), as for the same message in a bundle.

#### network-D7: A TCP receive port that was in use is not opened when it is typed again after it has become free

- **Where:** `Source/Network/OSCManager.cpp:336-347`, `:480-484`.
- **Since:** older.
- **Mechanism:** with UDP open and TCP refused, `listening` is true and the port counts as unchanged. Nothing tries again; for UDP it does, because listening is then false.
- **Check (ran):** 8040 typed while in use: said, TCP closed. Other program closed, 8040 typed again: no socket, no log line. Another number and back opens it.
- **Fix:** in applyGlobalConfig(), also restart when the TCP receiver is not connected.

#### network-D8: A tablet given by a name that stands for two addresses is only ever tried at the first

- **Where:** `Source/Network/OSCConnection.cpp:374`, `:485`.
- **Since:** beta76; the new lookup keeps the address as long as it is still among those found.
- **Trigger:** a name with an old and a new entry in the router's DNS, or a computer on Wi-Fi and cable.
- **Check (ran):** name -> 127.0.0.6 and .7, the tablet at .7: in 86 s about 470 datagrams to .6, none to .7.
- **Fix:** when lookUpAgain() was asked for, take the next address of the list. Not on the minute's lookup, where the present one may be right.

#### mcp-D2: Asked for the OSC address of the stage, the assistant now finds none, although the app takes nine

- **Where:** `tools/mcp/wfs_codegen_config.py:27`; `Source/Network/OSCProtocolTypes.h:133-141`.
- **Since:** 33fd5e2, build-C2: the invented `/wfs/config/stageWidth` went, the real `/wfs/config/stage/width` was not put in.
- **Check:** `/wfs/config/stage/width 14` -> stageWidth 14, and it is in the OSCQuery tree (ran). A script finds shape, width, depth, height, diameter, domeElevation, originX, originY, originZ in the app's map and in no tool (script). That mcp_describe_parameters then leaves osc_path out: read, `DescribeParametersTool.h:159`.
- **Fix:** give these nine rows their path, by a small table in the config.

#### mcp-D3: The assistant is told that changes made over OSC came "via Unknown"

- **Where:** `Source/Network/OSCManager.cpp:2506`, `:4292` (the tag covers only the synchronous part); `MCPUndoEngine.cpp:693`.
- **Since:** older.
- **Check (ran):** "Operator changed inputRotation for channel 1 (...) via Unknown" after an OSC message; the same in the reason of a refused undo. Tablets: by reading the same, their handlers write in callAsync.
- **Fix:** set the tag where the deferred writes are made, next to ScopedIncomingProtocol. Check first who else reads the tag (`PairTreeMirror.h:325`, `MainComponent.cpp:20189`).

#### mcp-D4: If the computer's clock is set back while the AI's critical actions are allowed, they stay allowed for that much longer

- **Where:** `spatcore/control/mcp/MCPTierEnforcement.cpp:126`, `:364`, `:386`, `:402`, `:422`.
- **Since:** older; the neighbour of network-C1.
- **Mechanism:** the five-minute windows end at a wall-clock time. An hour back makes them an hour longer. A step forward closes them early and ends confirmation tokens.
- **Check:** read only. Rare: the step has to fall into an open window.
- **Fix:** the monotonic counter.

#### mcp-D5: The assistant is told that a gradient map layer is on by default; it is off

- **Where:** `Documentation/WFS-UI_input.csv:129-131` (Default 1), so `default: 1` in `generated_tools.json` and `mcp_describe_parameters`; `Source/Parameters/WFSParameterDefaults.h:695` is 0.
- **Since:** older; the rows next to these were corrected for build-C5.
- **Trigger:** an assistant sets white to -40 and draws a shape (`input_gradient_shape_add`), takes the layer for on, and says it is done; nothing is heard. The tool's text does say "The layer must be enabled to act", and the value cannot be read with `wfs_get_parameter` (it answers null).
- **Check (ran):** new input, `input_gradient_map_set_gm_layer0_enabled 1` answers `"before": 0`; describe gives `"default": 1`.
- **Also there:** the argument `shape` of nine tools, and the error for a layer with none, say that shapes "are created in the gradient-map editor" (`tools/mcp/wfs_codegen_config.py:400`, seen in the run), although `input_gradient_shape_add` draws them.
- **Fix:** 0 in the three rows, name the tool in the text, regenerate.
- The bounds audit does not compare defaults. I compared the documented defaults with the constants and, where a value can be read, with new channels in the app: apart from these three, only per-band lists and the channel's place on the default ring differ.

#### mcp-D6: README and help card promise two things about the AI server that the app does not do

- `README.md:162`: an assistant can "recall snapshots". There is no such tool, by decision (tool catalog, line 62); build-C8 corrected this in the prompt only.
- `Resources/lang/en.json:3573` and the eight languages, last paragraph: "The URL changes if you switch network interface or if the server falls back to a different port." It listens on 127.0.0.1:7400 only and has no fallback (`Source/MainComponent.cpp:1127`; README says so itself). Somebody whose button reads "stopped" looks for another URL instead of the second copy that holds the port.
- **Since:** older. **Check:** read; tools/list in the run has no recall. **Fix:** text only; run `gen_proofreading_checklists.py` after it.

#### gui-D5: A finger that holds a source on the Map goes on with another one when channels are moved or deleted or a show is opened

`Source/gui/MapTab.h:3302` (clearSelection leaves `activeTouches`), `:5381`, `:1097` (`multiDragSnapshots` keep the old places), `Source/MainComponent.cpp:619`. Since: older. The Lightpad got `endAllTouches` for this case (audio-C33), the Map did not.
- **Check (ran):** finger on #4, #1 deleted: the finger then moved #5 from -3 to 3. Finger on #5, a show opened with #2 in that place: **#2 of the new show jumped 6 m to the finger.** For the mouse, a removal ends the drag; an order change leaves it without a start place (read).
- **Fix:** End every touch and drag of the Map in `valueTreeChildRemoved`, `valueTreeChildOrderChanged` and `onBeforeShowOpens`, and call `onDragEndCallback` for them. The finger must then do nothing until it is lifted.

#### gui-D6: When the last effect goes, or the sampler is switched off by a show, the deck leaves the sub-tab on screen

`Source/MainComponent.cpp:2820`. Since: older; the twin of gui-C3.
- **Mechanism:** `inputsTab->onSubTabChanged` sets the deck's sub-tab without asking whether the Inputs tab is on screen; the other three tabs ask. Inputs goes to Parameters by itself when its Effect Sends or Sampler sub-tab is removed.
- **Check (ran):** Inputs left on Effect Sends, then Outputs > EQ. Effects deleted: screen EQ, deck "Outputs > Parameters", dial 0 is Attenuation. The Sampler case was read.
- **Fix:** the same check of the current tab as at `:2787`.

#### gui-D7: If the Wizard's starting output is deleted while the window is open, it jumps to the first output without a word, and Apply overwrites the first array

`Source/gui/OutputArrayHelperWindow.cpp:694-697`, `Source/gui/OutputsTab.h:413`. Since: the fix of gui-C4.
- **Mechanism:** The list is now filled again by itself; a starting output that is gone becomes item 0. The refusal the fix added for it (`:1564`, slot -1) is therefore never reached.
- **Check (ran):** array 1 applied from #1 on, window ready for array 2 at output 10. #10 deleted: "Starting Output: 17" (first in the list), status still "Ready for next array". Apply: array 2 over #17 and seven of the eight outputs of array 1.
- **Fix:** Leave the selector empty when its output has gone; then the refusal is met. Filling it for the first time should go on choosing item 0.

#### gui-D8: On the Map, fingers do less than the mouse: three places

All since: older, all ran.
- **A source that AutomOtion moves** (`MapTab.h:2066`; mouse at `:1468`): the mouse writes the offset (2 m down: offset -1.98). A finger writes the position, which the next step takes back: 0.5 to 3 m away at once, back on the path 40 ms later, at each event. Not heard, since the movement writes before the matrix is calculated in the same tick (`MainComponent.cpp:25129`, `:25541`, read); the marker flickers. Arrow keys, Space Mouse, deck and Lightpad (`moveInputByDelta`, `moveSelectedInputsByDelta`) do nothing. `InputsTab.h:508` says a move goes to the offset then.
- **A tracked source with an offset** (`:2074`): the finger's place is held to the stage, not place + offset. Offset 4, finger 8 m right: offset 10 on a stage that ends at 6; mouse 6.
- **Effect returns**: with Edit on Map on, the mouse moved F1 by 2 m, a finger did nothing. The touch half of `mouseDown` never asks `getEffectAtPosition` (mouse: `:1220`), nor for the long press.
- **Fix:** `isTracked || motionActive` and `constrainOffset` in `applyTouchInputDrag` and the two step functions; a touch type for effects.

#### gui-D9: The second finger's height ignores the origin's height

`Source/gui/MapTab.h:2447`, `:2492`. Since: older.
- **Mechanism:** With Constraint Z on, height is held to 0 to stage height; every other way holds it to -origin height to stage height - origin height. CLAUDE.md has both ("Secondary Touch", "Position Constraints").
- **Check (ran):** origin 2 m up, stage 8 m high (-2 to 6). Pinch from 5: **8.00**. From -1.5, the finger barely moved: jumped to **0.00**.
- **Fix:** `getStageBounds().minZ/maxZ` in both, and the line in CLAUDE.md.

#### gui-D10: Choosing another layer on the deck while a corner of a gradient shape is held resizes a shape of that layer

`Source/GradientMap/GradientMapEditor.h:2810` (setActiveLayer has no `endGesture()`). Since: older; the case next to gui-C19.
- **Check (ran):** corner of S1 (Attenuation) held, deck key "Height", mouse on: H0 of the Height layer went from half width 0.5 to 7.35, and was stored.
- **Fix:** `endGesture()` beside `selectedShapeIndices.clear()`.

#### gui-D11: The deck's dial 3 on Inputs > Parameters stays on the other attenuation law when the law is changed anywhere but on the deck

`Source/Controllers/DialsAndButtons/pages/InputsTabPages.h:219`. Since: older.
- **Check (ran):** Log to 1/d set from outside: the key lights, the dial still says Distance Attenuation and writes it (-0.7 to -1.0), which this law does not use. Right after another channel is selected. The Effects page was not checked for the same.
- **Fix:** make the page again when the law of the shown input changes, as `onChannelTypeChanged` does for stereo.

#### build-D1: The new driver `osc_paths_check.py` passes on the very text of build-C3, and never looks at a third of the status bar

- **Where:** `tools/validation/control-replay/osc_paths_check.py:32` (REFUSED), `:52` (the pattern for `oscMethodMap`).
- **Since:** 42736b4.
- **Mechanism:** it takes a refusal from the words "is not an address", "needs" or "missing". For a post EQ address without its band the app says "takes a band, 1 to 4, then the value" (`OSCMessageRouter.cpp:2253`). And only assignments with one whole string are read: 147 of 223. The Clusters tab (texts from en.json), the Effects tab, the effect sends, the input mutes and array levels and, since the fix, the post EQ itself are built in the code and left out. Silent drops (network-D5) cannot be seen at all.
- **Check (ran):** the driver with the manifest and `Source/gui` of 3e2baa4, against the present app: 122 refused of the manifest and 5 of the status bar, as in the audit, but not one of `/wfs/config/reverb/postEQfreq|postEQgain|postEQq <value>`, which are in those files (ReverbTab.h:2208-2210) and which the app refuses when they are sent by hand.
- **Effect:** the change log, `MCP_SERVER_DESIGN.md:261` and `wfs_codegen_config.py:29` rely on it ("every OSC address the app gives out must be one it takes"). Today nothing is wrong: I sent the forms it leaves out by way of the CSVs and en.json.
- **Fix:** add "takes" to REFUSED, but not "out of range" and the like: some refusals with "takes" are about the value (`inputMutes takes <output> <0|1>`), so send values that fit. Read `clusters.osc.*` from en.json and the addresses of `WFS-UI_effects.csv`.

#### build-D2: Uninstall.sh of the DAW plugin archive for Linux reports a removal when nothing was there

- **Where:** `Plugin/Installer/build-tarball-linux.sh:195`. Since: older. The sister of build-C10: `./uninstall.sh --user` after an installation with `--system` says "Uninstalled WFS-DIY plugins." and the plugins stay in `/usr/local/lib/vst3`.
- **Check (ran):** the script taken from the heredoc, on an empty home: that line, exit 0. **Fix:** as in the app's script, say so when none of the files exists.

#### build-D3: A change of the runtime script is not tried before a release

- **Where:** `.github/workflows/plugins-ci.yml:15-40`. Since: bbdc32c. The path filter lists `tools/windows/install-inno-setup.ps1` but not `Installer/vc-runtime.iss` nor `tools/windows/stage-vc-redist.ps1`, which the same job now uses, and `ci.yml` compiles no installer. An error there shows when the release job runs.
- **Check:** read. **Fix:** add both paths to both lists.

## 10. The 158 fixes, one by one

"How" is ran or read, by this audit. The findings themselves are in `WFS-DIY-audit_20261231.md`.

| Finding | Now | Evidence | How |
|---|---|---|---|
| launch-C1 | holds | `WindowUtils.h:23` | read, suite (`linux_no_display`) |
| state-C1 | **holds in part** | Store Complete right after a plain launch asks "Replace the show in this folder?" (screenshot); `session_save` answers `show_not_opened`; `pairAdvice` corrected in 9 languages. All seven Store buttons go through `gui/StoreGuard.h:19`. **Snapshots do not:** state-D3 | ran |
| state-C2 | **holds in part** | 1600 random sequences of add / delete / move / retype / patch / store one section / auto-save, ended by a quit or by a kill, then opened: never a question, never two lists, each input and output on its own hardware (exceptions: state-D9, and an input both retyped and repatched, which has the stored type with the stored patch). **Not after a renumbering:** state-D1 | ran, file layer |
| state-C3 | **holds in part** | Quit, patch auto-save and Store System Config: right, same runs. **Reload Output Config still does it:** state-D2; **Reload System Config** brings the output back with default settings: state-D6 | ran |
| state-C4 | holds | Inputs: recall while moving, paused and in the return fade, all keep the recalled place, gain back to 1. Neighbours: audio-D10, audio-D11 | ran |
| audio-C1 | holds, one thread left out (audio-D8) | FTZ in InputBufferProcessor.h:325, OutputBufferProcessor.h:360, OutputBufferAlgorithm.h:52+125, ReverbEngine.h:734, ReverbFeedThread.h:170, AudioParallelFor.h:168, ReverbReturnProcessor.h:166, GpuAsyncPipeline.h:286, MainComponent.cpp:24028. App, 8 inputs: noise 58.6 % of a core, 3-8 s of digital silence 55.6 %, after 28 s 56.4 % (was 43 -> 152 %) | ran |
| audio-C2 | holds | App: run, stop, kill jackd, Start: alive, "it starts when one opens", starts when the server is back. Guard at ReverbEngine.h:154 | ran |
| audio-C3 | holds | `SamplerManager.h:246` setHeard: nothing is taken while nothing is heard, a note under way ends. Trigger refused, silent when heard again, the next pad plays. Hooked up at `MainComponent.cpp:26121` | ran (manager), read (hook) |
| gui-C1 | holds | `MainComponent.cpp:974`. Input 3, then output 5 selected, Clusters opened: deck on cluster 1, then 2, as the screen | ran |
| pair-C1 | **holds in part** | `whyNotOpenOver` (MainComponent.cpp:18413) stops the late show over a running engine or edits made here. Not over a show taken from the main when processing is off: pair-D5. Not when the same show was named by hand: pair-D6 | ran |
| pair-C2 | holds | `command()` sets `acted` (PairManager.h:344-347); a main switched on later follows | ran |
| pair-C3 | holds | `NetworkTab.h:4696` counts a peer's write as external. Target port changed on A: A sends to 9020; changed at B: A sends to 9030; A killed: B sends to 9030. Tracking switched on at A opens UDP 7000 on both | ran |
| pair-C4 | holds | `MainComponent.cpp:17665-17678`, `:18358`. Patch changed on A is on B after 1.4 s. New false alarm: pair-D17. What B edits is put back in silence: pair-D18 | ran |
| pair-C5 | holds | `:16929`. Main restarted under a leading backup keeps its own patch; after Take over the backup takes the main's | ran |
| pair-C6 | **holds in part** | Move, reorder, delete, new stereo input: every channel of B keeps its own hardware input. Renumbering does not: pair-D16 | ran |
| pair-C7 | holds | After a take whole (9 inputs over 8), `store system.xml`, `inputs.xml`, `outputs+system` one by one: the folder has one channel list each time and opens unattended | ran |
| pair-C8 | **holds in part** | Shapes, sets, targets, channels are refused with a message. A recall goes up, but one the main cannot do is not reported: pair-D15. Tools not in the list and loads: pair-D18 | ran |
| pair-C9 | holds | both directions, pulled cable and swallowed packets: seats kept, mended after 1.15 s. Two conditions: pair-D4 (addresses on the main), pair-D10 (different timeouts) | ran |
| pair-C10 | holds | every restart under traffic came back following: 50 (node), 9 (real app, 100 messages/s, two addresses, the first dead) | ran |
| pair-C11 | holds | RedundancyPanel.h:425-437 puts the stored addresses back and says so | read |
| pair-C12 | **holds in part** | main names its backup: linked again at once. Names nobody (the default): the spare takes the place: pair-D2 | ran |
| pair-C13 | holds | `Gate::commandsIn`; nested bundles too, the rest stays held | ran |
| pair-C14 | **holds in part** | keep to both 1.6 s after "Two mains": the main keeps. Within 1 s: the backup does: pair-D7 | ran |
| pair-C15 | holds | The backup's own "Act 1.xml" is in `backups/snapshots/` after the link and after a delete on the main | ran |
| pair-C16 | holds | 8 s fade with a map shape at 2.5 s and a realign at 5 s, and with the link cut for 0.2 s: A and B within 0.04 m to the end. A fade already running when the backup links is still not carried: pair-D20 | ran |
| pair-C17 | holds | `PairTreeMirror.h` rows; the three ports are not mirrored, compared or taken | read; compared in  |
| pair-C18 | **holds in part** | Mode, grid, master switch and zones reach B's tree; B's tablet configuration and its Inputs tab do not follow: pair-D13. And no sampler content reaches B's engine: pair-D11 | ran |
| pair-C19 | **holds in part** | Import is refused (`ReverbTab.h:4555`, `SamplerSubTab.h:1276`). Picking from the list a file only the follower has is not: pair-D14 | ran |
| pair-C20 | holds | Set change, then a position 0, 2, 10, 25, 40, 60 ms later, 8 tries each, linked: kept 8 of 8 on both. Its sibling through the seat is open and worse: pair-D12 | ran |
| pair-C21 | holds | `:21311` sends the file back, `:18125ff` keeps the identifiers; `pair_check export` passes | read |
| pair-C22 | **holds in part** | the verdict is right (`isProcessingHeard`); the main's screen says nothing: pair-D3 | ran |
| network-C1 | holds | Clock 1 h back: 30 edits, 30 at the desk, 30 at the tablet, 3 heartbeats; then 2 h forward: 35/35/35, no disconnect, no new dump. `OSCRateLimiter.cpp:9`, `OSCManager.cpp:27`. Same fault left in the AI's time windows: mcp-D4 | ran |
| network-C2 | holds | Tablet's name moved: datagrams at the new address within 10 to 20 s; plain target within a minute (looked up every 60 s); unknown tablet name said once. On the connection's thread, sending goes on meanwhile. Two addresses for one name: network-D8 | ran |
| network-C3 | **in part** | Shared cluster and height of a member: told. Past the stage or distance limit: not told, or told in mid-drag and then not again: network-D3 | ran |
| network-C4 | holds | UDP 8010 typed in the real field: opened, 8010 acts, 8000 does not; the same by `network_set_rx_ud_pport` and its undo. Two neighbours: network-D4, network-D7 | ran |
| network-C5 | holds | `OSCManager.cpp:7796-7840`: counts answered cues, stops after two silent questions, stops on pairHolding | read; the driver |
| network-C6 | **does not hold for the cues the app exports** | network-D1 | ran in the app |
| network-C7 | holds | Tree watcher fills `gradientMapsPending`, drained by the timer: `MainComponent.cpp:20127-20155`; covers the mirror of a pair too | read |
| plugin-C1 | holds | Connects to the backup alone; move arrives; name appears later: the main gets moves after 20 s; handed back to the main: followed | ran |
| mcp-C1 | holds | `reverb_algorithm_set_rt60 {value}` works; an old call with `reverb_id` is accepted and the reply names no channel. No generated tool is left with an id and a `/wfs/config/` path, or the reverse | ran, script |
| launch-C2 | holds | no `AlertWindow` outside `MessageBoxes.h` but three text dialogs (`SnapshotSession.h:228`, `SnapshotScopeWindow.h:1437`, `NetworkTab.h:5684`), each behind `canBeShown()` | read, suite (`linux_no_display_box`) |
| audio-C4 | holds | 20 s rest, mute, move 12 ms, unmute at 64/512/2048/4096, direct and reflection, both CPU algorithms: 0 samples out of place | ran  |
| audio-C5 | holds | level ends at 0 (MainComponent.cpp:24203-24212); app, 8 inputs muted: 40.6 % against 58.6 % playing | ran |
| audio-C6 | holds for mutes and Output On/Off | largest step 0.0131-0.0132 of the tone at 16..4096, also with callbacks half as long as announced (tone alone 0.0131). Neighbours of it: audio-D3, audio-D4 | ran  |
| audio-C7 | holds | MainComponent.cpp:20771. App: one NaN into input 1: no NaN on any output, level unchanged | ran |
| audio-C8 | holds | LoopGuard.h:405; the spatcore test covers it | read |
| audio-C9 | holds | App: server killed stopped and running, strip in the status bar, Processing stays ON, device and sound back by themselves 5-10 s after the server. Substitute output: read | ran + read |
| audio-C10 | holds | saveSettings() 24659-24674, and no save while lost (26124) | read |
| audio-C11 | holds | getDeviceFormat() gives 48000/512 for a device that says 0; used at 21295, 21320, 21392; binaural switch guarded at 25410 | read; the jackd kills of app5 |
| audio-C12 | **holds in part** | direct sound of both CPU algorithms: exact silence at the next Start (ran). CPU reverb, feed and effect returns are emptied too (read). **Not the speaker EQ (audio-D2), not a GPU reverb (audio-D5).** The fix of the effect returns takes their cushion away (audio-D7) | ran |
| audio-C13 | holds | `processingEnabled &&` at MainComponent.cpp:23497; releaseResources() clears the shared rings | read |
| audio-C14 | holds | 32,400 filters (3 classes, all shapes, 8 to 192 kHz, 20 Hz to 20 kHz, Q 0.1 to 20, +-24 dB): none unstable | ran  |
| audio-C15 | **holds for a band, NOT for the whole EQ of a speaker** | audio-D1 | ran |
| audio-C16 | **in part** | Off/on and Stop/Start: 0 or 1 block extra, no longer 3 (app, 512 samples: 512 after each of 5 starts, 0 after each stop). The slow shrink does not fire after an interruption: audio-D9 | ran, app too |
| audio-C17 | holds | Table in samples: 0.490 ms at 44.1, 48 and 96 kHz, right ear first. See audio-D13 for tables in seconds | ran |
| audio-C18 | holds | Files kept by name, size and date (`SamplerManager.h:399`), maps by a digest of shapes and stage (`MainComponent.cpp:27264`). A recall that does change a blurred shape costs what it did | read |
| audio-C19 | holds | Cells 1, 2, [recall], 3; a note that sounds goes on through the recall; another set starts at its first cell | ran |
| audio-C20 | holds | Hand at 1 m/s, limits 0.5/2/20 m/s, ticks of 7/20/33/100 ms: no tick without movement, at most 0.1 s late where the limit allows | ran |
| audio-C21 | holds | Cue during the walk: 18 waypoints to 0, straight to the new place. Limit off clears them | ran (cue), read (limit) |
| audio-C22 | holds | Phase thrown about every 7 ticks, 5 m: biggest step 0.14 m. Shape changes to and from Random: 0.21 m | ran |
| audio-C23 | holds | Trigger on input 3 with input 2 tracked: all four go, one start per hit | ran |
| state-C5 | holds | 16-output device, output 5 deleted, one added: it is on hardware 5 (`OutputAutoPatch.h:62-71`) | ran |
| state-C6 | holds | `WFSFileManager.cpp:4392-4398`; mono and stereo back on their own hardware (SF3). Older hardware if the input was repatched since inputs.xml was stored: state-D2 | suite, file layer |
| state-C7 | **holds in part** | Empty folder: offered, copied before the change (read, SF10). **A folder that holds an older copy of the show: nothing offered, nothing said:** state-D4 | ran, file layer |
| state-C8 | holds | `EffectsSnapshotScope.h:264`, both row families, by number, ghosts counted as known | read, suite (SF8) |
| gui-C2 | **in part** | `MainComponent.cpp:20114`. Inputs: #1 moved to place 3, two clicks on dial 1 took #1 from -6 to -8 and nothing else. Outputs and Effects go through the same function. The **Map page is left out**: gui-D1 | ran (inputs), read (outputs, effects) |
| gui-C3 | holds | `MainComponent.cpp:2787`. Outputs on #3, hidden input 8 deleted: deck stays on 3. Its twin for the sub-tab has no check: gui-D6 | ran |
| gui-C4 | holds | `OutputArrayHelperWindow.cpp:1558`. Two outputs made and one put first, start still 1: array went to #1 and on, next start right. What the refresh brings along: gui-D7 | ran |
| gui-C5 | holds | `EffectsModulePanel.h:1430`, `OutputsTab.h:1960`. Effect 2 (+19.7 dB) deleted: graph and dial of effect 3 (-6.9 dB); also after a move. Reverb tab remakes its graphs at each refresh (`ReverbTab.h:336`) | ran (effects), read (outputs, reverb) |
| gui-C6 | holds | Second Enter does nothing, 1.5 s later it switches. Renamed while typing: -18 arrives. Moved while typing: nothing written, Enter, Space and + dead, status bar says why | ran |
| gui-C7 | holds | `SamplerSubTab.h:1838`: the copy is read again after each write; the add, rename and copy paths all use it | read |
| gui-C8 | holds | #4 (Flip X) and #5 dragged by either one: both go 1.00 m | ran (mouse), read (touch) |
| gui-C9 | **in part** | Constraints off, members at 9 and 12: a turn and a scale on the deck leave them outside. Barycentre with constraints on stops at 6. But the **tablet's cluster drag** is as before (gui-D3), and the clamp **squashes the cluster** on the way back (gui-D2) | ran |
| gui-C10 | holds | `ClustersTab.h:3116`. Cluster 2 = #5, #6; #8 moved to the top, then deleted: the list says 5, 6 each time | ran |
| gui-C11 | holds | `MapTab.h:3560`, `OSCManager.cpp:4896`, `:5211`. Order 3,2,1,0 with slot 3 out: a finger on slot 2 takes the cluster along | ran (Map), read (tablet) |
| gui-C12 | holds | `LightpadManager.h:446-491`: touches by finger, end on the last lift, last finger leads; ended when a pad goes, its split changes or its zone gets another input | read |
| gui-C13 | holds | `MainComponent.cpp:22250`, called at `:2431` and in `handleConfigReloaded` before the zones | read |
| build-C1 | holds | `Installer/vc-runtime.iss:35` compares Installed/Major/Minor/Bld with the version of the staged file and runs `/install /quiet /norestart` in PrepareToInstall; included by both scripts (`WFS-DIY-Installer.iss` end, `WFS-DIY-Plugins.iss:75`); compile stops when the file is missing (:13); all three workflows and `Plugin/Scripts/build-all.ps1:62` stage it; 3010 and 1638 handled | read |
| pair-C23 | holds | address written down, taken off: link and seats untouched. A change of port still gives two mains (documented) | ran |
| pair-C24 | holds | seat kept through a change of address after Take over | ran |
| pair-C25 | holds | `early` kept through `open()`; 120000 messages in 3000 random takeovers: 0 acted on twice (old: 3456), 0 lost | ran |
| pair-C26 | holds | `setLeaderAddresses`, once `/pair/ports` has come (1 s) | ran |
| pair-C27 | holds | refused once the stall alarm is up (3 s), button hidden. In the first 3 s of a stall it is still accepted (ran); Take over is then the way back | ran; the refusal itself read |
| pair-C28 | holds | both named: both told within 8 s. A main with no address in its field is not told (it has nowhere to look; read) | ran |
| pair-C29 | holds | alarm while the port is taken, gone and linked when it is free | ran |
| pair-C30 | holds | `PressLayer::listenToField`, loads do not notify | read |
| pair-C31 | holds | InputsTab.h:554 returns at `fingers == 0` | read |
| pair-C32 | holds | `exportVoice()` is held by the export itself | read |
| pair-C33 | holds | a declare's answer is kept off the line for 3 s (MainComponent.cpp:2990) | read |
| pair-C34 | holds | the first `/pair/ports` of a backup started without a show has the right ports | ran |
| network-C8 | holds | `waitFor()` loops until time, generation or exit, `OSCConnection.cpp:389-407`; used at all three retry places | read; the driver |
| network-C9 | holds | After `/remote/disconnect` and the new handshake the tablet on 5 hears 1 and 5; after picking 2 it no longer hears 1 | ran |
| network-C10 | **in part, and it does new harm** | Unknown channels, text channels, d/h, blobs, nested bundle with an unreadable element: right. Reverb without band/value, config without value, array 11: still silent (network-D5). Text arguments on `/cluster/` and `/remoteInput/positionXY`: network-D2. Log flood: network-D6 | ran |
| network-C11 | holds | `onFailed` is an argument of every `sendToQLab` call (`MainComponent.cpp:756, 782, 915, 1908`); a cue without a group asks once (`OSCManager.cpp:7803`) | read; the driver |
| network-C12 | holds | Export takes the connection's known addresses, no lookup (`OSCManager.cpp:7675-7690`); none known = failed at once | read |
| plugin-C2 | holds | Main that takes the WebSocket and never answers: on the backup after 8.5 s; disconnect while handshaking 7 ms. Without a backup nothing watches: still "Handshaking" after 12 s, Disconnect works at once (as before) | ran |
| audio-C24 | holds as decided | change_log.md:148 says it | read |
| audio-C25 | holds | partToPlay(): 2,000,000 random trims, never outside the file, never under 0.1 s (or the whole file) | ran  |
| audio-C26 | holds | reflection in place 0.2 s after a step that follows 20 s of rest, direct on and off, both algorithms | ran  |
| audio-C27 | holds at a first start; not at a Start after a mute made while stopped (audio-D6) | EffectChain.h:147, MainComponent.cpp:23519 | ran  |
| audio-C28 | holds | lastXRunCount = the device's own count, MainComponent.cpp:23983 | read |
| audio-C29 | holds | Lowest measurement zero, or all zero: refused | ran, ASan/UBSan |
| audio-C30 | holds | `LightpadManager.h:81`, `:128`, `:178`: the touch ends while its end still reaches the old input; also with two fingers | read |
| audio-C31 | holds | 1000/2000 "mm" and 1 Hz refused in under 1 s; 1 and 100 m still load (9.6 s with sanitizers) | ran |
| audio-C32 | holds | `MainComponent.cpp` updateBinauralSofaSet: status bar for a failure and for a shortened set | read |
| audio-C33 | holds | `MainComponent.cpp:626` endAllTouches, only when a whole show opens | read |
| audio-C34 | holds | `LightpadManager.h:81`, `:128`, `:178`: the touch ends while its end still reaches the old input; also with two fingers | read |
| audio-C35 | **in part** | One pad over another: no step. Two in one device block: still cut, audio-D12 | ran |
| audio-C36 | holds | 30 s period: 1.58 m in the first 2 s | ran |
| audio-C37 | holds | +5 m thirty times: stops at 50.00, one step back is 45.00 | ran |
| audio-C38 | holds | Sampler on during a movement: stays at the set's base | ran |
| audio-C39 | holds | Level on '-': preview 0.5, a pad at full pressure 0 | ran |
| audio-C40 | holds | Button on, show switch off: moves; switch on: stops there | ran |
| audio-C41 | holds | `SamplerSubTab.h:668`: given up only after it was seen, or after 500 ms with its note-off | read |
| state-C9 | holds | `InputsTab.h:8344`, `EffectsChannelPanel.h:1019` pass the stored row; `ReverbTab.h:4606`, `SetAllInputsWindow.h:887` did | read |
| state-C10 | **holds in part** | A move over MCP closes the window. **A reload that changes the order and no count leaves it open** on the old columns: state-D7 | ran |
| state-C11 | holds | `Helpers/ExportFile.h:20`; all 8 exports use `exportAsXml`, none is left with `withFileExtension` | read |
| state-C12 | holds | `SnapshotSession.h:696` trims; `OSCManager.cpp:3537` takes an old untrimmed name first | read |
| state-C13 | holds | `XmlPersistence.cpp:129` "./" | read |
| state-C14 | holds | size compared, half a copy deleted (`XmlPersistence.cpp:135`); the button takes `newestReadableBackup()` | read, suite (`linux_full_disk`) |
| state-C15 | holds | `WFSFileManager.cpp:1096`; a new folder with only inputs.xml still gets its system.xml | read, suite (SF6) |
| state-C16 | holds | `MainComponent.cpp:627`, called by complete load and by backup load, not by a recall | read |
| state-C17 | holds | `WFSFileManager.cpp:1086-1094`; the debounced save retries each minute, the exit save logs | read, suite (SF7) |
| state-C18 | holds | Titles seen: `WFS-DIY - renum-gap` for an opened show, `WFS-DIY - renum-swap (not opened)` after a plain launch | ran |
| state-C19 | holds | `WFSFileManager.cpp:2384` | read |
| gui-C14 | holds | Same show reopened with another order of inputs, outputs and effects, window open: all three rows of numbers right | ran |
| gui-C15 | holds | `InputEffectSendsSubTab.h:123`: addresses made again at each refresh | read |
| gui-C16 | **in part** | Effect moved while -20 is typed: nothing written. The show load asked for under "Before fixing" is open: -30 typed, show opened, Enter: -30 stood in the show just opened (`InputEffectSendsSubTab.h:117` compares the number only). Needs an open from elsewhere, so very rare | ran |
| gui-C17 | holds | "- 12" gives -12, en dash 7 gives -7, "-." writes nothing | ran |
| gui-C18 | holds | Pause All, Stop All, new movement, one press: paused; next press goes on | ran (inputs), read (effects) |
| gui-C19 | **in part** | Delete with a corner held: the next shape keeps its size. Choosing another layer on the deck meanwhile does the old thing: gui-D9 | ran |
| gui-C20 | holds | Gradient shape deleted in the middle of a drag: the drag and the selection go on | ran |
| gui-C21 | holds | `StreamDeckManager.h:599`, `StreamDeckDevice.h:299`. No page has a button that acts on release | read |
| gui-C22 | holds | `StreamDeckDevice.h:227`; the two reads got the same check | read |
| gui-C23 | holds | `SpaceMouseDevice.h:119`: page 1, usage 8, or not said by the system | read |
| gui-C24 | holds | Order 1,9,2,4,5..8,10..16: Tab and Shift+Tab walk it both ways round the end | ran |
| launch-C3 | holds | folder given, `.wf`, no last show, second launch with a wrong path, with a folder, with a relative path: each opens or says so in log and status bar. Wording: state-D12 | ran |
| launch-C4 | holds | `ShowHandover.h:31-39` | read, suite (`linux_show_during_start`) |
| mcp-C2 | holds | Asks for: the 16th single mute; a row of ones; a row with a 0 for a deleted output; effect_channel_set_mute; mute_array on the only array switched on. Nudges refuse enums | ran |
| mcp-C3 | holds | Reply has `stepped_over` and a note; text of the tool corrected | ran |
| mcp-C4 | holds | Undo and redo both go through, row stays 17 entries wide | ran |
| mcp-C5 | holds | "Front Left", 0, -1, 2.7, 200: refused, nothing deleted | ran |
| mcp-C6 | holds | null = last; "last", "", -1, 2.5, "3x", 1e9 refused | ran |
| mcp-C7 | holds | Two inputs and two EQ bands of one output: four notes. They say "via Unknown": mcp-D3 | ran |
| mcp-C8 | holds | `NetworkTargetTools.h:25-37`, by the enum; tool text corrected | read; ran for an OSC target only |
| build-C2 | holds | 378 of 384 addresses sent with a legal value, each read back (through its own tool but for two): all stored where the tool writes. (The other 6: 4 tier-3, 2 mute rows.) The stage lost its chance: mcp-D2 | ran |
| build-C3 | holds | `ReverbTab.h:2207-2213` with the band; the five wrong ones are gone | read; the driver |
| build-C4 | holds | manifest: visualisation_only = the 6 toggles, floor_reflections = 9, every domain has parameters | ran |
| build-C5 | holds | generator: 2 warnings (reverbCommonAtten, reverbDistanceAttenuation); units and enum texts right; white/black limited per layer by the tool (50 on layer 0 refused) | ran |
| build-C6 | holds | 10 is stored by MCP and by OSC, 10.5 is refused by MCP (OSC above 10 not sent). With 20 put back in a copy `audit_param_bounds.py` reports one drift, so it sees band rows now | ran |
| build-C7 | holds | a changed word in `wfs_codegen_config.py` regenerates without `--force`; the committed manifest is up to date; 31 of 31 generator tests pass | ran |
| build-C8 | **in part** | bodies of the prompts, knowledge page, effect_id, channel_id_kind are right. Still wrong: the same prompt says deletion is Tier 3, its description says "load is Tier 2, delete is Tier 3", README says the assistant recalls snapshots (mcp-D1 and mcp-D6) | ran / read |
| build-C9 | holds | 5 minutes in README and in help.mcp.body of all 17 files | ran |
| build-C10 | holds | `--user`, `--system`, folder, no argument (one there / both there / none), unknown option, sudo refused: all as promised | ran |
| build-C11 | holds | old package with libwfs_hip/cuda.so, gpu/, WFS-DIY.bin, new one over it: all gone, and the loss of AMD is said | ran |
| build-C12 | holds | started by name from another folder, CPU-only package: 96 tools, knowledge page read, labels right on a screenshot. Old package: 85 tools, "Resource file missing on disk" | ran |
| build-C13 | holds | `Exec="/tmp/homes/Front of House/.local/bin/WFS-DIY"`, launcher starts from such a home. The entry itself was not started by a desktop | ran |
| build-C14 | holds | `release.yml:138` throws for cudart64, nvrtc64 (without .alt), nvrtc-builtins64, and opencv_videoio; `build-app-tarball.sh` stops without libnvrtc-builtins | read |
