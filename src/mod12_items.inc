; =============================================================================
; File:        src/mod12_items.inc
; Module:      Module 12 - Blocks, Coins and Power-ups
; Assigned To: Aiman Ijaz (23F-0813)
; =============================================================================

TriggerBlock:
    push bp
    mov  bp, sp
    push ax
    push bx
    push cx
    push dx
    
    mov  bx, [bp+6]                 ; BX = col
    mov  dx, [bp+4]                 ; DX = row (SAFE REGISTER)
    
    mov  cx, bx
    shl  cx, 4                      ; CX = pixel X (col * 16)
    push cx
    mov  cx, dx
    shl  cx, 4                      ; CX = pixel Y (row * 16)
    push cx
    call GetTile                    ; AX = tile code
    
    cmp  al, TILE_Q_COIN
    je   .do_q_coin
    cmp  al, TILE_Q_MUSHROOM
    je   .do_q_mush
    cmp  al, TILE_BRICK
    je   .do_brick
    jmp  .done

.do_q_coin:
    push bx
    push dx                         ; Use DX (Row)
    push word TILE_EMPTY
    call SetTile
    push word 200
    call AddScore
    call AddCoin
    jmp  .done

.do_q_mush:
    push bx
    push dx                         ; Use DX (Row)
    push word TILE_EMPTY
    call SetTile
    
    mov  byte [mush_active], 1
    mov  ax, bx
    shl  ax, 4
    mov  [mush_x], ax
    mov  ax, dx                     ; Use DX (Row)
    dec  ax
    shl  ax, 4
    mov  [mush_y], ax
    mov  word [mush_vx], FP_MUSHROOM_SPEED
    mov  word [mush_vy], 0
    jmp  .done

.do_brick:
    cmp  byte [mario_hp], HP_SUPER
    jne  .done
    push bx
    push dx                         ; Use DX (Row)
    push word TILE_SKY
    call SetTile
    push word 50
    call AddScore

.done:
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    pop  bp
    ret  4

AddCoin:
    inc  byte [coins_count]
    cmp  byte [coins_count], COINS_FOR_1UP
    jl   .done
    mov  byte [coins_count], 0
    cmp  byte [lives_count], MAX_LIVES
    jge  .done
    inc  byte [lives_count]
.done:
    ret

UpdateItems:
    push ax
    push bx
    push cx
    
    mov  bx, [mario_world_x]
    add  bx, 8
    mov  cx, [mario_world_y]
    add  cx, 8
    
    push bx
    push cx
    call GetTile
    cmp  al, TILE_COIN
    jne  .check_mush
    
    shr  bx, 4
    shr  cx, 4
    push bx
    push cx
    push word TILE_SKY
    call SetTile
    push word 200
    call AddScore
    call AddCoin

.check_mush:
    cmp  byte [mush_active], 1
    jne  .items_done
    
    add  word [mush_vy], FP_GRAVITY
    cmp  word [mush_vy], FP_MAX_FALL
    jle  .apply_mush_y
    mov  word [mush_vy], FP_MAX_FALL
    
.apply_mush_y:
    mov  ax, [mush_vy]
    mov  al, ah
    cbw
    add  [mush_y], ax
    
    mov  bx, [mush_x]
    add  bx, 8
    mov  cx, [mush_y]
    add  cx, 16
    push bx
    push cx
    call GetTile
    cmp  al, 1
    jl   .apply_mush_x
    cmp  al, 10
    jg   .apply_mush_x
    
    and  cx, 0FFF0h
    sub  cx, 16
    mov  [mush_y], cx
    mov  word [mush_vy], 0

.apply_mush_x:
    mov  ax, [mush_vx]
    mov  al, ah
    cbw
    add  [mush_x], ax
    
    mov  bx, [mush_x]
    mov  cx, [mush_y]
    add  cx, 8
    cmp  word [mush_vx], 0
    jl   .check_mush_left
    add  bx, 15
.check_mush_left:
    push bx
    push cx
    call GetTile
    cmp  al, 1
    jl   .check_mush_mario
    cmp  al, 10
    jg   .check_mush_mario
    
    neg  word [mush_vx]

.check_mush_mario:
    cmp  word [mush_y], PLAYFIELD_HEIGHT
    jge  .kill_mush
    mov  ax, [mush_x]
    sub  ax, [camera_x]
    cmp  ax, -16
    jl   .kill_mush
    
    mov  ax, [mario_world_x]
    add  ax, 16
    cmp  ax, [mush_x]
    jle  .items_done
    mov  ax, [mush_x]
    add  ax, 16
    cmp  ax, [mario_world_x]
    jle  .items_done
    
    mov  ax, [mario_world_y]
    add  ax, 16
    cmp  byte [mario_hp], HP_SUPER
    jne  .check_m_y
    add  ax, 16
.check_m_y:
    cmp  ax, [mush_y]
    jle  .items_done
    mov  ax, [mush_y]
    add  ax, 16
    cmp  ax, [mario_world_y]
    jle  .items_done
    
    push word 1000
    call AddScore
    
    cmp  byte [mario_hp], HP_SUPER
    je   .kill_mush
    
    mov  byte [mario_hp], HP_SUPER
    sub  word [mario_world_y], 16

.kill_mush:
    mov  byte [mush_active], 0

.items_done:
    pop  cx
    pop  bx
    pop  ax
    ret

mush_active db 0
mush_x      dw 0
mush_y      dw 0
mush_vx     dw 0
mush_vy     dw 0