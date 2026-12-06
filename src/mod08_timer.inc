; =============================================================================
; File:        src/mod08_timer.inc
; Module:      Module 8 - Timer and Game Clock (INT 08h)
; Assigned To: M. Saim (23F-3005)
; =============================================================================

HookTimer:
    push ax
    push bx
    push dx
    push es
    cli
    mov  ax, 3508h
    int  21h
    mov  [old_int08_off], bx
    mov  [old_int08_seg], es
    mov  ax, 2508h
    mov  dx, TimerISR
    int  21h

    ; Reprogram PIT Channel 0 to 30 Hz (1,193,181 / 30 = 39772 = 9B5Ch)
    mov  al, 36h
    out  43h, al
    mov  ax, 09B5Ch
    out  40h, al
    mov  al, ah
    out  40h, al
    sti
    pop  es
    pop  dx
    pop  bx
    pop  ax
    ret

RestoreTimer:
    push ax
    push dx
    push ds
    cli
    ; Reset PIT Channel 0 to default 18.2 Hz (Divisor 0 = 65536)
    mov  al, 36h
    out  43h, al
    xor  ax, ax
    out  40h, al
    out  40h, al
    mov  ax, 2508h
    mov  ds, [old_int08_seg]
    mov  dx, [old_int08_off]
    int  21h
    sti
    pop  ds
    pop  dx
    pop  ax
    ret

TimerISR:
    pushf
    push ax
    push ds
    mov  ax, cs
    mov  ds, ax

    inc  word [sys_tick_count]

    ; 30 ticks = 1 second for the level clock
    cmp  byte [game_state], STATE_PLAYING
    jne  .chain_check
    inc  word [sub_tick_count]
    cmp  word [sub_tick_count], 30
    jl   .chain_check
    mov  word [sub_tick_count], 0
    cmp  word [level_time], 0
    jle  .chain_check
    dec  word [level_time]

.chain_check:
    ; Chain to BIOS every ~1.64 ticks to keep the DOS clock accurate
    sub  word [bios_timer_chain], 182
    jg   .skip_chain
    add  word [bios_timer_chain], 300
    pop  ds
    pop  ax
    popf
    jmp  far [cs:old_int08]

.skip_chain:
    mov  al, 20h
    out  20h, al
    pop  ds
    pop  ax
    popf
    iret

sys_tick_count   dw 0
sub_tick_count   dw 0
bios_timer_chain dw 300
old_int08:
    old_int08_off dw 0
    old_int08_seg dw 0