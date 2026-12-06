; =============================================================================
; File:        src/data.inc
; Module:      Module 1 & 3 - Data Layout and Level Map Tables
; Team:        BS-SE-3A1 | 23F-3005 M.Saim, 23F-3086 Zara, 23F-0813 Aiman
; Description: Grouped memory variables for system state, frame buffer segment,
;              hero physics (16.8 / 8.8 fixed-point), camera, HUD, entities,
;              and the 60x12 original and working level maps.
; =============================================================================

; --- System & Memory Variables ---
frame_buffer_seg        dw 0            ; Allocated 64KB off-screen buffer segment
game_state              db STATE_TITLE  ; Current state machine value (Section 5.12)
menu_selection          db 0            ; 0 = START GAME, 1 = EXIT
frame_counter           dw 0            ; Increments every frame (used for blinking/anim)
err_mem_msg             db 'ERROR: Insufficient DOS memory for 64KB Frame Buffer!$'

; --- Camera Variables (Module 6) ---
camera_x                dw 0            ; World X of left screen edge (0..640)

; --- Hero (Mario) Variables (Modules 9, 10, 13) ---
mario_world_x           dw MARIO_START_X ; Integer world X in pixels (0..944)
mario_x_frac            db 0            ; Fractional sub-pixel X (8.8 low byte)
mario_world_y           dw MARIO_START_Y ; Integer world Y of top edge in pixels
mario_y_frac            db 0            ; Fractional sub-pixel Y (8.8 low byte)
mario_prev_feet_y       dw 160          ; Previous frame bottom Y (for stomp test)
mario_vx                dw 0            ; Signed 8.8 horizontal velocity
mario_vy                dw 0            ; Signed 8.8 vertical velocity
mario_facing            db 0            ; 0 = Right, 1 = Left (SPR_FLAG_FLIP_X)
mario_pose              db 0            ; 0 = Stand, 1 = Run, 2 = Jump
mario_on_ground         db 1            ; 1 = Standing on solid tile, 0 = In air
mario_hp                db HP_SMALL     ; 1 = Small Mario, 2 = Super Mario
mario_invuln_timer      db 0            ; Frames remaining of 2s hurt invulnerability
mario_stomp_chain       db 0            ; Consecutive stomps without touching ground
mario_anim_tick         db 0            ; Walking animation sub-timer

; --- HUD, Score, Coins, Lives & Timer Variables (Module 8 & 13) ---
score_low               dw 0            ; 32-bit score low word (ADD)
score_high              dw 0            ; 32-bit score high word (ADC)
coins_count             db 0            ; 0..99 (100 -> +1 life, resets to 0)
lives_count             db START_LIVES  ; Starts at 3, max 99
level_time              dw START_TIME_SEC ; Starts at 300 seconds
time_bonus_display      dw 0            ; Time bonus calculated on Level Complete

; --- UI Text Strings ---
str_title_main          db 'SUPER MARIO', 0
str_title_sub           db 'E N G I N E', 0
str_menu_start_sel      db '> START GAME', 0
str_menu_start_unsel    db '  START GAME', 0
str_menu_exit_sel       db '> EXIT', 0
str_menu_exit_unsel     db '  EXIT', 0
str_team_banner         db 'BS-SE-3A1 | SAIM, ZARA, AIMAN', 0
str_roll_banner         db '23F-3005 | 23F-3086 | 23F-0813', 0

str_hud_score           db 'SCORE', 0
str_hud_score_init      db '000000', 0
str_hud_coins           db 'COINS', 0
str_hud_coins_init      db 'X00', 0
str_hud_world           db 'WORLD', 0
str_hud_world_val       db '1-1', 0
str_hud_time            db 'TIME', 0
str_hud_time_init       db '300', 0
str_hud_lives           db 'LIVES', 0
str_hud_lives_init      db 'X3', 0
str_hud_health          db 'HEALTH', 0

; =============================================================================
; LEVEL MAP (60 Columns x 12 Rows = 720 Bytes) - Section 5.15 Compliant
; =============================================================================
orig_level_map:
times 60 db 0
times 60 db 0
times 56 db 0
db 12, 0, 0, 0
times 16 db 0
db 3
times 15 db 0
db 11, 11, 11
times 21 db 0
db 12, 0, 0, 0
times 56 db 0
db 12, 0, 0, 0
times 21 db 0
db 11, 11, 11, 11
times 16 db 0
db 11, 11, 11
times 12 db 0
db 12, 0, 0, 0
times 10 db 0
db 4, 0, 0, 0
db 2, 3, 2, 4, 2
times 12 db 0
db 2, 3, 2, 2
times 11 db 0
db 2, 3, 2, 2
db 0, 0, 0, 10
db 0, 0, 12, 0, 0, 0
times 36 db 0
db 6, 7
times 14 db 0
db 10, 10
db 0, 0, 12, 13, 13, 13
times 6 db 0
db 11, 11, 11
times 19 db 0
db 6, 7
times 6 db 0
db 8, 9
times 13 db 0
db 10, 10, 10
db 0, 0, 12, 13, 13, 13
times 28 db 0
db 8, 9
times 6 db 0
db 8, 9
times 12 db 0
db 10, 10, 10, 10
db 0, 0, 10, 13, 13, 13
times 22 db 1
db 0, 0
times 17 db 1
db 0, 0, 0
times 16 db 1
times 22 db 1
db 0, 0
times 17 db 1
db 0, 0, 0
times 16 db 1

; Working copy of the level map
work_level_map:
times MAP_SIZE_BYTES db 0

; --- NEW: Module 11 Enemy Table ---
; [0] Type: 0=None, 1=Goomba, 2=Koopa, 3=Shell
; [1] State: 0=Walk, 1=Flat, 2=Shell Idle, 3=Shell Slide
; [2,3] X (word), [4,5] Y (word)
; [6,7] VX (word), [8,9] Timer (word)
enemy_table:
    db 1, 0
    dw 192, 144, 0FFFFh, 0   ; Goomba 1
    db 1, 0
    dw 400, 144, 0FFFFh, 0   ; Goomba 2
    db 2, 0
    dw 608, 144, 0FFFFh, 0   ; Koopa 1
    times 50 db 0            ; 5 empty slots