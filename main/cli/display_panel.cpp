// ============================================================
//  SCHOOL QUEUING SYSTEM  -  LIVE COUNTER DISPLAY (GUI)
// ------------------------------------------------------------
//  Public screen for the waiting area.
//  Unlike student_panel.exe and staff_panel.exe (console only),
//  this program opens a graphical window. It has NO buttons and
//  NO input: it only shows the number each counter is serving.
//
//  Four counters, shown as a 2 x 2 grid:
//      SHS Registrar       SHS Cashier
//      College Registrar   College Cashier
//
//  It reads the same queue_data.txt that the student and staff
//  panels write, once every second, so a NEXT from the staff
//  panel appears on screen within one second.
// ============================================================

#define NOMINMAX
#include <windows.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <string>
#include <fstream>
using namespace std;
using namespace Gdiplus;

// ---------- Constants ----------
const int MAX_TICKETS = 100;
const int NUM_OFFICES = 4;

const string DATA_FILE = "queue_data.txt";

// ---------- Shared queue data ----------
string ticketId[NUM_OFFICES][MAX_TICKETS];
string ticketStatus[NUM_OFFICES][MAX_TICKETS];
int totalIssued[NUM_OFFICES] = {0, 0, 0, 0};

// ---------- Display names ----------
string officeName[NUM_OFFICES] = {
    "SHS REGISTRAR", "SHS CASHIER", "COLLEGE REGISTRAR", "COLLEGE CASHIER"};
string categoryName[NUM_OFFICES] = {
    "DOCUMENTS", "TUITION / FEES", "DOCUMENTS", "TUITION / FEES"};
string ticketPrefix[NUM_OFFICES] = {"SD", "SF", "CD", "CF"};
string windowName[NUM_OFFICES] = {
    "Window 1", "Window 2", "Window 3", "Window 4"};

// ---------- Theme colours ----------
const Color C_TEXT(255, 241, 245, 249);
const Color C_MUTED(255, 148, 163, 184);
const Color C_DIM(255, 100, 116, 139);
const Color C_CARD(255, 18, 27, 44);
const Color C_CARD_2(255, 24, 36, 58);
const Color C_BORDER(255, 39, 54, 78);
const Color C_BLUE(255, 59, 130, 246);
const Color C_AMBER(255, 245, 158, 11);
const Color C_GREEN(255, 34, 197, 94);
const Color C_GREEN_DARK(255, 21, 128, 61);

// Display scale (96 DPI = 1.0, 144 DPI = 1.5).
float gScale = 1.0f;

string lastSignature = "";
int lastMinute = -1;


//  File handling  (same format as the two console programs)

void loadData() {
    for (int office = 0; office < NUM_OFFICES; office++) {
        for (int i = 0; i < MAX_TICKETS; i++) {
            ticketId[office][i] = "";
            ticketStatus[office][i] = "";
        }
        totalIssued[office] = 0;
    }

    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        return;
    }

    string id;
    string status;

    // Each line looks like:  SD001 WAITING
    while (file >> id >> status) {
        int office = -1;

        for (int o = 0; o < NUM_OFFICES; o++) {
            if (id.substr(0, 2) == ticketPrefix[o]) {
                office = o;
            }
        }

        if (office != -1 && totalIssued[office] < MAX_TICKETS) {
            int index = totalIssued[office];
            ticketId[office][index] = id;
            ticketStatus[office][index] = status;
            totalIssued[office]++;
        }
    }

    file.close();
}

// Short text version of the whole queue, used to repaint only
// when something changed.
string queueSignature() {
    string signature = "";

    for (int office = 0; office < NUM_OFFICES; office++) {
        for (int i = 0; i < totalIssued[office]; i++) {
            signature += ticketId[office][i] + ticketStatus[office][i] + ",";
        }
        signature += "|";
    }

    return signature;
}


//  Queue helpers

int countStatus(int office, string status) {
    int count = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == status) {
            count++;
        }
    }

    return count;
}

int servingIndex(int office) {
    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "SERVING") {
            return i;
        }
    }
    return -1;
}


//  Drawing helpers (GDI+)

wstring widen(const string &text) {
    return wstring(text.begin(), text.end());   // tickets are plain ASCII
}

void addRoundRect(GraphicsPath &path, RectF rect, float radius) {
    float d = radius * 2.0f;

    path.AddArc(rect.X, rect.Y, d, d, 180, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0, 90);
    path.AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90, 90);
    path.CloseFigure();
}

void fillRound(Graphics &g, RectF rect, float radius, Color color) {
    GraphicsPath path;
    addRoundRect(path, rect, radius);
    SolidBrush brush(color);
    g.FillPath(&brush, &path);
}

void strokeRound(Graphics &g, RectF rect, float radius, Color color) {
    GraphicsPath path;
    addRoundRect(path, rect, radius);
    Pen pen(color, 1.0f);
    g.DrawPath(&pen, &path);
}

void fillGradientRound(Graphics &g, RectF rect, float radius,
                       Color top, Color bottom) {
    GraphicsPath path;
    addRoundRect(path, rect, radius);
    LinearGradientBrush brush(rect, top, bottom, LinearGradientModeVertical);
    g.FillPath(&brush, &path);
}

void drawText(Graphics &g, const wstring &text, float size, int style,
              Color color, RectF rect,
              StringAlignment align = StringAlignmentNear,
              StringAlignment lineAlign = StringAlignmentNear) {
    Font font(L"Segoe UI", size, style, UnitPixel);
    StringFormat format;
    format.SetAlignment(align);
    format.SetLineAlignment(lineAlign);
    format.SetFormatFlags(StringFormatFlagsNoWrap);
    format.SetTrimming(StringTrimmingEllipsisCharacter);

    SolidBrush brush(color);
    g.DrawString(text.c_str(), -1, &font, rect, &format, &brush);
}

void drawBackground(Graphics &g, int width, int height) {
    LinearGradientBrush background(
        RectF(0, 0, (REAL)width, (REAL)height),
        Color(255, 7, 12, 24), Color(255, 17, 30, 52),
        LinearGradientModeForwardDiagonal);
    g.FillRectangle(&background, 0, 0, width, height);

    SolidBrush blueGlow(Color(22, 37, 99, 235));
    g.FillEllipse(&blueGlow, -220, -260, 760, 760);

    SolidBrush greenGlow(Color(15, 34, 197, 94));
    g.FillEllipse(&greenGlow, width - 520, height - 360, 760, 760);
}

Color accentFor(int office) {
    // Registrars are blue, cashiers are amber.
    if (office % 2 == 0) {
        return C_BLUE;
    }
    return C_AMBER;
}


//  One counter card

void drawCounterCard(Graphics &g, RectF card, int office) {
    Color accent = accentFor(office);
    int current = servingIndex(office);

    fillRound(g, card, 18.0f, C_CARD);
    strokeRound(g, card, 18.0f, C_BORDER);

    // ----- Header -----
    fillRound(g, RectF(card.X + 20, card.Y + 18, 6, 42), 3.0f, accent);
    drawText(g, widen(officeName[office]), 22, FontStyleBold, C_TEXT,
             RectF(card.X + 36, card.Y + 12, card.Width - 150, 30));
    drawText(g, widen(categoryName[office]), 12, FontStyleRegular, C_MUTED,
             RectF(card.X + 37, card.Y + 42, card.Width - 150, 18));
    drawText(g, widen(windowName[office]), 12, FontStyleBold, accent,
             RectF(card.X + card.Width - 130, card.Y + 20, 110, 20),
             StringAlignmentFar, StringAlignmentNear);

    // ----- Now serving box -----
    float boxTop = card.Y + 72;
    float boxHeight = card.Height - 72 - 80;
    if (boxHeight < 90) {
        boxHeight = 90;
    }
    RectF box(card.X + 20, boxTop, card.Width - 40, boxHeight);

    float numberSize = boxHeight * 0.48f;
    if (numberSize > box.Width * 0.2f) {
        numberSize = box.Width * 0.2f;
    }

    if (current != -1) {
        fillGradientRound(g, box, 16.0f, C_GREEN, C_GREEN_DARK);

        drawText(g, L"NOW SERVING", 11, FontStyleBold,
                 Color(210, 255, 255, 255),
                 RectF(box.X + 18, box.Y + 10, box.Width - 36, 18));
        drawText(g, widen(ticketId[office][current]), numberSize,
                 FontStyleBold, Color(255, 255, 255, 255),
                 RectF(box.X, box.Y + 20, box.Width, box.Height - 46),
                 StringAlignmentCenter, StringAlignmentCenter);
        drawText(g, L"Please proceed to " + widen(windowName[office]),
                 13, FontStyleRegular, Color(225, 255, 255, 255),
                 RectF(box.X, box.Y + box.Height - 28, box.Width, 20),
                 StringAlignmentCenter, StringAlignmentCenter);
    } else {
        fillRound(g, box, 16.0f, C_CARD_2);
        strokeRound(g, box, 16.0f, C_BORDER);

        drawText(g, L"NOW SERVING", 11, FontStyleBold, C_MUTED,
                 RectF(box.X + 18, box.Y + 10, box.Width - 36, 18));
        drawText(g, L"\x2014", numberSize * 0.8f, FontStyleBold, C_DIM,
                 RectF(box.X, box.Y + 20, box.Width, box.Height - 46),
                 StringAlignmentCenter, StringAlignmentCenter);
        drawText(g, L"Please wait for the next number",
                 13, FontStyleRegular, C_DIM,
                 RectF(box.X, box.Y + box.Height - 28, box.Width, 20),
                 StringAlignmentCenter, StringAlignmentCenter);
    }

    // ----- Counters -----
    float statsY = box.Y + box.Height + 12;

    drawText(g, L"WAITING: " + to_wstring(countStatus(office, "WAITING")),
             13, FontStyleBold, C_MUTED,
             RectF(card.X + 22, statsY, 200, 20));
    drawText(g, L"COMPLETED: " + to_wstring(countStatus(office, "COMPLETED")),
             13, FontStyleBold, C_MUTED,
             RectF(card.X + 20, statsY, card.Width - 42, 20),
             StringAlignmentFar, StringAlignmentNear);

    // ----- Next in line (one row) -----
    float nextY = statsY + 28;
    wstring next = L"";
    int shown = 0;

    for (int i = 0; i < totalIssued[office] && shown < 4; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            next += widen(ticketId[office][i]) + L"    ";
            shown++;
        }
    }

    int extra = countStatus(office, "WAITING") - shown;
    if (shown == 0) {
        next = L"No students waiting.";
    } else if (extra > 0) {
        next += L"+" + to_wstring(extra) + L" more";
    }

    drawText(g, L"NEXT IN LINE", 10, FontStyleBold, C_DIM,
             RectF(card.X + 22, nextY + 3, 100, 16));
    drawText(g, next, 14, shown == 0 ? FontStyleRegular : FontStyleBold,
             shown == 0 ? C_DIM : C_TEXT,
             RectF(card.X + 120, nextY, card.Width - 140, 22));
}


//  Whole screen

void paintScreen(Graphics &g, int width, int height) {
    drawBackground(g, width, height);

    drawText(g, L"LIVE COUNTER DISPLAY", 36, FontStyleBold, C_TEXT,
             RectF(32, 18, (REAL)width - 300, 46));
    drawText(g, L"School Queuing System  \x2022  SHS and College",
             14, FontStyleRegular, C_MUTED,
             RectF(34, 64, (REAL)width - 300, 22));

    SYSTEMTIME now;
    GetLocalTime(&now);

    wstring clock = to_wstring(now.wHour) + L":";
    if (now.wMinute < 10) {
        clock += L"0";
    }
    clock += to_wstring(now.wMinute);

    drawText(g, clock, 28, FontStyleBold, C_TEXT,
             RectF((REAL)width - 252, 24, 220, 38),
             StringAlignmentFar, StringAlignmentCenter);

    // 2 x 2 grid: row 0 = SHS, row 1 = College.
    float margin = 24.0f;
    float gap = 18.0f;
    float top = 104.0f;
    float cardWidth = ((REAL)width - margin * 2.0f - gap) / 2.0f;
    float cardHeight = ((REAL)height - top - margin - gap) / 2.0f;

    for (int office = 0; office < NUM_OFFICES; office++) {
        int row = office / 2;
        int column = office % 2;

        RectF card(margin + column * (cardWidth + gap),
                   top + row * (cardHeight + gap),
                   cardWidth, cardHeight);
        drawCounterCard(g, card, office);
    }
}


//  Window

void paintWindow(HWND hwnd) {
    PAINTSTRUCT paint;
    HDC target = BeginPaint(hwnd, &paint);

    RECT client;
    GetClientRect(hwnd, &client);

    if (client.right > 0 && client.bottom > 0) {
        // Draw into a memory bitmap first so the screen never flickers.
        HDC memory = CreateCompatibleDC(target);
        HBITMAP bitmap = CreateCompatibleBitmap(target, client.right, client.bottom);
        HBITMAP oldBitmap = (HBITMAP)SelectObject(memory, bitmap);

        {
            Graphics graphics(memory);
            graphics.SetSmoothingMode(SmoothingModeAntiAlias);
            graphics.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
            graphics.ScaleTransform(gScale, gScale);
            paintScreen(graphics, (int)(client.right / gScale),
                        (int)(client.bottom / gScale));
        }

        BitBlt(target, 0, 0, client.right, client.bottom, memory, 0, 0, SRCCOPY);

        SelectObject(memory, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(memory);
    }

    EndPaint(hwnd, &paint);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message,
                            WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        BOOL dark = TRUE;       // dark title bar
        DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
        SetTimer(hwnd, 1, 1000, NULL);
        return 0;
    }

    case WM_SIZE:
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;

    case WM_GETMINMAXINFO: {
        MINMAXINFO *info = (MINMAXINFO *)lParam;
        info->ptMinTrackSize.x = (int)(900 * gScale);
        info->ptMinTrackSize.y = (int)(620 * gScale);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
        paintWindow(hwnd);
        return 0;

    case WM_TIMER: {
        // Reload the file every second; repaint only if it changed
        // or the clock moved to a new minute.
        loadData();

        SYSTEMTIME now;
        GetLocalTime(&now);
        string signature = queueSignature();

        if (signature != lastSignature || now.wMinute != lastMinute) {
            lastSignature = signature;
            lastMinute = now.wMinute;
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;

    // Always read queue_data.txt from the folder of this .exe.
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    string folder = exePath;
    folder = folder.substr(0, folder.find_last_of("\\/"));
    SetCurrentDirectoryA(folder.c_str());

    SetProcessDPIAware();
    HDC screen = GetDC(NULL);
    gScale = GetDeviceCaps(screen, LOGPIXELSX) / 96.0f;
    ReleaseDC(NULL, screen);
    if (gScale < 1.0f) {
        gScale = 1.0f;
    }

    GdiplusStartupInput gdiplusInput;
    ULONG_PTR gdiplusToken = 0;
    GdiplusStartup(&gdiplusToken, &gdiplusInput, NULL);

    loadData();
    lastSignature = queueSignature();

    WNDCLASSA windowClass = {};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = hInstance;
    windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    windowClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    windowClass.lpszClassName = "LiveCounterDisplay";
    RegisterClassA(&windowClass);

    RECT workArea;
    SystemParametersInfoA(SPI_GETWORKAREA, 0, &workArea, 0);
    int workWidth = workArea.right - workArea.left;
    int workHeight = workArea.bottom - workArea.top;

    int width = (int)(1180 * gScale);
    int height = (int)(800 * gScale);
    if (width > workWidth - 32) {
        width = workWidth - 32;
    }
    if (height > workHeight - 32) {
        height = workHeight - 32;
    }

    HWND window = CreateWindowA(
        "LiveCounterDisplay", "Live Counter Display",
        WS_OVERLAPPEDWINDOW,
        workArea.left + (workWidth - width) / 2,
        workArea.top + (workHeight - height) / 2,
        width, height, NULL, NULL, hInstance, NULL);

    if (window == NULL) {
        GdiplusShutdown(gdiplusToken);
        return 0;
    }

    ShowWindow(window, nCmdShow);
    UpdateWindow(window);

    MSG message;
    while (GetMessage(&message, NULL, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessage(&message);
    }

    GdiplusShutdown(gdiplusToken);
    return (int)message.wParam;
}
