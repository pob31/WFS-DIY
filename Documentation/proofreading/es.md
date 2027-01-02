# Proofreading checklist — Spanish (Español)

Locale: `es`  |  Total keys: 1310  |  Source: `Resources/lang/en.json` vs `Resources/lang/es.json`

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
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.server`

- **`copyUrlConfirm`**
  - EN: MCP URL copied to clipboard: {url}
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.toast`

- **`moreOlder`**
  - EN: …and {count} older
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.tooltips`

- **`aiToggle`**
  - EN: Master switch for the whole MCP integration. When OFF every AI tool call is refused; when ON, normal tier handling applies (the critical-actions toggle still controls destructive calls separately).
  - ES: Interruptor principal para toda la integración MCP. En OFF, cada llamada de herramienta de IA se rechaza; en ON, se aplica la gestión normal por niveles (el interruptor de acciones críticas controla las llamadas destructivas por separado).
  - [ ] OK    Fix: 

- **`gate`**
  - EN: Allow destructive AI actions (channel-count changes, port reconfigure, runDSP, etc.) AND skip the per-call confirm handshake for less-destructive tier-2 actions while open. Acts as a superset of the Tier 2 auto-confirm toggle. The red fill drains over 5 minutes, then auto-blocks again.
  - ES: Permitir acciones de IA destructivas (cambios de número de canales, reconfiguración de puertos, runDSP, etc.) Y omitir el handshake de confirmación por llamada para acciones de tier 2 menos destructivas mientras esté abierto. Actúa como superconjunto del interruptor de auto-confirmación de Tier 2. El relleno rojo se descarga durante 5 minutos, luego se bloquea de nuevo automáticamente.
  - [ ] OK    Fix: 

- **`openHistory`**
  - EN: Open the AI History window: scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.
  - ES: Abrir la ventana Historial de IA: cronología desplazable de cada cambio de IA reciente con deshacer/rehacer por fila y cursor paso a paso.
  - [ ] OK    Fix: 

- **`urlButton`**
  - EN: Click to copy the MCP server URL. Useful for Claude Code (claude mcp add wfs-diy <URL> -t http) or any MCP client that takes a URL. Claude Desktop instead uses the JSON config snippet — open the (?) help card.
  - ES: Hacer clic para copiar la URL del servidor MCP. Útil para Claude Code (claude mcp add wfs-diy <URL> -t http) o cualquier cliente MCP que acepte una URL. Claude Desktop usa en su lugar el fragmento de configuración JSON — abrir la tarjeta de ayuda (?).
  - [ ] OK    Fix: 

## `ai.undo`

- **`errorPrefix`**
  - EN: AI {verb}: {message}
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.errors`

- **`fieldNotNumber`**
  - EN: A field outlined in red holds no number.
  - ES: Un campo marcado en rojo no contiene ningún número.
  - [ ] OK    Fix: 

- **`noPositions`**
  - EN: No positions to apply. Check geometry parameters.
  - ES: No hay posiciones para aplicar. Verifique los parámetros de geometría.
  - [ ] OK    Fix: 

- **`notEnoughOutputs`**
  - EN: Not enough output channels! Need {count} starting from {start}
  - ES: ¡No hay suficientes canales de salida! Se necesitan {count} desde {start}
  - [ ] OK    Fix: 

- **`prefix`**
  - EN: Error: 
  - ES: Error: 
  - [ ] OK    Fix: 

- **`speakerCountZero`**
  - EN: Number of speakers must be greater than 0
  - ES: El número de altavoces debe ser mayor que 0
  - [ ] OK    Fix: 

## `arrayHelper.status`

- **`applied`**
  - EN: Applied {count} speakers to Array {array}. Ready for next array.
  - ES: {count} altavoces aplicados al Grupo {array}. Listo para el siguiente.
  - [ ] OK    Fix: 

- **`calculated`**
  - EN: Calculated {count} positions
  - ES: {count} posiciones calculadas
  - [ ] OK    Fix: 

- **`ready`**
  - EN: Ready
  - ES: Listo
  - [ ] OK    Fix: 

## `audioPatch.deviceLost`

- **`back`**
  - EN: {device} is back.
  - ES: {device} ha vuelto.
  - [ ] OK    Fix: 

- **`goOnWithoutInput`**
  - EN: Go on without input
  - ES: Seguir sin entrada
  - [ ] OK    Fix: 

- **`input`**
  - EN: The input {device} is gone, and {output} is silent until it is back.
  - ES: La entrada {device} ha desaparecido, y {output} queda en silencio hasta que vuelva.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: {device} is gone, and no other output is open. The sound comes back with it.
  - ES: {device} ha desaparecido y no hay otra salida abierta. El sonido volverá con él.
  - [ ] OK    Fix: 

- **`playOn`**
  - EN: Play on here
  - ES: Reproducir aquí
  - [ ] OK    Fix: 

- **`playingOn`**
  - EN: {device} is gone. The show plays on {substitute} until it is back.
  - ES: {device} ha desaparecido. El espectáculo suena por {substitute} hasta que vuelva.
  - [ ] OK    Fix: 

- **`silent`**
  - EN: {device} is gone. The output is silent until it is back; {substitute} took its place.
  - ES: {device} ha desaparecido. La salida queda en silencio hasta que vuelva; {substitute} ocupó su lugar.
  - [ ] OK    Fix: 

- **`startWaits`**
  - EN: Processing is on, but no audio device is open. It starts when one opens.
  - ES: El procesamiento está activado, pero no hay ningún dispositivo de audio abierto. Empezará cuando se abra uno.
  - [ ] OK    Fix: 

- **`withoutInput`**
  - EN: The input {device} is gone. The show plays on {output} without it until it is back.
  - ES: La entrada {device} ha desaparecido. El espectáculo suena por {output} sin ella hasta que vuelva.
  - [ ] OK    Fix: 

## `audioPatch.deviceSettings`

- **`midiTooltip`**
  - EN: Snapshot recall only. This port is opened for input alone and is used for nothing else: WFS-DIY sends it no MIDI, and the only messages it acts on are note-ons that recall a snapshot (inputs and effects). Bind a channel and note to a snapshot in the Edit Scope window of the Inputs or Effects tab; a note-on above velocity 64 recalls it.
  - ES: Solo para recuperar snapshots. Este puerto se abre únicamente como entrada y no se usa para nada más: WFS-DIY no le envía MIDI, y los únicos mensajes a los que responde son los note-on que recuperan un snapshot (entradas y efectos). Asigne un canal y una nota a un snapshot en la ventana Edit Scope de la pestaña Inputs o Effects; un note-on con velocidad superior a 64 lo recupera.
  - [ ] OK    Fix: 

## `audioPatch.dialogs`

- **`unpatchInputsMessage`**
  - EN: Are you sure you want to remove all input patches?
  - ES: ¿Está seguro de que desea eliminar todos los enrutamientos de entrada?
  - [ ] OK    Fix: 

- **`unpatchInputsTitle`**
  - EN: Unpatch All Inputs
  - ES: Desconectar todas las entradas
  - [ ] OK    Fix: 

- **`unpatchOutputsMessage`**
  - EN: Are you sure you want to remove all output patches?
  - ES: ¿Está seguro de que desea eliminar todos los enrutamientos de salida?
  - [ ] OK    Fix: 

- **`unpatchOutputsTitle`**
  - EN: Unpatch All Outputs
  - ES: Desconectar todas las salidas
  - [ ] OK    Fix: 

## `audioPatch.messages`

- **`channelNotAvailable`**
  - EN: Channel {channel} is not open on the current audio device
  - ES: El canal {channel} no está abierto en el dispositivo de audio actual
  - [ ] OK    Fix: 

- **`chooseTestSignal`**
  - EN: Choose a Test Signal to Enable Testing
  - ES: Elija una señal de prueba para activar el test
  - [ ] OK    Fix: 

- **`stopProcessingFirst`**
  - EN: Stop WFS processing to open the Audio Interface window
  - ES: Detenga el procesamiento WFS para abrir la ventana de interfaz de audio
  - [ ] OK    Fix: 

## `clusters`

- **`qlabPresetCueCreated`**
  - EN: QLab cue created: Cluster {cluster} preset "{name}"
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.help`

- **`attenuationSlider`**
  - EN: Adjust attenuation of all cluster inputs (dB).
  - ES: Ajustar la atenuación de todas las entradas del cluster (dB).
  - [ ] OK    Fix: 

- **`cuePreset`**
  - EN: Create a cue in QLab or Go.dot to recall the last selected LFO preset for the current cluster.
  - ES: Crear una cue en QLab o Go.dot para recuperar el último preset LFO seleccionado para el cluster actual.
  - [ ] OK    Fix: 

- **`exportPresets`**
  - EN: Export all 16 LFO presets to an XML file.
  - ES: Exportar los 16 presets LFO a un archivo XML.
  - [ ] OK    Fix: 

- **`importPresets`**
  - EN: Import LFO presets from an XML file.
  - ES: Importar presets LFO desde un archivo XML.
  - [ ] OK    Fix: 

- **`inputsVisibility`**
  - EN: Show or hide this cluster's inputs on the Map tab. Hide propagates to new members; removing an input restores its visibility.
  - ES: Mostrar u ocultar las entradas de este cluster en el Mapa. Ocultar se propaga a nuevos miembros; retirar una entrada restaura su visibilidad.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Cluster (LFO).
  - ES: Activar o desactivar el movimiento periódico del cluster (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeRotSlider`**
  - EN: Maximum Rotation Angle (-360 to 360 Degrees).
  - ES: Ángulo de rotación máximo (-360 a 360 grados).
  - [ ] OK    Fix: 

- **`lfoAmplitudeScaleSlider`**
  - EN: Maximum Scale Factor (0.1x to 10x, Logarithmic).
  - ES: Factor de escala máximo (0,1× a 10×, logarítmico).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Cluster Reference Position.
  - ES: Anchura del movimiento respecto a la posición de referencia del cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Cluster Reference Position.
  - ES: Profundidad del movimiento respecto a la posición de referencia del cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Cluster Reference Position.
  - ES: Altura del movimiento respecto a la posición de referencia del cluster.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Cluster Movement.
  - ES: Período base del movimiento del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Global Phase Offset of the Cluster Movement.
  - ES: Desfase global del movimiento del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseRotDial`**
  - EN: Phase Offset of the Cluster Rotation.
  - ES: Desplazamiento de fase de la rotación del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseScaleDial`**
  - EN: Phase Offset of the Cluster Scaling.
  - ES: Desplazamiento de fase del escalado del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Cluster Movement in Width.
  - ES: Desplazamiento de fase del movimiento del cluster en anchura.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Cluster Movement in Depth.
  - ES: Desplazamiento de fase del movimiento del cluster en profundidad.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Cluster Movement in Height.
  - ES: Desplazamiento de fase del movimiento del cluster en altura.
  - [ ] OK    Fix: 

- **`lfoRateRotSlider`**
  - EN: Faster or Slower Rotation in Relation to Base Period.
  - ES: Rotación más rápida o lenta respecto al período base.
  - [ ] OK    Fix: 

- **`lfoRateScaleSlider`**
  - EN: Faster or Slower Scaling in Relation to Base Period.
  - ES: Escalado más rápido o lento respecto al período base.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - ES: Movimiento más rápido o lento respecto al período base, en anchura.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - ES: Movimiento más rápido o lento respecto al período base, en profundidad.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - ES: Movimiento más rápido o lento respecto al período base, en altura.
  - [ ] OK    Fix: 

- **`lfoShapeRotSelector`**
  - EN: Rotation Behaviour of the Cluster.
  - ES: Comportamiento de rotación del cluster.
  - [ ] OK    Fix: 

- **`lfoShapeScaleSelector`**
  - EN: Scale Behaviour of the Cluster.
  - ES: Comportamiento de escala del cluster.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Cluster in Width.
  - ES: Comportamiento del movimiento del cluster en anchura.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Cluster in Depth.
  - ES: Comportamiento del movimiento del cluster en profundidad.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Cluster in Height.
  - ES: Comportamiento del movimiento del cluster en altura.
  - [ ] OK    Fix: 

- **`planeSelector`**
  - EN: Select the plane for rotation and scale operations (XY, XZ, YZ).
  - ES: Seleccionar el plano para las operaciones de rotación y escala (XY, XZ, YZ).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Move all cluster inputs in X/Y. Hold and drag to translate.
  - ES: Mover todas las entradas del cluster en X/Y. Mantener y arrastrar para trasladar.
  - [ ] OK    Fix: 

- **`presetTile`**
  - EN: Click: recall preset. Double-click: recall + start. Middle/right-click: store current LFO.
  - ES: Clic: recuperar preset. Doble clic: recuperar + iniciar. Clic medio/derecho: guardar el LFO actual.
  - [ ] OK    Fix: 

- **`qlabPreset`**
  - EN: Create a QLab network cue to recall the last selected LFO preset for the current cluster.
  - ES: Crear una cue de red QLab para recuperar el último preset LFO seleccionado para el cluster actual.
  - [ ] OK    Fix: 

- **`referenceMode`**
  - EN: Select the reference point for cluster transforms: First Input, Barycenter, or Shared Position (all members coincide; scale and rotation apply to per-input offsets).
  - ES: Seleccione el punto de referencia para las transformaciones del cluster: First Input, Baricentro o Shared Position (todos los miembros coinciden; la escala y la rotación se aplican a los offsets individuales).
  - [ ] OK    Fix: 

- **`rotationDial`**
  - EN: Rotate all cluster inputs around the reference point in the selected plane.
  - ES: Rotar todas las entradas del cluster alrededor del punto de referencia en el plano seleccionado.
  - [ ] OK    Fix: 

- **`scaleJoystick`**
  - EN: Scale cluster inputs relative to the reference point in the selected plane.
  - ES: Escalar las entradas del cluster respecto al punto de referencia en el plano seleccionado.
  - [ ] OK    Fix: 

- **`stopAllLFO`**
  - EN: Stop LFO on all 10 clusters.
  - ES: Detener el LFO en los 10 clusters.
  - [ ] OK    Fix: 

- **`zSlider`**
  - EN: Move all cluster inputs along the Z axis (height).
  - ES: Mover todas las entradas del cluster a lo largo del eje Z (altura).
  - [ ] OK    Fix: 

## `clusters.presets`

- **`exported`**
  - EN: LFO presets exported.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`imported`**
  - EN: LFO presets imported.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`recalled`**
  - EN: LFO preset recalled from tile {n}.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stored`**
  - EN: LFO preset stored in tile {n}.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.status`

- **`noInputs`**
  - EN: No inputs assigned
  - ES: Sin entradas asignadas
  - [ ] OK    Fix: 

- **`trackedMarker`**
  - EN: [T]
  - ES: [S]
  - [ ] OK    Fix: 

- **`tracking`**
  - EN: Tracking: Input {num} (overrides reference)
  - ES: Seguimiento: Entrada {num} (anula referencia)
  - [ ] OK    Fix: 

## `common`

- **`add`**
  - EN: Add
  - ES: Añadir
  - [ ] OK    Fix: 

- **`all`**
  - EN: All
  - ES: Todo
  - [ ] OK    Fix: 

- **`apply`**
  - EN: Apply
  - ES: Aplicar
  - [ ] OK    Fix: 

- **`cancel`**
  - EN: Cancel
  - ES: Cancelar
  - [ ] OK    Fix: 

- **`channelDescription`**
  - EN: #{number} "{name}" ({type})
  - ES: #{number} «{name}» ({type})
  - [ ] OK    Fix: 

- **`channelDescriptionUnnamed`**
  - EN: #{number} ({type})
  - ES: #{number} ({type})
  - [ ] OK    Fix: 

- **`close`**
  - EN: Close
  - ES: Cerrar
  - [ ] OK    Fix: 

- **`delete`**
  - EN: Delete
  - ES: Eliminar
  - [ ] OK    Fix: 

- **`disable`**
  - EN: Disable
  - ES: Desactivar
  - [ ] OK    Fix: 

- **`edit`**
  - EN: Edit
  - ES: Editar
  - [ ] OK    Fix: 

- **`enable`**
  - EN: Enable
  - ES: Activar
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export
  - ES: Exportar
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import
  - ES: Importar
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project folder.
  - ES: No se pudo copiar {file} en la carpeta del proyecto.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load
  - ES: Cargar
  - [ ] OK    Fix: 

- **`no`**
  - EN: No
  - ES: No
  - [ ] OK    Fix: 

- **`none`**
  - EN: None
  - ES: Ninguno
  - [ ] OK    Fix: 

- **`off`**
  - EN: OFF
  - ES: OFF
  - [ ] OK    Fix: 

- **`ok`**
  - EN: OK
  - ES: OK
  - [ ] OK    Fix: 

- **`on`**
  - EN: ON
  - ES: ON
  - [ ] OK    Fix: 

- **`reload`**
  - EN: Reload
  - ES: Recargar
  - [ ] OK    Fix: 

- **`remove`**
  - EN: Remove
  - ES: Quitar
  - [ ] OK    Fix: 

- **`replaceFile`**
  - EN: There is already a file named {file} in this folder. Replace it?
  - ES: Ya hay un archivo llamado {file} en esta carpeta. ¿Reemplazarlo?
  - [ ] OK    Fix: 

- **`reset`**
  - EN: Reset
  - ES: Restablecer
  - [ ] OK    Fix: 

- **`save`**
  - EN: Save
  - ES: Guardar
  - [ ] OK    Fix: 

- **`select`**
  - EN: Select
  - ES: Seleccionar
  - [ ] OK    Fix: 

- **`store`**
  - EN: Store
  - ES: Almacenar
  - [ ] OK    Fix: 

- **`yes`**
  - EN: Yes
  - ES: Sí
  - [ ] OK    Fix: 

## `effects`

- **`noChannels`**
  - EN: No effects channels. Set the count in System Config, or import an effects configuration.
  - ES: No hay canales de efectos. Defina el número en System Config o importe una configuración de efectos.
  - [ ] OK    Fix: 

## `effects.chain`

- **`linked`**
  - EN: Linked, {group} ({mode}): the chain order, the bypasses and every module parameter are shared with {count} other channel(s). Ctrl-drag to edit this channel alone.
  - ES: Enlazado, {group} ({mode}): el orden de la cadena, los bypass y todos los parámetros de los módulos se comparten con {count} canal(es) más. Ctrl-arrastre para editar solo este canal.
  - [ ] OK    Fix: 

- **`linkedAlone`**
  - EN: Linked, {group} ({mode}): no other channel is in this group yet.
  - ES: Enlazado, {group} ({mode}): todavía no hay otro canal en este grupo.
  - [ ] OK    Fix: 

- **`linkedOff`**
  - EN: {group}, link mode OFF: this channel neither sends nor receives chain edits.
  - ES: {group}, modo de enlace OFF: este canal ni envía ni recibe ediciones de la cadena.
  - [ ] OK    Fix: 

- **`presetApplied`**
  - EN: Reverb preset "{name}" applied to this chain.
  - ES: Preset de reverb «{name}» aplicado a esta cadena.
  - [ ] OK    Fix: 

- **`reorderHint`**
  - EN: Drag a module to reorder the chain. Click a module to edit it.
  - ES: Arrastre un módulo para reordenar la cadena. Clic en un módulo para editarlo.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Unlinked: this chain is this channel's alone.
  - ES: Sin enlace: esta cadena es solo de este canal.
  - [ ] OK    Fix: 

## `effects.dialogs`

- **`exportTitle`**
  - EN: Export Effects Configuration
  - ES: Exportar configuración de efectos
  - [ ] OK    Fix: 

- **`importTitle`**
  - EN: Import Effects Configuration
  - ES: Importar configuración de efectos
  - [ ] OK    Fix: 

## `effects.help`

- **`chainBypass`**
  - EN: Bypass the whole chain: the feed passes straight to the return with the chain's latency held, so switching back is click-free.
  - ES: Poner en bypass toda la cadena: la entrada pasa directamente al retorno manteniendo la latencia de la cadena, de modo que volver a activarla no produce clics.
  - [ ] OK    Fix: 

- **`chainLatency`**
  - EN: The chain's current latency, from the modules that are on (oversampling, lookahead, delay lines). Applied at the next block.
  - ES: Latencia actual de la cadena, según los módulos activos (sobremuestreo, lookahead, líneas de retardo). Se aplica en el siguiente bloque.
  - [ ] OK    Fix: 

- **`chainTile`**
  - EN: Click to edit this module; drag left or right to move it in the chain. The dot shows whether the module is ON, the bar its output level (gain reduction for Dynamics).
  - ES: Clic para editar este módulo; arrastre a izquierda o derecha para moverlo en la cadena. El punto indica si el módulo está ON, la barra su nivel de salida (reducción de ganancia en Dynamics).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Select the effects channel to edit.
  - ES: Seleccionar el canal de efectos a editar.
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Long-press to flush this effect chain; hold Ctrl to clear every effect.
  - ES: Pulsación larga para vaciar esta cadena de efectos; mantenga Ctrl para vaciar todos los efectos.
  - [ ] OK    Fix: 

- **`crushBits`**
  - EN: Word length of the quantiser (1 - 24 bits).
  - ES: Longitud de palabra del cuantizador (1 - 24 bits).
  - [ ] OK    Fix: 

- **`crushBypass`**
  - EN: Bypass the bitcrusher / downsampler module.
  - ES: Poner en bypass el módulo de bitcrusher / reductor de frecuencia de muestreo.
  - [ ] OK    Fix: 

- **`crushDither`**
  - EN: Dither level before the quantiser (-96 = off).
  - ES: Nivel de dither antes del cuantizador (-96 = desactivado).
  - [ ] OK    Fix: 

- **`crushFilter`**
  - EN: Alias freely, or low-pass before the hold.
  - ES: Dejar el aliasing libre, o filtrar en paso bajo antes de la retención.
  - [ ] OK    Fix: 

- **`crushMix`**
  - EN: Dry/wet mix of the bitcrusher (wet %).
  - ES: Mezcla seco/húmedo del bitcrusher (% húmedo).
  - [ ] OK    Fix: 

- **`crushRate`**
  - EN: Sample-and-hold rate of the downsampler.
  - ES: Frecuencia de muestreo y retención (sample-and-hold) del reductor.
  - [ ] OK    Fix: 

- **`cycle`**
  - EN: This effect is part of a feedback loop in the sends grid.
  - ES: Este efecto forma parte de un bucle de realimentación en la cuadrícula de envíos.
  - [ ] OK    Fix: 

- **`delayBypass`**
  - EN: Bypass the multitap delay module.
  - ES: Poner en bypass el módulo de delay multitap.
  - [ ] OK    Fix: 

- **`delayDiffusion`**
  - EN: Smear the tap sum with two allpasses (0 - 1).
  - ES: Difuminar la suma de taps con dos filtros de paso total (0 - 1).
  - [ ] OK    Fix: 

- **`delayFbHiShelfFreq`**
  - EN: Corner frequency of the high shelf inside the feedback loop.
  - ES: Frecuencia de corte del shelf de agudos dentro del bucle de realimentación.
  - [ ] OK    Fix: 

- **`delayFbHiShelfGain`**
  - EN: Gain of the high shelf inside the feedback loop.
  - ES: Ganancia del shelf de agudos dentro del bucle de realimentación.
  - [ ] OK    Fix: 

- **`delayFbLoShelfFreq`**
  - EN: Corner frequency of the low shelf inside the feedback loop.
  - ES: Frecuencia de corte del shelf de graves dentro del bucle de realimentación.
  - [ ] OK    Fix: 

- **`delayFbLoShelfGain`**
  - EN: Gain of the low shelf inside the feedback loop.
  - ES: Ganancia del shelf de graves dentro del bucle de realimentación.
  - [ ] OK    Fix: 

- **`delayFeedback`**
  - EN: Feedback amount of the delay line (0 - 95 %).
  - ES: Cantidad de realimentación de la línea de retardo (0 - 95 %).
  - [ ] OK    Fix: 

- **`delayFeedbackTap`**
  - EN: Tap that feeds the feedback loop.
  - ES: Tap que alimenta el bucle de realimentación.
  - [ ] OK    Fix: 

- **`delayGlide`**
  - EN: Glide time when a delay time changes.
  - ES: Tiempo de deslizamiento cuando cambia un tiempo de retardo.
  - [ ] OK    Fix: 

- **`delayInLoCut`**
  - EN: High-pass the signal entering the delay line.
  - ES: Filtro paso alto en la señal que entra en la línea de retardo.
  - [ ] OK    Fix: 

- **`delayMix`**
  - EN: Dry/wet mix of the multitap delay (wet %).
  - ES: Mezcla seco/húmedo del delay multitap (% húmedo).
  - [ ] OK    Fix: 

- **`delayModDepth`**
  - EN: Depth of the delay-time modulation, as a percentage of the time.
  - ES: Profundidad de la modulación del tiempo de retardo, como porcentaje del tiempo.
  - [ ] OK    Fix: 

- **`delayModRate`**
  - EN: Rate of the delay-time modulation LFO.
  - ES: Velocidad del LFO de modulación del tiempo de retardo.
  - [ ] OK    Fix: 

- **`delayPattern`**
  - EN: Tap spacing pattern (Pattern mode only).
  - ES: Patrón de espaciado de los taps (solo en modo Pattern).
  - [ ] OK    Fix: 

- **`delayTapLevel`**
  - EN: Level of Tap <Tap ID>.
  - ES: Nivel del Tap <Tap ID>.
  - [ ] OK    Fix: 

- **`delayTapMode`**
  - EN: Take tap times from the pattern or from the taps.
  - ES: Tomar los tiempos de los taps del patrón o de los propios taps.
  - [ ] OK    Fix: 

- **`delayTapTime`**
  - EN: Delay time of Tap <Tap ID> (Manual mode).
  - ES: Tiempo de retardo del Tap <Tap ID> (modo Manual).
  - [ ] OK    Fix: 

- **`delayTaps`**
  - EN: Number of live taps (1 - 8).
  - ES: Número de taps activos (1 - 8).
  - [ ] OK    Fix: 

- **`delayTime`**
  - EN: Base delay time of the multitap delay.
  - ES: Tiempo de retardo base del delay multitap.
  - [ ] OK    Fix: 

- **`distBias`**
  - EN: Asymmetry of the shaper, for even-harmonic (tube-like) colour.
  - ES: Asimetría del saturador, para un color de armónicos pares (tipo válvula).
  - [ ] OK    Fix: 

- **`distBypass`**
  - EN: Bypass the distortion module.
  - ES: Poner en bypass el módulo de distorsión.
  - [ ] OK    Fix: 

- **`distDrive`**
  - EN: Input gain into the shapers (0 - 40 dB).
  - ES: Ganancia de entrada a los saturadores (0 - 40 dB).
  - [ ] OK    Fix: 

- **`distMix`**
  - EN: Dry/wet mix of the distortion module (wet %).
  - ES: Mezcla seco/húmedo del módulo de distorsión (% húmedo).
  - [ ] OK    Fix: 

- **`distOutput`**
  - EN: Distortion output level (-24 to +12 dB).
  - ES: Nivel de salida de la distorsión (-24 a +12 dB).
  - [ ] OK    Fix: 

- **`distOversample`**
  - EN: Oversampling factor for the distortion shaper.
  - ES: Factor de sobremuestreo del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPostHiShelfFreq`**
  - EN: Corner frequency of the high shelf after the distortion shaper.
  - ES: Frecuencia de corte del shelf de agudos después del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPostHiShelfGain`**
  - EN: Gain of the high shelf after the distortion shaper.
  - ES: Ganancia del shelf de agudos después del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPostLoShelfFreq`**
  - EN: Corner frequency of the low shelf after the distortion shaper.
  - ES: Frecuencia de corte del shelf de graves después del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPostLoShelfGain`**
  - EN: Gain of the low shelf after the distortion shaper.
  - ES: Ganancia del shelf de graves después del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPreHiShelfFreq`**
  - EN: Corner frequency of the high shelf before the distortion shaper.
  - ES: Frecuencia de corte del shelf de agudos antes del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPreHiShelfGain`**
  - EN: Gain of the high shelf before the distortion shaper.
  - ES: Ganancia del shelf de agudos antes del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPreLoShelfFreq`**
  - EN: Corner frequency of the low shelf before the distortion shaper.
  - ES: Frecuencia de corte del shelf de graves antes del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distPreLoShelfGain`**
  - EN: Gain of the low shelf before the distortion shaper.
  - ES: Ganancia del shelf de graves antes del saturador de distorsión.
  - [ ] OK    Fix: 

- **`distShape`**
  - EN: Blend from hard clipping (0) to tanh saturation (1).
  - ES: Mezcla de recorte duro (0) a saturación tanh (1).
  - [ ] OK    Fix: 

- **`dynAutoMakeup`**
  - EN: Derive the makeup gain from the compressor threshold and ratio.
  - ES: Derivar la ganancia de compensación del umbral y el ratio del compresor.
  - [ ] OK    Fix: 

- **`dynBypass`**
  - EN: Bypass this dynamics instance.
  - ES: Poner en bypass esta instancia de dinámica.
  - [ ] OK    Fix: 

- **`dynCompAttack`**
  - EN: Compressor attack time (0.05 - 200 ms).
  - ES: Tiempo de ataque del compresor (0,05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynCompDetectorDelay`**
  - EN: Let a transient through before the compressor grabs (transient pass, no latency).
  - ES: Dejar pasar un transitorio antes de que el compresor actúe (paso de transitorio, sin latencia).
  - [ ] OK    Fix: 

- **`dynCompKnee`**
  - EN: Soft-knee width of the compressor (0 = hard knee).
  - ES: Anchura del codo suave del compresor (0 = codo duro).
  - [ ] OK    Fix: 

- **`dynCompOn`**
  - EN: Enable the compressor stage of this dynamics instance.
  - ES: Activar la etapa de compresor de esta instancia de dinámica.
  - [ ] OK    Fix: 

- **`dynCompRatio`**
  - EN: Compressor ratio (1:1 to 100:1; 100 is a limiter).
  - ES: Ratio del compresor (1:1 a 100:1; 100 es un limitador).
  - [ ] OK    Fix: 

- **`dynCompRelease`**
  - EN: Compressor release time (5 - 2000 ms).
  - ES: Tiempo de liberación del compresor (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynCompScHiCut`**
  - EN: Low-pass the compressor's sidechain detector.
  - ES: Filtro paso bajo en el detector de sidechain del compresor.
  - [ ] OK    Fix: 

- **`dynCompScLoCut`**
  - EN: High-pass the compressor's sidechain detector.
  - ES: Filtro paso alto en el detector de sidechain del compresor.
  - [ ] OK    Fix: 

- **`dynCompThreshold`**
  - EN: Compressor threshold level (-60 to 0 dB).
  - ES: Nivel de umbral del compresor (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`dynDetector`**
  - EN: Peak or RMS detection for both stages.
  - ES: Detección de pico o RMS para ambas etapas.
  - [ ] OK    Fix: 

- **`dynExpAttack`**
  - EN: Expander attack time (0.05 - 200 ms).
  - ES: Tiempo de ataque del expansor (0,05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynExpHold`**
  - EN: Hold time before the expander starts to close.
  - ES: Tiempo de mantenimiento antes de que el expansor empiece a cerrar.
  - [ ] OK    Fix: 

- **`dynExpOn`**
  - EN: Enable the expander stage of this dynamics instance.
  - ES: Activar la etapa de expansor de esta instancia de dinámica.
  - [ ] OK    Fix: 

- **`dynExpRange`**
  - EN: Maximum attenuation the expander may apply (-80 to 0 dB).
  - ES: Atenuación máxima que puede aplicar el expansor (-80 a 0 dB).
  - [ ] OK    Fix: 

- **`dynExpRatio`**
  - EN: Downward expander ratio (1:1 to 1:100; 100 is a gate).
  - ES: Ratio del expansor descendente (1:1 a 1:100; 100 es una puerta).
  - [ ] OK    Fix: 

- **`dynExpRelease`**
  - EN: Expander release time (5 - 2000 ms).
  - ES: Tiempo de liberación del expansor (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynExpScHiCut`**
  - EN: Low-pass the expander's sidechain detector.
  - ES: Filtro paso bajo en el detector de sidechain del expansor.
  - [ ] OK    Fix: 

- **`dynExpScLoCut`**
  - EN: High-pass the expander's sidechain detector.
  - ES: Filtro paso alto en el detector de sidechain del expansor.
  - [ ] OK    Fix: 

- **`dynExpThreshold`**
  - EN: Expander threshold level (-90 to 0 dB).
  - ES: Nivel de umbral del expansor (-90 a 0 dB).
  - [ ] OK    Fix: 

- **`dynLookahead`**
  - EN: Delay the audio so the detector sees a transient first (adds reported latency).
  - ES: Retrasar el audio para que el detector vea antes el transitorio (añade latencia notificada).
  - [ ] OK    Fix: 

- **`dynMakeup`**
  - EN: Makeup gain applied after both stages.
  - ES: Ganancia de compensación aplicada tras ambas etapas.
  - [ ] OK    Fix: 

- **`editOnMap`**
  - EN: Enable editing effect positions from the Map tab.
  - ES: Activar la edición de las posiciones de los efectos desde la pestaña Map.
  - [ ] OK    Fix: 

- **`entry`**
  - EN: This effect is fed by an input, so it is an entry point of its bunch.
  - ES: Este efecto recibe señal de una entrada, por lo que es un punto de entrada de su conjunto.
  - [ ] OK    Fix: 

- **`eqBandReset`**
  - EN: Long-press: reset this band to its default shape, frequency, gain and Q.
  - ES: Pulsación larga: restablecer esta banda a su forma, frecuencia, ganancia y Q por defecto.
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Switch this band on or off. Off keeps the band's settings for when it comes back.
  - ES: Activar o desactivar esta banda. Desactivada conserva los ajustes de la banda para cuando vuelva.
  - [ ] OK    Fix: 

- **`eqBypass`**
  - EN: Bypass this EQ instance.
  - ES: Poner en bypass esta instancia de EQ.
  - [ ] OK    Fix: 

- **`eqDisplay`**
  - EN: Drag a band handle to set its frequency and gain; the wheel sets its Q.
  - ES: Arrastre el tirador de una banda para fijar su frecuencia y ganancia; la rueda ajusta su Q.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long-press: reset every band of this EQ to its default shape, frequency, gain and Q.
  - ES: Pulsación larga: restablecer todas las bandas de este EQ a su forma, frecuencia, ganancia y Q por defecto.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Select the EQ Frequency for Band <Band ID> of this EQ instance.
  - ES: Elegir la frecuencia de EQ de la banda <Band ID> de esta instancia de EQ.
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Select the EQ Gain/Attenuation for Band <Band ID> of this EQ instance.
  - ES: Elegir la ganancia/atenuación de EQ de la banda <Band ID> de esta instancia de EQ.
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Select the EQ Q for Band <Band ID> of this EQ instance.
  - ES: Elegir la Q de EQ de la banda <Band ID> de esta instancia de EQ.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Select the EQ Mode for Band <Band ID> of this EQ instance.
  - ES: Elegir el modo de EQ de la banda <Band ID> de esta instancia de EQ.
  - [ ] OK    Fix: 

- **`eqSlope`**
  - EN: Select the EQ Slope for Band <Band ID> of this EQ instance.
  - ES: Elegir la pendiente de EQ de la banda <Band ID> de esta instancia de EQ.
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export Effects Configuration to file (with file explorer window).
  - ES: Exportar la configuración de efectos a archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`grMeter`**
  - EN: Gain reduction the dynamics module is applying right now.
  - ES: Reducción de ganancia que el módulo de dinámica está aplicando ahora mismo.
  - [ ] OK    Fix: 

- **`groupMute`**
  - EN: Long-press to mute or unmute every member of this link group at once.
  - ES: Pulsación larga para silenciar o reactivar a la vez todos los miembros de este grupo de enlace.
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Effects Configuration from file (with file explorer window).
  - ES: Importar la configuración de efectos desde archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`lfoActive`**
  - EN: Enable or Disable the Periodic Movement of the Effect Return (LFO).
  - ES: Activar o desactivar el movimiento periódico del retorno de efecto (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeX`**
  - EN: Width of Movement in Relation to Base Position of the Effect Return.
  - ES: Anchura del movimiento respecto a la posición base del retorno de efecto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeY`**
  - EN: Depth of Movement in Relation to Base Position of the Effect Return.
  - ES: Profundidad del movimiento respecto a la posición base del retorno de efecto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZ`**
  - EN: Height of Movement in Relation to Base Position of the Effect Return.
  - ES: Altura del movimiento respecto a la posición base del retorno de efecto.
  - [ ] OK    Fix: 

- **`lfoPeriod`**
  - EN: Base Period of the Movement of the Effect Return.
  - ES: Período base del movimiento del retorno de efecto.
  - [ ] OK    Fix: 

- **`lfoPhase`**
  - EN: Phase Offset of the Movement of the Effect Return.
  - ES: Desplazamiento de fase del movimiento del retorno de efecto.
  - [ ] OK    Fix: 

- **`lfoPhaseX`**
  - EN: Phase Offset of the Movement of the Effect Return in Width.
  - ES: Desplazamiento de fase del movimiento del retorno de efecto en anchura.
  - [ ] OK    Fix: 

- **`lfoPhaseY`**
  - EN: Phase Offset of the Movement of the Effect Return in Depth.
  - ES: Desplazamiento de fase del movimiento del retorno de efecto en profundidad.
  - [ ] OK    Fix: 

- **`lfoPhaseZ`**
  - EN: Phase Offset of the Movement of the Effect Return in Height.
  - ES: Desplazamiento de fase del movimiento del retorno de efecto en altura.
  - [ ] OK    Fix: 

- **`lfoRateX`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - ES: Movimiento más rápido o lento respecto al período base, en anchura.
  - [ ] OK    Fix: 

- **`lfoRateY`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - ES: Movimiento más rápido o lento respecto al período base, en profundidad.
  - [ ] OK    Fix: 

- **`lfoRateZ`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - ES: Movimiento más rápido o lento respecto al período base, en altura.
  - [ ] OK    Fix: 

- **`lfoShapeX`**
  - EN: Movement Behaviour of the Effect Return in Width.
  - ES: Comportamiento del movimiento del retorno de efecto en anchura.
  - [ ] OK    Fix: 

- **`lfoShapeY`**
  - EN: Movement Behaviour of the Effect Return in Depth.
  - ES: Comportamiento del movimiento del retorno de efecto en profundidad.
  - [ ] OK    Fix: 

- **`lfoShapeZ`**
  - EN: Movement Behaviour of the Effect Return in Height.
  - ES: Comportamiento del movimiento del retorno de efecto en altura.
  - [ ] OK    Fix: 

- **`linkBadge`**
  - EN: Whether this chain is shared with a link group. Set the group and the link mode on the Channel Parameters tab.
  - ES: Indica si esta cadena se comparte con un grupo de enlace. El grupo y el modo de enlace se definen en la pestaña Channel Parameters.
  - [ ] OK    Fix: 

- **`linkGroup`**
  - EN: Link this effect to a group so module edits propagate to the other members.
  - ES: Enlazar este efecto a un grupo para que las ediciones de módulos se propaguen a los demás miembros.
  - [ ] OK    Fix: 

- **`linkMode`**
  - EN: How this channel takes group edits: off, absolute, or relative.
  - ES: Cómo recibe este canal las ediciones del grupo: desactivado, absoluto o relativo.
  - [ ] OK    Fix: 

- **`loopGuard`**
  - EN: The loop guard has muted this channel's effect-to-effect feed.
  - ES: La protección de bucle ha silenciado la alimentación de efecto a efecto de este canal.
  - [ ] OK    Fix: 

- **`mapVisible`**
  - EN: Show or hide effect return markers on the Map tab.
  - ES: Mostrar u ocultar los marcadores de retorno de efectos en la pestaña Map.
  - [ ] OK    Fix: 

- **`modBypass`**
  - EN: Bypass the chorus / flanger module.
  - ES: Poner en bypass el módulo de chorus / flanger.
  - [ ] OK    Fix: 

- **`modDelay`**
  - EN: Centre delay of the modulated line.
  - ES: Retardo central de la línea modulada.
  - [ ] OK    Fix: 

- **`modDepth`**
  - EN: Modulation depth as a percentage of the centre delay.
  - ES: Profundidad de modulación como porcentaje del retardo central.
  - [ ] OK    Fix: 

- **`modFeedback`**
  - EN: Signed feedback around the modulated line.
  - ES: Realimentación con signo alrededor de la línea modulada.
  - [ ] OK    Fix: 

- **`modLoCut`**
  - EN: High-pass the signal entering the modulated line.
  - ES: Filtro paso alto en la señal que entra en la línea modulada.
  - [ ] OK    Fix: 

- **`modMix`**
  - EN: Dry/wet mix of the chorus / flanger (wet %).
  - ES: Mezcla seco/húmedo del chorus / flanger (% húmedo).
  - [ ] OK    Fix: 

- **`modMode`**
  - EN: Chorus or flanger voicing. Switching sets the Delay to that voicing's starting point: 15 ms for chorus, 2 ms for flanger.
  - ES: Sonoridad de chorus o de flanger. Al cambiarla, Delay se ajusta al punto de partida de esa sonoridad: 15 ms para chorus, 2 ms para flanger.
  - [ ] OK    Fix: 

- **`modPhase`**
  - EN: LFO phase offset for this channel (0 - 360 deg).
  - ES: Desfase del LFO para este canal (0 - 360 grados).
  - [ ] OK    Fix: 

- **`modRate`**
  - EN: LFO rate of the chorus / flanger (0.05 - 10 Hz).
  - ES: Velocidad del LFO del chorus / flanger (0,05 - 10 Hz).
  - [ ] OK    Fix: 

- **`modShape`**
  - EN: LFO waveform of the chorus / flanger.
  - ES: Forma de onda del LFO del chorus / flanger.
  - [ ] OK    Fix: 

- **`modThroughZero`**
  - EN: Delay the dry signal so the modulated line can pass through zero.
  - ES: Retrasar la señal seca para que la línea modulada pueda pasar por cero.
  - [ ] OK    Fix: 

- **`modVoices`**
  - EN: Number of modulated voices (1 - 3).
  - ES: Número de voces moduladas (1 - 3).
  - [ ] OK    Fix: 

- **`mute`**
  - EN: Mute this effect return.
  - ES: Silenciar este retorno de efecto.
  - [ ] OK    Fix: 

- **`name`**
  - EN: Displayed name of this effects channel.
  - ES: Nombre mostrado de este canal de efectos.
  - [ ] OK    Fix: 

- **`otomoAbsRel`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - ES: Elegir coordenadas de desplazamiento relativas o absolutas.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - ES: Modo de coordenadas para destinos AutomOtion: Cartesiano (X/Y/Z), Cilíndrico (r/θ/Z) o Esférico (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurve`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - ES: Curvar la trayectoria a la izquierda (negativo) o a la derecha (positivo) del sentido de movimiento.
  - [ ] OK    Fix: 

- **`otomoDest`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ES: Destino relativo o absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDuration`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - ES: Duración del movimiento en segundos (0,1 s a 1 hora).
  - [ ] OK    Fix: 

- **`otomoPause`**
  - EN: Pause and Resume the Movement.
  - ES: Pausar y reanudar el movimiento.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAll`**
  - EN: Pause or Resume All Active Movements on every effect return.
  - ES: Pausar o reanudar todos los movimientos activos de todos los retornos de efecto.
  - [ ] OK    Fix: 

- **`otomoReset`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - ES: Establecer el nivel de reinicio para el disparo automático.
  - [ ] OK    Fix: 

- **`otomoSpeedProfile`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - ES: Velocidad constante o aceleración y desaceleración graduales al inicio y al final del movimiento.
  - [ ] OK    Fix: 

- **`otomoStart`**
  - EN: Start the Movement Manually. An effect return always comes home: the movement is an offset on the authored position.
  - ES: Iniciar el movimiento manualmente. Un retorno de efecto siempre vuelve a casa: el movimiento es un desplazamiento sobre la posición fijada.
  - [ ] OK    Fix: 

- **`otomoStop`**
  - EN: Stop the Movement.
  - ES: Detener el movimiento.
  - [ ] OK    Fix: 

- **`otomoStopAll`**
  - EN: Stop All Active Movements on every effect return.
  - ES: Detener todos los movimientos activos de todos los retornos de efecto.
  - [ ] OK    Fix: 

- **`otomoThreshold`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - ES: Establecer el umbral para el disparo automático del movimiento.
  - [ ] OK    Fix: 

- **`otomoTrigger`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - ES: Inicio manual del desplazamiento o disparo automático según el nivel de audio.
  - [ ] OK    Fix: 

- **`phaserBypass`**
  - EN: Bypass the phaser module.
  - ES: Poner en bypass el módulo de phaser.
  - [ ] OK    Fix: 

- **`phaserCentre`**
  - EN: Centre frequency of the allpass sweep (100 - 5000 Hz).
  - ES: Frecuencia central del barrido de paso total (100 - 5000 Hz).
  - [ ] OK    Fix: 

- **`phaserDepth`**
  - EN: Sweep depth of the phaser, in octaves.
  - ES: Profundidad de barrido del phaser, en octavas.
  - [ ] OK    Fix: 

- **`phaserFeedback`**
  - EN: Signed feedback around the allpass chain.
  - ES: Realimentación con signo alrededor de la cadena de paso total.
  - [ ] OK    Fix: 

- **`phaserMix`**
  - EN: Dry/wet mix of the phaser (wet %).
  - ES: Mezcla seco/húmedo del phaser (% húmedo).
  - [ ] OK    Fix: 

- **`phaserRate`**
  - EN: LFO rate of the phaser (0.02 - 10 Hz).
  - ES: Velocidad del LFO del phaser (0,02 - 10 Hz).
  - [ ] OK    Fix: 

- **`phaserShape`**
  - EN: LFO waveform of the phaser.
  - ES: Forma de onda del LFO del phaser.
  - [ ] OK    Fix: 

- **`phaserSpread`**
  - EN: Spread of the allpass stages around the centre, in octaves.
  - ES: Dispersión de las etapas de paso total alrededor del centro, en octavas.
  - [ ] OK    Fix: 

- **`phaserStages`**
  - EN: Number of allpass stages (4, 6, 8 or 12).
  - ES: Número de etapas de paso total (4, 6, 8 o 12).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Effects Configuration from backup file (with confirmation).
  - ES: Recargar la configuración de efectos desde archivo de respaldo (con confirmación).
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Effects Configuration from file (with confirmation).
  - ES: Recargar la configuración de efectos desde archivo (con confirmación).
  - [ ] OK    Fix: 

- **`reverbBypass`**
  - EN: Bypass the in-chain reverb module.
  - ES: Poner en bypass el módulo de reverb de la cadena.
  - [ ] OK    Fix: 

- **`reverbCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - ES: Frecuencia de cruce superior para el decaimiento en 3 bandas (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`reverbCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - ES: Frecuencia de cruce inferior para el decaimiento en 3 bandas (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`reverbDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 1).
  - ES: Cantidad de difusión que controla la densidad de ecos (0 - 1).
  - [ ] OK    Fix: 

- **`reverbERLevel`**
  - EN: Level of the early reflections (-30 to +6 dB against the dry).
  - ES: Nivel de las reflexiones tempranas (-30 a +6 dB respecto al seco).
  - [ ] OK    Fix: 

- **`reverbERProfile`**
  - EN: Early reflections in front of the reverb: Off, Room, Chamber, Hall or Cathedral.
  - ES: Reflexiones tempranas delante de la reverb: Off, Room, Chamber, Hall o Cathedral.
  - [ ] OK    Fix: 

- **`reverbMix`**
  - EN: Dry/wet mix of the reverb module (wet %).
  - ES: Mezcla seco/húmedo del módulo de reverb (% húmedo).
  - [ ] OK    Fix: 

- **`reverbModDepth`**
  - EN: Depth of the modulation inside the reverb tank (0 - 100 %).
  - ES: Profundidad de la modulación dentro del tanque de la reverb (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbModRate`**
  - EN: Speed of the modulation inside the reverb tank (0.05 - 5 Hz).
  - ES: Velocidad de la modulación dentro del tanque de la reverb (0,05 - 5 Hz).
  - [ ] OK    Fix: 

- **`reverbModel`**
  - EN: Select the reverb algorithm behind this module: FDN, Plate, Modulated Hall or Shimmer.
  - ES: Elegir el algoritmo de reverb de este módulo: FDN, Plate, Modulated Hall o Shimmer.
  - [ ] OK    Fix: 

- **`reverbPredelay`**
  - EN: Predelay before the reverb module's tail (0 - 250 ms).
  - ES: Predelay antes de la cola del módulo de reverb (0 - 250 ms).
  - [ ] OK    Fix: 

- **`reverbRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - ES: Tiempo de decaimiento de la reverb RT60 (0,2 - 8,0 segundos).
  - [ ] OK    Fix: 

- **`reverbRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - ES: Multiplicador de RT60 en altas frecuencias (0,1 - 9,0x).
  - [ ] OK    Fix: 

- **`reverbRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - ES: Multiplicador de RT60 en bajas frecuencias (0,1 - 9,0x).
  - [ ] OK    Fix: 

- **`reverbShimmerAmount`**
  - EN: How much of the tail is pitch-shifted (0 - 100 %).
  - ES: Cuánta parte de la cola se transpone (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbShimmerPitch`**
  - EN: The interval the shimmer climbs by on every pass through the tank.
  - ES: Intervalo en el que el shimmer asciende en cada paso por el tanque.
  - [ ] OK    Fix: 

- **`reverbSize`**
  - EN: Room size multiplier of the reverb module (0.5 - 2.0x).
  - ES: Multiplicador del tamaño de sala del módulo de reverb (0,5 - 2,0x).
  - [ ] OK    Fix: 

- **`reverbTone`**
  - EN: Low-pass the reverb tail (1 - 20 kHz).
  - ES: Filtro paso bajo de la cola de la reverb (1 - 20 kHz).
  - [ ] OK    Fix: 

- **`reverbType`**
  - EN: Reverb preset: sets the model, the reflections and the room in one go. Editing any of them afterwards makes it Custom.
  - ES: Preset de reverb: fija de una vez el modelo, las reflexiones y la sala. Al editar cualquiera de ellos después pasa a Custom.
  - [ ] OK    Fix: 

- **`settingsFeedDevice`**
  - EN: Compute device used for the effects feed stage. Applies at the next Processing start.
  - ES: Dispositivo de cálculo usado para la etapa de alimentación de efectos. Se aplica en el siguiente arranque del Processing.
  - [ ] OK    Fix: 

- **`settingsFxFeed`**
  - EN: Feed effects from each other geometrically, or through the matrix alone (no geometric delay or attenuation).
  - ES: Alimentar los efectos entre sí geométricamente, o solo a través de la matriz (sin retardo ni atenuación geométricos).
  - [ ] OK    Fix: 

- **`settingsLinkMode`**
  - EN: The link mode a NEW effects channel is stamped with (off, absolute or relative). Existing channels keep their own.
  - ES: Modo de enlace con el que se crea un canal de efectos NUEVO (desactivado, absoluto o relativo). Los canales existentes conservan el suyo.
  - [ ] OK    Fix: 

- **`settingsLinkNames`**
  - EN: Names of the eight effect link groups. Shown on the Channel Parameters combo, the Chain badge and the sends matrix.
  - ES: Nombres de los ocho grupos de enlace de efectos. Se muestran en el combo de Channel Parameters, en la insignia de la cadena y en la matriz de envíos.
  - [ ] OK    Fix: 

- **`settingsLoopGuard`**
  - EN: Automatically mute an effect-to-effect feed that is running away. The one setting here that applies live.
  - ES: Silenciar automáticamente una alimentación de efecto a efecto que se dispara. El único ajuste de aquí que se aplica en directo.
  - [ ] OK    Fix: 

- **`settingsLoopGuardCeiling`**
  - EN: Peak level at which the loop guard trips (dBFS). Applies at the next Processing start.
  - ES: Nivel de pico al que salta la protección de bucle (dBFS). Se aplica en el siguiente arranque del Processing.
  - [ ] OK    Fix: 

- **`settingsMaxDelay`**
  - EN: Longest delay any effects channel may buffer, in seconds; sizes every delay module. Applies at the next Processing start.
  - ES: Retardo más largo que puede almacenar cualquier canal de efectos, en segundos; dimensiona todos los módulos de retardo. Se aplica en el siguiente arranque del Processing.
  - [ ] OK    Fix: 

- **`settingsRelayout`**
  - EN: Long-press to put every effect return back on the default ring around the stage. Once a return has been moved by hand, adding or removing effect channels leaves the positions alone; this also makes them follow the channel count again.
  - ES: Pulsación larga para devolver todos los retornos de efectos al anillo por defecto alrededor del escenario. En cuanto se ha movido un retorno a mano, añadir o quitar canales de efecto ya no toca las posiciones; esto hace que vuelvan a seguir el número de canales.
  - [ ] OK    Fix: 

- **`settingsReturnCushion`**
  - EN: Blocks of cushion on the effect return rings (Auto = the ledger decides). Applies at the next Processing start.
  - ES: Bloques de colchón en los anillos de retorno de efectos (Auto = decide el registro). Se aplica en el siguiente arranque del Processing.
  - [ ] OK    Fix: 

- **`settingsWorkerThreads`**
  - EN: Number of effects worker threads (-1 = automatic, the reverb-feed rule). Applies at the next Processing start.
  - ES: Número de hilos de trabajo de efectos (-1 = automático, la regla de la alimentación de reverb). Se aplica en el siguiente arranque del Processing.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Long-press to solo this effect return.
  - ES: Pulsación larga para poner en solo este retorno de efecto.
  - [ ] OK    Fix: 

- **`soloEffects`**
  - EN: Long-press to solo the effect returns: the direct signal is muted.
  - ES: Pulsación larga para poner en solo los retornos de efectos: la señal directa se silencia.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Effects Configuration to file (overwrite with confirmation).
  - ES: Guardar la configuración de efectos en archivo (sobrescribir con confirmación).
  - [ ] OK    Fix: 

- **`tapLevel`**
  - EN: This tap's level.
  - ES: Nivel de este tap.
  - [ ] OK    Fix: 

- **`tapTime`**
  - EN: This tap's delay time. In Pattern mode the pattern sets it and the slider follows; moving it switches to Manual, starting every tap from the pattern's times.
  - ES: Tiempo de retardo de este tap. En modo Pattern lo fija el patrón y el deslizador lo sigue; moverlo pasa a Manual, con cada tap partiendo de los tiempos del patrón.
  - [ ] OK    Fix: 

- **`tremBypass`**
  - EN: Bypass the tremolo module.
  - ES: Poner en bypass el módulo de trémolo.
  - [ ] OK    Fix: 

- **`tremDepth`**
  - EN: Tremolo depth in dB (0 - 60 dB).
  - ES: Profundidad del trémolo en dB (0 - 60 dB).
  - [ ] OK    Fix: 

- **`tremMix`**
  - EN: Dry/wet mix of the tremolo (wet %).
  - ES: Mezcla seco/húmedo del trémolo (% húmedo).
  - [ ] OK    Fix: 

- **`tremRate`**
  - EN: Tremolo rate (0.05 - 20 Hz).
  - ES: Velocidad del trémolo (0,05 - 20 Hz).
  - [ ] OK    Fix: 

- **`tremShape`**
  - EN: Blend the tremolo LFO from sine (0) to triangle (1).
  - ES: Mezcla del LFO del trémolo de seno (0) a triángulo (1).
  - [ ] OK    Fix: 

## `effects.labels`

- **`returnsHome`**
  - EN: An effect return always comes home: the movement travels as an offset, and the position you set is never overwritten.
  - ES: Un retorno de efecto siempre vuelve a casa: el movimiento viaja como un desplazamiento y la posición que fije nunca se sobrescribe.
  - [ ] OK    Fix: 

## `effects.messages`

- **`assignedGroup`**
  - EN: Effect {channel} assigned to {group}
  - ES: Efecto {channel} asignado a {group}
  - [ ] OK    Fix: 

- **`cleared`**
  - EN: Effect chain cleared.
  - ES: Cadena de efectos vaciada.
  - [ ] OK    Fix: 

- **`clearedAll`**
  - EN: Every effect chain cleared.
  - ES: Todas las cadenas de efectos vaciadas.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Effects configuration loaded.
  - ES: Configuración de efectos cargada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Effects configuration saved.
  - ES: Configuración de efectos guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ES: Error: {error}
  - [ ] OK    Fix: 

- **`groupMuteNeedsGroup`**
  - EN: This effect is not in a link group, so there is no group to mute.
  - ES: Este efecto no está en un grupo de enlace, así que no hay grupo que silenciar.
  - [ ] OK    Fix: 

- **`relayoutDone`**
  - EN: Every effect return is back on the default ring.
  - ES: Todos los retornos de efectos se han vuelto a disponer en el anillo por defecto.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Select a project folder first.
  - ES: Seleccione primero una carpeta de proyecto.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Effect {channel} removed from its link group
  - ES: Efecto {channel} retirado de su grupo de enlace
  - [ ] OK    Fix: 

## `effects.sends`

- **`announce.forbidden`**
  - EN: an effect cannot feed itself
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.into`**
  - EN: into effect
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.off`**
  - EN: off
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.on`**
  - EN: on
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fieldClosed`**
  - EN: The channels of the matrix have changed: the level being typed was not applied.
  - ES: Los canales de la matriz han cambiado: el nivel que se estaba escribiendo no se aplicó.
  - [ ] OK    Fix: 

- **`gesture.level`**
  - EN: Effect Send Level
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.toggle`**
  - EN: Effect Send Switch
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: Click a cell to switch a send; drag up or down to set its level (Shift = fine), or right-click to type it in dB. With the arrow keys: Enter or Space switches, + and - move the level. Rows: every input, then every effect return. Columns: every effect. The hatched diagonal is an effect feeding itself, which is refused.
  - ES: Clic en una celda para activar un envío; arrastre arriba o abajo para fijar su nivel (Shift = fino), o haga clic derecho para escribirlo en dB. Con las flechas del teclado: Intro o Espacio activa o corta, + y - mueven el nivel. Filas: cada entrada y luego cada retorno de efecto. Columnas: cada efecto. La diagonal rayada es un efecto alimentándose a sí mismo, lo cual se rechaza.
  - [ ] OK    Fix: 

## `effects.settings`

- **`note`**
  - EN: Everything here except the Loop guard switch applies at the next Processing start: the engine reads these settings when it prepares.
  - ES: Todo lo de aquí, salvo el interruptor de Loop guard, se aplica en el siguiente arranque del Processing: el motor lee estos ajustes al prepararse.
  - [ ] OK    Fix: 

## `eq.status`

- **`off`**
  - EN: EQ OFF
  - ES: EQ DESACTIVADO
  - [ ] OK    Fix: 

- **`on`**
  - EN: EQ ON
  - ES: EQ ACTIVADO
  - [ ] OK    Fix: 

## `fileManager.dialogs`

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - ES: Seleccionar carpeta de proyecto
  - [ ] OK    Fix: 

## `fileManager.errors`

- **`backupFailed`**
  - EN: Could not back up {file} into {folder}, so it was not saved: the file on disk is unchanged.
  - ES: No se pudo hacer una copia de seguridad de {file} en {folder}, así que no se guardó: el archivo en disco no ha cambiado.
  - [ ] OK    Fix: 

- **`backupNotFound`**
  - EN: Backup not found
  - ES: Copia de seguridad no encontrada
  - [ ] OK    Fix: 

- **`channelListMismatchNotConfirmed`**
  - EN: Load refused: the channel list in {path} differs from this session and the load was not confirmed.
  - ES: Carga rechazada: la lista de canales de {path} difiere de esta sesión y la carga no fue confirmada.
  - [ ] OK    Fix: 

- **`configStateInvalid`**
  - EN: Config state is invalid
  - ES: Estado de configuración no válido
  - [ ] OK    Fix: 

- **`failedApply`**
  - EN: Failed to apply: {sections}
  - ES: No se pudo aplicar: {sections}
  - [ ] OK    Fix: 

- **`failedCreateFolder`**
  - EN: Failed to create project folder: {path}
  - ES: No se pudo crear la carpeta de proyecto: {path}
  - [ ] OK    Fix: 

- **`failedCreateValueTree`**
  - EN: Failed to create ValueTree from XML: {path}
  - ES: No se pudo crear el ValueTree desde XML: {path}
  - [ ] OK    Fix: 

- **`failedCreateXML`**
  - EN: Failed to create XML from state
  - ES: No se pudo crear el XML a partir del estado
  - [ ] OK    Fix: 

- **`failedParseXML`**
  - EN: Failed to parse XML file: {path}
  - ES: No se pudo analizar el archivo XML: {path}
  - [ ] OK    Fix: 

- **`failedWriteFile`**
  - EN: Failed to write file: {path}. The file on disk is unchanged.
  - ES: No se pudo escribir el archivo: {path}. El archivo en disco no ha cambiado.
  - [ ] OK    Fix: 

- **`fileNotFound`**
  - EN: File not found: {path}
  - ES: Archivo no encontrado: {path}
  - [ ] OK    Fix: 

- **`invalidConfigStructure`**
  - EN: Invalid configuration file structure
  - ES: Estructura de archivo de configuración no válida
  - [ ] OK    Fix: 

- **`noEffectDataInFile`**
  - EN: No effects data found in file
  - ES: No se encontraron datos de efectos en el archivo
  - [ ] OK    Fix: 

- **`noInputDataInFile`**
  - EN: No input data found in file
  - ES: No se encontraron datos de entrada en el archivo
  - [ ] OK    Fix: 

- **`noInputDataInSnapshot`**
  - EN: No input data in snapshot
  - ES: No hay datos de entrada en el snapshot
  - [ ] OK    Fix: 

- **`noLFOPresetDataInFile`**
  - EN: No LFO preset data found in file
  - ES: No se encontraron datos de preset LFO en el archivo
  - [ ] OK    Fix: 

- **`noNetworkDataInFile`**
  - EN: No network data found in file
  - ES: No se encontraron datos de red en el archivo
  - [ ] OK    Fix: 

- **`noNetworkSections`**
  - EN: No network sections found in file
  - ES: No se encontraron secciones de red en el archivo
  - [ ] OK    Fix: 

- **`noOutputDataInFile`**
  - EN: No output data found in file
  - ES: No se encontraron datos de salida en el archivo
  - [ ] OK    Fix: 

- **`noProjectFolder`**
  - EN: No project folder specified
  - ES: No se ha especificado ninguna carpeta de proyecto
  - [ ] OK    Fix: 

- **`noReverbDataInFile`**
  - EN: No reverb data found in file
  - ES: No se encontraron datos de reverberación en el archivo
  - [ ] OK    Fix: 

- **`noScopeDataInTemplate`**
  - EN: No scope data found in template file
  - ES: No se encontraron datos de alcance en el archivo de plantilla
  - [ ] OK    Fix: 

- **`noSystemDataInFile`**
  - EN: No valid system data found in file: {path}
  - ES: No se encontraron datos de sistema válidos en el archivo: {path}
  - [ ] OK    Fix: 

- **`noValidProjectFolder`**
  - EN: No valid project folder
  - ES: No hay una carpeta de proyecto válida
  - [ ] OK    Fix: 

- **`prefixEffects`**
  - EN: Effects: 
  - ES: Efectos: 
  - [ ] OK    Fix: 

- **`prefixInputs`**
  - EN: Inputs: 
  - ES: Entradas: 
  - [ ] OK    Fix: 

- **`prefixNetwork`**
  - EN: Network: 
  - ES: Red: 
  - [ ] OK    Fix: 

- **`prefixOutputs`**
  - EN: Outputs: 
  - ES: Salidas: 
  - [ ] OK    Fix: 

- **`prefixReverbs`**
  - EN: Reverbs: 
  - ES: Reverberaciones: 
  - [ ] OK    Fix: 

- **`prefixSystem`**
  - EN: System: 
  - ES: Sistema: 
  - [ ] OK    Fix: 

- **`reservedSnapshotName`**
  - EN: Not a usable snapshot name: {name}. Windows reserves it for a device (CON, PRN, AUX, NUL, COM1-9, LPT1-9), or it holds one of < > " | ? * or a control character.
  - ES: Nombre de snapshot no utilizable: {name}. Windows lo reserva para un dispositivo (CON, PRN, AUX, NUL, COM1-9, LPT1-9), o contiene alguno de < > " | ? * o un carácter de control.
  - [ ] OK    Fix: 

- **`snapshotDoesNotExist`**
  - EN: Snapshot does not exist
  - ES: El snapshot no existe
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot not found
  - ES: Snapshot no encontrado
  - [ ] OK    Fix: 

- **`snapshotNotFoundNamed`**
  - EN: Snapshot not found: {name}
  - ES: Snapshot no encontrado: {name}
  - [ ] OK    Fix: 

- **`unusableSnapshotName`**
  - EN: Not a usable snapshot name: {name}. A name cannot contain /, \ or :
  - ES: Nombre de snapshot no válido: {name}. Un nombre no puede contener /, \ ni :
  - [ ] OK    Fix: 

## `fileManager.warnings`

- **`listsDiffer`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check their hardware patch, then store the complete config.
  - ES: system.xml y {file} tienen listas de canales distintas ({channels}). El espectáculo los tiene todos: compruebe su patch de hardware y después guarde la configuración completa.
  - [ ] OK    Fix: 

- **`listsDifferNoPatch`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check them, then store the complete config.
  - ES: system.xml y {file} tienen listas de canales distintas ({channels}). El espectáculo los tiene todos: compruébelos y después guarde la configuración completa.
  - [ ] OK    Fix: 

- **`noLastShow`**
  - EN: No show is opened: there is no last show to open.
  - ES: No se abre ningún espectáculo: no hay un último espectáculo que abrir.
  - [ ] OK    Fix: 

- **`noShowAt`**
  - EN: No show is opened: there is none at {path}
  - ES: No se abre ningún espectáculo: no hay ninguno en {path}
  - [ ] OK    Fix: 

- **`notOpened`**
  - EN: (not opened)
  - ES: (sin abrir)
  - [ ] OK    Fix: 

## `headTrackerSetup`

- **`checkingDongle`**
  - EN: Written. Waiting for the dongle to answer...
  - ES: Escrito. Esperando la respuesta del dongle...
  - [ ] OK    Fix: 

- **`checkingUnit`**
  - EN: Written. Waiting for the dongle to hear the head unit...
  - ES: Escrito. Esperando a que el dongle oiga la unidad de cabeza...
  - [ ] OK    Fix: 

- **`dongleCurrent`**
  - EN: Dongle: firmware {version}
  - ES: Dongle: firmware {version}
  - [ ] OK    Fix: 

- **`dongleIncompatible`**
  - EN: The connected dongle does not work with this app. Set it up again.
  - ES: El dongle conectado no funciona con esta aplicación. Vuelva a prepararlo.
  - [ ] OK    Fix: 

- **`dongleOther`**
  - EN: Dongle: firmware {version}. This app brings {wanted}: set the dongle up again, and all head units too.
  - ES: Dongle: firmware {version}. Esta aplicación incluye {wanted}: vuelva a preparar el dongle y todas las unidades de cabeza.
  - [ ] OK    Fix: 

- **`dongleSilent`**
  - EN: The firmware is written, but the dongle does not answer. Disconnect it, connect it again, and close other programs that use it.
  - ES: El firmware está escrito, pero el dongle no responde. Desconéctelo, vuelva a conectarlo y cierre otros programas que lo usen.
  - [ ] OK    Fix: 

- **`dongleWorks`**
  - EN: The dongle works, with firmware {version}. Label it, because all boards look the same. Now set up the head units.
  - ES: El dongle funciona, con el firmware {version}. Etiquételo, porque todas las placas son iguales. Ahora prepare las unidades de cabeza.
  - [ ] OK    Fix: 

- **`found`**
  - EN: Board found on {drive}. What should it be?
  - ES: Placa encontrada en {drive}. ¿Qué debe ser?
  - [ ] OK    Fix: 

- **`foundNoSensor`**
  - EN: Board found on {drive}. It has no motion sensor, so it can only be a dongle.
  - ES: Placa encontrada en {drive}. No tiene sensor de movimiento, así que solo puede ser un dongle.
  - [ ] OK    Fix: 

- **`intro`**
  - EN: Makes a Seeed XIAO nRF52840 Sense into the dongle, which stays on the computer, or into a head unit. Connect one board by USB and press its reset button (RST) twice quickly.
  - ES: Convierte una Seeed XIAO nRF52840 Sense en el dongle, que se queda en el ordenador, o en una unidad de cabeza. Conecte una placa por USB y pulse dos veces rápidamente su botón de reinicio (RST).
  - [ ] OK    Fix: 

- **`noDongle`**
  - EN: No dongle connected.
  - ES: Ningún dongle conectado.
  - [ ] OK    Fix: 

- **`noDrive`**
  - EN: If no board is found, try another USB cable: many only carry power.
  - ES: Si no se encuentra ninguna placa, pruebe otro cable USB: muchos solo llevan corriente.
  - [ ] OK    Fix: 

- **`noUnits`**
  - EN: No head unit is heard. One with other firmware may not be: set it up again.
  - ES: No se oye ninguna unidad de cabeza. Puede que una con otro firmware no se oiga: vuelva a prepararla.
  - [ ] OK    Fix: 

- **`notChecked`**
  - EN: The firmware is written, but could not be checked: no dongle was connected. With one, the head unit appears below.
  - ES: El firmware está escrito, pero no se ha podido comprobar: no había ningún dongle conectado. Con uno, la unidad de cabeza aparece abajo.
  - [ ] OK    Fix: 

- **`otherBoard`**
  - EN: The board on {drive} is not a XIAO nRF52840 ({board}).
  - ES: La placa en {drive} no es una XIAO nRF52840 ({board}).
  - [ ] OK    Fix: 

- **`otherDongle`**
  - EN: The firmware is written, but the dongle that answers has firmware {version}. Is another dongle connected?
  - ES: El firmware está escrito, pero el dongle que responde tiene el firmware {version}. ¿Hay otro dongle conectado?
  - [ ] OK    Fix: 

- **`receiverOff`**
  - EN: USB head trackers are switched off in the settings file (headtrackUsbEnabled).
  - ES: Los head trackers USB están desactivados en el archivo de ajustes (headtrackUsbEnabled).
  - [ ] OK    Fix: 

- **`several`**
  - EN: More than one board is in setup mode. Leave only one connected.
  - ES: Hay más de una placa en modo de preparación. Deje conectada solo una.
  - [ ] OK    Fix: 

- **`unitSilent`**
  - EN: The firmware is written, but the dongle does not hear the head unit. Keep it powered and near the dongle, and try again.
  - ES: El firmware está escrito, pero el dongle no oye la unidad de cabeza. Manténgala encendida y cerca del dongle, y vuelva a intentarlo.
  - [ ] OK    Fix: 

- **`unitSilentOldDongle`**
  - EN: The firmware is written, but the dongle has firmware {version} and may not hear the head unit. Set up the dongle with {wanted} too.
  - ES: El firmware está escrito, pero el dongle tiene el firmware {version} y puede que no oiga la unidad de cabeza. Prepare también el dongle con {wanted}.
  - [ ] OK    Fix: 

- **`unitWorks`**
  - EN: Head unit {unit} works, with firmware {version}. Label it with this name: it is now in the Head Tracking list.
  - ES: La unidad de cabeza {unit} funciona, con el firmware {version}. Etiquétela con este nombre: ya está en la lista Head Tracking.
  - [ ] OK    Fix: 

- **`unitsHeard`**
  - EN: Head units heard: {units}
  - ES: Unidades de cabeza que se oyen: {units}
  - [ ] OK    Fix: 

- **`versionNote`**
  - EN: This app brings firmware {version}. Set up the dongle and all head units with it: boards with different firmware may not hear each other.
  - ES: Esta aplicación incluye el firmware {version}. Prepare con él el dongle y todas las unidades de cabeza: las placas con firmware distinto pueden no oírse entre sí.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for a board in setup mode...
  - ES: Esperando una placa en modo de preparación...
  - [ ] OK    Fix: 

- **`writeFailed`**
  - EN: The firmware could not be written ({reason}). Press the board's reset button twice quickly and try again.
  - ES: No se ha podido escribir el firmware ({reason}). Pulse dos veces rápidamente el botón de reinicio de la placa y vuelva a intentarlo.
  - [ ] OK    Fix: 

- **`writing`**
  - EN: Writing the firmware. Leave the board connected...
  - ES: Escribiendo el firmware. Deje la placa conectada...
  - [ ] OK    Fix: 

## `help.admOsc`

- **`body`**
  - EN: ADM-OSC is a protocol aiming to improve interoperability for spatial sound. It sends Cartesian positions (X, Y, Z) or polar values (AED for Azimuth, Elevation, Distance) from the console or from a DAW's automation curves.\nData is sent normalised:\n- between -1.0 and 1.0 for X, Y and Z;\n- between 0.0 to 1.0 for distance,\n- between -180° to 180° for Azimuth\n- between -90° to 90° for elevation.\nThe origin point can be moved and the mapping can also be adjusted in different segments for the inner and outer parts of the stage.\nWhen dragging the handles on the graphs, holding the shift key will apply symmetrical adjustments on the opposite side.
  - ES: Mapeos ADM-OSC\n\nADM-OSC es un protocolo que busca mejorar la interoperabilidad del sonido espacial. Envía posiciones cartesianas (X, Y, Z) o valores polares (AED para Azimut, Elevación, Distancia) desde la consola o las curvas de automatización de un DAW.\nLos datos se envían normalizados:\n- entre -1.0 y 1.0 para X, Y y Z;\n- entre 0.0 y 1.0 para distancia,\n- entre -180° y 180° para Azimut\n- entre -90° y 90° para elevación.\nEl punto de origen puede moverse y el mapeo también puede ajustarse en diferentes segmentos para las partes interior y exterior del escenario.\nAl arrastrar los controles en los gráficos, mantener la tecla Mayús aplica ajustes simétricos en el lado opuesto.
  - [ ] OK    Fix: 

- **`title`**
  - EN: ADM-OSC Mappings
  - ES: ADM-OSC Mappings
  - [ ] OK    Fix: 

## `help.automOtion`

- **`body`**
  - EN: One time movement can also be programmed and triggered manually or triggered by sound level.\nThe coordinates are either relative from the start position or absolute relative to the origin point.\nThe input can either stay at the end position or revert to the starting position.\nInput position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.\nFor audio level triggering select the sound level above which the movement will start. When the sound drops below the reset level the movement will be rearmed, ready to be triggered again. New movement automation will not be possible while the input is moving.
  - ES: Movimientos únicos pueden programarse y dispararse manualmente o por nivel de sonido.\nLas coordenadas son relativas desde la posición inicial o absolutas respecto al punto de origen.\nLa entrada puede quedarse en la posición final o volver a la posición inicial.\nLa posición no puede cambiarse durante el movimiento, pero la interacción cambiará el desplazamiento de posición.\nPara disparo por nivel de audio, seleccione el umbral. Cuando el sonido baje del nivel de reinicio, el movimiento se rearmará.
  - [ ] OK    Fix: 

- **`title`**
  - EN: AutomOtion
  - ES: AutomOtion
  - [ ] OK    Fix: 

## `help.binaural`

- **`body`**
  - EN: The Binaural renderer is used for:\n- listening to a rough spatial mix on headphones,\n- creating a mix for stereo output,\n- listening to a single soloed track through the spatial processing.\nThis may take the place of your master mix if it's only feeding headphones and media mix.\n\nRender Mode selects the algorithm: ORTF (legacy) emulates a virtual microphone pair; Structural HRTF is a parametric head model (adjust Head Radius to your head); SOFA file renders measured HRTFs — the built-in SADIE II KU100 set or your own SOFA files imported into the project.\n\nOrbit and Head Yaw are two different things, and it matters. Orbit is WHERE YOU SIT: it moves the listener around a circle of Listener Distance about the stage origin, always facing the origin. It does not turn your head — it walks you around the room, so every source changes distance and gets louder or quieter. Head Yaw turns you on the spot from that seat. The Map shows the listener as a head glyph so you can see which one you moved.\n\nHead Tracking rotates the scene with your head so it stays anchored to the stage. Select Webcam (camera-based, no extra hardware) or, when a USB receiver is connected, a head tracker itself — every tracker in range appears as its own entry. Look at the stage center and press Set Zero to calibrate; the Head Yaw dial and the live readout below the selector both follow the tracker. Yaw is measured from your seat, so zero always means facing the origin and changing Orbit re-aims the tracker's zero with you. Manual orientation uses the yaw/pitch/roll values from the Listener Geometry panel (head glyph button) instead.\n\nIn the HRTF modes the spatialised reverb is also rendered at the node positions (studio preview only, balanced by the reverb level); the listener placement (orbit, sideways offset, ear height) lives in the Listener Geometry panel. Note ORTF (legacy) ignores the sideways offset and ear height and always uses 1.5 m, so switching between it and an HRTF mode can move the listener. Delay and level settings allow you to eventually match the sound at the FOH position.
  - ES: Renderizador Binaural\n\nEl Binaural Renderer se utiliza para:\n- escuchar una mezcla espacial aproximada con auriculares,\n- crear una mezcla para salida estéreo,\n- escuchar una pista en solo a través del procesamiento espacial.\nPuede sustituir su mezcla master si solo alimenta auriculares y mezcla de medios.\nLa posición de escucha puede ajustarse en profundidad desde el punto de origen y en orientación. Los ajustes de retardo y nivel permiten igualar el sonido en la posición FOH.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Binaural Renderer
  - ES: Binaural Renderer
  - [ ] OK    Fix: 

## `help.clusters`

- **`body`**
  - EN: Clusters are groups of inputs that can be manipulated and animated as a whole.\nEach input can only be part of one cluster.\nEach cluster can only have one input with tracking fully enabled. Then this input will become the reference points for the cluster.\nIf no input with tracking is part of the cluster then there are two modes for the reference point of the cluster. Either the first input assigned in the list becomes the reference or the barycentre, in other words the center of gravity or the middle of the shape formed by the assigned inputs.\nAll inputs of the clusters can be moved by dragging the reference point. The individual inputs (other than a first input that would be a reference point) can still be adjusted individually. Dragging an input with tracking activated that is also a reference point for a cluster will affect its position offset and the position of the other inputs of the cluster normally.\nAll inputs in a cluster can be rotated or scaled around the reference point.\nAll clusters can be assigned an animation via an LFO. The positions X, Y and Z, the rotation and scale of the cluster can be controlled. The LFO has a period and a phase setting. Each individual parameter has shape, amplitude, rate and phase. The LFO settings can be assigned to pads for a quick recall. A right click will store the LFO parameters to a pad. Double clicking the top of the pad will allow to edit the name of the preset. Clicking or tapping a pad will recall the settings whether the LFO is running or not, but it will not start it if is isn't. A double click/tap will load and start the LFO.\nAll input clusters share the same set of LFO presets.
  - ES: Los clusters son grupos de entradas que pueden manipularse y animarse como un conjunto.\nCada entrada solo puede pertenecer a un cluster.\nCada cluster solo puede tener una entrada con tracking completamente habilitado, que se convierte en el punto de referencia.\nSi no hay entrada con tracking, hay dos modos de referencia: la primera entrada asignada o el baricentro de las entradas asignadas.\nTodas las entradas pueden moverse arrastrando el punto de referencia. Las entradas individuales pueden ajustarse por separado. Arrastrar una entrada con tracking activado que también es punto de referencia afectará su desplazamiento de posición y la posición de las otras entradas del cluster normalmente.\nTodas las entradas de un cluster pueden rotarse o escalarse alrededor del punto de referencia.\nTodos los clusters pueden recibir una animación via LFO. Las posiciones X, Y, Z, la rotación y la escala pueden controlarse. Los ajustes LFO pueden asignarse a pads. Un clic derecho almacenará los parámetros LFO en un pad. Doble clic en la parte superior del pad permite editar el nombre del preset. Un clic o toque recuerda los ajustes esté o no el LFO en marcha, pero no lo iniciará. Un doble clic/toque cargará e iniciará el LFO.\nTodos los clusters comparten el mismo conjunto de presets LFO.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Clusters
  - ES: Clusters
  - [ ] OK    Fix: 

## `help.diagnostics`

- **`body`**
  - EN: The diagnostic tools are hidden by default: long-press the Diagnostics button below to show or hide them. They appear automatically when the previous session did not shut down cleanly.\nTo send feedback or report a problem, click Report Issue: it opens the project's GitHub issue tracker in your browser. Describe what happened, what you expected and the steps to reproduce it, then attach the exported diagnostic data.\nExport Logs copies the useful data to a WFS-DIY-logs folder at the location you choose: the logs of the current and up to five previous sessions, plus the application settings file. Attach this folder (or a zip of it) to your report.\nThe session logs contain start-up information (application version, operating system, CPU, channel counts), project loading, network activity and errors. No audio is ever recorded.\nOpen Log Folder shows the raw session logs on disk (the WFS-DIY/logs folder in the user application data directory), useful to find a specific session.\nCopy System Info puts a short summary on the clipboard — application version, operating system, CPU and the current audio device with its sample rate and buffer size — ready to paste into an issue.
  - ES: Las herramientas de diagnóstico están ocultas por defecto: una pulsación larga sobre el botón Diagnostics las muestra u oculta. Aparecen automáticamente si la sesión anterior no se cerró correctamente.\nPara enviar comentarios o informar de un problema, haga clic en «Reportar problema» (Report Issue): se abre el gestor de incidencias de GitHub del proyecto en su navegador. Describa qué ocurrió, qué esperaba y los pasos para reproducirlo, y adjunte los datos de diagnóstico exportados.\n«Exportar registros» (Export Logs) copia los datos útiles en una carpeta WFS-DIY-logs en la ubicación que elija: los registros de la sesión actual y de hasta cinco sesiones anteriores, más el archivo de ajustes de la aplicación. Adjunte esta carpeta (o un zip de ella) a su informe.\nLos registros de sesión contienen información de arranque (versión de la aplicación, sistema operativo, CPU, número de canales), la carga de proyectos, la actividad de red y los errores. Nunca se graba audio.\n«Abrir carpeta de registros» (Open Log Folder) muestra los registros en bruto en el disco (carpeta WFS-DIY/logs de los datos de aplicación del usuario), útil para localizar una sesión concreta.\n«Copiar info del sistema» (Copy System Info) coloca un breve resumen en el portapapeles — versión de la aplicación, sistema operativo, CPU y el dispositivo de audio actual con su frecuencia de muestreo y tamaño de búfer — listo para pegar en una incidencia.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Diagnostics & Feedback
  - ES: Diagnóstico y comentarios
  - [ ] OK    Fix: 

## `help.effects`

- **`body`**
  - EN: An effects channel is a chain of eleven modules (distortion, two EQs, two dynamics, chorus/flanger, phaser, tremolo, reverb, multitap delay, bitcrusher) fed by inputs and by other effects through the sends matrix. Its output is a RETURN placed on the stage like an input: it renders through the WFS arrays from its own position, with the same feed orientation, attenuation law and mutes an input has.\nThe header mirrors the Reverb tab: channel selector, name, map visibility, Edit on Map, Solo Effects, Mute, Solo and the emergency Clear (long-press; hold Ctrl to clear every chain). The three dots are the engine's word on this channel: loop guard tripped, part of a feedback cycle, fed by an input (the entry point of its bunch).\nLink groups are not like reverbs, which are one system: a channel in a group shares its chain (order, bypasses, module parameters) with the other members by each member's link mode - Absolute copies, Relative keeps the offset, Off receives nothing - while its movements, sends, mutes and position never propagate. Ctrl-drag any control to edit this channel alone. Mute Group mutes every member once and leaves each independently editable.
  - ES: Un canal de efectos es una cadena de once módulos (distorsión, dos EQ, dos dinámicas, chorus/flanger, phaser, trémolo, reverberación, delay multitap, bitcrusher) alimentada por las entradas y por otros efectos a través de la matriz de envíos. Su salida es un RETORNO situado en el escenario como una entrada: se reproduce por los arreglos WFS desde su propia posición, con la misma orientación, ley de atenuación y mutes que una entrada.\nLa cabecera replica la de la pestaña Reverb: selector de canal, nombre, visibilidad en el mapa, Edit on Map, Solo Effects, Mute, Solo y Clear de emergencia (pulsación larga; mantenga Ctrl para vaciar todas las cadenas). Los tres indicadores dan el estado del motor para este canal: protección de bucle activada, parte de un bucle de realimentación, alimentado por una entrada (punto de entrada de su conjunto).\nLos grupos de enlace no son como las reverbs, que forman un único sistema: un canal de un grupo comparte su cadena (orden, bypass, parámetros de los módulos) con los demás miembros según el modo de enlace de cada uno —Absolute copia, Relative conserva la diferencia, Off no recibe nada—, mientras que sus movimientos, envíos, mutes y posición nunca se propagan. Arrastre con Ctrl cualquier control para editar solo este canal. Mute Group silencia una vez a cada miembro y deja a cada uno editable por separado.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects
  - ES: Efectos
  - [ ] OK    Fix: 

## `help.effectsChain`

- **`body`**
  - EN: The strip shows the eleven modules in their current order: click a tile to edit that module, drag it left or right to move it in the chain. The dot on a tile says whether the module is ON, the bar shows its output level (gain reduction for Dynamics). The badge above says who else hears an edit; beside it the chain bypass (click-free, latency held) and the chain's latency.\nEach module's controls come from the CSV that documents them. The EQs add an interactive display and six band strips with Flatten and per-band Reset long-presses; the Dynamics add a gain-reduction meter; the delay adds its eight tap rows (dormant taps and Pattern-mode times dimmed); the reverb adds models and presets: the Model menu picks the reverb itself (FDN, Plate, Modulated Hall or Shimmer) and only that model's controls are shown, and a preset sets the model, the early reflections and the room at once - editing any of those values turns it back to Custom, while Tone and Mix stay as you set them.
  - ES: La tira muestra los once módulos en su orden actual: clic en una casilla para editar ese módulo, arrástrela a izquierda o derecha para moverla en la cadena. El punto de una casilla indica si el módulo está ON, la barra muestra su nivel de salida (reducción de ganancia en Dynamics). La insignia de arriba dice quién más oye una edición; a su lado, el bypass de la cadena (sin clics, con la latencia mantenida) y la latencia de la cadena.\nLos controles de cada módulo salen del CSV que los documenta. Los EQ añaden una pantalla interactiva y seis tiras de banda con pulsaciones largas de Flatten y de Reset por banda; Dynamics añade un medidor de reducción de ganancia; el delay añade sus ocho filas de taps (los taps inactivos y los tiempos en modo Pattern se atenúan); la reverb añade modelos y presets: el menú Model elige la propia reverb (FDN, Plate, Modulated Hall o Shimmer) y solo se muestran los controles de ese modelo, y un preset fija de una vez el modelo, las reflexiones tempranas y la sala - editar cualquiera de esos valores lo devuelve a Custom, mientras que Tone y Mix quedan como los haya fijado.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Chain
  - ES: Cadena de efectos
  - [ ] OK    Fix: 

## `help.effectsMovements`

- **`body`**
  - EN: The LFO and AutomOtion of an effect return, laid out as the Inputs tab lays out the same two blocks. Both travel as OFFSETS the calculation engine adds to the authored position, and the two add to each other: the return always comes home, and the position you set is never overwritten.\nThere is no Stay/Return (a movement that ended somewhere else would move the room itself), no gyrophone (a return has no brightness cone to rotate) and no jitter. The feed geometry follows the base position; only the return follows base + offsets.
  - ES: El LFO y la AutomOción de un retorno de efecto, dispuestos como los dispone la pestaña Inputs para los mismos dos bloques. Ambos viajan como DESPLAZAMIENTOS que el motor de cálculo suma a la posición fijada, y los dos se suman entre sí: el retorno siempre vuelve a casa y la posición que fije nunca se sobrescribe.\nNo hay Stay/Return (un movimiento que acabara en otro sitio movería la propia sala), ni girófono (un retorno no tiene cono de brillo que girar), ni jitter. La geometría de alimentación sigue la posición base; solo el retorno sigue base + desplazamientos.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Movements
  - ES: Movimientos de efectos
  - [ ] OK    Fix: 

## `help.effectsSends`

- **`body`**
  - EN: The whole sends matrix, not one row: every input and every effect return as a source row, every effect as a destination column. Click a cell to switch a send, drag up or down to set its level (Shift = fine), right-click to type the level in dB, use the wheel to nudge. The hatched diagonal is an effect feeding itself, which is refused.\nThe selected effect's column is highlighted and the two buttons switch every send into it. A green badge marks a column fed by an input - the entry point of its bunch - and an amber one a column inside a feedback cycle. The loop guard (Settings) mutes a feed that runs away; Clear on the header flushes a chain that already has.
  - ES: La matriz de envíos completa, no una sola fila: cada entrada y cada retorno de efecto como fila de origen, cada efecto como columna de destino. Clic en una celda para activar un envío, arrastre arriba o abajo para fijar su nivel (Shift = fino), haga clic derecho para escribir el nivel en dB, use la rueda para ajustar. La diagonal rayada es un efecto alimentándose a sí mismo, lo cual se rechaza.\nLa columna del efecto seleccionado aparece resaltada y los dos botones activan todos los envíos hacia ella. Una insignia verde marca una columna alimentada por una entrada - el punto de entrada de su conjunto - y una ámbar una columna dentro de un ciclo de realimentación. La protección de bucle (Settings) silencia una alimentación que se dispara; Clear en la cabecera vacía una cadena que ya se ha disparado.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Matrix
  - ES: Matriz de efectos
  - [ ] OK    Fix: 

## `help.effectsSettings`

- **`body`**
  - EN: The nine settings every effects channel shares: the eight link-group names and the mode a NEW channel is stamped with; whether effects feed each other geometrically or through the matrix alone; the worker threads, the return cushion, the loop guard and its ceiling, the longest delay any chain may buffer, and the compute device of the feed stage.\nEverything here except the loop-guard switch applies at the next Processing start, because the engine reads these settings when it prepares. Re-layout (long-press) lays every effect return out on the default ring again and hands the positions back to the application.
  - ES: Los nueve ajustes que comparten todos los canales de efectos: los ocho nombres de grupos de enlace y el modo con el que se crea un canal NUEVO; si los efectos se alimentan entre sí geométricamente o solo a través de la matriz; los hilos de trabajo, el colchón de retorno, la protección de bucle y su techo, el retardo más largo que puede almacenar una cadena y el dispositivo de cálculo de la etapa de alimentación.\nTodo lo de aquí, salvo el interruptor Loop guard, se aplica en el siguiente arranque del Processing, porque el motor lee estos ajustes al prepararse. Re-layout (pulsación larga) vuelve a disponer todos los retornos de efectos en el anillo por defecto y devuelve las posiciones a la aplicación.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Settings
  - ES: Ajustes de efectos
  - [ ] OK    Fix: 

## `help.floorReflections`

- **`body`**
  - EN: Simulating the floor reflections improves the naturalness of the sound. We don't expect sounds to play in a soundproof anechoic chamber. This setting helps recreate the expected floor reflections.\nThe level of the floor reflections can be adjusted as well as the low cut and the high frequency shelf filters. Diffusion adds a bit of chaos to simulate the unevenness of the floor.
  - ES: Reflexiones del Suelo\n\nSimular las reflexiones del suelo mejora la naturalidad del sonido. No esperamos que los sonidos se reproduzcan en una cámara anecoica insonorizada. Este ajuste ayuda a recrear las reflexiones del suelo esperadas.\nEl nivel de las reflexiones del suelo puede ajustarse, así como los filtros de corte bajo y de estante de altas frecuencias. La difusión añade un poco de caos para simular las irregularidades del suelo.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Floor Reflections
  - ES: Floor Reflections
  - [ ] OK    Fix: 

## `help.gradientMap`

- **`body`**
  - EN: Gradient maps allow to control attenuation, height and high frequency filtering (shelf with a smooth slope centered at 1kHz) depending on the X, Y position. For example, you can fade out a sound when entering a certain zone, you can have high frequency roll-off when moving away from the front of the stage, you can automatically adjust the height of an actor even when they are standing on elevated platforms without having to control height manually.\nThere are three layers for attenuation, height and HF shelf. They can be toggled on and off and they also can be hidden. The focused layer will look dimmed if disabled. Unfocused layers will look dimmed if active and only the shape outlines will be visible if they are deactivated.\nEach layer has a mapping control for white and black to adjust the range of the effect. The curve setting adjusts the transition.\nEach layer can have editable shapes (rectangle, ellipse or polygon) with either a single shade of grey, a linear gradient or a radial gradient. End points of the gradients can be adjusted.\nWhen creating a polygon click for each corner. Double-clicking will create a last corner and close the shape.\nDouble-clicking an existing point on a rectangle or a polygon will remove this corner. Double-clicking on a side will add a new point.\nThe scale and rotation of each shape can be edited for its center or from the origin point.\nWhen enabled the corner points of the rectangles and polygons can also be edited individually.\nShapes and layers can be copied to another layer on the same input or any other input.\nGradient map settings are stored in the input files.
  - ES: Mapas de Gradiente\n\nLos mapas de gradiente permiten controlar la atenuación, la altura y el filtrado de alta frecuencia (shelf con pendiente suave centrada en 1kHz) según la posición X, Y. Por ejemplo, puede atenuar un sonido al entrar en una zona, aplicar roll-off de altas frecuencias al alejarse del frente del escenario o ajustar automáticamente la altura de un actor en plataformas elevadas.\nHay tres capas: atenuación, altura y shelf HF. Pueden activarse/desactivarse y ocultarse.\nCada capa tiene controles de mapeo blanco y negro para ajustar el rango del efecto. El ajuste de curva controla la transición.\nCada capa puede tener formas editables (rectángulo, elipse o polígono) con gris uniforme, gradiente lineal o radial.\nAl crear un polígono, haga clic para cada esquina. Doble clic cierra la forma.\nDoble clic en un punto lo elimina. Doble clic en un lado añade un punto.\nLa escala y rotación pueden editarse desde el centro o desde el origen.\nFormas y capas pueden copiarse a otra capa.\nLos ajustes se almacenan en los archivos de entrada.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Gradient Maps
  - ES: Gradient Maps
  - [ ] OK    Fix: 

## `help.inputAdvanced`

- **`body`**
  - EN: - Sidelines and Fringe enable muting when an input comes close to the limits of a rectangular stage (except downstage).\n- Tracking can be enabled and the ID of the tracker can be selected. The amount of smoothing on the position can also be adjusted.\n- Maximum Speed can be engaged and the speed limit adjusted. The system will apply a gradual acceleration and deceleration when the movement starts and finishes. When Path is enabled, the system will track the path followed by the input and will not go in a straight line to the final position. This is especially handy if movements have to be operated manually.\n- Height Factor lets you work in 2D, when set to 0%, or full 3D, when set at 100%, and anything in between. It's the ratio of the height in the level and delay calculations. If you wish to use floor reflections, set it to 100% and use the parallax correction of the output parameters.
  - ES: - Las líneas laterales y la zona de transición permiten silenciar cuando una entrada se acerca a los bordes de un escenario rectangular (excepto el borde del público).\n- El Tracking puede activarse y seleccionarse el ID del tracker. El suavizado de la posición también puede ajustarse.\n- La Velocidad Máxima puede activarse y ajustarse el límite de velocidad. El sistema aplicará una aceleración y desaceleración graduales al inicio y al final del movimiento. Cuando el modo Trayectoria está activo, el sistema seguirá el camino tomado por la entrada en lugar de ir en línea recta a la posición final. Esto es especialmente útil si los movimientos deben operarse manualmente.\n- El Factor de Altura permite trabajar en 2D, ajustado al 0%, o en 3D completo, ajustado al 100%, y todo lo intermedio. Es la proporción de la altura en los cálculos de nivel y retardo. Si desea usar Floor Reflections, ajústelo al 100% y use la corrección de paralaje en los parámetros de salida.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Controls
  - ES: Controles avanzados
  - [ ] OK    Fix: 

## `help.inputBasic`

- **`body`**
  - EN: Inputs have a wide variety of settings to account for different situations necessitating realistic sound reinforcement or creative tools for sound design.\n- Input level can be adjusted.\n- Inputs can be delayed or they can try to take into account specific latency (digital processing of wireless transmission or digital effects) and compensate for it to better align the amplification and the acoustic sound.\n- Minimal Latency can be toggled instead of Acoustic Precedence. On the other hand this tries to let the sound out through the system as soon as possible. The system scans this input's feeds to the outputs for lowest delay and subtracts it from all delays and bypasses additional Haas effect. Here the idea would be to beat the acoustic sound on stage to try and place a sound in a slightly different position by altering the location first perceived.\n- The location (position and offset) for any input can be given in Cartesian, Cylindrical or Spherical coordinates independently from the stage shape or other channels.\n- The position can be constrained to the dimensions of the stage in Cartesian coordinates or to a specific distance range in polar coordinates.\n- Flip will take symmetrical position for the given coordinate around the origin point.\n- The joystick and vertical slider allow relative control of the position.\n- Inputs can be assigned to a cluster to group them for coordinated movements.
  - ES: Las entradas disponen de una gran variedad de ajustes para adaptarse a diferentes situaciones que requieren sonorización realista o herramientas creativas para diseño sonoro.\n- El nivel de entrada puede ajustarse.\n- Las entradas pueden retrasarse o intentar tener en cuenta una latencia específica (procesamiento digital de transmisión inalámbrica o efectos digitales) y compensarla para alinear mejor la amplificación y el sonido acústico.\n- La Minimal Latency puede activarse en lugar de la Acoustic Precedence. Esto intenta sacar el sonido a través del sistema lo más rápido posible. El sistema escanea los envíos de esta entrada a las salidas buscando el menor retardo y lo sustrae de todos los retardos, evitando el efecto Haas adicional.\n- La posición (posición y offset) puede darse en coordenadas Cartesianas, Cilíndricas o Esféricas independientemente de la forma del escenario u otros canales.\n- La posición puede restringirse a las dimensiones del escenario en coordenadas Cartesianas o a un rango de distancia específico en coordenadas polares.\n- Flip tomará la posición simétrica para la coordenada dada alrededor del punto de origen.\n- El joystick y el deslizador vertical permiten control relativo de la posición.\n- Las entradas pueden asignarse a un cluster para agruparlas en movimientos coordinados.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Inputs Basic Parameters
  - ES: Parámetros básicos de entradas
  - [ ] OK    Fix: 

## `help.inputEffectSends`

- **`body`**
  - EN: This input's sends into the effect channels, one strip per effect: the same cells as the Effects Matrix of the Effects tab, seen from the input.\nThe fader sets the send level (-92 to 0 dB), a click on the value below it lets you type it, and the button switches the send on or off without touching the level, so a send can be muted and brought back at the level it had. The two buttons above switch every send of this input at once.\nAn effect this input feeds is an entry point of its bunch. What the effect does next - its chain, its position on stage and its sends into other effects - is set on the Effects tab.
  - ES: Los envíos de esta entrada a los canales de efecto, una tira por efecto: las mismas celdas que la Effects Matrix de la pestaña Effects, vistas desde la entrada.\nEl fader fija el nivel de envío (-92 a 0 dB), un clic en el valor de debajo permite escribirlo, y el botón activa o corta el envío sin tocar el nivel, de modo que un envío puede silenciarse y recuperarse al nivel que tenía. Los dos botones de arriba actúan sobre todos los envíos de esta entrada a la vez.\nUn efecto alimentado por esta entrada es un punto de entrada de su grupo. Lo que el efecto hace después - su cadena, su posición en el escenario y sus envíos a otros efectos - se ajusta en la pestaña Effects.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effect Sends
  - ES: Envíos a efectos
  - [ ] OK    Fix: 

## `help.inputHF`

- **`body`**
  - EN: When talking away, the timbre of a voice will sound less bright. Reproducing this was the initial goal here even though we usually want to have support for voices when not addressing the audience or in bi-frontal configurations. This can be put to good use for creative effects such as having a brighter reverb on a dampened direct sound.\nThe orientation of the input in azimuth and in pitch can be set as well as the angle where the high frequencies will not be filtered.\nThe HF Shelf will set the maximum attenuation in the back of the input. There is a smooth fade (like a cosine curve) from full brightness in front to damped at the rear.
  - ES: Al hablar girándose, el timbre de una voz suena menos brillante. Reproducir esto era el objetivo inicial aquí, aunque generalmente queremos tener soporte para voces que no se dirigen al público o en configuraciones bi-frontales. Esto puede usarse para efectos creativos como tener una reverberación más brillante sobre un sonido directo atenuado.\nLa orientación de la entrada en azimut y en elevación puede ajustarse así como el ángulo donde las altas frecuencias no se filtrarán.\nEl HF Shelf establecerá la atenuación máxima en la parte trasera de la entrada. Hay un fundido suave (como una curva coseno) desde brillo pleno delante hasta atenuado detrás.
  - [ ] OK    Fix: 

- **`title`**
  - EN: High Frequency Directivity
  - ES: Directividad de alta frecuencia
  - [ ] OK    Fix: 

## `help.inputLevel`

- **`body`**
  - EN: There are two level attenuation models. One where the level decreases with the distance by a given ratio in dB/m. Otherwise the level is halved each time the distance doubles. This might be more realistic, but it may be too loud close to the source or not give enough focus. The former may be less physically accurate, it offers usually better control to have a more even and stable mix.
  - ES: Existen dos modelos de atenuación de nivel. Uno donde el nivel disminuye con la distancia según una relación dada en dB/m. Alternativamente el nivel se reduce a la mitad cada vez que la distancia se duplica. Este último puede ser más realista, pero puede ser demasiado fuerte cerca de la fuente o no dar suficiente enfoque. El primero puede ser menos preciso físicamente, pero generalmente ofrece mejor control para una mezcla más uniforme y estable.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Level Adjustments
  - ES: Ajustes de nivel
  - [ ] OK    Fix: 

## `help.inputMutes`

- **`body`**
  - EN: You can set for each output array a specific attenuation for the selected input.\nYou can mute each send to any output individually. There are macros to speed up the process.
  - ES: Atenuación por array y mutes de salida\n\nPuede establecer para cada array de salida una atenuación específica para la entrada seleccionada.\nPuede silenciar cada envío a cualquier salida individualmente. Hay macros disponibles para acelerar el proceso.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Array Attenuation and Output Mutes
  - ES: Array Attenuation and Output Mutes
  - [ ] OK    Fix: 

## `help.lfo`

- **`body`**
  - EN: Input position can be automated. The LFO can control X, Y and Z position coordinates individually as well as the rotation of HF directivity (gyrophone).\nAdjust the global period and phase for the LFO.\nFor X, Y and Z coordinates select a shape, amplitude, rate and phase as desired. A circle in the XY plane would have sine for shape for X and for Y and an offset of ±90° between the two. A square would be the same but with keystone shapes.\nInput position can be moved while the LFO is running.
  - ES: La posición de entrada puede automatizarse. El LFO puede controlar las coordenadas X, Y y Z individualmente así como la rotación de la directividad HF (girófono).\nAjuste el período y la fase globales del LFO.\nPara X, Y y Z seleccione forma, amplitud, tasa y fase. Un círculo en el plano XY usaría forma sinusoidal para X e Y con ±90° de desfase. Un cuadrado sería igual pero con formas trapezoidales.\nLa posición puede moverse mientras el LFO está funcionando.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Input LFO
  - ES: LFO de Entrada
  - [ ] OK    Fix: 

## `help.liveSource`

- **`body`**
  - EN: A loud source on stage may not need much reinforcement through the nearby speakers. Imagine an opera singer near the edge of the stage. Normally the level distribution would make the level louder near the input position. But if it is already loud enough we should be able to not over-amplify it. This function manages this.\nThe radius and shape describe how to attenuate the level for a specific source for speakers within the radius of influence of this input. There are various shapes: a V shaped linear effect; a U shape for fast decrease within the radius; a tight V effect or a mix of the previous (sine).\nThe attenuation can be constant or level dependent like a local compression reacting to transients and to average RMS level.
  - ES: Atenuador de Fuente en Vivo\n\nUna fuente potente en el escenario puede no necesitar refuerzo a través de los altavoces cercanos. Imagine un cantante de ópera cerca del borde del escenario. Normalmente la distribución de nivel haría el sonido más fuerte cerca de la posición de entrada. Pero si ya es suficientemente fuerte, no deberíamos sobre-amplificarlo. Esta función gestiona esto.\nEl radio y la forma describen cómo atenuar el nivel para los altavoces dentro del radio de influencia de esta fuente. Hay varias formas: un efecto lineal en V; una U para disminución rápida; una V ajustada o una mezcla de los anteriores (seno).\nLa atenuación puede ser constante o dependiente del nivel, como una compresión local que reacciona a transitorios y al nivel RMS promedio.
  - [ ] OK    Fix: 

- **`legendAttenuation`**
  - EN: attenuation
  - ES: atenuación
  - [ ] OK    Fix: 

- **`legendLinear`**
  - EN: linear
  - ES: lineal
  - [ ] OK    Fix: 

- **`legendLog`**
  - EN: log
  - ES: log
  - [ ] OK    Fix: 

- **`legendMaxAttenuation`**
  - EN: maximum attenuation
  - ES: atenuación máxima
  - [ ] OK    Fix: 

- **`legendNoAttenuation`**
  - EN: no attenuation
  - ES: sin atenuación
  - [ ] OK    Fix: 

- **`legendPosition`**
  - EN: position of the source
  - ES: posición de la fuente
  - [ ] OK    Fix: 

- **`legendRadius`**
  - EN: radius
  - ES: radio
  - [ ] OK    Fix: 

- **`legendSine`**
  - EN: sine
  - ES: seno
  - [ ] OK    Fix: 

- **`legendSquare`**
  - EN: square x²
  - ES: cuadrado x²
  - [ ] OK    Fix: 

- **`title`**
  - EN: Live Source Tamer
  - ES: Live Source Tamer
  - [ ] OK    Fix: 

## `help.map`

- **`body`**
  - EN: - A left click on an input or a cluster will allow to move it by dragging it. A single finger touch will do the same.\n- A left click with the shift key pressed will add or remove inputs to the selection. A double tap and drag will act the same way.\n- A left click drag will draw a selection rectangle to select multiple inputs and clusters at the same time.\n- A left double-click or tap will reset the position offset of the input.\n- A long left click or press (0.7 to 1.2 s) with no movement will switch to the input tab with the focus on the selected input on release. Moving away cancels it even if you come back, and it is ignored for 3 s after moving or editing a marker.\n- A left click away from any input will clear the selection.\n- A right click and drag will pan the view of the map. A two finger drag with no selected input or cluster will do the same if your operating system supports multitouch.\n- The mouse wheel will zoom in and out. A two finger pinch with no selected input or cluster will also zoom in and out.\n- With stereo inputs selected the mouse wheel turns their image axis instead of zooming: 5° per notch, 1° with Shift held. Hold Ctrl/Cmd to zoom as usual.\n- A middle click will reset the view to fit the stage on the map display. There is also a dedicated set of buttons to reset the view to fit all inputs and to fit the stage respectively.\n- Selected inputs and clusters can also be moved with the arrow keys for X and Y and with the PageUp and PageDown keys for height. Hardware controllers can be used too.\n- When an input is touched, a second finger nearby can rotate the input directivity and adjust the height by pinching if your operating system allows multitouch interaction.\n- When a cluster is touched, a second finger nearby can rotate the cluster and scale it by pinching.\n- When a stereo input is touched, holding Shift makes the second finger act on the stereo image instead: rotating changes the image axis and pinching changes the width.\n- The button under the levels toggle suspends every second-finger edit on inputs and clusters. Pan, zoom and reverb pair mirroring keep working. It is not saved.\n- With a Space Mouse, holding Shift while a stereo input is selected makes the twist change the image axis and the pull/push change the width, both the same way round as the second finger: pull up to spread, push down to narrow. Shift with XY still moves the input.\n- Pressing L with stereo inputs selected locks or unlocks their image orientation. Locked, the pair spreads house left/right turned by the Axis value alone and no longer follows the source around the origin.\n- Inputs, output arrays and the reverb nodes can be hidden on the map.\n- Inputs can also be locked to prevent selecting and moving them on the map. They will still be moved by clusters, network commands, tracking and hardware controllers.\n- All reverb nodes can be moved on the map if this is enabled on the reverb tab. Holding the Ctrl/Cmd key will move each pair of reverb nodes in symmetry.\n- Inputs with offsets, LFO or with speed regulation will have a temporary position marker. But the point of interaction will remain the normal marker.\n- The Live Source Tamer radius will be displayed around input when activated.\n- There is a toggle to display the audio level for the inputs and outputs on the map tab, that's active when the audio processing is running.\n- The Edit Shapes button opens the drawing tools: lines, polygons, rectangles, ellipses and freehand outlines, each with a colour, width, dashes and a label. They are visual aids only, saved with the system configuration and shown on the remote tablet. Shapes copy to and from the gradient maps in place; an open line is closed with a straight edge there.
  - ES: - Clic izquierdo en una entrada o cluster permite moverlo arrastrando.\n- Clic izquierdo con Mayús añade o quita entradas de la selección.\n- Clic izquierdo arrastrado dibuja un rectángulo de selección.\n- Doble clic restablece el desplazamiento de posición.\n- Clic largo o pulsación larga (0,7 a 1,2 s) sin movimiento cambia, al soltar, a la pestaña de la entrada seleccionada. Alejarse lo cancela aunque luego se vuelva, y se ignora durante 3 s tras mover o editar un marcador.\n- Clic fuera de cualquier entrada limpia la selección.\n- Clic derecho arrastrado desplaza la vista del mapa. Arrastre con dos dedos también.\n- La rueda del ratón hace zoom. Pellizco con dos dedos también.\n- Con entradas estéreo seleccionadas, la rueda del ratón gira su eje de imagen en lugar de hacer zoom: 5° por muesca, 1° con Shift. Mantén Ctrl/Cmd para hacer zoom como siempre.\n- Clic del botón central restablece la vista.\n- Las flechas mueven X/Y, RePág/AvPág la altura.\n- Un segundo dedo puede rotar la directividad y ajustar la altura.\n- En clusters, un segundo dedo puede rotar y escalar.\n- En una entrada estéreo tocada, con Shift pulsado el segundo dedo actúa sobre la imagen estéreo: rotar cambia el eje de la imagen y pellizcar cambia la anchura.\n- El botón situado debajo del que muestra los niveles de audio suspende todas las ediciones con el segundo dedo en entradas y clusters. El desplazamiento de la vista, el zoom y el movimiento en simetría de los pares de nodos de reverberación siguen funcionando. Su estado no se guarda.\n- Con un Space Mouse, manteniendo Shift con una entrada estéreo seleccionada, el giro cambia el eje de la imagen y tirar/empujar cambia la anchura, en el mismo sentido que el segundo dedo: tirar hacia arriba amplía, empujar hacia abajo estrecha. Shift con XY sigue moviendo la entrada.\n- Pulsar L con entradas estéreo seleccionadas bloquea o desbloquea la orientación de su imagen. Bloqueada, el par se abre a izquierda/derecha de sala girado solo por el valor de Eje, y ya no sigue a la fuente alrededor del origen.\n- Las entradas, arrays de salida y nodos de reverberación pueden ocultarse.\n- Las entradas pueden bloquearse.\n- Los nodos de reverberación pueden moverse. Ctrl/Cmd mueve pares en simetría.\n- El radio del Live Source Tamer se muestra cuando está activado.\n- Los niveles de audio pueden mostrarse en el mapa.\n- El botón Edit Shapes abre las herramientas de dibujo: líneas, polígonos, rectángulos, elipses y contornos a mano alzada, cada uno con color, grosor, trazo discontinuo y etiqueta. Son solo ayudas visuales, se guardan con la configuración del sistema y se muestran en la tableta remota. Las formas se copian a los mapas de gradiente y desde ellos en la misma posición; allí una línea abierta se cierra con un segmento recto.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Map
  - ES: Mapa
  - [ ] OK    Fix: 

## `help.mcp`

- **`body`**
  - EN: The MCP server lets an AI assistant (Claude Desktop, Claude Code, ChatGPT with custom connectors) read and write the parameters of this WFS-DIY session over a local network connection.\n\nWhat the AI can do:\n• Read live state: channel counts, names, positions, attenuations, EQs, snapshots, clusters, the full parameter surface.\n• Move sources, rename channels, set cluster assignments, adjust the array layout, place outputs and reverbs.\n• Run guided workflows (system tuning walkthroughs, troubleshooting localization, snapshot management) via prepared prompt templates.\n\nOperator controls on this row:\n• AI: ON / OFF — master switch. When OFF every AI tool call is refused; when ON the AI works under the rules below.\n• AI critical actions: blocked / ALLOWED — the destructive actions (deleting snapshots, resetting DSP, changing channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.\n• Open AI History — scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.\n• The MCP URL button copies the server URL to the clipboard for AI clients that take a URL directly.\n\nOperator awareness:\n• Every AI action is recorded with origin tags. The AI History window shows the full timeline; per-row × reverses an action with its dependents.\n• If you manually adjust a parameter the AI just moved, the AI is notified and will not blindly retry. You always have the last word.\n• The Cmd/Ctrl+Alt+Z and Cmd/Ctrl+Alt+Y shortcuts undo and redo the last AI change without affecting your manual edits (which use plain Ctrl+Z as usual).\n\nTo add this server to Claude Desktop:\n  1. Open Settings → Developer → Edit Config.\n  2. Paste the JSON snippet below into claude_desktop_config.json (merge into the existing mcpServers block if you already have one).\n  3. Restart Claude Desktop. The server appears as 'wfs-diy' in the tools menu.\n\nTo add to Claude Code, run:\n  claude mcp add wfs-diy <url> -t http\n\nThe URL changes if you switch network interface or if the server falls back to a different port. The URL button on this row always reflects the live URL.
  - ES: Servidor IA / MCP\n\nEl MCP Server permite que un asistente de IA (Claude Desktop, Claude Code, ChatGPT con conectores personalizados) lea y escriba los parámetros de esta sesión de WFS-DIY a través de una conexión de red local.\n\nLo que la IA puede hacer:\n• Leer el estado en vivo: número de canales, nombres, posiciones, atenuaciones, EQ, snapshots, clusters, toda la superficie de parámetros.\n• Mover fuentes, renombrar canales, establecer asignaciones de clusters, ajustar el diseño de arrays, colocar salidas y reverberaciones.\n• Ejecutar flujos guiados (asistentes de afinación de sistema, resolución de localización, gestión de snapshots) mediante plantillas de prompts preparadas.\n\nControles del operador en esta fila:\n• IA: ON / OFF — interruptor principal. En OFF, cada llamada de herramienta de IA se rechaza; en ON, la IA trabaja según las reglas siguientes.\n• Acciones críticas de IA: bloqueadas / PERMITIDAS — las acciones destructivas (eliminar snapshots, restablecer DSP, cambiar el número de canales) están bloqueadas por defecto. Hacer clic para permitirlas durante 5 minutos; el relleno rojo se descarga al expirar la ventana, luego se bloquean automáticamente de nuevo.\n• Abrir Historial de IA — cronología desplazable de cada cambio de IA reciente con deshacer/rehacer por fila y cursor paso a paso.\n• El botón URL MCP copia la URL del servidor al portapapeles para clientes de IA que acepten una URL directamente.\n\nConciencia del operador:\n• Cada acción de IA se registra con etiquetas de origen. La ventana de Historial de IA muestra la cronología completa; la × por fila revierte una acción con sus dependencias.\n• Si ajusta manualmente un parámetro que la IA acaba de mover, la IA es notificada y no reintentará a ciegas. Siempre tiene la última palabra.\n• Los atajos Cmd/Ctrl+Alt+Z y Cmd/Ctrl+Alt+Y deshacen y rehacen el último cambio de IA sin afectar a sus ediciones manuales (que usan Ctrl+Z normal).\n\nPara añadir este servidor a Claude Desktop:\n  1. Abrir Configuración → Desarrollador → Editar configuración.\n  2. Pegar el fragmento JSON siguiente en claude_desktop_config.json (fusionar en el bloque mcpServers existente si ya tiene uno).\n  3. Reiniciar Claude Desktop. El servidor aparece como 'wfs-diy' en el menú de herramientas.\n\nPara añadir a Claude Code, ejecutar:\n  claude mcp add wfs-diy <url> -t http\n\nLa URL cambia si cambia de Network Interface o si el servidor cae en un puerto diferente. El botón URL en esta fila siempre refleja la URL en vivo.
  - [ ] OK    Fix: 

- **`copyButton`**
  - EN: Copy Config
  - ES: Copiar configuración
  - [ ] OK    Fix: 

- **`copyConfirm`**
  - EN: MCP config JSON copied to clipboard
  - ES: Configuración MCP JSON copiada al portapapeles
  - [ ] OK    Fix: 

- **`title`**
  - EN: AI / MCP Server
  - ES: AI / MCP Server
  - [ ] OK    Fix: 

## `help.network`

- **`body`**
  - EN: The system can communicate through several network protocols, (UDP or TCP) using OSC. OSC query can be enabled to allow the clients to discover the possible OSC paths and subscribe to some parameter updates.\nThe IP of the local machine corresponding to the selected network interface is shown. The incoming TCP and UDP ports as well as the OSC Query port.\nThere are a few specialised OSC clients such as:\n- Remote for the Android application for multitouch operation and for remote control.\n- QLab that can send data and that can also be programmed directly from the application.\n- ADM-OSC for control from consoles and DAW (see specific help).\nThe data can be filtered to only allow the data from the recorded IP addresses or to allow any client sending on the correct ports.\nThere is a Log window to see what data comes in or out, filter by the type of protocol, client and so on.\nThere is also a locator function to find a lost remote Android tablet. It will flash and sound the alarm on the missing device.
  - ES: El sistema puede comunicarse a través de varios protocolos de red (UDP o TCP) usando OSC. La consulta OSC puede habilitarse para que los clientes descubran las rutas OSC posibles y se suscriban a actualizaciones de parámetros.\nSe muestra la IP de la máquina local correspondiente a la interfaz de red seleccionada. Los puertos TCP y UDP entrantes así como el puerto OSC Query.\nHay algunos clientes OSC especializados como:\n- Remote para la aplicación Android para operación multitáctil y control remoto.\n- QLab que puede enviar datos y programarse directamente desde la aplicación.\n- ADM-OSC para control desde consolas y DAW (ver ayuda específica).\nLos datos pueden filtrarse. Una ventana de Log muestra los datos entrantes y salientes.\nTambién hay una función de localización para encontrar tabletas Android perdidas.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Network
  - ES: Red
  - [ ] OK    Fix: 

## `help.outputAdvanced`

- **`body`**
  - EN: There are a few parameters to help you adjust to the acoustic sound.\nMost of these parameters are set for whole arrays unless the propagation mode is switched to off for this output in the array. Relative change can also be selected after a specific setting.\n- Orientation and On/Off Angles define what inputs each speaker will amplify. By default the speakers are pointing to the audience, away from the stage. Inputs in the green sector will be amplified, but not the ones in front of the speaker, in the red sector. There is a fade between both sectors. For sub-bass speakers which usually come in limited numbers and locations, opening all the way to the maximum will allow you to have all inputs possibly picked up by the subwoofers.\n- HF Damping simulates the loss of high frequency with distance. Speakers close to the listeners can have more than speakers away from the stage and the listeners.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied. Again for Sub-bass in case you only have two and don't want to lose too much level or have hot-spots it may be wise to lower this setting to 50%.\n- Minimal Latency allows or excludes this speaker from Minimal Latency processing. When allowed, the output is scanned for the smallest calculated delay and, once the setting is engaged on an input, the delay for that input through this speaker is reduced.\n- Live Source Attenuation allows or excludes this speaker from the level reduction of nearby inputs that have this setting enabled. This may not be necessary for speakers away from the audience or for sub-bass.\n- Floor Reflections allows or excludes this speaker from the reflections applied to the signal, such as sub-bass and flown arrays...
  - ES: Hay algunos parámetros para ayudarle a ajustar al sonido acústico.\nLa mayoría de estos parámetros se establecen para arrays completos a menos que el modo de propagación esté desactivado para esta salida. También puede seleccionarse un cambio relativo después de un ajuste específico.\n- Orientación y Ángulos On/Off definen qué entradas amplificará cada altavoz. Por defecto los altavoces apuntan al público, de espaldas al escenario. Las entradas en el sector verde se amplificarán, pero no las que están frente al altavoz, en el sector rojo. Hay un fundido entre ambos sectores. Para subgraves, abrir completamente al máximo permitirá que todas las entradas sean captadas.\n- La Atenuación HF simula la pérdida de altas frecuencias con la distancia.\n- El porcentaje de Distance attenuation define cuánta de la atenuación calculada se aplica. Para subgraves puede ser conveniente reducir al 50%.\n- La Minimal Latency activa el escaneo del menor retardo calculado.\n- La Atenuación Live Source activa la reducción de nivel de entradas cercanas.\n- Las Floor Reflections activan si las reflexiones se aplican a la señal para esta salida como subgraves y arrays colgados...
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Parameters
  - ES: Parámetros avanzados
  - [ ] OK    Fix: 

## `help.outputs`

- **`body`**
  - EN: The design of the WFS system has to do with the right choice of equipment and their position. Here is a guide to help you with the design and the tuning of your arrays.\nAn array is a line (straight or curved) of speakers. This is one of the most important concepts in WFS adapted to sound reinforcement and for creative sound design.\nA rule of thumb would be that each listener should hear three speakers of an array to have enough psycho-acoustic cues to feel the direction each sound is coming from. There will be a sweet spot to find between the distance between the speakers and the listeners, their spacing and coverage angle. This is especially true for short range arrays, a.k.a front fills. Speakers with a 120° coverage angle can be spaced by the same distance between the array and the first row of listeners. The number of speakers also depends on the sound pressure level. When placed as a flown array, trapezoidal/asymmetric horns with wide coverage angle (120°) below axis and narrow coverage (60°) on axis will give good coverage for seat rows a bit too far from the ground array and will have enough throw to reach 20m or 30m away while avoiding the walls of the venue where they would create reflections that give away the position of the speakers to the ears of the listeners. Most of the time for larger venues coaxial (elliptical or conical horns) have not enough reach and require one or more delay lines. They are more suited for smaller venues with few rows of seats.\nThe positioning of the speakers in the system can be done through the 'Wizard of OutZ' and the editable presets it has.
  - ES: El diseño del sistema WFS tiene que ver con la elección correcta del equipamiento y su posicionamiento. Aquí hay una guía para ayudarle con el diseño y la afinación de sus arrays.\nUn array es una línea (recta o curva) de altavoces. Este es uno de los conceptos más importantes en WFS adaptado a la sonorización y al diseño sonoro creativo.\nComo regla general, cada oyente debería escuchar tres altavoces de un array para tener suficientes pistas psicoacústicas para sentir la dirección de cada sonido. Habrá un punto óptimo entre la distancia entre los altavoces y los oyentes, su espaciado y ángulo de cobertura. Los altavoces con ángulo de cobertura de 120° pueden espaciarse la misma distancia entre el array y la primera fila. El número también depende del nivel de presión sonora. Como array colgado, bocinas trapezoidales/asimétricas con ángulo ancho (120°) bajo eje y estrecho (60°) en eje darán buena cobertura y alcance de 20-30m evitando reflexiones en las paredes. Los altavoces coaxiales generalmente no tienen suficiente alcance para grandes recintos y requieren líneas de retardo.\nEl posicionamiento puede hacerse a través del 'Wizard of OutZ' y sus presets editables.
  - [ ] OK    Fix: 

- **`title`**
  - EN: WFS Array Design
  - ES: Diseño de arrays WFS
  - [ ] OK    Fix: 

## `help.overview`

- **`body`**
  - EN: This WFS spatial sound processor aims to be a tool for natural sound reinforcement and also a creative tool opening new avenues for writing sound in space.\nSome parameters are straightforward: place sound (Map, Tracking, Speed Limiting, Gradient Maps...), work its shape (Attenuation Profile) and its acoustic presence (Directivity, Floor Reflections), give it a one-off motion (AutomOtion) or a repetitive movement (L.F.O). In some cases amplification should be limited around loud sources on stage (Live Source Tamer). All of these functionalities can be stored and recalled internally or with the help of QLab. On the other side the system allows real-time interaction to trigger and move samples, move large clusters of inputs manually or thanks to easily recallable LFO presets.
  - ES: Este procesador espacial WFS pretende ser una herramienta para la sonorización natural y también una herramienta creativa que abre nuevas vías para escribir sonido en el espacio.\nAlgunos parámetros son sencillos: colocar sonido (Mapa, Tracking, Limitación de velocidad, Gradient Maps...), trabajar su forma (Perfil de atenuación) y su presencia acústica (Directividad, Floor Reflections), darle un movimiento puntual (AutomOtion) o repetitivo (L.F.O). En algunos casos la amplificación debería limitarse alrededor de fuentes potentes en el escenario (Live Source Tamer). Todas estas funcionalidades pueden almacenarse y recuperarse internamente o con ayuda de QLab. Por otro lado el sistema permite la interacción en tiempo real para disparar y mover samples, mover grandes clusters de entradas manualmente o gracias a presets LFO fácilmente recuperables.
  - [ ] OK    Fix: 

- **`dontShow`**
  - EN: Don't show this again
  - ES: No mostrar de nuevo
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Overview
  - ES: Vista general del sistema
  - [ ] OK    Fix: 

## `help.parallax`

- **`body`**
  - EN: Each speaker points more or less clearly at a listener. To calculate the delay for an input for each speaker, let's consider the distance from the input to this listener, we can also calculate the distance the sound from the speaker to this listener. To match the time of arrival of both we need to apply the difference in the aforementioned distances as a delay for this input and this speaker. This gives greater stability when inputs are moved on stage and especially when they move upstage, away from the edge of the stage. This also can enable the synthesis of floor reflections. This setting can be tuned for finer adjustments, rather than simply measured. Use your ears!
  - ES: Cada altavoz apunta más o menos claramente a un oyente. Para calcular el retardo para una entrada para cada altavoz, consideramos la distancia de la entrada a este oyente, también podemos calcular la distancia del sonido del altavoz a este oyente. Para igualar el tiempo de llegada de ambos debemos aplicar la diferencia de las distancias mencionadas como retardo. Esto da mayor estabilidad cuando las entradas se mueven en el escenario y especialmente cuando se alejan del borde. Esto también puede permitir la síntesis de reflexiones de suelo. Este ajuste puede afinarse, en lugar de simplemente medirse. ¡Confíe en sus oídos!
  - [ ] OK    Fix: 

- **`title`**
  - EN: Parallax Correction
  - ES: Corrección de paralaje
  - [ ] OK    Fix: 

## `help.reverb`

- **`body`**
  - EN: Reverb helps blur the actual reflections of the speakers in the acoustic space. Without some reverb the listener might perceive the sound missing some depth because the reflections of the speakers in the acoustic of the room gives away their positions and all sounds might feel as coming from the plane of the speakers.\nPlace the reverb node according to the number of channels and the geometry of the stage and listening area, and the positions of speakers. If necessary the return position can be offset from the feed position.\nOther parameters are very similar to Outputs' and Inputs'.
  - ES: La reverberación ayuda a difuminar las reflexiones de los altavoces.\nColoque los nodos según la geometría del escenario.\nOtros parámetros son similares a los de Salidas y Entradas.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb
  - ES: Reverberación
  - [ ] OK    Fix: 

## `help.reverbAlgo`

- **`body`**
  - EN: There are three built-in reverb types inside this spatial sound processor:\n- SDN (Scattered Delay Network): The sound bounces between every reverb node which act as reflecting surfaces. This reverb algorithm favours an odd number of nodes that should not have too much symmetry. This helps reduce the artifacts of the reverb or any metallic sounding resonance.\n- FDN (Feedback Delay Network): Each reverb node functions as a separate reverb processor with a classical reverb algorithm. Place nodes around the stage and eventually around the audience. Inputs are sent to each node in a similar fashion as with outputs. The return signal from the reverb is then distributed like other inputs to all outputs.\n- IR (Impulse Response): This is a classical convolution reverb. You can load audio samples as impulse responses. Each reverb node can share the same IR or they can have different ones. Place nodes around the stage and eventually around the audience.\nThe node positions can be adjusted directly on the map. The Ctrl/Cmd key will move a reverb node pair in symmetry.
  - ES: Tres tipos de reverberación están integrados en este procesador de sonido espacial:\n- SDN (Scattered Delay Network): El sonido rebota entre cada nodo de reverberación que actúa como superficies reflectantes. Este algoritmo favorece un número impar de nodos sin demasiada simetría, para reducir artefactos o resonancias metálicas.\n- FDN (Feedback Delay Network): Cada nodo funciona como un procesador de reverberación separado con un algoritmo clásico. Coloque nodos alrededor del escenario y eventualmente alrededor del público.\n- IR (Respuesta al Impulso): Reverberación por convolución clásica. Puede cargar muestras de audio como respuestas al impulso. Cada nodo puede compartir la misma IR o usar diferentes.\nLas posiciones de los nodos pueden ajustarse directamente en el mapa. La tecla Ctrl/Cmd mueve un par de nodos en simetría.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Algorithms
  - ES: Algoritmos de Reverberación
  - [ ] OK    Fix: 

## `help.reverbFeed`

- **`body`**
  - EN: Pre-processing sending of the input channels to the reverb nodes.\n- Orientation and On/Off Angles define what inputs each reverb node will receive. Inputs in the green sector will be picked-up, but not the ones in front in the red sector. There is a fade between both sectors.\n- HF Damping simulates the loss of high frequency with distance.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied.\n- Minimal Latency toggles whether the output is scanned for the smallest calculated delay and also if the setting once engaged on an input will reduce the delay for that input through this reverb node.\n- Live Source Attenuation toggles the reduction of level of nearby input if they have this setting enabled.
  - ES: Alimentación de Reverberación\n\nEnvío de pre-procesamiento de los Input Channels a los nodos.\n- Orientación y ángulos On/Off definen qué entradas recibe cada nodo.\n- Amortiguación HF simula la pérdida de alta frecuencia.\n- Porcentaje de atenuación de distancia define la atenuación aplicada.\n- Minimal Latency determina si se usa el menor retardo calculado.\n- Atenuación de fuente viva reduce el nivel de entradas cercanas.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Feed
  - ES: Reverb Feed
  - [ ] OK    Fix: 

## `help.reverbPostProc`

- **`body`**
  - EN: Includes a 4-band EQ and an Expander that looks at the signal entering the reverb processor to reduce long reverb tails when the inputs are quiet.
  - ES: Incluye un EQ de 4 bandas y un Expansor que observa la señal que entra al procesador de reverberación para reducir las colas largas de reverberación cuando las entradas están en silencio.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Post-Processing
  - ES: Post-Procesamiento de Reverberación
  - [ ] OK    Fix: 

## `help.reverbPreProc`

- **`body`**
  - EN: Includes a 4-band EQ and a Compressor to remove transients which might excite the reverb processor a bit too much.
  - ES: Incluye un EQ de 4 bandas y un Compresor para eliminar transitorios que podrían excitar demasiado el procesador de reverberación.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Pre-Processing
  - ES: Pre-Procesamiento de Reverberación
  - [ ] OK    Fix: 

## `help.reverbReturn`

- **`body`**
  - EN: Post-processing sending to the speakers.\n- Distance Attenuation defines the level drop per meter to the speakers.\n- Common Attenuation will look for the lowest attenuation and keep only a percentage of this level drop and apply this across all other outputs.\n- Mutes and Mute Macros allow to prevent a reverb channel from feeding an output. For instance it may not be necessary to send reverb to sub-bass speakers.
  - ES: Retorno de Reverberación\n\nPost-procesamiento enviado a los altavoces.\n- Atenuación de Distancia define la caída de nivel por metro.\n- Atenuación Común mantiene un porcentaje de la atenuación más baja.\n- Mutes impiden que un canal de reverberación alimente una salida.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Return
  - ES: Reverb Return
  - [ ] OK    Fix: 

## `help.sampler`

- **`body`**
  - EN: The sampler allows to trigger samples and interact with them in real time.\nThe sampler when enabled on a track will replace the live input at all times.\nSeveral samplers can be assigned to different inputs and triggered individually.\nTo use the sampler:\n- Select a Roli Lightpad or a pad on the connected Android Remote app.\n- Add samples to the different tiles in the grid to the left. Adjust their relative starting position and their level and eventually their in and out points. Several samples can be selected using the shift key while clicking.\n- Create sets of samples: selected samples will be added to new sets. Samples can be added or removed after the creation of a set by holding Ctrl/Cmd while clicking on the tiles. Each set can be renamed. Each set can either have a fixed sequence or a random order (round robin, each sample is played once before a new random order is drawn). Each set has an attenuation setting. Each set has a base position applied to the input when selecting the set. It can be moved on the map or using external control. The sample position offset is added to the set position each time a sample is triggered.\n- Press a Roli Lightpad or a pad on the Android app to trigger a sample. The pressure applied to the pad can be mapped to any of the following controls: level, height and high frequency filtering. The sensitivity can be adjusted for each. The movement of the finger on the pad will cause the sound to move. This acts by measuring the deflection from the initial contact point like a joystick. This can be disabled. All sets have their respective settings for the interaction.\nReleasing the pad will stop the triggered sample.\nSampler settings are stored in the input files.\nFor convenience sample tiles and sets can be copied, exported and imported.
  - ES: El sampler permite disparar muestras e interactuar con ellas en tiempo real.\nCuando está habilitado en una pista, el sampler reemplaza la entrada en vivo en todo momento.\nVarios samplers pueden asignarse a diferentes entradas y dispararse individualmente.\nPara usar el sampler:\n- Seleccione un Roli Lightpad o un pad en la app Android Remote conectada.\n- Añada muestras a las diferentes casillas de la cuadrícula. Ajuste su posición de inicio relativa, su nivel y eventualmente sus puntos de entrada y salida. Se pueden seleccionar varias muestras manteniendo Mayús mientras hace clic.\n- Cree conjuntos de muestras: las muestras seleccionadas se añadirán a nuevos conjuntos. Pueden añadirse o eliminarse manteniendo Ctrl/Cmd mientras hace clic en las casillas. Cada conjunto puede renombrarse y tener una secuencia fija o aleatoria. Cada conjunto tiene un ajuste de atenuación y una posición base.\n- Presione un Lightpad o pad para disparar una muestra. La presión puede mapearse a nivel, altura y filtrado de altas frecuencias. El movimiento del dedo mueve el sonido como un joystick.\nSoltar el pad detiene la muestra.\nLos ajustes del sampler se almacenan en los archivos de entrada.\nLas casillas y conjuntos pueden copiarse, exportarse e importarse.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Sampler
  - ES: Sampler
  - [ ] OK    Fix: 

## `help.sessionData`

- **`body`**
  - EN: When starting a session select the working folder where the system will place the files and eventual audio files. For new projects create a new folder. When reloading a previous session navigate to the corresponding folder.\nEach section has a separate xml file (System configuration, Network, Outputs, Reverbs, Inputs) and backups. Additionally convolution reverb impulse responses and audio samples will be stored in sub-directories.\nEach section can be stored and recalled individually or as a whole.\nEach section can also export and import files from other projects.
  - ES: Al iniciar una sesión, seleccione la carpeta de trabajo donde el sistema colocará los archivos y eventuales archivos de audio. Para proyectos nuevos, cree una carpeta nueva. Para recargar una sesión anterior, navegue a la carpeta correspondiente.\nCada sección tiene un archivo xml separado (Configuración del sistema, Red, Salidas, Reverberación, Entradas) y copias de seguridad. Las respuestas al impulso de reverberación por convolución y las muestras de audio se almacenarán en subdirectorios.\nCada sección puede almacenarse y recuperarse individualmente o en su totalidad.\nCada sección también puede exportar e importar archivos de otros proyectos.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Session Data
  - ES: Datos de Sesión
  - [ ] OK    Fix: 

## `help.shortcuts`

- **`body`**
  - EN: *H* opens the help card closest to the pointer.\n*I*, *O* and *R* open the Input, Output and Reverb tabs respectively; for a few seconds afterwards you can type a channel number to select it (confirm with *Enter*).\n*N* opens the Network tab.\n*C* opens the Clusters tab.\n*M* opens the Map tab.\n*L* locks or unlocks the stereo image orientation of the pairs selected on the Map tab.\n*Spacebar* scrolls to the next channel and *Shift+Spacebar* to the previous one in the Input, Output, Reverb and Effects tabs. On the Clusters tab they cycle through the clusters.\n*Ctrl/Cmd* while adjusting a parameter of an output channel that is part of an array adjusts the parameter for the selected channel only, temporarily disabling the propagation to the rest of the array.\n*F1* to *F10* assign inputs to the corresponding cluster in the Input and Map tabs, assign outputs to the corresponding array in the Output tab, and select the corresponding cluster in the Clusters tab. *F11* sets the channel back to Single. On the Effects tab, *F1* to *F8* put the effect in the corresponding link group and *F11* unlinks it; these link groups are separate from the input clusters.\n*Shift* while adjusting a parameter of an input that is part of a cluster adjusts this parameter for the other inputs of the cluster in relative mode: the variation affects all inputs of the cluster, but relative offsets are kept. *Ctrl/Cmd+Shift* changes the parameter in absolute mode: the value becomes identical across all inputs of the cluster.\n*Ctrl/Cmd+Z* undoes the last change; *Ctrl/Cmd+Y* or *Ctrl/Cmd+Shift+Z* redoes it.
  - ES: *H* abre la tarjeta de ayuda más cercana al puntero.\n*I*, *O* y *R* abren respectivamente las pestañas Inputs (entradas), Outputs (salidas) y Reverb; durante unos segundos después puede escribir un número de canal para seleccionarlo (confirme con *Enter*).\n*N* abre la pestaña Network (red).\n*C* abre la pestaña Clusters (grupos).\n*M* abre la pestaña Map (mapa).\n*L* bloquea o desbloquea la orientación de la imagen estéreo de los pares seleccionados en la pestaña Map.\nLa *barra espaciadora* pasa al canal siguiente y *Mayús+Espacio* al anterior en las pestañas Inputs, Outputs, Reverb y Effects. En la pestaña Clusters recorren los grupos.\n*Ctrl/Cmd* mientras se ajusta un parámetro de una salida que forma parte de un array ajusta el parámetro solo para el canal seleccionado, desactivando temporalmente la propagación al resto del array.\n*F1* a *F10* asignan las entradas al grupo correspondiente en las pestañas Inputs y Map, asignan las salidas al array correspondiente en la pestaña Outputs y seleccionan el grupo correspondiente en la pestaña Clusters. *F11* devuelve el canal a Single. En la pestaña Effects, *F1* a *F8* colocan el efecto en el grupo de enlace correspondiente y *F11* lo desenlaza; estos grupos de enlace son independientes de los grupos de entradas (Clusters).\n*Mayús* mientras se ajusta un parámetro de una entrada que forma parte de un grupo ajusta ese parámetro para las demás entradas del grupo en modo relativo: la variación afecta a todas las entradas del grupo, pero se conservan las diferencias relativas. *Ctrl/Cmd+Mayús* cambia el parámetro en modo absoluto: el valor pasa a ser idéntico en todas las entradas del grupo.\n*Ctrl/Cmd+Z* deshace el último cambio; *Ctrl/Cmd+Y* o *Ctrl/Cmd+Mayús+Z* lo rehace.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Keyboard Shortcuts
  - ES: Atajos de teclado
  - [ ] OK    Fix: 

## `help.snapshotScope`

- **`body`**
  - EN: Snapshots store input and effect parameters, but can have a scope to be recalled during a performance. They can have between all parameters for all inputs and effects and only one parameter for a single channel. They can be updated and renamed for convenience.\nThe Scope tells the system what data to store or recall. It's the opposite of 'safe' parameters.\nThere are several ways to do this in this application:\n- Record only the needed data in local files. The scope filter is applied when storing the data. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data and a filter in local files. The scope filter is applied when recalling the data. This allows to eventually recall all data not taking into account the scope filter. This may come in handy when a complete configuration should be recalled during rehearsal for example. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data in scope in QLab cues. This should not be used to recall all parameters for large configurations since QLab may stall when recalling so much data.\nThe scope can show and automatically pre-select the parameters that have been manually changed (local UI, hardware controllers, remote Android application). Changed parameters are marked with a yellow mark.\nOne snapshot carries the inputs and the effects channels. The Scope window has an Inputs tab and an Effects tab, one grid per family; on the Effects grid each module of the chain is one row, its bands and taps included. The Inputs tab and the Effects tab show the same snapshot row, so a snapshot stored or recalled from either covers both, and one MIDI note or OSC cue recalls both.
  - ES: Los snapshots almacenan parámetros de entrada y de efectos, pero pueden tener un alcance para ser recuperados durante una actuación.\nEl Alcance indica al sistema qué datos almacenar o recuperar.\nHay varios métodos disponibles:\n- Registrar solo los datos necesarios en archivos locales. El filtro se aplica al almacenar.\n- Registrar todos los datos y un filtro en archivos locales. El filtro se aplica al recuperar.\n- Registrar todos los datos en cues de QLab. No recomendado para configuraciones grandes.\nEl alcance puede mostrar y preseleccionar automáticamente los parámetros modificados manualmente. Los cambios se marcan en amarillo.\nUn snapshot contiene las entradas y los canales de efectos. La ventana de alcance tiene una pestaña para las entradas y otra para los efectos, una cuadrícula por familia; en la cuadrícula de efectos, cada módulo de la cadena es una fila, con sus bandas y taps. Las pestañas Entradas y Efectos muestran la misma fila de snapshots: un snapshot guardado o recuperado desde cualquiera de ellas abarca ambas, y una nota MIDI o un cue OSC recupera ambas.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Snapshots and Scope
  - ES: Snapshots y Alcance
  - [ ] OK    Fix: 

## `help.tracking`

- **`body`**
  - EN: Tracking allows to follow the position in 2D or 3D of actors and musicians. There are several tracking solutions based on UWB (UltraWide Band) tags, 3D camera, computer vision systems and Infra-Red LED's followed by IR sensitive cameras.\nThis application allows you to receive tracking data from several protocols: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nYou can select which protocol you're using and enter its settings. You may also adjust the mapping (offset, scaling and orientation).\nEach input has a toggle to enable tracking, an ID to select which tracking marker it should follow and a smoothing algorithm to reduce jittery movements.
  - ES: El tracking permite seguir la posición en 2D o 3D de actores y músicos. Existen varias soluciones basadas en etiquetas UWB, cámaras 3D, sistemas de visión por computadora y LEDs infrarrojos con cámaras sensibles a IR.\nEsta aplicación permite recibir datos de tracking desde varios protocolos: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nPuede seleccionar el protocolo utilizado y configurar sus parámetros. También puede ajustar el mapeo (desplazamiento, escala y orientación).\nCada entrada tiene un toggle para habilitar el tracking, un ID para seleccionar el marcador a seguir y un algoritmo de suavizado.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Tracking
  - ES: Tracking
  - [ ] OK    Fix: 

## `help.tuning`

- **`body`**
  - EN: System tuning for WFS is different from standard PA tuning. It can proceed as follows:\n- Start with the flown array muted. Set the desired levels for the near-field speakers when listening to them in the first row. Adjust the high frequency shelf attenuation so the near-field speakers are not too bright and draw too much attention.\n- Mute the near-field array and unmute the flown array, find a suitable level towards the back of the house.\n- Unmute both arrays, adjust the delay of the flown array to bring the sound down to the correct height in the lower rows. Adjust the levels, HF shelf/distance ratio and vertical and horizontal parallax for each array to have consistent level wherever your inputs are on stage. This is especially important if your inputs are actors, singers or acoustic music instruments on stage. You may also test adding some Haas effect to delay the whole system if you feel the WFS is too early or adding comb filtering with the acoustic sound.\nYou may follow a different workflow for tuning or go for different cues.
  - ES: La afinación del sistema WFS es diferente de la afinación PA estándar. Puede proceder así:\n- Comience con el array colgado silenciado. Ajuste los niveles deseados para los altavoces de campo cercano escuchándolos desde la primera fila. Ajuste la atenuación del shelf de alta frecuencia para que no sean demasiado brillantes.\n- Silencie el array de campo cercano y active el array colgado, encuentre un nivel adecuado hacia el fondo de la sala.\n- Active ambos arrays, ajuste el retardo del array colgado para bajar el sonido a la altura correcta en las filas inferiores. Ajuste niveles, shelf HF/ratio de distancia y paralaje vertical y horizontal para cada array para un nivel consistente dondequiera que estén sus entradas en el escenario.\nPuede seguir un flujo de trabajo diferente para la afinación o buscar diferentes ajustes según las situaciones.
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Tuning
  - ES: Afinación del sistema
  - [ ] OK    Fix: 

## `inputs.dialogs`

- **`exportConfig`**
  - EN: Export Input Configuration
  - ES: Exportar configuración entradas
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration
  - ES: Importar configuración entradas
  - [ ] OK    Fix: 

- **`selectChannel`**
  - EN: Select Channel
  - ES: Seleccionar canal
  - [ ] OK    Fix: 

- **`selectColour`**
  - EN: Input Colour
  - ES: Color de la entrada
  - [ ] OK    Fix: 

- **`snapshotIdentity.fixNumbers`**
  - EN: Fix numbers first
  - ES: Corregir números primero
  - [ ] OK    Fix: 

- **`snapshotIdentity.intro`**
  - EN: Snapshot '{name}' was stored when these channels were on other hardware inputs:
  - ES: El snapshot «{name}» se guardó cuando estos canales estaban en otras entradas de hardware:
  - [ ] OK    Fix: 

- **`snapshotIdentity.noFix`**
  - EN: No one-to-one hardware match was found, so no automatic renumbering is offered. If the rig was re-cabled on purpose, proceed; otherwise cancel and check the channel list.
  - ES: No se encontró una correspondencia de hardware uno a uno, así que no se ofrece renumeración automática. Si se recableó a propósito, continúe; si no, cancele y revise la lista de canales.
  - [ ] OK    Fix: 

- **`snapshotIdentity.proceedNote`**
  - EN: Proceed applies the snapshot by channel number as it is. Cancel leaves everything unchanged.
  - ES: Continuar aplica el snapshot por número de canal tal cual. Cancelar no cambia nada.
  - [ ] OK    Fix: 

- **`snapshotIdentity.title`**
  - EN: Snapshot stored under a different patching
  - ES: Snapshot guardado con otro patch
  - [ ] OK    Fix: 

- **`snapshotNameLabel`**
  - EN: Name:
  - ES: Nombre:
  - [ ] OK    Fix: 

- **`snapshotOverwriteWarning`**
  - EN: A snapshot with this name already exists — it will be overwritten.
  - ES: Ya existe un snapshot con este nombre — se sobrescribirá.
  - [ ] OK    Fix: 

- **`storeSnapshotMessage`**
  - EN: Enter a name for the new snapshot:
  - ES: Introduzca un nombre para el nuevo snapshot:
  - [ ] OK    Fix: 

- **`storeSnapshotTitle`**
  - EN: Store New Snapshot
  - ES: Guardar nuevo snapshot
  - [ ] OK    Fix: 

- **`trackingConflictCluster`**
  - EN: Input {current} has tracking enabled, but Input {existing} in Cluster {cluster} is already tracked.\n\nOnly one tracked input per cluster is allowed.
  - ES: La entrada {current} tiene el tracking activado, pero la entrada {existing} del cluster {cluster} ya está siendo rastreada.\n\nSolo se permite una entrada con tracking por cluster.
  - [ ] OK    Fix: 

- **`trackingConflictContinue`**
  - EN: Continue (disable tracking)
  - ES: Continuar (desactivar tracking)
  - [ ] OK    Fix: 

- **`trackingConflictSwitch`**
  - EN: Input {existing} in Cluster {cluster} already has tracking enabled.\n\nOnly one tracked input per cluster is allowed.\n\nDo you want to disable tracking on Input {existing} and enable it on Input {to}?
  - ES: La entrada {existing} del cluster {cluster} ya tiene el tracking activado.\n\nSolo se permite una entrada con tracking por cluster.\n\n¿Desea desactivar el tracking en la entrada {existing} y activarlo en la entrada {to}?
  - [ ] OK    Fix: 

- **`trackingConflictTitle`**
  - EN: Tracking Conflict
  - ES: Conflicto de tracking
  - [ ] OK    Fix: 

- **`trackingConflictYes`**
  - EN: Yes, switch tracking
  - ES: Sí, transferir tracking
  - [ ] OK    Fix: 

## `inputs.effectSends`

- **`gesture.allOff`**
  - EN: Input Effect Sends All Off
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.allOn`**
  - EN: Input Effect Sends All On
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: One strip per effect: the fader, or a value typed below it, sets this input's send level into the effect, the button switches the send without changing the level.
  - ES: Una tira por efecto: el fader, o un valor escrito debajo, fija el nivel de envío de esta entrada al efecto; el botón activa o corta el envío sin cambiar el nivel.
  - [ ] OK    Fix: 

- **`none`**
  - EN: No effect channels. Set an Effects Channels count on System Config.
  - ES: No hay canales de efecto. Defina un número de Effects Channels en System Config.
  - [ ] OK    Fix: 

## `inputs.gradientMap`

- **`help.blackValue`**
  - EN: Parameter value mapped to black (0.00–1.00)
  - ES: Valor del parámetro mapeado al negro (0.00–1.00)
  - [ ] OK    Fix: 

- **`help.blur`**
  - EN: Edge blur in meters
  - ES: Desenfoque de bordes en metros
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes, or the whole layer when nothing is selected (Ctrl/Cmd+C). Shapes can be pasted on the Map tab too, at the same position.
  - ES: Copia las formas seleccionadas, o toda la capa si no hay nada seleccionado (Ctrl/Cmd+C). Las formas también se pueden pegar en la pestaña Map, en la misma posición.
  - [ ] OK    Fix: 

- **`help.curve`**
  - EN: Gamma curve (-1 to 1, 0 = linear)
  - ES: Curva gamma (-1 a 1, 0 = lineal)
  - [ ] OK    Fix: 

- **`help.ellipseTool`**
  - EN: Draw ellipse
  - ES: Dibujar elipse
  - [ ] OK    Fix: 

- **`help.fillTool`**
  - EN: Apply uniform fill to shape
  - ES: Aplicar relleno uniforme a la forma
  - [ ] OK    Fix: 

- **`help.fillValue`**
  - EN: Fill brightness (0 = black, 1 = white)
  - ES: Brillo de relleno (0 = negro, 1 = blanco)
  - [ ] OK    Fix: 

- **`help.layerEnable`**
  - EN: Enable/disable layer (affects output and OSC)
  - ES: Activar/desactivar capa (afecta salida y OSC)
  - [ ] OK    Fix: 

- **`help.layerSelect`**
  - EN: Select this layer for editing
  - ES: Seleccionar esta capa para editar
  - [ ] OK    Fix: 

- **`help.layerVisible`**
  - EN: Show/hide layer preview on canvas
  - ES: Mostrar/ocultar vista previa de la capa en el lienzo
  - [ ] OK    Fix: 

- **`help.linGradTool`**
  - EN: Apply linear gradient to shape
  - ES: Aplicar degradado lineal a la forma
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes or a layer from the clipboard (Ctrl/Cmd+V). Shapes copied on the Map tab land in place; an open line is closed with a straight edge.
  - ES: Pega formas o una capa desde el portapapeles (Ctrl/Cmd+V). Las formas copiadas en la pestaña Map quedan en su sitio; una línea abierta se cierra con un segmento recto.
  - [ ] OK    Fix: 

- **`help.polygonTool`**
  - EN: Draw polygon (double-click to close)
  - ES: Dibujar polígono (doble clic para cerrar)
  - [ ] OK    Fix: 

- **`help.radGradTool`**
  - EN: Apply radial gradient to shape
  - ES: Aplicar degradado radial a la forma
  - [ ] OK    Fix: 

- **`help.rectTool`**
  - EN: Draw rectangle
  - ES: Dibujar rectángulo
  - [ ] OK    Fix: 

- **`help.selectTool`**
  - EN: Select and move shapes
  - ES: Seleccionar y mover formas
  - [ ] OK    Fix: 

- **`help.shapeBackward`**
  - EN: Move selected shape(s) one step back, under the next shape (Page Down)
  - ES: Enviar la(s) forma(s) seleccionada(s) un paso atrás, bajo la forma siguiente (Av Pág)
  - [ ] OK    Fix: 

- **`help.shapeDelete`**
  - EN: Delete selected shape(s)
  - ES: Eliminar forma(s) seleccionada(s)
  - [ ] OK    Fix: 

- **`help.shapeEnable`**
  - EN: Enable/disable shape
  - ES: Activar/desactivar forma
  - [ ] OK    Fix: 

- **`help.shapeForward`**
  - EN: Move selected shape(s) one step forward, over the next shape (Page Up)
  - ES: Traer la(s) forma(s) seleccionada(s) un paso adelante, sobre la forma siguiente (Re Pág)
  - [ ] OK    Fix: 

- **`help.shapeLock`**
  - EN: Lock shape position
  - ES: Bloquear posición de la forma
  - [ ] OK    Fix: 

- **`help.shapeToBack`**
  - EN: Send selected shape(s) to the back: the top shape covers those below (End; Page Down = one step)
  - ES: Enviar la(s) forma(s) seleccionada(s) al fondo: la forma superior cubre las de abajo (Fin; Av Pág = un paso)
  - [ ] OK    Fix: 

- **`help.shapeToFront`**
  - EN: Bring selected shape(s) to the front: the top shape covers those below (Home; Page Up = one step)
  - ES: Traer la(s) forma(s) seleccionada(s) al frente: la forma superior cubre las de abajo (Inicio; Re Pág = un paso)
  - [ ] OK    Fix: 

- **`help.whiteValue`**
  - EN: Parameter value mapped to white (0.00–1.00)
  - ES: Valor del parámetro mapeado al blanco (0.00–1.00)
  - [ ] OK    Fix: 

- **`hints.darkMaxAtten`**
  - EN: Dark = max attenuation | Light = none
  - ES: Oscuro = atenuación máx. | Claro = ninguna
  - [ ] OK    Fix: 

- **`hints.darkMaxHF`**
  - EN: Dark = max HF shelf | Light = none
  - ES: Oscuro = estante HF máx. | Claro = ninguno
  - [ ] OK    Fix: 

- **`hints.darkMaxHeight`**
  - EN: Dark = max height | Light = ground
  - ES: Oscuro = altura máx. | Claro = suelo
  - [ ] OK    Fix: 

- **`hints.polygonClose`**
  - EN: Double-click to close polygon
  - ES: Doble clic para cerrar el polígono
  - [ ] OK    Fix: 

- **`hints.whiteMaxAtten`**
  - EN: White = max attenuation | Black = none
  - ES: Blanco = atenuación máx. | Negro = ninguna
  - [ ] OK    Fix: 

- **`hints.whiteMaxHF`**
  - EN: White = max HF shelf | Black = none
  - ES: Blanco = estante HF máx. | Negro = ninguno
  - [ ] OK    Fix: 

- **`hints.whiteMaxHeight`**
  - EN: White = max height | Black = ground
  - ES: Blanco = altura máx. | Negro = suelo
  - [ ] OK    Fix: 

- **`messages.linesSkipped`**
  - EN: {count} two-point line(s) skipped: a line encloses no area
  - ES: {count} línea(s) de dos puntos omitida(s): una línea no encierra ninguna área
  - [ ] OK    Fix: 

- **`warnings.heightRatioZero`**
  - EN: Height Ratio is 0% — increase it for height to take effect
  - ES: La proporción de altura es 0% — auméntela para que la altura tenga efecto
  - [ ] OK    Fix: 

## `inputs.help`

- **`admMapping`**
  - EN: Assign this input to an ADM-OSC mapping for position receive/transmit.
  - ES: Asignar esta entrada a un mapeo ADM-OSC para recepción/transmisión de posición.
  - [ ] OK    Fix: 

- **`arrayAttenDial`**
  - EN: Attenuation for Array {num} (-60 to 0 dB).
  - ES: Atenuación para el array {num} (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`attenuationLawButton`**
  - EN: Attenuation Law Model (Linear Decrease of Volume with Distance Between Object and Speaker or Squared).
  - ES: Modelo de Attenuation Law (disminución lineal del volumen con la distancia entre objeto y altavoz, o cuadrática).
  - [ ] OK    Fix: 

- **`attenuationSlider`**
  - EN: Input Channel Attenuation.
  - ES: Atenuación del canal de entrada.
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Input Channel Number and Selection.
  - ES: Número y selección del canal de entrada.
  - [ ] OK    Fix: 

- **`clearSnapshotSelection`**
  - EN: Clear the snapshot selection. With no snapshot selected, Edit Scope sets the scope of the next snapshot to be stored.
  - ES: Quitar la selección del snapshot. Sin snapshot seleccionado, Edit Scope define el filtro del próximo snapshot que se guarde.
  - [ ] OK    Fix: 

- **`clusterSelector`**
  - EN: Object is Part of a Cluster.
  - ES: El objeto forma parte de un cluster.
  - [ ] OK    Fix: 

- **`colourSwatch`**
  - EN: Input Colour: the colour identifying this input on the map, the channel tiles and the patch matrix. Auto derives it from the channel number.
  - ES: Color de la entrada: el color que identifica esta entrada en el mapa, las casillas de canal y la matriz de patch. Auto lo deriva del número de canal.
  - [ ] OK    Fix: 

- **`commonAttenDial`**
  - EN: Percentage of the Common Part of the Attenuation for selected Object Relative to All Outputs.
  - ES: Porcentaje de la parte común de la atenuación para el objeto seleccionado en relación con todas las salidas.
  - [ ] OK    Fix: 

- **`constraintDistanceButton`**
  - EN: Limit Position to Distance Range from Origin (for Cylindrical/Spherical modes).
  - ES: Limitar la posición a un rango de distancia desde el origen (para modos cilíndrico/esférico).
  - [ ] OK    Fix: 

- **`constraintXButton`**
  - EN: Limit Position to the Bounds of the Stage in Width.
  - ES: Limitar la posición a los límites del escenario en anchura.
  - [ ] OK    Fix: 

- **`constraintYButton`**
  - EN: Limit Position to the Bounds of the Stage in Depth.
  - ES: Limitar la posición a los límites del escenario en profundidad.
  - [ ] OK    Fix: 

- **`constraintZButton`**
  - EN: Limit Position to the Bounds of the Stage in Height.
  - ES: Limitar la posición a los límites del escenario en altura.
  - [ ] OK    Fix: 

- **`coordModeSelector`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - ES: Modo de visualización de coordenadas: Cartesiano (X/Y/Z), Cilíndrico (radio/azimut/altura) o Esférico (radio/azimut/elevación).
  - [ ] OK    Fix: 

- **`delayLatencySlider`**
  - EN: Input Channel Delay (positive values) or Latency Compensation (negative values).
  - ES: Retardo del canal de entrada (valores positivos) o compensación de latencia (valores negativos).
  - [ ] OK    Fix: 

- **`deleteSnapshot`**
  - EN: Delete the selected snapshot, with confirmation.
  - ES: Eliminar el snapshot seleccionado con confirmación.
  - [ ] OK    Fix: 

- **`directivitySlider`**
  - EN: How Wide is the Brightness of The Object.
  - ES: Anchura del cono de brillo del objeto.
  - [ ] OK    Fix: 

- **`distanceAttenDial`**
  - EN: Attenuation per Meter Between Object and Speaker.
  - ES: Atenuación por metro entre el objeto y el altavoz.
  - [ ] OK    Fix: 

- **`distanceMaxEditor`**
  - EN: Maximum Distance from Origin in Meters.
  - ES: Distancia máxima desde el origen en metros.
  - [ ] OK    Fix: 

- **`distanceMinEditor`**
  - EN: Minimum Distance from Origin in Meters.
  - ES: Distancia mínima desde el origen en metros.
  - [ ] OK    Fix: 

- **`distanceRangeSlider`**
  - EN: Set Minimum and Maximum Distance from Origin.
  - ES: Establecer la distancia mínima y máxima desde el origen.
  - [ ] OK    Fix: 

- **`distanceRatioDial`**
  - EN: Attenuation Ratio for Squared Model.
  - ES: Ratio de atenuación para el modelo cuadrático.
  - [ ] OK    Fix: 

- **`editScope`**
  - EN: Open the Snapshot Scope window for the selected snapshot.
  - ES: Abrir la ventana de filtro del snapshot seleccionado.
  - [ ] OK    Fix: 

- **`effectSendLevel`**
  - EN: Level of this input's send into the effect (-92 to 0 dB). Drag the fader, or click the value to type it; the wheel nudges it.
  - ES: Nivel del envío de esta entrada al efecto (-92 a 0 dB). Arrastre el fader, o haga clic en el valor para escribirlo; la rueda lo ajusta con precisión.
  - [ ] OK    Fix: 

- **`effectSendToggle`**
  - EN: Switch this input's send into the effect on or off. The level is kept.
  - ES: Activa o corta el envío de esta entrada al efecto. El nivel se conserva.
  - [ ] OK    Fix: 

- **`effectSendsAllOff`**
  - EN: Switch this input's send into every effect off.
  - ES: Corta el envío de esta entrada a todos los efectos.
  - [ ] OK    Fix: 

- **`effectSendsAllOn`**
  - EN: Switch this input's send into every effect on.
  - ES: Activa el envío de esta entrada a todos los efectos.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Input Configuration to file (with file explorer window).
  - ES: Exportar la configuración de entrada a archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`flipXButton`**
  - EN: X will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - ES: X será simétrica al origen. La navegación por teclado se invertirá.
  - [ ] OK    Fix: 

- **`flipYButton`**
  - EN: Y will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - ES: Y será simétrica al origen. La navegación por teclado se invertirá.
  - [ ] OK    Fix: 

- **`flipZButton`**
  - EN: Z will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - ES: Z será simétrica al origen. La navegación por teclado se invertirá.
  - [ ] OK    Fix: 

- **`frActiveButton`**
  - EN: Enable Simulated Floor Reflections for the Object.
  - ES: Activar las Floor Reflections simuladas para el objeto.
  - [ ] OK    Fix: 

- **`frAttenuationSlider`**
  - EN: Attenuation of the Simulated Floor Reflections for the Object.
  - ES: Atenuación de las Floor Reflections simuladas para el objeto.
  - [ ] OK    Fix: 

- **`frDiffusionDial`**
  - EN: Diffusion Effect of the Simulated Floor Reflections for the Object.
  - ES: Efecto de difusión de las Floor Reflections simuladas para el objeto.
  - [ ] OK    Fix: 

- **`frHighShelfActiveButton`**
  - EN: Enable High Shelf Filter for Floor Reflections.
  - ES: Activar el filtro High Shelf para las Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfFreqSlider`**
  - EN: High Shelf Frequency for Floor Reflections.
  - ES: Frecuencia del High Shelf para las Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfGainSlider`**
  - EN: High Shelf Gain for Floor Reflections.
  - ES: Ganancia del High Shelf para las Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfSlopeSlider`**
  - EN: High Shelf Slope for Floor Reflections.
  - ES: Pendiente del High Shelf para las Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutActiveButton`**
  - EN: Enable Low Cut Filter for Floor Reflections.
  - ES: Activar el filtro Low Cut para las Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutFreqSlider`**
  - EN: Low Cut Frequency for Floor Reflections.
  - ES: Frecuencia del Low Cut para las Floor Reflections.
  - [ ] OK    Fix: 

- **`heightFactorDial`**
  - EN: Take Elevation of Object into Account Fully, Partially or Not.
  - ES: Tener en cuenta la elevación del objeto totalmente, parcialmente o nada.
  - [ ] OK    Fix: 

- **`hfShelfSlider`**
  - EN: How Much Brightness is lost in the Back of the Object, Out of its Brightness Cone.
  - ES: Cuánto brillo se pierde detrás del objeto, fuera de su cono de brillo.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration from file (with file explorer window).
  - ES: Importar la configuración de entrada desde archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`inputDirectivityDial`**
  - EN: Where is the Object pointing to in the Horizontal Plane.
  - ES: Dirección del objeto en el plano horizontal.
  - [ ] OK    Fix: 

- **`jitterSlider`**
  - EN: Sphere of Rapid Movements of the Object.
  - ES: Esfera de movimientos rápidos del objeto.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Object (LFO).
  - ES: Activar o desactivar el movimiento periódico del objeto (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Base Position of the Object.
  - ES: Anchura del movimiento respecto a la posición base del objeto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Base Position of the Object.
  - ES: Profundidad del movimiento respecto a la posición base del objeto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Base Position of the Object.
  - ES: Altura del movimiento respecto a la posición base del objeto.
  - [ ] OK    Fix: 

- **`lfoGyrophoneSelector`**
  - EN: Rotation of the Brightness Cone of the Object.
  - ES: Rotación del cono de brillo del objeto.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Movement of the Object.
  - ES: Período base del movimiento del objeto.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Phase Offset of the Movement of the Object.
  - ES: Desplazamiento de fase del movimiento del objeto.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Movement of the Object in Width.
  - ES: Desplazamiento de fase del movimiento del objeto en anchura.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Movement of the Object in Depth.
  - ES: Desplazamiento de fase del movimiento del objeto en profundidad.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Movement of the Object in Height.
  - ES: Desplazamiento de fase del movimiento del objeto en altura.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - ES: Movimiento más rápido o lento respecto al período base, en anchura.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - ES: Movimiento más rápido o lento respecto al período base, en profundidad.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - ES: Movimiento más rápido o lento respecto al período base, en altura.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Object in Width.
  - ES: Comportamiento del movimiento del objeto en anchura.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Object in Depth.
  - ES: Comportamiento del movimiento del objeto en profundidad.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Object in Height.
  - ES: Comportamiento del movimiento del objeto en altura.
  - [ ] OK    Fix: 

- **`lsActiveButton`**
  - EN: If You Need to Reduce the Level in Speakers Close to the Object. (eg. Loud Source Present on Stage)
  - ES: Si necesita reducir el nivel en altavoces cercanos al objeto (p. ej., fuente alta presente en el escenario).
  - [ ] OK    Fix: 

- **`lsAttenuationSlider`**
  - EN: Constant Attenuation of Speakers Around the Object.
  - ES: Atenuación constante de los altavoces alrededor del objeto.
  - [ ] OK    Fix: 

- **`lsPeakEnableButton`**
  - EN: Enable or Disable the Fast (Peak) Compressor for the Live Source Tamer.
  - ES: Activar o desactivar el compresor rápido (pico) para el Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsPeakRatioDial`**
  - EN: Ratio to Apply the Fast Compression for Speakers Around the Object.
  - ES: Ratio aplicado a la compresión rápida para los altavoces alrededor del objeto.
  - [ ] OK    Fix: 

- **`lsPeakThresholdSlider`**
  - EN: Fast Compression Threshold for Speakers Around the Object to Control Transients.
  - ES: Umbral de compresión rápida para los altavoces alrededor del objeto, para controlar transitorios.
  - [ ] OK    Fix: 

- **`lsRadiusSlider`**
  - EN: How Far does the Attenuation Affect The Speakers.
  - ES: Hasta dónde afecta la atenuación a los altavoces.
  - [ ] OK    Fix: 

- **`lsShapeSelector`**
  - EN: Profile of the Attenuation Around the Object.
  - ES: Perfil de la atenuación alrededor del objeto.
  - [ ] OK    Fix: 

- **`lsSlowEnableButton`**
  - EN: Enable or Disable the Slow Compressor for the Live Source Tamer.
  - ES: Activar o desactivar el compresor lento para el Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsSlowRatioDial`**
  - EN: Ratio to Apply the Slow Compression for Speakers Around the Object.
  - ES: Ratio aplicado a la compresión lenta para los altavoces alrededor del objeto.
  - [ ] OK    Fix: 

- **`lsSlowThresholdSlider`**
  - EN: Slow Compression Threshold for Speakers Around the Object to Control Sustained Level.
  - ES: Umbral de compresión lenta para los altavoces alrededor del objeto, para controlar el nivel sostenido.
  - [ ] OK    Fix: 

- **`mapLockButton`**
  - EN: Prevent Interaction on the Map Tab
  - ES: Impedir la interacción en la pestaña Mapa.
  - [ ] OK    Fix: 

- **`mapVisibilityButton`**
  - EN: Make Visible or Hide The Selected Input on the Map
  - ES: Mostrar u ocultar la entrada seleccionada en el mapa.
  - [ ] OK    Fix: 

- **`maxSpeedActiveButton`**
  - EN: Enable or Disable Speed Limiting for Object.
  - ES: Activar o desactivar la limitación de velocidad para el objeto.
  - [ ] OK    Fix: 

- **`maxSpeedDial`**
  - EN: Maximum Speed Limit for Object.
  - ES: Límite de velocidad máxima para el objeto.
  - [ ] OK    Fix: 

- **`minimalLatencyButton`**
  - EN: Select between Acoustic Precedence and Minimal Latency for Amplification Precedence.
  - ES: Elegir entre Acoustic Precedence y Minimal Latency para la precedencia de amplificación.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Mute Output {num} for this Object.
  - ES: Silenciar la salida {num} para este objeto.
  - [ ] OK    Fix: 

- **`muteMacrosSelector`**
  - EN: Mute Macros for Fast Muting and Unmuting of Arrays.
  - ES: Mute Macros para silenciar y reactivar rápidamente los arrays.
  - [ ] OK    Fix: 

- **`muteReverbSendsButton`**
  - EN: Mute sends from this input to all reverb channels.
  - ES: Silenciar los envíos de esta entrada a todos los canales de reverberación.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Input Channel Name (editable).
  - ES: Nombre mostrado del canal de entrada (editable).
  - [ ] OK    Fix: 

- **`nudgeHint1`**
  - EN:  Nudge with Left and Right Arrow Keys.
  - ES:  Ajustar con las teclas Izquierda y Derecha.
  - [ ] OK    Fix: 

- **`nudgeHint2`**
  - EN:  Nudge with Up and Down Arrow Keys.
  - ES:  Ajustar con las teclas Arriba y Abajo.
  - [ ] OK    Fix: 

- **`nudgeHint3`**
  - EN:  Nudge with Page Up and Page Down Keys.
  - ES:  Ajustar con Re Pág y Av Pág.
  - [ ] OK    Fix: 

- **`offset1`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - ES: Desplazamiento {name} del objeto ({unit}). Ajustado cuando el seguimiento está activado.
  - [ ] OK    Fix: 

- **`offset2`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - ES: Desplazamiento {name} del objeto ({unit}). Ajustado cuando el seguimiento está activado.
  - [ ] OK    Fix: 

- **`offset3`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - ES: Desplazamiento {name} del objeto ({unit}). Ajustado cuando el seguimiento está activado.
  - [ ] OK    Fix: 

- **`otomoAbsRelButton`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - ES: Elegir coordenadas de desplazamiento relativas o absolutas.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - ES: Modo de coordenadas para destinos AutomOtion: Cartesiano (X/Y/Z), Cilíndrico (r/θ/Z) o Esférico (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurveDial`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - ES: Curvar la trayectoria a la izquierda (negativo) o a la derecha (positivo) del sentido de movimiento.
  - [ ] OK    Fix: 

- **`otomoDest1`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ES: Destino relativo o absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest2`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ES: Destino relativo o absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest3`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - ES: Destino relativo o absoluto {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDurationDial`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - ES: Duración del movimiento en segundos (0,1 s a 1 hora).
  - [ ] OK    Fix: 

- **`otomoPauseButton`**
  - EN: Pause and Resume the Movement.
  - ES: Pausar y reanudar el movimiento.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAllButton`**
  - EN: Pause or Resume All Active Movements Globally.
  - ES: Pausar o reanudar globalmente todos los movimientos activos.
  - [ ] OK    Fix: 

- **`otomoResetDial`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - ES: Establecer el nivel de reinicio para el disparo automático.
  - [ ] OK    Fix: 

- **`otomoSpeedProfileDial`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - ES: Velocidad constante o aceleración y desaceleración graduales al inicio y al final del movimiento.
  - [ ] OK    Fix: 

- **`otomoStartButton`**
  - EN: Start the Movement Manually.
  - ES: Iniciar el movimiento manualmente.
  - [ ] OK    Fix: 

- **`otomoStayReturnButton`**
  - EN: At the End of the Movement, should the Source Stay or Return to the Original Position.
  - ES: Al final del movimiento, la fuente permanece o vuelve a la posición original.
  - [ ] OK    Fix: 

- **`otomoStopAllButton`**
  - EN: Stop All Active Movements Globally.
  - ES: Detener globalmente todos los movimientos activos.
  - [ ] OK    Fix: 

- **`otomoStopButton`**
  - EN: Stop the Movement.
  - ES: Detener el movimiento.
  - [ ] OK    Fix: 

- **`otomoThresholdDial`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - ES: Establecer el umbral para el disparo automático del movimiento.
  - [ ] OK    Fix: 

- **`otomoTriggerButton`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - ES: Inicio manual del desplazamiento o disparo automático según el nivel de audio.
  - [ ] OK    Fix: 

- **`pathModeButton`**
  - EN: Enable Path Mode to Follow Drawn Movement Paths Instead of Direct Lines.
  - ES: Activar el modo Trayectoria para seguir caminos de movimiento dibujados en lugar de líneas directas.
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Object {name} ({unit}).
  - ES: {name} del objeto ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Object {name} ({unit}).
  - ES: {name} del objeto ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Object {name} ({unit}).
  - ES: {name} del objeto ({unit}).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Drag to adjust X/Y position in real-time. Returns to center on release.
  - ES: Arrastrar para ajustar la posición X/Y en tiempo real. Vuelve al centro al soltar.
  - [ ] OK    Fix: 

- **`positionZSlider`**
  - EN: Drag to adjust Z (height) position in real-time. Returns to center on release.
  - ES: Arrastrar para ajustar la posición Z (altura) en tiempo real. Vuelve al centro al soltar.
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Input Configuration from backup file.
  - ES: Recargar la configuración de entrada desde archivo de copia de seguridad.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Input Configuration from file.
  - ES: Recargar la configuración de entrada desde archivo.
  - [ ] OK    Fix: 

- **`reloadSnapshot`**
  - EN: Reload the selected snapshot (inputs and effects), taking the scope into account.
  - ES: Recargar el snapshot seleccionado (entradas y efectos) teniendo en cuenta el filtro.
  - [ ] OK    Fix: 

- **`reloadWithoutScope`**
  - EN: Reload the selected snapshot (inputs and effects) without the scope.
  - ES: Recargar el snapshot seleccionado (entradas y efectos) sin el filtro.
  - [ ] OK    Fix: 

- **`sidelinesActiveButton`**
  - EN: Enable Automatic Muting when Source Approaches Stage Edges. Does Not Apply to Downstage (Front) Edge.
  - ES: Activar el silenciamiento automático cuando la fuente se acerca a los bordes del escenario. No se aplica al borde delantero (lado del público).
  - [ ] OK    Fix: 

- **`sidelinesFringeDial`**
  - EN: Fringe Zone Size in Meters. Outer Half is Full Mute, Inner Half Fades Linearly.
  - ES: Tamaño de la zona de transición en metros. La mitad exterior silencia totalmente, la mitad interior atenúa linealmente.
  - [ ] OK    Fix: 

- **`snapshotSelector`**
  - EN: Select a snapshot without loading it.
  - ES: Seleccionar un snapshot sin cargarlo.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Listen to Binaural Rendering of this channel.
  - ES: Escuchar el renderizado binaural de este canal.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - ES: Único: una entrada a la vez. Múltiple: varias entradas simultáneamente.
  - [ ] OK    Fix: 

- **`stereoAxisDial`**
  - EN: Rotates the stereo axis, positive counter-clockwise seen from above. 0 = automatic: the pair spreads perpendicular to the line from the origin to the source. Use it to aim a pair sitting at the centre of a circular rig. ±180° swaps left and right. A Space Mouse twist with Shift held, or a Shift + second-finger rotation on the map, changes it too. With Axis Lock on, this becomes an absolute bearing measured from house left/right. The mouse wheel on the map turns it too when the pair is selected.
  - ES: Gira el eje estéreo, positivo en sentido antihorario visto desde arriba. 0 = automático: el par se abre perpendicular a la línea del origen a la fuente. Sirve para orientar un par situado en el centro de un montaje circular. ±180° intercambia izquierda y derecha. También lo cambia un Space Mouse con Shift pulsado (giro) o un segundo dedo con Shift en el mapa (rotación). Con el Eje fijo activado, pasa a ser una orientación absoluta medida desde izquierda/derecha de sala. La rueda del ratón en el mapa también lo gira cuando el par está seleccionado.
  - [ ] OK    Fix: 

- **`stereoAxisLockButton`**
  - EN: Locks the stereo image orientation: the pair spreads house left/right turned by the Axis value alone, instead of following the line from the origin to the source. Use it when the image has to hold still while the source walks. L on the map toggles it for the selected pairs.
  - ES: Bloquea la orientación de la imagen estéreo: el par se abre a izquierda/derecha de sala girado solo por el valor de Eje, en lugar de seguir la línea del origen a la fuente. Útil cuando la imagen debe quedarse quieta mientras la fuente se mueve. L en el mapa lo conmuta para los pares seleccionados.
  - [ ] OK    Fix: 

- **`stereoWidthDial`**
  - EN: Stereo image width in metres: the physical distance between the pair's left and right legs. The channel position stays the centre of the pair. Behaves the same on straight, curved, circular and side arrays. 0 m collapses the pair to a point source. A Space Mouse push/pull with Shift held, or a Shift + second-finger pinch on the map, changes it too.
  - ES: Anchura de la imagen estéreo en metros: la distancia física entre el brazo izquierdo y el derecho del par. La posición del canal sigue siendo el centro del par. Se comporta igual en arrays rectos, curvos, circulares y laterales. 0 m colapsa el par en una fuente puntual. También la cambia un Space Mouse con Shift pulsado (empujar/tirar) o un segundo dedo con Shift en el mapa (pellizco).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Input Configuration to file (with backup).
  - ES: Guardar la configuración de entrada en archivo (con copia de seguridad).
  - [ ] OK    Fix: 

- **`storeSnapshot`**
  - EN: Store a new snapshot of all the inputs and effects.
  - ES: Guardar un nuevo snapshot de todas las entradas y efectos.
  - [ ] OK    Fix: 

- **`tiltSlider`**
  - EN: Where is the Object pointing to in the Vertical Plane.
  - ES: Dirección del objeto en el plano vertical.
  - [ ] OK    Fix: 

- **`trackingActiveButton`**
  - EN: Enable or Disable Tracking for Object.
  - ES: Activar o desactivar el tracking para el objeto.
  - [ ] OK    Fix: 

- **`trackingIdSelector`**
  - EN: Tracker ID for Object.
  - ES: ID de tracker para el objeto.
  - [ ] OK    Fix: 

- **`trackingSmoothDial`**
  - EN: Smoothing of Tracking Data for Object.
  - ES: Suavizado de los datos de tracking para el objeto.
  - [ ] OK    Fix: 

- **`updateSnapshot`**
  - EN: Update the selected snapshot, inputs and effects (with backup).
  - ES: Actualizar el snapshot seleccionado, entradas y efectos (con copia de seguridad).
  - [ ] OK    Fix: 

## `inputs.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - ES: Entrada {channel} asignada al Grupo {cluster}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Input configuration loaded from backup.
  - ES: Configuración entradas cargada desde respaldo.
  - [ ] OK    Fix: 

- **`clusterEditAbsolute`**
  - EN: Ctrl+Shift edit: copying value to {count} other input(s) of Cluster {cluster}
  - ES: Edición con Ctrl+Shift: valor copiado a {count} otra(s) entrada(s) del Grupo {cluster}
  - [ ] OK    Fix: 

- **`clusterEditRelative`**
  - EN: Shift edit: applying relative change to {count} other input(s) of Cluster {cluster}
  - ES: Edición con Shift: cambio relativo aplicado a {count} otra(s) entrada(s) del Grupo {cluster}
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Input configuration exported.
  - ES: Configuración entradas exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Input configuration imported.
  - ES: Configuración entradas importada.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Input configuration loaded.
  - ES: Configuración entradas cargada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Input configuration saved.
  - ES: Configuración entradas guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ES: Error: {error}
  - [ ] OK    Fix: 

- **`midiBindingConflict`**
  - EN: MIDI ch {ch} note {note} is claimed by both '{first}' and '{other}' — '{first}' wins.
  - ES: La nota {note} del canal MIDI {ch} está asignada tanto a '{first}' como a '{other}' — prevalece '{first}'.
  - [ ] OK    Fix: 

- **`midiBindingNotSaved`**
  - EN: The MIDI note was not saved: OK only keeps the scope for the next new snapshot. Long-press Update Snapshot Scope to save the note.
  - ES: La nota MIDI no se guardó: OK solo conserva el alcance para el siguiente snapshot nuevo. Mantenga pulsado Update Snapshot Scope para guardar la nota.
  - [ ] OK    Fix: 

- **`midiPortConnected`**
  - EN: MIDI snapshot recall: '{name}' connected.
  - ES: Recuperar snapshots por MIDI: '{name}' conectado.
  - [ ] OK    Fix: 

- **`midiPortDisconnected`**
  - EN: MIDI snapshot recall: '{name}' is not connected. It reconnects when it comes back.
  - ES: Recuperar snapshots por MIDI: '{name}' no está conectado. Se reconectará cuando vuelva.
  - [ ] OK    Fix: 

- **`midiPortRefused`**
  - EN: MIDI snapshot recall: '{name}' could not be opened. Another application may be using it. Retrying every 2 s.
  - ES: Recuperar snapshots por MIDI: no se pudo abrir '{name}'. Puede que otra aplicación lo esté usando. Reintentando cada 2 s.
  - [ ] OK    Fix: 

- **`noSnapshotSelected`**
  - EN: No snapshot selected.
  - ES: Ningún snapshot seleccionado.
  - [ ] OK    Fix: 

- **`scopeConfigured`**
  - EN: Scope configured for next snapshot.
  - ES: Alcance configurado para el próximo snapshot.
  - [ ] OK    Fix: 

- **`scopeSaved`**
  - EN: Snapshot scope saved.
  - ES: Alcance del snapshot guardado.
  - [ ] OK    Fix: 

- **`scopeWindowClosed`**
  - EN: The channels or the project folder have changed: the snapshot scope window was closed and nothing of it was kept.
  - ES: Los canales o la carpeta de proyecto han cambiado: la ventana de alcance del snapshot se cerró y no se conservó nada de ella.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ES: Por favor seleccione primero una carpeta de proyecto en System Config.
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} set to Single
  - ES: Entrada {channel} configurada como Individual
  - [ ] OK    Fix: 

- **`snapshotActionCancelled`**
  - EN: The snapshot button you were holding was cancelled, because the selection changed.
  - ES: Se canceló la pulsación que mantenía sobre el botón de snapshot, porque cambió la selección.
  - [ ] OK    Fix: 

- **`snapshotDeleted`**
  - EN: Snapshot '{name}' deleted.
  - ES: Snapshot '{name}' eliminado.
  - [ ] OK    Fix: 

- **`snapshotEffectsSkipped`**
  - EN: Snapshot '{name}': {n} effect entries skipped, no effect channel {ids}
  - ES: Snapshot «{name}»: {n} entradas de efecto omitidas, no existe el canal de efecto {ids}
  - [ ] OK    Fix: 

- **`snapshotEntriesSkipped`**
  - EN: Snapshot '{name}' loaded; {n} entries skipped, no channel {numbers}
  - ES: Snapshot «{name}» cargado; {n} entradas omitidas, no existe el canal {numbers}
  - [ ] OK    Fix: 

- **`snapshotLoaded`**
  - EN: Snapshot '{name}' loaded.
  - ES: Snapshot '{name}' cargado.
  - [ ] OK    Fix: 

- **`snapshotLoadedByMidi`**
  - EN: Snapshot '{name}' recalled by MIDI.
  - ES: Snapshot '{name}' recuperado por MIDI.
  - [ ] OK    Fix: 

- **`snapshotLoadedWithoutScope`**
  - EN: Snapshot '{name}' loaded (without scope).
  - ES: Snapshot '{name}' cargado (sin alcance).
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot '{name}' not found.
  - ES: Snapshot '{name}' no encontrado.
  - [ ] OK    Fix: 

- **`snapshotPatchMismatchApplied`**
  - EN: Snapshot '{name}' applied, but it was stored under a different patching ({n} channel(s) differ) — check the channel list
  - ES: Snapshot «{name}» aplicado, pero se guardó con otro patch ({n} canal(es) difieren) — revise la lista de canales
  - [ ] OK    Fix: 

- **`snapshotRecallFailed`**
  - EN: Snapshot '{name}' could not be recalled: {error}
  - ES: No se pudo recuperar el snapshot '{name}': {error}
  - [ ] OK    Fix: 

- **`snapshotScopeUpdated`**
  - EN: Snapshot '{name}' scope updated.
  - ES: Alcance del snapshot '{name}' actualizado.
  - [ ] OK    Fix: 

- **`snapshotStored`**
  - EN: Snapshot '{name}' stored.
  - ES: Snapshot '{name}' guardado.
  - [ ] OK    Fix: 

- **`snapshotUpdated`**
  - EN: Snapshot '{name}' updated.
  - ES: Snapshot '{name}' actualizado.
  - [ ] OK    Fix: 

- **`trackingDisabled`**
  - EN: Tracking disabled for Input {channel}
  - ES: Tracking desactivado para Entrada {channel}
  - [ ] OK    Fix: 

- **`trackingSwitched`**
  - EN: Tracking switched from Input {from} to Input {to}
  - ES: Tracking cambiado de Entrada {from} a Entrada {to}
  - [ ] OK    Fix: 

## `inputs.warnings`

- **`floorReflections.base`**
  - EN: Floor reflections are enabled for this input but cannot be produced:
  - ES: Las reflexiones de piso están activadas para esta entrada pero no se pueden producir:
  - [ ] OK    Fix: 

- **`floorReflections.noSpeakers`**
  - EN: no speaker has floor reflections enabled with strictly positive horizontal and vertical parallax (listener head away from and above the speaker).
  - ES: ningún altavoz tiene activadas las reflexiones de piso con paralaje horizontal y vertical estrictamente positivo (cabeza del oyente alejada de y por encima del altavoz).
  - [ ] OK    Fix: 

- **`floorReflections.onFloor`**
  - EN: the source is on the floor — raise it above the floor (Z > 0) for reflections.
  - ES: la fuente está en el piso — elévela por encima del piso (Z > 0) para obtener reflexiones.
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: The live-source tamer is enabled for this input, but no speaker has live-source attenuation enabled. Enable it on at least one output for this to take effect.
  - ES: El domador de fuente en vivo está activado para esta entrada, pero ningún altavoz tiene activada la atenuación de fuente en vivo. Actívela en al menos una salida para que surta efecto.
  - [ ] OK    Fix: 

- **`minimalLatency`**
  - EN: Minimal latency is enabled for this input, but no speaker has minimal latency enabled. Enable it on at least one output for this to take effect.
  - ES: La latencia mínima está activada para esta entrada, pero ningún altavoz tiene la latencia mínima activada. Actívela en al menos una salida para que surta efecto.
  - [ ] OK    Fix: 

- **`short`**
  - EN: no effect
  - ES: sin efecto
  - [ ] OK    Fix: 

## `levelMeter.effects`

- **`tooltip`**
  - EN: effects engine: last {last} ms | budget {budget} ms | 3s peak {peak} ms | {batches} batch(es) per wake
  - ES: motor de efectos: último {last} ms | presupuesto {budget} ms | pico 3 s {peak} ms | {batches} lote(s) por activación
  - [ ] OK    Fix: 

## `levelMeter.gpuStrip`

- **`inactive`**
  - EN: inactive
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`status`**
  - EN: underruns W:{wu} R:{ru} | depth {wd}/{rd} | latency {wl}/{rl} ms
  - ES: underruns W:{wu} R:{ru} | prof. {wd}/{rd} | latencia {wl}/{rl} ms
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms | underruns {under}
  - ES: último {last} ms | presupuesto {budget} ms | pico 3 s {peak} ms | underruns {under}
  - [ ] OK    Fix: 

- **`tooltipNoUnderruns`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms
  - ES: último {last} ms | presupuesto {budget} ms | pico 3 s {peak} ms
  - [ ] OK    Fix: 

## `levelMeter.tooltips`

- **`clearSolo`**
  - EN: Disengage all solo toggles
  - ES: Desactivar todos los solos
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Display the contribution of the input to all outputs in the Level Meter display (in Single mode) and play binaural render of soloed inputs
  - ES: Mostrar la contribución de la entrada a todas las salidas en el medidor de niveles (en modo Solo único) y reproducir el renderizado binaural de las entradas en solo
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - ES: Único: una entrada a la vez. Múltiple: varias entradas simultáneamente.
  - [ ] OK    Fix: 

## `map`

- **`detachedMessage`**
  - EN: The map is displayed in a separate window.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `map.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - ES: Entrada {channel} asignada al Cluster {cluster}
  - [ ] OK    Fix: 

- **`assignedClusterMulti`**
  - EN: {count} inputs assigned to Cluster {cluster}
  - ES: {count} entradas asignadas al Cluster {cluster}
  - [ ] OK    Fix: 

- **`clusterBrokenUp`**
  - EN: Cluster {cluster} broken up
  - ES: Cluster {cluster} disuelto
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} removed from cluster
  - ES: Entrada {channel} eliminada del cluster
  - [ ] OK    Fix: 

- **`setSingleMulti`**
  - EN: {count} inputs removed from clusters
  - ES: {count} entradas eliminadas de los clusters
  - [ ] OK    Fix: 

## `map.shapes`

- **`help.colour`**
  - EN: Outline colour of the selected shapes, or of the next shapes drawn.
  - ES: Color del contorno de las formas seleccionadas, o de las próximas que dibujes.
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes (Ctrl/Cmd+C). Pasted on a gradient map, they keep their position.
  - ES: Copia las formas seleccionadas (Ctrl/Cmd+C). Pegadas en un mapa de gradiente, conservan su posición.
  - [ ] OK    Fix: 

- **`help.dashed`**
  - EN: Draw the outline dashed.
  - ES: Dibuja el contorno discontinuo.
  - [ ] OK    Fix: 

- **`help.delete`**
  - EN: Delete the selected shapes (Delete key).
  - ES: Elimina las formas seleccionadas (tecla Supr).
  - [ ] OK    Fix: 

- **`help.editPoints`**
  - EN: Drag the points of a line, polygon or rectangle. Double-click a point to remove it, or an edge to add one. Hold Shift to keep the dragged point level or plumb with its neighbour.
  - ES: Arrastra los puntos de una línea, un polígono o un rectángulo. Doble clic en un punto lo elimina; en un lado añade uno. Mantén Mayús para que el punto arrastrado quede en horizontal o vertical respecto a su vecino.
  - [ ] OK    Fix: 

- **`help.ellipse`**
  - EN: Drag to draw an ellipse. Hold Shift for a circle.
  - ES: Arrastra para dibujar una elipse. Mantén Mayús para un círculo.
  - [ ] OK    Fix: 

- **`help.freehand`**
  - EN: Drag to sketch a line. Finishing near the start closes the shape.
  - ES: Arrastra para trazar una línea. Si terminas cerca del inicio, la forma se cierra.
  - [ ] OK    Fix: 

- **`help.label`**
  - EN: Text shown above the selected shapes. Press Enter to apply.
  - ES: Texto que se muestra sobre las formas seleccionadas. Pulsa Intro para aplicarlo.
  - [ ] OK    Fix: 

- **`help.line`**
  - EN: Click to add points; double-click or press Enter to finish. The line stays open. Backspace removes the last point, Escape cancels. Hold Shift for horizontal or vertical segments.
  - ES: Haz clic para añadir puntos; doble clic o Intro para terminar. La línea queda abierta. Retroceso quita el último punto, Escape cancela. Mantén Mayús para segmentos horizontales o verticales.
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes (Ctrl/Cmd+V). Shapes from a gradient map land in place; shapes copied on the map are offset by 0.5 m.
  - ES: Pega formas (Ctrl/Cmd+V). Las formas de un mapa de gradiente quedan en su sitio; las copiadas en el mapa se desplazan 0,5 m.
  - [ ] OK    Fix: 

- **`help.polygon`**
  - EN: Click to add points; click the first point, double-click or press Enter to close the shape. Hold Shift for horizontal or vertical segments.
  - ES: Haz clic para añadir puntos; clic en el primer punto, doble clic o Intro para cerrar la forma. Mantén Mayús para segmentos horizontales o verticales.
  - [ ] OK    Fix: 

- **`help.rectangle`**
  - EN: Drag to draw a rectangle. Hold Shift for a square.
  - ES: Arrastra para dibujar un rectángulo. Mantén Mayús para un cuadrado.
  - [ ] OK    Fix: 

- **`help.select`**
  - EN: Select shapes by their outline: drag to move, the corner handles resize (Shift keeps the proportions), the round handle rotates (Shift snaps to 15°). Drag on empty space to select several; Shift+click adds or removes a shape.
  - ES: Selecciona las formas por su contorno: arrastra para mover, los tiradores de las esquinas cambian el tamaño (Mayús mantiene las proporciones), el tirador redondo gira (Mayús ajusta a pasos de 15°). Arrastra en un espacio vacío para seleccionar varias; Mayús+clic añade o quita una forma.
  - [ ] OK    Fix: 

- **`help.width`**
  - EN: Outline width in screen pixels: the same at every zoom.
  - ES: Grosor del contorno en píxeles de pantalla: igual con cualquier zoom.
  - [ ] OK    Fix: 

- **`messages.copied`**
  - EN: {count} shape(s) copied
  - ES: {count} forma(s) copiada(s)
  - [ ] OK    Fix: 

- **`messages.limit`**
  - EN: The map holds at most {count} shapes
  - ES: El mapa admite como máximo {count} formas
  - [ ] OK    Fix: 

- **`messages.noPoints`**
  - EN: An ellipse has no points to edit: use Select to resize it
  - ES: Una elipse no tiene puntos que editar: usa Select para cambiar su tamaño
  - [ ] OK    Fix: 

## `map.tooltips`

- **`detach`**
  - EN: Detach the map into a separate window for dual-screen setups
  - ES: Separar el mapa en una ventana independiente para configuraciones de doble pantalla
  - [ ] OK    Fix: 

- **`editShapes`**
  - EN: Draw outline shapes on the map as visual aids: stage edges, set pieces, zones. Inputs are locked while editing; pan and zoom still work. Saved with the system configuration and shown on the remote tablet.
  - ES: Dibuja formas de contorno en el mapa como ayudas visuales: bordes del escenario, escenografía, zonas. Las entradas quedan bloqueadas durante la edición; el desplazamiento y el zoom siguen funcionando. Se guardan con la configuración del sistema y se muestran en la tableta remota.
  - [ ] OK    Fix: 

- **`fitInputs`**
  - EN: Adjust the zoom and panning to fit all visible inputs on the display
  - ES: Ajustar el zoom y panorámica para mostrar todas las entradas visibles
  - [ ] OK    Fix: 

- **`fitStage`**
  - EN: Adjust the zoom and panning to fit the stage on the display
  - ES: Ajustar el zoom y panorámica para mostrar el escenario
  - [ ] OK    Fix: 

- **`levels`**
  - EN: Display the levels for inputs and outputs on the map
  - ES: Mostrar los niveles de entradas y salidas en el mapa
  - [ ] OK    Fix: 

- **`secondaryTouch`**
  - EN: Suspend or restore the second-finger edits: input rotation and height, stereo image, cluster rotation and scale. Pan and zoom still work. Not saved.
  - ES: Suspender o reactivar las ediciones con el segundo dedo: rotación y altura de las entradas, imagen estéreo, rotación y escala de los clusters. La panorámica y el zoom siguen funcionando. No se guarda.
  - [ ] OK    Fix: 

## `meta`

- **`author`**
  - EN: WFS-DIY Team
  - ES: WFS-DIY Team
  - [ ] OK    Fix: 

- **`language`**
  - EN: English
  - ES: Español
  - [ ] OK    Fix: 

- **`locale`**
  - EN: en
  - ES: es
  - [ ] OK    Fix: 

- **`version`**
  - EN: 1.0.0
  - ES: 1.0.0
  - [ ] OK    Fix: 

## `network.dialogs`

- **`exportConfig`**
  - EN: Export Network Configuration
  - ES: Exportar configuración de red
  - [ ] OK    Fix: 

- **`findMyRemoteMessage`**
  - EN: Enter the password for your remote device:
  - ES: Introduzca la contraseña de su mando:
  - [ ] OK    Fix: 

- **`findMyRemotePassword`**
  - EN: Password:
  - ES: Contraseña:
  - [ ] OK    Fix: 

- **`findMyRemoteTitle`**
  - EN: Find My Remote
  - ES: Encontrar mi mando
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration
  - ES: Importar configuración de red
  - [ ] OK    Fix: 

- **`removeTargetMessage`**
  - EN: Delete target '{name}'?
  - ES: ¿Eliminar el destino '{name}'?
  - [ ] OK    Fix: 

- **`removeTargetTitle`**
  - EN: Remove Target
  - ES: Eliminar destino
  - [ ] OK    Fix: 

- **`trackingConflictsCluster`**
  - EN: Cluster {cluster}: Inputs
  - ES: Clúster {cluster}: Entradas
  - [ ] OK    Fix: 

- **`trackingConflictsContinue`**
  - EN: Continue
  - ES: Continuar
  - [ ] OK    Fix: 

- **`trackingConflictsHeader`**
  - EN: The following clusters have multiple inputs with tracking enabled:
  - ES: Los siguientes clústeres tienen varias entradas con seguimiento activado:
  - [ ] OK    Fix: 

- **`trackingConflictsMessage`**
  - EN: \nOnly one tracked input per cluster is allowed. If you continue, tracking will be kept only for the first input in each cluster.
  - ES: \nSolo se permite una entrada con tracking por cluster. Si continúa, el tracking se mantendrá solo para la primera entrada de cada cluster.
  - [ ] OK    Fix: 

- **`trackingConflictsTitle`**
  - EN: Tracking Conflicts Detected
  - ES: Conflictos de tracking detectados
  - [ ] OK    Fix: 

## `network.help`

- **`addTarget`**
  - EN: Add new network target.
  - ES: Añadir nuevo destino de red.
  - [ ] OK    Fix: 

- **`admAxisSwap`**
  - EN: Which incoming ADM-OSC axis maps to this internal axis.
  - ES: Qué eje ADM-OSC entrante se asigna a este eje interno.
  - [ ] OK    Fix: 

- **`admAzFlip`**
  - EN: Invert the direction of incoming azimuth.
  - ES: Invertir la dirección del azimut entrante.
  - [ ] OK    Fix: 

- **`admAzOffset`**
  - EN: Azimuth offset (deg) applied to incoming ADM-OSC azimuth.
  - ES: Offset de azimut (grados) aplicado al azimut ADM-OSC entrante.
  - [ ] OK    Fix: 

- **`admBreakpoint`**
  - EN: Normalized breakpoint (0-1) for piecewise linear stretch.
  - ES: Punto de quiebre normalizado (0-1) para estiramiento lineal por tramos.
  - [ ] OK    Fix: 

- **`admCenterOffset`**
  - EN: Physical position (m) where normalized 0.0 maps to.
  - ES: Posición física (m) donde el valor normalizado 0.0 se asigna.
  - [ ] OK    Fix: 

- **`admDistMax`**
  - EN: Maximum physical distance (m) at ADM-OSC distance=1.
  - ES: Distancia física máxima (m) en ADM-OSC distance=1.
  - [ ] OK    Fix: 

- **`admDistMin`**
  - EN: Minimum physical distance (m) at ADM-OSC distance=0.
  - ES: Distancia física mínima (m) en ADM-OSC distance=0.
  - [ ] OK    Fix: 

- **`admElFlip`**
  - EN: Invert the sign of incoming elevation.
  - ES: Invertir el signo de la elevación entrante.
  - [ ] OK    Fix: 

- **`admInnerWidth`**
  - EN: Physical extent (m) from center to breakpoint.
  - ES: Extensión física (m) del centro al punto de quiebre.
  - [ ] OK    Fix: 

- **`admInputAssign`**
  - EN: Assign this input to an ADM-OSC mapping for receive/transmit.
  - ES: Asignar esta entrada a una asignación ADM-OSC para recepción/transmisión.
  - [ ] OK    Fix: 

- **`admLinkAll`**
  - EN: Select all 6 sides at once for uniform editing.
  - ES: Seleccionar los 6 lados a la vez para edición uniforme.
  - [ ] OK    Fix: 

- **`admMapping`**
  - EN: Select an ADM-OSC mapping to configure. Cart = Cartesian (xyz), Polar = spherical (aed).
  - ES: Seleccionar una asignación ADM-OSC a configurar. Cart = Cartesiano (xyz), Polar = esférico (aed).
  - [ ] OK    Fix: 

- **`admMappingPanel`**
  - EN: Drag dots to edit mapping. Click axis title to swap, click Flip to invert. Hold Shift to edit both sides symmetrically.
  - ES: Arrastrar puntos para editar el mapeo. Hacer clic en el título del eje para intercambiar, clic en Flip para invertir. Mantener Mayús para editar ambos lados simétricamente.
  - [ ] OK    Fix: 

- **`admOuterWidth`**
  - EN: Physical extent (m) from breakpoint to ±1.
  - ES: Extensión física (m) del punto de quiebre a ±1.
  - [ ] OK    Fix: 

- **`admSideSelect`**
  - EN: Select sides to edit. Changes apply to all selected sides at once.
  - ES: Seleccionar lados a editar. Los cambios se aplican a todos los lados seleccionados simultáneamente.
  - [ ] OK    Fix: 

- **`admSignFlip`**
  - EN: Invert the sign of the incoming axis value.
  - ES: Invertir el signo del valor del eje entrante.
  - [ ] OK    Fix: 

- **`currentIP`**
  - EN: IP address of the Processor.
  - ES: Dirección IP del procesador.
  - [ ] OK    Fix: 

- **`dataMode`**
  - EN: Select UDP or TCP data transmission.
  - ES: Seleccionar transmisión de datos UDP o TCP.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Network Configuration to file.
  - ES: Exportar la configuración de red a un archivo.
  - [ ] OK    Fix: 

- **`findMyRemote`**
  - EN: Make your Remote Flash and Buzz to Find it.
  - ES: Haga parpadear y vibrar su mando para encontrarlo.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration from file.
  - ES: Importar la configuración de red desde un archivo.
  - [ ] OK    Fix: 

- **`networkInterface`**
  - EN: Select the Network Interface.
  - ES: Seleccionar la Network Interface.
  - [ ] OK    Fix: 

- **`openLogWindow`**
  - EN: Open Network Logging window.
  - ES: Abrir la ventana de registro de red.
  - [ ] OK    Fix: 

- **`oscQueryEnable`**
  - EN: Enable/disable OSC Query server for automatic parameter discovery via HTTP/WebSocket.
  - ES: Activar/desactivar el servidor OSC Query para el descubrimiento automático de parámetros vía HTTP/WebSocket.
  - [ ] OK    Fix: 

- **`oscQueryPort`**
  - EN: HTTP port for OSC Query discovery. Other apps can browse parameters at http://localhost:<port>/
  - ES: Puerto HTTP para el descubrimiento OSC Query. Otras aplicaciones pueden explorar los parámetros en http://localhost:<port>/
  - [ ] OK    Fix: 

- **`oscSourceFilter`**
  - EN: Filter incoming OSC: Accept All sources or only Registered connections with Rx enabled.
  - ES: Filtrar OSC entrante: aceptar todas las fuentes o solo conexiones registradas con Rx activado.
  - [ ] OK    Fix: 

- **`protocol`**
  - EN: Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.
  - ES: Seleccionar el protocolo: DISABLED, OSC, REMOTE o ADM-OSC.
  - [ ] OK    Fix: 

- **`psnInterface`**
  - EN: Network interface for PSN multicast reception
  - ES: Interfaz de red para la recepción multicast PSN
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Network Configuration from backup file.
  - ES: Recargar la configuración de red desde el archivo de respaldo.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Network Configuration from file.
  - ES: Recargar la configuración de red desde un archivo.
  - [ ] OK    Fix: 

- **`removeTarget`**
  - EN: Delete this Network Target.
  - ES: Eliminar este destino de red.
  - [ ] OK    Fix: 

- **`rxEnable`**
  - EN: Enable or Disable Data Reception.
  - ES: Activar o desactivar la recepción de datos.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Network Configuration to file.
  - ES: Guardar la configuración de red en un archivo.
  - [ ] OK    Fix: 

- **`targetIP`**
  - EN: IP Address of the Target (use 127.0.0.1 for local host).
  - ES: Dirección IP del destino (usar 127.0.0.1 para el host local).
  - [ ] OK    Fix: 

- **`targetName`**
  - EN: Network Target Name.
  - ES: Nombre del destino de red.
  - [ ] OK    Fix: 

- **`tcpPort`**
  - EN: TCP Receive Port of the Processor.
  - ES: Puerto de recepción TCP del procesador.
  - [ ] OK    Fix: 

- **`trackingEnabled`**
  - EN: Enable or Disable Incoming Tracking data processing.
  - ES: Activar o desactivar el procesamiento de datos de tracking entrantes.
  - [ ] OK    Fix: 

- **`trackingFlipX`**
  - EN: Invert Axis of Tracking X Coordinate.
  - ES: Invertir el eje de la coordenada X del tracking.
  - [ ] OK    Fix: 

- **`trackingFlipY`**
  - EN: Invert Axis of Tracking Y Coordinate.
  - ES: Invertir el eje de la coordenada Y del tracking.
  - [ ] OK    Fix: 

- **`trackingFlipZ`**
  - EN: Invert Axis of Tracking Z Coordinate.
  - ES: Invertir el eje de la coordenada Z del tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetX`**
  - EN: Offset Tracking X Coordinate.
  - ES: Desplazamiento de la coordenada X del tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetY`**
  - EN: Offset Tracking Y Coordinate.
  - ES: Desplazamiento de la coordenada Y del tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetZ`**
  - EN: Offset Tracking Z Coordinate.
  - ES: Desplazamiento de la coordenada Z del tracking.
  - [ ] OK    Fix: 

- **`trackingOscPath`**
  - EN: OSC Path for the Tracking in OSC Mode (starts with a /)
  - ES: OSC Path para el tracking en modo OSC (comienza con /)
  - [ ] OK    Fix: 

- **`trackingPort`**
  - EN: Specify the Port to receive Tracking data.
  - ES: Especificar el puerto para recibir datos de tracking.
  - [ ] OK    Fix: 

- **`trackingProtocol`**
  - EN: Select the type of Tracking Protocol.
  - ES: Seleccionar el tipo de protocolo de tracking.
  - [ ] OK    Fix: 

- **`trackingScaleX`**
  - EN: Scale Tracking X Coordinate.
  - ES: Escala de la coordenada X del tracking.
  - [ ] OK    Fix: 

- **`trackingScaleY`**
  - EN: Scale Tracking Y Coordinate.
  - ES: Escala de la coordenada Y del tracking.
  - [ ] OK    Fix: 

- **`trackingScaleZ`**
  - EN: Scale Tracking Z Coordinate.
  - ES: Escala de la coordenada Z del tracking.
  - [ ] OK    Fix: 

- **`txEnable`**
  - EN: Enable or Disable Data Transmission.
  - ES: Activar o desactivar la transmisión de datos.
  - [ ] OK    Fix: 

- **`txPort`**
  - EN: Transmit Port for this Target.
  - ES: Puerto de transmisión para este destino.
  - [ ] OK    Fix: 

- **`udpPort`**
  - EN: UDP Receive Port of the Processor.
  - ES: Puerto de recepción UDP del procesador.
  - [ ] OK    Fix: 

## `network.messages`

- **`configExported`**
  - EN: Network configuration exported.
  - ES: Configuración de red exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Network configuration imported.
  - ES: Configuración de red importada.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Network configuration loaded from backup.
  - ES: Configuración de red cargada desde respaldo.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Network config file not found.
  - ES: Archivo de configuración de red no encontrado.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Network configuration reloaded.
  - ES: Configuración de red recargada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Network configuration saved.
  - ES: Configuración de red guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ES: Error: {error}
  - [ ] OK    Fix: 

- **`findDeviceSent`**
  - EN: Find Device command sent.
  - ES: Comando Buscar dispositivo enviado.
  - [ ] OK    Fix: 

- **`godotCueCreated`**
  - EN: Go.dot cue created: {name}
  - ES: Cue de Go.dot creado: {name}
  - [ ] OK    Fix: 

- **`godotCueRefused`**
  - EN: Go.dot refused the cue: {reason}
  - ES: Go.dot rechazó el cue: {reason}
  - [ ] OK    Fix: 

- **`godotCueUpdated`**
  - EN: Go.dot cue updated: {name}
  - ES: Cue de Go.dot actualizado: {name}
  - [ ] OK    Fix: 

- **`godotDeclareRefused`**
  - EN: Go.dot refused WFS-DIY's declaration: {reason}
  - ES: Go.dot rechazó la declaración de WFS-DIY: {reason}
  - [ ] OK    Fix: 

- **`godotDeclared`**
  - EN: WFS-DIY is declared in Go.dot
  - ES: WFS-DIY está declarado en Go.dot
  - [ ] OK    Fix: 

- **`godotDescribeFailed`**
  - EN: Go.dot could not read WFS-DIY's parameters: {problem}
  - ES: Go.dot no pudo leer los parámetros de WFS-DIY: {problem}
  - [ ] OK    Fix: 

- **`godotDescribed`**
  - EN: Go.dot read {count} WFS-DIY parameters for its menus
  - ES: Go.dot leyó {count} parámetros de WFS-DIY para sus menús
  - [ ] OK    Fix: 

- **`godotNoAnswer`**
  - EN: No answer from Go.dot: is it running, and does its Network tab let this machine in?
  - ES: Sin respuesta de Go.dot: ¿está en marcha y su pestaña Network admite esta máquina?
  - [ ] OK    Fix: 

- **`maxTargetsReached`**
  - EN: Maximum Number of Targets/Servers Reached.
  - ES: Número máximo de destinos/servidores alcanzado.
  - [ ] OK    Fix: 

- **`noBackupFound`**
  - EN: No backup files found.
  - ES: No se encontraron archivos de respaldo.
  - [ ] OK    Fix: 

- **`onlyOneRemote`**
  - EN: Only one REMOTE connection is allowed.
  - ES: Solo se permite una conexión REMOTO.
  - [ ] OK    Fix: 

- **`oscManagerError`**
  - EN: Error: OSC Manager not available
  - ES: Error: gestor OSC no disponible
  - [ ] OK    Fix: 

- **`passwordEmpty`**
  - EN: Password cannot be empty.
  - ES: La contraseña no puede estar vacía.
  - [ ] OK    Fix: 

- **`portUnavailable`**
  - EN: {what}: port {port} could not be opened. Another program may be using it.
  - ES: {what}: no se pudo abrir el puerto {port}. Es posible que otro programa lo esté usando.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ES: Por favor seleccione primero una carpeta de proyecto en System Config.
  - [ ] OK    Fix: 

## `network.remote`

- **`notResponding`**
  - EN: Remote not responding — check the tablet's IP/port and that WFS Control is running and up to date
  - ES: Remote no responde — compruebe la IP/puerto de la tableta y que WFS Control esté abierto y actualizado
  - [ ] OK    Fix: 

- **`protocolMismatch`**
  - EN: Remote app uses protocol v{remote}, expected v{local} — update the tablet app
  - ES: La app remota usa el protocolo v{remote}, se esperaba v{local} — actualice la app de la tablet
  - [ ] OK    Fix: 

- **`sendFailing`**
  - EN: Sending to the tablet fails — on macOS, allow WFS-DIY under System Settings › Privacy & Security › Local Network, and check that this computer is on the tablet's network
  - ES: El envío a la tableta falla — en macOS, permita WFS-DIY en Ajustes del Sistema › Privacidad y seguridad › Red local, y compruebe que este ordenador está en la red de la tableta
  - [ ] OK    Fix: 

## `networkLog.dialogs`

- **`exportCompleteMessage`**
  - EN: Log exported to: {path}
  - ES: Registro exportado a: {path}
  - [ ] OK    Fix: 

- **`exportCompleteTitle`**
  - EN: Export Complete
  - ES: Exportación completada
  - [ ] OK    Fix: 

- **`exportFailedMessage`**
  - EN: Could not write to file: {path}
  - ES: No se pudo escribir en el archivo: {path}
  - [ ] OK    Fix: 

- **`exportFailedTitle`**
  - EN: Export Failed
  - ES: Error de exportación
  - [ ] OK    Fix: 

## `networkLog.status`

- **`rejected`**
  - EN: REJECTED
  - ES: RECHAZADO
  - [ ] OK    Fix: 

## `outputs.dialogs`

- **`export`**
  - EN: Export Output Configuration
  - ES: Exportar configuración de salidas
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Output Configuration
  - ES: Importar configuración de salidas
  - [ ] OK    Fix: 

## `outputs.help`

- **`angleOff`**
  - EN: Output Channel Will Not Amplify Objects in this Angle in Front of it. (changes may affect the rest of the array)
  - ES: El canal de salida no amplificará objetos en este ángulo delante de él. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Output Channel Will Amplify Objects in this Angle in its Back. (changes may affect the rest of the array)
  - ES: El canal de salida amplificará objetos en este ángulo detrás de él. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`applyToArray`**
  - EN: Apply Changes to the rest of the Array (Absolute value or Relative changes).
  - ES: Aplicar cambios al resto del grupo (valor absoluto o cambios relativos).
  - [ ] OK    Fix: 

- **`arrayMute`**
  - EN: Mute or unmute every speaker of this output's array. Session only: not saved with the project and cleared when one is loaded. Unavailable for Single outputs.
  - ES: Silenciar o reactivar todos los altavoces del grupo de esta salida. Solo para la sesión: no se guarda con el proyecto y se anula al cargar uno. No disponible para salidas Single.
  - [ ] OK    Fix: 

- **`arraySelector`**
  - EN: Selected Output Channel is part of Array.
  - ES: El canal de salida seleccionado forma parte de un grupo.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Output Channel Attenuation. (changes may affect the rest of the array)
  - ES: Atenuación del canal de salida. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Output Channel Number and Selection.
  - ES: Número y selección del canal de salida.
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - ES: Modo de visualización de coordenadas: cartesiano (X/Y/Z), cilíndrico (radio/azimut/altura) o esférico (radio/azimut/elevación).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Output Channel Delay (positive values) or Latency Compensation (negative values). (changes may affect the rest of the array)
  - ES: Retardo del canal de salida (valores positivos) o compensación de latencia (valores negativos). (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`directional`**
  - EN: Output Channel Directional Control. Drag to change orientation, Shift+drag for Angle Off, Alt+drag for Angle On. (changes may affect the rest of the array)
  - ES: Control direccional del canal de salida. Arrastrar para cambiar orientación, Mayús+arrastrar para Angle Off, Alt+arrastrar para Angle On. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Ratio of Distance Attenuation for Selected Output. (changes may affect the rest of the array)
  - ES: Ratio de atenuación por distancia para la salida seleccionada. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle Band {band} on/off. When off the band is bypassed.
  - ES: Activar/desactivar la banda {band}. Desactivada, la banda se omite.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this output.
  - ES: Activar o desactivar el EQ para esta salida.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all EQ bands to their default values.
  - ES: Pulsación larga para restablecer todas las bandas EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Output EQ Band {band} frequency (20 Hz - 20 kHz).
  - ES: Frecuencia Output EQ banda {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Output EQ Band {band} gain (-24 to +24 dB).
  - ES: Ganancia Output EQ banda {band} (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Output EQ Band {band} Q factor (0.1 - 10.0).
  - ES: Factor Q Output EQ banda {band} (0.1 - 10.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset Band {band} to its default values.
  - ES: Pulsación larga para restablecer la banda {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Output EQ Band {band} filter shape.
  - ES: Forma del filtro Output EQ banda {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Output Configuration to file (with file explorer window).
  - ES: Exportar la configuración de salidas a un archivo (con ventana del explorador).
  - [ ] OK    Fix: 

- **`floorReflections`**
  - EN: Allow or exclude this speaker from Floor Reflections.
  - ES: Permitir o excluir este altavoz de las Floor Reflections.
  - [ ] OK    Fix: 

- **`hParallax`**
  - EN: Horizontal Distance from Speaker to 'Targeted' Listener. (changes may affect the rest of the array)
  - ES: Distancia horizontal del altavoz al oyente « objetivo ». (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: Loss of High Frequency Depending on Distance from Object to Output. (changes may affect the rest of the array)
  - ES: Pérdida de altas frecuencias según la distancia del objeto a la salida. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Output Configuration from file (with file explorer window).
  - ES: Importar la configuración de salidas desde un archivo (con ventana del explorador).
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: Allow or exclude this speaker from Live Source Attenuation. (may affect the rest of the array)
  - ES: Permitir o excluir este altavoz de la atenuación Live Source. (puede afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide The Selected Output on the Map.
  - ES: Hacer visible u ocultar la salida seleccionada en el mapa.
  - [ ] OK    Fix: 

- **`minLatency`**
  - EN: Allow or exclude this speaker from Minimal Latency processing. (may affect the rest of the array)
  - ES: Permitir o excluir este altavoz del procesamiento Minimal Latency. (puede afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Output Channel Name (editable).
  - ES: Nombre mostrado del canal de salida (editable).
  - [ ] OK    Fix: 

- **`outputOn`**
  - EN: Switch this output off for the whole show, or back on. Off, nothing is sent to it and it is hidden on the Map, on the tablet and in the input visualisation. It keeps its number, its hardware output, its mutes and its array settings.
  - ES: Desactivar esta salida para todo el espectáculo, o reactivarla. Desactivada, no recibe nada y queda oculta en el mapa, en la tableta y en la visualización de entradas. Conserva su número, su salida de hardware, sus mutes y los ajustes de su grupo.
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Output Channel Vertical Orientation used to Determine which Objects get amplified. (changes may affect the rest of the array)
  - ES: Orientación vertical del canal de salida utilizada para determinar qué objetos se amplifican. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Output Channel {name} ({unit}).
  - ES: Canal de salida {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Output Channel {name} ({unit}).
  - ES: Canal de salida {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Output Channel {name} ({unit}).
  - ES: Canal de salida {name} ({unit}).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Output Configuration from backup file.
  - ES: Recargar la configuración de salidas desde el archivo de respaldo.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Output Configuration from file.
  - ES: Recargar la configuración de salidas desde un archivo.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Output Configuration to file (with backup).
  - ES: Guardar la configuración de salidas en un archivo (con respaldo).
  - [ ] OK    Fix: 

- **`systemImport`**
  - EN: Open the speaker system of a d&b ArrayCalc project, an L-Acoustics Soundvision report or a Holophonix preset, rearrange it and write it to the outputs.
  - ES: Abrir el sistema de altavoces de un proyecto d&b ArrayCalc, de un informe L-Acoustics Soundvision o de un preset Holophonix, reorganizarlo y escribirlo en las salidas.
  - [ ] OK    Fix: 

- **`vParallax`**
  - EN: Vertical Distance from Speaker to 'Targeted' Listener. Positive when the Speaker is Below the head of the Listener. (changes may affect the rest of the array)
  - ES: Distancia vertical del altavoz al oyente « objetivo ». Positivo cuando el altavoz está debajo de la cabeza del oyente. (los cambios pueden afectar al resto del grupo)
  - [ ] OK    Fix: 

- **`wizardOfOutZ`**
  - EN: Open Wizard of OutZ to Position Speaker Arrays Conveniently.
  - ES: Abrir el Wizard of OutZ para posicionar grupos de altavoces cómodamente.
  - [ ] OK    Fix: 

## `outputs.messages`

- **`arrayEditSingle`**
  - EN: Ctrl edit: change applied to this output only (Array {array} not affected)
  - ES: Edición con Ctrl: cambio aplicado solo a esta salida (Grupo {array} no afectado)
  - [ ] OK    Fix: 

- **`arrayMuted`**
  - EN: Array {array} muted
  - ES: Grupo {array} silenciado
  - [ ] OK    Fix: 

- **`arrayUnmuted`**
  - EN: Array {array} unmuted
  - ES: Grupo {array} reactivado
  - [ ] OK    Fix: 

- **`assignedToArray`**
  - EN: Output {num} assigned to Array {array}
  - ES: Salida {num} asignada al Grupo {array}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Output configuration loaded from backup.
  - ES: Configuración de salidas cargada desde respaldo.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Output configuration exported.
  - ES: Configuración de salidas exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Output configuration imported.
  - ES: Configuración de salidas importada.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Output configuration loaded.
  - ES: Configuración de salidas cargada.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Output config file not found.
  - ES: Archivo de configuración de salidas no encontrado.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Output configuration reloaded.
  - ES: Configuración de salidas recargada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Output configuration saved.
  - ES: Configuración de salidas guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ES: Error: {error}
  - [ ] OK    Fix: 

- **`noBackup`**
  - EN: No backup output configuration found.
  - ES: No se encontró respaldo de configuración de salidas.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ES: Por favor seleccione primero una carpeta de proyecto en System Config.
  - [ ] OK    Fix: 

- **`setToSingle`**
  - EN: Output {num} set to Single
  - ES: Salida {num} configurada como Individual
  - [ ] OK    Fix: 

## `redundancy.alarm`

- **`cannotListen`**
  - EN: Another program holds the link's TCP port: the backup computer cannot reach this one. Choose another port on both.
  - ES: Otro programa ocupa el puerto TCP del enlace: el ordenador de respaldo no puede llegar a este. Elija otro puerto en los dos.
  - [ ] OK    Fix: 

- **`differs`**
  - EN: The two computers do not hold the same show: {what}
  - ES: Los dos ordenadores no tienen el mismo espectáculo: {what}
  - [ ] OK    Fix: 

- **`noPeer`**
  - EN: The backup computer needs the address of the main computer.
  - ES: El ordenador Backup necesita la dirección del ordenador Main.
  - [ ] OK    Fix: 

- **`peerDeviceGone`**
  - EN: The other computer makes no sound: its audio interface ({device}) is gone.
  - ES: El otro ordenador no produce sonido: su interfaz de audio ({device}) ha desaparecido.
  - [ ] OK    Fix: 

- **`peerLost`**
  - EN: The other computer is lost. This one is sending.
  - ES: Se ha perdido el otro ordenador. Este envía.
  - [ ] OK    Fix: 

- **`peerNoSound`**
  - EN: The other computer makes no sound: its processing does not run.
  - ES: El otro ordenador no produce sonido: su procesamiento no está en marcha.
  - [ ] OK    Fix: 

- **`peerStalled`**
  - EN: The other computer is there but acts on nothing.
  - ES: El otro ordenador está ahí pero no reacciona.
  - [ ] OK    Fix: 

- **`peerSwitchedOff`**
  - EN: Processing was switched off on the other computer: it would take over in silence.
  - ES: El procesamiento se desactivó en el otro ordenador: tomaría el relevo en silencio.
  - [ ] OK    Fix: 

- **`sameRole`**
  - EN: The other computer has the same role as this one. One must be the main computer, the other the backup computer.
  - ES: El otro ordenador tiene la misma función que este. Uno debe ser el ordenador Main y el otro el ordenador Backup.
  - [ ] OK    Fix: 

- **`twoMains`**
  - EN: Both computers are sending. Choose the one that keeps the show.
  - ES: Los dos ordenadores envían. Elija el que conserva el espectáculo.
  - [ ] OK    Fix: 

- **`version`**
  - EN: The other computer runs another version of the link. Install the same version of WFS-DIY on both.
  - ES: El otro ordenador usa otra versión del enlace. Instale la misma versión de WFS-DIY en los dos.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for the main computer. This one sends nothing.
  - ES: Esperando al ordenador Main. Este no envía nada.
  - [ ] OK    Fix: 

## `redundancy.help`

- **`handOver`**
  - EN: Long press: the other computer sends from now on, and this one follows it.
  - ES: Pulsación larga: el otro ordenador envía a partir de ahora y este lo sigue.
  - [ ] OK    Fix: 

- **`keep`**
  - EN: Long press: this computer keeps the show, and the other one follows it.
  - ES: Pulsación larga: este ordenador conserva el espectáculo y el otro lo sigue.
  - [ ] OK    Fix: 

- **`peers`**
  - EN: IP address of the main computer, as this one reaches it. Two addresses separated by a space for two network paths.
  - ES: Dirección IP del ordenador Main, tal como este la alcanza. Dos direcciones separadas por un espacio para dos caminos de red.
  - [ ] OK    Fix: 

- **`peersOfBackup`**
  - EN: IP address of the backup computer. With an address here, only that computer may link to this one; with none, whichever computer asks.
  - ES: Dirección IP del ordenador Backup. Con una dirección aquí, solo ese ordenador puede enlazarse con este; sin ninguna, cualquier ordenador que lo pida.
  - [ ] OK    Fix: 

- **`port`**
  - EN: TCP port of the link between the two computers. The same on both.
  - ES: Puerto TCP del enlace entre los dos ordenadores. El mismo en ambos.
  - [ ] OK    Fix: 

- **`realign`**
  - EN: The show of the computer that sends goes whole to the one that follows it, which then holds the same.
  - ES: El espectáculo del ordenador que envía pasa entero al que lo sigue, que entonces tiene el mismo.
  - [ ] OK    Fix: 

- **`role`**
  - EN: This computer's part in a pair of processors. The main computer sends; the backup computer follows it and takes over when it falls silent. Kept on this computer, never in the show.
  - ES: La función de este ordenador en una pareja de procesadores. El ordenador Main envía; el ordenador Backup lo sigue y toma el control cuando calla. Se guarda en este ordenador, nunca en el espectáculo.
  - [ ] OK    Fix: 

- **`seat`**
  - EN: What this computer is in the pair, and what it is doing.
  - ES: Lo que este ordenador es en la pareja y lo que está haciendo.
  - [ ] OK    Fix: 

- **`takeOver`**
  - EN: Long press: this computer sends from now on, and the other one follows it.
  - ES: Pulsación larga: este ordenador envía a partir de ahora y el otro lo sigue.
  - [ ] OK    Fix: 

- **`takePatch`**
  - EN: Whether the backup computer takes the audio patch of the main computer (two identical audio interfaces) or keeps its own (different interfaces).
  - ES: Si el ordenador Backup toma el patch de audio del ordenador Main (dos interfaces de audio idénticas) o conserva el suyo (interfaces distintas).
  - [ ] OK    Fix: 

- **`timeout`**
  - EN: Silence from the other computer, in seconds, after which the link counts as lost. The backup computer then takes over.
  - ES: Silencio del otro ordenador, en segundos, tras el cual el enlace se da por perdido. El ordenador Backup toma entonces el control.
  - [ ] OK    Fix: 

## `redundancy.messages`

- **`exportAsked`**
  - EN: Asked of the computer that sends, which writes the cue.
  - ES: Pedido al ordenador que envía, que es el que escribe el cue.
  - [ ] OK    Fix: 

- **`exportHeld`**
  - EN: Not sent: this computer is not the one that sends. Do it on the other computer.
  - ES: No enviado: este ordenador no es el que envía. Hágalo en el otro ordenador.
  - [ ] OK    Fix: 

- **`heldElsewhere`**
  - EN: Held at the other computer: let go there first.
  - ES: Lo tiene el otro ordenador: hay que soltarlo allí primero.
  - [ ] OK    Fix: 

- **`importElsewhere`**
  - EN: This computer follows: bring the file in on the other one. Files are not sent between the two.
  - ES: Este ordenador sigue al otro: importe el archivo en el otro. Los archivos no se envían entre los dos.
  - [ ] OK    Fix: 

- **`notAnAddress`**
  - EN: Not an IP address: {address}. Four numbers are needed, as in 192.168.1.20. Nothing was changed.
  - ES: No es una dirección IP: {address}. Hacen falta cuatro números, como en 192.168.1.20. No se ha cambiado nada.
  - [ ] OK    Fix: 

- **`recallAsked`**
  - EN: Snapshot {name}: asked of the computer that sends, which recalls it for both.
  - ES: Snapshot {name}: pedido al ordenador que envía, que lo recupera para los dos.
  - [ ] OK    Fix: 

- **`shapeElsewhere`**
  - EN: This computer follows: channels, shapes, sampler sets and network targets are added, moved or removed on the other one. It is put back.
  - ES: Este ordenador sigue al otro: los canales, las formas, los sets de sampler y los destinos de red se añaden, mueven o eliminan en el otro. Se vuelve a poner como estaba.
  - [ ] OK    Fix: 

## `reverbs`

- **`noChannels`**
  - EN: No reverb channels configured.\n\nSet the number of Reverb Channels in System Config.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.algorithm`

- **`irGpuActive`**
  - EN: GPU: {device} (+{ms} ms wet)
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`irGpuFallback`**
  - EN: GPU unavailable - using CPU: {error}
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.dialogs`

- **`export`**
  - EN: Export Reverb Configuration
  - ES: Exportar configuración reverb
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Reverb Configuration
  - ES: Importar configuración reverb
  - [ ] OK    Fix: 

## `reverbs.help`

- **`algoCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - ES: Frecuencia de cruce alta para decaimiento de 3 bandas (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`algoCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - ES: Frecuencia de cruce baja para decaimiento de 3 bandas (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`algoDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 100%).
  - ES: Cantidad de difusión que controla la densidad de ecos (0 - 100%).
  - [ ] OK    Fix: 

- **`algoFDN`**
  - EN: Select FDN (Feedback Delay Network) reverb algorithm.
  - ES: Seleccionar algoritmo de reverberación FDN (Feedback Delay Network).
  - [ ] OK    Fix: 

- **`algoFDNGpu`**
  - EN: Run the FDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - ES: Ejecuta la reverb FDN en la GPU (añade ~20 ms solo a la señal wet) o en la CPU. Vuelve automáticamente a la CPU si la GPU no está disponible.
  - [ ] OK    Fix: 

- **`algoFDNSize`**
  - EN: FDN delay line size multiplier (0.5 - 2.0x).
  - ES: Multiplicador del tamaño de línea de retardo FDN (0.5 - 2.0x).
  - [ ] OK    Fix: 

- **`algoIR`**
  - EN: Select IR (Impulse Response convolution) reverb algorithm.
  - ES: Seleccionar algoritmo de reverberación IR (convolución de respuesta al impulso).
  - [ ] OK    Fix: 

- **`algoIRFile`**
  - EN: Select or import an impulse response file for convolution.
  - ES: Seleccionar o importar un archivo de respuesta al impulso para convolución.
  - [ ] OK    Fix: 

- **`algoIRGpu`**
  - EN: Run the IR convolution on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - ES: Ejecuta la convolución IR en la GPU (añade ~20 ms solo a la señal wet) o en la CPU. Vuelve automáticamente a la CPU si la GPU no está disponible.
  - [ ] OK    Fix: 

- **`algoIRLength`**
  - EN: Maximum impulse response length (0.1 - 6.0 seconds).
  - ES: Longitud máxima de la respuesta al impulso (0.1 - 6.0 segundos).
  - [ ] OK    Fix: 

- **`algoIRTrim`**
  - EN: Trim the start of the impulse response (0 - 100 ms).
  - ES: Recortar el inicio de la respuesta al impulso (0 - 100 ms).
  - [ ] OK    Fix: 

- **`algoPerNode`**
  - EN: Use a separate IR for each reverb node, or share one IR.
  - ES: Usar una IR separada para cada nodo de reverberación, o compartir una sola IR.
  - [ ] OK    Fix: 

- **`algoRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - ES: Tiempo de decaimiento de reverberación RT60 (0.2 - 8.0 segundos).
  - [ ] OK    Fix: 

- **`algoRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - ES: Multiplicador RT60 de alta frecuencia (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - ES: Multiplicador RT60 de baja frecuencia (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoSDN`**
  - EN: Select SDN (Scattering Delay Network) reverb algorithm.
  - ES: Seleccionar algoritmo de reverberación SDN (Scattering Delay Network).
  - [ ] OK    Fix: 

- **`algoSDNGpu`**
  - EN: Run the SDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - ES: Ejecuta la reverb SDN en la GPU (añade ~20 ms solo a la señal wet) o en la CPU. Vuelve automáticamente a la CPU si la GPU no está disponible.
  - [ ] OK    Fix: 

- **`algoSDNScale`**
  - EN: SDN inter-node delay scale factor (0.5 - 4.0x).
  - ES: Factor de escala de retardo entre nodos SDN (0.5 - 4.0x).
  - [ ] OK    Fix: 

- **`algoWetLevel`**
  - EN: Wet/dry mix level for reverb output (-60 to +12 dB).
  - ES: Nivel de mezcla wet/dry para la salida de reverberación (-60 a +12 dB).
  - [ ] OK    Fix: 

- **`angleOff`**
  - EN: Angle at which no amplification occurs (0-179 degrees).
  - ES: Ángulo en el que no se produce amplificación (0-179 grados).
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Angle at which amplification starts (1-180 degrees).
  - ES: Ángulo en el que comienza la amplificación (1-180 grados).
  - [ ] OK    Fix: 

- **`applyToAllNodes`**
  - EN: When ON, parameter edits are applied to every reverb node at once; when OFF, only the selected node. Runtime only - only future edits propagate.
  - ES: Cuando está activado, los cambios de parámetros se aplican a todos los nodos de reverberación a la vez; cuando está desactivado, solo al nodo seleccionado. Solo en tiempo de ejecución - solo se propagan los cambios futuros.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Reverb channel attenuation (-92 to 0 dB).
  - ES: Atenuación del canal de reverberación (-92 a 0 dB).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Reverb Channel Number and Selection.
  - ES: Número y selección del canal de reverberación.
  - [ ] OK    Fix: 

- **`commonAtten`**
  - EN: Common attenuation percentage (0-100%).
  - ES: Porcentaje de atenuación común (0-100%).
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - ES: Modo de visualización de coordenadas: Cartesiano (X/Y/Z), Cilíndrico (radio/acimut/altura), o Esférico (radio/acimut/elevación).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Reverb delay/latency compensation (-100 to +100 ms).
  - ES: Compensación de retardo/latencia de la reverberación (-100 a +100 ms).
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Distance attenuation for reverb return (-6.0 to 0.0 dB/m).
  - ES: Distance attenuation para el Reverb Return (-6.0 a 0.0 dB/m).
  - [ ] OK    Fix: 

- **`distanceAttenEnable`**
  - EN: Distance attenuation percentage (0-200%).
  - ES: Porcentaje de Distance attenuation (0-200%).
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle pre-EQ Band {band} on/off. When off the band is bypassed.
  - ES: Activar/desactivar la banda pre-EQ {band}.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this reverb.
  - ES: Activar o desactivar el procesamiento EQ para esta reverberación.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all pre-EQ bands to their default values.
  - ES: Pulsación larga para restablecer todas las bandas pre-EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Pre-EQ Band {band} frequency (20 Hz - 20 kHz).
  - ES: Frecuencia pre-EQ banda {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Pre-EQ Band {band} gain (-24 to +24 dB).
  - ES: Ganancia pre-EQ banda {band} (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Pre-EQ Band {band} Q factor (0.1 - 20.0).
  - ES: Factor Q pre-EQ banda {band} (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset pre-EQ Band {band} to its default values.
  - ES: Pulsación larga para restablecer la banda pre-EQ {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Pre-EQ Band {band} filter shape.
  - ES: Forma del filtro pre-EQ banda {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Reverb Configuration to file (with file explorer window).
  - ES: Exportar la configuración de reverberación a archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: High frequency loss per meter (-6.0 to 0.0 dB/m).
  - ES: Pérdida de alta frecuencia por metro (-6.0 a 0.0 dB/m).
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Reverb Configuration from file (with file explorer window).
  - ES: Importar la configuración de reverberación desde archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide All Reverb Channels on the Map.
  - ES: Hacer visibles u ocultar todos los Reverb Channels en el mapa.
  - [ ] OK    Fix: 

- **`miniLatencyTooltip`**
  - EN: Allow or exclude this reverb feed from Minimal Latency processing.
  - ES: Permitir o excluir este envío de reverberación del procesamiento Minimal Latency.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Toggle mute for this output channel's reverb return.
  - ES: Activar/desactivar silencio del retorno de reverberación para esta salida.
  - [ ] OK    Fix: 

- **`muteMacros`**
  - EN: Quick mute operations for output channels.
  - ES: Operaciones rápidas de silenciamiento para canales de salida.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Reverb Channel Name (editable).
  - ES: Nombre mostrado del canal de reverberación (editable).
  - [ ] OK    Fix: 

- **`orientation`**
  - EN: Reverb orientation angle (-179 to +180 degrees).
  - ES: Ángulo de orientación de la reverberación (-179 a +180 grados).
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Vertical orientation of reverb (-90 to +90 degrees).
  - ES: Orientación vertical de la reverberación (-90 a +90 grados).
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Reverb virtual source {name} ({unit}).
  - ES: Fuente virtual de reverberación {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Reverb virtual source {name} ({unit}).
  - ES: Fuente virtual de reverberación {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Reverb virtual source {name} ({unit}).
  - ES: Fuente virtual de reverberación {name} ({unit}).
  - [ ] OK    Fix: 

- **`postEqBandToggle`**
  - EN: Toggle post-EQ Band {band} on/off. When off the band is bypassed.
  - ES: Activar/desactivar la banda post-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqEnable`**
  - EN: Enable or disable post-processing EQ.
  - ES: Activar o desactivar el EQ de post-procesamiento.
  - [ ] OK    Fix: 

- **`postEqFlatten`**
  - EN: Long press to reset all post-EQ bands to their default values.
  - ES: Pulsación larga para restablecer todas las bandas post-EQ.
  - [ ] OK    Fix: 

- **`postEqFreq`**
  - EN: Post-EQ Band {band} frequency (20 Hz - 20 kHz).
  - ES: Frecuencia de la banda {band} del post-EQ (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`postEqGain`**
  - EN: Post-EQ Band {band} gain (-24 to +24 dB).
  - ES: Ganancia de la banda {band} del post-EQ (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`postEqQ`**
  - EN: Post-EQ Band {band} Q factor (0.1 - 20.0).
  - ES: Factor Q de la banda {band} del post-EQ (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`postEqResetBand`**
  - EN: Long press to reset post-EQ Band {band} to its default values.
  - ES: Pulsación larga para restablecer la banda post-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqShape`**
  - EN: Post-EQ Band {band} filter shape.
  - ES: Forma de filtro de la banda {band} del post-EQ.
  - [ ] OK    Fix: 

- **`postExpAttack`**
  - EN: Post-expander attack time (0.1 - 50 ms).
  - ES: Tiempo de ataque del post-expansor (0.1 - 50 ms).
  - [ ] OK    Fix: 

- **`postExpBypass`**
  - EN: Bypass or enable the post-expander on reverb returns.
  - ES: Omitir o activar el post-expansor en los retornos de reverberación.
  - [ ] OK    Fix: 

- **`postExpRatio`**
  - EN: Post-expander ratio (1:1 to 1:8).
  - ES: Ratio del post-expansor (1:1 a 1:8).
  - [ ] OK    Fix: 

- **`postExpRelease`**
  - EN: Post-expander release time (50 - 2000 ms).
  - ES: Tiempo de liberación del post-expansor (50 - 2000 ms).
  - [ ] OK    Fix: 

- **`postExpThreshold`**
  - EN: Post-expander threshold (-80 to -10 dB).
  - ES: Umbral del post-expansor (-80 a -10 dB).
  - [ ] OK    Fix: 

- **`preCompAttack`**
  - EN: Pre-compressor attack time (0.1 - 100 ms).
  - ES: Tiempo de ataque del precompresor (0.1 - 100 ms).
  - [ ] OK    Fix: 

- **`preCompBypass`**
  - EN: Bypass or enable the pre-compressor on reverb feeds.
  - ES: Omitir o activar el precompresor en los envíos de reverberación.
  - [ ] OK    Fix: 

- **`preCompRatio`**
  - EN: Pre-compressor ratio (1:1 to 20:1).
  - ES: Ratio del precompresor (1:1 a 20:1).
  - [ ] OK    Fix: 

- **`preCompRelease`**
  - EN: Pre-compressor release time (10 - 1000 ms).
  - ES: Tiempo de liberación del precompresor (10 - 1000 ms).
  - [ ] OK    Fix: 

- **`preCompThreshold`**
  - EN: Pre-compressor threshold (-60 to 0 dB).
  - ES: Umbral del precompresor (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Reverb Configuration from backup file.
  - ES: Recargar la configuración de reverberación desde archivo de respaldo.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Reverb Configuration from file.
  - ES: Recargar la configuración de reverberación desde archivo.
  - [ ] OK    Fix: 

- **`returnOffset1`**
  - EN: Reverb return offset {name} ({unit}).
  - ES: Desplazamiento de retorno de reverberación {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset2`**
  - EN: Reverb return offset {name} ({unit}).
  - ES: Desplazamiento de retorno de reverberación {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset3`**
  - EN: Reverb return offset {name} ({unit}).
  - ES: Desplazamiento de retorno de reverberación {name} ({unit}).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Reverb Configuration to file (with backup).
  - ES: Guardar la configuración de reverberación en archivo (con copia de seguridad).
  - [ ] OK    Fix: 

## `reverbs.messages`

- **`backupLoaded`**
  - EN: Reverb configuration loaded from backup.
  - ES: Configuración reverb cargada desde respaldo.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Reverb configuration exported.
  - ES: Configuración reverb exportada.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Reverb configuration imported.
  - ES: Configuración reverb importada.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Reverb configuration loaded.
  - ES: Configuración reverb cargada.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Reverb configuration saved.
  - ES: Configuración reverb guardada.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ES: Error: {error}
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - ES: Por favor seleccione primero una carpeta de proyecto en System Config.
  - [ ] OK    Fix: 

## `sampler`

- **`exportFailed`**
  - EN: The sampler config could not be written to {path}.
  - ES: No se pudo escribir la configuración del sampler en {path}.
  - [ ] OK    Fix: 

- **`guide`**
  - EN: Select a cell on the grid to edit its properties.\nDouble-click to load a sample.\nUse Ctrl+Click to assign cells to the active set.
  - ES: Seleccione una celda en la cuadrícula para editar sus propiedades.\nDoble clic para cargar una muestra.\nUse Ctrl+Clic para asignar celdas al set activo.
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project's samples folder.
  - ES: No se pudo copiar {file} en la carpeta de samples del proyecto.
  - [ ] OK    Fix: 

- **`placeholder`**
  - EN: Sampler — coming soon
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabSetCueCreated`**
  - EN: QLab cue created: Input {channel} set "{name}"
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `sampler.grid`

- **`help`**
  - EN: Click = select\nShift = multi\nCtrl = set toggle\nDblClick = load
  - ES: Clic=seleccionar | Shift=multi | Ctrl=alternar set | DblClic=cargar
  - [ ] OK    Fix: 

## `sampler.messages`

- **`previewNotHeard`**
  - EN: Nothing would be heard: start processing or the binaural renderer first.
  - ES: No se oiría nada: inicie antes el procesamiento o el renderizador binaural.
  - [ ] OK    Fix: 

## `sampler.tooltips`

- **`addSet`**
  - EN: Create a new set. If cells are selected they will be assigned to it.
  - ES: Crear un nuevo set. Si hay celdas seleccionadas, se le asignarán.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Cell attenuation in dB (0 = no attenuation, -60 = silent)
  - ES: Atenuación de celda en dB (0 = sin atenuación, -60 = silencio)
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Remove the sample from the selected cell (long press)
  - ES: Quitar la muestra de la celda seleccionada (pulsación larga)
  - [ ] OK    Fix: 

- **`copy`**
  - EN: Copy selected cell or active set to clipboard
  - ES: Copiar la celda seleccionada o el set activo al portapapeles
  - [ ] OK    Fix: 

- **`deleteSet`**
  - EN: Delete the active set (long press)
  - ES: Eliminar el set activo (pulsación larga)
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export sampler configuration to file
  - ES: Exportar la configuración del sampler a un archivo
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import sampler configuration from file
  - ES: Importar la configuración del sampler desde un archivo
  - [ ] OK    Fix: 

- **`inOut`**
  - EN: Set the In/Out time range in milliseconds. Drag between thumbs to shift both.
  - ES: Establecer el rango de tiempo Entrada/Salida en milisegundos. Arrastrar entre los pomos para mover ambos.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load a sample file into the selected cell
  - ES: Cargar un archivo de muestra en la celda seleccionada
  - [ ] OK    Fix: 

- **`offset`**
  - EN: Offset position in meters (X, Y, Z) relative to the set position
  - ES: Desplazamiento de posición en metros (X, Y, Z) relativo a la posición del set
  - [ ] OK    Fix: 

- **`paste`**
  - EN: Paste clipboard data to selected cell or active set
  - ES: Pegar los datos del portapapeles en la celda seleccionada o el set activo
  - [ ] OK    Fix: 

- **`playMode`**
  - EN: Toggle between Sequential and Round-Robin playback
  - ES: Alternar entre reproducción Secuencial y Round-Robin
  - [ ] OK    Fix: 

- **`pressCurve`**
  - EN: Pressure response curve (0 = concave, 0.5 = linear, 1 = convex)
  - ES: Curva de respuesta de presión (0 = cóncava, 0,5 = lineal, 1 = convexa)
  - [ ] OK    Fix: 

- **`pressDir`**
  - EN: Toggle pressure direction: + = more pressure increases, - = decreases
  - ES: Alternar la dirección de presión: + = más presión aumenta, - = disminuye
  - [ ] OK    Fix: 

- **`pressHF`**
  - EN: Map finger pressure to high-frequency shelf attenuation
  - ES: Mapear la presión del dedo a la atenuación del shelving agudo
  - [ ] OK    Fix: 

- **`pressHeight`**
  - EN: Map finger pressure to vertical position (Z)
  - ES: Mapear la presión del dedo a la posición vertical (Z)
  - [ ] OK    Fix: 

- **`pressLevel`**
  - EN: Map finger pressure to output level
  - ES: Mapear la presión del dedo al nivel de salida
  - [ ] OK    Fix: 

- **`pressXY`**
  - EN: Map finger pressure to XY position movement
  - ES: Mapear la presión del dedo al desplazamiento de posición XY
  - [ ] OK    Fix: 

- **`pressXYScale`**
  - EN: Sensitivity: how far the source moves per pressure step
  - ES: Sensibilidad: cuánto se mueve la fuente por cada paso de presión
  - [ ] OK    Fix: 

- **`preview`**
  - EN: Preview the loaded sample
  - ES: Pre-escuchar la muestra cargada
  - [ ] OK    Fix: 

- **`renameSet`**
  - EN: Rename the active set
  - ES: Renombrar el set activo
  - [ ] OK    Fix: 

- **`setLevel`**
  - EN: Set output level in dB (0 = unity, -60 = silent)
  - ES: Establecer el nivel de salida en dB (0 = unidad, -60 = silencio)
  - [ ] OK    Fix: 

- **`setPos`**
  - EN: Set base position in meters (X, Y, Z)
  - ES: Establecer la posición base en metros (X, Y, Z)
  - [ ] OK    Fix: 

## `setAllInputs`

- **`warning`**
  - EN: Changes will apply to ALL inputs
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshot`

- **`godotNothingInScope`**
  - EN: Go.dot export: no parameters in scope
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`godotWriting`**
  - EN: Writing {count} parameters to Go.dot as one cue...
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportDone`**
  - EN: QLab export complete: {count} cues created
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportFailed`**
  - EN: QLab export failed for {targets}: no reply. The cues may be there without their group.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportStarted`**
  - EN: Writing {count} cues to QLab...
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabMemoText`**
  - EN: Run either of the following cues to recall or update this snapshot
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabNoTarget`**
  - EN: No QLab target configured
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope`

- **`clearSelectionTooltip`**
  - EN: Clear the snapshot selection: this grid, as it is now, becomes the scope of the next snapshot you store.
  - ES: Quitar la selección del snapshot: esta cuadrícula, tal como está, pasa a ser el filtro del próximo snapshot que se guarde.
  - [ ] OK    Fix: 

- **`noEffectChannels`**
  - EN: This session has no effect channels.
  - ES: Esta sesión no tiene canales de efectos.
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueBothTooltip`**
  - EN: Also create a QLab cue and a Go.dot cue to load this snapshot via OSC
  - ES: También crear un cue de QLab y un cue de Go.dot para cargar este snapshot vía OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueGoDotTooltip`**
  - EN: Also create a Go.dot cue to load this snapshot via OSC
  - ES: También crear un cue de Go.dot para cargar este snapshot vía OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueTooltip`**
  - EN: Also create a QLab cue to load this snapshot via OSC
  - ES: También crear un cue de QLab para cargar este snapshot vía OSC
  - [ ] OK    Fix: 

- **`writeToBothTooltip`**
  - EN: Save the snapshot, then write its scope to QLab and, as one cue, to Go.dot
  - ES: Guardar el snapshot y escribir su scope en QLab y, como un solo cue, en Go.dot
  - [ ] OK    Fix: 

- **`writeToGoDotTooltip`**
  - EN: Save the snapshot, then write its scope to Go.dot as one cue
  - ES: Guardar el snapshot y escribir su scope en Go.dot como un solo cue
  - [ ] OK    Fix: 

- **`writeToQLabTooltip`**
  - EN: Export scope to QLab instead of saving to file
  - ES: Exportar scope a QLab en lugar de guardar en archivo
  - [ ] OK    Fix: 

## `snapshotScope.buttons`

- **`updateSnapshotScopeTooltip`**
  - EN: Write the edited scope into the selected snapshot without re-saving its values. For 'When Saving' snapshots, stored values outside the new scope are removed (backup created first).
  - ES: Escribe el alcance editado en el snapshot seleccionado sin volver a guardar sus valores. Para snapshots 'When Saving', los valores almacenados fuera del nuevo alcance se eliminan (se crea una copia de seguridad primero).
  - [ ] OK    Fix: 

## `snapshotScope.midi`

- **`conflict`**
  - EN: Used by '{name}' (ch {ch}, note {note}) — pick another note to save.
  - ES: En uso por '{name}' (canal {ch}, nota {note}) — elija otra nota para guardar.
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: A note-on above velocity 64 on this channel and note recalls this snapshot. Note-offs and softer notes are ignored. Choose the MIDI input in Audio Interface ▸ Device Settings.
  - ES: Un note-on con velocidad superior a 64 en este canal y esta nota recupera este snapshot. Los note-off y las notas más suaves se ignoran. Elija la entrada MIDI en Audio Interface ▸ Device Settings.
  - [ ] OK    Fix: 

## `snapshotScope.templates`

- **`deleteTooltip`**
  - EN: Delete the selected template
  - ES: Eliminar la plantilla seleccionada
  - [ ] OK    Fix: 

- **`errorTitle`**
  - EN: Scope Template Error
  - ES: Error de plantilla de alcance
  - [ ] OK    Fix: 

- **`overwriteWarning`**
  - EN: A template with this name already exists — it will be overwritten.
  - ES: Ya existe una plantilla con este nombre — se sobrescribirá.
  - [ ] OK    Fix: 

- **`reloadTooltip`**
  - EN: Replace the grid with the selected template (apply mode is not changed)
  - ES: Sustituir la cuadrícula por la plantilla seleccionada (el modo de aplicación no cambia)
  - [ ] OK    Fix: 

- **`storeMessage`**
  - EN: Enter a name for this scope template:
  - ES: Introduzca un nombre para esta plantilla de alcance:
  - [ ] OK    Fix: 

- **`storeTitle`**
  - EN: Store Scope Template
  - ES: Guardar plantilla de alcance
  - [ ] OK    Fix: 

- **`storeTooltip`**
  - EN: Save the current grid as a new template
  - ES: Guardar la cuadrícula actual como plantilla nueva
  - [ ] OK    Fix: 

- **`updateTooltip`**
  - EN: Overwrite the selected template with the current grid
  - ES: Sobrescribir la plantilla seleccionada con la cuadrícula actual
  - [ ] OK    Fix: 

## `systemConfig.binauralSofa`

- **`noProject`**
  - EN: Open a project first to import SOFA files
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `systemConfig.channelList`

- **`deleteConfirm`**
  - EN: Remove
  - ES: Eliminar
  - [ ] OK    Fix: 

- **`deleteMessage`**
  - EN: Remove input channel {number}? Its settings are discarded. On a fresh session the remaining channels renumber to follow the display order; once the session is in use its number is retired as a gap and the others keep theirs, so the patch, snapshots, QLab cues and DAW plug-in mappings stay valid.
  - ES: ¿Eliminar el canal de entrada {number}? Sus ajustes se descartan. En una sesión nueva los canales restantes se renumeran siguiendo el orden de visualización; en cuanto la sesión está en uso, su número queda retirado como hueco y los demás conservan los suyos, así que el patch, los snapshots, los cues de QLab y las asignaciones DAW siguen siendo válidos.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Input Channel
  - ES: Eliminar canal de entrada
  - [ ] OK    Fix: 

- **`dragHint`**
  - EN: Drag a channel to change the order.
  - ES: Arrastra un canal para cambiar el orden.
  - [ ] OK    Fix: 

- **`dragHintFresh`**
  - EN: Fresh session: this order becomes the channel numbering, and the patch is laid out to match it. Arrange stereo and mono channels now, before anything is saved or patched.
  - ES: Sesión nueva: este orden se convierte en la numeración de canales y el patch se dispone a juego. Coloque ahora los canales estéreo y mono, antes de guardar o patchear nada.
  - [ ] OK    Fix: 

- **`dragHintInUse`**
  - EN: Session in use: numbers are permanent. Reordering changes only what you see — each channel keeps its hardware inputs, and snapshots, cues and remotes keep pointing at the same channel. The patch matrix will no longer read as a straight diagonal.
  - ES: Sesión en uso: los números son permanentes. Reordenar solo cambia lo que se ve — cada canal conserva sus entradas de hardware, y los snapshots, cues y remotos siguen apuntando al mismo canal. La matriz de patch dejará de leerse como una diagonal.
  - [ ] OK    Fix: 

- **`fromFile`**
  - EN: From file...
  - ES: Desde archivo...
  - [ ] OK    Fix: 

- **`fromFileHelp`**
  - EN: Adopt the channel numbers or order from a saved system or input config, without loading anything else.
  - ES: Adoptar los números o el orden de canales de una config de sistema o de entradas guardada, sin cargar nada más.
  - [ ] OK    Fix: 

- **`fromFileTitle`**
  - EN: Take the channel list from a saved config
  - ES: Tomar la lista de canales de una config guardada
  - [ ] OK    Fix: 

- **`mono`**
  - EN: Mono
  - ES: Mono
  - [ ] OK    Fix: 

- **`status`**
  - EN: {mono} mono + {stereo} stereo
  - ES: {mono} mono + {stereo} estéreo
  - [ ] OK    Fix: 

- **`stereo`**
  - EN: Stereo
  - ES: Estéreo
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Input Channels
  - ES: Organizar canales de entrada
  - [ ] OK    Fix: 

## `systemConfig.dialogs`

- **`channelIdentity.alreadyMatches`**
  - EN: The channel list already matches {file}.
  - ES: La lista de canales ya coincide con {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.cancelled`**
  - EN: Load cancelled: channel list not reconciled.
  - ES: Carga cancelada: lista de canales sin reconciliar.
  - [ ] OK    Fix: 

- **`channelIdentity.conflictOnly`**
  - EN: The lists conflict, so nothing can be adopted safely. Loading this file would do the following:
  - ES: Las listas están en conflicto, no se puede adoptar nada con seguridad. Cargar este archivo haría lo siguiente:
  - [ ] OK    Fix: 

- **`channelIdentity.fixFailed`**
  - EN: Could not reconcile the channel list: {error}
  - ES: No se pudo reconciliar la lista de canales: {error}
  - [ ] OK    Fix: 

- **`channelIdentity.fixed`**
  - EN: Channel list now matches {file}.
  - ES: La lista de canales ahora coincide con {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.intro`**
  - EN: {file} describes a different channel list than this session.
  - ES: {file} describe una lista de canales distinta de esta sesión.
  - [ ] OK    Fix: 

- **`channelIdentity.lineAdded`**
  - EN:   #{number} ({type}) is created with default settings
  - ES:   #{number} ({type}) se crea con ajustes por defecto
  - [ ] OK    Fix: 

- **`channelIdentity.lineAddedFromFile`**
  - EN:   #{number} ({type}) comes back with the settings of the file
  - ES:   #{number} ({type}) vuelve con los ajustes del archivo
  - [ ] OK    Fix: 

- **`channelIdentity.lineMore`**
  - EN:   ... and {n} more
  - ES:   ... y {n} más
  - [ ] OK    Fix: 

- **`channelIdentity.linePatch`**
  - EN:   {channel}: saved on hardware input(s) {file}, now on {live}
  - ES:   {channel}: guardado en la entrada {file}, ahora en {live}
  - [ ] OK    Fix: 

- **`channelIdentity.lineRemoved`**
  - EN:   {channel} is removed with its settings
  - ES:   {channel} se elimina con sus ajustes
  - [ ] OK    Fix: 

- **`channelIdentity.lineRetyped`**
  - EN:   {channel} becomes {newType} and keeps its current settings
  - ES:   {channel} pasa a ser {newType} y conserva sus ajustes actuales
  - [ ] OK    Fix: 

- **`channelIdentity.lineRowsCross`**
  - EN:   hardware inputs stay with their row position, so every moved channel gets another channel's inputs
  - ES:   las entradas de hardware se quedan en su posición de fila, así que cada canal movido recibe las entradas de otro
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnyway`**
  - EN: Load anyway applies the file's list by channel NUMBER:
  - ES: Cargar de todos modos aplica la lista del archivo por NÚMERO de canal:
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnywayButton`**
  - EN: Load anyway
  - ES: Cargar de todos modos
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentity`**
  - EN: {file} was saved by an older version and carries only a channel count ({count}); this session has {liveCount}. The current channel list is kept and the file's hardware patch is applied by row position; {delta}.
  - ES: {file} fue guardado por una versión anterior y solo contiene un número de canales ({count}); esta sesión tiene {liveCount}. Se conserva la lista actual y el patch del archivo se aplica por posición de fila; {delta}.
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityAppend`**
  - EN: {n} mono channel(s) are appended
  - ES: se añaden {n} canales mono
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityKeep`**
  - EN: no channel is added or removed
  - ES: no se añade ni elimina ningún canal
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityRemove`**
  - EN: the {n} highest-numbered channel(s) are removed: {channels}
  - ES: se eliminan los {n} canales de número más alto: {channels}
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityShort`**
  - EN: {file} carries no channel list to adopt (saved by an older version).
  - ES: {file} no contiene una lista de canales que adoptar (versión anterior).
  - [ ] OK    Fix: 

- **`channelIdentity.notAConfig`**
  - EN: {file} is not a system or input config file.
  - ES: {file} no es un archivo de config de sistema o de entradas.
  - [ ] OK    Fix: 

- **`channelIdentity.notUndoable`**
  - EN: None of this can be undone, and it clears the undo history of every tab.
  - ES: Nada de esto se puede deshacer, y se borra el historial de deshacer de todas las pestañas.
  - [ ] OK    Fix: 

- **`channelIdentity.pairAdvice`**
  - EN: This happens when one of the two was stored on its own. Load anyway, check the channels, then store the complete config to bring the two back in step. Do not store before the show is loaded: that would replace it.
  - ES: Esto ocurre cuando uno de los dos se guardó por separado. Elija «Cargar de todos modos», compruebe los canales y después guarde la configuración completa para volver a sincronizarlos. No guarde antes de cargar el espectáculo: lo reemplazaría.
  - [ ] OK    Fix: 

- **`channelIdentity.pairLine`**
  - EN:   {channel} becomes #{newNumber}
  - ES:   {channel} pasa a ser #{newNumber}
  - [ ] OK    Fix: 

- **`channelIdentity.pairMismatch`**
  - EN: system.xml and inputs.xml in this project disagree about the channel list. system.xml decides the numbers, types and hardware patch; inputs.xml then decides settings, types and order:
  - ES: system.xml e inputs.xml de este proyecto no coinciden en la lista de canales. system.xml decide números, tipos y patch; inputs.xml decide después ajustes, tipos y orden:
  - [ ] OK    Fix: 

- **`channelIdentity.patchOnly`**
  - EN: Same channel list, but it was saved under a different patching:
  - ES: Misma lista de canales, pero guardada con otro patch:
  - [ ] OK    Fix: 

- **`channelIdentity.proceed`**
  - EN: Proceed
  - ES: Continuar
  - [ ] OK    Fix: 

- **`channelIdentity.rearrangeFirst`**
  - EN: Rearrange first
  - ES: Reordenar primero
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOffer`**
  - EN: The arrangement matches position by position — the same mono and stereo channels in the same places — but the channel numbers differ.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs, and is renumbered to the file's number for that position:
  - ES: La disposición coincide posición por posición — los mismos canales mono y estéreo en los mismos lugares — pero los números difieren.\n\nTomar los números del archivo: cada canal conserva su lugar, sus ajustes y sus entradas de hardware, y recibe el número del archivo para esa posición:
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOfferHw`**
  - EN: Matched by hardware input, these channels appear to be the same ones under different numbers.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs; only its number changes, so snapshots, cues and OSC that use the file's numbers reach the right channels:
  - ES: Por sus entradas de hardware, estos canales parecen ser los mismos con otros números.\n\nTomar los números del archivo: cada canal conserva su lugar, sus ajustes y sus entradas de hardware; solo cambia su número, para que los snapshots, cues y OSC que usan los números del archivo lleguen a los canales correctos:
  - [ ] OK    Fix: 

- **`channelIdentity.reorderOffer`**
  - EN: The same channels are in a different order.\n\nRearrange first: the channels are moved to the file's order and keep their numbers, settings and hardware inputs.
  - ES: Los mismos canales en distinto orden.\n\nReordenar primero: los canales se colocan en el orden del archivo y conservan sus números, ajustes y entradas de hardware.
  - [ ] OK    Fix: 

- **`channelIdentity.stillDiffers`**
  - EN: The channel list still differs from {file} after reconciling; load cancelled.
  - ES: La lista de canales sigue difiriendo de {file} tras reconciliar; carga cancelada.
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbers`**
  - EN: Take the file's numbers
  - ES: Tomar los números del archivo
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbersHw`**
  - EN: Take the file's numbers (by hardware input)
  - ES: Tomar los números del archivo (por entrada de hardware)
  - [ ] OK    Fix: 

- **`channelIdentity.title`**
  - EN: Channel list differs from the file
  - ES: La lista de canales difiere del archivo
  - [ ] OK    Fix: 

- **`copyShowFiles.copy`**
  - EN: Copy them
  - ES: Copiarlos
  - [ ] OK    Fix: 

- **`copyShowFiles.leave`**
  - EN: Leave them
  - ES: Dejarlos
  - [ ] OK    Fix: 

- **`copyShowFiles.message`**
  - EN: The show uses files that are kept in its project folder: impulse responses, samples, SOFA files and snapshots. The new folder has none of them.\n\n{count} files, {size}, in:\n{from}\n\nLeft behind, the convolution reverb goes silent as soon as the folder is changed, and samples and snapshots are not found.
  - ES: El espectáculo usa archivos guardados en su carpeta de proyecto: respuestas al impulso, muestras, archivos SOFA y snapshots. La nueva carpeta no tiene ninguno.\n\n{count} archivos, {size}, en:\n{from}\n\nSin ellos, la reverberación por convolución enmudece en cuanto se cambia de carpeta, y no se encuentran las muestras ni los snapshots.
  - [ ] OK    Fix: 

- **`copyShowFiles.title`**
  - EN: Copy the show's files too?
  - ES: ¿Copiar también los archivos del espectáculo?
  - [ ] OK    Fix: 

- **`exportSystemConfig`**
  - EN: Export System Configuration
  - ES: Exportar configuración del sistema
  - [ ] OK    Fix: 

- **`importSystemConfig`**
  - EN: Import System Configuration
  - ES: Importar configuración del sistema
  - [ ] OK    Fix: 

- **`reduce`**
  - EN: Reduce
  - ES: Reducir
  - [ ] OK    Fix: 

- **`reduceEffectChannels.message`**
  - EN: Reducing from {current} to {new} effects channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - ES: Reducir de {current} a {new} canales de efectos eliminará la configuración de los canales {channels}.\n\nEsta acción no se puede deshacer.
  - [ ] OK    Fix: 

- **`reduceEffectChannels.title`**
  - EN: Reduce Effects Channels?
  - ES: ¿Reducir canales de efectos?
  - [ ] OK    Fix: 

- **`reduceInputChannels.messageList`**
  - EN: The last channel(s) of that type in the display order will be removed, with their settings:\n\n{rows}\n\nOnce the session is in use their numbers are retired and the remaining channels keep theirs, so the patch, snapshots and cues stay valid.\n\nThis cannot be undone, and it clears the undo history of every tab.
  - ES: Se eliminarán los últimos canales de ese tipo en el orden de visualización, con sus ajustes:\n\n{rows}\n\nUna vez la sesión está en uso, sus números se retiran y los demás canales conservan los suyos, para que el patch, los snapshots y los cues sigan siendo válidos.\n\nEsto no se puede deshacer y borra el historial de deshacer de todas las pestañas.
  - [ ] OK    Fix: 

- **`reduceInputChannels.row`**
  - EN:   {channel}
  - ES:   {channel}
  - [ ] OK    Fix: 

- **`reduceInputChannels.title`**
  - EN: Reduce Input Channels?
  - ES: ¿Reducir Input Channels?
  - [ ] OK    Fix: 

- **`reduceOutputChannels.message`**
  - EN: Reducing from {current} to {new} output channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - ES: Reducir de {current} a {new} canales de salida eliminará la configuración de los canales {channels}.\n\nEsta acción no se puede deshacer.
  - [ ] OK    Fix: 

- **`reduceOutputChannels.title`**
  - EN: Reduce Output Channels?
  - ES: ¿Reducir Output Channels?
  - [ ] OK    Fix: 

- **`reduceReverbChannels.message`**
  - EN: Reducing from {current} to {new} reverb channels will remove settings for channels {start} to {end}.\n\nThis cannot be undone.
  - ES: Reducir de {current} a {new} canales de reverb eliminará la configuración de los canales {start} a {end}.\n\nEsta acción no se puede deshacer.
  - [ ] OK    Fix: 

- **`reduceReverbChannels.title`**
  - EN: Reduce Reverb Channels?
  - ES: ¿Reducir Reverb Channels?
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - ES: Seleccionar carpeta del proyecto
  - [ ] OK    Fix: 

- **`storeOverUnopened.message`**
  - EN: This folder holds a show that has not been opened since the app was started:\n{folder}\n\nStoring now replaces it with what is on the screen. To work on that show, cancel and use Reload Complete Configuration first.\n\nThe files that are replaced are kept in the folder's backups.
  - ES: Esta carpeta contiene un espectáculo que no se ha abierto desde que se inició la aplicación:\n{folder}\n\nGuardar ahora lo reemplaza por lo que hay en pantalla. Para trabajar en ese espectáculo, cancele y use primero Reload Complete Configuration.\n\nLos archivos reemplazados se conservan en las copias de seguridad de la carpeta.
  - [ ] OK    Fix: 

- **`storeOverUnopened.replace`**
  - EN: Replace it
  - ES: Reemplazarlo
  - [ ] OK    Fix: 

- **`storeOverUnopened.title`**
  - EN: Replace the show in this folder?
  - ES: ¿Reemplazar el espectáculo de esta carpeta?
  - [ ] OK    Fix: 

## `systemConfig.effectList`

- **`deleteMessage`**
  - EN: Remove effects channel {number} ({name})? Its chain, its settings and the sends into it and from it are discarded. The other channels keep theirs, and once the session is in use also their numbers.
  - ES: ¿Eliminar el canal de efectos {number} ({name})? Su cadena, sus ajustes y los envíos que entran y salen de él se descartan. Los demás canales conservan los suyos y, en cuanto la sesión está en uso, también sus números.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Effects Channel
  - ES: Eliminar canal de efectos
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag effects channels to change their order; select several to move them together. Fresh session: the numbers follow this order. Sends and mutes always stay with their channel.
  - ES: Arrastra los canales de efectos para cambiar su orden; selecciona varios para moverlos juntos. Sesión nueva: los números siguen este orden. Los envíos y los mutes se quedan siempre con su canal.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag effects channels to change their order; select several to move them together. Session in use: numbers are permanent, and a new channel gets the next free one wherever you put it. Each channel keeps its chain, its mutes and the sends into it and from it, and snapshots, cues and remotes keep pointing at it.
  - ES: Arrastra los canales de efectos para cambiar su orden; selecciona varios para moverlos juntos. Sesión en uso: los números son permanentes, y un canal nuevo recibe el siguiente libre lo pongas donde lo pongas. Cada canal conserva su cadena, sus mutes y los envíos que entran y salen de él, y los snapshots, cues y remotos siguen apuntando a él.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} effects channels
  - ES: {count} canales de efectos
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Effects Channels
  - ES: Organizar canales de efectos
  - [ ] OK    Fix: 

## `systemConfig.help`

- **`algorithm`**
  - EN: Select the rendering algorithm from the menu.
  - ES: Seleccione el algoritmo de renderizado del menú.
  - [ ] OK    Fix: 

- **`audioPatch`**
  - EN: Opens the Audio Interface and Patching Window.
  - ES: Abre la ventana de interfaz de audio y enrutamiento.
  - [ ] OK    Fix: 

- **`binauralAdvanced`**
  - EN: Open the listener geometry panel: lateral offset, ear height, head radius, listener angle, and manual head orientation (used when no tracker is active).
  - ES: Abrir el panel de geometría del oyente: desplazamiento lateral, altura de oídos, radio de cabeza, ángulo del oyente y orientación manual de la cabeza (se usa cuando no hay tracker activo).
  - [ ] OK    Fix: 

- **`binauralAdvancedClose`**
  - EN: Close the listener geometry panel.
  - ES: Cerrar el panel de geometría del oyente.
  - [ ] OK    Fix: 

- **`binauralAngle`**
  - EN: Where the listener SITS on a circle around the stage origin (degrees, 0 = the audience side, straight in front of the stage). They always face the origin, so this does not turn the head — it walks the listener around the room, changing the distance to every source. To turn the head, use Head Yaw (or Orientation Y/P/R in the Listener Geometry panel). Yaw is measured from this seat, so changing Orbit also re-aims a head tracker’s zero.
  - ES: Rotación horizontal de la vista del oyente binaural (grados, 0 = mirando al escenario).
  - [ ] OK    Fix: 

- **`binauralAtten`**
  - EN: Overall level offset for binaural output (dB).
  - ES: Desplazamiento de nivel global para la salida binaural (dB).
  - [ ] OK    Fix: 

- **`binauralAttitude`**
  - EN: Live head attitude from the active tracker (yaw, pitch, roll in degrees). Shows 'no face tracked' while the webcam does not see you.
  - ES: Actitud de cabeza en directo del tracker activo (giro, inclinación, balanceo en grados). Muestra 'no face tracked' mientras la webcam no le ve.
  - [ ] OK    Fix: 

- **`binauralDelay`**
  - EN: Additional delay for binaural output (milliseconds).
  - ES: Retardo adicional para la salida binaural (milisegundos).
  - [ ] OK    Fix: 

- **`binauralDistance`**
  - EN: Distance of binaural listener from stage origin (meters).
  - ES: Distancia del oyente binaural desde el origen del escenario (metros).
  - [ ] OK    Fix: 

- **`binauralEnable`**
  - EN: Enable or disable the binaural renderer processing.
  - ES: Activar o desactivar el procesamiento del renderizador binaural.
  - [ ] OK    Fix: 

- **`binauralHeadRadius`**
  - EN: Head radius for the structural HRTF model (centimeters). Larger heads produce larger interaural time differences.
  - ES: Radio de la cabeza para el modelo HRTF estructural (centímetros). Cabezas más grandes producen mayores diferencias interaurales de tiempo.
  - [ ] OK    Fix: 

- **`binauralHeight`**
  - EN: Ear height of the binaural listener (meters). HRTF modes only.
  - ES: Altura de oídos del oyente binaural (metros). Solo en los modos HRTF.
  - [ ] OK    Fix: 

- **`binauralListenerX`**
  - EN: Sideways offset of the binaural listener from the seat Orbit and Distance place them at (meters, positive = to the listener’s right). HRTF modes only.
  - ES: Desplazamiento lateral del oyente binaural respecto al asiento que fijan Orbit y Listener Distance (metros, positivo = a la derecha del oyente). Solo en los modos HRTF.
  - [ ] OK    Fix: 

- **`binauralMode`**
  - EN: Binaural rendering algorithm: ORTF (legacy) virtual microphone pair, Structural HRTF (parametric head model), or SOFA file (measured HRTFs).
  - ES: Algoritmo de render binaural: ORTF (heredado), par de micrófonos virtuales; HRTF estructural (modelo paramétrico de cabeza); o archivo SOFA (HRTF medidas).
  - [ ] OK    Fix: 

- **`binauralOrientation`**
  - EN: Manual head orientation offsets from facing the origin: yaw, pitch, roll (degrees). These turn the head on the spot — unlike Orbit, which moves the seat. Ignored while a head tracker is active.
  - ES: Desfases manuales de orientación de la cabeza respecto a mirar al origen: giro, inclinación, balanceo (grados). Giran la cabeza sobre sí misma — a diferencia de Orbit, que mueve el asiento. Se ignoran mientras hay un head tracker activo.
  - [ ] OK    Fix: 

- **`binauralOutput`**
  - EN: Select output channel pair for binaural monitoring. Off disables binaural output.
  - ES: Seleccionar el par de canales de salida para el monitoreo binaural. Off desactiva la salida binaural.
  - [ ] OK    Fix: 

- **`binauralSetZero`**
  - EN: Look at the stage center, then click to calibrate the head tracker's zero orientation. Webcam tracking takes a moment to start after selecting it.
  - ES: Mire al centro del escenario y pulse para calibrar la orientación cero del head tracker. El seguimiento por webcam tarda un momento en arrancar tras seleccionarlo.
  - [ ] OK    Fix: 

- **`binauralSofa`**
  - EN: HRTF set for the SOFA render mode: the built-in SADIE II KU100 or a custom SOFA file stored in the project's sofa folder.
  - ES: Conjunto de HRTF para el modo de render SOFA: el SADIE II KU100 integrado o un archivo SOFA propio guardado en la carpeta sofa del proyecto.
  - [ ] OK    Fix: 

- **`binauralTracker`**
  - EN: Head orientation source: manual (yaw/pitch/roll controls) or a connected head tracker. Tracker attitude bypasses parameter damping for immediate response.
  - ES: Fuente de orientación de la cabeza: manual (controles de giro/inclinación/balanceo) o un head tracker conectado. La actitud del tracker se salta el suavizado de parámetros para una respuesta inmediata.
  - [ ] OK    Fix: 

- **`binauralYaw`**
  - EN: Turns the listener’s head on the spot, without moving the seat (degrees, 0 = facing the stage origin, positive = turning right). Mirrors the live tracked yaw and is locked while a head tracker is active. HRTF modes only.
  - ES: Gira la cabeza del oyente sobre sí misma, sin mover el asiento (grados, 0 = mirando al origen del escenario, positivo = girando a la derecha). Refleja el giro seguido en directo y queda bloqueado mientras hay un head tracker activo. Solo en los modos HRTF.
  - [ ] OK    Fix: 

- **`clearSolo`**
  - EN: Clear all input solo states.
  - ES: Borrar todos los estados de solo de las entradas.
  - [ ] OK    Fix: 

- **`colorScheme`**
  - EN: Select the color scheme: Default (dark gray), Black (pure black for OLED displays), or Light (daytime use).
  - ES: Seleccione el esquema de color: Por defecto (gris oscuro), Negro (negro puro para pantallas OLED), o Claro (uso diurno).
  - [ ] OK    Fix: 

- **`copySystemInfo`**
  - EN: Copy detailed system information to the clipboard for support requests.
  - ES: Copiar información detallada del sistema al portapapeles para solicitudes de soporte.
  - [ ] OK    Fix: 

- **`diagnosticsToggle`**
  - EN: Long-press to show or hide the diagnostic tools (export logs, open log folder, copy system info, report issue).
  - ES: Pulsación larga para mostrar u ocultar las herramientas de diagnóstico (exportar registros, abrir carpeta de registros, copiar información del sistema, reportar problema).
  - [ ] OK    Fix: 

- **`dialsAndButtons`**
  - EN: Select the hardware controller for dials and buttons: Stream Deck+.
  - ES: Seleccionar el controlador hardware para diales y botones: Stream Deck+.
  - [ ] OK    Fix: 

- **`domeElevation`**
  - EN: Dome elevation angle: 180 = hemisphere, 360 = full sphere.
  - ES: Ángulo de elevación de la cúpula: 180 = hemisferio, 360 = esfera completa.
  - [ ] OK    Fix: 

- **`editChannels`**
  - EN: Arrange the input channels: drag to interleave mono and stereo channels in any order, or remove a specific channel. On a fresh session the numbers follow the display order; they become permanent once the session is in use — a project loaded, the Inputs or Map tab opened, the patch window opened, a snapshot stored, or external control connected. From then on a channel keeps its number wherever you drag it and a removed number is retired as a gap, so the patch, snapshots, QLab cues and DAW plug-in mappings never break. Locked when DSP is running.
  - ES: Organizar los canales de entrada: arrastra para intercalar mono y estéreo en cualquier orden, o elimina un canal concreto. En una sesión nueva los números siguen el orden de visualización; se vuelven permanentes en cuanto la sesión está en uso — un proyecto cargado, la pestaña Inputs o Map abierta, la ventana de patch abierta, un snapshot guardado o un control externo conectado. A partir de ahí un canal conserva su número allá donde lo arrastres y un número eliminado queda retirado como hueco — el patch, los snapshots, los cues de QLab y las asignaciones del plug-in DAW nunca se rompen. Bloqueado mientras el DSP está en marcha.
  - [ ] OK    Fix: 

- **`editEffects`**
  - EN: Arrange the effects channels: drag to change their order, add one anywhere in the list, or remove a specific one. Sends and mutes stay with each channel. Locked when DSP is running.
  - ES: Organizar los canales de efectos: arrastra para cambiar su orden, añade uno en cualquier lugar de la lista o elimina uno concreto. Los envíos y los mutes se quedan con cada canal. Bloqueado cuando el DSP está en marcha.
  - [ ] OK    Fix: 

- **`editOutputs`**
  - EN: Arrange the outputs: drag to change their order, add one anywhere in the list, or remove a specific one. Mutes and the hardware patch stay with each speaker. Locked when DSP is running.
  - ES: Organizar las salidas: arrastra para cambiar su orden, añade una en cualquier lugar de la lista o elimina una concreta. Los mutes y el patch de hardware se quedan con cada altavoz. Bloqueado cuando el DSP está en marcha.
  - [ ] OK    Fix: 

- **`exportLogs`**
  - EN: Export diagnostic logs to a zip file for debugging or support.
  - ES: Exportar los registros de diagnóstico a un archivo zip para depuración o soporte.
  - [ ] OK    Fix: 

- **`exportSystem`**
  - EN: Export System Configuration to file (with file explorer window).
  - ES: Exporta la configuración del sistema a un archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`gpuPipelineDepth`**
  - EN: GPU pipeline depth in audio blocks. Adds depth x buffer/sample-rate of constant latency (pre-subtracted from WFS delays) and absorbs GPU stalls of the same length: deeper = immune to desktop/UI hiccups, shallower = lower latency. Applies live. Default 4.
  - ES: Profundidad del pipeline GPU en bloques de audio. Añade depth x búfer/frecuencia de muestreo de latencia constante (pre-restada de los retardos WFS) y absorbe pausas de la GPU de la misma duración: más profundo = inmune a tirones del escritorio/IU, menos profundo = menor latencia. Se aplica en directo. Predeterminado 4.
  - [ ] OK    Fix: 

- **`haasEffect`**
  - EN: Hass Effect to apply to the system. Will take into account the Latency Compensations (System, Input and Output).
  - ES: Efecto Haas a aplicar al sistema. Tiene en cuenta las compensaciones de latencia (sistema, entrada y salida).
  - [ ] OK    Fix: 

- **`importSystem`**
  - EN: Import System Configuration from file (with file explorer window).
  - ES: Importa la configuración del sistema desde un archivo (con explorador de archivos).
  - [ ] OK    Fix: 

- **`inputChannels`**
  - EN: Number of mono input channels. Raising the count appends channels after the last one; lowering it removes the highest-numbered mono channels. Locked when DSP is running.
  - ES: Número de canales de entrada mono. Aumentar añade canales después del último; reducir elimina los canales mono con los números más altos. Bloqueado mientras el DSP está en marcha.
  - [ ] OK    Fix: 

- **`language`**
  - EN: Select the user interface language. Changes take full effect after restarting the application.
  - ES: Seleccione el idioma de la interfaz de usuario. Los cambios tienen efecto completo después de reiniciar la aplicación.
  - [ ] OK    Fix: 

- **`levelMeter`**
  - EN: Opens the Level Meter Window.
  - ES: Abre la ventana de medidores de nivel.
  - [ ] OK    Fix: 

- **`lightpadSetup`**
  - EN: Display the connected Roli Lightpads and allow for splitting them in 4 smaller pads.
  - ES: Mostrar los Roli Lightpads conectados y permitir dividirlos en 4 pads más pequeños.
  - [ ] OK    Fix: 

- **`masterLevel`**
  - EN: Master Level (affects all outputs).
  - ES: Master Level (afecta a todas las salidas).
  - [ ] OK    Fix: 

- **`openLogFolder`**
  - EN: Open the application's log folder in the system file explorer.
  - ES: Abrir la carpeta de registros de la aplicación en el explorador de archivos del sistema.
  - [ ] OK    Fix: 

- **`originCenter`**
  - EN: Set origin to center of stage volume. Typical for Spherical Dome setups.
  - ES: Establece el origen en el centro del volumen del escenario. Típico para configuraciones de Cúpula Esférica.
  - [ ] OK    Fix: 

- **`originCenterGround`**
  - EN: Set origin to center of stage at ground level. Typical for Surround or Cylindrical setups.
  - ES: Establece el origen en el centro del escenario a nivel del suelo. Típico para configuraciones Surround o Cilíndricas.
  - [ ] OK    Fix: 

- **`originDepth`**
  - EN: Origin Y offset from stage center (0 = centered, negative = front/downstage).
  - ES: Desplazamiento Y del origen desde el centro del escenario (0 = centrado, negativo = frente/proscenio).
  - [ ] OK    Fix: 

- **`originDismissInputs`**
  - EN: Long press to dismiss and keep current input positions.
  - ES: Pulsación larga para descartar y mantener las posiciones actuales de las entradas.
  - [ ] OK    Fix: 

- **`originDismissOutputs`**
  - EN: Long press to dismiss and keep current output positions.
  - ES: Pulsación larga para descartar y mantener las posiciones actuales de las salidas.
  - [ ] OK    Fix: 

- **`originDismissReverbs`**
  - EN: Long press to dismiss and keep current reverb positions.
  - ES: Pulsación larga para descartar y mantener las posiciones actuales de las reverbs.
  - [ ] OK    Fix: 

- **`originFront`**
  - EN: Set origin to front center of stage. Typical for frontal stages.
  - ES: Establece el origen en el centro frontal del escenario. Típico para escenarios frontales.
  - [ ] OK    Fix: 

- **`originHeight`**
  - EN: Origin Z offset from floor (0 = floor level, positive = above floor).
  - ES: Desplazamiento Z del origen desde el suelo (0 = nivel del suelo, positivo = sobre el suelo).
  - [ ] OK    Fix: 

- **`originShiftInputs`**
  - EN: Long press to shift all input positions by the origin change.
  - ES: Pulsación larga para desplazar todas las posiciones de entrada según el cambio de origen.
  - [ ] OK    Fix: 

- **`originShiftOutputs`**
  - EN: Long press to shift all output positions by the origin change.
  - ES: Pulsación larga para desplazar todas las posiciones de salida según el cambio de origen.
  - [ ] OK    Fix: 

- **`originShiftReverbs`**
  - EN: Long press to shift all reverb positions by the origin change.
  - ES: Pulsación larga para desplazar todas las posiciones de reverb según el cambio de origen.
  - [ ] OK    Fix: 

- **`originWidth`**
  - EN: Origin X offset from stage center (0 = centered, negative = left).
  - ES: Desplazamiento X del origen desde el centro del escenario (0 = centrado, negativo = izquierda).
  - [ ] OK    Fix: 

- **`outputChannels`**
  - EN: Number of Output Channels.
  - ES: Número de Output Channels.
  - [ ] OK    Fix: 

- **`positionControl`**
  - EN: Select the hardware controller for position control: Space Mouse, Joystick, or Game Pad. With a Space Mouse, holding Shift on a stereo input turns twist into the stereo axis and push/pull into the stereo width.
  - ES: Seleccionar el controlador hardware para el control de posición: Space Mouse, Joystick o gamepad. Con un Space Mouse, mantener Shift en una entrada estéreo convierte el giro en el eje estéreo y empujar/tirar en la anchura estéreo.
  - [ ] OK    Fix: 

- **`processing`**
  - EN: Lock all I/O parameters and start the DSP. Long press to stop the DSP.
  - ES: Bloquea todos los parámetros de E/S e inicia el DSP. Mantenga presionado para detener el DSP.
  - [ ] OK    Fix: 

- **`quickLongPress`**
  - EN: Long press duration. Instead of confirmation windows this software uses long presses.
  - ES: Duración de la pulsación larga. En lugar de ventanas de confirmación, este software utiliza pulsaciones largas.
  - [ ] OK    Fix: 

- **`reloadComplete`**
  - EN: Reload Complete Configuration from files.
  - ES: Recarga la configuración completa desde archivos.
  - [ ] OK    Fix: 

- **`reloadCompleteBackup`**
  - EN: Reload Complete Configuration from backup files.
  - ES: Recarga la configuración completa desde archivos de respaldo.
  - [ ] OK    Fix: 

- **`reloadSystem`**
  - EN: Reload System Configuration from file.
  - ES: Recarga la configuración del sistema desde archivo.
  - [ ] OK    Fix: 

- **`reloadSystemBackup`**
  - EN: Reload System Configuration from backup file.
  - ES: Recarga la configuración del sistema desde archivo de respaldo.
  - [ ] OK    Fix: 

- **`remoteSetup`**
  - EN: Select the number of pads in the Remote's XY Pads tab.
  - ES: Seleccionar el número de pads en la pestaña XY Pads del Remote.
  - [ ] OK    Fix: 

- **`reportIssue`**
  - EN: Open the WFS-DIY GitHub issues page in your default browser.
  - ES: Abrir la página de issues de WFS-DIY en GitHub en el navegador predeterminado.
  - [ ] OK    Fix: 

- **`reverbChannels`**
  - EN: Number of Reverb Channels.
  - ES: Número de Reverb Channels.
  - [ ] OK    Fix: 

- **`sampler`**
  - EN: Enable or disable the Sampler feature for input channels.
  - ES: Activar o desactivar la función Sampler para los canales de entrada. Seleccionar el controlador: Lightpad o Mando.
  - [ ] OK    Fix: 

- **`screenReader`**
  - EN: Enable or disable screen reader announcements. When enabled, parameter names and values are announced on hover, and help text is read after a few seconds.
  - ES: Activa o desactiva los anuncios del lector de pantalla. Cuando está activado, los nombres y valores de los parámetros se anuncian al pasar el cursor, y el texto de ayuda se lee después de unos segundos.
  - [ ] OK    Fix: 

- **`screenRendering`**
  - EN: Accelerated draws the windows on the graphics card. Compatible draws them on the CPU, so a video call that shares a single window (such as Zoom) shows them live, and opens menus inside the window. Compatible uses more CPU: go back to Accelerated for shows. Always Accelerated at launch.
  - ES: Accelerated dibuja las ventanas con la tarjeta gráfica. Compatible las dibuja con la CPU, para que una videollamada que comparte una sola ventana (como Zoom) las muestre en directo, y abre los menús dentro de la ventana. Compatible usa más CPU: vuelva a Accelerated para los espectáculos. Siempre Accelerated al iniciar.
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select the Location of the Current Project Folder where to store files.
  - ES: Seleccione la ubicación de la carpeta del proyecto actual para almacenar archivos.
  - [ ] OK    Fix: 

- **`showLocation`**
  - EN: Location of the current show.
  - ES: Ubicación del show actual.
  - [ ] OK    Fix: 

- **`showName`**
  - EN: Name of the current show.
  - ES: Nombre del show actual.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - ES: Único: una entrada a la vez. Múltiple: varias entradas simultáneamente.
  - [ ] OK    Fix: 

- **`speedOfSound`**
  - EN: Speed of Sound (related to the temperature).
  - ES: Speed of Sound (relacionada con la temperatura).
  - [ ] OK    Fix: 

- **`stageDepth`**
  - EN: Depth of the stage in meters (Box shape only).
  - ES: Profundidad del escenario en metros (solo forma Caja).
  - [ ] OK    Fix: 

- **`stageDiameter`**
  - EN: Diameter of the stage in meters (Cylinder and Dome shapes).
  - ES: Diámetro del escenario en metros (formas Cilindro y Cúpula).
  - [ ] OK    Fix: 

- **`stageDismiss`**
  - EN: Long press to dismiss and keep current input positions.
  - ES: Pulsación larga para descartar y mantener las posiciones actuales de las entradas.
  - [ ] OK    Fix: 

- **`stageFit`**
  - EN: Long press to move outlier inputs back within the new stage bounds.
  - ES: Pulsación larga para mover las entradas fuera de los límites dentro de las nuevas dimensiones del escenario.
  - [ ] OK    Fix: 

- **`stageHeight`**
  - EN: Height of the stage in meters (Box and Cylinder shapes).
  - ES: Altura del escenario en metros (formas Caja y Cilindro).
  - [ ] OK    Fix: 

- **`stageScale`**
  - EN: Long press to scale all input positions proportionally to the new stage dimensions.
  - ES: Pulsación larga para escalar todas las posiciones de entrada proporcionalmente a las nuevas dimensiones del escenario.
  - [ ] OK    Fix: 

- **`stageShape`**
  - EN: Select the shape of the stage (Box, Cylinder, or Dome).
  - ES: Seleccione la forma del escenario (Caja, Cilindro o Cúpula).
  - [ ] OK    Fix: 

- **`stageWidth`**
  - EN: Width of the stage in meters (Box shape only).
  - ES: Ancho del escenario en metros (solo forma Caja).
  - [ ] OK    Fix: 

- **`stereoInputChannels`**
  - EN: Number of stereo pair inputs. Each keeps one channel number and claims two hardware inputs (L and R) in the patch. Raising the count appends after the last channel; lowering it removes the highest-numbered stereo channels. Locked when DSP is running.
  - ES: Número de entradas estéreo (pares). Cada par conserva un número de canal y ocupa dos entradas de hardware (L y R) en el patch. Aumentar añade después del último canal; reducir elimina los estéreo con los números más altos. Bloqueado mientras el DSP está en marcha.
  - [ ] OK    Fix: 

- **`storeComplete`**
  - EN: Store Complete Configuration to files (with backup).
  - ES: Guarda la configuración completa en archivos (con respaldo).
  - [ ] OK    Fix: 

- **`storeSystem`**
  - EN: Store System Configuration to file (with backup).
  - ES: Guarda la configuración del sistema en un archivo (con respaldo).
  - [ ] OK    Fix: 

- **`systemLatency`**
  - EN: Total latency of the system (Mixing board & Computer) / Specific Input and Output Latency/Delay can be set in the respective Input and Output settings.
  - ES: Latencia total del sistema (mesa de mezclas y ordenador) / La latencia/retardo específico de entradas y salidas puede configurarse en sus respectivos ajustes.
  - [ ] OK    Fix: 

- **`temperature`**
  - EN: Temperature (gives the Speed of Sound).
  - ES: Temperatura (determina la Speed of Sound).
  - [ ] OK    Fix: 

- **`translationTier`**
  - EN: Choose how much of the interface is translated. 'Help & messages' keeps the controls in English and translates only the help text, messages and dialogs; 'Everything' translates the full interface including labels. Takes full effect after restarting.
  - ES: Elija cuánta parte de la interfaz se traduce. 'Ayuda y mensajes' mantiene los controles en inglés y solo traduce la ayuda, los mensajes y los diálogos; 'Todo' traduce toda la interfaz, incluidas las etiquetas. Surte pleno efecto tras reiniciar.
  - [ ] OK    Fix: 

## `systemConfig.messages`

- **`configLoaded`**
  - EN: Complete configuration loaded.
  - ES: Configuración completa cargada.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Configuration loaded from backup.
  - ES: Configuración cargada desde respaldo.
  - [ ] OK    Fix: 

- **`configLoadedFromOlderBackup`**
  - EN: The newest backup cannot be read. Loaded the one of {time}.
  - ES: El respaldo más reciente no se puede leer. Se cargó el de {time}.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Complete configuration saved.
  - ES: Configuración completa guardada.
  - [ ] OK    Fix: 

- **`copyingShowFiles`**
  - EN: Copying {count} files to the new folder. The show stays in the present one until they are there.
  - ES: Copiando {count} archivos a la nueva carpeta. El espectáculo sigue en la actual hasta que estén allí.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - ES: Error: {error}
  - [ ] OK    Fix: 

- **`languageChanged`**
  - EN: Language changed to: {language} (requires restart for full effect)
  - ES: Idioma cambiado a: {language} (requiere reinicio para efecto completo)
  - [ ] OK    Fix: 

- **`logDirNotFound`**
  - EN: Log directory not found
  - ES: Carpeta de registros no encontrada
  - [ ] OK    Fix: 

- **`logsExportFailed`**
  - EN: Failed to export logs
  - ES: Error al exportar los registros
  - [ ] OK    Fix: 

- **`logsExported`**
  - EN: Logs exported to {path}
  - ES: Registros exportados a {path}
  - [ ] OK    Fix: 

- **`noBackupFilesFound`**
  - EN: No backup files found.
  - ES: No se encontraron archivos de respaldo.
  - [ ] OK    Fix: 

- **`noRoomForShowFiles`**
  - EN: There is not enough room for the show's files there. The project folder is not changed.
  - ES: No hay espacio suficiente allí para los archivos del espectáculo. La carpeta de proyecto no ha cambiado.
  - [ ] OK    Fix: 

- **`partialLoad`**
  - EN: Partial load: {error}
  - ES: Carga parcial: {error}
  - [ ] OK    Fix: 

- **`partialLoadFromBackup`**
  - EN: Partial load from backup: {error}
  - ES: Carga parcial desde respaldo: {error}
  - [ ] OK    Fix: 

- **`restartBody`**
  - EN: Please restart the application for the language change to take full effect.
  - ES: Por favor, reinicie la aplicación para que el cambio de idioma surta pleno efecto.
  - [ ] OK    Fix: 

- **`restartTitle`**
  - EN: Restart Required
  - ES: Reinicio necesario
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder first.
  - ES: Por favor, seleccione primero una carpeta de proyecto.
  - [ ] OK    Fix: 

- **`selectLogExportFolder`**
  - EN: Select destination for log export
  - ES: Seleccionar destino para la exportación de registros
  - [ ] OK    Fix: 

- **`showFilesCopied`**
  - EN: {count} files copied, and the project folder is changed. Store Complete Configuration writes the show into it.
  - ES: {count} archivos copiados, la carpeta de proyecto ha cambiado. Store Complete Configuration escribe el espectáculo en ella.
  - [ ] OK    Fix: 

- **`showFilesNotCopied`**
  - EN: {count} files could not be copied, {file} among them. The project folder is not changed.
  - ES: No se pudieron copiar {count} archivos, entre ellos {file}. La carpeta de proyecto no ha cambiado.
  - [ ] OK    Fix: 

- **`sofaNotUsable`**
  - EN: The SOFA file cannot be used, the headphones go on with the set they had. {status}
  - ES: El archivo SOFA no se puede usar, los auriculares siguen con el conjunto que tenían. {status}
  - [ ] OK    Fix: 

- **`sofaShortened`**
  - EN: SOFA file loaded, shortened. {status}
  - ES: Archivo SOFA cargado, acortado. {status}
  - [ ] OK    Fix: 

- **`systemConfigExported`**
  - EN: System configuration exported.
  - ES: Configuración del sistema exportada.
  - [ ] OK    Fix: 

- **`systemConfigFileNotFound`**
  - EN: System configuration file not found.
  - ES: Archivo de configuración del sistema no encontrado.
  - [ ] OK    Fix: 

- **`systemConfigImported`**
  - EN: System configuration imported.
  - ES: Configuración del sistema importada.
  - [ ] OK    Fix: 

- **`systemConfigLoaded`**
  - EN: System configuration loaded.
  - ES: Configuración del sistema cargada.
  - [ ] OK    Fix: 

- **`systemConfigLoadedFromBackup`**
  - EN: System configuration loaded from backup.
  - ES: Configuración del sistema cargada desde respaldo.
  - [ ] OK    Fix: 

- **`systemConfigSaved`**
  - EN: System configuration saved.
  - ES: Configuración del sistema guardada.
  - [ ] OK    Fix: 

- **`systemConfigSavedWithoutList`**
  - EN: System configuration stored, without the channels added or deleted since the last store: Store Complete Configuration stores those.
  - ES: Configuración del sistema guardada, sin los canales añadidos o eliminados desde la última vez: Store Complete Configuration los guarda.
  - [ ] OK    Fix: 

- **`systemInfoCopied`**
  - EN: System info copied to clipboard
  - ES: Información del sistema copiada al portapapeles
  - [ ] OK    Fix: 

- **`translationTierChanged`**
  - EN: Translation set to: {tier} (requires restart for full effect)
  - ES: Traducción establecida en: {tier} (requiere reinicio para surtir pleno efecto)
  - [ ] OK    Fix: 

## `systemConfig.outputList`

- **`deleteMessage`**
  - EN: Remove output {number} ({name})? Its settings and its mutes are discarded. The other outputs keep their mutes and their hardware outputs, and once the session is in use also their numbers.
  - ES: ¿Eliminar la salida {number} ({name})? Sus ajustes y sus mutes se descartan. Las demás salidas conservan sus mutes y sus salidas de hardware y, en cuanto la sesión está en uso, también sus números.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Output
  - ES: Eliminar salida
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag outputs to change their order; select several to move them together. Fresh session: the numbers follow this order. Mutes and hardware outputs always stay with their speaker.
  - ES: Arrastra las salidas para cambiar su orden; selecciona varias para moverlas juntas. Sesión nueva: los números siguen este orden. Los mutes y las salidas de hardware se quedan siempre con su altavoz.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag outputs to change their order; select several to move them together. Session in use: numbers are permanent, and a new output gets the next free one wherever you put it. Each speaker keeps its mutes and its hardware output, and snapshots, cues and remotes keep pointing at it.
  - ES: Arrastra las salidas para cambiar su orden; selecciona varias para moverlas juntas. Sesión en uso: los números son permanentes, y una salida nueva recibe el siguiente libre la pongas donde la pongas. Cada altavoz conserva sus mutes y su salida de hardware, y los snapshots, cues y remotos siguen apuntando a él.
  - [ ] OK    Fix: 

- **`hintOnOff`**
  - EN: The switch on a row turns that output off for the whole show, or back on. Off, it is silent and hidden, and keeps its number, its mutes and its array settings. On a selected row, the whole selection follows.
  - ES: El botón de una fila desactiva esa salida para todo el espectáculo, o la reactiva. Desactivada, queda en silencio y oculta, y conserva su número, sus mutes y los ajustes de su grupo. En una fila seleccionada, toda la selección la sigue.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} outputs
  - ES: {count} salidas
  - [ ] OK    Fix: 

- **`statusOff`**
  - EN: {count} outputs, {off} switched off
  - ES: {count} salidas, {off} desactivadas
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Outputs
  - ES: Organizar salidas
  - [ ] OK    Fix: 

## `systemImport`

- **`hint`**
  - EN: Each group becomes an output array, and each row in it one output. Untick what you do not need, drag rows to another place or group, double-click a name to change it.
  - ES: Cada grupo se convierte en un grupo de salidas, y cada una de sus filas en una salida. Desmarque lo que no necesite, arrastre filas a otro lugar o grupo, haga doble clic en un nombre para cambiarlo.
  - [ ] OK    Fix: 

- **`noFile`**
  - EN: No file is open.
  - ES: No hay ningún archivo abierto.
  - [ ] OK    Fix: 

- **`tiltHelp`**
  - EN: An output plays the sources behind it. Level suits arrays in front of a stage: with the tilt of a speaker that looks down, the front of the stage would be left out. As hung suits a dome, where the speakers look at one point from all around.
  - ES: Una salida reproduce las fuentes que están detrás de ella. La inclinación nula conviene a los sistemas delante de un escenario: con la de un altavoz orientado hacia abajo, la parte delantera del escenario quedaría fuera. La inclinación real conviene a una cúpula, donde los altavoces apuntan a un mismo punto desde todos los lados.
  - [ ] OK    Fix: 

- **`windowTitle`**
  - EN: Import a Speaker System
  - ES: Importar un sistema de altavoces
  - [ ] OK    Fix: 

## `systemImport.problems`

- **`cannotRead`**
  - EN: {file} could not be read.
  - ES: No se pudo leer {file}.
  - [ ] OK    Fix: 

- **`damaged`**
  - EN: {file} is damaged or not complete.
  - ES: {file} está dañado o incompleto.
  - [ ] OK    Fix: 

- **`noSpeakers`**
  - EN: There are no speakers in {file}.
  - ES: No hay altavoces en {file}.
  - [ ] OK    Fix: 

- **`notRecognised`**
  - EN: {file} is not a file of a system that can be imported. d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol) can.
  - ES: {file} no es un archivo de un sistema que se pueda importar. Sí se puede con los proyectos d&b ArrayCalc (.dbpr), los informes L-Acoustics Soundvision (.pdf) y los presets Holophonix (.hol).
  - [ ] OK    Fix: 

- **`soundvision`**
  - EN: Soundvision projects are encrypted and cannot be read. Make a report of the project in Soundvision and open that PDF instead of {file}.
  - ES: Los proyectos de Soundvision están cifrados y no se pueden leer. Cree un informe del proyecto en Soundvision y abra ese PDF en lugar de {file}.
  - [ ] OK    Fix: 

## `systemImport.status`

- **`added`**
  - EN: {count} outputs will be added.
  - ES: Se añadirán {count} salidas.
  - [ ] OK    Fix: 

- **`formats`**
  - EN: Opens d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol).
  - ES: Abre proyectos d&b ArrayCalc (.dbpr), informes L-Acoustics Soundvision (.pdf) y presets Holophonix (.hol).
  - [ ] OK    Fix: 

- **`notFed`**
  - EN: {count} are unticked because the DS100 does not feed them.
  - ES: {count} están desmarcados porque el DS100 no los alimenta.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: Nothing is ticked.
  - ES: No hay nada marcado.
  - [ ] OK    Fix: 

- **`range`**
  - EN: {count} speakers, for outputs {first} to {last}: name, array, position, orientation and pitch will be replaced.
  - ES: {count} altavoces, para las salidas {first} a {last}: se reemplazarán nombre, grupo, posición, orientación e inclinación.
  - [ ] OK    Fix: 

- **`stopFirst`**
  - EN: {count} more outputs are needed: stop the processing first.
  - ES: Faltan {count} salidas: detenga primero el procesamiento.
  - [ ] OK    Fix: 

- **`tooFar`**
  - EN: {count} are more than {limit} m from the origin and will be held at that limit.
  - ES: {count} están a más de {limit} m del origen y se mantendrán en ese límite.
  - [ ] OK    Fix: 

- **`tooMany`**
  - EN: There can be no more than {most} outputs.
  - ES: No puede haber más de {most} salidas.
  - [ ] OK    Fix: 

- **`written`**
  - EN: {count} outputs written. Undo on the Outputs tab takes them back.
  - ES: {count} salidas escritas. Deshacer, en la pestaña Outputs, las recupera.
  - [ ] OK    Fix: 

## `updateBanner`

- **`available`**
  - EN: WFS-DIY v{version} is available!
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.buttons`

- **`gettingStartedHelp`**
  - EN: Help cards guiding you through the first parameters to adjust when starting a new project
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.steps`

- **`audioDevice.description`**
  - EN: Select your audio driver and device, set the sample rate and buffer size. Check the patch routing and test your outputs. Close this window when done.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioDevice.title`**
  - EN: Configure the Audio Interface
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.description`**
  - EN: Click the button above or press Next to open the Audio Interface window.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.title`**
  - EN: Open the Audio Interface
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.description`**
  - EN: Use the array presets and geometry tools to calculate speaker positions for your arrays. Close this window when done.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.title`**
  - EN: Configure Output Positions
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.description`**
  - EN: Click an input on the map to select it, or lasso several to move them together. Drag to position your sources. Zoom with the mouse wheel or pinch gesture, pan with right-drag or two-finger drag. Add inputs, group them into clusters, and shape your sound field. You can also control positions with a keyboard, SpaceMouse, or other external controllers. Have fun!
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.title`**
  - EN: Start Creating!
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.description`**
  - EN: How many audio sources will you be spatializing? Set Mono Inputs for single sources such as voices and instruments, and Stereo Inputs for stereo feeds such as playback, keyboards or submixes. A stereo input keeps one channel number and takes two hardware inputs, L and R.\nBenefits: the pair moves, joins clusters and is recalled as one source, and it plays as two sources spread by its Width, so the stereo image stays wide across the array.\nLimits: the image between the two sides holds best near the middle of the audience; listeners off to one side mostly hear the nearer side. The whole mix moves together, Floor Reflections, Live Source Tamer, Gradient Maps and Sampler do not apply, and 8 pairs is the maximum. When a source must be placed precisely, use mono stems.\nCPU load: each stereo input is rendered as 6 sources (the total appears next to the stereo count), so estimate about the load of 6 mono inputs for each one.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.title`**
  - EN: Set Mono and Stereo Inputs
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.description`**
  - EN: The origin is the reference point for all coordinates. Use the preset buttons or enter custom values. 'Front' places it at the audience edge.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.title`**
  - EN: Set the Origin Point
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.description`**
  - EN: Set the number of output channels to match your speaker array.\nEach output corresponds to one physical speaker.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.title`**
  - EN: Set Output Channels
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.description`**
  - EN: Choose a folder to store your WFS project files. This will hold configurations, snapshots, IR files, and samples. Click the button to open the folder selector.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.title`**
  - EN: Select a Project Folder
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.description`**
  - EN: Reverb channels add room simulation. Set to 0 if you don't need reverb.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.title`**
  - EN: Set Reverb Channels
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.description`**
  - EN: Set the shape and dimensions of your performance space. Choose box, cylinder, or dome, then enter the size in meters.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.title`**
  - EN: Define the Stage
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.description`**
  - EN: You're all set! Long-press the Processing button to start the WFS engine. You can also start the Binaural Renderer for headphone monitoring.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.title`**
  - EN: Start the WFS Engine
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.description`**
  - EN: Click the Wizard of OutZ button or press Next to open the output array helper.
  - ES: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.title`**
  - EN: Position Your Outputs
  - ES: (missing — falls back to English)
  - [ ] OK    Fix:
