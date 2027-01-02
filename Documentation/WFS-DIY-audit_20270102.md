# WFS-DIY: audit of the GPU code and the head trackers (2027-01-02)

`main` @ `be840c2` (v1.0.0beta79), spatcore @ `98b8a49`, `ThirdParty/headtracker` (headtracker_v1) @ `612f6ed`. Follows `WFS-DIY-audit_20261231.md` and covers two areas which that audit lists as not covered: the Metal, HIP and CUDA code beyond its host side, and the webcam head tracker. **Nothing in the code was changed by the audit itself;** what has been fixed since is under Status, in section 1.

- **GPU:** the kernels and backends of the five families (WFS input buffer, output buffer, IR convolution, FDN, SDN) for CUDA, HIP and Metal, with the host state and the loading of the vendor plugins.
- **Head trackers:** the webcam plugin (`tools/headtrack`), the app's side of both trackers, and the `ThirdParty/headtracker` submodule: the library for the USB dongle and the firmware of the dongle and of the head unit.

Paths that begin with `spatcore/` or `ThirdParty/headtracker/` are in submodules: those fixes are made in their own repositories.

## 1. Summary

**24 findings: 7 Medium, 17 Low. No Critical, no High.** All are older than the changes of beta79. Five are about the GPU code, nineteen about the head trackers. A head tracker acts on the binaural monitoring only, never on the speakers, and that keeps its findings at Medium or below.

What matters most:

- **The GPU kernels compute the right thing.** The CUDA kernels were run on the processor: WFS, output buffer and IR agree with an independent model, FDN and SDN with the CPU reverbs bit for bit, but for one case. The HIP and Metal kernels match the CUDA ones line by line. No GPU was used.
- **That one case is the SDN reverb (gpu-D1), and the CPU version has it too.** When the path between two nodes changes to or from a long delay (over about 14 m at scale 4, or 57 m at scale 1), two blocks of the reverb are wrong by an error 12 to 18 dB below the signal.
- **The webcam tracker exaggerates head turns (headtrack-D1).** A turn of 30 degrees reads as 39, one of 40 as 65, and from 45 on it says 90. Every turn also leaks into the pitch.
- **An unplugged webcam does not come back (headtrack-D2), and a webcam that sends no pictures can hold up the whole app (headtrack-D3).**
- **The USB head unit can turn seven times too far after a standby (headtrack-D5)**, until it is switched off. This hits only units whose sensor clock is within 0.5 % of nominal.
- **The USB tracker freezes for about 0.1 s every second (headtrack-D6)**, by design of its radio, and no document says so.

Security findings are not in this file. They are reported to the maintainer separately.

### Status: what has been fixed since

2027-01-02, branch `fix/audit-2027-01-02` in the app, in spatcore and in headtracker_v1. **All 24 are fixed**, gpu-D2 by another cure than the one proposed. What changed for a user is in the change log. **The firmware (headtrack-D5, D6, D9, D10, D11, D19) runs on the dongle and two head units since 2027-01-02:** the pause of D6 is gone and the battery field of D9 is empty. D5, D10, D11 and D19 were not provoked on the units. The same session led to firmware 0.3, with a stronger radio link (see the change log).

- **Decided by the maintainer, headtrack-D4:** the face tracked so far, and the largest one after it has been gone for a second.
- **Taken as suggested:** headtrack-D6, headtrack-D7 (2 s), gpu-D2 (measured first).
- **The AMD plugin for Windows was built again** (`tools/windows/prebuilt/wfs_hip.dll`, which the release copies) and tried on a Radeon 780M under Windows 11: seven smoke tests, and the 20 offline renders of before bit for bit, as on Linux.
- **The fixes were read again** the same day by a reader who had not written them. The serious one: on Windows an unplugged webcam would still not have been opened again, because OpenCV's `read()` says true with its last picture when DirectShow has none. Fixed, and the made-up camera of the test now behaves like that. Left as it is: a camera is known by its number only, so with a second camera connected that one can be opened in its place. The log names the number.
- **And a third time.** Two more, both fixed: on Linux, where the driver waits ten seconds for a picture, a webcam without one held its thread for 40 s at each try, longer than the app gives that thread to end when it quits; and on macOS and Linux a signal during the wait for a dongle that takes no data counted as a lost link.
- **gpu-D2, measured** with `tools/gpu-first-block.cpp` (new) at 32 x 32 and 64 x 64 channels, 16 and 32 reverb nodes. On an NVIDIA card no first block takes more than 2 ms. On an Apple M4 Pro they take up to 12 ms. Neither needs a warm-up with a cushion of 20 ms. On a Radeon 780M the output buffer's first block took 22 ms at 64 x 64, and a warm-up changed nothing: it waited for the GPU to clear 800 MB, which `hipMemset` only queues. Waited for in `prepare()` and `reset()`, it takes 9 ms. Those are Linux's numbers; under Windows it went from 8 to 3 ms at 32 x 32, from 22 to 11 at 48 x 48 and from 40 to 22 at 64 x 64, a size this chip cannot run there in any case (12 ms for a block of 5).
- **gpu-D1:** both copies, with a test that compares with a sweep of one sample at a time. Five to eighteen dB below the signal before, 90 dB now. Found on the way and not changed: a path at the end of its ring (57 m at scale 1, 14 m at scale 4) makes the sweep one sample long for as long as it is there, and the GPU then computes the nodes in step. With 32 nodes that took 22 ms a block on the Radeon and 26 on the M4 Pro, where a block of 256 lasts 5.
- **headtrack-D1:** yaw and pitch as proposed. The made-up head reads 11, 22, 32, 42 and 61 degrees for 10, 20, 30, 40 and 60, and a pitch between -3.5 and +1.1.
- **headtrack-D2 and D3:** a thread of its own opens, closes and reopens the camera. It keeps the zero of a camera that was only unplugged.
- **headtrack-D5:** a gap between two samples starts the measurement again, and a rate more than 10 % off is not taken.
- **headtrack-D6:** a window of 6 ms at most for each receiver that is known (one for two whose beacons are close together), and the long one to find others: every 10 s when the head is at rest, after a minute if it never is. A receiver that is new waits that long for its first command.
- **headtrack-D8:** two threads, one on a computer with fewer than 8 logical cores.
- **headtrack-D15:** also for paths of more than 260 letters.
- **New checks:** `tools/headtrack/test-headtrack-parts.cpp` (angles, whose face, a camera that goes), `host/tests/test_listen.cpp` in headtracker_v1 (when the unit listens, its sample rate), two in spatcore's tests.
- **Not tried by hand:** a real webcam and real people, listening, and the new firmware together with the app.

## 2. Order of work

### Decisions for the maintainer

| | Question | Suggestion |
|---|---|---|
| headtrack-D4 | Two people are in the picture. Whose head counts? | The one tracked so far. After that face is lost for about a second, the largest one. |
| headtrack-D6 | How much of the stream may the head unit give up to listen to the dongle? | Listen for a few ms at the moment the beacon is expected, and search with the long window only when beacons are missed. |
| headtrack-D7 | Set Zero is pressed while no face is seen. | Forget it after 2 s, as the USB tracker does. |
| gpu-D2 | Warm up every GPU family at prepare, as the SDN does? | Measure the first block on a real GPU first. Do it only where it is longer than the cushion. |

### Fixes that do harm when made alone

- **headtrack-D2 without headtrack-D3.** Once the app notices a dead camera it tries to open it again and again, and every try runs on the message thread. Move opening and closing off that thread first.
- **gpu-D1 in one copy only.** The bound is written twice, in `SdnHostConfig.h` and in `ReverbSDNAlgorithm.h`. Changing one makes the CPU and GPU reverbs differ.
- **headtrack-D1, yaw only.** The pitch formula needs the corrected yaw. Changing the yaw alone leaves the false pitch.
- **headtrack-D6, a shorter window without following the beacons.** The head unit then misses most of them and goes to standby after 15 s.

### Order

1. gpu-D1: one line in each of the two copies, with a test.
2. headtrack-D3, then headtrack-D2.
3. headtrack-D1, then headtrack-D4 once decided.
4. The firmware in one release: headtrack-D5, D6, D9, D10, D11, D19.
5. The rest.

## 3. High

None.

## 4. Medium

| ID | Since | Where | Issue |
|---|---|---|---|
| headtrack-D1 | older | `tools/headtrack/src/FaceTracker.h:166` | The webcam tracker exaggerates head turns (40 degrees reads 65, 45 reads 90), and a turn also shows as looking down |
| headtrack-D2 | older | `tools/headtrack/src/Capture.h:122` | A webcam that is unplugged and plugged in again is not picked up until another source is chosen and then the webcam again |
| headtrack-D3 | older; gap in s5-audio-5 | `Source/MainComponent.cpp:25499` | A webcam that opens but sends no pictures blocks the app's message thread for seconds at each try, for as long as it is selected |
| headtrack-D4 | older | `tools/headtrack/src/FaceTracker.h:77` | With two people in view, the tracked head changes from one to the other |
| headtrack-D5 | older | `ThirdParty/headtracker/firmware/app_head/src/main.c:276` | After a standby the head unit can set its fusion to a far too low rate, and turns are then several times too large until it is switched off |
| headtrack-D6 | older | `ThirdParty/headtracker/firmware/app_head/src/radio.c:184` | The head unit sends nothing for about 110 ms in every 1.1 s, so the head position stands still and then jumps |
| gpu-D1 | older | `spatcore/gpu/SdnHostConfig.h:248`, `spatcore/reverb/ReverbSDNAlgorithm.h:276` | SDN reverb, CPU and GPU: while a long path changes, nodes read echoes that other nodes have already overwritten |

## 5. Low

| ID | Since | Where | Issue |
|---|---|---|---|
| headtrack-D7 | older | `Source/DSP/CameraHeadTrackerSource.h:77` | Set Zero pressed while no face is seen takes effect later, at whatever pose the face comes back with |
| headtrack-D8 | older | `tools/headtrack/src/FaceTracker.h:73` | The webcam tracker uses every core, and a camera that refuses 640x480 multiplies its cost |
| headtrack-D9 | older | `ThirdParty/headtracker/firmware/app_head/src/main.c:510` | The battery voltage in the app's log is a radio counter |
| headtrack-D10 | older | `ThirdParty/headtracker/firmware/app_dongle/src/usb_io.c:272` | After the computer has slept, the dongle may stay silent until it is plugged in again |
| headtrack-D11 | older | `ThirdParty/headtracker/firmware/app_head/src/main.c:446` | A fusion reset or a standby can change the fusion state in the middle of an update, and one reset command is carried out several times |
| headtrack-D12 | older | `Source/DSP/UsbDongleClient.h:206` | A dongle with another protocol version is opened again and again, with a warning in the log each time |
| headtrack-D13 | older | `Source/DSP/UsbDongleClient.h:71` | After a short break of the dongle, the "link down" of the break can land on the new connection |
| headtrack-D14 | older | `ThirdParty/headtracker/host/libheadtracker/src/transport.cpp:631` | macOS and Linux: writing to a dongle that takes no data spins without end, and quitting then hangs |
| headtrack-D15 | older | `spatcore/gpu/PlatformDynLib.h:91`, `tools/headtrack/src/HeadTrackPlugin.cpp:54` | Windows: installed under a path with characters outside the system's code page, neither the webcam tracker nor the GPU plugins load |
| headtrack-D16 | older | `Source/DSP/CameraHeadTrackerSource.h:183` | The log says that the webcam plugin was "not found" when it was found and could not be loaded |
| headtrack-D17 | older | `tools/headtrack/src/Capture.h:80` | Stopping the webcam can, very rarely, wait for ever |
| headtrack-D18 | older | `tools/headtrack/src/FaceTracker.h:90` | An error other than OpenCV's own on a tracker thread ends the app |
| headtrack-D19 | older | `ThirdParty/headtracker/firmware/app_dongle/src/trackers.c:106` | Three small firmware defects: loss count after a restart, red light, start of the clock |
| gpu-D2 | older | `spatcore/gpu/CudaObBackend.cpp:372` and the other backends | Only the SDN, and the output buffer on CUDA, warm the GPU up before the first block |
| gpu-D3 | older | `spatcore/reverb/ReverbIRAlgorithmGPU.h:244` | GPU IR reverb: an impulse response with a higher sampling rate than the show is converted without a low-pass filter |
| gpu-D4 | older | `spatcore/gpu/MetalWfsBackend.mm:438` and the other Metal backends | If Metal hands out no command buffer, the GPU returns silence without an error |
| gpu-D5 | older | `spatcore/gpu/MetalObBackend.mm:461` and others | Comments that are no longer true |

## 6. Recent fixes that leave a case open

- **s5-audio-5** (2026-12-26, a failed webcam is retried every 500 ms). The tries now come less and less often. The time is counted from the start of a try, though, so a try that takes 10 s is followed by the next about 6 s later: headtrack-D3.

## 7. Checked and found right

**GPU**

- CUDA kernels run on the processor, the threads and groups in normal and in reverse order:

| Family | Compared with | Result |
|---|---|---|
| WFS input buffer, blocks of 32 and 256 | model in double precision, sources at rest and moving, routes opening and closing | at most 8e-5 off |
| Output buffer, same cases | same | at most 2.7e-4 off, at a peak of about 0.4 |
| IR convolution, blocks of 64 and 1024 | direct convolution | at most 4e-6 off, at a peak of 14.5 |
| FDN, 48 and 96 kHz | the CPU reverb | identical |
| SDN, both kernels, 3, 8 and 16 nodes | the CPU reverb | identical |
| SDN, 24 nodes and more, with long paths | the CPU reverb | differs: gpu-D1 |

- The five Metal kernels match the CUDA ones token for token, apart from the language. The HIP backends compile the same kernel text as CUDA.
- Metal: group sizes against the device's limit, barriers, order of the encoders, parameters per dispatch, and ARC, which the five files now use.
- The work groups of the IR kernel on CUDA and HIP are checked against what the device allows.
- The delay ring of the WFS kernel is never read where it is being written; the output ring wraps once only; the exchange of double buffers and the barrier of the host's work pool hold.
- NaN does not reach the kernels: the inputs are cleaned before.
- The entry points of the vendor plugins are exported on Windows, and the objects that they create are deleted on the same heap as long as both use the shared runtime, which the build script forces.

**Head trackers**

- The frame parser, its checksum and its buffers; the stabiliser and its refusal of values that are not finite; the change from the tracker's axes to the app's.
- The app refuses webcam angles that are not finite before they reach the filters.
- The texts that macOS shows when it asks for the camera are there.
- The source is a setting of each computer: in a pair it is not mirrored.
- The installer script checks the hash of the OpenCV package.

## 8. What was run, and what was not

One reader, without a second reader to disprove the findings. Everything ran on Linux, on copies.

| Check | Result |
|---|---|
| CUDA kernels on the processor | Section 7 |
| `FaceTracker`'s own angle function with a made-up face at known angles | headtrack-D1 |
| `Capture.h` with a made-up camera: unplugged; 9959 starts and stops in 40 s | headtrack-D2; no hang, see headtrack-D17 |
| Webcam plugin | Builds against OpenCV 4.6. The app ships 4.10 |
| The YuNet model in OpenCV 4.10 through Python: two faces, time per picture | headtrack-D4, D8 |
| `htk_tests` and `htk_fusion_tests` of the head tracker, under the address sanitizer | Pass |
| The head unit's fusion and its rate measurement, with made-up sensor times | headtrack-D5 |

**Could not be run without the hardware:**

- **GPU:** no NVIDIA, AMD or Apple GPU. The kernels were not compiled by NVRTC, hipRTC or Metal, and their speed, the length of the first block and the behaviour of the drivers were not measured.
- **Mac and Windows:** everything on them comes from reading.
- **A webcam:** no real camera, and no real person who turns the head. Headtrack-D1 is geometry on a made-up face; the real model's points at large angles can differ.
- **The USB dongle and head unit:** the firmware was read, not compiled or run.

**Also not done:** the app itself and spatcore's own tests were not built. The copied library `vqf.cpp` in the firmware was not read, only used. In the SDN, a second move during a crossfade starts again from the old delay, on the CPU and on the GPU alike. Whether that clicks while a node is dragged was not measured, and it is not counted as a finding.

## 9. Details

### Medium

#### headtrack-D1: The webcam tracker exaggerates head turns, and a turn also shows as looking down

`tools/headtrack/src/FaceTracker.h:166-170`. Since: older.

- **Mechanism:** Yaw is the sideways offset of the nose divided by the distance between the eyes, put through an arcsine. That distance itself shrinks when the head turns (by the cosine of the angle), so the ratio grows with the tangent, not the sine. The pitch uses the same divisor, so a turn makes the nose seem lower. The comment at line 107 and the README say "axes decoupled by construction".
- **Trigger:** Any turn beyond about 20 degrees.
- **Check:** The real function, a made-up face that fits its own constants, 600 mm from the camera:

| True yaw | 10 | 20 | 30 | 40 | 45 | 60 |
|---|---|---|---|---|---|---|
| Yaw read | 11.2 | 23.6 | 39.0 | 65.0 | 90 | 90 |
| Pitch read (true: 0) | -4.5 | -7.9 | -14.3 | -25.5 | -34.2 | -90 |

  A pitch of -20, +20 and +30 degrees alone reads -17.8, 21.2 and 38.5. Yaw 40 together with pitch 20 reads yaw 90. Set Zero takes away only the -3.4 that it reads straight ahead.
- **Fix:** Yaw as the arctangent of the ratio. Then multiply the vertical ratio by the cosine of that yaw before the pitch is taken. In a copy of the formulas this gives yaw 11.0, 21.8, 32.2, 42.2, 47.1 and 61.2 for the row above, and a pitch between -3.5 and +1.1.
- **Before fixing:** Yaw and pitch together stay approximate: yaw 30 with pitch 20 then reads 40.6 and 28.3 (now 59.2 and 13.7). Correct the comment and the README, which promise more. An operator who is used to the present gain will find the turns smaller.
- **Not verified:** The points that the real model gives on a face turned by more than 30 degrees.

#### headtrack-D2: A webcam that is unplugged and plugged in again is not picked up

`tools/headtrack/src/Capture.h:122-129`, `Source/MainComponent.cpp:25489`. Since: older.

- **Mechanism:** The reader retries a dead device every 5 ms for ever and tells nobody. The app binds a source again only while no source is active, and the camera source stays active. The comment counts on "the app's staleness timeout": it makes the pose invalid and does not reopen the camera.
- **Trigger:** The webcam's cable comes out, or its hub is reset.
- **Check:** `Capture.h` with a made-up camera: 3 s after the unplugging the consumer still waits, and nothing has been reported. The app's side is by reading.
- **Fix:** After about 2 s without a picture, let the source count as lost, stop it, and let the existing retry open it again.
- **Before fixing:** headtrack-D3 first. The binaural renderer holds a pointer to the active source: release the source through `HeadTrackerManager` and hand the renderer the new one, as the present code does on a change. The plugin's interface has no "lost" message; the app can use the time of the last pose, which also comes when no face is seen. Set Zero is lost with the restart.
- **Not verified:** Some drivers give the same device back after a short break. That was not tried with a real camera.

#### headtrack-D3: A webcam that opens but sends no pictures blocks the message thread at each try

`Source/MainComponent.cpp:25499`, `:25509-25512`, `tools/headtrack/src/Capture.h:57`. Since: older; gap in s5-audio-5.

- **Mechanism:** The camera is opened, and its first picture read, on the message thread. OpenCV waits up to 10 s for a picture on Linux. The pause between tries grows to 16 s at most, but it counts from before the try. The 5 ms timer that moves sources and updates the delays is on the same thread, and so is the screen.
- **Trigger:** The webcam is selected, and another program holds it, or it is a virtual camera without a picture, or its driver hangs.
- **Check:** By reading, with the time limit in OpenCV's source (`cap_v4l.cpp`). `Capture::stop()` waits for the reader thread, so choosing another source can block for as long.
- **Fix:** Open and close on a worker thread, and bind the source when it reports success. At the least, count the pause from the end of the try.
- **Before fixing:** Counting from the end only makes the blocks rarer. Moving it to a thread needs a "starting" state, so that a change of source in the meantime, or quitting, does not leave a camera open. On macOS, check which thread may ask for the camera permission.
- **Not verified:** The waiting times of Media Foundation, DirectShow and AVFoundation.

#### headtrack-D4: With two people in view, the tracked head changes from one to the other

`tools/headtrack/src/FaceTracker.h:77-78`. Since: older.

- **Mechanism:** Each picture is judged alone, and its most confident face wins.
- **Trigger:** Somebody stands beside or behind the operator. The score tends to fall when a face turns away, so the change would come when the operator turns.
- **Check:** The same model and thresholds in OpenCV 4.10, a picture with the same face twice (one mirrored) and some camera noise: 4 changes in 150 pictures, 2.5 s at 60 per second. The scores were 0.88 and 0.89.
- **Fix:** Keep the face nearest to the last one. Choose anew (the largest) only after it has been lost for about a second.
- **Before fixing:** The smoothing in the app keeps its history over a change of face. Start it again when a new face is chosen, or the head glides from one person to the other.
- **Not verified:** Two real people, and how the score falls with a turn.

#### headtrack-D5: After a standby the head unit can set its fusion to a far too low rate

`ThirdParty/headtracker/firmware/app_head/src/main.c:276-300`. Since: older.

- **Mechanism:** The unit measures the sensor's rate over 4096 samples and corrects the fusion once, if the rate is more than 0.5 % off. If the first measurement is within 0.5 %, the correction stays available. In standby the sensor stops. The first interval after it is the whole standby, and it is counted in the sum. The result is far too low, is taken as a correction, and no second one follows.
- **Trigger:** A head unit with a clock close to nominal stays on while the dongle has no power for more than 15 s (the computer is switched off), and then goes on.
- **Check:** The real fusion code with made-up times. Sensor at 416.50 Hz and a standby of 60 s: the fusion is set to 58.65 Hz, and a turn of 90 degrees reads 638. Without the standby it reads 90.0. A sensor at 431.56 Hz, the author's first unit, is corrected in the first 10 s and is not affected (89.9).
- **Fix:** Start the measurement again on resume (`odr_sum_us`, `odr_n`, `odr_have_prev`), and refuse a correction of more than about 10 %.
- **Before fixing:** Do both. The reset belongs in the fusion thread, because `enter_active()` runs in another one; an interval longer than a few sample periods can serve as the sign. The refusal alone leaves the unit uncorrected for that window, which is harmless.
- **Not verified:** On a real unit. How many units are within 0.5 % is not known.

#### headtrack-D6: The head unit sends nothing for about 110 ms in every 1.1 s

`ThirdParty/headtracker/firmware/app_head/src/radio.c:156`, `:184-225`, `main.c:586-594`, `firmware/common/radio/htk_radio.h:23-25`. Since: older.

- **Mechanism:** To hear the dongle's beacon the unit stops sending for a 110 ms window, every 1000 ms. Samples in that time are dropped. That is about 10 % of them, in one piece. The app calls a tracker stale only after 150 ms, so it holds the last position, then jumps.
- **Trigger:** Always. It can be heard when the head is moving: at 100 degrees per second the jump is 11 degrees.
- **Check:** By reading. `docs/PROTOCOL.md` describes the listening but not its effect, and speaks of losses of a fraction of a percent. `PRD.md` asks for 200 Hz sustained (P2) and less than 1 % loss.
- **Fix:** The beacon is regular: after the first one, listen only for a few ms around the next that is due. Go back to the long window when two or three are missed.
- **Before fixing:** The commands for the head unit come in the beacons, and a command is repeated in 30 of them on the understanding that one window falls in 3 s. Keep the rate of listening. Several dongles each send their own beacons: a window that follows one misses the commands of the others, so open the long window now and then. Allow for the drift of both clocks over the second.
- **Not verified:** On a real unit. Bridging the gap in the app from the last turning rate was not tried.

#### gpu-D1: While a long path of the SDN reverb changes, nodes read echoes that have already been overwritten

`spatcore/gpu/SdnHostConfig.h:246-249`, `spatcore/reverb/ReverbSDNAlgorithm.h:274-277`. Since: older.

- **Mechanism:** The nodes are computed side by side for as many samples as no node can read what another writes. The limit for a delay D is the smaller of D and 8192 - D. During a crossfade both the old and the new delay are read, and the code puts the shorter one in both places. The second place needs the longer one.
- **Trigger:** A path between two nodes changes to or from a delay above 8192 minus the block, 7936 samples at 256. With the limit at 8191 samples that is every path longer than about 57 m at scale 1, or 14 m at scale 4 (48 kHz; half of that at 96 kHz), whenever a node or the scale is moved.
- **Check:** Both kernels and the CPU code on the processor: 24 nodes, 48 kHz, blocks of 256. The version that goes sample by sample is right. The version side by side, CPU and GPU alike, is wrong for the length of the crossfade: the error is 18 dB and then 12 dB below the signal in two blocks, and its tail starts at -43 dB. Another order of the nodes gives another result, so on a real GPU, and on the CPU with several threads, the result also differs from run to run. With the fix below all versions are identical.
- **Fix:** In both places: `c = min (c, min (min (old, target), MAX_DELAY_SAMPLES - max (old, target)))`. The kernels stay as they are.
- **Before fixing:** Change both copies together, and their comments, which say that "the shorter is live". Blocks are cut smaller during such a crossfade, down to one sample at the limit of 8191, which is already so for a path at rest there. On a GPU every piece is a launch, so time it with a large room. Add a test case with a path that changes to 8191 and back; whether a present test has one was not checked.
- **Not verified:** On a real GPU. The result was not listened to.

### Low

#### headtrack-D7: Set Zero pressed while no face is seen takes effect later

`Source/DSP/CameraHeadTrackerSource.h:77`, `:256`. Since: older.

- **Mechanism:** The request waits for the next valid pose, without a limit. The USB source drops it after 2 s, and its comment explains why.
- **Trigger:** Set Zero is pressed with the face out of view. The first pose on return becomes "straight ahead".
- **Check:** By reading.
- **Fix:** Store the time of the request, as in `UsbHeadTrackerSource.h:85-122`.
- **Before fixing:** Pictures come more slowly than samples from the dongle, and detection can fail for a moment: 2 s is right, less is not.

#### headtrack-D8: The webcam tracker uses every core, and a camera that refuses 640x480 multiplies its cost

`tools/headtrack/src/FaceTracker.h:65-73`. Since: older.

- **Mechanism:** OpenCV spreads the detection over all cores, which the sound threads need too. Pictures are not made smaller when the camera delivers larger ones.
- **Check:** The same model in OpenCV 4.10 on a 4-core server at 2.1 GHz, 30 pictures per second:

| Picture | Threads | Time per picture | Load, in cores |
|---|---|---|---|
| 640x480 | 4 | 15.5 ms | 1.5 |
| 640x480 | 1 | 26.7 ms | 0.8 |
| 1920x1080 | 4 | 106 ms | 2.8, and only 9 pictures per second |
| 1920x1080 | 1 | 187 ms | 1.0, and only 5 pictures per second |

- **Fix:** `cv::setNumThreads (1)` or 2, and scale wide pictures down to 640 before the detection.
- **Before fixing:** On one thread a slow computer may not keep up with 60 pictures per second. Old pictures are dropped, so the delay stays at about one detection. The angles are ratios: scaling does not change them if the proportions are kept.
- **Not verified:** Whether it causes dropouts in a show.

#### headtrack-D9: The battery voltage in the app's log is a radio counter

`ThirdParty/headtracker/firmware/app_head/src/main.c:499-512`, shown by `Source/DSP/UsbDongleClient.h:235`. Since: older.

- **Mechanism:** A "BRING-UP DEBUG" puts the count of listening windows and received packets into `vbat_mV`. The app prints it as volts.
- **Check:** By reading.
- **Fix:** Send 0 ("unknown"), which the app already leaves out.
- **Before fixing:** Keep the counters on the debug console if they are still needed.

#### headtrack-D10: After the computer has slept, the dongle may stay silent

`ThirdParty/headtracker/firmware/app_dongle/src/usb_io.c:229`, `:263-279`. Since: older.

- **Mechanism:** USB suspend sets `usb_configured` to false. Resume is not handled, so it becomes true again only if the computer configures the device anew. Until then every frame is dropped, the answer to the app's greeting too.
- **Trigger:** Sleep and wake, or a system that suspends idle USB devices.
- **Check:** By reading.
- **Fix:** Remember on suspend that the device was configured, and restore that on `USB_DC_RESUME`.
- **Before fixing:** Empty the send ring on suspend, or old samples come out first.
- **Not verified:** On hardware. Many computers reset the port on waking, which hides it.

#### headtrack-D11: A fusion reset or a standby can change the fusion state in the middle of an update

`ThirdParty/headtracker/firmware/app_head/src/main.c:446`, `:534`, `:543`, against `:336`. Since: older.

- **Mechanism:** The main thread has the higher priority and calls the reset, suspend and resume without a lock, while the fusion thread may be in an update. A reset command is also repeated in 30 beacons, and the unit hears about three of them: each one starts the fusion anew, for about 3 s.
- **Trigger:** The app never sends the reset. Standby and resume happen in normal use.
- **Check:** By reading.
- **Fix:** Pass the three as flags to the fusion thread. Give the command a number, and ignore one that was carried out already.
- **Before fixing:** A number in the command changes the protocol. Ignoring the same command for 4 s does without.

#### headtrack-D12: A dongle with another protocol version is opened again and again

`Source/DSP/UsbDongleClient.h:206`, `ThirdParty/headtracker/host/libheadtracker/src/client.cpp:376`. Since: older.

- **Mechanism:** The library ends the session on purpose ("Retrying a version mismatch would just spin"). The app's timer sees that it does not run and opens a new one.
- **Trigger:** An old or a newer dongle, with its port set in the settings file. With automatic search such a dongle is not chosen.
- **Check:** By reading. One warning in the log every 2 s.
- **Fix:** Do not reopen after `Incompatible` until the port setting changes or the device has gone.
- **Before fixing:** A dongle that is updated in place must be found again without a restart of the app.

#### headtrack-D13: The "link down" of a short break can land on the new connection

`Source/DSP/UsbDongleClient.h:71-79`, `Source/DSP/UsbHeadTrackerSource.h:152`. Since: older.

- **Mechanism:** The message is carried out later, on the message thread. By then the reader may be connected again and in `onOrient`. Both then use the smoothing filters at once.
- **Trigger:** A break and a reconnection while the message thread is busy.
- **Check:** By reading. Result: one invalid pose, or a small jump.
- **Fix:** Set a flag that the reader carries out at its next sample. Staleness already covers the time without one.
- **Before fixing:** Publish the invalid pose from one thread only.

#### headtrack-D14: Writing to a dongle that takes no data spins without end

`ThirdParty/headtracker/host/libheadtracker/src/transport.cpp:631-640`. Since: older.

- **Mechanism:** On "try again", and when 0 bytes were taken, the loop goes round at once, without a wait or a limit.
- **Trigger:** macOS and Linux, a dongle that hangs with its buffer full. One core at full load, and the app hangs when it quits.
- **Check:** By reading.
- **Fix:** Wait with `poll()` for at most about 200 ms, then report the link as lost.
- **Before fixing:** Commands are short, so a partial write that is given up must close the port. The next frame would otherwise follow half of one.

#### headtrack-D15: Windows: no webcam tracker and no GPU under some install paths

`spatcore/gpu/PlatformDynLib.h:83`, `:91`, `tools/headtrack/src/HeadTrackPlugin.cpp:54`. Since: older.

- **Mechanism:** The ANSI versions of the Windows functions are used. Characters outside the code page become "?".
- **Trigger:** An installation for one user, whose folder name is, for example, in Greek on a French system.
- **Check:** By reading.
- **Fix:** Use the W functions.
- **Before fixing:** The model's path also goes through OpenCV, which opens it as a narrow string. Read the file in the plugin and use the version of `FaceDetectorYN::create` that takes a buffer, if 4.10 has it.
- **Not verified:** On Windows.

#### headtrack-D16: The log says "not found" when the webcam plugin could not be loaded

`Source/DSP/CameraHeadTrackerSource.h:181-187`. Since: older. Close to build-N4.

- **Mechanism:** Every failure of `openLib` gives the same text. A missing OpenCV library is the likelier cause.
- **Check:** By reading.
- **Fix:** If the file is there, say that it could not be loaded, and add the system's reason (`dlerror`, `GetLastError`).
- **Before fixing:** Keep the reason of the first try, beside the app; the second try, by name only, overwrites it.

#### headtrack-D17: Stopping the webcam can, very rarely, wait for ever

`tools/headtrack/src/Capture.h:80-85`. Since: older.

- **Mechanism:** `running` is cleared and the waiter notified without the mutex. If that falls between the waiter's test and its sleep, it is not woken, and a dead camera sends no picture to wake it either.
- **Check:** By reasoning. 9959 starts and stops in 40 s did not show it.
- **Fix:** Clear `running` while holding the mutex.
- **Before fixing:** Release the mutex before joining the reader, which takes it too.

#### headtrack-D18: An error other than OpenCV's own on a tracker thread ends the app

`tools/headtrack/src/FaceTracker.h:90`, `tools/headtrack/src/Capture.h:117`. Since: older.

- **Mechanism:** Only `cv::Exception` is caught, in the detection only. Anything else that leaves a thread, `std::bad_alloc` for one, ends the process, and the sound with it.
- **Check:** By reading.
- **Fix:** Catch everything at the top of both threads, and report the tracker as lost.
- **Before fixing:** Needs the way to report it from headtrack-D2.
- **Not verified:** Whether OpenCV throws anything else there.

#### headtrack-D19: Three small firmware defects

Since: older. All by reading.

- `ThirdParty/headtracker/firmware/app_dongle/src/trackers.c:106`: after a head unit restarts, its numbers begin at 0 and can count as old. The loss count is then wrong until they catch up. Only the statistics suffer. Fix: start anew after a gap in time.
- `ThirdParty/headtracker/firmware/app_dongle/src/radio.c:193`: the dongle's red light stays on after the radio has recovered.
- `ThirdParty/headtracker/firmware/app_head/src/radio.c:86-92`: the wait for the radio's clock has no time limit, so an error there stops the unit at start without a sign.

#### gpu-D2: Only some GPU backends are warmed up before the first block

`spatcore/gpu/CudaObBackend.cpp:372`, `CudaSdnBackend.cpp:287`, `HipSdnBackend.cpp:277`, `MetalSdnBackend.mm:309`. Since: older.

- **Mechanism:** A comment in the CUDA output buffer gives a measured 25 to 85 ms for its first launch, which a warm-up in prepare hides. The output buffer on HIP and Metal, and WFS, IR and FDN on all three, have none. The cushion of the reverb is about 20 ms.
- **Trigger:** The first blocks after Start, or after a change of algorithm.
- **Check:** By reading.
- **Fix:** Run one silent block in prepare, then clear the state.
- **Before fixing:** The clearing matters: ring positions and previous gains have to be as if nothing had run. The SDN backends show how.
- **Not verified:** The length of the first block. It needs each GPU.

#### gpu-D3: GPU IR reverb: impulse responses at a higher rate are converted without a low-pass filter

`spatcore/reverb/ReverbIRAlgorithmGPU.h:244-245`. Since: older.

- **Mechanism:** `juce::LagrangeInterpolator` only interpolates. From 96 to 48 kHz, what lies above 24 kHz is folded into the audible range. The CPU reverb leaves the conversion to `juce::dsp::Convolution`, which filters.
- **Trigger:** An IR of 88.2 or 96 kHz in a show at 48 kHz, with energy above 24 kHz. CPU and GPU then sound a little different.
- **Check:** By reading.
- **Fix:** Convert with `juce::ResamplingAudioSource`, as JUCE's convolution does.
- **Before fixing:** The level is set after the conversion, so it changes slightly. Compare with the CPU by ear or by a null test.
- **Not verified:** JUCE's own source was not at hand: what it does here is from knowledge of it, not checked at the pinned version.

#### gpu-D4: If Metal hands out no command buffer, the GPU returns silence without an error

`spatcore/gpu/MetalWfsBackend.mm:192`, `:438`, `MetalObBackend.mm:211`, `:520`, `MetalIrBackend.mm:130`, `:236`, `MetalFdnBackend.mm:138`, `:299`, `MetalSdnBackend.mm:242`, `:550`. Since: older.

- **Mechanism:** The command queue and command buffer are not tested. Messages to nothing do nothing in Objective-C, and the status then reads 0, which is not the error status.
- **Trigger:** The system is out of resources, or the external GPU has gone. Very unlikely.
- **Check:** By reading.
- **Fix:** Test both; fail in prepare, or return false from the block.
- **Before fixing:** Nothing special: a block that returns false is already handled.

#### gpu-D5: Comments that are no longer true

Since: older.

- `spatcore/gpu/MetalObBackend.mm:461`, `MetalWfsBackend.mm:392`, `MetalSdnBackend.mm:203`: "the app builds these without ARC". It builds them with ARC now.
- `spatcore/gpu/CudaIrKernels.h:12`, `MetalIrKernels.h:20`: at most 256 bins. The host accepts up to 1024 (`IrConvHostState.h:51`), and that works.
- `spatcore/gpu/MetalSdnKernels.h:84`: the formula of `sdnOutputGain` is the one from before the gain was made independent of the node count.

**Before fixing:** the first is a trap. Somebody who believes it may add manual releases, which do not compile under ARC.
