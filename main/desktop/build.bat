@echo off
setlocal
cd /d "%~dp0"
title Build - Desktop App

where g++ >nul 2>nul
if not errorlevel 1 goto gcc

where clang++ >nul 2>nul
if not errorlevel 1 goto clang

where cl >nul 2>nul
if not errorlevel 1 goto msvc

echo.
echo  ERROR: No C++ compiler was found on this computer.
echo.
echo  Install MinGW-w64:
echo      winget install -e --id MSYS2.MSYS2
echo      then in MSYS2 UCRT64:
echo        pacman -S --needed mingw-w64-ucrt-x86_64-gcc
echo.
if /I not "%~1"=="nopause" pause
exit /b 1

:gcc
echo.
echo  Compiling desktop app with g++ ...
g++ -std=c++17 -O2 -Wall -Wextra -mwindows -o queue_desktop.exe queue_desktop.cpp -lgdiplus -ldwmapi
goto check

:clang
echo.
echo  Compiling desktop app with clang++ ...
clang++ -std=c++17 -O2 -Wall -Wextra -mwindows -o queue_desktop.exe queue_desktop.cpp -lgdiplus -ldwmapi
goto check

:msvc
echo.
echo  Compiling desktop app with MSVC ...
cl /std:c++17 /EHsc /O2 /Fe:queue_desktop.exe queue_desktop.cpp /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib gdiplus.lib dwmapi.lib
goto check

:check
if errorlevel 1 (
    echo.
    echo  BUILD FAILED. Read the compiler messages above.
    if /I not "%~1"=="nopause" pause
    exit /b 1
)

echo.
echo  Build successful: queue_desktop.exe
echo.
echo  Start the app with:
echo      queue_desktop.exe
echo.
echo  It opens three windows:
echo      Student Queue Kiosk
echo      Queue Control Center
echo      Now Serving Display
echo.
if /I not "%~1"=="nopause" pause
endlocal
