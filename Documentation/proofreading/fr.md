# Proofreading checklist — French (Français)

Locale: `fr`  |  Total keys: 1310  |  Source: `Resources/lang/en.json` vs `Resources/lang/fr.json`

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
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.server`

- **`copyUrlConfirm`**
  - EN: MCP URL copied to clipboard: {url}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.toast`

- **`moreOlder`**
  - EN: …and {count} older
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `ai.tooltips`

- **`aiToggle`**
  - EN: Master switch for the whole MCP integration. When OFF every AI tool call is refused; when ON, normal tier handling applies (the critical-actions toggle still controls destructive calls separately).
  - FR: Interrupteur principal pour l'intégration MCP. Lorsqu'il est sur OFF, tout appel d'outil IA est refusé ; lorsqu'il est sur ON, la gestion normale par niveau s'applique (la bascule des actions critiques contrôle séparément les appels destructeurs).
  - [ ] OK    Fix: 

- **`gate`**
  - EN: Allow destructive AI actions (channel-count changes, port reconfigure, runDSP, etc.) AND skip the per-call confirm handshake for less-destructive tier-2 actions while open. Acts as a superset of the Tier 2 auto-confirm toggle. The red fill drains over 5 minutes, then auto-blocks again.
  - FR: Autoriser les actions IA destructrices (modifications du nombre de canaux, reconfiguration de port, runDSP, etc.) ET ignorer la confirmation par appel pour les actions de niveau 2 moins destructrices tant que la porte est ouverte. Surensemble de la bascule de confirmation automatique de niveau 2. Le remplissage rouge s'écoule sur 5 minutes, puis se bloque automatiquement.
  - [ ] OK    Fix: 

- **`openHistory`**
  - EN: Open the AI History window: scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.
  - FR: Ouvrir la fenêtre Historique IA : chronologie déroulante de chaque modification IA récente avec annulation/rétablissement par ligne et curseur pas à pas.
  - [ ] OK    Fix: 

- **`urlButton`**
  - EN: Click to copy the MCP server URL. Useful for Claude Code (claude mcp add wfs-diy <URL> -t http) or any MCP client that takes a URL. Claude Desktop instead uses the JSON config snippet — open the (?) help card.
  - FR: Cliquer pour copier l'URL du serveur MCP. Utile pour Claude Code (claude mcp add wfs-diy <URL> -t http) ou tout client MCP qui accepte une URL. Claude Desktop utilise plutôt l'extrait de configuration JSON — ouvrez la fiche d'aide (?).
  - [ ] OK    Fix: 

## `ai.undo`

- **`errorPrefix`**
  - EN: AI {verb}: {message}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.errors`

- **`fieldNotNumber`**
  - EN: A field outlined in red holds no number.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noPositions`**
  - EN: No positions to apply. Check geometry parameters.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`notEnoughOutputs`**
  - EN: Not enough output channels! Need {count} starting from {start}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefix`**
  - EN: Error: 
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`speakerCountZero`**
  - EN: Number of speakers must be greater than 0
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `arrayHelper.status`

- **`applied`**
  - EN: Applied {count} speakers to Array {array}. Ready for next array.
  - FR: {count} enceintes appliquées au Groupe {array}. Prêt pour le suivant.
  - [ ] OK    Fix: 

- **`calculated`**
  - EN: Calculated {count} positions
  - FR: {count} positions calculées
  - [ ] OK    Fix: 

- **`ready`**
  - EN: Ready
  - FR: Prêt
  - [ ] OK    Fix: 

## `audioPatch.deviceLost`

- **`back`**
  - EN: {device} is back.
  - FR: {device} est de retour.
  - [ ] OK    Fix: 

- **`goOnWithoutInput`**
  - EN: Go on without input
  - FR: Continuer sans entrée
  - [ ] OK    Fix: 

- **`input`**
  - EN: The input {device} is gone, and {output} is silent until it is back.
  - FR: L'entrée {device} a disparu, et {output} reste muette jusqu'à son retour.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: {device} is gone, and no other output is open. The sound comes back with it.
  - FR: {device} a disparu et aucune autre sortie n'est ouverte. Le son reviendra avec elle.
  - [ ] OK    Fix: 

- **`playOn`**
  - EN: Play on here
  - FR: Jouer ici
  - [ ] OK    Fix: 

- **`playingOn`**
  - EN: {device} is gone. The show plays on {substitute} until it is back.
  - FR: {device} a disparu. Le spectacle joue sur {substitute} jusqu'à son retour.
  - [ ] OK    Fix: 

- **`silent`**
  - EN: {device} is gone. The output is silent until it is back; {substitute} took its place.
  - FR: {device} a disparu. La sortie reste muette jusqu'à son retour ; {substitute} a pris sa place.
  - [ ] OK    Fix: 

- **`startWaits`**
  - EN: Processing is on, but no audio device is open. It starts when one opens.
  - FR: Le traitement est activé, mais aucune interface audio n'est ouverte. Il démarre dès qu'il s'en ouvre une.
  - [ ] OK    Fix: 

- **`withoutInput`**
  - EN: The input {device} is gone. The show plays on {output} without it until it is back.
  - FR: L'entrée {device} a disparu. Le spectacle joue sur {output} sans elle jusqu'à son retour.
  - [ ] OK    Fix: 

## `audioPatch.deviceSettings`

- **`midiTooltip`**
  - EN: Snapshot recall only. This port is opened for input alone and is used for nothing else: WFS-DIY sends it no MIDI, and the only messages it acts on are note-ons that recall a snapshot (inputs and effects). Bind a channel and note to a snapshot in the Edit Scope window of the Inputs or Effects tab; a note-on above velocity 64 recalls it.
  - FR: Rappel de snapshots uniquement. Ce port est ouvert en entrée seule et ne sert à rien d'autre : WFS-DIY ne lui envoie aucune donnée MIDI, et les seuls messages pris en compte sont les note-on qui rappellent un snapshot (entrées et effets). Affectez un canal et une note à un snapshot dans la fenêtre Edit Scope de l'onglet Inputs ou Effects ; un note-on de vélocité supérieure à 64 le rappelle.
  - [ ] OK    Fix: 

## `audioPatch.dialogs`

- **`unpatchInputsMessage`**
  - EN: Are you sure you want to remove all input patches?
  - FR: Êtes-vous sûr de vouloir supprimer tous les routages d'entrée ?
  - [ ] OK    Fix: 

- **`unpatchInputsTitle`**
  - EN: Unpatch All Inputs
  - FR: Déconnecter toutes les entrées
  - [ ] OK    Fix: 

- **`unpatchOutputsMessage`**
  - EN: Are you sure you want to remove all output patches?
  - FR: Êtes-vous sûr de vouloir supprimer tous les routages de sortie ?
  - [ ] OK    Fix: 

- **`unpatchOutputsTitle`**
  - EN: Unpatch All Outputs
  - FR: Déconnecter toutes les sorties
  - [ ] OK    Fix: 

## `audioPatch.messages`

- **`channelNotAvailable`**
  - EN: Channel {channel} is not open on the current audio device
  - FR: Le canal {channel} n'est pas ouvert sur le périphérique audio actuel
  - [ ] OK    Fix: 

- **`chooseTestSignal`**
  - EN: Choose a Test Signal to Enable Testing
  - FR: Choisissez un signal de test pour activer le test
  - [ ] OK    Fix: 

- **`stopProcessingFirst`**
  - EN: Stop WFS processing to open the Audio Interface window
  - FR: Arrêtez le traitement WFS pour ouvrir la fenêtre d'interface audio
  - [ ] OK    Fix: 

## `clusters`

- **`qlabPresetCueCreated`**
  - EN: QLab cue created: Cluster {cluster} preset "{name}"
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.help`

- **`attenuationSlider`**
  - EN: Adjust attenuation of all cluster inputs (dB).
  - FR: Régler l'atténuation de toutes les entrées du cluster (dB).
  - [ ] OK    Fix: 

- **`cuePreset`**
  - EN: Create a cue in QLab or Go.dot to recall the last selected LFO preset for the current cluster.
  - FR: Créer une cue dans QLab ou Go.dot pour rappeler le dernier preset LFO sélectionné pour le cluster courant.
  - [ ] OK    Fix: 

- **`exportPresets`**
  - EN: Export all 16 LFO presets to an XML file.
  - FR: Exporter les 16 presets LFO vers un fichier XML.
  - [ ] OK    Fix: 

- **`importPresets`**
  - EN: Import LFO presets from an XML file.
  - FR: Importer les presets LFO depuis un fichier XML.
  - [ ] OK    Fix: 

- **`inputsVisibility`**
  - EN: Show or hide this cluster's inputs on the Map tab. Hide propagates to new members; removing an input restores its visibility.
  - FR: Afficher ou masquer les entrées de ce cluster sur la carte. Le masquage s'applique aussi aux nouvelles entrées ; retirer une entrée la rend à nouveau visible.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Cluster (LFO).
  - FR: Activer ou désactiver le mouvement périodique du cluster (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeRotSlider`**
  - EN: Maximum Rotation Angle (-360 to 360 Degrees).
  - FR: Angle de rotation maximal (-360 à 360 degrés).
  - [ ] OK    Fix: 

- **`lfoAmplitudeScaleSlider`**
  - EN: Maximum Scale Factor (0.1x to 10x, Logarithmic).
  - FR: Facteur d'échelle maximal (0,1× à 10×, logarithmique).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Cluster Reference Position.
  - FR: Largeur du mouvement par rapport à la position de référence du cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Cluster Reference Position.
  - FR: Profondeur du mouvement par rapport à la position de référence du cluster.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Cluster Reference Position.
  - FR: Hauteur du mouvement par rapport à la position de référence du cluster.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Cluster Movement.
  - FR: Période de base du mouvement du cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Global Phase Offset of the Cluster Movement.
  - FR: Décalage de phase global du mouvement du cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseRotDial`**
  - EN: Phase Offset of the Cluster Rotation.
  - FR: Décalage de phase de la rotation du cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseScaleDial`**
  - EN: Phase Offset of the Cluster Scaling.
  - FR: Décalage de phase de la mise à l'échelle du cluster.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Cluster Movement in Width.
  - FR: Décalage de phase du mouvement du cluster en largeur.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Cluster Movement in Depth.
  - FR: Décalage de phase du mouvement du cluster en profondeur.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Cluster Movement in Height.
  - FR: Décalage de phase du mouvement du cluster en hauteur.
  - [ ] OK    Fix: 

- **`lfoRateRotSlider`**
  - EN: Faster or Slower Rotation in Relation to Base Period.
  - FR: Rotation plus rapide ou plus lente par rapport à la période de base.
  - [ ] OK    Fix: 

- **`lfoRateScaleSlider`**
  - EN: Faster or Slower Scaling in Relation to Base Period.
  - FR: Mise à l'échelle plus rapide ou plus lente par rapport à la période de base.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base, en largeur.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base, en profondeur.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base, en hauteur.
  - [ ] OK    Fix: 

- **`lfoShapeRotSelector`**
  - EN: Rotation Behaviour of the Cluster.
  - FR: Comportement de rotation du cluster.
  - [ ] OK    Fix: 

- **`lfoShapeScaleSelector`**
  - EN: Scale Behaviour of the Cluster.
  - FR: Comportement d'échelle du cluster.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Cluster in Width.
  - FR: Comportement du mouvement du cluster en largeur.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Cluster in Depth.
  - FR: Comportement du mouvement du cluster en profondeur.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Cluster in Height.
  - FR: Comportement du mouvement du cluster en hauteur.
  - [ ] OK    Fix: 

- **`planeSelector`**
  - EN: Select the plane for rotation and scale operations (XY, XZ, YZ).
  - FR: Sélectionner le plan pour les opérations de rotation et d'échelle (XY, XZ, YZ).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Move all cluster inputs in X/Y. Hold and drag to translate.
  - FR: Déplacer toutes les entrées du cluster en X/Y. Cliquer et glisser pour translater.
  - [ ] OK    Fix: 

- **`presetTile`**
  - EN: Click: recall preset. Double-click: recall + start. Middle/right-click: store current LFO.
  - FR: Clic : rappeler le preset. Double-clic : rappeler + démarrer. Clic milieu/droit : enregistrer le LFO actuel.
  - [ ] OK    Fix: 

- **`qlabPreset`**
  - EN: Create a QLab network cue to recall the last selected LFO preset for the current cluster.
  - FR: Créer une cue réseau QLab pour rappeler le dernier preset LFO sélectionné pour le cluster courant.
  - [ ] OK    Fix: 

- **`referenceMode`**
  - EN: Select the reference point for cluster transforms: First Input, Barycenter, or Shared Position (all members coincide; scale and rotation apply to per-input offsets).
  - FR: Sélectionner le point de référence pour les transformations du cluster : First Input, Barycentre ou Shared Position (tous les membres coïncident ; échelle et rotation s'appliquent aux décalages individuels).
  - [ ] OK    Fix: 

- **`rotationDial`**
  - EN: Rotate all cluster inputs around the reference point in the selected plane.
  - FR: Faire pivoter toutes les entrées du cluster autour du point de référence dans le plan sélectionné.
  - [ ] OK    Fix: 

- **`scaleJoystick`**
  - EN: Scale cluster inputs relative to the reference point in the selected plane.
  - FR: Mettre à l'échelle les entrées du cluster par rapport au point de référence dans le plan sélectionné.
  - [ ] OK    Fix: 

- **`stopAllLFO`**
  - EN: Stop LFO on all 10 clusters.
  - FR: Arrêter le LFO sur les 10 clusters.
  - [ ] OK    Fix: 

- **`zSlider`**
  - EN: Move all cluster inputs along the Z axis (height).
  - FR: Déplacer toutes les entrées du cluster sur l'axe Z (hauteur).
  - [ ] OK    Fix: 

## `clusters.presets`

- **`exported`**
  - EN: LFO presets exported.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`imported`**
  - EN: LFO presets imported.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`recalled`**
  - EN: LFO preset recalled from tile {n}.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stored`**
  - EN: LFO preset stored in tile {n}.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `clusters.status`

- **`noInputs`**
  - EN: No inputs assigned
  - FR: Aucune entrée assignée
  - [ ] OK    Fix: 

- **`trackedMarker`**
  - EN: [T]
  - FR: [S]
  - [ ] OK    Fix: 

- **`tracking`**
  - EN: Tracking: Input {num} (overrides reference)
  - FR: Suivi : Entrée {num} (remplace la référence)
  - [ ] OK    Fix: 

## `common`

- **`add`**
  - EN: Add
  - FR: Ajouter
  - [ ] OK    Fix: 

- **`all`**
  - EN: All
  - FR: Tout
  - [ ] OK    Fix: 

- **`apply`**
  - EN: Apply
  - FR: Appliquer
  - [ ] OK    Fix: 

- **`cancel`**
  - EN: Cancel
  - FR: Annuler
  - [ ] OK    Fix: 

- **`channelDescription`**
  - EN: #{number} "{name}" ({type})
  - FR: #{number} « {name} » ({type})
  - [ ] OK    Fix: 

- **`channelDescriptionUnnamed`**
  - EN: #{number} ({type})
  - FR: #{number} ({type})
  - [ ] OK    Fix: 

- **`close`**
  - EN: Close
  - FR: Fermer
  - [ ] OK    Fix: 

- **`delete`**
  - EN: Delete
  - FR: Supprimer
  - [ ] OK    Fix: 

- **`disable`**
  - EN: Disable
  - FR: Désactiver
  - [ ] OK    Fix: 

- **`edit`**
  - EN: Edit
  - FR: Modifier
  - [ ] OK    Fix: 

- **`enable`**
  - EN: Enable
  - FR: Activer
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export
  - FR: Exporter
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import
  - FR: Importer
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project folder.
  - FR: {file} n'a pas pu être copié dans le dossier du projet.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load
  - FR: Charger
  - [ ] OK    Fix: 

- **`no`**
  - EN: No
  - FR: Non
  - [ ] OK    Fix: 

- **`none`**
  - EN: None
  - FR: Aucun
  - [ ] OK    Fix: 

- **`off`**
  - EN: OFF
  - FR: OFF
  - [ ] OK    Fix: 

- **`ok`**
  - EN: OK
  - FR: OK
  - [ ] OK    Fix: 

- **`on`**
  - EN: ON
  - FR: ON
  - [ ] OK    Fix: 

- **`reload`**
  - EN: Reload
  - FR: Recharger
  - [ ] OK    Fix: 

- **`remove`**
  - EN: Remove
  - FR: Retirer
  - [ ] OK    Fix: 

- **`replaceFile`**
  - EN: There is already a file named {file} in this folder. Replace it?
  - FR: Un fichier nommé {file} existe déjà dans ce dossier. Le remplacer ?
  - [ ] OK    Fix: 

- **`reset`**
  - EN: Reset
  - FR: Réinitialiser
  - [ ] OK    Fix: 

- **`save`**
  - EN: Save
  - FR: Sauvegarder
  - [ ] OK    Fix: 

- **`select`**
  - EN: Select
  - FR: Sélectionner
  - [ ] OK    Fix: 

- **`store`**
  - EN: Store
  - FR: Enregistrer
  - [ ] OK    Fix: 

- **`yes`**
  - EN: Yes
  - FR: Oui
  - [ ] OK    Fix: 

## `effects`

- **`noChannels`**
  - EN: No effects channels. Set the count in System Config, or import an effects configuration.
  - FR: Aucun canal d'effet. Réglez leur nombre dans System Config, ou importez une configuration d'effets.
  - [ ] OK    Fix: 

## `effects.chain`

- **`linked`**
  - EN: Linked, {group} ({mode}): the chain order, the bypasses and every module parameter are shared with {count} other channel(s). Ctrl-drag to edit this channel alone.
  - FR: Lié, {group} ({mode}) : l'ordre de la chaîne, les bypass et tous les paramètres des modules sont partagés avec {count} autre(s) canal(aux). Ctrl-glisser pour modifier ce canal seul.
  - [ ] OK    Fix: 

- **`linkedAlone`**
  - EN: Linked, {group} ({mode}): no other channel is in this group yet.
  - FR: Lié, {group} ({mode}) : aucun autre canal n'est encore dans ce groupe.
  - [ ] OK    Fix: 

- **`linkedOff`**
  - EN: {group}, link mode OFF: this channel neither sends nor receives chain edits.
  - FR: {group}, mode de liaison OFF : ce canal n'envoie ni ne reçoit de modifications de chaîne.
  - [ ] OK    Fix: 

- **`presetApplied`**
  - EN: Reverb preset "{name}" applied to this chain.
  - FR: Preset de réverbération « {name} » appliqué à cette chaîne.
  - [ ] OK    Fix: 

- **`reorderHint`**
  - EN: Drag a module to reorder the chain. Click a module to edit it.
  - FR: Glissez un module pour réordonner la chaîne. Cliquez sur un module pour le modifier.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Unlinked: this chain is this channel's alone.
  - FR: Non lié : cette chaîne est propre à ce canal.
  - [ ] OK    Fix: 

## `effects.dialogs`

- **`exportTitle`**
  - EN: Export Effects Configuration
  - FR: Exporter configuration effets
  - [ ] OK    Fix: 

- **`importTitle`**
  - EN: Import Effects Configuration
  - FR: Importer configuration effets
  - [ ] OK    Fix: 

## `effects.help`

- **`chainBypass`**
  - EN: Bypass the whole chain: the feed passes straight to the return with the chain's latency held, so switching back is click-free.
  - FR: Contourner toute la chaîne : l'alimentation passe directement au retour avec la latence de la chaîne conservée, si bien que le retour en arrière est sans clic.
  - [ ] OK    Fix: 

- **`chainLatency`**
  - EN: The chain's current latency, from the modules that are on (oversampling, lookahead, delay lines). Applied at the next block.
  - FR: Latence actuelle de la chaîne, due aux modules actifs (suréchantillonnage, anticipation, lignes à retard). Appliquée au bloc suivant.
  - [ ] OK    Fix: 

- **`chainTile`**
  - EN: Click to edit this module; drag left or right to move it in the chain. The dot shows whether the module is ON, the bar its output level (gain reduction for Dynamics).
  - FR: Cliquez pour modifier ce module ; glissez à gauche ou à droite pour le déplacer dans la chaîne. Le voyant indique si le module est ON, la barre son niveau de sortie (réduction de gain pour Dynamics).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Select the effects channel to edit.
  - FR: Sélectionner le canal d'effet à modifier.
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Long-press to flush this effect chain; hold Ctrl to clear every effect.
  - FR: Appui long pour vider cette chaîne d'effets ; maintenir Ctrl pour vider tous les effets.
  - [ ] OK    Fix: 

- **`crushBits`**
  - EN: Word length of the quantiser (1 - 24 bits).
  - FR: Longueur de mot du quantificateur (1 - 24 bits).
  - [ ] OK    Fix: 

- **`crushBypass`**
  - EN: Bypass the bitcrusher / downsampler module.
  - FR: Contourner le module bitcrusher / sous-échantillonneur.
  - [ ] OK    Fix: 

- **`crushDither`**
  - EN: Dither level before the quantiser (-96 = off).
  - FR: Niveau de dither avant le quantificateur (-96 = désactivé).
  - [ ] OK    Fix: 

- **`crushFilter`**
  - EN: Alias freely, or low-pass before the hold.
  - FR: Repliement libre, ou passe-bas avant le blocage.
  - [ ] OK    Fix: 

- **`crushMix`**
  - EN: Dry/wet mix of the bitcrusher (wet %).
  - FR: Mix dry/wet du bitcrusher (% wet).
  - [ ] OK    Fix: 

- **`crushRate`**
  - EN: Sample-and-hold rate of the downsampler.
  - FR: Fréquence d'échantillonnage-blocage du sous-échantillonneur.
  - [ ] OK    Fix: 

- **`cycle`**
  - EN: This effect is part of a feedback loop in the sends grid.
  - FR: Cet effet fait partie d'une boucle de réinjection dans la grille des envois.
  - [ ] OK    Fix: 

- **`delayBypass`**
  - EN: Bypass the multitap delay module.
  - FR: Contourner le module de délai multi-taps.
  - [ ] OK    Fix: 

- **`delayDiffusion`**
  - EN: Smear the tap sum with two allpasses (0 - 1).
  - FR: Étale la somme des taps avec deux passe-tout (0 - 1).
  - [ ] OK    Fix: 

- **`delayFbHiShelfFreq`**
  - EN: Corner frequency of the high shelf inside the feedback loop.
  - FR: Fréquence de coupure du plateau aigu dans la boucle de réinjection.
  - [ ] OK    Fix: 

- **`delayFbHiShelfGain`**
  - EN: Gain of the high shelf inside the feedback loop.
  - FR: Gain du plateau aigu dans la boucle de réinjection.
  - [ ] OK    Fix: 

- **`delayFbLoShelfFreq`**
  - EN: Corner frequency of the low shelf inside the feedback loop.
  - FR: Fréquence de coupure du plateau grave dans la boucle de réinjection.
  - [ ] OK    Fix: 

- **`delayFbLoShelfGain`**
  - EN: Gain of the low shelf inside the feedback loop.
  - FR: Gain du plateau grave dans la boucle de réinjection.
  - [ ] OK    Fix: 

- **`delayFeedback`**
  - EN: Feedback amount of the delay line (0 - 95 %).
  - FR: Quantité de réinjection de la ligne à retard (0 - 95 %).
  - [ ] OK    Fix: 

- **`delayFeedbackTap`**
  - EN: Tap that feeds the feedback loop.
  - FR: Tap qui alimente la boucle de réinjection.
  - [ ] OK    Fix: 

- **`delayGlide`**
  - EN: Glide time when a delay time changes.
  - FR: Temps de glissement quand un temps de délai change.
  - [ ] OK    Fix: 

- **`delayInLoCut`**
  - EN: High-pass the signal entering the delay line.
  - FR: Passe-haut sur le signal entrant dans la ligne à retard.
  - [ ] OK    Fix: 

- **`delayMix`**
  - EN: Dry/wet mix of the multitap delay (wet %).
  - FR: Mix dry/wet du délai multi-taps (% wet).
  - [ ] OK    Fix: 

- **`delayModDepth`**
  - EN: Depth of the delay-time modulation, as a percentage of the time.
  - FR: Profondeur de la modulation du temps de délai, en pourcentage du temps.
  - [ ] OK    Fix: 

- **`delayModRate`**
  - EN: Rate of the delay-time modulation LFO.
  - FR: Fréquence du LFO de modulation du temps de délai.
  - [ ] OK    Fix: 

- **`delayPattern`**
  - EN: Tap spacing pattern (Pattern mode only).
  - FR: Motif d'espacement des taps (mode Pattern uniquement).
  - [ ] OK    Fix: 

- **`delayTapLevel`**
  - EN: Level of Tap <Tap ID>.
  - FR: Niveau du Tap <ID du tap>.
  - [ ] OK    Fix: 

- **`delayTapMode`**
  - EN: Take tap times from the pattern or from the taps.
  - FR: Prendre les temps des taps dans le motif ou dans les taps eux-mêmes.
  - [ ] OK    Fix: 

- **`delayTapTime`**
  - EN: Delay time of Tap <Tap ID> (Manual mode).
  - FR: Temps de délai du Tap <ID du tap> (mode Manual).
  - [ ] OK    Fix: 

- **`delayTaps`**
  - EN: Number of live taps (1 - 8).
  - FR: Nombre de taps actifs (1 - 8).
  - [ ] OK    Fix: 

- **`delayTime`**
  - EN: Base delay time of the multitap delay.
  - FR: Temps de délai de base du délai multi-taps.
  - [ ] OK    Fix: 

- **`distBias`**
  - EN: Asymmetry of the shaper, for even-harmonic (tube-like) colour.
  - FR: Asymétrie de l'écrêteur, pour une couleur à harmoniques paires (type lampe).
  - [ ] OK    Fix: 

- **`distBypass`**
  - EN: Bypass the distortion module.
  - FR: Contourner le module de distorsion.
  - [ ] OK    Fix: 

- **`distDrive`**
  - EN: Input gain into the shapers (0 - 40 dB).
  - FR: Gain d'entrée vers les écrêteurs (0 - 40 dB).
  - [ ] OK    Fix: 

- **`distMix`**
  - EN: Dry/wet mix of the distortion module (wet %).
  - FR: Mix dry/wet du module de distorsion (% wet).
  - [ ] OK    Fix: 

- **`distOutput`**
  - EN: Distortion output level (-24 to +12 dB).
  - FR: Niveau de sortie de la distorsion (-24 à +12 dB).
  - [ ] OK    Fix: 

- **`distOversample`**
  - EN: Oversampling factor for the distortion shaper.
  - FR: Facteur de suréchantillonnage de l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPostHiShelfFreq`**
  - EN: Corner frequency of the high shelf after the distortion shaper.
  - FR: Fréquence de coupure du plateau aigu après l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPostHiShelfGain`**
  - EN: Gain of the high shelf after the distortion shaper.
  - FR: Gain du plateau aigu après l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPostLoShelfFreq`**
  - EN: Corner frequency of the low shelf after the distortion shaper.
  - FR: Fréquence de coupure du plateau grave après l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPostLoShelfGain`**
  - EN: Gain of the low shelf after the distortion shaper.
  - FR: Gain du plateau grave après l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPreHiShelfFreq`**
  - EN: Corner frequency of the high shelf before the distortion shaper.
  - FR: Fréquence de coupure du plateau aigu avant l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPreHiShelfGain`**
  - EN: Gain of the high shelf before the distortion shaper.
  - FR: Gain du plateau aigu avant l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPreLoShelfFreq`**
  - EN: Corner frequency of the low shelf before the distortion shaper.
  - FR: Fréquence de coupure du plateau grave avant l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distPreLoShelfGain`**
  - EN: Gain of the low shelf before the distortion shaper.
  - FR: Gain du plateau grave avant l'écrêteur de distorsion.
  - [ ] OK    Fix: 

- **`distShape`**
  - EN: Blend from hard clipping (0) to tanh saturation (1).
  - FR: Fondu de l'écrêtage dur (0) à la saturation tanh (1).
  - [ ] OK    Fix: 

- **`dynAutoMakeup`**
  - EN: Derive the makeup gain from the compressor threshold and ratio.
  - FR: Déduire le gain de compensation du seuil et du ratio du compresseur.
  - [ ] OK    Fix: 

- **`dynBypass`**
  - EN: Bypass this dynamics instance.
  - FR: Contourner cette instance de dynamique.
  - [ ] OK    Fix: 

- **`dynCompAttack`**
  - EN: Compressor attack time (0.05 - 200 ms).
  - FR: Temps d'attaque du compresseur (0,05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynCompDetectorDelay`**
  - EN: Let a transient through before the compressor grabs (transient pass, no latency).
  - FR: Laisse passer un transitoire avant que le compresseur n'agisse (passage de transitoire, sans latence).
  - [ ] OK    Fix: 

- **`dynCompKnee`**
  - EN: Soft-knee width of the compressor (0 = hard knee).
  - FR: Largeur du coude doux du compresseur (0 = coude dur).
  - [ ] OK    Fix: 

- **`dynCompOn`**
  - EN: Enable the compressor stage of this dynamics instance.
  - FR: Activer l'étage compresseur de cette instance de dynamique.
  - [ ] OK    Fix: 

- **`dynCompRatio`**
  - EN: Compressor ratio (1:1 to 100:1; 100 is a limiter).
  - FR: Ratio du compresseur (1:1 à 100:1 ; 100 = limiteur).
  - [ ] OK    Fix: 

- **`dynCompRelease`**
  - EN: Compressor release time (5 - 2000 ms).
  - FR: Temps de relâchement du compresseur (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynCompScHiCut`**
  - EN: Low-pass the compressor's sidechain detector.
  - FR: Passe-bas sur le détecteur de sidechain du compresseur.
  - [ ] OK    Fix: 

- **`dynCompScLoCut`**
  - EN: High-pass the compressor's sidechain detector.
  - FR: Passe-haut sur le détecteur de sidechain du compresseur.
  - [ ] OK    Fix: 

- **`dynCompThreshold`**
  - EN: Compressor threshold level (-60 to 0 dB).
  - FR: Seuil du compresseur (-60 à 0 dB).
  - [ ] OK    Fix: 

- **`dynDetector`**
  - EN: Peak or RMS detection for both stages.
  - FR: Détection crête ou RMS pour les deux étages.
  - [ ] OK    Fix: 

- **`dynExpAttack`**
  - EN: Expander attack time (0.05 - 200 ms).
  - FR: Temps d'attaque de l'expanseur (0,05 - 200 ms).
  - [ ] OK    Fix: 

- **`dynExpHold`**
  - EN: Hold time before the expander starts to close.
  - FR: Temps de maintien avant que l'expanseur ne commence à se fermer.
  - [ ] OK    Fix: 

- **`dynExpOn`**
  - EN: Enable the expander stage of this dynamics instance.
  - FR: Activer l'étage expanseur de cette instance de dynamique.
  - [ ] OK    Fix: 

- **`dynExpRange`**
  - EN: Maximum attenuation the expander may apply (-80 to 0 dB).
  - FR: Atténuation maximale que l'expanseur peut appliquer (-80 à 0 dB).
  - [ ] OK    Fix: 

- **`dynExpRatio`**
  - EN: Downward expander ratio (1:1 to 1:100; 100 is a gate).
  - FR: Ratio de l'expanseur descendant (1:1 à 1:100 ; 100 = gate).
  - [ ] OK    Fix: 

- **`dynExpRelease`**
  - EN: Expander release time (5 - 2000 ms).
  - FR: Temps de relâchement de l'expanseur (5 - 2000 ms).
  - [ ] OK    Fix: 

- **`dynExpScHiCut`**
  - EN: Low-pass the expander's sidechain detector.
  - FR: Passe-bas sur le détecteur de sidechain de l'expanseur.
  - [ ] OK    Fix: 

- **`dynExpScLoCut`**
  - EN: High-pass the expander's sidechain detector.
  - FR: Passe-haut sur le détecteur de sidechain de l'expanseur.
  - [ ] OK    Fix: 

- **`dynExpThreshold`**
  - EN: Expander threshold level (-90 to 0 dB).
  - FR: Seuil de l'expanseur (-90 à 0 dB).
  - [ ] OK    Fix: 

- **`dynLookahead`**
  - EN: Delay the audio so the detector sees a transient first (adds reported latency).
  - FR: Retarde l'audio pour que le détecteur voie d'abord un transitoire (ajoute une latence déclarée).
  - [ ] OK    Fix: 

- **`dynMakeup`**
  - EN: Makeup gain applied after both stages.
  - FR: Gain de compensation appliqué après les deux étages.
  - [ ] OK    Fix: 

- **`editOnMap`**
  - EN: Enable editing effect positions from the Map tab.
  - FR: Activer la modification des positions des effets depuis l'onglet Map.
  - [ ] OK    Fix: 

- **`entry`**
  - EN: This effect is fed by an input, so it is an entry point of its bunch.
  - FR: Cet effet est alimenté par une entrée : c'est un point d'entrée de son groupe d'effets.
  - [ ] OK    Fix: 

- **`eqBandReset`**
  - EN: Long-press: reset this band to its default shape, frequency, gain and Q.
  - FR: Appui long : remet cette bande à sa forme, fréquence, gain et Q par défaut.
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Switch this band on or off. Off keeps the band's settings for when it comes back.
  - FR: Active ou coupe cette bande. Désactivée, la bande conserve ses réglages pour son retour.
  - [ ] OK    Fix: 

- **`eqBypass`**
  - EN: Bypass this EQ instance.
  - FR: Contourner cette instance d'EQ.
  - [ ] OK    Fix: 

- **`eqDisplay`**
  - EN: Drag a band handle to set its frequency and gain; the wheel sets its Q.
  - FR: Glissez la poignée d'une bande pour régler sa fréquence et son gain ; la molette règle son Q.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long-press: reset every band of this EQ to its default shape, frequency, gain and Q.
  - FR: Appui long : remet chaque bande de cet EQ à sa forme, fréquence, gain et Q par défaut.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Select the EQ Frequency for Band <Band ID> of this EQ instance.
  - FR: Choisir la fréquence d'EQ de la bande <ID de bande> de cette instance d'EQ.
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Select the EQ Gain/Attenuation for Band <Band ID> of this EQ instance.
  - FR: Choisir le gain/l'atténuation d'EQ de la bande <ID de bande> de cette instance d'EQ.
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Select the EQ Q for Band <Band ID> of this EQ instance.
  - FR: Choisir le Q d'EQ de la bande <ID de bande> de cette instance d'EQ.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Select the EQ Mode for Band <Band ID> of this EQ instance.
  - FR: Choisir le mode d'EQ de la bande <ID de bande> de cette instance d'EQ.
  - [ ] OK    Fix: 

- **`eqSlope`**
  - EN: Select the EQ Slope for Band <Band ID> of this EQ instance.
  - FR: Choisir la pente d'EQ de la bande <ID de bande> de cette instance d'EQ.
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export Effects Configuration to file (with file explorer window).
  - FR: Exporter la configuration des effets vers un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`grMeter`**
  - EN: Gain reduction the dynamics module is applying right now.
  - FR: Réduction de gain appliquée à l'instant par le module de dynamique.
  - [ ] OK    Fix: 

- **`groupMute`**
  - EN: Long-press to mute or unmute every member of this link group at once.
  - FR: Appui long pour couper ou rétablir d'un coup le son de tous les membres de ce groupe de liaison.
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Effects Configuration from file (with file explorer window).
  - FR: Importer la configuration des effets depuis un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`lfoActive`**
  - EN: Enable or Disable the Periodic Movement of the Effect Return (LFO).
  - FR: Activer ou désactiver le mouvement périodique du retour d'effet (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeX`**
  - EN: Width of Movement in Relation to Base Position of the Effect Return.
  - FR: Largeur du mouvement par rapport à la position de base du retour d'effet.
  - [ ] OK    Fix: 

- **`lfoAmplitudeY`**
  - EN: Depth of Movement in Relation to Base Position of the Effect Return.
  - FR: Profondeur du mouvement par rapport à la position de base du retour d'effet.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZ`**
  - EN: Height of Movement in Relation to Base Position of the Effect Return.
  - FR: Hauteur du mouvement par rapport à la position de base du retour d'effet.
  - [ ] OK    Fix: 

- **`lfoPeriod`**
  - EN: Base Period of the Movement of the Effect Return.
  - FR: Période de base du mouvement du retour d'effet.
  - [ ] OK    Fix: 

- **`lfoPhase`**
  - EN: Phase Offset of the Movement of the Effect Return.
  - FR: Décalage de phase du mouvement du retour d'effet.
  - [ ] OK    Fix: 

- **`lfoPhaseX`**
  - EN: Phase Offset of the Movement of the Effect Return in Width.
  - FR: Décalage de phase du mouvement du retour d'effet en largeur.
  - [ ] OK    Fix: 

- **`lfoPhaseY`**
  - EN: Phase Offset of the Movement of the Effect Return in Depth.
  - FR: Décalage de phase du mouvement du retour d'effet en profondeur.
  - [ ] OK    Fix: 

- **`lfoPhaseZ`**
  - EN: Phase Offset of the Movement of the Effect Return in Height.
  - FR: Décalage de phase du mouvement du retour d'effet en hauteur.
  - [ ] OK    Fix: 

- **`lfoRateX`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base en largeur.
  - [ ] OK    Fix: 

- **`lfoRateY`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base en profondeur.
  - [ ] OK    Fix: 

- **`lfoRateZ`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base en hauteur.
  - [ ] OK    Fix: 

- **`lfoShapeX`**
  - EN: Movement Behaviour of the Effect Return in Width.
  - FR: Comportement du mouvement du retour d'effet en largeur.
  - [ ] OK    Fix: 

- **`lfoShapeY`**
  - EN: Movement Behaviour of the Effect Return in Depth.
  - FR: Comportement du mouvement du retour d'effet en profondeur.
  - [ ] OK    Fix: 

- **`lfoShapeZ`**
  - EN: Movement Behaviour of the Effect Return in Height.
  - FR: Comportement du mouvement du retour d'effet en hauteur.
  - [ ] OK    Fix: 

- **`linkBadge`**
  - EN: Whether this chain is shared with a link group. Set the group and the link mode on the Channel Parameters tab.
  - FR: Indique si cette chaîne est partagée avec un groupe de liaison. Réglez le groupe et le mode de liaison dans l'onglet Channel Parameters.
  - [ ] OK    Fix: 

- **`linkGroup`**
  - EN: Link this effect to a group so module edits propagate to the other members.
  - FR: Lier cet effet à un groupe pour que les modifications des modules se propagent aux autres membres.
  - [ ] OK    Fix: 

- **`linkMode`**
  - EN: How this channel takes group edits: off, absolute, or relative.
  - FR: Comment ce canal reçoit les modifications du groupe : désactivé, absolu ou relatif.
  - [ ] OK    Fix: 

- **`loopGuard`**
  - EN: The loop guard has muted this channel's effect-to-effect feed.
  - FR: La garde de boucle a coupé l'alimentation d'effet à effet de ce canal.
  - [ ] OK    Fix: 

- **`mapVisible`**
  - EN: Show or hide effect return markers on the Map tab.
  - FR: Afficher ou masquer les marqueurs des retours d'effets dans l'onglet Map.
  - [ ] OK    Fix: 

- **`modBypass`**
  - EN: Bypass the chorus / flanger module.
  - FR: Contourner le module chorus / flanger.
  - [ ] OK    Fix: 

- **`modDelay`**
  - EN: Centre delay of the modulated line.
  - FR: Délai central de la ligne modulée.
  - [ ] OK    Fix: 

- **`modDepth`**
  - EN: Modulation depth as a percentage of the centre delay.
  - FR: Profondeur de modulation en pourcentage du délai central.
  - [ ] OK    Fix: 

- **`modFeedback`**
  - EN: Signed feedback around the modulated line.
  - FR: Réinjection signée autour de la ligne modulée.
  - [ ] OK    Fix: 

- **`modLoCut`**
  - EN: High-pass the signal entering the modulated line.
  - FR: Passe-haut sur le signal entrant dans la ligne modulée.
  - [ ] OK    Fix: 

- **`modMix`**
  - EN: Dry/wet mix of the chorus / flanger (wet %).
  - FR: Mix dry/wet du chorus / flanger (% wet).
  - [ ] OK    Fix: 

- **`modMode`**
  - EN: Chorus or flanger voicing. Switching sets the Delay to that voicing's starting point: 15 ms for chorus, 2 ms for flanger.
  - FR: Voicing chorus ou flanger. Le changer règle le Delay sur le point de départ de ce voicing : 15 ms en chorus, 2 ms en flanger.
  - [ ] OK    Fix: 

- **`modPhase`**
  - EN: LFO phase offset for this channel (0 - 360 deg).
  - FR: Décalage de phase du LFO pour ce canal (0 - 360 deg).
  - [ ] OK    Fix: 

- **`modRate`**
  - EN: LFO rate of the chorus / flanger (0.05 - 10 Hz).
  - FR: Fréquence du LFO du chorus / flanger (0,05 - 10 Hz).
  - [ ] OK    Fix: 

- **`modShape`**
  - EN: LFO waveform of the chorus / flanger.
  - FR: Forme d'onde du LFO du chorus / flanger.
  - [ ] OK    Fix: 

- **`modThroughZero`**
  - EN: Delay the dry signal so the modulated line can pass through zero.
  - FR: Retarde le signal dry pour que la ligne modulée puisse passer par zéro.
  - [ ] OK    Fix: 

- **`modVoices`**
  - EN: Number of modulated voices (1 - 3).
  - FR: Nombre de voix modulées (1 - 3).
  - [ ] OK    Fix: 

- **`mute`**
  - EN: Mute this effect return.
  - FR: Couper ce retour d'effet.
  - [ ] OK    Fix: 

- **`name`**
  - EN: Displayed name of this effects channel.
  - FR: Nom affiché de ce canal d'effet.
  - [ ] OK    Fix: 

- **`otomoAbsRel`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - FR: Choisir des coordonnées de déplacement relatives ou absolues.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - FR: Mode d'affichage des coordonnées pour les destinations AutomOtion : Cartésien (X/Y/Z), Cylindrique (r/θ/Z) ou Sphérique (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurve`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - FR: Courber la trajectoire vers la gauche (négatif) ou la droite (positif) du sens de déplacement.
  - [ ] OK    Fix: 

- **`otomoDest`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - FR: Destination relative ou absolue {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDuration`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - FR: Durée du mouvement en secondes (0,1 s à 1 heure).
  - [ ] OK    Fix: 

- **`otomoPause`**
  - EN: Pause and Resume the Movement.
  - FR: Mettre en pause ou reprendre le mouvement.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAll`**
  - EN: Pause or Resume All Active Movements on every effect return.
  - FR: Mettre en pause ou reprendre tous les mouvements actifs sur chaque retour d'effet.
  - [ ] OK    Fix: 

- **`otomoReset`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - FR: Régler le niveau de réarmement du déclenchement automatique.
  - [ ] OK    Fix: 

- **`otomoSpeedProfile`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - FR: Vitesse constante, ou accélération et ralentissement progressifs au début et à la fin du mouvement.
  - [ ] OK    Fix: 

- **`otomoStart`**
  - EN: Start the Movement Manually. An effect return always comes home: the movement is an offset on the authored position.
  - FR: Démarrer le mouvement manuellement. Un retour d'effet revient toujours à sa place : le mouvement est un décalage appliqué à la position définie.
  - [ ] OK    Fix: 

- **`otomoStop`**
  - EN: Stop the Movement.
  - FR: Arrêter le mouvement.
  - [ ] OK    Fix: 

- **`otomoStopAll`**
  - EN: Stop All Active Movements on every effect return.
  - FR: Arrêter tous les mouvements actifs sur chaque retour d'effet.
  - [ ] OK    Fix: 

- **`otomoThreshold`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - FR: Régler le seuil de déclenchement automatique du mouvement.
  - [ ] OK    Fix: 

- **`otomoTrigger`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - FR: Démarrage manuel du déplacement, ou déclenchement automatique sur le niveau audio.
  - [ ] OK    Fix: 

- **`phaserBypass`**
  - EN: Bypass the phaser module.
  - FR: Contourner le module phaser.
  - [ ] OK    Fix: 

- **`phaserCentre`**
  - EN: Centre frequency of the allpass sweep (100 - 5000 Hz).
  - FR: Fréquence centrale du balayage passe-tout (100 - 5000 Hz).
  - [ ] OK    Fix: 

- **`phaserDepth`**
  - EN: Sweep depth of the phaser, in octaves.
  - FR: Profondeur de balayage du phaser, en octaves.
  - [ ] OK    Fix: 

- **`phaserFeedback`**
  - EN: Signed feedback around the allpass chain.
  - FR: Réinjection signée autour de la chaîne passe-tout.
  - [ ] OK    Fix: 

- **`phaserMix`**
  - EN: Dry/wet mix of the phaser (wet %).
  - FR: Mix dry/wet du phaser (% wet).
  - [ ] OK    Fix: 

- **`phaserRate`**
  - EN: LFO rate of the phaser (0.02 - 10 Hz).
  - FR: Fréquence du LFO du phaser (0,02 - 10 Hz).
  - [ ] OK    Fix: 

- **`phaserShape`**
  - EN: LFO waveform of the phaser.
  - FR: Forme d'onde du LFO du phaser.
  - [ ] OK    Fix: 

- **`phaserSpread`**
  - EN: Spread of the allpass stages around the centre, in octaves.
  - FR: Étalement des étages passe-tout autour du centre, en octaves.
  - [ ] OK    Fix: 

- **`phaserStages`**
  - EN: Number of allpass stages (4, 6, 8 or 12).
  - FR: Nombre d'étages passe-tout (4, 6, 8 ou 12).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Effects Configuration from backup file (with confirmation).
  - FR: Recharger la configuration des effets depuis le fichier de sauvegarde (avec confirmation).
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Effects Configuration from file (with confirmation).
  - FR: Recharger la configuration des effets depuis un fichier (avec confirmation).
  - [ ] OK    Fix: 

- **`reverbBypass`**
  - EN: Bypass the in-chain reverb module.
  - FR: Contourner le module de réverbération de la chaîne.
  - [ ] OK    Fix: 

- **`reverbCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - FR: Fréquence de croisement haute pour la décroissance 3 bandes (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`reverbCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - FR: Fréquence de croisement basse pour la décroissance 3 bandes (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`reverbDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 1).
  - FR: Quantité de diffusion contrôlant la densité d'échos (0 - 1).
  - [ ] OK    Fix: 

- **`reverbERLevel`**
  - EN: Level of the early reflections (-30 to +6 dB against the dry).
  - FR: Niveau des réflexions précoces (-30 à +6 dB par rapport au dry).
  - [ ] OK    Fix: 

- **`reverbERProfile`**
  - EN: Early reflections in front of the reverb: Off, Room, Chamber, Hall or Cathedral.
  - FR: Réflexions précoces devant la réverbération : Off, Room, Chamber, Hall ou Cathedral.
  - [ ] OK    Fix: 

- **`reverbMix`**
  - EN: Dry/wet mix of the reverb module (wet %).
  - FR: Mix dry/wet du module de réverbération (% wet).
  - [ ] OK    Fix: 

- **`reverbModDepth`**
  - EN: Depth of the modulation inside the reverb tank (0 - 100 %).
  - FR: Profondeur de la modulation dans le réservoir de réverbération (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbModRate`**
  - EN: Speed of the modulation inside the reverb tank (0.05 - 5 Hz).
  - FR: Vitesse de la modulation dans le réservoir de réverbération (0,05 - 5 Hz).
  - [ ] OK    Fix: 

- **`reverbModel`**
  - EN: Select the reverb algorithm behind this module: FDN, Plate, Modulated Hall or Shimmer.
  - FR: Choisir l'algorithme de réverbération de ce module : FDN, Plate, Modulated Hall ou Shimmer.
  - [ ] OK    Fix: 

- **`reverbPredelay`**
  - EN: Predelay before the reverb module's tail (0 - 250 ms).
  - FR: Prédélai avant la queue du module de réverbération (0 - 250 ms).
  - [ ] OK    Fix: 

- **`reverbRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - FR: Temps de décroissance RT60 de la réverbération (0,2 - 8,0 secondes).
  - [ ] OK    Fix: 

- **`reverbRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - FR: Multiplicateur RT60 haute fréquence (0,1 - 9,0x).
  - [ ] OK    Fix: 

- **`reverbRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - FR: Multiplicateur RT60 basse fréquence (0,1 - 9,0x).
  - [ ] OK    Fix: 

- **`reverbShimmerAmount`**
  - EN: How much of the tail is pitch-shifted (0 - 100 %).
  - FR: Part de la queue transposée en hauteur (0 - 100 %).
  - [ ] OK    Fix: 

- **`reverbShimmerPitch`**
  - EN: The interval the shimmer climbs by on every pass through the tank.
  - FR: L'intervalle dont le shimmer monte à chaque passage dans le réservoir.
  - [ ] OK    Fix: 

- **`reverbSize`**
  - EN: Room size multiplier of the reverb module (0.5 - 2.0x).
  - FR: Multiplicateur de taille de salle du module de réverbération (0,5 - 2,0x).
  - [ ] OK    Fix: 

- **`reverbTone`**
  - EN: Low-pass the reverb tail (1 - 20 kHz).
  - FR: Passe-bas sur la queue de réverbération (1 - 20 kHz).
  - [ ] OK    Fix: 

- **`reverbType`**
  - EN: Reverb preset: sets the model, the reflections and the room in one go. Editing any of them afterwards makes it Custom.
  - FR: Preset de réverbération : règle d'un coup le modèle, les réflexions et la salle. Modifier l'un d'eux ensuite le fait passer en Custom.
  - [ ] OK    Fix: 

- **`settingsFeedDevice`**
  - EN: Compute device used for the effects feed stage. Applies at the next Processing start.
  - FR: Périphérique de calcul utilisé pour l'étage d'alimentation des effets. S'applique au prochain démarrage de Processing.
  - [ ] OK    Fix: 

- **`settingsFxFeed`**
  - EN: Feed effects from each other geometrically, or through the matrix alone (no geometric delay or attenuation).
  - FR: Alimenter les effets les uns par les autres géométriquement, ou par la seule matrice (sans délai ni atténuation géométriques).
  - [ ] OK    Fix: 

- **`settingsLinkMode`**
  - EN: The link mode a NEW effects channel is stamped with (off, absolute or relative). Existing channels keep their own.
  - FR: Mode de liaison attribué à un NOUVEAU canal d'effet (off, absolu ou relatif). Les canaux existants gardent le leur.
  - [ ] OK    Fix: 

- **`settingsLinkNames`**
  - EN: Names of the eight effect link groups. Shown on the Channel Parameters combo, the Chain badge and the sends matrix.
  - FR: Noms des huit groupes de liaison d'effets. Affichés dans la liste Channel Parameters, le badge Chain et la matrice d'envois.
  - [ ] OK    Fix: 

- **`settingsLoopGuard`**
  - EN: Automatically mute an effect-to-effect feed that is running away. The one setting here that applies live.
  - FR: Coupe automatiquement une alimentation effet à effet qui s'emballe. Le seul réglage ici qui s'applique en direct.
  - [ ] OK    Fix: 

- **`settingsLoopGuardCeiling`**
  - EN: Peak level at which the loop guard trips (dBFS). Applies at the next Processing start.
  - FR: Niveau crête auquel la garde de boucle se déclenche (dBFS). S'applique au prochain démarrage de Processing.
  - [ ] OK    Fix: 

- **`settingsMaxDelay`**
  - EN: Longest delay any effects channel may buffer, in seconds; sizes every delay module. Applies at the next Processing start.
  - FR: Délai le plus long qu'un canal d'effet peut mettre en tampon, en secondes ; dimensionne tous les modules de délai. S'applique au prochain démarrage de Processing.
  - [ ] OK    Fix: 

- **`settingsRelayout`**
  - EN: Long-press to put every effect return back on the default ring around the stage. Once a return has been moved by hand, adding or removing effect channels leaves the positions alone; this also makes them follow the channel count again.
  - FR: Appui long pour replacer chaque retour d'effet sur l'anneau par défaut autour de la scène. Dès qu'un retour a été déplacé à la main, ajouter ou retirer des canaux d'effet ne touche plus aux positions ; ce bouton les fait de nouveau suivre le nombre de canaux.
  - [ ] OK    Fix: 

- **`settingsReturnCushion`**
  - EN: Blocks of cushion on the effect return rings (Auto = the ledger decides). Applies at the next Processing start.
  - FR: Blocs de coussin sur les anneaux de retour d'effet (Auto = le registre décide). S'applique au prochain démarrage de Processing.
  - [ ] OK    Fix: 

- **`settingsWorkerThreads`**
  - EN: Number of effects worker threads (-1 = automatic, the reverb-feed rule). Applies at the next Processing start.
  - FR: Nombre de threads de calcul des effets (-1 = automatique, la règle de l'alimentation réverb). S'applique au prochain démarrage de Processing.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Long-press to solo this effect return.
  - FR: Appui long pour mettre ce retour d'effet en solo.
  - [ ] OK    Fix: 

- **`soloEffects`**
  - EN: Long-press to solo the effect returns: the direct signal is muted.
  - FR: Appui long pour mettre les retours d'effets en solo : le signal direct est coupé.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Effects Configuration to file (overwrite with confirmation).
  - FR: Enregistrer la configuration des effets dans un fichier (écrasement avec confirmation).
  - [ ] OK    Fix: 

- **`tapLevel`**
  - EN: This tap's level.
  - FR: Niveau de ce tap.
  - [ ] OK    Fix: 

- **`tapTime`**
  - EN: This tap's delay time. In Pattern mode the pattern sets it and the slider follows; moving it switches to Manual, starting every tap from the pattern's times.
  - FR: Temps de délai de ce tap. En mode Pattern, le motif le fixe et le curseur suit ; le déplacer passe en mode Manual, chaque tap partant des temps du motif.
  - [ ] OK    Fix: 

- **`tremBypass`**
  - EN: Bypass the tremolo module.
  - FR: Contourner le module trémolo.
  - [ ] OK    Fix: 

- **`tremDepth`**
  - EN: Tremolo depth in dB (0 - 60 dB).
  - FR: Profondeur du trémolo en dB (0 - 60 dB).
  - [ ] OK    Fix: 

- **`tremMix`**
  - EN: Dry/wet mix of the tremolo (wet %).
  - FR: Mix dry/wet du trémolo (% wet).
  - [ ] OK    Fix: 

- **`tremRate`**
  - EN: Tremolo rate (0.05 - 20 Hz).
  - FR: Fréquence du trémolo (0,05 - 20 Hz).
  - [ ] OK    Fix: 

- **`tremShape`**
  - EN: Blend the tremolo LFO from sine (0) to triangle (1).
  - FR: Fondu du LFO du trémolo de sinus (0) à triangle (1).
  - [ ] OK    Fix: 

## `effects.labels`

- **`returnsHome`**
  - EN: An effect return always comes home: the movement travels as an offset, and the position you set is never overwritten.
  - FR: Un retour d'effet revient toujours à sa place : le mouvement est appliqué comme un décalage, et la position que vous réglez n'est jamais écrasée.
  - [ ] OK    Fix: 

## `effects.messages`

- **`assignedGroup`**
  - EN: Effect {channel} assigned to {group}
  - FR: Effet {channel} assigné à {group}
  - [ ] OK    Fix: 

- **`cleared`**
  - EN: Effect chain cleared.
  - FR: Chaîne d'effets vidée.
  - [ ] OK    Fix: 

- **`clearedAll`**
  - EN: Every effect chain cleared.
  - FR: Toutes les chaînes d'effets vidées.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Effects configuration loaded.
  - FR: Configuration des effets chargée.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Effects configuration saved.
  - FR: Configuration des effets enregistrée.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - FR: Erreur : {error}
  - [ ] OK    Fix: 

- **`groupMuteNeedsGroup`**
  - EN: This effect is not in a link group, so there is no group to mute.
  - FR: Cet effet n'est dans aucun groupe de liaison : il n'y a pas de groupe à couper.
  - [ ] OK    Fix: 

- **`relayoutDone`**
  - EN: Every effect return is back on the default ring.
  - FR: Tous les retours d'effets sont replacés sur l'anneau par défaut.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Select a project folder first.
  - FR: Sélectionnez d'abord un dossier projet.
  - [ ] OK    Fix: 

- **`unlinked`**
  - EN: Effect {channel} removed from its link group
  - FR: Effet {channel} retiré de son groupe de liaison
  - [ ] OK    Fix: 

## `effects.sends`

- **`announce.forbidden`**
  - EN: an effect cannot feed itself
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.into`**
  - EN: into effect
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.off`**
  - EN: off
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`announce.on`**
  - EN: on
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fieldClosed`**
  - EN: The channels of the matrix have changed: the level being typed was not applied.
  - FR: Les canaux de la matrice ont changé : le niveau en cours de saisie n'a pas été appliqué.
  - [ ] OK    Fix: 

- **`gesture.level`**
  - EN: Effect Send Level
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.toggle`**
  - EN: Effect Send Switch
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: Click a cell to switch a send; drag up or down to set its level (Shift = fine), or right-click to type it in dB. With the arrow keys: Enter or Space switches, + and - move the level. Rows: every input, then every effect return. Columns: every effect. The hatched diagonal is an effect feeding itself, which is refused.
  - FR: Cliquez sur une cellule pour activer ou couper un envoi ; glissez vers le haut ou le bas pour régler son niveau (Maj = fin), ou faites un clic droit pour le saisir en dB. Avec les flèches du clavier : Entrée ou Espace active ou coupe, + et - déplacent le niveau. Lignes : chaque entrée, puis chaque retour d'effet. Colonnes : chaque effet. La diagonale hachurée est un effet qui s'alimente lui-même, ce qui est refusé.
  - [ ] OK    Fix: 

## `effects.settings`

- **`note`**
  - EN: Everything here except the Loop guard switch applies at the next Processing start: the engine reads these settings when it prepares.
  - FR: Tout ce qui figure ici, sauf l'interrupteur Loop guard, s'applique au prochain démarrage de Processing : le moteur lit ces réglages quand il se prépare.
  - [ ] OK    Fix: 

## `eq.status`

- **`off`**
  - EN: EQ OFF
  - FR: EQ DÉSACTIVÉ
  - [ ] OK    Fix: 

- **`on`**
  - EN: EQ ON
  - FR: EQ ACTIVÉ
  - [ ] OK    Fix: 

## `fileManager.dialogs`

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - FR: Sélectionner le dossier de projet
  - [ ] OK    Fix: 

## `fileManager.errors`

- **`backupFailed`**
  - EN: Could not back up {file} into {folder}, so it was not saved: the file on disk is unchanged.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`backupNotFound`**
  - EN: Backup not found
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`channelListMismatchNotConfirmed`**
  - EN: Load refused: the channel list in {path} differs from this session and the load was not confirmed.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configStateInvalid`**
  - EN: Config state is invalid
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedApply`**
  - EN: Failed to apply: {sections}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedCreateFolder`**
  - EN: Failed to create project folder: {path}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedCreateValueTree`**
  - EN: Failed to create ValueTree from XML: {path}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedCreateXML`**
  - EN: Failed to create XML from state
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedParseXML`**
  - EN: Failed to parse XML file: {path}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`failedWriteFile`**
  - EN: Failed to write file: {path}. The file on disk is unchanged.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`fileNotFound`**
  - EN: File not found: {path}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`invalidConfigStructure`**
  - EN: Invalid configuration file structure
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noEffectDataInFile`**
  - EN: No effects data found in file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noInputDataInFile`**
  - EN: No input data found in file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noInputDataInSnapshot`**
  - EN: No input data in snapshot
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noLFOPresetDataInFile`**
  - EN: No LFO preset data found in file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noNetworkDataInFile`**
  - EN: No network data found in file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noNetworkSections`**
  - EN: No network sections found in file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noOutputDataInFile`**
  - EN: No output data found in file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noProjectFolder`**
  - EN: No project folder specified
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noReverbDataInFile`**
  - EN: No reverb data found in file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noScopeDataInTemplate`**
  - EN: No scope data found in template file
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noSystemDataInFile`**
  - EN: No valid system data found in file: {path}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`noValidProjectFolder`**
  - EN: No valid project folder
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixEffects`**
  - EN: Effects: 
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixInputs`**
  - EN: Inputs: 
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixNetwork`**
  - EN: Network: 
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixOutputs`**
  - EN: Outputs: 
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixReverbs`**
  - EN: Reverbs: 
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`prefixSystem`**
  - EN: System: 
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reservedSnapshotName`**
  - EN: Not a usable snapshot name: {name}. Windows reserves it for a device (CON, PRN, AUX, NUL, COM1-9, LPT1-9), or it holds one of < > " | ? * or a control character.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`snapshotDoesNotExist`**
  - EN: Snapshot does not exist
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot not found
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`snapshotNotFoundNamed`**
  - EN: Snapshot not found: {name}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`unusableSnapshotName`**
  - EN: Not a usable snapshot name: {name}. A name cannot contain /, \ or :
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `fileManager.warnings`

- **`listsDiffer`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check their hardware patch, then store the complete config.
  - FR: system.xml et {file} n'ont pas la même liste de canaux ({channels}). Le spectacle les a tous : vérifiez leur patch matériel, puis enregistrez la configuration complète.
  - [ ] OK    Fix: 

- **`listsDifferNoPatch`**
  - EN: system.xml and {file} list different channels ({channels}). The show has them all: check them, then store the complete config.
  - FR: system.xml et {file} n'ont pas la même liste de canaux ({channels}). Le spectacle les a tous : vérifiez-les, puis enregistrez la configuration complète.
  - [ ] OK    Fix: 

- **`noLastShow`**
  - EN: No show is opened: there is no last show to open.
  - FR: Aucun spectacle n'est ouvert : il n'y a pas de dernier spectacle à ouvrir.
  - [ ] OK    Fix: 

- **`noShowAt`**
  - EN: No show is opened: there is none at {path}
  - FR: Aucun spectacle n'est ouvert : il n'y en a pas à {path}
  - [ ] OK    Fix: 

- **`notOpened`**
  - EN: (not opened)
  - FR: (pas ouvert)
  - [ ] OK    Fix: 

## `headTrackerSetup`

- **`checkingDongle`**
  - EN: Written. Waiting for the dongle to answer...
  - FR: Écrit. En attente de la réponse du dongle...
  - [ ] OK    Fix: 

- **`checkingUnit`**
  - EN: Written. Waiting for the dongle to hear the head unit...
  - FR: Écrit. En attente que le dongle entende l'unité de tête...
  - [ ] OK    Fix: 

- **`dongleCurrent`**
  - EN: Dongle: firmware {version}
  - FR: Dongle : firmware {version}
  - [ ] OK    Fix: 

- **`dongleIncompatible`**
  - EN: The connected dongle does not work with this app. Set it up again.
  - FR: Le dongle branché ne fonctionne pas avec cette application. Préparez-le à nouveau.
  - [ ] OK    Fix: 

- **`dongleOther`**
  - EN: Dongle: firmware {version}. This app brings {wanted}: set the dongle up again, and all head units too.
  - FR: Dongle : firmware {version}. Cette application fournit {wanted} : préparez à nouveau le dongle et toutes les unités de tête.
  - [ ] OK    Fix: 

- **`dongleSilent`**
  - EN: The firmware is written, but the dongle does not answer. Disconnect it, connect it again, and close other programs that use it.
  - FR: Le firmware est écrit, mais le dongle ne répond pas. Débranchez-le, rebranchez-le et fermez les autres programmes qui l'utilisent.
  - [ ] OK    Fix: 

- **`dongleWorks`**
  - EN: The dongle works, with firmware {version}. Label it, because all boards look the same. Now set up the head units.
  - FR: Le dongle fonctionne, avec le firmware {version}. Étiquetez-le, car toutes les cartes se ressemblent. Préparez maintenant les unités de tête.
  - [ ] OK    Fix: 

- **`found`**
  - EN: Board found on {drive}. What should it be?
  - FR: Carte trouvée sur {drive}. Que doit-elle devenir ?
  - [ ] OK    Fix: 

- **`foundNoSensor`**
  - EN: Board found on {drive}. It has no motion sensor, so it can only be a dongle.
  - FR: Carte trouvée sur {drive}. Elle n'a pas de capteur de mouvement et ne peut être qu'un dongle.
  - [ ] OK    Fix: 

- **`intro`**
  - EN: Makes a Seeed XIAO nRF52840 Sense into the dongle, which stays on the computer, or into a head unit. Connect one board by USB and press its reset button (RST) twice quickly.
  - FR: Fait d'une Seeed XIAO nRF52840 Sense le dongle, qui reste sur l'ordinateur, ou une unité de tête. Branchez une carte en USB et appuyez deux fois rapidement sur son bouton de réinitialisation (RST).
  - [ ] OK    Fix: 

- **`noDongle`**
  - EN: No dongle connected.
  - FR: Aucun dongle branché.
  - [ ] OK    Fix: 

- **`noDrive`**
  - EN: If no board is found, try another USB cable: many only carry power.
  - FR: Si aucune carte n'est trouvée, essayez un autre câble USB : beaucoup ne transportent que l'alimentation.
  - [ ] OK    Fix: 

- **`noUnits`**
  - EN: No head unit is heard. One with other firmware may not be: set it up again.
  - FR: Aucune unité de tête n'est entendue. Une unité avec un autre firmware peut ne pas l'être : préparez-la à nouveau.
  - [ ] OK    Fix: 

- **`notChecked`**
  - EN: The firmware is written, but could not be checked: no dongle was connected. With one, the head unit appears below.
  - FR: Le firmware est écrit, mais n'a pas pu être vérifié : aucun dongle n'était branché. Avec un dongle, l'unité de tête apparaît ci-dessous.
  - [ ] OK    Fix: 

- **`otherBoard`**
  - EN: The board on {drive} is not a XIAO nRF52840 ({board}).
  - FR: La carte sur {drive} n'est pas une XIAO nRF52840 ({board}).
  - [ ] OK    Fix: 

- **`otherDongle`**
  - EN: The firmware is written, but the dongle that answers has firmware {version}. Is another dongle connected?
  - FR: Le firmware est écrit, mais le dongle qui répond a le firmware {version}. Un autre dongle est-il branché ?
  - [ ] OK    Fix: 

- **`receiverOff`**
  - EN: USB head trackers are switched off in the settings file (headtrackUsbEnabled).
  - FR: Les suivis de tête USB sont désactivés dans le fichier de réglages (headtrackUsbEnabled).
  - [ ] OK    Fix: 

- **`several`**
  - EN: More than one board is in setup mode. Leave only one connected.
  - FR: Plusieurs cartes sont en mode préparation. N'en laissez qu'une branchée.
  - [ ] OK    Fix: 

- **`unitSilent`**
  - EN: The firmware is written, but the dongle does not hear the head unit. Keep it powered and near the dongle, and try again.
  - FR: Le firmware est écrit, mais le dongle n'entend pas l'unité de tête. Gardez-la alimentée et près du dongle, puis réessayez.
  - [ ] OK    Fix: 

- **`unitSilentOldDongle`**
  - EN: The firmware is written, but the dongle has firmware {version} and may not hear the head unit. Set up the dongle with {wanted} too.
  - FR: Le firmware est écrit, mais le dongle a le firmware {version} et peut ne pas entendre l'unité de tête. Préparez aussi le dongle avec {wanted}.
  - [ ] OK    Fix: 

- **`unitWorks`**
  - EN: Head unit {unit} works, with firmware {version}. Label it with this name: it is now in the Head Tracking list.
  - FR: L'unité de tête {unit} fonctionne, avec le firmware {version}. Étiquetez-la avec ce nom : elle est maintenant dans la liste Head Tracking.
  - [ ] OK    Fix: 

- **`unitsHeard`**
  - EN: Head units heard: {units}
  - FR: Unités de tête entendues : {units}
  - [ ] OK    Fix: 

- **`versionNote`**
  - EN: This app brings firmware {version}. Set up the dongle and all head units with it: boards with different firmware may not hear each other.
  - FR: Cette application fournit le firmware {version}. Préparez le dongle et toutes les unités de tête avec lui : des cartes dont le firmware diffère peuvent ne pas s'entendre.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for a board in setup mode...
  - FR: En attente d'une carte en mode préparation...
  - [ ] OK    Fix: 

- **`writeFailed`**
  - EN: The firmware could not be written ({reason}). Press the board's reset button twice quickly and try again.
  - FR: Le firmware n'a pas pu être écrit ({reason}). Appuyez deux fois rapidement sur le bouton de réinitialisation de la carte et réessayez.
  - [ ] OK    Fix: 

- **`writing`**
  - EN: Writing the firmware. Leave the board connected...
  - FR: Écriture du firmware. Laissez la carte branchée...
  - [ ] OK    Fix: 

## `help.admOsc`

- **`body`**
  - EN: ADM-OSC is a protocol aiming to improve interoperability for spatial sound. It sends Cartesian positions (X, Y, Z) or polar values (AED for Azimuth, Elevation, Distance) from the console or from a DAW's automation curves.\nData is sent normalised:\n- between -1.0 and 1.0 for X, Y and Z;\n- between 0.0 to 1.0 for distance,\n- between -180° to 180° for Azimuth\n- between -90° to 90° for elevation.\nThe origin point can be moved and the mapping can also be adjusted in different segments for the inner and outer parts of the stage.\nWhen dragging the handles on the graphs, holding the shift key will apply symmetrical adjustments on the opposite side.
  - FR: Mappings ADM-OSC\n\nADM-OSC est un protocole visant à améliorer l'interopérabilité du son spatialisé. Il envoie des positions cartésiennes (X, Y, Z) ou des valeurs polaires (AED pour Azimut, Élévation, Distance) depuis la console ou les courbes d'automation d'un DAW.\nLes données sont envoyées normalisées :\n- entre -1.0 et 1.0 pour X, Y et Z ;\n- entre 0.0 et 1.0 pour la distance,\n- entre -180° et 180° pour l'azimut\n- entre -90° et 90° pour l'élévation.\nLe point d'origine peut être déplacé et le mapping peut aussi être ajusté en différents segments pour les parties intérieure et extérieure de la scène.\nEn glissant les poignées sur les graphiques, maintenir la touche Maj applique des ajustements symétriques du côté opposé.
  - [ ] OK    Fix: 

- **`title`**
  - EN: ADM-OSC Mappings
  - FR: ADM-OSC Mappings
  - [ ] OK    Fix: 

## `help.automOtion`

- **`body`**
  - EN: One time movement can also be programmed and triggered manually or triggered by sound level.\nThe coordinates are either relative from the start position or absolute relative to the origin point.\nThe input can either stay at the end position or revert to the starting position.\nInput position cannot be changed while the input is moving this way, but interacting with the input will change the position offset of the input instead.\nFor audio level triggering select the sound level above which the movement will start. When the sound drops below the reset level the movement will be rearmed, ready to be triggered again. New movement automation will not be possible while the input is moving.
  - FR: Un mouvement unique peut être programmé et déclenché manuellement ou par le niveau sonore.\nLes coordonnées sont soit relatives depuis la position de départ, soit absolues par rapport au point d'origine.\nL'entrée peut rester à la position finale ou revenir à la position de départ.\nLa position ne peut pas être modifiée pendant le mouvement, mais interagir avec l'entrée modifiera son décalage de position.\nPour le déclenchement par niveau audio, sélectionnez le seuil au-dessus duquel le mouvement démarrera. Quand le son descend sous le niveau de réinitialisation, le mouvement sera réarmé.
  - [ ] OK    Fix: 

- **`title`**
  - EN: AutomOtion
  - FR: AutomOtion
  - [ ] OK    Fix: 

## `help.binaural`

- **`body`**
  - EN: The Binaural renderer is used for:\n- listening to a rough spatial mix on headphones,\n- creating a mix for stereo output,\n- listening to a single soloed track through the spatial processing.\nThis may take the place of your master mix if it's only feeding headphones and media mix.\n\nRender Mode selects the algorithm: ORTF (legacy) emulates a virtual microphone pair; Structural HRTF is a parametric head model (adjust Head Radius to your head); SOFA file renders measured HRTFs — the built-in SADIE II KU100 set or your own SOFA files imported into the project.\n\nOrbit and Head Yaw are two different things, and it matters. Orbit is WHERE YOU SIT: it moves the listener around a circle of Listener Distance about the stage origin, always facing the origin. It does not turn your head — it walks you around the room, so every source changes distance and gets louder or quieter. Head Yaw turns you on the spot from that seat. The Map shows the listener as a head glyph so you can see which one you moved.\n\nHead Tracking rotates the scene with your head so it stays anchored to the stage. Select Webcam (camera-based, no extra hardware) or, when a USB receiver is connected, a head tracker itself — every tracker in range appears as its own entry. Look at the stage center and press Set Zero to calibrate; the Head Yaw dial and the live readout below the selector both follow the tracker. Yaw is measured from your seat, so zero always means facing the origin and changing Orbit re-aims the tracker's zero with you. Manual orientation uses the yaw/pitch/roll values from the Listener Geometry panel (head glyph button) instead.\n\nIn the HRTF modes the spatialised reverb is also rendered at the node positions (studio preview only, balanced by the reverb level); the listener placement (orbit, sideways offset, ear height) lives in the Listener Geometry panel. Note ORTF (legacy) ignores the sideways offset and ear height and always uses 1.5 m, so switching between it and an HRTF mode can move the listener. Delay and level settings allow you to eventually match the sound at the FOH position.
  - FR: Le rendu binaural sert à :\n- écouter un mix spatial approximatif au casque,\n- créer un mix pour une sortie stéréo,\n- écouter une piste solotée à travers le traitement spatial.\nIl peut remplacer votre mix master s'il n'alimente que le casque et le mix média.\n\nRender Mode choisit l'algorithme : ORTF (legacy) émule une paire de microphones virtuelle ; Structural HRTF est un modèle paramétrique de la tête (ajustez Head Radius à la vôtre) ; SOFA file rend des HRTF mesurées — le jeu SADIE II KU100 intégré ou vos propres fichiers SOFA importés dans le projet.\n\nOrbit et Head Yaw sont deux choses différentes, et cela compte. Orbit, c'est OÙ VOUS ÊTES ASSIS : elle déplace l'auditeur sur un cercle de rayon Listener Distance autour de l'origine de la scène, toujours face à l'origine. Elle ne tourne pas votre tête — elle vous promène dans la salle, donc chaque source change de distance et devient plus forte ou plus faible. Head Yaw tourne la tête sur place depuis ce siège. La Map montre l'auditeur sous forme de tête pour voir lequel des deux vous avez déplacé.\n\nHead Tracking fait tourner la scène avec votre tête pour qu'elle reste ancrée à la scène réelle. Choisissez Webcam (par caméra, sans matériel supplémentaire) ou, si un récepteur USB est connecté, un suivi de tête matériel — chaque suivi à portée apparaît comme une entrée distincte. Regardez le centre de la scène et appuyez sur Set Zero pour calibrer ; le bouton Head Yaw et l'affichage en direct sous le sélecteur suivent tous deux le suivi. Yaw est mesuré depuis votre siège : zéro signifie toujours face à l'origine, et changer Orbit recale avec vous le zéro du suivi. L'orientation manuelle utilise à la place les valeurs yaw/pitch/roll du panneau Listener Geometry (bouton en forme de tête).\n\nEn modes HRTF, la réverbération spatialisée est aussi rendue aux positions des nœuds (aperçu studio uniquement, équilibré par le niveau de réverb) ; le placement de l'auditeur (orbit, décalage latéral, hauteur des oreilles) se trouve dans le panneau Listener Geometry. Notez qu'ORTF (legacy) ignore le décalage latéral et la hauteur des oreilles et utilise toujours 1,5 m : passer de ce mode à un mode HRTF peut donc déplacer l'auditeur. Les réglages de délai et de niveau permettent de faire correspondre le son à la position FOH.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Binaural Renderer
  - FR: Binaural Renderer
  - [ ] OK    Fix: 

## `help.clusters`

- **`body`**
  - EN: Clusters are groups of inputs that can be manipulated and animated as a whole.\nEach input can only be part of one cluster.\nEach cluster can only have one input with tracking fully enabled. Then this input will become the reference points for the cluster.\nIf no input with tracking is part of the cluster then there are two modes for the reference point of the cluster. Either the first input assigned in the list becomes the reference or the barycentre, in other words the center of gravity or the middle of the shape formed by the assigned inputs.\nAll inputs of the clusters can be moved by dragging the reference point. The individual inputs (other than a first input that would be a reference point) can still be adjusted individually. Dragging an input with tracking activated that is also a reference point for a cluster will affect its position offset and the position of the other inputs of the cluster normally.\nAll inputs in a cluster can be rotated or scaled around the reference point.\nAll clusters can be assigned an animation via an LFO. The positions X, Y and Z, the rotation and scale of the cluster can be controlled. The LFO has a period and a phase setting. Each individual parameter has shape, amplitude, rate and phase. The LFO settings can be assigned to pads for a quick recall. A right click will store the LFO parameters to a pad. Double clicking the top of the pad will allow to edit the name of the preset. Clicking or tapping a pad will recall the settings whether the LFO is running or not, but it will not start it if is isn't. A double click/tap will load and start the LFO.\nAll input clusters share the same set of LFO presets.
  - FR: Les clusters sont des groupes d'entrées qui peuvent être manipulés et animés en tant qu'ensemble.\nChaque entrée ne peut faire partie que d'un seul cluster.\nChaque cluster ne peut avoir qu'une seule entrée avec le tracking pleinement activé. Cette entrée devient alors le point de référence du cluster.\nSi aucune entrée avec tracking ne fait partie du cluster, il y a deux modes de point de référence : soit la première entrée de la liste, soit le barycentre, c'est-à-dire le centre de gravité des entrées assignées.\nToutes les entrées du cluster peuvent être déplacées en glissant le point de référence. Les entrées individuelles peuvent toujours être ajustées séparément. Glisser une entrée avec le tracking activé qui est aussi un point de référence affectera son décalage de position et la position des autres entrées du cluster normalement.\nToutes les entrées d'un cluster peuvent être tournées ou mises à l'échelle autour du point de référence.\nTous les clusters peuvent recevoir une animation via un LFO. Les positions X, Y, Z, la rotation et l'échelle peuvent être contrôlées. Les réglages LFO peuvent être assignés à des pads pour un rappel rapide. Un clic droit stockera les paramètres LFO dans un pad. Un double-clic sur le haut du pad permet d'éditer le nom du preset. Un clic ou un tap rappellera les réglages que le LFO soit en cours ou non, mais ne le démarrera pas s'il ne l'est pas. Un double clic/tap chargera et démarrera le LFO.\nTous les clusters partagent le même ensemble de presets LFO.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Clusters
  - FR: Clusters
  - [ ] OK    Fix: 

## `help.diagnostics`

- **`body`**
  - EN: The diagnostic tools are hidden by default: long-press the Diagnostics button below to show or hide them. They appear automatically when the previous session did not shut down cleanly.\nTo send feedback or report a problem, click Report Issue: it opens the project's GitHub issue tracker in your browser. Describe what happened, what you expected and the steps to reproduce it, then attach the exported diagnostic data.\nExport Logs copies the useful data to a WFS-DIY-logs folder at the location you choose: the logs of the current and up to five previous sessions, plus the application settings file. Attach this folder (or a zip of it) to your report.\nThe session logs contain start-up information (application version, operating system, CPU, channel counts), project loading, network activity and errors. No audio is ever recorded.\nOpen Log Folder shows the raw session logs on disk (the WFS-DIY/logs folder in the user application data directory), useful to find a specific session.\nCopy System Info puts a short summary on the clipboard — application version, operating system, CPU and the current audio device with its sample rate and buffer size — ready to paste into an issue.
  - FR: Les outils de diagnostic sont masqués par défaut : un appui long sur le bouton Diagnostic ci-dessous les affiche ou les masque. Ils apparaissent automatiquement si la session précédente ne s'est pas terminée proprement.\nPour envoyer un retour ou signaler un problème, cliquez sur « Signaler un problème » (Report Issue) : le suivi des tickets GitHub du projet s'ouvre dans votre navigateur. Décrivez ce qui s'est passé, ce que vous attendiez et les étapes pour reproduire le problème, puis joignez les données de diagnostic exportées.\n« Exporter les journaux » (Export Logs) copie les données utiles dans un dossier WFS-DIY-logs à l'emplacement de votre choix : les journaux de la session en cours et jusqu'à cinq sessions précédentes, plus le fichier de réglages de l'application. Joignez ce dossier (ou un zip de celui-ci) à votre rapport.\nLes journaux de session contiennent les informations de démarrage (version de l'application, système d'exploitation, CPU, nombre de canaux), le chargement des projets, l'activité réseau et les erreurs. Aucun audio n'est jamais enregistré.\n« Ouvrir le dossier des journaux » (Open Log Folder) affiche les journaux bruts sur le disque (dossier WFS-DIY/logs des données d'application de l'utilisateur), utile pour retrouver une session précise.\n« Copier les infos système » (Copy System Info) place un court résumé dans le presse-papiers — version de l'application, système d'exploitation, CPU et périphérique audio actuel avec sa fréquence d'échantillonnage et sa taille de tampon — prêt à coller dans un ticket.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Diagnostics & Feedback
  - FR: Diagnostic et retours
  - [ ] OK    Fix: 

## `help.effects`

- **`body`**
  - EN: An effects channel is a chain of eleven modules (distortion, two EQs, two dynamics, chorus/flanger, phaser, tremolo, reverb, multitap delay, bitcrusher) fed by inputs and by other effects through the sends matrix. Its output is a RETURN placed on the stage like an input: it renders through the WFS arrays from its own position, with the same feed orientation, attenuation law and mutes an input has.\nThe header mirrors the Reverb tab: channel selector, name, map visibility, Edit on Map, Solo Effects, Mute, Solo and the emergency Clear (long-press; hold Ctrl to clear every chain). The three dots are the engine's word on this channel: loop guard tripped, part of a feedback cycle, fed by an input (the entry point of its bunch).\nLink groups are not like reverbs, which are one system: a channel in a group shares its chain (order, bypasses, module parameters) with the other members by each member's link mode - Absolute copies, Relative keeps the offset, Off receives nothing - while its movements, sends, mutes and position never propagate. Ctrl-drag any control to edit this channel alone. Mute Group mutes every member once and leaves each independently editable.
  - FR: Un canal d'effet est une chaîne de onze modules (distorsion, deux EQ, deux dynamiques, chorus/flanger, phaser, trémolo, réverbération, délai multi-taps, bitcrusher) alimentée par les entrées et par d'autres effets via la matrice d'envois. Sa sortie est un RETOUR placé sur scène comme une entrée : il est rendu par les réseaux WFS depuis sa propre position, avec la même orientation, la même loi d'atténuation et les mêmes mutes qu'une entrée.\nL'en-tête reprend celui de l'onglet Reverb : sélecteur de canal, nom, visibilité sur la carte, Edit on Map, Solo Effects, Mute, Solo et Clear d'urgence (appui long ; maintenir Ctrl pour vider toutes les chaînes). Les trois voyants donnent l'état du moteur pour ce canal : garde de boucle déclenchée, membre d'une boucle de réinjection, alimenté par une entrée (point d'entrée de son groupe d'effets).\nLes groupes de liaison ne sont pas comme les réverbs, qui forment un seul système : un canal d'un groupe partage sa chaîne (ordre, bypass, paramètres des modules) avec les autres membres selon le mode de liaison de chacun — Absolute copie, Relative conserve l'écart, Off ne reçoit rien — tandis que ses mouvements, envois, mutes et position ne se propagent jamais. Ctrl-glisser un contrôle pour ne modifier que ce canal. Mute Group coupe chaque membre une fois et laisse chacun modifiable séparément.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects
  - FR: Effets
  - [ ] OK    Fix: 

## `help.effectsChain`

- **`body`**
  - EN: The strip shows the eleven modules in their current order: click a tile to edit that module, drag it left or right to move it in the chain. The dot on a tile says whether the module is ON, the bar shows its output level (gain reduction for Dynamics). The badge above says who else hears an edit; beside it the chain bypass (click-free, latency held) and the chain's latency.\nEach module's controls come from the CSV that documents them. The EQs add an interactive display and six band strips with Flatten and per-band Reset long-presses; the Dynamics add a gain-reduction meter; the delay adds its eight tap rows (dormant taps and Pattern-mode times dimmed); the reverb adds models and presets: the Model menu picks the reverb itself (FDN, Plate, Modulated Hall or Shimmer) and only that model's controls are shown, and a preset sets the model, the early reflections and the room at once - editing any of those values turns it back to Custom, while Tone and Mix stay as you set them.
  - FR: La bande montre les onze modules dans leur ordre actuel : cliquez sur une tuile pour modifier ce module, glissez-la à gauche ou à droite pour la déplacer dans la chaîne. Le voyant d'une tuile indique si le module est ON, la barre montre son niveau de sortie (réduction de gain pour Dynamics). Le badge au-dessus indique qui d'autre entend une modification ; à côté, le bypass de la chaîne (sans clic, latence conservée) et la latence de la chaîne.\nLes contrôles de chaque module proviennent du CSV qui les documente. Les EQ ajoutent un affichage interactif et six bandes avec Flatten et Reset par appui long sur chaque bande ; les Dynamics ajoutent un vumètre de réduction de gain ; le délai ajoute ses huit lignes de taps (taps dormants et temps du mode Pattern atténués) ; la réverbération ajoute modèles et presets : le menu Model choisit la réverbération elle-même (FDN, Plate, Modulated Hall ou Shimmer) et seuls les contrôles de ce modèle sont affichés, et un preset règle d'un coup le modèle, les réflexions précoces et la salle - modifier l'une de ces valeurs le repasse en Custom, tandis que Tone et Mix restent tels que vous les avez réglés.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Chain
  - FR: Chaîne d'effets
  - [ ] OK    Fix: 

## `help.effectsMovements`

- **`body`**
  - EN: The LFO and AutomOtion of an effect return, laid out as the Inputs tab lays out the same two blocks. Both travel as OFFSETS the calculation engine adds to the authored position, and the two add to each other: the return always comes home, and the position you set is never overwritten.\nThere is no Stay/Return (a movement that ended somewhere else would move the room itself), no gyrophone (a return has no brightness cone to rotate) and no jitter. The feed geometry follows the base position; only the return follows base + offsets.
  - FR: Le LFO et l'AutomOtion d'un retour d'effet, disposés comme l'onglet Inputs dispose ces deux mêmes blocs. Les deux voyagent comme des DÉCALAGES que le moteur de calcul ajoute à la position définie, et les deux s'additionnent : le retour revient toujours à sa place, et la position que vous réglez n'est jamais écrasée.\nIl n'y a pas de Stay/Return (un mouvement qui finirait ailleurs déplacerait la salle elle-même), pas de gyrophone (un retour n'a pas de cône de brillance à faire tourner) et pas de gigue. La géométrie de l'alimentation suit la position de base ; seul le retour suit base + décalages.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Movements
  - FR: Mouvements des effets
  - [ ] OK    Fix: 

## `help.effectsSends`

- **`body`**
  - EN: The whole sends matrix, not one row: every input and every effect return as a source row, every effect as a destination column. Click a cell to switch a send, drag up or down to set its level (Shift = fine), right-click to type the level in dB, use the wheel to nudge. The hatched diagonal is an effect feeding itself, which is refused.\nThe selected effect's column is highlighted and the two buttons switch every send into it. A green badge marks a column fed by an input - the entry point of its bunch - and an amber one a column inside a feedback cycle. The loop guard (Settings) mutes a feed that runs away; Clear on the header flushes a chain that already has.
  - FR: Toute la matrice d'envois, pas une seule ligne : chaque entrée et chaque retour d'effet en ligne source, chaque effet en colonne destination. Cliquez sur une cellule pour activer ou couper un envoi, glissez vers le haut ou le bas pour régler son niveau (Maj = fin), faites un clic droit pour saisir le niveau en dB, utilisez la molette pour l'ajuster. La diagonale hachurée est un effet qui s'alimente lui-même, ce qui est refusé.\nLa colonne de l'effet sélectionné est mise en évidence et les deux boutons activent ou coupent tous les envois vers elle. Un badge vert marque une colonne alimentée par une entrée - le point d'entrée de son groupe - et un badge ambre une colonne située dans un cycle de réinjection. La garde de boucle (Settings) coupe une alimentation qui s'emballe ; Clear dans l'en-tête vide une chaîne qui a déjà dérapé.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Matrix
  - FR: Matrice des effets
  - [ ] OK    Fix: 

## `help.effectsSettings`

- **`body`**
  - EN: The nine settings every effects channel shares: the eight link-group names and the mode a NEW channel is stamped with; whether effects feed each other geometrically or through the matrix alone; the worker threads, the return cushion, the loop guard and its ceiling, the longest delay any chain may buffer, and the compute device of the feed stage.\nEverything here except the loop-guard switch applies at the next Processing start, because the engine reads these settings when it prepares. Re-layout (long-press) lays every effect return out on the default ring again and hands the positions back to the application.
  - FR: Les neuf réglages que partagent tous les canaux d'effets : les noms des huit groupes de liaison et le mode attribué à un NOUVEAU canal ; si les effets s'alimentent mutuellement de façon géométrique ou par la seule matrice ; les threads de calcul, le coussin de retour, la garde de boucle et son plafond, le délai le plus long qu'une chaîne peut mettre en tampon, et le périphérique de calcul de l'étage d'alimentation.\nTout ce qui figure ici, sauf l'interrupteur de la garde de boucle, s'applique au prochain démarrage de Processing, car le moteur lit ces réglages quand il se prépare. Re-layout (appui long) replace chaque retour d'effet sur l'anneau par défaut et rend les positions à l'application.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effects Settings
  - FR: Paramètres des effets
  - [ ] OK    Fix: 

## `help.floorReflections`

- **`body`**
  - EN: Simulating the floor reflections improves the naturalness of the sound. We don't expect sounds to play in a soundproof anechoic chamber. This setting helps recreate the expected floor reflections.\nThe level of the floor reflections can be adjusted as well as the low cut and the high frequency shelf filters. Diffusion adds a bit of chaos to simulate the unevenness of the floor.
  - FR: Réflexions du Sol\n\nSimuler les réflexions du sol améliore le naturel du son. On ne s'attend pas à ce que les sons soient diffusés dans une chambre anéchoïque insonorisée. Ce réglage aide à recréer les réflexions du sol attendues.\nLe niveau des réflexions du sol peut être ajusté ainsi que les filtres coupe-bas et le shelf hautes fréquences. La diffusion ajoute un peu de chaos pour simuler les irrégularités du sol.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Floor Reflections
  - FR: Floor Reflections
  - [ ] OK    Fix: 

## `help.gradientMap`

- **`body`**
  - EN: Gradient maps allow to control attenuation, height and high frequency filtering (shelf with a smooth slope centered at 1kHz) depending on the X, Y position. For example, you can fade out a sound when entering a certain zone, you can have high frequency roll-off when moving away from the front of the stage, you can automatically adjust the height of an actor even when they are standing on elevated platforms without having to control height manually.\nThere are three layers for attenuation, height and HF shelf. They can be toggled on and off and they also can be hidden. The focused layer will look dimmed if disabled. Unfocused layers will look dimmed if active and only the shape outlines will be visible if they are deactivated.\nEach layer has a mapping control for white and black to adjust the range of the effect. The curve setting adjusts the transition.\nEach layer can have editable shapes (rectangle, ellipse or polygon) with either a single shade of grey, a linear gradient or a radial gradient. End points of the gradients can be adjusted.\nWhen creating a polygon click for each corner. Double-clicking will create a last corner and close the shape.\nDouble-clicking an existing point on a rectangle or a polygon will remove this corner. Double-clicking on a side will add a new point.\nThe scale and rotation of each shape can be edited for its center or from the origin point.\nWhen enabled the corner points of the rectangles and polygons can also be edited individually.\nShapes and layers can be copied to another layer on the same input or any other input.\nGradient map settings are stored in the input files.
  - FR: Cartes de Gradient\n\nLes cartes de gradient permettent de contrôler l'atténuation, la hauteur et le filtrage haute fréquence (shelf avec une pente douce centrée à 1kHz) en fonction de la position X, Y. Par exemple, vous pouvez atténuer un son en entrant dans une zone, appliquer un roll-off haute fréquence en s'éloignant de l'avant-scène, ou ajuster automatiquement la hauteur d'un acteur sur des plateformes surélevées.\nTrois couches sont disponibles : atténuation, hauteur et shelf HF. Elles peuvent être activées/désactivées et masquées. La couche active apparaît atténuée si désactivée. Les couches non focalisées apparaissent atténuées si actives.\nChaque couche a un contrôle de mapping blanc et noir pour ajuster la plage de l'effet. Le réglage de courbe ajuste la transition.\nChaque couche peut avoir des formes éditables (rectangle, ellipse ou polygone) avec un gris uni, un gradient linéaire ou radial.\nPour créer un polygone, cliquez pour chaque coin. Double-cliquez pour fermer la forme.\nDouble-cliquer sur un point existant le supprime. Double-cliquer sur un côté ajoute un nouveau point.\nL'échelle et la rotation de chaque forme peuvent être éditées depuis son centre ou depuis l'origine.\nLes formes et couches peuvent être copiées vers une autre couche.\nLes réglages sont stockés dans les fichiers d'entrée.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Gradient Maps
  - FR: Gradient Maps
  - [ ] OK    Fix: 

## `help.inputAdvanced`

- **`body`**
  - EN: - Sidelines and Fringe enable muting when an input comes close to the limits of a rectangular stage (except downstage).\n- Tracking can be enabled and the ID of the tracker can be selected. The amount of smoothing on the position can also be adjusted.\n- Maximum Speed can be engaged and the speed limit adjusted. The system will apply a gradual acceleration and deceleration when the movement starts and finishes. When Path is enabled, the system will track the path followed by the input and will not go in a straight line to the final position. This is especially handy if movements have to be operated manually.\n- Height Factor lets you work in 2D, when set to 0%, or full 3D, when set at 100%, and anything in between. It's the ratio of the height in the level and delay calculations. If you wish to use floor reflections, set it to 100% and use the parallax correction of the output parameters.
  - FR: - Les Lignes latérales et la Marge permettent le mute quand une entrée s'approche des limites d'une scène rectangulaire (sauf côté public).\n- Le Tracking peut être activé et l'ID du tracker sélectionné. Le lissage de la position peut aussi être ajusté.\n- La Vitesse Maximum peut être engagée et la limite de vitesse ajustée. Le système appliquera une accélération et décélération graduelles au début et à la fin du mouvement. Quand le mode Trajectoire est activé, le système suivra le chemin emprunté par l'entrée et n'ira pas en ligne droite vers la position finale. C'est particulièrement utile si les mouvements doivent être opérés manuellement.\n- Le Facteur de Hauteur permet de travailler en 2D, quand réglé à 0%, ou en 3D complet, quand réglé à 100%, et tout entre les deux. C'est le ratio de la hauteur dans les calculs de niveau et de délai. Si vous souhaitez utiliser les Floor Reflections, réglez-le à 100% et utilisez la correction de parallaxe des paramètres de sortie.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Controls
  - FR: Contrôles avancés
  - [ ] OK    Fix: 

## `help.inputBasic`

- **`body`**
  - EN: Inputs have a wide variety of settings to account for different situations necessitating realistic sound reinforcement or creative tools for sound design.\n- Input level can be adjusted.\n- Inputs can be delayed or they can try to take into account specific latency (digital processing of wireless transmission or digital effects) and compensate for it to better align the amplification and the acoustic sound.\n- Minimal Latency can be toggled instead of Acoustic Precedence. On the other hand this tries to let the sound out through the system as soon as possible. The system scans this input's feeds to the outputs for lowest delay and subtracts it from all delays and bypasses additional Haas effect. Here the idea would be to beat the acoustic sound on stage to try and place a sound in a slightly different position by altering the location first perceived.\n- The location (position and offset) for any input can be given in Cartesian, Cylindrical or Spherical coordinates independently from the stage shape or other channels.\n- The position can be constrained to the dimensions of the stage in Cartesian coordinates or to a specific distance range in polar coordinates.\n- Flip will take symmetrical position for the given coordinate around the origin point.\n- The joystick and vertical slider allow relative control of the position.\n- Inputs can be assigned to a cluster to group them for coordinated movements.
  - FR: Les entrées disposent d'une grande variété de réglages pour s'adapter à différentes situations nécessitant un renforcement sonore réaliste ou des outils créatifs pour le design sonore.\n- Le niveau d'entrée peut être ajusté.\n- Les entrées peuvent être retardées ou essayer de prendre en compte une latence spécifique (traitement numérique de transmission sans fil ou effets numériques) et la compenser pour mieux aligner l'amplification et le son acoustique.\n- La Minimal Latency peut être activée au lieu de la Acoustic Precedence. Cela essaie au contraire de faire sortir le son à travers le système aussi vite que possible. Le système analyse les envois de cette entrée vers les sorties pour le délai le plus faible et le soustrait de tous les délais et contourne l'effet Haas supplémentaire. L'idée ici serait de battre le son acoustique sur scène pour essayer de placer un son dans une position légèrement différente en modifiant d'abord la localisation perçue.\n- La position (position et décalage) pour toute entrée peut être donnée en coordonnées Cartésiennes, Cylindriques ou Sphériques indépendamment de la forme de la scène ou des autres canaux.\n- La position peut être contrainte aux dimensions de la scène en coordonnées Cartésiennes ou à une plage de distance spécifique en coordonnées polaires.\n- Flip prendra la position symétrique pour la coordonnée donnée autour du point d'origine.\n- Le joystick et le curseur vertical permettent un contrôle relatif de la position.\n- Les entrées peuvent être assignées à un cluster pour les regrouper pour des mouvements coordonnés.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Inputs Basic Parameters
  - FR: Paramètres de base des entrées
  - [ ] OK    Fix: 

## `help.inputEffectSends`

- **`body`**
  - EN: This input's sends into the effect channels, one strip per effect: the same cells as the Effects Matrix of the Effects tab, seen from the input.\nThe fader sets the send level (-92 to 0 dB), a click on the value below it lets you type it, and the button switches the send on or off without touching the level, so a send can be muted and brought back at the level it had. The two buttons above switch every send of this input at once.\nAn effect this input feeds is an entry point of its bunch. What the effect does next - its chain, its position on stage and its sends into other effects - is set on the Effects tab.
  - FR: Les envois de cette entrée vers les canaux d'effet, une tranche par effet : les mêmes cellules que l'Effects Matrix de l'onglet Effects, vues depuis l'entrée.\nLe fader règle le niveau d'envoi (-92 à 0 dB), un clic sur la valeur en dessous permet de la saisir, et le bouton active ou coupe l'envoi sans toucher au niveau : un envoi peut être coupé puis rétabli au niveau qu'il avait. Les deux boutons du haut agissent sur tous les envois de cette entrée à la fois.\nUn effet alimenté par cette entrée est un point d'entrée de son groupe. Ce que l'effet fait ensuite - sa chaîne, sa position sur scène et ses envois vers d'autres effets - se règle dans l'onglet Effects.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Effect Sends
  - FR: Envois vers les effets
  - [ ] OK    Fix: 

## `help.inputHF`

- **`body`**
  - EN: When talking away, the timbre of a voice will sound less bright. Reproducing this was the initial goal here even though we usually want to have support for voices when not addressing the audience or in bi-frontal configurations. This can be put to good use for creative effects such as having a brighter reverb on a dampened direct sound.\nThe orientation of the input in azimuth and in pitch can be set as well as the angle where the high frequencies will not be filtered.\nThe HF Shelf will set the maximum attenuation in the back of the input. There is a smooth fade (like a cosine curve) from full brightness in front to damped at the rear.
  - FR: Quand on parle en se détournant, le timbre d'une voix semble moins brillant. Reproduire cela était l'objectif initial ici même si on souhaite généralement avoir du soutien pour les voix qui ne s'adressent pas au public ou dans des configurations bi-frontales. Cela peut être utilisé pour des effets créatifs comme avoir une réverbération plus brillante sur un son direct atténué.\nL'orientation de l'entrée en azimut et en élévation peut être réglée ainsi que l'angle où les hautes fréquences ne seront pas filtrées.\nLe HF Shelf définira l'atténuation maximale à l'arrière de l'entrée. Il y a un fondu progressif (comme une courbe cosinus) de la pleine brillance à l'avant à l'atténuation à l'arrière.
  - [ ] OK    Fix: 

- **`title`**
  - EN: High Frequency Directivity
  - FR: Directivité haute fréquence
  - [ ] OK    Fix: 

## `help.inputLevel`

- **`body`**
  - EN: There are two level attenuation models. One where the level decreases with the distance by a given ratio in dB/m. Otherwise the level is halved each time the distance doubles. This might be more realistic, but it may be too loud close to the source or not give enough focus. The former may be less physically accurate, it offers usually better control to have a more even and stable mix.
  - FR: Il existe deux modèles d'atténuation de niveau. Un où le niveau diminue avec la distance selon un ratio donné en dB/m. Sinon le niveau est divisé par deux à chaque fois que la distance double. Ce dernier peut être plus réaliste, mais peut être trop fort près de la source ou ne pas donner assez de focalisation. Le premier peut être moins précis physiquement, il offre généralement un meilleur contrôle pour avoir un mix plus uniforme et stable.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Level Adjustments
  - FR: Ajustements de niveau
  - [ ] OK    Fix: 

## `help.inputMutes`

- **`body`**
  - EN: You can set for each output array a specific attenuation for the selected input.\nYou can mute each send to any output individually. There are macros to speed up the process.
  - FR: Atténuation par array et mutes de sortie\n\nVous pouvez définir pour chaque array de sortie une atténuation spécifique pour l'entrée sélectionnée.\nVous pouvez couper chaque envoi vers n'importe quelle sortie individuellement. Des macros sont disponibles pour accélérer le processus.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Array Attenuation and Output Mutes
  - FR: Array Attenuation and Output Mutes
  - [ ] OK    Fix: 

## `help.lfo`

- **`body`**
  - EN: Input position can be automated. The LFO can control X, Y and Z position coordinates individually as well as the rotation of HF directivity (gyrophone).\nAdjust the global period and phase for the LFO.\nFor X, Y and Z coordinates select a shape, amplitude, rate and phase as desired. A circle in the XY plane would have sine for shape for X and for Y and an offset of ±90° between the two. A square would be the same but with keystone shapes.\nInput position can be moved while the LFO is running.
  - FR: La position de l'entrée peut être automatisée. Le LFO peut contrôler les coordonnées X, Y et Z individuellement ainsi que la rotation de la directivité HF (gyrophone).\nAjustez la période et la phase globales du LFO.\nPour X, Y et Z, sélectionnez une forme, amplitude, taux et phase. Un cercle dans le plan XY utiliserait une forme sinusoïdale pour X et Y avec un décalage de ±90° entre les deux. Un carré serait identique mais avec des formes trapézoïdales.\nLa position de l'entrée peut être déplacée pendant que le LFO fonctionne.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Input LFO
  - FR: LFO d'Entrée
  - [ ] OK    Fix: 

## `help.liveSource`

- **`body`**
  - EN: A loud source on stage may not need much reinforcement through the nearby speakers. Imagine an opera singer near the edge of the stage. Normally the level distribution would make the level louder near the input position. But if it is already loud enough we should be able to not over-amplify it. This function manages this.\nThe radius and shape describe how to attenuate the level for a specific source for speakers within the radius of influence of this input. There are various shapes: a V shaped linear effect; a U shape for fast decrease within the radius; a tight V effect or a mix of the previous (sine).\nThe attenuation can be constant or level dependent like a local compression reacting to transients and to average RMS level.
  - FR: Atténuateur de Source Live\n\nUne source puissante sur scène n'a pas forcément besoin d'être renforcée par les haut-parleurs proches. Imaginez un chanteur d'opéra près du bord de la scène. Normalement la distribution de niveau rendrait le son plus fort près de la position de la source. Mais si c'est déjà assez fort, on devrait pouvoir ne pas sur-amplifier. Cette fonction gère cela.\nLe rayon et la forme décrivent comment atténuer le niveau pour les haut-parleurs dans le rayon d'influence de cette source. Il y a différentes formes : un effet linéaire en V ; un U pour une décroissance rapide ; un V serré ou un mélange des précédents (sinus).\nL'atténuation peut être constante ou dépendante du niveau, comme une compression locale réagissant aux transitoires et au niveau RMS moyen.
  - [ ] OK    Fix: 

- **`legendAttenuation`**
  - EN: attenuation
  - FR: atténuation
  - [ ] OK    Fix: 

- **`legendLinear`**
  - EN: linear
  - FR: linéaire
  - [ ] OK    Fix: 

- **`legendLog`**
  - EN: log
  - FR: log
  - [ ] OK    Fix: 

- **`legendMaxAttenuation`**
  - EN: maximum attenuation
  - FR: atténuation maximale
  - [ ] OK    Fix: 

- **`legendNoAttenuation`**
  - EN: no attenuation
  - FR: pas d'atténuation
  - [ ] OK    Fix: 

- **`legendPosition`**
  - EN: position of the source
  - FR: position de la source
  - [ ] OK    Fix: 

- **`legendRadius`**
  - EN: radius
  - FR: rayon
  - [ ] OK    Fix: 

- **`legendSine`**
  - EN: sine
  - FR: sinus
  - [ ] OK    Fix: 

- **`legendSquare`**
  - EN: square x²
  - FR: carré x²
  - [ ] OK    Fix: 

- **`title`**
  - EN: Live Source Tamer
  - FR: Live Source Tamer
  - [ ] OK    Fix: 

## `help.map`

- **`body`**
  - EN: - A left click on an input or a cluster will allow to move it by dragging it. A single finger touch will do the same.\n- A left click with the shift key pressed will add or remove inputs to the selection. A double tap and drag will act the same way.\n- A left click drag will draw a selection rectangle to select multiple inputs and clusters at the same time.\n- A left double-click or tap will reset the position offset of the input.\n- A long left click or press (0.7 to 1.2 s) with no movement will switch to the input tab with the focus on the selected input on release. Moving away cancels it even if you come back, and it is ignored for 3 s after moving or editing a marker.\n- A left click away from any input will clear the selection.\n- A right click and drag will pan the view of the map. A two finger drag with no selected input or cluster will do the same if your operating system supports multitouch.\n- The mouse wheel will zoom in and out. A two finger pinch with no selected input or cluster will also zoom in and out.\n- With stereo inputs selected the mouse wheel turns their image axis instead of zooming: 5° per notch, 1° with Shift held. Hold Ctrl/Cmd to zoom as usual.\n- A middle click will reset the view to fit the stage on the map display. There is also a dedicated set of buttons to reset the view to fit all inputs and to fit the stage respectively.\n- Selected inputs and clusters can also be moved with the arrow keys for X and Y and with the PageUp and PageDown keys for height. Hardware controllers can be used too.\n- When an input is touched, a second finger nearby can rotate the input directivity and adjust the height by pinching if your operating system allows multitouch interaction.\n- When a cluster is touched, a second finger nearby can rotate the cluster and scale it by pinching.\n- When a stereo input is touched, holding Shift makes the second finger act on the stereo image instead: rotating changes the image axis and pinching changes the width.\n- The button under the levels toggle suspends every second-finger edit on inputs and clusters. Pan, zoom and reverb pair mirroring keep working. It is not saved.\n- With a Space Mouse, holding Shift while a stereo input is selected makes the twist change the image axis and the pull/push change the width, both the same way round as the second finger: pull up to spread, push down to narrow. Shift with XY still moves the input.\n- Pressing L with stereo inputs selected locks or unlocks their image orientation. Locked, the pair spreads house left/right turned by the Axis value alone and no longer follows the source around the origin.\n- Inputs, output arrays and the reverb nodes can be hidden on the map.\n- Inputs can also be locked to prevent selecting and moving them on the map. They will still be moved by clusters, network commands, tracking and hardware controllers.\n- All reverb nodes can be moved on the map if this is enabled on the reverb tab. Holding the Ctrl/Cmd key will move each pair of reverb nodes in symmetry.\n- Inputs with offsets, LFO or with speed regulation will have a temporary position marker. But the point of interaction will remain the normal marker.\n- The Live Source Tamer radius will be displayed around input when activated.\n- There is a toggle to display the audio level for the inputs and outputs on the map tab, that's active when the audio processing is running.\n- The Edit Shapes button opens the drawing tools: lines, polygons, rectangles, ellipses and freehand outlines, each with a colour, width, dashes and a label. They are visual aids only, saved with the system configuration and shown on the remote tablet. Shapes copy to and from the gradient maps in place; an open line is closed with a straight edge there.
  - FR: - Un clic gauche sur une entrée ou un cluster permet de le déplacer en glissant. Un toucher simple fait de même.\n- Un clic gauche avec Maj ajoute ou retire des entrées de la sélection. Un double tap et glisser fait de même.\n- Un clic gauche glissé dessine un rectangle de sélection.\n- Un double-clic ou tap réinitialise le décalage de position.\n- Un clic gauche long ou un appui long (0,7 à 1,2 s) sans mouvement ouvre, au relâchement, l'onglet des entrées sur l'entrée sélectionnée. S'éloigner l'annule, même si l'on revient, et le geste est ignoré pendant 3 s après le déplacement ou la modification d'un marqueur.\n- Un clic hors d'une entrée efface la sélection.\n- Un clic droit glissé déplace la vue. Un glisser à deux doigts fait de même si le multitouch est supporté.\n- La molette zoome. Un pincement à deux doigts aussi.\n- Lorsque des entrées stéréo sont sélectionnées, la molette tourne leur axe d'image au lieu de zoomer : 5° par cran, 1° avec Maj. Maintenir Ctrl/Cmd pour zoomer comme d'habitude.\n- Un clic molette réinitialise la vue.\n- Les flèches déplacent la sélection en X/Y, PageHaut/Bas en hauteur.\n- Un deuxième doigt près d'une entrée touchée peut tourner la directivité et ajuster la hauteur.\n- Un deuxième doigt près d'un cluster touché peut le tourner et le redimensionner.\n- Sur une entrée stéréo touchée, avec la touche Maj enfoncée le deuxième doigt agit sur l'image stéréo : la rotation change l'axe de l'image et le pincement change la largeur.\n- Le bouton situé sous celui qui permet d'afficher les niveaux audio suspend toutes les modifications au deuxième doigt sur les entrées et les clusters. La vue peut toujours être déplacée et zoomée, et les paires de nœuds de réverbération déplacées en symétrie. Ce réglage n'est pas enregistré.\n- Avec une Space Mouse, en maintenant Maj avec une entrée stéréo sélectionnée, la torsion change l'axe de l'image et tirer/pousser change la largeur, dans le même sens que le deuxième doigt : tirer vers le haut élargit, pousser vers le bas resserre. Maj avec XY déplace toujours l'entrée.\n- Appuyer sur L avec des entrées stéréo sélectionnées verrouille ou déverrouille l'orientation de leur image. Verrouillée, la paire s'ouvre à gauche/droite de la salle, tournée par la seule valeur d'Axe, et ne suit plus la source autour de l'origine.\n- Les entrées, tableaux de sorties et nœuds de réverbération peuvent être masqués.\n- Les entrées peuvent être verrouillées pour empêcher leur sélection et déplacement.\n- Les nœuds de réverbération peuvent être déplacés si activé. Ctrl/Cmd déplace les paires en symétrie.\n- Le rayon du Live Source Tamer est affiché autour de l'entrée quand activé.\n- Un bouton permet d'afficher les niveaux audio sur la carte.\n- Le bouton Edit Shapes ouvre les outils de dessin : lignes, polygones, rectangles, ellipses et contours à main levée, chacun avec une couleur, une épaisseur, des pointillés et une étiquette. Ce sont uniquement des aides visuelles, enregistrées avec la configuration système et affichées sur la tablette distante. Les formes se copient vers et depuis les cartes de gradient à la même position ; une ligne ouverte y est fermée par un segment droit.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Map
  - FR: Carte
  - [ ] OK    Fix: 

## `help.mcp`

- **`body`**
  - EN: The MCP server lets an AI assistant (Claude Desktop, Claude Code, ChatGPT with custom connectors) read and write the parameters of this WFS-DIY session over a local network connection.\n\nWhat the AI can do:\n• Read live state: channel counts, names, positions, attenuations, EQs, snapshots, clusters, the full parameter surface.\n• Move sources, rename channels, set cluster assignments, adjust the array layout, place outputs and reverbs.\n• Run guided workflows (system tuning walkthroughs, troubleshooting localization, snapshot management) via prepared prompt templates.\n\nOperator controls on this row:\n• AI: ON / OFF — master switch. When OFF every AI tool call is refused; when ON the AI works under the rules below.\n• AI critical actions: blocked / ALLOWED — the destructive actions (deleting snapshots, resetting DSP, changing channel counts) are blocked by default. Click to allow them for 5 minutes; the red fill drains as the window expires, then they auto-block again.\n• Open AI History — scrollable timeline of every recent AI change with per-row undo / redo and a step-by-step cursor.\n• The MCP URL button copies the server URL to the clipboard for AI clients that take a URL directly.\n\nOperator awareness:\n• Every AI action is recorded with origin tags. The AI History window shows the full timeline; per-row × reverses an action with its dependents.\n• If you manually adjust a parameter the AI just moved, the AI is notified and will not blindly retry. You always have the last word.\n• The Cmd/Ctrl+Alt+Z and Cmd/Ctrl+Alt+Y shortcuts undo and redo the last AI change without affecting your manual edits (which use plain Ctrl+Z as usual).\n\nTo add this server to Claude Desktop:\n  1. Open Settings → Developer → Edit Config.\n  2. Paste the JSON snippet below into claude_desktop_config.json (merge into the existing mcpServers block if you already have one).\n  3. Restart Claude Desktop. The server appears as 'wfs-diy' in the tools menu.\n\nTo add to Claude Code, run:\n  claude mcp add wfs-diy <url> -t http\n\nThe URL changes if you switch network interface or if the server falls back to a different port. The URL button on this row always reflects the live URL.
  - FR: Serveur IA / MCP\n\nLe MCP Server permet à un assistant IA (Claude Desktop, Claude Code, ChatGPT avec connecteurs personnalisés) de lire et d'écrire les paramètres de cette session WFS-DIY via une connexion réseau locale.\n\nCe que l'IA peut faire :\n• Lire l'état en direct : nombres de canaux, noms, positions, atténuations, EQ, snapshots, clusters, l'ensemble des paramètres.\n• Déplacer des sources, renommer des canaux, définir des assignations de clusters, ajuster la disposition des arrays, placer sorties et réverbérations.\n• Exécuter des workflows guidés (assistants d'accord système, dépannage de localisation, gestion des snapshots) via des modèles de prompts préparés.\n\nContrôles opérateur sur cette ligne :\n• IA : ON / OFF — interrupteur principal. Sur OFF, tout appel d'outil IA est refusé ; sur ON, l'IA fonctionne selon les règles ci-dessous.\n• Actions IA critiques : bloquées / AUTORISÉES — les actions destructrices (suppression de snapshots, réinitialisation DSP, changement du nombre de canaux) sont bloquées par défaut. Cliquer pour les autoriser pendant 5 minutes ; le remplissage rouge s'écoule à l'expiration, puis se bloque à nouveau automatiquement.\n• Ouvrir Historique IA — chronologie déroulante de chaque modification IA récente avec annulation/rétablissement par ligne et curseur pas à pas.\n• Le bouton URL MCP copie l'URL du serveur dans le presse-papiers pour les clients IA qui acceptent une URL directement.\n\nVigilance opérateur :\n• Chaque action IA est enregistrée avec des tags d'origine. La fenêtre Historique IA affiche la chronologie complète ; le × par ligne annule une action avec ses dépendances.\n• Si vous ajustez manuellement un paramètre que l'IA vient de modifier, l'IA est notifiée et ne réessayera pas aveuglément. Vous avez toujours le dernier mot.\n• Les raccourcis Cmd/Ctrl+Alt+Z et Cmd/Ctrl+Alt+Y annulent et rétablissent la dernière modification IA sans affecter vos modifications manuelles (qui utilisent Ctrl+Z classique).\n\nPour ajouter ce serveur à Claude Desktop :\n  1. Ouvrir Réglages → Développeur → Modifier la configuration.\n  2. Coller l'extrait JSON ci-dessous dans claude_desktop_config.json (fusionner dans le bloc mcpServers existant si vous en avez déjà un).\n  3. Redémarrer Claude Desktop. Le serveur apparaît sous le nom 'wfs-diy' dans le menu outils.\n\nPour l'ajouter à Claude Code, exécuter :\n  claude mcp add wfs-diy <url> -t http\n\nL'URL change si vous changez de Network Interface ou si le serveur bascule sur un port différent. Le bouton URL sur cette ligne reflète toujours l'URL en direct.
  - [ ] OK    Fix: 

- **`copyButton`**
  - EN: Copy Config
  - FR: Copier la config
  - [ ] OK    Fix: 

- **`copyConfirm`**
  - EN: MCP config JSON copied to clipboard
  - FR: Config MCP JSON copiée dans le presse-papiers
  - [ ] OK    Fix: 

- **`title`**
  - EN: AI / MCP Server
  - FR: AI / MCP Server
  - [ ] OK    Fix: 

## `help.network`

- **`body`**
  - EN: The system can communicate through several network protocols, (UDP or TCP) using OSC. OSC query can be enabled to allow the clients to discover the possible OSC paths and subscribe to some parameter updates.\nThe IP of the local machine corresponding to the selected network interface is shown. The incoming TCP and UDP ports as well as the OSC Query port.\nThere are a few specialised OSC clients such as:\n- Remote for the Android application for multitouch operation and for remote control.\n- QLab that can send data and that can also be programmed directly from the application.\n- ADM-OSC for control from consoles and DAW (see specific help).\nThe data can be filtered to only allow the data from the recorded IP addresses or to allow any client sending on the correct ports.\nThere is a Log window to see what data comes in or out, filter by the type of protocol, client and so on.\nThere is also a locator function to find a lost remote Android tablet. It will flash and sound the alarm on the missing device.
  - FR: Le système peut communiquer via plusieurs protocoles réseau (UDP ou TCP) utilisant OSC. La requête OSC peut être activée pour permettre aux clients de découvrir les chemins OSC possibles et de s'abonner à des mises à jour de paramètres.\nL'IP de la machine locale correspondant à l'interface réseau sélectionnée est affichée. Les ports TCP et UDP entrants ainsi que le port OSC Query.\nIl y a quelques clients OSC spécialisés tels que :\n- Remote pour l'application Android pour le contrôle multitouch et à distance.\n- QLab qui peut envoyer des données et être programmé directement depuis l'application.\n- ADM-OSC pour le contrôle depuis les consoles et DAW (voir l'aide spécifique).\nLes données peuvent être filtrées pour n'autoriser que les données des adresses IP enregistrées ou permettre tout client envoyant sur les bons ports.\nUne fenêtre de Log permet de voir les données entrantes et sortantes.\nIl y a aussi une fonction de localisation pour retrouver une tablette Android égarée.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Network
  - FR: Réseau
  - [ ] OK    Fix: 

## `help.outputAdvanced`

- **`body`**
  - EN: There are a few parameters to help you adjust to the acoustic sound.\nMost of these parameters are set for whole arrays unless the propagation mode is switched to off for this output in the array. Relative change can also be selected after a specific setting.\n- Orientation and On/Off Angles define what inputs each speaker will amplify. By default the speakers are pointing to the audience, away from the stage. Inputs in the green sector will be amplified, but not the ones in front of the speaker, in the red sector. There is a fade between both sectors. For sub-bass speakers which usually come in limited numbers and locations, opening all the way to the maximum will allow you to have all inputs possibly picked up by the subwoofers.\n- HF Damping simulates the loss of high frequency with distance. Speakers close to the listeners can have more than speakers away from the stage and the listeners.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied. Again for Sub-bass in case you only have two and don't want to lose too much level or have hot-spots it may be wise to lower this setting to 50%.\n- Minimal Latency allows or excludes this speaker from Minimal Latency processing. When allowed, the output is scanned for the smallest calculated delay and, once the setting is engaged on an input, the delay for that input through this speaker is reduced.\n- Live Source Attenuation allows or excludes this speaker from the level reduction of nearby inputs that have this setting enabled. This may not be necessary for speakers away from the audience or for sub-bass.\n- Floor Reflections allows or excludes this speaker from the reflections applied to the signal, such as sub-bass and flown arrays...
  - FR: Il y a quelques paramètres pour vous aider à ajuster au son acoustique.\nLa plupart de ces paramètres sont définis pour des arrays entiers sauf si le mode de propagation est désactivé pour cette sortie dans l'array. Un changement relatif peut aussi être sélectionné après un réglage spécifique.\n- Orientation et Angles On/Off définissent quelles entrées chaque haut-parleur amplifiera. Par défaut les haut-parleurs pointent vers le public, dos à la scène. Les entrées dans le secteur vert seront amplifiées, mais pas celles devant le haut-parleur, dans le secteur rouge. Il y a un fondu entre les deux secteurs. Pour les haut-parleurs de sub-basses qui sont généralement en nombre et emplacements limités, ouvrir complètement au maximum permettra d'avoir toutes les entrées potentiellement captées par les subwoofers.\n- L'Atténuation HF simule la perte de hautes fréquences avec la distance. Les haut-parleurs proches des auditeurs peuvent en avoir plus que ceux éloignés de la scène et des auditeurs.\n- Le pourcentage d'Atténuation par Distance permet de définir si plus ou moins de l'atténuation calculée à partir de la distance et des paramètres de l'entrée est appliquée. Encore pour les Sub-basses, si vous n'en avez que deux et ne voulez pas trop perdre de niveau ou avoir des points chauds, il peut être judicieux de baisser ce réglage à 50%.\n- La Minimal Latency active si la sortie est scannée pour le plus petit délai calculé et aussi si le réglage une fois engagé sur une entrée réduira le délai pour cette entrée à travers ce haut-parleur.\n- L'Atténuation Live Source active la réduction de niveau des entrées proches si elles ont ce réglage activé. Cela peut ne pas être nécessaire pour les haut-parleurs éloignés du public ou pour les sub-basses.\n- Les Floor Reflections activent si les réflexions sont appliquées au signal pour cette sortie comme les sub-basses et les arrays suspendus...
  - [ ] OK    Fix: 

- **`title`**
  - EN: Advanced Parameters
  - FR: Paramètres avancés
  - [ ] OK    Fix: 

## `help.outputs`

- **`body`**
  - EN: The design of the WFS system has to do with the right choice of equipment and their position. Here is a guide to help you with the design and the tuning of your arrays.\nAn array is a line (straight or curved) of speakers. This is one of the most important concepts in WFS adapted to sound reinforcement and for creative sound design.\nA rule of thumb would be that each listener should hear three speakers of an array to have enough psycho-acoustic cues to feel the direction each sound is coming from. There will be a sweet spot to find between the distance between the speakers and the listeners, their spacing and coverage angle. This is especially true for short range arrays, a.k.a front fills. Speakers with a 120° coverage angle can be spaced by the same distance between the array and the first row of listeners. The number of speakers also depends on the sound pressure level. When placed as a flown array, trapezoidal/asymmetric horns with wide coverage angle (120°) below axis and narrow coverage (60°) on axis will give good coverage for seat rows a bit too far from the ground array and will have enough throw to reach 20m or 30m away while avoiding the walls of the venue where they would create reflections that give away the position of the speakers to the ears of the listeners. Most of the time for larger venues coaxial (elliptical or conical horns) have not enough reach and require one or more delay lines. They are more suited for smaller venues with few rows of seats.\nThe positioning of the speakers in the system can be done through the 'Wizard of OutZ' and the editable presets it has.
  - FR: La conception du système WFS a trait au bon choix d'équipement et à leur positionnement. Voici un guide pour vous aider avec la conception et l'accord de vos arrays.\nUn array est une ligne (droite ou courbée) de haut-parleurs. C'est l'un des concepts les plus importants en WFS adapté au renforcement sonore et au design sonore créatif.\nUne règle générale serait que chaque auditeur devrait entendre trois haut-parleurs d'un array pour avoir suffisamment d'indices psycho-acoustiques pour sentir la direction de chaque son. Il y aura un sweet spot à trouver entre la distance entre les haut-parleurs et les auditeurs, leur espacement et leur angle de couverture. C'est particulièrement vrai pour les arrays de courte portée, aussi appelés front fills. Des haut-parleurs avec un angle de couverture de 120° peuvent être espacés de la même distance entre l'array et le premier rang d'auditeurs. Le nombre de haut-parleurs dépend aussi du niveau de pression sonore. Quand placés en array suspendu, des pavillons trapézoïdaux/asymétriques avec un large angle de couverture (120°) sous l'axe et une couverture étroite (60°) dans l'axe donneront une bonne couverture pour les rangées un peu trop loin de l'array au sol et auront assez de portée pour atteindre 20m ou 30m tout en évitant les murs de la salle où ils créeraient des réflexions trahissant la position des haut-parleurs. La plupart du temps pour les grandes salles les haut-parleurs coaxiaux (pavillons elliptiques ou coniques) n'ont pas assez de portée et nécessitent une ou plusieurs lignes de délai. Ils conviennent mieux aux petites salles avec peu de rangées.\nLe positionnement des haut-parleurs dans le système peut se faire via le 'Wizard of OutZ' et ses presets éditables.
  - [ ] OK    Fix: 

- **`title`**
  - EN: WFS Array Design
  - FR: Conception d'array WFS
  - [ ] OK    Fix: 

## `help.overview`

- **`body`**
  - EN: This WFS spatial sound processor aims to be a tool for natural sound reinforcement and also a creative tool opening new avenues for writing sound in space.\nSome parameters are straightforward: place sound (Map, Tracking, Speed Limiting, Gradient Maps...), work its shape (Attenuation Profile) and its acoustic presence (Directivity, Floor Reflections), give it a one-off motion (AutomOtion) or a repetitive movement (L.F.O). In some cases amplification should be limited around loud sources on stage (Live Source Tamer). All of these functionalities can be stored and recalled internally or with the help of QLab. On the other side the system allows real-time interaction to trigger and move samples, move large clusters of inputs manually or thanks to easily recallable LFO presets.
  - FR: Ce processeur spatial WFS se veut un outil de renforcement sonore naturel et aussi un outil créatif ouvrant de nouvelles voies pour écrire le son dans l'espace.\nCertains paramètres sont simples : placer le son (Carte, Tracking, Limitation de vitesse, Gradient Maps...), travailler sa forme (Profil d'atténuation) et sa présence acoustique (Directivité, Floor Reflections), lui donner un mouvement ponctuel (AutomOtion) ou répétitif (L.F.O). Dans certains cas l'amplification devrait être limitée autour de sources fortes sur scène (Live Source Tamer). Toutes ces fonctions peuvent être mémorisées et rappelées en interne ou avec l'aide de QLab. D'autre part le système permet l'interaction en temps réel pour déclencher et déplacer des samples, déplacer de grands clusters d'entrées manuellement ou grâce à des presets LFO facilement rappelables.
  - [ ] OK    Fix: 

- **`dontShow`**
  - EN: Don't show this again
  - FR: Ne plus afficher
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Overview
  - FR: Vue d'ensemble du système
  - [ ] OK    Fix: 

## `help.parallax`

- **`body`**
  - EN: Each speaker points more or less clearly at a listener. To calculate the delay for an input for each speaker, let's consider the distance from the input to this listener, we can also calculate the distance the sound from the speaker to this listener. To match the time of arrival of both we need to apply the difference in the aforementioned distances as a delay for this input and this speaker. This gives greater stability when inputs are moved on stage and especially when they move upstage, away from the edge of the stage. This also can enable the synthesis of floor reflections. This setting can be tuned for finer adjustments, rather than simply measured. Use your ears!
  - FR: Chaque haut-parleur pointe plus ou moins clairement vers un auditeur. Pour calculer le délai pour une entrée pour chaque haut-parleur, considérons la distance de l'entrée à cet auditeur, nous pouvons aussi calculer la distance du son du haut-parleur à cet auditeur. Pour faire correspondre le temps d'arrivée des deux nous devons appliquer la différence des distances mentionnées comme délai pour cette entrée et ce haut-parleur. Cela donne une plus grande stabilité quand les entrées sont déplacées sur scène et surtout quand elles s'éloignent du bord de la scène. Cela peut aussi permettre la synthèse des réflexions au sol. Ce réglage peut être ajusté finement, plutôt que simplement mesuré. Faites confiance à vos oreilles !
  - [ ] OK    Fix: 

- **`title`**
  - EN: Parallax Correction
  - FR: Correction de parallaxe
  - [ ] OK    Fix: 

## `help.reverb`

- **`body`**
  - EN: Reverb helps blur the actual reflections of the speakers in the acoustic space. Without some reverb the listener might perceive the sound missing some depth because the reflections of the speakers in the acoustic of the room gives away their positions and all sounds might feel as coming from the plane of the speakers.\nPlace the reverb node according to the number of channels and the geometry of the stage and listening area, and the positions of speakers. If necessary the return position can be offset from the feed position.\nOther parameters are very similar to Outputs' and Inputs'.
  - FR: La réverbération aide à estomper les réflexions réelles des haut-parleurs dans l'espace acoustique. Sans réverbération, l'auditeur pourrait percevoir un manque de profondeur.\nPlacez les nœuds de réverbération selon le nombre de canaux et la géométrie de la scène. Si nécessaire, la position de retour peut être décalée de la position d'alimentation.\nLes autres paramètres sont similaires à ceux des Sorties et Entrées.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb
  - FR: Réverbération
  - [ ] OK    Fix: 

## `help.reverbAlgo`

- **`body`**
  - EN: There are three built-in reverb types inside this spatial sound processor:\n- SDN (Scattered Delay Network): The sound bounces between every reverb node which act as reflecting surfaces. This reverb algorithm favours an odd number of nodes that should not have too much symmetry. This helps reduce the artifacts of the reverb or any metallic sounding resonance.\n- FDN (Feedback Delay Network): Each reverb node functions as a separate reverb processor with a classical reverb algorithm. Place nodes around the stage and eventually around the audience. Inputs are sent to each node in a similar fashion as with outputs. The return signal from the reverb is then distributed like other inputs to all outputs.\n- IR (Impulse Response): This is a classical convolution reverb. You can load audio samples as impulse responses. Each reverb node can share the same IR or they can have different ones. Place nodes around the stage and eventually around the audience.\nThe node positions can be adjusted directly on the map. The Ctrl/Cmd key will move a reverb node pair in symmetry.
  - FR: Trois types de réverbération sont intégrés dans ce processeur de son spatial :\n- SDN (Scattered Delay Network) : Le son rebondit entre chaque nœud de réverbération qui agit comme des surfaces réfléchissantes. Cet algorithme favorise un nombre impair de nœuds sans trop de symétrie, pour réduire les artefacts ou les résonances métalliques.\n- FDN (Feedback Delay Network) : Chaque nœud fonctionne comme un processeur de réverbération séparé avec un algorithme classique. Placez les nœuds autour de la scène et éventuellement autour du public.\n- IR (Réponse Impulsionnelle) : Réverbération par convolution classique. Vous pouvez charger des échantillons audio comme réponses impulsionnelles. Chaque nœud peut partager la même IR ou utiliser des IR différentes.\nLes positions des nœuds peuvent être ajustées directement sur la carte. La touche Ctrl/Cmd déplace une paire de nœuds de réverbération en symétrie.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Algorithms
  - FR: Algorithmes de Réverbération
  - [ ] OK    Fix: 

## `help.reverbFeed`

- **`body`**
  - EN: Pre-processing sending of the input channels to the reverb nodes.\n- Orientation and On/Off Angles define what inputs each reverb node will receive. Inputs in the green sector will be picked-up, but not the ones in front in the red sector. There is a fade between both sectors.\n- HF Damping simulates the loss of high frequency with distance.\n- Distance Attenuation percentage allows you to define if more or less of the attenuation calculated from the distance and parameters of the input is applied.\n- Minimal Latency toggles whether the output is scanned for the smallest calculated delay and also if the setting once engaged on an input will reduce the delay for that input through this reverb node.\n- Live Source Attenuation toggles the reduction of level of nearby input if they have this setting enabled.
  - FR: Alimentation Réverbération\n\nEnvoi pré-traitement des Input Channels aux nœuds de réverbération.\n- Orientation et angles On/Off définissent quelles entrées chaque nœud recevra.\n- Amortissement HF simule la perte de hautes fréquences avec la distance.\n- Pourcentage d'atténuation de distance définit l'atténuation appliquée.\n- Minimal Latency détermine si le plus petit délai calculé est utilisé.\n- Atténuation Live Source active la réduction de niveau des entrées proches.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Feed
  - FR: Reverb Feed
  - [ ] OK    Fix: 

## `help.reverbPostProc`

- **`body`**
  - EN: Includes a 4-band EQ and an Expander that looks at the signal entering the reverb processor to reduce long reverb tails when the inputs are quiet.
  - FR: Comprend un EQ 4 bandes et un Expandeur qui surveille le signal entrant dans le processeur de réverbération pour réduire les longues queues de réverbération lorsque les entrées sont silencieuses.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Post-Processing
  - FR: Post-Traitement Réverbération
  - [ ] OK    Fix: 

## `help.reverbPreProc`

- **`body`**
  - EN: Includes a 4-band EQ and a Compressor to remove transients which might excite the reverb processor a bit too much.
  - FR: Comprend un EQ 4 bandes et un Compresseur pour supprimer les transitoires qui pourraient exciter le processeur de réverbération un peu trop.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Pre-Processing
  - FR: Pré-Traitement Réverbération
  - [ ] OK    Fix: 

## `help.reverbReturn`

- **`body`**
  - EN: Post-processing sending to the speakers.\n- Distance Attenuation defines the level drop per meter to the speakers.\n- Common Attenuation will look for the lowest attenuation and keep only a percentage of this level drop and apply this across all other outputs.\n- Mutes and Mute Macros allow to prevent a reverb channel from feeding an output. For instance it may not be necessary to send reverb to sub-bass speakers.
  - FR: Retour Réverbération\n\nPost-traitement envoyé aux haut-parleurs.\n- Atténuation de Distance définit la perte de niveau par mètre.\n- Atténuation Commune garde un pourcentage de la plus faible atténuation.\n- Mutes et Mute Macros empêchent un canal de réverbération d'alimenter une sortie.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Reverb Return
  - FR: Reverb Return
  - [ ] OK    Fix: 

## `help.sampler`

- **`body`**
  - EN: The sampler allows to trigger samples and interact with them in real time.\nThe sampler when enabled on a track will replace the live input at all times.\nSeveral samplers can be assigned to different inputs and triggered individually.\nTo use the sampler:\n- Select a Roli Lightpad or a pad on the connected Android Remote app.\n- Add samples to the different tiles in the grid to the left. Adjust their relative starting position and their level and eventually their in and out points. Several samples can be selected using the shift key while clicking.\n- Create sets of samples: selected samples will be added to new sets. Samples can be added or removed after the creation of a set by holding Ctrl/Cmd while clicking on the tiles. Each set can be renamed. Each set can either have a fixed sequence or a random order (round robin, each sample is played once before a new random order is drawn). Each set has an attenuation setting. Each set has a base position applied to the input when selecting the set. It can be moved on the map or using external control. The sample position offset is added to the set position each time a sample is triggered.\n- Press a Roli Lightpad or a pad on the Android app to trigger a sample. The pressure applied to the pad can be mapped to any of the following controls: level, height and high frequency filtering. The sensitivity can be adjusted for each. The movement of the finger on the pad will cause the sound to move. This acts by measuring the deflection from the initial contact point like a joystick. This can be disabled. All sets have their respective settings for the interaction.\nReleasing the pad will stop the triggered sample.\nSampler settings are stored in the input files.\nFor convenience sample tiles and sets can be copied, exported and imported.
  - FR: Le sampler permet de déclencher des échantillons et d'interagir avec eux en temps réel.\nLorsqu'il est activé sur une piste, le sampler remplace l'entrée live en permanence.\nPlusieurs samplers peuvent être assignés à différentes entrées et déclenchés individuellement.\nPour utiliser le sampler :\n- Sélectionnez un Roli Lightpad ou un pad sur l'application Android Remote connectée.\n- Ajoutez des échantillons aux différentes tuiles de la grille. Ajustez leur position de départ relative, leur niveau et éventuellement leurs points d'entrée et de sortie. Plusieurs échantillons peuvent être sélectionnés en maintenant Maj tout en cliquant.\n- Créez des sets d'échantillons : les échantillons sélectionnés seront ajoutés aux nouveaux sets. Ils peuvent être ajoutés ou retirés après la création d'un set en maintenant Ctrl/Cmd tout en cliquant sur les tuiles. Chaque set peut être renommé. Chaque set peut avoir une séquence fixe ou un ordre aléatoire (tourniquet, chaque échantillon est joué une fois avant un nouveau tirage). Chaque set a un réglage d'atténuation et une position de base appliquée à l'entrée.\n- Appuyez sur un Lightpad ou un pad pour déclencher un échantillon. La pression peut être mappée au niveau, à la hauteur et au filtrage haute fréquence. Le mouvement du doigt fait bouger le son comme un joystick.\nRelâcher le pad arrête l'échantillon.\nLes réglages du sampler sont stockés dans les fichiers d'entrée.\nLes tuiles et sets peuvent être copiés, exportés et importés.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Sampler
  - FR: Sampler
  - [ ] OK    Fix: 

## `help.sessionData`

- **`body`**
  - EN: When starting a session select the working folder where the system will place the files and eventual audio files. For new projects create a new folder. When reloading a previous session navigate to the corresponding folder.\nEach section has a separate xml file (System configuration, Network, Outputs, Reverbs, Inputs) and backups. Additionally convolution reverb impulse responses and audio samples will be stored in sub-directories.\nEach section can be stored and recalled individually or as a whole.\nEach section can also export and import files from other projects.
  - FR: Au démarrage d'une session, sélectionnez le dossier de travail où le système placera les fichiers et les éventuels fichiers audio. Pour les nouveaux projets, créez un nouveau dossier. Pour recharger une session précédente, naviguez vers le dossier correspondant.\nChaque section a un fichier xml séparé (Configuration système, Réseau, Sorties, Réverbérations, Entrées) et des sauvegardes. Les réponses impulsionnelles de réverbération par convolution et les échantillons audio seront stockés dans des sous-répertoires.\nChaque section peut être stockée et rappelée individuellement ou dans son ensemble.\nChaque section peut aussi exporter et importer des fichiers d'autres projets.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Session Data
  - FR: Données de Session
  - [ ] OK    Fix: 

## `help.shortcuts`

- **`body`**
  - EN: *H* opens the help card closest to the pointer.\n*I*, *O* and *R* open the Input, Output and Reverb tabs respectively; for a few seconds afterwards you can type a channel number to select it (confirm with *Enter*).\n*N* opens the Network tab.\n*C* opens the Clusters tab.\n*M* opens the Map tab.\n*L* locks or unlocks the stereo image orientation of the pairs selected on the Map tab.\n*Spacebar* scrolls to the next channel and *Shift+Spacebar* to the previous one in the Input, Output, Reverb and Effects tabs. On the Clusters tab they cycle through the clusters.\n*Ctrl/Cmd* while adjusting a parameter of an output channel that is part of an array adjusts the parameter for the selected channel only, temporarily disabling the propagation to the rest of the array.\n*F1* to *F10* assign inputs to the corresponding cluster in the Input and Map tabs, assign outputs to the corresponding array in the Output tab, and select the corresponding cluster in the Clusters tab. *F11* sets the channel back to Single. On the Effects tab, *F1* to *F8* put the effect in the corresponding link group and *F11* unlinks it; these link groups are separate from the input clusters.\n*Shift* while adjusting a parameter of an input that is part of a cluster adjusts this parameter for the other inputs of the cluster in relative mode: the variation affects all inputs of the cluster, but relative offsets are kept. *Ctrl/Cmd+Shift* changes the parameter in absolute mode: the value becomes identical across all inputs of the cluster.\n*Ctrl/Cmd+Z* undoes the last change; *Ctrl/Cmd+Y* or *Ctrl/Cmd+Shift+Z* redoes it.
  - FR: *H* ouvre la carte d'aide la plus proche du pointeur.\n*I*, *O* et *R* ouvrent respectivement les onglets Inputs (entrées), Outputs (sorties) et Reverb ; pendant quelques secondes, vous pouvez ensuite saisir un numéro de canal pour le sélectionner (validez avec *Entrée*).\n*N* ouvre l'onglet Network (réseau).\n*C* ouvre l'onglet Clusters (groupes).\n*M* ouvre l'onglet Map (carte).\n*L* verrouille ou déverrouille l'orientation de l'image stéréo des paires sélectionnées dans l'onglet Map.\nLa *barre d'espace* passe au canal suivant et *Maj+Espace* au canal précédent dans les onglets Inputs, Outputs, Reverb et Effects. Dans l'onglet Clusters, elles font défiler les groupes.\n*Ctrl/Cmd* pendant l'ajustement d'un paramètre d'une sortie appartenant à un array ajuste le paramètre du canal sélectionné uniquement, en désactivant temporairement la propagation au reste de l'array.\n*F1* à *F10* assignent les entrées au groupe correspondant dans les onglets Inputs et Map, assignent les sorties à l'array correspondant dans l'onglet Outputs et sélectionnent le groupe correspondant dans l'onglet Clusters. *F11* repasse le canal en Single. Dans l'onglet Effects, *F1* à *F8* placent l'effet dans le groupe de liaison correspondant et *F11* le retire de son groupe ; ces groupes de liaison sont distincts des groupes d'entrées (Clusters).\n*Maj* pendant l'ajustement d'un paramètre d'une entrée appartenant à un groupe ajuste ce paramètre pour les autres entrées du groupe en mode relatif : la variation s'applique à toutes les entrées du groupe en conservant leurs écarts. *Ctrl/Cmd+Maj* modifie le paramètre en mode absolu : la valeur devient identique pour toutes les entrées du groupe.\n*Ctrl/Cmd+Z* annule la dernière modification ; *Ctrl/Cmd+Y* ou *Ctrl/Cmd+Maj+Z* la rétablit.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Keyboard Shortcuts
  - FR: Raccourcis clavier
  - [ ] OK    Fix: 

## `help.snapshotScope`

- **`body`**
  - EN: Snapshots store input and effect parameters, but can have a scope to be recalled during a performance. They can have between all parameters for all inputs and effects and only one parameter for a single channel. They can be updated and renamed for convenience.\nThe Scope tells the system what data to store or recall. It's the opposite of 'safe' parameters.\nThere are several ways to do this in this application:\n- Record only the needed data in local files. The scope filter is applied when storing the data. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data and a filter in local files. The scope filter is applied when recalling the data. This allows to eventually recall all data not taking into account the scope filter. This may come in handy when a complete configuration should be recalled during rehearsal for example. A recall cue can be created in QLab to trigger the reading of the local file.\n- Record all data in scope in QLab cues. This should not be used to recall all parameters for large configurations since QLab may stall when recalling so much data.\nThe scope can show and automatically pre-select the parameters that have been manually changed (local UI, hardware controllers, remote Android application). Changed parameters are marked with a yellow mark.\nOne snapshot carries the inputs and the effects channels. The Scope window has an Inputs tab and an Effects tab, one grid per family; on the Effects grid each module of the chain is one row, its bands and taps included. The Inputs tab and the Effects tab show the same snapshot row, so a snapshot stored or recalled from either covers both, and one MIDI note or OSC cue recalls both.
  - FR: Les snapshots stockent les paramètres d'entrée et d'effet, mais peuvent avoir une portée pour être rappelés pendant un spectacle. Ils peuvent contenir de tous les paramètres pour toutes les entrées et tous les effets à un seul paramètre pour un seul canal.\nLa Portée indique au système quelles données stocker ou rappeler. C'est l'opposé des paramètres 'sûrs'.\nPlusieurs méthodes sont disponibles :\n- Enregistrer uniquement les données nécessaires dans des fichiers locaux. Le filtre de portée est appliqué lors du stockage.\n- Enregistrer toutes les données et un filtre dans des fichiers locaux. Le filtre est appliqué au rappel, permettant éventuellement de tout rappeler.\n- Enregistrer toutes les données dans des cues QLab. Non recommandé pour les grandes configurations.\nLa portée peut afficher et présélectionner automatiquement les paramètres modifiés manuellement. Les paramètres modifiés sont marqués en jaune.\nUn snapshot contient les entrées et les canaux d'effet. La fenêtre de portée a un onglet pour les entrées et un pour les effets, une grille par famille ; dans la grille des effets, chaque module de la chaîne est une ligne, bandes et taps compris. Les onglets Entrées et Effets affichent la même rangée de snapshots : un snapshot enregistré ou rappelé depuis l'un ou l'autre couvre les deux, et une note MIDI ou un cue OSC rappelle les deux.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Snapshots and Scope
  - FR: Snapshots et Portée
  - [ ] OK    Fix: 

## `help.tracking`

- **`body`**
  - EN: Tracking allows to follow the position in 2D or 3D of actors and musicians. There are several tracking solutions based on UWB (UltraWide Band) tags, 3D camera, computer vision systems and Infra-Red LED's followed by IR sensitive cameras.\nThis application allows you to receive tracking data from several protocols: OSC, MQTT, PosiStageNet/PSN, RTTrP.\nYou can select which protocol you're using and enter its settings. You may also adjust the mapping (offset, scaling and orientation).\nEach input has a toggle to enable tracking, an ID to select which tracking marker it should follow and a smoothing algorithm to reduce jittery movements.
  - FR: Le tracking permet de suivre la position en 2D ou 3D des acteurs et musiciens. Il existe plusieurs solutions basées sur des tags UWB (Ultra Large Bande), des caméras 3D, des systèmes de vision par ordinateur et des LED infrarouges suivies par des caméras sensibles à l'IR.\nCette application permet de recevoir des données de tracking depuis plusieurs protocoles : OSC, MQTT, PosiStageNet/PSN, RTTrP.\nVous pouvez sélectionner le protocole utilisé et entrer ses paramètres. Vous pouvez aussi ajuster le mapping (décalage, mise à l'échelle et orientation).\nChaque entrée a un toggle pour activer le tracking, un ID pour sélectionner le marqueur à suivre et un algorithme de lissage pour réduire les mouvements saccadés.
  - [ ] OK    Fix: 

- **`title`**
  - EN: Tracking
  - FR: Tracking
  - [ ] OK    Fix: 

## `help.tuning`

- **`body`**
  - EN: System tuning for WFS is different from standard PA tuning. It can proceed as follows:\n- Start with the flown array muted. Set the desired levels for the near-field speakers when listening to them in the first row. Adjust the high frequency shelf attenuation so the near-field speakers are not too bright and draw too much attention.\n- Mute the near-field array and unmute the flown array, find a suitable level towards the back of the house.\n- Unmute both arrays, adjust the delay of the flown array to bring the sound down to the correct height in the lower rows. Adjust the levels, HF shelf/distance ratio and vertical and horizontal parallax for each array to have consistent level wherever your inputs are on stage. This is especially important if your inputs are actors, singers or acoustic music instruments on stage. You may also test adding some Haas effect to delay the whole system if you feel the WFS is too early or adding comb filtering with the acoustic sound.\nYou may follow a different workflow for tuning or go for different cues.
  - FR: L'accord du système WFS est différent de l'accord PA standard. Il peut procéder comme suit :\n- Commencez avec l'array suspendu coupé. Réglez les niveaux souhaités pour les haut-parleurs de proximité en les écoutant depuis le premier rang. Ajustez l'atténuation du shelf haute fréquence pour que les haut-parleurs de proximité ne soient pas trop brillants et n'attirent pas trop l'attention.\n- Coupez l'array de proximité et activez l'array suspendu, trouvez un niveau approprié vers le fond de la salle.\n- Activez les deux arrays, ajustez le délai de l'array suspendu pour ramener le son à la bonne hauteur dans les rangées inférieures. Ajustez les niveaux, le shelf HF/ratio de distance et la parallaxe verticale et horizontale pour chaque array pour avoir un niveau cohérent où que soient vos entrées sur scène. C'est particulièrement important si vos entrées sont des acteurs, chanteurs ou instruments acoustiques sur scène. Vous pouvez aussi tester l'ajout d'effet Haas pour retarder tout le système si vous sentez que le WFS est trop en avance ou ajoute du filtrage en peigne avec le son acoustique.\nVous pouvez suivre un workflow différent pour l'accord ou viser des réglages différents selon les situations.
  - [ ] OK    Fix: 

- **`title`**
  - EN: System Tuning
  - FR: Accord du système
  - [ ] OK    Fix: 

## `inputs.dialogs`

- **`exportConfig`**
  - EN: Export Input Configuration
  - FR: Exporter configuration entrées
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration
  - FR: Importer configuration entrées
  - [ ] OK    Fix: 

- **`selectChannel`**
  - EN: Select Channel
  - FR: Sélectionner le canal
  - [ ] OK    Fix: 

- **`selectColour`**
  - EN: Input Colour
  - FR: Couleur de l'entrée
  - [ ] OK    Fix: 

- **`snapshotIdentity.fixNumbers`**
  - EN: Fix numbers first
  - FR: Corriger les numéros d'abord
  - [ ] OK    Fix: 

- **`snapshotIdentity.intro`**
  - EN: Snapshot '{name}' was stored when these channels were on other hardware inputs:
  - FR: Le snapshot « {name} » a été enregistré quand ces canaux étaient sur d'autres entrées matérielles :
  - [ ] OK    Fix: 

- **`snapshotIdentity.noFix`**
  - EN: No one-to-one hardware match was found, so no automatic renumbering is offered. If the rig was re-cabled on purpose, proceed; otherwise cancel and check the channel list.
  - FR: Aucune correspondance matérielle un-à-un n'a été trouvée, aucune renumérotation automatique n'est proposée. Si le câblage a été modifié volontairement, continuez ; sinon annulez et vérifiez la liste des canaux.
  - [ ] OK    Fix: 

- **`snapshotIdentity.proceedNote`**
  - EN: Proceed applies the snapshot by channel number as it is. Cancel leaves everything unchanged.
  - FR: Continuer applique le snapshot par numéro de canal tel quel. Annuler ne change rien.
  - [ ] OK    Fix: 

- **`snapshotIdentity.title`**
  - EN: Snapshot stored under a different patching
  - FR: Snapshot enregistré avec un autre patch
  - [ ] OK    Fix: 

- **`snapshotNameLabel`**
  - EN: Name:
  - FR: Nom :
  - [ ] OK    Fix: 

- **`snapshotOverwriteWarning`**
  - EN: A snapshot with this name already exists — it will be overwritten.
  - FR: Un snapshot portant ce nom existe déjà — il sera écrasé.
  - [ ] OK    Fix: 

- **`storeSnapshotMessage`**
  - EN: Enter a name for the new snapshot:
  - FR: Entrez un nom pour le nouveau snapshot :
  - [ ] OK    Fix: 

- **`storeSnapshotTitle`**
  - EN: Store New Snapshot
  - FR: Enregistrer un nouveau snapshot
  - [ ] OK    Fix: 

- **`trackingConflictCluster`**
  - EN: Input {current} has tracking enabled, but Input {existing} in Cluster {cluster} is already tracked.\n\nOnly one tracked input per cluster is allowed.
  - FR: L'entrée {current} a le tracking activé, mais l'entrée {existing} du cluster {cluster} est déjà suivie.\n\nUn seul tracking actif par cluster est autorisé.
  - [ ] OK    Fix: 

- **`trackingConflictContinue`**
  - EN: Continue (disable tracking)
  - FR: Continuer (désactiver le tracking)
  - [ ] OK    Fix: 

- **`trackingConflictSwitch`**
  - EN: Input {existing} in Cluster {cluster} already has tracking enabled.\n\nOnly one tracked input per cluster is allowed.\n\nDo you want to disable tracking on Input {existing} and enable it on Input {to}?
  - FR: L'entrée {existing} du cluster {cluster} a déjà le tracking activé.\n\nUn seul tracking actif par cluster est autorisé.\n\nVoulez-vous désactiver le tracking sur l'entrée {existing} et l'activer sur l'entrée {to} ?
  - [ ] OK    Fix: 

- **`trackingConflictTitle`**
  - EN: Tracking Conflict
  - FR: Conflit de tracking
  - [ ] OK    Fix: 

- **`trackingConflictYes`**
  - EN: Yes, switch tracking
  - FR: Oui, transférer le tracking
  - [ ] OK    Fix: 

## `inputs.effectSends`

- **`gesture.allOff`**
  - EN: Input Effect Sends All Off
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`gesture.allOn`**
  - EN: Input Effect Sends All On
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hint`**
  - EN: One strip per effect: the fader, or a value typed below it, sets this input's send level into the effect, the button switches the send without changing the level.
  - FR: Une tranche par effet : le fader, ou une valeur saisie en dessous, règle le niveau d'envoi de cette entrée vers l'effet, le bouton active ou coupe l'envoi sans changer le niveau.
  - [ ] OK    Fix: 

- **`none`**
  - EN: No effect channels. Set an Effects Channels count on System Config.
  - FR: Aucun canal d'effet. Définissez un nombre de Effects Channels dans System Config.
  - [ ] OK    Fix: 

## `inputs.gradientMap`

- **`help.blackValue`**
  - EN: Parameter value mapped to black (0.00–1.00)
  - FR: Valeur du paramètre mappée au noir (0.00–1.00)
  - [ ] OK    Fix: 

- **`help.blur`**
  - EN: Edge blur in meters
  - FR: Flou des bords en mètres
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes, or the whole layer when nothing is selected (Ctrl/Cmd+C). Shapes can be pasted on the Map tab too, at the same position.
  - FR: Copier les formes sélectionnées, ou toute la couche si rien n'est sélectionné (Ctrl/Cmd+C). Les formes peuvent aussi être collées dans l'onglet Map, à la même position.
  - [ ] OK    Fix: 

- **`help.curve`**
  - EN: Gamma curve (-1 to 1, 0 = linear)
  - FR: Courbe gamma (-1 à 1, 0 = linéaire)
  - [ ] OK    Fix: 

- **`help.ellipseTool`**
  - EN: Draw ellipse
  - FR: Dessiner une ellipse
  - [ ] OK    Fix: 

- **`help.fillTool`**
  - EN: Apply uniform fill to shape
  - FR: Appliquer un remplissage uniforme à la forme
  - [ ] OK    Fix: 

- **`help.fillValue`**
  - EN: Fill brightness (0 = black, 1 = white)
  - FR: Luminosité de remplissage (0 = noir, 1 = blanc)
  - [ ] OK    Fix: 

- **`help.layerEnable`**
  - EN: Enable/disable layer (affects output and OSC)
  - FR: Activer/désactiver la couche (affecte la sortie et OSC)
  - [ ] OK    Fix: 

- **`help.layerSelect`**
  - EN: Select this layer for editing
  - FR: Sélectionner cette couche pour l'édition
  - [ ] OK    Fix: 

- **`help.layerVisible`**
  - EN: Show/hide layer preview on canvas
  - FR: Afficher/masquer l'aperçu de la couche sur le canevas
  - [ ] OK    Fix: 

- **`help.linGradTool`**
  - EN: Apply linear gradient to shape
  - FR: Appliquer un dégradé linéaire à la forme
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes or a layer from the clipboard (Ctrl/Cmd+V). Shapes copied on the Map tab land in place; an open line is closed with a straight edge.
  - FR: Coller des formes ou une couche depuis le presse-papiers (Ctrl/Cmd+V). Les formes copiées dans l'onglet Map arrivent à la même place ; une ligne ouverte est fermée par un segment droit.
  - [ ] OK    Fix: 

- **`help.polygonTool`**
  - EN: Draw polygon (double-click to close)
  - FR: Dessiner un polygone (double-clic pour fermer)
  - [ ] OK    Fix: 

- **`help.radGradTool`**
  - EN: Apply radial gradient to shape
  - FR: Appliquer un dégradé radial à la forme
  - [ ] OK    Fix: 

- **`help.rectTool`**
  - EN: Draw rectangle
  - FR: Dessiner un rectangle
  - [ ] OK    Fix: 

- **`help.selectTool`**
  - EN: Select and move shapes
  - FR: Sélectionner et déplacer les formes
  - [ ] OK    Fix: 

- **`help.shapeBackward`**
  - EN: Move selected shape(s) one step back, under the next shape (Page Down)
  - FR: Reculer la ou les formes sélectionnées d'un cran, sous la forme suivante (Page suiv.)
  - [ ] OK    Fix: 

- **`help.shapeDelete`**
  - EN: Delete selected shape(s)
  - FR: Supprimer la ou les formes sélectionnées
  - [ ] OK    Fix: 

- **`help.shapeEnable`**
  - EN: Enable/disable shape
  - FR: Activer/désactiver la forme
  - [ ] OK    Fix: 

- **`help.shapeForward`**
  - EN: Move selected shape(s) one step forward, over the next shape (Page Up)
  - FR: Avancer la ou les formes sélectionnées d'un cran, au-dessus de la forme suivante (Page préc.)
  - [ ] OK    Fix: 

- **`help.shapeLock`**
  - EN: Lock shape position
  - FR: Verrouiller la position de la forme
  - [ ] OK    Fix: 

- **`help.shapeToBack`**
  - EN: Send selected shape(s) to the back: the top shape covers those below (End; Page Down = one step)
  - FR: Mettre la ou les formes sélectionnées à l'arrière-plan : la forme du dessus masque celles du dessous (Fin ; Page suiv. = un cran)
  - [ ] OK    Fix: 

- **`help.shapeToFront`**
  - EN: Bring selected shape(s) to the front: the top shape covers those below (Home; Page Up = one step)
  - FR: Mettre la ou les formes sélectionnées au premier plan : la forme du dessus masque celles du dessous (Début ; Page préc. = un cran)
  - [ ] OK    Fix: 

- **`help.whiteValue`**
  - EN: Parameter value mapped to white (0.00–1.00)
  - FR: Valeur du paramètre mappée au blanc (0.00–1.00)
  - [ ] OK    Fix: 

- **`hints.darkMaxAtten`**
  - EN: Dark = max attenuation | Light = none
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHF`**
  - EN: Dark = max HF shelf | Light = none
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.darkMaxHeight`**
  - EN: Dark = max height | Light = ground
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.polygonClose`**
  - EN: Double-click to close polygon
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxAtten`**
  - EN: White = max attenuation | Black = none
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHF`**
  - EN: White = max HF shelf | Black = none
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`hints.whiteMaxHeight`**
  - EN: White = max height | Black = ground
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`messages.linesSkipped`**
  - EN: {count} two-point line(s) skipped: a line encloses no area
  - FR: {count} ligne(s) à deux points ignorée(s) : une ligne n'entoure aucune surface
  - [ ] OK    Fix: 

- **`warnings.heightRatioZero`**
  - EN: Height Ratio is 0% — increase it for height to take effect
  - FR: Le ratio de hauteur est à 0% — augmentez-le pour que la hauteur soit prise en compte
  - [ ] OK    Fix: 

## `inputs.help`

- **`admMapping`**
  - EN: Assign this input to an ADM-OSC mapping for position receive/transmit.
  - FR: Assigner cette entrée à un mappage ADM-OSC pour la réception/transmission de position.
  - [ ] OK    Fix: 

- **`arrayAttenDial`**
  - EN: Attenuation for Array {num} (-60 to 0 dB).
  - FR: Atténuation pour l'array {num} (-60 à 0 dB).
  - [ ] OK    Fix: 

- **`attenuationLawButton`**
  - EN: Attenuation Law Model (Linear Decrease of Volume with Distance Between Object and Speaker or Squared).
  - FR: Modèle d'Attenuation Law (décroissance linéaire du volume avec la distance entre l'objet et l'enceinte, ou quadratique).
  - [ ] OK    Fix: 

- **`attenuationSlider`**
  - EN: Input Channel Attenuation.
  - FR: Atténuation du canal d'entrée.
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Input Channel Number and Selection.
  - FR: Numéro et sélection du canal d'entrée.
  - [ ] OK    Fix: 

- **`clearSnapshotSelection`**
  - EN: Clear the snapshot selection. With no snapshot selected, Edit Scope sets the scope of the next snapshot to be stored.
  - FR: Désélectionner le snapshot. Sans snapshot sélectionné, Edit Scope règle le filtre du prochain snapshot à enregistrer.
  - [ ] OK    Fix: 

- **`clusterSelector`**
  - EN: Object is Part of a Cluster.
  - FR: L'objet fait partie d'un cluster.
  - [ ] OK    Fix: 

- **`colourSwatch`**
  - EN: Input Colour: the colour identifying this input on the map, the channel tiles and the patch matrix. Auto derives it from the channel number.
  - FR: Couleur de l'entrée : la couleur qui identifie cette entrée sur la carte, les tuiles de canaux et la matrice de patch. Auto la déduit du numéro de canal.
  - [ ] OK    Fix: 

- **`commonAttenDial`**
  - EN: Percentage of the Common Part of the Attenuation for selected Object Relative to All Outputs.
  - FR: Pourcentage de la partie commune de l'atténuation pour l'objet sélectionné par rapport à toutes les sorties.
  - [ ] OK    Fix: 

- **`constraintDistanceButton`**
  - EN: Limit Position to Distance Range from Origin (for Cylindrical/Spherical modes).
  - FR: Limiter la position à une plage de distance depuis l'origine (pour les modes cylindrique/sphérique).
  - [ ] OK    Fix: 

- **`constraintXButton`**
  - EN: Limit Position to the Bounds of the Stage in Width.
  - FR: Limiter la position aux limites de la scène en largeur.
  - [ ] OK    Fix: 

- **`constraintYButton`**
  - EN: Limit Position to the Bounds of the Stage in Depth.
  - FR: Limiter la position aux limites de la scène en profondeur.
  - [ ] OK    Fix: 

- **`constraintZButton`**
  - EN: Limit Position to the Bounds of the Stage in Height.
  - FR: Limiter la position aux limites de la scène en hauteur.
  - [ ] OK    Fix: 

- **`coordModeSelector`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - FR: Mode d'affichage des coordonnées : Cartésien (X/Y/Z), Cylindrique (rayon/azimut/hauteur) ou Sphérique (rayon/azimut/élévation).
  - [ ] OK    Fix: 

- **`delayLatencySlider`**
  - EN: Input Channel Delay (positive values) or Latency Compensation (negative values).
  - FR: Délai du canal d'entrée (valeurs positives) ou compensation de latence (valeurs négatives).
  - [ ] OK    Fix: 

- **`deleteSnapshot`**
  - EN: Delete the selected snapshot, with confirmation.
  - FR: Supprimer le snapshot sélectionné avec confirmation.
  - [ ] OK    Fix: 

- **`directivitySlider`**
  - EN: How Wide is the Brightness of The Object.
  - FR: Largeur du cône de brillance de l'objet.
  - [ ] OK    Fix: 

- **`distanceAttenDial`**
  - EN: Attenuation per Meter Between Object and Speaker.
  - FR: Atténuation par mètre entre l'objet et l'enceinte.
  - [ ] OK    Fix: 

- **`distanceMaxEditor`**
  - EN: Maximum Distance from Origin in Meters.
  - FR: Distance maximale depuis l'origine en mètres.
  - [ ] OK    Fix: 

- **`distanceMinEditor`**
  - EN: Minimum Distance from Origin in Meters.
  - FR: Distance minimale depuis l'origine en mètres.
  - [ ] OK    Fix: 

- **`distanceRangeSlider`**
  - EN: Set Minimum and Maximum Distance from Origin.
  - FR: Définir la distance minimale et maximale depuis l'origine.
  - [ ] OK    Fix: 

- **`distanceRatioDial`**
  - EN: Attenuation Ratio for Squared Model.
  - FR: Ratio d'atténuation pour le modèle quadratique.
  - [ ] OK    Fix: 

- **`editScope`**
  - EN: Open the Snapshot Scope window for the selected snapshot.
  - FR: Ouvrir la fenêtre de filtre du snapshot sélectionné.
  - [ ] OK    Fix: 

- **`effectSendLevel`**
  - EN: Level of this input's send into the effect (-92 to 0 dB). Drag the fader, or click the value to type it; the wheel nudges it.
  - FR: Niveau de l'envoi de cette entrée vers l'effet (-92 à 0 dB). Glissez le fader, ou cliquez sur la valeur pour la saisir ; la molette l'ajuste finement.
  - [ ] OK    Fix: 

- **`effectSendToggle`**
  - EN: Switch this input's send into the effect on or off. The level is kept.
  - FR: Active ou coupe l'envoi de cette entrée vers l'effet. Le niveau est conservé.
  - [ ] OK    Fix: 

- **`effectSendsAllOff`**
  - EN: Switch this input's send into every effect off.
  - FR: Coupe l'envoi de cette entrée vers tous les effets.
  - [ ] OK    Fix: 

- **`effectSendsAllOn`**
  - EN: Switch this input's send into every effect on.
  - FR: Active l'envoi de cette entrée vers tous les effets.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Input Configuration to file (with file explorer window).
  - FR: Exporter la configuration d'entrée vers un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`flipXButton`**
  - EN: X will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - FR: X sera symétrique par rapport à l'origine. La navigation au clavier sera inversée.
  - [ ] OK    Fix: 

- **`flipYButton`**
  - EN: Y will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - FR: Y sera symétrique par rapport à l'origine. La navigation au clavier sera inversée.
  - [ ] OK    Fix: 

- **`flipZButton`**
  - EN: Z will be Symetrical to the Origin. Keyboard Nudging will be Inverted.
  - FR: Z sera symétrique par rapport à l'origine. La navigation au clavier sera inversée.
  - [ ] OK    Fix: 

- **`frActiveButton`**
  - EN: Enable Simulated Floor Reflections for the Object.
  - FR: Activer la simulation des Floor Reflections pour l'objet.
  - [ ] OK    Fix: 

- **`frAttenuationSlider`**
  - EN: Attenuation of the Simulated Floor Reflections for the Object.
  - FR: Atténuation des Floor Reflections simulées pour l'objet.
  - [ ] OK    Fix: 

- **`frDiffusionDial`**
  - EN: Diffusion Effect of the Simulated Floor Reflections for the Object.
  - FR: Effet de diffusion des Floor Reflections simulées pour l'objet.
  - [ ] OK    Fix: 

- **`frHighShelfActiveButton`**
  - EN: Enable High Shelf Filter for Floor Reflections.
  - FR: Activer le filtre High Shelf pour les Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfFreqSlider`**
  - EN: High Shelf Frequency for Floor Reflections.
  - FR: Fréquence du High Shelf pour les Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfGainSlider`**
  - EN: High Shelf Gain for Floor Reflections.
  - FR: Gain du High Shelf pour les Floor Reflections.
  - [ ] OK    Fix: 

- **`frHighShelfSlopeSlider`**
  - EN: High Shelf Slope for Floor Reflections.
  - FR: Pente du High Shelf pour les Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutActiveButton`**
  - EN: Enable Low Cut Filter for Floor Reflections.
  - FR: Activer le filtre Low Cut pour les Floor Reflections.
  - [ ] OK    Fix: 

- **`frLowCutFreqSlider`**
  - EN: Low Cut Frequency for Floor Reflections.
  - FR: Fréquence du Low Cut pour les Floor Reflections.
  - [ ] OK    Fix: 

- **`heightFactorDial`**
  - EN: Take Elevation of Object into Account Fully, Partially or Not.
  - FR: Prendre en compte l'élévation de l'objet entièrement, partiellement ou pas du tout.
  - [ ] OK    Fix: 

- **`hfShelfSlider`**
  - EN: How Much Brightness is lost in the Back of the Object, Out of its Brightness Cone.
  - FR: Atténuation des hautes fréquences à l'arrière de l'objet, hors de son cône de brillance.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Input Configuration from file (with file explorer window).
  - FR: Importer la configuration d'entrée depuis un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`inputDirectivityDial`**
  - EN: Where is the Object pointing to in the Horizontal Plane.
  - FR: Direction de l'objet dans le plan horizontal.
  - [ ] OK    Fix: 

- **`jitterSlider`**
  - EN: Sphere of Rapid Movements of the Object.
  - FR: Sphère des mouvements rapides de l'objet.
  - [ ] OK    Fix: 

- **`lfoActiveButton`**
  - EN: Enable or Disable the Periodic Movement of the Object (LFO).
  - FR: Activer ou désactiver le mouvement périodique de l'objet (LFO).
  - [ ] OK    Fix: 

- **`lfoAmplitudeXSlider`**
  - EN: Width of Movement in Relation to Base Position of the Object.
  - FR: Largeur du mouvement par rapport à la position de base de l'objet.
  - [ ] OK    Fix: 

- **`lfoAmplitudeYSlider`**
  - EN: Depth of Movement in Relation to Base Position of the Object.
  - FR: Profondeur du mouvement par rapport à la position de base de l'objet.
  - [ ] OK    Fix: 

- **`lfoAmplitudeZSlider`**
  - EN: Height of Movement in Relation to Base Position of the Object.
  - FR: Hauteur du mouvement par rapport à la position de base de l'objet.
  - [ ] OK    Fix: 

- **`lfoGyrophoneSelector`**
  - EN: Rotation of the Brightness Cone of the Object.
  - FR: Rotation du cône de brillance de l'objet.
  - [ ] OK    Fix: 

- **`lfoPeriodDial`**
  - EN: Base Period of the Movement of the Object.
  - FR: Période de base du mouvement de l'objet.
  - [ ] OK    Fix: 

- **`lfoPhaseDial`**
  - EN: Phase Offset of the Movement of the Object.
  - FR: Décalage de phase du mouvement de l'objet.
  - [ ] OK    Fix: 

- **`lfoPhaseXDial`**
  - EN: Phase Offset of the Movement of the Object in Width.
  - FR: Décalage de phase du mouvement de l'objet en largeur.
  - [ ] OK    Fix: 

- **`lfoPhaseYDial`**
  - EN: Phase Offset of the Movement of the Object in Depth.
  - FR: Décalage de phase du mouvement de l'objet en profondeur.
  - [ ] OK    Fix: 

- **`lfoPhaseZDial`**
  - EN: Phase Offset of the Movement of the Object in Height.
  - FR: Décalage de phase du mouvement de l'objet en hauteur.
  - [ ] OK    Fix: 

- **`lfoRateXSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Width.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base, en largeur.
  - [ ] OK    Fix: 

- **`lfoRateYSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Depth.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base, en profondeur.
  - [ ] OK    Fix: 

- **`lfoRateZSlider`**
  - EN: Faster or Slower Movement in Relation to Base Period in Height.
  - FR: Mouvement plus rapide ou plus lent par rapport à la période de base, en hauteur.
  - [ ] OK    Fix: 

- **`lfoShapeXSelector`**
  - EN: Movement Behaviour of the Object in Width.
  - FR: Comportement du mouvement de l'objet en largeur.
  - [ ] OK    Fix: 

- **`lfoShapeYSelector`**
  - EN: Movement Behaviour of the Object in Depth.
  - FR: Comportement du mouvement de l'objet en profondeur.
  - [ ] OK    Fix: 

- **`lfoShapeZSelector`**
  - EN: Movement Behaviour of the Object in Height.
  - FR: Comportement du mouvement de l'objet en hauteur.
  - [ ] OK    Fix: 

- **`lsActiveButton`**
  - EN: If You Need to Reduce the Level in Speakers Close to the Object. (eg. Loud Source Present on Stage)
  - FR: Si vous avez besoin de réduire le niveau dans les haut-parleurs proches de l'objet (ex. : source forte présente sur scène).
  - [ ] OK    Fix: 

- **`lsAttenuationSlider`**
  - EN: Constant Attenuation of Speakers Around the Object.
  - FR: Atténuation constante des haut-parleurs autour de l'objet.
  - [ ] OK    Fix: 

- **`lsPeakEnableButton`**
  - EN: Enable or Disable the Fast (Peak) Compressor for the Live Source Tamer.
  - FR: Activer ou désactiver le compresseur rapide (crête) pour le Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsPeakRatioDial`**
  - EN: Ratio to Apply the Fast Compression for Speakers Around the Object.
  - FR: Ratio appliqué à la compression rapide pour les haut-parleurs autour de l'objet.
  - [ ] OK    Fix: 

- **`lsPeakThresholdSlider`**
  - EN: Fast Compression Threshold for Speakers Around the Object to Control Transients.
  - FR: Seuil de compression rapide pour les haut-parleurs autour de l'objet, pour contrôler les transitoires.
  - [ ] OK    Fix: 

- **`lsRadiusSlider`**
  - EN: How Far does the Attenuation Affect The Speakers.
  - FR: Jusqu'où l'atténuation affecte les haut-parleurs.
  - [ ] OK    Fix: 

- **`lsShapeSelector`**
  - EN: Profile of the Attenuation Around the Object.
  - FR: Profil de l'atténuation autour de l'objet.
  - [ ] OK    Fix: 

- **`lsSlowEnableButton`**
  - EN: Enable or Disable the Slow Compressor for the Live Source Tamer.
  - FR: Activer ou désactiver le compresseur lent pour le Live Source Tamer.
  - [ ] OK    Fix: 

- **`lsSlowRatioDial`**
  - EN: Ratio to Apply the Slow Compression for Speakers Around the Object.
  - FR: Ratio appliqué à la compression lente pour les haut-parleurs autour de l'objet.
  - [ ] OK    Fix: 

- **`lsSlowThresholdSlider`**
  - EN: Slow Compression Threshold for Speakers Around the Object to Control Sustained Level.
  - FR: Seuil de compression lente pour les haut-parleurs autour de l'objet, pour contrôler le niveau soutenu.
  - [ ] OK    Fix: 

- **`mapLockButton`**
  - EN: Prevent Interaction on the Map Tab
  - FR: Empêcher l'interaction sur l'onglet Carte.
  - [ ] OK    Fix: 

- **`mapVisibilityButton`**
  - EN: Make Visible or Hide The Selected Input on the Map
  - FR: Afficher ou masquer l'entrée sélectionnée sur la carte.
  - [ ] OK    Fix: 

- **`maxSpeedActiveButton`**
  - EN: Enable or Disable Speed Limiting for Object.
  - FR: Activer ou désactiver la limitation de vitesse pour l'objet.
  - [ ] OK    Fix: 

- **`maxSpeedDial`**
  - EN: Maximum Speed Limit for Object.
  - FR: Limite de vitesse maximale pour l'objet.
  - [ ] OK    Fix: 

- **`minimalLatencyButton`**
  - EN: Select between Acoustic Precedence and Minimal Latency for Amplification Precedence.
  - FR: Choisir entre Acoustic Precedence et Minimal Latency pour la précédence d'amplification.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Mute Output {num} for this Object.
  - FR: Couper la sortie {num} pour cet objet.
  - [ ] OK    Fix: 

- **`muteMacrosSelector`**
  - EN: Mute Macros for Fast Muting and Unmuting of Arrays.
  - FR: Mute Macros pour couper et réactiver rapidement les arrays.
  - [ ] OK    Fix: 

- **`muteReverbSendsButton`**
  - EN: Mute sends from this input to all reverb channels.
  - FR: Couper les envois de cette entrée vers tous les canaux de réverbération.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Input Channel Name (editable).
  - FR: Nom affiché du canal d'entrée (modifiable).
  - [ ] OK    Fix: 

- **`nudgeHint1`**
  - EN:  Nudge with Left and Right Arrow Keys.
  - FR:  Ajuster avec les touches Gauche et Droite.
  - [ ] OK    Fix: 

- **`nudgeHint2`**
  - EN:  Nudge with Up and Down Arrow Keys.
  - FR:  Ajuster avec les touches Haut et Bas.
  - [ ] OK    Fix: 

- **`nudgeHint3`**
  - EN:  Nudge with Page Up and Page Down Keys.
  - FR:  Ajuster avec Page Haut et Page Bas.
  - [ ] OK    Fix: 

- **`offset1`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - FR: Décalage {name} de l'objet ({unit}). Ajusté lorsque le suivi est activé.
  - [ ] OK    Fix: 

- **`offset2`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - FR: Décalage {name} de l'objet ({unit}). Ajusté lorsque le suivi est activé.
  - [ ] OK    Fix: 

- **`offset3`**
  - EN: Object Offset {name} ({unit}). Adjusted when Tracking is Enabled.
  - FR: Décalage {name} de l'objet ({unit}). Ajusté lorsque le suivi est activé.
  - [ ] OK    Fix: 

- **`otomoAbsRelButton`**
  - EN: Select Relative or Absolute Coordinates of Displacement.
  - FR: Choisir des coordonnées de déplacement relatives ou absolues.
  - [ ] OK    Fix: 

- **`otomoCoordMode`**
  - EN: Coordinate display mode for AutomOtion destinations: Cartesian (X/Y/Z), Cylindrical (r/θ/Z), or Spherical (r/θ/φ).
  - FR: Mode de coordonnées pour les destinations AutomOtion : Cartésien (X/Y/Z), Cylindrique (r/θ/Z) ou Sphérique (r/θ/φ).
  - [ ] OK    Fix: 

- **`otomoCurveDial`**
  - EN: Bend the Path to the Left (Negative) or Right (Positive) of the Direction of Travel.
  - FR: Courber la trajectoire vers la gauche (négatif) ou la droite (positif) du sens de déplacement.
  - [ ] OK    Fix: 

- **`otomoDest1`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - FR: Destination relative ou absolue {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest2`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - FR: Destination relative ou absolue {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDest3`**
  - EN: Relative or Absolute Destination {name} ({unit}).
  - FR: Destination relative ou absolue {name} ({unit}).
  - [ ] OK    Fix: 

- **`otomoDurationDial`**
  - EN: Duration of the Movement in Seconds (0.1s to 1 hour).
  - FR: Durée du mouvement en secondes (0,1 s à 1 heure).
  - [ ] OK    Fix: 

- **`otomoPauseButton`**
  - EN: Pause and Resume the Movement.
  - FR: Mettre en pause et reprendre le mouvement.
  - [ ] OK    Fix: 

- **`otomoPauseResumeAllButton`**
  - EN: Pause or Resume All Active Movements Globally.
  - FR: Mettre en pause ou reprendre globalement tous les mouvements actifs.
  - [ ] OK    Fix: 

- **`otomoResetDial`**
  - EN: Set the Reset Level for the Automatic Trigger.
  - FR: Définir le niveau de réinitialisation pour le déclenchement automatique.
  - [ ] OK    Fix: 

- **`otomoSpeedProfileDial`**
  - EN: Constant Speed or Gradual Acceleration and Slow Down at the Start and the End of the Movement.
  - FR: Vitesse constante ou accélération et décélération graduelles au début et à la fin du mouvement.
  - [ ] OK    Fix: 

- **`otomoStartButton`**
  - EN: Start the Movement Manually.
  - FR: Démarrer le mouvement manuellement.
  - [ ] OK    Fix: 

- **`otomoStayReturnButton`**
  - EN: At the End of the Movement, should the Source Stay or Return to the Original Position.
  - FR: À la fin du mouvement, la source reste-t-elle ou revient-elle à la position d'origine.
  - [ ] OK    Fix: 

- **`otomoStopAllButton`**
  - EN: Stop All Active Movements Globally.
  - FR: Arrêter globalement tous les mouvements actifs.
  - [ ] OK    Fix: 

- **`otomoStopButton`**
  - EN: Stop the Movement.
  - FR: Arrêter le mouvement.
  - [ ] OK    Fix: 

- **`otomoThresholdDial`**
  - EN: Set the Threshold for the Automatic Trigger of the Movement.
  - FR: Définir le seuil pour le déclenchement automatique du mouvement.
  - [ ] OK    Fix: 

- **`otomoTriggerButton`**
  - EN: Manual Start of Displacement or Automatic Trigger on the Audio Level.
  - FR: Démarrage manuel du déplacement ou déclenchement automatique sur le niveau audio.
  - [ ] OK    Fix: 

- **`pathModeButton`**
  - EN: Enable Path Mode to Follow Drawn Movement Paths Instead of Direct Lines.
  - FR: Activer le mode Path pour suivre les trajectoires de mouvement dessinées au lieu de lignes directes.
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Object {name} ({unit}).
  - FR: {name} de l'objet ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Object {name} ({unit}).
  - FR: {name} de l'objet ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Object {name} ({unit}).
  - FR: {name} de l'objet ({unit}).
  - [ ] OK    Fix: 

- **`positionJoystick`**
  - EN: Drag to adjust X/Y position in real-time. Returns to center on release.
  - FR: Glisser pour ajuster la position X/Y en temps réel. Revient au centre au relâchement.
  - [ ] OK    Fix: 

- **`positionZSlider`**
  - EN: Drag to adjust Z (height) position in real-time. Returns to center on release.
  - FR: Glisser pour ajuster la position Z (hauteur) en temps réel. Revient au centre au relâchement.
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Input Configuration from backup file.
  - FR: Recharger la configuration d'entrée depuis le fichier de sauvegarde.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Input Configuration from file.
  - FR: Recharger la configuration d'entrée depuis le fichier.
  - [ ] OK    Fix: 

- **`reloadSnapshot`**
  - EN: Reload the selected snapshot (inputs and effects), taking the scope into account.
  - FR: Recharger le snapshot sélectionné (entrées et effets) en tenant compte du filtre.
  - [ ] OK    Fix: 

- **`reloadWithoutScope`**
  - EN: Reload the selected snapshot (inputs and effects) without the scope.
  - FR: Recharger le snapshot sélectionné (entrées et effets) sans le filtre.
  - [ ] OK    Fix: 

- **`sidelinesActiveButton`**
  - EN: Enable Automatic Muting when Source Approaches Stage Edges. Does Not Apply to Downstage (Front) Edge.
  - FR: Activer le mute automatique quand la source approche des bords de la scène. Ne s'applique pas au bord avant (côté public).
  - [ ] OK    Fix: 

- **`sidelinesFringeDial`**
  - EN: Fringe Zone Size in Meters. Outer Half is Full Mute, Inner Half Fades Linearly.
  - FR: Taille de la zone de transition en mètres. La moitié externe coupe complètement, la moitié interne atténue linéairement.
  - [ ] OK    Fix: 

- **`snapshotSelector`**
  - EN: Select a snapshot without loading it.
  - FR: Sélectionner un snapshot sans le charger.
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Listen to Binaural Rendering of this channel.
  - FR: Écouter le Binaural Renderer de ce canal.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - FR: Simple : une entrée à la fois. Multi : plusieurs entrées simultanément.
  - [ ] OK    Fix: 

- **`stereoAxisDial`**
  - EN: Rotates the stereo axis, positive counter-clockwise seen from above. 0 = automatic: the pair spreads perpendicular to the line from the origin to the source. Use it to aim a pair sitting at the centre of a circular rig. ±180° swaps left and right. A Space Mouse twist with Shift held, or a Shift + second-finger rotation on the map, changes it too. With Axis Lock on, this becomes an absolute bearing measured from house left/right. The mouse wheel on the map turns it too when the pair is selected.
  - FR: Fait pivoter l'axe stéréo, positif dans le sens antihoraire vu de dessus. 0 = automatique : la paire s'étale perpendiculairement à la ligne allant de l'origine à la source. Permet d'orienter une paire placée au centre d'un dispositif circulaire. ±180° échange la gauche et la droite. Une Space Mouse avec Maj enfoncée (torsion) ou un deuxième doigt avec Maj sur la carte (rotation) le modifie aussi. Avec l'Axe fixe activé, il devient une orientation absolue mesurée depuis gauche/droite de la salle. La molette sur la carte le tourne également lorsque la paire est sélectionnée.
  - [ ] OK    Fix: 

- **`stereoAxisLockButton`**
  - EN: Locks the stereo image orientation: the pair spreads house left/right turned by the Axis value alone, instead of following the line from the origin to the source. Use it when the image has to hold still while the source walks. L on the map toggles it for the selected pairs.
  - FR: Verrouille l'orientation de l'image stéréo : la paire s'ouvre à gauche/droite de la salle, tournée par la seule valeur d'Axe, au lieu de suivre la ligne de l'origine à la source. Utile lorsque l'image doit rester fixe pendant que la source se déplace. L sur la carte l'active ou la désactive pour les paires sélectionnées.
  - [ ] OK    Fix: 

- **`stereoWidthDial`**
  - EN: Stereo image width in metres: the physical distance between the pair's left and right legs. The channel position stays the centre of the pair. Behaves the same on straight, curved, circular and side arrays. 0 m collapses the pair to a point source. A Space Mouse push/pull with Shift held, or a Shift + second-finger pinch on the map, changes it too.
  - FR: Largeur de l'image stéréo en mètres : la distance physique entre les branches gauche et droite de la paire. La position du canal reste le centre de la paire. Comportement identique sur les réseaux droits, courbes, circulaires et latéraux. 0 m réduit la paire à une source ponctuelle. Une Space Mouse avec Maj enfoncée (pousser/tirer) ou un deuxième doigt avec Maj sur la carte (pincement) la modifie aussi.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Input Configuration to file (with backup).
  - FR: Enregistrer la configuration d'entrée dans un fichier (avec sauvegarde).
  - [ ] OK    Fix: 

- **`storeSnapshot`**
  - EN: Store a new snapshot of all the inputs and effects.
  - FR: Enregistrer un nouveau snapshot de toutes les entrées et de tous les effets.
  - [ ] OK    Fix: 

- **`tiltSlider`**
  - EN: Where is the Object pointing to in the Vertical Plane.
  - FR: Direction de l'objet dans le plan vertical.
  - [ ] OK    Fix: 

- **`trackingActiveButton`**
  - EN: Enable or Disable Tracking for Object.
  - FR: Activer ou désactiver le tracking pour l'objet.
  - [ ] OK    Fix: 

- **`trackingIdSelector`**
  - EN: Tracker ID for Object.
  - FR: ID du tracker pour l'objet.
  - [ ] OK    Fix: 

- **`trackingSmoothDial`**
  - EN: Smoothing of Tracking Data for Object.
  - FR: Lissage des données de tracking pour l'objet.
  - [ ] OK    Fix: 

- **`updateSnapshot`**
  - EN: Update the selected snapshot, inputs and effects (with backup).
  - FR: Mettre à jour le snapshot sélectionné, entrées et effets (avec sauvegarde).
  - [ ] OK    Fix: 

## `inputs.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - FR: Entrée {channel} assignée au Groupe {cluster}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Input configuration loaded from backup.
  - FR: Configuration entrées chargée depuis la sauvegarde.
  - [ ] OK    Fix: 

- **`clusterEditAbsolute`**
  - EN: Ctrl+Shift edit: copying value to {count} other input(s) of Cluster {cluster}
  - FR: Édition Ctrl+Maj : valeur copiée sur {count} autre(s) entrée(s) du Groupe {cluster}
  - [ ] OK    Fix: 

- **`clusterEditRelative`**
  - EN: Shift edit: applying relative change to {count} other input(s) of Cluster {cluster}
  - FR: Édition Maj : changement relatif appliqué à {count} autre(s) entrée(s) du Groupe {cluster}
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Input configuration exported.
  - FR: Configuration entrées exportée.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Input configuration imported.
  - FR: Configuration entrées importée.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Input configuration loaded.
  - FR: Configuration entrées chargée.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Input configuration saved.
  - FR: Configuration entrées enregistrée.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - FR: Erreur : {error}
  - [ ] OK    Fix: 

- **`midiBindingConflict`**
  - EN: MIDI ch {ch} note {note} is claimed by both '{first}' and '{other}' — '{first}' wins.
  - FR: Le canal MIDI {ch}, note {note}, est affecté à la fois à « {first} » et à « {other} » — « {first} » l'emporte.
  - [ ] OK    Fix: 

- **`midiBindingNotSaved`**
  - EN: The MIDI note was not saved: OK only keeps the scope for the next new snapshot. Long-press Update Snapshot Scope to save the note.
  - FR: La note MIDI n'a pas été enregistrée : OK ne conserve la portée que pour le prochain nouveau snapshot. Appuyez longuement sur Update Snapshot Scope pour enregistrer la note.
  - [ ] OK    Fix: 

- **`midiPortConnected`**
  - EN: MIDI snapshot recall: '{name}' connected.
  - FR: Rappel MIDI des snapshots : « {name} » connecté.
  - [ ] OK    Fix: 

- **`midiPortDisconnected`**
  - EN: MIDI snapshot recall: '{name}' is not connected. It reconnects when it comes back.
  - FR: Rappel MIDI des snapshots : « {name} » n'est pas connecté. Il se reconnectera dès son retour.
  - [ ] OK    Fix: 

- **`midiPortRefused`**
  - EN: MIDI snapshot recall: '{name}' could not be opened. Another application may be using it. Retrying every 2 s.
  - FR: Rappel MIDI des snapshots : impossible d'ouvrir « {name} ». Une autre application l'utilise peut-être. Nouvelle tentative toutes les 2 s.
  - [ ] OK    Fix: 

- **`noSnapshotSelected`**
  - EN: No snapshot selected.
  - FR: Aucun snapshot sélectionné.
  - [ ] OK    Fix: 

- **`scopeConfigured`**
  - EN: Scope configured for next snapshot.
  - FR: Portée configurée pour le prochain snapshot.
  - [ ] OK    Fix: 

- **`scopeSaved`**
  - EN: Snapshot scope saved.
  - FR: Portée du snapshot enregistrée.
  - [ ] OK    Fix: 

- **`scopeWindowClosed`**
  - EN: The channels or the project folder have changed: the snapshot scope window was closed and nothing of it was kept.
  - FR: Les canaux ou le dossier de projet ont changé : la fenêtre de portée du snapshot a été fermée et rien n'en a été gardé.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - FR: Veuillez d'abord sélectionner un dossier projet dans System Config.
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} set to Single
  - FR: Entrée {channel} définie comme Seul
  - [ ] OK    Fix: 

- **`snapshotActionCancelled`**
  - EN: The snapshot button you were holding was cancelled, because the selection changed.
  - FR: Votre appui long sur le bouton de snapshot a été annulé, car la sélection a changé.
  - [ ] OK    Fix: 

- **`snapshotDeleted`**
  - EN: Snapshot '{name}' deleted.
  - FR: Snapshot '{name}' supprimé.
  - [ ] OK    Fix: 

- **`snapshotEffectsSkipped`**
  - EN: Snapshot '{name}': {n} effect entries skipped, no effect channel {ids}
  - FR: Snapshot « {name} » : {n} entrées d'effet ignorées, pas de canal d'effet {ids}
  - [ ] OK    Fix: 

- **`snapshotEntriesSkipped`**
  - EN: Snapshot '{name}' loaded; {n} entries skipped, no channel {numbers}
  - FR: Snapshot « {name} » chargé ; {n} entrées ignorées, pas de canal {numbers}
  - [ ] OK    Fix: 

- **`snapshotLoaded`**
  - EN: Snapshot '{name}' loaded.
  - FR: Snapshot '{name}' chargé.
  - [ ] OK    Fix: 

- **`snapshotLoadedByMidi`**
  - EN: Snapshot '{name}' recalled by MIDI.
  - FR: Snapshot « {name} » rappelé par MIDI.
  - [ ] OK    Fix: 

- **`snapshotLoadedWithoutScope`**
  - EN: Snapshot '{name}' loaded (without scope).
  - FR: Snapshot '{name}' chargé (sans portée).
  - [ ] OK    Fix: 

- **`snapshotNotFound`**
  - EN: Snapshot '{name}' not found.
  - FR: Snapshot « {name} » introuvable.
  - [ ] OK    Fix: 

- **`snapshotPatchMismatchApplied`**
  - EN: Snapshot '{name}' applied, but it was stored under a different patching ({n} channel(s) differ) — check the channel list
  - FR: Snapshot « {name} » appliqué, mais il a été enregistré avec un autre patch ({n} canal(aux) diffèrent) — vérifiez la liste des canaux
  - [ ] OK    Fix: 

- **`snapshotRecallFailed`**
  - EN: Snapshot '{name}' could not be recalled: {error}
  - FR: Le snapshot « {name} » n'a pas pu être rappelé : {error}
  - [ ] OK    Fix: 

- **`snapshotScopeUpdated`**
  - EN: Snapshot '{name}' scope updated.
  - FR: Portée du snapshot '{name}' mise à jour.
  - [ ] OK    Fix: 

- **`snapshotStored`**
  - EN: Snapshot '{name}' stored.
  - FR: Snapshot '{name}' enregistré.
  - [ ] OK    Fix: 

- **`snapshotUpdated`**
  - EN: Snapshot '{name}' updated.
  - FR: Snapshot '{name}' mis à jour.
  - [ ] OK    Fix: 

- **`trackingDisabled`**
  - EN: Tracking disabled for Input {channel}
  - FR: Tracking désactivé pour Entrée {channel}
  - [ ] OK    Fix: 

- **`trackingSwitched`**
  - EN: Tracking switched from Input {from} to Input {to}
  - FR: Tracking transféré de Entrée {from} à Entrée {to}
  - [ ] OK    Fix: 

## `inputs.warnings`

- **`floorReflections.base`**
  - EN: Floor reflections are enabled for this input but cannot be produced:
  - FR: Les réflexions de sol sont activées pour cette entrée mais ne peuvent pas être produites :
  - [ ] OK    Fix: 

- **`floorReflections.noSpeakers`**
  - EN: no speaker has floor reflections enabled with strictly positive horizontal and vertical parallax (listener head away from and above the speaker).
  - FR: aucun haut-parleur n'a les réflexions de sol activées avec une parallaxe horizontale et verticale strictement positive (tête de l'auditeur éloignée du haut-parleur et au-dessus de lui).
  - [ ] OK    Fix: 

- **`floorReflections.onFloor`**
  - EN: the source is on the floor — raise it above the floor (Z > 0) for reflections.
  - FR: la source est au sol — élevez-la au-dessus du sol (Z > 0) pour obtenir des réflexions.
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: The live-source tamer is enabled for this input, but no speaker has live-source attenuation enabled. Enable it on at least one output for this to take effect.
  - FR: Le dompteur de source live est activé pour cette entrée, mais aucun haut-parleur n'a l'atténuation de source live activée. Activez-la sur au moins une sortie pour qu'elle prenne effet.
  - [ ] OK    Fix: 

- **`minimalLatency`**
  - EN: Minimal latency is enabled for this input, but no speaker has minimal latency enabled. Enable it on at least one output for this to take effect.
  - FR: La latence minimale est activée pour cette entrée, mais aucun haut-parleur n'a la latence minimale activée. Activez-la sur au moins une sortie pour qu'elle prenne effet.
  - [ ] OK    Fix: 

- **`short`**
  - EN: no effect
  - FR: sans effet
  - [ ] OK    Fix: 

## `levelMeter.effects`

- **`tooltip`**
  - EN: effects engine: last {last} ms | budget {budget} ms | 3s peak {peak} ms | {batches} batch(es) per wake
  - FR: moteur d'effets : dernier {last} ms | budget {budget} ms | pic 3 s {peak} ms | {batches} lot(s) par réveil
  - [ ] OK    Fix: 

## `levelMeter.gpuStrip`

- **`inactive`**
  - EN: inactive
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`status`**
  - EN: underruns W:{wu} R:{ru} | depth {wd}/{rd} | latency {wl}/{rl} ms
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms | underruns {under}
  - FR: dernier {last} ms | budget {budget} ms | pic 3 s {peak} ms | sous-alimentations {under}
  - [ ] OK    Fix: 

- **`tooltipNoUnderruns`**
  - EN: last {last} ms | budget {budget} ms | 3s peak {peak} ms
  - FR: dernier {last} ms | budget {budget} ms | pic 3 s {peak} ms
  - [ ] OK    Fix: 

## `levelMeter.tooltips`

- **`clearSolo`**
  - EN: Disengage all solo toggles
  - FR: Désactiver tous les solos
  - [ ] OK    Fix: 

- **`solo`**
  - EN: Display the contribution of the input to all outputs in the Level Meter display (in Single mode) and play binaural render of soloed inputs
  - FR: Afficher la contribution de l'entrée à toutes les sorties dans l'affichage des niveaux (mode Solo unique) et jouer le rendu binaural des entrées en solo
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - FR: Simple : une entrée à la fois. Multi : plusieurs entrées simultanément.
  - [ ] OK    Fix: 

## `map`

- **`detachedMessage`**
  - EN: The map is displayed in a separate window.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `map.messages`

- **`assignedCluster`**
  - EN: Input {channel} assigned to Cluster {cluster}
  - FR: Entrée {channel} assignée au Cluster {cluster}
  - [ ] OK    Fix: 

- **`assignedClusterMulti`**
  - EN: {count} inputs assigned to Cluster {cluster}
  - FR: {count} entrées assignées au Cluster {cluster}
  - [ ] OK    Fix: 

- **`clusterBrokenUp`**
  - EN: Cluster {cluster} broken up
  - FR: Cluster {cluster} dissous
  - [ ] OK    Fix: 

- **`setSingle`**
  - EN: Input {channel} removed from cluster
  - FR: Entrée {channel} retirée du cluster
  - [ ] OK    Fix: 

- **`setSingleMulti`**
  - EN: {count} inputs removed from clusters
  - FR: {count} entrées retirées des clusters
  - [ ] OK    Fix: 

## `map.shapes`

- **`help.colour`**
  - EN: Outline colour of the selected shapes, or of the next shapes drawn.
  - FR: Couleur du contour des formes sélectionnées, ou des prochaines formes dessinées.
  - [ ] OK    Fix: 

- **`help.copy`**
  - EN: Copy the selected shapes (Ctrl/Cmd+C). Pasted on a gradient map, they keep their position.
  - FR: Copier les formes sélectionnées (Ctrl/Cmd+C). Collées sur une carte de gradient, elles gardent leur position.
  - [ ] OK    Fix: 

- **`help.dashed`**
  - EN: Draw the outline dashed.
  - FR: Dessiner le contour en pointillés.
  - [ ] OK    Fix: 

- **`help.delete`**
  - EN: Delete the selected shapes (Delete key).
  - FR: Supprimer les formes sélectionnées (touche Suppr).
  - [ ] OK    Fix: 

- **`help.editPoints`**
  - EN: Drag the points of a line, polygon or rectangle. Double-click a point to remove it, or an edge to add one. Hold Shift to keep the dragged point level or plumb with its neighbour.
  - FR: Déplacer les points d'une ligne, d'un polygone ou d'un rectangle. Un double-clic sur un point le supprime, sur un côté en ajoute un. Maintenir Maj pour garder le point déplacé à l'horizontale ou à la verticale de son voisin.
  - [ ] OK    Fix: 

- **`help.ellipse`**
  - EN: Drag to draw an ellipse. Hold Shift for a circle.
  - FR: Glisser pour dessiner une ellipse. Maintenir Maj pour un cercle.
  - [ ] OK    Fix: 

- **`help.freehand`**
  - EN: Drag to sketch a line. Finishing near the start closes the shape.
  - FR: Glisser pour tracer une ligne. Terminer près du départ ferme la forme.
  - [ ] OK    Fix: 

- **`help.label`**
  - EN: Text shown above the selected shapes. Press Enter to apply.
  - FR: Texte affiché au-dessus des formes sélectionnées. Appuyer sur Entrée pour l'appliquer.
  - [ ] OK    Fix: 

- **`help.line`**
  - EN: Click to add points; double-click or press Enter to finish. The line stays open. Backspace removes the last point, Escape cancels. Hold Shift for horizontal or vertical segments.
  - FR: Cliquer pour ajouter des points ; double-clic ou Entrée pour terminer. La ligne reste ouverte. Retour arrière retire le dernier point, Échap annule. Maintenir Maj pour des segments horizontaux ou verticaux.
  - [ ] OK    Fix: 

- **`help.paste`**
  - EN: Paste shapes (Ctrl/Cmd+V). Shapes from a gradient map land in place; shapes copied on the map are offset by 0.5 m.
  - FR: Coller des formes (Ctrl/Cmd+V). Les formes d'une carte de gradient arrivent à la même place ; celles copiées sur la carte sont décalées de 0,5 m.
  - [ ] OK    Fix: 

- **`help.polygon`**
  - EN: Click to add points; click the first point, double-click or press Enter to close the shape. Hold Shift for horizontal or vertical segments.
  - FR: Cliquer pour ajouter des points ; cliquer sur le premier point, double-cliquer ou appuyer sur Entrée pour fermer la forme. Maintenir Maj pour des segments horizontaux ou verticaux.
  - [ ] OK    Fix: 

- **`help.rectangle`**
  - EN: Drag to draw a rectangle. Hold Shift for a square.
  - FR: Glisser pour dessiner un rectangle. Maintenir Maj pour un carré.
  - [ ] OK    Fix: 

- **`help.select`**
  - EN: Select shapes by their outline: drag to move, the corner handles resize (Shift keeps the proportions), the round handle rotates (Shift snaps to 15°). Drag on empty space to select several; Shift+click adds or removes a shape.
  - FR: Sélectionner les formes par leur contour : glisser pour déplacer, les poignées d'angle redimensionnent (Maj garde les proportions), la poignée ronde fait pivoter (Maj aimante par pas de 15°). Glisser dans le vide pour en sélectionner plusieurs ; Maj+clic ajoute ou retire une forme.
  - [ ] OK    Fix: 

- **`help.width`**
  - EN: Outline width in screen pixels: the same at every zoom.
  - FR: Épaisseur du contour en pixels d'écran : identique à tous les niveaux de zoom.
  - [ ] OK    Fix: 

- **`messages.copied`**
  - EN: {count} shape(s) copied
  - FR: {count} forme(s) copiée(s)
  - [ ] OK    Fix: 

- **`messages.limit`**
  - EN: The map holds at most {count} shapes
  - FR: La carte contient au plus {count} formes
  - [ ] OK    Fix: 

- **`messages.noPoints`**
  - EN: An ellipse has no points to edit: use Select to resize it
  - FR: Une ellipse n'a pas de points à éditer : utiliser Select pour la redimensionner
  - [ ] OK    Fix: 

## `map.tooltips`

- **`detach`**
  - EN: Detach the map into a separate window for dual-screen setups
  - FR: Détacher la carte dans une fenêtre séparée pour les configurations double écran
  - [ ] OK    Fix: 

- **`editShapes`**
  - EN: Draw outline shapes on the map as visual aids: stage edges, set pieces, zones. Inputs are locked while editing; pan and zoom still work. Saved with the system configuration and shown on the remote tablet.
  - FR: Dessiner des formes en contour sur la carte comme aides visuelles : bords de scène, décors, zones. Les entrées sont verrouillées pendant l'édition ; le déplacement et le zoom restent actifs. Enregistrées avec la configuration système et affichées sur la tablette distante.
  - [ ] OK    Fix: 

- **`fitInputs`**
  - EN: Adjust the zoom and panning to fit all visible inputs on the display
  - FR: Ajuster le zoom et le panoramique pour afficher toutes les entrées visibles
  - [ ] OK    Fix: 

- **`fitStage`**
  - EN: Adjust the zoom and panning to fit the stage on the display
  - FR: Ajuster le zoom et le panoramique pour afficher la scène
  - [ ] OK    Fix: 

- **`levels`**
  - EN: Display the levels for inputs and outputs on the map
  - FR: Afficher les niveaux des entrées et sorties sur la carte
  - [ ] OK    Fix: 

- **`secondaryTouch`**
  - EN: Suspend or restore the second-finger edits: input rotation and height, stereo image, cluster rotation and scale. Pan and zoom still work. Not saved.
  - FR: Suspendre ou rétablir les modifications au deuxième doigt : rotation et hauteur des entrées, image stéréo, rotation et échelle des clusters. Le panoramique et le zoom restent actifs. Non enregistré.
  - [ ] OK    Fix: 

## `meta`

- **`author`**
  - EN: WFS-DIY Team
  - FR: WFS-DIY Team
  - [ ] OK    Fix: 

- **`language`**
  - EN: English
  - FR: Français
  - [ ] OK    Fix: 

- **`locale`**
  - EN: en
  - FR: fr
  - [ ] OK    Fix: 

- **`version`**
  - EN: 1.0.0
  - FR: 1.0.0
  - [ ] OK    Fix: 

## `network.dialogs`

- **`exportConfig`**
  - EN: Export Network Configuration
  - FR: Exporter configuration réseau
  - [ ] OK    Fix: 

- **`findMyRemoteMessage`**
  - EN: Enter the password for your remote device:
  - FR: Entrez le mot de passe de votre télécommande :
  - [ ] OK    Fix: 

- **`findMyRemotePassword`**
  - EN: Password:
  - FR: Mot de passe :
  - [ ] OK    Fix: 

- **`findMyRemoteTitle`**
  - EN: Find My Remote
  - FR: Trouver ma télécommande
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration
  - FR: Importer configuration réseau
  - [ ] OK    Fix: 

- **`removeTargetMessage`**
  - EN: Delete target '{name}'?
  - FR: Supprimer la cible « {name} » ?
  - [ ] OK    Fix: 

- **`removeTargetTitle`**
  - EN: Remove Target
  - FR: Supprimer la cible
  - [ ] OK    Fix: 

- **`trackingConflictsCluster`**
  - EN: Cluster {cluster}: Inputs
  - FR: Cluster {cluster} : Entrées
  - [ ] OK    Fix: 

- **`trackingConflictsContinue`**
  - EN: Continue
  - FR: Continuer
  - [ ] OK    Fix: 

- **`trackingConflictsHeader`**
  - EN: The following clusters have multiple inputs with tracking enabled:
  - FR: Les clusters suivants ont plusieurs entrées avec le suivi activé :
  - [ ] OK    Fix: 

- **`trackingConflictsMessage`**
  - EN: \nOnly one tracked input per cluster is allowed. If you continue, tracking will be kept only for the first input in each cluster.
  - FR: \nUn seul tracking actif par cluster est autorisé. Si vous continuez, le tracking ne sera conservé que pour la première entrée de chaque cluster.
  - [ ] OK    Fix: 

- **`trackingConflictsTitle`**
  - EN: Tracking Conflicts Detected
  - FR: Conflits de tracking détectés
  - [ ] OK    Fix: 

## `network.help`

- **`addTarget`**
  - EN: Add new network target.
  - FR: Ajouter une nouvelle cible réseau.
  - [ ] OK    Fix: 

- **`admAxisSwap`**
  - EN: Which incoming ADM-OSC axis maps to this internal axis.
  - FR: Quel axe ADM-OSC entrant correspond à cet axe interne.
  - [ ] OK    Fix: 

- **`admAzFlip`**
  - EN: Invert the direction of incoming azimuth.
  - FR: Inverser la direction de l'azimut entrant.
  - [ ] OK    Fix: 

- **`admAzOffset`**
  - EN: Azimuth offset (deg) applied to incoming ADM-OSC azimuth.
  - FR: Offset d'azimut (degrés) appliqué à l'azimut ADM-OSC entrant.
  - [ ] OK    Fix: 

- **`admBreakpoint`**
  - EN: Normalized breakpoint (0-1) for piecewise linear stretch.
  - FR: Point de rupture normalisé (0-1) pour l'étirement linéaire par morceaux.
  - [ ] OK    Fix: 

- **`admCenterOffset`**
  - EN: Physical position (m) where normalized 0.0 maps to.
  - FR: Position physique (m) où la valeur normalisée 0.0 est assignée.
  - [ ] OK    Fix: 

- **`admDistMax`**
  - EN: Maximum physical distance (m) at ADM-OSC distance=1.
  - FR: Distance physique maximale (m) à ADM-OSC distance=1.
  - [ ] OK    Fix: 

- **`admDistMin`**
  - EN: Minimum physical distance (m) at ADM-OSC distance=0.
  - FR: Distance physique minimale (m) à ADM-OSC distance=0.
  - [ ] OK    Fix: 

- **`admElFlip`**
  - EN: Invert the sign of incoming elevation.
  - FR: Inverser le signe de l'élévation entrante.
  - [ ] OK    Fix: 

- **`admInnerWidth`**
  - EN: Physical extent (m) from center to breakpoint.
  - FR: Étendue physique (m) du centre au point de rupture.
  - [ ] OK    Fix: 

- **`admInputAssign`**
  - EN: Assign this input to an ADM-OSC mapping for receive/transmit.
  - FR: Assigner cette entrée à une assignation ADM-OSC pour réception/transmission.
  - [ ] OK    Fix: 

- **`admLinkAll`**
  - EN: Select all 6 sides at once for uniform editing.
  - FR: Sélectionner les 6 côtés simultanément pour une édition uniforme.
  - [ ] OK    Fix: 

- **`admMapping`**
  - EN: Select an ADM-OSC mapping to configure. Cart = Cartesian (xyz), Polar = spherical (aed).
  - FR: Sélectionner une assignation ADM-OSC à configurer. Cart = Cartésien (xyz), Polar = sphérique (aed).
  - [ ] OK    Fix: 

- **`admMappingPanel`**
  - EN: Drag dots to edit mapping. Click axis title to swap, click Flip to invert. Hold Shift to edit both sides symmetrically.
  - FR: Glisser les points pour modifier le mapping. Cliquer sur le titre d'axe pour permuter, cliquer sur Flip pour inverser. Maintenir Maj pour éditer les deux côtés symétriquement.
  - [ ] OK    Fix: 

- **`admOuterWidth`**
  - EN: Physical extent (m) from breakpoint to ±1.
  - FR: Étendue physique (m) du point de rupture à ±1.
  - [ ] OK    Fix: 

- **`admSideSelect`**
  - EN: Select sides to edit. Changes apply to all selected sides at once.
  - FR: Sélectionner les côtés à éditer. Les modifications s'appliquent à tous les côtés sélectionnés simultanément.
  - [ ] OK    Fix: 

- **`admSignFlip`**
  - EN: Invert the sign of the incoming axis value.
  - FR: Inverser le signe de la valeur de l'axe entrant.
  - [ ] OK    Fix: 

- **`currentIP`**
  - EN: IP address of the Processor.
  - FR: Adresse IP du processeur.
  - [ ] OK    Fix: 

- **`dataMode`**
  - EN: Select UDP or TCP data transmission.
  - FR: Sélectionner la transmission de données UDP ou TCP.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Network Configuration to file.
  - FR: Exporter la configuration réseau dans un fichier.
  - [ ] OK    Fix: 

- **`findMyRemote`**
  - EN: Make your Remote Flash and Buzz to Find it.
  - FR: Faire clignoter et vibrer votre Remote pour le retrouver.
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Network Configuration from file.
  - FR: Importer la configuration réseau depuis un fichier.
  - [ ] OK    Fix: 

- **`networkInterface`**
  - EN: Select the Network Interface.
  - FR: Sélectionner l'Network Interface.
  - [ ] OK    Fix: 

- **`openLogWindow`**
  - EN: Open Network Logging window.
  - FR: Ouvrir la fenêtre de journalisation réseau.
  - [ ] OK    Fix: 

- **`oscQueryEnable`**
  - EN: Enable/disable OSC Query server for automatic parameter discovery via HTTP/WebSocket.
  - FR: Activer/désactiver le serveur OSC Query pour la découverte automatique des paramètres via HTTP/WebSocket.
  - [ ] OK    Fix: 

- **`oscQueryPort`**
  - EN: HTTP port for OSC Query discovery. Other apps can browse parameters at http://localhost:<port>/
  - FR: Port HTTP pour la découverte OSC Query. Les autres applications peuvent parcourir les paramètres à http://localhost:<port>/
  - [ ] OK    Fix: 

- **`oscSourceFilter`**
  - EN: Filter incoming OSC: Accept All sources or only Registered connections with Rx enabled.
  - FR: Filtrer l'OSC entrant : accepter toutes les sources ou uniquement les connexions enregistrées avec Rx activé.
  - [ ] OK    Fix: 

- **`protocol`**
  - EN: Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.
  - FR: Sélectionner le protocole : DISABLED, OSC, REMOTE ou ADM-OSC.
  - [ ] OK    Fix: 

- **`psnInterface`**
  - EN: Network interface for PSN multicast reception
  - FR: Interface réseau pour la réception multicast PSN
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Network Configuration from backup file.
  - FR: Recharger la configuration réseau depuis le fichier de sauvegarde.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Network Configuration from file.
  - FR: Recharger la configuration réseau depuis un fichier.
  - [ ] OK    Fix: 

- **`removeTarget`**
  - EN: Delete this Network Target.
  - FR: Supprimer cette cible réseau.
  - [ ] OK    Fix: 

- **`rxEnable`**
  - EN: Enable or Disable Data Reception.
  - FR: Activer ou désactiver la réception de données.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Network Configuration to file.
  - FR: Enregistrer la configuration réseau dans un fichier.
  - [ ] OK    Fix: 

- **`targetIP`**
  - EN: IP Address of the Target (use 127.0.0.1 for local host).
  - FR: Adresse IP de la cible (utilisez 127.0.0.1 pour l'hôte local).
  - [ ] OK    Fix: 

- **`targetName`**
  - EN: Network Target Name.
  - FR: Nom de la cible réseau.
  - [ ] OK    Fix: 

- **`tcpPort`**
  - EN: TCP Receive Port of the Processor.
  - FR: Port de réception TCP du processeur.
  - [ ] OK    Fix: 

- **`trackingEnabled`**
  - EN: Enable or Disable Incoming Tracking data processing.
  - FR: Activer ou désactiver le traitement des données de tracking entrantes.
  - [ ] OK    Fix: 

- **`trackingFlipX`**
  - EN: Invert Axis of Tracking X Coordinate.
  - FR: Inverser l'axe de la coordonnée X du tracking.
  - [ ] OK    Fix: 

- **`trackingFlipY`**
  - EN: Invert Axis of Tracking Y Coordinate.
  - FR: Inverser l'axe de la coordonnée Y du tracking.
  - [ ] OK    Fix: 

- **`trackingFlipZ`**
  - EN: Invert Axis of Tracking Z Coordinate.
  - FR: Inverser l'axe de la coordonnée Z du tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetX`**
  - EN: Offset Tracking X Coordinate.
  - FR: Décalage de la coordonnée X du tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetY`**
  - EN: Offset Tracking Y Coordinate.
  - FR: Décalage de la coordonnée Y du tracking.
  - [ ] OK    Fix: 

- **`trackingOffsetZ`**
  - EN: Offset Tracking Z Coordinate.
  - FR: Décalage de la coordonnée Z du tracking.
  - [ ] OK    Fix: 

- **`trackingOscPath`**
  - EN: OSC Path for the Tracking in OSC Mode (starts with a /)
  - FR: OSC Path pour le Tracking en mode OSC (commence par /)
  - [ ] OK    Fix: 

- **`trackingPort`**
  - EN: Specify the Port to receive Tracking data.
  - FR: Spécifier le port de réception des données de tracking.
  - [ ] OK    Fix: 

- **`trackingProtocol`**
  - EN: Select the type of Tracking Protocol.
  - FR: Sélectionner le type de protocole de tracking.
  - [ ] OK    Fix: 

- **`trackingScaleX`**
  - EN: Scale Tracking X Coordinate.
  - FR: Échelle de la coordonnée X du tracking.
  - [ ] OK    Fix: 

- **`trackingScaleY`**
  - EN: Scale Tracking Y Coordinate.
  - FR: Échelle de la coordonnée Y du tracking.
  - [ ] OK    Fix: 

- **`trackingScaleZ`**
  - EN: Scale Tracking Z Coordinate.
  - FR: Échelle de la coordonnée Z du tracking.
  - [ ] OK    Fix: 

- **`txEnable`**
  - EN: Enable or Disable Data Transmission.
  - FR: Activer ou désactiver la transmission de données.
  - [ ] OK    Fix: 

- **`txPort`**
  - EN: Transmit Port for this Target.
  - FR: Port de transmission pour cette cible.
  - [ ] OK    Fix: 

- **`udpPort`**
  - EN: UDP Receive Port of the Processor.
  - FR: Port de réception UDP du processeur.
  - [ ] OK    Fix: 

## `network.messages`

- **`configExported`**
  - EN: Network configuration exported.
  - FR: Configuration réseau exportée.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Network configuration imported.
  - FR: Configuration réseau importée.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Network configuration loaded from backup.
  - FR: Configuration réseau chargée depuis la sauvegarde.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Network config file not found.
  - FR: Fichier de configuration réseau introuvable.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Network configuration reloaded.
  - FR: Configuration réseau rechargée.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Network configuration saved.
  - FR: Configuration réseau enregistrée.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - FR: Erreur : {error}
  - [ ] OK    Fix: 

- **`findDeviceSent`**
  - EN: Find Device command sent.
  - FR: Commande Trouver l'appareil envoyée.
  - [ ] OK    Fix: 

- **`godotCueCreated`**
  - EN: Go.dot cue created: {name}
  - FR: Cue Go.dot créé : {name}
  - [ ] OK    Fix: 

- **`godotCueRefused`**
  - EN: Go.dot refused the cue: {reason}
  - FR: Go.dot a refusé le cue : {reason}
  - [ ] OK    Fix: 

- **`godotCueUpdated`**
  - EN: Go.dot cue updated: {name}
  - FR: Cue Go.dot mis à jour : {name}
  - [ ] OK    Fix: 

- **`godotDeclareRefused`**
  - EN: Go.dot refused WFS-DIY's declaration: {reason}
  - FR: Go.dot a refusé la déclaration de WFS-DIY : {reason}
  - [ ] OK    Fix: 

- **`godotDeclared`**
  - EN: WFS-DIY is declared in Go.dot
  - FR: WFS-DIY est déclaré dans Go.dot
  - [ ] OK    Fix: 

- **`godotDescribeFailed`**
  - EN: Go.dot could not read WFS-DIY's parameters: {problem}
  - FR: Go.dot n'a pas pu lire les paramètres de WFS-DIY : {problem}
  - [ ] OK    Fix: 

- **`godotDescribed`**
  - EN: Go.dot read {count} WFS-DIY parameters for its menus
  - FR: Go.dot a lu {count} paramètres de WFS-DIY pour ses menus
  - [ ] OK    Fix: 

- **`godotNoAnswer`**
  - EN: No answer from Go.dot: is it running, and does its Network tab let this machine in?
  - FR: Pas de réponse de Go.dot : est-il lancé, et son onglet Network accepte-t-il cette machine ?
  - [ ] OK    Fix: 

- **`maxTargetsReached`**
  - EN: Maximum Number of Targets/Servers Reached.
  - FR: Nombre maximum de cibles/serveurs atteint.
  - [ ] OK    Fix: 

- **`noBackupFound`**
  - EN: No backup files found.
  - FR: Aucun fichier de sauvegarde trouvé.
  - [ ] OK    Fix: 

- **`onlyOneRemote`**
  - EN: Only one REMOTE connection is allowed.
  - FR: Une seule connexion TÉLÉCOMMANDE est autorisée.
  - [ ] OK    Fix: 

- **`oscManagerError`**
  - EN: Error: OSC Manager not available
  - FR: Erreur : Gestionnaire OSC non disponible
  - [ ] OK    Fix: 

- **`passwordEmpty`**
  - EN: Password cannot be empty.
  - FR: Le mot de passe ne peut pas être vide.
  - [ ] OK    Fix: 

- **`portUnavailable`**
  - EN: {what}: port {port} could not be opened. Another program may be using it.
  - FR: {what} : le port {port} n'a pas pu être ouvert. Un autre programme l'utilise peut-être.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - FR: Veuillez d'abord sélectionner un dossier projet dans System Config.
  - [ ] OK    Fix: 

## `network.remote`

- **`notResponding`**
  - EN: Remote not responding — check the tablet's IP/port and that WFS Control is running and up to date
  - FR: La télécommande ne répond pas — vérifiez l'IP/le port de la tablette, et que WFS Control est lancé et à jour
  - [ ] OK    Fix: 

- **`protocolMismatch`**
  - EN: Remote app uses protocol v{remote}, expected v{local} — update the tablet app
  - FR: L'application distante utilise le protocole v{remote}, v{local} attendu — mettez à jour l'application tablette
  - [ ] OK    Fix: 

- **`sendFailing`**
  - EN: Sending to the tablet fails — on macOS, allow WFS-DIY under System Settings › Privacy & Security › Local Network, and check that this computer is on the tablet's network
  - FR: L'envoi vers la tablette échoue — sur macOS, autorisez WFS-DIY dans Réglages Système › Confidentialité et sécurité › Réseau local, et vérifiez que cet ordinateur est sur le réseau de la tablette
  - [ ] OK    Fix: 

## `networkLog.dialogs`

- **`exportCompleteMessage`**
  - EN: Log exported to: {path}
  - FR: Journal exporté vers : {path}
  - [ ] OK    Fix: 

- **`exportCompleteTitle`**
  - EN: Export Complete
  - FR: Exportation terminée
  - [ ] OK    Fix: 

- **`exportFailedMessage`**
  - EN: Could not write to file: {path}
  - FR: Impossible d'écrire dans le fichier : {path}
  - [ ] OK    Fix: 

- **`exportFailedTitle`**
  - EN: Export Failed
  - FR: Échec de l'exportation
  - [ ] OK    Fix: 

## `networkLog.status`

- **`rejected`**
  - EN: REJECTED
  - FR: REJETÉ
  - [ ] OK    Fix: 

## `outputs.dialogs`

- **`export`**
  - EN: Export Output Configuration
  - FR: Exporter configuration des sorties
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Output Configuration
  - FR: Importer configuration des sorties
  - [ ] OK    Fix: 

## `outputs.help`

- **`angleOff`**
  - EN: Output Channel Will Not Amplify Objects in this Angle in Front of it. (changes may affect the rest of the array)
  - FR: Le canal de sortie n'amplifiera pas les objets dans cet angle devant lui. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Output Channel Will Amplify Objects in this Angle in its Back. (changes may affect the rest of the array)
  - FR: Le canal de sortie amplifiera les objets dans cet angle derrière lui. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`applyToArray`**
  - EN: Apply Changes to the rest of the Array (Absolute value or Relative changes).
  - FR: Appliquer les modifications au reste du groupe (valeur absolue ou modifications relatives).
  - [ ] OK    Fix: 

- **`arrayMute`**
  - EN: Mute or unmute every speaker of this output's array. Session only: not saved with the project and cleared when one is loaded. Unavailable for Single outputs.
  - FR: Couper ou rétablir tous les haut-parleurs du groupe de cette sortie. Valable pour la session seulement : non enregistré avec le projet et annulé au chargement d'un projet. Indisponible pour les sorties Single.
  - [ ] OK    Fix: 

- **`arraySelector`**
  - EN: Selected Output Channel is part of Array.
  - FR: Le canal de sortie sélectionné fait partie d'un groupe.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Output Channel Attenuation. (changes may affect the rest of the array)
  - FR: Atténuation du canal de sortie. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Output Channel Number and Selection.
  - FR: Numéro et sélection du canal de sortie.
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - FR: Mode d'affichage des coordonnées : cartésien (X/Y/Z), cylindrique (rayon/azimut/hauteur) ou sphérique (rayon/azimut/élévation).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Output Channel Delay (positive values) or Latency Compensation (negative values). (changes may affect the rest of the array)
  - FR: Délai du canal de sortie (valeurs positives) ou compensation de latence (valeurs négatives). (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`directional`**
  - EN: Output Channel Directional Control. Drag to change orientation, Shift+drag for Angle Off, Alt+drag for Angle On. (changes may affect the rest of the array)
  - FR: Contrôle directionnel du canal de sortie. Glisser pour changer l'orientation, Maj+glisser pour l'angle Off, Alt+glisser pour l'angle On. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Ratio of Distance Attenuation for Selected Output. (changes may affect the rest of the array)
  - FR: Ratio d'atténuation par la distance pour la sortie sélectionnée. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle Band {band} on/off. When off the band is bypassed.
  - FR: Activer/désactiver la bande {band}. Désactivée, la bande est contournée.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this output.
  - FR: Activer ou désactiver l'égalisation pour cette sortie.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all EQ bands to their default values.
  - FR: Appui long pour réinitialiser toutes les bandes EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Output EQ Band {band} frequency (20 Hz - 20 kHz).
  - FR: Fréquence Output EQ bande {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Output EQ Band {band} gain (-24 to +24 dB).
  - FR: Gain Output EQ bande {band} (-24 à +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Output EQ Band {band} Q factor (0.1 - 10.0).
  - FR: Facteur Q Output EQ bande {band} (0.1 - 10.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset Band {band} to its default values.
  - FR: Appui long pour réinitialiser la bande {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Output EQ Band {band} filter shape.
  - FR: Forme du filtre Output EQ bande {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Output Configuration to file (with file explorer window).
  - FR: Exporter la configuration des sorties vers un fichier (avec fenêtre de l'explorateur).
  - [ ] OK    Fix: 

- **`floorReflections`**
  - EN: Allow or exclude this speaker from Floor Reflections.
  - FR: Autoriser ou exclure cette enceinte des Floor Reflections.
  - [ ] OK    Fix: 

- **`hParallax`**
  - EN: Horizontal Distance from Speaker to 'Targeted' Listener. (changes may affect the rest of the array)
  - FR: Distance horizontale de l'enceinte à l'auditeur « ciblé ». (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: Loss of High Frequency Depending on Distance from Object to Output. (changes may affect the rest of the array)
  - FR: Perte de hautes fréquences en fonction de la distance de l'objet à la sortie. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Output Configuration from file (with file explorer window).
  - FR: Importer la configuration des sorties depuis un fichier (avec fenêtre de l'explorateur).
  - [ ] OK    Fix: 

- **`liveSource`**
  - EN: Allow or exclude this speaker from Live Source Attenuation. (may affect the rest of the array)
  - FR: Autoriser ou exclure cette enceinte de l'atténuation Live Source. (peut affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide The Selected Output on the Map.
  - FR: Rendre visible ou masquer la sortie sélectionnée sur la carte.
  - [ ] OK    Fix: 

- **`minLatency`**
  - EN: Allow or exclude this speaker from Minimal Latency processing. (may affect the rest of the array)
  - FR: Autoriser ou exclure cette enceinte du traitement Minimal Latency. (peut affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Output Channel Name (editable).
  - FR: Nom affiché du canal de sortie (modifiable).
  - [ ] OK    Fix: 

- **`outputOn`**
  - EN: Switch this output off for the whole show, or back on. Off, nothing is sent to it and it is hidden on the Map, on the tablet and in the input visualisation. It keeps its number, its hardware output, its mutes and its array settings.
  - FR: Désactiver cette sortie pour tout le spectacle, ou la réactiver. Désactivée, elle ne reçoit plus rien et est masquée sur la carte, sur la tablette et dans la visualisation des entrées. Elle garde son numéro, sa sortie matérielle, ses mutes et les réglages de son groupe.
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Output Channel Vertical Orientation used to Determine which Objects get amplified. (changes may affect the rest of the array)
  - FR: Orientation verticale du canal de sortie utilisée pour déterminer quels objets sont amplifiés. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Output Channel {name} ({unit}).
  - FR: Canal de sortie {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Output Channel {name} ({unit}).
  - FR: Canal de sortie {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Output Channel {name} ({unit}).
  - FR: Canal de sortie {name} ({unit}).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Output Configuration from backup file.
  - FR: Recharger la configuration des sorties depuis le fichier de sauvegarde.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Output Configuration from file.
  - FR: Recharger la configuration des sorties depuis un fichier.
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Output Configuration to file (with backup).
  - FR: Enregistrer la configuration des sorties dans un fichier (avec sauvegarde).
  - [ ] OK    Fix: 

- **`systemImport`**
  - EN: Open the speaker system of a d&b ArrayCalc project, an L-Acoustics Soundvision report or a Holophonix preset, rearrange it and write it to the outputs.
  - FR: Ouvrir le système de diffusion d'un projet d&b ArrayCalc, d'un rapport L-Acoustics Soundvision ou d'un preset Holophonix, le réorganiser et l'écrire dans les sorties.
  - [ ] OK    Fix: 

- **`vParallax`**
  - EN: Vertical Distance from Speaker to 'Targeted' Listener. Positive when the Speaker is Below the head of the Listener. (changes may affect the rest of the array)
  - FR: Distance verticale de l'enceinte à l'auditeur « ciblé ». Positif lorsque l'enceinte est en dessous de la tête de l'auditeur. (les modifications peuvent affecter le reste du groupe)
  - [ ] OK    Fix: 

- **`wizardOfOutZ`**
  - EN: Open Wizard of OutZ to Position Speaker Arrays Conveniently.
  - FR: Ouvrir le Wizard of OutZ pour positionner les groupes d'enceintes facilement.
  - [ ] OK    Fix: 

## `outputs.messages`

- **`arrayEditSingle`**
  - EN: Ctrl edit: change applied to this output only (Array {array} not affected)
  - FR: Édition Ctrl : modification appliquée à cette sortie uniquement (Groupe {array} non affecté)
  - [ ] OK    Fix: 

- **`arrayMuted`**
  - EN: Array {array} muted
  - FR: Groupe {array} coupé
  - [ ] OK    Fix: 

- **`arrayUnmuted`**
  - EN: Array {array} unmuted
  - FR: Groupe {array} rétabli
  - [ ] OK    Fix: 

- **`assignedToArray`**
  - EN: Output {num} assigned to Array {array}
  - FR: Sortie {num} assignée au Groupe {array}
  - [ ] OK    Fix: 

- **`backupLoaded`**
  - EN: Output configuration loaded from backup.
  - FR: Configuration des sorties chargée depuis la sauvegarde.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Output configuration exported.
  - FR: Configuration des sorties exportée.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Output configuration imported.
  - FR: Configuration des sorties importée.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Output configuration loaded.
  - FR: Configuration des sorties chargée.
  - [ ] OK    Fix: 

- **`configNotFound`**
  - EN: Output config file not found.
  - FR: Fichier de configuration des sorties introuvable.
  - [ ] OK    Fix: 

- **`configReloaded`**
  - EN: Output configuration reloaded.
  - FR: Configuration des sorties rechargée.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Output configuration saved.
  - FR: Configuration des sorties enregistrée.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - FR: Erreur : {error}
  - [ ] OK    Fix: 

- **`noBackup`**
  - EN: No backup output configuration found.
  - FR: Aucune sauvegarde de configuration des sorties trouvée.
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - FR: Veuillez d'abord sélectionner un dossier projet dans System Config.
  - [ ] OK    Fix: 

- **`setToSingle`**
  - EN: Output {num} set to Single
  - FR: Sortie {num} définie en Individuel
  - [ ] OK    Fix: 

## `redundancy.alarm`

- **`cannotListen`**
  - EN: Another program holds the link's TCP port: the backup computer cannot reach this one. Choose another port on both.
  - FR: Un autre programme occupe le port TCP de la liaison : l'ordinateur de secours ne peut pas joindre celui-ci. Choisissez un autre port sur les deux.
  - [ ] OK    Fix: 

- **`differs`**
  - EN: The two computers do not hold the same show: {what}
  - FR: Les deux ordinateurs n'ont pas le même spectacle : {what}
  - [ ] OK    Fix: 

- **`noPeer`**
  - EN: The backup computer needs the address of the main computer.
  - FR: L'ordinateur Backup a besoin de l'adresse de l'ordinateur Main.
  - [ ] OK    Fix: 

- **`peerDeviceGone`**
  - EN: The other computer makes no sound: its audio interface ({device}) is gone.
  - FR: L'autre ordinateur ne produit aucun son : son interface audio ({device}) a disparu.
  - [ ] OK    Fix: 

- **`peerLost`**
  - EN: The other computer is lost. This one is sending.
  - FR: L'autre ordinateur est perdu. Celui-ci envoie.
  - [ ] OK    Fix: 

- **`peerNoSound`**
  - EN: The other computer makes no sound: its processing does not run.
  - FR: L'autre ordinateur ne produit aucun son : son traitement ne tourne pas.
  - [ ] OK    Fix: 

- **`peerStalled`**
  - EN: The other computer is there but acts on nothing.
  - FR: L'autre ordinateur est là mais ne réagit plus.
  - [ ] OK    Fix: 

- **`peerSwitchedOff`**
  - EN: Processing was switched off on the other computer: it would take over in silence.
  - FR: Le traitement a été coupé sur l'autre ordinateur : il prendrait le relais en silence.
  - [ ] OK    Fix: 

- **`sameRole`**
  - EN: The other computer has the same role as this one. One must be the main computer, the other the backup computer.
  - FR: L'autre ordinateur a le même rôle que celui-ci. L'un doit être l'ordinateur Main, l'autre l'ordinateur Backup.
  - [ ] OK    Fix: 

- **`twoMains`**
  - EN: Both computers are sending. Choose the one that keeps the show.
  - FR: Les deux ordinateurs envoient. Choisissez celui qui garde le spectacle.
  - [ ] OK    Fix: 

- **`version`**
  - EN: The other computer runs another version of the link. Install the same version of WFS-DIY on both.
  - FR: L'autre ordinateur utilise une autre version du lien. Installez la même version de WFS-DIY sur les deux.
  - [ ] OK    Fix: 

- **`waiting`**
  - EN: Waiting for the main computer. This one sends nothing.
  - FR: En attente de l'ordinateur Main. Celui-ci n'envoie rien.
  - [ ] OK    Fix: 

## `redundancy.help`

- **`handOver`**
  - EN: Long press: the other computer sends from now on, and this one follows it.
  - FR: Appui long : l'autre ordinateur envoie désormais, et celui-ci le suit.
  - [ ] OK    Fix: 

- **`keep`**
  - EN: Long press: this computer keeps the show, and the other one follows it.
  - FR: Appui long : cet ordinateur garde le spectacle, et l'autre le suit.
  - [ ] OK    Fix: 

- **`peers`**
  - EN: IP address of the main computer, as this one reaches it. Two addresses separated by a space for two network paths.
  - FR: Adresse IP de l'ordinateur Main, telle que celui-ci la joint. Deux adresses séparées par une espace pour deux chemins réseau.
  - [ ] OK    Fix: 

- **`peersOfBackup`**
  - EN: IP address of the backup computer. With an address here, only that computer may link to this one; with none, whichever computer asks.
  - FR: Adresse IP de l'ordinateur Backup. Avec une adresse ici, seul cet ordinateur peut se relier à celui-ci ; sans adresse, tout ordinateur qui le demande.
  - [ ] OK    Fix: 

- **`port`**
  - EN: TCP port of the link between the two computers. The same on both.
  - FR: Port TCP du lien entre les deux ordinateurs. Le même sur les deux.
  - [ ] OK    Fix: 

- **`realign`**
  - EN: The show of the computer that sends goes whole to the one that follows it, which then holds the same.
  - FR: Le spectacle de l'ordinateur qui envoie est transmis en entier à celui qui le suit, qui a alors le même.
  - [ ] OK    Fix: 

- **`role`**
  - EN: This computer's part in a pair of processors. The main computer sends; the backup computer follows it and takes over when it falls silent. Kept on this computer, never in the show.
  - FR: Le rôle de cet ordinateur dans une paire de processeurs. L'ordinateur Main envoie ; l'ordinateur Backup le suit et prend le relais quand il se tait. Conservé sur cet ordinateur, jamais dans le spectacle.
  - [ ] OK    Fix: 

- **`seat`**
  - EN: What this computer is in the pair, and what it is doing.
  - FR: Ce qu'est cet ordinateur dans la paire, et ce qu'il fait.
  - [ ] OK    Fix: 

- **`takeOver`**
  - EN: Long press: this computer sends from now on, and the other one follows it.
  - FR: Appui long : cet ordinateur envoie désormais, et l'autre le suit.
  - [ ] OK    Fix: 

- **`takePatch`**
  - EN: Whether the backup computer takes the audio patch of the main computer (two identical audio interfaces) or keeps its own (different interfaces).
  - FR: L'ordinateur Backup reprend le patch audio de l'ordinateur Main (deux interfaces audio identiques) ou garde le sien (interfaces différentes).
  - [ ] OK    Fix: 

- **`timeout`**
  - EN: Silence from the other computer, in seconds, after which the link counts as lost. The backup computer then takes over.
  - FR: Silence de l'autre ordinateur, en secondes, après lequel le lien est considéré comme perdu. L'ordinateur Backup prend alors le relais.
  - [ ] OK    Fix: 

## `redundancy.messages`

- **`exportAsked`**
  - EN: Asked of the computer that sends, which writes the cue.
  - FR: Demandé à l'ordinateur qui envoie : c'est lui qui écrit la cue.
  - [ ] OK    Fix: 

- **`exportHeld`**
  - EN: Not sent: this computer is not the one that sends. Do it on the other computer.
  - FR: Non envoyé : cet ordinateur n'est pas celui qui envoie. Faites-le sur l'autre ordinateur.
  - [ ] OK    Fix: 

- **`heldElsewhere`**
  - EN: Held at the other computer: let go there first.
  - FR: Tenu sur l'autre ordinateur : à relâcher là-bas d'abord.
  - [ ] OK    Fix: 

- **`importElsewhere`**
  - EN: This computer follows: bring the file in on the other one. Files are not sent between the two.
  - FR: Cet ordinateur suit : importez le fichier sur l'autre. Les fichiers ne sont pas envoyés de l'un à l'autre.
  - [ ] OK    Fix: 

- **`notAnAddress`**
  - EN: Not an IP address: {address}. Four numbers are needed, as in 192.168.1.20. Nothing was changed.
  - FR: Ce n'est pas une adresse IP : {address}. Il faut quatre nombres, comme dans 192.168.1.20. Rien n'a été changé.
  - [ ] OK    Fix: 

- **`recallAsked`**
  - EN: Snapshot {name}: asked of the computer that sends, which recalls it for both.
  - FR: Snapshot {name} : demandé à l'ordinateur qui envoie, qui le rappelle pour les deux.
  - [ ] OK    Fix: 

- **`shapeElsewhere`**
  - EN: This computer follows: channels, shapes, sampler sets and network targets are added, moved or removed on the other one. It is put back.
  - FR: Cet ordinateur suit : les canaux, les formes, les sets de sampler et les cibles réseau s'ajoutent, se déplacent ou se suppriment sur l'autre. Il est remis en accord.
  - [ ] OK    Fix: 

## `reverbs`

- **`noChannels`**
  - EN: No reverb channels configured.\n\nSet the number of Reverb Channels in System Config.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.algorithm`

- **`irGpuActive`**
  - EN: GPU: {device} (+{ms} ms wet)
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`irGpuFallback`**
  - EN: GPU unavailable - using CPU: {error}
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `reverbs.dialogs`

- **`export`**
  - EN: Export Reverb Configuration
  - FR: Exporter configuration réverb
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import Reverb Configuration
  - FR: Importer configuration réverb
  - [ ] OK    Fix: 

## `reverbs.help`

- **`algoCrossoverHigh`**
  - EN: High crossover frequency for 3-band decay (1 - 10 kHz).
  - FR: Fréquence de croisement haute pour la décroissance 3 bandes (1 - 10 kHz).
  - [ ] OK    Fix: 

- **`algoCrossoverLow`**
  - EN: Low crossover frequency for 3-band decay (50 - 500 Hz).
  - FR: Fréquence de croisement basse pour la décroissance 3 bandes (50 - 500 Hz).
  - [ ] OK    Fix: 

- **`algoDiffusion`**
  - EN: Diffusion amount controlling echo density (0 - 100%).
  - FR: Quantité de diffusion contrôlant la densité d'échos (0 - 100%).
  - [ ] OK    Fix: 

- **`algoFDN`**
  - EN: Select FDN (Feedback Delay Network) reverb algorithm.
  - FR: Sélectionner l'algorithme de réverbération FDN (Feedback Delay Network).
  - [ ] OK    Fix: 

- **`algoFDNGpu`**
  - EN: Run the FDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - FR: Exécute la réverb FDN sur le GPU (ajoute ~20 ms au signal wet uniquement) ou sur le CPU. Bascule automatiquement sur le CPU si le GPU est indisponible.
  - [ ] OK    Fix: 

- **`algoFDNSize`**
  - EN: FDN delay line size multiplier (0.5 - 2.0x).
  - FR: Multiplicateur de taille des lignes de délai FDN (0.5 - 2.0x).
  - [ ] OK    Fix: 

- **`algoIR`**
  - EN: Select IR (Impulse Response convolution) reverb algorithm.
  - FR: Sélectionner l'algorithme de réverbération IR (convolution par réponse impulsionnelle).
  - [ ] OK    Fix: 

- **`algoIRFile`**
  - EN: Select or import an impulse response file for convolution.
  - FR: Sélectionner ou importer un fichier de réponse impulsionnelle pour la convolution.
  - [ ] OK    Fix: 

- **`algoIRGpu`**
  - EN: Run the IR convolution on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - FR: Exécute la convolution IR sur le GPU (ajoute ~20 ms au signal wet uniquement) ou sur le CPU. Bascule automatiquement sur le CPU si le GPU est indisponible.
  - [ ] OK    Fix: 

- **`algoIRLength`**
  - EN: Maximum impulse response length (0.1 - 6.0 seconds).
  - FR: Longueur maximale de la réponse impulsionnelle (0.1 - 6.0 secondes).
  - [ ] OK    Fix: 

- **`algoIRTrim`**
  - EN: Trim the start of the impulse response (0 - 100 ms).
  - FR: Couper le début de la réponse impulsionnelle (0 - 100 ms).
  - [ ] OK    Fix: 

- **`algoPerNode`**
  - EN: Use a separate IR for each reverb node, or share one IR.
  - FR: Utiliser une IR séparée pour chaque nœud de réverbération, ou partager une seule IR.
  - [ ] OK    Fix: 

- **`algoRT60`**
  - EN: Reverb decay time RT60 (0.2 - 8.0 seconds).
  - FR: Temps de décroissance de la réverbération RT60 (0.2 - 8.0 secondes).
  - [ ] OK    Fix: 

- **`algoRT60HighMult`**
  - EN: High frequency RT60 multiplier (0.1 - 9.0x).
  - FR: Multiplicateur RT60 haute fréquence (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoRT60LowMult`**
  - EN: Low frequency RT60 multiplier (0.1 - 9.0x).
  - FR: Multiplicateur RT60 basse fréquence (0.1 - 9.0x).
  - [ ] OK    Fix: 

- **`algoSDN`**
  - EN: Select SDN (Scattering Delay Network) reverb algorithm.
  - FR: Sélectionner l'algorithme de réverbération SDN (Scattering Delay Network).
  - [ ] OK    Fix: 

- **`algoSDNGpu`**
  - EN: Run the SDN reverb on the GPU (adds ~20 ms to the wet path only) or on the CPU. Falls back to CPU automatically if the GPU is unavailable.
  - FR: Exécute la réverb SDN sur le GPU (ajoute ~20 ms au signal wet uniquement) ou sur le CPU. Bascule automatiquement sur le CPU si le GPU est indisponible.
  - [ ] OK    Fix: 

- **`algoSDNScale`**
  - EN: SDN inter-node delay scale factor (0.5 - 4.0x).
  - FR: Facteur d'échelle du délai inter-nœuds SDN (0.5 - 4.0x).
  - [ ] OK    Fix: 

- **`algoWetLevel`**
  - EN: Wet/dry mix level for reverb output (-60 to +12 dB).
  - FR: Niveau de mix wet/dry pour la sortie de réverbération (-60 à +12 dB).
  - [ ] OK    Fix: 

- **`angleOff`**
  - EN: Angle at which no amplification occurs (0-179 degrees).
  - FR: Angle auquel aucune amplification ne se produit (0-179 degrés).
  - [ ] OK    Fix: 

- **`angleOn`**
  - EN: Angle at which amplification starts (1-180 degrees).
  - FR: Angle auquel l'amplification commence (1-180 degrés).
  - [ ] OK    Fix: 

- **`applyToAllNodes`**
  - EN: When ON, parameter edits are applied to every reverb node at once; when OFF, only the selected node. Runtime only - only future edits propagate.
  - FR: Lorsque activé, les modifications de paramètres s'appliquent à tous les nœuds de réverbération à la fois ; lorsque désactivé, uniquement au nœud sélectionné. Effet à l'exécution uniquement - seules les modifications futures se propagent.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Reverb channel attenuation (-92 to 0 dB).
  - FR: Atténuation du canal de réverbération (-92 à 0 dB).
  - [ ] OK    Fix: 

- **`channelSelector`**
  - EN: Reverb Channel Number and Selection.
  - FR: Numéro et sélection du canal de réverbération.
  - [ ] OK    Fix: 

- **`commonAtten`**
  - EN: Common attenuation percentage (0-100%).
  - FR: Pourcentage d'atténuation commune (0-100%).
  - [ ] OK    Fix: 

- **`coordMode`**
  - EN: Coordinate display mode: Cartesian (X/Y/Z), Cylindrical (radius/azimuth/height), or Spherical (radius/azimuth/elevation).
  - FR: Mode d'affichage des coordonnées : Cartésien (X/Y/Z), Cylindrique (rayon/azimut/hauteur), ou Sphérique (rayon/azimut/élévation).
  - [ ] OK    Fix: 

- **`delayLatency`**
  - EN: Reverb delay/latency compensation (-100 to +100 ms).
  - FR: Compensation de délai/latence de la réverbération (-100 à +100 ms).
  - [ ] OK    Fix: 

- **`distanceAtten`**
  - EN: Distance attenuation for reverb return (-6.0 to 0.0 dB/m).
  - FR: Distance attenuation pour le retour de réverbération (-6.0 à 0.0 dB/m).
  - [ ] OK    Fix: 

- **`distanceAttenEnable`**
  - EN: Distance attenuation percentage (0-200%).
  - FR: Pourcentage de Distance attenuation (0-200%).
  - [ ] OK    Fix: 

- **`eqBandToggle`**
  - EN: Toggle pre-EQ Band {band} on/off. When off the band is bypassed.
  - FR: Activer/désactiver la bande pré-EQ {band}.
  - [ ] OK    Fix: 

- **`eqEnable`**
  - EN: Enable or disable EQ processing for this reverb.
  - FR: Activer ou désactiver le traitement EQ pour cette réverbération.
  - [ ] OK    Fix: 

- **`eqFlatten`**
  - EN: Long press to reset all pre-EQ bands to their default values.
  - FR: Appui long pour réinitialiser toutes les bandes pré-EQ.
  - [ ] OK    Fix: 

- **`eqFreq`**
  - EN: Pre-EQ Band {band} frequency (20 Hz - 20 kHz).
  - FR: Fréquence pré-EQ bande {band} (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`eqGain`**
  - EN: Pre-EQ Band {band} gain (-24 to +24 dB).
  - FR: Gain pré-EQ bande {band} (-24 à +24 dB).
  - [ ] OK    Fix: 

- **`eqQ`**
  - EN: Pre-EQ Band {band} Q factor (0.1 - 20.0).
  - FR: Facteur Q pré-EQ bande {band} (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`eqResetBand`**
  - EN: Long press to reset pre-EQ Band {band} to its default values.
  - FR: Appui long pour réinitialiser la bande pré-EQ {band}.
  - [ ] OK    Fix: 

- **`eqShape`**
  - EN: Pre-EQ Band {band} filter shape.
  - FR: Forme du filtre pré-EQ bande {band}.
  - [ ] OK    Fix: 

- **`exportConfig`**
  - EN: Export Reverb Configuration to file (with file explorer window).
  - FR: Exporter la configuration de réverbération vers un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`hfDamping`**
  - EN: High frequency loss per meter (-6.0 to 0.0 dB/m).
  - FR: Perte haute fréquence par mètre (-6.0 à 0.0 dB/m).
  - [ ] OK    Fix: 

- **`importConfig`**
  - EN: Import Reverb Configuration from file (with file explorer window).
  - FR: Importer la configuration de réverbération depuis un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`mapVisibility`**
  - EN: Make Visible or Hide All Reverb Channels on the Map.
  - FR: Rendre visibles ou masquer tous les Reverb Channels sur la carte.
  - [ ] OK    Fix: 

- **`miniLatencyTooltip`**
  - EN: Allow or exclude this reverb feed from Minimal Latency processing.
  - FR: Autoriser ou exclure ce départ de réverbération du traitement Minimal Latency.
  - [ ] OK    Fix: 

- **`muteButton`**
  - EN: Toggle mute for this output channel's reverb return.
  - FR: Activer/désactiver le mute du retour de réverbération pour cette sortie.
  - [ ] OK    Fix: 

- **`muteMacros`**
  - EN: Quick mute operations for output channels.
  - FR: Opérations rapides de mute pour les canaux de sortie.
  - [ ] OK    Fix: 

- **`nameEditor`**
  - EN: Displayed Reverb Channel Name (editable).
  - FR: Nom affiché du canal de réverbération (modifiable).
  - [ ] OK    Fix: 

- **`orientation`**
  - EN: Reverb orientation angle (-179 to +180 degrees).
  - FR: Angle d'orientation de la réverbération (-179 à +180 degrés).
  - [ ] OK    Fix: 

- **`pitch`**
  - EN: Vertical orientation of reverb (-90 to +90 degrees).
  - FR: Orientation verticale de la réverbération (-90 à +90 degrés).
  - [ ] OK    Fix: 

- **`position1`**
  - EN: Reverb virtual source {name} ({unit}).
  - FR: Source virtuelle de réverbération {name} ({unit}).
  - [ ] OK    Fix: 

- **`position2`**
  - EN: Reverb virtual source {name} ({unit}).
  - FR: Source virtuelle de réverbération {name} ({unit}).
  - [ ] OK    Fix: 

- **`position3`**
  - EN: Reverb virtual source {name} ({unit}).
  - FR: Source virtuelle de réverbération {name} ({unit}).
  - [ ] OK    Fix: 

- **`postEqBandToggle`**
  - EN: Toggle post-EQ Band {band} on/off. When off the band is bypassed.
  - FR: Activer/désactiver la bande post-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqEnable`**
  - EN: Enable or disable post-processing EQ.
  - FR: Activer ou désactiver l'EQ de post-traitement.
  - [ ] OK    Fix: 

- **`postEqFlatten`**
  - EN: Long press to reset all post-EQ bands to their default values.
  - FR: Appui long pour réinitialiser toutes les bandes post-EQ.
  - [ ] OK    Fix: 

- **`postEqFreq`**
  - EN: Post-EQ Band {band} frequency (20 Hz - 20 kHz).
  - FR: Fréquence de la bande {band} du post-EQ (20 Hz - 20 kHz).
  - [ ] OK    Fix: 

- **`postEqGain`**
  - EN: Post-EQ Band {band} gain (-24 to +24 dB).
  - FR: Gain de la bande {band} du post-EQ (-24 à +24 dB).
  - [ ] OK    Fix: 

- **`postEqQ`**
  - EN: Post-EQ Band {band} Q factor (0.1 - 20.0).
  - FR: Facteur Q de la bande {band} du post-EQ (0.1 - 20.0).
  - [ ] OK    Fix: 

- **`postEqResetBand`**
  - EN: Long press to reset post-EQ Band {band} to its default values.
  - FR: Appui long pour réinitialiser la bande post-EQ {band}.
  - [ ] OK    Fix: 

- **`postEqShape`**
  - EN: Post-EQ Band {band} filter shape.
  - FR: Forme du filtre de la bande {band} du post-EQ.
  - [ ] OK    Fix: 

- **`postExpAttack`**
  - EN: Post-expander attack time (0.1 - 50 ms).
  - FR: Temps d'attaque du post-expanseur (0.1 - 50 ms).
  - [ ] OK    Fix: 

- **`postExpBypass`**
  - EN: Bypass or enable the post-expander on reverb returns.
  - FR: Contourner ou activer le post-expanseur sur les retours de réverbération.
  - [ ] OK    Fix: 

- **`postExpRatio`**
  - EN: Post-expander ratio (1:1 to 1:8).
  - FR: Ratio du post-expanseur (1:1 à 1:8).
  - [ ] OK    Fix: 

- **`postExpRelease`**
  - EN: Post-expander release time (50 - 2000 ms).
  - FR: Temps de relâchement du post-expanseur (50 - 2000 ms).
  - [ ] OK    Fix: 

- **`postExpThreshold`**
  - EN: Post-expander threshold (-80 to -10 dB).
  - FR: Seuil du post-expanseur (-80 à -10 dB).
  - [ ] OK    Fix: 

- **`preCompAttack`**
  - EN: Pre-compressor attack time (0.1 - 100 ms).
  - FR: Temps d'attaque du pré-compresseur (0.1 - 100 ms).
  - [ ] OK    Fix: 

- **`preCompBypass`**
  - EN: Bypass or enable the pre-compressor on reverb feeds.
  - FR: Contourner ou activer le pré-compresseur sur les envois de réverbération.
  - [ ] OK    Fix: 

- **`preCompRatio`**
  - EN: Pre-compressor ratio (1:1 to 20:1).
  - FR: Ratio du pré-compresseur (1:1 à 20:1).
  - [ ] OK    Fix: 

- **`preCompRelease`**
  - EN: Pre-compressor release time (10 - 1000 ms).
  - FR: Temps de relâchement du pré-compresseur (10 - 1000 ms).
  - [ ] OK    Fix: 

- **`preCompThreshold`**
  - EN: Pre-compressor threshold (-60 to 0 dB).
  - FR: Seuil du pré-compresseur (-60 à 0 dB).
  - [ ] OK    Fix: 

- **`reloadBackup`**
  - EN: Reload Reverb Configuration from backup file.
  - FR: Recharger la configuration de réverbération depuis le fichier de sauvegarde.
  - [ ] OK    Fix: 

- **`reloadConfig`**
  - EN: Reload Reverb Configuration from file.
  - FR: Recharger la configuration de réverbération depuis un fichier.
  - [ ] OK    Fix: 

- **`returnOffset1`**
  - EN: Reverb return offset {name} ({unit}).
  - FR: Décalage de retour de réverbération {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset2`**
  - EN: Reverb return offset {name} ({unit}).
  - FR: Décalage de retour de réverbération {name} ({unit}).
  - [ ] OK    Fix: 

- **`returnOffset3`**
  - EN: Reverb return offset {name} ({unit}).
  - FR: Décalage de retour de réverbération {name} ({unit}).
  - [ ] OK    Fix: 

- **`storeConfig`**
  - EN: Store Reverb Configuration to file (with backup).
  - FR: Enregistrer la configuration de réverbération dans un fichier (avec sauvegarde).
  - [ ] OK    Fix: 

## `reverbs.messages`

- **`backupLoaded`**
  - EN: Reverb configuration loaded from backup.
  - FR: Configuration réverb chargée depuis la sauvegarde.
  - [ ] OK    Fix: 

- **`configExported`**
  - EN: Reverb configuration exported.
  - FR: Configuration réverb exportée.
  - [ ] OK    Fix: 

- **`configImported`**
  - EN: Reverb configuration imported.
  - FR: Configuration réverb importée.
  - [ ] OK    Fix: 

- **`configLoaded`**
  - EN: Reverb configuration loaded.
  - FR: Configuration réverb chargée.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Reverb configuration saved.
  - FR: Configuration réverb enregistrée.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - FR: Erreur : {error}
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder in System Config first.
  - FR: Veuillez d'abord sélectionner un dossier projet dans System Config.
  - [ ] OK    Fix: 

## `sampler`

- **`exportFailed`**
  - EN: The sampler config could not be written to {path}.
  - FR: La configuration du sampler n'a pas pu être écrite dans {path}.
  - [ ] OK    Fix: 

- **`guide`**
  - EN: Select a cell on the grid to edit its properties.\nDouble-click to load a sample.\nUse Ctrl+Click to assign cells to the active set.
  - FR: Sélectionnez une cellule sur la grille pour modifier ses propriétés.\nDouble-cliquez pour charger un échantillon.\nMaintenez Ctrl et cliquez pour assigner les cellules au set actif.
  - [ ] OK    Fix: 

- **`importFailed`**
  - EN: {file} could not be copied into the project's samples folder.
  - FR: {file} n'a pas pu être copié dans le dossier samples du projet.
  - [ ] OK    Fix: 

- **`placeholder`**
  - EN: Sampler — coming soon
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabSetCueCreated`**
  - EN: QLab cue created: Input {channel} set "{name}"
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `sampler.grid`

- **`help`**
  - EN: Click = select\nShift = multi\nCtrl = set toggle\nDblClick = load
  - FR: Clic = sélection\nMaj = multi\nCtrl = basculer le set\nDblClic = charger
  - [ ] OK    Fix: 

## `sampler.messages`

- **`previewNotHeard`**
  - EN: Nothing would be heard: start processing or the binaural renderer first.
  - FR: Rien ne s'entendrait : démarrez d'abord le traitement ou le rendu binaural.
  - [ ] OK    Fix: 

## `sampler.tooltips`

- **`addSet`**
  - EN: Create a new set. If cells are selected they will be assigned to it.
  - FR: Créer un nouveau set. Si des cellules sont sélectionnées, elles lui seront assignées.
  - [ ] OK    Fix: 

- **`attenuation`**
  - EN: Cell attenuation in dB (0 = no attenuation, -60 = silent)
  - FR: Atténuation de la cellule en dB (0 = pas d'atténuation, -60 = silence)
  - [ ] OK    Fix: 

- **`clear`**
  - EN: Remove the sample from the selected cell (long press)
  - FR: Retirer l'échantillon de la cellule sélectionnée (appui long)
  - [ ] OK    Fix: 

- **`copy`**
  - EN: Copy selected cell or active set to clipboard
  - FR: Copier la cellule sélectionnée ou le set actif dans le presse-papiers
  - [ ] OK    Fix: 

- **`deleteSet`**
  - EN: Delete the active set (long press)
  - FR: Supprimer le set actif (appui long)
  - [ ] OK    Fix: 

- **`export`**
  - EN: Export sampler configuration to file
  - FR: Exporter la configuration du sampler vers un fichier
  - [ ] OK    Fix: 

- **`import`**
  - EN: Import sampler configuration from file
  - FR: Importer la configuration du sampler depuis un fichier
  - [ ] OK    Fix: 

- **`inOut`**
  - EN: Set the In/Out time range in milliseconds. Drag between thumbs to shift both.
  - FR: Définir les points d'entrée et de sortie en millisecondes. Glisser entre les poignées pour déplacer les deux.
  - [ ] OK    Fix: 

- **`load`**
  - EN: Load a sample file into the selected cell
  - FR: Charger un fichier d'échantillon dans la cellule sélectionnée
  - [ ] OK    Fix: 

- **`offset`**
  - EN: Offset position in meters (X, Y, Z) relative to the set position
  - FR: Décalage de position en mètres (X, Y, Z) par rapport à la position du set
  - [ ] OK    Fix: 

- **`paste`**
  - EN: Paste clipboard data to selected cell or active set
  - FR: Coller les données du presse-papiers dans la cellule sélectionnée ou le set actif
  - [ ] OK    Fix: 

- **`playMode`**
  - EN: Toggle between Sequential and Round-Robin playback
  - FR: Basculer entre lecture séquentielle et Round-Robin
  - [ ] OK    Fix: 

- **`pressCurve`**
  - EN: Pressure response curve (0 = concave, 0.5 = linear, 1 = convex)
  - FR: Courbe de réponse à la pression (0 = concave, 0,5 = linéaire, 1 = convexe)
  - [ ] OK    Fix: 

- **`pressDir`**
  - EN: Toggle pressure direction: + = more pressure increases, - = decreases
  - FR: Basculer la direction de pression : + = plus de pression augmente, - = diminue
  - [ ] OK    Fix: 

- **`pressHF`**
  - EN: Map finger pressure to high-frequency shelf attenuation
  - FR: Mapper la pression du doigt sur l'atténuation du shelving aigu
  - [ ] OK    Fix: 

- **`pressHeight`**
  - EN: Map finger pressure to vertical position (Z)
  - FR: Mapper la pression du doigt sur la position verticale (Z)
  - [ ] OK    Fix: 

- **`pressLevel`**
  - EN: Map finger pressure to output level
  - FR: Mapper la pression du doigt sur le niveau de sortie
  - [ ] OK    Fix: 

- **`pressXY`**
  - EN: Map finger pressure to XY position movement
  - FR: Mapper la pression du doigt sur le déplacement de position XY
  - [ ] OK    Fix: 

- **`pressXYScale`**
  - EN: Sensitivity: how far the source moves per pressure step
  - FR: Sensibilité : à quelle distance la source se déplace par pas de pression
  - [ ] OK    Fix: 

- **`preview`**
  - EN: Preview the loaded sample
  - FR: Pré-écouter l'échantillon chargé
  - [ ] OK    Fix: 

- **`renameSet`**
  - EN: Rename the active set
  - FR: Renommer le set actif
  - [ ] OK    Fix: 

- **`setLevel`**
  - EN: Set output level in dB (0 = unity, -60 = silent)
  - FR: Définir le niveau de sortie en dB (0 = unité, -60 = silence)
  - [ ] OK    Fix: 

- **`setPos`**
  - EN: Set base position in meters (X, Y, Z)
  - FR: Définir la position de base en mètres (X, Y, Z)
  - [ ] OK    Fix: 

## `setAllInputs`

- **`warning`**
  - EN: Changes will apply to ALL inputs
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshot`

- **`godotNothingInScope`**
  - EN: Go.dot export: no parameters in scope
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`godotWriting`**
  - EN: Writing {count} parameters to Go.dot as one cue...
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportDone`**
  - EN: QLab export complete: {count} cues created
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportFailed`**
  - EN: QLab export failed for {targets}: no reply. The cues may be there without their group.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabExportStarted`**
  - EN: Writing {count} cues to QLab...
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabMemoText`**
  - EN: Run either of the following cues to recall or update this snapshot
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`qlabNoTarget`**
  - EN: No QLab target configured
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope`

- **`clearSelectionTooltip`**
  - EN: Clear the snapshot selection: this grid, as it is now, becomes the scope of the next snapshot you store.
  - FR: Désélectionner le snapshot : cette grille, telle quelle, devient le filtre du prochain snapshot enregistré.
  - [ ] OK    Fix: 

- **`noEffectChannels`**
  - EN: This session has no effect channels.
  - FR: Cette session n'a aucun canal d'effet.
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueBothTooltip`**
  - EN: Also create a QLab cue and a Go.dot cue to load this snapshot via OSC
  - FR: Créer aussi un cue QLab et un cue Go.dot pour charger ce snapshot via OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueGoDotTooltip`**
  - EN: Also create a Go.dot cue to load this snapshot via OSC
  - FR: Créer aussi un cue Go.dot pour charger ce snapshot via OSC
  - [ ] OK    Fix: 

- **`writeSnapshotLoadCueTooltip`**
  - EN: Also create a QLab cue to load this snapshot via OSC
  - FR: Créer aussi un cue QLab pour charger ce snapshot via OSC
  - [ ] OK    Fix: 

- **`writeToBothTooltip`**
  - EN: Save the snapshot, then write its scope to QLab and, as one cue, to Go.dot
  - FR: Sauvegarder le snapshot, puis écrire son scope dans QLab et, en un seul cue, dans Go.dot
  - [ ] OK    Fix: 

- **`writeToGoDotTooltip`**
  - EN: Save the snapshot, then write its scope to Go.dot as one cue
  - FR: Sauvegarder le snapshot, puis écrire son scope dans Go.dot en un seul cue
  - [ ] OK    Fix: 

- **`writeToQLabTooltip`**
  - EN: Export scope to QLab instead of saving to file
  - FR: Exporter le scope vers QLab au lieu de sauvegarder dans un fichier
  - [ ] OK    Fix: 

## `snapshotScope.buttons`

- **`updateSnapshotScopeTooltip`**
  - EN: Write the edited scope into the selected snapshot without re-saving its values. For 'When Saving' snapshots, stored values outside the new scope are removed (backup created first).
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `snapshotScope.midi`

- **`conflict`**
  - EN: Used by '{name}' (ch {ch}, note {note}) — pick another note to save.
  - FR: Utilisée par « {name} » (canal {ch}, note {note}) — choisissez une autre note pour enregistrer.
  - [ ] OK    Fix: 

- **`tooltip`**
  - EN: A note-on above velocity 64 on this channel and note recalls this snapshot. Note-offs and softer notes are ignored. Choose the MIDI input in Audio Interface ▸ Device Settings.
  - FR: Un note-on sur ce canal et cette note, de vélocité supérieure à 64, rappelle ce snapshot. Les note-off et les notes plus faibles sont ignorés. Choisissez l'entrée MIDI dans Audio Interface ▸ Device Settings.
  - [ ] OK    Fix: 

## `snapshotScope.templates`

- **`deleteTooltip`**
  - EN: Delete the selected template
  - FR: Supprimer le modèle sélectionné
  - [ ] OK    Fix: 

- **`errorTitle`**
  - EN: Scope Template Error
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`overwriteWarning`**
  - EN: A template with this name already exists — it will be overwritten.
  - FR: Un modèle portant ce nom existe déjà — il sera écrasé.
  - [ ] OK    Fix: 

- **`reloadTooltip`**
  - EN: Replace the grid with the selected template (apply mode is not changed)
  - FR: Remplacer la grille par le modèle sélectionné (le mode d'application n'est pas modifié)
  - [ ] OK    Fix: 

- **`storeMessage`**
  - EN: Enter a name for this scope template:
  - FR: Saisissez un nom pour ce modèle de portée :
  - [ ] OK    Fix: 

- **`storeTitle`**
  - EN: Store Scope Template
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`storeTooltip`**
  - EN: Save the current grid as a new template
  - FR: Enregistrer la grille actuelle comme nouveau modèle
  - [ ] OK    Fix: 

- **`updateTooltip`**
  - EN: Overwrite the selected template with the current grid
  - FR: Écraser le modèle sélectionné avec la grille actuelle
  - [ ] OK    Fix: 

## `systemConfig.binauralSofa`

- **`noProject`**
  - EN: Open a project first to import SOFA files
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `systemConfig.channelList`

- **`deleteConfirm`**
  - EN: Remove
  - FR: Supprimer
  - [ ] OK    Fix: 

- **`deleteMessage`**
  - EN: Remove input channel {number}? Its settings are discarded. On a fresh session the remaining channels renumber to follow the display order; once the session is in use its number is retired as a gap and the others keep theirs, so the patch, snapshots, QLab cues and DAW plug-in mappings stay valid.
  - FR: Supprimer le canal d’entrée {number} ? Ses réglages sont perdus. Sur une session neuve, les canaux restants sont renumérotés selon l’ordre d’affichage ; dès que la session est utilisée, son numéro reste retiré en laissant un trou et les autres gardent les leurs, donc le patch, les snapshots, les cues QLab et les affectations DAW restent valides.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Input Channel
  - FR: Supprimer le canal d’entrée
  - [ ] OK    Fix: 

- **`dragHint`**
  - EN: Drag a channel to change the order.
  - FR: Glissez un canal pour changer l’ordre.
  - [ ] OK    Fix: 

- **`dragHintFresh`**
  - EN: Fresh session: this order becomes the channel numbering, and the patch is laid out to match it. Arrange stereo and mono channels now, before anything is saved or patched.
  - FR: Session neuve : cet ordre devient la numérotation des canaux, et le patch est disposé pour y correspondre. Placez les canaux stéréo et mono maintenant, avant toute sauvegarde ou tout patch.
  - [ ] OK    Fix: 

- **`dragHintInUse`**
  - EN: Session in use: numbers are permanent. Reordering changes only what you see — each channel keeps its hardware inputs, and snapshots, cues and remotes keep pointing at the same channel. The patch matrix will no longer read as a straight diagonal.
  - FR: Session en cours : les numéros sont permanents. Réordonner ne change que l'affichage — chaque canal garde ses entrées matérielles, et les snapshots, cues et télécommandes continuent de viser le même canal. La matrice de patch ne se lira plus comme une diagonale.
  - [ ] OK    Fix: 

- **`fromFile`**
  - EN: From file...
  - FR: Depuis un fichier...
  - [ ] OK    Fix: 

- **`fromFileHelp`**
  - EN: Adopt the channel numbers or order from a saved system or input config, without loading anything else.
  - FR: Adopter les numéros ou l'ordre des canaux d'une config système ou d'entrées sauvegardée, sans rien charger d'autre.
  - [ ] OK    Fix: 

- **`fromFileTitle`**
  - EN: Take the channel list from a saved config
  - FR: Reprendre la liste des canaux d'une config sauvegardée
  - [ ] OK    Fix: 

- **`mono`**
  - EN: Mono
  - FR: Mono
  - [ ] OK    Fix: 

- **`status`**
  - EN: {mono} mono + {stereo} stereo
  - FR: {mono} mono + {stereo} stéréo
  - [ ] OK    Fix: 

- **`stereo`**
  - EN: Stereo
  - FR: Stéréo
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Input Channels
  - FR: Organiser les canaux d’entrée
  - [ ] OK    Fix: 

## `systemConfig.dialogs`

- **`channelIdentity.alreadyMatches`**
  - EN: The channel list already matches {file}.
  - FR: La liste des canaux correspond déjà à {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.cancelled`**
  - EN: Load cancelled: channel list not reconciled.
  - FR: Chargement annulé : liste des canaux non réconciliée.
  - [ ] OK    Fix: 

- **`channelIdentity.conflictOnly`**
  - EN: The lists conflict, so nothing can be adopted safely. Loading this file would do the following:
  - FR: Les listes sont en conflit, rien ne peut être repris sans risque. Charger ce fichier ferait ceci :
  - [ ] OK    Fix: 

- **`channelIdentity.fixFailed`**
  - EN: Could not reconcile the channel list: {error}
  - FR: Impossible de réconcilier la liste des canaux : {error}
  - [ ] OK    Fix: 

- **`channelIdentity.fixed`**
  - EN: Channel list now matches {file}.
  - FR: La liste des canaux correspond maintenant à {file}.
  - [ ] OK    Fix: 

- **`channelIdentity.intro`**
  - EN: {file} describes a different channel list than this session.
  - FR: {file} décrit une liste de canaux différente de cette session.
  - [ ] OK    Fix: 

- **`channelIdentity.lineAdded`**
  - EN:   #{number} ({type}) is created with default settings
  - FR:   #{number} ({type}) est créé avec les réglages par défaut
  - [ ] OK    Fix: 

- **`channelIdentity.lineAddedFromFile`**
  - EN:   #{number} ({type}) comes back with the settings of the file
  - FR:   #{number} ({type}) revient avec les réglages du fichier
  - [ ] OK    Fix: 

- **`channelIdentity.lineMore`**
  - EN:   ... and {n} more
  - FR:   ... et {n} de plus
  - [ ] OK    Fix: 

- **`channelIdentity.linePatch`**
  - EN:   {channel}: saved on hardware input(s) {file}, now on {live}
  - FR:   {channel} : sauvegardé sur l'entrée {file}, maintenant sur {live}
  - [ ] OK    Fix: 

- **`channelIdentity.lineRemoved`**
  - EN:   {channel} is removed with its settings
  - FR:   {channel} est supprimé avec ses réglages
  - [ ] OK    Fix: 

- **`channelIdentity.lineRetyped`**
  - EN:   {channel} becomes {newType} and keeps its current settings
  - FR:   {channel} devient {newType} et garde ses réglages actuels
  - [ ] OK    Fix: 

- **`channelIdentity.lineRowsCross`**
  - EN:   hardware inputs stay with their row position, so every moved channel gets another channel's inputs
  - FR:   les entrées matérielles restent à leur position de ligne, donc chaque canal déplacé reçoit les entrées d'un autre
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnyway`**
  - EN: Load anyway applies the file's list by channel NUMBER:
  - FR: Charger quand même applique la liste du fichier par NUMÉRO de canal :
  - [ ] OK    Fix: 

- **`channelIdentity.loadAnywayButton`**
  - EN: Load anyway
  - FR: Charger quand même
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentity`**
  - EN: {file} was saved by an older version and carries only a channel count ({count}); this session has {liveCount}. The current channel list is kept and the file's hardware patch is applied by row position; {delta}.
  - FR: {file} a été sauvegardé par une version antérieure et ne contient qu'un nombre de canaux ({count}) ; cette session en a {liveCount}. La liste actuelle est conservée et le patch du fichier est appliqué par position de ligne ; {delta}.
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityAppend`**
  - EN: {n} mono channel(s) are appended
  - FR: {n} canal(aux) mono sont ajoutés
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityKeep`**
  - EN: no channel is added or removed
  - FR: aucun canal n'est ajouté ni supprimé
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityRemove`**
  - EN: the {n} highest-numbered channel(s) are removed: {channels}
  - FR: le(s) {n} canal(aux) au numéro le plus élevé sont supprimés : {channels}
  - [ ] OK    Fix: 

- **`channelIdentity.noIdentityShort`**
  - EN: {file} carries no channel list to adopt (saved by an older version).
  - FR: {file} ne contient pas de liste de canaux à reprendre (version antérieure).
  - [ ] OK    Fix: 

- **`channelIdentity.notAConfig`**
  - EN: {file} is not a system or input config file.
  - FR: {file} n'est pas un fichier de config système ou d'entrées.
  - [ ] OK    Fix: 

- **`channelIdentity.notUndoable`**
  - EN: None of this can be undone, and it clears the undo history of every tab.
  - FR: Rien de tout cela n'est annulable, et l'historique d'annulation de tous les onglets sera effacé.
  - [ ] OK    Fix: 

- **`channelIdentity.pairAdvice`**
  - EN: This happens when one of the two was stored on its own. Load anyway, check the channels, then store the complete config to bring the two back in step. Do not store before the show is loaded: that would replace it.
  - FR: Cela arrive quand l'un des deux a été enregistré seul. Choisissez « Charger quand même », vérifiez les canaux, puis enregistrez la configuration complète pour les remettre en accord. N'enregistrez pas avant d'avoir chargé le spectacle : cela le remplacerait.
  - [ ] OK    Fix: 

- **`channelIdentity.pairLine`**
  - EN:   {channel} becomes #{newNumber}
  - FR:   {channel} devient #{newNumber}
  - [ ] OK    Fix: 

- **`channelIdentity.pairMismatch`**
  - EN: system.xml and inputs.xml in this project disagree about the channel list. system.xml decides the numbers, types and hardware patch; inputs.xml then decides settings, types and order:
  - FR: system.xml et inputs.xml de ce projet ne sont pas d'accord sur la liste des canaux. system.xml décide des numéros, des types et du patch ; inputs.xml décide ensuite des réglages, des types et de l'ordre :
  - [ ] OK    Fix: 

- **`channelIdentity.patchOnly`**
  - EN: Same channel list, but it was saved under a different patching:
  - FR: Même liste de canaux, mais sauvegardée avec un autre patch :
  - [ ] OK    Fix: 

- **`channelIdentity.proceed`**
  - EN: Proceed
  - FR: Continuer
  - [ ] OK    Fix: 

- **`channelIdentity.rearrangeFirst`**
  - EN: Rearrange first
  - FR: Réordonner d'abord
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOffer`**
  - EN: The arrangement matches position by position — the same mono and stereo channels in the same places — but the channel numbers differ.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs, and is renumbered to the file's number for that position:
  - FR: L'arrangement correspond position par position — les mêmes canaux mono et stéréo aux mêmes places — mais les numéros diffèrent.\n\nReprendre les numéros du fichier : chaque canal garde sa place, ses réglages et ses entrées matérielles, et reçoit le numéro du fichier pour cette position :
  - [ ] OK    Fix: 

- **`channelIdentity.relabelOfferHw`**
  - EN: Matched by hardware input, these channels appear to be the same ones under different numbers.\n\nTake the file's numbers: every channel keeps its place, its settings and its hardware inputs; only its number changes, so snapshots, cues and OSC that use the file's numbers reach the right channels:
  - FR: D'après les entrées matérielles, ces canaux semblent être les mêmes sous d'autres numéros.\n\nReprendre les numéros du fichier : chaque canal garde sa place, ses réglages et ses entrées matérielles ; seul son numéro change, afin que les snapshots, cues et OSC utilisant les numéros du fichier atteignent les bons canaux :
  - [ ] OK    Fix: 

- **`channelIdentity.reorderOffer`**
  - EN: The same channels are in a different order.\n\nRearrange first: the channels are moved to the file's order and keep their numbers, settings and hardware inputs.
  - FR: Les mêmes canaux sont dans un ordre différent.\n\nRéordonner d'abord : les canaux sont placés dans l'ordre du fichier et gardent leurs numéros, réglages et entrées matérielles.
  - [ ] OK    Fix: 

- **`channelIdentity.stillDiffers`**
  - EN: The channel list still differs from {file} after reconciling; load cancelled.
  - FR: La liste des canaux diffère encore de {file} après réconciliation ; chargement annulé.
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbers`**
  - EN: Take the file's numbers
  - FR: Reprendre les numéros du fichier
  - [ ] OK    Fix: 

- **`channelIdentity.takeNumbersHw`**
  - EN: Take the file's numbers (by hardware input)
  - FR: Reprendre les numéros du fichier (par entrée matérielle)
  - [ ] OK    Fix: 

- **`channelIdentity.title`**
  - EN: Channel list differs from the file
  - FR: La liste des canaux diffère du fichier
  - [ ] OK    Fix: 

- **`copyShowFiles.copy`**
  - EN: Copy them
  - FR: Les copier
  - [ ] OK    Fix: 

- **`copyShowFiles.leave`**
  - EN: Leave them
  - FR: Les laisser
  - [ ] OK    Fix: 

- **`copyShowFiles.message`**
  - EN: The show uses files that are kept in its project folder: impulse responses, samples, SOFA files and snapshots. The new folder has none of them.\n\n{count} files, {size}, in:\n{from}\n\nLeft behind, the convolution reverb goes silent as soon as the folder is changed, and samples and snapshots are not found.
  - FR: Le spectacle utilise des fichiers rangés dans son dossier de projet : réponses impulsionnelles, échantillons, fichiers SOFA et snapshots. Le nouveau dossier n'en contient aucun.\n\n{count} fichiers, {size}, dans :\n{from}\n\nSans eux, la réverbération à convolution devient muette dès le changement de dossier, et les échantillons et les snapshots sont introuvables.
  - [ ] OK    Fix: 

- **`copyShowFiles.title`**
  - EN: Copy the show's files too?
  - FR: Copier aussi les fichiers du spectacle ?
  - [ ] OK    Fix: 

- **`exportSystemConfig`**
  - EN: Export System Configuration
  - FR: Exporter configuration système
  - [ ] OK    Fix: 

- **`importSystemConfig`**
  - EN: Import System Configuration
  - FR: Importer configuration système
  - [ ] OK    Fix: 

- **`reduce`**
  - EN: Reduce
  - FR: Réduire
  - [ ] OK    Fix: 

- **`reduceEffectChannels.message`**
  - EN: Reducing from {current} to {new} effects channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - FR: Réduire de {current} à {new} canaux d'effets supprimera les réglages des canaux {channels}.\n\nCette action est irréversible.
  - [ ] OK    Fix: 

- **`reduceEffectChannels.title`**
  - EN: Reduce Effects Channels?
  - FR: Réduire les Effects Channels ?
  - [ ] OK    Fix: 

- **`reduceInputChannels.messageList`**
  - EN: The last channel(s) of that type in the display order will be removed, with their settings:\n\n{rows}\n\nOnce the session is in use their numbers are retired and the remaining channels keep theirs, so the patch, snapshots and cues stay valid.\n\nThis cannot be undone, and it clears the undo history of every tab.
  - FR: Le(s) dernier(s) canal(aux) de ce type dans l'ordre d'affichage seront supprimés, avec leurs réglages :\n\n{rows}\n\nUne fois la session en cours, leurs numéros sont retirés et les autres canaux gardent les leurs, afin que le patch, les snapshots et les cues restent valides.\n\nCette action est irréversible et efface l'historique d'annulation de tous les onglets.
  - [ ] OK    Fix: 

- **`reduceInputChannels.row`**
  - EN:   {channel}
  - FR:   {channel}
  - [ ] OK    Fix: 

- **`reduceInputChannels.title`**
  - EN: Reduce Input Channels?
  - FR: Réduire les Input Channels ?
  - [ ] OK    Fix: 

- **`reduceOutputChannels.message`**
  - EN: Reducing from {current} to {new} output channels will remove settings for channels {channels}.\n\nThis cannot be undone.
  - FR: Réduire de {current} à {new} canaux de sortie supprimera les paramètres des canaux {channels}.\n\nCette action est irréversible.
  - [ ] OK    Fix: 

- **`reduceOutputChannels.title`**
  - EN: Reduce Output Channels?
  - FR: Réduire les Output Channels ?
  - [ ] OK    Fix: 

- **`reduceReverbChannels.message`**
  - EN: Reducing from {current} to {new} reverb channels will remove settings for channels {start} to {end}.\n\nThis cannot be undone.
  - FR: Réduire de {current} à {new} canaux de réverb supprimera les paramètres des canaux {start} à {end}.\n\nCette action est irréversible.
  - [ ] OK    Fix: 

- **`reduceReverbChannels.title`**
  - EN: Reduce Reverb Channels?
  - FR: Réduire les Reverb Channels ?
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select Project Folder
  - FR: Sélectionner dossier projet
  - [ ] OK    Fix: 

- **`storeOverUnopened.message`**
  - EN: This folder holds a show that has not been opened since the app was started:\n{folder}\n\nStoring now replaces it with what is on the screen. To work on that show, cancel and use Reload Complete Configuration first.\n\nThe files that are replaced are kept in the folder's backups.
  - FR: Ce dossier contient un spectacle qui n'a pas été ouvert depuis le lancement de l'application :\n{folder}\n\nEnregistrer maintenant le remplace par ce qui est à l'écran. Pour travailler sur ce spectacle, annulez et utilisez d'abord Reload Complete Configuration.\n\nLes fichiers remplacés sont gardés dans les sauvegardes du dossier.
  - [ ] OK    Fix: 

- **`storeOverUnopened.replace`**
  - EN: Replace it
  - FR: Le remplacer
  - [ ] OK    Fix: 

- **`storeOverUnopened.title`**
  - EN: Replace the show in this folder?
  - FR: Remplacer le spectacle de ce dossier ?
  - [ ] OK    Fix: 

## `systemConfig.effectList`

- **`deleteMessage`**
  - EN: Remove effects channel {number} ({name})? Its chain, its settings and the sends into it and from it are discarded. The other channels keep theirs, and once the session is in use also their numbers.
  - FR: Supprimer le canal d’effets {number} ({name}) ? Sa chaîne, ses réglages et les envois qui y arrivent et en partent sont perdus. Les autres canaux gardent les leurs, et, dès que la session est utilisée, aussi leurs numéros.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Effects Channel
  - FR: Supprimer le canal d’effets
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag effects channels to change their order; select several to move them together. Fresh session: the numbers follow this order. Sends and mutes always stay with their channel.
  - FR: Glissez les canaux d’effets pour changer leur ordre ; sélectionnez-en plusieurs pour les déplacer ensemble. Session neuve : les numéros suivent cet ordre. Les envois et les mutes restent toujours avec leur canal.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag effects channels to change their order; select several to move them together. Session in use: numbers are permanent, and a new channel gets the next free one wherever you put it. Each channel keeps its chain, its mutes and the sends into it and from it, and snapshots, cues and remotes keep pointing at it.
  - FR: Glissez les canaux d’effets pour changer leur ordre ; sélectionnez-en plusieurs pour les déplacer ensemble. Session en cours : les numéros sont permanents, et un nouveau canal prend le prochain numéro libre où que vous le placiez. Chaque canal garde sa chaîne, ses mutes et les envois qui y arrivent et en partent, et les snapshots, cues et télécommandes continuent de le viser.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} effects channels
  - FR: {count} canaux d’effets
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Effects Channels
  - FR: Organiser les canaux d’effets
  - [ ] OK    Fix: 

## `systemConfig.help`

- **`algorithm`**
  - EN: Select the rendering algorithm from the menu.
  - FR: Sélectionnez l'algorithme de rendu dans le menu.
  - [ ] OK    Fix: 

- **`audioPatch`**
  - EN: Opens the Audio Interface and Patching Window.
  - FR: Ouvre la fenêtre d'interface audio et de routage.
  - [ ] OK    Fix: 

- **`binauralAdvanced`**
  - EN: Open the listener geometry panel: lateral offset, ear height, head radius, listener angle, and manual head orientation (used when no tracker is active).
  - FR: Ouvrir le panneau Listener Geometry : décalage latéral, hauteur des oreilles, rayon de la tête, angle de l'auditeur et orientation manuelle de la tête (utilisée quand aucun suivi n'est actif).
  - [ ] OK    Fix: 

- **`binauralAdvancedClose`**
  - EN: Close the listener geometry panel.
  - FR: Fermer le panneau Listener Geometry.
  - [ ] OK    Fix: 

- **`binauralAngle`**
  - EN: Where the listener SITS on a circle around the stage origin (degrees, 0 = the audience side, straight in front of the stage). They always face the origin, so this does not turn the head — it walks the listener around the room, changing the distance to every source. To turn the head, use Head Yaw (or Orientation Y/P/R in the Listener Geometry panel). Yaw is measured from this seat, so changing Orbit also re-aims a head tracker’s zero.
  - FR: Position où l'auditeur est ASSIS sur un cercle autour de l'origine de la scène (degrés, 0 = côté public, en face de la scène). Il fait toujours face à l'origine : cela ne tourne donc pas la tête, cela promène l'auditeur dans la salle et change sa distance à chaque source. Pour tourner la tête, utilisez Head Yaw (ou Orientation Y/P/R dans le panneau Listener Geometry). Le lacet est mesuré depuis ce siège : changer Orbit recale donc aussi le zéro d'un suivi de tête.
  - [ ] OK    Fix: 

- **`binauralAtten`**
  - EN: Overall level offset for binaural output (dB).
  - FR: Décalage de niveau global pour la sortie binaurale (dB).
  - [ ] OK    Fix: 

- **`binauralAttitude`**
  - EN: Live head attitude from the active tracker (yaw, pitch, roll in degrees). Shows 'no face tracked' while the webcam does not see you.
  - FR: Attitude de la tête en direct depuis le suivi actif (lacet, tangage, roulis en degrés). Affiche « aucun visage suivi » tant que la webcam ne vous voit pas.
  - [ ] OK    Fix: 

- **`binauralDelay`**
  - EN: Additional delay for binaural output (milliseconds).
  - FR: Délai supplémentaire pour la sortie binaurale (millisecondes).
  - [ ] OK    Fix: 

- **`binauralDistance`**
  - EN: Distance of binaural listener from stage origin (meters).
  - FR: Distance de l'auditeur binaural par rapport à l'origine de la scène (mètres).
  - [ ] OK    Fix: 

- **`binauralEnable`**
  - EN: Enable or disable the binaural renderer processing.
  - FR: Activer ou désactiver le traitement du moteur de rendu binaural.
  - [ ] OK    Fix: 

- **`binauralHeadRadius`**
  - EN: Head radius for the structural HRTF model (centimeters). Larger heads produce larger interaural time differences.
  - FR: Rayon de la tête pour le modèle de Structural HRTF (centimètres). Une tête plus grande produit des différences interaurales de temps plus grandes.
  - [ ] OK    Fix: 

- **`binauralHeight`**
  - EN: Ear height of the binaural listener (meters). HRTF modes only.
  - FR: Hauteur des oreilles de l'auditeur binaural (mètres). Modes HRTF uniquement.
  - [ ] OK    Fix: 

- **`binauralListenerX`**
  - EN: Sideways offset of the binaural listener from the seat Orbit and Distance place them at (meters, positive = to the listener’s right). HRTF modes only.
  - FR: Décalage latéral de l'auditeur binaural par rapport à la place que lui donnent Orbit et Listener Distance (mètres, positif = vers la droite de l'auditeur). Modes HRTF uniquement.
  - [ ] OK    Fix: 

- **`binauralMode`**
  - EN: Binaural rendering algorithm: ORTF (legacy) virtual microphone pair, Structural HRTF (parametric head model), or SOFA file (measured HRTFs).
  - FR: Algorithme de rendu binaural : ORTF (legacy), une paire de microphones virtuelle ; Structural HRTF (modèle paramétrique de la tête) ; ou SOFA file (HRTF mesurées).
  - [ ] OK    Fix: 

- **`binauralOrientation`**
  - EN: Manual head orientation offsets from facing the origin: yaw, pitch, roll (degrees). These turn the head on the spot — unlike Orbit, which moves the seat. Ignored while a head tracker is active.
  - FR: Décalages manuels d'orientation de la tête par rapport à l'orientation face à l'origine : lacet, tangage, roulis (degrés). Ils tournent la tête sur place — contrairement à Orbit, qui déplace le siège. Ignorés tant qu'un suivi de tête est actif.
  - [ ] OK    Fix: 

- **`binauralOutput`**
  - EN: Select output channel pair for binaural monitoring. Off disables binaural output.
  - FR: Sélectionner la paire de canaux de sortie pour le monitoring binaural. Off désactive la sortie binaurale.
  - [ ] OK    Fix: 

- **`binauralSetZero`**
  - EN: Look at the stage center, then click to calibrate the head tracker's zero orientation. Webcam tracking takes a moment to start after selecting it.
  - FR: Regardez le centre de la scène, puis cliquez pour calibrer l'orientation zéro du suivi de tête. Le suivi par webcam met un instant à démarrer après sa sélection.
  - [ ] OK    Fix: 

- **`binauralSofa`**
  - EN: HRTF set for the SOFA render mode: the built-in SADIE II KU100 or a custom SOFA file stored in the project's sofa folder.
  - FR: Jeu de HRTF pour le mode de rendu SOFA : le SADIE II KU100 intégré ou un fichier SOFA personnalisé stocké dans le dossier sofa du projet.
  - [ ] OK    Fix: 

- **`binauralTracker`**
  - EN: Head orientation source: manual (yaw/pitch/roll controls) or a connected head tracker. Tracker attitude bypasses parameter damping for immediate response.
  - FR: Source d'orientation de la tête : manuelle (commandes de lacet/tangage/roulis) ou un suivi de tête connecté. L'attitude du suivi contourne le lissage des paramètres pour une réponse immédiate.
  - [ ] OK    Fix: 

- **`binauralYaw`**
  - EN: Turns the listener’s head on the spot, without moving the seat (degrees, 0 = facing the stage origin, positive = turning right). Mirrors the live tracked yaw and is locked while a head tracker is active. HRTF modes only.
  - FR: Tourne la tête de l'auditeur sur place, sans déplacer le siège (degrés, 0 = face à l'origine de la scène, positif = tourne vers la droite). Reflète le lacet suivi en direct et est verrouillé tant qu'un suivi de tête est actif. Modes HRTF uniquement.
  - [ ] OK    Fix: 

- **`clearSolo`**
  - EN: Clear all input solo states.
  - FR: Efface tous les états solo des entrées.
  - [ ] OK    Fix: 

- **`colorScheme`**
  - EN: Select the color scheme: Default (dark gray), Black (pure black for OLED displays), or Light (daytime use).
  - FR: Sélectionnez le thème couleur : Défaut (gris foncé), Noir (noir pur pour écrans OLED), ou Clair (utilisation de jour).
  - [ ] OK    Fix: 

- **`copySystemInfo`**
  - EN: Copy detailed system information to the clipboard for support requests.
  - FR: Copier les informations détaillées du système dans le presse-papiers pour les demandes de support.
  - [ ] OK    Fix: 

- **`diagnosticsToggle`**
  - EN: Long-press to show or hide the diagnostic tools (export logs, open log folder, copy system info, report issue).
  - FR: Appui long pour afficher ou masquer les outils de diagnostic (export des journaux, ouverture du dossier de logs, copie des infos système, rapport d'incident).
  - [ ] OK    Fix: 

- **`dialsAndButtons`**
  - EN: Select the hardware controller for dials and buttons: Stream Deck+.
  - FR: Sélectionner le contrôleur matériel pour les boutons et molettes : Stream Deck+.
  - [ ] OK    Fix: 

- **`domeElevation`**
  - EN: Dome elevation angle: 180 = hemisphere, 360 = full sphere.
  - FR: Angle d'élévation du dôme : 180 = hémisphère, 360 = sphère complète.
  - [ ] OK    Fix: 

- **`editChannels`**
  - EN: Arrange the input channels: drag to interleave mono and stereo channels in any order, or remove a specific channel. On a fresh session the numbers follow the display order; they become permanent once the session is in use — a project loaded, the Inputs or Map tab opened, the patch window opened, a snapshot stored, or external control connected. From then on a channel keeps its number wherever you drag it and a removed number is retired as a gap, so the patch, snapshots, QLab cues and DAW plug-in mappings never break. Locked when DSP is running.
  - FR: Organiser les canaux d’entrée : glissez pour entrelacer mono et stéréo dans n’importe quel ordre, ou supprimez un canal précis. Sur une session neuve, les numéros suivent l’ordre d’affichage ; ils deviennent permanents dès que la session est utilisée — projet chargé, onglet Inputs ou Map ouvert, fenêtre de patch ouverte, snapshot enregistré ou contrôle externe connecté. À partir de là, un canal garde son numéro où que vous le glissiez et un numéro supprimé reste retiré en laissant un trou — patch, snapshots, cues QLab et affectations du plug-in DAW ne cassent jamais. Verrouillé quand le DSP tourne.
  - [ ] OK    Fix: 

- **`editEffects`**
  - EN: Arrange the effects channels: drag to change their order, add one anywhere in the list, or remove a specific one. Sends and mutes stay with each channel. Locked when DSP is running.
  - FR: Organiser les canaux d’effets : glissez pour changer leur ordre, ajoutez-en un n’importe où dans la liste ou supprimez-en un précis. Les envois et les mutes restent avec chaque canal. Verrouillé quand le DSP tourne.
  - [ ] OK    Fix: 

- **`editOutputs`**
  - EN: Arrange the outputs: drag to change their order, add one anywhere in the list, or remove a specific one. Mutes and the hardware patch stay with each speaker. Locked when DSP is running.
  - FR: Organiser les sorties : glissez pour changer leur ordre, ajoutez-en une n’importe où dans la liste ou supprimez-en une précise. Les mutes et le patch matériel restent avec chaque enceinte. Verrouillé quand le DSP tourne.
  - [ ] OK    Fix: 

- **`exportLogs`**
  - EN: Export diagnostic logs to a zip file for debugging or support.
  - FR: Exporter les journaux de diagnostic dans un fichier zip pour le débogage ou le support.
  - [ ] OK    Fix: 

- **`exportSystem`**
  - EN: Export System Configuration to file (with file explorer window).
  - FR: Exporte la configuration système vers un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`gpuPipelineDepth`**
  - EN: GPU pipeline depth in audio blocks. Adds depth x buffer/sample-rate of constant latency (pre-subtracted from WFS delays) and absorbs GPU stalls of the same length: deeper = immune to desktop/UI hiccups, shallower = lower latency. Applies live. Default 4.
  - FR: Profondeur du pipeline GPU en blocs audio. Ajoute depth x buffer/fréquence d'échantillonnage de latence constante (pré-soustraite des délais WFS) et absorbe les interruptions GPU de même durée : plus profond = immunisé contre les à-coups du bureau/de l'interface, moins profond = latence plus faible. Application en direct. Défaut 4.
  - [ ] OK    Fix: 

- **`haasEffect`**
  - EN: Hass Effect to apply to the system. Will take into account the Latency Compensations (System, Input and Output).
  - FR: Effet Haas à appliquer au système. Prend en compte les compensations de latence (système, entrée et sortie).
  - [ ] OK    Fix: 

- **`importSystem`**
  - EN: Import System Configuration from file (with file explorer window).
  - FR: Importe la configuration système depuis un fichier (avec explorateur de fichiers).
  - [ ] OK    Fix: 

- **`inputChannels`**
  - EN: Number of mono input channels. Raising the count appends channels after the last one; lowering it removes the highest-numbered mono channels. Locked when DSP is running.
  - FR: Nombre d’entrées mono. Augmenter ajoute des canaux après le dernier ; réduire supprime les canaux mono aux numéros les plus élevés. Verrouillé quand le DSP tourne.
  - [ ] OK    Fix: 

- **`language`**
  - EN: Select the user interface language. Changes take full effect after restarting the application.
  - FR: Sélectionnez la langue de l'interface. Les changements prennent plein effet après redémarrage de l'application.
  - [ ] OK    Fix: 

- **`levelMeter`**
  - EN: Opens the Level Meter Window.
  - FR: Ouvre la fenêtre Level Meter.
  - [ ] OK    Fix: 

- **`lightpadSetup`**
  - EN: Display the connected Roli Lightpads and allow for splitting them in 4 smaller pads.
  - FR: Affiche les Roli Lightpads connectés et permet de les diviser en 4 pads plus petits.
  - [ ] OK    Fix: 

- **`masterLevel`**
  - EN: Master Level (affects all outputs).
  - FR: Master Level (affecte toutes les sorties).
  - [ ] OK    Fix: 

- **`openLogFolder`**
  - EN: Open the application's log folder in the system file explorer.
  - FR: Ouvrir le dossier des journaux de l'application dans l'explorateur de fichiers.
  - [ ] OK    Fix: 

- **`originCenter`**
  - EN: Set origin to center of stage volume. Typical for Spherical Dome setups.
  - FR: Place l'origine au centre du volume de la scène. Typique pour les configurations Dôme Sphérique.
  - [ ] OK    Fix: 

- **`originCenterGround`**
  - EN: Set origin to center of stage at ground level. Typical for Surround or Cylindrical setups.
  - FR: Place l'origine au centre de la scène au niveau du sol. Typique pour les configurations Surround ou Cylindriques.
  - [ ] OK    Fix: 

- **`originDepth`**
  - EN: Origin Y offset from stage center (0 = centered, negative = front/downstage).
  - FR: Décalage Y de l'origine depuis le centre de la scène (0 = centré, négatif = avant/devant scène).
  - [ ] OK    Fix: 

- **`originDismissInputs`**
  - EN: Long press to dismiss and keep current input positions.
  - FR: Appui long pour ignorer et conserver les positions actuelles des entrées.
  - [ ] OK    Fix: 

- **`originDismissOutputs`**
  - EN: Long press to dismiss and keep current output positions.
  - FR: Appui long pour ignorer et conserver les positions actuelles des sorties.
  - [ ] OK    Fix: 

- **`originDismissReverbs`**
  - EN: Long press to dismiss and keep current reverb positions.
  - FR: Appui long pour ignorer et conserver les positions actuelles des réverbs.
  - [ ] OK    Fix: 

- **`originFront`**
  - EN: Set origin to front center of stage. Typical for frontal stages.
  - FR: Place l'origine au centre avant de la scène. Typique pour les scènes frontales.
  - [ ] OK    Fix: 

- **`originHeight`**
  - EN: Origin Z offset from floor (0 = floor level, positive = above floor).
  - FR: Décalage Z de l'origine depuis le sol (0 = niveau du sol, positif = au-dessus du sol).
  - [ ] OK    Fix: 

- **`originShiftInputs`**
  - EN: Long press to shift all input positions by the origin change.
  - FR: Appui long pour décaler toutes les positions d'entrée selon le changement d'origine.
  - [ ] OK    Fix: 

- **`originShiftOutputs`**
  - EN: Long press to shift all output positions by the origin change.
  - FR: Appui long pour décaler toutes les positions de sortie selon le changement d'origine.
  - [ ] OK    Fix: 

- **`originShiftReverbs`**
  - EN: Long press to shift all reverb positions by the origin change.
  - FR: Appui long pour décaler toutes les positions de réverb selon le changement d'origine.
  - [ ] OK    Fix: 

- **`originWidth`**
  - EN: Origin X offset from stage center (0 = centered, negative = left).
  - FR: Décalage X de l'origine depuis le centre de la scène (0 = centré, négatif = gauche).
  - [ ] OK    Fix: 

- **`outputChannels`**
  - EN: Number of Output Channels.
  - FR: Nombre d'Output Channels.
  - [ ] OK    Fix: 

- **`positionControl`**
  - EN: Select the hardware controller for position control: Space Mouse, Joystick, or Game Pad. With a Space Mouse, holding Shift on a stereo input turns twist into the stereo axis and push/pull into the stereo width.
  - FR: Sélectionner le contrôleur matériel pour le contrôle de position : Space Mouse, Joystick ou manette de jeu. Avec une Space Mouse, maintenir Maj sur une entrée stéréo transforme la torsion en axe stéréo et pousser/tirer en largeur stéréo.
  - [ ] OK    Fix: 

- **`processing`**
  - EN: Lock all I/O parameters and start the DSP. Long press to stop the DSP.
  - FR: Verrouille tous les paramètres E/S et démarre le DSP. Appui long pour arrêter le DSP.
  - [ ] OK    Fix: 

- **`quickLongPress`**
  - EN: Long press duration. Instead of confirmation windows this software uses long presses.
  - FR: Durée de l'appui long. Au lieu de fenêtres de confirmation, ce logiciel utilise des appuis longs.
  - [ ] OK    Fix: 

- **`reloadComplete`**
  - EN: Reload Complete Configuration from files.
  - FR: Recharge la configuration complète depuis les fichiers.
  - [ ] OK    Fix: 

- **`reloadCompleteBackup`**
  - EN: Reload Complete Configuration from backup files.
  - FR: Recharge la configuration complète depuis les fichiers de sauvegarde.
  - [ ] OK    Fix: 

- **`reloadSystem`**
  - EN: Reload System Configuration from file.
  - FR: Recharge la configuration système depuis le fichier.
  - [ ] OK    Fix: 

- **`reloadSystemBackup`**
  - EN: Reload System Configuration from backup file.
  - FR: Recharge la configuration système depuis le fichier de sauvegarde.
  - [ ] OK    Fix: 

- **`remoteSetup`**
  - EN: Select the number of pads in the Remote's XY Pads tab.
  - FR: Sélectionner le nombre de pads dans l'onglet XY Pads du Remote.
  - [ ] OK    Fix: 

- **`reportIssue`**
  - EN: Open the WFS-DIY GitHub issues page in your default browser.
  - FR: Ouvrir la page des problèmes GitHub de WFS-DIY dans votre navigateur par défaut.
  - [ ] OK    Fix: 

- **`reverbChannels`**
  - EN: Number of Reverb Channels.
  - FR: Nombre de Reverb Channels.
  - [ ] OK    Fix: 

- **`sampler`**
  - EN: Enable or disable the Sampler feature for input channels.
  - FR: Activer ou désactiver la fonction Sampler pour les canaux d'entrée. Sélectionner le contrôleur : Lightpad ou Télécommande.
  - [ ] OK    Fix: 

- **`screenReader`**
  - EN: Enable or disable screen reader announcements. When enabled, parameter names and values are announced on hover, and help text is read after a few seconds.
  - FR: Activer ou désactiver les annonces du lecteur d'écran. Lorsqu'activé, les noms et valeurs des paramètres sont annoncés au survol, et le texte d'aide est lu après quelques secondes.
  - [ ] OK    Fix: 

- **`screenRendering`**
  - EN: Accelerated draws the windows on the graphics card. Compatible draws them on the CPU, so a video call that shares a single window (such as Zoom) shows them live, and opens menus inside the window. Compatible uses more CPU: go back to Accelerated for shows. Always Accelerated at launch.
  - FR: Accelerated dessine les fenêtres avec la carte graphique. Compatible les dessine avec le processeur, pour qu'une visioconférence qui partage une seule fenêtre (comme Zoom) les montre en direct, et ouvre les menus dans la fenêtre. Compatible consomme plus de processeur : revenez à Accelerated pour les spectacles. Toujours Accelerated au lancement.
  - [ ] OK    Fix: 

- **`selectProjectFolder`**
  - EN: Select the Location of the Current Project Folder where to store files.
  - FR: Sélectionnez l'emplacement du dossier de projet actuel pour stocker les fichiers.
  - [ ] OK    Fix: 

- **`showLocation`**
  - EN: Location of the current show.
  - FR: Lieu du spectacle actuel.
  - [ ] OK    Fix: 

- **`showName`**
  - EN: Name of the current show.
  - FR: Nom du spectacle actuel.
  - [ ] OK    Fix: 

- **`soloMode`**
  - EN: Single: one input at a time. Multi: multiple inputs simultaneously.
  - FR: Simple : une entrée à la fois. Multi : plusieurs entrées simultanément.
  - [ ] OK    Fix: 

- **`speedOfSound`**
  - EN: Speed of Sound (related to the temperature).
  - FR: Speed of Sound (liée à la température).
  - [ ] OK    Fix: 

- **`stageDepth`**
  - EN: Depth of the stage in meters (Box shape only).
  - FR: Profondeur de la scène en mètres (forme Boîte uniquement).
  - [ ] OK    Fix: 

- **`stageDiameter`**
  - EN: Diameter of the stage in meters (Cylinder and Dome shapes).
  - FR: Diamètre de la scène en mètres (formes Cylindre et Dôme).
  - [ ] OK    Fix: 

- **`stageDismiss`**
  - EN: Long press to dismiss and keep current input positions.
  - FR: Appui long pour ignorer et conserver les positions actuelles des entrées.
  - [ ] OK    Fix: 

- **`stageFit`**
  - EN: Long press to move outlier inputs back within the new stage bounds.
  - FR: Appui long pour ramener les entrées hors limites à l'intérieur des nouvelles dimensions de la scène.
  - [ ] OK    Fix: 

- **`stageHeight`**
  - EN: Height of the stage in meters (Box and Cylinder shapes).
  - FR: Hauteur de la scène en mètres (formes Boîte et Cylindre).
  - [ ] OK    Fix: 

- **`stageScale`**
  - EN: Long press to scale all input positions proportionally to the new stage dimensions.
  - FR: Appui long pour mettre à l'échelle toutes les positions d'entrée proportionnellement aux nouvelles dimensions de la scène.
  - [ ] OK    Fix: 

- **`stageShape`**
  - EN: Select the shape of the stage (Box, Cylinder, or Dome).
  - FR: Sélectionnez la forme de la scène (Boîte, Cylindre ou Dôme).
  - [ ] OK    Fix: 

- **`stageWidth`**
  - EN: Width of the stage in meters (Box shape only).
  - FR: Largeur de la scène en mètres (forme Boîte uniquement).
  - [ ] OK    Fix: 

- **`stereoInputChannels`**
  - EN: Number of stereo pair inputs. Each keeps one channel number and claims two hardware inputs (L and R) in the patch. Raising the count appends after the last channel; lowering it removes the highest-numbered stereo channels. Locked when DSP is running.
  - FR: Nombre d’entrées stéréo (paires). Chaque paire garde un seul numéro de canal et occupe deux entrées matérielles (L et R) dans le patch. Augmenter ajoute après le dernier canal ; réduire supprime les stéréo aux numéros les plus élevés. Verrouillé quand le DSP tourne.
  - [ ] OK    Fix: 

- **`storeComplete`**
  - EN: Store Complete Configuration to files (with backup).
  - FR: Enregistre la configuration complète dans des fichiers (avec sauvegarde).
  - [ ] OK    Fix: 

- **`storeSystem`**
  - EN: Store System Configuration to file (with backup).
  - FR: Enregistre la configuration système dans un fichier (avec sauvegarde).
  - [ ] OK    Fix: 

- **`systemLatency`**
  - EN: Total latency of the system (Mixing board & Computer) / Specific Input and Output Latency/Delay can be set in the respective Input and Output settings.
  - FR: Latence totale du système (console de mixage et ordinateur) / La latence/délai spécifique des entrées et sorties peut être définie dans les paramètres respectifs.
  - [ ] OK    Fix: 

- **`temperature`**
  - EN: Temperature (gives the Speed of Sound).
  - FR: Température (détermine la Speed of Sound).
  - [ ] OK    Fix: 

- **`translationTier`**
  - EN: Choose how much of the interface is translated. 'Help & messages' keeps the controls in English and translates only the help text, messages and dialogs; 'Everything' translates the full interface including labels. Takes full effect after restarting.
  - FR: Choisissez quelle part de l'interface est traduite. 'Aide et messages' garde les commandes en anglais et ne traduit que l'aide, les messages et les dialogues ; 'Tout' traduit toute l'interface, y compris les libellés. Prend pleinement effet après le redémarrage.
  - [ ] OK    Fix: 

## `systemConfig.messages`

- **`configLoaded`**
  - EN: Complete configuration loaded.
  - FR: Configuration complète chargée.
  - [ ] OK    Fix: 

- **`configLoadedFromBackup`**
  - EN: Configuration loaded from backup.
  - FR: Configuration chargée depuis la sauvegarde.
  - [ ] OK    Fix: 

- **`configLoadedFromOlderBackup`**
  - EN: The newest backup cannot be read. Loaded the one of {time}.
  - FR: La sauvegarde la plus récente est illisible. Celle du {time} a été chargée.
  - [ ] OK    Fix: 

- **`configSaved`**
  - EN: Complete configuration saved.
  - FR: Configuration complète enregistrée.
  - [ ] OK    Fix: 

- **`copyingShowFiles`**
  - EN: Copying {count} files to the new folder. The show stays in the present one until they are there.
  - FR: Copie de {count} fichiers dans le nouveau dossier. Le spectacle reste dans l'actuel jusqu'à ce qu'ils y soient.
  - [ ] OK    Fix: 

- **`error`**
  - EN: Error: {error}
  - FR: Erreur : {error}
  - [ ] OK    Fix: 

- **`languageChanged`**
  - EN: Language changed to: {language} (requires restart for full effect)
  - FR: Langue changée en : {language} (nécessite un redémarrage pour prendre plein effet)
  - [ ] OK    Fix: 

- **`logDirNotFound`**
  - EN: Log directory not found
  - FR: Dossier des journaux introuvable
  - [ ] OK    Fix: 

- **`logsExportFailed`**
  - EN: Failed to export logs
  - FR: Échec de l'exportation des journaux
  - [ ] OK    Fix: 

- **`logsExported`**
  - EN: Logs exported to {path}
  - FR: Journaux exportés vers {path}
  - [ ] OK    Fix: 

- **`noBackupFilesFound`**
  - EN: No backup files found.
  - FR: Aucun fichier de sauvegarde trouvé.
  - [ ] OK    Fix: 

- **`noRoomForShowFiles`**
  - EN: There is not enough room for the show's files there. The project folder is not changed.
  - FR: Il n'y a pas assez de place à cet endroit pour les fichiers du spectacle. Le dossier de projet n'est pas changé.
  - [ ] OK    Fix: 

- **`partialLoad`**
  - EN: Partial load: {error}
  - FR: Chargement partiel : {error}
  - [ ] OK    Fix: 

- **`partialLoadFromBackup`**
  - EN: Partial load from backup: {error}
  - FR: Chargement partiel depuis sauvegarde : {error}
  - [ ] OK    Fix: 

- **`restartBody`**
  - EN: Please restart the application for the language change to take full effect.
  - FR: Veuillez redémarrer l'application pour que le changement de langue prenne pleinement effet.
  - [ ] OK    Fix: 

- **`restartTitle`**
  - EN: Restart Required
  - FR: Redémarrage nécessaire
  - [ ] OK    Fix: 

- **`selectFolderFirst`**
  - EN: Please select a project folder first.
  - FR: Veuillez d'abord sélectionner un dossier de projet.
  - [ ] OK    Fix: 

- **`selectLogExportFolder`**
  - EN: Select destination for log export
  - FR: Sélectionner la destination pour l'exportation des journaux
  - [ ] OK    Fix: 

- **`showFilesCopied`**
  - EN: {count} files copied, and the project folder is changed. Store Complete Configuration writes the show into it.
  - FR: {count} fichiers copiés, le dossier de projet est changé. Store Complete Configuration y écrit le spectacle.
  - [ ] OK    Fix: 

- **`showFilesNotCopied`**
  - EN: {count} files could not be copied, {file} among them. The project folder is not changed.
  - FR: {count} fichiers n'ont pas pu être copiés, dont {file}. Le dossier de projet n'est pas changé.
  - [ ] OK    Fix: 

- **`sofaNotUsable`**
  - EN: The SOFA file cannot be used, the headphones go on with the set they had. {status}
  - FR: Le fichier SOFA est inutilisable, le casque garde le jeu qu'il avait. {status}
  - [ ] OK    Fix: 

- **`sofaShortened`**
  - EN: SOFA file loaded, shortened. {status}
  - FR: Fichier SOFA chargé, raccourci. {status}
  - [ ] OK    Fix: 

- **`systemConfigExported`**
  - EN: System configuration exported.
  - FR: Configuration système exportée.
  - [ ] OK    Fix: 

- **`systemConfigFileNotFound`**
  - EN: System configuration file not found.
  - FR: Fichier de configuration système introuvable.
  - [ ] OK    Fix: 

- **`systemConfigImported`**
  - EN: System configuration imported.
  - FR: Configuration système importée.
  - [ ] OK    Fix: 

- **`systemConfigLoaded`**
  - EN: System configuration loaded.
  - FR: Configuration système chargée.
  - [ ] OK    Fix: 

- **`systemConfigLoadedFromBackup`**
  - EN: System configuration loaded from backup.
  - FR: Configuration système chargée depuis la sauvegarde.
  - [ ] OK    Fix: 

- **`systemConfigSaved`**
  - EN: System configuration saved.
  - FR: Configuration système enregistrée.
  - [ ] OK    Fix: 

- **`systemConfigSavedWithoutList`**
  - EN: System configuration stored, without the channels added or deleted since the last store: Store Complete Configuration stores those.
  - FR: Configuration système enregistrée, sans les canaux ajoutés ou supprimés depuis le dernier enregistrement : Store Complete Configuration enregistre ceux-ci.
  - [ ] OK    Fix: 

- **`systemInfoCopied`**
  - EN: System info copied to clipboard
  - FR: Informations système copiées dans le presse-papiers
  - [ ] OK    Fix: 

- **`translationTierChanged`**
  - EN: Translation set to: {tier} (requires restart for full effect)
  - FR: Traduction définie sur : {tier} (redémarrage requis pour un effet complet)
  - [ ] OK    Fix: 

## `systemConfig.outputList`

- **`deleteMessage`**
  - EN: Remove output {number} ({name})? Its settings and its mutes are discarded. The other outputs keep their mutes and their hardware outputs, and once the session is in use also their numbers.
  - FR: Supprimer la sortie {number} ({name}) ? Ses réglages et ses mutes sont perdus. Les autres sorties gardent leurs mutes et leurs sorties matérielles, et, dès que la session est utilisée, aussi leurs numéros.
  - [ ] OK    Fix: 

- **`deleteTitle`**
  - EN: Remove Output
  - FR: Supprimer la sortie
  - [ ] OK    Fix: 

- **`hintFresh`**
  - EN: Drag outputs to change their order; select several to move them together. Fresh session: the numbers follow this order. Mutes and hardware outputs always stay with their speaker.
  - FR: Glissez les sorties pour changer leur ordre ; sélectionnez-en plusieurs pour les déplacer ensemble. Session neuve : les numéros suivent cet ordre. Les mutes et les sorties matérielles restent toujours avec leur enceinte.
  - [ ] OK    Fix: 

- **`hintInUse`**
  - EN: Drag outputs to change their order; select several to move them together. Session in use: numbers are permanent, and a new output gets the next free one wherever you put it. Each speaker keeps its mutes and its hardware output, and snapshots, cues and remotes keep pointing at it.
  - FR: Glissez les sorties pour changer leur ordre ; sélectionnez-en plusieurs pour les déplacer ensemble. Session en cours : les numéros sont permanents, et une nouvelle sortie prend le prochain numéro libre où que vous la placiez. Chaque enceinte garde ses mutes et sa sortie matérielle, et les snapshots, cues et télécommandes continuent de la viser.
  - [ ] OK    Fix: 

- **`hintOnOff`**
  - EN: The switch on a row turns that output off for the whole show, or back on. Off, it is silent and hidden, and keeps its number, its mutes and its array settings. On a selected row, the whole selection follows.
  - FR: Le bouton d’une ligne désactive cette sortie pour tout le spectacle, ou la réactive. Désactivée, elle est muette et masquée, et garde son numéro, ses mutes et les réglages de son groupe. Sur une ligne sélectionnée, toute la sélection suit.
  - [ ] OK    Fix: 

- **`status`**
  - EN: {count} outputs
  - FR: {count} sorties
  - [ ] OK    Fix: 

- **`statusOff`**
  - EN: {count} outputs, {off} switched off
  - FR: {count} sorties, dont {off} désactivées
  - [ ] OK    Fix: 

- **`title`**
  - EN: Arrange Outputs
  - FR: Organiser les sorties
  - [ ] OK    Fix: 

## `systemImport`

- **`hint`**
  - EN: Each group becomes an output array, and each row in it one output. Untick what you do not need, drag rows to another place or group, double-click a name to change it.
  - FR: Chaque groupe devient un groupe de sorties, et chacune de ses lignes une sortie. Décochez ce qui ne sert pas, glissez des lignes vers une autre place ou un autre groupe, double-cliquez sur un nom pour le changer.
  - [ ] OK    Fix: 

- **`noFile`**
  - EN: No file is open.
  - FR: Aucun fichier ouvert.
  - [ ] OK    Fix: 

- **`tiltHelp`**
  - EN: An output plays the sources behind it. Level suits arrays in front of a stage: with the tilt of a speaker that looks down, the front of the stage would be left out. As hung suits a dome, where the speakers look at one point from all around.
  - FR: Une sortie diffuse les sources qui sont derrière elle. L'inclinaison nulle convient aux systèmes devant une scène : avec celle d'une enceinte orientée vers le bas, l'avant-scène ne serait pas couverte. L'inclinaison réelle convient à un dôme, où les enceintes visent un même point de tous côtés.
  - [ ] OK    Fix: 

- **`windowTitle`**
  - EN: Import a Speaker System
  - FR: Importer un système de diffusion
  - [ ] OK    Fix: 

## `systemImport.problems`

- **`cannotRead`**
  - EN: {file} could not be read.
  - FR: Impossible de lire {file}.
  - [ ] OK    Fix: 

- **`damaged`**
  - EN: {file} is damaged or not complete.
  - FR: {file} est endommagé ou incomplet.
  - [ ] OK    Fix: 

- **`noSpeakers`**
  - EN: There are no speakers in {file}.
  - FR: Il n'y a pas d'enceintes dans {file}.
  - [ ] OK    Fix: 

- **`notRecognised`**
  - EN: {file} is not a file of a system that can be imported. d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol) can.
  - FR: {file} n'est pas un fichier d'un système qui peut être importé. Les projets d&b ArrayCalc (.dbpr), les rapports L-Acoustics Soundvision (.pdf) et les presets Holophonix (.hol) le peuvent.
  - [ ] OK    Fix: 

- **`soundvision`**
  - EN: Soundvision projects are encrypted and cannot be read. Make a report of the project in Soundvision and open that PDF instead of {file}.
  - FR: Les projets Soundvision sont chiffrés et ne peuvent pas être lus. Créez un rapport du projet dans Soundvision et ouvrez ce PDF au lieu de {file}.
  - [ ] OK    Fix: 

## `systemImport.status`

- **`added`**
  - EN: {count} outputs will be added.
  - FR: {count} sorties seront ajoutées.
  - [ ] OK    Fix: 

- **`formats`**
  - EN: Opens d&b ArrayCalc projects (.dbpr), L-Acoustics Soundvision reports (.pdf) and Holophonix presets (.hol).
  - FR: Ouvre les projets d&b ArrayCalc (.dbpr), les rapports L-Acoustics Soundvision (.pdf) et les presets Holophonix (.hol).
  - [ ] OK    Fix: 

- **`notFed`**
  - EN: {count} are unticked because the DS100 does not feed them.
  - FR: {count} sont décochées parce que le DS100 ne les alimente pas.
  - [ ] OK    Fix: 

- **`nothing`**
  - EN: Nothing is ticked.
  - FR: Rien n'est coché.
  - [ ] OK    Fix: 

- **`range`**
  - EN: {count} speakers, for outputs {first} to {last}: name, array, position, orientation and pitch will be replaced.
  - FR: {count} enceintes, pour les sorties {first} à {last} : nom, groupe, position, orientation et inclinaison seront remplacés.
  - [ ] OK    Fix: 

- **`stopFirst`**
  - EN: {count} more outputs are needed: stop the processing first.
  - FR: Il manque {count} sorties : arrêtez d'abord le traitement.
  - [ ] OK    Fix: 

- **`tooFar`**
  - EN: {count} are more than {limit} m from the origin and will be held at that limit.
  - FR: {count} sont à plus de {limit} m de l'origine et seront ramenées à cette limite.
  - [ ] OK    Fix: 

- **`tooMany`**
  - EN: There can be no more than {most} outputs.
  - FR: Il ne peut pas y avoir plus de {most} sorties.
  - [ ] OK    Fix: 

- **`written`**
  - EN: {count} outputs written. Undo on the Outputs tab takes them back.
  - FR: {count} sorties écrites. Annuler, dans l'onglet Outputs, les rétablit.
  - [ ] OK    Fix: 

## `updateBanner`

- **`available`**
  - EN: WFS-DIY v{version} is available!
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.buttons`

- **`gettingStartedHelp`**
  - EN: Help cards guiding you through the first parameters to adjust when starting a new project
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

## `wizard.steps`

- **`audioDevice.description`**
  - EN: Select your audio driver and device, set the sample rate and buffer size. Check the patch routing and test your outputs. Close this window when done.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioDevice.title`**
  - EN: Configure the Audio Interface
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.description`**
  - EN: Click the button above or press Next to open the Audio Interface window.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`audioInterface.title`**
  - EN: Open the Audio Interface
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.description`**
  - EN: Use the array presets and geometry tools to calculate speaker positions for your arrays. Close this window when done.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`configureOutputs.title`**
  - EN: Configure Output Positions
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.description`**
  - EN: Click an input on the map to select it, or lasso several to move them together. Drag to position your sources. Zoom with the mouse wheel or pinch gesture, pan with right-drag or two-finger drag. Add inputs, group them into clusters, and shape your sound field. You can also control positions with a keyboard, SpaceMouse, or other external controllers. Have fun!
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`exploreInputs.title`**
  - EN: Start Creating!
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.description`**
  - EN: How many audio sources will you be spatializing? Set Mono Inputs for single sources such as voices and instruments, and Stereo Inputs for stereo feeds such as playback, keyboards or submixes. A stereo input keeps one channel number and takes two hardware inputs, L and R.\nBenefits: the pair moves, joins clusters and is recalled as one source, and it plays as two sources spread by its Width, so the stereo image stays wide across the array.\nLimits: the image between the two sides holds best near the middle of the audience; listeners off to one side mostly hear the nearer side. The whole mix moves together, Floor Reflections, Live Source Tamer, Gradient Maps and Sampler do not apply, and 8 pairs is the maximum. When a source must be placed precisely, use mono stems.\nCPU load: each stereo input is rendered as 6 sources (the total appears next to the stereo count), so estimate about the load of 6 mono inputs for each one.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`inputChannels.title`**
  - EN: Set Mono and Stereo Inputs
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.description`**
  - EN: The origin is the reference point for all coordinates. Use the preset buttons or enter custom values. 'Front' places it at the audience edge.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`originPoint.title`**
  - EN: Set the Origin Point
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.description`**
  - EN: Set the number of output channels to match your speaker array.\nEach output corresponds to one physical speaker.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`outputChannels.title`**
  - EN: Set Output Channels
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.description`**
  - EN: Choose a folder to store your WFS project files. This will hold configurations, snapshots, IR files, and samples. Click the button to open the folder selector.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`projectFolder.title`**
  - EN: Select a Project Folder
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.description`**
  - EN: Reverb channels add room simulation. Set to 0 if you don't need reverb.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`reverbChannels.title`**
  - EN: Set Reverb Channels
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.description`**
  - EN: Set the shape and dimensions of your performance space. Choose box, cylinder, or dome, then enter the size in meters.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`stageConfig.title`**
  - EN: Define the Stage
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.description`**
  - EN: You're all set! Long-press the Processing button to start the WFS engine. You can also start the Binaural Renderer for headphone monitoring.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`startProcessing.title`**
  - EN: Start the WFS Engine
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.description`**
  - EN: Click the Wizard of OutZ button or press Next to open the output array helper.
  - FR: (missing — falls back to English)
  - [ ] OK    Fix: 

- **`wizardOfOutZ.title`**
  - EN: Position Your Outputs
  - FR: (missing — falls back to English)
  - [ ] OK    Fix:
