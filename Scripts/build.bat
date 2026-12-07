@echo off
set "SCRIPT_DIR=%~dp0"
set "BUILD_DIR=%SCRIPT_DIR%..\build"

@REM  set BUILD_CONFIG=Release
set BUILD_CONFIG=Debug

set CLEAN_BUILD=

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="-c" set CLEAN_BUILD=1
shift
goto parse_args

:args_done
if defined CLEAN_BUILD if exist "%SCRIPT_DIR%..\build" (
    rmdir "%SCRIPT_DIR%..\build" /s /q
)

@REM  cmake -G "Visual Studio 18 2026" -A x64 -S . -B %BUILD_DIR%
@REM  cmake --build %BUILD_DIR% --config %BUILD_CONFIG%

@REM  useing cmake presets
@REM  cmake -S "%SCRIPT_DIR%.." --preset win-vs2026 --fresh
cmake -S "%SCRIPT_DIR%.." --preset win-vs2026
pushd "%SCRIPT_DIR%.."
cmake --build --preset %BUILD_CONFIG%
popd
