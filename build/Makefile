# C64 Golf — Makefile
# Run inside the Docker build container

# Toolchain
OSCAR64    = oscar64
ACME       = acme
CC65       = cc65

# Directories
SRC_C      = src/c64/game
SRC_ASM    = src/c64/asm
BUILD      = build
OUTDIR     = build

# Output
TARGET     = $(OUTDIR)/golf.prg

# C sources
C_SRCS     = $(wildcard $(SRC_C)/*.c)
C_OBJS     = $(patsubst $(SRC_C)/%.c, $(BUILD)/%.o, $(C_SRCS))

# Assembly sources
ASM_SRCS   = $(wildcard $(SRC_ASM)/*.asm)
ASM_OBJS   = $(patsubst $(SRC_ASM)/%.asm, $(BUILD)/%.o, $(ASM_SRCS))

# Compiler flags
OSCAR_FLAGS = -O2 -n -tm=c64 -tf=prg

.PHONY: all clean test

all: $(TARGET)

# Build main PRG with Oscar64
$(TARGET): $(C_SRCS)
	@mkdir -p $(BUILD)
	$(OSCAR64) $(OSCAR_FLAGS) -o $@ $(SRC_C)/main.c

# Assemble IRQ/multiplexer/music with ACME
$(BUILD)/irq.o: $(SRC_ASM)/irq.asm
	@mkdir -p $(BUILD)
	$(ACME) -f cbm -o $@ $<

$(BUILD)/multiplexer.o: $(SRC_ASM)/multiplexer.asm
	@mkdir -p $(BUILD)
	$(ACME) -f cbm -o $@ $<

$(BUILD)/music_player.o: $(SRC_ASM)/music_player.asm
	@mkdir -p $(BUILD)
	$(ACME) -f cbm -o $@ $<

$(BUILD)/reu.o: $(SRC_ASM)/reu.asm
	@mkdir -p $(BUILD)
	$(ACME) -f cbm -o $@ $<

# Assemble sprite demo (reference/test)
$(BUILD)/sprite_demo.prg: $(SRC_ASM)/sprite_demo.asm
	@mkdir -p $(BUILD)
	$(ACME) -f cbm -o $@ $<

demo: $(BUILD)/sprite_demo.prg
	@echo "Sprite demo built: $(BUILD)/sprite_demo.prg"

clean:
	rm -rf $(BUILD)/*.prg $(BUILD)/*.o

test:
	./test/validate.sh

# Build the full REU image (requires Python tools)
reu: all
	./build/build_reu.sh

# Deploy to C64U via USB
deploy: all
	./build/deploy.sh
