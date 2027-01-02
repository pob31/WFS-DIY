# Proofreading checklist — Italian (Italiano)

Locale: `it`  |  Total keys: 1310  |  Source: `Resources/lang/en.json` vs `Resources/lang/it.json`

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
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.server`

- **`copyUrlConfirm`**
  - EN: MCP URL copied to clipboard: {url}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.toast`

- **`moreOlder`**
  - EN: …and {count} older
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.tooltips`

- **`aiToggle`**
  - EN: Master switch for the whole MCP integration. When OFF every AI tool call is refused; when ON, normal tier handling applies (the critical-actions toggle still controls destructive calls separately).
  - IT: Interruttore principale per l'intera integrazione MCP. In OFF, ogni chiamata di strumento IA viene rifiutata; in ON, si applica la normale gestione per tier (l'interruttore delle azioni critiche controlla separatamente le chiamate distruttive).
  - [ ] OK    Fix: 

- **`gate`**
  - EN: Allow destructive AI actions (channel-count changes, port reconfigure, runDSP, etc.) AND skip the per-call confirm handshake for less-destructive tier-2 actions while open. Acts as a superset of the Tier 2 auto-confirm toggle. The red fill drains over 5 minutes, then auto-blocks again.
  - IT: Permetti azioni IA distruttive (modifiche al numero di canali, riconfigurazione delle porte, runDSP, ecc.) E salta la conferma per chiamata per azioni di tier-2 meno distruttive mentre è aperto. Agisce come superinsieme dell'interruttore di auto-conferma di Tier 2. Il riempimento rosso si svuota in 5 minuti, poi si blocca automaticamente.
  - [ ] OK    Fix: 

- **`openHistory`**
  - EN: Open the AI History window: scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.
  - IT: Apri la finestra Cronologia IA: cronologia scorrevole di ogni modifica IA recente con annulla/ripristina per riga e cursore passo-passo.
  - [ ] OK    Fix: 

- **`urlButton`**
  - EN: Click to copy the MCP server URL. Useful for Claude Code (claude mcp add wfs-diy <URL> -t http) or any MCP client that takes a URL. Claude Desktop instead uses the JSON config snippet — open the (?) help card.
  - IT: Cliccare per copiare l'URL del server MCP. Utile per Claude Code (claude mcp add wfs-diy <URL> -t http) o qualsiasi client MCP che accetti un URL. Claude Desktop usa invece il frammento di configurazione JSON — aprire la scheda di aiuto (?).
  - [ ] OK    Fix: 

## `ai.undo`

- **`errorPrefix`**
  - EN: AI {verb}: {message}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.errors`

- **`fieldNotNumber`**
  - EN: A field outlined in red holds no number.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noPositions`**
  - EN: No positions to apply. Check geometry parameters.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`notEnoughOutputs`**
  - EN: Not enough output channels! Need {count} starting from {start}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefix`**
  - EN: Error: 
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`speakerCountZero`**
  - EN: Number of speakers must be greater than 0
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.status`

- **`applied`**
  - EN: Applied {count} speakers to Array {array}. Ready for next array.
  - IT: Applicati {count} altoparlanti all'Array {array}. Pronto per il prossimo array.
  - [ ] OK    Fix: 

- **`calculated`**
  - EN: Calculated {count} positions
  - IT: Calcolate {count} posizioni
  - [ ] OK    Fix: 

- **`ready`**
  - EN: Ready
  - IT: Pronto
  - [ ] OK    Fix: 

## `audioPatch.deviceLost`

- **`back`**
  - EN: {device} is back.
  - IT: {device} è tornata.
  - [ ] OK    Fix: 

- **`goOnWithoutInput`**
  - EN: Go on without input
  - IT: Continua senza ingresso
  - [ ] OK    Fix: 

- **`input`**
  - EN: The input {device} is gone, and {output} is silent until it is back.
  - IT: L'ingresso {device} è scomparso, e {output} resta muta finché non torna.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: {device} is gone, and no other output is open. The sound comes back with it.
  - IT: {device} è scomparsa e nessun'altra uscita è aperta. Il suono torna con lei.
  - [ ] OK    Fix: 

- **`playOn`**
  - EN: Play on here
  - IT: Suona qui
  - [ ] OK    Fix: 

- **`playingOn`**
  - EN: {device} is gone. The show plays on {substitute} until it is back.
  - IT: {device} è scomparsa. Lo spettacolo suona su {substitute} finché non torna.
  - [ ] OK    Fix: 

- **`silent`**
  - EN: {device} is gone. The output is silent until it is back; {substitute} took its place.
  - IT: {device} è scomparsa. L'uscita resta muta finché non torna; {substitute} ha preso il suo posto.
  - [ ] OK    Fix: 

- **`startWaits`**
  - EN: Processing is on, but no audio device is open. It starts when one opens.
  - IT: L'elaborazione è attiva, ma nessun dispositivo audio è aperto. Parte quando se ne apre uno.
  - [ ] OK    Fix: 

- **`withoutInput`**
  - EN: The input {device} is gone. The show plays on {output} without it until it is back.
  - IT: L'ingresso {device} è scomparso. Lo spettacolo suona su {output} senza di esso finché non torna.
  - [ ] OK    Fix: 

## `audioPatch.deviceSettings`

- **`midiTooltip`**
  - EN: Snapshot recall only. This port is opened for input alone and is used for nothing else: WFS-DIY sends it no MIDI, and the only messages it acts on are note-ons that recall a snapshot (inputs and effects). Bind a channel and note to a snapshot in the Edit Scope window of the Inputs or Effects tab; a note-on above velocity 64 recalls it.
  - IT: Solo per il richiamo degli snapshot. Questa porta viene aperta soltanto in ingresso e non viene usata per nient'altro: WFS-DIY non le invia alcun dato MIDI e gli unici messaggi a cui reagisce sono i note-on che richiamano uno snapshot (ingressi ed effetti). Assegnare un canale e una nota a uno snapshot nella finestra Edit Scope della scheda Inputs o Effects; un note-on con velocity superiore a 64 lo richiama.
  - [ ] OK    Fix: 

## `audioPatch.dialogs`

- **`unpatchInputsMessage`**
  - EN: Are you sure you want to remove all input patches?
  - IT: Sei sicuro di voler rimuovere tutti i patch degli ingressi?
  - [ ] OK    Fix: 

- **`unpatchInputsTitle`**
  - EN: Unpatch All Inputs
  - IT: Rimuovi Tutti i Patch Ingressi
  - [ ] OK    Fix: 

- **`unpatchOutputsMessage`**
  - EN: Are you sure you want to remove all output patches?
  - IT: Sei sicuro di voler rimuovere tutti i patch delle uscite?
  - [ ] OK    Fix: 

- **`unpatchOutputsTitle`**
  - EN: Unpatch All Outputs
  - IT: Rimuovi Tutti i Patch Uscite
  - [ ] OK    Fix: 

## `audioPatch.messages`

- **`channelNotAvailable`**
  - EN: Channel {channel} is not open on the current audio device
  - IT: Il canale {channel} non è aperto sul dispositivo audio corrente
  - [ ] OK    Fix: 

- **`chooseTestSignal`**
  - EN: Choose a Test Signal to Enable Testing
  - IT: Scegli un Segnale di Test per Abilitare il Test
  - [ ] OK    Fix: 

- **`stopProcessingFirst`**
  - EN: Stop WFS processing to open the Audio Interface window
  - IT: Arresta l'elaborazione WFS per aprire la finestra dell'interfaccia audio
  - [ ] OK    Fix: 

## `clusters`

- **`qlabPresetCueCreated`**
  - EN: QLab cue created: Cluster {cluster} preset "{name}"
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.help`

- **`attenuationSlider`**
  - EN: Adjust attenuation of all cluster inputs (dB).
  - IT: Regolare l'attenuazione di tutti gli ingressi del cluster (dB).
  - [ ] OK    Fix: 

- **`cuePreset`**
  - EN: Create a cue in QLab or Go.dot to recall the last selected LFO preset for the current cluster.
  - IT: Crea una cue in QLab o Go.dot per richiamare l'ultimo preset LFO selezionato per il cluster corrente.
  - [ ] OK    Fix: 

- **`exportPresets`**
  - EN: Export all 16 LFO presets to an XML file.
  - IT: Esporta tutti i 16 preset LFO in un file XML.
  - [ ] OK    Fix: 

- **`importPresets`**
  - EN: Import LFO presets from an XML file.
  - IT: Importa preset LFO da un file XML.
  - [ ] OK    Fix: 

- **`inputsVisibility`**
  - EN: Show or hide this cluster's inputs on the Map tab. Hide propagates to new members; removing an input restores its visibility.
  - IT: Mostra o nascondi gli ingressi di questo cluster sulla Mappa. Nascondere si propaga ai nuovi membri; rimuovere un ingresso ripristina la sua visibilità.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Cluster (LFO).
  - IT: Attivare o disattivare il movimento periodico del cluster (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeRotSlider`**
  - EN: Maximum Rotation Angle (-360 to 360 Degrees).
  - IT: Angolo di rotazione massimo (-360 a 360 gradi).
  - [ ] OK    Fix: 

- **`lfoAmplitudeScaleSlider`**
  - EN: Maximum Scale Factor (0.1x to 10x, Logarithmic).
  - IT: Fattore di scala massimo (0,1× a 10×, logaritmico).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Cluster Reference Position.
  - IT: Larghezza del movimento rispetto alla posizione di riferimento del cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Cluster Reference Position.
  - IT: Profondità del movimento rispetto alla posizione di riferimento del cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Cluster Reference Position.
  - IT: Altezza del movimento rispetto alla posizione di riferimento del cluster.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Cluster Movement.
  - IT: Periodo di base del movimento del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Global Phase Offset of the Cluster Movement.
  - IT: Sfasamento globale del movimento del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseRotDial`**
  - EN: Phase Offset of the Cluster Rotation.
  - IT: Sfasamento della rotazione del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseScaleDial`**
  - EN: Phase Offset of the Cluster Scaling.
  - IT: Sfasamento del ridimensionamento del cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Cluster Movement in Width.
  - IT: Sfasamento del movimento del cluster in larghezza.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Cluster Movement in Depth.
  - IT: Sfasamento del movimento del cluster in profondità.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Cluster Movement in Height.
  - IT: Sfasamento del movimento del cluster in altezza.
  - [ ] OK    Fix: 

- **`lfoRateRotSlider`**
  - EN: Faster or Slower Rotation in Relation to Base Period.
  - IT: Rotazione più rapida o più lenta rispetto al periodo di base.
  - [ ] OK    Fix: 

- **`lfoRateScaleSlider`**
  - EN: Faster or Slower Scaling in Relation to Base Period.
  - IT: Ridimensionamento più rapido o più lento rispetto al periodo di base.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in larghezza.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in profondità.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in altezza.
  - [ ] OK    Fix: 

- **`lfoShapeRotSelector`**
  - EN: Rotation Behaviour of the Cluster.
  - IT: Comportamento di rotazione del cluster.
  - [ ] OK    Fix: 

- **`lfoShapeScaleSelector`**
  - EN: Scale Behaviour of the Cluster.
  - IT: Comportamento di scala del cluster.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Cluster in Width.
  - IT: Comportamento del movimento del cluster in larghezza.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Cluster in Depth.
  - IT: Comportamento del movimento del cluster in profondità.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Cluster in Height.
  - IT: Comportamento del movimento del cluster in altezza.
  - [ ] OK    Fix: 

- **`planeSelector`**
  - EN: Select the plane for rotation and scale operations (XY, XZ, YZ).
  - IT: Selezionare il piano per le operazioni di rotazione e scala (XY, XZ, YZ).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Move all cluster inputs in X/Y. Hold and drag to translate.
  - IT: Spostare tutti gli ingressi del cluster in X/Y. Tenere premuto e trascinare per traslare.
  - [ ] OK    Fix: 

- **`presetTile`**
  - EN: Click: recall preset. Double-click: recall + start. Middle/right-click: store current LFO.
  - IT: Clic: richiama preset. Doppio clic: richiama + avvia. Clic centrale/destro: memorizza l'LFO corrente.
  - [ ] OK    Fix: 

- **`qlabPreset`**
  - EN: Create a QLab network cue to recall the last selected LFO preset for the current cluster.
  - IT: Crea una cue di rete QLab per richiamare l'ultimo preset LFO selezionato per il cluster corrente.
  - [ ] OK    Fix: 

- **`referenceMode`**
  - EN: Select the reference point for cluster transforms: First Input, Barycenter, or Shared Position (all members coincide; scale and rotation apply to per-input offsets).
  - IT: Selezionare il punto di riferimento per le trasformazioni del cluster: First Input, Baricentro o Shared Position (tutti i membri coincidono; scala e rotazione si applicano agli offset individuali).
  - [ ] OK    Fix: 

- **`rotationDial`**
  - EN: Rotate all cluster inputs around the reference point in the selected plane.
  - IT: Ruotare tutti gli ingressi del cluster attorno al punto di riferimento nel piano selezionato.
  - [ ] OK    Fix: 

- **`scaleJoystick`**
  - EN: Scale cluster inputs relative to the reference point in the selected plane.
  - IT: Scalare gli ingressi del cluster rispetto al punto di riferimento nel piano selezionato.
  - [ ] OK    Fix: 

- **`stopAllLFO`**
  - EN: Stop LFO on all 10 clusters.
  - IT: Ferma l'LFO su tutti e 10 i cluster.
  - [ ] OK    Fix: 

- **`zSlider`**
  - EN: Move all cluster inputs along the Z axis (height).
  - IT: Spostare tutti gli ingressi del cluster lungo l'asse Z (altezza).
  - [ ] OK    Fix: 

## `clusters.presets`

- **`exported`**
  - EN: LFO presets exported.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`imported`**
  - EN: LFO presets imported.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`recalled`**
  - EN: LFO preset recalled from tile {n}.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stored`**
  - EN: LFO preset stored in tile {n}.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.status`

- **`noInputs`**
  - EN: No inputs assigned
  - IT: Nessun ingresso assegnato
  - [ ] OK    Fix: 

- **`trackedMarker`**
  - EN: [T]
  - IT: [T]
  - [ ] OK    Fix: 

- **`tracking`**
  - EN: Tracking: Input {num} (overrides reference)
  - IT: Tracking: Ingresso {num} (sovrascrive riferimento)
  - [ ] OK    Fix: 

## `common`

- **`add`**
  - EN: Add
  - IT: Aggiungi
  - [ ] OK    Fix: 

- **`all`**
  - EN: All
  - IT: Tutti
  - [ ] OK    Fix: 

- **`apply`**
  - EN: Apply
  - IT: Applica
  - [ ] OK    Fix: 

- **`cancel`**
  - EN: Cancel
  - IT: Annulla
  - [ ] OK    Fix: 

- **`channelDescription`**
  - EN: #{number} "{name}" ({type})
  - IT: #{number} “{name}” ({type})
  - [ ] OK    Fix: 

- **`channelDescriptionUnnamed`**
  - EN: #{number} ({type})
  - IT: #{number} ({type})
  - [ ] OK    Fix: 

- **`close`**
  - EN: Close
  - IT: Chiudi
  - [ ] OK    Fix: 

- **`delete`**
  - EN: Delete
  - IT: Elimina
  - [ ] OK    Fix: 

- **`disable`**
  - EN: Disable
  - IT: Disattiva
  - [ ] OK    Fix: 

- **`edit`**
  - EN: Edit
  - IT: Modifica
  - [ ] OK    Fix: 

- **`enable`**
  - EN: Enable
  - IT: Attiva
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export
  - IT: Esporta
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import
  - IT: Importa
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project folder.
  - IT: Impossibile copiare {file} nella cartella del progetto.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load
  - IT: Carica
  - [ ] OK    Fix: 

- **`no`**
  - EN: No
  - IT: No
  - [ ] OK    Fix: 

- **`none`**
  - EN: None
  - IT: Nessuno
  - [ ] OK    Fix: 

- **`off`**
  - EN: OFF
  - IT: OFF
  - [ ] OK    Fix: 

- **`ok`**
  - EN: OK
  - IT: OK
  - [ ] OK    Fix: 

- **`on`**
  - EN: ON
  - IT: ON
  - [ ] OK    Fix: 

- **`reload`**
  - EN: Reload
  - IT: Ricarica
  - [ ] OK    Fix: 

- **`remove`**
  - EN: Remove
  - IT: Rimuovi
  - [ ] OK    Fix: 

- **`replaceFile`**
  - EN: There is already a file named {file} in this folder. Replace it?
  - IT: In questa cartella c'è già un file di nome {file}. Sostituirlo?
  - [ ] OK    Fix: 

- **`reset`**
  - EN: Reset
  - IT: Ripristina
  - [ ] OK    Fix: 

- **`save`**
  - EN: Save
  - IT: Salva
  - [ ] OK    Fix: 

- **`select`**
  - EN: Select
  - IT: Seleziona
  - [ ] OK    Fix: 

- **`store`**
  - EN: Store
  - IT: Memorizza
  - [ ] OK    Fix: 

- **`yes`**
  - EN: Yes
  - IT: Sì
  - [ ] OK    Fix: 

## `effects`

- **`noChannels`**
  - EN: No effects channels. Set the count in System Config, or import an effects configuration.
  - IT: Nessun canale effetto. Impostare il numero in System Config oppure importare una configurazione effetti.
  - [ ] OK    Fix: 

## `effects.chain`

- **`linked`**
  - EN: Linked, {group} ({mode}): the chain order, the bypasses and every module parameter are shared with {count} other channel(s). Ctrl-drag to edit this channel alone.
  - IT: Collegata, {group} ({mode}): l'ordine della catena, i bypass e ogni parametro dei moduli sono condivisi con {count} altri canali. Ctrl+trascinamento per modificare solo questo canale.
  - [ ] OK    Fix: 

- **`linkedAlone`**
  - EN: Linked, {group} ({mode}): no other channel is in this group yet.
  - IT: Collegata, {group} ({mode}): nessun altro canale è ancora in questo gruppo.
  - [ ] OK    Fix: 

- **`linkedOff`**
  - EN: {group}, link mode OFF: this channel neither sends nor receives chain edits.
  - IT: {group}, modalità di collegamento OFF: questo canale non invia né riceve modifiche alla catena.
  - [ ] OK    Fix: 

- **`presetApplied`**
  - EN: Reverb preset "{name}" applied to this chain.
  - IT: Preset di riverbero "{name}" applicato a questa catena.
  - [ ] OK    Fix: 

- **`reorderHint`**
  - EN: Drag a module to reorder the chain. Click a module to edit it.
  - IT: Trascinare un modulo per riordinare la catena. Cliccare un modulo per modificarlo.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Unlinked: this chain is this channel's alone.
  - IT: Non collegata: questa catena appartiene solo a questo canale.
  - [ ] OK    Fix: 

## `effects.dialogs`

- **`exportTitle`**
  - EN: Export Effects Configuration
  - IT: Esporta Configurazione Effetti
  - [ ] OK    Fix: 

- **`importTitle`**
  - EN: Import Effects Configuration
  - IT: Importa Configurazione Effetti
  - [ ] OK    Fix: 

## `effects.help`

- **`chainBypass`**
  - EN: Bypass the whole chain: the feed passes straight to the return with the chain's latency held, so switching back is click-free.
  - IT: Bypassa l'intera catena: la mandata passa direttamente al ritorno mantenendo la latenza della catena, così il ritorno alla catena avviene senza click.
  - [ ] OK    Fix: 

- **`chainLatency`**
  - EN: The chain's current latency, from the modules that are on (oversampling, lookahead, delay lines). Applied at the next block.
  - IT: Latenza attuale della catena, data dai moduli attivi (oversampling, lookahead, linee di ritardo). Applicata dal blocco successivo.
  - [ ] OK    Fix: 

- **`chainTile`**
  - EN: Click to edit this module; drag left or right to move it in the chain. The dot shows whether the module is ON, the bar its output level (gain reduction for Dynamics).
  - IT: Cliccare per modificare questo modulo; trascinare a sinistra o a destra per spostarlo nella catena. Il punto indica se il modulo è ON, la barra il suo livello di uscita (riduzione di guadagno per Dynamics).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Select the effects channel to edit.
  - IT: Selezionare il canale effetto da modificare.
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Long-press to flush this effect chain; hold Ctrl to clear every effect.
  - IT: Pressione lunga per svuotare questa catena di effetti; tenere premuto Ctrl per svuotare tutti gli effetti.
  - [ ] OK    Fix: 

- **`crushBits`**
  - EN: Word length of the quantiser (1 - 24 bits).
  - IT: Lunghezza di parola del quantizzatore (1 - 24 bit).
  - [ ] OK    Fix: 

- **`crushBypass`**
  - EN: Bypass the bitcrusher / downsampler module.
  - IT: Bypassare il modulo bitcrusher / downsampler.
  - [ ] OK    Fix: 

- **`crushDither`**
  - EN: Dither level before the quantiser (-96 = off).
  - IT: Livello di dither prima del quantizzatore (-96 = off).
  - [ ] OK    Fix: 

- **`crushFilter`**
  - EN: Alias freely, or low-pass before the hold.
  - IT: Aliasing libero, oppure passa-basso prima dell'hold.
  - [ ] OK    Fix: 

- **`crushMix`**
  - EN: Dry/wet mix of the bitcrusher (wet %).
  - IT: Mix dry/wet del bitcrusher (% wet).
  - [ ] OK    Fix: 

- **`crushRate`**
  - EN: Sample-and-hold rate of the downsampler.
  - IT: Frequenza di sample-and-hold del downsampler.
  - [ ] OK    Fix: 

- **`cycle`**
  - EN: This effect is part of a feedback loop in the sends grid.
  - IT: Questo effetto fa parte di un anello di retroazione nella griglia delle mandate.
  - [ ] OK    Fix: 

- **`delayBypass`**
  - EN: Bypass the multitap delay module.
  - IT: Bypassare il modulo delay multitap.
  - [ ] OK    Fix: 

- **`delayDiffusion`**
  - EN: Smear the tap sum with two allpasses (0 - 1).
  - IT: Sfuma la somma dei tap con due passa-tutto (0 - 1).
  - [ ] OK    Fix: 

- **`delayFbHiShelfFreq`**
  - EN: Corner frequency of the high shelf inside the feedback loop.
  - IT: Frequenza di taglio dello shelf degli alti dentro il loop di feedback.
  - [ ] OK    Fix: 

- **`delayFbHiShelfGain`**
  - EN: Gain of the high shelf inside the feedback loop.
  - IT: Guadagno dello shelf degli alti dentro il loop di feedback.
  - [ ] OK    Fix: 

- **`delayFbLoShelfFreq`**
  - EN: Corner frequency of the low shelf inside the feedback loop.
  - IT: Frequenza di taglio dello shelf dei bassi dentro il loop di feedback.
  - [ ] OK    Fix: 

- **`delayFbLoShelfGain`**
  - EN: Gain of the low shelf inside the feedback loop.
  - IT: Guadagno dello shelf dei bassi dentro il loop di feedback.
  - [ ] OK    Fix: 

- **`delayFeedback`**
  - EN: Feedback amount of the delay line (0 - 95 %).
  - IT: Quantità di feedback della linea di ritardo (0 - 95 %).
  - [ ] OK    Fix: 

- **`delayFeedbackTap`**
  - EN: Tap that feeds the feedback loop.
  - IT: Tap che alimenta il loop di feedback.
  - [ ] OK    Fix: 

- **`delayGlide`**
  - EN: Glide time when a delay time changes.
  - IT: Tempo di glide quando cambia un tempo di ritardo.
  - [ ] OK    Fix: 

- **`delayInLoCut`**
  - EN: High-pass the signal entering the delay line.
  - IT: Filtro passa-alto sul segnale che entra nella linea di ritardo.
  - [ ] OK    Fix: 

- **`delayMix`**
  - EN: Dry/wet mix of the multitap delay (wet %).
  - IT: Mix dry/wet del delay multitap (% wet).
  - [ ] OK    Fix: 

- **`delayModDepth`**
  - EN: Depth of the delay-time modulation, as a percentage of the time.
  - IT: Profondità della modulazione del tempo di ritardo, in percentuale del tempo.
  - [ ] OK    Fix: 

- **`delayModRate`**
  - EN: Rate of the delay-time modulation LFO.
  - IT: Frequenza dell'LFO di modulazione del tempo di ritardo.
  - [ ] OK    Fix: 

- **`delayPattern`**
  - EN: Tap spacing pattern (Pattern mode only).
  - IT: Pattern di spaziatura dei tap (solo in modalità Pattern).
  - [ ] OK    Fix: 

- **`delayTapLevel`**
  - EN: Level of Tap <Tap ID>.
  - IT: Livello del Tap <Tap ID>.
  - [ ] OK    Fix: 

- **`delayTapMode`**
  - EN: Take tap times from the pattern or from the taps.
  - IT: Prendere i tempi dei tap dal pattern o dai singoli tap.
  - [ ] OK    Fix: 

- **`delayTapTime`**
  - EN: Delay time of Tap <Tap ID> (Manual mode).
  - IT: Tempo di ritardo del Tap <Tap ID> (modalità Manual).
  - [ ] OK    Fix: 

- **`delayTaps`**
  - EN: Number of live taps (1 - 8).
  - IT: Numero di tap attivi (1 - 8).
  - [ ] OK    Fix: 

- **`delayTime`**
  - EN: Base delay time of the multitap delay.
  - IT: Tempo di ritardo di base del delay multitap.
  - [ ] OK    Fix: 

- **`distBias`**
  - EN: Asymmetry of the shaper, for even-harmonic (tube-like) colour.
  - IT: Asimmetria del saturatore, per un colore ad armoniche pari (tipo valvolare).
  - [ ] OK    Fix: 

- **`distBypass`**
  - EN: Bypass the distortion module.
  - IT: Bypassare il modulo distorsione.
  - [ ] OK    Fix: 

- **`distDrive`**
  - EN: Input gain into the shapers (0 - 40 dB).
  - IT: Guadagno in ingresso ai saturatori (0 - 40 dB).
  - [ ] OK    Fix: 

- **`distMix`**
  - EN: Dry/wet mix of the distortion module (wet %).
  - IT: Mix dry/wet del modulo distorsione (% wet).
  - [ ] OK    Fix: 

- **`distOutput`**
  - EN: Distortion output level (-24 to +12 dB).
  - IT: Livello di uscita della distorsione (da -24 a +12 dB).
  - [ ] OK    Fix: 

- **`distOversample`**
  - EN: Oversampling factor for the distortion shaper.
  - IT: Fattore di oversampling del saturatore.
  - [ ] OK    Fix: 

- **`distPostHiShelfFreq`**
  - EN: Corner frequency of the high shelf after the distortion shaper.
  - IT: Frequenza di taglio dello shelf degli alti dopo il saturatore.
  - [ ] OK    Fix: 

- **`distPostHiShelfGain`**
  - EN: Gain of the high shelf after the distortion shaper.
  - IT: Guadagno dello shelf degli alti dopo il saturatore.
  - [ ] OK    Fix: 

- **`distPostLoShelfFreq`**
  - EN: Corner frequency of the low shelf after the distortion shaper.
  - IT: Frequenza di taglio dello shelf dei bassi dopo il saturatore.
  - [ ] OK    Fix: 

- **`distPostLoShelfGain`**
  - EN: Gain of the low shelf after the distortion shaper.
  - IT: Guadagno dello shelf dei bassi dopo il saturatore.
  - [ ] OK    Fix: 

- **`distPreHiShelfFreq`**
  - EN: Corner frequency of the high shelf before the distortion shaper.
  - IT: Frequenza di taglio dello shelf degli alti prima del saturatore.
  - [ ] OK    Fix: 

- **`distPreHiShelfGain`**
  - EN: Gain of the high shelf before the distortion shaper.
  - IT: Guadagno dello shelf degli alti prima del saturatore.
  - [ ] OK    Fix: 

- **`distPreLoShelfFreq`**
  - EN: Corner frequency of the low shelf before the distortion shaper.
  - IT: Frequenza di taglio dello shelf dei bassi prima del saturatore.
  - [ ] OK    Fix: 

- **`distPreLoShelfGain`**
  - EN: Gain of the low shelf before the distortion shaper.
  - IT: Guadagno dello shelf dei bassi prima del saturatore.
  - [ ] OK    Fix: 

- **`distShape`**
  - EN: Blend from hard clipping (0) to tanh saturation (1).
  - IT: Passaggio dal clipping duro (0) alla saturazione tanh (1).
  - [ ] OK    Fix: 

- **`dynAutoMakeup`**
  - EN: Derive the makeup gain from the compressor threshold and ratio.
  - IT: Ricava il guadagno di compensazione dalla soglia e dal rapporto del compressore.
  - [ ] OK    Fix: 

- **`dynBypass`**
  - EN: Bypass this dynamics instance.
  - IT: Bypassare questa istanza di dinamica.
  - [ ] OK    Fix: 

- **`dynCompAttack`**
  - EN: Compressor attack time (0.05 - 200 ms).
  - IT: Tempo di attacco del compressore (0.05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynCompDetectorDelay`**
  - EN: Let a transient through before the compressor grabs (transient pass, no latency).
  - IT: Lascia passare un transiente prima che il compressore intervenga (transient pass, senza latenza).
  - [ ] OK    Fix: 

- **`dynCompKnee`**
  - EN: Soft-knee width of the compressor (0 = hard knee).
  - IT: Ampiezza del soft knee del compressore (0 = hard knee).
  - [ ] OK    Fix: 

- **`dynCompOn`**
  - EN: Enable the compressor stage of this dynamics instance.
  - IT: Attivare lo stadio compressore di questa istanza di dinamica.
  - [ ] OK    Fix: 

- **`dynCompRatio`**
  - EN: Compressor ratio (1:1 to 100:1; 100 is a limiter).
  - IT: Rapporto del compressore (da 1:1 a 100:1; 100 è un limiter).
  - [ ] OK    Fix: 

- **`dynCompRelease`**
  - EN: Compressor release time (5 - 2000 ms).
  - IT: Tempo di rilascio del compressore (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynCompScHiCut`**
  - EN: Low-pass the compressor's sidechain detector.
  - IT: Filtro passa-basso sul rilevatore sidechain del compressore.
  - [ ] OK    Fix: 

- **`dynCompScLoCut`**
  - EN: High-pass the compressor's sidechain detector.
  - IT: Filtro passa-alto sul rilevatore sidechain del compressore.
  - [ ] OK    Fix: 

- **`dynCompThreshold`**
  - EN: Compressor threshold level (-60 to 0 dB).
  - IT: Livello di soglia del compressore (da -60 a 0 dB).
  - [ ] OK    Fix: 

- **`dynDetector`**
  - EN: Peak or RMS detection for both stages.
  - IT: Rilevamento Peak o RMS per entrambi gli stadi.
  - [ ] OK    Fix: 

- **`dynExpAttack`**
  - EN: Expander attack time (0.05 - 200 ms).
  - IT: Tempo di attacco dell'espansore (0.05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynExpHold`**
  - EN: Hold time before the expander starts to close.
  - IT: Tempo di hold prima che l'espansore inizi a chiudere.
  - [ ] OK    Fix: 

- **`dynExpOn`**
  - EN: Enable the expander stage of this dynamics instance.
  - IT: Attivare lo stadio espansore di questa istanza di dinamica.
  - [ ] OK    Fix: 

- **`dynExpRange`**
  - EN: Maximum attenuation the expander may apply (-80 to 0 dB).
  - IT: Attenuazione massima che l'espansore può applicare (da -80 a 0 dB).
  - [ ] OK    Fix: 

- **`dynExpRatio`**
  - EN: Downward expander ratio (1:1 to 1:100; 100 is a gate).
  - IT: Rapporto dell'espansore verso il basso (da 1:1 a 1:100; 100 è un gate).
  - [ ] OK    Fix: 

- **`dynExpRelease`**
  - EN: Expander release time (5 - 2000 ms).
  - IT: Tempo di rilascio dell'espansore (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynExpScHiCut`**
  - EN: Low-pass the expander's sidechain detector.
  - IT: Filtro passa-basso sul rilevatore sidechain dell'espansore.
  - [ ] OK    Fix: 

- **`dynExpScLoCut`**
  - EN: High-pass the expander's sidechain detector.
  - IT: Filtro passa-alto sul rilevatore sidechain dell'espansore.
  - [ ] OK    Fix: 

- **`dynExpThreshold`**
  - EN: Expander threshold level (-90 to 0 dB).
  - IT: Livello di soglia dell'espansore (da -90 a 0 dB).
  - [ ] OK    Fix: 

- **`dynLookahead`**
  - EN: Delay the audio so the detector sees a transient first (adds reported latency).
  - IT: Ritarda l'audio in modo che il rilevatore veda prima il transiente (aggiunge latenza dichiarata).
  - [ ] OK    Fix: 

- **`dynMakeup`**
  - EN: Makeup gain applied after both stages.
  - IT: Guadagno di compensazione applicato dopo entrambi gli stadi.
  - [ ] OK    Fix: 

- **`editOnMap`**
  - EN: Enable editing effect positions from the Map tab.
  - IT: Abilitare la modifica delle posizioni degli effetti dalla scheda Map.
  - [ ] OK    Fix: 

- **`entry`**
  - EN: This effect is fed by an input, so it is an entry point of its bunch.
  - IT: Questo effetto è alimentato da un ingresso, quindi è un punto di ingresso del suo gruppo.
  - [ ] OK    Fix: 

- **`eqBandReset`**
  - EN: Long-press: reset this band to its default shape, frequency, gain and Q.
  - IT: Pressione lunga: riporta questa banda a forma, frequenza, guadagno e Q predefiniti.
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Switch this band on or off. Off keeps the band's settings for when it comes back.
  - IT: Attivare o disattivare questa banda. Da disattivata conserva le sue impostazioni per quando tornerà attiva.
  - [ ] OK    Fix: 

- **`eqBypass`**
  - EN: Bypass this EQ instance.
  - IT: Bypassare questa istanza EQ.
  - [ ] OK    Fix: 

- **`eqDisplay`**
  - EN: Drag a band handle to set its frequency and gain; the wheel sets its Q.
  - IT: Trascinare la maniglia di una banda per impostarne frequenza e guadagno; la rotellina ne imposta il Q.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long-press: reset every band of this EQ to its default shape, frequency, gain and Q.
  - IT: Pressione lunga: riporta ogni banda di questo EQ a forma, frequenza, guadagno e Q predefiniti.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Select the EQ Frequency for Band <Band ID> of this EQ instance.
  - IT: Selezionare la frequenza EQ della banda <Band ID> di questa istanza EQ.
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Select the EQ Gain/Attenuation for Band <Band ID> of this EQ instance.
  - IT: Selezionare il guadagno/attenuazione EQ della banda <Band ID> di questa istanza EQ.
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Select the EQ Q for Band <Band ID> of this EQ instance.
  - IT: Selezionare il Q EQ della banda <Band ID> di questa istanza EQ.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Select the EQ Mode for Band <Band ID> of this EQ instance.
  - IT: Selezionare la modalità EQ della banda <Band ID> di questa istanza EQ.
  - [ ] OK    Fix: 

- **`eqSlope`**
  - EN: Select the EQ Slope for Band <Band ID> of this EQ instance.
  - IT: Selezionare la pendenza EQ della banda <Band ID> di questa istanza EQ.
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export Effects Configuration to file (with file explorer window).
  - IT: Esportare la configurazione degli effetti su file (con esplora file).
  - [ ] OK    Fix: 

- **`grMeter`**
  - EN: Gain reduction the dynamics module is applying right now.
  - IT: Riduzione di guadagno che il modulo di dinamica sta applicando in questo momento.
  - [ ] OK    Fix: 

- **`groupMute`**
  - EN: Long-press to mute or unmute every member of this link group at once.
  - IT: Pressione lunga per mettere o togliere il mute a tutti i membri di questo gruppo di collegamento in una volta.
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Effects Configuration from file (with file explorer window).
  - IT: Importare la configurazione degli effetti da file (con esplora file).
  - [ ] OK    Fix: 

- **`lfoActive`**
  - EN: Enable or Disable the Periodic Movement of the Effect Return (LFO).
  - IT: Attivare o disattivare il movimento periodico del ritorno effetto (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeX`**
  - EN: Width of Movement in Relation to Base Position of the Effect Return.
  - IT: Larghezza del movimento rispetto alla posizione di base del ritorno effetto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeY`**
  - EN: Depth of Movement in Relation to Base Position of the Effect Return.
  - IT: Profondità del movimento rispetto alla posizione di base del ritorno effetto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZ`**
  - EN: Height of Movement in Relation to Base Position of the Effect Return.
  - IT: Altezza del movimento rispetto alla posizione di base del ritorno effetto.
  - [ ] OK    Fix: 

- **`lfoPeriod`**
  - EN: Base Period of the Movement of the Effect Return.
  - IT: Periodo di base del movimento del ritorno effetto.
  - [ ] OK    Fix: 

- **`lfoPhase`**
  - EN: Phase Offset of the Movement of the Effect Return.
  - IT: Sfasamento del movimento del ritorno effetto.
  - [ ] OK    Fix: 

- **`lfoPhaseX`**
  - EN: Phase Offset of the Movement of the Effect Return in Width.
  - IT: Sfasamento del movimento del ritorno effetto in larghezza.
  - [ ] OK    Fix: 

- **`lfoPhaseY`**
  - EN: Phase Offset of the Movement of the Effect Return in Depth.
  - IT: Sfasamento del movimento del ritorno effetto in profondità.
  - [ ] OK    Fix: 

- **`lfoPhaseZ`**
  - EN: Phase Offset of the Movement of the Effect Return in Height.
  - IT: Sfasamento del movimento del ritorno effetto in altezza.
  - [ ] OK    Fix: 

- **`lfoRateX`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in larghezza.
  - [ ] OK    Fix: 

- **`lfoRateY`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in profondità.
  - [ ] OK    Fix: 

- **`lfoRateZ`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in altezza.
  - [ ] OK    Fix: 

- **`lfoShapeX`**
  - EN: Movement Behaviour of the Effect Return in Width.
  - IT: Comportamento del movimento del ritorno effetto in larghezza.
  - [ ] OK    Fix: 

- **`lfoShapeY`**
  - EN: Movement Behaviour of the Effect Return in Depth.
  - IT: Comportamento del movimento del ritorno effetto in profondità.
  - [ ] OK    Fix: 

- **`lfoShapeZ`**
  - EN: Movement Behaviour of the Effect Return in Height.
  - IT: Comportamento del movimento del ritorno effetto in altezza.
  - [ ] OK    Fix: 

- **`linkBadge`**
  - EN: Whether this chain is shared with a link group. Set the group and the link mode on the Channel Parameters tab.
  - IT: Indica se questa catena è condivisa con un gruppo di collegamento. Impostare il gruppo e la modalità di collegamento nella scheda Channel Parameters.
  - [ ] OK    Fix: 

- **`linkGroup`**
  - EN: Link this effect to a group so module edits propagate to the other members.
  - IT: Collegare questo effetto a un gruppo perché le modifiche ai moduli si propaghino agli altri membri.
  - [ ] OK    Fix: 

- **`linkMode`**
  - EN: How this channel takes group edits: off, absolute, or relative.
  - IT: Come questo canale riceve le modifiche del gruppo: disattivato, assoluto o relativo.
  - [ ] OK    Fix: 

- **`loopGuard`**
  - EN: The loop guard has muted this channel's effect-to-effect feed.
  - IT: La protezione anello ha silenziato l'alimentazione da effetto a effetto di questo canale.
  - [ ] OK    Fix: 

- **`mapVisible`**
  - EN: Show or hide effect return markers on the Map tab.
  - IT: Mostrare o nascondere i marcatori dei ritorni effetto nella scheda Map.
  - [ ] OK    Fix: 

- **`modBypass`**
  - EN: Bypass the chorus / flanger module.
  - IT: Bypassare il modulo chorus / flanger.
  - [ ] OK    Fix: 

- **`modDelay`**
  - EN: Centre delay of the modulated line.
  - IT: Ritardo centrale della linea modulata.
  - [ ] OK    Fix: 

- **`modDepth`**
  - EN: Modulation depth as a percentage of the centre delay.
  - IT: Profondità di modulazione in percentuale del ritardo centrale.
  - [ ] OK    Fix: 

- **`modFeedback`**
  - EN: Signed feedback around the modulated line.
  - IT: Feedback con segno attorno alla linea modulata.
  - [ ] OK    Fix: 

- **`modLoCut`**
  - EN: High-pass the signal entering the modulated line.
  - IT: Filtro passa-alto sul segnale che entra nella linea modulata.
  - [ ] OK    Fix: 

- **`modMix`**
  - EN: Dry/wet mix of the chorus / flanger (wet %).
  - IT: Mix dry/wet del chorus / flanger (% wet).
  - [ ] OK    Fix: 

- **`modMode`**
  - EN: Chorus or flanger voicing. Switching sets the Delay to that voicing's starting point: 15 ms for chorus, 2 ms for flanger.
  - IT: Voicing chorus o flanger. Cambiarlo imposta Delay sul punto di partenza di quel voicing: 15 ms per il chorus, 2 ms per il flanger.
  - [ ] OK    Fix: 

- **`modPhase`**
  - EN: LFO phase offset for this channel (0 - 360 deg).
  - IT: Sfasamento dell'LFO per questo canale (0 - 360 gradi).
  - [ ] OK    Fix: 

- **`modRate`**
  - EN: LFO rate of the chorus / flanger (0.05 - 10 Hz).
  - IT: Frequenza dell'LFO del chorus / flanger (0.05 - 10 Hz).
  - [ ] OK    Fix: 

- **`modShape`**
  - EN: LFO waveform of the chorus / flanger.
  - IT: Forma d'onda dell'LFO del chorus / flanger.
  - [ ] OK    Fix: 

- **`modThroughZero`**
  - EN: Delay the dry signal so the modulated line can pass through zero.
  - IT: Ritarda il segnale dry in modo che la linea modulata possa passare per lo zero.
  - [ ] OK    Fix: 

- **`modVoices`**
  - EN: Number of modulated voices (1 - 3).
  - IT: Numero di voci modulate (1 - 3).
  - [ ] OK    Fix: 

- **`mute`**
  - EN: Mute this effect return.
  - IT: Mettere in mute questo ritorno effetto.
  - [ ] OK    Fix: 

- **`name`**
  - EN: Displayed name of this effects channel.
  - IT: Nome visualizzato di questo canale effetto.
  - [ ] OK    Fix: 

- **`otomoAbsRel`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - IT: Scegliere coordinate di spostamento relative o assolute.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - IT: Modalità coordinate per le destinazioni AutomOtion: Cartesiano (X/Y/Z), Cilindrico (r/θ/Z) o Sferico (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurve`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - IT: Curvare il percorso a sinistra (negativo) o a destra (positivo) della direzione di movimento.
  - [ ] OK    Fix: 

- **`otomoDest`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - IT: Destinazione relativa o assoluta {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDuration`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - IT: Durata del movimento in secondi (0,1 s a 1 ora).
  - [ ] OK    Fix: 

- **`otomoPause`**
  - EN: Pause and Resume the Movement.
  - IT: Mettere in pausa e riprendere il movimento.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAll`**
  - EN: Pause or Resume All Active Movements on every effect return.
  - IT: Mettere in pausa o riprendere tutti i movimenti attivi su ogni ritorno effetto.
  - [ ] OK    Fix: 

- **`otomoReset`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - IT: Impostare il livello di reset per il trigger automatico.
  - [ ] OK    Fix: 

- **`otomoSpeedProfile`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - IT: Velocità costante o accelerazione e decelerazione graduali all'inizio e alla fine del movimento.
  - [ ] OK    Fix: 

- **`otomoStart`**
  - EN: Start the Movement Manually. An effect return always comes home: the movement is an offset on the authored position.
  - IT: Avviare il movimento manualmente. Un ritorno effetto torna sempre a casa: il movimento è uno scostamento sulla posizione impostata.
  - [ ] OK    Fix: 

- **`otomoStop`**
  - EN: Stop the Movement.
  - IT: Fermare il movimento.
  - [ ] OK    Fix: 

- **`otomoStopAll`**
  - EN: Stop All Active Movements on every effect return.
  - IT: Fermare tutti i movimenti attivi su ogni ritorno effetto.
  - [ ] OK    Fix: 

- **`otomoThreshold`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - IT: Impostare la soglia per il trigger automatico del movimento.
  - [ ] OK    Fix: 

- **`otomoTrigger`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - IT: Avvio manuale dello spostamento o trigger automatico sul livello audio.
  - [ ] OK    Fix: 

- **`phaserBypass`**
  - EN: Bypass the phaser module.
  - IT: Bypassare il modulo phaser.
  - [ ] OK    Fix: 

- **`phaserCentre`**
  - EN: Centre frequency of the allpass sweep (100 - 5000 Hz).
  - IT: Frequenza centrale dello sweep passa-tutto (100 - 5000 Hz).
  - [ ] OK    Fix: 

- **`phaserDepth`**
  - EN: Sweep depth of the phaser, in octaves.
  - IT: Profondità dello sweep del phaser, in ottave.
  - [ ] OK    Fix: 

- **`phaserFeedback`**
  - EN: Signed feedback around the allpass chain.
  - IT: Feedback con segno attorno alla catena passa-tutto.
  - [ ] OK    Fix: 

- **`phaserMix`**
  - EN: Dry/wet mix of the phaser (wet %).
  - IT: Mix dry/wet del phaser (% wet).
  - [ ] OK    Fix: 

- **`phaserRate`**
  - EN: LFO rate of the phaser (0.02 - 10 Hz).
  - IT: Frequenza dell'LFO del phaser (0.02 - 10 Hz).
  - [ ] OK    Fix: 

- **`phaserShape`**
  - EN: LFO waveform of the phaser.
  - IT: Forma d'onda dell'LFO del phaser.
  - [ ] OK    Fix: 

- **`phaserSpread`**
  - EN: Spread of the allpass stages around the centre, in octaves.
  - IT: Distribuzione degli stadi passa-tutto attorno al centro, in ottave.
  - [ ] OK    Fix: 

- **`phaserStages`**
  - EN: Number of allpass stages (4, 6, 8 or 12).
  - IT: Numero di stadi passa-tutto (4, 6, 8 o 12).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Effects Configuration from backup file (with confirmation).
  - IT: Ricaricare la configurazione degli effetti dal file di backup (con conferma).
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Effects Configuration from file (with confirmation).
  - IT: Ricaricare la configurazione degli effetti da file (con conferma).
  - [ ] OK    Fix: 

- **`reverbBypass`**
  - EN: Bypass the in-chain reverb module.
  - IT: Bypassare il modulo riverbero in catena.
  - [ ] OK    Fix: 

- **`reverbCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - IT: Frequenza di crossover alta per decadimento a 3 bande (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`reverbCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - IT: Frequenza di crossover bassa per decadimento a 3 bande (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`reverbDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 1).
  - IT: Quantità di diffusione che controlla la densità degli echi (0 - 1).
  - [ ] OK    Fix: 

- **`reverbERLevel`**
  - EN: Level of the early reflections (-30 to +6 dB against the dry).
  - IT: Livello delle prime riflessioni (da -30 a +6 dB rispetto al dry).
  - [ ] OK    Fix: 

- **`reverbERProfile`**
  - EN: Early reflections in front of the reverb: Off, Room, Chamber, Hall or Cathedral.
  - IT: Prime riflessioni davanti al riverbero: Off, Room, Chamber, Hall o Cathedral.
  - [ ] OK    Fix: 

- **`reverbMix`**
  - EN: Dry/wet mix of the reverb module (wet %).
  - IT: Mix dry/wet del modulo riverbero (% wet).
  - [ ] OK    Fix: 

- **`reverbModDepth`**
  - EN: Depth of the modulation inside the reverb tank (0 - 100 %).
  - IT: Profondità della modulazione dentro il tank del riverbero (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbModRate`**
  - EN: Speed of the modulation inside the reverb tank (0.05 - 5 Hz).
  - IT: Velocità della modulazione dentro il tank del riverbero (0.05 - 5 Hz).
  - [ ] OK    Fix: 

- **`reverbModel`**
  - EN: Select the reverb algorithm behind this module: FDN, Plate, Modulated Hall or Shimmer.
  - IT: Selezionare l'algoritmo di riverbero di questo modulo: FDN, Plate, Modulated Hall o Shimmer.
  - [ ] OK    Fix: 

- **`reverbPredelay`**
  - EN: Predelay before the reverb module's tail (0 - 250 ms).
  - IT: Predelay prima della coda del modulo riverbero (0 - 250 ms).
  - [ ] OK    Fix: 

- **`reverbRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - IT: Tempo di decadimento del riverbero RT60 (0.2 - 8.0 secondi).
  - [ ] OK    Fix: 

- **`reverbRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - IT: Moltiplicatore RT60 alta frequenza (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`reverbRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - IT: Moltiplicatore RT60 bassa frequenza (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`reverbShimmerAmount`**
  - EN: How much of the tail is pitch-shifted (0 - 100 %).
  - IT: Quanta parte della coda viene trasposta (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbShimmerPitch`**
  - EN: The interval the shimmer climbs by on every pass through the tank.
  - IT: Intervallo di cui lo shimmer sale a ogni passaggio nel tank.
  - [ ] OK    Fix: 

- **`reverbSize`**
  - EN: Room size multiplier of the reverb module (0.5 - 2.0x).
  - IT: Moltiplicatore della dimensione della stanza del modulo riverbero (0.5 - 2.0x).
  - [ ] OK    Fix: 

- **`reverbTone`**
  - EN: Low-pass the reverb tail (1 - 20 kHz).
  - IT: Filtro passa-basso sulla coda del riverbero (1 - 20 kHz).
  - [ ] OK    Fix: 

- **`reverbType`**
  - EN: Reverb preset: sets the model, the reflections and the room in one go. Editing any of them afterwards makes it Custom.
  - IT: Preset di riverbero: imposta in un colpo solo modello, riflessioni e ambiente. Modificarne uno in seguito lo porta a Custom.
  - [ ] OK    Fix: 

- **`settingsFeedDevice`**
  - EN: Compute device used for the effects feed stage. Applies at the next Processing start.
  - IT: Dispositivo di calcolo usato per lo stadio di mandata degli effetti. Si applica al prossimo avvio del Processing.
  - [ ] OK    Fix: 

- **`settingsFxFeed`**
  - EN: Feed effects from each other geometrically, or through the matrix alone (no geometric delay or attenuation).
  - IT: Alimentare gli effetti tra loro in modo geometrico, oppure solo tramite la matrice (senza ritardo né attenuazione geometrici).
  - [ ] OK    Fix: 

- **`settingsLinkMode`**
  - EN: The link mode a NEW effects channel is stamped with (off, absolute or relative). Existing channels keep their own.
  - IT: Modalità di collegamento con cui viene impostato un NUOVO canale effetto (disattivato, assoluto o relativo). I canali esistenti mantengono la propria.
  - [ ] OK    Fix: 

- **`settingsLinkNames`**
  - EN: Names of the eight effect link groups. Shown on the Channel Parameters combo, the Chain badge and the sends matrix.
  - IT: Nomi degli otto gruppi di collegamento degli effetti. Mostrati nel combo di Channel Parameters, nel badge della Chain e nella matrice delle mandate.
  - [ ] OK    Fix: 

- **`settingsLoopGuard`**
  - EN: Automatically mute an effect-to-effect feed that is running away. The one setting here that applies live.
  - IT: Mette automaticamente in mute una mandata da effetto a effetto che sta andando fuori controllo. L'unica impostazione qui che si applica in tempo reale.
  - [ ] OK    Fix: 

- **`settingsLoopGuardCeiling`**
  - EN: Peak level at which the loop guard trips (dBFS). Applies at the next Processing start.
  - IT: Livello di picco al quale interviene la protezione anello (dBFS). Si applica al prossimo avvio del Processing.
  - [ ] OK    Fix: 

- **`settingsMaxDelay`**
  - EN: Longest delay any effects channel may buffer, in seconds; sizes every delay module. Applies at the next Processing start.
  - IT: Ritardo massimo che un canale effetto può mettere in buffer, in secondi; dimensiona ogni modulo di ritardo. Si applica al prossimo avvio del Processing.
  - [ ] OK    Fix: 

- **`settingsRelayout`**
  - EN: Long-press to put every effect return back on the default ring around the stage. Once a return has been moved by hand, adding or removing effect channels leaves the positions alone; this also makes them follow the channel count again.
  - IT: Pressione lunga per riportare ogni ritorno effetto sull'anello predefinito intorno al palco. Appena un ritorno è stato spostato a mano, aggiungere o togliere canali effetto non tocca più le posizioni; questo le fa di nuovo seguire il numero di canali.
  - [ ] OK    Fix: 

- **`settingsReturnCushion`**
  - EN: Blocks of cushion on the effect return rings (Auto = the ledger decides). Applies at the next Processing start.
  - IT: Blocchi di margine sugli anelli dei ritorni effetto (Auto = decide il ledger). Si applica al prossimo avvio del Processing.
  - [ ] OK    Fix: 

- **`settingsWorkerThreads`**
  - EN: Number of effects worker threads (-1 = automatic, the reverb-feed rule). Applies at the next Processing start.
  - IT: Numero di thread di lavoro degli effetti (-1 = automatico, la regola del feed riverbero). Si applica al prossimo avvio del Processing.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Long-press to solo this effect return.
  - IT: Pressione lunga per mettere in solo questo ritorno effetto.
  - [ ] OK    Fix: 

- **`soloEffects`**
  - EN: Long-press to solo the effect returns: the direct signal is muted.
  - IT: Pressione lunga per mettere in solo i ritorni effetto: il segnale diretto viene silenziato.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Effects Configuration to file (overwrite with confirmation).
  - IT: Memorizzare la configurazione degli effetti su file (sovrascrittura con conferma).
  - [ ] OK    Fix: 

- **`tapLevel`**
  - EN: This tap's level.
  - IT: Livello di questo tap.
  - [ ] OK    Fix: 

- **`tapTime`**
  - EN: This tap's delay time. In Pattern mode the pattern sets it and the slider follows; moving it switches to Manual, starting every tap from the pattern's times.
  - IT: Tempo di ritardo di questo tap. In modalità Pattern lo imposta il pattern e lo slider lo segue; spostarlo passa a Manual, con ogni tap che parte dai tempi del pattern.
  - [ ] OK    Fix: 

- **`tremBypass`**
  - EN: Bypass the tremolo module.
  - IT: Bypassare il modulo tremolo.
  - [ ] OK    Fix: 

- **`tremDepth`**
  - EN: Tremolo depth in dB (0 - 60 dB).
  - IT: Profondità del tremolo in dB (0 - 60 dB).
  - [ ] OK    Fix: 

- **`tremMix`**
  - EN: Dry/wet mix of the tremolo (wet %).
  - IT: Mix dry/wet del tremolo (% wet).
  - [ ] OK    Fix: 

- **`tremRate`**
  - EN: Tremolo rate (0.05 - 20 Hz).
  - IT: Frequenza del tremolo (0.05 - 20 Hz).
  - [ ] OK    Fix: 

- **`tremShape`**
  - EN: Blend the tremolo LFO from sine (0) to triangle (1).
  - IT: Passaggio dell'LFO del tremolo da sinusoide (0) a triangolare (1).
  - [ ] OK    Fix: 

## `effects.labels`

- **`returnsHome`**
  - EN: An effect return always comes home: the movement travels as an offset, and the position you set is never overwritten.
  - IT: Un ritorno effetto torna sempre a casa: il movimento viaggia come scostamento e la posizione impostata non viene mai sovrascritta.
  - [ ] OK    Fix: 

## `effects.messages`

- **`assignedGroup`**
  - EN: Effect {channel} assigned to {group}
  - IT: Effetto {channel} assegnato a {group}
  - [ ] OK    Fix: 

- **`cleared`**
  - EN: Effect chain cleared.
  - IT: Catena di effetti svuotata.
  - [ ] OK    Fix: 

- **`clearedAll`**
  - EN: Every effect chain cleared.
  - IT: Tutte le catene di effetti svuotate.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Effects configuration loaded.
  - IT: Configurazione effetti caricata.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Effects configuration saved.
  - IT: Configurazione effetti salvata.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - IT: Errore: {error}
  - [ ] OK    Fix: 

- **`groupMuteNeedsGroup`**
  - EN: This effect is not in a link group, so there is no group to mute.
  - IT: Questo effetto non è in un gruppo di collegamento, quindi non c'è alcun gruppo da mettere in mute.
  - [ ] OK    Fix: 

- **`relayoutDone`**
  - EN: Every effect return is back on the default ring.
  - IT: Tutti i ritorni effetto sono stati disposti di nuovo sull'anello predefinito.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Select a project folder first.
  - IT: Selezionare prima una cartella progetto.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Effect {channel} removed from its link group
  - IT: Effetto {channel} rimosso dal suo gruppo di collegamento
  - [ ] OK    Fix: 

## `effects.sends`

- **`announce.forbidden`**
  - EN: an effect cannot feed itself
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.into`**
  - EN: into effect
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.off`**
  - EN: off
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.on`**
  - EN: on
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fieldClosed`**
  - EN: The channels of the matrix have changed: the level being typed was not applied.
  - IT: I canali della matrice sono cambiati: il livello che si stava scrivendo non è stato applicato.
  - [ ] OK    Fix: 

- **`gesture.level`**
  - EN: Effect Send Level
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.toggle`**
  - EN: Effect Send Switch
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: Click a cell to switch a send; drag up or down to set its level (Shift = fine), or right-click to type it in dB. With the arrow keys: Enter or Space switches, + and - move the level. Rows: every input, then every effect return. Columns: every effect. The hatched diagonal is an effect feeding itself, which is refused.
  - IT: Cliccare una cella per attivare una mandata; trascinare in su o in giù per impostarne il livello (Shift = fine), o fare clic destro per digitarlo in dB. Con le frecce della tastiera: Invio o Spazio attiva o disattiva, + e - spostano il livello. Righe: ogni ingresso, poi ogni ritorno effetto. Colonne: ogni effetto. La diagonale tratteggiata è un effetto che alimenta se stesso, cosa non consentita.
  - [ ] OK    Fix: 

## `effects.settings`

- **`note`**
  - EN: Everything here except the Loop guard switch applies at the next Processing start: the engine reads these settings when it prepares.
  - IT: Tutto ciò che è qui, eccetto l'interruttore Loop guard, si applica al prossimo avvio del Processing: il motore legge queste impostazioni quando si prepara.
  - [ ] OK    Fix: 

## `eq.status`

- **`off`**
  - EN: EQ OFF
  - IT: EQ OFF
  - [ ] OK    Fix: 

- **`on`**
  - EN: EQ ON
  - IT: EQ ON
  - [ ] OK    Fix: 

## `fileManager.dialogs`

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - IT: Seleziona cartella di progetto
  - [ ] OK    Fix: 

## `fileManager.errors`

- **`backupFailed`**
  - EN: Could not back up {file} into {folder}, so it was not saved: the file on disk is unchanged.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`backupNotFound`**
  - EN: Backup not found
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`channelListMismatchNotConfirmed`**
  - EN: Load refused: the channel list in {path} differs from this session and the load was not confirmed.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configStateInvalid`**
  - EN: Config state is invalid
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedApply`**
  - EN: Failed to apply: {sections}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedCreateFolder`**
  - EN: Failed to create project folder: {path}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedCreateValueTree`**
  - EN: Failed to create ValueTree from XML: {path}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedCreateXML`**
  - EN: Failed to create XML from state
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedParseXML`**
  - EN: Failed to parse XML file: {path}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedWriteFile`**
  - EN: Failed to write file: {path}. The file on disk is unchanged.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fileNotFound`**
  - EN: File not found: {path}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`invalidConfigStructure`**
  - EN: Invalid configuration file structure
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noEffectDataInFile`**
  - EN: No effects data found in file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noInputDataInFile`**
  - EN: No input data found in file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noInputDataInSnapshot`**
  - EN: No input data in snapshot
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noLFOPresetDataInFile`**
  - EN: No LFO preset data found in file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noNetworkDataInFile`**
  - EN: No network data found in file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noNetworkSections`**
  - EN: No network sections found in file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noOutputDataInFile`**
  - EN: No output data found in file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noProjectFolder`**
  - EN: No project folder specified
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noReverbDataInFile`**
  - EN: No reverb data found in file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noScopeDataInTemplate`**
  - EN: No scope data found in template file
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noSystemDataInFile`**
  - EN: No valid system data found in file: {path}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noValidProjectFolder`**
  - EN: No valid project folder
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixEffects`**
  - EN: Effects: 
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixInputs`**
  - EN: Inputs: 
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixNetwork`**
  - EN: Network: 
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixOutputs`**
  - EN: Outputs: 
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixReverbs`**
  - EN: Reverbs: 
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixSystem`**
  - EN: System: 
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reservedSnapshotName`**
  - EN: Not a usable snapshot name: {name}. Windows reserves it for a device (CON, PRN, AUX, NUL, COM1-9, LPT1-9), or it holds one of < > " | ? * or a control character.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`snapshotDoesNotExist`**
  - EN: Snapshot does not exist
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot not found
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`snapshotNotFoundNamed`**
  - EN: Snapshot not found: {name}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`unusableSnapshotName`**
  - EN: Not a usable snapshot name: {name}. A name cannot contain /, \ or :
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `fileManager.warnings`

- **`listsDiffer`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check their hardware patch, then store the complete config.
  - IT: system.xml e {file} elencano canali diversi ({channels}). Lo spettacolo li ha tutti: controllate il loro patch hardware, poi salvate la configurazione completa.
  - [ ] OK    Fix: 

- **`listsDifferNoPatch`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check them, then store the complete config.
  - IT: system.xml e {file} elencano canali diversi ({channels}). Lo spettacolo li ha tutti: controllateli, poi salvate la configurazione completa.
  - [ ] OK    Fix: 

- **`noLastShow`**
  - EN: No show is opened: there is no last show to open.
  - IT: Nessuno spettacolo aperto: non c'è un ultimo spettacolo da aprire.
  - [ ] OK    Fix: 

- **`noShowAt`**
  - EN: No show is opened: there is none at {path}
  - IT: Nessuno spettacolo aperto: non ce n'è uno in {path}
  - [ ] OK    Fix: 

- **`notOpened`**
  - EN: (not opened)
  - IT: (non aperto)
  - [ ] OK    Fix: 

## `headTrackerSetup`

- **`checkingDongle`**
  - EN: Written. Waiting for the dongle to answer...
  - IT: Scritto. In attesa della risposta del dongle...
  - [ ] OK    Fix: 

- **`checkingUnit`**
  - EN: Written. Waiting for the dongle to hear the head unit...
  - IT: Scritto. In attesa che il dongle senta l'unità da testa...
  - [ ] OK    Fix: 

- **`dongleCurrent`**
  - EN: Dongle: firmware {version}
  - IT: Dongle: firmware {version}
  - [ ] OK    Fix: 

- **`dongleIncompatible`**
  - EN: The connected dongle does not work with this app. Set it up again.
  - IT: Il dongle collegato non funziona con questa app. Prepararlo di nuovo.
  - [ ] OK    Fix: 

- **`dongleOther`**
  - EN: Dongle: firmware {version}. This app brings {wanted}: set the dongle up again, and all head units too.
  - IT: Dongle: firmware {version}. Questa app include {wanted}: preparare di nuovo il dongle e tutte le unità da testa.
  - [ ] OK    Fix: 

- **`dongleSilent`**
  - EN: The firmware is written, but the dongle does not answer. Disconnect it, connect it again, and close other programs that use it.
  - IT: Il firmware è stato scritto, ma il dongle non risponde. Scollegarlo, ricollegarlo e chiudere gli altri programmi che lo usano.
  - [ ] OK    Fix: 

- **`dongleWorks`**
  - EN: The dongle works, with firmware {version}. Label it, because all boards look the same. Now set up the head units.
  - IT: Il dongle funziona, con il firmware {version}. Etichettarlo, perché tutte le schede sono uguali. Ora preparare le unità da testa.
  - [ ] OK    Fix: 

- **`found`**
  - EN: Board found on {drive}. What should it be?
  - IT: Scheda trovata su {drive}. Che cosa deve diventare?
  - [ ] OK    Fix: 

- **`foundNoSensor`**
  - EN: Board found on {drive}. It has no motion sensor, so it can only be a dongle.
  - IT: Scheda trovata su {drive}. Non ha un sensore di movimento, quindi può essere solo un dongle.
  - [ ] OK    Fix: 

- **`intro`**
  - EN: Makes a Seeed XIAO nRF52840 Sense into the dongle, which stays on the computer, or into a head unit. Connect one board by USB and press its reset button (RST) twice quickly.
  - IT: Trasforma una Seeed XIAO nRF52840 Sense nel dongle, che resta collegato al computer, o in un'unità da testa. Collegare una scheda via USB e premere due volte rapidamente il suo pulsante di reset (RST).
  - [ ] OK    Fix: 

- **`noDongle`**
  - EN: No dongle connected.
  - IT: Nessun dongle collegato.
  - [ ] OK    Fix: 

- **`noDrive`**
  - EN: If no board is found, try another USB cable: many only carry power.
  - IT: Se non viene trovata alcuna scheda, provare un altro cavo USB: molti portano solo l'alimentazione.
  - [ ] OK    Fix: 

- **`noUnits`**
  - EN: No head unit is heard. One with other firmware may not be: set it up again.
  - IT: Nessuna unità da testa ricevuta. Una con un altro firmware potrebbe non esserlo: prepararla di nuovo.
  - [ ] OK    Fix: 

- **`notChecked`**
  - EN: The firmware is written, but could not be checked: no dongle was connected. With one, the head unit appears below.
  - IT: Il firmware è stato scritto, ma non è stato possibile verificarlo: nessun dongle era collegato. Con un dongle, l'unità da testa appare qui sotto.
  - [ ] OK    Fix: 

- **`otherBoard`**
  - EN: The board on {drive} is not a XIAO nRF52840 ({board}).
  - IT: La scheda su {drive} non è una XIAO nRF52840 ({board}).
  - [ ] OK    Fix: 

- **`otherDongle`**
  - EN: The firmware is written, but the dongle that answers has firmware {version}. Is another dongle connected?
  - IT: Il firmware è stato scritto, ma il dongle che risponde ha il firmware {version}. È collegato un altro dongle?
  - [ ] OK    Fix: 

- **`receiverOff`**
  - EN: USB head trackers are switched off in the settings file (headtrackUsbEnabled).
  - IT: Gli head tracker USB sono disattivati nel file delle impostazioni (headtrackUsbEnabled).
  - [ ] OK    Fix: 

- **`several`**
  - EN: More than one board is in setup mode. Leave only one connected.
  - IT: Più di una scheda è in modalità di preparazione. Lasciarne collegata solo una.
  - [ ] OK    Fix: 

- **`unitSilent`**
  - EN: The firmware is written, but the dongle does not hear the head unit. Keep it powered and near the dongle, and try again.
  - IT: Il firmware è stato scritto, ma il dongle non sente l'unità da testa. Tenerla alimentata e vicina al dongle, poi riprovare.
  - [ ] OK    Fix: 

- **`unitSilentOldDongle`**
  - EN: The firmware is written, but the dongle has firmware {version} and may not hear the head unit. Set up the dongle with {wanted} too.
  - IT: Il firmware è stato scritto, ma il dongle ha il firmware {version} e potrebbe non sentire l'unità da testa. Preparare anche il dongle con {wanted}.
  - [ ] OK    Fix: 

- **`unitWorks`**
  - EN: Head unit {unit} works, with firmware {version}. Label it with this name: it is now in the Head Tracking list.
  - IT: L'unità da testa {unit} funziona, con il firmware {version}. Etichettarla con questo nome: ora è nell'elenco Head Tracking.
  - [ ] OK    Fix: 

- **`unitsHeard`**
  - EN: Head units heard: {units}
  - IT: Unità da testa ricevute: {units}
  - [ ] OK    Fix: 

- **`versionNote`**
  - EN: This app brings firmware {version}. Set up the dongle and all head units with it: boards with different firmware may not hear each other.
  - IT: Questa app include il firmware {version}. Preparare con esso il dongle e tutte le unità da testa: schede con firmware diverso potrebbero non sentirsi.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for a board in setup mode...
  - IT: In attesa di una scheda in modalità di preparazione...
  - [ ] OK    Fix: 

- **`writeFailed`**
  - EN: The firmware could not be written ({reason}). Press the board's reset button twice quickly and try again.
  - IT: Impossibile scrivere il firmware ({reason}). Premere due volte rapidamente il pulsante di reset della scheda e riprovare.
  - [ ] OK    Fix: 

- **`writing`**
  - EN: Writing the firmware. Leave the board connected...
  - IT: Scrittura del firmware. Lasciare collegata la scheda...
  - [ ] OK    Fix: 

## `help.admOsc`

- **`body`**
  - EN: ADM-OSC is a protocol aiming to improve interoperability for spatial sound. It sends Cartesian positions (X, Y, Z) or polar values (AED for Azimuth, Elevation, Distance) from the console or from a DAW's automation curves.\nData is sent normalised:\n- between -1.0 and 1.0 for X, Y and Z;\n- between 0.0 to 1.0 for distance,\n- between -180° to 180° for Azimuth\n- between -90° to 90° for elevation.\nThe origin point can be moved and the mapping can also be adjusted in different segments for the inner and outer parts of the stage.\nWhen dragging the handles on the graphs, holding the shift key will apply symmetrical adjustments on the opposite side.
  - IT: Mappature ADM-OSC\n\nADM-OSC è un protocollo che mira a migliorare l'interoperabilità del suono spaziale. Invia posizioni cartesiane (X, Y, Z) o valori polari (AED per Azimut, Elevazione, Distanza) dalla console o dalle curve di automazione di una DAW.\nI dati vengono inviati normalizzati:\n- tra -1.0 e 1.0 per X, Y e Z;\n- tra 0.0 e 1.0 per la distanza,\n- tra -180° e 180° per l'azimut\n- tra -90° e 90° per l'elevazione.\nIl punto di origine può essere spostato e la mappatura può essere regolata in segmenti diversi per le parti interne ed esterne del palcoscenico.\nTrascinando le maniglie sui grafici, tenendo premuto il tasto Maiusc si applicano regolazioni simmetriche sul lato opposto.
  - [ ] OK    Fix: 

- **`title`**
  - EN: ADM-OSC Mappings
  - IT: ADM-OSC Mappings
  - [ ] OK    Fix: 

## `help.automOtion`

- **`body`**
  - EN: One time movement can also be programmed and triggered manually or triggered by sound level.\nThe coordinates are either relative from the start position or absolute relative to the origin point.\nThe input can either stay at the end position or revert to the starting position.\nInput position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.\nFor audio level triggering select the sound level above which the movement will start. When the sound drops below the reset level the movement will be rearmed, ready to be triggered again. New movement automation will not be possible while the input is moving.
  - IT: Movimenti singoli possono essere programmati e attivati manualmente o dal livello sonoro.\nLe coordinate sono relative dalla posizione iniziale o assolute rispetto al punto di origine.\nL'ingresso può rimanere alla posizione finale o tornare alla posizione iniziale.\nLa posizione non può essere modificata durante il movimento, ma l'interazione cambierà l'offset di posizione.\nPer l'attivazione per livello audio, selezionare la soglia. Quando il suono scende sotto il livello di ripristino, il movimento verrà riarmato.
  - [ ] OK    Fix: 

- **`title`**
  - EN: AutomOtion
  - IT: AutomOtion
  - [ ] OK    Fix: 

## `help.binaural`

- **`body`**
  - EN: The Binaural renderer is used for:\n- listening to a rough spatial mix on headphones,\n- creating a mix for stereo output,\n- listening to a single soloed track through the spatial processing.\nThis may take the place of your master mix if it's only feeding headphones and media mix.\n\nRender Mode selects the algorithm: ORTF (legacy) emulates a virtual microphone pair; Structural HRTF is a parametric head model (adjust Head Radius to your head); SOFA file renders measured HRTFs — the built-in SADIE II KU100 set or your own SOFA files imported into the project.\n\nOrbit and Head Yaw are two different things, and it matters. Orbit is WHERE YOU SIT: it moves the listener around a circle of Listener Distance about the stage origin, always facing the origin. It does not turn your head — it walks you around the room, so every source changes distance and gets louder or quieter. Head Yaw turns you on the spot from that seat. The Map shows the listener as a head glyph so you can see which one you moved.\n\nHead Tracking rotates the scene with your head so it stays anchored to the stage. Select Webcam (camera-based, no extra hardware) or, when a USB receiver is connected, a head tracker itself — every tracker in range appears as its own entry. Look at the stage center and press Set Zero to calibrate; the Head Yaw dial and the live readout below the selector both follow the tracker. Yaw is measured from your seat, so zero always means facing the origin and changing Orbit re-aims the tracker's zero with you. Manual orientation uses the yaw/pitch/roll values from the Listener Geometry panel (head glyph button) instead.\n\nIn the HRTF modes the spatialised reverb is also rendered at the node positions (studio preview only, balanced by the reverb level); the listener placement (orbit, sideways offset, ear height) lives in the Listener Geometry panel. Note ORTF (legacy) ignores the sideways offset and ear height and always uses 1.5 m, so switching between it and an HRTF mode can move the listener. Delay and level settings allow you to eventually match the sound at the FOH position.
  - IT: Renderer Binaurale\n\nIl Binaural Renderer è utilizzato per:\n- ascoltare un mix spaziale approssimativo in cuffia,\n- creare un mix per uscita stereo,\n- ascoltare una traccia solista attraverso l'elaborazione spaziale.\nPuò sostituire il mix master se alimenta solo cuffie e mix media.\nLa posizione di ascolto può essere regolata in profondità dal punto di origine e in orientamento. Le impostazioni di ritardo e livello permettono di allineare il suono alla posizione FOH.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Binaural Renderer
  - IT: Binaural Renderer
  - [ ] OK    Fix: 

## `help.clusters`

- **`body`**
  - EN: Clusters are groups of inputs that can be manipulated and animated as a whole.\nEach input can only be part of one cluster.\nEach cluster can only have one input with tracking fully enabled. Then this input will become the reference points for the cluster.\nIf no input with tracking is part of the cluster then there are two modes for the reference point of the cluster. Either the first input assigned in the list becomes the reference or the barycentre, in other words the center of gravity or the middle of the shape formed by the assigned inputs.\nAll inputs of the clusters can be moved by dragging the reference point. The individual inputs (other than a first input that would be a reference point) can still be adjusted individually. Dragging an input with tracking activated that is also a reference point for a cluster will affect its position offset and the position of the other inputs of the cluster normally.\nAll inputs in a cluster can be rotated or scaled around the reference point.\nAll clusters can be assigned an animation via an LFO. The positions X, Y and Z, the rotation and scale of the cluster can be controlled. The LFO has a period and a phase setting. Each individual parameter has shape, amplitude, rate and phase. The LFO settings can be assigned to pads for a quick recall. A right click will store the LFO parameters to a pad. Double clicking the top of the pad will allow to edit the name of the preset. Clicking or tapping a pad will recall the settings whether the LFO is running or not, but it will not start it if is isn't. A double click/tap will load and start the LFO.\nAll input clusters share the same set of LFO presets.
  - IT: I cluster sono gruppi di ingressi che possono essere manipolati e animati come un insieme.\nOgni ingresso può far parte di un solo cluster.\nOgni cluster può avere un solo ingresso con tracking completamente abilitato, che diventa il punto di riferimento.\nSe nessun ingresso con tracking è presente, ci sono due modi: il primo ingresso assegnato o il baricentro degli ingressi assegnati.\nTutti gli ingressi possono essere spostati trascinando il punto di riferimento. Gli ingressi individuali possono essere regolati separatamente. Trascinare un ingresso con tracking attivato che è anche punto di riferimento influenzerà il suo offset di posizione e la posizione degli altri ingressi del cluster normalmente.\nTutti gli ingressi di un cluster possono essere ruotati o scalati attorno al punto di riferimento.\nTutti i cluster possono ricevere un'animazione via LFO. Le posizioni X, Y, Z, la rotazione e la scala possono essere controllate. Le impostazioni LFO possono essere assegnate ai pad. Un clic destro memorizzerà i parametri LFO in un pad. Doppio clic sulla parte superiore del pad permette di modificare il nome del preset. Un clic o tap richiama le impostazioni che il LFO sia attivo o meno, ma non lo avvierà. Un doppio clic/tap caricherà e avvierà il LFO.\nTutti i cluster condividono lo stesso set di preset LFO.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Clusters
  - IT: Cluster
  - [ ] OK    Fix: 

## `help.diagnostics`

- **`body`**
  - EN: The diagnostic tools are hidden by default: long-press the Diagnostics button below to show or hide them. They appear automatically when the previous session did not shut down cleanly.\nTo send feedback or report a problem, click Report Issue: it opens the project's GitHub issue tracker in your browser. Describe what happened, what you expected and the steps to reproduce it, then attach the exported diagnostic data.\nExport Logs copies the useful data to a WFS-DIY-logs folder at the location you choose: the logs of the current and up to five previous sessions, plus the application settings file. Attach this folder (or a zip of it) to your report.\nThe session logs contain start-up information (application version, operating system, CPU, channel counts), project loading, network activity and errors. No audio is ever recorded.\nOpen Log Folder shows the raw session logs on disk (the WFS-DIY/logs folder in the user application data directory), useful to find a specific session.\nCopy System Info puts a short summary on the clipboard — application version, operating system, CPU and the current audio device with its sample rate and buffer size — ready to paste into an issue.
  - IT: Gli strumenti di diagnostica sono nascosti per impostazione predefinita: una pressione prolungata sul pulsante Diagnostics li mostra o li nasconde. Compaiono automaticamente se la sessione precedente non si è chiusa correttamente.\nPer inviare un feedback o segnalare un problema, fare clic su «Segnala problema» (Report Issue): si apre l'issue tracker GitHub del progetto nel browser. Descrivere cosa è successo, cosa ci si aspettava e i passaggi per riprodurlo, quindi allegare i dati di diagnostica esportati.\n«Esporta log» (Export Logs) copia i dati utili in una cartella WFS-DIY-logs nella posizione scelta: i log della sessione corrente e di fino a cinque sessioni precedenti, più il file delle impostazioni dell'applicazione. Allegare questa cartella (o uno zip) alla segnalazione.\nI log di sessione contengono le informazioni di avvio (versione dell'applicazione, sistema operativo, CPU, numero di canali), il caricamento dei progetti, l'attività di rete e gli errori. L'audio non viene mai registrato.\n«Apri cartella log» (Open Log Folder) mostra i log grezzi su disco (cartella WFS-DIY/logs nei dati applicazione dell'utente), utile per trovare una sessione specifica.\n«Copia info di sistema» (Copy System Info) mette un breve riepilogo negli appunti — versione dell'applicazione, sistema operativo, CPU e dispositivo audio corrente con frequenza di campionamento e dimensione del buffer — pronto da incollare in una segnalazione.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Diagnostics & Feedback
  - IT: Diagnostica e feedback
  - [ ] OK    Fix: 

## `help.effects`

- **`body`**
  - EN: An effects channel is a chain of eleven modules (distortion, two EQs, two dynamics, chorus/flanger, phaser, tremolo, reverb, multitap delay, bitcrusher) fed by inputs and by other effects through the sends matrix. Its output is a RETURN placed on the stage like an input: it renders through the WFS arrays from its own position, with the same feed orientation, attenuation law and mutes an input has.\nThe header mirrors the Reverb tab: channel selector, name, map visibility, Edit on Map, Solo Effects, Mute, Solo and the emergency Clear (long-press; hold Ctrl to clear every chain). The three dots are the engine's word on this channel: loop guard tripped, part of a feedback cycle, fed by an input (the entry point of its bunch).\nLink groups are not like reverbs, which are one system: a channel in a group shares its chain (order, bypasses, module parameters) with the other members by each member's link mode - Absolute copies, Relative keeps the offset, Off receives nothing - while its movements, sends, mutes and position never propagate. Ctrl-drag any control to edit this channel alone. Mute Group mutes every member once and leaves each independently editable.
  - IT: Un canale effetto è una catena di undici moduli (distorsione, due EQ, due dinamiche, chorus/flanger, phaser, tremolo, riverbero, delay multitap, bitcrusher) alimentata dagli ingressi e da altri effetti tramite la matrice delle mandate. La sua uscita è un RITORNO posizionato sul palco come un ingresso: viene riprodotto dagli array WFS dalla propria posizione, con lo stesso orientamento, la stessa legge di attenuazione e gli stessi mute di un ingresso.\nL'intestazione riprende quella della scheda Reverb: selettore del canale, nome, visibilità sulla mappa, Edit on Map, Solo Effects, Mute, Solo e Clear di emergenza (pressione lunga; tenere premuto Ctrl per svuotare tutte le catene). I tre indicatori riportano lo stato del motore per questo canale: protezione anello scattata, parte di un anello di retroazione, alimentato da un ingresso (punto di ingresso del suo gruppo).\nI gruppi di collegamento non sono come i riverberi, che formano un unico sistema: un canale in un gruppo condivide la sua catena (ordine, bypass, parametri dei moduli) con gli altri membri secondo la modalità di collegamento di ciascuno — Absolute copia, Relative mantiene lo scarto, Off non riceve nulla — mentre movimenti, mandate, mute e posizione non si propagano mai. Trascinare un controllo con Ctrl per modificare solo questo canale. Mute Group mette in mute ogni membro una volta e lascia ciascuno modificabile separatamente.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects
  - IT: Effetti
  - [ ] OK    Fix: 

## `help.effectsChain`

- **`body`**
  - EN: The strip shows the eleven modules in their current order: click a tile to edit that module, drag it left or right to move it in the chain. The dot on a tile says whether the module is ON, the bar shows its output level (gain reduction for Dynamics). The badge above says who else hears an edit; beside it the chain bypass (click-free, latency held) and the chain's latency.\nEach module's controls come from the CSV that documents them. The EQs add an interactive display and six band strips with Flatten and per-band Reset long-presses; the Dynamics add a gain-reduction meter; the delay adds its eight tap rows (dormant taps and Pattern-mode times dimmed); the reverb adds models and presets: the Model menu picks the reverb itself (FDN, Plate, Modulated Hall or Shimmer) and only that model's controls are shown, and a preset sets the model, the early reflections and the room at once - editing any of those values turns it back to Custom, while Tone and Mix stay as you set them.
  - IT: La striscia mostra gli undici moduli nel loro ordine attuale: cliccare un riquadro per modificare quel modulo, trascinarlo a sinistra o a destra per spostarlo nella catena. Il punto su un riquadro indica se il modulo è ON, la barra mostra il suo livello di uscita (riduzione di guadagno per Dynamics). Il badge sopra indica chi altro sente una modifica; accanto ci sono il bypass della catena (senza click, con latenza mantenuta) e la latenza della catena.\nI controlli di ogni modulo provengono dal CSV che li documenta. Gli EQ aggiungono un display interattivo e sei strisce di banda con Flatten e Reset a pressione lunga per banda; le Dynamics aggiungono un indicatore di riduzione di guadagno; il delay aggiunge le sue otto righe di tap (tap dormienti e tempi in modalità Pattern attenuati); il riverbero aggiunge modelli e preset: il menu Model sceglie il riverbero vero e proprio (FDN, Plate, Modulated Hall o Shimmer) e mostra solo i controlli di quel modello, mentre un preset imposta in una volta modello, prime riflessioni e ambiente - modificare uno qualsiasi di questi valori lo riporta a Custom, mentre Tone e Mix restano come li avete impostati.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Chain
  - IT: Effects Chain
  - [ ] OK    Fix: 

## `help.effectsMovements`

- **`body`**
  - EN: The LFO and AutomOtion of an effect return, laid out as the Inputs tab lays out the same two blocks. Both travel as OFFSETS the calculation engine adds to the authored position, and the two add to each other: the return always comes home, and the position you set is never overwritten.\nThere is no Stay/Return (a movement that ended somewhere else would move the room itself), no gyrophone (a return has no brightness cone to rotate) and no jitter. The feed geometry follows the base position; only the return follows base + offsets.
  - IT: L'LFO e l'AutomOtion di un ritorno effetto, disposti come la scheda Inputs dispone gli stessi due blocchi. Entrambi viaggiano come SCOSTAMENTI che il motore di calcolo aggiunge alla posizione impostata, e i due si sommano tra loro: il ritorno torna sempre a casa e la posizione impostata non viene mai sovrascritta.\nNon c'è Stay/Return (un movimento che finisse altrove sposterebbe la stanza stessa), né Gyrophone (un ritorno non ha un cono di brillantezza da ruotare), né jitter. La geometria della mandata segue la posizione di base; solo il ritorno segue base + scostamenti.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Movements
  - IT: Effects Movements
  - [ ] OK    Fix: 

## `help.effectsSends`

- **`body`**
  - EN: The whole sends matrix, not one row: every input and every effect return as a source row, every effect as a destination column. Click a cell to switch a send, drag up or down to set its level (Shift = fine), right-click to type the level in dB, use the wheel to nudge. The hatched diagonal is an effect feeding itself, which is refused.\nThe selected effect's column is highlighted and the two buttons switch every send into it. A green badge marks a column fed by an input - the entry point of its bunch - and an amber one a column inside a feedback cycle. The loop guard (Settings) mutes a feed that runs away; Clear on the header flushes a chain that already has.
  - IT: L'intera matrice delle mandate, non una sola riga: ogni ingresso e ogni ritorno effetto come riga sorgente, ogni effetto come colonna di destinazione. Cliccare una cella per attivare una mandata, trascinare in su o in giù per impostarne il livello (Shift = fine), fare clic destro per digitare il livello in dB, usare la rotellina per ritoccarlo. La diagonale tratteggiata è un effetto che alimenta se stesso, cosa non consentita.\nLa colonna dell'effetto selezionato è evidenziata e i due pulsanti attivano tutte le mandate verso di essa. Un badge verde segna una colonna alimentata da un ingresso - il punto di ingresso del suo gruppo - e uno ambra una colonna dentro un ciclo di retroazione. Il Loop guard (Settings) mette in mute una mandata che sta andando fuori controllo; Clear nell'intestazione svuota una catena che ci è già andata.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Matrix
  - IT: Matrice degli effetti
  - [ ] OK    Fix: 

## `help.effectsSettings`

- **`body`**
  - EN: The nine settings every effects channel shares: the eight link-group names and the mode a NEW channel is stamped with; whether effects feed each other geometrically or through the matrix alone; the worker threads, the return cushion, the loop guard and its ceiling, the longest delay any chain may buffer, and the compute device of the feed stage.\nEverything here except the loop-guard switch applies at the next Processing start, because the engine reads these settings when it prepares. Re-layout (long-press) lays every effect return out on the default ring again and hands the positions back to the application.
  - IT: Le nove impostazioni condivise da ogni canale effetto: i nomi degli otto gruppi di collegamento e la modalità con cui viene impostato un NUOVO canale; se gli effetti si alimentano tra loro in modo geometrico o solo tramite la matrice; i thread di lavoro, il margine dei ritorni, il loop guard e la sua soglia, il ritardo più lungo che una catena può mettere in buffer e il dispositivo di calcolo dello stadio di mandata.\nTutto ciò che è qui, eccetto l'interruttore del loop guard, si applica al prossimo avvio del Processing, perché il motore legge queste impostazioni quando si prepara. Re-layout (pressione lunga) dispone di nuovo ogni ritorno effetto sull'anello predefinito e restituisce le posizioni all'applicazione.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Settings
  - IT: Effects Settings
  - [ ] OK    Fix: 

## `help.floorReflections`

- **`body`**
  - EN: Simulating the floor reflections improves the naturalness of the sound. We don't expect sounds to play in a soundproof anechoic chamber. This setting helps recreate the expected floor reflections.\nThe level of the floor reflections can be adjusted as well as the low cut and the high frequency shelf filters. Diffusion adds a bit of chaos to simulate the unevenness of the floor.
  - IT: Riflessioni del Pavimento\n\nSimulare le riflessioni del pavimento migliora la naturalezza del suono. Non ci aspettiamo che i suoni vengano riprodotti in una camera anecoica insonorizzata. Questa impostazione aiuta a ricreare le riflessioni del pavimento attese.\nIl livello delle riflessioni del pavimento può essere regolato così come i filtri taglia basso e shelf alte frequenze. La diffusione aggiunge un po' di caos per simulare le irregolarità del pavimento.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Floor Reflections
  - IT: Floor Reflections
  - [ ] OK    Fix: 

## `help.gradientMap`

- **`body`**
  - EN: Gradient maps allow to control attenuation, height and high frequency filtering (shelf with a smooth slope centered at 1kHz) depending on the X, Y position. For example, you can fade out a sound when entering a certain zone, you can have high frequency roll-off when moving away from the front of the stage, you can automatically adjust the height of an actor even when they are standing on elevated platforms without having to control height manually.\nThere are three layers for attenuation, height and HF shelf. They can be toggled on and off and they also can be hidden. The focused layer will look dimmed if disabled. Unfocused layers will look dimmed if active and only the shape outlines will be visible if they are deactivated.\nEach layer has a mapping control for white and black to adjust the range of the effect. The curve setting adjusts the transition.\nEach layer can have editable shapes (rectangle, ellipse or polygon) with either a single shade of grey, a linear gradient or a radial gradient. End points of the gradients can be adjusted.\nWhen creating a polygon click for each corner. Double-clicking will create a last corner and close the shape.\nDouble-clicking an existing point on a rectangle or a polygon will remove this corner. Double-clicking on a side will add a new point.\nThe scale and rotation of each shape can be edited for its center or from the origin point.\nWhen enabled the corner points of the rectangles and polygons can also be edited individually.\nShapes and layers can be copied to another layer on the same input or any other input.\nGradient map settings are stored in the input files.
  - IT: Mappe Gradiente\n\nLe mappe gradiente permettono di controllare attenuazione, altezza e filtraggio alte frequenze (shelf con pendenza morbida centrata a 1kHz) in funzione della posizione X, Y. Ad esempio, è possibile attenuare un suono entrando in una zona, applicare roll-off delle alte frequenze allontanandosi dal fronte del palco o regolare automaticamente l'altezza di un attore su piattaforme rialzate.\nCi sono tre livelli: attenuazione, altezza e shelf HF. Possono essere attivati/disattivati e nascosti.\nOgni livello ha controlli di mappatura bianco e nero per regolare il range dell'effetto. L'impostazione della curva regola la transizione.\nOgni livello può avere forme modificabili (rettangolo, ellisse o poligono) con grigio uniforme, gradiente lineare o radiale.\nPer creare un poligono, cliccare per ogni angolo. Doppio clic chiude la forma.\nDoppio clic su un punto lo rimuove. Doppio clic su un lato aggiunge un punto.\nScala e rotazione possono essere modificate dal centro o dall'origine.\nForme e livelli possono essere copiati.\nLe impostazioni sono salvate nei file di ingresso.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Gradient Maps
  - IT: Gradient Maps
  - [ ] OK    Fix: 

## `help.inputAdvanced`

- **`body`**
  - EN: - Sidelines and Fringe enable muting when an input comes close to the limits of a rectangular stage (except downstage).\n- Tracking can be enabled and the ID of the tracker can be selected. The amount of smoothing on the position can also be adjusted.\n- Maximum Speed can be engaged and the speed limit adjusted. The system will apply a gradual acceleration and deceleration when the movement starts and finishes. When Path is enabled, the system will track the path followed by the input and will not go in a straight line to the final position. This is especially handy if movements have to be operated manually.\n- Height Factor lets you work in 2D, when set to 0%, or full 3D, when set at 100%, and anything in between. It's the ratio of the height in the level and delay calculations. If you wish to use floor reflections, set it to 100% and use the parallax correction of the output parameters.
  - IT: - Le linee laterali e la zona di transizione consentono il mute quando un ingresso si avvicina ai bordi di un palco rettangolare (eccetto il bordo anteriore lato pubblico).\n- Il Tracking può essere attivato e l'ID del tracker selezionato. Anche lo smussamento della posizione può essere regolato.\n- La Velocità Massima può essere attivata e il limite di velocità regolato. Il sistema applicherà accelerazione e decelerazione graduali all'inizio e alla fine del movimento. Quando la modalità Percorso è attiva, il sistema seguirà il tracciato preso dall'ingresso e non andrà in linea retta verso la posizione finale. È particolarmente utile se i movimenti devono essere operati manualmente.\n- Il Fattore di Altezza permette di lavorare in 2D, quando impostato a 0%, o in 3D completo, quando impostato a 100%, e tutto in mezzo. È il rapporto dell'altezza nei calcoli di livello e ritardo. Se desidera utilizzare le Floor Reflections, impostarlo al 100% e usare la correzione di parallasse nei parametri di uscita.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Controls
  - IT: Controlli avanzati
  - [ ] OK    Fix: 

## `help.inputBasic`

- **`body`**
  - EN: Inputs have a wide variety of settings to account for different situations necessitating realistic sound reinforcement or creative tools for sound design.\n- Input level can be adjusted.\n- Inputs can be delayed or they can try to take into account specific latency (digital processing of wireless transmission or digital effects) and compensate for it to better align the amplification and the acoustic sound.\n- Minimal Latency can be toggled instead of Acoustic Precedence. On the other hand this tries to let the sound out through the system as soon as possible. The system scans this input's feeds to the outputs for lowest delay and subtracts it from all delays and bypasses additional Haas effect. Here the idea would be to beat the acoustic sound on stage to try and place a sound in a slightly different position by altering the location first perceived.\n- The location (position and offset) for any input can be given in Cartesian, Cylindrical or Spherical coordinates independently from the stage shape or other channels.\n- The position can be constrained to the dimensions of the stage in Cartesian coordinates or to a specific distance range in polar coordinates.\n- Flip will take symmetrical position for the given coordinate around the origin point.\n- The joystick and vertical slider allow relative control of the position.\n- Inputs can be assigned to a cluster to group them for coordinated movements.
  - IT: Gli ingressi dispongono di un'ampia varietà di impostazioni per adattarsi a diverse situazioni che richiedono sonorizzazione realistica o strumenti creativi per il sound design.\n- Il livello d'ingresso può essere regolato.\n- Gli ingressi possono essere ritardati o possono tentare di tenere conto di una latenza specifica (elaborazione digitale di trasmissione wireless o effetti digitali) e compensarla per allineare meglio l'amplificazione e il suono acustico.\n- La Minimal Latency può essere attivata al posto dell'Acoustic Precedence. Questo cerca di far uscire il suono attraverso il sistema il più velocemente possibile. Il sistema scansiona gli invii di questo ingresso alle uscite per il ritardo più basso e lo sottrae da tutti i ritardi, bypassando l'effetto Haas aggiuntivo.\n- La posizione (posizione e offset) può essere data in coordinate Cartesiane, Cilindriche o Sferiche indipendentemente dalla forma del palco o dagli altri canali.\n- La posizione può essere vincolata alle dimensioni del palco in coordinate Cartesiane o a un intervallo di distanza specifico in coordinate polari.\n- Flip prenderà la posizione simmetrica per la coordinata data attorno al punto di origine.\n- Il joystick e il cursore verticale permettono il controllo relativo della posizione.\n- Gli ingressi possono essere assegnati a un cluster per raggrupparli in movimenti coordinati.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Inputs Basic Parameters
  - IT: Parametri di base degli ingressi
  - [ ] OK    Fix: 

## `help.inputEffectSends`

- **`body`**
  - EN: This input's sends into the effect channels, one strip per effect: the same cells as the Effects Matrix of the Effects tab, seen from the input.\nThe fader sets the send level (-92 to 0 dB), a click on the value below it lets you type it, and the button switches the send on or off without touching the level, so a send can be muted and brought back at the level it had. The two buttons above switch every send of this input at once.\nAn effect this input feeds is an entry point of its bunch. What the effect does next - its chain, its position on stage and its sends into other effects - is set on the Effects tab.
  - IT: Le mandate di questo ingresso verso i canali effetto, una striscia per effetto: le stesse celle della Effects Matrix della scheda Effects, viste dall'ingresso.\nIl fader imposta il livello di mandata (-92 a 0 dB), un clic sul valore sottostante permette di digitarlo, e il pulsante attiva o esclude la mandata senza toccare il livello, così una mandata può essere silenziata e ripristinata al livello che aveva. I due pulsanti in alto agiscono su tutte le mandate di questo ingresso in una volta.\nUn effetto alimentato da questo ingresso è un punto d'ingresso del suo gruppo. Ciò che l'effetto fa poi - la sua catena, la sua posizione sul palco e le sue mandate verso altri effetti - si regola nella scheda Effects.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effect Sends
  - IT: Mandate agli effetti
  - [ ] OK    Fix: 

## `help.inputHF`

- **`body`**
  - EN: When talking away, the timbre of a voice will sound less bright. Reproducing this was the initial goal here even though we usually want to have support for voices when not addressing the audience or in bi-frontal configurations. This can be put to good use for creative effects such as having a brighter reverb on a dampened direct sound.\nThe orientation of the input in azimuth and in pitch can be set as well as the angle where the high frequencies will not be filtered.\nThe HF Shelf will set the maximum attenuation in the back of the input. There is a smooth fade (like a cosine curve) from full brightness in front to damped at the rear.
  - IT: Quando si parla girandosi, il timbro di una voce suona meno brillante. Riprodurre questo era l'obiettivo iniziale qui, anche se generalmente si desidera avere supporto per le voci quando non si rivolgono al pubblico o in configurazioni bi-frontali. Questo può essere usato per effetti creativi come avere un riverbero più brillante su un suono diretto attenuato.\nL'orientamento dell'ingresso in azimut e in elevazione può essere impostato così come l'angolo dove le alte frequenze non saranno filtrate.\nL'HF Shelf imposterà l'attenuazione massima sul retro dell'ingresso. C'è una dissolvenza graduale (come una curva coseno) dalla piena brillantezza davanti all'attenuazione dietro.
  - [ ] OK    Fix: 

- **`title`**
  - EN: High Frequency Directivity
  - IT: Direttività alta frequenza
  - [ ] OK    Fix: 

## `help.inputLevel`

- **`body`**
  - EN: There are two level attenuation models. One where the level decreases with the distance by a given ratio in dB/m. Otherwise the level is halved each time the distance doubles. This might be more realistic, but it may be too loud close to the source or not give enough focus. The former may be less physically accurate, it offers usually better control to have a more even and stable mix.
  - IT: Esistono due modelli di attenuazione del livello. Uno in cui il livello diminuisce con la distanza secondo un rapporto dato in dB/m. Altrimenti il livello si dimezza ogni volta che la distanza raddoppia. Quest'ultimo può essere più realistico, ma può essere troppo forte vicino alla sorgente o non dare abbastanza focalizzazione. Il primo può essere meno accurato fisicamente, ma offre generalmente un migliore controllo per un mix più uniforme e stabile.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Level Adjustments
  - IT: Regolazioni di livello
  - [ ] OK    Fix: 

## `help.inputMutes`

- **`body`**
  - EN: You can set for each output array a specific attenuation for the selected input.\nYou can mute each send to any output individually. There are macros to speed up the process.
  - IT: Attenuazione per array e mute di uscita\n\nPuoi impostare per ogni array di uscita un'attenuazione specifica per l'ingresso selezionato.\nPuoi silenziare ogni invio a qualsiasi uscita individualmente. Sono disponibili macro per velocizzare il processo.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Array Attenuation and Output Mutes
  - IT: Array Attenuation and Output Mutes
  - [ ] OK    Fix: 

## `help.lfo`

- **`body`**
  - EN: Input position can be automated. The LFO can control X, Y and Z position coordinates individually as well as the rotation of HF directivity (gyrophone).\nAdjust the global period and phase for the LFO.\nFor X, Y and Z coordinates select a shape, amplitude, rate and phase as desired. A circle in the XY plane would have sine for shape for X and for Y and an offset of ±90° between the two. A square would be the same but with keystone shapes.\nInput position can be moved while the LFO is running.
  - IT: La posizione dell'ingresso può essere automatizzata. Il LFO può controllare le coordinate X, Y e Z individualmente e la rotazione della direttività HF (girofono).\nRegolare il periodo e la fase globali del LFO.\nPer X, Y e Z selezionare forma, ampiezza, tasso e fase. Un cerchio nel piano XY userebbe forma sinusoidale per X e Y con ±90° di sfasamento. Un quadrato sarebbe uguale ma con forme trapezoidali.\nLa posizione può essere spostata mentre il LFO è attivo.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Input LFO
  - IT: LFO Ingresso
  - [ ] OK    Fix: 

## `help.liveSource`

- **`body`**
  - EN: A loud source on stage may not need much reinforcement through the nearby speakers. Imagine an opera singer near the edge of the stage. Normally the level distribution would make the level louder near the input position. But if it is already loud enough we should be able to not over-amplify it. This function manages this.\nThe radius and shape describe how to attenuate the level for a specific source for speakers within the radius of influence of this input. There are various shapes: a V shaped linear effect; a U shape for fast decrease within the radius; a tight V effect or a mix of the previous (sine).\nThe attenuation can be constant or level dependent like a local compression reacting to transients and to average RMS level.
  - IT: Attenuatore Sorgente Live\n\nUna sorgente potente sul palco potrebbe non aver bisogno di rinforzo attraverso gli altoparlanti vicini. Immaginate un cantante d'opera vicino al bordo del palco. Normalmente la distribuzione del livello renderebbe il suono più forte vicino alla posizione dell'ingresso. Ma se è già abbastanza forte, non dovremmo sovra-amplificarlo. Questa funzione gestisce questo.\nIl raggio e la forma descrivono come attenuare il livello per gli altoparlanti nel raggio d'influenza di questa sorgente. Ci sono varie forme: un effetto lineare a V; una U per diminuzione rapida; una V stretta o un mix dei precedenti (seno).\nL'attenuazione può essere costante o dipendente dal livello, come una compressione locale che reagisce ai transienti e al livello RMS medio.
  - [ ] OK    Fix: 

- **`legendAttenuation`**
  - EN: attenuation
  - IT: attenuazione
  - [ ] OK    Fix: 

- **`legendLinear`**
  - EN: linear
  - IT: lineare
  - [ ] OK    Fix: 

- **`legendLog`**
  - EN: log
  - IT: log
  - [ ] OK    Fix: 

- **`legendMaxAttenuation`**
  - EN: maximum attenuation
  - IT: attenuazione massima
  - [ ] OK    Fix: 

- **`legendNoAttenuation`**
  - EN: no attenuation
  - IT: nessuna attenuazione
  - [ ] OK    Fix: 

- **`legendPosition`**
  - EN: position of the source
  - IT: posizione della sorgente
  - [ ] OK    Fix: 

- **`legendRadius`**
  - EN: radius
  - IT: raggio
  - [ ] OK    Fix: 

- **`legendSine`**
  - EN: sine
  - IT: sinusoide
  - [ ] OK    Fix: 

- **`legendSquare`**
  - EN: square x²
  - IT: quadrato x²
  - [ ] OK    Fix: 

- **`title`**
  - EN: Live Source Tamer
  - IT: Live Source Tamer
  - [ ] OK    Fix: 

## `help.map`

- **`body`**
  - EN: - A left click on an input or a cluster will allow to move it by dragging it. A single finger touch will do the same.\n- A left click with the shift key pressed will add or remove inputs to the selection. A double tap and drag will act the same way.\n- A left click drag will draw a selection rectangle to select multiple inputs and clusters at the same time.\n- A left double-click or tap will reset the position offset of the input.\n- A long left click or press (0.7 to 1.2 s) with no movement will switch to the input tab with the focus on the selected input on release. Moving away cancels it even if you come back, and it is ignored for 3 s after moving or editing a marker.\n- A left click away from any input will clear the selection.\n- A right click and drag will pan the view of the map. A two finger drag with no selected input or cluster will do the same if your operating system supports multitouch.\n- The mouse wheel will zoom in and out. A two finger pinch with no selected input or cluster will also zoom in and out.\n- With stereo inputs selected the mouse wheel turns their image axis instead of zooming: 5° per notch, 1° with Shift held. Hold Ctrl/Cmd to zoom as usual.\n- A middle click will reset the view to fit the stage on the map display. There is also a dedicated set of buttons to reset the view to fit all inputs and to fit the stage respectively.\n- Selected inputs and clusters can also be moved with the arrow keys for X and Y and with the PageUp and PageDown keys for height. Hardware controllers can be used too.\n- When an input is touched, a second finger nearby can rotate the input directivity and adjust the height by pinching if your operating system allows multitouch interaction.\n- When a cluster is touched, a second finger nearby can rotate the cluster and scale it by pinching.\n- When a stereo input is touched, holding Shift makes the second finger act on the stereo image instead: rotating changes the image axis and pinching changes the width.\n- The button under the levels toggle suspends every second-finger edit on inputs and clusters. Pan, zoom and reverb pair mirroring keep working. It is not saved.\n- With a Space Mouse, holding Shift while a stereo input is selected makes the twist change the image axis and the pull/push change the width, both the same way round as the second finger: pull up to spread, push down to narrow. Shift with XY still moves the input.\n- Pressing L with stereo inputs selected locks or unlocks their image orientation. Locked, the pair spreads house left/right turned by the Axis value alone and no longer follows the source around the origin.\n- Inputs, output arrays and the reverb nodes can be hidden on the map.\n- Inputs can also be locked to prevent selecting and moving them on the map. They will still be moved by clusters, network commands, tracking and hardware controllers.\n- All reverb nodes can be moved on the map if this is enabled on the reverb tab. Holding the Ctrl/Cmd key will move each pair of reverb nodes in symmetry.\n- Inputs with offsets, LFO or with speed regulation will have a temporary position marker. But the point of interaction will remain the normal marker.\n- The Live Source Tamer radius will be displayed around input when activated.\n- There is a toggle to display the audio level for the inputs and outputs on the map tab, that's active when the audio processing is running.\n- The Edit Shapes button opens the drawing tools: lines, polygons, rectangles, ellipses and freehand outlines, each with a colour, width, dashes and a label. They are visual aids only, saved with the system configuration and shown on the remote tablet. Shapes copy to and from the gradient maps in place; an open line is closed with a straight edge there.
  - IT: - Clic sinistro su un ingresso o cluster per spostarlo trascinando.\n- Clic sinistro con Maiusc aggiunge o rimuove ingressi dalla selezione.\n- Clic sinistro trascinato disegna un rettangolo di selezione.\n- Doppio clic ripristina l'offset di posizione.\n- Clic lungo o pressione prolungata (da 0,7 a 1,2 s) senza movimento passa alla scheda dell'ingresso selezionato al rilascio. Allontanarsi lo annulla anche se si ritorna, e viene ignorato per 3 s dopo aver spostato o modificato un marcatore.\n- Clic fuori da qualsiasi ingresso cancella la selezione.\n- Clic destro trascinato sposta la vista della mappa. Trascinamento a due dita anche.\n- La rotella del mouse fa zoom. Pizzico a due dita anche.\n- Con ingressi stereo selezionati, la rotella ruota il loro asse dell'immagine invece di fare zoom: 5° per scatto, 1° tenendo premuto Shift. Tieni premuto Ctrl/Cmd per fare zoom come al solito.\n- Clic centrale ripristina la vista.\n- I tasti freccia spostano X/Y, PagSu/Giù l'altezza.\n- Un secondo dito può ruotare la direttività e regolare l'altezza.\n- Nei cluster, un secondo dito può ruotare e scalare.\n- Su un ingresso stereo toccato, tenendo premuto Shift il secondo dito agisce sull'immagine stereo: la rotazione cambia l'asse dell'immagine e il pizzico cambia la larghezza.\n- Il pulsante sotto quello dei livelli audio sospende ogni modifica con il secondo dito su ingressi e cluster. Panoramica, zoom e spostamento in simmetria delle coppie di nodi di riverbero continuano a funzionare. Lo stato non viene salvato.\n- Con uno Space Mouse, tenendo premuto Shift con un ingresso stereo selezionato, la torsione cambia l'asse dell'immagine e tirare/spingere cambia la larghezza, nello stesso verso del secondo dito: tirare verso l'alto allarga, spingere verso il basso restringe. Shift con XY sposta comunque l'ingresso.\n- Premere L con ingressi stereo selezionati blocca o sblocca l'orientamento della loro immagine. Bloccata, la coppia si apre a sinistra/destra della sala ruotata solo dal valore Asse e non segue più la sorgente attorno all'origine.\n- Gli ingressi, array di uscita e nodi di riverbero possono essere nascosti.\n- Gli ingressi possono essere bloccati.\n- I nodi di riverbero possono essere spostati. Ctrl/Cmd sposta le coppie in simmetria.\n- Il raggio del Live Source Tamer viene visualizzato quando attivato.\n- I livelli audio possono essere visualizzati sulla mappa.\n- Il pulsante Edit Shapes apre gli strumenti di disegno: linee, poligoni, rettangoli, ellissi e contorni a mano libera, ciascuno con colore, spessore, tratteggio ed etichetta. Sono solo aiuti visivi, salvati con la configurazione di sistema e mostrati sul tablet remoto. Le forme si copiano da e verso le mappe di gradiente nella stessa posizione; lì una linea aperta viene chiusa con un segmento dritto.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Map
  - IT: Mappa
  - [ ] OK    Fix: 

## `help.mcp`

- **`body`**
  - EN: The MCP server lets an AI assistant (Claude Desktop, Claude Code, ChatGPT with custom connectors) read and write the parameters of this WFS-DIY session over a local network connection.\n\nWhat the AI can do:\n• Read live state: channel counts, names, positions, attenuations, EQs, snapshots, clusters, the full parameter surface.\n• Move sources, rename channels, set cluster assignments, adjust the array layout, place outputs and reverbs.\n• Run guided workflows (system tuning walkthroughs, troubleshooting localization, snapshot management) via prepared prompt templates.\n\nOperator controls on this row:\n• AI: ON / OFF — master switch. When OFF every AI tool call is refused; when ON the AI works under the rules below.\n• AI critical actions: blocked / ALLOWED — the destructive actions (deleting snapshots, resetting DSP, changing channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.\n• Open AI History — scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.\n• The MCP URL button copies the server URL to the clipboard for AI clients that take a URL directly.\n\nOperator awareness:\n• Every AI action is recorded with origin tags. The AI History window shows the full timeline; per-row × reverses an action with its dependents.\n• If you manually adjust a parameter the AI just moved, the AI is notified and will not blindly retry. You always have the last word.\n• The Cmd/Ctrl+Alt+Z and Cmd/Ctrl+Alt+Y shortcuts undo and redo the last AI change without affecting your manual edits (which use plain Ctrl+Z as usual).\n\nTo add this server to Claude Desktop:\n  1. Open Settings → Developer → Edit Config.\n  2. Paste the JSON snippet below into claude_desktop_config.json (merge into the existing mcpServers block if you already have one).\n  3. Restart Claude Desktop. The server appears as 'wfs-diy' in the tools menu.\n\nTo add to Claude Code, run:\n  claude mcp add wfs-diy <url> -t http\n\nThe URL changes if you switch network interface or if the server falls back to a different port. The URL button on this row always reflects the live URL.
  - IT: Server IA / MCP\n\nIl MCP Server consente a un assistente IA (Claude Desktop, Claude Code, ChatGPT con connettori personalizzati) di leggere e scrivere i parametri di questa sessione WFS-DIY tramite una connessione di rete locale.\n\nCosa può fare l'IA:\n• Leggere lo stato in diretta: numero di canali, nomi, posizioni, attenuazioni, EQ, snapshot, cluster, l'intera superficie dei parametri.\n• Spostare sorgenti, rinominare canali, impostare assegnazioni di cluster, regolare il layout degli array, posizionare uscite e riverberi.\n• Eseguire flussi di lavoro guidati (assistenti di accordatura del sistema, risoluzione di problemi di localizzazione, gestione degli snapshot) tramite modelli di prompt preparati.\n\nControlli operatore in questa riga:\n• IA: ON / OFF — interruttore principale. In OFF, ogni chiamata IA viene rifiutata; in ON, l'IA opera secondo le regole sottostanti.\n• Azioni IA critiche: bloccate / CONSENTITE — le azioni distruttive (eliminare snapshot, ripristinare DSP, modificare il numero di canali) sono bloccate per impostazione predefinita. Cliccare per consentirle per 5 minuti; il riempimento rosso si svuota allo scadere della finestra, poi si blocca automaticamente.\n• Apri Cronologia IA — cronologia scorrevole di ogni modifica IA recente con annulla/ripristina per riga.\n• Il pulsante URL MCP copia l'URL del server negli appunti per i client IA che accettano un URL direttamente.\n\nConsapevolezza dell'operatore:\n• Ogni azione IA viene registrata con tag di origine. La finestra Cronologia IA mostra l'intera cronologia; la × per riga inverte un'azione con le sue dipendenze.\n• Se regola manualmente un parametro che l'IA ha appena spostato, l'IA viene avvisata e non riproverà ciecamente. Ha sempre l'ultima parola.\n• Le scorciatoie Cmd/Ctrl+Alt+Z e Cmd/Ctrl+Alt+Y annullano e ripristinano l'ultima modifica IA senza influire sulle modifiche manuali (che usano Ctrl+Z normale).\n\nPer aggiungere questo server a Claude Desktop:\n  1. Aprire Impostazioni → Sviluppatore → Modifica configurazione.\n  2. Incollare il frammento JSON sottostante in claude_desktop_config.json (unire al blocco mcpServers esistente se ne ha già uno).\n  3. Riavviare Claude Desktop. Il server appare come 'wfs-diy' nel menu strumenti.\n\nPer aggiungere a Claude Code, eseguire:\n  claude mcp add wfs-diy <url> -t http\n\nL'URL cambia se si cambia Network Interface o se il server fa fallback su una porta diversa. Il pulsante URL in questa riga riflette sempre l'URL in diretta.
  - [ ] OK    Fix: 

- **`copyButton`**
  - EN: Copy Config
  - IT: Copia configurazione
  - [ ] OK    Fix: 

- **`copyConfirm`**
  - EN: MCP config JSON copied to clipboard
  - IT: Configurazione MCP JSON copiata negli appunti
  - [ ] OK    Fix: 

- **`title`**
  - EN: AI / MCP Server
  - IT: AI / MCP Server
  - [ ] OK    Fix: 

## `help.network`

- **`body`**
  - EN: The system can communicate through several network protocols, (UDP or TCP) using OSC. OSC query can be enabled to allow the clients to discover the possible OSC paths and subscribe to some parameter updates.\nThe IP of the local machine corresponding to the selected network interface is shown. The incoming TCP and UDP ports as well as the OSC Query port.\nThere are a few specialised OSC clients such as:\n- Remote for the Android application for multitouch operation and for remote control.\n- QLab that can send data and that can also be programmed directly from the application.\n- ADM-OSC for control from consoles and DAW (see specific help).\nThe data can be filtered to only allow the data from the recorded IP addresses or to allow any client sending on the correct ports.\nThere is a Log window to see what data comes in or out, filter by the type of protocol, client and so on.\nThere is also a locator function to find a lost remote Android tablet. It will flash and sound the alarm on the missing device.
  - IT: Il sistema può comunicare attraverso diversi protocolli di rete (UDP o TCP) usando OSC. OSC Query può essere abilitato per permettere ai client di scoprire i percorsi OSC possibili e sottoscrivere aggiornamenti dei parametri.\nViene mostrato l'IP della macchina locale corrispondente all'interfaccia di rete selezionata. Le porte TCP e UDP in entrata e la porta OSC Query.\nCi sono alcuni client OSC specializzati come:\n- Remote per l'applicazione Android per operazioni multitouch e controllo remoto.\n- QLab che può inviare dati e può essere programmato direttamente dall'applicazione.\n- ADM-OSC per il controllo da console e DAW (vedere l'aiuto specifico).\nI dati possono essere filtrati. Una finestra di Log mostra i dati in entrata e in uscita.\nC'è anche una funzione di localizzazione per trovare tablet Android smarriti.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Network
  - IT: Rete
  - [ ] OK    Fix: 

## `help.outputAdvanced`

- **`body`**
  - EN: There are a few parameters to help you adjust to the acoustic sound.\nMost of these parameters are set for whole arrays unless the propagation mode is switched to off for this output in the array. Relative change can also be selected after a specific setting.\n- Orientation and On/Off Angles define what inputs each speaker will amplify. By default the speakers are pointing to the audience, away from the stage. Inputs in the green sector will be amplified, but not the ones in front of the speaker, in the red sector. There is a fade between both sectors. For sub-bass speakers which usually come in limited numbers and locations, opening all the way to the maximum will allow you to have all inputs possibly picked up by the subwoofers.\n- HF Damping simulates the loss of high frequency with distance. Speakers close to the listeners can have more than speakers away from the stage and the listeners.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied. Again for Sub-bass in case you only have two and don't want to lose too much level or have hot-spots it may be wise to lower this setting to 50%.\n- Minimal Latency allows or excludes this speaker from Minimal Latency processing. When allowed, the output is scanned for the smallest calculated delay and, once the setting is engaged on an input, the delay for that input through this speaker is reduced.\n- Live Source Attenuation allows or excludes this speaker from the level reduction of nearby inputs that have this setting enabled. This may not be necessary for speakers away from the audience or for sub-bass.\n- Floor Reflections allows or excludes this speaker from the reflections applied to the signal, such as sub-bass and flown arrays...
  - IT: Ci sono alcuni parametri per aiutarvi ad adattarvi al suono acustico.\nLa maggior parte di questi parametri è impostata per interi array a meno che la modalità di propagazione sia disattivata per questa uscita nell'array. Può anche essere selezionata una modifica relativa dopo un'impostazione specifica.\n- Orientamento e Angoli On/Off definiscono quali ingressi ogni altoparlante amplificherà. Di default gli altoparlanti puntano al pubblico, lontano dal palco. Gli ingressi nel settore verde saranno amplificati, ma non quelli davanti all'altoparlante, nel settore rosso. C'è una dissolvenza tra i due settori. Per gli altoparlanti sub-bass, aprire completamente al massimo permetterà di avere tutti gli ingressi potenzialmente captati dai subwoofer.\n- L'Attenuazione HF simula la perdita di alte frequenze con la distanza.\n- La percentuale di Distance attenuation definisce quanta dell'attenuazione calcolata viene applicata. Per i Sub-bass può essere saggio abbassare al 50%.\n- La Minimal Latency attiva la scansione del ritardo calcolato più piccolo.\n- L'Attenuazione Live Source attiva la riduzione di livello degli ingressi vicini.\n- Le Floor Reflections attivano se le riflessioni vengono applicate al segnale per questa uscita come sub-bass e array sospesi...
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Parameters
  - IT: Parametri avanzati
  - [ ] OK    Fix: 

## `help.outputs`

- **`body`**
  - EN: The design of the WFS system has to do with the right choice of equipment and their position. Here is a guide to help you with the design and the tuning of your arrays.\nAn array is a line (straight or curved) of speakers. This is one of the most important concepts in WFS adapted to sound reinforcement and for creative sound design.\nA rule of thumb would be that each listener should hear three speakers of an array to have enough psycho-acoustic cues to feel the direction each sound is coming from. There will be a sweet spot to find between the distance between the speakers and the listeners, their spacing and coverage angle. This is especially true for short range arrays, a.k.a front fills. Speakers with a 120° coverage angle can be spaced by the same distance between the array and the first row of listeners. The number of speakers also depends on the sound pressure level. When placed as a flown array, trapezoidal/asymmetric horns with wide coverage angle (120°) below axis and narrow coverage (60°) on axis will give good coverage for seat rows a bit too far from the ground array and will have enough throw to reach 20m or 30m away while avoiding the walls of the venue where they would create reflections that give away the position of the speakers to the ears of the listeners. Most of the time for larger venues coaxial (elliptical or conical horns) have not enough reach and require one or more delay lines. They are more suited for smaller venues with few rows of seats.\nThe positioning of the speakers in the system can be done through the 'Wizard of OutZ' and the editable presets it has.
  - IT: Il design del sistema WFS riguarda la giusta scelta dell'attrezzatura e il suo posizionamento. Ecco una guida per aiutarvi con il design e l'accordatura dei vostri array.\nUn array è una linea (dritta o curva) di altoparlanti. Questo è uno dei concetti più importanti in WFS adattato alla sonorizzazione e al design sonoro creativo.\nCome regola generale, ogni ascoltatore dovrebbe sentire tre altoparlanti di un array per avere sufficienti indizi psicoacustici per percepire la direzione di ogni suono. Ci sarà un punto ottimale tra la distanza tra gli altoparlanti e gli ascoltatori, la loro spaziatura e l'angolo di copertura. Altoparlanti con angolo di copertura di 120° possono essere spaziati della stessa distanza tra l'array e la prima fila. Il numero dipende anche dal livello di pressione sonora. Come array sospeso, trombe trapezoidali/asimmetriche con ampio angolo di copertura (120°) sotto asse e stretto (60°) in asse daranno buona copertura e portata di 20-30m evitando riflessioni sulle pareti. Gli altoparlanti coassiali generalmente non hanno abbastanza portata per grandi ambienti e richiedono linee di ritardo.\nIl posizionamento può essere fatto tramite il 'Wizard of OutZ' e i suoi preset modificabili.
  - [ ] OK    Fix: 

- **`title`**
  - EN: WFS Array Design
  - IT: Design degli array WFS
  - [ ] OK    Fix: 

## `help.overview`

- **`body`**
  - EN: This WFS spatial sound processor aims to be a tool for natural sound reinforcement and also a creative tool opening new avenues for writing sound in space.\nSome parameters are straightforward: place sound (Map, Tracking, Speed Limiting, Gradient Maps...), work its shape (Attenuation Profile) and its acoustic presence (Directivity, Floor Reflections), give it a one-off motion (AutomOtion) or a repetitive movement (L.F.O). In some cases amplification should be limited around loud sources on stage (Live Source Tamer). All of these functionalities can be stored and recalled internally or with the help of QLab. On the other side the system allows real-time interaction to trigger and move samples, move large clusters of inputs manually or thanks to easily recallable LFO presets.
  - IT: Questo processore spaziale WFS vuole essere uno strumento per la sonorizzazione naturale e anche uno strumento creativo che apre nuove strade per scrivere il suono nello spazio.\nAlcuni parametri sono semplici: posizionare il suono (Mappa, Tracking, Limitazione velocità, Gradient Maps...), lavorare la sua forma (Profilo di attenuazione) e la sua presenza acustica (Direttività, Floor Reflections), dargli un movimento singolo (AutomOtion) o ripetitivo (L.F.O). In alcuni casi l'amplificazione dovrebbe essere limitata attorno a sorgenti potenti sul palco (Live Source Tamer). Tutte queste funzionalità possono essere memorizzate e richiamate internamente o con l'aiuto di QLab. D'altra parte il sistema permette l'interazione in tempo reale per attivare e spostare campioni, spostare grandi cluster di ingressi manualmente o grazie a preset LFO facilmente richiamabili.
  - [ ] OK    Fix: 

- **`dontShow`**
  - EN: Don't show this again
  - IT: Non mostrare più
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Overview
  - IT: Panoramica del sistema
  - [ ] OK    Fix: 

## `help.parallax`

- **`body`**
  - EN: Each speaker points more or less clearly at a listener. To calculate the delay for an input for each speaker, let's consider the distance from the input to this listener, we can also calculate the distance the sound from the speaker to this listener. To match the time of arrival of both we need to apply the difference in the aforementioned distances as a delay for this input and this speaker. This gives greater stability when inputs are moved on stage and especially when they move upstage, away from the edge of the stage. This also can enable the synthesis of floor reflections. This setting can be tuned for finer adjustments, rather than simply measured. Use your ears!
  - IT: Ogni altoparlante punta più o meno chiaramente verso un ascoltatore. Per calcolare il ritardo per un ingresso per ogni altoparlante, consideriamo la distanza dall'ingresso a questo ascoltatore, possiamo anche calcolare la distanza del suono dall'altoparlante a questo ascoltatore. Per far coincidere il tempo di arrivo di entrambi dobbiamo applicare la differenza delle distanze menzionate come ritardo. Questo dà maggiore stabilità quando gli ingressi vengono spostati sul palco e specialmente quando si allontanano dal bordo del palco. Questo può anche permettere la sintesi delle riflessioni del pavimento. Questa impostazione può essere regolata finemente, piuttosto che semplicemente misurata. Fidatevi delle vostre orecchie!
  - [ ] OK    Fix: 

- **`title`**
  - EN: Parallax Correction
  - IT: Correzione di parallasse
  - [ ] OK    Fix: 

## `help.reverb`

- **`body`**
  - EN: Reverb helps blur the actual reflections of the speakers in the acoustic space. Without some reverb the listener might perceive the sound missing some depth because the reflections of the speakers in the acoustic of the room gives away their positions and all sounds might feel as coming from the plane of the speakers.\nPlace the reverb node according to the number of channels and the geometry of the stage and listening area, and the positions of speakers. If necessary the return position can be offset from the feed position.\nOther parameters are very similar to Outputs' and Inputs'.
  - IT: Il riverbero aiuta a sfumare le riflessioni degli altoparlanti.\nPosizionare i nodi secondo la geometria del palco.\nAltri parametri sono simili a quelli di Uscite e Ingressi.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb
  - IT: Riverbero
  - [ ] OK    Fix: 

## `help.reverbAlgo`

- **`body`**
  - EN: There are three built-in reverb types inside this spatial sound processor:\n- SDN (Scattered Delay Network): The sound bounces between every reverb node which act as reflecting surfaces. This reverb algorithm favours an odd number of nodes that should not have too much symmetry. This helps reduce the artifacts of the reverb or any metallic sounding resonance.\n- FDN (Feedback Delay Network): Each reverb node functions as a separate reverb processor with a classical reverb algorithm. Place nodes around the stage and eventually around the audience. Inputs are sent to each node in a similar fashion as with outputs. The return signal from the reverb is then distributed like other inputs to all outputs.\n- IR (Impulse Response): This is a classical convolution reverb. You can load audio samples as impulse responses. Each reverb node can share the same IR or they can have different ones. Place nodes around the stage and eventually around the audience.\nThe node positions can be adjusted directly on the map. The Ctrl/Cmd key will move a reverb node pair in symmetry.
  - IT: Tre tipi di riverbero sono integrati in questo processore di suono spaziale:\n- SDN (Scattered Delay Network): Il suono rimbalza tra ogni nodo di riverbero che agisce come superficie riflettente. Questo algoritmo favorisce un numero dispari di nodi senza troppa simmetria, per ridurre artefatti o risonanze metalliche.\n- FDN (Feedback Delay Network): Ogni nodo funziona come un processore di riverbero separato con un algoritmo classico. Posizionare i nodi intorno al palco e eventualmente intorno al pubblico.\n- IR (Risposta all'Impulso): Riverbero a convoluzione classico. È possibile caricare campioni audio come risposte all'impulso. Ogni nodo può condividere la stessa IR o usarne diverse.\nLe posizioni dei nodi possono essere regolate direttamente sulla mappa. Il tasto Ctrl/Cmd sposta una coppia di nodi in simmetria.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Algorithms
  - IT: Algoritmi di Riverbero
  - [ ] OK    Fix: 

## `help.reverbFeed`

- **`body`**
  - EN: Pre-processing sending of the input channels to the reverb nodes.\n- Orientation and On/Off Angles define what inputs each reverb node will receive. Inputs in the green sector will be picked-up, but not the ones in front in the red sector. There is a fade between both sectors.\n- HF Damping simulates the loss of high frequency with distance.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied.\n- Minimal Latency toggles whether the output is scanned for the smallest calculated delay and also if the setting once engaged on an input will reduce the delay for that input through this reverb node.\n- Live Source Attenuation toggles the reduction of level of nearby input if they have this setting enabled.
  - IT: Alimentazione Riverbero\n\nInvio pre-elaborazione dei Input Channels ai nodi.\n- Orientamento e angoli On/Off definiscono quali ingressi riceve ogni nodo.\n- Smorzamento HF simula la perdita di alta frequenza.\n- Percentuale di attenuazione distanza definisce l'attenuazione applicata.\n- Minimal Latency determina se viene utilizzato il ritardo minimo.\n- Attenuazione Live Source riduce il livello degli ingressi vicini.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Feed
  - IT: Reverb Feed
  - [ ] OK    Fix: 

## `help.reverbPostProc`

- **`body`**
  - EN: Includes a 4-band EQ and an Expander that looks at the signal entering the reverb processor to reduce long reverb tails when the inputs are quiet.
  - IT: Include un EQ a 4 bande e un Espansore che monitora il segnale in ingresso al processore di riverbero per ridurre le code lunghe di riverbero quando gli ingressi sono silenziosi.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Post-Processing
  - IT: Post-Elaborazione Riverbero
  - [ ] OK    Fix: 

## `help.reverbPreProc`

- **`body`**
  - EN: Includes a 4-band EQ and a Compressor to remove transients which might excite the reverb processor a bit too much.
  - IT: Include un EQ a 4 bande e un Compressore per rimuovere i transienti che potrebbero eccitare troppo il processore di riverbero.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Pre-Processing
  - IT: Pre-Elaborazione Riverbero
  - [ ] OK    Fix: 

## `help.reverbReturn`

- **`body`**
  - EN: Post-processing sending to the speakers.\n- Distance Attenuation defines the level drop per meter to the speakers.\n- Common Attenuation will look for the lowest attenuation and keep only a percentage of this level drop and apply this across all other outputs.\n- Mutes and Mute Macros allow to prevent a reverb channel from feeding an output. For instance it may not be necessary to send reverb to sub-bass speakers.
  - IT: Ritorno Riverbero\n\nPost-elaborazione inviata agli altoparlanti.\n- Attenuazione Distanza definisce il calo di livello per metro.\n- Attenuazione Comune mantiene una percentuale dell'attenuazione più bassa.\n- Mute impediscono a un canale di riverbero di alimentare un'uscita.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Return
  - IT: Reverb Return
  - [ ] OK    Fix: 

## `help.sampler`

- **`body`**
  - EN: The sampler allows to trigger samples and interact with them in real time.\nThe sampler when enabled on a track will replace the live input at all times.\nSeveral samplers can be assigned to different inputs and triggered individually.\nTo use the sampler:\n- Select a Roli Lightpad or a pad on the connected Android Remote app.\n- Add samples to the different tiles in the grid to the left. Adjust their relative starting position and their level and eventually their in and out points. Several samples can be selected using the shift key while clicking.\n- Create sets of samples: selected samples will be added to new sets. Samples can be added or removed after the creation of a set by holding Ctrl/Cmd while clicking on the tiles. Each set can be renamed. Each set can either have a fixed sequence or a random order (round robin, each sample is played once before a new random order is drawn). Each set has an attenuation setting. Each set has a base position applied to the input when selecting the set. It can be moved on the map or using external control. The sample position offset is added to the set position each time a sample is triggered.\n- Press a Roli Lightpad or a pad on the Android app to trigger a sample. The pressure applied to the pad can be mapped to any of the following controls: level, height and high frequency filtering. The sensitivity can be adjusted for each. The movement of the finger on the pad will cause the sound to move. This acts by measuring the deflection from the initial contact point like a joystick. This can be disabled. All sets have their respective settings for the interaction.\nReleasing the pad will stop the triggered sample.\nSampler settings are stored in the input files.\nFor convenience sample tiles and sets can be copied, exported and imported.
  - IT: Il sampler permette di attivare campioni e interagire con essi in tempo reale.\nQuando abilitato su una traccia, il sampler sostituisce l'ingresso live in ogni momento.\nDiversi sampler possono essere assegnati a ingressi diversi e attivati individualmente.\nPer usare il sampler:\n- Selezionare un Roli Lightpad o un pad sull'app Android Remote collegata.\n- Aggiungere campioni alle diverse celle della griglia. Regolare la posizione di partenza relativa, il livello e i punti di ingresso e uscita. Più campioni possono essere selezionati tenendo premuto Maiusc mentre si clicca.\n- Creare set di campioni: i campioni selezionati verranno aggiunti ai nuovi set. Possono essere aggiunti o rimossi tenendo premuto Ctrl/Cmd mentre si clicca sulle celle. Ogni set può essere rinominato e avere una sequenza fissa o casuale. Ogni set ha un'impostazione di attenuazione e una posizione base.\n- Premere un Lightpad o pad per attivare un campione. La pressione può essere mappata a livello, altezza e filtraggio alte frequenze. Il movimento del dito sposta il suono come un joystick.\nRilasciare il pad ferma il campione.\nLe impostazioni del sampler sono salvate nei file di ingresso.\nCelle e set possono essere copiati, esportati e importati.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Sampler
  - IT: Sampler
  - [ ] OK    Fix: 

## `help.sessionData`

- **`body`**
  - EN: When starting a session select the working folder where the system will place the files and eventual audio files. For new projects create a new folder. When reloading a previous session navigate to the corresponding folder.\nEach section has a separate xml file (System configuration, Network, Outputs, Reverbs, Inputs) and backups. Additionally convolution reverb impulse responses and audio samples will be stored in sub-directories.\nEach section can be stored and recalled individually or as a whole.\nEach section can also export and import files from other projects.
  - IT: All'avvio di una sessione, selezionare la cartella di lavoro dove il sistema posizionerà i file e gli eventuali file audio. Per nuovi progetti, creare una nuova cartella. Per ricaricare una sessione precedente, navigare alla cartella corrispondente.\nOgni sezione ha un file xml separato (Configurazione sistema, Rete, Uscite, Riverbero, Ingressi) e backup. Le risposte all'impulso del riverbero a convoluzione e i campioni audio saranno memorizzati in sottodirectory.\nOgni sezione può essere memorizzata e richiamata individualmente o nel suo insieme.\nOgni sezione può anche esportare e importare file da altri progetti.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Session Data
  - IT: Dati di Sessione
  - [ ] OK    Fix: 

## `help.shortcuts`

- **`body`**
  - EN: *H* opens the help card closest to the pointer.\n*I*, *O* and *R* open the Input, Output and Reverb tabs respectively; for a few seconds afterwards you can type a channel number to select it (confirm with *Enter*).\n*N* opens the Network tab.\n*C* opens the Clusters tab.\n*M* opens the Map tab.\n*L* locks or unlocks the stereo image orientation of the pairs selected on the Map tab.\n*Spacebar* scrolls to the next channel and *Shift+Spacebar* to the previous one in the Input, Output, Reverb and Effects tabs. On the Clusters tab they cycle through the clusters.\n*Ctrl/Cmd* while adjusting a parameter of an output channel that is part of an array adjusts the parameter for the selected channel only, temporarily disabling the propagation to the rest of the array.\n*F1* to *F10* assign inputs to the corresponding cluster in the Input and Map tabs, assign outputs to the corresponding array in the Output tab, and select the corresponding cluster in the Clusters tab. *F11* sets the channel back to Single. On the Effects tab, *F1* to *F8* put the effect in the corresponding link group and *F11* unlinks it; these link groups are separate from the input clusters.\n*Shift* while adjusting a parameter of an input that is part of a cluster adjusts this parameter for the other inputs of the cluster in relative mode: the variation affects all inputs of the cluster, but relative offsets are kept. *Ctrl/Cmd+Shift* changes the parameter in absolute mode: the value becomes identical across all inputs of the cluster.\n*Ctrl/Cmd+Z* undoes the last change; *Ctrl/Cmd+Y* or *Ctrl/Cmd+Shift+Z* redoes it.
  - IT: *H* apre la scheda di aiuto più vicina al puntatore.\n*I*, *O* e *R* aprono rispettivamente le schede Inputs (ingressi), Outputs (uscite) e Reverb; per alcuni secondi è poi possibile digitare un numero di canale per selezionarlo (confermare con *Invio*).\n*N* apre la scheda Network (rete).\n*C* apre la scheda Clusters.\n*M* apre la scheda Map (mappa).\n*L* blocca o sblocca l'orientamento dell'immagine stereo delle coppie selezionate nella scheda Map.\nLa *barra spaziatrice* passa al canale successivo e *Maiusc+Spazio* al precedente nelle schede Inputs, Outputs, Reverb ed Effects. Nella scheda Clusters scorrono i cluster.\n*Ctrl/Cmd* mentre si regola un parametro di un'uscita che fa parte di un array regola il parametro solo per il canale selezionato, disattivando temporaneamente la propagazione al resto dell'array.\nDa *F1* a *F10* si assegnano gli ingressi al cluster corrispondente nelle schede Inputs e Map, si assegnano le uscite all'array corrispondente nella scheda Outputs e si seleziona il cluster corrispondente nella scheda Clusters. *F11* riporta il canale a Single. Nella scheda Effects, da *F1* a *F8* si assegna l'effetto al gruppo di collegamento corrispondente e *F11* lo scollega; questi gruppi di collegamento sono distinti dai cluster degli ingressi.\n*Maiusc* mentre si regola un parametro di un ingresso che fa parte di un cluster regola quel parametro per gli altri ingressi del cluster in modo relativo: la variazione interessa tutti gli ingressi del cluster, ma gli scostamenti relativi vengono mantenuti. *Ctrl/Cmd+Maiusc* modifica il parametro in modo assoluto: il valore diventa identico per tutti gli ingressi del cluster.\n*Ctrl/Cmd+Z* annulla l'ultima modifica; *Ctrl/Cmd+Y* o *Ctrl/Cmd+Maiusc+Z* la ripristina.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Keyboard Shortcuts
  - IT: Scorciatoie da tastiera
  - [ ] OK    Fix: 

## `help.snapshotScope`

- **`body`**
  - EN: Snapshots store input and effect parameters, but can have a scope to be recalled during a performance. They can have between all parameters for all inputs and effects and only one parameter for a single channel. They can be updated and renamed for convenience.\nThe Scope tells the system what data to store or recall. It's the opposite of 'safe' parameters.\nThere are several ways to do this in this application:\n- Record only the needed data in local files. The scope filter is applied when storing the data. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data and a filter in local files. The scope filter is applied when recalling the data. This allows to eventually recall all data not taking into account the scope filter. This may come in handy when a complete configuration should be recalled during rehearsal for example. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data in scope in QLab cues. This should not be used to recall all parameters for large configurations since QLab may stall when recalling so much data.\nThe scope can show and automatically pre-select the parameters that have been manually changed (local UI, hardware controllers, remote Android application). Changed parameters are marked with a yellow mark.\nOne snapshot carries the inputs and the effects channels. The Scope window has an Inputs tab and an Effects tab, one grid per family; on the Effects grid each module of the chain is one row, its bands and taps included. The Inputs tab and the Effects tab show the same snapshot row, so a snapshot stored or recalled from either covers both, and one MIDI note or OSC cue recalls both.
  - IT: Gli snapshot memorizzano i parametri di ingresso e degli effetti, ma possono avere un ambito per essere richiamati durante uno spettacolo.\nL'Ambito indica al sistema quali dati memorizzare o richiamare.\nSono disponibili diversi metodi:\n- Registrare solo i dati necessari in file locali. Il filtro viene applicato al salvataggio.\n- Registrare tutti i dati e un filtro in file locali. Il filtro viene applicato al richiamo.\n- Registrare tutti i dati nelle cue di QLab. Non raccomandato per configurazioni grandi.\nL'ambito può mostrare e preselezionare automaticamente i parametri modificati manualmente. Le modifiche sono contrassegnate in giallo.\nUno snapshot contiene gli ingressi e i canali effetto. La finestra dell'ambito ha una scheda per gli ingressi e una per gli effetti, una griglia per famiglia; nella griglia degli effetti ogni modulo della catena è una riga, bande e tap inclusi. Le schede Ingressi ed Effetti mostrano la stessa riga degli snapshot: uno snapshot salvato o richiamato da una delle due copre entrambe le famiglie, e una nota MIDI o una cue OSC le richiama entrambe.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Snapshots and Scope
  - IT: Snapshot e Ambito
  - [ ] OK    Fix: 

## `help.tracking`

- **`body`**
  - EN: Tracking allows to follow the position in 2D or 3D of actors and musicians. There are several tracking solutions based on UWB (UltraWide Band) tags, 3D camera, computer vision systems and Infra-Red LED's followed by IR sensitive cameras.\nThis application allows you to receive tracking data from several protocols: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nYou can select which protocol you're using and enter its settings. You may also adjust the mapping (offset, scaling and orientation).\nEach input has a toggle to enable tracking, an ID to select which tracking marker it should follow and a smoothing algorithm to reduce jittery movements.
  - IT: Il tracking permette di seguire la posizione in 2D o 3D di attori e musicisti. Esistono diverse soluzioni basate su tag UWB, telecamere 3D, sistemi di visione artificiale e LED infrarossi con telecamere sensibili all'IR.\nQuesta applicazione permette di ricevere dati di tracking da diversi protocolli: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nÈ possibile selezionare il protocollo utilizzato e configurare le impostazioni. Si può anche regolare il mapping (offset, scala e orientamento).\nOgni ingresso ha un toggle per attivare il tracking, un ID per selezionare il marcatore e un algoritmo di smoothing.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Tracking
  - IT: Tracking
  - [ ] OK    Fix: 

## `help.tuning`

- **`body`**
  - EN: System tuning for WFS is different from standard PA tuning. It can proceed as follows:\n- Start with the flown array muted. Set the desired levels for the near-field speakers when listening to them in the first row. Adjust the high frequency shelf attenuation so the near-field speakers are not too bright and draw too much attention.\n- Mute the near-field array and unmute the flown array, find a suitable level towards the back of the house.\n- Unmute both arrays, adjust the delay of the flown array to bring the sound down to the correct height in the lower rows. Adjust the levels, HF shelf/distance ratio and vertical and horizontal parallax for each array to have consistent level wherever your inputs are on stage. This is especially important if your inputs are actors, singers or acoustic music instruments on stage. You may also test adding some Haas effect to delay the whole system if you feel the WFS is too early or adding comb filtering with the acoustic sound.\nYou may follow a different workflow for tuning or go for different cues.
  - IT: L'accordatura del sistema WFS è diversa dall'accordatura PA standard. Può procedere come segue:\n- Iniziate con l'array sospeso silenziato. Impostate i livelli desiderati per gli altoparlanti di prossimità ascoltandoli dalla prima fila. Regolate l'attenuazione dello shelf di alta frequenza affinché gli altoparlanti di prossimità non siano troppo brillanti.\n- Silenziate l'array di prossimità e attivate l'array sospeso, trovate un livello adeguato verso il fondo della sala.\n- Attivate entrambi gli array, regolate il ritardo dell'array sospeso per portare il suono all'altezza corretta nelle file inferiori. Regolate livelli, shelf HF/rapporto di distanza e parallasse verticale e orizzontale per ogni array per un livello coerente ovunque siano i vostri ingressi sul palco.\nPotete seguire un flusso di lavoro diverso per l'accordatura o mirare a impostazioni diverse per diverse situazioni.
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Tuning
  - IT: Accordatura del sistema
  - [ ] OK    Fix: 

## `inputs.dialogs`

- **`exportConfig`**
  - EN: Export Input Configuration
  - IT: Esporta Configurazione Ingressi
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration
  - IT: Importa Configurazione Ingressi
  - [ ] OK    Fix: 

- **`selectChannel`**
  - EN: Select Channel
  - IT: Seleziona canale
  - [ ] OK    Fix: 

- **`selectColour`**
  - EN: Input Colour
  - IT: Colore ingresso
  - [ ] OK    Fix: 

- **`snapshotIdentity.fixNumbers`**
  - EN: Fix numbers first
  - IT: Prima correggi i numeri
  - [ ] OK    Fix: 

- **`snapshotIdentity.intro`**
  - EN: Snapshot '{name}' was stored when these channels were on other hardware inputs:
  - IT: Lo snapshot “{name}” è stato salvato quando questi canali erano su altri ingressi hardware:
  - [ ] OK    Fix: 

- **`snapshotIdentity.noFix`**
  - EN: No one-to-one hardware match was found, so no automatic renumbering is offered. If the rig was re-cabled on purpose, proceed; otherwise cancel and check the channel list.
  - IT: Nessuna corrispondenza hardware uno-a-uno trovata, quindi non viene proposta alcuna rinumerazione automatica. Se il cablaggio è stato cambiato di proposito, procedete; altrimenti annullate e controllate la lista dei canali.
  - [ ] OK    Fix: 

- **`snapshotIdentity.proceedNote`**
  - EN: Proceed applies the snapshot by channel number as it is. Cancel leaves everything unchanged.
  - IT: Procedi applica lo snapshot per numero di canale così com'è. Annulla non cambia nulla.
  - [ ] OK    Fix: 

- **`snapshotIdentity.title`**
  - EN: Snapshot stored under a different patching
  - IT: Snapshot salvato con un altro patch
  - [ ] OK    Fix: 

- **`snapshotNameLabel`**
  - EN: Name:
  - IT: Nome:
  - [ ] OK    Fix: 

- **`snapshotOverwriteWarning`**
  - EN: A snapshot with this name already exists — it will be overwritten.
  - IT: Esiste già uno snapshot con questo nome — verrà sovrascritto.
  - [ ] OK    Fix: 

- **`storeSnapshotMessage`**
  - EN: Enter a name for the new snapshot:
  - IT: Inserisci un nome per il nuovo snapshot:
  - [ ] OK    Fix: 

- **`storeSnapshotTitle`**
  - EN: Store New Snapshot
  - IT: Memorizza nuovo snapshot
  - [ ] OK    Fix: 

- **`trackingConflictCluster`**
  - EN: Input {current} has tracking enabled, but Input {existing} in Cluster {cluster} is already tracked.\n\nOnly one tracked input per cluster is allowed.
  - IT: L'ingresso {current} ha il tracking attivo, ma l'ingresso {existing} nel cluster {cluster} è già tracciato.\n\nÈ consentito solo un ingresso tracciato per cluster.
  - [ ] OK    Fix: 

- **`trackingConflictContinue`**
  - EN: Continue (disable tracking)
  - IT: Continua (disattiva tracking)
  - [ ] OK    Fix: 

- **`trackingConflictSwitch`**
  - EN: Input {existing} in Cluster {cluster} already has tracking enabled.\n\nOnly one tracked input per cluster is allowed.\n\nDo you want to disable tracking on Input {existing} and enable it on Input {to}?
  - IT: L'ingresso {existing} nel cluster {cluster} ha già il tracking attivo.\n\nÈ consentito solo un ingresso tracciato per cluster.\n\nVuoi disattivare il tracking sull'ingresso {existing} e attivarlo sull'ingresso {to}?
  - [ ] OK    Fix: 

- **`trackingConflictTitle`**
  - EN: Tracking Conflict
  - IT: Conflitto di tracking
  - [ ] OK    Fix: 

- **`trackingConflictYes`**
  - EN: Yes, switch tracking
  - IT: Sì, trasferisci tracking
  - [ ] OK    Fix: 

## `inputs.effectSends`

- **`gesture.allOff`**
  - EN: Input Effect Sends All Off
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.allOn`**
  - EN: Input Effect Sends All On
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: One strip per effect: the fader, or a value typed below it, sets this input's send level into the effect, the button switches the send without changing the level.
  - IT: Una striscia per effetto: il fader, o un valore digitato sotto di esso, imposta il livello di mandata di questo ingresso verso l'effetto, il pulsante attiva o esclude la mandata senza cambiare il livello.
  - [ ] OK    Fix: 

- **`none`**
  - EN: No effect channels. Set an Effects Channels count on System Config.
  - IT: Nessun canale effetto. Impostate un numero di Effects Channels in System Config.
  - [ ] OK    Fix: 

## `inputs.gradientMap`

- **`help.blackValue`**
  - EN: Parameter value mapped to black (0.00–1.00)
  - IT: Valore del parametro mappato al nero (0.00–1.00)
  - [ ] OK    Fix: 

- **`help.blur`**
  - EN: Edge blur in meters
  - IT: Sfocatura bordi in metri
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes, or the whole layer when nothing is selected (Ctrl/Cmd+C). Shapes can be pasted on the Map tab too, at the same position.
  - IT: Copia le forme selezionate, o l'intero livello se non è selezionato nulla (Ctrl/Cmd+C). Le forme si possono incollare anche nella scheda Map, nella stessa posizione.
  - [ ] OK    Fix: 

- **`help.curve`**
  - EN: Gamma curve (-1 to 1, 0 = linear)
  - IT: Curva gamma (-1 a 1, 0 = lineare)
  - [ ] OK    Fix: 

- **`help.ellipseTool`**
  - EN: Draw ellipse
  - IT: Disegna ellisse
  - [ ] OK    Fix: 

- **`help.fillTool`**
  - EN: Apply uniform fill to shape
  - IT: Applica riempimento uniforme alla forma
  - [ ] OK    Fix: 

- **`help.fillValue`**
  - EN: Fill brightness (0 = black, 1 = white)
  - IT: Luminosità riempimento (0 = nero, 1 = bianco)
  - [ ] OK    Fix: 

- **`help.layerEnable`**
  - EN: Enable/disable layer (affects output and OSC)
  - IT: Attiva/disattiva livello (influisce su uscita e OSC)
  - [ ] OK    Fix: 

- **`help.layerSelect`**
  - EN: Select this layer for editing
  - IT: Seleziona questo livello per la modifica
  - [ ] OK    Fix: 

- **`help.layerVisible`**
  - EN: Show/hide layer preview on canvas
  - IT: Mostra/nascondi anteprima livello sul canvas
  - [ ] OK    Fix: 

- **`help.linGradTool`**
  - EN: Apply linear gradient to shape
  - IT: Applica gradiente lineare alla forma
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes or a layer from the clipboard (Ctrl/Cmd+V). Shapes copied on the Map tab land in place; an open line is closed with a straight edge.
  - IT: Incolla forme o un livello dagli appunti (Ctrl/Cmd+V). Le forme copiate nella scheda Map restano al loro posto; una linea aperta viene chiusa con un segmento dritto.
  - [ ] OK    Fix: 

- **`help.polygonTool`**
  - EN: Draw polygon (double-click to close)
  - IT: Disegna poligono (doppio clic per chiudere)
  - [ ] OK    Fix: 

- **`help.radGradTool`**
  - EN: Apply radial gradient to shape
  - IT: Applica gradiente radiale alla forma
  - [ ] OK    Fix: 

- **`help.rectTool`**
  - EN: Draw rectangle
  - IT: Disegna rettangolo
  - [ ] OK    Fix: 

- **`help.selectTool`**
  - EN: Select and move shapes
  - IT: Seleziona e sposta forme
  - [ ] OK    Fix: 

- **`help.shapeBackward`**
  - EN: Move selected shape(s) one step back, under the next shape (Page Down)
  - IT: Porta la/e forma/e selezionata/e indietro di un passo, sotto la forma successiva (Pag Giù)
  - [ ] OK    Fix: 

- **`help.shapeDelete`**
  - EN: Delete selected shape(s)
  - IT: Elimina forma/e selezionata/e
  - [ ] OK    Fix: 

- **`help.shapeEnable`**
  - EN: Enable/disable shape
  - IT: Attiva/disattiva forma
  - [ ] OK    Fix: 

- **`help.shapeForward`**
  - EN: Move selected shape(s) one step forward, over the next shape (Page Up)
  - IT: Porta la/e forma/e selezionata/e avanti di un passo, sopra la forma successiva (Pag Su)
  - [ ] OK    Fix: 

- **`help.shapeLock`**
  - EN: Lock shape position
  - IT: Blocca posizione della forma
  - [ ] OK    Fix: 

- **`help.shapeToBack`**
  - EN: Send selected shape(s) to the back: the top shape covers those below (End; Page Down = one step)
  - IT: Porta sullo sfondo la/e forma/e selezionata/e: la forma sopra copre quelle sotto (Fine; Pag Giù = un passo)
  - [ ] OK    Fix: 

- **`help.shapeToFront`**
  - EN: Bring selected shape(s) to the front: the top shape covers those below (Home; Page Up = one step)
  - IT: Porta in primo piano la/e forma/e selezionata/e: la forma sopra copre quelle sotto (Home; Pag Su = un passo)
  - [ ] OK    Fix: 

- **`help.whiteValue`**
  - EN: Parameter value mapped to white (0.00–1.00)
  - IT: Valore del parametro mappato al bianco (0.00–1.00)
  - [ ] OK    Fix: 

- **`hints.darkMaxAtten`**
  - EN: Dark = max attenuation | Light = none
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHF`**
  - EN: Dark = max HF shelf | Light = none
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHeight`**
  - EN: Dark = max height | Light = ground
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.polygonClose`**
  - EN: Double-click to close polygon
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxAtten`**
  - EN: White = max attenuation | Black = none
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHF`**
  - EN: White = max HF shelf | Black = none
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHeight`**
  - EN: White = max height | Black = ground
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`messages.linesSkipped`**
  - EN: {count} two-point line(s) skipped: a line encloses no area
  - IT: {count} linea/e a due punti ignorata/e: una linea non racchiude alcuna area
  - [ ] OK    Fix: 

- **`warnings.heightRatioZero`**
  - EN: Height Ratio is 0% — increase it for height to take effect
  - IT: Height Ratio è 0% — aumentalo perché l'altezza abbia effetto
  - [ ] OK    Fix: 

## `inputs.help`

- **`admMapping`**
  - EN: Assign this input to an ADM-OSC mapping for position receive/transmit.
  - IT: Assegnare questo ingresso a una mappatura ADM-OSC per la ricezione/trasmissione della posizione.
  - [ ] OK    Fix: 

- **`arrayAttenDial`**
  - EN: Attenuation for Array {num} (-60 to 0 dB).
  - IT: Attenuazione per l'array {num} (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`attenuationLawButton`**
  - EN: Attenuation Law Model (Linear Decrease of Volume with Distance Between Object and Speaker or Squared).
  - IT: Modello di Attenuation Law (diminuzione lineare del volume con la distanza tra oggetto e altoparlante, o quadratica).
  - [ ] OK    Fix: 

- **`attenuationSlider`**
  - EN: Input Channel Attenuation.
  - IT: Attenuazione del canale di ingresso.
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Input Channel Number and Selection.
  - IT: Numero e selezione del canale di ingresso.
  - [ ] OK    Fix: 

- **`clearSnapshotSelection`**
  - EN: Clear the snapshot selection. With no snapshot selected, Edit Scope sets the scope of the next snapshot to be stored.
  - IT: Deseleziona lo snapshot. Senza snapshot selezionato, Edit Scope imposta il filtro del prossimo snapshot da salvare.
  - [ ] OK    Fix: 

- **`clusterSelector`**
  - EN: Object is Part of a Cluster.
  - IT: L'oggetto fa parte di un cluster.
  - [ ] OK    Fix: 

- **`colourSwatch`**
  - EN: Input Colour: the colour identifying this input on the map, the channel tiles and the patch matrix. Auto derives it from the channel number.
  - IT: Colore ingresso: il colore che identifica questo ingresso sulla mappa, nei riquadri dei canali e nella matrice di patch. Auto lo ricava dal numero del canale.
  - [ ] OK    Fix: 

- **`commonAttenDial`**
  - EN: Percentage of the Common Part of the Attenuation for selected Object Relative to All Outputs.
  - IT: Percentuale della parte comune dell'attenuazione per l'oggetto selezionato rispetto a tutte le uscite.
  - [ ] OK    Fix: 

- **`constraintDistanceButton`**
  - EN: Limit Position to Distance Range from Origin (for Cylindrical/Spherical modes).
  - IT: Limitare la posizione a un intervallo di distanza dall'origine (per modalità cilindrica/sferica).
  - [ ] OK    Fix: 

- **`constraintXButton`**
  - EN: Limit Position to the Bounds of the Stage in Width.
  - IT: Limitare la posizione ai limiti del palco in larghezza.
  - [ ] OK    Fix: 

- **`constraintYButton`**
  - EN: Limit Position to the Bounds of the Stage in Depth.
  - IT: Limitare la posizione ai limiti del palco in profondità.
  - [ ] OK    Fix: 

- **`constraintZButton`**
  - EN: Limit Position to the Bounds of the Stage in Height.
  - IT: Limitare la posizione ai limiti del palco in altezza.
  - [ ] OK    Fix: 

- **`coordModeSelector`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - IT: Modalità di visualizzazione delle coordinate: Cartesiana (X/Y/Z), Cilindrica (raggio/azimut/altezza) o Sferica (raggio/azimut/elevazione).
  - [ ] OK    Fix: 

- **`delayLatencySlider`**
  - EN: Input Channel Delay (positive values) or Latency Compensation (negative values).
  - IT: Ritardo del canale di ingresso (valori positivi) o compensazione di latenza (valori negativi).
  - [ ] OK    Fix: 

- **`deleteSnapshot`**
  - EN: Delete the selected snapshot, with confirmation.
  - IT: Elimina lo snapshot selezionato con conferma.
  - [ ] OK    Fix: 

- **`directivitySlider`**
  - EN: How Wide is the Brightness of The Object.
  - IT: Larghezza del cono di brillantezza dell'oggetto.
  - [ ] OK    Fix: 

- **`distanceAttenDial`**
  - EN: Attenuation per Meter Between Object and Speaker.
  - IT: Attenuazione per metro tra oggetto e altoparlante.
  - [ ] OK    Fix: 

- **`distanceMaxEditor`**
  - EN: Maximum Distance from Origin in Meters.
  - IT: Distanza massima dall'origine in metri.
  - [ ] OK    Fix: 

- **`distanceMinEditor`**
  - EN: Minimum Distance from Origin in Meters.
  - IT: Distanza minima dall'origine in metri.
  - [ ] OK    Fix: 

- **`distanceRangeSlider`**
  - EN: Set Minimum and Maximum Distance from Origin.
  - IT: Impostare la distanza minima e massima dall'origine.
  - [ ] OK    Fix: 

- **`distanceRatioDial`**
  - EN: Attenuation Ratio for Squared Model.
  - IT: Rapporto di attenuazione per il modello quadratico.
  - [ ] OK    Fix: 

- **`editScope`**
  - EN: Open the Snapshot Scope window for the selected snapshot.
  - IT: Apri la finestra del filtro dello snapshot selezionato.
  - [ ] OK    Fix: 

- **`effectSendLevel`**
  - EN: Level of this input's send into the effect (-92 to 0 dB). Drag the fader, or click the value to type it; the wheel nudges it.
  - IT: Livello della mandata di questo ingresso verso l'effetto (-92 a 0 dB). Trascinate il fader, o cliccate sul valore per digitarlo; la rotella lo regola finemente.
  - [ ] OK    Fix: 

- **`effectSendToggle`**
  - EN: Switch this input's send into the effect on or off. The level is kept.
  - IT: Attiva o esclude la mandata di questo ingresso verso l'effetto. Il livello è conservato.
  - [ ] OK    Fix: 

- **`effectSendsAllOff`**
  - EN: Switch this input's send into every effect off.
  - IT: Esclude la mandata di questo ingresso verso tutti gli effetti.
  - [ ] OK    Fix: 

- **`effectSendsAllOn`**
  - EN: Switch this input's send into every effect on.
  - IT: Attiva la mandata di questo ingresso verso tutti gli effetti.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Input Configuration to file (with file explorer window).
  - IT: Esporta la configurazione di ingresso su file (con esplora file).
  - [ ] OK    Fix: 

- **`flipXButton`**
  - EN: X will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - IT: X sarà simmetrica rispetto all'origine. Lo spostamento da tastiera sarà invertito.
  - [ ] OK    Fix: 

- **`flipYButton`**
  - EN: Y will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - IT: Y sarà simmetrica rispetto all'origine. Lo spostamento da tastiera sarà invertito.
  - [ ] OK    Fix: 

- **`flipZButton`**
  - EN: Z will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - IT: Z sarà simmetrica rispetto all'origine. Lo spostamento da tastiera sarà invertito.
  - [ ] OK    Fix: 

- **`frActiveButton`**
  - EN: Enable Simulated Floor Reflections for the Object.
  - IT: Attivare le Floor Reflections simulate per l'oggetto.
  - [ ] OK    Fix: 

- **`frAttenuationSlider`**
  - EN: Attenuation of the Simulated Floor Reflections for the Object.
  - IT: Attenuazione delle Floor Reflections simulate per l'oggetto.
  - [ ] OK    Fix: 

- **`frDiffusionDial`**
  - EN: Diffusion Effect of the Simulated Floor Reflections for the Object.
  - IT: Effetto di diffusione delle Floor Reflections simulate per l'oggetto.
  - [ ] OK    Fix: 

- **`frHighShelfActiveButton`**
  - EN: Enable High Shelf Filter for Floor Reflections.
  - IT: Attivare il filtro High Shelf per le Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfFreqSlider`**
  - EN: High Shelf Frequency for Floor Reflections.
  - IT: Frequenza dello High Shelf per le Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfGainSlider`**
  - EN: High Shelf Gain for Floor Reflections.
  - IT: Guadagno dello High Shelf per le Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfSlopeSlider`**
  - EN: High Shelf Slope for Floor Reflections.
  - IT: Pendenza dello High Shelf per le Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutActiveButton`**
  - EN: Enable Low Cut Filter for Floor Reflections.
  - IT: Attivare il filtro Low Cut per le Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutFreqSlider`**
  - EN: Low Cut Frequency for Floor Reflections.
  - IT: Frequenza del Low Cut per le Floor Reflections.
  - [ ] OK    Fix: 

- **`heightFactorDial`**
  - EN: Take Elevation of Object into Account Fully, Partially or Not.
  - IT: Considerare l'elevazione dell'oggetto totalmente, parzialmente o per nulla.
  - [ ] OK    Fix: 

- **`hfShelfSlider`**
  - EN: How Much Brightness is lost in the Back of the Object, Out of its Brightness Cone.
  - IT: Quanta brillantezza si perde sul retro dell'oggetto, fuori dal suo cono di brillantezza.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration from file (with file explorer window).
  - IT: Importa la configurazione di ingresso da file (con esplora file).
  - [ ] OK    Fix: 

- **`inputDirectivityDial`**
  - EN: Where is the Object pointing to in the Horizontal Plane.
  - IT: Direzione dell'oggetto sul piano orizzontale.
  - [ ] OK    Fix: 

- **`jitterSlider`**
  - EN: Sphere of Rapid Movements of the Object.
  - IT: Sfera dei movimenti rapidi dell'oggetto.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Object (LFO).
  - IT: Attivare o disattivare il movimento periodico dell'oggetto (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Base Position of the Object.
  - IT: Larghezza del movimento rispetto alla posizione di base dell'oggetto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Base Position of the Object.
  - IT: Profondità del movimento rispetto alla posizione di base dell'oggetto.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Base Position of the Object.
  - IT: Altezza del movimento rispetto alla posizione di base dell'oggetto.
  - [ ] OK    Fix: 

- **`lfoGyrophoneSelector`**
  - EN: Rotation of the Brightness Cone of the Object.
  - IT: Rotazione del cono di brillantezza dell'oggetto.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Movement of the Object.
  - IT: Periodo di base del movimento dell'oggetto.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Phase Offset of the Movement of the Object.
  - IT: Sfasamento del movimento dell'oggetto.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Movement of the Object in Width.
  - IT: Sfasamento del movimento dell'oggetto in larghezza.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Movement of the Object in Depth.
  - IT: Sfasamento del movimento dell'oggetto in profondità.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Movement of the Object in Height.
  - IT: Sfasamento del movimento dell'oggetto in altezza.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in larghezza.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in profondità.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - IT: Movimento più rapido o più lento rispetto al periodo di base, in altezza.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Object in Width.
  - IT: Comportamento del movimento dell'oggetto in larghezza.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Object in Depth.
  - IT: Comportamento del movimento dell'oggetto in profondità.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Object in Height.
  - IT: Comportamento del movimento dell'oggetto in altezza.
  - [ ] OK    Fix: 

- **`lsActiveButton`**
  - EN: If You Need to Reduce the Level in Speakers Close to the Object. (eg. Loud Source Present on Stage)
  - IT: Se è necessario ridurre il livello degli altoparlanti vicini all'oggetto (es.: sorgente forte presente sul palco).
  - [ ] OK    Fix: 

- **`lsAttenuationSlider`**
  - EN: Constant Attenuation of Speakers Around the Object.
  - IT: Attenuazione costante degli altoparlanti attorno all'oggetto.
  - [ ] OK    Fix: 

- **`lsPeakEnableButton`**
  - EN: Enable or Disable the Fast (Peak) Compressor for the Live Source Tamer.
  - IT: Attivare o disattivare il compressore rapido (picco) per il Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsPeakRatioDial`**
  - EN: Ratio to Apply the Fast Compression for Speakers Around the Object.
  - IT: Ratio applicato alla compressione rapida per gli altoparlanti attorno all'oggetto.
  - [ ] OK    Fix: 

- **`lsPeakThresholdSlider`**
  - EN: Fast Compression Threshold for Speakers Around the Object to Control Transients.
  - IT: Soglia di compressione rapida per gli altoparlanti attorno all'oggetto, per controllare i transitori.
  - [ ] OK    Fix: 

- **`lsRadiusSlider`**
  - EN: How Far does the Attenuation Affect The Speakers.
  - IT: Fino a dove l'attenuazione influisce sugli altoparlanti.
  - [ ] OK    Fix: 

- **`lsShapeSelector`**
  - EN: Profile of the Attenuation Around the Object.
  - IT: Profilo dell'attenuazione attorno all'oggetto.
  - [ ] OK    Fix: 

- **`lsSlowEnableButton`**
  - EN: Enable or Disable the Slow Compressor for the Live Source Tamer.
  - IT: Attivare o disattivare il compressore lento per il Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsSlowRatioDial`**
  - EN: Ratio to Apply the Slow Compression for Speakers Around the Object.
  - IT: Ratio applicato alla compressione lenta per gli altoparlanti attorno all'oggetto.
  - [ ] OK    Fix: 

- **`lsSlowThresholdSlider`**
  - EN: Slow Compression Threshold for Speakers Around the Object to Control Sustained Level.
  - IT: Soglia di compressione lenta per gli altoparlanti attorno all'oggetto, per controllare il livello sostenuto.
  - [ ] OK    Fix: 

- **`mapLockButton`**
  - EN: Prevent Interaction on the Map Tab
  - IT: Impedire l'interazione sulla scheda Mappa.
  - [ ] OK    Fix: 

- **`mapVisibilityButton`**
  - EN: Make Visible or Hide The Selected Input on the Map
  - IT: Mostrare o nascondere l'ingresso selezionato sulla mappa.
  - [ ] OK    Fix: 

- **`maxSpeedActiveButton`**
  - EN: Enable or Disable Speed Limiting for Object.
  - IT: Attivare o disattivare la limitazione della velocità per l'oggetto.
  - [ ] OK    Fix: 

- **`maxSpeedDial`**
  - EN: Maximum Speed Limit for Object.
  - IT: Limite di velocità massima per l'oggetto.
  - [ ] OK    Fix: 

- **`minimalLatencyButton`**
  - EN: Select between Acoustic Precedence and Minimal Latency for Amplification Precedence.
  - IT: Scegliere tra Acoustic Precedence e Minimal Latency per la precedenza di amplificazione.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Mute Output {num} for this Object.
  - IT: Silenziare l'uscita {num} per questo oggetto.
  - [ ] OK    Fix: 

- **`muteMacrosSelector`**
  - EN: Mute Macros for Fast Muting and Unmuting of Arrays.
  - IT: Mute Macros per silenziare e riattivare rapidamente gli array.
  - [ ] OK    Fix: 

- **`muteReverbSendsButton`**
  - EN: Mute sends from this input to all reverb channels.
  - IT: Silenziare gli invii da questo ingresso a tutti i canali di riverbero.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Input Channel Name (editable).
  - IT: Nome visualizzato del canale di ingresso (modificabile).
  - [ ] OK    Fix: 

- **`nudgeHint1`**
  - EN:  Nudge with Left and Right Arrow Keys.
  - IT:  Regolare con i tasti Sinistra e Destra.
  - [ ] OK    Fix: 

- **`nudgeHint2`**
  - EN:  Nudge with Up and Down Arrow Keys.
  - IT:  Regolare con i tasti Su e Giù.
  - [ ] OK    Fix: 

- **`nudgeHint3`**
  - EN:  Nudge with Page Up and Page Down Keys.
  - IT:  Regolare con Pagina Su e Pagina Giù.
  - [ ] OK    Fix: 

- **`offset1`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - IT: Offset {name} dell'oggetto ({unit}). Regolato quando il tracciamento è attivato.
  - [ ] OK    Fix: 

- **`offset2`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - IT: Offset {name} dell'oggetto ({unit}). Regolato quando il tracciamento è attivato.
  - [ ] OK    Fix: 

- **`offset3`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - IT: Offset {name} dell'oggetto ({unit}). Regolato quando il tracciamento è attivato.
  - [ ] OK    Fix: 

- **`otomoAbsRelButton`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - IT: Scegliere coordinate di spostamento relative o assolute.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - IT: Modalità coordinate per le destinazioni AutomOtion: Cartesiano (X/Y/Z), Cilindrico (r/θ/Z) o Sferico (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurveDial`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - IT: Curvare il percorso a sinistra (negativo) o a destra (positivo) della direzione di movimento.
  - [ ] OK    Fix: 

- **`otomoDest1`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - IT: Destinazione relativa o assoluta {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest2`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - IT: Destinazione relativa o assoluta {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest3`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - IT: Destinazione relativa o assoluta {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDurationDial`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - IT: Durata del movimento in secondi (0,1 s a 1 ora).
  - [ ] OK    Fix: 

- **`otomoPauseButton`**
  - EN: Pause and Resume the Movement.
  - IT: Mettere in pausa e riprendere il movimento.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAllButton`**
  - EN: Pause or Resume All Active Movements Globally.
  - IT: Mettere in pausa o riprendere globalmente tutti i movimenti attivi.
  - [ ] OK    Fix: 

- **`otomoResetDial`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - IT: Impostare il livello di reset per il trigger automatico.
  - [ ] OK    Fix: 

- **`otomoSpeedProfileDial`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - IT: Velocità costante o accelerazione e decelerazione graduali all'inizio e alla fine del movimento.
  - [ ] OK    Fix: 

- **`otomoStartButton`**
  - EN: Start the Movement Manually.
  - IT: Avviare il movimento manualmente.
  - [ ] OK    Fix: 

- **`otomoStayReturnButton`**
  - EN: At the End of the Movement, should the Source Stay or Return to the Original Position.
  - IT: Alla fine del movimento, la sorgente rimane o ritorna alla posizione originale.
  - [ ] OK    Fix: 

- **`otomoStopAllButton`**
  - EN: Stop All Active Movements Globally.
  - IT: Fermare globalmente tutti i movimenti attivi.
  - [ ] OK    Fix: 

- **`otomoStopButton`**
  - EN: Stop the Movement.
  - IT: Fermare il movimento.
  - [ ] OK    Fix: 

- **`otomoThresholdDial`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - IT: Impostare la soglia per il trigger automatico del movimento.
  - [ ] OK    Fix: 

- **`otomoTriggerButton`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - IT: Avvio manuale dello spostamento o trigger automatico sul livello audio.
  - [ ] OK    Fix: 

- **`pathModeButton`**
  - EN: Enable Path Mode to Follow Drawn Movement Paths Instead of Direct Lines.
  - IT: Attivare la modalità Percorso per seguire i tracciati di movimento disegnati anziché linee dirette.
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Object {name} ({unit}).
  - IT: {name} dell'oggetto ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Object {name} ({unit}).
  - IT: {name} dell'oggetto ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Object {name} ({unit}).
  - IT: {name} dell'oggetto ({unit}).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Drag to adjust X/Y position in real-time. Returns to center on release.
  - IT: Trascinare per regolare la posizione X/Y in tempo reale. Torna al centro al rilascio.
  - [ ] OK    Fix: 

- **`positionZSlider`**
  - EN: Drag to adjust Z (height) position in real-time. Returns to center on release.
  - IT: Trascinare per regolare la posizione Z (altezza) in tempo reale. Torna al centro al rilascio.
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Input Configuration from backup file.
  - IT: Ricarica la configurazione di ingresso dal file di backup.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Input Configuration from file.
  - IT: Ricarica la configurazione di ingresso da file.
  - [ ] OK    Fix: 

- **`reloadSnapshot`**
  - EN: Reload the selected snapshot (inputs and effects), taking the scope into account.
  - IT: Ricarica lo snapshot selezionato (ingressi ed effetti) tenendo conto del filtro.
  - [ ] OK    Fix: 

- **`reloadWithoutScope`**
  - EN: Reload the selected snapshot (inputs and effects) without the scope.
  - IT: Ricarica lo snapshot selezionato (ingressi ed effetti) senza il filtro.
  - [ ] OK    Fix: 

- **`sidelinesActiveButton`**
  - EN: Enable Automatic Muting when Source Approaches Stage Edges. Does Not Apply to Downstage (Front) Edge.
  - IT: Attivare il mute automatico quando la sorgente si avvicina ai bordi del palco. Non si applica al bordo anteriore (lato pubblico).
  - [ ] OK    Fix: 

- **`sidelinesFringeDial`**
  - EN: Fringe Zone Size in Meters. Outer Half is Full Mute, Inner Half Fades Linearly.
  - IT: Dimensione della zona di transizione in metri. La metà esterna silenzia completamente, la metà interna attenua linearmente.
  - [ ] OK    Fix: 

- **`snapshotSelector`**
  - EN: Select a snapshot without loading it.
  - IT: Seleziona uno snapshot senza caricarlo.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Listen to Binaural Rendering of this channel.
  - IT: Ascoltare il rendering binaurale di questo canale.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - IT: Singolo: un ingresso alla volta. Multi: più ingressi simultaneamente.
  - [ ] OK    Fix: 

- **`stereoAxisDial`**
  - EN: Rotates the stereo axis, positive counter-clockwise seen from above. 0 = automatic: the pair spreads perpendicular to the line from the origin to the source. Use it to aim a pair sitting at the centre of a circular rig. ±180° swaps left and right. A Space Mouse twist with Shift held, or a Shift + second-finger rotation on the map, changes it too. With Axis Lock on, this becomes an absolute bearing measured from house left/right. The mouse wheel on the map turns it too when the pair is selected.
  - IT: Ruota l'asse stereo, positivo in senso antiorario visto dall'alto. 0 = automatico: la coppia si apre perpendicolarmente alla linea dall'origine alla sorgente. Serve a orientare una coppia posta al centro di un impianto circolare. ±180° scambia sinistra e destra. Lo cambia anche uno Space Mouse con Shift premuto (torsione) o un secondo dito con Shift sulla mappa (rotazione). Con l'Asse fisso attivo diventa un orientamento assoluto misurato da sinistra/destra della sala. Anche la rotella sulla mappa lo ruota quando la coppia è selezionata.
  - [ ] OK    Fix: 

- **`stereoAxisLockButton`**
  - EN: Locks the stereo image orientation: the pair spreads house left/right turned by the Axis value alone, instead of following the line from the origin to the source. Use it when the image has to hold still while the source walks. L on the map toggles it for the selected pairs.
  - IT: Blocca l'orientamento dell'immagine stereo: la coppia si apre a sinistra/destra della sala ruotata solo dal valore Asse, invece di seguire la linea dall'origine alla sorgente. Utile quando l'immagine deve restare ferma mentre la sorgente si muove. L sulla mappa lo commuta per le coppie selezionate.
  - [ ] OK    Fix: 

- **`stereoWidthDial`**
  - EN: Stereo image width in metres: the physical distance between the pair's left and right legs. The channel position stays the centre of the pair. Behaves the same on straight, curved, circular and side arrays. 0 m collapses the pair to a point source. A Space Mouse push/pull with Shift held, or a Shift + second-finger pinch on the map, changes it too.
  - IT: Larghezza dell'immagine stereo in metri: la distanza fisica tra il braccio sinistro e quello destro della coppia. La posizione del canale resta il centro della coppia. Si comporta allo stesso modo su array dritti, curvi, circolari e laterali. 0 m riduce la coppia a una sorgente puntiforme. La cambia anche uno Space Mouse con Shift premuto (spingere/tirare) o un secondo dito con Shift sulla mappa (pizzico).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Input Configuration to file (with backup).
  - IT: Salva la configurazione di ingresso su file (con backup).
  - [ ] OK    Fix: 

- **`storeSnapshot`**
  - EN: Store a new snapshot of all the inputs and effects.
  - IT: Salva un nuovo snapshot di tutti gli ingressi e gli effetti.
  - [ ] OK    Fix: 

- **`tiltSlider`**
  - EN: Where is the Object pointing to in the Vertical Plane.
  - IT: Direzione dell'oggetto sul piano verticale.
  - [ ] OK    Fix: 

- **`trackingActiveButton`**
  - EN: Enable or Disable Tracking for Object.
  - IT: Attivare o disattivare il tracking per l'oggetto.
  - [ ] OK    Fix: 

- **`trackingIdSelector`**
  - EN: Tracker ID for Object.
  - IT: ID del tracker per l'oggetto.
  - [ ] OK    Fix: 

- **`trackingSmoothDial`**
  - EN: Smoothing of Tracking Data for Object.
  - IT: Smussamento dei dati di tracking per l'oggetto.
  - [ ] OK    Fix: 

- **`updateSnapshot`**
  - EN: Update the selected snapshot, inputs and effects (with backup).
  - IT: Aggiorna lo snapshot selezionato, ingressi ed effetti (con backup).
  - [ ] OK    Fix: 

## `inputs.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - IT: Ingresso {channel} assegnato al Cluster {cluster}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Input configuration loaded from backup.
  - IT: Configurazione ingressi caricata dal backup.
  - [ ] OK    Fix: 

- **`clusterEditAbsolute`**
  - EN: Ctrl+Shift edit: copying value to {count} other input(s) of Cluster {cluster}
  - IT: Modifica con Ctrl+Shift: valore copiato su {count} altri ingressi del Cluster {cluster}
  - [ ] OK    Fix: 

- **`clusterEditRelative`**
  - EN: Shift edit: applying relative change to {count} other input(s) of Cluster {cluster}
  - IT: Modifica con Shift: variazione relativa applicata a {count} altri ingressi del Cluster {cluster}
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Input configuration exported.
  - IT: Configurazione ingressi esportata.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Input configuration imported.
  - IT: Configurazione ingressi importata.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Input configuration loaded.
  - IT: Configurazione ingressi caricata.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Input configuration saved.
  - IT: Configurazione ingressi salvata.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - IT: Errore: {error}
  - [ ] OK    Fix: 

- **`midiBindingConflict`**
  - EN: MIDI ch {ch} note {note} is claimed by both '{first}' and '{other}' — '{first}' wins.
  - IT: Canale MIDI {ch}, nota {note}: usata sia da '{first}' sia da '{other}' — prevale '{first}'.
  - [ ] OK    Fix: 

- **`midiBindingNotSaved`**
  - EN: The MIDI note was not saved: OK only keeps the scope for the next new snapshot. Long-press Update Snapshot Scope to save the note.
  - IT: La nota MIDI non è stata salvata: OK mantiene l'ambito solo per il prossimo nuovo snapshot. Tenere premuto Update Snapshot Scope per salvare la nota.
  - [ ] OK    Fix: 

- **`midiPortConnected`**
  - EN: MIDI snapshot recall: '{name}' connected.
  - IT: Richiamo snapshot via MIDI: '{name}' connesso.
  - [ ] OK    Fix: 

- **`midiPortDisconnected`**
  - EN: MIDI snapshot recall: '{name}' is not connected. It reconnects when it comes back.
  - IT: Richiamo snapshot via MIDI: '{name}' non è connesso. Si riconnette quando torna disponibile.
  - [ ] OK    Fix: 

- **`midiPortRefused`**
  - EN: MIDI snapshot recall: '{name}' could not be opened. Another application may be using it. Retrying every 2 s.
  - IT: Richiamo snapshot via MIDI: impossibile aprire '{name}'. Potrebbe essere in uso da parte di un'altra applicazione. Nuovo tentativo ogni 2 s.
  - [ ] OK    Fix: 

- **`noSnapshotSelected`**
  - EN: No snapshot selected.
  - IT: Nessun snapshot selezionato.
  - [ ] OK    Fix: 

- **`scopeConfigured`**
  - EN: Scope configured for next snapshot.
  - IT: Ambito configurato per il prossimo snapshot.
  - [ ] OK    Fix: 

- **`scopeSaved`**
  - EN: Snapshot scope saved.
  - IT: Ambito snapshot salvato.
  - [ ] OK    Fix: 

- **`scopeWindowClosed`**
  - EN: The channels or the project folder have changed: the snapshot scope window was closed and nothing of it was kept.
  - IT: I canali o la cartella del progetto sono cambiati: la finestra dell'ambito dello snapshot è stata chiusa e nulla ne è stato conservato.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - IT: Seleziona prima una cartella progetto in System Config.
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} set to Single
  - IT: Ingresso {channel} impostato su Singolo
  - [ ] OK    Fix: 

- **`snapshotActionCancelled`**
  - EN: The snapshot button you were holding was cancelled, because the selection changed.
  - IT: La pressione prolungata sul pulsante snapshot è stata annullata, perché la selezione è cambiata.
  - [ ] OK    Fix: 

- **`snapshotDeleted`**
  - EN: Snapshot '{name}' deleted.
  - IT: Snapshot '{name}' eliminato.
  - [ ] OK    Fix: 

- **`snapshotEffectsSkipped`**
  - EN: Snapshot '{name}': {n} effect entries skipped, no effect channel {ids}
  - IT: Snapshot “{name}”: {n} voci di effetto saltate, nessun canale effetto {ids}
  - [ ] OK    Fix: 

- **`snapshotEntriesSkipped`**
  - EN: Snapshot '{name}' loaded; {n} entries skipped, no channel {numbers}
  - IT: Snapshot “{name}” caricato; {n} voci saltate, nessun canale {numbers}
  - [ ] OK    Fix: 

- **`snapshotLoaded`**
  - EN: Snapshot '{name}' loaded.
  - IT: Snapshot '{name}' caricato.
  - [ ] OK    Fix: 

- **`snapshotLoadedByMidi`**
  - EN: Snapshot '{name}' recalled by MIDI.
  - IT: Snapshot '{name}' richiamato via MIDI.
  - [ ] OK    Fix: 

- **`snapshotLoadedWithoutScope`**
  - EN: Snapshot '{name}' loaded (without scope).
  - IT: Snapshot '{name}' caricato (senza ambito).
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot '{name}' not found.
  - IT: Snapshot '{name}' non trovato.
  - [ ] OK    Fix: 

- **`snapshotPatchMismatchApplied`**
  - EN: Snapshot '{name}' applied, but it was stored under a different patching ({n} channel(s) differ) — check the channel list
  - IT: Snapshot “{name}” applicato, ma era stato salvato con un altro patch ({n} canali differiscono) — controllate la lista dei canali
  - [ ] OK    Fix: 

- **`snapshotRecallFailed`**
  - EN: Snapshot '{name}' could not be recalled: {error}
  - IT: Impossibile richiamare lo snapshot '{name}': {error}
  - [ ] OK    Fix: 

- **`snapshotScopeUpdated`**
  - EN: Snapshot '{name}' scope updated.
  - IT: Ambito dello snapshot '{name}' aggiornato.
  - [ ] OK    Fix: 

- **`snapshotStored`**
  - EN: Snapshot '{name}' stored.
  - IT: Snapshot '{name}' memorizzato.
  - [ ] OK    Fix: 

- **`snapshotUpdated`**
  - EN: Snapshot '{name}' updated.
  - IT: Snapshot '{name}' aggiornato.
  - [ ] OK    Fix: 

- **`trackingDisabled`**
  - EN: Tracking disabled for Input {channel}
  - IT: Tracking disabilitato per Ingresso {channel}
  - [ ] OK    Fix: 

- **`trackingSwitched`**
  - EN: Tracking switched from Input {from} to Input {to}
  - IT: Tracking trasferito da Ingresso {from} a Ingresso {to}
  - [ ] OK    Fix: 

## `inputs.warnings`

- **`floorReflections.base`**
  - EN: Floor reflections are enabled for this input but cannot be produced:
  - IT: Le riflessioni a pavimento sono attivate per questo ingresso ma non possono essere prodotte:
  - [ ] OK    Fix: 

- **`floorReflections.noSpeakers`**
  - EN: no speaker has floor reflections enabled with strictly positive horizontal and vertical parallax (listener head away from and above the speaker).
  - IT: nessun altoparlante ha le riflessioni a pavimento attivate con parallasse orizzontale e verticale strettamente positive (testa dell'ascoltatore lontana e sopra l'altoparlante).
  - [ ] OK    Fix: 

- **`floorReflections.onFloor`**
  - EN: the source is on the floor — raise it above the floor (Z > 0) for reflections.
  - IT: la sorgente è sul pavimento — sollevarla sopra il pavimento (Z > 0) per ottenere le riflessioni.
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: The live-source tamer is enabled for this input, but no speaker has live-source attenuation enabled. Enable it on at least one output for this to take effect.
  - IT: Il live-source tamer è attivato per questo ingresso, ma nessun altoparlante ha l'attenuazione live-source attivata. Attivarla su almeno un'uscita perché abbia effetto.
  - [ ] OK    Fix: 

- **`minimalLatency`**
  - EN: Minimal latency is enabled for this input, but no speaker has minimal latency enabled. Enable it on at least one output for this to take effect.
  - IT: La latenza minima è attivata per questo ingresso, ma nessun altoparlante ha la latenza minima attivata. Attivarla su almeno un'uscita perché abbia effetto.
  - [ ] OK    Fix: 

- **`short`**
  - EN: no effect
  - IT: nessun effetto
  - [ ] OK    Fix: 

## `levelMeter.effects`

- **`tooltip`**
  - EN: effects engine: last {last} ms | budget {budget} ms | 3s peak {peak} ms | {batches} batch(es) per wake
  - IT: motore effetti: ultimo {last} ms | budget {budget} ms | picco 3 s {peak} ms | {batches} batch per risveglio
  - [ ] OK    Fix: 

## `levelMeter.gpuStrip`

- **`inactive`**
  - EN: inactive
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`status`**
  - EN: underruns W:{wu} R:{ru} | depth {wd}/{rd} | latency {wl}/{rl} ms
  - IT: underrun W:{wu} R:{ru} | profondità {wd}/{rd} | latenza {wl}/{rl} ms
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms | underruns {under}
  - IT: ultimo {last} ms | budget {budget} ms | picco 3 s {peak} ms | underrun {under}
  - [ ] OK    Fix: 

- **`tooltipNoUnderruns`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms
  - IT: ultimo {last} ms | budget {budget} ms | picco 3 s {peak} ms
  - [ ] OK    Fix: 

## `levelMeter.tooltips`

- **`clearSolo`**
  - EN: Disengage all solo toggles
  - IT: Disattiva tutti i solo
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Display the contribution of the input to all outputs in the Level Meter display (in Single mode) and play binaural render of soloed inputs
  - IT: Mostra il contributo dell'ingresso a tutte le uscite nell'indicatore di livello (in modalità Solo singolo) e riproduce il rendering binaurale degli ingressi in solo
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - IT: Singolo: un ingresso alla volta. Multi: più ingressi simultaneamente.
  - [ ] OK    Fix: 

## `map`

- **`detachedMessage`**
  - EN: The map is displayed in a separate window.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `map.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - IT: Ingresso {channel} assegnato al Cluster {cluster}
  - [ ] OK    Fix: 

- **`assignedClusterMulti`**
  - EN: {count} inputs assigned to Cluster {cluster}
  - IT: {count} ingressi assegnati al Cluster {cluster}
  - [ ] OK    Fix: 

- **`clusterBrokenUp`**
  - EN: Cluster {cluster} broken up
  - IT: Cluster {cluster} sciolto
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} removed from cluster
  - IT: Ingresso {channel} rimosso dal cluster
  - [ ] OK    Fix: 

- **`setSingleMulti`**
  - EN: {count} inputs removed from clusters
  - IT: {count} ingressi rimossi dai cluster
  - [ ] OK    Fix: 

## `map.shapes`

- **`help.colour`**
  - EN: Outline colour of the selected shapes, or of the next shapes drawn.
  - IT: Colore del contorno delle forme selezionate, o delle prossime forme disegnate.
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes (Ctrl/Cmd+C). Pasted on a gradient map, they keep their position.
  - IT: Copia le forme selezionate (Ctrl/Cmd+C). Incollate su una mappa di gradiente, mantengono la loro posizione.
  - [ ] OK    Fix: 

- **`help.dashed`**
  - EN: Draw the outline dashed.
  - IT: Disegna il contorno tratteggiato.
  - [ ] OK    Fix: 

- **`help.delete`**
  - EN: Delete the selected shapes (Delete key).
  - IT: Elimina le forme selezionate (tasto Canc).
  - [ ] OK    Fix: 

- **`help.editPoints`**
  - EN: Drag the points of a line, polygon or rectangle. Double-click a point to remove it, or an edge to add one. Hold Shift to keep the dragged point level or plumb with its neighbour.
  - IT: Trascina i punti di una linea, di un poligono o di un rettangolo. Doppio clic su un punto lo elimina, su un lato ne aggiunge uno. Tieni premuto Maiusc per tenere il punto trascinato in orizzontale o in verticale rispetto al vicino.
  - [ ] OK    Fix: 

- **`help.ellipse`**
  - EN: Drag to draw an ellipse. Hold Shift for a circle.
  - IT: Trascina per disegnare un'ellisse. Tieni premuto Maiusc per un cerchio.
  - [ ] OK    Fix: 

- **`help.freehand`**
  - EN: Drag to sketch a line. Finishing near the start closes the shape.
  - IT: Trascina per tracciare una linea. Terminando vicino all'inizio la forma si chiude.
  - [ ] OK    Fix: 

- **`help.label`**
  - EN: Text shown above the selected shapes. Press Enter to apply.
  - IT: Testo mostrato sopra le forme selezionate. Premi Invio per applicarlo.
  - [ ] OK    Fix: 

- **`help.line`**
  - EN: Click to add points; double-click or press Enter to finish. The line stays open. Backspace removes the last point, Escape cancels. Hold Shift for horizontal or vertical segments.
  - IT: Fai clic per aggiungere punti; doppio clic o Invio per terminare. La linea resta aperta. Backspace rimuove l'ultimo punto, Esc annulla. Tieni premuto Maiusc per segmenti orizzontali o verticali.
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes (Ctrl/Cmd+V). Shapes from a gradient map land in place; shapes copied on the map are offset by 0.5 m.
  - IT: Incolla forme (Ctrl/Cmd+V). Le forme di una mappa di gradiente restano al loro posto; quelle copiate sulla mappa sono spostate di 0,5 m.
  - [ ] OK    Fix: 

- **`help.polygon`**
  - EN: Click to add points; click the first point, double-click or press Enter to close the shape. Hold Shift for horizontal or vertical segments.
  - IT: Fai clic per aggiungere punti; clic sul primo punto, doppio clic o Invio per chiudere la forma. Tieni premuto Maiusc per segmenti orizzontali o verticali.
  - [ ] OK    Fix: 

- **`help.rectangle`**
  - EN: Drag to draw a rectangle. Hold Shift for a square.
  - IT: Trascina per disegnare un rettangolo. Tieni premuto Maiusc per un quadrato.
  - [ ] OK    Fix: 

- **`help.select`**
  - EN: Select shapes by their outline: drag to move, the corner handles resize (Shift keeps the proportions), the round handle rotates (Shift snaps to 15°). Drag on empty space to select several; Shift+click adds or removes a shape.
  - IT: Seleziona le forme dal contorno: trascina per spostare, le maniglie degli angoli ridimensionano (Maiusc mantiene le proporzioni), la maniglia rotonda ruota (Maiusc a scatti di 15°). Trascina su uno spazio vuoto per selezionarne diverse; Maiusc+clic aggiunge o toglie una forma.
  - [ ] OK    Fix: 

- **`help.width`**
  - EN: Outline width in screen pixels: the same at every zoom.
  - IT: Spessore del contorno in pixel dello schermo: uguale a ogni zoom.
  - [ ] OK    Fix: 

- **`messages.copied`**
  - EN: {count} shape(s) copied
  - IT: {count} forma/e copiata/e
  - [ ] OK    Fix: 

- **`messages.limit`**
  - EN: The map holds at most {count} shapes
  - IT: La mappa contiene al massimo {count} forme
  - [ ] OK    Fix: 

- **`messages.noPoints`**
  - EN: An ellipse has no points to edit: use Select to resize it
  - IT: Un'ellisse non ha punti da modificare: usa Select per ridimensionarla
  - [ ] OK    Fix: 

## `map.tooltips`

- **`detach`**
  - EN: Detach the map into a separate window for dual-screen setups
  - IT: Stacca la mappa in una finestra separata per configurazioni a doppio schermo
  - [ ] OK    Fix: 

- **`editShapes`**
  - EN: Draw outline shapes on the map as visual aids: stage edges, set pieces, zones. Inputs are locked while editing; pan and zoom still work. Saved with the system configuration and shown on the remote tablet.
  - IT: Disegna forme di contorno sulla mappa come aiuti visivi: bordi del palco, scenografie, zone. Durante la modifica gli ingressi sono bloccati; panoramica e zoom continuano a funzionare. Salvate con la configurazione di sistema e mostrate sul tablet remoto.
  - [ ] OK    Fix: 

- **`fitInputs`**
  - EN: Adjust the zoom and panning to fit all visible inputs on the display
  - IT: Regola zoom e panoramica per mostrare tutti gli ingressi visibili
  - [ ] OK    Fix: 

- **`fitStage`**
  - EN: Adjust the zoom and panning to fit the stage on the display
  - IT: Regola zoom e panoramica per mostrare il palco
  - [ ] OK    Fix: 

- **`levels`**
  - EN: Display the levels for inputs and outputs on the map
  - IT: Mostra i livelli di ingressi e uscite sulla mappa
  - [ ] OK    Fix: 

- **`secondaryTouch`**
  - EN: Suspend or restore the second-finger edits: input rotation and height, stereo image, cluster rotation and scale. Pan and zoom still work. Not saved.
  - IT: Sospendi o riattiva le modifiche con il secondo dito: rotazione e altezza degli ingressi, immagine stereo, rotazione e scala dei cluster. Panoramica e zoom continuano a funzionare. Lo stato non viene salvato.
  - [ ] OK    Fix: 

## `meta`

- **`author`**
  - EN: WFS-DIY Team
  - IT: WFS-DIY Team
  - [ ] OK    Fix: 

- **`language`**
  - EN: English
  - IT: Italiano
  - [ ] OK    Fix: 

- **`locale`**
  - EN: en
  - IT: it
  - [ ] OK    Fix: 

- **`version`**
  - EN: 1.0.0
  - IT: 1.0.0
  - [ ] OK    Fix: 

## `network.dialogs`

- **`exportConfig`**
  - EN: Export Network Configuration
  - IT: Esporta Configurazione di Rete
  - [ ] OK    Fix: 

- **`findMyRemoteMessage`**
  - EN: Enter the password for your remote device:
  - IT: Inserisci la password per il tuo telecomando:
  - [ ] OK    Fix: 

- **`findMyRemotePassword`**
  - EN: Password:
  - IT: Password telecomando:
  - [ ] OK    Fix: 

- **`findMyRemoteTitle`**
  - EN: Find My Remote
  - IT: Trova il mio telecomando
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration
  - IT: Importa Configurazione di Rete
  - [ ] OK    Fix: 

- **`removeTargetMessage`**
  - EN: Delete target '{name}'?
  - IT: Eliminare la destinazione '{name}'?
  - [ ] OK    Fix: 

- **`removeTargetTitle`**
  - EN: Remove Target
  - IT: Rimuovi destinazione
  - [ ] OK    Fix: 

- **`trackingConflictsCluster`**
  - EN: Cluster {cluster}: Inputs
  - IT: Cluster {cluster}: Ingressi
  - [ ] OK    Fix: 

- **`trackingConflictsContinue`**
  - EN: Continue
  - IT: Continua
  - [ ] OK    Fix: 

- **`trackingConflictsHeader`**
  - EN: The following clusters have multiple inputs with tracking enabled:
  - IT: I seguenti cluster hanno più ingressi con il tracciamento attivo:
  - [ ] OK    Fix: 

- **`trackingConflictsMessage`**
  - EN: \nOnly one tracked input per cluster is allowed. If you continue, tracking will be kept only for the first input in each cluster.
  - IT: \nÈ consentito solo un ingresso tracciato per cluster. Se continui, il tracking verrà mantenuto solo per il primo ingresso di ciascun cluster.
  - [ ] OK    Fix: 

- **`trackingConflictsTitle`**
  - EN: Tracking Conflicts Detected
  - IT: Conflitti di tracking rilevati
  - [ ] OK    Fix: 

## `network.help`

- **`addTarget`**
  - EN: Add new network target.
  - IT: Aggiungere una nuova destinazione di rete.
  - [ ] OK    Fix: 

- **`admAxisSwap`**
  - EN: Which incoming ADM-OSC axis maps to this internal axis.
  - IT: Quale asse ADM-OSC in ingresso viene mappato su questo asse interno.
  - [ ] OK    Fix: 

- **`admAzFlip`**
  - EN: Invert the direction of incoming azimuth.
  - IT: Invertire la direzione dell'azimut in ingresso.
  - [ ] OK    Fix: 

- **`admAzOffset`**
  - EN: Azimuth offset (deg) applied to incoming ADM-OSC azimuth.
  - IT: Offset azimutale (gradi) applicato all'azimut ADM-OSC in ingresso.
  - [ ] OK    Fix: 

- **`admBreakpoint`**
  - EN: Normalized breakpoint (0-1) for piecewise linear stretch.
  - IT: Punto di rottura normalizzato (0-1) per lo stiramento lineare a tratti.
  - [ ] OK    Fix: 

- **`admCenterOffset`**
  - EN: Physical position (m) where normalized 0.0 maps to.
  - IT: Posizione fisica (m) a cui il valore normalizzato 0.0 viene mappato.
  - [ ] OK    Fix: 

- **`admDistMax`**
  - EN: Maximum physical distance (m) at ADM-OSC distance=1.
  - IT: Distanza fisica massima (m) a ADM-OSC distance=1.
  - [ ] OK    Fix: 

- **`admDistMin`**
  - EN: Minimum physical distance (m) at ADM-OSC distance=0.
  - IT: Distanza fisica minima (m) a ADM-OSC distance=0.
  - [ ] OK    Fix: 

- **`admElFlip`**
  - EN: Invert the sign of incoming elevation.
  - IT: Invertire il segno dell'elevazione in ingresso.
  - [ ] OK    Fix: 

- **`admInnerWidth`**
  - EN: Physical extent (m) from center to breakpoint.
  - IT: Estensione fisica (m) dal centro al punto di rottura.
  - [ ] OK    Fix: 

- **`admInputAssign`**
  - EN: Assign this input to an ADM-OSC mapping for receive/transmit.
  - IT: Assegnare questo ingresso a una mappatura ADM-OSC per ricezione/trasmissione.
  - [ ] OK    Fix: 

- **`admLinkAll`**
  - EN: Select all 6 sides at once for uniform editing.
  - IT: Selezionare tutti i 6 lati contemporaneamente per una modifica uniforme.
  - [ ] OK    Fix: 

- **`admMapping`**
  - EN: Select an ADM-OSC mapping to configure. Cart = Cartesian (xyz), Polar = spherical (aed).
  - IT: Selezionare una mappatura ADM-OSC da configurare. Cart = Cartesiano (xyz), Polar = sferico (aed).
  - [ ] OK    Fix: 

- **`admMappingPanel`**
  - EN: Drag dots to edit mapping. Click axis title to swap, click Flip to invert. Hold Shift to edit both sides symmetrically.
  - IT: Trascinare i punti per modificare la mappatura. Cliccare sul titolo dell'asse per scambiare, cliccare su Flip per invertire. Tenere premuto Maiusc per modificare entrambi i lati simmetricamente.
  - [ ] OK    Fix: 

- **`admOuterWidth`**
  - EN: Physical extent (m) from breakpoint to ±1.
  - IT: Estensione fisica (m) dal punto di rottura a ±1.
  - [ ] OK    Fix: 

- **`admSideSelect`**
  - EN: Select sides to edit. Changes apply to all selected sides at once.
  - IT: Selezionare i lati da modificare. Le modifiche si applicano a tutti i lati selezionati contemporaneamente.
  - [ ] OK    Fix: 

- **`admSignFlip`**
  - EN: Invert the sign of the incoming axis value.
  - IT: Invertire il segno del valore dell'asse in ingresso.
  - [ ] OK    Fix: 

- **`currentIP`**
  - EN: IP address of the Processor.
  - IT: Indirizzo IP del processore.
  - [ ] OK    Fix: 

- **`dataMode`**
  - EN: Select UDP or TCP data transmission.
  - IT: Selezionare la trasmissione dati UDP o TCP.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Network Configuration to file.
  - IT: Esportare la configurazione di rete in un file.
  - [ ] OK    Fix: 

- **`findMyRemote`**
  - EN: Make your Remote Flash and Buzz to Find it.
  - IT: Far lampeggiare e vibrare il tuo telecomando per trovarlo.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration from file.
  - IT: Importare la configurazione di rete da un file.
  - [ ] OK    Fix: 

- **`networkInterface`**
  - EN: Select the Network Interface.
  - IT: Selezionare l'Network Interface.
  - [ ] OK    Fix: 

- **`openLogWindow`**
  - EN: Open Network Logging window.
  - IT: Aprire la finestra di log di rete.
  - [ ] OK    Fix: 

- **`oscQueryEnable`**
  - EN: Enable/disable OSC Query server for automatic parameter discovery via HTTP/WebSocket.
  - IT: Attivare/disattivare il server OSC Query per la scoperta automatica dei parametri tramite HTTP/WebSocket.
  - [ ] OK    Fix: 

- **`oscQueryPort`**
  - EN: HTTP port for OSC Query discovery. Other apps can browse parameters at http://localhost:<port>/
  - IT: Porta HTTP per la scoperta OSC Query. Altre applicazioni possono sfogliare i parametri su http://localhost:<port>/
  - [ ] OK    Fix: 

- **`oscSourceFilter`**
  - EN: Filter incoming OSC: Accept All sources or only Registered connections with Rx enabled.
  - IT: Filtrare l'OSC in entrata: accettare tutte le sorgenti o solo le connessioni registrate con Rx attivo.
  - [ ] OK    Fix: 

- **`protocol`**
  - EN: Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.
  - IT: Selezionare il protocollo: DISABLED, OSC, REMOTE o ADM-OSC.
  - [ ] OK    Fix: 

- **`psnInterface`**
  - EN: Network interface for PSN multicast reception
  - IT: Interfaccia di rete per la ricezione multicast PSN
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Network Configuration from backup file.
  - IT: Ricaricare la configurazione di rete dal file di backup.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Network Configuration from file.
  - IT: Ricaricare la configurazione di rete da un file.
  - [ ] OK    Fix: 

- **`removeTarget`**
  - EN: Delete this Network Target.
  - IT: Eliminare questa destinazione di rete.
  - [ ] OK    Fix: 

- **`rxEnable`**
  - EN: Enable or Disable Data Reception.
  - IT: Attivare o disattivare la ricezione dei dati.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Network Configuration to file.
  - IT: Salvare la configurazione di rete in un file.
  - [ ] OK    Fix: 

- **`targetIP`**
  - EN: IP Address of the Target (use 127.0.0.1 for local host).
  - IT: Indirizzo IP della destinazione (usare 127.0.0.1 per l'host locale).
  - [ ] OK    Fix: 

- **`targetName`**
  - EN: Network Target Name.
  - IT: Nome della destinazione di rete.
  - [ ] OK    Fix: 

- **`tcpPort`**
  - EN: TCP Receive Port of the Processor.
  - IT: Porta di ricezione TCP del processore.
  - [ ] OK    Fix: 

- **`trackingEnabled`**
  - EN: Enable or Disable Incoming Tracking data processing.
  - IT: Attivare o disattivare l'elaborazione dei dati di tracking in entrata.
  - [ ] OK    Fix: 

- **`trackingFlipX`**
  - EN: Invert Axis of Tracking X Coordinate.
  - IT: Invertire l'asse della coordinata X del tracking.
  - [ ] OK    Fix: 

- **`trackingFlipY`**
  - EN: Invert Axis of Tracking Y Coordinate.
  - IT: Invertire l'asse della coordinata Y del tracking.
  - [ ] OK    Fix: 

- **`trackingFlipZ`**
  - EN: Invert Axis of Tracking Z Coordinate.
  - IT: Invertire l'asse della coordinata Z del tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetX`**
  - EN: Offset Tracking X Coordinate.
  - IT: Offset della coordinata X del tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetY`**
  - EN: Offset Tracking Y Coordinate.
  - IT: Offset della coordinata Y del tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetZ`**
  - EN: Offset Tracking Z Coordinate.
  - IT: Offset della coordinata Z del tracking.
  - [ ] OK    Fix: 

- **`trackingOscPath`**
  - EN: OSC Path for the Tracking in OSC Mode (starts with a /)
  - IT: OSC Path per il tracking in modalità OSC (inizia con /)
  - [ ] OK    Fix: 

- **`trackingPort`**
  - EN: Specify the Port to receive Tracking data.
  - IT: Specificare la porta per ricevere i dati di tracking.
  - [ ] OK    Fix: 

- **`trackingProtocol`**
  - EN: Select the type of Tracking Protocol.
  - IT: Selezionare il tipo di protocollo di tracking.
  - [ ] OK    Fix: 

- **`trackingScaleX`**
  - EN: Scale Tracking X Coordinate.
  - IT: Scala della coordinata X del tracking.
  - [ ] OK    Fix: 

- **`trackingScaleY`**
  - EN: Scale Tracking Y Coordinate.
  - IT: Scala della coordinata Y del tracking.
  - [ ] OK    Fix: 

- **`trackingScaleZ`**
  - EN: Scale Tracking Z Coordinate.
  - IT: Scala della coordinata Z del tracking.
  - [ ] OK    Fix: 

- **`txEnable`**
  - EN: Enable or Disable Data Transmission.
  - IT: Attivare o disattivare la trasmissione dei dati.
  - [ ] OK    Fix: 

- **`txPort`**
  - EN: Transmit Port for this Target.
  - IT: Porta di trasmissione per questa destinazione.
  - [ ] OK    Fix: 

- **`udpPort`**
  - EN: UDP Receive Port of the Processor.
  - IT: Porta di ricezione UDP del processore.
  - [ ] OK    Fix: 

## `network.messages`

- **`configExported`**
  - EN: Network configuration exported.
  - IT: Configurazione di rete esportata.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Network configuration imported.
  - IT: Configurazione di rete importata.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Network configuration loaded from backup.
  - IT: Configurazione di rete caricata dal backup.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Network config file not found.
  - IT: File config rete non trovato.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Network configuration reloaded.
  - IT: Configurazione di rete ricaricata.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Network configuration saved.
  - IT: Configurazione di rete salvata.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - IT: Errore: {error}
  - [ ] OK    Fix: 

- **`findDeviceSent`**
  - EN: Find Device command sent.
  - IT: Comando Trova dispositivo inviato.
  - [ ] OK    Fix: 

- **`godotCueCreated`**
  - EN: Go.dot cue created: {name}
  - IT: Cue Go.dot creato: {name}
  - [ ] OK    Fix: 

- **`godotCueRefused`**
  - EN: Go.dot refused the cue: {reason}
  - IT: Go.dot ha rifiutato il cue: {reason}
  - [ ] OK    Fix: 

- **`godotCueUpdated`**
  - EN: Go.dot cue updated: {name}
  - IT: Cue Go.dot aggiornato: {name}
  - [ ] OK    Fix: 

- **`godotDeclareRefused`**
  - EN: Go.dot refused WFS-DIY's declaration: {reason}
  - IT: Go.dot ha rifiutato la dichiarazione di WFS-DIY: {reason}
  - [ ] OK    Fix: 

- **`godotDeclared`**
  - EN: WFS-DIY is declared in Go.dot
  - IT: WFS-DIY è dichiarato in Go.dot
  - [ ] OK    Fix: 

- **`godotDescribeFailed`**
  - EN: Go.dot could not read WFS-DIY's parameters: {problem}
  - IT: Go.dot non ha potuto leggere i parametri di WFS-DIY: {problem}
  - [ ] OK    Fix: 

- **`godotDescribed`**
  - EN: Go.dot read {count} WFS-DIY parameters for its menus
  - IT: Go.dot ha letto {count} parametri di WFS-DIY per i suoi menu
  - [ ] OK    Fix: 

- **`godotNoAnswer`**
  - EN: No answer from Go.dot: is it running, and does its Network tab let this machine in?
  - IT: Nessuna risposta da Go.dot: è in esecuzione, e la sua scheda Network accetta questa macchina?
  - [ ] OK    Fix: 

- **`maxTargetsReached`**
  - EN: Maximum Number of Targets/Servers Reached.
  - IT: Numero massimo di destinazioni/server raggiunto.
  - [ ] OK    Fix: 

- **`noBackupFound`**
  - EN: No backup files found.
  - IT: Nessun file di backup trovato.
  - [ ] OK    Fix: 

- **`onlyOneRemote`**
  - EN: Only one REMOTE connection is allowed.
  - IT: È consentita una sola connessione REMOTE.
  - [ ] OK    Fix: 

- **`oscManagerError`**
  - EN: Error: OSC Manager not available
  - IT: Errore: OSC Manager non disponibile
  - [ ] OK    Fix: 

- **`passwordEmpty`**
  - EN: Password cannot be empty.
  - IT: La password non può essere vuota.
  - [ ] OK    Fix: 

- **`portUnavailable`**
  - EN: {what}: port {port} could not be opened. Another program may be using it.
  - IT: {what}: impossibile aprire la porta {port}. Potrebbe essere usata da un altro programma.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - IT: Seleziona prima una cartella progetto in System Config.
  - [ ] OK    Fix: 

## `network.remote`

- **`notResponding`**
  - EN: Remote not responding — check the tablet's IP/port and that WFS Control is running and up to date
  - IT: Remote non risponde — controllare IP/porta del tablet e che WFS Control sia avviato e aggiornato
  - [ ] OK    Fix: 

- **`protocolMismatch`**
  - EN: Remote app uses protocol v{remote}, expected v{local} — update the tablet app
  - IT: L'app remota usa il protocollo v{remote}, atteso v{local} — aggiornare l'app sul tablet
  - [ ] OK    Fix: 

- **`sendFailing`**
  - EN: Sending to the tablet fails — on macOS, allow WFS-DIY under System Settings › Privacy & Security › Local Network, and check that this computer is on the tablet's network
  - IT: L'invio al tablet non riesce — su macOS, consentire WFS-DIY in Impostazioni di Sistema › Privacy e sicurezza › Rete locale, e verificare che questo computer sia sulla rete del tablet
  - [ ] OK    Fix: 

## `networkLog.dialogs`

- **`exportCompleteMessage`**
  - EN: Log exported to: {path}
  - IT: Log esportato in: {path}
  - [ ] OK    Fix: 

- **`exportCompleteTitle`**
  - EN: Export Complete
  - IT: Esportazione Completata
  - [ ] OK    Fix: 

- **`exportFailedMessage`**
  - EN: Could not write to file: {path}
  - IT: Impossibile scrivere nel file: {path}
  - [ ] OK    Fix: 

- **`exportFailedTitle`**
  - EN: Export Failed
  - IT: Esportazione Fallita
  - [ ] OK    Fix: 

## `networkLog.status`

- **`rejected`**
  - EN: REJECTED
  - IT: RIFIUTATO
  - [ ] OK    Fix: 

## `outputs.dialogs`

- **`export`**
  - EN: Export Output Configuration
  - IT: Esporta Configurazione Uscite
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Output Configuration
  - IT: Importa Configurazione Uscite
  - [ ] OK    Fix: 

## `outputs.help`

- **`angleOff`**
  - EN: Output Channel Will Not Amplify Objects in this Angle in Front of it. (changes may affect the rest of the array)
  - IT: Il canale di uscita non amplificherà gli oggetti in questo angolo davanti ad esso. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Output Channel Will Amplify Objects in this Angle in its Back. (changes may affect the rest of the array)
  - IT: Il canale di uscita amplificherà gli oggetti in questo angolo dietro di esso. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`applyToArray`**
  - EN: Apply Changes to the rest of the Array (Absolute value or Relative changes).
  - IT: Applicare le modifiche al resto dell'array (valore assoluto o modifiche relative).
  - [ ] OK    Fix: 

- **`arrayMute`**
  - EN: Mute or unmute every speaker of this output's array. Session only: not saved with the project and cleared when one is loaded. Unavailable for Single outputs.
  - IT: Silenzia o riattiva tutti i diffusori dell'array di questa uscita. Solo per la sessione: non viene salvato con il progetto e si annulla quando se ne carica uno. Non disponibile per le uscite Single.
  - [ ] OK    Fix: 

- **`arraySelector`**
  - EN: Selected Output Channel is part of Array.
  - IT: Il canale di uscita selezionato fa parte di un array.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Output Channel Attenuation. (changes may affect the rest of the array)
  - IT: Attenuazione del canale di uscita. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Output Channel Number and Selection.
  - IT: Numero e selezione del canale di uscita.
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - IT: Modalità di visualizzazione coordinate: cartesiano (X/Y/Z), cilindrico (raggio/azimut/altezza) o sferico (raggio/azimut/elevazione).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Output Channel Delay (positive values) or Latency Compensation (negative values). (changes may affect the rest of the array)
  - IT: Ritardo del canale di uscita (valori positivi) o compensazione di latenza (valori negativi). (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`directional`**
  - EN: Output Channel Directional Control. Drag to change orientation, Shift+drag for Angle Off, Alt+drag for Angle On. (changes may affect the rest of the array)
  - IT: Controllo direzionale del canale di uscita. Trascinare per cambiare orientamento, Maiusc+trascinare per Angle Off, Alt+trascinare per Angle On. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Ratio of Distance Attenuation for Selected Output. (changes may affect the rest of the array)
  - IT: Rapporto di attenuazione per distanza per l'uscita selezionata. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle Band {band} on/off. When off the band is bypassed.
  - IT: Attiva/disattiva la banda {band}. Disattivata, la banda è bypassata.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this output.
  - IT: Attivare o disattivare l'EQ per questa uscita.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all EQ bands to their default values.
  - IT: Pressione lunga per resettare tutte le bande EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Output EQ Band {band} frequency (20 Hz - 20 kHz).
  - IT: Frequenza Output EQ banda {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Output EQ Band {band} gain (-24 to +24 dB).
  - IT: Guadagno Output EQ banda {band} (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Output EQ Band {band} Q factor (0.1 - 10.0).
  - IT: Fattore Q Output EQ banda {band} (0.1 - 10.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset Band {band} to its default values.
  - IT: Pressione lunga per resettare la banda {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Output EQ Band {band} filter shape.
  - IT: Forma del filtro Output EQ banda {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Output Configuration to file (with file explorer window).
  - IT: Esportare la configurazione delle uscite su file (con finestra esplora risorse).
  - [ ] OK    Fix: 

- **`floorReflections`**
  - EN: Allow or exclude this speaker from Floor Reflections.
  - IT: Consentire o escludere questo altoparlante dalle Floor Reflections.
  - [ ] OK    Fix: 

- **`hParallax`**
  - EN: Horizontal Distance from Speaker to 'Targeted' Listener. (changes may affect the rest of the array)
  - IT: Distanza orizzontale dall'altoparlante all'ascoltatore « mirato ». (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: Loss of High Frequency Depending on Distance from Object to Output. (changes may affect the rest of the array)
  - IT: Perdita di alte frequenze in funzione della distanza dall'oggetto all'uscita. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Output Configuration from file (with file explorer window).
  - IT: Importare la configurazione delle uscite da file (con finestra esplora risorse).
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: Allow or exclude this speaker from Live Source Attenuation. (may affect the rest of the array)
  - IT: Consentire o escludere questo altoparlante dall'attenuazione Live Source. (può influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide The Selected Output on the Map.
  - IT: Rendere visibile o nascondere l'uscita selezionata sulla mappa.
  - [ ] OK    Fix: 

- **`minLatency`**
  - EN: Allow or exclude this speaker from Minimal Latency processing. (may affect the rest of the array)
  - IT: Consentire o escludere questo altoparlante dall'elaborazione Minimal Latency. (può influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Output Channel Name (editable).
  - IT: Nome visualizzato del canale di uscita (modificabile).
  - [ ] OK    Fix: 

- **`outputOn`**
  - EN: Switch this output off for the whole show, or back on. Off, nothing is sent to it and it is hidden on the Map, on the tablet and in the input visualisation. It keeps its number, its hardware output, its mutes and its array settings.
  - IT: Disattivare questa uscita per tutto lo spettacolo, o riattivarla. Disattivata, non riceve nulla ed è nascosta sulla mappa, sul tablet e nella visualizzazione degli ingressi. Mantiene il suo numero, la sua uscita hardware, i suoi mute e le impostazioni del suo array.
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Output Channel Vertical Orientation used to Determine which Objects get amplified. (changes may affect the rest of the array)
  - IT: Orientamento verticale del canale di uscita usato per determinare quali oggetti vengono amplificati. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Output Channel {name} ({unit}).
  - IT: Canale di uscita {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Output Channel {name} ({unit}).
  - IT: Canale di uscita {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Output Channel {name} ({unit}).
  - IT: Canale di uscita {name} ({unit}).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Output Configuration from backup file.
  - IT: Ricaricare la configurazione delle uscite dal file di backup.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Output Configuration from file.
  - IT: Ricaricare la configurazione delle uscite da file.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Output Configuration to file (with backup).
  - IT: Salvare la configurazione delle uscite su file (con backup).
  - [ ] OK    Fix: 

- **`systemImport`**
  - EN: Open the speaker system of a d&b ArrayCalc project, an L-Acoustics Soundvision report or a Holophonix preset, rearrange it and write it to the outputs.
  - IT: Aprire il sistema di altoparlanti di un progetto d&b ArrayCalc, di un report L-Acoustics Soundvision o di un preset Holophonix, riorganizzarlo e scriverlo nelle uscite.
  - [ ] OK    Fix: 

- **`vParallax`**
  - EN: Vertical Distance from Speaker to 'Targeted' Listener. Positive when the Speaker is Below the head of the Listener. (changes may affect the rest of the array)
  - IT: Distanza verticale dall'altoparlante all'ascoltatore « mirato ». Positivo quando l'altoparlante è sotto la testa dell'ascoltatore. (le modifiche possono influenzare il resto dell'array)
  - [ ] OK    Fix: 

- **`wizardOfOutZ`**
  - EN: Open Wizard of OutZ to Position Speaker Arrays Conveniently.
  - IT: Aprire il Wizard of OutZ per posizionare comodamente gli array di altoparlanti.
  - [ ] OK    Fix: 

## `outputs.messages`

- **`arrayEditSingle`**
  - EN: Ctrl edit: change applied to this output only (Array {array} not affected)
  - IT: Modifica con Ctrl: variazione applicata solo a questa uscita (Array {array} non interessato)
  - [ ] OK    Fix: 

- **`arrayMuted`**
  - EN: Array {array} muted
  - IT: Array {array} silenziato
  - [ ] OK    Fix: 

- **`arrayUnmuted`**
  - EN: Array {array} unmuted
  - IT: Array {array} riattivato
  - [ ] OK    Fix: 

- **`assignedToArray`**
  - EN: Output {num} assigned to Array {array}
  - IT: Uscita {num} assegnata all'Array {array}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Output configuration loaded from backup.
  - IT: Configurazione uscite caricata dal backup.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Output configuration exported.
  - IT: Configurazione uscite esportata.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Output configuration imported.
  - IT: Configurazione uscite importata.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Output configuration loaded.
  - IT: Configurazione uscite caricata.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Output config file not found.
  - IT: File config uscite non trovato.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Output configuration reloaded.
  - IT: Configurazione uscite ricaricata.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Output configuration saved.
  - IT: Configurazione uscite salvata.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - IT: Errore: {error}
  - [ ] OK    Fix: 

- **`noBackup`**
  - EN: No backup output configuration found.
  - IT: Nessun backup configurazione uscite trovato.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - IT: Seleziona prima una cartella progetto in System Config.
  - [ ] OK    Fix: 

- **`setToSingle`**
  - EN: Output {num} set to Single
  - IT: Uscita {num} impostata su Singolo
  - [ ] OK    Fix: 

## `redundancy.alarm`

- **`cannotListen`**
  - EN: Another program holds the link's TCP port: the backup computer cannot reach this one. Choose another port on both.
  - IT: Un altro programma occupa la porta TCP del collegamento: il computer di riserva non può raggiungere questo. Scegliete un'altra porta su entrambi.
  - [ ] OK    Fix: 

- **`differs`**
  - EN: The two computers do not hold the same show: {what}
  - IT: I due computer non hanno lo stesso spettacolo: {what}
  - [ ] OK    Fix: 

- **`noPeer`**
  - EN: The backup computer needs the address of the main computer.
  - IT: Il computer Backup ha bisogno dell'indirizzo del computer Main.
  - [ ] OK    Fix: 

- **`peerDeviceGone`**
  - EN: The other computer makes no sound: its audio interface ({device}) is gone.
  - IT: L'altro computer non emette suono: la sua interfaccia audio ({device}) è scomparsa.
  - [ ] OK    Fix: 

- **`peerLost`**
  - EN: The other computer is lost. This one is sending.
  - IT: L'altro computer è perso. Questo invia.
  - [ ] OK    Fix: 

- **`peerNoSound`**
  - EN: The other computer makes no sound: its processing does not run.
  - IT: L'altro computer non emette suono: la sua elaborazione non è in funzione.
  - [ ] OK    Fix: 

- **`peerStalled`**
  - EN: The other computer is there but acts on nothing.
  - IT: L'altro computer c'è ma non reagisce.
  - [ ] OK    Fix: 

- **`peerSwitchedOff`**
  - EN: Processing was switched off on the other computer: it would take over in silence.
  - IT: L'elaborazione è stata disattivata sull'altro computer: subentrerebbe in silenzio.
  - [ ] OK    Fix: 

- **`sameRole`**
  - EN: The other computer has the same role as this one. One must be the main computer, the other the backup computer.
  - IT: L'altro computer ha lo stesso ruolo di questo. Uno deve essere il computer Main, l'altro il computer Backup.
  - [ ] OK    Fix: 

- **`twoMains`**
  - EN: Both computers are sending. Choose the one that keeps the show.
  - IT: Entrambi i computer inviano. Scegliere quello che tiene lo spettacolo.
  - [ ] OK    Fix: 

- **`version`**
  - EN: The other computer runs another version of the link. Install the same version of WFS-DIY on both.
  - IT: L'altro computer usa un'altra versione del collegamento. Installare la stessa versione di WFS-DIY su entrambi.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for the main computer. This one sends nothing.
  - IT: In attesa del computer Main. Questo non invia nulla.
  - [ ] OK    Fix: 

## `redundancy.help`

- **`handOver`**
  - EN: Long press: the other computer sends from now on, and this one follows it.
  - IT: Pressione lunga: da ora l'altro computer invia e questo lo segue.
  - [ ] OK    Fix: 

- **`keep`**
  - EN: Long press: this computer keeps the show, and the other one follows it.
  - IT: Pressione lunga: questo computer tiene lo spettacolo e l'altro lo segue.
  - [ ] OK    Fix: 

- **`peers`**
  - EN: IP address of the main computer, as this one reaches it. Two addresses separated by a space for two network paths.
  - IT: Indirizzo IP del computer Main, come questo lo raggiunge. Due indirizzi separati da uno spazio per due percorsi di rete.
  - [ ] OK    Fix: 

- **`peersOfBackup`**
  - EN: IP address of the backup computer. With an address here, only that computer may link to this one; with none, whichever computer asks.
  - IT: Indirizzo IP del computer Backup. Con un indirizzo qui, solo quel computer può collegarsi a questo; senza, qualunque computer lo chieda.
  - [ ] OK    Fix: 

- **`port`**
  - EN: TCP port of the link between the two computers. The same on both.
  - IT: Porta TCP del collegamento tra i due computer. La stessa su entrambi.
  - [ ] OK    Fix: 

- **`realign`**
  - EN: The show of the computer that sends goes whole to the one that follows it, which then holds the same.
  - IT: Lo spettacolo del computer che invia passa per intero a quello che lo segue, che ha così lo stesso.
  - [ ] OK    Fix: 

- **`role`**
  - EN: This computer's part in a pair of processors. The main computer sends; the backup computer follows it and takes over when it falls silent. Kept on this computer, never in the show.
  - IT: Il ruolo di questo computer in una coppia di processori. Il computer Main invia; il computer Backup lo segue e prende il controllo quando tace. Conservato su questo computer, mai nello spettacolo.
  - [ ] OK    Fix: 

- **`seat`**
  - EN: What this computer is in the pair, and what it is doing.
  - IT: Che cosa è questo computer nella coppia e che cosa sta facendo.
  - [ ] OK    Fix: 

- **`takeOver`**
  - EN: Long press: this computer sends from now on, and the other one follows it.
  - IT: Pressione lunga: da ora questo computer invia e l'altro lo segue.
  - [ ] OK    Fix: 

- **`takePatch`**
  - EN: Whether the backup computer takes the audio patch of the main computer (two identical audio interfaces) or keeps its own (different interfaces).
  - IT: Se il computer Backup prende il patch audio del computer Main (due interfacce audio identiche) o tiene il proprio (interfacce diverse).
  - [ ] OK    Fix: 

- **`timeout`**
  - EN: Silence from the other computer, in seconds, after which the link counts as lost. The backup computer then takes over.
  - IT: Silenzio dell'altro computer, in secondi, dopo il quale il collegamento è considerato perso. Il computer Backup prende allora il controllo.
  - [ ] OK    Fix: 

## `redundancy.messages`

- **`exportAsked`**
  - EN: Asked of the computer that sends, which writes the cue.
  - IT: Richiesto al computer che invia, che scrive il cue.
  - [ ] OK    Fix: 

- **`exportHeld`**
  - EN: Not sent: this computer is not the one that sends. Do it on the other computer.
  - IT: Non inviato: questo computer non è quello che invia. Fallo sull'altro computer.
  - [ ] OK    Fix: 

- **`heldElsewhere`**
  - EN: Held at the other computer: let go there first.
  - IT: Tenuto sull'altro computer: va rilasciato prima lì.
  - [ ] OK    Fix: 

- **`importElsewhere`**
  - EN: This computer follows: bring the file in on the other one. Files are not sent between the two.
  - IT: Questo computer segue l'altro: importate il file sull'altro. I file non vengono inviati tra i due.
  - [ ] OK    Fix: 

- **`notAnAddress`**
  - EN: Not an IP address: {address}. Four numbers are needed, as in 192.168.1.20. Nothing was changed.
  - IT: Non è un indirizzo IP: {address}. Servono quattro numeri, come in 192.168.1.20. Non è stato cambiato nulla.
  - [ ] OK    Fix: 

- **`recallAsked`**
  - EN: Snapshot {name}: asked of the computer that sends, which recalls it for both.
  - IT: Snapshot {name}: chiesto al computer che invia, che lo richiama per entrambi.
  - [ ] OK    Fix: 

- **`shapeElsewhere`**
  - EN: This computer follows: channels, shapes, sampler sets and network targets are added, moved or removed on the other one. It is put back.
  - IT: Questo computer segue l'altro: canali, forme, set del sampler e destinazioni di rete si aggiungono, spostano o eliminano sull'altro. Viene riallineato.
  - [ ] OK    Fix: 

## `reverbs`

- **`noChannels`**
  - EN: No reverb channels configured.\n\nSet the number of Reverb Channels in System Config.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.algorithm`

- **`irGpuActive`**
  - EN: GPU: {device} (+{ms} ms wet)
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`irGpuFallback`**
  - EN: GPU unavailable - using CPU: {error}
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.dialogs`

- **`export`**
  - EN: Export Reverb Configuration
  - IT: Esporta Configurazione Riverbero
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Reverb Configuration
  - IT: Importa Configurazione Riverbero
  - [ ] OK    Fix: 

## `reverbs.help`

- **`algoCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - IT: Frequenza di crossover alta per decadimento a 3 bande (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`algoCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - IT: Frequenza di crossover bassa per decadimento a 3 bande (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`algoDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 100%).
  - IT: Quantità di diffusione che controlla la densità degli echi (0 - 100%).
  - [ ] OK    Fix: 

- **`algoFDN`**
  - EN: Select FDN (Feedback Delay Network) reverb algorithm.
  - IT: Selezionare l'algoritmo di riverbero FDN (Feedback Delay Network).
  - [ ] OK    Fix: 

- **`algoFDNGpu`**
  - EN: Run the FDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - IT: Esegue il riverbero FDN sulla GPU (aggiunge ~20 ms solo al segnale wet) o sulla CPU. Passa automaticamente alla CPU se la GPU non è disponibile.
  - [ ] OK    Fix: 

- **`algoFDNSize`**
  - EN: FDN delay line size multiplier (0.5 - 2.0x).
  - IT: Moltiplicatore della dimensione delle linee di ritardo FDN (0.5 - 2.0x).
  - [ ] OK    Fix: 

- **`algoIR`**
  - EN: Select IR (Impulse Response convolution) reverb algorithm.
  - IT: Selezionare l'algoritmo di riverbero IR (convoluzione a risposta impulsiva).
  - [ ] OK    Fix: 

- **`algoIRFile`**
  - EN: Select or import an impulse response file for convolution.
  - IT: Selezionare o importare un file di risposta impulsiva per la convoluzione.
  - [ ] OK    Fix: 

- **`algoIRGpu`**
  - EN: Run the IR convolution on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - IT: Esegue la convoluzione IR sulla GPU (aggiunge ~20 ms solo al segnale wet) o sulla CPU. Passa automaticamente alla CPU se la GPU non è disponibile.
  - [ ] OK    Fix: 

- **`algoIRLength`**
  - EN: Maximum impulse response length (0.1 - 6.0 seconds).
  - IT: Lunghezza massima della risposta impulsiva (0.1 - 6.0 secondi).
  - [ ] OK    Fix: 

- **`algoIRTrim`**
  - EN: Trim the start of the impulse response (0 - 100 ms).
  - IT: Tagliare l'inizio della risposta impulsiva (0 - 100 ms).
  - [ ] OK    Fix: 

- **`algoPerNode`**
  - EN: Use a separate IR for each reverb node, or share one IR.
  - IT: Usare una IR separata per ogni nodo di riverbero, o condividere una sola IR.
  - [ ] OK    Fix: 

- **`algoRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - IT: Tempo di decadimento del riverbero RT60 (0.2 - 8.0 secondi).
  - [ ] OK    Fix: 

- **`algoRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - IT: Moltiplicatore RT60 alta frequenza (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - IT: Moltiplicatore RT60 bassa frequenza (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoSDN`**
  - EN: Select SDN (Scattering Delay Network) reverb algorithm.
  - IT: Selezionare l'algoritmo di riverbero SDN (Scattering Delay Network).
  - [ ] OK    Fix: 

- **`algoSDNGpu`**
  - EN: Run the SDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - IT: Esegue il riverbero SDN sulla GPU (aggiunge ~20 ms solo al segnale wet) o sulla CPU. Passa automaticamente alla CPU se la GPU non è disponibile.
  - [ ] OK    Fix: 

- **`algoSDNScale`**
  - EN: SDN inter-node delay scale factor (0.5 - 4.0x).
  - IT: Fattore di scala del ritardo inter-nodo SDN (0.5 - 4.0x).
  - [ ] OK    Fix: 

- **`algoWetLevel`**
  - EN: Wet/dry mix level for reverb output (-60 to +12 dB).
  - IT: Livello di mix wet/dry per l'uscita del riverbero (-60 a +12 dB).
  - [ ] OK    Fix: 

- **`angleOff`**
  - EN: Angle at which no amplification occurs (0-179 degrees).
  - IT: Angolo al quale non si produce amplificazione (0-179 gradi).
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Angle at which amplification starts (1-180 degrees).
  - IT: Angolo al quale inizia l'amplificazione (1-180 gradi).
  - [ ] OK    Fix: 

- **`applyToAllNodes`**
  - EN: When ON, parameter edits are applied to every reverb node at once; when OFF, only the selected node. Runtime only - only future edits propagate.
  - IT: Quando attivo, le modifiche dei parametri si applicano a tutti i nodi di riverbero contemporaneamente; quando disattivo, solo al nodo selezionato. Solo a runtime - si propagano solo le modifiche future.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Reverb channel attenuation (-92 to 0 dB).
  - IT: Attenuazione del canale di riverbero (-92 a 0 dB).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Reverb Channel Number and Selection.
  - IT: Numero e selezione del canale di riverbero.
  - [ ] OK    Fix: 

- **`commonAtten`**
  - EN: Common attenuation percentage (0-100%).
  - IT: Percentuale di attenuazione comune (0-100%).
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - IT: Modalità di visualizzazione coordinate: Cartesiano (X/Y/Z), Cilindrico (raggio/azimut/altezza), o Sferico (raggio/azimut/elevazione).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Reverb delay/latency compensation (-100 to +100 ms).
  - IT: Compensazione ritardo/latenza del riverbero (-100 a +100 ms).
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Distance attenuation for reverb return (-6.0 to 0.0 dB/m).
  - IT: Distance attenuation per il ritorno di riverbero (-6.0 a 0.0 dB/m).
  - [ ] OK    Fix: 

- **`distanceAttenEnable`**
  - EN: Distance attenuation percentage (0-200%).
  - IT: Percentuale di Distance attenuation (0-200%).
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle pre-EQ Band {band} on/off. When off the band is bypassed.
  - IT: Attiva/disattiva la banda pre-EQ {band}.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this reverb.
  - IT: Attivare o disattivare l'elaborazione EQ per questo riverbero.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all pre-EQ bands to their default values.
  - IT: Pressione lunga per resettare tutte le bande pre-EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Pre-EQ Band {band} frequency (20 Hz - 20 kHz).
  - IT: Frequenza pre-EQ banda {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Pre-EQ Band {band} gain (-24 to +24 dB).
  - IT: Guadagno pre-EQ banda {band} (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Pre-EQ Band {band} Q factor (0.1 - 20.0).
  - IT: Fattore Q pre-EQ banda {band} (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset pre-EQ Band {band} to its default values.
  - IT: Pressione lunga per resettare la banda pre-EQ {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Pre-EQ Band {band} filter shape.
  - IT: Forma del filtro pre-EQ banda {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Reverb Configuration to file (with file explorer window).
  - IT: Esportare la configurazione di riverbero su file (con esplora file).
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: High frequency loss per meter (-6.0 to 0.0 dB/m).
  - IT: Perdita alta frequenza per metro (-6.0 a 0.0 dB/m).
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Reverb Configuration from file (with file explorer window).
  - IT: Importare la configurazione di riverbero da file (con esplora file).
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide All Reverb Channels on the Map.
  - IT: Rendere visibili o nascondere tutti i Reverb Channels sulla mappa.
  - [ ] OK    Fix: 

- **`miniLatencyTooltip`**
  - EN: Allow or exclude this reverb feed from Minimal Latency processing.
  - IT: Consentire o escludere questa mandata di riverbero dall'elaborazione Minimal Latency.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Toggle mute for this output channel's reverb return.
  - IT: Attiva/disattiva il mute del ritorno di riverbero per questa uscita.
  - [ ] OK    Fix: 

- **`muteMacros`**
  - EN: Quick mute operations for output channels.
  - IT: Operazioni rapide di mute per i canali di uscita.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Reverb Channel Name (editable).
  - IT: Nome visualizzato del canale di riverbero (modificabile).
  - [ ] OK    Fix: 

- **`orientation`**
  - EN: Reverb orientation angle (-179 to +180 degrees).
  - IT: Angolo di orientamento del riverbero (-179 a +180 gradi).
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Vertical orientation of reverb (-90 to +90 degrees).
  - IT: Orientamento verticale del riverbero (-90 a +90 gradi).
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Reverb virtual source {name} ({unit}).
  - IT: Sorgente virtuale riverbero {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Reverb virtual source {name} ({unit}).
  - IT: Sorgente virtuale riverbero {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Reverb virtual source {name} ({unit}).
  - IT: Sorgente virtuale riverbero {name} ({unit}).
  - [ ] OK    Fix: 

- **`postEqBandToggle`**
  - EN: Toggle post-EQ Band {band} on/off. When off the band is bypassed.
  - IT: Attiva/disattiva la banda post-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqEnable`**
  - EN: Enable or disable post-processing EQ.
  - IT: Attivare o disattivare l'EQ di post-elaborazione.
  - [ ] OK    Fix: 

- **`postEqFlatten`**
  - EN: Long press to reset all post-EQ bands to their default values.
  - IT: Pressione lunga per resettare tutte le bande post-EQ.
  - [ ] OK    Fix: 

- **`postEqFreq`**
  - EN: Post-EQ Band {band} frequency (20 Hz - 20 kHz).
  - IT: Frequenza della banda {band} del post-EQ (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`postEqGain`**
  - EN: Post-EQ Band {band} gain (-24 to +24 dB).
  - IT: Guadagno della banda {band} del post-EQ (-24 a +24 dB).
  - [ ] OK    Fix: 

- **`postEqQ`**
  - EN: Post-EQ Band {band} Q factor (0.1 - 20.0).
  - IT: Fattore Q della banda {band} del post-EQ (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`postEqResetBand`**
  - EN: Long press to reset post-EQ Band {band} to its default values.
  - IT: Pressione lunga per resettare la banda post-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqShape`**
  - EN: Post-EQ Band {band} filter shape.
  - IT: Forma del filtro della banda {band} del post-EQ.
  - [ ] OK    Fix: 

- **`postExpAttack`**
  - EN: Post-expander attack time (0.1 - 50 ms).
  - IT: Tempo di attacco del post-espansore (0.1 - 50 ms).
  - [ ] OK    Fix: 

- **`postExpBypass`**
  - EN: Bypass or enable the post-expander on reverb returns.
  - IT: Bypassare o attivare il post-espansore sui ritorni di riverbero.
  - [ ] OK    Fix: 

- **`postExpRatio`**
  - EN: Post-expander ratio (1:1 to 1:8).
  - IT: Rapporto del post-espansore (1:1 a 1:8).
  - [ ] OK    Fix: 

- **`postExpRelease`**
  - EN: Post-expander release time (50 - 2000 ms).
  - IT: Tempo di rilascio del post-espansore (50 - 2000 ms).
  - [ ] OK    Fix: 

- **`postExpThreshold`**
  - EN: Post-expander threshold (-80 to -10 dB).
  - IT: Soglia del post-espansore (-80 a -10 dB).
  - [ ] OK    Fix: 

- **`preCompAttack`**
  - EN: Pre-compressor attack time (0.1 - 100 ms).
  - IT: Tempo di attacco del pre-compressore (0.1 - 100 ms).
  - [ ] OK    Fix: 

- **`preCompBypass`**
  - EN: Bypass or enable the pre-compressor on reverb feeds.
  - IT: Bypassare o attivare il pre-compressore sulle mandate di riverbero.
  - [ ] OK    Fix: 

- **`preCompRatio`**
  - EN: Pre-compressor ratio (1:1 to 20:1).
  - IT: Rapporto del pre-compressore (1:1 a 20:1).
  - [ ] OK    Fix: 

- **`preCompRelease`**
  - EN: Pre-compressor release time (10 - 1000 ms).
  - IT: Tempo di rilascio del pre-compressore (10 - 1000 ms).
  - [ ] OK    Fix: 

- **`preCompThreshold`**
  - EN: Pre-compressor threshold (-60 to 0 dB).
  - IT: Soglia del pre-compressore (-60 a 0 dB).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Reverb Configuration from backup file.
  - IT: Ricaricare la configurazione di riverbero dal file di backup.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Reverb Configuration from file.
  - IT: Ricaricare la configurazione di riverbero da file.
  - [ ] OK    Fix: 

- **`returnOffset1`**
  - EN: Reverb return offset {name} ({unit}).
  - IT: Offset di ritorno riverbero {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset2`**
  - EN: Reverb return offset {name} ({unit}).
  - IT: Offset di ritorno riverbero {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset3`**
  - EN: Reverb return offset {name} ({unit}).
  - IT: Offset di ritorno riverbero {name} ({unit}).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Reverb Configuration to file (with backup).
  - IT: Memorizzare la configurazione di riverbero su file (con backup).
  - [ ] OK    Fix: 

## `reverbs.messages`

- **`backupLoaded`**
  - EN: Reverb configuration loaded from backup.
  - IT: Configurazione riverbero caricata dal backup.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Reverb configuration exported.
  - IT: Configurazione riverbero esportata.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Reverb configuration imported.
  - IT: Configurazione riverbero importata.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Reverb configuration loaded.
  - IT: Configurazione riverbero caricata.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Reverb configuration saved.
  - IT: Configurazione riverbero salvata.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - IT: Errore: {error}
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - IT: Seleziona prima una cartella progetto in System Config.
  - [ ] OK    Fix: 

## `sampler`

- **`exportFailed`**
  - EN: The sampler config could not be written to {path}.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`guide`**
  - EN: Select a cell on the grid to edit its properties.\nDouble-click to load a sample.\nUse Ctrl+Click to assign cells to the active set.
  - IT: Selezionare una cella sulla griglia per modificarne le proprietà.\nDoppio clic per caricare un campione.\nUsa Ctrl+Clic per assegnare le celle al set attivo.
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project's samples folder.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`placeholder`**
  - EN: Sampler — coming soon
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabSetCueCreated`**
  - EN: QLab cue created: Input {channel} set "{name}"
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `sampler.grid`

- **`help`**
  - EN: Click = select\nShift = multi\nCtrl = set toggle\nDblClick = load
  - IT: Clic=seleziona | Shift=multi | Ctrl=alterna set | DblClic=carica
  - [ ] OK    Fix: 

## `sampler.messages`

- **`previewNotHeard`**
  - EN: Nothing would be heard: start processing or the binaural renderer first.
  - IT: Non si sentirebbe nulla: avviate prima l'elaborazione o il renderer binaurale.
  - [ ] OK    Fix: 

## `sampler.tooltips`

- **`addSet`**
  - EN: Create a new set. If cells are selected they will be assigned to it.
  - IT: Crea un nuovo set. Se ci sono celle selezionate, gli verranno assegnate.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Cell attenuation in dB (0 = no attenuation, -60 = silent)
  - IT: Attenuazione cella in dB (0 = nessuna attenuazione, -60 = silenzio)
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Remove the sample from the selected cell (long press)
  - IT: Rimuovi il campione dalla cella selezionata (pressione lunga)
  - [ ] OK    Fix: 

- **`copy`**
  - EN: Copy selected cell or active set to clipboard
  - IT: Copia la cella selezionata o il set attivo negli appunti
  - [ ] OK    Fix: 

- **`deleteSet`**
  - EN: Delete the active set (long press)
  - IT: Elimina il set attivo (pressione lunga)
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export sampler configuration to file
  - IT: Esporta la configurazione del sampler su file
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import sampler configuration from file
  - IT: Importa la configurazione del sampler da file
  - [ ] OK    Fix: 

- **`inOut`**
  - EN: Set the In/Out time range in milliseconds. Drag between thumbs to shift both.
  - IT: Imposta l'intervallo di tempo Entrata/Uscita in millisecondi. Trascina tra le maniglie per spostare entrambe.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load a sample file into the selected cell
  - IT: Carica un file di campione nella cella selezionata
  - [ ] OK    Fix: 

- **`offset`**
  - EN: Offset position in meters (X, Y, Z) relative to the set position
  - IT: Spostamento di posizione in metri (X, Y, Z) relativo alla posizione del set
  - [ ] OK    Fix: 

- **`paste`**
  - EN: Paste clipboard data to selected cell or active set
  - IT: Incolla i dati degli appunti nella cella selezionata o nel set attivo
  - [ ] OK    Fix: 

- **`playMode`**
  - EN: Toggle between Sequential and Round-Robin playback
  - IT: Alterna tra riproduzione Sequenziale e Round-Robin
  - [ ] OK    Fix: 

- **`pressCurve`**
  - EN: Pressure response curve (0 = concave, 0.5 = linear, 1 = convex)
  - IT: Curva di risposta della pressione (0 = concava, 0,5 = lineare, 1 = convessa)
  - [ ] OK    Fix: 

- **`pressDir`**
  - EN: Toggle pressure direction: + = more pressure increases, - = decreases
  - IT: Alterna la direzione di pressione: + = più pressione aumenta, - = diminuisce
  - [ ] OK    Fix: 

- **`pressHF`**
  - EN: Map finger pressure to high-frequency shelf attenuation
  - IT: Mappa la pressione del dito sull'attenuazione dello shelving alto
  - [ ] OK    Fix: 

- **`pressHeight`**
  - EN: Map finger pressure to vertical position (Z)
  - IT: Mappa la pressione del dito sulla posizione verticale (Z)
  - [ ] OK    Fix: 

- **`pressLevel`**
  - EN: Map finger pressure to output level
  - IT: Mappa la pressione del dito sul livello di uscita
  - [ ] OK    Fix: 

- **`pressXY`**
  - EN: Map finger pressure to XY position movement
  - IT: Mappa la pressione del dito sullo spostamento di posizione XY
  - [ ] OK    Fix: 

- **`pressXYScale`**
  - EN: Sensitivity: how far the source moves per pressure step
  - IT: Sensibilità: di quanto si sposta la sorgente per ogni passo di pressione
  - [ ] OK    Fix: 

- **`preview`**
  - EN: Preview the loaded sample
  - IT: Pre-ascolta il campione caricato
  - [ ] OK    Fix: 

- **`renameSet`**
  - EN: Rename the active set
  - IT: Rinomina il set attivo
  - [ ] OK    Fix: 

- **`setLevel`**
  - EN: Set output level in dB (0 = unity, -60 = silent)
  - IT: Imposta il livello di uscita in dB (0 = unità, -60 = silenzio)
  - [ ] OK    Fix: 

- **`setPos`**
  - EN: Set base position in meters (X, Y, Z)
  - IT: Imposta la posizione di base in metri (X, Y, Z)
  - [ ] OK    Fix: 

## `setAllInputs`

- **`warning`**
  - EN: Changes will apply to ALL inputs
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshot`

- **`godotNothingInScope`**
  - EN: Go.dot export: no parameters in scope
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`godotWriting`**
  - EN: Writing {count} parameters to Go.dot as one cue...
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportDone`**
  - EN: QLab export complete: {count} cues created
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportFailed`**
  - EN: QLab export failed for {targets}: no reply. The cues may be there without their group.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportStarted`**
  - EN: Writing {count} cues to QLab...
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabMemoText`**
  - EN: Run either of the following cues to recall or update this snapshot
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabNoTarget`**
  - EN: No QLab target configured
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope`

- **`clearSelectionTooltip`**
  - EN: Clear the snapshot selection: this grid, as it is now, becomes the scope of the next snapshot you store.
  - IT: Deseleziona lo snapshot: questa griglia, così com'è, diventa il filtro del prossimo snapshot salvato.
  - [ ] OK    Fix: 

- **`noEffectChannels`**
  - EN: This session has no effect channels.
  - IT: Questa sessione non ha canali effetto.
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueBothTooltip`**
  - EN: Also create a QLab cue and a Go.dot cue to load this snapshot via OSC
  - IT: Crea anche un cue QLab e un cue Go.dot per caricare questo snapshot via OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueGoDotTooltip`**
  - EN: Also create a Go.dot cue to load this snapshot via OSC
  - IT: Crea anche un cue Go.dot per caricare questo snapshot via OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueTooltip`**
  - EN: Also create a QLab cue to load this snapshot via OSC
  - IT: Crea anche un cue QLab per caricare questo snapshot via OSC
  - [ ] OK    Fix: 

- **`writeToBothTooltip`**
  - EN: Save the snapshot, then write its scope to QLab and, as one cue, to Go.dot
  - IT: Salva lo snapshot, poi scrivi il suo scope su QLab e, come un unico cue, su Go.dot
  - [ ] OK    Fix: 

- **`writeToGoDotTooltip`**
  - EN: Save the snapshot, then write its scope to Go.dot as one cue
  - IT: Salva lo snapshot, poi scrivi il suo scope in Go.dot come un unico cue
  - [ ] OK    Fix: 

- **`writeToQLabTooltip`**
  - EN: Export scope to QLab instead of saving to file
  - IT: Esporta lo scope su QLab invece di salvare su file
  - [ ] OK    Fix: 

## `snapshotScope.buttons`

- **`updateSnapshotScopeTooltip`**
  - EN: Write the edited scope into the selected snapshot without re-saving its values. For 'When Saving' snapshots, stored values outside the new scope are removed (backup created first).
  - IT: Scrive l'ambito modificato nello snapshot selezionato senza risalvarne i valori. Per gli snapshot 'When Saving', i valori memorizzati fuori dal nuovo ambito vengono rimossi (prima viene creato un backup).
  - [ ] OK    Fix: 

## `snapshotScope.midi`

- **`conflict`**
  - EN: Used by '{name}' (ch {ch}, note {note}) — pick another note to save.
  - IT: Usata da '{name}' (canale {ch}, nota {note}) — scegliere un'altra nota per salvare.
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: A note-on above velocity 64 on this channel and note recalls this snapshot. Note-offs and softer notes are ignored. Choose the MIDI input in Audio Interface ▸ Device Settings.
  - IT: Un note-on con velocity superiore a 64 su questo canale e questa nota richiama questo snapshot. I note-off e le note più deboli vengono ignorati. Scegliere l'ingresso MIDI in Audio Interface ▸ Device Settings.
  - [ ] OK    Fix: 

## `snapshotScope.templates`

- **`deleteTooltip`**
  - EN: Delete the selected template
  - IT: Elimina il modello selezionato
  - [ ] OK    Fix: 

- **`errorTitle`**
  - EN: Scope Template Error
  - IT: Errore del modello di ambito
  - [ ] OK    Fix: 

- **`overwriteWarning`**
  - EN: A template with this name already exists — it will be overwritten.
  - IT: Esiste già un modello con questo nome — verrà sovrascritto.
  - [ ] OK    Fix: 

- **`reloadTooltip`**
  - EN: Replace the grid with the selected template (apply mode is not changed)
  - IT: Sostituisce la griglia con il modello selezionato (la modalità di applicazione non cambia)
  - [ ] OK    Fix: 

- **`storeMessage`**
  - EN: Enter a name for this scope template:
  - IT: Inserisci un nome per questo modello di ambito:
  - [ ] OK    Fix: 

- **`storeTitle`**
  - EN: Store Scope Template
  - IT: Memorizza modello di ambito
  - [ ] OK    Fix: 

- **`storeTooltip`**
  - EN: Save the current grid as a new template
  - IT: Salva la griglia attuale come nuovo modello
  - [ ] OK    Fix: 

- **`updateTooltip`**
  - EN: Overwrite the selected template with the current grid
  - IT: Sovrascrive il modello selezionato con la griglia attuale
  - [ ] OK    Fix: 

## `systemConfig.binauralSofa`

- **`noProject`**
  - EN: Open a project first to import SOFA files
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `systemConfig.channelList`

- **`deleteConfirm`**
  - EN: Remove
  - IT: Rimuovi
  - [ ] OK    Fix: 

- **`deleteMessage`**
  - EN: Remove input channel {number}? Its settings are discarded. On a fresh session the remaining channels renumber to follow the display order; once the session is in use its number is retired as a gap and the others keep theirs, so the patch, snapshots, QLab cues and DAW plug-in mappings stay valid.
  - IT: Rimuovere il canale d’ingresso {number}? Le sue impostazioni vengono scartate. In una sessione nuova gli altri canali vengono rinumerati secondo l’ordine di visualizzazione; appena la sessione è in uso il suo numero resta ritirato come vuoto e gli altri mantengono i propri, quindi patch, snapshot, cue QLab e mappature DAW restano validi.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Input Channel
  - IT: Rimuovi canale d’ingresso
  - [ ] OK    Fix: 

- **`dragHint`**
  - EN: Drag a channel to change the order.
  - IT: Trascina un canale per cambiare l’ordine.
  - [ ] OK    Fix: 

- **`dragHintFresh`**
  - EN: Fresh session: this order becomes the channel numbering, and the patch is laid out to match it. Arrange stereo and mono channels now, before anything is saved or patched.
  - IT: Sessione nuova: quest'ordine diventa la numerazione dei canali e il patch viene disposto di conseguenza. Sistemate ora i canali stereo e mono, prima di salvare o patchare qualsiasi cosa.
  - [ ] OK    Fix: 

- **`dragHintInUse`**
  - EN: Session in use: numbers are permanent. Reordering changes only what you see — each channel keeps its hardware inputs, and snapshots, cues and remotes keep pointing at the same channel. The patch matrix will no longer read as a straight diagonal.
  - IT: Sessione in uso: i numeri sono permanenti. Riordinare cambia solo la visualizzazione — ogni canale mantiene i suoi ingressi hardware, e snapshot, cue e remoti continuano a puntare allo stesso canale. La matrice di patch non si leggerà più come una diagonale.
  - [ ] OK    Fix: 

- **`fromFile`**
  - EN: From file...
  - IT: Da file...
  - [ ] OK    Fix: 

- **`fromFileHelp`**
  - EN: Adopt the channel numbers or order from a saved system or input config, without loading anything else.
  - IT: Adottare i numeri o l'ordine dei canali da una config di sistema o degli ingressi salvata, senza caricare altro.
  - [ ] OK    Fix: 

- **`fromFileTitle`**
  - EN: Take the channel list from a saved config
  - IT: Prendere la lista dei canali da una config salvata
  - [ ] OK    Fix: 

- **`mono`**
  - EN: Mono
  - IT: Mono
  - [ ] OK    Fix: 

- **`status`**
  - EN: {mono} mono + {stereo} stereo
  - IT: {mono} mono + {stereo} stereo
  - [ ] OK    Fix: 

- **`stereo`**
  - EN: Stereo
  - IT: Stereo
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Input Channels
  - IT: Organizza canali d’ingresso
  - [ ] OK    Fix: 

## `systemConfig.dialogs`

- **`channelIdentity.alreadyMatches`**
  - EN: The channel list already matches {file}.
  - IT: La lista dei canali corrisponde già a {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.cancelled`**
  - EN: Load cancelled: channel list not reconciled.
  - IT: Caricamento annullato: lista dei canali non riconciliata.
  - [ ] OK    Fix: 

- **`channelIdentity.conflictOnly`**
  - EN: The lists conflict, so nothing can be adopted safely. Loading this file would do the following:
  - IT: Le liste sono in conflitto, nulla può essere adottato in sicurezza. Caricare questo file farebbe quanto segue:
  - [ ] OK    Fix: 

- **`channelIdentity.fixFailed`**
  - EN: Could not reconcile the channel list: {error}
  - IT: Impossibile riconciliare la lista dei canali: {error}
  - [ ] OK    Fix: 

- **`channelIdentity.fixed`**
  - EN: Channel list now matches {file}.
  - IT: La lista dei canali ora corrisponde a {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.intro`**
  - EN: {file} describes a different channel list than this session.
  - IT: {file} descrive una lista di canali diversa da questa sessione.
  - [ ] OK    Fix: 

- **`channelIdentity.lineAdded`**
  - EN:   #{number} ({type}) is created with default settings
  - IT:   #{number} ({type}) viene creato con impostazioni predefinite
  - [ ] OK    Fix: 

- **`channelIdentity.lineAddedFromFile`**
  - EN:   #{number} ({type}) comes back with the settings of the file
  - IT:   #{number} ({type}) torna con le impostazioni del file
  - [ ] OK    Fix: 

- **`channelIdentity.lineMore`**
  - EN:   ... and {n} more
  - IT:   ... e altri {n}
  - [ ] OK    Fix: 

- **`channelIdentity.linePatch`**
  - EN:   {channel}: saved on hardware input(s) {file}, now on {live}
  - IT:   {channel}: salvato sull'ingresso {file}, ora su {live}
  - [ ] OK    Fix: 

- **`channelIdentity.lineRemoved`**
  - EN:   {channel} is removed with its settings
  - IT:   {channel} viene rimosso con le sue impostazioni
  - [ ] OK    Fix: 

- **`channelIdentity.lineRetyped`**
  - EN:   {channel} becomes {newType} and keeps its current settings
  - IT:   {channel} diventa {newType} e mantiene le impostazioni attuali
  - [ ] OK    Fix: 

- **`channelIdentity.lineRowsCross`**
  - EN:   hardware inputs stay with their row position, so every moved channel gets another channel's inputs
  - IT:   gli ingressi hardware restano alla loro posizione di riga, quindi ogni canale spostato riceve gli ingressi di un altro
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnyway`**
  - EN: Load anyway applies the file's list by channel NUMBER:
  - IT: Carica comunque applica la lista del file per NUMERO di canale:
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnywayButton`**
  - EN: Load anyway
  - IT: Carica comunque
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentity`**
  - EN: {file} was saved by an older version and carries only a channel count ({count}); this session has {liveCount}. The current channel list is kept and the file's hardware patch is applied by row position; {delta}.
  - IT: {file} è stato salvato da una versione precedente e contiene solo un numero di canali ({count}); questa sessione ne ha {liveCount}. La lista attuale viene mantenuta e il patch del file applicato per posizione di riga; {delta}.
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityAppend`**
  - EN: {n} mono channel(s) are appended
  - IT: vengono aggiunti {n} canali mono
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityKeep`**
  - EN: no channel is added or removed
  - IT: nessun canale viene aggiunto o rimosso
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityRemove`**
  - EN: the {n} highest-numbered channel(s) are removed: {channels}
  - IT: i {n} canali con i numeri più alti vengono rimossi: {channels}
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityShort`**
  - EN: {file} carries no channel list to adopt (saved by an older version).
  - IT: {file} non contiene una lista di canali da adottare (versione precedente).
  - [ ] OK    Fix: 

- **`channelIdentity.notAConfig`**
  - EN: {file} is not a system or input config file.
  - IT: {file} non è un file di config di sistema o degli ingressi.
  - [ ] OK    Fix: 

- **`channelIdentity.notUndoable`**
  - EN: None of this can be undone, and it clears the undo history of every tab.
  - IT: Niente di tutto ciò è annullabile, e la cronologia di annullamento di tutte le schede viene cancellata.
  - [ ] OK    Fix: 

- **`channelIdentity.pairAdvice`**
  - EN: This happens when one of the two was stored on its own. Load anyway, check the channels, then store the complete config to bring the two back in step. Do not store before the show is loaded: that would replace it.
  - IT: Succede quando uno dei due è stato salvato da solo. Scegliete «Carica comunque», controllate i canali, poi salvate la configurazione completa per riallinearli. Non salvate prima di aver caricato lo spettacolo: lo sostituirebbe.
  - [ ] OK    Fix: 

- **`channelIdentity.pairLine`**
  - EN:   {channel} becomes #{newNumber}
  - IT:   {channel} diventa #{newNumber}
  - [ ] OK    Fix: 

- **`channelIdentity.pairMismatch`**
  - EN: system.xml and inputs.xml in this project disagree about the channel list. system.xml decides the numbers, types and hardware patch; inputs.xml then decides settings, types and order:
  - IT: system.xml e inputs.xml di questo progetto non concordano sulla lista dei canali. system.xml decide numeri, tipi e patch; inputs.xml decide poi impostazioni, tipi e ordine:
  - [ ] OK    Fix: 

- **`channelIdentity.patchOnly`**
  - EN: Same channel list, but it was saved under a different patching:
  - IT: Stessa lista di canali, ma salvata con un altro patch:
  - [ ] OK    Fix: 

- **`channelIdentity.proceed`**
  - EN: Proceed
  - IT: Procedi
  - [ ] OK    Fix: 

- **`channelIdentity.rearrangeFirst`**
  - EN: Rearrange first
  - IT: Riordinare prima
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOffer`**
  - EN: The arrangement matches position by position — the same mono and stereo channels in the same places — but the channel numbers differ.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs, and is renumbered to the file's number for that position:
  - IT: La disposizione corrisponde posizione per posizione — gli stessi canali mono e stereo negli stessi posti — ma i numeri differiscono.\n\nPrendere i numeri del file: ogni canale mantiene posto, impostazioni e ingressi hardware, e riceve il numero del file per quella posizione:
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOfferHw`**
  - EN: Matched by hardware input, these channels appear to be the same ones under different numbers.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs; only its number changes, so snapshots, cues and OSC that use the file's numbers reach the right channels:
  - IT: In base agli ingressi hardware, questi canali sembrano gli stessi con numeri diversi.\n\nPrendere i numeri del file: ogni canale mantiene posto, impostazioni e ingressi hardware; cambia solo il numero, così snapshot, cue e OSC che usano i numeri del file raggiungono i canali giusti:
  - [ ] OK    Fix: 

- **`channelIdentity.reorderOffer`**
  - EN: The same channels are in a different order.\n\nRearrange first: the channels are moved to the file's order and keep their numbers, settings and hardware inputs.
  - IT: Gli stessi canali in un ordine diverso.\n\nRiordinare prima: i canali vengono messi nell'ordine del file e mantengono numeri, impostazioni e ingressi hardware.
  - [ ] OK    Fix: 

- **`channelIdentity.stillDiffers`**
  - EN: The channel list still differs from {file} after reconciling; load cancelled.
  - IT: La lista dei canali differisce ancora da {file} dopo la riconciliazione; caricamento annullato.
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbers`**
  - EN: Take the file's numbers
  - IT: Prendere i numeri del file
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbersHw`**
  - EN: Take the file's numbers (by hardware input)
  - IT: Prendere i numeri del file (per ingresso hardware)
  - [ ] OK    Fix: 

- **`channelIdentity.title`**
  - EN: Channel list differs from the file
  - IT: La lista dei canali differisce dal file
  - [ ] OK    Fix: 

- **`copyShowFiles.copy`**
  - EN: Copy them
  - IT: Copiarli
  - [ ] OK    Fix: 

- **`copyShowFiles.leave`**
  - EN: Leave them
  - IT: Lasciarli
  - [ ] OK    Fix: 

- **`copyShowFiles.message`**
  - EN: The show uses files that are kept in its project folder: impulse responses, samples, SOFA files and snapshots. The new folder has none of them.\n\n{count} files, {size}, in:\n{from}\n\nLeft behind, the convolution reverb goes silent as soon as the folder is changed, and samples and snapshots are not found.
  - IT: Lo spettacolo usa file che si trovano nella sua cartella del progetto: risposte all'impulso, campioni, file SOFA e snapshot. La nuova cartella non ne ha nessuno.\n\n{count} file, {size}, in:\n{from}\n\nSenza di essi il riverbero a convoluzione diventa muto appena si cambia cartella, e i campioni e gli snapshot non si trovano.
  - [ ] OK    Fix: 

- **`copyShowFiles.title`**
  - EN: Copy the show's files too?
  - IT: Copiare anche i file dello spettacolo?
  - [ ] OK    Fix: 

- **`exportSystemConfig`**
  - EN: Export System Configuration
  - IT: Esporta Configurazione Sistema
  - [ ] OK    Fix: 

- **`importSystemConfig`**
  - EN: Import System Configuration
  - IT: Importa Configurazione Sistema
  - [ ] OK    Fix: 

- **`reduce`**
  - EN: Reduce
  - IT: Riduci
  - [ ] OK    Fix: 

- **`reduceEffectChannels.message`**
  - EN: Reducing from {current} to {new} effects channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - IT: Riducendo da {current} a {new} canali effetti verranno rimosse le impostazioni per i canali {channels}.\n\nQuesta operazione non può essere annullata.
  - [ ] OK    Fix: 

- **`reduceEffectChannels.title`**
  - EN: Reduce Effects Channels?
  - IT: Ridurre i Canali Effetti?
  - [ ] OK    Fix: 

- **`reduceInputChannels.messageList`**
  - EN: The last channel(s) of that type in the display order will be removed, with their settings:\n\n{rows}\n\nOnce the session is in use their numbers are retired and the remaining channels keep theirs, so the patch, snapshots and cues stay valid.\n\nThis cannot be undone, and it clears the undo history of every tab.
  - IT: Verranno rimossi gli ultimi canali di quel tipo nell'ordine di visualizzazione, con le loro impostazioni:\n\n{rows}\n\nUna volta che la sessione è in uso, i loro numeri vengono ritirati e gli altri canali mantengono i propri, così patch, snapshot e cue restano validi.\n\nNon si può annullare e cancella la cronologia di annullamento di tutte le schede.
  - [ ] OK    Fix: 

- **`reduceInputChannels.row`**
  - EN:   {channel}
  - IT:   {channel}
  - [ ] OK    Fix: 

- **`reduceInputChannels.title`**
  - EN: Reduce Input Channels?
  - IT: Ridurre i Input Channels?
  - [ ] OK    Fix: 

- **`reduceOutputChannels.message`**
  - EN: Reducing from {current} to {new} output channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - IT: Riducendo da {current} a {new} canali di uscita verranno rimosse le impostazioni per i canali {channels}.\n\nQuesta operazione non può essere annullata.
  - [ ] OK    Fix: 

- **`reduceOutputChannels.title`**
  - EN: Reduce Output Channels?
  - IT: Ridurre i Output Channels?
  - [ ] OK    Fix: 

- **`reduceReverbChannels.message`**
  - EN: Reducing from {current} to {new} reverb channels will remove settings for channels {start} to {end}.\n\nThis cannot be undone.
  - IT: Riducendo da {current} a {new} canali di riverbero verranno rimosse le impostazioni per i canali da {start} a {end}.\n\nQuesta operazione non può essere annullata.
  - [ ] OK    Fix: 

- **`reduceReverbChannels.title`**
  - EN: Reduce Reverb Channels?
  - IT: Ridurre i Reverb Channels?
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - IT: Seleziona Cartella Progetto
  - [ ] OK    Fix: 

- **`storeOverUnopened.message`**
  - EN: This folder holds a show that has not been opened since the app was started:\n{folder}\n\nStoring now replaces it with what is on the screen. To work on that show, cancel and use Reload Complete Configuration first.\n\nThe files that are replaced are kept in the folder's backups.
  - IT: Questa cartella contiene uno spettacolo che non è stato aperto da quando l'app è stata avviata:\n{folder}\n\nSalvare ora lo sostituisce con quello che è sullo schermo. Per lavorare su quello spettacolo, annullate e usate prima Reload Complete Configuration.\n\nI file sostituiti restano nei backup della cartella.
  - [ ] OK    Fix: 

- **`storeOverUnopened.replace`**
  - EN: Replace it
  - IT: Sostituirlo
  - [ ] OK    Fix: 

- **`storeOverUnopened.title`**
  - EN: Replace the show in this folder?
  - IT: Sostituire lo spettacolo in questa cartella?
  - [ ] OK    Fix: 

## `systemConfig.effectList`

- **`deleteMessage`**
  - EN: Remove effects channel {number} ({name})? Its chain, its settings and the sends into it and from it are discarded. The other channels keep theirs, and once the session is in use also their numbers.
  - IT: Rimuovere il canale effetti {number} ({name})? La sua catena, le sue impostazioni e le mandate in entrata e in uscita vengono scartate. Gli altri canali mantengono le loro e, appena la sessione è in uso, anche i loro numeri.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Effects Channel
  - IT: Rimuovi canale effetti
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag effects channels to change their order; select several to move them together. Fresh session: the numbers follow this order. Sends and mutes always stay with their channel.
  - IT: Trascina i canali effetti per cambiarne l’ordine; selezionane più di uno per spostarli insieme. Sessione nuova: i numeri seguono quest’ordine. Le mandate e i mute restano sempre con il loro canale.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag effects channels to change their order; select several to move them together. Session in use: numbers are permanent, and a new channel gets the next free one wherever you put it. Each channel keeps its chain, its mutes and the sends into it and from it, and snapshots, cues and remotes keep pointing at it.
  - IT: Trascina i canali effetti per cambiarne l’ordine; selezionane più di uno per spostarli insieme. Sessione in uso: i numeri sono permanenti e un nuovo canale prende il primo libero ovunque lo metti. Ogni canale mantiene la sua catena, i suoi mute e le mandate in entrata e in uscita, e snapshot, cue e remoti continuano a puntare a esso.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} effects channels
  - IT: {count} canali effetti
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Effects Channels
  - IT: Organizza canali effetti
  - [ ] OK    Fix: 

## `systemConfig.help`

- **`algorithm`**
  - EN: Select the rendering algorithm from the menu.
  - IT: Seleziona l'algoritmo di rendering dal menu.
  - [ ] OK    Fix: 

- **`audioPatch`**
  - EN: Opens the Audio Interface and Patching Window.
  - IT: Apre la finestra dell'interfaccia audio e routing.
  - [ ] OK    Fix: 

- **`binauralAdvanced`**
  - EN: Open the listener geometry panel: lateral offset, ear height, head radius, listener angle, and manual head orientation (used when no tracker is active).
  - IT: Apre il pannello della geometria dell'ascoltatore: scostamento laterale, altezza delle orecchie, raggio della testa, angolo dell'ascoltatore e orientamento manuale della testa (usato quando nessun tracker è attivo).
  - [ ] OK    Fix: 

- **`binauralAdvancedClose`**
  - EN: Close the listener geometry panel.
  - IT: Chiude il pannello della geometria dell'ascoltatore.
  - [ ] OK    Fix: 

- **`binauralAngle`**
  - EN: Where the listener SITS on a circle around the stage origin (degrees, 0 = the audience side, straight in front of the stage). They always face the origin, so this does not turn the head — it walks the listener around the room, changing the distance to every source. To turn the head, use Head Yaw (or Orientation Y/P/R in the Listener Geometry panel). Yaw is measured from this seat, so changing Orbit also re-aims a head tracker’s zero.
  - IT: Rotazione orizzontale del punto di vista dell'ascoltatore binaurale (gradi, 0 = rivolto al palco).
  - [ ] OK    Fix: 

- **`binauralAtten`**
  - EN: Overall level offset for binaural output (dB).
  - IT: Offset di livello globale per l'uscita binaurale (dB).
  - [ ] OK    Fix: 

- **`binauralAttitude`**
  - EN: Live head attitude from the active tracker (yaw, pitch, roll in degrees). Shows 'no face tracked' while the webcam does not see you.
  - IT: Assetto in tempo reale della testa dal tracker attivo (yaw, pitch, roll in gradi). Mostra 'no face tracked' finché la webcam non vi vede.
  - [ ] OK    Fix: 

- **`binauralDelay`**
  - EN: Additional delay for binaural output (milliseconds).
  - IT: Ritardo aggiuntivo per l'uscita binaurale (millisecondi).
  - [ ] OK    Fix: 

- **`binauralDistance`**
  - EN: Distance of binaural listener from stage origin (meters).
  - IT: Distanza dell'ascoltatore binaurale dall'origine del palco (metri).
  - [ ] OK    Fix: 

- **`binauralEnable`**
  - EN: Enable or disable the binaural renderer processing.
  - IT: Attivare o disattivare l'elaborazione del renderer binaurale.
  - [ ] OK    Fix: 

- **`binauralHeadRadius`**
  - EN: Head radius for the structural HRTF model (centimeters). Larger heads produce larger interaural time differences.
  - IT: Raggio della testa per il modello HRTF strutturale (centimetri). Teste più grandi producono differenze interaurali di tempo maggiori.
  - [ ] OK    Fix: 

- **`binauralHeight`**
  - EN: Ear height of the binaural listener (meters). HRTF modes only.
  - IT: Altezza delle orecchie dell'ascoltatore binaurale (metri). Solo modalità HRTF.
  - [ ] OK    Fix: 

- **`binauralListenerX`**
  - EN: Sideways offset of the binaural listener from the seat Orbit and Distance place them at (meters, positive = to the listener’s right). HRTF modes only.
  - IT: Scostamento laterale dell'ascoltatore binaurale rispetto alla posizione determinata da Orbita e Distanza (metri, positivo = verso la destra dell'ascoltatore). Solo modalità HRTF.
  - [ ] OK    Fix: 

- **`binauralMode`**
  - EN: Binaural rendering algorithm: ORTF (legacy) virtual microphone pair, Structural HRTF (parametric head model), or SOFA file (measured HRTFs).
  - IT: Algoritmo di rendering binaurale: ORTF (legacy) con coppia di microfoni virtuali, HRTF strutturale (modello parametrico della testa) o file SOFA (HRTF misurate).
  - [ ] OK    Fix: 

- **`binauralOrientation`**
  - EN: Manual head orientation offsets from facing the origin: yaw, pitch, roll (degrees). These turn the head on the spot — unlike Orbit, which moves the seat. Ignored while a head tracker is active.
  - IT: Scostamenti manuali dell'orientamento della testa rispetto alla direzione verso l'origine: yaw, pitch, roll (gradi). Ruotano la testa sul posto — a differenza di Orbita, che sposta la posizione di ascolto. Ignorati mentre un head tracker è attivo.
  - [ ] OK    Fix: 

- **`binauralOutput`**
  - EN: Select output channel pair for binaural monitoring. Off disables binaural output.
  - IT: Selezionare la coppia di canali di uscita per il monitoraggio binaurale. Off disattiva l'uscita binaurale.
  - [ ] OK    Fix: 

- **`binauralSetZero`**
  - EN: Look at the stage center, then click to calibrate the head tracker's zero orientation. Webcam tracking takes a moment to start after selecting it.
  - IT: Guardare il centro del palco, poi cliccare per calibrare l'orientamento zero dell'head tracker. Il tracking via webcam richiede qualche istante per avviarsi dopo la selezione.
  - [ ] OK    Fix: 

- **`binauralSofa`**
  - EN: HRTF set for the SOFA render mode: the built-in SADIE II KU100 or a custom SOFA file stored in the project's sofa folder.
  - IT: Set di HRTF per la modalità di rendering SOFA: il SADIE II KU100 integrato o un file SOFA personalizzato nella cartella sofa del progetto.
  - [ ] OK    Fix: 

- **`binauralTracker`**
  - EN: Head orientation source: manual (yaw/pitch/roll controls) or a connected head tracker. Tracker attitude bypasses parameter damping for immediate response.
  - IT: Sorgente dell'orientamento della testa: manuale (controlli yaw/pitch/roll) o un head tracker collegato. L'assetto dal tracker aggira lo smorzamento dei parametri per una risposta immediata.
  - [ ] OK    Fix: 

- **`binauralYaw`**
  - EN: Turns the listener’s head on the spot, without moving the seat (degrees, 0 = facing the stage origin, positive = turning right). Mirrors the live tracked yaw and is locked while a head tracker is active. HRTF modes only.
  - IT: Ruota la testa dell'ascoltatore sul posto, senza spostare la posizione di ascolto (gradi, 0 = rivolto verso l'origine del palco, positivo = rotazione a destra). Riflette lo yaw rilevato dal tracker ed è bloccato mentre un head tracker è attivo. Solo modalità HRTF.
  - [ ] OK    Fix: 

- **`clearSolo`**
  - EN: Clear all input solo states.
  - IT: Cancella tutti gli stati di solo degli ingressi.
  - [ ] OK    Fix: 

- **`colorScheme`**
  - EN: Select the color scheme: Default (dark gray), Black (pure black for OLED displays), or Light (daytime use).
  - IT: Seleziona lo schema colori: Predefinito (grigio scuro), Nero (nero puro per display OLED) o Chiaro (uso diurno).
  - [ ] OK    Fix: 

- **`copySystemInfo`**
  - EN: Copy detailed system information to the clipboard for support requests.
  - IT: Copia informazioni di sistema dettagliate negli appunti per le richieste di supporto.
  - [ ] OK    Fix: 

- **`diagnosticsToggle`**
  - EN: Long-press to show or hide the diagnostic tools (export logs, open log folder, copy system info, report issue).
  - IT: Pressione lunga per mostrare o nascondere gli strumenti di diagnostica (esporta log, apri cartella log, copia info di sistema, segnala problema).
  - [ ] OK    Fix: 

- **`dialsAndButtons`**
  - EN: Select the hardware controller for dials and buttons: Stream Deck+.
  - IT: Selezionare il controller hardware per manopole e tasti: Stream Deck+.
  - [ ] OK    Fix: 

- **`domeElevation`**
  - EN: Dome elevation angle: 180 = hemisphere, 360 = full sphere.
  - IT: Angolo di elevazione della cupola: 180 = semisfera, 360 = sfera completa.
  - [ ] OK    Fix: 

- **`editChannels`**
  - EN: Arrange the input channels: drag to interleave mono and stereo channels in any order, or remove a specific channel. On a fresh session the numbers follow the display order; they become permanent once the session is in use — a project loaded, the Inputs or Map tab opened, the patch window opened, a snapshot stored, or external control connected. From then on a channel keeps its number wherever you drag it and a removed number is retired as a gap, so the patch, snapshots, QLab cues and DAW plug-in mappings never break. Locked when DSP is running.
  - IT: Organizza i canali d’ingresso: trascina per alternare mono e stereo in qualsiasi ordine, o rimuovi un canale specifico. In una sessione nuova i numeri seguono l’ordine di visualizzazione; diventano permanenti appena la sessione è in uso — un progetto caricato, la scheda Inputs o Map aperta, la finestra di patch aperta, uno snapshot salvato o un controllo esterno collegato. Da quel momento un canale mantiene il suo numero ovunque lo trascini e un numero rimosso resta ritirato come vuoto — patch, snapshot, cue QLab e mappature del plug-in DAW non si rompono mai. Bloccato mentre il DSP è in funzione.
  - [ ] OK    Fix: 

- **`editEffects`**
  - EN: Arrange the effects channels: drag to change their order, add one anywhere in the list, or remove a specific one. Sends and mutes stay with each channel. Locked when DSP is running.
  - IT: Organizza i canali effetti: trascina per cambiarne l’ordine, aggiungine uno in qualsiasi punto della lista o rimuovine uno preciso. Le mandate e i mute restano con ogni canale. Bloccato quando il DSP è in funzione.
  - [ ] OK    Fix: 

- **`editOutputs`**
  - EN: Arrange the outputs: drag to change their order, add one anywhere in the list, or remove a specific one. Mutes and the hardware patch stay with each speaker. Locked when DSP is running.
  - IT: Organizza le uscite: trascina per cambiarne l’ordine, aggiungine una in qualsiasi punto della lista o rimuovine una precisa. I mute e il patch hardware restano con ogni diffusore. Bloccato quando il DSP è in funzione.
  - [ ] OK    Fix: 

- **`exportLogs`**
  - EN: Export diagnostic logs to a zip file for debugging or support.
  - IT: Esporta i log di diagnostica in un file zip per il debug o il supporto.
  - [ ] OK    Fix: 

- **`exportSystem`**
  - EN: Export System Configuration to file (with file explorer window).
  - IT: Esporta la configurazione di sistema su file (con finestra esplora file).
  - [ ] OK    Fix: 

- **`gpuPipelineDepth`**
  - EN: GPU pipeline depth in audio blocks. Adds depth x buffer/sample-rate of constant latency (pre-subtracted from WFS delays) and absorbs GPU stalls of the same length: deeper = immune to desktop/UI hiccups, shallower = lower latency. Applies live. Default 4.
  - IT: Profondità della pipeline GPU in blocchi audio. Aggiunge depth x buffer/frequenza di campionamento di latenza costante (pre-sottratta dai ritardi WFS) e assorbe gli stalli della GPU della stessa durata: più profonda = immune agli scatti del desktop/interfaccia, meno profonda = latenza inferiore. Si applica in tempo reale. Predefinito 4.
  - [ ] OK    Fix: 

- **`haasEffect`**
  - EN: Hass Effect to apply to the system. Will take into account the Latency Compensations (System, Input and Output).
  - IT: Effetto Haas da applicare al sistema. Terrà conto delle compensazioni di latenza (Sistema, Ingresso e Uscita).
  - [ ] OK    Fix: 

- **`importSystem`**
  - EN: Import System Configuration from file (with file explorer window).
  - IT: Importa la configurazione di sistema da file (con finestra esplora file).
  - [ ] OK    Fix: 

- **`inputChannels`**
  - EN: Number of mono input channels. Raising the count appends channels after the last one; lowering it removes the highest-numbered mono channels. Locked when DSP is running.
  - IT: Numero di ingressi mono. Aumentare aggiunge canali dopo l’ultimo; ridurre rimuove i canali mono con i numeri più alti. Bloccato mentre il DSP è in funzione.
  - [ ] OK    Fix: 

- **`language`**
  - EN: Select the user interface language. Changes take full effect after restarting the application.
  - IT: Seleziona la lingua dell'interfaccia utente. Le modifiche avranno pieno effetto dopo il riavvio dell'applicazione.
  - [ ] OK    Fix: 

- **`levelMeter`**
  - EN: Opens the Level Meter Window.
  - IT: Apre la finestra degli indicatori di livello.
  - [ ] OK    Fix: 

- **`lightpadSetup`**
  - EN: Display the connected Roli Lightpads and allow for splitting them in 4 smaller pads.
  - IT: Visualizzare i Roli Lightpad collegati e consentire di dividerli in 4 pad più piccoli.
  - [ ] OK    Fix: 

- **`masterLevel`**
  - EN: Master Level (affects all outputs).
  - IT: Master Level (influisce su tutte le uscite).
  - [ ] OK    Fix: 

- **`openLogFolder`**
  - EN: Open the application's log folder in the system file explorer.
  - IT: Apri la cartella dei log dell'applicazione nell'esploratore di file di sistema.
  - [ ] OK    Fix: 

- **`originCenter`**
  - EN: Set origin to center of stage volume. Typical for Spherical Dome setups.
  - IT: Imposta l'origine al centro del volume del palco. Tipico per configurazioni a Cupola Sferica.
  - [ ] OK    Fix: 

- **`originCenterGround`**
  - EN: Set origin to center of stage at ground level. Typical for Surround or Cylindrical setups.
  - IT: Imposta l'origine al centro del palco a livello del suolo. Tipico per configurazioni Surround o Cilindriche.
  - [ ] OK    Fix: 

- **`originDepth`**
  - EN: Origin Y offset from stage center (0 = centered, negative = front/downstage).
  - IT: Offset Y dell'origine dal centro del palco (0 = centrato, negativo = fronte/proscenio).
  - [ ] OK    Fix: 

- **`originDismissInputs`**
  - EN: Long press to dismiss and keep current input positions.
  - IT: Pressione prolungata per ignorare e mantenere le posizioni attuali degli ingressi.
  - [ ] OK    Fix: 

- **`originDismissOutputs`**
  - EN: Long press to dismiss and keep current output positions.
  - IT: Pressione prolungata per ignorare e mantenere le posizioni attuali delle uscite.
  - [ ] OK    Fix: 

- **`originDismissReverbs`**
  - EN: Long press to dismiss and keep current reverb positions.
  - IT: Pressione prolungata per ignorare e mantenere le posizioni attuali dei riverb.
  - [ ] OK    Fix: 

- **`originFront`**
  - EN: Set origin to front center of stage. Typical for frontal stages.
  - IT: Imposta l'origine al centro anteriore del palco. Tipico per palchi frontali.
  - [ ] OK    Fix: 

- **`originHeight`**
  - EN: Origin Z offset from floor (0 = floor level, positive = above floor).
  - IT: Offset Z dell'origine dal pavimento (0 = livello pavimento, positivo = sopra il pavimento).
  - [ ] OK    Fix: 

- **`originShiftInputs`**
  - EN: Long press to shift all input positions by the origin change.
  - IT: Pressione prolungata per spostare tutte le posizioni degli ingressi in base al cambio di origine.
  - [ ] OK    Fix: 

- **`originShiftOutputs`**
  - EN: Long press to shift all output positions by the origin change.
  - IT: Pressione prolungata per spostare tutte le posizioni delle uscite in base al cambio di origine.
  - [ ] OK    Fix: 

- **`originShiftReverbs`**
  - EN: Long press to shift all reverb positions by the origin change.
  - IT: Pressione prolungata per spostare tutte le posizioni dei riverb in base al cambio di origine.
  - [ ] OK    Fix: 

- **`originWidth`**
  - EN: Origin X offset from stage center (0 = centered, negative = left).
  - IT: Offset X dell'origine dal centro del palco (0 = centrato, negativo = sinistra).
  - [ ] OK    Fix: 

- **`outputChannels`**
  - EN: Number of Output Channels.
  - IT: Numero di Output Channels.
  - [ ] OK    Fix: 

- **`positionControl`**
  - EN: Select the hardware controller for position control: Space Mouse, Joystick, or Game Pad. With a Space Mouse, holding Shift on a stereo input turns twist into the stereo axis and push/pull into the stereo width.
  - IT: Selezionare il controller hardware per il controllo di posizione: Space Mouse, Joystick o gamepad. Con uno Space Mouse, tenere premuto Shift su un ingresso stereo trasforma la torsione nell'asse stereo e spingere/tirare nella larghezza stereo.
  - [ ] OK    Fix: 

- **`processing`**
  - EN: Lock all I/O parameters and start the DSP. Long press to stop the DSP.
  - IT: Blocca tutti i parametri I/O e avvia il DSP. Tenere premuto per fermare il DSP.
  - [ ] OK    Fix: 

- **`quickLongPress`**
  - EN: Long press duration. Instead of confirmation windows this software uses long presses.
  - IT: Durata della pressione lunga. Invece di finestre di conferma, questo software usa pressioni lunghe.
  - [ ] OK    Fix: 

- **`reloadComplete`**
  - EN: Reload Complete Configuration from files.
  - IT: Ricarica la configurazione completa dai file.
  - [ ] OK    Fix: 

- **`reloadCompleteBackup`**
  - EN: Reload Complete Configuration from backup files.
  - IT: Ricarica la configurazione completa dai file di backup.
  - [ ] OK    Fix: 

- **`reloadSystem`**
  - EN: Reload System Configuration from file.
  - IT: Ricarica la configurazione di sistema dal file.
  - [ ] OK    Fix: 

- **`reloadSystemBackup`**
  - EN: Reload System Configuration from backup file.
  - IT: Ricarica la configurazione di sistema dal file di backup.
  - [ ] OK    Fix: 

- **`remoteSetup`**
  - EN: Select the number of pads in the Remote's XY Pads tab.
  - IT: Selezionare il numero di pad nella scheda XY Pads del Remote.
  - [ ] OK    Fix: 

- **`reportIssue`**
  - EN: Open the WFS-DIY GitHub issues page in your default browser.
  - IT: Apri la pagina degli issue GitHub di WFS-DIY nel browser predefinito.
  - [ ] OK    Fix: 

- **`reverbChannels`**
  - EN: Number of Reverb Channels.
  - IT: Numero di Reverb Channels.
  - [ ] OK    Fix: 

- **`sampler`**
  - EN: Enable or disable the Sampler feature for input channels.
  - IT: Attivare o disattivare la funzione Sampler per i canali di ingresso. Selezionare il controller: Lightpad o Telecomando.
  - [ ] OK    Fix: 

- **`screenReader`**
  - EN: Enable or disable screen reader announcements. When enabled, parameter names and values are announced on hover, and help text is read after a few seconds.
  - IT: Attiva o disattiva gli annunci del lettore di schermo. Quando attivo, i nomi e i valori dei parametri vengono annunciati al passaggio del mouse, e il testo di aiuto viene letto dopo alcuni secondi.
  - [ ] OK    Fix: 

- **`screenRendering`**
  - EN: Accelerated draws the windows on the graphics card. Compatible draws them on the CPU, so a video call that shares a single window (such as Zoom) shows them live, and opens menus inside the window. Compatible uses more CPU: go back to Accelerated for shows. Always Accelerated at launch.
  - IT: Accelerated disegna le finestre con la scheda grafica. Compatible le disegna con la CPU, così una videochiamata che condivide una sola finestra (come Zoom) le mostra dal vivo, e apre i menu dentro la finestra. Compatible usa più CPU: torna ad Accelerated per gli spettacoli. All'avvio è sempre Accelerated.
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select the Location of the Current Project Folder where to store files.
  - IT: Seleziona la posizione della cartella del progetto corrente dove memorizzare i file.
  - [ ] OK    Fix: 

- **`showLocation`**
  - EN: Location of the current show.
  - IT: Luogo dello spettacolo corrente.
  - [ ] OK    Fix: 

- **`showName`**
  - EN: Name of the current show.
  - IT: Nome dello spettacolo corrente.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - IT: Singolo: un ingresso alla volta. Multi: più ingressi simultaneamente.
  - [ ] OK    Fix: 

- **`speedOfSound`**
  - EN: Speed of Sound (related to the temperature).
  - IT: Speed of Sound (correlata alla temperatura).
  - [ ] OK    Fix: 

- **`stageDepth`**
  - EN: Depth of the stage in meters (Box shape only).
  - IT: Profondità del palco in metri (solo forma Scatola).
  - [ ] OK    Fix: 

- **`stageDiameter`**
  - EN: Diameter of the stage in meters (Cylinder and Dome shapes).
  - IT: Diametro del palco in metri (forme Cilindro e Cupola).
  - [ ] OK    Fix: 

- **`stageDismiss`**
  - EN: Long press to dismiss and keep current input positions.
  - IT: Pressione prolungata per ignorare e mantenere le posizioni attuali degli ingressi.
  - [ ] OK    Fix: 

- **`stageFit`**
  - EN: Long press to move outlier inputs back within the new stage bounds.
  - IT: Pressione prolungata per riportare gli ingressi fuori dai limiti all'interno delle nuove dimensioni del palco.
  - [ ] OK    Fix: 

- **`stageHeight`**
  - EN: Height of the stage in meters (Box and Cylinder shapes).
  - IT: Altezza del palco in metri (forme Scatola e Cilindro).
  - [ ] OK    Fix: 

- **`stageScale`**
  - EN: Long press to scale all input positions proportionally to the new stage dimensions.
  - IT: Pressione prolungata per scalare tutte le posizioni degli ingressi proporzionalmente alle nuove dimensioni del palco.
  - [ ] OK    Fix: 

- **`stageShape`**
  - EN: Select the shape of the stage (Box, Cylinder, or Dome).
  - IT: Seleziona la forma del palco (Scatola, Cilindro o Cupola).
  - [ ] OK    Fix: 

- **`stageWidth`**
  - EN: Width of the stage in meters (Box shape only).
  - IT: Larghezza del palco in metri (solo forma Scatola).
  - [ ] OK    Fix: 

- **`stereoInputChannels`**
  - EN: Number of stereo pair inputs. Each keeps one channel number and claims two hardware inputs (L and R) in the patch. Raising the count appends after the last channel; lowering it removes the highest-numbered stereo channels. Locked when DSP is running.
  - IT: Numero di ingressi stereo (coppie). Ogni coppia mantiene un solo numero di canale e occupa due ingressi hardware (L e R) nel patch. Aumentare aggiunge dopo l’ultimo canale; ridurre rimuove gli stereo con i numeri più alti. Bloccato mentre il DSP è in funzione.
  - [ ] OK    Fix: 

- **`storeComplete`**
  - EN: Store Complete Configuration to files (with backup).
  - IT: Memorizza la configurazione completa nei file (con backup).
  - [ ] OK    Fix: 

- **`storeSystem`**
  - EN: Store System Configuration to file (with backup).
  - IT: Memorizza la configurazione di sistema nel file (con backup).
  - [ ] OK    Fix: 

- **`systemLatency`**
  - EN: Total latency of the system (Mixing board & Computer) / Specific Input and Output Latency/Delay can be set in the respective Input and Output settings.
  - IT: Latenza totale del sistema (Mixer e Computer) / La latenza/ritardo specifico di ingresso e uscita può essere impostata nelle rispettive impostazioni.
  - [ ] OK    Fix: 

- **`temperature`**
  - EN: Temperature (gives the Speed of Sound).
  - IT: Temperatura (determina la Speed of Sound).
  - [ ] OK    Fix: 

- **`translationTier`**
  - EN: Choose how much of the interface is translated. 'Help & messages' keeps the controls in English and translates only the help text, messages and dialogs; 'Everything' translates the full interface including labels. Takes full effect after restarting.
  - IT: Scegli quanta parte dell'interfaccia viene tradotta. 'Help & messages' mantiene i controlli in inglese e traduce solo l'aiuto, i messaggi e le finestre di dialogo; 'Everything' traduce l'intera interfaccia, comprese le etichette. Ha pieno effetto dopo il riavvio.
  - [ ] OK    Fix: 

## `systemConfig.messages`

- **`configLoaded`**
  - EN: Complete configuration loaded.
  - IT: Configurazione completa caricata.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Configuration loaded from backup.
  - IT: Configurazione caricata dal backup.
  - [ ] OK    Fix: 

- **`configLoadedFromOlderBackup`**
  - EN: The newest backup cannot be read. Loaded the one of {time}.
  - IT: Il backup più recente non è leggibile. È stato caricato quello del {time}.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Complete configuration saved.
  - IT: Configurazione completa salvata.
  - [ ] OK    Fix: 

- **`copyingShowFiles`**
  - EN: Copying {count} files to the new folder. The show stays in the present one until they are there.
  - IT: Copia di {count} file nella nuova cartella. Lo spettacolo resta in quella attuale finché non ci sono.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - IT: Errore: {error}
  - [ ] OK    Fix: 

- **`languageChanged`**
  - EN: Language changed to: {language} (requires restart for full effect)
  - IT: Lingua cambiata in: {language} (richiede riavvio per effetto completo)
  - [ ] OK    Fix: 

- **`logDirNotFound`**
  - EN: Log directory not found
  - IT: Cartella dei log non trovata
  - [ ] OK    Fix: 

- **`logsExportFailed`**
  - EN: Failed to export logs
  - IT: Esportazione dei log fallita
  - [ ] OK    Fix: 

- **`logsExported`**
  - EN: Logs exported to {path}
  - IT: Log esportati in {path}
  - [ ] OK    Fix: 

- **`noBackupFilesFound`**
  - EN: No backup files found.
  - IT: Nessun file di backup trovato.
  - [ ] OK    Fix: 

- **`noRoomForShowFiles`**
  - EN: There is not enough room for the show's files there. The project folder is not changed.
  - IT: Non c'è abbastanza spazio per i file dello spettacolo. La cartella del progetto non è cambiata.
  - [ ] OK    Fix: 

- **`partialLoad`**
  - EN: Partial load: {error}
  - IT: Caricamento parziale: {error}
  - [ ] OK    Fix: 

- **`partialLoadFromBackup`**
  - EN: Partial load from backup: {error}
  - IT: Caricamento parziale dal backup: {error}
  - [ ] OK    Fix: 

- **`restartBody`**
  - EN: Please restart the application for the language change to take full effect.
  - IT: Riavviare l'applicazione affinché il cambio di lingua abbia pieno effetto.
  - [ ] OK    Fix: 

- **`restartTitle`**
  - EN: Restart Required
  - IT: Riavvio necessario
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder first.
  - IT: Seleziona prima una cartella progetto.
  - [ ] OK    Fix: 

- **`selectLogExportFolder`**
  - EN: Select destination for log export
  - IT: Seleziona la destinazione per l'esportazione dei log
  - [ ] OK    Fix: 

- **`showFilesCopied`**
  - EN: {count} files copied, and the project folder is changed. Store Complete Configuration writes the show into it.
  - IT: {count} file copiati, la cartella del progetto è cambiata. Store Complete Configuration vi scrive lo spettacolo.
  - [ ] OK    Fix: 

- **`showFilesNotCopied`**
  - EN: {count} files could not be copied, {file} among them. The project folder is not changed.
  - IT: Impossibile copiare {count} file, tra cui {file}. La cartella del progetto non è cambiata.
  - [ ] OK    Fix: 

- **`sofaNotUsable`**
  - EN: The SOFA file cannot be used, the headphones go on with the set they had. {status}
  - IT: Il file SOFA non è utilizzabile, la cuffia continua con il set che aveva. {status}
  - [ ] OK    Fix: 

- **`sofaShortened`**
  - EN: SOFA file loaded, shortened. {status}
  - IT: File SOFA caricato, accorciato. {status}
  - [ ] OK    Fix: 

- **`systemConfigExported`**
  - EN: System configuration exported.
  - IT: Configurazione di sistema esportata.
  - [ ] OK    Fix: 

- **`systemConfigFileNotFound`**
  - EN: System configuration file not found.
  - IT: File di configurazione di sistema non trovato.
  - [ ] OK    Fix: 

- **`systemConfigImported`**
  - EN: System configuration imported.
  - IT: Configurazione di sistema importata.
  - [ ] OK    Fix: 

- **`systemConfigLoaded`**
  - EN: System configuration loaded.
  - IT: Configurazione di sistema caricata.
  - [ ] OK    Fix: 

- **`systemConfigLoadedFromBackup`**
  - EN: System configuration loaded from backup.
  - IT: Configurazione di sistema caricata dal backup.
  - [ ] OK    Fix: 

- **`systemConfigSaved`**
  - EN: System configuration saved.
  - IT: Configurazione di sistema salvata.
  - [ ] OK    Fix: 

- **`systemConfigSavedWithoutList`**
  - EN: System configuration stored, without the channels added or deleted since the last store: Store Complete Configuration stores those.
  - IT: Configurazione di sistema salvata, senza i canali aggiunti o eliminati dall'ultimo salvataggio: li salva Store Complete Configuration.
  - [ ] OK    Fix: 

- **`systemInfoCopied`**
  - EN: System info copied to clipboard
  - IT: Informazioni di sistema copiate negli appunti
  - [ ] OK    Fix: 

- **`translationTierChanged`**
  - EN: Translation set to: {tier} (requires restart for full effect)
  - IT: Traduzione impostata su: {tier} (riavvio necessario per l'effetto completo)
  - [ ] OK    Fix: 

## `systemConfig.outputList`

- **`deleteMessage`**
  - EN: Remove output {number} ({name})? Its settings and its mutes are discarded. The other outputs keep their mutes and their hardware outputs, and once the session is in use also their numbers.
  - IT: Rimuovere l’uscita {number} ({name})? Le sue impostazioni e i suoi mute vengono scartati. Le altre uscite mantengono i loro mute e le loro uscite hardware e, appena la sessione è in uso, anche i loro numeri.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Output
  - IT: Rimuovi uscita
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag outputs to change their order; select several to move them together. Fresh session: the numbers follow this order. Mutes and hardware outputs always stay with their speaker.
  - IT: Trascina le uscite per cambiarne l’ordine; selezionane più di una per spostarle insieme. Sessione nuova: i numeri seguono quest’ordine. I mute e le uscite hardware restano sempre con il loro diffusore.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag outputs to change their order; select several to move them together. Session in use: numbers are permanent, and a new output gets the next free one wherever you put it. Each speaker keeps its mutes and its hardware output, and snapshots, cues and remotes keep pointing at it.
  - IT: Trascina le uscite per cambiarne l’ordine; selezionane più di una per spostarle insieme. Sessione in uso: i numeri sono permanenti e una nuova uscita prende il primo libero ovunque la metti. Ogni diffusore mantiene i suoi mute e la sua uscita hardware, e snapshot, cue e remoti continuano a puntare a esso.
  - [ ] OK    Fix: 

- **`hintOnOff`**
  - EN: The switch on a row turns that output off for the whole show, or back on. Off, it is silent and hidden, and keeps its number, its mutes and its array settings. On a selected row, the whole selection follows.
  - IT: Il pulsante di una riga disattiva quell’uscita per tutto lo spettacolo, o la riattiva. Disattivata, è muta e nascosta, e mantiene il suo numero, i suoi mute e le impostazioni del suo array. Su una riga selezionata, tutta la selezione la segue.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} outputs
  - IT: {count} uscite
  - [ ] OK    Fix: 

- **`statusOff`**
  - EN: {count} outputs, {off} switched off
  - IT: {count} uscite, {off} disattivate
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Outputs
  - IT: Organizza uscite
  - [ ] OK    Fix: 

## `systemImport`

- **`hint`**
  - EN: Each group becomes an output array, and each row in it one output. Untick what you do not need, drag rows to another place or group, double-click a name to change it.
  - IT: Ogni gruppo diventa un array di uscite e ogni sua riga un'uscita. Deselezionare ciò che non serve, trascinare le righe in un altro posto o gruppo, fare doppio clic su un nome per cambiarlo.
  - [ ] OK    Fix: 

- **`noFile`**
  - EN: No file is open.
  - IT: Nessun file aperto.
  - [ ] OK    Fix: 

- **`tiltHelp`**
  - EN: An output plays the sources behind it. Level suits arrays in front of a stage: with the tilt of a speaker that looks down, the front of the stage would be left out. As hung suits a dome, where the speakers look at one point from all around.
  - IT: Un'uscita riproduce le sorgenti che stanno dietro di essa. L'inclinazione nulla è adatta ai sistemi davanti a un palco: con quella di un altoparlante rivolto verso il basso, la parte anteriore del palco resterebbe esclusa. L'inclinazione reale è adatta a una cupola, dove gli altoparlanti puntano a uno stesso punto da ogni lato.
  - [ ] OK    Fix: 

- **`windowTitle`**
  - EN: Import a Speaker System
  - IT: Importa un sistema di altoparlanti
  - [ ] OK    Fix: 

## `systemImport.problems`

- **`cannotRead`**
  - EN: {file} could not be read.
  - IT: Impossibile leggere {file}.
  - [ ] OK    Fix: 

- **`damaged`**
  - EN: {file} is damaged or not complete.
  - IT: {file} è danneggiato o incompleto.
  - [ ] OK    Fix: 

- **`noSpeakers`**
  - EN: There are no speakers in {file}.
  - IT: Non ci sono altoparlanti in {file}.
  - [ ] OK    Fix: 

- **`notRecognised`**
  - EN: {file} is not a file of a system that can be imported. d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol) can.
  - IT: {file} non è un file di un sistema che si può importare. Si possono importare i progetti d&b ArrayCalc (.dbpr), i report L-Acoustics Soundvision (.pdf) e i preset Holophonix (.hol).
  - [ ] OK    Fix: 

- **`soundvision`**
  - EN: Soundvision projects are encrypted and cannot be read. Make a report of the project in Soundvision and open that PDF instead of {file}.
  - IT: I progetti Soundvision sono cifrati e non si possono leggere. Creare un report del progetto in Soundvision e aprire quel PDF al posto di {file}.
  - [ ] OK    Fix: 

## `systemImport.status`

- **`added`**
  - EN: {count} outputs will be added.
  - IT: Saranno aggiunte {count} uscite.
  - [ ] OK    Fix: 

- **`formats`**
  - EN: Opens d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol).
  - IT: Apre progetti d&b ArrayCalc (.dbpr), report L-Acoustics Soundvision (.pdf) e preset Holophonix (.hol).
  - [ ] OK    Fix: 

- **`notFed`**
  - EN: {count} are unticked because the DS100 does not feed them.
  - IT: {count} sono deselezionati perché il DS100 non li alimenta.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: Nothing is ticked.
  - IT: Non è selezionato nulla.
  - [ ] OK    Fix: 

- **`range`**
  - EN: {count} speakers, for outputs {first} to {last}: name, array, position, orientation and pitch will be replaced.
  - IT: {count} altoparlanti, per le uscite da {first} a {last}: nome, array, posizione, orientamento e inclinazione saranno sostituiti.
  - [ ] OK    Fix: 

- **`stopFirst`**
  - EN: {count} more outputs are needed: stop the processing first.
  - IT: Mancano {count} uscite: fermare prima l'elaborazione.
  - [ ] OK    Fix: 

- **`tooFar`**
  - EN: {count} are more than {limit} m from the origin and will be held at that limit.
  - IT: {count} sono a più di {limit} m dall'origine e saranno tenuti a quel limite.
  - [ ] OK    Fix: 

- **`tooMany`**
  - EN: There can be no more than {most} outputs.
  - IT: Non ci possono essere più di {most} uscite.
  - [ ] OK    Fix: 

- **`written`**
  - EN: {count} outputs written. Undo on the Outputs tab takes them back.
  - IT: {count} uscite scritte. Annulla, nella scheda Outputs, le ripristina.
  - [ ] OK    Fix: 

## `updateBanner`

- **`available`**
  - EN: WFS-DIY v{version} is available!
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.buttons`

- **`gettingStartedHelp`**
  - EN: Help cards guiding you through the first parameters to adjust when starting a new project
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.steps`

- **`audioDevice.description`**
  - EN: Select your audio driver and device, set the sample rate and buffer size. Check the patch routing and test your outputs. Close this window when done.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioDevice.title`**
  - EN: Configure the Audio Interface
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.description`**
  - EN: Click the button above or press Next to open the Audio Interface window.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.title`**
  - EN: Open the Audio Interface
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.description`**
  - EN: Use the array presets and geometry tools to calculate speaker positions for your arrays. Close this window when done.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.title`**
  - EN: Configure Output Positions
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.description`**
  - EN: Click an input on the map to select it, or lasso several to move them together. Drag to position your sources. Zoom with the mouse wheel or pinch gesture, pan with right-drag or two-finger drag. Add inputs, group them into clusters, and shape your sound field. You can also control positions with a keyboard, SpaceMouse, or other external controllers. Have fun!
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.title`**
  - EN: Start Creating!
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.description`**
  - EN: How many audio sources will you be spatializing? Set Mono Inputs for single sources such as voices and instruments, and Stereo Inputs for stereo feeds such as playback, keyboards or submixes. A stereo input keeps one channel number and takes two hardware inputs, L and R.\nBenefits: the pair moves, joins clusters and is recalled as one source, and it plays as two sources spread by its Width, so the stereo image stays wide across the array.\nLimits: the image between the two sides holds best near the middle of the audience; listeners off to one side mostly hear the nearer side. The whole mix moves together, Floor Reflections, Live Source Tamer, Gradient Maps and Sampler do not apply, and 8 pairs is the maximum. When a source must be placed precisely, use mono stems.\nCPU load: each stereo input is rendered as 6 sources (the total appears next to the stereo count), so estimate about the load of 6 mono inputs for each one.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.title`**
  - EN: Set Mono and Stereo Inputs
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.description`**
  - EN: The origin is the reference point for all coordinates. Use the preset buttons or enter custom values. 'Front' places it at the audience edge.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.title`**
  - EN: Set the Origin Point
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.description`**
  - EN: Set the number of output channels to match your speaker array.\nEach output corresponds to one physical speaker.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.title`**
  - EN: Set Output Channels
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.description`**
  - EN: Choose a folder to store your WFS project files. This will hold configurations, snapshots, IR files, and samples. Click the button to open the folder selector.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.title`**
  - EN: Select a Project Folder
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.description`**
  - EN: Reverb channels add room simulation. Set to 0 if you don't need reverb.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.title`**
  - EN: Set Reverb Channels
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.description`**
  - EN: Set the shape and dimensions of your performance space. Choose box, cylinder, or dome, then enter the size in meters.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.title`**
  - EN: Define the Stage
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.description`**
  - EN: You're all set! Long-press the Processing button to start the WFS engine. You can also start the Binaural Renderer for headphone monitoring.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.title`**
  - EN: Start the WFS Engine
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.description`**
  - EN: Click the Wizard of OutZ button or press Next to open the output array helper.
  - IT: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.title`**
  - EN: Position Your Outputs
  - IT: (missing — falls back to English)
  - [ ] OK    Fix:
