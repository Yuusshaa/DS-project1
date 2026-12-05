@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0"

set "CXX=C:\raylib\w64devkit\bin\g++.exe"
set "RAYLIB_DIR=C:\raylib\raylib\src"
set "FLAGS=-std=c++17 -Wall -Wextra -O1 -Isrc/core -Isrc/core/levels -Isrc/gui -I%RAYLIB_DIR%"
set "SOURCES="

for %%S in (src\gui\*.cpp src\core\*.cpp src\core\levels\*.cpp) do (
    set "SOURCES=!SOURCES! %%S"
)

echo Building vault_escape.exe
"%CXX%" %FLAGS% !SOURCES! -L"%RAYLIB_DIR%" -static -static-libgcc -static-libstdc++ -o vault_escape.exe -lraylib -lopengl32 -lgdi32 -lwinmm
if errorlevel 1 exit /b 1

echo Build succeeded: vault_escape.exe
exit /b 0
