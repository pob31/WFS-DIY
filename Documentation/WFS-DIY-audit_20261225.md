# WFS-DIY codebase audit (2026-12-25)

`main` @ `4de2fa2` (v1.0.0beta73), spatcore @ `99c32ce`, JUCE @ `654bdbc`. Follows `WFS-DIY-audit_20260928.md` and `WFS-DIY-reaudit_20260929.md`.

## 1. Summary

**92 new findings: 16 High, 55 Medium, 21 Low. No Critical.** The nearest are audio-N1, where one message with an unusual but accepted value turns a reverb to NaN, and gui-N12 and audio-N12, which can access memory out of bounds in narrow cases. The earlier fixes re-checked here hold. What remains is mostly wrong behaviour: a value that lands in the wrong place, a source that keeps moving, a setting that survives from the previous show.

### Scope decision: network access control

WFS-DIY runs on a closed network dedicated to the show, and security there belongs to the operator or the infrastructure. These items from the earlier audits are therefore **accepted by design** and are not findings:

- no authentication token on the MCP endpoint;
- listeners bound to all interfaces, the IP filter off by default, OSCQuery readable from any origin.

Network bugs that can occur with well-behaved devices on such a network are kept.

### How it was done

- Six reviewers read one area each, re-checked the open items of the earlier audits and looked for new bugs, with priority to code written since the last audit.
- Three further readers tried to refute every new finding, and every earlier item still rated Medium or higher. Nothing was refuted outright; several claims were corrected or lowered.
- The High findings marked ✔ were also checked by hand: in the code, with a small test program, or on the running app. network-N7 was not: it is established from the code by the two readers only.

### What was run

| Check | Result |
|---|---|
| Linux Debug build (`-Wall -Wextra`) | Builds and links. First-party warnings are benign. |
| Repo gates (kernel hashes, spatcore dependency lint, Experiments paths, MCP generator tests) | Pass |
| `audit_param_bounds.py` | 1 drift: `binauralOutputChannel` max is 62 in the CSV, 126 in the code |
| Self-tests under Xvfb: value gates, channel list, mutes, map shapes, stereo geometry, tamer and array persistence, MCP surface | Pass |
| Value gates and engine reconfiguration on a live dummy JACK device (64 in, 64 out) | Pass (168 and 21 checks) |
| Replay drivers: tablet mock, session round trip, fade ramp, tracking, OSCQuery echo, MCP coverage | Pass |
| Replay drivers that relaunch the app: `osc_replay`, `mcp_replay`, `network_threads_check` | First run: stopped by network-N25, the port stayed closed on relaunch. With a wait before each relaunch, `osc_replay` and `network_threads_check` pass. `mcp_replay` differs from its golden file only in the project path, because the golden holds one developer's Windows temp folder; normalising that path would let it pass anywhere. |
| spatcore unit tests under ASan and UBSan | All pass, no sanitizer report (leak checking off) |
| `midi_snapshot_check` | Not run: it needs a Windows virtual MIDI driver |

The replay drivers are written for Windows; they ran here through a scratch adaptation (window close, process time, `lang/` and `MCP/` staged beside the binary). Nothing in the repository was changed for it.


**Not covered:** macOS and Windows builds, real GPUs, the DAW plugins in a host, hardware controllers, the GPU kernels, most of the HIP and Metal backends, vendored libraries. Findings there come from reading only. Most scenarios other than those marked "running app" or "test program" were not reproduced live.


### Status: what has been fixed since

Groups 1 to 5 of section 6, which include every High finding, are fixed on `claude/epic-tesla-bzcaiz` (and the branch of the same name in spatcore): **audio-N1 to N3 and N8, network-N1 to N4, gui-N1 to N4, gui-N16, state-N1 to N6 and network-N5, N6, N7, N9 and N17**, with the earlier items state-O2, O3 and O4. What differs from the fix proposed in section 7:

| Item | Note |
|---|---|
| **New: algorithm lost on load** (High) | Found while testing audio-N8. The load gate accepted `algorithmDSP` 0 to 1, while the menu stores 1 to 4, so a show saved with Output Buffer or a GPU algorithm reopened on the CPU Input Buffer. Range corrected; a reload with processing running now also switches the engine to the show's algorithm. |
| **New: no audio without realtime rights** (High, Linux) | Found by CI, which runs as an ordinary user. `startRealtimeThread` starts nothing when refused, so every engine was silent. The workers now fall back to normal priority. |
| audio-N2 | The rings were too small as well below 32 samples, in both CPU algorithms. |
| audio-N3 | The limit applies only to the callers whose targets arrive unsmoothed. The speaker paths keep the old arithmetic, which the GPU kernels carry verbatim. Limiting the ramp alone would have made the change after the next rest start with a click; the transition now starts from the output as it stands. |
| audio-N8 | GPU reverbs had the same silent failure and are covered. Tested on Linux with a stand-in GPU plug-in that fails on command, not with a real driver reset. |
| network-N1 | The reverb pre-EQ had the same loss of bands in a burst; fixed with it, as is the outbound collapse (network-N18). Still open: the OSCQuery *push* of an EQ change carries no band. |
| network-N4 | The ingest queue now drains in one arrival order, bundles included, and a start is a barrier: a later write to the same parameter queues behind it instead of replacing the value it was sent to use. |
| gui-N1 | The drawn thumb no longer changes the position the Clusters tab polls. The Inputs tab now shows the deflection, so its Z slider ignores it while a hand is on it. |
| state-N2 | A list is replaced only when the file has that channel's section; a file without it keeps what is live, as for every other missing value. |
| state-N4, O4 | A file that is there and cannot be read refuses the whole load. A missing one still gives a partial load, because a folder holding only system.xml is legitimate; it is now reported and the engine follows it. |
| state-N6, O3 | Backups are grouped by the time in their names, within 5 seconds of the system.xml copy that starts each complete save. |
| network-N7 | Now reproduced: with the old code, disconnecting while the app was slow to answer killed the thread and aborted the test program. The initial values come from one request on a worker, with no time limit after which it is killed. The WebSocket thread's own stop could also be lost just after a connect; it is now repeated, and the socket's pointers are guarded. ThreadSanitizer still reports a race inside asio when a connection is closed in the instant it opens; that is how the bundled library closes sockets. |
| network-N9 | A snapshot recall or a reload reached the plugins as text too, and they ignored it. Seen fixed on the running app. An older app still sends recalls as text, so those need the app updated as well. |
| network-N5, N6 | An ADM Track's position leaves in metres under the WFS-DIY profile, so the Master now also follows the app's metres for ADM Tracks. |
| network-N8 | Still open in the app: each request builds the whole tree. The plugins now make one or two requests per connection instead of 15 per Track. |
| Plugins in general | Tested on Linux as the real Master and Track processors in a test program (`Plugin/Tests`), not in a DAW. Still open: network-N20 (azimuth mirrored) and N21. |
| audio-N1 | The filters also start again from rest after a non-finite sample. There is no finite check on the reverb node outputs themselves. |

## 2. High: fix first

| ID | Checked by hand | Where | Issue |
|---|---|---|---|
| audio-N1 | ✔ test program | `spatcore/dsp/ReverbBiquadFilter.h:158` | Reverb EQ shelf slope inside its documented range produces NaN and kills the reverb, then the outputs, until the device restarts |
| audio-N2 | ✔ code | `spatcore/wfs/OutputBufferAlgorithm.h:350` | Output Buffer algorithm is completely silent when the device buffer is smaller than 64 samples |
| audio-N3 | ✔ test program | `spatcore/dsp/DelayTargetSmoother.h:154` | A one-shot delay change glides over as long as the delay had been static, i.e. minutes |
| network-N1 | ✔ running app | `Source/Network/OSCManager.cpp:3032` | Output EQ over OSC ignores the band: every write lands on band 1 |
| network-N2 | ✔ code | `Source/Network/OSCManager.cpp:7052` | ADM-OSC per-axis messages arriving together revert each other |
| network-N3 | ✔ code | `Source/Network/OSCManager.cpp:1339` | Input X/Y moves are not sent to plain OSC targets listed after a Remote target |
| network-N4 | ✔ running app | `spatcore/control/osc/OSCIngestQueue.cpp:252` | OSC start command runs before the destination sent just ahead of it |
| network-N5 | ✔ code | `Plugin/Source/Shared/RateLimiter.cpp:59` | Plugin Master drops a value that returns to the last one it sent |
| network-N7 |  | `Plugin/Source/Shared/OscQueryClient.cpp:275` | Disconnecting the plugin Master during the initial value fetch force-kills a thread inside the DAW |
| network-N9 | ✔ running app | `Plugin/Source/Shared/OscQueryClient.cpp:241` | After a project load the plugins cannot read any current value from the app |
| state-N1 | ✔ code | `Source/Parameters/WFSValueTreeState.cpp:4433` | Ctrl+Z on System Config or Network reverts output/reverb counts and the processing flag while the engine keeps running |
| state-N2 | ✔ code | `Source/Parameters/WFSFileManager.cpp:3813` | Opening or reloading a project keeps the previous show's gradient-map shapes and sampler sets |
| state-N3 | ✔ code | `Source/gui/SamplerSubTab.h:1762` | A sampler set is lost on save and load after deleting one set and adding another |
| state-N4 | ✔ code | `Source/MainComponent.cpp:15711` | A project that loads only partly leaves the tree reshaped and the engine on the old shape, with no message |
| gui-N1 | ✔ code | `Source/MainComponent.cpp:2124` | Pushing the Space Mouse on the Inputs tab also drives the whole cluster selected on the hidden Clusters tab |
| gui-N2 | ✔ code | `Source/Controllers/PositionControl/ControllerManager.h:219` | A Space Mouse unplugged while deflected leaves its last push running for ever |

Mechanism, trigger and fix for each are in section 7.

## 3. Medium

**Audio and DSP**

| ID | Where | Issue |
|---|---|---|
| audio-N4 | `Source/DSP/WFSCalculationEngine.cpp:1829` | Muting or unmuting an input-to-output routing sweeps the pitch, because a muted cell's delay is set to 0 |
| audio-N5 | `Source/Automation/AutomOtionProcessor.h:529` | AutomOtion audio trigger never fires after a manual move, or after a triggered move is stopped |
| audio-N6 | `Source/MainComponent.cpp:13943` | Array mutes, output attenuation and output EQ are dropped for the first tens of milliseconds after a device restart |
| audio-N7 | `spatcore/gpu/GpuAsyncPipeline.h:202` | GPU pipeline can shift one input channel or speaker by a whole block, permanently |
| audio-N8 | `spatcore/wfs/NativeGpuWfsAlgorithm.h:135` | A GPU backend failure silences the PA with no log, message or fallback |
| audio-N9 | `spatcore/gpu/GpuAsyncPipeline.h:157` | Each GPU underrun permanently adds a block of latency |
| audio-N10 | `spatcore/reverb/ReverbFeedThread.h:174` | Reverb feed never catches up after a delayed wake, so its delay grows and the output cushion is used up |
| audio-N11 | `spatcore/reverb/ReverbFDNAlgorithm.h:291` | FDN Size does nothing when moved, then takes effect at the next device restart or channel change |
| audio-N12 | `spatcore/binaural/SofaHrtfRenderer.h:51` | SOFA binaural uses an HRIR set cooked for the old block size after a buffer change (wrong filter, out-of-bounds read) |
| audio-N13 | `spatcore/dsp/LiveSourceLevelDetector.h:47` | Live Source Tamer slow stage and output RMS meters read far too low after a buffer-size change |

**Network and plugins**

| ID | Where | Issue |
|---|---|---|
| network-N6 | `Plugin/Source/Track/TrackProcessor.cpp:372` | ADM Track plugin suppresses a real move back to the last received position |
| network-N8 | `Source/Network/OSCQueryServer.cpp:193` | Each OSCQuery GET builds the whole tree on the message thread; a plugin connect asks for it hundreds of times |
| network-N10 | `Source/Network/OSCManager.cpp:3330` | Reverb post-EQ over OSC: the documented form takes the band number as the value and applies it to all bands |
| network-N11 | `Source/Network/OSCManager.cpp:4338` | A lost end-of-gesture message makes the next tablet pinch jump the cluster to an old formation |
| network-N12 | `Source/Network/OSCConnection.cpp:322` | An unreachable TCP target freezes the GUI and control tick for up to 2 s |
| network-N13 | `Source/Network/OSCConnection.cpp:196` | A dropped or initially absent TCP target never reconnects |
| network-N14 | `Source/Network/OSCManager.cpp:6623` | With two QLab targets, exported cues land outside their group |
| network-N15 | `Source/Network/TrackingMQTTReceiver.cpp:580` | MQTT tags are bound to list position, so reordering channels sends an actor's tracking to another input |
| network-N16 | `Source/Network/OSCManager.cpp:4701` | Selecting a channel on the tablet sleeps the message thread |
| network-N17 | `Plugin/Source/Master/MasterProcessor.cpp:372` | Changing a plugin Track's Input ID while connected makes blocking HTTP requests on the calling thread |
| network-N18 | `spatcore/control/osc/OSCRateLimiter.cpp:240` | Reverb pre-EQ changes to several bands collapse to one message on send |
| network-N19 | `Source/Network/OSCMessageBuilder.cpp:146` | Sampler set number is sent zero-based but received one-based |
| network-N20 | `Plugin/Source/Track/TrackProcessor.cpp:274` | Plugin cylindrical and spherical azimuth is mirrored against the app's |
| network-N21 | `Plugin/Source/Master/MasterEditor.cpp:414` | Editing the Custom profile map or switching profile races automation threads in the plugin |
| network-N25 | `spatcore/control/mcp/MCPTransport.cpp:138` | After a restart on Linux, the MCP and OSCQuery ports stay closed if a client had been connected |

**MCP server**

| ID | Where | Issue |
|---|---|---|
| mcp-N1 | `Source/Network/MCP/tools/ChannelLifecycleTools.h:755` | Some successful tools leave an empty 'undoable' record that blocks AI undo from then on |
| mcp-N2 | `Source/Network/MCP/tools/ArrayWizardTools.h:97` | output_apply_array_geometry: omitting orientation gives -1 degree instead of perpendicular |
| mcp-N3 | `Source/Network/MCP/tools/SetParameterTool.h:345` | wfs_set_parameter and the batch tool select the wrong sampler set (off by one) |
| mcp-N4 | `Source/Network/MCP/generated_tools.json:1` | The cluster input order is written as raw slot numbers although clients know only input numbers |
| mcp-N6 | `Source/Network/MCP/tools/StageTools.h:148` | channels_shift can move part of the rig, then report an error with no record, and does not enforce its range |
| mcp-N7 | `Source/Network/MCP/tools/SetParameterTool.h:310` | EQ writes with a missing or bad band, or a dead output, are accepted, and `band` on another parameter writes a junk property |
| mcp-N8 | `Source/Network/MCP/MCPEffectWrites.h:87` | Undoing an effect preset or mode change does not restore the sound that was there |
| mcp-N9 | `Source/Network/MCP/tools/SessionTools.h:190` | session_save and input_set_effect_send_level need a confirm token their schema does not allow |
| mcp-N10 | `Source/Network/MCP/tools/EffectSendTools.h:122` | Targeted undo of one change can wipe a later AI change that stays listed as active |
| mcp-N11 | `Source/Network/MCP/MCPGeneratedToolLoader.cpp:641` | Undoing an output EQ change on an array overwrites the other speakers' own EQ values |

**State and persistence**

| ID | Where | Issue |
|---|---|---|
| state-N5 | `Source/Parameters/WFSFileManager.cpp:4017` | Loading a show keeps the previous show's extra network targets, and they stay connected |
| state-N6 | `Source/gui/SystemConfigTab.h:4590` | The 'Reload Complete Config Backup' button never works |
| state-N7 | `Source/Parameters/WFSValueTreeState.cpp:5632` | Recalling a snapshot can overwrite a stored position with a departing Shared-cluster member's position |
| state-N8 | `Source/Parameters/WFSValueTreeState.cpp:7789` | Recalling a snapshot can switch off tracking on the channel the snapshot stores as tracked |
| state-N9 | `Source/Parameters/WFSFileManager.cpp:3063` | Recalling a snapshot stored with fewer outputs unmutes the added outputs |

**GUI and controllers**

| ID | Where | Issue |
|---|---|---|
| gui-N3 | `Source/MainComponent.cpp:2152` | Space Mouse cluster control is dead on the Map and acts on the Map's selection on the Clusters tab |
| gui-N4 | `Source/MainComponent.cpp:1883` | Stream Deck: Map to Inputs (Ch N) opens the Inputs tab on the previous channel |
| gui-N5 | `spatcore/controllers/lightpad/LightpadManager.h:406` | A Lightpad unplugged or switched off mid-touch keeps moving its input |
| gui-N6 | `Source/MainComponent.cpp:15245` | Lightpad zones drive the wrong input after a channel is deleted, reordered, or loaded without a zone |
| gui-N7 | `Source/gui/snapshots/SnapshotSession.h:724` | An AI snapshot store, update or delete changes the operator's selected snapshot, even during a held button |
| gui-N8 | `Source/gui/ClustersTab.h:2560` | cluster_transform (MCP) pivots on the reference mode of the cluster shown on screen, not of the cluster it transforms |
| gui-N9 | `Source/gui/ClustersTab.h:2006` | Cluster LFO rotation and scale ignore the cluster's input order when choosing the First Input pivot |
| gui-N10 | `spatcore/controllers/streamdeck/StreamDeckManager.h:316` | Stream Deck browse mode survives a page rebuild, so one press can write the old choice into another control |
| gui-N11 | `Source/MainComponent.cpp:892` | Coming back to the Inputs or Outputs tab puts the Stream Deck on sub-tab 0 whatever the screen shows |
| gui-N12 | `Source/gui/MapShapesEditor.h:210` | Delete pressed while dragging a map shape moves the next shape or writes outside the list |
| gui-N13 | `Source/gui/SamplerSubTab.h:1189` | The sampler's Load cell and Import act on whichever input is current when the file dialog closes |
| gui-N14 | `Source/gui/SamplerSubTab.h:463` | A value typed into a sampler cell field is lost, or copied to other cells, when another cell is clicked |

**Build, packaging and docs**

| ID | Where | Issue |
|---|---|---|
| build-N1 | `Installer/WFS-DIY-Installer.iss:86` | Windows installer and Linux tarball leave out the built-in HRTF set, so SOFA binaural mode silently plays the structural model |
| build-N3 | `tools/linux/build-app-tarball.sh:102` | Linux and macOS releases can ship without GPU or webcam support while the workflow stays green |
| build-N4 | `tools/headtrack/build-headtrack-plugin.sh:29` | The macOS head-tracker library is built only for the runner's CPU type and macOS version, while the app targets macOS 12+ on both architectures |

## 4. Low

| ID | Where | Issue |
|---|---|---|
| network-N22 | `spatcore/control/osc/OSCTCPReceiver.cpp:301` | A TCP OSC client is dropped when one message arrives with a gap of over 100 ms |
| network-N23 | `Source/Network/OSCManager.cpp:377` | Port bind failures are not reported, and the log says the port is listening |
| network-N24 | `Source/Network/OSCManager.cpp:3921` | Two clusters moved at once from tablets share one pending slot |
| mcp-N12 | `Source/Network/MCP/tools/ArrayWizardTools.h:131` | New setup tools accept 'nan' text and unbounded numbers, and write them past the store gate |
| mcp-N13 | `Source/Network/MCP/tools/ChannelLifecycleTools.h:164` | output_create, reverb_create and effect_create overflow on a huge count and freeze the app |
| mcp-N14 | `Source/Network/MCP/generated_tools.json:1` | system_i_o_set_output_channels stops at 64 although the app supports 128 outputs |
| mcp-N15 | `spatcore/control/mcp/MCPDispatcher.cpp:80` | The MCP `ping` request is not answered, and unknown notifications get an error reply |
| state-N10 | `Source/Parameters/WFSValueTreeState.cpp:5144` | Schema and format migrations are dead code on real project loads |
| state-N11 | `Source/gui/NetworkTab.h:6019` | A QLab patch number above 16 silently becomes 16 after any reload or snapshot recall |
| state-N12 | `Source/Parameters/WFSFileManager.cpp:1407` | Importing and recalling cluster LFO presets bypasses every value gate |
| gui-N15 | `Source/gui/MapShapeEditPanel.h:278` | A map shape's label is dropped when the operator finishes it by clicking the Map |
| gui-N16 | `Source/MainComponent.cpp:17117` | The Getting Started wizard's last step opens the Clusters tab instead of the Map |
| gui-N17 | `Source/gui/SystemConfigTab.h:2713` | Text being typed on System Config is erased by any other config write |
| gui-N18 | `Source/gui/ReverbTab.h:4499` | Importing a reverb impulse response reports success when the copy failed or an older file of that name was kept |
| gui-N19 | `Source/Accessibility/TTSManager.h:269` | Spoken parameter names fail in Japanese and Chinese, and names are dropped when hovering quickly |
| gui-N20 | `Source/MainComponent.cpp:20656` | Cluster assignment messages on the Map name the channel by position, not by its number |
| build-N2 | `README.md:94` | README's Linux build steps give an app with raw translation keys and no generated MCP tools |
| build-N5 | `tools/linux/build-app-tarball.sh:71` | The Linux app tarball and the Linux and macOS plugin packages contain no licence or third-party notices, and NVIDIA's runtime is never credited |
| build-N6 | `docs/CI_SETUP.md:28` | docs/CI_SETUP.md names the wrong GitHub environment for the signing secrets |
| build-N7 | `README.md:120` | README is wrong about AMD GPUs on Windows and about the macOS package type |
| build-N8 | `Documentation/CLAUDE.md:10` | Documentation/CLAUDE.md gives figures and versions that are months out of date |

## 5. Earlier audits: what is still open

Re-checked in the current code; severity is the one this audit gives it.

| Sev | Area | Item | Evidence |
|---|---|---|---|
| medium | audio | DeviceIoCallback builds a juce::AudioBuffer every block (malloc above 32 channels) | spatcore/io/DeviceIoCallback.h:171 still constructs juce::AudioBuffer<float> buffer(channelPtrs.data(), map.numChannels, n) per callback. The comment at :213 still says there is no allocation. |
| medium | audio | InputBufferAlgorithm allocates tempBuffer every block | spatcore/wfs/InputBufferAlgorithm.h:137 juce::AudioBuffer<float> tempBuffer(1, numSamples) inside processBlock on the audio thread. The Output Buffer worker also allocates a std::vector every 64 samples (spatcore/wfs/OutputBufferProcessor.h:442). |
| medium | audio | Sampler vectors copied under spinlocks the audio thread spins on | Source/Sampler/SamplerEngine.h:54-65: loadCells and loadSet copy vectors (juce::String and shared_ptr members) while holding cellLock/setLock. processBlock takes the same locks at :130 and :151, triggerCell at :333. |
| medium | audio | Per-output SPSC rings never primed (a late worker leaves a speaker behind) | spatcore/wfs/InputBufferProcessor.h:91-95 and spatcore/wfs/OutputBufferProcessor.h:112 only setSize the rings, with no silence prefill. pullOutput takes whatever is there (InputBufferAlgorithm.h:152-158, OutputBufferAlgorithm.h:363). |
| medium | audio | A failed webcam head tracker is retried every 500 ms | Source/MainComponent.cpp:19126-19146: while the wanted source has no active source, setActiveSource is retried on the message thread every 500 ms with no back-off or limit. |
| medium | network | TCP OSC send to a peer that stops reading blocks the message thread; a partial write breaks the framing | Source/Network/OSCConnection.cpp:363-385: sendWithLengthPrefix does one blocking juce::StreamingSocket::write under sendLock, with no send timeout and no resume of a short write. It is called from OSCRateLimiter::timerCallback on the message thread. A short write only sets status Disconnected (:196-198) and leaves the half frame on a socket nobody closes. |
| medium | network | /remote/requestResync has no rate limit and spawns detached threads with raw this | Source/Network/OSCManager.cpp:2004-2021 calls resendChannelsToRemote (:5347-5380) for every request; each one builds a dump on the message thread and detaches a std::thread capturing this. The requested channel list is neither deduplicated nor capped, so one datagram can name the same channel thousands of times. The same raw-this detach pattern now also exists in the new tablet-map path (sendRemoteMapTo, around :1725). /remote/vis/request and /remote/map/request are limited to one per 250 ms; this one is not. |
| medium | network | Null-dereference window in SimpleWebSocketServer::sendTo | ThirdParty/juce_simpleweb/SimpleWebSocketServer.cpp, both sendTo overloads and closeConnectionInternal: connectionMap.contains(id) then connectionMap[id]->send(...) take the lock separately. onConnectionCloseCallback/onErrorCallback remove the entry on an asio thread in between, and HashMap::operator[] then returns a null shared_ptr. OSCQueryServer pushes every 30 ms from the message thread, so the window is a subscribed client dropping during a push. |
| medium | mcp | EQ-band undo writes the wrong band or silently does nothing | MCPUndoEngine.cpp:63-68 recognises an EQ record only by group name 'EQ'. wfs_set_parameter files EQ writes under 'escape_hatch' (SetParameterTool.h) and the reverb pre-EQ tools under 'Pre-Processing EQ', so undo falls to state.setParameter, whose lookup returns the first band (WFSValueTreeState.cpp:7421 on, Output and Reverb cases). Reverb post-EQ resolves to no node, so nothing is written and the reply says 'Undid'. In a batch, a reverbPreEQ sub-write has bandIndex >= 0, so applyOne (MCPUndoEngine.cpp, writePayloadHere) writes a reverbPreEQ* property onto the OUTPUT EQ band of the output with the same index. |
| medium | mcp | Staleness is keyed by parameter name only, not channel | MCPUndoEngine.cpp valueTreePropertyChanged stores lastWriterByParamId[paramName] with no channel, and checkStalenessOrEmpty reads it by name. An operator or tracker move of input 5 makes the undo of the AI's move of input 3 'stale', and an MCP write to another channel hides a real operator edit. The override notification and isSelfCorrected have the same key, and pending notifications are de-duplicated by name. |
| medium | mcp | Tier 1 includes mute-all, host redirects, file paths and +24 dB EQ; nothing is rate-limited | File paths are fixed: validateProjectFileName (MCPParameterValidation.h) refuses anything but a plain name at all three entry points. Still tier 1: input/reverb/effect_apply_mute_macro including unmute_all (MuteTools.h), network_set_t_sip and network_tracking_set_mqtt_host, output, reverb and effect EQ gain up to +24 dB, effectDynMakeup +24 dB, effectDistOutput +12 dB, and effectDelayFeedback up to 95 (all in generated_tools.json). There is no rate limit in MCPDispatcher.cpp. |
| medium | mcp | A timed-out tool still runs later, with no undo record | spatcore/control/mcp/MCPDispatcher.cpp:597 returns false after toolTimeoutMs (5000 ms, MCPDispatcher.h:105), but the queued lambda has no cancelled flag and still runs the handler. The record is pushed only on the success path, so the late write has no history entry. The client is told it timed out and may retry, which doubles relative tools such as wfs_nudge_parameter or channels_shift. |
| medium | state | Snapshot recall skips the load validator | Source/Parameters/WFSFileManager.cpp:3060-3068 and 3088-3093 (input sections and Channel) and Source/Parameters/EffectsSnapshotScope.h:200 and :290 write snapshot values with raw setProperty. Neither validateFileLoadProperty nor the store interceptor runs, so a snapshot holding "nan", "inf" or an out-of-range number lands in the live tree. |
| medium | state | Merge-appended children skip the validator | spatcore/control/state/XmlPersistence.cpp:275-279 appends sourceChild.createCopy() without calling propertyValidator. It is reachable for any <Output>, <Input> or <Effect> beyond the count built from <IO>, and for every GradientShape and SamplerSet. Sampler and gradient values are partly clamped by their own readers. |
| medium | state | Loading a complete config is not transactional | WFSFileManager::loadCompleteConfig (WFSFileManager.cpp:512-628) applies system, network, inputs, outputs, reverbs and effects in turn and continues after a failure. systemConfigSynced becomes true as soon as system.xml loads, so the exit auto-save then persists the hybrid. See also the new finding on openProjectFromFile. |
| medium | gui | GUI: the whole window repaints at 20 Hz for a CPU display that no longer exists | Source/MainComponent.cpp:19806-19809 calls repaint() every 10 ticks while processing. MainComponent::paint (18252-18258) only fills the background and says the thread performance display moved to the Level Meter window. |
| medium | gui | GUI: opening a .wfs file from the OS replaces a running show without asking | Source/Main.cpp:209-219 anotherInstanceStarted calls openProjectFromFile directly. MainComponent.cpp:15660-15709 only goes through ChannelIdentityGate::confirmThenLoadProject, which prompts when the new project's own system.xml and inputs.xml disagree, never because processing is on or a show is loaded. |
| medium | build | Manual releases build the selected branch, not inputs.tag | release.yml:38, 58, 91 and 186 and all four checkouts in plugins-release.yml have no `ref:`. verify-version compares the tag with the version in the selected branch, so running from main after extra commits but before the next version bump passes and attaches untagged code to the old release. |
| medium | build | C1: signing certificate and notary key exposed to tag-pinned third-party actions | Every action is still pinned by tag: apple-actions/import-codesign-certs@v6 and softprops/action-gh-release@v3 (release.yml:75, plugins-release.yml:113) run in the macOS signing jobs, and plugins-release.yml may run `brew install ninja` there too. No always() step removes the .p8 key. The workflow-wide `contents: write` permission also reaches the build jobs. |
| medium | build | OpenCV Windows installer is downloaded and run without a hash check | tools/headtrack/build-headtrack-plugin.ps1:33-35 calls Invoke-WebRequest and then Start-Process with no checksum. Its opencv_world4100.dll is shipped to users. The Linux/macOS source download is pinned by SHA256 (tools/headtrack/CMakeLists.txt:73-75). |
| medium | build | wfs_hip.dll is a committed binary with no hash or provenance | tools/windows/prebuilt/README.md now records the build date (2026-07-26), spatcore commit d1e6f66 and toolchain, but no SHA-256, and nothing in CI checks the file. I compared the five kernel sources embedded in the DLL with spatcore/gpu/Cuda*Kernels.h and they match exactly. The host-side code could not be compared because the spatcore clone is shallow. The Windows release still copies the DLL without checking its age. |
| medium | build | Linux install.sh upgrades nest lang/lang | tools/linux/build-app-tarball.sh:347, 359 and 360 use `cp -R/-a` into folders that already exist; only gnome-shell is deleted first. I ran the extracted install.sh twice in a scratch HOME: lang/en.json and MCP/generated_tools.json stayed at the old version, and the new ones landed in lang/lang, MCP/MCP and gpu/gpu. Worse than first rated: after every upgrade the new binary runs with old strings, old MCP tools and old GPU runtime libraries. |
| low | audio | Output EQ coefficients rewritten while the callback runs (torn set) | Source/MainComponent.cpp:19701 calls outputEQProcessor.setParameters from the 20 ms tick. That reaches OutputEQBiquadFilter::recalculate, which writes b0..a2 one by one (spatcore/dsp/OutputEQBiquadFilter.h:256-260) while processSample reads them (:237). They are now plain doubles. |
| low | audio | Cluster LFO runs on ClustersTab's own GUI timer | Source/gui/ClustersTab.h:450 startTimer(20). The control tick only reads its offsets (MainComponent.cpp:18884-18891). |
| low | mcp | The OSCQuery auditor reads the ValueTree off the message thread | MCPOSCQueryAuditor.cpp:235 calls SurfaceAudit::run(generated, valueTreeState) from run(), on the auditor thread. That calls canWriteParameter for every parameter while the message thread may be writing. For cluster parameters getTreeForParameter const_casts and uses accessors its own comment says 'may materialise a missing node', so it can also WRITE the tree from that thread. It now runs only when OSCQuery starts, so the window is small. |
| low | state | Reload Complete Backup pairs backups by index across generations | WFSFileManager::loadCompleteConfigBackup (WFSFileManager.cpp:633-707) still uses getBackups(section)[backupIndex] for each family. Every exit auto-save (MainComponent.cpp:13765) adds a backup of system.xml only, so index 0 is routinely from another generation than inputs[0]. The code is currently unreachable from the GUI, because the button is dead (see finding). |
| low | build | CI does not build feature branches | ci.yml triggers on push to main and on pull requests into main only. plugins-ci.yml and headtrack-plugin.yml have the same branch limits plus path filters. |
| low | build | CI builds the app in Debug only, with no -Werror, sanitizers, app tests or plugin tests | ci.yml now runs the spatcore unit tests and three Python checks. The app is still built in Debug only, with no -Werror or sanitizer job. Not run anywhere in CI: the app's WFS_TEST_* self-tests, the control-replay drivers, offline-render, tools/fuzz, and tools/mcp/test_generate_mcp_tools.py (25 tests, all pass in under a second). run_selftest.py and common.py need APPDATA and Windows window handles, so they cannot run on the Linux runner as written. |
| low | audio | patchedInputBuffer / wfsOutputBuffer grown in the audio callback | prepareToPlay now pre-sizes patchedInputBuffer and stereoRawBuffer (Source/MainComponent.cpp:17498-17505). wfsOutputBuffer is still first sized in the callback (:17904-17908), and applyInputPatch still calls setSize when numRenderSources changed without a device restart (:14770-14783). |
| low | audio | Sampler has no sample-rate conversion | Source/Sampler/SamplerEngine.h:183-193 steps one source sample per output sample. The cell's sampleRate is stored (SamplerManager.h:138-140) but never used for playback. |
| low | audio | No cap on sampler import length | Source/Sampler/SamplerFileOps.h:36-52 casts lengthInSamples to int and allocates the whole file (twice for multichannel). Only negative or zero lengths are refused. |
| low | audio | Sampler not prepared for channels added at runtime | samplerManager->prepare is called only from prepareToPlay (Source/MainComponent.cpp:17662); handleChannelCountChange (:15245-15471) never calls it. A new channel's activation is refused with 'only N engines prepared' (SamplerManager.h:83-90) until the audio device restarts. |
| low | audio | Reverb upsampling leaves stale samples when the block is not a multiple of the ratio | Source/MainComponent.cpp:17954-17975 writes only (numSamples / ratio) * ratio samples of returnData; the tail keeps the previous block. The last input sample of every block is also held rather than interpolated (:17969). |
| low | audio | Formal data races on processingEnabled and channelActive | Source/MainComponent.h:354 is still a plain bool read in the callback (MainComponent.cpp:17736). SamplerManager.h:397 is still std::vector<bool> written by the message thread (:99) and read by the audio thread (:71, :360). |
| low | audio | Whole window repaints at 20 Hz | Source/MainComponent.cpp:19807-19809 still calls repaint() every 10 timer ticks (50 ms) while processing. |
| low | network | RTTrP decoder can step backwards | Source/Network/RTTrPDecoder.cpp:153: offset += skipSize - 2 with skipSize 0 or 1 moves offset back. The loop is bounded by numSubMods (at most 255) and every read is bounds-checked, so this gives a mis-parse, not a crash or hang. |
| low | network | An oversized MQTT packet desyncs the stream | Source/Network/TrackingMQTTReceiver.cpp:301: when a packet is larger than READ_BUFFER_SIZE the buffer is reset to 0 mid-packet, and the rest of the payload is parsed as packet headers. It should skip remainingLength bytes or drop the connection. |
| low | network | Find My Remote password logged in clear | OSCManager::sendFindDevice queues /findDevice with the password as a string argument; the rate-limiter send callback logs it with logSentWithDetails (OSCManager.cpp:98), and OSCLogger::formatOSCArguments prints string arguments verbatim. |
| low | network | Dead OpenSSL 1.1.1g still on the link line; the module header defaults to secure mode on | WFS-DIY.jucer defines SIMPLEWEB_SECURE_SUPPORTED=0 for the exporters, but ThirdParty/juce_simpleweb/juce_simpleweb.h:25-27 still lists ssl/crypto as module libraries and :73-74 still defaults the macro to 1. |
| low | mcp | M4: non-finite MCP arguments | The original tools use readFiniteNumber. Two tools added on 2026-11-24 bring it back: the acoustic options of output_apply_array_geometry (ArrayWizardTools.h:131) and polygon points in input_gradient_shape_add. See findings. |
| low | state | cleanupBackups is never called | WFSFileManager::cleanupBackups (WFSFileManager.cpp:3198) has no caller. Each exit, patch auto-save and complete save adds files to backups/ without limit. |
| low | state | Snapshot scope for new snapshots is keyed by slot and not remapped after a channel is deleted or moved | SnapshotSession::currentScope (Source/gui/snapshots/SnapshotSession.h:591, used at :644) and ParameterDirtyTracker::dirtyKeys (ParameterDirtyTracker.h:210) are keyed by slot. handleChannelCountChange (MainComponent.cpp:15245) neither remaps nor clears them, so after a delete or reorder the exclusions apply to other channels at the next Store. Existing snapshots re-read their scope by channel number from disk and are fine. The excluded items of a deleted input number are also lost when its snapshot is re-stored; the code comment at WFSFileManager.cpp:2831 admits this. |
| low | state | Bounds drift between CSV and WFSParameterDefaults.h (eqQ, eqSlope, binauralOutputChannel); patch cols has no bound | WFS-UI_output.csv lists eqQ and eqSlope max 20, code has 10 and 1 (WFSParameterDefaults.h:830, 834). The binauralOutputChannel CSV max is 62, code 126 (:114). Also new: inputFRdiffusion default is 20 in the CSV and 40 in code (:583). patch cols still has no bounds entry. |
| low | gui | Low: two lambdas capture transient UI raw (SetAllInputsWindow, GettingStartedWizard) | Source/gui/SetAllInputsWindow.h:882 still captures &button for 200 ms, and InputsTab.h:7983-7985 recreates the window when it was hidden, so apply, close and reopen within 200 ms frees that button. Source/gui/GettingStartedWizard.h:517 and :668 still post callAsync([this]) from an object that openGettingStartedWizard resets (MainComponent.cpp, start of openGettingStartedWizard). |
| low | gui | Low: double-encoded degree sign in UsbDongleClient | Source/DSP/UsbDongleClient.h:284 still has String::fromUTF8 of the two-character sequence, so the text shows an extra A-circumflex before the degree sign. |
| low | gui | Low: the scope for new snapshots is keyed by slot and not remapped after a channel is deleted | Source/gui/snapshots/SnapshotSession.h keeps currentScope for the session (used by editScope at 435-440 and by storeNamed). Keys are itemId_channelIndex (WFSFileManager.h:378-409) and nothing in the session remaps or clears it when the channel list changes. update() and editScope() of an existing snapshot now re-read from disk, so only the scope for new snapshots is affected. |
| low | gui | Maintainability: dead #if 0 blocks in OutputsTab.h | Source/gui/OutputsTab.h:3041-3191, 3193-3319 and the nested 3222-3313. They also hold the only two LOC keys missing from en.json (help.outputs.body.arrays and .tuning), which is harmless because the code is compiled out. |
| low | build | Nothing checks that generated files are fresh | No workflow runs generate_mcp_tools.py, gen_effects_module_ui.py or gen_proofreading_checklists.py. The Visual Studio pre-build step ends in `exit /b 0` (WFS-DIY.jucer:743, 748), so a generator failure goes unnoticed. All three outputs are currently fresh: regenerating them in a scratch copy changed nothing. |
| low | build | No fuzz target for SOFA files parsed by libmysofa | tools/fuzz contains only the OSC fuzzer. The spatcore tests load the one good fixture file. spatcore/binaural/SofaLoader.h reads user files from the project's sofa/ folder. |
| low | build | Installers ship without the AGPLv3 text or the full BSD and Apache texts | The Inno installer (Installer/WFS-DIY-Installer.iss:101-103) and the DMG ship LICENSE and THIRD_PARTY_NOTICES.md only. The notices link to the AGPL and Apache texts and summarise libmysofa's BSD licence. The Linux and macOS plugin packages ship less still; see the new finding. |
| low | build | Dead OpenSSL 1.1.1g on every link line | -lssl -lcrypto remain in Builds/LinuxMakefile/Makefile:48 and 69 and project.pbxproj:1680 and 1776; libssl.lib and libcrypto.lib remain in WFS-DIY_App.vcxproj:99, 106, 159 and 166. ThirdParty/juce_simpleweb/juce_simpleweb.h:73-74 still defaults secure mode to 1. Every exporter sets SIMPLEWEB_SECURE_SUPPORTED=0, so the code is unused. 20 static libraries are still committed. |
| low | build | Linux system install puts the .desktop file where desktops don't look | build-app-tarball.sh:336 sets DESKTOP_DIR to $PREFIX/share/applications, which is /opt/wfs-diy/share/applications for --system. The binary goes to /opt/wfs-diy/bin, which is not on PATH, yet the script says to launch from the application menu. |
| low | build | Two bridge .so copies split the plugin registry on Linux | Plugin/Installer/build-tarball-linux.sh:82-83 stages one copy with VST3 and one with LV2, and install.sh installs both. BridgeLoader.cpp:59-68 loads the first copy it finds walking up from the plugin, so a VST3 Master and an LV2 Track in one host never see each other. On macOS both formats fall back to the single copy under VST3/WFS-DIY. |
| low | build | Unneeded touchscreen udev rule | assets/linux/70-wfs-diy.rules:26 still opens touchscreen event devices, although its own comment says the app has not needed that since JUCE 9. The installer still offers it. |
| low | build | MainComponent.cpp size and self-tests in the release binary | The file grew from 17.7k to 21,025 lines. The self-test and UI-snapshot code runs from about line 3381 to 13672 (about 10,300 lines, up from 7,500) and is compiled into Release, gated only by environment variables. The constructor is about 3,280 lines (98-3379) and timerCallback about 1,500 (18331-19830). |
| low | build | Header-only tabs compiled into one translation unit | InputsTab.h 8,681 lines, NetworkTab.h 6,158, ReverbTab.h 5,941, SystemConfigTab.h 5,536, MapTab.h 5,276. /bigobj is still required (WFS-DIY.jucer:742, 747). |
| low | build | Copied code: CircuitTabHandler and similar | CircuitTabHandler is still defined four times: InputsTab.h:8626, OutputsTab.h:2872, ReverbTab.h:5886, ClustersTab.h:3079. |
| low | build | Dead code: #if 0 blocks in OutputsTab.h | Three blocks remain at OutputsTab.h:3041, 3193 and 3222 (the last inside the second), about 270 lines. They refer to translation keys that no longer exist (help.outputs.body.arrays and .tuning). |
| low | build | Bounds drift: eqQ, eqSlope and binauralOutputChannel | tools/audit_param_bounds.py now reports one drift: binauralOutputChannel is -1..62 in WFS-UI_config.csv and -1..126 in WFSParameterDefaults.h:113-114. The output eqSlope row in WFS-UI_output.csv still allows 0.1..20 while the header has 0.1..1; the script lists it separately rather than as drift. |
| low | build | Double-encoded degree sign in UsbDongleClient.h | Now at Source/DSP/UsbDongleClient.h:284: String::fromUTF8 of a double-encoded degree sign. |

Low items were re-read by one reviewer and not cross-checked.

**Confirmed fixed since the re-audit:**

- Binaural worker keeps using ring pointers after stopProcessingForConfigurationChange
- R2: binaural prepare silences the whole PA
- Update-banner URL opened without a host check
- Tracking-OSC unbounded callAsync (N5), clean TCP/MQTT close spin (N3), OSCQuery tree built on asio threads (N4), plugin bridge destructor (P1), plugin ADM nesting (B3), update-check JSON (B6)
- Sub-tree undo (sampler, gradient, ADM, network targets) reported success and changed nothing
- Sampler-set nudge off by one and never reaching the audio
- M3: MCP undo of a channel create or delete resized the tree under a running engine
- M1: nested JSON overflowing the stack
- B4: MCP file names reading absolute, '..' and UNC paths
- Sampler level and attenuation unbounded
- Backups: 1-second name resolution, snapshot backups matching section patterns
- G1: tabs outlived by parameters at shutdown

## 6. Suggested order of work

1. **Wrong values reaching the PA:** audio-N1 (shelf slope NaN), network-N1 (EQ band), network-N4 (OTOMO start order), network-N2 and network-N3 (ADM axes, targets after the tablet).
2. **Sources that move by themselves:** gui-N1, gui-N2 and gui-N3 together, then gui-N4. N1, N3 and N4, plus gui-N16, are leftover tab numbers from before the Effects tab. Fix them with `TabIndex` names, but read the gui-N1 note about double movement first.
3. **Show data:** state-N1 to state-N4, then state-N5 and state-N6. The first two follow patterns already used in the code: non-undoable input counts, and the wholesale replacement written for map shapes.
4. **Audio engine:** audio-N2 and audio-N3 are small. audio-N8 (a GPU failure is silent) deserves at least a visible warning.
5. **Plugins:** network-N9, network-N5 and network-N7, all in the initial value fetch and send path.
6. **Tests to add with the fixes:** a shelf at maximum slope and gain; one delay step after a long rest; a 32-sample block; an EQ write to band 5; a parameter-plus-start OTOMO burst; opening a second project with fewer shapes, sets and targets. The harness can run on Linux in CI with a close helper, a process-time helper and `lang/` and `MCP/` staged beside the binary.


## 7. Details

"Check" is what the second, adversarial reader found, including corrections to the first claim. Where the two differ, trust the check.

### High

#### audio-N1: Reverb EQ shelf slope inside its documented range produces NaN and kills the reverb, then the outputs, until the device restarts

`spatcore/dsp/ReverbBiquadFilter.h:158`

- **Mechanism:** The low-shelf and high-shelf formulas (:158 and :188) take sqrt((A+1/A)*(1/S-1)+2). For S above about 1 with enough gain the argument is negative, so alpha and every coefficient become NaN. setParameters clamps S to 0.1..20 (:68). The app declares 0.1..20 as the legal range for both reverb EQs (Source/Parameters/WFSParameterDefaults.h:970 and :1077), so OSC, OSCQuery, the MCP tool (generated_tools.json, maximum 20) and project loads all accept it. MainComponent.cpp:19578 and :19616 pass it straight through. NaN enters the biquad state, and recalculate() never clears that state, so putting the slope back does not help. There is no finite check in ReverbEngine, ReverbReturnProcessor or getNextAudioBlock. The NaN is mixed into every output fed by that node, and the output EQ biquads (OutputEQBiquadFilter.h:237) and tap shelves then hold NaN too, which also takes out the direct sound on those outputs.
- **Trigger:** A reverb post-EQ or pre-EQ band is a shelf at +12 dB. One OSC message (/wfs/config/reverb/postEQ slope value 10, or /wfs/reverb/preEQslope 1 1 10), one MCP call, or a project file with that value arrives. At S=20 a gain of about 6 dB is enough; at S=2 it takes about 23 dB. I ran the class: S=5 at +12 dB is finite, S=10 gives NaN, and with the slope set back to 0.7 the output is still NaN after 100,000 samples.
- **Check (confirmed):** ReverbBiquadFilter.h:158/:188 take sqrt with no guard. The slope clamp is 0.1..20 (:68), and WFSParameterDefaults.h:970/:1077 plus OSCParameterBounds.cpp:402/445 and generated_tools.json also allow 20. I compiled the class: S=5/+12 dB finite, S=10/+12 dB NaN, S=20/+6 dB NaN, S=2/+24 dB NaN. After restoring S=0.7 the output is still NaN 100k samples later, and also after switching the band off and on. reset() is only reached via prepare. The only isnan in ReverbEngine (:787) is a diagnostics counter, not a scrub. The output EQ's own slope maximum is 1.0, so it only inherits NaN, and only on outputs whose EQ is enabled with a non-off band. Trigger: a shelf band with substantial gain (0 dB is safe) plus an unusual slope value, so high rather than critical.
- **Fix:** Clamp slope to <= 1.0 in both filter classes and in the parameter bounds, defaults, OSCQuery and MCP schema. Do NOT merely clamp the radicand to 0: that gives alpha = 0, so a2 = 1 and the poles sit on the unit circle (at S=5/+12 dB a2 is already 0.976). Also reset filter state when non-finite, and scrub node outputs before the return mix.

#### audio-N2: Output Buffer algorithm is completely silent when the device buffer is smaller than 64 samples

`spatcore/wfs/OutputBufferAlgorithm.h:350`

- **Mechanism:** processBlock calls processor->notifyInputAvailable(numSamples), which stores the size of this block, not the ring fill level (OutputBufferProcessor.h:166-170). The worker waits until samplesAvailable >= 64 (:304) and recomputes the real fill level only after a read (:322-325). With 32- or 48-sample blocks the stored value never reaches 64, so the worker never processes. InputBufferProcessor stores getAvailableData() instead (InputBufferProcessor.h:146) and does not have the problem.
- **Trigger:** Interface set to a 32-sample buffer, Processing Algorithm = Output Buffer, processing on. Every callback stores 32, every worker keeps waiting, and all WFS outputs stay silent with no error or log.
- **Check (confirmed):** OutputBufferAlgorithm.h:350 passes numSamples. OutputBufferProcessor.h:166 stores it verbatim, the worker needs >= 64 (:272, :304), and the fill level is recomputed only after a read (:322-325). Every callback stores 32 or 48 again, so the worker never runs; samplesAvailable has no other writer. InputBufferProcessor.h:146 stores the real fill level. No minimum buffer size was found in the app. It is total silence, normally found at setup, and a buffer of 64 or more, or the Input Buffer algorithm, avoids it.
- **Fix:** Have the worker compute the minimum getAvailableAt() over its own read positions instead of trusting the notified number. This also avoids the callback racing the worker's own store. The read positions belong to the worker, so do not compute it in the callback.

#### audio-N3: A one-shot delay change glides over as long as the delay had been static, i.e. minutes

`spatcore/dsp/DelayTargetSmoother.h:154`

- **Mechanism:** observe() sets the new ramp length to max(time since the last change, window) with no upper bound. That is fine for a 50 Hz stream of changes, but for a single change after a long rest the ramp takes as long as the rest did. The main CPU path is protected because MainComponent feeds it an exponential series (:17868). These callers pass raw targets: the effects delay taps (MultitapDelayModule.h:381-382), the HRTF binaural renderers (StructuralHrtfRenderer.h:145, SofaHrtfRenderer.h:239), and the reverb and effects feed taps (AcousticTap.h:102), whose delays come straight from the calculation engine.
- **Trigger:** An effect delay sits at 375 ms for 5 minutes, then a cue, OSC message or typed value sets 500 ms. I ran MultitapDelayModule: 2 s later the echo is at 375.9 ms, after 33 s 388.6 ms, after 2.5 min 438.7 ms, and it only reaches 500 ms after about 5 minutes, whatever the 200 ms Glide says. The same happens to the interaural delay when a snapshot moves a source less than about 5 m: the headphone image drifts for minutes.
- **Check (confirmed):** DelayTargetSmoother.h:154 is max(elapsedSinceLast, window) with no upper bound. My run with a 200 ms window, 300 s at 375 ms then a step to 500 ms: 375.8 ms after 2 s, 437.5 ms after 150 s. With the 5 ms HRTF window, a 10 to 14 ms step after 60 s of rest had moved only 0.33 ms after 5 s. Raw targets are passed at MultitapDelayModule.h:~381, SofaHrtfRenderer.h:239, StructuralHrtfRenderer.h:145 and AcousticTap.h:102, whose matrices come directly from getInputReverbDelayTimesMs (MainComponent.cpp:17220). Jumps above 3 windows teleport and are not affected. A second change shortens the ramp, so only isolated steps suffer.
- **Fix:** Cap the ramp when the previous one has finished. Use a cap of about max(2 x window, ~100 ms) rather than 2 x window alone, because 2 x 5 ms would turn 20-50 Hz update streams into staircases. Add a test for one step after a long rest.

#### network-N1: Output EQ over OSC ignores the band: every write lands on band 1

`Source/Network/OSCManager.cpp:3032`

- **Mechanism:** parseOutputMessage reads /wfs/output/EQgain <ID> <band> <value> into isEQparam and bandIndex (OSCMessageRouter.cpp:1534-1590). The output branch in handleStandardOSCMessage never uses either. It stores {paramId, channelIndex, value} in pendingParamUpdates under the key param:channel, and the drain calls state.setParameter(eqGain, value, channel). WFSValueTreeState::getTreeForParameter, Output case (about :7655-7665), returns the first Band child that has the property, which is always band 1. Because the key has no band, several bands written in one drain also collapse to one write. The outbound side is broken too: valueTreePropertyChanged sends a two-argument /wfs/output/EQgain <ch> <value> without the band, which the app's own parser rejects because it needs three arguments.
- **Trigger:** With the documented command from WFS-UI_output.csv, send /wfs/output/EQfreq 3 5 8000 then /wfs/output/EQgain 3 5 -6. Output 3 band 1 (default Low Cut, 80 Hz) moves to 8 kHz, so the speaker loses almost everything below 8 kHz, and band 5 is untouched.
- **Check (confirmed):** OSCManager.cpp:3027-3042 (output branch) never uses parsed.isEQparam or bandIndex and keys on paramId:channel. drainPendingParamUpdates calls state.setParameter, and getTreeForParameter's Output case returns the first Band that has the property. The comment in applyEffectUpdate even admits 'exactly what the output EQ still does today'. Outbound (OSCManager.cpp:~1296) sends the 2-argument buildOutputMessage, and parseOutputMessage rejects EQ with size<3. Correction to the scenario: band 1's default shape is 0 = Off (WFSParameterDefaults.h:838) and shape 0 is bypassed in OutputEQBiquadFilter.h:110, so the 8 kHz low-cut effect needs band 1 to be switched on. With band 1 off the write is inaudible, and an EQshape sent for any band switches band 1 on.
- **Fix:** As proposed, plus the two other places that collapse bands. OSCIngestQueue keys /wfs/output/ on address|first int, so a burst of bands loses all but the last before the handler runs: bypass or extend the key for the EQ addresses. Outbound, OSCRateLimiter needs N18's fix. Validate band 1..numEQBands and change the OSCQuery range from 0-5 to 1-6.

#### network-N2: ADM-OSC per-axis messages arriving together revert each other

`Source/Network/OSCManager.cpp:7052`

- **Mechanism:** For /adm/obj/N/x, /y, /z, /xy, /azim, /elev and /dist, handleADMOSCMessage reads the current X/Y/Z synchronously, replaces one axis, then writes all three axes later in callAsync (:7120-7134). The ingest queue drains many FIFO items in one timer tick on the message thread, so the second message still reads the old position before the first one's write has run. Its deferred write then restores the first axis to the old value.
- **Trigger:** An ADM source that sends /adm/obj/1/x 0.5 and /adm/obj/1/y 0.5 as separate datagrams, a normal ADM-OSC form. Both land in one 16 ms drain. The first lambda sets X, the second writes old X with new Y. The source moves only in Y, and X stays wrong at the end of the move. The same happens with azim/elev/dist.
- **Check (confirmed):** handleADMOSCMessage reads X/Y/Z synchronously (OSCManager.cpp:7052-7055, polar ~7100) and writes all three in a callAsync (:7120). /adm/ is not in the coalescing rules, so messages go through the FIFO. OSCIngestQueue::drainBatch handles up to 512 items in one message-thread timer callback, so no callAsync runs between the /x and /y messages and the second restores the old X. The same happens for messages in one bundle. Only inputs with an ADM mapping are affected (default is -1, none), and combined xyz/aed messages are safe.
- **Fix:** Do the read, modify and write together: move the read of the current position and the mapping inside the callAsync lambda, or write directly, since the drain already runs on the message thread.

#### network-N3: Input X/Y moves are not sent to plain OSC targets listed after a Remote target

`Source/Network/OSCManager.cpp:1339`

- **Mechanism:** In valueTreePropertyChanged the per-target loop handles a Remote target's inputPositionX/Y with break ('Exit target loop - buffering handled below'). That leaves the loop over all targets, not just the Remote branch. The buffered send below serves only Remote targets, so any Protocol::OSC target at a higher index never gets the position. The break needs only protocol == Remote and Tx on; the tablet does not have to be connected.
- **Trigger:** Network table row 1 is the tablet (Remote), row 2 is a plain OSC target such as a backup WFS-DIY or a visualiser. Drag a source on the Map or recall a snapshot. Row 2 receives Z, attenuation and the rest, but never positionX or positionY. Swapping the two rows makes it work.
- **Check (confirmed):** OSCManager.cpp:1339 'break' leaves the for loop over MAX_TARGETS. The block below it only calls sendInputPositionXYToRemote or the cluster flush. Remote needs only protocol==Remote and txEnabled. Nuance: moves that come from the tablet itself are not hit, because the incomingProtocol check 'continue's before the break. Desktop, OSC-in, snapshot and tracking moves are hit. ADM targets have their own path and are unaffected. 'continue' is a correct fix.
- **Fix:** Replace break with continue.

#### network-N4: OSC start command runs before the destination sent just ahead of it

`spatcore/control/osc/OSCIngestQueue.cpp:252`

- **Mechanism:** Per-channel messages go into an unordered_map keyed address|channel and are drained from coalesced.begin(), on the stated assumption that their order does not matter. The /wfs/input/ and /wfs/effect/ rules also cover the transport verbs otomoStart, otomoStop and otomoPause, which are not in the bypass list. handleOtomoTransport posts its own callAsync, while parameter writes go to pendingParamUpdates and a separate drain callAsync, so whichever is dequeued first runs first. startMotion reads destination, duration and mode from the tree at that moment (AutomOtionProcessor.h:321-400). I ran the same container and juce::String hash formula with GCC's standard library: with otomoStart sent last after five otomo parameters, it was dequeued first for all 64 channels.
- **Trigger:** A QLab group fires /wfs/input/otomoX 1 4, otomoY 1 2, otomoDuration 1 10 and otomoStart 1 1 together. On Linux the start is processed first, so the source flies to the previous cue's destination with the previous duration, and the new values are stored after the move has begun.
- **Check (confirmed):** The bypass list (OSCManager.cpp:174-181) has no otomo verbs, and OSCIngestQueue.cpp:252 takes coalesced.begin(). I ran real juce::String with libstdc++: the drain order was the exact reverse of insertion (Start, Duration, Y, X), and with the same hash formula Start came first on 64/64 channels in both 4- and 6-message sets. handleOtomoTransport then posts its callAsync before the drain is posted. If any parameter is dequeued before the verb, the drain callAsync is posted first and applies everything, so the bug needs the verb to be first in that tick, which is the normal case with libstdc++. libc++ (macOS) should also insert at the front of the list and MSVC appends; I could not run either here, so Windows is probably mostly unaffected.
- **Fix:** Drain in arrival order using a sequence number per entry (keep the newest position for a replaced key), and call drainPendingParamUpdates() at the start of the transport lambda. Both parts are needed.

#### network-N5: Plugin Master drops a value that returns to the last one it sent

`Plugin/Source/Shared/RateLimiter.cpp:59`

- **Mechanism:** RateLimiter sends only when |pending - lastSent| > epsilon, and lastSent changes only on a send. Values the app pushes back (onQueryOscPush to the Track) never update it, and neither does a disconnect or reconnect. If the app's value changed by any other route, a DAW write equal to the last sent value is silently discarded. Every native-variant parameter passes through here: attenuation, X/Y/Z, directivity, rotation and more.
- **Trigger:** DAW automation puts input 5 at -10 dB, which is sent. The operator, or a snapshot, sets it to -40 dB in WFS-DIY, and the plugin follows. Playback reaches a point that writes -10 dB again. The plugin shows -10 but nothing is sent, so the channel stays at -40. The same applies after the app is restarted and the Master reconnected.
- **Check (confirmed):** RateLimiter.cpp:56-66 suppresses when |pending-lastSent|<=epsilon. lastSent is written only on send, and there is no clear on connect, disconnect or inbound. An inbound OSCQuery push sets the parameter under isApplyingRemoteChange, so nothing is posted. Correction: for an operator's edit the plugin follows and the later DAW write is dropped as described. For a snapshot recall, float values are string vars and pushValueChange sends them as ',s' (OSCQueryServer.cpp ~390), which decodeOscPacket rejects. The plugin then does not follow at all, and a DAW write of the same value never reaches parameterChanged.
- **Fix:** Invalidate lastSent for path+channel on inbound values and clear all entries on connect. Also make pushValueChange emit ',f' for parameters whose bounds are float (it only handles isInt), otherwise the snapshot case stays broken.

#### network-N7: Disconnecting the plugin Master during the initial value fetch force-kills a thread inside the DAW

`Plugin/Source/Shared/OscQueryClient.cpp:275`

- **Mechanism:** connectionOpened runs on the WebSocket client thread and calls fetchCurrentValue for every subscribed path in turn: 15 blocking HTTP GETs per native Track, each up to several seconds, with no exit check. disconnect() calls ws->stop(), which does stopThread(1000) (SimpleWebSocketClient.cpp:33). If the loop is still running after one second, JUCE kills the thread by force (juce_Thread.cpp:318-327), possibly while it holds the client mutex, a bridge gate or the heap lock.
- **Trigger:** A session with 16 or more Tracks: press Connect, then within the next seconds press Disconnect, remove the Master or close the project. 240 sequential GETs take well over a second, so the thread is killed in the host process, with a likely DAW hang or crash.
- **Check (confirmed):** connectionOpened (OscQueryClient.cpp ~283) runs on the WebSocket thread and does a sequential blocking httpGet for each path from a local copy, so clearing subscribedPaths in disconnect() does not stop it. SimpleWebSocketClientBase::stop calls stopThread(1000), and JUCE's Thread::stopThread calls killThread on timeout (juce_Thread.cpp:~318-327). ~MasterProcessor also reaches this through disconnectFromApp. 12 shared + 3 position paths = 15 GETs per native Track, each needing a tree build in the app. Established from code, not reproduced in a DAW. The window lasts only while the initial fetch runs.
- **Fix:** Fetch the initial values on a joinable worker that checks an exit flag between requests, use one namespace GET per connect instead of one per leaf, and wait for the worker without a kill timeout.

#### network-N9: After a project load the plugins cannot read any current value from the app

`Plugin/Source/Shared/OscQueryClient.cpp:241`

- **Mechanism:** ValueTree::fromXml leaves every loaded property as a string. buildInputChannelJson converts only 's' typed values and publishes numeric ones as the raw var, so the reply is "VALUE":["-12.5"] with TYPE f (OSCQueryServer.cpp buildInputChannelJson and makeParamNode). fetchCurrentValue accepts only double, int, int64 or bool and returns false for a string. The server does not push on LISTEN, so the Track keeps its own stored or default values.
- **Trigger:** Load a show in WFS-DIY, then connect the plugin Master. Tracks show their own values instead of the app's. The first touch of one position control sends all three axes from the plugin (sendCartesianPositionsToApp), so the source jumps to the plugin's stale Y and Z.
- **Check (confirmed):** buildInputChannelJson (OSCQueryServer.cpp:1060) converts only for tag 's' and otherwise publishes the raw var. I confirmed JUCE writes a string var as "VALUE": ["-12.5"] and that it parses back as isString. fetchCurrentValue accepts only double/int/int64/bool. fromXml yields strings (the code's own comments say so). Raised to high: load show, connect plugin, touch one position control sends all three axes from the plugin's stale cache (sendCartesianPositionsToApp), so the source jumps on ordinary use. Related: pushValueChange sends string-held float values as ',s', so snapshot recalls never reach the plugins either.
- **Fix:** Convert by bounds type in both the VALUE field (inputs, outputs, reverbs, config) and pushValueChange (',f' for non-int bounded parameters), and accept numeric strings in the client.

#### state-N1: Ctrl+Z on System Config or Network reverts output/reverb counts and the processing flag while the engine keeps running

`Source/Parameters/WFSValueTreeState.cpp:4433`

- **Mechanism:** setNumOutputChannels (WFSValueTreeState.cpp:4433-4456) and setNumReverbChannels (:4553-4598) add and remove whole channel subtrees through the active UndoManager. SystemConfigTab never opens another transaction: every later setConfigParam (WfsParameters.h, e.g. master level at SystemConfigTab.h:3238) and even runDSP (SystemConfigTab.h:3444) is appended to that same open JUCE transaction. The global Ctrl+Z handler (MainComponent.cpp:20498-20503) only calls state.undo() and repaintActiveTab(). It checks neither isProcessingEnabled nor calls handleChannelCountChange. The MCP version of this problem (M3/R4) was closed, but the operator's own keyboard path was not.
- **Trigger:** After loading a show, the operator raises outputs from 16 to 32 on System Config, starts processing, then changes the master level and presses Ctrl+Z. One undo reverts the master level, sets runDSP to false in the tree (the button reads OFF and the isProcessingEnabled guards pass) and deletes outputs 17-32 with their settings, while audio still runs with 32 outputs. The next snapshot cue reaches handleConfigReloaded, sees shapeChanges (MainComponent.cpp:16070) and stops processing mid-show.
- **Check (confirmed):** setNumOutputChannels opens one transaction (WFSValueTreeState.cpp:4433) and writes children and counts through getActiveUndoManager (:4439-4456). setNumReverbChannels does the same (:4554-4599). WfsParameters.h:57-73 setConfigParam writes with getUndoManager() and never begins a transaction. SystemConfigTab.h contains no beginNewTransaction or beginUndoTransaction, so MasterLevel (:3238) and runDSP (:3444) join the open transaction. Ctrl+Z (MainComponent.cpp:~20488-20503) only calls state.undo() and repaintActiveTab(). SystemConfigTab listens to the config tree, so loadParametersToUI (:2838) then shows Processing OFF while MainComponent::processingEnabled is unchanged. The next recall reaches handleConfigReloaded, finds shapeChanges and calls handleChannelCountChange, which stops processing. Even without a count change, one Ctrl+Z reverts every System Config edit since the last load, runDSP included. Corrections: WFSValueTreeState.h:1211 shows the output/reverb undo is deliberate, but the engine side was never wired. A reverb count change with un-owned positions opens a second transaction in redistributeAllReverbPositions (:6739), so later edits join that one and the count goes only on a second undo. Trigger: the edit was made in the same session, no load or input/effect count change has cleared history since, and System Config or Network is the active tab.
- **Fix:** Proposed fix works. Also update the comment at WFSValueTreeState.h:1211, and redistributeAllReverbPositions when called from the count change, so no partial history survives. runDSP must be written with nullptr in toggleProcessing and in the other setConfigParam("ProcessingEnabled") callers.

#### state-N2: Opening or reloading a project keeps the previous show's gradient-map shapes and sampler sets

`Source/Parameters/WFSFileManager.cpp:3813`

- **Mechanism:** applyInputsSection merges inputs.xml onto the live tree with mergeTreeRecursive, which matches id-less children by ordinal and never removes a live child the file lacks (XmlPersistence.cpp:213-283). GradientShape has no id, and SamplerSets are variable-length. applyInputChannelInventory keeps existing channels with the same number and does not reset them (WFSValueTreeState.cpp:3800-3830), and no load path calls resetToDefaults. The author fixed exactly this for the new MapShapes list (WFSFileManager.cpp:3684-3705), but the two lists that affect audio were left on the merge.
- **Trigger:** Show A has three shapes on layer 1 of input 1, driving attenuation. With A open, the operator opens show B (.wfs double-click, or select folder and Reload Complete), whose input 1 has layer 1 enabled with one shape. Input 1 now has B's shape plus A's shapes 2 and 3, which are rasterised and attenuate the source. The next Save writes them into B's inputs.xml. In the same way, Reload Input Config does not discard shapes or sets added since the last save.
- **Check (confirmed):** applyInputsSection (WFSFileManager.cpp:3813) uses mergeTreeRecursive, which matches id-less children by ordinal and never removes extra live children (XmlPersistence.cpp:213-283). GradientMapData.h:133 creates GradientShape without an id. applyInputChannelInventory keeps channels whose number exists in both shows and does not reset them. resetToDefaults has no caller. The same hazard is described and fixed for MapShapes only, in applyConfigSection. Snapshot recall replaces gradient layers wholesale, so only project and section loads are affected. Trigger: a second show, or a reload, in the same session where the live list is longer than the file's. SamplerSets match by id, so sets with ids absent from the file survive in the same way.
- **Fix:** In applyInputsSection, before or after the merge, replace each GradientLayer's shape children and the Sampler's SamplerSet children wholesale from the file for every channel the file contains, as is done for MapShapes.

#### state-N3: A sampler set is lost on save and load after deleting one set and adding another

`Source/gui/SamplerSubTab.h:1762`

- **Mechanism:** onDeleteSet (SamplerSubTab.h:1372-1400) removes the child without renumbering the remaining ids. saveSetToValueTree then stamps a new set with id = its ordinal (SamplerSubTab.h:1762), and WFSValueTreeState::addInputSamplerSet (WFSValueTreeState.cpp:1068) does the same with id = existing count. Two siblings can therefore share an id. The live app reads sets by ordinal, so nothing shows. On load, mergeTreeRecursive matches by type and id (XmlPersistence.cpp:226-240): the second set with the duplicate id finds the one just appended and is merged over it.
- **Trigger:** An input has sets 1, 2 and 3 (ids 0, 1, 2). Delete set 1 (ids 1, 2 remain), then Add Set: the new one gets id 2, so the ids are 1, 2, 2. Save Complete, restart and open the project: only two sets exist, the old third set has been overwritten by the new one, and set-select cues for set 3 fail.
- **Check (confirmed):** onDeleteSet removes the child without renumbering (SamplerSubTab.h:1372-1400). saveSetToValueTree stamps id = ordinal (:1762) and addInputSamplerSet stamps id = count (WFSValueTreeState.cpp:1068), so ids 0,1,2 minus the first plus an add gives 1,2,2. Live access is by ordinal (WFSValueTreeState.h:296), which hides it. On load, mergeTreeRecursive finds the just-appended child with the same type and id and merges the next one over it, so one set is lost. The XML file still holds all the sets until the next save, so it can be recovered by hand before then. MCP delete and add take the same path (ChannelLifecycleTools.h:753, 810). Editing a set through saveSetToValueTree re-stamps only that set, so it does not reliably repair the list.
- **Fix:** Renumber SamplerSet ids to their ordinals after every delete and add. On load, treat sets as a list: replace them wholesale, and do not match them by id.

#### state-N4: A project that loads only partly leaves the tree reshaped and the engine on the old shape, with no message

`Source/MainComponent.cpp:15711`

- **Mechanism:** openProjectFromFile calls handleConfigReloaded only when loadCompleteConfig returns true (MainComponent.cpp:15711-15713). loadCompleteConfig returns false if any one section is missing or corrupt, after having applied all the others, including the channel counts from system.xml. The else branch (:15744-15747) only logs 'no config files found', which is wrong. SystemConfigTab's reload of the same data deliberately refreshes even on a partial load (SystemConfigTab.h:4570-4577).
- **Trigger:** With show A open, possibly running, the operator double-clicks show B's .wfs, whose folder has no reverbs.xml or a truncated outputs.xml. B's channels, positions and patch are in the tree and the project folder now points at B, but the matrices, patch maps and window title are still A's, and nothing on screen says so. The next cue or snapshot recall sees the count mismatch and stops processing. Quitting auto-saves the hybrid system.xml into B.
- **Check (confirmed):** In openProjectFromFile, handleConfigReloaded runs only if loadCompleteConfig returned true. The else branch only logs 'no config files found'. loadCompleteConfig applies every section and returns false if any one fails; only a missing effects.xml counts as success. The project folder is already switched and systemConfigSynced is set by loadSystemConfig. SystemConfigTab::reloadCompleteConfiguration always refreshes and shows getLastError. Starting processing reloads the patch maps (MainComponent.cpp:15156) but does not re-read the counts. The next recall reaches handleConfigReloaded and stops processing if the shape differs. Trigger is narrow (a missing or corrupt section), and System Config > Reload Complete is a workaround, but nothing tells the operator. Same root cause as state-O4.
- **Fix:** Call handleConfigReloaded whenever any section was applied, and show getLastError. Keep the no-refresh path only for a refusal by the identity gate, which applies nothing. Parsing all files before applying any is the better long-term fix (state-O4).

#### gui-N1: Pushing the Space Mouse on the Inputs tab also drives the whole cluster selected on the hidden Clusters tab

`Source/MainComponent.cpp:2124`

- **Mechanism:** The axisDeflection callback still uses the tab numbers from before the Effects tab was inserted: tab == 4 means InputsTab, tab == 5 means ClustersTab (2117-2126). TabIndex.h now has Effects = 4, Inputs = 5, Clusters = 6, Map = 7. On the Inputs tab the raw puck deflection therefore goes to clustersTab->setControllerDeflection, then positionJoystick.setThumbPosition, which sets normalizedPosition (WfsJoystickComponent.h:55-76). The comment calls this visual only, but ClustersTab::timerCallback runs at 50 Hz whether or not the tab is visible, reads positionJoystick.getCurrentPosition() (ClustersTab.h:2946) and calls applyPositionDelta(jx * 0.05, jy * 0.05) on every input of selectedCluster, which defaults to 1. ControllerManager fires axisDeflection on every tick while Position Control is on, whatever the tab. The SM self-test sets axisDeflection to nullptr, so it cannot see this.
- **Trigger:** Space Mouse enabled, some inputs in cluster 1, operator on the Inputs tab nudging input 12 with the puck. Every member of cluster 1 (or whichever cluster was last selected) moves on stage at up to 2.5 m/s in the same direction. If the operator changes tab while the puck is still deflected, the thumb is never re-centred and the cluster keeps travelling until the Inputs tab is shown again.
- **Check (confirmed):** MainComponent.cpp:2121-2125 uses 4 and 5, while TabIndex.h has Effects=4, Inputs=5, Clusters=6. On the Inputs tab the deflection goes to ClustersTab::setControllerDeflection (:780), then setThumbPosition, which writes normalizedPosition (WfsJoystickComponent.h). ClustersTab::timerCallback (~:2934) reads getCurrentPosition() with no visibility or drag check and moves selectedCluster (default 1) by 0.05 m per 20 ms. ControllerManager fires axisDeflection every tick on every tab. The self-test nulls the callback (:7983). InputsTab is not affected in reverse, because its joystick callback timer runs only during a mouse drag. It needs the Space Mouse enabled and members in the selected cluster.
- **Fix:** The proposed fix is right, including the warning that correcting the indices alone would double-move on the Clusters tab. Simplest: keep a separate display-only thumb offset in WfsJoystickComponent so setThumbPosition never touches normalizedPosition, then use the TabIndex names and zero the thumb on tab change.

#### gui-N2: A Space Mouse unplugged while deflected leaves its last push running for ever

`Source/Controllers/PositionControl/ControllerManager.h:219`

- **Mechanism:** latestAxisValues holds the last raw value of each axis and timerCallback integrates it at 50 Hz (from line 346). Nothing clears it on disconnect: the Disconnected case only writes a DBG line. The event is not even sent for a read error: SpaceMouseDevice::poll() calls closeDevice() before returning false, so ControllerDevice::run() then finds isConnected() false and skips the dispatch (ControllerDevice.h, end of run()). On reconnect tryConnect() zeroes axisValues, and parseAxes only sends changes, so a puck at rest sends nothing to clear the stale value. setEnabled(false) then true does not clear it either.
- **Trigger:** The operator is pushing a source with the puck and the USB cable is pulled or the wireless receiver drops. The input keeps moving in that direction at the last speed, to the stage limit or without limit if constraints are off. Plugging the puck back in does not stop it until that axis is moved again.
- **Check (confirmed):** SpaceMouseDevice::poll (:170-174) closes the device before returning false, so ControllerDevice::run() fails its isConnected() test and never dispatches Disconnected. Even if it did, ControllerManager only does a DBG. latestAxisValues is erased only in forgetDeviceForTest. timerCallback integrates it for ever on the Map, Inputs and Clusters tabs. tryConnect zeroes axisValues and parseAxes sends only changes above 0.001, so a resting puck never clears the stale entry. setEnabled leaves it too. On other tabs the motion pauses, and it resumes on return.
- **Fix:** The proposed fix works. Track in run() whether the device was connected, rather than testing isConnected() after poll. Also clear the state on Connected, so a missed disconnect self-heals.

### Medium

#### audio-N4: Muting or unmuting an input-to-output routing sweeps the pitch, because a muted cell's delay is set to 0

`Source/DSP/WFSCalculationEngine.cpp:1829`

- **Mechanism:** A routing-muted cell publishes delay 0 along with level 0 (:1827-1833; the same for stereo slices :2297-2303 and effect returns :2503-2509). The callback smooths delay with a 100 ms time constant and level with 50 ms (MainComponent.cpp:17868-17869), so the read head slides toward 0 while the sound is still audible, and slides back from 0 while the level is already up.
- **Trigger:** A source is 10 m from the array (30 ms delay) and playing. The operator un-mutes it to an array with the mute macro. Running the app's smoothing through DelayTargetSmoother at 48 kHz/256: about -5.6 semitones at first, -2.7 at 80 ms when the level is already at -1.7 dB, settling after about 250 ms. Muting gives a +4 to +3 semitone chirp during the fade. The step has to be below the 30 ms teleport threshold per block, which it is.
- **Check (confirmed):** WFSCalculationEngine.cpp:1827-1833 publishes delay 0 with level 0 for a muted cell, and the same for stereo slices (~2297) and effect returns (~2503). MainComponent.cpp:17868-17869 ramps delay at 100 ms and level at 50 ms with no special case. My simulation with a 30 ms delay at 48k/256: -4.9 st at 27 ms (level -6.5 dB), -2.7 st at 80 ms (level -1.7 dB), settling after about 250 ms. The per-block step stays far below the teleport threshold.
- **Fix:** Keep the geometric delay for muted cells and zero only the level, while still excluding them from the min-latency and common-attenuation sets as the current 'continue' does. The callback alternative (freeze delay while target level is 0, snap on unmute) also works, but it must cover the first unmute, where the current delay is 0.

#### audio-N5: AutomOtion audio trigger never fires after a manual move, or after a triggered move is stopped

`Source/Automation/AutomOtionProcessor.h:529`

- **Mechanism:** startMotion clears both triggerArmed and waitingForRearm (:529-530). Re-arming happens only when waitingForRearm is true (:939-960). That flag is set again only when a move completes with the trigger enabled (:1036-1040, :1090-1094) or when a start fails (:975-976). stopMotion (:550-569) sets neither, and nothing re-arms when the trigger is switched on. No other file touches the flags.
- **Trigger:** The operator tests a move with Play while the trigger is off, it finishes, and then switches the trigger to audio: loud input never starts the move for the rest of the session. The same happens after pressing Stop, or turning tracking on, during an audio-triggered move. Effect-return moves share the code.
- **Check (confirmed):** AutomOtionProcessor.h:529-530 clears both flags on every committed start. waitingForRearm is set only at :976, :1038 and :1092, the last two only if the trigger is enabled at completion. stopMotion (:550-569) touches neither flag, and grep shows no other writer. Tracking becoming active also goes through stopMotion. One correction: 'rest of the session' is overstated. Running a move to completion with the trigger already enabled sets waitingForRearm and recovers it, but nothing tells the operator so.
- **Fix:** Set waitingForRearm = true whenever a move ends or is stopped, regardless of the trigger setting, and re-arm when the trigger parameter changes to audio.

#### audio-N6: Array mutes, output attenuation and output EQ are dropped for the first tens of milliseconds after a device restart

`Source/MainComponent.cpp:13943`

- **Mechanism:** prepareToPlay calls resizeOutputAttenuation (:17683), which sets every target and every current gain to 1.0 (:13941-13953) instead of the stored value. The real targets are written only on the next control tick (:18547-18561) and then ramped over 50 ms. outputEQProcessor.prepare also clears channelEnabled (spatcore/dsp/MultiChannelEQBank.h:81), so output EQ is bypassed until the 20 ms tick at :19701. The master level is handled correctly at :17680, and the routing matrix keeps its levels across a restart. resizeReverbAttenuation has the same fault.
- **Trigger:** During a show the buffer size is changed, or the interface resets and JUCE restarts it, while processing. An array that is muted, or a tweeter line at -30 dB with a low cut in its output EQ, plays at unity and without its EQ for roughly 20-60 ms before the correct gain is reached.
- **Check (confirmed):** prepareToPlay ends with resizeOutputAttenuation (MainComponent.cpp:17683), which sets targets and current gains to 1.0 (:13941-13953). outputEQProcessor.prepare clears channelEnabled (MultiChannelEQBank.h:81). Real values arrive only from the message-thread tick (:18547-18561, EQ at :19701) and then ramp over 50 ms. Master is handled correctly at :17680. resizeReverbAttenuation has the same fault. The direct path restarts from cleared delay lines, so the first milliseconds (geometric delay) are silent, but the exposure is still tens of ms. handleChannelCountChange calls the same function, but processing is stopped there.
- **Fix:** Proposed fix works. Extract the target computation from the tick into a helper and call it (targets, current gains and EQ params) at the end of prepareToPlay.

#### audio-N7: GPU pipeline can shift one input channel or speaker by a whole block, permanently

`spatcore/gpu/GpuAsyncPipeline.h:202`

- **Mechanism:** The pump checks only ringsIn.front() for a full block, then reads every ring. pushInput writes the rings one by one, channel 0 first (:141-147). If the pump finishes a block and re-checks while the audio thread is still in that loop, ring 0 is ready but later rings are not. Their read() returns 0, pumpIn keeps the previous block for them, and the unread block stays queued, so those channels run one block late from then on. popOutput has the mirror fault: it checks ringsOut.front() (:159) while the pump writes the outputs in order (:228-229), so near an underrun some speakers fall a block behind the others. Nothing realigns the rings.
- **Trigger:** Native GPU WFS with 64 sources at 256/48k and a GPU stall that makes the pump finish just as the next callback pushes. Sources above the race point repeat one block and then stay 5.3 ms late relative to the others until processing is restarted. The window is a few microseconds per block, so it takes a loaded machine or a long show.
- **Check (confirmed):** GpuAsyncPipeline.h:202 tests only ringsIn.front(), then reads all rings and ignores the return of read(). pushInput writes channel 0 first (:141-147) and notifies only at the end, but a pump that has just finished a block re-checks without waiting. A ring that is not yet written returns 0 samples, pumpIn keeps the old block, and the late block stays queued for good. popOutput mirrors this (:159 against the write loop :228-229), leaving part of the destination unwritten. Established by reading, not reproduced; the window is microseconds and needs the pump to finish at the moment of a push, i.e. a near-overrun.
- **Fix:** Check the minimum fill over all rings (or the last ring written) on both sides, or publish a single block counter after all channels are written.

#### audio-N8: A GPU backend failure silences the PA with no log, message or fallback

`spatcore/wfs/NativeGpuWfsAlgorithm.h:135`

- **Mechanism:** When processBlock on the backend fails, the pump sets pumpFailed and exits, reporting only through DBG (GpuAsyncPipeline.h:214-220). NativeGpuWfsAlgorithm then sets ready = false and outputs silence for good (:130-138; the Output Buffer variant does the same). Nothing in Source/ reads hasPumpFailed. The one check, MainComponent.cpp:18438-18440, uses isReady only to pick an underrun counter. prepareToPlay also ignores the return value of prepare() for both GPU algorithms (:17542, :17560), so a failed re-prepare after a buffer or rate change is just as silent. startAudioEngine does have a CPU fallback.
- **Trigger:** The graphics driver resets or the GPU is lost mid-show while a GPU algorithm is active, or a buffer-size change makes the GPU prepare fail. All WFS outputs go silent; the UI still shows processing on and the session log says nothing.
- **Check (confirmed):** GpuAsyncPipeline.h:214-220 reports only through DBG and exits. NativeGpuWfsAlgorithm.h:130-138 then clears ready permanently, and the Output Buffer variant does the same at :141. hasPumpFailed has no reader in Source/. MainComponent.cpp:18438-18440 uses isReady only to choose a counter, so a failed pipeline reports 0 underruns. The prepare() results in prepareToPlay (~17542, ~17560) are discarded, whereas startAudioEngine logs and falls back to the CPU. The outcome is total WFS silence, but the trigger is a rare driver or device loss and restarting processing goes through the fallback path.
- **Fix:** Poll the ready/failed state in timerCallback, log and show it, and fall back to the matching CPU algorithm as startAudioEngine does. Check the prepare() results in prepareToPlay.

#### audio-N9: Each GPU underrun permanently adds a block of latency

`spatcore/gpu/GpuAsyncPipeline.h:157`

- **Mechanism:** On an underrun popOutput clears the output and consumes nothing (:157-166), but the late block is still written by the pump afterwards, so the out-ring stays one block fuller forever. The latency subtracted from the WFS delays is fixed at depthBlocks (getLatencyMs :192). Nothing trims the backlog until the ring overflows at depth + 8 blocks, after which writes are truncated. The effects engine trims its own return ring for this reason (EffectsEngineCore.h:742-750).
- **Trigger:** GPU WFS at 512/48k over a two-hour show with four compositor stalls longer than the cushion. The whole array ends about 43 ms later than the live source and the programmed delays until processing is restarted. The GPU reverbs use the same pipeline and drift the same way.
- **Check (confirmed):** popOutput on underrun returns without consuming (GpuAsyncPipeline.h:157-166), while every pushed input block is still processed and written, so the out-ring stays one block fuller. getLatencyMs (:192) is constant. No trim exists; ring capacity is depth+8 blocks. Four missed blocks at 512/48k is 42.7 ms. One stall longer than the cushion can cost several blocks at once. Underruns are at least logged once per second (MainComponent.cpp ~18441).
- **Fix:** Count missed blocks and discard the same number on later pops, on all channels together and ideally with a short crossfade. A plain 'fill above depthBlocks' test can misfire because the normal fill fluctuates around the depth.

#### audio-N10: Reverb feed never catches up after a delayed wake, so its delay grows and the output cushion is used up

`spatcore/reverb/ReverbFeedThread.h:174`

- **Mechanism:** The thread handles exactly one block per dataReady flag (:169-282). If two callbacks set the flag before the thread runs, one block is read and the other stays in the shared ring for good. Each such event adds a block of delay and removes one from the engine's 16 ms output cushion. The shared ring holds only 4 blocks (8 with effects, MainComponent.cpp:17196), and once lapped getAvailableAt wraps and several blocks are skipped. The effects engine's comment (EffectsEngineCore.h:446-452) states that the reverb feed leaves the surplus in the ring; that engine drains instead.
- **Trigger:** Reverb on, 256/48k, CPU spikes delay the feed thread by more than one block three or four times during a show. After that every further spike is an audible reverb dropout ('Reverb feed underran'), and the next lap drops about 20 ms of feed.
- **Check (confirmed):** ReverbFeedThread.h:169-282 clears dataReady and processes exactly one block. Two notifies before a wake leave one block in the ring permanently. The output cushion is about 16 ms, set once (ReverbEngine.h:98-111). The shared ring is 4 blocks, 8 with effects (MainComponent.cpp:17196). SharedInputRingBuffer's own comment on getTotalWritten describes the undetected lap. The trigger is only when the thread misses a whole callback period.
- **Fix:** Loop while every input has a full block, with a backlog limit that skips to the newest data, as drainAvailable/processBatch do.

#### audio-N11: FDN Size does nothing when moved, then takes effect at the next device restart or channel change

`spatcore/reverb/ReverbFDNAlgorithm.h:291`

- **Mechanism:** The delay-line lengths use fdnSize only in prepareNode (:291). setParameters recalculates decay gains for the old lengths and never rebuilds the lines (:105-123). installAlgorithm calls prepare before setParameters (ReverbEngine.h:1080-1085), so a newly installed FDN is always built at the default 1.0, even from a saved project. The stored size is used only if ReverbEngine::prepareToPlay re-prepares the existing instance (:132-136). FdnHostConfig.h:17-19 notes that the runtime change is inert, but the slider, Stream Deck page, OSC address and MCP tool all present it as live.
- **Trigger:** The operator sets FDN Size to 2.0x and hears no change; saving and reloading the project makes no difference. Later a buffer-size change or adding a channel rebuilds the network, and the reverb character changes at once in the middle of the show.
- **Check (confirmed):** fdnSize sets the line lengths only in prepareNode (ReverbFDNAlgorithm.h:291); setParameters (:105-123) only recalculates gains. installAlgorithm calls prepare before setParameters (ReverbEngine.h:1080-1085), so a new instance is built at 1.0. ReverbEngine::prepareToPlay re-prepares the live instance, which by then holds the stored size. FdnHostConfig.h:17-20 and the comment at ReverbEngine.h:1002 show the inertness is known, but the UI, Stream Deck, OSC and MCP present the control as live.
- **Fix:** Calling setParameters before prepare fixes only the install path. For the GPU instance the factory prepares it before returning (createFDNAlgorithm :1006), so pass the parameters inside the factory. A runtime size change needs a fade, rebuild, fade-in request like backendChange, debounced while the slider is moving.

#### audio-N12: SOFA binaural uses an HRIR set cooked for the old block size after a buffer change (wrong filter, out-of-bounds read)

`spatcore/binaural/SofaHrtfRenderer.h:51`

- **Mechanism:** prepare() changes blockSize, fftSize and spectrumFloats but keeps activeSet. Only an incoming set is checked for a matching block size (:175-176). processSource then convolves with the old set (:212-216), and convolveTo walks spectrumFloats of the new size (:379) from a pointer strided for the old one (HrirSet.h:76-81). With a larger block it reads into neighbouring directions, and past the end of the spectra vector for the last azimuth/elevation cells. The new set arrives only after the background reload that prepareToPlay triggers (MainComponent.cpp:17593, :20996-21015). If that load fails, the old set stays.
- **Trigger:** Binaural monitor in SOFA mode, device buffer changed from 256 to 1024. Until the file has been reloaded and re-cooked (often a second or more), the headphones get a garbled filter, and a source at the top elevation near azimuth 355 degrees reads beyond the allocation.
- **Check (confirmed):** SofaHrtfRenderer::prepare (:51 onwards) changes blockSize and spectrumFloats but leaves activeSet. BinauralEngine.h:136 keeps using SOFA because hasActiveSet() is true. The block-size check exists only for incoming sets (:175-176). convolveTo (~:379) reads this->spectrumFloats floats from a pointer strided by the old set (HrirSet.h:76-81). For 256 to 1024 each cell reads 4096 floats from 1024-float slots, up to 3072 past the end for the last cells. Growing the block is the out-of-bounds case; shrinking only gives a wrong filter. prepare runs with the worker stopped, so dropping the set there is safe.
- **Fix:** In prepare(), drop activeSet and fadeGuard when their blockSize differs, so the engine falls back to the structural renderer until the new set arrives.

#### audio-N13: Live Source Tamer slow stage and output RMS meters read far too low after a buffer-size change

`spatcore/dsp/LiveSourceLevelDetector.h:47`

- **Mechanism:** prepare() calls rmsBuffer.resize(n, 0), which keeps the old contents when the size is unchanged, but resets rmsSumSquared to 0 (:46-49). processSample then subtracts the old squares from a sum that never contained them, leaving a permanent negative offset equal to the old window's energy; a negative sum becomes NaN and reads as -200 dB. OutputBufferAlgorithm::reprepare re-prepares the existing detectors (:291-296). OutputLevelDetector.h:40-43 has the same fault and is used by both CPU algorithms. The single-precision running sum also drifts: after an hour of loud noise and then silence my run left it negative.
- **Trigger:** Output Buffer algorithm, the slow compressor of Live Source Tamer active on a live singer, and the operator changes the buffer size at the same sample rate while there is signal. In my run with steady noise, RMS went from -6.8 dB to -30.2 dB and slow gain reduction from 0.32 to 0.98, and it did not recover. The tamer's slow stage stops protecting against feedback until processing is restarted.
- **Check (confirmed):** LiveSourceLevelDetector.h:47 and OutputLevelDetector.h:41 use resize (keeps contents at equal size) and then zero the sum. The old squares are subtracted over the next window, leaving a permanent negative offset. I ran the class: with steady noise, slow gain reduction went from 0.318 to 0.943 after a second prepare() at the same rate and did not recover over the next 20 s of audio. Reached through OutputBufferAlgorithm::reprepare (:291-296). The CPU InputBufferProcessor creates a new detector, so there only the output meters are affected. I did not re-run the float-drift part. The peak stage still works, hence medium.
- **Fix:** Use rmsBuffer.assign(n, 0.0f) in both detectors, and recompute or clamp the running sum (or keep it in double) once per window.

#### network-N6: ADM Track plugin suppresses a real move back to the last received position

`Plugin/Source/Track/TrackProcessor.cpp:372`

- **Mechanism:** sendAdmPositionsToApp returns without sending whenever the triple equals lastRxAdmV1..3. Those are written only when a message arrives (:448) and are not invalidated when the plugin sends something else. The app does not echo ADM input back to ADM targets, so nothing refreshes them.
- **Trigger:** The app pushes (0.20, 0.50, 0). The user drags the plugin to (0.60, 0.50, 0), which is sent. Undo, or automation, returns it to (0.20, 0.50, 0). That matches the stored last received triple and is dropped, so the source stays at 0.60 while the plugin shows 0.20.
- **Check (confirmed):** TrackProcessor.cpp:358-370 returns whenever the triple equals lastRxAdm. Those values are stored only in inbound3fCallback (:448-450) and nothing resets them on send. The app sets admReceiving while applying ADM input, so it does not echo the plugin's own move and nothing refreshes them. The proposed reset to NaN after an outbound send is sound.
- **Fix:** Reset lastRxAdm to NaN after every successful outbound send, or suppress only while the inbound apply is in progress.

#### network-N8: Each OSCQuery GET builds the whole tree on the message thread; a plugin connect asks for it hundreds of times

`Source/Network/OSCQueryServer.cpp:193`

- **Mechanism:** buildHTTPReply calls buildFullTree for every batch, even for a single leaf such as /wfs/input/1/attenuation?VALUE. Batching helps only when requests overlap; a client that waits for each reply gets one full build per request. A synthetic JUCE benchmark of about 9,900 nodes (64 inputs, 128 outputs, 32 reverbs) took 40 to 54 ms per build here, without the ValueTree reads. That thread also runs the GUI and the 200 Hz control tick.
- **Trigger:** A DAW session with 32 cartesian Tracks connects its Master: 480 sequential ?VALUE requests. On a large rig that is roughly 20 s of message-thread load in 40-50 ms blocks, so AutomOtion, LFOs, tracking and the GUI stutter during the show. Any host or web page that loops GET / has the same effect.
- **Check (confirmed):** OSCQueryServer.cpp:170-215: buildHTTPReply builds the full tree whenever root is null, i.e. once per batch, and sequential clients get one batch per request. HOST_INFO alone is exempt. My juce_core benchmark of 9,920 nodes took about 18-22 ms to build plus 3.5 ms to free on this machine, without the ValueTree lookups, so the claimed 40-54 ms is on the high side but the right order. 480 requests is roughly 10-20 s of chopped message-thread time on a rig that size, and proportionally less on small rigs.
- **Fix:** Resolve a leaf or subtree path directly without building the root. Cache the serialised tree until the state changes, and limit full-tree builds per second.

#### network-N10: Reverb post-EQ over OSC: the documented form takes the band number as the value and applies it to all bands

`Source/Network/OSCManager.cpp:3330`

- **Mechanism:** WFS-UI_reverb.csv documents /wfs/config/reverb/postEQgain <band> <value>, and the OSCQuery tree publishes the node as type 'if' with a band range of 0-3 (OSCQueryServer.cpp:1363). parseConfigMessage reads only message[0] as the value, and the handler writes it to every PostEQBand child. Outbound, editing one band sends the message without a band, so a mirrored WFS-DIY sets all of its bands.
- **Trigger:** Send /wfs/config/reverb/postEQgain 2 -6 to cut band 2 by 6 dB. All four bands become +2 dB. postEQshape 3 4 sets all four bands to shape 3.
- **Check (confirmed):** parseConfigMessage reads only message[0] and ignores further arguments. The handler (OSCManager.cpp ~3325-3345) writes the value to every postEQ child, with the comment 'for now apply to all bands'. The CSV (WFS-UI_reverb.csv:59-63) and the OSCQuery node document <band> <value>. Bounds soften only the frequency case: postEQfreq 2 800 is refused as below 20 Hz, while gain, shape, q and slope with small band numbers pass.
- **Fix:** Parse the band argument for the five per-band post-EQ addresses, write only that band, refuse the one-argument form, and include the band outbound. Publish the same 1-based or 0-based convention everywhere.

#### network-N11: A lost end-of-gesture message makes the next tablet pinch jump the cluster to an old formation

`Source/Network/OSCManager.cpp:4338`

- **Mechanism:** applyPendingClusterGesture stores member offsets in clusterGestureSnapshots on the first /cluster/scaleRotation message, and later messages for that cluster always use the stored offsets. The only erase is on a message with scale 0 (:4237-4242). There is no timeout and no clear on tablet disconnect, project load, snapshot recall or channel reorder. Offsets are keyed by slot, so after a reorder they are applied to other inputs.
- **Trigger:** The tablet leaves Wi-Fi mid-pinch, or the single UDP end datagram is lost. The operator later rearranges the cluster on the desktop. The next pinch on that cluster starts at scale 1, rotation 0, and at once snaps every member back to the offsets of the earlier gesture.
- **Check (confirmed):** clusterGestureSnapshots is referenced only at OSCManager.cpp:4240 (erase on scale 0), 4338-4350 (find/emplace) and its declaration, so there is no timeout or clear on disconnect, load, recall or reorder. The entries hold slot indices. After a lost end message the next gesture reuses the old offsets around the current pivot. Changing the cluster's membership also leaves stale members in the snapshot.
- **Fix:** Expire the snapshot after about a second without a gesture message, and clear all snapshots on Remote disconnect, project load, snapshot recall and structural channel edits. Key by permanent channel number.

#### network-N12: An unreachable TCP target freezes the GUI and control tick for up to 2 s

`Source/Network/OSCConnection.cpp:322`

- **Mechanism:** run() holds sendLock across connectTCPSync, which waits up to 2 s in StreamingSocket::connect. send() takes the same lock before it checks isConnected, and it is called from the rate-limiter timer on the message thread, so any message queued for that target blocks the thread until the connect ends. configure(), connect() and disconnect() also call stopThread(3000) on the message thread, which waits for a connect in progress. updateOSCManagerConfig reconnects every enabled target on each Network-tab edit.
- **Trigger:** A TCP OSC target's machine is off. The operator edits any Network field, or loads a show, and moves a source within the next two seconds. The message thread stops for up to 2 s: the GUI freezes and all source motion stops.
- **Check (confirmed):** OSCConnection.cpp run() holds sendLock around connectTCPSync (2000 ms), and send() takes sendLock before isConnected(). Every queued message reaches it from the rate limiter's timer. It is worse than claimed: connectTarget calls conn->configure(), which may start the connect thread, and then conn->connect(), whose stopThread(3000) waits for that same connect. NetworkTab also calls applyTargetConfig and then connectTarget again. So a Network edit with an unreachable TCP target can block the message thread by itself, without moving a source.
- **Fix:** Connect on a local socket without the lock and swap it in under the lock. Make send() check an atomic status before locking. Also stop connecting twice (configure + connect, and applyTargetConfig + connectTarget), and never join the connect thread on the message thread.

#### network-N13: A dropped or initially absent TCP target never reconnects

`Source/Network/OSCConnection.cpp:196`

- **Mechanism:** On a failed send the status is set to Disconnected 'to allow reconnection', but nothing reconnects. OSCManager::timerCallback only copies the status to the UI, and connectTarget is called only from NetworkTab::updateOSCManagerConfig and applyTargetConfig. A first connect that fails leaves the target in Error for good.
- **Trigger:** The console or media server on a TCP target reboots during a break, or is started after WFS-DIY. All later output to it is discarded until someone edits a Network field or toggles Tx.
- **Check (confirmed):** OSCConnection.cpp:196-198 and 235-237 set Disconnected only. OSCManager::timerCallback (:1520-1532) copies the status for non-Remote protocols and never reconnects. connectTarget is called only from applyTargetConfig and NetworkTab.h:3399. A Network edit or a load reconnects it, which is the workaround.
- **Fix:** Retry with backoff, but only after N12 is fixed; otherwise each retry would stall the message thread for up to 2 s.

#### network-N14: With two QLab targets, exported cues land outside their group

`Source/Network/OSCManager.cpp:6623`

- **Mechanism:** sendToQLab sends every message to all QLab targets but keeps one replyUID and does not look at which machine answered. The first reply wins, and the later reply from the other machine overwrites replyUID. /move/{cueUID} <pos> {groupUID} is then sent to both machines with IDs that exist on only one of them, and the group ID and cue ID can come from different machines. Nothing prevents two exports running at once either; the second cannot bind port 53001 and aborts after creating an empty group.
- **Trigger:** Main and backup QLab Macs are both configured as targets, and the operator stores a snapshot with QLab on. The backup gets the group and all the cues, but none are moved into it. If the group reply came from one Mac and a cue reply from the other, that cue is not moved on either.
- **Check (confirmed):** OSCManager.cpp ~6600-6760: sendMsg loops over all targets, there is a single replyUID, and the callback ignores senderIP (parameter commented out). /move is then sent to all targets with one machine's IDs. The thread is detached with no guard against a second export, and a failed bind on 53001 leads to a uniqueID timeout and abort after the group messages have been sent.
- **Fix:** Run the whole sequence per target, accept replies only from that target's IP, and queue exports so that one runs at a time.

#### network-N15: MQTT tags are bound to list position, so reordering channels sends an actor's tracking to another input

`Source/Network/TrackingMQTTReceiver.cpp:580`

- **Mechanism:** findSlotForTagId returns the index in the tag table, and routePositionToInput uses it directly as the input slot. The table is saved as a plain comma list (trackingMqttTagIds) and is not touched when inputs are dragged, inserted or deleted; its only writers are the tag dialog and the loader. PSN, RTTrP and OSC tracking use inputTrackingID, which moves with the channel. The table also has 32 entries while the app supports 64 inputs, so inputs 33-64 cannot be tracked over MQTT.
- **Trigger:** Tags are assigned to inputs 1-8 and tracking works. The operator drags input 6 up to position 2. The tags of positions 2 to 6 now drive the wrong inputs, so voices follow the wrong performers.
- **Check (confirmed):** TrackingMQTTReceiver.cpp:580-592 returns the table index and routePositionToInput uses it as the slot. MAX_TAG_SLOTS = 32 (TrackingMQTTReceiver.h:193). The only writer of trackingMqttTagIds outside the defaults is NetworkTab.h:4450, and no reorder, insert or delete code touches it. The operator can re-enter the tags as a workaround.
- **Fix:** Key the table by permanent channel number, migrate stored lists on load, and size it to maxInputChannels.

#### network-N16: Selecting a channel on the tablet sleeps the message thread

`Source/Network/OSCManager.cpp:4701`

- **Mechanism:** sendRemoteChannelDump runs in the ChannelSelect callAsync on the message thread and calls sendMessagesAsBundles directly. That function sleeps 5 ms after every bundle, and its comment says all callers are background threads. A channel dump is about 95 messages, so three or more bundles per connected tablet. /remoteInput/inputNumber is accepted from any sender, and each distinct channel number is a separate queue entry.
- **Trigger:** With one tablet connected, every channel tap stalls the GUI and the 200 Hz control tick for about 15-20 ms, once per connected tablet. One host sending inputNumber 1 to 64 repeatedly keeps the message thread blocked most of the time.
- **Check (confirmed):** ChannelSelect's callAsync (OSCManager.cpp:3419-3434) calls sendRemoteChannelDump, which calls sendMessagesAsBundles directly (:4701). That sleeps 5 ms after each bundle sent, and its comment wrongly says all callers are background threads. About 95 messages at a 1200-byte limit is 3-4 bundles, so 15-20 ms per connected tablet (non-connected targets return early). /remoteInput/ is coalesced by channel and the sender IP is not checked.
- **Fix:** Collect on the message thread and send on the background path used by resendChannelsToRemote. Coalesce repeated selections so that only the newest is dumped.

#### network-N17: Changing a plugin Track's Input ID while connected makes blocking HTTP requests on the calling thread

`Plugin/Source/Master/MasterProcessor.cpp:372`

- **Mechanism:** parameterChanged('inputId') calls trackRegister, which runs the Master's lifecycle callback and subscribeInput on the same thread. When the client is Ready, that performs up to 15 fetchCurrentValue GETs in a row, each with a 2 s connect timeout and a 3 s read limit. inputId is an ordinary automatable parameter, so the calling thread can be the audio thread. prepareToPlay of a Track added after connecting takes the same path.
- **Trigger:** A Master is connected and the operator changes a Track's Input ID or adds a Track. The DAW GUI freezes for 15 round trips, each needing a full tree build in the app. If the app's message thread is stalled at that moment, each GET runs to its 3 s limit and the DAW hangs for about 45 s.
- **Check (confirmed):** TrackProcessor::parameterChanged('inputId') calls trackRegister. Bridge.cpp wfs_bridge_track_register calls onLifecycle synchronously, which leads to subscribeInput, and when the state is Ready that runs fetchCurrentValue for 12+3 paths (MasterProcessor.cpp:350-378). inputId is a plain AudioParameterInt, automatable by default. prepareToPlay takes the same path.
- **Fix:** Post the fetches to the Master's worker thread, and mark inputId as non-automatable.

#### network-N18: Reverb pre-EQ changes to several bands collapse to one message on send

`spatcore/control/osc/OSCRateLimiter.cpp:240`

- **Mechanism:** buildCoalescingKey uses the address plus the first int argument only. buildReverbBandMessage sends <channel> <band> <value>, so all four bands of one reverb channel share a key and only the last survives a 20 ms window. The band argument was added so the bands could be told apart, but the limiter discards them before sending.
- **Trigger:** A project or preset load, or an EQ flatten, writes the four pre-EQ gains of reverb 1 in one call. A mirrored backup or OSC client receives only band 4, so its reverb EQ differs from the main machine.
- **Check (confirmed):** OSCRateLimiter.cpp:240-254 keys on address + the first int only. buildReverbBandMessage puts the channel first and the band second, so several bands changed inside one 10-20 ms window collapse to the last. Single-band drags are fine. The inbound ingest queue has the same first-int key for /wfs/reverb/, so a receiver would also lose bands that arrive in one tick.
- **Fix:** Add leading int arguments to the key when the message has three or more arguments, and give the EQ addresses the same treatment in OSCIngestQueue on the receiving side.

#### network-N19: Sampler set number is sent zero-based but received one-based

`Source/Network/OSCMessageBuilder.cpp:146`

- **Mechanism:** /wfs/input/samplerSet counts sets from 1 inbound (the handler subtracts 1), and QLabCueBuilder adds 1 when it writes a cue. valueTreePropertyChanged sends the stored zero-based value through buildInputMessage with no conversion. The OSCQuery VALUE and LISTEN push also publish the zero-based value, with range 0-16.
- **Trigger:** A backup WFS-DIY follows the main one as an OSC target. The operator selects set 3 on the main machine (stored as 2). The backup receives samplerSet 1 2 and selects set 2, so it plays the wrong samples. Selecting set 1 sends 0, which the backup ignores.
- **Check (confirmed):** Inbound, OSCManager.cpp:2988-2998 requires >=1 and stores set-1. Outbound, valueTreePropertyChanged sends the stored value through buildInputMessage with the /wfs/input/samplerSet mapping (OSCMessageBuilder.cpp:146) and no +1. OSCQueryServer.cpp:838 publishes {0,16} and the raw value. The Go.dot and QLab cue builders do use 1-based numbers.
- **Fix:** Add 1 when sending inputSamplerActiveSet over OSC and OSCQuery, and publish the range as 1-16.

#### network-N20: Plugin cylindrical and spherical azimuth is mirrored against the app's

`Plugin/Source/Track/TrackProcessor.cpp:274`

- **Mechanism:** The Track plugin uses theta = atan2(x, -y), 0 degrees toward the audience, and says this matches the app's CLAUDE.md. The app uses atan2(x, y), 0 degrees upstage (Source/Helpers/CoordinateConverter.h cartesianToCylindrical). The September re-audit (F12) found the document wrong and corrected it, but the plugin kept the old convention. Positions travel as Cartesian, so the source position stays consistent while the angle numbers do not: plugin theta = 180 - app theta.
- **Trigger:** The operator reads theta 0 (upstage) on the Inputs tab and types 0 in the DAW track. The source goes to the audience side instead of upstage.
- **Check (confirmed):** The plugin uses atan2(x,-y) with 0 = audience (TrackProcessor.cpp:234-286). The app's CoordinateConverter.h:98-104,150 uses atan2(x,y) with 0 = +Y upstage. Only the displayed or typed angle differs, because Cartesian goes on the wire. The angle relation is app = 180 - plugin (wrapped).
- **Fix:** Use the app's convention in displayToCartesian and cartesianToDisplay, with a state version so saved sessions and automation can be converted or flagged.

#### network-N21: Editing the Custom profile map or switching profile races automation threads in the plugin

`Plugin/Source/Master/MasterEditor.cpp:414`

- **Mechanism:** TargetProfileRegistry has no lock. The editor assigns the juce::String activeId (:414) and inserts or erases in the std::map paramAddressMap (:92-109), and setStateInformation replaces the maps. TargetProfileTranslator reads both in translate1f and emitNonPosition on whichever thread the host calls parameterChanged, which during automation playback is usually the audio thread. The translator's stateLock covers only its position cache.
- **Trigger:** The transport is running with automated Tracks and the user edits an address row of the Custom profile or changes the profile combo. The audio thread walks the map or copies the string while it is being changed, which can crash the DAW.
- **Check (confirmed):** The registry has no lock: MasterEditor.cpp:414 assigns activeId and commitRow/renameRow (:85-108) insert and erase in paramAddressMap on the GUI thread. TargetProfile.cpp:335, 411 and 474 take a reference from registry.active() and read it on the caller's thread, while stateLock guards only the position cache. It is a real data race; whether automation arrives on the audio thread depends on the host. Triggered only by editing the profile during playback.
- **Fix:** Publish an immutable copy of the active profile through a shared_ptr swapped under a short lock, and have the translator take a reference per event.

#### mcp-N1: Some successful tools leave an empty 'undoable' record that blocks AI undo from then on

`Source/Network/MCP/tools/ChannelLifecycleTools.h:755`

- **Mechanism:** ChangeRecord.undoable defaults to true, and the dispatcher pushes a record for every successful modifiesState tool. Three kinds of success leave beforeState and subWrites empty without clearing undoable: input_sampler_create_set and input_sampler_delete_set (describeSamplerSetCreate / describeSamplerSetDelete); system_i_o_set_input_channels / _stereo_ when the count is unchanged (setCounts returns ok with changed:false and never touches the record); and reverb_auto_layout answering clarification_needed (ReverbAutoLayoutTool.h:1190). On undo, writePayloadHere returns 'Record's payload (before/after state) is not an object' (MCPUndoEngine.cpp:758), and undoLast pushes the record back on top. Every later undo hits the same record. The push also clears the redo history.
- **Trigger:** An AI moves input 3, then calls input_sampler_create_set on input 3. mcp_undo_last_ai_change and the operator's Ctrl+Alt+Z now always fail with internal_error, and the earlier move cannot be reached except by record_index. Targeted undo of an earlier sampler edit on that input also fails, because the create record shares the {3,'Sampler'} group and joins the chain.
- **Check (confirmed):** ChannelLifecycleTools.h describeSamplerSetCreate/Delete fill only the description and group. setCounts returns early without touching the record (:423-431), and ReverbAutoLayoutTool.h:1187-1190 returns ok for clarification. undoable defaults to true (MCPChangeRecords.h:105), and the dispatcher pushes every successful record and clears redo. writePayloadHere returns 'not an object' and undoLast pushes the record back, so every later undoLast fails. MCPHistoryWindow's operator undo uses the same undoLast. record_index undo of other groups still works.
- **Fix:** Set record->undoable = false in the two sampler-set tools. In the dispatcher, do not file a record that has no operatorDescription, or treat a record with no payload and no sub-writes as not undoable. Let the no-change and clarification results produce no record.

#### mcp-N2: output_apply_array_geometry: omitting orientation gives -1 degree instead of perpendicular

`Source/Network/MCP/tools/ArrayWizardTools.h:97`

- **Mechanism:** The tool description says 'orientation (omit for perpendicular)' and passes -1.0f as the default. calculateStraightFromEndpoints treats only values below -180 as automatic (ArrayGeometryCalculator.cpp, 'if (orientation < -180.0f)'); its header comment still says -1. So the omitted case writes -1 degree to every speaker.
- **Trigger:** An AI lays out a side wall with method=straight_endpoints from (-6,0) to (-6,10) and omits orientation as documented. All speakers are stored facing the audience direction (-1 degree) instead of across the room. The calculation then applies the wrong angular attenuation, and the reply reports orientation -1 as success.
- **Check (confirmed):** ArrayWizardTools.h:97 passes -1.0f, while ArrayGeometryCalculator.cpp:93 computes the perpendicular only for orientation < -180. The header comment at .h:57 says -1. So omitted means -1 degree is stored and reported.
- **Fix:** Using -999 is not enough for count=1: calculateStraightFromEndpoints returns the raw orientation for a single speaker, which the tool would clamp to -180. Move the automatic calculation above the numSpeakers==1 branch, or handle that case. Validate a given orientation to -180..180 and correct the header comment.

#### mcp-N3: wfs_set_parameter and the batch tool select the wrong sampler set (off by one)

`Source/Network/MCP/tools/SetParameterTool.h:345`

- **Mechanism:** inputSamplerActiveSet is stored 0-based and advertised 1..16. The generated tool subtracts one (MCPGeneratedToolLoader.cpp, the inputSamplerActiveSet block), but it is not listed in tools/list. The two listed writers, wfs_set_parameter and wfs_set_parameter_batch, validate against 1..16 and store the number as given. No bounds entry catches it: OSCParameterBounds.cpp:289 leaves it out on purpose. wfs_get_parameter also returns the raw 0-based value.
- **Trigger:** The operator asks for sampler set 1 on input 4. The AI calls wfs_set_parameter {variable:inputSamplerActiveSet, channel_id:4, value:1}. The app switches to set 2, or to a set that does not exist if there is only one, and the reply says after:1. Set 1 cannot be selected this way because 0 is refused as out of range.
- **Check (confirmed):** The generated tool subtracts 1 (MCPGeneratedToolLoader.cpp, inputSamplerActiveSet block). SetParameterTool.h and SetParameterBatchTool.h contain no such handling and validate against the registry's 1..16 range before setParameter, so value 1 stores 1 (set 2) and 0 is refused. OSCParameterBounds.cpp:289-291 leaves it out on purpose. The get tools return the raw value.
- **Fix:** Move the 1-based to 0-based conversion into one shared function used by the generated tool, wfs_set_parameter, the batch tool and wfs_get_parameter(s), and check the set exists.

#### mcp-N4: The cluster input order is written as raw slot numbers although clients know only input numbers

`Source/Network/MCP/generated_tools.json:1`

- **Mechanism:** cluster_assigned_inputs_set_input_order, and wfs_set_parameter or the batch tool on clusterInputOrder, store the string unchanged. In memory that CSV holds 0-based SLOT indices (WFSValueTreeState.cpp:3903 comment; findFirstOrderedClusterMember at :7789 reads tokens as slots). OSC output converts slots to channel numbers (OSCManager.cpp clusterOrderAsChannelNumbers); no MCP code converts in either direction, and the tool's description gives no format.
- **Trigger:** Inputs 1-4 are in cluster 2. The AI sends value '3,1,2,4' meaning input 3 leads. The tree reads slots 3,1,2,4, so input 4 becomes the first member. That changes the pivot for cluster rotation and scale in First Input mode and the leader in Shared Position mode. After a reorder the mapping is arbitrary.
- **Check (confirmed):** generated_tools.json cluster_assigned_inputs_set_input_order writes a free string whose description is only 'Assigned Inputs List.'. In memory the CSV is 0-based slots (WFSValueTreeState.cpp:3903, findFirstOrderedClusterMember). Only OSCManager's clusterOrderAsChannelNumbers converts, and only outbound. No clusterInputOrder handling exists in the set, batch or get MCP tools. A wrong order can be put right in the GUI.
- **Fix:** Replace the generated tool with a hand-written one that takes an array of permanent input numbers, checks each is a live member, and converts to slots. Refuse clusterInputOrder in wfs_set_parameter and the batch tool, and convert it on read.

#### mcp-N6: channels_shift can move part of the rig, then report an error with no record, and does not enforce its range

`Source/Network/MCP/tools/StageTools.h:148`

- **Mechanism:** The kinds list is validated inside the loop that applies it, so valid entries before a bad one are already shifted when the tool returns invalid_args. The dispatcher files a record only on success, so nothing appears in the history. The advertised -100..100 limit is never checked, and shiftAll*Positions use setProperty directly (WFSValueTreeState.cpp:5091-5143), bypassing the store gate that keeps positions within bounds. A repeated kind is applied twice. stage_scale_inputs bypasses the gate the same way.
- **Trigger:** The AI sends kinds:['inputs','speakers'], dx:2. Every input moves 2 m, the reply says unknown kind 'speakers', and the AI retries with ['inputs','outputs']. The inputs have now moved 4 m and the speakers 2 m. The history shows one shift, and none of it can be undone over MCP.
- **Check (confirmed):** StageTools.h:148-156 validates each kind inside the loop that applies it and returns invalid_args after earlier kinds have shifted. The dispatcher pushes a record only on success. dx/dy/dz are checked only for finiteness, although +/-100 is advertised. shiftAll*Positions (WFSValueTreeState.cpp:5091-5143) use setProperty directly, bypassing the write interceptor. The partial shift is in the GUI tab's undo history, so an operator can revert it there.
- **Fix:** Validate and de-duplicate all kinds before the first write, enforce the +/-100 m range, and clamp the results to the position bounds, for example by writing through the store gate.

#### mcp-N7: EQ writes with a missing or bad band, or a dead output, are accepted, and `band` on another parameter writes a junk property

`Source/Network/MCP/tools/SetParameterTool.h:310`

- **Mechanism:** The writability check is skipped whenever `band` is present, whatever the variable is. (1) band 9, or an output id past the live count, resolves to an invalid node: the write is dropped and the reply is ok with null values. The generated output_eq_* and reverb EQ tools do the same (MCPGeneratedToolLoader.cpp:391 checks only band < 1, and :614 exempts EQ). (2) An EQ variable with no band resolves to the FIRST band, so band 1 changes with no warning. (3) A non-EQ variable sent with a band goes to setOutputEQBandParameterWithArrayPropagation, which writes that property onto an output's EQ band node and reports the value as landed.
- **Trigger:** wfs_set_parameter {variable:'outputAttenuation', channel_id:3, band:1, value:-10} answers before:null, after:-10, but output 3 does not get quieter. The project file gains an outputAttenuation attribute on an EQ band. Likewise {variable:'eqGain', channel_id:3, value:-6} without a band changes band 1.
- **Check (confirmed):** SetParameterTool.h: any `band` sets isEqBand, which skips canWriteParameter. A non-EQ variable falls to EqFamily::Output and setOutputEQBandParameterWithArrayPropagation writes that property onto the Band node (WFSValueTreeState.cpp:1434-1439); before and after are read from the same node, so it reports success. An invalid band node drops the write and returns nulls. Without a band, getTreeForParameter resolves eqGain to band 1. In the generated tools, resolveChannelSlot does not check that outputs or reverbs are live and only band<1 is refused; EQ is exempt from the writability check.
- **Fix:** Accept `band` only for eq_band-scope variables and require it there. Check it against 1-6 (or the post-EQ band count) and check the channel is live. Refuse when the band node is invalid, in wfs_set_parameter, the batch tool and the generated path.

#### mcp-N8: Undoing an effect preset or mode change does not restore the sound that was there

`Source/Network/MCP/MCPEffectWrites.h:87`

- **Mechanism:** MCP effect writes go through applyExternalEffectEdit and prepareEffectSectionWrite, which change other values as well: a reverb type writes 15 preset values, an edit to a preset-owned value flips the type to Custom, a tap-time edit in Pattern mode seeds all taps and switches to Manual, and Chorus/Flanger resets the centre delay. The record holds only the one named property. Undo replays that property through the same route. For type Custom there is no preset row, so expandEffectReverbPreset writes only the type and leaves the other preset's 15 values in place.
- **Trigger:** An effect has a hand-tuned Custom reverb. The AI sets effectReverbType to Plate, the operator dislikes it, and undo reports 'Undid'. The type shows Custom again but the room, decay and EQ are still the Plate's, and the hand-tuned settings are lost. knowledge_effects.md tells clients these writes are undoable.
- **Check (confirmed):** writeChannelValue calls applyExternalEffectEdit. For effectReverbType, expandEffectReverbPreset writes 15 values and then the type. For Custom, findReverbPreset gives no row, so only the type is written (WFSValueTreeState.cpp:2347-2377). The record holds one property and undo takes the same route (MCPUndoEngine applyOne). Pattern-to-Manual seeding and the Chorus/Flanger delay reset are also not recorded. knowledge_effects.md:95 promises undo. The Effects tab's own undo still holds the individual writes.
- **Fix:** Snapshot the module node's properties (and taps) before the write and record one sub-write per property that changed, as MCPOutputWrites does for arrays. Replay those with raw store writes rather than the external-edit route.

#### mcp-N9: session_save and input_set_effect_send_level need a confirm token their schema does not allow

`Source/Network/MCP/tools/SessionTools.h:190`

- **Mechanism:** Both tools are tier 2, so the first call returns a token to send back as `confirm`. Their schemas declare additionalProperties:false without a `confirm` property: session_save uses buildInputSchema(), which has no properties, and input_set_effect_send_level uses buildSetLevelSchema() (EffectSendTools.h). Every other tier-2 tool checked declares it, and comments in InputTools.h and ToolArgs.h say it must be declared for this reason.
- **Trigger:** A client that validates or constrains arguments against the schema calls session_save, gets the token, and cannot send it back. The save never happens unless the operator opens an auto-confirm window. The same applies to 'send input 3 into effect 2 at -6 dB'.
- **Check (confirmed):** session_save uses buildInputSchema() (SessionTools.h:109-117: empty properties, additionalProperties:false) at tier 2. buildSetLevelSchema (EffectSendTools.h) has no confirm, also at tier 2. I checked every hand-written tier 2/3 tool: these two are the only ones without it. The server does not enforce the schema, so lenient clients can still send confirm; strict clients are blocked unless auto-confirm is open.
- **Fix:** Add Args::confirmArg() to both schemas, and a registration-time check that every tool with tier >= 2 declares `confirm`.

#### mcp-N10: Targeted undo of one change can wipe a later AI change that stays listed as active

`Source/Network/MCP/tools/EffectSendTools.h:122`

- **Mechanism:** previewUndo chains records by (channelId, group), but some records cover state wider than their group. An input's effect send stores the whole send row of the EFFECT while the group is the INPUT number, so two inputs sending into one effect look independent. An Apply-to-Array write stores sub-writes for every array member while the group names only the edited output. Undoing the older record writes the old row or old member values over the newer change. The staleness check does not catch it, because the last writer was MCP.
- **Trigger:** The AI switches on the send from input 1 into effect 2, then from input 3 into effect 2. The operator clicks the x on the first entry in the undo toast. The whole row is restored, so input 3's send also goes off, while its entry still shows as applied.
- **Check (confirmed):** EffectSendTools.h fillRecord files the group as {inputId,'Effect Sends'} but stores the effect's whole row. groupsIntersect compares only (channelId, group), so undoByIndex on the older record does not chain the newer one and rewrites the old row. Array writes put sub-writes for all members under the edited output's group only. checkStalenessOrEmpty ignores MCP as last writer. MCPUndoOverlay.cpp:296 uses undoByIndex.
- **Fix:** File the group under the object that owns the row (the effect), and add one affected group per output moved by array propagation. Alternatively compute chain membership from the sub-writes' targets.

#### mcp-N11: Undoing an output EQ change on an array overwrites the other speakers' own EQ values

`Source/Network/MCP/MCPGeneratedToolLoader.cpp:641`

- **Mechanism:** Array-linked output parameters got per-output sub-writes on 2026-11-24 (MCPOutputWrites.h), but EQ bands did not. An EQ write still propagates through setOutputEQBandParameterWithArrayPropagation and records only the named output. Undo calls the same propagating function, so in Absolute mode the old value of the named output is copied to every member. The EQ tools also have no this_output_only argument.
- **Trigger:** Outputs 1-8 are an array in Absolute mode whose band 3 gains were trimmed individually. The AI sets output 1 band 3 to -3 dB and all eight become -3. Undo sets all eight to output 1's old value, so the seven individual trims are lost, yet the undo reports success.
- **Check (confirmed):** The generated EQ path and SetParameterTool call setOutputEQBandParameterWithArrayPropagation and record a single before/after. Undo calls the same function with its default propagation, so with both sides in Absolute mode the old value is copied to every member (WFSValueTreeState.cpp:1495-1498). In Relative mode undo restores by delta except where a member was clamped. No bypass argument is offered for EQ. The same applies to wfs_set_parameter and the batch tool.
- **Fix:** Snapshot band values for all outputs and file one sub-write per output that changed, with bandIndex. Replay those without propagation, and offer this_output_only on EQ writes.

#### state-N5: Loading a show keeps the previous show's extra network targets, and they stay connected

`Source/Parameters/WFSFileManager.cpp:4017`

- **Mechanism:** applyNetworkSection only merges the file's <Network> onto the live one. NetworkTarget children are matched by id, and live targets whose id is not in the file are never removed. NetworkTab::refreshFromValueTree then shows them as active rows and updateOSCManagerConfig (NetworkTab.h:3336-3395) connects them and adds their IPs to the receive allow-list.
- **Trigger:** Show A has targets 1-4 (QLab, tablet, ADM renderer, a second desk). In the same session the operator opens show B, which has only target 1. Targets 2-4 from A remain, enabled, and receive B's OSC traffic. Saving B writes them into its network.xml. Reload Network Config likewise does not remove a target added by mistake.
- **Check (confirmed):** applyNetworkSection only merges the loaded Network onto the live one; NetworkTarget children match by id and none is removed. loadTargetsFromValueTree resets all rows and then re-activates every live NetworkTarget. refreshFromValueTree (NetworkTab.h:1961) calls updateOSCManagerConfig, which connects tx-enabled targets and adds rx-enabled IPs to the allow-list. Trigger: opening another show, or reloading the network config, in the same session. A fresh launch is not affected. The allow-list matters only when IP filtering is on.
- **Fix:** In applyNetworkSection, remove live NetworkTarget children whose id is absent from the loaded <Network> before merging.

#### state-N6: The 'Reload Complete Config Backup' button never works

`Source/gui/SystemConfigTab.h:4590`

- **Mechanism:** reloadCompleteConfigBackup first checks fileManager.getBackups("complete") and returns with 'no backup files found' when it is empty. Backups are named after the section file: system_, network_, inputs_, outputs_, reverbs_, effects_ (XmlPersistence.cpp:135, WFSFileManager.cpp:443-446). Nothing in the source creates a file starting with complete_, so the list is always empty and loadCompleteConfigBackup is never reached.
- **Trigger:** An operator saves over a good show by mistake and long-presses Reload Complete Backup. The app says there are no backups, although backups/ holds a full set. The workaround is the per-tab backup buttons.
- **Check (confirmed):** SystemConfigTab.h:4590 checks getBackups("complete"), which lists backups/complete_*.*. Backups are named after the source file (XmlPersistence.cpp backUpFile), and only the six section files are backed up there. No code creates complete_*. This is the only caller of loadCompleteConfigBackup, so the button always reports no backups. The per-tab backup buttons work.
- **Fix:** Do not enable the button by testing "system" alone. That would make the by-index pairing of state-O3 reachable. Fix both together, grouping backups by save.

#### state-N7: Recalling a snapshot can overwrite a stored position with a departing Shared-cluster member's position

`Source/Parameters/WFSValueTreeState.cpp:5632`

- **Mechanism:** Recall applies channels one by one. Each change of inputCluster fires handlePostWrite, then enforceSharedClusterInvariant(newCluster) (WFSValueTreeState.cpp:5624-5632), which copies the first-ordered live member's position to all members (:7875-7917). In mid-recall that reference can be a channel whose own entry, which takes it out of the cluster, has not been applied yet. Position is applied before cluster in the scope table, so the snapshot's positions already written are overwritten. The final enforceAllSharedClusterInvariants only spreads the wrong value further.
- **Trigger:** Cluster 1 is in Shared Position mode and its order was dragged so that input 5 is first. Inputs 1 and 5 are members at R. A snapshot stores inputs 1 and 2 in cluster 1 at P and input 5 unclustered. On recall, input 1 gets P, then input 2 joins the cluster, and the invariant copies input 5's live R onto inputs 1 and 2; input 5 then leaves. Inputs 1 and 2 play at R, not P.
- **Check (confirmed):** The recall writes with raw setProperty per channel, and 'position' precedes 'cluster' in inputScopeTable (WFSFileManager.cpp:1598-1602). A changed inputCluster fires handlePostWrite, then enforceSharedClusterInvariant, which copies the first-ordered live member to all members (WFSValueTreeState.cpp:7875-7917). In the scenario, input 5 is still a live member and first in order when input 2 joins, so inputs 1 and 2 take its live position. The final enforceAll at :2269 then spreads that value. Nothing suppresses the hook during a recall. It needs Shared Position mode, a custom order, a snapshot that changes membership, and the departing reference being applied after the joiner. Confirmed by code trace, not by running the app.
- **Fix:** Suppress the per-write cluster invariants during a recall or load (a scoped flag) and run them once at the end.

#### state-N8: Recalling a snapshot can switch off tracking on the channel the snapshot stores as tracked

`Source/Parameters/WFSValueTreeState.cpp:7789`

- **Mechanism:** handlePostWrite runs enforceClusterTrackingConstraint on every inputCluster write (WFSValueTreeState.cpp:5621). In recall order, the 'cluster' item is applied before the 'tracking' item (WFSFileManager.cpp inputScopeTable). A channel that joins a cluster is therefore checked with its old live tracking state, and the function clears inputTrackingActive on the other members, which were already recalled (:7781-7791). Nothing re-applies the cleared value.
- **Trigger:** Global tracking is on. Live: input 2 is unclustered and tracked. The snapshot has input 1 in cluster 1 and tracked, and input 2 in cluster 1 and not tracked. Input 1 is applied; input 2's cluster is set to 1 while it is still flagged tracked, so input 1's tracking is turned off; then input 2's tracking is set to 0. After the cue nobody in cluster 1 follows the tracker.
- **Check (confirmed):** inputScopeTable applies 'cluster' (:1602) before 'tracking' (:1603). The inputCluster write triggers enforceClusterTrackingConstraint, which reads the joining channel's old live inputTrackingActive and clears the flag on the other members with setProperty(..., nullptr). Nothing re-applies it. It needs global tracking enabled with a protocol selected, and a joining channel that is tracked live but stored as untracked and is applied after the tracked member. A second recall restores tracking, because by then the cluster no longer changes.
- **Fix:** Deferring the constraint to the end is the sound option. Writing inputTrackingActive before inputCluster only when the stored value is 0 also works, but needs a special case outside the scope table.

#### state-N9: Recalling a snapshot stored with fewer outputs unmutes the added outputs

`Source/Parameters/WFSFileManager.cpp:3063`

- **Mechanism:** The input half of a recall writes inputMutes with raw setProperty, which bypasses the store interceptor that merges a short row onto the stored one (WFSValueTreeState.cpp:236-262: 'the first must not clear the top half'). The effects half deliberately goes through setEffectParameter for this reason (EffectsSnapshotScope.h isPackedRow). The calculation engine treats a missing column as not muted (WFSCalculationEngine.cpp:1825).
- **Trigger:** Snapshots were stored on a 16-output rig. Outputs grow to 24, and the operator mutes input 3 on outputs 17-24. Recalling an old snapshot replaces the 24-column row with the stored 16 columns, so input 3 becomes audible on outputs 17-24. The equivalent recall on an effect keeps the mutes.
- **Check (confirmed):** applyInputWithExtendedScope writes every Mutes parameter, inputMutes included (scope item at :1656), with raw targetSection.setProperty. That bypasses the merge in the write interceptor (WFSValueTreeState.cpp:236-262). The calculation engine treats a column beyond the row as unmuted (WFSCalculationEngine.cpp:1824-1826, 2295). The effects half routes packed rows through setEffectParameter for this reason (EffectsSnapshotScope.h:294). Trigger: a snapshot stored with fewer outputs, mutes set on the added outputs, and 'mutes' in scope. Re-storing the snapshot is the workaround.
- **Fix:** Use the public writeSubTreeProperty (WFSValueTreeState.h:101) or setInputParameter for inputMutes. Check that the chosen call uses the active undo manager, so a manual recall stays undoable.

#### gui-N3: Space Mouse cluster control is dead on the Map and acts on the Map's selection on the Clusters tab

`Source/MainComponent.cpp:2152`

- **Mechanism:** getActiveCluster (2149-2175) also uses old tab numbers: 5 for Clusters and 6 for Map. ControllerManager, which does use TabIndex, calls moveClusterDelta, rotateCluster and scaleCluster on Clusters (6) and on Map (7). On the Map the function matches neither branch and returns 0, so the calls do nothing, and because a cluster reference is selected the ordinary input move is skipped too. On the Clusters tab it takes the Map branch and returns the cluster selected on the Map, or 0.
- **Trigger:** 1) Select a cluster handle on the Map and push the puck: nothing moves. 2) Show cluster 2 on the Clusters tab while cluster 5 is still selected on the Map: the puck moves, rotates and scales cluster 5, not the one on screen.
- **Check (confirmed):** getActiveCluster (MainComponent.cpp:2149-2175) compares with 5 and 6. ControllerManager routes with TabIndex::Clusters=6 and Map=7. On the Map getSelectedClusterRef returns > 0, so the cluster branch is taken, but getActiveCluster returns 0 and moveClusterDelta, rotateCluster and scaleCluster all do nothing. On the Clusters tab it uses the Map's selection, or 0. On the Clusters tab the gui-N1 joystick path is not active, since that goes to tab 5.
- **Fix:** Use TabIndex::Clusters and TabIndex::Map. Land it together with gui-N1's display-only thumb so the two do not combine into a double move.

#### gui-N4: Stream Deck: Map to Inputs (Ch N) opens the Inputs tab on the previous channel

`Source/MainComponent.cpp:1883`

- **Mechanism:** onRequestItemSelect switches on the tab index with case 4 for InputsTab. MapTabPages.h:117-121 sends TabIndex::Inputs, which is 5, with the selected input, so the call falls to default and no channel is selected. The button's own label names the channel it should open.
- **Trigger:** Select input 14 on the Map and press the deck button labelled 'Inputs (Ch 14)'. The Inputs tab and the deck open on whatever channel was last shown, say 3, and the next dial turn edits channel 3.
- **Check (confirmed):** MainComponent.cpp:1881-1883 handles inputs under case 4. MapTabPages.h:117-121 sends TabIndex::Inputs (5) with the selected slot, and StreamDeckManager forwards it to onRequestItemSelect, so it falls to default. The tab changes but the channel does not. Cases 2 and 3 are still correct by value.
- **Fix:** Use case TabIndex::Inputs, and TabIndex names for the other cases and for the sub-tab check at line 1900.

#### gui-N5: A Lightpad unplugged or switched off mid-touch keeps moving its input

`spatcore/controllers/lightpad/LightpadManager.h:406`

- **Mechanism:** zoneTouchState entries are erased only by a touch-end (line 379), and the 50 Hz timer applies every active entry to its input. When a block disappears, BlockImplementation::markDisconnected calls disableTouchSurface, which only stops the timer that would have faked a touch-end (roli_BlockImplementation.cpp:66-75 and 809-812). topologyChanged then destroys the LightpadDevice without touching zoneTouchState. stop() does not clear it either, so the entry also survives sampler mode Off and back on.
- **Trigger:** A finger is dragging an input on a Lightpad zone and the USB lead comes out, or the block's battery dies. The zone's last deflection is applied 50 times a second from then on, so the source drifts until the same zone is touched and released or the Lightpad is turned off. After off and on, it drifts again.
- **Check (partly):** The missing cleanup is real: topologyChanged and stop() never touch zoneTouchState, and the 50 Hz timer keeps applying it. But the ROLI layer has a 500 ms timer that fakes a touch-end for a touch with no event for 500 ms (roli_BlockImplementation.cpp ~851), which runs until markDisconnected. USB loss is noticed only by a 1500 ms scan (roli_Detector.cpp:434), so the fake end (0.5-1 s after the last event) wins roughly half the time. A dead battery is noticed only after a 6 s ping timeout (roli_ConnectedDeviceGroup.cpp:294), so the touch is normally ended first and that scenario does not hold. A block unsnapped from its neighbour can be removed quickly through a topology update, which makes sticking more likely. Reconnecting the block restarts the surface timer (markReconnected) with the touch still marked active, so it should end the touch if the pad keeps its index. The stale entry does survive stop()/start(). If the channel's sampler is active it moves a transient cell offset, not the input.
- **Fix:** As proposed: on topology change and in stop(), end all entries for pads with no device and call onTouchEnd. Also handle a pad whose index changes, since zone ids are derived from padIndex.

#### gui-N6: Lightpad zones drive the wrong input after a channel is deleted, reordered, or loaded without a zone

`Source/MainComponent.cpp:15245`

- **Mechanism:** LightpadManager::zoneToInput maps a zone to a SLOT. handleChannelCountChange, the funnel for every delete, insert and Arrange reorder, never rebuilds it: assignZoneToInput is only called at startup, from the zone picker and MCP, and in handleConfigReloaded (16113 and 16193). In handleConfigReloaded only zones >= 0 are assigned, so a zone that the loaded project or recalled snapshot no longer uses keeps its old input.
- **Trigger:** Zone 1 is on the input in slot 4. The operator deletes the channel in slot 2 or drags a row in Arrange. The pad now moves and triggers the input that slid into slot 4. Likewise, opening a project in which no input has a zone leaves the pads moving inputs of the new show.
- **Check (confirmed):** zoneToInput stores slots (LightpadManager.h:117). handleChannelCountChange (MainComponent.cpp:15245) has no Lightpad call, and grep shows assignZoneToInput only at :1149, :2312, :2351, :16113 and :16193. Both handleConfigReloaded loops skip zones < 0 and never clear, so stale entries persist. buildZoneToInputMap() already exists (:14458) but is used only for the remote pads. The remote pad configuration is likewise not resent from handleChannelCountChange.
- **Fix:** Add a LightpadManager method that replaces the whole map, feed it buildZoneToInputMap(), and call it from both handleChannelCountChange and handleConfigReloaded.

#### gui-N7: An AI snapshot store, update or delete changes the operator's selected snapshot, even during a held button

`Source/gui/snapshots/SnapshotSession.h:724`

- **Mechanism:** updateForMcp and removeForMcp set selected = name and then run the row's own update() or remove(); storeForMcp does the same through storeNamed. The operator's selection is not restored. Unlike selectFromExternalRecall, they do not call cancelHeldSnapshotPresses(), and they bypass select(), which keeps an open Scope window on the right snapshot. The row's long-press buttons act on `selected` at release (SnapshotRow.h).
- **Trigger:** The operator has 'Scene 5' selected and is holding Delete or Update while the AI runs snapshot_update on 'Scene 2'. On release, Scene 2 is deleted or overwritten. Without a held button, the next Reload press recalls Scene 2 instead of Scene 5.
- **Check (confirmed):** SnapshotSession.h:724-740 sets selected = name in updateForMcp and removeForMcp and does not restore it; storeNamed also sets it. selectFromExternalRecall (~:171) shows the intended pattern of cancelling held presses, which the MCP paths skip. LongPressButton fires on mouseUp, and the row calls session.update()/remove(), which read `selected` then. After removeForMcp the selection is cleared, so a held Delete then does nothing; the wrong-target case arises after update or store. The selector does visibly change, so the held-button case is a narrow coincidence and the more likely harm is a Reload of the wrong snapshot.
- **Fix:** Give update() and remove() a name parameter so the MCP path never touches `selected`. Clear the selection only if the deleted snapshot was the selected one, and cancel held presses whenever `selected` changes from outside.

#### gui-N8: cluster_transform (MCP) pivots on the reference mode of the cluster shown on screen, not of the cluster it transforms

`Source/gui/ClustersTab.h:2560`

- **Mechanism:** applyTransformForMcp (2905) swaps selectedCluster and currentPlane and rebuilds assignedInputs, but applyRotationDelta and applyScaleDelta call calculateReferencePoint(), which reads the mode from the referenceModeSelector combo. That combo still shows the previously selected cluster's mode, because only selectCluster() reloads it. The tool's record is marked not undoable.
- **Trigger:** The Clusters tab shows cluster 1 (First Input). The AI rotates cluster 3 (Barycentre) by 90 degrees. Cluster 3 swings around its first member instead of its centre, so its sources land metres from where they should, and the MCP undo refuses to take it back.
- **Check (confirmed):** applyTransformForMcp (ClustersTab.h:2905) swaps selectedCluster, currentPlane and assignedInputs only. calculateReferencePoint (~:2560) reads referenceModeSelector, which still shows the on-screen cluster. A fully tracked member overrides the mode, so untracked clusters are affected. The MCP record is marked undoable=false (ClusterTransformTools.h:140), although its text says the Clusters tab's own undo can revert it, so the operator does have a way back.
- **Fix:** In calculateReferencePoint read clusterReferenceMode for selectedCluster from the value tree instead of from the combo.

#### gui-N9: Cluster LFO rotation and scale ignore the cluster's input order when choosing the First Input pivot

`Source/gui/ClustersTab.h:2006`

- **Mechanism:** processAllClusterLFOs uses clusterInputs[0], the lowest slot, as the reference in First Input and Shared Position modes. The rest of the app uses the first member of clusterInputOrder: calculateReferencePoint through assignedInputs, and MapTab::getClusterReferenceInput (MapTab.h:3455-3468).
- **Trigger:** Inputs 3, 7 and 9 are in a cluster in First Input mode and the operator drags input 7 to the top of the list so it is the reference. The Map and the dials pivot on 7, but the rotation LFO turns the cluster around input 3, so the intended centre source moves in a circle.
- **Check (confirmed):** ClustersTab.h:~2006 uses clusterInputs[0], built in slot order, while assignedInputs (updateAssignedInputsList) and MapTab.h:3455-3468 use clusterInputOrder. Correction: only First Input mode is affected. In Shared Position mode (2) the loop transforms per-input offsets around the origin and never uses refX/refY. It requires a custom order whose first member is not the lowest slot.
- **Fix:** Use the first ordered member. findFirstOrderedClusterMember in WFSValueTreeState.cpp is file-static, so expose it or reuse MapTab's lookup. The latter checks only the first token of the order, so prefer the state's version.

#### gui-N10: Stream Deck browse mode survives a page rebuild, so one press can write the old choice into another control

`spatcore/controllers/streamdeck/StreamDeckManager.h:316`

- **Mechanism:** refreshCurrentPage() breaks the gesture run and rebuilds the page but does not call exitComboMode(). handleButtonPressed calls it after any button with requestsPageRebuild. comboModeActive, comboDialIndex and comboSelectedIndex therefore carry over to a dial that is now a different parameter. If that dial is a combo, the next press takes the 'confirm' branch (line 542) and writes comboSelectedIndex. If it is not, turning it is treated as browsing and does nothing. The LCD shows the normal page, so nothing hints at it.
- **Trigger:** Effects > Chain, section 1: press dial 1 to browse the current module's ON/OFF, then press Next Module without confirming. Dial 1 is now the next module's ON/OFF. Pressing it to start browsing immediately writes the previous module's state, switching that module on or off live.
- **Check (confirmed):** refreshCurrentPage (StreamDeckManager.h:316) does not call exitComboMode, and neither does the bottom-row path at :429-433 nor setActiveSection (:285). handleDialPressed then takes the confirm branch (:542) and writes comboSelectedIndex to the rebuilt dial. In EffectsTabPages.h the Next/Previous Module buttons are in the chain section with requestsPageRebuild=true, and that section's first dial is the module's ON/OFF combo, so the scenario works. The value written is the last browsed index, not clamped to the new option count. The LCD timer also skips that dial while the mode is set (:621).
- **Fix:** Call exitComboMode() in refreshCurrentPage() and in setActiveSection(), or keep the mode only if the rebuilt dial has the same parameter and option count.

#### gui-N11: Coming back to the Inputs or Outputs tab puts the Stream Deck on sub-tab 0 whatever the screen shows

`Source/MainComponent.cpp:892`

- **Mechanism:** onTabChanged passes a hard-coded 0 as the sub-tab for Outputs (892) and Inputs (894), while Reverb and Effects pass getCurrentSubTab(). Neither tab resets its sub-tab bar when it is left, and onSubTabChanged only fires on an actual change, so nothing corrects the deck afterwards.
- **Trigger:** Leave the Outputs tab on its EQ sub-tab, look at the Map and come back. The screen shows the EQ and the deck shows Parameters. An operator who turns the dial expecting EQ gain changes the output's attenuation or delay instead. The same happens on Inputs with Movements or Gradient Maps.
- **Check (confirmed):** MainComponent.cpp:891-894 passes a literal 0 for Outputs and Inputs, while Reverb and Effects pass getCurrentSubTab(). Both tabs set the bar to index 0 only in their constructors, and onSubTabChanged fires only on a change. The deck's page then differs from the screen until the sub-tab is changed.
- **Fix:** As proposed. OutputsTab has no getter for the sub-tab, so add one. For Inputs, use static_cast<int>(getCurrentSubTabId()), which is what onSubTabChanged already sends (InputsTab.h:1006).

#### gui-N12: Delete pressed while dragging a map shape moves the next shape or writes outside the list

`Source/gui/MapShapesEditor.h:210`

- **Mechanism:** deleteSelection() removes the children and reloads the model but leaves gesture, gestureIndices and ownerSource as they were. markModelDirty(), which would cancel the gesture, returns early because isWriting is set. The next pointerDrag writes shapes[gestureIndices[k]] with no bounds check: after the removal that index is the following shape, or one past the end if the last shape was deleted. pointerUp then commits the change. For a vertex drag past the end, the code reads and writes the vertices of a destroyed Shape, which is freed memory with libstdc++ and libc++. The panel's Delete button and Ctrl+V reach the same reload.
- **Trigger:** Edit Shapes, three shapes A, B, C. Drag B and press Delete with the mouse still down, then move: C jumps to where B was being dragged and is saved there. With Edit Points on the last shape, the same keystroke writes through a dangling vector and can crash the app.
- **Check (confirmed):** deleteSelection (MapShapesEditor.h:210) and addShapes (paste) run under isWriting, so markModelDirty returns early and the gesture and ownerSource survive reloadModel. pointerDrag indexes shapes[gestureIndices[k]] unchecked for Move, Rotate, Scale and Vertex, and pointerUp's Vertex case calls recentre() unchecked. Escape does cancel the gesture and undo/redo call cancelGesture, so the omission is an oversight. Corrections: the final commit is bounds-checked (writeShapes :828), so a past-the-end index is not saved, only the in-memory write is undefined behaviour. Paste keeps old indices valid, so it is mostly harmless. The crash risk is the vertex drag on a deleted last shape; Move or Rotate past the end writes into the vector's spare capacity.
- **Fix:** Call cancelGesture(true) and set ownerSource = -1 at the start of deleteSelection, paste and every other action that reloads the model. Bounds-check the index in pointerDrag and pointerUp.

#### gui-N13: The sampler's Load cell and Import act on whichever input is current when the file dialog closes

`Source/gui/SamplerSubTab.h:1189`

- **Mechanism:** onLoadCell saves only the cell selection, then writes into cells and samplerTree when the chooser returns (about 1189-1260). onImport (1634) replaces samplerTree wholesale. setCurrentChannel re-points both at another input meanwhile, and neither callback checks the channel. On Windows and macOS the chooser is modal to clicks, but the Space Mouse buttons (cycleChannel) and other programmatic selections still change the channel. The Linux chooser is not modal. The two tracking-conflict dialogs in InputsTab.h:8057 and 8149 have the same gap: they write to channelSlot() at the time of the answer.
- **Trigger:** Click Load on input 3's cell, then select input 5 before choosing the file (a click on Linux, the Space Mouse button elsewhere). The sample is written into input 5's cell. With Import, input 5's whole sampler setup is replaced, with no undo entry.
- **Check (confirmed):** onLoadCell (SamplerSubTab.h:~1189) captures only savedSelection and then writes to cells and samplerTree, which setCurrentChannel repoints through loadFromValueTree. onImport (~1634) replaces the current samplerTree with a nullptr undo manager. cycleChannel from the Space Mouse is delivered by callAsync regardless of a modal dialog (MainComponent.cpp:2039). The two AlertWindow callbacks in InputsTab (~8057, ~8149) write through saveInputParam on the current channel. I did not test how modal the Linux file dialog is.
- **Fix:** Capture the permanent channel number when the dialog opens, and on return either write to that channel's sampler section or cancel if the current channel differs.

#### gui-N14: A value typed into a sampler cell field is lost, or copied to other cells, when another cell is clicked

`Source/gui/SamplerSubTab.h:463`

- **Mechanism:** The grid's mouseDown changes selectedCells and calls updateCellPropertyPanel(), which overwrites the open field with setText(..., false). The typed edit has not been applied yet: JUCE reports focus loss asynchronously, and a click on the editor's own parent does not take focus at all. EditTracker still holds the 'edited' mark, so the later focus loss runs onOffsetEditorChanged, which reads the replaced text and writes it to every selected cell (onCellParamChanged loops over selectedCells).
- **Trigger:** Type 3 in cell 1's X offset without pressing Enter, then Shift-click cell 2 to add it. The 3 is gone. When the field loses focus, cell 1's old X offset is written over cell 2's as well.
- **Check (confirmed):** mouseDown changes selectedCells and calls updateCellPropertyPanel (:463), which uses setText(..., false). TextEditor::focusLost only posts a command message, so onOffsetEditorChanged runs later. EditTracker still holds the mark, and TypedTextField::read returns any parseable number without comparing it to the stored one, so onCellParamChanged writes the reloaded text to every selected cell. On a plain click the typed value is lost and the new cell gets its own value rounded to 0.1. On Shift-click the first selected cell's old value spreads to the added cell.
- **Fix:** Before changing the selection in mouseDown, apply any edited field to the old selection. Otherwise at least forget the edit marks in updateCellPropertyPanel.

#### build-N1: Windows installer and Linux tarball leave out the built-in HRTF set, so SOFA binaural mode silently plays the structural model

`Installer/WFS-DIY-Installer.iss:86`

- **Mechanism:** MainComponent::resolveBinauralSofaFile (Source/MainComponent.cpp:20935-20955) looks for D1_48K_24bit_256tap_FIR_SOFA.sofa in <resourceDir>/SOFA, then in <resourceDir>/../assets/SOFA. The Visual Studio post-build step copies assets/SOFA next to the exe and the Xcode step copies it into the bundle. Neither package takes it from there: the Inno script's [Files] section (lines 47-103) has lang, MCP, icon and licences but no SOFA entry, and tools/linux/build-app-tarball.sh:77-84 copies only the binary, lang/ and MCP/. A search for 'sofa' in both scripts finds nothing. The Linux exporter has no post-build step either. When the load fails, updateBinauralSofaSet (MainComponent.cpp:20957-21025) only writes 'Binaural SOFA load failed' to the log and does not retry, and BinauralEngine falls back to the structural model. The beta41 changelog says the app ships with this set.
- **Trigger:** Install the released Windows .exe or Linux tarball, enable binaural monitoring, and set Render Mode to SOFA with the default 'built-in' set. The UI shows SOFA with the KU100 set selected, but the headphones get the structural head model. The only trace is one line in the log. macOS is not affected.
- **Check (confirmed):** resolveBinauralSofaFile looks in <resourceDir>/SOFA, then <resourceDir>/../assets/SOFA. The Inno [Files] section and build-app-tarball.sh stage lang and MCP but no SOFA; a grep for 'sofa' in Installer, tools/linux and scripts/ci returns nothing. The Visual Studio post-build copies assets/SOFA beside the exe, but the installer names its sources explicitly and omits it. The asset is present in the repo. updateBinauralSofaSet sets lastPushedSofaKey before loading and only logs a warning on failure, so it does not retry and falls back. change_log.md:700 says the app ships with the set. It affects monitoring only, and a user can import a SOFA file into the project.
- **Fix:** Add `Source: "..\assets\SOFA\*"; DestDir: "{app}\SOFA"` to the .iss file. Stage assets/SOFA in build-app-tarball.sh and install it to $APP_DIR/SOFA. Make both packagers fail if the file is missing, and show the load failure in the binaural section of the UI.

#### build-N3: Linux and macOS releases can ship without GPU or webcam support while the workflow stays green

`tools/linux/build-app-tarball.sh:102`

- **Mechanism:** build-app-tarball.sh:102 runs build-gpu-plugins.sh with `|| true`. If no plugin results, lines 176-178 delete gpu/ and return, and the script goes on to build a CPU-only tarball. The head tracker behaves the same way in its default 'auto' mode (lines 258-284). release.yml's Package step sets neither BUNDLE_GPU=on nor BUNDLE_HEADTRACK=on, and never checks the tarball's contents. BUNDLE_GPU=on would not help either, because it only checks that the toolkit folder exists. On macOS, scripts/ci/build-macos-release.sh:87-89 also turns a failed head-tracker build into a warning. The Windows job, by contrast, stops if wfs_cuda.dll, wfs_headtrack.dll or the model is missing.
- **Trigger:** A spatcore change breaks the g++ build of a Cuda*Backend.cpp, or the OpenCV source download fails during a release run. The Linux tarball is published under its normal name without libwfs_cuda.so or libwfs_headtrack.so, and all jobs pass. NVIDIA users drop to the CPU path after updating.
- **Check (confirmed):** build-app-tarball.sh runs build-gpu-plugins.sh with '|| true', then removes gpu/ and returns if no plugin resulted. Head tracking in 'auto' only prints a message on failure. release.yml's Package step sets neither BUNDLE_ variable and checks only that a tarball exists. BUNDLE_GPU=on tests only that a toolkit directory exists. build-macos-release.sh prints a warning when the head tracker fails. The Windows job throws for missing wfs_cuda.dll, wfs_headtrack.dll and the model. It needs a plugin build failure during a release run; I have no evidence that one has happened.
- **Fix:** Remove `|| true` when BUNDLE_GPU=on and make 'on' require that a plugin was actually built. Set BUNDLE_GPU=on and BUNDLE_HEADTRACK=on in release.yml, add a strict switch to the macOS script, and check the tarball listing before upload.

#### build-N4: The macOS head-tracker library is built only for the runner's CPU type and macOS version, while the app targets macOS 12+ on both architectures

`tools/headtrack/build-headtrack-plugin.sh:29`

- **Mechanism:** The CMake call sets neither CMAKE_OSX_ARCHITECTURES nor CMAKE_OSX_DEPLOYMENT_TARGET, and tools/headtrack/CMakeLists.txt sets neither. On macos-latest (Apple Silicon) this gives an arm64-only library built for the runner's own macOS version. The app's Release configuration has MACOSX_DEPLOYMENT_TARGET=12.0 and no ONLY_ACTIVE_ARCH (only Debug sets it, project.pbxproj:1583), so it builds the standard architectures. Plugin/CMakeLists.txt:9-12 sets both values explicitly for this same reason. No step runs `lipo` on the result. CameraHeadTrackerSource::loadPlugin (Source/DSP/CameraHeadTrackerSource.h:167-190) reports any load failure as 'not found next to the application'.
- **Trigger:** On an Intel Mac, install the released DMG and choose Webcam under Head Tracking. The library cannot be loaded because it has no x86_64 slice, so tracking stays on manual, and the log wrongly says the file is missing. Apple Silicon Macs on macOS versions older than the runner's risk the same failure through missing system symbols.
- **Check (partly):** Confirmed: neither build-headtrack-plugin.sh nor tools/headtrack/CMakeLists.txt sets CMAKE_OSX_ARCHITECTURES or CMAKE_OSX_DEPLOYMENT_TARGET. Plugin/CMakeLists.txt sets both and explains why. ONLY_ACTIVE_ARCH=YES appears only in the project-level Debug configuration (project.pbxproj:1583), and MACOSX_DEPLOYMENT_TARGET is 12.0. No script checks architectures. loadPlugin reports any open failure as 'not found'. An arm64-only dylib on an Apple Silicon runner therefore follows from CMake defaults. The older-macOS failure is a risk, not proven. No released DMG was inspected. The proposed fix is also untested: OpenCV's CMake picks CPU features from a single CMAKE_SYSTEM_PROCESSOR (OpenCVDetectCXXCompiler.cmake:90), so a one-pass universal build may fail.
- **Fix:** Build the plugin twice, once for arm64 and once for x86_64 (setting CMAKE_SYSTEM_PROCESSOR for the cross build), each with CMAKE_OSX_DEPLOYMENT_TARGET=12.0, and join them with lipo. Check with lipo -archs before signing, fail the release if a slice is missing, and log dlerror() on load failure.

#### network-N25: After a restart on Linux, the MCP and OSCQuery ports stay closed if a client had been connected

`spatcore/control/mcp/MCPTransport.cpp:138`

- **Mechanism:** Both HTTP servers bind without SO_REUSEADDR: MCPTransport passes allowAddressReuse=false (:138, and its canBindPort probe matches), and OSCQueryServer::start (Source/Network/OSCQueryServer.cpp:47) leaves the default, false. On POSIX systems, connections the app closed stay in TIME_WAIT for about a minute and make the new bind fail. Neither server tries again.
- **Trigger:** Quit WFS-DIY, or have it crash, and start it again within a minute after an MCP client or a plugin Master was connected. The port stays closed for the whole session, until the server is restarted by hand.
- **Check (confirmed):** Reproduced on Linux during this audit. First launch: ports 5005, 7400 and 8001 listening. After one MCP client and a quit, two relaunches within a minute never opened 7400, while TIME_WAIT entries for it were present. The control-replay drivers that relaunch the app fail the same way on OSCQuery port 5005. The MCP failure is written to the Network log as a possible second instance; the OSCQuery failure is not reported. macOS is expected to behave the same, but was not tested.
- **Fix:** Pass allowAddressReuse=true on Linux and macOS, in the canBindPort probe too; it does not allow two live listeners there. Keep false on Windows, where the option means something else. Retry a failed bind for a minute or two, and report an OSCQuery bind failure (network-N23).

### Low

#### network-N22: A TCP OSC client is dropped when one message arrives with a gap of over 100 ms

`spatcore/control/osc/OSCTCPReceiver.cpp:301`

- **Mechanism:** readExactly returns false if the socket is not readable within 100 ms in the middle of a message, and run() then ends the handler and closes the connection. TCP retransmission timeouts are normally 200 ms or more, so one lost segment inside a message that spans several segments ends the session.
- **Trigger:** A controller on Wi-Fi sends a multi-kilobyte snapshot bundle over TCP and one segment is lost. The app drops the partial message and closes the connection. A client that does not reconnect stops controlling the show.
- **Check (confirmed):** OSCTCPReceiver.cpp:299-302: waitUntilReady(true,100)<=0 returns false, and run() then breaks and closes the connection. There is no retry. It also applies between the 4-byte length and the body, so a sender that writes them separately with Nagle on may hit it through a delayed ACK of around 200 ms (inference, not tested). The proposed fix is sound.
- **Fix:** Allow several seconds mid-message, checking shouldStop every 100 ms, and treat only an error or end of stream as a disconnect.

#### network-N23: Port bind failures are not reported, and the log says the port is listening

`Source/Network/OSCManager.cpp:377`

- **Mechanism:** A failed UDP bind makes startListening return false with only a DBG line, and NetworkTab ignores the result. A failed TCP bind is also DBG only, and the session log then states 'OSC listening: UDP x, TCP y'. OSCQueryServer::start sets running = true and returns true before the server thread has tried to bind; serverInitError has no override in Source, so the tab shows it running and declareToGoDot announces a port nobody serves.
- **Trigger:** Another program, or a second WFS-DIY instance, already holds the port. The operator sees OSC and OSCQuery enabled and a log line saying the ports are open, but no cue arrives.
- **Check (partly):** The silent failure is real: a UDP bind failure is only DBG (OSCManager.cpp:357-361), NetworkTab.h:3416 ignores the result, and OSCQueryServer::start sets running=true before the server thread binds (serverInitError has no override in Source). The misleading 'OSC listening: UDP x, TCP y' line appears only when UDP bound and TCP failed. When UDP is taken, as with a second instance, startListening returns before that log, so there is no message at all rather than a false one.
- **Fix:** Log a warning and show it in the Network tab when either bind fails. Override serverInitError in OSCQueryServer to clear running and report the error.

#### network-N24: Two clusters moved at once from tablets share one pending slot

`Source/Network/OSCManager.cpp:3921`

- **Mechanism:** handleClusterMoveMessage keeps one pending cluster id, X, Y and type, and applies them in a later callAsync. All messages in one queue drain are handled before that runs, so a later message overwrites an earlier one, even for a different cluster. For the relative forms /cluster/move and /cluster/barycenter/move, overwritten deltas are lost for good. The cumulative scale/rotation gesture uses the same single-slot scheme.
- **Trigger:** Two tablets, or two fingers, drag clusters 1 and 2 together. When both datagrams fall in one 16 ms tick, only one cluster moves. If it is the final message of the drag, that cluster stops short of the position the tablet shows.
- **Check (confirmed):** OSCManager.cpp:3920-3932 stores one clusterId/X/Y/type and schedules a single callAsync, and the drain handles several datagrams before it runs. The loss is wider than stated: two relative messages (/cluster/move or /cluster/barycenter/move) for the SAME cluster in one tick also lose a delta. Absolute PositionXY for one cluster is unaffected. The gesture path uses the same single slot.
- **Fix:** Keep the pending move per cluster id, and accumulate deltas instead of replacing them.

#### mcp-N12: New setup tools accept 'nan' text and unbounded numbers, and write them past the store gate

`Source/Network/MCP/tools/ArrayWizardTools.h:131`

- **Mechanism:** In output_apply_array_geometry, the `opt` helper reads hf_damping, h_parallax, v_parallax, distance_atten_percent and the cut frequencies with static_cast<double>(var) then jlimit, and jlimit passes NaN. JUCE parses the text 'nan' as NaN, and pos.setProperty stores it without the gate. The geometry inputs have no range, so a value such as 1e39 becomes infinity and can give NaN positions. input_gradient_shape_add likewise reads polygon points with a bare cast (GradientShapeTools.h, polygon branch): text silently becomes 0, 'nan' becomes NaN, and there is no coordinate or vertex-count limit, although rectangles are limited to +/-50 m. The reply also reports the unclamped x/y/z while the stored positions are clamped to the bounds.
- **Trigger:** A confirmed output_apply_array_geometry call with hf_damping:'nan' stores NaN on every speaker of the array, and session_save writes it to the show file. The calculation engine zeroes non-finite results, so the direct audible effect is limited.
- **Check (confirmed):** ArrayWizardTools.h:131-135 `opt` casts and clamps with jlimit. I confirmed with JUCE that var("nan") reads as NaN, that jlimit returns NaN, and that 1e39 as float is inf. The result is written with setProperty, bypassing the gate. Geometry inputs are checked finite as double only, so they can overflow to inf in float. The polygon branch of input_gradient_shape_add uses bare casts with no range or vertex limit (tier 1). The reply returns unclamped p.x/y/z.
- **Fix:** Read these through Args::number, apply the same +/-50 m and vertex limits as the other shape tools, write through the store gate, and return the stored values.

#### mcp-N13: output_create, reverb_create and effect_create overflow on a huge count and freeze the app

`Source/Network/MCP/tools/ChannelLifecycleTools.h:164`

- **Mechanism:** The capacity test is `currentCount + count > cfg.hardMax` in int arithmetic, and count comes from an unchecked static_cast<int>. With count near INT_MAX the sum overflows (undefined behaviour, negative in practice) and the test passes. For non-input kinds the code then sets the count to a negative number, which setNumOutputChannels clamps to 1 (removing all other outputs), and loops `count` times adding to createdNumbers.
- **Trigger:** With processing stopped and 16 outputs, a confirmed output_create {count:2147483647} deletes outputs 2-16 and then runs about two billion appends on the message thread, freezing the app until memory runs out.
- **Check (confirmed):** ChannelLifecycleTools.h create(): count comes from an unchecked static_cast<int>. My test with JUCE's parsed 2147483647 and 16 outputs gave a sum of -2147483633, so the capacity check passes. The negative count then goes to setParameter(outputChannels), and the loop appends `count` entries. Inputs stop at capacity through addInputChannel. It needs an absurd argument, a confirmation and processing stopped, so low is right.
- **Fix:** Read count with Args::wholeNumber(1, hardMax) and compare count > hardMax - currentCount.

#### mcp-N14: system_i_o_set_output_channels stops at 64 although the app supports 128 outputs

`Source/Network/MCP/generated_tools.json:1`

- **Mechanism:** The generated tool declares minimum 0 and maximum 64, and the loader enforces that range. WFSParameterDefaults::maxOutputChannels is 128 and setNumOutputChannels clamps to 1..128. A request for 0 is accepted but leaves 1 output.
- **Trigger:** An operator with a 96-output rig opens the safety gate and asks the AI to set 96 outputs. The call fails with out_of_range [0, 64]. output_create can still reach 96.
- **Check (confirmed):** generated_tools.json system_i_o_set_output_channels has minimum 0, maximum 64, while maxOutputChannels is 128 (WFSParameterDefaults.h:18). The loader enforces the range. output_create is a workaround. The reverb tool has the same fault: maximum 16 while maxReverbChannels is 32 (:47).
- **Fix:** Correct both ranges: outputs 1..128, reverbs 0..32. Add the test against WFSParameterDefaults.

#### mcp-N15: The MCP `ping` request is not answered, and unknown notifications get an error reply

`spatcore/control/mcp/MCPDispatcher.cpp:80`

- **Mechanism:** handleRequest handles eight methods and answers everything else with -32601. The MCP specification requires `ping` to be answered with an empty result. Notifications such as notifications/cancelled carry no id and must not receive a JSON-RPC reply, but they get an error envelope with a void id.
- **Trigger:** A client that sends ping as a health check receives 'Method not found' and may mark the server dead and drop the session. Cancelling a call logs an error on the client side.
- **Check (confirmed):** MCPDispatcher.cpp:80-92 handles eight methods and answers everything else, ping included, with -32601. There is no check for a missing id, so notifications/cancelled gets an error envelope with a null id. The MCP specification requires an empty result for ping and no reply to notifications.
- **Fix:** Answer `ping` with an empty result object, and return an empty body for any message without an id.

#### state-N10: Schema and format migrations are dead code on real project loads

`Source/Parameters/WFSValueTreeState.cpp:5144`

- **Mechanism:** migrateADMOSCSection, ensureInputAdmMappingProperty, migrateStrayConfigProperties and ensureCompleteSchema run only from replaceState. Its only callers are importCompleteConfig (WFSFileManager.cpp:723) and copyStateFrom, neither of which has a caller. The path used for every project (applyConfigSection and applyNetworkSection) does not run them, although comments added on 2026-11-19 and 2026-11-24 for MapShapes and remotePadGridLayout rely on them.
- **Trigger:** An old project's network.xml with the flat ADM-OSC form (admOscOffsetX, admOscScaleX) is opened. The values are merged in as stray attributes nobody reads, so the ADM mapping silently falls back to defaults. A theme saved as ColorScheme under <IO> is likewise ignored. Stray tracking and OSC Query keys stay in <IO>, where getConfigParam finds them first, so the values in a reloaded network.xml have no effect.
- **Check (confirmed):** migrateADMOSCSection, ensureInputAdmMappingProperty, migrateStrayConfigProperties and ensureCompleteSchema are called only from replaceState (WFSValueTreeState.cpp:5144-5165). Its callers are importCompleteConfig (WFSFileManager.cpp:743) and copyStateFrom, and neither has a caller in Source. applyConfigSection and applyNetworkSection call none of them. getConfigParam takes the first hit in section order (WfsParameters.h), and IO is created before Network and Tracking, so a stray in IO wins. A legacy ColorScheme attribute is not read, because the name now maps to colorScheme. migrateInputChannelModel and the reverb/effect strips do run on real loads. Only projects from old builds are affected.
- **Fix:** Call the migrations from applyConfigSection and applyNetworkSection: strays right after the merge, moving the value from <IO>, and the ADM migration on the loaded tree before the merge.

#### state-N11: A QLab patch number above 16 silently becomes 16 after any reload or snapshot recall

`Source/gui/NetworkTab.h:6019`

- **Mechanism:** The Patch box accepts and stores 1-99 (saveTargetToValueTree, TypedTextField::readInt(..., 1, 99)), but loadTargetsFromValueTree fills the box with jlimit(1, 16, ...). refreshFromValueTree then calls updateOSCManagerConfig, which reads the patch from the box (NetworkTab.h:3390). handleConfigReloaded calls this on every snapshot recall (MainComponent.cpp:16125).
- **Trigger:** The operator types patch 20 for a QLab target, and cues are exported to patch 20. After the next snapshot recall or project load the row shows 16 and new cues are written for patch 16. Any later edit on that row stores 16.
- **Check (confirmed):** commitNumericEditor and saveTargetToValueTree accept 1-99 (NetworkTab.h:4819, 5857), while loadTargetsFromValueTree clamps the box to 1-16 (:6014). updateOSCManagerConfig reads the patch from the box (:3390), and handleConfigReloaded calls networkTab->refreshFromValueTree on every recall. The tree keeps 20 until the row is saved again. Documentation/WFS-UI_network.csv:18 gives 1-16.
- **Fix:** Use one range everywhere. If QLab setups with more than 16 patches are to be supported, widen the load clamp and the CSV to 99. Otherwise limit entry to 16.

#### state-N12: Importing and recalling cluster LFO presets bypasses every value gate

`Source/Parameters/WFSFileManager.cpp:1407`

- **Mechanism:** importClusterLFOPresets replaces the whole <ClusterLFOPresets> node with the file's copy, without the property validator. recallClusterLFOPreset (WFSValueTreeState.cpp:556-588) then copies the values onto the live <ClusterLFO> with raw setProperty. The same parameters are gated when they arrive by OSC (audit item B1).
- **Trigger:** A hand-edited or damaged preset file with clusterLFOamplitudeX="1e30" is imported and the preset is recalled on an active cluster LFO. The cluster's sources are thrown far out of range, which a project load would have refused. A file with fewer than 16 presets also leaves the missing tiles inert.
- **Check (confirmed):** importClusterLFOPresets replaces the node with presetsTree.createCopy() without the validator (WFSFileManager.cpp:1386-1407). recallClusterLFOPreset copies values with raw setProperty (WFSValueTreeState.cpp:559-588), although bounds exist (OSCParameterBounds.cpp:132-136). ClusterLFOProcessor.h:201-205 reads amplitudes without a clamp. ensureClusterLFOPreset returns an invalid tree beyond the child count, so missing slots do nothing. It needs a hand-edited or damaged preset file. I did not trace whether a later stage limits the resulting source position.
- **Fix:** Merge the imported presets onto a default 16-slot node through mergeTreeRecursive, and recall through writeProperty.

#### gui-N15: A map shape's label is dropped when the operator finishes it by clicking the Map

`Source/gui/MapShapeEditPanel.h:278`

- **Mechanism:** The label is committed by labelEditor.onFocusLost. JUCE's TextEditor posts that as a command message (juce_TextEditor.cpp:1987), so MapTab::mouseDown runs first, changes the selection and calls refresh(). The editor no longer has focus, so refresh() replaces its text with the new selection's label. commitLabel() then finds no selection, or text that already matches.
- **Trigger:** Select a shape, type 'Orchestra pit' in the label field and click an empty part of the Map or another shape. The label is not saved.
- **Check (confirmed):** MapTab.h:3165-3166 grabs keyboard focus and then calls shapeEditor.pointerDown. The TextEditor's focus loss is posted as a command message, so refresh() runs first with the editor unfocused and overwrites the text (MapShapeEditPanel.h refresh: 'if (! labelEditor.hasKeyboardFocus (true)) setText'). commitLabel then finds matching text or no selection. Clicking the same shape again keeps the selection but may also refresh the text.
- **Fix:** Commit the label synchronously before the selection changes, for example from a hook called at the start of MapShapesEditor::pointerDown, against the shape that was being labelled.

#### gui-N16: The Getting Started wizard's last step opens the Clusters tab instead of the Map

`Source/MainComponent.cpp:17117`

- **Mechanism:** exploreStep.tabIndex = 6 with the comment 'Map tab'. The Map is 7 and Clusters is 6 since the Effects tab was added.
- **Trigger:** Finish the wizard: the step that tells the user to explore the inputs on the Map shows the Clusters tab.
- **Check (confirmed):** MainComponent.cpp:17117 has tabIndex = 6 with the comment 'Map tab', while TabIndex.h has Clusters = 6 and Map = 7. The other wizard steps shown use 0 and 2, which are still correct.
- **Fix:** Use TabIndex::Map, and TabIndex names for the other steps.

#### gui-N17: Text being typed on System Config is erased by any other config write

`Source/gui/SystemConfigTab.h:2713`

- **Mechanism:** valueTreePropertyChanged calls loadParametersToUI() for every property of the trees it listens to, and that sets the text of every field, including the one with focus.
- **Trigger:** The operator is typing the show name or a channel count while a Stream Deck dial, OSC or an AI tool changes the master level. The half-typed text reverts at each write. During an OSC ramp of the master level the field cannot be edited, and Enter commits the old value.
- **Check (confirmed):** SystemConfigTab.h:2713 calls loadParametersToUI() for every property change with no filter, and :2762 onwards sets the text of every editor, including ShowName and the channel counts, without a focus check. A write from the deck, OSC or MCP while typing therefore reverts the text. It only bites with concurrent config writes, so low.
- **Fix:** Skip editors that have keyboard focus in loadParametersToUI(), or refresh only the control the property belongs to.

#### gui-N18: Importing a reverb impulse response reports success when the copy failed or an older file of that name was kept

`Source/gui/ReverbTab.h:4499`

- **Mechanism:** The callback ignores the result of result.copyFileTo(destFile), stores the file name and shows irImportSuccess. If a file with that name already exists in the ir folder it is selected as is, without comparing or telling the operator. This is the same defect fixed for samples as F11.
- **Trigger:** Import a corrected 'hall.wav' over an earlier one: the status says imported, but the old response is used. With a full or read-only disk the project names a file that does not exist and the reverb has no response.
- **Check (confirmed):** ReverbTab.h:~4497-4513 discards the result of copyFileTo, silently reuses an existing file of the same name, and always shows irImportSuccess. The sampler import has the correct pattern in SamplerFileOps::importSampleToProject. Workaround: rename the file, or notice by ear.
- **Fix:** Check copyFileTo's result and report a failure. When the name exists and the content differs, import under a free name, as SamplerFileOps::importSampleToProject does.

#### gui-N19: Spoken parameter names fail in Japanese and Chinese, and names are dropped when hovering quickly

`Source/Accessibility/TTSManager.h:269`

- **Mechanism:** extractParameterName cuts the help text at an ASCII '.', '(' or ','. The Japanese and Chinese help texts use full-width punctuation: by script, 126 of 128 ja and 115 of 128 zh strings under inputs.help have none of the three. The whole help text is therefore spoken as the 'name' and repeated 3.5 s later. Separately, doAnnouncement() returns without queueing when the last announcement was under 500 ms ago, so the control the pointer settles on may never be named.
- **Trigger:** Screen reader on, language set to Japanese: hovering a fader reads its full description before the value. In any language, moving from one control to the next within half a second leaves the second one unnamed until its help text is read 3.5 s later.
- **Check (confirmed):** TTSManager.h:~269 stops only at ASCII '.', '(' or ','. My script over inputs.help reproduces the counts: ja 126 of 128 and zh 115 of 128 strings have none of the three; ko and the European languages have 0, en has 2. doAnnouncement returns without queueing when canAnnounce() is false (500 ms), so a quickly hovered control's name is dropped until the 3.5 s help text.
- **Fix:** Also stop at U+3002, U+FF0C, U+3001 and U+FF08. Defer a blocked hover announcement on a timer of its own, or on the debounce timer with care, because patch-matrix hovers also use and cancel that one. Cancel it in onComponentExit.

#### gui-N20: Cluster assignment messages on the Map name the channel by position, not by its number

`Source/MainComponent.cpp:20656`

- **Mechanism:** The F1-F11 status messages at 20656 and 20692 use *getSelectedInputSet().begin() + 1. That set holds slots. Everywhere else the operator is shown the permanent channel number, through getInputChannelNumber.
- **Trigger:** After deleting input 2, select input 7 on the Map and press F3. The message says channel 6 was assigned to cluster 3.
- **Check (confirmed):** MainComponent.cpp:~20656 and ~20692 print *getSelectedInputSet().begin() + 1. That set holds slots; the Space Mouse and Stream Deck code in the same file convert with getInputChannelNumber. The message is wrong only after a deletion or a reorder.
- **Fix:** Use getInputChannelNumber(*begin()) in both messages.

#### build-N2: README's Linux build steps give an app with raw translation keys and no generated MCP tools

`README.md:94`

- **Mechanism:** The README says the binary lands in Builds/LinuxMakefile/build 'along with lang/ and MCP/resources/ copied next to it'. The LINUX_MAKE exporter in WFS-DIY.jucer has no postbuildCommand, and the Makefile has no copy step (link rule at Builds/LinuxMakefile/Makefile:227-234). The resource search in MainComponent.cpp:98-157 has fallbacks for the Windows (5 levels up) and macOS (7 levels up) development layouts but none for Linux, where the project root is 3 levels up. findGeneratedToolsJson (MainComponent.cpp:46-78) has the same gap. LocalizationManager.cpp:201 returns the key itself when a string is missing. docs/Linux_Branch_Completion_Handoff.md:455 records the gap, but the README says the opposite.
- **Trigger:** Follow the README on Ubuntu (setup.sh, make CONFIG=Release) and run Builds/LinuxMakefile/build/WFS-DIY. Labels show as systemConfig.labels.xxx, and the MCP server starts without its generated tools.
- **Check (confirmed):** README.md says lang/ and MCP/resources/ are copied next to the binary. The Linux Makefile link rule copies nothing and contains no 'lang' or postbuild step, and the LINUX_MAKE exporter has no postbuildCommand. The lookups in MainComponent.cpp try beside the exe, Resources/, share/wfs-diy, 5 levels up and 7 levels up. Builds/LinuxMakefile/build needs 3. LocalizationManager.cpp returns the key path for a missing string. docs/Linux_Branch_Completion_Handoff.md records the gap. Only source builds are affected.
- **Fix:** Add a Linux development fallback (3 levels up) to both lookups, or a postbuildCommand on the Linux exporter. Otherwise correct the README to say that lang, MCP and SOFA must be staged by hand.

#### build-N5: The Linux app tarball and the Linux and macOS plugin packages contain no licence or third-party notices, and NVIDIA's runtime is never credited

`tools/linux/build-app-tarball.sh:71`

- **Mechanism:** The first audit noted that the installers lack the full AGPL, BSD and Apache texts. The gap is wider. build-app-tarball.sh never copies LICENSE or THIRD_PARTY_NOTICES.md; only gpu/LICENSES is staged, and only when GPU plugins are bundled. Plugin/Installer/build-tarball-linux.sh and Plugin/Installer/build-pkg.sh copy neither file. Both Inno installers and the macOS DMG do include them; the .iss comments say the GPL requires it. Separately, the Windows installer redistributes cudart64, nvrtc64 and nvrtc-builtins64, but THIRD_PARTY_NOTICES.md has no NVIDIA or CUDA entry and no EULA is staged on Windows.
- **Trigger:** Download WFS-DIY-v1.0.0beta73-linux-x86_64.tar.gz, or the plugin .pkg, and extract it. There is no copy of the GPL, and no notice for libmysofa (BSD-3), OpenCV (Apache-2.0) or the statically linked modules.
- **Check (confirmed):** build-app-tarball.sh never copies LICENSE or THIRD_PARTY_NOTICES.md; its only licence staging is gpu/LICENSES inside bundle_gpu. build-tarball-linux.sh and build-pkg.sh copy neither file. The app Inno script and the macOS DMG include both, and the plugin .iss includes LICENSE. THIRD_PARTY_NOTICES.md has no NVIDIA or CUDA entry, while the Windows installer ships cudart64, nvrtc64 and nvrtc-builtins64. On Linux the CUDA EULA is staged only if EULA.txt exists in the toolkit. This is a compliance gap with no runtime effect.
- **Fix:** Copy LICENSE and THIRD_PARTY_NOTICES.md into both tarballs, their install folders and the .pkg. Add an NVIDIA CUDA runtime section to the notices and ship the CUDA EULA with the Windows installer.

#### build-N6: docs/CI_SETUP.md names the wrong GitHub environment for the signing secrets

`docs/CI_SETUP.md:28`

- **Mechanism:** The guide says to create a protected environment called `release` and store the five signing and notary secrets there. Both release workflows use `environment: WFS-DIY` (release.yml macos job, plugins-release.yml macos job). The guide also describes 'two workflows' when there are five, and it asks for only the Developer ID Application certificate, while plugins-release.yml stops without a Developer ID Installer certificate in the same .p12.
- **Trigger:** Someone sets up a fork or rebuilds the secrets from this guide. The macOS job runs in WFS-DIY, finds empty secrets, and fails at certificate import. Once that is fixed, the plugin release fails at 'Resolve signing identities'.
- **Check (confirmed):** docs/CI_SETUP.md tells the reader to create an environment named 'release' and describes two workflows. release.yml and plugins-release.yml use 'environment: WFS-DIY', and .github/workflows holds five files. The guide exports only the Developer ID Application certificate, while plugins-release.yml exits if no Developer ID Installer identity is found.
- **Fix:** Rename the environment to WFS-DIY in the guide, list all five workflows, and add the Installer certificate to the export steps.

#### build-N7: README is wrong about AMD GPUs on Windows and about the macOS package type

`README.md:120`

- **Mechanism:** README.md:120-121 says release installers bundle the runtime kernel compilers 'so end users only need their vendor GPU driver'. That is true for NVIDIA only. tools/windows/prebuilt/README.md says wfs_hip.dll needs amdhip64_7.dll and hiprtc0701.dll from an installed ROCm 7.x HIP SDK, and spatcore/tools/gpu/build-gpu-plugins.ps1 says hipRTC does not come with the consumer Adrenalin driver. The import table of the committed DLL confirms both names. The Linux release from CI contains no HIP plugin. README.md:142 calls the macOS app release a `.pkg`, but it is a DMG.
- **Trigger:** An AMD user on Windows installs the release with a current Adrenalin driver, as the README describes. The HIP plugin cannot load and the app runs on the CPU, with nothing in the README explaining why.
- **Check (confirmed):** README's GPU section says release installers bundle the compiler runtimes 'so end users only need their vendor GPU driver'. tools/windows/prebuilt/README.md requires a ROCm 7.x HIP SDK, and spatcore/tools/gpu/build-gpu-plugins.ps1:124 and docs/AMD_Windows_HIP_Validation.md:19 say the Adrenalin driver is not enough. The strings amdhip64_7.dll and hiprtc0701.dll are in the committed DLL. release.yml says the Linux tarball ships without HIP. README also refers to official .pkg releases, while the app ships as a DMG; only the plugin suite is a .pkg.
- **Fix:** State that AMD on Windows needs the ROCm 7.x HIP SDK, that AMD on Linux needs the separate -rocm tarball, and that the macOS app ships as a DMG.

#### build-N8: Documentation/CLAUDE.md gives figures and versions that are months out of date

`Documentation/CLAUDE.md:10`

- **Mechanism:** The statistics table says 99 files (76 headers, 23 cpp), about 55,400 lines and 185 commits. Source/ now holds 214 headers and 34 .cpp files, about 187,600 lines. The footer says 'Last updated: 2026-08-02', JUCE 9.0.0, while the project is on JUCE 9.0.6 and beta73. The status table says 'All 7 tabs'. The per-module table (GUI 31,100 lines, Core 3,000) is off by several times: MainComponent.cpp alone is 21,025 lines. The file is presented as the architecture reference for coding agents.
- **Trigger:** An agent or contributor uses this file to judge sizes or the JUCE version, for example expecting a Core module of 3,000 lines, and plans or checks JUCE behaviour against the wrong release.
- **Check (confirmed):** The file says 99 files (76 headers, 23 cpp), about 55,400 lines and JUCE 9.0.0. I counted 214 .h and 34 .cpp files, 187,173 lines (the claim says about 187,600), and MainComponent.cpp at 21,025 lines. juce_StandardHeader.h gives 9.0.6 and WFS-DIY.jucer gives 1.0.0beta73. The status table still says 'All 7 tabs' while the app adds 8. I could not check the commit count from this clone. Documentation only.
- **Fix:** Remove the hand-kept statistics or generate them with a script. Take the version line from WFS-DIY.jucer at release time.

