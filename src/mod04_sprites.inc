; =============================================================================
; File:        src/mod04_sprites.inc
; Module:      Module 4 - Sprites
; Assigned To: Zara Asif (23F-3086)
; Description: Renders 16x16 and 16x32 sprites into the off-screen buffer with
;              colour 0 transparency, horizontal mirroring (facing left/right),
;              invulnerability blinking, and clipping on all four screen edges.
; =============================================================================

; -----------------------------------------------------------------------------
; Procedure:   DrawSprite
; Purpose:     Draws a 16-pixel-wide sprite of arbitrary height (8, 16, or 32)
;              with transparency (index 0), optional horizontal flip, optional
;              invulnerability blink, and per-pixel signed edge clipping.
; Inputs:      Stack [bp+12] = screen_x (signed word)
;              Stack [bp+10] = screen_y (signed word)
;              Stack [bp+8]  = sprite_ptr (near offset in DS)
;              Stack [bp+6]  = sprite_height (word: 8, 16, or 32)
;              Stack [bp+4]  = flags (bit 0 = Flip X, bit 1 = Blink)
; Outputs:     Sprite rendered safely into frame_buffer_seg
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
DrawSprite:
    push bp
    mov  bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es

    ; Fast reject if completely outside horizontal screen bounds (-16..319)
    mov  bx, [bp+12]                ; BX = screen_x
    cmp  bx, -16
    jle  .spr_done
    cmp  bx, SCREEN_WIDTH
    jge  .spr_done

    ; Check invulnerability blink flag (skip drawing on odd frames)
    test word [bp+4], SPR_FLAG_BLINK
    jz   .start_draw
    test word [frame_counter], 1
    jnz  .spr_done                  ; Skip alternate frames for 2s blink effect

.start_draw:
    mov  es, [frame_buffer_seg]
    mov  si, [bp+8]                 ; SI = sprite bitmap address
    mov  dx, [bp+10]                ; DX = current screen_y
    mov  cx, [bp+6]                 ; CX = number of rows (height)

.row_loop:
    ; Clip Y scanline against top (0) and bottom (PLAYFIELD_HEIGHT=192)
    cmp  dx, 0
    jl   .advance_row
    cmp  dx, PLAYFIELD_HEIGHT
    jge  .advance_row

    ; Compute row base offset in frame buffer: DI = (dx << 8) + (dx << 6)
    mov  di, dx
    shl  di, 8
    mov  ax, dx
    shl  ax, 6
    add  di, ax                     ; DI = dx * 320

    ; Iterate over 16 horizontal pixels in this row
    push cx                         ; Save outer row counter
    mov  cx, 16                     ; 16 columns wide

.col_loop:
    ; Determine source pixel offset based on SPR_FLAG_FLIP_X
    mov  bx, 16
    sub  bx, cx                     ; BX = column index 0..15

    test word [bp+4], SPR_FLAG_FLIP_X
    jz   .fetch_pixel
    ; Mirror horizontally: mirrored_col = 15 - col
    mov  ax, 15
    sub  ax, bx
    mov  bx, ax

.fetch_pixel:
    mov  al, [si+bx]                ; Fetch pixel colour from bitmap
    test al, al                     ; Colour index 0 is transparent
    jz   .next_col

    ; Compute actual screen_x for current column (0..15)
    mov  bx, 16
    sub  bx, cx                     ; Current draw column 0..15
    add  bx, [bp+12]                ; BX = screen_x + col

    ; Clip X against left (0) and right (320) screen edges
    cmp  bx, 0
    jl   .next_col
    cmp  bx, SCREEN_WIDTH
    jge  .next_col

    ; Plot non-transparent, in-bounds pixel into frame buffer
    add  bx, di                     ; BX = (y * 320) + x
    mov  [es:bx], al

.next_col:
    loop .col_loop
    pop  cx                         ; Restore outer row counter

.advance_row:
    add  si, 16                     ; Next row in 16-wide sprite bitmap
    inc  dx                         ; Next screen_y
    dec  cx
    jnz  .row_loop

.spr_done:
    pop  es
    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    pop  bp
    ret  10