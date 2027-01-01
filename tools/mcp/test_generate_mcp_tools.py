"""Tests for tools/generate_mcp_tools.py.

Run from the repo root with:

    python -m pytest tools/mcp/

The golden tests verify the structural shape of representative output
records (the patterns from `Documentation/MCP/specs/GENERATION_SCRIPT_SPEC.md`
§ Appendix). Description text is checked for keywords rather than full
byte-equality, since the generator's description-builder follows the spec's
rule of "hover help + unit + transition note + per-channel hint" rather than
the spec's hand-crafted appendix prose.
"""

from __future__ import annotations

import io
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parents[2]
GENERATOR = REPO_ROOT / "tools" / "generate_mcp_tools.py"

# Make the generator importable for unit testing.
sys.path.insert(0, str(GENERATOR.parent))
import generate_mcp_tools as g  # type: ignore  # noqa: E402


# ----------------------------------------------------------------- helpers

def make_row(csv_file: str, **kwargs) -> g.CSVRow:
    """Construct a CSVRow with default empty fields, overriding with kwargs."""
    return g.CSVRow(csv_file=csv_file, **kwargs)


def run_process(row: g.CSVRow, *,
                 ignore_map: dict[str, str] | None = None,
                 tier_overrides: dict[str, int] | None = None) -> dict:
    """Run process_row and return the tool record (or fail)."""
    warnings: list[dict] = []
    tool, _nudge, ignored = g.process_row(
        row,
        ignore_map=ignore_map or {},
        tier_overrides=tier_overrides or {},
        warnings=warnings,
    )
    if ignored:
        pytest.fail(f"unexpectedly ignored: {ignored}")
    if tool is None:
        pytest.fail("process_row returned None tool")
    return tool


# ----------------------------------------------------------------- golden A

def test_goldenA_input_attenuation():
    """Plain float per-channel parameter."""
    row = make_row(
        "WFS-UI_input.csv",
        section="Attenuation",
        label="Attenuation",
        variable="inputAttenuation",
        ui="H Slider",
        type="FLOAT",
        min="-92.0",
        max="0.0",
        default="0.0",
        formula="20*log10(...)",
        unit="dB",
        osc_path="/wfs/input/attenuation",
        osc_inc_dec="y",
        hover="Input Channel Attenuation.",
    )
    tool = run_process(
        row,
        tier_overrides={"inputAttenuation": 2},
    )
    assert tool["name"] == "input_set_attenuation"
    assert tool["tier"] == 2
    assert tool["internal_osc_path"] == "/wfs/input/attenuation"
    assert tool["internal_variable"] == "inputAttenuation"
    assert tool["csv_section"] == "Attenuation"
    assert tool["group_key"] == "input_attenuation"
    assert tool["supports_relative"] is True
    assert tool["relative_tool_name"] == "input_nudge_attenuation"
    props = tool["parameters"]["properties"]
    assert props["input_id"]["minimum"] == 1
    assert props["input_id"]["maximum"] == 64
    assert props["value"]["type"] == "number"
    assert props["value"]["minimum"] == -92.0
    assert props["value"]["maximum"] == 0.0
    assert tool["parameters"]["required"] == ["input_id", "value"]


# ----------------------------------------------------------------- golden B

def test_goldenB_output_eq_freq():
    """Per-channel + per-band parameter using <band> placeholder."""
    row = make_row(
        "WFS-UI_output.csv",
        section="EQ",
        label="EQ Frequency",
        variable="outputEQfreq<band>",
        ui="H slider",
        type="INT",
        min="20",
        max="20000",
        default="80 / 250 / 1000 / 4000 / 8000 / 12000",
        formula="20*pow(10,3*x)",
        unit="Hz",
        notes="For each of 6 EQ bands.",
        osc_path="/wfs/output/Eqfreq <ID> <band> <value>",
    )
    tool = run_process(row)
    assert tool["name"] == "output_eq_set_frequency"
    assert tool["tier"] == 1
    assert tool["internal_osc_path"] == "/wfs/output/Eqfreq"
    # The <band> placeholder is stripped from internal_variable so the C++
    # dispatcher sees the prefix only.
    assert tool["internal_variable"] == "outputEQfreq"
    assert tool["csv_section"] == "EQ"
    assert tool["group_key"] == "output_eq"
    assert tool["supports_relative"] is False
    props = tool["parameters"]["properties"]
    assert "output_id" in props
    assert "band" in props
    assert props["band"]["minimum"] == 1
    assert props["band"]["maximum"] == 6
    assert props["value"]["type"] == "integer"
    assert props["value"]["minimum"] == 20
    assert props["value"]["maximum"] == 20000


# ----------------------------------------------------------------- golden C

def test_goldenC_input_array_attenuation():
    """Sub-indexed array-family parameter (numeric suffix in Variable)."""
    row = make_row(
        "WFS-UI_input.csv",
        section="Array Attenuation",
        label="Array 1 Attenuation",
        variable="inputArrayAtten1",
        ui="Dial",
        type="FLOAT",
        min="-60.0",
        max="0.0",
        default="0.0",
        unit="dB",
        notes="Dimmed if no outputs assigned to Array 1",
        osc_path="/wfs/input/arrayAtten1 <ID> <value>",
    )
    tool = run_process(
        row,
        tier_overrides={"inputArrayAtten*": 2},
    )
    assert tool["name"] == "input_set_array_attenuation"
    assert tool["tier"] == 2
    # The path becomes a template form because the family parameterizes the
    # trailing digit.
    assert tool["internal_osc_path_template"] == "/wfs/input/arrayAtten{array}"
    assert tool["internal_variable_template"] == "inputArrayAtten{array}"
    assert tool["csv_section"] == "Array Attenuation"
    assert tool["group_key"] == "input_array_attenuation"
    props = tool["parameters"]["properties"]
    assert "input_id" in props
    assert "array" in props
    assert props["array"]["minimum"] == 1
    assert props["array"]["maximum"] == 10


def test_goldenC_dedup_array_family():
    """Only the first member of a numeric-suffix family produces a tool."""
    row1 = make_row(
        "WFS-UI_input.csv",
        section="Array Attenuation",
        label="Array 1 Attenuation",
        variable="inputArrayAtten1",
        type="FLOAT", min="-60.0", max="0.0",
        osc_path="/wfs/input/arrayAtten1 <ID> <value>",
    )
    row5 = make_row(
        "WFS-UI_input.csv",
        section="Array Attenuation",
        label="Array 5 Attenuation",
        variable="inputArrayAtten5",
        type="FLOAT", min="-60.0", max="0.0",
        osc_path="/wfs/input/arrayAtten5 <ID> <value>",
    )
    warnings: list[dict] = []
    t1, _, _ = g.process_row(row1, {}, {}, warnings)
    t5, _, _ = g.process_row(row5, {}, {}, warnings)
    assert t1 is not None
    assert t5 is None  # deduplicated; only `inputArrayAtten1` becomes a tool


# ----------------------------------------------------------------- golden D

def test_goldenD_output_eq_shape_enum():
    """Enum-typed parameter with non-sequential stored IDs."""
    row = make_row(
        "WFS-UI_output.csv",
        section="EQ",
        label="EQ Shape",
        variable="outputEQshape<band>",
        ui="Drop down menu",
        type="INT",
        min="1",
        max="7",
        enum="Low Cut (1) ; Low Shelf (2) ; Peak/Notch (3) ; Band Pass (4) "
              "; High Shelf (5) ; High Cut (6) ; All Pass (7)",
        osc_path="/wfs/output/EQshape <ID> <band> <value>",
    )
    tool = run_process(row)
    assert tool["name"] == "output_eq_set_shape"
    assert tool["tier"] == 1
    enum_map = tool["enum_string_to_int"]
    # Non-sequential mapping per the spec.
    assert enum_map["BandPass"] == 4
    assert enum_map["HighShelf"] == 5
    assert enum_map["HighCut"] == 6
    assert enum_map["AllPass"] == 7
    props = tool["parameters"]["properties"]
    assert "shape" in props
    assert props["shape"]["type"] == "string"
    assert "BandPass" in props["shape"]["enum"]
    assert "AllPass" in props["shape"]["enum"]


def test_enum_ids_can_be_negative():
    """A menu whose first value is -1 (gyrophone: -1, 0, 1)."""
    row = make_row(
        "WFS-UI_input.csv",
        section="L.F.O", label="Gyrophone", variable="inputLFOgyrophone",
        ui="Drop down menu", type="INT", min="-1", max="1", default="0", tier="1",
        enum="Anti-Clockwise (-1) ; OFF (0) ; Clockwise (1)",
        osc_path="/wfs/input/LFOgyrophone",
    )
    tool = run_process(row)
    assert tool["enum_string_to_int"] == {"AntiClockwise": -1, "OFF": 0, "Clockwise": 1}
    value = [p for p in tool["parameters"]["properties"].values() if "enum" in p][0]
    assert value["default"] == "OFF"


@pytest.mark.parametrize("lo, hi", [("-1", "1"), ("1", "3"), ("0", "7")])
def test_labels_that_positions_cannot_number_are_refused(lo, hi):
    row = make_row(
        "WFS-UI_input.csv",
        section="L.F.O", label="Gyrophone", variable="inputLFOgyrophone",
        ui="Drop down menu", type="INT", min=lo, max=hi, tier="1",
        enum="Anti-Clockwise ; OFF ; Clockwise",
        osc_path="/wfs/input/LFOgyrophone",
    )
    with pytest.raises(ValueError, match="inputLFOgyrophone"):
        run_process(row)


# ----------------------------------------------------------------- golden E

def test_goldenE_network_protocol_12col_layout():
    """12-column-layout row (no Formula, no OSC path; path derived by convention)."""
    row = make_row(
        "WFS-UI_network.csv",
        section="Network",
        label="Target/Server Protocol",
        variable="networkTSProtocol",
        ui="drop down menu",
        type="INT",
        min="0",
        max="7",
        default="0",
        enum="DISABLED (0) ; OSC (1) ; Remote (2) ; ADM-OSC (3) ; QLab (7)",
        notes="For each target/server.",
        hover="Select the Protocol: DISABLED, OSC, REMOTE, or ADM-OSC.",
    )
    tool = run_process(row)
    # Variable is `networkTSProtocol` -> stripped to `TSProtocol` -> snake-cased.
    # Section "Network" -> namespace "network" (CSV namespace).
    # The exact tool-name shape depends on stripping rules; the contract is:
    # - starts with "network_" (CSV namespace),
    # - includes "protocol" somewhere in the action segment.
    assert tool["name"].startswith("network_")
    assert "protocol" in tool["name"]
    # The 12-column tables have no OSC path, and none is made up for them: the
    # app takes no /wfs/network/<variable>.
    assert tool["internal_osc_path"] == ""
    assert tool["csv_section"] == "Network"


def test_every_domain_that_can_be_asked_for_has_parameters():
    """mcp_describe_parameters offers a list of domains. One that no parameter has
    answers with an empty list, which reads as "the app has no such settings"."""
    header = (REPO_ROOT / "Source/Network/MCP/tools/DescribeParametersTool.h").read_text(encoding="utf-8")
    offered = set(re.findall(r'domainEnum\.add \("(\w+)"\)', header))
    tools = json.loads((REPO_ROOT / "Source/Network/MCP/generated_tools.json").read_text(encoding="utf-8"))["tools"]
    used = {d for t in tools for d in t["domains"]}
    assert offered and offered <= used, offered - used


def test_gradient_maps_are_not_only_for_the_eye():
    tools = json.loads((REPO_ROOT / "Source/Network/MCP/generated_tools.json").read_text(encoding="utf-8"))["tools"]
    gradient = [t for t in tools if t["csv_section"] == "Gradient Map"]
    assert gradient and all(t["domains"] == ["wfs_synthesis"] for t in gradient)


# ----------------------------------------------------------------- override / ignore

def test_override_takes_precedence_over_heuristic():
    row = make_row(
        "WFS-UI_input.csv",
        section="Position",
        label="Position X",
        variable="inputPositionX",
        type="FLOAT", min="-50.0", max="50.0",
        osc_path="/wfs/input/positionX",
        hover="Object Position in Width.",
    )
    # Heuristic alone would land on tier 1 for this row (narrow range, no
    # dangerous keywords). Override flips it to 3.
    tool = run_process(row, tier_overrides={"inputPositionX": 3})
    assert tool["tier"] == 3


def test_csv_tier_column_beats_override_and_heuristic():
    """The explicit CSV `Tier` column is the primary source: it wins over both
    the override file and the heuristic."""
    row = make_row(
        "WFS-UI_input.csv",
        section="Attenuation",
        label="Attenuation",
        variable="inputAttenuation",
        type="FLOAT", min="-92.0", max="0.0",
        tier="3",  # explicit CSV column
        osc_path="/wfs/input/attenuation",
        hover="Input Channel Attenuation.",
    )
    # Override says 2, wide-dB heuristic would say 2 as well — the column's 3 wins.
    tool = run_process(row, tier_overrides={"inputAttenuation": 2})
    assert tool["tier"] == 3


def test_blank_tier_falls_back_to_override():
    """A blank Tier cell falls back to the override file (no warning about the
    heuristic, since the override resolved it)."""
    row = make_row(
        "WFS-UI_input.csv",
        section="Position", label="Position X", variable="inputPositionX",
        type="FLOAT", min="-50.0", max="50.0", tier="",
        osc_path="/wfs/input/positionX", hover="Object Position in Width.",
    )
    warnings: list[dict] = []
    tool, _n, _i = g.process_row(row, {}, {"inputPositionX": 3}, warnings)
    assert tool["tier"] == 3
    assert not [w for w in warnings if "no explicit Tier" in w["message"]]


def test_blank_tier_falls_back_to_heuristic_and_warns():
    """A blank Tier cell with no override falls back to the heuristic AND emits
    a loud warning so unclassified params are visible, not silent."""
    row = make_row(
        "WFS-UI_input.csv",
        section="Position", label="Position X", variable="inputPositionX",
        type="FLOAT", min="-50.0", max="50.0", tier="",
        osc_path="/wfs/input/positionX", hover="Object Position in Width.",
    )
    warnings: list[dict] = []
    tool, _n, _i = g.process_row(row, {}, {}, warnings)
    assert tool["tier"] == 1  # narrow range, no keywords -> heuristic tier 1
    tier_warnings = [w for w in warnings if "no explicit Tier" in w["message"]]
    assert len(tier_warnings) == 1
    assert tier_warnings[0]["variable"] == "inputPositionX"


def test_invalid_tier_cell_warns_and_falls_back():
    """An out-of-range / non-integer Tier cell is ignored (with a warning) and
    resolution falls through to the override / heuristic."""
    for bad in ("5", "x", "0", "2.5"):
        row = make_row(
            "WFS-UI_input.csv",
            section="Position", label="Position X", variable="inputPositionX",
            type="FLOAT", min="-50.0", max="50.0", tier=bad,
            osc_path="/wfs/input/positionX", hover="Object Position in Width.",
        )
        warnings: list[dict] = []
        tool, _n, _i = g.process_row(row, {}, {"inputPositionX": 2}, warnings)
        assert tool["tier"] == 2, bad  # fell back to the override
        assert [w for w in warnings if "invalid Tier value" in w["message"]], bad


def test_parse_tier_cell():
    assert g.parse_tier_cell("1") == 1
    assert g.parse_tier_cell(" 2 ") == 2
    assert g.parse_tier_cell("3") == 3
    for bad in ("", "0", "4", "x", "2.0", None):
        assert g.parse_tier_cell(bad) is None, bad


def test_ignore_list_drops_row():
    row = make_row(
        "WFS-UI_input.csv",
        section="Gradient Map",
        label="Shape Locked",
        variable="gmShapeLocked",
        type="INT", min="0", max="1",
    )
    warnings: list[dict] = []
    tool, _, ignored = g.process_row(
        row,
        ignore_map={"gmShapeLocked": "UI-state only"},
        tier_overrides={},
        warnings=warnings,
    )
    assert tool is None
    assert ignored is not None
    assert ignored["variable"] == "gmShapeLocked"


# ----------------------------------------------------------------- enum parsing

def test_parse_enum_with_explicit_ids():
    items, mapping = g.parse_enum(
        "Low Cut (1) ; Low Shelf (2) ; Peak/Notch (3) ; Band Pass (4)"
    )
    assert items == ["LowCut", "LowShelf", "PeakNotch", "BandPass"]
    assert mapping == {"LowCut": 1, "LowShelf": 2, "PeakNotch": 3, "BandPass": 4}


def test_parse_enum_without_explicit_ids():
    items, mapping = g.parse_enum("OFF ; ON")
    assert items == ["OFF", "ON"]
    assert mapping is None


def test_parse_enum_empty():
    items, mapping = g.parse_enum("")
    assert items == []
    assert mapping is None


# ----------------------------------------------------------------- group_key

def test_group_key_strips_coordinate_suffix():
    assert g.derive_group_key("Position", "inputPositionX", "input") \
        == "input_position"
    assert g.derive_group_key("Position (Cylindrical)", "inputPositionR",
                               "input") == "input_position"
    assert g.derive_group_key("Position (Spherical)", "inputPositionPhi",
                               "input") == "input_position"



# ----------------------------------------------------------------- golden F
# The three optional config keys added when the dead-tool families were
# revived. Each test pins the exact near-miss the rule was designed around,
# so a future edit that widens a match will fail here rather than in the app.

def test_goldenF_sub_index_args_attach_to_listed_variables_only():
    """SUB_INDEX_RULES attaches extra index args to rows it names explicitly.

    gmLayerBlack must gain `layer`; gmLayer0Enabled must NOT, because its
    layer is baked into the name and it is a routing alias rather than a
    stored property. A prefix match would get this wrong, which is why the
    rule matches on an explicit variables list."""
    layered = make_row(
        "WFS-UI_input.csv",
        section="Gradient Map",
        label="Layer Black Point",
        variable="gmLayerBlack",
        ui="H slider",
        type="FLOAT",
        min="0.0",
        max="1.0",
        default="0.0",
        osc_path="/wfs/input/gmLayerBlack",
        hover="Black point of the layer.",
    )
    tool = run_process(layered, tier_overrides={"gmLayerBlack": 1})
    props = tool["parameters"]["properties"]
    assert "layer" in props
    assert props["layer"]["minimum"] == 0
    assert props["layer"]["maximum"] == 2
    # channel id first, then the sub-index, then the value
    assert tool["parameters"]["required"] == ["input_id", "layer", "value"]

    alias = make_row(
        "WFS-UI_input.csv",
        section="Gradient Map",
        label="Layer 0 Enabled",
        variable="gmLayer0Enabled",
        ui="Toggle",
        type="INT",
        min="0",
        max="1",
        default="0",
        osc_path="/wfs/input/gmLayer0Enabled",
        hover="Layer 0 on/off.",
    )
    tool = run_process(alias, tier_overrides={"gmLayer0Enabled": 1})
    props = tool["parameters"]["properties"]
    assert "layer" not in props
    assert tool["parameters"]["required"] == ["input_id", "value"]


def test_goldenF_two_sub_index_args_in_declared_order():
    """A shape row gains both `layer` and `shape`, in the order the rule lists
    them, and the nudge variant inherits them."""
    row = make_row(
        "WFS-UI_input.csv",
        section="Gradient Map",
        label="Shape Blur",
        variable="gmShapeBlur",
        ui="H slider",
        type="FLOAT",
        min="0.0",
        max="10.0",
        default="0.0",
        osc_path="/wfs/input/gmShapeBlur",
        osc_inc_dec="y",
        hover="Edge blur.",
    )
    warnings: list[dict] = []
    tool, nudge, ignored = g.process_row(
        row, ignore_map={}, tier_overrides={"gmShapeBlur": 1}, warnings=warnings)
    assert not ignored and tool is not None
    assert tool["parameters"]["required"] == ["input_id", "layer", "shape", "value"]
    assert tool["parameters"]["properties"]["shape"]["maximum"] == 63
    # the nudge variant carries every setter arg except the value
    assert nudge is not None
    nprops = nudge["parameters"]["properties"]
    assert "layer" in nprops and "shape" in nprops and "value" not in nprops


def test_goldenF_global_row_in_channel_csv_gets_no_channel_arg():
    """GLOBAL_ROWS_IN_CHANNEL_CSVS: reverbsMapVisible lives in the reverb CSV
    but is one global toggle on Config/Master. It must not be handed a
    reverb_id it would then ignore."""
    row = make_row(
        "WFS-UI_reverb.csv",
        section="Header",
        label="Map Visibility",
        variable="reverbsMapVisible",
        ui="Toggle",
        type="INT",
        min="0",
        max="1",
        default="1",
        osc_path="/wfs/reverb/reverbsMapVisible",
        hover="Show reverbs on the map.",
    )
    tool = run_process(row, tier_overrides={"reverbsMapVisible": 1})
    props = tool["parameters"]["properties"]
    assert "reverb_id" not in props
    assert tool["parameters"]["required"] == ["value"]

    # and a genuinely per-reverb row in the same CSV still gets its channel arg
    sibling = make_row(
        "WFS-UI_reverb.csv",
        section="Reverb",
        label="Attenuation",
        variable="reverbAttenuation",
        ui="H slider",
        type="FLOAT",
        min="-92.0",
        max="0.0",
        default="0.0",
        osc_path="/wfs/reverb/attenuation",
        hover="Reverb channel attenuation.",
    )
    tool = run_process(sibling, tier_overrides={"reverbAttenuation": 1})
    assert "reverb_id" in tool["parameters"]["properties"]


def test_goldenF_transition_seconds_is_not_advertised():
    """EMIT_TRANSITION_SECONDS=False: a row whose OSC address takes a ramp
    time must not put `transition_seconds` on the MCP tool, nor promise
    interpolation in its description. The MCP dispatch has no ramper."""
    row = make_row(
        "WFS-UI_input.csv",
        section="Position",
        label="Position X",
        variable="inputPositionX",
        ui="Number box",
        type="FLOAT",
        min="-100.0",
        max="100.0",
        default="0.0",
        osc_path="/wfs/input/positionX",
        osc_optional_value="transition time (s)",
        hover="Source X position.",
    )
    tool = run_process(row, tier_overrides={"inputPositionX": 1})
    assert "transition_seconds" not in tool["parameters"]["properties"]
    assert "transition_seconds" not in tool["description"]
    assert "interpolation" not in tool["description"]


def test_goldenF_optional_keys_default_when_config_lacks_them():
    """The three keys are optional so a config written against an older core
    still loads. A bare config object without them must configure cleanly and
    behave as before: no sub-index args, all rows per-channel, ramp arg on."""
    import types
    bare = types.SimpleNamespace(**{k: getattr(g, k) for k in g._CONFIG_KEYS})
    saved = {k: getattr(g, k) for k in
             ("SUB_INDEX_RULES", "GLOBAL_ROWS_IN_CHANNEL_CSVS", "EMIT_TRANSITION_SECONDS")}
    try:
        g.configure(bare)
        assert g.SUB_INDEX_RULES == []
        assert g.GLOBAL_ROWS_IN_CHANNEL_CSVS == []
        assert g.EMIT_TRANSITION_SECONDS is True

        row = make_row(
            "WFS-UI_input.csv",
            section="Gradient Map",
            label="Layer Black Point",
            variable="gmLayerBlack",
            ui="H slider", type="FLOAT", min="0.0", max="1.0", default="0.0",
            osc_path="/wfs/input/gmLayerBlack",
            osc_optional_value="transition time (s)",
            hover="Black point.",
        )
        tool = run_process(row, tier_overrides={"gmLayerBlack": 1})
        props = tool["parameters"]["properties"]
        assert "layer" not in props                 # no rules -> no sub-index
        assert "transition_seconds" in props        # default is the old behaviour
    finally:
        # restore the app config so later tests see the real rules
        for k, v in saved.items():
            setattr(g, k, v)

# ----------------------------------------------------------------- determinism / fast-path

def test_integration_runs_against_live_csvs(tmp_path):
    """Run the generator against the live CSVs and verify a sane output shape."""
    out_path = tmp_path / "generated_tools.json"
    groups_path = tmp_path / "generated_groups.json"
    rc = g.main([
        "--csv-dir", str(REPO_ROOT / "Documentation"),
        "--overrides-tier", str(REPO_ROOT / "tools/mcp/tool_tier_overrides.json"),
        "--overrides-ignore", str(REPO_ROOT / "tools/mcp/tool_generation_ignores.json"),
        "--output", str(out_path),
        "--groups-output", str(groups_path),
        "--force",
    ])
    assert rc == 0
    data = json.loads(out_path.read_text(encoding="utf-8"))
    tools = data["tools"]
    assert 200 <= len(tools) <= 800, f"unexpected tool count: {len(tools)}"
    # Tools sorted by name.
    names = [t["name"] for t in tools]
    assert names == sorted(names)
    # Every tool has a tier in {1,2,3} and a non-empty group_key.
    for t in tools:
        assert t["tier"] in (1, 2, 3), t["name"]
        assert t["group_key"], t["name"]
        assert t["description"], t["name"]
    # Completeness gate: every shipped tool row carries an explicit `Tier`
    # column value, so the heuristic never fires on the live CSVs (and no
    # `invalid Tier` cell slipped in). If this trips, a new parameter row was
    # added without a Tier — run tools/mcp/populate_tier_column.py.
    tier_warnings = [w for w in data["warnings"]
                     if "no explicit Tier" in w.get("message", "")
                     or "invalid Tier value" in w.get("message", "")]
    assert not tier_warnings, f"rows missing/invalid Tier: {tier_warnings}"


def test_schema_quality_smoke(tmp_path):
    """End-to-end schema-quality assertions over the full generated surface.

    Catches regressions across the live CSVs:
      - tool names obey OpenAI's tool-name regex (no dots/colons/spaces);
      - enum lists are real enums, not single-item description leaks
        (the bug that produced enum=["VirtualparamconvertstoXYZinternally"]
        on the AutomOtion virtual-radius tool);
      - per-channel tools list the channel-id arg first in `required`;
      - per-channel tool descriptions carry the `session_get_state` hint
        so the AI knows to fetch state before guessing channel ranges;
      - when a tool advertises a `value_arg_name`, that name actually
        appears in `properties` and `required`.
    """
    import re
    out_path = tmp_path / "generated_tools.json"
    groups_path = tmp_path / "generated_groups.json"
    rc = g.main([
        "--csv-dir", str(REPO_ROOT / "Documentation"),
        "--overrides-tier", str(REPO_ROOT / "tools/mcp/tool_tier_overrides.json"),
        "--overrides-ignore", str(REPO_ROOT / "tools/mcp/tool_generation_ignores.json"),
        "--output", str(out_path),
        "--groups-output", str(groups_path),
        "--force",
    ])
    assert rc == 0
    data = json.loads(out_path.read_text(encoding="utf-8"))

    name_re = re.compile(r"^[a-zA-Z0-9_-]{1,64}$")
    channel_id_args = {"input_id", "output_id", "reverb_id", "cluster_id", "cell_id"}

    failures: list[str] = []
    all_tools = list(data["tools"]) + list(data.get("nudge_tools", []))
    for t in all_tools:
        name = t.get("name", "")
        if not name_re.match(name):
            failures.append(f"{name!r}: tool name fails regex {name_re.pattern}")

        params = t.get("parameters", {})
        props = params.get("properties", {})
        required = params.get("required", [])

        # If the tool sets value_arg_name, the renamed key must exist in
        # properties + required.
        vname = t.get("value_arg_name")
        if vname is not None:
            if vname not in props:
                failures.append(f"{name}: declares value_arg_name={vname!r} but properties has {sorted(props)!r}")
            if vname not in required:
                failures.append(f"{name}: declares value_arg_name={vname!r} but it's not in required")

        # Per-channel tools (any property name is a known channel-id arg)
        # must list that arg first in `required`.
        chan_args_present = [k for k in required if k in channel_id_args]
        if chan_args_present:
            if required[0] not in channel_id_args:
                failures.append(f"{name}: channel-id arg should be first in `required`, got {required!r}")
            # And the description should hint at session_get_state.
            desc = t.get("description", "")
            if "session_get_state" not in desc:
                failures.append(f"{name}: per-channel tool missing session_get_state hint")

        # Enum sanity — every enum field should have multiple distinct
        # entries OR be irrelevant. A lone string in an enum almost always
        # means a description leaked from the Notes column.
        for prop_name, prop in props.items():
            enum_vals = prop.get("enum")
            if enum_vals is None:
                continue
            if not isinstance(enum_vals, list) or not enum_vals:
                failures.append(f"{name}.{prop_name}: enum is empty/non-list")
                continue
            if len(enum_vals) == 1:
                failures.append(
                    f"{name}.{prop_name}: single-entry enum {enum_vals!r} — "
                    "likely a description leak from the Notes column"
                )
            for ev in enum_vals:
                if not isinstance(ev, str) or not ev.strip():
                    failures.append(f"{name}.{prop_name}: empty/non-string enum value {ev!r}")

        # Phase 8: tier-2 / tier-3 tools must declare an optional
        # `confirm` string property so AI clients can satisfy the
        # two-step handshake. `confirm` must NOT be in `required`
        # (otherwise the first call can't be made).
        tier = t.get("tier", 1)
        if tier >= 2:
            confirm_prop = props.get("confirm")
            if confirm_prop is None:
                failures.append(f"{name}: tier-{tier} tool missing optional `confirm` property")
            elif confirm_prop.get("type") != "string":
                failures.append(f"{name}: `confirm` must be type=string, got {confirm_prop!r}")
            elif "confirm" in required:
                failures.append(f"{name}: `confirm` must NOT be in `required` "
                                "(it's only sent on the second call)")

    if failures:
        joined = "\n  ".join(failures[:50])
        more = f"\n  …and {len(failures) - 50} more" if len(failures) > 50 else ""
        raise AssertionError(f"schema-quality issues:\n  {joined}{more}")


def test_idempotency_fast_path(tmp_path):
    """Second run with the same inputs should be a fast-path no-op."""
    out_path = tmp_path / "generated_tools.json"
    groups_path = tmp_path / "generated_groups.json"
    common = [
        "--csv-dir", str(REPO_ROOT / "Documentation"),
        "--overrides-tier", str(REPO_ROOT / "tools/mcp/tool_tier_overrides.json"),
        "--overrides-ignore", str(REPO_ROOT / "tools/mcp/tool_generation_ignores.json"),
        "--output", str(out_path),
        "--groups-output", str(groups_path),
    ]
    # First run with --force to land an output.
    assert g.main(common + ["--force"]) == 0
    bytes1 = out_path.read_bytes()
    # Second run with no --force should detect the matching hash and skip.
    captured = io.StringIO()
    rc = g.main(common)
    assert rc == 0
    bytes2 = out_path.read_bytes()
    # Bytes should be identical (the fast-path doesn't rewrite).
    assert bytes1 == bytes2
