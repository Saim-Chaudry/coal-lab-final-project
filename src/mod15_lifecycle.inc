; =============================================================================
; File:        src/mod15_lifecycle.inc
; Module:      Module 15 - Win, Lose, Restart and Clean Exit
; Assigned To: Aiman Ijaz (23F-0813)
; Description: Handles Death logic, Level Complete bonuses, and game resets.
; =============================================================================

TriggerDeath:
    mov  byte [game_state], STATE_DYING
    mov  word [state_timer], DEATH_ANIM_FRAMES
    
    ; If pit death (y >= 192), skip upward hop
    cmp  word [mario_world_y], PLAYFIELD_HEIGHT
    jge  .skip_hop
    mov  word [mario_vy], FP_JUMP_START
    jmp  .done
.skip_hop:
    mov  word [mario_vy], 0
.done:
    ret

TriggerWin:
    mov  byte [game_state], STATE_WIN_SEQ
    mov  word [state_timer], 60     ; 2 seconds of sliding
    
    ; Add standard 2000 points for touching flag
    push word 2000
    call AddScore
    
    ; Mario snaps to flag pole column (col 56 = 896px)
    mov  word [mario_world_x], 896
    mov  word [mario_vx], 0
    mov  word [mario_vy], 0
    ret

UpdateDying:
    dec  word [state_timer]
    jz   .death_done

    ; Apply gravity and move (no collisions!)
    add  word [mario_vy], FP_GRAVITY
    mov  ax, [mario_vy]
    mov  al, ah
    cbw
    add  [mario_world_y], ax
    ret

.death_done:
    dec  byte [lives_count]
    cmp  byte [lives_count], 0
    jg   .has_lives
    mov  byte [game_state], STATE_GAME_OVER
    ret
.has_lives:
    mov  byte [game_state], STATE_LIFE_LOST
    mov  word [state_timer], LIFE_LOST_FRAMES
    ret

UpdateWinSeq:
    dec  word [state_timer]
    jz   .win_done

    ; Slide down pole
    cmp  word [mario_world_y], 144  ; Ground level
    jge  .stop_slide
    add  word [mario_world_y], 2
.stop_slide:
    ret

.win_done:
    ; Convert time left to bonus points
    mov  ax, [level_time]
    mov  [time_bonus_display], ax
    
    ; time_bonus * 50
    mov  cx, ax
    imul cx, 50
    push cx
    call AddScore
    
    mov  byte [game_state], STATE_LEVEL_COMPLETE
    ret

ResetLevel:
    call ResetMap
    mov  word [camera_x], 0
    mov  word [mario_world_x], MARIO_START_X
    mov  word [mario_world_y], MARIO_START_Y
    mov  word [mario_vx], 0
    mov  word [mario_vy], 0
    mov  byte [mario_hp], HP_SMALL
    mov  byte [mario_facing], 0
    mov  word [level_time], START_TIME_SEC
    mov  byte [mush_active], 0
    
    ; Reset enemies (re-initialize table)
    mov  si, enemy_table
    mov  byte [si], 1
    mov  byte [si+1], 0
    mov  word [si+2], 192
    mov  word [si+4], 144
    mov  word [si+6], 0FFFFh
    
    mov  byte [si+10], 1
    mov  byte [si+11], 0
    mov  word [si+12], 400
    mov  word [si+14], 144
    mov  word [si+16], 0FFFFh

    mov  byte [si+20], 2
    mov  byte [si+21], 0
    mov  word [si+22], 608
    mov  word [si+24], 144
    mov  word [si+26], 0FFFFh
    ret

NewGame:
    mov  word [score_low], 0
    mov  word [score_high], 0
    mov  byte [coins_count], 0
    mov  byte [lives_count], START_LIVES
    call ResetLevel
    ret

state_timer dw 0