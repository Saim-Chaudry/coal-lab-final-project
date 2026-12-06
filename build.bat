@echo off
REM ===========================================================================
REM SUPER MARIO ENGINE - VISUAL STUDIO 2022 + NASM + DOSBOX BUILD SCRIPT
REM ===========================================================================

REM If nasm.exe is not in your system PATH, put its full path below (or copy nasm.exe into C:\mario_project)
set NASM_CMD=nasm

echo [1/2] Assembling mario.asm into MARIO.COM...
%NASM_CMD% -f bin mario.asm -o MARIO.COM

if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Assembly failed! Check the line number reported above in VS 2022.
    exit /b %errorlevel%
)

echo [SUCCESS] MARIO.COM built cleanly with zero errors!

REM If you run "build.bat run", it will automatically launch DOSBox and run MARIO.COM
if /I "%1"=="run" (
    echo [2/2] Launching MARIO.COM in DOSBox...
    if exist "C:\Program Files (x86)\DOSBox-0.74-3\DOSBox.exe" (
        "C:\Program Files (x86)\DOSBox-0.74-3\DOSBox.exe" -c "mount c C:\mario_project" -c "c:" -c "MARIO.COM"
    ) else (
        echo [INFO] Open DOSBox manually and run: mount c C:\mario_project
    )
)