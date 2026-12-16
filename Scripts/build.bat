@echo off
set "SCRIPT_DIR=%~dp0"
set "PROJECT_DIR=%SCRIPT_DIR%.."
set "CMAKE_PRESET_DIR=%PROJECT_DIR%"
set "BUILD_DIR=%PROJECT_DIR%\build"

@REM  set BUILD_CONFIG=Release
set BUILD_CONFIG=Debug

set CLEAN_BUILD=

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="-c" set CLEAN_BUILD=1
shift
goto parse_args

:args_done
if defined CLEAN_BUILD if exist "%BUILD_DIR%" (
    rmdir "%BUILD_DIR%" /s /q
)

@REM  cmake -G "Visual Studio 18 2026" -A x64 -S . -B %BUILD_DIR%
@REM  cmake --build %BUILD_DIR% --config %BUILD_CONFIG%

@REM  useing cmake presets
@REM  cmake -S "%CMAKE_PRESET_DIR%" --preset win-vs2026 --fresh
cmake -S "%CMAKE_PRESET_DIR%" --preset win-vs2026
pushd "%CMAKE_PRESET_DIR%
cmake --build --preset %BUILD_CONFIG%
popd
