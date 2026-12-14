#pragma once
#include "ui_common.h"

// ============================================================
//  Public display window: who is being served right now
// ============================================================

// Header text at the top of the display. A program can change these
// before the window is created.
wstring gDisplayTitle = L"NOW SERVING";
wstring gDisplaySubtitle = L"School Queuing System  \x2022  Live counter display";

string lastDisplaySignature = "";
int lastDisplayMinute = -1;

void drawDisplayCard(Graphics &g, RectF card, int office) {
    drawCard(g, card);

    Color accent = accentFor(office);

    fillRound(g, RectF(card.X + 20, card.Y + 22, 6, 48), 3.0f, accent);

    drawText(g, widen(officeName[office]), L"Segoe UI", 26, FontStyleBold,
             C_TEXT, RectF(card.X + 38, card.Y + 14,
                           card.Width - 60, 34));
    drawText(g, widen(categoryName[office]), L"Segoe UI", 13,
             FontStyleRegular, C_MUTED,
             RectF(card.X + 38, card.Y + 50,
                   card.Width - 60, 20));

    int current = servingIndex(office);
    RectF box(card.X + 20, card.Y + 86,
              card.Width - 40, card.Height * 0.44f);

    if (current != -1) {
        fillGradientRound(g, box, 18.0f, C_GREEN, C_GREEN_DARK);

        drawText(g, L"NOW SERVING", L"Segoe UI", 12, FontStyleBold,
                 Color(210, 255, 255, 255),
                 RectF(box.X + 22, box.Y + 14,
                       box.Width - 44, 20));

        drawText(g, widen(ticketId[office][current]), L"Segoe UI", 86,
                 FontStyleBold, Color(255, 255, 255, 255),
                 RectF(box.X + 10, box.Y + 36,
                       box.Width - 20, box.Height - 76),
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, L"Please proceed to Window 1",
                 L"Segoe UI", 14, FontStyleRegular,
                 Color(225, 255, 255, 255),
                 RectF(box.X + 20, box.Y + box.Height - 32,
                       box.Width - 40, 22),
                 StringAlignmentCenter, StringAlignmentCenter);
    } else {
        fillRound(g, box, 18.0f, C_CARD_2);
        strokeRound(g, box, 18.0f, C_BORDER, 1.0f);

        drawText(g, L"NOW SERVING", L"Segoe UI", 12, FontStyleBold,
                 C_MUTED, RectF(box.X + 22, box.Y + 14,
                                box.Width - 44, 20));

        drawText(g, L"\x2014", L"Segoe UI", 72, FontStyleBold,
                 C_DIM, RectF(box.X + 10, box.Y + 30,
                              box.Width - 20, box.Height - 70),
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, L"Please wait for the next number",
                 L"Segoe UI", 13, FontStyleRegular,
                 C_DIM, RectF(box.X + 20, box.Y + box.Height - 34,
                              box.Width - 40, 22),
                 StringAlignmentCenter, StringAlignmentCenter);
    }

    // ----- Counters -----
    float statsY = box.Y + box.Height + 18;

    drawText(g, L"WAITING: " + to_wstring(countWaiting(office)),
             L"Segoe UI", 13, FontStyleBold, C_MUTED,
             RectF(card.X + 20, statsY, 220, 22));

    drawText(g, L"COMPLETED: " + to_wstring(countCompleted(office)),
             L"Segoe UI", 13, FontStyleBold, C_MUTED,
             RectF(card.X + 20, statsY, card.Width - 40, 22),
             StringAlignmentFar, StringAlignmentNear);

    // ----- Next in line -----
    float labelY = statsY + 34;
    drawText(g, L"NEXT IN LINE", L"Segoe UI", 10, FontStyleBold,
             C_DIM, RectF(card.X + 20, labelY,
                          card.Width - 40, 18));

    float rowsTop = labelY + 26;
    float rowHeight = 36.0f;
    float rowsBottom = card.Y + card.Height - 18;
    int maxRows = (int)((rowsBottom - rowsTop) / rowHeight);
    if (maxRows < 1) {
        maxRows = 1;
    }

    int shown = 0;
    int position = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            position++;

            if (shown >= maxRows) {
                break;
            }

            float rowY = rowsTop + shown * rowHeight;

            fillRound(g, RectF(card.X + 20, rowY, 28, 28),
                      8.0f, Color(38, accent.GetR(), accent.GetG(),
                                  accent.GetB()));

            drawText(g, to_wstring(position), L"Segoe UI", 12,
                     FontStyleBold, accent,
                     RectF(card.X + 20, rowY, 28, 28),
                     StringAlignmentCenter, StringAlignmentCenter);

            drawText(g, widen(ticketId[office][i]), L"Segoe UI", 17,
                     FontStyleBold, C_TEXT,
                     RectF(card.X + 60, rowY - 2, 200, 30));

            shown++;
        }
    }

    if (shown == 0) {
        drawText(g, L"No students waiting.", L"Segoe UI", 13,
                 FontStyleRegular, C_DIM,
                 RectF(card.X + 20, rowsTop, card.Width - 40, 24));
    } else if (position > shown) {
        drawText(g, L"+ " + to_wstring(position - shown) + L" more",
                 L"Segoe UI", 12, FontStyleRegular, C_DIM,
                 RectF(card.X + 20, rowsBottom - 24,
                       card.Width - 40, 20),
                 StringAlignmentFar, StringAlignmentNear);
    }
}

void paintDisplay(Graphics &g, int width, int height) {
    drawBackground(g, width, height);

    drawText(g, gDisplayTitle, L"Segoe UI", 40, FontStyleBold,
             C_TEXT, RectF(40, 22, 760, 50));
    drawText(g, gDisplaySubtitle,
             L"Segoe UI", 14, FontStyleRegular,
             C_MUTED, RectF(40, 72, 700, 24));

    SYSTEMTIME now;
    GetLocalTime(&now);

    wstring clock = to_wstring(now.wHour) + L":";
    if (now.wMinute < 10) {
        clock += L"0";
    }
    clock += to_wstring(now.wMinute);

    drawText(g, clock, L"Segoe UI", 28, FontStyleBold,
             C_TEXT, RectF((REAL)width - 260, 30, 220, 38),
             StringAlignmentFar, StringAlignmentCenter);

    float margin = 24.0f;
    float gap = 20.0f;
    float top = 122.0f;
    float cardWidth = ((REAL)width - margin * 2.0f - gap) / 2.0f;
    float cardHeight = (REAL)height - top - 24.0f;

    drawDisplayCard(g, RectF(margin, top, cardWidth, cardHeight),
                    DOCUMENTS);
    drawDisplayCard(g, RectF(margin + cardWidth + gap, top,
                             cardWidth, cardHeight),
                    FEES);
}

// ============================================================
//  Window procedures
// ============================================================

void paintDisplayWindow(HWND hwnd) {
    PAINTSTRUCT paint;
    HDC target = BeginPaint(hwnd, &paint);

    RECT client;
    GetClientRect(hwnd, &client);

    if (client.right <= 0 || client.bottom <= 0) {
        EndPaint(hwnd, &paint);
        return;
    }

    HDC memory = CreateCompatibleDC(target);
    HBITMAP bitmap = CreateCompatibleBitmap(target,
                                            client.right, client.bottom);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(memory, bitmap);

    {
        Graphics graphics(memory);
        graphics.SetSmoothingMode(SmoothingModeAntiAlias);
        graphics.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
        graphics.ScaleTransform(gScale, gScale);
        paintDisplay(graphics,
                     (int)(client.right / gScale),
                     (int)(client.bottom / gScale));
    }

    BitBlt(target, 0, 0, client.right, client.bottom,
           memory, 0, 0, SRCCOPY);

    SelectObject(memory, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memory);

    EndPaint(hwnd, &paint);
}

LRESULT CALLBACK DisplayWindowProc(HWND hwnd, UINT message,
                                   WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        setDarkTitleBar(hwnd);
        SetTimer(hwnd, 1, 1000, NULL);
        return 0;

    case WM_SIZE:
        if (wParam != SIZE_MINIMIZED) {
            InvalidateRect(hwnd, NULL, TRUE);
        }
        return 0;

    case WM_GETMINMAXINFO: {
        MINMAXINFO *info = (MINMAXINFO *)lParam;
        info->ptMinTrackSize.x = scaled(820);
        info->ptMinTrackSize.y = scaled(480);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
        paintDisplayWindow(hwnd);
        return 0;

    case WM_TIMER: {
        SYSTEMTIME now;
        GetLocalTime(&now);

        string signature = queueSignature();
        if (signature != lastDisplaySignature || now.wMinute != lastDisplayMinute) {
            lastDisplaySignature = signature;
            lastDisplayMinute = now.wMinute;
            InvalidateRect(hwnd, NULL, TRUE);
        }
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        windowClosed();
        return 0;
    }

    return DefWindowProcA(hwnd, message, wParam, lParam);
}
