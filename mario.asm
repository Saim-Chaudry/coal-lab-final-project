; =============================================================================
; Project:     SUPER MARIO ENGINE (EL2003 COAL Semester Project - Fall 26)
; Section:     BS-SE-3A1
; Team:        1. 23F-3005  M. SAIM      (Modules 1, 7, 8, 9, 10)
;              2. 23F-3086  ZARA ASIF    (Modules 2, 3, 4, 5, 6)
;              3. 23F-0813  AIMAN IJAZ   (Modules 11, 12, 13, 14, 15)
; Assembler:   NASM (nasm -f bin mario.asm -o MARIO.COM)
; Target:      16-bit Real Mode x86, DOSBox v0.74-3+, VGA Mode 13h (320x200)
; =============================================================================

    ORG 100h

Start:
    mov  ax, cs
    mov  ds, ax
    mov  es, ax

    call AllocateFrameBuffer
    jnc  .mem_ok

    mov  dx, err_mem_msg
    mov  ah, 09h
    int  21h
    mov  ax, 4C01h
    int  21h

.mem_ok:
    push word MODE_VGA_13H
    call SetVideoMode
    call NewGame                    ; Initialize data

    call HookKeyboard
    call HookTimer

    mov  ax, [sys_tick_count]
    mov  [last_tick], ax

; =============================================================================
; MAIN GAME LOOP (Locked to 30 FPS by INT 08h)
; =============================================================================
MainLoop:
    hlt
    mov  ax, [sys_tick_count]
    cmp  ax, [last_tick]
    je   MainLoop
    mov  [last_tick], ax
    inc  word [frame_counter]

    ; --- STATE MACHINE (Module 14) ---
    cmp  byte [game_state], STATE_TITLE
    je   .s_title
    cmp  byte [game_state], STATE_PLAYING
    je   .s_playing
    cmp  byte [game_state], STATE_PAUSED
    je   .s_paused
    cmp  byte [game_state], STATE_DYING
    je   .s_dying
    cmp  byte [game_state], STATE_LIFE_LOST
    je   .s_life_lost
    cmp  byte [game_state], STATE_WIN_SEQ
    je   .s_win
    cmp  byte [game_state], STATE_LEVEL_COMPLETE
    je   .s_level_comp
    cmp  byte [game_state], STATE_GAME_OVER
    je   .s_game_over
    jmp  .end_loop

.s_title:
    call HandleInputState
    call DrawTitleScreen
    jmp  .present

.s_playing:
    call HandleInputState
    
    ; Check Time Out or Pit Death
    cmp  word [level_time], 0
    jle  .do_death
    cmp  word [mario_world_y], PLAYFIELD_HEIGHT
    jge  .do_death
    
    ; Check Flag Pole Win
    mov  ax, [mario_world_x]
    add  ax, 8                      ; Mario center
    cmp  ax, 896                    ; Flag pole column
    jge  .do_win

    ; Normal physics updates
    mov  ax, [mario_world_y]
    add  ax, 15
    cmp  byte [mario_hp], HP_SUPER
    jne  .save_prev
    add  ax, 16
.save_prev:
    mov  [mario_prev_feet_y], ax

    call UpdatePhysics
    call MoveWithCollision
    call UpdateItems
    call UpdateEnemies
    call UpdateCamera
    call RenderPlayingPreview
    jmp  .present

.do_death:
    call TriggerDeath
    call RenderPlayingPreview
    jmp  .present

.do_win:
    call TriggerWin
    call RenderPlayingPreview
    jmp  .present

.s_paused:
    call HandleInputState
    call RenderPlayingPreview
    call DrawPauseScreen
    jmp  .present

.s_dying:
    call UpdateDying
    call RenderPlayingPreview
    jmp  .present

.s_life_lost:
    dec  word [state_timer]
    jnz  .still_lost
    call ResetLevel
    mov  byte [game_state], STATE_PLAYING
.still_lost:
    call DrawLifeLostScreen
    jmp  .present

.s_win:
    call UpdateWinSeq
    call RenderPlayingPreview
    jmp  .present

.s_level_comp:
    call HandleInputState
    call DrawLevelCompleteScreen
    jmp  .present

.s_game_over:
    call HandleInputState
    call DrawGameOverScreen

.present:
    call FlipFrameBuffer
.end_loop:
    cmp  byte [game_state], STATE_EXIT
    jne  MainLoop

; -----------------------------------------------------------------------------
CleanExit:
    call RestoreTimer
    call RestoreKeyboard
    mov  es, [frame_buffer_seg]
    mov  ah, 49h
    int  21h
    push word MODE_TEXT_03H
    call SetVideoMode
    mov  ax, 4C00h
    int  21h

; -----------------------------------------------------------------------------
HandleInputState:
    cmp  byte [game_state], STATE_TITLE
    je   .title_keys
    cmp  byte [game_state], STATE_PAUSED
    je   .pause_keys
    cmp  byte [game_state], STATE_GAME_OVER
    je   .end_keys
    cmp  byte [game_state], STATE_LEVEL_COMPLETE
    je   .end_keys

    ; --- Playing Keys ---
    cmp  byte [key_state + SC_ESC], 1
    je   .to_title
    cmp  byte [key_state + SC_P], 1
    je   .do_pause
    cmp  byte [key_state + SC_F1], 1
    je   .flip_super
    cmp  byte [key_state + SC_F2], 1
    je   .debug_coins
    ret

.do_pause:
    mov  byte [key_state + SC_P], 0
    mov  byte [game_state], STATE_PAUSED
    ret
.flip_super:
    mov  byte [key_state + SC_F1], 0
    xor  byte [mario_hp], 3
    ret
.debug_coins:
    mov  byte [key_state + SC_F2], 0
    mov  byte [coins_count], 99
    ret
.to_title:
    mov  byte [key_state + SC_ESC], 0
    mov  byte [game_state], STATE_TITLE
    ret

.pause_keys:
    cmp  byte [key_state + SC_P], 1
    je   .unpause
    cmp  byte [key_state + SC_ESC], 1
    je   .to_title
    ret
.unpause:
    mov  byte [key_state + SC_P], 0
    mov  byte [game_state], STATE_PLAYING
    ret

.end_keys:
    cmp  byte [key_state + SC_ENTER], 1
    je   .to_title
    ret

.title_keys:
    cmp  byte [key_state + SC_ESC], 1
    je   .do_exit
    cmp  byte [key_state + SC_UP], 1
    je   .flip_menu
    cmp  byte [key_state + SC_DOWN], 1
    je   .flip_menu
    cmp  byte [key_state + SC_ENTER], 1
    je   .check_enter
    ret
.flip_menu:
    mov  byte [key_state + SC_UP], 0
    mov  byte [key_state + SC_DOWN], 0
    xor  byte [menu_selection], 1
    ret
.check_enter:
    mov  byte [key_state + SC_ENTER], 0
    cmp  byte [menu_selection], 1
    je   .do_exit
    call NewGame
    mov  byte [game_state], STATE_PLAYING
    ret
.do_exit:
    mov  byte [game_state], STATE_EXIT
    ret

; -----------------------------------------------------------------------------
RenderPlayingPreview:
    push ax
    push bx
    push cx

    push word COL_SKY_BLUE
    call ClearFrameBuffer
    call DrawMap
    call UpdateHUD
    call DrawEnemies

    ; Mario Draw
    mov  ax, [mario_world_x]
    sub  ax, [camera_x]
    xor  bx, bx
    mov  bl, [mario_facing]
    
    cmp  byte [mario_invuln_timer], 0
    je   .check_form
    or   bx, SPR_FLAG_BLINK
    
    ; Only decrement timer in Playing state
    cmp  byte [game_state], STATE_PLAYING
    jne  .check_form
    dec  byte [mario_invuln_timer]

.check_form:
    cmp  byte [mario_hp], HP_SUPER
    je   .draw_super
    push ax
    push word [mario_world_y]
    push word spr_mario_small_stand
    push word TILE_SIZE
    push bx
    call DrawSprite
    jmp  .draw_mushroom

.draw_super:
    push ax
    push word [mario_world_y]       ; NO SUBTRACTION - Feet are naturally placed!
    push word spr_mario_super_stand
    push word SUPER_MARIO_HEIGHT
    push bx
    call DrawSprite

.draw_mushroom:
    cmp  byte [mush_active], 1
    jne  .done_preview
    mov  ax, [mush_x]
    sub  ax, [camera_x]
    push ax
    push word [mush_y]
    push word spr_mushroom
    push word TILE_SIZE
    push word SPR_FLAG_NONE
    call DrawSprite

.done_preview:
    pop  cx
    pop  bx
    pop  ax
    ret

; -----------------------------------------------------------------------------
DrawTitleScreen:
    push ax
    push word COL_SKY_BLUE
    call ClearFrameBuffer
    xor  ax, ax
.border_x:
    push ax
    push word 0
    push word TILE_BRICK
    call DrawTile
    push ax
    push word 176
    push word TILE_BRICK
    call DrawTile
    add  ax, 16
    cmp  ax, 320
    jl   .border_x
    mov  ax, 16
.ground_x:
    push ax
    push word 160
    push word TILE_GROUND
    call DrawTile
    add  ax, 16
    cmp  ax, 304
    jl   .ground_x

    push word 64
    push word 28
    push word 192
    push word 42
    push word COL_BLACK
    call FillRect
    push word 116
    push word 36
    push word str_title_main
    push word COL_MARIO_RED
    call DrawString
    push word 116
    push word 52
    push word str_title_sub
    push word COL_WHITE
    call DrawString

    push word 92
    push word 84
    push word 136
    push word 44
    push word COL_BLACK
    call FillRect

    cmp  byte [menu_selection], 0
    jne  .exit_sel
    push word 108
    push word 94
    push word str_menu_start_sel
    push word COL_YELLOW_TEXT
    call DrawString
    push word 108
    push word 112
    push word str_menu_exit_unsel
    push word COL_WHITE
    call DrawString
    jmp  .chars
.exit_sel:
    push word 108
    push word 94
    push word str_menu_start_unsel
    push word COL_WHITE
    call DrawString
    push word 108
    push word 112
    push word str_menu_exit_sel
    push word COL_YELLOW_TEXT
    call DrawString
.chars:
    push word 40
    push word 144
    push word spr_mario_small_stand
    push word 16
    push word 0
    call DrawSprite
    push word 256
    push word 144
    push word spr_goomba_walk
    push word 16
    push word 0
    call DrawSprite
    push word 44
    push word 164
    push word str_team_banner
    push word COL_WHITE
    call DrawString
    push word 36
    push word 180
    push word str_roll_banner
    push word COL_YELLOW_TEXT
    call DrawString
    pop  ax
    ret

; =============================================================================
%include "src/constants.inc"
%include "src/mod05_buffer.inc"
%include "src/mod02_video.inc"
%include "src/mod04_sprites.inc"
%include "src/mod03_map.inc"
%include "src/mod06_camera.inc"
%include "src/mod07_input.inc"
%include "src/mod08_timer.inc"
%include "src/mod09_physics.inc"
%include "src/mod10_collision.inc"
%include "src/mod11_enemies.inc"
%include "src/mod12_items.inc"
%include "src/mod13_hud.inc"
%include "src/mod14_states.inc"
%include "src/mod15_lifecycle.inc"
%include "src/assets_gfx.inc"
%include "src/data.inc"

last_tick dw 0