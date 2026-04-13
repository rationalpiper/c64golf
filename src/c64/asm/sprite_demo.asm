; ============================================
; C64 Sprite Demo - ACME Assembler Syntax
; For C64 Ultimate
; ============================================
; Build: acme -f cbm -o sprite_demo.prg sprite_demo.asm
; Or use: c64-pipeline sprite_demo.asm

; Memory locations
SPRITE_ENABLE   = $d015     ; Sprite enable register
SPRITE_X        = $d000     ; Sprite 0 X position
SPRITE_Y        = $d001     ; Sprite 0 Y position
SPRITE_COLOR    = $d027     ; Sprite 0 color
SPRITE_PTR      = $07f8     ; Sprite 0 data pointer
BORDER_COLOR    = $d020     ; Border color
SCREEN_COLOR    = $d021     ; Screen/background color
JOYSTICK_PORT2  = $dc00     ; Joystick port 2

; Constants
SPRITE_DATA_BLOCK = $80     ; Sprite data at $2000 (64 * $80 = $2000)
COLOR_WHITE     = 1
COLOR_BLACK     = 0
COLOR_RED       = 2

; Program start
!to "sprite_demo.prg", cbm  ; Output file
* = $0801                    ; BASIC start address

; BASIC stub: 10 SYS 2064
!byte $0b, $08              ; Pointer to next BASIC line
!byte $0a, $00              ; Line number 10
!byte $9e                   ; SYS token
!byte $32, $30, $36, $34    ; "2064" in ASCII
!byte $00                   ; End of line
!byte $00, $00              ; End of BASIC program

; ============================================
; Main Program Entry Point
; ============================================
* = $0810                   ; Start of machine code

main:
    ; Set up screen colors
    lda #COLOR_BLACK
    sta BORDER_COLOR
    sta SCREEN_COLOR
    
    ; Clear screen
    jsr clear_screen
    
    ; Initialize sprite
    jsr init_sprite
    
    ; Main loop
game_loop:
    ; Wait for raster (simple vsync)
    jsr wait_raster
    
    ; Read joystick and move sprite
    jsr read_joystick
    
    ; Loop forever
    jmp game_loop

; ============================================
; Initialize Sprite
; ============================================
init_sprite:
    ; Copy sprite data to sprite memory area
    ldx #62                 ; 63 bytes (0-62)
-   lda sprite_data, x
    sta $2000, x            ; Sprite data at $2000
    dex
    bpl -
    
    ; Set sprite pointer
    lda #SPRITE_DATA_BLOCK
    sta SPRITE_PTR
    
    ; Set sprite color
    lda #COLOR_WHITE
    sta SPRITE_COLOR
    
    ; Set initial position (center of screen)
    lda #172                ; X position
    sta SPRITE_X
    lda #140                ; Y position
    sta SPRITE_Y
    
    ; Enable sprite 0
    lda #%00000001
    sta SPRITE_ENABLE
    
    rts

; ============================================
; Read Joystick and Move Sprite
; ============================================
read_joystick:
    lda JOYSTICK_PORT2
    
    ; Check UP (bit 0)
    lsr                     ; Shift bit 0 into carry
    bcs +                   ; Branch if NOT pressed (active low)
    dec SPRITE_Y            ; Move up
+   
    ; Check DOWN (bit 1)
    lsr
    bcs +
    inc SPRITE_Y            ; Move down
+   
    ; Check LEFT (bit 2)
    lsr
    bcs +
    dec SPRITE_X            ; Move left
+   
    ; Check RIGHT (bit 3)
    lsr
    bcs +
    inc SPRITE_X            ; Move right
+   
    rts

; ============================================
; Wait for Raster (Simple VSync)
; ============================================
wait_raster:
    lda $d012
-   cmp $d012
    beq -
    rts

; ============================================
; Clear Screen
; ============================================
clear_screen:
    ldx #0
    lda #$20                ; Space character
-   sta $0400, x            ; Screen RAM page 1
    sta $0500, x            ; Screen RAM page 2
    sta $0600, x            ; Screen RAM page 3
    sta $06e8, x            ; Screen RAM page 4 (partial)
    dex
    bne -
    rts

; ============================================
; Sprite Data (24x21 pixels = 63 bytes)
; This creates a simple ball/circle shape
; ============================================
sprite_data:
    !byte %00000000, %11111100, %00000000
    !byte %00000011, %11111111, %00000000
    !byte %00001111, %11111111, %11000000
    !byte %00011111, %11111111, %11100000
    !byte %00111111, %11111111, %11110000
    !byte %01111111, %11111111, %11111000
    !byte %01111111, %11111111, %11111000
    !byte %11111111, %11111111, %11111100
    !byte %11111111, %11111111, %11111100
    !byte %11111111, %11111111, %11111100
    !byte %11111111, %11111111, %11111100
    !byte %11111111, %11111111, %11111100
    !byte %11111111, %11111111, %11111100
    !byte %11111111, %11111111, %11111100
    !byte %01111111, %11111111, %11111000
    !byte %01111111, %11111111, %11111000
    !byte %00111111, %11111111, %11110000
    !byte %00011111, %11111111, %11100000
    !byte %00001111, %11111111, %11000000
    !byte %00000011, %11111111, %00000000
    !byte %00000000, %11111100, %00000000
