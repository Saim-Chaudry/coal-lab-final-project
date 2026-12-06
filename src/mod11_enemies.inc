; =============================================================================
; File:        src/mod11_enemies.inc
; Module:      Module 11 - Enemies and Shells
; Assigned To: Aiman Ijaz (23F-0813)
; =============================================================================

UpdateEnemies:
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    mov  si, enemy_table
    mov  cx, 8                      ; Max 8 enemies
.enemy_loop:
    cmp  byte [si], 0               ; Is active? (Type != 0)
    je   .next_enemy
    
    ; 1. Check if flattened Goomba (State 1) needs removal
    cmp  byte [si+1], 1
    jne  .check_shell
    dec  word [si+8]                ; Decrement timer
    jnz  .next_enemy
    mov  byte [si], 0               ; Timer hit 0 -> Remove Goomba
    jmp  .next_enemy

.check_shell:
    ; 2. Shell Grace Timer
    cmp  word [si+8], 0
    je   .do_physics
    dec  word [si+8]

.do_physics:
    ; Skip physics if Shell is Idle (State 2)
    cmp  byte [si+1], 2
    je   .check_mario_col

    ; --- Gravity & Floor Collision ---
    mov  bx, [si+2]                 ; Enemy X
    mov  dx, [si+4]                 ; Enemy Y
    add  dx, 4                      ; Simple gravity (+4 px)
    
    ; Check floor (Y+16)
    push bx
    mov  ax, dx
    add  ax, 16
    push ax
    call GetTile
    cmp  al, 1
    jl   .apply_y
    cmp  al, 10
    jg   .apply_y
    ; Hit floor
    and  dx, 0FFF0h                 ; Snap to tile grid
.apply_y:
    mov  [si+4], dx

    ; --- X Movement & Wall Collision ---
    ; Throttled movement: Only move X on even frames for Goomba/Koopa
    cmp  byte [si+1], 3             ; Is it a Sliding Shell?
    je   .move_x
    test word [frame_counter], 1
    jnz  .check_mario_col           ; Skip moving this frame to throttle speed

.move_x:
    mov  bx, [si+2]
    mov  dx, [si+6]                 ; VX
    
    ; Sliding shell moves 3x faster
    cmp  byte [si+1], 3
    jne  .add_vx
    imul dx, 3
.add_vx:
    add  bx, dx
    
    ; Wall collision
    mov  ax, bx
    cmp  dx, 0
    jl   .check_left_wall
    add  ax, 15                     ; Check right edge
.check_left_wall:
    push ax
    mov  ax, [si+4]
    add  ax, 8                      ; Check middle of enemy height
    push ax
    call GetTile
    cmp  al, 1
    jl   .apply_x
    cmp  al, 10
    jg   .apply_x
    
    ; Hit wall -> Reverse direction
    neg  word [si+6]
    jmp  .check_mario_col
.apply_x:
    mov  [si+2], bx

.check_mario_col:
    ; --- Collision with Mario (AABB) ---
    mov  ax, [mario_world_x]
    add  ax, 12                     ; Mario right edge
    cmp  ax, [si+2]
    jle  .next_enemy
    
    mov  ax, [si+2]
    add  ax, 16                     ; Enemy right edge
    cmp  ax, [mario_world_x]
    jle  .next_enemy
    
    mov  ax, [mario_world_y]
    add  ax, 16
    cmp  byte [mario_hp], HP_SUPER
    jne  .check_m_y
    add  ax, 16
.check_m_y:
    cmp  ax, [si+4]
    jle  .next_enemy
    
    mov  ax, [si+4]
    add  ax, 16
    cmp  ax, [mario_world_y]
    jle  .next_enemy
    
    ; Collision detected! Is Mario falling? (Stomp Check)
    cmp  word [mario_vy], 0
    jle  .take_damage
    mov  ax, [mario_prev_feet_y]
    mov  bx, [si+4]
    add  bx, 8                      ; Upper half of enemy
    cmp  ax, bx
    jg   .take_damage

    ; STOMP SUCCESS
    mov  word [mario_vy], FP_STOMP_BOUNCE
    
    cmp  byte [si+1], 3             ; Stomped a sliding shell?
    jne  .normal_stomp
    mov  byte [si+1], 2             ; Stop it (Shell Idle)
    mov  word [si+8], SHELL_GRACE_FRAMES
    jmp  .stomp_done
    
.normal_stomp:
    cmp  byte [si], 1               ; Is Goomba?
    jne  .stomp_koopa
    mov  byte [si+1], 1             ; State 1 = Flat
    mov  word [si+8], FLAT_GOOMBA_FRAMES
    push word 100
    call AddScore
    jmp  .stomp_done
.stomp_koopa:
    mov  byte [si], 3               ; Type 3 = Shell
    mov  byte [si+1], 2             ; State 2 = Shell Idle
    mov  word [si+8], SHELL_GRACE_FRAMES
    push word 100
    call AddScore
.stomp_done:
    jmp  .next_enemy

.take_damage:
    ; Mario hit from side. Invulnerable?
    cmp  byte [mario_invuln_timer], 0
    jg   .next_enemy
    
    ; Did Mario kick an idle shell?
    cmp  byte [si+1], 2
    jne  .hurt_mario
    cmp  word [si+8], 0             ; Grace timer active?
    jg   .next_enemy
    
    ; KICK THE SHELL
    mov  byte [si+1], 3             ; State 3 = Shell Slide
    push word 400
    call AddScore
    ; Kick away from Mario
    mov  word [si+6], 1
    mov  ax, [mario_world_x]
    cmp  ax, [si+2]
    jl   .kick_done
    mov  word [si+6], 0FFFFh        ; Slide left
.kick_done:
    jmp  .next_enemy

.hurt_mario:
    ; Shrink or Die
    cmp  byte [mario_hp], HP_SUPER
    je   .shrink
    
    call TriggerDeath               ; <--- FIXED: Starts the 45-frame death animation
    
    jmp  .next_enemy
.shrink:
    mov  byte [mario_hp], HP_SMALL
    mov  byte [mario_invuln_timer], INVULN_FRAMES

.next_enemy:
    add  si, 10                     ; Next record (10 bytes)
    dec  cx
    jnz  .enemy_loop

    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    ret

; -----------------------------------------------------------------------------
DrawEnemies:
    push ax
    push bx
    push cx
    push dx
    push si

    mov  si, enemy_table
    mov  cx, 8
.draw_loop:
    cmp  byte [si], 0
    je   .draw_next

    ; Compute screen_x
    mov  ax, [si+2]
    sub  ax, [camera_x]
    cmp  ax, -16
    jl   .draw_next
    cmp  ax, SCREEN_WIDTH
    jge  .draw_next

    ; Determine bitmap based on Type and State
    mov  bx, spr_goomba_walk
    cmp  byte [si], 1               ; Goomba
    jne  .check_k
    cmp  byte [si+1], 1             ; Flat?
    jne  .render
    mov  bx, spr_goomba_flat
    jmp  .render

.check_k:
    mov  bx, spr_koopa_walk
    cmp  byte [si], 2               ; Koopa
    je   .render
    mov  bx, spr_koopa_shell        ; Shell (Type 3)

.render:
    push ax                         ; screen_x
    push word [si+4]                ; screen_y
    push bx                         ; bitmap
    push word TILE_SIZE             ; height
    
    ; Flip sprite if VX < 0
    mov  dx, SPR_FLAG_NONE
    cmp  word [si+6], 0
    jge  .do_draw
    mov  dx, SPR_FLAG_FLIP_X
.do_draw:
    push dx                         ; flags
    call DrawSprite

.draw_next:
    add  si, 10
    dec  cx
    jnz  .draw_loop

    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    ret