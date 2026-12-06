; =============================================================================
; File:        src/mod10_collision.inc
; Module:      Module 10 - Collision Detection
; Assigned To: M. Saim (23F-3005)
; =============================================================================

; Helper macro to check if a tile code (AL) is solid (1 to 10)
%macro IS_SOLID 0
    cmp al, 1
    jl  %%not_solid
    cmp al, 10
    jg  %%not_solid
    stc
    jmp %%done
%%not_solid:
    clc
%%done:
%endmacro

MoveWithCollision:
    push ax
    push bx
    push cx
    push dx

    ; 1. Apply X Velocity (16.8 addition)
    mov  ax, [mario_vx]
    add  [mario_x_frac], al
    mov  al, ah
    cbw                             ; Sign extend AH into AX
    add  [mario_world_x], ax

    ; X Collision Check (Hitbox: x+2 to x+13)
    mov  cx, [mario_world_y]
    add  cx, 8                      ; Check middle of Mario's body
    mov  bx, [mario_world_x]
    
    cmp  word [mario_vx], 0
    je   .apply_y
    jl   .check_left_wall

    ; Moving Right
    add  bx, 13
    push bx
    push cx
    call GetTile
    IS_SOLID
    jnc  .apply_y
    ; Hit right wall -> align and stop
    and  bx, 0FFF0h                 ; Snap to tile boundary
    sub  bx, 14
    mov  [mario_world_x], bx
    mov  word [mario_vx], 0
    jmp  .apply_y

.check_left_wall:
    add  bx, 2
    push bx
    push cx
    call GetTile
    IS_SOLID
    jnc  .apply_y
    ; Hit left wall -> align and stop
    and  bx, 0FFF0h
    add  bx, 16 - 2
    mov  [mario_world_x], bx
    mov  word [mario_vx], 0

.apply_y:
    ; 2. Apply Y Velocity (16.8 addition)
    mov  ax, [mario_vy]
    add  [mario_y_frac], al
    mov  al, ah
    cbw
    add  [mario_world_y], ax

    mov  byte [mario_on_ground], 0
    
    ; Determine Mario's height
    mov  dx, 15
    cmp  byte [mario_hp], HP_SUPER
    jne  .y_collision
    mov  dx, 31

.y_collision:
    mov  bx, [mario_world_x]
    add  bx, 8                      ; Check horizontal center (x+8)
    mov  cx, [mario_world_y]
    
    cmp  word [mario_vy], 0
    je   .col_done
    jl   .check_ceiling

    ; Moving Down (Falling)
    add  cx, dx                     ; Check feet
    push bx
    push cx
    call GetTile
    IS_SOLID
    jnc  .col_done
    ; Landed on floor -> align, stop Y velocity, set on_ground=1
    and  cx, 0FFF0h
    sub  cx, dx
    dec  cx
    mov  [mario_world_y], cx
    mov  word [mario_vy], 0
    mov  byte [mario_on_ground], 1
    mov  byte [mario_stomp_chain], 0
    jmp  .col_done

.check_ceiling:
    ; Moving Up (Jumping)
    push bx
    push cx
    call GetTile
    IS_SOLID
    jnc  .col_done
    
    ; Hit ceiling -> align and start falling
    and  cx, 0FFF0h
    add  cx, 16
    mov  [mario_world_y], cx
    mov  word [mario_vy], 0
    
    ; --- Trigger the block hit (Module 12) ---
    shr  bx, 4                      ; BX = hit tile column
    mov  ax, cx
    sub  ax, 16                     ; Align to the block row
    shr  ax, 4                      ; AX = hit tile row
    push bx
    push ax
    call TriggerBlock               ; Fire the block logic!

.col_done:
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    ret