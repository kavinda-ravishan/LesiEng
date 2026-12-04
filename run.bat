@echo off

@REM  set BUILD_CONFIG=Release
set BUILD_CONFIG=Debug

set CLEAN_BUILD=

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="-c" set CLEAN_BUILD=1
shift
goto parse_args

:args_done
if defined CLEAN_BUILD if exist ".\build" (
    rmdir ".\build" /s /q
)

@REM  cmake -G "Visual Studio 18 2026" -A x64 -S . -B .\build
@REM  cmake --build .\build --config %BUILD_CONFIG%

@REM  useing cmake presets
@REM  cmake --preset win-vs2026 --fresh
cmake --preset win-vs2026
cmake --build --preset %BUILD_CONFIG%

if exist ".\build\app\%BUILD_CONFIG%\app.exe" (
    .\build\app\%BUILD_CONFIG%\app.exe
) else (
    echo "Executable not found."
)
