; =============================================================================
; File:        src/mod02_video.inc
; Module:      Module 2 & 13 - Video Mode, Primitives, and Custom Bitmap Font
; Assigned To: Zara Asif (23F-3086)
; Description: Handles VGA Mode 13h / Text Mode switching, clipped PutPixel
;              and FillRect primitives using bit-shift offset calculation
;              (y*256 + y*64 + x), and custom 8x8 bitmap font rendering.
; =============================================================================

; -----------------------------------------------------------------------------
; Procedure:   SetVideoMode
; Purpose:     Switches display mode via BIOS INT 10h, AH=00h.
; Inputs:      Stack [bp+4] = video mode (0013h for VGA, 0003h for Text)
; Outputs:     Display hardware mode updated
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
SetVideoMode:
    push bp
    mov  bp, sp
    push ax

    mov  ax, [bp+4]                 ; Load mode (AH=00h, AL=mode)
    int  10h

    pop  ax
    pop  bp
    ret  2

; -----------------------------------------------------------------------------
; Procedure:   PutPixel
; Purpose:     Plots a single pixel into the off-screen frame buffer after
;              verifying signed screen bounds (0 <= x < 320, 0 <= y < 200).
;              Computes offset as (y << 8) + (y << 6) + x.
; Inputs:      Stack [bp+8] = x (signed word)
;              Stack [bp+6] = y (signed word)
;              Stack [bp+4] = colour (word, low byte used)
; Outputs:     Pixel written to frame_buffer_seg
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
PutPixel:
    push bp
    mov  bp, sp
    push ax
    push bx
    push di
    push es

    ; Signed boundary checks for X (0..319)
    mov  bx, [bp+8]                 ; BX = x
    cmp  bx, 0
    jl   .skip_pixel
    cmp  bx, SCREEN_WIDTH
    jge  .skip_pixel

    ; Signed boundary checks for Y (0..199)
    mov  ax, [bp+6]                 ; AX = y
    cmp  ax, 0
    jl   .skip_pixel
    cmp  ax, SCREEN_HEIGHT
    jge  .skip_pixel

    ; Compute di = y * 320 + x = (y << 8) + (y << 6) + x
    mov  di, ax
    shl  di, 8                      ; DI = y * 256
    shl  ax, 6                      ; AX = y * 64
    add  di, ax                     ; DI = y * 320
    add  di, bx                     ; DI = y * 320 + x

    mov  es, [frame_buffer_seg]
    mov  al, [bp+4]                 ; Colour index
    mov  [es:di], al

.skip_pixel:
    pop  es
    pop  di
    pop  bx
    pop  ax
    pop  bp
    ret  6

; -----------------------------------------------------------------------------
; Procedure:   FillRect
; Purpose:     Draws a solid filled rectangle in the off-screen frame buffer
;              with full signed clipping against all four screen edges.
; Inputs:      Stack [bp+12] = x (signed word)
;              Stack [bp+10] = y (signed word)
;              Stack [bp+8]  = width (signed word)
;              Stack [bp+6]  = height (signed word)
;              Stack [bp+4]  = colour (word, low byte used)
; Outputs:     Clipped rectangle drawn to frame_buffer_seg
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
FillRect:
    push bp
    mov  bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es

    mov  bx, [bp+12]                ; BX = x
    mov  dx, [bp+10]                ; DX = y
    mov  cx, [bp+8]                 ; CX = width
    mov  si, [bp+6]                 ; SI = height

    ; Reject non-positive dimensions
    cmp  cx, 0
    jle  .rect_done
    cmp  si, 0
    jle  .rect_done

    ; Clip left edge (x < 0)
    cmp  bx, 0
    jge  .check_right
    add  cx, bx                     ; Reduce width by negative overhang
    xor  bx, bx                     ; Clamp x to 0
    cmp  cx, 0
    jle  .rect_done

.check_right:
    cmp  bx, SCREEN_WIDTH
    jge  .rect_done
    mov  ax, bx
    add  ax, cx                     ; AX = x + width
    cmp  ax, SCREEN_WIDTH
    jle  .check_top
    mov  cx, SCREEN_WIDTH
    sub  cx, bx                     ; Clamp width to right screen edge

.check_top:
    cmp  dx, 0
    jge  .check_bottom
    add  si, dx                     ; Reduce height by negative overhang
    xor  dx, dx                     ; Clamp y to 0
    cmp  si, 0
    jle  .rect_done

.check_bottom:
    cmp  dx, SCREEN_HEIGHT
    jge  .rect_done
    mov  ax, dx
    add  ax, si                     ; AX = y + height
    cmp  ax, SCREEN_HEIGHT
    jle  .draw_rows
    mov  si, SCREEN_HEIGHT
    sub  si, dx                     ; Clamp height to bottom screen edge

.draw_rows:
    ; Compute starting offset DI = (dx << 8) + (dx << 6) + bx
    mov  di, dx
    shl  di, 8
    mov  ax, dx
    shl  ax, 6
    add  di, ax
    add  di, bx

    mov  es, [frame_buffer_seg]
    mov  al, [bp+4]                 ; Colour byte
    cld

.row_loop:
    push cx                         ; Save clipped width
    push di                         ; Save row start offset
    rep  stosb                      ; Fill horizontal row
    pop  di
    pop  cx
    add  di, SCREEN_WIDTH           ; Advance to next scanline (+320)
    dec  si
    jnz  .row_loop

.rect_done:
    pop  es
    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    pop  bp
    ret  10

; -----------------------------------------------------------------------------
; Procedure:   DrawChar
; Purpose:     Draws an 8x8 ASCII character into the off-screen buffer using
;              our team's custom 8x8 bitmap font table (custom_font_8x8).
;              Automatically maps lowercase 'a'..'z' to uppercase and maps '|'
;              to glyph index 60.
; Inputs:      Stack [bp+10] = x (signed word)
;              Stack [bp+8]  = y (signed word)
;              Stack [bp+6]  = ASCII char (word, low byte used)
;              Stack [bp+4]  = colour (word, low byte used)
; Outputs:     8x8 character rendered into frame_buffer_seg
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
DrawChar:
    push bp
    mov  bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    mov  ax, [bp+6]
    and  ax, 00FFh

    ; Map vertical bar '|' (124) to slot 92 ('\' slot = index 60 in table)
    cmp   al, '|'
    jne  .check_lowercase
    mov  al, 92
    jmp  .calc_offset

.check_lowercase:
    ; Convert lowercase 'a'..'z' (97..122) to uppercase 'A'..'Z' (65..90)
    cmp  al, 'a'
    jb   .calc_offset
    cmp  al, 'z'
    ja   .calc_offset
    sub  al, 32

.calc_offset:
    sub  ax, 32                     ; Offset from ASCII 32 (' ')
    cmp  ax, 63                     ; Bounds guard (table holds 64 glyphs: 0..63)
    ja   .char_done

    shl  ax, 3                      ; Multiply by 8 bytes per glyph
    mov  si, custom_font_8x8
    add  si, ax

    mov  dx, [bp+8]                 ; DX = current Y row
    mov  cx, 8                      ; 8 rows per character

.char_row:
    lodsb                           ; AL = 8-pixel bitmask from custom_font_8x8
    mov  ah, al
    mov  bx, [bp+10]                ; BX = starting X column
    mov  di, 8                      ; 8 bits per row

.char_bit:
    shl  ah, 1                      ; Shift leftmost bit into Carry Flag
    jnc  .next_bit                  ; Bit=0 -> transparent

    push bx                         ; x
    push dx                         ; y
    push word [bp+4]                ; colour
    call PutPixel

.next_bit:
    inc  bx                         ; Next pixel X
    dec  di
    jnz  .char_bit

    inc  dx                         ; Next scanline Y
    loop .char_row

.char_done:
    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    pop  bp
    ret  8

; -----------------------------------------------------------------------------
; Procedure:   DrawString
; Purpose:     Draws a null-terminated ASCII string into the frame buffer.
; Inputs:      Stack [bp+10] = x (signed word)
;              Stack [bp+8]  = y (signed word)
;              Stack [bp+6]  = near pointer to null-terminated string
;              Stack [bp+4]  = colour (word, low byte used)
; Outputs:     String rendered at (x, y) with 8px horizontal advance per char
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
DrawString:
    push bp
    mov  bp, sp
    push ax
    push bx
    push si

    mov  bx, [bp+10]                ; BX = current X
    mov  si, [bp+6]                 ; SI = string pointer

.str_loop:
    lodsb                           ; AL = [ds:si++]
    test al, al
    jz   .str_done                  ; Null terminator reached

    xor  ah, ah
    push bx                         ; x
    push word [bp+8]                ; y
    push ax                         ; char
    push word [bp+4]                ; colour
    call DrawChar

    add  bx, 8                      ; Advance X by 8 pixels
    jmp  .str_loop

.str_done:
    pop  si
    pop  bx
    pop  ax
    pop  bp
    ret  8