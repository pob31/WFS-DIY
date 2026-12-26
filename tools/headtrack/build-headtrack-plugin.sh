#!/usr/bin/env bash
# Build the wfs_headtrack webcam head-tracking plugin (Linux/macOS) and stage
# it next to the app. OpenCV comes from the system package manager:
#   Linux:  sudo apt install libopencv-dev
#   macOS:  brew install opencv
# or, for release packaging, set BUNDLED_OPENCV=1 to build a minimal STATIC
# OpenCV from source into the plugin (self-contained .so/.dylib — nothing to
# bundle or codesign besides the plugin itself; ~10 min extra on first build).
# On macOS that build is universal (arm64 + x86_64) and runs on macOS 12 and
# later, like the app: MACOS_ARCHS and MACOSX_DEPLOYMENT_TARGET override it.
#
# Usage: [BUNDLED_OPENCV=1] tools/headtrack/build-headtrack-plugin.sh [Release|Debug] [stageDir]

set -euo pipefail

CONFIG="${1:-Release}"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

# Plain string, not an array: macOS ships bash 3.2, where expanding an EMPTY
# array under `set -u` is an "unbound variable" error (broke CI). The value is
# a single space-free token, so unquoted expansion is safe.
EXTRA_DEFS=""
BUILD="$SCRIPT_DIR/build"
if [[ "${BUNDLED_OPENCV:-0}" == "1" ]]; then
    EXTRA_DEFS="-DWFS_HEADTRACK_BUNDLED_OPENCV=ON"
    BUILD="$SCRIPT_DIR/build-bundled"   # keep system-OpenCV and static caches apart
fi

if [[ "$(uname)" == "Darwin" ]]; then
    LIB="libwfs_headtrack.dylib"
else
    LIB="libwfs_headtrack.so"
fi

# --parallel with no count means unbounded `make -j` under the Makefiles
# generator; the static-OpenCV build then OOMs 16 GB CI runners (exit 143).
NJOBS="$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

if [[ "$(uname)" == "Darwin" && "${BUNDLED_OPENCV:-0}" == "1" ]]; then
    # One build per processor type, joined with lipo: OpenCV picks its code for
    # ONE processor when it configures. Naming the system along with the
    # processor makes CMake take our word for it instead of asking the machine.
    # Exported, so that every static library agrees with the plugin on it.
    export MACOSX_DEPLOYMENT_TARGET="${MACOSX_DEPLOYMENT_TARGET:-12.0}"
    SLICES=""
    for ARCH in ${MACOS_ARCHS:-arm64 x86_64}; do
        # shellcheck disable=SC2086
        cmake -S "$SCRIPT_DIR" -B "$BUILD/$ARCH" -DCMAKE_BUILD_TYPE="$CONFIG" $EXTRA_DEFS \
              -DCMAKE_SYSTEM_NAME=Darwin -DCMAKE_SYSTEM_PROCESSOR="$ARCH" \
              -DCMAKE_OSX_ARCHITECTURES="$ARCH" -DCMAKE_OSX_DEPLOYMENT_TARGET="$MACOSX_DEPLOYMENT_TARGET"
        cmake --build "$BUILD/$ARCH" --parallel "$NJOBS" --target wfs_headtrack
        SLICES="$SLICES $BUILD/$ARCH/$LIB"
    done
    # shellcheck disable=SC2086
    lipo -create $SLICES -output "$BUILD/$LIB"
    cp "$SCRIPT_DIR/models/face_detection_yunet_2023mar.onnx" "$BUILD/"
    lipo -info "$BUILD/$LIB"
else
    # shellcheck disable=SC2086  # intentional word splitting of the single define
    cmake -S "$SCRIPT_DIR" -B "$BUILD" -DCMAKE_BUILD_TYPE="$CONFIG" $EXTRA_DEFS
    cmake --build "$BUILD" --parallel "$NJOBS"
fi

OUT="$BUILD"
[[ -f "$BUILD/$LIB" ]] || OUT="$BUILD/$CONFIG"

# Export self-check: a plugin without its ABI symbol would be silently useless.
if command -v nm >/dev/null 2>&1; then
    if ! nm -D --defined-only "$OUT/$LIB" 2>/dev/null | grep -q wfs_headtrack_abi_version \
       && ! nm -gU "$OUT/$LIB" 2>/dev/null | grep -q wfs_headtrack_abi_version; then
        echo "WARNING: $LIB is missing wfs_headtrack_abi_version - the app would not load it" >&2
    fi
fi

STAGE="${2:-}"
if [[ -z "$STAGE" ]]; then
    if [[ "$(uname)" == "Darwin" ]]; then
        STAGE="$ROOT/Builds/MacOSX/build/$CONFIG/WFS-DIY.app/Contents/MacOS"
    else
        STAGE="$ROOT/Builds/LinuxMakefile/build"
    fi
fi

if [[ -d "$STAGE" ]]; then
    cp "$OUT/$LIB" "$STAGE/"
    # In a macOS app the model goes to Contents/Resources: codesign takes every
    # file in Contents/MacOS for code, and refuses the app over a data file.
    MODEL_STAGE="$STAGE"
    if [[ "$STAGE" == *.app/Contents/MacOS ]]; then
        MODEL_STAGE="${STAGE%/MacOS}/Resources"
        mkdir -p "$MODEL_STAGE"
        rm -f "$STAGE/face_detection_yunet_2023mar.onnx"   # staged there up to beta75
    fi
    cp "$OUT/face_detection_yunet_2023mar.onnx" "$MODEL_STAGE/"
    echo "Staged $LIB into $STAGE, model into $MODEL_STAGE"
else
    echo "App output dir not found ($STAGE) - plugin left in $OUT"
fi

echo "OK: $OUT/$LIB"
