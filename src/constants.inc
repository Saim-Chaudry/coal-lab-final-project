; =============================================================================
; File:        src/constants.inc
; Module:      Module 1 - Program Skeleton and Build Setup
; Team:        BS-SE-3A1 | 23F-3005 M.Saim, 23F-3086 Zara, 23F-0813 Aiman
; Description: Named constants (EQU) for display, tiles, scan codes, states,
;              game limits, and 8.8 fixed-point physics (Appendix A.1 - A.5).
; =============================================================================

; --- A.1 Display and Tile Constants ---
VIDEO_SEG               EQU 0A000h      ; VGA Mode 13h video memory segment
MODE_VGA_13H            EQU 0013h       ; 320x200, 256 colours
MODE_TEXT_03H           EQU 0003h       ; 80x25 standard DOS text mode

SCREEN_WIDTH            EQU 320         ; Screen width in pixels
SCREEN_HEIGHT           EQU 200         ; Screen height in pixels
PLAYFIELD_HEIGHT        EQU 192         ; 12 rows * 16 px (bottom 8 px black)
BUFFER_SIZE_BYTES       EQU 64000       ; 320 * 200 bytes
BUFFER_SIZE_WORDS       EQU 32000       ; 64000 / 2 words for REP STOSW/MOVSW

TILE_SIZE               EQU 16          ; 16x16 pixels per standard tile/sprite
SUPER_MARIO_HEIGHT      EQU 32          ; 16x32 pixels for Super Mario
VISIBLE_COLS            EQU 20          ; 320 / 16 visible columns
MAP_ROWS                EQU 12          ; 192 / 16 total rows (Row 0 = HUD)
MAP_COLS                EQU 60          ; Minimum 60 tiles (3 screens wide)
MAP_SIZE_BYTES          EQU 720         ; 60 * 12 bytes
WORLD_WIDTH_PX          EQU 960         ; 60 * 16 pixels
MAX_CAMERA_X            EQU 640         ; WORLD_WIDTH_PX - SCREEN_WIDTH (960-320)
CAMERA_FOLLOW_X         EQU 160         ; Screen X threshold for scrolling

HUD_ROW                 EQU 0           ; Top 16 pixels reserved for HUD
GROUND_ROW_TOP          EQU 10          ; Ground occupies rows 10 and 11
GROUND_ROW_BOT          EQU 11
MARIO_START_X           EQU 32          ; Starting world_x = 32 px
MARIO_START_Y           EQU 144         ; Row 9 * 16 = 144 px (feet at 160)

; --- A.2 Tile Codes ---
TILE_SKY                EQU 0           ; Non-solid background
TILE_GROUND             EQU 1           ; Solid ground block
TILE_BRICK              EQU 2           ; Solid destructible brick
TILE_Q_COIN             EQU 3           ; Solid '?' block containing coin
TILE_Q_MUSHROOM         EQU 4           ; Solid '?' block containing mushroom
TILE_EMPTY              EQU 5           ; Solid used/empty block
TILE_PIPE_TL            EQU 6           ; Solid pipe top-left
TILE_PIPE_TR            EQU 7           ; Solid pipe top-right
TILE_PIPE_BL            EQU 8           ; Solid pipe body-left
TILE_PIPE_BR            EQU 9           ; Solid pipe body-right
TILE_STAIR              EQU 10          ; Solid stair block
TILE_COIN               EQU 11          ; Non-solid collectible coin (+200)
TILE_FLAGPOLE           EQU 12          ; Non-solid flagpole column
TILE_CASTLE             EQU 13          ; Decorative castle brick

; --- A.3 Required Keyboard Scan Codes (Port 60h) ---
SC_ESC                  EQU 01h         ; Back to title / exit from title
SC_P                    EQU 19h         ; Pause / resume
SC_ENTER                EQU 1Ch         ; Select in menus / continue
SC_LSHIFT               EQU 2Ah         ; Run modifier
SC_SPACE                EQU 39h         ; Jump
SC_UP                   EQU 48h         ; Menu highlight up
SC_LEFT                 EQU 4Bh         ; Move left
SC_RIGHT                EQU 4Dh         ; Move right
SC_DOWN                 EQU 50h         ; Menu highlight down
SC_F1                   EQU 3Bh         ; Debug: Toggle Small/Super Mario
SC_F2                   EQU 3Ch         ; Debug: Set Coins = 99 / Test Blink
SC_F3                   EQU 3Dh         ; Debug: Set Time = 5s
SC_F4                   EQU 3Eh         ; Debug: Warp near Flagpole

; --- A.4 Game Limits & Timers (at ~30 FPS) ---
START_LIVES             EQU 3           ; Initial lives
MAX_LIVES               EQU 99          ; Lives cap
HP_SMALL                EQU 1           ; Small Mario HP
HP_SUPER                EQU 2           ; Super Mario HP (max)
START_TIME_SEC          EQU 300         ; 300 seconds on level clock
INVULN_FRAMES           EQU 60          ; ~2 seconds invulnerability (60 frames)
FLAT_GOOMBA_FRAMES      EQU 30          ; ~1 second flattened display
SHELL_GRACE_FRAMES      EQU 8           ; 8 frames kick immunity
DEATH_ANIM_FRAMES       EQU 45          ; ~1.5 seconds death animation
LIFE_LOST_FRAMES        EQU 60          ; ~2 seconds Life-Lost screen
MAX_ENEMIES             EQU 8           ; Max active enemies in table
COINS_FOR_1UP           EQU 100         ; 100 coins -> +1 life

; --- A.5 Physics Constants (8.8 Signed Fixed-Point, ~30 FPS) ---
FP_WALK_ACCEL           EQU 0020h       ; +0.125 px/frame
FP_FRICTION             EQU 0010h       ;  0.0625 px/frame
FP_BRAKE_ACCEL          EQU 0040h       ;  0.25 px/frame (opposite key braking)
FP_MAX_WALK             EQU 0180h       ; +1.5 px/frame
FP_MAX_RUN              EQU 0280h       ; +2.5 px/frame
FP_GRAVITY              EQU 0040h       ; +0.25 px/frame^2
FP_JUMP_START           EQU 0FA80h      ; -5.5 px/frame (two's complement)
FP_JUMP_CUTOFF          EQU 0FE00h      ; -2.0 px/frame (variable jump release)
FP_MAX_FALL             EQU 0400h       ; +4.0 px/frame
FP_STOMP_BOUNCE         EQU 0FD00h      ; -3.0 px/frame
FP_GOOMBA_SPEED         EQU 0080h       ; +0.5 px/frame
FP_KOOPA_SPEED          EQU 00C0h       ; +0.75 px/frame
FP_SHELL_SPEED          EQU 0300h       ; +3.0 px/frame
FP_MUSHROOM_SPEED       EQU 0100h       ; +1.0 px/frame

; --- Section 5.12 Game States ---
STATE_TITLE             EQU 0
STATE_PLAYING           EQU 1
STATE_PAUSED            EQU 2
STATE_DYING             EQU 3
STATE_LIFE_LOST         EQU 4
STATE_WIN_SEQ           EQU 5
STATE_LEVEL_COMPLETE    EQU 6
STATE_GAME_OVER         EQU 7
STATE_EXIT              EQU 8

; --- Sprite Rendering Flags ---
SPR_FLAG_NONE           EQU 00h
SPR_FLAG_FLIP_X         EQU 01h         ; Mirror sprite horizontally (facing left)
SPR_FLAG_BLINK          EQU 02h         ; Invulnerability blink

; --- VGA Mode 13h Default Palette Colour Indices ---
COL_TRANSPARENT         EQU 00h         ; Index 0 = Transparent in sprites
COL_BLACK               EQU 00h         ; Borders / HUD background
COL_WHITE               EQU 0Fh         ; Clouds / Text / Eyes
COL_SKY_BLUE            EQU 37h         ; Classic SMB Overworld Sky Blue
COL_PAUSE_SKY           EQU 01h         ; Darkened blue for Pause overlay
COL_MARIO_RED           EQU 28h         ; Mario cap/shirt, Mushroom cap
COL_MARIO_BLUE          EQU 20h         ; Mario overalls
COL_SKIN_TAN            EQU 42h         ; Mario skin / Goomba stem
COL_HAIR_BROWN          EQU 06h         ; Mario hair/boots, Goomba body, Bricks
COL_GROUND_LIGHT        EQU 40h         ; Ground / Stair highlight
COL_BRICK_MORTAR        EQU 00h         ; Brick mortar lines
COL_QBLOCK_GOLD         EQU 2Bh         ; Question block & Coin gold
COL_QBLOCK_SHADE        EQU 2Ah         ; Question block orange trim
COL_PIPE_GREEN          EQU 2Fh         ; Pipe bright green & Koopa shell
COL_PIPE_DARK           EQU 02h         ; Pipe shadow & Bushes
COL_HEART_RED           EQU 28h         ; Filled HP heart
COL_HEART_EMPTY         EQU 08h         ; Empty HP heart (dark grey)
COL_YELLOW_TEXT         EQU 0Eh         ; Menu highlight & Coin text