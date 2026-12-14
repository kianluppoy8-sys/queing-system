@echo off
setlocal
cd /d "%~dp0"
title Build - CLI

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
echo  Compiling CLI apps with g++ ...
g++ -std=c++17 -O2 -Wall -Wextra -static -o student_panel.exe student_panel.cpp
if errorlevel 1 goto failed
g++ -std=c++17 -O2 -Wall -Wextra -static -o staff_panel.exe staff_panel.cpp
if errorlevel 1 goto failed
g++ -std=c++17 -O2 -Wall -Wextra -mwindows -static -o display_panel.exe display_panel.cpp -lgdiplus -ldwmapi
goto check

:clang
echo.
echo  Compiling CLI apps with clang++ ...
clang++ -std=c++17 -O2 -Wall -Wextra -o student_panel.exe student_panel.cpp
if errorlevel 1 goto failed
clang++ -std=c++17 -O2 -Wall -Wextra -o staff_panel.exe staff_panel.cpp
if errorlevel 1 goto failed
clang++ -std=c++17 -O2 -Wall -Wextra -mwindows -o display_panel.exe display_panel.cpp -lgdiplus -ldwmapi
goto check

:msvc
echo.
echo  Compiling CLI apps with MSVC ...
cl /std:c++17 /EHsc /O2 /Fe:student_panel.exe student_panel.cpp
if errorlevel 1 goto failed
cl /std:c++17 /EHsc /O2 /Fe:staff_panel.exe staff_panel.cpp
if errorlevel 1 goto failed
cl /std:c++17 /EHsc /O2 /Fe:display_panel.exe display_panel.cpp /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib gdiplus.lib dwmapi.lib
goto check

:failed
echo.
echo  BUILD FAILED. Read the compiler messages above.
if /I not "%~1"=="nopause" pause
exit /b 1

:check
echo.
echo  Build successful:
echo      student_panel.exe
echo      staff_panel.exe
echo      display_panel.exe
echo.
echo  Run each in its own terminal in this folder:
echo      student_panel.exe
echo      staff_panel.exe
echo      display_panel.exe   (Now Serving GUI window, no input)
echo.
echo  They all share queue_data.txt in this folder.
echo.
if /I not "%~1"=="nopause" pause
endlocal
