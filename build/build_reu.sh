#!/usr/bin/env bash
# build_reu.sh — Assembles the full 16MB REU image for the C64U
# Run from the repo root inside the Docker container.
# Requires: Python 3, golf.prg already built (run `make` first)

set -e

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="$REPO_ROOT/build"
TOOLS_DIR="$REPO_ROOT/src/tools"
ASSETS_DIR="$REPO_ROOT/assets"
OUTPUT="$BUILD_DIR/golf_reu.bin"

echo "=== C64 Golf — REU Image Builder ==="
echo "Repo root: $REPO_ROOT"
echo ""

# Step 1: Generate course polygon data from seeds
echo "[1/4] Generating course polygon data..."
python3 "$TOOLS_DIR/generator/generator.py" \
    --course "$ASSETS_DIR/courses/course_01.json" \
    --out "$BUILD_DIR/course_01_polygons.bin"

# Step 2: Pack sky panoramas into REU-ready strips
echo "[2/4] Packing sky panoramas..."
for biome_dir in "$ASSETS_DIR/sky_panoramas"/*/; do
    biome=$(basename "$biome_dir")
    python3 "$TOOLS_DIR/afli_preview/afli_preview.py" \
        --input "$biome_dir" \
        --out "$BUILD_DIR/sky_${biome}.bin"
done

# Step 3: Pack everything into the 16MB REU image
# REU Memory Map:
#   $000000–$001FFF  Course 01 polygon data  (~8KB)
#   $002000–$003FFF  Course 02 polygon data  (~8KB)
#   $010000–$01FFFF  Sky panoramas (up to 8 variants, ~8KB each)
#   $100000–$1FFFFF  Music tracks (GoatTracker SNG format)
#   $200000–$2FFFFF  Reserved for future use
echo "[3/4] Assembling REU image..."
python3 "$TOOLS_DIR/reu_packer/reu_packer.py" \
    --course_01 "$BUILD_DIR/course_01_polygons.bin" \
    --sky_parkland "$BUILD_DIR/sky_parkland.bin" \
    --sky_links "$BUILD_DIR/sky_links.bin" \
    --out "$OUTPUT"

echo "[4/4] Done."
echo ""
echo "REU image: $OUTPUT"
echo "Size: $(du -h "$OUTPUT" | cut -f1)"
echo ""
echo "Next: copy golf.prg and golf_reu.bin to USB storage"
echo "      On C64U, use F6 > REU > Load to mount the REU image"
