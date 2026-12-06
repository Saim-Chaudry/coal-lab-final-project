; =============================================================================
; File:        src/mod07_input.inc
; Module:      Module 7 - Keyboard Interrupt Handler (INT 09h)
; Assigned To: M. Saim (23F-3005)
; =============================================================================

HookKeyboard:
    push ax
    push bx
    push dx
    push es
    cli
    mov  ax, 3509h
    int  21h
    mov  [old_int09_off], bx
    mov  [old_int09_seg], es
    mov  ax, 2509h
    mov  dx, KeyboardISR
    int  21h
    sti
    pop  es
    pop  dx
    pop  bx
    pop  ax
    ret

RestoreKeyboard:
    push ax
    push dx
    push ds
    cli
    mov  ax, 2509h
    mov  ds, [old_int09_seg]
    mov  dx, [old_int09_off]
    int  21h
    sti
    pop  ds
    pop  dx
    pop  ax
    ret

KeyboardISR:
    pushf
    push ax
    push bx
    push ds

    mov  ax, cs
    mov  ds, ax

    in   al, 60h                    ; Read scan code
    cmp  al, 0E0h                   ; Ignore extended prefix byte
    je   .acknowledge

    mov  bl, al
    and  bx, 007Fh                  ; Clear bit 7 to get base scan code

    test al, 80h                    ; Is bit 7 set? (Release event)
    jnz  .key_released

    mov  byte [key_state + bx], 1   ; Mark key as held down
    jmp  .acknowledge

.key_released:
    mov  byte [key_state + bx], 0   ; Mark key as released

.acknowledge:
    in   al, 61h
    mov  ah, al
    or   al, 80h
    out  61h, al
    mov  al, ah
    out  61h, al
    mov  al, 20h
    out  20h, al

    pop  ds
    pop  bx
    pop  ax
    popf
    iret

key_state       times 128 db 0
old_int09_off   dw 0
old_int09_seg   dw 0