@echo off
REM Uploads this project to https://github.com/WebDesigner786/SafarExpress
REM Create the empty repo on GitHub first, then double-click this file.
cd /d "%~dp0"
set PATH=C:\msys64\ucrt64\bin;C:\Program Files\Git\cmd;%PATH%
git push -u origin main
pause
