#!/bin/bash
# Quick validate script - validates all source files
# Usage: ./validate.sh [specific_file]

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo "========================================"
echo "C64 Development - Quick Validate"
echo "========================================"
echo ""

# Check if Docker is running
if ! docker info > /dev/null 2>&1; then
    echo -e "${RED}Error: Docker is not running${NC}"
    exit 1
fi

# Build container if needed
if ! docker images | grep -q "c64-development"; then
    echo -e "${YELLOW}Building Docker container (first time only)...${NC}"
    docker-compose build
    echo ""
fi

# If specific file provided, validate just that
if [ -n "$1" ]; then
    echo "Validating: $1"
    docker-compose run --rm c64-dev c64-pipeline "$1"
    exit $?
fi

# Otherwise validate all source files
PASS=0
FAIL=0

for file in src/*.asm src/*.c 2>/dev/null; do
    if [ -f "$file" ]; then
        BASENAME=$(basename "$file")
        echo -e "${YELLOW}Validating: $BASENAME${NC}"
        
        if docker-compose run --rm c64-dev c64-pipeline "$BASENAME"; then
            echo -e "${GREEN}âœ“ $BASENAME passed${NC}"
            ((PASS++))
        else
            echo -e "${RED}âœ— $BASENAME failed${NC}"
            ((FAIL++))
        fi
        echo ""
    fi
done

echo "========================================"
echo "Results: $PASS passed, $FAIL failed"
echo "========================================"

if [ $FAIL -gt 0 ]; then
    exit 1
fi
