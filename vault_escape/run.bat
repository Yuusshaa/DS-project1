@echo off
cd /d "%~dp0"
call build.bat
if errorlevel 1 exit /b 1
vault_escape.exe %*
