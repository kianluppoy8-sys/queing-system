@echo off
setlocal
title Build All - School Queuing System

echo ============================================
echo   Building DESKTOP APP
echo ============================================
call "%~dp0desktop\build.bat" nopause
if errorlevel 1 goto failed

echo.
echo ============================================
echo   Building CLI APPS
echo ============================================
call "%~dp0cli\build.bat" nopause
if errorlevel 1 goto failed

echo.
echo ============================================
echo   ALL BUILDS SUCCESSFUL
echo ============================================
echo.
echo   Desktop:  desktop\queue_desktop.exe
echo   CLI:      cli\student_panel.exe
echo             cli\staff_panel.exe
echo.
pause
exit /b 0

:failed
echo.
echo  Build stopped because of an error above.
pause
exit /b 1
