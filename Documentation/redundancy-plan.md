# Main and backup processors (redundancy): WFS-DIY, tablet, Go.dot, plugins

Approved 2026-12-28. This file is the shared reference for the four repositories: the protocols are defined here once.

| Stage | State |
|---|---|
| R0 unattended running | built on `feature/redundancy-unattended` (2026-12-28) |
| R1 pair settings, link, seat | built on `feature/redundancy-pair-link`, on top of R0 (2026-12-28) |
| T1 one sender (tablet) | built on the tablet's `feature/two-processors` (2026-12-28); to try on a real tablet |
| R2 gate and hold | built on `feature/redundancy-gate-hold`, on top of R1 (2026-12-28) |
| R3 stream of network commands | built on `feature/redundancy-stream`, on top of R2 (2026-12-28) |
| R0 to R3 on macOS | checked on the Mac mini at `ce0e79c1` (2026-12-28): launch checks, pair self-test, `pair_check.py` |
| A real pair | Mac mini as main, PC as backup, over the network (2026-12-29, `eeb45758` on `feature/redundancy-link-threads`): link, stream both ways, steps applied once, takeover when the main is killed, the restarted main follows |
| R4 stream of local edits, both ways | built on `feature/redundancy-tree-mirror`, on top of the link fix (2026-12-29); the tree's shape is left to R5 |
| R5 seat, show check, in step | the seat and the snapshot files built on `feature/redundancy-seat`; the summary, the verdict and the media files' comparison on `feature/redundancy-in-step` (2026-12-29) |
| R6 processing follows the main | built on `feature/redundancy-processing` (2026-12-29) |
| R7 the processor's half of W2, W3, W4 | built on `feature/redundancy-controllers` (2026-12-29). QLab needs nothing: one network patch there takes both processors as targets |
| T2 to T4 two processors on the tablet | built and reviewed on the tablet's `feature/two-processors` (`19fd93c`, fixes after review in the commit that follows it, 2026-12-29): its pure logic is unit-tested (27 tests, one on bytes captured from the processor); never run on a tablet; no version bump |
| PL1 two processors in the plugins' Master | built on `feature/redundancy-plugins` (2026-12-29); checked against two stand-in apps (`WFSPluginLinkTest`), not in a DAW; no plugins release |
| R8 doubled senders and matching motion | the movements' clock built on `feature/redundancy-motion` (2026-12-29); doubled senders, and the LFO phases in the seat, not started |
| The second seat: cues asked for at the follower's screen | built on `feature/redundancy-second-seat` (2026-12-29) |
| The second seat: what is pressed is shown | the press layer for this computer's own presses built on `feature/redundancy-press-layer` (2026-12-29); the user: "Looks good visually". What is pressed at the other computer, shown and not to be pressed here: built on `feature/redundancy-seat-presses` (2026-12-29) |
| R9 | not started |
| G1 to G5 | not started; no edit in Go.dot before its 0.2.15 release |

## Context

WFS-DIY is a native processor, so a show depends on one computer. Users need to run a second computer as a backup and trust it: same show, same state, ready when the operator changes the audio over by hand. The backup may sit behind a KVM switch or run with no screen.

Every controller will send to both processors (tablet, Go.dot, QLab, DAW plugins), and some controllers are doubled themselves. The backup must not apply the same thing several times, and must not be loaded more than the main. The four products must speak the same protocol, so this plan defines it once and lists the edits in each repository.

What the code has today (surveyed 2026-12-28; WFS-DIY `04426da5`, tablet `229a6c6`, Go.dot `a6dfb67c`):

- **WFS-DIY**: no pairing or whole-state transfer. Every incoming control message passes `OSCManager::dispatchIngestedItem` (`Source/Network/OSCManager.cpp:1956`) after coalescing. Relative moves, toggles, fades, snapshot loads and sampler triggers are applied again when they arrive twice. Processing never starts by itself, a plain launch opens no show, and three modal dialogs can block an unattended machine. Network targets are saved in the show.
- **Tablet**: one processor address. 30 send functions each open their own socket. The sender's address is dropped at `OSCfunctions.kt:1901`. All connection state is single-valued in `OscService`.
- **Go.dot**: one host per device. A declare from another address rewrites the host as a show edit, refused in a locked show. An extra declare argument is refused without an answer by older versions. Its own main/backup pair (namespace draft §58) already exists: the following Go.dot sends nothing, so a processor gets each command once, except while both Go.dot machines send.
- **Plugins**: the Master holds one host, one OSC transport and one OSCQuery client.

## Decisions

Yours, 2026-12-28:

1. **While the main is alive the backup acts on the main's stream only.** It ignores what controllers send it directly. After 1 s of silence it listens to them itself and replays what it heard during that second.
2. **The backup's processing runs with the main's.** A backup that starts with no main stays silent until someone starts it.
3. **The audio patch: a switch on the backup, on by default** (take the main's, or keep its own). The main is told when the two differ.
4. **The tablet and Go.dot are planned here too**, so the protocols match.

Carried over from Go.dot §58, words included (overrule any of them):

- The role belongs to the computer, never to the show (`WFS-DIY.settings`).
- The backup dials the main. One second of silence loses the link. Several peer addresses may be given.
- A machine that has just started and finds the other sending follows straight away, so a restarted main takes the backup's live state.
- When the link returns after both have sent, both keep sending and say so until the operator chooses.
- A backup that has never seen its main waits and offers to take over.
- State words: `alone`, `leading`, `following`, `waiting`, `bothSending`. On screen: "Main - sending", "Main - alone", "Main - following", "Backup - following", "Backup - waiting", "Backup - sending", "Two mains!". Buttons: Take over, Hand over, Make this the main, Realign. The settings section is called Redundancy.

Mine, to confirm at the stage concerned:

- "Headless" is the same app with no display attached; no build without a GUI.
- Tracking (PSN, RTTrP, MQTT, tracking OSC) is each machine's own input. Trackers must reach both computers.
- Media files (IR, samples, SOFA) are compared and reported, not copied, until R9.
- Pair link port: TCP 8002, a machine setting.
- Go.dot edits happen in the Go.dot checkout when you say so, from its own session or this one.

## The shape

| | Down the link | Decided on each machine |
|---|---|---|
| A control message from the network (OSC, tablet, ADM-OSC, plugins) | yes, as the leader dispatched it, once | the follower ignores its own direct copies |
| An edit on the leader's screen, hardware controller, MIDI or MCP | yes, as a tree change | - |
| An edit on the follower's own screen | sent up to the leader, applied there | - |
| Array mutes, snapshot store, Store Complete Config, processing on/off | yes, as a command | - |
| Fade steps, AutomOtion steps, LFO output, tracking results | no | yes, from the same command |
| Audio device, GPU choice, controllers, MIDI inputs, binaural monitoring, role | never | the machine's own |
| Audio patch | only with the backup's switch on | else the machine's own |
| IR, sample and SOFA files | never (compared) | each machine's copy |

While it follows, a processor sends nothing to its targets except a light tablet handshake. Its load is the leader's coalesced stream on one connection, whatever the number of senders.

## The protocols

One definition for all four repositories. Each wire is pinned by bytes captured from the processor and reused as test fixtures in the tablet and Go.dot.

**W1. Pair link (processor to processor, internal).** TCP, length-prefixed OSC (the app's existing TCP framing), on its own port. Every record carries a counter; a record arriving twice is dropped.

| Address | From | Carries |
|---|---|---|
| `/pair/hello` | both | link version, app version, role, UDP port, OSCQuery port, "has sent since launch" |
| `/pair/beat` | leader | every 20 ms |
| `/pair/osc` | leader | one dispatched control message: sender IP, port, transport, bytes |
| `/pair/tree` | both | one encoded tree change |
| `/pair/cmd` | both | a command for state outside the tree |
| `/pair/seat` | leader | the whole live state, in chunks |
| `/pair/summary` | leader | fingerprint, every 0.5 s |
| `/pair/verdict` | follower | in step, show matches, processing, audio device, xruns, CPU, every 0.5 s |
| `/pair/lead`, `/pair/hold` | both | a change of seat and why |

**W2. Pair status and commands (any client; OSC and OSCQuery).** Same names and values as Go.dot's `pair/*` rows.

- Read-only OSCQuery nodes: `/wfs/pair/role` (`none`, `main`, `backup`), `/wfs/pair/state`, `/wfs/pair/linked`, `/wfs/pair/sending`, `/wfs/pair/inStep`, `/wfs/pair/differs`, `/wfs/pair/showMatch`, `/wfs/pair/showDiffers`, `/wfs/pair/peerInStep` (`yes`, `no`, `unknown`), `/wfs/pair/peerDiffers`, `/wfs/pair/alarm`, `/wfs/pair/peer`, plus `/wfs/pair/processing` and `/wfs/pair/peerProcessing`. Booleans are ints 0/1.
- Commands, no arguments: `/wfs/pair/takeOver`, `/wfs/pair/handOver`, `/wfs/pair/keep`, `/wfs/pair/realign`. They belong to the machine: a follower accepts them directly and they are never sent down the link. Sent to both, only the machine they apply to acts; the other refuses (`not-holding`, `not-sending`). `keep` applies to both of two mains: the one whose role is backup waits 400 ms, in which the main's own `keep` settles it.

**W3. Tablet (remote protocol, still v4, additive).**

- `/remote/pair ,ssiis`: role, state, linked (0/1), in step (1, 0, -1 unknown), alarm sentence. Sent by each processor of a pair after every ping and heartbeat and on a change. An unpaired processor never sends it.
- A following processor keeps ping, pong and heartbeat with each tablet, so the path to the backup is proven before it is needed. It sends no dump, no visualisation, no repeats and no echoes. On takeover it dumps to every connected tablet.
- The tablet sends everything to both processors, with two exceptions: `/remote/pong` and `/remote/heartbeatAck` go to the processor that asked, and a W2 command goes to the processor it names.
- The tablet shows state from the processor that sends. From the other it reads only the handshake and `/remote/pair`. With a backup address set, packets from any other IP are dropped except `/findDevice`.

**W4. Go.dot (authoring protocol).**

- One device, two hosts. Both are show rows; which one leads is runtime state, so a takeover is never a show edit and passes the lock.
- `/godot/cmd/mount/declare` is unchanged on the wire. A declare from either known host no longer rewrites the host: it marks that host as leading.
- New `/godot/cmd/mount/pair ,sssii`: root (`/wfs`), role, peer host, peer port, peer OSCQuery port. Sent by the processor that sends, right after each declare and every 10 s. Go.dot fills the other host if it differs (a show edit, refused when locked) and answers `/godot/paired <id> <outcome>`.
- A following processor never declares.
- Go.dot sends each datagram to both hosts and counts the leader's result. It asks, listens and answers captures at the leader only, and drops reports from the other host.
- An older Go.dot does not know `mount/pair` and answers nothing: the processor says so in its Network tab, and today's single-host rule applies.

**Mixed versions.** New processor with an old tablet or old plugins: they work with the main only; after a takeover the address is retyped by hand. Old processor with new clients: one address, as today.

## WFS-DIY (`d:\dev\WFS_DIY_v1`)

Each stage is one PR against `main`. New code in `Source/Network/Pair/`; queue-level pieces in `spatcore/control/osc/`.

**R0. Unattended running** (no pairing, useful alone) - built
- Launch options, read by `Source/Helpers/LaunchOptions.h`: `--open-last`, `--unattended`, before or after the show. The bare path still works, quoted or not. An option this version does not know is logged and ignored, so `--role=` and `--peer=` (R1) never become part of a path.
- Machine setting `openLastShowAtLaunch` (`Source/AppSettings.h`). No screen control yet: it joins the Redundancy section in R1.
- A launch is unattended when `--unattended` is given, or when it is told to open the last show by itself.
- Unattended, the channel-list question is not put (`ChannelIdentityGate::Context::unattended`): the show stays closed, the log says why. A question left open would also cancel every later load.
- Unattended, a saved audio device that is not there is tried again after 3, 6, 12, 24, 48 and 96 s (`MainComponent::openSavedAudioDevice`). An attended launch tries once, as before. The tries end for good as soon as a device is open or the operator asks for the Audio Interface window.
- Unattended, a show whose folder is not there yet (a disk or a share that mounts late) is looked for again on the same schedule (`WFSDIYApplication::openLaunchShow`). The launch's own show is left out when another one was opened meanwhile.
- Processing switched on while the device was still missing starts its engine when a later try opens the device (it used to read ON and stay silent).
- A second launch with `--unattended` that names a show is not asked either, and leaves a show that is playing alone. On macOS a show opened from the Finder with the app closed is not replaced by the last show.
- Null check on `getPrimaryDisplay()` in the `MainComponent` constructor.
- README: "Starting with nobody at the screen", with the login item for each system.
- Left as they are, after reading the code: the two "Audio Processing Active" prompts (quit, and a second launch naming a show) guard a running show and their unanswered state keeps it playing; the import-failed alert only follows a file the operator chose.
- Checks: self-test `WFS_TEST_LAUNCH_OPTIONS=1`; `tools/validation/control-replay/unattended_check.py`.

**R1. Pair settings, link, seat** (W1 hello, beat, lead, hold, ask) - built
- `Source/Network/Pair/`: `PairSeat.h` (the rules, pure), `PairLink.h` (the TCP connection, the framing of `spatcore/control/osc/OSCTCPReceiver.cpp`), `PairManager.h` (settings, hello, beats, timeout, commands).
- As built on the wire: `/pair/hello ,issiiii` (link version, 2 since beta 79: main and backup are updated together; app version, role, sending, fresh, UDP port, OSCQuery port); `/pair/beat ,ii` every 20 ms both ways; `/pair/lead ,s` and `/pair/hold ,s` when a machine starts or stops sending; `/pair/ask ,s` with `hold` or `lead` for an operator's command on the other machine.
- "Fresh" is a machine that has not been linked and has applied nothing since launch: it follows one that is at work. A main that restarts follows its backup; two that were both at work stay two mains until an operator chooses.
- Settings in `WFS-DIY.settings`: `pairRole`, `pairPeers`, `pairPort`, `pairTimeoutMs`, `pairTakePatch`. Launch options over them: `--role=`, `--peer=`, `--link-port=`, `--link-timeout=` (seconds).
- Screen: `Source/gui/RedundancyPanel.h` (the section on the Network tab and the banner), the seat in the status bar. The command button is a long press and shows the one command that fits the seat. Texts in `redundancy.*` of the 17 language files.
- A main may name its backup's address (the same `pairPeers`): it then takes a connection from that address only. Addresses are IPv4 in numbers, never names.
- A change of timeout or of the patch switch does not break the link; a change of role, address or port does, and the machine keeps what it has done since launch (it does not come back fresh).
- **Nothing depends on the seat yet.** The section is hidden unless a role is set on that computer (or `pairShowPanel=1`), so that a release before R6 cannot look like a protection.
- Checks: self-test `WFS_TEST_PAIR=1` (32 seat rules); `tools/validation/control-replay/pair_check.py` (the app as backup and as main against a stand-in peer, 8 cases); `WFS_TEST_PAIR_COMMAND=<takeOver|handOver|keep>@<ms>` gives a command without the screen.

**R1, after the first real pair (2026-12-29): the link does not depend on the message thread.**
- Found with a Mac mini as main and a PC as backup. The hello and the beats came from each machine's message thread, so a machine opening its show said hello too late and was given up on, and a window laid out for a second was a link lost: the pair ended as two mains.
- The hello is said by the link's thread the moment a connection is made; the beats by the link's writer, every 20 ms. `/pair/beat ,iii`: counter, sending, milliseconds since this machine's message thread last ran.
- The link is lost when nothing at all arrives for the timeout: the computer or the network is gone. A machine that is there and acts on nothing (its message thread held up) keeps its seat; the other one logs it after 3 s. **Nothing takes over by itself from a machine that is only busy**: it may be opening a show, and it acts on everything that waited in its queue when it comes back. An operator can take over. (An alarm on the screen for it is still to do, with W2.)
- At a takeover the gate opens from the last moment the other machine's message thread ran, less the 500 ms of R3.
- A break that the link mends at once is not a machine lost. The backup dials once more (150 ms) before it tells of the end and the main waits for it (300 ms); the seats stay while the new connection's hello is waited for, once, for two seconds. A command given meanwhile is refused. The leader goes on streaming on the new connection; what it acted on while there was none never reaches the follower, which says so in its log. **R5 must realign after a mended break.**
- The hello still carries 0 for both ports: `setOwnPorts` is to be called when R7 needs them.
- Checks: `pair_check.py` cases `busy` (message thread held, as main and as backup: beats, hello during the hold), `stalled` (a leader that acts on nothing, then dies), `mend` (a break with the app as a main that follows), the break in `follow`; the real pair above.

**R2. Gate and hold** - built
- Gate (`Source/Network/Pair/PairGate.h`, in front of `OSCIngestQueue::push` for UDP, TCP and the ADM-OSC ports): closed while the machine FOLLOWS. What arrives is kept in a ring (8192 datagrams, 8 MB, the link's timeout + 15 s: a leader held up for a while may be gone when it stops). Let through: `/remote/pong`, `/remote/heartbeatAck`, `/remote/disconnect`, `/wfs/pair/*`. Of a bundle, the `/wfs/pair/` commands in it are acted on and the rest is kept (since the audit of 2026-12-31; before, none of it was).
- Hold: on whenever the machine does not SEND (following, or a backup waiting). One switch in `OSCConnection::send`, so no path gets round it; `OSCManager` also stops early where it would build something for nothing (rate limiter, dumps, repeats, visualisation, map, Go.dot declare). Let out: `/remote/ping`, `/remote/heartbeat`, `/remote/disconnect`, `/findDevice`.
- A backup that WAITS (it has never seen its main) holds with its gate open: it acts on what it is sent, as a processor alone would, and says nothing. Its state is replaced by the main's when they link (R5).
- A tablet that answers a holding machine's ping is connected to it and gets no dump. It gets one when the hold ends.
- When the machine stops following, the gate opens on what was held since: the last frame heard from the other machine when the link was lost; otherwise the moment the other machine's `/pair/ask`, `/pair/hold` or `/pair/lead` arrived, or the moment of the operator's command. Older datagrams are left out: they were the other machine's to act on.
- When the hold ends: Go.dot is declared to at once, and every connected tablet gets the whole state 200 to 700 ms later, after what the gate let by was applied.
- An export to QLab or Go.dot asked on a machine that holds is not sent, and the status bar says so (`redundancy.messages.exportHeld`).
- The boundary of a change of seat was a moment in time in this stage; R3 makes it a place in the stream.
- Checks: self-test `WFS_TEST_PAIR=1` (45 checks, the gate's included); `pair_check.py` cases `gate` (app as backup, with a show, a tablet and a controller) and `hold` (app as main).

**R3. Stream of network commands** (W1 osc) - built
- As built on the wire: `/pair/osc ,isiiib` (counter, sender's address, sender's port, the port it arrived on, transport 0 UDP / 1 TCP, the bytes of the message or bundle). `Source/Network/Pair/PairStream.h`.
- Leader: each item that controls the show, as it leaves the ingest queue (merged already) and once it has passed the source filter, goes down the link before it is acted on. Only while linked and `leading`. Not sent: the tablets' handshake and requests (`/remote/*` except `/remote/pad/`), Go.dot's answers, `/findDevice`, `/wfs/pair/*`. A bundle goes whole when anything in it controls the show.
- Follower: records are read on the link's thread and go through an ingest queue of their own, with the same merging rules, into the same dispatch as a message from the network, without this machine's source filter (the leader's passed it).
- The counter goes up by one for each record. A record seen already is dropped; a jump is counted and said in the log. Records that never came are mended by the show check (R5), not here.
- **What the stream brings leaves the gate's ring.** When a record comes, the follower takes its own copy of that message out of the ring (the first with the same bytes from the same address), with what the same address sent before it. A record that comes before its copy is remembered for 300 ms, and the copy is dropped when it arrives.
- A controller that runs on one of the two computers is seen under a loopback address there and under a network address by the other machine: for matching a record to its copy, every address of this computer is one sender, and a record from a loopback address is taken as the leader's.
- **Takeover, as a place in the stream.** The gate opens from 500 ms before the moment the machine stops following: by then what the stream brought is out of the ring, so what is left in that window is what the leader was never seen to act on. Records still waiting to be acted on go first (the gate stays closed until they have), then the ring, then what arrives.
- **A machine that begins to follow does not act on what still waited in its own queue.** Those items go to its ring, and the new leader's stream brings them: acted on in both places, steps and commands would be applied twice.
- **The link never makes the caller wait, and never loses a frame for want of room.** Frames are left for a writer thread of the link's own. The socket does not block (JUCE makes it so for the reading side), so the writer offers what is left again until all of it is taken. A link whose other end takes nothing for 3 s, or with 8 MB waiting, is closed and made again.
- The banner is shown 300 ms after the seat changes: showing it lays the whole window out again, and a backup that takes over acts on what it held back first.
- 2026-12-29, the user: the tabs squashed by the banner's height each time it came were "very strange" to see. The banner now lives in the status bar, left of the seat (`StatusBar::setPairStrip`): the alarm sentence (the whole of it as a tooltip when the bar is short of room) and its buttons. Nothing above it moves. Less obvious, by the user's choice.
- Known limits:
  - Two controllers that write the same value within the half second before a takeover can leave the older of the two in place until the next message.
  - A message the leader's queue dropped under a flood is acted on by the follower at a takeover and not by the leader.
  - The link trusts its other end: records skip this machine's source filter. A main that uses the source filter should name its backup's address (`pairPeers`), or anyone who reaches the link's port and says the right hello can send it control messages.
- Checks: self-test `WFS_TEST_PAIR=1` (87 checks); `pair_check.py` cases `follow` (app as backup under a stand-in that streams), `lead` (app as main, the records it sends, 1500 large ones whole and in order) and `stall` (a backup that stops reading does not hold the main up).

**R4. Stream of local edits, both ways** (W1 tree, cmd, file) - built, as follows
- `Source/Network/Pair/PairTreeMirror.h` listens to the state tree and hands on each local change of a property. `/pair/tree ,ib`: counter, a batch of changes (kept up to 20 ms or 32 kB, and sent before any record of the stream, so the order holds). The counter is the stream's: one order for everything a machine sends.
- A change names its node by type and `id` at each step down from the root (the permanent number of a channel, a band, a target), or by its place among the nodes of that type when it has no id. Two shows whose channels are in another order agree on the channel.
- Both ways: the leader's edits go down, the follower's go up, while the pair is linked with one machine sending. Two mains exchange nothing.
- Not sent: what comes from the network (`Pair::NetworkWriteScope`, set for the whole of a dispatched message, in `ScopedIncomingProtocol`, in every deferred write of the OSC handlers (`runInArrivalOrder`, `applyParamBatch`, their `callAsync`s) and around a fade's steps) or from the other machine (`PeerWriteScope`); tracking and AutomOtion steps (their origin tags); the computer's own rows (`TreeMirror::isOfThisComputer`, which also refuses them on arrival).
- **The tree's shape is not mirrored**: a channel added, removed, moved or renumbered rebuilds the audio engine. The machine where it happens says in its log that the other is out of step; an edit for a node the other machine does not have is refused there and said. R5 carries the shape.
- `/pair/cmd ,is...` for what is not in the tree: `arrayMute <array> <0/1>`; `flags <bits>` (Solo Reverbs, Mute Pre, Mute Post, Solo Effects, read from their atomics every 5 ms whoever set them); `otomo <effects> <what> <channel number>` (a transport asked at the screen or a controller, once per asking: `AutomOtionProcessor::onTransportAsked`; never a movement an audio trigger starts); `store <files>` (the other machine stores its own show, from its own state).
- `/pair/file ,issb`: `put` or `delete`, the path inside the show's folder, the file packed (zlib). Snapshots only (`snapshots/…xml`): stored, updated, scope edited, deleted. The receiver takes nothing outside its own show's `snapshots` folder.
- All of it goes through the follower's `pairIngestQueue` as the stream's records do, so everything is acted on in the order it was sent.
- **A show's files read into the state are not edits** (`Pair::ShowLoadScope` in every `load…Config` and `import…Config` of `WFSFileManager`): a backup that opens its own copy must not put its saved values on the main's live ones. The machine says in its log that the two are out of step. R5 carries a show opened on the leader.
- How many channels there are (`inputChannels`, `outputChannels`, `reverbChannels`, `effectChannels`) is the tree's shape, as a node's `id` is: told, never sent, refused on arrival.
- Only plain values travel (a number, a switch, a text): `juce::var` reads an array of as many elements as nine bytes announce.
- **A datagram with one of the link's own addresses (`/pair/…`) is never streamed**, and on the follower the mirror's frames are known by where they came from in the queue, not by their address: a packet sent to the main's OSC port cannot stand for the main's word.
- The mirror's frames are barriers in the follower's queue, as a start is: a value that came before a command is acted on before it.
- Not carried yet: the sampler's touches from a controller on one machine only; the Stream Deck's own picture of the mute and solo switches on the machine that is told; processing (R6).
- **For R5 to carry at the seat**, since nothing sends them when the link comes up: the array mutes, the four mute and solo switches, movements under way. And after a mended break, after a show opened on either machine, and when two edits of one value crossed.
- Checks: self-test `WFS_TEST_PAIR=1` (99 checks); `pair_check.py` case `mirror` (four runs: properties as main and as backup, what is beside the tree as main and as backup; `WFS_TEST_PAIR_LOCAL` does at the screen what no message can); the real pair, edits made on the PC as follower and as leader.

*The survey this was built from, and the plan's first wording:*
- Surveyed 2026-12-29 (WFS-DIY `f1ba286f`), before any code. What it changes in the lines below:
  - **The origin tag cannot tell a network write from a local one.** Only sliders are tagged UI; dials, buttons, combos, text fields, joysticks, map drags and undo write with no tag, and so do the deferred writes of the OSC handlers (`callAsync`, `runInArrivalOrder`, the queued updates, fade steps). The mirror needs a marker of its own for "this write comes from a message of the stream": set around every deferred write of `OSCManager`, as `ScopedIncomingProtocol` already is for most of them.
  - A mirrored write that the follower also makes by itself is harmless (same value, set twice); a missed one is a divergence. So the filter is there for the volume, not for correctness: when in doubt, mirror.
  - The root tree is one object, modified in place by loads (`getState()`), so one listener holds.
  - Not to mirror (this computer's): `AudioPatch` (but for the patch switch), `IO` `algorithmDSP` / `runDSP` / the controller devices / `ProjectFolder`, `Master` `algorithmDeviceId` / `gpuPipelineDepth`, the reverb and effects GPU devices and worker threads, `Network` `networkInterface` / `networkCurrentIP` / the ports, `Tracking` `trackingPsnInterface`, the whole `Binaural` node, `UI`, each input's `lightpadZoneId` and `inputSolo`.
  - Written at a high rate with nobody acting: fade steps and input AutomOtion (50 Hz), tracking (60 Hz). All three are each machine's own from the same command, and must be left out.
  - Beside the tree, to carry as commands: array mutes, reverb Mute Pre / Mute Post / Solo Reverbs and Solo Effects (atomics in `MainComponent`), AutomOtion start / stop / pause from the screen (the `otomo*` verbs exist over OSC), the sampler's touches, processing (R6).
  - Files: snapshot store / update / delete / scope edit, Store Complete Config and the per-tab stores.
- `PairTreeMirror`: a root-tree listener using JUCE's `ValueTreeSynchroniser` encoding and `applyChange`. It skips changes made inside a network dispatch, changes from the peer, derived writes and machine rows.
- Tree changes travel by place in two trees kept identical by the seat. Anything that names a channel from outside (commands, the seat's cross-checks, messages to controllers) goes by its permanent number: inputs, outputs and effects all have one since beta77.
- Origin audit first: tag fade steps (`Source/Network/OSCParameterRamper.h`) and LFO writers with `OriginTagScope`; AutomOtion, tracking, hardware and file loads are tagged already.
- Commands for `ArrayMuteState`, solo, snapshot store, Store Complete Config.

**R5. Seat, show check, in step** (W1 seat, summary, verdict) - the seat built, as follows
- `/pair/seat ,iiiisb`: counter, part, parts, bits (the ten array mutes, and the four mute and solo switches from bit 16), the show folder's name, the bytes. The leader's whole state tree as a show file's XML, packed (the fixture show: 138 kB of text, 5 kB packed), in parts of 1 MB. `Source/Network/Pair/PairShow.h`, pure.
- **The follower asks; the leader does not send of its own accord when the link comes up.** A follower that is opening its show gets to the leader's hello late, and takes nothing the leader sends before it has. So the one that follows asks (`/pair/cmd realign <why>`) the moment it finds itself following a linked leader. The leader also sends 500 ms after its own show's shape changed or a show's files were opened on it.
- **An ask that brought no show is asked again**, 2 s apart five times, then every 30 s. The leader's link thread drops a command while the leader's own message thread has not yet taken its seat (it was opening its show when the link came up), and counts it all the same, so the follower sees no gap. Any whole show that arrives ends the waiting.
- The follower takes it, in its turn among the records:
  - the same channels, of the same kinds, in the same order (`sameLayout`): only what differs is written, value by value. In step, nothing is written and the log says so. A part whose pieces differ (bands, shapes, presets) is replaced, and the reload funnel is called for it.
  - other channels: the show goes through **the app's own way of opening one**. It is written as its six section files by the app's own save, from a state nothing listens to, into a temporary folder, and read back by `loadCompleteConfigFromFolder`: the same section-by-section merge as `loadCompleteConfig`, which keeps every node of the tree in place. Then `handleConfigReloaded`, which rebuilds the engine and stops processing as after any change of the channel counts. (`replaceState` swaps the tree's branches for new ones, and the tabs hold on to the old: the Map would draw the old show's stage.)
    - The merge keeps what a file does not say, so once the channels are the same the rest is made the same value by value (`applyDifferences` again).
    - **A backup that keeps its own patch takes no patch from those files** (`loadCompleteConfigFromFolder (folder, false)`). The channel lists carry each patch row with its channel, by number; a patch read from a file lands by position, and with a channel removed on the main every channel after it took its neighbour's hardware input.
    - A take that fails after a part of it was applied still goes through `handleConfigReloaded` (the channel counts are in the tree), says why, and asks for the show again, twice at most.
    - **This computer's own show files are left as they were**, and its system config is not auto-saved (`WFSFileManager::holdAutoSaves`) until the show is stored, here or by the leader's Store for a folder of the same name. The system config saved alone at exit put the leader's channel list beside this folder's `inputs.xml`: a project that refuses to open at the next unattended launch.
  - the root of the tree and its sections are never swapped for copies, whatever the other computer's show has more or less of them (two versions of the app): a section it has more is added, one it has not is left.
  - what is the computer's stays (`TreeMirror::isOfThisComputer`), but for the patch itself (`patchData`, `rows`, `cols`) when the backup is set to take the main's; what its own device opened stays its own.
  - then the array mutes and the switches.
- The follower asks for it (2 s apart at most): records of the stream missing, a break mended, an edit that found no place, a part of a show that did not come, its own show's shape changed or a show opened on it.
- **Show check, by the folder's name.** The leader says its show folder's name with every seat, snapshot list and store. A follower whose folder has another name says so once, takes no snapshot file, stores nothing, and stops auto-saving its system config: another show's folder is never written into.
- Snapshot files: after a seat the leader lists them with a fingerprint each (`/pair/cmd snapshots`); the follower asks for the ones it lacks or holds differently (`want`), and they come as `/pair/file`. Snapshots that are only on the follower are counted in its log and left.
- **A mirror frame (edits, a command, a show) is applied a turn of the message loop later, and what comes out of the pair's queue meanwhile waits behind it** (`OSCManager::dispatchPairItem`). A record's handler puts its write off, and works out which channel it means when it is dispatched: a show taken whole must come after the writes of the records before it, and before the records after it are looked at.
- A replaced part, and a channel this computer did not have, never carry the other computer's own rows.
- `/pair/file` says the sender's show folder too (`,isssb`), so the check holds for a follower's files going up as well.
- The leader keeps each snapshot file's fingerprint while the file is what it was, sends the files asked for one per timer tick, and the follower looks at its lists once for the files that come together.
- **In step: the summary and the verdict** (`Source/Network/Pair/PairDigest.h`, `MainComponent::pollPairStep`), on `feature/redundancy-in-step`.
  - `/pair/summary ,iiis` + pairs: for how long the leader's show has been at rest (ms), the array mutes and the four switches (the seat's bits), its processing, its show folder's name, then a name and a number (hex text) for each section of its show. Every 0.5 s, beside the counted records: one that is lost is the next one.
  - `/pair/verdict ,iisiisii`: in step (1, 0, -1 not known), the show folders have the same name, what differs, the follower's audio engine runs, its device is open, the device's name, its dropouts, its load in percent. Every 0.5 s.
  - The numbers: one for each child of the tree's root. A node's own values count whatever their order, its children in order (the order of the channels). **A value counts as what it is worth**: whole numbers exactly, the others as a float, so that 1, 1.0, the text `1.0` of a show file and a slider's `0.100000001` are one value on both computers. A Mac and a PC come to the same numbers (the real pair).
  - Left out: the computer's own rows and parts (as for the mirror and the seat), and what a tracker writes while the show's tracking is on: the offset (`inputOffsetX/Y/Z`) and the rotation (`inputRotation`) of an input whose `inputTrackingActive` is on (`Digest::isATrackersValue`; each computer has its own tracker input). The input's own position is the show's and counts. A change to what is left out is not a change either: it does not end the show's rest.
  - What was found is said for 30 s at most: with no comparison since (the show never at rest, a show asked for that has not come, a leader that says nothing), neither "same show" nor "differs" is said, and the log says what is in the way.
  - The cluster LFO presets are made on first use (an OSCQuery client browsing, the assistant's interface); a pair makes them when it links, or the computer that has them would differ for ever from the one that has not. The seat puts a section's parts in the leader's order by moving them, never by replacing them.
  - One number is kept for each channel; only the channel a value changed in is worked out again, and nothing while the show moves.
  - **Compared only at rest**: the leader's show for 700 ms, the follower's for 700 ms, nothing waiting in the follower's queue, no show asked for and not yet come. A difference seen twice in a row is said (`Pair: this computer's show differs from the other one's: Inputs`) and the leader's show is asked for, once for the sections that differ, and again after five minutes if they still do; never more than once in 30 s. The show mends what it can; what it cannot stays said (a movement paused on one computer only: each processor rewrites its own pause latch).
  - A show that never comes to rest is said after 30 s, with the last value that moved. `WFS_TEST_PAIR_COUNTED=1` logs every change that counts.
  - The media files (`ir/`, `samples/`, `sofa/`): the leader lists them by name and size (`/pair/cmd media <folder> <path|size>...`) after every show it sends and when they change; each computer lists its own on a thread of its own, every 15 s while linked and at once when another show's folder is opened (4000 at most, the first in name order). The follower says which of the leader's it lacks or holds at another size; they are not fetched (R9). A missing media file makes the verdict "differs: media files (n)".
  - On screen: the Redundancy line says "same show" or "differs: ..." after "linked to", on both computers (`PairText::step`; `redundancy.step.*` in English and the eight full-tier files). `Pair::Status` carries `inStep`, `differs`, `showMatch`, `peerInStep`, `peerDiffers`, `peerProcessing` for R7's nodes.
- Not done: the follower's files are not stored at a seat (they are when the leader stores); a banner for a difference that stays (with R7's alarm for a leader that acts on nothing); the root's own `version` is in no section's number; a name that reads as a number counts as that number ("007" is 7).
- A snapshot path is refused when a step of it is a name Windows reads as a device (`COM1.xml`), and is told with `snapshots/` as the app writes it, whatever the folder's capitals on disk.
- Checks: self-test `WFS_TEST_PAIR=1` (122 checks); `pair_check.py` case `seat` (five runs: as main, as backup, as a backup that keeps its own patch, as a backup stopped at its own screen); the real pair, with a value moved on the main before the backup is started, and a main restarted while the backup carries the show.

*The plan's first wording:*
- The leader sends its live tree (what `WFSFileManager::exportCompleteConfig` writes, `WFSFileManager.cpp:847`) plus array mutes, tablet selections and running fades.
- The follower writes only what differs, so audio is not interrupted when the layout is the same; a layout change goes through `handleConfigReloaded`. Its files are set aside in `backups/` first.
- Snapshot files compared by hash and sent when they differ. Media files compared and the difference said.
- Two mismatched summaries in a row mark "differs" and realign.

**R6. Processing follows the main** - built, as follows
- `/pair/cmd processing <0/1>` from the leader whenever its processing changes, whoever changed it (the button, a controller, a change of the channel counts that stops it): `MainComponent::pollPairProcessing` looks at the flag from the timer. The follower makes the request the Start button makes, or its Stop.
- It is part of the seat (bit 20): a backup that links to a main that is processing starts by itself, and a restarted main that follows starts with the backup that carries the show. Applied after everything else of the seat, since a show taken whole stops processing.
- A refusal is said up the link: 2.5 s after a start asked by the leader, a follower whose engine is not running sends `/pair/cmd processingRefused <why>` (`no audio device is open`, or `the audio engine did not start`), and both logs say so.
- **Not sent up.** A start or a stop at the follower's own screen stays its own and is said in its log: the backup's button must not be able to stop the main.
- **And it stands against the shows the follower takes** (`pairProcessingKeptHere`): an operator who stopped the backup to patch it is not started again by the next seat, which would close the patch window under the hand. The leader's next change of processing, or a new link, puts the two together again. To confirm with the user.
- What travels is what the operator asked for (`processingEnabled`), not whether the engine runs: a main switched on with no audio device open has its backup processing. To confirm with the user.
- A start whose engine did not prepare now puts the System Config button back to OFF (`startAudioEngine`); left saying ON, the next start, the operator's or the leader's, did nothing.
- A backup that has never seen its main starts nothing by itself, as before. The choice of CPU or GPU stays the machine's (`algorithmDSP` and the compute devices are rows of the computer).
- Checks: `pair_check.py` case `processing` (with no audio device: the refusal; with `--device`: the engine really starts and stops, as main and as backup); the real pair, with the Mac started processing.

*The plan's first wording:*
- Start and stop travel as commands and are part of the seat. A refusal is said up the link. CPU/GPU choice stays the machine's.

**R7. The processor's half of W2, W3 and W4** - built, as follows
- **Each computer tells the other where it takes its control messages**: `/pair/ports ,sii` (the IPv4 of the network interface chosen in the Network tab, the UDP port, the OSCQuery port), beside the counted records, when the link is made, when it changes and every 5 s (`Pair::Manager::setOwnPorts`). An address that does not read is replaced by the link's own. The link may run on a cable of its own: the controllers need the other address.
- **W2**, `/wfs/pair/*` over OSCQuery (`OSCQueryServer::buildTree`, values from `MainComponent::pairValuesForControllers`, pushed to listeners when they change):
  - read-only: `role`, `state`, `linked`, `sending`, `peer`, `inStep`, `differs`, `showMatch`, `showDiffers` (what the one that follows found), `peerInStep`, `peerDiffers`, `peerShowMatch`, `peerShowDiffers` (`yes`, `no`, `unknown`: what the one that follows told the one that leads), `alarm`, `processing`, `peerProcessing`. Booleans are ints. A processor with no role has them too: `role` none, `sending` 1.
  - "In step" is the live state; "show match" is the show itself: the folder's name and the media files. Go.dot's two words, kept apart here too (the verdict carries both: `/pair/verdict ,iisiisiis`, the last text is what differs between the two shows).
  - commands, no argument (`TYPE` `I`): `/wfs/pair/takeOver`, `handOver`, `keep`, `realign`, over OSC past the source filter. They do what the buttons do and are refused where the buttons would be (the log says by whom and why). They pass a closed gate, are never streamed and do not count as this machine having acted on its show.
    - **A controller sends its command to both computers.** The one it is for acts and the seats change; the other one's copy, a few milliseconds behind, would then find itself in the seat the command applies to and undo it. So a command that arrives within a second of a change of seat is refused (`Manager::getSeatChangedMs`). A command whose first argument is 0 is the release of a button and does nothing. Alone or inside a bundle, the same.
    - The leader sends its show once a second at most, whoever asks (`pairSeatSentMs`); refusals are said a few times, then once every two seconds.
  - `pair_get_status` for an assistant: the same names and values. No tool takes over or hands over.
- **W3**, `/remote/pair ,ssiis` (role, state, linked, in step 1/0/-1, alarm): after every `/remote/ping` and `/remote/heartbeat`, and at once to every connected tablet when any of it changes; never from a processor with no role. It is one of the few things a machine that holds still says (`sendsWhileHolding`). "Still 4" entry in `RemoteProtocol.h`.
- **W4**, `/godot/cmd/mount/pair ,sssii` ("/wfs", role, the other processor's host, UDP port, OSCQuery port): from the processor that sends, after each declare, when it changes and every 10 s; never from one that holds, and not before the other is known. `/godot/paired <id> <outcome>` is taken and said. A Go.dot that answers the declare and says nothing of the pair (three answer times over) is said once to be an older one, which works with the processor that declares; one that is not running at all is not judged. The other processor is only named once it has said where it takes its control messages: never by the link's own address, which may be a cable between the two.
- **Alarms**: `peerStalled` (the other computer is there and acts on nothing for 3 s) and `differs` (the two do not hold the same show, for 5 s: longer than the show that mends most differences takes). Both show the banner, go to the tablets and are `/wfs/pair/alarm`. Two texts in the 17 language files.
- **Realign** button: in the Redundancy section while one leads the other, and on the banner beside the `differs` alarm. The leader sends its show; the follower asks for it.
- QLab: every QLab row of the Network tab now gets its own network patch number (`QLabCueSequence::withPatch`; they all got the first row's).
- **QLab and a pair: nothing to build.** A QLab network patch can hold several IP targets (the user, 2026-12-29), so one patch names both processors and each cue goes to both: no cue is doubled, and no second patch number is needed in WFS-DIY. The processor that follows holds its copy and acts on the main's.
- Checks: `pair_check.py` cases `w2`, `w3`, `w4` (a stand-in Go.dot that knows of pairs, and one that does not).

*The plan's first wording:*
- W2: nodes in `Source/Network/OSCQueryServer.cpp`, commands in `OSCMessageRouter.cpp` and `OSCManager`. One MCP read tool for the status; no takeover over MCP.
- W3: `/remote/pair` beside `sendRemotePing` and `sendRemoteHeartbeat` (`OSCManager.cpp:5583, 5599`); no dump from `onRemoteConnected` (`:5675`) while following; "Still 4" entry in `Source/Network/RemoteProtocol.h`.
- W4: `pairMessage` and the `/godot/paired` answer in `Source/Network/GoDotProtocol.h`; sent from `declareToGoDot` (`OSCManager.cpp:7192`) and the 10 s timer (`:1603`). With two Go.dot rows, a capture is complete when one has answered every chunk (check the present behaviour first).
- QLab: export each cue for two network patches; fix each QLab row using the first row's patch number (`OSCManager.cpp:6944`).
- Mocks: pair cases in `tools/validation/control-replay/remote_tablet_mock.py`.

**The second seat (2026-12-29, the user): the computer that follows is a second place to work from**
- Edits at its screen already go up to the one that sends (R4). What was refused there was writing cues into QLab and Go.dot, with "do it on the other computer". Now it is passed on: `/pair/cmd export <what> <show folder> ...` (`snapshot <name>`, `loadCue <name>`, `samplerSet <input> <set> <name>`, `lfoPreset <cluster> <preset> <name>`), from the four request callbacks (`MainComponent::pairPassExportUp`).
- The computer that sends writes the cue itself (`pairExportForTheOther`), with its own state and files, through the very callbacks its own buttons use: QLab and Go.dot still have one talker, and Go.dot needs no change for it. A snapshot's cues are built from the snapshot's file, which went up when it was stored at the follower (the file is sent before the request, and the two share one queue); from the file's own scope.
- Not written, and said: a snapshot from a show folder of another name; a snapshot the sender does not have.
- For 30 s after a request, whatever the sender's status line says (started, done, refused by QLab) is said on the follower's too (`/pair/cmd say <text>`, `StatusBar::onTemporaryMessage`). The follower's own line first says that it asked.
- A backup that waits for a main it has never seen has nobody to ask, and still says "do it on the other computer".
- Check: `pair_check.py` case `export` (a stand-in Go.dot; as main and as backup).
- QLab itself needs nothing for a pair: one network patch there takes both processors as targets (the user).

**The press layer (2026-12-29, the user): what is pressed is dimmed and boxed, at this computer first**
- The user's idea for two seats: a control held at one seat is not available at the other, and shows there with a box. Then: do it for the local user too, as the confirmation of a press or a touch. That makes one mechanism of it: a layer over the window that knows which control is pressed, by the component, with nothing asked of the tabs.
- Built: `Source/gui/PressLayer.h`, a child of `MainComponent` over everything, which takes no press itself. It hears every press through `Desktop::addGlobalMouseListener` (one box per mouse or finger), finds the control (a JUCE widget, whole, from any of its parts; or a component with nothing inside it and smaller than 8 % of the window, so the Map, the EQ curves and the patch matrix take none), dims it and boxes it until the press ends, then lets it fade over 180 ms. The box stays while a combo box has its list open and while a field is typed in, and follows Tab from field to field. A control that is switched off, a label that only shows text and a scroll bar take none. Hidden, and its timer stopped, when nothing is pressed.
- The main window only: not the Map in its own window, dialogs, menus. Not shown: a change by a hardware controller or the keyboard.
- The wheel (the user, same day): the control under the pointer is boxed until half a second after the wheel's last turn, but only one whose value the wheel changes. Nothing tells that of a component from outside, so such a control says it: the property `wheelChangesValue` (`PressLayer::wheelChangesValue`), set by `WfsSliderBase`, `WfsRangeSlider` and the five dials, taken back by `WfsAutoCenterSlider`; a JUCE slider is asked `isScrollWheelEnabled`.
- Linked fields (the user, same day): what a press moves is boxed where it shows, not dimmed (it is read while it moves). The layer asks `linkedControls` 30 times a second while anything is pressed in any window of the application; `MainComponent` answers with the position fields of the Inputs tab (`InputsTab::addPositionFieldsMoved`: the offset's while a tracker or a movement has the position, and in the coordinates displayed) for its joystick and Z slider, and for what the Map says it is moving of the input shown (`MapTab::movedOfInput`: a drag of its marker, of a selection it is in, of its cluster's reference or barycentre, a second finger for Z). So a drag on the Map in its own window shows in the Inputs tab, and will at the other seat. (With the Map as a tab there is nothing to box: JUCE keeps only the tab shown in the window.)
- The EQ graphs (the user, same day): a band dragged on a graph boxes its frequency slider and its gain dial, two fingers pinching it or the wheel its Q dial. Within one tab the tab answers itself: a parent of the pressed component that is a `PressLinks` (`gui/PressLinks.h`) is asked, with nothing to register. `OutputsTab`, `ReverbTab` (both graphs) and `EffectsModulePanel` answer for their graph, `InputsTab` for its joystick and Z slider; `linkedControls` is left with what crosses windows (the Map).
- Round controls (the user, same day) are boxed and dimmed with a circle: the property `roundControl`, set by the five dials, the joystick, the help button and the two round buttons of the channel selector.
- Check: `tools/validation/control-replay/press_layer_check.py` (`WFS_TEST_PRESS_LAYER=<folder>`): one control of each kind pressed on every tab by a touch injected inside the app, a PNG of each. JUCE gives a press only to the window that is on top where it lands, and to none behind a locked screen: the app's window stays on top for the run, and behind a lock the layer is handed the component under the finger itself (said in the run; the way through the mouse sources is then not exercised).
- The other seat (built 2026-12-29, `feature/redundancy-seat-presses`):
  - `/pair/presses ,s...` beside the counted records, both ways, whole each time: on a change, every 400 ms while anything is held, and once empty. What is not said again for 1.5 s is let go, and so is everything when the link is lost.
  - A control is its PLACE, `T<tab>|C<channel the tab shows>|P<i:n.i:n...>|K<kind>` (`MainComponent::pressPlaceOf`, `pressControlAt`): the way down from the tab's content, each step "this child of that many", then what kind of control it is and how much is in it. No table of which control edits what. Found again only where the same tab shows the same channel; where one computer has a child the other has not, the counts differ and nothing is shown, never the control beside it.
  - A marker moved on the Map goes by its input, `M|<slot>|<what>`: ringed on the other Map and not to be taken there (`MapTab::setInputsHeldElsewhere`), with the position fields of that input boxed where the Inputs tab shows it.
  - Shown in the other seat's colour (`PressLayer::otherSeatColour`, amber), fields not dimmed. A press on it lands on the layer (`hitTest` true over it and nowhere else) and goes nowhere; the status bar says "Held at the other computer: let go there first." (`redundancy.messages.heldElsewhere`, 17 files).
  - Not held: what a cue, OSC, a tablet or a hardware controller changes. A hold is a matter between two screens.
  - Not done: two people pressing one control in the same tenth of a second both get it; the tab bar and the status bar have no place; nothing for a control in another window.
  - Checks: `press_layer_check.py` (`seat`), `pair_check.py` case `presses` (`WFS_TEST_PAIR_PRESS`), and two real computers each holding its joystick in turn (the Mac and the PC name the Inputs tab's controls alike).
  - After an independent reading (2026-12-29), mended: the order of a tab's children is no place - `toFront` moves a child to the end, so a help card opened on one computer shifted every control made after it and the other computer boxed its neighbour. Each child now carries its number among its siblings (`MainComponent::stampSeatOrder`, the property `seatOrder`): every tab stamped whole when the window is built, a child made later taking the lowest number free. A label typed in was not held (its kind counted the field inside it; only the app's own controls count what is in them now). A press on a marker held there took the next marker along (it takes nothing now). A caret left in a field held it for ever (a field is said held for 8 s after its last change, `PressLayer::heldForTheOtherSeat`). The layer took presses on whatever lay over a held control (it asks the window what is on top). A control switched off here when first named was never boxed once switched on. A marker frame that does not read held input 1. What the Map moves is worked out once for all inputs (`MapTab::movingNow`), not once for each.
  - Left as it is: two people who take one control within a tenth of a second both keep it for that gesture; an input held there still moves here with a selection or a cluster it is in.

**A real pair against a real Go.dot (2026-12-29, Go.dot's branch `feature/wfs-pair`, its PR #4)**
- Go.dot's half is built: one device with two hosts, every message to both, the one that declares leads, `mount.pair` answered `/godot/paired` (its namespace draft 208).
- Run with the Mac mini as main, this PC as backup and a served Go.dot on this PC (`godot_farm.py` in the session's scratchpad). The backup's half passes with nothing standing in: the main killed, the backup declares from the device's second host under Go.dot's show lock, leads there with nothing of the show moved, and its `mount/pair` is answered.
- The main's half could not run: the Mac's development build is refused the local network by macOS (every send after the first two fails `errno 65`, "No route to host"), so its `mount/pair` never left and the second host was written in Go.dot by hand. Not a fault of the pair: a build macOS has not been told to allow. A released, signed app asks once. To run it, allow the build on the Mac (Privacy & Security > Local Network), or use two computers that are not Macs.
- What it showed missing, and added (`fix/godot-pair-told`): the session log says once when Go.dot is told of the pair (and only when the datagram left), and says when a target cannot be sent to, with the system's reason and, on macOS, where to allow the app. `OSCConnection::getLastSendError`.
- `pair_check.py`'s `w4` case cannot see this: its stand-in Go.dot is on the same computer.

**Found on the way (2026-12-29): a good connection dropped for "no hello"** (`Pair::Manager::timerCallback`, on `feature/redundancy-motion`)
- A connection that says no hello within two seconds is not the other computer and is dropped. The check asked whether the message thread had ACTED on a hello. A computer held for two seconds just as the link was made (the update check and the audio devices being listed at launch; a show being opened) had the hello waiting in its queue, and JUCE calls the timers that became due during a hold before the messages that arrived during it: the good connection was dropped, and the backup linked a second or two late. Seen as one run in three of the `mirror` case failing. Now the link's thread notes the hello as it arrives (`helloArrivedOn`).
- `Link::readFrames` says why a connection ended, each way it can; it said nothing, which is why this took an hour.
- Check: `pair_check.py` case `busy`, "late hello" (fails on the build before). `WFS_TEST_PAIR_STALL` now holds the thread in a message of its own, as a show does, not inside a timer's callback.

**R8, the part that is built: movements by the time that really passed** (`Source/Helpers/ControlClock.h`)
- The LFOs, AutomOtion, the speed limit, the effects' movements and the cluster LFOs were stepped by a fixed 20 ms at each control tick. The tick comes from a 5 ms timer counted by four: late when the message thread is busy, and not exact on any computer, nor the same on two. A movement of ten seconds took longer than ten, and a main and a backup that started it together ended it apart.
- `ControlClock::advance` gives each tick the time since the last one. At most 100 ms at once, the rest owed to the next ticks, so that a stall is caught up over a few ticks and never becomes one jump of the source; more than 2 s owed is a computer that slept, and is dropped. `OSCParameterRamper` has stepped fades that way since it was found stretching them.
- Check: self-test `WFS_TEST_PAIR=1`, the four "ticks" lines.
- Not done: identical one-shot messages from two senders within 100 ms (a show setting and its switch on the Network tab); the seat carrying the LFO phases, the random seeds and the sampler's round-robin, without which a backup that links during an LFO runs it from another phase.

*The plan's first wording:*

**R8. Doubled senders and matching motion**
- Optional show setting: identical one-shot bytes from a different sender within 100 ms are dropped and counted (`OSCIngestQueue`). Covers two QLab machines and two Go.dot both sending, whose copies differ only by source IP.
- AutomOtion and LFO ticks on wall-clock time (`Source/Automation/AutomOtionProcessor.h`, `ClustersTab.h:2963`); the seat carries LFO phases, random seeds and the sampler round-robin.

**R9. Fetch missing media from the main** (optional, on a button)

## Tablet (`D:\dev\WFS_DIY_remote`, branch `master`)

**T1. One sender** (no change in behaviour, can ship alone) - built
- `sendPacket(context, bytes, target)` in `OSCfunctions.kt` replaces the load, validate, socket and send block of the 30 senders. Targets: both (default), the processor that asked (`sendOscPong` `:2020`, `sendOscHeartbeatAck` `:2139`), one named processor.
- The fan-out sits below `OscThrottleManager`, which is keyed by address and id.
- As built: `sendOscPacket(context, bytes, target)` and `sendOscPacketTo(bytes, ip, port)`; `OscTarget` has every processor and the one that asked, the named one comes with T2. Check: `OscPacketSenderTest`; the refactor removed only the 30 load-check-socket blocks.

**T2 to T4, as built** (`19fd93c` on `feature/two-processors`)
- One difference from the plan below: the processor that is not shown has no connection state of its own in `OscService`. Everything the service knew stays about the processor that is SHOWN; a hook in front of the parser (`startOscServer`'s `onDatagram`, `OscService.routeDatagram`) decides what is read. Of the other processor the handshake is answered there, straight to its address (`PairProtocol.standbyAnswer`), and `/remote/pair` is taken from both.
- `PairProtocol.kt`, pure: the decoder, `ProcessorSelector` (which one is shown, the clock passed in) and `fittingPairCommands`.
  - The one shown stays while it says it sends. When it says it holds, or is no longer heard, and the other one sends, the other one is shown.
  - A main that died: the backup says `alone`, and the main has been quiet for more than 2.5 s (it speaks every 2 s): the backup is shown then, not after the 6 s timeout.
  - Two that both send and are both heard: the one shown stays.
  - A processor that says nothing of a pair for 1.5 s counts as one that sends (no role, or an older WFS-DIY).
- On a change of the one shown: what was learned of the other is dropped as for a connection to another desktop, and the new one is sent `/remote/disconnect`, so that it shakes hands again and sends its whole state, whatever the takeover's own dump did.
- A filter is at the processing loop, not at the receive thread: the queue holds each datagram with its sender.
- The strip: a dot and the seat words for each, the one shown in bold, the alarm, and Take over / Make this the main / Realign with a confirmation. Hand over is not offered (Take over on the other one is the same).
- After review: anything a processor sends counts as hearing it (two computers that cannot see each other no longer trade places on one lost heartbeat); a lost `/remote/disconnect` at the change is recovered by the heartbeat handler's nudge; addresses are compared as the system writes them; each processor is called by the role it says, not by its place in the settings.
- Known: the backup's own dump at a takeover is never used (it is dropped while the main is still shown, then asked for again), so the new state shows 1 to 3.5 s after the backup starts sending; the strip says "heard" of a backup whose pings arrive even if the tablet's pongs do not reach it.
- Not done: the quick start, the version bump (with the release), a run on a tablet.

*The plan's first wording:*

**T2. Two processors**
- Backup IP: prefs (`MainActivity.kt:56-59, 242-258`), field in `NetworkTab.kt` with blank allowed (`isValidIpAddress`, `OSCfunctions.kt:2005`).
- Receive loop keeps the sender (`OSCfunctions.kt:1900`) and filters as W3 says, before the 4096-packet queue.
- A link class with two instances in `OscService.kt` for the per-processor state: connection state, version, last heartbeat, timeout job, nudge, pings without heartbeat, not-hearing flag. Ping, heartbeat and disconnect callbacks receive the processor.

**T3. Who is shown**
- `PairProtocol.kt`: the `/remote/pair` decoder and a pure leader-selection class with the clock passed in, on the pattern of `VisRefreshWatchdog`. The callback goes in the seven parser places.
- On a change of shown processor: reset the displayed state (extend the reset in `restartOscServer`, `OscService.kt:1448-1474`, to inventory, parameters and dump tracking), request a resync, re-key the Visualisation watchdog (`VisualisationTab.kt:106`).
- Tests: `PairProtocolTest`, a leader-selection test, a captured-bytes test like `MapProtocolDesktopBytesTest`.

**T4. Screen, texts, release**
- A strip between `MainActivity.kt:1000` and `:1002`, only when a backup IP is set: two dots, the seat words, the alarm, and the buttons with the confirmation dialog of `SettingsTab.kt:41-85`. No tab index changes.
- `en.json`, `fr.json`; "Still v4" entry after `OSCfunctions.kt:98`; `docs/osc-reference.md`, user guide, quick start; version bump.

## Go.dot (`D:\dev\go.dot`)

**G1. Decisions and rows**
- A new section in `docs/godot-namespace-draft-0.1.md`; `docs/godot-authoring-protocol-0.1.md` §3, §4.5, §7.1 and the §8 bullet.
- `docs/parameters/godot-parameters.csv`: show rows for the second host, port and query port; a runtime row for the host that leads. Regenerate the schema header, plain CSV and `show.rng`.

**G2. Model and sender**
- `src/wfg/engine/tree/Mount.h/.cpp`: the fields; the leader held in `MountTable` by mount id; one helper for the address to read from.
- `tree/TreeCommands.cpp`: read the rows, IPv4 check on the second host.
- `tree/MountSender.h/.cpp`: second address in `Destination`, `destinationFor`, `deliver` (result from the leader's send) and `queueQuery` (leader only).

**G3. Declare and `mount.pair`**
- `tree/AuthoringCommands.h/.cpp`: a declare from either known host sets the leader without a show edit; the new command; answers to the leader. The handler gets access to `MountTable`.
- `Console.cpp`: the four registration sites, both hosts in the allowed list and the heard rule (`:9323-9406`). `tree/HeardBox.h`: drop the other host's reports.

**G4. Read from the leader**
- `cue/Runner.cpp`, `cue/OscJob.h`: take the read address when asking, not from the copy in the job.
- `tree/MountProbe.cpp`: re-key silence and in-flight questions when the leader changes.
- `tree/DiscoveryCommands.cpp` (discovering the backup must not move the host), `tree/PresetCommands.cpp:222-228`, `tree/ParameterTree.cpp` (publish the runtime row).

**G5. Screen, tests, guides**
- `client/model/Devices.h/.cpp`, `client/ui/ShowSettingsWindow.cpp`: both hosts and which leads.
- A new blackbox with two mock processors and one mount; cases in `authoring.py` and `redundancy_failover.py`; unit cases in `AuthoringTests`, `NetworkCueTests`, `MountTests`, `OscQueryTests`, `VerifiedCueTests`, `ShowSettingsUiTests`.
- Both Try It Out guides, the authoring guide §4, §10, §11, the README.

## Plugins (`d:\dev\WFS_DIY_v1\Plugin`)

**PL1, as built**
- `ConnectionSettings::backupHost` (empty: one processor), a "Backup host (optional)" field in the Master's editor, saved with the DAW project. A name or an address with the main's ports; `host:oscPort:httpPort` gives it its own (the test uses that).
- A second `OscTransport`: every move the rate limiter lets out goes to both. One rate limiter: the two get the same values at the same time.
- **One OSCQuery connection, to the processor that sends**, not two. `MasterProcessor::PairWatcher` asks `/wfs/pair/sending` of the one it listens to every 2 s; when that one says 0 or does not answer, and the other one says 1, the connection moves there (`moveFeedbackTo`): the app is told the OSC port that side's moves leave from, the Tracks are subscribed again and their values fetched. A processor with no such node (no role, or an older WFS-DIY) is one that sends.
- A main that does not answer when Connect is pressed, with a backup that does: the backup is listened to from the start.
- The status reads "Connected (the main sends)" or "Connected (the backup sends)". Tracks and the bridge are unchanged.
- Check: `WFSPluginLinkTest`, block "Two processors": a move reaches both; a hand over, a hand back and the main going away each move the values' source; a pair of plain processors stays on the first.
- After review: the backup's moves leave from the SAME port as the main's (`OscTransport::connectSharing`), so that either processor knows them for the plugin's own and does not report them back, whichever leads (two ports made the plugin's moves echo for the two seconds after a hand over); a reply is read with the depth limit every other reply has; a connection that is still being made is not taken for one that was lost, and the one listened to is asked first; no answer in time is not "no such node"; a disconnect during a change of source does not wait for it.
- Not done: a try in a DAW; the editor by eye (one row more in the same window, which in the ADM-OSC profile may push the status log into the logo strip); the plugins' version and release; Connect still looks the backup's name up on the message thread.

*The plan's first wording:*

**PL1. Two hosts in the Master**
- A second host and port set in `Source/Master/MasterProcessor.h:61-65`, the editor (`MasterEditor.cpp:196-208`) and the saved state.
- Two OSC transports (`Source/Shared/OscTransport.cpp`), every move to both, a "last sent" record per destination (`Source/Shared/RateLimiter.cpp`).
- Two OSCQuery clients; feedback is taken from the one whose `/wfs/pair/sending` is 1. Tracks and the bridge do not change. A plugins release.

## Not in this plan

- Automatic audio changeover, a build without a GUI, a shared floating IP address, matching the two interfaces' latency.

## Verification

- **WFS-DIY self-test** `WFS_TEST_PAIR=1`: record round trip, ring replay, difference-apply of a seat, fingerprint ignoring machine rows.
- **Control-replay driver** `tools/validation/control-replay/pair_check.py` with a mock peer:
  - app as backup under a mock main: stream applied once, direct UDP ignored, handshake only to the tablet mock, takeover within the timeout, ring replayed;
  - app as main over a mock backup: each item sent once, local edits sent, seat on connect, verdict shown.
- **Tablet**: JVM tests of T3, then the tablet against the two desktop mocks.
- **Go.dot**: its blackbox with two mock processors; existing pair and mount tests stay green.
- **Wire fixtures**: bytes of `/remote/pair` and `/godot/cmd/mount/pair` captured from the processor, checked in the tablet's and Go.dot's tests.
- **Real pair on the farm**: dev box as main, Mac mini or NUC as backup. Three senders flood both; kill the main or pull its cable; compare both saved XML after a scripted show; launch the NUC with no display.
- **By hand with you**: audio changeover while listening, the tablet on both processors, plugins in a DAW, Go.dot with a locked show through a takeover.

## Order of work

1. Started after v1.0.0beta77 (PRs #34 to #38 merged, the output and effects panels in). R0 and T1 touch nothing shared and go first.
2. R1 to R6: the pair works, controllers still point at the main.
3. R7: the processor speaks W2, W3 and W4. From here the three others can be done in any order: T2 to T4, PL1, G1 to G5.
4. R8, R9.

One PR at a time per repository (Mac runners). Releases follow the usual flow: app and plugins together when PL1 ships, tablet on its own tag.
