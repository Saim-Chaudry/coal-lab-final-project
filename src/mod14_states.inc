; =============================================================================
; File:        src/mod14_states.inc
; Module:      Module 14 - Game States, Screens and Menus
; Assigned To: Aiman Ijaz (23F-0813)
; Description: Renders the Pause, Life Lost, Level Complete, and Game Over
;              screens using borders and tidy layouts (Section 5.12).
; =============================================================================

DrawPauseScreen:
    push ax
    ; Draw a dark blue box in the center
    push word 96
    push word 72
    push word 128
    push word 56
    push word COL_PAUSE_SKY
    call FillRect

    ; White border
    push word 96
    push word 72
    push word 128
    push word 2
    push word COL_WHITE
    call FillRect
    push word 96
    push word 126
    push word 128
    push word 2
    push word COL_WHITE
    call FillRect
    push word 96
    push word 72
    push word 2
    push word 56
    push word COL_WHITE
    call FillRect
    push word 222
    push word 72
    push word 2
    push word 56
    push word COL_WHITE
    call FillRect

    ; Text
    push word 128
    push word 88
    push word str_paused
    push word COL_YELLOW_TEXT
    call DrawString

    push word 104
    push word 104
    push word str_resume
    push word COL_WHITE
    call DrawString
    pop  ax
    ret

DrawLifeLostScreen:
    push ax
    push word COL_BLACK
    call ClearFrameBuffer

    push word 120
    push word 60
    push word str_hud_world
    push word COL_WHITE
    call DrawString
    push word 168
    push word 60
    push word str_hud_world_val
    push word COL_WHITE
    call DrawString

    ; Draw Mario
    push word 120
    push word 90
    push word spr_mario_small_stand
    push word TILE_SIZE
    push word SPR_FLAG_NONE
    call DrawSprite

    push word 152
    push word 98
    push word 'x'
    push word COL_WHITE
    call DrawChar

    xor  ax, ax
    mov  al, [lives_count]
    push ax
    push word 168
    push word 98
    push word 1
    call DrawNumber16

    pop  ax
    ret

DrawGameOverScreen:
    push ax
    push word COL_BLACK
    call ClearFrameBuffer

    ; Red border
    push word 40
    push word 30
    push word 240
    push word 2
    push word COL_MARIO_RED
    call FillRect
    push word 40
    push word 170
    push word 240
    push word 2
    push word COL_MARIO_RED
    call FillRect
    push word 40
    push word 30
    push word 2
    push word 140
    push word COL_MARIO_RED
    call FillRect
    push word 278
    push word 30
    push word 2
    push word 140
    push word COL_MARIO_RED
    call FillRect

    push word 124
    push word 60
    push word str_game_over
    push word COL_MARIO_RED
    call DrawString

    push word 96
    push word 90
    push word str_final_score
    push word COL_WHITE
    call DrawString

    push word [score_high]
    push word [score_low]
    push word 192
    push word 90
    push word 6
    call DrawNumber32

    push word 72
    push word 140
    push word str_press_enter
    push word COL_PIPE_GREEN
    call DrawString
    pop  ax
    ret

DrawLevelCompleteScreen:
    push ax
    push word COL_BLACK
    call ClearFrameBuffer

    push word 100
    push word 40
    push word str_level_complete
    push word COL_YELLOW_TEXT
    call DrawString

    push word 80
    push word 70
    push word str_hud_score
    push word COL_WHITE
    call DrawString
    push word [score_high]
    push word [score_low]
    push word 160
    push word 70
    push word 6
    call DrawNumber32

    push word 80
    push word 90
    push word str_hud_time
    push word COL_WHITE
    call DrawString
    push word [time_bonus_display]
    push word 160
    push word 90
    push word 3
    call DrawNumber16

    push word 192
    push word 90
    push word str_time_mul
    push word COL_WHITE
    call DrawString

    push word 80
    push word 110
    push word str_time_bonus
    push word COL_WHITE
    call DrawString
    push word 0
    push word [time_bonus_display]
    push word 160
    push word 110
    push word 6
    call DrawNumber32

    push word 80
    push word 140
    push word str_press_enter
    push word COL_PIPE_GREEN
    call DrawString

    pop  ax
    ret

; Strings for menus
str_paused         db 'P A U S E D', 0
str_resume         db 'Press P to resume', 0
str_game_over      db 'G A M E  O V E R', 0
str_final_score    db 'Final Score:', 0
str_press_enter    db 'Press ENTER to continue', 0
str_level_complete db 'LEVEL COMPLETE!', 0
str_time_mul       db 'x 50', 0
str_time_bonus     db 'BONUS:', 0