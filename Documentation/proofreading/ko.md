# Proofreading checklist — Korean (한국어)

Locale: `ko`  |  Total keys: 1310  |  Source: `Resources/lang/en.json` vs `Resources/lang/ko.json`

## How to use this file

This checklist covers the **translated prose only** — help text, tooltips, status / dialog messages, and dialog / help-card titles. UI control labels, buttons, section and tab names, and technical / domain terms are **intentionally English in every language** (the app overlays each locale on an English base, so any key not translated here simply shows English). They are not listed and need no review.

Walk through each section. For every entry:
- If the translation reads naturally and matches the meaning of the English source, leave the `[ ]` checkbox blank or mark `[x] OK`.
- If the translation is wrong, awkward, or has a typo, write the corrected text under `Fix:`.
- **Control and parameter names appear in English inside the translated text on purpose** (e.g. fr `Nombre de Reverb Channels.`, ja `Reverb Channels数。`), so the help matches the English labels on screen. Do **not** translate these back — leave them in English.
- If a whole entry is **identical to English**, that may be intentional: loanwords (Sampler, Tracking, Pre, Post, ON/OFF, LFO, HF, EQ, AI), proper nouns (QLab, Lightpad, Stream Deck, ADM-OSC, MQTT), technical terms (OSC Path:, Localhost). Mark `[x] OK` to confirm intent, or write `Fix:` if it should be translated.
- `(missing — falls back to English)` means the key is untranslated and currently shows English in the UI; write the correct translation under `Fix:`.
- Curly braces `{name}`, `{num}`, `{path}` etc. are runtime placeholders; keep them in the translation.
- `\n` in the value is a literal newline in the rendered UI; preserve it.

---

## `ai.history`

- **`noChanges`**
  - EN: No AI changes yet.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.server`

- **`copyUrlConfirm`**
  - EN: MCP URL copied to clipboard: {url}
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.toast`

- **`moreOlder`**
  - EN: …and {count} older
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.tooltips`

- **`aiToggle`**
  - EN: Master switch for the whole MCP integration. When OFF every AI tool call is refused; when ON, normal tier handling applies (the critical-actions toggle still controls destructive calls separately).
  - KO: 전체 MCP 통합의 메인 스위치. OFF일 때 모든 AI 도구 호출이 거부됩니다. ON일 때 일반 티어 처리가 적용됩니다 (중요 동작 토글은 파괴적 호출을 별도로 제어).
  - [ ] OK    Fix: 

- **`gate`**
  - EN: Allow destructive AI actions (channel-count changes, port reconfigure, runDSP, etc.) AND skip the per-call confirm handshake for less-destructive tier-2 actions while open. Acts as a superset of the Tier 2 auto-confirm toggle. The red fill drains over 5 minutes, then auto-blocks again.
  - KO: 파괴적인 AI 동작(채널 수 변경, 포트 재구성, runDSP 등)을 허용하고 열려 있는 동안 덜 파괴적인 티어 2 동작에 대해 호출별 확인 핸드셰이크를 건너뜁니다. 티어 2 자동 확인 토글의 상위 집합 역할을 합니다. 빨간색 채우기는 5분에 걸쳐 줄어들고, 그 후 자동으로 다시 차단됩니다.
  - [ ] OK    Fix: 

- **`openHistory`**
  - EN: Open the AI History window: scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.
  - KO: AI 기록 창 열기: 행별 실행 취소/다시 실행과 단계별 커서가 있는 최근 모든 AI 변경의 스크롤 가능한 타임라인.
  - [ ] OK    Fix: 

- **`urlButton`**
  - EN: Click to copy the MCP server URL. Useful for Claude Code (claude mcp add wfs-diy <URL> -t http) or any MCP client that takes a URL. Claude Desktop instead uses the JSON config snippet — open the (?) help card.
  - KO: MCP 서버 URL을 복사하려면 클릭하세요. Claude Code (claude mcp add wfs-diy <URL> -t http) 또는 URL을 받는 모든 MCP 클라이언트에 유용합니다. Claude Desktop은 대신 JSON 구성 스니펫을 사용합니다 — (?) 도움말 카드를 여세요.
  - [ ] OK    Fix: 

## `ai.undo`

- **`errorPrefix`**
  - EN: AI {verb}: {message}
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.errors`

- **`fieldNotNumber`**
  - EN: A field outlined in red holds no number.
  - KO: 빨간색으로 표시된 칸에 숫자가 없습니다.
  - [ ] OK    Fix: 

- **`noPositions`**
  - EN: No positions to apply. Check geometry parameters.
  - KO: 적용할 위치가 없습니다. 기하 매개변수를 확인하세요.
  - [ ] OK    Fix: 

- **`notEnoughOutputs`**
  - EN: Not enough output channels! Need {count} starting from {start}
  - KO: 출력 채널이 부족합니다! {start}부터 {count}개가 필요합니다
  - [ ] OK    Fix: 

- **`prefix`**
  - EN: Error: 
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`speakerCountZero`**
  - EN: Number of speakers must be greater than 0
  - KO: 스피커 수는 0보다 커야 합니다
  - [ ] OK    Fix: 

## `arrayHelper.status`

- **`applied`**
  - EN: Applied {count} speakers to Array {array}. Ready for next array.
  - KO: {count}개의 스피커가 어레이 {array}에 적용됨. 다음 어레이 준비됨.
  - [ ] OK    Fix: 

- **`calculated`**
  - EN: Calculated {count} positions
  - KO: {count}개의 위치가 계산됨
  - [ ] OK    Fix: 

- **`ready`**
  - EN: Ready
  - KO: 준비됨
  - [ ] OK    Fix: 

## `audioPatch.deviceLost`

- **`back`**
  - EN: {device} is back.
  - KO: {device}이(가) 돌아왔습니다.
  - [ ] OK    Fix: 

- **`goOnWithoutInput`**
  - EN: Go on without input
  - KO: 입력 없이 계속
  - [ ] OK    Fix: 

- **`input`**
  - EN: The input {device} is gone, and {output} is silent until it is back.
  - KO: 입력 {device}이(가) 사라졌습니다. 돌아올 때까지 {output}은(는) 무음입니다.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: {device} is gone, and no other output is open. The sound comes back with it.
  - KO: {device}이(가) 사라졌고 열려 있는 다른 출력이 없습니다. 장치가 돌아오면 소리도 돌아옵니다.
  - [ ] OK    Fix: 

- **`playOn`**
  - EN: Play on here
  - KO: 여기서 재생
  - [ ] OK    Fix: 

- **`playingOn`**
  - EN: {device} is gone. The show plays on {substitute} until it is back.
  - KO: {device}이(가) 사라졌습니다. 돌아올 때까지 쇼는 {substitute}(으)로 재생됩니다.
  - [ ] OK    Fix: 

- **`silent`**
  - EN: {device} is gone. The output is silent until it is back; {substitute} took its place.
  - KO: {device}이(가) 사라졌습니다. 돌아올 때까지 출력은 무음입니다. {substitute}이(가) 대신 열려 있습니다.
  - [ ] OK    Fix: 

- **`startWaits`**
  - EN: Processing is on, but no audio device is open. It starts when one opens.
  - KO: 프로세싱이 켜져 있지만 열려 있는 오디오 장치가 없습니다. 장치가 열리면 시작합니다.
  - [ ] OK    Fix: 

- **`withoutInput`**
  - EN: The input {device} is gone. The show plays on {output} without it until it is back.
  - KO: 입력 {device}이(가) 사라졌습니다. 돌아올 때까지 쇼는 입력 없이 {output}(으)로 재생됩니다.
  - [ ] OK    Fix: 

## `audioPatch.deviceSettings`

- **`midiTooltip`**
  - EN: Snapshot recall only. This port is opened for input alone and is used for nothing else: WFS-DIY sends it no MIDI, and the only messages it acts on are note-ons that recall a snapshot (inputs and effects). Bind a channel and note to a snapshot in the Edit Scope window of the Inputs or Effects tab; a note-on above velocity 64 recalls it.
  - KO: 스냅샷 호출 전용입니다. 이 포트는 입력으로만 열리며 다른 용도로는 전혀 쓰이지 않습니다: WFS-DIY는 이 포트로 MIDI를 보내지 않고, 반응하는 메시지는 스냅샷(입력 및 이펙트)을 호출하는 노트 온뿐입니다. Inputs 또는 Effects 탭의 Edit Scope 창에서 스냅샷에 채널과 노트를 할당하면, 벨로시티가 64를 넘는 노트 온이 그 스냅샷을 호출합니다.
  - [ ] OK    Fix: 

## `audioPatch.dialogs`

- **`unpatchInputsMessage`**
  - EN: Are you sure you want to remove all input patches?
  - KO: 모든 입력 패치를 제거하시겠습니까?
  - [ ] OK    Fix: 

- **`unpatchInputsTitle`**
  - EN: Unpatch All Inputs
  - KO: 모든 입력 연결 해제
  - [ ] OK    Fix: 

- **`unpatchOutputsMessage`**
  - EN: Are you sure you want to remove all output patches?
  - KO: 모든 출력 패치를 제거하시겠습니까?
  - [ ] OK    Fix: 

- **`unpatchOutputsTitle`**
  - EN: Unpatch All Outputs
  - KO: 모든 출력 연결 해제
  - [ ] OK    Fix: 

## `audioPatch.messages`

- **`channelNotAvailable`**
  - EN: Channel {channel} is not open on the current audio device
  - KO: 채널 {channel}은(는) 현재 오디오 장치에서 열려 있지 않습니다
  - [ ] OK    Fix: 

- **`chooseTestSignal`**
  - EN: Choose a Test Signal to Enable Testing
  - KO: 테스트 모드를 활성화하려면 테스트 신호를 선택하세요
  - [ ] OK    Fix: 

- **`stopProcessingFirst`**
  - EN: Stop WFS processing to open the Audio Interface window
  - KO: 오디오 인터페이스 창을 열려면 WFS 처리를 중지하세요
  - [ ] OK    Fix: 

## `clusters`

- **`qlabPresetCueCreated`**
  - EN: QLab cue created: Cluster {cluster} preset "{name}"
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.help`

- **`attenuationSlider`**
  - EN: Adjust attenuation of all cluster inputs (dB).
  - KO: 클러스터의 모든 입력의 감쇠를 조정합니다 (dB).
  - [ ] OK    Fix: 

- **`cuePreset`**
  - EN: Create a cue in QLab or Go.dot to recall the last selected LFO preset for the current cluster.
  - KO: 현재 클러스터에서 마지막으로 선택한 LFO 프리셋을 불러오는 큐를 QLab 또는 Go.dot에 만듭니다.
  - [ ] OK    Fix: 

- **`exportPresets`**
  - EN: Export all 16 LFO presets to an XML file.
  - KO: 16개의 LFO 프리셋을 모두 XML 파일로 내보냅니다.
  - [ ] OK    Fix: 

- **`importPresets`**
  - EN: Import LFO presets from an XML file.
  - KO: XML 파일에서 LFO 프리셋을 가져옵니다.
  - [ ] OK    Fix: 

- **`inputsVisibility`**
  - EN: Show or hide this cluster's inputs on the Map tab. Hide propagates to new members; removing an input restores its visibility.
  - KO: 이 클러스터의 입력을 맵 탭에서 표시하거나 숨깁니다. 숨김은 새 멤버에도 적용되며, 입력을 제거하면 다시 표시됩니다.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Cluster (LFO).
  - KO: 클러스터의 주기적 움직임(LFO)을 활성화 또는 비활성화합니다.
  - [ ] OK    Fix: 

- **`lfoAmplitudeRotSlider`**
  - EN: Maximum Rotation Angle (-360 to 360 Degrees).
  - KO: 최대 회전 각도 (-360~360도).
  - [ ] OK    Fix: 

- **`lfoAmplitudeScaleSlider`**
  - EN: Maximum Scale Factor (0.1x to 10x, Logarithmic).
  - KO: 최대 스케일 계수 (0.1×~10×, 로그).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Cluster Reference Position.
  - KO: 클러스터 참조 위치에 대한 너비 움직임 크기.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Cluster Reference Position.
  - KO: 클러스터 참조 위치에 대한 깊이 움직임 크기.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Cluster Reference Position.
  - KO: 클러스터 참조 위치에 대한 높이 움직임 크기.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Cluster Movement.
  - KO: 클러스터 움직임의 기본 주기입니다.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Global Phase Offset of the Cluster Movement.
  - KO: 클러스터 움직임의 전역 위상 오프셋입니다.
  - [ ] OK    Fix: 

- **`lfoPhaseRotDial`**
  - EN: Phase Offset of the Cluster Rotation.
  - KO: 클러스터 회전의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseScaleDial`**
  - EN: Phase Offset of the Cluster Scaling.
  - KO: 클러스터 스케일링의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Cluster Movement in Width.
  - KO: 너비에서 클러스터 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Cluster Movement in Depth.
  - KO: 깊이에서 클러스터 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Cluster Movement in Height.
  - KO: 높이에서 클러스터 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoRateRotSlider`**
  - EN: Faster or Slower Rotation in Relation to Base Period.
  - KO: 기본 주기에 대한 빠르거나 느린 회전.
  - [ ] OK    Fix: 

- **`lfoRateScaleSlider`**
  - EN: Faster or Slower Scaling in Relation to Base Period.
  - KO: 기본 주기에 대한 빠르거나 느린 스케일링.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - KO: 너비에서 기본 주기에 대한 빠르거나 느린 움직임.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - KO: 깊이에서 기본 주기에 대한 빠르거나 느린 움직임.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - KO: 높이에서 기본 주기에 대한 빠르거나 느린 움직임.
  - [ ] OK    Fix: 

- **`lfoShapeRotSelector`**
  - EN: Rotation Behaviour of the Cluster.
  - KO: 클러스터의 회전 동작.
  - [ ] OK    Fix: 

- **`lfoShapeScaleSelector`**
  - EN: Scale Behaviour of the Cluster.
  - KO: 클러스터의 스케일 동작.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Cluster in Width.
  - KO: 너비에서 클러스터 움직임의 동작.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Cluster in Depth.
  - KO: 깊이에서 클러스터 움직임의 동작.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Cluster in Height.
  - KO: 높이에서 클러스터 움직임의 동작.
  - [ ] OK    Fix: 

- **`planeSelector`**
  - EN: Select the plane for rotation and scale operations (XY, XZ, YZ).
  - KO: 회전 및 크기 조정 작업의 평면을 선택합니다 (XY, XZ, YZ).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Move all cluster inputs in X/Y. Hold and drag to translate.
  - KO: 클러스터의 모든 입력을 X/Y로 이동합니다. 누른 채 드래그하여 이동합니다.
  - [ ] OK    Fix: 

- **`presetTile`**
  - EN: Click: recall preset. Double-click: recall + start. Middle/right-click: store current LFO.
  - KO: 클릭: 프리셋 불러오기. 더블 클릭: 불러오기 + 시작. 가운데/오른쪽 클릭: 현재 LFO 저장.
  - [ ] OK    Fix: 

- **`qlabPreset`**
  - EN: Create a QLab network cue to recall the last selected LFO preset for the current cluster.
  - KO: 현재 클러스터에서 마지막으로 선택한 LFO 프리셋을 불러오기 위한 QLab 네트워크 큐를 만듭니다.
  - [ ] OK    Fix: 

- **`referenceMode`**
  - EN: Select the reference point for cluster transforms: First Input, Barycenter, or Shared Position (all members coincide; scale and rotation apply to per-input offsets).
  - KO: 클러스터 변환의 기준점을 선택합니다: First Input, 무게 중심, 또는 Shared Position(모든 멤버가 한 점에 모이며 스케일과 회전은 개별 오프셋에 적용됩니다).
  - [ ] OK    Fix: 

- **`rotationDial`**
  - EN: Rotate all cluster inputs around the reference point in the selected plane.
  - KO: 선택한 평면에서 기준점을 중심으로 클러스터의 모든 입력을 회전합니다.
  - [ ] OK    Fix: 

- **`scaleJoystick`**
  - EN: Scale cluster inputs relative to the reference point in the selected plane.
  - KO: 선택한 평면에서 기준점을 중심으로 클러스터 입력의 크기를 조정합니다.
  - [ ] OK    Fix: 

- **`stopAllLFO`**
  - EN: Stop LFO on all 10 clusters.
  - KO: 10개 모든 클러스터의 LFO를 중지합니다.
  - [ ] OK    Fix: 

- **`zSlider`**
  - EN: Move all cluster inputs along the Z axis (height).
  - KO: 클러스터의 모든 입력을 Z축(높이)을 따라 이동합니다.
  - [ ] OK    Fix: 

## `clusters.presets`

- **`exported`**
  - EN: LFO presets exported.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`imported`**
  - EN: LFO presets imported.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`recalled`**
  - EN: LFO preset recalled from tile {n}.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stored`**
  - EN: LFO preset stored in tile {n}.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.status`

- **`noInputs`**
  - EN: No inputs assigned
  - KO: 할당된 입력 없음
  - [ ] OK    Fix: 

- **`trackedMarker`**
  - EN: [T]
  - KO: [T]
  - [ ] OK    Fix: 

- **`tracking`**
  - EN: Tracking: Input {num} (overrides reference)
  - KO: 트래킹: 입력 {num} (참조 무시)
  - [ ] OK    Fix: 

## `common`

- **`add`**
  - EN: Add
  - KO: 추가
  - [ ] OK    Fix: 

- **`all`**
  - EN: All
  - KO: 전체
  - [ ] OK    Fix: 

- **`apply`**
  - EN: Apply
  - KO: 적용
  - [ ] OK    Fix: 

- **`cancel`**
  - EN: Cancel
  - KO: 취소
  - [ ] OK    Fix: 

- **`channelDescription`**
  - EN: #{number} "{name}" ({type})
  - KO: #{number} "{name}" ({type})
  - [ ] OK    Fix: 

- **`channelDescriptionUnnamed`**
  - EN: #{number} ({type})
  - KO: #{number} ({type})
  - [ ] OK    Fix: 

- **`close`**
  - EN: Close
  - KO: 닫기
  - [ ] OK    Fix: 

- **`delete`**
  - EN: Delete
  - KO: 삭제
  - [ ] OK    Fix: 

- **`disable`**
  - EN: Disable
  - KO: 비활성화
  - [ ] OK    Fix: 

- **`edit`**
  - EN: Edit
  - KO: 편집
  - [ ] OK    Fix: 

- **`enable`**
  - EN: Enable
  - KO: 활성화
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export
  - KO: 내보내기
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import
  - KO: 가져오기
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project folder.
  - KO: {file}을(를) 프로젝트 폴더에 복사할 수 없습니다.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load
  - KO: 불러오기
  - [ ] OK    Fix: 

- **`no`**
  - EN: No
  - KO: 아니오
  - [ ] OK    Fix: 

- **`none`**
  - EN: None
  - KO: 없음
  - [ ] OK    Fix: 

- **`off`**
  - EN: OFF
  - KO: 끄기
  - [ ] OK    Fix: 

- **`ok`**
  - EN: OK
  - KO: 확인
  - [ ] OK    Fix: 

- **`on`**
  - EN: ON
  - KO: 켜기
  - [ ] OK    Fix: 

- **`reload`**
  - EN: Reload
  - KO: 다시 불러오기
  - [ ] OK    Fix: 

- **`remove`**
  - EN: Remove
  - KO: 제거
  - [ ] OK    Fix: 

- **`replaceFile`**
  - EN: There is already a file named {file} in this folder. Replace it?
  - KO: 이 폴더에 {file} 파일이 이미 있습니다. 바꾸시겠습니까?
  - [ ] OK    Fix: 

- **`reset`**
  - EN: Reset
  - KO: 초기화
  - [ ] OK    Fix: 

- **`save`**
  - EN: Save
  - KO: 저장
  - [ ] OK    Fix: 

- **`select`**
  - EN: Select
  - KO: 선택
  - [ ] OK    Fix: 

- **`store`**
  - EN: Store
  - KO: 저장
  - [ ] OK    Fix: 

- **`yes`**
  - EN: Yes
  - KO: 예
  - [ ] OK    Fix: 

## `effects`

- **`noChannels`**
  - EN: No effects channels. Set the count in System Config, or import an effects configuration.
  - KO: 이펙트 채널이 없습니다. System Config에서 개수를 설정하거나 이펙트 설정을 가져오세요.
  - [ ] OK    Fix: 

## `effects.chain`

- **`linked`**
  - EN: Linked, {group} ({mode}): the chain order, the bypasses and every module parameter are shared with {count} other channel(s). Ctrl-drag to edit this channel alone.
  - KO: 링크됨, {group} ({mode}): 체인 순서, 바이패스, 모든 모듈 매개변수가 다른 채널 {count}개와 공유됩니다. Ctrl을 누른 채 드래그하면 이 채널만 편집합니다.
  - [ ] OK    Fix: 

- **`linkedAlone`**
  - EN: Linked, {group} ({mode}): no other channel is in this group yet.
  - KO: 링크됨, {group} ({mode}): 이 그룹에는 아직 다른 채널이 없습니다.
  - [ ] OK    Fix: 

- **`linkedOff`**
  - EN: {group}, link mode OFF: this channel neither sends nor receives chain edits.
  - KO: {group}, 링크 모드 Off: 이 채널은 체인 편집을 보내지도 받지도 않습니다.
  - [ ] OK    Fix: 

- **`presetApplied`**
  - EN: Reverb preset "{name}" applied to this chain.
  - KO: 리버브 프리셋 "{name}"을(를) 이 체인에 적용했습니다.
  - [ ] OK    Fix: 

- **`reorderHint`**
  - EN: Drag a module to reorder the chain. Click a module to edit it.
  - KO: 모듈을 드래그하여 체인 순서를 바꿉니다. 모듈을 클릭하면 편집합니다.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Unlinked: this chain is this channel's alone.
  - KO: 링크 없음: 이 체인은 이 채널만의 것입니다.
  - [ ] OK    Fix: 

## `effects.dialogs`

- **`exportTitle`**
  - EN: Export Effects Configuration
  - KO: 이펙트 설정 내보내기
  - [ ] OK    Fix: 

- **`importTitle`**
  - EN: Import Effects Configuration
  - KO: 이펙트 설정 가져오기
  - [ ] OK    Fix: 

## `effects.help`

- **`chainBypass`**
  - EN: Bypass the whole chain: the feed passes straight to the return with the chain's latency held, so switching back is click-free.
  - KO: 체인 전체를 바이패스합니다. 피드가 체인의 레이턴시를 유지한 채 곧바로 리턴으로 전달되므로 다시 켤 때 클릭 노이즈가 없습니다.
  - [ ] OK    Fix: 

- **`chainLatency`**
  - EN: The chain's current latency, from the modules that are on (oversampling, lookahead, delay lines). Applied at the next block.
  - KO: 켜져 있는 모듈(오버샘플링, 룩어헤드, 딜레이 라인)에서 발생하는 체인의 현재 레이턴시. 다음 블록부터 적용됩니다.
  - [ ] OK    Fix: 

- **`chainTile`**
  - EN: Click to edit this module; drag left or right to move it in the chain. The dot shows whether the module is ON, the bar its output level (gain reduction for Dynamics).
  - KO: 클릭하면 이 모듈을 편집하고, 좌우로 드래그하면 체인 안에서 이동합니다. 점은 모듈이 켜져 있는지, 막대는 출력 레벨(다이내믹스는 게인 리덕션)을 나타냅니다.
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Select the effects channel to edit.
  - KO: 편집할 이펙트 채널을 선택합니다.
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Long-press to flush this effect chain; hold Ctrl to clear every effect.
  - KO: 길게 누르면 이 이펙트 체인을 비웁니다. Ctrl을 누른 채로 누르면 모든 이펙트를 비웁니다.
  - [ ] OK    Fix: 

- **`crushBits`**
  - EN: Word length of the quantiser (1 - 24 bits).
  - KO: 양자화기의 워드 길이 (1 - 24 비트).
  - [ ] OK    Fix: 

- **`crushBypass`**
  - EN: Bypass the bitcrusher / downsampler module.
  - KO: 비트크러셔/다운샘플러 모듈을 바이패스합니다.
  - [ ] OK    Fix: 

- **`crushDither`**
  - EN: Dither level before the quantiser (-96 = off).
  - KO: 양자화기 앞단의 디더 레벨 (-96 = 끔).
  - [ ] OK    Fix: 

- **`crushFilter`**
  - EN: Alias freely, or low-pass before the hold.
  - KO: 앨리어싱을 그대로 두거나, 홀드 전에 로우패스를 적용합니다.
  - [ ] OK    Fix: 

- **`crushMix`**
  - EN: Dry/wet mix of the bitcrusher (wet %).
  - KO: 비트크러셔의 드라이/웨트 믹스 (웨트 %).
  - [ ] OK    Fix: 

- **`crushRate`**
  - EN: Sample-and-hold rate of the downsampler.
  - KO: 다운샘플러의 샘플 앤 홀드 속도.
  - [ ] OK    Fix: 

- **`cycle`**
  - EN: This effect is part of a feedback loop in the sends grid.
  - KO: 이 이펙트는 센드 그리드의 피드백 루프에 속합니다.
  - [ ] OK    Fix: 

- **`delayBypass`**
  - EN: Bypass the multitap delay module.
  - KO: 멀티탭 딜레이 모듈을 바이패스합니다.
  - [ ] OK    Fix: 

- **`delayDiffusion`**
  - EN: Smear the tap sum with two allpasses (0 - 1).
  - KO: 두 개의 올패스로 탭 합계를 번지게 합니다 (0 - 1).
  - [ ] OK    Fix: 

- **`delayFbHiShelfFreq`**
  - EN: Corner frequency of the high shelf inside the feedback loop.
  - KO: 피드백 루프 안 하이 쉘프의 코너 주파수.
  - [ ] OK    Fix: 

- **`delayFbHiShelfGain`**
  - EN: Gain of the high shelf inside the feedback loop.
  - KO: 피드백 루프 안 하이 쉘프의 게인.
  - [ ] OK    Fix: 

- **`delayFbLoShelfFreq`**
  - EN: Corner frequency of the low shelf inside the feedback loop.
  - KO: 피드백 루프 안 로우 쉘프의 코너 주파수.
  - [ ] OK    Fix: 

- **`delayFbLoShelfGain`**
  - EN: Gain of the low shelf inside the feedback loop.
  - KO: 피드백 루프 안 로우 쉘프의 게인.
  - [ ] OK    Fix: 

- **`delayFeedback`**
  - EN: Feedback amount of the delay line (0 - 95 %).
  - KO: 딜레이 라인의 피드백 양 (0 - 95 %).
  - [ ] OK    Fix: 

- **`delayFeedbackTap`**
  - EN: Tap that feeds the feedback loop.
  - KO: 피드백 루프에 신호를 공급하는 탭.
  - [ ] OK    Fix: 

- **`delayGlide`**
  - EN: Glide time when a delay time changes.
  - KO: 딜레이 시간이 바뀔 때의 글라이드 시간.
  - [ ] OK    Fix: 

- **`delayInLoCut`**
  - EN: High-pass the signal entering the delay line.
  - KO: 딜레이 라인으로 들어가는 신호에 하이패스를 적용합니다.
  - [ ] OK    Fix: 

- **`delayMix`**
  - EN: Dry/wet mix of the multitap delay (wet %).
  - KO: 멀티탭 딜레이의 드라이/웨트 믹스 (웨트 %).
  - [ ] OK    Fix: 

- **`delayModDepth`**
  - EN: Depth of the delay-time modulation, as a percentage of the time.
  - KO: 딜레이 타임 모듈레이션의 깊이 (시간에 대한 백분율).
  - [ ] OK    Fix: 

- **`delayModRate`**
  - EN: Rate of the delay-time modulation LFO.
  - KO: 딜레이 타임 모듈레이션 LFO의 속도.
  - [ ] OK    Fix: 

- **`delayPattern`**
  - EN: Tap spacing pattern (Pattern mode only).
  - KO: 탭 간격 패턴 (Pattern 모드 전용).
  - [ ] OK    Fix: 

- **`delayTapLevel`**
  - EN: Level of Tap <Tap ID>.
  - KO: 탭 <Tap ID>의 레벨.
  - [ ] OK    Fix: 

- **`delayTapMode`**
  - EN: Take tap times from the pattern or from the taps.
  - KO: 탭 시간을 패턴에서 가져올지, 각 탭에서 가져올지 정합니다.
  - [ ] OK    Fix: 

- **`delayTapTime`**
  - EN: Delay time of Tap <Tap ID> (Manual mode).
  - KO: 탭 <Tap ID>의 딜레이 시간 (Manual 모드).
  - [ ] OK    Fix: 

- **`delayTaps`**
  - EN: Number of live taps (1 - 8).
  - KO: 활성 탭 수 (1 - 8).
  - [ ] OK    Fix: 

- **`delayTime`**
  - EN: Base delay time of the multitap delay.
  - KO: 멀티탭 딜레이의 기본 딜레이 시간.
  - [ ] OK    Fix: 

- **`distBias`**
  - EN: Asymmetry of the shaper, for even-harmonic (tube-like) colour.
  - KO: 셰이퍼의 비대칭성. 짝수 배음(진공관 같은) 색채를 만듭니다.
  - [ ] OK    Fix: 

- **`distBypass`**
  - EN: Bypass the distortion module.
  - KO: 디스토션 모듈을 바이패스합니다.
  - [ ] OK    Fix: 

- **`distDrive`**
  - EN: Input gain into the shapers (0 - 40 dB).
  - KO: 셰이퍼로 들어가는 입력 게인 (0 - 40 dB).
  - [ ] OK    Fix: 

- **`distMix`**
  - EN: Dry/wet mix of the distortion module (wet %).
  - KO: 디스토션 모듈의 드라이/웨트 믹스 (웨트 %).
  - [ ] OK    Fix: 

- **`distOutput`**
  - EN: Distortion output level (-24 to +12 dB).
  - KO: 디스토션 출력 레벨 (-24 ~ +12 dB).
  - [ ] OK    Fix: 

- **`distOversample`**
  - EN: Oversampling factor for the distortion shaper.
  - KO: 디스토션 셰이퍼의 오버샘플링 배율.
  - [ ] OK    Fix: 

- **`distPostHiShelfFreq`**
  - EN: Corner frequency of the high shelf after the distortion shaper.
  - KO: 디스토션 셰이퍼 뒷단 하이 쉘프의 코너 주파수.
  - [ ] OK    Fix: 

- **`distPostHiShelfGain`**
  - EN: Gain of the high shelf after the distortion shaper.
  - KO: 디스토션 셰이퍼 뒷단 하이 쉘프의 게인.
  - [ ] OK    Fix: 

- **`distPostLoShelfFreq`**
  - EN: Corner frequency of the low shelf after the distortion shaper.
  - KO: 디스토션 셰이퍼 뒷단 로우 쉘프의 코너 주파수.
  - [ ] OK    Fix: 

- **`distPostLoShelfGain`**
  - EN: Gain of the low shelf after the distortion shaper.
  - KO: 디스토션 셰이퍼 뒷단 로우 쉘프의 게인.
  - [ ] OK    Fix: 

- **`distPreHiShelfFreq`**
  - EN: Corner frequency of the high shelf before the distortion shaper.
  - KO: 디스토션 셰이퍼 앞단 하이 쉘프의 코너 주파수.
  - [ ] OK    Fix: 

- **`distPreHiShelfGain`**
  - EN: Gain of the high shelf before the distortion shaper.
  - KO: 디스토션 셰이퍼 앞단 하이 쉘프의 게인.
  - [ ] OK    Fix: 

- **`distPreLoShelfFreq`**
  - EN: Corner frequency of the low shelf before the distortion shaper.
  - KO: 디스토션 셰이퍼 앞단 로우 쉘프의 코너 주파수.
  - [ ] OK    Fix: 

- **`distPreLoShelfGain`**
  - EN: Gain of the low shelf before the distortion shaper.
  - KO: 디스토션 셰이퍼 앞단 로우 쉘프의 게인.
  - [ ] OK    Fix: 

- **`distShape`**
  - EN: Blend from hard clipping (0) to tanh saturation (1).
  - KO: 하드 클리핑(0)에서 tanh 새츄레이션(1)까지 블렌드합니다.
  - [ ] OK    Fix: 

- **`dynAutoMakeup`**
  - EN: Derive the makeup gain from the compressor threshold and ratio.
  - KO: 컴프레서 임계값과 비율로 메이크업 게인을 자동 산출합니다.
  - [ ] OK    Fix: 

- **`dynBypass`**
  - EN: Bypass this dynamics instance.
  - KO: 이 다이내믹스 인스턴스를 바이패스합니다.
  - [ ] OK    Fix: 

- **`dynCompAttack`**
  - EN: Compressor attack time (0.05 - 200 ms).
  - KO: 컴프레서 어택 타임 (0.05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynCompDetectorDelay`**
  - EN: Let a transient through before the compressor grabs (transient pass, no latency).
  - KO: 컴프레서가 작동하기 전에 트랜지언트를 통과시킵니다 (트랜지언트 패스, 레이턴시 없음).
  - [ ] OK    Fix: 

- **`dynCompKnee`**
  - EN: Soft-knee width of the compressor (0 = hard knee).
  - KO: 컴프레서의 소프트 니 폭 (0 = 하드 니).
  - [ ] OK    Fix: 

- **`dynCompOn`**
  - EN: Enable the compressor stage of this dynamics instance.
  - KO: 이 다이내믹스 인스턴스의 컴프레서 스테이지를 켭니다.
  - [ ] OK    Fix: 

- **`dynCompRatio`**
  - EN: Compressor ratio (1:1 to 100:1; 100 is a limiter).
  - KO: 컴프레서 비율 (1:1 ~ 100:1, 100은 리미터).
  - [ ] OK    Fix: 

- **`dynCompRelease`**
  - EN: Compressor release time (5 - 2000 ms).
  - KO: 컴프레서 릴리스 타임 (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynCompScHiCut`**
  - EN: Low-pass the compressor's sidechain detector.
  - KO: 컴프레서 사이드체인 검출기에 로우패스를 적용합니다.
  - [ ] OK    Fix: 

- **`dynCompScLoCut`**
  - EN: High-pass the compressor's sidechain detector.
  - KO: 컴프레서 사이드체인 검출기에 하이패스를 적용합니다.
  - [ ] OK    Fix: 

- **`dynCompThreshold`**
  - EN: Compressor threshold level (-60 to 0 dB).
  - KO: 컴프레서 임계 레벨 (-60 ~ 0 dB).
  - [ ] OK    Fix: 

- **`dynDetector`**
  - EN: Peak or RMS detection for both stages.
  - KO: 두 스테이지 모두에 대한 피크 또는 RMS 검출.
  - [ ] OK    Fix: 

- **`dynExpAttack`**
  - EN: Expander attack time (0.05 - 200 ms).
  - KO: 익스팬더 어택 타임 (0.05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynExpHold`**
  - EN: Hold time before the expander starts to close.
  - KO: 익스팬더가 닫히기 시작하기 전의 홀드 시간.
  - [ ] OK    Fix: 

- **`dynExpOn`**
  - EN: Enable the expander stage of this dynamics instance.
  - KO: 이 다이내믹스 인스턴스의 익스팬더 스테이지를 켭니다.
  - [ ] OK    Fix: 

- **`dynExpRange`**
  - EN: Maximum attenuation the expander may apply (-80 to 0 dB).
  - KO: 익스팬더가 적용할 수 있는 최대 감쇠량 (-80 ~ 0 dB).
  - [ ] OK    Fix: 

- **`dynExpRatio`**
  - EN: Downward expander ratio (1:1 to 1:100; 100 is a gate).
  - KO: 다운워드 익스팬더 비율 (1:1 ~ 1:100, 100은 게이트).
  - [ ] OK    Fix: 

- **`dynExpRelease`**
  - EN: Expander release time (5 - 2000 ms).
  - KO: 익스팬더 릴리스 타임 (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynExpScHiCut`**
  - EN: Low-pass the expander's sidechain detector.
  - KO: 익스팬더 사이드체인 검출기에 로우패스를 적용합니다.
  - [ ] OK    Fix: 

- **`dynExpScLoCut`**
  - EN: High-pass the expander's sidechain detector.
  - KO: 익스팬더 사이드체인 검출기에 하이패스를 적용합니다.
  - [ ] OK    Fix: 

- **`dynExpThreshold`**
  - EN: Expander threshold level (-90 to 0 dB).
  - KO: 익스팬더 임계 레벨 (-90 ~ 0 dB).
  - [ ] OK    Fix: 

- **`dynLookahead`**
  - EN: Delay the audio so the detector sees a transient first (adds reported latency).
  - KO: 검출기가 트랜지언트를 먼저 감지하도록 오디오를 지연합니다 (보고되는 레이턴시가 늘어납니다).
  - [ ] OK    Fix: 

- **`dynMakeup`**
  - EN: Makeup gain applied after both stages.
  - KO: 두 스테이지 뒤에 적용되는 메이크업 게인.
  - [ ] OK    Fix: 

- **`editOnMap`**
  - EN: Enable editing effect positions from the Map tab.
  - KO: Map 탭에서 이펙트 위치 편집을 활성화합니다.
  - [ ] OK    Fix: 

- **`entry`**
  - EN: This effect is fed by an input, so it is an entry point of its bunch.
  - KO: 이 이펙트는 입력에서 신호를 받으므로 해당 묶음의 진입점입니다.
  - [ ] OK    Fix: 

- **`eqBandReset`**
  - EN: Long-press: reset this band to its default shape, frequency, gain and Q.
  - KO: 길게 누르면 이 밴드를 기본 형태, 주파수, 게인, Q로 초기화합니다.
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Switch this band on or off. Off keeps the band's settings for when it comes back.
  - KO: 이 밴드를 켜거나 끕니다. 끄면 다시 켤 때를 위해 밴드의 설정이 유지됩니다.
  - [ ] OK    Fix: 

- **`eqBypass`**
  - EN: Bypass this EQ instance.
  - KO: 이 EQ 인스턴스를 바이패스합니다.
  - [ ] OK    Fix: 

- **`eqDisplay`**
  - EN: Drag a band handle to set its frequency and gain; the wheel sets its Q.
  - KO: 밴드 핸들을 드래그하여 주파수와 게인을 설정하고, 휠로 Q를 설정합니다.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long-press: reset every band of this EQ to its default shape, frequency, gain and Q.
  - KO: 길게 누르면 이 EQ의 모든 밴드를 기본 형태, 주파수, 게인, Q로 초기화합니다.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Select the EQ Frequency for Band <Band ID> of this EQ instance.
  - KO: 이 EQ 인스턴스의 밴드 <Band ID>의 EQ 주파수를 선택합니다.
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Select the EQ Gain/Attenuation for Band <Band ID> of this EQ instance.
  - KO: 이 EQ 인스턴스의 밴드 <Band ID>의 EQ 게인/감쇠를 선택합니다.
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Select the EQ Q for Band <Band ID> of this EQ instance.
  - KO: 이 EQ 인스턴스의 밴드 <Band ID>의 EQ Q를 선택합니다.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Select the EQ Mode for Band <Band ID> of this EQ instance.
  - KO: 이 EQ 인스턴스의 밴드 <Band ID>의 EQ 모드를 선택합니다.
  - [ ] OK    Fix: 

- **`eqSlope`**
  - EN: Select the EQ Slope for Band <Band ID> of this EQ instance.
  - KO: 이 EQ 인스턴스의 밴드 <Band ID>의 EQ 기울기를 선택합니다.
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export Effects Configuration to file (with file explorer window).
  - KO: 파일로 이펙트 설정 내보내기 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`grMeter`**
  - EN: Gain reduction the dynamics module is applying right now.
  - KO: 다이내믹스 모듈이 현재 적용 중인 게인 리덕션.
  - [ ] OK    Fix: 

- **`groupMute`**
  - EN: Long-press to mute or unmute every member of this link group at once.
  - KO: 길게 누르면 이 링크 그룹의 모든 멤버를 한 번에 음소거하거나 해제합니다.
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Effects Configuration from file (with file explorer window).
  - KO: 파일에서 이펙트 설정 가져오기 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`lfoActive`**
  - EN: Enable or Disable the Periodic Movement of the Effect Return (LFO).
  - KO: 이펙트 리턴의 주기적 움직임(LFO)을 켜거나 끕니다.
  - [ ] OK    Fix: 

- **`lfoAmplitudeX`**
  - EN: Width of Movement in Relation to Base Position of the Effect Return.
  - KO: 이펙트 리턴의 기준 위치에 대한 너비 방향 움직임의 폭.
  - [ ] OK    Fix: 

- **`lfoAmplitudeY`**
  - EN: Depth of Movement in Relation to Base Position of the Effect Return.
  - KO: 이펙트 리턴의 기준 위치에 대한 깊이 방향 움직임의 폭.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZ`**
  - EN: Height of Movement in Relation to Base Position of the Effect Return.
  - KO: 이펙트 리턴의 기준 위치에 대한 높이 방향 움직임의 폭.
  - [ ] OK    Fix: 

- **`lfoPeriod`**
  - EN: Base Period of the Movement of the Effect Return.
  - KO: 이펙트 리턴 움직임의 기본 주기.
  - [ ] OK    Fix: 

- **`lfoPhase`**
  - EN: Phase Offset of the Movement of the Effect Return.
  - KO: 이펙트 리턴 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseX`**
  - EN: Phase Offset of the Movement of the Effect Return in Width.
  - KO: 이펙트 리턴의 너비 방향 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseY`**
  - EN: Phase Offset of the Movement of the Effect Return in Depth.
  - KO: 이펙트 리턴의 깊이 방향 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseZ`**
  - EN: Phase Offset of the Movement of the Effect Return in Height.
  - KO: 이펙트 리턴의 높이 방향 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoRateX`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - KO: 기본 주기 대비 너비 방향 움직임을 더 빠르게 또는 더 느리게 합니다.
  - [ ] OK    Fix: 

- **`lfoRateY`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - KO: 기본 주기 대비 깊이 방향 움직임을 더 빠르게 또는 더 느리게 합니다.
  - [ ] OK    Fix: 

- **`lfoRateZ`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - KO: 기본 주기 대비 높이 방향 움직임을 더 빠르게 또는 더 느리게 합니다.
  - [ ] OK    Fix: 

- **`lfoShapeX`**
  - EN: Movement Behaviour of the Effect Return in Width.
  - KO: 이펙트 리턴의 너비 방향 움직임 형태.
  - [ ] OK    Fix: 

- **`lfoShapeY`**
  - EN: Movement Behaviour of the Effect Return in Depth.
  - KO: 이펙트 리턴의 깊이 방향 움직임 형태.
  - [ ] OK    Fix: 

- **`lfoShapeZ`**
  - EN: Movement Behaviour of the Effect Return in Height.
  - KO: 이펙트 리턴의 높이 방향 움직임 형태.
  - [ ] OK    Fix: 

- **`linkBadge`**
  - EN: Whether this chain is shared with a link group. Set the group and the link mode on the Channel Parameters tab.
  - KO: 이 체인이 링크 그룹과 공유되는지 나타냅니다. 그룹과 링크 모드는 Channel Parameters 탭에서 설정합니다.
  - [ ] OK    Fix: 

- **`linkGroup`**
  - EN: Link this effect to a group so module edits propagate to the other members.
  - KO: 이 이펙트를 그룹에 링크하여 모듈 편집이 다른 멤버에게 전파되게 합니다.
  - [ ] OK    Fix: 

- **`linkMode`**
  - EN: How this channel takes group edits: off, absolute, or relative.
  - KO: 이 채널이 그룹 편집을 받는 방식: 끔, 절대, 상대.
  - [ ] OK    Fix: 

- **`loopGuard`**
  - EN: The loop guard has muted this channel's effect-to-effect feed.
  - KO: 루프 가드가 이 채널의 이펙트 간 피드를 음소거했습니다.
  - [ ] OK    Fix: 

- **`mapVisible`**
  - EN: Show or hide effect return markers on the Map tab.
  - KO: Map 탭에서 이펙트 리턴 마커를 표시하거나 숨깁니다.
  - [ ] OK    Fix: 

- **`modBypass`**
  - EN: Bypass the chorus / flanger module.
  - KO: 코러스/플랜저 모듈을 바이패스합니다.
  - [ ] OK    Fix: 

- **`modDelay`**
  - EN: Centre delay of the modulated line.
  - KO: 모듈레이션되는 라인의 중심 딜레이.
  - [ ] OK    Fix: 

- **`modDepth`**
  - EN: Modulation depth as a percentage of the centre delay.
  - KO: 중심 딜레이에 대한 백분율로 나타낸 모듈레이션 깊이.
  - [ ] OK    Fix: 

- **`modFeedback`**
  - EN: Signed feedback around the modulated line.
  - KO: 모듈레이션 라인 주위의 부호 있는 피드백.
  - [ ] OK    Fix: 

- **`modLoCut`**
  - EN: High-pass the signal entering the modulated line.
  - KO: 모듈레이션 라인으로 들어가는 신호에 하이패스를 적용합니다.
  - [ ] OK    Fix: 

- **`modMix`**
  - EN: Dry/wet mix of the chorus / flanger (wet %).
  - KO: 코러스/플랜저의 드라이/웨트 믹스 (웨트 %).
  - [ ] OK    Fix: 

- **`modMode`**
  - EN: Chorus or flanger voicing. Switching sets the Delay to that voicing's starting point: 15 ms for chorus, 2 ms for flanger.
  - KO: 코러스 또는 플랜저 보이싱. 전환하면 Delay가 그 보이싱의 시작값으로 설정됩니다(코러스 15 ms, 플랜저 2 ms).
  - [ ] OK    Fix: 

- **`modPhase`**
  - EN: LFO phase offset for this channel (0 - 360 deg).
  - KO: 이 채널의 LFO 위상 오프셋 (0 - 360도).
  - [ ] OK    Fix: 

- **`modRate`**
  - EN: LFO rate of the chorus / flanger (0.05 - 10 Hz).
  - KO: 코러스/플랜저의 LFO 속도 (0.05 - 10 Hz).
  - [ ] OK    Fix: 

- **`modShape`**
  - EN: LFO waveform of the chorus / flanger.
  - KO: 코러스/플랜저의 LFO 파형.
  - [ ] OK    Fix: 

- **`modThroughZero`**
  - EN: Delay the dry signal so the modulated line can pass through zero.
  - KO: 모듈레이션 라인이 제로를 통과할 수 있도록 드라이 신호를 지연합니다.
  - [ ] OK    Fix: 

- **`modVoices`**
  - EN: Number of modulated voices (1 - 3).
  - KO: 모듈레이션 보이스 수 (1 - 3).
  - [ ] OK    Fix: 

- **`mute`**
  - EN: Mute this effect return.
  - KO: 이 이펙트 리턴을 음소거합니다.
  - [ ] OK    Fix: 

- **`name`**
  - EN: Displayed name of this effects channel.
  - KO: 이 이펙트 채널의 표시 이름.
  - [ ] OK    Fix: 

- **`otomoAbsRel`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - KO: 이동의 상대 또는 절대 좌표를 선택합니다.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - KO: AutomOtion 목적지의 좌표 표시 모드: 직교(X/Y/Z), 원통(r/θ/Z), 구면(r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurve`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - KO: 진행 방향의 왼쪽(음수) 또는 오른쪽(양수)으로 경로를 휘게 합니다.
  - [ ] OK    Fix: 

- **`otomoDest`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - KO: 상대 또는 절대 목적지 {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDuration`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - KO: 움직임의 지속 시간(초, 0.1초~1시간).
  - [ ] OK    Fix: 

- **`otomoPause`**
  - EN: Pause and Resume the Movement.
  - KO: 움직임을 일시 정지하거나 재개합니다.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAll`**
  - EN: Pause or Resume All Active Movements on every effect return.
  - KO: 모든 이펙트 리턴의 활성 움직임을 모두 일시 정지하거나 재개합니다.
  - [ ] OK    Fix: 

- **`otomoReset`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - KO: 자동 트리거의 리셋 레벨을 설정합니다.
  - [ ] OK    Fix: 

- **`otomoSpeedProfile`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - KO: 일정한 속도, 또는 움직임의 시작과 끝에서 서서히 가속·감속합니다.
  - [ ] OK    Fix: 

- **`otomoStart`**
  - EN: Start the Movement Manually. An effect return always comes home: the movement is an offset on the authored position.
  - KO: 움직임을 수동으로 시작합니다. 이펙트 리턴은 항상 제자리로 돌아옵니다. 움직임은 설정한 위치에 대한 오프셋입니다.
  - [ ] OK    Fix: 

- **`otomoStop`**
  - EN: Stop the Movement.
  - KO: 움직임을 중지합니다.
  - [ ] OK    Fix: 

- **`otomoStopAll`**
  - EN: Stop All Active Movements on every effect return.
  - KO: 모든 이펙트 리턴의 활성 움직임을 모두 중지합니다.
  - [ ] OK    Fix: 

- **`otomoThreshold`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - KO: 움직임의 자동 트리거 임계값을 설정합니다.
  - [ ] OK    Fix: 

- **`otomoTrigger`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - KO: 이동을 수동으로 시작하거나 오디오 레벨에 따라 자동으로 트리거합니다.
  - [ ] OK    Fix: 

- **`phaserBypass`**
  - EN: Bypass the phaser module.
  - KO: 페이저 모듈을 바이패스합니다.
  - [ ] OK    Fix: 

- **`phaserCentre`**
  - EN: Centre frequency of the allpass sweep (100 - 5000 Hz).
  - KO: 올패스 스윕의 중심 주파수 (100 - 5000 Hz).
  - [ ] OK    Fix: 

- **`phaserDepth`**
  - EN: Sweep depth of the phaser, in octaves.
  - KO: 페이저의 스윕 깊이 (옥타브).
  - [ ] OK    Fix: 

- **`phaserFeedback`**
  - EN: Signed feedback around the allpass chain.
  - KO: 올패스 체인 주위의 부호 있는 피드백.
  - [ ] OK    Fix: 

- **`phaserMix`**
  - EN: Dry/wet mix of the phaser (wet %).
  - KO: 페이저의 드라이/웨트 믹스 (웨트 %).
  - [ ] OK    Fix: 

- **`phaserRate`**
  - EN: LFO rate of the phaser (0.02 - 10 Hz).
  - KO: 페이저의 LFO 속도 (0.02 - 10 Hz).
  - [ ] OK    Fix: 

- **`phaserShape`**
  - EN: LFO waveform of the phaser.
  - KO: 페이저의 LFO 파형.
  - [ ] OK    Fix: 

- **`phaserSpread`**
  - EN: Spread of the allpass stages around the centre, in octaves.
  - KO: 중심을 기준으로 한 올패스 스테이지의 분포 (옥타브).
  - [ ] OK    Fix: 

- **`phaserStages`**
  - EN: Number of allpass stages (4, 6, 8 or 12).
  - KO: 올패스 스테이지 수 (4, 6, 8 또는 12).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Effects Configuration from backup file (with confirmation).
  - KO: 백업 파일에서 이펙트 설정 다시 불러오기 (확인 포함).
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Effects Configuration from file (with confirmation).
  - KO: 파일에서 이펙트 설정 다시 불러오기 (확인 포함).
  - [ ] OK    Fix: 

- **`reverbBypass`**
  - EN: Bypass the in-chain reverb module.
  - KO: 체인 내 리버브 모듈을 바이패스합니다.
  - [ ] OK    Fix: 

- **`reverbCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - KO: 3밴드 감쇠를 위한 고역 크로스오버 주파수 (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`reverbCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - KO: 3밴드 감쇠를 위한 저역 크로스오버 주파수 (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`reverbDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 1).
  - KO: 에코 밀도를 결정하는 디퓨전 양 (0 - 1).
  - [ ] OK    Fix: 

- **`reverbERLevel`**
  - EN: Level of the early reflections (-30 to +6 dB against the dry).
  - KO: 초기 반사음 레벨 (드라이 대비 -30 ~ +6 dB).
  - [ ] OK    Fix: 

- **`reverbERProfile`**
  - EN: Early reflections in front of the reverb: Off, Room, Chamber, Hall or Cathedral.
  - KO: 리버브 앞단의 초기 반사음: Off, Room, Chamber, Hall 또는 Cathedral.
  - [ ] OK    Fix: 

- **`reverbMix`**
  - EN: Dry/wet mix of the reverb module (wet %).
  - KO: 리버브 모듈의 드라이/웨트 믹스 (웨트 %).
  - [ ] OK    Fix: 

- **`reverbModDepth`**
  - EN: Depth of the modulation inside the reverb tank (0 - 100 %).
  - KO: 리버브 탱크 내부 모듈레이션의 깊이 (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbModRate`**
  - EN: Speed of the modulation inside the reverb tank (0.05 - 5 Hz).
  - KO: 리버브 탱크 내부 모듈레이션의 속도 (0.05 - 5 Hz).
  - [ ] OK    Fix: 

- **`reverbModel`**
  - EN: Select the reverb algorithm behind this module: FDN, Plate, Modulated Hall or Shimmer.
  - KO: 이 모듈의 리버브 알고리즘을 선택합니다: FDN, Plate, Modulated Hall 또는 Shimmer.
  - [ ] OK    Fix: 

- **`reverbPredelay`**
  - EN: Predelay before the reverb module's tail (0 - 250 ms).
  - KO: 리버브 모듈의 테일 앞 프리딜레이 (0 - 250 ms).
  - [ ] OK    Fix: 

- **`reverbRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - KO: 리버브 감쇠 시간 RT60 (0.2 - 8.0초).
  - [ ] OK    Fix: 

- **`reverbRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - KO: 고주파 RT60 배수 (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`reverbRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - KO: 저주파 RT60 배수 (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`reverbShimmerAmount`**
  - EN: How much of the tail is pitch-shifted (0 - 100 %).
  - KO: 테일 중 피치 시프트되는 비율 (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbShimmerPitch`**
  - EN: The interval the shimmer climbs by on every pass through the tank.
  - KO: 탱크를 한 번 통과할 때마다 쉬머가 올라가는 음정.
  - [ ] OK    Fix: 

- **`reverbSize`**
  - EN: Room size multiplier of the reverb module (0.5 - 2.0x).
  - KO: 리버브 모듈의 룸 크기 배수 (0.5 - 2.0x).
  - [ ] OK    Fix: 

- **`reverbTone`**
  - EN: Low-pass the reverb tail (1 - 20 kHz).
  - KO: 리버브 테일에 로우패스를 적용합니다 (1 - 20 kHz).
  - [ ] OK    Fix: 

- **`reverbType`**
  - EN: Reverb preset: sets the model, the reflections and the room in one go. Editing any of them afterwards makes it Custom.
  - KO: 리버브 프리셋: 모델, 반사음, 룸을 한 번에 설정합니다. 이후 어느 하나라도 편집하면 Custom이 됩니다.
  - [ ] OK    Fix: 

- **`settingsFeedDevice`**
  - EN: Compute device used for the effects feed stage. Applies at the next Processing start.
  - KO: 이펙트 피드 단계에 사용하는 연산 장치. 다음 Processing 시작 시 적용됩니다.
  - [ ] OK    Fix: 

- **`settingsFxFeed`**
  - EN: Feed effects from each other geometrically, or through the matrix alone (no geometric delay or attenuation).
  - KO: 이펙트끼리 기하학적으로 신호를 공급할지, 매트릭스만으로 공급할지 정합니다 (기하학적 딜레이나 감쇠 없음).
  - [ ] OK    Fix: 

- **`settingsLinkMode`**
  - EN: The link mode a NEW effects channel is stamped with (off, absolute or relative). Existing channels keep their own.
  - KO: 새 이펙트 채널에 부여되는 링크 모드(off, absolute, relative). 기존 채널은 자신의 모드를 유지합니다.
  - [ ] OK    Fix: 

- **`settingsLinkNames`**
  - EN: Names of the eight effect link groups. Shown on the Channel Parameters combo, the Chain badge and the sends matrix.
  - KO: 8개 이펙트 링크 그룹의 이름. Channel Parameters 콤보, Chain 배지, 센드 매트릭스에 표시됩니다.
  - [ ] OK    Fix: 

- **`settingsLoopGuard`**
  - EN: Automatically mute an effect-to-effect feed that is running away. The one setting here that applies live.
  - KO: 폭주하는 이펙트 간 피드를 자동으로 음소거합니다. 이 화면에서 즉시 적용되는 유일한 설정입니다.
  - [ ] OK    Fix: 

- **`settingsLoopGuardCeiling`**
  - EN: Peak level at which the loop guard trips (dBFS). Applies at the next Processing start.
  - KO: 루프 가드가 작동하는 피크 레벨 (dBFS). 다음 Processing 시작 시 적용됩니다.
  - [ ] OK    Fix: 

- **`settingsMaxDelay`**
  - EN: Longest delay any effects channel may buffer, in seconds; sizes every delay module. Applies at the next Processing start.
  - KO: 이펙트 채널이 버퍼링할 수 있는 가장 긴 딜레이(초). 모든 딜레이 모듈의 크기를 정합니다. 다음 Processing 시작 시 적용됩니다.
  - [ ] OK    Fix: 

- **`settingsRelayout`**
  - EN: Long-press to put every effect return back on the default ring around the stage. Once a return has been moved by hand, adding or removing effect channels leaves the positions alone; this also makes them follow the channel count again.
  - KO: 길게 누르면 모든 이펙트 리턴을 무대를 둘러싼 기본 링 위로 되돌립니다. 리턴을 손으로 한 번 옮기면 이펙트 채널을 추가하거나 제거해도 위치가 바뀌지 않습니다. 이 버튼을 누르면 다시 채널 수에 따라 배치됩니다.
  - [ ] OK    Fix: 

- **`settingsReturnCushion`**
  - EN: Blocks of cushion on the effect return rings (Auto = the ledger decides). Applies at the next Processing start.
  - KO: 이펙트 리턴 링의 쿠션 블록 수 (Auto = 자동으로 결정). 다음 Processing 시작 시 적용됩니다.
  - [ ] OK    Fix: 

- **`settingsWorkerThreads`**
  - EN: Number of effects worker threads (-1 = automatic, the reverb-feed rule). Applies at the next Processing start.
  - KO: 이펙트 워커 스레드 수 (-1 = 자동, 리버브 피드 규칙). 다음 Processing 시작 시 적용됩니다.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Long-press to solo this effect return.
  - KO: 길게 누르면 이 이펙트 리턴을 솔로로 합니다.
  - [ ] OK    Fix: 

- **`soloEffects`**
  - EN: Long-press to solo the effect returns: the direct signal is muted.
  - KO: 길게 누르면 이펙트 리턴을 솔로로 합니다. 직접 신호는 음소거됩니다.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Effects Configuration to file (overwrite with confirmation).
  - KO: 이펙트 설정을 파일에 저장 (덮어쓰기 전 확인).
  - [ ] OK    Fix: 

- **`tapLevel`**
  - EN: This tap's level.
  - KO: 이 탭의 레벨.
  - [ ] OK    Fix: 

- **`tapTime`**
  - EN: This tap's delay time. In Pattern mode the pattern sets it and the slider follows; moving it switches to Manual, starting every tap from the pattern's times.
  - KO: 이 탭의 딜레이 시간. Pattern 모드에서는 패턴이 값을 정하고 슬라이더가 따라갑니다. 슬라이더를 움직이면 Manual로 바뀌고, 모든 탭이 패턴의 시간에서 시작합니다.
  - [ ] OK    Fix: 

- **`tremBypass`**
  - EN: Bypass the tremolo module.
  - KO: 트레몰로 모듈을 바이패스합니다.
  - [ ] OK    Fix: 

- **`tremDepth`**
  - EN: Tremolo depth in dB (0 - 60 dB).
  - KO: 트레몰로 깊이 (dB, 0 - 60 dB).
  - [ ] OK    Fix: 

- **`tremMix`**
  - EN: Dry/wet mix of the tremolo (wet %).
  - KO: 트레몰로의 드라이/웨트 믹스 (웨트 %).
  - [ ] OK    Fix: 

- **`tremRate`**
  - EN: Tremolo rate (0.05 - 20 Hz).
  - KO: 트레몰로 속도 (0.05 - 20 Hz).
  - [ ] OK    Fix: 

- **`tremShape`**
  - EN: Blend the tremolo LFO from sine (0) to triangle (1).
  - KO: 트레몰로 LFO를 사인(0)에서 삼각파(1)까지 블렌드합니다.
  - [ ] OK    Fix: 

## `effects.labels`

- **`returnsHome`**
  - EN: An effect return always comes home: the movement travels as an offset, and the position you set is never overwritten.
  - KO: 이펙트 리턴은 항상 제자리로 돌아옵니다. 움직임은 오프셋으로 전달되며 설정한 위치는 절대 덮어쓰이지 않습니다.
  - [ ] OK    Fix: 

## `effects.messages`

- **`assignedGroup`**
  - EN: Effect {channel} assigned to {group}
  - KO: 이펙트 {channel}이(가) {group}에 할당됨
  - [ ] OK    Fix: 

- **`cleared`**
  - EN: Effect chain cleared.
  - KO: 이펙트 체인을 비웠습니다.
  - [ ] OK    Fix: 

- **`clearedAll`**
  - EN: Every effect chain cleared.
  - KO: 모든 이펙트 체인을 비웠습니다.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Effects configuration loaded.
  - KO: 이펙트 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Effects configuration saved.
  - KO: 이펙트 설정이 저장되었습니다.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - KO: 오류: {error}
  - [ ] OK    Fix: 

- **`groupMuteNeedsGroup`**
  - EN: This effect is not in a link group, so there is no group to mute.
  - KO: 이 이펙트는 링크 그룹에 속하지 않으므로 음소거할 그룹이 없습니다.
  - [ ] OK    Fix: 

- **`relayoutDone`**
  - EN: Every effect return is back on the default ring.
  - KO: 모든 이펙트 리턴을 기본 링에 다시 배치했습니다.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Select a project folder first.
  - KO: 먼저 프로젝트 폴더를 선택하세요.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Effect {channel} removed from its link group
  - KO: 이펙트 {channel}이(가) 링크 그룹에서 제외됨
  - [ ] OK    Fix: 

## `effects.sends`

- **`announce.forbidden`**
  - EN: an effect cannot feed itself
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.into`**
  - EN: into effect
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.off`**
  - EN: off
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.on`**
  - EN: on
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fieldClosed`**
  - EN: The channels of the matrix have changed: the level being typed was not applied.
  - KO: 매트릭스의 채널이 바뀌었습니다. 입력 중이던 레벨은 적용되지 않았습니다.
  - [ ] OK    Fix: 

- **`gesture.level`**
  - EN: Effect Send Level
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.toggle`**
  - EN: Effect Send Switch
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: Click a cell to switch a send; drag up or down to set its level (Shift = fine), or right-click to type it in dB. With the arrow keys: Enter or Space switches, + and - move the level. Rows: every input, then every effect return. Columns: every effect. The hatched diagonal is an effect feeding itself, which is refused.
  - KO: 셀을 클릭하면 센드를 켜거나 끄고, 위아래로 드래그하면 레벨을 설정합니다 (Shift = 미세 조정). 마우스 오른쪽 버튼으로 클릭하면 레벨을 dB로 입력할 수 있습니다. 화살표 키로 고른 셀에서는 Enter 또는 스페이스로 전환하고 + 와 - 로 레벨을 바꿉니다. 행: 모든 입력과 모든 이펙트 리턴. 열: 모든 이펙트. 빗금 친 대각선은 이펙트가 자기 자신에게 신호를 보내는 경우로, 허용되지 않습니다.
  - [ ] OK    Fix: 

## `effects.settings`

- **`note`**
  - EN: Everything here except the Loop guard switch applies at the next Processing start: the engine reads these settings when it prepares.
  - KO: Loop guard 스위치를 제외한 이곳의 모든 설정은 다음 Processing 시작 시 적용됩니다. 엔진은 준비할 때 이 설정을 읽기 때문입니다.
  - [ ] OK    Fix: 

## `eq.status`

- **`off`**
  - EN: EQ OFF
  - KO: EQ 끄기
  - [ ] OK    Fix: 

- **`on`**
  - EN: EQ ON
  - KO: EQ 켜기
  - [ ] OK    Fix: 

## `fileManager.dialogs`

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - KO: 프로젝트 폴더 선택
  - [ ] OK    Fix: 

## `fileManager.errors`

- **`backupFailed`**
  - EN: Could not back up {file} into {folder}, so it was not saved: the file on disk is unchanged.
  - KO: {file}을(를) {folder}에 백업할 수 없어 저장하지 않았습니다. 디스크의 파일은 변경되지 않았습니다.
  - [ ] OK    Fix: 

- **`backupNotFound`**
  - EN: Backup not found
  - KO: 백업을 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`channelListMismatchNotConfirmed`**
  - EN: Load refused: the channel list in {path} differs from this session and the load was not confirmed.
  - KO: 불러오기 거부됨: {path}의 채널 목록이 이 세션과 다르며 불러오기가 확인되지 않았습니다.
  - [ ] OK    Fix: 

- **`configStateInvalid`**
  - EN: Config state is invalid
  - KO: 구성 상태가 유효하지 않습니다
  - [ ] OK    Fix: 

- **`failedApply`**
  - EN: Failed to apply: {sections}
  - KO: 적용 실패: {sections}
  - [ ] OK    Fix: 

- **`failedCreateFolder`**
  - EN: Failed to create project folder: {path}
  - KO: 프로젝트 폴더 생성 실패: {path}
  - [ ] OK    Fix: 

- **`failedCreateValueTree`**
  - EN: Failed to create ValueTree from XML: {path}
  - KO: XML에서 ValueTree를 생성하지 못했습니다: {path}
  - [ ] OK    Fix: 

- **`failedCreateXML`**
  - EN: Failed to create XML from state
  - KO: 상태에서 XML을 생성하지 못했습니다
  - [ ] OK    Fix: 

- **`failedParseXML`**
  - EN: Failed to parse XML file: {path}
  - KO: XML 파일 분석 실패: {path}
  - [ ] OK    Fix: 

- **`failedWriteFile`**
  - EN: Failed to write file: {path}. The file on disk is unchanged.
  - KO: 파일 쓰기 실패: {path}. 디스크의 파일은 변경되지 않았습니다.
  - [ ] OK    Fix: 

- **`fileNotFound`**
  - EN: File not found: {path}
  - KO: 파일을 찾을 수 없습니다: {path}
  - [ ] OK    Fix: 

- **`invalidConfigStructure`**
  - EN: Invalid configuration file structure
  - KO: 구성 파일 구조가 잘못되었습니다
  - [ ] OK    Fix: 

- **`noEffectDataInFile`**
  - EN: No effects data found in file
  - KO: 파일에서 이펙트 데이터를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noInputDataInFile`**
  - EN: No input data found in file
  - KO: 파일에서 입력 데이터를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noInputDataInSnapshot`**
  - EN: No input data in snapshot
  - KO: 스냅샷에 입력 데이터가 없습니다
  - [ ] OK    Fix: 

- **`noLFOPresetDataInFile`**
  - EN: No LFO preset data found in file
  - KO: 파일에서 LFO 프리셋 데이터를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noNetworkDataInFile`**
  - EN: No network data found in file
  - KO: 파일에서 네트워크 데이터를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noNetworkSections`**
  - EN: No network sections found in file
  - KO: 파일에서 네트워크 섹션을 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noOutputDataInFile`**
  - EN: No output data found in file
  - KO: 파일에서 출력 데이터를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noProjectFolder`**
  - EN: No project folder specified
  - KO: 프로젝트 폴더가 지정되지 않았습니다
  - [ ] OK    Fix: 

- **`noReverbDataInFile`**
  - EN: No reverb data found in file
  - KO: 파일에서 리버브 데이터를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noScopeDataInTemplate`**
  - EN: No scope data found in template file
  - KO: 템플릿 파일에서 범위 데이터를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`noSystemDataInFile`**
  - EN: No valid system data found in file: {path}
  - KO: 파일에서 유효한 시스템 데이터를 찾을 수 없습니다: {path}
  - [ ] OK    Fix: 

- **`noValidProjectFolder`**
  - EN: No valid project folder
  - KO: 유효한 프로젝트 폴더가 없습니다
  - [ ] OK    Fix: 

- **`prefixEffects`**
  - EN: Effects: 
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixInputs`**
  - EN: Inputs: 
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixNetwork`**
  - EN: Network: 
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixOutputs`**
  - EN: Outputs: 
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixReverbs`**
  - EN: Reverbs: 
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixSystem`**
  - EN: System: 
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reservedSnapshotName`**
  - EN: Not a usable snapshot name: {name}. Windows reserves it for a device (CON, PRN, AUX, NUL, COM1-9, LPT1-9), or it holds one of < > " | ? * or a control character.
  - KO: 사용할 수 없는 스냅샷 이름입니다: {name}. Windows가 장치용으로 예약한 이름(CON, PRN, AUX, NUL, COM1-9, LPT1-9)이거나 < > " | ? * 중 하나 또는 제어 문자가 들어 있습니다.
  - [ ] OK    Fix: 

- **`snapshotDoesNotExist`**
  - EN: Snapshot does not exist
  - KO: 스냅샷이 존재하지 않습니다
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot not found
  - KO: 스냅샷을 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`snapshotNotFoundNamed`**
  - EN: Snapshot not found: {name}
  - KO: 스냅샷을 찾을 수 없습니다: {name}
  - [ ] OK    Fix: 

- **`unusableSnapshotName`**
  - EN: Not a usable snapshot name: {name}. A name cannot contain /, \ or :
  - KO: 사용할 수 없는 스냅샷 이름입니다: {name}. 이름에는 /, \, : 를 사용할 수 없습니다
  - [ ] OK    Fix: 

## `fileManager.warnings`

- **`listsDiffer`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check their hardware patch, then store the complete config.
  - KO: system.xml과 {file}의 채널 목록이 다릅니다({channels}). 쇼에는 모두 들어 있습니다. 하드웨어 패치를 확인한 다음 전체 설정을 저장하세요.
  - [ ] OK    Fix: 

- **`listsDifferNoPatch`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check them, then store the complete config.
  - KO: system.xml과 {file}의 채널 목록이 다릅니다({channels}). 쇼에는 모두 들어 있습니다. 확인한 다음 전체 설정을 저장하세요.
  - [ ] OK    Fix: 

- **`noLastShow`**
  - EN: No show is opened: there is no last show to open.
  - KO: 열린 쇼가 없습니다: 마지막으로 연 쇼가 없습니다.
  - [ ] OK    Fix: 

- **`noShowAt`**
  - EN: No show is opened: there is none at {path}
  - KO: 열린 쇼가 없습니다: {path}에 쇼가 없습니다
  - [ ] OK    Fix: 

- **`notOpened`**
  - EN: (not opened)
  - KO: (열지 않음)
  - [ ] OK    Fix: 

## `headTrackerSetup`

- **`checkingDongle`**
  - EN: Written. Waiting for the dongle to answer...
  - KO: 기록했습니다. 동글의 응답을 기다리는 중...
  - [ ] OK    Fix: 

- **`checkingUnit`**
  - EN: Written. Waiting for the dongle to hear the head unit...
  - KO: 기록했습니다. 동글이 헤드 유닛을 수신하기를 기다리는 중...
  - [ ] OK    Fix: 

- **`dongleCurrent`**
  - EN: Dongle: firmware {version}
  - KO: 동글: 펌웨어 {version}
  - [ ] OK    Fix: 

- **`dongleIncompatible`**
  - EN: The connected dongle does not work with this app. Set it up again.
  - KO: 연결된 동글은 이 앱에서 작동하지 않습니다. 다시 설정하십시오.
  - [ ] OK    Fix: 

- **`dongleOther`**
  - EN: Dongle: firmware {version}. This app brings {wanted}: set the dongle up again, and all head units too.
  - KO: 동글: 펌웨어 {version}. 이 앱에는 {wanted}이(가) 포함되어 있습니다. 동글과 모든 헤드 유닛을 다시 설정하십시오.
  - [ ] OK    Fix: 

- **`dongleSilent`**
  - EN: The firmware is written, but the dongle does not answer. Disconnect it, connect it again, and close other programs that use it.
  - KO: 펌웨어를 기록했지만 동글이 응답하지 않습니다. 분리했다가 다시 연결하고, 동글을 사용하는 다른 프로그램을 종료하십시오.
  - [ ] OK    Fix: 

- **`dongleWorks`**
  - EN: The dongle works, with firmware {version}. Label it, because all boards look the same. Now set up the head units.
  - KO: 동글이 작동합니다(펌웨어 {version}). 보드가 모두 똑같이 생겼으므로 라벨을 붙이십시오. 이제 헤드 유닛을 설정하십시오.
  - [ ] OK    Fix: 

- **`found`**
  - EN: Board found on {drive}. What should it be?
  - KO: {drive}에서 보드를 찾았습니다. 무엇으로 사용하시겠습니까?
  - [ ] OK    Fix: 

- **`foundNoSensor`**
  - EN: Board found on {drive}. It has no motion sensor, so it can only be a dongle.
  - KO: {drive}에서 보드를 찾았습니다. 모션 센서가 없어 동글로만 사용할 수 있습니다.
  - [ ] OK    Fix: 

- **`intro`**
  - EN: Makes a Seeed XIAO nRF52840 Sense into the dongle, which stays on the computer, or into a head unit. Connect one board by USB and press its reset button (RST) twice quickly.
  - KO: Seeed XIAO nRF52840 Sense를 컴퓨터에 연결해 두는 동글이나 헤드 유닛으로 만듭니다. 보드 하나만 USB로 연결하고 리셋 버튼(RST)을 빠르게 두 번 누르십시오.
  - [ ] OK    Fix: 

- **`noDongle`**
  - EN: No dongle connected.
  - KO: 연결된 동글이 없습니다.
  - [ ] OK    Fix: 

- **`noDrive`**
  - EN: If no board is found, try another USB cable: many only carry power.
  - KO: 보드를 찾을 수 없으면 다른 USB 케이블을 사용해 보십시오. 전원만 공급하는 케이블이 많습니다.
  - [ ] OK    Fix: 

- **`noUnits`**
  - EN: No head unit is heard. One with other firmware may not be: set it up again.
  - KO: 수신되는 헤드 유닛이 없습니다. 펌웨어가 다르면 수신되지 않을 수 있습니다. 다시 설정하십시오.
  - [ ] OK    Fix: 

- **`notChecked`**
  - EN: The firmware is written, but could not be checked: no dongle was connected. With one, the head unit appears below.
  - KO: 펌웨어를 기록했지만 연결된 동글이 없어 확인하지 못했습니다. 동글을 연결하면 헤드 유닛이 아래에 표시됩니다.
  - [ ] OK    Fix: 

- **`otherBoard`**
  - EN: The board on {drive} is not a XIAO nRF52840 ({board}).
  - KO: {drive}의 보드는 XIAO nRF52840이 아닙니다({board}).
  - [ ] OK    Fix: 

- **`otherDongle`**
  - EN: The firmware is written, but the dongle that answers has firmware {version}. Is another dongle connected?
  - KO: 펌웨어를 기록했지만 응답한 동글의 펌웨어는 {version}입니다. 다른 동글이 연결되어 있습니까?
  - [ ] OK    Fix: 

- **`receiverOff`**
  - EN: USB head trackers are switched off in the settings file (headtrackUsbEnabled).
  - KO: USB 헤드 트래커가 설정 파일에서 꺼져 있습니다(headtrackUsbEnabled).
  - [ ] OK    Fix: 

- **`several`**
  - EN: More than one board is in setup mode. Leave only one connected.
  - KO: 설정 모드의 보드가 둘 이상입니다. 하나만 연결해 두십시오.
  - [ ] OK    Fix: 

- **`unitSilent`**
  - EN: The firmware is written, but the dongle does not hear the head unit. Keep it powered and near the dongle, and try again.
  - KO: 펌웨어를 기록했지만 동글이 헤드 유닛을 수신하지 못합니다. 전원을 켠 채 동글 가까이에 두고 다시 시도하십시오.
  - [ ] OK    Fix: 

- **`unitSilentOldDongle`**
  - EN: The firmware is written, but the dongle has firmware {version} and may not hear the head unit. Set up the dongle with {wanted} too.
  - KO: 펌웨어를 기록했지만 동글의 펌웨어가 {version}이라서 헤드 유닛을 수신하지 못할 수 있습니다. 동글도 {wanted}(으)로 설정하십시오.
  - [ ] OK    Fix: 

- **`unitWorks`**
  - EN: Head unit {unit} works, with firmware {version}. Label it with this name: it is now in the Head Tracking list.
  - KO: 헤드 유닛 {unit}이(가) 작동합니다(펌웨어 {version}). 이 이름으로 라벨을 붙이십시오. 이제 Head Tracking 목록에 표시됩니다.
  - [ ] OK    Fix: 

- **`unitsHeard`**
  - EN: Head units heard: {units}
  - KO: 수신 중인 헤드 유닛: {units}
  - [ ] OK    Fix: 

- **`versionNote`**
  - EN: This app brings firmware {version}. Set up the dongle and all head units with it: boards with different firmware may not hear each other.
  - KO: 이 앱에는 펌웨어 {version}이(가) 포함되어 있습니다. 동글과 모든 헤드 유닛을 이 버전으로 설정하십시오. 펌웨어가 다른 보드끼리는 서로 통신하지 못할 수 있습니다.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for a board in setup mode...
  - KO: 설정 모드의 보드를 기다리는 중...
  - [ ] OK    Fix: 

- **`writeFailed`**
  - EN: The firmware could not be written ({reason}). Press the board's reset button twice quickly and try again.
  - KO: 펌웨어를 기록하지 못했습니다({reason}). 보드의 리셋 버튼을 빠르게 두 번 누르고 다시 시도하십시오.
  - [ ] OK    Fix: 

- **`writing`**
  - EN: Writing the firmware. Leave the board connected...
  - KO: 펌웨어를 쓰는 중입니다. 보드를 연결해 두십시오...
  - [ ] OK    Fix: 

## `help.admOsc`

- **`body`**
  - EN: ADM-OSC is a protocol aiming to improve interoperability for spatial sound. It sends Cartesian positions (X, Y, Z) or polar values (AED for Azimuth, Elevation, Distance) from the console or from a DAW's automation curves.\nData is sent normalised:\n- between -1.0 and 1.0 for X, Y and Z;\n- between 0.0 to 1.0 for distance,\n- between -180° to 180° for Azimuth\n- between -90° to 90° for elevation.\nThe origin point can be moved and the mapping can also be adjusted in different segments for the inner and outer parts of the stage.\nWhen dragging the handles on the graphs, holding the shift key will apply symmetrical adjustments on the opposite side.
  - KO: ADM-OSC 매핑\n\nADM-OSC는 공간 음향의 상호 운용성을 향상시키기 위한 프로토콜입니다. 콘솔이나 DAW의 오토메이션 커브에서 직교 좌표(X, Y, Z) 또는 극좌표 값(AED: 방위각, 고도, 거리)을 전송합니다.\n데이터는 정규화되어 전송됩니다:\n- X, Y, Z는 -1.0에서 1.0 사이\n- 거리는 0.0에서 1.0 사이\n- 방위각은 -180°에서 180° 사이\n- 고도는 -90°에서 90° 사이\n원점을 이동할 수 있으며 매핑은 스테이지의 안쪽과 바깥쪽에 대해 다른 세그먼트로 조정할 수 있습니다.\n그래프의 핸들을 드래그할 때 Shift 키를 누르면 반대쪽에 대칭 조정이 적용됩니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: ADM-OSC Mappings
  - KO: ADM-OSC Mappings
  - [ ] OK    Fix: 

## `help.automOtion`

- **`body`**
  - EN: One time movement can also be programmed and triggered manually or triggered by sound level.\nThe coordinates are either relative from the start position or absolute relative to the origin point.\nThe input can either stay at the end position or revert to the starting position.\nInput position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.\nFor audio level triggering select the sound level above which the movement will start. When the sound drops below the reset level the movement will be rearmed, ready to be triggered again. New movement automation will not be possible while the input is moving.
  - KO: 일회성 움직임을 프로그래밍하고 수동 또는 사운드 레벨로 트리거할 수 있습니다.\n좌표는 시작 위치에서의 상대값 또는 원점에 대한 절대값입니다.\n입력은 끝 위치에 머물거나 시작 위치로 돌아갈 수 있습니다.\n이동 중에는 위치를 변경할 수 없지만, 입력과의 상호작용은 위치 오프셋을 변경합니다.\n오디오 레벨 트리거의 경우 움직임이 시작될 임계값을 선택합니다. 사운드가 리셋 레벨 아래로 떨어지면 움직임이 재준비됩니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: AutomOtion
  - KO: AutomOtion
  - [ ] OK    Fix: 

## `help.binaural`

- **`body`**
  - EN: The Binaural renderer is used for:\n- listening to a rough spatial mix on headphones,\n- creating a mix for stereo output,\n- listening to a single soloed track through the spatial processing.\nThis may take the place of your master mix if it's only feeding headphones and media mix.\n\nRender Mode selects the algorithm: ORTF (legacy) emulates a virtual microphone pair; Structural HRTF is a parametric head model (adjust Head Radius to your head); SOFA file renders measured HRTFs — the built-in SADIE II KU100 set or your own SOFA files imported into the project.\n\nOrbit and Head Yaw are two different things, and it matters. Orbit is WHERE YOU SIT: it moves the listener around a circle of Listener Distance about the stage origin, always facing the origin. It does not turn your head — it walks you around the room, so every source changes distance and gets louder or quieter. Head Yaw turns you on the spot from that seat. The Map shows the listener as a head glyph so you can see which one you moved.\n\nHead Tracking rotates the scene with your head so it stays anchored to the stage. Select Webcam (camera-based, no extra hardware) or, when a USB receiver is connected, a head tracker itself — every tracker in range appears as its own entry. Look at the stage center and press Set Zero to calibrate; the Head Yaw dial and the live readout below the selector both follow the tracker. Yaw is measured from your seat, so zero always means facing the origin and changing Orbit re-aims the tracker's zero with you. Manual orientation uses the yaw/pitch/roll values from the Listener Geometry panel (head glyph button) instead.\n\nIn the HRTF modes the spatialised reverb is also rendered at the node positions (studio preview only, balanced by the reverb level); the listener placement (orbit, sideways offset, ear height) lives in the Listener Geometry panel. Note ORTF (legacy) ignores the sideways offset and ear height and always uses 1.5 m, so switching between it and an HRTF mode can move the listener. Delay and level settings allow you to eventually match the sound at the FOH position.
  - KO: 바이노럴 렌더러\n\nBinaural Renderer 용도:\n- 헤드폰으로 대략적인 공간 믹스 청취\n- 스테레오 출력용 믹스 생성\n- 솔로 트랙을 공간 처리로 청취\n헤드폰과 미디어 믹스만 사용하는 경우 마스터 믹스를 대체할 수 있습니다.\n청취 위치는 원점에서의 깊이와 방향으로 조정할 수 있습니다. 딜레이와 레벨 설정으로 FOH 위치의 사운드에 맞출 수 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Binaural Renderer
  - KO: Binaural Renderer
  - [ ] OK    Fix: 

## `help.clusters`

- **`body`**
  - EN: Clusters are groups of inputs that can be manipulated and animated as a whole.\nEach input can only be part of one cluster.\nEach cluster can only have one input with tracking fully enabled. Then this input will become the reference points for the cluster.\nIf no input with tracking is part of the cluster then there are two modes for the reference point of the cluster. Either the first input assigned in the list becomes the reference or the barycentre, in other words the center of gravity or the middle of the shape formed by the assigned inputs.\nAll inputs of the clusters can be moved by dragging the reference point. The individual inputs (other than a first input that would be a reference point) can still be adjusted individually. Dragging an input with tracking activated that is also a reference point for a cluster will affect its position offset and the position of the other inputs of the cluster normally.\nAll inputs in a cluster can be rotated or scaled around the reference point.\nAll clusters can be assigned an animation via an LFO. The positions X, Y and Z, the rotation and scale of the cluster can be controlled. The LFO has a period and a phase setting. Each individual parameter has shape, amplitude, rate and phase. The LFO settings can be assigned to pads for a quick recall. A right click will store the LFO parameters to a pad. Double clicking the top of the pad will allow to edit the name of the preset. Clicking or tapping a pad will recall the settings whether the LFO is running or not, but it will not start it if is isn't. A double click/tap will load and start the LFO.\nAll input clusters share the same set of LFO presets.
  - KO: 클러스터는 전체적으로 조작하고 애니메이션할 수 있는 입력 그룹입니다.\n각 입력은 하나의 클러스터에만 속할 수 있습니다.\n각 클러스터에는 트래킹이 완전히 활성화된 입력이 하나만 있을 수 있으며, 이 입력이 기준점이 됩니다.\n트래킹 입력이 없으면 기준점에 두 가지 모드가 있습니다: 목록의 첫 번째 입력 또는 할당된 입력의 무게중심입니다.\n기준점을 드래그하여 모든 입력을 이동할 수 있습니다. 개별 입력도 별도로 조정 가능합니다. 트래킹이 활성화되고 기준점인 입력을 드래그하면 위치 오프셋과 클러스터의 다른 입력 위치가 정상적으로 영향을 받습니다.\n클러스터의 모든 입력을 기준점을 중심으로 회전하거나 크기를 조정할 수 있습니다.\n모든 클러스터에 LFO 애니메이션을 할당할 수 있습니다. X, Y, Z 위치, 회전, 스케일을 제어할 수 있습니다. LFO 설정을 패드에 할당하여 빠르게 불러올 수 있습니다. 오른쪽 클릭으로 LFO 매개변수를 패드에 저장합니다. 패드 상단을 더블클릭하면 프리셋 이름을 편집할 수 있습니다. 패드를 클릭하거나 탭하면 LFO 실행 여부와 관계없이 설정을 불러오지만, 중지된 LFO를 시작하지는 않습니다. 더블클릭/탭으로 LFO를 로드하고 시작합니다.\n모든 클러스터는 같은 LFO 프리셋 세트를 공유합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Clusters
  - KO: 클러스터
  - [ ] OK    Fix: 

## `help.diagnostics`

- **`body`**
  - EN: The diagnostic tools are hidden by default: long-press the Diagnostics button below to show or hide them. They appear automatically when the previous session did not shut down cleanly.\nTo send feedback or report a problem, click Report Issue: it opens the project's GitHub issue tracker in your browser. Describe what happened, what you expected and the steps to reproduce it, then attach the exported diagnostic data.\nExport Logs copies the useful data to a WFS-DIY-logs folder at the location you choose: the logs of the current and up to five previous sessions, plus the application settings file. Attach this folder (or a zip of it) to your report.\nThe session logs contain start-up information (application version, operating system, CPU, channel counts), project loading, network activity and errors. No audio is ever recorded.\nOpen Log Folder shows the raw session logs on disk (the WFS-DIY/logs folder in the user application data directory), useful to find a specific session.\nCopy System Info puts a short summary on the clipboard — application version, operating system, CPU and the current audio device with its sample rate and buffer size — ready to paste into an issue.
  - KO: 진단 도구는 기본적으로 숨겨져 있습니다. 아래 Diagnostics 버튼을 길게 누르면 표시하거나 숨길 수 있습니다. 이전 세션이 정상적으로 종료되지 않은 경우 자동으로 표시됩니다.\n피드백을 보내거나 문제를 신고하려면 '문제 신고'(Report Issue)를 클릭하세요. 브라우저에서 프로젝트의 GitHub 이슈 트래커가 열립니다. 무슨 일이 있었는지, 무엇을 기대했는지, 재현 단계를 설명하고 내보낸 진단 데이터를 첨부하세요.\n'로그 내보내기'(Export Logs)는 선택한 위치의 WFS-DIY-logs 폴더에 유용한 데이터를 복사합니다. 현재 세션과 최대 5개의 이전 세션 로그, 그리고 애플리케이션 설정 파일이 포함됩니다. 이 폴더(또는 zip)를 신고에 첨부하세요.\n세션 로그에는 시작 정보(앱 버전, 운영 체제, CPU, 채널 수), 프로젝트 로드, 네트워크 활동 및 오류가 기록됩니다. 오디오는 절대 녹음되지 않습니다.\n'로그 폴더 열기'(Open Log Folder)는 디스크의 원본 세션 로그(사용자 애플리케이션 데이터의 WFS-DIY/logs 폴더)를 표시합니다. 특정 세션을 찾을 때 유용합니다.\n'시스템 정보 복사'(Copy System Info)는 앱 버전, 운영 체제, CPU, 현재 오디오 장치(샘플링 레이트와 버퍼 크기)의 짧은 요약을 클립보드에 복사합니다. 이슈에 바로 붙여넣을 수 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Diagnostics & Feedback
  - KO: 진단 및 피드백
  - [ ] OK    Fix: 

## `help.effects`

- **`body`**
  - EN: An effects channel is a chain of eleven modules (distortion, two EQs, two dynamics, chorus/flanger, phaser, tremolo, reverb, multitap delay, bitcrusher) fed by inputs and by other effects through the sends matrix. Its output is a RETURN placed on the stage like an input: it renders through the WFS arrays from its own position, with the same feed orientation, attenuation law and mutes an input has.\nThe header mirrors the Reverb tab: channel selector, name, map visibility, Edit on Map, Solo Effects, Mute, Solo and the emergency Clear (long-press; hold Ctrl to clear every chain). The three dots are the engine's word on this channel: loop guard tripped, part of a feedback cycle, fed by an input (the entry point of its bunch).\nLink groups are not like reverbs, which are one system: a channel in a group shares its chain (order, bypasses, module parameters) with the other members by each member's link mode - Absolute copies, Relative keeps the offset, Off receives nothing - while its movements, sends, mutes and position never propagate. Ctrl-drag any control to edit this channel alone. Mute Group mutes every member once and leaves each independently editable.
  - KO: 이펙트 채널은 11개 모듈(디스토션, EQ 2개, 다이내믹스 2개, 코러스/플랜저, 페이저, 트레몰로, 리버브, 멀티탭 딜레이, 비트크러셔)의 체인으로, 센드 매트릭스를 통해 입력과 다른 이펙트로부터 신호를 받습니다. 출력은 입력처럼 무대에 배치되는 리턴이며, 자신의 위치에서 WFS 어레이로 재생되고 방향, 감쇠 법칙, 뮤트도 입력과 같습니다.\n헤더는 Reverb 탭과 같습니다: 채널 선택, 이름, 맵 표시, Edit on Map, Solo Effects, Mute, Solo, 비상용 Clear(길게 누름; Ctrl을 누른 채로 모든 체인 비우기). 세 개의 점은 이 채널에 대한 엔진 상태를 나타냅니다: 루프 가드 작동, 피드백 루프의 일부, 입력에서 신호를 받음(해당 묶음의 진입점).\n링크 그룹은 하나의 시스템인 리버브와 다릅니다. 그룹에 속한 채널은 각 멤버의 링크 모드에 따라 체인(순서, 바이패스, 모듈 매개변수)을 다른 멤버와 공유합니다 — Absolute: 복사, Relative: 차이 유지, Off: 수신 안 함. 반면 움직임, 센드, 뮤트, 위치는 전파되지 않습니다. Ctrl을 누른 채 컨트롤을 드래그하면 이 채널만 편집합니다. Mute Group 버튼은 각 멤버를 한 번씩 음소거하고 각각을 따로 편집할 수 있게 둡니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects
  - KO: 이펙트
  - [ ] OK    Fix: 

## `help.effectsChain`

- **`body`**
  - EN: The strip shows the eleven modules in their current order: click a tile to edit that module, drag it left or right to move it in the chain. The dot on a tile says whether the module is ON, the bar shows its output level (gain reduction for Dynamics). The badge above says who else hears an edit; beside it the chain bypass (click-free, latency held) and the chain's latency.\nEach module's controls come from the CSV that documents them. The EQs add an interactive display and six band strips with Flatten and per-band Reset long-presses; the Dynamics add a gain-reduction meter; the delay adds its eight tap rows (dormant taps and Pattern-mode times dimmed); the reverb adds models and presets: the Model menu picks the reverb itself (FDN, Plate, Modulated Hall or Shimmer) and only that model's controls are shown, and a preset sets the model, the early reflections and the room at once - editing any of those values turns it back to Custom, while Tone and Mix stay as you set them.
  - KO: 스트립에는 11개 모듈이 현재 순서대로 표시됩니다. 타일을 클릭하면 해당 모듈을 편집하고, 좌우로 드래그하면 체인 안에서 이동합니다. 타일의 점은 모듈이 켜져 있는지, 막대는 출력 레벨(다이내믹스는 게인 리덕션)을 나타냅니다. 위쪽 배지는 편집 내용을 누가 함께 듣는지 알려 주고, 그 옆에는 체인 바이패스(클릭 노이즈 없음, 레이턴시 유지)와 체인의 레이턴시가 있습니다.\n각 모듈의 컨트롤은 해당 모듈을 문서화한 CSV에서 가져옵니다. EQ에는 인터랙티브 디스플레이와 6개 밴드 스트립(Flatten 및 밴드별 Reset 길게 누르기)이 추가되고, 다이내믹스에는 게인 리덕션 미터가, 딜레이에는 8개 탭 행(사용하지 않는 탭과 Pattern 모드의 시간은 흐리게 표시)이, 리버브에는 모델과 프리셋이 추가됩니다. Model 메뉴에서 리버브 자체(FDN, Plate, Modulated Hall 또는 Shimmer)를 고르면 해당 모델의 컨트롤만 표시되며, 프리셋은 모델, 초기 반사음, 룸을 한 번에 설정합니다. 이 값 중 어느 하나라도 편집하면 Custom으로 돌아가며, Tone과 Mix는 설정한 값 그대로 유지됩니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Chain
  - KO: 이펙트 체인
  - [ ] OK    Fix: 

## `help.effectsMovements`

- **`body`**
  - EN: The LFO and AutomOtion of an effect return, laid out as the Inputs tab lays out the same two blocks. Both travel as OFFSETS the calculation engine adds to the authored position, and the two add to each other: the return always comes home, and the position you set is never overwritten.\nThere is no Stay/Return (a movement that ended somewhere else would move the room itself), no gyrophone (a return has no brightness cone to rotate) and no jitter. The feed geometry follows the base position; only the return follows base + offsets.
  - KO: 이펙트 리턴의 LFO와 AutomOtion으로, Inputs 탭이 같은 두 블록을 배치하는 방식 그대로 배치되어 있습니다. 둘 다 계산 엔진이 설정한 위치에 더하는 오프셋으로 전달되며 서로 합쳐집니다. 리턴은 항상 제자리로 돌아오고 설정한 위치는 절대 덮어쓰이지 않습니다.\nStay/Return은 없으며(다른 곳에서 끝나는 움직임은 룸 자체를 움직이게 됩니다), 자이로폰(리턴에는 회전시킬 밝기 콘이 없습니다)과 지터도 없습니다. 피드 기하는 기준 위치를 따르고, 기준 위치 + 오프셋을 따르는 것은 리턴뿐입니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Movements
  - KO: 이펙트 움직임
  - [ ] OK    Fix: 

## `help.effectsSends`

- **`body`**
  - EN: The whole sends matrix, not one row: every input and every effect return as a source row, every effect as a destination column. Click a cell to switch a send, drag up or down to set its level (Shift = fine), right-click to type the level in dB, use the wheel to nudge. The hatched diagonal is an effect feeding itself, which is refused.\nThe selected effect's column is highlighted and the two buttons switch every send into it. A green badge marks a column fed by an input - the entry point of its bunch - and an amber one a column inside a feedback cycle. The loop guard (Settings) mutes a feed that runs away; Clear on the header flushes a chain that already has.
  - KO: 한 행이 아니라 센드 매트릭스 전체입니다. 모든 입력과 모든 이펙트 리턴이 소스 행이고, 모든 이펙트가 대상 열입니다. 셀을 클릭하면 센드를 켜거나 끄고, 위아래로 드래그하면 레벨을 설정하며(Shift = 미세 조정), 마우스 오른쪽 버튼으로 클릭해 레벨을 dB로 입력하고, 휠로 조금씩 조절합니다. 빗금 친 대각선은 이펙트가 자기 자신에게 신호를 보내는 경우로, 허용되지 않습니다.\n선택한 이펙트의 열이 강조 표시되며, 두 버튼은 그 열로 들어가는 모든 센드를 한 번에 켜거나 끕니다. 녹색 배지는 입력에서 신호를 받는 열(해당 묶음의 진입점)을, 주황색 배지는 피드백 사이클 안에 있는 열을 나타냅니다. 루프 가드(Settings)는 폭주하는 피드를 음소거하고, 헤더의 Clear는 이미 폭주한 체인을 비웁니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Matrix
  - KO: 이펙트 매트릭스
  - [ ] OK    Fix: 

## `help.effectsSettings`

- **`body`**
  - EN: The nine settings every effects channel shares: the eight link-group names and the mode a NEW channel is stamped with; whether effects feed each other geometrically or through the matrix alone; the worker threads, the return cushion, the loop guard and its ceiling, the longest delay any chain may buffer, and the compute device of the feed stage.\nEverything here except the loop-guard switch applies at the next Processing start, because the engine reads these settings when it prepares. Re-layout (long-press) lays every effect return out on the default ring again and hands the positions back to the application.
  - KO: 모든 이펙트 채널이 공유하는 9개 설정입니다. 8개 링크 그룹 이름과 새 채널에 부여되는 모드, 이펙트끼리 기하학적으로 또는 매트릭스만으로 신호를 주고받을지, 워커 스레드, 리턴 쿠션, 루프 가드와 그 상한, 체인이 버퍼링할 수 있는 가장 긴 딜레이, 그리고 피드 단계의 연산 장치입니다.\n루프 가드 스위치를 제외한 모든 설정은 엔진이 준비할 때 읽기 때문에 다음 Processing 시작 시 적용됩니다. Re-layout(길게 누름)은 모든 이펙트 리턴을 기본 링에 다시 배치하고 위치를 애플리케이션에 되돌려 줍니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Settings
  - KO: 이펙트 설정
  - [ ] OK    Fix: 

## `help.floorReflections`

- **`body`**
  - EN: Simulating the floor reflections improves the naturalness of the sound. We don't expect sounds to play in a soundproof anechoic chamber. This setting helps recreate the expected floor reflections.\nThe level of the floor reflections can be adjusted as well as the low cut and the high frequency shelf filters. Diffusion adds a bit of chaos to simulate the unevenness of the floor.
  - KO: 바닥 반사를 시뮬레이션하면 소리의 자연스러움이 향상됩니다. 방음 무향실에서 소리가 재생되는 것을 기대하지 않습니다. 이 설정은 예상되는 바닥 반사를 재현하는 데 도움이 됩니다.\n바닥 반사의 레벨은 로우컷 필터 및 고주파 쉘프 필터와 함께 조정할 수 있습니다. 디퓨전은 바닥의 불균일함을 시뮬레이션하기 위해 약간의 카오스를 추가합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Floor Reflections
  - KO: Floor Reflections
  - [ ] OK    Fix: 

## `help.gradientMap`

- **`body`**
  - EN: Gradient maps allow to control attenuation, height and high frequency filtering (shelf with a smooth slope centered at 1kHz) depending on the X, Y position. For example, you can fade out a sound when entering a certain zone, you can have high frequency roll-off when moving away from the front of the stage, you can automatically adjust the height of an actor even when they are standing on elevated platforms without having to control height manually.\nThere are three layers for attenuation, height and HF shelf. They can be toggled on and off and they also can be hidden. The focused layer will look dimmed if disabled. Unfocused layers will look dimmed if active and only the shape outlines will be visible if they are deactivated.\nEach layer has a mapping control for white and black to adjust the range of the effect. The curve setting adjusts the transition.\nEach layer can have editable shapes (rectangle, ellipse or polygon) with either a single shade of grey, a linear gradient or a radial gradient. End points of the gradients can be adjusted.\nWhen creating a polygon click for each corner. Double-clicking will create a last corner and close the shape.\nDouble-clicking an existing point on a rectangle or a polygon will remove this corner. Double-clicking on a side will add a new point.\nThe scale and rotation of each shape can be edited for its center or from the origin point.\nWhen enabled the corner points of the rectangles and polygons can also be edited individually.\nShapes and layers can be copied to another layer on the same input or any other input.\nGradient map settings are stored in the input files.
  - KO: 그래디언트 맵은 X, Y 위치에 따라 감쇠, 높이, 고주파 필터링(1kHz 중심의 부드러운 슬로프 쉘프)을 제어할 수 있습니다. 예를 들어 특정 구역에 진입할 때 소리를 페이드아웃하거나, 무대 전면에서 멀어질 때 고주파 롤오프를 적용하거나, 높은 플랫폼 위의 배우 높이를 자동 조정할 수 있습니다.\n감쇠, 높이, HF 쉘프의 3개 레이어가 있습니다. 켜기/끄기 전환과 숨기기가 가능합니다.\n각 레이어에는 효과 범위를 조정하는 흰색/검정 매핑 컨트롤이 있습니다. 커브 설정으로 전환을 조정합니다.\n각 레이어에 편집 가능한 도형(사각형, 타원, 다각형)을 배치할 수 있으며, 단색 회색, 선형 그래디언트, 방사형 그래디언트를 사용할 수 있습니다.\n다각형 생성 시 각 모서리를 클릭하고 더블클릭으로 닫습니다.\n기존 점을 더블클릭하면 삭제, 변을 더블클릭하면 새 점이 추가됩니다.\n도형과 레이어는 다른 레이어로 복사할 수 있습니다.\n설정은 입력 파일에 저장됩니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Gradient Maps
  - KO: Gradient Maps
  - [ ] OK    Fix: 

## `help.inputAdvanced`

- **`body`**
  - EN: - Sidelines and Fringe enable muting when an input comes close to the limits of a rectangular stage (except downstage).\n- Tracking can be enabled and the ID of the tracker can be selected. The amount of smoothing on the position can also be adjusted.\n- Maximum Speed can be engaged and the speed limit adjusted. The system will apply a gradual acceleration and deceleration when the movement starts and finishes. When Path is enabled, the system will track the path followed by the input and will not go in a straight line to the final position. This is especially handy if movements have to be operated manually.\n- Height Factor lets you work in 2D, when set to 0%, or full 3D, when set at 100%, and anything in between. It's the ratio of the height in the level and delay calculations. If you wish to use floor reflections, set it to 100% and use the parallax correction of the output parameters.
  - KO: - 사이드라인과 프린지는 입력이 직사각형 무대의 경계에 접근할 때 음소거를 가능하게 합니다 (관객 측 제외).\n- 트래킹을 활성화하고 트래커 ID를 선택할 수 있습니다. 위치 평활화도 조정할 수 있습니다.\n- 최대 속도를 적용하고 속도 제한을 조정할 수 있습니다. 시스템은 움직임 시작과 끝에서 점진적인 가속과 감속을 적용합니다. 경로 모드가 활성화되면 시스템은 입력이 취한 경로를 따르고 최종 위치까지 직선으로 이동하지 않습니다. 움직임을 수동으로 조작해야 하는 경우 특히 유용합니다.\n- 높이 계수는 0%로 설정될 때 2D, 100%로 설정될 때 완전한 3D 및 그 사이의 모든 값으로 작업할 수 있게 합니다. 이는 레벨 및 지연 계산에서 높이의 비율입니다. Floor Reflections를 사용하려면 100%로 설정하고 출력 매개변수의 시차 보정을 사용하세요.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Controls
  - KO: 고급 제어
  - [ ] OK    Fix: 

## `help.inputBasic`

- **`body`**
  - EN: Inputs have a wide variety of settings to account for different situations necessitating realistic sound reinforcement or creative tools for sound design.\n- Input level can be adjusted.\n- Inputs can be delayed or they can try to take into account specific latency (digital processing of wireless transmission or digital effects) and compensate for it to better align the amplification and the acoustic sound.\n- Minimal Latency can be toggled instead of Acoustic Precedence. On the other hand this tries to let the sound out through the system as soon as possible. The system scans this input's feeds to the outputs for lowest delay and subtracts it from all delays and bypasses additional Haas effect. Here the idea would be to beat the acoustic sound on stage to try and place a sound in a slightly different position by altering the location first perceived.\n- The location (position and offset) for any input can be given in Cartesian, Cylindrical or Spherical coordinates independently from the stage shape or other channels.\n- The position can be constrained to the dimensions of the stage in Cartesian coordinates or to a specific distance range in polar coordinates.\n- Flip will take symmetrical position for the given coordinate around the origin point.\n- The joystick and vertical slider allow relative control of the position.\n- Inputs can be assigned to a cluster to group them for coordinated movements.
  - KO: 인풋에는 사실적인 음향 보강이나 사운드 디자인을 위한 다양한 설정이 있습니다.\n- 인풋 레벨을 조정할 수 있습니다.\n- 인풋을 지연시키거나 특정 레이턴시(무선 전송 또는 디지털 이펙트의 디지털 처리)를 고려하여 보상할 수 있습니다.\n- 음향 선행 대신 Minimal Latency를 활성화할 수 있습니다. 시스템이 가능한 빨리 소리를 출력하려고 시도합니다.\n- 위치(위치 및 오프셋)는 무대 형태나 다른 채널에 관계없이 직교, 원통 또는 구면 좌표로 지정할 수 있습니다.\n- 위치는 직교 좌표에서는 무대 크기로, 극좌표에서는 특정 거리 범위로 제한할 수 있습니다.\n- 플립은 원점을 중심으로 대칭 위치를 취합니다.\n- 조이스틱과 수직 슬라이더로 위치의 상대적 제어가 가능합니다.\n- 인풋을 클러스터에 할당하여 조정된 움직임을 위해 그룹화할 수 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Inputs Basic Parameters
  - KO: 인풋 기본 파라미터
  - [ ] OK    Fix: 

## `help.inputEffectSends`

- **`body`**
  - EN: This input's sends into the effect channels, one strip per effect: the same cells as the Effects Matrix of the Effects tab, seen from the input.\nThe fader sets the send level (-92 to 0 dB), a click on the value below it lets you type it, and the button switches the send on or off without touching the level, so a send can be muted and brought back at the level it had. The two buttons above switch every send of this input at once.\nAn effect this input feeds is an entry point of its bunch. What the effect does next - its chain, its position on stage and its sends into other effects - is set on the Effects tab.
  - KO: 이 입력에서 이펙트 채널로 가는 센드를 이펙트마다 스트립 하나로 보여 줍니다. Effects 탭의 Effects Matrix와 같은 셀을 입력 쪽에서 본 것입니다.\n페이더는 센드 레벨(-92~0 dB)을 정하고, 그 아래의 값을 클릭하면 직접 입력할 수 있으며, 버튼은 레벨을 건드리지 않고 센드를 켜거나 끄므로, 센드를 뮤트했다가 원래 레벨로 되돌릴 수 있습니다. 위의 두 버튼은 이 입력의 모든 센드를 한 번에 전환합니다.\n이 입력이 보내는 이펙트는 그 그룹의 진입점입니다. 이펙트가 그다음에 하는 일(체인, 무대 위 위치, 다른 이펙트로의 센드)은 Effects 탭에서 설정합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effect Sends
  - KO: 이펙트 센드
  - [ ] OK    Fix: 

## `help.inputHF`

- **`body`**
  - EN: When talking away, the timbre of a voice will sound less bright. Reproducing this was the initial goal here even though we usually want to have support for voices when not addressing the audience or in bi-frontal configurations. This can be put to good use for creative effects such as having a brighter reverb on a dampened direct sound.\nThe orientation of the input in azimuth and in pitch can be set as well as the angle where the high frequencies will not be filtered.\nThe HF Shelf will set the maximum attenuation in the back of the input. There is a smooth fade (like a cosine curve) from full brightness in front to damped at the rear.
  - KO: 말하는 사람이 돌아서면 목소리의 음색이 덜 밝게 들립니다. 이를 재현하는 것이 원래의 목표였으며, 관객을 향하지 않는 목소리나 양면 구성에서도 지원이 필요합니다. 감쇠된 직접음에 대해 더 밝은 리버브를 갖는 것과 같은 창의적 효과에 활용할 수 있습니다.\n인풋의 방위각과 앙각의 방향, 그리고 고주파가 필터링되지 않는 각도를 설정할 수 있습니다.\nHF 셸프는 인풋 뒤쪽의 최대 감쇠를 설정합니다. 앞의 완전한 밝기에서 뒤의 감쇠까지 부드러운 페이드(코사인 커브와 같은)가 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: High Frequency Directivity
  - KO: 고주파 지향성
  - [ ] OK    Fix: 

## `help.inputLevel`

- **`body`**
  - EN: There are two level attenuation models. One where the level decreases with the distance by a given ratio in dB/m. Otherwise the level is halved each time the distance doubles. This might be more realistic, but it may be too loud close to the source or not give enough focus. The former may be less physically accurate, it offers usually better control to have a more even and stable mix.
  - KO: 두 가지 레벨 감쇠 모델이 있습니다. 하나는 거리에 따라 dB/m의 주어진 비율로 레벨이 감소하는 것입니다. 다른 하나는 거리가 두 배가 될 때마다 레벨이 절반으로 줄어드는 것입니다. 후자가 더 사실적일 수 있지만, 음원 가까이에서 너무 크거나 충분한 포커스를 제공하지 못할 수 있습니다. 전자는 물리적으로 덜 정확할 수 있지만, 일반적으로 더 균일하고 안정적인 믹스를 위한 더 나은 제어를 제공합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Level Adjustments
  - KO: 레벨 조정
  - [ ] OK    Fix: 

## `help.inputMutes`

- **`body`**
  - EN: You can set for each output array a specific attenuation for the selected input.\nYou can mute each send to any output individually. There are macros to speed up the process.
  - KO: 어레이 감쇠 및 출력 뮤트\n\n각 출력 어레이에 대해 선택된 인풋의 특정 감쇠를 설정할 수 있습니다.\n각 센드를 모든 출력에 대해 개별적으로 뮤트할 수 있습니다. 프로세스를 빠르게 하는 매크로가 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Array Attenuation and Output Mutes
  - KO: Array Attenuation and Output Mutes
  - [ ] OK    Fix: 

## `help.lfo`

- **`body`**
  - EN: Input position can be automated. The LFO can control X, Y and Z position coordinates individually as well as the rotation of HF directivity (gyrophone).\nAdjust the global period and phase for the LFO.\nFor X, Y and Z coordinates select a shape, amplitude, rate and phase as desired. A circle in the XY plane would have sine for shape for X and for Y and an offset of ±90° between the two. A square would be the same but with keystone shapes.\nInput position can be moved while the LFO is running.
  - KO: 입력 위치를 자동화할 수 있습니다. LFO는 X, Y, Z 좌표를 개별적으로 제어하고 HF 지향성의 회전(자이로폰)도 제어할 수 있습니다.\nLFO의 전체 주기와 위상을 조정합니다.\nX, Y, Z 좌표에 대해 형태, 진폭, 속도, 위상을 선택합니다. XY 평면의 원은 X와 Y에 사인파를 사용하고 ±90° 오프셋을 설정합니다.\nLFO 작동 중에도 입력 위치를 이동할 수 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Input LFO
  - KO: 입력 LFO
  - [ ] OK    Fix: 

## `help.liveSource`

- **`body`**
  - EN: A loud source on stage may not need much reinforcement through the nearby speakers. Imagine an opera singer near the edge of the stage. Normally the level distribution would make the level louder near the input position. But if it is already loud enough we should be able to not over-amplify it. This function manages this.\nThe radius and shape describe how to attenuate the level for a specific source for speakers within the radius of influence of this input. There are various shapes: a V shaped linear effect; a U shape for fast decrease within the radius; a tight V effect or a mix of the previous (sine).\nThe attenuation can be constant or level dependent like a local compression reacting to transients and to average RMS level.
  - KO: 라이브 소스 테이머\n\n무대 위의 큰 소리 소스는 근처 스피커를 통한 보강이 필요 없을 수 있습니다. 무대 가장자리의 오페라 가수를 상상해 보세요. 일반적으로 레벨 분배는 입력 위치 근처에서 더 크게 만듭니다. 하지만 이미 충분히 크다면 과도하게 증폭하지 않아야 합니다. 이 기능이 이를 관리합니다.\n반경과 형태는 이 입력의 영향 반경 내 스피커에 대한 레벨 감쇠 방법을 설명합니다. 다양한 형태가 있습니다: V자형 선형 효과, 빠른 감소를 위한 U자형, 좁은 V자형 또는 이전 것들의 혼합(사인).\n감쇠는 일정하거나 과도 응답과 평균 RMS 레벨에 반응하는 로컬 압축처럼 레벨 의존적일 수 있습니다.
  - [ ] OK    Fix: 

- **`legendAttenuation`**
  - EN: attenuation
  - KO: 감쇠
  - [ ] OK    Fix: 

- **`legendLinear`**
  - EN: linear
  - KO: 선형
  - [ ] OK    Fix: 

- **`legendLog`**
  - EN: log
  - KO: 로그
  - [ ] OK    Fix: 

- **`legendMaxAttenuation`**
  - EN: maximum attenuation
  - KO: 최대 감쇠
  - [ ] OK    Fix: 

- **`legendNoAttenuation`**
  - EN: no attenuation
  - KO: 감쇠 없음
  - [ ] OK    Fix: 

- **`legendPosition`**
  - EN: position of the source
  - KO: 음원 위치
  - [ ] OK    Fix: 

- **`legendRadius`**
  - EN: radius
  - KO: 반경
  - [ ] OK    Fix: 

- **`legendSine`**
  - EN: sine
  - KO: 사인
  - [ ] OK    Fix: 

- **`legendSquare`**
  - EN: square x²
  - KO: 제곱 x²
  - [ ] OK    Fix: 

- **`title`**
  - EN: Live Source Tamer
  - KO: Live Source Tamer
  - [ ] OK    Fix: 

## `help.map`

- **`body`**
  - EN: - A left click on an input or a cluster will allow to move it by dragging it. A single finger touch will do the same.\n- A left click with the shift key pressed will add or remove inputs to the selection. A double tap and drag will act the same way.\n- A left click drag will draw a selection rectangle to select multiple inputs and clusters at the same time.\n- A left double-click or tap will reset the position offset of the input.\n- A long left click or press (0.7 to 1.2 s) with no movement will switch to the input tab with the focus on the selected input on release. Moving away cancels it even if you come back, and it is ignored for 3 s after moving or editing a marker.\n- A left click away from any input will clear the selection.\n- A right click and drag will pan the view of the map. A two finger drag with no selected input or cluster will do the same if your operating system supports multitouch.\n- The mouse wheel will zoom in and out. A two finger pinch with no selected input or cluster will also zoom in and out.\n- With stereo inputs selected the mouse wheel turns their image axis instead of zooming: 5° per notch, 1° with Shift held. Hold Ctrl/Cmd to zoom as usual.\n- A middle click will reset the view to fit the stage on the map display. There is also a dedicated set of buttons to reset the view to fit all inputs and to fit the stage respectively.\n- Selected inputs and clusters can also be moved with the arrow keys for X and Y and with the PageUp and PageDown keys for height. Hardware controllers can be used too.\n- When an input is touched, a second finger nearby can rotate the input directivity and adjust the height by pinching if your operating system allows multitouch interaction.\n- When a cluster is touched, a second finger nearby can rotate the cluster and scale it by pinching.\n- When a stereo input is touched, holding Shift makes the second finger act on the stereo image instead: rotating changes the image axis and pinching changes the width.\n- The button under the levels toggle suspends every second-finger edit on inputs and clusters. Pan, zoom and reverb pair mirroring keep working. It is not saved.\n- With a Space Mouse, holding Shift while a stereo input is selected makes the twist change the image axis and the pull/push change the width, both the same way round as the second finger: pull up to spread, push down to narrow. Shift with XY still moves the input.\n- Pressing L with stereo inputs selected locks or unlocks their image orientation. Locked, the pair spreads house left/right turned by the Axis value alone and no longer follows the source around the origin.\n- Inputs, output arrays and the reverb nodes can be hidden on the map.\n- Inputs can also be locked to prevent selecting and moving them on the map. They will still be moved by clusters, network commands, tracking and hardware controllers.\n- All reverb nodes can be moved on the map if this is enabled on the reverb tab. Holding the Ctrl/Cmd key will move each pair of reverb nodes in symmetry.\n- Inputs with offsets, LFO or with speed regulation will have a temporary position marker. But the point of interaction will remain the normal marker.\n- The Live Source Tamer radius will be displayed around input when activated.\n- There is a toggle to display the audio level for the inputs and outputs on the map tab, that's active when the audio processing is running.\n- The Edit Shapes button opens the drawing tools: lines, polygons, rectangles, ellipses and freehand outlines, each with a colour, width, dashes and a label. They are visual aids only, saved with the system configuration and shown on the remote tablet. Shapes copy to and from the gradient maps in place; an open line is closed with a straight edge there.
  - KO: - 입력이나 클러스터를 왼쪽 클릭하여 드래그로 이동합니다.\n- Shift+왼쪽 클릭으로 선택에 추가/제거합니다.\n- 왼쪽 클릭 드래그로 선택 사각형을 그립니다.\n- 더블클릭으로 위치 오프셋을 리셋합니다.\n- 움직임 없는 긴 클릭이나 길게 누르기(0.7~1.2초)는 놓을 때 입력 탭으로 전환하고 선택한 입력에 포커스를 맞춥니다. 움직여 벗어나면 다시 돌아와도 취소되며, 마커를 이동하거나 편집한 후 3초 동안은 무시됩니다.\n- 입력 외부 클릭으로 선택을 해제합니다.\n- 오른쪽 클릭 드래그로 맵을 팬합니다. 두 손가락 드래그도 동일합니다.\n- 마우스 휠로 줌합니다. 두 손가락 핀치도 동일합니다.\n- 스테레오 입력이 선택되어 있으면 마우스 휠은 줌 대신 이미지 축을 회전합니다(한 칸에 5°, Shift를 누르면 1°). Ctrl/Cmd를 누르면 평소처럼 줌합니다.\n- 가운데 클릭으로 뷰를 리셋합니다.\n- 화살표 키로 X/Y 이동, PageUp/Down으로 높이 조정.\n- 두 번째 손가락으로 지향성 회전과 높이 조정이 가능합니다.\n- 클러스터에서는 두 번째 손가락으로 회전과 크기 조정이 가능합니다.\n- 스테레오 입력을 터치한 상태에서 Shift를 누르면 두 번째 손가락이 스테레오 이미지를 조작합니다. 회전은 이미지 축을, 핀치는 폭을 바꿉니다.\n- 오디오 레벨 표시 토글 아래의 버튼은 입력과 클러스터에 대한 두 번째 손가락 조작을 모두 일시 정지합니다. 팬, 줌, 리버브 노드 쌍의 대칭 이동은 계속 작동합니다. 이 설정은 저장되지 않습니다.\n- Space Mouse에서는 스테레오 입력을 선택하고 Shift를 누른 채 비틀면 이미지 축이, 당기기/누르기로 폭이 바뀝니다(두 번째 손가락과 같은 방향으로, 위로 당기면 넓어지고 아래로 누르면 좁아집니다). Shift와 XY는 여전히 입력을 이동합니다.\n- 스테레오 입력을 선택한 상태에서 L을 누르면 이미지 방향이 잠기거나 풀립니다. 잠기면 페어는 객석 좌우로 벌어지고 축 값만큼만 회전하며, 원점을 도는 소스를 더 이상 따라가지 않습니다.\n- 입력, 출력 배열, 리버브 노드를 숨길 수 있습니다.\n- 입력을 잠가 선택과 이동을 방지할 수 있습니다.\n- 리버브 노드를 이동 가능. Ctrl/Cmd로 쌍을 대칭 이동합니다.\n- Live Source Tamer 반경이 표시됩니다.\n- 오디오 레벨을 맵에 표시할 수 있습니다.\n- Edit Shapes 버튼을 누르면 그리기 도구가 열립니다. 선, 다각형, 사각형, 타원, 자유 곡선 윤곽을 그릴 수 있고 각각 색, 두께, 점선, 레이블을 지정할 수 있습니다. 시각적 보조용일 뿐이며 시스템 구성과 함께 저장되고 원격 태블릿에도 표시됩니다. 도형은 그라디언트 맵과 같은 위치로 서로 복사할 수 있으며, 그곳에서 열린 선은 직선으로 닫힙니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Map
  - KO: 맵
  - [ ] OK    Fix: 

## `help.mcp`

- **`body`**
  - EN: The MCP server lets an AI assistant (Claude Desktop, Claude Code, ChatGPT with custom connectors) read and write the parameters of this WFS-DIY session over a local network connection.\n\nWhat the AI can do:\n• Read live state: channel counts, names, positions, attenuations, EQs, snapshots, clusters, the full parameter surface.\n• Move sources, rename channels, set cluster assignments, adjust the array layout, place outputs and reverbs.\n• Run guided workflows (system tuning walkthroughs, troubleshooting localization, snapshot management) via prepared prompt templates.\n\nOperator controls on this row:\n• AI: ON / OFF — master switch. When OFF every AI tool call is refused; when ON the AI works under the rules below.\n• AI critical actions: blocked / ALLOWED — the destructive actions (deleting snapshots, resetting DSP, changing channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.\n• Open AI History — scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.\n• The MCP URL button copies the server URL to the clipboard for AI clients that take a URL directly.\n\nOperator awareness:\n• Every AI action is recorded with origin tags. The AI History window shows the full timeline; per-row × reverses an action with its dependents.\n• If you manually adjust a parameter the AI just moved, the AI is notified and will not blindly retry. You always have the last word.\n• The Cmd/Ctrl+Alt+Z and Cmd/Ctrl+Alt+Y shortcuts undo and redo the last AI change without affecting your manual edits (which use plain Ctrl+Z as usual).\n\nTo add this server to Claude Desktop:\n  1. Open Settings → Developer → Edit Config.\n  2. Paste the JSON snippet below into claude_desktop_config.json (merge into the existing mcpServers block if you already have one).\n  3. Restart Claude Desktop. The server appears as 'wfs-diy' in the tools menu.\n\nTo add to Claude Code, run:\n  claude mcp add wfs-diy <url> -t http\n\nThe URL changes if you switch network interface or if the server falls back to a different port. The URL button on this row always reflects the live URL.
  - KO: AI / MCP 서버\n\nMCP Server는 AI 어시스턴트(Claude Desktop, Claude Code, 사용자 정의 커넥터가 있는 ChatGPT)가 로컬 네트워크 연결을 통해 이 WFS-DIY 세션의 매개변수를 읽고 쓸 수 있게 해줍니다.\n\nAI가 할 수 있는 일:\n• 라이브 상태 읽기: 채널 수, 이름, 위치, 감쇠, EQ, 스냅샷, 클러스터, 전체 매개변수.\n• 소스 이동, 채널 이름 변경, 클러스터 할당 설정, 어레이 레이아웃 조정, 출력 및 리버브 배치.\n• 준비된 프롬프트 템플릿을 통해 가이드 워크플로 실행 (시스템 튜닝, 위치 문제 해결, 스냅샷 관리).\n\n이 행의 운영자 컨트롤:\n• AI: ON / OFF — 메인 스위치. OFF일 때 모든 AI 도구 호출이 거부됩니다. ON일 때 AI는 아래 규칙에 따라 작동합니다.\n• 중요 AI 동작: 차단됨 / 허용됨 — 파괴적인 동작(스냅샷 삭제, DSP 재설정, 채널 수 변경)은 기본적으로 차단됩니다. 클릭하여 5분 동안 허용. 빨간색 채우기는 윈도우 만료에 따라 줄어들고 자동으로 다시 차단됩니다.\n• AI 기록 열기 — 최근 모든 AI 변경의 스크롤 가능한 타임라인.\n• MCP URL 버튼은 URL을 직접 받는 AI 클라이언트용으로 서버 URL을 클립보드에 복사합니다.\n\n운영자 인지:\n• 모든 AI 동작은 출처 태그와 함께 기록됩니다. AI 기록 창은 전체 타임라인을 보여줍니다. 행별 ×는 종속성을 포함하여 동작을 되돌립니다.\n• AI가 방금 이동한 매개변수를 수동으로 조정하면 AI에 알림이 가고 무작정 재시도하지 않습니다. 항상 마지막 결정은 당신이 합니다.\n• Cmd/Ctrl+Alt+Z 및 Cmd/Ctrl+Alt+Y 단축키는 수동 편집(일반 Ctrl+Z 사용)에 영향을 주지 않고 마지막 AI 변경을 실행 취소/다시 실행합니다.\n\n이 서버를 Claude Desktop에 추가하려면:\n  1. 설정 → 개발자 → 구성 편집을 엽니다.\n  2. 아래 JSON 스니펫을 claude_desktop_config.json에 붙여넣습니다 (이미 있는 mcpServers 블록에 병합).\n  3. Claude Desktop을 다시 시작합니다. 서버가 도구 메뉴에 'wfs-diy'로 표시됩니다.\n\nClaude Code에 추가하려면 실행:\n  claude mcp add wfs-diy <url> -t http\n\nNetwork Interface를 전환하거나 서버가 다른 포트로 폴백하면 URL이 변경됩니다. 이 행의 URL 버튼은 항상 라이브 URL을 반영합니다.
  - [ ] OK    Fix: 

- **`copyButton`**
  - EN: Copy Config
  - KO: 구성 복사
  - [ ] OK    Fix: 

- **`copyConfirm`**
  - EN: MCP config JSON copied to clipboard
  - KO: MCP 구성 JSON이 클립보드에 복사됨
  - [ ] OK    Fix: 

- **`title`**
  - EN: AI / MCP Server
  - KO: AI / MCP Server
  - [ ] OK    Fix: 

## `help.network`

- **`body`**
  - EN: The system can communicate through several network protocols, (UDP or TCP) using OSC. OSC query can be enabled to allow the clients to discover the possible OSC paths and subscribe to some parameter updates.\nThe IP of the local machine corresponding to the selected network interface is shown. The incoming TCP and UDP ports as well as the OSC Query port.\nThere are a few specialised OSC clients such as:\n- Remote for the Android application for multitouch operation and for remote control.\n- QLab that can send data and that can also be programmed directly from the application.\n- ADM-OSC for control from consoles and DAW (see specific help).\nThe data can be filtered to only allow the data from the recorded IP addresses or to allow any client sending on the correct ports.\nThere is a Log window to see what data comes in or out, filter by the type of protocol, client and so on.\nThere is also a locator function to find a lost remote Android tablet. It will flash and sound the alarm on the missing device.
  - KO: 시스템은 OSC를 사용하여 여러 네트워크 프로토콜(UDP 또는 TCP)로 통신할 수 있습니다. OSC Query를 활성화하면 클라이언트가 사용 가능한 OSC 경로를 검색하고 매개변수 업데이트를 구독할 수 있습니다.\n선택한 네트워크 인터페이스에 해당하는 로컬 머신 IP가 표시됩니다. 수신 TCP, UDP 포트 및 OSC Query 포트.\n전문 OSC 클라이언트:\n- Remote: 멀티터치 작동 및 원격 제어용 Android 애플리케이션.\n- QLab: 데이터 전송 및 애플리케이션에서 직접 프로그래밍.\n- ADM-OSC: 콘솔 및 DAW에서 제어(전용 도움말 참조).\n데이터 필터링, 로그 창, 분실된 Android 태블릿 위치 찾기 기능이 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Network
  - KO: 네트워크
  - [ ] OK    Fix: 

## `help.outputAdvanced`

- **`body`**
  - EN: There are a few parameters to help you adjust to the acoustic sound.\nMost of these parameters are set for whole arrays unless the propagation mode is switched to off for this output in the array. Relative change can also be selected after a specific setting.\n- Orientation and On/Off Angles define what inputs each speaker will amplify. By default the speakers are pointing to the audience, away from the stage. Inputs in the green sector will be amplified, but not the ones in front of the speaker, in the red sector. There is a fade between both sectors. For sub-bass speakers which usually come in limited numbers and locations, opening all the way to the maximum will allow you to have all inputs possibly picked up by the subwoofers.\n- HF Damping simulates the loss of high frequency with distance. Speakers close to the listeners can have more than speakers away from the stage and the listeners.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied. Again for Sub-bass in case you only have two and don't want to lose too much level or have hot-spots it may be wise to lower this setting to 50%.\n- Minimal Latency allows or excludes this speaker from Minimal Latency processing. When allowed, the output is scanned for the smallest calculated delay and, once the setting is engaged on an input, the delay for that input through this speaker is reduced.\n- Live Source Attenuation allows or excludes this speaker from the level reduction of nearby inputs that have this setting enabled. This may not be necessary for speakers away from the audience or for sub-bass.\n- Floor Reflections allows or excludes this speaker from the reflections applied to the signal, such as sub-bass and flown arrays...
  - KO: 음향 사운드에 맞게 조정하기 위한 몇 가지 파라미터가 있습니다.\n이러한 파라미터의 대부분은 전체 어레이에 설정됩니다(전파 모드가 이 출력에서 꺼져 있는 경우 제외). 특정 설정 후 상대적 변경도 선택할 수 있습니다.\n- 방향 및 On/Off 각도는 각 스피커가 어떤 인풋을 증폭할지 정의합니다. 기본적으로 스피커는 관객을 향하고 무대에서 벗어납니다. 녹색 영역의 인풋은 증폭되지만, 빨간 영역의 인풋은 증폭되지 않습니다. 서브베이스의 경우 최대로 열면 모든 인풋을 포함할 수 있습니다.\n- HF 댐핑은 거리에 따른 고주파 손실을 시뮬레이션합니다.\n- Distance attenuation 퍼센티지는 계산된 감쇠의 적용 정도를 정의합니다. 서브베이스의 경우 50%로 낮추는 것이 현명할 수 있습니다.\n- Minimal Latency는 최소 계산 딜레이의 스캔을 활성화합니다.\n- Live Source 감쇠는 가까운 인풋의 레벨 감소를 활성화합니다.\n- Floor Reflections는 서브베이스 및 플라잉 어레이와 같은 이 출력에 반사가 적용되는지 전환합니다...
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Parameters
  - KO: 고급 파라미터
  - [ ] OK    Fix: 

## `help.outputs`

- **`body`**
  - EN: The design of the WFS system has to do with the right choice of equipment and their position. Here is a guide to help you with the design and the tuning of your arrays.\nAn array is a line (straight or curved) of speakers. This is one of the most important concepts in WFS adapted to sound reinforcement and for creative sound design.\nA rule of thumb would be that each listener should hear three speakers of an array to have enough psycho-acoustic cues to feel the direction each sound is coming from. There will be a sweet spot to find between the distance between the speakers and the listeners, their spacing and coverage angle. This is especially true for short range arrays, a.k.a front fills. Speakers with a 120° coverage angle can be spaced by the same distance between the array and the first row of listeners. The number of speakers also depends on the sound pressure level. When placed as a flown array, trapezoidal/asymmetric horns with wide coverage angle (120°) below axis and narrow coverage (60°) on axis will give good coverage for seat rows a bit too far from the ground array and will have enough throw to reach 20m or 30m away while avoiding the walls of the venue where they would create reflections that give away the position of the speakers to the ears of the listeners. Most of the time for larger venues coaxial (elliptical or conical horns) have not enough reach and require one or more delay lines. They are more suited for smaller venues with few rows of seats.\nThe positioning of the speakers in the system can be done through the 'Wizard of OutZ' and the editable presets it has.
  - KO: WFS 시스템의 설계는 올바른 장비 선택과 배치에 관한 것입니다. 어레이 설계 및 튜닝을 위한 가이드입니다.\n어레이는 스피커의 열(직선 또는 곡선)입니다. 이것은 WFS에서 가장 중요한 개념 중 하나입니다.\n경험적으로 각 청취자는 방향을 감지하기 위한 충분한 심리음향 단서를 얻기 위해 어레이의 스피커 3개를 들어야 합니다. 스피커와 청취자 사이의 거리, 간격, 커버리지 각도 사이에 최적점이 있습니다. 120° 커버리지 각도의 스피커는 어레이와 첫 번째 줄 사이의 거리와 같은 간격으로 배치할 수 있습니다. 스피커 수는 음압 레벨에도 의존합니다. 플라잉 어레이로 배치할 경우, 축 아래 넓은(120°), 축 위 좁은(60°) 커버리지의 사다리꼴/비대칭 혼은 좋은 커버리지와 20-30m 도달 거리를 제공하면서 벽 반사를 피합니다. 동축 스피커는 대형 장소에서는 보통 도달 거리가 부족하여 딜레이 라인이 필요합니다.\n배치는 'Wizard of OutZ'와 편집 가능한 프리셋을 통해 수행할 수 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: WFS Array Design
  - KO: WFS 어레이 설계
  - [ ] OK    Fix: 

## `help.overview`

- **`body`**
  - EN: This WFS spatial sound processor aims to be a tool for natural sound reinforcement and also a creative tool opening new avenues for writing sound in space.\nSome parameters are straightforward: place sound (Map, Tracking, Speed Limiting, Gradient Maps...), work its shape (Attenuation Profile) and its acoustic presence (Directivity, Floor Reflections), give it a one-off motion (AutomOtion) or a repetitive movement (L.F.O). In some cases amplification should be limited around loud sources on stage (Live Source Tamer). All of these functionalities can be stored and recalled internally or with the help of QLab. On the other side the system allows real-time interaction to trigger and move samples, move large clusters of inputs manually or thanks to easily recallable LFO presets.
  - KO: 이 WFS 공간 음향 프로세서는 자연스러운 음향 보강 도구이자 공간에 소리를 쓰는 새로운 길을 여는 창의적 도구입니다.\n일부 파라미터는 직관적입니다: 소리 배치(맵, 트래킹, 속도 제한, Gradient Maps...), 형태 가공(감쇠 프로파일), 음향적 존재감 조정(지향성, Floor Reflections), 일회성 움직임(AutomOtion) 또는 반복 움직임(L.F.O) 부여. 경우에 따라 무대 위 큰 음원 주변의 증폭을 제한해야 합니다(Live Source Tamer). 이 모든 기능은 내부적으로 또는 QLab의 도움으로 저장 및 호출할 수 있습니다. 또한 시스템은 실시간 상호작용을 통해 샘플을 트리거하고 이동하며, 대규모 인풋 클러스터를 수동으로 또는 LFO 프리셋으로 이동할 수 있게 합니다.
  - [ ] OK    Fix: 

- **`dontShow`**
  - EN: Don't show this again
  - KO: 다시 표시하지 않음
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Overview
  - KO: 시스템 개요
  - [ ] OK    Fix: 

## `help.parallax`

- **`body`**
  - EN: Each speaker points more or less clearly at a listener. To calculate the delay for an input for each speaker, let's consider the distance from the input to this listener, we can also calculate the distance the sound from the speaker to this listener. To match the time of arrival of both we need to apply the difference in the aforementioned distances as a delay for this input and this speaker. This gives greater stability when inputs are moved on stage and especially when they move upstage, away from the edge of the stage. This also can enable the synthesis of floor reflections. This setting can be tuned for finer adjustments, rather than simply measured. Use your ears!
  - KO: 각 스피커는 청취자를 향하고 있습니다. 각 스피커의 인풋에 대한 딜레이를 계산하기 위해, 인풋에서 청취자까지의 거리를 고려하고 스피커에서 청취자까지의 소리 거리도 계산합니다. 두 가지의 도착 시간을 맞추기 위해 거리 차이를 딜레이로 적용해야 합니다. 이것은 무대에서 인풋을 이동할 때, 특히 무대 가장자리에서 멀어질 때 더 큰 안정성을 제공합니다. 바닥 반사 합성도 가능하게 합니다. 이 설정은 단순히 측정하는 것이 아니라 미세 조정할 수 있습니다. 귀를 믿으세요!
  - [ ] OK    Fix: 

- **`title`**
  - EN: Parallax Correction
  - KO: 시차 보정
  - [ ] OK    Fix: 

## `help.reverb`

- **`body`**
  - EN: Reverb helps blur the actual reflections of the speakers in the acoustic space. Without some reverb the listener might perceive the sound missing some depth because the reflections of the speakers in the acoustic of the room gives away their positions and all sounds might feel as coming from the plane of the speakers.\nPlace the reverb node according to the number of channels and the geometry of the stage and listening area, and the positions of speakers. If necessary the return position can be offset from the feed position.\nOther parameters are very similar to Outputs' and Inputs'.
  - KO: 리버브는 스피커의 실제 반사를 흐리게 하는 데 도움이 됩니다.\n채널 수와 무대 형상에 따라 리버브 노드를 배치합니다.\n기타 매개변수는 출력 및 입력과 유사합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb
  - KO: 리버브
  - [ ] OK    Fix: 

## `help.reverbAlgo`

- **`body`**
  - EN: There are three built-in reverb types inside this spatial sound processor:\n- SDN (Scattered Delay Network): The sound bounces between every reverb node which act as reflecting surfaces. This reverb algorithm favours an odd number of nodes that should not have too much symmetry. This helps reduce the artifacts of the reverb or any metallic sounding resonance.\n- FDN (Feedback Delay Network): Each reverb node functions as a separate reverb processor with a classical reverb algorithm. Place nodes around the stage and eventually around the audience. Inputs are sent to each node in a similar fashion as with outputs. The return signal from the reverb is then distributed like other inputs to all outputs.\n- IR (Impulse Response): This is a classical convolution reverb. You can load audio samples as impulse responses. Each reverb node can share the same IR or they can have different ones. Place nodes around the stage and eventually around the audience.\nThe node positions can be adjusted directly on the map. The Ctrl/Cmd key will move a reverb node pair in symmetry.
  - KO: 이 공간 음향 프로세서에는 세 가지 리버브 유형이 내장되어 있습니다:\n- SDN (산란 지연 네트워크): 소리가 반사면 역할을 하는 각 리버브 노드 사이에서 반사됩니다. 이 알고리즘은 대칭이 적은 홀수 개의 노드가 적합하며 금속성 공명이나 아티팩트를 줄입니다.\n- FDN (피드백 지연 네트워크): 각 노드가 클래식 알고리즘을 가진 별도의 리버브 프로세서로 작동합니다. 무대 주변과 관객 주변에 노드를 배치합니다.\n- IR (임펄스 응답): 클래식 컨볼루션 리버브입니다. 오디오 샘플을 임펄스 응답으로 로드할 수 있습니다. 각 노드는 같은 IR을 공유하거나 다른 IR을 사용할 수 있습니다.\n노드 위치는 맵에서 직접 조정할 수 있습니다. Ctrl/Cmd 키로 리버브 노드 쌍을 대칭으로 이동합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Algorithms
  - KO: 리버브 알고리즘
  - [ ] OK    Fix: 

## `help.reverbFeed`

- **`body`**
  - EN: Pre-processing sending of the input channels to the reverb nodes.\n- Orientation and On/Off Angles define what inputs each reverb node will receive. Inputs in the green sector will be picked-up, but not the ones in front in the red sector. There is a fade between both sectors.\n- HF Damping simulates the loss of high frequency with distance.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied.\n- Minimal Latency toggles whether the output is scanned for the smallest calculated delay and also if the setting once engaged on an input will reduce the delay for that input through this reverb node.\n- Live Source Attenuation toggles the reduction of level of nearby input if they have this setting enabled.
  - KO: 리버브 피드\n\nInput Channels에서 리버브 노드로의 전처리 전송.\n- 방향과 On/Off 각도가 각 노드가 수신할 입력을 정의합니다.\n- HF 감쇠는 거리에 따른 고주파 손실을 시뮬레이션합니다.\n- Distance attenuation 비율은 적용되는 감쇠를 정의합니다.\n- Minimal Latency은 최소 계산 지연 사용을 전환합니다.\n- Live Source 감쇠는 근처 입력의 레벨 감소를 전환합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Feed
  - KO: Reverb Feed
  - [ ] OK    Fix: 

## `help.reverbPostProc`

- **`body`**
  - EN: Includes a 4-band EQ and an Expander that looks at the signal entering the reverb processor to reduce long reverb tails when the inputs are quiet.
  - KO: 4밴드 EQ와 익스팬더를 포함하며, 입력이 조용할 때 리버브 프로세서에 들어가는 신호를 감시하여 긴 리버브 꼬리를 줄입니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Post-Processing
  - KO: 리버브 후처리
  - [ ] OK    Fix: 

## `help.reverbPreProc`

- **`body`**
  - EN: Includes a 4-band EQ and a Compressor to remove transients which might excite the reverb processor a bit too much.
  - KO: 4밴드 EQ와 컴프레서를 포함하여 리버브 프로세서를 과도하게 자극할 수 있는 트랜지언트를 제거합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Pre-Processing
  - KO: 리버브 전처리
  - [ ] OK    Fix: 

## `help.reverbReturn`

- **`body`**
  - EN: Post-processing sending to the speakers.\n- Distance Attenuation defines the level drop per meter to the speakers.\n- Common Attenuation will look for the lowest attenuation and keep only a percentage of this level drop and apply this across all other outputs.\n- Mutes and Mute Macros allow to prevent a reverb channel from feeding an output. For instance it may not be necessary to send reverb to sub-bass speakers.
  - KO: 리버브 리턴\n\n스피커로의 후처리 전송.\n- Distance attenuation는 미터당 레벨 감소를 정의합니다.\n- 공통 감쇠는 최저 감쇠의 비율을 유지합니다.\n- 뮤트는 Reverb Channels이 출력에 공급되는 것을 방지합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Return
  - KO: Reverb Return
  - [ ] OK    Fix: 

## `help.sampler`

- **`body`**
  - EN: The sampler allows to trigger samples and interact with them in real time.\nThe sampler when enabled on a track will replace the live input at all times.\nSeveral samplers can be assigned to different inputs and triggered individually.\nTo use the sampler:\n- Select a Roli Lightpad or a pad on the connected Android Remote app.\n- Add samples to the different tiles in the grid to the left. Adjust their relative starting position and their level and eventually their in and out points. Several samples can be selected using the shift key while clicking.\n- Create sets of samples: selected samples will be added to new sets. Samples can be added or removed after the creation of a set by holding Ctrl/Cmd while clicking on the tiles. Each set can be renamed. Each set can either have a fixed sequence or a random order (round robin, each sample is played once before a new random order is drawn). Each set has an attenuation setting. Each set has a base position applied to the input when selecting the set. It can be moved on the map or using external control. The sample position offset is added to the set position each time a sample is triggered.\n- Press a Roli Lightpad or a pad on the Android app to trigger a sample. The pressure applied to the pad can be mapped to any of the following controls: level, height and high frequency filtering. The sensitivity can be adjusted for each. The movement of the finger on the pad will cause the sound to move. This acts by measuring the deflection from the initial contact point like a joystick. This can be disabled. All sets have their respective settings for the interaction.\nReleasing the pad will stop the triggered sample.\nSampler settings are stored in the input files.\nFor convenience sample tiles and sets can be copied, exported and imported.
  - KO: 샘플러는 샘플을 트리거하고 실시간으로 상호작용할 수 있습니다.\n트랙에서 활성화하면 샘플러는 항상 라이브 입력을 대체합니다.\n여러 샘플러를 다른 입력에 할당하고 개별적으로 트리거할 수 있습니다.\n샘플러 사용법:\n- Roli Lightpad 또는 연결된 Android Remote 앱의 패드를 선택합니다.\n- 그리드의 타일에 샘플을 추가합니다. 상대적 시작 위치, 레벨, 인/아웃 포인트를 조정합니다. Shift 키를 누르면서 클릭하면 여러 샘플을 선택할 수 있습니다.\n- 샘플 세트 생성: 선택한 샘플이 새 세트에 추가됩니다. Ctrl/Cmd를 누르면서 클릭하면 세트 생성 후 추가/제거할 수 있습니다. 각 세트는 이름 변경이 가능하고 고정 순서 또는 랜덤 순서를 설정할 수 있습니다. 각 세트에는 감쇠 설정과 기본 위치가 있습니다.\n- Lightpad 또는 패드를 눌러 샘플을 트리거합니다. 패드 압력은 레벨, 높이, 고주파 필터링에 매핑할 수 있습니다. 손가락 움직임은 조이스틱처럼 소리를 이동시킵니다.\n패드를 놓으면 샘플이 중지됩니다.\n샘플러 설정은 입력 파일에 저장됩니다.\n타일과 세트는 복사, 내보내기, 가져오기가 가능합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Sampler
  - KO: 샘플러
  - [ ] OK    Fix: 

## `help.sessionData`

- **`body`**
  - EN: When starting a session select the working folder where the system will place the files and eventual audio files. For new projects create a new folder. When reloading a previous session navigate to the corresponding folder.\nEach section has a separate xml file (System configuration, Network, Outputs, Reverbs, Inputs) and backups. Additionally convolution reverb impulse responses and audio samples will be stored in sub-directories.\nEach section can be stored and recalled individually or as a whole.\nEach section can also export and import files from other projects.
  - KO: 세션 시작 시 시스템이 파일과 오디오 파일을 저장할 작업 폴더를 선택합니다. 새 프로젝트의 경우 새 폴더를 만듭니다. 이전 세션을 다시 로드하려면 해당 폴더로 이동합니다.\n각 섹션에는 별도의 xml 파일(시스템 구성, 네트워크, 출력, 리버브, 입력)과 백업이 있습니다. 컨볼루션 리버브 임펄스 응답과 오디오 샘플은 하위 디렉토리에 저장됩니다.\n각 섹션은 개별적으로 또는 전체로 저장하고 불러올 수 있습니다.\n각 섹션은 다른 프로젝트에서 파일을 내보내고 가져올 수도 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Session Data
  - KO: 세션 데이터
  - [ ] OK    Fix: 

## `help.shortcuts`

- **`body`**
  - EN: *H* opens the help card closest to the pointer.\n*I*, *O* and *R* open the Input, Output and Reverb tabs respectively; for a few seconds afterwards you can type a channel number to select it (confirm with *Enter*).\n*N* opens the Network tab.\n*C* opens the Clusters tab.\n*M* opens the Map tab.\n*L* locks or unlocks the stereo image orientation of the pairs selected on the Map tab.\n*Spacebar* scrolls to the next channel and *Shift+Spacebar* to the previous one in the Input, Output, Reverb and Effects tabs. On the Clusters tab they cycle through the clusters.\n*Ctrl/Cmd* while adjusting a parameter of an output channel that is part of an array adjusts the parameter for the selected channel only, temporarily disabling the propagation to the rest of the array.\n*F1* to *F10* assign inputs to the corresponding cluster in the Input and Map tabs, assign outputs to the corresponding array in the Output tab, and select the corresponding cluster in the Clusters tab. *F11* sets the channel back to Single. On the Effects tab, *F1* to *F8* put the effect in the corresponding link group and *F11* unlinks it; these link groups are separate from the input clusters.\n*Shift* while adjusting a parameter of an input that is part of a cluster adjusts this parameter for the other inputs of the cluster in relative mode: the variation affects all inputs of the cluster, but relative offsets are kept. *Ctrl/Cmd+Shift* changes the parameter in absolute mode: the value becomes identical across all inputs of the cluster.\n*Ctrl/Cmd+Z* undoes the last change; *Ctrl/Cmd+Y* or *Ctrl/Cmd+Shift+Z* redoes it.
  - KO: *H*: 포인터에서 가장 가까운 도움말 카드를 엽니다.\n*I*, *O*, *R*: 각각 Inputs(입력), Outputs(출력), Reverb 탭을 엽니다. 이후 몇 초 동안 채널 번호를 입력해 선택할 수 있습니다(*Enter*로 확인).\n*N*: Network(네트워크) 탭을 엽니다.\n*C*: Clusters(클러스터) 탭을 엽니다.\n*M*: Map(맵) 탭을 엽니다.\n*L*: Map 탭에서 선택한 페어의 스테레오 이미지 방향을 잠그거나 풉니다.\n*스페이스바*: Inputs, Outputs, Reverb, Effects 탭에서 다음 채널로, *Shift+스페이스바*는 이전 채널로 이동합니다. Clusters 탭에서는 클러스터를 순환합니다.\n*Ctrl/Cmd*: 어레이에 속한 출력의 파라미터를 조정하는 동안 누르면 선택된 채널만 조정되며, 어레이의 나머지 채널로의 전파가 일시적으로 비활성화됩니다.\n*F1*~*F10*: Inputs, Map 탭에서는 입력을 해당 클러스터에 할당하고, Outputs 탭에서는 출력을 해당 어레이에 할당하며, Clusters 탭에서는 해당 클러스터를 선택합니다. *F11*은 채널을 Single로 되돌립니다. Effects 탭에서는 *F1*~*F8*이 이펙트를 해당 링크 그룹에 할당하고, *F11*은 링크를 해제합니다. 이 링크 그룹은 입력 클러스터와 별개입니다.\n*Shift*: 클러스터에 속한 입력의 파라미터를 조정하는 동안 누르면 클러스터의 다른 입력도 상대 모드로 조정됩니다. 변화는 클러스터의 모든 입력에 적용되지만 상대적인 차이는 유지됩니다. *Ctrl/Cmd+Shift*는 절대 모드로 변경하여 클러스터의 모든 입력 값이 동일해집니다.\n*Ctrl/Cmd+Z*: 마지막 변경을 실행 취소합니다. *Ctrl/Cmd+Y* 또는 *Ctrl/Cmd+Shift+Z*는 다시 실행합니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Keyboard Shortcuts
  - KO: 키보드 단축키
  - [ ] OK    Fix: 

## `help.snapshotScope`

- **`body`**
  - EN: Snapshots store input and effect parameters, but can have a scope to be recalled during a performance. They can have between all parameters for all inputs and effects and only one parameter for a single channel. They can be updated and renamed for convenience.\nThe Scope tells the system what data to store or recall. It's the opposite of 'safe' parameters.\nThere are several ways to do this in this application:\n- Record only the needed data in local files. The scope filter is applied when storing the data. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data and a filter in local files. The scope filter is applied when recalling the data. This allows to eventually recall all data not taking into account the scope filter. This may come in handy when a complete configuration should be recalled during rehearsal for example. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data in scope in QLab cues. This should not be used to recall all parameters for large configurations since QLab may stall when recalling so much data.\nThe scope can show and automatically pre-select the parameters that have been manually changed (local UI, hardware controllers, remote Android application). Changed parameters are marked with a yellow mark.\nOne snapshot carries the inputs and the effects channels. The Scope window has an Inputs tab and an Effects tab, one grid per family; on the Effects grid each module of the chain is one row, its bands and taps included. The Inputs tab and the Effects tab show the same snapshot row, so a snapshot stored or recalled from either covers both, and one MIDI note or OSC cue recalls both.
  - KO: 스냅샷은 입력 및 이펙트 매개변수를 저장하며, 공연 중 불러올 범위를 가질 수 있습니다.\n범위는 시스템에 어떤 데이터를 저장하거나 불러올지 지시합니다.\n여러 방법이 있습니다:\n- 필요한 데이터만 로컬 파일에 기록. 필터는 저장 시 적용됩니다.\n- 모든 데이터와 필터를 로컬 파일에 기록. 필터는 불러올 때 적용됩니다.\n- 모든 데이터를 QLab 큐에 기록. 대규모 설정에는 권장하지 않습니다.\n범위는 수동으로 변경된 매개변수를 표시하고 자동으로 사전 선택할 수 있습니다. 변경된 매개변수는 노란색으로 표시됩니다.\n하나의 스냅샷에 입력과 이펙트 채널이 모두 담깁니다. 범위 창에는 입력 탭과 이펙트 탭이 있으며 패밀리마다 그리드가 하나씩 있습니다. 이펙트 그리드에서는 체인의 각 모듈이 한 행이며, 밴드와 탭도 포함됩니다. 입력 탭과 이펙트 탭은 같은 스냅샷 행을 표시하므로, 어느 쪽에서 저장하거나 불러온 스냅샷도 둘 다를 포함하며, MIDI 노트나 OSC 큐 하나로 둘 다 불러옵니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Snapshots and Scope
  - KO: 스냅샷 및 범위
  - [ ] OK    Fix: 

## `help.tracking`

- **`body`**
  - EN: Tracking allows to follow the position in 2D or 3D of actors and musicians. There are several tracking solutions based on UWB (UltraWide Band) tags, 3D camera, computer vision systems and Infra-Red LED's followed by IR sensitive cameras.\nThis application allows you to receive tracking data from several protocols: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nYou can select which protocol you're using and enter its settings. You may also adjust the mapping (offset, scaling and orientation).\nEach input has a toggle to enable tracking, an ID to select which tracking marker it should follow and a smoothing algorithm to reduce jittery movements.
  - KO: 트래킹은 배우와 음악가의 2D 또는 3D 위치를 추적할 수 있습니다. UWB 태그, 3D 카메라, 컴퓨터 비전 시스템, IR 감지 카메라와 적외선 LED 등 다양한 트래킹 솔루션이 있습니다.\n이 애플리케이션은 여러 프로토콜에서 트래킹 데이터를 수신할 수 있습니다: OSC, MQTT, PosiStageNet/PSN, RTTrP.\n사용할 프로토콜을 선택하고 설정을 입력할 수 있습니다. 매핑(오프셋, 스케일링, 방향)도 조정할 수 있습니다.\n각 입력에는 트래킹 활성화 토글, 추적할 마커를 선택하는 ID, 떨림을 줄이는 스무딩 알고리즘이 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Tracking
  - KO: 트래킹
  - [ ] OK    Fix: 

## `help.tuning`

- **`body`**
  - EN: System tuning for WFS is different from standard PA tuning. It can proceed as follows:\n- Start with the flown array muted. Set the desired levels for the near-field speakers when listening to them in the first row. Adjust the high frequency shelf attenuation so the near-field speakers are not too bright and draw too much attention.\n- Mute the near-field array and unmute the flown array, find a suitable level towards the back of the house.\n- Unmute both arrays, adjust the delay of the flown array to bring the sound down to the correct height in the lower rows. Adjust the levels, HF shelf/distance ratio and vertical and horizontal parallax for each array to have consistent level wherever your inputs are on stage. This is especially important if your inputs are actors, singers or acoustic music instruments on stage. You may also test adding some Haas effect to delay the whole system if you feel the WFS is too early or adding comb filtering with the acoustic sound.\nYou may follow a different workflow for tuning or go for different cues.
  - KO: WFS의 시스템 튜닝은 표준 PA 튜닝과 다릅니다. 다음과 같이 진행할 수 있습니다:\n- 플라잉 어레이를 뮤트하고 시작합니다. 1열에서 들으면서 니어필드 스피커의 원하는 레벨을 설정합니다. 니어필드 스피커가 너무 밝지 않도록 HF 셸프 감쇠를 조정합니다.\n- 니어필드 어레이를 뮤트하고 플라잉 어레이를 언뮤트하여 객석 뒤쪽에 적합한 레벨을 찾습니다.\n- 두 어레이를 모두 언뮤트하고, 플라잉 어레이의 딜레이를 조정하여 아래 열에서 올바른 높이로 소리를 내립니다. 각 어레이의 레벨, HF 셸프/거리 비율, 수직 및 수평 시차를 조정하여 무대 어디에 인풋이 있든 일관된 레벨을 달성합니다.\n다른 워크플로우로 튜닝하거나 상황에 따라 다른 설정을 목표로 할 수 있습니다.
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Tuning
  - KO: 시스템 튜닝
  - [ ] OK    Fix: 

## `inputs.dialogs`

- **`exportConfig`**
  - EN: Export Input Configuration
  - KO: 입력 설정 내보내기
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration
  - KO: 입력 설정 가져오기
  - [ ] OK    Fix: 

- **`selectChannel`**
  - EN: Select Channel
  - KO: 채널 선택
  - [ ] OK    Fix: 

- **`selectColour`**
  - EN: Input Colour
  - KO: 입력 색상
  - [ ] OK    Fix: 

- **`snapshotIdentity.fixNumbers`**
  - EN: Fix numbers first
  - KO: 먼저 번호 수정
  - [ ] OK    Fix: 

- **`snapshotIdentity.intro`**
  - EN: Snapshot '{name}' was stored when these channels were on other hardware inputs:
  - KO: 스냅샷 '{name}'은(는) 이 채널들이 다른 하드웨어 입력에 있을 때 저장되었습니다:
  - [ ] OK    Fix: 

- **`snapshotIdentity.noFix`**
  - EN: No one-to-one hardware match was found, so no automatic renumbering is offered. If the rig was re-cabled on purpose, proceed; otherwise cancel and check the channel list.
  - KO: 일대일 하드웨어 일치를 찾지 못해 자동 번호 수정을 제안하지 않습니다. 의도적으로 배선을 바꿨다면 계속하고, 아니면 취소하고 채널 목록을 확인하세요.
  - [ ] OK    Fix: 

- **`snapshotIdentity.proceedNote`**
  - EN: Proceed applies the snapshot by channel number as it is. Cancel leaves everything unchanged.
  - KO: 계속은 스냅샷을 채널 번호 기준으로 그대로 적용합니다. 취소는 아무것도 바꾸지 않습니다.
  - [ ] OK    Fix: 

- **`snapshotIdentity.title`**
  - EN: Snapshot stored under a different patching
  - KO: 다른 패치로 저장된 스냅샷
  - [ ] OK    Fix: 

- **`snapshotNameLabel`**
  - EN: Name:
  - KO: 이름:
  - [ ] OK    Fix: 

- **`snapshotOverwriteWarning`**
  - EN: A snapshot with this name already exists — it will be overwritten.
  - KO: 이 이름의 스냅샷이 이미 있습니다 — 덮어씁니다.
  - [ ] OK    Fix: 

- **`storeSnapshotMessage`**
  - EN: Enter a name for the new snapshot:
  - KO: 새 스냅샷의 이름을 입력하세요:
  - [ ] OK    Fix: 

- **`storeSnapshotTitle`**
  - EN: Store New Snapshot
  - KO: 새 스냅샷 저장
  - [ ] OK    Fix: 

- **`trackingConflictCluster`**
  - EN: Input {current} has tracking enabled, but Input {existing} in Cluster {cluster} is already tracked.\n\nOnly one tracked input per cluster is allowed.
  - KO: 입력 {current}은(는) 트래킹이 활성화되어 있지만, 클러스터 {cluster}의 입력 {existing}이(가) 이미 트래킹되고 있습니다.\n\n클러스터당 하나의 트래킹 입력만 허용됩니다.
  - [ ] OK    Fix: 

- **`trackingConflictContinue`**
  - EN: Continue (disable tracking)
  - KO: 계속 (트래킹 비활성화)
  - [ ] OK    Fix: 

- **`trackingConflictSwitch`**
  - EN: Input {existing} in Cluster {cluster} already has tracking enabled.\n\nOnly one tracked input per cluster is allowed.\n\nDo you want to disable tracking on Input {existing} and enable it on Input {to}?
  - KO: 클러스터 {cluster}의 입력 {existing}은(는) 이미 트래킹이 활성화되어 있습니다.\n\n클러스터당 하나의 트래킹 입력만 허용됩니다.\n\n입력 {existing}의 트래킹을 비활성화하고 입력 {to}에서 활성화하시겠습니까?
  - [ ] OK    Fix: 

- **`trackingConflictTitle`**
  - EN: Tracking Conflict
  - KO: 트래킹 충돌
  - [ ] OK    Fix: 

- **`trackingConflictYes`**
  - EN: Yes, switch tracking
  - KO: 예, 트래킹 전환
  - [ ] OK    Fix: 

## `inputs.effectSends`

- **`gesture.allOff`**
  - EN: Input Effect Sends All Off
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.allOn`**
  - EN: Input Effect Sends All On
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: One strip per effect: the fader, or a value typed below it, sets this input's send level into the effect, the button switches the send without changing the level.
  - KO: 이펙트마다 스트립 하나: 페이더나 그 아래에 입력한 값은 이 입력에서 해당 이펙트로 가는 센드 레벨을 정하고, 버튼은 레벨을 바꾸지 않고 센드를 켜거나 끕니다.
  - [ ] OK    Fix: 

- **`none`**
  - EN: No effect channels. Set an Effects Channels count on System Config.
  - KO: 이펙트 채널이 없습니다. System Config에서 Effects Channels 수를 설정하세요.
  - [ ] OK    Fix: 

## `inputs.gradientMap`

- **`help.blackValue`**
  - EN: Parameter value mapped to black (0.00–1.00)
  - KO: 검정에 매핑되는 파라미터 값 (0.00–1.00)
  - [ ] OK    Fix: 

- **`help.blur`**
  - EN: Edge blur in meters
  - KO: 가장자리 블러 (미터 단위)
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes, or the whole layer when nothing is selected (Ctrl/Cmd+C). Shapes can be pasted on the Map tab too, at the same position.
  - KO: 선택한 도형을, 아무것도 선택하지 않았으면 레이어 전체를 복사합니다(Ctrl/Cmd+C). 도형은 Map 탭에도 같은 위치로 붙여넣을 수 있습니다.
  - [ ] OK    Fix: 

- **`help.curve`**
  - EN: Gamma curve (-1 to 1, 0 = linear)
  - KO: 감마 커브 (-1~1, 0 = 선형)
  - [ ] OK    Fix: 

- **`help.ellipseTool`**
  - EN: Draw ellipse
  - KO: 타원 그리기
  - [ ] OK    Fix: 

- **`help.fillTool`**
  - EN: Apply uniform fill to shape
  - KO: 도형에 균일 채우기 적용
  - [ ] OK    Fix: 

- **`help.fillValue`**
  - EN: Fill brightness (0 = black, 1 = white)
  - KO: 채우기 밝기 (0 = 검정, 1 = 흰색)
  - [ ] OK    Fix: 

- **`help.layerEnable`**
  - EN: Enable/disable layer (affects output and OSC)
  - KO: 레이어 활성화/비활성화 (출력 및 OSC에 영향)
  - [ ] OK    Fix: 

- **`help.layerSelect`**
  - EN: Select this layer for editing
  - KO: 이 레이어를 편집용으로 선택
  - [ ] OK    Fix: 

- **`help.layerVisible`**
  - EN: Show/hide layer preview on canvas
  - KO: 캔버스에서 레이어 미리보기 표시/숨기기
  - [ ] OK    Fix: 

- **`help.linGradTool`**
  - EN: Apply linear gradient to shape
  - KO: 도형에 선형 그라데이션 적용
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes or a layer from the clipboard (Ctrl/Cmd+V). Shapes copied on the Map tab land in place; an open line is closed with a straight edge.
  - KO: 클립보드에서 도형이나 레이어를 붙여넣습니다(Ctrl/Cmd+V). Map 탭에서 복사한 도형은 같은 위치에 놓이고, 열린 선은 직선으로 닫힙니다.
  - [ ] OK    Fix: 

- **`help.polygonTool`**
  - EN: Draw polygon (double-click to close)
  - KO: 다각형 그리기 (더블클릭으로 닫기)
  - [ ] OK    Fix: 

- **`help.radGradTool`**
  - EN: Apply radial gradient to shape
  - KO: 도형에 방사형 그라데이션 적용
  - [ ] OK    Fix: 

- **`help.rectTool`**
  - EN: Draw rectangle
  - KO: 사각형 그리기
  - [ ] OK    Fix: 

- **`help.selectTool`**
  - EN: Select and move shapes
  - KO: 도형 선택 및 이동
  - [ ] OK    Fix: 

- **`help.shapeBackward`**
  - EN: Move selected shape(s) one step back, under the next shape (Page Down)
  - KO: 선택한 도형을 한 단계 뒤로 이동 (Page Down)
  - [ ] OK    Fix: 

- **`help.shapeDelete`**
  - EN: Delete selected shape(s)
  - KO: 선택한 도형 삭제
  - [ ] OK    Fix: 

- **`help.shapeEnable`**
  - EN: Enable/disable shape
  - KO: 도형 활성화/비활성화
  - [ ] OK    Fix: 

- **`help.shapeForward`**
  - EN: Move selected shape(s) one step forward, over the next shape (Page Up)
  - KO: 선택한 도형을 한 단계 앞으로 이동 (Page Up)
  - [ ] OK    Fix: 

- **`help.shapeLock`**
  - EN: Lock shape position
  - KO: 도형 위치 잠금
  - [ ] OK    Fix: 

- **`help.shapeToBack`**
  - EN: Send selected shape(s) to the back: the top shape covers those below (End; Page Down = one step)
  - KO: 선택한 도형을 맨 뒤로 이동 (위 도형이 아래 도형을 가립니다) (End, Page Down = 한 단계)
  - [ ] OK    Fix: 

- **`help.shapeToFront`**
  - EN: Bring selected shape(s) to the front: the top shape covers those below (Home; Page Up = one step)
  - KO: 선택한 도형을 맨 앞으로 이동 (위 도형이 아래 도형을 가립니다) (Home, Page Up = 한 단계)
  - [ ] OK    Fix: 

- **`help.whiteValue`**
  - EN: Parameter value mapped to white (0.00–1.00)
  - KO: 흰색에 매핑되는 파라미터 값 (0.00–1.00)
  - [ ] OK    Fix: 

- **`hints.darkMaxAtten`**
  - EN: Dark = max attenuation | Light = none
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHF`**
  - EN: Dark = max HF shelf | Light = none
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHeight`**
  - EN: Dark = max height | Light = ground
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.polygonClose`**
  - EN: Double-click to close polygon
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxAtten`**
  - EN: White = max attenuation | Black = none
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHF`**
  - EN: White = max HF shelf | Black = none
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHeight`**
  - EN: White = max height | Black = ground
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`messages.linesSkipped`**
  - EN: {count} two-point line(s) skipped: a line encloses no area
  - KO: 두 점짜리 선 {count}개를 건너뛰었습니다. 선은 면적을 감싸지 않습니다
  - [ ] OK    Fix: 

- **`warnings.heightRatioZero`**
  - EN: Height Ratio is 0% — increase it for height to take effect
  - KO: Height Ratio가 0%입니다 — 높이가 적용되려면 값을 올려주세요
  - [ ] OK    Fix: 

## `inputs.help`

- **`admMapping`**
  - EN: Assign this input to an ADM-OSC mapping for position receive/transmit.
  - KO: 이 입력을 ADM-OSC 매핑에 할당하여 위치 송수신을 수행합니다.
  - [ ] OK    Fix: 

- **`arrayAttenDial`**
  - EN: Attenuation for Array {num} (-60 to 0 dB).
  - KO: 어레이 {num}의 감쇠 (-60~0 dB).
  - [ ] OK    Fix: 

- **`attenuationLawButton`**
  - EN: Attenuation Law Model (Linear Decrease of Volume with Distance Between Object and Speaker or Squared).
  - KO: Attenuation Law 모델 (객체와 스피커 사이의 거리에 따른 선형 음량 감소 또는 제곱).
  - [ ] OK    Fix: 

- **`attenuationSlider`**
  - EN: Input Channel Attenuation.
  - KO: 입력 채널 감쇠.
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Input Channel Number and Selection.
  - KO: 입력 채널 번호 및 선택.
  - [ ] OK    Fix: 

- **`clearSnapshotSelection`**
  - EN: Clear the snapshot selection. With no snapshot selected, Edit Scope sets the scope of the next snapshot to be stored.
  - KO: 스냅샷 선택을 해제합니다. 선택된 스냅샷이 없으면 Edit Scope에서 다음에 저장할 스냅샷의 필터를 설정합니다.
  - [ ] OK    Fix: 

- **`clusterSelector`**
  - EN: Object is Part of a Cluster.
  - KO: 객체가 클러스터의 일부입니다.
  - [ ] OK    Fix: 

- **`colourSwatch`**
  - EN: Input Colour: the colour identifying this input on the map, the channel tiles and the patch matrix. Auto derives it from the channel number.
  - KO: Input Colour: 맵, 채널 타일, 패치 매트릭스에서 이 입력을 구분하는 색상. Auto는 채널 번호로부터 색상을 정합니다.
  - [ ] OK    Fix: 

- **`commonAttenDial`**
  - EN: Percentage of the Common Part of the Attenuation for selected Object Relative to All Outputs.
  - KO: 선택한 객체에 대한 모든 출력 대비 감쇠 공통 부분의 백분율.
  - [ ] OK    Fix: 

- **`constraintDistanceButton`**
  - EN: Limit Position to Distance Range from Origin (for Cylindrical/Spherical modes).
  - KO: 원점으로부터의 거리 범위로 위치 제한 (원통/구형 모드용).
  - [ ] OK    Fix: 

- **`constraintXButton`**
  - EN: Limit Position to the Bounds of the Stage in Width.
  - KO: 위치를 무대 너비 범위로 제한.
  - [ ] OK    Fix: 

- **`constraintYButton`**
  - EN: Limit Position to the Bounds of the Stage in Depth.
  - KO: 위치를 무대 깊이 범위로 제한.
  - [ ] OK    Fix: 

- **`constraintZButton`**
  - EN: Limit Position to the Bounds of the Stage in Height.
  - KO: 위치를 무대 높이 범위로 제한.
  - [ ] OK    Fix: 

- **`coordModeSelector`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - KO: 좌표 표시 모드: 직교 (X/Y/Z), 원통 (반지름/방위각/높이) 또는 구면 (반지름/방위각/고도).
  - [ ] OK    Fix: 

- **`delayLatencySlider`**
  - EN: Input Channel Delay (positive values) or Latency Compensation (negative values).
  - KO: 입력 채널 지연 (양수 값) 또는 지연 보정 (음수 값).
  - [ ] OK    Fix: 

- **`deleteSnapshot`**
  - EN: Delete the selected snapshot, with confirmation.
  - KO: 확인 후 선택한 스냅샷을 삭제합니다.
  - [ ] OK    Fix: 

- **`directivitySlider`**
  - EN: How Wide is the Brightness of The Object.
  - KO: 객체의 밝기 콘 너비.
  - [ ] OK    Fix: 

- **`distanceAttenDial`**
  - EN: Attenuation per Meter Between Object and Speaker.
  - KO: 객체와 스피커 사이의 미터당 감쇠.
  - [ ] OK    Fix: 

- **`distanceMaxEditor`**
  - EN: Maximum Distance from Origin in Meters.
  - KO: 원점으로부터의 최대 거리 (미터).
  - [ ] OK    Fix: 

- **`distanceMinEditor`**
  - EN: Minimum Distance from Origin in Meters.
  - KO: 원점으로부터의 최소 거리 (미터).
  - [ ] OK    Fix: 

- **`distanceRangeSlider`**
  - EN: Set Minimum and Maximum Distance from Origin.
  - KO: 원점으로부터의 최소 및 최대 거리 설정.
  - [ ] OK    Fix: 

- **`distanceRatioDial`**
  - EN: Attenuation Ratio for Squared Model.
  - KO: 제곱 모델의 감쇠 비율.
  - [ ] OK    Fix: 

- **`editScope`**
  - EN: Open the Snapshot Scope window for the selected snapshot.
  - KO: 선택한 스냅샷의 필터 창을 엽니다.
  - [ ] OK    Fix: 

- **`effectSendLevel`**
  - EN: Level of this input's send into the effect (-92 to 0 dB). Drag the fader, or click the value to type it; the wheel nudges it.
  - KO: 이 입력에서 이펙트로 가는 센드 레벨(-92~0 dB). 페이더를 드래그하거나 값을 클릭해 입력하고, 휠로 미세 조정합니다.
  - [ ] OK    Fix: 

- **`effectSendToggle`**
  - EN: Switch this input's send into the effect on or off. The level is kept.
  - KO: 이 입력에서 이펙트로 가는 센드를 켜거나 끕니다. 레벨은 유지됩니다.
  - [ ] OK    Fix: 

- **`effectSendsAllOff`**
  - EN: Switch this input's send into every effect off.
  - KO: 이 입력에서 모든 이펙트로 가는 센드를 끕니다.
  - [ ] OK    Fix: 

- **`effectSendsAllOn`**
  - EN: Switch this input's send into every effect on.
  - KO: 이 입력에서 모든 이펙트로 가는 센드를 켭니다.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Input Configuration to file (with file explorer window).
  - KO: 입력 구성을 파일로 내보냅니다 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`flipXButton`**
  - EN: X will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - KO: X가 원점에 대해 대칭이 됩니다. 키보드 미세 조정이 반전됩니다.
  - [ ] OK    Fix: 

- **`flipYButton`**
  - EN: Y will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - KO: Y가 원점에 대해 대칭이 됩니다. 키보드 미세 조정이 반전됩니다.
  - [ ] OK    Fix: 

- **`flipZButton`**
  - EN: Z will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - KO: Z가 원점에 대해 대칭이 됩니다. 키보드 미세 조정이 반전됩니다.
  - [ ] OK    Fix: 

- **`frActiveButton`**
  - EN: Enable Simulated Floor Reflections for the Object.
  - KO: 객체에 대한 시뮬레이션된 Floor Reflections를 활성화.
  - [ ] OK    Fix: 

- **`frAttenuationSlider`**
  - EN: Attenuation of the Simulated Floor Reflections for the Object.
  - KO: 객체에 대한 시뮬레이션된 Floor Reflections의 감쇠.
  - [ ] OK    Fix: 

- **`frDiffusionDial`**
  - EN: Diffusion Effect of the Simulated Floor Reflections for the Object.
  - KO: 객체에 대한 시뮬레이션된 Floor Reflections의 확산 효과.
  - [ ] OK    Fix: 

- **`frHighShelfActiveButton`**
  - EN: Enable High Shelf Filter for Floor Reflections.
  - KO: Floor Reflections용 High Shelf 필터 활성화.
  - [ ] OK    Fix: 

- **`frHighShelfFreqSlider`**
  - EN: High Shelf Frequency for Floor Reflections.
  - KO: Floor Reflections용 High Shelf 주파수.
  - [ ] OK    Fix: 

- **`frHighShelfGainSlider`**
  - EN: High Shelf Gain for Floor Reflections.
  - KO: Floor Reflections용 High Shelf 게인.
  - [ ] OK    Fix: 

- **`frHighShelfSlopeSlider`**
  - EN: High Shelf Slope for Floor Reflections.
  - KO: Floor Reflections용 High Shelf 기울기.
  - [ ] OK    Fix: 

- **`frLowCutActiveButton`**
  - EN: Enable Low Cut Filter for Floor Reflections.
  - KO: Floor Reflections용 Low Cut 필터 활성화.
  - [ ] OK    Fix: 

- **`frLowCutFreqSlider`**
  - EN: Low Cut Frequency for Floor Reflections.
  - KO: Floor Reflections용 Low Cut 주파수.
  - [ ] OK    Fix: 

- **`heightFactorDial`**
  - EN: Take Elevation of Object into Account Fully, Partially or Not.
  - KO: 객체의 고도를 완전히, 부분적으로 또는 전혀 고려하지 않습니다.
  - [ ] OK    Fix: 

- **`hfShelfSlider`**
  - EN: How Much Brightness is lost in the Back of the Object, Out of its Brightness Cone.
  - KO: 밝기 콘 외부, 객체 뒤쪽에서 얼마나 많은 밝기가 손실되는지.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration from file (with file explorer window).
  - KO: 파일에서 입력 구성을 가져옵니다 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`inputDirectivityDial`**
  - EN: Where is the Object pointing to in the Horizontal Plane.
  - KO: 수평면에서 객체의 방향.
  - [ ] OK    Fix: 

- **`jitterSlider`**
  - EN: Sphere of Rapid Movements of the Object.
  - KO: 객체의 빠른 움직임의 구.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Object (LFO).
  - KO: 객체의 주기적 움직임 (LFO)을 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Base Position of the Object.
  - KO: 객체 기본 위치에 대한 너비 움직임 크기.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Base Position of the Object.
  - KO: 객체 기본 위치에 대한 깊이 움직임 크기.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Base Position of the Object.
  - KO: 객체 기본 위치에 대한 높이 움직임 크기.
  - [ ] OK    Fix: 

- **`lfoGyrophoneSelector`**
  - EN: Rotation of the Brightness Cone of the Object.
  - KO: 객체의 밝기 콘 회전.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Movement of the Object.
  - KO: 객체 움직임의 기본 주기.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Phase Offset of the Movement of the Object.
  - KO: 객체 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Movement of the Object in Width.
  - KO: 너비에서 객체 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Movement of the Object in Depth.
  - KO: 깊이에서 객체 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Movement of the Object in Height.
  - KO: 높이에서 객체 움직임의 위상 오프셋.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - KO: 너비에서 기본 주기에 대한 빠르거나 느린 움직임.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - KO: 깊이에서 기본 주기에 대한 빠르거나 느린 움직임.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - KO: 높이에서 기본 주기에 대한 빠르거나 느린 움직임.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Object in Width.
  - KO: 너비에서 객체 움직임의 동작.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Object in Depth.
  - KO: 깊이에서 객체 움직임의 동작.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Object in Height.
  - KO: 높이에서 객체 움직임의 동작.
  - [ ] OK    Fix: 

- **`lsActiveButton`**
  - EN: If You Need to Reduce the Level in Speakers Close to the Object. (eg. Loud Source Present on Stage)
  - KO: 객체에 가까운 스피커의 레벨을 줄여야 하는 경우 (예: 무대 위 큰 음원).
  - [ ] OK    Fix: 

- **`lsAttenuationSlider`**
  - EN: Constant Attenuation of Speakers Around the Object.
  - KO: 객체 주변 스피커의 일정한 감쇠.
  - [ ] OK    Fix: 

- **`lsPeakEnableButton`**
  - EN: Enable or Disable the Fast (Peak) Compressor for the Live Source Tamer.
  - KO: Live Source Tamer의 빠른 (피크) 컴프레서를 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`lsPeakRatioDial`**
  - EN: Ratio to Apply the Fast Compression for Speakers Around the Object.
  - KO: 객체 주변 스피커의 빠른 압축에 적용할 비율.
  - [ ] OK    Fix: 

- **`lsPeakThresholdSlider`**
  - EN: Fast Compression Threshold for Speakers Around the Object to Control Transients.
  - KO: 객체 주변 스피커의 트랜지언트 제어를 위한 빠른 압축 임계값.
  - [ ] OK    Fix: 

- **`lsRadiusSlider`**
  - EN: How Far does the Attenuation Affect The Speakers.
  - KO: 감쇠가 스피커에 영향을 미치는 거리.
  - [ ] OK    Fix: 

- **`lsShapeSelector`**
  - EN: Profile of the Attenuation Around the Object.
  - KO: 객체 주변의 감쇠 프로파일.
  - [ ] OK    Fix: 

- **`lsSlowEnableButton`**
  - EN: Enable or Disable the Slow Compressor for the Live Source Tamer.
  - KO: Live Source Tamer의 느린 컴프레서를 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`lsSlowRatioDial`**
  - EN: Ratio to Apply the Slow Compression for Speakers Around the Object.
  - KO: 객체 주변 스피커의 느린 압축에 적용할 비율.
  - [ ] OK    Fix: 

- **`lsSlowThresholdSlider`**
  - EN: Slow Compression Threshold for Speakers Around the Object to Control Sustained Level.
  - KO: 객체 주변 스피커의 지속 레벨 제어를 위한 느린 압축 임계값.
  - [ ] OK    Fix: 

- **`mapLockButton`**
  - EN: Prevent Interaction on the Map Tab
  - KO: 맵 탭에서의 상호작용을 방지합니다.
  - [ ] OK    Fix: 

- **`mapVisibilityButton`**
  - EN: Make Visible or Hide The Selected Input on the Map
  - KO: 맵에서 선택한 입력을 표시하거나 숨깁니다.
  - [ ] OK    Fix: 

- **`maxSpeedActiveButton`**
  - EN: Enable or Disable Speed Limiting for Object.
  - KO: 객체의 속도 제한을 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`maxSpeedDial`**
  - EN: Maximum Speed Limit for Object.
  - KO: 객체의 최대 속도 제한.
  - [ ] OK    Fix: 

- **`minimalLatencyButton`**
  - EN: Select between Acoustic Precedence and Minimal Latency for Amplification Precedence.
  - KO: 증폭 우선순위에 대해 Acoustic Precedence와 Minimal Latency 사이를 선택.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Mute Output {num} for this Object.
  - KO: 이 객체에 대한 출력 {num} 음소거.
  - [ ] OK    Fix: 

- **`muteMacrosSelector`**
  - EN: Mute Macros for Fast Muting and Unmuting of Arrays.
  - KO: 어레이의 빠른 음소거 및 음소거 해제를 위한 Mute Macros.
  - [ ] OK    Fix: 

- **`muteReverbSendsButton`**
  - EN: Mute sends from this input to all reverb channels.
  - KO: 이 입력에서 모든 리버브 채널로의 전송을 음소거.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Input Channel Name (editable).
  - KO: 표시되는 입력 채널 이름 (편집 가능).
  - [ ] OK    Fix: 

- **`nudgeHint1`**
  - EN:  Nudge with Left and Right Arrow Keys.
  - KO:  좌우 화살표 키로 조정.
  - [ ] OK    Fix: 

- **`nudgeHint2`**
  - EN:  Nudge with Up and Down Arrow Keys.
  - KO:  상하 화살표 키로 조정.
  - [ ] OK    Fix: 

- **`nudgeHint3`**
  - EN:  Nudge with Page Up and Page Down Keys.
  - KO:  Page Up/Down으로 조정.
  - [ ] OK    Fix: 

- **`offset1`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - KO: 오브젝트 오프셋 {name} ({unit}). 트래킹 활성화 시 조정됨.
  - [ ] OK    Fix: 

- **`offset2`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - KO: 오브젝트 오프셋 {name} ({unit}). 트래킹 활성화 시 조정됨.
  - [ ] OK    Fix: 

- **`offset3`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - KO: 오브젝트 오프셋 {name} ({unit}). 트래킹 활성화 시 조정됨.
  - [ ] OK    Fix: 

- **`otomoAbsRelButton`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - KO: 상대 또는 절대 변위 좌표 선택.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - KO: AutomOtion 목적지 좌표 표시 모드: 직교(X/Y/Z), 원통(r/θ/Z), 구면(r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurveDial`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - KO: 이동 방향의 왼쪽 (음수) 또는 오른쪽 (양수)으로 경로를 구부립니다.
  - [ ] OK    Fix: 

- **`otomoDest1`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - KO: 상대 또는 절대 목적지 {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest2`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - KO: 상대 또는 절대 목적지 {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest3`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - KO: 상대 또는 절대 목적지 {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDurationDial`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - KO: 움직임 지속 시간 (초, 0.1초~1시간).
  - [ ] OK    Fix: 

- **`otomoPauseButton`**
  - EN: Pause and Resume the Movement.
  - KO: 움직임 일시 정지 및 재개.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAllButton`**
  - EN: Pause or Resume All Active Movements Globally.
  - KO: 모든 활성 움직임을 전역적으로 일시 정지 또는 재개.
  - [ ] OK    Fix: 

- **`otomoResetDial`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - KO: 자동 트리거 리셋 레벨 설정.
  - [ ] OK    Fix: 

- **`otomoSpeedProfileDial`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - KO: 움직임 시작과 끝에서 일정한 속도 또는 점진적 가속과 감속.
  - [ ] OK    Fix: 

- **`otomoStartButton`**
  - EN: Start the Movement Manually.
  - KO: 움직임 수동 시작.
  - [ ] OK    Fix: 

- **`otomoStayReturnButton`**
  - EN: At the End of the Movement, should the Source Stay or Return to the Original Position.
  - KO: 움직임 끝에 소스가 머물지 또는 원래 위치로 돌아갈지.
  - [ ] OK    Fix: 

- **`otomoStopAllButton`**
  - EN: Stop All Active Movements Globally.
  - KO: 모든 활성 움직임을 전역적으로 정지.
  - [ ] OK    Fix: 

- **`otomoStopButton`**
  - EN: Stop the Movement.
  - KO: 움직임 정지.
  - [ ] OK    Fix: 

- **`otomoThresholdDial`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - KO: 움직임의 자동 트리거 임계값 설정.
  - [ ] OK    Fix: 

- **`otomoTriggerButton`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - KO: 변위의 수동 시작 또는 오디오 레벨에 따른 자동 트리거.
  - [ ] OK    Fix: 

- **`pathModeButton`**
  - EN: Enable Path Mode to Follow Drawn Movement Paths Instead of Direct Lines.
  - KO: 직선 대신 그려진 이동 경로를 따르는 경로 모드 활성화.
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Object {name} ({unit}).
  - KO: 오브젝트 {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Object {name} ({unit}).
  - KO: 오브젝트 {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Object {name} ({unit}).
  - KO: 오브젝트 {name} ({unit}).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Drag to adjust X/Y position in real-time. Returns to center on release.
  - KO: X/Y 위치를 실시간으로 조정하려면 드래그합니다. 놓으면 중앙으로 돌아갑니다.
  - [ ] OK    Fix: 

- **`positionZSlider`**
  - EN: Drag to adjust Z (height) position in real-time. Returns to center on release.
  - KO: Z (높이) 위치를 실시간으로 조정하려면 드래그합니다. 놓으면 중앙으로 돌아갑니다.
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Input Configuration from backup file.
  - KO: 백업 파일에서 입력 구성을 다시 불러옵니다.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Input Configuration from file.
  - KO: 파일에서 입력 구성을 다시 불러옵니다.
  - [ ] OK    Fix: 

- **`reloadSnapshot`**
  - EN: Reload the selected snapshot (inputs and effects), taking the scope into account.
  - KO: 필터를 고려하여 선택한 스냅샷(입력 및 이펙트)을 다시 불러옵니다.
  - [ ] OK    Fix: 

- **`reloadWithoutScope`**
  - EN: Reload the selected snapshot (inputs and effects) without the scope.
  - KO: 필터 없이 선택한 스냅샷(입력 및 이펙트)을 다시 불러옵니다.
  - [ ] OK    Fix: 

- **`sidelinesActiveButton`**
  - EN: Enable Automatic Muting when Source Approaches Stage Edges. Does Not Apply to Downstage (Front) Edge.
  - KO: 소스가 무대 가장자리에 접근할 때 자동 음소거 활성화. 앞쪽 (관객 측) 가장자리에는 적용되지 않습니다.
  - [ ] OK    Fix: 

- **`sidelinesFringeDial`**
  - EN: Fringe Zone Size in Meters. Outer Half is Full Mute, Inner Half Fades Linearly.
  - KO: 전환 영역 크기 (미터). 외부 절반은 완전히 음소거하고, 내부 절반은 선형으로 페이드합니다.
  - [ ] OK    Fix: 

- **`snapshotSelector`**
  - EN: Select a snapshot without loading it.
  - KO: 스냅샷을 불러오지 않고 선택합니다.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Listen to Binaural Rendering of this channel.
  - KO: 이 채널의 Binaural 렌더링을 청취합니다.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - KO: 단일: 한 번에 하나의 입력. 다중: 여러 입력 동시에.
  - [ ] OK    Fix: 

- **`stereoAxisDial`**
  - EN: Rotates the stereo axis, positive counter-clockwise seen from above. 0 = automatic: the pair spreads perpendicular to the line from the origin to the source. Use it to aim a pair sitting at the centre of a circular rig. ±180° swaps left and right. A Space Mouse twist with Shift held, or a Shift + second-finger rotation on the map, changes it too. With Axis Lock on, this becomes an absolute bearing measured from house left/right. The mouse wheel on the map turns it too when the pair is selected.
  - KO: 스테레오 축을 회전합니다(위에서 볼 때 양수가 반시계 방향). 0 = 자동: 원점에서 음원으로 향하는 선에 수직으로 페어가 펼쳐집니다. 원형 어레이 중앙에 놓인 페어의 방향을 정할 때 사용합니다. ±180°이면 좌우가 바뀝니다. Shift를 누른 채 Space Mouse를 비틀기, 또는 맵에서 Shift를 누른 채 두 번째 손가락으로 회전해도 바뀝니다. 축 고정이 켜져 있으면 객석 좌우를 기준으로 한 절대 방위가 됩니다. 페어가 선택되어 있으면 맵에서 마우스 휠로도 돌릴 수 있습니다.
  - [ ] OK    Fix: 

- **`stereoAxisLockButton`**
  - EN: Locks the stereo image orientation: the pair spreads house left/right turned by the Axis value alone, instead of following the line from the origin to the source. Use it when the image has to hold still while the source walks. L on the map toggles it for the selected pairs.
  - KO: 스테레오 이미지의 방향을 고정합니다. 원점에서 소스로 향하는 선을 따라가는 대신, 페어는 객석 좌우로 벌어지고 축 값만큼만 회전합니다. 소스가 움직여도 이미지를 고정해야 할 때 사용합니다. 맵에서 L을 누르면 선택된 페어에 대해 전환됩니다.
  - [ ] OK    Fix: 

- **`stereoWidthDial`**
  - EN: Stereo image width in metres: the physical distance between the pair's left and right legs. The channel position stays the centre of the pair. Behaves the same on straight, curved, circular and side arrays. 0 m collapses the pair to a point source. A Space Mouse push/pull with Shift held, or a Shift + second-finger pinch on the map, changes it too.
  - KO: 스테레오 이미지 폭(미터). 페어의 좌우 다리 사이의 실제 거리입니다. 채널 위치는 페어의 중심으로 유지됩니다. 직선, 곡선, 원형, 측면 어레이에서 모두 동일하게 동작합니다. 0 m이면 페어가 점음원으로 축소됩니다. Shift를 누른 채 Space Mouse를 누르기/당기기, 또는 맵에서 Shift를 누른 채 두 번째 손가락으로 핀치해도 바뀝니다.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Input Configuration to file (with backup).
  - KO: 입력 구성을 파일에 저장합니다 (백업 포함).
  - [ ] OK    Fix: 

- **`storeSnapshot`**
  - EN: Store a new snapshot of all the inputs and effects.
  - KO: 모든 입력과 이펙트의 새 스냅샷을 저장합니다.
  - [ ] OK    Fix: 

- **`tiltSlider`**
  - EN: Where is the Object pointing to in the Vertical Plane.
  - KO: 수직면에서 객체의 방향.
  - [ ] OK    Fix: 

- **`trackingActiveButton`**
  - EN: Enable or Disable Tracking for Object.
  - KO: 객체에 대한 트래킹을 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`trackingIdSelector`**
  - EN: Tracker ID for Object.
  - KO: 객체의 트래커 ID.
  - [ ] OK    Fix: 

- **`trackingSmoothDial`**
  - EN: Smoothing of Tracking Data for Object.
  - KO: 객체의 트래킹 데이터 평활화.
  - [ ] OK    Fix: 

- **`updateSnapshot`**
  - EN: Update the selected snapshot, inputs and effects (with backup).
  - KO: 선택한 스냅샷의 입력과 이펙트를 업데이트합니다 (백업 포함).
  - [ ] OK    Fix: 

## `inputs.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - KO: 입력 {channel}이(가) 클러스터 {cluster}에 할당됨
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Input configuration loaded from backup.
  - KO: 백업에서 입력 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`clusterEditAbsolute`**
  - EN: Ctrl+Shift edit: copying value to {count} other input(s) of Cluster {cluster}
  - KO: Ctrl+Shift 편집: 클러스터 {cluster}의 다른 입력 {count}개에 값 복사
  - [ ] OK    Fix: 

- **`clusterEditRelative`**
  - EN: Shift edit: applying relative change to {count} other input(s) of Cluster {cluster}
  - KO: Shift 편집: 클러스터 {cluster}의 다른 입력 {count}개에 상대 변경 적용
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Input configuration exported.
  - KO: 입력 설정을 내보냈습니다.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Input configuration imported.
  - KO: 입력 설정을 가져왔습니다.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Input configuration loaded.
  - KO: 입력 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Input configuration saved.
  - KO: 입력 설정이 저장되었습니다.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - KO: 오류: {error}
  - [ ] OK    Fix: 

- **`midiBindingConflict`**
  - EN: MIDI ch {ch} note {note} is claimed by both '{first}' and '{other}' — '{first}' wins.
  - KO: MIDI 채널 {ch} 노트 {note}이(가) '{first}'와(과) '{other}'에 모두 할당되어 있습니다 — '{first}'이(가) 우선합니다.
  - [ ] OK    Fix: 

- **`midiBindingNotSaved`**
  - EN: The MIDI note was not saved: OK only keeps the scope for the next new snapshot. Long-press Update Snapshot Scope to save the note.
  - KO: MIDI 노트가 저장되지 않았습니다. OK는 다음에 만들 새 스냅샷의 범위로만 유지합니다. 노트를 저장하려면 Update Snapshot Scope를 길게 누르세요.
  - [ ] OK    Fix: 

- **`midiPortConnected`**
  - EN: MIDI snapshot recall: '{name}' connected.
  - KO: MIDI 스냅샷 호출: '{name}'이(가) 연결되었습니다.
  - [ ] OK    Fix: 

- **`midiPortDisconnected`**
  - EN: MIDI snapshot recall: '{name}' is not connected. It reconnects when it comes back.
  - KO: MIDI 스냅샷 호출: '{name}'이(가) 연결되어 있지 않습니다. 다시 나타나면 재연결됩니다.
  - [ ] OK    Fix: 

- **`midiPortRefused`**
  - EN: MIDI snapshot recall: '{name}' could not be opened. Another application may be using it. Retrying every 2 s.
  - KO: MIDI 스냅샷 호출: '{name}'을(를) 열지 못했습니다. 다른 애플리케이션이 사용 중일 수 있습니다. 2초마다 다시 시도합니다.
  - [ ] OK    Fix: 

- **`noSnapshotSelected`**
  - EN: No snapshot selected.
  - KO: 스냅샷이 선택되지 않았습니다.
  - [ ] OK    Fix: 

- **`scopeConfigured`**
  - EN: Scope configured for next snapshot.
  - KO: 다음 스냅샷을 위한 범위가 구성되었습니다.
  - [ ] OK    Fix: 

- **`scopeSaved`**
  - EN: Snapshot scope saved.
  - KO: 스냅샷 범위가 저장되었습니다.
  - [ ] OK    Fix: 

- **`scopeWindowClosed`**
  - EN: The channels or the project folder have changed: the snapshot scope window was closed and nothing of it was kept.
  - KO: 채널 또는 프로젝트 폴더가 바뀌어 스냅샷 범위 창을 닫았습니다. 창의 내용은 보관되지 않았습니다.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - KO: System Config에서 먼저 프로젝트 폴더를 선택하세요.
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} set to Single
  - KO: 입력 {channel}이(가) 단일로 설정됨
  - [ ] OK    Fix: 

- **`snapshotActionCancelled`**
  - EN: The snapshot button you were holding was cancelled, because the selection changed.
  - KO: 선택이 바뀌어 누르고 있던 스냅샷 버튼 동작이 취소되었습니다.
  - [ ] OK    Fix: 

- **`snapshotDeleted`**
  - EN: Snapshot '{name}' deleted.
  - KO: 스냅샷 '{name}'이(가) 삭제되었습니다.
  - [ ] OK    Fix: 

- **`snapshotEffectsSkipped`**
  - EN: Snapshot '{name}': {n} effect entries skipped, no effect channel {ids}
  - KO: 스냅샷 '{name}': 이펙트 항목 {n}개 건너뜀, 이펙트 채널 {ids} 없음
  - [ ] OK    Fix: 

- **`snapshotEntriesSkipped`**
  - EN: Snapshot '{name}' loaded; {n} entries skipped, no channel {numbers}
  - KO: 스냅샷 '{name}' 불러옴; {n}개 항목 건너뜀, 채널 {numbers} 없음
  - [ ] OK    Fix: 

- **`snapshotLoaded`**
  - EN: Snapshot '{name}' loaded.
  - KO: 스냅샷 '{name}'이(가) 로드되었습니다.
  - [ ] OK    Fix: 

- **`snapshotLoadedByMidi`**
  - EN: Snapshot '{name}' recalled by MIDI.
  - KO: 스냅샷 '{name}'이(가) MIDI로 호출되었습니다.
  - [ ] OK    Fix: 

- **`snapshotLoadedWithoutScope`**
  - EN: Snapshot '{name}' loaded (without scope).
  - KO: 스냅샷 '{name}'이(가) 로드되었습니다 (범위 없이).
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot '{name}' not found.
  - KO: 스냅샷 '{name}'을(를) 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`snapshotPatchMismatchApplied`**
  - EN: Snapshot '{name}' applied, but it was stored under a different patching ({n} channel(s) differ) — check the channel list
  - KO: 스냅샷 '{name}' 적용됨, 하지만 다른 패치로 저장되었습니다({n}개 채널 다름) — 채널 목록을 확인하세요
  - [ ] OK    Fix: 

- **`snapshotRecallFailed`**
  - EN: Snapshot '{name}' could not be recalled: {error}
  - KO: 스냅샷 '{name}'을(를) 호출하지 못했습니다: {error}
  - [ ] OK    Fix: 

- **`snapshotScopeUpdated`**
  - EN: Snapshot '{name}' scope updated.
  - KO: 스냅샷 '{name}'의 범위가 업데이트되었습니다.
  - [ ] OK    Fix: 

- **`snapshotStored`**
  - EN: Snapshot '{name}' stored.
  - KO: 스냅샷 '{name}'이(가) 저장되었습니다.
  - [ ] OK    Fix: 

- **`snapshotUpdated`**
  - EN: Snapshot '{name}' updated.
  - KO: 스냅샷 '{name}'이(가) 업데이트되었습니다.
  - [ ] OK    Fix: 

- **`trackingDisabled`**
  - EN: Tracking disabled for Input {channel}
  - KO: 입력 {channel}의 트래킹이 비활성화됨
  - [ ] OK    Fix: 

- **`trackingSwitched`**
  - EN: Tracking switched from Input {from} to Input {to}
  - KO: 트래킹이 입력 {from}에서 입력 {to}(으)로 전환됨
  - [ ] OK    Fix: 

## `inputs.warnings`

- **`floorReflections.base`**
  - EN: Floor reflections are enabled for this input but cannot be produced:
  - KO: 이 입력에는 바닥 반사가 켜져 있지만 생성할 수 없습니다:
  - [ ] OK    Fix: 

- **`floorReflections.noSpeakers`**
  - EN: no speaker has floor reflections enabled with strictly positive horizontal and vertical parallax (listener head away from and above the speaker).
  - KO: 수평·수직 시차가 모두 엄격히 양수(청취자 머리가 스피커에서 떨어져 있고 스피커보다 위에 있음)인 상태에서 바닥 반사가 켜진 스피커가 없습니다.
  - [ ] OK    Fix: 

- **`floorReflections.onFloor`**
  - EN: the source is on the floor — raise it above the floor (Z > 0) for reflections.
  - KO: 소스가 바닥에 있습니다 — 반사를 위해 바닥 위로 올리세요 (Z > 0).
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: The live-source tamer is enabled for this input, but no speaker has live-source attenuation enabled. Enable it on at least one output for this to take effect.
  - KO: 이 입력에는 라이브 소스 테이머가 켜져 있지만 라이브 소스 감쇠가 켜진 스피커가 없습니다. 적용하려면 하나 이상의 출력에서 켜세요.
  - [ ] OK    Fix: 

- **`minimalLatency`**
  - EN: Minimal latency is enabled for this input, but no speaker has minimal latency enabled. Enable it on at least one output for this to take effect.
  - KO: 이 입력에는 최소 레이턴시가 켜져 있지만 최소 레이턴시가 켜진 스피커가 없습니다. 적용하려면 하나 이상의 출력에서 켜세요.
  - [ ] OK    Fix: 

- **`short`**
  - EN: no effect
  - KO: 효과 없음
  - [ ] OK    Fix: 

## `levelMeter.effects`

- **`tooltip`**
  - EN: effects engine: last {last} ms | budget {budget} ms | 3s peak {peak} ms | {batches} batch(es) per wake
  - KO: 이펙트 엔진: 최근 {last} ms | 예산 {budget} ms | 3초 피크 {peak} ms | 웨이크당 {batches}배치
  - [ ] OK    Fix: 

## `levelMeter.gpuStrip`

- **`inactive`**
  - EN: inactive
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`status`**
  - EN: underruns W:{wu} R:{ru} | depth {wd}/{rd} | latency {wl}/{rl} ms
  - KO: 언더런 W:{wu} R:{ru} | 깊이 {wd}/{rd} | 레이턴시 {wl}/{rl} ms
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms | underruns {under}
  - KO: 최근 {last} ms | 예산 {budget} ms | 3초 피크 {peak} ms | 언더런 {under}
  - [ ] OK    Fix: 

- **`tooltipNoUnderruns`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms
  - KO: 최근 {last} ms | 예산 {budget} ms | 3초 피크 {peak} ms
  - [ ] OK    Fix: 

## `levelMeter.tooltips`

- **`clearSolo`**
  - EN: Disengage all solo toggles
  - KO: 모든 솔로 비활성화
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Display the contribution of the input to all outputs in the Level Meter display (in Single mode) and play binaural render of soloed inputs
  - KO: 레벨 미터 디스플레이에서 입력의 모든 출력에 대한 기여도 표시(싱글 모드) 및 솔로 입력의 바이노럴 렌더링 재생
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - KO: 단일: 한 번에 하나의 입력. 다중: 여러 입력 동시에.
  - [ ] OK    Fix: 

## `map`

- **`detachedMessage`**
  - EN: The map is displayed in a separate window.
  - KO: 맵이 별도의 창에 표시되고 있습니다.
  - [ ] OK    Fix: 

## `map.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - KO: 입력 {channel}이(가) 클러스터 {cluster}에 할당되었습니다
  - [ ] OK    Fix: 

- **`assignedClusterMulti`**
  - EN: {count} inputs assigned to Cluster {cluster}
  - KO: {count}개의 입력이 클러스터 {cluster}에 할당되었습니다
  - [ ] OK    Fix: 

- **`clusterBrokenUp`**
  - EN: Cluster {cluster} broken up
  - KO: 클러스터 {cluster}이(가) 해체되었습니다
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} removed from cluster
  - KO: 입력 {channel}이(가) 클러스터에서 제거되었습니다
  - [ ] OK    Fix: 

- **`setSingleMulti`**
  - EN: {count} inputs removed from clusters
  - KO: {count}개의 입력이 클러스터에서 제거되었습니다
  - [ ] OK    Fix: 

## `map.shapes`

- **`help.colour`**
  - EN: Outline colour of the selected shapes, or of the next shapes drawn.
  - KO: 선택한 도형 또는 다음에 그릴 도형의 윤곽선 색입니다.
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes (Ctrl/Cmd+C). Pasted on a gradient map, they keep their position.
  - KO: 선택한 도형을 복사합니다(Ctrl/Cmd+C). 그라디언트 맵에 붙여넣으면 위치가 그대로 유지됩니다.
  - [ ] OK    Fix: 

- **`help.dashed`**
  - EN: Draw the outline dashed.
  - KO: 윤곽선을 점선으로 그립니다.
  - [ ] OK    Fix: 

- **`help.delete`**
  - EN: Delete the selected shapes (Delete key).
  - KO: 선택한 도형을 삭제합니다(Delete 키).
  - [ ] OK    Fix: 

- **`help.editPoints`**
  - EN: Drag the points of a line, polygon or rectangle. Double-click a point to remove it, or an edge to add one. Hold Shift to keep the dragged point level or plumb with its neighbour.
  - KO: 선, 다각형, 사각형의 점을 드래그합니다. 점을 더블클릭하면 삭제하고, 변을 더블클릭하면 점을 추가합니다. Shift를 누르면 드래그하는 점이 이웃 점과 수평 또는 수직으로 맞춰집니다.
  - [ ] OK    Fix: 

- **`help.ellipse`**
  - EN: Drag to draw an ellipse. Hold Shift for a circle.
  - KO: 드래그해 타원을 그립니다. Shift를 누르면 원이 됩니다.
  - [ ] OK    Fix: 

- **`help.freehand`**
  - EN: Drag to sketch a line. Finishing near the start closes the shape.
  - KO: 드래그해 선을 그립니다. 시작점 근처에서 끝내면 도형이 닫힙니다.
  - [ ] OK    Fix: 

- **`help.label`**
  - EN: Text shown above the selected shapes. Press Enter to apply.
  - KO: 선택한 도형 위에 표시되는 텍스트입니다. Enter를 눌러 적용합니다.
  - [ ] OK    Fix: 

- **`help.line`**
  - EN: Click to add points; double-click or press Enter to finish. The line stays open. Backspace removes the last point, Escape cancels. Hold Shift for horizontal or vertical segments.
  - KO: 클릭해 점을 추가하고, 더블클릭이나 Enter로 마칩니다. 선은 열린 상태로 남습니다. Backspace는 마지막 점을 지우고, Esc는 취소합니다. Shift를 누르면 수평 또는 수직 선분이 됩니다.
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes (Ctrl/Cmd+V). Shapes from a gradient map land in place; shapes copied on the map are offset by 0.5 m.
  - KO: 도형을 붙여넣습니다(Ctrl/Cmd+V). 그라디언트 맵의 도형은 같은 위치에, 맵에서 복사한 도형은 0.5 m 옮겨서 놓입니다.
  - [ ] OK    Fix: 

- **`help.polygon`**
  - EN: Click to add points; click the first point, double-click or press Enter to close the shape. Hold Shift for horizontal or vertical segments.
  - KO: 클릭해 점을 추가합니다. 첫 점을 클릭하거나 더블클릭 또는 Enter로 도형을 닫습니다. Shift를 누르면 수평 또는 수직 선분이 됩니다.
  - [ ] OK    Fix: 

- **`help.rectangle`**
  - EN: Drag to draw a rectangle. Hold Shift for a square.
  - KO: 드래그해 사각형을 그립니다. Shift를 누르면 정사각형이 됩니다.
  - [ ] OK    Fix: 

- **`help.select`**
  - EN: Select shapes by their outline: drag to move, the corner handles resize (Shift keeps the proportions), the round handle rotates (Shift snaps to 15°). Drag on empty space to select several; Shift+click adds or removes a shape.
  - KO: 윤곽선을 클릭해 도형을 선택합니다. 드래그하면 이동, 모서리 핸들은 크기 조절(Shift는 비율 유지), 둥근 핸들은 회전(Shift는 15° 단위)입니다. 빈 곳을 드래그하면 여러 개를 선택하고, Shift+클릭으로 도형을 추가하거나 제외합니다.
  - [ ] OK    Fix: 

- **`help.width`**
  - EN: Outline width in screen pixels: the same at every zoom.
  - KO: 화면 픽셀 단위의 윤곽선 두께로, 확대/축소해도 같습니다.
  - [ ] OK    Fix: 

- **`messages.copied`**
  - EN: {count} shape(s) copied
  - KO: 도형 {count}개를 복사했습니다
  - [ ] OK    Fix: 

- **`messages.limit`**
  - EN: The map holds at most {count} shapes
  - KO: 맵에는 도형을 최대 {count}개까지 둘 수 있습니다
  - [ ] OK    Fix: 

- **`messages.noPoints`**
  - EN: An ellipse has no points to edit: use Select to resize it
  - KO: 타원에는 편집할 점이 없습니다. 크기를 바꾸려면 Select을(를) 사용하세요
  - [ ] OK    Fix: 

## `map.tooltips`

- **`detach`**
  - EN: Detach the map into a separate window for dual-screen setups
  - KO: 듀얼 스크린 설정을 위해 맵을 별도 창으로 분리
  - [ ] OK    Fix: 

- **`editShapes`**
  - EN: Draw outline shapes on the map as visual aids: stage edges, set pieces, zones. Inputs are locked while editing; pan and zoom still work. Saved with the system configuration and shown on the remote tablet.
  - KO: 무대 가장자리, 세트, 구역 등 시각적 보조용 윤곽 도형을 맵에 그립니다. 편집 중에는 입력이 잠기지만 이동과 확대/축소는 계속 사용할 수 있습니다. 시스템 구성과 함께 저장되며 원격 태블릿에도 표시됩니다.
  - [ ] OK    Fix: 

- **`fitInputs`**
  - EN: Adjust the zoom and panning to fit all visible inputs on the display
  - KO: 모든 보이는 입력이 표시되도록 확대/축소 및 이동 조정
  - [ ] OK    Fix: 

- **`fitStage`**
  - EN: Adjust the zoom and panning to fit the stage on the display
  - KO: 무대가 표시되도록 확대/축소 및 이동 조정
  - [ ] OK    Fix: 

- **`levels`**
  - EN: Display the levels for inputs and outputs on the map
  - KO: 맵에 입력 및 출력 레벨 표시
  - [ ] OK    Fix: 

- **`secondaryTouch`**
  - EN: Suspend or restore the second-finger edits: input rotation and height, stereo image, cluster rotation and scale. Pan and zoom still work. Not saved.
  - KO: 두 번째 손가락 조작을 일시 정지하거나 재개합니다: 입력 회전과 높이, 스테레오 이미지, 클러스터 회전과 크기. 팬과 줌은 계속 작동합니다. 저장되지 않습니다.
  - [ ] OK    Fix: 

## `meta`

- **`author`**
  - EN: WFS-DIY Team
  - KO: WFS-DIY Team
  - [ ] OK    Fix: 

- **`language`**
  - EN: English
  - KO: 한국어
  - [ ] OK    Fix: 

- **`locale`**
  - EN: en
  - KO: ko
  - [ ] OK    Fix: 

- **`version`**
  - EN: 1.0.0
  - KO: 1.0.0
  - [ ] OK    Fix: 

## `network.dialogs`

- **`exportConfig`**
  - EN: Export Network Configuration
  - KO: 네트워크 설정 내보내기
  - [ ] OK    Fix: 

- **`findMyRemoteMessage`**
  - EN: Enter the password for your remote device:
  - KO: 리모컨 장치의 비밀번호를 입력하세요:
  - [ ] OK    Fix: 

- **`findMyRemotePassword`**
  - EN: Password:
  - KO: 비밀번호:
  - [ ] OK    Fix: 

- **`findMyRemoteTitle`**
  - EN: Find My Remote
  - KO: 리모컨 찾기
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration
  - KO: 네트워크 설정 가져오기
  - [ ] OK    Fix: 

- **`removeTargetMessage`**
  - EN: Delete target '{name}'?
  - KO: 대상 '{name}'을(를) 삭제하시겠습니까?
  - [ ] OK    Fix: 

- **`removeTargetTitle`**
  - EN: Remove Target
  - KO: 대상 제거
  - [ ] OK    Fix: 

- **`trackingConflictsCluster`**
  - EN: Cluster {cluster}: Inputs
  - KO: 클러스터 {cluster}: 입력
  - [ ] OK    Fix: 

- **`trackingConflictsContinue`**
  - EN: Continue
  - KO: 계속
  - [ ] OK    Fix: 

- **`trackingConflictsHeader`**
  - EN: The following clusters have multiple inputs with tracking enabled:
  - KO: 다음 클러스터에 트래킹이 활성화된 입력이 여러 개 있습니다:
  - [ ] OK    Fix: 

- **`trackingConflictsMessage`**
  - EN: \nOnly one tracked input per cluster is allowed. If you continue, tracking will be kept only for the first input in each cluster.
  - KO: \n클러스터당 하나의 트래킹 입력만 허용됩니다. 계속하면 각 클러스터의 첫 번째 입력에 대해서만 트래킹이 유지됩니다.
  - [ ] OK    Fix: 

- **`trackingConflictsTitle`**
  - EN: Tracking Conflicts Detected
  - KO: 트래킹 충돌 감지됨
  - [ ] OK    Fix: 

## `network.help`

- **`addTarget`**
  - EN: Add new network target.
  - KO: 새 네트워크 대상 추가.
  - [ ] OK    Fix: 

- **`admAxisSwap`**
  - EN: Which incoming ADM-OSC axis maps to this internal axis.
  - KO: 들어오는 ADM-OSC 축 중 어느 것이 이 내부 축에 매핑되는지 정합니다.
  - [ ] OK    Fix: 

- **`admAzFlip`**
  - EN: Invert the direction of incoming azimuth.
  - KO: 들어오는 방위각의 방향을 반전합니다.
  - [ ] OK    Fix: 

- **`admAzOffset`**
  - EN: Azimuth offset (deg) applied to incoming ADM-OSC azimuth.
  - KO: 들어오는 ADM-OSC 방위각에 적용되는 방위각 오프셋 (도).
  - [ ] OK    Fix: 

- **`admBreakpoint`**
  - EN: Normalized breakpoint (0-1) for piecewise linear stretch.
  - KO: 구간별 선형 스트레치를 위한 정규화된 분기점 (0-1).
  - [ ] OK    Fix: 

- **`admCenterOffset`**
  - EN: Physical position (m) where normalized 0.0 maps to.
  - KO: 정규화 값 0.0이 대응되는 실제 위치 (m).
  - [ ] OK    Fix: 

- **`admDistMax`**
  - EN: Maximum physical distance (m) at ADM-OSC distance=1.
  - KO: ADM-OSC 거리 = 1일 때의 최대 실제 거리 (m).
  - [ ] OK    Fix: 

- **`admDistMin`**
  - EN: Minimum physical distance (m) at ADM-OSC distance=0.
  - KO: ADM-OSC 거리 = 0일 때의 최소 실제 거리 (m).
  - [ ] OK    Fix: 

- **`admElFlip`**
  - EN: Invert the sign of incoming elevation.
  - KO: 들어오는 고도각의 부호를 반전합니다.
  - [ ] OK    Fix: 

- **`admInnerWidth`**
  - EN: Physical extent (m) from center to breakpoint.
  - KO: 중심에서 분기점까지의 실제 범위 (m).
  - [ ] OK    Fix: 

- **`admInputAssign`**
  - EN: Assign this input to an ADM-OSC mapping for receive/transmit.
  - KO: 이 입력을 수신/송신용 ADM-OSC 매핑에 할당합니다.
  - [ ] OK    Fix: 

- **`admLinkAll`**
  - EN: Select all 6 sides at once for uniform editing.
  - KO: 6개 면을 한 번에 선택하여 균일하게 편집합니다.
  - [ ] OK    Fix: 

- **`admMapping`**
  - EN: Select an ADM-OSC mapping to configure. Cart = Cartesian (xyz), Polar = spherical (aed).
  - KO: 구성할 ADM-OSC 매핑을 선택합니다. Cart = 데카르트 좌표 (xyz), Polar = 구면 좌표 (aed).
  - [ ] OK    Fix: 

- **`admMappingPanel`**
  - EN: Drag dots to edit mapping. Click axis title to swap, click Flip to invert. Hold Shift to edit both sides symmetrically.
  - KO: 점을 드래그하여 매핑 편집. 축 제목을 클릭하여 교체, Flip을 클릭하여 반전. Shift를 누른 채로 양쪽을 대칭으로 편집.
  - [ ] OK    Fix: 

- **`admOuterWidth`**
  - EN: Physical extent (m) from breakpoint to ±1.
  - KO: 분기점에서 ±1까지의 실제 범위 (m).
  - [ ] OK    Fix: 

- **`admSideSelect`**
  - EN: Select sides to edit. Changes apply to all selected sides at once.
  - KO: 편집할 면을 선택합니다. 변경 사항은 선택한 모든 면에 한 번에 적용됩니다.
  - [ ] OK    Fix: 

- **`admSignFlip`**
  - EN: Invert the sign of the incoming axis value.
  - KO: 들어오는 축 값의 부호를 반전합니다.
  - [ ] OK    Fix: 

- **`currentIP`**
  - EN: IP address of the Processor.
  - KO: 프로세서의 IP 주소.
  - [ ] OK    Fix: 

- **`dataMode`**
  - EN: Select UDP or TCP data transmission.
  - KO: UDP 또는 TCP 데이터 전송을 선택.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Network Configuration to file.
  - KO: 네트워크 구성을 파일로 내보내기.
  - [ ] OK    Fix: 

- **`findMyRemote`**
  - EN: Make your Remote Flash and Buzz to Find it.
  - KO: 리모컨을 깜박이고 진동시켜 찾습니다.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration from file.
  - KO: 파일에서 네트워크 구성 가져오기.
  - [ ] OK    Fix: 

- **`networkInterface`**
  - EN: Select the Network Interface.
  - KO: Network Interface를 선택합니다.
  - [ ] OK    Fix: 

- **`openLogWindow`**
  - EN: Open Network Logging window.
  - KO: 네트워크 로그 창 열기.
  - [ ] OK    Fix: 

- **`oscQueryEnable`**
  - EN: Enable/disable OSC Query server for automatic parameter discovery via HTTP/WebSocket.
  - KO: HTTP/WebSocket을 통한 자동 파라미터 검색을 위해 OSC Query 서버를 활성화/비활성화합니다.
  - [ ] OK    Fix: 

- **`oscQueryPort`**
  - EN: HTTP port for OSC Query discovery. Other apps can browse parameters at http://localhost:<port>/
  - KO: OSC Query 검색용 HTTP 포트. 다른 앱은 http://localhost:<port>/에서 파라미터를 탐색할 수 있습니다.
  - [ ] OK    Fix: 

- **`oscSourceFilter`**
  - EN: Filter incoming OSC: Accept All sources or only Registered connections with Rx enabled.
  - KO: 수신 OSC 필터링: 모든 소스 수락 또는 Rx 활성화된 등록된 연결만.
  - [ ] OK    Fix: 

- **`protocol`**
  - EN: Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.
  - KO: 프로토콜 선택: DISABLED, OSC, REMOTE 또는 ADM-OSC.
  - [ ] OK    Fix: 

- **`psnInterface`**
  - EN: Network interface for PSN multicast reception
  - KO: PSN 멀티캐스트 수신용 네트워크 인터페이스
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Network Configuration from backup file.
  - KO: 백업 파일에서 네트워크 구성 다시 불러오기.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Network Configuration from file.
  - KO: 파일에서 네트워크 구성 다시 불러오기.
  - [ ] OK    Fix: 

- **`removeTarget`**
  - EN: Delete this Network Target.
  - KO: 이 네트워크 대상 삭제.
  - [ ] OK    Fix: 

- **`rxEnable`**
  - EN: Enable or Disable Data Reception.
  - KO: 데이터 수신을 활성화 또는 비활성화합니다.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Network Configuration to file.
  - KO: 네트워크 구성을 파일에 저장.
  - [ ] OK    Fix: 

- **`targetIP`**
  - EN: IP Address of the Target (use 127.0.0.1 for local host).
  - KO: 대상의 IP 주소 (로컬 호스트는 127.0.0.1 사용).
  - [ ] OK    Fix: 

- **`targetName`**
  - EN: Network Target Name.
  - KO: 네트워크 대상 이름.
  - [ ] OK    Fix: 

- **`tcpPort`**
  - EN: TCP Receive Port of the Processor.
  - KO: 프로세서의 TCP 수신 포트.
  - [ ] OK    Fix: 

- **`trackingEnabled`**
  - EN: Enable or Disable Incoming Tracking data processing.
  - KO: 수신 트래킹 데이터 처리를 활성화 또는 비활성화합니다.
  - [ ] OK    Fix: 

- **`trackingFlipX`**
  - EN: Invert Axis of Tracking X Coordinate.
  - KO: 트래킹 X 좌표 축 반전.
  - [ ] OK    Fix: 

- **`trackingFlipY`**
  - EN: Invert Axis of Tracking Y Coordinate.
  - KO: 트래킹 Y 좌표 축 반전.
  - [ ] OK    Fix: 

- **`trackingFlipZ`**
  - EN: Invert Axis of Tracking Z Coordinate.
  - KO: 트래킹 Z 좌표 축 반전.
  - [ ] OK    Fix: 

- **`trackingOffsetX`**
  - EN: Offset Tracking X Coordinate.
  - KO: 트래킹 X 좌표 오프셋.
  - [ ] OK    Fix: 

- **`trackingOffsetY`**
  - EN: Offset Tracking Y Coordinate.
  - KO: 트래킹 Y 좌표 오프셋.
  - [ ] OK    Fix: 

- **`trackingOffsetZ`**
  - EN: Offset Tracking Z Coordinate.
  - KO: 트래킹 Z 좌표 오프셋.
  - [ ] OK    Fix: 

- **`trackingOscPath`**
  - EN: OSC Path for the Tracking in OSC Mode (starts with a /)
  - KO: OSC 모드에서의 트래킹 OSC Path (/로 시작)
  - [ ] OK    Fix: 

- **`trackingPort`**
  - EN: Specify the Port to receive Tracking data.
  - KO: 트래킹 데이터를 수신할 포트를 지정.
  - [ ] OK    Fix: 

- **`trackingProtocol`**
  - EN: Select the type of Tracking Protocol.
  - KO: 트래킹 프로토콜 유형 선택.
  - [ ] OK    Fix: 

- **`trackingScaleX`**
  - EN: Scale Tracking X Coordinate.
  - KO: 트래킹 X 좌표 스케일.
  - [ ] OK    Fix: 

- **`trackingScaleY`**
  - EN: Scale Tracking Y Coordinate.
  - KO: 트래킹 Y 좌표 스케일.
  - [ ] OK    Fix: 

- **`trackingScaleZ`**
  - EN: Scale Tracking Z Coordinate.
  - KO: 트래킹 Z 좌표 스케일.
  - [ ] OK    Fix: 

- **`txEnable`**
  - EN: Enable or Disable Data Transmission.
  - KO: 데이터 전송을 활성화 또는 비활성화합니다.
  - [ ] OK    Fix: 

- **`txPort`**
  - EN: Transmit Port for this Target.
  - KO: 이 대상의 전송 포트.
  - [ ] OK    Fix: 

- **`udpPort`**
  - EN: UDP Receive Port of the Processor.
  - KO: 프로세서의 UDP 수신 포트.
  - [ ] OK    Fix: 

## `network.messages`

- **`configExported`**
  - EN: Network configuration exported.
  - KO: 네트워크 설정을 내보냈습니다.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Network configuration imported.
  - KO: 네트워크 설정을 가져왔습니다.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Network configuration loaded from backup.
  - KO: 백업에서 네트워크 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Network config file not found.
  - KO: 네트워크 설정 파일을 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Network configuration reloaded.
  - KO: 네트워크 설정이 다시 로드되었습니다.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Network configuration saved.
  - KO: 네트워크 설정이 저장되었습니다.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - KO: 오류: {error}
  - [ ] OK    Fix: 

- **`findDeviceSent`**
  - EN: Find Device command sent.
  - KO: 장치 찾기 명령이 전송되었습니다.
  - [ ] OK    Fix: 

- **`godotCueCreated`**
  - EN: Go.dot cue created: {name}
  - KO: Go.dot 큐 생성: {name}
  - [ ] OK    Fix: 

- **`godotCueRefused`**
  - EN: Go.dot refused the cue: {reason}
  - KO: Go.dot이 큐를 거부했습니다: {reason}
  - [ ] OK    Fix: 

- **`godotCueUpdated`**
  - EN: Go.dot cue updated: {name}
  - KO: Go.dot 큐 업데이트: {name}
  - [ ] OK    Fix: 

- **`godotDeclareRefused`**
  - EN: Go.dot refused WFS-DIY's declaration: {reason}
  - KO: Go.dot이 WFS-DIY 등록을 거부했습니다: {reason}
  - [ ] OK    Fix: 

- **`godotDeclared`**
  - EN: WFS-DIY is declared in Go.dot
  - KO: WFS-DIY가 Go.dot에 등록되었습니다
  - [ ] OK    Fix: 

- **`godotDescribeFailed`**
  - EN: Go.dot could not read WFS-DIY's parameters: {problem}
  - KO: Go.dot이 WFS-DIY 파라미터를 읽지 못했습니다: {problem}
  - [ ] OK    Fix: 

- **`godotDescribed`**
  - EN: Go.dot read {count} WFS-DIY parameters for its menus
  - KO: Go.dot이 메뉴용으로 WFS-DIY 파라미터 {count}개를 읽었습니다
  - [ ] OK    Fix: 

- **`godotNoAnswer`**
  - EN: No answer from Go.dot: is it running, and does its Network tab let this machine in?
  - KO: Go.dot의 응답이 없습니다. 실행 중이며 Network 탭에서 이 컴퓨터를 허용하고 있습니까?
  - [ ] OK    Fix: 

- **`maxTargetsReached`**
  - EN: Maximum Number of Targets/Servers Reached.
  - KO: 대상/서버의 최대 수에 도달했습니다.
  - [ ] OK    Fix: 

- **`noBackupFound`**
  - EN: No backup files found.
  - KO: 백업 파일을 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`onlyOneRemote`**
  - EN: Only one REMOTE connection is allowed.
  - KO: 리모트 연결은 하나만 허용됩니다.
  - [ ] OK    Fix: 

- **`oscManagerError`**
  - EN: Error: OSC Manager not available
  - KO: 오류: OSC 관리자를 사용할 수 없습니다
  - [ ] OK    Fix: 

- **`passwordEmpty`**
  - EN: Password cannot be empty.
  - KO: 비밀번호는 비워둘 수 없습니다.
  - [ ] OK    Fix: 

- **`portUnavailable`**
  - EN: {what}: port {port} could not be opened. Another program may be using it.
  - KO: {what}: 포트 {port}을(를) 열 수 없습니다. 다른 프로그램이 사용 중일 수 있습니다.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - KO: System Config에서 먼저 프로젝트 폴더를 선택하세요.
  - [ ] OK    Fix: 

## `network.remote`

- **`notResponding`**
  - EN: Remote not responding — check the tablet's IP/port and that WFS Control is running and up to date
  - KO: Remote가 응답하지 않습니다 — 태블릿의 IP/포트와 WFS Control이 실행 중이고 최신 버전인지 확인하세요
  - [ ] OK    Fix: 

- **`protocolMismatch`**
  - EN: Remote app uses protocol v{remote}, expected v{local} — update the tablet app
  - KO: 리모트 앱이 프로토콜 v{remote}을(를) 사용 중입니다. v{local}이(가) 필요합니다 — 태블릿 앱을 업데이트하세요
  - [ ] OK    Fix: 

- **`sendFailing`**
  - EN: Sending to the tablet fails — on macOS, allow WFS-DIY under System Settings › Privacy & Security › Local Network, and check that this computer is on the tablet's network
  - KO: 태블릿으로 전송하지 못하고 있습니다 — macOS에서는 시스템 설정 › 개인정보 보호 및 보안 › 로컬 네트워크에서 WFS-DIY를 허용하고, 이 컴퓨터가 태블릿과 같은 네트워크에 있는지 확인하세요
  - [ ] OK    Fix: 

## `networkLog.dialogs`

- **`exportCompleteMessage`**
  - EN: Log exported to: {path}
  - KO: 로그가 내보내졌습니다: {path}
  - [ ] OK    Fix: 

- **`exportCompleteTitle`**
  - EN: Export Complete
  - KO: 내보내기 완료
  - [ ] OK    Fix: 

- **`exportFailedMessage`**
  - EN: Could not write to file: {path}
  - KO: 파일에 쓸 수 없습니다: {path}
  - [ ] OK    Fix: 

- **`exportFailedTitle`**
  - EN: Export Failed
  - KO: 내보내기 실패
  - [ ] OK    Fix: 

## `networkLog.status`

- **`rejected`**
  - EN: REJECTED
  - KO: 거부됨
  - [ ] OK    Fix: 

## `outputs.dialogs`

- **`export`**
  - EN: Export Output Configuration
  - KO: 출력 설정 내보내기
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Output Configuration
  - KO: 출력 설정 가져오기
  - [ ] OK    Fix: 

## `outputs.help`

- **`angleOff`**
  - EN: Output Channel Will Not Amplify Objects in this Angle in Front of it. (changes may affect the rest of the array)
  - KO: 출력 채널은 앞쪽의 이 각도 내에 있는 오브젝트를 증폭하지 않습니다. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Output Channel Will Amplify Objects in this Angle in its Back. (changes may affect the rest of the array)
  - KO: 출력 채널은 뒤쪽의 이 각도 내에 있는 오브젝트를 증폭합니다. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`applyToArray`**
  - EN: Apply Changes to the rest of the Array (Absolute value or Relative changes).
  - KO: 어레이의 나머지에 변경 사항 적용 (절대값 또는 상대적 변경).
  - [ ] OK    Fix: 

- **`arrayMute`**
  - EN: Mute or unmute every speaker of this output's array. Session only: not saved with the project and cleared when one is loaded. Unavailable for Single outputs.
  - KO: 이 출력이 속한 어레이의 모든 스피커를 뮤트하거나 뮤트 해제합니다. 세션 동안만 유지되며 프로젝트에 저장되지 않고 프로젝트를 불러오면 해제됩니다. Single 출력에서는 사용할 수 없습니다.
  - [ ] OK    Fix: 

- **`arraySelector`**
  - EN: Selected Output Channel is part of Array.
  - KO: 선택한 출력 채널이 어레이의 일부입니다.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Output Channel Attenuation. (changes may affect the rest of the array)
  - KO: 출력 채널 감쇠. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Output Channel Number and Selection.
  - KO: 출력 채널 번호 및 선택.
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - KO: 좌표 표시 모드: 직교 좌표 (X/Y/Z), 원통 좌표 (반지름/방위각/높이) 또는 구면 좌표 (반지름/방위각/앙각).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Output Channel Delay (positive values) or Latency Compensation (negative values). (changes may affect the rest of the array)
  - KO: 출력 채널 딜레이 (양수 값) 또는 레이턴시 보정 (음수 값). (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`directional`**
  - EN: Output Channel Directional Control. Drag to change orientation, Shift+drag for Angle Off, Alt+drag for Angle On. (changes may affect the rest of the array)
  - KO: 출력 채널 방향 제어. 드래그하여 방향 변경, Shift+드래그로 Angle Off, Alt+드래그로 Angle On. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Ratio of Distance Attenuation for Selected Output. (changes may affect the rest of the array)
  - KO: 선택한 출력의 거리 감쇠 비율. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle Band {band} on/off. When off the band is bypassed.
  - KO: 밴드 {band} 켜기/끄기. 꺼진 밴드는 바이패스됩니다.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this output.
  - KO: 이 출력의 EQ 처리를 활성화/비활성화합니다.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all EQ bands to their default values.
  - KO: 길게 눌러 모든 EQ 밴드를 기본값으로 초기화합니다.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Output EQ Band {band} frequency (20 Hz - 20 kHz).
  - KO: Output EQ 밴드 {band} 주파수 (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Output EQ Band {band} gain (-24 to +24 dB).
  - KO: Output EQ 밴드 {band} 게인 (-24~+24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Output EQ Band {band} Q factor (0.1 - 10.0).
  - KO: Output EQ 밴드 {band} Q 팩터 (0.1 - 10.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset Band {band} to its default values.
  - KO: 길게 눌러 밴드 {band}를 기본값으로 초기화합니다.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Output EQ Band {band} filter shape.
  - KO: Output EQ 밴드 {band} 필터 형태.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Output Configuration to file (with file explorer window).
  - KO: 출력 설정을 파일로 내보냅니다 (파일 탐색기 창 포함).
  - [ ] OK    Fix: 

- **`floorReflections`**
  - EN: Allow or exclude this speaker from Floor Reflections.
  - KO: 이 스피커를 Floor Reflections에 포함하거나 제외합니다.
  - [ ] OK    Fix: 

- **`hParallax`**
  - EN: Horizontal Distance from Speaker to 'Targeted' Listener. (changes may affect the rest of the array)
  - KO: 스피커에서 '대상' 청취자까지의 수평 거리. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: Loss of High Frequency Depending on Distance from Object to Output. (changes may affect the rest of the array)
  - KO: 오브젝트에서 출력까지의 거리에 따른 고주파 손실. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Output Configuration from file (with file explorer window).
  - KO: 파일에서 출력 설정을 가져옵니다 (파일 탐색기 창 포함).
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: Allow or exclude this speaker from Live Source Attenuation. (may affect the rest of the array)
  - KO: 이 스피커를 Live Source 감쇠에 포함하거나 제외합니다. (어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide The Selected Output on the Map.
  - KO: 선택한 출력을 맵에서 보이게 하거나 숨깁니다.
  - [ ] OK    Fix: 

- **`minLatency`**
  - EN: Allow or exclude this speaker from Minimal Latency processing. (may affect the rest of the array)
  - KO: 이 스피커를 Minimal Latency 처리에 포함하거나 제외합니다. (어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Output Channel Name (editable).
  - KO: 표시되는 출력 채널 이름 (편집 가능).
  - [ ] OK    Fix: 

- **`outputOn`**
  - EN: Switch this output off for the whole show, or back on. Off, nothing is sent to it and it is hidden on the Map, on the tablet and in the input visualisation. It keeps its number, its hardware output, its mutes and its array settings.
  - KO: 이 출력을 공연 전체에 걸쳐 끄거나 다시 켭니다. 꺼져 있는 동안에는 신호가 전송되지 않으며 맵, 태블릿, 입력 시각화에 표시되지 않습니다. 번호, 하드웨어 출력, 뮤트, 어레이 설정은 유지됩니다.
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Output Channel Vertical Orientation used to Determine which Objects get amplified. (changes may affect the rest of the array)
  - KO: 어떤 오브젝트가 증폭되는지 결정하는 데 사용되는 출력 채널의 수직 방향. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Output Channel {name} ({unit}).
  - KO: 출력 채널 {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Output Channel {name} ({unit}).
  - KO: 출력 채널 {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Output Channel {name} ({unit}).
  - KO: 출력 채널 {name} ({unit}).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Output Configuration from backup file.
  - KO: 백업 파일에서 출력 설정을 다시 로드합니다.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Output Configuration from file.
  - KO: 파일에서 출력 설정을 다시 로드합니다.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Output Configuration to file (with backup).
  - KO: 출력 설정을 파일로 저장합니다 (백업 포함).
  - [ ] OK    Fix: 

- **`systemImport`**
  - EN: Open the speaker system of a d&b ArrayCalc project, an L-Acoustics Soundvision report or a Holophonix preset, rearrange it and write it to the outputs.
  - KO: d&b ArrayCalc 프로젝트, L-Acoustics Soundvision 보고서 또는 Holophonix 프리셋의 스피커 시스템을 열고 정리하여 출력에 기록합니다.
  - [ ] OK    Fix: 

- **`vParallax`**
  - EN: Vertical Distance from Speaker to 'Targeted' Listener. Positive when the Speaker is Below the head of the Listener. (changes may affect the rest of the array)
  - KO: 스피커에서 '대상' 청취자까지의 수직 거리. 스피커가 청취자의 머리 아래에 있을 때 양수. (변경 사항이 어레이의 나머지에 영향을 줄 수 있습니다)
  - [ ] OK    Fix: 

- **`wizardOfOutZ`**
  - EN: Open Wizard of OutZ to Position Speaker Arrays Conveniently.
  - KO: Wizard of OutZ를 열어 스피커 어레이를 편리하게 배치합니다.
  - [ ] OK    Fix: 

## `outputs.messages`

- **`arrayEditSingle`**
  - EN: Ctrl edit: change applied to this output only (Array {array} not affected)
  - KO: Ctrl 편집: 변경이 이 출력에만 적용됨 (어레이 {array}에는 영향 없음)
  - [ ] OK    Fix: 

- **`arrayMuted`**
  - EN: Array {array} muted
  - KO: 어레이 {array} 뮤트됨
  - [ ] OK    Fix: 

- **`arrayUnmuted`**
  - EN: Array {array} unmuted
  - KO: 어레이 {array} 뮤트 해제됨
  - [ ] OK    Fix: 

- **`assignedToArray`**
  - EN: Output {num} assigned to Array {array}
  - KO: 출력 {num}이(가) 어레이 {array}에 할당됨
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Output configuration loaded from backup.
  - KO: 백업에서 출력 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Output configuration exported.
  - KO: 출력 설정을 내보냈습니다.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Output configuration imported.
  - KO: 출력 설정을 가져왔습니다.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Output configuration loaded.
  - KO: 출력 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Output config file not found.
  - KO: 출력 설정 파일을 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Output configuration reloaded.
  - KO: 출력 설정이 다시 로드되었습니다.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Output configuration saved.
  - KO: 출력 설정이 저장되었습니다.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - KO: 오류: {error}
  - [ ] OK    Fix: 

- **`noBackup`**
  - EN: No backup output configuration found.
  - KO: 출력 설정 백업을 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - KO: System Config에서 먼저 프로젝트 폴더를 선택하세요.
  - [ ] OK    Fix: 

- **`setToSingle`**
  - EN: Output {num} set to Single
  - KO: 출력 {num}이(가) 단일로 설정됨
  - [ ] OK    Fix: 

## `redundancy.alarm`

- **`cannotListen`**
  - EN: Another program holds the link's TCP port: the backup computer cannot reach this one. Choose another port on both.
  - KO: 다른 프로그램이 링크의 TCP 포트를 사용하고 있어 백업 컴퓨터가 이 컴퓨터에 연결할 수 없습니다. 두 컴퓨터에서 다른 포트를 선택하세요.
  - [ ] OK    Fix: 

- **`differs`**
  - EN: The two computers do not hold the same show: {what}
  - KO: 두 컴퓨터의 쇼가 같지 않습니다: {what}
  - [ ] OK    Fix: 

- **`noPeer`**
  - EN: The backup computer needs the address of the main computer.
  - KO: Backup 컴퓨터에는 Main 컴퓨터의 주소가 필요합니다.
  - [ ] OK    Fix: 

- **`peerDeviceGone`**
  - EN: The other computer makes no sound: its audio interface ({device}) is gone.
  - KO: 다른 컴퓨터에서 소리가 나지 않습니다. 오디오 인터페이스({device})가 사라졌습니다.
  - [ ] OK    Fix: 

- **`peerLost`**
  - EN: The other computer is lost. This one is sending.
  - KO: 다른 컴퓨터와의 연결이 끊겼습니다. 이 컴퓨터가 송신하고 있습니다.
  - [ ] OK    Fix: 

- **`peerNoSound`**
  - EN: The other computer makes no sound: its processing does not run.
  - KO: 다른 컴퓨터에서 소리가 나지 않습니다. 프로세싱이 실행되고 있지 않습니다.
  - [ ] OK    Fix: 

- **`peerStalled`**
  - EN: The other computer is there but acts on nothing.
  - KO: 다른 컴퓨터가 연결되어 있지만 반응하지 않습니다.
  - [ ] OK    Fix: 

- **`peerSwitchedOff`**
  - EN: Processing was switched off on the other computer: it would take over in silence.
  - KO: 다른 컴퓨터에서 프로세싱이 꺼졌습니다. 이어받아도 무음이 됩니다.
  - [ ] OK    Fix: 

- **`sameRole`**
  - EN: The other computer has the same role as this one. One must be the main computer, the other the backup computer.
  - KO: 다른 컴퓨터가 이 컴퓨터와 같은 역할입니다. 하나는 Main 컴퓨터, 다른 하나는 Backup 컴퓨터여야 합니다.
  - [ ] OK    Fix: 

- **`twoMains`**
  - EN: Both computers are sending. Choose the one that keeps the show.
  - KO: 두 컴퓨터가 모두 송신하고 있습니다. 쇼를 유지할 컴퓨터를 선택하세요.
  - [ ] OK    Fix: 

- **`version`**
  - EN: The other computer runs another version of the link. Install the same version of WFS-DIY on both.
  - KO: 다른 컴퓨터의 링크 버전이 다릅니다. 두 컴퓨터에 같은 버전의 WFS-DIY를 설치하세요.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for the main computer. This one sends nothing.
  - KO: Main 컴퓨터를 기다리는 중입니다. 이 컴퓨터는 아무것도 송신하지 않습니다.
  - [ ] OK    Fix: 

## `redundancy.help`

- **`handOver`**
  - EN: Long press: the other computer sends from now on, and this one follows it.
  - KO: 길게 누르기: 이제부터 다른 컴퓨터가 송신하고 이 컴퓨터가 따라갑니다.
  - [ ] OK    Fix: 

- **`keep`**
  - EN: Long press: this computer keeps the show, and the other one follows it.
  - KO: 길게 누르기: 이 컴퓨터가 쇼를 유지하고 다른 컴퓨터가 따라옵니다.
  - [ ] OK    Fix: 

- **`peers`**
  - EN: IP address of the main computer, as this one reaches it. Two addresses separated by a space for two network paths.
  - KO: 이 컴퓨터에서 접속하는 Main 컴퓨터의 IP 주소입니다. 네트워크 경로가 둘이면 주소 두 개를 공백으로 구분합니다.
  - [ ] OK    Fix: 

- **`peersOfBackup`**
  - EN: IP address of the backup computer. With an address here, only that computer may link to this one; with none, whichever computer asks.
  - KO: Backup 컴퓨터의 IP 주소입니다. 여기에 주소를 넣으면 그 컴퓨터만 이 컴퓨터에 링크할 수 있고, 비워 두면 요청하는 어떤 컴퓨터든 링크할 수 있습니다.
  - [ ] OK    Fix: 

- **`port`**
  - EN: TCP port of the link between the two computers. The same on both.
  - KO: 두 컴퓨터 사이 링크의 TCP 포트입니다. 양쪽이 같아야 합니다.
  - [ ] OK    Fix: 

- **`realign`**
  - EN: The show of the computer that sends goes whole to the one that follows it, which then holds the same.
  - KO: 송신하는 컴퓨터의 쇼 전체가 따라오는 컴퓨터로 전송되어 같은 쇼를 갖게 됩니다.
  - [ ] OK    Fix: 

- **`role`**
  - EN: This computer's part in a pair of processors. The main computer sends; the backup computer follows it and takes over when it falls silent. Kept on this computer, never in the show.
  - KO: 프로세서 한 쌍에서 이 컴퓨터가 맡는 역할입니다. Main 컴퓨터가 송신하고, Backup 컴퓨터는 이를 따라가다가 응답이 없으면 넘겨받습니다. 이 컴퓨터에 저장되며 쇼에는 저장되지 않습니다.
  - [ ] OK    Fix: 

- **`seat`**
  - EN: What this computer is in the pair, and what it is doing.
  - KO: 페어에서 이 컴퓨터가 무엇이며 무엇을 하고 있는지 보여줍니다.
  - [ ] OK    Fix: 

- **`takeOver`**
  - EN: Long press: this computer sends from now on, and the other one follows it.
  - KO: 길게 누르기: 이제부터 이 컴퓨터가 송신하고 다른 컴퓨터가 따라옵니다.
  - [ ] OK    Fix: 

- **`takePatch`**
  - EN: Whether the backup computer takes the audio patch of the main computer (two identical audio interfaces) or keeps its own (different interfaces).
  - KO: Backup 컴퓨터가 Main 컴퓨터의 오디오 패치를 가져올지(같은 오디오 인터페이스 두 대), 자기 패치를 유지할지(서로 다른 인터페이스) 정합니다.
  - [ ] OK    Fix: 

- **`timeout`**
  - EN: Silence from the other computer, in seconds, after which the link counts as lost. The backup computer then takes over.
  - KO: 다른 컴퓨터가 이 시간(초) 동안 응답하지 않으면 링크가 끊긴 것으로 봅니다. 그러면 Backup 컴퓨터가 넘겨받습니다.
  - [ ] OK    Fix: 

## `redundancy.messages`

- **`exportAsked`**
  - EN: Asked of the computer that sends, which writes the cue.
  - KO: 송신하는 컴퓨터에 요청했습니다. 큐는 그 컴퓨터가 작성합니다.
  - [ ] OK    Fix: 

- **`exportHeld`**
  - EN: Not sent: this computer is not the one that sends. Do it on the other computer.
  - KO: 전송되지 않음: 이 컴퓨터는 전송하는 쪽이 아닙니다. 다른 컴퓨터에서 실행하세요.
  - [ ] OK    Fix: 

- **`heldElsewhere`**
  - EN: Held at the other computer: let go there first.
  - KO: 다른 컴퓨터에서 조작 중입니다. 먼저 그쪽에서 놓으세요.
  - [ ] OK    Fix: 

- **`importElsewhere`**
  - EN: This computer follows: bring the file in on the other one. Files are not sent between the two.
  - KO: 이 컴퓨터는 따라가는 쪽입니다. 파일은 다른 컴퓨터에서 가져오세요. 두 컴퓨터 사이에 파일은 전송되지 않습니다.
  - [ ] OK    Fix: 

- **`notAnAddress`**
  - EN: Not an IP address: {address}. Four numbers are needed, as in 192.168.1.20. Nothing was changed.
  - KO: IP 주소가 아닙니다: {address}. 192.168.1.20처럼 숫자 네 개가 필요합니다. 아무것도 변경되지 않았습니다.
  - [ ] OK    Fix: 

- **`recallAsked`**
  - EN: Snapshot {name}: asked of the computer that sends, which recalls it for both.
  - KO: 스냅샷 {name}: 송신 컴퓨터에 요청했습니다. 두 컴퓨터 모두에서 불러옵니다.
  - [ ] OK    Fix: 

- **`shapeElsewhere`**
  - EN: This computer follows: channels, shapes, sampler sets and network targets are added, moved or removed on the other one. It is put back.
  - KO: 이 컴퓨터는 따라가는 쪽입니다. 채널, 도형, 샘플러 세트, 네트워크 대상의 추가, 이동, 삭제는 다른 컴퓨터에서 하세요. 이 컴퓨터는 원래대로 돌아갑니다.
  - [ ] OK    Fix: 

## `reverbs`

- **`noChannels`**
  - EN: No reverb channels configured.\n\nSet the number of Reverb Channels in System Config.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.algorithm`

- **`irGpuActive`**
  - EN: GPU: {device} (+{ms} ms wet)
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`irGpuFallback`**
  - EN: GPU unavailable - using CPU: {error}
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.dialogs`

- **`export`**
  - EN: Export Reverb Configuration
  - KO: 리버브 설정 내보내기
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Reverb Configuration
  - KO: 리버브 설정 가져오기
  - [ ] OK    Fix: 

## `reverbs.help`

- **`algoCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - KO: 3밴드 감쇠용 고역 크로스오버 주파수 (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`algoCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - KO: 3밴드 감쇠용 저역 크로스오버 주파수 (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`algoDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 100%).
  - KO: 에코 밀도를 제어하는 확산량 (0 - 100%).
  - [ ] OK    Fix: 

- **`algoFDN`**
  - EN: Select FDN (Feedback Delay Network) reverb algorithm.
  - KO: FDN (Feedback Delay Network) 리버브 알고리즘 선택.
  - [ ] OK    Fix: 

- **`algoFDNGpu`**
  - EN: Run the FDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - KO: FDN 리버브를 GPU에서 실행합니다(웻 신호에만 약 20 ms 추가). GPU를 사용할 수 없으면 자동으로 CPU로 전환됩니다.
  - [ ] OK    Fix: 

- **`algoFDNSize`**
  - EN: FDN delay line size multiplier (0.5 - 2.0x).
  - KO: FDN 딜레이 라인 크기 배수 (0.5 - 2.0x).
  - [ ] OK    Fix: 

- **`algoIR`**
  - EN: Select IR (Impulse Response convolution) reverb algorithm.
  - KO: IR (임펄스 응답 컨볼루션) 리버브 알고리즘 선택.
  - [ ] OK    Fix: 

- **`algoIRFile`**
  - EN: Select or import an impulse response file for convolution.
  - KO: 컨볼루션용 임펄스 응답 파일 선택 또는 가져오기.
  - [ ] OK    Fix: 

- **`algoIRGpu`**
  - EN: Run the IR convolution on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - KO: IR 컨볼루션을 GPU에서 실행합니다(웻 신호에만 약 20 ms 추가). GPU를 사용할 수 없으면 자동으로 CPU로 전환됩니다.
  - [ ] OK    Fix: 

- **`algoIRLength`**
  - EN: Maximum impulse response length (0.1 - 6.0 seconds).
  - KO: 최대 임펄스 응답 길이 (0.1 - 6.0초).
  - [ ] OK    Fix: 

- **`algoIRTrim`**
  - EN: Trim the start of the impulse response (0 - 100 ms).
  - KO: 임펄스 응답의 시작 부분 트리밍 (0 - 100 ms).
  - [ ] OK    Fix: 

- **`algoPerNode`**
  - EN: Use a separate IR for each reverb node, or share one IR.
  - KO: 각 리버브 노드에 별도의 IR을 사용하거나 하나의 IR을 공유.
  - [ ] OK    Fix: 

- **`algoRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - KO: 리버브 감쇠 시간 RT60 (0.2 - 8.0초).
  - [ ] OK    Fix: 

- **`algoRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - KO: 고역 RT60 배수 (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - KO: 저역 RT60 배수 (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoSDN`**
  - EN: Select SDN (Scattering Delay Network) reverb algorithm.
  - KO: SDN (Scattering Delay Network) 리버브 알고리즘 선택.
  - [ ] OK    Fix: 

- **`algoSDNGpu`**
  - EN: Run the SDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - KO: SDN 리버브를 GPU에서 실행합니다(웻 신호에만 약 20 ms 추가). GPU를 사용할 수 없으면 자동으로 CPU로 전환됩니다.
  - [ ] OK    Fix: 

- **`algoSDNScale`**
  - EN: SDN inter-node delay scale factor (0.5 - 4.0x).
  - KO: SDN 노드 간 지연 스케일 팩터 (0.5 - 4.0x).
  - [ ] OK    Fix: 

- **`algoWetLevel`**
  - EN: Wet/dry mix level for reverb output (-60 to +12 dB).
  - KO: 리버브 출력의 웻/드라이 믹스 레벨 (-60 ~ +12 dB).
  - [ ] OK    Fix: 

- **`angleOff`**
  - EN: Angle at which no amplification occurs (0-179 degrees).
  - KO: 증폭이 발생하지 않는 각도 (0-179도).
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Angle at which amplification starts (1-180 degrees).
  - KO: 증폭이 시작되는 각도 (1-180도).
  - [ ] OK    Fix: 

- **`applyToAllNodes`**
  - EN: When ON, parameter edits are applied to every reverb node at once; when OFF, only the selected node. Runtime only - only future edits propagate.
  - KO: 켜면 매개변수 변경이 모든 리버브 노드에 동시에 적용되고, 끄면 선택한 노드에만 적용됩니다. 런타임에만 적용되며 이후 변경 사항만 전파됩니다.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Reverb channel attenuation (-92 to 0 dB).
  - KO: 리버브 채널 감쇠 (-92 ~ 0 dB).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Reverb Channel Number and Selection.
  - KO: 리버브 채널 번호 및 선택.
  - [ ] OK    Fix: 

- **`commonAtten`**
  - EN: Common attenuation percentage (0-100%).
  - KO: 공통 감쇠 백분율 (0-100%).
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - KO: 좌표 표시 모드: 직교 좌표 (X/Y/Z), 원통 좌표 (반지름/방위각/높이), 또는 구면 좌표 (반지름/방위각/고도).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Reverb delay/latency compensation (-100 to +100 ms).
  - KO: 리버브 지연/레이턴시 보정 (-100 ~ +100 ms).
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Distance attenuation for reverb return (-6.0 to 0.0 dB/m).
  - KO: Reverb Return에 대한 Distance attenuation (-6.0 ~ 0.0 dB/m).
  - [ ] OK    Fix: 

- **`distanceAttenEnable`**
  - EN: Distance attenuation percentage (0-200%).
  - KO: Distance attenuation 백분율 (0-200%).
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle pre-EQ Band {band} on/off. When off the band is bypassed.
  - KO: 프리EQ 밴드 {band} 켜기/끄기.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this reverb.
  - KO: 이 리버브에 대한 EQ 처리를 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all pre-EQ bands to their default values.
  - KO: 길게 눌러 모든 프리EQ 밴드를 초기화합니다.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Pre-EQ Band {band} frequency (20 Hz - 20 kHz).
  - KO: 프리EQ 밴드 {band} 주파수 (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Pre-EQ Band {band} gain (-24 to +24 dB).
  - KO: 프리EQ 밴드 {band} 게인 (-24~+24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Pre-EQ Band {band} Q factor (0.1 - 20.0).
  - KO: 프리EQ 밴드 {band} Q 팩터 (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset pre-EQ Band {band} to its default values.
  - KO: 길게 눌러 프리EQ 밴드 {band}를 초기화합니다.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Pre-EQ Band {band} filter shape.
  - KO: 프리EQ 밴드 {band} 필터 형태.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Reverb Configuration to file (with file explorer window).
  - KO: 파일로 리버브 설정 내보내기 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: High frequency loss per meter (-6.0 to 0.0 dB/m).
  - KO: 미터당 고주파 손실 (-6.0 ~ 0.0 dB/m).
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Reverb Configuration from file (with file explorer window).
  - KO: 파일에서 리버브 설정 가져오기 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide All Reverb Channels on the Map.
  - KO: 맵에서 모든 Reverb Channels을 표시하거나 숨기기.
  - [ ] OK    Fix: 

- **`miniLatencyTooltip`**
  - EN: Allow or exclude this reverb feed from Minimal Latency processing.
  - KO: 이 리버브 피드를 Minimal Latency 처리에 포함하거나 제외합니다.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Toggle mute for this output channel's reverb return.
  - KO: 이 출력 채널의 리버브 리턴 음소거를 전환합니다.
  - [ ] OK    Fix: 

- **`muteMacros`**
  - EN: Quick mute operations for output channels.
  - KO: 출력 채널의 빠른 음소거 작업.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Reverb Channel Name (editable).
  - KO: 표시되는 리버브 채널 이름 (편집 가능).
  - [ ] OK    Fix: 

- **`orientation`**
  - EN: Reverb orientation angle (-179 to +180 degrees).
  - KO: 리버브 방향 각도 (-179 ~ +180도).
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Vertical orientation of reverb (-90 to +90 degrees).
  - KO: 리버브의 수직 방향 (-90 ~ +90도).
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Reverb virtual source {name} ({unit}).
  - KO: 리버브 가상 소스 {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Reverb virtual source {name} ({unit}).
  - KO: 리버브 가상 소스 {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Reverb virtual source {name} ({unit}).
  - KO: 리버브 가상 소스 {name} ({unit}).
  - [ ] OK    Fix: 

- **`postEqBandToggle`**
  - EN: Toggle post-EQ Band {band} on/off. When off the band is bypassed.
  - KO: 포스트EQ 밴드 {band} 켜기/끄기.
  - [ ] OK    Fix: 

- **`postEqEnable`**
  - EN: Enable or disable post-processing EQ.
  - KO: 후처리 EQ를 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`postEqFlatten`**
  - EN: Long press to reset all post-EQ bands to their default values.
  - KO: 길게 눌러 모든 포스트EQ 밴드를 초기화합니다.
  - [ ] OK    Fix: 

- **`postEqFreq`**
  - EN: Post-EQ Band {band} frequency (20 Hz - 20 kHz).
  - KO: 포스트 EQ 밴드 {band} 주파수 (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`postEqGain`**
  - EN: Post-EQ Band {band} gain (-24 to +24 dB).
  - KO: 포스트 EQ 밴드 {band} 게인 (-24 ~ +24 dB).
  - [ ] OK    Fix: 

- **`postEqQ`**
  - EN: Post-EQ Band {band} Q factor (0.1 - 20.0).
  - KO: 포스트 EQ 밴드 {band} Q 팩터 (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`postEqResetBand`**
  - EN: Long press to reset post-EQ Band {band} to its default values.
  - KO: 길게 눌러 포스트EQ 밴드 {band}를 초기화합니다.
  - [ ] OK    Fix: 

- **`postEqShape`**
  - EN: Post-EQ Band {band} filter shape.
  - KO: 포스트 EQ 밴드 {band} 필터 형태.
  - [ ] OK    Fix: 

- **`postExpAttack`**
  - EN: Post-expander attack time (0.1 - 50 ms).
  - KO: 포스트 익스팬더 어택 시간 (0.1 - 50 ms).
  - [ ] OK    Fix: 

- **`postExpBypass`**
  - EN: Bypass or enable the post-expander on reverb returns.
  - KO: 리버브 리턴의 포스트 익스팬더를 바이패스 또는 활성화.
  - [ ] OK    Fix: 

- **`postExpRatio`**
  - EN: Post-expander ratio (1:1 to 1:8).
  - KO: 포스트 익스팬더 비율 (1:1 ~ 1:8).
  - [ ] OK    Fix: 

- **`postExpRelease`**
  - EN: Post-expander release time (50 - 2000 ms).
  - KO: 포스트 익스팬더 릴리스 시간 (50 - 2000 ms).
  - [ ] OK    Fix: 

- **`postExpThreshold`**
  - EN: Post-expander threshold (-80 to -10 dB).
  - KO: 포스트 익스팬더 임계값 (-80 ~ -10 dB).
  - [ ] OK    Fix: 

- **`preCompAttack`**
  - EN: Pre-compressor attack time (0.1 - 100 ms).
  - KO: 프리컴프레서 어택 시간 (0.1 - 100 ms).
  - [ ] OK    Fix: 

- **`preCompBypass`**
  - EN: Bypass or enable the pre-compressor on reverb feeds.
  - KO: 리버브 센드의 프리컴프레서를 바이패스 또는 활성화.
  - [ ] OK    Fix: 

- **`preCompRatio`**
  - EN: Pre-compressor ratio (1:1 to 20:1).
  - KO: 프리컴프레서 비율 (1:1 ~ 20:1).
  - [ ] OK    Fix: 

- **`preCompRelease`**
  - EN: Pre-compressor release time (10 - 1000 ms).
  - KO: 프리컴프레서 릴리스 시간 (10 - 1000 ms).
  - [ ] OK    Fix: 

- **`preCompThreshold`**
  - EN: Pre-compressor threshold (-60 to 0 dB).
  - KO: 프리컴프레서 임계값 (-60 ~ 0 dB).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Reverb Configuration from backup file.
  - KO: 백업 파일에서 리버브 설정 다시 불러오기.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Reverb Configuration from file.
  - KO: 파일에서 리버브 설정 다시 불러오기.
  - [ ] OK    Fix: 

- **`returnOffset1`**
  - EN: Reverb return offset {name} ({unit}).
  - KO: 리버브 리턴 오프셋 {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset2`**
  - EN: Reverb return offset {name} ({unit}).
  - KO: 리버브 리턴 오프셋 {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset3`**
  - EN: Reverb return offset {name} ({unit}).
  - KO: 리버브 리턴 오프셋 {name} ({unit}).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Reverb Configuration to file (with backup).
  - KO: 리버브 설정을 파일에 저장 (백업 포함).
  - [ ] OK    Fix: 

## `reverbs.messages`

- **`backupLoaded`**
  - EN: Reverb configuration loaded from backup.
  - KO: 백업에서 리버브 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Reverb configuration exported.
  - KO: 리버브 설정을 내보냈습니다.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Reverb configuration imported.
  - KO: 리버브 설정을 가져왔습니다.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Reverb configuration loaded.
  - KO: 리버브 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Reverb configuration saved.
  - KO: 리버브 설정이 저장되었습니다.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - KO: 오류: {error}
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - KO: System Config에서 먼저 프로젝트 폴더를 선택하세요.
  - [ ] OK    Fix: 

## `sampler`

- **`exportFailed`**
  - EN: The sampler config could not be written to {path}.
  - KO: {path}에 Sampler 설정을 쓸 수 없습니다.
  - [ ] OK    Fix: 

- **`guide`**
  - EN: Select a cell on the grid to edit its properties.\nDouble-click to load a sample.\nUse Ctrl+Click to assign cells to the active set.
  - KO: 그리드의 셀을 선택하여 속성을 편집합니다.\n샘플을 로드하려면 두 번 클릭합니다.\nCtrl+클릭으로 셀을 활성 세트에 할당합니다.
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project's samples folder.
  - KO: {file}을(를) 프로젝트의 samples 폴더에 복사할 수 없습니다.
  - [ ] OK    Fix: 

- **`placeholder`**
  - EN: Sampler — coming soon
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabSetCueCreated`**
  - EN: QLab cue created: Input {channel} set "{name}"
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `sampler.grid`

- **`help`**
  - EN: Click = select\nShift = multi\nCtrl = set toggle\nDblClick = load
  - KO: 클릭=선택 | Shift=다중 | Ctrl=세트 전환 | 더블클릭=로드
  - [ ] OK    Fix: 

## `sampler.messages`

- **`previewNotHeard`**
  - EN: Nothing would be heard: start processing or the binaural renderer first.
  - KO: 아무 소리도 나지 않습니다. 먼저 프로세싱이나 바이노럴 렌더러를 시작하세요.
  - [ ] OK    Fix: 

## `sampler.tooltips`

- **`addSet`**
  - EN: Create a new set. If cells are selected they will be assigned to it.
  - KO: 새 세트 만들기. 셀이 선택되어 있으면 할당됩니다.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Cell attenuation in dB (0 = no attenuation, -60 = silent)
  - KO: 셀 감쇠 (dB, 0 = 감쇠 없음, -60 = 무음)
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Remove the sample from the selected cell (long press)
  - KO: 선택한 셀에서 샘플 제거 (길게 누르기)
  - [ ] OK    Fix: 

- **`copy`**
  - EN: Copy selected cell or active set to clipboard
  - KO: 선택한 셀 또는 활성 세트를 클립보드에 복사
  - [ ] OK    Fix: 

- **`deleteSet`**
  - EN: Delete the active set (long press)
  - KO: 활성 세트 삭제 (길게 누르기)
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export sampler configuration to file
  - KO: 샘플러 구성을 파일로 내보내기
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import sampler configuration from file
  - KO: 샘플러 구성을 파일에서 가져오기
  - [ ] OK    Fix: 

- **`inOut`**
  - EN: Set the In/Out time range in milliseconds. Drag between thumbs to shift both.
  - KO: 인/아웃 시간 범위를 밀리초로 설정. 썸 사이를 드래그하여 둘 다 이동.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load a sample file into the selected cell
  - KO: 선택한 셀에 샘플 파일 로드
  - [ ] OK    Fix: 

- **`offset`**
  - EN: Offset position in meters (X, Y, Z) relative to the set position
  - KO: 세트 위치에 대한 미터 단위의 위치 오프셋 (X, Y, Z)
  - [ ] OK    Fix: 

- **`paste`**
  - EN: Paste clipboard data to selected cell or active set
  - KO: 클립보드 데이터를 선택한 셀 또는 활성 세트에 붙여넣기
  - [ ] OK    Fix: 

- **`playMode`**
  - EN: Toggle between Sequential and Round-Robin playback
  - KO: 순차 및 라운드 로빈 재생 사이 전환
  - [ ] OK    Fix: 

- **`pressCurve`**
  - EN: Pressure response curve (0 = concave, 0.5 = linear, 1 = convex)
  - KO: 압력 응답 곡선 (0 = 오목, 0.5 = 선형, 1 = 볼록)
  - [ ] OK    Fix: 

- **`pressDir`**
  - EN: Toggle pressure direction: + = more pressure increases, - = decreases
  - KO: 압력 방향 전환: + = 더 큰 압력이 증가, - = 감소
  - [ ] OK    Fix: 

- **`pressHF`**
  - EN: Map finger pressure to high-frequency shelf attenuation
  - KO: 손가락 압력을 하이쉘프 감쇠에 매핑
  - [ ] OK    Fix: 

- **`pressHeight`**
  - EN: Map finger pressure to vertical position (Z)
  - KO: 손가락 압력을 수직 위치 (Z)에 매핑
  - [ ] OK    Fix: 

- **`pressLevel`**
  - EN: Map finger pressure to output level
  - KO: 손가락 압력을 출력 레벨에 매핑
  - [ ] OK    Fix: 

- **`pressXY`**
  - EN: Map finger pressure to XY position movement
  - KO: 손가락 압력을 XY 위치 이동에 매핑
  - [ ] OK    Fix: 

- **`pressXYScale`**
  - EN: Sensitivity: how far the source moves per pressure step
  - KO: 감도: 압력 단계당 소스가 이동하는 거리
  - [ ] OK    Fix: 

- **`preview`**
  - EN: Preview the loaded sample
  - KO: 로드된 샘플 미리듣기
  - [ ] OK    Fix: 

- **`renameSet`**
  - EN: Rename the active set
  - KO: 활성 세트 이름 바꾸기
  - [ ] OK    Fix: 

- **`setLevel`**
  - EN: Set output level in dB (0 = unity, -60 = silent)
  - KO: 출력 레벨을 dB로 설정 (0 = 단위, -60 = 무음)
  - [ ] OK    Fix: 

- **`setPos`**
  - EN: Set base position in meters (X, Y, Z)
  - KO: 기본 위치를 미터 단위로 설정 (X, Y, Z)
  - [ ] OK    Fix: 

## `setAllInputs`

- **`warning`**
  - EN: Changes will apply to ALL inputs
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshot`

- **`godotNothingInScope`**
  - EN: Go.dot export: no parameters in scope
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`godotWriting`**
  - EN: Writing {count} parameters to Go.dot as one cue...
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportDone`**
  - EN: QLab export complete: {count} cues created
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportFailed`**
  - EN: QLab export failed for {targets}: no reply. The cues may be there without their group.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportStarted`**
  - EN: Writing {count} cues to QLab...
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabMemoText`**
  - EN: Run either of the following cues to recall or update this snapshot
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabNoTarget`**
  - EN: No QLab target configured
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope`

- **`clearSelectionTooltip`**
  - EN: Clear the snapshot selection: this grid, as it is now, becomes the scope of the next snapshot you store.
  - KO: 스냅샷 선택을 해제합니다. 이 그리드가 현재 상태 그대로 다음에 저장할 스냅샷의 필터가 됩니다.
  - [ ] OK    Fix: 

- **`noEffectChannels`**
  - EN: This session has no effect channels.
  - KO: 이 세션에는 이펙트 채널이 없습니다.
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueBothTooltip`**
  - EN: Also create a QLab cue and a Go.dot cue to load this snapshot via OSC
  - KO: OSC로 이 스냅샷을 로드하는 QLab 큐와 Go.dot 큐도 생성
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueGoDotTooltip`**
  - EN: Also create a Go.dot cue to load this snapshot via OSC
  - KO: OSC로 이 스냅샷을 로드하는 Go.dot 큐도 생성
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueTooltip`**
  - EN: Also create a QLab cue to load this snapshot via OSC
  - KO: OSC로 이 스냅샷을 로드하는 QLab 큐도 생성
  - [ ] OK    Fix: 

- **`writeToBothTooltip`**
  - EN: Save the snapshot, then write its scope to QLab and, as one cue, to Go.dot
  - KO: 스냅샷을 저장한 뒤 스코프를 QLab에, 그리고 하나의 큐로 Go.dot에 쓰기
  - [ ] OK    Fix: 

- **`writeToGoDotTooltip`**
  - EN: Save the snapshot, then write its scope to Go.dot as one cue
  - KO: 스냅샷을 저장한 뒤 스코프를 하나의 큐로 Go.dot에 쓰기
  - [ ] OK    Fix: 

- **`writeToQLabTooltip`**
  - EN: Export scope to QLab instead of saving to file
  - KO: 파일 저장 대신 스코프를 QLab으로 내보내기
  - [ ] OK    Fix: 

## `snapshotScope.buttons`

- **`updateSnapshotScopeTooltip`**
  - EN: Write the edited scope into the selected snapshot without re-saving its values. For 'When Saving' snapshots, stored values outside the new scope are removed (backup created first).
  - KO: 값을 다시 저장하지 않고 편집한 범위를 선택한 스냅샷에 기록합니다. 'When Saving' 스냅샷의 경우 새 범위를 벗어난 저장된 값은 제거됩니다(먼저 백업이 생성됩니다).
  - [ ] OK    Fix: 

## `snapshotScope.midi`

- **`conflict`**
  - EN: Used by '{name}' (ch {ch}, note {note}) — pick another note to save.
  - KO: '{name}'에서 사용 중(채널 {ch}, 노트 {note}) — 저장하려면 다른 노트를 선택하세요.
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: A note-on above velocity 64 on this channel and note recalls this snapshot. Note-offs and softer notes are ignored. Choose the MIDI input in Audio Interface ▸ Device Settings.
  - KO: 이 채널과 노트에서 벨로시티가 64를 넘는 노트 온을 받으면 이 스냅샷을 호출합니다. 노트 오프와 그보다 약한 노트는 무시됩니다. MIDI 입력은 Audio Interface ▸ Device Settings에서 선택하세요.
  - [ ] OK    Fix: 

## `snapshotScope.templates`

- **`deleteTooltip`**
  - EN: Delete the selected template
  - KO: 선택한 템플릿 삭제
  - [ ] OK    Fix: 

- **`errorTitle`**
  - EN: Scope Template Error
  - KO: 범위 템플릿 오류
  - [ ] OK    Fix: 

- **`overwriteWarning`**
  - EN: A template with this name already exists — it will be overwritten.
  - KO: 이 이름의 템플릿이 이미 있습니다 — 덮어씁니다.
  - [ ] OK    Fix: 

- **`reloadTooltip`**
  - EN: Replace the grid with the selected template (apply mode is not changed)
  - KO: 그리드를 선택한 템플릿으로 교체 (적용 모드는 바뀌지 않음)
  - [ ] OK    Fix: 

- **`storeMessage`**
  - EN: Enter a name for this scope template:
  - KO: 이 범위 템플릿의 이름을 입력하세요:
  - [ ] OK    Fix: 

- **`storeTitle`**
  - EN: Store Scope Template
  - KO: 범위 템플릿 저장
  - [ ] OK    Fix: 

- **`storeTooltip`**
  - EN: Save the current grid as a new template
  - KO: 현재 그리드를 새 템플릿으로 저장
  - [ ] OK    Fix: 

- **`updateTooltip`**
  - EN: Overwrite the selected template with the current grid
  - KO: 선택한 템플릿을 현재 그리드로 덮어쓰기
  - [ ] OK    Fix: 

## `systemConfig.binauralSofa`

- **`noProject`**
  - EN: Open a project first to import SOFA files
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `systemConfig.channelList`

- **`deleteConfirm`**
  - EN: Remove
  - KO: 제거
  - [ ] OK    Fix: 

- **`deleteMessage`**
  - EN: Remove input channel {number}? Its settings are discarded. On a fresh session the remaining channels renumber to follow the display order; once the session is in use its number is retired as a gap and the others keep theirs, so the patch, snapshots, QLab cues and DAW plug-in mappings stay valid.
  - KO: 입력 채널 {number}을(를) 제거할까요? 설정은 삭제됩니다. 새 세션에서는 남은 채널의 번호가 표시 순서대로 다시 매겨집니다. 세션이 사용 중이 되면 그 번호는 공번으로 유지되고 나머지 채널은 번호를 그대로 유지하므로 패치, 스냅샷, QLab 큐, DAW 매핑이 유효합니다.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Input Channel
  - KO: 입력 채널 제거
  - [ ] OK    Fix: 

- **`dragHint`**
  - EN: Drag a channel to change the order.
  - KO: 채널을 드래그하여 순서를 변경합니다.
  - [ ] OK    Fix: 

- **`dragHintFresh`**
  - EN: Fresh session: this order becomes the channel numbering, and the patch is laid out to match it. Arrange stereo and mono channels now, before anything is saved or patched.
  - KO: 새 세션: 이 순서가 채널 번호가 되며 패치도 이에 맞춰 배치됩니다. 저장하거나 패치하기 전에 지금 스테레오와 모노 채널을 배치하세요.
  - [ ] OK    Fix: 

- **`dragHintInUse`**
  - EN: Session in use: numbers are permanent. Reordering changes only what you see — each channel keeps its hardware inputs, and snapshots, cues and remotes keep pointing at the same channel. The patch matrix will no longer read as a straight diagonal.
  - KO: 사용 중인 세션: 번호는 고정됩니다. 재정렬은 표시만 바꿉니다 — 각 채널은 하드웨어 입력을 유지하고, 스냅샷·큐·리모트는 같은 채널을 계속 가리킵니다. 패치 매트릭스는 더 이상 직선 대각선으로 보이지 않습니다.
  - [ ] OK    Fix: 

- **`fromFile`**
  - EN: From file...
  - KO: 파일에서...
  - [ ] OK    Fix: 

- **`fromFileHelp`**
  - EN: Adopt the channel numbers or order from a saved system or input config, without loading anything else.
  - KO: 저장된 시스템 또는 입력 설정에서 다른 것은 불러오지 않고 채널 번호나 순서만 가져옵니다.
  - [ ] OK    Fix: 

- **`fromFileTitle`**
  - EN: Take the channel list from a saved config
  - KO: 저장된 설정에서 채널 목록 가져오기
  - [ ] OK    Fix: 

- **`mono`**
  - EN: Mono
  - KO: 모노
  - [ ] OK    Fix: 

- **`status`**
  - EN: {mono} mono + {stereo} stereo
  - KO: 모노 {mono} + 스테레오 {stereo}
  - [ ] OK    Fix: 

- **`stereo`**
  - EN: Stereo
  - KO: 스테레오
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Input Channels
  - KO: 입력 채널 정렬
  - [ ] OK    Fix: 

## `systemConfig.dialogs`

- **`channelIdentity.alreadyMatches`**
  - EN: The channel list already matches {file}.
  - KO: 채널 목록이 이미 {file}과(와) 일치합니다.
  - [ ] OK    Fix: 

- **`channelIdentity.cancelled`**
  - EN: Load cancelled: channel list not reconciled.
  - KO: 불러오기 취소: 채널 목록이 조정되지 않았습니다.
  - [ ] OK    Fix: 

- **`channelIdentity.conflictOnly`**
  - EN: The lists conflict, so nothing can be adopted safely. Loading this file would do the following:
  - KO: 목록이 충돌하여 안전하게 가져올 수 있는 것이 없습니다. 이 파일을 불러오면 다음이 수행됩니다:
  - [ ] OK    Fix: 

- **`channelIdentity.fixFailed`**
  - EN: Could not reconcile the channel list: {error}
  - KO: 채널 목록을 조정할 수 없습니다: {error}
  - [ ] OK    Fix: 

- **`channelIdentity.fixed`**
  - EN: Channel list now matches {file}.
  - KO: 채널 목록이 이제 {file}과(와) 일치합니다.
  - [ ] OK    Fix: 

- **`channelIdentity.intro`**
  - EN: {file} describes a different channel list than this session.
  - KO: {file}은(는) 이 세션과 다른 채널 목록을 설명합니다.
  - [ ] OK    Fix: 

- **`channelIdentity.lineAdded`**
  - EN:   #{number} ({type}) is created with default settings
  - KO:   #{number} ({type})이(가) 기본 설정으로 생성됩니다
  - [ ] OK    Fix: 

- **`channelIdentity.lineAddedFromFile`**
  - EN:   #{number} ({type}) comes back with the settings of the file
  - KO:   #{number} ({type})이(가) 파일의 설정으로 돌아옵니다
  - [ ] OK    Fix: 

- **`channelIdentity.lineMore`**
  - EN:   ... and {n} more
  - KO:   ... 외 {n}개
  - [ ] OK    Fix: 

- **`channelIdentity.linePatch`**
  - EN:   {channel}: saved on hardware input(s) {file}, now on {live}
  - KO:   {channel}: 저장 시 입력 {file}, 현재 {live}
  - [ ] OK    Fix: 

- **`channelIdentity.lineRemoved`**
  - EN:   {channel} is removed with its settings
  - KO:   {channel}이(가) 설정과 함께 제거됩니다
  - [ ] OK    Fix: 

- **`channelIdentity.lineRetyped`**
  - EN:   {channel} becomes {newType} and keeps its current settings
  - KO:   {channel}이(가) {newType}이(가) 되며 현재 설정을 유지합니다
  - [ ] OK    Fix: 

- **`channelIdentity.lineRowsCross`**
  - EN:   hardware inputs stay with their row position, so every moved channel gets another channel's inputs
  - KO:   하드웨어 입력은 행 위치에 남으므로 옮겨진 채널마다 다른 채널의 입력을 받게 됩니다
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnyway`**
  - EN: Load anyway applies the file's list by channel NUMBER:
  - KO: 그래도 불러오기는 파일의 목록을 채널 번호 기준으로 적용합니다:
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnywayButton`**
  - EN: Load anyway
  - KO: 그래도 불러오기
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentity`**
  - EN: {file} was saved by an older version and carries only a channel count ({count}); this session has {liveCount}. The current channel list is kept and the file's hardware patch is applied by row position; {delta}.
  - KO: {file}은(는) 이전 버전으로 저장되어 채널 수({count})만 담고 있습니다. 이 세션은 {liveCount}개입니다. 현재 채널 목록은 유지되고 파일의 패치는 행 위치로 적용됩니다; {delta}.
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityAppend`**
  - EN: {n} mono channel(s) are appended
  - KO: 모노 채널 {n}개가 추가됩니다
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityKeep`**
  - EN: no channel is added or removed
  - KO: 채널이 추가되거나 제거되지 않습니다
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityRemove`**
  - EN: the {n} highest-numbered channel(s) are removed: {channels}
  - KO: 번호가 가장 큰 {n}개 채널이 제거됩니다: {channels}
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityShort`**
  - EN: {file} carries no channel list to adopt (saved by an older version).
  - KO: {file}에는 가져올 채널 목록이 없습니다(이전 버전).
  - [ ] OK    Fix: 

- **`channelIdentity.notAConfig`**
  - EN: {file} is not a system or input config file.
  - KO: {file}은(는) 시스템 또는 입력 설정 파일이 아닙니다.
  - [ ] OK    Fix: 

- **`channelIdentity.notUndoable`**
  - EN: None of this can be undone, and it clears the undo history of every tab.
  - KO: 이 작업은 되돌릴 수 없으며 모든 탭의 실행 취소 기록을 지웁니다.
  - [ ] OK    Fix: 

- **`channelIdentity.pairAdvice`**
  - EN: This happens when one of the two was stored on its own. Load anyway, check the channels, then store the complete config to bring the two back in step. Do not store before the show is loaded: that would replace it.
  - KO: 둘 중 하나만 따로 저장했을 때 생깁니다. “그래도 불러오기”을(를) 선택하고 채널을 확인한 다음 전체 설정을 저장하여 다시 맞추세요. 쇼를 불러오기 전에는 저장하지 마세요. 쇼가 바뀝니다.
  - [ ] OK    Fix: 

- **`channelIdentity.pairLine`**
  - EN:   {channel} becomes #{newNumber}
  - KO:   {channel} → #{newNumber}
  - [ ] OK    Fix: 

- **`channelIdentity.pairMismatch`**
  - EN: system.xml and inputs.xml in this project disagree about the channel list. system.xml decides the numbers, types and hardware patch; inputs.xml then decides settings, types and order:
  - KO: 이 프로젝트의 system.xml과 inputs.xml이 채널 목록에 대해 서로 다릅니다. system.xml이 번호·유형·패치를 결정하고 inputs.xml이 설정·유형·순서를 결정합니다:
  - [ ] OK    Fix: 

- **`channelIdentity.patchOnly`**
  - EN: Same channel list, but it was saved under a different patching:
  - KO: 채널 목록은 같지만 다른 패치로 저장되었습니다:
  - [ ] OK    Fix: 

- **`channelIdentity.proceed`**
  - EN: Proceed
  - KO: 계속
  - [ ] OK    Fix: 

- **`channelIdentity.rearrangeFirst`**
  - EN: Rearrange first
  - KO: 먼저 재정렬
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOffer`**
  - EN: The arrangement matches position by position — the same mono and stereo channels in the same places — but the channel numbers differ.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs, and is renumbered to the file's number for that position:
  - KO: 배치는 위치별로 일치하지만 — 같은 모노·스테레오 채널이 같은 자리에 — 채널 번호가 다릅니다.\n\n파일의 번호 가져오기: 각 채널은 위치·설정·하드웨어 입력을 유지하고 해당 위치의 파일 번호로 바뀝니다:
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOfferHw`**
  - EN: Matched by hardware input, these channels appear to be the same ones under different numbers.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs; only its number changes, so snapshots, cues and OSC that use the file's numbers reach the right channels:
  - KO: 하드웨어 입력 기준으로 보면 이 채널들은 다른 번호의 같은 채널로 보입니다.\n\n파일의 번호 가져오기: 각 채널은 위치·설정·하드웨어 입력을 유지하고 번호만 바뀝니다:
  - [ ] OK    Fix: 

- **`channelIdentity.reorderOffer`**
  - EN: The same channels are in a different order.\n\nRearrange first: the channels are moved to the file's order and keep their numbers, settings and hardware inputs.
  - KO: 같은 채널이 다른 순서로 있습니다.\n\n먼저 재정렬: 채널을 파일의 순서로 옮기고 번호·설정·하드웨어 입력은 유지합니다.
  - [ ] OK    Fix: 

- **`channelIdentity.stillDiffers`**
  - EN: The channel list still differs from {file} after reconciling; load cancelled.
  - KO: 조정 후에도 채널 목록이 {file}과(와) 다릅니다. 불러오기를 취소했습니다.
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbers`**
  - EN: Take the file's numbers
  - KO: 파일의 번호 가져오기
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbersHw`**
  - EN: Take the file's numbers (by hardware input)
  - KO: 파일의 번호 가져오기(하드웨어 입력 기준)
  - [ ] OK    Fix: 

- **`channelIdentity.title`**
  - EN: Channel list differs from the file
  - KO: 채널 목록이 파일과 다릅니다
  - [ ] OK    Fix: 

- **`copyShowFiles.copy`**
  - EN: Copy them
  - KO: 복사
  - [ ] OK    Fix: 

- **`copyShowFiles.leave`**
  - EN: Leave them
  - KO: 복사 안 함
  - [ ] OK    Fix: 

- **`copyShowFiles.message`**
  - EN: The show uses files that are kept in its project folder: impulse responses, samples, SOFA files and snapshots. The new folder has none of them.\n\n{count} files, {size}, in:\n{from}\n\nLeft behind, the convolution reverb goes silent as soon as the folder is changed, and samples and snapshots are not found.
  - KO: 이 쇼는 프로젝트 폴더에 있는 파일(임펄스 응답, 샘플, SOFA 파일, 스냅샷)을 사용합니다. 새 폴더에는 이 파일이 없습니다.\n\n파일 {count}개, {size}, 위치:\n{from}\n\n복사하지 않으면 폴더를 변경하는 즉시 컨볼루션 리버브가 무음이 되고, 샘플과 스냅샷을 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`copyShowFiles.title`**
  - EN: Copy the show's files too?
  - KO: 쇼의 파일도 복사할까요?
  - [ ] OK    Fix: 

- **`exportSystemConfig`**
  - EN: Export System Configuration
  - KO: 시스템 설정 내보내기
  - [ ] OK    Fix: 

- **`importSystemConfig`**
  - EN: Import System Configuration
  - KO: 시스템 설정 가져오기
  - [ ] OK    Fix: 

- **`reduce`**
  - EN: Reduce
  - KO: 줄이기
  - [ ] OK    Fix: 

- **`reduceEffectChannels.message`**
  - EN: Reducing from {current} to {new} effects channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - KO: Effects Channels를 {current}개에서 {new}개로 줄이면 채널 {channels}의 설정이 제거됩니다.\n\n이 작업은 되돌릴 수 없습니다.
  - [ ] OK    Fix: 

- **`reduceEffectChannels.title`**
  - EN: Reduce Effects Channels?
  - KO: Effects Channels를 줄이시겠습니까?
  - [ ] OK    Fix: 

- **`reduceInputChannels.messageList`**
  - EN: The last channel(s) of that type in the display order will be removed, with their settings:\n\n{rows}\n\nOnce the session is in use their numbers are retired and the remaining channels keep theirs, so the patch, snapshots and cues stay valid.\n\nThis cannot be undone, and it clears the undo history of every tab.
  - KO: 표시 순서에서 해당 유형의 마지막 채널이 설정과 함께 제거됩니다:\n\n{rows}\n\n세션 사용 후에는 해당 번호가 폐기되고 나머지 채널은 번호를 유지하므로 패치·스냅샷·큐는 유효합니다.\n\n이 작업은 되돌릴 수 없으며 모든 탭의 실행 취소 기록을 지웁니다.
  - [ ] OK    Fix: 

- **`reduceInputChannels.row`**
  - EN:   {channel}
  - KO:   {channel}
  - [ ] OK    Fix: 

- **`reduceInputChannels.title`**
  - EN: Reduce Input Channels?
  - KO: Input Channels을 줄이시겠습니까?
  - [ ] OK    Fix: 

- **`reduceOutputChannels.message`**
  - EN: Reducing from {current} to {new} output channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - KO: {current}에서 {new}개의 출력 채널로 줄이면 채널 {channels}의 설정이 제거됩니다.\n\n이 작업은 취소할 수 없습니다.
  - [ ] OK    Fix: 

- **`reduceOutputChannels.title`**
  - EN: Reduce Output Channels?
  - KO: Output Channels을 줄이시겠습니까?
  - [ ] OK    Fix: 

- **`reduceReverbChannels.message`**
  - EN: Reducing from {current} to {new} reverb channels will remove settings for channels {start} to {end}.\n\nThis cannot be undone.
  - KO: {current}에서 {new}개의 리버브 채널로 줄이면 채널 {start}부터 {end}까지의 설정이 제거됩니다.\n\n이 작업은 취소할 수 없습니다.
  - [ ] OK    Fix: 

- **`reduceReverbChannels.title`**
  - EN: Reduce Reverb Channels?
  - KO: Reverb Channels을 줄이시겠습니까?
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - KO: 프로젝트 폴더 선택
  - [ ] OK    Fix: 

- **`storeOverUnopened.message`**
  - EN: This folder holds a show that has not been opened since the app was started:\n{folder}\n\nStoring now replaces it with what is on the screen. To work on that show, cancel and use Reload Complete Configuration first.\n\nThe files that are replaced are kept in the folder's backups.
  - KO: 이 폴더에는 앱을 시작한 뒤 아직 열지 않은 쇼가 있습니다:\n{folder}\n\n지금 저장하면 화면의 내용으로 바뀝니다. 그 쇼에서 작업하려면 취소하고 먼저 “Reload Complete Configuration”을(를) 사용하세요.\n\n바뀐 파일은 폴더의 백업에 보관됩니다.
  - [ ] OK    Fix: 

- **`storeOverUnopened.replace`**
  - EN: Replace it
  - KO: 바꾸기
  - [ ] OK    Fix: 

- **`storeOverUnopened.title`**
  - EN: Replace the show in this folder?
  - KO: 이 폴더의 쇼를 바꿀까요?
  - [ ] OK    Fix: 

## `systemConfig.effectList`

- **`deleteMessage`**
  - EN: Remove effects channel {number} ({name})? Its chain, its settings and the sends into it and from it are discarded. The other channels keep theirs, and once the session is in use also their numbers.
  - KO: 이펙트 채널 {number}({name})을(를) 제거할까요? 체인, 설정, 들어오고 나가는 센드가 삭제됩니다. 다른 채널은 각자의 것을 유지하며, 세션이 사용 중이 되면 번호도 유지합니다.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Effects Channel
  - KO: 이펙트 채널 제거
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag effects channels to change their order; select several to move them together. Fresh session: the numbers follow this order. Sends and mutes always stay with their channel.
  - KO: 이펙트 채널을 드래그해 순서를 바꿉니다. 여러 개를 선택하면 함께 이동합니다. 새 세션: 번호는 이 순서를 따릅니다. 센드와 뮤트는 항상 해당 채널을 따라갑니다.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag effects channels to change their order; select several to move them together. Session in use: numbers are permanent, and a new channel gets the next free one wherever you put it. Each channel keeps its chain, its mutes and the sends into it and from it, and snapshots, cues and remotes keep pointing at it.
  - KO: 이펙트 채널을 드래그해 순서를 바꿉니다. 여러 개를 선택하면 함께 이동합니다. 사용 중인 세션: 번호는 고정되며, 새 채널은 어디에 두든 다음 빈 번호를 받습니다. 각 채널은 체인, 뮤트, 들어오고 나가는 센드를 유지하고, 스냅샷·큐·리모트는 같은 채널을 계속 가리킵니다.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} effects channels
  - KO: 이펙트 채널 {count}개
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Effects Channels
  - KO: 이펙트 채널 정렬
  - [ ] OK    Fix: 

## `systemConfig.help`

- **`algorithm`**
  - EN: Select the rendering algorithm from the menu.
  - KO: 메뉴에서 렌더링 알고리즘을 선택하세요.
  - [ ] OK    Fix: 

- **`audioPatch`**
  - EN: Opens the Audio Interface and Patching Window.
  - KO: 오디오 인터페이스 및 패치 창을 엽니다.
  - [ ] OK    Fix: 

- **`binauralAdvanced`**
  - EN: Open the listener geometry panel: lateral offset, ear height, head radius, listener angle, and manual head orientation (used when no tracker is active).
  - KO: Listener Geometry 패널 열기: 좌우 오프셋, 귀 높이, 머리 반지름, 청취자 각도, 수동 머리 방향(활성 트래커가 없을 때 사용).
  - [ ] OK    Fix: 

- **`binauralAdvancedClose`**
  - EN: Close the listener geometry panel.
  - KO: Listener Geometry 패널을 닫습니다.
  - [ ] OK    Fix: 

- **`binauralAngle`**
  - EN: Where the listener SITS on a circle around the stage origin (degrees, 0 = the audience side, straight in front of the stage). They always face the origin, so this does not turn the head — it walks the listener around the room, changing the distance to every source. To turn the head, use Head Yaw (or Orientation Y/P/R in the Listener Geometry panel). Yaw is measured from this seat, so changing Orbit also re-aims a head tracker’s zero.
  - KO: 바이노럴 청취자 시점의 수평 회전 (도, 0 = 무대 정면).
  - [ ] OK    Fix: 

- **`binauralAtten`**
  - EN: Overall level offset for binaural output (dB).
  - KO: 바이노럴 출력의 전체 레벨 오프셋 (dB).
  - [ ] OK    Fix: 

- **`binauralAttitude`**
  - EN: Live head attitude from the active tracker (yaw, pitch, roll in degrees). Shows 'no face tracked' while the webcam does not see you.
  - KO: 활성 트래커의 실시간 머리 자세 (yaw, pitch, roll, 단위: 도). 웹캠이 얼굴을 인식하지 못하면 'no face tracked'가 표시됩니다.
  - [ ] OK    Fix: 

- **`binauralDelay`**
  - EN: Additional delay for binaural output (milliseconds).
  - KO: 바이노럴 출력의 추가 지연 (밀리초).
  - [ ] OK    Fix: 

- **`binauralDistance`**
  - EN: Distance of binaural listener from stage origin (meters).
  - KO: 바이노럴 청취자의 무대 원점으로부터의 거리 (미터).
  - [ ] OK    Fix: 

- **`binauralEnable`**
  - EN: Enable or disable the binaural renderer processing.
  - KO: 바이노럴 렌더러 처리를 활성화 또는 비활성화.
  - [ ] OK    Fix: 

- **`binauralHeadRadius`**
  - EN: Head radius for the structural HRTF model (centimeters). Larger heads produce larger interaural time differences.
  - KO: 구조적 HRTF 모델의 머리 반지름 (센티미터). 머리가 클수록 양이 시간차가 커집니다.
  - [ ] OK    Fix: 

- **`binauralHeight`**
  - EN: Ear height of the binaural listener (meters). HRTF modes only.
  - KO: 바이노럴 청취자의 귀 높이 (미터). HRTF 모드 전용.
  - [ ] OK    Fix: 

- **`binauralListenerX`**
  - EN: Sideways offset of the binaural listener from the seat Orbit and Distance place them at (meters, positive = to the listener’s right). HRTF modes only.
  - KO: Orbit과 Listener Distance로 정해지는 좌석 위치에서 바이노럴 청취자의 좌우 오프셋 (미터, 양수 = 청취자의 오른쪽). HRTF 모드 전용.
  - [ ] OK    Fix: 

- **`binauralMode`**
  - EN: Binaural rendering algorithm: ORTF (legacy) virtual microphone pair, Structural HRTF (parametric head model), or SOFA file (measured HRTFs).
  - KO: 바이노럴 렌더링 알고리즘: ORTF(레거시) 가상 마이크 쌍, 구조적 HRTF(파라메트릭 머리 모델), 또는 SOFA 파일(실측 HRTF).
  - [ ] OK    Fix: 

- **`binauralOrientation`**
  - EN: Manual head orientation offsets from facing the origin: yaw, pitch, roll (degrees). These turn the head on the spot — unlike Orbit, which moves the seat. Ignored while a head tracker is active.
  - KO: 원점을 바라보는 방향에서 벗어난 수동 머리 방향 오프셋: yaw, pitch, roll (도). 좌석을 옮기는 Orbit과 달리 머리를 제자리에서 돌립니다. 헤드 트래커가 활성이면 무시됩니다.
  - [ ] OK    Fix: 

- **`binauralOutput`**
  - EN: Select output channel pair for binaural monitoring. Off disables binaural output.
  - KO: 바이노럴 모니터링용 출력 채널 쌍 선택. Off는 바이노럴 출력을 비활성화.
  - [ ] OK    Fix: 

- **`binauralSetZero`**
  - EN: Look at the stage center, then click to calibrate the head tracker's zero orientation. Webcam tracking takes a moment to start after selecting it.
  - KO: 무대 중앙을 바라본 상태에서 클릭하면 헤드 트래커의 영점 방향이 보정됩니다. 웹캠 트래킹은 선택 후 시작하는 데 잠시 걸립니다.
  - [ ] OK    Fix: 

- **`binauralSofa`**
  - EN: HRTF set for the SOFA render mode: the built-in SADIE II KU100 or a custom SOFA file stored in the project's sofa folder.
  - KO: SOFA 렌더 모드에서 사용할 HRTF 세트: 내장 SADIE II KU100 또는 프로젝트의 sofa 폴더에 저장된 사용자 SOFA 파일.
  - [ ] OK    Fix: 

- **`binauralTracker`**
  - EN: Head orientation source: manual (yaw/pitch/roll controls) or a connected head tracker. Tracker attitude bypasses parameter damping for immediate response.
  - KO: 머리 방향 소스: 수동(yaw/pitch/roll 컨트롤) 또는 연결된 헤드 트래커. 트래커의 자세는 파라미터 댐핑을 거치지 않아 즉시 반응합니다.
  - [ ] OK    Fix: 

- **`binauralYaw`**
  - EN: Turns the listener’s head on the spot, without moving the seat (degrees, 0 = facing the stage origin, positive = turning right). Mirrors the live tracked yaw and is locked while a head tracker is active. HRTF modes only.
  - KO: 좌석을 옮기지 않고 청취자의 머리를 제자리에서 돌립니다 (도, 0 = 무대 원점을 바라봄, 양수 = 오른쪽으로 돌림). 실시간 트래킹 yaw를 반영하며 헤드 트래커가 활성이면 잠깁니다. HRTF 모드 전용.
  - [ ] OK    Fix: 

- **`clearSolo`**
  - EN: Clear all input solo states.
  - KO: 모든 입력의 솔로 상태를 해제합니다.
  - [ ] OK    Fix: 

- **`colorScheme`**
  - EN: Select the color scheme: Default (dark gray), Black (pure black for OLED displays), or Light (daytime use).
  - KO: 색상 테마 선택: 기본 (짙은 회색), 검정 (OLED 디스플레이용) 또는 밝은 (주간 사용).
  - [ ] OK    Fix: 

- **`copySystemInfo`**
  - EN: Copy detailed system information to the clipboard for support requests.
  - KO: 지원 요청을 위해 자세한 시스템 정보를 클립보드로 복사합니다.
  - [ ] OK    Fix: 

- **`diagnosticsToggle`**
  - EN: Long-press to show or hide the diagnostic tools (export logs, open log folder, copy system info, report issue).
  - KO: 길게 누르면 진단 도구를 표시하거나 숨깁니다 (로그 내보내기, 로그 폴더 열기, 시스템 정보 복사, 문제 보고).
  - [ ] OK    Fix: 

- **`dialsAndButtons`**
  - EN: Select the hardware controller for dials and buttons: Stream Deck+.
  - KO: 다이얼 및 버튼용 하드웨어 컨트롤러 선택: Stream Deck+.
  - [ ] OK    Fix: 

- **`domeElevation`**
  - EN: Dome elevation angle: 180 = hemisphere, 360 = full sphere.
  - KO: 돔 고도각: 180 = 반구, 360 = 전구.
  - [ ] OK    Fix: 

- **`editChannels`**
  - EN: Arrange the input channels: drag to interleave mono and stereo channels in any order, or remove a specific channel. On a fresh session the numbers follow the display order; they become permanent once the session is in use — a project loaded, the Inputs or Map tab opened, the patch window opened, a snapshot stored, or external control connected. From then on a channel keeps its number wherever you drag it and a removed number is retired as a gap, so the patch, snapshots, QLab cues and DAW plug-in mappings never break. Locked when DSP is running.
  - KO: 입력 채널 정렬: 드래그로 모노와 스테레오를 자유롭게 섞거나 특정 채널을 제거합니다. 새 세션에서는 번호가 표시 순서를 따릅니다. 세션이 사용 중이 되면 번호가 영구 고정됩니다 — 프로젝트를 불러오거나, Inputs 또는 Map 탭을 열거나, 패치 창을 열거나, 스냅샷을 저장하거나, 외부 컨트롤이 연결될 때입니다. 그 이후에는 채널을 어디로 옮겨도 번호를 유지하고 제거된 번호는 공번으로 남으므로 패치, 스냅샷, QLab 큐, DAW 플러그인 매핑이 깨지지 않습니다. DSP 실행 중에는 잠깁니다.
  - [ ] OK    Fix: 

- **`editEffects`**
  - EN: Arrange the effects channels: drag to change their order, add one anywhere in the list, or remove a specific one. Sends and mutes stay with each channel. Locked when DSP is running.
  - KO: 이펙트 채널을 정렬합니다: 드래그해 순서를 바꾸거나, 목록의 원하는 위치에 추가하거나, 특정 채널을 제거합니다. 센드와 뮤트는 각 채널을 따라갑니다. DSP가 실행 중일 때는 잠깁니다.
  - [ ] OK    Fix: 

- **`editOutputs`**
  - EN: Arrange the outputs: drag to change their order, add one anywhere in the list, or remove a specific one. Mutes and the hardware patch stay with each speaker. Locked when DSP is running.
  - KO: 출력을 정렬합니다: 드래그해 순서를 바꾸거나, 목록의 원하는 위치에 추가하거나, 특정 출력을 제거합니다. 뮤트와 하드웨어 패치는 각 스피커를 따라갑니다. DSP가 실행 중일 때는 잠깁니다.
  - [ ] OK    Fix: 

- **`exportLogs`**
  - EN: Export diagnostic logs to a zip file for debugging or support.
  - KO: 디버깅 또는 지원을 위해 진단 로그를 zip 파일로 내보냅니다.
  - [ ] OK    Fix: 

- **`exportSystem`**
  - EN: Export System Configuration to file (with file explorer window).
  - KO: 시스템 설정을 파일로 내보내기 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`gpuPipelineDepth`**
  - EN: GPU pipeline depth in audio blocks. Adds depth x buffer/sample-rate of constant latency (pre-subtracted from WFS delays) and absorbs GPU stalls of the same length: deeper = immune to desktop/UI hiccups, shallower = lower latency. Applies live. Default 4.
  - KO: 오디오 블록 단위의 GPU 파이프라인 깊이. depth x 버퍼/샘플레이트만큼의 일정한 레이턴시를 추가하고(WFS 지연에서 미리 차감됨) 같은 길이의 GPU 지연을 흡수합니다. 깊을수록 데스크톱/UI 끊김에 강하고, 얕을수록 레이턴시가 낮아집니다. 실시간 적용. 기본값 4.
  - [ ] OK    Fix: 

- **`haasEffect`**
  - EN: Hass Effect to apply to the system. Will take into account the Latency Compensations (System, Input and Output).
  - KO: 시스템에 적용할 하스 효과. 지연 보상 (시스템, 입력 및 출력)을 고려합니다.
  - [ ] OK    Fix: 

- **`importSystem`**
  - EN: Import System Configuration from file (with file explorer window).
  - KO: 파일에서 시스템 설정 가져오기 (파일 탐색기 사용).
  - [ ] OK    Fix: 

- **`inputChannels`**
  - EN: Number of mono input channels. Raising the count appends channels after the last one; lowering it removes the highest-numbered mono channels. Locked when DSP is running.
  - KO: 모노 입력 채널 수. 늘리면 마지막 채널 뒤에 추가되고, 줄이면 번호가 가장 큰 모노 채널부터 제거됩니다. DSP 실행 중에는 잠깁니다.
  - [ ] OK    Fix: 

- **`language`**
  - EN: Select the user interface language. Changes take full effect after restarting the application.
  - KO: 사용자 인터페이스 언어를 선택하세요. 애플리케이션을 재시작하면 변경 사항이 완전히 적용됩니다.
  - [ ] OK    Fix: 

- **`levelMeter`**
  - EN: Opens the Level Meter Window.
  - KO: 레벨 미터 창을 엽니다.
  - [ ] OK    Fix: 

- **`lightpadSetup`**
  - EN: Display the connected Roli Lightpads and allow for splitting them in 4 smaller pads.
  - KO: 연결된 Roli Lightpad를 표시하고 4개의 작은 패드로 분할할 수 있습니다.
  - [ ] OK    Fix: 

- **`masterLevel`**
  - EN: Master Level (affects all outputs).
  - KO: Master Level (모든 출력에 영향).
  - [ ] OK    Fix: 

- **`openLogFolder`**
  - EN: Open the application's log folder in the system file explorer.
  - KO: 응용 프로그램의 로그 폴더를 시스템 파일 탐색기에서 엽니다.
  - [ ] OK    Fix: 

- **`originCenter`**
  - EN: Set origin to center of stage volume. Typical for Spherical Dome setups.
  - KO: 무대 부피의 중심에 원점 설정. 구형 돔 설정에 적합.
  - [ ] OK    Fix: 

- **`originCenterGround`**
  - EN: Set origin to center of stage at ground level. Typical for Surround or Cylindrical setups.
  - KO: 바닥 수준의 무대 중앙에 원점 설정. 서라운드 또는 실린더 설정에 적합.
  - [ ] OK    Fix: 

- **`originDepth`**
  - EN: Origin Y offset from stage center (0 = centered, negative = front/downstage).
  - KO: 무대 중심에서 원점 Y 오프셋 (0 = 중앙, 음수 = 앞/무대 앞).
  - [ ] OK    Fix: 

- **`originDismissInputs`**
  - EN: Long press to dismiss and keep current input positions.
  - KO: 길게 눌러 현재 입력 위치를 유지합니다.
  - [ ] OK    Fix: 

- **`originDismissOutputs`**
  - EN: Long press to dismiss and keep current output positions.
  - KO: 길게 눌러 현재 출력 위치를 유지합니다.
  - [ ] OK    Fix: 

- **`originDismissReverbs`**
  - EN: Long press to dismiss and keep current reverb positions.
  - KO: 길게 눌러 현재 리버브 위치를 유지합니다.
  - [ ] OK    Fix: 

- **`originFront`**
  - EN: Set origin to front center of stage. Typical for frontal stages.
  - KO: 무대 앞 중앙에 원점 설정. 정면 무대에 적합.
  - [ ] OK    Fix: 

- **`originHeight`**
  - EN: Origin Z offset from floor (0 = floor level, positive = above floor).
  - KO: 바닥에서 원점 Z 오프셋 (0 = 바닥 수준, 양수 = 바닥 위).
  - [ ] OK    Fix: 

- **`originShiftInputs`**
  - EN: Long press to shift all input positions by the origin change.
  - KO: 길게 눌러 원점 변경에 따라 모든 입력 위치를 이동합니다.
  - [ ] OK    Fix: 

- **`originShiftOutputs`**
  - EN: Long press to shift all output positions by the origin change.
  - KO: 길게 눌러 원점 변경에 따라 모든 출력 위치를 이동합니다.
  - [ ] OK    Fix: 

- **`originShiftReverbs`**
  - EN: Long press to shift all reverb positions by the origin change.
  - KO: 길게 눌러 원점 변경에 따라 모든 리버브 위치를 이동합니다.
  - [ ] OK    Fix: 

- **`originWidth`**
  - EN: Origin X offset from stage center (0 = centered, negative = left).
  - KO: 무대 중심에서 원점 X 오프셋 (0 = 중앙, 음수 = 왼쪽).
  - [ ] OK    Fix: 

- **`outputChannels`**
  - EN: Number of Output Channels.
  - KO: Output Channels 수.
  - [ ] OK    Fix: 

- **`positionControl`**
  - EN: Select the hardware controller for position control: Space Mouse, Joystick, or Game Pad. With a Space Mouse, holding Shift on a stereo input turns twist into the stereo axis and push/pull into the stereo width.
  - KO: 위치 제어용 하드웨어 컨트롤러 선택: Space Mouse, 조이스틱 또는 게임패드. Space Mouse에서는 스테레오 입력에서 Shift를 누르면 비틀기가 스테레오 축, 누르기/당기기가 스테레오 폭이 됩니다.
  - [ ] OK    Fix: 

- **`processing`**
  - EN: Lock all I/O parameters and start the DSP. Long press to stop the DSP.
  - KO: 모든 입출력 매개변수를 잠그고 DSP를 시작합니다. 길게 누르면 DSP가 중지됩니다.
  - [ ] OK    Fix: 

- **`quickLongPress`**
  - EN: Long press duration. Instead of confirmation windows this software uses long presses.
  - KO: 길게 누르기 시간. 확인 창 대신 이 소프트웨어는 길게 누르기를 사용합니다.
  - [ ] OK    Fix: 

- **`reloadComplete`**
  - EN: Reload Complete Configuration from files.
  - KO: 파일에서 전체 설정을 다시 불러오기.
  - [ ] OK    Fix: 

- **`reloadCompleteBackup`**
  - EN: Reload Complete Configuration from backup files.
  - KO: 백업 파일에서 전체 설정을 다시 불러오기.
  - [ ] OK    Fix: 

- **`reloadSystem`**
  - EN: Reload System Configuration from file.
  - KO: 파일에서 시스템 설정을 다시 불러오기.
  - [ ] OK    Fix: 

- **`reloadSystemBackup`**
  - EN: Reload System Configuration from backup file.
  - KO: 백업 파일에서 시스템 설정을 다시 불러오기.
  - [ ] OK    Fix: 

- **`remoteSetup`**
  - EN: Select the number of pads in the Remote's XY Pads tab.
  - KO: Remote의 XY Pads 탭에서 패드 수를 선택합니다.
  - [ ] OK    Fix: 

- **`reportIssue`**
  - EN: Open the WFS-DIY GitHub issues page in your default browser.
  - KO: WFS-DIY GitHub 이슈 페이지를 기본 브라우저에서 엽니다.
  - [ ] OK    Fix: 

- **`reverbChannels`**
  - EN: Number of Reverb Channels.
  - KO: Reverb Channels 수.
  - [ ] OK    Fix: 

- **`sampler`**
  - EN: Enable or disable the Sampler feature for input channels.
  - KO: 입력 채널의 Sampler 기능을 활성화 또는 비활성화. 컨트롤러 선택: Lightpad 또는 리모컨.
  - [ ] OK    Fix: 

- **`screenReader`**
  - EN: Enable or disable screen reader announcements. When enabled, parameter names and values are announced on hover, and help text is read after a few seconds.
  - KO: 화면 판독기 알림을 활성화하거나 비활성화합니다. 활성화하면 마우스를 올릴 때 매개변수 이름과 값이 알려지고, 몇 초 후 도움말 텍스트가 읽힙니다.
  - [ ] OK    Fix: 

- **`screenRendering`**
  - EN: Accelerated draws the windows on the graphics card. Compatible draws them on the CPU, so a video call that shares a single window (such as Zoom) shows them live, and opens menus inside the window. Compatible uses more CPU: go back to Accelerated for shows. Always Accelerated at launch.
  - KO: Accelerated는 그래픽 카드로 창을 그립니다. Compatible은 CPU로 그려서 창 하나만 공유하는 화상 통화(예: Zoom)에서도 실시간으로 보이게 하고, 메뉴를 창 안에서 엽니다. Compatible은 CPU를 더 사용하므로 공연에서는 Accelerated로 되돌리세요. 실행할 때마다 Accelerated로 시작합니다.
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select the Location of the Current Project Folder where to store files.
  - KO: 파일을 저장할 현재 프로젝트 폴더의 위치를 선택하세요.
  - [ ] OK    Fix: 

- **`showLocation`**
  - EN: Location of the current show.
  - KO: 현재 공연의 장소.
  - [ ] OK    Fix: 

- **`showName`**
  - EN: Name of the current show.
  - KO: 현재 공연의 이름.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - KO: 단일: 한 번에 하나의 입력. 다중: 여러 입력 동시에.
  - [ ] OK    Fix: 

- **`speedOfSound`**
  - EN: Speed of Sound (related to the temperature).
  - KO: Speed of Sound (온도와 관련).
  - [ ] OK    Fix: 

- **`stageDepth`**
  - EN: Depth of the stage in meters (Box shape only).
  - KO: 무대 깊이 (미터) (박스 형태만 해당).
  - [ ] OK    Fix: 

- **`stageDiameter`**
  - EN: Diameter of the stage in meters (Cylinder and Dome shapes).
  - KO: 무대 직경 (미터) (실린더 및 돔 형태).
  - [ ] OK    Fix: 

- **`stageDismiss`**
  - EN: Long press to dismiss and keep current input positions.
  - KO: 길게 눌러 현재 입력 위치를 유지합니다.
  - [ ] OK    Fix: 

- **`stageFit`**
  - EN: Long press to move outlier inputs back within the new stage bounds.
  - KO: 길게 눌러 범위를 벗어난 입력을 새 무대 경계 내로 이동합니다.
  - [ ] OK    Fix: 

- **`stageHeight`**
  - EN: Height of the stage in meters (Box and Cylinder shapes).
  - KO: 무대 높이 (미터) (박스 및 실린더 형태).
  - [ ] OK    Fix: 

- **`stageScale`**
  - EN: Long press to scale all input positions proportionally to the new stage dimensions.
  - KO: 길게 눌러 모든 입력 위치를 새 무대 크기에 비례하여 조정합니다.
  - [ ] OK    Fix: 

- **`stageShape`**
  - EN: Select the shape of the stage (Box, Cylinder, or Dome).
  - KO: 무대 형태를 선택하세요 (박스, 실린더 또는 돔).
  - [ ] OK    Fix: 

- **`stageWidth`**
  - EN: Width of the stage in meters (Box shape only).
  - KO: 무대 너비 (미터) (박스 형태만 해당).
  - [ ] OK    Fix: 

- **`stereoInputChannels`**
  - EN: Number of stereo pair inputs. Each keeps one channel number and claims two hardware inputs (L and R) in the patch. Raising the count appends after the last channel; lowering it removes the highest-numbered stereo channels. Locked when DSP is running.
  - KO: 스테레오 페어 입력 수. 각 페어는 채널 번호 하나를 유지하며 패치에서 하드웨어 입력 2개(L, R)를 사용합니다. 늘리면 마지막 채널 뒤에 추가되고, 줄이면 번호가 가장 큰 스테레오 채널부터 제거됩니다. DSP 실행 중에는 잠깁니다.
  - [ ] OK    Fix: 

- **`storeComplete`**
  - EN: Store Complete Configuration to files (with backup).
  - KO: 전체 설정을 파일에 저장 (백업 포함).
  - [ ] OK    Fix: 

- **`storeSystem`**
  - EN: Store System Configuration to file (with backup).
  - KO: 시스템 설정을 파일에 저장 (백업 포함).
  - [ ] OK    Fix: 

- **`systemLatency`**
  - EN: Total latency of the system (Mixing board & Computer) / Specific Input and Output Latency/Delay can be set in the respective Input and Output settings.
  - KO: 시스템 총 지연 (믹싱 보드 및 컴퓨터) / 특정 입력 및 출력 지연은 각 설정에서 설정할 수 있습니다.
  - [ ] OK    Fix: 

- **`temperature`**
  - EN: Temperature (gives the Speed of Sound).
  - KO: 온도 (Speed of Sound을 결정).
  - [ ] OK    Fix: 

- **`translationTier`**
  - EN: Choose how much of the interface is translated. 'Help & messages' keeps the controls in English and translates only the help text, messages and dialogs; 'Everything' translates the full interface including labels. Takes full effect after restarting.
  - KO: 인터페이스를 어느 정도까지 번역할지 선택합니다. 'Help & messages'는 컨트롤을 영어로 유지하고 도움말, 메시지, 대화 상자만 번역합니다. 'Everything'은 레이블을 포함한 전체 인터페이스를 번역합니다. 다시 시작하면 완전히 적용됩니다.
  - [ ] OK    Fix: 

## `systemConfig.messages`

- **`configLoaded`**
  - EN: Complete configuration loaded.
  - KO: 전체 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Configuration loaded from backup.
  - KO: 백업에서 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`configLoadedFromOlderBackup`**
  - EN: The newest backup cannot be read. Loaded the one of {time}.
  - KO: 가장 최근 백업을 읽을 수 없습니다. {time}의 백업을 로드했습니다.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Complete configuration saved.
  - KO: 전체 설정이 저장되었습니다.
  - [ ] OK    Fix: 

- **`copyingShowFiles`**
  - EN: Copying {count} files to the new folder. The show stays in the present one until they are there.
  - KO: 파일 {count}개를 새 폴더로 복사하는 중입니다. 복사가 끝날 때까지 쇼는 현재 폴더에 남아 있습니다.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - KO: 오류: {error}
  - [ ] OK    Fix: 

- **`languageChanged`**
  - EN: Language changed to: {language} (requires restart for full effect)
  - KO: 언어가 {language}(으)로 변경되었습니다 (완전히 적용하려면 재시작 필요)
  - [ ] OK    Fix: 

- **`logDirNotFound`**
  - EN: Log directory not found
  - KO: 로그 디렉터리를 찾을 수 없습니다
  - [ ] OK    Fix: 

- **`logsExportFailed`**
  - EN: Failed to export logs
  - KO: 로그 내보내기 실패
  - [ ] OK    Fix: 

- **`logsExported`**
  - EN: Logs exported to {path}
  - KO: 로그가 {path}에 내보내졌습니다
  - [ ] OK    Fix: 

- **`noBackupFilesFound`**
  - EN: No backup files found.
  - KO: 백업 파일을 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`noRoomForShowFiles`**
  - EN: There is not enough room for the show's files there. The project folder is not changed.
  - KO: 쇼의 파일을 저장할 공간이 부족합니다. 프로젝트 폴더는 변경되지 않았습니다.
  - [ ] OK    Fix: 

- **`partialLoad`**
  - EN: Partial load: {error}
  - KO: 부분 로드: {error}
  - [ ] OK    Fix: 

- **`partialLoadFromBackup`**
  - EN: Partial load from backup: {error}
  - KO: 백업에서 부분 로드: {error}
  - [ ] OK    Fix: 

- **`restartBody`**
  - EN: Please restart the application for the language change to take full effect.
  - KO: 언어 변경을 완전히 적용하려면 애플리케이션을 다시 시작해 주세요.
  - [ ] OK    Fix: 

- **`restartTitle`**
  - EN: Restart Required
  - KO: 재시작 필요
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder first.
  - KO: 먼저 프로젝트 폴더를 선택하세요.
  - [ ] OK    Fix: 

- **`selectLogExportFolder`**
  - EN: Select destination for log export
  - KO: 로그 내보내기 대상 폴더를 선택하세요
  - [ ] OK    Fix: 

- **`showFilesCopied`**
  - EN: {count} files copied, and the project folder is changed. Store Complete Configuration writes the show into it.
  - KO: 파일 {count}개를 복사하고 프로젝트 폴더를 변경했습니다. “Store Complete Configuration”(으)로 쇼를 그 폴더에 저장하세요.
  - [ ] OK    Fix: 

- **`showFilesNotCopied`**
  - EN: {count} files could not be copied, {file} among them. The project folder is not changed.
  - KO: {file}을(를) 포함해 파일 {count}개를 복사하지 못했습니다. 프로젝트 폴더는 변경되지 않았습니다.
  - [ ] OK    Fix: 

- **`sofaNotUsable`**
  - EN: The SOFA file cannot be used, the headphones go on with the set they had. {status}
  - KO: 이 SOFA 파일은 사용할 수 없습니다. 헤드폰은 기존 세트를 계속 사용합니다. {status}
  - [ ] OK    Fix: 

- **`sofaShortened`**
  - EN: SOFA file loaded, shortened. {status}
  - KO: SOFA 파일을 줄여서 불러왔습니다. {status}
  - [ ] OK    Fix: 

- **`systemConfigExported`**
  - EN: System configuration exported.
  - KO: 시스템 설정을 내보냈습니다.
  - [ ] OK    Fix: 

- **`systemConfigFileNotFound`**
  - EN: System configuration file not found.
  - KO: 시스템 설정 파일을 찾을 수 없습니다.
  - [ ] OK    Fix: 

- **`systemConfigImported`**
  - EN: System configuration imported.
  - KO: 시스템 설정을 가져왔습니다.
  - [ ] OK    Fix: 

- **`systemConfigLoaded`**
  - EN: System configuration loaded.
  - KO: 시스템 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`systemConfigLoadedFromBackup`**
  - EN: System configuration loaded from backup.
  - KO: 백업에서 시스템 설정이 로드되었습니다.
  - [ ] OK    Fix: 

- **`systemConfigSaved`**
  - EN: System configuration saved.
  - KO: 시스템 설정이 저장되었습니다.
  - [ ] OK    Fix: 

- **`systemConfigSavedWithoutList`**
  - EN: System configuration stored, without the channels added or deleted since the last store: Store Complete Configuration stores those.
  - KO: 시스템 설정을 저장했습니다. 마지막 저장 이후 추가하거나 삭제한 채널은 포함되지 않습니다. 해당 채널은 “Store Complete Configuration”(으)로 저장됩니다.
  - [ ] OK    Fix: 

- **`systemInfoCopied`**
  - EN: System info copied to clipboard
  - KO: 시스템 정보가 클립보드에 복사되었습니다
  - [ ] OK    Fix: 

- **`translationTierChanged`**
  - EN: Translation set to: {tier} (requires restart for full effect)
  - KO: 번역을 {tier}(으)로 설정했습니다 (완전히 적용하려면 다시 시작해야 합니다)
  - [ ] OK    Fix: 

## `systemConfig.outputList`

- **`deleteMessage`**
  - EN: Remove output {number} ({name})? Its settings and its mutes are discarded. The other outputs keep their mutes and their hardware outputs, and once the session is in use also their numbers.
  - KO: 출력 {number}({name})을(를) 제거할까요? 설정과 뮤트는 삭제됩니다. 다른 출력은 뮤트와 하드웨어 출력을 유지하며, 세션이 사용 중이 되면 번호도 유지합니다.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Output
  - KO: 출력 제거
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag outputs to change their order; select several to move them together. Fresh session: the numbers follow this order. Mutes and hardware outputs always stay with their speaker.
  - KO: 출력을 드래그해 순서를 바꿉니다. 여러 개를 선택하면 함께 이동합니다. 새 세션: 번호는 이 순서를 따릅니다. 뮤트와 하드웨어 출력은 항상 해당 스피커를 따라갑니다.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag outputs to change their order; select several to move them together. Session in use: numbers are permanent, and a new output gets the next free one wherever you put it. Each speaker keeps its mutes and its hardware output, and snapshots, cues and remotes keep pointing at it.
  - KO: 출력을 드래그해 순서를 바꿉니다. 여러 개를 선택하면 함께 이동합니다. 사용 중인 세션: 번호는 고정되며, 새 출력은 어디에 두든 다음 빈 번호를 받습니다. 각 스피커는 뮤트와 하드웨어 출력을 유지하고, 스냅샷·큐·리모트는 같은 스피커를 계속 가리킵니다.
  - [ ] OK    Fix: 

- **`hintOnOff`**
  - EN: The switch on a row turns that output off for the whole show, or back on. Off, it is silent and hidden, and keeps its number, its mutes and its array settings. On a selected row, the whole selection follows.
  - KO: 각 행의 스위치로 해당 출력을 공연 전체에 걸쳐 끄거나 다시 켭니다. 꺼진 출력은 소리가 나지 않고 숨겨지며, 번호와 뮤트, 어레이 설정은 그대로 유지됩니다. 선택된 행에서 누르면 선택 전체에 적용됩니다.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} outputs
  - KO: 출력 {count}개
  - [ ] OK    Fix: 

- **`statusOff`**
  - EN: {count} outputs, {off} switched off
  - KO: 출력 {count}개, {off}개 꺼짐
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Outputs
  - KO: 출력 정렬
  - [ ] OK    Fix: 

## `systemImport`

- **`hint`**
  - EN: Each group becomes an output array, and each row in it one output. Untick what you do not need, drag rows to another place or group, double-click a name to change it.
  - KO: 각 그룹은 출력 어레이가 되고 그 안의 각 행은 하나의 출력이 됩니다. 필요 없는 것은 선택을 해제하고, 행을 다른 위치나 그룹으로 끌고, 이름은 두 번 클릭하여 바꿉니다.
  - [ ] OK    Fix: 

- **`noFile`**
  - EN: No file is open.
  - KO: 열린 파일이 없습니다.
  - [ ] OK    Fix: 

- **`tiltHelp`**
  - EN: An output plays the sources behind it. Level suits arrays in front of a stage: with the tilt of a speaker that looks down, the front of the stage would be left out. As hung suits a dome, where the speakers look at one point from all around.
  - KO: 출력은 그 뒤에 있는 음원을 재생합니다. 무대 앞의 어레이에는 수평이 맞습니다. 아래를 향한 스피커의 기울기를 그대로 쓰면 무대 앞부분이 빠집니다. 스피커가 사방에서 한 점을 향하는 돔에는 설치 그대로가 맞습니다.
  - [ ] OK    Fix: 

- **`windowTitle`**
  - EN: Import a Speaker System
  - KO: 스피커 시스템 가져오기
  - [ ] OK    Fix: 

## `systemImport.problems`

- **`cannotRead`**
  - EN: {file} could not be read.
  - KO: {file}을(를) 읽을 수 없습니다.
  - [ ] OK    Fix: 

- **`damaged`**
  - EN: {file} is damaged or not complete.
  - KO: {file}이(가) 손상되었거나 완전하지 않습니다.
  - [ ] OK    Fix: 

- **`noSpeakers`**
  - EN: There are no speakers in {file}.
  - KO: {file}에 스피커가 없습니다.
  - [ ] OK    Fix: 

- **`notRecognised`**
  - EN: {file} is not a file of a system that can be imported. d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol) can.
  - KO: {file}은(는) 가져올 수 있는 시스템의 파일이 아닙니다. d&b ArrayCalc 프로젝트(.dbpr), L-Acoustics Soundvision 보고서(.pdf), Holophonix 프리셋(.hol)을 가져올 수 있습니다.
  - [ ] OK    Fix: 

- **`soundvision`**
  - EN: Soundvision projects are encrypted and cannot be read. Make a report of the project in Soundvision and open that PDF instead of {file}.
  - KO: Soundvision 프로젝트는 암호화되어 있어 읽을 수 없습니다. Soundvision에서 프로젝트 보고서를 만들고 {file} 대신 그 PDF를 여세요.
  - [ ] OK    Fix: 

## `systemImport.status`

- **`added`**
  - EN: {count} outputs will be added.
  - KO: 출력 {count}개가 추가됩니다.
  - [ ] OK    Fix: 

- **`formats`**
  - EN: Opens d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol).
  - KO: d&b ArrayCalc 프로젝트(.dbpr), L-Acoustics Soundvision 보고서(.pdf), Holophonix 프리셋(.hol)을 엽니다.
  - [ ] OK    Fix: 

- **`notFed`**
  - EN: {count} are unticked because the DS100 does not feed them.
  - KO: {count}개는 DS100이 신호를 보내지 않아 선택이 해제되어 있습니다.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: Nothing is ticked.
  - KO: 선택된 것이 없습니다.
  - [ ] OK    Fix: 

- **`range`**
  - EN: {count} speakers, for outputs {first} to {last}: name, array, position, orientation and pitch will be replaced.
  - KO: 스피커 {count}개, 출력 {first}~{last}: 이름, 어레이, 위치, 방향, 피치가 바뀝니다.
  - [ ] OK    Fix: 

- **`stopFirst`**
  - EN: {count} more outputs are needed: stop the processing first.
  - KO: 출력이 {count}개 더 필요합니다. 먼저 처리를 중지하세요.
  - [ ] OK    Fix: 

- **`tooFar`**
  - EN: {count} are more than {limit} m from the origin and will be held at that limit.
  - KO: {count}개는 원점에서 {limit} m보다 멀어 그 한계에 놓입니다.
  - [ ] OK    Fix: 

- **`tooMany`**
  - EN: There can be no more than {most} outputs.
  - KO: 출력은 {most}개를 넘을 수 없습니다.
  - [ ] OK    Fix: 

- **`written`**
  - EN: {count} outputs written. Undo on the Outputs tab takes them back.
  - KO: 출력 {count}개를 기록했습니다. Outputs 탭의 실행 취소로 되돌릴 수 있습니다.
  - [ ] OK    Fix: 

## `updateBanner`

- **`available`**
  - EN: WFS-DIY v{version} is available!
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.buttons`

- **`gettingStartedHelp`**
  - EN: Help cards guiding you through the first parameters to adjust when starting a new project
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.steps`

- **`audioDevice.description`**
  - EN: Select your audio driver and device, set the sample rate and buffer size. Check the patch routing and test your outputs. Close this window when done.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioDevice.title`**
  - EN: Configure the Audio Interface
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.description`**
  - EN: Click the button above or press Next to open the Audio Interface window.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.title`**
  - EN: Open the Audio Interface
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.description`**
  - EN: Use the array presets and geometry tools to calculate speaker positions for your arrays. Close this window when done.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.title`**
  - EN: Configure Output Positions
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.description`**
  - EN: Click an input on the map to select it, or lasso several to move them together. Drag to position your sources. Zoom with the mouse wheel or pinch gesture, pan with right-drag or two-finger drag. Add inputs, group them into clusters, and shape your sound field. You can also control positions with a keyboard, SpaceMouse, or other external controllers. Have fun!
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.title`**
  - EN: Start Creating!
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.description`**
  - EN: How many audio sources will you be spatializing? Set Mono Inputs for single sources such as voices and instruments, and Stereo Inputs for stereo feeds such as playback, keyboards or submixes. A stereo input keeps one channel number and takes two hardware inputs, L and R.\nBenefits: the pair moves, joins clusters and is recalled as one source, and it plays as two sources spread by its Width, so the stereo image stays wide across the array.\nLimits: the image between the two sides holds best near the middle of the audience; listeners off to one side mostly hear the nearer side. The whole mix moves together, Floor Reflections, Live Source Tamer, Gradient Maps and Sampler do not apply, and 8 pairs is the maximum. When a source must be placed precisely, use mono stems.\nCPU load: each stereo input is rendered as 6 sources (the total appears next to the stereo count), so estimate about the load of 6 mono inputs for each one.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.title`**
  - EN: Set Mono and Stereo Inputs
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.description`**
  - EN: The origin is the reference point for all coordinates. Use the preset buttons or enter custom values. 'Front' places it at the audience edge.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.title`**
  - EN: Set the Origin Point
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.description`**
  - EN: Set the number of output channels to match your speaker array.\nEach output corresponds to one physical speaker.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.title`**
  - EN: Set Output Channels
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.description`**
  - EN: Choose a folder to store your WFS project files. This will hold configurations, snapshots, IR files, and samples. Click the button to open the folder selector.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.title`**
  - EN: Select a Project Folder
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.description`**
  - EN: Reverb channels add room simulation. Set to 0 if you don't need reverb.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.title`**
  - EN: Set Reverb Channels
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.description`**
  - EN: Set the shape and dimensions of your performance space. Choose box, cylinder, or dome, then enter the size in meters.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.title`**
  - EN: Define the Stage
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.description`**
  - EN: You're all set! Long-press the Processing button to start the WFS engine. You can also start the Binaural Renderer for headphone monitoring.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.title`**
  - EN: Start the WFS Engine
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.description`**
  - EN: Click the Wizard of OutZ button or press Next to open the output array helper.
  - KO: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.title`**
  - EN: Position Your Outputs
  - KO: (missing — falls back to English)
  - [ ] OK    Fix:
