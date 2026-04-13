# C64 Development Environment
# Includes: ACME assembler, 64tass, Oscar64, VICE emulator
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# Install base dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    wget \
    curl \
    git \
    unzip \
    openjdk-17-jre-headless \
    python3 \
    python3-pip \
    xvfb \
    x11-utils \
    libgtk-3-0 \
    libsdl2-2.0-0 \
    libsdl2-image-2.0-0 \
    libpng-dev \
    libasound2-dev \
    libpulse-dev \
    libreadline-dev \
    libglew-dev \
    flex \
    bison \
    dos2unix \
    xxd \
    hexdump \
    && rm -rf /var/lib/apt/lists/*

# Create working directories
RUN mkdir -p /c64/src /c64/build /c64/tools /c64/roms /c64/tests

WORKDIR /c64/tools

# ============================================
# Install ACME Cross-Assembler
# ============================================
RUN git clone https://github.com/meonwax/acme.git && \
    cd acme/src && \
    make && \
    cp acme /usr/local/bin/ && \
    cd /c64/tools && \
    rm -rf acme

# ============================================
# Install 64tass Assembler
# ============================================
RUN wget -q https://sourceforge.net/projects/tass64/files/source/64tass-1.58.2974-src.zip && \
    unzip -q 64tass-1.58.2974-src.zip && \
    cd 64tass-1.58.2974-src && \
    make && \
    cp 64tass /usr/local/bin/ && \
    cd /c64/tools && \
    rm -rf 64tass*

# ============================================
# Install Kick Assembler
# ============================================
RUN mkdir -p /c64/tools/kickass && \
    wget -q -O /c64/tools/kickass/KickAssembler.zip \
    "https://github.com/Silverune/KickAssembler/raw/main/KickAss.jar" || \
    echo "Note: Kick Assembler may need manual download"

# ============================================
# Install Oscar64 C/C++ Compiler
# ============================================
RUN wget -q https://github.com/drmortalwombat/oscar64/releases/download/v1.31.251/oscar64-ubuntu-1.31.251.zip && \
    unzip -q oscar64-ubuntu-1.31.251.zip -d oscar64 && \
    cp oscar64/oscar64 /usr/local/bin/ && \
    mkdir -p /usr/local/share/oscar64 && \
    cp -r oscar64/include /usr/local/share/oscar64/ && \
    cp -r oscar64/lib /usr/local/share/oscar64/ && \
    rm -rf oscar64*

# ============================================
# Install VICE Emulator (headless for testing)
# ============================================
RUN apt-get update && apt-get install -y vice && \
    rm -rf /var/lib/apt/lists/*

# ============================================
# Create validation and build scripts
# ============================================

# Assembly validation script
RUN cat > /usr/local/bin/c64-validate-asm << 'EOF'
#!/bin/bash
# Validates 6502 assembly without producing output
# Usage: c64-validate-asm <file.asm>

FILE="$1"
if [ -z "$FILE" ]; then
    echo "Usage: c64-validate-asm <file.asm>"
    exit 1
fi

echo "=== Validating $FILE ==="

# Detect assembler syntax and validate
if grep -q "!byte\|!word\|!to" "$FILE" 2>/dev/null; then
    echo "Detected: ACME syntax"
    acme --format cbm -o /dev/null "$FILE" 2>&1
    RESULT=$?
elif grep -q "\.byte\|\.word\|\.org" "$FILE" 2>/dev/null; then
    echo "Detected: 64tass syntax"
    64tass --cbm-prg -o /dev/null "$FILE" 2>&1
    RESULT=$?
else
    echo "Trying ACME first..."
    acme --format cbm -o /dev/null "$FILE" 2>&1
    RESULT=$?
    if [ $RESULT -ne 0 ]; then
        echo "Trying 64tass..."
        64tass --cbm-prg -o /dev/null "$FILE" 2>&1
        RESULT=$?
    fi
fi

if [ $RESULT -eq 0 ]; then
    echo "âœ“ Validation PASSED"
else
    echo "âœ— Validation FAILED"
fi

exit $RESULT
EOF
RUN chmod +x /usr/local/bin/c64-validate-asm

# Assembly build script
RUN cat > /usr/local/bin/c64-build-asm << 'EOF'
#!/bin/bash
# Builds 6502 assembly to PRG file
# Usage: c64-build-asm <file.asm> [output.prg]

FILE="$1"
OUTPUT="${2:-${FILE%.asm}.prg}"

if [ -z "$FILE" ]; then
    echo "Usage: c64-build-asm <file.asm> [output.prg]"
    exit 1
fi

echo "=== Building $FILE -> $OUTPUT ==="

# Detect assembler syntax and build
if grep -q "!byte\|!word\|!to" "$FILE" 2>/dev/null; then
    echo "Using: ACME"
    acme --format cbm -o "$OUTPUT" "$FILE"
    RESULT=$?
elif grep -q "\.byte\|\.word\|\.org" "$FILE" 2>/dev/null; then
    echo "Using: 64tass"
    64tass --cbm-prg -o "$OUTPUT" "$FILE"
    RESULT=$?
else
    echo "Using: ACME (default)"
    acme --format cbm -o "$OUTPUT" "$FILE"
    RESULT=$?
fi

if [ $RESULT -eq 0 ]; then
    SIZE=$(stat -c%s "$OUTPUT" 2>/dev/null || echo "unknown")
    echo "âœ“ Build SUCCESS: $OUTPUT ($SIZE bytes)"
    # Show load address
    if [ -f "$OUTPUT" ]; then
        LOAD_ADDR=$(xxd -l 2 -p "$OUTPUT" | sed 's/\(..\)\(..\)/\2\1/' | tr 'a-f' 'A-F')
        echo "  Load address: \$$LOAD_ADDR"
    fi
else
    echo "âœ— Build FAILED"
fi

exit $RESULT
EOF
RUN chmod +x /usr/local/bin/c64-build-asm

# Oscar64 build script
RUN cat > /usr/local/bin/c64-build-c << 'EOF'
#!/bin/bash
# Builds C/C++ code with Oscar64
# Usage: c64-build-c <file.c> [output.prg] [options]

FILE="$1"
OUTPUT="${2:-${FILE%.c}.prg}"
shift 2 2>/dev/null
OPTIONS="$@"

if [ -z "$FILE" ]; then
    echo "Usage: c64-build-c <file.c> [output.prg] [options]"
    echo "Options: -O2 (optimize), -O3 (max optimize), -tm=reu (REU target)"
    exit 1
fi

echo "=== Building $FILE -> $OUTPUT ==="
echo "Options: ${OPTIONS:-none}"

oscar64 -o "$OUTPUT" $OPTIONS "$FILE"
RESULT=$?

if [ $RESULT -eq 0 ]; then
    SIZE=$(stat -c%s "$OUTPUT" 2>/dev/null || echo "unknown")
    echo "âœ“ Build SUCCESS: $OUTPUT ($SIZE bytes)"
else
    echo "âœ— Build FAILED"
fi

exit $RESULT
EOF
RUN chmod +x /usr/local/bin/c64-build-c

# Test runner script (runs in VICE with timeout)
RUN cat > /usr/local/bin/c64-test << 'EOF'
#!/bin/bash
# Runs a PRG in VICE headless for testing
# Usage: c64-test <file.prg> [timeout_seconds]

FILE="$1"
TIMEOUT="${2:-10}"

if [ -z "$FILE" ]; then
    echo "Usage: c64-test <file.prg> [timeout_seconds]"
    exit 1
fi

if [ ! -f "$FILE" ]; then
    echo "Error: File not found: $FILE"
    exit 1
fi

echo "=== Testing $FILE (timeout: ${TIMEOUT}s) ==="

# Run in headless mode with Xvfb
timeout $TIMEOUT xvfb-run -a x64sc -silent -autostartprgmode 1 "$FILE" 2>&1 | head -50

echo "=== Test complete ==="
EOF
RUN chmod +x /usr/local/bin/c64-test

# Full validation pipeline
RUN cat > /usr/local/bin/c64-pipeline << 'EOF'
#!/bin/bash
# Full build and validation pipeline
# Usage: c64-pipeline <source_file>

FILE="$1"
EXT="${FILE##*.}"

if [ -z "$FILE" ]; then
    echo "Usage: c64-pipeline <source_file>"
    echo "Supports: .asm, .s, .c, .cpp"
    exit 1
fi

echo "========================================"
echo "C64 Development Pipeline"
echo "========================================"
echo "Source: $FILE"
echo ""

case "$EXT" in
    asm|s)
        c64-validate-asm "$FILE"
        if [ $? -eq 0 ]; then
            c64-build-asm "$FILE"
        fi
        ;;
    c|cpp)
        c64-build-c "$FILE" "${FILE%.*}.prg" -O2
        ;;
    *)
        echo "Unknown file type: $EXT"
        exit 1
        ;;
esac

RESULT=$?
echo ""
echo "========================================"
if [ $RESULT -eq 0 ]; then
    echo "Pipeline: SUCCESS âœ“"
else
    echo "Pipeline: FAILED âœ—"
fi
echo "========================================"

exit $RESULT
EOF
RUN chmod +x /usr/local/bin/c64-pipeline

# Set up environment
ENV OSCAR64_HOME=/usr/local/share/oscar64
ENV PATH="/usr/local/bin:$PATH"

WORKDIR /c64/src

# Default command shows help
CMD echo "C64 Development Environment" && \
    echo "============================" && \
    echo "" && \
    echo "Available tools:" && \
    echo "  acme          - ACME cross-assembler" && \
    echo "  64tass        - 64tass assembler" && \
    echo "  oscar64       - Oscar64 C/C++ compiler" && \
    echo "  x64sc         - VICE C64 emulator" && \
    echo "" && \
    echo "Helper scripts:" && \
    echo "  c64-validate-asm <file.asm>  - Validate assembly syntax" && \
    echo "  c64-build-asm <file.asm>     - Build assembly to PRG" && \
    echo "  c64-build-c <file.c>         - Build C/C++ to PRG" && \
    echo "  c64-pipeline <file>          - Full build pipeline" && \
    echo "  c64-test <file.prg>          - Test in VICE (headless)" && \
    echo "" && \
    echo "Mount your source code to /c64/src" && \
    echo "Built files appear in /c64/build" && \
    /bin/bash
