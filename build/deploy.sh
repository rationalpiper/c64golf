#!/usr/bin/env bash
# deploy.sh — Copies build output to USB storage for C64U testing
# 
# Usage:
#   ./build/deploy.sh                     # Copy to default USB mount point
#   ./build/deploy.sh /Volumes/C64USB     # Specify USB mount point
#
# On the C64U:
#   1. Insert USB stick
#   2. Press F5 to open Ultimate Menu
#   3. Navigate to golf.prg → press Enter → Run

set -e

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="$REPO_ROOT/build"

# Auto-detect USB mount point, or use argument
if [ -n "$1" ]; then
    USB_MOUNT="$1"
elif [ -d "/Volumes/C64USB" ]; then
    USB_MOUNT="/Volumes/C64USB"
elif [ -d "/media/c64usb" ]; then
    USB_MOUNT="/media/c64usb"
else
    echo "ERROR: Cannot find USB mount point."
    echo "Usage: $0 /path/to/usb/mount"
    exit 1
fi

echo "=== C64 Golf — Deploy to C64U ==="
echo "USB mount: $USB_MOUNT"
echo ""

# Check PRG exists
if [ ! -f "$BUILD_DIR/golf.prg" ]; then
    echo "ERROR: golf.prg not found. Run 'make' first."
    exit 1
fi

# Copy PRG
echo "Copying golf.prg..."
cp "$BUILD_DIR/golf.prg" "$USB_MOUNT/"

# Copy REU image if it exists
if [ -f "$BUILD_DIR/golf_reu.bin" ]; then
    echo "Copying golf_reu.bin..."
    cp "$BUILD_DIR/golf_reu.bin" "$USB_MOUNT/"
fi

# Optionally copy sprite demo for testing
if [ -f "$BUILD_DIR/sprite_demo.prg" ]; then
    echo "Copying sprite_demo.prg..."
    cp "$BUILD_DIR/sprite_demo.prg" "$USB_MOUNT/"
fi

# Sync
sync

echo ""
echo "Done. Files on USB:"
ls -lh "$USB_MOUNT/"*.prg "$USB_MOUNT/"*.bin 2>/dev/null || true
echo ""
echo "Insert USB into C64U and press F5 to open Ultimate Menu."
