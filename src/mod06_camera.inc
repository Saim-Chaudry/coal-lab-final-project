; =============================================================================
; File:        src/mod06_camera.inc
; Module:      Module 6 - Camera and Scrolling
; Assigned To: Zara Asif (23F-3086)
; Description: Implements the exact one-way scrolling camera rules and worked
;              example behavior of Section 5.3.
; =============================================================================

; -----------------------------------------------------------------------------
; Procedure:   UpdateCamera
; Purpose:     Updates camera_x once per frame after Mario moves (Section 5.3):
;              1. screen_x = mario_world_x - camera_x
;              2. If screen_x > 160, new_camera = mario_world_x - 160
;              3. Clamp new_camera <= 640 (MAX_CAMERA_X)
;              4. camera_x = max(camera_x, new_camera) (never scrolls left)
;              5. Left wall clamp: if mario_world_x < camera_x, stop Mario
;              6. Right level end clamp: if mario_world_x > 944, stop Mario
; Inputs:      None (uses mario_world_x and camera_x)
; Outputs:     camera_x and mario_world_x clamped per Section 5.3
; Registers:   All registers preserved
; -----------------------------------------------------------------------------
UpdateCamera:
    push ax
    push bx

    mov  ax, [mario_world_x]        ; AX = mario_world_x
    mov  bx, [camera_x]             ; BX = current camera_x

    ; Step 1 & 2: Check if screen_x = mario_world_x - camera_x > 160
    sub  ax, bx                     ; AX = screen_x
    cmp  ax, CAMERA_FOLLOW_X        ; Compare with 160
    jle  .check_boundaries

    ; Compute new_camera = mario_world_x - 160
    mov  ax, [mario_world_x]
    sub  ax, CAMERA_FOLLOW_X

    ; Step 3: Limit new_camera <= 640 (MAX_CAMERA_X)
    cmp  ax, MAX_CAMERA_X
    jle  .check_monotonic
    mov  ax, MAX_CAMERA_X

.check_monotonic:
    ; Step 4: Never decrease camera_x: camera_x = max(camera_x, new_camera)
    cmp  ax, [camera_x]
    jle  .check_boundaries
    mov  [camera_x], ax

.check_boundaries:
    ; Step 5: Left invisible wall at camera_x
    mov  ax, [mario_world_x]
    cmp  ax, [camera_x]
    jge  .check_right_end
    mov  ax, [camera_x]
    mov  [mario_world_x], ax
    mov  byte [mario_x_frac], 0
    mov  word [mario_vx], 0         ; Horizontal speed = 0 against left edge

.check_right_end:
    ; Step 6: Right edge of level (960 - 16 = 944)
    cmp  ax, WORLD_WIDTH_PX - TILE_SIZE
    jle  .cam_done
    mov  word [mario_world_x], WORLD_WIDTH_PX - TILE_SIZE
    mov  byte [mario_x_frac], 0
    mov  word [mario_vx], 0

.cam_done:
    pop  bx
    pop  ax
    ret