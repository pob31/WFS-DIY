# WFS-DIY: audit of the changes since beta75 (2026-12-27)

What pull request #31 (WFS-DIY, `4e3ffca`..`8569f78`, merged as `5dc3e21`) and pull request #44 (spatcore, `b5172c6`..`6f3e6d7`) changed since v1.0.0beta75. Follows `WFS-DIY-audit_20261226.md`. Nothing in the code was changed.

**For the session that makes the fixes:** start with section 2 (what to leave alone, and the order of work). Sections 7 and 8 have fixes that were tried on Linux, as patches. Section 6 lists what only the real machines can check.

## 1. Summary

**The changes hold up: no High, 15 Medium, 25 Low.** Section 2 has the order. Most findings sit where a fix covers the case it was written for and misses a neighbour.

**One older bug is serious.** With the CPU Output Buffer algorithm, a speaker whose delay works out at 0 plays the source **one second late**, at full level (old-1, High). Minimal Latency does it on the nearest speaker, and so does a System Latency larger than the travel time to the speaker. beta75 has it too, and the fix is three lines. It is not urgent: hardly anyone is expected to use that algorithm.

- Every Medium was reproduced a third time, after the two readers, with a test program or on the running app.
- For 12 of them, and for old-1 and old-2, a fix was tried and measured (sections 7 and 8). Two of the obvious fixes turned out to be harmful or incomplete by themselves: see audio-B1 and audio-B2.
- Nothing was found that mixes up the two conventions (a position's azimuth 0 is upstage, an orientation of 0 faces the audience).

Security findings are not in this file. They are reported to the maintainer separately.

### Status: what has been fixed since

On the branch `fix/audit-since-beta75`: every Medium of section 3, old-1, and the Lows below. The prototypes of section 8 were the starting point; where the fix differs, it is because of what reading them in place showed:

- **gpu-B1:** the GPU reverbs skip a second `prepare()` when nothing they know of has changed, and the engine's block is 1024 at a device block of 1024 as at 2048. Going from one to the other kept the depth of one block. The depth is now part of what they compare.
- **audio-B1:** the skip never goes into the cushion. Otherwise a `late` counted too high would leave every later pull short.
- **audio-B2:** an input that has been muted since the show was opened has no "last open outputs": all the outputs with Minimal Latency on are taken.
- **network-B1:** the table is marked as converted before it is written. With the receiver listening, it was read back and converted twice. The receiver reloads after the change, not within it, because during a load the channels are not in place yet.
- **mcp-B2:** a redo whose object is gone leaves the history as well. It blocked every redo below it.
- **mcp-B3:** the places are collected as the assistant writes, on the message thread. The prototype read the tree from the server's thread.
- **plugin-B3:** no switch, as suggested: the label next to Theta says "0° upstage" or "0° audience".

Lows fixed: audio-B3, audio-B4, network-B12, network-B13, network-B14, mcp-B6, mcp-B8, mcp-B9, state-B2, state-B4, gui-B2, gui-B5, old-3, old-6, old-7.

The other Lows (network-B3 to B11, mcp-B7, state-B3, gui-B3, gui-B4, old-4, old-5) are fixed on the branch `fix/audit-remaining-lows`. network-B3 led to an older fault next to it: a UDP target given by name was sent to the first address found for it, an IPv6 one on most Windows computers, which the IPv4 socket cannot reach. Names are looked up as IPv4 now, away from the message thread.

Read, not tested: network-B5 (two tablets need two addresses), network-B11 (needs a DNS server that does not answer), state-B3 (needs two accounts), gui-B3 and gui-B4 (by hand), old-4.

**old-2, first half:** only the outputs a show has are worked out, as the maintainer proposed, and only the reverb nodes it has: the 32 places for those counted in the same way in the reverb sends, which the audit had not seen. That also completes audio-B2.

Still open: what a speaker that is in the show but not in this venue should do. It gets its own session.

## 2. Order of work

### What the maintainer said on 2026-12-27

- **There are few users so far**, going by the downloads. No need to worry much about existing shows and DAW sessions.
- **Everybody is probably on the Input Buffer algorithm, on the CPU.** The Output Buffer algorithm is probably not used at all, nor is ADM-OSC. So old-1 can wait; its rating is for what it does when that algorithm is chosen.
- **old-2 is not for this round.** Speakers that are not used raise a larger question: adapting a show to a venue, with arrays that grow or shrink. That gets its own session, after this audit. The patch for old-2 is therefore kept apart from the others, and section 7 has what was measured.

### Not decided: take the suggestion unless told otherwise

| | Question | Suggestion |
|---|---|---|
| plugin-B3 | A Track added to an old DAW session counts azimuth from the other side than its neighbours. | With few old sessions about, no switch: write next to Theta which side 0 is, and say it in the documentation. |
| mcp-B6 | Which mute calls should ask first: by name, or by what they do? | By result: ask when the new row mutes every output. |
| network-B2 | What a negative offset radius means when sent again. | It is the opposite way from the direction last asked for, as in the patch. |

### Order

1. **state-B1** (wrong tracking IDs, saved into the show), **plugin-B1** (takes the DAW down), **network-B1** (tags move the wrong performers).
2. **audio-B1 with gpu-B1, in one change.** audio-B1 also concerns the plain CPU setup. It has three parts, and the third must not be left out: without it, buffers above 1024 get holes in the reverb even with gpu-B1 fixed. Test both together.
3. **The assistant's undo together:** mcp-B1, B2, B3, B5 and B9 have one common fix in `MCPUndoEngine`, and B4 needs the same place.
4. **audio-B2, its own part only.** It cures the layouts with the origin in the middle of the stage. In the default layout the pitch still bends until old-2 is done.
5. gui-B1, network-B2, plugin-B2 and B3, then the Lows.
6. **old-1** whenever spatcore is being changed anyway, and in any case before old-2: that one makes a delay of exactly 0 more common, and so the one-second fault too.

## 3. Medium

"Since beta75": **new** = beta75 did not do it; **worse** = beta75 did it less; **gap** = as in beta75, but listed as fixed or promised by the changelog.

| ID | Since beta75 | Where | Issue |
|---|---|---|---|
| state-B1 | new | `Source/Parameters/WFSFileManager.cpp:3206` | Recalling a snapshot sets the tracking ID of every input above 32 to 32: they all follow tracker 32, and the next save keeps it |
| gpu-B1 | new | `spatcore/gpu/GpuAsyncPipeline.h:191` | With a GPU reverb and a device buffer above 1024 samples, much of the reverb is silence for as long as it runs: a third at 1536 samples, half at 2048 |
| audio-B1 | worse | `spatcore/reverb/ReverbEngine.h:206` | After a hold-up of the reverb feed the whole reverb stays late until Stop and Start, by up to 171 ms in the test |
| audio-B2 | worse | `Source/DSP/WFSCalculationEngine.cpp:1978` | In Minimal Latency, muting or unmuting a whole input or effect return still bends its pitch, by up to two semitones |
| network-B1 | new | `Source/Parameters/WFSValueTreeState.cpp:4320` | After "Take the file's numbers" or an AI renumbering, MQTT tags move the wrong sources or stop tracking |
| network-B2 | worse | `Source/Network/OSCManager.cpp:2938` | A negative offset radius over OSC puts the source on alternating sides, one side per message |
| plugin-B1 | worse | `Plugin/Source/Shared/OscTransport.cpp:68` | A Custom-profile address without its leading slash, or with a space in it, takes the DAW down at the next move |
| plugin-B2 | new | `Plugin/Source/Shared/TargetProfile.cpp:410` | Custom profile: a `positionXYZ` or `positionAed` address without `{id}` does not say which source it is for, and of two Tracks moving together one is never sent |
| plugin-B3 | new | `Plugin/Source/Track/TrackProcessor.cpp:234` | A Track newly inserted in an old DAW session counts azimuth from upstage while the others count from the audience, and nothing shows it |
| mcp-B1 | new | `Source/Network/MCP/MCPUndoEngine.cpp:899` | Undoing an AI edit of a gradient map or a sampler set changes the screen but not the sound |
| mcp-B2 | new | `Source/Network/MCP/MCPUndoEngine.cpp:899` | AI undo reports success and changes nothing when the shape, sampler set or network target was replaced or deleted since |
| mcp-B3 | worse | `Source/Network/MCP/MCPUndoEngine.cpp:287` | After an assistant has placed inputs in batches, every position write of other inputs searches the whole AI history: the app slows down for the rest of the session |
| mcp-B4 | gap | `Source/Network/MCP/tools/SetParameterTool.h:326` | Undoing an AI change to Shared Position, or an assignment to such a cluster, leaves the inputs stacked on one point |
| mcp-B5 | gap | `Source/Network/MCP/MCPUndoEngine.cpp:401` | A second AI undo, or a redo, overwrites a value the operator set in between |
| gui-B1 | new | `Source/MainComponent.cpp:20130` | While the show runs, the Map no longer shows a playing sampler, and an effect return stopped in mid-movement stays drawn where it was |

## 4. Older than beta75, found on the way

Not part of the changes. All of these are the same in beta75.

| ID | Severity | Where | Issue |
|---|---|---|---|
| old-1 | **High** | `spatcore/wfs/OutputBufferProcessor.h:467` | CPU Output Buffer: a delay below one sample comes out one second later, at full level |
| old-2 | Medium, left for a later session | `Source/DSP/WFSCalculationEngine.cpp:1732`, `:2389`, `:3346` | Outputs the show does not have count as speakers standing at the origin, in Minimal Latency and in Common Attenuation |
| old-3 | Low | `spatcore/controllers/lightpad/LightpadTypes.h:79` | The Sampler tab reads past a 3-entry table when an input's pad zone is 12 or more, and may show a wrong pad name |
| old-4 | Low | `Source/Network/OSCQueryServer.cpp:128` | The OSC Query server's listener is removed without a lock while its thread may be calling it: a client that closes just as the server stops could crash the app |
| old-5 | Low | `Source/gui/ClustersTab.h:276` | Switching a cluster to Shared Position by hand moves its members without an undo step: Ctrl+Z restores the mode only (read, not run) |
| old-6 | Low | `Source/gui/effects/EffectsModuleDescriptors.h:117` | The modulation phase shows as "90.00" without its degree sign: the unit is a UTF-8 literal given to `juce::String` as ASCII (read, not run) |
| old-7 | Low | `Plugin/Source/Master/MasterEditor.cpp:87` | Custom profile rows are used at every keystroke, so a moving Track sends to half-typed addresses |

## 5. Low

| ID | Since beta75 | Where | Issue |
|---|---|---|---|
| audio-B3 | gap | `spatcore/wfs/OutputBufferProcessor.h:499` | The CPU Output Buffer workers still allocate memory for every 64 samples (s5-audio-2 is listed as fixed) |
| audio-B4 | new | `Source/MainComponent.cpp:19461` | At 96 and 192 kHz, Start can give a tick at the level the reverb had at Stop |
| network-B3 | worse | `Source/Network/OSCManager.cpp:6842` | With two QLab targets, one entered by name gets an empty group, and the app says the export is done |
| network-B4 | gap | `Source/Network/OSCManager.cpp:4092` | Two clusters dragged at once from tablets still lose one of the two moves (network-N24 is listed as fixed) |
| network-B5 | new | `Source/Network/OSCManager.cpp:2066`, `:5530` | When one tablet disconnects, a pinch in progress on another is applied a second time and the cluster jumps |
| network-B6 | new | `Source/Network/OSCManager.cpp:4887` | A channel selected on one tablet is not sent to it when another tablet selects one right after |
| network-B7 | gap | `Source/Network/OSCManager.cpp:2673` | QLab and the DAW writing different axes of one input at the same moment: the change is credited to the wrong one, so the plugins miss it or get their own back |
| network-B8 | gap | `Source/Network/OSCManager.cpp:4692` | Many misspelt OSC addresses are still dropped without a word in the log |
| network-B9 | gap | `Source/Network/OSCManager.cpp:367` | A taken ADM-OSC or tracking port is not shown in the status bar, and one shared with another JUCE program is not noticed at all |
| network-B10 | new | `Source/Network/OSCConnection.cpp:392` | A TCP target that accepts and closes at once is tried twice a second for ever, with two log lines each time |
| network-B11 | new | `Source/Network/OSCConnection.cpp:25` | Quitting while a TCP target given by name is being looked up on a DNS server that does not answer: 4 s, then the app aborts |
| network-B12 | new | `Source/Network/TrackingMQTTReceiver.cpp:255` | If the broker connection drops during a very large message, tag tracking can stay deaf after reconnecting |
| network-B13 | gap | `Source/Parameters/WFSValueTreeState.cpp:6286` | In a new show with a gap in the channel numbers, the first MQTT tags an assistant writes land on the wrong channels |
| network-B14 | gap | `Source/Parameters/WFSFileManager.cpp:4426` | MQTT tags of an older network file loaded on the Network tab go wrong if inputs are moved or deleted before tracking starts |
| mcp-B6 | gap | `Source/Network/MCP/tools/MuteTools.h:220` | "invert" and "mute_array" can silence a channel on every speaker without asking |
| mcp-B7 | new | `Source/Network/MCP/tools/SetParameterBatchTool.h:556` | Batch replies and the state dumps still give the cluster order as list places, not channel numbers |
| mcp-B8 | gap | `Source/Network/MCP/MCPParameterValidation.h:192` | `true` is stored in a numeric parameter without a range check |
| mcp-B9 | gap | `Source/Network/MCP/MCPUndoEngine.cpp` | Undoing an AI change of a cluster's order after inputs were moved puts other inputs in the order |
| state-B2 | new | `Source/MainComponent.cpp:16542` | After a reordered show is opened from a file manager, the next channel edit moves the scope of the next snapshot to other inputs |
| state-B3 | gap | `Source/Helpers/ShowHandover.h:24` | On a Linux computer with several accounts, a second launch opens a second app |
| state-B4 | gap | `Source/Parameters/WFSFileManager.cpp:3383` | Backups of snapshots and templates with a comma or a semicolon in the name are never cleaned up |
| gui-B2 | gap | `Source/gui/InputsTab.h:8204` | After the tracking-conflict dialog brings its input back, the Cluster selector or the Tracking button shows the opposite of what was stored |
| gui-B3 | gap | `spatcore/controllers/lightpad/LightpadManager.h:436` | A finger still on the Lightpad moves another input after a show load, a recall of zones or a pad change ended its touch |
| gui-B4 | gap | `Source/gui/SamplerSubTab.h:1079` | A set position being typed is lost when a cue changes the active set, and the box then writes to the new set |
| gui-B5 | gap | `Source/gui/SystemConfigTab.h:2665` | After an interface with more than 64 outputs is connected, the binaural list still ends at 63-64 until the patch is edited |

## 6. What was run, and what was not

Eighteen readers: nine areas, one to find and one to disprove each finding. No finding was refuted; several were rated lower or had their trigger corrected. Everything ran on Linux, on copies.

| Check | Result |
|---|---|
| App (Debug), `spatcore-tests`, `WFSPluginLinkTest` | Build and pass |
| Every `WFS_TEST_*` self-test; `ENGINE_RECONFIG` on a dummy JACK device (64 in, 64 out) | Pass. `RENDER_UI` only draws pictures and was not run |
| Every control-replay driver except `midi_snapshot_check` (Windows only) | Pass, but for the two below |
| `edge_cases_check` | 27 of 29 on Linux. Its own UDP holder sets `SO_REUSEADDR`, which lets both sockets have the port there. Without that flag: 29 of 29. See network-B9 |
| `mcp_replay` | Differs from its golden only in the temp folder's path, as before |
| MCP generator | Its 29 tests pass; the committed JSON is what it makes from the CSVs |
| App under the thread sanitizer: 5 drivers and the engine self-test | No race in the new code. Reported: the gain and delay tables shared as plain floats, by design; the vendored web-socket server at shutdown (old-4). `tcp_target_check` failed its "given up, and connected to again" there: the app is too slow in that build to fill the socket in the time the driver allows |
| App under the address and undefined-behaviour sanitizers: 16 drivers, and the OSC fuzzer over UDP and TCP | One report, old-3 |
| `spatcore-tests` under the address and undefined-behaviour sanitizers | Pass, no report |
| `spatcore-tests` under the thread sanitizer | Pass. Three harmless reports, none new: JUCE's "cleared" flag set to the same value by two reverb workers, a feed that reads what is being overwritten in the test that holds it up, and old-4's server |
| Repo checks: kernel hashes, spatcore dependencies, Experiments paths | Pass |

**Only the real machines can check:**

- GPU reverbs (CUDA, Metal, HIP) at buffers of 1536, 2048 and 4096 samples, before and after the fix of gpu-B1; how long a GPU FDN takes to rebuild when Size is moved.
- The offline renders. old-1 moves routes with no delay by one sample in the Output Buffer renders, and old-2, when it is done, changes renders that use Minimal Latency or Common Attenuation. Those baselines have to be made again; the GPU kernels are not touched, so their hashes stay.
- The plugins in a DAW, with sessions of 0.0.12. An address without a slash in the Custom profile (plugin-B1) on Windows and macOS.
- Real tablets, a real broker, a Lightpad, QLab on two machines.
- Port sharing on Windows and macOS (network-B9).

**Not covered:** the Metal and HIP sources were read, not compiled. Installers for Windows and macOS were read, not run. No old show files other than the golden project were at hand.

## 7. Details

"Tried" says what a prototype of the fix did. The prototypes are the patches in section 8. They cover the entries marked **patch**. They were run on Linux only and are a starting point, not a reviewed change.

### Older, High

#### old-1: with the CPU Output Buffer algorithm, a delay below one sample comes out one second later (patch)

`spatcore/wfs/OutputBufferProcessor.h:467`, `:566-583` (direct), `:609-629` (floor reflection)

- **Mechanism:** for each sample the worker reads the delay line at the write position, clears that cell, and then adds the inputs at write position + delay. At delay 0 the input goes into the cell that has just been read, and comes out when the line has gone round once: 1 s. Between 0 and 1 sample the part `1 - fraction` does the same. The GPU version knows this: `CudaObKernels.h:16-20` describes the fault, and `CudaObBackend.cpp:473` keeps the delay at 1 sample or more. The CPU version never got that limit.
- **Trigger:** Processing Algorithm = Output Buffer (CPU), and a route whose delay works out at 0. In Minimal Latency that is the nearest speaker of every source, unless old-2 hides it; effect returns have Minimal Latency by default. In Acoustic Precedence it is every speaker whose travel time is shorter than the System Latency entered (5 ms is 1.7 m).
- **Check:** a click into the running app over JACK, all outputs recorded. Minimal Latency: nearest speaker at 1016.0 ms with the Output Buffer, at 16.0 ms with the Input Buffer, same level. Acoustic Precedence with System Latency at 5 ms and the source 1 m behind the speakers: the three nearest speakers at 1010.7 ms instead of 10.7 ms.
- **Fix:** keep the direct and the floor-reflection delay at 1 sample or more, before the smoother and after it. One sample (0.02 ms) is what the GPU version does.
- **Tried:** the same speakers at 10.69 ms; nothing left at 1 s.
- **Test to add:** in `spatcore-tests`, an impulse through `OutputBufferProcessor` with delay 0, 0.5 and 1 sample must come out within the first block.

### Medium

#### state-B1: recalling a snapshot sets every tracking ID above 32 to 32 (patch)

`Source/Parameters/WFSFileManager.cpp:3174`, `:3206`; `Source/Parameters/WFSParameterDefaults.h:480`

- **Mechanism:** a new channel's tracking ID is its number (`WFSValueTreeState.cpp:6549`), up to 64, but the bounds table ends at 32. Recalls now write through the store's gate, which clamps. A project load rejects such a value instead, and the channel keeps its number, so nothing was ever wrong before the first recall.
- **Trigger:** more than 32 inputs, a snapshot stored and recalled with the default scope. Tracking has to be on for the inputs to move; the stored values are lost either way, and a save keeps 32.
- **Check:** 40 inputs on the running app: IDs of 31, 32, 33, 36, 40 before the recall 31, 32, 33, 36, 40; after it 31, 32, 32, 32, 32. Nothing in the log.
- **Fix:** `inputTrackingIDMax` = `maxInputChannels`. With it: the selector (`InputsTab.h:1375`, a literal 32), its comment, `WFS-UI_input.csv:33` (range and "1 to 32"), then regenerate the MCP tools, and `knowledge_tracking.md:93`. See whether the tablet app has a limit of its own.
- **Tried:** the IDs survive the recall.
- **Note:** a show already saved after such a recall cannot be told from one where 32 was chosen. Only builds after beta75 did this.

#### gpu-B1: GPU reverbs drop out for good at device buffers above 1024 samples (patch, with audio-B1)

`spatcore/gpu/GpuAsyncPipeline.h:177-192`; depth in `ReverbFDNAlgorithmGPU.h:85`, `ReverbIRAlgorithmGPU.h:95`, `ReverbSDNAlgorithmGPU.h:85`

- **Mechanism:** the engine works in blocks of at most 1024, so a device block of 2048 runs two of them back to back, each a push and a pop. The pipeline is `ceil(20 ms / block)` deep, which is 1 at 1024 samples: the second pop always comes before the GPU can have answered. In beta75 that underrun left one block more in the ring, and from then on both pops were served. Now the late block is thrown away when it arrives, so the second pop fails again, on every device block.
- **Trigger:** FDN, SDN or IR on a GPU, 44.1 or 48 kHz, a buffer above 1024. DirectSound opens at 2560 by default. At 96 kHz it takes more than 2048.
- **Check:** the real `ReverbFeedThread`, `ReverbEngine` and pipeline with a fake GPU of 0.2 ms, in real time. Silent part of the reverb: 0 % at 1024, 33 % at 1536, 50 % at 2048, 60 % at 2560. beta75: none after the start.
- **Fix:** a depth of at least the device block divided by the engine's block, rounded up: `max(ceil(20 ms / block), ceil(device block / block))`. One less still fails (2560 at depth 2: 20 % silent; 4096 at depth 3: 25 %).
- **Tried:** no underrun and no gap at 64, 1024, 1100, 1536, 2048, 2560 and 4096, and at 96 kHz. The latency only grows where it has to: one block (21 ms) at 1536 and 2048.
- **Test to add:** `testGpuPipelineComesBackOnTime` pushes and pops one block per period. Add device blocks of 1100, 1536, 2048, 2560 and 4096 through `ReverbEngine`, and ask for no silence after the start.

#### audio-B1: after a hold-up of the reverb feed, the reverb stays late until Stop and Start (patch, with gpu-B1)

`spatcore/reverb/ReverbEngine.h:206-222`; `spatcore/reverb/ReverbFeedThread.h:310-352`. Gap in audio-N10

- **Mechanism:** while the feed is held up the callback plays the cushion and then silence, and `pullNodeOutput` does not remember how much. When the feed comes back it now makes up every block, up to 16, so the engine gets one block for every callback although some were already played as silence. The surplus stays in the output rings. The GPU pipeline and the CPU renderer discard such a surplus; this ring does not. A slow block of the reverb engine itself does the same, and so does the time a GPU reverb takes to be built: since beta75 also when FDN Size is moved.
- **Trigger:** the feed thread wakes late by more than the cushion once: one block at 512 samples. A CPU spike, or Linux without realtime permission.
- **Check:** delay added, in ms, by a hold-up of N blocks:

  | Block, hold-up | beta75 | now | with the patch |
  |---|---|---|---|
  | 512, 1 block | +10.7 | +10.7 | 0 |
  | 512, 3 blocks | 0 | +32.0 | 0 |
  | 512, 20 blocks | 0 | +170.7 | 0 |
  | 256, 4 blocks | -10.7 (cushion gone) | +10.7 | 0 |
  | 256, 40 blocks | -10.7 (cushion gone) | +74.7 | 0 |

- **Fix, three parts:**
  1. In `pullNodeOutput`, count per node what was replaced with silence, and skip that much, with a short crossfade, as soon as the ring holds more than this block needs.
  2. Take off that count what will never arrive: samples a full input ring refused, and the blocks beyond the 16 that `skipWhatWasOverwritten` makes up. Otherwise the skip eats the cushion.
  3. Make the cushion large enough for one pull: device block + engine block - their greatest common divisor. **Without this part the fix makes buffers above 1024 worse:** the cushion is one engine block there, and today the lasting surplus hides that. With parts 1 and 2 only, 16 % of the reverb was silent at 1536.
- **Tried:** the table above, with the CPU reverb; the buffer sizes of gpu-B1 with both. The normal latency is unchanged, and the few dropouts there were at the start above 1024 are gone as well.
- **Test to add:** the table, in `spatcore-tests`: withhold N wakes and measure an impulse to the first echo.

#### audio-B2: Minimal Latency still bends the pitch when a whole input is muted (patch; the rest comes with old-2)

`Source/DSP/WFSCalculationEngine.cpp:1732`, `:1978-1997` (inputs), `:2213` (stereo slices), `:2389`, `:2432-2461` (effect returns). Gap in audio-N4

- **Mechanism:** a muted route keeps its own delay now, but a muted output is still left out of the search for the shortest delay, which is what Minimal Latency subtracts from all of them. When every output of the input is muted, either nothing is found and nothing is subtracted, or one of the outputs the show does not have is found (old-2). The delays then step by the difference and glide there over 100 ms while the level takes 50 ms.
- **Trigger:** an input in Minimal Latency, or an effect return (their default), and Mute All, then Unmute All, or a cue that does it.
- **Check:** pitch change of a speaker 20 ms into the unmute, from the app's own calculation:

  | Scene | now | with the fix below | with old-2 as well |
  |---|---|---|---|
  | Origin at the front edge, source (5, 2) | 157 cents | 157 cents | 0 |
  | Origin at centre stage, speakers at y = -5, source (1.5, -2) | 200 cents | 0 | 0 |
  | Ring of 16 | 198 cents | 0 | 0 |

  In beta75 the speaker with the shortest delay did not bend, and the far ones bent as much or more.
- **Fix:** remember per source which outputs were last open. While none is open, search among those. In the default layout, with the origin at the front edge, one of the outputs of old-2 is found instead, so nothing changes there until old-2 is done. Muting only the array with the nearest speaker still moves the minimum, as it always did.
- **Tried:** the table. With old-2 as well, 0 cents in all eight scenes tried, on all speakers.

#### network-B1: renumbering the channels leaves the MQTT tag table behind (patch)

`Source/Parameters/WFSValueTreeState.cpp:4320` (`assignInputChannelNumbersBySlot`), `:3556` (`compactChannelNumbersToDisplayOrder`)

- **Mechanism:** the table is now kept by channel number, so that it follows a channel that is moved. These two give channels new numbers in place, and carry along the effect sends and the tracking ID, but not the tags. beta75 kept the table by place, where a new number changed nothing.
- **Trigger:** MQTT tracking, and "Take the file's numbers" when loading, importing or recalling, or `input_renumber`.
- **Check:** relabelling Anna, Ben, Cleo, Dan (1 to 4) as 2, 1, 3, 14 gives Anna Ben's tag, Ben Anna's, and Dan none.
- **Fix:** read the table with `getMqttTagsByNumber()` before the first number changes (an older table is in slot order until then), move it with the same map as the sends, and make `OSCManager` reload it (`loadMQTTMapping`) when the property changes: the receiver has a copy.
- **Tried:** everyone keeps their tag, from a table by number and from an older one. A tag waiting for a number that no channel has stays, unless a channel takes that number. The reload in the receiver was built, but not tried with a broker.

#### network-B2: a negative offset radius over OSC flips the source at every message (patch)

`Source/Network/OSCManager.cpp:2938-2941`, `:2961-2966`. Gap in network-R21

- **Mechanism:** the direction is read back from the stored X/Y/Z, which the previous negative radius has already turned round. beta75 dropped the sign: wrong, but steady.
- **Trigger:** the same cue twice, or a fader or fade through 0.
- **Check:** from X = 2, `/wfs/input/offsetR 1 -2` three times gives X = -2, +2, -2. Along Y, 3, -3, 3 ends at -3. Passing through 0 loses the direction.
- **Fix:** keep per input the direction these addresses were last given, as long as the value is still where they put it, like `admPolarHeld` for ADM, and apply the sign to that. `position...` goes through the same lines, but its documented range starts at 0.
- **Tried:** -2, -2, -2; 3, -3, 3 back to 3; and a fade through 0 keeps its direction, cylindrical and spherical. One consequence: after `offsetR -2`, an `offsetTheta` turns the source with the negative radius kept, so theta 0 points to the audience.

#### plugin-B1: an address with a typing mistake in the Custom profile takes the DAW down

`Plugin/Source/Shared/OscTransport.cpp:46-69`; `Plugin/Source/Master/MasterEditor.cpp:87-99`

- **Mechanism:** each keystroke in a row is stored and used at once. `juce::OSCAddressPattern` throws for an address that does not start with `/` or has a space in it, on the message thread, where nothing catches it. The single-value rows did this in beta75 too; `positionXYZ` and `positionAed` were not read then, so a project saved with a bad address there crashes only now.
- **Check:** the real editor, connected, a Track moving: typing `src/x` ends in `terminate called after throwing an instance of 'juce::OSCFormatError'` at the first letter. Typed correctly from its slash on, an address never does it.
- **Fix:** check the address in the three send functions, and send nothing for a bad one (catch `OSCFormatError`, or test it once when the profile changes). Mark the row in the editor, and also check what `setStateInformation` loads. Using the row on Return or when leaving it, instead of at each keystroke, settles old-7 as well.
- **Test to add:** `WFSPluginLinkTest`: `src/x`, `/two words` and an empty row in the Custom profile, connected and moving: nothing sent, no exception; then a good address works.

#### plugin-B2: a combined position without `{id}` does not say whose it is

`Plugin/Source/Shared/TargetProfile.cpp:409-416`; `RateLimiter.cpp:47-59`; `OscTransport.cpp:63-69`

- **Mechanism:** a single-value row puts the channel number in front of the value when the address does not name it (`oneFloat`). The combined rows send the three values only, and the rate limiter keeps one pending message per address, so two Tracks overwrite each other. `WFS-UI_plugins.md:56` gives the rule for the whole profile.
- **Check:** two Tracks moving, `positionXYZ` = `/src/xyz`: only input 2 arrives, as `/src/xyz ,fff 105 0 0`. With `/src/{id}/xyz` both do.
- **Fix:** send `/src/xyz 3 x y z` when the address does not name the channel, and keep the pending messages by address and channel. The ADM-OSC profile uses the same event with a path that already names the object, and must not get the number.

#### plugin-B3: a new Track in an old DAW session counts from the other side

`Plugin/Source/Track/TrackProcessor.cpp:228-236`; `TrackProcessor.h:115`

- **Mechanism:** the convention belongs to each Track. It becomes "audience" only when that Track's own state is restored without the marker. A freshly inserted Track has no state and counts from upstage. Duplicating a Track copies its state and is safe.
- **Check:** three Cylindrical Tracks at R 6, theta 30: from an old session Y = -5.196, duplicated from it -5.196, newly inserted +5.196. The app's Map shows the real place, so the operator sees the error but not its cause.
- **Fix:** write next to Theta which side 0 is, and say it in `WFS-UI_plugins.md` section 3.2. Not a switch, see section 2.

#### mcp-B1: AI undo of a gradient map or sampler edit does not reach the sound (patch)

`Source/Network/MCP/MCPUndoEngine.cpp:833-855`, `:899`, `:912`

- **Mechanism:** these edits are now recorded on their node, and undone by writing the node. The older route, `replaySubTreeWrite`, also ran the hooks that rebuild the gradient raster and reload the sampler; it is no longer reached.
- **Check:** `rebuildGradientMapForInput` runs once for adding a shape and once for its fill value, and not at all for undo and redo. For the sampler, read only.
- **Fix:** send the gradient, sampler and network-target tools through `replaySubTreeWrite` again. Effects keep the node route: one of their writes changes many values.
- **Tried:** once each for undo and redo.

#### mcp-B2: AI undo reports success on something that was replaced or deleted (patch)

`Source/Network/MCP/MCPUndoEngine.cpp:899`, `:912`

- **Mechanism:** the record holds the tree node. `isValid()` stays true for a node taken out of the tree, so the write goes to an orphan. The gradient editor replaces all shapes of a layer at every edit, the Sampler tab replaces a set, a snapshot recall replaces both.
- **Check:** fill 1.0, the AI sets 0.2, a snapshot with that state is recalled, undo: "Undid ... after_applied 1.0", and the saved file still has 0.2.
- **Fix:** find the node again from the tool's arguments, as `replaySubTreeWrite` does, and refuse with a reason when it is gone.
- **Tried:** the fill is back at 1.0. After a target was renamed and deleted, the undo says that it no longer exists.
- **Trap:** a refused record goes back to the top of the history, so one whose object is gone would block every later undo. Mark it not undoable, and the next undo steps over it.

#### mcp-B3: every position write searches the whole AI history (patch)

`Source/Network/MCP/MCPUndoEngine.cpp:249`, `:276-300`

- **Mechanism:** a write is let through when any record ever named that parameter, on any channel. The records are then searched newest first, each with all its sub-writes resolved, until one names this channel. When none does, all 100 are searched.
- **Trigger:** some batches of positions for part of the inputs, then OSC, ADM-OSC, AutomOtion or a drag on the others. Tracking writes offsets and is not affected.
- **Check:** 32 inputs moved over OSC 25 times a second, Debug build: median reply time 1.5 ms without records, 194 ms after 15 batches of 96.
- **Fix:** keep a set of the places the records wrote (`placeKey`), and return at once for any other.
- **Tried:** 4.3 ms and 7.5 ms.

#### mcp-B4: undoing Shared Position leaves the inputs stacked (patch)

`Source/Network/MCP/tools/SetParameterTool.h:318-344`, `SetParameterBatchTool.h:418`, `MCPGeneratedToolLoader.cpp:612-657`

- **Mechanism:** writing the mode, or putting an input in such a cluster, moves the members' positions. The record holds the mode or the cluster number alone.
- **Check:** X of inputs 3 and 4 before -4 and 5, shared -4 and -4, after the undo still -4 and -4. An input assigned and undone: from 6 to -4, and it stays there.
- **Fix:** for `inputCluster`, `clusterReferenceMode`, `clusterInputOrder` and `inputTrackingActive`, watch the Position nodes of all inputs and the node of the parameter itself. During the undo hold the cluster rules back with `ScopedDeferredClusterRules`, as a recall does; otherwise the first value written back is moved again by the rule.
- **Tried:** the mode, the assignment and a batch, undo and redo.
- **Trap:** in a batch the parameter is then in the record twice. See mcp-B5.

#### mcp-B5: AI undo and redo overwrite what the operator set in between (patch, also mcp-B9)

`Source/Network/MCP/MCPUndoEngine.cpp:383-460`, `:677-738`. The changelog says undo is refused when the value has been changed since

- **Mechanism:** the check asks who wrote last, and lets "the AI" pass. An undo is itself a write of the AI, and hides the operator's value it has just put back. Redo has no check.
- **Check:** the AI sets -10 dB, the operator -20, the AI -30. The first undo gives -20, the second 0: 20 dB louder, without a word. The AI sets -10, undo, the operator sets -20, redo gives -10.
- **Fix:** compare the value stored now with the one the record left there (for a redo: found there), whoever wrote it. In a chain of records compare each with what the next one will leave.
- **Tried:** both are refused and the operator's value stays. Three changes in a row still undo and redo one by one, and `mcp_undo_check` (24 checks) and `mcp_coverage_check` (128) pass.
- **Traps:** a value loaded from a file is text, so compare numbers as numbers, with a small tolerance. A record can hold one place twice (a batch, or the rules of mcp-B4): compare with its last `after` and its first `before`, or a legitimate undo is refused.

#### gui-B1: the Map does not follow the sampler or a stopped effect return (patch)

`Source/MainComponent.cpp:20130-20157`, `:20262-20266`

- **Mechanism:** the whole window was repainted 20 times a second while processing ran, and no longer is. It was the only thing redrawing two items that are not in the tree: the ring and dot of a playing sampler, and an effect return whose AutomOtion was stopped, which jumps back without a write.
- **Check:** screenshots of the running app: nothing changes on the Map while a pad plays input 1, until an unrelated write repaints it; the ring then stays after the release.
- **Fix:** in the 50 Hz block repaint while a sampler plays and once after it ends, and once when `effectOtomoProcessor` goes from active to inactive.
- **Tried:** the ring appears, and goes at the release; the stopped return is drawn at its place.

### Older, Medium

#### old-2: outputs the show does not have count as speakers at the origin (left for a later session; patch of its own)

`Source/DSP/WFSCalculationEngine.cpp:76`, `:1732` (inputs), `:2389` (effect returns), `:3346` (reverb returns)

- **Mechanism:** the matrix always has 128 outputs. Those beyond the show's own stand at (0, 0, 0), unmuted, and take part in the search for the shortest delay and for the smallest attenuation.
- **Check:** 16 speakers 5 m in front of the origin, Minimal Latency, on the running app: moving the source from y = 0 to y = 0.5 makes the nearest speaker 13.75 ms late instead of 0, and a source that crosses y = 0 while playing bends in pitch. With the speakers on the origin's line the shortest delay is right.
- **There are two kinds of unused speakers.** The ones above are beyond the show's count: nobody can see, move or mute them. An output that is in the show but was never placed stands at (0, 0, 0) too, with Minimal Latency on, and counts in the same way. With 8 speakers placed 5 m in front of the origin and the source at (1.5, 1), the nearest placed speaker in Minimal Latency, and the loudest at Common Attenuation 0 % (it should be at 0 dB):

  | In the show besides the 8 | today | with `old-2.patch` |
  |---|---|---|
  | nothing | 12.37 ms, -3.0 dB | 0 ms, 0 dB |
  | 8 never placed | 12.37 ms, -3.0 dB | 12.37 ms, -3.0 dB |
  | 8 never placed, their Minimal Latency switched off | 12.37 ms, -3.0 dB | 0 ms, -3.0 dB |
  | 8 never placed, muted on the input | 12.37 ms, -3.0 dB | 0 ms, 0 dB |

  So today neither the switch on the Outputs tab nor a mute gets an unused speaker out of the way, because the first kind still holds the minimum. With the patch both work. Common Attenuation has no switch of its own, only the mute.
- **For the later session:** the patch settles the first kind only: outputs below `getNumOutputChannels()` count, the others do not. What a speaker that is in the show but not in this venue should do is the open question. An output can be taken out of a show only at the end of the list (`WFSValueTreeState.cpp:4630`).
- **Only after old-1.** It also completes audio-B2.

### Low

- **audio-B3.** `processBlock` builds a `std::vector<PerInputCache>` for each 64 samples of each output. Make it a member, sized in the constructor beside `frJitterCoeffs`.
- **audio-B4.** `reverbUpsampleLast` keeps its last sample over a Stop. Fill it with zeros in `clearReverbTails` (`MainComponent.cpp:16358`). At 88.2 and 176.4 kHz the reverb runs at the device's rate and the value is not used.
- **network-B3.** With more than one QLab target, a reply whose sender is not literally the text of the address field is dropped. Compare with the resolved address, and tell which target failed: `MainComponent.cpp:697` ignores the count.
- **network-B4.** `handleClusterMoveMessage` keeps one pending move for all clusters. Keep one per cluster, as `clusterGestures` does, and add up relative moves instead of replacing them. In the test cluster 1 missed 19 of 20 moves sent together with cluster 2's, and ten steps of 0.1 m moved it 0.1 m.
- **network-B5.** `/remote/disconnect` and the heartbeat timeout clear the gestures of every tablet. Remember which target a gesture came from and drop only those.
- **network-B6.** One counter for all tablets decides which channel dump is still wanted. Count per tablet.
- **network-B7.** `queuePosition` keeps one origin for the three axes. Keep one per axis, and open the origin around each axis' own write. Both directions occur: QLab's X is not told to the plugins, or the DAW's own Y is sent back to it.
- **network-B8.** Give a reason in the cluster LFO handler, for an unknown verb under `/wfs/input/snapshot/`, for `/wfs/output/<n>/EQgain` without a band, and for `/wfs/` and `/cluster/` addresses of no known family.
- **network-B9.** Call `portUnavailable` for the ADM-OSC port and for the three tracking receivers. JUCE sets `SO_REUSEADDR` on every datagram socket, so on Linux two programs that both do get the same port without an error: call `setEnablePortReuse (false)` before binding the OSC port. Not for PSN, whose multicast port may be shared on purpose. In `edge_cases_check.py:173` do not set the option on the UDP holder.
- **network-B10.** The waiting time grows only when a connection is refused. Let it grow too when one ends within a few seconds, and log a repeated drop once.
- **network-B11.** The two seconds of `StreamingSocket::connect` do not cover the name lookup, which took 20 s here, and the destructor kills the thread after 4 s (`stopThread(4000)`): `killing thread by force`, then abort, with the settings already saved. Resolve the name in a way that can be left behind, or hand the socket thread over at quit instead of killing it. A target given by address closes in under a second.
- **network-B12.** Set `bytesToSkip = 0` next to `readBufferPos = 0` in `connectToBroker` (`TrackingMQTTReceiver.cpp:255`).
- **network-B13.** Stamp `trackingMqttTagsByNumber` = 1 when a new show's tracking section is made, but do not let the schema backfill give it to a loaded file that lacks it.
- **network-B14.** Call `getMqttTagsByNumber()` at the end of a network import, reload or backup reload on the Network tab.
- **mcp-B6.** Work out the new row first, and ask when it mutes every output. `isEverythingMuted` accepts only the text `1`, while the store takes any number other than 0: use `getIntValue() != 0`.
- **mcp-B7.** Pass the batch's `before` and `after`, and these two values in the state dumps, through `MCPValue::toClient`. Undo replies give the stored form too.
- **mcp-B8.** Refuse anything that is not a number for a numeric parameter, or turn a boolean into 0 or 1 and check its range.
- **mcp-B9.** The order is stored as list places, and the record holds the old ones. Input 5 moved to the top, then undo: order 2, 3, 4 instead of 3, 4, 5, and input 2 is not even in the cluster. The check of mcp-B5 refuses it.
- **state-B2.** On a load that keeps the shape, `handleConfigReloaded` does not ask `samplerChannelOrder`, so the next edit takes the load's reordering for a move made now. Ask it there and discard the answer, as `prepareToPlay` does. Reload, Reload Backup and Import on the Inputs tab go the same way.
- **state-B3.** The lock is a file in `/var/tmp` that belongs to the first account, and JUCE takes the failure to open it for success. Put the user's id in the name, or the file in the user's own configuration folder.
- **state-B4.** JUCE splits a file pattern at `,` and `;`. In `XmlPersistence::listBackups` search for `*` and filter by the start of the name. Nothing wrong is deleted meanwhile.
- **gui-B2.** After the writes of both dialog answers, call `loadChannelParameters (currentChannel)`.
- **gui-B3.** In `handleZoneTouch`, ignore an event that is neither a start nor an end when the zone has no active entry.
- **gui-B4.** Store the edits of the three position boxes in the old set before the new one is shown, as `commitCellEdits` does for cells.
- **gui-B5.** Rebuild the selector when `cols` changes too.
- **old-3.** Check `info.padIndex` against 3 in `getZoneDisplayName`.
- **old-4.** Stop the web-socket server before taking its listeners away, and see that a callback arriving during the stop does not wait for a lock the stop holds.
- **old-5.** Move the members inside the same undo step as the mode.
- **old-6.** Use `juce::String::fromUTF8` or `charToString (0x00B0)` for the unit.
- **old-7.** See plugin-B1.

### Traced and found right

The larger claims that hold on every path that was followed: worker alignment after late blocks (no speaker drifts, bursts and odd block sizes included); GPU blocks no longer split channels; the tail while IR length or trim is moved, and the older `wfs_hip.dll` still loads; FDN Size from the start; the SOFA set after a change of block size; output EQ between blocks; the sampler's rate and its engines when channels come and go; AutomOtion triggers and pauses.

ADM-OSC: 144 000 points through 300 random mappings of old shows land where beta75 put them (within 0.03 mm), after three saves and reloads, both ways, `/xyz` and `/aed`; new shows follow the standard.

The backup clean-up deletes only files a save has named, keeps complete sets whole, goes by the time in the name, and is not misled by similar names or a clock set back. TCP targets no longer hold the app, reconnect by themselves and keep messages whole. Confirmations are bound to the tool and its arguments and can be used once.

## 8. Prototype patches

What section 7 calls "tried". Made against `8569f78` (WFS-DIY) and `6f3e6d7` (spatcore), whose code is what `main` has today. Built with GCC on Linux in Debug. With `spatcore.patch` and `app.patch` applied, `spatcore-tests`, every self-test and every driver of section 6 give the same results as without; `tcp_target_check` failed once on the busy machine, and passed three times out of three on a quiet one, with and without the patches. They have no tests of their own yet: section 7 says which ones to add.

They do not touch the changelog, the CSV of state-B1 or the plugins. **Do not apply `old-2.patch` in this round** (section 2). It fits with or without the others.

To take them out of this file, from the repository's root:

```
f=Documentation/WFS-DIY-audit_20261227.md
awk '/^<!-- app.patch/{p=1;next} /^<!-- end/{p=0} p && !/^```/' $f > /tmp/app.patch
awk '/^<!-- spatcore.patch/{p=1;next} /^<!-- end/{p=0} p && !/^```/' $f > /tmp/spatcore.patch
awk '/^<!-- old-2.patch/{p=1;next} /^<!-- end/{p=0} p && !/^```/' $f > /tmp/old-2.patch      # for the later session
git apply --check /tmp/app.patch
git -C spatcore apply --check /tmp/spatcore.patch
```

| Patch | Files | For |
|---|---|---|
| spatcore | `wfs/OutputBufferProcessor.h` | old-1 |
| spatcore | `reverb/ReverbEngine.h`, `ReverbFeedThread.h`, `Reverb{FDN,IR,SDN}AlgorithmGPU.h` | gpu-B1, audio-B1 (together) |
| app | `DSP/WFSCalculationEngine` | audio-B2 |
| app | `MainComponent` | gui-B1 |
| app | `Network/MCP/...` | mcp-B1 to B5, mcp-B9 |
| app | `Network/OSCManager` | network-B2; the reload of network-B1 |
| app | `Parameters/WFSValueTreeState` | network-B1 |
| app | `Parameters/WFSParameterDefaults.h`, `gui/InputsTab.h` | state-B1 |
| old-2 | `DSP/WFSCalculationEngine.cpp` | old-2, later |

<details>
<summary>spatcore.patch</summary>

<!-- spatcore.patch -->
```diff
diff --git a/reverb/ReverbEngine.h b/reverb/ReverbEngine.h
index a622658..54ef57f 100644
--- a/reverb/ReverbEngine.h
+++ b/reverb/ReverbEngine.h
@@ -22,6 +22,7 @@
 #include <memory>
 #include <mutex>
 #include <thread>
+#include <numeric>
 #include <vector>
 
 namespace spatcore::reverb {
@@ -120,6 +121,11 @@ public:
         // Prepare the active algorithm if one exists
         if (algorithm)
         {
+#if WFS_GPU_NATIVE
+            if (auto* sdn = dynamic_cast<ReverbSDNAlgorithmGPU*> (algorithm.get()))      sdn->setDeviceBlock (currentBlockSize);
+            else if (auto* fdn = dynamic_cast<ReverbFDNAlgorithmGPU*> (algorithm.get())) fdn->setDeviceBlock (currentBlockSize);
+            else if (auto* ir = dynamic_cast<ReverbIRAlgorithmGPU*> (algorithm.get()))   ir->setDeviceBlock (currentBlockSize);
+#endif
             algorithm->prepare (sampleRate, internalBlockSize, numNodes);
             algorithm->setParallelFor (&parallelPool);
         }
@@ -192,7 +198,8 @@ public:
     void pushNodeInput (int nodeIndex, const float* data, int numSamples)
     {
         if (nodeIndex >= 0 && nodeIndex < (int) nodeInputBuffers.size())
-            nodeInputBuffers[nodeIndex]->write (data, numSamples);
+            if (const int lost = numSamples - nodeInputBuffers[nodeIndex]->write (data, numSamples); lost > 0)
+                noteLostInput (nodeIndex, lost);
         notify();  // Wake reverb worker thread immediately (immune to timer coalescing)
     }
 
@@ -207,12 +214,37 @@ public:
     {
         if (nodeIndex >= 0 && nodeIndex < (int) nodeOutputBuffers.size())
         {
-            int samplesRead = nodeOutputBuffers[nodeIndex]->read (dest, numSamples);
+            auto& ring = *nodeOutputBuffers[nodeIndex];
+            auto& late = lateOutput[(size_t) nodeIndex];
+            late = juce::jmax (0, late - lostInput[(size_t) nodeIndex].exchange (0, std::memory_order_relaxed));
+
+            // What was replaced with silence arrives after all: skip it
+            float tail[64];
+            int fade = 0;
+            if (const int skip = juce::jmin (late, ring.getAvailableData() - numSamples); skip > 0)
+            {
+                late -= skip;
+                fade = juce::jmin (64, skip, numSamples);
+                ring.read (tail, fade);
+                for (int left = skip - fade; left > 0;)
+                {
+                    float scratch[256];
+                    left -= ring.read (scratch, juce::jmin (256, left));
+                }
+            }
+
+            int samplesRead = ring.read (dest, numSamples);
+            for (int i = 0; i < juce::jmin (fade, samplesRead); ++i)
+            {
+                const float in = (float) (i + 1) / (float) (fade + 1);
+                dest[i] = dest[i] * in + tail[i] * (1.0f - in);
+            }
 
             // Zero-pad if not enough data (underrun)
             if (samplesRead < numSamples)
             {
                 juce::FloatVectorOperations::clear (dest + samplesRead, numSamples - samplesRead);
+                late += numSamples - samplesRead;
                 dropoutCount.fetch_add (1, std::memory_order_relaxed);
             }
         }
@@ -222,6 +254,16 @@ public:
         }
     }
 
+    /** Input that will never come: nothing arrives late for it. */
+    void noteLostInput (int nodeIndex, int numSamples)
+    {
+        if (nodeIndex >= 0 && nodeIndex < (int) nodeOutputBuffers.size())
+            lostInput[(size_t) nodeIndex].fetch_add (numSamples, std::memory_order_relaxed);
+    }
+
+    std::vector<int> lateOutput;
+    std::unique_ptr<std::atomic<int>[]> lostInput;
+
     //==========================================================================
     // Parameter Setters (called from timer thread at 50Hz)
     //==========================================================================
@@ -1072,7 +1114,10 @@ private:
             auto gpu = std::make_unique<ReverbIRAlgorithmGPU>();
             gpu->setDeviceId (deviceId);
             if (sampleRate > 0)
+            {
+                gpu->setDeviceBlock (currentBlockSize);
                 gpu->prepare (sampleRate, internalBlockSize, numReverbNodes);
+            }
 
             if (gpu->isReady())
             {
@@ -1113,7 +1158,10 @@ private:
             gpu->setDeviceId (deviceId);
             gpu->setParameters (currentParams);   // first: prepare() sizes the delay lines
             if (sampleRate > 0)
+            {
+                gpu->setDeviceBlock (currentBlockSize);
                 gpu->prepare (sampleRate, internalBlockSize, numReverbNodes);
+            }
 
             if (gpu->isReady())
             {
@@ -1154,7 +1202,10 @@ private:
             auto gpu = std::make_unique<ReverbSDNAlgorithmGPU>();
             gpu->setDeviceId (deviceId);
             if (sampleRate > 0)
+            {
+                gpu->setDeviceBlock (currentBlockSize);
                 gpu->prepare (sampleRate, internalBlockSize, numReverbNodes);
+            }
 
             if (gpu->isReady())
             {
@@ -1183,9 +1234,16 @@ private:
         division from flooring to 0 at large blocks. */
     void writeOutputCushion()
     {
+        lateOutput.assign (nodeOutputBuffers.size(), 0);
+        lostInput = std::make_unique<std::atomic<int>[]> (nodeOutputBuffers.size());
+        for (size_t n = 0; n < nodeOutputBuffers.size(); ++n)
+            lostInput[n].store (0);
         std::vector<float> silence (static_cast<size_t> (internalBlockSize), 0.0f);
         const int cushionSamples = juce::jmax (internalBlockSize, static_cast<int> (sampleRate * 0.016));
-        const int prefillBlocks = juce::jmax (1, cushionSamples / internalBlockSize);
+        // What a pull can find missing with the engine on time: the block itself
+        // and the part of an internal block still waiting for input
+        const int perPull = currentBlockSize + internalBlockSize - std::gcd (currentBlockSize, internalBlockSize);
+        const int prefillBlocks = juce::jmax (1, cushionSamples / internalBlockSize, (perPull + internalBlockSize - 1) / internalBlockSize);
         for (auto& buf : nodeOutputBuffers)
             for (int b = 0; b < prefillBlocks; ++b)
                 buf->write (silence.data(), internalBlockSize);
diff --git a/reverb/ReverbFDNAlgorithmGPU.h b/reverb/ReverbFDNAlgorithmGPU.h
index dc38279..80ae52e 100644
--- a/reverb/ReverbFDNAlgorithmGPU.h
+++ b/reverb/ReverbFDNAlgorithmGPU.h
@@ -38,6 +38,10 @@ namespace spatcore::reverb {
 class ReverbFDNAlgorithmGPU : public ReverbAlgorithm
 {
 public:
+    /** The device block at the reverb's rate: that many samples are pushed and
+        popped in one go. Before prepare(). */
+    void setDeviceBlock (int numSamples) { deviceBlock = numSamples; }
+    int deviceBlock = 0;
     static constexpr double kCushionMs = 20.0;   // wet-path latency target
 
     ReverbFDNAlgorithmGPU() = default;
@@ -84,7 +88,8 @@ public:
         const double blockMs = sampleRate > 0.0 ? 1000.0 * blockSize / sampleRate : 0.0;
         const int depth = blockMs > 0.0
             ? juce::jlimit (1, (int) decltype (pipeline)::kMaxDepthBlocks,
-                            (int) std::ceil (kCushionMs / blockMs))
+                            juce::jmax ((int) std::ceil (kCushionMs / blockMs),
+                                        (deviceBlock + blockSize - 1) / blockSize))
             : 4;
 
         if (! pipeline.prepare (backend.get(), numNodes, numNodes,
diff --git a/reverb/ReverbFeedThread.h b/reverb/ReverbFeedThread.h
index ef07c3b..135b587 100644
--- a/reverb/ReverbFeedThread.h
+++ b/reverb/ReverbFeedThread.h
@@ -340,6 +340,8 @@ private:
 
         const int pushSamples = numSamples / reverbSRRatio;
         const int silentBlocks = juce::jmin(blocksLost, 16);   // half the engine's ring
+        for (int revIdx = 0; revIdx < numNodes; ++revIdx)
+            reverbEngine->noteLostInput(revIdx, (blocksLost - silentBlocks) * pushSamples);
         inputBlocks.clear();
         downsampleBuffer.clear();
         for (int b = 0; b < silentBlocks; ++b)
diff --git a/reverb/ReverbIRAlgorithmGPU.h b/reverb/ReverbIRAlgorithmGPU.h
index 1c2e74c..e2b1314 100644
--- a/reverb/ReverbIRAlgorithmGPU.h
+++ b/reverb/ReverbIRAlgorithmGPU.h
@@ -46,6 +46,10 @@ namespace spatcore::reverb {
 class ReverbIRAlgorithmGPU : public ReverbIRAlgorithmBase
 {
 public:
+    /** The device block at the reverb's rate: that many samples are pushed and
+        popped in one go. Before prepare(). */
+    void setDeviceBlock (int numSamples) { deviceBlock = numSamples; }
+    int deviceBlock = 0;
     static constexpr double kCushionMs = 20.0;       // wet-path latency target
     static constexpr double kMaxIrSeconds = 10.0;    // device allocation cap
 
@@ -94,7 +98,8 @@ public:
         const double blockMs = sampleRate > 0.0 ? 1000.0 * blockSize / sampleRate : 0.0;
         const int depth = blockMs > 0.0
             ? juce::jlimit (1, (int) decltype (pipeline)::kMaxDepthBlocks,
-                            (int) std::ceil (kCushionMs / blockMs))
+                            juce::jmax ((int) std::ceil (kCushionMs / blockMs),
+                                        (deviceBlock + blockSize - 1) / blockSize))
             : 4;
 
         if (! pipeline.prepare (backend.get(), numNodes, numNodes,
diff --git a/reverb/ReverbSDNAlgorithmGPU.h b/reverb/ReverbSDNAlgorithmGPU.h
index d65567e..3596bc1 100644
--- a/reverb/ReverbSDNAlgorithmGPU.h
+++ b/reverb/ReverbSDNAlgorithmGPU.h
@@ -38,6 +38,10 @@ namespace spatcore::reverb {
 class ReverbSDNAlgorithmGPU : public ReverbAlgorithm
 {
 public:
+    /** The device block at the reverb's rate: that many samples are pushed and
+        popped in one go. Before prepare(). */
+    void setDeviceBlock (int numSamples) { deviceBlock = numSamples; }
+    int deviceBlock = 0;
     static constexpr double kCushionMs = 20.0;   // wet-path latency target
 
     ReverbSDNAlgorithmGPU() = default;
@@ -84,7 +88,8 @@ public:
         const double blockMs = sampleRate > 0.0 ? 1000.0 * blockSize / sampleRate : 0.0;
         const int depth = blockMs > 0.0
             ? juce::jlimit (1, (int) decltype (pipeline)::kMaxDepthBlocks,
-                            (int) std::ceil (kCushionMs / blockMs))
+                            juce::jmax ((int) std::ceil (kCushionMs / blockMs),
+                                        (deviceBlock + blockSize - 1) / blockSize))
             : 4;
 
         if (! pipeline.prepare (backend.get(), numNodes, numNodes,
diff --git a/wfs/OutputBufferProcessor.h b/wfs/OutputBufferProcessor.h
index 1bcd42c..173e1e2 100644
--- a/wfs/OutputBufferProcessor.h
+++ b/wfs/OutputBufferProcessor.h
@@ -464,7 +464,7 @@ private:
             // Direct delay (clamped to buffer length)
             float directDelayMs = sharedDelayTimes[routingIndex];
             float directDelay = directDelayMs * msToSamples;
-            if (directDelay >= maxDelay) directDelay = maxDelay;
+            directDelay = juce::jlimit (1.0f, maxDelay, directDelay);   // a write-time delay below 1 sample comes out one lap (1 s) later
 
             // FR delay target WITHOUT jitter - the diffusion grain is applied
             // per-sample AFTER the box smoother (in the FR write branch), so
@@ -563,7 +563,7 @@ private:
 
                     // Smoothed delay + teleport gain envelope
                     auto smoothed = smootherDirect[inIdx].smoothedAt (currentSample);
-                    float directDelaySamples = smoothed.delay;
+                    float directDelaySamples = juce::jmax (1.0f, smoothed.delay);
 
                     // Calculate write position with delay offset
                     float exactWritePos = (float)writePosition + directDelaySamples;
@@ -607,8 +607,8 @@ private:
                         frDiffusionState[inIdx], frJitterKey[inIdx], frJitterCoeffs[inIdx]);
 
                     float frDelaySamples = smoothedFr.delay + jitterSamples;
-                    if (frDelaySamples < 0.0f)
-                        frDelaySamples = 0.0f;
+                    if (frDelaySamples < 1.0f)
+                        frDelaySamples = 1.0f;
                     if (frDelaySamples > (float)(delayBufferLength - 2))
                         frDelaySamples = (float)(delayBufferLength - 2);
 
```
<!-- end -->

</details>

<details>
<summary>app.patch</summary>

<!-- app.patch -->
```diff
diff --git a/Source/DSP/WFSCalculationEngine.cpp b/Source/DSP/WFSCalculationEngine.cpp
index 65b74ab..7b36698 100644
--- a/Source/DSP/WFSCalculationEngine.cpp
+++ b/Source/DSP/WFSCalculationEngine.cpp
@@ -560,6 +560,15 @@ WFSCalculationEngine::Position WFSCalculationEngine::getSpeedLimitedPosition (in
 // Delay Mode Ramp Support
 //==============================================================================
 
+void WFSCalculationEngine::keepLastOpenOutputs (std::vector<bool>& open, int source)
+{
+    auto& last = lastOpenOutputs[source];
+    if (std::find (open.begin(), open.end(), true) != open.end())
+        last = open;
+    else if (! last.empty())
+        open = last;    // all muted: the delays stay where they are while the level fades
+}
+
 void WFSCalculationEngine::updateDelayModeRamps (float deltaTimeSeconds)
 {
     const juce::ScopedLock sl (positionLock);
@@ -1903,6 +1912,7 @@ void WFSCalculationEngine::recalculateMatrix (const float* lsGains)
         float minDelay = std::numeric_limits<float>::max();
         bool foundValidOutput = false;
 
+        keepLastOpenOutputs (validForMinLatency, inIdx);
         for (int outIdx = 0; outIdx < numOutputs; ++outIdx)
         {
             if (validForMinLatency[static_cast<size_t> (outIdx)])
@@ -2431,6 +2441,7 @@ void WFSCalculationEngine::recalculateMatrix (const float* lsGains)
             float minDelay = std::numeric_limits<float>::max();
             bool foundValidOutput = false;
 
+            keepLastOpenOutputs (validForMinLatency, slot);
             for (int outIdx = 0; outIdx < numOutputs; ++outIdx)
             {
                 if (validForMinLatency[static_cast<size_t> (outIdx)])
diff --git a/Source/DSP/WFSCalculationEngine.h b/Source/DSP/WFSCalculationEngine.h
index 8f08051..98dde77 100644
--- a/Source/DSP/WFSCalculationEngine.h
+++ b/Source/DSP/WFSCalculationEngine.h
@@ -1,6 +1,7 @@
 #pragma once
 
 #include <JuceHeader.h>
+#include <map>
 #include "../../spatcore/wfs/RenderSourceMap.h"
 #include "../Parameters/WFSValueTreeState.h"
 #include "../Parameters/WFSParameterIDs.h"
@@ -475,6 +476,8 @@ private:
     std::vector<float> commonAttenRampTimeRemaining; // [inputIndex] - Remaining ramp time in seconds
 
     // Input → Output matrix results [inputIndex * numOutputs + outputIndex]
+    void keepLastOpenOutputs (std::vector<bool>& open, int source);
+    std::map<int, std::vector<bool>> lastOpenOutputs;
     std::vector<float> delayTimesMs;
     std::vector<float> levels;
     std::vector<float> hfAttenuationDb;
diff --git a/Source/MainComponent.cpp b/Source/MainComponent.cpp
index 57f0910..5b16c74 100644
--- a/Source/MainComponent.cpp
+++ b/Source/MainComponent.cpp
@@ -20153,8 +20153,13 @@ void MainComponent::timerCallback()
             // Keep map repainting while speed limiter is catching up
             if (mapVisible && mapTab != nullptr)
             {
-                if (speedLimiter->isAnyInputMoving())
+                // The ring and the dot of a playing sampler, and once more to take them away
+                bool samplerPlaying = false;
+                for (int i = 0; samplerManager != nullptr && i < numInputChannels && ! samplerPlaying; ++i)
+                    samplerPlaying = samplerManager->isChannelPlaying (i);
+                if (speedLimiter->isAnyInputMoving() || samplerPlaying || samplerWasPlaying)
                     mapTab->repaint();
+                samplerWasPlaying = samplerPlaying;
             }
 
             // Auto-stop recording for channels that haven't received remote positions
@@ -20262,8 +20267,10 @@ void MainComponent::timerCallback()
         {
             effectOtomoProcessor->process (0.02f);
 
-            if (mapVisible && effectOtomoProcessor->isAnyActive() && mapTab != nullptr)
+            const bool effectMoving = effectOtomoProcessor->isAnyActive();
+            if (mapVisible && (effectMoving || effectWasMoving) && mapTab != nullptr)
                 mapTab->repaint();
+            effectWasMoving = effectMoving;
         }
 
         // The effect LFOs, on the same tick. Where an input's LFO offset is
diff --git a/Source/MainComponent.h b/Source/MainComponent.h
index b826360..da43953 100644
--- a/Source/MainComponent.h
+++ b/Source/MainComponent.h
@@ -659,6 +659,7 @@ private:
     juce::AudioBuffer<float> wfsOutputBuffer;  // Algorithm writes here, then single remap to HW outputs
 
     // Routing matrix: delays[inputChannel * numOutputChannels + outputChannel]
+    bool samplerWasPlaying = false, effectWasMoving = false;   // the Map draws them, and nothing else tells it they ended
     std::vector<float> delayTimesMs;
     // Gain matrix: levels[inputChannel * numOutputChannels + outputChannel]
     std::vector<float> levels;
diff --git a/Source/Network/MCP/MCPGeneratedToolLoader.cpp b/Source/Network/MCP/MCPGeneratedToolLoader.cpp
index 3b1c6c0..ea1101d 100644
--- a/Source/Network/MCP/MCPGeneratedToolLoader.cpp
+++ b/Source/Network/MCP/MCPGeneratedToolLoader.cpp
@@ -616,6 +616,7 @@ namespace Detail
             changes.watch (state.getEffectState (channelIndex));
         else if (writesSubTree)
             changes.watch (subTreeNode);
+        MCPClusterRules::watch (changes, state, paramId, channelIndex);
 
         if (binding.isEqBand)
         {
@@ -929,6 +930,7 @@ namespace Detail
             changes.watch (state.getEffectState (channelIndex));
         else if (nudgeNode.isValid())
             changes.watch (nudgeNode);
+        MCPClusterRules::watch (changes, state, paramId, channelIndex);
 
         if (nudgeNode.isValid() && isEffect)
             MCPEffect::writeSectionValue (state, nudgeNode, paramId, writeValue);
@@ -1482,4 +1484,26 @@ bool replaySubTreeWrite (WFSValueTreeState& state, const juce::String& toolName,
     return true;
 }
 
+bool findSubTreeWrite (WFSValueTreeState& state, const juce::String& toolName, const juce::var& arguments,
+                       juce::ValueTree& node, juce::Identifier& property)
+{
+    const auto it = subTreeTools().find (toolName);
+    if (it == subTreeTools().end() || it->second.binding.channelArgName == "effect_id")
+        return false;
+
+    const auto& binding = it->second.binding;
+    int channelIndex = -1;
+    if (binding.channelArgName.isNotEmpty())
+    {
+        channelIndex = resolveChannelSlot (state, binding.channelArgName, static_cast<int> (arguments[juce::Identifier (binding.channelArgName)]));
+        if (channelIndex < 0)
+            return true;    // node stays invalid: gone
+    }
+    const int subA = binding.subIndexArgA.isNotEmpty() ? static_cast<int> (arguments[juce::Identifier (binding.subIndexArgA)]) : -1;
+    const int subB = binding.subIndexArgB.isNotEmpty() ? static_cast<int> (arguments[juce::Identifier (binding.subIndexArgB)]) : -1;
+    if (! resolveSubTreeNode (state, binding, channelIndex, subA, subB, node, property).success)
+        node = {};
+    return true;
+}
+
 } // namespace WFSNetwork::Tools::Generated
diff --git a/Source/Network/MCP/MCPGeneratedToolLoader.h b/Source/Network/MCP/MCPGeneratedToolLoader.h
index 8d0aa24..b0b9ab8 100644
--- a/Source/Network/MCP/MCPGeneratedToolLoader.h
+++ b/Source/Network/MCP/MCPGeneratedToolLoader.h
@@ -49,5 +49,10 @@ LoadStats loadGeneratedTools (MCPToolRegistry& registry,
                               const std::function<void (int)>* onGradientMapChanged = nullptr,
                               const std::function<void (int)>* onSamplerChanged = nullptr);
 
+/** Where a gradient, sampler or network-target tool's write is now, found again
+    from its arguments; false for any other tool (effects included). */
+bool findSubTreeWrite (WFSValueTreeState& state, const juce::String& toolName, const juce::var& arguments,
+                       juce::ValueTree& node, juce::Identifier& property);
+
 } // namespace Tools::Generated
 } // namespace WFSNetwork
diff --git a/Source/Network/MCP/MCPNodeChanges.h b/Source/Network/MCP/MCPNodeChanges.h
index d458dfb..9d1738e 100644
--- a/Source/Network/MCP/MCPNodeChanges.h
+++ b/Source/Network/MCP/MCPNodeChanges.h
@@ -83,6 +83,22 @@ private:
     std::vector<Watched> watched;
 };
 
+//==============================================================================
+/** The parameters whose write moves other inputs of the cluster (Shared Position,
+    one tracked input per cluster): their positions are part of the change. */
+namespace MCPClusterRules
+{
+    inline void watch (MCPNodeChanges& changes, WFSValueTreeState& state, const juce::Identifier& id, int channelIndex)
+    {
+        using namespace WFSParameterIDs;
+        if (id != inputCluster && id != clusterReferenceMode && id != clusterInputOrder && id != inputTrackingActive)
+            return;
+        changes.watch (state.findParameterNode (id, channelIndex));
+        for (int i = 0; i < state.getNumInputChannels(); ++i)
+            changes.watch (state.getInputPositionSection (i));
+    }
+}
+
 //==============================================================================
 /** The three families of EQ band a tool can name, in one place: which node a
     band is, whether it exists, and how it is written. */
diff --git a/Source/Network/MCP/MCPUndoEngine.cpp b/Source/Network/MCP/MCPUndoEngine.cpp
index fc5a85e..2c361e0 100644
--- a/Source/Network/MCP/MCPUndoEngine.cpp
+++ b/Source/Network/MCP/MCPUndoEngine.cpp
@@ -3,6 +3,11 @@
 #include "MCPGenericDispatch.h"
 #include "MCPEffectWrites.h"
 #include "MCPNodeChanges.h"
+#include "../../Parameters/VarCoercion.h"
+#include <map>
+#include <set>
+#include <optional>
+#include "MCPGeneratedToolLoader.h"
 #include "../OSCProtocolTypes.h"
 #include "../../Parameters/WFSValueTreeState.h"
 #include <optional>
@@ -78,10 +83,17 @@ namespace
         already handles strings, arrays, objects correctly). */
     bool varEqualsLoose (const juce::var& a, const juce::var& b)
     {
-        const bool aNum = a.isInt() || a.isInt64() || a.isDouble() || a.isBool();
-        const bool bNum = b.isInt() || b.isInt64() || b.isDouble() || b.isBool();
-        if (aNum && bNum)
-            return static_cast<double> (a) == static_cast<double> (b);
+        // A value from a file is text until something writes it
+        const auto number = [] (const juce::var& v) -> std::optional<double>
+        {
+            if (v.isString())
+                return WFSVar::parseFiniteNumber (v.toString());
+            if (v.isInt() || v.isInt64() || v.isDouble() || v.isBool())
+                return static_cast<double> (v);
+            return std::nullopt;
+        };
+        if (const auto x = number (a), y = number (b); x.has_value() && y.has_value())
+            return std::abs (*x - *y) <= 1.0e-5 * juce::jmax (1.0, std::abs (*x), std::abs (*y));
         return a == b;
     }
 
@@ -91,6 +103,7 @@ namespace
         juce::ValueTree node;
         juce::Identifier param;
         juce::var after;
+        juce::var before;
 
         bool isSamePlace (const Target& other) const { return node == other.node && param == other.param; }
     };
@@ -98,33 +111,59 @@ namespace
     std::vector<Target> targetsOf (const ChangeRecord& record, WFSValueTreeState& state)
     {
         std::vector<Target> targets;
-        const auto add = [&] (const juce::ValueTree& node, int channelIndex, int bandIndex, const juce::var& payload)
+        // A shape, a sampler set or a target is replaced by its editor, a recall
+        // or a delete: the one the arguments name now is the one meant
+        juce::ValueTree moved;
+        juce::Identifier movedProperty;
+        const bool subTree = Tools::Generated::findSubTreeWrite (state, record.toolName, record.arguments, moved, movedProperty);
+
+        const auto add = [&] (const juce::ValueTree& node, int channelIndex, int bandIndex, const juce::var& payload, const juce::var& beforePayload)
         {
             if (auto* obj = payload.getDynamicObject())
                 for (const auto& p : obj->getProperties())
                 {
+                    if (subTree)
+                    {
+                        targets.push_back ({ moved, movedProperty, p.value, beforePayload[p.name] });
+                        continue;
+                    }
                     const auto family = MCPEqBand::familyOf (p.name);
                     auto where = node.isValid() ? node
                                : family != MCPEqBand::Family::None ? MCPEqBand::node (state, family, channelIndex, bandIndex)
                                                                    : state.findParameterNode (p.name, channelIndex);
                     if (where.isValid())
-                        targets.push_back ({ where, p.name, p.value });
+                        targets.push_back ({ where, p.name, p.value, beforePayload[p.name] });
                 }
         };
 
         for (const auto& sw : record.subWrites)
             add (sw.node, sw.channelNumber > 0 ? state.getSlotForChannelNumber (sw.channelNumber) : sw.channelIndex,
-                 sw.bandIndex, sw.afterState);
+                 sw.bandIndex, sw.afterState, sw.beforeState);
 
         if (record.subWrites.empty() && record.undoable)
         {
             const auto slot = resolveChannelIndex (record, state, record.afterState.getDynamicObject());
             if (slot.has_value())
-                add ({}, *slot, extractBandIndex (record), record.afterState);
+                add ({}, *slot, extractBandIndex (record), record.afterState, record.beforeState);
         }
         return targets;
     }
 
+    juce::String originName (OriginTag origin)
+    {
+        switch (origin)
+        {
+            case OriginTag::UI:         return "UI";
+            case OriginTag::OSC:        return "OSC";
+            case OriginTag::Tracking:   return "Tracking";
+            case OriginTag::Snapshot:   return "Snapshot";
+            case OriginTag::LFO:        return "LFO";
+            case OriginTag::Move:       return "Move";
+            case OriginTag::Automation: return "Automation";
+            default:                    return "Unknown";
+        }
+    }
+
     /** What tells one stored value from all others, as long as it exists. */
     juce::String placeKey (juce::ValueTree node, const juce::Identifier& param)
     {
@@ -251,14 +290,16 @@ void MCPUndoEngine::valueTreePropertyChanged (juce::ValueTree& treeWhoseProperty
     }
 
     const auto origin = getCurrentOriginTag();
-    const auto now = juce::Time::getCurrentTime();
     const auto newValue = treeWhosePropertyChanged.getProperty (property);
     const auto paramName = property.toString();
 
     // Update the last-writer cache (for staleness detection on undo).
     {
         const juce::ScopedLock sl (lastWriterLock);
-        lastWriterByPlace[placeKey (treeWhosePropertyChanged, property)] = LastWriter { origin, now, newValue };
+        const auto place = placeKey (treeWhosePropertyChanged, property);
+        if (recordedPlaces.count (place) == 0)
+            return;     // nor of this channel's
+        lastWriterByPlace[place] = origin;
     }
 
     // Phase 5b Block 3: cross-actor notifications. When a non-MCP write
@@ -349,7 +390,7 @@ void MCPUndoEngine::valueTreePropertyChanged (juce::ValueTree& treeWhoseProperty
     summary << " (you set " << aiValue.toString()
             << "; current " << newValue.toString() << ")"
             << " via " << originStr
-            << " at " << now.toString (false, true);
+            << " at " << juce::Time::getCurrentTime().toString (false, true);
     note->setProperty ("summary", summary);
 
     // De-dup: replace any existing pending notification for the same param.
@@ -380,82 +421,54 @@ juce::Array<juce::var> MCPUndoEngine::drainPendingNotifications()
     return drained;
 }
 
-UndoResult MCPUndoEngine::checkStalenessOrEmpty (const ChangeRecord& record) const
+UndoResult MCPUndoEngine::checkStalenessOrEmpty (const ChangeRecord& record, bool isUndo, std::map<juce::String, juce::var>* chain) const
 {
     juce::Array<juce::var> drifts;
 
-    {
+    // What is stored now against what this record left there (or, for a redo,
+    // found there), whoever wrote last: an undo is a write of ours too, and
+    // hides the operator's value it has just put back.
+    std::map<juce::String, juce::var> own;
+    auto& expected = chain != nullptr ? *chain : own;
+    // A record can hold one place twice (a batch, and what its rules moved):
+    // it found the first `before` there and left the last `after`
+    std::map<juce::String, Target> places;
+    for (const auto& target : targetsOf (record, state))
+    {
+        if (! target.node.isValid())
+            return UndoResult::fail ("target_gone", "Cannot undo: what this change was made to no longer exists.");
+        const auto [it, isNew] = places.try_emplace (placeKey (target.node, target.param), target);
+        if (! isNew)
+            it->second.after = target.after;
+    }
+    for (const auto& [key, target] : places)
+    {
+        const auto& left = isUndo ? target.after : target.before;
+        const auto known = expected.find (key);
+        const auto now = known != expected.end() ? known->second : target.node.getProperty (target.param);
+        expected[key] = isUndo ? target.before : target.after;
+        if (varEqualsLoose (now, left))
+            continue;
+
+        auto drift = std::make_unique<juce::DynamicObject>();
+        drift->setProperty ("parameter", target.param.toString());
+        drift->setProperty ("ai_value", left);
+        drift->setProperty ("current_value", now);
         const juce::ScopedLock sl (lastWriterLock);
-
-        for (const auto& target : targetsOf (record, state))
-        {
-            const auto paramName = target.param.toString();
-            auto it = lastWriterByPlace.find (placeKey (target.node, target.param));
-            if (it == lastWriterByPlace.end())
-                continue;  // never seen a write for this value
-
-            const LastWriter& lw = it->second;
-
-            // The last writer was MCP, or it predates the record — either way,
-            // not a drift caller cares about.
-            if (lw.origin == OriginTag::MCP)
-                continue;
-            if (lw.when <= record.timestamp)
-                continue;
-
-            // Compare current value against AI's after_state. If they match,
-            // the operator dragged but coincidentally landed on the AI's value
-            // — not stale per the design doc. Loose-numeric equality so
-            // var(1) and var(1.0) are treated as equal.
-            const juce::var& aiValue = target.after;
-            if (varEqualsLoose (lw.value, aiValue))
-                continue;
-
-            // Drift confirmed.
-            auto driftObj = std::make_unique<juce::DynamicObject>();
-            driftObj->setProperty ("parameter",     paramName);
-            driftObj->setProperty ("ai_value",      aiValue);
-            driftObj->setProperty ("current_value", lw.value);
-
-            // Translate origin enum → human string. LogEntry has the full
-            // mapping; build a tiny inline switch here to avoid depending on
-            // a LogEntry instance.
-            juce::String originStr;
-            switch (lw.origin)
-            {
-                case OriginTag::UI:         originStr = "UI";         break;
-                case OriginTag::OSC:        originStr = "OSC";        break;
-                case OriginTag::Tracking:   originStr = "Tracking";   break;
-                case OriginTag::Snapshot:   originStr = "Snapshot";   break;
-                case OriginTag::LFO:        originStr = "LFO";        break;
-                case OriginTag::Move:       originStr = "Move";       break;
-                case OriginTag::Automation: originStr = "Automation"; break;
-                case OriginTag::None:       originStr = "Unknown";    break;
-                default:                    originStr = "Unknown";    break;
-            }
-            driftObj->setProperty ("since_origin", originStr);
-
-            // affected_groups[0].channelId surfaces the (1-based) channel for
-            // human-readable error messages.
-            if (! record.affectedGroups.empty())
-                driftObj->setProperty ("channel_id", record.affectedGroups.front().channelId);
-
-            drifts.add (juce::var (driftObj.release()));
-        }
+        const auto writer = lastWriterByPlace.find (key);
+        drift->setProperty ("since_origin", originName (writer != lastWriterByPlace.end() ? writer->second : OriginTag::None));
+        if (! record.affectedGroups.empty())
+            drift->setProperty ("channel_id", record.affectedGroups.front().channelId);
+        drifts.add (juce::var (drift.release()));
     }
-
     if (drifts.isEmpty())
-        return UndoResult::fail ({}, {});  // empty errorCode → "no staleness, proceed"
-
+        return UndoResult::fail ({}, {});
     auto details = std::make_unique<juce::DynamicObject>();
     details->setProperty ("drifted_parameters", juce::var (drifts));
-
-    return UndoResult::fail (
-        "stale_target",
-        "Cannot undo: " + juce::String (drifts.size())
-            + " parameter(s) modified by non-MCP origin since this record. "
-              "Operator should decide whether to restore the AI's value or keep the current one.",
-        juce::var (details.release()));
+    return UndoResult::fail ("stale_target", "Cannot undo: " + juce::String (drifts.size())
+                             + " parameter(s) modified by non-MCP origin since this record. "
+                               "Operator should decide whether to restore the AI's value or keep the current one.",
+                             juce::var (details.release()));
 }
 
 //==============================================================================
@@ -495,8 +508,10 @@ UndoResult MCPUndoEngine::undoLast()
 
     // Phase 5b: refuse if a non-MCP origin drifted an affected parameter.
     UndoResult staleness = checkStalenessOrEmpty (rec);
-    if (staleness.errorCode == "stale_target")
+    if (staleness.errorCode.isNotEmpty())
     {
+        if (staleness.errorCode == "target_gone")
+            rec.undoable = false;       // for good: the next undo steps over it
         undoRing.push (std::move (rec));
         restoreSkipped();
         return staleness;
@@ -584,9 +599,12 @@ UndoResult MCPUndoEngine::undoByIndex (int recordIndex)
     // Phase 5b: staleness check across the entire chain. If any record's
     // affected parameters drifted by a non-MCP origin, refuse the whole batch.
     juce::Array<juce::var> allDrifts;
-    for (const auto& rec : chain)
+    std::map<juce::String, juce::var> expected;
+    for (const auto& rec : chain)       // newest first, as they will be undone
     {
-        UndoResult st = checkStalenessOrEmpty (rec);
+        UndoResult st = checkStalenessOrEmpty (rec, true, &expected);
+        if (st.errorCode == "target_gone")
+            return st;
         if (st.errorCode == "stale_target")
         {
             if (auto* obj = st.details.isObject() ? st.details.getDynamicObject() : nullptr)
@@ -683,6 +701,11 @@ UndoResult MCPUndoEngine::redoLast()
     // Solo record (no batch) — same path as before.
     if (rec.redoBatchId == 0)
     {
+        if (auto stale = checkStalenessOrEmpty (rec, false); stale.errorCode.isNotEmpty())
+        {
+            redoRing->push (rec);
+            return stale;
+        }
         UndoResult outcome = applyForward (rec);
         if (! outcome.success)
         {
@@ -711,6 +734,15 @@ UndoResult MCPUndoEngine::redoLast()
         batch.push_back (std::move (peek));
     }
 
+    std::map<juce::String, juce::var> expected;
+    for (auto it = batch.rbegin(); it != batch.rend(); ++it)
+        if (auto stale = checkStalenessOrEmpty (*it, false, &expected); stale.errorCode.isNotEmpty())
+        {
+            for (auto back = batch.rbegin(); back != batch.rend(); ++back)      // oldest first, as they lay
+                redoRing->push (std::move (*back));
+            return stale;
+        }
+
     // batch[0] is newest (we popped from the back first); apply in
     // chronological order (oldest first) by walking in reverse.
     juce::String combinedDesc;
@@ -720,8 +752,8 @@ UndoResult MCPUndoEngine::redoLast()
         if (err.isNotEmpty())
         {
             // Restore everything we touched and bail out.
-            for (auto& back : batch)
-                redoRing->push (std::move (back));
+            for (auto back = batch.rbegin(); back != batch.rend(); ++back)
+                redoRing->push (std::move (*back));
             return UndoResult::fail ("internal_error", err);
         }
         if (combinedDesc.isNotEmpty())
@@ -744,6 +776,9 @@ void MCPUndoEngine::onNewStateModifyingRecord()
         const juce::ScopedLock sl (lastWriterLock);
         for (const auto& name : newest.affectedParameters)
             recordedParameters.insert (name);
+        for (const auto& target : targetsOf (newest, state))
+            if (target.node.isValid())
+                recordedPlaces.insert (placeKey (target.node, target.param));
     }
 
     redoRing->clear();
@@ -854,8 +889,23 @@ juce::String MCPUndoEngine::writePayloadHere (const ChangeRecord& record,
         return {};
     };
 
+    // The rules of the clusters once, on the state this leaves
+    const WFSValueTreeState::ScopedDeferredClusterRules clusterRules (state);
+
     try
     {
+        // A gradient, sampler or target tool: by its arguments, with the hooks
+        // that rebuild what the engine keeps of it
+        {
+            juce::ValueTree node;
+            juce::Identifier property;
+            juce::String error;
+            if (Tools::Generated::findSubTreeWrite (state, record.toolName, record.arguments, node, property)
+                && Tools::Generated::replaySubTreeWrite (state, record.toolName, record.arguments,
+                                                         isUndo ? record.beforeState : record.afterState, error))
+                return error;
+        }
+
         if (! record.subWrites.empty())
         {
             const int n = static_cast<int> (record.subWrites.size());
diff --git a/Source/Network/MCP/MCPUndoEngine.h b/Source/Network/MCP/MCPUndoEngine.h
index 4075563..3f51068 100644
--- a/Source/Network/MCP/MCPUndoEngine.h
+++ b/Source/Network/MCP/MCPUndoEngine.h
@@ -135,7 +135,7 @@ private:
         AI's `after_state`. Returns an empty Optional-equivalent (i.e.
         UndoResult{} with success=false but errorCode=="") when nothing
         is stale — caller should proceed with the undo. */
-    UndoResult checkStalenessOrEmpty (const ChangeRecord& record) const;
+    UndoResult checkStalenessOrEmpty (const ChangeRecord& record, bool isUndo = true, std::map<juce::String, juce::var>* chain = nullptr) const;
 
     /** ValueTree::Listener override — fires for any property change on
         the root state tree or any child. Updates the lastWriter map. */
@@ -149,22 +149,14 @@ private:
     void valueTreeChildOrderChanged (juce::ValueTree& parent, int oldIndex, int newIndex) override;
     void forgetRecordsOf (const juce::Identifier& container);
 
-    /** "Most recent writer" of one stored value. Updated on every
-        property change observed via valueTreePropertyChanged. */
-    struct LastWriter
-    {
-        OriginTag origin = OriginTag::None;
-        juce::Time when;
-        juce::var value;
-    };
-
     WFSValueTreeState& state;
     MCPChangeRecordBuffer& undoRing;
     std::unique_ptr<MCPChangeRecordBuffer> redoRing;
     int nextBatchId = 1;  // 0 = solo; we hand out positive ids for batches
 
-    std::map<juce::String, LastWriter> lastWriterByPlace;   // see placeKey in the .cpp
+    std::map<juce::String, OriginTag> lastWriterByPlace;    // of the places below, by placeKey in the .cpp
     std::set<juce::String> recordedParameters;             // of every record so far: the ones worth following
+    std::set<juce::String> recordedPlaces;                 // placeKey of every value a record wrote
     mutable juce::CriticalSection lastWriterLock;
 
     /** Pending cross-actor notifications (Phase 5b Block 3). Built by
diff --git a/Source/Network/MCP/tools/SetParameterBatchTool.h b/Source/Network/MCP/tools/SetParameterBatchTool.h
index 6c448ee..7089dd6 100644
--- a/Source/Network/MCP/tools/SetParameterBatchTool.h
+++ b/Source/Network/MCP/tools/SetParameterBatchTool.h
@@ -422,6 +422,7 @@ inline ToolResult batch (WFSValueTreeState& state, const juce::var& args, Change
             MCPEqBand::watch (changes, state, w.eqFamily, w.channelIndex, w.bandIndex);
         else if (MCPEffect::isChannelParameter (juce::Identifier (w.variable)))
             changes.watch (state.getEffectState (w.channelIndex));
+        MCPClusterRules::watch (changes, state, juce::Identifier (w.variable), w.channelIndex);
     }
 
     // ---- PASS 3: apply all writes.
diff --git a/Source/Network/MCP/tools/SetParameterTool.h b/Source/Network/MCP/tools/SetParameterTool.h
index 74aae62..b60763a 100644
--- a/Source/Network/MCP/tools/SetParameterTool.h
+++ b/Source/Network/MCP/tools/SetParameterTool.h
@@ -319,6 +319,7 @@ inline ToolResult set (WFSValueTreeState& state, const juce::var& args, ChangeRe
         {
             if (MCPEffect::isChannelParameter (paramId))
                 changes.watch (state.getEffectState (channelIndex));
+            MCPClusterRules::watch (changes, state, paramId, channelIndex);
 
             // Effect values the OSC way (reverb presets, Custom flip); the rest
             // through setParameter as before.
diff --git a/Source/Network/OSCManager.cpp b/Source/Network/OSCManager.cpp
index 2e6b314..84837d3 100644
--- a/Source/Network/OSCManager.cpp
+++ b/Source/Network/OSCManager.cpp
@@ -991,6 +991,9 @@ void OSCManager::resetStatistics()
 
 void OSCManager::valueTreePropertyChanged(juce::ValueTree& tree, const juce::Identifier& property)
 {
+    if (property == WFSParameterIDs::trackingMqttTagIds)
+        loadMQTTMapping();      // a relabel or an assistant moved the table under the receiver
+
     // Invalidate ADM-OSC mapping cache if any mapping parameter changes
     if (tree.getType() == WFSParameterIDs::ADMCartAxis ||
         tree.getType() == WFSParameterIDs::ADMCartMapping ||
@@ -2929,55 +2932,43 @@ void OSCManager::handleStandardOSCMessage(const juce::OSCMessage& message,
                     float y = varToFloat(yVar);
                     float z = varToFloat(zVar);
 
-                    // Handle cylindrical coordinates (R, theta in XY plane, Z unchanged)
-                    if (paramName == "positionR" || paramName == "offsetR")
-                    {
-                        // Convert current to cylindrical, update R, convert back
-                        auto cyl = WFSCoordinates::cartesianToCylindrical({x, y, z});
-                        // A negative radius is the opposite way (offsets go down to -50)
-                        cyl.r = std::abs(newValue);
-                        if (newValue < 0.0f)
-                            cyl.theta = WFSCoordinates::normalizeAngle(cyl.theta + 180.0f);
-                        auto cart = WFSCoordinates::cylindricalToCartesian(cyl);
-                        x = cart.x;
-                        y = cart.y;
-                        // z unchanged
-                    }
-                    else if (paramName == "positionTheta" || paramName == "offsetTheta")
+                    // The direction asked for: from the value itself, or, while it is
+                    // still where these addresses put it, the one they were given
+                    const auto sph = WFSCoordinates::cartesianToSpherical ({ x, y, z });
+                    float radius = sph.r, theta = sph.theta, phi = sph.phi;
+                    const auto key = std::make_pair (state.getInputChannelNumber (channelIndex), juce::String (isOffset ? "offset" : "position"));
+                    if (const auto held = polarHeld.find (key);
+                        held != polarHeld.end() && held->second.x == x && held->second.y == y && held->second.z == z)
                     {
-                        // Convert current to cylindrical, update theta, convert back
-                        auto cyl = WFSCoordinates::cartesianToCylindrical({x, y, z});
-                        cyl.theta = WFSCoordinates::normalizeAngle(newValue);
-                        auto cart = WFSCoordinates::cylindricalToCartesian(cyl);
-                        x = cart.x;
-                        y = cart.y;
-                        // z unchanged
+                        theta = held->second.theta;
+                        phi = held->second.phi;
+                        // the radius with the sign that goes with that direction
+                        const auto way = WFSCoordinates::sphericalToCartesian ({ 1.0f, theta, phi });
+                        if (way.x * x + way.y * y + way.z * z < 0.0f)
+                            radius = -radius;
                     }
-                    // Handle spherical coordinates (R, theta, phi in 3D)
-                    else if (paramName == "positionRsph" || paramName == "offsetRsph")
+
+                    if (paramName.endsWith ("Rsph") || paramName.endsWith ("Phi"))      // spherical
                     {
-                        // Convert current to spherical, update R, convert back
-                        auto sph = WFSCoordinates::cartesianToSpherical({x, y, z});
-                        sph.r = std::abs(newValue);
-                        if (newValue < 0.0f)
-                        {
-                            sph.theta = WFSCoordinates::normalizeAngle(sph.theta + 180.0f);
-                            sph.phi = -sph.phi;
-                        }
-                        auto cart = WFSCoordinates::sphericalToCartesian(sph);
-                        x = cart.x;
-                        y = cart.y;
-                        z = cart.z;
+                        if (paramName.endsWith ("Phi"))
+                            phi = WFSCoordinates::clampElevation (newValue);
+                        else
+                            radius = newValue;
+                        const auto cart = WFSCoordinates::sphericalToCartesian ({ std::abs (radius), theta, phi });
+                        const float side = radius < 0.0f ? -1.0f : 1.0f;                // a negative radius is the opposite way
+                        x = cart.x * side; y = cart.y * side; z = cart.z * side;
                     }
-                    else if (paramName == "positionPhi" || paramName == "offsetPhi")
+                    else                                                                // cylindrical: Z stays
                     {
-                        // Convert current to spherical, update phi (elevation), convert back
-                        auto sph = WFSCoordinates::cartesianToSpherical({x, y, z});
-                        sph.phi = WFSCoordinates::clampElevation(newValue);
-                        auto cart = WFSCoordinates::sphericalToCartesian(sph);
-                        x = cart.x;
-                        y = cart.y;
-                        z = cart.z;
+                        const auto flat = WFSCoordinates::cylindricalToCartesian ({ 1.0f, theta, 0.0f });
+                        float r = x * flat.x + y * flat.y;                              // signed, along theta
+                        if (paramName.endsWith ("Theta"))
+                            theta = WFSCoordinates::normalizeAngle (newValue);
+                        else
+                            r = newValue;
+                        const auto cart = WFSCoordinates::cylindricalToCartesian ({ 1.0f, theta, 0.0f });
+                        x = cart.x * r;
+                        y = cart.y * r;
                     }
 
                     // Apply constraints (only for position, not offset)
@@ -2993,6 +2984,8 @@ void OSCManager::handleStandardOSCMessage(const juce::OSCMessage& message,
                     state.setInputParameter(channelIndex, xId, x);
                     state.setInputParameter(channelIndex, yId, y);
                     state.setInputParameter(channelIndex, zId, z);
+                    polarHeld[key] = { theta, phi, varToFloat (state.getInputParameter (channelIndex, xId)),
+                                       varToFloat (state.getInputParameter (channelIndex, yId)), varToFloat (state.getInputParameter (channelIndex, zId)) };
 
                     // Notify for waypoint capture (path mode)
                     if (!isOffset && onRemoteWaypointCapture)
diff --git a/Source/Network/OSCManager.h b/Source/Network/OSCManager.h
index 30c2d71..7b4f3d5 100644
--- a/Source/Network/OSCManager.h
+++ b/Source/Network/OSCManager.h
@@ -868,6 +868,12 @@ private:
     };
     std::map<int, AdmPolarHeld> admPolarHeld;   // object id -> held
 
+    /** The direction /wfs/input/offsetR and its kin were last given, for the
+        radius that comes after it: a radius of 0 has none, and a negative one
+        turns it. Only while the value is still where they put it. */
+    struct PolarHeld { float theta = 0.0f, phi = 0.0f, x = 0.0f, y = 0.0f, z = 0.0f; };
+    std::map<std::pair<int, juce::String>, PolarHeld> polarHeld;   // channel number, "position" or "offset"
+
     /** Resolve an input channel NUMBER that arrived from outside the app to its slot.
      *  Inbound resolution only: the transmit side must keep calling
      *  getSlotForChannelNumber directly — see the implementation.
diff --git a/Source/Parameters/WFSParameterDefaults.h b/Source/Parameters/WFSParameterDefaults.h
index 0754352..6f5c262 100644
--- a/Source/Parameters/WFSParameterDefaults.h
+++ b/Source/Parameters/WFSParameterDefaults.h
@@ -477,7 +477,7 @@ namespace WFSParameterDefaults
 
     constexpr int inputTrackingActiveDefault    = 0;  // 0=OFF, 1=ON
     constexpr int inputTrackingIDMin            = 1;
-    constexpr int inputTrackingIDMax            = 32;
+    constexpr int inputTrackingIDMax            = maxInputChannels;   // a new channel's ID is its number
     constexpr int inputTrackingSmoothDefault    = 100;
     constexpr int inputTrackingSmoothMin        = 0;
     constexpr int inputTrackingSmoothMax        = 100;
diff --git a/Source/Parameters/WFSValueTreeState.cpp b/Source/Parameters/WFSValueTreeState.cpp
index 664d826..e58fcd0 100644
--- a/Source/Parameters/WFSValueTreeState.cpp
+++ b/Source/Parameters/WFSValueTreeState.cpp
@@ -3439,6 +3439,30 @@ juce::StringArray WFSValueTreeState::getMqttTagsByNumber()
     return byNumber;
 }
 
+void WFSValueTreeState::remapMqttTags (const std::map<int, int>& oldToNew, const juce::StringArray& tags)
+{
+    if (tags.joinIntoString ("").isEmpty())
+        return;
+
+    juce::StringArray moved;
+    const auto put = [&moved] (int number, const juce::String& tag)
+    {
+        while (moved.size() < number)
+            moved.add ({});
+        moved.set (number - 1, tag);
+    };
+    // A tag waiting for a number no channel has stays, unless a channel takes that number
+    for (int n = 1; n <= tags.size(); ++n)
+        if (oldToNew.find (n) == oldToNew.end())
+            put (n, tags[n - 1]);
+    for (const auto& [from, to] : oldToNew)
+        put (to, tags[from - 1]);
+
+    auto tracking = getTrackingState();
+    tracking.setProperty (trackingMqttTagIds, moved.joinIntoString (","), nullptr);
+    tracking.setProperty (trackingMqttTagsByNumber, 1, nullptr);
+}
+
 void WFSValueTreeState::stampChannelTypesFromLegacySplit (juce::UndoManager* um, int stereoCountOverride)
 {
     // Migration-only: stamps the pre-rework tail split ("the LAST N channels
@@ -3582,6 +3606,7 @@ void WFSValueTreeState::compactChannelNumbersToDisplayOrder()
     // this application writes produces) would collapse to one entry here and one
     // of the two channels would lose its column - the numbers are being rewritten
     // out from under it in that case anyway.
+    const auto mqttTags = getMqttTagsByNumber();   // before the numbers move: an older table is in slot order
     std::map<int, int> oldToNew;
     for (int slot = 0; slot < total; ++slot)
     {
@@ -3597,6 +3622,7 @@ void WFSValueTreeState::compactChannelNumbersToDisplayOrder()
     }
 
     remapEffectSendColumnsByInputNumber (oldToNew);
+    remapMqttTags (oldToNew, mqttTags);
 }
 
 void WFSValueTreeState::setInputChannelNumberAtSlot (int slot, int newNumber)
@@ -4294,6 +4320,7 @@ juce::Result WFSValueTreeState::assignInputChannelNumbersBySlot (const std::vect
     // compaction does - a relabel may SWAP two numbers, which a dense compaction
     // never produces, and a swap is exactly the case an incremental remap loses
     // a whole channel's sends to.
+    const auto mqttTags = getMqttTagsByNumber();   // before the numbers move: an older table is in slot order
     std::map<int, int> oldToNew;
     for (int slot = 0; slot < total; ++slot)
     {
@@ -4318,6 +4345,7 @@ juce::Result WFSValueTreeState::assignInputChannelNumbersBySlot (const std::vect
     // file's numbers still reach the right channel afterwards. A send row keyed
     // by number is one of those references.
     remapEffectSendColumnsByInputNumber (oldToNew);
+    remapMqttTags (oldToNew, mqttTags);
 
     // The numbers are now an external contract, whatever they were before.
     markChannelNumbersUserOwned (reason);
diff --git a/Source/Parameters/WFSValueTreeState.h b/Source/Parameters/WFSValueTreeState.h
index 79dedc0..e4debe9 100644
--- a/Source/Parameters/WFSValueTreeState.h
+++ b/Source/Parameters/WFSValueTreeState.h
@@ -1057,6 +1057,7 @@ public:
         follows the channels from then on. Call it before anything reads or
         reorders: after a load, and wherever the table is used. */
     juce::StringArray getMqttTagsByNumber();
+    void remapMqttTags (const std::map<int, int>& oldToNew, const juce::StringArray& tags);
 
     /** Lowest number in 1..maxInputChannels with no live channel (0 if the
         list is full). Used by the number-exhaustion gap-reuse dialog. */
diff --git a/Source/gui/InputsTab.h b/Source/gui/InputsTab.h
index 02aa54b..d9144c5 100644
--- a/Source/gui/InputsTab.h
+++ b/Source/gui/InputsTab.h
@@ -1372,7 +1372,7 @@ private:
         addAndMakeVisible(trackingIdLabel);
         trackingIdLabel.setText(LOC("inputs.labels.trackingId"), juce::dontSendNotification);
         addAndMakeVisible(trackingIdSelector);
-        for (int i = 1; i <= 32; ++i)
+        for (int i = 1; i <= WFSParameterDefaults::inputTrackingIDMax; ++i)
             trackingIdSelector.addItem(juce::String(i), i);
         trackingIdSelector.setSelectedId(1, juce::dontSendNotification);
         trackingIdSelector.onChange = [this]() {
```
<!-- end -->

</details>

<details>
<summary>old-2.patch (for the later session)</summary>

<!-- old-2.patch -->
```diff
diff --git a/Source/DSP/WFSCalculationEngine.cpp b/Source/DSP/WFSCalculationEngine.cpp
index 65b74ab..0ddc959 100644
--- a/Source/DSP/WFSCalculationEngine.cpp
+++ b/Source/DSP/WFSCalculationEngine.cpp
@@ -1398,6 +1398,10 @@ void WFSCalculationEngine::recalculateMatrix (const float* lsGains)
     for (float channelLatency : localChannelLatencyMs)
         renderLatencyReferenceMs = juce::jmax (renderLatencyReferenceMs, channelLatency);
 
+    // The matrix has room for more outputs than the show has. The others stand at
+    // the origin and must not count as the nearest speaker.
+    const int liveOutputs = juce::jmin (numOutputs, valueTreeState.getNumOutputChannels());
+
     // Get global config parameters
     auto masterState = valueTreeState.getMasterState();
     float globalHaasEffect = masterState.getProperty (haasEffect, haasEffectDefault);
@@ -1729,7 +1733,7 @@ void WFSCalculationEngine::recalculateMatrix (const float* lsGains)
 
             // A silent output counts neither for the minimal latency search (which
             // also needs outputMiniLatencyEnable = 1) nor for the common attenuation
-            if (! silent)
+            if (! silent && outIdx < liveOutputs)
             {
                 if (outputMiniLatEnable == 1)
                     validForMinLatency[static_cast<size_t> (outIdx)] = true;
@@ -2386,7 +2390,7 @@ void WFSCalculationEngine::recalculateMatrix (const float* lsGains)
                 const float angularAtten = calculateAngularAttenuation (-1, outIdx, returnPos, speakerPos);
                 const bool silent = routingMuted || angularAtten <= 0.0f;   // its delay stays, as an input's
 
-                if (! silent)
+                if (! silent && outIdx < liveOutputs)
                 {
                     if (outputMiniLatEnable == 1)
                         validForMinLatency[static_cast<size_t> (outIdx)] = true;
@@ -3342,10 +3346,10 @@ void WFSCalculationEngine::recalculateMatrix (const float* lsGains)
             }
 
             // Track validity for minimal latency and common attenuation
-            if (outputMiniLatEnable == 1 && reverbMiniLatEnable == 1)
+            if (outputMiniLatEnable == 1 && reverbMiniLatEnable == 1 && outIdx < liveOutputs)
                 validOutputForReverbMinLatency[static_cast<size_t> (outIdx)] = true;
 
-            validOutputForReverbCommonAtten[static_cast<size_t> (outIdx)] = true;
+            validOutputForReverbCommonAtten[static_cast<size_t> (outIdx)] = outIdx < liveOutputs;
 
             // Distance calculations
             float returnToSpeaker = distance3D (returnPos, speakerPos);
```
<!-- end -->

</details>
