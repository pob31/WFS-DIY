# Proofreading checklist — Chinese (中文)

Locale: `zh`  |  Total keys: 1310  |  Source: `Resources/lang/en.json` vs `Resources/lang/zh.json`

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
  - ZH: 暂无 AI 修改。
  - [ ] OK    Fix: 

## `ai.server`

- **`copyUrlConfirm`**
  - EN: MCP URL copied to clipboard: {url}
  - ZH: MCP URL 已复制到剪贴板: {url}
  - [ ] OK    Fix: 

## `ai.toast`

- **`moreOlder`**
  - EN: …and {count} older
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.tooltips`

- **`aiToggle`**
  - EN: Master switch for the whole MCP integration. When OFF every AI tool call is refused; when ON, normal tier handling applies (the critical-actions toggle still controls destructive calls separately).
  - ZH: 整个 MCP 集成的主开关。OFF 时拒绝每个 AI 工具调用; ON 时应用正常的分级处理 (关键操作开关单独控制破坏性调用)。
  - [ ] OK    Fix: 

- **`gate`**
  - EN: Allow destructive AI actions (channel-count changes, port reconfigure, runDSP, etc.) AND skip the per-call confirm handshake for less-destructive tier-2 actions while open. Acts as a superset of the Tier 2 auto-confirm toggle. The red fill drains over 5 minutes, then auto-blocks again.
  - ZH: 允许破坏性 AI 操作 (通道数更改、端口重新配置、runDSP 等)，并在打开时跳过较少破坏性的二级操作的逐次确认握手。作为二级自动确认开关的超集。红色填充在 5 分钟内消失，然后自动重新阻止。
  - [ ] OK    Fix: 

- **`openHistory`**
  - EN: Open the AI History window: scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.
  - ZH: 打开 AI 历史窗口: 每个最近 AI 更改的可滚动时间线，每行支持撤销/重做和分步光标。
  - [ ] OK    Fix: 

- **`urlButton`**
  - EN: Click to copy the MCP server URL. Useful for Claude Code (claude mcp add wfs-diy <URL> -t http) or any MCP client that takes a URL. Claude Desktop instead uses the JSON config snippet — open the (?) help card.
  - ZH: 点击复制 MCP 服务器 URL。适用于 Claude Code (claude mcp add wfs-diy <URL> -t http) 或任何接受 URL 的 MCP 客户端。Claude Desktop 改为使用 JSON 配置片段 — 打开 (?) 帮助卡。
  - [ ] OK    Fix: 

## `ai.undo`

- **`errorPrefix`**
  - EN: AI {verb}: {message}
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.errors`

- **`fieldNotNumber`**
  - EN: A field outlined in red holds no number.
  - ZH: 红框标出的字段中没有数字。
  - [ ] OK    Fix: 

- **`noPositions`**
  - EN: No positions to apply. Check geometry parameters.
  - ZH: 没有可应用的位置。请检查几何参数。
  - [ ] OK    Fix: 

- **`notEnoughOutputs`**
  - EN: Not enough output channels! Need {count} starting from {start}
  - ZH: 输出通道不足! 从 {start} 开始需要 {count} 个
  - [ ] OK    Fix: 

- **`prefix`**
  - EN: Error: 
  - ZH: 错误: 
  - [ ] OK    Fix: 

- **`speakerCountZero`**
  - EN: Number of speakers must be greater than 0
  - ZH: 扬声器数量必须大于0
  - [ ] OK    Fix: 

## `arrayHelper.status`

- **`applied`**
  - EN: Applied {count} speakers to Array {array}. Ready for next array.
  - ZH: 已将 {count} 个扬声器应用到阵列 {array}。准备下一个阵列。
  - [ ] OK    Fix: 

- **`calculated`**
  - EN: Calculated {count} positions
  - ZH: 已计算 {count} 个位置
  - [ ] OK    Fix: 

- **`ready`**
  - EN: Ready
  - ZH: 就绪
  - [ ] OK    Fix: 

## `audioPatch.deviceLost`

- **`back`**
  - EN: {device} is back.
  - ZH: {device} 已恢复。
  - [ ] OK    Fix: 

- **`goOnWithoutInput`**
  - EN: Go on without input
  - ZH: 无输入继续
  - [ ] OK    Fix: 

- **`input`**
  - EN: The input {device} is gone, and {output} is silent until it is back.
  - ZH: 输入 {device} 已断开，在其恢复之前 {output} 保持静音。
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: {device} is gone, and no other output is open. The sound comes back with it.
  - ZH: {device} 已断开，且没有其他输出打开。它恢复后声音也会恢复。
  - [ ] OK    Fix: 

- **`playOn`**
  - EN: Play on here
  - ZH: 在此播放
  - [ ] OK    Fix: 

- **`playingOn`**
  - EN: {device} is gone. The show plays on {substitute} until it is back.
  - ZH: {device} 已断开。在其恢复之前，演出通过 {substitute} 播放。
  - [ ] OK    Fix: 

- **`silent`**
  - EN: {device} is gone. The output is silent until it is back; {substitute} took its place.
  - ZH: {device} 已断开。在其恢复之前输出保持静音；{substitute} 已代替它。
  - [ ] OK    Fix: 

- **`startWaits`**
  - EN: Processing is on, but no audio device is open. It starts when one opens.
  - ZH: 处理已开启，但没有打开的音频设备。打开设备后即开始。
  - [ ] OK    Fix: 

- **`withoutInput`**
  - EN: The input {device} is gone. The show plays on {output} without it until it is back.
  - ZH: 输入 {device} 已断开。在其恢复之前，演出在没有该输入的情况下通过 {output} 播放。
  - [ ] OK    Fix: 

## `audioPatch.deviceSettings`

- **`midiTooltip`**
  - EN: Snapshot recall only. This port is opened for input alone and is used for nothing else: WFS-DIY sends it no MIDI, and the only messages it acts on are note-ons that recall a snapshot (inputs and effects). Bind a channel and note to a snapshot in the Edit Scope window of the Inputs or Effects tab; a note-on above velocity 64 recalls it.
  - ZH: 仅用于快照调用。此端口只作为输入打开，不作其他任何用途：WFS-DIY 不会向其发送任何 MIDI，且只响应用于调用快照（输入和效果）的 Note On 消息。请在 Inputs 或 Effects 标签页的 Edit Scope 窗口中为快照绑定通道和音符；力度高于 64 的 Note On 即会调用该快照。
  - [ ] OK    Fix: 

## `audioPatch.dialogs`

- **`unpatchInputsMessage`**
  - EN: Are you sure you want to remove all input patches?
  - ZH: 确定要移除所有输入路由吗?
  - [ ] OK    Fix: 

- **`unpatchInputsTitle`**
  - EN: Unpatch All Inputs
  - ZH: 断开所有输入
  - [ ] OK    Fix: 

- **`unpatchOutputsMessage`**
  - EN: Are you sure you want to remove all output patches?
  - ZH: 确定要移除所有输出路由吗?
  - [ ] OK    Fix: 

- **`unpatchOutputsTitle`**
  - EN: Unpatch All Outputs
  - ZH: 断开所有输出
  - [ ] OK    Fix: 

## `audioPatch.messages`

- **`channelNotAvailable`**
  - EN: Channel {channel} is not open on the current audio device
  - ZH: 当前音频设备未打开通道 {channel}
  - [ ] OK    Fix: 

- **`chooseTestSignal`**
  - EN: Choose a Test Signal to Enable Testing
  - ZH: 选择测试信号以启用测试模式
  - [ ] OK    Fix: 

- **`stopProcessingFirst`**
  - EN: Stop WFS processing to open the Audio Interface window
  - ZH: 请先停止 WFS 处理再打开音频接口窗口
  - [ ] OK    Fix: 

## `clusters`

- **`qlabPresetCueCreated`**
  - EN: QLab cue created: Cluster {cluster} preset "{name}"
  - ZH: QLab提示已创建: 集群 {cluster} 预设 "{name}"
  - [ ] OK    Fix: 

## `clusters.help`

- **`attenuationSlider`**
  - EN: Adjust attenuation of all cluster inputs (dB).
  - ZH: 调整集群所有输入的衰减（dB）。
  - [ ] OK    Fix: 

- **`cuePreset`**
  - EN: Create a cue in QLab or Go.dot to recall the last selected LFO preset for the current cluster.
  - ZH: 在 QLab 或 Go.dot 中创建提示，以调用当前集群最后选择的 LFO 预设。
  - [ ] OK    Fix: 

- **`exportPresets`**
  - EN: Export all 16 LFO presets to an XML file.
  - ZH: 将全部 16 个 LFO 预设导出到 XML 文件。
  - [ ] OK    Fix: 

- **`importPresets`**
  - EN: Import LFO presets from an XML file.
  - ZH: 从 XML 文件导入 LFO 预设。
  - [ ] OK    Fix: 

- **`inputsVisibility`**
  - EN: Show or hide this cluster's inputs on the Map tab. Hide propagates to new members; removing an input restores its visibility.
  - ZH: 在地图选项卡中显示或隐藏此集群的输入。隐藏会应用于新成员；移除输入将恢复其可见性。
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Cluster (LFO).
  - ZH: 启用或禁用集群的周期性运动（LFO）。
  - [ ] OK    Fix: 

- **`lfoAmplitudeRotSlider`**
  - EN: Maximum Rotation Angle (-360 to 360 Degrees).
  - ZH: 最大旋转角度 (-360 至 360 度)。
  - [ ] OK    Fix: 

- **`lfoAmplitudeScaleSlider`**
  - EN: Maximum Scale Factor (0.1x to 10x, Logarithmic).
  - ZH: 最大缩放因子 (0.1× 至 10×，对数)。
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Cluster Reference Position.
  - ZH: 相对于集群参考位置的宽度运动幅度。
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Cluster Reference Position.
  - ZH: 相对于集群参考位置的深度运动幅度。
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Cluster Reference Position.
  - ZH: 相对于集群参考位置的高度运动幅度。
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Cluster Movement.
  - ZH: 集群运动的基础周期。
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Global Phase Offset of the Cluster Movement.
  - ZH: 集群运动的全局相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseRotDial`**
  - EN: Phase Offset of the Cluster Rotation.
  - ZH: 集群旋转的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseScaleDial`**
  - EN: Phase Offset of the Cluster Scaling.
  - ZH: 集群缩放的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Cluster Movement in Width.
  - ZH: 宽度方向上集群运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Cluster Movement in Depth.
  - ZH: 深度方向上集群运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Cluster Movement in Height.
  - ZH: 高度方向上集群运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoRateRotSlider`**
  - EN: Faster or Slower Rotation in Relation to Base Period.
  - ZH: 相对于基础周期的更快或更慢的旋转。
  - [ ] OK    Fix: 

- **`lfoRateScaleSlider`**
  - EN: Faster or Slower Scaling in Relation to Base Period.
  - ZH: 相对于基础周期的更快或更慢的缩放。
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - ZH: 宽度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - ZH: 深度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - ZH: 高度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoShapeRotSelector`**
  - EN: Rotation Behaviour of the Cluster.
  - ZH: 集群的旋转行为。
  - [ ] OK    Fix: 

- **`lfoShapeScaleSelector`**
  - EN: Scale Behaviour of the Cluster.
  - ZH: 集群的缩放行为。
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Cluster in Width.
  - ZH: 宽度方向上集群运动的行为。
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Cluster in Depth.
  - ZH: 深度方向上集群运动的行为。
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Cluster in Height.
  - ZH: 高度方向上集群运动的行为。
  - [ ] OK    Fix: 

- **`planeSelector`**
  - EN: Select the plane for rotation and scale operations (XY, XZ, YZ).
  - ZH: 选择用于旋转和缩放操作的平面（XY、XZ、YZ）。
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Move all cluster inputs in X/Y. Hold and drag to translate.
  - ZH: 在 X/Y 方向移动集群的所有输入。按住并拖动以平移。
  - [ ] OK    Fix: 

- **`presetTile`**
  - EN: Click: recall preset. Double-click: recall + start. Middle/right-click: store current LFO.
  - ZH: 点击：调用预设。双击：调用 + 启动。中键/右键点击：保存当前 LFO。
  - [ ] OK    Fix: 

- **`qlabPreset`**
  - EN: Create a QLab network cue to recall the last selected LFO preset for the current cluster.
  - ZH: 创建 QLab 网络提示，以调用当前集群最后选择的 LFO 预设。
  - [ ] OK    Fix: 

- **`referenceMode`**
  - EN: Select the reference point for cluster transforms: First Input, Barycenter, or Shared Position (all members coincide; scale and rotation apply to per-input offsets).
  - ZH: 选择集群变换的参考点：First Input、重心或Shared Position（所有成员重合；缩放和旋转应用于各输入的偏移量）。
  - [ ] OK    Fix: 

- **`rotationDial`**
  - EN: Rotate all cluster inputs around the reference point in the selected plane.
  - ZH: 在选定平面内围绕参考点旋转集群的所有输入。
  - [ ] OK    Fix: 

- **`scaleJoystick`**
  - EN: Scale cluster inputs relative to the reference point in the selected plane.
  - ZH: 在选定平面内相对于参考点缩放集群输入。
  - [ ] OK    Fix: 

- **`stopAllLFO`**
  - EN: Stop LFO on all 10 clusters.
  - ZH: 停止全部 10 个集群上的 LFO。
  - [ ] OK    Fix: 

- **`zSlider`**
  - EN: Move all cluster inputs along the Z axis (height).
  - ZH: 沿 Z 轴（高度）移动集群的所有输入。
  - [ ] OK    Fix: 

## `clusters.presets`

- **`exported`**
  - EN: LFO presets exported.
  - ZH: LFO 预设已导出。
  - [ ] OK    Fix: 

- **`imported`**
  - EN: LFO presets imported.
  - ZH: LFO 预设已导入。
  - [ ] OK    Fix: 

- **`recalled`**
  - EN: LFO preset recalled from tile {n}.
  - ZH: 已从方格 {n} 调用 LFO 预设。
  - [ ] OK    Fix: 

- **`stored`**
  - EN: LFO preset stored in tile {n}.
  - ZH: LFO 预设已保存到方格 {n}。
  - [ ] OK    Fix: 

## `clusters.status`

- **`noInputs`**
  - EN: No inputs assigned
  - ZH: 未分配输入
  - [ ] OK    Fix: 

- **`trackedMarker`**
  - EN: [T]
  - ZH: [T]
  - [ ] OK    Fix: 

- **`tracking`**
  - EN: Tracking: Input {num} (overrides reference)
  - ZH: 追踪: 输入 {num} (覆盖参考)
  - [ ] OK    Fix: 

## `common`

- **`add`**
  - EN: Add
  - ZH: 添加
  - [ ] OK    Fix: 

- **`all`**
  - EN: All
  - ZH: 全部
  - [ ] OK    Fix: 

- **`apply`**
  - EN: Apply
  - ZH: 应用
  - [ ] OK    Fix: 

- **`cancel`**
  - EN: Cancel
  - ZH: 取消
  - [ ] OK    Fix: 

- **`channelDescription`**
  - EN: #{number} "{name}" ({type})
  - ZH: #{number}“{name}”({type})
  - [ ] OK    Fix: 

- **`channelDescriptionUnnamed`**
  - EN: #{number} ({type})
  - ZH: #{number}（{type}）
  - [ ] OK    Fix: 

- **`close`**
  - EN: Close
  - ZH: 关闭
  - [ ] OK    Fix: 

- **`delete`**
  - EN: Delete
  - ZH: 删除
  - [ ] OK    Fix: 

- **`disable`**
  - EN: Disable
  - ZH: 禁用
  - [ ] OK    Fix: 

- **`edit`**
  - EN: Edit
  - ZH: 编辑
  - [ ] OK    Fix: 

- **`enable`**
  - EN: Enable
  - ZH: 启用
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export
  - ZH: 导出
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import
  - ZH: 导入
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project folder.
  - ZH: 无法将 {file} 复制到项目文件夹。
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load
  - ZH: 加载
  - [ ] OK    Fix: 

- **`no`**
  - EN: No
  - ZH: 否
  - [ ] OK    Fix: 

- **`none`**
  - EN: None
  - ZH: 无
  - [ ] OK    Fix: 

- **`off`**
  - EN: OFF
  - ZH: 关
  - [ ] OK    Fix: 

- **`ok`**
  - EN: OK
  - ZH: 确定
  - [ ] OK    Fix: 

- **`on`**
  - EN: ON
  - ZH: 开
  - [ ] OK    Fix: 

- **`reload`**
  - EN: Reload
  - ZH: 重新加载
  - [ ] OK    Fix: 

- **`remove`**
  - EN: Remove
  - ZH: 移除
  - [ ] OK    Fix: 

- **`replaceFile`**
  - EN: There is already a file named {file} in this folder. Replace it?
  - ZH: 此文件夹中已有名为 {file} 的文件。要替换它吗？
  - [ ] OK    Fix: 

- **`reset`**
  - EN: Reset
  - ZH: 重置
  - [ ] OK    Fix: 

- **`save`**
  - EN: Save
  - ZH: 保存
  - [ ] OK    Fix: 

- **`select`**
  - EN: Select
  - ZH: 选择
  - [ ] OK    Fix: 

- **`store`**
  - EN: Store
  - ZH: 存储
  - [ ] OK    Fix: 

- **`yes`**
  - EN: Yes
  - ZH: 是
  - [ ] OK    Fix: 

## `effects`

- **`noChannels`**
  - EN: No effects channels. Set the count in System Config, or import an effects configuration.
  - ZH: 没有效果通道。请在 System Config 中设置数量，或导入效果配置。
  - [ ] OK    Fix: 

## `effects.chain`

- **`linked`**
  - EN: Linked, {group} ({mode}): the chain order, the bypasses and every module parameter are shared with {count} other channel(s). Ctrl-drag to edit this channel alone.
  - ZH: 已链接，{group}（{mode}）：效果链顺序、旁通和所有模块参数与另外 {count} 个通道共享。按住 Ctrl 拖动可仅编辑本通道。
  - [ ] OK    Fix: 

- **`linkedAlone`**
  - EN: Linked, {group} ({mode}): no other channel is in this group yet.
  - ZH: 已链接，{group}（{mode}）：该组中暂时没有其他通道。
  - [ ] OK    Fix: 

- **`linkedOff`**
  - EN: {group}, link mode OFF: this channel neither sends nor receives chain edits.
  - ZH: {group}，链接模式关：本通道既不发送也不接收效果链编辑。
  - [ ] OK    Fix: 

- **`presetApplied`**
  - EN: Reverb preset "{name}" applied to this chain.
  - ZH: 混响预设“{name}”已应用于此效果链。
  - [ ] OK    Fix: 

- **`reorderHint`**
  - EN: Drag a module to reorder the chain. Click a module to edit it.
  - ZH: 拖动模块可调整效果链顺序。点击模块进行编辑。
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Unlinked: this chain is this channel's alone.
  - ZH: 未链接：此效果链仅属于本通道。
  - [ ] OK    Fix: 

## `effects.dialogs`

- **`exportTitle`**
  - EN: Export Effects Configuration
  - ZH: 导出效果配置
  - [ ] OK    Fix: 

- **`importTitle`**
  - EN: Import Effects Configuration
  - ZH: 导入效果配置
  - [ ] OK    Fix: 

## `effects.help`

- **`chainBypass`**
  - EN: Bypass the whole chain: the feed passes straight to the return with the chain's latency held, so switching back is click-free.
  - ZH: 旁通整条效果链：馈送直接进入返回，同时保持效果链的延迟，因此切换回来时没有爆音。
  - [ ] OK    Fix: 

- **`chainLatency`**
  - EN: The chain's current latency, from the modules that are on (oversampling, lookahead, delay lines). Applied at the next block.
  - ZH: 效果链当前的延迟，来自已开启的模块（过采样、前瞻、延迟线）。在下一个块生效。
  - [ ] OK    Fix: 

- **`chainTile`**
  - EN: Click to edit this module; drag left or right to move it in the chain. The dot shows whether the module is ON, the bar its output level (gain reduction for Dynamics).
  - ZH: 点击以编辑此模块；向左或向右拖动可在效果链中移动它。圆点显示模块是否开启（ON），条形显示其输出电平（动态处理器显示增益衰减）。
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Select the effects channel to edit.
  - ZH: 选择要编辑的效果通道。
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Long-press to flush this effect chain; hold Ctrl to clear every effect.
  - ZH: 长按以清空此效果链；按住 Ctrl 可清空所有效果。
  - [ ] OK    Fix: 

- **`crushBits`**
  - EN: Word length of the quantiser (1 - 24 bits).
  - ZH: 量化器的字长（1 - 24 位）。
  - [ ] OK    Fix: 

- **`crushBypass`**
  - EN: Bypass the bitcrusher / downsampler module.
  - ZH: 旁通比特粉碎/降采样模块。
  - [ ] OK    Fix: 

- **`crushDither`**
  - EN: Dither level before the quantiser (-96 = off).
  - ZH: 量化器之前的抖动电平（-96 = 关）。
  - [ ] OK    Fix: 

- **`crushFilter`**
  - EN: Alias freely, or low-pass before the hold.
  - ZH: 任由混叠，或在保持之前进行低通滤波。
  - [ ] OK    Fix: 

- **`crushMix`**
  - EN: Dry/wet mix of the bitcrusher (wet %).
  - ZH: 比特粉碎的干/湿混合（湿声 %）。
  - [ ] OK    Fix: 

- **`crushRate`**
  - EN: Sample-and-hold rate of the downsampler.
  - ZH: 降采样器的采样保持速率。
  - [ ] OK    Fix: 

- **`cycle`**
  - EN: This effect is part of a feedback loop in the sends grid.
  - ZH: 此效果属于发送网格中的一个反馈环路。
  - [ ] OK    Fix: 

- **`delayBypass`**
  - EN: Bypass the multitap delay module.
  - ZH: 旁通多抽头延迟模块。
  - [ ] OK    Fix: 

- **`delayDiffusion`**
  - EN: Smear the tap sum with two allpasses (0 - 1).
  - ZH: 用两个全通滤波器涂抹抽头之和（0 - 1）。
  - [ ] OK    Fix: 

- **`delayFbHiShelfFreq`**
  - EN: Corner frequency of the high shelf inside the feedback loop.
  - ZH: 反馈环路内高频搁架的转折频率。
  - [ ] OK    Fix: 

- **`delayFbHiShelfGain`**
  - EN: Gain of the high shelf inside the feedback loop.
  - ZH: 反馈环路内高频搁架的增益。
  - [ ] OK    Fix: 

- **`delayFbLoShelfFreq`**
  - EN: Corner frequency of the low shelf inside the feedback loop.
  - ZH: 反馈环路内低频搁架的转折频率。
  - [ ] OK    Fix: 

- **`delayFbLoShelfGain`**
  - EN: Gain of the low shelf inside the feedback loop.
  - ZH: 反馈环路内低频搁架的增益。
  - [ ] OK    Fix: 

- **`delayFeedback`**
  - EN: Feedback amount of the delay line (0 - 95 %).
  - ZH: 延迟线的反馈量（0 - 95 %）。
  - [ ] OK    Fix: 

- **`delayFeedbackTap`**
  - EN: Tap that feeds the feedback loop.
  - ZH: 为反馈环路供给信号的抽头。
  - [ ] OK    Fix: 

- **`delayGlide`**
  - EN: Glide time when a delay time changes.
  - ZH: 延迟时间改变时的滑移时间。
  - [ ] OK    Fix: 

- **`delayInLoCut`**
  - EN: High-pass the signal entering the delay line.
  - ZH: 对进入延迟线的信号进行高通滤波。
  - [ ] OK    Fix: 

- **`delayMix`**
  - EN: Dry/wet mix of the multitap delay (wet %).
  - ZH: 多抽头延迟的干/湿混合（湿声 %）。
  - [ ] OK    Fix: 

- **`delayModDepth`**
  - EN: Depth of the delay-time modulation, as a percentage of the time.
  - ZH: 延迟时间调制的深度，以时间的百分比表示。
  - [ ] OK    Fix: 

- **`delayModRate`**
  - EN: Rate of the delay-time modulation LFO.
  - ZH: 延迟时间调制 LFO 的速率。
  - [ ] OK    Fix: 

- **`delayPattern`**
  - EN: Tap spacing pattern (Pattern mode only).
  - ZH: 抽头间隔图案（仅限图案模式）。
  - [ ] OK    Fix: 

- **`delayTapLevel`**
  - EN: Level of Tap <Tap ID>.
  - ZH: 抽头 <Tap ID> 的电平。
  - [ ] OK    Fix: 

- **`delayTapMode`**
  - EN: Take tap times from the pattern or from the taps.
  - ZH: 抽头时间取自图案，或取自各抽头本身。
  - [ ] OK    Fix: 

- **`delayTapTime`**
  - EN: Delay time of Tap <Tap ID> (Manual mode).
  - ZH: 抽头 <Tap ID> 的延迟时间（手动模式）。
  - [ ] OK    Fix: 

- **`delayTaps`**
  - EN: Number of live taps (1 - 8).
  - ZH: 启用的抽头数量（1 - 8）。
  - [ ] OK    Fix: 

- **`delayTime`**
  - EN: Base delay time of the multitap delay.
  - ZH: 多抽头延迟的基础延迟时间。
  - [ ] OK    Fix: 

- **`distBias`**
  - EN: Asymmetry of the shaper, for even-harmonic (tube-like) colour.
  - ZH: 整形器的不对称度，用于产生偶次谐波（类似电子管）的音色。
  - [ ] OK    Fix: 

- **`distBypass`**
  - EN: Bypass the distortion module.
  - ZH: 旁通失真模块。
  - [ ] OK    Fix: 

- **`distDrive`**
  - EN: Input gain into the shapers (0 - 40 dB).
  - ZH: 进入整形器的输入增益（0 - 40 dB）。
  - [ ] OK    Fix: 

- **`distMix`**
  - EN: Dry/wet mix of the distortion module (wet %).
  - ZH: 失真模块的干/湿混合（湿声 %）。
  - [ ] OK    Fix: 

- **`distOutput`**
  - EN: Distortion output level (-24 to +12 dB).
  - ZH: 失真输出电平（-24 至 +12 dB）。
  - [ ] OK    Fix: 

- **`distOversample`**
  - EN: Oversampling factor for the distortion shaper.
  - ZH: 失真整形器的过采样倍数。
  - [ ] OK    Fix: 

- **`distPostHiShelfFreq`**
  - EN: Corner frequency of the high shelf after the distortion shaper.
  - ZH: 失真整形器之后的高频搁架转折频率。
  - [ ] OK    Fix: 

- **`distPostHiShelfGain`**
  - EN: Gain of the high shelf after the distortion shaper.
  - ZH: 失真整形器之后的高频搁架增益。
  - [ ] OK    Fix: 

- **`distPostLoShelfFreq`**
  - EN: Corner frequency of the low shelf after the distortion shaper.
  - ZH: 失真整形器之后的低频搁架转折频率。
  - [ ] OK    Fix: 

- **`distPostLoShelfGain`**
  - EN: Gain of the low shelf after the distortion shaper.
  - ZH: 失真整形器之后的低频搁架增益。
  - [ ] OK    Fix: 

- **`distPreHiShelfFreq`**
  - EN: Corner frequency of the high shelf before the distortion shaper.
  - ZH: 失真整形器之前的高频搁架转折频率。
  - [ ] OK    Fix: 

- **`distPreHiShelfGain`**
  - EN: Gain of the high shelf before the distortion shaper.
  - ZH: 失真整形器之前的高频搁架增益。
  - [ ] OK    Fix: 

- **`distPreLoShelfFreq`**
  - EN: Corner frequency of the low shelf before the distortion shaper.
  - ZH: 失真整形器之前的低频搁架转折频率。
  - [ ] OK    Fix: 

- **`distPreLoShelfGain`**
  - EN: Gain of the low shelf before the distortion shaper.
  - ZH: 失真整形器之前的低频搁架增益。
  - [ ] OK    Fix: 

- **`distShape`**
  - EN: Blend from hard clipping (0) to tanh saturation (1).
  - ZH: 从硬削波（0） 到 tanh 饱和（1） 的混合。
  - [ ] OK    Fix: 

- **`dynAutoMakeup`**
  - EN: Derive the makeup gain from the compressor threshold and ratio.
  - ZH: 根据压缩器阈值和比率自动推算补偿增益。
  - [ ] OK    Fix: 

- **`dynBypass`**
  - EN: Bypass this dynamics instance.
  - ZH: 旁通此动态处理实例。
  - [ ] OK    Fix: 

- **`dynCompAttack`**
  - EN: Compressor attack time (0.05 - 200 ms).
  - ZH: 压缩器启动时间（0.05 - 200 ms）。
  - [ ] OK    Fix: 

- **`dynCompDetectorDelay`**
  - EN: Let a transient through before the compressor grabs (transient pass, no latency).
  - ZH: 让瞬态在压缩器起作用之前通过（瞬态通过，无延迟）。
  - [ ] OK    Fix: 

- **`dynCompKnee`**
  - EN: Soft-knee width of the compressor (0 = hard knee).
  - ZH: 压缩器的软拐点宽度（0 = 硬拐点）。
  - [ ] OK    Fix: 

- **`dynCompOn`**
  - EN: Enable the compressor stage of this dynamics instance.
  - ZH: 启用此动态处理实例的压缩器级。
  - [ ] OK    Fix: 

- **`dynCompRatio`**
  - EN: Compressor ratio (1:1 to 100:1; 100 is a limiter).
  - ZH: 压缩器比率（1:1 至 100:1；100 即限幅器）。
  - [ ] OK    Fix: 

- **`dynCompRelease`**
  - EN: Compressor release time (5 - 2000 ms).
  - ZH: 压缩器释放时间（5 - 2000 ms）。
  - [ ] OK    Fix: 

- **`dynCompScHiCut`**
  - EN: Low-pass the compressor's sidechain detector.
  - ZH: 对压缩器的侧链检测器进行低通滤波。
  - [ ] OK    Fix: 

- **`dynCompScLoCut`**
  - EN: High-pass the compressor's sidechain detector.
  - ZH: 对压缩器的侧链检测器进行高通滤波。
  - [ ] OK    Fix: 

- **`dynCompThreshold`**
  - EN: Compressor threshold level (-60 to 0 dB).
  - ZH: 压缩器阈值电平（-60 至 0 dB）。
  - [ ] OK    Fix: 

- **`dynDetector`**
  - EN: Peak or RMS detection for both stages.
  - ZH: 两级共用的峰值或 RMS 检测。
  - [ ] OK    Fix: 

- **`dynExpAttack`**
  - EN: Expander attack time (0.05 - 200 ms).
  - ZH: 扩展器启动时间（0.05 - 200 ms）。
  - [ ] OK    Fix: 

- **`dynExpHold`**
  - EN: Hold time before the expander starts to close.
  - ZH: 扩展器开始关闭之前的保持时间。
  - [ ] OK    Fix: 

- **`dynExpOn`**
  - EN: Enable the expander stage of this dynamics instance.
  - ZH: 启用此动态处理实例的扩展器级。
  - [ ] OK    Fix: 

- **`dynExpRange`**
  - EN: Maximum attenuation the expander may apply (-80 to 0 dB).
  - ZH: 扩展器可施加的最大衰减（-80 至 0 dB）。
  - [ ] OK    Fix: 

- **`dynExpRatio`**
  - EN: Downward expander ratio (1:1 to 1:100; 100 is a gate).
  - ZH: 向下扩展器比率（1:1 至 1:100；100 即噪声门）。
  - [ ] OK    Fix: 

- **`dynExpRelease`**
  - EN: Expander release time (5 - 2000 ms).
  - ZH: 扩展器释放时间（5 - 2000 ms）。
  - [ ] OK    Fix: 

- **`dynExpScHiCut`**
  - EN: Low-pass the expander's sidechain detector.
  - ZH: 对扩展器的侧链检测器进行低通滤波。
  - [ ] OK    Fix: 

- **`dynExpScLoCut`**
  - EN: High-pass the expander's sidechain detector.
  - ZH: 对扩展器的侧链检测器进行高通滤波。
  - [ ] OK    Fix: 

- **`dynExpThreshold`**
  - EN: Expander threshold level (-90 to 0 dB).
  - ZH: 扩展器阈值电平（-90 至 0 dB）。
  - [ ] OK    Fix: 

- **`dynLookahead`**
  - EN: Delay the audio so the detector sees a transient first (adds reported latency).
  - ZH: 延迟音频，使检测器先看到瞬态（增加报告的延迟）。
  - [ ] OK    Fix: 

- **`dynMakeup`**
  - EN: Makeup gain applied after both stages.
  - ZH: 两级之后施加的补偿增益。
  - [ ] OK    Fix: 

- **`editOnMap`**
  - EN: Enable editing effect positions from the Map tab.
  - ZH: 允许在 Map 标签页中编辑效果位置。
  - [ ] OK    Fix: 

- **`entry`**
  - EN: This effect is fed by an input, so it is an entry point of its bunch.
  - ZH: 此效果由某个输入馈送，因此是其所在组的入口点。
  - [ ] OK    Fix: 

- **`eqBandReset`**
  - EN: Long-press: reset this band to its default shape, frequency, gain and Q.
  - ZH: 长按：将此频段重置为默认的形状、频率、增益和 Q 值。
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Switch this band on or off. Off keeps the band's settings for when it comes back.
  - ZH: 开启或关闭此频段。关闭时会保留该频段的设置，待重新开启时恢复。
  - [ ] OK    Fix: 

- **`eqBypass`**
  - EN: Bypass this EQ instance.
  - ZH: 旁通此 EQ 实例。
  - [ ] OK    Fix: 

- **`eqDisplay`**
  - EN: Drag a band handle to set its frequency and gain; the wheel sets its Q.
  - ZH: 拖动频段手柄以设置其频率和增益；滚轮设置其 Q 值。
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long-press: reset every band of this EQ to its default shape, frequency, gain and Q.
  - ZH: 长按：将此 EQ 的每个频段重置为默认的形状、频率、增益和 Q 值。
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Select the EQ Frequency for Band <Band ID> of this EQ instance.
  - ZH: 为此 EQ 实例的频段 <Band ID> 选择 EQ 频率。
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Select the EQ Gain/Attenuation for Band <Band ID> of this EQ instance.
  - ZH: 为此 EQ 实例的频段 <Band ID> 选择 EQ 增益/衰减。
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Select the EQ Q for Band <Band ID> of this EQ instance.
  - ZH: 为此 EQ 实例的频段 <Band ID> 选择 EQ 的 Q 值。
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Select the EQ Mode for Band <Band ID> of this EQ instance.
  - ZH: 为此 EQ 实例的频段 <Band ID> 选择 EQ 模式。
  - [ ] OK    Fix: 

- **`eqSlope`**
  - EN: Select the EQ Slope for Band <Band ID> of this EQ instance.
  - ZH: 为此 EQ 实例的频段 <Band ID> 选择 EQ 斜率。
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export Effects Configuration to file (with file explorer window).
  - ZH: 将效果配置导出到文件（使用文件浏览器）。
  - [ ] OK    Fix: 

- **`grMeter`**
  - EN: Gain reduction the dynamics module is applying right now.
  - ZH: 动态处理模块当前正在施加的增益衰减。
  - [ ] OK    Fix: 

- **`groupMute`**
  - EN: Long-press to mute or unmute every member of this link group at once.
  - ZH: 长按以一次性静音或取消静音此链接组的所有成员。
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Effects Configuration from file (with file explorer window).
  - ZH: 从文件导入效果配置（使用文件浏览器）。
  - [ ] OK    Fix: 

- **`lfoActive`**
  - EN: Enable or Disable the Periodic Movement of the Effect Return (LFO).
  - ZH: 启用或禁用效果返回的周期性运动（LFO）。
  - [ ] OK    Fix: 

- **`lfoAmplitudeX`**
  - EN: Width of Movement in Relation to Base Position of the Effect Return.
  - ZH: 相对于效果返回基础位置的宽度运动幅度。
  - [ ] OK    Fix: 

- **`lfoAmplitudeY`**
  - EN: Depth of Movement in Relation to Base Position of the Effect Return.
  - ZH: 相对于效果返回基础位置的深度运动幅度。
  - [ ] OK    Fix: 

- **`lfoAmplitudeZ`**
  - EN: Height of Movement in Relation to Base Position of the Effect Return.
  - ZH: 相对于效果返回基础位置的高度运动幅度。
  - [ ] OK    Fix: 

- **`lfoPeriod`**
  - EN: Base Period of the Movement of the Effect Return.
  - ZH: 效果返回运动的基础周期。
  - [ ] OK    Fix: 

- **`lfoPhase`**
  - EN: Phase Offset of the Movement of the Effect Return.
  - ZH: 效果返回运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseX`**
  - EN: Phase Offset of the Movement of the Effect Return in Width.
  - ZH: 宽度方向上效果返回运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseY`**
  - EN: Phase Offset of the Movement of the Effect Return in Depth.
  - ZH: 深度方向上效果返回运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseZ`**
  - EN: Phase Offset of the Movement of the Effect Return in Height.
  - ZH: 高度方向上效果返回运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoRateX`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - ZH: 宽度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoRateY`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - ZH: 深度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoRateZ`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - ZH: 高度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoShapeX`**
  - EN: Movement Behaviour of the Effect Return in Width.
  - ZH: 宽度方向上效果返回运动的行为。
  - [ ] OK    Fix: 

- **`lfoShapeY`**
  - EN: Movement Behaviour of the Effect Return in Depth.
  - ZH: 深度方向上效果返回运动的行为。
  - [ ] OK    Fix: 

- **`lfoShapeZ`**
  - EN: Movement Behaviour of the Effect Return in Height.
  - ZH: 高度方向上效果返回运动的行为。
  - [ ] OK    Fix: 

- **`linkBadge`**
  - EN: Whether this chain is shared with a link group. Set the group and the link mode on the Channel Parameters tab.
  - ZH: 此效果链是否与某个链接组共享。请在 Channel Parameters 标签页中设置组和链接模式。
  - [ ] OK    Fix: 

- **`linkGroup`**
  - EN: Link this effect to a group so module edits propagate to the other members.
  - ZH: 将此效果链接到一个组，使模块编辑传播到其他成员。
  - [ ] OK    Fix: 

- **`linkMode`**
  - EN: How this channel takes group edits: off, absolute, or relative.
  - ZH: 此通道接收组编辑的方式：关、绝对或相对。
  - [ ] OK    Fix: 

- **`loopGuard`**
  - EN: The loop guard has muted this channel's effect-to-effect feed.
  - ZH: 环路保护已将此通道的效果间馈送静音。
  - [ ] OK    Fix: 

- **`mapVisible`**
  - EN: Show or hide effect return markers on the Map tab.
  - ZH: 在 Map 标签页上显示或隐藏效果返回标记。
  - [ ] OK    Fix: 

- **`modBypass`**
  - EN: Bypass the chorus / flanger module.
  - ZH: 旁通合唱/镶边模块。
  - [ ] OK    Fix: 

- **`modDelay`**
  - EN: Centre delay of the modulated line.
  - ZH: 被调制延迟线的中心延迟。
  - [ ] OK    Fix: 

- **`modDepth`**
  - EN: Modulation depth as a percentage of the centre delay.
  - ZH: 调制深度，以中心延迟的百分比表示。
  - [ ] OK    Fix: 

- **`modFeedback`**
  - EN: Signed feedback around the modulated line.
  - ZH: 围绕被调制延迟线的带符号反馈。
  - [ ] OK    Fix: 

- **`modLoCut`**
  - EN: High-pass the signal entering the modulated line.
  - ZH: 对进入被调制延迟线的信号进行高通滤波。
  - [ ] OK    Fix: 

- **`modMix`**
  - EN: Dry/wet mix of the chorus / flanger (wet %).
  - ZH: 合唱/镶边的干/湿混合（湿声 %）。
  - [ ] OK    Fix: 

- **`modMode`**
  - EN: Chorus or flanger voicing. Switching sets the Delay to that voicing's starting point: 15 ms for chorus, 2 ms for flanger.
  - ZH: 合唱或镶边音色。切换时 Delay 会设为该音色的起始值：合唱 15 ms，镶边 2 ms。
  - [ ] OK    Fix: 

- **`modPhase`**
  - EN: LFO phase offset for this channel (0 - 360 deg).
  - ZH: 此通道的 LFO 相位偏移（0 - 360 度）。
  - [ ] OK    Fix: 

- **`modRate`**
  - EN: LFO rate of the chorus / flanger (0.05 - 10 Hz).
  - ZH: 合唱/镶边的 LFO 速率（0.05 - 10 Hz）。
  - [ ] OK    Fix: 

- **`modShape`**
  - EN: LFO waveform of the chorus / flanger.
  - ZH: 合唱/镶边的 LFO 波形。
  - [ ] OK    Fix: 

- **`modThroughZero`**
  - EN: Delay the dry signal so the modulated line can pass through zero.
  - ZH: 延迟干声，使被调制的延迟线可以穿过零点。
  - [ ] OK    Fix: 

- **`modVoices`**
  - EN: Number of modulated voices (1 - 3).
  - ZH: 被调制的声部数量（1 - 3）。
  - [ ] OK    Fix: 

- **`mute`**
  - EN: Mute this effect return.
  - ZH: 静音此效果返回。
  - [ ] OK    Fix: 

- **`name`**
  - EN: Displayed name of this effects channel.
  - ZH: 此效果通道的显示名称。
  - [ ] OK    Fix: 

- **`otomoAbsRel`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - ZH: 选择相对或绝对的位移坐标。
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - ZH: AutomOtion 目标坐标显示模式：笛卡尔（X/Y/Z）、柱面（r/θ/Z）或球面（r/θ/φ）。
  - [ ] OK    Fix: 

- **`otomoCurve`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - ZH: 将路径向运动方向的左（负） 或右（正） 弯曲。
  - [ ] OK    Fix: 

- **`otomoDest`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ZH: 相对或绝对目标{name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDuration`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - ZH: 运动持续时间（秒，0.1 秒至 1 小时）。
  - [ ] OK    Fix: 

- **`otomoPause`**
  - EN: Pause and Resume the Movement.
  - ZH: 暂停和恢复运动。
  - [ ] OK    Fix: 

- **`otomoPauseResumeAll`**
  - EN: Pause or Resume All Active Movements on every effect return.
  - ZH: 暂停或恢复每个效果返回上所有活动的运动。
  - [ ] OK    Fix: 

- **`otomoReset`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - ZH: 设置自动触发的重置电平。
  - [ ] OK    Fix: 

- **`otomoSpeedProfile`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - ZH: 运动开始和结束时的恒定速度或渐进加速和减速。
  - [ ] OK    Fix: 

- **`otomoStart`**
  - EN: Start the Movement Manually. An effect return always comes home: the movement is an offset on the authored position.
  - ZH: 手动启动运动。效果返回始终会回到原位：运动是叠加在设定位置上的偏移。
  - [ ] OK    Fix: 

- **`otomoStop`**
  - EN: Stop the Movement.
  - ZH: 停止运动。
  - [ ] OK    Fix: 

- **`otomoStopAll`**
  - EN: Stop All Active Movements on every effect return.
  - ZH: 停止每个效果返回上所有活动的运动。
  - [ ] OK    Fix: 

- **`otomoThreshold`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - ZH: 设置运动自动触发的阈值。
  - [ ] OK    Fix: 

- **`otomoTrigger`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - ZH: 手动启动位移或基于音频电平的自动触发。
  - [ ] OK    Fix: 

- **`phaserBypass`**
  - EN: Bypass the phaser module.
  - ZH: 旁通移相器模块。
  - [ ] OK    Fix: 

- **`phaserCentre`**
  - EN: Centre frequency of the allpass sweep (100 - 5000 Hz).
  - ZH: 全通扫频的中心频率（100 - 5000 Hz）。
  - [ ] OK    Fix: 

- **`phaserDepth`**
  - EN: Sweep depth of the phaser, in octaves.
  - ZH: 移相器的扫频深度，以倍频程计。
  - [ ] OK    Fix: 

- **`phaserFeedback`**
  - EN: Signed feedback around the allpass chain.
  - ZH: 围绕全通链的带符号反馈。
  - [ ] OK    Fix: 

- **`phaserMix`**
  - EN: Dry/wet mix of the phaser (wet %).
  - ZH: 移相器的干/湿混合（湿声 %）。
  - [ ] OK    Fix: 

- **`phaserRate`**
  - EN: LFO rate of the phaser (0.02 - 10 Hz).
  - ZH: 移相器的 LFO 速率（0.02 - 10 Hz）。
  - [ ] OK    Fix: 

- **`phaserShape`**
  - EN: LFO waveform of the phaser.
  - ZH: 移相器的 LFO 波形。
  - [ ] OK    Fix: 

- **`phaserSpread`**
  - EN: Spread of the allpass stages around the centre, in octaves.
  - ZH: 全通级围绕中心的分布范围，以倍频程计。
  - [ ] OK    Fix: 

- **`phaserStages`**
  - EN: Number of allpass stages (4, 6, 8 or 12).
  - ZH: 全通级数量（4、6、8 或 12）。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Effects Configuration from backup file (with confirmation).
  - ZH: 从备份文件重新加载效果配置（需确认）。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Effects Configuration from file (with confirmation).
  - ZH: 从文件重新加载效果配置（需确认）。
  - [ ] OK    Fix: 

- **`reverbBypass`**
  - EN: Bypass the in-chain reverb module.
  - ZH: 旁通链内的混响模块。
  - [ ] OK    Fix: 

- **`reverbCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - ZH: 三频段衰减的高分频频率（1 - 10 kHz）。
  - [ ] OK    Fix: 

- **`reverbCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - ZH: 三频段衰减的低分频频率（50 - 500 Hz）。
  - [ ] OK    Fix: 

- **`reverbDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 1).
  - ZH: 控制回声密度的扩散量（0 - 1）。
  - [ ] OK    Fix: 

- **`reverbERLevel`**
  - EN: Level of the early reflections (-30 to +6 dB against the dry).
  - ZH: 早期反射的电平（相对于干声 -30 至 +6 dB）。
  - [ ] OK    Fix: 

- **`reverbERProfile`**
  - EN: Early reflections in front of the reverb: Off, Room, Chamber, Hall or Cathedral.
  - ZH: 混响之前的早期反射：Off、Room、Chamber、Hall 或 Cathedral。
  - [ ] OK    Fix: 

- **`reverbMix`**
  - EN: Dry/wet mix of the reverb module (wet %).
  - ZH: 混响模块的干/湿混合（湿声 %）。
  - [ ] OK    Fix: 

- **`reverbModDepth`**
  - EN: Depth of the modulation inside the reverb tank (0 - 100 %).
  - ZH: 混响腔体内部的调制深度（0 - 100 %）。
  - [ ] OK    Fix: 

- **`reverbModRate`**
  - EN: Speed of the modulation inside the reverb tank (0.05 - 5 Hz).
  - ZH: 混响腔体内部的调制速度（0.05 - 5 Hz）。
  - [ ] OK    Fix: 

- **`reverbModel`**
  - EN: Select the reverb algorithm behind this module: FDN, Plate, Modulated Hall or Shimmer.
  - ZH: 选择此模块背后的混响算法：FDN、Plate、Modulated Hall 或 Shimmer。
  - [ ] OK    Fix: 

- **`reverbPredelay`**
  - EN: Predelay before the reverb module's tail (0 - 250 ms).
  - ZH: 混响模块尾音之前的预延迟（0 - 250 ms）。
  - [ ] OK    Fix: 

- **`reverbRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - ZH: 混响衰减时间 RT60 (0.2 - 8.0 秒)。
  - [ ] OK    Fix: 

- **`reverbRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - ZH: 高频 RT60 倍数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`reverbRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - ZH: 低频 RT60 倍数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`reverbShimmerAmount`**
  - EN: How much of the tail is pitch-shifted (0 - 100 %).
  - ZH: 尾音中被移调的比例（0 - 100 %）。
  - [ ] OK    Fix: 

- **`reverbShimmerPitch`**
  - EN: The interval the shimmer climbs by on every pass through the tank.
  - ZH: 闪烁音在每次经过腔体时上升的音程。
  - [ ] OK    Fix: 

- **`reverbSize`**
  - EN: Room size multiplier of the reverb module (0.5 - 2.0x).
  - ZH: 混响模块的房间尺寸倍数（0.5 - 2.0x）。
  - [ ] OK    Fix: 

- **`reverbTone`**
  - EN: Low-pass the reverb tail (1 - 20 kHz).
  - ZH: 对混响尾音进行低通滤波（1 - 20 kHz）。
  - [ ] OK    Fix: 

- **`reverbType`**
  - EN: Reverb preset: sets the model, the reflections and the room in one go. Editing any of them afterwards makes it Custom.
  - ZH: 混响预设：一次性设定模型、反射和房间。之后编辑其中任何一项都会使其变为 Custom。
  - [ ] OK    Fix: 

- **`settingsFeedDevice`**
  - EN: Compute device used for the effects feed stage. Applies at the next Processing start.
  - ZH: 用于效果馈送级的计算设备。在下次启动 Processing 时生效。
  - [ ] OK    Fix: 

- **`settingsFxFeed`**
  - EN: Feed effects from each other geometrically, or through the matrix alone (no geometric delay or attenuation).
  - ZH: 让效果按几何方式相互馈送，或仅通过矩阵馈送（无几何延迟或衰减）。
  - [ ] OK    Fix: 

- **`settingsLinkMode`**
  - EN: The link mode a NEW effects channel is stamped with (off, absolute or relative). Existing channels keep their own.
  - ZH: 新建效果通道所带的链接模式（关、绝对或相对）。已有通道保持各自的模式。
  - [ ] OK    Fix: 

- **`settingsLinkNames`**
  - EN: Names of the eight effect link groups. Shown on the Channel Parameters combo, the Chain badge and the sends matrix.
  - ZH: 八个效果链接组的名称。显示在 Channel Parameters 下拉框、效果链徽标和发送矩阵中。
  - [ ] OK    Fix: 

- **`settingsLoopGuard`**
  - EN: Automatically mute an effect-to-effect feed that is running away. The one setting here that applies live.
  - ZH: 自动将失控的效果间馈送静音。这是此处唯一即时生效的设置。
  - [ ] OK    Fix: 

- **`settingsLoopGuardCeiling`**
  - EN: Peak level at which the loop guard trips (dBFS). Applies at the next Processing start.
  - ZH: 环路保护触发的峰值电平（dBFS）。在下次启动 Processing 时生效。
  - [ ] OK    Fix: 

- **`settingsMaxDelay`**
  - EN: Longest delay any effects channel may buffer, in seconds; sizes every delay module. Applies at the next Processing start.
  - ZH: 任一效果通道可缓冲的最长延迟（秒）；决定每个延迟模块的大小。在下次启动 Processing 时生效。
  - [ ] OK    Fix: 

- **`settingsRelayout`**
  - EN: Long-press to put every effect return back on the default ring around the stage. Once a return has been moved by hand, adding or removing effect channels leaves the positions alone; this also makes them follow the channel count again.
  - ZH: 长按可将所有效果返回放回舞台周围的默认环上。一旦手动移动过某个返回，增删效果通道就不再改变位置；按下此按钮后，位置会重新跟随通道数量。
  - [ ] OK    Fix: 

- **`settingsReturnCushion`**
  - EN: Blocks of cushion on the effect return rings (Auto = the ledger decides). Applies at the next Processing start.
  - ZH: 效果返回环上的缓冲块数（Auto = 由账本决定）。在下次启动 Processing 时生效。
  - [ ] OK    Fix: 

- **`settingsWorkerThreads`**
  - EN: Number of effects worker threads (-1 = automatic, the reverb-feed rule). Applies at the next Processing start.
  - ZH: 效果工作线程数量（-1 = 自动，采用混响馈送规则）。在下次启动 Processing 时生效。
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Long-press to solo this effect return.
  - ZH: 长按以独听此效果返回。
  - [ ] OK    Fix: 

- **`soloEffects`**
  - EN: Long-press to solo the effect returns: the direct signal is muted.
  - ZH: 长按以独听效果返回：直达信号被静音。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Effects Configuration to file (overwrite with confirmation).
  - ZH: 将效果配置存储到文件（覆盖前确认）。
  - [ ] OK    Fix: 

- **`tapLevel`**
  - EN: This tap's level.
  - ZH: 此抽头的电平。
  - [ ] OK    Fix: 

- **`tapTime`**
  - EN: This tap's delay time. In Pattern mode the pattern sets it and the slider follows; moving it switches to Manual, starting every tap from the pattern's times.
  - ZH: 此抽头的延迟时间。在图案模式下由图案设定，滑块随之移动；移动滑块会切换到 Manual，各抽头从图案的时间开始。
  - [ ] OK    Fix: 

- **`tremBypass`**
  - EN: Bypass the tremolo module.
  - ZH: 旁通颤音模块。
  - [ ] OK    Fix: 

- **`tremDepth`**
  - EN: Tremolo depth in dB (0 - 60 dB).
  - ZH: 颤音深度，单位 dB (0 - 60 dB)。
  - [ ] OK    Fix: 

- **`tremMix`**
  - EN: Dry/wet mix of the tremolo (wet %).
  - ZH: 颤音的干/湿混合（湿声 %）。
  - [ ] OK    Fix: 

- **`tremRate`**
  - EN: Tremolo rate (0.05 - 20 Hz).
  - ZH: 颤音速率（0.05 - 20 Hz）。
  - [ ] OK    Fix: 

- **`tremShape`**
  - EN: Blend the tremolo LFO from sine (0) to triangle (1).
  - ZH: 颤音 LFO 从正弦（0） 到三角（1） 的混合。
  - [ ] OK    Fix: 

## `effects.labels`

- **`returnsHome`**
  - EN: An effect return always comes home: the movement travels as an offset, and the position you set is never overwritten.
  - ZH: 效果返回始终会回到原位：运动以偏移量的形式叠加，您设置的位置不会被覆盖。
  - [ ] OK    Fix: 

## `effects.messages`

- **`assignedGroup`**
  - EN: Effect {channel} assigned to {group}
  - ZH: 效果 {channel} 分配到 {group}
  - [ ] OK    Fix: 

- **`cleared`**
  - EN: Effect chain cleared.
  - ZH: 效果链已清空。
  - [ ] OK    Fix: 

- **`clearedAll`**
  - EN: Every effect chain cleared.
  - ZH: 所有效果链已清空。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Effects configuration loaded.
  - ZH: 效果配置已加载。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Effects configuration saved.
  - ZH: 效果配置已保存。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ZH: 错误: {error}
  - [ ] OK    Fix: 

- **`groupMuteNeedsGroup`**
  - EN: This effect is not in a link group, so there is no group to mute.
  - ZH: 此效果不在任何链接组中，因此没有可静音的组。
  - [ ] OK    Fix: 

- **`relayoutDone`**
  - EN: Every effect return is back on the default ring.
  - ZH: 所有效果返回已重新排布到默认环上。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Select a project folder first.
  - ZH: 请先选择项目文件夹。
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Effect {channel} removed from its link group
  - ZH: 效果 {channel} 已移出链接组
  - [ ] OK    Fix: 

## `effects.sends`

- **`announce.forbidden`**
  - EN: an effect cannot feed itself
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.into`**
  - EN: into effect
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.off`**
  - EN: off
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.on`**
  - EN: on
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fieldClosed`**
  - EN: The channels of the matrix have changed: the level being typed was not applied.
  - ZH: 矩阵的通道已更改：正在输入的电平未应用。
  - [ ] OK    Fix: 

- **`gesture.level`**
  - EN: Effect Send Level
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.toggle`**
  - EN: Effect Send Switch
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: Click a cell to switch a send; drag up or down to set its level (Shift = fine), or right-click to type it in dB. With the arrow keys: Enter or Space switches, + and - move the level. Rows: every input, then every effect return. Columns: every effect. The hatched diagonal is an effect feeding itself, which is refused.
  - ZH: 点击单元格开关发送；上下拖动设置其电平（Shift = 精细），右键点击可直接输入 dB 值。用方向键选中单元格后：回车或空格切换开关，+ 和 - 调整电平。行：每个输入，然后是每个效果返回。列：每个效果。带斜线的对角线表示效果馈送自身，这是不允许的。
  - [ ] OK    Fix: 

## `effects.settings`

- **`note`**
  - EN: Everything here except the Loop guard switch applies at the next Processing start: the engine reads these settings when it prepares.
  - ZH: 除环路保护开关外，此处所有设置都在下次启动 Processing 时生效：引擎在准备时读取这些设置。
  - [ ] OK    Fix: 

## `eq.status`

- **`off`**
  - EN: EQ OFF
  - ZH: EQ 关
  - [ ] OK    Fix: 

- **`on`**
  - EN: EQ ON
  - ZH: EQ 开
  - [ ] OK    Fix: 

## `fileManager.dialogs`

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - ZH: 选择项目文件夹
  - [ ] OK    Fix: 

## `fileManager.errors`

- **`backupFailed`**
  - EN: Could not back up {file} into {folder}, so it was not saved: the file on disk is unchanged.
  - ZH: 无法将 {file} 备份到 {folder}，因此未保存：磁盘上的文件未改动。
  - [ ] OK    Fix: 

- **`backupNotFound`**
  - EN: Backup not found
  - ZH: 未找到备份
  - [ ] OK    Fix: 

- **`channelListMismatchNotConfirmed`**
  - EN: Load refused: the channel list in {path} differs from this session and the load was not confirmed.
  - ZH: 加载被拒绝：{path} 中的通道列表与此会话不同，且加载未获确认。
  - [ ] OK    Fix: 

- **`configStateInvalid`**
  - EN: Config state is invalid
  - ZH: 配置状态无效
  - [ ] OK    Fix: 

- **`failedApply`**
  - EN: Failed to apply: {sections}
  - ZH: 应用失败：{sections}
  - [ ] OK    Fix: 

- **`failedCreateFolder`**
  - EN: Failed to create project folder: {path}
  - ZH: 创建项目文件夹失败：{path}
  - [ ] OK    Fix: 

- **`failedCreateValueTree`**
  - EN: Failed to create ValueTree from XML: {path}
  - ZH: 从 XML 创建 ValueTree 失败：{path}
  - [ ] OK    Fix: 

- **`failedCreateXML`**
  - EN: Failed to create XML from state
  - ZH: 从状态创建 XML 失败
  - [ ] OK    Fix: 

- **`failedParseXML`**
  - EN: Failed to parse XML file: {path}
  - ZH: 解析 XML 文件失败：{path}
  - [ ] OK    Fix: 

- **`failedWriteFile`**
  - EN: Failed to write file: {path}. The file on disk is unchanged.
  - ZH: 写入文件失败：{path}。磁盘上的文件未改动。
  - [ ] OK    Fix: 

- **`fileNotFound`**
  - EN: File not found: {path}
  - ZH: 未找到文件：{path}
  - [ ] OK    Fix: 

- **`invalidConfigStructure`**
  - EN: Invalid configuration file structure
  - ZH: 配置文件结构无效
  - [ ] OK    Fix: 

- **`noEffectDataInFile`**
  - EN: No effects data found in file
  - ZH: 文件中未找到效果数据
  - [ ] OK    Fix: 

- **`noInputDataInFile`**
  - EN: No input data found in file
  - ZH: 文件中未找到输入数据
  - [ ] OK    Fix: 

- **`noInputDataInSnapshot`**
  - EN: No input data in snapshot
  - ZH: 快照中没有输入数据
  - [ ] OK    Fix: 

- **`noLFOPresetDataInFile`**
  - EN: No LFO preset data found in file
  - ZH: 文件中未找到LFO预设数据
  - [ ] OK    Fix: 

- **`noNetworkDataInFile`**
  - EN: No network data found in file
  - ZH: 文件中未找到网络数据
  - [ ] OK    Fix: 

- **`noNetworkSections`**
  - EN: No network sections found in file
  - ZH: 文件中未找到网络部分
  - [ ] OK    Fix: 

- **`noOutputDataInFile`**
  - EN: No output data found in file
  - ZH: 文件中未找到输出数据
  - [ ] OK    Fix: 

- **`noProjectFolder`**
  - EN: No project folder specified
  - ZH: 未指定项目文件夹
  - [ ] OK    Fix: 

- **`noReverbDataInFile`**
  - EN: No reverb data found in file
  - ZH: 文件中未找到混响数据
  - [ ] OK    Fix: 

- **`noScopeDataInTemplate`**
  - EN: No scope data found in template file
  - ZH: 模板文件中未找到范围数据
  - [ ] OK    Fix: 

- **`noSystemDataInFile`**
  - EN: No valid system data found in file: {path}
  - ZH: 文件中未找到有效的系统数据：{path}
  - [ ] OK    Fix: 

- **`noValidProjectFolder`**
  - EN: No valid project folder
  - ZH: 没有有效的项目文件夹
  - [ ] OK    Fix: 

- **`prefixEffects`**
  - EN: Effects: 
  - ZH: 效果：
  - [ ] OK    Fix: 

- **`prefixInputs`**
  - EN: Inputs: 
  - ZH: 输入：
  - [ ] OK    Fix: 

- **`prefixNetwork`**
  - EN: Network: 
  - ZH: 网络：
  - [ ] OK    Fix: 

- **`prefixOutputs`**
  - EN: Outputs: 
  - ZH: 输出：
  - [ ] OK    Fix: 

- **`prefixReverbs`**
  - EN: Reverbs: 
  - ZH: 混响：
  - [ ] OK    Fix: 

- **`prefixSystem`**
  - EN: System: 
  - ZH: 系统：
  - [ ] OK    Fix: 

- **`reservedSnapshotName`**
  - EN: Not a usable snapshot name: {name}. Windows reserves it for a device (CON, PRN, AUX, NUL, COM1-9, LPT1-9), or it holds one of < > " | ? * or a control character.
  - ZH: 无法使用的快照名称：{name}。Windows 将其保留给设备（CON、PRN、AUX、NUL、COM1-9、LPT1-9），或者名称中含有 < > " | ? * 之一或控制字符。
  - [ ] OK    Fix: 

- **`snapshotDoesNotExist`**
  - EN: Snapshot does not exist
  - ZH: 快照不存在
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot not found
  - ZH: 未找到快照
  - [ ] OK    Fix: 

- **`snapshotNotFoundNamed`**
  - EN: Snapshot not found: {name}
  - ZH: 未找到快照：{name}
  - [ ] OK    Fix: 

- **`unusableSnapshotName`**
  - EN: Not a usable snapshot name: {name}. A name cannot contain /, \ or :
  - ZH: 无法使用的快照名称：{name}。名称不能包含 /、\ 或 :
  - [ ] OK    Fix: 

## `fileManager.warnings`

- **`listsDiffer`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check their hardware patch, then store the complete config.
  - ZH: system.xml 与 {file} 列出的通道不同（{channels}）。演出中包含全部通道：请检查它们的硬件跳线，然后保存完整配置。
  - [ ] OK    Fix: 

- **`listsDifferNoPatch`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check them, then store the complete config.
  - ZH: system.xml 与 {file} 列出的通道不同（{channels}）。演出中包含全部通道：请检查它们，然后保存完整配置。
  - [ ] OK    Fix: 

- **`noLastShow`**
  - EN: No show is opened: there is no last show to open.
  - ZH: 未打开演出：没有可打开的上一个演出。
  - [ ] OK    Fix: 

- **`noShowAt`**
  - EN: No show is opened: there is none at {path}
  - ZH: 未打开演出：{path} 中没有演出
  - [ ] OK    Fix: 

- **`notOpened`**
  - EN: (not opened)
  - ZH: （未打开）
  - [ ] OK    Fix: 

## `headTrackerSetup`

- **`checkingDongle`**
  - EN: Written. Waiting for the dongle to answer...
  - ZH: 已写入。正在等待接收器响应...
  - [ ] OK    Fix: 

- **`checkingUnit`**
  - EN: Written. Waiting for the dongle to hear the head unit...
  - ZH: 已写入。正在等待接收器收到头戴单元的信号...
  - [ ] OK    Fix: 

- **`dongleCurrent`**
  - EN: Dongle: firmware {version}
  - ZH: 接收器：固件 {version}
  - [ ] OK    Fix: 

- **`dongleIncompatible`**
  - EN: The connected dongle does not work with this app. Set it up again.
  - ZH: 所连接的接收器无法与本应用配合使用。请重新设置。
  - [ ] OK    Fix: 

- **`dongleOther`**
  - EN: Dongle: firmware {version}. This app brings {wanted}: set the dongle up again, and all head units too.
  - ZH: 接收器：固件 {version}。本应用附带 {wanted}：请重新设置接收器和所有头戴单元。
  - [ ] OK    Fix: 

- **`dongleSilent`**
  - EN: The firmware is written, but the dongle does not answer. Disconnect it, connect it again, and close other programs that use it.
  - ZH: 固件已写入，但接收器没有响应。请拔下后重新连接，并关闭其他正在使用它的程序。
  - [ ] OK    Fix: 

- **`dongleWorks`**
  - EN: The dongle works, with firmware {version}. Label it, because all boards look the same. Now set up the head units.
  - ZH: 接收器工作正常，固件 {version}。所有开发板外观相同，请贴上标签。现在请设置头戴单元。
  - [ ] OK    Fix: 

- **`found`**
  - EN: Board found on {drive}. What should it be?
  - ZH: 在 {drive} 找到开发板。要将它设置为什么？
  - [ ] OK    Fix: 

- **`foundNoSensor`**
  - EN: Board found on {drive}. It has no motion sensor, so it can only be a dongle.
  - ZH: 在 {drive} 找到开发板。它没有运动传感器，只能用作接收器。
  - [ ] OK    Fix: 

- **`intro`**
  - EN: Makes a Seeed XIAO nRF52840 Sense into the dongle, which stays on the computer, or into a head unit. Connect one board by USB and press its reset button (RST) twice quickly.
  - ZH: 将 Seeed XIAO nRF52840 Sense 设置为留在电脑上的接收器，或设置为头戴单元。请用 USB 只连接一块开发板，并快速按两次复位按钮（RST）。
  - [ ] OK    Fix: 

- **`noDongle`**
  - EN: No dongle connected.
  - ZH: 未连接接收器。
  - [ ] OK    Fix: 

- **`noDrive`**
  - EN: If no board is found, try another USB cable: many only carry power.
  - ZH: 如果找不到开发板，请换一根 USB 线：许多线只能供电。
  - [ ] OK    Fix: 

- **`noUnits`**
  - EN: No head unit is heard. One with other firmware may not be: set it up again.
  - ZH: 没有收到任何头戴单元的信号。固件不同的头戴单元可能收不到：请重新设置。
  - [ ] OK    Fix: 

- **`notChecked`**
  - EN: The firmware is written, but could not be checked: no dongle was connected. With one, the head unit appears below.
  - ZH: 固件已写入，但无法检查：没有连接接收器。连接接收器后，头戴单元会显示在下方。
  - [ ] OK    Fix: 

- **`otherBoard`**
  - EN: The board on {drive} is not a XIAO nRF52840 ({board}).
  - ZH: {drive} 上的开发板不是 XIAO nRF52840（{board}）。
  - [ ] OK    Fix: 

- **`otherDongle`**
  - EN: The firmware is written, but the dongle that answers has firmware {version}. Is another dongle connected?
  - ZH: 固件已写入，但响应的接收器固件为 {version}。是否连接了另一个接收器？
  - [ ] OK    Fix: 

- **`receiverOff`**
  - EN: USB head trackers are switched off in the settings file (headtrackUsbEnabled).
  - ZH: USB 头部追踪器已在设置文件中关闭（headtrackUsbEnabled）。
  - [ ] OK    Fix: 

- **`several`**
  - EN: More than one board is in setup mode. Leave only one connected.
  - ZH: 有多块开发板处于设置模式。请只保留一块连接。
  - [ ] OK    Fix: 

- **`unitSilent`**
  - EN: The firmware is written, but the dongle does not hear the head unit. Keep it powered and near the dongle, and try again.
  - ZH: 固件已写入，但接收器收不到头戴单元的信号。请保持其通电并靠近接收器，然后重试。
  - [ ] OK    Fix: 

- **`unitSilentOldDongle`**
  - EN: The firmware is written, but the dongle has firmware {version} and may not hear the head unit. Set up the dongle with {wanted} too.
  - ZH: 固件已写入，但接收器的固件为 {version}，可能收不到头戴单元的信号。请将接收器也设置为 {wanted}。
  - [ ] OK    Fix: 

- **`unitWorks`**
  - EN: Head unit {unit} works, with firmware {version}. Label it with this name: it is now in the Head Tracking list.
  - ZH: 头戴单元 {unit} 工作正常，固件 {version}。请贴上写有此名称的标签：它现在已出现在 Head Tracking 列表中。
  - [ ] OK    Fix: 

- **`unitsHeard`**
  - EN: Head units heard: {units}
  - ZH: 收到信号的头戴单元：{units}
  - [ ] OK    Fix: 

- **`versionNote`**
  - EN: This app brings firmware {version}. Set up the dongle and all head units with it: boards with different firmware may not hear each other.
  - ZH: 本应用附带固件 {version}。请用它设置接收器和所有头戴单元：固件不同的开发板之间可能无法通信。
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for a board in setup mode...
  - ZH: 正在等待处于设置模式的开发板...
  - [ ] OK    Fix: 

- **`writeFailed`**
  - EN: The firmware could not be written ({reason}). Press the board's reset button twice quickly and try again.
  - ZH: 无法写入固件（{reason}）。请快速按两次开发板的复位按钮，然后重试。
  - [ ] OK    Fix: 

- **`writing`**
  - EN: Writing the firmware. Leave the board connected...
  - ZH: 正在写入固件。请保持开发板连接...
  - [ ] OK    Fix: 

## `help.admOsc`

- **`body`**
  - EN: ADM-OSC is a protocol aiming to improve interoperability for spatial sound. It sends Cartesian positions (X, Y, Z) or polar values (AED for Azimuth, Elevation, Distance) from the console or from a DAW's automation curves.\nData is sent normalised:\n- between -1.0 and 1.0 for X, Y and Z;\n- between 0.0 to 1.0 for distance,\n- between -180° to 180° for Azimuth\n- between -90° to 90° for elevation.\nThe origin point can be moved and the mapping can also be adjusted in different segments for the inner and outer parts of the stage.\nWhen dragging the handles on the graphs, holding the shift key will apply symmetrical adjustments on the opposite side.
  - ZH: ADM-OSC映射\n\nADM-OSC是一种旨在提高空间声音互操作性的协议。它从调音台或DAW的自动化曲线发送笛卡尔坐标（X、Y、Z）或极坐标值（AED：方位角、仰角、距离）。\n数据以归一化方式发送：\n- X、Y和Z在-1.0到1.0之间\n- 距离在0.0到1.0之间\n- 方位角在-180°到180°之间\n- 仰角在-90°到90°之间\n原点可以移动，映射也可以针对舞台的内部和外部区域进行不同的分段调整。\n拖动图表上的控制点时，按住Shift键将在对侧应用对称调整。
  - [ ] OK    Fix: 

- **`title`**
  - EN: ADM-OSC Mappings
  - ZH: ADM-OSC Mappings
  - [ ] OK    Fix: 

## `help.automOtion`

- **`body`**
  - EN: One time movement can also be programmed and triggered manually or triggered by sound level.\nThe coordinates are either relative from the start position or absolute relative to the origin point.\nThe input can either stay at the end position or revert to the starting position.\nInput position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.\nFor audio level triggering select the sound level above which the movement will start. When the sound drops below the reset level the movement will be rearmed, ready to be triggered again. New movement automation will not be possible while the input is moving.
  - ZH: 一次性运动可以编程并手动触发或通过声音电平触发。\n坐标可以是相对于起始位置的相对值或相对于原点的绝对值。\n输入可以停留在终点位置或返回起始位置。\n移动过程中无法更改位置，但与输入的交互将更改位置偏移。\n对于音频电平触发，选择运动开始的阈值。当声音降到重置电平以下时，运动将重新准备就绪。
  - [ ] OK    Fix: 

- **`title`**
  - EN: AutomOtion
  - ZH: AutomOtion
  - [ ] OK    Fix: 

## `help.binaural`

- **`body`**
  - EN: The Binaural renderer is used for:\n- listening to a rough spatial mix on headphones,\n- creating a mix for stereo output,\n- listening to a single soloed track through the spatial processing.\nThis may take the place of your master mix if it's only feeding headphones and media mix.\n\nRender Mode selects the algorithm: ORTF (legacy) emulates a virtual microphone pair; Structural HRTF is a parametric head model (adjust Head Radius to your head); SOFA file renders measured HRTFs — the built-in SADIE II KU100 set or your own SOFA files imported into the project.\n\nOrbit and Head Yaw are two different things, and it matters. Orbit is WHERE YOU SIT: it moves the listener around a circle of Listener Distance about the stage origin, always facing the origin. It does not turn your head — it walks you around the room, so every source changes distance and gets louder or quieter. Head Yaw turns you on the spot from that seat. The Map shows the listener as a head glyph so you can see which one you moved.\n\nHead Tracking rotates the scene with your head so it stays anchored to the stage. Select Webcam (camera-based, no extra hardware) or, when a USB receiver is connected, a head tracker itself — every tracker in range appears as its own entry. Look at the stage center and press Set Zero to calibrate; the Head Yaw dial and the live readout below the selector both follow the tracker. Yaw is measured from your seat, so zero always means facing the origin and changing Orbit re-aims the tracker's zero with you. Manual orientation uses the yaw/pitch/roll values from the Listener Geometry panel (head glyph button) instead.\n\nIn the HRTF modes the spatialised reverb is also rendered at the node positions (studio preview only, balanced by the reverb level); the listener placement (orbit, sideways offset, ear height) lives in the Listener Geometry panel. Note ORTF (legacy) ignores the sideways offset and ear height and always uses 1.5 m, so switching between it and an HRTF mode can move the listener. Delay and level settings allow you to eventually match the sound at the FOH position.
  - ZH: 双耳渲染器\n\nBinaural Renderer用于：\n- 通过耳机收听粗略的空间混音\n- 创建立体声输出混音\n- 通过空间处理收听单独的独奏轨道\n如果仅为耳机和媒体混音供电，它可以替代您的主混音。\n收听位置可以从原点调整深度和方向。延迟和电平设置可以匹配FOH位置的声音。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Binaural Renderer
  - ZH: Binaural Renderer
  - [ ] OK    Fix: 

## `help.clusters`

- **`body`**
  - EN: Clusters are groups of inputs that can be manipulated and animated as a whole.\nEach input can only be part of one cluster.\nEach cluster can only have one input with tracking fully enabled. Then this input will become the reference points for the cluster.\nIf no input with tracking is part of the cluster then there are two modes for the reference point of the cluster. Either the first input assigned in the list becomes the reference or the barycentre, in other words the center of gravity or the middle of the shape formed by the assigned inputs.\nAll inputs of the clusters can be moved by dragging the reference point. The individual inputs (other than a first input that would be a reference point) can still be adjusted individually. Dragging an input with tracking activated that is also a reference point for a cluster will affect its position offset and the position of the other inputs of the cluster normally.\nAll inputs in a cluster can be rotated or scaled around the reference point.\nAll clusters can be assigned an animation via an LFO. The positions X, Y and Z, the rotation and scale of the cluster can be controlled. The LFO has a period and a phase setting. Each individual parameter has shape, amplitude, rate and phase. The LFO settings can be assigned to pads for a quick recall. A right click will store the LFO parameters to a pad. Double clicking the top of the pad will allow to edit the name of the preset. Clicking or tapping a pad will recall the settings whether the LFO is running or not, but it will not start it if is isn't. A double click/tap will load and start the LFO.\nAll input clusters share the same set of LFO presets.
  - ZH: 集群是可以作为整体进行操作和动画的输入组。\n每个输入只能属于一个集群。\n每个集群只能有一个完全启用跟踪的输入，该输入成为集群的参考点。\n如果没有跟踪输入，参考点有两种模式：列表中第一个分配的输入或分配输入的重心。\n拖动参考点可以移动所有输入。单个输入仍然可以单独调整。拖动启用了跟踪且同时是参考点的输入将正常影响其位置偏移和集群其他输入的位置。\n集群中的所有输入都可以围绕参考点旋转或缩放。\n所有集群都可以通过LFO分配动画。可以控制X、Y、Z位置、旋转和缩放。LFO设置可以分配给触控板以快速调用。右键点击将LFO参数存储到触控板。双击触控板顶部可以编辑预设名称。点击或轻触触控板将调用设置，无论LFO是否正在运行，但不会启动已停止的LFO。双击/双触将加载并启动LFO。\n所有集群共享相同的LFO预设集。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Clusters
  - ZH: 集群
  - [ ] OK    Fix: 

## `help.diagnostics`

- **`body`**
  - EN: The diagnostic tools are hidden by default: long-press the Diagnostics button below to show or hide them. They appear automatically when the previous session did not shut down cleanly.\nTo send feedback or report a problem, click Report Issue: it opens the project's GitHub issue tracker in your browser. Describe what happened, what you expected and the steps to reproduce it, then attach the exported diagnostic data.\nExport Logs copies the useful data to a WFS-DIY-logs folder at the location you choose: the logs of the current and up to five previous sessions, plus the application settings file. Attach this folder (or a zip of it) to your report.\nThe session logs contain start-up information (application version, operating system, CPU, channel counts), project loading, network activity and errors. No audio is ever recorded.\nOpen Log Folder shows the raw session logs on disk (the WFS-DIY/logs folder in the user application data directory), useful to find a specific session.\nCopy System Info puts a short summary on the clipboard — application version, operating system, CPU and the current audio device with its sample rate and buffer size — ready to paste into an issue.
  - ZH: 诊断工具默认隐藏：长按下方的 Diagnostics 按钮可显示或隐藏它们。如果上一个会话未正常退出，它们会自动显示。\n要发送反馈或报告问题，请点击「报告问题」（Report Issue）：浏览器中会打开项目的 GitHub 问题跟踪器。请描述发生了什么、期望的结果以及复现步骤，并附上导出的诊断数据。\n「导出日志」（Export Logs）会将有用的数据复制到所选位置的 WFS-DIY-logs 文件夹中：当前会话及最多五个先前会话的日志，以及应用程序设置文件。请将此文件夹（或其压缩包）附加到报告中。\n会话日志包含启动信息（应用版本、操作系统、CPU、通道数）、项目加载、网络活动和错误。绝不会录制音频。\n「打开日志文件夹」（Open Log Folder）会显示磁盘上的原始会话日志（位于用户应用程序数据目录的 WFS-DIY/logs 文件夹），便于查找特定会话。\n「复制系统信息」（Copy System Info）会将简短摘要复制到剪贴板——应用版本、操作系统、CPU 以及当前音频设备及其采样率和缓冲区大小——可直接粘贴到问题报告中。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Diagnostics & Feedback
  - ZH: 诊断与反馈
  - [ ] OK    Fix: 

## `help.effects`

- **`body`**
  - EN: An effects channel is a chain of eleven modules (distortion, two EQs, two dynamics, chorus/flanger, phaser, tremolo, reverb, multitap delay, bitcrusher) fed by inputs and by other effects through the sends matrix. Its output is a RETURN placed on the stage like an input: it renders through the WFS arrays from its own position, with the same feed orientation, attenuation law and mutes an input has.\nThe header mirrors the Reverb tab: channel selector, name, map visibility, Edit on Map, Solo Effects, Mute, Solo and the emergency Clear (long-press; hold Ctrl to clear every chain). The three dots are the engine's word on this channel: loop guard tripped, part of a feedback cycle, fed by an input (the entry point of its bunch).\nLink groups are not like reverbs, which are one system: a channel in a group shares its chain (order, bypasses, module parameters) with the other members by each member's link mode - Absolute copies, Relative keeps the offset, Off receives nothing - while its movements, sends, mutes and position never propagate. Ctrl-drag any control to edit this channel alone. Mute Group mutes every member once and leaves each independently editable.
  - ZH: 效果通道是由十一个模块（失真、两个均衡器、两个动态处理器、合唱/镶边、移相器、颤音、混响、多抽头延迟、比特粉碎器）组成的效果链，通过发送矩阵由输入和其他效果馈送。其输出是一个返回，像输入一样放置在舞台上：从自身位置经 WFS 阵列渲染，具有与输入相同的朝向、衰减曲线和静音。\n标题栏与 Reverb 标签页相同：通道选择、名称、地图显示、Edit on Map、Solo Effects、Mute、Solo 以及紧急Clear（长按；按住 Ctrl 清空所有效果链）。三个指示点显示引擎对此通道的状态：环路保护已触发、属于反馈环路、由输入馈送（其所在组的入口点）。\n链接组不同于构成单一系统的混响：组内通道按各成员的链接模式与其他成员共享其效果链（顺序、旁通、模块参数）——Absolute为复制，Relative为保持差值，Off为不接收——而其运动、发送、静音和位置从不传播。按住 Ctrl 拖动任一控件可只编辑此通道。Mute Group 会将每个成员静音一次，并让每个成员仍可单独编辑。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects
  - ZH: 效果
  - [ ] OK    Fix: 

## `help.effectsChain`

- **`body`**
  - EN: The strip shows the eleven modules in their current order: click a tile to edit that module, drag it left or right to move it in the chain. The dot on a tile says whether the module is ON, the bar shows its output level (gain reduction for Dynamics). The badge above says who else hears an edit; beside it the chain bypass (click-free, latency held) and the chain's latency.\nEach module's controls come from the CSV that documents them. The EQs add an interactive display and six band strips with Flatten and per-band Reset long-presses; the Dynamics add a gain-reduction meter; the delay adds its eight tap rows (dormant taps and Pattern-mode times dimmed); the reverb adds models and presets: the Model menu picks the reverb itself (FDN, Plate, Modulated Hall or Shimmer) and only that model's controls are shown, and a preset sets the model, the early reflections and the room at once - editing any of those values turns it back to Custom, while Tone and Mix stay as you set them.
  - ZH: 这条带子按当前顺序显示十一个模块：点击一个磁贴可编辑该模块，向左或向右拖动可在效果链中移动它。磁贴上的圆点表示该模块是否开启（ON），条形显示其输出电平（动态处理器显示增益衰减）。上方的徽标说明还有谁会听到您的编辑；旁边是效果链旁通（无爆音，保持延时）和效果链的延时。\n每个模块的控件均来自记录它们的 CSV。EQ 增加了交互式显示和六个频段条，并带有 Flatten 与逐频段 Reset 长按；动态处理器增加了增益衰减表；延迟增加了八行抽头（休眠的抽头和图案模式下的时间会变暗）；混响增加了模型和预设：Model 菜单选择混响本身（FDN、Plate、Modulated Hall 或 Shimmer），且只显示该模型的控件，预设则一次性设定模型、早期反射和房间 - 编辑其中任何一个值都会使其变回 Custom，而 Tone 和 Mix 保持您设置的值。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Chain
  - ZH: 效果链
  - [ ] OK    Fix: 

## `help.effectsMovements`

- **`body`**
  - EN: The LFO and AutomOtion of an effect return, laid out as the Inputs tab lays out the same two blocks. Both travel as OFFSETS the calculation engine adds to the authored position, and the two add to each other: the return always comes home, and the position you set is never overwritten.\nThere is no Stay/Return (a movement that ended somewhere else would move the room itself), no gyrophone (a return has no brightness cone to rotate) and no jitter. The feed geometry follows the base position; only the return follows base + offsets.
  - ZH: 效果返回的 LFO 和 AutomOtion，布局与 Inputs 标签页对同样两个模块的布局相同。两者都以偏移量的形式传递，由计算引擎叠加到设定位置上，并且彼此叠加：返回始终会回到原位，您设置的位置不会被覆盖。\n没有 Stay/Return（结束在别处的运动会移动房间本身），没有 Gyrophone（返回没有亮度锥可供旋转），也没有抖动。馈送的几何关系跟随基础位置；只有返回跟随基础位置加偏移。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Movements
  - ZH: 效果运动
  - [ ] OK    Fix: 

## `help.effectsSends`

- **`body`**
  - EN: The whole sends matrix, not one row: every input and every effect return as a source row, every effect as a destination column. Click a cell to switch a send, drag up or down to set its level (Shift = fine), right-click to type the level in dB, use the wheel to nudge. The hatched diagonal is an effect feeding itself, which is refused.\nThe selected effect's column is highlighted and the two buttons switch every send into it. A green badge marks a column fed by an input - the entry point of its bunch - and an amber one a column inside a feedback cycle. The loop guard (Settings) mutes a feed that runs away; Clear on the header flushes a chain that already has.
  - ZH: 整张发送矩阵，而不只是一行：每个输入和每个效果返回作为声源行，每个效果作为目标列。点击单元格开关发送，上下拖动设置其电平（Shift = 精细），右键点击可直接输入 dB 电平，滚轮可微调。带斜线的对角线表示效果馈送自身，这是不允许的。\n所选效果的列会高亮，两个按钮可一次开关送入该列的所有发送。绿色徽标标记由输入馈送的列 - 即其分组的入口点 - 琥珀色徽标标记位于反馈环路内的列。环路保护（Settings）会将失控的馈送静音；标题栏上的 Clear 会清空已经失控的效果链。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Matrix
  - ZH: 效果矩阵
  - [ ] OK    Fix: 

## `help.effectsSettings`

- **`body`**
  - EN: The nine settings every effects channel shares: the eight link-group names and the mode a NEW channel is stamped with; whether effects feed each other geometrically or through the matrix alone; the worker threads, the return cushion, the loop guard and its ceiling, the longest delay any chain may buffer, and the compute device of the feed stage.\nEverything here except the loop-guard switch applies at the next Processing start, because the engine reads these settings when it prepares. Re-layout (long-press) lays every effect return out on the default ring again and hands the positions back to the application.
  - ZH: 所有效果通道共用的九项设置：八个链接组的名称，以及新建通道所带的模式；效果之间是按几何方式还是仅通过矩阵相互馈送；工作线程、返回缓冲、环路保护及其上限、任一效果链可缓冲的最长延迟，以及馈送级的计算设备。\n除环路保护开关外，此处所有设置都在下次启动 Processing 时生效，因为引擎在准备时读取这些设置。重新排布（长按）会将每个效果返回重新放回默认环上，并把位置交还给应用程序。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Settings
  - ZH: 效果设置
  - [ ] OK    Fix: 

## `help.floorReflections`

- **`body`**
  - EN: Simulating the floor reflections improves the naturalness of the sound. We don't expect sounds to play in a soundproof anechoic chamber. This setting helps recreate the expected floor reflections.\nThe level of the floor reflections can be adjusted as well as the low cut and the high frequency shelf filters. Diffusion adds a bit of chaos to simulate the unevenness of the floor.
  - ZH: 地板反射\n\n模拟地板反射可以提高声音的自然度。我们不期望声音在隔音消声室中播放。此设置有助于重建预期的地板反射。\n地板反射的电平可以调整，同时还有低切和高频搁架滤波器。扩散增加一些随机性来模拟地板的不平整。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Floor Reflections
  - ZH: Floor Reflections
  - [ ] OK    Fix: 

## `help.gradientMap`

- **`body`**
  - EN: Gradient maps allow to control attenuation, height and high frequency filtering (shelf with a smooth slope centered at 1kHz) depending on the X, Y position. For example, you can fade out a sound when entering a certain zone, you can have high frequency roll-off when moving away from the front of the stage, you can automatically adjust the height of an actor even when they are standing on elevated platforms without having to control height manually.\nThere are three layers for attenuation, height and HF shelf. They can be toggled on and off and they also can be hidden. The focused layer will look dimmed if disabled. Unfocused layers will look dimmed if active and only the shape outlines will be visible if they are deactivated.\nEach layer has a mapping control for white and black to adjust the range of the effect. The curve setting adjusts the transition.\nEach layer can have editable shapes (rectangle, ellipse or polygon) with either a single shade of grey, a linear gradient or a radial gradient. End points of the gradients can be adjusted.\nWhen creating a polygon click for each corner. Double-clicking will create a last corner and close the shape.\nDouble-clicking an existing point on a rectangle or a polygon will remove this corner. Double-clicking on a side will add a new point.\nThe scale and rotation of each shape can be edited for its center or from the origin point.\nWhen enabled the corner points of the rectangles and polygons can also be edited individually.\nShapes and layers can be copied to another layer on the same input or any other input.\nGradient map settings are stored in the input files.
  - ZH: 渐变图允许根据X、Y位置控制衰减、高度和高频滤波（以1kHz为中心的平滑斜坡搁架滤波器）。例如，可以在进入某个区域时淡出声音，在远离舞台前方时应用高频衰减，或自动调整站在高台上的演员的高度。\n有三个图层：衰减、高度和HF搁架。它们可以开/关切换和隐藏。\n每个图层有白色和黑色的映射控制来调整效果范围。曲线设置调整过渡。\n每个图层可以有可编辑的形状（矩形、椭圆或多边形），使用纯灰色、线性渐变或径向渐变。\n创建多边形时点击每个角，双击关闭形状。\n双击现有点将其删除，双击边添加新点。\n形状和图层可以复制到其他图层。\n设置存储在输入文件中。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Gradient Maps
  - ZH: Gradient Maps
  - [ ] OK    Fix: 

## `help.inputAdvanced`

- **`body`**
  - EN: - Sidelines and Fringe enable muting when an input comes close to the limits of a rectangular stage (except downstage).\n- Tracking can be enabled and the ID of the tracker can be selected. The amount of smoothing on the position can also be adjusted.\n- Maximum Speed can be engaged and the speed limit adjusted. The system will apply a gradual acceleration and deceleration when the movement starts and finishes. When Path is enabled, the system will track the path followed by the input and will not go in a straight line to the final position. This is especially handy if movements have to be operated manually.\n- Height Factor lets you work in 2D, when set to 0%, or full 3D, when set at 100%, and anything in between. It's the ratio of the height in the level and delay calculations. If you wish to use floor reflections, set it to 100% and use the parallax correction of the output parameters.
  - ZH: - 边线和过渡区允许在输入接近矩形舞台边界时静音 (观众侧除外)。\n- 可以启用跟踪并选择跟踪器 ID。位置平滑度也可以调整。\n- 可以启用最大速度并调整速度限制。系统将在运动开始和结束时应用渐进加速和减速。当路径模式激活时，系统将跟随输入所走的路径，而不是直线移动到最终位置。如果运动需要手动操作，这特别有用。\n- 高度因子允许在 0% 时以 2D 工作，在 100% 时以完整 3D 工作，以及介于两者之间的所有值。这是高度在电平和延迟计算中的比率。如果您希望使用Floor Reflections，请将其设置为 100%，并使用输出参数中的视差校正。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Controls
  - ZH: 高级控制
  - [ ] OK    Fix: 

## `help.inputBasic`

- **`body`**
  - EN: Inputs have a wide variety of settings to account for different situations necessitating realistic sound reinforcement or creative tools for sound design.\n- Input level can be adjusted.\n- Inputs can be delayed or they can try to take into account specific latency (digital processing of wireless transmission or digital effects) and compensate for it to better align the amplification and the acoustic sound.\n- Minimal Latency can be toggled instead of Acoustic Precedence. On the other hand this tries to let the sound out through the system as soon as possible. The system scans this input's feeds to the outputs for lowest delay and subtracts it from all delays and bypasses additional Haas effect. Here the idea would be to beat the acoustic sound on stage to try and place a sound in a slightly different position by altering the location first perceived.\n- The location (position and offset) for any input can be given in Cartesian, Cylindrical or Spherical coordinates independently from the stage shape or other channels.\n- The position can be constrained to the dimensions of the stage in Cartesian coordinates or to a specific distance range in polar coordinates.\n- Flip will take symmetrical position for the given coordinate around the origin point.\n- The joystick and vertical slider allow relative control of the position.\n- Inputs can be assigned to a cluster to group them for coordinated movements.
  - ZH: 输入具有多种设置，以适应需要逼真扩声或声音设计创意工具的不同情况。\n- 输入电平可以调整。\n- 输入可以延迟，或可以尝试考虑特定延迟（无线传输或数字效果的数字处理）并进行补偿，以更好地对齐放大和声学声音。\n- 可以启用Minimal Latency来代替Acoustic Precedence。这会尝试尽可能快地通过系统输出声音。系统扫描此输入到输出的发送以获取最低延迟，并从所有延迟中减去它，同时绕过额外的Haas效应。\n- 位置（位置和偏移）可以用直角坐标、圆柱坐标或球坐标给出，与舞台形状或其他通道无关。\n- 位置可以在直角坐标中约束到舞台尺寸，或在极坐标中约束到特定距离范围。\n- 翻转将在原点周围取给定坐标的对称位置。\n- 操纵杆和垂直滑块允许相对位置控制。\n- 输入可以分配到群组以进行协调运动。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Inputs Basic Parameters
  - ZH: 输入基本参数
  - [ ] OK    Fix: 

## `help.inputEffectSends`

- **`body`**
  - EN: This input's sends into the effect channels, one strip per effect: the same cells as the Effects Matrix of the Effects tab, seen from the input.\nThe fader sets the send level (-92 to 0 dB), a click on the value below it lets you type it, and the button switches the send on or off without touching the level, so a send can be muted and brought back at the level it had. The two buttons above switch every send of this input at once.\nAn effect this input feeds is an entry point of its bunch. What the effect does next - its chain, its position on stage and its sends into other effects - is set on the Effects tab.
  - ZH: 此输入到各效果通道的发送，每个效果一条通道条：与 Effects 选项卡的 Effects Matrix相同的单元格，从输入的角度查看。\n推子设置发送电平（-92 至 0 dB），点击下方的数值可直接输入，按钮在不触碰电平的情况下开关发送，因此可以将发送静音后再以原来的电平恢复。上方的两个按钮一次切换此输入的全部发送。\n此输入所馈送的效果是其组的入口。效果接下来的处理（其链路、在舞台上的位置以及到其他效果的发送）在 Effects 选项卡中设置。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effect Sends
  - ZH: 效果发送
  - [ ] OK    Fix: 

## `help.inputHF`

- **`body`**
  - EN: When talking away, the timbre of a voice will sound less bright. Reproducing this was the initial goal here even though we usually want to have support for voices when not addressing the audience or in bi-frontal configurations. This can be put to good use for creative effects such as having a brighter reverb on a dampened direct sound.\nThe orientation of the input in azimuth and in pitch can be set as well as the angle where the high frequencies will not be filtered.\nThe HF Shelf will set the maximum attenuation in the back of the input. There is a smooth fade (like a cosine curve) from full brightness in front to damped at the rear.
  - ZH: 当说话者转身时，声音的音色会变得不那么明亮。再现这一点是这里的最初目标，尽管我们通常希望在不面向观众或双面配置中为声音提供支持。这可以用于创意效果，如在衰减的直达声上有更明亮的混响。\n输入的方位角和俯仰角方向可以设置，以及高频不被过滤的角度。\nHF Shelf将设置输入背面的最大衰减。从前面的完全明亮到后面的衰减有一个平滑的渐变（如余弦曲线）。
  - [ ] OK    Fix: 

- **`title`**
  - EN: High Frequency Directivity
  - ZH: 高频指向性
  - [ ] OK    Fix: 

## `help.inputLevel`

- **`body`**
  - EN: There are two level attenuation models. One where the level decreases with the distance by a given ratio in dB/m. Otherwise the level is halved each time the distance doubles. This might be more realistic, but it may be too loud close to the source or not give enough focus. The former may be less physically accurate, it offers usually better control to have a more even and stable mix.
  - ZH: 有两种电平衰减模型。一种是电平随距离按给定的dB/m比率降低。另一种是距离每翻倍电平减半。后者可能更逼真，但在声源附近可能太响或不能提供足够的聚焦。前者物理上可能不太精确，但通常能提供更好的控制，使混音更均匀稳定。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Level Adjustments
  - ZH: 电平调整
  - [ ] OK    Fix: 

## `help.inputMutes`

- **`body`**
  - EN: You can set for each output array a specific attenuation for the selected input.\nYou can mute each send to any output individually. There are macros to speed up the process.
  - ZH: 阵列衰减和输出静音\n\n您可以为每个输出阵列设置所选输入的特定衰减。\n您可以单独静音到任何输出的每个发送。有宏可以加速这个过程。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Array Attenuation and Output Mutes
  - ZH: Array Attenuation and Output Mutes
  - [ ] OK    Fix: 

## `help.lfo`

- **`body`**
  - EN: Input position can be automated. The LFO can control X, Y and Z position coordinates individually as well as the rotation of HF directivity (gyrophone).\nAdjust the global period and phase for the LFO.\nFor X, Y and Z coordinates select a shape, amplitude, rate and phase as desired. A circle in the XY plane would have sine for shape for X and for Y and an offset of ±90° between the two. A square would be the same but with keystone shapes.\nInput position can be moved while the LFO is running.
  - ZH: 输入位置可以自动化。LFO可以单独控制X、Y、Z坐标以及HF指向性的旋转（陀螺仪）。\n调整LFO的全局周期和相位。\n为X、Y、Z分别选择波形、幅度、速率和相位。XY平面的圆形运动使用正弦波形，X和Y之间偏移±90°。正方形使用梯形波形。\nLFO运行时可以移动输入位置。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Input LFO
  - ZH: 输入LFO
  - [ ] OK    Fix: 

## `help.liveSource`

- **`body`**
  - EN: A loud source on stage may not need much reinforcement through the nearby speakers. Imagine an opera singer near the edge of the stage. Normally the level distribution would make the level louder near the input position. But if it is already loud enough we should be able to not over-amplify it. This function manages this.\nThe radius and shape describe how to attenuate the level for a specific source for speakers within the radius of influence of this input. There are various shapes: a V shaped linear effect; a U shape for fast decrease within the radius; a tight V effect or a mix of the previous (sine).\nThe attenuation can be constant or level dependent like a local compression reacting to transients and to average RMS level.
  - ZH: 现场声源抑制器\n\n舞台上的大音量声源可能不需要通过附近的扬声器进行增强。想象一位靠近舞台边缘的歌剧歌手。通常电平分配会使输入位置附近的电平更大。但如果已经足够大，我们就不应该过度放大。此功能管理这一点。\n半径和形状描述了如何为此输入影响半径内的扬声器衰减电平。有多种形状：V形线性效果；U形用于快速衰减；窄V形或前述的混合（正弦）。\n衰减可以是恒定的，也可以是电平依赖的，类似于对瞬态和平均RMS电平做出反应的本地压缩。
  - [ ] OK    Fix: 

- **`legendAttenuation`**
  - EN: attenuation
  - ZH: 衰减
  - [ ] OK    Fix: 

- **`legendLinear`**
  - EN: linear
  - ZH: 线性
  - [ ] OK    Fix: 

- **`legendLog`**
  - EN: log
  - ZH: 对数
  - [ ] OK    Fix: 

- **`legendMaxAttenuation`**
  - EN: maximum attenuation
  - ZH: 最大衰减
  - [ ] OK    Fix: 

- **`legendNoAttenuation`**
  - EN: no attenuation
  - ZH: 无衰减
  - [ ] OK    Fix: 

- **`legendPosition`**
  - EN: position of the source
  - ZH: 声源位置
  - [ ] OK    Fix: 

- **`legendRadius`**
  - EN: radius
  - ZH: 半径
  - [ ] OK    Fix: 

- **`legendSine`**
  - EN: sine
  - ZH: 正弦
  - [ ] OK    Fix: 

- **`legendSquare`**
  - EN: square x²
  - ZH: 平方 x²
  - [ ] OK    Fix: 

- **`title`**
  - EN: Live Source Tamer
  - ZH: Live Source Tamer
  - [ ] OK    Fix: 

## `help.map`

- **`body`**
  - EN: - A left click on an input or a cluster will allow to move it by dragging it. A single finger touch will do the same.\n- A left click with the shift key pressed will add or remove inputs to the selection. A double tap and drag will act the same way.\n- A left click drag will draw a selection rectangle to select multiple inputs and clusters at the same time.\n- A left double-click or tap will reset the position offset of the input.\n- A long left click or press (0.7 to 1.2 s) with no movement will switch to the input tab with the focus on the selected input on release. Moving away cancels it even if you come back, and it is ignored for 3 s after moving or editing a marker.\n- A left click away from any input will clear the selection.\n- A right click and drag will pan the view of the map. A two finger drag with no selected input or cluster will do the same if your operating system supports multitouch.\n- The mouse wheel will zoom in and out. A two finger pinch with no selected input or cluster will also zoom in and out.\n- With stereo inputs selected the mouse wheel turns their image axis instead of zooming: 5° per notch, 1° with Shift held. Hold Ctrl/Cmd to zoom as usual.\n- A middle click will reset the view to fit the stage on the map display. There is also a dedicated set of buttons to reset the view to fit all inputs and to fit the stage respectively.\n- Selected inputs and clusters can also be moved with the arrow keys for X and Y and with the PageUp and PageDown keys for height. Hardware controllers can be used too.\n- When an input is touched, a second finger nearby can rotate the input directivity and adjust the height by pinching if your operating system allows multitouch interaction.\n- When a cluster is touched, a second finger nearby can rotate the cluster and scale it by pinching.\n- When a stereo input is touched, holding Shift makes the second finger act on the stereo image instead: rotating changes the image axis and pinching changes the width.\n- The button under the levels toggle suspends every second-finger edit on inputs and clusters. Pan, zoom and reverb pair mirroring keep working. It is not saved.\n- With a Space Mouse, holding Shift while a stereo input is selected makes the twist change the image axis and the pull/push change the width, both the same way round as the second finger: pull up to spread, push down to narrow. Shift with XY still moves the input.\n- Pressing L with stereo inputs selected locks or unlocks their image orientation. Locked, the pair spreads house left/right turned by the Axis value alone and no longer follows the source around the origin.\n- Inputs, output arrays and the reverb nodes can be hidden on the map.\n- Inputs can also be locked to prevent selecting and moving them on the map. They will still be moved by clusters, network commands, tracking and hardware controllers.\n- All reverb nodes can be moved on the map if this is enabled on the reverb tab. Holding the Ctrl/Cmd key will move each pair of reverb nodes in symmetry.\n- Inputs with offsets, LFO or with speed regulation will have a temporary position marker. But the point of interaction will remain the normal marker.\n- The Live Source Tamer radius will be displayed around input when activated.\n- There is a toggle to display the audio level for the inputs and outputs on the map tab, that's active when the audio processing is running.\n- The Edit Shapes button opens the drawing tools: lines, polygons, rectangles, ellipses and freehand outlines, each with a colour, width, dashes and a label. They are visual aids only, saved with the system configuration and shown on the remote tablet. Shapes copy to and from the gradient maps in place; an open line is closed with a straight edge there.
  - ZH: - 左键点击输入或集群可拖动移动。\n- Shift+左键点击可添加或移除选择中的输入。\n- 左键拖动绘制选择矩形。\n- 双击重置位置偏移。\n- 长按（0.7至1.2秒）无移动，松开后将切换到所选输入的标签页。一旦移开即取消，即使移回也不恢复。移动或编辑标记后3秒内忽略长按。\n- 点击输入以外的区域清除选择。\n- 右键拖动平移地图视图。两指拖动也可以。\n- 滚轮缩放。两指捏合也可以。\n- 选中立体声输入时，滚轮转动其声像轴而不是缩放：每格5°，按住Shift为1°。按住Ctrl/Cmd可照常缩放。\n- 中键点击重置视图。\n- 方向键移动X/Y，PageUp/Down调整高度。\n- 第二根手指可以旋转指向性和调整高度。\n- 集群上的第二根手指可以旋转和缩放。\n- 触摸立体声输入时，按住Shift可让第二根手指操作立体声像：旋转改变声像轴，捏合改变宽度。\n- 显示音频电平的开关下方有一个按钮，可暂停输入和集群上的所有第二根手指编辑。地图平移、缩放和混响节点对的对称移动仍然有效。此设置不会保存。\n- 使用Space Mouse时，选中立体声输入并按住Shift，扭转改变声像轴，上提/按压改变宽度（与第二根手指方向一致：上提展宽，按压收窄）。Shift加XY仍然移动输入。\n- 选中立体声输入后按L可锁定或解锁其声像朝向。锁定后，声像对沿观众席左右展开，仅按轴数值旋转，不再随声源绕原点转动。\n- 输入、输出阵列和混响节点可以隐藏。\n- 输入可以锁定以防止选择和移动。\n- 混响节点可以移动。Ctrl/Cmd对称移动节点对。\n- 启用时显示Live Source Tamer半径。\n- 可以在地图上显示音频电平。\n- Edit Shapes 按钮打开绘图工具：线条、多边形、矩形、椭圆和手绘轮廓，每个都可设置颜色、线宽、虚线和标签。它们仅作视觉辅助，随系统配置保存，并显示在远程平板上。形状可以原位复制到渐变图或从渐变图复制；开放线条在那里会以直线闭合。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Map
  - ZH: 地图
  - [ ] OK    Fix: 

## `help.mcp`

- **`body`**
  - EN: The MCP server lets an AI assistant (Claude Desktop, Claude Code, ChatGPT with custom connectors) read and write the parameters of this WFS-DIY session over a local network connection.\n\nWhat the AI can do:\n• Read live state: channel counts, names, positions, attenuations, EQs, snapshots, clusters, the full parameter surface.\n• Move sources, rename channels, set cluster assignments, adjust the array layout, place outputs and reverbs.\n• Run guided workflows (system tuning walkthroughs, troubleshooting localization, snapshot management) via prepared prompt templates.\n\nOperator controls on this row:\n• AI: ON / OFF — master switch. When OFF every AI tool call is refused; when ON the AI works under the rules below.\n• AI critical actions: blocked / ALLOWED — the destructive actions (deleting snapshots, resetting DSP, changing channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.\n• Open AI History — scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.\n• The MCP URL button copies the server URL to the clipboard for AI clients that take a URL directly.\n\nOperator awareness:\n• Every AI action is recorded with origin tags. The AI History window shows the full timeline; per-row × reverses an action with its dependents.\n• If you manually adjust a parameter the AI just moved, the AI is notified and will not blindly retry. You always have the last word.\n• The Cmd/Ctrl+Alt+Z and Cmd/Ctrl+Alt+Y shortcuts undo and redo the last AI change without affecting your manual edits (which use plain Ctrl+Z as usual).\n\nTo add this server to Claude Desktop:\n  1. Open Settings → Developer → Edit Config.\n  2. Paste the JSON snippet below into claude_desktop_config.json (merge into the existing mcpServers block if you already have one).\n  3. Restart Claude Desktop. The server appears as 'wfs-diy' in the tools menu.\n\nTo add to Claude Code, run:\n  claude mcp add wfs-diy <url> -t http\n\nThe URL changes if you switch network interface or if the server falls back to a different port. The URL button on this row always reflects the live URL.
  - ZH: AI / MCP 服务器\n\nMCP Server允许 AI 助手 (Claude Desktop、Claude Code、带有自定义连接器的 ChatGPT) 通过本地网络连接读取和写入此 WFS-DIY 会话的参数。\n\nAI 可以做的事情:\n• 读取实时状态: 通道数、名称、位置、衰减、EQ、快照、集群、整个参数表面。\n• 移动声源、重命名通道、设置集群分配、调整阵列布局、放置输出和混响。\n• 通过预先准备的提示模板运行引导工作流 (系统调音、定位故障排查、快照管理)。\n\n此行的操作员控制:\n• AI: ON / OFF — 主开关。OFF 时拒绝每个 AI 工具调用; ON 时 AI 按照下面的规则工作。\n• AI 关键操作: 已阻止 / 已允许 — 破坏性操作 (删除快照、重置 DSP、更改通道数) 默认被阻止。点击允许 5 分钟; 红色填充随窗口到期消失，然后自动重新阻止。\n• 打开 AI 历史 — 每个最近 AI 更改的可滚动时间线。\n• MCP URL 按钮将服务器 URL 复制到剪贴板，供直接接受 URL 的 AI 客户端使用。\n\n操作员意识:\n• 每个 AI 操作都带有来源标签记录。AI 历史窗口显示完整时间线; 每行的 × 撤销操作及其依赖项。\n• 如果您手动调整了 AI 刚刚移动的参数，AI 会被通知，不会盲目重试。您始终拥有最终决定权。\n• Cmd/Ctrl+Alt+Z 和 Cmd/Ctrl+Alt+Y 快捷键撤销和重做最后的 AI 更改，不影响您的手动编辑 (使用普通 Ctrl+Z)。\n\n要将此服务器添加到 Claude Desktop:\n  1. 打开设置 → 开发者 → 编辑配置。\n  2. 将下面的 JSON 片段粘贴到 claude_desktop_config.json (如果已经有 mcpServers 块，请合并)。\n  3. 重新启动 Claude Desktop。服务器在工具菜单中显示为 'wfs-diy'。\n\n要添加到 Claude Code，运行:\n  claude mcp add wfs-diy <url> -t http\n\n如果切换Network Interface或服务器回退到不同端口，URL 会更改。此行的 URL 按钮始终反映实时 URL。
  - [ ] OK    Fix: 

- **`copyButton`**
  - EN: Copy Config
  - ZH: 复制配置
  - [ ] OK    Fix: 

- **`copyConfirm`**
  - EN: MCP config JSON copied to clipboard
  - ZH: MCP 配置 JSON 已复制到剪贴板
  - [ ] OK    Fix: 

- **`title`**
  - EN: AI / MCP Server
  - ZH: AI / MCP Server
  - [ ] OK    Fix: 

## `help.network`

- **`body`**
  - EN: The system can communicate through several network protocols, (UDP or TCP) using OSC. OSC query can be enabled to allow the clients to discover the possible OSC paths and subscribe to some parameter updates.\nThe IP of the local machine corresponding to the selected network interface is shown. The incoming TCP and UDP ports as well as the OSC Query port.\nThere are a few specialised OSC clients such as:\n- Remote for the Android application for multitouch operation and for remote control.\n- QLab that can send data and that can also be programmed directly from the application.\n- ADM-OSC for control from consoles and DAW (see specific help).\nThe data can be filtered to only allow the data from the recorded IP addresses or to allow any client sending on the correct ports.\nThere is a Log window to see what data comes in or out, filter by the type of protocol, client and so on.\nThere is also a locator function to find a lost remote Android tablet. It will flash and sound the alarm on the missing device.
  - ZH: 系统可以通过多种网络协议（UDP或TCP）使用OSC进行通信。可以启用OSC Query让客户端发现可用的OSC路径并订阅参数更新。\n显示与所选网络接口对应的本地机器IP。传入TCP和UDP端口以及OSC Query端口。\n有几个专用OSC客户端：\n- Remote：用于多点触控操作和远程控制的Android应用程序。\n- QLab：可以发送数据，也可以直接从应用程序编程。\n- ADM-OSC：从调音台和DAW控制（参见专用帮助）。\n数据可以过滤。日志窗口显示进出数据。\n还有一个定位功能用于查找丢失的Android平板电脑。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Network
  - ZH: 网络
  - [ ] OK    Fix: 

## `help.outputAdvanced`

- **`body`**
  - EN: There are a few parameters to help you adjust to the acoustic sound.\nMost of these parameters are set for whole arrays unless the propagation mode is switched to off for this output in the array. Relative change can also be selected after a specific setting.\n- Orientation and On/Off Angles define what inputs each speaker will amplify. By default the speakers are pointing to the audience, away from the stage. Inputs in the green sector will be amplified, but not the ones in front of the speaker, in the red sector. There is a fade between both sectors. For sub-bass speakers which usually come in limited numbers and locations, opening all the way to the maximum will allow you to have all inputs possibly picked up by the subwoofers.\n- HF Damping simulates the loss of high frequency with distance. Speakers close to the listeners can have more than speakers away from the stage and the listeners.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied. Again for Sub-bass in case you only have two and don't want to lose too much level or have hot-spots it may be wise to lower this setting to 50%.\n- Minimal Latency allows or excludes this speaker from Minimal Latency processing. When allowed, the output is scanned for the smallest calculated delay and, once the setting is engaged on an input, the delay for that input through this speaker is reduced.\n- Live Source Attenuation allows or excludes this speaker from the level reduction of nearby inputs that have this setting enabled. This may not be necessary for speakers away from the audience or for sub-bass.\n- Floor Reflections allows or excludes this speaker from the reflections applied to the signal, such as sub-bass and flown arrays...
  - ZH: 有几个参数帮助您调整以适应声学声音。\n这些参数大多为整个阵列设置，除非此输出的传播模式被关闭。特定设置后也可以选择相对变化。\n- 方向和On/Off角度定义每个扬声器将放大哪些输入。默认情况下扬声器面向观众，背对舞台。绿色扇区中的输入将被放大，但扬声器前方红色扇区中的不会。两个扇区之间有渐变。对于低音炮，完全打开到最大将允许所有输入被包含。\n- HF阻尼模拟距离造成的高频损失。\n- Distance attenuation百分比定义应用多少计算的衰减。对于低音炮，降到50%可能是明智的。\n- Minimal Latency启用扫描最小计算延迟。\n- Live Source衰减启用附近输入的电平降低。\n- Floor Reflections切换是否将反射应用于此输出的信号，如低音炮和飞行阵列...
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Parameters
  - ZH: 高级参数
  - [ ] OK    Fix: 

## `help.outputs`

- **`body`**
  - EN: The design of the WFS system has to do with the right choice of equipment and their position. Here is a guide to help you with the design and the tuning of your arrays.\nAn array is a line (straight or curved) of speakers. This is one of the most important concepts in WFS adapted to sound reinforcement and for creative sound design.\nA rule of thumb would be that each listener should hear three speakers of an array to have enough psycho-acoustic cues to feel the direction each sound is coming from. There will be a sweet spot to find between the distance between the speakers and the listeners, their spacing and coverage angle. This is especially true for short range arrays, a.k.a front fills. Speakers with a 120° coverage angle can be spaced by the same distance between the array and the first row of listeners. The number of speakers also depends on the sound pressure level. When placed as a flown array, trapezoidal/asymmetric horns with wide coverage angle (120°) below axis and narrow coverage (60°) on axis will give good coverage for seat rows a bit too far from the ground array and will have enough throw to reach 20m or 30m away while avoiding the walls of the venue where they would create reflections that give away the position of the speakers to the ears of the listeners. Most of the time for larger venues coaxial (elliptical or conical horns) have not enough reach and require one or more delay lines. They are more suited for smaller venues with few rows of seats.\nThe positioning of the speakers in the system can be done through the 'Wizard of OutZ' and the editable presets it has.
  - ZH: WFS系统的设计涉及正确选择设备及其定位。这是帮助您进行阵列设计和调谐的指南。\n阵列是一条（直线或弯曲的）扬声器线。这是WFS中最重要的概念之一。\n经验法则是每个听众应该听到阵列的三个扬声器，以获得足够的心理声学线索来感知每个声音的方向。扬声器与听众的距离、间距和覆盖角度之间存在最佳点。120°覆盖角的扬声器可以按阵列与第一排之间的相同距离间隔。数量还取决于声压级。作为飞行阵列，轴下宽角(120°)、轴上窄角(60°)的梯形/非对称号角将提供良好的覆盖和20-30m的到达距离，同时避免墙壁反射。同轴扬声器通常对大型场所没有足够的到达距离，需要延迟线。\n定位可以通过'Wizard of OutZ'及其可编辑预设完成。
  - [ ] OK    Fix: 

- **`title`**
  - EN: WFS Array Design
  - ZH: WFS阵列设计
  - [ ] OK    Fix: 

## `help.overview`

- **`body`**
  - EN: This WFS spatial sound processor aims to be a tool for natural sound reinforcement and also a creative tool opening new avenues for writing sound in space.\nSome parameters are straightforward: place sound (Map, Tracking, Speed Limiting, Gradient Maps...), work its shape (Attenuation Profile) and its acoustic presence (Directivity, Floor Reflections), give it a one-off motion (AutomOtion) or a repetitive movement (L.F.O). In some cases amplification should be limited around loud sources on stage (Live Source Tamer). All of these functionalities can be stored and recalled internally or with the help of QLab. On the other side the system allows real-time interaction to trigger and move samples, move large clusters of inputs manually or thanks to easily recallable LFO presets.
  - ZH: 这款WFS空间声音处理器旨在成为自然扩声的工具，同时也是一个创意工具，为空间中的声音书写开辟新途径。\n一些参数很直观：放置声音（地图、追踪、速度限制、渐变地图...），塑造其形状（衰减曲线）和声学存在感（指向性、Floor Reflections），赋予其一次性运动（AutomOtion）或重复运动（L.F.O）。在某些情况下应限制舞台上大声源周围的放大（Live Source Tamer）。所有这些功能都可以在内部或借助QLab存储和调用。此外系统允许实时交互来触发和移动采样，手动或通过易于调用的LFO预设来移动大型输入群组。
  - [ ] OK    Fix: 

- **`dontShow`**
  - EN: Don't show this again
  - ZH: 不再显示
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Overview
  - ZH: 系统概览
  - [ ] OK    Fix: 

## `help.parallax`

- **`body`**
  - EN: Each speaker points more or less clearly at a listener. To calculate the delay for an input for each speaker, let's consider the distance from the input to this listener, we can also calculate the distance the sound from the speaker to this listener. To match the time of arrival of both we need to apply the difference in the aforementioned distances as a delay for this input and this speaker. This gives greater stability when inputs are moved on stage and especially when they move upstage, away from the edge of the stage. This also can enable the synthesis of floor reflections. This setting can be tuned for finer adjustments, rather than simply measured. Use your ears!
  - ZH: 每个扬声器或多或少地指向一个听众。为了计算每个扬声器的输入延迟，考虑输入到这个听众的距离，我们还可以计算扬声器到这个听众的声音距离。为了匹配两者的到达时间，我们需要将上述距离差作为延迟应用。这在舞台上移动输入时提供更大的稳定性，特别是当它们远离舞台边缘时。这也可以实现地板反射的合成。此设置可以微调，而不是简单地测量。相信您的耳朵！
  - [ ] OK    Fix: 

- **`title`**
  - EN: Parallax Correction
  - ZH: 视差校正
  - [ ] OK    Fix: 

## `help.reverb`

- **`body`**
  - EN: Reverb helps blur the actual reflections of the speakers in the acoustic space. Without some reverb the listener might perceive the sound missing some depth because the reflections of the speakers in the acoustic of the room gives away their positions and all sounds might feel as coming from the plane of the speakers.\nPlace the reverb node according to the number of channels and the geometry of the stage and listening area, and the positions of speakers. If necessary the return position can be offset from the feed position.\nOther parameters are very similar to Outputs' and Inputs'.
  - ZH: 混响有助于模糊扬声器的实际反射。\n根据通道数和舞台形状放置混响节点。\n其他参数与输出和输入类似。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb
  - ZH: 混响
  - [ ] OK    Fix: 

## `help.reverbAlgo`

- **`body`**
  - EN: There are three built-in reverb types inside this spatial sound processor:\n- SDN (Scattered Delay Network): The sound bounces between every reverb node which act as reflecting surfaces. This reverb algorithm favours an odd number of nodes that should not have too much symmetry. This helps reduce the artifacts of the reverb or any metallic sounding resonance.\n- FDN (Feedback Delay Network): Each reverb node functions as a separate reverb processor with a classical reverb algorithm. Place nodes around the stage and eventually around the audience. Inputs are sent to each node in a similar fashion as with outputs. The return signal from the reverb is then distributed like other inputs to all outputs.\n- IR (Impulse Response): This is a classical convolution reverb. You can load audio samples as impulse responses. Each reverb node can share the same IR or they can have different ones. Place nodes around the stage and eventually around the audience.\nThe node positions can be adjusted directly on the map. The Ctrl/Cmd key will move a reverb node pair in symmetry.
  - ZH: 此空间声音处理器内置三种混响类型：\n- SDN（散射延迟网络）：声音在每个混响节点之间反射，节点充当反射面。该算法适合使用对称性较少的奇数个节点，以减少伪影或金属声共振。\n- FDN（反馈延迟网络）：每个节点作为独立的混响处理器运行，使用经典混响算法。在舞台周围和观众周围放置节点。\n- IR（脉冲响应）：经典卷积混响。可以加载音频样本作为脉冲响应。每个节点可以共享相同的IR或使用不同的IR。\n节点位置可以直接在地图上调整。Ctrl/Cmd键可以对称移动混响节点对。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Algorithms
  - ZH: 混响算法
  - [ ] OK    Fix: 

## `help.reverbFeed`

- **`body`**
  - EN: Pre-processing sending of the input channels to the reverb nodes.\n- Orientation and On/Off Angles define what inputs each reverb node will receive. Inputs in the green sector will be picked-up, but not the ones in front in the red sector. There is a fade between both sectors.\n- HF Damping simulates the loss of high frequency with distance.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied.\n- Minimal Latency toggles whether the output is scanned for the smallest calculated delay and also if the setting once engaged on an input will reduce the delay for that input through this reverb node.\n- Live Source Attenuation toggles the reduction of level of nearby input if they have this setting enabled.
  - ZH: 混响馈送\n\nInput Channels到混响节点的预处理发送。\n- 方向和On/Off角度定义每个节点接收的输入。\n- HF衰减模拟高频随距离的损失。\n- Distance attenuation百分比定义应用的衰减。\n- Minimal Latency切换是否使用最小计算延迟。\n- Live Source衰减切换附近输入的电平降低。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Feed
  - ZH: Reverb Feed
  - [ ] OK    Fix: 

## `help.reverbPostProc`

- **`body`**
  - EN: Includes a 4-band EQ and an Expander that looks at the signal entering the reverb processor to reduce long reverb tails when the inputs are quiet.
  - ZH: 包含4频段EQ和扩展器，监视进入混响处理器的信号，在输入安静时减少长混响尾音。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Post-Processing
  - ZH: 混响后处理
  - [ ] OK    Fix: 

## `help.reverbPreProc`

- **`body`**
  - EN: Includes a 4-band EQ and a Compressor to remove transients which might excite the reverb processor a bit too much.
  - ZH: 包含4频段EQ和压缩器，用于去除可能过度激励混响处理器的瞬态信号。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Pre-Processing
  - ZH: 混响前处理
  - [ ] OK    Fix: 

## `help.reverbReturn`

- **`body`**
  - EN: Post-processing sending to the speakers.\n- Distance Attenuation defines the level drop per meter to the speakers.\n- Common Attenuation will look for the lowest attenuation and keep only a percentage of this level drop and apply this across all other outputs.\n- Mutes and Mute Macros allow to prevent a reverb channel from feeding an output. For instance it may not be necessary to send reverb to sub-bass speakers.
  - ZH: 混响返回\n\n到扬声器的后处理发送。\n- Distance attenuation定义每米的电平下降。\n- 共同衰减保持最低衰减的百分比。\n- 静音防止Reverb Channels馈送到输出。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Return
  - ZH: Reverb Return
  - [ ] OK    Fix: 

## `help.sampler`

- **`body`**
  - EN: The sampler allows to trigger samples and interact with them in real time.\nThe sampler when enabled on a track will replace the live input at all times.\nSeveral samplers can be assigned to different inputs and triggered individually.\nTo use the sampler:\n- Select a Roli Lightpad or a pad on the connected Android Remote app.\n- Add samples to the different tiles in the grid to the left. Adjust their relative starting position and their level and eventually their in and out points. Several samples can be selected using the shift key while clicking.\n- Create sets of samples: selected samples will be added to new sets. Samples can be added or removed after the creation of a set by holding Ctrl/Cmd while clicking on the tiles. Each set can be renamed. Each set can either have a fixed sequence or a random order (round robin, each sample is played once before a new random order is drawn). Each set has an attenuation setting. Each set has a base position applied to the input when selecting the set. It can be moved on the map or using external control. The sample position offset is added to the set position each time a sample is triggered.\n- Press a Roli Lightpad or a pad on the Android app to trigger a sample. The pressure applied to the pad can be mapped to any of the following controls: level, height and high frequency filtering. The sensitivity can be adjusted for each. The movement of the finger on the pad will cause the sound to move. This acts by measuring the deflection from the initial contact point like a joystick. This can be disabled. All sets have their respective settings for the interaction.\nReleasing the pad will stop the triggered sample.\nSampler settings are stored in the input files.\nFor convenience sample tiles and sets can be copied, exported and imported.
  - ZH: 采样器允许触发采样并实时与其交互。\n在轨道上启用时，采样器将始终替代实时输入。\n多个采样器可以分配给不同的输入并单独触发。\n使用采样器：\n- 选择Roli Lightpad或已连接的Android Remote应用中的触控板。\n- 将采样添加到网格中的不同方块。调整相对起始位置、电平以及入/出点。按住Shift键点击可选择多个采样。\n- 创建采样集：选中的采样将被添加到新集中。创建后可按住Ctrl/Cmd点击方块来添加或删除。每个集可以重命名，可设置固定顺序或随机顺序。每个集有衰减设置和基础位置。\n- 按下Lightpad或触控板触发采样。压力可映射到电平、高度和高频滤波。手指移动像操纵杆一样移动声音。\n松开触控板将停止采样。\n采样器设置存储在输入文件中。\n方块和集可以复制、导出和导入。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Sampler
  - ZH: 采样器
  - [ ] OK    Fix: 

## `help.sessionData`

- **`body`**
  - EN: When starting a session select the working folder where the system will place the files and eventual audio files. For new projects create a new folder. When reloading a previous session navigate to the corresponding folder.\nEach section has a separate xml file (System configuration, Network, Outputs, Reverbs, Inputs) and backups. Additionally convolution reverb impulse responses and audio samples will be stored in sub-directories.\nEach section can be stored and recalled individually or as a whole.\nEach section can also export and import files from other projects.
  - ZH: 启动会话时，选择系统将放置文件和音频文件的工作文件夹。对于新项目，创建新文件夹。重新加载之前的会话时，导航到相应的文件夹。\n每个部分都有单独的xml文件（系统配置、网络、输出、混响、输入）和备份。卷积混响脉冲响应和音频样本将存储在子目录中。\n每个部分可以单独或整体存储和调用。\n每个部分也可以从其他项目导出和导入文件。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Session Data
  - ZH: 会话数据
  - [ ] OK    Fix: 

## `help.shortcuts`

- **`body`**
  - EN: *H* opens the help card closest to the pointer.\n*I*, *O* and *R* open the Input, Output and Reverb tabs respectively; for a few seconds afterwards you can type a channel number to select it (confirm with *Enter*).\n*N* opens the Network tab.\n*C* opens the Clusters tab.\n*M* opens the Map tab.\n*L* locks or unlocks the stereo image orientation of the pairs selected on the Map tab.\n*Spacebar* scrolls to the next channel and *Shift+Spacebar* to the previous one in the Input, Output, Reverb and Effects tabs. On the Clusters tab they cycle through the clusters.\n*Ctrl/Cmd* while adjusting a parameter of an output channel that is part of an array adjusts the parameter for the selected channel only, temporarily disabling the propagation to the rest of the array.\n*F1* to *F10* assign inputs to the corresponding cluster in the Input and Map tabs, assign outputs to the corresponding array in the Output tab, and select the corresponding cluster in the Clusters tab. *F11* sets the channel back to Single. On the Effects tab, *F1* to *F8* put the effect in the corresponding link group and *F11* unlinks it; these link groups are separate from the input clusters.\n*Shift* while adjusting a parameter of an input that is part of a cluster adjusts this parameter for the other inputs of the cluster in relative mode: the variation affects all inputs of the cluster, but relative offsets are kept. *Ctrl/Cmd+Shift* changes the parameter in absolute mode: the value becomes identical across all inputs of the cluster.\n*Ctrl/Cmd+Z* undoes the last change; *Ctrl/Cmd+Y* or *Ctrl/Cmd+Shift+Z* redoes it.
  - ZH: *H*：打开离指针最近的帮助卡片。\n*I*、*O*、*R*：分别打开 Inputs（输入）、Outputs（输出）和 Reverb 标签页；随后几秒内可输入通道编号进行选择（按 *Enter* 确认）。\n*N*：打开 Network（网络）标签页。\n*C*：打开 Clusters（集群）标签页。\n*M*：打开 Map（地图）标签页。\n*L*：锁定或解锁在 Map 标签页中选中的声像对的朝向。\n*空格键*：在 Inputs、Outputs、Reverb 和 Effects 标签页中切换到下一个通道，*Shift+空格*切换到上一个通道。在 Clusters 标签页中则循环切换集群。\n*Ctrl/Cmd*：调整属于阵列的输出通道参数时按住，仅调整所选通道，暂时禁用向阵列其余通道的传播。\n*F1* 到 *F10*：在 Inputs 和 Map 标签页中将输入分配到对应的集群，在 Outputs 标签页中将输出分配到对应的阵列，在 Clusters 标签页中选择对应的集群。*F11* 将通道恢复为 Single。在 Effects 标签页中，*F1* 到 *F8* 将效果分配到对应的链接组，*F11* 取消链接；这些链接组与输入集群相互独立。\n*Shift*：调整属于集群的输入参数时按住，以相对模式调整集群中其他输入的该参数：变化作用于集群的所有输入，但保留相对差值。*Ctrl/Cmd+Shift* 以绝对模式更改参数：集群所有输入的该参数值变为相同。\n*Ctrl/Cmd+Z*：撤销最近的更改；*Ctrl/Cmd+Y* 或 *Ctrl/Cmd+Shift+Z* 重做。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Keyboard Shortcuts
  - ZH: 键盘快捷键
  - [ ] OK    Fix: 

## `help.snapshotScope`

- **`body`**
  - EN: Snapshots store input and effect parameters, but can have a scope to be recalled during a performance. They can have between all parameters for all inputs and effects and only one parameter for a single channel. They can be updated and renamed for convenience.\nThe Scope tells the system what data to store or recall. It's the opposite of 'safe' parameters.\nThere are several ways to do this in this application:\n- Record only the needed data in local files. The scope filter is applied when storing the data. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data and a filter in local files. The scope filter is applied when recalling the data. This allows to eventually recall all data not taking into account the scope filter. This may come in handy when a complete configuration should be recalled during rehearsal for example. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data in scope in QLab cues. This should not be used to recall all parameters for large configurations since QLab may stall when recalling so much data.\nThe scope can show and automatically pre-select the parameters that have been manually changed (local UI, hardware controllers, remote Android application). Changed parameters are marked with a yellow mark.\nOne snapshot carries the inputs and the effects channels. The Scope window has an Inputs tab and an Effects tab, one grid per family; on the Effects grid each module of the chain is one row, its bands and taps included. The Inputs tab and the Effects tab show the same snapshot row, so a snapshot stored or recalled from either covers both, and one MIDI note or OSC cue recalls both.
  - ZH: 快照存储输入和效果参数，但可以有一个范围，在演出期间调用。\n范围告诉系统存储或调用哪些数据。\n有几种方法：\n- 仅在本地文件中记录所需数据。过滤器在存储时应用。\n- 在本地文件中记录所有数据和过滤器。过滤器在调用时应用。\n- 在QLab cue中记录所有范围内的数据。不建议用于大型配置。\n范围可以显示并自动预选手动更改的参数。更改的参数用黄色标记。\n一个快照同时包含输入和效果通道。范围窗口有输入和效果两个标签页，每个类别一个网格；在效果网格中，效果链的每个模块占一行，包括其频段和抽头。输入标签页和效果标签页显示同一个快照行，因此从任一处存储或调用的快照都涵盖两者，一个MIDI音符或OSC cue即可同时调用两者。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Snapshots and Scope
  - ZH: 快照和范围
  - [ ] OK    Fix: 

## `help.tracking`

- **`body`**
  - EN: Tracking allows to follow the position in 2D or 3D of actors and musicians. There are several tracking solutions based on UWB (UltraWide Band) tags, 3D camera, computer vision systems and Infra-Red LED's followed by IR sensitive cameras.\nThis application allows you to receive tracking data from several protocols: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nYou can select which protocol you're using and enter its settings. You may also adjust the mapping (offset, scaling and orientation).\nEach input has a toggle to enable tracking, an ID to select which tracking marker it should follow and a smoothing algorithm to reduce jittery movements.
  - ZH: 跟踪允许追踪演员和音乐家的2D或3D位置。有多种跟踪解决方案，包括UWB标签、3D摄像头、计算机视觉系统和红外LED配合IR敏感摄像头。\n此应用程序可以从多种协议接收跟踪数据：OSC、MQTT、PosiStageNet/PSN、RTTrP。\n您可以选择使用的协议并输入其设置。还可以调整映射（偏移、缩放和方向）。\n每个输入都有一个启用跟踪的开关、一个选择跟踪标记的ID和一个减少抖动的平滑算法。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Tracking
  - ZH: 跟踪
  - [ ] OK    Fix: 

## `help.tuning`

- **`body`**
  - EN: System tuning for WFS is different from standard PA tuning. It can proceed as follows:\n- Start with the flown array muted. Set the desired levels for the near-field speakers when listening to them in the first row. Adjust the high frequency shelf attenuation so the near-field speakers are not too bright and draw too much attention.\n- Mute the near-field array and unmute the flown array, find a suitable level towards the back of the house.\n- Unmute both arrays, adjust the delay of the flown array to bring the sound down to the correct height in the lower rows. Adjust the levels, HF shelf/distance ratio and vertical and horizontal parallax for each array to have consistent level wherever your inputs are on stage. This is especially important if your inputs are actors, singers or acoustic music instruments on stage. You may also test adding some Haas effect to delay the whole system if you feel the WFS is too early or adding comb filtering with the acoustic sound.\nYou may follow a different workflow for tuning or go for different cues.
  - ZH: WFS的系统调谐不同于标准PA调谐。可以按以下步骤进行：\n- 从飞行阵列静音开始。在第一排聆听近场扬声器时设置所需的电平。调整高频搁架衰减使近场扬声器不至于太亮。\n- 静音近场阵列并取消飞行阵列的静音，在场地后方找到合适的电平。\n- 取消两个阵列的静音，调整飞行阵列的延迟以在较低的排将声音降到正确的高度。调整每个阵列的电平、HF搁架/距离比以及垂直和水平视差，以在输入位于舞台任何位置时实现一致的电平。\n您可以采用不同的工作流程进行调谐，或针对不同情况采用不同的设置。
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Tuning
  - ZH: 系统调谐
  - [ ] OK    Fix: 

## `inputs.dialogs`

- **`exportConfig`**
  - EN: Export Input Configuration
  - ZH: 导出输入配置
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration
  - ZH: 导入输入配置
  - [ ] OK    Fix: 

- **`selectChannel`**
  - EN: Select Channel
  - ZH: 选择通道
  - [ ] OK    Fix: 

- **`selectColour`**
  - EN: Input Colour
  - ZH: 输入颜色
  - [ ] OK    Fix: 

- **`snapshotIdentity.fixNumbers`**
  - EN: Fix numbers first
  - ZH: 先修正编号
  - [ ] OK    Fix: 

- **`snapshotIdentity.intro`**
  - EN: Snapshot '{name}' was stored when these channels were on other hardware inputs:
  - ZH: 快照“{name}”保存时，这些通道在其他硬件输入上:
  - [ ] OK    Fix: 

- **`snapshotIdentity.noFix`**
  - EN: No one-to-one hardware match was found, so no automatic renumbering is offered. If the rig was re-cabled on purpose, proceed; otherwise cancel and check the channel list.
  - ZH: 未找到一对一的硬件匹配，因此不提供自动重新编号。如果是有意重新布线，请继续；否则请取消并检查通道列表。
  - [ ] OK    Fix: 

- **`snapshotIdentity.proceedNote`**
  - EN: Proceed applies the snapshot by channel number as it is. Cancel leaves everything unchanged.
  - ZH: 继续将按通道编号原样应用快照。取消则不作任何更改。
  - [ ] OK    Fix: 

- **`snapshotIdentity.title`**
  - EN: Snapshot stored under a different patching
  - ZH: 快照保存时的跳线不同
  - [ ] OK    Fix: 

- **`snapshotNameLabel`**
  - EN: Name:
  - ZH: 名称：
  - [ ] OK    Fix: 

- **`snapshotOverwriteWarning`**
  - EN: A snapshot with this name already exists — it will be overwritten.
  - ZH: 已存在同名快照 — 将被覆盖。
  - [ ] OK    Fix: 

- **`storeSnapshotMessage`**
  - EN: Enter a name for the new snapshot:
  - ZH: 请输入新快照的名称：
  - [ ] OK    Fix: 

- **`storeSnapshotTitle`**
  - EN: Store New Snapshot
  - ZH: 保存新快照
  - [ ] OK    Fix: 

- **`trackingConflictCluster`**
  - EN: Input {current} has tracking enabled, but Input {existing} in Cluster {cluster} is already tracked.\n\nOnly one tracked input per cluster is allowed.
  - ZH: 输入 {current} 已启用追踪，但集群 {cluster} 中的输入 {existing} 已被追踪。\n\n每个集群仅允许一个追踪输入。
  - [ ] OK    Fix: 

- **`trackingConflictContinue`**
  - EN: Continue (disable tracking)
  - ZH: 继续（禁用追踪）
  - [ ] OK    Fix: 

- **`trackingConflictSwitch`**
  - EN: Input {existing} in Cluster {cluster} already has tracking enabled.\n\nOnly one tracked input per cluster is allowed.\n\nDo you want to disable tracking on Input {existing} and enable it on Input {to}?
  - ZH: 集群 {cluster} 中的输入 {existing} 已启用追踪。\n\n每个集群仅允许一个追踪输入。\n\n是否禁用输入 {existing} 的追踪并启用输入 {to} 的追踪？
  - [ ] OK    Fix: 

- **`trackingConflictTitle`**
  - EN: Tracking Conflict
  - ZH: 追踪冲突
  - [ ] OK    Fix: 

- **`trackingConflictYes`**
  - EN: Yes, switch tracking
  - ZH: 是，切换追踪
  - [ ] OK    Fix: 

## `inputs.effectSends`

- **`gesture.allOff`**
  - EN: Input Effect Sends All Off
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.allOn`**
  - EN: Input Effect Sends All On
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: One strip per effect: the fader, or a value typed below it, sets this input's send level into the effect, the button switches the send without changing the level.
  - ZH: 每个效果一条通道条：推子或在其下方输入的数值设置此输入到该效果的发送电平，按钮在不改变电平的情况下开关发送。
  - [ ] OK    Fix: 

- **`none`**
  - EN: No effect channels. Set an Effects Channels count on System Config.
  - ZH: 没有效果通道。请在 System Config 中设置 Effects Channels 的数量。
  - [ ] OK    Fix: 

## `inputs.gradientMap`

- **`help.blackValue`**
  - EN: Parameter value mapped to black (0.00–1.00)
  - ZH: 映射到黑色的参数值（0.00–1.00）
  - [ ] OK    Fix: 

- **`help.blur`**
  - EN: Edge blur in meters
  - ZH: 边缘模糊（米）
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes, or the whole layer when nothing is selected (Ctrl/Cmd+C). Shapes can be pasted on the Map tab too, at the same position.
  - ZH: 复制所选形状，未选择时复制整个图层（Ctrl/Cmd+C）。形状也可以原位粘贴到 Map 标签页。
  - [ ] OK    Fix: 

- **`help.curve`**
  - EN: Gamma curve (-1 to 1, 0 = linear)
  - ZH: 伽马曲线（-1到1，0 = 线性）
  - [ ] OK    Fix: 

- **`help.ellipseTool`**
  - EN: Draw ellipse
  - ZH: 绘制椭圆
  - [ ] OK    Fix: 

- **`help.fillTool`**
  - EN: Apply uniform fill to shape
  - ZH: 对形状应用均匀填充
  - [ ] OK    Fix: 

- **`help.fillValue`**
  - EN: Fill brightness (0 = black, 1 = white)
  - ZH: 填充亮度（0 = 黑色，1 = 白色）
  - [ ] OK    Fix: 

- **`help.layerEnable`**
  - EN: Enable/disable layer (affects output and OSC)
  - ZH: 启用/禁用图层（影响输出和OSC）
  - [ ] OK    Fix: 

- **`help.layerSelect`**
  - EN: Select this layer for editing
  - ZH: 选择此图层进行编辑
  - [ ] OK    Fix: 

- **`help.layerVisible`**
  - EN: Show/hide layer preview on canvas
  - ZH: 在画布上显示/隐藏图层预览
  - [ ] OK    Fix: 

- **`help.linGradTool`**
  - EN: Apply linear gradient to shape
  - ZH: 对形状应用线性渐变
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes or a layer from the clipboard (Ctrl/Cmd+V). Shapes copied on the Map tab land in place; an open line is closed with a straight edge.
  - ZH: 从剪贴板粘贴形状或图层（Ctrl/Cmd+V）。在 Map 标签页复制的形状保持原位，开放线条以直线闭合。
  - [ ] OK    Fix: 

- **`help.polygonTool`**
  - EN: Draw polygon (double-click to close)
  - ZH: 绘制多边形（双击关闭）
  - [ ] OK    Fix: 

- **`help.radGradTool`**
  - EN: Apply radial gradient to shape
  - ZH: 对形状应用径向渐变
  - [ ] OK    Fix: 

- **`help.rectTool`**
  - EN: Draw rectangle
  - ZH: 绘制矩形
  - [ ] OK    Fix: 

- **`help.selectTool`**
  - EN: Select and move shapes
  - ZH: 选择和移动形状
  - [ ] OK    Fix: 

- **`help.shapeBackward`**
  - EN: Move selected shape(s) one step back, under the next shape (Page Down)
  - ZH: 将选中的形状下移一层（Page Down）
  - [ ] OK    Fix: 

- **`help.shapeDelete`**
  - EN: Delete selected shape(s)
  - ZH: 删除选中的形状
  - [ ] OK    Fix: 

- **`help.shapeEnable`**
  - EN: Enable/disable shape
  - ZH: 启用/禁用形状
  - [ ] OK    Fix: 

- **`help.shapeForward`**
  - EN: Move selected shape(s) one step forward, over the next shape (Page Up)
  - ZH: 将选中的形状上移一层（Page Up）
  - [ ] OK    Fix: 

- **`help.shapeLock`**
  - EN: Lock shape position
  - ZH: 锁定形状位置
  - [ ] OK    Fix: 

- **`help.shapeToBack`**
  - EN: Send selected shape(s) to the back: the top shape covers those below (End; Page Down = one step)
  - ZH: 将选中的形状置于底层（上层形状覆盖下层）（End；Page Down = 下移一层）
  - [ ] OK    Fix: 

- **`help.shapeToFront`**
  - EN: Bring selected shape(s) to the front: the top shape covers those below (Home; Page Up = one step)
  - ZH: 将选中的形状置于顶层（上层形状覆盖下层）（Home；Page Up = 上移一层）
  - [ ] OK    Fix: 

- **`help.whiteValue`**
  - EN: Parameter value mapped to white (0.00–1.00)
  - ZH: 映射到白色的参数值（0.00–1.00）
  - [ ] OK    Fix: 

- **`hints.darkMaxAtten`**
  - EN: Dark = max attenuation | Light = none
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHF`**
  - EN: Dark = max HF shelf | Light = none
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHeight`**
  - EN: Dark = max height | Light = ground
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.polygonClose`**
  - EN: Double-click to close polygon
  - ZH: 双击关闭多边形
  - [ ] OK    Fix: 

- **`hints.whiteMaxAtten`**
  - EN: White = max attenuation | Black = none
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHF`**
  - EN: White = max HF shelf | Black = none
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHeight`**
  - EN: White = max height | Black = ground
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`messages.linesSkipped`**
  - EN: {count} two-point line(s) skipped: a line encloses no area
  - ZH: 已跳过 {count} 条两点线：线条不包围任何区域
  - [ ] OK    Fix: 

- **`warnings.heightRatioZero`**
  - EN: Height Ratio is 0% — increase it for height to take effect
  - ZH: Height Ratio 为 0% — 请增大它以使高度生效
  - [ ] OK    Fix: 

## `inputs.help`

- **`admMapping`**
  - EN: Assign this input to an ADM-OSC mapping for position receive/transmit.
  - ZH: 将此输入分配到ADM-OSC映射，用于位置接收/发送。
  - [ ] OK    Fix: 

- **`arrayAttenDial`**
  - EN: Attenuation for Array {num} (-60 to 0 dB).
  - ZH: 阵列 {num} 的衰减 (-60 至 0 dB)。
  - [ ] OK    Fix: 

- **`attenuationLawButton`**
  - EN: Attenuation Law Model (Linear Decrease of Volume with Distance Between Object and Speaker or Squared).
  - ZH: Attenuation Law模型（对象与扬声器之间随距离线性降低音量）。
  - [ ] OK    Fix: 

- **`attenuationSlider`**
  - EN: Input Channel Attenuation.
  - ZH: 输入通道衰减。
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Input Channel Number and Selection.
  - ZH: 输入通道编号与选择。
  - [ ] OK    Fix: 

- **`clearSnapshotSelection`**
  - EN: Clear the snapshot selection. With no snapshot selected, Edit Scope sets the scope of the next snapshot to be stored.
  - ZH: 取消选择快照。未选择快照时，Edit Scope 设置下一个要存储的快照的范围过滤器。
  - [ ] OK    Fix: 

- **`clusterSelector`**
  - EN: Object is Part of a Cluster.
  - ZH: 对象所属集群。
  - [ ] OK    Fix: 

- **`colourSwatch`**
  - EN: Input Colour: the colour identifying this input on the map, the channel tiles and the patch matrix. Auto derives it from the channel number.
  - ZH: 输入颜色：在地图、通道条和跳线矩阵上标识此输入的颜色。Auto 会根据通道编号生成颜色。
  - [ ] OK    Fix: 

- **`commonAttenDial`**
  - EN: Percentage of the Common Part of the Attenuation for selected Object Relative to All Outputs.
  - ZH: 选定对象相对于所有输出的共同衰减百分比。
  - [ ] OK    Fix: 

- **`constraintDistanceButton`**
  - EN: Limit Position to Distance Range from Origin (for Cylindrical/Spherical modes).
  - ZH: 限制位置在距原点的距离范围内 (用于圆柱/球面模式)。
  - [ ] OK    Fix: 

- **`constraintXButton`**
  - EN: Limit Position to the Bounds of the Stage in Width.
  - ZH: 限制位置在舞台宽度范围内。
  - [ ] OK    Fix: 

- **`constraintYButton`**
  - EN: Limit Position to the Bounds of the Stage in Depth.
  - ZH: 限制位置在舞台深度范围内。
  - [ ] OK    Fix: 

- **`constraintZButton`**
  - EN: Limit Position to the Bounds of the Stage in Height.
  - ZH: 限制位置在舞台高度范围内。
  - [ ] OK    Fix: 

- **`coordModeSelector`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - ZH: 坐标显示模式：笛卡尔坐标 (X/Y/Z)、柱坐标 (半径/方位角/高度) 或球坐标 (半径/方位角/仰角)。
  - [ ] OK    Fix: 

- **`delayLatencySlider`**
  - EN: Input Channel Delay (positive values) or Latency Compensation (negative values).
  - ZH: 输入通道延迟 (正值) 或延迟补偿 (负值)。
  - [ ] OK    Fix: 

- **`deleteSnapshot`**
  - EN: Delete the selected snapshot, with confirmation.
  - ZH: 删除选定的快照（需确认）。
  - [ ] OK    Fix: 

- **`directivitySlider`**
  - EN: How Wide is the Brightness of The Object.
  - ZH: 对象亮度锥的宽度。
  - [ ] OK    Fix: 

- **`distanceAttenDial`**
  - EN: Attenuation per Meter Between Object and Speaker.
  - ZH: 对象与扬声器之间每米衰减量。
  - [ ] OK    Fix: 

- **`distanceMaxEditor`**
  - EN: Maximum Distance from Origin in Meters.
  - ZH: 距原点的最大距离 (米)。
  - [ ] OK    Fix: 

- **`distanceMinEditor`**
  - EN: Minimum Distance from Origin in Meters.
  - ZH: 距原点的最小距离 (米)。
  - [ ] OK    Fix: 

- **`distanceRangeSlider`**
  - EN: Set Minimum and Maximum Distance from Origin.
  - ZH: 设置距原点的最小和最大距离。
  - [ ] OK    Fix: 

- **`distanceRatioDial`**
  - EN: Attenuation Ratio for Squared Model.
  - ZH: 平方模型的衰减比率。
  - [ ] OK    Fix: 

- **`editScope`**
  - EN: Open the Snapshot Scope window for the selected snapshot.
  - ZH: 编辑选定快照的范围过滤器。
  - [ ] OK    Fix: 

- **`effectSendLevel`**
  - EN: Level of this input's send into the effect (-92 to 0 dB). Drag the fader, or click the value to type it; the wheel nudges it.
  - ZH: 此输入到效果的发送电平（-92 至 0 dB）。拖动推子，或点击数值直接输入；滚轮微调。
  - [ ] OK    Fix: 

- **`effectSendToggle`**
  - EN: Switch this input's send into the effect on or off. The level is kept.
  - ZH: 开启或关闭此输入到效果的发送。电平保持不变。
  - [ ] OK    Fix: 

- **`effectSendsAllOff`**
  - EN: Switch this input's send into every effect off.
  - ZH: 关闭此输入到所有效果的发送。
  - [ ] OK    Fix: 

- **`effectSendsAllOn`**
  - EN: Switch this input's send into every effect on.
  - ZH: 开启此输入到所有效果的发送。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Input Configuration to file (with file explorer window).
  - ZH: 将输入配置导出到文件（打开文件浏览器窗口）。
  - [ ] OK    Fix: 

- **`flipXButton`**
  - EN: X will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - ZH: X 将相对于原点对称。键盘微调将反转。
  - [ ] OK    Fix: 

- **`flipYButton`**
  - EN: Y will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - ZH: Y 将相对于原点对称。键盘微调将反转。
  - [ ] OK    Fix: 

- **`flipZButton`**
  - EN: Z will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - ZH: Z 将相对于原点对称。键盘微调将反转。
  - [ ] OK    Fix: 

- **`frActiveButton`**
  - EN: Enable Simulated Floor Reflections for the Object.
  - ZH: 为对象启用模拟Floor Reflections。
  - [ ] OK    Fix: 

- **`frAttenuationSlider`**
  - EN: Attenuation of the Simulated Floor Reflections for the Object.
  - ZH: 对象的模拟Floor Reflections的衰减。
  - [ ] OK    Fix: 

- **`frDiffusionDial`**
  - EN: Diffusion Effect of the Simulated Floor Reflections for the Object.
  - ZH: 对象的模拟Floor Reflections的扩散效果。
  - [ ] OK    Fix: 

- **`frHighShelfActiveButton`**
  - EN: Enable High Shelf Filter for Floor Reflections.
  - ZH: 为Floor Reflections启用High Shelf滤波器。
  - [ ] OK    Fix: 

- **`frHighShelfFreqSlider`**
  - EN: High Shelf Frequency for Floor Reflections.
  - ZH: Floor Reflections的High Shelf频率。
  - [ ] OK    Fix: 

- **`frHighShelfGainSlider`**
  - EN: High Shelf Gain for Floor Reflections.
  - ZH: Floor Reflections的High Shelf增益。
  - [ ] OK    Fix: 

- **`frHighShelfSlopeSlider`**
  - EN: High Shelf Slope for Floor Reflections.
  - ZH: Floor Reflections的High Shelf斜率。
  - [ ] OK    Fix: 

- **`frLowCutActiveButton`**
  - EN: Enable Low Cut Filter for Floor Reflections.
  - ZH: 为Floor Reflections启用Low Cut滤波器。
  - [ ] OK    Fix: 

- **`frLowCutFreqSlider`**
  - EN: Low Cut Frequency for Floor Reflections.
  - ZH: Floor Reflections的Low Cut频率。
  - [ ] OK    Fix: 

- **`heightFactorDial`**
  - EN: Take Elevation of Object into Account Fully, Partially or Not.
  - ZH: 完全、部分或不考虑对象的高度。
  - [ ] OK    Fix: 

- **`hfShelfSlider`**
  - EN: How Much Brightness is lost in the Back of the Object, Out of its Brightness Cone.
  - ZH: 对象后方、亮度锥外损失的亮度量。
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration from file (with file explorer window).
  - ZH: 从文件导入输入配置（打开文件浏览器窗口）。
  - [ ] OK    Fix: 

- **`inputDirectivityDial`**
  - EN: Where is the Object pointing to in the Horizontal Plane.
  - ZH: 对象在水平面上的方向。
  - [ ] OK    Fix: 

- **`jitterSlider`**
  - EN: Sphere of Rapid Movements of the Object.
  - ZH: 对象快速移动的球。
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Object (LFO).
  - ZH: 启用或禁用对象的周期性运动 (LFO)。
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Base Position of the Object.
  - ZH: 相对于对象基础位置的宽度运动幅度。
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Base Position of the Object.
  - ZH: 相对于对象基础位置的深度运动幅度。
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Base Position of the Object.
  - ZH: 相对于对象基础位置的高度运动幅度。
  - [ ] OK    Fix: 

- **`lfoGyrophoneSelector`**
  - EN: Rotation of the Brightness Cone of the Object.
  - ZH: 对象亮度锥的旋转。
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Movement of the Object.
  - ZH: 对象运动的基础周期。
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Phase Offset of the Movement of the Object.
  - ZH: 对象运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Movement of the Object in Width.
  - ZH: 宽度方向上对象运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Movement of the Object in Depth.
  - ZH: 深度方向上对象运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Movement of the Object in Height.
  - ZH: 高度方向上对象运动的相位偏移。
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - ZH: 宽度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - ZH: 深度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - ZH: 高度方向上相对于基础周期的更快或更慢的运动。
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Object in Width.
  - ZH: 宽度方向上对象运动的行为。
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Object in Depth.
  - ZH: 深度方向上对象运动的行为。
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Object in Height.
  - ZH: 高度方向上对象运动的行为。
  - [ ] OK    Fix: 

- **`lsActiveButton`**
  - EN: If You Need to Reduce the Level in Speakers Close to the Object. (eg. Loud Source Present on Stage)
  - ZH: 如果需要降低靠近对象的扬声器的电平 (例如：舞台上有大声音源)。
  - [ ] OK    Fix: 

- **`lsAttenuationSlider`**
  - EN: Constant Attenuation of Speakers Around the Object.
  - ZH: 对象周围扬声器的恒定衰减。
  - [ ] OK    Fix: 

- **`lsPeakEnableButton`**
  - EN: Enable or Disable the Fast (Peak) Compressor for the Live Source Tamer.
  - ZH: 启用或禁用 Live Source Tamer 的快速 (峰值) 压缩器。
  - [ ] OK    Fix: 

- **`lsPeakRatioDial`**
  - EN: Ratio to Apply the Fast Compression for Speakers Around the Object.
  - ZH: 应用于对象周围扬声器的快速压缩比率。
  - [ ] OK    Fix: 

- **`lsPeakThresholdSlider`**
  - EN: Fast Compression Threshold for Speakers Around the Object to Control Transients.
  - ZH: 对象周围扬声器的快速压缩阈值，用于控制瞬态。
  - [ ] OK    Fix: 

- **`lsRadiusSlider`**
  - EN: How Far does the Attenuation Affect The Speakers.
  - ZH: 衰减影响扬声器的距离。
  - [ ] OK    Fix: 

- **`lsShapeSelector`**
  - EN: Profile of the Attenuation Around the Object.
  - ZH: 对象周围的衰减轮廓。
  - [ ] OK    Fix: 

- **`lsSlowEnableButton`**
  - EN: Enable or Disable the Slow Compressor for the Live Source Tamer.
  - ZH: 启用或禁用 Live Source Tamer 的缓慢压缩器。
  - [ ] OK    Fix: 

- **`lsSlowRatioDial`**
  - EN: Ratio to Apply the Slow Compression for Speakers Around the Object.
  - ZH: 应用于对象周围扬声器的缓慢压缩比率。
  - [ ] OK    Fix: 

- **`lsSlowThresholdSlider`**
  - EN: Slow Compression Threshold for Speakers Around the Object to Control Sustained Level.
  - ZH: 对象周围扬声器的缓慢压缩阈值，用于控制持续电平。
  - [ ] OK    Fix: 

- **`mapLockButton`**
  - EN: Prevent Interaction on the Map Tab
  - ZH: 防止在地图标签页上交互。
  - [ ] OK    Fix: 

- **`mapVisibilityButton`**
  - EN: Make Visible or Hide The Selected Input on the Map
  - ZH: 在地图上显示或隐藏选定的输入。
  - [ ] OK    Fix: 

- **`maxSpeedActiveButton`**
  - EN: Enable or Disable Speed Limiting for Object.
  - ZH: 启用或禁用对象的速度限制。
  - [ ] OK    Fix: 

- **`maxSpeedDial`**
  - EN: Maximum Speed Limit for Object.
  - ZH: 对象的最大速度限制。
  - [ ] OK    Fix: 

- **`minimalLatencyButton`**
  - EN: Select between Acoustic Precedence and Minimal Latency for Amplification Precedence.
  - ZH: 在Acoustic Precedence和Minimal Latency之间为放大优先级选择。
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Mute Output {num} for this Object.
  - ZH: 为此对象静音输出 {num}。
  - [ ] OK    Fix: 

- **`muteMacrosSelector`**
  - EN: Mute Macros for Fast Muting and Unmuting of Arrays.
  - ZH: 用于快速静音和取消静音阵列的Mute Macros。
  - [ ] OK    Fix: 

- **`muteReverbSendsButton`**
  - EN: Mute sends from this input to all reverb channels.
  - ZH: 静音从此输入到所有混响通道的发送。
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Input Channel Name (editable).
  - ZH: 显示的输入通道名称（可编辑）。
  - [ ] OK    Fix: 

- **`nudgeHint1`**
  - EN:  Nudge with Left and Right Arrow Keys.
  - ZH:  使用左右箭头键调整。
  - [ ] OK    Fix: 

- **`nudgeHint2`**
  - EN:  Nudge with Up and Down Arrow Keys.
  - ZH:  使用上下箭头键调整。
  - [ ] OK    Fix: 

- **`nudgeHint3`**
  - EN:  Nudge with Page Up and Page Down Keys.
  - ZH:  使用Page Up/Down调整。
  - [ ] OK    Fix: 

- **`offset1`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - ZH: 对象偏移{name}（{unit}）。启用跟踪时自动调整。
  - [ ] OK    Fix: 

- **`offset2`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - ZH: 对象偏移{name}（{unit}）。启用跟踪时自动调整。
  - [ ] OK    Fix: 

- **`offset3`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - ZH: 对象偏移{name}（{unit}）。启用跟踪时自动调整。
  - [ ] OK    Fix: 

- **`otomoAbsRelButton`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - ZH: 选择相对或绝对的位移坐标。
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - ZH: AutomOtion目标坐标显示模式：笛卡尔（X/Y/Z）、柱面（r/θ/Z）或球面（r/θ/φ）。
  - [ ] OK    Fix: 

- **`otomoCurveDial`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - ZH: 将路径向运动方向的左 (负) 或右 (正) 弯曲。
  - [ ] OK    Fix: 

- **`otomoDest1`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ZH: 相对或绝对目标{name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDest2`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ZH: 相对或绝对目标{name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDest3`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ZH: 相对或绝对目标{name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDurationDial`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - ZH: 运动持续时间 (秒，0.1 秒至 1 小时)。
  - [ ] OK    Fix: 

- **`otomoPauseButton`**
  - EN: Pause and Resume the Movement.
  - ZH: 暂停和恢复运动。
  - [ ] OK    Fix: 

- **`otomoPauseResumeAllButton`**
  - EN: Pause or Resume All Active Movements Globally.
  - ZH: 全局暂停或恢复所有活动运动。
  - [ ] OK    Fix: 

- **`otomoResetDial`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - ZH: 设置自动触发的重置电平。
  - [ ] OK    Fix: 

- **`otomoSpeedProfileDial`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - ZH: 运动开始和结束时的恒定速度或渐进加速和减速。
  - [ ] OK    Fix: 

- **`otomoStartButton`**
  - EN: Start the Movement Manually.
  - ZH: 手动启动运动。
  - [ ] OK    Fix: 

- **`otomoStayReturnButton`**
  - EN: At the End of the Movement, should the Source Stay or Return to the Original Position.
  - ZH: 运动结束时，源是停留还是返回原始位置。
  - [ ] OK    Fix: 

- **`otomoStopAllButton`**
  - EN: Stop All Active Movements Globally.
  - ZH: 全局停止所有活动运动。
  - [ ] OK    Fix: 

- **`otomoStopButton`**
  - EN: Stop the Movement.
  - ZH: 停止运动。
  - [ ] OK    Fix: 

- **`otomoThresholdDial`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - ZH: 设置运动自动触发的阈值。
  - [ ] OK    Fix: 

- **`otomoTriggerButton`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - ZH: 手动启动位移或基于音频电平的自动触发。
  - [ ] OK    Fix: 

- **`pathModeButton`**
  - EN: Enable Path Mode to Follow Drawn Movement Paths Instead of Direct Lines.
  - ZH: 启用路径模式以跟随绘制的运动路径而不是直线。
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Object {name} ({unit}).
  - ZH: 对象{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Object {name} ({unit}).
  - ZH: 对象{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Object {name} ({unit}).
  - ZH: 对象{name}（{unit}）。
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Drag to adjust X/Y position in real-time. Returns to center on release.
  - ZH: 拖动调整 X/Y 实时位置。松开后回到中心。
  - [ ] OK    Fix: 

- **`positionZSlider`**
  - EN: Drag to adjust Z (height) position in real-time. Returns to center on release.
  - ZH: 拖动调整 Z（高度）实时位置。松开后回到中心。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Input Configuration from backup file.
  - ZH: 从备份文件重新加载输入配置。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Input Configuration from file.
  - ZH: 从文件重新加载输入配置。
  - [ ] OK    Fix: 

- **`reloadSnapshot`**
  - EN: Reload the selected snapshot (inputs and effects), taking the scope into account.
  - ZH: 按范围过滤器重新加载选定的快照（输入和效果）。
  - [ ] OK    Fix: 

- **`reloadWithoutScope`**
  - EN: Reload the selected snapshot (inputs and effects) without the scope.
  - ZH: 重新加载选定的快照（输入和效果），忽略范围过滤器。
  - [ ] OK    Fix: 

- **`sidelinesActiveButton`**
  - EN: Enable Automatic Muting when Source Approaches Stage Edges. Does Not Apply to Downstage (Front) Edge.
  - ZH: 当源接近舞台边缘时启用自动静音。不适用于前 (观众) 边缘。
  - [ ] OK    Fix: 

- **`sidelinesFringeDial`**
  - EN: Fringe Zone Size in Meters. Outer Half is Full Mute, Inner Half Fades Linearly.
  - ZH: 过渡区大小 (米)。外半部分完全静音，内半部分线性淡出。
  - [ ] OK    Fix: 

- **`snapshotSelector`**
  - EN: Select a snapshot without loading it.
  - ZH: 选择快照但不加载。
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Listen to Binaural Rendering of this channel.
  - ZH: 收听此通道的Binaural渲染。
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - ZH: 单选：一次只听一个输入。多选：可同时听多个输入。
  - [ ] OK    Fix: 

- **`stereoAxisDial`**
  - EN: Rotates the stereo axis, positive counter-clockwise seen from above. 0 = automatic: the pair spreads perpendicular to the line from the origin to the source. Use it to aim a pair sitting at the centre of a circular rig. ±180° swaps left and right. A Space Mouse twist with Shift held, or a Shift + second-finger rotation on the map, changes it too. With Axis Lock on, this becomes an absolute bearing measured from house left/right. The mouse wheel on the map turns it too when the pair is selected.
  - ZH: 旋转立体声轴（从上方看，正值为逆时针）。0 = 自动：立体声对垂直于原点到声源的连线展开。可用于为位于环形阵列中心的立体声对指定朝向。±180° 交换左右。 按住Shift的Space Mouse扭转，或地图上按住Shift的第二根手指旋转，也可以改变它。 启用轴锁定后，它变成以观众席左右为基准的绝对方位。选中该声像对时，地图上的滚轮也可以转动它。
  - [ ] OK    Fix: 

- **`stereoAxisLockButton`**
  - EN: Locks the stereo image orientation: the pair spreads house left/right turned by the Axis value alone, instead of following the line from the origin to the source. Use it when the image has to hold still while the source walks. L on the map toggles it for the selected pairs.
  - ZH: 锁定立体声声像的朝向：声像对不再跟随从原点到声源的连线，而是沿观众席左右展开，仅按轴数值旋转。适合声源移动时声像需要保持不动的情况。在地图上按L可为选中的声像对切换该设置。
  - [ ] OK    Fix: 

- **`stereoWidthDial`**
  - EN: Stereo image width in metres: the physical distance between the pair's left and right legs. The channel position stays the centre of the pair. Behaves the same on straight, curved, circular and side arrays. 0 m collapses the pair to a point source. A Space Mouse push/pull with Shift held, or a Shift + second-finger pinch on the map, changes it too.
  - ZH: 立体声声像宽度（米）：立体声对左右两个分支之间的实际距离。通道位置始终是该对的中心。在直线、弧形、环形和侧向阵列上表现一致。0 m 时该对塌缩为点声源。 按住Shift的Space Mouse按压/上提，或地图上按住Shift的第二根手指捏合，也可以改变它。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Input Configuration to file (with backup).
  - ZH: 将输入配置保存到文件（含备份）。
  - [ ] OK    Fix: 

- **`storeSnapshot`**
  - EN: Store a new snapshot of all the inputs and effects.
  - ZH: 将所有输入和效果的当前参数保存为新快照。
  - [ ] OK    Fix: 

- **`tiltSlider`**
  - EN: Where is the Object pointing to in the Vertical Plane.
  - ZH: 对象在垂直面上的方向。
  - [ ] OK    Fix: 

- **`trackingActiveButton`**
  - EN: Enable or Disable Tracking for Object.
  - ZH: 启用或禁用对象的跟踪。
  - [ ] OK    Fix: 

- **`trackingIdSelector`**
  - EN: Tracker ID for Object.
  - ZH: 对象的跟踪器 ID。
  - [ ] OK    Fix: 

- **`trackingSmoothDial`**
  - EN: Smoothing of Tracking Data for Object.
  - ZH: 对象跟踪数据的平滑度。
  - [ ] OK    Fix: 

- **`updateSnapshot`**
  - EN: Update the selected snapshot, inputs and effects (with backup).
  - ZH: 使用当前的输入和效果参数更新选定的快照（带备份）。
  - [ ] OK    Fix: 

## `inputs.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - ZH: 输入 {channel} 分配到集群 {cluster}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Input configuration loaded from backup.
  - ZH: 已从备份加载输入配置。
  - [ ] OK    Fix: 

- **`clusterEditAbsolute`**
  - EN: Ctrl+Shift edit: copying value to {count} other input(s) of Cluster {cluster}
  - ZH: Ctrl+Shift 编辑：值已复制到集群 {cluster} 的其他 {count} 个输入
  - [ ] OK    Fix: 

- **`clusterEditRelative`**
  - EN: Shift edit: applying relative change to {count} other input(s) of Cluster {cluster}
  - ZH: Shift 编辑：相对更改已应用到集群 {cluster} 的其他 {count} 个输入
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Input configuration exported.
  - ZH: 输入配置已导出。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Input configuration imported.
  - ZH: 输入配置已导入。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Input configuration loaded.
  - ZH: 输入配置已加载。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Input configuration saved.
  - ZH: 输入配置已保存。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ZH: 错误: {error}
  - [ ] OK    Fix: 

- **`midiBindingConflict`**
  - EN: MIDI ch {ch} note {note} is claimed by both '{first}' and '{other}' — '{first}' wins.
  - ZH: MIDI 通道 {ch} 音符 {note} 同时被“{first}”和“{other}”占用 — 以“{first}”为准。
  - [ ] OK    Fix: 

- **`midiBindingNotSaved`**
  - EN: The MIDI note was not saved: OK only keeps the scope for the next new snapshot. Long-press Update Snapshot Scope to save the note.
  - ZH: MIDI 音符未保存：OK 仅将此范围保留给下一个新快照。要保存音符，请长按 Update Snapshot Scope。
  - [ ] OK    Fix: 

- **`midiPortConnected`**
  - EN: MIDI snapshot recall: '{name}' connected.
  - ZH: MIDI 快照调用：“{name}”已连接。
  - [ ] OK    Fix: 

- **`midiPortDisconnected`**
  - EN: MIDI snapshot recall: '{name}' is not connected. It reconnects when it comes back.
  - ZH: MIDI 快照调用：“{name}”未连接。设备恢复后将自动重新连接。
  - [ ] OK    Fix: 

- **`midiPortRefused`**
  - EN: MIDI snapshot recall: '{name}' could not be opened. Another application may be using it. Retrying every 2 s.
  - ZH: MIDI 快照调用：无法打开“{name}”。可能有其他应用程序正在使用它。每 2 秒重试一次。
  - [ ] OK    Fix: 

- **`noSnapshotSelected`**
  - EN: No snapshot selected.
  - ZH: 未选择快照。
  - [ ] OK    Fix: 

- **`scopeConfigured`**
  - EN: Scope configured for next snapshot.
  - ZH: 已为下一个快照配置范围。
  - [ ] OK    Fix: 

- **`scopeSaved`**
  - EN: Snapshot scope saved.
  - ZH: 快照范围已保存。
  - [ ] OK    Fix: 

- **`scopeWindowClosed`**
  - EN: The channels or the project folder have changed: the snapshot scope window was closed and nothing of it was kept.
  - ZH: 通道或项目文件夹已更改：快照范围窗口已关闭，其中的内容未保留。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ZH: 请先在System Config中选择项目文件夹。
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} set to Single
  - ZH: 输入 {channel} 设置为单独
  - [ ] OK    Fix: 

- **`snapshotActionCancelled`**
  - EN: The snapshot button you were holding was cancelled, because the selection changed.
  - ZH: 您按住的快照按钮操作已取消，因为选择已更改。
  - [ ] OK    Fix: 

- **`snapshotDeleted`**
  - EN: Snapshot '{name}' deleted.
  - ZH: 快照 '{name}' 已删除。
  - [ ] OK    Fix: 

- **`snapshotEffectsSkipped`**
  - EN: Snapshot '{name}': {n} effect entries skipped, no effect channel {ids}
  - ZH: 快照“{name}”：跳过 {n} 个效果项，没有效果通道 {ids}
  - [ ] OK    Fix: 

- **`snapshotEntriesSkipped`**
  - EN: Snapshot '{name}' loaded; {n} entries skipped, no channel {numbers}
  - ZH: 快照“{name}”已加载；跳过 {n} 项，没有通道 {numbers}
  - [ ] OK    Fix: 

- **`snapshotLoaded`**
  - EN: Snapshot '{name}' loaded.
  - ZH: 快照 '{name}' 已加载。
  - [ ] OK    Fix: 

- **`snapshotLoadedByMidi`**
  - EN: Snapshot '{name}' recalled by MIDI.
  - ZH: 快照“{name}”已由 MIDI 调用。
  - [ ] OK    Fix: 

- **`snapshotLoadedWithoutScope`**
  - EN: Snapshot '{name}' loaded (without scope).
  - ZH: 快照 '{name}' 已加载（无范围）。
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot '{name}' not found.
  - ZH: 未找到快照“{name}”。
  - [ ] OK    Fix: 

- **`snapshotPatchMismatchApplied`**
  - EN: Snapshot '{name}' applied, but it was stored under a different patching ({n} channel(s) differ) — check the channel list
  - ZH: 快照“{name}”已应用，但其保存时的跳线不同（{n} 个通道不同）— 请检查通道列表
  - [ ] OK    Fix: 

- **`snapshotRecallFailed`**
  - EN: Snapshot '{name}' could not be recalled: {error}
  - ZH: 无法调用快照“{name}”：{error}
  - [ ] OK    Fix: 

- **`snapshotScopeUpdated`**
  - EN: Snapshot '{name}' scope updated.
  - ZH: 快照 '{name}' 的范围已更新。
  - [ ] OK    Fix: 

- **`snapshotStored`**
  - EN: Snapshot '{name}' stored.
  - ZH: 快照 '{name}' 已保存。
  - [ ] OK    Fix: 

- **`snapshotUpdated`**
  - EN: Snapshot '{name}' updated.
  - ZH: 快照 '{name}' 已更新。
  - [ ] OK    Fix: 

- **`trackingDisabled`**
  - EN: Tracking disabled for Input {channel}
  - ZH: 输入 {channel} 的追踪已禁用
  - [ ] OK    Fix: 

- **`trackingSwitched`**
  - EN: Tracking switched from Input {from} to Input {to}
  - ZH: 追踪已从输入 {from} 切换到输入 {to}
  - [ ] OK    Fix: 

## `inputs.warnings`

- **`floorReflections.base`**
  - EN: Floor reflections are enabled for this input but cannot be produced:
  - ZH: 此输入已启用地板反射，但无法产生：
  - [ ] OK    Fix: 

- **`floorReflections.noSpeakers`**
  - EN: no speaker has floor reflections enabled with strictly positive horizontal and vertical parallax (listener head away from and above the speaker).
  - ZH: 没有扬声器启用地板反射，且水平和垂直视差均严格为正（听者头部远离并高于扬声器）。
  - [ ] OK    Fix: 

- **`floorReflections.onFloor`**
  - EN: the source is on the floor — raise it above the floor (Z > 0) for reflections.
  - ZH: 声源位于地板上 — 请将其抬高到地板以上（Z > 0） 才能产生反射。
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: The live-source tamer is enabled for this input, but no speaker has live-source attenuation enabled. Enable it on at least one output for this to take effect.
  - ZH: 此输入已启用现场声源驯服器，但没有任何扬声器启用现场声源衰减。请至少在一个输出上启用它，此设置才会生效。
  - [ ] OK    Fix: 

- **`minimalLatency`**
  - EN: Minimal latency is enabled for this input, but no speaker has minimal latency enabled. Enable it on at least one output for this to take effect.
  - ZH: 此输入已启用最小延时，但没有任何扬声器启用最小延时。请至少在一个输出上启用它，此设置才会生效。
  - [ ] OK    Fix: 

- **`short`**
  - EN: no effect
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

## `levelMeter.effects`

- **`tooltip`**
  - EN: effects engine: last {last} ms | budget {budget} ms | 3s peak {peak} ms | {batches} batch(es) per wake
  - ZH: 效果引擎：最近 {last} ms | 预算 {budget} ms | 3 秒峰值 {peak} ms | 每次唤醒 {batches} 个批次
  - [ ] OK    Fix: 

## `levelMeter.gpuStrip`

- **`inactive`**
  - EN: inactive
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`status`**
  - EN: underruns W:{wu} R:{ru} | depth {wd}/{rd} | latency {wl}/{rl} ms
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms | underruns {under}
  - ZH: 最近 {last} ms | 预算 {budget} ms | 3 秒峰值 {peak} ms | 欠载 {under}
  - [ ] OK    Fix: 

- **`tooltipNoUnderruns`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms
  - ZH: 最近 {last} ms | 预算 {budget} ms | 3 秒峰值 {peak} ms
  - [ ] OK    Fix: 

## `levelMeter.tooltips`

- **`clearSolo`**
  - EN: Disengage all solo toggles
  - ZH: 取消所有独奏
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Display the contribution of the input to all outputs in the Level Meter display (in Single mode) and play binaural render of soloed inputs
  - ZH: 在电平表显示中显示输入对所有输出的贡献（单独模式下）并播放独奏输入的双耳渲染
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - ZH: 单选：一次只听一个输入。多选：可同时听多个输入。
  - [ ] OK    Fix: 

## `map`

- **`detachedMessage`**
  - EN: The map is displayed in a separate window.
  - ZH: 地图正在单独的窗口中显示。
  - [ ] OK    Fix: 

## `map.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - ZH: 输入 {channel} 已分配到集群 {cluster}
  - [ ] OK    Fix: 

- **`assignedClusterMulti`**
  - EN: {count} inputs assigned to Cluster {cluster}
  - ZH: {count} 个输入已分配到集群 {cluster}
  - [ ] OK    Fix: 

- **`clusterBrokenUp`**
  - EN: Cluster {cluster} broken up
  - ZH: 集群 {cluster} 已解散
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} removed from cluster
  - ZH: 输入 {channel} 已从集群中移除
  - [ ] OK    Fix: 

- **`setSingleMulti`**
  - EN: {count} inputs removed from clusters
  - ZH: {count} 个输入已从集群中移除
  - [ ] OK    Fix: 

## `map.shapes`

- **`help.colour`**
  - EN: Outline colour of the selected shapes, or of the next shapes drawn.
  - ZH: 所选形状或接下来绘制的形状的轮廓颜色。
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes (Ctrl/Cmd+C). Pasted on a gradient map, they keep their position.
  - ZH: 复制所选形状（Ctrl/Cmd+C）。粘贴到渐变图时保持原位置。
  - [ ] OK    Fix: 

- **`help.dashed`**
  - EN: Draw the outline dashed.
  - ZH: 以虚线绘制轮廓。
  - [ ] OK    Fix: 

- **`help.delete`**
  - EN: Delete the selected shapes (Delete key).
  - ZH: 删除所选形状（Delete 键）。
  - [ ] OK    Fix: 

- **`help.editPoints`**
  - EN: Drag the points of a line, polygon or rectangle. Double-click a point to remove it, or an edge to add one. Hold Shift to keep the dragged point level or plumb with its neighbour.
  - ZH: 拖动线条、多边形或矩形的点。双击点可删除，双击边可添加点。按住 Shift 可使拖动的点与相邻点保持水平或垂直。
  - [ ] OK    Fix: 

- **`help.ellipse`**
  - EN: Drag to draw an ellipse. Hold Shift for a circle.
  - ZH: 拖动绘制椭圆。按住 Shift 绘制圆形。
  - [ ] OK    Fix: 

- **`help.freehand`**
  - EN: Drag to sketch a line. Finishing near the start closes the shape.
  - ZH: 拖动绘制线条。在起点附近结束会闭合形状。
  - [ ] OK    Fix: 

- **`help.label`**
  - EN: Text shown above the selected shapes. Press Enter to apply.
  - ZH: 显示在所选形状上方的文字。按 Enter 应用。
  - [ ] OK    Fix: 

- **`help.line`**
  - EN: Click to add points; double-click or press Enter to finish. The line stays open. Backspace removes the last point, Escape cancels. Hold Shift for horizontal or vertical segments.
  - ZH: 点击添加点，双击或按 Enter 完成。线条保持开放。Backspace 删除最后一个点，Esc 取消。按住 Shift 绘制水平或垂直线段。
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes (Ctrl/Cmd+V). Shapes from a gradient map land in place; shapes copied on the map are offset by 0.5 m.
  - ZH: 粘贴形状（Ctrl/Cmd+V）。来自渐变图的形状保持原位，在地图上复制的形状偏移 0.5 m。
  - [ ] OK    Fix: 

- **`help.polygon`**
  - EN: Click to add points; click the first point, double-click or press Enter to close the shape. Hold Shift for horizontal or vertical segments.
  - ZH: 点击添加点；点击第一个点、双击或按 Enter 闭合形状。按住 Shift 绘制水平或垂直线段。
  - [ ] OK    Fix: 

- **`help.rectangle`**
  - EN: Drag to draw a rectangle. Hold Shift for a square.
  - ZH: 拖动绘制矩形。按住 Shift 绘制正方形。
  - [ ] OK    Fix: 

- **`help.select`**
  - EN: Select shapes by their outline: drag to move, the corner handles resize (Shift keeps the proportions), the round handle rotates (Shift snaps to 15°). Drag on empty space to select several; Shift+click adds or removes a shape.
  - ZH: 点击轮廓选择形状：拖动可移动，角点手柄可缩放（按住 Shift 保持比例），圆形手柄可旋转（按住 Shift 以 15° 步进）。在空白处拖动可多选，Shift+点击可添加或移除形状。
  - [ ] OK    Fix: 

- **`help.width`**
  - EN: Outline width in screen pixels: the same at every zoom.
  - ZH: 以屏幕像素计的轮廓线宽，任何缩放下都相同。
  - [ ] OK    Fix: 

- **`messages.copied`**
  - EN: {count} shape(s) copied
  - ZH: 已复制 {count} 个形状
  - [ ] OK    Fix: 

- **`messages.limit`**
  - EN: The map holds at most {count} shapes
  - ZH: 地图最多可容纳 {count} 个形状
  - [ ] OK    Fix: 

- **`messages.noPoints`**
  - EN: An ellipse has no points to edit: use Select to resize it
  - ZH: 椭圆没有可编辑的点：请使用 Select 调整大小
  - [ ] OK    Fix: 

## `map.tooltips`

- **`detach`**
  - EN: Detach the map into a separate window for dual-screen setups
  - ZH: 将地图分离到单独窗口以适配双屏设置
  - [ ] OK    Fix: 

- **`editShapes`**
  - EN: Draw outline shapes on the map as visual aids: stage edges, set pieces, zones. Inputs are locked while editing; pan and zoom still work. Saved with the system configuration and shown on the remote tablet.
  - ZH: 在地图上绘制轮廓形状作为视觉辅助：舞台边缘、布景、区域等。编辑时输入被锁定，平移和缩放仍可使用。随系统配置保存，并显示在远程平板上。
  - [ ] OK    Fix: 

- **`fitInputs`**
  - EN: Adjust the zoom and panning to fit all visible inputs on the display
  - ZH: 调整缩放和平移以显示所有可见输入
  - [ ] OK    Fix: 

- **`fitStage`**
  - EN: Adjust the zoom and panning to fit the stage on the display
  - ZH: 调整缩放和平移以显示舞台
  - [ ] OK    Fix: 

- **`levels`**
  - EN: Display the levels for inputs and outputs on the map
  - ZH: 在地图上显示输入和输出的电平
  - [ ] OK    Fix: 

- **`secondaryTouch`**
  - EN: Suspend or restore the second-finger edits: input rotation and height, stereo image, cluster rotation and scale. Pan and zoom still work. Not saved.
  - ZH: 暂停或恢复第二根手指的编辑：输入旋转和高度、立体声像、集群旋转和缩放。地图平移和缩放仍然有效。此设置不会保存。
  - [ ] OK    Fix: 

## `meta`

- **`author`**
  - EN: WFS-DIY Team
  - ZH: WFS-DIY Team
  - [ ] OK    Fix: 

- **`language`**
  - EN: English
  - ZH: 中文
  - [ ] OK    Fix: 

- **`locale`**
  - EN: en
  - ZH: zh
  - [ ] OK    Fix: 

- **`version`**
  - EN: 1.0.0
  - ZH: 1.0.0
  - [ ] OK    Fix: 

## `network.dialogs`

- **`exportConfig`**
  - EN: Export Network Configuration
  - ZH: 导出网络配置
  - [ ] OK    Fix: 

- **`findMyRemoteMessage`**
  - EN: Enter the password for your remote device:
  - ZH: 输入遥控设备的密码：
  - [ ] OK    Fix: 

- **`findMyRemotePassword`**
  - EN: Password:
  - ZH: 密码：
  - [ ] OK    Fix: 

- **`findMyRemoteTitle`**
  - EN: Find My Remote
  - ZH: 查找遥控器
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration
  - ZH: 导入网络配置
  - [ ] OK    Fix: 

- **`removeTargetMessage`**
  - EN: Delete target '{name}'?
  - ZH: 删除目标 '{name}'？
  - [ ] OK    Fix: 

- **`removeTargetTitle`**
  - EN: Remove Target
  - ZH: 移除目标
  - [ ] OK    Fix: 

- **`trackingConflictsCluster`**
  - EN: Cluster {cluster}: Inputs
  - ZH: 集群 {cluster}: 输入
  - [ ] OK    Fix: 

- **`trackingConflictsContinue`**
  - EN: Continue
  - ZH: 继续
  - [ ] OK    Fix: 

- **`trackingConflictsHeader`**
  - EN: The following clusters have multiple inputs with tracking enabled:
  - ZH: 以下集群有多个输入启用了跟踪:
  - [ ] OK    Fix: 

- **`trackingConflictsMessage`**
  - EN: \nOnly one tracked input per cluster is allowed. If you continue, tracking will be kept only for the first input in each cluster.
  - ZH: \n每个集群仅允许一个追踪输入。如果继续，每个集群将仅保留第一个输入的追踪。
  - [ ] OK    Fix: 

- **`trackingConflictsTitle`**
  - EN: Tracking Conflicts Detected
  - ZH: 检测到追踪冲突
  - [ ] OK    Fix: 

## `network.help`

- **`addTarget`**
  - EN: Add new network target.
  - ZH: 添加新的网络目标。
  - [ ] OK    Fix: 

- **`admAxisSwap`**
  - EN: Which incoming ADM-OSC axis maps to this internal axis.
  - ZH: 将哪个传入的 ADM-OSC 轴映射到此内部轴。
  - [ ] OK    Fix: 

- **`admAzFlip`**
  - EN: Invert the direction of incoming azimuth.
  - ZH: 反转传入方位角的方向。
  - [ ] OK    Fix: 

- **`admAzOffset`**
  - EN: Azimuth offset (deg) applied to incoming ADM-OSC azimuth.
  - ZH: 应用于传入 ADM-OSC 方位角的方位角偏移（度）。
  - [ ] OK    Fix: 

- **`admBreakpoint`**
  - EN: Normalized breakpoint (0-1) for piecewise linear stretch.
  - ZH: 分段线性拉伸的归一化断点（0-1）。
  - [ ] OK    Fix: 

- **`admCenterOffset`**
  - EN: Physical position (m) where normalized 0.0 maps to.
  - ZH: 归一化值 0.0 映射到的物理位置（m）。
  - [ ] OK    Fix: 

- **`admDistMax`**
  - EN: Maximum physical distance (m) at ADM-OSC distance=1.
  - ZH: ADM-OSC distance=1 时的最大物理距离（m）。
  - [ ] OK    Fix: 

- **`admDistMin`**
  - EN: Minimum physical distance (m) at ADM-OSC distance=0.
  - ZH: ADM-OSC distance=0 时的最小物理距离（m）。
  - [ ] OK    Fix: 

- **`admElFlip`**
  - EN: Invert the sign of incoming elevation.
  - ZH: 反转传入仰角的符号。
  - [ ] OK    Fix: 

- **`admInnerWidth`**
  - EN: Physical extent (m) from center to breakpoint.
  - ZH: 从中心到断点的物理范围（m）。
  - [ ] OK    Fix: 

- **`admInputAssign`**
  - EN: Assign this input to an ADM-OSC mapping for receive/transmit.
  - ZH: 将此输入分配给 ADM-OSC 映射以进行接收/发送。
  - [ ] OK    Fix: 

- **`admLinkAll`**
  - EN: Select all 6 sides at once for uniform editing.
  - ZH: 一次选择全部 6 个侧面进行统一编辑。
  - [ ] OK    Fix: 

- **`admMapping`**
  - EN: Select an ADM-OSC mapping to configure. Cart = Cartesian (xyz), Polar = spherical (aed).
  - ZH: 选择要配置的 ADM-OSC 映射。Cart = 笛卡尔 (xyz)，Polar = 球坐标 (aed)。
  - [ ] OK    Fix: 

- **`admMappingPanel`**
  - EN: Drag dots to edit mapping. Click axis title to swap, click Flip to invert. Hold Shift to edit both sides symmetrically.
  - ZH: 拖动点以编辑映射。点击轴标题进行交换，点击 Flip 进行反转。按住 Shift 以对称编辑两侧。
  - [ ] OK    Fix: 

- **`admOuterWidth`**
  - EN: Physical extent (m) from breakpoint to ±1.
  - ZH: 从断点到 ±1 的物理范围（m）。
  - [ ] OK    Fix: 

- **`admSideSelect`**
  - EN: Select sides to edit. Changes apply to all selected sides at once.
  - ZH: 选择要编辑的侧面。更改同时应用于所有选中的侧面。
  - [ ] OK    Fix: 

- **`admSignFlip`**
  - EN: Invert the sign of the incoming axis value.
  - ZH: 反转传入轴值的符号。
  - [ ] OK    Fix: 

- **`currentIP`**
  - EN: IP address of the Processor.
  - ZH: 处理器的 IP 地址。
  - [ ] OK    Fix: 

- **`dataMode`**
  - EN: Select UDP or TCP data transmission.
  - ZH: 选择 UDP 或 TCP 数据传输。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Network Configuration to file.
  - ZH: 将网络配置导出到文件。
  - [ ] OK    Fix: 

- **`findMyRemote`**
  - EN: Make your Remote Flash and Buzz to Find it.
  - ZH: 让遥控器闪烁和振动以便找到它。
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration from file.
  - ZH: 从文件导入网络配置。
  - [ ] OK    Fix: 

- **`networkInterface`**
  - EN: Select the Network Interface.
  - ZH: 选择Network Interface。
  - [ ] OK    Fix: 

- **`openLogWindow`**
  - EN: Open Network Logging window.
  - ZH: 打开网络日志窗口。
  - [ ] OK    Fix: 

- **`oscQueryEnable`**
  - EN: Enable/disable OSC Query server for automatic parameter discovery via HTTP/WebSocket.
  - ZH: 启用/禁用 OSC Query 服务器，通过 HTTP/WebSocket 自动发现参数。
  - [ ] OK    Fix: 

- **`oscQueryPort`**
  - EN: HTTP port for OSC Query discovery. Other apps can browse parameters at http://localhost:<port>/
  - ZH: OSC Query 发现的 HTTP 端口。其他应用可在 http://localhost:<端口>/ 浏览参数。
  - [ ] OK    Fix: 

- **`oscSourceFilter`**
  - EN: Filter incoming OSC: Accept All sources or only Registered connections with Rx enabled.
  - ZH: 过滤传入 OSC：接受所有来源或仅接受已注册且启用 Rx 的连接。
  - [ ] OK    Fix: 

- **`protocol`**
  - EN: Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.
  - ZH: 选择协议：DISABLED、OSC、REMOTE 或 ADM-OSC。
  - [ ] OK    Fix: 

- **`psnInterface`**
  - EN: Network interface for PSN multicast reception
  - ZH: 用于 PSN 多播接收的网络接口
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Network Configuration from backup file.
  - ZH: 从备份文件重新加载网络配置。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Network Configuration from file.
  - ZH: 从文件重新加载网络配置。
  - [ ] OK    Fix: 

- **`removeTarget`**
  - EN: Delete this Network Target.
  - ZH: 删除此网络目标。
  - [ ] OK    Fix: 

- **`rxEnable`**
  - EN: Enable or Disable Data Reception.
  - ZH: 启用或禁用数据接收。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Network Configuration to file.
  - ZH: 将网络配置保存到文件。
  - [ ] OK    Fix: 

- **`targetIP`**
  - EN: IP Address of the Target (use 127.0.0.1 for local host).
  - ZH: 目标 IP 地址（本机使用 127.0.0.1）。
  - [ ] OK    Fix: 

- **`targetName`**
  - EN: Network Target Name.
  - ZH: 网络目标名称。
  - [ ] OK    Fix: 

- **`tcpPort`**
  - EN: TCP Receive Port of the Processor.
  - ZH: 处理器的 TCP 接收端口。
  - [ ] OK    Fix: 

- **`trackingEnabled`**
  - EN: Enable or Disable Incoming Tracking data processing.
  - ZH: 启用或禁用传入追踪数据处理。
  - [ ] OK    Fix: 

- **`trackingFlipX`**
  - EN: Invert Axis of Tracking X Coordinate.
  - ZH: 反转追踪 X 坐标轴。
  - [ ] OK    Fix: 

- **`trackingFlipY`**
  - EN: Invert Axis of Tracking Y Coordinate.
  - ZH: 反转追踪 Y 坐标轴。
  - [ ] OK    Fix: 

- **`trackingFlipZ`**
  - EN: Invert Axis of Tracking Z Coordinate.
  - ZH: 反转追踪 Z 坐标轴。
  - [ ] OK    Fix: 

- **`trackingOffsetX`**
  - EN: Offset Tracking X Coordinate.
  - ZH: 追踪 X 坐标偏移。
  - [ ] OK    Fix: 

- **`trackingOffsetY`**
  - EN: Offset Tracking Y Coordinate.
  - ZH: 追踪 Y 坐标偏移。
  - [ ] OK    Fix: 

- **`trackingOffsetZ`**
  - EN: Offset Tracking Z Coordinate.
  - ZH: 追踪 Z 坐标偏移。
  - [ ] OK    Fix: 

- **`trackingOscPath`**
  - EN: OSC Path for the Tracking in OSC Mode (starts with a /)
  - ZH: OSC 模式下追踪的 OSC Path（以 / 开头）
  - [ ] OK    Fix: 

- **`trackingPort`**
  - EN: Specify the Port to receive Tracking data.
  - ZH: 指定接收追踪数据的端口。
  - [ ] OK    Fix: 

- **`trackingProtocol`**
  - EN: Select the type of Tracking Protocol.
  - ZH: 选择追踪协议类型。
  - [ ] OK    Fix: 

- **`trackingScaleX`**
  - EN: Scale Tracking X Coordinate.
  - ZH: 追踪 X 坐标缩放。
  - [ ] OK    Fix: 

- **`trackingScaleY`**
  - EN: Scale Tracking Y Coordinate.
  - ZH: 追踪 Y 坐标缩放。
  - [ ] OK    Fix: 

- **`trackingScaleZ`**
  - EN: Scale Tracking Z Coordinate.
  - ZH: 追踪 Z 坐标缩放。
  - [ ] OK    Fix: 

- **`txEnable`**
  - EN: Enable or Disable Data Transmission.
  - ZH: 启用或禁用数据发送。
  - [ ] OK    Fix: 

- **`txPort`**
  - EN: Transmit Port for this Target.
  - ZH: 此目标的发送端口。
  - [ ] OK    Fix: 

- **`udpPort`**
  - EN: UDP Receive Port of the Processor.
  - ZH: 处理器的 UDP 接收端口。
  - [ ] OK    Fix: 

## `network.messages`

- **`configExported`**
  - EN: Network configuration exported.
  - ZH: 网络配置已导出。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Network configuration imported.
  - ZH: 网络配置已导入。
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Network configuration loaded from backup.
  - ZH: 已从备份加载网络配置。
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Network config file not found.
  - ZH: 未找到网络配置文件。
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Network configuration reloaded.
  - ZH: 网络配置已重新加载。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Network configuration saved.
  - ZH: 网络配置已保存。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ZH: 错误: {error}
  - [ ] OK    Fix: 

- **`findDeviceSent`**
  - EN: Find Device command sent.
  - ZH: 查找设备命令已发送。
  - [ ] OK    Fix: 

- **`godotCueCreated`**
  - EN: Go.dot cue created: {name}
  - ZH: Go.dot 提示已创建: {name}
  - [ ] OK    Fix: 

- **`godotCueRefused`**
  - EN: Go.dot refused the cue: {reason}
  - ZH: Go.dot 拒绝了该提示: {reason}
  - [ ] OK    Fix: 

- **`godotCueUpdated`**
  - EN: Go.dot cue updated: {name}
  - ZH: Go.dot 提示已更新: {name}
  - [ ] OK    Fix: 

- **`godotDeclareRefused`**
  - EN: Go.dot refused WFS-DIY's declaration: {reason}
  - ZH: Go.dot 拒绝了 WFS-DIY 的声明: {reason}
  - [ ] OK    Fix: 

- **`godotDeclared`**
  - EN: WFS-DIY is declared in Go.dot
  - ZH: WFS-DIY 已在 Go.dot 中声明
  - [ ] OK    Fix: 

- **`godotDescribeFailed`**
  - EN: Go.dot could not read WFS-DIY's parameters: {problem}
  - ZH: Go.dot 无法读取 WFS-DIY 的参数: {problem}
  - [ ] OK    Fix: 

- **`godotDescribed`**
  - EN: Go.dot read {count} WFS-DIY parameters for its menus
  - ZH: Go.dot 已读取 {count} 个 WFS-DIY 参数用于菜单
  - [ ] OK    Fix: 

- **`godotNoAnswer`**
  - EN: No answer from Go.dot: is it running, and does its Network tab let this machine in?
  - ZH: Go.dot 无响应：它是否在运行，其 Network 选项卡是否允许本机？
  - [ ] OK    Fix: 

- **`maxTargetsReached`**
  - EN: Maximum Number of Targets/Servers Reached.
  - ZH: 已达到最大目标/服务器数量。
  - [ ] OK    Fix: 

- **`noBackupFound`**
  - EN: No backup files found.
  - ZH: 未找到备份文件。
  - [ ] OK    Fix: 

- **`onlyOneRemote`**
  - EN: Only one REMOTE connection is allowed.
  - ZH: 只允许一个遥控连接。
  - [ ] OK    Fix: 

- **`oscManagerError`**
  - EN: Error: OSC Manager not available
  - ZH: 错误：OSC 管理器不可用
  - [ ] OK    Fix: 

- **`passwordEmpty`**
  - EN: Password cannot be empty.
  - ZH: 密码不能为空。
  - [ ] OK    Fix: 

- **`portUnavailable`**
  - EN: {what}: port {port} could not be opened. Another program may be using it.
  - ZH: {what}：无法打开端口 {port}，可能正被其他程序占用。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ZH: 请先在System Config中选择项目文件夹。
  - [ ] OK    Fix: 

## `network.remote`

- **`notResponding`**
  - EN: Remote not responding — check the tablet's IP/port and that WFS Control is running and up to date
  - ZH: Remote 无响应 — 请检查平板电脑的 IP/端口，并确认 WFS Control 正在运行且为最新版本
  - [ ] OK    Fix: 

- **`protocolMismatch`**
  - EN: Remote app uses protocol v{remote}, expected v{local} — update the tablet app
  - ZH: 遥控应用使用协议 v{remote}，需要 v{local} — 请更新平板应用
  - [ ] OK    Fix: 

- **`sendFailing`**
  - EN: Sending to the tablet fails — on macOS, allow WFS-DIY under System Settings › Privacy & Security › Local Network, and check that this computer is on the tablet's network
  - ZH: 向平板电脑发送失败 — 在 macOS 上，请在“系统设置 › 隐私与安全性 › 本地网络”中允许 WFS-DIY，并确认这台电脑与平板电脑位于同一网络
  - [ ] OK    Fix: 

## `networkLog.dialogs`

- **`exportCompleteMessage`**
  - EN: Log exported to: {path}
  - ZH: 日志已导出到: {path}
  - [ ] OK    Fix: 

- **`exportCompleteTitle`**
  - EN: Export Complete
  - ZH: 导出完成
  - [ ] OK    Fix: 

- **`exportFailedMessage`**
  - EN: Could not write to file: {path}
  - ZH: 无法写入文件: {path}
  - [ ] OK    Fix: 

- **`exportFailedTitle`**
  - EN: Export Failed
  - ZH: 导出失败
  - [ ] OK    Fix: 

## `networkLog.status`

- **`rejected`**
  - EN: REJECTED
  - ZH: 已拒绝
  - [ ] OK    Fix: 

## `outputs.dialogs`

- **`export`**
  - EN: Export Output Configuration
  - ZH: 导出输出配置
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Output Configuration
  - ZH: 导入输出配置
  - [ ] OK    Fix: 

## `outputs.help`

- **`angleOff`**
  - EN: Output Channel Will Not Amplify Objects in this Angle in Front of it. (changes may affect the rest of the array)
  - ZH: 输出通道将不放大此角度内位于其前方的对象。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Output Channel Will Amplify Objects in this Angle in its Back. (changes may affect the rest of the array)
  - ZH: 输出通道将放大此角度内位于其后方的对象。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`applyToArray`**
  - EN: Apply Changes to the rest of the Array (Absolute value or Relative changes).
  - ZH: 将更改应用到阵列的其余部分（绝对值或相对更改）。
  - [ ] OK    Fix: 

- **`arrayMute`**
  - EN: Mute or unmute every speaker of this output's array. Session only: not saved with the project and cleared when one is loaded. Unavailable for Single outputs.
  - ZH: 静音或取消静音此输出所属阵列的所有扬声器。仅在本次会话有效：不随项目保存，加载项目时会被清除。Single输出不可用。
  - [ ] OK    Fix: 

- **`arraySelector`**
  - EN: Selected Output Channel is part of Array.
  - ZH: 选定的输出通道属于阵列的一部分。
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Output Channel Attenuation. (changes may affect the rest of the array)
  - ZH: 输出通道衰减。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Output Channel Number and Selection.
  - ZH: 输出通道编号和选择。
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - ZH: 坐标显示模式：笛卡尔坐标（X/Y/Z）、柱面坐标（半径/方位角/高度）或球面坐标（半径/方位角/仰角）。
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Output Channel Delay (positive values) or Latency Compensation (negative values). (changes may affect the rest of the array)
  - ZH: 输出通道延迟（正值）或延迟补偿（负值）。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`directional`**
  - EN: Output Channel Directional Control. Drag to change orientation, Shift+drag for Angle Off, Alt+drag for Angle On. (changes may affect the rest of the array)
  - ZH: 输出通道方向控制。拖动改变朝向，Shift+拖动调整 Angle Off，Alt+拖动调整 Angle On。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Ratio of Distance Attenuation for Selected Output. (changes may affect the rest of the array)
  - ZH: 所选输出的距离衰减比率。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle Band {band} on/off. When off the band is bypassed.
  - ZH: 开启/关闭频段{band}。关闭时频段被旁路。
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this output.
  - ZH: 启用或禁用此输出的EQ处理。
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all EQ bands to their default values.
  - ZH: 长按重置所有EQ频段为默认值。
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Output EQ Band {band} frequency (20 Hz - 20 kHz).
  - ZH: Output EQ频段{band}频率 (20 Hz - 20 kHz)。
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Output EQ Band {band} gain (-24 to +24 dB).
  - ZH: Output EQ频段{band}增益 (-24至+24 dB)。
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Output EQ Band {band} Q factor (0.1 - 10.0).
  - ZH: Output EQ频段{band} Q因子 (0.1 - 10.0)。
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset Band {band} to its default values.
  - ZH: 长按重置频段{band}为默认值。
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Output EQ Band {band} filter shape.
  - ZH: Output EQ频段{band}滤波器形状。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Output Configuration to file (with file explorer window).
  - ZH: 将输出配置导出到文件（通过文件浏览器窗口）。
  - [ ] OK    Fix: 

- **`floorReflections`**
  - EN: Allow or exclude this speaker from Floor Reflections.
  - ZH: 允许或排除此扬声器参与Floor Reflections。
  - [ ] OK    Fix: 

- **`hParallax`**
  - EN: Horizontal Distance from Speaker to 'Targeted' Listener. (changes may affect the rest of the array)
  - ZH: 扬声器到“目标”听众的水平距离。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: Loss of High Frequency Depending on Distance from Object to Output. (changes may affect the rest of the array)
  - ZH: 根据对象到输出的距离产生的高频损失。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Output Configuration from file (with file explorer window).
  - ZH: 从文件导入输出配置（通过文件浏览器窗口）。
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: Allow or exclude this speaker from Live Source Attenuation. (may affect the rest of the array)
  - ZH: 允许或排除此扬声器参与Live Source衰减。（可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide The Selected Output on the Map.
  - ZH: 在地图上显示或隐藏选定的输出。
  - [ ] OK    Fix: 

- **`minLatency`**
  - EN: Allow or exclude this speaker from Minimal Latency processing. (may affect the rest of the array)
  - ZH: 允许或排除此扬声器参与Minimal Latency处理。（可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Output Channel Name (editable).
  - ZH: 显示的输出通道名称（可编辑）。
  - [ ] OK    Fix: 

- **`outputOn`**
  - EN: Switch this output off for the whole show, or back on. Off, nothing is sent to it and it is hidden on the Map, on the tablet and in the input visualisation. It keeps its number, its hardware output, its mutes and its array settings.
  - ZH: 在整场演出中关闭此输出，或重新打开。关闭后不向其发送信号，并在地图、平板和输入可视化中隐藏。它保留其编号、硬件输出、静音和阵列设置。
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Output Channel Vertical Orientation used to Determine which Objects get amplified. (changes may affect the rest of the array)
  - ZH: 用于确定哪些对象被放大的输出通道垂直朝向。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Output Channel {name} ({unit}).
  - ZH: 输出通道{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Output Channel {name} ({unit}).
  - ZH: 输出通道{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Output Channel {name} ({unit}).
  - ZH: 输出通道{name}（{unit}）。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Output Configuration from backup file.
  - ZH: 从备份文件重新加载输出配置。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Output Configuration from file.
  - ZH: 从文件重新加载输出配置。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Output Configuration to file (with backup).
  - ZH: 将输出配置存储到文件（含备份）。
  - [ ] OK    Fix: 

- **`systemImport`**
  - EN: Open the speaker system of a d&b ArrayCalc project, an L-Acoustics Soundvision report or a Holophonix preset, rearrange it and write it to the outputs.
  - ZH: 打开 d&b ArrayCalc 工程、L-Acoustics Soundvision 报告或 Holophonix 预设中的扬声器系统，重新整理并写入输出。
  - [ ] OK    Fix: 

- **`vParallax`**
  - EN: Vertical Distance from Speaker to 'Targeted' Listener. Positive when the Speaker is Below the head of the Listener. (changes may affect the rest of the array)
  - ZH: 扬声器到“目标”听众的垂直距离。当扬声器位于听众头部下方时为正值。（更改可能影响阵列的其余部分）
  - [ ] OK    Fix: 

- **`wizardOfOutZ`**
  - EN: Open Wizard of OutZ to Position Speaker Arrays Conveniently.
  - ZH: 打开 Wizard of OutZ 以便捷地定位扬声器阵列。
  - [ ] OK    Fix: 

## `outputs.messages`

- **`arrayEditSingle`**
  - EN: Ctrl edit: change applied to this output only (Array {array} not affected)
  - ZH: Ctrl 编辑：更改仅应用于此输出（不影响阵列 {array}）
  - [ ] OK    Fix: 

- **`arrayMuted`**
  - EN: Array {array} muted
  - ZH: 阵列 {array} 已静音
  - [ ] OK    Fix: 

- **`arrayUnmuted`**
  - EN: Array {array} unmuted
  - ZH: 阵列 {array} 已取消静音
  - [ ] OK    Fix: 

- **`assignedToArray`**
  - EN: Output {num} assigned to Array {array}
  - ZH: 输出 {num} 分配到阵列 {array}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Output configuration loaded from backup.
  - ZH: 已从备份加载输出配置。
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Output configuration exported.
  - ZH: 输出配置已导出。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Output configuration imported.
  - ZH: 输出配置已导入。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Output configuration loaded.
  - ZH: 输出配置已加载。
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Output config file not found.
  - ZH: 未找到输出配置文件。
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Output configuration reloaded.
  - ZH: 输出配置已重新加载。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Output configuration saved.
  - ZH: 输出配置已保存。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ZH: 错误: {error}
  - [ ] OK    Fix: 

- **`noBackup`**
  - EN: No backup output configuration found.
  - ZH: 未找到输出配置备份。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ZH: 请先在System Config中选择项目文件夹。
  - [ ] OK    Fix: 

- **`setToSingle`**
  - EN: Output {num} set to Single
  - ZH: 输出 {num} 设置为单独
  - [ ] OK    Fix: 

## `redundancy.alarm`

- **`cannotListen`**
  - EN: Another program holds the link's TCP port: the backup computer cannot reach this one. Choose another port on both.
  - ZH: 另一个程序占用了链路的 TCP 端口：备用计算机无法连接到本机。请在两台计算机上选择另一个端口。
  - [ ] OK    Fix: 

- **`differs`**
  - EN: The two computers do not hold the same show: {what}
  - ZH: 两台电脑的演出不一致:{what}
  - [ ] OK    Fix: 

- **`noPeer`**
  - EN: The backup computer needs the address of the main computer.
  - ZH: Backup 计算机需要 Main 计算机的地址。
  - [ ] OK    Fix: 

- **`peerDeviceGone`**
  - EN: The other computer makes no sound: its audio interface ({device}) is gone.
  - ZH: 另一台计算机没有声音：其音频接口（{device}）已断开。
  - [ ] OK    Fix: 

- **`peerLost`**
  - EN: The other computer is lost. This one is sending.
  - ZH: 另一台计算机已失联。本机正在发送。
  - [ ] OK    Fix: 

- **`peerNoSound`**
  - EN: The other computer makes no sound: its processing does not run.
  - ZH: 另一台计算机没有声音：其处理未运行。
  - [ ] OK    Fix: 

- **`peerStalled`**
  - EN: The other computer is there but acts on nothing.
  - ZH: 另一台电脑在线但没有响应。
  - [ ] OK    Fix: 

- **`peerSwitchedOff`**
  - EN: Processing was switched off on the other computer: it would take over in silence.
  - ZH: 另一台计算机上的处理已被关闭：它接管后将没有声音。
  - [ ] OK    Fix: 

- **`sameRole`**
  - EN: The other computer has the same role as this one. One must be the main computer, the other the backup computer.
  - ZH: 另一台计算机与本机角色相同。一台必须是 Main 计算机,另一台是 Backup 计算机。
  - [ ] OK    Fix: 

- **`twoMains`**
  - EN: Both computers are sending. Choose the one that keeps the show.
  - ZH: 两台计算机都在发送。请选择保留演出的那一台。
  - [ ] OK    Fix: 

- **`version`**
  - EN: The other computer runs another version of the link. Install the same version of WFS-DIY on both.
  - ZH: 另一台计算机使用的链路版本不同。请在两台上安装相同版本的 WFS-DIY。
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for the main computer. This one sends nothing.
  - ZH: 正在等待 Main 计算机。本机不发送任何内容。
  - [ ] OK    Fix: 

## `redundancy.help`

- **`handOver`**
  - EN: Long press: the other computer sends from now on, and this one follows it.
  - ZH: 长按:从现在起由另一台计算机发送,本机跟随。
  - [ ] OK    Fix: 

- **`keep`**
  - EN: Long press: this computer keeps the show, and the other one follows it.
  - ZH: 长按:本机保留演出,另一台跟随。
  - [ ] OK    Fix: 

- **`peers`**
  - EN: IP address of the main computer, as this one reaches it. Two addresses separated by a space for two network paths.
  - ZH: Main 计算机的 IP 地址(本机访问它时使用的地址)。有两条网络路径时,用空格分隔两个地址。
  - [ ] OK    Fix: 

- **`peersOfBackup`**
  - EN: IP address of the backup computer. With an address here, only that computer may link to this one; with none, whichever computer asks.
  - ZH: Backup 计算机的 IP 地址。填写后,只有该计算机可以与本机建立链路;留空则任何发起请求的计算机都可以。
  - [ ] OK    Fix: 

- **`port`**
  - EN: TCP port of the link between the two computers. The same on both.
  - ZH: 两台计算机之间链路的 TCP 端口。两台必须相同。
  - [ ] OK    Fix: 

- **`realign`**
  - EN: The show of the computer that sends goes whole to the one that follows it, which then holds the same.
  - ZH: 发送方电脑的整个演出会传给跟随它的电脑,使两者一致。
  - [ ] OK    Fix: 

- **`role`**
  - EN: This computer's part in a pair of processors. The main computer sends; the backup computer follows it and takes over when it falls silent. Kept on this computer, never in the show.
  - ZH: 本计算机在一对处理器中的角色。 Main 计算机发送; Backup 计算机跟随它,并在它无响应时接管。保存在本计算机上,不随演出保存。
  - [ ] OK    Fix: 

- **`seat`**
  - EN: What this computer is in the pair, and what it is doing.
  - ZH: 本计算机在这一对中的身份,以及它正在做什么。
  - [ ] OK    Fix: 

- **`takeOver`**
  - EN: Long press: this computer sends from now on, and the other one follows it.
  - ZH: 长按:从现在起由本机发送,另一台跟随。
  - [ ] OK    Fix: 

- **`takePatch`**
  - EN: Whether the backup computer takes the audio patch of the main computer (two identical audio interfaces) or keeps its own (different interfaces).
  - ZH: Backup 计算机是使用 Main 计算机的音频跳线(两台相同的音频接口),还是保留自己的(接口不同)。
  - [ ] OK    Fix: 

- **`timeout`**
  - EN: Silence from the other computer, in seconds, after which the link counts as lost. The backup computer then takes over.
  - ZH: 另一台计算机在这段时间(秒)内无响应,即视为链路丢失。此时 Backup 计算机接管。
  - [ ] OK    Fix: 

## `redundancy.messages`

- **`exportAsked`**
  - EN: Asked of the computer that sends, which writes the cue.
  - ZH: 已请发送方电脑写入该 cue。
  - [ ] OK    Fix: 

- **`exportHeld`**
  - EN: Not sent: this computer is not the one that sends. Do it on the other computer.
  - ZH: 未发送:这台电脑不是发送方。请在另一台电脑上操作。
  - [ ] OK    Fix: 

- **`heldElsewhere`**
  - EN: Held at the other computer: let go there first.
  - ZH: 另一台电脑正在操作此控件，请先在那边松开。
  - [ ] OK    Fix: 

- **`importElsewhere`**
  - EN: This computer follows: bring the file in on the other one. Files are not sent between the two.
  - ZH: 本机为跟随方：请在另一台计算机上导入文件。两台计算机之间不传送文件。
  - [ ] OK    Fix: 

- **`notAnAddress`**
  - EN: Not an IP address: {address}. Four numbers are needed, as in 192.168.1.20. Nothing was changed.
  - ZH: 不是 IP 地址：{address}。需要四个数字，例如 192.168.1.20。未作任何更改。
  - [ ] OK    Fix: 

- **`recallAsked`**
  - EN: Snapshot {name}: asked of the computer that sends, which recalls it for both.
  - ZH: 快照 {name}：已请求发送方计算机，由它为两台计算机调用。
  - [ ] OK    Fix: 

- **`shapeElsewhere`**
  - EN: This computer follows: channels, shapes, sampler sets and network targets are added, moved or removed on the other one. It is put back.
  - ZH: 本机为跟随方：通道、图形、采样器组和网络目标须在另一台计算机上添加、移动或删除。本机将恢复原状。
  - [ ] OK    Fix: 

## `reverbs`

- **`noChannels`**
  - EN: No reverb channels configured.\n\nSet the number of Reverb Channels in System Config.
  - ZH: 未配置混响通道。\n\n请在 System Config 中设置 Reverb Channels 的数量。
  - [ ] OK    Fix: 

## `reverbs.algorithm`

- **`irGpuActive`**
  - EN: GPU: {device} (+{ms} ms wet)
  - ZH: GPU: {device}（湿声 +{ms} ms）
  - [ ] OK    Fix: 

- **`irGpuFallback`**
  - EN: GPU unavailable - using CPU: {error}
  - ZH: GPU 不可用 - 正在使用 CPU: {error}
  - [ ] OK    Fix: 

## `reverbs.dialogs`

- **`export`**
  - EN: Export Reverb Configuration
  - ZH: 导出混响配置
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Reverb Configuration
  - ZH: 导入混响配置
  - [ ] OK    Fix: 

## `reverbs.help`

- **`algoCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - ZH: 3频段衰减的高分频点（1 - 10 kHz）。
  - [ ] OK    Fix: 

- **`algoCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - ZH: 3频段衰减的低分频点（50 - 500 Hz）。
  - [ ] OK    Fix: 

- **`algoDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 100%).
  - ZH: 控制回声密度的扩散量（0 - 100%）。
  - [ ] OK    Fix: 

- **`algoFDN`**
  - EN: Select FDN (Feedback Delay Network) reverb algorithm.
  - ZH: 选择FDN（Feedback Delay Network）混响算法。
  - [ ] OK    Fix: 

- **`algoFDNGpu`**
  - EN: Run the FDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - ZH: 在 GPU 上运行 FDN 混响（仅湿声路径增加约 20 ms），或在 CPU 上运行。GPU 不可用时自动回退到 CPU。
  - [ ] OK    Fix: 

- **`algoFDNSize`**
  - EN: FDN delay line size multiplier (0.5 - 2.0x).
  - ZH: FDN延迟线大小乘数（0.5 - 2.0x）。
  - [ ] OK    Fix: 

- **`algoIR`**
  - EN: Select IR (Impulse Response convolution) reverb algorithm.
  - ZH: 选择IR（脉冲响应卷积）混响算法。
  - [ ] OK    Fix: 

- **`algoIRFile`**
  - EN: Select or import an impulse response file for convolution.
  - ZH: 选择或导入用于卷积的脉冲响应文件。
  - [ ] OK    Fix: 

- **`algoIRGpu`**
  - EN: Run the IR convolution on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - ZH: 在 GPU 上运行 IR 卷积（仅湿声路径增加约 20 ms），或在 CPU 上运行。GPU 不可用时自动回退到 CPU。
  - [ ] OK    Fix: 

- **`algoIRLength`**
  - EN: Maximum impulse response length (0.1 - 6.0 seconds).
  - ZH: 脉冲响应最大长度（0.1 - 6.0秒）。
  - [ ] OK    Fix: 

- **`algoIRTrim`**
  - EN: Trim the start of the impulse response (0 - 100 ms).
  - ZH: 修剪脉冲响应的开头（0 - 100 ms）。
  - [ ] OK    Fix: 

- **`algoPerNode`**
  - EN: Use a separate IR for each reverb node, or share one IR.
  - ZH: 为每个混响节点使用单独的IR，或共享一个IR。
  - [ ] OK    Fix: 

- **`algoRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - ZH: 混响衰减时间RT60（0.2 - 8.0秒）。
  - [ ] OK    Fix: 

- **`algoRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - ZH: 高频RT60乘数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`algoRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - ZH: 低频RT60乘数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`algoSDN`**
  - EN: Select SDN (Scattering Delay Network) reverb algorithm.
  - ZH: 选择SDN（Scattering Delay Network）混响算法。
  - [ ] OK    Fix: 

- **`algoSDNGpu`**
  - EN: Run the SDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - ZH: 在 GPU 上运行 SDN 混响（仅湿声路径增加约 20 ms），或在 CPU 上运行。GPU 不可用时自动回退到 CPU。
  - [ ] OK    Fix: 

- **`algoSDNScale`**
  - EN: SDN inter-node delay scale factor (0.5 - 4.0x).
  - ZH: SDN节点间延迟比例因子（0.5 - 4.0x）。
  - [ ] OK    Fix: 

- **`algoWetLevel`**
  - EN: Wet/dry mix level for reverb output (-60 to +12 dB).
  - ZH: 混响输出的湿/干混合电平（-60至+12 dB）。
  - [ ] OK    Fix: 

- **`angleOff`**
  - EN: Angle at which no amplification occurs (0-179 degrees).
  - ZH: 没有放大的角度（0-179度）。
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Angle at which amplification starts (1-180 degrees).
  - ZH: 放大开始的角度（1-180度）。
  - [ ] OK    Fix: 

- **`applyToAllNodes`**
  - EN: When ON, parameter edits are applied to every reverb node at once; when OFF, only the selected node. Runtime only - only future edits propagate.
  - ZH: 开启时，参数更改会同时应用于所有混响节点；关闭时仅应用于所选节点。仅在运行时生效，且只有后续更改会传播。
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Reverb channel attenuation (-92 to 0 dB).
  - ZH: 混响通道衰减（-92至0 dB）。
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Reverb Channel Number and Selection.
  - ZH: 混响通道编号和选择。
  - [ ] OK    Fix: 

- **`commonAtten`**
  - EN: Common attenuation percentage (0-100%).
  - ZH: 公共衰减百分比（0-100%）。
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - ZH: 坐标显示模式：笛卡尔坐标（X/Y/Z）、圆柱坐标（半径/方位角/高度）或球坐标（半径/方位角/仰角）。
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Reverb delay/latency compensation (-100 to +100 ms).
  - ZH: 混响延迟/延时补偿（-100至+100 ms）。
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Distance attenuation for reverb return (-6.0 to 0.0 dB/m).
  - ZH: Reverb Return的Distance attenuation（-6.0至0.0 dB/m）。
  - [ ] OK    Fix: 

- **`distanceAttenEnable`**
  - EN: Distance attenuation percentage (0-200%).
  - ZH: Distance attenuation百分比（0-200%）。
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle pre-EQ Band {band} on/off. When off the band is bypassed.
  - ZH: 开启/关闭前置EQ频段{band}。
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this reverb.
  - ZH: 启用或禁用此混响的EQ处理。
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all pre-EQ bands to their default values.
  - ZH: 长按重置所有前置EQ频段为默认值。
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Pre-EQ Band {band} frequency (20 Hz - 20 kHz).
  - ZH: 前置EQ频段{band}频率 (20 Hz - 20 kHz)。
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Pre-EQ Band {band} gain (-24 to +24 dB).
  - ZH: 前置EQ频段{band}增益 (-24至+24 dB)。
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Pre-EQ Band {band} Q factor (0.1 - 20.0).
  - ZH: 前置EQ频段{band} Q因子 (0.1 - 20.0)。
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset pre-EQ Band {band} to its default values.
  - ZH: 长按重置前置EQ频段{band}为默认值。
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Pre-EQ Band {band} filter shape.
  - ZH: 前置EQ频段{band}滤波器形状。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Reverb Configuration to file (with file explorer window).
  - ZH: 将混响配置导出到文件（使用文件浏览器）。
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: High frequency loss per meter (-6.0 to 0.0 dB/m).
  - ZH: 每米高频损耗（-6.0至0.0 dB/m）。
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Reverb Configuration from file (with file explorer window).
  - ZH: 从文件导入混响配置（使用文件浏览器）。
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide All Reverb Channels on the Map.
  - ZH: 在地图上显示或隐藏所有Reverb Channels。
  - [ ] OK    Fix: 

- **`miniLatencyTooltip`**
  - EN: Allow or exclude this reverb feed from Minimal Latency processing.
  - ZH: 允许或排除此混响馈送参与Minimal Latency处理。
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Toggle mute for this output channel's reverb return.
  - ZH: 切换此输出通道的混响返回静音。
  - [ ] OK    Fix: 

- **`muteMacros`**
  - EN: Quick mute operations for output channels.
  - ZH: 输出通道的快速静音操作。
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Reverb Channel Name (editable).
  - ZH: 显示的混响通道名称（可编辑）。
  - [ ] OK    Fix: 

- **`orientation`**
  - EN: Reverb orientation angle (-179 to +180 degrees).
  - ZH: 混响朝向角度（-179至+180度）。
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Vertical orientation of reverb (-90 to +90 degrees).
  - ZH: 混响的垂直朝向（-90至+90度）。
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Reverb virtual source {name} ({unit}).
  - ZH: 混响虚拟声源{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Reverb virtual source {name} ({unit}).
  - ZH: 混响虚拟声源{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Reverb virtual source {name} ({unit}).
  - ZH: 混响虚拟声源{name}（{unit}）。
  - [ ] OK    Fix: 

- **`postEqBandToggle`**
  - EN: Toggle post-EQ Band {band} on/off. When off the band is bypassed.
  - ZH: 开启/关闭后置EQ频段{band}。
  - [ ] OK    Fix: 

- **`postEqEnable`**
  - EN: Enable or disable post-processing EQ.
  - ZH: 启用或禁用后处理EQ。
  - [ ] OK    Fix: 

- **`postEqFlatten`**
  - EN: Long press to reset all post-EQ bands to their default values.
  - ZH: 长按重置所有后置EQ频段为默认值。
  - [ ] OK    Fix: 

- **`postEqFreq`**
  - EN: Post-EQ Band {band} frequency (20 Hz - 20 kHz).
  - ZH: 后处理EQ频段{band}频率（20 Hz - 20 kHz）。
  - [ ] OK    Fix: 

- **`postEqGain`**
  - EN: Post-EQ Band {band} gain (-24 to +24 dB).
  - ZH: 后处理EQ频段{band}增益（-24至+24 dB）。
  - [ ] OK    Fix: 

- **`postEqQ`**
  - EN: Post-EQ Band {band} Q factor (0.1 - 20.0).
  - ZH: 后处理EQ频段{band} Q值（0.1 - 20.0）。
  - [ ] OK    Fix: 

- **`postEqResetBand`**
  - EN: Long press to reset post-EQ Band {band} to its default values.
  - ZH: 长按重置后置EQ频段{band}为默认值。
  - [ ] OK    Fix: 

- **`postEqShape`**
  - EN: Post-EQ Band {band} filter shape.
  - ZH: 后处理EQ频段{band}滤波器形状。
  - [ ] OK    Fix: 

- **`postExpAttack`**
  - EN: Post-expander attack time (0.1 - 50 ms).
  - ZH: 后扩展器起音时间（0.1 - 50 ms）。
  - [ ] OK    Fix: 

- **`postExpBypass`**
  - EN: Bypass or enable the post-expander on reverb returns.
  - ZH: 旁通或启用混响返回上的后扩展器。
  - [ ] OK    Fix: 

- **`postExpRatio`**
  - EN: Post-expander ratio (1:1 to 1:8).
  - ZH: 后扩展器比率（1:1至1:8）。
  - [ ] OK    Fix: 

- **`postExpRelease`**
  - EN: Post-expander release time (50 - 2000 ms).
  - ZH: 后扩展器释放时间（50 - 2000 ms）。
  - [ ] OK    Fix: 

- **`postExpThreshold`**
  - EN: Post-expander threshold (-80 to -10 dB).
  - ZH: 后扩展器阈值（-80至-10 dB）。
  - [ ] OK    Fix: 

- **`preCompAttack`**
  - EN: Pre-compressor attack time (0.1 - 100 ms).
  - ZH: 预压缩器起音时间（0.1 - 100 ms）。
  - [ ] OK    Fix: 

- **`preCompBypass`**
  - EN: Bypass or enable the pre-compressor on reverb feeds.
  - ZH: 旁通或启用混响发送上的预压缩器。
  - [ ] OK    Fix: 

- **`preCompRatio`**
  - EN: Pre-compressor ratio (1:1 to 20:1).
  - ZH: 预压缩器比率（1:1至20:1）。
  - [ ] OK    Fix: 

- **`preCompRelease`**
  - EN: Pre-compressor release time (10 - 1000 ms).
  - ZH: 预压缩器释放时间（10 - 1000 ms）。
  - [ ] OK    Fix: 

- **`preCompThreshold`**
  - EN: Pre-compressor threshold (-60 to 0 dB).
  - ZH: 预压缩器阈值（-60至0 dB）。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Reverb Configuration from backup file.
  - ZH: 从备份文件重新加载混响配置。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Reverb Configuration from file.
  - ZH: 从文件重新加载混响配置。
  - [ ] OK    Fix: 

- **`returnOffset1`**
  - EN: Reverb return offset {name} ({unit}).
  - ZH: 混响返回偏移{name}（{unit}）。
  - [ ] OK    Fix: 

- **`returnOffset2`**
  - EN: Reverb return offset {name} ({unit}).
  - ZH: 混响返回偏移{name}（{unit}）。
  - [ ] OK    Fix: 

- **`returnOffset3`**
  - EN: Reverb return offset {name} ({unit}).
  - ZH: 混响返回偏移{name}（{unit}）。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Reverb Configuration to file (with backup).
  - ZH: 将混响配置存储到文件（含备份）。
  - [ ] OK    Fix: 

## `reverbs.messages`

- **`backupLoaded`**
  - EN: Reverb configuration loaded from backup.
  - ZH: 已从备份加载混响配置。
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Reverb configuration exported.
  - ZH: 混响配置已导出。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Reverb configuration imported.
  - ZH: 混响配置已导入。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Reverb configuration loaded.
  - ZH: 混响配置已加载。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Reverb configuration saved.
  - ZH: 混响配置已保存。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ZH: 错误: {error}
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ZH: 请先在System Config中选择项目文件夹。
  - [ ] OK    Fix: 

## `sampler`

- **`exportFailed`**
  - EN: The sampler config could not be written to {path}.
  - ZH: 无法将采样器配置写入 {path}。
  - [ ] OK    Fix: 

- **`guide`**
  - EN: Select a cell on the grid to edit its properties.\nDouble-click to load a sample.\nUse Ctrl+Click to assign cells to the active set.
  - ZH: 在网格上选择一个单元格以编辑其属性。\n双击以加载样本。\n使用 Ctrl+点击将单元格分配给活动集合。
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project's samples folder.
  - ZH: 无法将 {file} 复制到项目的 samples 文件夹。
  - [ ] OK    Fix: 

- **`placeholder`**
  - EN: Sampler — coming soon
  - ZH: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabSetCueCreated`**
  - EN: QLab cue created: Input {channel} set "{name}"
  - ZH: QLab提示已创建: 输入 {channel} 采样器集 "{name}"
  - [ ] OK    Fix: 

## `sampler.grid`

- **`help`**
  - EN: Click = select\nShift = multi\nCtrl = set toggle\nDblClick = load
  - ZH: 单击=选择 | Shift=多选 | Ctrl=切换集合 | 双击=加载
  - [ ] OK    Fix: 

## `sampler.messages`

- **`previewNotHeard`**
  - EN: Nothing would be heard: start processing or the binaural renderer first.
  - ZH: 不会听到任何声音：请先启动处理或双耳渲染器。
  - [ ] OK    Fix: 

## `sampler.tooltips`

- **`addSet`**
  - EN: Create a new set. If cells are selected they will be assigned to it.
  - ZH: 创建新集合。如果选择了单元格，它们将被分配给它。
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Cell attenuation in dB (0 = no attenuation, -60 = silent)
  - ZH: 单元格衰减 (dB) (0 = 无衰减，-60 = 静音)
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Remove the sample from the selected cell (long press)
  - ZH: 从所选单元格中删除样本 (长按)
  - [ ] OK    Fix: 

- **`copy`**
  - EN: Copy selected cell or active set to clipboard
  - ZH: 将所选单元格或活动集合复制到剪贴板
  - [ ] OK    Fix: 

- **`deleteSet`**
  - EN: Delete the active set (long press)
  - ZH: 删除活动集合 (长按)
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export sampler configuration to file
  - ZH: 将采样器配置导出到文件
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import sampler configuration from file
  - ZH: 从文件导入采样器配置
  - [ ] OK    Fix: 

- **`inOut`**
  - EN: Set the In/Out time range in milliseconds. Drag between thumbs to shift both.
  - ZH: 以毫秒设置入/出时间范围。在拇指之间拖动以同时移动两者。
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load a sample file into the selected cell
  - ZH: 将样本文件加载到所选单元格
  - [ ] OK    Fix: 

- **`offset`**
  - EN: Offset position in meters (X, Y, Z) relative to the set position
  - ZH: 相对于集合位置的位置偏移 (米) (X、Y、Z)
  - [ ] OK    Fix: 

- **`paste`**
  - EN: Paste clipboard data to selected cell or active set
  - ZH: 将剪贴板数据粘贴到所选单元格或活动集合
  - [ ] OK    Fix: 

- **`playMode`**
  - EN: Toggle between Sequential and Round-Robin playback
  - ZH: 在顺序和轮询播放之间切换
  - [ ] OK    Fix: 

- **`pressCurve`**
  - EN: Pressure response curve (0 = concave, 0.5 = linear, 1 = convex)
  - ZH: 压力响应曲线 (0 = 凹，0.5 = 线性，1 = 凸)
  - [ ] OK    Fix: 

- **`pressDir`**
  - EN: Toggle pressure direction: + = more pressure increases, - = decreases
  - ZH: 切换压力方向: + = 更大压力增加，- = 减小
  - [ ] OK    Fix: 

- **`pressHF`**
  - EN: Map finger pressure to high-frequency shelf attenuation
  - ZH: 将手指压力映射到高搁架衰减
  - [ ] OK    Fix: 

- **`pressHeight`**
  - EN: Map finger pressure to vertical position (Z)
  - ZH: 将手指压力映射到垂直位置 (Z)
  - [ ] OK    Fix: 

- **`pressLevel`**
  - EN: Map finger pressure to output level
  - ZH: 将手指压力映射到输出电平
  - [ ] OK    Fix: 

- **`pressXY`**
  - EN: Map finger pressure to XY position movement
  - ZH: 将手指压力映射到 XY 位置移动
  - [ ] OK    Fix: 

- **`pressXYScale`**
  - EN: Sensitivity: how far the source moves per pressure step
  - ZH: 灵敏度: 每个压力步骤源移动的距离
  - [ ] OK    Fix: 

- **`preview`**
  - EN: Preview the loaded sample
  - ZH: 预听已加载的样本
  - [ ] OK    Fix: 

- **`renameSet`**
  - EN: Rename the active set
  - ZH: 重命名活动集合
  - [ ] OK    Fix: 

- **`setLevel`**
  - EN: Set output level in dB (0 = unity, -60 = silent)
  - ZH: 以 dB 设置输出电平 (0 = 单位，-60 = 静音)
  - [ ] OK    Fix: 

- **`setPos`**
  - EN: Set base position in meters (X, Y, Z)
  - ZH: 以米设置基础位置 (X、Y、Z)
  - [ ] OK    Fix: 

## `setAllInputs`

- **`warning`**
  - EN: Changes will apply to ALL inputs
  - ZH: 更改将应用于所有输入
  - [ ] OK    Fix: 

## `snapshot`

- **`godotNothingInScope`**
  - EN: Go.dot export: no parameters in scope
  - ZH: Go.dot 导出：范围内没有参数
  - [ ] OK    Fix: 

- **`godotWriting`**
  - EN: Writing {count} parameters to Go.dot as one cue...
  - ZH: 正在将 {count} 个参数作为一个提示写入 Go.dot...
  - [ ] OK    Fix: 

- **`qlabExportDone`**
  - EN: QLab export complete: {count} cues created
  - ZH: QLab 导出完成：已创建 {count} 个 Cue
  - [ ] OK    Fix: 

- **`qlabExportFailed`**
  - EN: QLab export failed for {targets}: no reply. The cues may be there without their group.
  - ZH: QLab 导出到 {targets} 失败：没有回复。Cue 可能已创建，但不在编组中。
  - [ ] OK    Fix: 

- **`qlabExportStarted`**
  - EN: Writing {count} cues to QLab...
  - ZH: 正在向 QLab 写入 {count} 个 Cue...
  - [ ] OK    Fix: 

- **`qlabMemoText`**
  - EN: Run either of the following cues to recall or update this snapshot
  - ZH: 运行以下任一 Cue 来加载或更新此快照
  - [ ] OK    Fix: 

- **`qlabNoTarget`**
  - EN: No QLab target configured
  - ZH: 未配置QLab目标
  - [ ] OK    Fix: 

## `snapshotScope`

- **`clearSelectionTooltip`**
  - EN: Clear the snapshot selection: this grid, as it is now, becomes the scope of the next snapshot you store.
  - ZH: 取消选择快照：此网格按当前状态成为下一个存储的快照的范围过滤器。
  - [ ] OK    Fix: 

- **`noEffectChannels`**
  - EN: This session has no effect channels.
  - ZH: 此会话没有效果通道。
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueBothTooltip`**
  - EN: Also create a QLab cue and a Go.dot cue to load this snapshot via OSC
  - ZH: 同时创建通过 OSC 加载此快照的 QLab 提示和 Go.dot 提示
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueGoDotTooltip`**
  - EN: Also create a Go.dot cue to load this snapshot via OSC
  - ZH: 同时创建一个通过 OSC 加载此快照的 Go.dot 提示
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueTooltip`**
  - EN: Also create a QLab cue to load this snapshot via OSC
  - ZH: 同时创建一个通过 OSC 加载此快照的 QLab 提示
  - [ ] OK    Fix: 

- **`writeToBothTooltip`**
  - EN: Save the snapshot, then write its scope to QLab and, as one cue, to Go.dot
  - ZH: 保存快照，然后将其范围写入 QLab，并作为一个提示写入 Go.dot
  - [ ] OK    Fix: 

- **`writeToGoDotTooltip`**
  - EN: Save the snapshot, then write its scope to Go.dot as one cue
  - ZH: 保存快照，然后将其范围作为一个提示写入 Go.dot
  - [ ] OK    Fix: 

- **`writeToQLabTooltip`**
  - EN: Export scope to QLab instead of saving to file
  - ZH: 将范围导出到 QLab 而非保存到文件
  - [ ] OK    Fix: 

## `snapshotScope.buttons`

- **`updateSnapshotScopeTooltip`**
  - EN: Write the edited scope into the selected snapshot without re-saving its values. For 'When Saving' snapshots, stored values outside the new scope are removed (backup created first).
  - ZH: 将编辑后的范围写入选定的快照，而不重新保存其数值。对于“When Saving”快照，新范围之外的已存数值将被删除（会先创建备份）。
  - [ ] OK    Fix: 

## `snapshotScope.midi`

- **`conflict`**
  - EN: Used by '{name}' (ch {ch}, note {note}) — pick another note to save.
  - ZH: 已被“{name}”占用（通道 {ch}，音符 {note}）— 请另选音符以便保存。
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: A note-on above velocity 64 on this channel and note recalls this snapshot. Note-offs and softer notes are ignored. Choose the MIDI input in Audio Interface ▸ Device Settings.
  - ZH: 在此通道和音符上收到力度高于 64 的 Note On 时，将调用此快照。Note Off 及力度较低的音符将被忽略。请在 Audio Interface ▸ Device Settings 中选择 MIDI 输入。
  - [ ] OK    Fix: 

## `snapshotScope.templates`

- **`deleteTooltip`**
  - EN: Delete the selected template
  - ZH: 删除所选模板
  - [ ] OK    Fix: 

- **`errorTitle`**
  - EN: Scope Template Error
  - ZH: 范围模板错误
  - [ ] OK    Fix: 

- **`overwriteWarning`**
  - EN: A template with this name already exists — it will be overwritten.
  - ZH: 已存在同名模板 — 将被覆盖。
  - [ ] OK    Fix: 

- **`reloadTooltip`**
  - EN: Replace the grid with the selected template (apply mode is not changed)
  - ZH: 用所选模板替换网格（应用模式不变）
  - [ ] OK    Fix: 

- **`storeMessage`**
  - EN: Enter a name for this scope template:
  - ZH: 请输入此范围模板的名称：
  - [ ] OK    Fix: 

- **`storeTitle`**
  - EN: Store Scope Template
  - ZH: 保存范围模板
  - [ ] OK    Fix: 

- **`storeTooltip`**
  - EN: Save the current grid as a new template
  - ZH: 将当前网格保存为新模板
  - [ ] OK    Fix: 

- **`updateTooltip`**
  - EN: Overwrite the selected template with the current grid
  - ZH: 用当前网格覆盖所选模板
  - [ ] OK    Fix: 

## `systemConfig.binauralSofa`

- **`noProject`**
  - EN: Open a project first to import SOFA files
  - ZH: 请先打开项目，再导入 SOFA 文件
  - [ ] OK    Fix: 

## `systemConfig.channelList`

- **`deleteConfirm`**
  - EN: Remove
  - ZH: 移除
  - [ ] OK    Fix: 

- **`deleteMessage`**
  - EN: Remove input channel {number}? Its settings are discarded. On a fresh session the remaining channels renumber to follow the display order; once the session is in use its number is retired as a gap and the others keep theirs, so the patch, snapshots, QLab cues and DAW plug-in mappings stay valid.
  - ZH: 移除输入通道 {number}？其设置将被丢弃。在全新会话中，其余通道会按显示顺序重新编号；会话一旦开始使用，该编号即作为空缺保留，其余通道保留各自编号，因此跳线、快照、QLab提示和DAW映射仍然有效。
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Input Channel
  - ZH: 移除输入通道
  - [ ] OK    Fix: 

- **`dragHint`**
  - EN: Drag a channel to change the order.
  - ZH: 拖动通道以更改顺序。
  - [ ] OK    Fix: 

- **`dragHintFresh`**
  - EN: Fresh session: this order becomes the channel numbering, and the patch is laid out to match it. Arrange stereo and mono channels now, before anything is saved or patched.
  - ZH: 新会话: 此顺序将成为通道编号，跳线也会据此排列。请在保存或跳线之前，现在就排好立体声和单声道通道。
  - [ ] OK    Fix: 

- **`dragHintInUse`**
  - EN: Session in use: numbers are permanent. Reordering changes only what you see — each channel keeps its hardware inputs, and snapshots, cues and remotes keep pointing at the same channel. The patch matrix will no longer read as a straight diagonal.
  - ZH: 会话使用中: 编号已固定。重排只改变显示 — 每个通道保留其硬件输入，快照、提示和遥控仍指向同一通道。跳线矩阵将不再是一条直对角线。
  - [ ] OK    Fix: 

- **`fromFile`**
  - EN: From file...
  - ZH: 从文件...
  - [ ] OK    Fix: 

- **`fromFileHelp`**
  - EN: Adopt the channel numbers or order from a saved system or input config, without loading anything else.
  - ZH: 从已保存的系统或输入配置采用通道编号或顺序，不加载其他内容。
  - [ ] OK    Fix: 

- **`fromFileTitle`**
  - EN: Take the channel list from a saved config
  - ZH: 从已保存的配置获取通道列表
  - [ ] OK    Fix: 

- **`mono`**
  - EN: Mono
  - ZH: 单声道
  - [ ] OK    Fix: 

- **`status`**
  - EN: {mono} mono + {stereo} stereo
  - ZH: 单声道 {mono} + 立体声 {stereo}
  - [ ] OK    Fix: 

- **`stereo`**
  - EN: Stereo
  - ZH: 立体声
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Input Channels
  - ZH: 排列输入通道
  - [ ] OK    Fix: 

## `systemConfig.dialogs`

- **`channelIdentity.alreadyMatches`**
  - EN: The channel list already matches {file}.
  - ZH: 通道列表已与 {file} 一致。
  - [ ] OK    Fix: 

- **`channelIdentity.cancelled`**
  - EN: Load cancelled: channel list not reconciled.
  - ZH: 加载已取消: 通道列表未调和。
  - [ ] OK    Fix: 

- **`channelIdentity.conflictOnly`**
  - EN: The lists conflict, so nothing can be adopted safely. Loading this file would do the following:
  - ZH: 列表存在冲突，无法安全采用任何内容。加载此文件将执行以下操作:
  - [ ] OK    Fix: 

- **`channelIdentity.fixFailed`**
  - EN: Could not reconcile the channel list: {error}
  - ZH: 无法调和通道列表: {error}
  - [ ] OK    Fix: 

- **`channelIdentity.fixed`**
  - EN: Channel list now matches {file}.
  - ZH: 通道列表现已与 {file} 一致。
  - [ ] OK    Fix: 

- **`channelIdentity.intro`**
  - EN: {file} describes a different channel list than this session.
  - ZH: {file} 描述的通道列表与此会话不同。
  - [ ] OK    Fix: 

- **`channelIdentity.lineAdded`**
  - EN:   #{number} ({type}) is created with default settings
  - ZH:   #{number}（{type}）以默认设置创建
  - [ ] OK    Fix: 

- **`channelIdentity.lineAddedFromFile`**
  - EN:   #{number} ({type}) comes back with the settings of the file
  - ZH:   #{number}（{type}）将以文件中的设置恢复
  - [ ] OK    Fix: 

- **`channelIdentity.lineMore`**
  - EN:   ... and {n} more
  - ZH:   ... 还有 {n} 个
  - [ ] OK    Fix: 

- **`channelIdentity.linePatch`**
  - EN:   {channel}: saved on hardware input(s) {file}, now on {live}
  - ZH:   {channel}: 保存时在输入 {file}，现在在 {live}
  - [ ] OK    Fix: 

- **`channelIdentity.lineRemoved`**
  - EN:   {channel} is removed with its settings
  - ZH:   {channel} 连同其设置被移除
  - [ ] OK    Fix: 

- **`channelIdentity.lineRetyped`**
  - EN:   {channel} becomes {newType} and keeps its current settings
  - ZH:   {channel} 变为 {newType}，并保留当前设置
  - [ ] OK    Fix: 

- **`channelIdentity.lineRowsCross`**
  - EN:   hardware inputs stay with their row position, so every moved channel gets another channel's inputs
  - ZH:   硬件输入留在其行位置，因此每个移动的通道都会得到另一个通道的输入
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnyway`**
  - EN: Load anyway applies the file's list by channel NUMBER:
  - ZH: 仍然加载将按通道编号应用文件的列表:
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnywayButton`**
  - EN: Load anyway
  - ZH: 仍然加载
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentity`**
  - EN: {file} was saved by an older version and carries only a channel count ({count}); this session has {liveCount}. The current channel list is kept and the file's hardware patch is applied by row position; {delta}.
  - ZH: {file} 由旧版本保存，仅包含通道数（{count}）；此会话有 {liveCount} 个。当前通道列表将保留，文件的跳线按行位置应用；{delta}。
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityAppend`**
  - EN: {n} mono channel(s) are appended
  - ZH: 将追加 {n} 个单声道通道
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityKeep`**
  - EN: no channel is added or removed
  - ZH: 不添加也不移除通道
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityRemove`**
  - EN: the {n} highest-numbered channel(s) are removed: {channels}
  - ZH: 编号最大的 {n} 个通道将被移除: {channels}
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityShort`**
  - EN: {file} carries no channel list to adopt (saved by an older version).
  - ZH: {file} 不包含可采用的通道列表（旧版本）。
  - [ ] OK    Fix: 

- **`channelIdentity.notAConfig`**
  - EN: {file} is not a system or input config file.
  - ZH: {file} 不是系统或输入配置文件。
  - [ ] OK    Fix: 

- **`channelIdentity.notUndoable`**
  - EN: None of this can be undone, and it clears the undo history of every tab.
  - ZH: 这些都无法撤销，并会清除所有选项卡的撤销历史。
  - [ ] OK    Fix: 

- **`channelIdentity.pairAdvice`**
  - EN: This happens when one of the two was stored on its own. Load anyway, check the channels, then store the complete config to bring the two back in step. Do not store before the show is loaded: that would replace it.
  - ZH: 当其中一个被单独保存时会发生此情况。请选择“仍然加载”，检查通道，然后保存完整配置，以使两者重新一致。在加载演出之前请勿保存，否则会将其替换。
  - [ ] OK    Fix: 

- **`channelIdentity.pairLine`**
  - EN:   {channel} becomes #{newNumber}
  - ZH:   {channel} 变为 #{newNumber}
  - [ ] OK    Fix: 

- **`channelIdentity.pairMismatch`**
  - EN: system.xml and inputs.xml in this project disagree about the channel list. system.xml decides the numbers, types and hardware patch; inputs.xml then decides settings, types and order:
  - ZH: 此项目的 system.xml 和 inputs.xml 在通道列表上不一致。system.xml 决定编号、类型和跳线；inputs.xml 随后决定设置、类型和顺序:
  - [ ] OK    Fix: 

- **`channelIdentity.patchOnly`**
  - EN: Same channel list, but it was saved under a different patching:
  - ZH: 通道列表相同，但保存时的跳线不同:
  - [ ] OK    Fix: 

- **`channelIdentity.proceed`**
  - EN: Proceed
  - ZH: 继续
  - [ ] OK    Fix: 

- **`channelIdentity.rearrangeFirst`**
  - EN: Rearrange first
  - ZH: 先重排
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOffer`**
  - EN: The arrangement matches position by position — the same mono and stereo channels in the same places — but the channel numbers differ.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs, and is renumbered to the file's number for that position:
  - ZH: 排列逐位置一致 — 相同的单声道和立体声通道在相同位置 — 但通道编号不同。\n\n采用文件的编号: 每个通道保留其位置、设置和硬件输入，并改为文件中该位置的编号:
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOfferHw`**
  - EN: Matched by hardware input, these channels appear to be the same ones under different numbers.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs; only its number changes, so snapshots, cues and OSC that use the file's numbers reach the right channels:
  - ZH: 按硬件输入匹配，这些通道似乎是同一些通道但编号不同。\n\n采用文件的编号: 每个通道保留其位置、设置和硬件输入，仅编号改变:
  - [ ] OK    Fix: 

- **`channelIdentity.reorderOffer`**
  - EN: The same channels are in a different order.\n\nRearrange first: the channels are moved to the file's order and keep their numbers, settings and hardware inputs.
  - ZH: 相同的通道，顺序不同。\n\n先重排: 通道将按文件的顺序移动，并保留编号、设置和硬件输入。
  - [ ] OK    Fix: 

- **`channelIdentity.stillDiffers`**
  - EN: The channel list still differs from {file} after reconciling; load cancelled.
  - ZH: 调和后通道列表仍与 {file} 不同；加载已取消。
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbers`**
  - EN: Take the file's numbers
  - ZH: 采用文件的编号
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbersHw`**
  - EN: Take the file's numbers (by hardware input)
  - ZH: 采用文件的编号（按硬件输入）
  - [ ] OK    Fix: 

- **`channelIdentity.title`**
  - EN: Channel list differs from the file
  - ZH: 通道列表与文件不同
  - [ ] OK    Fix: 

- **`copyShowFiles.copy`**
  - EN: Copy them
  - ZH: 复制
  - [ ] OK    Fix: 

- **`copyShowFiles.leave`**
  - EN: Leave them
  - ZH: 不复制
  - [ ] OK    Fix: 

- **`copyShowFiles.message`**
  - EN: The show uses files that are kept in its project folder: impulse responses, samples, SOFA files and snapshots. The new folder has none of them.\n\n{count} files, {size}, in:\n{from}\n\nLeft behind, the convolution reverb goes silent as soon as the folder is changed, and samples and snapshots are not found.
  - ZH: 此演出使用保存在其项目文件夹中的文件：脉冲响应、采样、SOFA 文件和快照。新文件夹中没有这些文件。\n\n{count} 个文件，{size}，位于：\n{from}\n\n如果不复制，更改文件夹后卷积混响会立即静音，采样和快照也将找不到。
  - [ ] OK    Fix: 

- **`copyShowFiles.title`**
  - EN: Copy the show's files too?
  - ZH: 也复制演出的文件吗？
  - [ ] OK    Fix: 

- **`exportSystemConfig`**
  - EN: Export System Configuration
  - ZH: 导出系统配置
  - [ ] OK    Fix: 

- **`importSystemConfig`**
  - EN: Import System Configuration
  - ZH: 导入系统配置
  - [ ] OK    Fix: 

- **`reduce`**
  - EN: Reduce
  - ZH: 减少
  - [ ] OK    Fix: 

- **`reduceEffectChannels.message`**
  - EN: Reducing from {current} to {new} effects channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - ZH: 从 {current} 减少到 {new} 个效果通道将删除通道 {channels} 的设置。\n\n此操作无法撤销。
  - [ ] OK    Fix: 

- **`reduceEffectChannels.title`**
  - EN: Reduce Effects Channels?
  - ZH: 减少效果通道?
  - [ ] OK    Fix: 

- **`reduceInputChannels.messageList`**
  - EN: The last channel(s) of that type in the display order will be removed, with their settings:\n\n{rows}\n\nOnce the session is in use their numbers are retired and the remaining channels keep theirs, so the patch, snapshots and cues stay valid.\n\nThis cannot be undone, and it clears the undo history of every tab.
  - ZH: 显示顺序中该类型的最后几个通道将连同其设置一起被移除:\n\n{rows}\n\n会话使用后，这些编号将作为空缺保留，其余通道保留各自编号，因此跳线、快照和提示仍然有效。\n\n此操作无法撤销，并会清除所有选项卡的撤销历史。
  - [ ] OK    Fix: 

- **`reduceInputChannels.row`**
  - EN:   {channel}
  - ZH:   {channel}
  - [ ] OK    Fix: 

- **`reduceInputChannels.title`**
  - EN: Reduce Input Channels?
  - ZH: 减少Input Channels?
  - [ ] OK    Fix: 

- **`reduceOutputChannels.message`**
  - EN: Reducing from {current} to {new} output channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - ZH: 从 {current} 减少到 {new} 个输出通道将删除通道 {channels} 的设置。\n\n此操作无法撤销。
  - [ ] OK    Fix: 

- **`reduceOutputChannels.title`**
  - EN: Reduce Output Channels?
  - ZH: 减少Output Channels?
  - [ ] OK    Fix: 

- **`reduceReverbChannels.message`**
  - EN: Reducing from {current} to {new} reverb channels will remove settings for channels {start} to {end}.\n\nThis cannot be undone.
  - ZH: 从 {current} 减少到 {new} 个混响通道将删除通道 {start} 到 {end} 的设置。\n\n此操作无法撤销。
  - [ ] OK    Fix: 

- **`reduceReverbChannels.title`**
  - EN: Reduce Reverb Channels?
  - ZH: 减少Reverb Channels?
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - ZH: 选择项目文件夹
  - [ ] OK    Fix: 

- **`storeOverUnopened.message`**
  - EN: This folder holds a show that has not been opened since the app was started:\n{folder}\n\nStoring now replaces it with what is on the screen. To work on that show, cancel and use Reload Complete Configuration first.\n\nThe files that are replaced are kept in the folder's backups.
  - ZH: 此文件夹中有一个自应用启动后尚未打开的演出：\n{folder}\n\n现在保存会用屏幕上的内容替换它。要编辑该演出，请取消，并先使用“Reload Complete Configuration”。\n\n被替换的文件会保留在该文件夹的备份中。
  - [ ] OK    Fix: 

- **`storeOverUnopened.replace`**
  - EN: Replace it
  - ZH: 替换
  - [ ] OK    Fix: 

- **`storeOverUnopened.title`**
  - EN: Replace the show in this folder?
  - ZH: 替换此文件夹中的演出？
  - [ ] OK    Fix: 

## `systemConfig.effectList`

- **`deleteMessage`**
  - EN: Remove effects channel {number} ({name})? Its chain, its settings and the sends into it and from it are discarded. The other channels keep theirs, and once the session is in use also their numbers.
  - ZH: 移除效果通道 {number}（{name}）？其效果链、设置以及进出它的发送将被丢弃。其他通道保留各自的内容，会话一旦开始使用，也保留各自的编号。
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Effects Channel
  - ZH: 移除效果通道
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag effects channels to change their order; select several to move them together. Fresh session: the numbers follow this order. Sends and mutes always stay with their channel.
  - ZH: 拖动效果通道以更改顺序；可多选后一起移动。全新会话: 编号跟随此顺序。发送和静音始终跟随各自的通道。
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag effects channels to change their order; select several to move them together. Session in use: numbers are permanent, and a new channel gets the next free one wherever you put it. Each channel keeps its chain, its mutes and the sends into it and from it, and snapshots, cues and remotes keep pointing at it.
  - ZH: 拖动效果通道以更改顺序；可多选后一起移动。会话使用中: 编号已固定，新通道无论放在哪里都使用下一个空闲编号。每个通道保留其效果链、静音以及进出它的发送，快照、提示和遥控仍指向同一通道。
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} effects channels
  - ZH: {count} 个效果通道
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Effects Channels
  - ZH: 排列效果通道
  - [ ] OK    Fix: 

## `systemConfig.help`

- **`algorithm`**
  - EN: Select the rendering algorithm from the menu.
  - ZH: 从菜单中选择渲染算法。
  - [ ] OK    Fix: 

- **`audioPatch`**
  - EN: Opens the Audio Interface and Patching Window.
  - ZH: 打开音频接口和路由窗口。
  - [ ] OK    Fix: 

- **`binauralAdvanced`**
  - EN: Open the listener geometry panel: lateral offset, ear height, head radius, listener angle, and manual head orientation (used when no tracker is active).
  - ZH: 打开听者几何面板：侧向偏移、耳部高度、头部半径、听者角度，以及手动头部朝向（无追踪器启用时使用）。
  - [ ] OK    Fix: 

- **`binauralAdvancedClose`**
  - EN: Close the listener geometry panel.
  - ZH: 关闭听者几何面板。
  - [ ] OK    Fix: 

- **`binauralAngle`**
  - EN: Where the listener SITS on a circle around the stage origin (degrees, 0 = the audience side, straight in front of the stage). They always face the origin, so this does not turn the head — it walks the listener around the room, changing the distance to every source. To turn the head, use Head Yaw (or Orientation Y/P/R in the Listener Geometry panel). Yaw is measured from this seat, so changing Orbit also re-aims a head tracker’s zero.
  - ZH: 双声道听者视角的水平旋转 (度，0 = 面向舞台)。
  - [ ] OK    Fix: 

- **`binauralAtten`**
  - EN: Overall level offset for binaural output (dB).
  - ZH: 双声道输出的整体电平偏移 (dB)。
  - [ ] OK    Fix: 

- **`binauralAttitude`**
  - EN: Live head attitude from the active tracker (yaw, pitch, roll in degrees). Shows 'no face tracked' while the webcam does not see you.
  - ZH: 当前追踪器给出的实时头部姿态（偏航、俯仰、横滚，单位为度）。摄像头看不到您时显示“no face tracked”。
  - [ ] OK    Fix: 

- **`binauralDelay`**
  - EN: Additional delay for binaural output (milliseconds).
  - ZH: 双声道输出的额外延迟 (毫秒)。
  - [ ] OK    Fix: 

- **`binauralDistance`**
  - EN: Distance of binaural listener from stage origin (meters).
  - ZH: 双声道听者距舞台原点的距离 (米)。
  - [ ] OK    Fix: 

- **`binauralEnable`**
  - EN: Enable or disable the binaural renderer processing.
  - ZH: 启用或禁用双声道渲染器处理。
  - [ ] OK    Fix: 

- **`binauralHeadRadius`**
  - EN: Head radius for the structural HRTF model (centimeters). Larger heads produce larger interaural time differences.
  - ZH: 结构化 HRTF 模型的头部半径（厘米）。头越大，双耳时间差越大。
  - [ ] OK    Fix: 

- **`binauralHeight`**
  - EN: Ear height of the binaural listener (meters). HRTF modes only.
  - ZH: 双耳听者的耳部高度（米）。仅限 HRTF 模式。
  - [ ] OK    Fix: 

- **`binauralListenerX`**
  - EN: Sideways offset of the binaural listener from the seat Orbit and Distance place them at (meters, positive = to the listener’s right). HRTF modes only.
  - ZH: 双耳听者相对于座位的侧向偏移，座位由 Orbit 和 Listener Distance 确定（米，正值 = 听者右侧）。仅限 HRTF 模式。
  - [ ] OK    Fix: 

- **`binauralMode`**
  - EN: Binaural rendering algorithm: ORTF (legacy) virtual microphone pair, Structural HRTF (parametric head model), or SOFA file (measured HRTFs).
  - ZH: 双耳渲染算法：ORTF (legacy) 虚拟麦克风对、Structural HRTF（参数化头部模型）或 SOFA file（实测 HRTF）。
  - [ ] OK    Fix: 

- **`binauralOrientation`**
  - EN: Manual head orientation offsets from facing the origin: yaw, pitch, roll (degrees). These turn the head on the spot — unlike Orbit, which moves the seat. Ignored while a head tracker is active.
  - ZH: 相对于面向原点的手动头部朝向偏移：偏航、俯仰、横滚（度）。这些参数是让头部原地转动 —— 不同于 Orbit 移动座位。头部追踪器启用时忽略。
  - [ ] OK    Fix: 

- **`binauralOutput`**
  - EN: Select output channel pair for binaural monitoring. Off disables binaural output.
  - ZH: 选择用于双声道监听的输出通道对。Off 禁用双声道输出。
  - [ ] OK    Fix: 

- **`binauralSetZero`**
  - EN: Look at the stage center, then click to calibrate the head tracker's zero orientation. Webcam tracking takes a moment to start after selecting it.
  - ZH: 注视舞台中心，然后点击以校准头部追踪器的零点朝向。选择摄像头追踪后需要片刻才能启动。
  - [ ] OK    Fix: 

- **`binauralSofa`**
  - EN: HRTF set for the SOFA render mode: the built-in SADIE II KU100 or a custom SOFA file stored in the project's sofa folder.
  - ZH: SOFA 渲染模式使用的 HRTF 集：内置的 SADIE II KU100，或存放在项目 sofa 文件夹中的自定义 SOFA 文件。
  - [ ] OK    Fix: 

- **`binauralTracker`**
  - EN: Head orientation source: manual (yaw/pitch/roll controls) or a connected head tracker. Tracker attitude bypasses parameter damping for immediate response.
  - ZH: 头部朝向来源：手动（偏航/俯仰/横滚控件）或已连接的头部追踪器。追踪器姿态绕过参数阻尼，以获得即时响应。
  - [ ] OK    Fix: 

- **`binauralYaw`**
  - EN: Turns the listener’s head on the spot, without moving the seat (degrees, 0 = facing the stage origin, positive = turning right). Mirrors the live tracked yaw and is locked while a head tracker is active. HRTF modes only.
  - ZH: 让听者的头部原地转动，不移动座位（度，0 = 面向舞台原点，正值 = 向右转）。反映实时追踪的偏航，头部追踪器启用时锁定。仅限 HRTF 模式。
  - [ ] OK    Fix: 

- **`clearSolo`**
  - EN: Clear all input solo states.
  - ZH: 清除所有输入的独听状态。
  - [ ] OK    Fix: 

- **`colorScheme`**
  - EN: Select the color scheme: Default (dark gray), Black (pure black for OLED displays), or Light (daytime use).
  - ZH: 选择配色方案: 默认 (深灰色)、黑色 (适用于OLED显示屏) 或浅色 (日间使用)。
  - [ ] OK    Fix: 

- **`copySystemInfo`**
  - EN: Copy detailed system information to the clipboard for support requests.
  - ZH: 将详细的系统信息复制到剪贴板以用于支持请求。
  - [ ] OK    Fix: 

- **`diagnosticsToggle`**
  - EN: Long-press to show or hide the diagnostic tools (export logs, open log folder, copy system info, report issue).
  - ZH: 长按以显示或隐藏诊断工具 (导出日志、打开日志文件夹、复制系统信息、报告问题)。
  - [ ] OK    Fix: 

- **`dialsAndButtons`**
  - EN: Select the hardware controller for dials and buttons: Stream Deck+.
  - ZH: 为旋钮和按钮选择硬件控制器: Stream Deck+。
  - [ ] OK    Fix: 

- **`domeElevation`**
  - EN: Dome elevation angle: 180 = hemisphere, 360 = full sphere.
  - ZH: 穹顶仰角: 180 = 半球, 360 = 全球。
  - [ ] OK    Fix: 

- **`editChannels`**
  - EN: Arrange the input channels: drag to interleave mono and stereo channels in any order, or remove a specific channel. On a fresh session the numbers follow the display order; they become permanent once the session is in use — a project loaded, the Inputs or Map tab opened, the patch window opened, a snapshot stored, or external control connected. From then on a channel keeps its number wherever you drag it and a removed number is retired as a gap, so the patch, snapshots, QLab cues and DAW plug-in mappings never break. Locked when DSP is running.
  - ZH: 排列输入通道：拖动可以任意顺序交错单声道与立体声通道，或移除某个通道。在全新会话中，编号跟随显示顺序；会话一旦开始使用，编号即固定为永久 — 载入工程、打开 Inputs 或 Map 标签页、打开跳线窗口、保存快照，或连接外部控制。此后通道无论拖到哪里都保留其编号，被移除的编号作为空缺保留，因此跳线、快照、QLab提示和DAW插件映射永不失效。DSP运行时锁定。
  - [ ] OK    Fix: 

- **`editEffects`**
  - EN: Arrange the effects channels: drag to change their order, add one anywhere in the list, or remove a specific one. Sends and mutes stay with each channel. Locked when DSP is running.
  - ZH: 排列效果通道: 拖动更改顺序，在列表任意位置添加，或移除指定通道。发送和静音跟随各自的通道。DSP 运行时锁定。
  - [ ] OK    Fix: 

- **`editOutputs`**
  - EN: Arrange the outputs: drag to change their order, add one anywhere in the list, or remove a specific one. Mutes and the hardware patch stay with each speaker. Locked when DSP is running.
  - ZH: 排列输出: 拖动更改顺序，在列表任意位置添加，或移除指定输出。静音和硬件跳线跟随各自的扬声器。DSP 运行时锁定。
  - [ ] OK    Fix: 

- **`exportLogs`**
  - EN: Export diagnostic logs to a zip file for debugging or support.
  - ZH: 将诊断日志导出为 zip 文件以进行调试或支持。
  - [ ] OK    Fix: 

- **`exportSystem`**
  - EN: Export System Configuration to file (with file explorer window).
  - ZH: 将系统配置导出到文件 (使用文件浏览器)。
  - [ ] OK    Fix: 

- **`gpuPipelineDepth`**
  - EN: GPU pipeline depth in audio blocks. Adds depth x buffer/sample-rate of constant latency (pre-subtracted from WFS delays) and absorbs GPU stalls of the same length: deeper = immune to desktop/UI hiccups, shallower = lower latency. Applies live. Default 4.
  - ZH: 以音频块为单位的 GPU 管线深度。增加 depth x 缓冲/采样率的恒定延迟（已预先从 WFS 延迟中扣除），并吸收相同长度的 GPU 停顿：越深 = 越不受桌面/界面卡顿影响，越浅 = 延迟越低。实时生效。默认 4。
  - [ ] OK    Fix: 

- **`haasEffect`**
  - EN: Hass Effect to apply to the system. Will take into account the Latency Compensations (System, Input and Output).
  - ZH: 应用于系统的哈斯效应。将考虑延迟补偿 (系统、输入和输出)。
  - [ ] OK    Fix: 

- **`importSystem`**
  - EN: Import System Configuration from file (with file explorer window).
  - ZH: 从文件导入系统配置 (使用文件浏览器)。
  - [ ] OK    Fix: 

- **`inputChannels`**
  - EN: Number of mono input channels. Raising the count appends channels after the last one; lowering it removes the highest-numbered mono channels. Locked when DSP is running.
  - ZH: 单声道输入通道数。增加时在最后一个通道之后追加；减少时从编号最大的单声道通道开始移除。DSP运行时锁定。
  - [ ] OK    Fix: 

- **`language`**
  - EN: Select the user interface language. Changes take full effect after restarting the application.
  - ZH: 选择用户界面语言。重启应用程序后更改将完全生效。
  - [ ] OK    Fix: 

- **`levelMeter`**
  - EN: Opens the Level Meter Window.
  - ZH: 打开电平表窗口。
  - [ ] OK    Fix: 

- **`lightpadSetup`**
  - EN: Display the connected Roli Lightpads and allow for splitting them in 4 smaller pads.
  - ZH: 显示已连接的Roli Lightpad并允许将其分成4个较小的触控板。
  - [ ] OK    Fix: 

- **`masterLevel`**
  - EN: Master Level (affects all outputs).
  - ZH: Master Level (影响所有输出)。
  - [ ] OK    Fix: 

- **`openLogFolder`**
  - EN: Open the application's log folder in the system file explorer.
  - ZH: 在系统文件资源管理器中打开应用程序的日志文件夹。
  - [ ] OK    Fix: 

- **`originCenter`**
  - EN: Set origin to center of stage volume. Typical for Spherical Dome setups.
  - ZH: 将原点设置在舞台体积中心。适用于球形穹顶设置。
  - [ ] OK    Fix: 

- **`originCenterGround`**
  - EN: Set origin to center of stage at ground level. Typical for Surround or Cylindrical setups.
  - ZH: 将原点设置在舞台中心地面。适用于环绕声或圆柱形设置。
  - [ ] OK    Fix: 

- **`originDepth`**
  - EN: Origin Y offset from stage center (0 = centered, negative = front/downstage).
  - ZH: 原点Y偏移量 (0 = 居中, 负值 = 前方/舞台前)。
  - [ ] OK    Fix: 

- **`originDismissInputs`**
  - EN: Long press to dismiss and keep current input positions.
  - ZH: 长按以忽略并保持当前输入位置。
  - [ ] OK    Fix: 

- **`originDismissOutputs`**
  - EN: Long press to dismiss and keep current output positions.
  - ZH: 长按以忽略并保持当前输出位置。
  - [ ] OK    Fix: 

- **`originDismissReverbs`**
  - EN: Long press to dismiss and keep current reverb positions.
  - ZH: 长按以忽略并保持当前混响位置。
  - [ ] OK    Fix: 

- **`originFront`**
  - EN: Set origin to front center of stage. Typical for frontal stages.
  - ZH: 将原点设置在舞台前方中心。适用于正面舞台。
  - [ ] OK    Fix: 

- **`originHeight`**
  - EN: Origin Z offset from floor (0 = floor level, positive = above floor).
  - ZH: 原点Z偏移量 (0 = 地面, 正值 = 地面以上)。
  - [ ] OK    Fix: 

- **`originShiftInputs`**
  - EN: Long press to shift all input positions by the origin change.
  - ZH: 长按以根据原点变化移动所有输入位置。
  - [ ] OK    Fix: 

- **`originShiftOutputs`**
  - EN: Long press to shift all output positions by the origin change.
  - ZH: 长按以根据原点变化移动所有输出位置。
  - [ ] OK    Fix: 

- **`originShiftReverbs`**
  - EN: Long press to shift all reverb positions by the origin change.
  - ZH: 长按以根据原点变化移动所有混响位置。
  - [ ] OK    Fix: 

- **`originWidth`**
  - EN: Origin X offset from stage center (0 = centered, negative = left).
  - ZH: 原点X偏移量 (0 = 居中, 负值 = 左侧)。
  - [ ] OK    Fix: 

- **`outputChannels`**
  - EN: Number of Output Channels.
  - ZH: Output Channels数量。
  - [ ] OK    Fix: 

- **`positionControl`**
  - EN: Select the hardware controller for position control: Space Mouse, Joystick, or Game Pad. With a Space Mouse, holding Shift on a stereo input turns twist into the stereo axis and push/pull into the stereo width.
  - ZH: 为位置控制选择硬件控制器: Space Mouse、操纵杆或游戏手柄。 使用Space Mouse时，在立体声输入上按住Shift，扭转变为立体声轴，按压/上提变为立体声宽度。
  - [ ] OK    Fix: 

- **`processing`**
  - EN: Lock all I/O parameters and start the DSP. Long press to stop the DSP.
  - ZH: 锁定所有输入/输出参数并启动DSP。长按停止DSP。
  - [ ] OK    Fix: 

- **`quickLongPress`**
  - EN: Long press duration. Instead of confirmation windows this software uses long presses.
  - ZH: 长按持续时间。此软件使用长按代替确认窗口。
  - [ ] OK    Fix: 

- **`reloadComplete`**
  - EN: Reload Complete Configuration from files.
  - ZH: 从文件重新加载完整配置。
  - [ ] OK    Fix: 

- **`reloadCompleteBackup`**
  - EN: Reload Complete Configuration from backup files.
  - ZH: 从备份文件重新加载完整配置。
  - [ ] OK    Fix: 

- **`reloadSystem`**
  - EN: Reload System Configuration from file.
  - ZH: 从文件重新加载系统配置。
  - [ ] OK    Fix: 

- **`reloadSystemBackup`**
  - EN: Reload System Configuration from backup file.
  - ZH: 从备份文件重新加载系统配置。
  - [ ] OK    Fix: 

- **`remoteSetup`**
  - EN: Select the number of pads in the Remote's XY Pads tab.
  - ZH: 选择Remote XY Pads选项卡中的触控板数量。
  - [ ] OK    Fix: 

- **`reportIssue`**
  - EN: Open the WFS-DIY GitHub issues page in your default browser.
  - ZH: 在默认浏览器中打开 WFS-DIY 的 GitHub 问题页面。
  - [ ] OK    Fix: 

- **`reverbChannels`**
  - EN: Number of Reverb Channels.
  - ZH: Reverb Channels数量。
  - [ ] OK    Fix: 

- **`sampler`**
  - EN: Enable or disable the Sampler feature for input channels.
  - ZH: 启用或禁用输入通道的采样器功能。选择控制器: Lightpad 或遥控器。
  - [ ] OK    Fix: 

- **`screenReader`**
  - EN: Enable or disable screen reader announcements. When enabled, parameter names and values are announced on hover, and help text is read after a few seconds.
  - ZH: 启用或禁用屏幕阅读器播报。启用后, 悬停时会播报参数名称和值, 几秒后会朗读帮助文本。
  - [ ] OK    Fix: 

- **`screenRendering`**
  - EN: Accelerated draws the windows on the graphics card. Compatible draws them on the CPU, so a video call that shares a single window (such as Zoom) shows them live, and opens menus inside the window. Compatible uses more CPU: go back to Accelerated for shows. Always Accelerated at launch.
  - ZH: Accelerated 模式用显卡绘制窗口。Compatible 模式用CPU绘制，使只共享单个窗口的视频通话（如Zoom）也能实时显示，并在窗口内打开菜单。Compatible 模式占用更多CPU：演出时请切回 Accelerated。每次启动时均为 Accelerated。
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select the Location of the Current Project Folder where to store files.
  - ZH: 选择当前项目文件夹的存储位置。
  - [ ] OK    Fix: 

- **`showLocation`**
  - EN: Location of the current show.
  - ZH: 当前演出的地点。
  - [ ] OK    Fix: 

- **`showName`**
  - EN: Name of the current show.
  - ZH: 当前演出的名称。
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - ZH: 单选：一次只听一个输入。多选：可同时听多个输入。
  - [ ] OK    Fix: 

- **`speedOfSound`**
  - EN: Speed of Sound (related to the temperature).
  - ZH: Speed of Sound (与温度相关)。
  - [ ] OK    Fix: 

- **`stageDepth`**
  - EN: Depth of the stage in meters (Box shape only).
  - ZH: 舞台深度 (米) (仅限立方体形状)。
  - [ ] OK    Fix: 

- **`stageDiameter`**
  - EN: Diameter of the stage in meters (Cylinder and Dome shapes).
  - ZH: 舞台直径 (米) (圆柱体和穹顶形状)。
  - [ ] OK    Fix: 

- **`stageDismiss`**
  - EN: Long press to dismiss and keep current input positions.
  - ZH: 长按以忽略并保持当前输入位置。
  - [ ] OK    Fix: 

- **`stageFit`**
  - EN: Long press to move outlier inputs back within the new stage bounds.
  - ZH: 长按以将超出范围的输入移回新舞台边界内。
  - [ ] OK    Fix: 

- **`stageHeight`**
  - EN: Height of the stage in meters (Box and Cylinder shapes).
  - ZH: 舞台高度 (米) (立方体和圆柱体形状)。
  - [ ] OK    Fix: 

- **`stageScale`**
  - EN: Long press to scale all input positions proportionally to the new stage dimensions.
  - ZH: 长按以按比例缩放所有输入位置至新舞台尺寸。
  - [ ] OK    Fix: 

- **`stageShape`**
  - EN: Select the shape of the stage (Box, Cylinder, or Dome).
  - ZH: 选择舞台形状 (立方体、圆柱体或穹顶)。
  - [ ] OK    Fix: 

- **`stageWidth`**
  - EN: Width of the stage in meters (Box shape only).
  - ZH: 舞台宽度 (米) (仅限立方体形状)。
  - [ ] OK    Fix: 

- **`stereoInputChannels`**
  - EN: Number of stereo pair inputs. Each keeps one channel number and claims two hardware inputs (L and R) in the patch. Raising the count appends after the last channel; lowering it removes the highest-numbered stereo channels. Locked when DSP is running.
  - ZH: 立体声对输入的数量。每对保留一个通道编号，并在跳线中占用两个硬件输入（L和R）。增加时在最后一个通道之后追加；减少时从编号最大的立体声通道开始移除。DSP运行时锁定。
  - [ ] OK    Fix: 

- **`storeComplete`**
  - EN: Store Complete Configuration to files (with backup).
  - ZH: 将完整配置保存到文件 (含备份)。
  - [ ] OK    Fix: 

- **`storeSystem`**
  - EN: Store System Configuration to file (with backup).
  - ZH: 将系统配置保存到文件 (含备份)。
  - [ ] OK    Fix: 

- **`systemLatency`**
  - EN: Total latency of the system (Mixing board & Computer) / Specific Input and Output Latency/Delay can be set in the respective Input and Output settings.
  - ZH: 系统总延迟 (调音台和计算机) / 特定输入和输出延迟可在各自设置中设定。
  - [ ] OK    Fix: 

- **`temperature`**
  - EN: Temperature (gives the Speed of Sound).
  - ZH: 温度 (决定Speed of Sound)。
  - [ ] OK    Fix: 

- **`translationTier`**
  - EN: Choose how much of the interface is translated. 'Help & messages' keeps the controls in English and translates only the help text, messages and dialogs; 'Everything' translates the full interface including labels. Takes full effect after restarting.
  - ZH: 选择界面的翻译程度。“Help & messages”保持控件为英文，仅翻译帮助、消息和对话框；“Everything”翻译包括标签在内的整个界面。重启后完全生效。
  - [ ] OK    Fix: 

## `systemConfig.messages`

- **`configLoaded`**
  - EN: Complete configuration loaded.
  - ZH: 完整配置已加载。
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Configuration loaded from backup.
  - ZH: 已从备份加载配置。
  - [ ] OK    Fix: 

- **`configLoadedFromOlderBackup`**
  - EN: The newest backup cannot be read. Loaded the one of {time}.
  - ZH: 最新的备份无法读取。已加载 {time} 的备份。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Complete configuration saved.
  - ZH: 完整配置已保存。
  - [ ] OK    Fix: 

- **`copyingShowFiles`**
  - EN: Copying {count} files to the new folder. The show stays in the present one until they are there.
  - ZH: 正在将 {count} 个文件复制到新文件夹。复制完成前，演出仍留在当前文件夹。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ZH: 错误: {error}
  - [ ] OK    Fix: 

- **`languageChanged`**
  - EN: Language changed to: {language} (requires restart for full effect)
  - ZH: 语言已更改为: {language} (需要重启才能完全生效)
  - [ ] OK    Fix: 

- **`logDirNotFound`**
  - EN: Log directory not found
  - ZH: 未找到日志目录
  - [ ] OK    Fix: 

- **`logsExportFailed`**
  - EN: Failed to export logs
  - ZH: 导出日志失败
  - [ ] OK    Fix: 

- **`logsExported`**
  - EN: Logs exported to {path}
  - ZH: 日志已导出到 {path}
  - [ ] OK    Fix: 

- **`noBackupFilesFound`**
  - EN: No backup files found.
  - ZH: 未找到备份文件。
  - [ ] OK    Fix: 

- **`noRoomForShowFiles`**
  - EN: There is not enough room for the show's files there. The project folder is not changed.
  - ZH: 那里没有足够的空间存放演出的文件。项目文件夹未更改。
  - [ ] OK    Fix: 

- **`partialLoad`**
  - EN: Partial load: {error}
  - ZH: 部分加载: {error}
  - [ ] OK    Fix: 

- **`partialLoadFromBackup`**
  - EN: Partial load from backup: {error}
  - ZH: 从备份部分加载: {error}
  - [ ] OK    Fix: 

- **`restartBody`**
  - EN: Please restart the application for the language change to take full effect.
  - ZH: 请重启应用程序以使语言更改完全生效。
  - [ ] OK    Fix: 

- **`restartTitle`**
  - EN: Restart Required
  - ZH: 需要重启
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder first.
  - ZH: 请先选择项目文件夹。
  - [ ] OK    Fix: 

- **`selectLogExportFolder`**
  - EN: Select destination for log export
  - ZH: 选择日志导出目标文件夹
  - [ ] OK    Fix: 

- **`showFilesCopied`**
  - EN: {count} files copied, and the project folder is changed. Store Complete Configuration writes the show into it.
  - ZH: 已复制 {count} 个文件，项目文件夹已更改。“Store Complete Configuration”会将演出写入其中。
  - [ ] OK    Fix: 

- **`showFilesNotCopied`**
  - EN: {count} files could not be copied, {file} among them. The project folder is not changed.
  - ZH: 有 {count} 个文件无法复制，其中包括 {file}。项目文件夹未更改。
  - [ ] OK    Fix: 

- **`sofaNotUsable`**
  - EN: The SOFA file cannot be used, the headphones go on with the set they had. {status}
  - ZH: 此 SOFA 文件无法使用，耳机继续使用原来的数据集。{status}
  - [ ] OK    Fix: 

- **`sofaShortened`**
  - EN: SOFA file loaded, shortened. {status}
  - ZH: SOFA 文件已加载，但被截短。{status}
  - [ ] OK    Fix: 

- **`systemConfigExported`**
  - EN: System configuration exported.
  - ZH: 系统配置已导出。
  - [ ] OK    Fix: 

- **`systemConfigFileNotFound`**
  - EN: System configuration file not found.
  - ZH: 未找到系统配置文件。
  - [ ] OK    Fix: 

- **`systemConfigImported`**
  - EN: System configuration imported.
  - ZH: 系统配置已导入。
  - [ ] OK    Fix: 

- **`systemConfigLoaded`**
  - EN: System configuration loaded.
  - ZH: 系统配置已加载。
  - [ ] OK    Fix: 

- **`systemConfigLoadedFromBackup`**
  - EN: System configuration loaded from backup.
  - ZH: 已从备份加载系统配置。
  - [ ] OK    Fix: 

- **`systemConfigSaved`**
  - EN: System configuration saved.
  - ZH: 系统配置已保存。
  - [ ] OK    Fix: 

- **`systemConfigSavedWithoutList`**
  - EN: System configuration stored, without the channels added or deleted since the last store: Store Complete Configuration stores those.
  - ZH: 系统配置已保存，不包括上次保存后添加或删除的通道：这些由“Store Complete Configuration”保存。
  - [ ] OK    Fix: 

- **`systemInfoCopied`**
  - EN: System info copied to clipboard
  - ZH: 系统信息已复制到剪贴板
  - [ ] OK    Fix: 

- **`translationTierChanged`**
  - EN: Translation set to: {tier} (requires restart for full effect)
  - ZH: 翻译已设置为：{tier}（需要重启才能完全生效）
  - [ ] OK    Fix: 

## `systemConfig.outputList`

- **`deleteMessage`**
  - EN: Remove output {number} ({name})? Its settings and its mutes are discarded. The other outputs keep their mutes and their hardware outputs, and once the session is in use also their numbers.
  - ZH: 移除输出 {number}（{name}）？其设置和静音将被丢弃。其他输出保留各自的静音和硬件输出，会话一旦开始使用，也保留各自的编号。
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Output
  - ZH: 移除输出
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag outputs to change their order; select several to move them together. Fresh session: the numbers follow this order. Mutes and hardware outputs always stay with their speaker.
  - ZH: 拖动输出以更改顺序；可多选后一起移动。全新会话: 编号跟随此顺序。静音和硬件输出始终跟随各自的扬声器。
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag outputs to change their order; select several to move them together. Session in use: numbers are permanent, and a new output gets the next free one wherever you put it. Each speaker keeps its mutes and its hardware output, and snapshots, cues and remotes keep pointing at it.
  - ZH: 拖动输出以更改顺序；可多选后一起移动。会话使用中: 编号已固定，新输出无论放在哪里都使用下一个空闲编号。每只扬声器保留其静音和硬件输出，快照、提示和遥控仍指向同一只扬声器。
  - [ ] OK    Fix: 

- **`hintOnOff`**
  - EN: The switch on a row turns that output off for the whole show, or back on. Off, it is silent and hidden, and keeps its number, its mutes and its array settings. On a selected row, the whole selection follows.
  - ZH: 每行的开关可在整场演出中关闭该输出，或重新打开。关闭后，它静音并隐藏，但保留其编号、静音和阵列设置。在已选中的行上操作时，整个选择一起切换。
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} outputs
  - ZH: {count} 个输出
  - [ ] OK    Fix: 

- **`statusOff`**
  - EN: {count} outputs, {off} switched off
  - ZH: {count} 个输出，{off} 个已关闭
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Outputs
  - ZH: 排列输出
  - [ ] OK    Fix: 

## `systemImport`

- **`hint`**
  - EN: Each group becomes an output array, and each row in it one output. Untick what you do not need, drag rows to another place or group, double-click a name to change it.
  - ZH: 每个组成为一个输出阵列，其中每一行成为一个输出。取消勾选不需要的内容，将行拖到其他位置或组，双击名称可修改。
  - [ ] OK    Fix: 

- **`noFile`**
  - EN: No file is open.
  - ZH: 未打开文件。
  - [ ] OK    Fix: 

- **`tiltHelp`**
  - EN: An output plays the sources behind it. Level suits arrays in front of a stage: with the tilt of a speaker that looks down, the front of the stage would be left out. As hung suits a dome, where the speakers look at one point from all around.
  - ZH: 一个输出播放位于其后方的声源。水平适合舞台前方的阵列：若采用朝下扬声器的俯仰角，舞台前部会被排除在外。按实际安装适合穹顶布置，其中扬声器从四周指向同一点。
  - [ ] OK    Fix: 

- **`windowTitle`**
  - EN: Import a Speaker System
  - ZH: 导入扬声器系统
  - [ ] OK    Fix: 

## `systemImport.problems`

- **`cannotRead`**
  - EN: {file} could not be read.
  - ZH: 无法读取 {file}。
  - [ ] OK    Fix: 

- **`damaged`**
  - EN: {file} is damaged or not complete.
  - ZH: {file} 已损坏或不完整。
  - [ ] OK    Fix: 

- **`noSpeakers`**
  - EN: There are no speakers in {file}.
  - ZH: {file} 中没有扬声器。
  - [ ] OK    Fix: 

- **`notRecognised`**
  - EN: {file} is not a file of a system that can be imported. d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol) can.
  - ZH: {file} 不是可导入系统的文件。可以导入 d&b ArrayCalc 工程 (.dbpr)、L-Acoustics Soundvision 报告 (.pdf) 和 Holophonix 预设 (.hol)。
  - [ ] OK    Fix: 

- **`soundvision`**
  - EN: Soundvision projects are encrypted and cannot be read. Make a report of the project in Soundvision and open that PDF instead of {file}.
  - ZH: Soundvision 工程是加密的，无法读取。请在 Soundvision 中为该工程生成报告，并打开该 PDF，而不是 {file}。
  - [ ] OK    Fix: 

## `systemImport.status`

- **`added`**
  - EN: {count} outputs will be added.
  - ZH: 将添加 {count} 个输出。
  - [ ] OK    Fix: 

- **`formats`**
  - EN: Opens d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol).
  - ZH: 可打开 d&b ArrayCalc 工程 (.dbpr)、L-Acoustics Soundvision 报告 (.pdf) 和 Holophonix 预设 (.hol)。
  - [ ] OK    Fix: 

- **`notFed`**
  - EN: {count} are unticked because the DS100 does not feed them.
  - ZH: {count} 只未勾选，因为 DS100 没有向它们送信号。
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: Nothing is ticked.
  - ZH: 没有勾选任何内容。
  - [ ] OK    Fix: 

- **`range`**
  - EN: {count} speakers, for outputs {first} to {last}: name, array, position, orientation and pitch will be replaced.
  - ZH: {count} 只扬声器，对应输出 {first} 至 {last}：名称、阵列、位置、朝向和俯仰角将被替换。
  - [ ] OK    Fix: 

- **`stopFirst`**
  - EN: {count} more outputs are needed: stop the processing first.
  - ZH: 还需要 {count} 个输出：请先停止处理。
  - [ ] OK    Fix: 

- **`tooFar`**
  - EN: {count} are more than {limit} m from the origin and will be held at that limit.
  - ZH: {count} 只距原点超过 {limit} m，将停在该界限处。
  - [ ] OK    Fix: 

- **`tooMany`**
  - EN: There can be no more than {most} outputs.
  - ZH: 输出不能超过 {most} 个。
  - [ ] OK    Fix: 

- **`written`**
  - EN: {count} outputs written. Undo on the Outputs tab takes them back.
  - ZH: 已写入 {count} 个输出。可在 Outputs 选项卡中撤销。
  - [ ] OK    Fix: 

## `updateBanner`

- **`available`**
  - EN: WFS-DIY v{version} is available!
  - ZH: WFS-DIY v{version} 现已可用！
  - [ ] OK    Fix: 

## `wizard.buttons`

- **`gettingStartedHelp`**
  - EN: Help cards guiding you through the first parameters to adjust when starting a new project
  - ZH: 帮助卡片，引导您完成新项目启动时需要调整的第一批参数
  - [ ] OK    Fix: 

## `wizard.steps`

- **`audioDevice.description`**
  - EN: Select your audio driver and device, set the sample rate and buffer size. Check the patch routing and test your outputs. Close this window when done.
  - ZH: 选择音频驱动程序和设备，设置采样率和缓冲区大小。检查跳线并测试输出。完成后关闭此窗口。
  - [ ] OK    Fix: 

- **`audioDevice.title`**
  - EN: Configure the Audio Interface
  - ZH: 配置音频接口
  - [ ] OK    Fix: 

- **`audioInterface.description`**
  - EN: Click the button above or press Next to open the Audio Interface window.
  - ZH: 点击上方按钮或按 Next 打开 Audio Interface 窗口。
  - [ ] OK    Fix: 

- **`audioInterface.title`**
  - EN: Open the Audio Interface
  - ZH: 打开音频接口
  - [ ] OK    Fix: 

- **`configureOutputs.description`**
  - EN: Use the array presets and geometry tools to calculate speaker positions for your arrays. Close this window when done.
  - ZH: 使用阵列预设和几何工具计算扬声器位置。完成后关闭此窗口。
  - [ ] OK    Fix: 

- **`configureOutputs.title`**
  - EN: Configure Output Positions
  - ZH: 配置输出位置
  - [ ] OK    Fix: 

- **`exploreInputs.description`**
  - EN: Click an input on the map to select it, or lasso several to move them together. Drag to position your sources. Zoom with the mouse wheel or pinch gesture, pan with right-drag or two-finger drag. Add inputs, group them into clusters, and shape your sound field. You can also control positions with a keyboard, SpaceMouse, or other external controllers. Have fun!
  - ZH: 点击地图上的输入进行选择，或用套索选择多个。拖动定位您的声源。用鼠标滚轮或捏合手势缩放，用右键拖动或双指拖动平移。添加输入，将它们分组为集群，塑造您的声场。您还可以用键盘、SpaceMouse或其他控制器控制位置。尽情享受！
  - [ ] OK    Fix: 

- **`exploreInputs.title`**
  - EN: Start Creating!
  - ZH: 开始创作！
  - [ ] OK    Fix: 

- **`inputChannels.description`**
  - EN: How many audio sources will you be spatializing? Set Mono Inputs for single sources such as voices and instruments, and Stereo Inputs for stereo feeds such as playback, keyboards or submixes. A stereo input keeps one channel number and takes two hardware inputs, L and R.\nBenefits: the pair moves, joins clusters and is recalled as one source, and it plays as two sources spread by its Width, so the stereo image stays wide across the array.\nLimits: the image between the two sides holds best near the middle of the audience; listeners off to one side mostly hear the nearer side. The whole mix moves together, Floor Reflections, Live Source Tamer, Gradient Maps and Sampler do not apply, and 8 pairs is the maximum. When a source must be placed precisely, use mono stems.\nCPU load: each stereo input is rendered as 6 sources (the total appears next to the stereo count), so estimate about the load of 6 mono inputs for each one.
  - ZH: 您将空间化多少个音频源？人声、乐器等单一声源请设置 Mono Inputs，回放、键盘、子混音等立体声信号请设置 Stereo Inputs。一个立体声输入只占一个通道编号，并使用两个硬件输入（L 和 R）。\n优点：这一对作为一个声源移动、加入集群和调用，并由按其 Width 分开的两个声源播放，因此立体声声像在整个阵列上保持宽阔。\n局限：左右之间的声像在观众区中部附近最稳定；坐在一侧的听众主要听到较近的一侧。整个混音一起移动；Floor Reflections、Live Source Tamer、Gradient Maps 和 Sampler 不可用；最多 8 对。需要精确定位声源时，请使用单声道分轨。\nCPU 负载：每个立体声输入按 6 个声源渲染（总数显示在立体声数量旁边），因此每个立体声输入请预估约 6 个单声道输入的负载。
  - [ ] OK    Fix: 

- **`inputChannels.title`**
  - EN: Set Mono and Stereo Inputs
  - ZH: 设置单声道和立体声输入
  - [ ] OK    Fix: 

- **`originPoint.description`**
  - EN: The origin is the reference point for all coordinates. Use the preset buttons or enter custom values. 'Front' places it at the audience edge.
  - ZH: 原点是所有坐标的参考点。使用预设按钮或输入自定义值。'Front'将其放置在观众边缘。
  - [ ] OK    Fix: 

- **`originPoint.title`**
  - EN: Set the Origin Point
  - ZH: 设置原点
  - [ ] OK    Fix: 

- **`outputChannels.description`**
  - EN: Set the number of output channels to match your speaker array.\nEach output corresponds to one physical speaker.
  - ZH: 根据您的扬声器阵列设置输出通道数。\n每个输出对应一个物理扬声器。
  - [ ] OK    Fix: 

- **`outputChannels.title`**
  - EN: Set Output Channels
  - ZH: 设置输出通道数
  - [ ] OK    Fix: 

- **`projectFolder.description`**
  - EN: Choose a folder to store your WFS project files. This will hold configurations, snapshots, IR files, and samples. Click the button to open the folder selector.
  - ZH: 选择一个文件夹来存储您的WFS项目文件。它将保存配置、快照、IR文件和采样。点击按钮打开文件夹选择器。
  - [ ] OK    Fix: 

- **`projectFolder.title`**
  - EN: Select a Project Folder
  - ZH: 选择项目文件夹
  - [ ] OK    Fix: 

- **`reverbChannels.description`**
  - EN: Reverb channels add room simulation. Set to 0 if you don't need reverb.
  - ZH: 混响通道添加房间模拟。如果不需要混响，请设置为0。
  - [ ] OK    Fix: 

- **`reverbChannels.title`**
  - EN: Set Reverb Channels
  - ZH: 设置混响通道数
  - [ ] OK    Fix: 

- **`stageConfig.description`**
  - EN: Set the shape and dimensions of your performance space. Choose box, cylinder, or dome, then enter the size in meters.
  - ZH: 设置演出空间的形状和尺寸。选择 Box、Cylinder 或 Dome，然后以米为单位输入尺寸。
  - [ ] OK    Fix: 

- **`stageConfig.title`**
  - EN: Define the Stage
  - ZH: 定义舞台
  - [ ] OK    Fix: 

- **`startProcessing.description`**
  - EN: You're all set! Long-press the Processing button to start the WFS engine. You can also start the Binaural Renderer for headphone monitoring.
  - ZH: 一切就绪！长按 Processing 按钮启动 WFS 引擎。您也可以启动 Binaural Renderer 进行耳机监听。
  - [ ] OK    Fix: 

- **`startProcessing.title`**
  - EN: Start the WFS Engine
  - ZH: 启动WFS引擎
  - [ ] OK    Fix: 

- **`wizardOfOutZ.description`**
  - EN: Click the Wizard of OutZ button or press Next to open the output array helper.
  - ZH: 点击 Wizard of OutZ 按钮或按 Next 打开定位助手。
  - [ ] OK    Fix: 

- **`wizardOfOutZ.title`**
  - EN: Position Your Outputs
  - ZH: 定位输出
  - [ ] OK    Fix:
