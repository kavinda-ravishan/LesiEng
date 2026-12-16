@echo off
@REM  set BUILD_CONFIG=Release
set BUILD_CONFIG=Debug

set "SCRIPT_DIR=%~dp0"
set "PROJECT_DIR=%SCRIPT_DIR%.."
set "BUILD_DIR=%PROJECT_DIR%\build"
set "EXE_FILE_PATH=%BUILD_DIR%\app\%BUILD_CONFIG%\app.exe"

if exist "%EXE_FILE_PATH%" (
    pushd "%PROJECT_DIR%"
    %EXE_FILE_PATH%
    popd
) else (
    echo "Executable not found."
)
