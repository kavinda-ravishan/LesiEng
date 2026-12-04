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

cmake -G "Visual Studio 18 2026" -A x64 -S . -B .\build
cmake --build .\build --config %BUILD_CONFIG%

if exist ".\build\app\%BUILD_CONFIG%\app.exe" (
    .\build\app\%BUILD_CONFIG%\app.exe
) else (
    echo "Executable not found."
)
