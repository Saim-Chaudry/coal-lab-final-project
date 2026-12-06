; =============================================================================
; File:        src/mod03_map.inc
; Module:      Module 3 - Level Map and Tile Drawing
; Assigned To: Zara Asif (23F-3086)
; Description: Implements ResetMap (REP MOVSB), GetTile(px, py) with signed
;              bounds protection, SetTile, DrawTile, and DrawMap with pixel-
;              smooth camera scrolling and background scenery.
; =============================================================================

; -----------------------------------------------------------------------------
; Procedure:   ResetMap
; Purpose:     Restores the working level map from the original unmodified
;              level map using a single REP MOVSB block copy (Section 4 & 6.1).
; Inputs:      None
; Outputs:     work_level_map restored to initial state
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
ResetMap:
    push cx
    push si
    push di
    push es

    push ds
    pop  es                         ; ES = DS
    mov  si, orig_level_map
    mov  di, work_level_map
    mov  cx, MAP_SIZE_BYTES         ; 720 bytes (60 * 12)
    cld
    rep  movsb

    pop  es
    pop  di
    pop  si
    pop  cx
    ret

; -----------------------------------------------------------------------------
; Procedure:   GetTile
; Purpose:     Converts world pixel coordinates (px, py) into a map tile code
;              from work_level_map. Safely handles negative and out-of-bounds
;              coordinates without reading outside the array.
; Inputs:      Stack [bp+6] = world_px (signed word)
;              Stack [bp+4] = world_py (signed word)
; Outputs:     AX = tile code (AL = code, AH = 0)
; Registers:   BX, CX, DX preserved; AX returns tile code
; -----------------------------------------------------------------------------
GetTile:
    push bp
    mov  bp, sp
    push bx
    push cx
    push dx

    mov  bx, [bp+6]                 ; BX = world_px
    mov  dx, [bp+4]                 ; DX = world_py

    ; Guard against negative or out-of-bounds X (0..959)
    cmp  bx, 0
    jl   .return_sky
    cmp  bx, WORLD_WIDTH_PX
    jge  .return_sky

    ; Guard against negative or out-of-bounds Y (16..191; row 0 is HUD strip)
    cmp  dx, 16
    jl   .return_sky
    cmp  dx, PLAYFIELD_HEIGHT
    jge  .return_sky

    ; Convert pixel to tile grid: col = px >> 4, row = py >> 4
    shr  bx, 4                      ; BX = col (0..59)
    shr  dx, 4                      ; DX = row (1..11)

    ; Compute linear offset: index = (row * 60) + col = (row<<6) - (row<<2) + col
    mov  ax, dx
    shl  ax, 6                      ; AX = row * 64
    shl  dx, 2                      ; DX = row * 4
    sub  ax, dx                     ; AX = row * 60
    add  bx, ax                     ; BX = row * 60 + col

    xor  ah, ah
    mov  al, [work_level_map + bx]
    jmp  .get_done

.return_sky:
    xor  ax, ax                     ; TILE_SKY = 0

.get_done:
    pop  dx
    pop  cx
    pop  bx
    pop  bp
    ret  4

; -----------------------------------------------------------------------------
; Procedure:   SetTile
; Purpose:     Updates a tile at grid coordinates (col, row) in work_level_map.
; Inputs:      Stack [bp+8] = col (0..59)
;              Stack [bp+6] = row (0..11)
;              Stack [bp+4] = new tile code (low byte)
; Outputs:     work_level_map[row * 60 + col] updated
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
SetTile:
    push bp
    mov  bp, sp
    push ax
    push bx
    push dx

    mov  bx, [bp+8]                 ; BX = col
    mov  dx, [bp+6]                 ; DX = row

    cmp  bx, 0
    jl   .set_done
    cmp  bx, MAP_COLS
    jge  .set_done
    cmp  dx, 0
    jl   .set_done
    cmp  dx, MAP_ROWS
    jge  .set_done

    mov  ax, dx
    shl  ax, 6
    shl  dx, 2
    sub  ax, dx                     ; AX = row * 60
    add  bx, ax

    mov  al, [bp+4]
    mov  [work_level_map + bx], al

.set_done:
    pop  dx
    pop  bx
    pop  ax
    pop  bp
    ret  6

; -----------------------------------------------------------------------------
; Procedure:   DrawTile
; Purpose:     Draws a single 16x16 map tile at (screen_x, screen_y) based on
;              its tile code (Appendix A.2).
; Inputs:      Stack [bp+8] = screen_x (signed word)
;              Stack [bp+6] = screen_y (signed word)
;              Stack [bp+4] = tile_code (word)
; Outputs:     Tile drawn to off-screen buffer
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
DrawTile:
    push bp
    mov  bp, sp
    push ax
    push bx

    mov  ax, [bp+4]                 ; AX = tile_code
    and  ax, 00FFh
    jz   .tile_done                 ; 0 = TILE_SKY (nothing to draw)

    cmp  ax, 13
    ja   .tile_done
    mov  bx, ax
    shl  bx, 1                      ; Word index
    mov  bx, [tile_bitmap_table + bx]
    test bx, bx
    jz   .tile_done

    push word [bp+8]                ; screen_x
    push word [bp+6]                ; screen_y
    push bx                         ; bitmap_ptr
    push word TILE_SIZE             ; height = 16
    push word SPR_FLAG_NONE         ; flags = 0
    call DrawSprite

.tile_done:
    pop  bx
    pop  ax
    pop  bp
    ret  6

tile_bitmap_table:
    dw 0                            ; 0  = Sky
    dw tile_ground_bmp              ; 1  = Ground
    dw tile_brick_bmp               ; 2  = Brick
    dw tile_qblock_bmp              ; 3  = '?' Block (Coin)
    dw tile_qblock_bmp              ; 4  = '?' Block (Mushroom)
    dw tile_empty_bmp               ; 5  = Empty Block
    dw tile_pipe_tl_bmp             ; 6  = Pipe Top-Left
    dw tile_pipe_tr_bmp             ; 7  = Pipe Top-Right
    dw tile_pipe_bl_bmp             ; 8  = Pipe Body-Left
    dw tile_pipe_br_bmp             ; 9  = Pipe Body-Right
    dw tile_stair_bmp               ; 10 = Stair Block
    dw spr_coin                     ; 11 = Map Coin
    dw tile_flagpole_bmp            ; 12 = Flag Pole
    dw tile_brick_bmp               ; 13 = Castle Brick

; -----------------------------------------------------------------------------
; Procedure:   DrawScenery
; Purpose:     Draws parallax clouds and bushes in the background (Section 5.3
;              optional bonus) before solid map tiles are drawn.
; Inputs:      None (uses camera_x)
; Outputs:     Scenery rendered into frame_buffer_seg
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
DrawScenery:
    push ax
    push bx
    push cx

    ; Parallax cloud X offset = camera_x >> 1 (half speed scrolling)
    mov  ax, [camera_x]
    shr  ax, 1

    mov  bx, 48
    sub  bx, ax
    push bx
    push word 36
    push word 36
    push word 12
    push word COL_WHITE
    call FillRect

    mov  bx, 180
    sub  bx, ax
    push bx
    push word 28
    push word 44
    push word 14
    push word COL_WHITE
    call FillRect

    mov  bx, 340
    sub  bx, ax
    push bx
    push word 40
    push word 40
    push word 12
    push word COL_WHITE
    call FillRect

    mov  bx, 500
    sub  bx, ax
    push bx
    push word 30
    push word 48
    push word 14
    push word COL_WHITE
    call FillRect

    ; Green bushes along ground (row 9, Y = 148) scrolling at 1x camera_x
    mov  ax, [camera_x]

    mov  bx, 24
    sub  bx, ax
    push bx
    push word 148
    push word 32
    push word 12
    push word COL_PIPE_DARK
    call FillRect

    mov  bx, 320
    sub  bx, ax
    push bx
    push word 148
    push word 40
    push word 12
    push word COL_PIPE_DARK
    call FillRect

    mov  bx, 730
    sub  bx, ax
    push bx
    push word 148
    push word 36
    push word 12
    push word COL_PIPE_DARK
    call FillRect

    pop  cx
    pop  bx
    pop  ax
    ret

; -----------------------------------------------------------------------------
; Procedure:   DrawMap
; Purpose:     Draws the 20 visible columns plus 1 extra partial column of
;              work_level_map starting at first_col = camera_x >> 4 and
;              start_screen_x = -(camera_x & 15) (Section 5.3 & Module 3).
; Inputs:      None (uses camera_x and work_level_map)
; Outputs:     Visible tilemap rendered into frame_buffer_seg
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
DrawMap:
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    call DrawScenery

    ; Compute first visible column: SI = camera_x >> 4
    mov  ax, [camera_x]
    mov  si, ax
    shr  si, 4                      ; SI = first tile column (0..40)

    ; Compute starting screen_x = -(camera_x & 000Fh)
    and  ax, 000Fh
    neg  ax                         ; AX = -0 .. -15
    mov  di, ax                     ; DI = start_screen_x for column loop

    ; Loop rows 1..11 (row 0 is HUD strip)
    mov  dx, 1                      ; DX = current row (1..11)

.row_loop:
    mov  bx, dx
    shl  bx, 6
    mov  ax, dx
    shl  ax, 2
    sub  bx, ax                     ; BX = row * 60

    mov  cx, 21                     ; 20 visible columns + 1 partial column
    push si
    push di

.col_loop:
    cmp  si, MAP_COLS
    jge  .next_col

    push bx
    add  bx, si
    xor  ah, ah
    mov  al, [work_level_map + bx]
    pop  bx

    test al, al
    jz   .next_col

    push dx
    shl  dx, 4                      ; DX = screen_y (16..176)

    push di                         ; screen_x
    push dx                         ; screen_y
    push ax                         ; tile_code
    call DrawTile
    pop  dx

.next_col:
    add  di, TILE_SIZE
    inc  si
    loop .col_loop

    pop  di
    pop  si
    inc  dx
    cmp  dx, MAP_ROWS
    jl   .row_loop

    pop  di
    pop  si
    pop  dx
    pop  cx
    pop  bx
    pop  ax
    ret