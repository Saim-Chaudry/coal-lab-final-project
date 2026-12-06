; =============================================================================
; File:        src/assets_gfx.inc
; Module:      Module 4 & 13 - Original Sprites, Tiles, and Custom 8x8 Font
; Assigned To: Zara Asif (23F-3086)
; Description: 100% original pixel-art bitmaps matching Figure 14 and an
;              original 8x8 bitmap font table (ASCII 32..95) so no BIOS ROM
;              memory is ever accessed.
; =============================================================================

; =============================================================================
; CUSTOM 8x8 BITMAP FONT TABLE (ASCII 32 ' ' through ASCII 95 '_')
; =============================================================================
custom_font_8x8:
    db 00h,00h,00h,00h,00h,00h,00h,00h ; 32 ' '
    db 18h,3Ch,3Ch,18h,18h,00h,18h,00h ; 33 '!'
    db 66h,66h,24h,00h,00h,00h,00h,00h ; 34 '"'
    db 6Ch,6Ch,0FEh,6Ch,0FEh,6Ch,6Ch,00h ; 35 '#'
    db 18h,3Eh,60h,3Ch,06h,7Ch,18h,00h ; 36 '$'
    db 00h,0C6h,0CCh,18h,30h,66h,0C6h,00h ; 37 '%'
    db 38h,6Ch,38h,76h,0DCh,0CCh,76h,00h ; 38 '&'
    db 18h,18h,30h,00h,00h,00h,00h,00h ; 39 '''
    db 0Ch,18h,30h,30h,30h,18h,0Ch,00h ; 40 '('
    db 30h,18h,0Ch,0Ch,0Ch,18h,30h,00h ; 41 ')'
    db 00h,66h,3Ch,0FFh,3Ch,66h,00h,00h ; 42 '*'
    db 00h,18h,18h,7Eh,18h,18h,00h,00h ; 43 '+'
    db 00h,00h,00h,00h,00h,18h,18h,30h ; 44 ','
    db 00h,00h,00h,7Eh,00h,00h,00h,00h ; 45 '-'
    db 00h,00h,00h,00h,00h,18h,18h,00h ; 46 '.'
    db 06h,0Ch,18h,30h,60h,0C0h,80h,00h ; 47 '/'
    db 3Ch,66h,6Eh,76h,66h,66h,3Ch,00h ; 48 '0'
    db 18h,38h,18h,18h,18h,18h,7Eh,00h ; 49 '1'
    db 3Ch,66h,06h,1Ch,30h,66h,7Eh,00h ; 50 '2'
    db 3Ch,66h,06h,1Ch,06h,66h,3Ch,00h ; 51 '3'
    db 0Ch,1Ch,3Ch,6Ch,7Eh,0Ch,1Eh,00h ; 52 '4'
    db 7Eh,60h,7Ch,06h,06h,66h,3Ch,00h ; 53 '5'
    db 1Ch,30h,60h,7Ch,66h,66h,3Ch,00h ; 54 '6'
    db 7Eh,66h,06h,0Ch,18h,18h,18h,00h ; 55 '7'
    db 3Ch,66h,66h,3Ch,66h,66h,3Ch,00h ; 56 '8'
    db 3Ch,66h,66h,3Eh,06h,0Ch,38h,00h ; 57 '9'
    db 00h,18h,18h,00h,00h,18h,18h,00h ; 58 ':'
    db 00h,18h,18h,00h,00h,18h,18h,30h ; 59 ';'
    db 0Ch,18h,30h,60h,30h,18h,0Ch,00h ; 60 '<'
    db 00h,00h,7Eh,00h,00h,7Eh,00h,00h ; 61 '='
    db 30h,18h,0Ch,06h,0Ch,18h,30h,00h ; 62 '>'
    db 3Ch,66h,06h,0Ch,18h,00h,18h,00h ; 63 '?'
    db 3Ch,66h,6Eh,6Eh,60h,62h,3Ch,00h ; 64 '@'
    db 18h,3Ch,66h,66h,7Eh,66h,66h,00h ; 65 'A'
    db 7Ch,66h,66h,7Ch,66h,66h,7Ch,00h ; 66 'B'
    db 3Ch,66h,60h,60h,60h,66h,3Ch,00h ; 67 'C'
    db 78h,6Ch,66h,66h,66h,6Ch,78h,00h ; 68 'D'
    db 7Eh,60h,60h,78h,60h,60h,7Eh,00h ; 69 'E'
    db 7Eh,60h,60h,78h,60h,60h,60h,00h ; 70 'F'
    db 3Ch,66h,60h,6Eh,66h,66h,3Eh,00h ; 71 'G'
    db 66h,66h,66h,7Eh,66h,66h,66h,00h ; 72 'H'
    db 3Ch,18h,18h,18h,18h,18h,3Ch,00h ; 73 'I'
    db 1Eh,0Ch,0Ch,0Ch,0CCh,0CCh,78h,00h ; 74 'J'
    db 66h,6Ch,78h,70h,78h,6Ch,66h,00h ; 75 'K'
    db 60h,60h,60h,60h,60h,60h,7Eh,00h ; 76 'L'
    db 0C6h,0EEh,0FEh,0FEh,0D6h,0C6h,0C6h,00h ; 77 'M'
    db 66h,76h,7Eh,7Eh,6Eh,66h,66h,00h ; 78 'N'
    db 3Ch,66h,66h,66h,66h,66h,3Ch,00h ; 79 'O'
    db 7Ch,66h,66h,7Ch,60h,60h,60h,00h ; 80 'P'
    db 3Ch,66h,66h,66h,6Ah,6Ch,36h,00h ; 81 'Q'
    db 7Ch,66h,66h,7Ch,6Ch,66h,66h,00h ; 82 'R'
    db 3Ch,66h,60h,3Ch,06h,66h,3Ch,00h ; 83 'S'
    db 7Eh,18h,18h,18h,18h,18h,18h,00h ; 84 'T'
    db 66h,66h,66h,66h,66h,66h,3Ch,00h ; 85 'U'
    db 66h,66h,66h,66h,66h,3Ch,18h,00h ; 86 'V'
    db 0C6h,0C6h,0C6h,0D6h,0FEh,0EEh,0C6h,00h ; 87 'W'
    db 66h,66h,3Ch,18h,3Ch,66h,66h,00h ; 88 'X'
    db 66h,66h,66h,3Ch,18h,18h,18h,00h ; 89 'Y'
    db 7Eh,06h,0Ch,18h,30h,60h,7Eh,00h ; 90 'Z'
    db 3Ch,30h,30h,30h,30h,30h,3Ch,00h ; 91 '['
    db 18h,18h,18h,18h,18h,18h,18h,00h ; 92 '|' (mapped from ASCII 124)
    db 3Ch,0Ch,0Ch,0Ch,0Ch,0Ch,3Ch,00h ; 93 ']'
    db 10h,38h,6Ch,0C6h,00h,00h,00h,00h ; 94 '^'
    db 00h,00h,00h,00h,00h,00h,0FEh,00h ; 95 '_'

; --- 1. Ground Tile (16x16) ---
tile_ground_bmp:
    times 16 db 2Fh
    times 2  db 02h,02h,2Fh,02h,02h,02h,2Fh,02h,02h,2Fh,02h,02h,02h,2Fh,02h,02h
    times 16 db 02h
    times 3  db 06h,06h,06h,40h,06h,06h,06h,06h,06h,06h,40h,06h,06h,06h,06h,06h
    times 3  db 06h,40h,06h,06h,06h,06h,00h,06h,06h,06h,06h,06h,40h,06h,06h,06h
    times 3  db 06h,06h,06h,06h,40h,06h,06h,06h,06h,00h,06h,06h,06h,06h,06h,40h
    times 3  db 06h,06h,00h,06h,06h,06h,06h,40h,06h,06h,06h,06h,06h,00h,06h,06h

; --- 2. Brick Tile (16x16) ---
tile_brick_bmp:
    times 3 db 06h,06h,06h,06h,06h,06h,06h,00h,06h,06h,06h,06h,06h,06h,06h,00h
    times 16 db 00h
    times 3 db 06h,06h,06h,00h,06h,06h,06h,06h,06h,06h,06h,00h,06h,06h,06h,06h
    times 16 db 00h
    times 3 db 06h,06h,06h,06h,06h,06h,06h,00h,06h,06h,06h,06h,06h,06h,06h,00h
    times 16 db 00h
    times 3 db 06h,06h,06h,00h,06h,06h,06h,06h,06h,06h,06h,00h,06h,06h,06h,06h
    times 16 db 00h

; --- 3. Question '?' Block (16x16) ---
tile_qblock_bmp:
    db 06h,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,2Ah,06h
    db 2Ah,2Bh,06h,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,0Fh,0Fh,0Fh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,0Fh,0Fh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 2Ah,2Bh,06h,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h,2Bh,06h
    db 2Ah,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,2Bh,06h
    db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h

; --- 4. Empty Block (16x16) ---
tile_empty_bmp:
    times 16 db 06h
    db 06h,40h,00h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,00h,40h,06h
    times 12 db 06h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,06h
    db 06h,40h,00h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,00h,40h,06h
    times 16 db 06h

; --- 5. Stair Block (16x16) ---
tile_stair_bmp:
    times 16 db 42h
    times 14 db 42h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,40h,06h,06h
    times 16 db 06h

; --- 6. Pipe Top-Left & Top-Right & Body (16x16 each) ---
tile_pipe_tl_bmp:
    times 16 db 00h
    times 14 db 02h,2Fh,2Fh,0Fh,0Fh,2Fh,2Fh,2Fh,2Fh,2Fh,2Fh,2Fh,02h,02h,02h,02h
    times 16 db 02h

tile_pipe_tr_bmp:
    times 16 db 00h
    times 14 db 2Fh,2Fh,2Fh,2Fh,2Fh,2Fh,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h
    times 16 db 02h

tile_pipe_bl_bmp:
    times 16 db 00h,00h,02h,2Fh,2Fh,0Fh,0Fh,2Fh,2Fh,2Fh,2Fh,2Fh,2Fh,02h,02h,02h

tile_pipe_br_bmp:
    times 16 db 2Fh,2Fh,2Fh,2Fh,2Fh,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,00h

; --- 7. Flag Pole Tile (16x16) ---
tile_flagpole_bmp:
    times 16 db 00h,00h,00h,00h,00h,00h,00h,02h,2Fh,00h,00h,00h,00h,00h,00h,00h

; --- 8. Coin Sprite (16x16) ---
spr_coin:
    times 2 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,2Bh,2Bh,2Bh,2Bh,0,0,0,0,0,0
    db 0,0,0,0,0,2Bh,0Fh,2Bh,2Bh,2Ah,2Bh,0,0,0,0,0
    times 8 db 0,0,0,0,2Bh,0Fh,2Bh,2Bh,2Bh,2Ah,2Bh,2Bh,0,0,0,0
    db 0,0,0,0,0,2Bh,0Fh,2Bh,2Bh,2Ah,2Bh,0,0,0,0,0
    db 0,0,0,0,0,0,2Bh,2Bh,2Bh,2Bh,0,0,0,0,0,0
    times 2 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

; --- 9. Mushroom Power-Up Sprite (16x16) ---
spr_mushroom:
    db 0,0,0,0,0,28h,28h,28h,28h,28h,28h,0,0,0,0,0
    db 0,0,0,28h,28h,0Fh,0Fh,28h,28h,0Fh,0Fh,28h,28h,0,0,0
    db 0,0,28h,0Fh,0Fh,0Fh,0Fh,28h,28h,0Fh,0Fh,0Fh,0Fh,28h,0,0
    db 0,28h,0Fh,0Fh,0Fh,0Fh,28h,28h,28h,28h,0Fh,0Fh,0Fh,0Fh,28h,0
    db 0,28h,28h,28h,28h,28h,28h,0Fh,0Fh,28h,28h,28h,28h,28h,28h,0
    db 28h,28h,0Fh,0Fh,28h,28h,0Fh,0Fh,0Fh,0Fh,28h,28h,0Fh,0Fh,28h,28h
    db 28h,0Fh,0Fh,0Fh,28h,28h,0Fh,0Fh,0Fh,0Fh,28h,28h,0Fh,0Fh,0Fh,28h
    db 28h,0Fh,0Fh,0Fh,28h,28h,28h,28h,28h,28h,28h,28h,0Fh,0Fh,0Fh,28h
    db 0,28h,28h,28h,28h,28h,28h,28h,28h,28h,28h,28h,28h,28h,28h,0
    times 5 db 0,0,0,0,42h,42h,06h,42h,42h,06h,42h,42h,0,0,0,0
    times 2 db 0,0,0,0,0,42h,42h,42h,42h,42h,42h,0,0,0,0,0

; --- 10. Goomba Walk & Flat Sprites (16x16) ---
spr_goomba_walk:
    db 0,0,0,0,0,0,06h,06h,06h,06h,0,0,0,0,0,0
    db 0,0,0,0,0,06h,06h,06h,06h,06h,06h,0,0,0,0,0
    db 0,0,0,0,06h,06h,06h,06h,06h,06h,06h,06h,0,0,0,0
    db 0,0,0,06h,06h,0Fh,0Fh,06h,06h,0Fh,0Fh,06h,06h,0,0,0
    db 0,0,06h,06h,06h,0Fh,08h,06h,06h,08h,0Fh,06h,06h,06h,0,0
    db 0,0,06h,06h,06h,0Fh,08h,06h,06h,08h,0Fh,06h,06h,06h,0,0
    db 0,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,0
    db 0,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,0
    db 0,0,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,0,0
    times 4 db 0,0,0,0,0,42h,42h,42h,42h,42h,42h,0,0,0,0,0
    times 3 db 0,0,0,08h,08h,08h,0,0,0,0,08h,08h,08h,0,0,0

spr_goomba_flat:
    times 8 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    times 2 db 0,0,0,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,0,0,0
    times 2 db 0,0,06h,06h,0Fh,08h,06h,06h,06h,06h,08h,0Fh,06h,06h,0,0
    times 2 db 0,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,0
    times 2 db 0,0,0,08h,08h,42h,42h,42h,42h,42h,42h,08h,08h,0,0,0

; --- 11. Koopa Troopa & Shell Sprites (16x16) ---
spr_koopa_walk:
    db 0,0,0,0,0,2Bh,2Bh,2Bh,2Bh,0,0,0,0,0,0,0
    db 0,0,0,0,2Bh,0Fh,08h,2Bh,2Bh,0,0,0,0,0,0,0
    db 0,0,0,0,2Bh,2Bh,2Bh,2Bh,2Bh,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,2Bh,2Bh,0,0,0,0,0,0,0,0
    times 4 db 0,0,0,0,2Fh,2Fh,02h,2Fh,2Fh,02h,2Fh,2Fh,0,0,0,0
    times 3 db 0,0,0,2Fh,02h,2Fh,2Fh,2Fh,2Fh,2Fh,02h,2Fh,2Fh,0,0,0
    times 2 db 0,0,0,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0,0,0
    times 3 db 0,0,0,0,2Bh,2Bh,2Bh,0,0,2Bh,2Bh,2Bh,0,0,0,0

spr_koopa_shell:
    times 4 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    times 3 db 0,0,0,0,2Fh,2Fh,02h,2Fh,2Fh,02h,2Fh,2Fh,0,0,0,0
    times 4 db 0,0,0,2Fh,02h,2Fh,2Fh,02h,02h,2Fh,2Fh,02h,2Fh,0,0,0
    times 3 db 0,0,0,0Fh,0Fh,08h,0Fh,0Fh,0Fh,0Fh,08h,0Fh,0Fh,0,0,0
    times 2 db 0,0,0,0,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0Fh,0,0,0,0

; --- 12. Small Mario Sprites (Stand, Run, Jump - 16x16) ---
spr_mario_small_stand:
    db 0,0,0,0,0,28h,28h,28h,28h,28h,0,0,0,0,0,0
    db 0,0,0,0,28h,28h,28h,28h,28h,28h,28h,28h,28h,0,0,0
    db 0,0,0,0,06h,06h,06h,42h,42h,08h,42h,0,0,0,0,0
    db 0,0,0,06h,42h,06h,42h,42h,42h,08h,42h,42h,42h,0,0,0
    db 0,0,0,06h,42h,06h,06h,42h,42h,42h,06h,42h,42h,42h,0,0
    db 0,0,0,06h,06h,42h,42h,42h,42h,06h,06h,06h,06h,0,0,0
    db 0,0,0,0,0,42h,42h,42h,42h,42h,42h,0,0,0,0,0
    db 0,0,0,0,28h,28h,20h,28h,28h,20h,28h,28h,0,0,0,0
    db 0,0,0,28h,28h,28h,20h,28h,28h,20h,28h,28h,28h,0,0,0
    db 0,0,28h,28h,28h,28h,20h,20h,20h,20h,28h,28h,28h,28h,0,0
    db 0,0,42h,42h,28h,20h,2Bh,20h,20h,2Bh,20h,28h,42h,42h,0,0
    db 0,0,42h,42h,42h,20h,20h,20h,20h,20h,20h,42h,42h,42h,0,0
    db 0,0,42h,42h,20h,20h,20h,20h,20h,20h,20h,20h,42h,42h,0,0
    db 0,0,0,0,20h,20h,20h,0,0,20h,20h,20h,0,0,0,0
    db 0,0,0,06h,06h,06h,0,0,0,0,06h,06h,06h,0,0,0
    db 0,0,06h,06h,06h,06h,0,0,0,0,06h,06h,06h,06h,0,0

spr_mario_small_run:
    db 0,0,0,0,0,28h,28h,28h,28h,28h,0,0,0,0,0,0
    db 0,0,0,0,28h,28h,28h,28h,28h,28h,28h,28h,28h,0,0,0
    db 0,0,0,0,06h,06h,06h,42h,42h,08h,42h,0,0,0,0,0
    db 0,0,0,06h,42h,06h,42h,42h,42h,08h,42h,42h,42h,0,0,0
    db 0,0,0,06h,42h,06h,06h,42h,42h,42h,06h,42h,42h,42h,0,0
    db 0,0,0,06h,06h,42h,42h,42h,42h,06h,06h,06h,06h,0,0,0
    db 0,0,0,0,0,42h,42h,42h,42h,42h,42h,0,0,0,0,0
    db 0,0,42h,28h,28h,28h,20h,28h,28h,20h,28h,28h,0,0,0,0
    db 0,0,42h,28h,28h,28h,20h,20h,20h,20h,28h,28h,42h,0,0,0
    db 0,0,0,0,28h,20h,2Bh,20h,20h,2Bh,20h,28h,42h,0,0,0
    db 0,0,0,0,20h,20h,20h,20h,20h,20h,20h,20h,0,0,0,0
    db 0,0,0,20h,20h,20h,20h,20h,20h,20h,20h,0,0,0,0,0
    db 0,0,06h,06h,20h,20h,0,0,0,20h,20h,06h,06h,0,0,0
    db 0,0,06h,06h,0,0,0,0,0,0,0,06h,06h,06h,0,0
    times 2 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

spr_mario_small_jump:
    db 0,0,0,0,0,28h,28h,28h,28h,28h,0,0,42h,42h,0,0
    db 0,0,0,0,28h,28h,28h,28h,28h,28h,28h,28h,28h,42h,0,0
    db 0,0,0,0,06h,06h,06h,42h,42h,08h,42h,28h,28h,0,0,0
    db 0,0,0,06h,42h,06h,42h,42h,42h,08h,42h,42h,42h,0,0,0
    db 0,0,0,06h,42h,06h,06h,42h,42h,42h,06h,42h,42h,42h,0,0
    db 0,0,0,06h,06h,42h,42h,42h,42h,06h,06h,06h,06h,0,0,0
    db 0,0,0,0,0,42h,42h,42h,42h,42h,42h,28h,0,0,0,0
    db 0,0,0,28h,28h,28h,20h,28h,28h,20h,28h,28h,0,0,0,0
    db 0,0,28h,28h,28h,28h,20h,20h,20h,20h,28h,0,0,0,0,0
    db 0,42h,42h,28h,20h,20h,2Bh,20h,20h,2Bh,20h,0,0,0,0,0
    db 0,42h,0,0,20h,20h,20h,20h,20h,20h,20h,20h,06h,06h,0,0
    db 0,0,0,20h,20h,20h,20h,20h,20h,20h,20h,20h,06h,06h,0,0
    db 0,0,06h,06h,20h,20h,0,0,0,0,0,0,0,0,0,0
    db 0,0,06h,06h,0,0,0,0,0,0,0,0,0,0,0,0
    times 2 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

; --- 13. Super Mario Sprite (16x32) ---
spr_mario_super_stand:
    times 2 db 0,0,0,0,0,28h,28h,28h,28h,28h,0,0,0,0,0,0
    times 2 db 0,0,0,0,28h,28h,28h,28h,28h,28h,28h,28h,28h,0,0,0
    times 2 db 0,0,0,0,06h,06h,06h,42h,42h,08h,42h,0,0,0,0,0
    times 2 db 0,0,0,06h,42h,06h,42h,42h,42h,08h,42h,42h,42h,0,0,0
    times 2 db 0,0,0,06h,42h,06h,06h,42h,42h,42h,06h,42h,42h,42h,0,0
    times 2 db 0,0,0,06h,06h,42h,42h,42h,42h,06h,06h,06h,06h,0,0,0
    times 2 db 0,0,0,0,0,42h,42h,42h,42h,42h,42h,0,0,0,0,0
    times 2 db 0,0,0,0,28h,28h,20h,28h,28h,20h,28h,28h,0,0,0,0
    times 2 db 0,0,0,28h,28h,28h,20h,28h,28h,20h,28h,28h,28h,0,0,0
    times 2 db 0,0,28h,28h,28h,28h,20h,20h,20h,20h,28h,28h,28h,28h,0,0
    times 2 db 0,0,42h,42h,28h,20h,2Bh,20h,20h,2Bh,20h,28h,42h,42h,0,0
    times 2 db 0,0,42h,42h,42h,20h,20h,20h,20h,20h,20h,42h,42h,42h,0,0
    times 2 db 0,0,42h,42h,20h,20h,20h,20h,20h,20h,20h,20h,42h,42h,0,0
    times 2 db 0,0,0,0,20h,20h,20h,0,0,20h,20h,20h,0,0,0,0
    times 2 db 0,0,0,06h,06h,06h,0,0,0,0,06h,06h,06h,0,0,0
    times 2 db 0,0,06h,06h,06h,06h,0,0,0,0,06h,06h,06h,06h,0,0

; --- 14. HUD Heart Icons (16x8 each) ---
spr_heart_full:
    db 0,0,28h,28h,0,0,28h,28h,0,0,0,0,0,0,0,0
    db 0,28h,0Fh,28h,28h,28h,28h,28h,28h,0,0,0,0,0,0,0
    db 0,28h,28h,28h,28h,28h,28h,28h,28h,0,0,0,0,0,0,0
    db 0,0,28h,28h,28h,28h,28h,28h,0,0,0,0,0,0,0,0
    db 0,0,0,28h,28h,28h,28h,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,28h,28h,0,0,0,0,0,0,0,0,0,0
    times 2 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

spr_heart_empty:
    db 0,0,08h,08h,0,0,08h,08h,0,0,0,0,0,0,0,0
    db 0,08h,00h,08h,08h,08h,00h,08h,08h,0,0,0,0,0,0,0
    db 0,08h,00h,00h,08h,00h,00h,00h,08h,0,0,0,0,0,0,0
    db 0,0,08h,00h,00h,00h,00h,08h,0,0,0,0,0,0,0,0
    db 0,0,0,08h,00h,00h,08h,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,08h,08h,0,0,0,0,0,0,0,0,0,0
    times 2 db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0