// ============================================================
//  SCHOOL QUEUING SYSTEM  -  shared UI helpers
// ------------------------------------------------------------
//  Used by student_app.cpp and admin_app.cpp.
//  Contains the queue data, file handling, and simple GDI+
//  drawing helpers for the modern dark interface.
// ============================================================

#pragma once

#define NOMINMAX
#include <windows.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <string>
#include <cctype>
using namespace std;
using namespace Gdiplus;

// ---------- Queue constants ----------
const int MAX_TICKETS = 100;
const int DOCUMENTS = 0;
const int FEES = 1;


// ---------- Shared queue data ----------
string ticketId[2][MAX_TICKETS];
string ticketStatus[2][MAX_TICKETS];
int totalIssued[2] = {0, 0};

string officeName[2] = {"REGISTRAR", "CASHIER"};
string categoryName[2] = {"DOCUMENTS", "TUITION / FEES"};
string ticketPrefix[2] = {"D", "F"};
string windowName[2] = {"Registrar - Window 1", "Cashier - Window 1"};

HWND gMainWindow = NULL;
int gOpenWindows = 0;

// Display scale (96 DPI = 1.0, 144 DPI = 1.5).
float gScale = 1.0f;

inline void initScale() {
    HDC screen = GetDC(NULL);
    int dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(NULL, screen);

    gScale = (float)dpi / 96.0f;
    if (gScale < 1.0f) {
        gScale = 1.0f;
    }
}

inline int scaled(int value) {
    return (int)(value * gScale + 0.5f);
}

inline void windowClosed() {
    gOpenWindows--;
    if (gOpenWindows <= 0) {
        PostQuitMessage(0);
    }
}

// ---------- Theme colours ----------
const Color C_TEXT(255, 241, 245, 249);
const Color C_MUTED(255, 148, 163, 184);
const Color C_DIM(255, 100, 116, 139);
const Color C_CARD(255, 18, 27, 44);
const Color C_CARD_2(255, 24, 36, 58);
const Color C_BORDER(255, 39, 54, 78);
const Color C_BLUE(255, 59, 130, 246);
const Color C_BLUE_DARK(255, 29, 78, 216);
const Color C_GREEN(255, 34, 197, 94);
const Color C_GREEN_DARK(255, 21, 128, 61);
const Color C_AMBER(255, 245, 158, 11);
const Color C_AMBER_DARK(255, 180, 83, 9);
const Color C_RED(255, 248, 113, 113);
const Color C_INPUT(255, 13, 21, 38);

// ============================================================
//  Queue data (arrays only - no database file)
// ============================================================

inline void resetQueues() {
    for (int office = 0; office < 2; office++) {
        for (int i = 0; i < MAX_TICKETS; i++) {
            ticketId[office][i] = "";
            ticketStatus[office][i] = "";
        }
        totalIssued[office] = 0;
    }
}

// ============================================================
//  Queue helpers
// ============================================================

inline string makeTicketId(int office, int number) {
    string digits = to_string(number);

    while (digits.length() < 3) {
        digits = "0" + digits;
    }

    return ticketPrefix[office] + digits;
}

inline string toUpperCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = toupper(text[i]);
    }
    return text;
}

inline string trim(string text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

inline int countWaiting(int office) {
    int count = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            count++;
        }
    }

    return count;
}

inline int countCompleted(int office) {
    int count = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "COMPLETED") {
            count++;
        }
    }

    return count;
}

inline int firstWaiting(int office) {
    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            return i;
        }
    }
    return -1;
}

inline int servingIndex(int office) {
    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "SERVING") {
            return i;
        }
    }
    return -1;
}

inline int waitingPosition(int office, int index) {
    int position = 0;

    for (int i = 0; i <= index; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            position++;
        }
    }

    return position;
}

inline bool findTicket(const string &wanted, int &officeOut, int &indexOut) {
    for (int office = 0; office < 2; office++) {
        for (int i = 0; i < totalIssued[office]; i++) {
            if (ticketId[office][i] == wanted) {
                officeOut = office;
                indexOut = i;
                return true;
            }
        }
    }
    return false;
}

// Short signature of the whole queue. Used to repaint only when data changes.
inline string queueSignature() {
    string signature = "";

    for (int office = 0; office < 2; office++) {
        signature += to_string(totalIssued[office]);
        signature += ":";

        for (int i = 0; i < totalIssued[office]; i++) {
            signature += ticketId[office][i];
            signature += ticketStatus[office][i];
            signature += ",";
        }

        signature += "|";
    }

    return signature;
}

// ============================================================
//  GDI+ drawing helpers
// ============================================================

inline wstring widen(const string &text) {
    if (text.empty()) {
        return L"";
    }

    int length = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, NULL, 0);
    if (length <= 0) {
        return L"";
    }

    wstring result(length - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &result[0], length);
    return result;
}

inline void addRoundRect(GraphicsPath &path, RectF rect, float radius) {
    float diameter = radius * 2.0f;

    path.AddArc(rect.X, rect.Y, diameter, diameter, 180, 90);
    path.AddArc(rect.X + rect.Width - diameter, rect.Y,
                diameter, diameter, 270, 90);
    path.AddArc(rect.X + rect.Width - diameter,
                rect.Y + rect.Height - diameter,
                diameter, diameter, 0, 90);
    path.AddArc(rect.X, rect.Y + rect.Height - diameter,
                diameter, diameter, 90, 90);
    path.CloseFigure();
}

inline void fillRound(Graphics &graphics, RectF rect, float radius, Color color) {
    GraphicsPath path;
    addRoundRect(path, rect, radius);
    SolidBrush brush(color);
    graphics.FillPath(&brush, &path);
}

inline void strokeRound(Graphics &graphics, RectF rect, float radius,
                        Color color, float width) {
    GraphicsPath path;
    addRoundRect(path, rect, radius);
    Pen pen(color, width);
    graphics.DrawPath(&pen, &path);
}

inline void fillGradientRound(Graphics &graphics, RectF rect, float radius,
                              Color top, Color bottom) {
    GraphicsPath path;
    addRoundRect(path, rect, radius);
    LinearGradientBrush brush(rect, top, bottom,
                              LinearGradientModeVertical);
    graphics.FillPath(&brush, &path);
}

inline void drawText(Graphics &graphics, const wstring &text,
                     const wchar_t *family, float size, int style,
                     Color color, RectF rect,
                     StringAlignment align = StringAlignmentNear,
                     StringAlignment lineAlign = StringAlignmentNear) {
    Font font(family, size, style, UnitPixel);
    StringFormat format;
    format.SetAlignment(align);
    format.SetLineAlignment(lineAlign);

    SolidBrush brush(color);
    graphics.DrawString(text.c_str(), -1, &font, rect, &format, &brush);
}

inline void drawBackground(Graphics &graphics, int width, int height) {
    LinearGradientBrush background(
        RectF(0, 0, (REAL)width, (REAL)height),
        Color(255, 7, 12, 24),
        Color(255, 17, 30, 52),
        LinearGradientModeForwardDiagonal);
    graphics.FillRectangle(&background, 0, 0, width, height);

    // Soft colour glows.
    SolidBrush blueGlow(Color(22, 37, 99, 235));
    graphics.FillEllipse(&blueGlow, -220, -260, 760, 760);

    SolidBrush greenGlow(Color(15, 34, 197, 94));
    graphics.FillEllipse(&greenGlow, width - 520, height - 360, 760, 760);
}

inline void drawCard(Graphics &graphics, RectF rect) {
    fillRound(graphics, rect, 18.0f, C_CARD);
    strokeRound(graphics, rect, 18.0f, C_BORDER, 1.0f);
}

inline Color accentFor(int office) {
    if (office == DOCUMENTS) {
        return C_BLUE;
    }
    return C_AMBER;
}

inline HWND makeOwnerButton(HWND parent, int id,
                            int x, int y, int w, int h) {
    return CreateWindowExA(
        0, "BUTTON", "",
        WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_OWNERDRAW,
        x, y, w, h, parent, (HMENU)(INT_PTR)id, NULL, NULL);
}

inline void setDarkTitleBar(HWND hwnd) {
    BOOL dark = TRUE;
    DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
}
