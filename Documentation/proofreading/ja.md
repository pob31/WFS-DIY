# Proofreading checklist — Japanese (日本語)

Locale: `ja`  |  Total keys: 1310  |  Source: `Resources/lang/en.json` vs `Resources/lang/ja.json`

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
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.server`

- **`copyUrlConfirm`**
  - EN: MCP URL copied to clipboard: {url}
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.toast`

- **`moreOlder`**
  - EN: …and {count} older
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.tooltips`

- **`aiToggle`**
  - EN: Master switch for the whole MCP integration. When OFF every AI tool call is refused; when ON, normal tier handling applies (the critical-actions toggle still controls destructive calls separately).
  - JA: MCP統合全体のメインスイッチ。OFFの場合、すべてのAIツール呼び出しが拒否されます。ONの場合、通常のティア処理が適用されます（クリティカルアクションのトグルは破壊的な呼び出しを別途制御します）。
  - [ ] OK    Fix: 

- **`gate`**
  - EN: Allow destructive AI actions (channel-count changes, port reconfigure, runDSP, etc.) AND skip the per-call confirm handshake for less-destructive tier-2 actions while open. Acts as a superset of the Tier 2 auto-confirm toggle. The red fill drains over 5 minutes, then auto-blocks again.
  - JA: 破壊的なAIアクション（チャンネル数の変更、ポート再設定、runDSPなど）を許可し、ティア2の破壊性が低いアクションでは開いている間呼び出しごとの確認ハンドシェイクをスキップします。ティア2自動確認トグルのスーパーセットとして機能します。赤い塗りつぶしは5分かけて減り、その後自動的に再度ブロックされます。
  - [ ] OK    Fix: 

- **`openHistory`**
  - EN: Open the AI History window: scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.
  - JA: AI履歴ウィンドウを開く: 最近のすべてのAI変更を行ごとに元に戻す/やり直し可能なステップバイステップカーソル付きのスクロール可能なタイムライン。
  - [ ] OK    Fix: 

- **`urlButton`**
  - EN: Click to copy the MCP server URL. Useful for Claude Code (claude mcp add wfs-diy <URL> -t http) or any MCP client that takes a URL. Claude Desktop instead uses the JSON config snippet — open the (?) help card.
  - JA: クリックしてMCPサーバーURLをコピー。Claude Code（claude mcp add wfs-diy <URL> -t http）またはURLを受け付けるあらゆるMCPクライアントで便利。Claude Desktopは代わりにJSON設定スニペットを使用 — (?)ヘルプカードを開いてください。
  - [ ] OK    Fix: 

## `ai.undo`

- **`errorPrefix`**
  - EN: AI {verb}: {message}
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.errors`

- **`fieldNotNumber`**
  - EN: A field outlined in red holds no number.
  - JA: 赤枠の欄に数値が入っていません。
  - [ ] OK    Fix: 

- **`noPositions`**
  - EN: No positions to apply. Check geometry parameters.
  - JA: 適用する位置がありません。ジオメトリパラメータを確認してください。
  - [ ] OK    Fix: 

- **`notEnoughOutputs`**
  - EN: Not enough output channels! Need {count} starting from {start}
  - JA: 出力チャンネルが足りません！{start}から{count}個必要です
  - [ ] OK    Fix: 

- **`prefix`**
  - EN: Error: 
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`speakerCountZero`**
  - EN: Number of speakers must be greater than 0
  - JA: スピーカー数は0より大きくする必要があります
  - [ ] OK    Fix: 

## `arrayHelper.status`

- **`applied`**
  - EN: Applied {count} speakers to Array {array}. Ready for next array.
  - JA: {count}個のスピーカーをアレイ{array}に適用しました。次のアレイの準備完了。
  - [ ] OK    Fix: 

- **`calculated`**
  - EN: Calculated {count} positions
  - JA: {count}個の位置を計算しました
  - [ ] OK    Fix: 

- **`ready`**
  - EN: Ready
  - JA: 準備完了
  - [ ] OK    Fix: 

## `audioPatch.deviceLost`

- **`back`**
  - EN: {device} is back.
  - JA: {device} が戻りました。
  - [ ] OK    Fix: 

- **`goOnWithoutInput`**
  - EN: Go on without input
  - JA: 入力なしで続ける
  - [ ] OK    Fix: 

- **`input`**
  - EN: The input {device} is gone, and {output} is silent until it is back.
  - JA: 入力 {device} がなくなりました。戻るまで {output} は無音です。
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: {device} is gone, and no other output is open. The sound comes back with it.
  - JA: {device} がなくなり、他の出力も開いていません。戻ると音も戻ります。
  - [ ] OK    Fix: 

- **`playOn`**
  - EN: Play on here
  - JA: ここで再生
  - [ ] OK    Fix: 

- **`playingOn`**
  - EN: {device} is gone. The show plays on {substitute} until it is back.
  - JA: {device} がなくなりました。戻るまでショーは {substitute} で再生されます。
  - [ ] OK    Fix: 

- **`silent`**
  - EN: {device} is gone. The output is silent until it is back; {substitute} took its place.
  - JA: {device} がなくなりました。戻るまで出力は無音です。代わりに {substitute} が開いています。
  - [ ] OK    Fix: 

- **`startWaits`**
  - EN: Processing is on, but no audio device is open. It starts when one opens.
  - JA: 処理はオンですが、オーディオデバイスが開いていません。開くと開始します。
  - [ ] OK    Fix: 

- **`withoutInput`**
  - EN: The input {device} is gone. The show plays on {output} without it until it is back.
  - JA: 入力 {device} がなくなりました。戻るまでショーは入力なしで {output} から再生されます。
  - [ ] OK    Fix: 

## `audioPatch.deviceSettings`

- **`midiTooltip`**
  - EN: Snapshot recall only. This port is opened for input alone and is used for nothing else: WFS-DIY sends it no MIDI, and the only messages it acts on are note-ons that recall a snapshot (inputs and effects). Bind a channel and note to a snapshot in the Edit Scope window of the Inputs or Effects tab; a note-on above velocity 64 recalls it.
  - JA: スナップショット呼び出し専用です。このポートは入力専用で開かれ、他の用途には使われません — WFS-DIYがこのポートへMIDIを送ることはなく、反応するメッセージはスナップショット（入力とエフェクト）を呼び出すノートオンのみです。Inputs タブまたは Effects タブの Edit Scope ウィンドウでスナップショットにチャンネルとノートを割り当てると、ベロシティが64を超えるノートオンでそのスナップショットが呼び出されます。
  - [ ] OK    Fix: 

## `audioPatch.dialogs`

- **`unpatchInputsMessage`**
  - EN: Are you sure you want to remove all input patches?
  - JA: すべての入力パッチを削除してもよろしいですか？
  - [ ] OK    Fix: 

- **`unpatchInputsTitle`**
  - EN: Unpatch All Inputs
  - JA: すべての入力を解除
  - [ ] OK    Fix: 

- **`unpatchOutputsMessage`**
  - EN: Are you sure you want to remove all output patches?
  - JA: すべての出力パッチを削除してもよろしいですか？
  - [ ] OK    Fix: 

- **`unpatchOutputsTitle`**
  - EN: Unpatch All Outputs
  - JA: すべての出力を解除
  - [ ] OK    Fix: 

## `audioPatch.messages`

- **`channelNotAvailable`**
  - EN: Channel {channel} is not open on the current audio device
  - JA: チャンネル {channel} は現在のオーディオデバイスで開いていません
  - [ ] OK    Fix: 

- **`chooseTestSignal`**
  - EN: Choose a Test Signal to Enable Testing
  - JA: テストを有効にするにはテスト信号を選択してください
  - [ ] OK    Fix: 

- **`stopProcessingFirst`**
  - EN: Stop WFS processing to open the Audio Interface window
  - JA: オーディオインターフェースウィンドウを開くには WFS 処理を停止してください
  - [ ] OK    Fix: 

## `clusters`

- **`qlabPresetCueCreated`**
  - EN: QLab cue created: Cluster {cluster} preset "{name}"
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.help`

- **`attenuationSlider`**
  - EN: Adjust attenuation of all cluster inputs (dB).
  - JA: クラスター内のすべての入力の減衰を調整 (dB)。
  - [ ] OK    Fix: 

- **`cuePreset`**
  - EN: Create a cue in QLab or Go.dot to recall the last selected LFO preset for the current cluster.
  - JA: 現在のクラスターで最後に選択されたLFOプリセットを呼び出すキューをQLabまたはGo.dotに作成。
  - [ ] OK    Fix: 

- **`exportPresets`**
  - EN: Export all 16 LFO presets to an XML file.
  - JA: 16個のLFOプリセットをすべてXMLファイルにエクスポート。
  - [ ] OK    Fix: 

- **`importPresets`**
  - EN: Import LFO presets from an XML file.
  - JA: XMLファイルからLFOプリセットをインポート。
  - [ ] OK    Fix: 

- **`inputsVisibility`**
  - EN: Show or hide this cluster's inputs on the Map tab. Hide propagates to new members; removing an input restores its visibility.
  - JA: このクラスターの入力をマップタブで表示/非表示にします。非表示は新しいメンバーにも適用され、入力を削除すると再び表示されます。
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Cluster (LFO).
  - JA: クラスターの周期的動作 (LFO) を有効/無効にします。
  - [ ] OK    Fix: 

- **`lfoAmplitudeRotSlider`**
  - EN: Maximum Rotation Angle (-360 to 360 Degrees).
  - JA: 最大回転角度（-360〜360度）。
  - [ ] OK    Fix: 

- **`lfoAmplitudeScaleSlider`**
  - EN: Maximum Scale Factor (0.1x to 10x, Logarithmic).
  - JA: 最大スケール係数（0.1×〜10×、対数）。
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Cluster Reference Position.
  - JA: クラスター参照位置に対する幅方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Cluster Reference Position.
  - JA: クラスター参照位置に対する奥行き方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Cluster Reference Position.
  - JA: クラスター参照位置に対する高さ方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Cluster Movement.
  - JA: クラスター動作の基本周期。
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Global Phase Offset of the Cluster Movement.
  - JA: クラスター動作のグローバル位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseRotDial`**
  - EN: Phase Offset of the Cluster Rotation.
  - JA: クラスター回転の位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseScaleDial`**
  - EN: Phase Offset of the Cluster Scaling.
  - JA: クラスタースケーリングの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Cluster Movement in Width.
  - JA: 幅方向のクラスターの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Cluster Movement in Depth.
  - JA: 奥行き方向のクラスターの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Cluster Movement in Height.
  - JA: 高さ方向のクラスターの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoRateRotSlider`**
  - EN: Faster or Slower Rotation in Relation to Base Period.
  - JA: ベース周期に対する速い/遅い回転。
  - [ ] OK    Fix: 

- **`lfoRateScaleSlider`**
  - EN: Faster or Slower Scaling in Relation to Base Period.
  - JA: ベース周期に対する速い/遅いスケーリング。
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - JA: 幅方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - JA: 奥行き方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - JA: 高さ方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoShapeRotSelector`**
  - EN: Rotation Behaviour of the Cluster.
  - JA: クラスターの回転挙動。
  - [ ] OK    Fix: 

- **`lfoShapeScaleSelector`**
  - EN: Scale Behaviour of the Cluster.
  - JA: クラスターのスケール挙動。
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Cluster in Width.
  - JA: 幅方向のクラスターの動きの挙動。
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Cluster in Depth.
  - JA: 奥行き方向のクラスターの動きの挙動。
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Cluster in Height.
  - JA: 高さ方向のクラスターの動きの挙動。
  - [ ] OK    Fix: 

- **`planeSelector`**
  - EN: Select the plane for rotation and scale operations (XY, XZ, YZ).
  - JA: 回転とスケールの操作用の平面を選択 (XY、XZ、YZ)。
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Move all cluster inputs in X/Y. Hold and drag to translate.
  - JA: クラスター内のすべての入力をX/Yで移動。ホールドしてドラッグで平行移動。
  - [ ] OK    Fix: 

- **`presetTile`**
  - EN: Click: recall preset. Double-click: recall + start. Middle/right-click: store current LFO.
  - JA: クリック: プリセット呼び出し。ダブルクリック: 呼び出し+開始。中/右クリック: 現在のLFOを保存。
  - [ ] OK    Fix: 

- **`qlabPreset`**
  - EN: Create a QLab network cue to recall the last selected LFO preset for the current cluster.
  - JA: 現在のクラスターで最後に選択されたLFOプリセットを呼び出すQLabネットワークキューを作成。
  - [ ] OK    Fix: 

- **`referenceMode`**
  - EN: Select the reference point for cluster transforms: First Input, Barycenter, or Shared Position (all members coincide; scale and rotation apply to per-input offsets).
  - JA: クラスター変換の基準点を選択: First Input、重心、またはShared Position（全メンバーが同一位置に集まり、スケールと回転は各入力のオフセットに適用されます）。
  - [ ] OK    Fix: 

- **`rotationDial`**
  - EN: Rotate all cluster inputs around the reference point in the selected plane.
  - JA: 選択した平面上で、基準点を中心にクラスターのすべての入力を回転。
  - [ ] OK    Fix: 

- **`scaleJoystick`**
  - EN: Scale cluster inputs relative to the reference point in the selected plane.
  - JA: 選択した平面上で、基準点を中心にクラスター入力をスケーリング。
  - [ ] OK    Fix: 

- **`stopAllLFO`**
  - EN: Stop LFO on all 10 clusters.
  - JA: 10個すべてのクラスターでLFOを停止。
  - [ ] OK    Fix: 

- **`zSlider`**
  - EN: Move all cluster inputs along the Z axis (height).
  - JA: クラスター内のすべての入力をZ軸（高さ）に沿って移動。
  - [ ] OK    Fix: 

## `clusters.presets`

- **`exported`**
  - EN: LFO presets exported.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`imported`**
  - EN: LFO presets imported.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`recalled`**
  - EN: LFO preset recalled from tile {n}.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stored`**
  - EN: LFO preset stored in tile {n}.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.status`

- **`noInputs`**
  - EN: No inputs assigned
  - JA: 入力が割り当てられていません
  - [ ] OK    Fix: 

- **`trackedMarker`**
  - EN: [T]
  - JA: [T]
  - [ ] OK    Fix: 

- **`tracking`**
  - EN: Tracking: Input {num} (overrides reference)
  - JA: トラッキング: 入力 {num} (リファレンスを上書き)
  - [ ] OK    Fix: 

## `common`

- **`add`**
  - EN: Add
  - JA: 追加
  - [ ] OK    Fix: 

- **`all`**
  - EN: All
  - JA: すべて
  - [ ] OK    Fix: 

- **`apply`**
  - EN: Apply
  - JA: 適用
  - [ ] OK    Fix: 

- **`cancel`**
  - EN: Cancel
  - JA: キャンセル
  - [ ] OK    Fix: 

- **`channelDescription`**
  - EN: #{number} "{name}" ({type})
  - JA: #{number}「{name}」({type})
  - [ ] OK    Fix: 

- **`channelDescriptionUnnamed`**
  - EN: #{number} ({type})
  - JA: #{number}（{type}）
  - [ ] OK    Fix: 

- **`close`**
  - EN: Close
  - JA: 閉じる
  - [ ] OK    Fix: 

- **`delete`**
  - EN: Delete
  - JA: 削除
  - [ ] OK    Fix: 

- **`disable`**
  - EN: Disable
  - JA: 無効
  - [ ] OK    Fix: 

- **`edit`**
  - EN: Edit
  - JA: 編集
  - [ ] OK    Fix: 

- **`enable`**
  - EN: Enable
  - JA: 有効
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export
  - JA: エクスポート
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import
  - JA: インポート
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project folder.
  - JA: {file} をプロジェクトフォルダーにコピーできませんでした。
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load
  - JA: 読込
  - [ ] OK    Fix: 

- **`no`**
  - EN: No
  - JA: いいえ
  - [ ] OK    Fix: 

- **`none`**
  - EN: None
  - JA: なし
  - [ ] OK    Fix: 

- **`off`**
  - EN: OFF
  - JA: OFF
  - [ ] OK    Fix: 

- **`ok`**
  - EN: OK
  - JA: OK
  - [ ] OK    Fix: 

- **`on`**
  - EN: ON
  - JA: ON
  - [ ] OK    Fix: 

- **`reload`**
  - EN: Reload
  - JA: 再読込
  - [ ] OK    Fix: 

- **`remove`**
  - EN: Remove
  - JA: 削除
  - [ ] OK    Fix: 

- **`replaceFile`**
  - EN: There is already a file named {file} in this folder. Replace it?
  - JA: このフォルダには {file} という名前のファイルがすでにあります。置き換えますか？
  - [ ] OK    Fix: 

- **`reset`**
  - EN: Reset
  - JA: リセット
  - [ ] OK    Fix: 

- **`save`**
  - EN: Save
  - JA: 保存
  - [ ] OK    Fix: 

- **`select`**
  - EN: Select
  - JA: 選択
  - [ ] OK    Fix: 

- **`store`**
  - EN: Store
  - JA: 保存
  - [ ] OK    Fix: 

- **`yes`**
  - EN: Yes
  - JA: はい
  - [ ] OK    Fix: 

## `effects`

- **`noChannels`**
  - EN: No effects channels. Set the count in System Config, or import an effects configuration.
  - JA: エフェクトチャンネルがありません。System Config で数を設定するか、エフェクト設定をインポートしてください。
  - [ ] OK    Fix: 

## `effects.chain`

- **`linked`**
  - EN: Linked, {group} ({mode}): the chain order, the bypasses and every module parameter are shared with {count} other channel(s). Ctrl-drag to edit this channel alone.
  - JA: リンク中、{group}（{mode}）：チェーンの順序、バイパス、すべてのモジュールパラメーターが他の {count} チャンネルと共有されています。Ctrlを押しながらドラッグすると、このチャンネルだけを編集できます。
  - [ ] OK    Fix: 

- **`linkedAlone`**
  - EN: Linked, {group} ({mode}): no other channel is in this group yet.
  - JA: リンク中、{group}（{mode}）：このグループには、まだ他のチャンネルがありません。
  - [ ] OK    Fix: 

- **`linkedOff`**
  - EN: {group}, link mode OFF: this channel neither sends nor receives chain edits.
  - JA: {group}、リンクモード OFF：このチャンネルはチェーンの編集を送信も受信もしません。
  - [ ] OK    Fix: 

- **`presetApplied`**
  - EN: Reverb preset "{name}" applied to this chain.
  - JA: リバーブプリセット「{name}」をこのチェーンに適用しました。
  - [ ] OK    Fix: 

- **`reorderHint`**
  - EN: Drag a module to reorder the chain. Click a module to edit it.
  - JA: モジュールをドラッグしてチェーンの順序を変更します。モジュールをクリックして編集します。
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Unlinked: this chain is this channel's alone.
  - JA: リンクなし：このチェーンはこのチャンネル専用です。
  - [ ] OK    Fix: 

## `effects.dialogs`

- **`exportTitle`**
  - EN: Export Effects Configuration
  - JA: エフェクト設定をエクスポート
  - [ ] OK    Fix: 

- **`importTitle`**
  - EN: Import Effects Configuration
  - JA: エフェクト設定をインポート
  - [ ] OK    Fix: 

## `effects.help`

- **`chainBypass`**
  - EN: Bypass the whole chain: the feed passes straight to the return with the chain's latency held, so switching back is click-free.
  - JA: チェーン全体をバイパスします：フィードはチェーンのレイテンシーを保ったままリターンへ直接通るため、戻すときにクリックノイズが出ません。
  - [ ] OK    Fix: 

- **`chainLatency`**
  - EN: The chain's current latency, from the modules that are on (oversampling, lookahead, delay lines). Applied at the next block.
  - JA: オンのモジュール（オーバーサンプリング、ルックアヘッド、ディレイライン）によるチェーンの現在のレイテンシー。次のブロックから適用されます。
  - [ ] OK    Fix: 

- **`chainTile`**
  - EN: Click to edit this module; drag left or right to move it in the chain. The dot shows whether the module is ON, the bar its output level (gain reduction for Dynamics).
  - JA: クリックでこのモジュールを編集、左右にドラッグでチェーン内を移動します。ドットはモジュールがONかどうか、バーは出力レベル（ダイナミクスではゲインリダクション）を示します。
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Select the effects channel to edit.
  - JA: 編集するエフェクトチャンネルを選択します。
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Long-press to flush this effect chain; hold Ctrl to clear every effect.
  - JA: 長押しでこのエフェクトチェーンをクリアします。Ctrlを押しながらですべてのエフェクトをクリアします。
  - [ ] OK    Fix: 

- **`crushBits`**
  - EN: Word length of the quantiser (1 - 24 bits).
  - JA: クオンタイザーのワード長（1 - 24ビット）。
  - [ ] OK    Fix: 

- **`crushBypass`**
  - EN: Bypass the bitcrusher / downsampler module.
  - JA: ビットクラッシャー/ダウンサンプラーモジュールをバイパスします。
  - [ ] OK    Fix: 

- **`crushDither`**
  - EN: Dither level before the quantiser (-96 = off).
  - JA: クオンタイザーの前のディザーレベル（-96 = オフ）。
  - [ ] OK    Fix: 

- **`crushFilter`**
  - EN: Alias freely, or low-pass before the hold.
  - JA: エイリアスをそのまま出すか、ホールドの前にローパスを掛けます。
  - [ ] OK    Fix: 

- **`crushMix`**
  - EN: Dry/wet mix of the bitcrusher (wet %).
  - JA: ビットクラッシャーのドライ/ウェットミックス（ウェット %）。
  - [ ] OK    Fix: 

- **`crushRate`**
  - EN: Sample-and-hold rate of the downsampler.
  - JA: ダウンサンプラーのサンプル&ホールドレート。
  - [ ] OK    Fix: 

- **`cycle`**
  - EN: This effect is part of a feedback loop in the sends grid.
  - JA: このエフェクトはセンドグリッド内のフィードバックループの一部です。
  - [ ] OK    Fix: 

- **`delayBypass`**
  - EN: Bypass the multitap delay module.
  - JA: マルチタップディレイモジュールをバイパスします。
  - [ ] OK    Fix: 

- **`delayDiffusion`**
  - EN: Smear the tap sum with two allpasses (0 - 1).
  - JA: 2つのオールパスでタップの合計をぼかします（0 - 1）。
  - [ ] OK    Fix: 

- **`delayFbHiShelfFreq`**
  - EN: Corner frequency of the high shelf inside the feedback loop.
  - JA: フィードバックループ内のハイシェルフのコーナー周波数。
  - [ ] OK    Fix: 

- **`delayFbHiShelfGain`**
  - EN: Gain of the high shelf inside the feedback loop.
  - JA: フィードバックループ内のハイシェルフのゲイン。
  - [ ] OK    Fix: 

- **`delayFbLoShelfFreq`**
  - EN: Corner frequency of the low shelf inside the feedback loop.
  - JA: フィードバックループ内のローシェルフのコーナー周波数。
  - [ ] OK    Fix: 

- **`delayFbLoShelfGain`**
  - EN: Gain of the low shelf inside the feedback loop.
  - JA: フィードバックループ内のローシェルフのゲイン。
  - [ ] OK    Fix: 

- **`delayFeedback`**
  - EN: Feedback amount of the delay line (0 - 95 %).
  - JA: ディレイラインのフィードバック量（0 - 95 %）。
  - [ ] OK    Fix: 

- **`delayFeedbackTap`**
  - EN: Tap that feeds the feedback loop.
  - JA: フィードバックループに送り込むタップ。
  - [ ] OK    Fix: 

- **`delayGlide`**
  - EN: Glide time when a delay time changes.
  - JA: ディレイ時間が変わるときのグライド時間。
  - [ ] OK    Fix: 

- **`delayInLoCut`**
  - EN: High-pass the signal entering the delay line.
  - JA: ディレイラインに入る信号にハイパスを掛けます。
  - [ ] OK    Fix: 

- **`delayMix`**
  - EN: Dry/wet mix of the multitap delay (wet %).
  - JA: マルチタップディレイのドライ/ウェットミックス（ウェット %）。
  - [ ] OK    Fix: 

- **`delayModDepth`**
  - EN: Depth of the delay-time modulation, as a percentage of the time.
  - JA: ディレイ時間変調の深さ（時間に対する割合）。
  - [ ] OK    Fix: 

- **`delayModRate`**
  - EN: Rate of the delay-time modulation LFO.
  - JA: ディレイ時間変調LFOのレート。
  - [ ] OK    Fix: 

- **`delayPattern`**
  - EN: Tap spacing pattern (Pattern mode only).
  - JA: タップ間隔のパターン（Patternモードのみ）。
  - [ ] OK    Fix: 

- **`delayTapLevel`**
  - EN: Level of Tap <Tap ID>.
  - JA: タップ <Tap ID> のレベル。
  - [ ] OK    Fix: 

- **`delayTapMode`**
  - EN: Take tap times from the pattern or from the taps.
  - JA: タップ時間をパターンから取るか、各タップから取るかを選択。
  - [ ] OK    Fix: 

- **`delayTapTime`**
  - EN: Delay time of Tap <Tap ID> (Manual mode).
  - JA: タップ <Tap ID> のディレイ時間（Manualモード）。
  - [ ] OK    Fix: 

- **`delayTaps`**
  - EN: Number of live taps (1 - 8).
  - JA: 有効なタップの数（1 - 8）。
  - [ ] OK    Fix: 

- **`delayTime`**
  - EN: Base delay time of the multitap delay.
  - JA: マルチタップディレイのベースディレイ時間。
  - [ ] OK    Fix: 

- **`distBias`**
  - EN: Asymmetry of the shaper, for even-harmonic (tube-like) colour.
  - JA: シェイパーの非対称性。偶数次倍音（真空管のような）の色付けに使います。
  - [ ] OK    Fix: 

- **`distBypass`**
  - EN: Bypass the distortion module.
  - JA: ディストーションモジュールをバイパスします。
  - [ ] OK    Fix: 

- **`distDrive`**
  - EN: Input gain into the shapers (0 - 40 dB).
  - JA: シェイパーへの入力ゲイン（0 - 40 dB）。
  - [ ] OK    Fix: 

- **`distMix`**
  - EN: Dry/wet mix of the distortion module (wet %).
  - JA: ディストーションモジュールのドライ/ウェットミックス（ウェット %）。
  - [ ] OK    Fix: 

- **`distOutput`**
  - EN: Distortion output level (-24 to +12 dB).
  - JA: ディストーションの出力レベル（-24 ～ +12 dB）。
  - [ ] OK    Fix: 

- **`distOversample`**
  - EN: Oversampling factor for the distortion shaper.
  - JA: ディストーションシェイパーのオーバーサンプリング係数。
  - [ ] OK    Fix: 

- **`distPostHiShelfFreq`**
  - EN: Corner frequency of the high shelf after the distortion shaper.
  - JA: ディストーションシェイパーの後段にあるハイシェルフのコーナー周波数。
  - [ ] OK    Fix: 

- **`distPostHiShelfGain`**
  - EN: Gain of the high shelf after the distortion shaper.
  - JA: ディストーションシェイパーの後段にあるハイシェルフのゲイン。
  - [ ] OK    Fix: 

- **`distPostLoShelfFreq`**
  - EN: Corner frequency of the low shelf after the distortion shaper.
  - JA: ディストーションシェイパーの後段にあるローシェルフのコーナー周波数。
  - [ ] OK    Fix: 

- **`distPostLoShelfGain`**
  - EN: Gain of the low shelf after the distortion shaper.
  - JA: ディストーションシェイパーの後段にあるローシェルフのゲイン。
  - [ ] OK    Fix: 

- **`distPreHiShelfFreq`**
  - EN: Corner frequency of the high shelf before the distortion shaper.
  - JA: ディストーションシェイパーの前段にあるハイシェルフのコーナー周波数。
  - [ ] OK    Fix: 

- **`distPreHiShelfGain`**
  - EN: Gain of the high shelf before the distortion shaper.
  - JA: ディストーションシェイパーの前段にあるハイシェルフのゲイン。
  - [ ] OK    Fix: 

- **`distPreLoShelfFreq`**
  - EN: Corner frequency of the low shelf before the distortion shaper.
  - JA: ディストーションシェイパーの前段にあるローシェルフのコーナー周波数。
  - [ ] OK    Fix: 

- **`distPreLoShelfGain`**
  - EN: Gain of the low shelf before the distortion shaper.
  - JA: ディストーションシェイパーの前段にあるローシェルフのゲイン。
  - [ ] OK    Fix: 

- **`distShape`**
  - EN: Blend from hard clipping (0) to tanh saturation (1).
  - JA: ハードクリッピング（0）からtanhサチュレーション（1）へのブレンド。
  - [ ] OK    Fix: 

- **`dynAutoMakeup`**
  - EN: Derive the makeup gain from the compressor threshold and ratio.
  - JA: コンプレッサーのスレッショルドとレシオからメイクアップゲインを求めます。
  - [ ] OK    Fix: 

- **`dynBypass`**
  - EN: Bypass this dynamics instance.
  - JA: このダイナミクスインスタンスをバイパスします。
  - [ ] OK    Fix: 

- **`dynCompAttack`**
  - EN: Compressor attack time (0.05 - 200 ms).
  - JA: コンプレッサーのアタック時間（0.05 - 200 ms）。
  - [ ] OK    Fix: 

- **`dynCompDetectorDelay`**
  - EN: Let a transient through before the compressor grabs (transient pass, no latency).
  - JA: コンプレッサーが掛かる前にトランジェントを通します（トランジェントパス、レイテンシーなし）。
  - [ ] OK    Fix: 

- **`dynCompKnee`**
  - EN: Soft-knee width of the compressor (0 = hard knee).
  - JA: コンプレッサーのソフトニー幅（0 = ハードニー）。
  - [ ] OK    Fix: 

- **`dynCompOn`**
  - EN: Enable the compressor stage of this dynamics instance.
  - JA: このダイナミクスインスタンスのコンプレッサーステージを有効にします。
  - [ ] OK    Fix: 

- **`dynCompRatio`**
  - EN: Compressor ratio (1:1 to 100:1; 100 is a limiter).
  - JA: コンプレッサーのレシオ（1:1 ～ 100:1、100はリミッター）。
  - [ ] OK    Fix: 

- **`dynCompRelease`**
  - EN: Compressor release time (5 - 2000 ms).
  - JA: コンプレッサーのリリース時間（5 - 2000 ms）。
  - [ ] OK    Fix: 

- **`dynCompScHiCut`**
  - EN: Low-pass the compressor's sidechain detector.
  - JA: コンプレッサーのサイドチェーンディテクターにローパスを掛けます。
  - [ ] OK    Fix: 

- **`dynCompScLoCut`**
  - EN: High-pass the compressor's sidechain detector.
  - JA: コンプレッサーのサイドチェーンディテクターにハイパスを掛けます。
  - [ ] OK    Fix: 

- **`dynCompThreshold`**
  - EN: Compressor threshold level (-60 to 0 dB).
  - JA: コンプレッサーのスレッショルドレベル（-60 ～ 0 dB）。
  - [ ] OK    Fix: 

- **`dynDetector`**
  - EN: Peak or RMS detection for both stages.
  - JA: 両ステージのピークまたはRMS検出。
  - [ ] OK    Fix: 

- **`dynExpAttack`**
  - EN: Expander attack time (0.05 - 200 ms).
  - JA: エキスパンダーのアタック時間（0.05 - 200 ms）。
  - [ ] OK    Fix: 

- **`dynExpHold`**
  - EN: Hold time before the expander starts to close.
  - JA: エキスパンダーが閉じ始めるまでのホールド時間。
  - [ ] OK    Fix: 

- **`dynExpOn`**
  - EN: Enable the expander stage of this dynamics instance.
  - JA: このダイナミクスインスタンスのエキスパンダーステージを有効にします。
  - [ ] OK    Fix: 

- **`dynExpRange`**
  - EN: Maximum attenuation the expander may apply (-80 to 0 dB).
  - JA: エキスパンダーが掛けられる最大減衰量（-80 ～ 0 dB）。
  - [ ] OK    Fix: 

- **`dynExpRatio`**
  - EN: Downward expander ratio (1:1 to 1:100; 100 is a gate).
  - JA: ダウンワードエキスパンダーのレシオ（1:1 ～ 1:100、100はゲート）。
  - [ ] OK    Fix: 

- **`dynExpRelease`**
  - EN: Expander release time (5 - 2000 ms).
  - JA: エキスパンダーのリリース時間（5 - 2000 ms）。
  - [ ] OK    Fix: 

- **`dynExpScHiCut`**
  - EN: Low-pass the expander's sidechain detector.
  - JA: エキスパンダーのサイドチェーンディテクターにローパスを掛けます。
  - [ ] OK    Fix: 

- **`dynExpScLoCut`**
  - EN: High-pass the expander's sidechain detector.
  - JA: エキスパンダーのサイドチェーンディテクターにハイパスを掛けます。
  - [ ] OK    Fix: 

- **`dynExpThreshold`**
  - EN: Expander threshold level (-90 to 0 dB).
  - JA: エキスパンダーのスレッショルドレベル（-90 ～ 0 dB）。
  - [ ] OK    Fix: 

- **`dynLookahead`**
  - EN: Delay the audio so the detector sees a transient first (adds reported latency).
  - JA: オーディオを遅延させ、ディテクターが先にトランジェントを捉えられるようにします（報告されるレイテンシーが増えます）。
  - [ ] OK    Fix: 

- **`dynMakeup`**
  - EN: Makeup gain applied after both stages.
  - JA: 両ステージの後に適用されるメイクアップゲイン。
  - [ ] OK    Fix: 

- **`editOnMap`**
  - EN: Enable editing effect positions from the Map tab.
  - JA: Map タブからエフェクトの位置を編集できるようにします。
  - [ ] OK    Fix: 

- **`entry`**
  - EN: This effect is fed by an input, so it is an entry point of its bunch.
  - JA: このエフェクトは入力から供給されているため、そのまとまりの入口です。
  - [ ] OK    Fix: 

- **`eqBandReset`**
  - EN: Long-press: reset this band to its default shape, frequency, gain and Q.
  - JA: 長押し：このバンドを既定の形状、周波数、ゲイン、Qにリセットします。
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Switch this band on or off. Off keeps the band's settings for when it comes back.
  - JA: このバンドをオン/オフします。オフでも、戻したときのためにバンドの設定は保持されます。
  - [ ] OK    Fix: 

- **`eqBypass`**
  - EN: Bypass this EQ instance.
  - JA: このEQインスタンスをバイパスします。
  - [ ] OK    Fix: 

- **`eqDisplay`**
  - EN: Drag a band handle to set its frequency and gain; the wheel sets its Q.
  - JA: バンドのハンドルをドラッグして周波数とゲインを設定、ホイールでQを設定します。
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long-press: reset every band of this EQ to its default shape, frequency, gain and Q.
  - JA: 長押し：このEQの全バンドを既定の形状、周波数、ゲイン、Qにリセットします。
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Select the EQ Frequency for Band <Band ID> of this EQ instance.
  - JA: このEQインスタンスのバンド <Band ID> のEQ周波数を選択。
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Select the EQ Gain/Attenuation for Band <Band ID> of this EQ instance.
  - JA: このEQインスタンスのバンド <Band ID> のEQゲイン/減衰量を選択。
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Select the EQ Q for Band <Band ID> of this EQ instance.
  - JA: このEQインスタンスのバンド <Band ID> のEQ Qを選択。
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Select the EQ Mode for Band <Band ID> of this EQ instance.
  - JA: このEQインスタンスのバンド <Band ID> のEQモードを選択。
  - [ ] OK    Fix: 

- **`eqSlope`**
  - EN: Select the EQ Slope for Band <Band ID> of this EQ instance.
  - JA: このEQインスタンスのバンド <Band ID> のEQスロープを選択。
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export Effects Configuration to file (with file explorer window).
  - JA: ファイルにエフェクト設定をエクスポート（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`grMeter`**
  - EN: Gain reduction the dynamics module is applying right now.
  - JA: ダイナミクスモジュールが現在掛けているゲインリダクション。
  - [ ] OK    Fix: 

- **`groupMute`**
  - EN: Long-press to mute or unmute every member of this link group at once.
  - JA: 長押しで、このリンクグループの全メンバーをまとめてミュートまたはミュート解除します。
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Effects Configuration from file (with file explorer window).
  - JA: ファイルからエフェクト設定をインポート（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`lfoActive`**
  - EN: Enable or Disable the Periodic Movement of the Effect Return (LFO).
  - JA: エフェクトリターンの周期的な動き（LFO）を有効または無効にします。
  - [ ] OK    Fix: 

- **`lfoAmplitudeX`**
  - EN: Width of Movement in Relation to Base Position of the Effect Return.
  - JA: エフェクトリターンのベース位置に対する幅方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoAmplitudeY`**
  - EN: Depth of Movement in Relation to Base Position of the Effect Return.
  - JA: エフェクトリターンのベース位置に対する奥行き方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoAmplitudeZ`**
  - EN: Height of Movement in Relation to Base Position of the Effect Return.
  - JA: エフェクトリターンのベース位置に対する高さ方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoPeriod`**
  - EN: Base Period of the Movement of the Effect Return.
  - JA: エフェクトリターンの動きのベース周期。
  - [ ] OK    Fix: 

- **`lfoPhase`**
  - EN: Phase Offset of the Movement of the Effect Return.
  - JA: エフェクトリターンの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseX`**
  - EN: Phase Offset of the Movement of the Effect Return in Width.
  - JA: 幅方向のエフェクトリターンの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseY`**
  - EN: Phase Offset of the Movement of the Effect Return in Depth.
  - JA: 奥行き方向のエフェクトリターンの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseZ`**
  - EN: Phase Offset of the Movement of the Effect Return in Height.
  - JA: 高さ方向のエフェクトリターンの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoRateX`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - JA: 幅方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoRateY`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - JA: 奥行き方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoRateZ`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - JA: 高さ方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoShapeX`**
  - EN: Movement Behaviour of the Effect Return in Width.
  - JA: 幅方向のエフェクトリターンの動きの挙動。
  - [ ] OK    Fix: 

- **`lfoShapeY`**
  - EN: Movement Behaviour of the Effect Return in Depth.
  - JA: 奥行き方向のエフェクトリターンの動きの挙動。
  - [ ] OK    Fix: 

- **`lfoShapeZ`**
  - EN: Movement Behaviour of the Effect Return in Height.
  - JA: 高さ方向のエフェクトリターンの動きの挙動。
  - [ ] OK    Fix: 

- **`linkBadge`**
  - EN: Whether this chain is shared with a link group. Set the group and the link mode on the Channel Parameters tab.
  - JA: このチェーンがリンクグループと共有されているかどうか。グループとリンクモードは Channel Parameters タブで設定します。
  - [ ] OK    Fix: 

- **`linkGroup`**
  - EN: Link this effect to a group so module edits propagate to the other members.
  - JA: このエフェクトをグループにリンクし、モジュールの編集を他のメンバーに伝播させます。
  - [ ] OK    Fix: 

- **`linkMode`**
  - EN: How this channel takes group edits: off, absolute, or relative.
  - JA: このチャンネルがグループの編集をどう受け取るか：オフ、絶対、相対。
  - [ ] OK    Fix: 

- **`loopGuard`**
  - EN: The loop guard has muted this channel's effect-to-effect feed.
  - JA: ループガードがこのチャンネルのエフェクト間フィードをミュートしました。
  - [ ] OK    Fix: 

- **`mapVisible`**
  - EN: Show or hide effect return markers on the Map tab.
  - JA: Map タブのエフェクトリターンのマーカーを表示または非表示にします。
  - [ ] OK    Fix: 

- **`modBypass`**
  - EN: Bypass the chorus / flanger module.
  - JA: コーラス/フランジャーモジュールをバイパスします。
  - [ ] OK    Fix: 

- **`modDelay`**
  - EN: Centre delay of the modulated line.
  - JA: 変調ラインのセンターディレイ。
  - [ ] OK    Fix: 

- **`modDepth`**
  - EN: Modulation depth as a percentage of the centre delay.
  - JA: センターディレイに対する割合で表した変調の深さ。
  - [ ] OK    Fix: 

- **`modFeedback`**
  - EN: Signed feedback around the modulated line.
  - JA: 変調ラインのフィードバック（符号付き）。
  - [ ] OK    Fix: 

- **`modLoCut`**
  - EN: High-pass the signal entering the modulated line.
  - JA: 変調ラインに入る信号にハイパスを掛けます。
  - [ ] OK    Fix: 

- **`modMix`**
  - EN: Dry/wet mix of the chorus / flanger (wet %).
  - JA: コーラス/フランジャーのドライ/ウェットミックス（ウェット %）。
  - [ ] OK    Fix: 

- **`modMode`**
  - EN: Chorus or flanger voicing. Switching sets the Delay to that voicing's starting point: 15 ms for chorus, 2 ms for flanger.
  - JA: コーラスまたはフランジャーのボイシング。切り替えると Delay がそのボイシングの初期値になります（コーラス 15 ms、フランジャー 2 ms）。
  - [ ] OK    Fix: 

- **`modPhase`**
  - EN: LFO phase offset for this channel (0 - 360 deg).
  - JA: このチャンネルのLFO位相オフセット（0 - 360度）。
  - [ ] OK    Fix: 

- **`modRate`**
  - EN: LFO rate of the chorus / flanger (0.05 - 10 Hz).
  - JA: コーラス/フランジャーのLFOレート（0.05 - 10 Hz）。
  - [ ] OK    Fix: 

- **`modShape`**
  - EN: LFO waveform of the chorus / flanger.
  - JA: コーラス/フランジャーのLFO波形。
  - [ ] OK    Fix: 

- **`modThroughZero`**
  - EN: Delay the dry signal so the modulated line can pass through zero.
  - JA: ドライ信号を遅延させ、変調ラインがゼロを通過できるようにします。
  - [ ] OK    Fix: 

- **`modVoices`**
  - EN: Number of modulated voices (1 - 3).
  - JA: 変調ボイスの数（1 - 3）。
  - [ ] OK    Fix: 

- **`mute`**
  - EN: Mute this effect return.
  - JA: このエフェクトリターンをミュートします。
  - [ ] OK    Fix: 

- **`name`**
  - EN: Displayed name of this effects channel.
  - JA: このエフェクトチャンネルの表示名。
  - [ ] OK    Fix: 

- **`otomoAbsRel`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - JA: 変位の座標を相対または絶対から選択。
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - JA: AutomOtion目的地の座標表示モード：デカルト（X/Y/Z）、円筒（r/θ/Z）、球面（r/θ/φ）。
  - [ ] OK    Fix: 

- **`otomoCurve`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - JA: 進行方向の左（負）または右（正）にパスを曲げます。
  - [ ] OK    Fix: 

- **`otomoDest`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - JA: 相対または絶対の目的地 {name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDuration`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - JA: 動きの継続時間（秒、0.1秒〜1時間）。
  - [ ] OK    Fix: 

- **`otomoPause`**
  - EN: Pause and Resume the Movement.
  - JA: 動きを一時停止して再開。
  - [ ] OK    Fix: 

- **`otomoPauseResumeAll`**
  - EN: Pause or Resume All Active Movements on every effect return.
  - JA: すべてのエフェクトリターンのアクティブな動きをすべて一時停止または再開。
  - [ ] OK    Fix: 

- **`otomoReset`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - JA: 自動トリガーのリセットレベルを設定。
  - [ ] OK    Fix: 

- **`otomoSpeedProfile`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - JA: 動きの開始と終了で一定速度または段階的な加速と減速。
  - [ ] OK    Fix: 

- **`otomoStart`**
  - EN: Start the Movement Manually. An effect return always comes home: the movement is an offset on the authored position.
  - JA: 動きを手動で開始。エフェクトリターンは常に元の位置に戻ります：動きは設定した位置に対するオフセットです。
  - [ ] OK    Fix: 

- **`otomoStop`**
  - EN: Stop the Movement.
  - JA: 動きを停止。
  - [ ] OK    Fix: 

- **`otomoStopAll`**
  - EN: Stop All Active Movements on every effect return.
  - JA: すべてのエフェクトリターンのアクティブな動きをすべて停止。
  - [ ] OK    Fix: 

- **`otomoThreshold`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - JA: 動きの自動トリガーのスレッショルドを設定。
  - [ ] OK    Fix: 

- **`otomoTrigger`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - JA: 変位の手動開始またはオーディオレベルでの自動トリガー。
  - [ ] OK    Fix: 

- **`phaserBypass`**
  - EN: Bypass the phaser module.
  - JA: フェイザーモジュールをバイパスします。
  - [ ] OK    Fix: 

- **`phaserCentre`**
  - EN: Centre frequency of the allpass sweep (100 - 5000 Hz).
  - JA: オールパススイープの中心周波数（100 - 5000 Hz）。
  - [ ] OK    Fix: 

- **`phaserDepth`**
  - EN: Sweep depth of the phaser, in octaves.
  - JA: フェイザーのスイープの深さ（オクターブ）。
  - [ ] OK    Fix: 

- **`phaserFeedback`**
  - EN: Signed feedback around the allpass chain.
  - JA: オールパスチェーンのフィードバック（符号付き）。
  - [ ] OK    Fix: 

- **`phaserMix`**
  - EN: Dry/wet mix of the phaser (wet %).
  - JA: フェイザーのドライ/ウェットミックス（ウェット %）。
  - [ ] OK    Fix: 

- **`phaserRate`**
  - EN: LFO rate of the phaser (0.02 - 10 Hz).
  - JA: フェイザーのLFOレート（0.02 - 10 Hz）。
  - [ ] OK    Fix: 

- **`phaserShape`**
  - EN: LFO waveform of the phaser.
  - JA: フェイザーのLFO波形。
  - [ ] OK    Fix: 

- **`phaserSpread`**
  - EN: Spread of the allpass stages around the centre, in octaves.
  - JA: 中心の周囲に広がるオールパスステージの幅（オクターブ）。
  - [ ] OK    Fix: 

- **`phaserStages`**
  - EN: Number of allpass stages (4, 6, 8 or 12).
  - JA: オールパスステージの数（4、6、8、12）。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Effects Configuration from backup file (with confirmation).
  - JA: バックアップファイルからエフェクト設定を再読み込み（確認付き）。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Effects Configuration from file (with confirmation).
  - JA: ファイルからエフェクト設定を再読み込み（確認付き）。
  - [ ] OK    Fix: 

- **`reverbBypass`**
  - EN: Bypass the in-chain reverb module.
  - JA: チェーン内のリバーブモジュールをバイパスします。
  - [ ] OK    Fix: 

- **`reverbCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - JA: 3バンド減衰用の高域クロスオーバー周波数（1 - 10 kHz）。
  - [ ] OK    Fix: 

- **`reverbCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - JA: 3バンド減衰用の低域クロスオーバー周波数（50 - 500 Hz）。
  - [ ] OK    Fix: 

- **`reverbDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 1).
  - JA: エコー密度を制御する拡散量（0 - 1）。
  - [ ] OK    Fix: 

- **`reverbERLevel`**
  - EN: Level of the early reflections (-30 to +6 dB against the dry).
  - JA: アーリーリフレクションのレベル（ドライに対して -30 ～ +6 dB）。
  - [ ] OK    Fix: 

- **`reverbERProfile`**
  - EN: Early reflections in front of the reverb: Off, Room, Chamber, Hall or Cathedral.
  - JA: リバーブ手前のアーリーリフレクション：Off、Room、Chamber、Hall、Cathedral。
  - [ ] OK    Fix: 

- **`reverbMix`**
  - EN: Dry/wet mix of the reverb module (wet %).
  - JA: リバーブモジュールのドライ/ウェットミックス（ウェット %）。
  - [ ] OK    Fix: 

- **`reverbModDepth`**
  - EN: Depth of the modulation inside the reverb tank (0 - 100 %).
  - JA: リバーブタンク内の変調の深さ（0 - 100 %）。
  - [ ] OK    Fix: 

- **`reverbModRate`**
  - EN: Speed of the modulation inside the reverb tank (0.05 - 5 Hz).
  - JA: リバーブタンク内の変調の速さ（0.05 - 5 Hz）。
  - [ ] OK    Fix: 

- **`reverbModel`**
  - EN: Select the reverb algorithm behind this module: FDN, Plate, Modulated Hall or Shimmer.
  - JA: このモジュールのリバーブアルゴリズムを選択：FDN、Plate、Modulated Hall、Shimmer。
  - [ ] OK    Fix: 

- **`reverbPredelay`**
  - EN: Predelay before the reverb module's tail (0 - 250 ms).
  - JA: リバーブモジュールのテールの前のプリディレイ（0 - 250 ms）。
  - [ ] OK    Fix: 

- **`reverbRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - JA: リバーブ減衰時間 RT60（0.2 - 8.0秒）。
  - [ ] OK    Fix: 

- **`reverbRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - JA: 高域 RT60 乗数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`reverbRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - JA: 低域 RT60 乗数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`reverbShimmerAmount`**
  - EN: How much of the tail is pitch-shifted (0 - 100 %).
  - JA: テールのうちピッチシフトされる量（0 - 100 %）。
  - [ ] OK    Fix: 

- **`reverbShimmerPitch`**
  - EN: The interval the shimmer climbs by on every pass through the tank.
  - JA: タンクを通るたびにシマーが上昇する音程。
  - [ ] OK    Fix: 

- **`reverbSize`**
  - EN: Room size multiplier of the reverb module (0.5 - 2.0x).
  - JA: リバーブモジュールのルームサイズ乗数（0.5 - 2.0x）。
  - [ ] OK    Fix: 

- **`reverbTone`**
  - EN: Low-pass the reverb tail (1 - 20 kHz).
  - JA: リバーブテールにローパスを掛けます（1 - 20 kHz）。
  - [ ] OK    Fix: 

- **`reverbType`**
  - EN: Reverb preset: sets the model, the reflections and the room in one go. Editing any of them afterwards makes it Custom.
  - JA: リバーブプリセット：モデル、反射、ルームを一度に設定します。その後いずれかを編集すると Custom になります。
  - [ ] OK    Fix: 

- **`settingsFeedDevice`**
  - EN: Compute device used for the effects feed stage. Applies at the next Processing start.
  - JA: エフェクトフィードステージに使う演算デバイス。次の Processing 開始時に適用されます。
  - [ ] OK    Fix: 

- **`settingsFxFeed`**
  - EN: Feed effects from each other geometrically, or through the matrix alone (no geometric delay or attenuation).
  - JA: エフェクト同士を幾何学的にフィードするか、マトリクスだけで（幾何学的なディレイや減衰なしで）フィードするかを選択。
  - [ ] OK    Fix: 

- **`settingsLinkMode`**
  - EN: The link mode a NEW effects channel is stamped with (off, absolute or relative). Existing channels keep their own.
  - JA: 新しいエフェクトチャンネルに付与されるリンクモード（オフ、絶対、相対）。既存のチャンネルは各自の設定を保持します。
  - [ ] OK    Fix: 

- **`settingsLinkNames`**
  - EN: Names of the eight effect link groups. Shown on the Channel Parameters combo, the Chain badge and the sends matrix.
  - JA: 8つのエフェクトリンクグループの名前。Channel Parameters のコンボ、Chain のバッジ、センドマトリクスに表示されます。
  - [ ] OK    Fix: 

- **`settingsLoopGuard`**
  - EN: Automatically mute an effect-to-effect feed that is running away. The one setting here that applies live.
  - JA: 暴走しているエフェクト間フィードを自動的にミュートします。ここで唯一、即座に反映される設定です。
  - [ ] OK    Fix: 

- **`settingsLoopGuardCeiling`**
  - EN: Peak level at which the loop guard trips (dBFS). Applies at the next Processing start.
  - JA: ループガードが作動するピークレベル（dBFS）。次の Processing 開始時に適用されます。
  - [ ] OK    Fix: 

- **`settingsMaxDelay`**
  - EN: Longest delay any effects channel may buffer, in seconds; sizes every delay module. Applies at the next Processing start.
  - JA: 各エフェクトチャンネルがバッファできる最長ディレイ（秒）。すべてのディレイモジュールのサイズを決めます。次の Processing 開始時に適用されます。
  - [ ] OK    Fix: 

- **`settingsRelayout`**
  - EN: Long-press to put every effect return back on the default ring around the stage. Once a return has been moved by hand, adding or removing effect channels leaves the positions alone; this also makes them follow the channel count again.
  - JA: 長押しで、すべてのエフェクトリターンをステージを囲む既定のリング上に戻します。リターンを手動で動かすと、エフェクトチャンネルを追加・削除しても位置は変わらなくなります。これを押すと、再びチャンネル数に合わせて配置されます。
  - [ ] OK    Fix: 

- **`settingsReturnCushion`**
  - EN: Blocks of cushion on the effect return rings (Auto = the ledger decides). Applies at the next Processing start.
  - JA: エフェクトリターンのリングのクッションブロック数（自動 = 台帳が決定）。次の Processing 開始時に適用されます。
  - [ ] OK    Fix: 

- **`settingsWorkerThreads`**
  - EN: Number of effects worker threads (-1 = automatic, the reverb-feed rule). Applies at the next Processing start.
  - JA: エフェクトのワーカースレッド数（-1 = 自動、リバーブフィードのルール）。次の Processing 開始時に適用されます。
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Long-press to solo this effect return.
  - JA: 長押しでこのエフェクトリターンをソロにします。
  - [ ] OK    Fix: 

- **`soloEffects`**
  - EN: Long-press to solo the effect returns: the direct signal is muted.
  - JA: 長押しでエフェクトリターンをソロにします。直接音はミュートされます。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Effects Configuration to file (overwrite with confirmation).
  - JA: エフェクト設定をファイルに保存（上書きは確認付き）。
  - [ ] OK    Fix: 

- **`tapLevel`**
  - EN: This tap's level.
  - JA: このタップのレベル。
  - [ ] OK    Fix: 

- **`tapTime`**
  - EN: This tap's delay time. In Pattern mode the pattern sets it and the slider follows; moving it switches to Manual, starting every tap from the pattern's times.
  - JA: このタップのディレイ時間。Patternモードではパターンが決め、スライダーが追従します。動かすとManualに切り替わり、各タップはパターンの時間から始まります。
  - [ ] OK    Fix: 

- **`tremBypass`**
  - EN: Bypass the tremolo module.
  - JA: トレモロモジュールをバイパスします。
  - [ ] OK    Fix: 

- **`tremDepth`**
  - EN: Tremolo depth in dB (0 - 60 dB).
  - JA: トレモロの深さ（dB、0 - 60 dB）。
  - [ ] OK    Fix: 

- **`tremMix`**
  - EN: Dry/wet mix of the tremolo (wet %).
  - JA: トレモロのドライ/ウェットミックス（ウェット %）。
  - [ ] OK    Fix: 

- **`tremRate`**
  - EN: Tremolo rate (0.05 - 20 Hz).
  - JA: トレモロのレート（0.05 - 20 Hz）。
  - [ ] OK    Fix: 

- **`tremShape`**
  - EN: Blend the tremolo LFO from sine (0) to triangle (1).
  - JA: トレモロLFOを正弦波（0）から三角波（1）へブレンドします。
  - [ ] OK    Fix: 

## `effects.labels`

- **`returnsHome`**
  - EN: An effect return always comes home: the movement travels as an offset, and the position you set is never overwritten.
  - JA: エフェクトリターンは常に元の位置に戻ります。動きはオフセットとして加算され、設定した位置が上書きされることはありません。
  - [ ] OK    Fix: 

## `effects.messages`

- **`assignedGroup`**
  - EN: Effect {channel} assigned to {group}
  - JA: エフェクト {channel} を {group} に割り当てました
  - [ ] OK    Fix: 

- **`cleared`**
  - EN: Effect chain cleared.
  - JA: エフェクトチェーンをクリアしました。
  - [ ] OK    Fix: 

- **`clearedAll`**
  - EN: Every effect chain cleared.
  - JA: すべてのエフェクトチェーンをクリアしました。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Effects configuration loaded.
  - JA: エフェクト設定を読み込みました。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Effects configuration saved.
  - JA: エフェクト設定を保存しました。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - JA: エラー: {error}
  - [ ] OK    Fix: 

- **`groupMuteNeedsGroup`**
  - EN: This effect is not in a link group, so there is no group to mute.
  - JA: このエフェクトはリンクグループに属していないため、ミュートするグループがありません。
  - [ ] OK    Fix: 

- **`relayoutDone`**
  - EN: Every effect return is back on the default ring.
  - JA: すべてのエフェクトリターンを既定のリング上に再配置しました。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Select a project folder first.
  - JA: まずプロジェクトフォルダを選択してください。
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Effect {channel} removed from its link group
  - JA: エフェクト {channel} をリンクグループから外しました
  - [ ] OK    Fix: 

## `effects.sends`

- **`announce.forbidden`**
  - EN: an effect cannot feed itself
  - JA: エフェクトは自分自身にフィードできません
  - [ ] OK    Fix: 

- **`announce.into`**
  - EN: into effect
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.off`**
  - EN: off
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.on`**
  - EN: on
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fieldClosed`**
  - EN: The channels of the matrix have changed: the level being typed was not applied.
  - JA: マトリクスのチャンネルが変わりました。入力中のレベルは適用されていません。
  - [ ] OK    Fix: 

- **`gesture.level`**
  - EN: Effect Send Level
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.toggle`**
  - EN: Effect Send Switch
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: Click a cell to switch a send; drag up or down to set its level (Shift = fine), or right-click to type it in dB. With the arrow keys: Enter or Space switches, + and - move the level. Rows: every input, then every effect return. Columns: every effect. The hatched diagonal is an effect feeding itself, which is refused.
  - JA: セルをクリックでセンドを切り替え、上下にドラッグでレベルを設定します（Shift = 微調整）。右クリックでレベルを dB で入力できます。矢印キーで選んだセルでは、Enter またはスペースで切り替え、+ と - でレベルを変更します。行：すべての入力、続いてすべてのエフェクトリターン。列：すべてのエフェクト。斜線の対角セルはエフェクト自身へのフィードで、拒否されます。
  - [ ] OK    Fix: 

## `effects.settings`

- **`note`**
  - EN: Everything here except the Loop guard switch applies at the next Processing start: the engine reads these settings when it prepares.
  - JA: Loop guard スイッチを除き、ここにあるすべての設定は次の Processing 開始時に適用されます。エンジンは準備時にこれらの設定を読み込むためです。
  - [ ] OK    Fix: 

## `eq.status`

- **`off`**
  - EN: EQ OFF
  - JA: EQ オフ
  - [ ] OK    Fix: 

- **`on`**
  - EN: EQ ON
  - JA: EQ オン
  - [ ] OK    Fix: 

## `fileManager.dialogs`

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - JA: プロジェクトフォルダーを選択
  - [ ] OK    Fix: 

## `fileManager.errors`

- **`backupFailed`**
  - EN: Could not back up {file} into {folder}, so it was not saved: the file on disk is unchanged.
  - JA: {file} を {folder} にバックアップできなかったため、保存しませんでした。ディスク上のファイルは変更されていません。
  - [ ] OK    Fix: 

- **`backupNotFound`**
  - EN: Backup not found
  - JA: バックアップが見つかりません
  - [ ] OK    Fix: 

- **`channelListMismatchNotConfirmed`**
  - EN: Load refused: the channel list in {path} differs from this session and the load was not confirmed.
  - JA: 読み込みを拒否しました：{path} のチャンネルリストがこのセッションと異なり、読み込みが確認されませんでした。
  - [ ] OK    Fix: 

- **`configStateInvalid`**
  - EN: Config state is invalid
  - JA: 設定状態が無効です
  - [ ] OK    Fix: 

- **`failedApply`**
  - EN: Failed to apply: {sections}
  - JA: 適用に失敗しました: {sections}
  - [ ] OK    Fix: 

- **`failedCreateFolder`**
  - EN: Failed to create project folder: {path}
  - JA: プロジェクトフォルダーの作成に失敗しました: {path}
  - [ ] OK    Fix: 

- **`failedCreateValueTree`**
  - EN: Failed to create ValueTree from XML: {path}
  - JA: XMLからValueTreeを作成できませんでした: {path}
  - [ ] OK    Fix: 

- **`failedCreateXML`**
  - EN: Failed to create XML from state
  - JA: 状態からXMLを作成できませんでした
  - [ ] OK    Fix: 

- **`failedParseXML`**
  - EN: Failed to parse XML file: {path}
  - JA: XMLファイルの解析に失敗しました: {path}
  - [ ] OK    Fix: 

- **`failedWriteFile`**
  - EN: Failed to write file: {path}. The file on disk is unchanged.
  - JA: ファイルの書き込みに失敗しました: {path}。ディスク上のファイルは変更されていません。
  - [ ] OK    Fix: 

- **`fileNotFound`**
  - EN: File not found: {path}
  - JA: ファイルが見つかりません: {path}
  - [ ] OK    Fix: 

- **`invalidConfigStructure`**
  - EN: Invalid configuration file structure
  - JA: 設定ファイルの構造が無効です
  - [ ] OK    Fix: 

- **`noEffectDataInFile`**
  - EN: No effects data found in file
  - JA: ファイルにエフェクトデータが見つかりません
  - [ ] OK    Fix: 

- **`noInputDataInFile`**
  - EN: No input data found in file
  - JA: ファイルに入力データが見つかりません
  - [ ] OK    Fix: 

- **`noInputDataInSnapshot`**
  - EN: No input data in snapshot
  - JA: スナップショットに入力データがありません
  - [ ] OK    Fix: 

- **`noLFOPresetDataInFile`**
  - EN: No LFO preset data found in file
  - JA: ファイルにLFOプリセットデータが見つかりません
  - [ ] OK    Fix: 

- **`noNetworkDataInFile`**
  - EN: No network data found in file
  - JA: ファイルにネットワークデータが見つかりません
  - [ ] OK    Fix: 

- **`noNetworkSections`**
  - EN: No network sections found in file
  - JA: ファイルにネットワークセクションが見つかりません
  - [ ] OK    Fix: 

- **`noOutputDataInFile`**
  - EN: No output data found in file
  - JA: ファイルに出力データが見つかりません
  - [ ] OK    Fix: 

- **`noProjectFolder`**
  - EN: No project folder specified
  - JA: プロジェクトフォルダーが指定されていません
  - [ ] OK    Fix: 

- **`noReverbDataInFile`**
  - EN: No reverb data found in file
  - JA: ファイルにリバーブデータが見つかりません
  - [ ] OK    Fix: 

- **`noScopeDataInTemplate`**
  - EN: No scope data found in template file
  - JA: テンプレートファイルにスコープデータが見つかりません
  - [ ] OK    Fix: 

- **`noSystemDataInFile`**
  - EN: No valid system data found in file: {path}
  - JA: ファイルに有効なシステムデータが見つかりません: {path}
  - [ ] OK    Fix: 

- **`noValidProjectFolder`**
  - EN: No valid project folder
  - JA: 有効なプロジェクトフォルダーがありません
  - [ ] OK    Fix: 

- **`prefixEffects`**
  - EN: Effects: 
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixInputs`**
  - EN: Inputs: 
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixNetwork`**
  - EN: Network: 
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixOutputs`**
  - EN: Outputs: 
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixReverbs`**
  - EN: Reverbs: 
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixSystem`**
  - EN: System: 
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reservedSnapshotName`**
  - EN: Not a usable snapshot name: {name}. Windows reserves it for a device (CON, PRN, AUX, NUL, COM1-9, LPT1-9), or it holds one of < > " | ? * or a control character.
  - JA: 使用できないスナップショット名です：{name}。Windowsがデバイス用に予約している名前（CON、PRN、AUX、NUL、COM1-9、LPT1-9）か、< > " | ? * のいずれかまたは制御文字が含まれています。
  - [ ] OK    Fix: 

- **`snapshotDoesNotExist`**
  - EN: Snapshot does not exist
  - JA: スナップショットが存在しません
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot not found
  - JA: スナップショットが見つかりません
  - [ ] OK    Fix: 

- **`snapshotNotFoundNamed`**
  - EN: Snapshot not found: {name}
  - JA: スナップショットが見つかりません: {name}
  - [ ] OK    Fix: 

- **`unusableSnapshotName`**
  - EN: Not a usable snapshot name: {name}. A name cannot contain /, \ or :
  - JA: 使用できないスナップショット名です: {name}。名前に /、\、: は使用できません
  - [ ] OK    Fix: 

## `fileManager.warnings`

- **`listsDiffer`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check their hardware patch, then store the complete config.
  - JA: system.xml と {file} のチャンネル一覧が異なります（{channels}）。ショーにはすべて入っています。ハードウェアパッチを確認してから、完全な設定を保存してください。
  - [ ] OK    Fix: 

- **`listsDifferNoPatch`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check them, then store the complete config.
  - JA: system.xml と {file} のチャンネル一覧が異なります（{channels}）。ショーにはすべて入っています。確認してから、完全な設定を保存してください。
  - [ ] OK    Fix: 

- **`noLastShow`**
  - EN: No show is opened: there is no last show to open.
  - JA: ショーは開かれていません：前回のショーがありません。
  - [ ] OK    Fix: 

- **`noShowAt`**
  - EN: No show is opened: there is none at {path}
  - JA: ショーは開かれていません：{path} にショーがありません
  - [ ] OK    Fix: 

- **`notOpened`**
  - EN: (not opened)
  - JA: （未読み込み）
  - [ ] OK    Fix: 

## `headTrackerSetup`

- **`checkingDongle`**
  - EN: Written. Waiting for the dongle to answer...
  - JA: 書き込みました。ドングルの応答を待っています...
  - [ ] OK    Fix: 

- **`checkingUnit`**
  - EN: Written. Waiting for the dongle to hear the head unit...
  - JA: 書き込みました。ドングルがヘッドユニットを受信するのを待っています...
  - [ ] OK    Fix: 

- **`dongleCurrent`**
  - EN: Dongle: firmware {version}
  - JA: ドングル：ファームウェア{version}
  - [ ] OK    Fix: 

- **`dongleIncompatible`**
  - EN: The connected dongle does not work with this app. Set it up again.
  - JA: 接続されているドングルはこのアプリでは動作しません。設定し直してください。
  - [ ] OK    Fix: 

- **`dongleOther`**
  - EN: Dongle: firmware {version}. This app brings {wanted}: set the dongle up again, and all head units too.
  - JA: ドングル：ファームウェア{version}。このアプリに含まれるのは{wanted}です。ドングルとすべてのヘッドユニットを設定し直してください。
  - [ ] OK    Fix: 

- **`dongleSilent`**
  - EN: The firmware is written, but the dongle does not answer. Disconnect it, connect it again, and close other programs that use it.
  - JA: ファームウェアは書き込まれましたが、ドングルが応答しません。取り外して接続し直し、ドングルを使用している他のプログラムを終了してください。
  - [ ] OK    Fix: 

- **`dongleWorks`**
  - EN: The dongle works, with firmware {version}. Label it, because all boards look the same. Now set up the head units.
  - JA: ドングルが動作しています（ファームウェア{version}）。ボードはどれも同じ外観なので、ラベルを貼ってください。次にヘッドユニットを設定してください。
  - [ ] OK    Fix: 

- **`found`**
  - EN: Board found on {drive}. What should it be?
  - JA: {drive}にボードが見つかりました。何として使いますか？
  - [ ] OK    Fix: 

- **`foundNoSensor`**
  - EN: Board found on {drive}. It has no motion sensor, so it can only be a dongle.
  - JA: {drive}にボードが見つかりました。モーションセンサーがないため、ドングルとしてのみ使えます。
  - [ ] OK    Fix: 

- **`intro`**
  - EN: Makes a Seeed XIAO nRF52840 Sense into the dongle, which stays on the computer, or into a head unit. Connect one board by USB and press its reset button (RST) twice quickly.
  - JA: Seeed XIAO nRF52840 Senseを、コンピューターに接続したままにするドングル、またはヘッドユニットにします。ボードを1枚だけUSBで接続し、リセットボタン（RST）を素早く2回押してください。
  - [ ] OK    Fix: 

- **`noDongle`**
  - EN: No dongle connected.
  - JA: ドングルが接続されていません。
  - [ ] OK    Fix: 

- **`noDrive`**
  - EN: If no board is found, try another USB cable: many only carry power.
  - JA: ボードが見つからない場合は、別のUSBケーブルを試してください。給電専用のケーブルも多くあります。
  - [ ] OK    Fix: 

- **`noUnits`**
  - EN: No head unit is heard. One with other firmware may not be: set it up again.
  - JA: ヘッドユニットを受信していません。ファームウェアが異なるものは受信できないことがあります。設定し直してください。
  - [ ] OK    Fix: 

- **`notChecked`**
  - EN: The firmware is written, but could not be checked: no dongle was connected. With one, the head unit appears below.
  - JA: ファームウェアは書き込まれましたが、ドングルが接続されていなかったため確認できませんでした。ドングルを接続すると、ヘッドユニットが下に表示されます。
  - [ ] OK    Fix: 

- **`otherBoard`**
  - EN: The board on {drive} is not a XIAO nRF52840 ({board}).
  - JA: {drive}のボードはXIAO nRF52840ではありません（{board}）。
  - [ ] OK    Fix: 

- **`otherDongle`**
  - EN: The firmware is written, but the dongle that answers has firmware {version}. Is another dongle connected?
  - JA: ファームウェアは書き込まれましたが、応答したドングルのファームウェアは{version}です。別のドングルが接続されていませんか？
  - [ ] OK    Fix: 

- **`receiverOff`**
  - EN: USB head trackers are switched off in the settings file (headtrackUsbEnabled).
  - JA: USBヘッドトラッカーは設定ファイルで無効になっています（headtrackUsbEnabled）。
  - [ ] OK    Fix: 

- **`several`**
  - EN: More than one board is in setup mode. Leave only one connected.
  - JA: 設定モードのボードが複数あります。1枚だけ接続してください。
  - [ ] OK    Fix: 

- **`unitSilent`**
  - EN: The firmware is written, but the dongle does not hear the head unit. Keep it powered and near the dongle, and try again.
  - JA: ファームウェアは書き込まれましたが、ドングルがヘッドユニットを受信できません。電源を入れたままドングルの近くに置き、もう一度試してください。
  - [ ] OK    Fix: 

- **`unitSilentOldDongle`**
  - EN: The firmware is written, but the dongle has firmware {version} and may not hear the head unit. Set up the dongle with {wanted} too.
  - JA: ファームウェアは書き込まれましたが、ドングルのファームウェアは{version}のため、ヘッドユニットを受信できない可能性があります。ドングルも{wanted}で設定してください。
  - [ ] OK    Fix: 

- **`unitWorks`**
  - EN: Head unit {unit} works, with firmware {version}. Label it with this name: it is now in the Head Tracking list.
  - JA: ヘッドユニット{unit}が動作しています（ファームウェア{version}）。この名前のラベルを貼ってください。「Head Tracking」の一覧に表示されています。
  - [ ] OK    Fix: 

- **`unitsHeard`**
  - EN: Head units heard: {units}
  - JA: 受信中のヘッドユニット：{units}
  - [ ] OK    Fix: 

- **`versionNote`**
  - EN: This app brings firmware {version}. Set up the dongle and all head units with it: boards with different firmware may not hear each other.
  - JA: このアプリにはファームウェア{version}が含まれています。ドングルとすべてのヘッドユニットをこのバージョンで設定してください。ファームウェアが異なるボード同士は通信できないことがあります。
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for a board in setup mode...
  - JA: 設定モードのボードを待っています...
  - [ ] OK    Fix: 

- **`writeFailed`**
  - EN: The firmware could not be written ({reason}). Press the board's reset button twice quickly and try again.
  - JA: ファームウェアを書き込めませんでした（{reason}）。ボードのリセットボタンを素早く2回押して、もう一度試してください。
  - [ ] OK    Fix: 

- **`writing`**
  - EN: Writing the firmware. Leave the board connected...
  - JA: ファームウェアを書き込んでいます。ボードを接続したままにしてください...
  - [ ] OK    Fix: 

## `help.admOsc`

- **`body`**
  - EN: ADM-OSC is a protocol aiming to improve interoperability for spatial sound. It sends Cartesian positions (X, Y, Z) or polar values (AED for Azimuth, Elevation, Distance) from the console or from a DAW's automation curves.\nData is sent normalised:\n- between -1.0 and 1.0 for X, Y and Z;\n- between 0.0 to 1.0 for distance,\n- between -180° to 180° for Azimuth\n- between -90° to 90° for elevation.\nThe origin point can be moved and the mapping can also be adjusted in different segments for the inner and outer parts of the stage.\nWhen dragging the handles on the graphs, holding the shift key will apply symmetrical adjustments on the opposite side.
  - JA: ADM-OSCマッピング\n\nADM-OSCは空間音響の相互運用性を向上させるプロトコルです。コンソールやDAWのオートメーションカーブからデカルト座標（X, Y, Z）または極座標値（AED：方位角、仰角、距離）を送信します。\nデータは正規化されて送信されます：\n- X、Y、Zは-1.0から1.0の間\n- 距離は0.0から1.0の間\n- 方位角は-180°から180°の間\n- 仰角は-90°から90°の間\n原点を移動でき、マッピングはステージの内側と外側で異なるセグメントに調整できます。\nグラフのハンドルをドラッグする際、Shiftキーを押すと反対側に対称的な調整が適用されます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: ADM-OSC Mappings
  - JA: ADM-OSC Mappings
  - [ ] OK    Fix: 

## `help.automOtion`

- **`body`**
  - EN: One time movement can also be programmed and triggered manually or triggered by sound level.\nThe coordinates are either relative from the start position or absolute relative to the origin point.\nThe input can either stay at the end position or revert to the starting position.\nInput position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.\nFor audio level triggering select the sound level above which the movement will start. When the sound drops below the reset level the movement will be rearmed, ready to be triggered again. New movement automation will not be possible while the input is moving.
  - JA: 一回限りの動きをプログラムし、手動またはサウンドレベルでトリガーできます。\n座標は開始位置からの相対値または原点に対する絶対値です。\n入力は終了位置に留まるか開始位置に戻ることができます。\n移動中は位置を変更できませんが、入力との対話により位置オフセットが変更されます。\nオーディオレベルトリガーでは、動きが開始するしきい値を選択します。サウンドがリセットレベル以下になると動きが再準備されます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: AutomOtion
  - JA: AutomOtion
  - [ ] OK    Fix: 

## `help.binaural`

- **`body`**
  - EN: The Binaural renderer is used for:\n- listening to a rough spatial mix on headphones,\n- creating a mix for stereo output,\n- listening to a single soloed track through the spatial processing.\nThis may take the place of your master mix if it's only feeding headphones and media mix.\n\nRender Mode selects the algorithm: ORTF (legacy) emulates a virtual microphone pair; Structural HRTF is a parametric head model (adjust Head Radius to your head); SOFA file renders measured HRTFs — the built-in SADIE II KU100 set or your own SOFA files imported into the project.\n\nOrbit and Head Yaw are two different things, and it matters. Orbit is WHERE YOU SIT: it moves the listener around a circle of Listener Distance about the stage origin, always facing the origin. It does not turn your head — it walks you around the room, so every source changes distance and gets louder or quieter. Head Yaw turns you on the spot from that seat. The Map shows the listener as a head glyph so you can see which one you moved.\n\nHead Tracking rotates the scene with your head so it stays anchored to the stage. Select Webcam (camera-based, no extra hardware) or, when a USB receiver is connected, a head tracker itself — every tracker in range appears as its own entry. Look at the stage center and press Set Zero to calibrate; the Head Yaw dial and the live readout below the selector both follow the tracker. Yaw is measured from your seat, so zero always means facing the origin and changing Orbit re-aims the tracker's zero with you. Manual orientation uses the yaw/pitch/roll values from the Listener Geometry panel (head glyph button) instead.\n\nIn the HRTF modes the spatialised reverb is also rendered at the node positions (studio preview only, balanced by the reverb level); the listener placement (orbit, sideways offset, ear height) lives in the Listener Geometry panel. Note ORTF (legacy) ignores the sideways offset and ear height and always uses 1.5 m, so switching between it and an HRTF mode can move the listener. Delay and level settings allow you to eventually match the sound at the FOH position.
  - JA: バイノーラルレンダラー\n\nBinaural Rendererの用途：\n- ヘッドフォンで大まかな空間ミックスを聴く\n- ステレオ出力用のミックスを作成する\n- ソロにした1トラックを空間処理を通して聴く\nヘッドフォンとメディアミックスにしか送らない場合、マスターミックスの代わりになります。\n\nRender Mode でアルゴリズムを選びます：ORTF（レガシー）は仮想マイクペアをエミュレートします。ストラクチュラルHRTFはパラメトリックな頭部モデルです（Head Radius を自分の頭に合わせて調整）。SOFAファイルは実測HRTFでレンダリングします — 内蔵のSADIE II KU100セット、またはプロジェクトにインポートした独自のSOFAファイルを使えます。\n\nOrbit と Head Yaw は別のもので、その違いは重要です。Orbit は「どこに座るか」です：Listener Distance を半径とする円上でステージ原点の周りを移動し、常に原点を向きます。頭は回らず、部屋の中を歩き回るため、すべてのソースの距離が変わり、音が大きくなったり小さくなったりします。Head Yaw は、その座席でその場で向きを変えます。Map ではリスナーが頭のグリフで表示されるので、どちらを動かしたか確認できます。\n\nHead Tracking は、頭の動きに合わせてシーンを回転させ、ステージに固定されたままにします。Webcam（カメラベース、追加ハードウェア不要）を選ぶか、USBレシーバー接続時はヘッドトラッカー本体を選びます — 範囲内のトラッカーはそれぞれ個別の項目として表示されます。ステージ中央を見て Set Zero を押すと校正されます。Head Yaw のダイヤルと、セレクター下のライブ表示は、どちらもトラッカーに追従します。ヨーは座席から測定されるため、ゼロは常に原点を向いた状態を意味し、Orbit を変えるとトラッカーのゼロも一緒に向き直ります。Manual orientation では、代わりに Listener Geometry パネル（頭のグリフのボタン）のヨー/ピッチ/ロールの値を使います。\n\nHRTFモードでは、空間化されたリバーブもノード位置でレンダリングされます（スタジオでのプレビュー専用、リバーブレベルでバランス調整）。リスナーの配置（Orbit、横方向オフセット、耳の高さ）は Listener Geometry パネルにあります。ORTF（レガシー）は横方向オフセットと耳の高さを無視して常に1.5 mを使うため、ORTFとHRTFモードを切り替えるとリスナーが移動することがあります。ディレイとレベルの設定で、FOH位置の音に合わせることができます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Binaural Renderer
  - JA: Binaural Renderer
  - [ ] OK    Fix: 

## `help.clusters`

- **`body`**
  - EN: Clusters are groups of inputs that can be manipulated and animated as a whole.\nEach input can only be part of one cluster.\nEach cluster can only have one input with tracking fully enabled. Then this input will become the reference points for the cluster.\nIf no input with tracking is part of the cluster then there are two modes for the reference point of the cluster. Either the first input assigned in the list becomes the reference or the barycentre, in other words the center of gravity or the middle of the shape formed by the assigned inputs.\nAll inputs of the clusters can be moved by dragging the reference point. The individual inputs (other than a first input that would be a reference point) can still be adjusted individually. Dragging an input with tracking activated that is also a reference point for a cluster will affect its position offset and the position of the other inputs of the cluster normally.\nAll inputs in a cluster can be rotated or scaled around the reference point.\nAll clusters can be assigned an animation via an LFO. The positions X, Y and Z, the rotation and scale of the cluster can be controlled. The LFO has a period and a phase setting. Each individual parameter has shape, amplitude, rate and phase. The LFO settings can be assigned to pads for a quick recall. A right click will store the LFO parameters to a pad. Double clicking the top of the pad will allow to edit the name of the preset. Clicking or tapping a pad will recall the settings whether the LFO is running or not, but it will not start it if is isn't. A double click/tap will load and start the LFO.\nAll input clusters share the same set of LFO presets.
  - JA: クラスターは全体として操作・アニメーションできる入力のグループです。\n各入力は1つのクラスターにのみ所属できます。\n各クラスターにはトラッキングが完全に有効な入力が1つだけ設定でき、その入力がクラスターの基準点になります。\nトラッキング入力がない場合、基準点には2つのモードがあります：リスト最初の入力か、割り当てられた入力の重心です。\n基準点をドラッグしてすべての入力を移動できます。個々の入力も個別に調整可能です。トラッキングが有効で基準点でもある入力をドラッグすると、その位置オフセットとクラスターの他の入力の位置が通常通り影響を受けます。\nクラスター内のすべての入力を基準点を中心に回転・スケーリングできます。\nすべてのクラスターにLFOアニメーションを割り当てられます。X、Y、Z位置、回転、スケールを制御できます。LFO設定をパッドに割り当てて素早く呼び出せます。右クリックでLFOパラメータをパッドに保存します。パッド上部をダブルクリックするとプリセット名を編集できます。パッドをクリックまたはタップするとLFOの実行状態に関係なく設定を呼び出しますが、停止中のLFOは開始しません。ダブルクリック/タップでLFOを読み込んで開始します。\nすべてのクラスターは同じLFOプリセットセットを共有します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Clusters
  - JA: クラスター
  - [ ] OK    Fix: 

## `help.diagnostics`

- **`body`**
  - EN: The diagnostic tools are hidden by default: long-press the Diagnostics button below to show or hide them. They appear automatically when the previous session did not shut down cleanly.\nTo send feedback or report a problem, click Report Issue: it opens the project's GitHub issue tracker in your browser. Describe what happened, what you expected and the steps to reproduce it, then attach the exported diagnostic data.\nExport Logs copies the useful data to a WFS-DIY-logs folder at the location you choose: the logs of the current and up to five previous sessions, plus the application settings file. Attach this folder (or a zip of it) to your report.\nThe session logs contain start-up information (application version, operating system, CPU, channel counts), project loading, network activity and errors. No audio is ever recorded.\nOpen Log Folder shows the raw session logs on disk (the WFS-DIY/logs folder in the user application data directory), useful to find a specific session.\nCopy System Info puts a short summary on the clipboard — application version, operating system, CPU and the current audio device with its sample rate and buffer size — ready to paste into an issue.
  - JA: 診断ツールは既定では非表示です。下の Diagnostics ボタンを長押しすると表示／非表示が切り替わります。前回のセッションが正常に終了しなかった場合は自動的に表示されます。\nフィードバックや問題の報告には「問題を報告」（Report Issue）をクリックします。ブラウザーでプロジェクトの GitHub イシュートラッカーが開きます。何が起きたか、何を期待していたか、再現手順を記載し、エクスポートした診断データを添付してください。\n「ログをエクスポート」（Export Logs）は、選択した場所の WFS-DIY-logs フォルダーに有用なデータをコピーします。現在のセッションと最大5つ前までのセッションのログ、およびアプリケーション設定ファイルが含まれます。このフォルダー（または zip）を報告に添付してください。\nセッションログには起動情報（アプリのバージョン、OS、CPU、チャンネル数）、プロジェクトの読み込み、ネットワーク活動、エラーが記録されます。音声が記録されることはありません。\n「ログフォルダーを開く」（Open Log Folder）は、ディスク上の生のセッションログ（ユーザーのアプリケーションデータにある WFS-DIY/logs フォルダー）を表示します。特定のセッションを探すのに便利です。\n「システム情報をコピー」（Copy System Info）は、アプリのバージョン、OS、CPU、現在のオーディオデバイス（サンプルレートとバッファーサイズ）の短い要約をクリップボードにコピーします。そのままイシューに貼り付けられます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Diagnostics & Feedback
  - JA: 診断とフィードバック
  - [ ] OK    Fix: 

## `help.effects`

- **`body`**
  - EN: An effects channel is a chain of eleven modules (distortion, two EQs, two dynamics, chorus/flanger, phaser, tremolo, reverb, multitap delay, bitcrusher) fed by inputs and by other effects through the sends matrix. Its output is a RETURN placed on the stage like an input: it renders through the WFS arrays from its own position, with the same feed orientation, attenuation law and mutes an input has.\nThe header mirrors the Reverb tab: channel selector, name, map visibility, Edit on Map, Solo Effects, Mute, Solo and the emergency Clear (long-press; hold Ctrl to clear every chain). The three dots are the engine's word on this channel: loop guard tripped, part of a feedback cycle, fed by an input (the entry point of its bunch).\nLink groups are not like reverbs, which are one system: a channel in a group shares its chain (order, bypasses, module parameters) with the other members by each member's link mode - Absolute copies, Relative keeps the offset, Off receives nothing - while its movements, sends, mutes and position never propagate. Ctrl-drag any control to edit this channel alone. Mute Group mutes every member once and leaves each independently editable.
  - JA: エフェクトチャンネルは11個のモジュール（ディストーション、EQ×2、ダイナミクス×2、コーラス/フランジャー、フェイザー、トレモロ、リバーブ、マルチタップディレイ、ビットクラッシャー）のチェーンで、センドマトリクスを通じて入力と他のエフェクトから供給されます。その出力はリターンで、入力と同じようにステージ上に配置され、自身の位置からWFSアレイで再生されます。向き、減衰法則、ミュートも入力と同じです。\nヘッダーは Reverb タブと同じ構成です：チャンネル選択、名前、マップ表示、Edit on Map、Solo Effects、Mute、Solo、緊急用の Clear（長押し。Ctrlを押しながらですべてのチェーンをクリア）。3つのドットはこのチャンネルに関するエンジンの状態を示します：ループガード作動、フィードバックループの一部、入力から供給（そのまとまりの入口）。\nリンクグループは、1つのシステムであるリバーブとは異なります。グループ内のチャンネルは、各メンバーのリンクモードに従ってチェーン（順序、バイパス、モジュールパラメータ）を他のメンバーと共有します — Absolute：コピー、Relative：差分を保持、Off：何も受け取らない。一方、動き、センド、ミュート、位置は伝播しません。Ctrlを押しながらコントロールをドラッグすると、このチャンネルだけを編集できます。Mute Group は各メンバーを一度ずつミュートし、それぞれを個別に編集できる状態に保ちます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects
  - JA: エフェクト
  - [ ] OK    Fix: 

## `help.effectsChain`

- **`body`**
  - EN: The strip shows the eleven modules in their current order: click a tile to edit that module, drag it left or right to move it in the chain. The dot on a tile says whether the module is ON, the bar shows its output level (gain reduction for Dynamics). The badge above says who else hears an edit; beside it the chain bypass (click-free, latency held) and the chain's latency.\nEach module's controls come from the CSV that documents them. The EQs add an interactive display and six band strips with Flatten and per-band Reset long-presses; the Dynamics add a gain-reduction meter; the delay adds its eight tap rows (dormant taps and Pattern-mode times dimmed); the reverb adds models and presets: the Model menu picks the reverb itself (FDN, Plate, Modulated Hall or Shimmer) and only that model's controls are shown, and a preset sets the model, the early reflections and the room at once - editing any of those values turns it back to Custom, while Tone and Mix stay as you set them.
  - JA: ストリップには11個のモジュールが現在の順序で表示されます：タイルをクリックでそのモジュールを編集、左右にドラッグでチェーン内を移動します。タイルのドットはモジュールがONかどうか、バーは出力レベル（ダイナミクスではゲインリダクション）を示します。上のバッジはこのチャンネルの編集が他のチャンネルにも反映されるかどうかを示し、その横にチェーンバイパス（クリックノイズなし、レイテンシー保持）とチェーンのレイテンシーがあります。\n各モジュールのコントロールは、それを記述したCSVから生成されます。EQにはインタラクティブなディスプレイと6つのバンドストリップ（Flattenとバンドごとの Reset は長押し）、ダイナミクスにはゲインリダクションメーター、ディレイには8つのタップ行（未使用のタップとPatternモードの時間は暗く表示）、リバーブにはモデルとプリセットが加わります：Model メニューでリバーブそのもの（FDN、Plate、Modulated Hall、Shimmer）を選ぶと、そのモデルのコントロールだけが表示されます。プリセットはモデル、アーリーリフレクション、ルームを一度に設定し、それらの値をどれか編集すると Custom に戻ります。Tone と Mix は設定したままです。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Chain
  - JA: エフェクトチェーン
  - [ ] OK    Fix: 

## `help.effectsMovements`

- **`body`**
  - EN: The LFO and AutomOtion of an effect return, laid out as the Inputs tab lays out the same two blocks. Both travel as OFFSETS the calculation engine adds to the authored position, and the two add to each other: the return always comes home, and the position you set is never overwritten.\nThere is no Stay/Return (a movement that ended somewhere else would move the room itself), no gyrophone (a return has no brightness cone to rotate) and no jitter. The feed geometry follows the base position; only the return follows base + offsets.
  - JA: エフェクトリターンのLFOとAutomOtion。Inputs タブと同じ2つのブロックを、同じ配置で備えています。どちらも計算エンジンが設定位置に加えるオフセットとして動き、2つは互いに加算されます：リターンは常に元の位置に戻り、設定した位置が上書きされることはありません。\nStay/Return（別の場所で終わる動きはルームそのものを動かしてしまう）、ジャイロフォン（リターンには回転させる輝度コーンがない）、ジッターはありません。フィードのジオメトリはベース位置に従い、リターンだけがベース + オフセットに従います。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Movements
  - JA: エフェクトの動き
  - [ ] OK    Fix: 

## `help.effectsSends`

- **`body`**
  - EN: The whole sends matrix, not one row: every input and every effect return as a source row, every effect as a destination column. Click a cell to switch a send, drag up or down to set its level (Shift = fine), right-click to type the level in dB, use the wheel to nudge. The hatched diagonal is an effect feeding itself, which is refused.\nThe selected effect's column is highlighted and the two buttons switch every send into it. A green badge marks a column fed by an input - the entry point of its bunch - and an amber one a column inside a feedback cycle. The loop guard (Settings) mutes a feed that runs away; Clear on the header flushes a chain that already has.
  - JA: 1行ではなくセンドマトリクス全体：すべての入力とすべてのエフェクトリターンがソース行、すべてのエフェクトが宛先の列です。セルをクリックでセンドを切り替え、上下にドラッグでレベルを設定（Shift = 微調整）、右クリックでレベルを dB で入力、ホイールで微調整します。斜線の対角セルはエフェクト自身へのフィードで、拒否されます。\n選択中のエフェクトの列がハイライトされ、2つのボタンでその列へのすべてのセンドを切り替えます。緑のバッジは入力から供給される列（そのまとまりの入口）、琥珀色のバッジはフィードバックサイクル内の列を示します。ループガード（Settings）は暴走したフィードをミュートし、ヘッダーの Clear は暴走済みのチェーンを消去します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Matrix
  - JA: エフェクトマトリクス
  - [ ] OK    Fix: 

## `help.effectsSettings`

- **`body`**
  - EN: The nine settings every effects channel shares: the eight link-group names and the mode a NEW channel is stamped with; whether effects feed each other geometrically or through the matrix alone; the worker threads, the return cushion, the loop guard and its ceiling, the longest delay any chain may buffer, and the compute device of the feed stage.\nEverything here except the loop-guard switch applies at the next Processing start, because the engine reads these settings when it prepares. Re-layout (long-press) lays every effect return out on the default ring again and hands the positions back to the application.
  - JA: すべてのエフェクトチャンネルが共有する9つの設定：8つのリンクグループ名と、新規チャンネルに付与されるモード、エフェクト同士を幾何学的にフィードするかマトリクスのみでフィードするか、ワーカースレッド、リターンクッション、ループガードとその上限、チェーンがバッファできる最長ディレイ、フィードステージの演算デバイス。\nループガードのスイッチを除き、ここにあるすべての設定は次の Processing 開始時に適用されます。エンジンは準備時にこれらの設定を読み込むためです。Re-layout Effects （長押し）はすべてのエフェクトリターンを既定のリング上に再配置し、位置をアプリケーションに戻します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Settings
  - JA: エフェクト設定
  - [ ] OK    Fix: 

## `help.floorReflections`

- **`body`**
  - EN: Simulating the floor reflections improves the naturalness of the sound. We don't expect sounds to play in a soundproof anechoic chamber. This setting helps recreate the expected floor reflections.\nThe level of the floor reflections can be adjusted as well as the low cut and the high frequency shelf filters. Diffusion adds a bit of chaos to simulate the unevenness of the floor.
  - JA: 床面反射のシミュレーションは音の自然さを向上させます。無響室で音が再生されることは期待していません。この設定は期待される床面反射を再現するのに役立ちます。\n床面反射のレベルは、ローカットフィルターや高域シェルフフィルターと共に調整できます。ディフュージョンは床の凹凸をシミュレートするために少しのカオスを加えます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Floor Reflections
  - JA: Floor Reflections
  - [ ] OK    Fix: 

## `help.gradientMap`

- **`body`**
  - EN: Gradient maps allow to control attenuation, height and high frequency filtering (shelf with a smooth slope centered at 1kHz) depending on the X, Y position. For example, you can fade out a sound when entering a certain zone, you can have high frequency roll-off when moving away from the front of the stage, you can automatically adjust the height of an actor even when they are standing on elevated platforms without having to control height manually.\nThere are three layers for attenuation, height and HF shelf. They can be toggled on and off and they also can be hidden. The focused layer will look dimmed if disabled. Unfocused layers will look dimmed if active and only the shape outlines will be visible if they are deactivated.\nEach layer has a mapping control for white and black to adjust the range of the effect. The curve setting adjusts the transition.\nEach layer can have editable shapes (rectangle, ellipse or polygon) with either a single shade of grey, a linear gradient or a radial gradient. End points of the gradients can be adjusted.\nWhen creating a polygon click for each corner. Double-clicking will create a last corner and close the shape.\nDouble-clicking an existing point on a rectangle or a polygon will remove this corner. Double-clicking on a side will add a new point.\nThe scale and rotation of each shape can be edited for its center or from the origin point.\nWhen enabled the corner points of the rectangles and polygons can also be edited individually.\nShapes and layers can be copied to another layer on the same input or any other input.\nGradient map settings are stored in the input files.
  - JA: グラデーションマップはX、Y位置に応じて減衰、高さ、高周波フィルタリング（1kHz中心のなめらかなスロープのシェルフ）を制御できます。例えば、特定のゾーンに入った時に音をフェードアウトしたり、ステージ前方から離れた時に高周波ロールオフを適用したり、高台に立つ俳優の高さを自動調整できます。\n減衰、高さ、HFシェルフの3つのレイヤーがあります。オン/オフの切り替えと非表示が可能です。\n各レイヤーには白と黒のマッピングコントロールがあり、エフェクトの範囲を調整します。カーブ設定で遷移を調整します。\n各レイヤーには編集可能な形状（矩形、楕円、ポリゴン）を配置でき、単色グレー、線形グラデーション、放射状グラデーションが使えます。\nポリゴン作成時は各角をクリックし、ダブルクリックで閉じます。\n既存の点をダブルクリックで削除、辺をダブルクリックで新しい点を追加します。\n形状やレイヤーは他のレイヤーにコピーできます。\n設定は入力ファイルに保存されます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Gradient Maps
  - JA: Gradient Maps
  - [ ] OK    Fix: 

## `help.inputAdvanced`

- **`body`**
  - EN: - Sidelines and Fringe enable muting when an input comes close to the limits of a rectangular stage (except downstage).\n- Tracking can be enabled and the ID of the tracker can be selected. The amount of smoothing on the position can also be adjusted.\n- Maximum Speed can be engaged and the speed limit adjusted. The system will apply a gradual acceleration and deceleration when the movement starts and finishes. When Path is enabled, the system will track the path followed by the input and will not go in a straight line to the final position. This is especially handy if movements have to be operated manually.\n- Height Factor lets you work in 2D, when set to 0%, or full 3D, when set at 100%, and anything in between. It's the ratio of the height in the level and delay calculations. If you wish to use floor reflections, set it to 100% and use the parallax correction of the output parameters.
  - JA: - サイドラインとフリンジは、入力が長方形ステージの境界に近づいたとき（観客側を除く）にミュートを可能にします。\n- トラッキングを有効化し、トラッカーIDを選択できます。位置の平滑化も調整できます。\n- 最大速度を有効化し、速度制限を調整できます。システムは動きの開始と終了で段階的な加速と減速を適用します。パスモードが有効な場合、システムは入力の通った経路をたどり、最終位置への直線移動を行いません。これは動きを手動で操作する場合に特に便利です。\n- 高さ係数は、0%設定時の2D、100%設定時の完全な3D、その間のすべての値で動作することを可能にします。これはレベルとディレイの計算における高さの比率です。Floor Reflectionsを使用したい場合は、100%に設定し、出力パラメーターのパララックス補正を使用してください。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Controls
  - JA: アドバンスト制御
  - [ ] OK    Fix: 

## `help.inputBasic`

- **`body`**
  - EN: Inputs have a wide variety of settings to account for different situations necessitating realistic sound reinforcement or creative tools for sound design.\n- Input level can be adjusted.\n- Inputs can be delayed or they can try to take into account specific latency (digital processing of wireless transmission or digital effects) and compensate for it to better align the amplification and the acoustic sound.\n- Minimal Latency can be toggled instead of Acoustic Precedence. On the other hand this tries to let the sound out through the system as soon as possible. The system scans this input's feeds to the outputs for lowest delay and subtracts it from all delays and bypasses additional Haas effect. Here the idea would be to beat the acoustic sound on stage to try and place a sound in a slightly different position by altering the location first perceived.\n- The location (position and offset) for any input can be given in Cartesian, Cylindrical or Spherical coordinates independently from the stage shape or other channels.\n- The position can be constrained to the dimensions of the stage in Cartesian coordinates or to a specific distance range in polar coordinates.\n- Flip will take symmetrical position for the given coordinate around the origin point.\n- The joystick and vertical slider allow relative control of the position.\n- Inputs can be assigned to a cluster to group them for coordinated movements.
  - JA: インプットには、リアリスティックな音響補強やサウンドデザインのための創造的なツールなど、さまざまな状況に対応するための多くの設定があります。\n- インプットレベルを調整できます。\n- インプットを遅延させたり、特定のレイテンシー（ワイヤレス伝送やデジタルエフェクトのデジタル処理）を考慮して補償し、増幅と音響音をより適切に整合させることができます。\n- 音響先行の代わりにMinimal Latencyを有効にできます。これはシステムを通じてできるだけ早く音を出そうとします。システムはこのインプットの出力への送りを最小遅延でスキャンし、すべての遅延から差し引きます。\n- 位置（位置とオフセット）は、ステージの形状や他のチャンネルに関係なく、直交座標、円筒座標、球面座標で指定できます。\n- 位置は直交座標ではステージの寸法に、極座標では特定の距離範囲に制限できます。\n- フリップは原点を中心に対称位置を取ります。\n- ジョイスティックと垂直スライダーで位置の相対制御ができます。\n- インプットをクラスターに割り当てて、協調した動きのためにグループ化できます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Inputs Basic Parameters
  - JA: インプット基本パラメータ
  - [ ] OK    Fix: 

## `help.inputEffectSends`

- **`body`**
  - EN: This input's sends into the effect channels, one strip per effect: the same cells as the Effects Matrix of the Effects tab, seen from the input.\nThe fader sets the send level (-92 to 0 dB), a click on the value below it lets you type it, and the button switches the send on or off without touching the level, so a send can be muted and brought back at the level it had. The two buttons above switch every send of this input at once.\nAn effect this input feeds is an entry point of its bunch. What the effect does next - its chain, its position on stage and its sends into other effects - is set on the Effects tab.
  - JA: この入力からエフェクトチャンネルへのセンドを、エフェクトごとに1本のストリップで表示します。 Effects タブの Effects Matrixと同じセルを、入力側から見たものです。\nフェーダーはセンドレベル（-92～0 dB）を設定し、その下の値はクリックして入力できます。ボタンはレベルに触れずにセンドをオン／オフします。センドをミュートし、元のレベルのまま戻せます。上の2つのボタンはこの入力の全センドを一度に切り替えます。\nこの入力が送るエフェクトは、そのグループの入口です。エフェクトがその先で行うこと（チェーン、ステージ上の位置、他のエフェクトへのセンド）は Effects タブで設定します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effect Sends
  - JA: エフェクトセンド
  - [ ] OK    Fix: 

## `help.inputHF`

- **`body`**
  - EN: When talking away, the timbre of a voice will sound less bright. Reproducing this was the initial goal here even though we usually want to have support for voices when not addressing the audience or in bi-frontal configurations. This can be put to good use for creative effects such as having a brighter reverb on a dampened direct sound.\nThe orientation of the input in azimuth and in pitch can be set as well as the angle where the high frequencies will not be filtered.\nThe HF Shelf will set the maximum attenuation in the back of the input. There is a smooth fade (like a cosine curve) from full brightness in front to damped at the rear.
  - JA: 話者が向きを変えると、声の音色は明るさが減ります。これを再現することが本来の目的でしたが、観客に向かって話していない場合やバイフロンタル構成でもサポートが必要です。減衰した直接音に対してより明るいリバーブを持たせるなど、クリエイティブな効果にも活用できます。\nインプットの方位角と仰角の向きを設定でき、高周波がフィルタリングされない角度も設定できます。\nHFシェルフはインプットの背面での最大減衰を設定します。前面の完全な明るさから背面の減衰まで、滑らかなフェード（コサインカーブのような）があります。
  - [ ] OK    Fix: 

- **`title`**
  - EN: High Frequency Directivity
  - JA: 高周波指向性
  - [ ] OK    Fix: 

## `help.inputLevel`

- **`body`**
  - EN: There are two level attenuation models. One where the level decreases with the distance by a given ratio in dB/m. Otherwise the level is halved each time the distance doubles. This might be more realistic, but it may be too loud close to the source or not give enough focus. The former may be less physically accurate, it offers usually better control to have a more even and stable mix.
  - JA: レベル減衰モデルは2つあります。距離に応じてdB/mの比率でレベルが減少するもの。もう一つは距離が2倍になるごとにレベルが半分になるものです。後者はよりリアルかもしれませんが、音源の近くで音が大きすぎたり、十分なフォーカスが得られない場合があります。前者は物理的に正確ではないかもしれませんが、通常はより均一で安定したミックスのためのより良いコントロールを提供します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Level Adjustments
  - JA: レベル調整
  - [ ] OK    Fix: 

## `help.inputMutes`

- **`body`**
  - EN: You can set for each output array a specific attenuation for the selected input.\nYou can mute each send to any output individually. There are macros to speed up the process.
  - JA: アレイ減衰と出力ミュート\n\n各出力アレイに対して、選択したインプットの特定の減衰を設定できます。\n各送りを任意の出力に対して個別にミュートできます。プロセスを高速化するためのマクロがあります。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Array Attenuation and Output Mutes
  - JA: Array Attenuation and Output Mutes
  - [ ] OK    Fix: 

## `help.lfo`

- **`body`**
  - EN: Input position can be automated. The LFO can control X, Y and Z position coordinates individually as well as the rotation of HF directivity (gyrophone).\nAdjust the global period and phase for the LFO.\nFor X, Y and Z coordinates select a shape, amplitude, rate and phase as desired. A circle in the XY plane would have sine for shape for X and for Y and an offset of ±90° between the two. A square would be the same but with keystone shapes.\nInput position can be moved while the LFO is running.
  - JA: 入力位置を自動化できます。LFOはX、Y、Z座標を個別に制御でき、HF指向性の回転（ジャイロフォン）も制御できます。\nLFOのグローバルな周期と位相を調整します。\nX、Y、Zそれぞれに形状、振幅、レート、位相を選択します。XY平面の円にはX、Yにサイン波形を使い±90°のオフセットを設定します。正方形は同じですがキーストーン形状を使います。\nLFO動作中も入力位置を移動できます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Input LFO
  - JA: 入力LFO
  - [ ] OK    Fix: 

## `help.liveSource`

- **`body`**
  - EN: A loud source on stage may not need much reinforcement through the nearby speakers. Imagine an opera singer near the edge of the stage. Normally the level distribution would make the level louder near the input position. But if it is already loud enough we should be able to not over-amplify it. This function manages this.\nThe radius and shape describe how to attenuate the level for a specific source for speakers within the radius of influence of this input. There are various shapes: a V shaped linear effect; a U shape for fast decrease within the radius; a tight V effect or a mix of the previous (sine).\nThe attenuation can be constant or level dependent like a local compression reacting to transients and to average RMS level.
  - JA: ライブソーステイマー\n\nステージ上の大音量ソースは近くのスピーカーからの増幅が不要な場合があります。ステージ端のオペラ歌手を想像してください。通常、レベル配分は入力位置付近のレベルを上げます。しかし既に十分な音量であれば、過剰増幅すべきではありません。この機能がそれを管理します。\n半径と形状は、この入力の影響半径内のスピーカーに対するレベル減衰方法を記述します。様々な形状があります：V字型の線形効果、U字型の急速減衰、狭いV字型、またはそれらの混合（サイン）。\n減衰は一定にするか、トランジェントと平均RMSレベルに反応するローカルコンプレッションのようにレベル依存にできます。
  - [ ] OK    Fix: 

- **`legendAttenuation`**
  - EN: attenuation
  - JA: 減衰
  - [ ] OK    Fix: 

- **`legendLinear`**
  - EN: linear
  - JA: リニア
  - [ ] OK    Fix: 

- **`legendLog`**
  - EN: log
  - JA: 対数
  - [ ] OK    Fix: 

- **`legendMaxAttenuation`**
  - EN: maximum attenuation
  - JA: 最大減衰
  - [ ] OK    Fix: 

- **`legendNoAttenuation`**
  - EN: no attenuation
  - JA: 減衰なし
  - [ ] OK    Fix: 

- **`legendPosition`**
  - EN: position of the source
  - JA: 音源の位置
  - [ ] OK    Fix: 

- **`legendRadius`**
  - EN: radius
  - JA: 半径
  - [ ] OK    Fix: 

- **`legendSine`**
  - EN: sine
  - JA: 正弦
  - [ ] OK    Fix: 

- **`legendSquare`**
  - EN: square x²
  - JA: 二乗 x²
  - [ ] OK    Fix: 

- **`title`**
  - EN: Live Source Tamer
  - JA: Live Source Tamer
  - [ ] OK    Fix: 

## `help.map`

- **`body`**
  - EN: - A left click on an input or a cluster will allow to move it by dragging it. A single finger touch will do the same.\n- A left click with the shift key pressed will add or remove inputs to the selection. A double tap and drag will act the same way.\n- A left click drag will draw a selection rectangle to select multiple inputs and clusters at the same time.\n- A left double-click or tap will reset the position offset of the input.\n- A long left click or press (0.7 to 1.2 s) with no movement will switch to the input tab with the focus on the selected input on release. Moving away cancels it even if you come back, and it is ignored for 3 s after moving or editing a marker.\n- A left click away from any input will clear the selection.\n- A right click and drag will pan the view of the map. A two finger drag with no selected input or cluster will do the same if your operating system supports multitouch.\n- The mouse wheel will zoom in and out. A two finger pinch with no selected input or cluster will also zoom in and out.\n- With stereo inputs selected the mouse wheel turns their image axis instead of zooming: 5° per notch, 1° with Shift held. Hold Ctrl/Cmd to zoom as usual.\n- A middle click will reset the view to fit the stage on the map display. There is also a dedicated set of buttons to reset the view to fit all inputs and to fit the stage respectively.\n- Selected inputs and clusters can also be moved with the arrow keys for X and Y and with the PageUp and PageDown keys for height. Hardware controllers can be used too.\n- When an input is touched, a second finger nearby can rotate the input directivity and adjust the height by pinching if your operating system allows multitouch interaction.\n- When a cluster is touched, a second finger nearby can rotate the cluster and scale it by pinching.\n- When a stereo input is touched, holding Shift makes the second finger act on the stereo image instead: rotating changes the image axis and pinching changes the width.\n- The button under the levels toggle suspends every second-finger edit on inputs and clusters. Pan, zoom and reverb pair mirroring keep working. It is not saved.\n- With a Space Mouse, holding Shift while a stereo input is selected makes the twist change the image axis and the pull/push change the width, both the same way round as the second finger: pull up to spread, push down to narrow. Shift with XY still moves the input.\n- Pressing L with stereo inputs selected locks or unlocks their image orientation. Locked, the pair spreads house left/right turned by the Axis value alone and no longer follows the source around the origin.\n- Inputs, output arrays and the reverb nodes can be hidden on the map.\n- Inputs can also be locked to prevent selecting and moving them on the map. They will still be moved by clusters, network commands, tracking and hardware controllers.\n- All reverb nodes can be moved on the map if this is enabled on the reverb tab. Holding the Ctrl/Cmd key will move each pair of reverb nodes in symmetry.\n- Inputs with offsets, LFO or with speed regulation will have a temporary position marker. But the point of interaction will remain the normal marker.\n- The Live Source Tamer radius will be displayed around input when activated.\n- There is a toggle to display the audio level for the inputs and outputs on the map tab, that's active when the audio processing is running.\n- The Edit Shapes button opens the drawing tools: lines, polygons, rectangles, ellipses and freehand outlines, each with a colour, width, dashes and a label. They are visual aids only, saved with the system configuration and shown on the remote tablet. Shapes copy to and from the gradient maps in place; an open line is closed with a straight edge there.
  - JA: - 入力やクラスターを左クリックしてドラッグで移動できます。\n- Shiftキー+左クリックで選択に追加/削除できます。\n- 左クリックドラッグで選択矩形を描きます。\n- ダブルクリックで位置オフセットをリセットします。\n- 動かさずに長押し（0.7〜1.2秒）して離すと、選択した入力にフォーカスした状態で入力タブに切り替わります。途中で動かすと元の位置に戻しても取り消され、マーカーを移動・編集した後の3秒間は無視されます。\n- 入力以外をクリックで選択をクリアします。\n- 右クリックドラッグでマップをパンします。2本指ドラッグも同様です。\n- マウスホイールでズーム。2本指ピンチも同様です。\n- ステレオ入力を選択しているときは、マウスホイールはズームではなくイメージ軸を回します（1ノッチ5°、Shiftを押しながらで1°）。Ctrl/Cmdを押しながらであれば通常どおりズームします。\n- 中クリックでビューをリセットします。\n- 矢印キーでX/Y移動、PageUp/Downで高さ調整。\n- 2本目の指で指向性の回転と高さ調整ができます。\n- クラスターでは2本目の指で回転とスケーリングができます。\n- ステレオ入力に触れているとき、Shiftを押しながら2本目の指を使うとステレオイメージを操作します。回転でイメージ軸、ピンチで幅が変わります。\n- オーディオレベル表示のトグルの下にあるボタンで、入力とクラスターに対する2本目の指による操作をすべて一時停止します。パン、ズーム、リバーブノードのペアの対称移動は引き続き使えます。この設定は保存されません。\n- Space Mouseでは、ステレオ入力を選択してShiftを押しながらツイストするとイメージ軸、引く/押すで幅が変わります（2本目の指と同じ向きで、引き上げると広がり、押し下げると狭まります）。ShiftとXYでは入力の移動は従来どおりです。\n- ステレオ入力を選択してLを押すと、イメージの向きをロック/解除します。ロック中はペアが客席左右方向に開き、軸の値の分だけ回転し、原点まわりのソースの動きには追従しません。\n- 入力、出力配列、リバーブノードを非表示にできます。\n- 入力をロックして選択・移動を防止できます。\n- リバーブノードを移動可能。Ctrl/Cmdでペアを対称移動します。\n- Live Source Tamerの半径が表示されます。\n- オーディオレベルをマップに表示できます。\n- Edit Shapes ボタンで描画ツールが開きます。線、多角形、矩形、楕円、フリーハンドの輪郭を描け、それぞれ色、太さ、破線、ラベルを設定できます。視覚的な目安専用で、システム設定と一緒に保存され、リモートタブレットにも表示されます。シェイプはグラデーションマップとの間で同じ位置のままコピーでき、開いた線はそこで直線で閉じられます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Map
  - JA: マップ
  - [ ] OK    Fix: 

## `help.mcp`

- **`body`**
  - EN: The MCP server lets an AI assistant (Claude Desktop, Claude Code, ChatGPT with custom connectors) read and write the parameters of this WFS-DIY session over a local network connection.\n\nWhat the AI can do:\n• Read live state: channel counts, names, positions, attenuations, EQs, snapshots, clusters, the full parameter surface.\n• Move sources, rename channels, set cluster assignments, adjust the array layout, place outputs and reverbs.\n• Run guided workflows (system tuning walkthroughs, troubleshooting localization, snapshot management) via prepared prompt templates.\n\nOperator controls on this row:\n• AI: ON / OFF — master switch. When OFF every AI tool call is refused; when ON the AI works under the rules below.\n• AI critical actions: blocked / ALLOWED — the destructive actions (deleting snapshots, resetting DSP, changing channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.\n• Open AI History — scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.\n• The MCP URL button copies the server URL to the clipboard for AI clients that take a URL directly.\n\nOperator awareness:\n• Every AI action is recorded with origin tags. The AI History window shows the full timeline; per-row × reverses an action with its dependents.\n• If you manually adjust a parameter the AI just moved, the AI is notified and will not blindly retry. You always have the last word.\n• The Cmd/Ctrl+Alt+Z and Cmd/Ctrl+Alt+Y shortcuts undo and redo the last AI change without affecting your manual edits (which use plain Ctrl+Z as usual).\n\nTo add this server to Claude Desktop:\n  1. Open Settings → Developer → Edit Config.\n  2. Paste the JSON snippet below into claude_desktop_config.json (merge into the existing mcpServers block if you already have one).\n  3. Restart Claude Desktop. The server appears as 'wfs-diy' in the tools menu.\n\nTo add to Claude Code, run:\n  claude mcp add wfs-diy <url> -t http\n\nThe URL changes if you switch network interface or if the server falls back to a different port. The URL button on this row always reflects the live URL.
  - JA: AI / MCPサーバー\n\nMCP Serverは、AIアシスタント（Claude Desktop、Claude Code、カスタムコネクタ付きのChatGPT）が、ローカルネットワーク接続を介してこのWFS-DIYセッションのパラメーターを読み書きできるようにします。\n\nAIができること:\n• ライブ状態の読み取り: チャンネル数、名前、位置、減衰、EQ、スナップショット、クラスター、すべてのパラメーター。\n• ソースの移動、チャンネル名の変更、クラスター割り当ての設定、アレイレイアウトの調整、出力およびリバーブの配置。\n• 用意されたプロンプトテンプレートを介してガイド付きワークフロー（システムチューニングウォークスルー、定位のトラブルシューティング、スナップショット管理）を実行。\n\nこの行のオペレーター制御:\n• AI: ON / OFF — メインスイッチ。OFFの場合、すべてのAIツール呼び出しが拒否されます。ONの場合、AIは以下のルールに従って動作します。\n• クリティカルAIアクション: ブロック / 許可 — 破壊的なアクション（スナップショットの削除、DSPのリセット、チャンネル数の変更）はデフォルトでブロックされます。クリックして5分間許可。赤い塗りつぶしはウィンドウの期限切れとともに減り、その後自動的に再度ブロックされます。\n• AI履歴を開く — 最近のすべてのAI変更のスクロール可能なタイムライン。\n• MCP URLボタンは、URLを直接受け取るAIクライアント用にサーバーURLをクリップボードにコピーします。\n\nオペレーターの注意:\n• 各AIアクションは起源タグ付きで記録されます。AI履歴ウィンドウは完全なタイムラインを表示。行ごとの×は、依存関係を含めてアクションを取り消します。\n• AIが先ほど移動したパラメーターを手動で調整すると、AIは通知され、盲目的に再試行しません。常にあなたが最後の判断を下します。\n• Cmd/Ctrl+Alt+ZおよびCmd/Ctrl+Alt+Yショートカットは、手動編集（通常のCtrl+Z）に影響を与えずに最後のAI変更を取り消す/やり直します。\n\nこのサーバーをClaude Desktopに追加するには:\n  1. 設定 → 開発者 → 設定を編集を開きます。\n  2. 下のJSONスニペットをclaude_desktop_config.jsonに貼り付けます（既にmcpServersブロックがある場合はマージ）。\n  3. Claude Desktopを再起動。サーバーはツールメニューに'wfs-diy'として表示されます。\n\nClaude Codeに追加するには、実行:\n  claude mcp add wfs-diy <url> -t http\n\nURLは、Network Interfaceを切り替えたり、サーバーが別のポートにフォールバックすると変更されます。この行のURLボタンは常にライブのURLを反映します。
  - [ ] OK    Fix: 

- **`copyButton`**
  - EN: Copy Config
  - JA: 設定をコピー
  - [ ] OK    Fix: 

- **`copyConfirm`**
  - EN: MCP config JSON copied to clipboard
  - JA: MCP設定JSONをクリップボードにコピーしました
  - [ ] OK    Fix: 

- **`title`**
  - EN: AI / MCP Server
  - JA: AI / MCP Server
  - [ ] OK    Fix: 

## `help.network`

- **`body`**
  - EN: The system can communicate through several network protocols, (UDP or TCP) using OSC. OSC query can be enabled to allow the clients to discover the possible OSC paths and subscribe to some parameter updates.\nThe IP of the local machine corresponding to the selected network interface is shown. The incoming TCP and UDP ports as well as the OSC Query port.\nThere are a few specialised OSC clients such as:\n- Remote for the Android application for multitouch operation and for remote control.\n- QLab that can send data and that can also be programmed directly from the application.\n- ADM-OSC for control from consoles and DAW (see specific help).\nThe data can be filtered to only allow the data from the recorded IP addresses or to allow any client sending on the correct ports.\nThere is a Log window to see what data comes in or out, filter by the type of protocol, client and so on.\nThere is also a locator function to find a lost remote Android tablet. It will flash and sound the alarm on the missing device.
  - JA: システムはOSCを使用して複数のネットワークプロトコル（UDPまたはTCP）で通信できます。OSC Queryを有効にすると、クライアントが利用可能なOSCパスを発見しパラメータ更新を購読できます。\n選択したネットワークインターフェースに対応するローカルマシンのIPが表示されます。受信TCP・UDPポートおよびOSC Queryポート。\n専用OSCクライアント：\n- Remote：マルチタッチ操作とリモートコントロール用のAndroidアプリケーション。\n- QLab：データ送信とアプリケーションからの直接プログラミング。\n- ADM-OSC：コンソールやDAWからの制御（専用ヘルプ参照）。\nデータフィルタリング、ログウィンドウ、紛失したAndroidタブレットの位置特定機能があります。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Network
  - JA: ネットワーク
  - [ ] OK    Fix: 

## `help.outputAdvanced`

- **`body`**
  - EN: There are a few parameters to help you adjust to the acoustic sound.\nMost of these parameters are set for whole arrays unless the propagation mode is switched to off for this output in the array. Relative change can also be selected after a specific setting.\n- Orientation and On/Off Angles define what inputs each speaker will amplify. By default the speakers are pointing to the audience, away from the stage. Inputs in the green sector will be amplified, but not the ones in front of the speaker, in the red sector. There is a fade between both sectors. For sub-bass speakers which usually come in limited numbers and locations, opening all the way to the maximum will allow you to have all inputs possibly picked up by the subwoofers.\n- HF Damping simulates the loss of high frequency with distance. Speakers close to the listeners can have more than speakers away from the stage and the listeners.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied. Again for Sub-bass in case you only have two and don't want to lose too much level or have hot-spots it may be wise to lower this setting to 50%.\n- Minimal Latency allows or excludes this speaker from Minimal Latency processing. When allowed, the output is scanned for the smallest calculated delay and, once the setting is engaged on an input, the delay for that input through this speaker is reduced.\n- Live Source Attenuation allows or excludes this speaker from the level reduction of nearby inputs that have this setting enabled. This may not be necessary for speakers away from the audience or for sub-bass.\n- Floor Reflections allows or excludes this speaker from the reflections applied to the signal, such as sub-bass and flown arrays...
  - JA: 音響サウンドに合わせて調整するためのいくつかのパラメータがあります。\nこれらのパラメータのほとんどは、アレイ全体に設定されます（伝搬モードがこの出力でオフの場合を除く）。特定の設定後に相対変更も選択できます。\n- 方向とOn/Off角度は、各スピーカーがどのインプットを増幅するかを定義します。デフォルトではスピーカーは観客に向かい、ステージから離れています。緑のセクターのインプットは増幅されますが、スピーカーの前方の赤いセクターのインプットは増幅されません。サブバスの場合、最大まで開くことですべてのインプットをカバーできます。\n- HFダンピングは距離による高周波の損失をシミュレートします。\n- Distance attenuationのパーセンテージは、計算された減衰のどれだけが適用されるかを定義します。サブバスの場合、50%に下げるのが賢明かもしれません。\n- Minimal Latencyは最小計算遅延のスキャンを有効にします。\n- Live Source減衰は近くのインプットのレベル低減を有効にします。\n- Floor Reflectionsは、サブバスやフライングアレイなど、この出力に反射が適用されるかどうかを切り替えます...
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Parameters
  - JA: アドバンストパラメータ
  - [ ] OK    Fix: 

## `help.outputs`

- **`body`**
  - EN: The design of the WFS system has to do with the right choice of equipment and their position. Here is a guide to help you with the design and the tuning of your arrays.\nAn array is a line (straight or curved) of speakers. This is one of the most important concepts in WFS adapted to sound reinforcement and for creative sound design.\nA rule of thumb would be that each listener should hear three speakers of an array to have enough psycho-acoustic cues to feel the direction each sound is coming from. There will be a sweet spot to find between the distance between the speakers and the listeners, their spacing and coverage angle. This is especially true for short range arrays, a.k.a front fills. Speakers with a 120° coverage angle can be spaced by the same distance between the array and the first row of listeners. The number of speakers also depends on the sound pressure level. When placed as a flown array, trapezoidal/asymmetric horns with wide coverage angle (120°) below axis and narrow coverage (60°) on axis will give good coverage for seat rows a bit too far from the ground array and will have enough throw to reach 20m or 30m away while avoiding the walls of the venue where they would create reflections that give away the position of the speakers to the ears of the listeners. Most of the time for larger venues coaxial (elliptical or conical horns) have not enough reach and require one or more delay lines. They are more suited for smaller venues with few rows of seats.\nThe positioning of the speakers in the system can be done through the 'Wizard of OutZ' and the editable presets it has.
  - JA: WFSシステムの設計は、適切な機器の選択とその配置に関わります。アレイの設計とチューニングのガイドです。\nアレイはスピーカーの列（直線または曲線）です。これはWFSにおける最も重要な概念の一つです。\n経験則として、各リスナーは方向を感じるための十分な心理音響的手がかりを得るために、アレイの3つのスピーカーを聞くべきです。スピーカーとリスナーの距離、間隔、カバレージ角度の間にスイートスポットがあります。120°のカバレージ角を持つスピーカーは、アレイと最前列の間の距離と同じ間隔で配置できます。スピーカーの数は音圧レベルにも依存します。フライングアレイとして配置する場合、軸下に広い(120°)、軸上に狭い(60°)カバレージを持つ台形/非対称ホーンが良いカバレージと20-30mの到達距離を提供し、壁での反射を避けます。同軸スピーカーは大規模会場では通常十分な到達距離がなく、ディレイラインが必要です。\n配置は'Wizard of OutZ'とその編集可能なプリセットを通じて行えます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: WFS Array Design
  - JA: WFSアレイ設計
  - [ ] OK    Fix: 

## `help.overview`

- **`body`**
  - EN: This WFS spatial sound processor aims to be a tool for natural sound reinforcement and also a creative tool opening new avenues for writing sound in space.\nSome parameters are straightforward: place sound (Map, Tracking, Speed Limiting, Gradient Maps...), work its shape (Attenuation Profile) and its acoustic presence (Directivity, Floor Reflections), give it a one-off motion (AutomOtion) or a repetitive movement (L.F.O). In some cases amplification should be limited around loud sources on stage (Live Source Tamer). All of these functionalities can be stored and recalled internally or with the help of QLab. On the other side the system allows real-time interaction to trigger and move samples, move large clusters of inputs manually or thanks to easily recallable LFO presets.
  - JA: このWFS空間音響プロセッサーは、自然な音響補強のためのツールであると同時に、空間に音を書く新しい可能性を開く創造的なツールです。\nいくつかのパラメータは直感的です：音を配置する（マップ、トラッキング、速度制限、グラジエントマップ...）、形を加工する（減衰プロファイル）、音響的存在感を調整する（指向性、Floor Reflections）、単発の動き（AutomOtion）や繰り返しの動き（L.F.O）を与える。場合によってはステージ上の大音量の音源周辺の増幅を制限する必要があります（Live Source Tamer）。これらの機能はすべて内部で、またはQLAbの助けを借りて保存・呼び出しが可能です。さらにシステムはリアルタイムインタラクションによるサンプルのトリガーと移動、大きなインプットクラスターの手動移動やLFOプリセットによる移動を可能にします。
  - [ ] OK    Fix: 

- **`dontShow`**
  - EN: Don't show this again
  - JA: 今後表示しない
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Overview
  - JA: システム概要
  - [ ] OK    Fix: 

## `help.parallax`

- **`body`**
  - EN: Each speaker points more or less clearly at a listener. To calculate the delay for an input for each speaker, let's consider the distance from the input to this listener, we can also calculate the distance the sound from the speaker to this listener. To match the time of arrival of both we need to apply the difference in the aforementioned distances as a delay for this input and this speaker. This gives greater stability when inputs are moved on stage and especially when they move upstage, away from the edge of the stage. This also can enable the synthesis of floor reflections. This setting can be tuned for finer adjustments, rather than simply measured. Use your ears!
  - JA: 各スピーカーは多かれ少なかれリスナーに向いています。各スピーカーのインプットの遅延を計算するために、インプットからリスナーまでの距離を考慮し、スピーカーからリスナーまでの音の距離も計算できます。両方の到達時間を一致させるために、前述の距離の差を遅延として適用する必要があります。これにより、ステージ上でインプットを移動する際、特にステージの端から離れる際に、より大きな安定性が得られます。これは床面反射の合成も可能にします。この設定は単に測定するのではなく、微調整できます。耳を信じてください！
  - [ ] OK    Fix: 

- **`title`**
  - EN: Parallax Correction
  - JA: パララックス補正
  - [ ] OK    Fix: 

## `help.reverb`

- **`body`**
  - EN: Reverb helps blur the actual reflections of the speakers in the acoustic space. Without some reverb the listener might perceive the sound missing some depth because the reflections of the speakers in the acoustic of the room gives away their positions and all sounds might feel as coming from the plane of the speakers.\nPlace the reverb node according to the number of channels and the geometry of the stage and listening area, and the positions of speakers. If necessary the return position can be offset from the feed position.\nOther parameters are very similar to Outputs' and Inputs'.
  - JA: リバーブはスピーカーの実際の反射を曖昧にするのに役立ちます。\nチャンネル数とステージの形状に応じてリバーブノードを配置します。\nその他のパラメータは出力と入力に似ています。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb
  - JA: リバーブ
  - [ ] OK    Fix: 

## `help.reverbAlgo`

- **`body`**
  - EN: There are three built-in reverb types inside this spatial sound processor:\n- SDN (Scattered Delay Network): The sound bounces between every reverb node which act as reflecting surfaces. This reverb algorithm favours an odd number of nodes that should not have too much symmetry. This helps reduce the artifacts of the reverb or any metallic sounding resonance.\n- FDN (Feedback Delay Network): Each reverb node functions as a separate reverb processor with a classical reverb algorithm. Place nodes around the stage and eventually around the audience. Inputs are sent to each node in a similar fashion as with outputs. The return signal from the reverb is then distributed like other inputs to all outputs.\n- IR (Impulse Response): This is a classical convolution reverb. You can load audio samples as impulse responses. Each reverb node can share the same IR or they can have different ones. Place nodes around the stage and eventually around the audience.\nThe node positions can be adjusted directly on the map. The Ctrl/Cmd key will move a reverb node pair in symmetry.
  - JA: この空間音響プロセッサには3つのリバーブタイプが内蔵されています：\n- SDN（散乱遅延ネットワーク）：音が反射面として機能する各リバーブノード間で反射します。このアルゴリズムは対称性の少ない奇数のノードが適しており、金属的な共鳴やアーティファクトを軽減します。\n- FDN（フィードバック遅延ネットワーク）：各ノードが古典的なアルゴリズムを持つ独立したリバーブプロセッサとして機能します。ステージ周辺や観客周辺にノードを配置します。\n- IR（インパルス応答）：古典的な畳み込みリバーブです。オーディオサンプルをインパルス応答として読み込めます。各ノードは同じIRを共有するか、異なるIRを使用できます。\nノードの位置はマップ上で直接調整できます。Ctrl/Cmdキーでリバーブノードのペアを対称的に移動します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Algorithms
  - JA: リバーブアルゴリズム
  - [ ] OK    Fix: 

## `help.reverbFeed`

- **`body`**
  - EN: Pre-processing sending of the input channels to the reverb nodes.\n- Orientation and On/Off Angles define what inputs each reverb node will receive. Inputs in the green sector will be picked-up, but not the ones in front in the red sector. There is a fade between both sectors.\n- HF Damping simulates the loss of high frequency with distance.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied.\n- Minimal Latency toggles whether the output is scanned for the smallest calculated delay and also if the setting once engaged on an input will reduce the delay for that input through this reverb node.\n- Live Source Attenuation toggles the reduction of level of nearby input if they have this setting enabled.
  - JA: リバーブフィード\n\nInput Channelsからリバーブノードへの前処理送信。\n- 方向とOn/Off角度が各ノードが受信する入力を定義します。\n- HF減衰は距離による高周波損失をシミュレートします。\n- Distance attenuation率は適用される減衰を定義します。\n- 最小レイテンシは最小計算遅延の使用を切り替えます。\n- Live Source減衰は近くの入力のレベル低減を切り替えます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Feed
  - JA: Reverb Feed
  - [ ] OK    Fix: 

## `help.reverbPostProc`

- **`body`**
  - EN: Includes a 4-band EQ and an Expander that looks at the signal entering the reverb processor to reduce long reverb tails when the inputs are quiet.
  - JA: 4バンドEQとエキスパンダーを含み、入力が静かな時にリバーブプロセッサに入る信号を監視して長いリバーブテールを軽減します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Post-Processing
  - JA: リバーブ後処理
  - [ ] OK    Fix: 

## `help.reverbPreProc`

- **`body`**
  - EN: Includes a 4-band EQ and a Compressor to remove transients which might excite the reverb processor a bit too much.
  - JA: 4バンドEQとコンプレッサーを含み、リバーブプロセッサを過度に励起する可能性のあるトランジェントを除去します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Pre-Processing
  - JA: リバーブ前処理
  - [ ] OK    Fix: 

## `help.reverbReturn`

- **`body`**
  - EN: Post-processing sending to the speakers.\n- Distance Attenuation defines the level drop per meter to the speakers.\n- Common Attenuation will look for the lowest attenuation and keep only a percentage of this level drop and apply this across all other outputs.\n- Mutes and Mute Macros allow to prevent a reverb channel from feeding an output. For instance it may not be necessary to send reverb to sub-bass speakers.
  - JA: リバーブリターン\n\nスピーカーへの後処理送信。\n- Distance attenuationはメートルあたりのレベル低下を定義します。\n- 共通減衰は最低減衰のパーセンテージを維持します。\n- ミュートはReverb Channelsが出力に送られるのを防ぎます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Return
  - JA: Reverb Return
  - [ ] OK    Fix: 

## `help.sampler`

- **`body`**
  - EN: The sampler allows to trigger samples and interact with them in real time.\nThe sampler when enabled on a track will replace the live input at all times.\nSeveral samplers can be assigned to different inputs and triggered individually.\nTo use the sampler:\n- Select a Roli Lightpad or a pad on the connected Android Remote app.\n- Add samples to the different tiles in the grid to the left. Adjust their relative starting position and their level and eventually their in and out points. Several samples can be selected using the shift key while clicking.\n- Create sets of samples: selected samples will be added to new sets. Samples can be added or removed after the creation of a set by holding Ctrl/Cmd while clicking on the tiles. Each set can be renamed. Each set can either have a fixed sequence or a random order (round robin, each sample is played once before a new random order is drawn). Each set has an attenuation setting. Each set has a base position applied to the input when selecting the set. It can be moved on the map or using external control. The sample position offset is added to the set position each time a sample is triggered.\n- Press a Roli Lightpad or a pad on the Android app to trigger a sample. The pressure applied to the pad can be mapped to any of the following controls: level, height and high frequency filtering. The sensitivity can be adjusted for each. The movement of the finger on the pad will cause the sound to move. This acts by measuring the deflection from the initial contact point like a joystick. This can be disabled. All sets have their respective settings for the interaction.\nReleasing the pad will stop the triggered sample.\nSampler settings are stored in the input files.\nFor convenience sample tiles and sets can be copied, exported and imported.
  - JA: サンプラーはサンプルをトリガーしてリアルタイムで操作できます。\nトラックで有効にするとサンプラーは常にライブ入力を置き換えます。\n複数のサンプラーを異なる入力に割り当てて個別にトリガーできます。\nサンプラーの使い方：\n- Roli Lightpadまたは接続されたAndroid Remoteアプリのパッドを選択します。\n- グリッドの各タイルにサンプルを追加します。相対的な開始位置、レベル、イン/アウトポイントを調整します。Shiftキーを押しながらクリックで複数選択できます。\n- サンプルセットを作成：選択したサンプルが新しいセットに追加されます。Ctrl/Cmdを押しながらクリックでセット作成後に追加・削除できます。各セットは名前変更可能で、固定順序またはランダム順序を設定できます。各セットには減衰設定と基本位置があります。\n- Lightpadまたはパッドを押してサンプルをトリガーします。パッドの圧力はレベル、高さ、高周波フィルタリングにマッピングできます。指の動きはジョイスティックのように音を移動させます。\nパッドを離すとサンプルが停止します。\nサンプラー設定は入力ファイルに保存されます。\nタイルとセットはコピー、エクスポート、インポートできます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Sampler
  - JA: サンプラー
  - [ ] OK    Fix: 

## `help.sessionData`

- **`body`**
  - EN: When starting a session select the working folder where the system will place the files and eventual audio files. For new projects create a new folder. When reloading a previous session navigate to the corresponding folder.\nEach section has a separate xml file (System configuration, Network, Outputs, Reverbs, Inputs) and backups. Additionally convolution reverb impulse responses and audio samples will be stored in sub-directories.\nEach section can be stored and recalled individually or as a whole.\nEach section can also export and import files from other projects.
  - JA: セッション開始時に、システムがファイルとオーディオファイルを配置する作業フォルダを選択します。新規プロジェクトの場合は新しいフォルダを作成します。以前のセッションを再読み込みする場合は対応するフォルダに移動します。\n各セクションには個別のxmlファイル（システム設定、ネットワーク、出力、リバーブ、入力）とバックアップがあります。畳み込みリバーブのインパルス応答とオーディオサンプルはサブディレクトリに保存されます。\n各セクションは個別または一括で保存・呼び出しできます。\n各セクションは他のプロジェクトからファイルをエクスポート・インポートすることもできます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Session Data
  - JA: セッションデータ
  - [ ] OK    Fix: 

## `help.shortcuts`

- **`body`**
  - EN: *H* opens the help card closest to the pointer.\n*I*, *O* and *R* open the Input, Output and Reverb tabs respectively; for a few seconds afterwards you can type a channel number to select it (confirm with *Enter*).\n*N* opens the Network tab.\n*C* opens the Clusters tab.\n*M* opens the Map tab.\n*L* locks or unlocks the stereo image orientation of the pairs selected on the Map tab.\n*Spacebar* scrolls to the next channel and *Shift+Spacebar* to the previous one in the Input, Output, Reverb and Effects tabs. On the Clusters tab they cycle through the clusters.\n*Ctrl/Cmd* while adjusting a parameter of an output channel that is part of an array adjusts the parameter for the selected channel only, temporarily disabling the propagation to the rest of the array.\n*F1* to *F10* assign inputs to the corresponding cluster in the Input and Map tabs, assign outputs to the corresponding array in the Output tab, and select the corresponding cluster in the Clusters tab. *F11* sets the channel back to Single. On the Effects tab, *F1* to *F8* put the effect in the corresponding link group and *F11* unlinks it; these link groups are separate from the input clusters.\n*Shift* while adjusting a parameter of an input that is part of a cluster adjusts this parameter for the other inputs of the cluster in relative mode: the variation affects all inputs of the cluster, but relative offsets are kept. *Ctrl/Cmd+Shift* changes the parameter in absolute mode: the value becomes identical across all inputs of the cluster.\n*Ctrl/Cmd+Z* undoes the last change; *Ctrl/Cmd+Y* or *Ctrl/Cmd+Shift+Z* redoes it.
  - JA: *H*：ポインターに最も近いヘルプカードを開きます。\n*I*、*O*、*R*：それぞれ Inputs（入力）、Outputs（出力）、Reverb タブを開きます。その後数秒間はチャンネル番号を入力して選択できます（*Enter* で確定）。\n*N*：Network（ネットワーク）タブを開きます。\n*C*：Clusters（クラスター）タブを開きます。\n*M*：Map（マップ）タブを開きます。\n*L*：Mapタブで選択しているペアのステレオイメージの向きをロック/解除します。\n*スペースキー*：Inputs・Outputs・Reverb・Effects タブで次のチャンネルへ、*Shift+スペース*で前のチャンネルへ移動します。Clusters タブではクラスターを順に切り替えます。\n*Ctrl/Cmd*：アレイに属する出力のパラメーターを調整中に押すと、選択中のチャンネルのみが変更され、アレイの他のチャンネルへの伝播が一時的に無効になります。\n*F1*〜*F10*：Inputs・Map タブでは入力を対応するクラスターに割り当て、Outputs タブでは出力を対応するアレイに割り当て、Clusters タブでは対応するクラスターを選択します。*F11* はチャンネルを Single に戻します。Effects タブでは *F1*〜*F8* でエフェクトを対応するリンクグループに割り当て、*F11* でリンクを解除します。これらのリンクグループは入力のクラスターとは別のものです。\n*Shift*：クラスターに属する入力のパラメーターを調整中に押すと、クラスターの他の入力も相対モードで変更されます。変化はクラスターの全入力に適用され、相対的な差は維持されます。*Ctrl/Cmd+Shift* は絶対モードで変更し、クラスターの全入力で値が同一になります。\n*Ctrl/Cmd+Z*：直前の変更を取り消します。*Ctrl/Cmd+Y* または *Ctrl/Cmd+Shift+Z* はやり直します。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Keyboard Shortcuts
  - JA: キーボードショートカット
  - [ ] OK    Fix: 

## `help.snapshotScope`

- **`body`**
  - EN: Snapshots store input and effect parameters, but can have a scope to be recalled during a performance. They can have between all parameters for all inputs and effects and only one parameter for a single channel. They can be updated and renamed for convenience.\nThe Scope tells the system what data to store or recall. It's the opposite of 'safe' parameters.\nThere are several ways to do this in this application:\n- Record only the needed data in local files. The scope filter is applied when storing the data. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data and a filter in local files. The scope filter is applied when recalling the data. This allows to eventually recall all data not taking into account the scope filter. This may come in handy when a complete configuration should be recalled during rehearsal for example. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data in scope in QLab cues. This should not be used to recall all parameters for large configurations since QLab may stall when recalling so much data.\nThe scope can show and automatically pre-select the parameters that have been manually changed (local UI, hardware controllers, remote Android application). Changed parameters are marked with a yellow mark.\nOne snapshot carries the inputs and the effects channels. The Scope window has an Inputs tab and an Effects tab, one grid per family; on the Effects grid each module of the chain is one row, its bands and taps included. The Inputs tab and the Effects tab show the same snapshot row, so a snapshot stored or recalled from either covers both, and one MIDI note or OSC cue recalls both.
  - JA: スナップショットは入力とエフェクトのパラメータを保存しますが、パフォーマンス中に呼び出すスコープを持つことができます。\nスコープはシステムにどのデータを保存または呼び出すかを指示します。\n複数の方法があります：\n- 必要なデータのみをローカルファイルに記録。フィルターは保存時に適用されます。\n- すべてのデータとフィルターをローカルファイルに記録。フィルターは呼び出し時に適用されます。\n- すべてのデータをQLab cueに記録。大規模な設定には推奨されません。\nスコープは手動で変更されたパラメータを表示し自動的に事前選択できます。変更されたパラメータは黄色でマークされます。\n1つのスナップショットに入力とエフェクトチャンネルの両方が含まれます。スコープウィンドウには入力とエフェクトのタブがあり、ファミリーごとに1つのグリッドがあります。エフェクトのグリッドでは、チェーンの各モジュールが1行で、そのバンドとタップも含まれます。入力タブとエフェクトタブは同じスナップショット行を表示するため、どちらから保存または呼び出したスナップショットも両方を対象とし、1つのMIDIノートまたはOSC cueで両方が呼び出されます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Snapshots and Scope
  - JA: スナップショットとスコープ
  - [ ] OK    Fix: 

## `help.tracking`

- **`body`**
  - EN: Tracking allows to follow the position in 2D or 3D of actors and musicians. There are several tracking solutions based on UWB (UltraWide Band) tags, 3D camera, computer vision systems and Infra-Red LED's followed by IR sensitive cameras.\nThis application allows you to receive tracking data from several protocols: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nYou can select which protocol you're using and enter its settings. You may also adjust the mapping (offset, scaling and orientation).\nEach input has a toggle to enable tracking, an ID to select which tracking marker it should follow and a smoothing algorithm to reduce jittery movements.
  - JA: トラッキングは俳優やミュージシャンの2Dまたは3D位置を追跡できます。UWBタグ、3Dカメラ、コンピュータビジョンシステム、赤外線LEDとIR感度カメラなど、さまざまなトラッキングソリューションがあります。\nこのアプリケーションは複数のプロトコルからトラッキングデータを受信できます：OSC、MQTT、PosiStageNet/PSN、RTTrP。\n使用するプロトコルを選択して設定を入力できます。マッピング（オフセット、スケーリング、方向）も調整できます。\n各入力にはトラッキングを有効にするトグル、追跡するマーカーを選択するID、ジッタを軽減するスムージングアルゴリズムがあります。
  - [ ] OK    Fix: 

- **`title`**
  - EN: Tracking
  - JA: トラッキング
  - [ ] OK    Fix: 

## `help.tuning`

- **`body`**
  - EN: System tuning for WFS is different from standard PA tuning. It can proceed as follows:\n- Start with the flown array muted. Set the desired levels for the near-field speakers when listening to them in the first row. Adjust the high frequency shelf attenuation so the near-field speakers are not too bright and draw too much attention.\n- Mute the near-field array and unmute the flown array, find a suitable level towards the back of the house.\n- Unmute both arrays, adjust the delay of the flown array to bring the sound down to the correct height in the lower rows. Adjust the levels, HF shelf/distance ratio and vertical and horizontal parallax for each array to have consistent level wherever your inputs are on stage. This is especially important if your inputs are actors, singers or acoustic music instruments on stage. You may also test adding some Haas effect to delay the whole system if you feel the WFS is too early or adding comb filtering with the acoustic sound.\nYou may follow a different workflow for tuning or go for different cues.
  - JA: WFSのシステムチューニングは標準的なPAチューニングとは異なります。以下のように進めることができます：\n- フライングアレイをミュートして開始します。ニアフィールドスピーカーを最前列で聴きながら、希望のレベルを設定します。ニアフィールドスピーカーが明るすぎないようにHFシェルフの減衰を調整します。\n- ニアフィールドアレイをミュートしてフライングアレイをアンミュートし、客席後方に適切なレベルを見つけます。\n- 両方のアレイをアンミュートし、フライングアレイの遅延を調整して下の列で正しい高さに音を下ろします。各アレイのレベル、HFシェルフ/距離比、垂直・水平パララックスを調整して、ステージ上のどこにインプットがあっても一貫したレベルを実現します。\n異なるワークフローで調整したり、状況に応じて異なる設定を目指すこともできます。
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Tuning
  - JA: システムチューニング
  - [ ] OK    Fix: 

## `inputs.dialogs`

- **`exportConfig`**
  - EN: Export Input Configuration
  - JA: 入力設定をエクスポート
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration
  - JA: 入力設定をインポート
  - [ ] OK    Fix: 

- **`selectChannel`**
  - EN: Select Channel
  - JA: チャンネルを選択
  - [ ] OK    Fix: 

- **`selectColour`**
  - EN: Input Colour
  - JA: 入力カラー
  - [ ] OK    Fix: 

- **`snapshotIdentity.fixNumbers`**
  - EN: Fix numbers first
  - JA: 先に番号を修正
  - [ ] OK    Fix: 

- **`snapshotIdentity.intro`**
  - EN: Snapshot '{name}' was stored when these channels were on other hardware inputs:
  - JA: スナップショット「{name}」は、これらのチャンネルが別のハードウェア入力にあったときに保存されました:
  - [ ] OK    Fix: 

- **`snapshotIdentity.noFix`**
  - EN: No one-to-one hardware match was found, so no automatic renumbering is offered. If the rig was re-cabled on purpose, proceed; otherwise cancel and check the channel list.
  - JA: 一対一のハードウェア照合が見つからなかったため、自動の番号修正は提案されません。意図的に配線を変えた場合は続行し、そうでなければキャンセルしてチャンネルリストを確認してください。
  - [ ] OK    Fix: 

- **`snapshotIdentity.proceedNote`**
  - EN: Proceed applies the snapshot by channel number as it is. Cancel leaves everything unchanged.
  - JA: 続行するとスナップショットはチャンネル番号でそのまま適用されます。キャンセルすると何も変わりません。
  - [ ] OK    Fix: 

- **`snapshotIdentity.title`**
  - EN: Snapshot stored under a different patching
  - JA: 異なるパッチで保存されたスナップショット
  - [ ] OK    Fix: 

- **`snapshotNameLabel`**
  - EN: Name:
  - JA: 名前：
  - [ ] OK    Fix: 

- **`snapshotOverwriteWarning`**
  - EN: A snapshot with this name already exists — it will be overwritten.
  - JA: この名前のスナップショットは既に存在します — 上書きされます。
  - [ ] OK    Fix: 

- **`storeSnapshotMessage`**
  - EN: Enter a name for the new snapshot:
  - JA: 新しいスナップショットの名前を入力してください：
  - [ ] OK    Fix: 

- **`storeSnapshotTitle`**
  - EN: Store New Snapshot
  - JA: 新しいスナップショットを保存
  - [ ] OK    Fix: 

- **`trackingConflictCluster`**
  - EN: Input {current} has tracking enabled, but Input {existing} in Cluster {cluster} is already tracked.\n\nOnly one tracked input per cluster is allowed.
  - JA: 入力 {current} はトラッキングが有効ですが、クラスター {cluster} の入力 {existing} は既にトラッキングされています。\n\nクラスターごとに1つのトラッキング入力のみが許可されています。
  - [ ] OK    Fix: 

- **`trackingConflictContinue`**
  - EN: Continue (disable tracking)
  - JA: 続行 (トラッキングを無効化)
  - [ ] OK    Fix: 

- **`trackingConflictSwitch`**
  - EN: Input {existing} in Cluster {cluster} already has tracking enabled.\n\nOnly one tracked input per cluster is allowed.\n\nDo you want to disable tracking on Input {existing} and enable it on Input {to}?
  - JA: クラスター {cluster} の入力 {existing} は既にトラッキングが有効です。\n\nクラスターごとに1つのトラッキング入力のみが許可されています。\n\n入力 {existing} のトラッキングを無効化して入力 {to} で有効化しますか？
  - [ ] OK    Fix: 

- **`trackingConflictTitle`**
  - EN: Tracking Conflict
  - JA: トラッキングの競合
  - [ ] OK    Fix: 

- **`trackingConflictYes`**
  - EN: Yes, switch tracking
  - JA: はい、トラッキングを切り替え
  - [ ] OK    Fix: 

## `inputs.effectSends`

- **`gesture.allOff`**
  - EN: Input Effect Sends All Off
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.allOn`**
  - EN: Input Effect Sends All On
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: One strip per effect: the fader, or a value typed below it, sets this input's send level into the effect, the button switches the send without changing the level.
  - JA: エフェクトごとに1本のストリップ。フェーダー、またはその下に入力した値はこの入力からそのエフェクトへのセンドレベルを設定し、ボタンはレベルを変えずにセンドを切り替えます。
  - [ ] OK    Fix: 

- **`none`**
  - EN: No effect channels. Set an Effects Channels count on System Config.
  - JA: エフェクトチャンネルがありません。 System Config で Effects Channels の数を設定してください。
  - [ ] OK    Fix: 

## `inputs.gradientMap`

- **`help.blackValue`**
  - EN: Parameter value mapped to black (0.00–1.00)
  - JA: 黒にマッピングされるパラメータ値（0.00–1.00）
  - [ ] OK    Fix: 

- **`help.blur`**
  - EN: Edge blur in meters
  - JA: エッジぼかし（メートル単位）
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes, or the whole layer when nothing is selected (Ctrl/Cmd+C). Shapes can be pasted on the Map tab too, at the same position.
  - JA: 選択したシェイプ、または何も選択していないときはレイヤー全体をコピーします（Ctrl/Cmd+C）。シェイプは Map タブにも同じ位置で貼り付けられます。
  - [ ] OK    Fix: 

- **`help.curve`**
  - EN: Gamma curve (-1 to 1, 0 = linear)
  - JA: ガンマカーブ（-1～1、0 = リニア）
  - [ ] OK    Fix: 

- **`help.ellipseTool`**
  - EN: Draw ellipse
  - JA: 楕円を描画
  - [ ] OK    Fix: 

- **`help.fillTool`**
  - EN: Apply uniform fill to shape
  - JA: シェイプに均一塗りつぶしを適用
  - [ ] OK    Fix: 

- **`help.fillValue`**
  - EN: Fill brightness (0 = black, 1 = white)
  - JA: 塗りつぶし明度（0 = 黒、1 = 白）
  - [ ] OK    Fix: 

- **`help.layerEnable`**
  - EN: Enable/disable layer (affects output and OSC)
  - JA: レイヤーの有効/無効（出力とOSCに影響）
  - [ ] OK    Fix: 

- **`help.layerSelect`**
  - EN: Select this layer for editing
  - JA: このレイヤーを編集用に選択
  - [ ] OK    Fix: 

- **`help.layerVisible`**
  - EN: Show/hide layer preview on canvas
  - JA: キャンバス上のレイヤープレビューを表示/非表示
  - [ ] OK    Fix: 

- **`help.linGradTool`**
  - EN: Apply linear gradient to shape
  - JA: シェイプに線形グラデーションを適用
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes or a layer from the clipboard (Ctrl/Cmd+V). Shapes copied on the Map tab land in place; an open line is closed with a straight edge.
  - JA: クリップボードからシェイプまたはレイヤーを貼り付けます（Ctrl/Cmd+V）。 Map タブでコピーしたシェイプは同じ位置に配置され、開いた線は直線で閉じられます。
  - [ ] OK    Fix: 

- **`help.polygonTool`**
  - EN: Draw polygon (double-click to close)
  - JA: ポリゴンを描画（ダブルクリックで閉じる）
  - [ ] OK    Fix: 

- **`help.radGradTool`**
  - EN: Apply radial gradient to shape
  - JA: シェイプに放射グラデーションを適用
  - [ ] OK    Fix: 

- **`help.rectTool`**
  - EN: Draw rectangle
  - JA: 矩形を描画
  - [ ] OK    Fix: 

- **`help.selectTool`**
  - EN: Select and move shapes
  - JA: シェイプの選択と移動
  - [ ] OK    Fix: 

- **`help.shapeBackward`**
  - EN: Move selected shape(s) one step back, under the next shape (Page Down)
  - JA: 選択したシェイプを1つ背面へ移動（Page Down）
  - [ ] OK    Fix: 

- **`help.shapeDelete`**
  - EN: Delete selected shape(s)
  - JA: 選択したシェイプを削除
  - [ ] OK    Fix: 

- **`help.shapeEnable`**
  - EN: Enable/disable shape
  - JA: シェイプの有効/無効
  - [ ] OK    Fix: 

- **`help.shapeForward`**
  - EN: Move selected shape(s) one step forward, over the next shape (Page Up)
  - JA: 選択したシェイプを1つ前面へ移動（Page Up）
  - [ ] OK    Fix: 

- **`help.shapeLock`**
  - EN: Lock shape position
  - JA: シェイプの位置をロック
  - [ ] OK    Fix: 

- **`help.shapeToBack`**
  - EN: Send selected shape(s) to the back: the top shape covers those below (End; Page Down = one step)
  - JA: 選択したシェイプを最背面へ移動（上のシェイプが下を覆います）（End、Page Down で1つ後ろへ）
  - [ ] OK    Fix: 

- **`help.shapeToFront`**
  - EN: Bring selected shape(s) to the front: the top shape covers those below (Home; Page Up = one step)
  - JA: 選択したシェイプを最前面へ移動（上のシェイプが下を覆います）（Home、Page Up で1つ前へ）
  - [ ] OK    Fix: 

- **`help.whiteValue`**
  - EN: Parameter value mapped to white (0.00–1.00)
  - JA: 白にマッピングされるパラメータ値（0.00–1.00）
  - [ ] OK    Fix: 

- **`hints.darkMaxAtten`**
  - EN: Dark = max attenuation | Light = none
  - JA: 暗 = 最大減衰 | 明 = なし
  - [ ] OK    Fix: 

- **`hints.darkMaxHF`**
  - EN: Dark = max HF shelf | Light = none
  - JA: 暗 = 最大HFシェルフ | 明 = なし
  - [ ] OK    Fix: 

- **`hints.darkMaxHeight`**
  - EN: Dark = max height | Light = ground
  - JA: 暗 = 最大高さ | 明 = 地面
  - [ ] OK    Fix: 

- **`hints.polygonClose`**
  - EN: Double-click to close polygon
  - JA: ダブルクリックでポリゴンを閉じる
  - [ ] OK    Fix: 

- **`hints.whiteMaxAtten`**
  - EN: White = max attenuation | Black = none
  - JA: 白 = 最大減衰 | 黒 = なし
  - [ ] OK    Fix: 

- **`hints.whiteMaxHF`**
  - EN: White = max HF shelf | Black = none
  - JA: 白 = 最大HFシェルフ | 黒 = なし
  - [ ] OK    Fix: 

- **`hints.whiteMaxHeight`**
  - EN: White = max height | Black = ground
  - JA: 白 = 最大高さ | 黒 = 地面
  - [ ] OK    Fix: 

- **`messages.linesSkipped`**
  - EN: {count} two-point line(s) skipped: a line encloses no area
  - JA: 2 点の線 {count} 本をスキップしました。線は面を囲みません
  - [ ] OK    Fix: 

- **`warnings.heightRatioZero`**
  - EN: Height Ratio is 0% — increase it for height to take effect
  - JA: 高さ比率が0%です — 高さを有効にするには値を上げてください
  - [ ] OK    Fix: 

## `inputs.help`

- **`admMapping`**
  - EN: Assign this input to an ADM-OSC mapping for position receive/transmit.
  - JA: この入力をADM-OSCマッピングに割り当て、位置の送受信を行います。
  - [ ] OK    Fix: 

- **`arrayAttenDial`**
  - EN: Attenuation for Array {num} (-60 to 0 dB).
  - JA: アレイ{num}の減衰（-60〜0 dB）。
  - [ ] OK    Fix: 

- **`attenuationLawButton`**
  - EN: Attenuation Law Model (Linear Decrease of Volume with Distance Between Object and Speaker or Squared).
  - JA: Attenuation Lawモデル（オブジェクトとスピーカー間の距離による線形音量減少、または二次）。
  - [ ] OK    Fix: 

- **`attenuationSlider`**
  - EN: Input Channel Attenuation.
  - JA: 入力チャンネルの減衰。
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Input Channel Number and Selection.
  - JA: 入力チャンネル番号と選択。
  - [ ] OK    Fix: 

- **`clearSnapshotSelection`**
  - EN: Clear the snapshot selection. With no snapshot selected, Edit Scope sets the scope of the next snapshot to be stored.
  - JA: スナップショットの選択を解除します。選択がないときは Edit Scope で、次に保存するスナップショットのフィルターを設定します。
  - [ ] OK    Fix: 

- **`clusterSelector`**
  - EN: Object is Part of a Cluster.
  - JA: オブジェクトはクラスターの一部です。
  - [ ] OK    Fix: 

- **`colourSwatch`**
  - EN: Input Colour: the colour identifying this input on the map, the channel tiles and the patch matrix. Auto derives it from the channel number.
  - JA: 入力カラー：マップ、チャンネルタイル、パッチマトリクス上でこの入力を識別する色です。「自動」ではチャンネル番号から決まります。
  - [ ] OK    Fix: 

- **`commonAttenDial`**
  - EN: Percentage of the Common Part of the Attenuation for selected Object Relative to All Outputs.
  - JA: 選択したオブジェクトのすべての出力に対する減衰の共通部分のパーセンテージ。
  - [ ] OK    Fix: 

- **`constraintDistanceButton`**
  - EN: Limit Position to Distance Range from Origin (for Cylindrical/Spherical modes).
  - JA: 位置を原点からの距離範囲に制限（円筒/球面モード用）。
  - [ ] OK    Fix: 

- **`constraintXButton`**
  - EN: Limit Position to the Bounds of the Stage in Width.
  - JA: 位置をステージの幅に制限。
  - [ ] OK    Fix: 

- **`constraintYButton`**
  - EN: Limit Position to the Bounds of the Stage in Depth.
  - JA: 位置をステージの奥行きに制限。
  - [ ] OK    Fix: 

- **`constraintZButton`**
  - EN: Limit Position to the Bounds of the Stage in Height.
  - JA: 位置をステージの高さに制限。
  - [ ] OK    Fix: 

- **`coordModeSelector`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - JA: 座標表示モード: 直交 (X/Y/Z)、円筒 (半径/方位角/高さ)、または球面 (半径/方位角/仰角)。
  - [ ] OK    Fix: 

- **`delayLatencySlider`**
  - EN: Input Channel Delay (positive values) or Latency Compensation (negative values).
  - JA: 入力チャンネルのディレイ（正の値）またはレイテンシー補正（負の値）。
  - [ ] OK    Fix: 

- **`deleteSnapshot`**
  - EN: Delete the selected snapshot, with confirmation.
  - JA: 確認付きで選択したスナップショットを削除します。
  - [ ] OK    Fix: 

- **`directivitySlider`**
  - EN: How Wide is the Brightness of The Object.
  - JA: オブジェクトの輝度コーンの幅。
  - [ ] OK    Fix: 

- **`distanceAttenDial`**
  - EN: Attenuation per Meter Between Object and Speaker.
  - JA: オブジェクトとスピーカー間の1メートルあたりの減衰。
  - [ ] OK    Fix: 

- **`distanceMaxEditor`**
  - EN: Maximum Distance from Origin in Meters.
  - JA: 原点からの最大距離（メートル）。
  - [ ] OK    Fix: 

- **`distanceMinEditor`**
  - EN: Minimum Distance from Origin in Meters.
  - JA: 原点からの最小距離（メートル）。
  - [ ] OK    Fix: 

- **`distanceRangeSlider`**
  - EN: Set Minimum and Maximum Distance from Origin.
  - JA: 原点からの最小および最大距離を設定。
  - [ ] OK    Fix: 

- **`distanceRatioDial`**
  - EN: Attenuation Ratio for Squared Model.
  - JA: 二次モデルの減衰比率。
  - [ ] OK    Fix: 

- **`editScope`**
  - EN: Open the Snapshot Scope window for the selected snapshot.
  - JA: 選択したスナップショットのフィルターウィンドウを開きます。
  - [ ] OK    Fix: 

- **`effectSendLevel`**
  - EN: Level of this input's send into the effect (-92 to 0 dB). Drag the fader, or click the value to type it; the wheel nudges it.
  - JA: この入力からエフェクトへのセンドレベル（-92～0 dB）。フェーダーをドラッグ、または値をクリックして入力。ホイールで微調整。
  - [ ] OK    Fix: 

- **`effectSendToggle`**
  - EN: Switch this input's send into the effect on or off. The level is kept.
  - JA: この入力からエフェクトへのセンドのオン／オフ。レベルは保持されます。
  - [ ] OK    Fix: 

- **`effectSendsAllOff`**
  - EN: Switch this input's send into every effect off.
  - JA: この入力から全エフェクトへのセンドをオフにします。
  - [ ] OK    Fix: 

- **`effectSendsAllOn`**
  - EN: Switch this input's send into every effect on.
  - JA: この入力から全エフェクトへのセンドをオンにします。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Input Configuration to file (with file explorer window).
  - JA: 入力設定をファイルにエクスポートします（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`flipXButton`**
  - EN: X will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - JA: Xが原点に対して対称になります。キーボードの微調整は反転します。
  - [ ] OK    Fix: 

- **`flipYButton`**
  - EN: Y will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - JA: Yが原点に対して対称になります。キーボードの微調整は反転します。
  - [ ] OK    Fix: 

- **`flipZButton`**
  - EN: Z will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - JA: Zが原点に対して対称になります。キーボードの微調整は反転します。
  - [ ] OK    Fix: 

- **`frActiveButton`**
  - EN: Enable Simulated Floor Reflections for the Object.
  - JA: オブジェクトのシミュレートされたFloor Reflectionsを有効化。
  - [ ] OK    Fix: 

- **`frAttenuationSlider`**
  - EN: Attenuation of the Simulated Floor Reflections for the Object.
  - JA: オブジェクトのシミュレートされたFloor Reflectionsの減衰。
  - [ ] OK    Fix: 

- **`frDiffusionDial`**
  - EN: Diffusion Effect of the Simulated Floor Reflections for the Object.
  - JA: オブジェクトのシミュレートされたFloor Reflectionsの拡散効果。
  - [ ] OK    Fix: 

- **`frHighShelfActiveButton`**
  - EN: Enable High Shelf Filter for Floor Reflections.
  - JA: Floor ReflectionsのHigh Shelfフィルターを有効化。
  - [ ] OK    Fix: 

- **`frHighShelfFreqSlider`**
  - EN: High Shelf Frequency for Floor Reflections.
  - JA: Floor ReflectionsのHigh Shelf周波数。
  - [ ] OK    Fix: 

- **`frHighShelfGainSlider`**
  - EN: High Shelf Gain for Floor Reflections.
  - JA: Floor ReflectionsのHigh Shelfゲイン。
  - [ ] OK    Fix: 

- **`frHighShelfSlopeSlider`**
  - EN: High Shelf Slope for Floor Reflections.
  - JA: Floor ReflectionsのHigh Shelfスロープ。
  - [ ] OK    Fix: 

- **`frLowCutActiveButton`**
  - EN: Enable Low Cut Filter for Floor Reflections.
  - JA: Floor ReflectionsのLow Cutフィルターを有効化。
  - [ ] OK    Fix: 

- **`frLowCutFreqSlider`**
  - EN: Low Cut Frequency for Floor Reflections.
  - JA: Floor ReflectionsのLow Cut周波数。
  - [ ] OK    Fix: 

- **`heightFactorDial`**
  - EN: Take Elevation of Object into Account Fully, Partially or Not.
  - JA: オブジェクトの標高を完全に、部分的に、またはまったく考慮しません。
  - [ ] OK    Fix: 

- **`hfShelfSlider`**
  - EN: How Much Brightness is lost in the Back of the Object, Out of its Brightness Cone.
  - JA: オブジェクトの背面、輝度コーン外でどれだけ輝度が失われるか。
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration from file (with file explorer window).
  - JA: ファイルから入力設定をインポートします（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`inputDirectivityDial`**
  - EN: Where is the Object pointing to in the Horizontal Plane.
  - JA: 水平面でのオブジェクトの方向。
  - [ ] OK    Fix: 

- **`jitterSlider`**
  - EN: Sphere of Rapid Movements of the Object.
  - JA: オブジェクトの急速な動きの球。
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Object (LFO).
  - JA: オブジェクトの周期的な動き（LFO）を有効または無効にします。
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Base Position of the Object.
  - JA: オブジェクトのベース位置に対する幅方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Base Position of the Object.
  - JA: オブジェクトのベース位置に対する奥行き方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Base Position of the Object.
  - JA: オブジェクトのベース位置に対する高さ方向の動きの大きさ。
  - [ ] OK    Fix: 

- **`lfoGyrophoneSelector`**
  - EN: Rotation of the Brightness Cone of the Object.
  - JA: オブジェクトの輝度コーンの回転。
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Movement of the Object.
  - JA: オブジェクトの動きのベース周期。
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Phase Offset of the Movement of the Object.
  - JA: オブジェクトの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Movement of the Object in Width.
  - JA: 幅方向のオブジェクトの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Movement of the Object in Depth.
  - JA: 奥行き方向のオブジェクトの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Movement of the Object in Height.
  - JA: 高さ方向のオブジェクトの動きの位相オフセット。
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - JA: 幅方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - JA: 奥行き方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - JA: 高さ方向のベース周期に対する速い/遅い動き。
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Object in Width.
  - JA: 幅方向のオブジェクトの動きの挙動。
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Object in Depth.
  - JA: 奥行き方向のオブジェクトの動きの挙動。
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Object in Height.
  - JA: 高さ方向のオブジェクトの動きの挙動。
  - [ ] OK    Fix: 

- **`lsActiveButton`**
  - EN: If You Need to Reduce the Level in Speakers Close to the Object. (eg. Loud Source Present on Stage)
  - JA: オブジェクトに近いスピーカーのレベルを下げる必要がある場合（例：ステージ上の大きな音源）。
  - [ ] OK    Fix: 

- **`lsAttenuationSlider`**
  - EN: Constant Attenuation of Speakers Around the Object.
  - JA: オブジェクトの周りのスピーカーの一定減衰。
  - [ ] OK    Fix: 

- **`lsPeakEnableButton`**
  - EN: Enable or Disable the Fast (Peak) Compressor for the Live Source Tamer.
  - JA: Live Source Tamerの高速（ピーク）コンプレッサーを有効または無効にします。
  - [ ] OK    Fix: 

- **`lsPeakRatioDial`**
  - EN: Ratio to Apply the Fast Compression for Speakers Around the Object.
  - JA: オブジェクトの周りのスピーカーに高速圧縮を適用する比率。
  - [ ] OK    Fix: 

- **`lsPeakThresholdSlider`**
  - EN: Fast Compression Threshold for Speakers Around the Object to Control Transients.
  - JA: オブジェクトの周りのスピーカーのトランジエント制御のための高速圧縮スレッショルド。
  - [ ] OK    Fix: 

- **`lsRadiusSlider`**
  - EN: How Far does the Attenuation Affect The Speakers.
  - JA: 減衰がスピーカーにどこまで影響するか。
  - [ ] OK    Fix: 

- **`lsShapeSelector`**
  - EN: Profile of the Attenuation Around the Object.
  - JA: オブジェクトの周りの減衰のプロファイル。
  - [ ] OK    Fix: 

- **`lsSlowEnableButton`**
  - EN: Enable or Disable the Slow Compressor for the Live Source Tamer.
  - JA: Live Source Tamerの低速コンプレッサーを有効または無効にします。
  - [ ] OK    Fix: 

- **`lsSlowRatioDial`**
  - EN: Ratio to Apply the Slow Compression for Speakers Around the Object.
  - JA: オブジェクトの周りのスピーカーに低速圧縮を適用する比率。
  - [ ] OK    Fix: 

- **`lsSlowThresholdSlider`**
  - EN: Slow Compression Threshold for Speakers Around the Object to Control Sustained Level.
  - JA: オブジェクトの周りのスピーカーの持続レベル制御のための低速圧縮スレッショルド。
  - [ ] OK    Fix: 

- **`mapLockButton`**
  - EN: Prevent Interaction on the Map Tab
  - JA: マップタブでの操作を防止します。
  - [ ] OK    Fix: 

- **`mapVisibilityButton`**
  - EN: Make Visible or Hide The Selected Input on the Map
  - JA: マップ上で選択した入力を表示または非表示にします。
  - [ ] OK    Fix: 

- **`maxSpeedActiveButton`**
  - EN: Enable or Disable Speed Limiting for Object.
  - JA: オブジェクトの速度制限を有効または無効にします。
  - [ ] OK    Fix: 

- **`maxSpeedDial`**
  - EN: Maximum Speed Limit for Object.
  - JA: オブジェクトの最大速度制限。
  - [ ] OK    Fix: 

- **`minimalLatencyButton`**
  - EN: Select between Acoustic Precedence and Minimal Latency for Amplification Precedence.
  - JA: 増幅プレシデンスとしてAcoustic PrecedenceとMinimal Latencyのいずれかを選択。
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Mute Output {num} for this Object.
  - JA: このオブジェクトの出力{num}をミュート。
  - [ ] OK    Fix: 

- **`muteMacrosSelector`**
  - EN: Mute Macros for Fast Muting and Unmuting of Arrays.
  - JA: アレイの素早いミュート/解除のためのMute Macros。
  - [ ] OK    Fix: 

- **`muteReverbSendsButton`**
  - EN: Mute sends from this input to all reverb channels.
  - JA: この入力からすべてのリバーブチャンネルへの送信をミュート。
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Input Channel Name (editable).
  - JA: 表示される入力チャンネル名（編集可能）。
  - [ ] OK    Fix: 

- **`nudgeHint1`**
  - EN:  Nudge with Left and Right Arrow Keys.
  - JA:  左右キーで調整。
  - [ ] OK    Fix: 

- **`nudgeHint2`**
  - EN:  Nudge with Up and Down Arrow Keys.
  - JA:  上下キーで調整。
  - [ ] OK    Fix: 

- **`nudgeHint3`**
  - EN:  Nudge with Page Up and Page Down Keys.
  - JA:  Page Up/Downで調整。
  - [ ] OK    Fix: 

- **`offset1`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - JA: オブジェクトのオフセット{name}（{unit}）。トラッキング有効時に調整。
  - [ ] OK    Fix: 

- **`offset2`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - JA: オブジェクトのオフセット{name}（{unit}）。トラッキング有効時に調整。
  - [ ] OK    Fix: 

- **`offset3`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - JA: オブジェクトのオフセット{name}（{unit}）。トラッキング有効時に調整。
  - [ ] OK    Fix: 

- **`otomoAbsRelButton`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - JA: 相対または絶対の変位座標を選択。
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - JA: AutomOtion目的地の座標表示モード：デカルト（X/Y/Z）、円筒（r/θ/Z）、球面（r/θ/φ）。
  - [ ] OK    Fix: 

- **`otomoCurveDial`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - JA: 進行方向の左（負）または右（正）にパスを曲げます。
  - [ ] OK    Fix: 

- **`otomoDest1`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - JA: 相対または絶対の目的地 {name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDest2`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - JA: 相対または絶対の目的地 {name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDest3`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - JA: 相対または絶対の目的地 {name}（{unit}）。
  - [ ] OK    Fix: 

- **`otomoDurationDial`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - JA: 動きの継続時間（秒、0.1秒〜1時間）。
  - [ ] OK    Fix: 

- **`otomoPauseButton`**
  - EN: Pause and Resume the Movement.
  - JA: 動きを一時停止して再開。
  - [ ] OK    Fix: 

- **`otomoPauseResumeAllButton`**
  - EN: Pause or Resume All Active Movements Globally.
  - JA: すべてのアクティブな動きをグローバルに一時停止または再開。
  - [ ] OK    Fix: 

- **`otomoResetDial`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - JA: 自動トリガーのリセットレベルを設定。
  - [ ] OK    Fix: 

- **`otomoSpeedProfileDial`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - JA: 動きの開始と終了で一定速度または段階的な加速と減速。
  - [ ] OK    Fix: 

- **`otomoStartButton`**
  - EN: Start the Movement Manually.
  - JA: 動きを手動で開始。
  - [ ] OK    Fix: 

- **`otomoStayReturnButton`**
  - EN: At the End of the Movement, should the Source Stay or Return to the Original Position.
  - JA: 動きの終わりに、ソースが留まるか元の位置に戻るか。
  - [ ] OK    Fix: 

- **`otomoStopAllButton`**
  - EN: Stop All Active Movements Globally.
  - JA: すべてのアクティブな動きをグローバルに停止。
  - [ ] OK    Fix: 

- **`otomoStopButton`**
  - EN: Stop the Movement.
  - JA: 動きを停止。
  - [ ] OK    Fix: 

- **`otomoThresholdDial`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - JA: 動きの自動トリガーのスレッショルドを設定。
  - [ ] OK    Fix: 

- **`otomoTriggerButton`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - JA: 変位の手動開始またはオーディオレベルでの自動トリガー。
  - [ ] OK    Fix: 

- **`pathModeButton`**
  - EN: Enable Path Mode to Follow Drawn Movement Paths Instead of Direct Lines.
  - JA: 直線ではなく描画された移動パスに従うパスモードを有効化。
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Object {name} ({unit}).
  - JA: オブジェクトの{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Object {name} ({unit}).
  - JA: オブジェクトの{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Object {name} ({unit}).
  - JA: オブジェクトの{name}（{unit}）。
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Drag to adjust X/Y position in real-time. Returns to center on release.
  - JA: ドラッグしてX/Y位置をリアルタイムに調整。離すと中央に戻ります。
  - [ ] OK    Fix: 

- **`positionZSlider`**
  - EN: Drag to adjust Z (height) position in real-time. Returns to center on release.
  - JA: ドラッグしてZ位置（高さ）をリアルタイムに調整。離すと中央に戻ります。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Input Configuration from backup file.
  - JA: バックアップファイルから入力設定を再読み込みします。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Input Configuration from file.
  - JA: ファイルから入力設定を再読み込みします。
  - [ ] OK    Fix: 

- **`reloadSnapshot`**
  - EN: Reload the selected snapshot (inputs and effects), taking the scope into account.
  - JA: フィルターを考慮して、選択したスナップショット（入力とエフェクト）を再読み込みします。
  - [ ] OK    Fix: 

- **`reloadWithoutScope`**
  - EN: Reload the selected snapshot (inputs and effects) without the scope.
  - JA: フィルターなしで、選択したスナップショット（入力とエフェクト）を再読み込みします。
  - [ ] OK    Fix: 

- **`sidelinesActiveButton`**
  - EN: Enable Automatic Muting when Source Approaches Stage Edges. Does Not Apply to Downstage (Front) Edge.
  - JA: ソースがステージの端に近づいたときに自動ミュートを有効化。前方（観客側）の端には適用されません。
  - [ ] OK    Fix: 

- **`sidelinesFringeDial`**
  - EN: Fringe Zone Size in Meters. Outer Half is Full Mute, Inner Half Fades Linearly.
  - JA: フリンジゾーンのサイズ（メートル）。外側の半分は完全ミュート、内側の半分は線形フェード。
  - [ ] OK    Fix: 

- **`snapshotSelector`**
  - EN: Select a snapshot without loading it.
  - JA: スナップショットを読み込まずに選択します。
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Listen to Binaural Rendering of this channel.
  - JA: このチャンネルのBinauralレンダリングを聴く。
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - JA: 単一: 一度に1つの入力。複数: 複数の入力を同時に。
  - [ ] OK    Fix: 

- **`stereoAxisDial`**
  - EN: Rotates the stereo axis, positive counter-clockwise seen from above. 0 = automatic: the pair spreads perpendicular to the line from the origin to the source. Use it to aim a pair sitting at the centre of a circular rig. ±180° swaps left and right. A Space Mouse twist with Shift held, or a Shift + second-finger rotation on the map, changes it too. With Axis Lock on, this becomes an absolute bearing measured from house left/right. The mouse wheel on the map turns it too when the pair is selected.
  - JA: ステレオ軸を回転します（上から見て正の値が反時計回り）。0 = 自動：原点から音源へ向かう線に対して垂直にペアが広がります。円形アレイの中心に置いたペアの向きを決めるのに使います。±180° で左右が入れ替わります。 Shiftを押しながらのSpace Mouseのツイスト、またはマップ上でShiftを押しながらの2本目の指の回転でも変更できます。 軸固定がオンのときは、客席左右を基準とした絶対的な方位になります。ペアを選択していれば、マップ上のマウスホイールでも回せます。
  - [ ] OK    Fix: 

- **`stereoAxisLockButton`**
  - EN: Locks the stereo image orientation: the pair spreads house left/right turned by the Axis value alone, instead of following the line from the origin to the source. Use it when the image has to hold still while the source walks. L on the map toggles it for the selected pairs.
  - JA: ステレオイメージの向きを固定します。原点からソースへの線に追従する代わりに、ペアは客席左右方向に開き、軸の値の分だけ回転します。ソースが動いてもイメージを止めておきたいときに使います。マップ上でLを押すと選択中のペアで切り替わります。
  - [ ] OK    Fix: 

- **`stereoWidthDial`**
  - EN: Stereo image width in metres: the physical distance between the pair's left and right legs. The channel position stays the centre of the pair. Behaves the same on straight, curved, circular and side arrays. 0 m collapses the pair to a point source. A Space Mouse push/pull with Shift held, or a Shift + second-finger pinch on the map, changes it too.
  - JA: ステレオイメージの幅（メートル）。ペアの左脚と右脚の物理的な距離です。チャンネル位置はペアの中心のままです。直線・カーブ・円形・サイドのいずれのアレイでも同じ動作になります。0 m でペアは点音源になります。 Shiftを押しながらのSpace Mouseの押す/引く、またはマップ上でShiftを押しながらの2本目の指のピンチでも変更できます。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Input Configuration to file (with backup).
  - JA: 入力設定をファイルに保存します（バックアップ付き）。
  - [ ] OK    Fix: 

- **`storeSnapshot`**
  - EN: Store a new snapshot of all the inputs and effects.
  - JA: すべての入力とエフェクトの新しいスナップショットを保存します。
  - [ ] OK    Fix: 

- **`tiltSlider`**
  - EN: Where is the Object pointing to in the Vertical Plane.
  - JA: 垂直面でのオブジェクトの方向。
  - [ ] OK    Fix: 

- **`trackingActiveButton`**
  - EN: Enable or Disable Tracking for Object.
  - JA: オブジェクトのトラッキングを有効または無効にします。
  - [ ] OK    Fix: 

- **`trackingIdSelector`**
  - EN: Tracker ID for Object.
  - JA: オブジェクトのトラッカーID。
  - [ ] OK    Fix: 

- **`trackingSmoothDial`**
  - EN: Smoothing of Tracking Data for Object.
  - JA: オブジェクトのトラッキングデータの平滑化。
  - [ ] OK    Fix: 

- **`updateSnapshot`**
  - EN: Update the selected snapshot, inputs and effects (with backup).
  - JA: 選択したスナップショットを入力とエフェクトごと更新します（バックアップ付き）。
  - [ ] OK    Fix: 

## `inputs.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - JA: 入力 {channel} をクラスター {cluster} に割り当てました
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Input configuration loaded from backup.
  - JA: バックアップから入力設定を読み込みました。
  - [ ] OK    Fix: 

- **`clusterEditAbsolute`**
  - EN: Ctrl+Shift edit: copying value to {count} other input(s) of Cluster {cluster}
  - JA: Ctrl+Shift編集: クラスター {cluster} の他の {count} 入力に値をコピー
  - [ ] OK    Fix: 

- **`clusterEditRelative`**
  - EN: Shift edit: applying relative change to {count} other input(s) of Cluster {cluster}
  - JA: Shift編集: クラスター {cluster} の他の {count} 入力に相対変更を適用
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Input configuration exported.
  - JA: 入力設定をエクスポートしました。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Input configuration imported.
  - JA: 入力設定をインポートしました。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Input configuration loaded.
  - JA: 入力設定を読み込みました。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Input configuration saved.
  - JA: 入力設定を保存しました。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - JA: エラー: {error}
  - [ ] OK    Fix: 

- **`midiBindingConflict`**
  - EN: MIDI ch {ch} note {note} is claimed by both '{first}' and '{other}' — '{first}' wins.
  - JA: MIDI チャンネル {ch} ノート {note} が「{first}」と「{other}」の両方に割り当てられています — 「{first}」が優先されます。
  - [ ] OK    Fix: 

- **`midiBindingNotSaved`**
  - EN: The MIDI note was not saved: OK only keeps the scope for the next new snapshot. Long-press Update Snapshot Scope to save the note.
  - JA: MIDI ノートは保存されていません。OK は、次に作成するスナップショットのスコープとしてのみ保持します。ノートを保存するには Update Snapshot Scope を長押ししてください。
  - [ ] OK    Fix: 

- **`midiPortConnected`**
  - EN: MIDI snapshot recall: '{name}' connected.
  - JA: MIDI スナップショット呼び出し: 「{name}」に接続しました。
  - [ ] OK    Fix: 

- **`midiPortDisconnected`**
  - EN: MIDI snapshot recall: '{name}' is not connected. It reconnects when it comes back.
  - JA: MIDI スナップショット呼び出し: 「{name}」が接続されていません。デバイスが戻ると再接続します。
  - [ ] OK    Fix: 

- **`midiPortRefused`**
  - EN: MIDI snapshot recall: '{name}' could not be opened. Another application may be using it. Retrying every 2 s.
  - JA: MIDI スナップショット呼び出し: 「{name}」を開けませんでした。別のアプリケーションが使用中の可能性があります。2 秒ごとに再試行します。
  - [ ] OK    Fix: 

- **`noSnapshotSelected`**
  - EN: No snapshot selected.
  - JA: スナップショットが選択されていません。
  - [ ] OK    Fix: 

- **`scopeConfigured`**
  - EN: Scope configured for next snapshot.
  - JA: 次のスナップショットのスコープを設定しました。
  - [ ] OK    Fix: 

- **`scopeSaved`**
  - EN: Snapshot scope saved.
  - JA: スナップショットのスコープを保存しました。
  - [ ] OK    Fix: 

- **`scopeWindowClosed`**
  - EN: The channels or the project folder have changed: the snapshot scope window was closed and nothing of it was kept.
  - JA: チャンネルまたはプロジェクトフォルダーが変わったため、スナップショット範囲のウィンドウを閉じました。内容は保持されていません。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - JA: まずSystem Configでプロジェクトフォルダを選択してください。
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} set to Single
  - JA: 入力 {channel} をシングルに設定しました
  - [ ] OK    Fix: 

- **`snapshotActionCancelled`**
  - EN: The snapshot button you were holding was cancelled, because the selection changed.
  - JA: 選択が変わったため、押し続けていたスナップショットボタンの操作をキャンセルしました。
  - [ ] OK    Fix: 

- **`snapshotDeleted`**
  - EN: Snapshot '{name}' deleted.
  - JA: スナップショット '{name}' を削除しました。
  - [ ] OK    Fix: 

- **`snapshotEffectsSkipped`**
  - EN: Snapshot '{name}': {n} effect entries skipped, no effect channel {ids}
  - JA: スナップショット「{name}」: エフェクト {n} 件をスキップ、エフェクトチャンネル {ids} はありません
  - [ ] OK    Fix: 

- **`snapshotEntriesSkipped`**
  - EN: Snapshot '{name}' loaded; {n} entries skipped, no channel {numbers}
  - JA: スナップショット「{name}」を読み込みました; {n} 件をスキップ、チャンネル {numbers} はありません
  - [ ] OK    Fix: 

- **`snapshotLoaded`**
  - EN: Snapshot '{name}' loaded.
  - JA: スナップショット '{name}' を読み込みました。
  - [ ] OK    Fix: 

- **`snapshotLoadedByMidi`**
  - EN: Snapshot '{name}' recalled by MIDI.
  - JA: スナップショット「{name}」を MIDI で呼び出しました。
  - [ ] OK    Fix: 

- **`snapshotLoadedWithoutScope`**
  - EN: Snapshot '{name}' loaded (without scope).
  - JA: スナップショット '{name}' を読み込みました（スコープなし）。
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot '{name}' not found.
  - JA: スナップショット「{name}」が見つかりません。
  - [ ] OK    Fix: 

- **`snapshotPatchMismatchApplied`**
  - EN: Snapshot '{name}' applied, but it was stored under a different patching ({n} channel(s) differ) — check the channel list
  - JA: スナップショット「{name}」を適用しましたが、異なるパッチで保存されています（{n} チャンネルが異なる）— チャンネルリストを確認してください
  - [ ] OK    Fix: 

- **`snapshotRecallFailed`**
  - EN: Snapshot '{name}' could not be recalled: {error}
  - JA: スナップショット「{name}」を呼び出せませんでした: {error}
  - [ ] OK    Fix: 

- **`snapshotScopeUpdated`**
  - EN: Snapshot '{name}' scope updated.
  - JA: スナップショット '{name}' のスコープを更新しました。
  - [ ] OK    Fix: 

- **`snapshotStored`**
  - EN: Snapshot '{name}' stored.
  - JA: スナップショット '{name}' を保存しました。
  - [ ] OK    Fix: 

- **`snapshotUpdated`**
  - EN: Snapshot '{name}' updated.
  - JA: スナップショット '{name}' を更新しました。
  - [ ] OK    Fix: 

- **`trackingDisabled`**
  - EN: Tracking disabled for Input {channel}
  - JA: 入力 {channel} のトラッキングを無効にしました
  - [ ] OK    Fix: 

- **`trackingSwitched`**
  - EN: Tracking switched from Input {from} to Input {to}
  - JA: トラッキングを入力 {from} から入力 {to} に切り替えました
  - [ ] OK    Fix: 

## `inputs.warnings`

- **`floorReflections.base`**
  - EN: Floor reflections are enabled for this input but cannot be produced:
  - JA: この入力ではフロアリフレクションが有効ですが、生成できません：
  - [ ] OK    Fix: 

- **`floorReflections.noSpeakers`**
  - EN: no speaker has floor reflections enabled with strictly positive horizontal and vertical parallax (listener head away from and above the speaker).
  - JA: 水平・垂直のパララックスが厳密に正（リスナーの頭がスピーカーから離れ、かつ上にある）でフロアリフレクションが有効なスピーカーがありません。
  - [ ] OK    Fix: 

- **`floorReflections.onFloor`**
  - EN: the source is on the floor — raise it above the floor (Z > 0) for reflections.
  - JA: 音源が床の上にあります — 反射を得るには、床より上（Z > 0）に上げてください。
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: The live-source tamer is enabled for this input, but no speaker has live-source attenuation enabled. Enable it on at least one output for this to take effect.
  - JA: この入力ではライブソーステイマーが有効ですが、ライブソース減衰が有効なスピーカーがありません。効果を得るには、少なくとも1つの出力で有効にしてください。
  - [ ] OK    Fix: 

- **`minimalLatency`**
  - EN: Minimal latency is enabled for this input, but no speaker has minimal latency enabled. Enable it on at least one output for this to take effect.
  - JA: この入力では最小レイテンシーが有効ですが、最小レイテンシーが有効なスピーカーがありません。効果を得るには、少なくとも1つの出力で有効にしてください。
  - [ ] OK    Fix: 

- **`short`**
  - EN: no effect
  - JA: 効果なし
  - [ ] OK    Fix: 

## `levelMeter.effects`

- **`tooltip`**
  - EN: effects engine: last {last} ms | budget {budget} ms | 3s peak {peak} ms | {batches} batch(es) per wake
  - JA: エフェクトエンジン: 直近 {last} ms | 予算 {budget} ms | 3秒ピーク {peak} ms | ウェイクあたり {batches} バッチ
  - [ ] OK    Fix: 

## `levelMeter.gpuStrip`

- **`inactive`**
  - EN: inactive
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`status`**
  - EN: underruns W:{wu} R:{ru} | depth {wd}/{rd} | latency {wl}/{rl} ms
  - JA: アンダーラン W:{wu} R:{ru} | 深さ {wd}/{rd} | レイテンシー {wl}/{rl} ms
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms | underruns {under}
  - JA: 直近 {last} ms | 予算 {budget} ms | 3秒ピーク {peak} ms | アンダーラン {under}
  - [ ] OK    Fix: 

- **`tooltipNoUnderruns`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms
  - JA: 直近 {last} ms | 予算 {budget} ms | 3秒ピーク {peak} ms
  - [ ] OK    Fix: 

## `levelMeter.tooltips`

- **`clearSolo`**
  - EN: Disengage all solo toggles
  - JA: すべてのソロを解除
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Display the contribution of the input to all outputs in the Level Meter display (in Single mode) and play binaural render of soloed inputs
  - JA: レベルメーター表示で入力の全出力への貢献度を表示（シングルモード時）し、ソロ入力のバイノーラルレンダリングを再生
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - JA: 単一: 一度に1つの入力。複数: 複数の入力を同時に。
  - [ ] OK    Fix: 

## `map`

- **`detachedMessage`**
  - EN: The map is displayed in a separate window.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `map.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - JA: 入力 {channel} をクラスター {cluster} に割り当てました
  - [ ] OK    Fix: 

- **`assignedClusterMulti`**
  - EN: {count} inputs assigned to Cluster {cluster}
  - JA: {count} 個の入力をクラスター {cluster} に割り当てました
  - [ ] OK    Fix: 

- **`clusterBrokenUp`**
  - EN: Cluster {cluster} broken up
  - JA: クラスター {cluster} を解散しました
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} removed from cluster
  - JA: 入力 {channel} をクラスターから削除しました
  - [ ] OK    Fix: 

- **`setSingleMulti`**
  - EN: {count} inputs removed from clusters
  - JA: {count} 個の入力をクラスターから削除しました
  - [ ] OK    Fix: 

## `map.shapes`

- **`help.colour`**
  - EN: Outline colour of the selected shapes, or of the next shapes drawn.
  - JA: 選択したシェイプ、または次に描くシェイプの輪郭色です。
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes (Ctrl/Cmd+C). Pasted on a gradient map, they keep their position.
  - JA: 選択したシェイプをコピーします（Ctrl/Cmd+C）。グラデーションマップに貼り付けると同じ位置に配置されます。
  - [ ] OK    Fix: 

- **`help.dashed`**
  - EN: Draw the outline dashed.
  - JA: 輪郭を破線で描きます。
  - [ ] OK    Fix: 

- **`help.delete`**
  - EN: Delete the selected shapes (Delete key).
  - JA: 選択したシェイプを削除します（Delete キー）。
  - [ ] OK    Fix: 

- **`help.editPoints`**
  - EN: Drag the points of a line, polygon or rectangle. Double-click a point to remove it, or an edge to add one. Hold Shift to keep the dragged point level or plumb with its neighbour.
  - JA: 線、多角形、矩形のポイントをドラッグします。ポイントをダブルクリックすると削除、辺をダブルクリックすると追加します。Shift を押すと、ドラッグ中のポイントが隣のポイントと水平または垂直に揃います。
  - [ ] OK    Fix: 

- **`help.ellipse`**
  - EN: Drag to draw an ellipse. Hold Shift for a circle.
  - JA: ドラッグで楕円を描きます。Shift を押すと円になります。
  - [ ] OK    Fix: 

- **`help.freehand`**
  - EN: Drag to sketch a line. Finishing near the start closes the shape.
  - JA: ドラッグで線を描きます。始点の近くで終えるとシェイプが閉じます。
  - [ ] OK    Fix: 

- **`help.label`**
  - EN: Text shown above the selected shapes. Press Enter to apply.
  - JA: 選択したシェイプの上に表示するテキストです。Enter で適用します。
  - [ ] OK    Fix: 

- **`help.line`**
  - EN: Click to add points; double-click or press Enter to finish. The line stays open. Backspace removes the last point, Escape cancels. Hold Shift for horizontal or vertical segments.
  - JA: クリックでポイントを追加し、ダブルクリックまたは Enter で終了します。線は開いたままです。Backspace で最後のポイントを削除、Esc でキャンセルします。Shift を押すと水平または垂直の線分になります。
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes (Ctrl/Cmd+V). Shapes from a gradient map land in place; shapes copied on the map are offset by 0.5 m.
  - JA: シェイプを貼り付けます（Ctrl/Cmd+V）。グラデーションマップのシェイプは同じ位置に、マップでコピーしたシェイプは 0.5 m ずらして配置されます。
  - [ ] OK    Fix: 

- **`help.polygon`**
  - EN: Click to add points; click the first point, double-click or press Enter to close the shape. Hold Shift for horizontal or vertical segments.
  - JA: クリックでポイントを追加します。最初のポイントをクリック、ダブルクリック、または Enter でシェイプを閉じます。Shift を押すと水平または垂直の線分になります。
  - [ ] OK    Fix: 

- **`help.rectangle`**
  - EN: Drag to draw a rectangle. Hold Shift for a square.
  - JA: ドラッグで矩形を描きます。Shift を押すと正方形になります。
  - [ ] OK    Fix: 

- **`help.select`**
  - EN: Select shapes by their outline: drag to move, the corner handles resize (Shift keeps the proportions), the round handle rotates (Shift snaps to 15°). Drag on empty space to select several; Shift+click adds or removes a shape.
  - JA: 輪郭をクリックしてシェイプを選択します。ドラッグで移動、角のハンドルでサイズ変更（Shift で縦横比を維持）、丸いハンドルで回転（Shift で 15° 刻み）。空いている場所をドラッグすると複数選択、Shift+クリックで追加・解除します。
  - [ ] OK    Fix: 

- **`help.width`**
  - EN: Outline width in screen pixels: the same at every zoom.
  - JA: 画面ピクセル単位の輪郭の太さです。ズームしても変わりません。
  - [ ] OK    Fix: 

- **`messages.copied`**
  - EN: {count} shape(s) copied
  - JA: {count} 個のシェイプをコピーしました
  - [ ] OK    Fix: 

- **`messages.limit`**
  - EN: The map holds at most {count} shapes
  - JA: マップに置けるシェイプは最大 {count} 個です
  - [ ] OK    Fix: 

- **`messages.noPoints`**
  - EN: An ellipse has no points to edit: use Select to resize it
  - JA: 楕円には編集できるポイントがありません。サイズ変更には Select を使ってください
  - [ ] OK    Fix: 

## `map.tooltips`

- **`detach`**
  - EN: Detach the map into a separate window for dual-screen setups
  - JA: デュアルスクリーン設定用にマップを別ウィンドウに切り離す
  - [ ] OK    Fix: 

- **`editShapes`**
  - EN: Draw outline shapes on the map as visual aids: stage edges, set pieces, zones. Inputs are locked while editing; pan and zoom still work. Saved with the system configuration and shown on the remote tablet.
  - JA: 視覚的な目安として、ステージの縁、舞台装置、エリアなどの輪郭シェイプをマップに描画します。編集中は入力がロックされますが、パンとズームは使えます。システム設定と一緒に保存され、リモートタブレットにも表示されます。
  - [ ] OK    Fix: 

- **`fitInputs`**
  - EN: Adjust the zoom and panning to fit all visible inputs on the display
  - JA: すべての可視入力が表示されるようにズームとパンを調整
  - [ ] OK    Fix: 

- **`fitStage`**
  - EN: Adjust the zoom and panning to fit the stage on the display
  - JA: ステージが表示されるようにズームとパンを調整
  - [ ] OK    Fix: 

- **`levels`**
  - EN: Display the levels for inputs and outputs on the map
  - JA: マップ上に入出力のレベルを表示
  - [ ] OK    Fix: 

- **`secondaryTouch`**
  - EN: Suspend or restore the second-finger edits: input rotation and height, stereo image, cluster rotation and scale. Pan and zoom still work. Not saved.
  - JA: 2本目の指による操作を一時停止または再開：入力の回転と高さ、ステレオイメージ、クラスターの回転とスケーリング。パンとズームは引き続き使えます。保存されません。
  - [ ] OK    Fix: 

## `meta`

- **`author`**
  - EN: WFS-DIY Team
  - JA: WFS-DIY Team
  - [ ] OK    Fix: 

- **`language`**
  - EN: English
  - JA: 日本語
  - [ ] OK    Fix: 

- **`locale`**
  - EN: en
  - JA: ja
  - [ ] OK    Fix: 

- **`version`**
  - EN: 1.0.0
  - JA: 1.0.0
  - [ ] OK    Fix: 

## `network.dialogs`

- **`exportConfig`**
  - EN: Export Network Configuration
  - JA: ネットワーク設定をエクスポート
  - [ ] OK    Fix: 

- **`findMyRemoteMessage`**
  - EN: Enter the password for your remote device:
  - JA: リモートデバイスのパスワードを入力してください:
  - [ ] OK    Fix: 

- **`findMyRemotePassword`**
  - EN: Password:
  - JA: パスワード:
  - [ ] OK    Fix: 

- **`findMyRemoteTitle`**
  - EN: Find My Remote
  - JA: リモートを探す
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration
  - JA: ネットワーク設定をインポート
  - [ ] OK    Fix: 

- **`removeTargetMessage`**
  - EN: Delete target '{name}'?
  - JA: ターゲット「{name}」を削除しますか？
  - [ ] OK    Fix: 

- **`removeTargetTitle`**
  - EN: Remove Target
  - JA: ターゲットを削除
  - [ ] OK    Fix: 

- **`trackingConflictsCluster`**
  - EN: Cluster {cluster}: Inputs
  - JA: クラスター {cluster}: 入力
  - [ ] OK    Fix: 

- **`trackingConflictsContinue`**
  - EN: Continue
  - JA: 続行
  - [ ] OK    Fix: 

- **`trackingConflictsHeader`**
  - EN: The following clusters have multiple inputs with tracking enabled:
  - JA: 次のクラスターで複数の入力のトラッキングが有効になっています:
  - [ ] OK    Fix: 

- **`trackingConflictsMessage`**
  - EN: \nOnly one tracked input per cluster is allowed. If you continue, tracking will be kept only for the first input in each cluster.
  - JA: \nクラスターごとに1つのトラッキング入力のみが許可されています。続行すると、各クラスターの最初の入力のみトラッキングが保持されます。
  - [ ] OK    Fix: 

- **`trackingConflictsTitle`**
  - EN: Tracking Conflicts Detected
  - JA: トラッキングの競合が検出されました
  - [ ] OK    Fix: 

## `network.help`

- **`addTarget`**
  - EN: Add new network target.
  - JA: 新しいネットワークターゲットを追加。
  - [ ] OK    Fix: 

- **`admAxisSwap`**
  - EN: Which incoming ADM-OSC axis maps to this internal axis.
  - JA: 入力されるADM-OSCのどの軸を、この内部軸にマッピングするか。
  - [ ] OK    Fix: 

- **`admAzFlip`**
  - EN: Invert the direction of incoming azimuth.
  - JA: 入力される方位角の向きを反転します。
  - [ ] OK    Fix: 

- **`admAzOffset`**
  - EN: Azimuth offset (deg) applied to incoming ADM-OSC azimuth.
  - JA: 入力されるADM-OSCの方位角に加える方位角オフセット（度）。
  - [ ] OK    Fix: 

- **`admBreakpoint`**
  - EN: Normalized breakpoint (0-1) for piecewise linear stretch.
  - JA: 区分線形ストレッチの正規化ブレークポイント（0-1）。
  - [ ] OK    Fix: 

- **`admCenterOffset`**
  - EN: Physical position (m) where normalized 0.0 maps to.
  - JA: 正規化値0.0が対応する物理位置（m）。
  - [ ] OK    Fix: 

- **`admDistMax`**
  - EN: Maximum physical distance (m) at ADM-OSC distance=1.
  - JA: ADM-OSCの距離=1に対応する最大の物理距離（m）。
  - [ ] OK    Fix: 

- **`admDistMin`**
  - EN: Minimum physical distance (m) at ADM-OSC distance=0.
  - JA: ADM-OSCの距離=0に対応する最小の物理距離（m）。
  - [ ] OK    Fix: 

- **`admElFlip`**
  - EN: Invert the sign of incoming elevation.
  - JA: 入力される仰角の符号を反転します。
  - [ ] OK    Fix: 

- **`admInnerWidth`**
  - EN: Physical extent (m) from center to breakpoint.
  - JA: 中心からブレークポイントまでの物理的な範囲（m）。
  - [ ] OK    Fix: 

- **`admInputAssign`**
  - EN: Assign this input to an ADM-OSC mapping for receive/transmit.
  - JA: この入力を、送受信用のADM-OSCマッピングに割り当てます。
  - [ ] OK    Fix: 

- **`admLinkAll`**
  - EN: Select all 6 sides at once for uniform editing.
  - JA: 6面すべてを一度に選択し、均一に編集します。
  - [ ] OK    Fix: 

- **`admMapping`**
  - EN: Select an ADM-OSC mapping to configure. Cart = Cartesian (xyz), Polar = spherical (aed).
  - JA: 設定するADM-OSCマッピングを選択します。Cart = カーテシアン (xyz)、Polar = 球面 (aed)。
  - [ ] OK    Fix: 

- **`admMappingPanel`**
  - EN: Drag dots to edit mapping. Click axis title to swap, click Flip to invert. Hold Shift to edit both sides symmetrically.
  - JA: ドットをドラッグしてマッピングを編集。軸タイトルをクリックで入れ替え、Flipをクリックで反転。Shiftを押しながらで両側を対称に編集。
  - [ ] OK    Fix: 

- **`admOuterWidth`**
  - EN: Physical extent (m) from breakpoint to ±1.
  - JA: ブレークポイントから ±1 までの物理的な範囲（m）。
  - [ ] OK    Fix: 

- **`admSideSelect`**
  - EN: Select sides to edit. Changes apply to all selected sides at once.
  - JA: 編集する面を選択します。変更は選択したすべての面に同時に適用されます。
  - [ ] OK    Fix: 

- **`admSignFlip`**
  - EN: Invert the sign of the incoming axis value.
  - JA: 入力される軸の値の符号を反転します。
  - [ ] OK    Fix: 

- **`currentIP`**
  - EN: IP address of the Processor.
  - JA: プロセッサーのIPアドレス。
  - [ ] OK    Fix: 

- **`dataMode`**
  - EN: Select UDP or TCP data transmission.
  - JA: UDPまたはTCPデータ送信を選択。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Network Configuration to file.
  - JA: ネットワーク設定をファイルにエクスポート。
  - [ ] OK    Fix: 

- **`findMyRemote`**
  - EN: Make your Remote Flash and Buzz to Find it.
  - JA: リモートを点滅させてバイブレーションで見つけます。
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration from file.
  - JA: ファイルからネットワーク設定をインポート。
  - [ ] OK    Fix: 

- **`networkInterface`**
  - EN: Select the Network Interface.
  - JA: Network Interfaceを選択。
  - [ ] OK    Fix: 

- **`openLogWindow`**
  - EN: Open Network Logging window.
  - JA: ネットワークログウィンドウを開く。
  - [ ] OK    Fix: 

- **`oscQueryEnable`**
  - EN: Enable/disable OSC Query server for automatic parameter discovery via HTTP/WebSocket.
  - JA: HTTP/WebSocketによる自動パラメーター検出のため、OSC Queryサーバーを有効/無効にします。
  - [ ] OK    Fix: 

- **`oscQueryPort`**
  - EN: HTTP port for OSC Query discovery. Other apps can browse parameters at http://localhost:<port>/
  - JA: OSC Queryディスカバリー用のHTTPポート。他のアプリは http://localhost:<port>/ でパラメーターを参照できます。
  - [ ] OK    Fix: 

- **`oscSourceFilter`**
  - EN: Filter incoming OSC: Accept All sources or only Registered connections with Rx enabled.
  - JA: 受信OSCをフィルタリング: 全ソースを受け入れるか、Rx有効の登録済み接続のみ。
  - [ ] OK    Fix: 

- **`protocol`**
  - EN: Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.
  - JA: プロトコルを選択: DISABLED、OSC、REMOTE、またはADM-OSC。
  - [ ] OK    Fix: 

- **`psnInterface`**
  - EN: Network interface for PSN multicast reception
  - JA: PSNマルチキャスト受信用のネットワークインターフェース
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Network Configuration from backup file.
  - JA: バックアップファイルからネットワーク設定を再読み込み。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Network Configuration from file.
  - JA: ファイルからネットワーク設定を再読み込み。
  - [ ] OK    Fix: 

- **`removeTarget`**
  - EN: Delete this Network Target.
  - JA: このネットワークターゲットを削除。
  - [ ] OK    Fix: 

- **`rxEnable`**
  - EN: Enable or Disable Data Reception.
  - JA: データ受信を有効または無効にします。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Network Configuration to file.
  - JA: ネットワーク設定をファイルに保存。
  - [ ] OK    Fix: 

- **`targetIP`**
  - EN: IP Address of the Target (use 127.0.0.1 for local host).
  - JA: ターゲットのIPアドレス（ローカルホストには127.0.0.1を使用）。
  - [ ] OK    Fix: 

- **`targetName`**
  - EN: Network Target Name.
  - JA: ネットワークターゲット名。
  - [ ] OK    Fix: 

- **`tcpPort`**
  - EN: TCP Receive Port of the Processor.
  - JA: プロセッサーのTCP受信ポート。
  - [ ] OK    Fix: 

- **`trackingEnabled`**
  - EN: Enable or Disable Incoming Tracking data processing.
  - JA: 受信トラッキングデータの処理を有効または無効にします。
  - [ ] OK    Fix: 

- **`trackingFlipX`**
  - EN: Invert Axis of Tracking X Coordinate.
  - JA: トラッキングX座標の軸を反転。
  - [ ] OK    Fix: 

- **`trackingFlipY`**
  - EN: Invert Axis of Tracking Y Coordinate.
  - JA: トラッキングY座標の軸を反転。
  - [ ] OK    Fix: 

- **`trackingFlipZ`**
  - EN: Invert Axis of Tracking Z Coordinate.
  - JA: トラッキングZ座標の軸を反転。
  - [ ] OK    Fix: 

- **`trackingOffsetX`**
  - EN: Offset Tracking X Coordinate.
  - JA: トラッキングX座標のオフセット。
  - [ ] OK    Fix: 

- **`trackingOffsetY`**
  - EN: Offset Tracking Y Coordinate.
  - JA: トラッキングY座標のオフセット。
  - [ ] OK    Fix: 

- **`trackingOffsetZ`**
  - EN: Offset Tracking Z Coordinate.
  - JA: トラッキングZ座標のオフセット。
  - [ ] OK    Fix: 

- **`trackingOscPath`**
  - EN: OSC Path for the Tracking in OSC Mode (starts with a /)
  - JA: OSCモードでのトラッキング用OSC Path（/で始まる）
  - [ ] OK    Fix: 

- **`trackingPort`**
  - EN: Specify the Port to receive Tracking data.
  - JA: トラッキングデータを受信するポートを指定。
  - [ ] OK    Fix: 

- **`trackingProtocol`**
  - EN: Select the type of Tracking Protocol.
  - JA: トラッキングプロトコルの種類を選択。
  - [ ] OK    Fix: 

- **`trackingScaleX`**
  - EN: Scale Tracking X Coordinate.
  - JA: トラッキングX座標のスケール。
  - [ ] OK    Fix: 

- **`trackingScaleY`**
  - EN: Scale Tracking Y Coordinate.
  - JA: トラッキングY座標のスケール。
  - [ ] OK    Fix: 

- **`trackingScaleZ`**
  - EN: Scale Tracking Z Coordinate.
  - JA: トラッキングZ座標のスケール。
  - [ ] OK    Fix: 

- **`txEnable`**
  - EN: Enable or Disable Data Transmission.
  - JA: データ送信を有効または無効にします。
  - [ ] OK    Fix: 

- **`txPort`**
  - EN: Transmit Port for this Target.
  - JA: このターゲットの送信ポート。
  - [ ] OK    Fix: 

- **`udpPort`**
  - EN: UDP Receive Port of the Processor.
  - JA: プロセッサーのUDP受信ポート。
  - [ ] OK    Fix: 

## `network.messages`

- **`configExported`**
  - EN: Network configuration exported.
  - JA: ネットワーク設定をエクスポートしました。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Network configuration imported.
  - JA: ネットワーク設定をインポートしました。
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Network configuration loaded from backup.
  - JA: バックアップからネットワーク設定を読み込みました。
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Network config file not found.
  - JA: ネットワーク設定ファイルが見つかりません。
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Network configuration reloaded.
  - JA: ネットワーク設定を再読込しました。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Network configuration saved.
  - JA: ネットワーク設定を保存しました。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - JA: エラー: {error}
  - [ ] OK    Fix: 

- **`findDeviceSent`**
  - EN: Find Device command sent.
  - JA: デバイス検索コマンドを送信しました。
  - [ ] OK    Fix: 

- **`godotCueCreated`**
  - EN: Go.dot cue created: {name}
  - JA: Go.dotキュー作成: {name}
  - [ ] OK    Fix: 

- **`godotCueRefused`**
  - EN: Go.dot refused the cue: {reason}
  - JA: Go.dotがキューを拒否しました: {reason}
  - [ ] OK    Fix: 

- **`godotCueUpdated`**
  - EN: Go.dot cue updated: {name}
  - JA: Go.dotキュー更新: {name}
  - [ ] OK    Fix: 

- **`godotDeclareRefused`**
  - EN: Go.dot refused WFS-DIY's declaration: {reason}
  - JA: Go.dotがWFS-DIYの登録を拒否しました: {reason}
  - [ ] OK    Fix: 

- **`godotDeclared`**
  - EN: WFS-DIY is declared in Go.dot
  - JA: WFS-DIYはGo.dotに登録されました
  - [ ] OK    Fix: 

- **`godotDescribeFailed`**
  - EN: Go.dot could not read WFS-DIY's parameters: {problem}
  - JA: Go.dotがWFS-DIYのパラメーターを読み込めませんでした: {problem}
  - [ ] OK    Fix: 

- **`godotDescribed`**
  - EN: Go.dot read {count} WFS-DIY parameters for its menus
  - JA: Go.dotがメニュー用にWFS-DIYのパラメーター{count}個を読み込みました
  - [ ] OK    Fix: 

- **`godotNoAnswer`**
  - EN: No answer from Go.dot: is it running, and does its Network tab let this machine in?
  - JA: Go.dotから応答がありません。起動していて、Networkタブでこのマシンが許可されていますか?
  - [ ] OK    Fix: 

- **`maxTargetsReached`**
  - EN: Maximum Number of Targets/Servers Reached.
  - JA: ターゲット/サーバーの最大数に達しました。
  - [ ] OK    Fix: 

- **`noBackupFound`**
  - EN: No backup files found.
  - JA: バックアップファイルが見つかりません。
  - [ ] OK    Fix: 

- **`onlyOneRemote`**
  - EN: Only one REMOTE connection is allowed.
  - JA: リモート接続は1つのみ許可されています。
  - [ ] OK    Fix: 

- **`oscManagerError`**
  - EN: Error: OSC Manager not available
  - JA: エラー: OSCマネージャーが利用できません
  - [ ] OK    Fix: 

- **`passwordEmpty`**
  - EN: Password cannot be empty.
  - JA: パスワードを空にすることはできません。
  - [ ] OK    Fix: 

- **`portUnavailable`**
  - EN: {what}: port {port} could not be opened. Another program may be using it.
  - JA: {what}: ポート {port} を開けませんでした。別のプログラムが使用している可能性があります。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - JA: まずSystem Configでプロジェクトフォルダを選択してください。
  - [ ] OK    Fix: 

## `network.remote`

- **`notResponding`**
  - EN: Remote not responding — check the tablet's IP/port and that WFS Control is running and up to date
  - JA: Remoteが応答しません — タブレットのIP/ポートと、WFS Controlが起動していて最新版であることを確認してください
  - [ ] OK    Fix: 

- **`protocolMismatch`**
  - EN: Remote app uses protocol v{remote}, expected v{local} — update the tablet app
  - JA: リモートアプリはプロトコル v{remote} を使用していますが、v{local} が必要です — タブレットアプリを更新してください
  - [ ] OK    Fix: 

- **`sendFailing`**
  - EN: Sending to the tablet fails — on macOS, allow WFS-DIY under System Settings › Privacy & Security › Local Network, and check that this computer is on the tablet's network
  - JA: タブレットへの送信に失敗しています — macOSでは「システム設定 › プライバシーとセキュリティ › ローカルネットワーク」でWFS-DIYを許可し、このコンピュータがタブレットと同じネットワークにあることを確認してください
  - [ ] OK    Fix: 

## `networkLog.dialogs`

- **`exportCompleteMessage`**
  - EN: Log exported to: {path}
  - JA: ログをエクスポートしました: {path}
  - [ ] OK    Fix: 

- **`exportCompleteTitle`**
  - EN: Export Complete
  - JA: エクスポート完了
  - [ ] OK    Fix: 

- **`exportFailedMessage`**
  - EN: Could not write to file: {path}
  - JA: ファイルに書き込めませんでした: {path}
  - [ ] OK    Fix: 

- **`exportFailedTitle`**
  - EN: Export Failed
  - JA: エクスポート失敗
  - [ ] OK    Fix: 

## `networkLog.status`

- **`rejected`**
  - EN: REJECTED
  - JA: 拒否
  - [ ] OK    Fix: 

## `outputs.dialogs`

- **`export`**
  - EN: Export Output Configuration
  - JA: 出力設定をエクスポート
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Output Configuration
  - JA: 出力設定をインポート
  - [ ] OK    Fix: 

## `outputs.help`

- **`angleOff`**
  - EN: Output Channel Will Not Amplify Objects in this Angle in Front of it. (changes may affect the rest of the array)
  - JA: 出力チャンネルはこの角度内の前方にあるオブジェクトを増幅しません。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Output Channel Will Amplify Objects in this Angle in its Back. (changes may affect the rest of the array)
  - JA: 出力チャンネルはこの角度内の背後にあるオブジェクトを増幅します。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`applyToArray`**
  - EN: Apply Changes to the rest of the Array (Absolute value or Relative changes).
  - JA: アレイの残りに変更を適用（絶対値または相対変更）。
  - [ ] OK    Fix: 

- **`arrayMute`**
  - EN: Mute or unmute every speaker of this output's array. Session only: not saved with the project and cleared when one is loaded. Unavailable for Single outputs.
  - JA: この出力のアレイに属するすべてのスピーカーをミュート／ミュート解除します。セッション中のみ有効で、プロジェクトには保存されず、プロジェクトを読み込むと解除されます。Single の出力では使用できません。
  - [ ] OK    Fix: 

- **`arraySelector`**
  - EN: Selected Output Channel is part of Array.
  - JA: 選択した出力チャンネルはアレイの一部です。
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Output Channel Attenuation. (changes may affect the rest of the array)
  - JA: 出力チャンネルの減衰。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Output Channel Number and Selection.
  - JA: 出力チャンネル番号と選択。
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - JA: 座標表示モード：直交座標（X/Y/Z）、円筒座標（半径/方位角/高さ）、または球面座標（半径/方位角/仰角）。
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Output Channel Delay (positive values) or Latency Compensation (negative values). (changes may affect the rest of the array)
  - JA: 出力チャンネルのディレイ（正の値）またはレイテンシー補正（負の値）。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`directional`**
  - EN: Output Channel Directional Control. Drag to change orientation, Shift+drag for Angle Off, Alt+drag for Angle On. (changes may affect the rest of the array)
  - JA: 出力チャンネルの指向性制御。ドラッグで向きを変更、Shift+ドラッグでAngle Off、Alt+ドラッグでAngle On。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Ratio of Distance Attenuation for Selected Output. (changes may affect the rest of the array)
  - JA: 選択した出力の距離減衰比率。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle Band {band} on/off. When off the band is bypassed.
  - JA: バンド{band}のオン/オフ切り替え。オフの場合バイパスされます。
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this output.
  - JA: この出力のEQ処理を有効/無効にします。
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all EQ bands to their default values.
  - JA: 長押しで全EQバンドをデフォルトにリセットします。
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Output EQ Band {band} frequency (20 Hz - 20 kHz).
  - JA: Output EQバンド{band}の周波数 (20 Hz - 20 kHz)。
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Output EQ Band {band} gain (-24 to +24 dB).
  - JA: Output EQバンド{band}のゲイン (-24〜+24 dB)。
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Output EQ Band {band} Q factor (0.1 - 10.0).
  - JA: Output EQバンド{band}のQ値 (0.1 - 10.0)。
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset Band {band} to its default values.
  - JA: 長押しでバンド{band}をデフォルトにリセットします。
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Output EQ Band {band} filter shape.
  - JA: Output EQバンド{band}のフィルター形状。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Output Configuration to file (with file explorer window).
  - JA: 出力設定をファイルにエクスポートします（ファイルエクスプローラーウィンドウ付き）。
  - [ ] OK    Fix: 

- **`floorReflections`**
  - EN: Allow or exclude this speaker from Floor Reflections.
  - JA: このスピーカーをFloor Reflectionsに含めるか除外します。
  - [ ] OK    Fix: 

- **`hParallax`**
  - EN: Horizontal Distance from Speaker to 'Targeted' Listener. (changes may affect the rest of the array)
  - JA: スピーカーから「ターゲット」リスナーまでの水平距離。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: Loss of High Frequency Depending on Distance from Object to Output. (changes may affect the rest of the array)
  - JA: オブジェクトから出力までの距離に応じた高周波の損失。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Output Configuration from file (with file explorer window).
  - JA: ファイルから出力設定をインポートします（ファイルエクスプローラーウィンドウ付き）。
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: Allow or exclude this speaker from Live Source Attenuation. (may affect the rest of the array)
  - JA: このスピーカーをLive Source減衰に含めるか除外します。（アレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide The Selected Output on the Map.
  - JA: 選択した出力をマップ上で表示または非表示にします。
  - [ ] OK    Fix: 

- **`minLatency`**
  - EN: Allow or exclude this speaker from Minimal Latency processing. (may affect the rest of the array)
  - JA: このスピーカーをMinimal Latency処理に含めるか除外します。（アレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Output Channel Name (editable).
  - JA: 表示される出力チャンネル名（編集可能）。
  - [ ] OK    Fix: 

- **`outputOn`**
  - EN: Switch this output off for the whole show, or back on. Off, nothing is sent to it and it is hidden on the Map, on the tablet and in the input visualisation. It keeps its number, its hardware output, its mutes and its array settings.
  - JA: この出力を公演全体を通してオフ、またはオンに戻します。オフの間は信号が送られず、マップ、タブレット、入力ビジュアライゼーションに表示されません。番号、ハードウェア出力、ミュート、アレイの設定は保持されます。
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Output Channel Vertical Orientation used to Determine which Objects get amplified. (changes may affect the rest of the array)
  - JA: どのオブジェクトを増幅するかを決定するための出力チャンネルの垂直方向。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Output Channel {name} ({unit}).
  - JA: 出力チャンネル{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Output Channel {name} ({unit}).
  - JA: 出力チャンネル{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Output Channel {name} ({unit}).
  - JA: 出力チャンネル{name}（{unit}）。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Output Configuration from backup file.
  - JA: バックアップファイルから出力設定を再読み込みします。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Output Configuration from file.
  - JA: ファイルから出力設定を再読み込みします。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Output Configuration to file (with backup).
  - JA: 出力設定をファイルに保存します（バックアップ付き）。
  - [ ] OK    Fix: 

- **`systemImport`**
  - EN: Open the speaker system of a d&b ArrayCalc project, an L-Acoustics Soundvision report or a Holophonix preset, rearrange it and write it to the outputs.
  - JA: d&b ArrayCalcプロジェクト、L-Acoustics SoundvisionレポートまたはHolophonixプリセットのスピーカーシステムを開き、整理して出力に書き込みます。
  - [ ] OK    Fix: 

- **`vParallax`**
  - EN: Vertical Distance from Speaker to 'Targeted' Listener. Positive when the Speaker is Below the head of the Listener. (changes may affect the rest of the array)
  - JA: スピーカーから「ターゲット」リスナーまでの垂直距離。スピーカーがリスナーの頭より下にある場合は正の値。（変更はアレイの残りに影響する場合があります）
  - [ ] OK    Fix: 

- **`wizardOfOutZ`**
  - EN: Open Wizard of OutZ to Position Speaker Arrays Conveniently.
  - JA: Wizard of OutZを開いてスピーカーアレイを簡単に配置します。
  - [ ] OK    Fix: 

## `outputs.messages`

- **`arrayEditSingle`**
  - EN: Ctrl edit: change applied to this output only (Array {array} not affected)
  - JA: Ctrl編集: 変更をこの出力のみに適用 (アレイ {array} には影響しません)
  - [ ] OK    Fix: 

- **`arrayMuted`**
  - EN: Array {array} muted
  - JA: アレイ {array} をミュート
  - [ ] OK    Fix: 

- **`arrayUnmuted`**
  - EN: Array {array} unmuted
  - JA: アレイ {array} のミュートを解除
  - [ ] OK    Fix: 

- **`assignedToArray`**
  - EN: Output {num} assigned to Array {array}
  - JA: 出力 {num} をアレイ {array} に割り当て
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Output configuration loaded from backup.
  - JA: バックアップから出力設定を読み込みました。
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Output configuration exported.
  - JA: 出力設定をエクスポートしました。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Output configuration imported.
  - JA: 出力設定をインポートしました。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Output configuration loaded.
  - JA: 出力設定を読み込みました。
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Output config file not found.
  - JA: 出力設定ファイルが見つかりません。
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Output configuration reloaded.
  - JA: 出力設定を再読込しました。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Output configuration saved.
  - JA: 出力設定を保存しました。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - JA: エラー: {error}
  - [ ] OK    Fix: 

- **`noBackup`**
  - EN: No backup output configuration found.
  - JA: 出力設定のバックアップが見つかりません。
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - JA: まずSystem Configでプロジェクトフォルダを選択してください。
  - [ ] OK    Fix: 

- **`setToSingle`**
  - EN: Output {num} set to Single
  - JA: 出力 {num} をシングルに設定
  - [ ] OK    Fix: 

## `redundancy.alarm`

- **`cannotListen`**
  - EN: Another program holds the link's TCP port: the backup computer cannot reach this one. Choose another port on both.
  - JA: 別のプログラムがリンクの TCP ポートを使用しているため、バックアップのコンピューターがこのコンピューターに接続できません。両方で別のポートを選んでください。
  - [ ] OK    Fix: 

- **`differs`**
  - EN: The two computers do not hold the same show: {what}
  - JA: 2台のコンピューターのショーが一致していません: {what}
  - [ ] OK    Fix: 

- **`noPeer`**
  - EN: The backup computer needs the address of the main computer.
  - JA: Backup コンピューターにはMain コンピューターのアドレスが必要です。
  - [ ] OK    Fix: 

- **`peerDeviceGone`**
  - EN: The other computer makes no sound: its audio interface ({device}) is gone.
  - JA: もう一方のコンピューターから音が出ていません。オーディオインターフェース（{device}）がなくなりました。
  - [ ] OK    Fix: 

- **`peerLost`**
  - EN: The other computer is lost. This one is sending.
  - JA: もう一方のコンピューターを見失いました。このコンピューターが送信しています。
  - [ ] OK    Fix: 

- **`peerNoSound`**
  - EN: The other computer makes no sound: its processing does not run.
  - JA: もう一方のコンピューターから音が出ていません。処理が動作していません。
  - [ ] OK    Fix: 

- **`peerStalled`**
  - EN: The other computer is there but acts on nothing.
  - JA: もう一方のコンピューターは接続されていますが、反応していません。
  - [ ] OK    Fix: 

- **`peerSwitchedOff`**
  - EN: Processing was switched off on the other computer: it would take over in silence.
  - JA: もう一方のコンピューターで処理がオフにされました。引き継いでも無音になります。
  - [ ] OK    Fix: 

- **`sameRole`**
  - EN: The other computer has the same role as this one. One must be the main computer, the other the backup computer.
  - JA: もう一方のコンピューターがこのコンピューターと同じ役割です。一方をMain コンピューター、もう一方をBackup コンピューターにしてください。
  - [ ] OK    Fix: 

- **`twoMains`**
  - EN: Both computers are sending. Choose the one that keeps the show.
  - JA: 両方のコンピューターが送信しています。ショーを保持するほうを選んでください。
  - [ ] OK    Fix: 

- **`version`**
  - EN: The other computer runs another version of the link. Install the same version of WFS-DIY on both.
  - JA: もう一方のコンピューターはリンクのバージョンが異なります。両方に同じバージョンの WFS-DIY をインストールしてください。
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for the main computer. This one sends nothing.
  - JA: Main コンピューターを待っています。このコンピューターは何も送信しません。
  - [ ] OK    Fix: 

## `redundancy.help`

- **`handOver`**
  - EN: Long press: the other computer sends from now on, and this one follows it.
  - JA: 長押し: 以後もう一方のコンピューターが送信し、このコンピューターが追従します。
  - [ ] OK    Fix: 

- **`keep`**
  - EN: Long press: this computer keeps the show, and the other one follows it.
  - JA: 長押し: このコンピューターがショーを保持し、もう一方が追従します。
  - [ ] OK    Fix: 

- **`peers`**
  - EN: IP address of the main computer, as this one reaches it. Two addresses separated by a space for two network paths.
  - JA: Main コンピューターの IP アドレス(このコンピューターから届くもの)。ネットワーク経路が2つある場合は、アドレスを2つスペースで区切ります。
  - [ ] OK    Fix: 

- **`peersOfBackup`**
  - EN: IP address of the backup computer. With an address here, only that computer may link to this one; with none, whichever computer asks.
  - JA: Backup コンピューターの IP アドレス。ここにアドレスを入れると、そのコンピューターだけがこのコンピューターにリンクできます。空欄の場合は、要求してきたどのコンピューターでもリンクできます。
  - [ ] OK    Fix: 

- **`port`**
  - EN: TCP port of the link between the two computers. The same on both.
  - JA: 2台のコンピューター間のリンクの TCP ポート。両方で同じにします。
  - [ ] OK    Fix: 

- **`realign`**
  - EN: The show of the computer that sends goes whole to the one that follows it, which then holds the same.
  - JA: 送信しているコンピューターのショー全体が追従側に送られ、同じ内容になります。
  - [ ] OK    Fix: 

- **`role`**
  - EN: This computer's part in a pair of processors. The main computer sends; the backup computer follows it and takes over when it falls silent. Kept on this computer, never in the show.
  - JA: プロセッサーのペアにおけるこのコンピューターの役割。Main コンピューターが送信し、Backup コンピューターはそれに追従して、応答がなくなると引き継ぎます。このコンピューターに保存され、ショーには保存されません。
  - [ ] OK    Fix: 

- **`seat`**
  - EN: What this computer is in the pair, and what it is doing.
  - JA: ペアの中でこのコンピューターが何であり、何をしているか。
  - [ ] OK    Fix: 

- **`takeOver`**
  - EN: Long press: this computer sends from now on, and the other one follows it.
  - JA: 長押し: 以後このコンピューターが送信し、もう一方が追従します。
  - [ ] OK    Fix: 

- **`takePatch`**
  - EN: Whether the backup computer takes the audio patch of the main computer (two identical audio interfaces) or keeps its own (different interfaces).
  - JA: Backup コンピューターがMain コンピューターのオーディオパッチを使う(同じオーディオインターフェース2台)か、自分のパッチを保つ(異なるインターフェース)か。
  - [ ] OK    Fix: 

- **`timeout`**
  - EN: Silence from the other computer, in seconds, after which the link counts as lost. The backup computer then takes over.
  - JA: もう一方のコンピューターからの応答がこの秒数ないと、リンクが切れたと判断します。そのときBackup コンピューターが引き継ぎます。
  - [ ] OK    Fix: 

## `redundancy.messages`

- **`exportAsked`**
  - EN: Asked of the computer that sends, which writes the cue.
  - JA: 送信しているコンピューターに依頼しました。キューはそちらで書き込まれます。
  - [ ] OK    Fix: 

- **`exportHeld`**
  - EN: Not sent: this computer is not the one that sends. Do it on the other computer.
  - JA: 送信されませんでした:このコンピューターは送信側ではありません。もう一方のコンピューターで行ってください。
  - [ ] OK    Fix: 

- **`heldElsewhere`**
  - EN: Held at the other computer: let go there first.
  - JA: もう一方のコンピューターで操作中です。先にそちらで離してください。
  - [ ] OK    Fix: 

- **`importElsewhere`**
  - EN: This computer follows: bring the file in on the other one. Files are not sent between the two.
  - JA: このコンピューターは追従側です。ファイルはもう一方で取り込んでください。ファイルは両者の間で送信されません。
  - [ ] OK    Fix: 

- **`notAnAddress`**
  - EN: Not an IP address: {address}. Four numbers are needed, as in 192.168.1.20. Nothing was changed.
  - JA: IP アドレスではありません：{address}。192.168.1.20 のように 4 つの数字が必要です。何も変更されていません。
  - [ ] OK    Fix: 

- **`recallAsked`**
  - EN: Snapshot {name}: asked of the computer that sends, which recalls it for both.
  - JA: スナップショット {name}：送信側のコンピューターに依頼しました。両方で呼び出されます。
  - [ ] OK    Fix: 

- **`shapeElsewhere`**
  - EN: This computer follows: channels, shapes, sampler sets and network targets are added, moved or removed on the other one. It is put back.
  - JA: このコンピューターは追従側です。チャンネル、図形、サンプラーセット、ネットワークターゲットの追加・移動・削除は、もう一方で行ってください。元に戻されます。
  - [ ] OK    Fix: 

## `reverbs`

- **`noChannels`**
  - EN: No reverb channels configured.\n\nSet the number of Reverb Channels in System Config.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.algorithm`

- **`irGpuActive`**
  - EN: GPU: {device} (+{ms} ms wet)
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`irGpuFallback`**
  - EN: GPU unavailable - using CPU: {error}
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.dialogs`

- **`export`**
  - EN: Export Reverb Configuration
  - JA: リバーブ設定をエクスポート
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Reverb Configuration
  - JA: リバーブ設定をインポート
  - [ ] OK    Fix: 

## `reverbs.help`

- **`algoCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - JA: 3バンド減衰用の高域クロスオーバー周波数（1 - 10 kHz）。
  - [ ] OK    Fix: 

- **`algoCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - JA: 3バンド減衰用の低域クロスオーバー周波数（50 - 500 Hz）。
  - [ ] OK    Fix: 

- **`algoDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 100%).
  - JA: エコー密度を制御する拡散量（0 - 100%）。
  - [ ] OK    Fix: 

- **`algoFDN`**
  - EN: Select FDN (Feedback Delay Network) reverb algorithm.
  - JA: FDN（Feedback Delay Network）リバーブアルゴリズムを選択。
  - [ ] OK    Fix: 

- **`algoFDNGpu`**
  - EN: Run the FDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - JA: FDNリバーブをGPUで実行します（ウェット信号のみ約20 ms追加）。GPUが利用できない場合は自動的にCPUに切り替わります。
  - [ ] OK    Fix: 

- **`algoFDNSize`**
  - EN: FDN delay line size multiplier (0.5 - 2.0x).
  - JA: FDN ディレイライン長の乗数（0.5 - 2.0x）。
  - [ ] OK    Fix: 

- **`algoIR`**
  - EN: Select IR (Impulse Response convolution) reverb algorithm.
  - JA: IR（インパルス応答畳み込み）リバーブアルゴリズムを選択。
  - [ ] OK    Fix: 

- **`algoIRFile`**
  - EN: Select or import an impulse response file for convolution.
  - JA: 畳み込み用のインパルス応答ファイルを選択またはインポート。
  - [ ] OK    Fix: 

- **`algoIRGpu`**
  - EN: Run the IR convolution on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - JA: IRコンボリューションをGPUで実行します（ウェット信号のみ約20 ms追加）。GPUが利用できない場合は自動的にCPUに切り替わります。
  - [ ] OK    Fix: 

- **`algoIRLength`**
  - EN: Maximum impulse response length (0.1 - 6.0 seconds).
  - JA: インパルス応答の最大長（0.1 - 6.0秒）。
  - [ ] OK    Fix: 

- **`algoIRTrim`**
  - EN: Trim the start of the impulse response (0 - 100 ms).
  - JA: インパルス応答の先頭をトリム（0 - 100 ms）。
  - [ ] OK    Fix: 

- **`algoPerNode`**
  - EN: Use a separate IR for each reverb node, or share one IR.
  - JA: リバーブノードごとに別々のIRを使用、または1つのIRを共有。
  - [ ] OK    Fix: 

- **`algoRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - JA: リバーブ減衰時間 RT60（0.2 - 8.0秒）。
  - [ ] OK    Fix: 

- **`algoRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - JA: 高域 RT60 乗数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`algoRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - JA: 低域 RT60 乗数（0.1 - 9.0x）。
  - [ ] OK    Fix: 

- **`algoSDN`**
  - EN: Select SDN (Scattering Delay Network) reverb algorithm.
  - JA: SDN（Scattering Delay Network）リバーブアルゴリズムを選択。
  - [ ] OK    Fix: 

- **`algoSDNGpu`**
  - EN: Run the SDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - JA: SDNリバーブをGPUで実行します（ウェット信号のみ約20 ms追加）。GPUが利用できない場合は自動的にCPUに切り替わります。
  - [ ] OK    Fix: 

- **`algoSDNScale`**
  - EN: SDN inter-node delay scale factor (0.5 - 4.0x).
  - JA: SDN ノード間遅延スケールファクター（0.5 - 4.0x）。
  - [ ] OK    Fix: 

- **`algoWetLevel`**
  - EN: Wet/dry mix level for reverb output (-60 to +12 dB).
  - JA: リバーブ出力のウェット/ドライミックスレベル（-60～+12 dB）。
  - [ ] OK    Fix: 

- **`angleOff`**
  - EN: Angle at which no amplification occurs (0-179 degrees).
  - JA: 増幅が行われない角度（0-179度）。
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Angle at which amplification starts (1-180 degrees).
  - JA: 増幅が開始する角度（1-180度）。
  - [ ] OK    Fix: 

- **`applyToAllNodes`**
  - EN: When ON, parameter edits are applied to every reverb node at once; when OFF, only the selected node. Runtime only - only future edits propagate.
  - JA: オンの場合、パラメーターの変更がすべてのリバーブノードに同時に適用されます。オフの場合は選択中のノードのみに適用されます。実行時のみ有効で、以降の変更のみが反映されます。
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Reverb channel attenuation (-92 to 0 dB).
  - JA: リバーブチャンネルの減衰（-92～0 dB）。
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Reverb Channel Number and Selection.
  - JA: リバーブチャンネル番号と選択。
  - [ ] OK    Fix: 

- **`commonAtten`**
  - EN: Common attenuation percentage (0-100%).
  - JA: 共通減衰のパーセンテージ（0-100%）。
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - JA: 座標表示モード：デカルト座標（X/Y/Z）、円筒座標（半径/方位角/高さ）、または球座標（半径/方位角/仰角）。
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Reverb delay/latency compensation (-100 to +100 ms).
  - JA: リバーブの遅延/レイテンシー補正（-100～+100 ms）。
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Distance attenuation for reverb return (-6.0 to 0.0 dB/m).
  - JA: Reverb ReturnのDistance attenuation（-6.0～0.0 dB/m）。
  - [ ] OK    Fix: 

- **`distanceAttenEnable`**
  - EN: Distance attenuation percentage (0-200%).
  - JA: Distance attenuationのパーセンテージ（0-200%）。
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle pre-EQ Band {band} on/off. When off the band is bypassed.
  - JA: プリEQバンド{band}のオン/オフ切り替え。
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this reverb.
  - JA: このリバーブのEQ処理を有効または無効にする。
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all pre-EQ bands to their default values.
  - JA: 長押しで全プリEQバンドをデフォルトにリセットします。
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Pre-EQ Band {band} frequency (20 Hz - 20 kHz).
  - JA: プリEQバンド{band}の周波数 (20 Hz - 20 kHz)。
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Pre-EQ Band {band} gain (-24 to +24 dB).
  - JA: プリEQバンド{band}のゲイン (-24〜+24 dB)。
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Pre-EQ Band {band} Q factor (0.1 - 20.0).
  - JA: プリEQバンド{band}のQ値 (0.1 - 20.0)。
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset pre-EQ Band {band} to its default values.
  - JA: 長押しでプリEQバンド{band}をデフォルトにリセットします。
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Pre-EQ Band {band} filter shape.
  - JA: プリEQバンド{band}のフィルター形状。
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Reverb Configuration to file (with file explorer window).
  - JA: ファイルにリバーブ設定をエクスポート（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: High frequency loss per meter (-6.0 to 0.0 dB/m).
  - JA: メートルあたりの高周波損失（-6.0～0.0 dB/m）。
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Reverb Configuration from file (with file explorer window).
  - JA: ファイルからリバーブ設定をインポート（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide All Reverb Channels on the Map.
  - JA: マップ上のすべてのReverb Channelsを表示または非表示にする。
  - [ ] OK    Fix: 

- **`miniLatencyTooltip`**
  - EN: Allow or exclude this reverb feed from Minimal Latency processing.
  - JA: このリバーブフィードをMinimal Latency処理に含めるか除外します。
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Toggle mute for this output channel's reverb return.
  - JA: この出力チャンネルのリバーブリターンのミュートを切り替えます。
  - [ ] OK    Fix: 

- **`muteMacros`**
  - EN: Quick mute operations for output channels.
  - JA: 出力チャンネルのクイックミュート操作。
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Reverb Channel Name (editable).
  - JA: 表示されるリバーブチャンネル名（編集可能）。
  - [ ] OK    Fix: 

- **`orientation`**
  - EN: Reverb orientation angle (-179 to +180 degrees).
  - JA: リバーブの向き角度（-179～+180度）。
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Vertical orientation of reverb (-90 to +90 degrees).
  - JA: リバーブの垂直方向（-90～+90度）。
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Reverb virtual source {name} ({unit}).
  - JA: リバーブ仮想音源の{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Reverb virtual source {name} ({unit}).
  - JA: リバーブ仮想音源の{name}（{unit}）。
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Reverb virtual source {name} ({unit}).
  - JA: リバーブ仮想音源の{name}（{unit}）。
  - [ ] OK    Fix: 

- **`postEqBandToggle`**
  - EN: Toggle post-EQ Band {band} on/off. When off the band is bypassed.
  - JA: ポストEQバンド{band}のオン/オフ切り替え。
  - [ ] OK    Fix: 

- **`postEqEnable`**
  - EN: Enable or disable post-processing EQ.
  - JA: ポストプロセッシングEQを有効または無効にする。
  - [ ] OK    Fix: 

- **`postEqFlatten`**
  - EN: Long press to reset all post-EQ bands to their default values.
  - JA: 長押しで全ポストEQバンドをデフォルトにリセットします。
  - [ ] OK    Fix: 

- **`postEqFreq`**
  - EN: Post-EQ Band {band} frequency (20 Hz - 20 kHz).
  - JA: ポストEQ バンド {band} の周波数（20 Hz - 20 kHz）。
  - [ ] OK    Fix: 

- **`postEqGain`**
  - EN: Post-EQ Band {band} gain (-24 to +24 dB).
  - JA: ポストEQ バンド {band} のゲイン（-24～+24 dB）。
  - [ ] OK    Fix: 

- **`postEqQ`**
  - EN: Post-EQ Band {band} Q factor (0.1 - 20.0).
  - JA: ポストEQ バンド {band} のQ値（0.1 - 20.0）。
  - [ ] OK    Fix: 

- **`postEqResetBand`**
  - EN: Long press to reset post-EQ Band {band} to its default values.
  - JA: 長押しでポストEQバンド{band}をデフォルトにリセットします。
  - [ ] OK    Fix: 

- **`postEqShape`**
  - EN: Post-EQ Band {band} filter shape.
  - JA: ポストEQ バンド {band} のフィルター形状。
  - [ ] OK    Fix: 

- **`postExpAttack`**
  - EN: Post-expander attack time (0.1 - 50 ms).
  - JA: ポストエキスパンダーのアタック時間（0.1 - 50 ms）。
  - [ ] OK    Fix: 

- **`postExpBypass`**
  - EN: Bypass or enable the post-expander on reverb returns.
  - JA: リバーブリターンのポストエキスパンダーをバイパスまたは有効にする。
  - [ ] OK    Fix: 

- **`postExpRatio`**
  - EN: Post-expander ratio (1:1 to 1:8).
  - JA: ポストエキスパンダーのレシオ（1:1～1:8）。
  - [ ] OK    Fix: 

- **`postExpRelease`**
  - EN: Post-expander release time (50 - 2000 ms).
  - JA: ポストエキスパンダーのリリース時間（50 - 2000 ms）。
  - [ ] OK    Fix: 

- **`postExpThreshold`**
  - EN: Post-expander threshold (-80 to -10 dB).
  - JA: ポストエキスパンダーのスレッショルド（-80～-10 dB）。
  - [ ] OK    Fix: 

- **`preCompAttack`**
  - EN: Pre-compressor attack time (0.1 - 100 ms).
  - JA: プリコンプレッサーのアタック時間（0.1 - 100 ms）。
  - [ ] OK    Fix: 

- **`preCompBypass`**
  - EN: Bypass or enable the pre-compressor on reverb feeds.
  - JA: リバーブフィードのプリコンプレッサーをバイパスまたは有効にする。
  - [ ] OK    Fix: 

- **`preCompRatio`**
  - EN: Pre-compressor ratio (1:1 to 20:1).
  - JA: プリコンプレッサーのレシオ（1:1～20:1）。
  - [ ] OK    Fix: 

- **`preCompRelease`**
  - EN: Pre-compressor release time (10 - 1000 ms).
  - JA: プリコンプレッサーのリリース時間（10 - 1000 ms）。
  - [ ] OK    Fix: 

- **`preCompThreshold`**
  - EN: Pre-compressor threshold (-60 to 0 dB).
  - JA: プリコンプレッサーのスレッショルド（-60～0 dB）。
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Reverb Configuration from backup file.
  - JA: バックアップファイルからリバーブ設定を再読み込み。
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Reverb Configuration from file.
  - JA: ファイルからリバーブ設定を再読み込み。
  - [ ] OK    Fix: 

- **`returnOffset1`**
  - EN: Reverb return offset {name} ({unit}).
  - JA: リバーブリターンオフセット{name}（{unit}）。
  - [ ] OK    Fix: 

- **`returnOffset2`**
  - EN: Reverb return offset {name} ({unit}).
  - JA: リバーブリターンオフセット{name}（{unit}）。
  - [ ] OK    Fix: 

- **`returnOffset3`**
  - EN: Reverb return offset {name} ({unit}).
  - JA: リバーブリターンオフセット{name}（{unit}）。
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Reverb Configuration to file (with backup).
  - JA: リバーブ設定をファイルに保存（バックアップ付き）。
  - [ ] OK    Fix: 

## `reverbs.messages`

- **`backupLoaded`**
  - EN: Reverb configuration loaded from backup.
  - JA: バックアップからリバーブ設定を読み込みました。
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Reverb configuration exported.
  - JA: リバーブ設定をエクスポートしました。
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Reverb configuration imported.
  - JA: リバーブ設定をインポートしました。
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Reverb configuration loaded.
  - JA: リバーブ設定を読み込みました。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Reverb configuration saved.
  - JA: リバーブ設定を保存しました。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - JA: エラー: {error}
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - JA: まずSystem Configでプロジェクトフォルダを選択してください。
  - [ ] OK    Fix: 

## `sampler`

- **`exportFailed`**
  - EN: The sampler config could not be written to {path}.
  - JA: サンプラー設定を {path} に書き込めませんでした。
  - [ ] OK    Fix: 

- **`guide`**
  - EN: Select a cell on the grid to edit its properties.\nDouble-click to load a sample.\nUse Ctrl+Click to assign cells to the active set.
  - JA: グリッド上のセルを選択してプロパティを編集します。\nダブルクリックでサンプルをロード。\nCtrl+クリックでセルをアクティブセットに割り当て。
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project's samples folder.
  - JA: {file} をプロジェクトの samples フォルダーにコピーできませんでした。
  - [ ] OK    Fix: 

- **`placeholder`**
  - EN: Sampler — coming soon
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabSetCueCreated`**
  - EN: QLab cue created: Input {channel} set "{name}"
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `sampler.grid`

- **`help`**
  - EN: Click = select\nShift = multi\nCtrl = set toggle\nDblClick = load
  - JA: クリック=選択 | Shift=複数 | Ctrl=セット切替 | ダブルクリック=読込
  - [ ] OK    Fix: 

## `sampler.messages`

- **`previewNotHeard`**
  - EN: Nothing would be heard: start processing or the binaural renderer first.
  - JA: 何も聞こえません。先に処理またはバイノーラルレンダラーを開始してください。
  - [ ] OK    Fix: 

## `sampler.tooltips`

- **`addSet`**
  - EN: Create a new set. If cells are selected they will be assigned to it.
  - JA: 新しいセットを作成。セルが選択されている場合、それらが割り当てられます。
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Cell attenuation in dB (0 = no attenuation, -60 = silent)
  - JA: セルの減衰（dB、0=減衰なし、-60=無音）
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Remove the sample from the selected cell (long press)
  - JA: 選択したセルからサンプルを削除（長押し）
  - [ ] OK    Fix: 

- **`copy`**
  - EN: Copy selected cell or active set to clipboard
  - JA: 選択したセルまたはアクティブなセットをクリップボードにコピー
  - [ ] OK    Fix: 

- **`deleteSet`**
  - EN: Delete the active set (long press)
  - JA: アクティブなセットを削除（長押し）
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export sampler configuration to file
  - JA: サンプラー設定をファイルにエクスポート
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import sampler configuration from file
  - JA: サンプラー設定をファイルからインポート
  - [ ] OK    Fix: 

- **`inOut`**
  - EN: Set the In/Out time range in milliseconds. Drag between thumbs to shift both.
  - JA: イン/アウト時間範囲をミリ秒で設定。サムの間をドラッグして両方を移動。
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load a sample file into the selected cell
  - JA: 選択したセルにサンプルファイルをロード
  - [ ] OK    Fix: 

- **`offset`**
  - EN: Offset position in meters (X, Y, Z) relative to the set position
  - JA: セット位置に対するメートル単位の位置オフセット（X、Y、Z）
  - [ ] OK    Fix: 

- **`paste`**
  - EN: Paste clipboard data to selected cell or active set
  - JA: クリップボードのデータを選択したセルまたはアクティブなセットに貼り付け
  - [ ] OK    Fix: 

- **`playMode`**
  - EN: Toggle between Sequential and Round-Robin playback
  - JA: シーケンシャルとラウンドロビン再生を切り替え
  - [ ] OK    Fix: 

- **`pressCurve`**
  - EN: Pressure response curve (0 = concave, 0.5 = linear, 1 = convex)
  - JA: 圧力応答カーブ（0=凹、0.5=線形、1=凸）
  - [ ] OK    Fix: 

- **`pressDir`**
  - EN: Toggle pressure direction: + = more pressure increases, - = decreases
  - JA: 圧力方向を切り替え: + = 圧力増加で増加、- = 減少
  - [ ] OK    Fix: 

- **`pressHF`**
  - EN: Map finger pressure to high-frequency shelf attenuation
  - JA: 指の圧力をハイシェルフ減衰にマップ
  - [ ] OK    Fix: 

- **`pressHeight`**
  - EN: Map finger pressure to vertical position (Z)
  - JA: 指の圧力を垂直位置（Z）にマップ
  - [ ] OK    Fix: 

- **`pressLevel`**
  - EN: Map finger pressure to output level
  - JA: 指の圧力を出力レベルにマップ
  - [ ] OK    Fix: 

- **`pressXY`**
  - EN: Map finger pressure to XY position movement
  - JA: 指の圧力をXY位置移動にマップ
  - [ ] OK    Fix: 

- **`pressXYScale`**
  - EN: Sensitivity: how far the source moves per pressure step
  - JA: 感度: 圧力ステップごとにソースが移動する距離
  - [ ] OK    Fix: 

- **`preview`**
  - EN: Preview the loaded sample
  - JA: ロードされたサンプルをプレビュー
  - [ ] OK    Fix: 

- **`renameSet`**
  - EN: Rename the active set
  - JA: アクティブなセットの名前を変更
  - [ ] OK    Fix: 

- **`setLevel`**
  - EN: Set output level in dB (0 = unity, -60 = silent)
  - JA: 出力レベルをdBで設定（0=ユニティ、-60=無音）
  - [ ] OK    Fix: 

- **`setPos`**
  - EN: Set base position in meters (X, Y, Z)
  - JA: ベース位置をメートル単位で設定（X、Y、Z）
  - [ ] OK    Fix: 

## `setAllInputs`

- **`warning`**
  - EN: Changes will apply to ALL inputs
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshot`

- **`godotNothingInScope`**
  - EN: Go.dot export: no parameters in scope
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`godotWriting`**
  - EN: Writing {count} parameters to Go.dot as one cue...
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportDone`**
  - EN: QLab export complete: {count} cues created
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportFailed`**
  - EN: QLab export failed for {targets}: no reply. The cues may be there without their group.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportStarted`**
  - EN: Writing {count} cues to QLab...
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabMemoText`**
  - EN: Run either of the following cues to recall or update this snapshot
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabNoTarget`**
  - EN: No QLab target configured
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope`

- **`clearSelectionTooltip`**
  - EN: Clear the snapshot selection: this grid, as it is now, becomes the scope of the next snapshot you store.
  - JA: スナップショットの選択を解除します。このグリッドが現在の状態のまま、次に保存するスナップショットのフィルターになります。
  - [ ] OK    Fix: 

- **`noEffectChannels`**
  - EN: This session has no effect channels.
  - JA: このセッションにはエフェクトチャンネルがありません。
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueBothTooltip`**
  - EN: Also create a QLab cue and a Go.dot cue to load this snapshot via OSC
  - JA: このスナップショットをOSCで読み込むQLabキューとGo.dotキューも作成する
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueGoDotTooltip`**
  - EN: Also create a Go.dot cue to load this snapshot via OSC
  - JA: このスナップショットをOSCで読み込むGo.dotキューも作成する
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueTooltip`**
  - EN: Also create a QLab cue to load this snapshot via OSC
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`writeToBothTooltip`**
  - EN: Save the snapshot, then write its scope to QLab and, as one cue, to Go.dot
  - JA: スナップショットを保存し、そのスコープをQLabに、また1つのキューとしてGo.dotに書き出す
  - [ ] OK    Fix: 

- **`writeToGoDotTooltip`**
  - EN: Save the snapshot, then write its scope to Go.dot as one cue
  - JA: スナップショットを保存し、そのスコープを1つのキューとしてGo.dotに書き出す
  - [ ] OK    Fix: 

- **`writeToQLabTooltip`**
  - EN: Export scope to QLab instead of saving to file
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope.buttons`

- **`updateSnapshotScopeTooltip`**
  - EN: Write the edited scope into the selected snapshot without re-saving its values. For 'When Saving' snapshots, stored values outside the new scope are removed (backup created first).
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope.midi`

- **`conflict`**
  - EN: Used by '{name}' (ch {ch}, note {note}) — pick another note to save.
  - JA: 「{name}」が使用中（チャンネル {ch}、ノート {note}）— 保存するには別のノートを選んでください。
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: A note-on above velocity 64 on this channel and note recalls this snapshot. Note-offs and softer notes are ignored. Choose the MIDI input in Audio Interface ▸ Device Settings.
  - JA: このチャンネルとノートでベロシティが 64 を超えるノートオンを受けると、このスナップショットを呼び出します。ノートオフとそれより弱いノートは無視されます。MIDI 入力は Audio Interface ▸ Device Settings で選択してください。
  - [ ] OK    Fix: 

## `snapshotScope.templates`

- **`deleteTooltip`**
  - EN: Delete the selected template
  - JA: 選択したテンプレートを削除
  - [ ] OK    Fix: 

- **`errorTitle`**
  - EN: Scope Template Error
  - JA: スコープテンプレートのエラー
  - [ ] OK    Fix: 

- **`overwriteWarning`**
  - EN: A template with this name already exists — it will be overwritten.
  - JA: この名前のテンプレートは既に存在します — 上書きされます。
  - [ ] OK    Fix: 

- **`reloadTooltip`**
  - EN: Replace the grid with the selected template (apply mode is not changed)
  - JA: 選択したテンプレートでグリッドを置き換えます（適用モードは変わりません）
  - [ ] OK    Fix: 

- **`storeMessage`**
  - EN: Enter a name for this scope template:
  - JA: このスコープテンプレートの名前を入力してください：
  - [ ] OK    Fix: 

- **`storeTitle`**
  - EN: Store Scope Template
  - JA: スコープテンプレートを保存
  - [ ] OK    Fix: 

- **`storeTooltip`**
  - EN: Save the current grid as a new template
  - JA: 現在のグリッドを新しいテンプレートとして保存
  - [ ] OK    Fix: 

- **`updateTooltip`**
  - EN: Overwrite the selected template with the current grid
  - JA: 選択したテンプレートを現在のグリッドで上書き
  - [ ] OK    Fix: 

## `systemConfig.binauralSofa`

- **`noProject`**
  - EN: Open a project first to import SOFA files
  - JA: SOFAファイルをインポートするには、先にプロジェクトを開いてください
  - [ ] OK    Fix: 

## `systemConfig.channelList`

- **`deleteConfirm`**
  - EN: Remove
  - JA: 削除
  - [ ] OK    Fix: 

- **`deleteMessage`**
  - EN: Remove input channel {number}? Its settings are discarded. On a fresh session the remaining channels renumber to follow the display order; once the session is in use its number is retired as a gap and the others keep theirs, so the patch, snapshots, QLab cues and DAW plug-in mappings stay valid.
  - JA: 入力チャンネル {number} を削除しますか？設定は破棄されます。新規セッションでは残りのチャンネルが表示順に振り直されます。セッションが使用状態になると、その番号は欠番として保持され、他のチャンネルは番号を保つため、パッチ、スナップショット、QLabキュー、DAWの割り当ては有効のままです。
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Input Channel
  - JA: 入力チャンネルを削除
  - [ ] OK    Fix: 

- **`dragHint`**
  - EN: Drag a channel to change the order.
  - JA: チャンネルをドラッグして順番を変更。
  - [ ] OK    Fix: 

- **`dragHintFresh`**
  - EN: Fresh session: this order becomes the channel numbering, and the patch is laid out to match it. Arrange stereo and mono channels now, before anything is saved or patched.
  - JA: 新規セッション: この並び順がチャンネル番号になり、パッチもそれに合わせて配置されます。保存やパッチの前に、ステレオとモノラルのチャンネルを今配置してください。
  - [ ] OK    Fix: 

- **`dragHintInUse`**
  - EN: Session in use: numbers are permanent. Reordering changes only what you see — each channel keeps its hardware inputs, and snapshots, cues and remotes keep pointing at the same channel. The patch matrix will no longer read as a straight diagonal.
  - JA: 使用中のセッション: 番号は固定です。並べ替えは表示だけを変えます — 各チャンネルはハードウェア入力を保持し、スナップショット、キュー、リモートは同じチャンネルを指し続けます。パッチマトリクスは対角線ではなくなります。
  - [ ] OK    Fix: 

- **`fromFile`**
  - EN: From file...
  - JA: ファイルから...
  - [ ] OK    Fix: 

- **`fromFileHelp`**
  - EN: Adopt the channel numbers or order from a saved system or input config, without loading anything else.
  - JA: 保存済みのシステムまたは入力設定から、他は何も読み込まずにチャンネル番号または順序だけを取り込みます。
  - [ ] OK    Fix: 

- **`fromFileTitle`**
  - EN: Take the channel list from a saved config
  - JA: 保存済み設定からチャンネルリストを取り込む
  - [ ] OK    Fix: 

- **`mono`**
  - EN: Mono
  - JA: モノラル
  - [ ] OK    Fix: 

- **`status`**
  - EN: {mono} mono + {stereo} stereo
  - JA: モノラル {mono} + ステレオ {stereo}
  - [ ] OK    Fix: 

- **`stereo`**
  - EN: Stereo
  - JA: ステレオ
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Input Channels
  - JA: 入力チャンネルの並べ替え
  - [ ] OK    Fix: 

## `systemConfig.dialogs`

- **`channelIdentity.alreadyMatches`**
  - EN: The channel list already matches {file}.
  - JA: チャンネルリストは既に {file} と一致しています。
  - [ ] OK    Fix: 

- **`channelIdentity.cancelled`**
  - EN: Load cancelled: channel list not reconciled.
  - JA: 読み込みをキャンセル: チャンネルリストは調整されていません。
  - [ ] OK    Fix: 

- **`channelIdentity.conflictOnly`**
  - EN: The lists conflict, so nothing can be adopted safely. Loading this file would do the following:
  - JA: リストが衝突しているため、安全に取り込めるものはありません。このファイルを読み込むと次のようになります:
  - [ ] OK    Fix: 

- **`channelIdentity.fixFailed`**
  - EN: Could not reconcile the channel list: {error}
  - JA: チャンネルリストを調整できませんでした: {error}
  - [ ] OK    Fix: 

- **`channelIdentity.fixed`**
  - EN: Channel list now matches {file}.
  - JA: チャンネルリストは {file} と一致しました。
  - [ ] OK    Fix: 

- **`channelIdentity.intro`**
  - EN: {file} describes a different channel list than this session.
  - JA: {file} はこのセッションとは異なるチャンネルリストを記述しています。
  - [ ] OK    Fix: 

- **`channelIdentity.lineAdded`**
  - EN:   #{number} ({type}) is created with default settings
  - JA:   #{number}（{type}）が既定設定で作成されます
  - [ ] OK    Fix: 

- **`channelIdentity.lineAddedFromFile`**
  - EN:   #{number} ({type}) comes back with the settings of the file
  - JA:   #{number}（{type}）がファイルの設定で戻ります
  - [ ] OK    Fix: 

- **`channelIdentity.lineMore`**
  - EN:   ... and {n} more
  - JA:   ... 他 {n} 件
  - [ ] OK    Fix: 

- **`channelIdentity.linePatch`**
  - EN:   {channel}: saved on hardware input(s) {file}, now on {live}
  - JA:   {channel}: 保存時は入力 {file}、現在は {live}
  - [ ] OK    Fix: 

- **`channelIdentity.lineRemoved`**
  - EN:   {channel} is removed with its settings
  - JA:   {channel} は設定ごと削除されます
  - [ ] OK    Fix: 

- **`channelIdentity.lineRetyped`**
  - EN:   {channel} becomes {newType} and keeps its current settings
  - JA:   {channel} は {newType} になり、現在の設定を保持します
  - [ ] OK    Fix: 

- **`channelIdentity.lineRowsCross`**
  - EN:   hardware inputs stay with their row position, so every moved channel gets another channel's inputs
  - JA:   ハードウェア入力は行位置に留まるため、移動した各チャンネルは別のチャンネルの入力を受け取ります
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnyway`**
  - EN: Load anyway applies the file's list by channel NUMBER:
  - JA: そのまま読み込むと、ファイルのリストがチャンネル番号で適用されます:
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnywayButton`**
  - EN: Load anyway
  - JA: そのまま読み込む
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentity`**
  - EN: {file} was saved by an older version and carries only a channel count ({count}); this session has {liveCount}. The current channel list is kept and the file's hardware patch is applied by row position; {delta}.
  - JA: {file} は古いバージョンで保存され、チャンネル数（{count}）しか含みません。このセッションは {liveCount} です。現在のリストは保持され、ファイルのパッチは行位置で適用されます; {delta}。
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityAppend`**
  - EN: {n} mono channel(s) are appended
  - JA: モノラル {n} チャンネルが追加されます
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityKeep`**
  - EN: no channel is added or removed
  - JA: チャンネルの追加・削除はありません
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityRemove`**
  - EN: the {n} highest-numbered channel(s) are removed: {channels}
  - JA: 番号の大きい {n} チャンネルが削除されます: {channels}
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityShort`**
  - EN: {file} carries no channel list to adopt (saved by an older version).
  - JA: {file} には取り込めるチャンネルリストがありません（古いバージョン）。
  - [ ] OK    Fix: 

- **`channelIdentity.notAConfig`**
  - EN: {file} is not a system or input config file.
  - JA: {file} はシステムまたは入力の設定ファイルではありません。
  - [ ] OK    Fix: 

- **`channelIdentity.notUndoable`**
  - EN: None of this can be undone, and it clears the undo history of every tab.
  - JA: これらは元に戻せず、すべてのタブのアンドゥ履歴を消去します。
  - [ ] OK    Fix: 

- **`channelIdentity.pairAdvice`**
  - EN: This happens when one of the two was stored on its own. Load anyway, check the channels, then store the complete config to bring the two back in step. Do not store before the show is loaded: that would replace it.
  - JA: これはどちらか一方だけが保存されたときに起こります。「そのまま読み込む」を選び、チャンネルを確認してから完全な設定を保存し、両者を揃えてください。ショーを読み込む前に保存しないでください。ショーが置き換えられてしまいます。
  - [ ] OK    Fix: 

- **`channelIdentity.pairLine`**
  - EN:   {channel} becomes #{newNumber}
  - JA:   {channel} → #{newNumber}
  - [ ] OK    Fix: 

- **`channelIdentity.pairMismatch`**
  - EN: system.xml and inputs.xml in this project disagree about the channel list. system.xml decides the numbers, types and hardware patch; inputs.xml then decides settings, types and order:
  - JA: このプロジェクトの system.xml と inputs.xml はチャンネルリストについて一致していません。system.xml が番号、種類、パッチを決め、次に inputs.xml が設定、種類、順序を決めます:
  - [ ] OK    Fix: 

- **`channelIdentity.patchOnly`**
  - EN: Same channel list, but it was saved under a different patching:
  - JA: 同じチャンネルリストですが、異なるパッチで保存されています:
  - [ ] OK    Fix: 

- **`channelIdentity.proceed`**
  - EN: Proceed
  - JA: 続行
  - [ ] OK    Fix: 

- **`channelIdentity.rearrangeFirst`**
  - EN: Rearrange first
  - JA: 先に並べ替える
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOffer`**
  - EN: The arrangement matches position by position — the same mono and stereo channels in the same places — but the channel numbers differ.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs, and is renumbered to the file's number for that position:
  - JA: 配置は位置ごとに一致していますが、チャンネル番号が異なります。\n\nファイルの番号を取り込む: 各チャンネルは位置、設定、ハードウェア入力を保持し、その位置に対するファイルの番号に振り直されます:
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOfferHw`**
  - EN: Matched by hardware input, these channels appear to be the same ones under different numbers.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs; only its number changes, so snapshots, cues and OSC that use the file's numbers reach the right channels:
  - JA: ハードウェア入力による照合では、これらは同じチャンネルが別の番号になっているようです。\n\nファイルの番号を取り込む: 各チャンネルは位置、設定、ハードウェア入力を保持し、番号だけが変わります:
  - [ ] OK    Fix: 

- **`channelIdentity.reorderOffer`**
  - EN: The same channels are in a different order.\n\nRearrange first: the channels are moved to the file's order and keep their numbers, settings and hardware inputs.
  - JA: 同じチャンネルが異なる順序になっています。\n\n先に並べ替える: チャンネルをファイルの順序に移動し、番号、設定、ハードウェア入力は保持されます。
  - [ ] OK    Fix: 

- **`channelIdentity.stillDiffers`**
  - EN: The channel list still differs from {file} after reconciling; load cancelled.
  - JA: 調整後もチャンネルリストは {file} と異なります。読み込みをキャンセルしました。
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbers`**
  - EN: Take the file's numbers
  - JA: ファイルの番号を取り込む
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbersHw`**
  - EN: Take the file's numbers (by hardware input)
  - JA: ファイルの番号を取り込む（ハードウェア入力で照合）
  - [ ] OK    Fix: 

- **`channelIdentity.title`**
  - EN: Channel list differs from the file
  - JA: チャンネルリストがファイルと異なります
  - [ ] OK    Fix: 

- **`copyShowFiles.copy`**
  - EN: Copy them
  - JA: コピーする
  - [ ] OK    Fix: 

- **`copyShowFiles.leave`**
  - EN: Leave them
  - JA: コピーしない
  - [ ] OK    Fix: 

- **`copyShowFiles.message`**
  - EN: The show uses files that are kept in its project folder: impulse responses, samples, SOFA files and snapshots. The new folder has none of them.\n\n{count} files, {size}, in:\n{from}\n\nLeft behind, the convolution reverb goes silent as soon as the folder is changed, and samples and snapshots are not found.
  - JA: このショーは、プロジェクトフォルダーにあるファイル（インパルス応答、サンプル、SOFA ファイル、スナップショット）を使用しています。新しいフォルダーにはどれもありません。\n\n{count} 個、{size}、場所：\n{from}\n\nコピーしないと、フォルダーを変更した時点でコンボリューションリバーブは無音になり、サンプルとスナップショットは見つからなくなります。
  - [ ] OK    Fix: 

- **`copyShowFiles.title`**
  - EN: Copy the show's files too?
  - JA: ショーのファイルもコピーしますか？
  - [ ] OK    Fix: 

- **`exportSystemConfig`**
  - EN: Export System Configuration
  - JA: システム設定をエクスポート
  - [ ] OK    Fix: 

- **`importSystemConfig`**
  - EN: Import System Configuration
  - JA: システム設定をインポート
  - [ ] OK    Fix: 

- **`reduce`**
  - EN: Reduce
  - JA: 減らす
  - [ ] OK    Fix: 

- **`reduceEffectChannels.message`**
  - EN: Reducing from {current} to {new} effects channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - JA: エフェクトチャンネルを {current} から {new} に減らすと、チャンネル {channels} の設定が削除されます。\n\nこの操作は元に戻せません。
  - [ ] OK    Fix: 

- **`reduceEffectChannels.title`**
  - EN: Reduce Effects Channels?
  - JA: エフェクトチャンネルを減らしますか？
  - [ ] OK    Fix: 

- **`reduceInputChannels.messageList`**
  - EN: The last channel(s) of that type in the display order will be removed, with their settings:\n\n{rows}\n\nOnce the session is in use their numbers are retired and the remaining channels keep theirs, so the patch, snapshots and cues stay valid.\n\nThis cannot be undone, and it clears the undo history of every tab.
  - JA: 表示順でその種類の最後のチャンネルが、設定ごと削除されます:\n\n{rows}\n\nセッション使用後はその番号は欠番となり、他のチャンネルは番号を保持するため、パッチ、スナップショット、キューは有効のままです。\n\nこの操作は元に戻せず、すべてのタブのアンドゥ履歴を消去します。
  - [ ] OK    Fix: 

- **`reduceInputChannels.row`**
  - EN:   {channel}
  - JA:   {channel}
  - [ ] OK    Fix: 

- **`reduceInputChannels.title`**
  - EN: Reduce Input Channels?
  - JA: Input Channelsを減らしますか？
  - [ ] OK    Fix: 

- **`reduceOutputChannels.message`**
  - EN: Reducing from {current} to {new} output channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - JA: {current}から{new}出力チャンネルに減らすと、チャンネル{channels}の設定が削除されます。\n\nこの操作は元に戻せません。
  - [ ] OK    Fix: 

- **`reduceOutputChannels.title`**
  - EN: Reduce Output Channels?
  - JA: Output Channelsを減らしますか？
  - [ ] OK    Fix: 

- **`reduceReverbChannels.message`**
  - EN: Reducing from {current} to {new} reverb channels will remove settings for channels {start} to {end}.\n\nThis cannot be undone.
  - JA: {current}から{new}リバーブチャンネルに減らすと、チャンネル{start}から{end}の設定が削除されます。\n\nこの操作は元に戻せません。
  - [ ] OK    Fix: 

- **`reduceReverbChannels.title`**
  - EN: Reduce Reverb Channels?
  - JA: Reverb Channelsを減らしますか？
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - JA: プロジェクトフォルダを選択
  - [ ] OK    Fix: 

- **`storeOverUnopened.message`**
  - EN: This folder holds a show that has not been opened since the app was started:\n{folder}\n\nStoring now replaces it with what is on the screen. To work on that show, cancel and use Reload Complete Configuration first.\n\nThe files that are replaced are kept in the folder's backups.
  - JA: このフォルダーには、アプリの起動後にまだ開いていないショーがあります：\n{folder}\n\n今保存すると、画面の内容で置き換えられます。そのショーで作業するには、キャンセルして先に「Reload Complete Configuration」を使ってください。\n\n置き換えられたファイルはフォルダーのバックアップに残ります。
  - [ ] OK    Fix: 

- **`storeOverUnopened.replace`**
  - EN: Replace it
  - JA: 置き換える
  - [ ] OK    Fix: 

- **`storeOverUnopened.title`**
  - EN: Replace the show in this folder?
  - JA: このフォルダーのショーを置き換えますか？
  - [ ] OK    Fix: 

## `systemConfig.effectList`

- **`deleteMessage`**
  - EN: Remove effects channel {number} ({name})? Its chain, its settings and the sends into it and from it are discarded. The other channels keep theirs, and once the session is in use also their numbers.
  - JA: エフェクトチャンネル {number}（{name}）を削除しますか？チェーン、設定、入出力のセンドは破棄されます。他のチャンネルはそれぞれのものを保持し、セッションが使用状態になると番号も保持します。
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Effects Channel
  - JA: エフェクトチャンネルを削除
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag effects channels to change their order; select several to move them together. Fresh session: the numbers follow this order. Sends and mutes always stay with their channel.
  - JA: エフェクトチャンネルをドラッグして順番を変更します。複数選択すると一緒に移動できます。新規セッション: 番号はこの順番に従います。センドとミュートは常にそのチャンネルに付いたままです。
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag effects channels to change their order; select several to move them together. Session in use: numbers are permanent, and a new channel gets the next free one wherever you put it. Each channel keeps its chain, its mutes and the sends into it and from it, and snapshots, cues and remotes keep pointing at it.
  - JA: エフェクトチャンネルをドラッグして順番を変更します。複数選択すると一緒に移動できます。使用中のセッション: 番号は固定で、新しいチャンネルはどこに置いても次の空き番号になります。各チャンネルはチェーン、ミュート、入出力のセンドを保持し、スナップショット、キュー、リモートは同じチャンネルを指し続けます。
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} effects channels
  - JA: エフェクトチャンネル {count}
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Effects Channels
  - JA: エフェクトチャンネルを並べ替え
  - [ ] OK    Fix: 

## `systemConfig.help`

- **`algorithm`**
  - EN: Select the rendering algorithm from the menu.
  - JA: メニューからレンダリングアルゴリズムを選択します。
  - [ ] OK    Fix: 

- **`audioPatch`**
  - EN: Opens the Audio Interface and Patching Window.
  - JA: オーディオインターフェースとパッチングウィンドウを開きます。
  - [ ] OK    Fix: 

- **`binauralAdvanced`**
  - EN: Open the listener geometry panel: lateral offset, ear height, head radius, listener angle, and manual head orientation (used when no tracker is active).
  - JA: リスナージオメトリのパネルを開きます：横方向オフセット、耳の高さ、頭部半径、リスナー角度、手動の頭部の向き（トラッカーが無効のときに使用）。
  - [ ] OK    Fix: 

- **`binauralAdvancedClose`**
  - EN: Close the listener geometry panel.
  - JA: リスナージオメトリのパネルを閉じます。
  - [ ] OK    Fix: 

- **`binauralAngle`**
  - EN: Where the listener SITS on a circle around the stage origin (degrees, 0 = the audience side, straight in front of the stage). They always face the origin, so this does not turn the head — it walks the listener around the room, changing the distance to every source. To turn the head, use Head Yaw (or Orientation Y/P/R in the Listener Geometry panel). Yaw is measured from this seat, so changing Orbit also re-aims a head tracker’s zero.
  - JA: バイノーラルリスナーの視点の水平回転（度、0=ステージ正面）。
  - [ ] OK    Fix: 

- **`binauralAtten`**
  - EN: Overall level offset for binaural output (dB).
  - JA: バイノーラル出力の全体レベルオフセット（dB）。
  - [ ] OK    Fix: 

- **`binauralAttitude`**
  - EN: Live head attitude from the active tracker (yaw, pitch, roll in degrees). Shows 'no face tracked' while the webcam does not see you.
  - JA: アクティブなトラッカーからのライブの頭部姿勢（ヨー、ピッチ、ロール、度）。Webカメラがあなたを捉えていない間は「no face tracked」と表示されます。
  - [ ] OK    Fix: 

- **`binauralDelay`**
  - EN: Additional delay for binaural output (milliseconds).
  - JA: バイノーラル出力の追加ディレイ（ミリ秒）。
  - [ ] OK    Fix: 

- **`binauralDistance`**
  - EN: Distance of binaural listener from stage origin (meters).
  - JA: バイノーラルリスナーのステージ原点からの距離（メートル）。
  - [ ] OK    Fix: 

- **`binauralEnable`**
  - EN: Enable or disable the binaural renderer processing.
  - JA: バイノーラルレンダラー処理を有効または無効にします。
  - [ ] OK    Fix: 

- **`binauralHeadRadius`**
  - EN: Head radius for the structural HRTF model (centimeters). Larger heads produce larger interaural time differences.
  - JA: ストラクチュラルHRTFモデルの頭部半径（センチメートル）。頭が大きいほど両耳間時間差が大きくなります。
  - [ ] OK    Fix: 

- **`binauralHeight`**
  - EN: Ear height of the binaural listener (meters). HRTF modes only.
  - JA: バイノーラルリスナーの耳の高さ（メートル）。HRTFモードのみ。
  - [ ] OK    Fix: 

- **`binauralListenerX`**
  - EN: Sideways offset of the binaural listener from the seat Orbit and Distance place them at (meters, positive = to the listener’s right). HRTF modes only.
  - JA: バイノーラルリスナーの横方向オフセット。Orbit と Distance で決まる座席位置からのずれです（メートル、正 = リスナーの右）。HRTFモードのみ。
  - [ ] OK    Fix: 

- **`binauralMode`**
  - EN: Binaural rendering algorithm: ORTF (legacy) virtual microphone pair, Structural HRTF (parametric head model), or SOFA file (measured HRTFs).
  - JA: バイノーラルレンダリングのアルゴリズム：ORTF（レガシー）は仮想マイクペア、ストラクチュラルHRTFはパラメトリックな頭部モデル、SOFAファイルは実測HRTFを使用します。
  - [ ] OK    Fix: 

- **`binauralOrientation`**
  - EN: Manual head orientation offsets from facing the origin: yaw, pitch, roll (degrees). These turn the head on the spot — unlike Orbit, which moves the seat. Ignored while a head tracker is active.
  - JA: 原点を向いた状態からの手動の頭部の向きオフセット：ヨー、ピッチ、ロール（度）。その場で頭を回します — 座席を動かす Orbit とは異なります。ヘッドトラッカーが有効な間は無視されます。
  - [ ] OK    Fix: 

- **`binauralOutput`**
  - EN: Select output channel pair for binaural monitoring. Off disables binaural output.
  - JA: バイノーラルモニタリング用の出力チャンネルペアを選択。Offはバイノーラル出力を無効にします。
  - [ ] OK    Fix: 

- **`binauralSetZero`**
  - EN: Look at the stage center, then click to calibrate the head tracker's zero orientation. Webcam tracking takes a moment to start after selecting it.
  - JA: ステージ中央を見た状態でクリックすると、ヘッドトラッカーのゼロ方向を校正します。Webカメラトラッキングは選択後、開始までしばらく時間がかかります。
  - [ ] OK    Fix: 

- **`binauralSofa`**
  - EN: HRTF set for the SOFA render mode: the built-in SADIE II KU100 or a custom SOFA file stored in the project's sofa folder.
  - JA: SOFAレンダーモード用のHRTFセット：内蔵のSADIE II KU100、またはプロジェクトのsofaフォルダーに保存したカスタムSOFAファイル。
  - [ ] OK    Fix: 

- **`binauralTracker`**
  - EN: Head orientation source: manual (yaw/pitch/roll controls) or a connected head tracker. Tracker attitude bypasses parameter damping for immediate response.
  - JA: 頭の向きのソース：手動（ヨー/ピッチ/ロール操作）または接続したヘッドトラッカー。トラッカーの姿勢はパラメーターのダンピングを介さず、即座に反映されます。
  - [ ] OK    Fix: 

- **`binauralYaw`**
  - EN: Turns the listener’s head on the spot, without moving the seat (degrees, 0 = facing the stage origin, positive = turning right). Mirrors the live tracked yaw and is locked while a head tracker is active. HRTF modes only.
  - JA: 座席を動かさずに、その場でリスナーの頭を回します（度、0 = ステージ原点を向く、正 = 右へ回転）。トラッキング中のヨーを反映し、ヘッドトラッカーが有効な間はロックされます。HRTFモードのみ。
  - [ ] OK    Fix: 

- **`clearSolo`**
  - EN: Clear all input solo states.
  - JA: すべての入力のソロ状態を解除します。
  - [ ] OK    Fix: 

- **`colorScheme`**
  - EN: Select the color scheme: Default (dark gray), Black (pure black for OLED displays), or Light (daytime use).
  - JA: カラースキームを選択：デフォルト（ダークグレー）、ブラック（OLEDディスプレイ用の純粋な黒）、またはライト（日中使用）。
  - [ ] OK    Fix: 

- **`copySystemInfo`**
  - EN: Copy detailed system information to the clipboard for support requests.
  - JA: サポートリクエスト用に詳細なシステム情報をクリップボードにコピー。
  - [ ] OK    Fix: 

- **`diagnosticsToggle`**
  - EN: Long-press to show or hide the diagnostic tools (export logs, open log folder, copy system info, report issue).
  - JA: 長押しで診断ツールの表示/非表示を切り替えます（ログのエクスポート、ログフォルダーを開く、システム情報のコピー、問題の報告）。
  - [ ] OK    Fix: 

- **`dialsAndButtons`**
  - EN: Select the hardware controller for dials and buttons: Stream Deck+.
  - JA: ダイヤルとボタン用のハードウェアコントローラーを選択: Stream Deck+。
  - [ ] OK    Fix: 

- **`domeElevation`**
  - EN: Dome elevation angle: 180 = hemisphere, 360 = full sphere.
  - JA: ドームの仰角：180 = 半球、360 = 完全な球。
  - [ ] OK    Fix: 

- **`editChannels`**
  - EN: Arrange the input channels: drag to interleave mono and stereo channels in any order, or remove a specific channel. On a fresh session the numbers follow the display order; they become permanent once the session is in use — a project loaded, the Inputs or Map tab opened, the patch window opened, a snapshot stored, or external control connected. From then on a channel keeps its number wherever you drag it and a removed number is retired as a gap, so the patch, snapshots, QLab cues and DAW plug-in mappings never break. Locked when DSP is running.
  - JA: 入力チャンネルの並べ替え：ドラッグでモノラルとステレオを自由な順に並べたり、特定のチャンネルを削除できます。新規セッションでは番号は表示順に従います。セッションが使用状態になると番号は固定されます — プロジェクトの読み込み、Inputs または Map タブを開く、パッチウィンドウを開く、スナップショットの保存、外部コントロールの接続。以後、チャンネルはどこに移動しても番号を保ち、削除された番号は欠番として保持されるため、パッチ、スナップショット、QLabキュー、DAWプラグインの割り当ては壊れません。DSP実行中はロックされます。
  - [ ] OK    Fix: 

- **`editEffects`**
  - EN: Arrange the effects channels: drag to change their order, add one anywhere in the list, or remove a specific one. Sends and mutes stay with each channel. Locked when DSP is running.
  - JA: エフェクトチャンネルを並べ替えます: ドラッグで順番を変更、リストの任意の位置に追加、特定のチャンネルを削除できます。センドとミュートは各チャンネルに付いたままです。DSP動作中はロックされます。
  - [ ] OK    Fix: 

- **`editOutputs`**
  - EN: Arrange the outputs: drag to change their order, add one anywhere in the list, or remove a specific one. Mutes and the hardware patch stay with each speaker. Locked when DSP is running.
  - JA: 出力を並べ替えます: ドラッグで順番を変更、リストの任意の位置に追加、特定の出力を削除できます。ミュートとハードウェアパッチは各スピーカーに付いたままです。DSP動作中はロックされます。
  - [ ] OK    Fix: 

- **`exportLogs`**
  - EN: Export diagnostic logs to a zip file for debugging or support.
  - JA: デバッグまたはサポート用に診断ログをzipファイルにエクスポート。
  - [ ] OK    Fix: 

- **`exportSystem`**
  - EN: Export System Configuration to file (with file explorer window).
  - JA: システム設定をファイルにエクスポートします（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`gpuPipelineDepth`**
  - EN: GPU pipeline depth in audio blocks. Adds depth x buffer/sample-rate of constant latency (pre-subtracted from WFS delays) and absorbs GPU stalls of the same length: deeper = immune to desktop/UI hiccups, shallower = lower latency. Applies live. Default 4.
  - JA: オーディオブロック単位のGPUパイプラインの深さ。depth x バッファ/サンプルレートの一定のレイテンシーを追加し（WFS遅延から事前に差し引かれます）、同じ長さのGPUストールを吸収します。深いほどデスクトップ/UIの引っかかりに強く、浅いほど低レイテンシーになります。リアルタイムで適用。デフォルトは4。
  - [ ] OK    Fix: 

- **`haasEffect`**
  - EN: Hass Effect to apply to the system. Will take into account the Latency Compensations (System, Input and Output).
  - JA: システムに適用するハース効果。遅延補正（システム、入力、出力）を考慮します。
  - [ ] OK    Fix: 

- **`importSystem`**
  - EN: Import System Configuration from file (with file explorer window).
  - JA: ファイルからシステム設定をインポートします（ファイルエクスプローラー使用）。
  - [ ] OK    Fix: 

- **`inputChannels`**
  - EN: Number of mono input channels. Raising the count appends channels after the last one; lowering it removes the highest-numbered mono channels. Locked when DSP is running.
  - JA: モノラル入力チャンネル数。増やすと最後のチャンネルの後ろに追加され、減らすと番号が最も大きいモノラルチャンネルから削除されます。DSP実行中はロックされます。
  - [ ] OK    Fix: 

- **`language`**
  - EN: Select the user interface language. Changes take full effect after restarting the application.
  - JA: ユーザーインターフェースの言語を選択します。変更はアプリケーションの再起動後に完全に有効になります。
  - [ ] OK    Fix: 

- **`levelMeter`**
  - EN: Opens the Level Meter Window.
  - JA: レベルメーターウィンドウを開きます。
  - [ ] OK    Fix: 

- **`lightpadSetup`**
  - EN: Display the connected Roli Lightpads and allow for splitting them in 4 smaller pads.
  - JA: 接続されたRoli Lightpadを表示し、4つの小さなパッドに分割できます。
  - [ ] OK    Fix: 

- **`masterLevel`**
  - EN: Master Level (affects all outputs).
  - JA: Master Level（すべての出力に影響）。
  - [ ] OK    Fix: 

- **`openLogFolder`**
  - EN: Open the application's log folder in the system file explorer.
  - JA: アプリケーションのログフォルダーをシステムファイルエクスプローラーで開きます。
  - [ ] OK    Fix: 

- **`originCenter`**
  - EN: Set origin to center of stage volume. Typical for Spherical Dome setups.
  - JA: 原点をステージボリュームの中央に設定します。球形ドーム設定に一般的です。
  - [ ] OK    Fix: 

- **`originCenterGround`**
  - EN: Set origin to center of stage at ground level. Typical for Surround or Cylindrical setups.
  - JA: 原点をステージ中央の地面レベルに設定します。サラウンドまたはシリンドリカル設定に一般的です。
  - [ ] OK    Fix: 

- **`originDepth`**
  - EN: Origin Y offset from stage center (0 = centered, negative = front/downstage).
  - JA: ステージ中心からの原点Yオフセット（0 = 中央、負 = 前方/ダウンステージ）。
  - [ ] OK    Fix: 

- **`originDismissInputs`**
  - EN: Long press to dismiss and keep current input positions.
  - JA: 長押しで現在の入力位置を維持します。
  - [ ] OK    Fix: 

- **`originDismissOutputs`**
  - EN: Long press to dismiss and keep current output positions.
  - JA: 長押しで現在の出力位置を維持します。
  - [ ] OK    Fix: 

- **`originDismissReverbs`**
  - EN: Long press to dismiss and keep current reverb positions.
  - JA: 長押しで現在のリバーブ位置を維持します。
  - [ ] OK    Fix: 

- **`originFront`**
  - EN: Set origin to front center of stage. Typical for frontal stages.
  - JA: 原点をステージ前方中央に設定します。フロンタルステージに一般的です。
  - [ ] OK    Fix: 

- **`originHeight`**
  - EN: Origin Z offset from floor (0 = floor level, positive = above floor).
  - JA: 床からの原点Zオフセット（0 = 床レベル、正 = 床上）。
  - [ ] OK    Fix: 

- **`originShiftInputs`**
  - EN: Long press to shift all input positions by the origin change.
  - JA: 長押しで原点の変更に応じてすべての入力位置をシフトします。
  - [ ] OK    Fix: 

- **`originShiftOutputs`**
  - EN: Long press to shift all output positions by the origin change.
  - JA: 長押しで原点の変更に応じてすべての出力位置をシフトします。
  - [ ] OK    Fix: 

- **`originShiftReverbs`**
  - EN: Long press to shift all reverb positions by the origin change.
  - JA: 長押しで原点の変更に応じてすべてのリバーブ位置をシフトします。
  - [ ] OK    Fix: 

- **`originWidth`**
  - EN: Origin X offset from stage center (0 = centered, negative = left).
  - JA: ステージ中心からの原点Xオフセット（0 = 中央、負 = 左）。
  - [ ] OK    Fix: 

- **`outputChannels`**
  - EN: Number of Output Channels.
  - JA: Output Channels数。
  - [ ] OK    Fix: 

- **`positionControl`**
  - EN: Select the hardware controller for position control: Space Mouse, Joystick, or Game Pad. With a Space Mouse, holding Shift on a stereo input turns twist into the stereo axis and push/pull into the stereo width.
  - JA: 位置コントロール用のハードウェアコントローラーを選択: Space Mouse、ジョイスティック、またはゲームパッド。 Space Mouseでは、ステレオ入力でShiftを押すとツイストがステレオ軸、押す/引くがステレオ幅になります。
  - [ ] OK    Fix: 

- **`processing`**
  - EN: Lock all I/O parameters and start the DSP. Long press to stop the DSP.
  - JA: すべてのI/Oパラメータをロックし、DSPを開始します。長押しでDSPを停止します。
  - [ ] OK    Fix: 

- **`quickLongPress`**
  - EN: Long press duration. Instead of confirmation windows this software uses long presses.
  - JA: 長押しの持続時間。確認ウィンドウの代わりにこのソフトウェアは長押しを使用します。
  - [ ] OK    Fix: 

- **`reloadComplete`**
  - EN: Reload Complete Configuration from files.
  - JA: ファイルから完全な設定を再読込します。
  - [ ] OK    Fix: 

- **`reloadCompleteBackup`**
  - EN: Reload Complete Configuration from backup files.
  - JA: バックアップファイルから完全な設定を再読込します。
  - [ ] OK    Fix: 

- **`reloadSystem`**
  - EN: Reload System Configuration from file.
  - JA: ファイルからシステム設定を再読込します。
  - [ ] OK    Fix: 

- **`reloadSystemBackup`**
  - EN: Reload System Configuration from backup file.
  - JA: バックアップファイルからシステム設定を再読込します。
  - [ ] OK    Fix: 

- **`remoteSetup`**
  - EN: Select the number of pads in the Remote's XY Pads tab.
  - JA: RemoteのXY Padsタブのパッド数を選択します。
  - [ ] OK    Fix: 

- **`reportIssue`**
  - EN: Open the WFS-DIY GitHub issues page in your default browser.
  - JA: WFS-DIYのGitHub Issuesページをデフォルトブラウザーで開きます。
  - [ ] OK    Fix: 

- **`reverbChannels`**
  - EN: Number of Reverb Channels.
  - JA: Reverb Channels数。
  - [ ] OK    Fix: 

- **`sampler`**
  - EN: Enable or disable the Sampler feature for input channels.
  - JA: 入力チャンネルのSampler機能を有効または無効にします。コントローラーを選択: LightpadまたはRemote。
  - [ ] OK    Fix: 

- **`screenReader`**
  - EN: Enable or disable screen reader announcements. When enabled, parameter names and values are announced on hover, and help text is read after a few seconds.
  - JA: スクリーンリーダーのアナウンスを有効または無効にします。有効にすると、パラメータ名と値がホバー時にアナウンスされ、数秒後にヘルプテキストが読み上げられます。
  - [ ] OK    Fix: 

- **`screenRendering`**
  - EN: Accelerated draws the windows on the graphics card. Compatible draws them on the CPU, so a video call that shares a single window (such as Zoom) shows them live, and opens menus inside the window. Compatible uses more CPU: go back to Accelerated for shows. Always Accelerated at launch.
  - JA: Accelerated ではグラフィックカードでウィンドウを描画します。Compatible ではCPUで描画するため、ウィンドウ1つだけを共有するビデオ通話（Zoomなど）でもライブで表示され、メニューはウィンドウ内に開きます。Compatible はCPU負荷が高いので、本番では Accelerated に戻してください。起動時は常に Accelerated です。
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select the Location of the Current Project Folder where to store files.
  - JA: ファイルを保存する現在のプロジェクトフォルダの場所を選択します。
  - [ ] OK    Fix: 

- **`showLocation`**
  - EN: Location of the current show.
  - JA: 現在のショーの場所。
  - [ ] OK    Fix: 

- **`showName`**
  - EN: Name of the current show.
  - JA: 現在のショーの名前。
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - JA: 単一: 一度に1つの入力。複数: 複数の入力を同時に。
  - [ ] OK    Fix: 

- **`speedOfSound`**
  - EN: Speed of Sound (related to the temperature).
  - JA: Speed of Sound（温度に関連）。
  - [ ] OK    Fix: 

- **`stageDepth`**
  - EN: Depth of the stage in meters (Box shape only).
  - JA: ステージの奥行（メートル）（ボックス形状のみ）。
  - [ ] OK    Fix: 

- **`stageDiameter`**
  - EN: Diameter of the stage in meters (Cylinder and Dome shapes).
  - JA: ステージの直径（メートル）（シリンダーおよびドーム形状）。
  - [ ] OK    Fix: 

- **`stageDismiss`**
  - EN: Long press to dismiss and keep current input positions.
  - JA: 長押しで現在の入力位置を維持します。
  - [ ] OK    Fix: 

- **`stageFit`**
  - EN: Long press to move outlier inputs back within the new stage bounds.
  - JA: 長押しで範囲外の入力を新しいステージ境界内に移動します。
  - [ ] OK    Fix: 

- **`stageHeight`**
  - EN: Height of the stage in meters (Box and Cylinder shapes).
  - JA: ステージの高さ（メートル）（ボックスおよびシリンダー形状）。
  - [ ] OK    Fix: 

- **`stageScale`**
  - EN: Long press to scale all input positions proportionally to the new stage dimensions.
  - JA: 長押しで全入力位置を新しいステージ寸法に比例してスケーリングします。
  - [ ] OK    Fix: 

- **`stageShape`**
  - EN: Select the shape of the stage (Box, Cylinder, or Dome).
  - JA: ステージの形状を選択します（ボックス、シリンダー、またはドーム）。
  - [ ] OK    Fix: 

- **`stageWidth`**
  - EN: Width of the stage in meters (Box shape only).
  - JA: ステージの幅（メートル）（ボックス形状のみ）。
  - [ ] OK    Fix: 

- **`stereoInputChannels`**
  - EN: Number of stereo pair inputs. Each keeps one channel number and claims two hardware inputs (L and R) in the patch. Raising the count appends after the last channel; lowering it removes the highest-numbered stereo channels. Locked when DSP is running.
  - JA: ステレオペア入力の数。各ペアは1つのチャンネル番号を保持し、パッチでハードウェア入力を2つ（LとR）使用します。増やすと最後のチャンネルの後ろに追加され、減らすと番号が最も大きいステレオチャンネルから削除されます。DSP実行中はロックされます。
  - [ ] OK    Fix: 

- **`storeComplete`**
  - EN: Store Complete Configuration to files (with backup).
  - JA: 完全な設定をファイルに保存します（バックアップ付き）。
  - [ ] OK    Fix: 

- **`storeSystem`**
  - EN: Store System Configuration to file (with backup).
  - JA: システム設定をファイルに保存します（バックアップ付き）。
  - [ ] OK    Fix: 

- **`systemLatency`**
  - EN: Total latency of the system (Mixing board & Computer) / Specific Input and Output Latency/Delay can be set in the respective Input and Output settings.
  - JA: システムの総遅延（ミキシングボードとコンピュータ）/ 特定の入出力遅延はそれぞれの設定で設定できます。
  - [ ] OK    Fix: 

- **`temperature`**
  - EN: Temperature (gives the Speed of Sound).
  - JA: 温度（Speed of Soundを決定）。
  - [ ] OK    Fix: 

- **`translationTier`**
  - EN: Choose how much of the interface is translated. 'Help & messages' keeps the controls in English and translates only the help text, messages and dialogs; 'Everything' translates the full interface including labels. Takes full effect after restarting.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `systemConfig.messages`

- **`configLoaded`**
  - EN: Complete configuration loaded.
  - JA: 完全な設定を読み込みました。
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Configuration loaded from backup.
  - JA: バックアップから設定を読み込みました。
  - [ ] OK    Fix: 

- **`configLoadedFromOlderBackup`**
  - EN: The newest backup cannot be read. Loaded the one of {time}.
  - JA: 最新のバックアップを読み込めません。{time} のバックアップを読み込みました。
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Complete configuration saved.
  - JA: 完全な設定を保存しました。
  - [ ] OK    Fix: 

- **`copyingShowFiles`**
  - EN: Copying {count} files to the new folder. The show stays in the present one until they are there.
  - JA: {count} 個のファイルを新しいフォルダーにコピーしています。完了するまでショーは現在のフォルダーのままです。
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - JA: エラー: {error}
  - [ ] OK    Fix: 

- **`languageChanged`**
  - EN: Language changed to: {language} (requires restart for full effect)
  - JA: 言語を変更しました: {language}（完全に有効にするには再起動が必要です）
  - [ ] OK    Fix: 

- **`logDirNotFound`**
  - EN: Log directory not found
  - JA: ログディレクトリが見つかりません
  - [ ] OK    Fix: 

- **`logsExportFailed`**
  - EN: Failed to export logs
  - JA: ログのエクスポートに失敗しました
  - [ ] OK    Fix: 

- **`logsExported`**
  - EN: Logs exported to {path}
  - JA: ログを {path} にエクスポートしました
  - [ ] OK    Fix: 

- **`noBackupFilesFound`**
  - EN: No backup files found.
  - JA: バックアップファイルが見つかりません。
  - [ ] OK    Fix: 

- **`noRoomForShowFiles`**
  - EN: There is not enough room for the show's files there. The project folder is not changed.
  - JA: ショーのファイルを入れる空き容量がありません。プロジェクトフォルダーは変更されていません。
  - [ ] OK    Fix: 

- **`partialLoad`**
  - EN: Partial load: {error}
  - JA: 部分的な読み込み: {error}
  - [ ] OK    Fix: 

- **`partialLoadFromBackup`**
  - EN: Partial load from backup: {error}
  - JA: バックアップからの部分的な読み込み: {error}
  - [ ] OK    Fix: 

- **`restartBody`**
  - EN: Please restart the application for the language change to take full effect.
  - JA: 言語の変更を完全に反映するには、アプリケーションを再起動してください。
  - [ ] OK    Fix: 

- **`restartTitle`**
  - EN: Restart Required
  - JA: 再起動が必要です
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder first.
  - JA: 最初にプロジェクトフォルダを選択してください。
  - [ ] OK    Fix: 

- **`selectLogExportFolder`**
  - EN: Select destination for log export
  - JA: ログのエクスポート先を選択してください
  - [ ] OK    Fix: 

- **`showFilesCopied`**
  - EN: {count} files copied, and the project folder is changed. Store Complete Configuration writes the show into it.
  - JA: {count} 個のファイルをコピーし、プロジェクトフォルダーを変更しました。「Store Complete Configuration」でショーをそこに書き込みます。
  - [ ] OK    Fix: 

- **`showFilesNotCopied`**
  - EN: {count} files could not be copied, {file} among them. The project folder is not changed.
  - JA: {file} など {count} 個のファイルをコピーできませんでした。プロジェクトフォルダーは変更されていません。
  - [ ] OK    Fix: 

- **`sofaNotUsable`**
  - EN: The SOFA file cannot be used, the headphones go on with the set they had. {status}
  - JA: この SOFA ファイルは使用できません。ヘッドホンはこれまでのセットのまま続けます。{status}
  - [ ] OK    Fix: 

- **`sofaShortened`**
  - EN: SOFA file loaded, shortened. {status}
  - JA: SOFA ファイルを短縮して読み込みました。{status}
  - [ ] OK    Fix: 

- **`systemConfigExported`**
  - EN: System configuration exported.
  - JA: システム設定をエクスポートしました。
  - [ ] OK    Fix: 

- **`systemConfigFileNotFound`**
  - EN: System configuration file not found.
  - JA: システム設定ファイルが見つかりません。
  - [ ] OK    Fix: 

- **`systemConfigImported`**
  - EN: System configuration imported.
  - JA: システム設定をインポートしました。
  - [ ] OK    Fix: 

- **`systemConfigLoaded`**
  - EN: System configuration loaded.
  - JA: システム設定を読み込みました。
  - [ ] OK    Fix: 

- **`systemConfigLoadedFromBackup`**
  - EN: System configuration loaded from backup.
  - JA: バックアップからシステム設定を読み込みました。
  - [ ] OK    Fix: 

- **`systemConfigSaved`**
  - EN: System configuration saved.
  - JA: システム設定を保存しました。
  - [ ] OK    Fix: 

- **`systemConfigSavedWithoutList`**
  - EN: System configuration stored, without the channels added or deleted since the last store: Store Complete Configuration stores those.
  - JA: システム設定を保存しました。前回の保存以降に追加・削除されたチャンネルは含まれません。それらは「Store Complete Configuration」で保存されます。
  - [ ] OK    Fix: 

- **`systemInfoCopied`**
  - EN: System info copied to clipboard
  - JA: システム情報をクリップボードにコピーしました
  - [ ] OK    Fix: 

- **`translationTierChanged`**
  - EN: Translation set to: {tier} (requires restart for full effect)
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `systemConfig.outputList`

- **`deleteMessage`**
  - EN: Remove output {number} ({name})? Its settings and its mutes are discarded. The other outputs keep their mutes and their hardware outputs, and once the session is in use also their numbers.
  - JA: 出力 {number}（{name}）を削除しますか？設定とミュートは破棄されます。他の出力はミュートとハードウェア出力を保持し、セッションが使用状態になると番号も保持します。
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Output
  - JA: 出力を削除
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag outputs to change their order; select several to move them together. Fresh session: the numbers follow this order. Mutes and hardware outputs always stay with their speaker.
  - JA: 出力をドラッグして順番を変更します。複数選択すると一緒に移動できます。新規セッション: 番号はこの順番に従います。ミュートとハードウェア出力は常にそのスピーカーに付いたままです。
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag outputs to change their order; select several to move them together. Session in use: numbers are permanent, and a new output gets the next free one wherever you put it. Each speaker keeps its mutes and its hardware output, and snapshots, cues and remotes keep pointing at it.
  - JA: 出力をドラッグして順番を変更します。複数選択すると一緒に移動できます。使用中のセッション: 番号は固定で、新しい出力はどこに置いても次の空き番号になります。各スピーカーはミュートとハードウェア出力を保持し、スナップショット、キュー、リモートは同じスピーカーを指し続けます。
  - [ ] OK    Fix: 

- **`hintOnOff`**
  - EN: The switch on a row turns that output off for the whole show, or back on. Off, it is silent and hidden, and keeps its number, its mutes and its array settings. On a selected row, the whole selection follows.
  - JA: 各行のスイッチで、その出力を公演全体を通してオフ／オンにします。オフの出力は無音になり非表示になりますが、番号、ミュート、アレイの設定は保持されます。選択中の行で操作すると、選択全体に適用されます。
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} outputs
  - JA: 出力 {count}
  - [ ] OK    Fix: 

- **`statusOff`**
  - EN: {count} outputs, {off} switched off
  - JA: 出力 {count}（オフ {off}）
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Outputs
  - JA: 出力を並べ替え
  - [ ] OK    Fix: 

## `systemImport`

- **`hint`**
  - EN: Each group becomes an output array, and each row in it one output. Untick what you do not need, drag rows to another place or group, double-click a name to change it.
  - JA: 各グループは出力アレイに、その中の各行は1つの出力になります。不要なものはチェックを外し、行をドラッグして別の場所やグループに移動し、名前はダブルクリックで変更します。
  - [ ] OK    Fix: 

- **`noFile`**
  - EN: No file is open.
  - JA: ファイルが開かれていません。
  - [ ] OK    Fix: 

- **`tiltHelp`**
  - EN: An output plays the sources behind it. Level suits arrays in front of a stage: with the tilt of a speaker that looks down, the front of the stage would be left out. As hung suits a dome, where the speakers look at one point from all around.
  - JA: 出力は、その後ろにある音源を再生します。ステージ前方のアレイには水平が適しています。下向きのスピーカーの傾きのままでは、ステージ前部が範囲から外れます。スピーカーが周囲から一点に向くドームには、設置どおりが適しています。
  - [ ] OK    Fix: 

- **`windowTitle`**
  - EN: Import a Speaker System
  - JA: スピーカーシステムの読み込み
  - [ ] OK    Fix: 

## `systemImport.problems`

- **`cannotRead`**
  - EN: {file} could not be read.
  - JA: {file}を読み込めませんでした。
  - [ ] OK    Fix: 

- **`damaged`**
  - EN: {file} is damaged or not complete.
  - JA: {file}は破損しているか、不完全です。
  - [ ] OK    Fix: 

- **`noSpeakers`**
  - EN: There are no speakers in {file}.
  - JA: {file}にスピーカーがありません。
  - [ ] OK    Fix: 

- **`notRecognised`**
  - EN: {file} is not a file of a system that can be imported. d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol) can.
  - JA: {file}は読み込めるシステムのファイルではありません。d&b ArrayCalcプロジェクト (.dbpr)、L-Acoustics Soundvisionレポート (.pdf)、Holophonixプリセット (.hol) を読み込めます。
  - [ ] OK    Fix: 

- **`soundvision`**
  - EN: Soundvision projects are encrypted and cannot be read. Make a report of the project in Soundvision and open that PDF instead of {file}.
  - JA: Soundvisionプロジェクトは暗号化されているため読み込めません。Soundvisionでプロジェクトのレポートを作成し、{file}の代わりにそのPDFを開いてください。
  - [ ] OK    Fix: 

## `systemImport.status`

- **`added`**
  - EN: {count} outputs will be added.
  - JA: {count}個の出力が追加されます。
  - [ ] OK    Fix: 

- **`formats`**
  - EN: Opens d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol).
  - JA: d&b ArrayCalcプロジェクト (.dbpr)、L-Acoustics Soundvisionレポート (.pdf)、Holophonixプリセット (.hol) を開きます。
  - [ ] OK    Fix: 

- **`notFed`**
  - EN: {count} are unticked because the DS100 does not feed them.
  - JA: {count}台はDS100から信号が送られていないため、チェックが外れています。
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: Nothing is ticked.
  - JA: 何もチェックされていません。
  - [ ] OK    Fix: 

- **`range`**
  - EN: {count} speakers, for outputs {first} to {last}: name, array, position, orientation and pitch will be replaced.
  - JA: スピーカー{count}台、出力{first}～{last}: 名前、アレイ、位置、向き、ピッチが置き換えられます。
  - [ ] OK    Fix: 

- **`stopFirst`**
  - EN: {count} more outputs are needed: stop the processing first.
  - JA: 出力があと{count}個必要です。先に処理を停止してください。
  - [ ] OK    Fix: 

- **`tooFar`**
  - EN: {count} are more than {limit} m from the origin and will be held at that limit.
  - JA: {count}台は原点から{limit} mより遠く、その限界の位置に置かれます。
  - [ ] OK    Fix: 

- **`tooMany`**
  - EN: There can be no more than {most} outputs.
  - JA: 出力は{most}個までです。
  - [ ] OK    Fix: 

- **`written`**
  - EN: {count} outputs written. Undo on the Outputs tab takes them back.
  - JA: {count}個の出力に書き込みました。Outputsタブの「元に戻す」で取り消せます。
  - [ ] OK    Fix: 

## `updateBanner`

- **`available`**
  - EN: WFS-DIY v{version} is available!
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.buttons`

- **`gettingStartedHelp`**
  - EN: Help cards guiding you through the first parameters to adjust when starting a new project
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.steps`

- **`audioDevice.description`**
  - EN: Select your audio driver and device, set the sample rate and buffer size. Check the patch routing and test your outputs. Close this window when done.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioDevice.title`**
  - EN: Configure the Audio Interface
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.description`**
  - EN: Click the button above or press Next to open the Audio Interface window.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.title`**
  - EN: Open the Audio Interface
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.description`**
  - EN: Use the array presets and geometry tools to calculate speaker positions for your arrays. Close this window when done.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.title`**
  - EN: Configure Output Positions
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.description`**
  - EN: Click an input on the map to select it, or lasso several to move them together. Drag to position your sources. Zoom with the mouse wheel or pinch gesture, pan with right-drag or two-finger drag. Add inputs, group them into clusters, and shape your sound field. You can also control positions with a keyboard, SpaceMouse, or other external controllers. Have fun!
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.title`**
  - EN: Start Creating!
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.description`**
  - EN: How many audio sources will you be spatializing? Set Mono Inputs for single sources such as voices and instruments, and Stereo Inputs for stereo feeds such as playback, keyboards or submixes. A stereo input keeps one channel number and takes two hardware inputs, L and R.\nBenefits: the pair moves, joins clusters and is recalled as one source, and it plays as two sources spread by its Width, so the stereo image stays wide across the array.\nLimits: the image between the two sides holds best near the middle of the audience; listeners off to one side mostly hear the nearer side. The whole mix moves together, Floor Reflections, Live Source Tamer, Gradient Maps and Sampler do not apply, and 8 pairs is the maximum. When a source must be placed precisely, use mono stems.\nCPU load: each stereo input is rendered as 6 sources (the total appears next to the stereo count), so estimate about the load of 6 mono inputs for each one.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.title`**
  - EN: Set Mono and Stereo Inputs
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.description`**
  - EN: The origin is the reference point for all coordinates. Use the preset buttons or enter custom values. 'Front' places it at the audience edge.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.title`**
  - EN: Set the Origin Point
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.description`**
  - EN: Set the number of output channels to match your speaker array.\nEach output corresponds to one physical speaker.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.title`**
  - EN: Set Output Channels
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.description`**
  - EN: Choose a folder to store your WFS project files. This will hold configurations, snapshots, IR files, and samples. Click the button to open the folder selector.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.title`**
  - EN: Select a Project Folder
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.description`**
  - EN: Reverb channels add room simulation. Set to 0 if you don't need reverb.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.title`**
  - EN: Set Reverb Channels
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.description`**
  - EN: Set the shape and dimensions of your performance space. Choose box, cylinder, or dome, then enter the size in meters.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.title`**
  - EN: Define the Stage
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.description`**
  - EN: You're all set! Long-press the Processing button to start the WFS engine. You can also start the Binaural Renderer for headphone monitoring.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.title`**
  - EN: Start the WFS Engine
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.description`**
  - EN: Click the Wizard of OutZ button or press Next to open the output array helper.
  - JA: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.title`**
  - EN: Position Your Outputs
  - JA: (missing — falls back to English)
  - [ ] OK    Fix:
