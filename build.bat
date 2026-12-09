@echo off
REM Builds and runs Safar Express (needs MSYS2 UCRT64: g++, cmake, ninja, git)
set PATH=C:\msys64\ucrt64\bin;%PATH%
cd /d "%~dp0"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto failed
cmake --build build
if errorlevel 1 goto failed
start "" SafarExpress.exe
goto end
:failed
echo.
echo Build failed. Check that MSYS2 is installed at C:\msys64 and that this ran:
echo   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja git
pause
:end
