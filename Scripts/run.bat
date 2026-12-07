@echo off
set "SCRIPT_DIR=%~dp0"
set "BUILD_DIR=%SCRIPT_DIR%..\build"

@REM  set BUILD_CONFIG=Release
set BUILD_CONFIG=Debug

if exist "%BUILD_DIR%\app\%BUILD_CONFIG%\app.exe" (
    %BUILD_DIR%\app\%BUILD_CONFIG%\app.exe
) else (
    echo "Executable not found."
)
