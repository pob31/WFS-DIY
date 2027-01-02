# Proofreading checklist — Portuguese (Português)

Locale: `pt`  |  Total keys: 1310  |  Source: `Resources/lang/en.json` vs `Resources/lang/pt.json`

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
  - PT: Sem alterações da IA por enquanto.
  - [ ] OK    Fix: 

## `ai.server`

- **`copyUrlConfirm`**
  - EN: MCP URL copied to clipboard: {url}
  - PT: URL MCP copiado para a área de transferência: {url}
  - [ ] OK    Fix: 

## `ai.toast`

- **`moreOlder`**
  - EN: …and {count} older
  - PT: …e mais {count} antigas
  - [ ] OK    Fix: 

## `ai.tooltips`

- **`aiToggle`**
  - EN: Master switch for the whole MCP integration. When OFF every AI tool call is refused; when ON, normal tier handling applies (the critical-actions toggle still controls destructive calls separately).
  - PT: Interruptor principal para toda a integração MCP. Quando OFF, cada chamada de ferramenta IA é recusada; quando ON, aplica-se a gestão normal por níveis (o interruptor de ações críticas controla separadamente as chamadas destrutivas).
  - [ ] OK    Fix: 

- **`gate`**
  - EN: Allow destructive AI actions (channel-count changes, port reconfigure, runDSP, etc.) AND skip the per-call confirm handshake for less-destructive tier-2 actions while open. Acts as a superset of the Tier 2 auto-confirm toggle. The red fill drains over 5 minutes, then auto-blocks again.
  - PT: Permitir ações IA destrutivas (alterações no número de canais, reconfiguração de portas, runDSP, etc.) E ignorar a confirmação por chamada para ações de tier-2 menos destrutivas enquanto estiver aberta. Atua como sobreconjunto do interruptor de auto-confirmação de Tier 2. O preenchimento vermelho esvazia em 5 minutos, depois bloqueia automaticamente.
  - [ ] OK    Fix: 

- **`openHistory`**
  - EN: Open the AI History window: scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.
  - PT: Abrir a janela Histórico de IA: cronologia rolável de cada alteração recente da IA com anular/refazer por linha e cursor passo a passo.
  - [ ] OK    Fix: 

- **`urlButton`**
  - EN: Click to copy the MCP server URL. Useful for Claude Code (claude mcp add wfs-diy <URL> -t http) or any MCP client that takes a URL. Claude Desktop instead uses the JSON config snippet — open the (?) help card.
  - PT: Clicar para copiar o URL do servidor MCP. Útil para Claude Code (claude mcp add wfs-diy <URL> -t http) ou qualquer cliente MCP que aceite um URL. Claude Desktop usa antes o trecho de configuração JSON — abrir o cartão de ajuda (?).
  - [ ] OK    Fix: 

## `ai.undo`

- **`errorPrefix`**
  - EN: AI {verb}: {message}
  - PT: IA {verb}: {message}
  - [ ] OK    Fix: 

## `arrayHelper.errors`

- **`fieldNotNumber`**
  - EN: A field outlined in red holds no number.
  - PT: Um campo contornado a vermelho não contém um número.
  - [ ] OK    Fix: 

- **`noPositions`**
  - EN: No positions to apply. Check geometry parameters.
  - PT: Sem posições para aplicar. Verifique os parâmetros de geometria.
  - [ ] OK    Fix: 

- **`notEnoughOutputs`**
  - EN: Not enough output channels! Need {count} starting from {start}
  - PT: Canais de saída insuficientes! Necessários {count} a partir de {start}
  - [ ] OK    Fix: 

- **`prefix`**
  - EN: Error: 
  - PT: Erro: 
  - [ ] OK    Fix: 

- **`speakerCountZero`**
  - EN: Number of speakers must be greater than 0
  - PT: O número de altifalantes deve ser maior que 0
  - [ ] OK    Fix: 

## `arrayHelper.status`

- **`applied`**
  - EN: Applied {count} speakers to Array {array}. Ready for next array.
  - PT: Aplicados {count} altifalantes ao Array {array}. Pronto para próximo array.
  - [ ] OK    Fix: 

- **`calculated`**
  - EN: Calculated {count} positions
  - PT: Calculadas {count} posições
  - [ ] OK    Fix: 

- **`ready`**
  - EN: Ready
  - PT: Pronto
  - [ ] OK    Fix: 

## `audioPatch.deviceLost`

- **`back`**
  - EN: {device} is back.
  - PT: {device} voltou.
  - [ ] OK    Fix: 

- **`goOnWithoutInput`**
  - EN: Go on without input
  - PT: Continuar sem entrada
  - [ ] OK    Fix: 

- **`input`**
  - EN: The input {device} is gone, and {output} is silent until it is back.
  - PT: A entrada {device} desapareceu, e {output} fica em silêncio até ela voltar.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: {device} is gone, and no other output is open. The sound comes back with it.
  - PT: {device} desapareceu e nenhuma outra saída está aberta. O som volta com ele.
  - [ ] OK    Fix: 

- **`playOn`**
  - EN: Play on here
  - PT: Tocar aqui
  - [ ] OK    Fix: 

- **`playingOn`**
  - EN: {device} is gone. The show plays on {substitute} until it is back.
  - PT: {device} desapareceu. O espetáculo toca em {substitute} até voltar.
  - [ ] OK    Fix: 

- **`silent`**
  - EN: {device} is gone. The output is silent until it is back; {substitute} took its place.
  - PT: {device} desapareceu. A saída fica em silêncio até voltar; {substitute} tomou o seu lugar.
  - [ ] OK    Fix: 

- **`startWaits`**
  - EN: Processing is on, but no audio device is open. It starts when one opens.
  - PT: O processamento está ligado, mas nenhum dispositivo de áudio está aberto. Arranca quando se abrir um.
  - [ ] OK    Fix: 

- **`withoutInput`**
  - EN: The input {device} is gone. The show plays on {output} without it until it is back.
  - PT: A entrada {device} desapareceu. O espetáculo toca em {output} sem ela até voltar.
  - [ ] OK    Fix: 

## `audioPatch.deviceSettings`

- **`midiTooltip`**
  - EN: Snapshot recall only. This port is opened for input alone and is used for nothing else: WFS-DIY sends it no MIDI, and the only messages it acts on are note-ons that recall a snapshot (inputs and effects). Bind a channel and note to a snapshot in the Edit Scope window of the Inputs or Effects tab; a note-on above velocity 64 recalls it.
  - PT: Apenas recuperação de snapshots. Esta porta é aberta só como entrada e não serve para mais nada: o WFS-DIY não lhe envia MIDI, e as únicas mensagens a que reage são as note-on que recuperam um snapshot (entradas e efeitos). Atribua um canal e uma nota a um snapshot na janela Edit Scope do separador Inputs ou Effects; uma mensagem note-on com velocidade superior a 64 recupera-o.
  - [ ] OK    Fix: 

## `audioPatch.dialogs`

- **`unpatchInputsMessage`**
  - EN: Are you sure you want to remove all input patches?
  - PT: Tem a certeza que deseja remover todos os patches de entrada?
  - [ ] OK    Fix: 

- **`unpatchInputsTitle`**
  - EN: Unpatch All Inputs
  - PT: Desligar Todas as Entradas
  - [ ] OK    Fix: 

- **`unpatchOutputsMessage`**
  - EN: Are you sure you want to remove all output patches?
  - PT: Tem a certeza que deseja remover todos os patches de saída?
  - [ ] OK    Fix: 

- **`unpatchOutputsTitle`**
  - EN: Unpatch All Outputs
  - PT: Desligar Todas as Saídas
  - [ ] OK    Fix: 

## `audioPatch.messages`

- **`channelNotAvailable`**
  - EN: Channel {channel} is not open on the current audio device
  - PT: O canal {channel} não está aberto no dispositivo de áudio atual
  - [ ] OK    Fix: 

- **`chooseTestSignal`**
  - EN: Choose a Test Signal to Enable Testing
  - PT: Escolha um Sinal de Teste para Ativar o Modo de Teste
  - [ ] OK    Fix: 

- **`stopProcessingFirst`**
  - EN: Stop WFS processing to open the Audio Interface window
  - PT: Pare o processamento WFS para abrir a janela da interface de áudio
  - [ ] OK    Fix: 

## `clusters`

- **`qlabPresetCueCreated`**
  - EN: QLab cue created: Cluster {cluster} preset "{name}"
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.help`

- **`attenuationSlider`**
  - EN: Adjust attenuation of all cluster inputs (dB).
  - PT: Ajustar a atenuação de todas as entradas do cluster (dB).
  - [ ] OK    Fix: 

- **`cuePreset`**
  - EN: Create a cue in QLab or Go.dot to recall the last selected LFO preset for the current cluster.
  - PT: Criar uma cue no QLab ou no Go.dot para recuperar o último preset LFO selecionado para o cluster atual.
  - [ ] OK    Fix: 

- **`exportPresets`**
  - EN: Export all 16 LFO presets to an XML file.
  - PT: Exportar os 16 presets LFO para um ficheiro XML.
  - [ ] OK    Fix: 

- **`importPresets`**
  - EN: Import LFO presets from an XML file.
  - PT: Importar presets LFO a partir de um ficheiro XML.
  - [ ] OK    Fix: 

- **`inputsVisibility`**
  - EN: Show or hide this cluster's inputs on the Map tab. Hide propagates to new members; removing an input restores its visibility.
  - PT: Mostrar ou ocultar as entradas deste cluster no Mapa. Ocultar propaga para novos membros; remover uma entrada restaura a sua visibilidade.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Cluster (LFO).
  - PT: Ativar ou desativar o movimento periódico do cluster (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeRotSlider`**
  - EN: Maximum Rotation Angle (-360 to 360 Degrees).
  - PT: Ângulo de rotação máximo (-360 a 360 graus).
  - [ ] OK    Fix: 

- **`lfoAmplitudeScaleSlider`**
  - EN: Maximum Scale Factor (0.1x to 10x, Logarithmic).
  - PT: Fator de escala máximo (0,1× a 10×, logarítmico).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Cluster Reference Position.
  - PT: Largura do movimento em relação à posição de referência do cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Cluster Reference Position.
  - PT: Profundidade do movimento em relação à posição de referência do cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Cluster Reference Position.
  - PT: Altura do movimento em relação à posição de referência do cluster.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Cluster Movement.
  - PT: Período base do movimento do cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Global Phase Offset of the Cluster Movement.
  - PT: Desfasamento global do movimento do cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseRotDial`**
  - EN: Phase Offset of the Cluster Rotation.
  - PT: Desfasamento da rotação do cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseScaleDial`**
  - EN: Phase Offset of the Cluster Scaling.
  - PT: Desfasamento do redimensionamento do cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Cluster Movement in Width.
  - PT: Desfasamento do movimento do cluster em largura.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Cluster Movement in Depth.
  - PT: Desfasamento do movimento do cluster em profundidade.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Cluster Movement in Height.
  - PT: Desfasamento do movimento do cluster em altura.
  - [ ] OK    Fix: 

- **`lfoRateRotSlider`**
  - EN: Faster or Slower Rotation in Relation to Base Period.
  - PT: Rotação mais rápida ou mais lenta em relação ao período base.
  - [ ] OK    Fix: 

- **`lfoRateScaleSlider`**
  - EN: Faster or Slower Scaling in Relation to Base Period.
  - PT: Redimensionamento mais rápido ou mais lento em relação ao período base.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em largura.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em profundidade.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em altura.
  - [ ] OK    Fix: 

- **`lfoShapeRotSelector`**
  - EN: Rotation Behaviour of the Cluster.
  - PT: Comportamento de rotação do cluster.
  - [ ] OK    Fix: 

- **`lfoShapeScaleSelector`**
  - EN: Scale Behaviour of the Cluster.
  - PT: Comportamento de escala do cluster.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Cluster in Width.
  - PT: Comportamento do movimento do cluster em largura.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Cluster in Depth.
  - PT: Comportamento do movimento do cluster em profundidade.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Cluster in Height.
  - PT: Comportamento do movimento do cluster em altura.
  - [ ] OK    Fix: 

- **`planeSelector`**
  - EN: Select the plane for rotation and scale operations (XY, XZ, YZ).
  - PT: Selecionar o plano para as operações de rotação e escala (XY, XZ, YZ).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Move all cluster inputs in X/Y. Hold and drag to translate.
  - PT: Mover todas as entradas do cluster em X/Y. Manter pressionado e arrastar para transladar.
  - [ ] OK    Fix: 

- **`presetTile`**
  - EN: Click: recall preset. Double-click: recall + start. Middle/right-click: store current LFO.
  - PT: Clique: recuperar preset. Duplo clique: recuperar + iniciar. Clique do meio/direito: guardar o LFO atual.
  - [ ] OK    Fix: 

- **`qlabPreset`**
  - EN: Create a QLab network cue to recall the last selected LFO preset for the current cluster.
  - PT: Criar uma cue de rede QLab para recuperar o último preset LFO selecionado para o cluster atual.
  - [ ] OK    Fix: 

- **`referenceMode`**
  - EN: Select the reference point for cluster transforms: First Input, Barycenter, or Shared Position (all members coincide; scale and rotation apply to per-input offsets).
  - PT: Selecione o ponto de referência para as transformações do cluster: First Input, Baricentro ou Shared Position (todos os membros coincidem; a escala e a rotação aplicam-se aos offsets individuais).
  - [ ] OK    Fix: 

- **`rotationDial`**
  - EN: Rotate all cluster inputs around the reference point in the selected plane.
  - PT: Rodar todas as entradas do cluster em torno do ponto de referência no plano selecionado.
  - [ ] OK    Fix: 

- **`scaleJoystick`**
  - EN: Scale cluster inputs relative to the reference point in the selected plane.
  - PT: Escalar as entradas do cluster relativamente ao ponto de referência no plano selecionado.
  - [ ] OK    Fix: 

- **`stopAllLFO`**
  - EN: Stop LFO on all 10 clusters.
  - PT: Parar o LFO em todos os 10 clusters.
  - [ ] OK    Fix: 

- **`zSlider`**
  - EN: Move all cluster inputs along the Z axis (height).
  - PT: Mover todas as entradas do cluster ao longo do eixo Z (altura).
  - [ ] OK    Fix: 

## `clusters.presets`

- **`exported`**
  - EN: LFO presets exported.
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`imported`**
  - EN: LFO presets imported.
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`recalled`**
  - EN: LFO preset recalled from tile {n}.
  - PT: Preset LFO recuperado da casa {n}.
  - [ ] OK    Fix: 

- **`stored`**
  - EN: LFO preset stored in tile {n}.
  - PT: Preset LFO guardado na casa {n}.
  - [ ] OK    Fix: 

## `clusters.status`

- **`noInputs`**
  - EN: No inputs assigned
  - PT: Sem entradas atribuídas
  - [ ] OK    Fix: 

- **`trackedMarker`**
  - EN: [T]
  - PT: [T]
  - [ ] OK    Fix: 

- **`tracking`**
  - EN: Tracking: Input {num} (overrides reference)
  - PT: Rastreamento: Entrada {num} (sobrepõe referência)
  - [ ] OK    Fix: 

## `common`

- **`add`**
  - EN: Add
  - PT: Adicionar
  - [ ] OK    Fix: 

- **`all`**
  - EN: All
  - PT: Todos
  - [ ] OK    Fix: 

- **`apply`**
  - EN: Apply
  - PT: Aplicar
  - [ ] OK    Fix: 

- **`cancel`**
  - EN: Cancel
  - PT: Cancelar
  - [ ] OK    Fix: 

- **`channelDescription`**
  - EN: #{number} "{name}" ({type})
  - PT: #{number} “{name}” ({type})
  - [ ] OK    Fix: 

- **`channelDescriptionUnnamed`**
  - EN: #{number} ({type})
  - PT: #{number} ({type})
  - [ ] OK    Fix: 

- **`close`**
  - EN: Close
  - PT: Fechar
  - [ ] OK    Fix: 

- **`delete`**
  - EN: Delete
  - PT: Eliminar
  - [ ] OK    Fix: 

- **`disable`**
  - EN: Disable
  - PT: Desativar
  - [ ] OK    Fix: 

- **`edit`**
  - EN: Edit
  - PT: Editar
  - [ ] OK    Fix: 

- **`enable`**
  - EN: Enable
  - PT: Ativar
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export
  - PT: Exportar
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import
  - PT: Importar
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project folder.
  - PT: Não foi possível copiar {file} para a pasta do projeto.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load
  - PT: Carregar
  - [ ] OK    Fix: 

- **`no`**
  - EN: No
  - PT: Não
  - [ ] OK    Fix: 

- **`none`**
  - EN: None
  - PT: Nenhum
  - [ ] OK    Fix: 

- **`off`**
  - EN: OFF
  - PT: DESLIGADO
  - [ ] OK    Fix: 

- **`ok`**
  - EN: OK
  - PT: OK
  - [ ] OK    Fix: 

- **`on`**
  - EN: ON
  - PT: LIGADO
  - [ ] OK    Fix: 

- **`reload`**
  - EN: Reload
  - PT: Recarregar
  - [ ] OK    Fix: 

- **`remove`**
  - EN: Remove
  - PT: Remover
  - [ ] OK    Fix: 

- **`replaceFile`**
  - EN: There is already a file named {file} in this folder. Replace it?
  - PT: Já existe um ficheiro com o nome {file} nesta pasta. Substituí-lo?
  - [ ] OK    Fix: 

- **`reset`**
  - EN: Reset
  - PT: Reiniciar
  - [ ] OK    Fix: 

- **`save`**
  - EN: Save
  - PT: Guardar
  - [ ] OK    Fix: 

- **`select`**
  - EN: Select
  - PT: Selecionar
  - [ ] OK    Fix: 

- **`store`**
  - EN: Store
  - PT: Armazenar
  - [ ] OK    Fix: 

- **`yes`**
  - EN: Yes
  - PT: Sim
  - [ ] OK    Fix: 

## `effects`

- **`noChannels`**
  - EN: No effects channels. Set the count in System Config, or import an effects configuration.
  - PT: Não há canais de efeitos. Defina o número em System Config ou importe uma configuração de efeitos.
  - [ ] OK    Fix: 

## `effects.chain`

- **`linked`**
  - EN: Linked, {group} ({mode}): the chain order, the bypasses and every module parameter are shared with {count} other channel(s). Ctrl-drag to edit this channel alone.
  - PT: Ligada, {group} ({mode}): a ordem da cadeia, os bypasses e todos os parâmetros dos módulos são partilhados com {count} outro(s) canal(is). Ctrl-arraste para editar apenas este canal.
  - [ ] OK    Fix: 

- **`linkedAlone`**
  - EN: Linked, {group} ({mode}): no other channel is in this group yet.
  - PT: Ligada, {group} ({mode}): ainda não há outro canal neste grupo.
  - [ ] OK    Fix: 

- **`linkedOff`**
  - EN: {group}, link mode OFF: this channel neither sends nor receives chain edits.
  - PT: {group}, modo de ligação DESLIGADO: este canal nem envia nem recebe edições da cadeia.
  - [ ] OK    Fix: 

- **`presetApplied`**
  - EN: Reverb preset "{name}" applied to this chain.
  - PT: Preset de reverberação “{name}” aplicado a esta cadeia.
  - [ ] OK    Fix: 

- **`reorderHint`**
  - EN: Drag a module to reorder the chain. Click a module to edit it.
  - PT: Arraste um módulo para reordenar a cadeia. Clique num módulo para o editar.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Unlinked: this chain is this channel's alone.
  - PT: Sem ligação: esta cadeia pertence apenas a este canal.
  - [ ] OK    Fix: 

## `effects.dialogs`

- **`exportTitle`**
  - EN: Export Effects Configuration
  - PT: Exportar Configuração de Efeitos
  - [ ] OK    Fix: 

- **`importTitle`**
  - EN: Import Effects Configuration
  - PT: Importar Configuração de Efeitos
  - [ ] OK    Fix: 

## `effects.help`

- **`chainBypass`**
  - EN: Bypass the whole chain: the feed passes straight to the return with the chain's latency held, so switching back is click-free.
  - PT: Contornar toda a cadeia: o envio passa diretamente para o retorno mantendo a latência da cadeia, de modo que voltar a ativá-la não produz estalidos.
  - [ ] OK    Fix: 

- **`chainLatency`**
  - EN: The chain's current latency, from the modules that are on (oversampling, lookahead, delay lines). Applied at the next block.
  - PT: A latência atual da cadeia, resultante dos módulos ativos (sobreamostragem, lookahead, linhas de atraso). Aplicada no bloco seguinte.
  - [ ] OK    Fix: 

- **`chainTile`**
  - EN: Click to edit this module; drag left or right to move it in the chain. The dot shows whether the module is ON, the bar its output level (gain reduction for Dynamics).
  - PT: Clique para editar este módulo; arraste para a esquerda ou para a direita para o mover na cadeia. O ponto indica se o módulo está ON, a barra o seu nível de saída (redução de ganho nas Dynamics).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Select the effects channel to edit.
  - PT: Selecionar o canal de efeitos a editar.
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Long-press to flush this effect chain; hold Ctrl to clear every effect.
  - PT: Premir longamente para esvaziar esta cadeia de efeitos; mantenha Ctrl para esvaziar todos os efeitos.
  - [ ] OK    Fix: 

- **`crushBits`**
  - EN: Word length of the quantiser (1 - 24 bits).
  - PT: Comprimento de palavra do quantizador (1 - 24 bits).
  - [ ] OK    Fix: 

- **`crushBypass`**
  - EN: Bypass the bitcrusher / downsampler module.
  - PT: Contornar o módulo de bitcrusher / redução de amostragem.
  - [ ] OK    Fix: 

- **`crushDither`**
  - EN: Dither level before the quantiser (-96 = off).
  - PT: Nível de dither antes do quantizador (-96 = desligado).
  - [ ] OK    Fix: 

- **`crushFilter`**
  - EN: Alias freely, or low-pass before the hold.
  - PT: Deixar o aliasing livre, ou aplicar passa-baixo antes da retenção.
  - [ ] OK    Fix: 

- **`crushMix`**
  - EN: Dry/wet mix of the bitcrusher (wet %).
  - PT: Mistura seco/molhado do bitcrusher (% molhado).
  - [ ] OK    Fix: 

- **`crushRate`**
  - EN: Sample-and-hold rate of the downsampler.
  - PT: Taxa de sample-and-hold do redutor de amostragem.
  - [ ] OK    Fix: 

- **`cycle`**
  - EN: This effect is part of a feedback loop in the sends grid.
  - PT: Este efeito faz parte de um ciclo de realimentação na grelha de envios.
  - [ ] OK    Fix: 

- **`delayBypass`**
  - EN: Bypass the multitap delay module.
  - PT: Contornar o módulo de delay multitap.
  - [ ] OK    Fix: 

- **`delayDiffusion`**
  - EN: Smear the tap sum with two allpasses (0 - 1).
  - PT: Difunde a soma dos taps com dois passa-tudo (0 - 1).
  - [ ] OK    Fix: 

- **`delayFbHiShelfFreq`**
  - EN: Corner frequency of the high shelf inside the feedback loop.
  - PT: Frequência de corte do shelf de agudos dentro do laço de realimentação.
  - [ ] OK    Fix: 

- **`delayFbHiShelfGain`**
  - EN: Gain of the high shelf inside the feedback loop.
  - PT: Ganho do shelf de agudos dentro do laço de realimentação.
  - [ ] OK    Fix: 

- **`delayFbLoShelfFreq`**
  - EN: Corner frequency of the low shelf inside the feedback loop.
  - PT: Frequência de corte do shelf de graves dentro do laço de realimentação.
  - [ ] OK    Fix: 

- **`delayFbLoShelfGain`**
  - EN: Gain of the low shelf inside the feedback loop.
  - PT: Ganho do shelf de graves dentro do laço de realimentação.
  - [ ] OK    Fix: 

- **`delayFeedback`**
  - EN: Feedback amount of the delay line (0 - 95 %).
  - PT: Quantidade de realimentação da linha de atraso (0 - 95 %).
  - [ ] OK    Fix: 

- **`delayFeedbackTap`**
  - EN: Tap that feeds the feedback loop.
  - PT: Tap que alimenta o laço de realimentação.
  - [ ] OK    Fix: 

- **`delayGlide`**
  - EN: Glide time when a delay time changes.
  - PT: Tempo de deslize quando o tempo de atraso muda.
  - [ ] OK    Fix: 

- **`delayInLoCut`**
  - EN: High-pass the signal entering the delay line.
  - PT: Filtro passa-alto no sinal que entra na linha de atraso.
  - [ ] OK    Fix: 

- **`delayMix`**
  - EN: Dry/wet mix of the multitap delay (wet %).
  - PT: Mistura seco/molhado do delay multitap (% molhado).
  - [ ] OK    Fix: 

- **`delayModDepth`**
  - EN: Depth of the delay-time modulation, as a percentage of the time.
  - PT: Profundidade da modulação do tempo de atraso, em percentagem do tempo.
  - [ ] OK    Fix: 

- **`delayModRate`**
  - EN: Rate of the delay-time modulation LFO.
  - PT: Velocidade do LFO de modulação do tempo de atraso.
  - [ ] OK    Fix: 

- **`delayPattern`**
  - EN: Tap spacing pattern (Pattern mode only).
  - PT: Padrão de espaçamento dos taps (apenas no modo Pattern).
  - [ ] OK    Fix: 

- **`delayTapLevel`**
  - EN: Level of Tap <Tap ID>.
  - PT: Nível do Tap <Tap ID>.
  - [ ] OK    Fix: 

- **`delayTapMode`**
  - EN: Take tap times from the pattern or from the taps.
  - PT: Obter os tempos dos taps do padrão ou dos próprios taps.
  - [ ] OK    Fix: 

- **`delayTapTime`**
  - EN: Delay time of Tap <Tap ID> (Manual mode).
  - PT: Tempo de atraso do Tap <Tap ID> (modo Manual).
  - [ ] OK    Fix: 

- **`delayTaps`**
  - EN: Number of live taps (1 - 8).
  - PT: Número de taps ativos (1 - 8).
  - [ ] OK    Fix: 

- **`delayTime`**
  - EN: Base delay time of the multitap delay.
  - PT: Tempo de atraso base do delay multitap.
  - [ ] OK    Fix: 

- **`distBias`**
  - EN: Asymmetry of the shaper, for even-harmonic (tube-like) colour.
  - PT: Assimetria do moldador, para uma coloração de harmónicos pares (tipo válvula).
  - [ ] OK    Fix: 

- **`distBypass`**
  - EN: Bypass the distortion module.
  - PT: Contornar o módulo de distorção.
  - [ ] OK    Fix: 

- **`distDrive`**
  - EN: Input gain into the shapers (0 - 40 dB).
  - PT: Ganho de entrada para os moldadores (0 - 40 dB).
  - [ ] OK    Fix: 

- **`distMix`**
  - EN: Dry/wet mix of the distortion module (wet %).
  - PT: Mistura seco/molhado do módulo de distorção (% molhado).
  - [ ] OK    Fix: 

- **`distOutput`**
  - EN: Distortion output level (-24 to +12 dB).
  - PT: Nível de saída da distorção (-24 a +12 dB).
  - [ ] OK    Fix: 

- **`distOversample`**
  - EN: Oversampling factor for the distortion shaper.
  - PT: Fator de sobreamostragem do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPostHiShelfFreq`**
  - EN: Corner frequency of the high shelf after the distortion shaper.
  - PT: Frequência de corte do shelf de agudos depois do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPostHiShelfGain`**
  - EN: Gain of the high shelf after the distortion shaper.
  - PT: Ganho do shelf de agudos depois do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPostLoShelfFreq`**
  - EN: Corner frequency of the low shelf after the distortion shaper.
  - PT: Frequência de corte do shelf de graves depois do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPostLoShelfGain`**
  - EN: Gain of the low shelf after the distortion shaper.
  - PT: Ganho do shelf de graves depois do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPreHiShelfFreq`**
  - EN: Corner frequency of the high shelf before the distortion shaper.
  - PT: Frequência de corte do shelf de agudos antes do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPreHiShelfGain`**
  - EN: Gain of the high shelf before the distortion shaper.
  - PT: Ganho do shelf de agudos antes do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPreLoShelfFreq`**
  - EN: Corner frequency of the low shelf before the distortion shaper.
  - PT: Frequência de corte do shelf de graves antes do moldador de distorção.
  - [ ] OK    Fix: 

- **`distPreLoShelfGain`**
  - EN: Gain of the low shelf before the distortion shaper.
  - PT: Ganho do shelf de graves antes do moldador de distorção.
  - [ ] OK    Fix: 

- **`distShape`**
  - EN: Blend from hard clipping (0) to tanh saturation (1).
  - PT: Mistura de clipping duro (0) a saturação tanh (1).
  - [ ] OK    Fix: 

- **`dynAutoMakeup`**
  - EN: Derive the makeup gain from the compressor threshold and ratio.
  - PT: Deriva o ganho de compensação do limiar e da razão do compressor.
  - [ ] OK    Fix: 

- **`dynBypass`**
  - EN: Bypass this dynamics instance.
  - PT: Contornar esta instância de dinâmica.
  - [ ] OK    Fix: 

- **`dynCompAttack`**
  - EN: Compressor attack time (0.05 - 200 ms).
  - PT: Tempo de ataque do compressor (0,05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynCompDetectorDelay`**
  - EN: Let a transient through before the compressor grabs (transient pass, no latency).
  - PT: Deixa passar um transiente antes de o compressor atuar (passagem de transientes, sem latência).
  - [ ] OK    Fix: 

- **`dynCompKnee`**
  - EN: Soft-knee width of the compressor (0 = hard knee).
  - PT: Largura do joelho suave do compressor (0 = joelho duro).
  - [ ] OK    Fix: 

- **`dynCompOn`**
  - EN: Enable the compressor stage of this dynamics instance.
  - PT: Ativar o andar de compressor desta instância de dinâmica.
  - [ ] OK    Fix: 

- **`dynCompRatio`**
  - EN: Compressor ratio (1:1 to 100:1; 100 is a limiter).
  - PT: Razão do compressor (1:1 a 100:1; 100 é um limitador).
  - [ ] OK    Fix: 

- **`dynCompRelease`**
  - EN: Compressor release time (5 - 2000 ms).
  - PT: Tempo de libertação do compressor (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynCompScHiCut`**
  - EN: Low-pass the compressor's sidechain detector.
  - PT: Filtro passa-baixo no detetor de sidechain do compressor.
  - [ ] OK    Fix: 

- **`dynCompScLoCut`**
  - EN: High-pass the compressor's sidechain detector.
  - PT: Filtro passa-alto no detetor de sidechain do compressor.
  - [ ] OK    Fix: 

- **`dynCompThreshold`**
  - EN: Compressor threshold level (-60 to 0 dB).
  - PT: Nível de limiar do compressor (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`dynDetector`**
  - EN: Peak or RMS detection for both stages.
  - PT: Deteção de pico ou RMS para ambos os andares.
  - [ ] OK    Fix: 

- **`dynExpAttack`**
  - EN: Expander attack time (0.05 - 200 ms).
  - PT: Tempo de ataque do expansor (0,05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynExpHold`**
  - EN: Hold time before the expander starts to close.
  - PT: Tempo de retenção antes de o expansor começar a fechar.
  - [ ] OK    Fix: 

- **`dynExpOn`**
  - EN: Enable the expander stage of this dynamics instance.
  - PT: Ativar o andar de expansor desta instância de dinâmica.
  - [ ] OK    Fix: 

- **`dynExpRange`**
  - EN: Maximum attenuation the expander may apply (-80 to 0 dB).
  - PT: Atenuação máxima que o expansor pode aplicar (-80 a 0 dB).
  - [ ] OK    Fix: 

- **`dynExpRatio`**
  - EN: Downward expander ratio (1:1 to 1:100; 100 is a gate).
  - PT: Razão do expansor descendente (1:1 a 1:100; 100 é um gate).
  - [ ] OK    Fix: 

- **`dynExpRelease`**
  - EN: Expander release time (5 - 2000 ms).
  - PT: Tempo de libertação do expansor (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynExpScHiCut`**
  - EN: Low-pass the expander's sidechain detector.
  - PT: Filtro passa-baixo no detetor de sidechain do expansor.
  - [ ] OK    Fix: 

- **`dynExpScLoCut`**
  - EN: High-pass the expander's sidechain detector.
  - PT: Filtro passa-alto no detetor de sidechain do expansor.
  - [ ] OK    Fix: 

- **`dynExpThreshold`**
  - EN: Expander threshold level (-90 to 0 dB).
  - PT: Nível de limiar do expansor (-90 a 0 dB).
  - [ ] OK    Fix: 

- **`dynLookahead`**
  - EN: Delay the audio so the detector sees a transient first (adds reported latency).
  - PT: Atrasa o áudio para que o detetor veja primeiro um transiente (acrescenta latência declarada).
  - [ ] OK    Fix: 

- **`dynMakeup`**
  - EN: Makeup gain applied after both stages.
  - PT: Ganho de compensação aplicado depois de ambos os andares.
  - [ ] OK    Fix: 

- **`editOnMap`**
  - EN: Enable editing effect positions from the Map tab.
  - PT: Ativar a edição das posições dos efeitos a partir do separador Map.
  - [ ] OK    Fix: 

- **`entry`**
  - EN: This effect is fed by an input, so it is an entry point of its bunch.
  - PT: Este efeito é alimentado por uma entrada, por isso é um ponto de entrada do seu conjunto.
  - [ ] OK    Fix: 

- **`eqBandReset`**
  - EN: Long-press: reset this band to its default shape, frequency, gain and Q.
  - PT: Premir longamente: repõe esta banda na forma, frequência, ganho e Q predefinidos.
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Switch this band on or off. Off keeps the band's settings for when it comes back.
  - PT: Ligar ou desligar esta banda. Desligada, a banda conserva as suas definições para quando voltar.
  - [ ] OK    Fix: 

- **`eqBypass`**
  - EN: Bypass this EQ instance.
  - PT: Contornar esta instância de EQ.
  - [ ] OK    Fix: 

- **`eqDisplay`**
  - EN: Drag a band handle to set its frequency and gain; the wheel sets its Q.
  - PT: Arraste o manípulo de uma banda para definir a sua frequência e ganho; a roda define o seu Q.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long-press: reset every band of this EQ to its default shape, frequency, gain and Q.
  - PT: Premir longamente: repõe todas as bandas deste EQ na forma, frequência, ganho e Q predefinidos.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Select the EQ Frequency for Band <Band ID> of this EQ instance.
  - PT: Escolher a frequência de EQ da banda <Band ID> desta instância de EQ.
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Select the EQ Gain/Attenuation for Band <Band ID> of this EQ instance.
  - PT: Escolher o ganho/atenuação de EQ da banda <Band ID> desta instância de EQ.
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Select the EQ Q for Band <Band ID> of this EQ instance.
  - PT: Escolher o Q de EQ da banda <Band ID> desta instância de EQ.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Select the EQ Mode for Band <Band ID> of this EQ instance.
  - PT: Escolher o modo de EQ da banda <Band ID> desta instância de EQ.
  - [ ] OK    Fix: 

- **`eqSlope`**
  - EN: Select the EQ Slope for Band <Band ID> of this EQ instance.
  - PT: Escolher a inclinação de EQ da banda <Band ID> desta instância de EQ.
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export Effects Configuration to file (with file explorer window).
  - PT: Exportar a configuração de efeitos para ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`grMeter`**
  - EN: Gain reduction the dynamics module is applying right now.
  - PT: Redução de ganho que o módulo de dinâmica está a aplicar neste momento.
  - [ ] OK    Fix: 

- **`groupMute`**
  - EN: Long-press to mute or unmute every member of this link group at once.
  - PT: Premir longamente para silenciar ou reativar de uma vez todos os membros deste grupo de ligação.
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Effects Configuration from file (with file explorer window).
  - PT: Importar a configuração de efeitos a partir de ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`lfoActive`**
  - EN: Enable or Disable the Periodic Movement of the Effect Return (LFO).
  - PT: Ativar ou desativar o movimento periódico do retorno de efeito (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeX`**
  - EN: Width of Movement in Relation to Base Position of the Effect Return.
  - PT: Largura do movimento em relação à posição base do retorno de efeito.
  - [ ] OK    Fix: 

- **`lfoAmplitudeY`**
  - EN: Depth of Movement in Relation to Base Position of the Effect Return.
  - PT: Profundidade do movimento em relação à posição base do retorno de efeito.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZ`**
  - EN: Height of Movement in Relation to Base Position of the Effect Return.
  - PT: Altura do movimento em relação à posição base do retorno de efeito.
  - [ ] OK    Fix: 

- **`lfoPeriod`**
  - EN: Base Period of the Movement of the Effect Return.
  - PT: Período base do movimento do retorno de efeito.
  - [ ] OK    Fix: 

- **`lfoPhase`**
  - EN: Phase Offset of the Movement of the Effect Return.
  - PT: Desfasamento do movimento do retorno de efeito.
  - [ ] OK    Fix: 

- **`lfoPhaseX`**
  - EN: Phase Offset of the Movement of the Effect Return in Width.
  - PT: Desfasamento do movimento do retorno de efeito em largura.
  - [ ] OK    Fix: 

- **`lfoPhaseY`**
  - EN: Phase Offset of the Movement of the Effect Return in Depth.
  - PT: Desfasamento do movimento do retorno de efeito em profundidade.
  - [ ] OK    Fix: 

- **`lfoPhaseZ`**
  - EN: Phase Offset of the Movement of the Effect Return in Height.
  - PT: Desfasamento do movimento do retorno de efeito em altura.
  - [ ] OK    Fix: 

- **`lfoRateX`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em largura.
  - [ ] OK    Fix: 

- **`lfoRateY`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em profundidade.
  - [ ] OK    Fix: 

- **`lfoRateZ`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em altura.
  - [ ] OK    Fix: 

- **`lfoShapeX`**
  - EN: Movement Behaviour of the Effect Return in Width.
  - PT: Comportamento do movimento do retorno de efeito em largura.
  - [ ] OK    Fix: 

- **`lfoShapeY`**
  - EN: Movement Behaviour of the Effect Return in Depth.
  - PT: Comportamento do movimento do retorno de efeito em profundidade.
  - [ ] OK    Fix: 

- **`lfoShapeZ`**
  - EN: Movement Behaviour of the Effect Return in Height.
  - PT: Comportamento do movimento do retorno de efeito em altura.
  - [ ] OK    Fix: 

- **`linkBadge`**
  - EN: Whether this chain is shared with a link group. Set the group and the link mode on the Channel Parameters tab.
  - PT: Indica se esta cadeia é partilhada com um grupo de ligação. Defina o grupo e o modo de ligação no separador Channel Parameters.
  - [ ] OK    Fix: 

- **`linkGroup`**
  - EN: Link this effect to a group so module edits propagate to the other members.
  - PT: Ligar este efeito a um grupo para que as edições de módulos se propaguem aos outros membros.
  - [ ] OK    Fix: 

- **`linkMode`**
  - EN: How this channel takes group edits: off, absolute, or relative.
  - PT: Como este canal recebe as edições do grupo: desligado, absoluto ou relativo.
  - [ ] OK    Fix: 

- **`loopGuard`**
  - EN: The loop guard has muted this channel's effect-to-effect feed.
  - PT: A proteção de ciclo silenciou a alimentação de efeito para efeito deste canal.
  - [ ] OK    Fix: 

- **`mapVisible`**
  - EN: Show or hide effect return markers on the Map tab.
  - PT: Mostrar ou ocultar os marcadores dos retornos de efeitos no separador Map.
  - [ ] OK    Fix: 

- **`modBypass`**
  - EN: Bypass the chorus / flanger module.
  - PT: Contornar o módulo de chorus / flanger.
  - [ ] OK    Fix: 

- **`modDelay`**
  - EN: Centre delay of the modulated line.
  - PT: Atraso central da linha modulada.
  - [ ] OK    Fix: 

- **`modDepth`**
  - EN: Modulation depth as a percentage of the centre delay.
  - PT: Profundidade da modulação, em percentagem do atraso central.
  - [ ] OK    Fix: 

- **`modFeedback`**
  - EN: Signed feedback around the modulated line.
  - PT: Realimentação com sinal em torno da linha modulada.
  - [ ] OK    Fix: 

- **`modLoCut`**
  - EN: High-pass the signal entering the modulated line.
  - PT: Filtro passa-alto no sinal que entra na linha modulada.
  - [ ] OK    Fix: 

- **`modMix`**
  - EN: Dry/wet mix of the chorus / flanger (wet %).
  - PT: Mistura seco/molhado do chorus / flanger (% molhado).
  - [ ] OK    Fix: 

- **`modMode`**
  - EN: Chorus or flanger voicing. Switching sets the Delay to that voicing's starting point: 15 ms for chorus, 2 ms for flanger.
  - PT: Caráter de chorus ou de flanger. Mudar define Delay no ponto de partida desse caráter: 15 ms para chorus, 2 ms para flanger.
  - [ ] OK    Fix: 

- **`modPhase`**
  - EN: LFO phase offset for this channel (0 - 360 deg).
  - PT: Desfasamento do LFO para este canal (0 - 360 graus).
  - [ ] OK    Fix: 

- **`modRate`**
  - EN: LFO rate of the chorus / flanger (0.05 - 10 Hz).
  - PT: Velocidade do LFO do chorus / flanger (0,05 - 10 Hz).
  - [ ] OK    Fix: 

- **`modShape`**
  - EN: LFO waveform of the chorus / flanger.
  - PT: Forma de onda do LFO do chorus / flanger.
  - [ ] OK    Fix: 

- **`modThroughZero`**
  - EN: Delay the dry signal so the modulated line can pass through zero.
  - PT: Atrasa o sinal seco para que a linha modulada possa passar por zero.
  - [ ] OK    Fix: 

- **`modVoices`**
  - EN: Number of modulated voices (1 - 3).
  - PT: Número de vozes moduladas (1 - 3).
  - [ ] OK    Fix: 

- **`mute`**
  - EN: Mute this effect return.
  - PT: Silenciar este retorno de efeito.
  - [ ] OK    Fix: 

- **`name`**
  - EN: Displayed name of this effects channel.
  - PT: Nome apresentado deste canal de efeitos.
  - [ ] OK    Fix: 

- **`otomoAbsRel`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - PT: Escolher coordenadas de deslocamento relativas ou absolutas.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - PT: Modo de coordenadas para os destinos AutomOtion: Cartesiano (X/Y/Z), Cilíndrico (r/θ/Z) ou Esférico (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurve`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - PT: Curvar a trajetória para a esquerda (negativo) ou para a direita (positivo) do sentido de deslocamento.
  - [ ] OK    Fix: 

- **`otomoDest`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - PT: Destino relativo ou absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDuration`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - PT: Duração do movimento em segundos (0,1 s a 1 hora).
  - [ ] OK    Fix: 

- **`otomoPause`**
  - EN: Pause and Resume the Movement.
  - PT: Pausar e retomar o movimento.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAll`**
  - EN: Pause or Resume All Active Movements on every effect return.
  - PT: Pausar ou retomar todos os movimentos ativos em todos os retornos de efeito.
  - [ ] OK    Fix: 

- **`otomoReset`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - PT: Definir o nível de reposição para o disparo automático.
  - [ ] OK    Fix: 

- **`otomoSpeedProfile`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - PT: Velocidade constante ou aceleração e desaceleração graduais no início e no fim do movimento.
  - [ ] OK    Fix: 

- **`otomoStart`**
  - EN: Start the Movement Manually. An effect return always comes home: the movement is an offset on the authored position.
  - PT: Iniciar o movimento manualmente. Um retorno de efeito volta sempre a casa: o movimento é um deslocamento aplicado à posição definida.
  - [ ] OK    Fix: 

- **`otomoStop`**
  - EN: Stop the Movement.
  - PT: Parar o movimento.
  - [ ] OK    Fix: 

- **`otomoStopAll`**
  - EN: Stop All Active Movements on every effect return.
  - PT: Parar todos os movimentos ativos em todos os retornos de efeito.
  - [ ] OK    Fix: 

- **`otomoThreshold`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - PT: Definir o limiar para o disparo automático do movimento.
  - [ ] OK    Fix: 

- **`otomoTrigger`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - PT: Início manual do deslocamento ou disparo automático com base no nível de áudio.
  - [ ] OK    Fix: 

- **`phaserBypass`**
  - EN: Bypass the phaser module.
  - PT: Contornar o módulo de phaser.
  - [ ] OK    Fix: 

- **`phaserCentre`**
  - EN: Centre frequency of the allpass sweep (100 - 5000 Hz).
  - PT: Frequência central da varredura passa-tudo (100 - 5000 Hz).
  - [ ] OK    Fix: 

- **`phaserDepth`**
  - EN: Sweep depth of the phaser, in octaves.
  - PT: Profundidade da varredura do phaser, em oitavas.
  - [ ] OK    Fix: 

- **`phaserFeedback`**
  - EN: Signed feedback around the allpass chain.
  - PT: Realimentação com sinal em torno da cadeia passa-tudo.
  - [ ] OK    Fix: 

- **`phaserMix`**
  - EN: Dry/wet mix of the phaser (wet %).
  - PT: Mistura seco/molhado do phaser (% molhado).
  - [ ] OK    Fix: 

- **`phaserRate`**
  - EN: LFO rate of the phaser (0.02 - 10 Hz).
  - PT: Velocidade do LFO do phaser (0,02 - 10 Hz).
  - [ ] OK    Fix: 

- **`phaserShape`**
  - EN: LFO waveform of the phaser.
  - PT: Forma de onda do LFO do phaser.
  - [ ] OK    Fix: 

- **`phaserSpread`**
  - EN: Spread of the allpass stages around the centre, in octaves.
  - PT: Dispersão dos andares passa-tudo em torno do centro, em oitavas.
  - [ ] OK    Fix: 

- **`phaserStages`**
  - EN: Number of allpass stages (4, 6, 8 or 12).
  - PT: Número de andares passa-tudo (4, 6, 8 ou 12).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Effects Configuration from backup file (with confirmation).
  - PT: Recarregar a configuração de efeitos a partir do ficheiro de backup (com confirmação).
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Effects Configuration from file (with confirmation).
  - PT: Recarregar a configuração de efeitos a partir de ficheiro (com confirmação).
  - [ ] OK    Fix: 

- **`reverbBypass`**
  - EN: Bypass the in-chain reverb module.
  - PT: Contornar o módulo de reverberação da cadeia.
  - [ ] OK    Fix: 

- **`reverbCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - PT: Frequência de crossover agudo para o decaimento em 3 bandas (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`reverbCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - PT: Frequência de crossover grave para o decaimento em 3 bandas (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`reverbDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 1).
  - PT: Quantidade de difusão que controla a densidade dos ecos (0 - 1).
  - [ ] OK    Fix: 

- **`reverbERLevel`**
  - EN: Level of the early reflections (-30 to +6 dB against the dry).
  - PT: Nível das reflexões iniciais (-30 a +6 dB em relação ao seco).
  - [ ] OK    Fix: 

- **`reverbERProfile`**
  - EN: Early reflections in front of the reverb: Off, Room, Chamber, Hall or Cathedral.
  - PT: Reflexões iniciais antes da reverberação: Off, Room, Chamber, Hall ou Cathedral.
  - [ ] OK    Fix: 

- **`reverbMix`**
  - EN: Dry/wet mix of the reverb module (wet %).
  - PT: Mistura seco/molhado do módulo de reverberação (% molhado).
  - [ ] OK    Fix: 

- **`reverbModDepth`**
  - EN: Depth of the modulation inside the reverb tank (0 - 100 %).
  - PT: Profundidade da modulação dentro do tanque da reverberação (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbModRate`**
  - EN: Speed of the modulation inside the reverb tank (0.05 - 5 Hz).
  - PT: Velocidade da modulação dentro do tanque da reverberação (0,05 - 5 Hz).
  - [ ] OK    Fix: 

- **`reverbModel`**
  - EN: Select the reverb algorithm behind this module: FDN, Plate, Modulated Hall or Shimmer.
  - PT: Escolher o algoritmo de reverberação deste módulo: FDN, Plate, Modulated Hall ou Shimmer.
  - [ ] OK    Fix: 

- **`reverbPredelay`**
  - EN: Predelay before the reverb module's tail (0 - 250 ms).
  - PT: Pré-atraso antes da cauda do módulo de reverberação (0 - 250 ms).
  - [ ] OK    Fix: 

- **`reverbRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - PT: Tempo de decaimento RT60 da reverberação (0,2 - 8,0 segundos).
  - [ ] OK    Fix: 

- **`reverbRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - PT: Multiplicador do RT60 nas altas frequências (0,1 - 9,0x).
  - [ ] OK    Fix: 

- **`reverbRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - PT: Multiplicador do RT60 nas baixas frequências (0,1 - 9,0x).
  - [ ] OK    Fix: 

- **`reverbShimmerAmount`**
  - EN: How much of the tail is pitch-shifted (0 - 100 %).
  - PT: Que parte da cauda é transposta em altura (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbShimmerPitch`**
  - EN: The interval the shimmer climbs by on every pass through the tank.
  - PT: O intervalo em que o shimmer sobe a cada passagem pelo tanque.
  - [ ] OK    Fix: 

- **`reverbSize`**
  - EN: Room size multiplier of the reverb module (0.5 - 2.0x).
  - PT: Multiplicador do tamanho da sala do módulo de reverberação (0,5 - 2,0x).
  - [ ] OK    Fix: 

- **`reverbTone`**
  - EN: Low-pass the reverb tail (1 - 20 kHz).
  - PT: Filtro passa-baixo na cauda da reverberação (1 - 20 kHz).
  - [ ] OK    Fix: 

- **`reverbType`**
  - EN: Reverb preset: sets the model, the reflections and the room in one go. Editing any of them afterwards makes it Custom.
  - PT: Preset de reverberação: define de uma só vez o modelo, as reflexões e a sala. Editar qualquer um deles depois torna-o Custom.
  - [ ] OK    Fix: 

- **`settingsFeedDevice`**
  - EN: Compute device used for the effects feed stage. Applies at the next Processing start.
  - PT: Dispositivo de cálculo usado para o andar de envio dos efeitos. Aplica-se no próximo arranque do Processing.
  - [ ] OK    Fix: 

- **`settingsFxFeed`**
  - EN: Feed effects from each other geometrically, or through the matrix alone (no geometric delay or attenuation).
  - PT: Alimentar os efeitos uns aos outros geometricamente, ou apenas através da matriz (sem atraso nem atenuação geométricos).
  - [ ] OK    Fix: 

- **`settingsLinkMode`**
  - EN: The link mode a NEW effects channel is stamped with (off, absolute or relative). Existing channels keep their own.
  - PT: O modo de ligação com que um NOVO canal de efeitos é criado (desligado, absoluto ou relativo). Os canais existentes mantêm o seu.
  - [ ] OK    Fix: 

- **`settingsLinkNames`**
  - EN: Names of the eight effect link groups. Shown on the Channel Parameters combo, the Chain badge and the sends matrix.
  - PT: Nomes dos oito grupos de ligação de efeitos. Mostrados na caixa de seleção de Channel Parameters, no emblema de Chain e na matriz de envios.
  - [ ] OK    Fix: 

- **`settingsLoopGuard`**
  - EN: Automatically mute an effect-to-effect feed that is running away. The one setting here that applies live.
  - PT: Silencia automaticamente uma alimentação de efeito para efeito que esteja a disparar. A única definição aqui que se aplica em tempo real.
  - [ ] OK    Fix: 

- **`settingsLoopGuardCeiling`**
  - EN: Peak level at which the loop guard trips (dBFS). Applies at the next Processing start.
  - PT: Nível de pico a que a loop guard dispara (dBFS). Aplica-se no próximo arranque do Processing.
  - [ ] OK    Fix: 

- **`settingsMaxDelay`**
  - EN: Longest delay any effects channel may buffer, in seconds; sizes every delay module. Applies at the next Processing start.
  - PT: O atraso mais longo que qualquer canal de efeitos pode guardar em buffer, em segundos; dimensiona todos os módulos de atraso. Aplica-se no próximo arranque do Processing.
  - [ ] OK    Fix: 

- **`settingsRelayout`**
  - EN: Long-press to put every effect return back on the default ring around the stage. Once a return has been moved by hand, adding or removing effect channels leaves the positions alone; this also makes them follow the channel count again.
  - PT: Premir longamente para repor todos os retornos de efeito no anel predefinido à volta do palco. Assim que um retorno é movido à mão, acrescentar ou remover canais de efeito deixa as posições como estão; isto faz com que voltem a seguir o número de canais.
  - [ ] OK    Fix: 

- **`settingsReturnCushion`**
  - EN: Blocks of cushion on the effect return rings (Auto = the ledger decides). Applies at the next Processing start.
  - PT: Blocos de margem nos anéis de retorno dos efeitos (Auto = o registo decide). Aplica-se no próximo arranque do Processing.
  - [ ] OK    Fix: 

- **`settingsWorkerThreads`**
  - EN: Number of effects worker threads (-1 = automatic, the reverb-feed rule). Applies at the next Processing start.
  - PT: Número de threads de trabalho dos efeitos (-1 = automático, a regra do envio de reverb). Aplica-se no próximo arranque do Processing.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Long-press to solo this effect return.
  - PT: Premir longamente para pôr este retorno de efeito em solo.
  - [ ] OK    Fix: 

- **`soloEffects`**
  - EN: Long-press to solo the effect returns: the direct signal is muted.
  - PT: Premir longamente para pôr os retornos de efeitos em solo: o sinal direto é silenciado.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Effects Configuration to file (overwrite with confirmation).
  - PT: Guardar a configuração de efeitos em ficheiro (substituição com confirmação).
  - [ ] OK    Fix: 

- **`tapLevel`**
  - EN: This tap's level.
  - PT: Nível deste tap.
  - [ ] OK    Fix: 

- **`tapTime`**
  - EN: This tap's delay time. In Pattern mode the pattern sets it and the slider follows; moving it switches to Manual, starting every tap from the pattern's times.
  - PT: Tempo de atraso deste tap. No modo Pattern é o padrão que o define e o slider acompanha-o; movê-lo passa a Manual, com cada tap a partir dos tempos do padrão.
  - [ ] OK    Fix: 

- **`tremBypass`**
  - EN: Bypass the tremolo module.
  - PT: Contornar o módulo de tremolo.
  - [ ] OK    Fix: 

- **`tremDepth`**
  - EN: Tremolo depth in dB (0 - 60 dB).
  - PT: Profundidade do tremolo em dB (0 - 60 dB).
  - [ ] OK    Fix: 

- **`tremMix`**
  - EN: Dry/wet mix of the tremolo (wet %).
  - PT: Mistura seco/molhado do tremolo (% molhado).
  - [ ] OK    Fix: 

- **`tremRate`**
  - EN: Tremolo rate (0.05 - 20 Hz).
  - PT: Velocidade do tremolo (0,05 - 20 Hz).
  - [ ] OK    Fix: 

- **`tremShape`**
  - EN: Blend the tremolo LFO from sine (0) to triangle (1).
  - PT: Mistura o LFO do tremolo de seno (0) a triângulo (1).
  - [ ] OK    Fix: 

## `effects.labels`

- **`returnsHome`**
  - EN: An effect return always comes home: the movement travels as an offset, and the position you set is never overwritten.
  - PT: Um retorno de efeito volta sempre a casa: o movimento viaja como um deslocamento e a posição que definiu nunca é sobrescrita.
  - [ ] OK    Fix: 

## `effects.messages`

- **`assignedGroup`**
  - EN: Effect {channel} assigned to {group}
  - PT: Efeito {channel} atribuído a {group}
  - [ ] OK    Fix: 

- **`cleared`**
  - EN: Effect chain cleared.
  - PT: Cadeia de efeitos esvaziada.
  - [ ] OK    Fix: 

- **`clearedAll`**
  - EN: Every effect chain cleared.
  - PT: Todas as cadeias de efeitos esvaziadas.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Effects configuration loaded.
  - PT: Configuração de efeitos carregada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Effects configuration saved.
  - PT: Configuração de efeitos guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - PT: Erro: {error}
  - [ ] OK    Fix: 

- **`groupMuteNeedsGroup`**
  - EN: This effect is not in a link group, so there is no group to mute.
  - PT: Este efeito não está num grupo de ligação, por isso não há grupo para silenciar.
  - [ ] OK    Fix: 

- **`relayoutDone`**
  - EN: Every effect return is back on the default ring.
  - PT: Todos os retornos de efeito foram de novo dispostos no anel predefinido.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Select a project folder first.
  - PT: Selecione primeiro uma pasta de projeto.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Effect {channel} removed from its link group
  - PT: Efeito {channel} retirado do seu grupo de ligação
  - [ ] OK    Fix: 

## `effects.sends`

- **`announce.forbidden`**
  - EN: an effect cannot feed itself
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.into`**
  - EN: into effect
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.off`**
  - EN: off
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.on`**
  - EN: on
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fieldClosed`**
  - EN: The channels of the matrix have changed: the level being typed was not applied.
  - PT: Os canais da matriz mudaram: o nível que estava a ser escrito não foi aplicado.
  - [ ] OK    Fix: 

- **`gesture.level`**
  - EN: Effect Send Level
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.toggle`**
  - EN: Effect Send Switch
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: Click a cell to switch a send; drag up or down to set its level (Shift = fine), or right-click to type it in dB. With the arrow keys: Enter or Space switches, + and - move the level. Rows: every input, then every effect return. Columns: every effect. The hatched diagonal is an effect feeding itself, which is refused.
  - PT: Clique numa célula para ligar/cortar um envio; arraste para cima ou para baixo para definir o seu nível (Shift = fino), ou clique com o botão direito para o escrever em dB. Com as setas do teclado: Enter ou Espaço liga ou corta, + e - mudam o nível. Linhas: todas as entradas e depois todos os retornos de efeito. Colunas: todos os efeitos. A diagonal tracejada é um efeito a alimentar-se a si próprio, o que é recusado.
  - [ ] OK    Fix: 

## `effects.settings`

- **`note`**
  - EN: Everything here except the Loop guard switch applies at the next Processing start: the engine reads these settings when it prepares.
  - PT: Tudo aqui, exceto o interruptor Loop guard, é aplicado no próximo arranque do Processing: o motor lê estas definições quando se prepara.
  - [ ] OK    Fix: 

## `eq.status`

- **`off`**
  - EN: EQ OFF
  - PT: EQ DESLIGADO
  - [ ] OK    Fix: 

- **`on`**
  - EN: EQ ON
  - PT: EQ LIGADO
  - [ ] OK    Fix: 

## `fileManager.dialogs`

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - PT: Selecionar pasta de projeto
  - [ ] OK    Fix: 

## `fileManager.errors`

- **`backupFailed`**
  - EN: Could not back up {file} into {folder}, so it was not saved: the file on disk is unchanged.
  - PT: Não foi possível fazer uma cópia de segurança de {file} em {folder}, por isso não foi guardado: o ficheiro no disco não foi alterado.
  - [ ] OK    Fix: 

- **`backupNotFound`**
  - EN: Backup not found
  - PT: Cópia de segurança não encontrada
  - [ ] OK    Fix: 

- **`channelListMismatchNotConfirmed`**
  - EN: Load refused: the channel list in {path} differs from this session and the load was not confirmed.
  - PT: Carregamento recusado: a lista de canais em {path} difere da desta sessão e o carregamento não foi confirmado.
  - [ ] OK    Fix: 

- **`configStateInvalid`**
  - EN: Config state is invalid
  - PT: Estado de configuração inválido
  - [ ] OK    Fix: 

- **`failedApply`**
  - EN: Failed to apply: {sections}
  - PT: Falha ao aplicar: {sections}
  - [ ] OK    Fix: 

- **`failedCreateFolder`**
  - EN: Failed to create project folder: {path}
  - PT: Falha ao criar a pasta do projeto: {path}
  - [ ] OK    Fix: 

- **`failedCreateValueTree`**
  - EN: Failed to create ValueTree from XML: {path}
  - PT: Falha ao criar o ValueTree a partir do XML: {path}
  - [ ] OK    Fix: 

- **`failedCreateXML`**
  - EN: Failed to create XML from state
  - PT: Falha ao criar o XML a partir do estado
  - [ ] OK    Fix: 

- **`failedParseXML`**
  - EN: Failed to parse XML file: {path}
  - PT: Falha ao analisar o ficheiro XML: {path}
  - [ ] OK    Fix: 

- **`failedWriteFile`**
  - EN: Failed to write file: {path}. The file on disk is unchanged.
  - PT: Falha ao escrever o ficheiro: {path}. O ficheiro no disco não foi alterado.
  - [ ] OK    Fix: 

- **`fileNotFound`**
  - EN: File not found: {path}
  - PT: Ficheiro não encontrado: {path}
  - [ ] OK    Fix: 

- **`invalidConfigStructure`**
  - EN: Invalid configuration file structure
  - PT: Estrutura do ficheiro de configuração inválida
  - [ ] OK    Fix: 

- **`noEffectDataInFile`**
  - EN: No effects data found in file
  - PT: Não foram encontrados dados de efeitos no ficheiro
  - [ ] OK    Fix: 

- **`noInputDataInFile`**
  - EN: No input data found in file
  - PT: Não foram encontrados dados de entrada no ficheiro
  - [ ] OK    Fix: 

- **`noInputDataInSnapshot`**
  - EN: No input data in snapshot
  - PT: Sem dados de entrada no snapshot
  - [ ] OK    Fix: 

- **`noLFOPresetDataInFile`**
  - EN: No LFO preset data found in file
  - PT: Nenhum dado de preset LFO encontrado no ficheiro
  - [ ] OK    Fix: 

- **`noNetworkDataInFile`**
  - EN: No network data found in file
  - PT: Não foram encontrados dados de rede no ficheiro
  - [ ] OK    Fix: 

- **`noNetworkSections`**
  - EN: No network sections found in file
  - PT: Não foram encontradas secções de rede no ficheiro
  - [ ] OK    Fix: 

- **`noOutputDataInFile`**
  - EN: No output data found in file
  - PT: Não foram encontrados dados de saída no ficheiro
  - [ ] OK    Fix: 

- **`noProjectFolder`**
  - EN: No project folder specified
  - PT: Nenhuma pasta de projeto especificada
  - [ ] OK    Fix: 

- **`noReverbDataInFile`**
  - EN: No reverb data found in file
  - PT: Não foram encontrados dados de reverberação no ficheiro
  - [ ] OK    Fix: 

- **`noScopeDataInTemplate`**
  - EN: No scope data found in template file
  - PT: Não foram encontrados dados de âmbito no ficheiro de modelo
  - [ ] OK    Fix: 

- **`noSystemDataInFile`**
  - EN: No valid system data found in file: {path}
  - PT: Não foram encontrados dados de sistema válidos no ficheiro: {path}
  - [ ] OK    Fix: 

- **`noValidProjectFolder`**
  - EN: No valid project folder
  - PT: Nenhuma pasta de projeto válida
  - [ ] OK    Fix: 

- **`prefixEffects`**
  - EN: Effects: 
  - PT: Efeitos: 
  - [ ] OK    Fix: 

- **`prefixInputs`**
  - EN: Inputs: 
  - PT: Entradas: 
  - [ ] OK    Fix: 

- **`prefixNetwork`**
  - EN: Network: 
  - PT: Rede: 
  - [ ] OK    Fix: 

- **`prefixOutputs`**
  - EN: Outputs: 
  - PT: Saídas: 
  - [ ] OK    Fix: 

- **`prefixReverbs`**
  - EN: Reverbs: 
  - PT: Reverberações: 
  - [ ] OK    Fix: 

- **`prefixSystem`**
  - EN: System: 
  - PT: Sistema: 
  - [ ] OK    Fix: 

- **`reservedSnapshotName`**
  - EN: Not a usable snapshot name: {name}. Windows reserves it for a device (CON, PRN, AUX, NUL, COM1-9, LPT1-9), or it holds one of < > " | ? * or a control character.
  - PT: Nome de snapshot inutilizável: {name}. O Windows reserva-o para um dispositivo (CON, PRN, AUX, NUL, COM1-9, LPT1-9), ou contém um dos caracteres < > " | ? * ou um caractere de controlo.
  - [ ] OK    Fix: 

- **`snapshotDoesNotExist`**
  - EN: Snapshot does not exist
  - PT: O snapshot não existe
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot not found
  - PT: Snapshot não encontrado
  - [ ] OK    Fix: 

- **`snapshotNotFoundNamed`**
  - EN: Snapshot not found: {name}
  - PT: Snapshot não encontrado: {name}
  - [ ] OK    Fix: 

- **`unusableSnapshotName`**
  - EN: Not a usable snapshot name: {name}. A name cannot contain /, \ or :
  - PT: Nome de snapshot inválido: {name}. Um nome não pode conter /, \ nem :
  - [ ] OK    Fix: 

## `fileManager.warnings`

- **`listsDiffer`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check their hardware patch, then store the complete config.
  - PT: system.xml e {file} têm listas de canais diferentes ({channels}). O espetáculo tem-nos todos: verifique o patch de hardware e depois guarde a configuração completa.
  - [ ] OK    Fix: 

- **`listsDifferNoPatch`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check them, then store the complete config.
  - PT: system.xml e {file} têm listas de canais diferentes ({channels}). O espetáculo tem-nos todos: verifique-os e depois guarde a configuração completa.
  - [ ] OK    Fix: 

- **`noLastShow`**
  - EN: No show is opened: there is no last show to open.
  - PT: Nenhum espetáculo aberto: não há um último espetáculo para abrir.
  - [ ] OK    Fix: 

- **`noShowAt`**
  - EN: No show is opened: there is none at {path}
  - PT: Nenhum espetáculo aberto: não há nenhum em {path}
  - [ ] OK    Fix: 

- **`notOpened`**
  - EN: (not opened)
  - PT: (não aberto)
  - [ ] OK    Fix: 

## `headTrackerSetup`

- **`checkingDongle`**
  - EN: Written. Waiting for the dongle to answer...
  - PT: Escrito. À espera da resposta do dongle...
  - [ ] OK    Fix: 

- **`checkingUnit`**
  - EN: Written. Waiting for the dongle to hear the head unit...
  - PT: Escrito. À espera de que o dongle ouça a unidade de cabeça...
  - [ ] OK    Fix: 

- **`dongleCurrent`**
  - EN: Dongle: firmware {version}
  - PT: Dongle: firmware {version}
  - [ ] OK    Fix: 

- **`dongleIncompatible`**
  - EN: The connected dongle does not work with this app. Set it up again.
  - PT: O dongle ligado não funciona com esta aplicação. Volte a prepará-lo.
  - [ ] OK    Fix: 

- **`dongleOther`**
  - EN: Dongle: firmware {version}. This app brings {wanted}: set the dongle up again, and all head units too.
  - PT: Dongle: firmware {version}. Esta aplicação inclui {wanted}: volte a preparar o dongle e todas as unidades de cabeça.
  - [ ] OK    Fix: 

- **`dongleSilent`**
  - EN: The firmware is written, but the dongle does not answer. Disconnect it, connect it again, and close other programs that use it.
  - PT: O firmware está escrito, mas o dongle não responde. Desligue-o, volte a ligá-lo e feche outros programas que o usem.
  - [ ] OK    Fix: 

- **`dongleWorks`**
  - EN: The dongle works, with firmware {version}. Label it, because all boards look the same. Now set up the head units.
  - PT: O dongle funciona, com o firmware {version}. Coloque-lhe uma etiqueta, porque todas as placas são iguais. Agora prepare as unidades de cabeça.
  - [ ] OK    Fix: 

- **`found`**
  - EN: Board found on {drive}. What should it be?
  - PT: Placa encontrada em {drive}. O que deve ser?
  - [ ] OK    Fix: 

- **`foundNoSensor`**
  - EN: Board found on {drive}. It has no motion sensor, so it can only be a dongle.
  - PT: Placa encontrada em {drive}. Não tem sensor de movimento, por isso só pode ser um dongle.
  - [ ] OK    Fix: 

- **`intro`**
  - EN: Makes a Seeed XIAO nRF52840 Sense into the dongle, which stays on the computer, or into a head unit. Connect one board by USB and press its reset button (RST) twice quickly.
  - PT: Transforma uma Seeed XIAO nRF52840 Sense no dongle, que fica no computador, ou numa unidade de cabeça. Ligue uma placa por USB e prima duas vezes rapidamente o botão de reset (RST).
  - [ ] OK    Fix: 

- **`noDongle`**
  - EN: No dongle connected.
  - PT: Nenhum dongle ligado.
  - [ ] OK    Fix: 

- **`noDrive`**
  - EN: If no board is found, try another USB cable: many only carry power.
  - PT: Se não for encontrada nenhuma placa, experimente outro cabo USB: muitos só transportam energia.
  - [ ] OK    Fix: 

- **`noUnits`**
  - EN: No head unit is heard. One with other firmware may not be: set it up again.
  - PT: Nenhuma unidade de cabeça é ouvida. Uma com outro firmware pode não o ser: volte a prepará-la.
  - [ ] OK    Fix: 

- **`notChecked`**
  - EN: The firmware is written, but could not be checked: no dongle was connected. With one, the head unit appears below.
  - PT: O firmware está escrito, mas não foi possível verificá-lo: não havia nenhum dongle ligado. Com um, a unidade de cabeça aparece abaixo.
  - [ ] OK    Fix: 

- **`otherBoard`**
  - EN: The board on {drive} is not a XIAO nRF52840 ({board}).
  - PT: A placa em {drive} não é uma XIAO nRF52840 ({board}).
  - [ ] OK    Fix: 

- **`otherDongle`**
  - EN: The firmware is written, but the dongle that answers has firmware {version}. Is another dongle connected?
  - PT: O firmware está escrito, mas o dongle que responde tem o firmware {version}. Há outro dongle ligado?
  - [ ] OK    Fix: 

- **`receiverOff`**
  - EN: USB head trackers are switched off in the settings file (headtrackUsbEnabled).
  - PT: Os rastreadores de cabeça USB estão desativados no ficheiro de definições (headtrackUsbEnabled).
  - [ ] OK    Fix: 

- **`several`**
  - EN: More than one board is in setup mode. Leave only one connected.
  - PT: Há mais do que uma placa em modo de preparação. Deixe apenas uma ligada.
  - [ ] OK    Fix: 

- **`unitSilent`**
  - EN: The firmware is written, but the dongle does not hear the head unit. Keep it powered and near the dongle, and try again.
  - PT: O firmware está escrito, mas o dongle não ouve a unidade de cabeça. Mantenha-a alimentada e perto do dongle e tente de novo.
  - [ ] OK    Fix: 

- **`unitSilentOldDongle`**
  - EN: The firmware is written, but the dongle has firmware {version} and may not hear the head unit. Set up the dongle with {wanted} too.
  - PT: O firmware está escrito, mas o dongle tem o firmware {version} e pode não ouvir a unidade de cabeça. Prepare também o dongle com {wanted}.
  - [ ] OK    Fix: 

- **`unitWorks`**
  - EN: Head unit {unit} works, with firmware {version}. Label it with this name: it is now in the Head Tracking list.
  - PT: A unidade de cabeça {unit} funciona, com o firmware {version}. Coloque-lhe uma etiqueta com este nome: já está na lista Head Tracking.
  - [ ] OK    Fix: 

- **`unitsHeard`**
  - EN: Head units heard: {units}
  - PT: Unidades de cabeça ouvidas: {units}
  - [ ] OK    Fix: 

- **`versionNote`**
  - EN: This app brings firmware {version}. Set up the dongle and all head units with it: boards with different firmware may not hear each other.
  - PT: Esta aplicação inclui o firmware {version}. Prepare com ele o dongle e todas as unidades de cabeça: placas com firmware diferente podem não se ouvir.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for a board in setup mode...
  - PT: À espera de uma placa em modo de preparação...
  - [ ] OK    Fix: 

- **`writeFailed`**
  - EN: The firmware could not be written ({reason}). Press the board's reset button twice quickly and try again.
  - PT: Não foi possível escrever o firmware ({reason}). Prima duas vezes rapidamente o botão de reset da placa e tente de novo.
  - [ ] OK    Fix: 

- **`writing`**
  - EN: Writing the firmware. Leave the board connected...
  - PT: A escrever o firmware. Deixe a placa ligada...
  - [ ] OK    Fix: 

## `help.admOsc`

- **`body`**
  - EN: ADM-OSC is a protocol aiming to improve interoperability for spatial sound. It sends Cartesian positions (X, Y, Z) or polar values (AED for Azimuth, Elevation, Distance) from the console or from a DAW's automation curves.\nData is sent normalised:\n- between -1.0 and 1.0 for X, Y and Z;\n- between 0.0 to 1.0 for distance,\n- between -180° to 180° for Azimuth\n- between -90° to 90° for elevation.\nThe origin point can be moved and the mapping can also be adjusted in different segments for the inner and outer parts of the stage.\nWhen dragging the handles on the graphs, holding the shift key will apply symmetrical adjustments on the opposite side.
  - PT: Mapeamentos ADM-OSC\n\nADM-OSC é um protocolo que visa melhorar a interoperabilidade do som espacial. Envia posições cartesianas (X, Y, Z) ou valores polares (AED para Azimute, Elevação, Distância) do console ou das curvas de automação de uma DAW.\nOs dados são enviados normalizados:\n- entre -1.0 e 1.0 para X, Y e Z;\n- entre 0.0 e 1.0 para distância,\n- entre -180° e 180° para Azimute\n- entre -90° e 90° para elevação.\nO ponto de origem pode ser movido e o mapeamento pode ser ajustado em diferentes segmentos para as partes interna e externa do palco.\nAo arrastar as alças nos gráficos, segurar a tecla Shift aplica ajustes simétricos no lado oposto.
  - [ ] OK    Fix: 

- **`title`**
  - EN: ADM-OSC Mappings
  - PT: ADM-OSC Mappings
  - [ ] OK    Fix: 

## `help.automOtion`

- **`body`**
  - EN: One time movement can also be programmed and triggered manually or triggered by sound level.\nThe coordinates are either relative from the start position or absolute relative to the origin point.\nThe input can either stay at the end position or revert to the starting position.\nInput position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.\nFor audio level triggering select the sound level above which the movement will start. When the sound drops below the reset level the movement will be rearmed, ready to be triggered again. New movement automation will not be possible while the input is moving.
  - PT: Movimentos únicos podem ser programados e disparados manualmente ou por nível de som.\nAs coordenadas são relativas da posição inicial ou absolutas em relação ao ponto de origem.\nA entrada pode ficar na posição final ou voltar à posição inicial.\nA posição não pode ser alterada durante o movimento, mas a interação mudará o deslocamento de posição.\nPara disparo por nível de áudio, selecione o limiar. Quando o som cair abaixo do nível de reinício, o movimento será rearmado.
  - [ ] OK    Fix: 

- **`title`**
  - EN: AutomOtion
  - PT: AutomOtion
  - [ ] OK    Fix: 

## `help.binaural`

- **`body`**
  - EN: The Binaural renderer is used for:\n- listening to a rough spatial mix on headphones,\n- creating a mix for stereo output,\n- listening to a single soloed track through the spatial processing.\nThis may take the place of your master mix if it's only feeding headphones and media mix.\n\nRender Mode selects the algorithm: ORTF (legacy) emulates a virtual microphone pair; Structural HRTF is a parametric head model (adjust Head Radius to your head); SOFA file renders measured HRTFs — the built-in SADIE II KU100 set or your own SOFA files imported into the project.\n\nOrbit and Head Yaw are two different things, and it matters. Orbit is WHERE YOU SIT: it moves the listener around a circle of Listener Distance about the stage origin, always facing the origin. It does not turn your head — it walks you around the room, so every source changes distance and gets louder or quieter. Head Yaw turns you on the spot from that seat. The Map shows the listener as a head glyph so you can see which one you moved.\n\nHead Tracking rotates the scene with your head so it stays anchored to the stage. Select Webcam (camera-based, no extra hardware) or, when a USB receiver is connected, a head tracker itself — every tracker in range appears as its own entry. Look at the stage center and press Set Zero to calibrate; the Head Yaw dial and the live readout below the selector both follow the tracker. Yaw is measured from your seat, so zero always means facing the origin and changing Orbit re-aims the tracker's zero with you. Manual orientation uses the yaw/pitch/roll values from the Listener Geometry panel (head glyph button) instead.\n\nIn the HRTF modes the spatialised reverb is also rendered at the node positions (studio preview only, balanced by the reverb level); the listener placement (orbit, sideways offset, ear height) lives in the Listener Geometry panel. Note ORTF (legacy) ignores the sideways offset and ear height and always uses 1.5 m, so switching between it and an HRTF mode can move the listener. Delay and level settings allow you to eventually match the sound at the FOH position.
  - PT: Renderizador Binaural\n\nO Binaural Renderer é usado para:\n- ouvir uma mixagem espacial aproximada em fones de ouvido,\n- criar uma mixagem para saída estéreo,\n- ouvir uma faixa solo através do processamento espacial.\nPode substituir sua mixagem master se alimentar apenas fones e mixagem de mídia.\nA posição de escuta pode ser ajustada em profundidade a partir do ponto de origem e em orientação. As configurações de atraso e nível permitem igualar o som na posição FOH.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Binaural Renderer
  - PT: Binaural Renderer
  - [ ] OK    Fix: 

## `help.clusters`

- **`body`**
  - EN: Clusters are groups of inputs that can be manipulated and animated as a whole.\nEach input can only be part of one cluster.\nEach cluster can only have one input with tracking fully enabled. Then this input will become the reference points for the cluster.\nIf no input with tracking is part of the cluster then there are two modes for the reference point of the cluster. Either the first input assigned in the list becomes the reference or the barycentre, in other words the center of gravity or the middle of the shape formed by the assigned inputs.\nAll inputs of the clusters can be moved by dragging the reference point. The individual inputs (other than a first input that would be a reference point) can still be adjusted individually. Dragging an input with tracking activated that is also a reference point for a cluster will affect its position offset and the position of the other inputs of the cluster normally.\nAll inputs in a cluster can be rotated or scaled around the reference point.\nAll clusters can be assigned an animation via an LFO. The positions X, Y and Z, the rotation and scale of the cluster can be controlled. The LFO has a period and a phase setting. Each individual parameter has shape, amplitude, rate and phase. The LFO settings can be assigned to pads for a quick recall. A right click will store the LFO parameters to a pad. Double clicking the top of the pad will allow to edit the name of the preset. Clicking or tapping a pad will recall the settings whether the LFO is running or not, but it will not start it if is isn't. A double click/tap will load and start the LFO.\nAll input clusters share the same set of LFO presets.
  - PT: Clusters são grupos de entradas que podem ser manipulados e animados como um conjunto.\nCada entrada só pode pertencer a um cluster.\nCada cluster pode ter apenas uma entrada com tracking totalmente habilitado, que se torna o ponto de referência.\nSe não houver entrada com tracking, há dois modos de referência: a primeira entrada atribuída ou o baricentro das entradas.\nTodas as entradas podem ser movidas arrastando o ponto de referência. Entradas individuais podem ser ajustadas separadamente. Arrastar uma entrada com tracking ativado que também é ponto de referência afetará seu deslocamento de posição e a posição das outras entradas do cluster normalmente.\nTodas as entradas de um cluster podem ser rotacionadas ou escaladas ao redor do ponto de referência.\nTodos os clusters podem receber animação via LFO. Posições X, Y, Z, rotação e escala podem ser controladas. Configurações LFO podem ser atribuídas a pads. Um clique direito armazenará os parâmetros LFO em um pad. Duplo clique no topo do pad permite editar o nome do preset. Um clique ou toque recupera as configurações esteja o LFO rodando ou não, mas não o iniciará. Um duplo clique/toque carregará e iniciará o LFO.\nTodos os clusters compartilham o mesmo conjunto de presets LFO.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Clusters
  - PT: Clusters
  - [ ] OK    Fix: 

## `help.diagnostics`

- **`body`**
  - EN: The diagnostic tools are hidden by default: long-press the Diagnostics button below to show or hide them. They appear automatically when the previous session did not shut down cleanly.\nTo send feedback or report a problem, click Report Issue: it opens the project's GitHub issue tracker in your browser. Describe what happened, what you expected and the steps to reproduce it, then attach the exported diagnostic data.\nExport Logs copies the useful data to a WFS-DIY-logs folder at the location you choose: the logs of the current and up to five previous sessions, plus the application settings file. Attach this folder (or a zip of it) to your report.\nThe session logs contain start-up information (application version, operating system, CPU, channel counts), project loading, network activity and errors. No audio is ever recorded.\nOpen Log Folder shows the raw session logs on disk (the WFS-DIY/logs folder in the user application data directory), useful to find a specific session.\nCopy System Info puts a short summary on the clipboard — application version, operating system, CPU and the current audio device with its sample rate and buffer size — ready to paste into an issue.
  - PT: As ferramentas de diagnóstico estão ocultas por predefinição: uma pressão longa no botão Diagnostics mostra-as ou oculta-as. Aparecem automaticamente se a sessão anterior não terminou corretamente.\nPara enviar comentários ou reportar um problema, clique em «Reportar problema» (Report Issue): o issue tracker GitHub do projeto abre no navegador. Descreva o que aconteceu, o que esperava e os passos para reproduzir, e anexe os dados de diagnóstico exportados.\n«Exportar logs» (Export Logs) copia os dados úteis para uma pasta WFS-DIY-logs no local que escolher: os logs da sessão atual e de até cinco sessões anteriores, mais o ficheiro de definições da aplicação. Anexe esta pasta (ou um zip dela) ao seu relatório.\nOs logs de sessão contêm informações de arranque (versão da aplicação, sistema operativo, CPU, número de canais), o carregamento de projetos, a atividade de rede e os erros. Nunca é gravado áudio.\n«Abrir pasta de logs» (Open Log Folder) mostra os logs em bruto no disco (pasta WFS-DIY/logs nos dados de aplicação do utilizador), útil para encontrar uma sessão específica.\n«Copiar info do sistema» (Copy System Info) coloca um breve resumo na área de transferência — versão da aplicação, sistema operativo, CPU e o dispositivo de áudio atual com a sua taxa de amostragem e tamanho do buffer — pronto a colar num issue.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Diagnostics & Feedback
  - PT: Diagnóstico e feedback
  - [ ] OK    Fix: 

## `help.effects`

- **`body`**
  - EN: An effects channel is a chain of eleven modules (distortion, two EQs, two dynamics, chorus/flanger, phaser, tremolo, reverb, multitap delay, bitcrusher) fed by inputs and by other effects through the sends matrix. Its output is a RETURN placed on the stage like an input: it renders through the WFS arrays from its own position, with the same feed orientation, attenuation law and mutes an input has.\nThe header mirrors the Reverb tab: channel selector, name, map visibility, Edit on Map, Solo Effects, Mute, Solo and the emergency Clear (long-press; hold Ctrl to clear every chain). The three dots are the engine's word on this channel: loop guard tripped, part of a feedback cycle, fed by an input (the entry point of its bunch).\nLink groups are not like reverbs, which are one system: a channel in a group shares its chain (order, bypasses, module parameters) with the other members by each member's link mode - Absolute copies, Relative keeps the offset, Off receives nothing - while its movements, sends, mutes and position never propagate. Ctrl-drag any control to edit this channel alone. Mute Group mutes every member once and leaves each independently editable.
  - PT: Um canal de efeitos é uma cadeia de onze módulos (distorção, dois EQ, duas dinâmicas, chorus/flanger, phaser, tremolo, reverberação, delay multitap, bitcrusher) alimentada pelas entradas e por outros efeitos através da matriz de envios. A sua saída é um RETORNO colocado no palco como uma entrada: é reproduzido pelos arrays WFS a partir da sua própria posição, com a mesma orientação, lei de atenuação e silenciamentos de uma entrada.\nO cabeçalho reproduz o do separador Reverb: seletor de canal, nome, visibilidade no mapa, Edit on Map, Solo Effects, Mute, Solo e Clear de emergência (premir longamente; mantenha Ctrl para esvaziar todas as cadeias). Os três indicadores dão o estado do motor para este canal: proteção de ciclo ativada, parte de um ciclo de realimentação, alimentado por uma entrada (ponto de entrada do seu conjunto).\nOs grupos de ligação não são como as reverberações, que formam um único sistema: um canal num grupo partilha a sua cadeia (ordem, bypass, parâmetros dos módulos) com os outros membros segundo o modo de ligação de cada um — Absolute copia, Relative mantém a diferença, Off não recebe nada —, enquanto os seus movimentos, envios, silenciamentos e posição nunca se propagam. Arraste qualquer controlo com Ctrl para editar só este canal. Mute Group silencia cada membro uma vez e deixa cada um editável separadamente.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects
  - PT: Efeitos
  - [ ] OK    Fix: 

## `help.effectsChain`

- **`body`**
  - EN: The strip shows the eleven modules in their current order: click a tile to edit that module, drag it left or right to move it in the chain. The dot on a tile says whether the module is ON, the bar shows its output level (gain reduction for Dynamics). The badge above says who else hears an edit; beside it the chain bypass (click-free, latency held) and the chain's latency.\nEach module's controls come from the CSV that documents them. The EQs add an interactive display and six band strips with Flatten and per-band Reset long-presses; the Dynamics add a gain-reduction meter; the delay adds its eight tap rows (dormant taps and Pattern-mode times dimmed); the reverb adds models and presets: the Model menu picks the reverb itself (FDN, Plate, Modulated Hall or Shimmer) and only that model's controls are shown, and a preset sets the model, the early reflections and the room at once - editing any of those values turns it back to Custom, while Tone and Mix stay as you set them.
  - PT: A faixa mostra os onze módulos pela sua ordem atual: clique num mosaico para editar esse módulo, arraste-o para a esquerda ou para a direita para o mover na cadeia. O ponto de um mosaico indica se o módulo está ON, a barra mostra o seu nível de saída (redução de ganho nas Dynamics). O emblema acima indica quem mais ouve uma edição; a seu lado ficam o bypass da cadeia (sem estalidos, latência mantida) e a latência da cadeia.\nOs controlos de cada módulo provêm do CSV que os documenta. Os EQ acrescentam um visor interativo e seis faixas de banda com Flatten e Reset por banda em pressão longa; as Dynamics acrescentam um medidor de redução de ganho; o delay acrescenta as suas oito linhas de taps (taps inativos e tempos do modo Pattern esbatidos); a reverberação acrescenta modelos e presets: o menu Model escolhe a própria reverberação (FDN, Plate, Modulated Hall ou Shimmer) e só são mostrados os controlos desse modelo, e um preset define de uma só vez o modelo, as reflexões iniciais e a sala - editar qualquer desses valores volta a pô-lo em Custom, enquanto Tone e Mix ficam como os definiu.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Chain
  - PT: Cadeia de Efeitos
  - [ ] OK    Fix: 

## `help.effectsMovements`

- **`body`**
  - EN: The LFO and AutomOtion of an effect return, laid out as the Inputs tab lays out the same two blocks. Both travel as OFFSETS the calculation engine adds to the authored position, and the two add to each other: the return always comes home, and the position you set is never overwritten.\nThere is no Stay/Return (a movement that ended somewhere else would move the room itself), no gyrophone (a return has no brightness cone to rotate) and no jitter. The feed geometry follows the base position; only the return follows base + offsets.
  - PT: O LFO e a AutomOtion de um retorno de efeito, dispostos como o separador Inputs dispõe os mesmos dois blocos. Ambos viajam como DESLOCAMENTOS que o motor de cálculo soma à posição definida, e os dois somam-se entre si: o retorno volta sempre a casa e a posição que definiu nunca é sobrescrita.\nNão há Stay/Return (um movimento que terminasse noutro sítio moveria a própria sala), nem gyrophone (um retorno não tem cone de brilho para rodar) nem jitter. A geometria do envio segue a posição base; só o retorno segue base + deslocamentos.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Movements
  - PT: Movimentos de Efeitos
  - [ ] OK    Fix: 

## `help.effectsSends`

- **`body`**
  - EN: The whole sends matrix, not one row: every input and every effect return as a source row, every effect as a destination column. Click a cell to switch a send, drag up or down to set its level (Shift = fine), right-click to type the level in dB, use the wheel to nudge. The hatched diagonal is an effect feeding itself, which is refused.\nThe selected effect's column is highlighted and the two buttons switch every send into it. A green badge marks a column fed by an input - the entry point of its bunch - and an amber one a column inside a feedback cycle. The loop guard (Settings) mutes a feed that runs away; Clear on the header flushes a chain that already has.
  - PT: A matriz de envios completa, não uma só linha: cada entrada e cada retorno de efeito como linha de origem, cada efeito como coluna de destino. Clique numa célula para ligar/cortar um envio, arraste para cima ou para baixo para definir o seu nível (Shift = fino), clique com o botão direito para escrever o nível em dB, use a roda para ajustar. A diagonal tracejada é um efeito a alimentar-se a si próprio, o que é recusado.\nA coluna do efeito selecionado fica realçada e os dois botões ligam ou cortam todos os envios para ela. Um emblema verde marca uma coluna alimentada por uma entrada - o ponto de entrada do seu conjunto - e um âmbar uma coluna dentro de um ciclo de realimentação. O loop guard (Settings) silencia uma alimentação que dispara; Clear no cabeçalho esvazia uma cadeia que já disparou.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Matrix
  - PT: Matriz de Efeitos
  - [ ] OK    Fix: 

## `help.effectsSettings`

- **`body`**
  - EN: The nine settings every effects channel shares: the eight link-group names and the mode a NEW channel is stamped with; whether effects feed each other geometrically or through the matrix alone; the worker threads, the return cushion, the loop guard and its ceiling, the longest delay any chain may buffer, and the compute device of the feed stage.\nEverything here except the loop-guard switch applies at the next Processing start, because the engine reads these settings when it prepares. Re-layout (long-press) lays every effect return out on the default ring again and hands the positions back to the application.
  - PT: As nove definições partilhadas por todos os canais de efeitos: os oito nomes dos grupos de ligação e o modo com que um NOVO canal é criado; se os efeitos se alimentam uns aos outros geometricamente ou só através da matriz; as threads de trabalho, a margem de retorno, o loop guard e o seu limite, o atraso mais longo que qualquer cadeia pode guardar em buffer e o dispositivo de cálculo do andar de envio.\nTudo aqui, exceto o interruptor do loop guard, é aplicado no próximo arranque do Processing, porque o motor lê estas definições quando se prepara. Re-layout (pressão longa) dispõe de novo todos os retornos de efeito no anel predefinido e devolve as posições à aplicação.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Settings
  - PT: Configurações de Efeitos
  - [ ] OK    Fix: 

## `help.floorReflections`

- **`body`**
  - EN: Simulating the floor reflections improves the naturalness of the sound. We don't expect sounds to play in a soundproof anechoic chamber. This setting helps recreate the expected floor reflections.\nThe level of the floor reflections can be adjusted as well as the low cut and the high frequency shelf filters. Diffusion adds a bit of chaos to simulate the unevenness of the floor.
  - PT: Reflexões do Chão\n\nSimular as reflexões do chão melhora a naturalidade do som. Não esperamos que sons sejam reproduzidos em uma câmara anecoica à prova de som. Esta configuração ajuda a recriar as reflexões do chão esperadas.\nO nível das reflexões do chão pode ser ajustado, assim como os filtros de corte baixo e shelf de altas frequências. A difusão adiciona um pouco de caos para simular as irregularidades do chão.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Floor Reflections
  - PT: Floor Reflections
  - [ ] OK    Fix: 

## `help.gradientMap`

- **`body`**
  - EN: Gradient maps allow to control attenuation, height and high frequency filtering (shelf with a smooth slope centered at 1kHz) depending on the X, Y position. For example, you can fade out a sound when entering a certain zone, you can have high frequency roll-off when moving away from the front of the stage, you can automatically adjust the height of an actor even when they are standing on elevated platforms without having to control height manually.\nThere are three layers for attenuation, height and HF shelf. They can be toggled on and off and they also can be hidden. The focused layer will look dimmed if disabled. Unfocused layers will look dimmed if active and only the shape outlines will be visible if they are deactivated.\nEach layer has a mapping control for white and black to adjust the range of the effect. The curve setting adjusts the transition.\nEach layer can have editable shapes (rectangle, ellipse or polygon) with either a single shade of grey, a linear gradient or a radial gradient. End points of the gradients can be adjusted.\nWhen creating a polygon click for each corner. Double-clicking will create a last corner and close the shape.\nDouble-clicking an existing point on a rectangle or a polygon will remove this corner. Double-clicking on a side will add a new point.\nThe scale and rotation of each shape can be edited for its center or from the origin point.\nWhen enabled the corner points of the rectangles and polygons can also be edited individually.\nShapes and layers can be copied to another layer on the same input or any other input.\nGradient map settings are stored in the input files.
  - PT: Mapas de Gradiente\n\nOs mapas de gradiente permitem controlar atenuação, altura e filtragem de alta frequência (shelf com inclinação suave centrada em 1kHz) dependendo da posição X, Y. Por exemplo, você pode atenuar um som ao entrar em uma zona, aplicar roll-off de altas frequências ao se afastar da frente do palco ou ajustar automaticamente a altura de um ator em plataformas elevadas.\nHá três camadas: atenuação, altura e shelf HF. Podem ser ativadas/desativadas e ocultadas.\nCada camada tem controles de mapeamento branco e preto para ajustar o alcance do efeito. A configuração de curva ajusta a transição.\nCada camada pode ter formas editáveis (retângulo, elipse ou polígono) com cinza uniforme, gradiente linear ou radial.\nAo criar um polígono, clique para cada vértice. Duplo clique fecha a forma.\nDuplo clique em um ponto o remove. Duplo clique em um lado adiciona um ponto.\nFormas e camadas podem ser copiadas.\nAs configurações são armazenadas nos arquivos de entrada.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Gradient Maps
  - PT: Gradient Maps
  - [ ] OK    Fix: 

## `help.inputAdvanced`

- **`body`**
  - EN: - Sidelines and Fringe enable muting when an input comes close to the limits of a rectangular stage (except downstage).\n- Tracking can be enabled and the ID of the tracker can be selected. The amount of smoothing on the position can also be adjusted.\n- Maximum Speed can be engaged and the speed limit adjusted. The system will apply a gradual acceleration and deceleration when the movement starts and finishes. When Path is enabled, the system will track the path followed by the input and will not go in a straight line to the final position. This is especially handy if movements have to be operated manually.\n- Height Factor lets you work in 2D, when set to 0%, or full 3D, when set at 100%, and anything in between. It's the ratio of the height in the level and delay calculations. If you wish to use floor reflections, set it to 100% and use the parallax correction of the output parameters.
  - PT: - As Linhas laterais e a Zona de transição permitem o silenciamento quando uma entrada se aproxima das margens de um palco retangular (exceto a margem da frente, lado do público).\n- O Tracking pode ser ativado e o ID do tracker selecionado. A suavização da posição também pode ser ajustada.\n- A Velocidade Máxima pode ser ativada e o limite de velocidade ajustado. O sistema aplicará uma aceleração e desaceleração graduais no início e no fim do movimento. Quando o modo Trajetória está ativo, o sistema seguirá o caminho percorrido pela entrada e não irá em linha reta para a posição final. É particularmente útil se os movimentos forem operados manualmente.\n- O Fator de Altura permite trabalhar em 2D, quando definido a 0%, ou em 3D completo, quando definido a 100%, e tudo no meio. É a proporção da altura nos cálculos de nível e atraso. Se quiser usar Floor Reflections, defina-o a 100% e use a correção de paralaxe nos parâmetros de saída.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Controls
  - PT: Controles avançados
  - [ ] OK    Fix: 

## `help.inputBasic`

- **`body`**
  - EN: Inputs have a wide variety of settings to account for different situations necessitating realistic sound reinforcement or creative tools for sound design.\n- Input level can be adjusted.\n- Inputs can be delayed or they can try to take into account specific latency (digital processing of wireless transmission or digital effects) and compensate for it to better align the amplification and the acoustic sound.\n- Minimal Latency can be toggled instead of Acoustic Precedence. On the other hand this tries to let the sound out through the system as soon as possible. The system scans this input's feeds to the outputs for lowest delay and subtracts it from all delays and bypasses additional Haas effect. Here the idea would be to beat the acoustic sound on stage to try and place a sound in a slightly different position by altering the location first perceived.\n- The location (position and offset) for any input can be given in Cartesian, Cylindrical or Spherical coordinates independently from the stage shape or other channels.\n- The position can be constrained to the dimensions of the stage in Cartesian coordinates or to a specific distance range in polar coordinates.\n- Flip will take symmetrical position for the given coordinate around the origin point.\n- The joystick and vertical slider allow relative control of the position.\n- Inputs can be assigned to a cluster to group them for coordinated movements.
  - PT: As entradas dispõem de uma grande variedade de configurações para se adaptar a diferentes situações que requerem reforço sonoro realista ou ferramentas criativas para design sonoro.\n- O nível de entrada pode ser ajustado.\n- As entradas podem ser atrasadas ou tentar considerar uma latência específica (processamento digital de transmissão sem fio ou efeitos digitais) e compensá-la para alinhar melhor a amplificação e o som acústico.\n- A Minimal Latency pode ser ativada em vez da Acoustic Precedence. Isso tenta enviar o som através do sistema o mais rápido possível. O sistema analisa os envios desta entrada para as saídas buscando o menor atraso e o subtrai de todos os atrasos, contornando o efeito Haas adicional.\n- A posição (posição e offset) pode ser dada em coordenadas Cartesianas, Cilíndricas ou Esféricas independentemente da forma do palco ou outros canais.\n- A posição pode ser restringida às dimensões do palco em coordenadas Cartesianas ou a uma faixa de distância específica em coordenadas polares.\n- Flip tomará a posição simétrica para a coordenada dada ao redor do ponto de origem.\n- O joystick e o controle deslizante vertical permitem controle relativo da posição.\n- As entradas podem ser atribuídas a um cluster para agrupá-las em movimentos coordenados.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Inputs Basic Parameters
  - PT: Parâmetros básicos de entradas
  - [ ] OK    Fix: 

## `help.inputEffectSends`

- **`body`**
  - EN: This input's sends into the effect channels, one strip per effect: the same cells as the Effects Matrix of the Effects tab, seen from the input.\nThe fader sets the send level (-92 to 0 dB), a click on the value below it lets you type it, and the button switches the send on or off without touching the level, so a send can be muted and brought back at the level it had. The two buttons above switch every send of this input at once.\nAn effect this input feeds is an entry point of its bunch. What the effect does next - its chain, its position on stage and its sends into other effects - is set on the Effects tab.
  - PT: Os envios desta entrada para os canais de efeito, uma faixa por efeito: as mesmas células da Effects Matrix do separador Effects, vistas a partir da entrada.\nO fader define o nível de envio (-92 a 0 dB), um clique no valor por baixo permite escrevê-lo, e o botão liga ou corta o envio sem tocar no nível, pelo que um envio pode ser silenciado e reposto no nível que tinha. Os dois botões em cima actuam sobre todos os envios desta entrada de uma vez.\nUm efeito alimentado por esta entrada é um ponto de entrada do seu grupo. O que o efeito faz a seguir - a sua cadeia, a sua posição no palco e os seus envios para outros efeitos - ajusta-se no separador Effects.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effect Sends
  - PT: Envios para efeitos
  - [ ] OK    Fix: 

## `help.inputHF`

- **`body`**
  - EN: When talking away, the timbre of a voice will sound less bright. Reproducing this was the initial goal here even though we usually want to have support for voices when not addressing the audience or in bi-frontal configurations. This can be put to good use for creative effects such as having a brighter reverb on a dampened direct sound.\nThe orientation of the input in azimuth and in pitch can be set as well as the angle where the high frequencies will not be filtered.\nThe HF Shelf will set the maximum attenuation in the back of the input. There is a smooth fade (like a cosine curve) from full brightness in front to damped at the rear.
  - PT: Ao falar virando-se, o timbre de uma voz soa menos brilhante. Reproduzir isso era o objetivo inicial aqui, embora geralmente queiramos ter suporte para vozes quando não se dirigem ao público ou em configurações bi-frontais. Isso pode ser usado para efeitos criativos como ter uma reverberação mais brilhante sobre um som direto atenuado.\nA orientação da entrada em azimute e em elevação pode ser definida assim como o ângulo onde as altas frequências não serão filtradas.\nO HF Shelf definirá a atenuação máxima na parte traseira da entrada. Há um fade suave (como uma curva cosseno) do brilho total na frente à atenuação atrás.
  - [ ] OK    Fix: 

- **`title`**
  - EN: High Frequency Directivity
  - PT: Diretividade de alta frequência
  - [ ] OK    Fix: 

## `help.inputLevel`

- **`body`**
  - EN: There are two level attenuation models. One where the level decreases with the distance by a given ratio in dB/m. Otherwise the level is halved each time the distance doubles. This might be more realistic, but it may be too loud close to the source or not give enough focus. The former may be less physically accurate, it offers usually better control to have a more even and stable mix.
  - PT: Existem dois modelos de atenuação de nível. Um onde o nível diminui com a distância por uma proporção dada em dB/m. Alternativamente o nível é reduzido pela metade cada vez que a distância dobra. Este último pode ser mais realista, mas pode ser muito alto perto da fonte ou não dar foco suficiente. O primeiro pode ser menos preciso fisicamente, mas geralmente oferece melhor controle para uma mixagem mais uniforme e estável.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Level Adjustments
  - PT: Ajustes de nível
  - [ ] OK    Fix: 

## `help.inputMutes`

- **`body`**
  - EN: You can set for each output array a specific attenuation for the selected input.\nYou can mute each send to any output individually. There are macros to speed up the process.
  - PT: Atenuação por array e mutes de saída\n\nVocê pode definir para cada array de saída uma atenuação específica para a entrada selecionada.\nVocê pode mutar cada envio para qualquer saída individualmente. Há macros disponíveis para acelerar o processo.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Array Attenuation and Output Mutes
  - PT: Array Attenuation and Output Mutes
  - [ ] OK    Fix: 

## `help.lfo`

- **`body`**
  - EN: Input position can be automated. The LFO can control X, Y and Z position coordinates individually as well as the rotation of HF directivity (gyrophone).\nAdjust the global period and phase for the LFO.\nFor X, Y and Z coordinates select a shape, amplitude, rate and phase as desired. A circle in the XY plane would have sine for shape for X and for Y and an offset of ±90° between the two. A square would be the same but with keystone shapes.\nInput position can be moved while the LFO is running.
  - PT: A posição de entrada pode ser automatizada. O LFO pode controlar as coordenadas X, Y e Z individualmente e a rotação da diretividade HF (girofone).\nAjuste o período e a fase globais do LFO.\nPara X, Y e Z selecione forma, amplitude, taxa e fase. Um círculo no plano XY usaria forma senoidal para X e Y com ±90° de defasagem.\nA posição pode ser movida enquanto o LFO está funcionando.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Input LFO
  - PT: LFO de Entrada
  - [ ] OK    Fix: 

## `help.liveSource`

- **`body`**
  - EN: A loud source on stage may not need much reinforcement through the nearby speakers. Imagine an opera singer near the edge of the stage. Normally the level distribution would make the level louder near the input position. But if it is already loud enough we should be able to not over-amplify it. This function manages this.\nThe radius and shape describe how to attenuate the level for a specific source for speakers within the radius of influence of this input. There are various shapes: a V shaped linear effect; a U shape for fast decrease within the radius; a tight V effect or a mix of the previous (sine).\nThe attenuation can be constant or level dependent like a local compression reacting to transients and to average RMS level.
  - PT: Atenuador de Fonte Ao Vivo\n\nUma fonte potente no palco pode não precisar de reforço através dos alto-falantes próximos. Imagine um cantor de ópera perto da borda do palco. Normalmente a distribuição de nível tornaria o som mais alto perto da posição de entrada. Mas se já estiver alto o suficiente, não devemos sobre-amplificar. Esta função gerencia isso.\nO raio e a forma descrevem como atenuar o nível para os alto-falantes dentro do raio de influência desta fonte. Há várias formas: um efeito linear em V; um U para diminuição rápida; um V apertado ou uma mistura dos anteriores (seno).\nA atenuação pode ser constante ou dependente de nível, como uma compressão local que reage a transientes e ao nível RMS médio.
  - [ ] OK    Fix: 

- **`legendAttenuation`**
  - EN: attenuation
  - PT: atenuação
  - [ ] OK    Fix: 

- **`legendLinear`**
  - EN: linear
  - PT: linear
  - [ ] OK    Fix: 

- **`legendLog`**
  - EN: log
  - PT: log
  - [ ] OK    Fix: 

- **`legendMaxAttenuation`**
  - EN: maximum attenuation
  - PT: atenuação máxima
  - [ ] OK    Fix: 

- **`legendNoAttenuation`**
  - EN: no attenuation
  - PT: sem atenuação
  - [ ] OK    Fix: 

- **`legendPosition`**
  - EN: position of the source
  - PT: posição da fonte
  - [ ] OK    Fix: 

- **`legendRadius`**
  - EN: radius
  - PT: raio
  - [ ] OK    Fix: 

- **`legendSine`**
  - EN: sine
  - PT: seno
  - [ ] OK    Fix: 

- **`legendSquare`**
  - EN: square x²
  - PT: quadrado x²
  - [ ] OK    Fix: 

- **`title`**
  - EN: Live Source Tamer
  - PT: Live Source Tamer
  - [ ] OK    Fix: 

## `help.map`

- **`body`**
  - EN: - A left click on an input or a cluster will allow to move it by dragging it. A single finger touch will do the same.\n- A left click with the shift key pressed will add or remove inputs to the selection. A double tap and drag will act the same way.\n- A left click drag will draw a selection rectangle to select multiple inputs and clusters at the same time.\n- A left double-click or tap will reset the position offset of the input.\n- A long left click or press (0.7 to 1.2 s) with no movement will switch to the input tab with the focus on the selected input on release. Moving away cancels it even if you come back, and it is ignored for 3 s after moving or editing a marker.\n- A left click away from any input will clear the selection.\n- A right click and drag will pan the view of the map. A two finger drag with no selected input or cluster will do the same if your operating system supports multitouch.\n- The mouse wheel will zoom in and out. A two finger pinch with no selected input or cluster will also zoom in and out.\n- With stereo inputs selected the mouse wheel turns their image axis instead of zooming: 5° per notch, 1° with Shift held. Hold Ctrl/Cmd to zoom as usual.\n- A middle click will reset the view to fit the stage on the map display. There is also a dedicated set of buttons to reset the view to fit all inputs and to fit the stage respectively.\n- Selected inputs and clusters can also be moved with the arrow keys for X and Y and with the PageUp and PageDown keys for height. Hardware controllers can be used too.\n- When an input is touched, a second finger nearby can rotate the input directivity and adjust the height by pinching if your operating system allows multitouch interaction.\n- When a cluster is touched, a second finger nearby can rotate the cluster and scale it by pinching.\n- When a stereo input is touched, holding Shift makes the second finger act on the stereo image instead: rotating changes the image axis and pinching changes the width.\n- The button under the levels toggle suspends every second-finger edit on inputs and clusters. Pan, zoom and reverb pair mirroring keep working. It is not saved.\n- With a Space Mouse, holding Shift while a stereo input is selected makes the twist change the image axis and the pull/push change the width, both the same way round as the second finger: pull up to spread, push down to narrow. Shift with XY still moves the input.\n- Pressing L with stereo inputs selected locks or unlocks their image orientation. Locked, the pair spreads house left/right turned by the Axis value alone and no longer follows the source around the origin.\n- Inputs, output arrays and the reverb nodes can be hidden on the map.\n- Inputs can also be locked to prevent selecting and moving them on the map. They will still be moved by clusters, network commands, tracking and hardware controllers.\n- All reverb nodes can be moved on the map if this is enabled on the reverb tab. Holding the Ctrl/Cmd key will move each pair of reverb nodes in symmetry.\n- Inputs with offsets, LFO or with speed regulation will have a temporary position marker. But the point of interaction will remain the normal marker.\n- The Live Source Tamer radius will be displayed around input when activated.\n- There is a toggle to display the audio level for the inputs and outputs on the map tab, that's active when the audio processing is running.\n- The Edit Shapes button opens the drawing tools: lines, polygons, rectangles, ellipses and freehand outlines, each with a colour, width, dashes and a label. They are visual aids only, saved with the system configuration and shown on the remote tablet. Shapes copy to and from the gradient maps in place; an open line is closed with a straight edge there.
  - PT: - Clique esquerdo em uma entrada ou cluster para movê-lo arrastando.\n- Clique esquerdo com Shift adiciona ou remove entradas da seleção.\n- Clique esquerdo arrastado desenha um retângulo de seleção.\n- Duplo clique redefine o deslocamento de posição.\n- Clique ou toque longo (0,7 a 1,2 s) sem movimento alterna, ao soltar, para a aba da entrada selecionada. Afastar-se cancela-o, mesmo que volte, e o gesto é ignorado durante 3 s após mover ou editar um marcador.\n- Clique fora de qualquer entrada limpa a seleção.\n- Clique direito arrastado desloca a vista do mapa. Arrasto com dois dedos também.\n- A roda do mouse faz zoom. Pinça com dois dedos também.\n- Com entradas estéreo selecionadas, a roda do mouse gira o eixo da imagem em vez de fazer zoom: 5° por entalhe, 1° com Shift. Mantenha Ctrl/Cmd para fazer zoom como habitualmente.\n- Clique do botão do meio redefine a vista.\n- Setas movem X/Y, PageUp/Down a altura.\n- Um segundo dedo pode rotacionar a diretividade e ajustar a altura.\n- Em clusters, um segundo dedo pode rotacionar e escalar.\n- Numa entrada estéreo tocada, com Shift premido o segundo dedo atua sobre a imagem estéreo: rodar altera o eixo da imagem e o gesto de pinça altera a largura.\n- O botão abaixo do que exibe os níveis de áudio suspende todas as edições com o segundo dedo em entradas e clusters. O deslocamento da vista, o zoom e o movimento de pares de nós de reverberação em simetria continuam a funcionar. Não é guardado.\n- Com um Space Mouse, mantendo Shift com uma entrada estéreo selecionada, a torção altera o eixo da imagem e puxar/empurrar altera a largura, no mesmo sentido que o segundo dedo: puxar para cima alarga, empurrar para baixo estreita. Shift com XY continua a mover a entrada.\n- Premir L com entradas estéreo selecionadas bloqueia ou desbloqueia a orientação da imagem. Bloqueada, o par abre para a esquerda/direita da sala, rodado apenas pelo valor de Eixo, e deixa de seguir a fonte em torno da origem.\n- Entradas, arrays de saída e nós de reverberação podem ser ocultados.\n- Entradas podem ser bloqueadas.\n- Nós de reverberação podem ser movidos. Ctrl/Cmd move pares em simetria.\n- O raio do Live Source Tamer é exibido quando ativado.\n- Os níveis de áudio podem ser exibidos no mapa.\n- O botão Edit Shapes abre as ferramentas de desenho: linhas, polígonos, retângulos, elipses e contornos à mão livre, cada um com cor, espessura, tracejado e rótulo. São apenas auxílios visuais, salvos com a configuração do sistema e mostrados no tablet remoto. As formas podem ser copiadas de e para os mapas de gradiente na mesma posição; lá uma linha aberta é fechada com um segmento reto.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Map
  - PT: Mapa
  - [ ] OK    Fix: 

## `help.mcp`

- **`body`**
  - EN: The MCP server lets an AI assistant (Claude Desktop, Claude Code, ChatGPT with custom connectors) read and write the parameters of this WFS-DIY session over a local network connection.\n\nWhat the AI can do:\n• Read live state: channel counts, names, positions, attenuations, EQs, snapshots, clusters, the full parameter surface.\n• Move sources, rename channels, set cluster assignments, adjust the array layout, place outputs and reverbs.\n• Run guided workflows (system tuning walkthroughs, troubleshooting localization, snapshot management) via prepared prompt templates.\n\nOperator controls on this row:\n• AI: ON / OFF — master switch. When OFF every AI tool call is refused; when ON the AI works under the rules below.\n• AI critical actions: blocked / ALLOWED — the destructive actions (deleting snapshots, resetting DSP, changing channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.\n• Open AI History — scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.\n• The MCP URL button copies the server URL to the clipboard for AI clients that take a URL directly.\n\nOperator awareness:\n• Every AI action is recorded with origin tags. The AI History window shows the full timeline; per-row × reverses an action with its dependents.\n• If you manually adjust a parameter the AI just moved, the AI is notified and will not blindly retry. You always have the last word.\n• The Cmd/Ctrl+Alt+Z and Cmd/Ctrl+Alt+Y shortcuts undo and redo the last AI change without affecting your manual edits (which use plain Ctrl+Z as usual).\n\nTo add this server to Claude Desktop:\n  1. Open Settings → Developer → Edit Config.\n  2. Paste the JSON snippet below into claude_desktop_config.json (merge into the existing mcpServers block if you already have one).\n  3. Restart Claude Desktop. The server appears as 'wfs-diy' in the tools menu.\n\nTo add to Claude Code, run:\n  claude mcp add wfs-diy <url> -t http\n\nThe URL changes if you switch network interface or if the server falls back to a different port. The URL button on this row always reflects the live URL.
  - PT: Servidor IA / MCP\n\nO MCP Server permite a um assistente de IA (Claude Desktop, Claude Code, ChatGPT com conetores personalizados) ler e escrever os parâmetros desta sessão WFS-DIY através de uma ligação de rede local.\n\nO que a IA pode fazer:\n• Ler o estado em direto: número de canais, nomes, posições, atenuações, EQ, snapshots, clusters, toda a superfície de parâmetros.\n• Mover fontes, renomear canais, definir atribuições de clusters, ajustar a disposição de arrays, posicionar saídas e reverberações.\n• Executar fluxos guiados (assistentes de afinação do sistema, resolução de problemas de localização, gestão de snapshots) através de modelos de prompt preparados.\n\nControlos do operador nesta linha:\n• IA: ON / OFF — interruptor principal. Quando OFF, cada chamada IA é recusada; quando ON, a IA opera segundo as regras abaixo.\n• Ações IA críticas: bloqueadas / PERMITIDAS — as ações destrutivas (eliminar snapshots, repor DSP, alterar o número de canais) estão bloqueadas por defeito. Clicar para as permitir durante 5 minutos; o preenchimento vermelho esvazia ao expirar a janela, depois bloqueia automaticamente.\n• Abrir Histórico IA — cronologia rolável de cada alteração recente da IA com anular/refazer por linha.\n• O botão URL MCP copia o URL do servidor para a área de transferência para clientes IA que aceitem um URL diretamente.\n\nVigilância do operador:\n• Cada ação IA é registada com etiquetas de origem. A janela Histórico IA mostra a cronologia completa; o × por linha reverte uma ação com as suas dependências.\n• Se ajustar manualmente um parâmetro que a IA acabou de mover, a IA é notificada e não retentará às cegas. Tem sempre a última palavra.\n• Os atalhos Cmd/Ctrl+Alt+Z e Cmd/Ctrl+Alt+Y anulam e refazem a última alteração da IA sem afetar as suas edições manuais (que usam Ctrl+Z normal).\n\nPara adicionar este servidor ao Claude Desktop:\n  1. Abrir Definições → Programador → Editar configuração.\n  2. Colar o trecho JSON abaixo em claude_desktop_config.json (fundir no bloco mcpServers existente, se já tiver um).\n  3. Reiniciar o Claude Desktop. O servidor aparece como 'wfs-diy' no menu de ferramentas.\n\nPara adicionar ao Claude Code, executar:\n  claude mcp add wfs-diy <url> -t http\n\nO URL muda se mudar de Network Interface ou se o servidor recorrer a uma porta diferente. O botão URL nesta linha reflete sempre o URL em direto.
  - [ ] OK    Fix: 

- **`copyButton`**
  - EN: Copy Config
  - PT: Copiar configuração
  - [ ] OK    Fix: 

- **`copyConfirm`**
  - EN: MCP config JSON copied to clipboard
  - PT: Configuração MCP JSON copiada para a área de transferência
  - [ ] OK    Fix: 

- **`title`**
  - EN: AI / MCP Server
  - PT: AI / MCP Server
  - [ ] OK    Fix: 

## `help.network`

- **`body`**
  - EN: The system can communicate through several network protocols, (UDP or TCP) using OSC. OSC query can be enabled to allow the clients to discover the possible OSC paths and subscribe to some parameter updates.\nThe IP of the local machine corresponding to the selected network interface is shown. The incoming TCP and UDP ports as well as the OSC Query port.\nThere are a few specialised OSC clients such as:\n- Remote for the Android application for multitouch operation and for remote control.\n- QLab that can send data and that can also be programmed directly from the application.\n- ADM-OSC for control from consoles and DAW (see specific help).\nThe data can be filtered to only allow the data from the recorded IP addresses or to allow any client sending on the correct ports.\nThere is a Log window to see what data comes in or out, filter by the type of protocol, client and so on.\nThere is also a locator function to find a lost remote Android tablet. It will flash and sound the alarm on the missing device.
  - PT: O sistema pode comunicar através de vários protocolos de rede (UDP ou TCP) usando OSC. OSC Query pode ser habilitado para permitir que os clientes descubram os caminhos OSC possíveis e se inscrevam em atualizações de parâmetros.\nO IP da máquina local correspondente à interface de rede selecionada é mostrado. As portas TCP e UDP de entrada e a porta OSC Query.\nExistem alguns clientes OSC especializados como:\n- Remote para a aplicação Android para operação multitoque e controle remoto.\n- QLab que pode enviar dados e ser programado diretamente pela aplicação.\n- ADM-OSC para controle de consoles e DAW (ver ajuda específica).\nOs dados podem ser filtrados. Uma janela de Log mostra os dados de entrada e saída.\nHá também uma função de localização para encontrar tablets Android perdidos.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Network
  - PT: Rede
  - [ ] OK    Fix: 

## `help.outputAdvanced`

- **`body`**
  - EN: There are a few parameters to help you adjust to the acoustic sound.\nMost of these parameters are set for whole arrays unless the propagation mode is switched to off for this output in the array. Relative change can also be selected after a specific setting.\n- Orientation and On/Off Angles define what inputs each speaker will amplify. By default the speakers are pointing to the audience, away from the stage. Inputs in the green sector will be amplified, but not the ones in front of the speaker, in the red sector. There is a fade between both sectors. For sub-bass speakers which usually come in limited numbers and locations, opening all the way to the maximum will allow you to have all inputs possibly picked up by the subwoofers.\n- HF Damping simulates the loss of high frequency with distance. Speakers close to the listeners can have more than speakers away from the stage and the listeners.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied. Again for Sub-bass in case you only have two and don't want to lose too much level or have hot-spots it may be wise to lower this setting to 50%.\n- Minimal Latency allows or excludes this speaker from Minimal Latency processing. When allowed, the output is scanned for the smallest calculated delay and, once the setting is engaged on an input, the delay for that input through this speaker is reduced.\n- Live Source Attenuation allows or excludes this speaker from the level reduction of nearby inputs that have this setting enabled. This may not be necessary for speakers away from the audience or for sub-bass.\n- Floor Reflections allows or excludes this speaker from the reflections applied to the signal, such as sub-bass and flown arrays...
  - PT: Existem alguns parâmetros para ajudá-lo a se ajustar ao som acústico.\nA maioria destes parâmetros é definida para arrays inteiros a menos que o modo de propagação esteja desativado para esta saída. Mudança relativa também pode ser selecionada após uma configuração específica.\n- Orientação e Ângulos On/Off definem quais entradas cada alto-falante amplificará. Por padrão os alto-falantes apontam para o público, de costas para o palco. Entradas no setor verde serão amplificadas, mas não as que estão na frente do alto-falante, no setor vermelho. Há um fade entre os dois setores. Para sub-graves, abrir completamente ao máximo permitirá incluir todas as entradas.\n- A Atenuação HF simula a perda de altas frequências com a distância.\n- A porcentagem de Distance attenuation define quanta da atenuação calculada é aplicada. Para sub-graves pode ser prudente reduzir para 50%.\n- A Minimal Latency ativa a varredura do menor atraso calculado.\n- A Atenuação Live Source ativa a redução de nível de entradas próximas.\n- As Reflexões de Piso ativam se as reflexões são aplicadas ao sinal para esta saída como sub-graves e arrays suspensos...
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Parameters
  - PT: Parâmetros avançados
  - [ ] OK    Fix: 

## `help.outputs`

- **`body`**
  - EN: The design of the WFS system has to do with the right choice of equipment and their position. Here is a guide to help you with the design and the tuning of your arrays.\nAn array is a line (straight or curved) of speakers. This is one of the most important concepts in WFS adapted to sound reinforcement and for creative sound design.\nA rule of thumb would be that each listener should hear three speakers of an array to have enough psycho-acoustic cues to feel the direction each sound is coming from. There will be a sweet spot to find between the distance between the speakers and the listeners, their spacing and coverage angle. This is especially true for short range arrays, a.k.a front fills. Speakers with a 120° coverage angle can be spaced by the same distance between the array and the first row of listeners. The number of speakers also depends on the sound pressure level. When placed as a flown array, trapezoidal/asymmetric horns with wide coverage angle (120°) below axis and narrow coverage (60°) on axis will give good coverage for seat rows a bit too far from the ground array and will have enough throw to reach 20m or 30m away while avoiding the walls of the venue where they would create reflections that give away the position of the speakers to the ears of the listeners. Most of the time for larger venues coaxial (elliptical or conical horns) have not enough reach and require one or more delay lines. They are more suited for smaller venues with few rows of seats.\nThe positioning of the speakers in the system can be done through the 'Wizard of OutZ' and the editable presets it has.
  - PT: O design do sistema WFS tem a ver com a escolha certa de equipamentos e seu posicionamento. Aqui está um guia para ajudá-lo com o design e afinação dos seus arrays.\nUm array é uma linha (reta ou curva) de alto-falantes. Este é um dos conceitos mais importantes em WFS adaptado ao reforço sonoro e design sonoro criativo.\nComo regra geral, cada ouvinte deve ouvir três alto-falantes de um array para ter pistas psicoacústicas suficientes para sentir a direção de cada som. Haverá um ponto ótimo entre a distância entre os alto-falantes e os ouvintes, seu espaçamento e ângulo de cobertura. Alto-falantes com ângulo de cobertura de 120° podem ser espaçados pela mesma distância entre o array e a primeira fila. O número também depende do nível de pressão sonora. Como array suspenso, cornetas trapezoidais/assimétricas com ângulo amplo (120°) abaixo do eixo e estreito (60°) no eixo darão boa cobertura e alcance de 20-30m evitando reflexões nas paredes. Alto-falantes coaxiais geralmente não têm alcance suficiente para grandes locais e requerem linhas de atraso.\nO posicionamento pode ser feito através do 'Wizard of OutZ' e seus presets editáveis.
  - [ ] OK    Fix: 

- **`title`**
  - EN: WFS Array Design
  - PT: Design de arrays WFS
  - [ ] OK    Fix: 

## `help.overview`

- **`body`**
  - EN: This WFS spatial sound processor aims to be a tool for natural sound reinforcement and also a creative tool opening new avenues for writing sound in space.\nSome parameters are straightforward: place sound (Map, Tracking, Speed Limiting, Gradient Maps...), work its shape (Attenuation Profile) and its acoustic presence (Directivity, Floor Reflections), give it a one-off motion (AutomOtion) or a repetitive movement (L.F.O). In some cases amplification should be limited around loud sources on stage (Live Source Tamer). All of these functionalities can be stored and recalled internally or with the help of QLab. On the other side the system allows real-time interaction to trigger and move samples, move large clusters of inputs manually or thanks to easily recallable LFO presets.
  - PT: Este processador espacial WFS pretende ser uma ferramenta para reforço sonoro natural e também uma ferramenta criativa abrindo novos caminhos para escrever som no espaço.\nAlguns parâmetros são diretos: posicionar som (Mapa, Tracking, Limitação de velocidade, Gradient Maps...), trabalhar sua forma (Perfil de atenuação) e sua presença acústica (Diretividade, Reflexões do piso), dar-lhe um movimento pontual (AutomOtion) ou repetitivo (L.F.O). Em alguns casos a amplificação deve ser limitada ao redor de fontes potentes no palco (Live Source Tamer). Todas essas funcionalidades podem ser armazenadas e recuperadas internamente ou com a ajuda do QLab. Por outro lado o sistema permite interação em tempo real para disparar e mover amostras, mover grandes clusters de entradas manualmente ou graças a presets LFO facilmente recuperáveis.
  - [ ] OK    Fix: 

- **`dontShow`**
  - EN: Don't show this again
  - PT: Não mostrar novamente
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Overview
  - PT: Visão geral do sistema
  - [ ] OK    Fix: 

## `help.parallax`

- **`body`**
  - EN: Each speaker points more or less clearly at a listener. To calculate the delay for an input for each speaker, let's consider the distance from the input to this listener, we can also calculate the distance the sound from the speaker to this listener. To match the time of arrival of both we need to apply the difference in the aforementioned distances as a delay for this input and this speaker. This gives greater stability when inputs are moved on stage and especially when they move upstage, away from the edge of the stage. This also can enable the synthesis of floor reflections. This setting can be tuned for finer adjustments, rather than simply measured. Use your ears!
  - PT: Cada alto-falante aponta mais ou menos claramente para um ouvinte. Para calcular o atraso para uma entrada para cada alto-falante, consideramos a distância da entrada a este ouvinte, também podemos calcular a distância do som do alto-falante a este ouvinte. Para igualar o tempo de chegada de ambos devemos aplicar a diferença das distâncias mencionadas como atraso. Isso dá maior estabilidade quando as entradas são movidas no palco e especialmente quando se afastam da borda. Isso também pode permitir a síntese de reflexões de piso. Esta configuração pode ser ajustada finamente, em vez de simplesmente medida. Confie nos seus ouvidos!
  - [ ] OK    Fix: 

- **`title`**
  - EN: Parallax Correction
  - PT: Correção de paralaxe
  - [ ] OK    Fix: 

## `help.reverb`

- **`body`**
  - EN: Reverb helps blur the actual reflections of the speakers in the acoustic space. Without some reverb the listener might perceive the sound missing some depth because the reflections of the speakers in the acoustic of the room gives away their positions and all sounds might feel as coming from the plane of the speakers.\nPlace the reverb node according to the number of channels and the geometry of the stage and listening area, and the positions of speakers. If necessary the return position can be offset from the feed position.\nOther parameters are very similar to Outputs' and Inputs'.
  - PT: A reverberação ajuda a difundir as reflexões dos alto-falantes.\nPosicione os nós de acordo com a geometria do palco.\nOutros parâmetros são semelhantes aos de Saídas e Entradas.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb
  - PT: Reverberação
  - [ ] OK    Fix: 

## `help.reverbAlgo`

- **`body`**
  - EN: There are three built-in reverb types inside this spatial sound processor:\n- SDN (Scattered Delay Network): The sound bounces between every reverb node which act as reflecting surfaces. This reverb algorithm favours an odd number of nodes that should not have too much symmetry. This helps reduce the artifacts of the reverb or any metallic sounding resonance.\n- FDN (Feedback Delay Network): Each reverb node functions as a separate reverb processor with a classical reverb algorithm. Place nodes around the stage and eventually around the audience. Inputs are sent to each node in a similar fashion as with outputs. The return signal from the reverb is then distributed like other inputs to all outputs.\n- IR (Impulse Response): This is a classical convolution reverb. You can load audio samples as impulse responses. Each reverb node can share the same IR or they can have different ones. Place nodes around the stage and eventually around the audience.\nThe node positions can be adjusted directly on the map. The Ctrl/Cmd key will move a reverb node pair in symmetry.
  - PT: Três tipos de reverberação estão integrados neste processador de som espacial:\n- SDN (Scattered Delay Network): O som reflete entre cada nó de reverberação que atua como superfícies refletoras. Este algoritmo favorece um número ímpar de nós sem muita simetria, para reduzir artefatos ou ressonâncias metálicas.\n- FDN (Feedback Delay Network): Cada nó funciona como um processador de reverberação separado com um algoritmo clássico. Posicione nós ao redor do palco e eventualmente ao redor do público.\n- IR (Resposta ao Impulso): Reverberação por convolução clássica. Você pode carregar amostras de áudio como respostas ao impulso. Cada nó pode compartilhar a mesma IR ou usar diferentes.\nAs posições dos nós podem ser ajustadas diretamente no mapa. A tecla Ctrl/Cmd move um par de nós em simetria.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Algorithms
  - PT: Algoritmos de Reverberação
  - [ ] OK    Fix: 

## `help.reverbFeed`

- **`body`**
  - EN: Pre-processing sending of the input channels to the reverb nodes.\n- Orientation and On/Off Angles define what inputs each reverb node will receive. Inputs in the green sector will be picked-up, but not the ones in front in the red sector. There is a fade between both sectors.\n- HF Damping simulates the loss of high frequency with distance.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied.\n- Minimal Latency toggles whether the output is scanned for the smallest calculated delay and also if the setting once engaged on an input will reduce the delay for that input through this reverb node.\n- Live Source Attenuation toggles the reduction of level of nearby input if they have this setting enabled.
  - PT: Alimentação de Reverberação\n\nEnvio de pré-processamento dos Input Channels para os nós.\n- Orientação e ângulos On/Off definem quais entradas cada nó recebe.\n- Amortecimento HF simula a perda de alta frequência.\n- Percentagem de atenuação de distância define a atenuação aplicada.\n- Minimal Latency determina se o menor atraso é usado.\n- Atenuação de Live Source reduz o nível de entradas próximas.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Feed
  - PT: Reverb Feed
  - [ ] OK    Fix: 

## `help.reverbPostProc`

- **`body`**
  - EN: Includes a 4-band EQ and an Expander that looks at the signal entering the reverb processor to reduce long reverb tails when the inputs are quiet.
  - PT: Inclui um EQ de 4 bandas e um Expansor que observa o sinal entrando no processador de reverberação para reduzir caudas longas de reverberação quando as entradas estão em silêncio.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Post-Processing
  - PT: Pós-Processamento de Reverberação
  - [ ] OK    Fix: 

## `help.reverbPreProc`

- **`body`**
  - EN: Includes a 4-band EQ and a Compressor to remove transients which might excite the reverb processor a bit too much.
  - PT: Inclui um EQ de 4 bandas e um Compressor para remover transientes que poderiam excitar demais o processador de reverberação.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Pre-Processing
  - PT: Pré-Processamento de Reverberação
  - [ ] OK    Fix: 

## `help.reverbReturn`

- **`body`**
  - EN: Post-processing sending to the speakers.\n- Distance Attenuation defines the level drop per meter to the speakers.\n- Common Attenuation will look for the lowest attenuation and keep only a percentage of this level drop and apply this across all other outputs.\n- Mutes and Mute Macros allow to prevent a reverb channel from feeding an output. For instance it may not be necessary to send reverb to sub-bass speakers.
  - PT: Retorno de Reverberação\n\nPós-processamento enviado aos alto-falantes.\n- Atenuação de Distância define a queda de nível por metro.\n- Atenuação Comum mantém uma percentagem da menor atenuação.\n- Mutes impedem um canal de reverberação de alimentar uma saída.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Return
  - PT: Reverb Return
  - [ ] OK    Fix: 

## `help.sampler`

- **`body`**
  - EN: The sampler allows to trigger samples and interact with them in real time.\nThe sampler when enabled on a track will replace the live input at all times.\nSeveral samplers can be assigned to different inputs and triggered individually.\nTo use the sampler:\n- Select a Roli Lightpad or a pad on the connected Android Remote app.\n- Add samples to the different tiles in the grid to the left. Adjust their relative starting position and their level and eventually their in and out points. Several samples can be selected using the shift key while clicking.\n- Create sets of samples: selected samples will be added to new sets. Samples can be added or removed after the creation of a set by holding Ctrl/Cmd while clicking on the tiles. Each set can be renamed. Each set can either have a fixed sequence or a random order (round robin, each sample is played once before a new random order is drawn). Each set has an attenuation setting. Each set has a base position applied to the input when selecting the set. It can be moved on the map or using external control. The sample position offset is added to the set position each time a sample is triggered.\n- Press a Roli Lightpad or a pad on the Android app to trigger a sample. The pressure applied to the pad can be mapped to any of the following controls: level, height and high frequency filtering. The sensitivity can be adjusted for each. The movement of the finger on the pad will cause the sound to move. This acts by measuring the deflection from the initial contact point like a joystick. This can be disabled. All sets have their respective settings for the interaction.\nReleasing the pad will stop the triggered sample.\nSampler settings are stored in the input files.\nFor convenience sample tiles and sets can be copied, exported and imported.
  - PT: O sampler permite disparar amostras e interagir com elas em tempo real.\nQuando habilitado em uma faixa, o sampler substitui a entrada ao vivo em todos os momentos.\nVários samplers podem ser atribuídos a diferentes entradas e disparados individualmente.\nPara usar o sampler:\n- Selecione um Roli Lightpad ou um pad no app Android Remote conectado.\n- Adicione amostras aos diferentes blocos na grade. Ajuste a posição inicial relativa, o nível e os pontos de entrada e saída. Várias amostras podem ser selecionadas segurando Shift enquanto clica.\n- Crie conjuntos de amostras: as amostras selecionadas serão adicionadas a novos conjuntos. Podem ser adicionadas ou removidas segurando Ctrl/Cmd enquanto clica nos blocos. Cada conjunto pode ser renomeado e ter uma sequência fixa ou aleatória. Cada conjunto tem uma configuração de atenuação e uma posição base.\n- Pressione um Lightpad ou pad para disparar uma amostra. A pressão pode ser mapeada para nível, altura e filtragem de altas frequências. O movimento do dedo move o som como um joystick.\nSoltar o pad para a amostra.\nAs configurações do sampler são armazenadas nos arquivos de entrada.\nBlocos e conjuntos podem ser copiados, exportados e importados.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Sampler
  - PT: Sampler
  - [ ] OK    Fix: 

## `help.sessionData`

- **`body`**
  - EN: When starting a session select the working folder where the system will place the files and eventual audio files. For new projects create a new folder. When reloading a previous session navigate to the corresponding folder.\nEach section has a separate xml file (System configuration, Network, Outputs, Reverbs, Inputs) and backups. Additionally convolution reverb impulse responses and audio samples will be stored in sub-directories.\nEach section can be stored and recalled individually or as a whole.\nEach section can also export and import files from other projects.
  - PT: Ao iniciar uma sessão, selecione a pasta de trabalho onde o sistema colocará os arquivos e eventuais arquivos de áudio. Para novos projetos, crie uma nova pasta. Para recarregar uma sessão anterior, navegue até a pasta correspondente.\nCada seção tem um arquivo xml separado (Configuração do sistema, Rede, Saídas, Reverberação, Entradas) e backups. Respostas ao impulso de reverberação por convolução e amostras de áudio serão armazenadas em subdiretórios.\nCada seção pode ser armazenada e recuperada individualmente ou como um todo.\nCada seção também pode exportar e importar arquivos de outros projetos.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Session Data
  - PT: Dados da Sessão
  - [ ] OK    Fix: 

## `help.shortcuts`

- **`body`**
  - EN: *H* opens the help card closest to the pointer.\n*I*, *O* and *R* open the Input, Output and Reverb tabs respectively; for a few seconds afterwards you can type a channel number to select it (confirm with *Enter*).\n*N* opens the Network tab.\n*C* opens the Clusters tab.\n*M* opens the Map tab.\n*L* locks or unlocks the stereo image orientation of the pairs selected on the Map tab.\n*Spacebar* scrolls to the next channel and *Shift+Spacebar* to the previous one in the Input, Output, Reverb and Effects tabs. On the Clusters tab they cycle through the clusters.\n*Ctrl/Cmd* while adjusting a parameter of an output channel that is part of an array adjusts the parameter for the selected channel only, temporarily disabling the propagation to the rest of the array.\n*F1* to *F10* assign inputs to the corresponding cluster in the Input and Map tabs, assign outputs to the corresponding array in the Output tab, and select the corresponding cluster in the Clusters tab. *F11* sets the channel back to Single. On the Effects tab, *F1* to *F8* put the effect in the corresponding link group and *F11* unlinks it; these link groups are separate from the input clusters.\n*Shift* while adjusting a parameter of an input that is part of a cluster adjusts this parameter for the other inputs of the cluster in relative mode: the variation affects all inputs of the cluster, but relative offsets are kept. *Ctrl/Cmd+Shift* changes the parameter in absolute mode: the value becomes identical across all inputs of the cluster.\n*Ctrl/Cmd+Z* undoes the last change; *Ctrl/Cmd+Y* or *Ctrl/Cmd+Shift+Z* redoes it.
  - PT: *H* abre o cartão de ajuda mais próximo do ponteiro.\n*I*, *O* e *R* abrem respetivamente os separadores Inputs (entradas), Outputs (saídas) e Reverb; durante alguns segundos pode depois digitar um número de canal para o selecionar (confirme com *Enter*).\n*N* abre o separador Network (rede).\n*C* abre o separador Clusters.\n*M* abre o separador Map (mapa).\n*L* bloqueia ou desbloqueia a orientação da imagem estéreo dos pares selecionados no separador Map.\nA *barra de espaço* passa ao canal seguinte e *Shift+Espaço* ao anterior nos separadores Inputs, Outputs, Reverb e Effects. No separador Clusters percorrem os clusters.\n*Ctrl/Cmd* enquanto ajusta um parâmetro de uma saída que faz parte de um array ajusta o parâmetro apenas para o canal selecionado, desativando temporariamente a propagação ao resto do array.\n*F1* a *F10* atribuem as entradas ao cluster correspondente nos separadores Inputs e Map, atribuem as saídas ao array correspondente no separador Outputs e selecionam o cluster correspondente no separador Clusters. *F11* devolve o canal a Single. No separador Effects, *F1* a *F8* colocam o efeito no grupo de ligação correspondente e *F11* retira-o do grupo; estes grupos de ligação são independentes dos clusters de entradas.\n*Shift* enquanto ajusta um parâmetro de uma entrada que faz parte de um cluster ajusta esse parâmetro para as outras entradas do cluster em modo relativo: a variação afeta todas as entradas do cluster, mas as diferenças relativas são mantidas. *Ctrl/Cmd+Shift* altera o parâmetro em modo absoluto: o valor torna-se idêntico em todas as entradas do cluster.\n*Ctrl/Cmd+Z* anula a última alteração; *Ctrl/Cmd+Y* ou *Ctrl/Cmd+Shift+Z* volta a aplicá-la.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Keyboard Shortcuts
  - PT: Atalhos de teclado
  - [ ] OK    Fix: 

## `help.snapshotScope`

- **`body`**
  - EN: Snapshots store input and effect parameters, but can have a scope to be recalled during a performance. They can have between all parameters for all inputs and effects and only one parameter for a single channel. They can be updated and renamed for convenience.\nThe Scope tells the system what data to store or recall. It's the opposite of 'safe' parameters.\nThere are several ways to do this in this application:\n- Record only the needed data in local files. The scope filter is applied when storing the data. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data and a filter in local files. The scope filter is applied when recalling the data. This allows to eventually recall all data not taking into account the scope filter. This may come in handy when a complete configuration should be recalled during rehearsal for example. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data in scope in QLab cues. This should not be used to recall all parameters for large configurations since QLab may stall when recalling so much data.\nThe scope can show and automatically pre-select the parameters that have been manually changed (local UI, hardware controllers, remote Android application). Changed parameters are marked with a yellow mark.\nOne snapshot carries the inputs and the effects channels. The Scope window has an Inputs tab and an Effects tab, one grid per family; on the Effects grid each module of the chain is one row, its bands and taps included. The Inputs tab and the Effects tab show the same snapshot row, so a snapshot stored or recalled from either covers both, and one MIDI note or OSC cue recalls both.
  - PT: Snapshots armazenam parâmetros de entrada e de efeitos, mas podem ter um escopo para serem recuperados durante uma apresentação.\nO Escopo indica ao sistema quais dados armazenar ou recuperar.\nVários métodos estão disponíveis:\n- Gravar apenas os dados necessários em arquivos locais. O filtro é aplicado ao salvar.\n- Gravar todos os dados e um filtro em arquivos locais. O filtro é aplicado ao recuperar.\n- Gravar todos os dados em cues do QLab. Não recomendado para configurações grandes.\nO escopo pode mostrar e pré-selecionar automaticamente os parâmetros modificados manualmente. Alterações são marcadas em amarelo.\nUm snapshot contém as entradas e os canais de efeitos. A janela de escopo tem uma aba para as entradas e outra para os efeitos, uma grade por família; na grade dos efeitos, cada módulo da cadeia é uma linha, incluindo suas bandas e taps. As abas Entradas e Efeitos mostram a mesma linha de snapshots: um snapshot salvo ou recuperado em qualquer uma delas abrange ambos, e uma nota MIDI ou uma cue OSC recupera ambos.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Snapshots and Scope
  - PT: Snapshots e Escopo
  - [ ] OK    Fix: 

## `help.tracking`

- **`body`**
  - EN: Tracking allows to follow the position in 2D or 3D of actors and musicians. There are several tracking solutions based on UWB (UltraWide Band) tags, 3D camera, computer vision systems and Infra-Red LED's followed by IR sensitive cameras.\nThis application allows you to receive tracking data from several protocols: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nYou can select which protocol you're using and enter its settings. You may also adjust the mapping (offset, scaling and orientation).\nEach input has a toggle to enable tracking, an ID to select which tracking marker it should follow and a smoothing algorithm to reduce jittery movements.
  - PT: O tracking permite seguir a posição em 2D ou 3D de atores e músicos. Existem várias soluções baseadas em tags UWB, câmeras 3D, sistemas de visão computacional e LEDs infravermelhos com câmeras sensíveis a IR.\nEsta aplicação permite receber dados de tracking de vários protocolos: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nVocê pode selecionar o protocolo utilizado e configurar suas definições. O mapeamento (offset, escala e orientação) também pode ser ajustado.\nCada entrada tem um toggle para ativar o tracking, um ID para selecionar o marcador e um algoritmo de suavização.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Tracking
  - PT: Tracking
  - [ ] OK    Fix: 

## `help.tuning`

- **`body`**
  - EN: System tuning for WFS is different from standard PA tuning. It can proceed as follows:\n- Start with the flown array muted. Set the desired levels for the near-field speakers when listening to them in the first row. Adjust the high frequency shelf attenuation so the near-field speakers are not too bright and draw too much attention.\n- Mute the near-field array and unmute the flown array, find a suitable level towards the back of the house.\n- Unmute both arrays, adjust the delay of the flown array to bring the sound down to the correct height in the lower rows. Adjust the levels, HF shelf/distance ratio and vertical and horizontal parallax for each array to have consistent level wherever your inputs are on stage. This is especially important if your inputs are actors, singers or acoustic music instruments on stage. You may also test adding some Haas effect to delay the whole system if you feel the WFS is too early or adding comb filtering with the acoustic sound.\nYou may follow a different workflow for tuning or go for different cues.
  - PT: A afinação do sistema WFS é diferente da afinação PA padrão. Pode proceder assim:\n- Comece com o array suspenso mutado. Defina os níveis desejados para os alto-falantes de campo próximo ouvindo-os na primeira fila. Ajuste a atenuação do shelf de alta frequência para que não sejam muito brilhantes.\n- Mute o array de campo próximo e ative o array suspenso, encontre um nível adequado em direção ao fundo da sala.\n- Ative ambos os arrays, ajuste o atraso do array suspenso para trazer o som à altura correta nas filas inferiores. Ajuste níveis, shelf HF/proporção de distância e paralaxe vertical e horizontal para cada array para um nível consistente onde quer que estejam suas entradas no palco.\nVocê pode seguir um fluxo de trabalho diferente para afinação ou buscar configurações diferentes para diferentes situações.
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Tuning
  - PT: Afinação do sistema
  - [ ] OK    Fix: 

## `inputs.dialogs`

- **`exportConfig`**
  - EN: Export Input Configuration
  - PT: Exportar Configuração de Entrada
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration
  - PT: Importar Configuração de Entrada
  - [ ] OK    Fix: 

- **`selectChannel`**
  - EN: Select Channel
  - PT: Selecionar canal
  - [ ] OK    Fix: 

- **`selectColour`**
  - EN: Input Colour
  - PT: Cor da Entrada
  - [ ] OK    Fix: 

- **`snapshotIdentity.fixNumbers`**
  - EN: Fix numbers first
  - PT: Corrigir números primeiro
  - [ ] OK    Fix: 

- **`snapshotIdentity.intro`**
  - EN: Snapshot '{name}' was stored when these channels were on other hardware inputs:
  - PT: O snapshot “{name}” foi guardado quando estes canais estavam noutras entradas de hardware:
  - [ ] OK    Fix: 

- **`snapshotIdentity.noFix`**
  - EN: No one-to-one hardware match was found, so no automatic renumbering is offered. If the rig was re-cabled on purpose, proceed; otherwise cancel and check the channel list.
  - PT: Não foi encontrada uma correspondência de hardware um-para-um, por isso não é proposta renumeração automática. Se a cablagem foi alterada de propósito, continue; caso contrário cancele e verifique a lista de canais.
  - [ ] OK    Fix: 

- **`snapshotIdentity.proceedNote`**
  - EN: Proceed applies the snapshot by channel number as it is. Cancel leaves everything unchanged.
  - PT: Continuar aplica o snapshot por número de canal tal como está. Cancelar não altera nada.
  - [ ] OK    Fix: 

- **`snapshotIdentity.title`**
  - EN: Snapshot stored under a different patching
  - PT: Snapshot guardado com outro patch
  - [ ] OK    Fix: 

- **`snapshotNameLabel`**
  - EN: Name:
  - PT: Nome:
  - [ ] OK    Fix: 

- **`snapshotOverwriteWarning`**
  - EN: A snapshot with this name already exists — it will be overwritten.
  - PT: Já existe um snapshot com este nome — será substituído.
  - [ ] OK    Fix: 

- **`storeSnapshotMessage`**
  - EN: Enter a name for the new snapshot:
  - PT: Introduza um nome para o novo snapshot:
  - [ ] OK    Fix: 

- **`storeSnapshotTitle`**
  - EN: Store New Snapshot
  - PT: Guardar novo snapshot
  - [ ] OK    Fix: 

- **`trackingConflictCluster`**
  - EN: Input {current} has tracking enabled, but Input {existing} in Cluster {cluster} is already tracked.\n\nOnly one tracked input per cluster is allowed.
  - PT: A entrada {current} tem o tracking ativado, mas a entrada {existing} do cluster {cluster} já está a ser rastreada.\n\nApenas é permitida uma entrada com tracking por cluster.
  - [ ] OK    Fix: 

- **`trackingConflictContinue`**
  - EN: Continue (disable tracking)
  - PT: Continuar (desativar tracking)
  - [ ] OK    Fix: 

- **`trackingConflictSwitch`**
  - EN: Input {existing} in Cluster {cluster} already has tracking enabled.\n\nOnly one tracked input per cluster is allowed.\n\nDo you want to disable tracking on Input {existing} and enable it on Input {to}?
  - PT: A entrada {existing} do cluster {cluster} já tem o tracking ativado.\n\nApenas é permitida uma entrada com tracking por cluster.\n\nDeseja desativar o tracking na entrada {existing} e ativá-lo na entrada {to}?
  - [ ] OK    Fix: 

- **`trackingConflictTitle`**
  - EN: Tracking Conflict
  - PT: Conflito de tracking
  - [ ] OK    Fix: 

- **`trackingConflictYes`**
  - EN: Yes, switch tracking
  - PT: Sim, transferir tracking
  - [ ] OK    Fix: 

## `inputs.effectSends`

- **`gesture.allOff`**
  - EN: Input Effect Sends All Off
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.allOn`**
  - EN: Input Effect Sends All On
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: One strip per effect: the fader, or a value typed below it, sets this input's send level into the effect, the button switches the send without changing the level.
  - PT: Uma faixa por efeito: o fader, ou um valor escrito por baixo dele, define o nível de envio desta entrada para o efeito; o botão liga ou corta o envio sem alterar o nível.
  - [ ] OK    Fix: 

- **`none`**
  - EN: No effect channels. Set an Effects Channels count on System Config.
  - PT: Sem canais de efeito. Defina um número de Effects Channels em System Config.
  - [ ] OK    Fix: 

## `inputs.gradientMap`

- **`help.blackValue`**
  - EN: Parameter value mapped to black (0.00–1.00)
  - PT: Valor do parâmetro mapeado para preto (0.00–1.00)
  - [ ] OK    Fix: 

- **`help.blur`**
  - EN: Edge blur in meters
  - PT: Desfoque de bordas em metros
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes, or the whole layer when nothing is selected (Ctrl/Cmd+C). Shapes can be pasted on the Map tab too, at the same position.
  - PT: Copia as formas selecionadas, ou a camada inteira se nada estiver selecionado (Ctrl/Cmd+C). As formas também podem ser coladas na aba Map, na mesma posição.
  - [ ] OK    Fix: 

- **`help.curve`**
  - EN: Gamma curve (-1 to 1, 0 = linear)
  - PT: Curva gamma (-1 a 1, 0 = linear)
  - [ ] OK    Fix: 

- **`help.ellipseTool`**
  - EN: Draw ellipse
  - PT: Desenhar elipse
  - [ ] OK    Fix: 

- **`help.fillTool`**
  - EN: Apply uniform fill to shape
  - PT: Aplicar preenchimento uniforme à forma
  - [ ] OK    Fix: 

- **`help.fillValue`**
  - EN: Fill brightness (0 = black, 1 = white)
  - PT: Brilho de preenchimento (0 = preto, 1 = branco)
  - [ ] OK    Fix: 

- **`help.layerEnable`**
  - EN: Enable/disable layer (affects output and OSC)
  - PT: Ativar/desativar camada (afeta saída e OSC)
  - [ ] OK    Fix: 

- **`help.layerSelect`**
  - EN: Select this layer for editing
  - PT: Selecionar esta camada para edição
  - [ ] OK    Fix: 

- **`help.layerVisible`**
  - EN: Show/hide layer preview on canvas
  - PT: Mostrar/ocultar pré-visualização da camada no canvas
  - [ ] OK    Fix: 

- **`help.linGradTool`**
  - EN: Apply linear gradient to shape
  - PT: Aplicar gradiente linear à forma
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes or a layer from the clipboard (Ctrl/Cmd+V). Shapes copied on the Map tab land in place; an open line is closed with a straight edge.
  - PT: Cola formas ou uma camada da área de transferência (Ctrl/Cmd+V). Formas copiadas na aba Map ficam no mesmo lugar; uma linha aberta é fechada com um segmento reto.
  - [ ] OK    Fix: 

- **`help.polygonTool`**
  - EN: Draw polygon (double-click to close)
  - PT: Desenhar polígono (duplo clique para fechar)
  - [ ] OK    Fix: 

- **`help.radGradTool`**
  - EN: Apply radial gradient to shape
  - PT: Aplicar gradiente radial à forma
  - [ ] OK    Fix: 

- **`help.rectTool`**
  - EN: Draw rectangle
  - PT: Desenhar retângulo
  - [ ] OK    Fix: 

- **`help.selectTool`**
  - EN: Select and move shapes
  - PT: Selecionar e mover formas
  - [ ] OK    Fix: 

- **`help.shapeBackward`**
  - EN: Move selected shape(s) one step back, under the next shape (Page Down)
  - PT: Recuar forma(s) selecionada(s) um passo, para baixo da forma seguinte (Page Down)
  - [ ] OK    Fix: 

- **`help.shapeDelete`**
  - EN: Delete selected shape(s)
  - PT: Excluir forma(s) selecionada(s)
  - [ ] OK    Fix: 

- **`help.shapeEnable`**
  - EN: Enable/disable shape
  - PT: Ativar/desativar forma
  - [ ] OK    Fix: 

- **`help.shapeForward`**
  - EN: Move selected shape(s) one step forward, over the next shape (Page Up)
  - PT: Avançar forma(s) selecionada(s) um passo, para cima da forma seguinte (Page Up)
  - [ ] OK    Fix: 

- **`help.shapeLock`**
  - EN: Lock shape position
  - PT: Bloquear posição da forma
  - [ ] OK    Fix: 

- **`help.shapeToBack`**
  - EN: Send selected shape(s) to the back: the top shape covers those below (End; Page Down = one step)
  - PT: Enviar forma(s) selecionada(s) para trás: a forma de cima cobre as de baixo (End; Page Down = um passo)
  - [ ] OK    Fix: 

- **`help.shapeToFront`**
  - EN: Bring selected shape(s) to the front: the top shape covers those below (Home; Page Up = one step)
  - PT: Trazer forma(s) selecionada(s) para a frente: a forma de cima cobre as de baixo (Home; Page Up = um passo)
  - [ ] OK    Fix: 

- **`help.whiteValue`**
  - EN: Parameter value mapped to white (0.00–1.00)
  - PT: Valor do parâmetro mapeado para branco (0.00–1.00)
  - [ ] OK    Fix: 

- **`hints.darkMaxAtten`**
  - EN: Dark = max attenuation | Light = none
  - PT: Escuro = atenuação máx. | Claro = nenhuma
  - [ ] OK    Fix: 

- **`hints.darkMaxHF`**
  - EN: Dark = max HF shelf | Light = none
  - PT: Escuro = prateleira HF máx. | Claro = nenhuma
  - [ ] OK    Fix: 

- **`hints.darkMaxHeight`**
  - EN: Dark = max height | Light = ground
  - PT: Escuro = altura máx. | Claro = chão
  - [ ] OK    Fix: 

- **`hints.polygonClose`**
  - EN: Double-click to close polygon
  - PT: Duplo clique para fechar o polígono
  - [ ] OK    Fix: 

- **`hints.whiteMaxAtten`**
  - EN: White = max attenuation | Black = none
  - PT: Branco = atenuação máx. | Preto = nenhuma
  - [ ] OK    Fix: 

- **`hints.whiteMaxHF`**
  - EN: White = max HF shelf | Black = none
  - PT: Branco = prateleira HF máx. | Preto = nenhuma
  - [ ] OK    Fix: 

- **`hints.whiteMaxHeight`**
  - EN: White = max height | Black = ground
  - PT: Branco = altura máx. | Preto = chão
  - [ ] OK    Fix: 

- **`messages.linesSkipped`**
  - EN: {count} two-point line(s) skipped: a line encloses no area
  - PT: {count} linha(s) de dois pontos ignorada(s): uma linha não delimita nenhuma área
  - [ ] OK    Fix: 

- **`warnings.heightRatioZero`**
  - EN: Height Ratio is 0% — increase it for height to take effect
  - PT: A proporção de altura é 0% — aumente-a para que a altura tenha efeito
  - [ ] OK    Fix: 

## `inputs.help`

- **`admMapping`**
  - EN: Assign this input to an ADM-OSC mapping for position receive/transmit.
  - PT: Atribuir esta entrada a um mapeamento ADM-OSC para recepção/transmissão de posição.
  - [ ] OK    Fix: 

- **`arrayAttenDial`**
  - EN: Attenuation for Array {num} (-60 to 0 dB).
  - PT: Atenuação para o array {num} (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`attenuationLawButton`**
  - EN: Attenuation Law Model (Linear Decrease of Volume with Distance Between Object and Speaker or Squared).
  - PT: Modelo da Attenuation Law (decréscimo linear do volume com a distância entre objeto e altifalante, ou quadrática).
  - [ ] OK    Fix: 

- **`attenuationSlider`**
  - EN: Input Channel Attenuation.
  - PT: Atenuação do canal de entrada.
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Input Channel Number and Selection.
  - PT: Número e seleção do canal de entrada.
  - [ ] OK    Fix: 

- **`clearSnapshotSelection`**
  - EN: Clear the snapshot selection. With no snapshot selected, Edit Scope sets the scope of the next snapshot to be stored.
  - PT: Desmarcar o snapshot. Sem snapshot selecionado, Edit Scope define o filtro do próximo snapshot a guardar.
  - [ ] OK    Fix: 

- **`clusterSelector`**
  - EN: Object is Part of a Cluster.
  - PT: O objeto faz parte de um cluster.
  - [ ] OK    Fix: 

- **`colourSwatch`**
  - EN: Input Colour: the colour identifying this input on the map, the channel tiles and the patch matrix. Auto derives it from the channel number.
  - PT: Cor da Entrada: a cor que identifica esta entrada no mapa, nos mosaicos de canais e na matriz de patch. Auto deriva-a do número do canal.
  - [ ] OK    Fix: 

- **`commonAttenDial`**
  - EN: Percentage of the Common Part of the Attenuation for selected Object Relative to All Outputs.
  - PT: Percentagem da parte comum da atenuação para o objeto selecionado em relação a todas as saídas.
  - [ ] OK    Fix: 

- **`constraintDistanceButton`**
  - EN: Limit Position to Distance Range from Origin (for Cylindrical/Spherical modes).
  - PT: Limitar a posição a um intervalo de distância da origem (para modos cilíndrico/esférico).
  - [ ] OK    Fix: 

- **`constraintXButton`**
  - EN: Limit Position to the Bounds of the Stage in Width.
  - PT: Limitar a posição aos limites do palco em largura.
  - [ ] OK    Fix: 

- **`constraintYButton`**
  - EN: Limit Position to the Bounds of the Stage in Depth.
  - PT: Limitar a posição aos limites do palco em profundidade.
  - [ ] OK    Fix: 

- **`constraintZButton`**
  - EN: Limit Position to the Bounds of the Stage in Height.
  - PT: Limitar a posição aos limites do palco em altura.
  - [ ] OK    Fix: 

- **`coordModeSelector`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - PT: Modo de exibição de coordenadas: Cartesiano (X/Y/Z), Cilíndrico (raio/azimute/altura) ou Esférico (raio/azimute/elevação).
  - [ ] OK    Fix: 

- **`delayLatencySlider`**
  - EN: Input Channel Delay (positive values) or Latency Compensation (negative values).
  - PT: Atraso do canal de entrada (valores positivos) ou compensação de latência (valores negativos).
  - [ ] OK    Fix: 

- **`deleteSnapshot`**
  - EN: Delete the selected snapshot, with confirmation.
  - PT: Eliminar o snapshot selecionado com confirmação.
  - [ ] OK    Fix: 

- **`directivitySlider`**
  - EN: How Wide is the Brightness of The Object.
  - PT: Largura do cone de brilho do objeto.
  - [ ] OK    Fix: 

- **`distanceAttenDial`**
  - EN: Attenuation per Meter Between Object and Speaker.
  - PT: Atenuação por metro entre o objeto e o altifalante.
  - [ ] OK    Fix: 

- **`distanceMaxEditor`**
  - EN: Maximum Distance from Origin in Meters.
  - PT: Distância máxima da origem em metros.
  - [ ] OK    Fix: 

- **`distanceMinEditor`**
  - EN: Minimum Distance from Origin in Meters.
  - PT: Distância mínima da origem em metros.
  - [ ] OK    Fix: 

- **`distanceRangeSlider`**
  - EN: Set Minimum and Maximum Distance from Origin.
  - PT: Definir a distância mínima e máxima da origem.
  - [ ] OK    Fix: 

- **`distanceRatioDial`**
  - EN: Attenuation Ratio for Squared Model.
  - PT: Rácio de atenuação para o modelo quadrático.
  - [ ] OK    Fix: 

- **`editScope`**
  - EN: Open the Snapshot Scope window for the selected snapshot.
  - PT: Abrir a janela de filtro do snapshot selecionado.
  - [ ] OK    Fix: 

- **`effectSendLevel`**
  - EN: Level of this input's send into the effect (-92 to 0 dB). Drag the fader, or click the value to type it; the wheel nudges it.
  - PT: Nível do envio desta entrada para o efeito (-92 a 0 dB). Arraste o fader, ou clique no valor para o escrever; a roda ajusta com precisão.
  - [ ] OK    Fix: 

- **`effectSendToggle`**
  - EN: Switch this input's send into the effect on or off. The level is kept.
  - PT: Liga ou corta o envio desta entrada para o efeito. O nível é mantido.
  - [ ] OK    Fix: 

- **`effectSendsAllOff`**
  - EN: Switch this input's send into every effect off.
  - PT: Corta o envio desta entrada para todos os efeitos.
  - [ ] OK    Fix: 

- **`effectSendsAllOn`**
  - EN: Switch this input's send into every effect on.
  - PT: Liga o envio desta entrada para todos os efeitos.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Input Configuration to file (with file explorer window).
  - PT: Exportar a configuração de entrada para ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`flipXButton`**
  - EN: X will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - PT: X será simétrica em relação à origem. A navegação por teclado será invertida.
  - [ ] OK    Fix: 

- **`flipYButton`**
  - EN: Y will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - PT: Y será simétrica em relação à origem. A navegação por teclado será invertida.
  - [ ] OK    Fix: 

- **`flipZButton`**
  - EN: Z will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - PT: Z será simétrica em relação à origem. A navegação por teclado será invertida.
  - [ ] OK    Fix: 

- **`frActiveButton`**
  - EN: Enable Simulated Floor Reflections for the Object.
  - PT: Ativar as Floor Reflections simuladas para o objeto.
  - [ ] OK    Fix: 

- **`frAttenuationSlider`**
  - EN: Attenuation of the Simulated Floor Reflections for the Object.
  - PT: Atenuação das Floor Reflections simuladas para o objeto.
  - [ ] OK    Fix: 

- **`frDiffusionDial`**
  - EN: Diffusion Effect of the Simulated Floor Reflections for the Object.
  - PT: Efeito de difusão das Floor Reflections simuladas para o objeto.
  - [ ] OK    Fix: 

- **`frHighShelfActiveButton`**
  - EN: Enable High Shelf Filter for Floor Reflections.
  - PT: Ativar o filtro High Shelf para as Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfFreqSlider`**
  - EN: High Shelf Frequency for Floor Reflections.
  - PT: Frequência do High Shelf para as Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfGainSlider`**
  - EN: High Shelf Gain for Floor Reflections.
  - PT: Ganho do High Shelf para as Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfSlopeSlider`**
  - EN: High Shelf Slope for Floor Reflections.
  - PT: Inclinação do High Shelf para as Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutActiveButton`**
  - EN: Enable Low Cut Filter for Floor Reflections.
  - PT: Ativar o filtro Low Cut para as Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutFreqSlider`**
  - EN: Low Cut Frequency for Floor Reflections.
  - PT: Frequência do Low Cut para as Floor Reflections.
  - [ ] OK    Fix: 

- **`heightFactorDial`**
  - EN: Take Elevation of Object into Account Fully, Partially or Not.
  - PT: Considerar a elevação do objeto totalmente, parcialmente ou nada.
  - [ ] OK    Fix: 

- **`hfShelfSlider`**
  - EN: How Much Brightness is lost in the Back of the Object, Out of its Brightness Cone.
  - PT: Quanto brilho se perde atrás do objeto, fora do seu cone de brilho.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration from file (with file explorer window).
  - PT: Importar a configuração de entrada a partir de ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`inputDirectivityDial`**
  - EN: Where is the Object pointing to in the Horizontal Plane.
  - PT: Direção do objeto no plano horizontal.
  - [ ] OK    Fix: 

- **`jitterSlider`**
  - EN: Sphere of Rapid Movements of the Object.
  - PT: Esfera de movimentos rápidos do objeto.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Object (LFO).
  - PT: Ativar ou desativar o movimento periódico do objeto (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Base Position of the Object.
  - PT: Largura do movimento em relação à posição base do objeto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Base Position of the Object.
  - PT: Profundidade do movimento em relação à posição base do objeto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Base Position of the Object.
  - PT: Altura do movimento em relação à posição base do objeto.
  - [ ] OK    Fix: 

- **`lfoGyrophoneSelector`**
  - EN: Rotation of the Brightness Cone of the Object.
  - PT: Rotação do cone de brilho do objeto.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Movement of the Object.
  - PT: Período base do movimento do objeto.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Phase Offset of the Movement of the Object.
  - PT: Desfasamento do movimento do objeto.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Movement of the Object in Width.
  - PT: Desfasamento do movimento do objeto em largura.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Movement of the Object in Depth.
  - PT: Desfasamento do movimento do objeto em profundidade.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Movement of the Object in Height.
  - PT: Desfasamento do movimento do objeto em altura.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em largura.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em profundidade.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - PT: Movimento mais rápido ou mais lento em relação ao período base, em altura.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Object in Width.
  - PT: Comportamento do movimento do objeto em largura.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Object in Depth.
  - PT: Comportamento do movimento do objeto em profundidade.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Object in Height.
  - PT: Comportamento do movimento do objeto em altura.
  - [ ] OK    Fix: 

- **`lsActiveButton`**
  - EN: If You Need to Reduce the Level in Speakers Close to the Object. (eg. Loud Source Present on Stage)
  - PT: Se for necessário reduzir o nível dos altifalantes próximos do objeto (p. ex., fonte alta presente no palco).
  - [ ] OK    Fix: 

- **`lsAttenuationSlider`**
  - EN: Constant Attenuation of Speakers Around the Object.
  - PT: Atenuação constante dos altifalantes à volta do objeto.
  - [ ] OK    Fix: 

- **`lsPeakEnableButton`**
  - EN: Enable or Disable the Fast (Peak) Compressor for the Live Source Tamer.
  - PT: Ativar ou desativar o compressor rápido (pico) do Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsPeakRatioDial`**
  - EN: Ratio to Apply the Fast Compression for Speakers Around the Object.
  - PT: Ratio aplicado à compressão rápida para os altifalantes à volta do objeto.
  - [ ] OK    Fix: 

- **`lsPeakThresholdSlider`**
  - EN: Fast Compression Threshold for Speakers Around the Object to Control Transients.
  - PT: Limiar de compressão rápida para os altifalantes à volta do objeto, para controlar transitórios.
  - [ ] OK    Fix: 

- **`lsRadiusSlider`**
  - EN: How Far does the Attenuation Affect The Speakers.
  - PT: Até onde a atenuação afeta os altifalantes.
  - [ ] OK    Fix: 

- **`lsShapeSelector`**
  - EN: Profile of the Attenuation Around the Object.
  - PT: Perfil da atenuação à volta do objeto.
  - [ ] OK    Fix: 

- **`lsSlowEnableButton`**
  - EN: Enable or Disable the Slow Compressor for the Live Source Tamer.
  - PT: Ativar ou desativar o compressor lento do Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsSlowRatioDial`**
  - EN: Ratio to Apply the Slow Compression for Speakers Around the Object.
  - PT: Ratio aplicado à compressão lenta para os altifalantes à volta do objeto.
  - [ ] OK    Fix: 

- **`lsSlowThresholdSlider`**
  - EN: Slow Compression Threshold for Speakers Around the Object to Control Sustained Level.
  - PT: Limiar de compressão lenta para os altifalantes à volta do objeto, para controlar o nível sustentado.
  - [ ] OK    Fix: 

- **`mapLockButton`**
  - EN: Prevent Interaction on the Map Tab
  - PT: Impedir a interação no separador Mapa.
  - [ ] OK    Fix: 

- **`mapVisibilityButton`**
  - EN: Make Visible or Hide The Selected Input on the Map
  - PT: Mostrar ou ocultar a entrada selecionada no mapa.
  - [ ] OK    Fix: 

- **`maxSpeedActiveButton`**
  - EN: Enable or Disable Speed Limiting for Object.
  - PT: Ativar ou desativar a limitação de velocidade para o objeto.
  - [ ] OK    Fix: 

- **`maxSpeedDial`**
  - EN: Maximum Speed Limit for Object.
  - PT: Limite de velocidade máxima para o objeto.
  - [ ] OK    Fix: 

- **`minimalLatencyButton`**
  - EN: Select between Acoustic Precedence and Minimal Latency for Amplification Precedence.
  - PT: Escolher entre Acoustic Precedence e Minimal Latency para a precedência de amplificação.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Mute Output {num} for this Object.
  - PT: Silenciar a saída {num} para este objeto.
  - [ ] OK    Fix: 

- **`muteMacrosSelector`**
  - EN: Mute Macros for Fast Muting and Unmuting of Arrays.
  - PT: Mute Macros para silenciar e reativar rapidamente os arrays.
  - [ ] OK    Fix: 

- **`muteReverbSendsButton`**
  - EN: Mute sends from this input to all reverb channels.
  - PT: Silenciar os envios desta entrada para todos os canais de reverberação.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Input Channel Name (editable).
  - PT: Nome apresentado do canal de entrada (editável).
  - [ ] OK    Fix: 

- **`nudgeHint1`**
  - EN:  Nudge with Left and Right Arrow Keys.
  - PT:  Ajustar com as teclas Esquerda e Direita.
  - [ ] OK    Fix: 

- **`nudgeHint2`**
  - EN:  Nudge with Up and Down Arrow Keys.
  - PT:  Ajustar com as teclas Cima e Baixo.
  - [ ] OK    Fix: 

- **`nudgeHint3`**
  - EN:  Nudge with Page Up and Page Down Keys.
  - PT:  Ajustar com Page Up e Page Down.
  - [ ] OK    Fix: 

- **`offset1`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - PT: Deslocamento {name} do objeto ({unit}). Ajustado quando o rastreamento está ativado.
  - [ ] OK    Fix: 

- **`offset2`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - PT: Deslocamento {name} do objeto ({unit}). Ajustado quando o rastreamento está ativado.
  - [ ] OK    Fix: 

- **`offset3`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - PT: Deslocamento {name} do objeto ({unit}). Ajustado quando o rastreamento está ativado.
  - [ ] OK    Fix: 

- **`otomoAbsRelButton`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - PT: Escolher coordenadas de deslocamento relativas ou absolutas.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - PT: Modo de coordenadas para destinos AutomOtion: Cartesiano (X/Y/Z), Cilíndrico (r/θ/Z) ou Esférico (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurveDial`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - PT: Curvar a trajetória para a esquerda (negativo) ou para a direita (positivo) do sentido de movimento.
  - [ ] OK    Fix: 

- **`otomoDest1`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - PT: Destino relativo ou absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest2`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - PT: Destino relativo ou absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest3`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - PT: Destino relativo ou absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDurationDial`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - PT: Duração do movimento em segundos (0,1 s a 1 hora).
  - [ ] OK    Fix: 

- **`otomoPauseButton`**
  - EN: Pause and Resume the Movement.
  - PT: Pausar e retomar o movimento.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAllButton`**
  - EN: Pause or Resume All Active Movements Globally.
  - PT: Pausar ou retomar globalmente todos os movimentos ativos.
  - [ ] OK    Fix: 

- **`otomoResetDial`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - PT: Definir o nível de reposição para o disparo automático.
  - [ ] OK    Fix: 

- **`otomoSpeedProfileDial`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - PT: Velocidade constante ou aceleração e desaceleração graduais no início e no fim do movimento.
  - [ ] OK    Fix: 

- **`otomoStartButton`**
  - EN: Start the Movement Manually.
  - PT: Iniciar o movimento manualmente.
  - [ ] OK    Fix: 

- **`otomoStayReturnButton`**
  - EN: At the End of the Movement, should the Source Stay or Return to the Original Position.
  - PT: No fim do movimento, a fonte permanece ou regressa à posição original.
  - [ ] OK    Fix: 

- **`otomoStopAllButton`**
  - EN: Stop All Active Movements Globally.
  - PT: Parar globalmente todos os movimentos ativos.
  - [ ] OK    Fix: 

- **`otomoStopButton`**
  - EN: Stop the Movement.
  - PT: Parar o movimento.
  - [ ] OK    Fix: 

- **`otomoThresholdDial`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - PT: Definir o limiar para o disparo automático do movimento.
  - [ ] OK    Fix: 

- **`otomoTriggerButton`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - PT: Início manual do deslocamento ou disparo automático com base no nível de áudio.
  - [ ] OK    Fix: 

- **`pathModeButton`**
  - EN: Enable Path Mode to Follow Drawn Movement Paths Instead of Direct Lines.
  - PT: Ativar o modo Trajetória para seguir caminhos de movimento desenhados em vez de linhas diretas.
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Object {name} ({unit}).
  - PT: {name} do objeto ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Object {name} ({unit}).
  - PT: {name} do objeto ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Object {name} ({unit}).
  - PT: {name} do objeto ({unit}).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Drag to adjust X/Y position in real-time. Returns to center on release.
  - PT: Arrastar para ajustar a posição X/Y em tempo real. Volta ao centro ao soltar.
  - [ ] OK    Fix: 

- **`positionZSlider`**
  - EN: Drag to adjust Z (height) position in real-time. Returns to center on release.
  - PT: Arrastar para ajustar a posição Z (altura) em tempo real. Volta ao centro ao soltar.
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Input Configuration from backup file.
  - PT: Recarregar a configuração de entrada a partir do ficheiro de cópia de segurança.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Input Configuration from file.
  - PT: Recarregar a configuração de entrada a partir do ficheiro.
  - [ ] OK    Fix: 

- **`reloadSnapshot`**
  - EN: Reload the selected snapshot (inputs and effects), taking the scope into account.
  - PT: Recarregar o snapshot selecionado (entradas e efeitos) tendo em conta o filtro.
  - [ ] OK    Fix: 

- **`reloadWithoutScope`**
  - EN: Reload the selected snapshot (inputs and effects) without the scope.
  - PT: Recarregar o snapshot selecionado (entradas e efeitos) sem o filtro.
  - [ ] OK    Fix: 

- **`sidelinesActiveButton`**
  - EN: Enable Automatic Muting when Source Approaches Stage Edges. Does Not Apply to Downstage (Front) Edge.
  - PT: Ativar o silenciamento automático quando a fonte se aproxima das margens do palco. Não se aplica à margem da frente (lado do público).
  - [ ] OK    Fix: 

- **`sidelinesFringeDial`**
  - EN: Fringe Zone Size in Meters. Outer Half is Full Mute, Inner Half Fades Linearly.
  - PT: Tamanho da zona de transição em metros. A metade exterior silencia totalmente, a metade interior atenua linearmente.
  - [ ] OK    Fix: 

- **`snapshotSelector`**
  - EN: Select a snapshot without loading it.
  - PT: Selecionar um snapshot sem carregar.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Listen to Binaural Rendering of this channel.
  - PT: Ouvir o renderização binaural deste canal.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - PT: Único: uma entrada de cada vez. Múltiplo: várias entradas simultaneamente.
  - [ ] OK    Fix: 

- **`stereoAxisDial`**
  - EN: Rotates the stereo axis, positive counter-clockwise seen from above. 0 = automatic: the pair spreads perpendicular to the line from the origin to the source. Use it to aim a pair sitting at the centre of a circular rig. ±180° swaps left and right. A Space Mouse twist with Shift held, or a Shift + second-finger rotation on the map, changes it too. With Axis Lock on, this becomes an absolute bearing measured from house left/right. The mouse wheel on the map turns it too when the pair is selected.
  - PT: Roda o eixo estéreo, positivo no sentido anti-horário visto de cima. 0 = automático: o par abre-se perpendicularmente à linha da origem até à fonte. Serve para orientar um par colocado no centro de uma montagem circular. ±180° troca a esquerda com a direita. Também o altera um Space Mouse com Shift premido (torção) ou um segundo dedo com Shift no mapa (rotação). Com o Eixo fixo ativo, passa a ser uma orientação absoluta medida a partir da esquerda/direita da sala. A roda do mouse no mapa também o roda quando o par está selecionado.
  - [ ] OK    Fix: 

- **`stereoAxisLockButton`**
  - EN: Locks the stereo image orientation: the pair spreads house left/right turned by the Axis value alone, instead of following the line from the origin to the source. Use it when the image has to hold still while the source walks. L on the map toggles it for the selected pairs.
  - PT: Bloqueia a orientação da imagem estéreo: o par abre para a esquerda/direita da sala, rodado apenas pelo valor de Eixo, em vez de seguir a linha da origem até à fonte. Útil quando a imagem tem de ficar parada enquanto a fonte se desloca. L no mapa alterna-o para os pares selecionados.
  - [ ] OK    Fix: 

- **`stereoWidthDial`**
  - EN: Stereo image width in metres: the physical distance between the pair's left and right legs. The channel position stays the centre of the pair. Behaves the same on straight, curved, circular and side arrays. 0 m collapses the pair to a point source. A Space Mouse push/pull with Shift held, or a Shift + second-finger pinch on the map, changes it too.
  - PT: Largura da imagem estéreo em metros: a distância física entre os braços esquerdo e direito do par. A posição do canal continua a ser o centro do par. Comporta-se da mesma forma em arrays retos, curvos, circulares e laterais. 0 m colapsa o par numa fonte pontual. Também a altera um Space Mouse com Shift premido (empurrar/puxar) ou um segundo dedo com Shift no mapa (pinça).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Input Configuration to file (with backup).
  - PT: Guardar a configuração de entrada em ficheiro (com cópia de segurança).
  - [ ] OK    Fix: 

- **`storeSnapshot`**
  - EN: Store a new snapshot of all the inputs and effects.
  - PT: Guardar um novo snapshot de todas as entradas e efeitos.
  - [ ] OK    Fix: 

- **`tiltSlider`**
  - EN: Where is the Object pointing to in the Vertical Plane.
  - PT: Direção do objeto no plano vertical.
  - [ ] OK    Fix: 

- **`trackingActiveButton`**
  - EN: Enable or Disable Tracking for Object.
  - PT: Ativar ou desativar o tracking para o objeto.
  - [ ] OK    Fix: 

- **`trackingIdSelector`**
  - EN: Tracker ID for Object.
  - PT: ID do tracker para o objeto.
  - [ ] OK    Fix: 

- **`trackingSmoothDial`**
  - EN: Smoothing of Tracking Data for Object.
  - PT: Suavização dos dados de tracking para o objeto.
  - [ ] OK    Fix: 

- **`updateSnapshot`**
  - EN: Update the selected snapshot, inputs and effects (with backup).
  - PT: Atualizar o snapshot selecionado, entradas e efeitos (com cópia de segurança).
  - [ ] OK    Fix: 

## `inputs.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - PT: Entrada {channel} atribuída ao Cluster {cluster}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Input configuration loaded from backup.
  - PT: Configuração de entrada carregada do backup.
  - [ ] OK    Fix: 

- **`clusterEditAbsolute`**
  - EN: Ctrl+Shift edit: copying value to {count} other input(s) of Cluster {cluster}
  - PT: Edição com Ctrl+Shift: valor copiado para {count} outra(s) entrada(s) do Cluster {cluster}
  - [ ] OK    Fix: 

- **`clusterEditRelative`**
  - EN: Shift edit: applying relative change to {count} other input(s) of Cluster {cluster}
  - PT: Edição com Shift: alteração relativa aplicada a {count} outra(s) entrada(s) do Cluster {cluster}
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Input configuration exported.
  - PT: Configuração de entrada exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Input configuration imported.
  - PT: Configuração de entrada importada.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Input configuration loaded.
  - PT: Configuração de entrada carregada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Input configuration saved.
  - PT: Configuração de entrada guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - PT: Erro: {error}
  - [ ] OK    Fix: 

- **`midiBindingConflict`**
  - EN: MIDI ch {ch} note {note} is claimed by both '{first}' and '{other}' — '{first}' wins.
  - PT: O canal MIDI {ch}, nota {note}, está atribuído tanto a '{first}' como a '{other}' — '{first}' prevalece.
  - [ ] OK    Fix: 

- **`midiBindingNotSaved`**
  - EN: The MIDI note was not saved: OK only keeps the scope for the next new snapshot. Long-press Update Snapshot Scope to save the note.
  - PT: A nota MIDI não foi guardada: OK só mantém o âmbito para o próximo snapshot novo. Mantenha premido Update Snapshot Scope para guardar a nota.
  - [ ] OK    Fix: 

- **`midiPortConnected`**
  - EN: MIDI snapshot recall: '{name}' connected.
  - PT: Recuperação de snapshots por MIDI: '{name}' ligado.
  - [ ] OK    Fix: 

- **`midiPortDisconnected`**
  - EN: MIDI snapshot recall: '{name}' is not connected. It reconnects when it comes back.
  - PT: Recuperação de snapshots por MIDI: '{name}' não está ligado. Volta a ligar-se quando reaparecer.
  - [ ] OK    Fix: 

- **`midiPortRefused`**
  - EN: MIDI snapshot recall: '{name}' could not be opened. Another application may be using it. Retrying every 2 s.
  - PT: Recuperação de snapshots por MIDI: não foi possível abrir '{name}'. Pode estar em uso por outra aplicação. Nova tentativa a cada 2 s.
  - [ ] OK    Fix: 

- **`noSnapshotSelected`**
  - EN: No snapshot selected.
  - PT: Nenhum snapshot selecionado.
  - [ ] OK    Fix: 

- **`scopeConfigured`**
  - EN: Scope configured for next snapshot.
  - PT: Âmbito configurado para o próximo snapshot.
  - [ ] OK    Fix: 

- **`scopeSaved`**
  - EN: Snapshot scope saved.
  - PT: Âmbito do snapshot guardado.
  - [ ] OK    Fix: 

- **`scopeWindowClosed`**
  - EN: The channels or the project folder have changed: the snapshot scope window was closed and nothing of it was kept.
  - PT: Os canais ou a pasta do projeto mudaram: a janela de âmbito do snapshot foi fechada e nada dela foi guardado.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - PT: Por favor, selecione primeiro uma pasta de projeto em System Config.
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} set to Single
  - PT: Entrada {channel} definida como Individual
  - [ ] OK    Fix: 

- **`snapshotActionCancelled`**
  - EN: The snapshot button you were holding was cancelled, because the selection changed.
  - PT: O botão de snapshot que mantinha premido foi cancelado, porque a seleção mudou.
  - [ ] OK    Fix: 

- **`snapshotDeleted`**
  - EN: Snapshot '{name}' deleted.
  - PT: Snapshot '{name}' eliminado.
  - [ ] OK    Fix: 

- **`snapshotEffectsSkipped`**
  - EN: Snapshot '{name}': {n} effect entries skipped, no effect channel {ids}
  - PT: Snapshot “{name}”: {n} entradas de efeito ignoradas, sem canal de efeito {ids}
  - [ ] OK    Fix: 

- **`snapshotEntriesSkipped`**
  - EN: Snapshot '{name}' loaded; {n} entries skipped, no channel {numbers}
  - PT: Snapshot “{name}” carregado; {n} entradas ignoradas, sem canal {numbers}
  - [ ] OK    Fix: 

- **`snapshotLoaded`**
  - EN: Snapshot '{name}' loaded.
  - PT: Snapshot '{name}' carregado.
  - [ ] OK    Fix: 

- **`snapshotLoadedByMidi`**
  - EN: Snapshot '{name}' recalled by MIDI.
  - PT: Snapshot '{name}' recuperado por MIDI.
  - [ ] OK    Fix: 

- **`snapshotLoadedWithoutScope`**
  - EN: Snapshot '{name}' loaded (without scope).
  - PT: Snapshot '{name}' carregado (sem âmbito).
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot '{name}' not found.
  - PT: Snapshot '{name}' não encontrado.
  - [ ] OK    Fix: 

- **`snapshotPatchMismatchApplied`**
  - EN: Snapshot '{name}' applied, but it was stored under a different patching ({n} channel(s) differ) — check the channel list
  - PT: Snapshot “{name}” aplicado, mas foi guardado com outro patch ({n} canal(is) diferem) — verifique a lista de canais
  - [ ] OK    Fix: 

- **`snapshotRecallFailed`**
  - EN: Snapshot '{name}' could not be recalled: {error}
  - PT: Não foi possível recuperar o snapshot '{name}': {error}
  - [ ] OK    Fix: 

- **`snapshotScopeUpdated`**
  - EN: Snapshot '{name}' scope updated.
  - PT: Âmbito do snapshot '{name}' atualizado.
  - [ ] OK    Fix: 

- **`snapshotStored`**
  - EN: Snapshot '{name}' stored.
  - PT: Snapshot '{name}' guardado.
  - [ ] OK    Fix: 

- **`snapshotUpdated`**
  - EN: Snapshot '{name}' updated.
  - PT: Snapshot '{name}' atualizado.
  - [ ] OK    Fix: 

- **`trackingDisabled`**
  - EN: Tracking disabled for Input {channel}
  - PT: Rastreamento desativado para Entrada {channel}
  - [ ] OK    Fix: 

- **`trackingSwitched`**
  - EN: Tracking switched from Input {from} to Input {to}
  - PT: Rastreamento mudou de Entrada {from} para Entrada {to}
  - [ ] OK    Fix: 

## `inputs.warnings`

- **`floorReflections.base`**
  - EN: Floor reflections are enabled for this input but cannot be produced:
  - PT: As reflexões do chão estão ativadas para esta entrada mas não podem ser produzidas:
  - [ ] OK    Fix: 

- **`floorReflections.noSpeakers`**
  - EN: no speaker has floor reflections enabled with strictly positive horizontal and vertical parallax (listener head away from and above the speaker).
  - PT: nenhum altifalante tem as reflexões do chão ativadas com paralaxe horizontal e vertical estritamente positivas (cabeça do ouvinte afastada e acima do altifalante).
  - [ ] OK    Fix: 

- **`floorReflections.onFloor`**
  - EN: the source is on the floor — raise it above the floor (Z > 0) for reflections.
  - PT: a fonte está no chão — eleve-a acima do chão (Z > 0) para haver reflexões.
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: The live-source tamer is enabled for this input, but no speaker has live-source attenuation enabled. Enable it on at least one output for this to take effect.
  - PT: O domador de fonte ao vivo está ativado para esta entrada, mas nenhum altifalante tem a atenuação de fonte ao vivo ativada. Ative-a em pelo menos uma saída para que produza efeito.
  - [ ] OK    Fix: 

- **`minimalLatency`**
  - EN: Minimal latency is enabled for this input, but no speaker has minimal latency enabled. Enable it on at least one output for this to take effect.
  - PT: A latência mínima está ativada para esta entrada, mas nenhum altifalante tem a latência mínima ativada. Ative-a em pelo menos uma saída para que produza efeito.
  - [ ] OK    Fix: 

- **`short`**
  - EN: no effect
  - PT: sem efeito
  - [ ] OK    Fix: 

## `levelMeter.effects`

- **`tooltip`**
  - EN: effects engine: last {last} ms | budget {budget} ms | 3s peak {peak} ms | {batches} batch(es) per wake
  - PT: motor de efeitos: último {last} ms | orçamento {budget} ms | pico 3 s {peak} ms | {batches} lote(s) por ativação
  - [ ] OK    Fix: 

## `levelMeter.gpuStrip`

- **`inactive`**
  - EN: inactive
  - PT: inativo
  - [ ] OK    Fix: 

- **`status`**
  - EN: underruns W:{wu} R:{ru} | depth {wd}/{rd} | latency {wl}/{rl} ms
  - PT: underruns W:{wu} R:{ru} | profundidade {wd}/{rd} | latência {wl}/{rl} ms
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms | underruns {under}
  - PT: último {last} ms | orçamento {budget} ms | pico 3 s {peak} ms | underruns {under}
  - [ ] OK    Fix: 

- **`tooltipNoUnderruns`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms
  - PT: último {last} ms | orçamento {budget} ms | pico 3 s {peak} ms
  - [ ] OK    Fix: 

## `levelMeter.tooltips`

- **`clearSolo`**
  - EN: Disengage all solo toggles
  - PT: Desativar todos os solos
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Display the contribution of the input to all outputs in the Level Meter display (in Single mode) and play binaural render of soloed inputs
  - PT: Mostrar a contribuição da entrada para todas as saídas no medidor de nível (em modo Solo único) e reproduzir renderização binaural das entradas em solo
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - PT: Único: uma entrada de cada vez. Múltiplo: várias entradas simultaneamente.
  - [ ] OK    Fix: 

## `map`

- **`detachedMessage`**
  - EN: The map is displayed in a separate window.
  - PT: O mapa está exibido em uma janela separada.
  - [ ] OK    Fix: 

## `map.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - PT: Entrada {channel} atribuída ao Cluster {cluster}
  - [ ] OK    Fix: 

- **`assignedClusterMulti`**
  - EN: {count} inputs assigned to Cluster {cluster}
  - PT: {count} entradas atribuídas ao Cluster {cluster}
  - [ ] OK    Fix: 

- **`clusterBrokenUp`**
  - EN: Cluster {cluster} broken up
  - PT: Cluster {cluster} dissolvido
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} removed from cluster
  - PT: Entrada {channel} removida do cluster
  - [ ] OK    Fix: 

- **`setSingleMulti`**
  - EN: {count} inputs removed from clusters
  - PT: {count} entradas removidas dos clusters
  - [ ] OK    Fix: 

## `map.shapes`

- **`help.colour`**
  - EN: Outline colour of the selected shapes, or of the next shapes drawn.
  - PT: Cor do contorno das formas selecionadas, ou das próximas formas desenhadas.
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes (Ctrl/Cmd+C). Pasted on a gradient map, they keep their position.
  - PT: Copia as formas selecionadas (Ctrl/Cmd+C). Coladas num mapa de gradiente, mantêm a posição.
  - [ ] OK    Fix: 

- **`help.dashed`**
  - EN: Draw the outline dashed.
  - PT: Desenha o contorno tracejado.
  - [ ] OK    Fix: 

- **`help.delete`**
  - EN: Delete the selected shapes (Delete key).
  - PT: Exclui as formas selecionadas (tecla Delete).
  - [ ] OK    Fix: 

- **`help.editPoints`**
  - EN: Drag the points of a line, polygon or rectangle. Double-click a point to remove it, or an edge to add one. Hold Shift to keep the dragged point level or plumb with its neighbour.
  - PT: Arraste os pontos de uma linha, polígono ou retângulo. Clique duas vezes num ponto para removê-lo, ou num lado para adicionar um. Segure Shift para manter o ponto arrastado na horizontal ou vertical em relação ao vizinho.
  - [ ] OK    Fix: 

- **`help.ellipse`**
  - EN: Drag to draw an ellipse. Hold Shift for a circle.
  - PT: Arraste para desenhar uma elipse. Segure Shift para um círculo.
  - [ ] OK    Fix: 

- **`help.freehand`**
  - EN: Drag to sketch a line. Finishing near the start closes the shape.
  - PT: Arraste para traçar uma linha. Terminar perto do início fecha a forma.
  - [ ] OK    Fix: 

- **`help.label`**
  - EN: Text shown above the selected shapes. Press Enter to apply.
  - PT: Texto mostrado acima das formas selecionadas. Pressione Enter para aplicar.
  - [ ] OK    Fix: 

- **`help.line`**
  - EN: Click to add points; double-click or press Enter to finish. The line stays open. Backspace removes the last point, Escape cancels. Hold Shift for horizontal or vertical segments.
  - PT: Clique para adicionar pontos; clique duas vezes ou pressione Enter para terminar. A linha fica aberta. Backspace remove o último ponto, Esc cancela. Segure Shift para segmentos horizontais ou verticais.
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes (Ctrl/Cmd+V). Shapes from a gradient map land in place; shapes copied on the map are offset by 0.5 m.
  - PT: Cola formas (Ctrl/Cmd+V). Formas de um mapa de gradiente ficam no mesmo lugar; as copiadas no mapa são deslocadas 0,5 m.
  - [ ] OK    Fix: 

- **`help.polygon`**
  - EN: Click to add points; click the first point, double-click or press Enter to close the shape. Hold Shift for horizontal or vertical segments.
  - PT: Clique para adicionar pontos; clique no primeiro ponto, clique duas vezes ou pressione Enter para fechar a forma. Segure Shift para segmentos horizontais ou verticais.
  - [ ] OK    Fix: 

- **`help.rectangle`**
  - EN: Drag to draw a rectangle. Hold Shift for a square.
  - PT: Arraste para desenhar um retângulo. Segure Shift para um quadrado.
  - [ ] OK    Fix: 

- **`help.select`**
  - EN: Select shapes by their outline: drag to move, the corner handles resize (Shift keeps the proportions), the round handle rotates (Shift snaps to 15°). Drag on empty space to select several; Shift+click adds or removes a shape.
  - PT: Selecione as formas pelo contorno: arraste para mover, as alças dos cantos redimensionam (Shift mantém as proporções), a alça redonda gira (Shift ajusta em passos de 15°). Arraste num espaço vazio para selecionar várias; Shift+clique adiciona ou remove uma forma.
  - [ ] OK    Fix: 

- **`help.width`**
  - EN: Outline width in screen pixels: the same at every zoom.
  - PT: Espessura do contorno em pixels de tela: a mesma em qualquer zoom.
  - [ ] OK    Fix: 

- **`messages.copied`**
  - EN: {count} shape(s) copied
  - PT: {count} forma(s) copiada(s)
  - [ ] OK    Fix: 

- **`messages.limit`**
  - EN: The map holds at most {count} shapes
  - PT: O mapa comporta no máximo {count} formas
  - [ ] OK    Fix: 

- **`messages.noPoints`**
  - EN: An ellipse has no points to edit: use Select to resize it
  - PT: Uma elipse não tem pontos para editar: use Select para redimensioná-la
  - [ ] OK    Fix: 

## `map.tooltips`

- **`detach`**
  - EN: Detach the map into a separate window for dual-screen setups
  - PT: Destacar o mapa em uma janela separada para configurações de tela dupla
  - [ ] OK    Fix: 

- **`editShapes`**
  - EN: Draw outline shapes on the map as visual aids: stage edges, set pieces, zones. Inputs are locked while editing; pan and zoom still work. Saved with the system configuration and shown on the remote tablet.
  - PT: Desenha formas de contorno no mapa como auxílios visuais: bordas do palco, cenário, zonas. As entradas ficam bloqueadas durante a edição; o deslocamento e o zoom continuam funcionando. Salvas com a configuração do sistema e mostradas no tablet remoto.
  - [ ] OK    Fix: 

- **`fitInputs`**
  - EN: Adjust the zoom and panning to fit all visible inputs on the display
  - PT: Ajustar o zoom e panorâmica para exibir todas as entradas visíveis
  - [ ] OK    Fix: 

- **`fitStage`**
  - EN: Adjust the zoom and panning to fit the stage on the display
  - PT: Ajustar o zoom e panorâmica para exibir o palco
  - [ ] OK    Fix: 

- **`levels`**
  - EN: Display the levels for inputs and outputs on the map
  - PT: Mostrar os níveis de entradas e saídas no mapa
  - [ ] OK    Fix: 

- **`secondaryTouch`**
  - EN: Suspend or restore the second-finger edits: input rotation and height, stereo image, cluster rotation and scale. Pan and zoom still work. Not saved.
  - PT: Suspender ou reativar as edições com o segundo dedo: rotação e altura das entradas, imagem estéreo, rotação e escala dos clusters. A panorâmica e o zoom continuam a funcionar. Não é guardado.
  - [ ] OK    Fix: 

## `meta`

- **`author`**
  - EN: WFS-DIY Team
  - PT: WFS-DIY Team
  - [ ] OK    Fix: 

- **`language`**
  - EN: English
  - PT: Português
  - [ ] OK    Fix: 

- **`locale`**
  - EN: en
  - PT: pt
  - [ ] OK    Fix: 

- **`version`**
  - EN: 1.0.0
  - PT: 1.0.0
  - [ ] OK    Fix: 

## `network.dialogs`

- **`exportConfig`**
  - EN: Export Network Configuration
  - PT: Exportar Configuração de Rede
  - [ ] OK    Fix: 

- **`findMyRemoteMessage`**
  - EN: Enter the password for your remote device:
  - PT: Introduza a palavra-passe do seu comando:
  - [ ] OK    Fix: 

- **`findMyRemotePassword`**
  - EN: Password:
  - PT: Palavra-passe:
  - [ ] OK    Fix: 

- **`findMyRemoteTitle`**
  - EN: Find My Remote
  - PT: Encontrar o meu comando
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration
  - PT: Importar Configuração de Rede
  - [ ] OK    Fix: 

- **`removeTargetMessage`**
  - EN: Delete target '{name}'?
  - PT: Eliminar o destino '{name}'?
  - [ ] OK    Fix: 

- **`removeTargetTitle`**
  - EN: Remove Target
  - PT: Remover destino
  - [ ] OK    Fix: 

- **`trackingConflictsCluster`**
  - EN: Cluster {cluster}: Inputs
  - PT: Cluster {cluster}: Entradas
  - [ ] OK    Fix: 

- **`trackingConflictsContinue`**
  - EN: Continue
  - PT: Continuar
  - [ ] OK    Fix: 

- **`trackingConflictsHeader`**
  - EN: The following clusters have multiple inputs with tracking enabled:
  - PT: Os seguintes clusters têm várias entradas com rastreamento ativado:
  - [ ] OK    Fix: 

- **`trackingConflictsMessage`**
  - EN: \nOnly one tracked input per cluster is allowed. If you continue, tracking will be kept only for the first input in each cluster.
  - PT: \nApenas é permitida uma entrada com tracking por cluster. Se continuar, o tracking será mantido apenas para a primeira entrada de cada cluster.
  - [ ] OK    Fix: 

- **`trackingConflictsTitle`**
  - EN: Tracking Conflicts Detected
  - PT: Conflitos de tracking detetados
  - [ ] OK    Fix: 

## `network.help`

- **`addTarget`**
  - EN: Add new network target.
  - PT: Adicionar novo destino de rede.
  - [ ] OK    Fix: 

- **`admAxisSwap`**
  - EN: Which incoming ADM-OSC axis maps to this internal axis.
  - PT: Qual eixo ADM-OSC de entrada é mapeado para este eixo interno.
  - [ ] OK    Fix: 

- **`admAzFlip`**
  - EN: Invert the direction of incoming azimuth.
  - PT: Inverter a direção do azimute de entrada.
  - [ ] OK    Fix: 

- **`admAzOffset`**
  - EN: Azimuth offset (deg) applied to incoming ADM-OSC azimuth.
  - PT: Offset de azimute (graus) aplicado ao azimute ADM-OSC de entrada.
  - [ ] OK    Fix: 

- **`admBreakpoint`**
  - EN: Normalized breakpoint (0-1) for piecewise linear stretch.
  - PT: Ponto de ruptura normalizado (0-1) para alongamento linear por partes.
  - [ ] OK    Fix: 

- **`admCenterOffset`**
  - EN: Physical position (m) where normalized 0.0 maps to.
  - PT: Posição física (m) para a qual o valor normalizado 0.0 é mapeado.
  - [ ] OK    Fix: 

- **`admDistMax`**
  - EN: Maximum physical distance (m) at ADM-OSC distance=1.
  - PT: Distância física máxima (m) em ADM-OSC distance=1.
  - [ ] OK    Fix: 

- **`admDistMin`**
  - EN: Minimum physical distance (m) at ADM-OSC distance=0.
  - PT: Distância física mínima (m) em ADM-OSC distance=0.
  - [ ] OK    Fix: 

- **`admElFlip`**
  - EN: Invert the sign of incoming elevation.
  - PT: Inverter o sinal da elevação de entrada.
  - [ ] OK    Fix: 

- **`admInnerWidth`**
  - EN: Physical extent (m) from center to breakpoint.
  - PT: Extensão física (m) do centro ao ponto de ruptura.
  - [ ] OK    Fix: 

- **`admInputAssign`**
  - EN: Assign this input to an ADM-OSC mapping for receive/transmit.
  - PT: Atribuir esta entrada a um mapeamento ADM-OSC para recepção/transmissão.
  - [ ] OK    Fix: 

- **`admLinkAll`**
  - EN: Select all 6 sides at once for uniform editing.
  - PT: Selecionar todos os 6 lados de uma vez para edição uniforme.
  - [ ] OK    Fix: 

- **`admMapping`**
  - EN: Select an ADM-OSC mapping to configure. Cart = Cartesian (xyz), Polar = spherical (aed).
  - PT: Selecionar um mapeamento ADM-OSC para configurar. Cart = Cartesiano (xyz), Polar = esférico (aed).
  - [ ] OK    Fix: 

- **`admMappingPanel`**
  - EN: Drag dots to edit mapping. Click axis title to swap, click Flip to invert. Hold Shift to edit both sides symmetrically.
  - PT: Arrastar pontos para editar o mapeamento. Clicar no título do eixo para trocar, clicar em Flip para inverter. Manter Shift para editar ambos os lados simetricamente.
  - [ ] OK    Fix: 

- **`admOuterWidth`**
  - EN: Physical extent (m) from breakpoint to ±1.
  - PT: Extensão física (m) do ponto de ruptura a ±1.
  - [ ] OK    Fix: 

- **`admSideSelect`**
  - EN: Select sides to edit. Changes apply to all selected sides at once.
  - PT: Selecionar lados para editar. As alterações se aplicam a todos os lados selecionados simultaneamente.
  - [ ] OK    Fix: 

- **`admSignFlip`**
  - EN: Invert the sign of the incoming axis value.
  - PT: Inverter o sinal do valor do eixo de entrada.
  - [ ] OK    Fix: 

- **`currentIP`**
  - EN: IP address of the Processor.
  - PT: Endereço IP do processador.
  - [ ] OK    Fix: 

- **`dataMode`**
  - EN: Select UDP or TCP data transmission.
  - PT: Selecionar transmissão de dados UDP ou TCP.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Network Configuration to file.
  - PT: Exportar a configuração de rede para um ficheiro.
  - [ ] OK    Fix: 

- **`findMyRemote`**
  - EN: Make your Remote Flash and Buzz to Find it.
  - PT: Faça o seu comando piscar e vibrar para o encontrar.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration from file.
  - PT: Importar a configuração de rede a partir de um ficheiro.
  - [ ] OK    Fix: 

- **`networkInterface`**
  - EN: Select the Network Interface.
  - PT: Selecionar a Network Interface.
  - [ ] OK    Fix: 

- **`openLogWindow`**
  - EN: Open Network Logging window.
  - PT: Abrir a janela de registo de rede.
  - [ ] OK    Fix: 

- **`oscQueryEnable`**
  - EN: Enable/disable OSC Query server for automatic parameter discovery via HTTP/WebSocket.
  - PT: Ativar/desativar o servidor OSC Query para a descoberta automática de parâmetros via HTTP/WebSocket.
  - [ ] OK    Fix: 

- **`oscQueryPort`**
  - EN: HTTP port for OSC Query discovery. Other apps can browse parameters at http://localhost:<port>/
  - PT: Porta HTTP para a descoberta OSC Query. Outras aplicações podem navegar pelos parâmetros em http://localhost:<port>/
  - [ ] OK    Fix: 

- **`oscSourceFilter`**
  - EN: Filter incoming OSC: Accept All sources or only Registered connections with Rx enabled.
  - PT: Filtrar OSC recebido: aceitar todas as fontes ou apenas conexões registadas com Rx ativo.
  - [ ] OK    Fix: 

- **`protocol`**
  - EN: Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.
  - PT: Selecionar o protocolo: DISABLED, OSC, REMOTE ou ADM-OSC.
  - [ ] OK    Fix: 

- **`psnInterface`**
  - EN: Network interface for PSN multicast reception
  - PT: Interface de rede para a receção multicast PSN
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Network Configuration from backup file.
  - PT: Recarregar a configuração de rede a partir do ficheiro de cópia de segurança.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Network Configuration from file.
  - PT: Recarregar a configuração de rede a partir de um ficheiro.
  - [ ] OK    Fix: 

- **`removeTarget`**
  - EN: Delete this Network Target.
  - PT: Eliminar este destino de rede.
  - [ ] OK    Fix: 

- **`rxEnable`**
  - EN: Enable or Disable Data Reception.
  - PT: Ativar ou desativar a receção de dados.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Network Configuration to file.
  - PT: Guardar a configuração de rede num ficheiro.
  - [ ] OK    Fix: 

- **`targetIP`**
  - EN: IP Address of the Target (use 127.0.0.1 for local host).
  - PT: Endereço IP do destino (usar 127.0.0.1 para o host local).
  - [ ] OK    Fix: 

- **`targetName`**
  - EN: Network Target Name.
  - PT: Nome do destino de rede.
  - [ ] OK    Fix: 

- **`tcpPort`**
  - EN: TCP Receive Port of the Processor.
  - PT: Porta de receção TCP do processador.
  - [ ] OK    Fix: 

- **`trackingEnabled`**
  - EN: Enable or Disable Incoming Tracking data processing.
  - PT: Ativar ou desativar o processamento de dados de tracking recebidos.
  - [ ] OK    Fix: 

- **`trackingFlipX`**
  - EN: Invert Axis of Tracking X Coordinate.
  - PT: Inverter o eixo da coordenada X do tracking.
  - [ ] OK    Fix: 

- **`trackingFlipY`**
  - EN: Invert Axis of Tracking Y Coordinate.
  - PT: Inverter o eixo da coordenada Y do tracking.
  - [ ] OK    Fix: 

- **`trackingFlipZ`**
  - EN: Invert Axis of Tracking Z Coordinate.
  - PT: Inverter o eixo da coordenada Z do tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetX`**
  - EN: Offset Tracking X Coordinate.
  - PT: Deslocamento da coordenada X do tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetY`**
  - EN: Offset Tracking Y Coordinate.
  - PT: Deslocamento da coordenada Y do tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetZ`**
  - EN: Offset Tracking Z Coordinate.
  - PT: Deslocamento da coordenada Z do tracking.
  - [ ] OK    Fix: 

- **`trackingOscPath`**
  - EN: OSC Path for the Tracking in OSC Mode (starts with a /)
  - PT: OSC Path para o tracking em modo OSC (começa com /)
  - [ ] OK    Fix: 

- **`trackingPort`**
  - EN: Specify the Port to receive Tracking data.
  - PT: Especificar a porta para receber dados de tracking.
  - [ ] OK    Fix: 

- **`trackingProtocol`**
  - EN: Select the type of Tracking Protocol.
  - PT: Selecionar o tipo de protocolo de tracking.
  - [ ] OK    Fix: 

- **`trackingScaleX`**
  - EN: Scale Tracking X Coordinate.
  - PT: Escala da coordenada X do tracking.
  - [ ] OK    Fix: 

- **`trackingScaleY`**
  - EN: Scale Tracking Y Coordinate.
  - PT: Escala da coordenada Y do tracking.
  - [ ] OK    Fix: 

- **`trackingScaleZ`**
  - EN: Scale Tracking Z Coordinate.
  - PT: Escala da coordenada Z do tracking.
  - [ ] OK    Fix: 

- **`txEnable`**
  - EN: Enable or Disable Data Transmission.
  - PT: Ativar ou desativar a transmissão de dados.
  - [ ] OK    Fix: 

- **`txPort`**
  - EN: Transmit Port for this Target.
  - PT: Porta de transmissão para este destino.
  - [ ] OK    Fix: 

- **`udpPort`**
  - EN: UDP Receive Port of the Processor.
  - PT: Porta de receção UDP do processador.
  - [ ] OK    Fix: 

## `network.messages`

- **`configExported`**
  - EN: Network configuration exported.
  - PT: Configuração de rede exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Network configuration imported.
  - PT: Configuração de rede importada.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Network configuration loaded from backup.
  - PT: Configuração de rede carregada do backup.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Network config file not found.
  - PT: Ficheiro de configuração de rede não encontrado.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Network configuration reloaded.
  - PT: Configuração de rede recarregada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Network configuration saved.
  - PT: Configuração de rede guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - PT: Erro: {error}
  - [ ] OK    Fix: 

- **`findDeviceSent`**
  - EN: Find Device command sent.
  - PT: Comando Encontrar dispositivo enviado.
  - [ ] OK    Fix: 

- **`godotCueCreated`**
  - EN: Go.dot cue created: {name}
  - PT: Cue Go.dot criado: {name}
  - [ ] OK    Fix: 

- **`godotCueRefused`**
  - EN: Go.dot refused the cue: {reason}
  - PT: O Go.dot recusou o cue: {reason}
  - [ ] OK    Fix: 

- **`godotCueUpdated`**
  - EN: Go.dot cue updated: {name}
  - PT: Cue Go.dot atualizado: {name}
  - [ ] OK    Fix: 

- **`godotDeclareRefused`**
  - EN: Go.dot refused WFS-DIY's declaration: {reason}
  - PT: O Go.dot recusou a declaração do WFS-DIY: {reason}
  - [ ] OK    Fix: 

- **`godotDeclared`**
  - EN: WFS-DIY is declared in Go.dot
  - PT: O WFS-DIY está declarado no Go.dot
  - [ ] OK    Fix: 

- **`godotDescribeFailed`**
  - EN: Go.dot could not read WFS-DIY's parameters: {problem}
  - PT: O Go.dot não conseguiu ler os parâmetros do WFS-DIY: {problem}
  - [ ] OK    Fix: 

- **`godotDescribed`**
  - EN: Go.dot read {count} WFS-DIY parameters for its menus
  - PT: O Go.dot leu {count} parâmetros do WFS-DIY para os seus menus
  - [ ] OK    Fix: 

- **`godotNoAnswer`**
  - EN: No answer from Go.dot: is it running, and does its Network tab let this machine in?
  - PT: Sem resposta do Go.dot: está em execução, e o separador Network aceita esta máquina?
  - [ ] OK    Fix: 

- **`maxTargetsReached`**
  - EN: Maximum Number of Targets/Servers Reached.
  - PT: Número máximo de destinos/servidores atingido.
  - [ ] OK    Fix: 

- **`noBackupFound`**
  - EN: No backup files found.
  - PT: Nenhum ficheiro de backup encontrado.
  - [ ] OK    Fix: 

- **`onlyOneRemote`**
  - EN: Only one REMOTE connection is allowed.
  - PT: Apenas uma ligação REMOTA é permitida.
  - [ ] OK    Fix: 

- **`oscManagerError`**
  - EN: Error: OSC Manager not available
  - PT: Erro: gestor OSC não disponível
  - [ ] OK    Fix: 

- **`passwordEmpty`**
  - EN: Password cannot be empty.
  - PT: A palavra-passe não pode estar vazia.
  - [ ] OK    Fix: 

- **`portUnavailable`**
  - EN: {what}: port {port} could not be opened. Another program may be using it.
  - PT: {what}: não foi possível abrir a porta {port}. Outro programa pode estar a usá-la.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - PT: Por favor, selecione primeiro uma pasta de projeto em System Config.
  - [ ] OK    Fix: 

## `network.remote`

- **`notResponding`**
  - EN: Remote not responding — check the tablet's IP/port and that WFS Control is running and up to date
  - PT: Remote não responde — verifique o IP/porta do tablet e se o WFS Control está em execução e atualizado
  - [ ] OK    Fix: 

- **`protocolMismatch`**
  - EN: Remote app uses protocol v{remote}, expected v{local} — update the tablet app
  - PT: A app remota usa o protocolo v{remote}, esperado v{local} — atualize a app do tablet
  - [ ] OK    Fix: 

- **`sendFailing`**
  - EN: Sending to the tablet fails — on macOS, allow WFS-DIY under System Settings › Privacy & Security › Local Network, and check that this computer is on the tablet's network
  - PT: O envio para o tablet falha — no macOS, permita o WFS-DIY em Definições do Sistema › Privacidade e segurança › Rede local, e verifique se este computador está na rede do tablet
  - [ ] OK    Fix: 

## `networkLog.dialogs`

- **`exportCompleteMessage`**
  - EN: Log exported to: {path}
  - PT: Registo exportado para: {path}
  - [ ] OK    Fix: 

- **`exportCompleteTitle`**
  - EN: Export Complete
  - PT: Exportação Completa
  - [ ] OK    Fix: 

- **`exportFailedMessage`**
  - EN: Could not write to file: {path}
  - PT: Não foi possível escrever no ficheiro: {path}
  - [ ] OK    Fix: 

- **`exportFailedTitle`**
  - EN: Export Failed
  - PT: Exportação Falhou
  - [ ] OK    Fix: 

## `networkLog.status`

- **`rejected`**
  - EN: REJECTED
  - PT: REJEITADO
  - [ ] OK    Fix: 

## `outputs.dialogs`

- **`export`**
  - EN: Export Output Configuration
  - PT: Exportar Configuração de Saída
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Output Configuration
  - PT: Importar Configuração de Saída
  - [ ] OK    Fix: 

## `outputs.help`

- **`angleOff`**
  - EN: Output Channel Will Not Amplify Objects in this Angle in Front of it. (changes may affect the rest of the array)
  - PT: O canal de saída não amplificará objetos neste ângulo à frente dele. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Output Channel Will Amplify Objects in this Angle in its Back. (changes may affect the rest of the array)
  - PT: O canal de saída amplificará objetos neste ângulo atrás dele. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`applyToArray`**
  - EN: Apply Changes to the rest of the Array (Absolute value or Relative changes).
  - PT: Aplicar alterações ao resto do array (valor absoluto ou alterações relativas).
  - [ ] OK    Fix: 

- **`arrayMute`**
  - EN: Mute or unmute every speaker of this output's array. Session only: not saved with the project and cleared when one is loaded. Unavailable for Single outputs.
  - PT: Silenciar ou reativar todos os altifalantes do array desta saída. Apenas para a sessão: não é guardado com o projeto e é anulado ao carregar um. Indisponível para saídas Single.
  - [ ] OK    Fix: 

- **`arraySelector`**
  - EN: Selected Output Channel is part of Array.
  - PT: O canal de saída selecionado faz parte de um array.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Output Channel Attenuation. (changes may affect the rest of the array)
  - PT: Atenuação do canal de saída. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Output Channel Number and Selection.
  - PT: Numero e seleção do canal de saída.
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - PT: Modo de exibição de coordenadas: cartesiano (X/Y/Z), cilíndrico (raio/azimute/altura) ou esférico (raio/azimute/elevação).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Output Channel Delay (positive values) or Latency Compensation (negative values). (changes may affect the rest of the array)
  - PT: Atraso do canal de saída (valores positivos) ou compensação de latência (valores negativos). (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`directional`**
  - EN: Output Channel Directional Control. Drag to change orientation, Shift+drag for Angle Off, Alt+drag for Angle On. (changes may affect the rest of the array)
  - PT: Controlo direcional do canal de saída. Arrastar para alterar orientação, Shift+arrastar para Angle Off, Alt+arrastar para Angle On. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Ratio of Distance Attenuation for Selected Output. (changes may affect the rest of the array)
  - PT: Proporção de atenuação por distância para a saída selecionada. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle Band {band} on/off. When off the band is bypassed.
  - PT: Ativar/desativar a banda {band}. Desativada, a banda é ignorada.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this output.
  - PT: Ativar ou desativar o EQ para esta saída.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all EQ bands to their default values.
  - PT: Pressão longa para redefinir todas as bandas EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Output EQ Band {band} frequency (20 Hz - 20 kHz).
  - PT: Frequência Output EQ banda {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Output EQ Band {band} gain (-24 to +24 dB).
  - PT: Ganho Output EQ banda {band} (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Output EQ Band {band} Q factor (0.1 - 10.0).
  - PT: Fator Q Output EQ banda {band} (0.1 - 10.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset Band {band} to its default values.
  - PT: Pressão longa para redefinir a banda {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Output EQ Band {band} filter shape.
  - PT: Forma do filtro Output EQ banda {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Output Configuration to file (with file explorer window).
  - PT: Exportar a configuração de saída para ficheiro (com janela do explorador).
  - [ ] OK    Fix: 

- **`floorReflections`**
  - EN: Allow or exclude this speaker from Floor Reflections.
  - PT: Permitir ou excluir este altifalante das Floor Reflections.
  - [ ] OK    Fix: 

- **`hParallax`**
  - EN: Horizontal Distance from Speaker to 'Targeted' Listener. (changes may affect the rest of the array)
  - PT: Distância horizontal do altifalante ao ouvinte « alvo ». (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: Loss of High Frequency Depending on Distance from Object to Output. (changes may affect the rest of the array)
  - PT: Perda de altas frequências em função da distância do objeto à saída. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Output Configuration from file (with file explorer window).
  - PT: Importar a configuração de saída a partir de ficheiro (com janela do explorador).
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: Allow or exclude this speaker from Live Source Attenuation. (may affect the rest of the array)
  - PT: Permitir ou excluir este altifalante da atenuação Live Source. (pode afetar o resto do array)
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide The Selected Output on the Map.
  - PT: Tornar visível ou ocultar a saída selecionada no mapa.
  - [ ] OK    Fix: 

- **`minLatency`**
  - EN: Allow or exclude this speaker from Minimal Latency processing. (may affect the rest of the array)
  - PT: Permitir ou excluir este altifalante do processamento Minimal Latency. (pode afetar o resto do array)
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Output Channel Name (editable).
  - PT: Nome exibido do canal de saída (editável).
  - [ ] OK    Fix: 

- **`outputOn`**
  - EN: Switch this output off for the whole show, or back on. Off, nothing is sent to it and it is hidden on the Map, on the tablet and in the input visualisation. It keeps its number, its hardware output, its mutes and its array settings.
  - PT: Desativar esta saída para todo o espetáculo, ou reativá-la. Desativada, não recebe nada e fica oculta no mapa, no tablet e na visualização das entradas. Mantém o seu número, a sua saída de hardware, os seus mutes e as definições do seu array.
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Output Channel Vertical Orientation used to Determine which Objects get amplified. (changes may affect the rest of the array)
  - PT: Orientação vertical do canal de saída usada para determinar quais objetos são amplificados. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Output Channel {name} ({unit}).
  - PT: Canal de saída {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Output Channel {name} ({unit}).
  - PT: Canal de saída {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Output Channel {name} ({unit}).
  - PT: Canal de saída {name} ({unit}).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Output Configuration from backup file.
  - PT: Recarregar a configuração de saída a partir do ficheiro de backup.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Output Configuration from file.
  - PT: Recarregar a configuração de saída a partir do ficheiro.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Output Configuration to file (with backup).
  - PT: Guardar a configuração de saída em ficheiro (com backup).
  - [ ] OK    Fix: 

- **`systemImport`**
  - EN: Open the speaker system of a d&b ArrayCalc project, an L-Acoustics Soundvision report or a Holophonix preset, rearrange it and write it to the outputs.
  - PT: Abrir o sistema de altifalantes de um projeto d&b ArrayCalc, de um relatório L-Acoustics Soundvision ou de um preset Holophonix, reorganizá-lo e escrevê-lo nas saídas.
  - [ ] OK    Fix: 

- **`vParallax`**
  - EN: Vertical Distance from Speaker to 'Targeted' Listener. Positive when the Speaker is Below the head of the Listener. (changes may affect the rest of the array)
  - PT: Distância vertical do altifalante ao ouvinte « alvo ». Positivo quando o altifalante está abaixo da cabeça do ouvinte. (as alterações podem afetar o resto do array)
  - [ ] OK    Fix: 

- **`wizardOfOutZ`**
  - EN: Open Wizard of OutZ to Position Speaker Arrays Conveniently.
  - PT: Abrir o Wizard of OutZ para posicionar arrays de altifalantes convenientemente.
  - [ ] OK    Fix: 

## `outputs.messages`

- **`arrayEditSingle`**
  - EN: Ctrl edit: change applied to this output only (Array {array} not affected)
  - PT: Edição com Ctrl: alteração aplicada apenas a esta saída (Array {array} não afetado)
  - [ ] OK    Fix: 

- **`arrayMuted`**
  - EN: Array {array} muted
  - PT: Array {array} silenciado
  - [ ] OK    Fix: 

- **`arrayUnmuted`**
  - EN: Array {array} unmuted
  - PT: Array {array} reativado
  - [ ] OK    Fix: 

- **`assignedToArray`**
  - EN: Output {num} assigned to Array {array}
  - PT: Saída {num} atribuída ao Array {array}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Output configuration loaded from backup.
  - PT: Configuração de saída carregada do backup.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Output configuration exported.
  - PT: Configuração de saída exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Output configuration imported.
  - PT: Configuração de saída importada.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Output configuration loaded.
  - PT: Configuração de saída carregada.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Output config file not found.
  - PT: Ficheiro de configuração de saída não encontrado.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Output configuration reloaded.
  - PT: Configuração de saída recarregada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Output configuration saved.
  - PT: Configuração de saída guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - PT: Erro: {error}
  - [ ] OK    Fix: 

- **`noBackup`**
  - EN: No backup output configuration found.
  - PT: Nenhum backup de configuração de saída encontrado.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - PT: Por favor, selecione primeiro uma pasta de projeto em System Config.
  - [ ] OK    Fix: 

- **`setToSingle`**
  - EN: Output {num} set to Single
  - PT: Saída {num} definida como Individual
  - [ ] OK    Fix: 

## `redundancy.alarm`

- **`cannotListen`**
  - EN: Another program holds the link's TCP port: the backup computer cannot reach this one. Choose another port on both.
  - PT: Outro programa ocupa a porta TCP da ligação: o computador de reserva não consegue chegar a este. Escolha outra porta nos dois.
  - [ ] OK    Fix: 

- **`differs`**
  - EN: The two computers do not hold the same show: {what}
  - PT: Os dois computadores não têm o mesmo espetáculo: {what}
  - [ ] OK    Fix: 

- **`noPeer`**
  - EN: The backup computer needs the address of the main computer.
  - PT: O computador Backup precisa do endereço do computador Main.
  - [ ] OK    Fix: 

- **`peerDeviceGone`**
  - EN: The other computer makes no sound: its audio interface ({device}) is gone.
  - PT: O outro computador não produz som: a sua interface de áudio ({device}) desapareceu.
  - [ ] OK    Fix: 

- **`peerLost`**
  - EN: The other computer is lost. This one is sending.
  - PT: O outro computador perdeu-se. Este está a enviar.
  - [ ] OK    Fix: 

- **`peerNoSound`**
  - EN: The other computer makes no sound: its processing does not run.
  - PT: O outro computador não produz som: o seu processamento não está a funcionar.
  - [ ] OK    Fix: 

- **`peerStalled`**
  - EN: The other computer is there but acts on nothing.
  - PT: O outro computador está presente mas não reage.
  - [ ] OK    Fix: 

- **`peerSwitchedOff`**
  - EN: Processing was switched off on the other computer: it would take over in silence.
  - PT: O processamento foi desligado no outro computador: assumiria em silêncio.
  - [ ] OK    Fix: 

- **`sameRole`**
  - EN: The other computer has the same role as this one. One must be the main computer, the other the backup computer.
  - PT: O outro computador tem a mesma função que este. Um tem de ser o computador Main e o outro o computador Backup.
  - [ ] OK    Fix: 

- **`twoMains`**
  - EN: Both computers are sending. Choose the one that keeps the show.
  - PT: Os dois computadores estão a enviar. Escolha o que fica com o espetáculo.
  - [ ] OK    Fix: 

- **`version`**
  - EN: The other computer runs another version of the link. Install the same version of WFS-DIY on both.
  - PT: O outro computador usa outra versão da ligação. Instale a mesma versão do WFS-DIY nos dois.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for the main computer. This one sends nothing.
  - PT: A aguardar o computador Main. Este não envia nada.
  - [ ] OK    Fix: 

## `redundancy.help`

- **`handOver`**
  - EN: Long press: the other computer sends from now on, and this one follows it.
  - PT: Pressão longa: o outro computador passa a enviar e este segue-o.
  - [ ] OK    Fix: 

- **`keep`**
  - EN: Long press: this computer keeps the show, and the other one follows it.
  - PT: Pressão longa: este computador fica com o espetáculo e o outro segue-o.
  - [ ] OK    Fix: 

- **`peers`**
  - EN: IP address of the main computer, as this one reaches it. Two addresses separated by a space for two network paths.
  - PT: Endereço IP do computador Main, tal como este o alcança. Dois endereços separados por um espaço para dois caminhos de rede.
  - [ ] OK    Fix: 

- **`peersOfBackup`**
  - EN: IP address of the backup computer. With an address here, only that computer may link to this one; with none, whichever computer asks.
  - PT: Endereço IP do computador Backup. Com um endereço aqui, só esse computador se pode ligar a este; sem nenhum, qualquer computador que o peça.
  - [ ] OK    Fix: 

- **`port`**
  - EN: TCP port of the link between the two computers. The same on both.
  - PT: Porta TCP da ligação entre os dois computadores. A mesma nos dois.
  - [ ] OK    Fix: 

- **`realign`**
  - EN: The show of the computer that sends goes whole to the one that follows it, which then holds the same.
  - PT: O espetáculo do computador que envia passa inteiro para o que o segue, que fica com o mesmo.
  - [ ] OK    Fix: 

- **`role`**
  - EN: This computer's part in a pair of processors. The main computer sends; the backup computer follows it and takes over when it falls silent. Kept on this computer, never in the show.
  - PT: A função deste computador num par de processadores. O computador Main envia; o computador Backup segue-o e assume quando ele se cala. Guardada neste computador, nunca no espetáculo.
  - [ ] OK    Fix: 

- **`seat`**
  - EN: What this computer is in the pair, and what it is doing.
  - PT: O que este computador é no par e o que está a fazer.
  - [ ] OK    Fix: 

- **`takeOver`**
  - EN: Long press: this computer sends from now on, and the other one follows it.
  - PT: Pressão longa: este computador passa a enviar e o outro segue-o.
  - [ ] OK    Fix: 

- **`takePatch`**
  - EN: Whether the backup computer takes the audio patch of the main computer (two identical audio interfaces) or keeps its own (different interfaces).
  - PT: Se o computador Backup fica com o patch de áudio do computador Main (duas interfaces de áudio idênticas) ou mantém o seu (interfaces diferentes).
  - [ ] OK    Fix: 

- **`timeout`**
  - EN: Silence from the other computer, in seconds, after which the link counts as lost. The backup computer then takes over.
  - PT: Silêncio do outro computador, em segundos, após o qual a ligação é dada como perdida. O computador Backup assume então.
  - [ ] OK    Fix: 

## `redundancy.messages`

- **`exportAsked`**
  - EN: Asked of the computer that sends, which writes the cue.
  - PT: Pedido ao computador que envia, que é quem escreve o cue.
  - [ ] OK    Fix: 

- **`exportHeld`**
  - EN: Not sent: this computer is not the one that sends. Do it on the other computer.
  - PT: Não enviado: este computador não é o que envia. Faça-o no outro computador.
  - [ ] OK    Fix: 

- **`heldElsewhere`**
  - EN: Held at the other computer: let go there first.
  - PT: Em uso no outro computador: solte-o lá primeiro.
  - [ ] OK    Fix: 

- **`importElsewhere`**
  - EN: This computer follows: bring the file in on the other one. Files are not sent between the two.
  - PT: Este computador segue o outro: importe o ficheiro no outro. Os ficheiros não são enviados entre os dois.
  - [ ] OK    Fix: 

- **`notAnAddress`**
  - EN: Not an IP address: {address}. Four numbers are needed, as in 192.168.1.20. Nothing was changed.
  - PT: Não é um endereço IP: {address}. São precisos quatro números, como em 192.168.1.20. Nada foi alterado.
  - [ ] OK    Fix: 

- **`recallAsked`**
  - EN: Snapshot {name}: asked of the computer that sends, which recalls it for both.
  - PT: Snapshot {name}: pedido ao computador que envia, que o recupera para os dois.
  - [ ] OK    Fix: 

- **`shapeElsewhere`**
  - EN: This computer follows: channels, shapes, sampler sets and network targets are added, moved or removed on the other one. It is put back.
  - PT: Este computador segue o outro: os canais, as formas, os sets do sampler e os destinos de rede são adicionados, movidos ou removidos no outro. Volta a ficar como estava.
  - [ ] OK    Fix: 

## `reverbs`

- **`noChannels`**
  - EN: No reverb channels configured.\n\nSet the number of Reverb Channels in System Config.
  - PT: Nenhum canal de reverberação configurado.\n\nDefina o número de Reverb Channels em System Config.
  - [ ] OK    Fix: 

## `reverbs.algorithm`

- **`irGpuActive`**
  - EN: GPU: {device} (+{ms} ms wet)
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`irGpuFallback`**
  - EN: GPU unavailable - using CPU: {error}
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.dialogs`

- **`export`**
  - EN: Export Reverb Configuration
  - PT: Exportar Configuração de Reverb
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Reverb Configuration
  - PT: Importar Configuração de Reverb
  - [ ] OK    Fix: 

## `reverbs.help`

- **`algoCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - PT: Frequência de crossover agudo para decaimento de 3 bandas (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`algoCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - PT: Frequência de crossover grave para decaimento de 3 bandas (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`algoDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 100%).
  - PT: Quantidade de difusão que controla a densidade de ecos (0 - 100%).
  - [ ] OK    Fix: 

- **`algoFDN`**
  - EN: Select FDN (Feedback Delay Network) reverb algorithm.
  - PT: Selecionar algoritmo de reverberação FDN (Feedback Delay Network).
  - [ ] OK    Fix: 

- **`algoFDNGpu`**
  - EN: Run the FDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - PT: Executa a reverb FDN na GPU (adiciona ~20 ms apenas ao sinal wet) ou na CPU. Retorna automaticamente à CPU se a GPU não estiver disponível.
  - [ ] OK    Fix: 

- **`algoFDNSize`**
  - EN: FDN delay line size multiplier (0.5 - 2.0x).
  - PT: Multiplicador do tamanho da linha de atraso FDN (0.5 - 2.0x).
  - [ ] OK    Fix: 

- **`algoIR`**
  - EN: Select IR (Impulse Response convolution) reverb algorithm.
  - PT: Selecionar algoritmo de reverberação IR (convolução por resposta impulsiva).
  - [ ] OK    Fix: 

- **`algoIRFile`**
  - EN: Select or import an impulse response file for convolution.
  - PT: Selecionar ou importar um ficheiro de resposta impulsiva para convolução.
  - [ ] OK    Fix: 

- **`algoIRGpu`**
  - EN: Run the IR convolution on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - PT: Executa a convolução IR na GPU (adiciona ~20 ms apenas ao sinal wet) ou na CPU. Retorna automaticamente à CPU se a GPU não estiver disponível.
  - [ ] OK    Fix: 

- **`algoIRLength`**
  - EN: Maximum impulse response length (0.1 - 6.0 seconds).
  - PT: Comprimento máximo da resposta impulsiva (0.1 - 6.0 segundos).
  - [ ] OK    Fix: 

- **`algoIRTrim`**
  - EN: Trim the start of the impulse response (0 - 100 ms).
  - PT: Cortar o início da resposta impulsiva (0 - 100 ms).
  - [ ] OK    Fix: 

- **`algoPerNode`**
  - EN: Use a separate IR for each reverb node, or share one IR.
  - PT: Usar uma IR separada para cada nó de reverberação, ou partilhar uma única IR.
  - [ ] OK    Fix: 

- **`algoRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - PT: Tempo de decaimento da reverberação RT60 (0.2 - 8.0 segundos).
  - [ ] OK    Fix: 

- **`algoRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - PT: Multiplicador RT60 de alta frequência (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - PT: Multiplicador RT60 de baixa frequência (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoSDN`**
  - EN: Select SDN (Scattering Delay Network) reverb algorithm.
  - PT: Selecionar algoritmo de reverberação SDN (Scattering Delay Network).
  - [ ] OK    Fix: 

- **`algoSDNGpu`**
  - EN: Run the SDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - PT: Executa a reverb SDN na GPU (adiciona ~20 ms apenas ao sinal wet) ou na CPU. Retorna automaticamente à CPU se a GPU não estiver disponível.
  - [ ] OK    Fix: 

- **`algoSDNScale`**
  - EN: SDN inter-node delay scale factor (0.5 - 4.0x).
  - PT: Fator de escala de atraso entre nós SDN (0.5 - 4.0x).
  - [ ] OK    Fix: 

- **`algoWetLevel`**
  - EN: Wet/dry mix level for reverb output (-60 to +12 dB).
  - PT: Nível de mistura wet/dry para a saída de reverberação (-60 a +12 dB).
  - [ ] OK    Fix: 

- **`angleOff`**
  - EN: Angle at which no amplification occurs (0-179 degrees).
  - PT: Ângulo no qual nenhuma amplificação ocorre (0-179 graus).
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Angle at which amplification starts (1-180 degrees).
  - PT: Ângulo no qual a amplificação começa (1-180 graus).
  - [ ] OK    Fix: 

- **`applyToAllNodes`**
  - EN: When ON, parameter edits are applied to every reverb node at once; when OFF, only the selected node. Runtime only - only future edits propagate.
  - PT: Quando ativado, as alterações de parâmetros aplicam-se a todos os nós de reverberação ao mesmo tempo; quando desativado, apenas ao nó selecionado. Apenas em tempo de execução - só as alterações futuras se propagam.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Reverb channel attenuation (-92 to 0 dB).
  - PT: Atenuação do canal de reverberação (-92 a 0 dB).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Reverb Channel Number and Selection.
  - PT: Número e seleção do canal de reverberação.
  - [ ] OK    Fix: 

- **`commonAtten`**
  - EN: Common attenuation percentage (0-100%).
  - PT: Percentagem de atenuação comum (0-100%).
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - PT: Modo de exibição de coordenadas: Cartesiano (X/Y/Z), Cilíndrico (raio/azimute/altura), ou Esférico (raio/azimute/elevação).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Reverb delay/latency compensation (-100 to +100 ms).
  - PT: Compensação de atraso/latência da reverberação (-100 a +100 ms).
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Distance attenuation for reverb return (-6.0 to 0.0 dB/m).
  - PT: Distance attenuation para o Reverb Return (-6.0 a 0.0 dB/m).
  - [ ] OK    Fix: 

- **`distanceAttenEnable`**
  - EN: Distance attenuation percentage (0-200%).
  - PT: Percentagem de Distance attenuation (0-200%).
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle pre-EQ Band {band} on/off. When off the band is bypassed.
  - PT: Ativar/desativar a banda pré-EQ {band}.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this reverb.
  - PT: Ativar ou desativar o processamento EQ para esta reverberação.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all pre-EQ bands to their default values.
  - PT: Pressão longa para redefinir todas as bandas pré-EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Pre-EQ Band {band} frequency (20 Hz - 20 kHz).
  - PT: Frequência pré-EQ banda {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Pre-EQ Band {band} gain (-24 to +24 dB).
  - PT: Ganho pré-EQ banda {band} (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Pre-EQ Band {band} Q factor (0.1 - 20.0).
  - PT: Fator Q pré-EQ banda {band} (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset pre-EQ Band {band} to its default values.
  - PT: Pressão longa para redefinir a banda pré-EQ {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Pre-EQ Band {band} filter shape.
  - PT: Forma do filtro pré-EQ banda {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Reverb Configuration to file (with file explorer window).
  - PT: Exportar a configuração de reverberação para ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: High frequency loss per meter (-6.0 to 0.0 dB/m).
  - PT: Perda de alta frequência por metro (-6.0 a 0.0 dB/m).
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Reverb Configuration from file (with file explorer window).
  - PT: Importar a configuração de reverberação a partir de ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide All Reverb Channels on the Map.
  - PT: Tornar visíveis ou ocultar todos os Reverb Channels no mapa.
  - [ ] OK    Fix: 

- **`miniLatencyTooltip`**
  - EN: Allow or exclude this reverb feed from Minimal Latency processing.
  - PT: Permitir ou excluir este envio de reverberação do processamento Minimal Latency.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Toggle mute for this output channel's reverb return.
  - PT: Ativar/desativar mudo do retorno de reverberação para esta saída.
  - [ ] OK    Fix: 

- **`muteMacros`**
  - EN: Quick mute operations for output channels.
  - PT: Operações rápidas de silenciamento para canais de saída.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Reverb Channel Name (editable).
  - PT: Nome exibido do canal de reverberação (editável).
  - [ ] OK    Fix: 

- **`orientation`**
  - EN: Reverb orientation angle (-179 to +180 degrees).
  - PT: Ângulo de orientação da reverberação (-179 a +180 graus).
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Vertical orientation of reverb (-90 to +90 degrees).
  - PT: Orientação vertical da reverberação (-90 a +90 graus).
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Reverb virtual source {name} ({unit}).
  - PT: Fonte virtual de reverberação {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Reverb virtual source {name} ({unit}).
  - PT: Fonte virtual de reverberação {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Reverb virtual source {name} ({unit}).
  - PT: Fonte virtual de reverberação {name} ({unit}).
  - [ ] OK    Fix: 

- **`postEqBandToggle`**
  - EN: Toggle post-EQ Band {band} on/off. When off the band is bypassed.
  - PT: Ativar/desativar a banda pós-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqEnable`**
  - EN: Enable or disable post-processing EQ.
  - PT: Ativar ou desativar o EQ de pós-processamento.
  - [ ] OK    Fix: 

- **`postEqFlatten`**
  - EN: Long press to reset all post-EQ bands to their default values.
  - PT: Pressão longa para redefinir todas as bandas pós-EQ.
  - [ ] OK    Fix: 

- **`postEqFreq`**
  - EN: Post-EQ Band {band} frequency (20 Hz - 20 kHz).
  - PT: Frequência da banda {band} do post-EQ (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`postEqGain`**
  - EN: Post-EQ Band {band} gain (-24 to +24 dB).
  - PT: Ganho da banda {band} do post-EQ (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`postEqQ`**
  - EN: Post-EQ Band {band} Q factor (0.1 - 20.0).
  - PT: Fator Q da banda {band} do post-EQ (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`postEqResetBand`**
  - EN: Long press to reset post-EQ Band {band} to its default values.
  - PT: Pressão longa para redefinir a banda pós-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqShape`**
  - EN: Post-EQ Band {band} filter shape.
  - PT: Forma do filtro da banda {band} do post-EQ.
  - [ ] OK    Fix: 

- **`postExpAttack`**
  - EN: Post-expander attack time (0.1 - 50 ms).
  - PT: Tempo de ataque do pós-expansor (0.1 - 50 ms).
  - [ ] OK    Fix: 

- **`postExpBypass`**
  - EN: Bypass or enable the post-expander on reverb returns.
  - PT: Contornar ou ativar o pós-expansor nos retornos de reverberação.
  - [ ] OK    Fix: 

- **`postExpRatio`**
  - EN: Post-expander ratio (1:1 to 1:8).
  - PT: Rácio do pós-expansor (1:1 a 1:8).
  - [ ] OK    Fix: 

- **`postExpRelease`**
  - EN: Post-expander release time (50 - 2000 ms).
  - PT: Tempo de libertação do pós-expansor (50 - 2000 ms).
  - [ ] OK    Fix: 

- **`postExpThreshold`**
  - EN: Post-expander threshold (-80 to -10 dB).
  - PT: Limiar do pós-expansor (-80 a -10 dB).
  - [ ] OK    Fix: 

- **`preCompAttack`**
  - EN: Pre-compressor attack time (0.1 - 100 ms).
  - PT: Tempo de ataque do pré-compressor (0.1 - 100 ms).
  - [ ] OK    Fix: 

- **`preCompBypass`**
  - EN: Bypass or enable the pre-compressor on reverb feeds.
  - PT: Contornar ou ativar o pré-compressor nos envios de reverberação.
  - [ ] OK    Fix: 

- **`preCompRatio`**
  - EN: Pre-compressor ratio (1:1 to 20:1).
  - PT: Rácio do pré-compressor (1:1 a 20:1).
  - [ ] OK    Fix: 

- **`preCompRelease`**
  - EN: Pre-compressor release time (10 - 1000 ms).
  - PT: Tempo de libertação do pré-compressor (10 - 1000 ms).
  - [ ] OK    Fix: 

- **`preCompThreshold`**
  - EN: Pre-compressor threshold (-60 to 0 dB).
  - PT: Limiar do pré-compressor (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Reverb Configuration from backup file.
  - PT: Recarregar a configuração de reverberação a partir do ficheiro de backup.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Reverb Configuration from file.
  - PT: Recarregar a configuração de reverberação a partir de ficheiro.
  - [ ] OK    Fix: 

- **`returnOffset1`**
  - EN: Reverb return offset {name} ({unit}).
  - PT: Deslocamento de retorno de reverberação {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset2`**
  - EN: Reverb return offset {name} ({unit}).
  - PT: Deslocamento de retorno de reverberação {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset3`**
  - EN: Reverb return offset {name} ({unit}).
  - PT: Deslocamento de retorno de reverberação {name} ({unit}).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Reverb Configuration to file (with backup).
  - PT: Guardar a configuração de reverberação em ficheiro (com backup).
  - [ ] OK    Fix: 

## `reverbs.messages`

- **`backupLoaded`**
  - EN: Reverb configuration loaded from backup.
  - PT: Configuração de reverb carregada do backup.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Reverb configuration exported.
  - PT: Configuração de reverb exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Reverb configuration imported.
  - PT: Configuração de reverb importada.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Reverb configuration loaded.
  - PT: Configuração de reverb carregada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Reverb configuration saved.
  - PT: Configuração de reverb guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - PT: Erro: {error}
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - PT: Por favor, selecione primeiro uma pasta de projeto em System Config.
  - [ ] OK    Fix: 

## `sampler`

- **`exportFailed`**
  - EN: The sampler config could not be written to {path}.
  - PT: Não foi possível escrever a configuração do sampler em {path}.
  - [ ] OK    Fix: 

- **`guide`**
  - EN: Select a cell on the grid to edit its properties.\nDouble-click to load a sample.\nUse Ctrl+Click to assign cells to the active set.
  - PT: Selecione uma célula na grelha para editar as suas propriedades.\nClique duas vezes para carregar uma amostra.\nUse Ctrl+Clique para atribuir células ao set ativo.
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project's samples folder.
  - PT: Não foi possível copiar {file} para a pasta samples do projeto.
  - [ ] OK    Fix: 

- **`placeholder`**
  - EN: Sampler — coming soon
  - PT: Sampler — em breve
  - [ ] OK    Fix: 

- **`qlabSetCueCreated`**
  - EN: QLab cue created: Input {channel} set "{name}"
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `sampler.grid`

- **`help`**
  - EN: Click = select\nShift = multi\nCtrl = set toggle\nDblClick = load
  - PT: Clique=selecionar | Shift=multi | Ctrl=alternar set | DblClique=carregar
  - [ ] OK    Fix: 

## `sampler.messages`

- **`previewNotHeard`**
  - EN: Nothing would be heard: start processing or the binaural renderer first.
  - PT: Não se ouviria nada: inicie primeiro o processamento ou o renderizador binaural.
  - [ ] OK    Fix: 

## `sampler.tooltips`

- **`addSet`**
  - EN: Create a new set. If cells are selected they will be assigned to it.
  - PT: Criar um novo set. Se houver células selecionadas, ser-lhe-ão atribuídas.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Cell attenuation in dB (0 = no attenuation, -60 = silent)
  - PT: Atenuação da célula em dB (0 = sem atenuação, -60 = silêncio)
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Remove the sample from the selected cell (long press)
  - PT: Remover a amostra da célula selecionada (pressão longa)
  - [ ] OK    Fix: 

- **`copy`**
  - EN: Copy selected cell or active set to clipboard
  - PT: Copiar a célula selecionada ou o set ativo para a área de transferência
  - [ ] OK    Fix: 

- **`deleteSet`**
  - EN: Delete the active set (long press)
  - PT: Eliminar o set ativo (pressão longa)
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export sampler configuration to file
  - PT: Exportar a configuração do sampler para ficheiro
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import sampler configuration from file
  - PT: Importar a configuração do sampler a partir de ficheiro
  - [ ] OK    Fix: 

- **`inOut`**
  - EN: Set the In/Out time range in milliseconds. Drag between thumbs to shift both.
  - PT: Definir o intervalo de tempo Entrada/Saída em milissegundos. Arrastar entre os manípulos para mover ambos.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load a sample file into the selected cell
  - PT: Carregar um ficheiro de amostra na célula selecionada
  - [ ] OK    Fix: 

- **`offset`**
  - EN: Offset position in meters (X, Y, Z) relative to the set position
  - PT: Deslocamento de posição em metros (X, Y, Z) relativo à posição do set
  - [ ] OK    Fix: 

- **`paste`**
  - EN: Paste clipboard data to selected cell or active set
  - PT: Colar os dados da área de transferência na célula selecionada ou no set ativo
  - [ ] OK    Fix: 

- **`playMode`**
  - EN: Toggle between Sequential and Round-Robin playback
  - PT: Alternar entre reprodução Sequencial e Round-Robin
  - [ ] OK    Fix: 

- **`pressCurve`**
  - EN: Pressure response curve (0 = concave, 0.5 = linear, 1 = convex)
  - PT: Curva de resposta à pressão (0 = côncava, 0,5 = linear, 1 = convexa)
  - [ ] OK    Fix: 

- **`pressDir`**
  - EN: Toggle pressure direction: + = more pressure increases, - = decreases
  - PT: Alternar a direção da pressão: + = mais pressão aumenta, - = diminui
  - [ ] OK    Fix: 

- **`pressHF`**
  - EN: Map finger pressure to high-frequency shelf attenuation
  - PT: Mapear a pressão do dedo na atenuação do shelving agudo
  - [ ] OK    Fix: 

- **`pressHeight`**
  - EN: Map finger pressure to vertical position (Z)
  - PT: Mapear a pressão do dedo na posição vertical (Z)
  - [ ] OK    Fix: 

- **`pressLevel`**
  - EN: Map finger pressure to output level
  - PT: Mapear a pressão do dedo no nível de saída
  - [ ] OK    Fix: 

- **`pressXY`**
  - EN: Map finger pressure to XY position movement
  - PT: Mapear a pressão do dedo no deslocamento de posição XY
  - [ ] OK    Fix: 

- **`pressXYScale`**
  - EN: Sensitivity: how far the source moves per pressure step
  - PT: Sensibilidade: a que distância a fonte se desloca por cada passo de pressão
  - [ ] OK    Fix: 

- **`preview`**
  - EN: Preview the loaded sample
  - PT: Pré-escutar a amostra carregada
  - [ ] OK    Fix: 

- **`renameSet`**
  - EN: Rename the active set
  - PT: Renomear o set ativo
  - [ ] OK    Fix: 

- **`setLevel`**
  - EN: Set output level in dB (0 = unity, -60 = silent)
  - PT: Definir o nível de saída em dB (0 = unidade, -60 = silêncio)
  - [ ] OK    Fix: 

- **`setPos`**
  - EN: Set base position in meters (X, Y, Z)
  - PT: Definir a posição base em metros (X, Y, Z)
  - [ ] OK    Fix: 

## `setAllInputs`

- **`warning`**
  - EN: Changes will apply to ALL inputs
  - PT: As alterações serão aplicadas a TODAS as entradas
  - [ ] OK    Fix: 

## `snapshot`

- **`godotNothingInScope`**
  - EN: Go.dot export: no parameters in scope
  - PT: Exportação Go.dot: nenhum parâmetro no scope
  - [ ] OK    Fix: 

- **`godotWriting`**
  - EN: Writing {count} parameters to Go.dot as one cue...
  - PT: A escrever {count} parâmetros no Go.dot como um único cue...
  - [ ] OK    Fix: 

- **`qlabExportDone`**
  - EN: QLab export complete: {count} cues created
  - PT: Exportação QLab concluída: {count} cues criados
  - [ ] OK    Fix: 

- **`qlabExportFailed`**
  - EN: QLab export failed for {targets}: no reply. The cues may be there without their group.
  - PT: A exportação QLab falhou para {targets}: sem resposta. As cues podem estar lá sem o seu grupo.
  - [ ] OK    Fix: 

- **`qlabExportStarted`**
  - EN: Writing {count} cues to QLab...
  - PT: Escrevendo {count} cues no QLab...
  - [ ] OK    Fix: 

- **`qlabMemoText`**
  - EN: Run either of the following cues to recall or update this snapshot
  - PT: Execute qualquer um dos seguintes cues para recarregar ou atualizar este snapshot
  - [ ] OK    Fix: 

- **`qlabNoTarget`**
  - EN: No QLab target configured
  - PT: Nenhum destino QLab configurado
  - [ ] OK    Fix: 

## `snapshotScope`

- **`clearSelectionTooltip`**
  - EN: Clear the snapshot selection: this grid, as it is now, becomes the scope of the next snapshot you store.
  - PT: Desmarcar o snapshot: esta grelha, tal como está, passa a ser o filtro do próximo snapshot a guardar.
  - [ ] OK    Fix: 

- **`noEffectChannels`**
  - EN: This session has no effect channels.
  - PT: Esta sessão não tem canais de efeitos.
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueBothTooltip`**
  - EN: Also create a QLab cue and a Go.dot cue to load this snapshot via OSC
  - PT: Também criar um cue QLab e um cue Go.dot para carregar este snapshot via OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueGoDotTooltip`**
  - EN: Also create a Go.dot cue to load this snapshot via OSC
  - PT: Também criar um cue Go.dot para carregar este snapshot via OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueTooltip`**
  - EN: Also create a QLab cue to load this snapshot via OSC
  - PT: Também criar um cue QLab para carregar este snapshot via OSC
  - [ ] OK    Fix: 

- **`writeToBothTooltip`**
  - EN: Save the snapshot, then write its scope to QLab and, as one cue, to Go.dot
  - PT: Guardar o snapshot e depois escrever o seu scope no QLab e, como um único cue, no Go.dot
  - [ ] OK    Fix: 

- **`writeToGoDotTooltip`**
  - EN: Save the snapshot, then write its scope to Go.dot as one cue
  - PT: Guardar o snapshot e depois escrever o seu scope no Go.dot como um único cue
  - [ ] OK    Fix: 

- **`writeToQLabTooltip`**
  - EN: Export scope to QLab instead of saving to file
  - PT: Exportar scope para QLab em vez de guardar em ficheiro
  - [ ] OK    Fix: 

## `snapshotScope.buttons`

- **`updateSnapshotScopeTooltip`**
  - EN: Write the edited scope into the selected snapshot without re-saving its values. For 'When Saving' snapshots, stored values outside the new scope are removed (backup created first).
  - PT: Escreve o âmbito editado no snapshot selecionado sem voltar a guardar os seus valores. Para snapshots 'When Saving', os valores guardados fora do novo âmbito são removidos (é criada uma cópia de segurança primeiro).
  - [ ] OK    Fix: 

## `snapshotScope.midi`

- **`conflict`**
  - EN: Used by '{name}' (ch {ch}, note {note}) — pick another note to save.
  - PT: Em uso por '{name}' (can. {ch}, nota {note}) — escolha outra nota para guardar.
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: A note-on above velocity 64 on this channel and note recalls this snapshot. Note-offs and softer notes are ignored. Choose the MIDI input in Audio Interface ▸ Device Settings.
  - PT: Uma mensagem note-on com velocidade superior a 64 neste canal e nesta nota recupera este snapshot. As mensagens note-off e as notas mais suaves são ignoradas. Escolha a entrada MIDI em Audio Interface ▸ Device Settings.
  - [ ] OK    Fix: 

## `snapshotScope.templates`

- **`deleteTooltip`**
  - EN: Delete the selected template
  - PT: Eliminar o modelo selecionado
  - [ ] OK    Fix: 

- **`errorTitle`**
  - EN: Scope Template Error
  - PT: Erro do Modelo de Âmbito
  - [ ] OK    Fix: 

- **`overwriteWarning`**
  - EN: A template with this name already exists — it will be overwritten.
  - PT: Já existe um modelo com este nome — será substituído.
  - [ ] OK    Fix: 

- **`reloadTooltip`**
  - EN: Replace the grid with the selected template (apply mode is not changed)
  - PT: Substituir a grelha pelo modelo selecionado (o modo de aplicação não é alterado)
  - [ ] OK    Fix: 

- **`storeMessage`**
  - EN: Enter a name for this scope template:
  - PT: Introduza um nome para este modelo de âmbito:
  - [ ] OK    Fix: 

- **`storeTitle`**
  - EN: Store Scope Template
  - PT: Guardar Modelo de Âmbito
  - [ ] OK    Fix: 

- **`storeTooltip`**
  - EN: Save the current grid as a new template
  - PT: Guardar a grelha atual como um novo modelo
  - [ ] OK    Fix: 

- **`updateTooltip`**
  - EN: Overwrite the selected template with the current grid
  - PT: Substituir o modelo selecionado pela grelha atual
  - [ ] OK    Fix: 

## `systemConfig.binauralSofa`

- **`noProject`**
  - EN: Open a project first to import SOFA files
  - PT: Abra primeiro um projeto para importar ficheiros SOFA
  - [ ] OK    Fix: 

## `systemConfig.channelList`

- **`deleteConfirm`**
  - EN: Remove
  - PT: Remover
  - [ ] OK    Fix: 

- **`deleteMessage`**
  - EN: Remove input channel {number}? Its settings are discarded. On a fresh session the remaining channels renumber to follow the display order; once the session is in use its number is retired as a gap and the others keep theirs, so the patch, snapshots, QLab cues and DAW plug-in mappings stay valid.
  - PT: Remover o canal de entrada {number}? As suas definições são descartadas. Numa sessão nova, os restantes canais são renumerados segundo a ordem de apresentação; assim que a sessão está em uso, o seu número fica retirado como lacuna e os restantes mantêm os seus, pelo que o patch, os snapshots, os cues do QLab e os mapeamentos DAW continuam válidos.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Input Channel
  - PT: Remover canal de entrada
  - [ ] OK    Fix: 

- **`dragHint`**
  - EN: Drag a channel to change the order.
  - PT: Arraste um canal para mudar a ordem.
  - [ ] OK    Fix: 

- **`dragHintFresh`**
  - EN: Fresh session: this order becomes the channel numbering, and the patch is laid out to match it. Arrange stereo and mono channels now, before anything is saved or patched.
  - PT: Sessão nova: esta ordem torna-se a numeração dos canais e o patch é disposto em conformidade. Arrume agora os canais estéreo e mono, antes de guardar ou fazer patch de qualquer coisa.
  - [ ] OK    Fix: 

- **`dragHintInUse`**
  - EN: Session in use: numbers are permanent. Reordering changes only what you see — each channel keeps its hardware inputs, and snapshots, cues and remotes keep pointing at the same channel. The patch matrix will no longer read as a straight diagonal.
  - PT: Sessão em uso: os números são permanentes. Reordenar só muda o que se vê — cada canal mantém as suas entradas de hardware, e os snapshots, cues e remotos continuam a apontar para o mesmo canal. A matriz de patch deixará de se ler como uma diagonal.
  - [ ] OK    Fix: 

- **`fromFile`**
  - EN: From file...
  - PT: De ficheiro...
  - [ ] OK    Fix: 

- **`fromFileHelp`**
  - EN: Adopt the channel numbers or order from a saved system or input config, without loading anything else.
  - PT: Adotar os números ou a ordem dos canais de uma config de sistema ou de entradas guardada, sem carregar mais nada.
  - [ ] OK    Fix: 

- **`fromFileTitle`**
  - EN: Take the channel list from a saved config
  - PT: Obter a lista de canais de uma config guardada
  - [ ] OK    Fix: 

- **`mono`**
  - EN: Mono
  - PT: Mono
  - [ ] OK    Fix: 

- **`status`**
  - EN: {mono} mono + {stereo} stereo
  - PT: {mono} mono + {stereo} estéreo
  - [ ] OK    Fix: 

- **`stereo`**
  - EN: Stereo
  - PT: Estéreo
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Input Channels
  - PT: Organizar canais de entrada
  - [ ] OK    Fix: 

## `systemConfig.dialogs`

- **`channelIdentity.alreadyMatches`**
  - EN: The channel list already matches {file}.
  - PT: A lista de canais já coincide com {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.cancelled`**
  - EN: Load cancelled: channel list not reconciled.
  - PT: Carregamento cancelado: lista de canais não reconciliada.
  - [ ] OK    Fix: 

- **`channelIdentity.conflictOnly`**
  - EN: The lists conflict, so nothing can be adopted safely. Loading this file would do the following:
  - PT: As listas estão em conflito, nada pode ser adotado com segurança. Carregar este ficheiro faria o seguinte:
  - [ ] OK    Fix: 

- **`channelIdentity.fixFailed`**
  - EN: Could not reconcile the channel list: {error}
  - PT: Não foi possível reconciliar a lista de canais: {error}
  - [ ] OK    Fix: 

- **`channelIdentity.fixed`**
  - EN: Channel list now matches {file}.
  - PT: A lista de canais coincide agora com {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.intro`**
  - EN: {file} describes a different channel list than this session.
  - PT: {file} descreve uma lista de canais diferente desta sessão.
  - [ ] OK    Fix: 

- **`channelIdentity.lineAdded`**
  - EN:   #{number} ({type}) is created with default settings
  - PT:   #{number} ({type}) é criado com definições predefinidas
  - [ ] OK    Fix: 

- **`channelIdentity.lineAddedFromFile`**
  - EN:   #{number} ({type}) comes back with the settings of the file
  - PT:   #{number} ({type}) volta com as definições do ficheiro
  - [ ] OK    Fix: 

- **`channelIdentity.lineMore`**
  - EN:   ... and {n} more
  - PT:   ... e mais {n}
  - [ ] OK    Fix: 

- **`channelIdentity.linePatch`**
  - EN:   {channel}: saved on hardware input(s) {file}, now on {live}
  - PT:   {channel}: guardado na entrada {file}, agora em {live}
  - [ ] OK    Fix: 

- **`channelIdentity.lineRemoved`**
  - EN:   {channel} is removed with its settings
  - PT:   {channel} é removido com as suas definições
  - [ ] OK    Fix: 

- **`channelIdentity.lineRetyped`**
  - EN:   {channel} becomes {newType} and keeps its current settings
  - PT:   {channel} passa a {newType} e mantém as definições atuais
  - [ ] OK    Fix: 

- **`channelIdentity.lineRowsCross`**
  - EN:   hardware inputs stay with their row position, so every moved channel gets another channel's inputs
  - PT:   as entradas de hardware ficam na sua posição de linha, por isso cada canal movido recebe as entradas de outro
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnyway`**
  - EN: Load anyway applies the file's list by channel NUMBER:
  - PT: Carregar mesmo assim aplica a lista do ficheiro por NÚMERO de canal:
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnywayButton`**
  - EN: Load anyway
  - PT: Carregar mesmo assim
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentity`**
  - EN: {file} was saved by an older version and carries only a channel count ({count}); this session has {liveCount}. The current channel list is kept and the file's hardware patch is applied by row position; {delta}.
  - PT: {file} foi guardado por uma versão anterior e contém apenas um número de canais ({count}); esta sessão tem {liveCount}. A lista atual é mantida e o patch do ficheiro aplicado por posição de linha; {delta}.
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityAppend`**
  - EN: {n} mono channel(s) are appended
  - PT: são acrescentados {n} canais mono
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityKeep`**
  - EN: no channel is added or removed
  - PT: nenhum canal é acrescentado ou removido
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityRemove`**
  - EN: the {n} highest-numbered channel(s) are removed: {channels}
  - PT: os {n} canais de número mais alto são removidos: {channels}
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityShort`**
  - EN: {file} carries no channel list to adopt (saved by an older version).
  - PT: {file} não contém uma lista de canais para adotar (versão anterior).
  - [ ] OK    Fix: 

- **`channelIdentity.notAConfig`**
  - EN: {file} is not a system or input config file.
  - PT: {file} não é um ficheiro de config de sistema ou de entradas.
  - [ ] OK    Fix: 

- **`channelIdentity.notUndoable`**
  - EN: None of this can be undone, and it clears the undo history of every tab.
  - PT: Nada disto pode ser anulado, e o histórico de anular de todos os separadores é apagado.
  - [ ] OK    Fix: 

- **`channelIdentity.pairAdvice`**
  - EN: This happens when one of the two was stored on its own. Load anyway, check the channels, then store the complete config to bring the two back in step. Do not store before the show is loaded: that would replace it.
  - PT: Isto acontece quando um dos dois foi guardado isoladamente. Escolha «Carregar mesmo assim», verifique os canais e depois guarde a configuração completa para os pôr de novo em sintonia. Não guarde antes de o espetáculo estar carregado: isso substituía-o.
  - [ ] OK    Fix: 

- **`channelIdentity.pairLine`**
  - EN:   {channel} becomes #{newNumber}
  - PT:   {channel} passa a #{newNumber}
  - [ ] OK    Fix: 

- **`channelIdentity.pairMismatch`**
  - EN: system.xml and inputs.xml in this project disagree about the channel list. system.xml decides the numbers, types and hardware patch; inputs.xml then decides settings, types and order:
  - PT: system.xml e inputs.xml deste projeto discordam sobre a lista de canais. system.xml decide números, tipos e patch; inputs.xml decide depois definições, tipos e ordem:
  - [ ] OK    Fix: 

- **`channelIdentity.patchOnly`**
  - EN: Same channel list, but it was saved under a different patching:
  - PT: Mesma lista de canais, mas guardada com outro patch:
  - [ ] OK    Fix: 

- **`channelIdentity.proceed`**
  - EN: Proceed
  - PT: Continuar
  - [ ] OK    Fix: 

- **`channelIdentity.rearrangeFirst`**
  - EN: Rearrange first
  - PT: Reordenar primeiro
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOffer`**
  - EN: The arrangement matches position by position — the same mono and stereo channels in the same places — but the channel numbers differ.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs, and is renumbered to the file's number for that position:
  - PT: A disposição coincide posição a posição — os mesmos canais mono e estéreo nos mesmos lugares — mas os números diferem.\n\nAdotar os números do ficheiro: cada canal mantém o lugar, as definições e as entradas de hardware, e recebe o número do ficheiro para essa posição:
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOfferHw`**
  - EN: Matched by hardware input, these channels appear to be the same ones under different numbers.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs; only its number changes, so snapshots, cues and OSC that use the file's numbers reach the right channels:
  - PT: Pelas entradas de hardware, estes canais parecem ser os mesmos com outros números.\n\nAdotar os números do ficheiro: cada canal mantém o lugar, as definições e as entradas de hardware; só o número muda, para que snapshots, cues e OSC que usam os números do ficheiro cheguem aos canais certos:
  - [ ] OK    Fix: 

- **`channelIdentity.reorderOffer`**
  - EN: The same channels are in a different order.\n\nRearrange first: the channels are moved to the file's order and keep their numbers, settings and hardware inputs.
  - PT: Os mesmos canais numa ordem diferente.\n\nReordenar primeiro: os canais são colocados na ordem do ficheiro e mantêm números, definições e entradas de hardware.
  - [ ] OK    Fix: 

- **`channelIdentity.stillDiffers`**
  - EN: The channel list still differs from {file} after reconciling; load cancelled.
  - PT: A lista de canais ainda difere de {file} após a reconciliação; carregamento cancelado.
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbers`**
  - EN: Take the file's numbers
  - PT: Adotar os números do ficheiro
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbersHw`**
  - EN: Take the file's numbers (by hardware input)
  - PT: Adotar os números do ficheiro (por entrada de hardware)
  - [ ] OK    Fix: 

- **`channelIdentity.title`**
  - EN: Channel list differs from the file
  - PT: A lista de canais difere do ficheiro
  - [ ] OK    Fix: 

- **`copyShowFiles.copy`**
  - EN: Copy them
  - PT: Copiá-los
  - [ ] OK    Fix: 

- **`copyShowFiles.leave`**
  - EN: Leave them
  - PT: Deixá-los
  - [ ] OK    Fix: 

- **`copyShowFiles.message`**
  - EN: The show uses files that are kept in its project folder: impulse responses, samples, SOFA files and snapshots. The new folder has none of them.\n\n{count} files, {size}, in:\n{from}\n\nLeft behind, the convolution reverb goes silent as soon as the folder is changed, and samples and snapshots are not found.
  - PT: O espetáculo usa ficheiros guardados na sua pasta do projeto: respostas a impulso, amostras, ficheiros SOFA e snapshots. A nova pasta não tem nenhum deles.\n\n{count} ficheiros, {size}, em:\n{from}\n\nSem eles, a reverberação por convolução fica muda logo que a pasta muda, e as amostras e os snapshots não são encontrados.
  - [ ] OK    Fix: 

- **`copyShowFiles.title`**
  - EN: Copy the show's files too?
  - PT: Copiar também os ficheiros do espetáculo?
  - [ ] OK    Fix: 

- **`exportSystemConfig`**
  - EN: Export System Configuration
  - PT: Exportar Configuração do Sistema
  - [ ] OK    Fix: 

- **`importSystemConfig`**
  - EN: Import System Configuration
  - PT: Importar Configuração do Sistema
  - [ ] OK    Fix: 

- **`reduce`**
  - EN: Reduce
  - PT: Reduzir
  - [ ] OK    Fix: 

- **`reduceEffectChannels.message`**
  - EN: Reducing from {current} to {new} effects channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - PT: Reduzir de {current} para {new} canais de efeitos removerá as definições dos canais {channels}.\n\nIsto não pode ser anulado.
  - [ ] OK    Fix: 

- **`reduceEffectChannels.title`**
  - EN: Reduce Effects Channels?
  - PT: Reduzir Effects Channels?
  - [ ] OK    Fix: 

- **`reduceInputChannels.messageList`**
  - EN: The last channel(s) of that type in the display order will be removed, with their settings:\n\n{rows}\n\nOnce the session is in use their numbers are retired and the remaining channels keep theirs, so the patch, snapshots and cues stay valid.\n\nThis cannot be undone, and it clears the undo history of every tab.
  - PT: Os últimos canais desse tipo na ordem de exibição serão removidos, com as suas definições:\n\n{rows}\n\nQuando a sessão está em uso, os seus números são retirados e os restantes canais mantêm os seus, para que o patch, os snapshots e os cues continuem válidos.\n\nIsto não pode ser anulado e apaga o histórico de anular de todos os separadores.
  - [ ] OK    Fix: 

- **`reduceInputChannels.row`**
  - EN:   {channel}
  - PT:   {channel}
  - [ ] OK    Fix: 

- **`reduceInputChannels.title`**
  - EN: Reduce Input Channels?
  - PT: Reduzir Input Channels?
  - [ ] OK    Fix: 

- **`reduceOutputChannels.message`**
  - EN: Reducing from {current} to {new} output channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - PT: Reduzir de {current} para {new} canais de saída irá remover as configurações dos canais {channels}.\n\nEsta ação não pode ser desfeita.
  - [ ] OK    Fix: 

- **`reduceOutputChannels.title`**
  - EN: Reduce Output Channels?
  - PT: Reduzir Output Channels?
  - [ ] OK    Fix: 

- **`reduceReverbChannels.message`**
  - EN: Reducing from {current} to {new} reverb channels will remove settings for channels {start} to {end}.\n\nThis cannot be undone.
  - PT: Reduzir de {current} para {new} canais de reverb irá remover as configurações dos canais {start} a {end}.\n\nEsta ação não pode ser desfeita.
  - [ ] OK    Fix: 

- **`reduceReverbChannels.title`**
  - EN: Reduce Reverb Channels?
  - PT: Reduzir Reverb Channels?
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - PT: Selecionar Pasta do Projeto
  - [ ] OK    Fix: 

- **`storeOverUnopened.message`**
  - EN: This folder holds a show that has not been opened since the app was started:\n{folder}\n\nStoring now replaces it with what is on the screen. To work on that show, cancel and use Reload Complete Configuration first.\n\nThe files that are replaced are kept in the folder's backups.
  - PT: Esta pasta contém um espetáculo que não foi aberto desde que a aplicação arrancou:\n{folder}\n\nGuardar agora substitui-o pelo que está no ecrã. Para trabalhar nesse espetáculo, cancele e use primeiro Reload Complete Configuration.\n\nOs ficheiros substituídos ficam nas cópias de segurança da pasta.
  - [ ] OK    Fix: 

- **`storeOverUnopened.replace`**
  - EN: Replace it
  - PT: Substituí-lo
  - [ ] OK    Fix: 

- **`storeOverUnopened.title`**
  - EN: Replace the show in this folder?
  - PT: Substituir o espetáculo desta pasta?
  - [ ] OK    Fix: 

## `systemConfig.effectList`

- **`deleteMessage`**
  - EN: Remove effects channel {number} ({name})? Its chain, its settings and the sends into it and from it are discarded. The other channels keep theirs, and once the session is in use also their numbers.
  - PT: Remover o canal de efeitos {number} ({name})? A sua cadeia, as suas definições e os envios que entram e saem dele são descartados. Os outros canais mantêm os seus e, quando a sessão já está em uso, também os seus números.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Effects Channel
  - PT: Remover Canal de Efeitos
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag effects channels to change their order; select several to move them together. Fresh session: the numbers follow this order. Sends and mutes always stay with their channel.
  - PT: Arraste os canais de efeitos para alterar a sua ordem; selecione vários para os mover em conjunto. Sessão nova: os números seguem esta ordem. Os envios e os mutes ficam sempre com o seu canal.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag effects channels to change their order; select several to move them together. Session in use: numbers are permanent, and a new channel gets the next free one wherever you put it. Each channel keeps its chain, its mutes and the sends into it and from it, and snapshots, cues and remotes keep pointing at it.
  - PT: Arraste os canais de efeitos para alterar a sua ordem; selecione vários para os mover em conjunto. Sessão em uso: os números são permanentes, e um novo canal recebe o próximo livre onde quer que o coloque. Cada canal mantém a sua cadeia, os seus mutes e os envios que entram e saem dele, e os snapshots, cues e controlos remotos continuam a apontar para ele.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} effects channels
  - PT: {count} canais de efeitos
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Effects Channels
  - PT: Organizar Canais de Efeitos
  - [ ] OK    Fix: 

## `systemConfig.help`

- **`algorithm`**
  - EN: Select the rendering algorithm from the menu.
  - PT: Selecione o algoritmo de renderização no menu.
  - [ ] OK    Fix: 

- **`audioPatch`**
  - EN: Opens the Audio Interface and Patching Window.
  - PT: Abre a janela de Interface de Áudio e Patch.
  - [ ] OK    Fix: 

- **`binauralAdvanced`**
  - EN: Open the listener geometry panel: lateral offset, ear height, head radius, listener angle, and manual head orientation (used when no tracker is active).
  - PT: Abrir o painel de geometria do ouvinte: deslocamento lateral, altura das orelhas, raio da cabeça, ângulo do ouvinte e orientação manual da cabeça (usada quando não há rastreador ativo).
  - [ ] OK    Fix: 

- **`binauralAdvancedClose`**
  - EN: Close the listener geometry panel.
  - PT: Fechar o painel de geometria do ouvinte.
  - [ ] OK    Fix: 

- **`binauralAngle`**
  - EN: Where the listener SITS on a circle around the stage origin (degrees, 0 = the audience side, straight in front of the stage). They always face the origin, so this does not turn the head — it walks the listener around the room, changing the distance to every source. To turn the head, use Head Yaw (or Orientation Y/P/R in the Listener Geometry panel). Yaw is measured from this seat, so changing Orbit also re-aims a head tracker’s zero.
  - PT: Rotação horizontal da perspetiva do ouvinte binaural (graus, 0 = virado para o palco).
  - [ ] OK    Fix: 

- **`binauralAtten`**
  - EN: Overall level offset for binaural output (dB).
  - PT: Deslocamento de nível global para a saída binaural (dB).
  - [ ] OK    Fix: 

- **`binauralAttitude`**
  - EN: Live head attitude from the active tracker (yaw, pitch, roll in degrees). Shows 'no face tracked' while the webcam does not see you.
  - PT: Atitude da cabeça em tempo real a partir do rastreador ativo (guinada, inclinação, rolamento em graus). Mostra 'no face tracked' enquanto a webcam não o vê.
  - [ ] OK    Fix: 

- **`binauralDelay`**
  - EN: Additional delay for binaural output (milliseconds).
  - PT: Atraso adicional para a saída binaural (milissegundos).
  - [ ] OK    Fix: 

- **`binauralDistance`**
  - EN: Distance of binaural listener from stage origin (meters).
  - PT: Distância do ouvinte binaural à origem do palco (metros).
  - [ ] OK    Fix: 

- **`binauralEnable`**
  - EN: Enable or disable the binaural renderer processing.
  - PT: Ativar ou desativar o processamento do renderizador binaural.
  - [ ] OK    Fix: 

- **`binauralHeadRadius`**
  - EN: Head radius for the structural HRTF model (centimeters). Larger heads produce larger interaural time differences.
  - PT: Raio da cabeça para o modelo HRTF estrutural (centímetros). Cabeças maiores produzem maiores diferenças de tempo interaural.
  - [ ] OK    Fix: 

- **`binauralHeight`**
  - EN: Ear height of the binaural listener (meters). HRTF modes only.
  - PT: Altura das orelhas do ouvinte binaural (metros). Apenas nos modos HRTF.
  - [ ] OK    Fix: 

- **`binauralListenerX`**
  - EN: Sideways offset of the binaural listener from the seat Orbit and Distance place them at (meters, positive = to the listener’s right). HRTF modes only.
  - PT: Deslocamento lateral do ouvinte binaural em relação ao lugar onde Orbit e Distance o colocam (metros, positivo = para a direita do ouvinte). Apenas nos modos HRTF.
  - [ ] OK    Fix: 

- **`binauralMode`**
  - EN: Binaural rendering algorithm: ORTF (legacy) virtual microphone pair, Structural HRTF (parametric head model), or SOFA file (measured HRTFs).
  - PT: Algoritmo de renderização binaural: ORTF (legado), par de microfones virtual; HRTF estrutural (modelo paramétrico da cabeça); ou ficheiro SOFA (HRTF medidas).
  - [ ] OK    Fix: 

- **`binauralOrientation`**
  - EN: Manual head orientation offsets from facing the origin: yaw, pitch, roll (degrees). These turn the head on the spot — unlike Orbit, which moves the seat. Ignored while a head tracker is active.
  - PT: Desvios manuais da orientação da cabeça em relação a olhar para a origem: guinada, inclinação, rolamento (graus). Rodam a cabeça no lugar — ao contrário de Orbit, que move o lugar. Ignorados enquanto um rastreador de cabeça estiver ativo.
  - [ ] OK    Fix: 

- **`binauralOutput`**
  - EN: Select output channel pair for binaural monitoring. Off disables binaural output.
  - PT: Selecionar o par de canais de saída para a monitorização binaural. Off desativa a saída binaural.
  - [ ] OK    Fix: 

- **`binauralSetZero`**
  - EN: Look at the stage center, then click to calibrate the head tracker's zero orientation. Webcam tracking takes a moment to start after selecting it.
  - PT: Olhe para o centro do palco e clique para calibrar a orientação zero do rastreador de cabeça. O tracking por webcam demora um instante a arrancar depois de selecionado.
  - [ ] OK    Fix: 

- **`binauralSofa`**
  - EN: HRTF set for the SOFA render mode: the built-in SADIE II KU100 or a custom SOFA file stored in the project's sofa folder.
  - PT: Conjunto de HRTF para o modo de renderização SOFA: o SADIE II KU100 integrado ou um ficheiro SOFA personalizado guardado na pasta sofa do projeto.
  - [ ] OK    Fix: 

- **`binauralTracker`**
  - EN: Head orientation source: manual (yaw/pitch/roll controls) or a connected head tracker. Tracker attitude bypasses parameter damping for immediate response.
  - PT: Fonte da orientação da cabeça: manual (controlos de guinada/inclinação/rolamento) ou um rastreador de cabeça ligado. A atitude do rastreador ignora a suavização de parâmetros para uma resposta imediata.
  - [ ] OK    Fix: 

- **`binauralYaw`**
  - EN: Turns the listener’s head on the spot, without moving the seat (degrees, 0 = facing the stage origin, positive = turning right). Mirrors the live tracked yaw and is locked while a head tracker is active. HRTF modes only.
  - PT: Roda a cabeça do ouvinte no lugar, sem mover o assento (graus, 0 = virado para a origem do palco, positivo = a virar para a direita). Reflete a guinada rastreada em tempo real e fica bloqueado enquanto um rastreador de cabeça estiver ativo. Apenas nos modos HRTF.
  - [ ] OK    Fix: 

- **`clearSolo`**
  - EN: Clear all input solo states.
  - PT: Limpar todos os estados de solo das entradas.
  - [ ] OK    Fix: 

- **`colorScheme`**
  - EN: Select the color scheme: Default (dark gray), Black (pure black for OLED displays), or Light (daytime use).
  - PT: Selecione o esquema de cores: Padrão (cinza escuro), Preto (para ecrãs OLED) ou Claro (uso diurno).
  - [ ] OK    Fix: 

- **`copySystemInfo`**
  - EN: Copy detailed system information to the clipboard for support requests.
  - PT: Copiar informações detalhadas do sistema para a área de transferência para pedidos de suporte.
  - [ ] OK    Fix: 

- **`diagnosticsToggle`**
  - EN: Long-press to show or hide the diagnostic tools (export logs, open log folder, copy system info, report issue).
  - PT: Premir longamente para mostrar ou ocultar as ferramentas de diagnóstico (exportar registos, abrir pasta de registos, copiar info do sistema, reportar problema).
  - [ ] OK    Fix: 

- **`dialsAndButtons`**
  - EN: Select the hardware controller for dials and buttons: Stream Deck+.
  - PT: Selecionar o controlador físico para botões e mostradores: Stream Deck+.
  - [ ] OK    Fix: 

- **`domeElevation`**
  - EN: Dome elevation angle: 180 = hemisphere, 360 = full sphere.
  - PT: Ângulo de elevação da cúpula: 180 = hemisfério, 360 = esfera completa.
  - [ ] OK    Fix: 

- **`editChannels`**
  - EN: Arrange the input channels: drag to interleave mono and stereo channels in any order, or remove a specific channel. On a fresh session the numbers follow the display order; they become permanent once the session is in use — a project loaded, the Inputs or Map tab opened, the patch window opened, a snapshot stored, or external control connected. From then on a channel keeps its number wherever you drag it and a removed number is retired as a gap, so the patch, snapshots, QLab cues and DAW plug-in mappings never break. Locked when DSP is running.
  - PT: Organizar os canais de entrada: arraste para intercalar mono e estéreo em qualquer ordem, ou remova um canal específico. Numa sessão nova os números seguem a ordem de apresentação; tornam-se permanentes assim que a sessão está em uso — um projeto carregado, o separador Inputs ou Map aberto, a janela de patch aberta, um snapshot guardado ou um controlo externo ligado. A partir daí um canal mantém o seu número para onde quer que o arraste e um número removido fica retirado como lacuna — patch, snapshots, cues do QLab e mapeamentos do plug-in DAW nunca quebram. Bloqueado enquanto o DSP está em execução.
  - [ ] OK    Fix: 

- **`editEffects`**
  - EN: Arrange the effects channels: drag to change their order, add one anywhere in the list, or remove a specific one. Sends and mutes stay with each channel. Locked when DSP is running.
  - PT: Organize os canais de efeitos: arraste para alterar a sua ordem, adicione um em qualquer ponto da lista ou remova um específico. Os envios e os mutes ficam com cada canal. Bloqueado quando o DSP está em execução.
  - [ ] OK    Fix: 

- **`editOutputs`**
  - EN: Arrange the outputs: drag to change their order, add one anywhere in the list, or remove a specific one. Mutes and the hardware patch stay with each speaker. Locked when DSP is running.
  - PT: Organize as saídas: arraste para alterar a sua ordem, adicione uma em qualquer ponto da lista ou remova uma específica. Os mutes e o patch de hardware ficam com cada coluna. Bloqueado quando o DSP está em execução.
  - [ ] OK    Fix: 

- **`exportLogs`**
  - EN: Export diagnostic logs to a zip file for debugging or support.
  - PT: Exportar os registos de diagnóstico para um ficheiro zip para depuração ou suporte.
  - [ ] OK    Fix: 

- **`exportSystem`**
  - EN: Export System Configuration to file (with file explorer window).
  - PT: Exportar configuração do sistema para ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`gpuPipelineDepth`**
  - EN: GPU pipeline depth in audio blocks. Adds depth x buffer/sample-rate of constant latency (pre-subtracted from WFS delays) and absorbs GPU stalls of the same length: deeper = immune to desktop/UI hiccups, shallower = lower latency. Applies live. Default 4.
  - PT: Profundidade do pipeline GPU em blocos de áudio. Adiciona depth x buffer/taxa de amostragem de latência constante (pré-subtraída dos atrasos WFS) e absorve interrupções da GPU da mesma duração: mais profundo = imune a engasgos do ambiente de trabalho/IU, menos profundo = menor latência. Aplicado em tempo real. Predefinição 4.
  - [ ] OK    Fix: 

- **`haasEffect`**
  - EN: Hass Effect to apply to the system. Will take into account the Latency Compensations (System, Input and Output).
  - PT: Efeito Haas a aplicar ao sistema. Terá em conta as compensações de latência (Sistema, Entrada e Saída).
  - [ ] OK    Fix: 

- **`importSystem`**
  - EN: Import System Configuration from file (with file explorer window).
  - PT: Importar configuração do sistema do ficheiro (com explorador de ficheiros).
  - [ ] OK    Fix: 

- **`inputChannels`**
  - EN: Number of mono input channels. Raising the count appends channels after the last one; lowering it removes the highest-numbered mono channels. Locked when DSP is running.
  - PT: Número de canais de entrada mono. Aumentar acrescenta canais depois do último; reduzir remove os canais mono com os números mais altos. Bloqueado enquanto o DSP está em execução.
  - [ ] OK    Fix: 

- **`language`**
  - EN: Select the user interface language. Changes take full effect after restarting the application.
  - PT: Selecione o idioma da interface. As alterações terão efeito completo após reiniciar a aplicação.
  - [ ] OK    Fix: 

- **`levelMeter`**
  - EN: Opens the Level Meter Window.
  - PT: Abre a janela dos Medidores de Nível.
  - [ ] OK    Fix: 

- **`lightpadSetup`**
  - EN: Display the connected Roli Lightpads and allow for splitting them in 4 smaller pads.
  - PT: Exibir os Roli Lightpads conectados e permitir dividi-los em 4 pads menores.
  - [ ] OK    Fix: 

- **`masterLevel`**
  - EN: Master Level (affects all outputs).
  - PT: Master Level (afeta todas as saídas).
  - [ ] OK    Fix: 

- **`openLogFolder`**
  - EN: Open the application's log folder in the system file explorer.
  - PT: Abrir a pasta de registos da aplicação no explorador de ficheiros do sistema.
  - [ ] OK    Fix: 

- **`originCenter`**
  - EN: Set origin to center of stage volume. Typical for Spherical Dome setups.
  - PT: Definir origem no centro do volume do palco. Típico para configurações de Cúpula Esférica.
  - [ ] OK    Fix: 

- **`originCenterGround`**
  - EN: Set origin to center of stage at ground level. Typical for Surround or Cylindrical setups.
  - PT: Definir origem no centro do palco ao nível do chão. Típico para configurações Surround ou Cilíndricas.
  - [ ] OK    Fix: 

- **`originDepth`**
  - EN: Origin Y offset from stage center (0 = centered, negative = front/downstage).
  - PT: Deslocamento Y da origem do centro do palco (0 = centrado, negativo = frente).
  - [ ] OK    Fix: 

- **`originDismissInputs`**
  - EN: Long press to dismiss and keep current input positions.
  - PT: Pressão longa para ignorar e manter as posições atuais das entradas.
  - [ ] OK    Fix: 

- **`originDismissOutputs`**
  - EN: Long press to dismiss and keep current output positions.
  - PT: Pressão longa para ignorar e manter as posições atuais das saídas.
  - [ ] OK    Fix: 

- **`originDismissReverbs`**
  - EN: Long press to dismiss and keep current reverb positions.
  - PT: Pressão longa para ignorar e manter as posições atuais dos reverbs.
  - [ ] OK    Fix: 

- **`originFront`**
  - EN: Set origin to front center of stage. Typical for frontal stages.
  - PT: Definir origem na frente central do palco. Típico para palcos frontais.
  - [ ] OK    Fix: 

- **`originHeight`**
  - EN: Origin Z offset from floor (0 = floor level, positive = above floor).
  - PT: Deslocamento Z da origem do chão (0 = nível do chão, positivo = acima do chão).
  - [ ] OK    Fix: 

- **`originShiftInputs`**
  - EN: Long press to shift all input positions by the origin change.
  - PT: Pressão longa para deslocar todas as posições de entrada conforme a mudança de origem.
  - [ ] OK    Fix: 

- **`originShiftOutputs`**
  - EN: Long press to shift all output positions by the origin change.
  - PT: Pressão longa para deslocar todas as posições de saída conforme a mudança de origem.
  - [ ] OK    Fix: 

- **`originShiftReverbs`**
  - EN: Long press to shift all reverb positions by the origin change.
  - PT: Pressão longa para deslocar todas as posições de reverb conforme a mudança de origem.
  - [ ] OK    Fix: 

- **`originWidth`**
  - EN: Origin X offset from stage center (0 = centered, negative = left).
  - PT: Deslocamento X da origem do centro do palco (0 = centrado, negativo = esquerda).
  - [ ] OK    Fix: 

- **`outputChannels`**
  - EN: Number of Output Channels.
  - PT: Número de Output Channels.
  - [ ] OK    Fix: 

- **`positionControl`**
  - EN: Select the hardware controller for position control: Space Mouse, Joystick, or Game Pad. With a Space Mouse, holding Shift on a stereo input turns twist into the stereo axis and push/pull into the stereo width.
  - PT: Selecionar o controlador físico para o controlo de posição: Space Mouse, Joystick ou comando de jogos. Com um Space Mouse, manter Shift numa entrada estéreo transforma a torção no eixo estéreo e empurrar/puxar na largura estéreo.
  - [ ] OK    Fix: 

- **`processing`**
  - EN: Lock all I/O parameters and start the DSP. Long press to stop the DSP.
  - PT: Bloquear todos os parâmetros de E/S e iniciar o DSP. Prima longamente para parar o DSP.
  - [ ] OK    Fix: 

- **`quickLongPress`**
  - EN: Long press duration. Instead of confirmation windows this software uses long presses.
  - PT: Duração da pressão longa. Em vez de janelas de confirmação, este software usa pressões longas.
  - [ ] OK    Fix: 

- **`reloadComplete`**
  - EN: Reload Complete Configuration from files.
  - PT: Recarregar configuração completa dos ficheiros.
  - [ ] OK    Fix: 

- **`reloadCompleteBackup`**
  - EN: Reload Complete Configuration from backup files.
  - PT: Recarregar configuração completa dos ficheiros de backup.
  - [ ] OK    Fix: 

- **`reloadSystem`**
  - EN: Reload System Configuration from file.
  - PT: Recarregar configuração do sistema do ficheiro.
  - [ ] OK    Fix: 

- **`reloadSystemBackup`**
  - EN: Reload System Configuration from backup file.
  - PT: Recarregar configuração do sistema do ficheiro de backup.
  - [ ] OK    Fix: 

- **`remoteSetup`**
  - EN: Select the number of pads in the Remote's XY Pads tab.
  - PT: Selecionar o número de pads na aba XY Pads do Remote.
  - [ ] OK    Fix: 

- **`reportIssue`**
  - EN: Open the WFS-DIY GitHub issues page in your default browser.
  - PT: Abrir a página de issues do WFS-DIY no GitHub no navegador predefinido.
  - [ ] OK    Fix: 

- **`reverbChannels`**
  - EN: Number of Reverb Channels.
  - PT: Número de Reverb Channels.
  - [ ] OK    Fix: 

- **`sampler`**
  - EN: Enable or disable the Sampler feature for input channels.
  - PT: Ativar ou desativar a função Sampler para os canais de entrada. Selecionar o controlador: Lightpad ou Comando.
  - [ ] OK    Fix: 

- **`screenReader`**
  - EN: Enable or disable screen reader announcements. When enabled, parameter names and values are announced on hover, and help text is read after a few seconds.
  - PT: Ativar ou desativar anúncios do leitor de ecrã. Quando ativado, nomes e valores de parâmetros são anunciados ao passar o rato, e texto de ajuda é lido após alguns segundos.
  - [ ] OK    Fix: 

- **`screenRendering`**
  - EN: Accelerated draws the windows on the graphics card. Compatible draws them on the CPU, so a video call that shares a single window (such as Zoom) shows them live, and opens menus inside the window. Compatible uses more CPU: go back to Accelerated for shows. Always Accelerated at launch.
  - PT: Accelerated desenha as janelas com a placa gráfica. Compatible desenha-as com a CPU, para que uma videochamada que partilha uma só janela (como o Zoom) as mostre ao vivo, e abre os menus dentro da janela. Compatible usa mais CPU: volte a Accelerated para os espetáculos. Começa sempre em Accelerated.
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select the Location of the Current Project Folder where to store files.
  - PT: Selecione a localização da pasta do projeto atual para guardar ficheiros.
  - [ ] OK    Fix: 

- **`showLocation`**
  - EN: Location of the current show.
  - PT: Local do espetáculo atual.
  - [ ] OK    Fix: 

- **`showName`**
  - EN: Name of the current show.
  - PT: Nome do espetáculo atual.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - PT: Único: uma entrada de cada vez. Múltiplo: várias entradas simultaneamente.
  - [ ] OK    Fix: 

- **`speedOfSound`**
  - EN: Speed of Sound (related to the temperature).
  - PT: Speed of Sound (relacionada com a temperatura).
  - [ ] OK    Fix: 

- **`stageDepth`**
  - EN: Depth of the stage in meters (Box shape only).
  - PT: Profundidade do palco em metros (apenas forma Caixa).
  - [ ] OK    Fix: 

- **`stageDiameter`**
  - EN: Diameter of the stage in meters (Cylinder and Dome shapes).
  - PT: Diâmetro do palco em metros (formas Cilindro e Cúpula).
  - [ ] OK    Fix: 

- **`stageDismiss`**
  - EN: Long press to dismiss and keep current input positions.
  - PT: Pressão longa para ignorar e manter as posições atuais das entradas.
  - [ ] OK    Fix: 

- **`stageFit`**
  - EN: Long press to move outlier inputs back within the new stage bounds.
  - PT: Pressão longa para mover entradas fora dos limites para dentro das novas dimensões do palco.
  - [ ] OK    Fix: 

- **`stageHeight`**
  - EN: Height of the stage in meters (Box and Cylinder shapes).
  - PT: Altura do palco em metros (formas Caixa e Cilindro).
  - [ ] OK    Fix: 

- **`stageScale`**
  - EN: Long press to scale all input positions proportionally to the new stage dimensions.
  - PT: Pressão longa para escalar todas as posições de entrada proporcionalmente às novas dimensões do palco.
  - [ ] OK    Fix: 

- **`stageShape`**
  - EN: Select the shape of the stage (Box, Cylinder, or Dome).
  - PT: Selecione a forma do palco (Caixa, Cilindro ou Cúpula).
  - [ ] OK    Fix: 

- **`stageWidth`**
  - EN: Width of the stage in meters (Box shape only).
  - PT: Largura do palco em metros (apenas forma Caixa).
  - [ ] OK    Fix: 

- **`stereoInputChannels`**
  - EN: Number of stereo pair inputs. Each keeps one channel number and claims two hardware inputs (L and R) in the patch. Raising the count appends after the last channel; lowering it removes the highest-numbered stereo channels. Locked when DSP is running.
  - PT: Número de entradas estéreo (pares). Cada par mantém um número de canal e ocupa duas entradas de hardware (L e R) no patch. Aumentar acrescenta depois do último canal; reduzir remove os estéreo com os números mais altos. Bloqueado enquanto o DSP está em execução.
  - [ ] OK    Fix: 

- **`storeComplete`**
  - EN: Store Complete Configuration to files (with backup).
  - PT: Guardar configuração completa em ficheiros (com backup).
  - [ ] OK    Fix: 

- **`storeSystem`**
  - EN: Store System Configuration to file (with backup).
  - PT: Guardar configuração do sistema em ficheiro (com backup).
  - [ ] OK    Fix: 

- **`systemLatency`**
  - EN: Total latency of the system (Mixing board & Computer) / Specific Input and Output Latency/Delay can be set in the respective Input and Output settings.
  - PT: Latência total do sistema (Mesa de mistura e Computador) / Latência específica de Entrada e Saída pode ser definida nas respetivas configurações.
  - [ ] OK    Fix: 

- **`temperature`**
  - EN: Temperature (gives the Speed of Sound).
  - PT: Temperatura (determina a Speed of Sound).
  - [ ] OK    Fix: 

- **`translationTier`**
  - EN: Choose how much of the interface is translated. 'Help & messages' keeps the controls in English and translates only the help text, messages and dialogs; 'Everything' translates the full interface including labels. Takes full effect after restarting.
  - PT: Escolha quanto da interface é traduzido. 'Ajuda e mensagens' mantém os controlos em inglês e traduz apenas a ajuda, as mensagens e os diálogos; 'Tudo' traduz toda a interface, incluindo os rótulos. Tem efeito completo após reiniciar.
  - [ ] OK    Fix: 

## `systemConfig.messages`

- **`configLoaded`**
  - EN: Complete configuration loaded.
  - PT: Configuração completa carregada.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Configuration loaded from backup.
  - PT: Configuração carregada do backup.
  - [ ] OK    Fix: 

- **`configLoadedFromOlderBackup`**
  - EN: The newest backup cannot be read. Loaded the one of {time}.
  - PT: O backup mais recente não pode ser lido. Foi carregado o de {time}.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Complete configuration saved.
  - PT: Configuração completa guardada.
  - [ ] OK    Fix: 

- **`copyingShowFiles`**
  - EN: Copying {count} files to the new folder. The show stays in the present one until they are there.
  - PT: A copiar {count} ficheiros para a nova pasta. O espetáculo fica na atual até eles lá estarem.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - PT: Erro: {error}
  - [ ] OK    Fix: 

- **`languageChanged`**
  - EN: Language changed to: {language} (requires restart for full effect)
  - PT: Idioma alterado para: {language} (requer reinício para efeito completo)
  - [ ] OK    Fix: 

- **`logDirNotFound`**
  - EN: Log directory not found
  - PT: Pasta de logs não encontrada
  - [ ] OK    Fix: 

- **`logsExportFailed`**
  - EN: Failed to export logs
  - PT: Falha ao exportar logs
  - [ ] OK    Fix: 

- **`logsExported`**
  - EN: Logs exported to {path}
  - PT: Logs exportados para {path}
  - [ ] OK    Fix: 

- **`noBackupFilesFound`**
  - EN: No backup files found.
  - PT: Nenhum ficheiro de backup encontrado.
  - [ ] OK    Fix: 

- **`noRoomForShowFiles`**
  - EN: There is not enough room for the show's files there. The project folder is not changed.
  - PT: Não há espaço suficiente para os ficheiros do espetáculo. A pasta do projeto não mudou.
  - [ ] OK    Fix: 

- **`partialLoad`**
  - EN: Partial load: {error}
  - PT: Carregamento parcial: {error}
  - [ ] OK    Fix: 

- **`partialLoadFromBackup`**
  - EN: Partial load from backup: {error}
  - PT: Carregamento parcial do backup: {error}
  - [ ] OK    Fix: 

- **`restartBody`**
  - EN: Please restart the application for the language change to take full effect.
  - PT: Por favor, reinicie o aplicativo para que a alteração de idioma tenha efeito completo.
  - [ ] OK    Fix: 

- **`restartTitle`**
  - EN: Restart Required
  - PT: Reinício necessário
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder first.
  - PT: Por favor, selecione primeiro uma pasta de projeto.
  - [ ] OK    Fix: 

- **`selectLogExportFolder`**
  - EN: Select destination for log export
  - PT: Selecionar destino para exportação de logs
  - [ ] OK    Fix: 

- **`showFilesCopied`**
  - EN: {count} files copied, and the project folder is changed. Store Complete Configuration writes the show into it.
  - PT: {count} ficheiros copiados, a pasta do projeto mudou. Store Complete Configuration escreve o espetáculo nela.
  - [ ] OK    Fix: 

- **`showFilesNotCopied`**
  - EN: {count} files could not be copied, {file} among them. The project folder is not changed.
  - PT: Não foi possível copiar {count} ficheiros, entre eles {file}. A pasta do projeto não mudou.
  - [ ] OK    Fix: 

- **`sofaNotUsable`**
  - EN: The SOFA file cannot be used, the headphones go on with the set they had. {status}
  - PT: O ficheiro SOFA não pode ser usado, os auscultadores continuam com o conjunto que tinham. {status}
  - [ ] OK    Fix: 

- **`sofaShortened`**
  - EN: SOFA file loaded, shortened. {status}
  - PT: Ficheiro SOFA carregado, encurtado. {status}
  - [ ] OK    Fix: 

- **`systemConfigExported`**
  - EN: System configuration exported.
  - PT: Configuração do sistema exportada.
  - [ ] OK    Fix: 

- **`systemConfigFileNotFound`**
  - EN: System configuration file not found.
  - PT: Ficheiro de configuração do sistema não encontrado.
  - [ ] OK    Fix: 

- **`systemConfigImported`**
  - EN: System configuration imported.
  - PT: Configuração do sistema importada.
  - [ ] OK    Fix: 

- **`systemConfigLoaded`**
  - EN: System configuration loaded.
  - PT: Configuração do sistema carregada.
  - [ ] OK    Fix: 

- **`systemConfigLoadedFromBackup`**
  - EN: System configuration loaded from backup.
  - PT: Configuração do sistema carregada do backup.
  - [ ] OK    Fix: 

- **`systemConfigSaved`**
  - EN: System configuration saved.
  - PT: Configuração do sistema guardada.
  - [ ] OK    Fix: 

- **`systemConfigSavedWithoutList`**
  - EN: System configuration stored, without the channels added or deleted since the last store: Store Complete Configuration stores those.
  - PT: Configuração do sistema guardada, sem os canais adicionados ou eliminados desde a última vez: Store Complete Configuration guarda-os.
  - [ ] OK    Fix: 

- **`systemInfoCopied`**
  - EN: System info copied to clipboard
  - PT: Informações do sistema copiadas para a área de transferência
  - [ ] OK    Fix: 

- **`translationTierChanged`**
  - EN: Translation set to: {tier} (requires restart for full effect)
  - PT: Tradução definida para: {tier} (reinício necessário para efeito completo)
  - [ ] OK    Fix: 

## `systemConfig.outputList`

- **`deleteMessage`**
  - EN: Remove output {number} ({name})? Its settings and its mutes are discarded. The other outputs keep their mutes and their hardware outputs, and once the session is in use also their numbers.
  - PT: Remover a saída {number} ({name})? As suas definições e os seus mutes são descartados. As outras saídas mantêm os seus mutes e as suas saídas de hardware e, quando a sessão já está em uso, também os seus números.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Output
  - PT: Remover Saída
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag outputs to change their order; select several to move them together. Fresh session: the numbers follow this order. Mutes and hardware outputs always stay with their speaker.
  - PT: Arraste as saídas para alterar a sua ordem; selecione várias para as mover em conjunto. Sessão nova: os números seguem esta ordem. Os mutes e as saídas de hardware ficam sempre com a sua coluna.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag outputs to change their order; select several to move them together. Session in use: numbers are permanent, and a new output gets the next free one wherever you put it. Each speaker keeps its mutes and its hardware output, and snapshots, cues and remotes keep pointing at it.
  - PT: Arraste as saídas para alterar a sua ordem; selecione várias para as mover em conjunto. Sessão em uso: os números são permanentes, e uma nova saída recebe o próximo livre onde quer que a coloque. Cada coluna mantém os seus mutes e a sua saída de hardware, e os snapshots, cues e controlos remotos continuam a apontar para ela.
  - [ ] OK    Fix: 

- **`hintOnOff`**
  - EN: The switch on a row turns that output off for the whole show, or back on. Off, it is silent and hidden, and keeps its number, its mutes and its array settings. On a selected row, the whole selection follows.
  - PT: O botão de uma linha desativa essa saída para todo o espetáculo, ou reativa-a. Desativada, fica em silêncio e oculta, e mantém o seu número, os seus mutes e as definições do seu array. Numa linha selecionada, toda a seleção a acompanha.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} outputs
  - PT: {count} saídas
  - [ ] OK    Fix: 

- **`statusOff`**
  - EN: {count} outputs, {off} switched off
  - PT: {count} saídas, {off} desativadas
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Outputs
  - PT: Organizar Saídas
  - [ ] OK    Fix: 

## `systemImport`

- **`hint`**
  - EN: Each group becomes an output array, and each row in it one output. Untick what you do not need, drag rows to another place or group, double-click a name to change it.
  - PT: Cada grupo torna-se um array de saídas, e cada uma das suas linhas uma saída. Desmarque o que não precisa, arraste linhas para outro lugar ou grupo, faça duplo clique num nome para o mudar.
  - [ ] OK    Fix: 

- **`noFile`**
  - EN: No file is open.
  - PT: Nenhum ficheiro aberto.
  - [ ] OK    Fix: 

- **`tiltHelp`**
  - EN: An output plays the sources behind it. Level suits arrays in front of a stage: with the tilt of a speaker that looks down, the front of the stage would be left out. As hung suits a dome, where the speakers look at one point from all around.
  - PT: Uma saída reproduz as fontes que estão atrás dela. A inclinação nula convém aos sistemas à frente de um palco: com a de um altifalante virado para baixo, a frente do palco ficaria de fora. A inclinação real convém a uma cúpula, onde os altifalantes apontam para um mesmo ponto de todos os lados.
  - [ ] OK    Fix: 

- **`windowTitle`**
  - EN: Import a Speaker System
  - PT: Importar um sistema de altifalantes
  - [ ] OK    Fix: 

## `systemImport.problems`

- **`cannotRead`**
  - EN: {file} could not be read.
  - PT: Não foi possível ler {file}.
  - [ ] OK    Fix: 

- **`damaged`**
  - EN: {file} is damaged or not complete.
  - PT: {file} está danificado ou incompleto.
  - [ ] OK    Fix: 

- **`noSpeakers`**
  - EN: There are no speakers in {file}.
  - PT: Não há altifalantes em {file}.
  - [ ] OK    Fix: 

- **`notRecognised`**
  - EN: {file} is not a file of a system that can be imported. d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol) can.
  - PT: {file} não é um ficheiro de um sistema que possa ser importado. Podem sê-lo os projetos d&b ArrayCalc (.dbpr), os relatórios L-Acoustics Soundvision (.pdf) e os presets Holophonix (.hol).
  - [ ] OK    Fix: 

- **`soundvision`**
  - EN: Soundvision projects are encrypted and cannot be read. Make a report of the project in Soundvision and open that PDF instead of {file}.
  - PT: Os projetos Soundvision estão encriptados e não podem ser lidos. Crie um relatório do projeto no Soundvision e abra esse PDF em vez de {file}.
  - [ ] OK    Fix: 

## `systemImport.status`

- **`added`**
  - EN: {count} outputs will be added.
  - PT: Serão adicionadas {count} saídas.
  - [ ] OK    Fix: 

- **`formats`**
  - EN: Opens d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol).
  - PT: Abre projetos d&b ArrayCalc (.dbpr), relatórios L-Acoustics Soundvision (.pdf) e presets Holophonix (.hol).
  - [ ] OK    Fix: 

- **`notFed`**
  - EN: {count} are unticked because the DS100 does not feed them.
  - PT: {count} estão desmarcados porque o DS100 não os alimenta.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: Nothing is ticked.
  - PT: Nada está marcado.
  - [ ] OK    Fix: 

- **`range`**
  - EN: {count} speakers, for outputs {first} to {last}: name, array, position, orientation and pitch will be replaced.
  - PT: {count} altifalantes, para as saídas {first} a {last}: nome, array, posição, orientação e inclinação serão substituídos.
  - [ ] OK    Fix: 

- **`stopFirst`**
  - EN: {count} more outputs are needed: stop the processing first.
  - PT: Faltam {count} saídas: pare primeiro o processamento.
  - [ ] OK    Fix: 

- **`tooFar`**
  - EN: {count} are more than {limit} m from the origin and will be held at that limit.
  - PT: {count} estão a mais de {limit} m da origem e ficarão nesse limite.
  - [ ] OK    Fix: 

- **`tooMany`**
  - EN: There can be no more than {most} outputs.
  - PT: Não pode haver mais de {most} saídas.
  - [ ] OK    Fix: 

- **`written`**
  - EN: {count} outputs written. Undo on the Outputs tab takes them back.
  - PT: {count} saídas escritas. Anular, no separador Outputs, repõe-nas.
  - [ ] OK    Fix: 

## `updateBanner`

- **`available`**
  - EN: WFS-DIY v{version} is available!
  - PT: WFS-DIY v{version} está disponível!
  - [ ] OK    Fix: 

## `wizard.buttons`

- **`gettingStartedHelp`**
  - EN: Help cards guiding you through the first parameters to adjust when starting a new project
  - PT: Cartões de ajuda que guiam pelos primeiros parâmetros a ajustar ao iniciar um novo projeto
  - [ ] OK    Fix: 

## `wizard.steps`

- **`audioDevice.description`**
  - EN: Select your audio driver and device, set the sample rate and buffer size. Check the patch routing and test your outputs. Close this window when done.
  - PT: Selecione seu driver e dispositivo de áudio, defina a taxa de amostragem e o tamanho do buffer. Verifique o roteamento e teste suas saídas. Feche esta janela quando terminar.
  - [ ] OK    Fix: 

- **`audioDevice.title`**
  - EN: Configure the Audio Interface
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.description`**
  - EN: Click the button above or press Next to open the Audio Interface window.
  - PT: Clique no botão acima ou pressione Next para abrir a janela Audio Interface.
  - [ ] OK    Fix: 

- **`audioInterface.title`**
  - EN: Open the Audio Interface
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.description`**
  - EN: Use the array presets and geometry tools to calculate speaker positions for your arrays. Close this window when done.
  - PT: Use os presets de array e ferramentas de geometria para calcular as posições dos alto-falantes. Feche esta janela quando terminar.
  - [ ] OK    Fix: 

- **`configureOutputs.title`**
  - EN: Configure Output Positions
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.description`**
  - EN: Click an input on the map to select it, or lasso several to move them together. Drag to position your sources. Zoom with the mouse wheel or pinch gesture, pan with right-drag or two-finger drag. Add inputs, group them into clusters, and shape your sound field. You can also control positions with a keyboard, SpaceMouse, or other external controllers. Have fun!
  - PT: Clique em uma entrada no mapa para selecioná-la, ou use o laço para selecionar várias. Arraste para posicionar suas fontes. Zoom com a roda do mouse ou gesto de pinça, desloque a vista com clique direito ou arraste com dois dedos. Adicione entradas, agrupe-as em clusters e molde seu campo sonoro. Você também pode controlar posições com teclado, SpaceMouse ou outros controladores. Divirta-se!
  - [ ] OK    Fix: 

- **`exploreInputs.title`**
  - EN: Start Creating!
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.description`**
  - EN: How many audio sources will you be spatializing? Set Mono Inputs for single sources such as voices and instruments, and Stereo Inputs for stereo feeds such as playback, keyboards or submixes. A stereo input keeps one channel number and takes two hardware inputs, L and R.\nBenefits: the pair moves, joins clusters and is recalled as one source, and it plays as two sources spread by its Width, so the stereo image stays wide across the array.\nLimits: the image between the two sides holds best near the middle of the audience; listeners off to one side mostly hear the nearer side. The whole mix moves together, Floor Reflections, Live Source Tamer, Gradient Maps and Sampler do not apply, and 8 pairs is the maximum. When a source must be placed precisely, use mono stems.\nCPU load: each stereo input is rendered as 6 sources (the total appears next to the stereo count), so estimate about the load of 6 mono inputs for each one.
  - PT: Quantas fontes de áudio você vai espacializar? Defina em Mono Inputs as fontes individuais, como vozes e instrumentos, e em Stereo Inputs os sinais estéreo, como playbacks, teclados ou submixes. Uma entrada estéreo mantém um único número de canal e ocupa duas entradas de hardware, L e R.\nVantagens: o par se move, entra em clusters e é recuperado como uma única fonte, e soa por meio de duas fontes afastadas pela sua Width, de modo que a imagem estéreo continua ampla em todo o array.\nLimites: a imagem entre os dois lados funciona melhor no centro da plateia; quem está de um lado ouve sobretudo o lado mais próximo. A mixagem inteira se move em bloco, Floor Reflections, Live Source Tamer, Gradient Maps e Sampler não estão disponíveis, e o máximo é de 8 pares. Quando uma fonte precisar ser posicionada com precisão, use stems mono.\nCarga de CPU: cada entrada estéreo é renderizada como 6 fontes (o total aparece ao lado do número de entradas estéreo); estime cerca da carga de 6 entradas mono para cada uma.
  - [ ] OK    Fix: 

- **`inputChannels.title`**
  - EN: Set Mono and Stereo Inputs
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.description`**
  - EN: The origin is the reference point for all coordinates. Use the preset buttons or enter custom values. 'Front' places it at the audience edge.
  - PT: A origem é o ponto de referência para todas as coordenadas. Use os botões de predefinição ou insira valores personalizados. 'Front' o posiciona na borda do público.
  - [ ] OK    Fix: 

- **`originPoint.title`**
  - EN: Set the Origin Point
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.description`**
  - EN: Set the number of output channels to match your speaker array.\nEach output corresponds to one physical speaker.
  - PT: Defina o número de canais de saída de acordo com seu array de alto-falantes.\nCada saída corresponde a um alto-falante físico.
  - [ ] OK    Fix: 

- **`outputChannels.title`**
  - EN: Set Output Channels
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.description`**
  - EN: Choose a folder to store your WFS project files. This will hold configurations, snapshots, IR files, and samples. Click the button to open the folder selector.
  - PT: Escolha uma pasta para armazenar seus arquivos de projeto WFS. Ela conterá configurações, snapshots, arquivos IR e amostras. Clique no botão para abrir o seletor de pastas.
  - [ ] OK    Fix: 

- **`projectFolder.title`**
  - EN: Select a Project Folder
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.description`**
  - EN: Reverb channels add room simulation. Set to 0 if you don't need reverb.
  - PT: Canais de reverberação adicionam simulação de sala. Defina como 0 se não precisar de reverberação.
  - [ ] OK    Fix: 

- **`reverbChannels.title`**
  - EN: Set Reverb Channels
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.description`**
  - EN: Set the shape and dimensions of your performance space. Choose box, cylinder, or dome, then enter the size in meters.
  - PT: Defina a forma e as dimensões do seu espaço de apresentação. Escolha Box, Cylinder ou Dome e insira as medidas em metros.
  - [ ] OK    Fix: 

- **`stageConfig.title`**
  - EN: Define the Stage
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.description`**
  - EN: You're all set! Long-press the Processing button to start the WFS engine. You can also start the Binaural Renderer for headphone monitoring.
  - PT: Tudo pronto! Mantenha pressionado o botão Processing para iniciar o motor WFS. Você também pode iniciar o Binaural Renderer para monitoramento com fones de ouvido.
  - [ ] OK    Fix: 

- **`startProcessing.title`**
  - EN: Start the WFS Engine
  - PT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.description`**
  - EN: Click the Wizard of OutZ button or press Next to open the output array helper.
  - PT: Clique no botão Wizard of OutZ ou pressione Next para abrir o assistente de posicionamento.
  - [ ] OK    Fix: 

- **`wizardOfOutZ.title`**
  - EN: Position Your Outputs
  - PT: (missing — falls back to English)
  - [ ] OK    Fix:
