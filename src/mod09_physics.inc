; =============================================================================
; File:        src/mod09_physics.inc
; Module:      Module 9 - Player Movement and Physics
; Assigned To: M. Saim (23F-3005)
; =============================================================================

UpdatePhysics:
    push ax
    push bx
    push cx

    ; --- Horizontal Movement ---
    mov  bx, FP_WALK_ACCEL
    cmp  byte [key_state + SC_RIGHT], 1
    jne  .check_left
    mov  byte [mario_facing], 0
    cmp  word [mario_vx], 0
    jge  .accel_right
    mov  bx, FP_BRAKE_ACCEL         ; Opposite key braking
.accel_right:
    add  word [mario_vx], bx
    jmp  .clamp_x

.check_left:
    cmp  byte [key_state + SC_LEFT], 1
    jne  .apply_friction
    mov  byte [mario_facing], SPR_FLAG_FLIP_X
    cmp  word [mario_vx], 0
    jle  .accel_left
    mov  bx, FP_BRAKE_ACCEL
.accel_left:
    sub  word [mario_vx], bx
    jmp  .clamp_x

.apply_friction:
    cmp  word [mario_vx], 0
    je   .clamp_x
    jg   .fric_right
    add  word [mario_vx], FP_FRICTION
    cmp  word [mario_vx], 0
    jle  .clamp_x
    mov  word [mario_vx], 0
    jmp  .clamp_x
.fric_right:
    sub  word [mario_vx], FP_FRICTION
    cmp  word [mario_vx], 0
    jge  .clamp_x
    mov  word [mario_vx], 0

.clamp_x:
    mov  cx, FP_MAX_WALK
    cmp  byte [key_state + SC_LSHIFT], 1
    jne  .do_clamp
    mov  cx, FP_MAX_RUN
.do_clamp:
    cmp  word [mario_vx], cx
    jle  .clamp_neg
    mov  [mario_vx], cx
    jmp  .vertical
.clamp_neg:
    neg  cx
    cmp  word [mario_vx], cx
    jge  .vertical
    mov  [mario_vx], cx

.vertical:
    ; --- Gravity ---
    add  word [mario_vy], FP_GRAVITY
    cmp  word [mario_vy], FP_MAX_FALL
    jle  .check_jump
    mov  word [mario_vy], FP_MAX_FALL

.check_jump:
    cmp  byte [key_state + SC_SPACE], 1
    jne  .check_jump_release
    cmp  byte [mario_on_ground], 1
    jne  .phys_done
    mov  word [mario_vy], FP_JUMP_START
    mov  byte [mario_on_ground], 0
    jmp  .phys_done

.check_jump_release:
    ; Variable jump height cutoff
    cmp  word [mario_vy], 0
    jge  .phys_done
    cmp  word [mario_vy], FP_JUMP_CUTOFF
    jge  .phys_done
    mov  word [mario_vy], FP_JUMP_CUTOFF

.phys_done:
    pop  cx
    pop  bx
    pop  ax
    ret