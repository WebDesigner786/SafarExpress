@echo off
cd /d "%~dp0"
if exist SafarExpress.exe (start "" SafarExpress.exe) else (echo Run build.bat first. & pause)
