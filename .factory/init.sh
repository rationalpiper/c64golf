#!/bin/bash
# Environment setup for C64 Golf Phase 1 Foundation Proofs
# This script is idempotent — safe to run multiple times.

# Verify Oscar64 is installed
OSCAR64_PATH="/c/Program Files/oscar64/bin/oscar64.exe"
if [ -f "$OSCAR64_PATH" ]; then
    echo "Oscar64 found at: $OSCAR64_PATH"
else
    echo "WARNING: Oscar64 not found at expected path."
    echo "Expected: C:\\Program Files\\oscar64\\bin\\oscar64.exe"
    echo "Install from: https://github.com/drmortalwombat/oscar64/releases"
fi

# Ensure build output directory exists
mkdir -p build

echo "Environment ready."
