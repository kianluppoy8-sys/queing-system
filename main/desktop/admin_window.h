#pragma once
#include "ui_common.h"

// ---------- Control IDs ----------
const int ID_REG_NEXT = 301;
const int ID_REG_COMPLETE = 302;
const int ID_FEE_NEXT = 303;
const int ID_FEE_COMPLETE = 304;
const int ID_RESET = 305;

HWND hRegNext = NULL;
HWND hRegComplete = NULL;
HWND hFeeNext = NULL;
HWND hFeeComplete = NULL;
HWND hResetButton = NULL;
string lastAdminSignature = "";

// ---------- Responsive layout ----------
struct AdminLayout {
    RectF regCard;
    RectF feeCard;
    RectF regNext;
    RectF regComplete;
    RectF feeNext;
    RectF feeComplete;
    RectF resetButton;
};

AdminLayout getAdminLayout(int width, int height) {
    AdminLayout layout;

    float margin = 24.0f;
    float gap = 20.0f;
    float top = 96.0f;
    float cardHeight = (REAL)height - top - 24.0f;
    float cardWidth = ((REAL)width - margin * 2.0f - gap) / 2.0f;

    layout.regCard = RectF(margin, top, cardWidth, cardHeight);
    layout.feeCard = RectF(margin + cardWidth + gap, top,
                           cardWidth, cardHeight);

    float buttonWidth = (cardWidth - 56.0f) / 2.0f;
    float buttonY = top + cardHeight - 68.0f;

    layout.regNext = RectF(layout.regCard.X + 20.0f, buttonY,
                           buttonWidth, 48.0f);
    layout.regComplete = RectF(layout.regNext.X + buttonWidth + 16.0f,
                               buttonY, buttonWidth, 48.0f);
    layout.feeNext = RectF(layout.feeCard.X + 20.0f, buttonY,
                           buttonWidth, 48.0f);
    layout.feeComplete = RectF(layout.feeNext.X + buttonWidth + 16.0f,
                               buttonY, buttonWidth, 48.0f);

    layout.resetButton = RectF((REAL)width - margin - 160.0f, 26.0f,
                               160.0f, 40.0f);

    return layout;
}

// ============================================================
//  Desk card painting
// ============================================================

void drawDesk(Graphics &g, RectF card, int office) {
    drawCard(g, card);

    Color accent = accentFor(office);

    // Accent bar and office title.
    fillRound(g, RectF(card.X + 20, card.Y + 22, 6, 46), 3.0f, accent);

    drawText(g, widen(officeName[office]), L"Segoe UI", 24, FontStyleBold,
             C_TEXT, RectF(card.X + 38, card.Y + 16, card.Width - 60, 32));

    drawText(g, widen(categoryName[office]), L"Segoe UI", 13,
             FontStyleRegular, C_MUTED,
             RectF(card.X + 38, card.Y + 48, card.Width - 60, 20));

    // Now serving block.
    RectF servingBox(card.X + 20, card.Y + 80,
                     card.Width - 40, 86);

    int current = servingIndex(office);

    if (current != -1) {
        fillGradientRound(g, servingBox, 14.0f, C_GREEN, C_GREEN_DARK);

        drawText(g, L"NOW SERVING", L"Segoe UI", 11, FontStyleBold,
                 Color(210, 255, 255, 255),
                 RectF(servingBox.X + 20, servingBox.Y + 10,
                       servingBox.Width - 40, 18));

        drawText(g, widen(ticketId[office][current]), L"Segoe UI", 34,
                 FontStyleBold, Color(255, 255, 255, 255),
                 RectF(servingBox.X + 20, servingBox.Y + 30,
                       servingBox.Width - 40, 44));

        drawText(g, L"Window 1", L"Segoe UI", 12, FontStyleRegular,
                 Color(215, 255, 255, 255),
                 RectF(servingBox.X + 20, servingBox.Y + 56,
                       servingBox.Width - 40, 20),
                 StringAlignmentFar, StringAlignmentNear);
    } else {
        fillRound(g, servingBox, 14.0f, C_CARD_2);
        strokeRound(g, servingBox, 14.0f, C_BORDER, 1.0f);

        drawText(g, L"NOW SERVING", L"Segoe UI", 11, FontStyleBold,
                 C_MUTED, RectF(servingBox.X + 20, servingBox.Y + 10,
                                servingBox.Width - 40, 18));

        drawText(g, L"\x2014", L"Segoe UI", 30, FontStyleBold,
                 C_DIM, RectF(servingBox.X + 20, servingBox.Y + 32,
                              servingBox.Width - 40, 38));

        drawText(g, L"Counter is free", L"Segoe UI", 12,
                 FontStyleRegular, C_DIM,
                 RectF(servingBox.X + 20, servingBox.Y + 56,
                       servingBox.Width - 40, 20),
                 StringAlignmentFar, StringAlignmentNear);
    }

    // Statistics.
    float statY = card.Y + 184;

    drawText(g, L"WAITING", L"Segoe UI", 10, FontStyleBold,
             C_MUTED, RectF(card.X + 20, statY, 120, 16));
    drawText(g, to_wstring(countWaiting(office)), L"Segoe UI", 24,
             FontStyleBold, C_TEXT,
             RectF(card.X + 20, statY + 16, 120, 32));

    drawText(g, L"COMPLETED", L"Segoe UI", 10, FontStyleBold,
             C_MUTED, RectF(card.X + 140, statY, 160, 16));
    drawText(g, to_wstring(countCompleted(office)), L"Segoe UI", 24,
             FontStyleBold, C_TEXT,
             RectF(card.X + 140, statY + 16, 160, 32));

    // Waiting line label.
    float rowsTop = card.Y + 264;
    drawText(g, L"NEXT IN LINE", L"Segoe UI", 10, FontStyleBold,
             C_MUTED, RectF(card.X + 20, rowsTop - 26,
                            card.Width - 40, 16));

    // Waiting rows.
    float rowHeight = 40.0f;
    float buttonsTop = card.Y + card.Height - 84.0f;
    int maxRows = (int)((buttonsTop - rowsTop) / rowHeight);
    if (maxRows < 1) {
        maxRows = 1;
    }

    int waiting = countWaiting(office);
    int shown = 0;
    int position = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            position++;

            if (shown >= maxRows) {
                break;
            }

            float rowY = rowsTop + shown * rowHeight;

            fillRound(g, RectF(card.X + 20, rowY + 5, 30, 30),
                      8.0f, Color(38, accent.GetR(), accent.GetG(),
                                  accent.GetB()));

            drawText(g, to_wstring(position), L"Segoe UI", 12,
                     FontStyleBold, accent,
                     RectF(card.X + 20, rowY + 5, 30, 30),
                     StringAlignmentCenter, StringAlignmentCenter);

            drawText(g, widen(ticketId[office][i]), L"Segoe UI", 17,
                     FontStyleBold, C_TEXT,
                     RectF(card.X + 62, rowY + 4, 200, 30));

            drawText(g, L"waiting", L"Segoe UI", 12, FontStyleRegular,
                     C_DIM, RectF(card.X + 62, rowY + 4,
                                  card.Width - 102, 30),
                     StringAlignmentFar, StringAlignmentCenter);

            shown++;
        }
    }

    if (shown == 0) {
        drawText(g, L"No students waiting.", L"Segoe UI", 14,
                 FontStyleRegular, C_DIM,
                 RectF(card.X + 20, rowsTop, card.Width - 40, 30));
    } else if (waiting > shown) {
        drawText(g, L"+ " + to_wstring(waiting - shown) + L" more waiting",
                 L"Segoe UI", 12, FontStyleRegular, C_DIM,
                 RectF(card.X + 20, buttonsTop - 26,
                        card.Width - 40, 20));
    }
}
// ============================================================
//  Admin panel painting
// ============================================================

void paintAdmin(Graphics &g, int width, int height) {
    AdminLayout layout = getAdminLayout(width, height);

    drawBackground(g, width, height);

    drawText(g, L"QUEUE CONTROL CENTER", L"Segoe UI", 27, FontStyleBold,
             C_TEXT, RectF(24, 12, 600, 36));
    drawText(g, L"Registrar and Cashier counters  \x2022  live queue",
             L"Segoe UI", 13, FontStyleRegular,
             C_MUTED, RectF(24, 48, 600, 22));

    int totalWaiting = countWaiting(DOCUMENTS) + countWaiting(FEES);

    drawText(g, L"Total waiting: " + to_wstring(totalWaiting),
             L"Segoe UI", 14, FontStyleBold, C_TEXT,
             RectF(layout.resetButton.X - 220.0f, 34, 200, 24),
             StringAlignmentFar, StringAlignmentCenter);

    drawDesk(g, layout.regCard, DOCUMENTS);
    drawDesk(g, layout.feeCard, FEES);
}

// ============================================================
//  Owner-drawn buttons
// ============================================================

void drawAdminButton(LPDRAWITEMSTRUCT item) {
    Graphics graphics(item->hDC);
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    graphics.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

    RectF rect(0, 0, (REAL)item->rcItem.right, (REAL)item->rcItem.bottom);
    bool pressed = (item->itemState & ODS_SELECTED) != 0;

    // Match the card behind the button so rounded corners look clean.
    SolidBrush cardBrush(C_CARD);
    graphics.FillRectangle(&cardBrush, rect);

    if (item->CtlID == ID_REG_NEXT || item->CtlID == ID_FEE_NEXT) {
        bool registrar = (item->CtlID == ID_REG_NEXT);

        Color top = registrar ? C_BLUE : C_AMBER;
        Color bottom = registrar ? C_BLUE_DARK : C_AMBER_DARK;

        if (pressed) {
            top = bottom;
            bottom = Color(255, 15, 30, 45);
        }

        fillGradientRound(graphics, rect, 12.0f, top, bottom);

        drawText(graphics, L"CALL NEXT", L"Segoe UI", 16, FontStyleBold,
                 Color(255, 255, 255, 255), rect,
                 StringAlignmentCenter, StringAlignmentCenter);
    } else if (item->CtlID == ID_RESET) {
        fillRound(graphics, rect, 12.0f,
                  pressed ? Color(255, 45, 20, 26) : C_CARD_2);
        strokeRound(graphics, rect, 12.0f, Color(140, 248, 113, 113), 1.2f);

        drawText(graphics, L"RESET DATA", L"Segoe UI", 13, FontStyleBold,
                 C_RED, rect, StringAlignmentCenter,
                 StringAlignmentCenter);
    } else {
        fillRound(graphics, rect, 12.0f,
                  pressed ? Color(255, 15, 23, 42) : C_CARD_2);
        strokeRound(graphics, rect, 12.0f, C_BORDER, 1.0f);

        drawText(graphics, L"COMPLETE", L"Segoe UI", 14, FontStyleBold,
                 C_TEXT, rect, StringAlignmentCenter,
                 StringAlignmentCenter);
    }
}

// ============================================================
//  Actions
// ============================================================

void adminCallNext(HWND hwnd, int office) {

    string completedId = "";
    int current = servingIndex(office);

    if (current != -1) {
        ticketStatus[office][current] = "COMPLETED";
        completedId = ticketId[office][current];
    }

    int next = firstWaiting(office);

    if (next == -1) {
        InvalidateRect(hwnd, NULL, TRUE);

        string text = "";
        if (completedId.empty() == false) {
            text = "Completed " + completedId
                 + ".\r\nNo students are waiting.";
        } else {
            text = "No students are waiting.\r\n"
                   "Ask students to take a ticket first.";
        }

        MessageBoxA(hwnd, text.c_str(), officeName[office].c_str(),
                    MB_OK | MB_ICONINFORMATION);
        return;
    }

    ticketStatus[office][next] = "SERVING";
    InvalidateRect(hwnd, NULL, TRUE);
}

void adminCompleteCurrent(HWND hwnd, int office) {

    int current = servingIndex(office);

    if (current == -1) {
        MessageBoxA(hwnd, "No ticket is currently being served.",
                    officeName[office].c_str(),
                    MB_OK | MB_ICONINFORMATION);
        return;
    }

    ticketStatus[office][current] = "COMPLETED";
    InvalidateRect(hwnd, NULL, TRUE);
}

void adminReset(HWND hwnd) {
    if (MessageBoxA(hwnd,
                    "This clears every ticket in all queues.\r\n"
                    "Continue?",
                    "Reset Queue Data",
                    MB_YESNO | MB_ICONWARNING) != IDYES) {
        return;
    }

    for (int office = 0; office < 2; office++) {
        for (int i = 0; i < MAX_TICKETS; i++) {
            ticketId[office][i] = "";
            ticketStatus[office][i] = "";
        }
        totalIssued[office] = 0;
    }

    InvalidateRect(hwnd, NULL, TRUE);
}

// ============================================================
//  Layout application
// ============================================================

void applyAdminLayout(HWND hwnd) {
    RECT client;
    GetClientRect(hwnd, &client);

    AdminLayout layout = getAdminLayout(
        (int)(client.right / gScale), (int)(client.bottom / gScale));

    MoveWindow(hRegNext,
               (int)(layout.regNext.X * gScale),
               (int)(layout.regNext.Y * gScale),
               (int)(layout.regNext.Width * gScale),
               (int)(layout.regNext.Height * gScale), TRUE);
    MoveWindow(hRegComplete,
               (int)(layout.regComplete.X * gScale),
               (int)(layout.regComplete.Y * gScale),
               (int)(layout.regComplete.Width * gScale),
               (int)(layout.regComplete.Height * gScale), TRUE);

    MoveWindow(hFeeNext,
               (int)(layout.feeNext.X * gScale),
               (int)(layout.feeNext.Y * gScale),
               (int)(layout.feeNext.Width * gScale),
               (int)(layout.feeNext.Height * gScale), TRUE);
    MoveWindow(hFeeComplete,
               (int)(layout.feeComplete.X * gScale),
               (int)(layout.feeComplete.Y * gScale),
               (int)(layout.feeComplete.Width * gScale),
               (int)(layout.feeComplete.Height * gScale), TRUE);

    MoveWindow(hResetButton,
               (int)(layout.resetButton.X * gScale),
               (int)(layout.resetButton.Y * gScale),
               (int)(layout.resetButton.Width * gScale),
               (int)(layout.resetButton.Height * gScale), TRUE);
}

void paintAdminWindow(HWND hwnd) {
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
        paintAdmin(graphics,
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
// ============================================================
//  Window procedure
// ============================================================

LRESULT CALLBACK AdminWindowProc(HWND hwnd, UINT message,
                            WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        gMainWindow = hwnd;
        setDarkTitleBar(hwnd);

        RECT client;
        GetClientRect(hwnd, &client);
        AdminLayout layout = getAdminLayout(
            (int)(client.right / gScale),
            (int)(client.bottom / gScale));

        hRegNext = makeOwnerButton(
            hwnd, ID_REG_NEXT,
            (int)(layout.regNext.X * gScale),
            (int)(layout.regNext.Y * gScale),
            (int)(layout.regNext.Width * gScale),
            (int)(layout.regNext.Height * gScale));

        hRegComplete = makeOwnerButton(
            hwnd, ID_REG_COMPLETE,
            (int)(layout.regComplete.X * gScale),
            (int)(layout.regComplete.Y * gScale),
            (int)(layout.regComplete.Width * gScale),
            (int)(layout.regComplete.Height * gScale));

        hFeeNext = makeOwnerButton(
            hwnd, ID_FEE_NEXT,
            (int)(layout.feeNext.X * gScale),
            (int)(layout.feeNext.Y * gScale),
            (int)(layout.feeNext.Width * gScale),
            (int)(layout.feeNext.Height * gScale));

        hFeeComplete = makeOwnerButton(
            hwnd, ID_FEE_COMPLETE,
            (int)(layout.feeComplete.X * gScale),
            (int)(layout.feeComplete.Y * gScale),
            (int)(layout.feeComplete.Width * gScale),
            (int)(layout.feeComplete.Height * gScale));

        hResetButton = makeOwnerButton(
            hwnd, ID_RESET,
            (int)(layout.resetButton.X * gScale),
            (int)(layout.resetButton.Y * gScale),
            (int)(layout.resetButton.Width * gScale),
            (int)(layout.resetButton.Height * gScale));

        SetTimer(hwnd, 1, 1000, NULL);
        return 0;
    }

    case WM_SIZE:
        if (wParam != SIZE_MINIMIZED) {
            applyAdminLayout(hwnd);
            InvalidateRect(hwnd, NULL, TRUE);
        }
        return 0;

    case WM_GETMINMAXINFO: {
        MINMAXINFO *info = (MINMAXINFO *)lParam;
        info->ptMinTrackSize.x = scaled(940);
        info->ptMinTrackSize.y = scaled(620);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
        paintAdminWindow(hwnd);
        return 0;

    case WM_DRAWITEM:
        drawAdminButton((LPDRAWITEMSTRUCT)lParam);
        return TRUE;

    case WM_COMMAND: {
        (void)lParam;
        int id = LOWORD(wParam);

        if (id == ID_REG_NEXT) {
            adminCallNext(hwnd, DOCUMENTS);
        } else if (id == ID_REG_COMPLETE) {
            adminCompleteCurrent(hwnd, DOCUMENTS);
        } else if (id == ID_FEE_NEXT) {
            adminCallNext(hwnd, FEES);
        } else if (id == ID_FEE_COMPLETE) {
            adminCompleteCurrent(hwnd, FEES);
        } else if (id == ID_RESET) {
            adminReset(hwnd);
        }
        return 0;
    }

    case WM_TIMER: {
        string signature = queueSignature();
        if (signature != lastAdminSignature) {
            lastAdminSignature = signature;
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

// ============================================================
