// ============================================================
//  SCHOOL QUEUING SYSTEM  -  DESKTOP APP (three windows)
// ------------------------------------------------------------
//  One program, three separate windows:
//      1. Student Queue Kiosk
//      2. Queue Control Center (Registrar + Cashier)
//      3. Now Serving Display (public screen)
//
//  The "database" is a pair of in-memory arrays shared by all
//  windows, so every screen stays in sync with no data file.
// ============================================================

#include "ui_common.h"
#include "student_window.h"
#include "admin_window.h"
#include "display_window.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;

    SetProcessDPIAware();
    initScale();

    GdiplusStartupInput gdiplusInput;
    ULONG_PTR gdiplusToken = 0;
    GdiplusStartup(&gdiplusToken, &gdiplusInput, NULL);

    // ----- Register the student window class -----
    WNDCLASSA studentClass = {};
    studentClass.lpfnWndProc = StudentWindowProc;
    studentClass.hInstance = hInstance;
    studentClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    studentClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    studentClass.lpszClassName = "StudentQueueUI";
    RegisterClassA(&studentClass);

    // ----- Register the admin window class -----
    WNDCLASSA adminClass = {};
    adminClass.lpfnWndProc = AdminWindowProc;
    adminClass.hInstance = hInstance;
    adminClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    adminClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    adminClass.lpszClassName = "AdminQueueUI";
    RegisterClassA(&adminClass);

    // ----- Register the public display window class -----
    WNDCLASSA displayClass = {};
    displayClass.lpfnWndProc = DisplayWindowProc;
    displayClass.hInstance = hInstance;
    displayClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    displayClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    displayClass.lpszClassName = "DisplayQueueUI";
    RegisterClassA(&displayClass);

    RECT workArea;
    SystemParametersInfoA(SPI_GETWORKAREA, 0, &workArea, 0);

    int workWidth = workArea.right - workArea.left;
    int workHeight = workArea.bottom - workArea.top;

    // Student kiosk: left side of the screen.
    int studentWidth = scaled(860);
    int studentHeight = scaled(620);
    if (studentWidth > workWidth - scaled(32)) {
        studentWidth = workWidth - scaled(32);
    }
    if (studentHeight > workHeight - scaled(32)) {
        studentHeight = workHeight - scaled(32);
    }

    int studentX = workArea.left + scaled(16);
    int studentY = workArea.top + scaled(16);

    // Admin panel: right side of the screen.
    int adminWidth = scaled(1000);
    int adminHeight = scaled(620);
    if (adminWidth > workWidth - scaled(32)) {
        adminWidth = workWidth - scaled(32);
    }
    if (adminHeight > workHeight - scaled(32)) {
        adminHeight = workHeight - scaled(32);
    }

    int adminX = workArea.right - adminWidth - scaled(16);
    int adminY = workArea.top + scaled(60);

    if (adminX < workArea.left) {
        adminX = workArea.left;
    }

    // Public display: centered, opens in front of the other panels.
    int displayWidth = scaled(980);
    int displayHeight = scaled(560);
    if (displayWidth > workWidth - scaled(32)) {
        displayWidth = workWidth - scaled(32);
    }
    if (displayHeight > workHeight - scaled(32)) {
        displayHeight = workHeight - scaled(32);
    }

    int displayX = workArea.left + (workWidth - displayWidth) / 2;
    int displayY = workArea.top + (workHeight - displayHeight) / 2;

    gOpenWindows = 3;

    HWND displayWindow = CreateWindowA(
        "DisplayQueueUI",
        "Now Serving Display",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        displayX, displayY, displayWidth, displayHeight,
        NULL, NULL, hInstance, NULL);

    HWND adminWindow = CreateWindowA(
        "AdminQueueUI",
        "Queue Control Center",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        adminX, adminY, adminWidth, adminHeight,
        NULL, NULL, hInstance, NULL);

    HWND studentWindow = CreateWindowA(
        "StudentQueueUI",
        "Student Queue Kiosk",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        studentX, studentY, studentWidth, studentHeight,
        NULL, NULL, hInstance, NULL);

    if (studentWindow == NULL || adminWindow == NULL ||
        displayWindow == NULL) {
        if (studentWindow != NULL) {
            DestroyWindow(studentWindow);
        }
        if (adminWindow != NULL) {
            DestroyWindow(adminWindow);
        }
        if (displayWindow != NULL) {
            DestroyWindow(displayWindow);
        }
        GdiplusShutdown(gdiplusToken);
        return 0;
    }

    ShowWindow(adminWindow, nCmdShow);
    UpdateWindow(adminWindow);

    ShowWindow(studentWindow, nCmdShow);
    UpdateWindow(studentWindow);

    ShowWindow(displayWindow, nCmdShow);
    UpdateWindow(displayWindow);

    MSG message;
    while (GetMessage(&message, NULL, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessage(&message);
    }

    GdiplusShutdown(gdiplusToken);
    return (int)message.wParam;
}
