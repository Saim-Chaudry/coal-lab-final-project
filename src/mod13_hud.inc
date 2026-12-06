; =============================================================================
; File:        src/mod13_hud.inc
; Module:      Module 13 - Score, Health, Lives and HUD
; Assigned To: Aiman Ijaz (23F-0813)
; Description: Handles 32-bit score arithmetic (ADD/ADC), safe decimal 
;              conversion, and real-time HUD rendering (Section 5.14).
; =============================================================================

; -----------------------------------------------------------------------------
; Procedure:   AddScore
; Purpose:     Adds a 16-bit value to the 32-bit score using ADD and ADC.
; Inputs:      Stack [bp+4] = Points to add (word)
; -----------------------------------------------------------------------------
AddScore:
    push bp
    mov  bp, sp
    push ax

    mov  ax, [bp+4]
    add  [score_low], ax
    adc  word [score_high], 0

    ; Clamp to maximum 999,999 (000Fh:423Fh)
    cmp  word [score_high], 000Fh
    jb   .score_done
    ja   .clamp_score
    cmp  word [score_low], 423Fh
    jbe  .score_done

.clamp_score:
    mov  word [score_high], 000Fh
    mov  word [score_low], 423Fh

.score_done:
    pop  ax
    pop  bp
    ret  2

; -----------------------------------------------------------------------------
; Procedure:   DrawNumber32
; Purpose:     Draws a 32-bit unsigned integer with leading zero padding.
;              Uses a safe two-stage division to avoid INT 00h crash on scores > 655350.
; Inputs:      [bp+12]=High Word, [bp+10]=Low Word, [bp+8]=X, [bp+6]=Y, [bp+4]=Pad Count
; -----------------------------------------------------------------------------
DrawNumber32:
    push bp
    mov  bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    mov  cx, 0                   ; Digit count
    mov  ax, [bp+10]             ; Low word
    mov  bx, [bp+12]             ; High word

.divide_loop:
    ; Safe 32-bit division by 10 (prevents quotient overflow in AX)
    push ax                      ; Save low word
    mov  ax, bx                  ; AX = high word
    xor  dx, dx                  ; DX:AX = 0:high
    mov  si, 10
    div  si                      ; AX = high / 10, DX = high % 10
    mov  bx, ax                  ; BX = new high quotient

    pop  ax                      ; AX = original low word
    ; DX still has high % 10. Now DX:AX = (high % 10) * 65536 + low
    div  si                      ; AX = new low quotient, DX = overall remainder

    push dx                      ; Push remainder (0-9) onto stack
    inc  cx

    test ax, ax
    jnz  .divide_loop
    test bx, bx
    jnz  .divide_loop

    ; Padding logic
    mov  si, [bp+4]              ; Pad digits
    sub  si, cx                  ; SI = zeroes to pad
    jle  .pop_loop

.pad_loop:
    push 0                       ; Push a zero digit
    inc  cx
    dec  si
    jnz  .pad_loop

.pop_loop:
    pop  ax                      ; Get digit (0-9)
    add  al, '0'                 ; Convert to ASCII
    push word [bp+8]
    push word [bp+6]
    push ax
    push word COL_WHITE
    call DrawChar
    add  word [bp+8], 8          ; Advance X by 8
    loop .pop_loop

    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    pop  bp
    ret  10

; -----------------------------------------------------------------------------
; Procedure:   DrawNumber16
; Purpose:     Draws a standard 16-bit integer for coins, time, and lives.
; Inputs:      [bp+10]=Value, [bp+8]=X, [bp+6]=Y, [bp+4]=Pad Count
; -----------------------------------------------------------------------------
DrawNumber16:
    push bp
    mov  bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    mov  cx, 0
    mov  ax, [bp+10]
    mov  si, 10

.div_loop:
    xor  dx, dx
    div  si
    push dx
    inc  cx
    test ax, ax
    jnz  .div_loop

    mov  si, [bp+4]
    sub  si, cx
    jle  .pop_loop

.pad_loop:
    push 0
    inc  cx
    dec  si
    jnz  .pad_loop

.pop_loop:
    pop  ax
    add  al, '0'
    push word [bp+8]
    push word [bp+6]
    push ax
    push word COL_WHITE
    call DrawChar
    add  word [bp+8], 8
    loop .pop_loop

    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    pop  bp
    ret  8

; -----------------------------------------------------------------------------
; Procedure:   UpdateHUD
; Purpose:     Renders all live dynamic values to the top 16 rows.
; -----------------------------------------------------------------------------
UpdateHUD:
    push ax

    push word 8
    push word 0
    push word str_hud_score
    push word COL_YELLOW_TEXT
    call DrawString

    push word [score_high]
    push word [score_low]
    push word 8
    push word 8
    push word 6
    call DrawNumber32

    push word 68
    push word 0
    push word str_hud_coins
    push word COL_YELLOW_TEXT
    call DrawString

    push word 68
    push word 8
    push word 'x'
    push word COL_WHITE
    call DrawChar
    
    ; SAFE COIN FIX: Zero-extend 8-bit coins_count into 16-bit AX
    xor  ax, ax
    mov  al, [coins_count]
    push ax
    push word 76
    push word 8
    push word 2
    call DrawNumber16

    push word 124
    push word 0
    push word str_hud_world
    push word COL_YELLOW_TEXT
    call DrawString
    push word 128
    push word 8
    push word str_hud_world_val
    push word COL_WHITE
    call DrawString

    push word 180
    push word 0
    push word str_hud_time
    push word COL_YELLOW_TEXT
    call DrawString

    push word [level_time]
    push word 180
    push word 8
    push word 3
    call DrawNumber16

    push word 228
    push word 0
    push word str_hud_lives
    push word COL_YELLOW_TEXT
    call DrawString

    push word 228
    push word 8
    push word 'x'
    push word COL_WHITE
    call DrawChar
    
    ; SAFE LIVES FIX: Zero-extend 8-bit lives_count into 16-bit AX
    xor  ax, ax
    mov  al, [lives_count]
    push ax
    push word 236
    push word 8
    push word 1
    call DrawNumber16

    push word 272
    push word 0
    push word str_hud_health
    push word COL_YELLOW_TEXT
    call DrawString

    push word 274
    push word 8
    push word spr_heart_full
    push word 8
    push word 0
    call DrawSprite

    push word 286
    push word 8
    cmp  byte [mario_hp], HP_SUPER
    je   .h2_full
    push word spr_heart_empty
    jmp  .draw_h2
.h2_full:
    push word spr_heart_full
.draw_h2:
    push word 8
    push word 0
    call DrawSprite

    pop  ax
    ret