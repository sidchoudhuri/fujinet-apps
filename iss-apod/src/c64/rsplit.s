;
; ISS tracker and APOD for the C64 Ultimate
; Sid Choudhuri (m0nde). GPL-3.0-or-later.
;
; Raster split for the picture of the day: multicolour for the picture,
; hi-res for the title on the top character row and the keys on the bottom
; one. Two raster interrupts: at line 58 (end of row 0) multicolour on, at
; line 242 (end of row 23) multicolour off. The KERNAL's timer interrupt
; still runs (keyboard, clock).
;

        .export _rsplit_on, _rsplit_off

TOPLINE    = 58
BOTTOMLINE = 242

        .bss
old_irq:   .res 2
installed: .res 1

        .code

_rsplit_on:
        lda installed
        bne @done
        sei
        lda $0314
        sta old_irq
        lda $0315
        sta old_irq+1
        lda #<irq
        sta $0314
        lda #>irq
        sta $0315
        lda #TOPLINE
        sta $d012
        lda $d011
        and #$7f                ; raster line below 256
        sta $d011
        lda #$01
        sta $d019               ; clear a pending raster interrupt
        sta $d01a               ; raster interrupts on
        sta installed
        cli
@done:  rts

_rsplit_off:
        lda installed
        beq @done
        sei
        lda #$00
        sta $d01a               ; raster interrupts off
        lda #$01
        sta $d019
        lda old_irq
        sta $0314
        lda old_irq+1
        sta $0315
        lda #$00
        sta installed
        cli
@done:  rts

irq:
        lda $d019
        and #$01
        beq @kernal             ; not the raster: the KERNAL's timer interrupt
        sta $d019               ; acknowledge
        lda $d012
        cmp #128
        bcs @bottom
        lda $d016               ; end of the title row: multicolour on
        ora #$10
        sta $d016
        lda #BOTTOMLINE
        sta $d012
        jmp $ea81               ; restore registers, return
@bottom:
        lda $d016               ; end of the picture: multicolour off
        and #$ef
        sta $d016
        lda #TOPLINE
        sta $d012
        jmp $ea81
@kernal:
        jmp (old_irq)
