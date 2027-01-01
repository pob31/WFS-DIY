"""WFS-DIY configuration for the MCP tool generator core.

Pure data, no imports: every table the app-agnostic generator core
(spatcore/tools/codegen/generate_mcp_tools.py) needs to turn the
Documentation/WFS-UI_*.csv files into Source/Network/MCP/generated_tools.json
and generated_groups.json. Installed by the thin entry-point wrapper
tools/generate_mcp_tools.py via `core.configure(this_module)`.

Everything in this file is WFS-DIY vocabulary/policy (spatcore Phase 4d
split, see docs/architecture/core-boundary-proposal-control.md §2.1);
the mechanism lives core-side and defines none of these names.
"""

# CSV file -> tool namespace prefix used in tool names and group_keys.
CSV_NAMESPACE = {
    "WFS-UI_input.csv":      "input",
    "WFS-UI_output.csv":     "output",
    "WFS-UI_reverb.csv":     "reverb",
    "WFS-UI_clusters.csv":   "cluster",
    "WFS-UI_network.csv":    "network",
    "WFS-UI_config.csv":     "system",
    "WFS-UI_audioPatch.csv": "audio",
    "WFS-UI_effects.csv":    "effect",
}

# OSC-path convention for the 12-column CSVs that don't carry an explicit path.
# None: the app takes no /wfs/config/<variable> or /wfs/network/<variable>, and
# an assistant that was given one wrote cues that did nothing. A parameter
# without a path in its table has no OSC address (osc_paths_check.py sends
# every address there is and reads what the app refuses).
OSC_PATH_CONVENTION = {}

# Variable-prefix stripping per CSV (longest match wins).
VARIABLE_PREFIXES = {
    "WFS-UI_input.csv":   ["input"],
    "WFS-UI_output.csv":  ["output"],
    "WFS-UI_reverb.csv":  ["reverb"],
    "WFS-UI_clusters.csv": ["cluster"],
    "WFS-UI_network.csv":  ["network", "tracking", "admCart", "admPolar",
                            "admOsc", "findDevice"],
    "WFS-UI_config.csv":   [],  # variable names are PascalCase here
    "WFS-UI_audioPatch.csv": ["sampler"],
    # Longest first: effectsGlobal* and effectsMapVisible must not be cut at
    # "effect" (that leaves "sMapVisible").
    "WFS-UI_effects.csv":    ["effectsGlobal", "effects", "effect"],
}

# Common abbreviations expanded for human-readable tool names.
# Order matters: longer abbreviations first to avoid sub-matches.
ABBREVIATIONS = [
    ("HFdamping",   "hf_damping"),
    ("HFshelf",     "hf_shelf"),
    ("LFOactive",   "lfo_active"),
    ("LFOperiod",   "lfo_period"),
    ("LFOphase",    "lfo_phase"),
    ("LFOshape",    "lfo_shape"),
    ("LFOrate",     "lfo_rate"),
    ("LFOamplitude", "lfo_amplitude"),
    ("LFOgyrophone", "lfo_gyrophone"),
    ("LSenable",    "live_source_enable"),
    ("LSactive",    "live_source_active"),
    ("LSradius",    "live_source_radius"),
    ("LSshape",     "live_source_shape"),
    ("LSattenuation", "live_source_attenuation"),
    ("LSpeak",      "live_source_peak"),
    ("LSslow",      "live_source_slow"),
    ("LSatten",     "live_source_atten"),
    ("FRactive",    "floor_reflections_active"),
    ("FRattenuation", "floor_reflections_attenuation"),
    ("FRlowCut",    "floor_reflections_low_cut"),
    ("FRhighShelf", "floor_reflections_high_shelf"),
    ("FRdiffusion", "floor_reflections_diffusion"),
    ("FRenable",    "floor_reflections_enable"),
    ("EQfreq",      "eq_frequency"),
    ("EQshape",     "eq_shape"),
    ("EQgain",      "eq_gain"),
    ("EQq",         "eq_q"),
    ("EQslope",     "eq_slope"),
    ("EQenable",    "eq_enable"),
    ("EQenabled",   "eq_enabled"),
    ("eqShape",     "eq_shape"),
    ("eqFrequency", "eq_frequency"),
    ("eqGain",      "eq_gain"),
    ("eqQ",         "eq_q"),
    ("eqSlope",     "eq_slope"),
    ("EQ",          "eq"),
    ("LFO",         "lfo"),
    ("LS",          "live_source"),
    ("FR",          "floor_reflections"),
    ("HF",          "hf"),
    ("Hparallax",   "h_parallax"),
    ("Vparallax",   "v_parallax"),
    ("OSC",         "osc"),
    ("admCart",     "adm_cart"),
    ("admPolar",    "adm_polar"),
    ("admOsc",      "adm_osc"),
    ("RT60",        "rt60"),
    ("SDN",         "sdn"),
    ("FDN",         "fdn"),
    ("IR",          "ir"),
    ("AutomOtion",  "automotion"),
    ("MQTT",        "mqtt"),
    ("PSN",         "psn"),
    ("RTTrP",       "rttrp"),
    ("UDP",         "udp"),
    ("TCP",         "tcp"),
    ("UI",          "ui"),
    ("ID",          "id"),
    ("XY",          "xy"),
    ("XYZ",         "xyz"),
    ("3D",          "3d"),
    ("3d",          "3d"),
    ("Rsph",        "r_spherical"),
    ("Phi",         "phi"),
    ("Theta",       "theta"),
    ("DSP",         "dsp"),
    ("ERProfile",   "er_profile"),
    ("ERLevel",     "er_level"),
    ("RT60LowMult", "rt60_low_mult"),
    ("RT60HighMult", "rt60_high_mult"),
]

# Common word fragments to expand once the snake_case form is built.
WORD_EXPANSIONS = {
    "atten":  "attenuation",
    "freq":   "frequency",
    "param":  "parameter",
    "config": "configuration",
}

# Tier heuristics (defaults; the CSV `Tier` column and the override file
# take precedence).
# IMPORTANT: matched via word-boundary regex against `variable + label` (not
# substring). "preset" used to mis-match "reset" and tag clusterLFOPresetName
# as tier-3; "reset" is also dropped from the list because the only variables
# with `Reset` in their name (inputOtomoReset, the ad-hoc one above) are
# threshold settings, not destructive operations. If a true factory-reset
# tool ever lands, give it an explicit override in tool_tier_overrides.json.
TIER_KEYWORDS_3 = ["delete", "clear", "remove", "channels",
                   "sampleRate", "runDSP", "reconfigure"]
TIER_KEYWORDS_2 = ["master", "solo", "muteAll", "testTone", "store", "load",
                   "import", "export", "snapshot"]

# Wide attenuation/dB ranges → tier 2 (sudden loud output risk). Applied by
# the heuristic when neither keyword table matched: numeric rows whose
# min→max span is at least `min_span` AND whose name mentions one of the
# `keywords` escalate to `tier`.
TIER_RANGE_RISK = {
    "min_span": 40,
    "keywords": ["attenuation", "level", "atten"],
    "tier": 2,
}

# Domain heuristics. Each tool gets a list of domain tags so AI agents
# can decide whether a write is meaningful for a given goal:
#
#   wfs_synthesis      changes what comes out of the WFS speakers
#   reverb             changes the reverb engine's output
#   binaural           changes the binaural-monitoring render only
#   adm_osc            changes how incoming ADM-OSC data is mapped
#   floor_reflections  affects the FR (Hackoustics) signal
#   live_source        affects the live-source feedback tamer
#   tracking           affects external tracking ingest
#   routing            patching, mutes, sends, channel assignment
#   network            transport / target / port settings
#   visualisation_only on-screen markers, locks — no audio effect
#   metadata           names, themes, language, file paths
#
# Resolution order (first match wins per row):
#   1. Variable-name override (DOMAIN_VARIABLE_OVERRIDES)
#   2. Section keyword in CSV's Section column (DOMAIN_BY_SECTION_KEYWORD)
#   3. Per-CSV default (DOMAIN_DEFAULT_BY_CSV)
#
# Sections embedded inside per-channel tabs (e.g. "Map" rows in input.csv
# that toggle visibility) are caught by Step 1; the rest gets the
# audio-affecting default for the channel kind.

DOMAIN_VARIABLE_OVERRIDES = {
    # Map-display toggles — visualisation only, no audio impact.
    "inputMapLocked":         ["visualisation_only"],
    "inputMapVisible":        ["visualisation_only"],
    "outputMapVisible":       ["visualisation_only"],
    "outputArrayMapVisible":  ["visualisation_only"],
    "reverbsMapVisible":      ["visualisation_only"],

    # Names — metadata.
    "showName":               ["metadata"],
    "inputName":              ["metadata"],
    "outputName":             ["metadata"],
    "reverbName":             ["metadata"],
    "samplerSetName":         ["metadata"],
    "clusterName":            ["metadata"],
    "clusterLfoPresetName":   ["metadata"],

    # Channel counts — wfs_synthesis (changes the speaker array shape)
    # and routing (changes patch matrix availability).
    "inputChannels":          ["wfs_synthesis", "routing"],
    "outputChannels":         ["wfs_synthesis", "routing"],
    "reverbChannels":         ["reverb", "routing"],
    "effectChannels":         ["effects", "routing"],

    # Effects channels: names, the map toggle and the routing rows.
    "effectName":             ["metadata"],
    "effectsMapVisible":      ["visualisation_only"],
    "effectMutes":            ["effects", "routing"],
    "effectMuteMacro":        ["effects", "routing"],
    "effectMuteReverbSends":  ["effects", "routing"],

    # Cluster reference / plane selectors — wfs_synthesis (transforms
    # apply through these).
    "clusterReferenceMode":   ["wfs_synthesis"],
    "clusterPlane":           ["wfs_synthesis"],
}

# (csv_namespace, section_substring_lowercase) -> domains.
# Section is matched substring-style against row.section.lower().
DOMAIN_BY_SECTION_KEYWORD = [
    # config.csv
    ("system", "stage",            ["wfs_synthesis"]),
    ("system", "master",           ["wfs_synthesis"]),
    ("system", "binaural",         ["binaural"]),
    ("system", "controllers",      ["routing"]),
    ("system", "ui",               ["metadata"]),
    ("system", "files",            ["metadata"]),
    ("system", "diagnostics",      ["metadata"]),
    ("system", "show",             ["metadata"]),
    ("system", "i/o",              ["wfs_synthesis", "routing"]),
    ("system", "wfs processor",    ["wfs_synthesis"]),

    # network.csv
    ("network", "adm-osc",         ["adm_osc"]),
    ("network", "tracking",        ["tracking"]),
    ("network", "find my remote",  ["network"]),
    ("network", "network",         ["network"]),
    ("network", "osc",             ["network"]),
    ("network", "connections",     ["network"]),

    # input.csv embedded sub-sections
    ("input", "gradient",          ["wfs_synthesis"]),       # before "map", which its section also has
    ("input", "map",               ["visualisation_only"]),
    ("input", "live source",       ["live_source"]),
    ("input", "floor reflections", ["floor_reflections"]),
    ("input", "tracking",          ["tracking"]),
    ("input", "mutes",             ["routing"]),
    ("input", "sampler",           ["wfs_synthesis", "routing"]),

    # output.csv embedded sub-sections
    ("output", "map",              ["visualisation_only"]),
    ("output", "options",          ["wfs_synthesis"]),

    # reverb.csv: every section is reverb-related
    ("reverb", "",                 ["reverb"]),

    # cluster.csv: transforms move sources, so wfs_synthesis
    ("cluster", "",                ["wfs_synthesis"]),

    # audio.csv: patching / test signals
    ("audio", "",                  ["routing"]),

    # effects.csv: every section changes what the effect returns render
    ("effect", "",                 ["effects"]),
]

# Per-CSV fallback when no section keyword matches.
DOMAIN_DEFAULT_BY_CSV = {
    "WFS-UI_input.csv":      ["wfs_synthesis"],
    "WFS-UI_output.csv":     ["wfs_synthesis"],
    "WFS-UI_reverb.csv":     ["reverb"],
    "WFS-UI_clusters.csv":   ["wfs_synthesis"],
    "WFS-UI_network.csv":    ["network"],
    "WFS-UI_config.csv":     ["metadata"],
    "WFS-UI_audioPatch.csv": ["routing"],
    "WFS-UI_effects.csv":    ["effects"],
}

# UI-control vocabulary that disqualifies a row from becoming a tool.
NON_PARAMETER_UI = {
    "Display label", "Read-only label", "Read-only labels (X / Y / Z)",
    "Display label (X / Y / Z)", "Visual indicator (live)",
    "Visual indicator", "Tab selector", "Window", "Internal state",
    "Internal state (atomic)", "Display label", "Mouse gesture",
    "Mouse / touch gesture", "Keyboard", "Scrollbar (16 px)",
    "2D grid (scrollable)", "interactive display", "6x6 cell grid",
    "Generator (DSP)", "meter", "SVG drawable", "Help card button",
    "(internal)", "interactive display", "(no editor)", "Read-only progress dial",
    "Help button", "Mouse / touch", "Mouse",
    "Band toggle",  # UI affordance for the EQ-band on/off shared paramId
    "interactive display",
    "Read-only progress dial",
    "Mouse / touch", "Mouse",
}

# Variables that are purely display / non-persisted UI affordances.
NON_PARAMETER_VARIABLES_PREFIXES = (
    "JoystickXY", "JoystickZ",
)

# Per-CSV channel-id argument: (arg_name, min, max, schema description).
CHANNEL_ID_RANGE = {
    "WFS-UI_input.csv":   ("input_id", 1, 64,
                           "Permanent input channel number (1-based). Must be a "
                           "LIVE channel: the list may have gaps after deletions, "
                           "so a number within 1..64 can still be rejected."),
    "WFS-UI_output.csv":  ("output_id", 1, 128,
                           "Permanent output channel number (1-based). Must be a "
                           "LIVE output: the list may have gaps after deletions."),
    "WFS-UI_reverb.csv":  ("reverb_id", 1, 32,
                           "Reverb channel number (1-based)."),
    "WFS-UI_clusters.csv": ("cluster_id", 1, 10,
                            "Clusters channel number (1-based)."),
    "WFS-UI_effects.csv": ("effect_id", 1, 32,
                           "Permanent effects channel number (1-based; the list may have "
                           "gaps after deletions). Must be a LIVE effect: "
                           "session_get_state lists them."),
}

# Placeholder marking per-band rows in the Variable cell, and the schema
# argument the generator exposes for them.
BAND_PLACEHOLDER = "<band>"
BAND_ARG = {
    "name": "band",
    "min": 1,
    "max": 6,
    "description": "EQ band number (1-6).",
}

# Numeric-suffix families whose sub-index arg gets a semantic name/range
# instead of the generic `index`. Matched on csv_file + lowercase stem
# suffix (first hit wins): the inputArrayAtten1..10 family exposes
# `array` 1-10 (output array number).
FAMILY_ARG_RULES = [
    {
        "csv_file": "WFS-UI_input.csv",
        "stem_suffix": "atten",
        "name": "array",
        "min": 1,
        "max": 10,
        "description": "Output array number (1-10).",
    },
    {
        "csv_file": "WFS-UI_effects.csv",
        "stem_suffix": "atten",
        "name": "array",
        "min": 1,
        "max": 10,
        "description": "Output array number (1-10).",
    },
]

# Rows in non-per-channel CSVs that carry a grid-cell selector argument
# (the sampler's 6x6 grid). Matched on csv_file + Label substring.
CELL_INDEX_RULES = [
    {
        "csv_file": "WFS-UI_audioPatch.csv",
        "label_substring": "Cell",
        "name": "cell_id",
        "min": 0,
        "max": 35,
        "description": "Sampler cell index (0-35, 6x6 grid).",
    },
]


# Extra index arguments for parameters that live deeper in the tree than a
# channel index can address. One <Input> owns 3 gradient-map layers, and each
# layer owns a list of shapes; without these the generated tool names a
# parameter it has no way to point at, which is how these families ended up
# writing nowhere at all while reporting success.
#
# Matched on csv_file + an explicit `variables` list rather than a prefix,
# because the sets are small, stable, and full of near-misses: gmLayer0Enabled
# carries its layer in the NAME and must not take an argument, while
# gmLayerBlack must.
SUB_INDEX_RULES = [
    # --- Gradient map: per-layer properties (3 layers, fixed) --------------
    {
        "csv_file": "WFS-UI_input.csv",
        "variables": ["gmLayerBlack", "gmLayerCurve", "gmLayerWhite"],
        "args": [
            {"name": "layer", "min": 0, "max": 2,
             "description": "Gradient-map layer index (0-2)."},
        ],
    },
    # --- Gradient map: per-shape properties (layer + shape) ----------------
    # Shapes are created by the operator in the gradient-map editor; a fresh
    # layer has none, and the index is the shape's position within its layer.
    {
        "csv_file": "WFS-UI_input.csv",
        "variables": [
            "gmShapeType", "gmShapePosX", "gmShapePosY", "gmShapeRotation",
            "gmShapeScaleX", "gmShapeScaleY", "gmShapeFillType",
            "gmShapeFillValue", "gmShapeBlur",
        ],
        "args": [
            {"name": "layer", "min": 0, "max": 2,
             "description": "Gradient-map layer index (0-2)."},
            {"name": "shape", "min": 0, "max": 63,
             "description": "Shape index within the layer (0-based, in draw "
                            "order). A layer starts with no shapes; they are "
                            "created in the gradient-map editor."},
        ],
    },
    # --- ADM-OSC: Cartesian mapping + axis ---------------------------------
    # Four Cartesian mappings, each with three axes. The CSV enumerates all 96
    # combinations as separate rows; the generator collapses them to one tool per
    # Variable, so the instance has to come back as arguments.
    {
        "csv_file": "WFS-UI_network.csv",
        "variables": [
            "admCartAxisSwap", "admCartSignFlip", "admCartCenterOffset",
            "admCartBreakpoint", "admCartPosInnerWidth", "admCartPosOuterWidth",
            "admCartNegInnerWidth", "admCartNegOuterWidth",
        ],
        "args": [
            {"name": "mapping", "min": 0, "max": 3,
             "description": "ADM Cartesian mapping index (0-3). An input selects "
                            "one through inputAdmMapping, where 0-3 are the "
                            "Cartesian mappings and 4-7 the Polar ones."},
            {"name": "axis", "min": 0, "max": 2,
             "description": "Which axis of that mapping: 0=X, 1=Y, 2=Z."},
        ],
    },
    # --- ADM-OSC: Polar mapping (no axis; these sit on the mapping) ---------
    {
        "csv_file": "WFS-UI_network.csv",
        "variables": [
            "admPolarAzimuthOffset", "admPolarAzimuthFlip", "admPolarElevationFlip",
            "admPolarDistBreakpoint", "admPolarDistCenter", "admPolarDistInner",
            "admPolarDistOuter", "admPolarDistMin",
        ],
        "args": [
            {"name": "mapping", "min": 0, "max": 3,
             "description": "ADM Polar mapping index (0-3). An input selects one "
                            "through inputAdmMapping, where 4-7 are the Polar "
                            "mappings - subtract 4 for this argument."},
        ],
    },
    # --- Sampler: per-cell properties (6x6 grid, fixed at 36) --------------
    {
        "csv_file": "WFS-UI_input.csv",
        "variables": [
            "samplerCellName", "samplerCellFile", "samplerCellInTime",
            "samplerCellOutTime", "samplerCellOffsetX", "samplerCellOffsetY",
            "samplerCellOffsetZ", "samplerCellAttenuation",
        ],
        "args": [
            {"name": "cell_id", "min": 0, "max": 35,
             "description": "Sampler cell index (0-35, the 6x6 grid read in "
                            "rows). Cells always exist; they are never added or "
                            "removed."},
        ],
    },
    # --- Sampler: per-set properties (created by the operator; may be none) --
    {
        "csv_file": "WFS-UI_input.csv",
        "variables": [
            "samplerSetName", "samplerSetPlayMode", "samplerSetLevel",
            "samplerSetPosX", "samplerSetPosY", "samplerSetPosZ",
            "samplerSetPressLevelEnabled", "samplerSetPressLevelDir",
            "samplerSetPressLevelCurve", "samplerSetPressZEnabled",
            "samplerSetPressZDir", "samplerSetPressZCurve",
            "samplerSetPressHFEnabled", "samplerSetPressHFDir",
            "samplerSetPressHFCurve", "samplerSetPressXYEnabled",
            "samplerSetPressXYScale",
        ],
        "args": [
            {"name": "set_id", "min": 1, "max": 16,
             "description": "Sampler set number (1-16, in the order the sets "
                            "appear) - the same numbering as the Sampler tab "
                            "dropdown, the OSC samplerSet address and QLab cues. "
                            "An input starts with NO sets - they are created in "
                            "the Sampler tab - so this fails until one exists."},
        ],
    },
    # --- Network targets: 6 slots, each a <Target> child of <Network> -------
    {
        "csv_file": "WFS-UI_network.csv",
        "variables": [
            "networkTSname", "networkTSip", "networkTSport", "networkTSProtocol",
            "networkTSdataMode", "networkTSrxEnable", "networkTStxEnable",
            "networkTSqlabPatch",
        ],
        "args": [
            {"name": "target_id", "min": 1, "max": 6,
             "description": "Network target slot (1-6), as numbered in the "
                            "Network tab."},
        ],
    },
    # --- Effects: the two EQ and the two dynamics modules ------------------
    # A chain holds two of each (eq1/eq2, dyn1/dyn2) carrying the SAME property
    # names, so the instance has to come in as an argument. Never call the band
    # argument `band`: the loader reads that name as the OUTPUT EQ.
    {
        "csv_file": "WFS-UI_effects.csv",
        "variables": [
            "effectEQBypass",
            "effectDynBypass", "effectDynDetector", "effectDynLookahead",
            "effectDynMakeup", "effectDynAutoMakeup",
            "effectDynCompOn", "effectDynCompThreshold", "effectDynCompRatio",
            "effectDynCompKnee", "effectDynCompAttack", "effectDynCompRelease",
            "effectDynCompDetectorDelay", "effectDynCompScLoCut", "effectDynCompScHiCut",
            "effectDynExpOn", "effectDynExpThreshold", "effectDynExpRatio",
            "effectDynExpAttack", "effectDynExpRelease", "effectDynExpRange",
            "effectDynExpHold", "effectDynExpScLoCut", "effectDynExpScHiCut",
        ],
        "args": [
            {"name": "instance", "min": 1, "max": 2,
             "description": "Which of the chain's two modules of this kind: 1 "
                            "(eq1 / dyn1) or 2 (eq2 / dyn2)."},
        ],
    },
    {
        "csv_file": "WFS-UI_effects.csv",
        "variables": ["effectEQshape", "effectEQfreq", "effectEQgain",
                      "effectEQq", "effectEQslope"],
        "args": [
            {"name": "instance", "min": 1, "max": 2,
             "description": "Which of the chain's two EQ modules: 1 (eq1) or 2 (eq2)."},
            {"name": "effect_band", "min": 1, "max": 6,
             "description": "EQ band number (1-6)."},
        ],
    },
    {
        "csv_file": "WFS-UI_effects.csv",
        "variables": ["effectDelayTapTime", "effectDelayTapLevel"],
        "args": [
            {"name": "tap", "min": 1, "max": 8,
             "description": "Delay tap number (1-8). Only the first effectDelayTaps "
                            "taps sound."},
        ],
    },
]

# Rows that sit in a per-channel CSV for editorial reasons but describe ONE
# global value. reverbsMapVisible is a Header-section display toggle stored on
# Config/Master; being in WFS-UI_reverb.csv earned it a reverb_id argument that
# the write then ignores, so a caller had to pass an index that meant nothing.
GLOBAL_ROWS_IN_CHANNEL_CSVS = [
    {
        "csv_file": "WFS-UI_reverb.csv",
        # And the engine's own settings: one algorithm, compressor, EQ, expander
        # and wet level for every node. Asked for "reverb 3", an assistant
        # changed them for all, and said it had changed one.
        "variables": [
            "reverbsMapVisible",
            "reverbPreCompBypass",
            "reverbPreCompThreshold",
            "reverbPreCompRatio",
            "reverbPreCompAttack",
            "reverbPreCompRelease",
            "reverbAlgoType",
            "reverbRT60",
            "reverbRT60LowMult",
            "reverbRT60HighMult",
            "reverbCrossoverLow",
            "reverbCrossoverHigh",
            "reverbDiffusion",
            "reverbSDNscale",
            "reverbFDNsize",
            "reverbIRfile",
            "reverbIRtrim",
            "reverbIRlength",
            "reverbPerNodeIR",
            "reverbWetLevel",
            "reverbPostEQenable",
            "reverbPostEQshape<band>",
            "reverbPostEQfreq<band>",
            "reverbPostEQgain<band>",
            "reverbPostEQq<band>",
            "reverbPostEQslope<band>",
            "reverbPostExpBypass",
            "reverbPostExpThreshold",
            "reverbPostExpRatio",
            "reverbPostExpAttack",
            "reverbPostExpRelease",
        ],
    },
    # The Effects tab's header toggle, the I/O count and the nine Settings
    # globals sit in the effects CSV but are one value each, on <Config>.
    {
        "csv_file": "WFS-UI_effects.csv",
        "variables": [
            "effectsMapVisible", "effectChannels",
            "effectsGlobalLinkNames", "effectsGlobalLinkMode",
            "effectsGlobalFxFeedGeometric", "effectsGlobalWorkerThreads",
            "effectsGlobalReturnCushion", "effectsGlobalLoopGuard",
            "effectsGlobalLoopGuardCeiling", "effectsGlobalMaxDelaySeconds",
            "effectsGlobalFeedGpuDevice",
        ],
    },
]

# Ramping is an OSC capability. The CSV's OSC-optional-value column describes
# what the OSC ADDRESS accepts, and the generator used to copy that promise onto
# the MCP tool - 44 of them advertised `transition_seconds` and documented
# "smooth interpolation", while the MCP dispatch has no ramper at all and jumped
# instantly. MCP round-trips are not timed tightly enough for a fade to mean
# much anyway, so the honest answer is not to offer one.
EMIT_TRANSITION_SECONDS = False

# Coordinate-system suffixes stripped from Section before computing
# group_key / tool names ("Position (Cylindrical)" -> "Position").
COORDINATE_SECTION_SUFFIXES = ("Cylindrical", "Spherical", "Cartesian")

# Hint appended to every per-channel tool description so AI clients fetch
# state before guessing channel ranges.
PER_CHANNEL_HINT = (
    "Use `session_get_state()` first if unsure which channels exist."
)

# Input CSVs in consumption order (also the hash order), and the default
# CLI paths (relative to the repo root, where the generator is run from).
CSV_FILES_ORDER = [
    "WFS-UI_config.csv",
    "WFS-UI_input.csv",
    "WFS-UI_output.csv",
    "WFS-UI_reverb.csv",
    "WFS-UI_clusters.csv",
    "WFS-UI_network.csv",
    "WFS-UI_audioPatch.csv",
    "WFS-UI_effects.csv",   # last: keeps the hash order of the others
]

DEFAULT_CSV_DIR = "Documentation"
DEFAULT_OVERRIDES_TIER = "tools/mcp/tool_tier_overrides.json"
DEFAULT_OVERRIDES_IGNORE = "tools/mcp/tool_generation_ignores.json"
DEFAULT_OUTPUT = "Source/Network/MCP/generated_tools.json"
DEFAULT_GROUPS_OUTPUT = "Source/Network/MCP/generated_groups.json"
