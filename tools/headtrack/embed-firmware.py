#!/usr/bin/env python3
"""Puts the head tracker's firmware into the app.

    python tools/headtrack/embed-firmware.py headtracker-firmware-0.3.0.zip

reads the two .uf2 files of a firmware release (github.com/pob31/headtracker_v1)
and writes Source/DSP/HeadTrackerFirmwareData.h. The app makes the same .uf2
files again, byte for byte, when a board is set up: WFS_TEST_HEADTRACK_SETUP=1
compares them with the checksums written here.
"""
import base64, pathlib, re, struct, sys, zipfile, zlib

FAMILY = 0xADA52840          # nRF52840
OUT = pathlib.Path(__file__).resolve().parents[2] / "Source" / "DSP" / "HeadTrackerFirmwareData.h"


def image_of(uf2):
    """The flash image and its address; refuses what the app could not make again."""
    assert len(uf2) % 512 == 0, "not a whole number of blocks"
    count, start, image = len(uf2) // 512, None, b""
    for n in range(count):
        block = uf2[n * 512:(n + 1) * 512]
        magic0, magic1, flags, address, size, number, total, family = struct.unpack_from("<8I", block)
        assert (magic0, magic1, flags, size, number, total, family) == (0x0A324655, 0x9E5D5157, 0x2000, 256, n, count, FAMILY)
        start = address if start is None else start
        assert address == start + 256 * n and block[288:508] == bytes(220) and block[508:] == struct.pack("<I", 0x0AB16F30)
        image += block[32:288]
    return start, image


def main(path):
    with zipfile.ZipFile(path) as archive:
        names = archive.namelist()
        found = {}
        for role in ("dongle", "head"):
            name, = [n for n in names if re.fullmatch(rf"headtracker-{role}-(\d+\.\d+\.\d+)\.uf2", n)]
            found[role] = (re.search(r"(\d+)\.(\d+)\.(\d+)", name).groups(), archive.read(name))
    version = found["dongle"][0]
    assert version == found["head"][0], "two versions in one file"

    lines = [
        "#pragma once", "",
        "// Made by tools/headtrack/embed-firmware.py: do not edit.",
        "// The firmware of the head tracker's dongle and head unit, MIT licence, with parts of",
        "// Nordic Semiconductor, Zephyr and others: see THIRD_PARTY_NOTICES.md.", "",
        "#include <cstdint>", "",
        "namespace HeadTrackerFirmwareData", "{",
        f"    inline constexpr int versionMajor = {version[0]}, versionMinor = {version[1]}, versionPatch = {version[2]};", "",
        "    struct Image", "    {",
        "        uint32_t address;            // where it begins in the board's memory",
        "        int size;                    // of the image, in bytes",
        "        uint32_t uf2Crc32;           // of the .uf2 file that is made of it",
        "        const char* const* base64;   // zlib-compressed, in pieces, ended by nullptr", "    };", ""]
    for role, name in (("dongle", "dongle"), ("head", "headUnit")):
        uf2 = found[role][1]
        address, image = image_of(uf2)
        text = base64.b64encode(zlib.compress(image, 9)).decode()
        lines.append(f"    inline constexpr const char* {name}Data[] =\n    {{")
        # a string literal must stay under 64 KB with MSVC: one per 4 KB
        for i in range(0, len(text), 4096):
            piece = text[i:i + 4096]
            rows = [piece[k:k + 128] for k in range(0, len(piece), 128)]
            lines.append("\n".join(f'        "{r}"' for r in rows) + ",")
        lines.append("        nullptr\n    };")
        lines.append(f'    inline constexpr Image {name} {{ 0x{address:x}, {len(image)}, 0x{zlib.crc32(uf2):08x}, {name}Data }};\n')
        print(f"{role}: {len(uf2)} bytes of .uf2, {len(image)} of image, {len(text)} here")
    lines.append("}")
    OUT.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print(f"{OUT.name}: firmware {'.'.join(version)}")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
