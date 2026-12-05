@echo off
setlocal
cd /d "%~dp0.."

set "EXE=%CD%\vault_escape.exe"
set "OUT=%CD%\docs\screenshots"
if exist "%EXE%" goto have_executable
echo Missing executable: "%EXE%" - build the game first.
    exit /b 1
:have_executable
if not exist "%OUT%" mkdir "%OUT%"

call :capture 0 1_1
if errorlevel 1 exit /b 1
call :capture 1 1_2
if errorlevel 1 exit /b 1
call :capture 2 2_1
if errorlevel 1 exit /b 1
call :capture 3 2_2
if errorlevel 1 exit /b 1
call :capture 4 3_1
if errorlevel 1 exit /b 1
call :capture 5 3_2
if errorlevel 1 exit /b 1
call :capture 6 4_1
if errorlevel 1 exit /b 1
call :capture 7 4_2
if errorlevel 1 exit /b 1
call :capture 8 5_1
if errorlevel 1 exit /b 1
call :capture 9 5_2
if errorlevel 1 exit /b 1

echo Wrote 20 screenshots to "%OUT%"
exit /b 0

:capture
"%EXE%" --shot %1 3 "%OUT%\level_%2_mid.png"
if errorlevel 1 exit /b 1
"%EXE%" --shot %1 10000 "%OUT%\level_%2_end.png"
if errorlevel 1 exit /b 1
goto :eof
