; Compiled with 1.32.271.0
--------------------------------------------------------------------
startup: ; startup
0801 : 0b __ __ INV
0802 : 08 __ __ PHP
0803 : 0a __ __ ASL
0804 : 00 __ __ BRK
0805 : 9e __ __ INV
0806 : 32 __ __ INV
0807 : 30 36 __ BMI $083f ; (startup + 62)
0809 : 31 00 __ AND ($00),y 
080b : 00 __ __ BRK
080c : 00 __ __ BRK
080d : ba __ __ TSX
080e : 8e fc 0b STX $0bfc ; (spentry + 0)
0811 : a2 15 __ LDX #$15
0813 : a0 08 __ LDY #$08
0815 : a9 00 __ LDA #$00
0817 : 85 19 __ STA IP + 0 
0819 : 86 1a __ STX IP + 1 
081b : e0 15 __ CPX #$15
081d : f0 0b __ BEQ $082a ; (startup + 41)
081f : 91 19 __ STA (IP + 0),y 
0821 : c8 __ __ INY
0822 : d0 fb __ BNE $081f ; (startup + 30)
0824 : e8 __ __ INX
0825 : d0 f2 __ BNE $0819 ; (startup + 24)
0827 : 91 19 __ STA (IP + 0),y 
0829 : c8 __ __ INY
082a : c0 95 __ CPY #$95
082c : d0 f9 __ BNE $0827 ; (startup + 38)
082e : a9 00 __ LDA #$00
0830 : a2 f7 __ LDX #$f7
0832 : d0 03 __ BNE $0837 ; (startup + 54)
0834 : 95 00 __ STA $00,x 
0836 : e8 __ __ INX
0837 : e0 f7 __ CPX #$f7
0839 : d0 f9 __ BNE $0834 ; (startup + 51)
083b : a9 fe __ LDA #$fe
083d : 85 23 __ STA SP + 0 
083f : a9 3f __ LDA #$3f
0841 : 85 24 __ STA SP + 1 
0843 : 20 00 0a JSR $0a00 ; (main.s4 + 0)
0846 : a9 4c __ LDA #$4c
0848 : 85 54 __ STA $54 
084a : a9 00 __ LDA #$00
084c : 85 13 __ STA P6 
084e : a9 19 __ LDA #$19
0850 : 85 16 __ STA P9 
0852 : 60 __ __ RTS
--------------------------------------------------------------------
main: ; main()->i16
; 723, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
0a00 : a9 00 __ LDA #$00
0a02 : 8d 31 d0 STA $d031 
0a05 : a9 7f __ LDA #$7f
0a07 : 8d 0d dc STA $dc0d 
0a0a : 8d 0d dd STA $dd0d 
0a0d : a9 00 __ LDA #$00
0a0f : 8d fa ff STA $fffa 
0a12 : a9 0c __ LDA #$0c
0a14 : 8d fb ff STA $fffb 
0a17 : a9 17 __ LDA #$17
0a19 : 8d fe ff STA $fffe 
0a1c : a9 0c __ LDA #$0c
0a1e : 8d ff ff STA $ffff 
0a21 : 20 2e 0c JSR $0c2e ; (fill_bitmap.s4 + 0)
0a24 : 20 c8 0c JSR $0cc8 ; (fill_screen_pages.s4 + 0)
0a27 : 20 96 0d JSR $0d96 ; (init_sprites.s4 + 0)
0a2a : 20 6b 0e JSR $0e6b ; (vic_setmode.s4 + 0)
0a2d : a9 00 __ LDA #$00
0a2f : 8d 20 d0 STA $d020 
0a32 : 8d 21 d0 STA $d021 
0a35 : a9 08 __ LDA #$08
0a37 : 8d 18 d0 STA $d018 
0a3a : a9 3b __ LDA #$3b
0a3c : 8d 11 d0 STA $d011 
0a3f : a9 35 __ LDA #$35
0a41 : 85 01 __ STA $01 
0a43 : 20 b1 0e JSR $0eb1 ; (rirq_init_io.s4 + 0)
0a46 : a9 02 __ LDA #$02
0a48 : 85 0f __ STA P2 
0a4a : a9 15 __ LDA #$15
0a4c : 85 0e __ STA P1 
0a4e : a9 15 __ LDA #$15
0a50 : 85 0d __ STA P0 
0a52 : 20 5c 0f JSR $0f5c ; (rirq_build.s4 + 0)
0a55 : c6 0f __ DEC P2 
0a57 : a9 00 __ LDA #$00
0a59 : 8d 17 15 STA $1517 ; (top_irq.code[0] + 1)
0a5c : 8d 19 15 STA $1519 ; (top_irq.code[0] + 3)
0a5f : a9 30 __ LDA #$30
0a61 : 8d fa 0e STA $0efa ; (rasterIRQRows[0] + 0)
0a64 : a9 d0 __ LDA #$d0
0a66 : 8d 21 15 STA $1521 ; (top_irq.code[0] + 11)
0a69 : 8d 24 15 STA $1524 ; (top_irq.code[0] + 14)
0a6c : a9 20 __ LDA #$20
0a6e : 8d 20 15 STA $1520 ; (top_irq.code[0] + 10)
0a71 : a9 21 __ LDA #$21
0a73 : 8d 23 15 STA $1523 ; (top_irq.code[0] + 13)
0a76 : a9 16 __ LDA #$16
0a78 : 8d 0d 15 STA $150d ; (rasterIRQLow[0] + 0)
0a7b : a9 15 __ LDA #$15
0a7d : 8d 11 15 STA $1511 ; (rasterIRQHigh[0] + 0)
0a80 : a9 35 __ LDA #$35
0a82 : 85 0d __ STA P0 
0a84 : a9 15 __ LDA #$15
0a86 : 85 0e __ STA P1 
0a88 : 20 5c 0f JSR $0f5c ; (rirq_build.s4 + 0)
0a8b : a9 03 __ LDA #$03
0a8d : 85 0f __ STA P2 
0a8f : a9 3a __ LDA #$3a
0a91 : 8d fb 0e STA $0efb ; (rasterIRQRows[0] + 1)
0a94 : a9 20 __ LDA #$20
0a96 : 8d 3f 15 STA $153f ; (kernel_irq.code[0] + 9)
0a99 : a9 00 __ LDA #$00
0a9b : 8d 40 15 STA $1540 ; (kernel_irq.code[0] + 10)
0a9e : a9 10 __ LDA #$10
0aa0 : 8d 41 15 STA $1541 ; (kernel_irq.code[0] + 11)
0aa3 : a9 36 __ LDA #$36
0aa5 : 8d 0e 15 STA $150e ; (rasterIRQLow[0] + 1)
0aa8 : a9 15 __ LDA #$15
0aaa : 8d 12 15 STA $1512 ; (rasterIRQHigh[0] + 1)
0aad : a9 55 __ LDA #$55
0aaf : 85 0d __ STA P0 
0ab1 : a9 15 __ LDA #$15
0ab3 : 85 0e __ STA P1 
0ab5 : 20 5c 0f JSR $0f5c ; (rirq_build.s4 + 0)
0ab8 : a9 d0 __ LDA #$d0
0aba : 8d 61 15 STA $1561 ; (bottom_irq.code[0] + 11)
0abd : 8d 64 15 STA $1564 ; (bottom_irq.code[0] + 14)
0ac0 : 8d 69 15 STA $1569 ; (bottom_irq.code[0] + 19)
0ac3 : a9 00 __ LDA #$00
0ac5 : 85 0f __ STA P2 
0ac7 : a9 96 __ LDA #$96
0ac9 : 8d fc 0e STA $0efc ; (rasterIRQRows[0] + 2)
0acc : a9 08 __ LDA #$08
0ace : 8d 57 15 STA $1557 ; (bottom_irq.code[0] + 1)
0ad1 : a9 3b __ LDA #$3b
0ad3 : 8d 59 15 STA $1559 ; (bottom_irq.code[0] + 3)
0ad6 : a9 18 __ LDA #$18
0ad8 : 8d 60 15 STA $1560 ; (bottom_irq.code[0] + 10)
0adb : a9 11 __ LDA #$11
0add : 8d 63 15 STA $1563 ; (bottom_irq.code[0] + 13)
0ae0 : a9 06 __ LDA #$06
0ae2 : 8d 66 15 STA $1566 ; (bottom_irq.code[0] + 16)
0ae5 : a9 20 __ LDA #$20
0ae7 : 8d 68 15 STA $1568 ; (bottom_irq.code[0] + 18)
0aea : a9 56 __ LDA #$56
0aec : 8d 0f 15 STA $150f ; (rasterIRQLow[0] + 2)
0aef : a9 15 __ LDA #$15
0af1 : 8d 13 15 STA $1513 ; (rasterIRQHigh[0] + 2)
0af4 : a9 75 __ LDA #$75
0af6 : 85 0d __ STA P0 
0af8 : a9 15 __ LDA #$15
0afa : 85 0e __ STA P1 
0afc : 20 5c 0f JSR $0f5c ; (rirq_build.s4 + 0)
0aff : a9 01 __ LDA #$01
0b01 : 85 0d __ STA P0 
0b03 : a9 fa __ LDA #$fa
0b05 : 8d fd 0e STA $0efd ; (rasterIRQRows[0] + 3)
0b08 : a9 76 __ LDA #$76
0b0a : 8d 10 15 STA $1510 ; (rasterIRQLow[0] + 3)
0b0d : a9 15 __ LDA #$15
0b0f : 8d 14 15 STA $1514 ; (rasterIRQHigh[0] + 3)
0b12 : 20 3d 10 JSR $103d ; (rirq_sort.s4 + 0)
0b15 : 20 d2 0e JSR $0ed2 ; (rirq_start.s4 + 0)
0b18 : a9 c0 __ LDA #$c0
0b1a : 8d 02 df STA $df02 
0b1d : a9 6a __ LDA #$6a
0b1f : 8d 03 df STA $df03 
0b22 : a9 00 __ LDA #$00
0b24 : 8d 04 df STA $df04 
0b27 : 8d 05 df STA $df05 
0b2a : a2 02 __ LDX #$02
0b2c : 8e 06 df STX $df06 
0b2f : a2 08 __ LDX #$08
0b31 : 8e 07 df STX $df07 
0b34 : 8d 08 df STA $df08 
0b37 : 8d 0a df STA $df0a 
0b3a : a9 90 __ LDA #$90
0b3c : 8d 01 df STA $df01 
0b3f : 20 b5 10 JSR $10b5 ; (stash_color_rect_to_reu.s4 + 0)
0b42 : 20 25 11 JSR $1125 ; (set_sprite_phase.s4 + 0)
0b45 : a9 01 __ LDA #$01
0b47 : 85 4a __ STA T2 + 0 
0b49 : 85 0e __ STA P1 
0b4b : a9 00 __ LDA #$00
0b4d : 85 49 __ STA T1 + 0 
0b4f : 85 10 __ STA P3 
0b51 : 20 b7 11 JSR $11b7 ; (apply_sprite_animation.s4 + 0)
.l5:
0b54 : 2c 11 d0 BIT $d011 
0b57 : 10 fb __ BPL $0b54 ; (main.l5 + 0)
.l6:
0b59 : 2c 11 d0 BIT $d011 
0b5c : 30 fb __ BMI $0b59 ; (main.l6 + 0)
.s7:
0b5e : a5 4a __ LDA T2 + 0 
0b60 : 85 0e __ STA P1 
0b62 : e6 49 __ INC T1 + 0 
0b64 : a5 49 __ LDA T1 + 0 
0b66 : 85 0f __ STA P2 
0b68 : a9 00 __ LDA #$00
0b6a : 85 10 __ STA P3 
0b6c : 20 b7 11 JSR $11b7 ; (apply_sprite_animation.s4 + 0)
0b6f : a5 0f __ LDA P2 
0b71 : 29 20 __ AND #$20
0b73 : d0 2b __ BNE $0ba0 ; (main.s11 + 0)
.s8:
0b75 : a2 c0 __ LDX #$c0
0b77 : 8e 02 df STX $df02 
0b7a : a2 6a __ LDX #$6a
0b7c : 8e 03 df STX $df03 
0b7f : 8d 04 df STA $df04 
0b82 : 8d 05 df STA $df05 
0b85 : a2 02 __ LDX #$02
0b87 : 8e 06 df STX $df06 
0b8a : a2 08 __ LDX #$08
0b8c : 8e 07 df STX $df07 
0b8f : 8d 08 df STA $df08 
0b92 : 8d 0a df STA $df0a 
0b95 : a9 91 __ LDA #$91
0b97 : 8d 01 df STA $df01 
0b9a : 20 53 13 JSR $1353 ; (draw_color_marker.s4 + 0)
0b9d : 4c a6 0b JMP $0ba6 ; (main.s9 + 0)
.s11:
0ba0 : 20 e4 0e JSR $0ee4 ; (draw_baked_marker.s4 + 0)
0ba3 : 20 cf 12 JSR $12cf ; (fetch_color_rect_from_reu.s4 + 0)
.s9:
0ba6 : a5 0f __ LDA P2 
0ba8 : c9 60 __ CMP #$60
0baa : 90 a8 __ BCC $0b54 ; (main.l5 + 0)
.s10:
0bac : a5 0e __ LDA P1 
0bae : 69 00 __ ADC #$00
0bb0 : 29 03 __ AND #$03
0bb2 : 85 4a __ STA T2 + 0 
0bb4 : 85 0d __ STA P0 
0bb6 : 20 25 11 JSR $1125 ; (set_sprite_phase.s4 + 0)
0bb9 : a5 0d __ LDA P0 
0bbb : 85 0e __ STA P1 
0bbd : a9 00 __ LDA #$00
0bbf : 85 0f __ STA P2 
0bc1 : 85 10 __ STA P3 
0bc3 : 20 b7 11 JSR $11b7 ; (apply_sprite_animation.s4 + 0)
0bc6 : a9 c0 __ LDA #$c0
0bc8 : 8d 02 df STA $df02 
0bcb : a9 6a __ LDA #$6a
0bcd : 8d 03 df STA $df03 
0bd0 : a9 00 __ LDA #$00
0bd2 : 8d 04 df STA $df04 
0bd5 : 8d 05 df STA $df05 
0bd8 : a2 02 __ LDX #$02
0bda : 8e 06 df STX $df06 
0bdd : a2 08 __ LDX #$08
0bdf : 8e 07 df STX $df07 
0be2 : 85 49 __ STA T1 + 0 
0be4 : 8d 08 df STA $df08 
0be7 : 8d 0a df STA $df0a 
0bea : a9 91 __ LDA #$91
0bec : 8d 01 df STA $df01 
0bef : 20 cf 12 JSR $12cf ; (fetch_color_rect_from_reu.s4 + 0)
0bf2 : 4c 54 0b JMP $0b54 ; (main.l5 + 0)
--------------------------------------------------------------------
DoneTrampoline: ; DoneTrampoline
0bf5 : 86 01 __ STX $01 
0bf7 : 68 __ __ PLA
0bf8 : aa __ __ TAX
0bf9 : 68 __ __ PLA
0bfa : 40 __ __ RTI
0bfb : 60 __ __ RTS
--------------------------------------------------------------------
spentry:
0bfc : __ __ __ BYT 00                                              : .
--------------------------------------------------------------------
nextIRQ:
0bfd : __ __ __ BSS	1
--------------------------------------------------------------------
rirq_count:
0bfe : __ __ __ BSS	1
--------------------------------------------------------------------
NMITrampoline: ; NMITrampoline
0c00 : 48 __ __ PHA
0c01 : 8a __ __ TXA
0c02 : 48 __ __ PHA
0c03 : a9 0b __ LDA #$0b
0c05 : 48 __ __ PHA
0c06 : a9 f5 __ LDA #$f5
0c08 : 48 __ __ PHA
0c09 : ba __ __ TSX
0c0a : bd 05 01 LDA $0105,x 
0c0d : 48 __ __ PHA
0c0e : a6 01 __ LDX $01 
0c10 : a9 36 __ LDA #$36
0c12 : 85 01 __ STA $01 
0c14 : 6c fa ff JMP ($fffa)
--------------------------------------------------------------------
IRQTrampoline: ; IRQTrampoline
0c17 : 48 __ __ PHA
0c18 : 8a __ __ TXA
0c19 : 48 __ __ PHA
0c1a : a9 0b __ LDA #$0b
0c1c : 48 __ __ PHA
0c1d : a9 f5 __ LDA #$f5
0c1f : 48 __ __ PHA
0c20 : ba __ __ TSX
0c21 : bd 05 01 LDA $0105,x 
0c24 : 48 __ __ PHA
0c25 : a6 01 __ LDX $01 
0c27 : a9 36 __ LDA #$36
0c29 : 85 01 __ STA $01 
0c2b : 6c fe ff JMP ($fffe)
--------------------------------------------------------------------
fill_bitmap: ; fill_bitmap()->void
; 376, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
0c2e : a9 00 __ LDA #$00
0c30 : 85 43 __ STA T0 + 0 
0c32 : 85 44 __ STA T0 + 1 
.l5:
0c34 : a5 43 __ LDA T0 + 0 
0c36 : 85 1b __ STA ACCU + 0 
0c38 : a5 44 __ LDA T0 + 1 
0c3a : 85 1c __ STA ACCU + 1 
0c3c : a9 28 __ LDA #$28
0c3e : 85 03 __ STA WORK + 0 
0c40 : a9 00 __ LDA #$00
0c42 : 85 04 __ STA WORK + 1 
0c44 : 20 b9 13 JSR $13b9 ; (divmod + 0)
0c47 : a5 05 __ LDA WORK + 2 
0c49 : c9 06 __ CMP #$06
0c4b : b0 1a __ BCS $0c67 ; (fill_bitmap.s6 + 0)
.s24:
0c4d : a2 80 __ LDX #$80
.s16:
0c4f : a5 43 __ LDA T0 + 0 
0c51 : 0a __ __ ASL
0c52 : 85 1b __ STA ACCU + 0 
0c54 : a5 44 __ LDA T0 + 1 
0c56 : 2a __ __ ROL
0c57 : 06 1b __ ASL ACCU + 0 
0c59 : 2a __ __ ROL
0c5a : 06 1b __ ASL ACCU + 0 
0c5c : 2a __ __ ROL
0c5d : 18 __ __ CLC
0c5e : 69 60 __ ADC #$60
0c60 : 85 1c __ STA ACCU + 1 
0c62 : 8a __ __ TXA
0c63 : a0 07 __ LDY #$07
0c65 : d0 46 __ BNE $0cad ; (fill_bitmap.l25 + 0)
.s6:
0c67 : c9 08 __ CMP #$08
0c69 : f0 30 __ BEQ $0c9b ; (fill_bitmap.s27 + 0)
.s7:
0c6b : c9 0c __ CMP #$0c
0c6d : f0 2c __ BEQ $0c9b ; (fill_bitmap.s27 + 0)
.s8:
0c6f : c9 10 __ CMP #$10
0c71 : f0 28 __ BEQ $0c9b ; (fill_bitmap.s27 + 0)
.s9:
0c73 : c9 14 __ CMP #$14
0c75 : f0 24 __ BEQ $0c9b ; (fill_bitmap.s27 + 0)
.s10:
0c77 : c9 0c __ CMP #$0c
0c79 : b0 04 __ BCS $0c7f ; (fill_bitmap.s11 + 0)
.s23:
0c7b : a2 00 __ LDX #$00
0c7d : 90 d0 __ BCC $0c4f ; (fill_bitmap.s16 + 0)
.s11:
0c7f : c9 14 __ CMP #$14
0c81 : b0 04 __ BCS $0c87 ; (fill_bitmap.s12 + 0)
.s22:
0c83 : a2 aa __ LDX #$aa
0c85 : 90 c8 __ BCC $0c4f ; (fill_bitmap.s16 + 0)
.s12:
0c87 : c9 1c __ CMP #$1c
0c89 : b0 04 __ BCS $0c8f ; (fill_bitmap.s13 + 0)
.s21:
0c8b : a2 55 __ LDX #$55
0c8d : 90 c0 __ BCC $0c4f ; (fill_bitmap.s16 + 0)
.s13:
0c8f : 29 01 __ AND #$01
0c91 : aa __ __ TAX
0c92 : a5 05 __ LDA WORK + 2 
0c94 : c9 24 __ CMP #$24
0c96 : 8a __ __ TXA
0c97 : 90 0a __ BCC $0ca3 ; (fill_bitmap.s18 + 0)
.s14:
0c99 : f0 04 __ BEQ $0c9f ; (fill_bitmap.s15 + 0)
.s27:
0c9b : a2 f0 __ LDX #$f0
0c9d : d0 b0 __ BNE $0c4f ; (fill_bitmap.s16 + 0)
.s15:
0c9f : a2 0f __ LDX #$0f
0ca1 : b0 ac __ BCS $0c4f ; (fill_bitmap.s16 + 0)
.s18:
0ca3 : f0 04 __ BEQ $0ca9 ; (fill_bitmap.s19 + 0)
.s20:
0ca5 : a2 cc __ LDX #$cc
0ca7 : 90 a6 __ BCC $0c4f ; (fill_bitmap.s16 + 0)
.s19:
0ca9 : a2 33 __ LDX #$33
0cab : 90 a2 __ BCC $0c4f ; (fill_bitmap.s16 + 0)
.l25:
0cad : 91 1b __ STA (ACCU + 0),y 
0caf : 88 __ __ DEY
0cb0 : 10 fb __ BPL $0cad ; (fill_bitmap.l25 + 0)
.s26:
0cb2 : e6 43 __ INC T0 + 0 
0cb4 : d0 02 __ BNE $0cb8 ; (fill_bitmap.s29 + 0)
.s28:
0cb6 : e6 44 __ INC T0 + 1 
.s29:
0cb8 : a5 44 __ LDA T0 + 1 
0cba : c9 03 __ CMP #$03
0cbc : f0 03 __ BEQ $0cc1 ; (fill_bitmap.s17 + 0)
0cbe : 4c 34 0c JMP $0c34 ; (fill_bitmap.l5 + 0)
.s17:
0cc1 : a5 43 __ LDA T0 + 0 
0cc3 : c9 e8 __ CMP #$e8
0cc5 : d0 f7 __ BNE $0cbe ; (fill_bitmap.s29 + 6)
.s3:
0cc7 : 60 __ __ RTS
--------------------------------------------------------------------
fill_screen_pages: ; fill_screen_pages()->void
; 414, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
0cc8 : a9 00 __ LDA #$00
0cca : 85 43 __ STA T0 + 0 
.l5:
0ccc : 0a __ __ ASL
0ccd : 0a __ __ ASL
0cce : 18 __ __ CLC
0ccf : 69 40 __ ADC #$40
0cd1 : 85 45 __ STA T1 + 1 
0cd3 : a9 00 __ LDA #$00
0cd5 : 85 46 __ STA T2 + 0 
0cd7 : 85 47 __ STA T2 + 1 
.l6:
0cd9 : 20 ec 0f JSR $0fec ; (divmod@proxy + 0)
0cdc : a5 05 __ LDA WORK + 2 
0cde : c9 06 __ CMP #$06
0ce0 : b0 0f __ BCS $0cf1 ; (fill_screen_pages.s7 + 0)
.s16:
0ce2 : 65 43 __ ADC T0 + 0 
.s15:
0ce4 : 29 07 __ AND #$07
0ce6 : aa __ __ TAX
0ce7 : a9 00 __ LDA #$00
0ce9 : 85 1c __ STA ACCU + 1 
0ceb : bc f2 0e LDY $0ef2,x ; (stripe_colors[0] + 0)
0cee : 4c 36 0d JMP $0d36 ; (fill_screen_pages.s11 + 0)
.s7:
0cf1 : 85 48 __ STA T3 + 0 
0cf3 : 20 ec 0f JSR $0fec ; (divmod@proxy + 0)
0cf6 : 18 __ __ CLC
0cf7 : a5 1b __ LDA ACCU + 0 
0cf9 : 65 43 __ ADC T0 + 0 
0cfb : 85 1b __ STA ACCU + 0 
0cfd : a5 48 __ LDA T3 + 0 
0cff : c9 08 __ CMP #$08
0d01 : f0 2d __ BEQ $0d30 ; (fill_screen_pages.s14 + 0)
.s8:
0d03 : c9 0c __ CMP #$0c
0d05 : f0 29 __ BEQ $0d30 ; (fill_screen_pages.s14 + 0)
.s9:
0d07 : c9 10 __ CMP #$10
0d09 : f0 25 __ BEQ $0d30 ; (fill_screen_pages.s14 + 0)
.s10:
0d0b : a5 1b __ LDA ACCU + 0 
0d0d : 29 07 __ AND #$07
0d0f : aa __ __ TAX
0d10 : 18 __ __ CLC
0d11 : a5 1b __ LDA ACCU + 0 
0d13 : 69 04 __ ADC #$04
0d15 : 85 1c __ STA ACCU + 1 
0d17 : a5 48 __ LDA T3 + 0 
0d19 : 4a __ __ LSR
0d1a : 4a __ __ LSR
0d1b : 4a __ __ LSR
0d1c : 18 __ __ CLC
0d1d : 65 1c __ ADC ACCU + 1 
0d1f : 29 07 __ AND #$07
0d21 : bc f2 0e LDY $0ef2,x ; (stripe_colors[0] + 0)
0d24 : aa __ __ TAX
0d25 : bd f2 0e LDA $0ef2,x ; (stripe_colors[0] + 0)
0d28 : 85 1c __ STA ACCU + 1 
0d2a : a5 48 __ LDA T3 + 0 
0d2c : c9 14 __ CMP #$14
0d2e : d0 06 __ BNE $0d36 ; (fill_screen_pages.s11 + 0)
.s14:
0d30 : 18 __ __ CLC
0d31 : 65 1b __ ADC ACCU + 0 
0d33 : 4c e4 0c JMP $0ce4 ; (fill_screen_pages.s15 + 0)
.s11:
0d36 : 98 __ __ TYA
0d37 : 0a __ __ ASL
0d38 : 0a __ __ ASL
0d39 : 0a __ __ ASL
0d3a : 0a __ __ ASL
0d3b : 05 1c __ ORA ACCU + 1 
0d3d : aa __ __ TAX
0d3e : a5 46 __ LDA T2 + 0 
0d40 : 85 1b __ STA ACCU + 0 
0d42 : 18 __ __ CLC
0d43 : a5 45 __ LDA T1 + 1 
0d45 : 65 47 __ ADC T2 + 1 
0d47 : 85 1c __ STA ACCU + 1 
0d49 : 8a __ __ TXA
0d4a : a0 00 __ LDY #$00
0d4c : 91 1b __ STA (ACCU + 0),y 
0d4e : e6 46 __ INC T2 + 0 
0d50 : d0 02 __ BNE $0d54 ; (fill_screen_pages.s18 + 0)
.s17:
0d52 : e6 47 __ INC T2 + 1 
.s18:
0d54 : a5 47 __ LDA T2 + 1 
0d56 : c9 03 __ CMP #$03
0d58 : f0 03 __ BEQ $0d5d ; (fill_screen_pages.s13 + 0)
0d5a : 4c d9 0c JMP $0cd9 ; (fill_screen_pages.l6 + 0)
.s13:
0d5d : a5 46 __ LDA T2 + 0 
0d5f : c9 e8 __ CMP #$e8
0d61 : d0 f7 __ BNE $0d5a ; (fill_screen_pages.s18 + 6)
.s12:
0d63 : 84 1f __ STY ADDR + 0 
0d65 : a5 45 __ LDA T1 + 1 
0d67 : 69 02 __ ADC #$02
0d69 : 85 20 __ STA ADDR + 1 
0d6b : a9 fd __ LDA #$fd
0d6d : a0 f8 __ LDY #$f8
0d6f : 91 1f __ STA (ADDR + 0),y 
0d71 : c8 __ __ INY
0d72 : 91 1f __ STA (ADDR + 0),y 
0d74 : c8 __ __ INY
0d75 : 91 1f __ STA (ADDR + 0),y 
0d77 : c8 __ __ INY
0d78 : 91 1f __ STA (ADDR + 0),y 
0d7a : c8 __ __ INY
0d7b : 91 1f __ STA (ADDR + 0),y 
0d7d : a8 __ __ TAY
0d7e : 91 1f __ STA (ADDR + 0),y 
0d80 : a9 fe __ LDA #$fe
0d82 : a8 __ __ TAY
0d83 : 91 1f __ STA (ADDR + 0),y 
0d85 : a9 ff __ LDA #$ff
0d87 : a8 __ __ TAY
0d88 : 91 1f __ STA (ADDR + 0),y 
0d8a : e6 43 __ INC T0 + 0 
0d8c : a5 43 __ LDA T0 + 0 
0d8e : c9 08 __ CMP #$08
0d90 : f0 03 __ BEQ $0d95 ; (fill_screen_pages.s3 + 0)
0d92 : 4c cc 0c JMP $0ccc ; (fill_screen_pages.l5 + 0)
.s3:
0d95 : 60 __ __ RTS
--------------------------------------------------------------------
init_sprites: ; init_sprites()->void
; 455, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
0d96 : a9 40 __ LDA #$40
0d98 : 85 0d __ STA P0 
0d9a : a9 14 __ LDA #$14
0d9c : 85 10 __ STA P3 
0d9e : a9 7f __ LDA #$7f
0da0 : 85 0e __ STA P1 
0da2 : a9 3e __ LDA #$3e
0da4 : 85 0f __ STA P2 
0da6 : 20 5b 0e JSR $0e5b ; (copy_sprite.s4 + 0)
0da9 : a9 80 __ LDA #$80
0dab : 85 0d __ STA P0 
0dad : a9 14 __ LDA #$14
0daf : 85 10 __ STA P3 
0db1 : a9 7d __ LDA #$7d
0db3 : 85 0f __ STA P2 
0db5 : 20 5b 0e JSR $0e5b ; (copy_sprite.s4 + 0)
0db8 : a9 c0 __ LDA #$c0
0dba : 85 0d __ STA P0 
0dbc : a9 14 __ LDA #$14
0dbe : 85 10 __ STA P3 
0dc0 : a9 bc __ LDA #$bc
0dc2 : 85 0f __ STA P2 
0dc4 : 20 5b 0e JSR $0e5b ; (copy_sprite.s4 + 0)
0dc7 : a9 80 __ LDA #$80
0dc9 : 8d 10 d0 STA $d010 
0dcc : a9 00 __ LDA #$00
0dce : 8d 15 d0 STA $d015 
0dd1 : 8d 1c d0 STA $d01c 
0dd4 : 8d 1d d0 STA $d01d 
0dd7 : 8d 17 d0 STA $d017 
0dda : 8d 1b d0 STA $d01b 
0ddd : a9 01 __ LDA #$01
0ddf : 8d 27 d0 STA $d027 
0de2 : a9 07 __ LDA #$07
0de4 : 8d 28 d0 STA $d028 
0de7 : a9 0d __ LDA #$0d
0de9 : 8d 29 d0 STA $d029 
0dec : a9 03 __ LDA #$03
0dee : 8d 2a d0 STA $d02a 
0df1 : a9 0e __ LDA #$0e
0df3 : 8d 2b d0 STA $d02b 
0df6 : a9 0a __ LDA #$0a
0df8 : 8d 2c d0 STA $d02c 
0dfb : a9 01 __ LDA #$01
0dfd : 8d 2d d0 STA $d02d 
0e00 : a9 02 __ LDA #$02
0e02 : 8d 2e d0 STA $d02e 
0e05 : a9 58 __ LDA #$58
0e07 : 8d 00 d0 STA $d000 
0e0a : a9 7e __ LDA #$7e
0e0c : 8d 01 d0 STA $d001 
0e0f : a9 70 __ LDA #$70
0e11 : 8d 02 d0 STA $d002 
0e14 : a9 7e __ LDA #$7e
0e16 : 8d 03 d0 STA $d003 
0e19 : a9 58 __ LDA #$58
0e1b : 8d 04 d0 STA $d004 
0e1e : a9 93 __ LDA #$93
0e20 : 8d 05 d0 STA $d005 
0e23 : a9 70 __ LDA #$70
0e25 : 8d 06 d0 STA $d006 
0e28 : a9 93 __ LDA #$93
0e2a : 8d 07 d0 STA $d007 
0e2d : a9 58 __ LDA #$58
0e2f : 8d 08 d0 STA $d008 
0e32 : a9 a8 __ LDA #$a8
0e34 : 8d 09 d0 STA $d009 
0e37 : a9 70 __ LDA #$70
0e39 : 8d 0a d0 STA $d00a 
0e3c : a9 a8 __ LDA #$a8
0e3e : 8d 0b d0 STA $d00b 
0e41 : a9 ac __ LDA #$ac
0e43 : 8d 0c d0 STA $d00c 
0e46 : a9 74 __ LDA #$74
0e48 : 8d 0d d0 STA $d00d 
0e4b : a9 08 __ LDA #$08
0e4d : 8d 0e d0 STA $d00e 
0e50 : a9 62 __ LDA #$62
0e52 : 8d 0f d0 STA $d00f 
0e55 : a9 c0 __ LDA #$c0
0e57 : 8d 15 d0 STA $d015 
.s3:
0e5a : 60 __ __ RTS
--------------------------------------------------------------------
copy_sprite: ; copy_sprite(u8*,const u8*)->void
; 264, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
0e5b : a0 00 __ LDY #$00
.l5:
0e5d : b1 0f __ LDA (P2),y ; (src + 0)
0e5f : 91 0d __ STA (P0),y ; (dest + 0)
0e61 : c8 __ __ INY
0e62 : c0 3f __ CPY #$3f
0e64 : d0 f7 __ BNE $0e5d ; (copy_sprite.l5 + 0)
.s6:
0e66 : a9 00 __ LDA #$00
0e68 : 91 0d __ STA (P0),y ; (dest + 0)
.s3:
0e6a : 60 __ __ RTS
--------------------------------------------------------------------
vic_setmode: ; vic_setmode(enum VicMode,const u8*,const u8*)->void
;  96, "C:/Users/marco/Desktop/C64u-Projects/c64golf/.tools/oscar64/oscar64/include/c64/vic.h"
.s4:
0e6b : a9 3b __ LDA #$3b
0e6d : 8d 11 d0 STA $d011 
0e70 : a2 08 __ LDX #$08
0e72 : 8e 16 d0 STX $d016 
0e75 : ad 00 dd LDA $dd00 
0e78 : 29 fc __ AND #$fc
0e7a : 09 02 __ ORA #$02
0e7c : 8d 00 dd STA $dd00 
0e7f : 8e 18 d0 STX $d018 
.s3:
0e82 : 60 __ __ RTS
--------------------------------------------------------------------
rirq_init_tables: ; rirq_init_tables()->void
; 482, "C:/Users/marco/Desktop/C64u-Projects/c64golf/.tools/oscar64/oscar64/include/c64/rasterirq.c"
.s4:
0e83 : a9 ff __ LDA #$ff
0e85 : 8d 0c 15 STA $150c ; (rasterIRQNext[0] + 4)
0e88 : 8d fd 0e STA $0efd ; (rasterIRQRows[0] + 3)
0e8b : 8d fc 0e STA $0efc ; (rasterIRQRows[0] + 2)
0e8e : 8d fb 0e STA $0efb ; (rasterIRQRows[0] + 1)
0e91 : 8d fa 0e STA $0efa ; (rasterIRQRows[0] + 0)
0e94 : a9 00 __ LDA #$00
0e96 : 8d fe 0e STA $0efe ; (rasterIRQRows[0] + 4)
0e99 : 8d fc 14 STA $14fc ; (rasterIRQIndex[0] + 1)
0e9c : a9 04 __ LDA #$04
0e9e : 8d fb 14 STA $14fb ; (rasterIRQIndex[0] + 0)
0ea1 : a9 03 __ LDA #$03
0ea3 : 8d ff 14 STA $14ff ; (rasterIRQIndex[0] + 4)
0ea6 : a9 02 __ LDA #$02
0ea8 : 8d fe 14 STA $14fe ; (rasterIRQIndex[0] + 3)
0eab : a9 01 __ LDA #$01
0ead : 8d fd 14 STA $14fd ; (rasterIRQIndex[0] + 2)
.s3:
0eb0 : 60 __ __ RTS
--------------------------------------------------------------------
rirq_init_io: ; rirq_init_io()->void
; 177, "C:/Users/marco/Desktop/C64u-Projects/c64golf/.tools/oscar64/oscar64/include/c64/rasterirq.h"
.s4:
0eb1 : 20 83 0e JSR $0e83 ; (rirq_init_tables.s4 + 0)
0eb4 : 78 __ __ SEI
0eb5 : a9 01 __ LDA #$01
0eb7 : 8d 1a d0 STA $d01a 
0eba : a9 00 __ LDA #$00
0ebc : 8d fe ff STA $fffe 
0ebf : a9 0f __ LDA #$0f
0ec1 : 8d ff ff STA $ffff 
0ec4 : ad 11 d0 LDA $d011 
0ec7 : 29 7f __ AND #$7f
0ec9 : 8d 11 d0 STA $d011 
0ecc : a9 ff __ LDA #$ff
0ece : 8d 12 d0 STA $d012 
.s3:
0ed1 : 60 __ __ RTS
--------------------------------------------------------------------
rirq_start: ; rirq_start()->void
; 184, "C:/Users/marco/Desktop/C64u-Projects/c64golf/.tools/oscar64/oscar64/include/c64/rasterirq.h"
.s4:
0ed2 : ad 11 d0 LDA $d011 
0ed5 : 29 7f __ AND #$7f
0ed7 : 8d 11 d0 STA $d011 
0eda : a9 64 __ LDA #$64
0edc : 8d 12 d0 STA $d012 
0edf : 0e 19 d0 ASL $d019 
0ee2 : 58 __ __ CLI
.s3:
0ee3 : 60 __ __ RTS
--------------------------------------------------------------------
draw_baked_marker: ; draw_baked_marker()->void
; 365, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
0ee4 : a2 00 __ LDX #$00
.l5:
0ee6 : bd 00 15 LDA $1500,x ; (baked_pattern[0] + 0)
0ee9 : 9d c0 6a STA $6ac0,x 
0eec : e8 __ __ INX
0eed : e0 08 __ CPX #$08
0eef : d0 f5 __ BNE $0ee6 ; (draw_baked_marker.l5 + 0)
.s3:
0ef1 : 60 __ __ RTS
--------------------------------------------------------------------
stripe_colors:
0ef2 : __ __ __ BYT 01 07 0d 03 0e 04 0a 08                         : ........
--------------------------------------------------------------------
rasterIRQRows:
0efa : __ __ __ BSS	5
--------------------------------------------------------------------
rirq_isr_ram_io: ; rirq_isr_ram_io
0f00 : 8e 42 0f STX $0f42 ; (rirq_isr_ram_io + 66)
0f03 : ae fd 0b LDX $0bfd ; (nextIRQ + 0)
0f06 : 30 3c __ BMI $0f44 ; (rirq_isr_ram_io + 68)
0f08 : 8d 40 0f STA $0f40 ; (rirq_isr_ram_io + 64)
0f0b : 8c 3e 0f STY $0f3e ; (rirq_isr_ram_io + 62)
0f0e : bd 08 15 LDA $1508,x ; (rasterIRQNext[0] + 0)
0f11 : bc fc 14 LDY $14fc,x ; (rasterIRQIndex[0] + 1)
0f14 : be 0d 15 LDX $150d,y ; (rasterIRQLow[0] + 0)
0f17 : 8e 21 0f STX $0f21 ; (rirq_isr_ram_io + 33)
0f1a : be 11 15 LDX $1511,y ; (rasterIRQHigh[0] + 0)
0f1d : 8e 22 0f STX $0f22 ; (rirq_isr_ram_io + 34)
0f20 : 20 00 00 JSR $0000 
0f23 : ee fd 0b INC $0bfd ; (nextIRQ + 0)
0f26 : ae fd 0b LDX $0bfd ; (nextIRQ + 0)
0f29 : bc 08 15 LDY $1508,x ; (rasterIRQNext[0] + 0)
0f2c : 0e 19 d0 ASL $d019 
0f2f : c0 ff __ CPY #$ff
0f31 : f0 17 __ BEQ $0f4a ; (rirq_isr_ram_io + 74)
0f33 : 88 __ __ DEY
0f34 : 8c 12 d0 STY $d012 
0f37 : 88 __ __ DEY
0f38 : cc 12 d0 CPY $d012 
0f3b : 90 d1 __ BCC $0f0e ; (rirq_isr_ram_io + 14)
0f3d : a0 00 __ LDY #$00
0f3f : a9 00 __ LDA #$00
0f41 : a2 00 __ LDX #$00
0f43 : 40 __ __ RTI
0f44 : 0e 19 d0 ASL $d019 
0f47 : 4c 41 0f JMP $0f41 ; (rirq_isr_ram_io + 65)
0f4a : ee fe 0b INC $0bfe ; (rirq_count + 0)
0f4d : ac 08 15 LDY $1508 ; (rasterIRQNext[0] + 0)
0f50 : 88 __ __ DEY
0f51 : 8c 12 d0 STY $d012 
0f54 : a2 00 __ LDX #$00
0f56 : 8e fd 0b STX $0bfd ; (nextIRQ + 0)
0f59 : f0 e2 __ BEQ $0f3d ; (rirq_isr_ram_io + 61)
0f5b : 60 __ __ RTS
--------------------------------------------------------------------
rirq_build: ; rirq_build(struct RIRQCode*,u8)->void
; 120, "C:/Users/marco/Desktop/C64u-Projects/c64golf/.tools/oscar64/oscar64/include/c64/rasterirq.h"
.s4:
0f5c : a5 0d __ LDA P0 ; (ic + 0)
0f5e : 85 1b __ STA ACCU + 0 
0f60 : a9 a0 __ LDA #$a0
0f62 : a0 01 __ LDY #$01
0f64 : 91 0d __ STA (P0),y ; (ic + 0)
0f66 : a9 00 __ LDA #$00
0f68 : c8 __ __ INY
0f69 : 91 0d __ STA (P0),y ; (ic + 0)
0f6b : a9 a2 __ LDA #$a2
0f6d : c8 __ __ INY
0f6e : 91 0d __ STA (P0),y ; (ic + 0)
0f70 : a9 00 __ LDA #$00
0f72 : c8 __ __ INY
0f73 : 91 0d __ STA (P0),y ; (ic + 0)
0f75 : a9 cd __ LDA #$cd
0f77 : c8 __ __ INY
0f78 : 91 0d __ STA (P0),y ; (ic + 0)
0f7a : a9 12 __ LDA #$12
0f7c : c8 __ __ INY
0f7d : 91 0d __ STA (P0),y ; (ic + 0)
0f7f : a9 d0 __ LDA #$d0
0f81 : c8 __ __ INY
0f82 : 91 0d __ STA (P0),y ; (ic + 0)
0f84 : a9 b0 __ LDA #$b0
0f86 : c8 __ __ INY
0f87 : 91 0d __ STA (P0),y ; (ic + 0)
0f89 : a9 fb __ LDA #$fb
0f8b : c8 __ __ INY
0f8c : 91 0d __ STA (P0),y ; (ic + 0)
0f8e : a9 8c __ LDA #$8c
0f90 : c8 __ __ INY
0f91 : 91 0d __ STA (P0),y ; (ic + 0)
0f93 : a9 00 __ LDA #$00
0f95 : c8 __ __ INY
0f96 : 91 0d __ STA (P0),y ; (ic + 0)
0f98 : c8 __ __ INY
0f99 : 91 0d __ STA (P0),y ; (ic + 0)
0f9b : a8 __ __ TAY
0f9c : a6 0e __ LDX P1 ; (ic + 1)
0f9e : 86 1c __ STX ACCU + 1 
0fa0 : a5 0f __ LDA P2 ; (size + 0)
0fa2 : 91 0d __ STA (P0),y ; (ic + 0)
0fa4 : f0 3f __ BEQ $0fe5 ; (rirq_build.s5 + 0)
.s6:
0fa6 : a0 0d __ LDY #$0d
0fa8 : c9 01 __ CMP #$01
0faa : d0 05 __ BNE $0fb1 ; (rirq_build.s7 + 0)
.s10:
0fac : a9 60 __ LDA #$60
0fae : 91 0d __ STA (P0),y ; (ic + 0)
.s3:
0fb0 : 60 __ __ RTS
.s7:
0fb1 : a9 8e __ LDA #$8e
0fb3 : 91 0d __ STA (P0),y ; (ic + 0)
0fb5 : a9 00 __ LDA #$00
0fb7 : c8 __ __ INY
0fb8 : 91 0d __ STA (P0),y ; (ic + 0)
0fba : c8 __ __ INY
0fbb : 91 0d __ STA (P0),y ; (ic + 0)
0fbd : a5 0f __ LDA P2 ; (size + 0)
0fbf : c9 03 __ CMP #$03
0fc1 : 90 17 __ BCC $0fda ; (rirq_build.s8 + 0)
.s9:
0fc3 : a9 a9 __ LDA #$a9
0fc5 : c8 __ __ INY
0fc6 : 91 0d __ STA (P0),y ; (ic + 0)
0fc8 : a9 00 __ LDA #$00
0fca : c8 __ __ INY
0fcb : 91 0d __ STA (P0),y ; (ic + 0)
0fcd : a9 8d __ LDA #$8d
0fcf : c8 __ __ INY
0fd0 : 91 0d __ STA (P0),y ; (ic + 0)
0fd2 : a9 00 __ LDA #$00
0fd4 : c8 __ __ INY
0fd5 : 91 0d __ STA (P0),y ; (ic + 0)
0fd7 : c8 __ __ INY
0fd8 : 91 0d __ STA (P0),y ; (ic + 0)
.s8:
0fda : 98 __ __ TYA
0fdb : 18 __ __ CLC
0fdc : 65 0d __ ADC P0 ; (ic + 0)
0fde : 85 1b __ STA ACCU + 0 
0fe0 : 90 01 __ BCC $0fe3 ; (rirq_build.s12 + 0)
.s11:
0fe2 : e8 __ __ INX
.s12:
0fe3 : 86 1c __ STX ACCU + 1 
.s5:
0fe5 : a9 60 __ LDA #$60
0fe7 : a0 01 __ LDY #$01
0fe9 : 91 1b __ STA (ACCU + 0),y 
0feb : 60 __ __ RTS
--------------------------------------------------------------------
divmod@proxy: ; divmod@proxy
0fec : a9 28 __ LDA #$28
0fee : 85 03 __ STA WORK + 0 
0ff0 : a9 00 __ LDA #$00
0ff2 : 85 04 __ STA WORK + 1 
0ff4 : a5 46 __ LDA $46 
0ff6 : 85 1b __ STA ACCU + 0 
0ff8 : a5 47 __ LDA $47 
0ffa : 85 1c __ STA ACCU + 1 
0ffc : 4c b9 13 JMP $13b9 ; (divmod + 0)
--------------------------------------------------------------------
d011_d012sync_d018_stripe_kernel: ; d011_d012sync_d018_stripe_kernel
1000 : a2 00 __ LDX #$00
1002 : ad 12 d0 LDA $d012 
1005 : 29 07 __ AND #$07
1007 : 09 38 __ ORA #$38
1009 : 8d 11 d0 STA $d011 
100c : 8a __ __ TXA
100d : 29 07 __ AND #$07
100f : 0a __ __ ASL
1010 : 0a __ __ ASL
1011 : 0a __ __ ASL
1012 : 0a __ __ ASL
1013 : 09 08 __ ORA #$08
1015 : 8d 18 d0 STA $d018 
1018 : 8a __ __ TXA
1019 : 29 07 __ AND #$07
101b : 09 08 __ ORA #$08
101d : 8d 20 d0 STA $d020 
1020 : ad 12 d0 LDA $d012 
1023 : cd 12 d0 CMP $d012 
1026 : f0 fb __ BEQ $1023 ; (d011_d012sync_d018_stripe_kernel + 35)
1028 : e8 __ __ INX
1029 : e0 50 __ CPX #$50
102b : d0 d5 __ BNE $1002 ; (d011_d012sync_d018_stripe_kernel + 2)
102d : a9 08 __ LDA #$08
102f : 8d 18 d0 STA $d018 
1032 : a9 3b __ LDA #$3b
1034 : 8d 11 d0 STA $d011 
1037 : a9 06 __ LDA #$06
1039 : 8d 20 d0 STA $d020 
103c : 60 __ __ RTS
--------------------------------------------------------------------
rirq_sort: ; rirq_sort(bool)->void
; 192, "C:/Users/marco/Desktop/C64u-Projects/c64golf/.tools/oscar64/oscar64/include/c64/rasterirq.h"
.s4:
103d : a9 ff __ LDA #$ff
103f : 8d fd 0b STA $0bfd ; (nextIRQ + 0)
1042 : ae fc 14 LDX $14fc ; (rasterIRQIndex[0] + 1)
1045 : bd fa 0e LDA $0efa,x ; (rasterIRQRows[0] + 0)
1048 : 85 1c __ STA ACCU + 1 
104a : a2 02 __ LDX #$02
.l5:
104c : bc fb 14 LDY $14fb,x ; (rasterIRQIndex[0] + 0)
104f : b9 fa 0e LDA $0efa,y ; (rasterIRQRows[0] + 0)
1052 : c5 1c __ CMP ACCU + 1 
1054 : 90 04 __ BCC $105a ; (rirq_sort.s10 + 0)
.s6:
1056 : 85 1c __ STA ACCU + 1 
1058 : b0 24 __ BCS $107e ; (rirq_sort.s7 + 0)
.s10:
105a : 86 1d __ STX ACCU + 2 
105c : 84 1e __ STY ACCU + 3 
105e : 85 1b __ STA ACCU + 0 
1060 : bd fa 14 LDA $14fa,x ; (sprite_flag_placeholder[0] + 62)
1063 : 9d fb 14 STA $14fb,x ; (rasterIRQIndex[0] + 0)
1066 : 90 05 __ BCC $106d ; (rirq_sort.l11 + 0)
.s13:
1068 : 98 __ __ TYA
1069 : 9d fa 14 STA $14fa,x ; (sprite_flag_placeholder[0] + 62)
106c : ca __ __ DEX
.l11:
106d : a5 1b __ LDA ACCU + 0 
106f : bc f9 14 LDY $14f9,x ; (sprite_flag_placeholder[0] + 61)
1072 : d9 fa 0e CMP $0efa,y ; (rasterIRQRows[0] + 0)
1075 : 90 f1 __ BCC $1068 ; (rirq_sort.s13 + 0)
.s12:
1077 : a5 1e __ LDA ACCU + 3 
1079 : 9d fa 14 STA $14fa,x ; (sprite_flag_placeholder[0] + 62)
107c : a6 1d __ LDX ACCU + 2 
.s7:
107e : e8 __ __ INX
107f : e0 05 __ CPX #$05
1081 : 90 c9 __ BCC $104c ; (rirq_sort.l5 + 0)
.s8:
1083 : ae fc 14 LDX $14fc ; (rasterIRQIndex[0] + 1)
1086 : bc fa 0e LDY $0efa,x ; (rasterIRQRows[0] + 0)
1089 : 8c 08 15 STY $1508 ; (rasterIRQNext[0] + 0)
108c : ae fd 14 LDX $14fd ; (rasterIRQIndex[0] + 2)
108f : bd fa 0e LDA $0efa,x ; (rasterIRQRows[0] + 0)
1092 : 8d 09 15 STA $1509 ; (rasterIRQNext[0] + 1)
1095 : ae fe 14 LDX $14fe ; (rasterIRQIndex[0] + 3)
1098 : bd fa 0e LDA $0efa,x ; (rasterIRQRows[0] + 0)
109b : 8d 0a 15 STA $150a ; (rasterIRQNext[0] + 2)
109e : ae ff 14 LDX $14ff ; (rasterIRQIndex[0] + 4)
10a1 : bd fa 0e LDA $0efa,x ; (rasterIRQRows[0] + 0)
10a4 : 8d 0b 15 STA $150b ; (rasterIRQNext[0] + 3)
10a7 : c0 ff __ CPY #$ff
10a9 : f0 09 __ BEQ $10b4 ; (rirq_sort.s3 + 0)
.s9:
10ab : 88 __ __ DEY
10ac : 8c 12 d0 STY $d012 
10af : a9 00 __ LDA #$00
10b1 : 8d fd 0b STA $0bfd ; (nextIRQ + 0)
.s3:
10b4 : 60 __ __ RTS
--------------------------------------------------------------------
stash_color_rect_to_reu: ; stash_color_rect_to_reu()->void
; 328, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
10b5 : a9 00 __ LDA #$00
10b7 : 85 1b __ STA ACCU + 0 
10b9 : a2 0c __ LDX #$0c
10bb : 86 43 __ STX T1 + 0 
.l5:
10bd : 0a __ __ ASL
10be : 0a __ __ ASL
10bf : 18 __ __ CLC
10c0 : 69 41 __ ADC #$41
10c2 : 85 44 __ STA T1 + 1 
10c4 : a5 1b __ LDA ACCU + 0 
10c6 : 0a __ __ ASL
10c7 : 0a __ __ ASL
10c8 : 0a __ __ ASL
10c9 : aa __ __ TAX
10ca : a0 00 __ LDY #$00
.l6:
10cc : b1 43 __ LDA (T1 + 0),y 
10ce : 9d 00 30 STA $3000,x 
10d1 : c8 __ __ INY
10d2 : b1 43 __ LDA (T1 + 0),y 
10d4 : 9d 01 30 STA $3001,x 
10d7 : c8 __ __ INY
10d8 : b1 43 __ LDA (T1 + 0),y 
10da : 9d 02 30 STA $3002,x 
10dd : c8 __ __ INY
10de : b1 43 __ LDA (T1 + 0),y 
10e0 : 9d 03 30 STA $3003,x 
10e3 : 8a __ __ TXA
10e4 : 18 __ __ CLC
10e5 : 69 04 __ ADC #$04
10e7 : aa __ __ TAX
10e8 : 98 __ __ TYA
10e9 : 18 __ __ CLC
10ea : 69 25 __ ADC #$25
10ec : a8 __ __ TAY
10ed : c0 50 __ CPY #$50
10ef : d0 db __ BNE $10cc ; (stash_color_rect_to_reu.l6 + 0)
.s7:
10f1 : e6 1b __ INC ACCU + 0 
10f3 : a5 1b __ LDA ACCU + 0 
10f5 : c9 08 __ CMP #$08
10f7 : d0 c4 __ BNE $10bd ; (stash_color_rect_to_reu.l5 + 0)
.s8:
10f9 : a9 00 __ LDA #$00
10fb : 8d 02 df STA $df02 
10fe : a9 30 __ LDA #$30
1100 : 8d 03 df STA $df03 
1103 : a9 00 __ LDA #$00
1105 : 8d 04 df STA $df04 
1108 : a9 01 __ LDA #$01
110a : 8d 05 df STA $df05 
110d : a9 02 __ LDA #$02
110f : 8d 06 df STA $df06 
1112 : a9 40 __ LDA #$40
1114 : 8d 07 df STA $df07 
1117 : a9 00 __ LDA #$00
1119 : 8d 08 df STA $df08 
111c : 8d 0a df STA $df0a 
111f : a9 90 __ LDA #$90
1121 : 8d 01 df STA $df01 
.s3:
1124 : 60 __ __ RTS
--------------------------------------------------------------------
set_sprite_phase: ; set_sprite_phase(u8)->void
; 515, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
1125 : a9 00 __ LDA #$00
1127 : 8d 10 d0 STA $d010 
112a : 8d 15 d0 STA $d015 
112d : a5 0d __ LDA P0 ; (phase + 0)
112f : c9 01 __ CMP #$01
1131 : d0 09 __ BNE $113c ; (set_sprite_phase.s5 + 0)
.s11:
1133 : 20 7a 11 JSR $117a ; (set_golfer_layout.s4 + 0)
1136 : a9 3f __ LDA #$3f
.s3:
1138 : 8d 15 d0 STA $d015 
113b : 60 __ __ RTS
.s5:
113c : aa __ __ TAX
113d : d0 1d __ BNE $115c ; (set_sprite_phase.s6 + 0)
.s10:
113f : a9 ac __ LDA #$ac
1141 : 8d 0c d0 STA $d00c 
1144 : a9 74 __ LDA #$74
.s8:
1146 : 8d 0d d0 STA $d00d 
1149 : a9 80 __ LDA #$80
114b : 8d 10 d0 STA $d010 
114e : a9 08 __ LDA #$08
1150 : 8d 0e d0 STA $d00e 
1153 : a9 62 __ LDA #$62
1155 : 8d 0f d0 STA $d00f 
1158 : a9 c0 __ LDA #$c0
115a : d0 dc __ BNE $1138 ; (set_sprite_phase.s3 + 0)
.s6:
115c : c9 02 __ CMP #$02
115e : d0 11 __ BNE $1171 ; (set_sprite_phase.s7 + 0)
.s9:
1160 : 20 7a 11 JSR $117a ; (set_golfer_layout.s4 + 0)
1163 : a9 b8 __ LDA #$b8
1165 : 8d 0c d0 STA $d00c 
1168 : a9 78 __ LDA #$78
116a : 8d 0d d0 STA $d00d 
116d : a9 7f __ LDA #$7f
116f : d0 c7 __ BNE $1138 ; (set_sprite_phase.s3 + 0)
.s7:
1171 : a9 ec __ LDA #$ec
1173 : 8d 0c d0 STA $d00c 
1176 : a9 52 __ LDA #$52
1178 : d0 cc __ BNE $1146 ; (set_sprite_phase.s8 + 0)
--------------------------------------------------------------------
set_golfer_layout: ; set_golfer_layout()->void
; 499, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
117a : a9 58 __ LDA #$58
117c : 8d 00 d0 STA $d000 
117f : a9 7e __ LDA #$7e
1181 : 8d 01 d0 STA $d001 
1184 : a9 70 __ LDA #$70
1186 : 8d 02 d0 STA $d002 
1189 : a9 7e __ LDA #$7e
118b : 8d 03 d0 STA $d003 
118e : a9 58 __ LDA #$58
1190 : 8d 04 d0 STA $d004 
1193 : a9 93 __ LDA #$93
1195 : 8d 05 d0 STA $d005 
1198 : a9 70 __ LDA #$70
119a : 8d 06 d0 STA $d006 
119d : a9 93 __ LDA #$93
119f : 8d 07 d0 STA $d007 
11a2 : a9 58 __ LDA #$58
11a4 : 8d 08 d0 STA $d008 
11a7 : a9 a8 __ LDA #$a8
11a9 : 8d 09 d0 STA $d009 
11ac : a9 70 __ LDA #$70
11ae : 8d 0a d0 STA $d00a 
11b1 : a9 a8 __ LDA #$a8
11b3 : 8d 0b d0 STA $d00b 
.s3:
11b6 : 60 __ __ RTS
--------------------------------------------------------------------
apply_sprite_animation: ; apply_sprite_animation(u8,u16)->void
; 638, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
11b7 : a5 0f __ LDA P2 ; (frame + 0)
11b9 : 46 10 __ LSR P3 ; (frame + 1)
11bb : 6a __ __ ROR
11bc : 46 10 __ LSR P3 ; (frame + 1)
11be : 6a __ __ ROR
11bf : 46 10 __ LSR P3 ; (frame + 1)
11c1 : 6a __ __ ROR
11c2 : 85 43 __ STA T2 + 0 
11c4 : 18 __ __ CLC
11c5 : 65 0e __ ADC P1 ; (phase + 0)
11c7 : 29 03 __ AND #$03
11c9 : 85 44 __ STA T3 + 0 
11cb : a5 0e __ LDA P1 ; (phase + 0)
11cd : c9 01 __ CMP #$01
11cf : f0 40 __ BEQ $1211 ; (apply_sprite_animation.s10 + 0)
.s5:
11d1 : c9 02 __ CMP #$02
11d3 : f0 3c __ BEQ $1211 ; (apply_sprite_animation.s10 + 0)
.s6:
11d5 : c9 03 __ CMP #$03
11d7 : f0 0e __ BEQ $11e7 ; (apply_sprite_animation.s8 + 0)
.s7:
11d9 : 20 7a 11 JSR $117a ; (set_golfer_layout.s4 + 0)
11dc : a9 00 __ LDA #$00
11de : 20 a1 12 JSR $12a1 ; (set_golfer_colors.s4 + 0)
11e1 : a9 01 __ LDA #$01
.s12:
11e3 : 8d 2d d0 STA $d02d 
.s3:
11e6 : 60 __ __ RTS
.s8:
11e7 : 20 7a 11 JSR $117a ; (set_golfer_layout.s4 + 0)
11ea : a9 00 __ LDA #$00
11ec : 20 a1 12 JSR $12a1 ; (set_golfer_colors.s4 + 0)
11ef : a5 0f __ LDA P2 ; (frame + 0)
11f1 : 29 7e __ AND #$7e
11f3 : 4a __ __ LSR
11f4 : 69 c4 __ ADC #$c4
11f6 : 8d 0c d0 STA $d00c 
11f9 : a5 43 __ LDA T2 + 0 
11fb : 29 0f __ AND #$0f
11fd : 18 __ __ CLC
11fe : 69 4c __ ADC #$4c
.s9:
1200 : 8d 0d d0 STA $d00d 
1203 : 18 __ __ CLC
1204 : a5 44 __ LDA T3 + 0 
1206 : 69 06 __ ADC #$06
1208 : 29 07 __ AND #$07
120a : aa __ __ TAX
120b : bd f2 0e LDA $0ef2,x ; (stripe_colors[0] + 0)
120e : 4c e3 11 JMP $11e3 ; (apply_sprite_animation.s12 + 0)
.s10:
1211 : a5 44 __ LDA T3 + 0 
1213 : 85 0d __ STA P0 
1215 : 20 39 12 JSR $1239 ; (set_golfer_layout_anim.s4 + 0)
1218 : a5 0d __ LDA P0 
121a : 20 a1 12 JSR $12a1 ; (set_golfer_colors.s4 + 0)
121d : a5 0e __ LDA P1 ; (phase + 0)
121f : c9 02 __ CMP #$02
1221 : d0 c3 __ BNE $11e6 ; (apply_sprite_animation.s3 + 0)
.s11:
1223 : a5 0f __ LDA P2 ; (frame + 0)
1225 : 29 3c __ AND #$3c
1227 : 4a __ __ LSR
1228 : 4a __ __ LSR
1229 : 69 b4 __ ADC #$b4
122b : 8d 0c d0 STA $d00c 
122e : a5 43 __ LDA T2 + 0 
1230 : 29 07 __ AND #$07
1232 : 49 ff __ EOR #$ff
1234 : 69 7b __ ADC #$7b
1236 : 4c 00 12 JMP $1200 ; (apply_sprite_animation.s9 + 0)
--------------------------------------------------------------------
set_golfer_layout_anim: ; set_golfer_layout_anim(u8)->void
; 584, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
1239 : 29 03 __ AND #$03
123b : c9 02 __ CMP #$02
123d : d0 0e __ BNE $124d ; (set_golfer_layout_anim.s5 + 0)
.s10:
123f : a9 78 __ LDA #$78
1241 : 85 1b __ STA ACCU + 0 
1243 : 85 1c __ STA ACCU + 1 
1245 : a9 60 __ LDA #$60
1247 : a2 50 __ LDX #$50
1249 : a0 68 __ LDY #$68
124b : d0 21 __ BNE $126e ; (set_golfer_layout_anim.s11 + 0)
.s5:
124d : 90 4c __ BCC $129b ; (set_golfer_layout_anim.s9 + 0)
.s6:
124f : c9 03 __ CMP #$03
1251 : d0 10 __ BNE $1263 ; (set_golfer_layout_anim.s7 + 0)
.s8:
1253 : a9 74 __ LDA #$74
1255 : 85 1b __ STA ACCU + 0 
1257 : a9 7b __ LDA #$7b
1259 : 85 1c __ STA ACCU + 1 
125b : a9 5c __ LDA #$5c
125d : a2 54 __ LDX #$54
125f : a0 6c __ LDY #$6c
1261 : d0 0b __ BNE $126e ; (set_golfer_layout_anim.s11 + 0)
.s7:
1263 : a0 70 __ LDY #$70
1265 : 84 1b __ STY ACCU + 0 
1267 : a9 7e __ LDA #$7e
1269 : 85 1c __ STA ACCU + 1 
126b : a9 58 __ LDA #$58
126d : aa __ __ TAX
.s11:
126e : 8d 00 d0 STA $d000 
1271 : 8d 04 d0 STA $d004 
1274 : a5 1c __ LDA ACCU + 1 
1276 : 8d 01 d0 STA $d001 
1279 : 8d 03 d0 STA $d003 
127c : a5 1b __ LDA ACCU + 0 
127e : 8d 02 d0 STA $d002 
1281 : 8d 06 d0 STA $d006 
1284 : a9 93 __ LDA #$93
1286 : 8d 05 d0 STA $d005 
1289 : 8d 07 d0 STA $d007 
128c : 8e 08 d0 STX $d008 
128f : a9 a8 __ LDA #$a8
1291 : 8d 09 d0 STA $d009 
1294 : 8c 0a d0 STY $d00a 
1297 : 8d 0b d0 STA $d00b 
.s3:
129a : 60 __ __ RTS
.s9:
129b : c9 01 __ CMP #$01
129d : d0 c4 __ BNE $1263 ; (set_golfer_layout_anim.s7 + 0)
129f : f0 b2 __ BEQ $1253 ; (set_golfer_layout_anim.s8 + 0)
--------------------------------------------------------------------
set_golfer_colors: ; set_golfer_colors(u8)->void
; 626, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
12a1 : 29 03 __ AND #$03
12a3 : aa __ __ TAX
12a4 : bc f2 0e LDY $0ef2,x ; (stripe_colors[0] + 0)
12a7 : 8c 27 d0 STY $d027 
12aa : bc f3 0e LDY $0ef3,x ; (stripe_colors[0] + 1)
12ad : 8c 28 d0 STY $d028 
12b0 : bc f4 0e LDY $0ef4,x ; (stripe_colors[0] + 2)
12b3 : 8c 29 d0 STY $d029 
12b6 : bc f5 0e LDY $0ef5,x ; (stripe_colors[0] + 3)
12b9 : 8c 2a d0 STY $d02a 
12bc : bc f6 0e LDY $0ef6,x ; (stripe_colors[0] + 4)
12bf : 8c 2b d0 STY $d02b 
12c2 : 18 __ __ CLC
12c3 : 69 05 __ ADC #$05
12c5 : 29 07 __ AND #$07
12c7 : aa __ __ TAX
12c8 : bd f2 0e LDA $0ef2,x ; (stripe_colors[0] + 0)
12cb : 8d 2c d0 STA $d02c 
.s3:
12ce : 60 __ __ RTS
--------------------------------------------------------------------
fetch_color_rect_from_reu: ; fetch_color_rect_from_reu()->void
; 334, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
12cf : a9 00 __ LDA #$00
12d1 : 8d 02 df STA $df02 
12d4 : a9 30 __ LDA #$30
12d6 : 8d 03 df STA $df03 
12d9 : a9 00 __ LDA #$00
12db : 8d 04 df STA $df04 
12de : a9 01 __ LDA #$01
12e0 : 8d 05 df STA $df05 
12e3 : a9 02 __ LDA #$02
12e5 : 8d 06 df STA $df06 
12e8 : a9 40 __ LDA #$40
12ea : 8d 07 df STA $df07 
12ed : a9 00 __ LDA #$00
12ef : 8d 08 df STA $df08 
12f2 : 8d 0a df STA $df0a 
12f5 : a2 91 __ LDX #$91
12f7 : 8e 01 df STX $df01 
12fa : 85 1b __ STA ACCU + 0 
.l5:
12fc : 0a __ __ ASL
12fd : 0a __ __ ASL
12fe : 18 __ __ CLC
12ff : 69 41 __ ADC #$41
1301 : 85 44 __ STA T1 + 1 
1303 : a5 1b __ LDA ACCU + 0 
1305 : 0a __ __ ASL
1306 : 0a __ __ ASL
1307 : 0a __ __ ASL
1308 : 85 1c __ STA ACCU + 1 
130a : a9 0c __ LDA #$0c
130c : 85 43 __ STA T1 + 0 
130e : a2 02 __ LDX #$02
1310 : 18 __ __ CLC
.l6:
1311 : a4 1c __ LDY ACCU + 1 
1313 : b9 00 30 LDA $3000,y 
1316 : a0 00 __ LDY #$00
1318 : 91 43 __ STA (T1 + 0),y 
131a : a4 1c __ LDY ACCU + 1 
131c : b9 01 30 LDA $3001,y 
131f : a0 01 __ LDY #$01
1321 : 91 43 __ STA (T1 + 0),y 
1323 : a4 1c __ LDY ACCU + 1 
1325 : b9 02 30 LDA $3002,y 
1328 : a0 02 __ LDY #$02
132a : 91 43 __ STA (T1 + 0),y 
132c : a4 1c __ LDY ACCU + 1 
132e : b9 03 30 LDA $3003,y 
1331 : a0 03 __ LDY #$03
1333 : 91 43 __ STA (T1 + 0),y 
1335 : a5 1c __ LDA ACCU + 1 
1337 : 69 04 __ ADC #$04
1339 : 85 1c __ STA ACCU + 1 
133b : 18 __ __ CLC
133c : a5 43 __ LDA T1 + 0 
133e : 69 28 __ ADC #$28
1340 : 85 43 __ STA T1 + 0 
1342 : 90 03 __ BCC $1347 ; (fetch_color_rect_from_reu.s9 + 0)
.s8:
1344 : e6 44 __ INC T1 + 1 
1346 : 18 __ __ CLC
.s9:
1347 : ca __ __ DEX
1348 : d0 c7 __ BNE $1311 ; (fetch_color_rect_from_reu.l6 + 0)
.s7:
134a : e6 1b __ INC ACCU + 0 
134c : a5 1b __ LDA ACCU + 0 
134e : c9 08 __ CMP #$08
1350 : d0 aa __ BNE $12fc ; (fetch_color_rect_from_reu.l5 + 0)
.s3:
1352 : 60 __ __ RTS
--------------------------------------------------------------------
draw_color_marker: ; draw_color_marker()->void
; 340, "C:/Users/marco/Desktop/C64u-Projects/c64golf/src/c64/game/afli_reu_color_4x2_restore_probe.c"
.s4:
1353 : a9 00 __ LDA #$00
1355 : 85 1b __ STA ACCU + 0 
.l5:
1357 : 85 1c __ STA ACCU + 1 
1359 : 0a __ __ ASL
135a : 0a __ __ ASL
135b : 18 __ __ CLC
135c : 69 41 __ ADC #$41
135e : 85 44 __ STA T1 + 1 
1360 : a9 0c __ LDA #$0c
1362 : 85 43 __ STA T1 + 0 
1364 : a9 00 __ LDA #$00
1366 : 85 1d __ STA ACCU + 2 
.l6:
1368 : a5 1c __ LDA ACCU + 1 
136a : 85 1e __ STA ACCU + 3 
136c : a5 1d __ LDA ACCU + 2 
136e : 85 45 __ STA T5 + 0 
1370 : a0 00 __ LDY #$00
.l8:
1372 : a5 45 __ LDA T5 + 0 
1374 : 4a __ __ LSR
1375 : a9 00 __ LDA #$00
1377 : 69 ff __ ADC #$ff
1379 : 29 01 __ AND #$01
137b : 85 46 __ STA T7 + 0 
137d : 18 __ __ CLC
137e : a5 1e __ LDA ACCU + 3 
1380 : 69 02 __ ADC #$02
1382 : 85 1e __ STA ACCU + 3 
1384 : 29 07 __ AND #$07
1386 : aa __ __ TAX
1387 : bd f2 0e LDA $0ef2,x ; (stripe_colors[0] + 0)
138a : 0a __ __ ASL
138b : 0a __ __ ASL
138c : 0a __ __ ASL
138d : 0a __ __ ASL
138e : 05 46 __ ORA T7 + 0 
1390 : 91 43 __ STA (T1 + 0),y 
1392 : c6 1e __ DEC ACCU + 3 
1394 : e6 45 __ INC T5 + 0 
1396 : c8 __ __ INY
1397 : c0 04 __ CPY #$04
1399 : d0 d7 __ BNE $1372 ; (draw_color_marker.l8 + 0)
.s9:
139b : e6 1c __ INC ACCU + 1 
139d : 18 __ __ CLC
139e : a5 43 __ LDA T1 + 0 
13a0 : 69 28 __ ADC #$28
13a2 : 85 43 __ STA T1 + 0 
13a4 : 90 02 __ BCC $13a8 ; (draw_color_marker.s11 + 0)
.s10:
13a6 : e6 44 __ INC T1 + 1 
.s11:
13a8 : e6 1d __ INC ACCU + 2 
13aa : a5 1d __ LDA ACCU + 2 
13ac : c9 02 __ CMP #$02
13ae : d0 b8 __ BNE $1368 ; (draw_color_marker.l6 + 0)
.s7:
13b0 : e6 1b __ INC ACCU + 0 
13b2 : a5 1b __ LDA ACCU + 0 
13b4 : c9 08 __ CMP #$08
13b6 : d0 9f __ BNE $1357 ; (draw_color_marker.l5 + 0)
.s3:
13b8 : 60 __ __ RTS
--------------------------------------------------------------------
divmod: ; divmod
13b9 : a5 1c __ LDA ACCU + 1 
13bb : d0 31 __ BNE $13ee ; (divmod + 53)
13bd : a5 04 __ LDA WORK + 1 
13bf : d0 1e __ BNE $13df ; (divmod + 38)
13c1 : 85 06 __ STA WORK + 3 
13c3 : a2 04 __ LDX #$04
13c5 : 06 1b __ ASL ACCU + 0 
13c7 : 2a __ __ ROL
13c8 : c5 03 __ CMP WORK + 0 
13ca : 90 02 __ BCC $13ce ; (divmod + 21)
13cc : e5 03 __ SBC WORK + 0 
13ce : 26 1b __ ROL ACCU + 0 
13d0 : 2a __ __ ROL
13d1 : c5 03 __ CMP WORK + 0 
13d3 : 90 02 __ BCC $13d7 ; (divmod + 30)
13d5 : e5 03 __ SBC WORK + 0 
13d7 : 26 1b __ ROL ACCU + 0 
13d9 : ca __ __ DEX
13da : d0 eb __ BNE $13c7 ; (divmod + 14)
13dc : 85 05 __ STA WORK + 2 
13de : 60 __ __ RTS
13df : a5 1b __ LDA ACCU + 0 
13e1 : 85 05 __ STA WORK + 2 
13e3 : a5 1c __ LDA ACCU + 1 
13e5 : 85 06 __ STA WORK + 3 
13e7 : a9 00 __ LDA #$00
13e9 : 85 1b __ STA ACCU + 0 
13eb : 85 1c __ STA ACCU + 1 
13ed : 60 __ __ RTS
13ee : a5 04 __ LDA WORK + 1 
13f0 : d0 1f __ BNE $1411 ; (divmod + 88)
13f2 : a5 03 __ LDA WORK + 0 
13f4 : 30 1b __ BMI $1411 ; (divmod + 88)
13f6 : a9 00 __ LDA #$00
13f8 : 85 06 __ STA WORK + 3 
13fa : a2 10 __ LDX #$10
13fc : 06 1b __ ASL ACCU + 0 
13fe : 26 1c __ ROL ACCU + 1 
1400 : 2a __ __ ROL
1401 : c5 03 __ CMP WORK + 0 
1403 : 90 02 __ BCC $1407 ; (divmod + 78)
1405 : e5 03 __ SBC WORK + 0 
1407 : 26 1b __ ROL ACCU + 0 
1409 : 26 1c __ ROL ACCU + 1 
140b : ca __ __ DEX
140c : d0 f2 __ BNE $1400 ; (divmod + 71)
140e : 85 05 __ STA WORK + 2 
1410 : 60 __ __ RTS
1411 : a9 00 __ LDA #$00
1413 : 85 05 __ STA WORK + 2 
1415 : 85 06 __ STA WORK + 3 
1417 : 84 02 __ STY $02 
1419 : a0 10 __ LDY #$10
141b : 18 __ __ CLC
141c : 26 1b __ ROL ACCU + 0 
141e : 26 1c __ ROL ACCU + 1 
1420 : 26 05 __ ROL WORK + 2 
1422 : 26 06 __ ROL WORK + 3 
1424 : 38 __ __ SEC
1425 : a5 05 __ LDA WORK + 2 
1427 : e5 03 __ SBC WORK + 0 
1429 : aa __ __ TAX
142a : a5 06 __ LDA WORK + 3 
142c : e5 04 __ SBC WORK + 1 
142e : 90 04 __ BCC $1434 ; (divmod + 123)
1430 : 86 05 __ STX WORK + 2 
1432 : 85 06 __ STA WORK + 3 
1434 : 88 __ __ DEY
1435 : d0 e5 __ BNE $141c ; (divmod + 99)
1437 : 26 1b __ ROL ACCU + 0 
1439 : 26 1c __ ROL ACCU + 1 
143b : a4 02 __ LDY $02 
143d : 60 __ __ RTS
--------------------------------------------------------------------
sprite_golfer_placeholder:
143e : __ __ __ BYT 00 3c 00 00 7e 00 00 7e 00 00 18 00 00 7e 00 01 : .<..~..~.....~..
144e : __ __ __ BYT ff 80 03 ff c0 03 ff c0 01 ff 80 00 ff 00 00 7e : ...............~
145e : __ __ __ BYT 00 00 7e 00 00 7e 00 00 66 00 00 66 00 00 e7 00 : ..~..~..f..f....
146e : __ __ __ BYT 01 c3 80 03 81 c0 07 00 e0 0e 00 70 1c 00 38    : ...........p..8
--------------------------------------------------------------------
sprite_ball_placeholder:
147d : __ __ __ BYT 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 : ................
148d : __ __ __ BYT 00 00 00 18 00 00 3c 00 00 7e 00 00 7e 00 00 7e : ......<..~..~..~
149d : __ __ __ BYT 00 00 3c 00 00 18 00 00 00 00 00 00 00 00 00 00 : ..<.............
14ad : __ __ __ BYT 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00    : ...............
--------------------------------------------------------------------
sprite_flag_placeholder:
14bc : __ __ __ BYT 00 10 00 00 1f f0 00 1f e0 00 1f c0 00 1f 80 00 : ................
14cc : __ __ __ BYT 1f 00 00 10 00 00 10 00 00 10 00 00 10 00 00 10 : ................
14dc : __ __ __ BYT 00 00 10 00 00 10 00 00 10 00 00 10 00 00 10 00 : ................
14ec : __ __ __ BYT 00 10 00 00 10 00 00 7c 00 00 fe 00 01 ff 00    : .......|.......
--------------------------------------------------------------------
rasterIRQIndex:
14fb : __ __ __ BSS	5
--------------------------------------------------------------------
baked_pattern:
1500 : __ __ __ BYT ff 81 bd a5 a5 bd 81 ff                         : ........
--------------------------------------------------------------------
rasterIRQNext:
1508 : __ __ __ BSS	5
--------------------------------------------------------------------
rasterIRQLow:
150d : __ __ __ BSS	4
--------------------------------------------------------------------
rasterIRQHigh:
1511 : __ __ __ BSS	4
--------------------------------------------------------------------
top_irq:
1515 : __ __ __ BSS	32
--------------------------------------------------------------------
kernel_irq:
1535 : __ __ __ BSS	32
--------------------------------------------------------------------
bottom_irq:
1555 : __ __ __ BSS	32
--------------------------------------------------------------------
final_irq:
1575 : __ __ __ BSS	32
