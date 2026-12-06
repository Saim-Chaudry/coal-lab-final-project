; =============================================================================
; File:        src/mod05_buffer.inc
; Module:      Module 5 - Frame Buffer and Block Operations
; Assigned To: Zara Asif (23F-3086)
; Description: Reserves a dedicated 64KB segment for the off-screen frame
;              buffer using DOS INT 21h services, clears it each frame with
;              REP STOSW, and copies it to VGA 0A000h with REP MOVSW.
; =============================================================================

; -----------------------------------------------------------------------------
; Procedure:   AllocateFrameBuffer
; Purpose:     Shrinks the .COM program's initial memory block to 64KB (1000h
;              paragraphs) and allocates a second 64KB segment from DOS for
;              flicker-free off-screen rendering.
; Inputs:      None (CS = ES = current PSP segment at startup)
; Outputs:     CF = 0 on success (frame_buffer_seg populated)
;              CF = 1 on allocation failure
; Registers:   BX, CX, DX, SI, DI, BP, ES preserved (AX modified internally)
; -----------------------------------------------------------------------------
AllocateFrameBuffer:
    push ax
    push bx
    push es

    ; Step 1: Shrink current .COM segment allocation to 64KB (1000h paragraphs)
    mov  ax, cs
    mov  es, ax
    mov  bx, 1000h                  ; 1000h * 16 = 65,536 bytes
    mov  ah, 4Ah                    ; DOS Resize Memory Block
    int  21h
    jc   .alloc_done                ; Exit with CF=1 if resize failed

    ; Step 2: Request a new 64KB segment (1000h paragraphs) for frame buffer
    mov  bx, 1000h                  ; 64,000 bytes needed <= 65,536
    mov  ah, 48h                    ; DOS Allocate Memory
    int  21h
    jc   .alloc_done                ; Exit with CF=1 if insufficient RAM

    mov  [frame_buffer_seg], ax     ; Save allocated segment address
    clc                             ; Clear carry flag to signal success

.alloc_done:
    pop  es
    pop  bx
    pop  ax
    ret

; -----------------------------------------------------------------------------
; Procedure:   ClearFrameBuffer
; Purpose:     Fills the top 16 rows (HUD) with black, the middle 176 rows
;              (playfield) with the specified sky colour, and the bottom 8
;              rows with black (Appendix A.1) using REP STOSW.
; Inputs:      Stack [bp+4] = sky/background colour (low byte used)
; Outputs:     Off-screen frame buffer cleared
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
ClearFrameBuffer:
    push bp
    mov  bp, sp
    push ax
    push cx
    push di
    push es

    mov  es, [frame_buffer_seg]
    xor  di, di                     ; Start at offset 0
    cld                             ; Ensure forward direction

    ; Fill top 16 pixels (HUD strip: 16 * 320 = 5120 bytes = 2560 words) with black
    xor  ax, ax                     ; COL_BLACK (0000h)
    mov  cx, 2560
    rep  stosw

    ; Fill rows 16..191 (176 * 320 = 56,320 bytes = 28,160 words) with sky colour
    mov  al, [bp+4]
    mov  ah, al                     ; Duplicate colour byte into AH and AL
    mov  cx, 28160
    rep  stosw

    ; Fill bottom 8 rows (8 * 320 = 2560 bytes = 1280 words) with black (Appendix A.1)
    xor  ax, ax
    mov  cx, 1280
    rep  stosw

    pop  es
    pop  di
    pop  cx
    pop  ax
    pop  bp
    ret  2

; -----------------------------------------------------------------------------
; Procedure:   FlipFrameBuffer
; Purpose:     Waits for VGA vertical retrace and copies all 64,000 bytes
;              (32,000 words) from frame_buffer_seg to VGA video memory
;              (0A000h) in a single REP MOVSW block operation.
; Inputs:      None
; Outputs:     Frame buffer displayed on screen
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
FlipFrameBuffer:
    push ax
    push cx
    push dx
    push si
    push di
    push ds
    push es

    ; Synchronize with VGA vertical retrace (Port 03DAh bit 3)
    mov  dx, 03DAh
.wait_end_retrace:
    in   al, dx
    test al, 08h
    jnz  .wait_end_retrace
.wait_start_retrace:
    in   al, dx
    test al, 08h
    jz   .wait_start_retrace

    ; Set DS:SI = frame_buffer_seg:0000 and ES:DI = 0A000h:0000
    mov  ds, [frame_buffer_seg]
    xor  si, si
    mov  ax, VIDEO_SEG
    mov  es, ax
    xor  di, di

    mov  cx, BUFFER_SIZE_WORDS      ; 32,000 words = 64,000 bytes
    cld
    rep  movsw                      ; Blit entire frame in one block instruction

    pop  es
    pop  ds
    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  ax
    ret