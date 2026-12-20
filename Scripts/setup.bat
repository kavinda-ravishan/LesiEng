@echo off
@REM git submodule add https://github.com/glfw/glfw external/glfw-3.5.1
@REM git -C external/glfw-3.5.1 checkout 3.5.1
@REM git add .gitmodules external/glfw-3.5.1

@REM git submodule add https://github.com/microsoft/DirectX-Headers external/DirectX-Headers-1.621.0
@REM git -C external/DirectX-Headers-1.621.0 checkout v1.621.0
@REM git add .gitmodules external/DirectX-Headers-1.621.0

@REM git clone --recurse-submodules https://github.com/kavinda-ravishan/LesiEng.git
git submodule update --init --recursive
