#pragma once
#include "ui_common.h"

// ============================================================
//  Student window: choose service -> generate -> ticket
// ============================================================

// ---------- Control IDs ----------
const int ID_TAKE_DOCS = 201;
const int ID_TAKE_FEES = 202;
const int ID_GENERATE = 205;
const int ID_BACK = 206;
const int ID_NEW_TICKET = 207;
const int ID_LOBBY = 208;

// ---------- Screens ----------
const int SCREEN_LOBBY = 0;
const int SCREEN_CONFIRM = 1;
const int SCREEN_TICKET = 2;

// ---------- Window state ----------
HWND hDocsButton = NULL;
HWND hFeesButton = NULL;
HWND hGenerateButton = NULL;
HWND hBackButton = NULL;
HWND hNewTicketButton = NULL;
HWND hLobbyButton = NULL;

int studentScreen = SCREEN_LOBBY;
int selectedOffice = DOCUMENTS;

bool hasTicket = false;
int myOffice = DOCUMENTS;
int myIndex = 0;
string notice = "";
string lastStudentSignature = "";

// ---------- Responsive layout ----------
struct StudentLayout {
    RectF side;
    RectF right;
    RectF docsButton;
    RectF feesButton;
    RectF primaryButton;
    RectF secondaryButton;
};

StudentLayout getStudentLayout(int width, int height) {
    StudentLayout layout;

    float margin = 24.0f;
    float gap = 20.0f;
    float sideWidth = width * 0.32f;

    if (sideWidth < 320.0f) {
        sideWidth = 320.0f;
    }
    if (sideWidth > 410.0f) {
        sideWidth = 410.0f;
    }

    layout.side = RectF(margin, 20.0f, sideWidth, (REAL)height - 40.0f);

    float rightX = margin + sideWidth + gap;
    layout.right = RectF(rightX, 20.0f,
                         (REAL)width - rightX - margin,
                         (REAL)height - 40.0f);

    float buttonX = layout.side.X + 24.0f;
    float buttonWidth = layout.side.Width - 48.0f;

    layout.docsButton = RectF(buttonX, layout.side.Y + 210.0f,
                              buttonWidth, 92.0f);
    layout.feesButton = RectF(buttonX, layout.side.Y + 322.0f,
                              buttonWidth, 92.0f);

    float rowY = layout.right.Y + layout.right.Height - 84.0f;
    float secondaryWidth = 170.0f;
    float primaryWidth = layout.right.Width - 32.0f - 16.0f
                       - secondaryWidth - 20.0f;

    if (primaryWidth > 240.0f) {
        primaryWidth = 240.0f;
    }
    if (primaryWidth < 150.0f) {
        primaryWidth = 150.0f;
    }

    layout.primaryButton = RectF(layout.right.X + 32.0f, rowY,
                                 primaryWidth, 48.0f);
    layout.secondaryButton = RectF(
        layout.primaryButton.X + primaryWidth + 16.0f,
        rowY, secondaryWidth, 48.0f);

    return layout;
}

// ============================================================
//  Owner-drawn buttons
// ============================================================

void drawStudentButton(LPDRAWITEMSTRUCT item) {
    Graphics graphics(item->hDC);
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    graphics.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

    RectF rect(0, 0, (REAL)item->rcItem.right, (REAL)item->rcItem.bottom);
    bool pressed = (item->itemState & ODS_SELECTED) != 0;

    // Match the card behind the button so rounded corners look clean.
    SolidBrush cardBrush(C_CARD);
    graphics.FillRectangle(&cardBrush, rect);

    int id = item->CtlID;

    if (id == ID_TAKE_DOCS || id == ID_TAKE_FEES) {
        bool docs = (id == ID_TAKE_DOCS);

        Color top = docs ? C_BLUE : C_GREEN;
        Color bottom = docs ? C_BLUE_DARK : C_GREEN_DARK;

        if (pressed) {
            top = docs ? C_BLUE_DARK : C_GREEN_DARK;
            bottom = Color(255, 15, 60, 40);
        }

        fillGradientRound(graphics, rect, 16.0f, top, bottom);

        wstring title = docs ? L"DOCUMENTS" : L"TUITION / FEES";
        wstring subtitle = docs ? L"Registrar Office" : L"Cashier Office";

        drawText(graphics, title, L"Segoe UI", 21, FontStyleBold,
                 Color(255, 255, 255, 255),
                 RectF(0, 16, rect.Width, 32),
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(graphics, subtitle, L"Segoe UI", 13, FontStyleRegular,
                 Color(230, 255, 255, 255),
                 RectF(0, 52, rect.Width, 24),
                 StringAlignmentCenter, StringAlignmentCenter);
    } else if (id == ID_GENERATE || id == ID_NEW_TICKET) {
        bool generate = (id == ID_GENERATE);

        Color top = generate ? C_GREEN : C_BLUE;
        Color bottom = generate ? C_GREEN_DARK : C_BLUE_DARK;

        if (pressed) {
            top = bottom;
            bottom = Color(255, 15, 40, 30);
        }

        fillGradientRound(graphics, rect, 12.0f, top, bottom);

        wstring label = generate ? L"GENERATE NUMBER" : L"NEW TICKET";

        drawText(graphics, label, L"Segoe UI", 15, FontStyleBold,
                 Color(255, 255, 255, 255), rect,
                 StringAlignmentCenter, StringAlignmentCenter);
    } else {
        Color fill = pressed ? Color(255, 15, 23, 42) : C_CARD_2;
        fillRound(graphics, rect, 12.0f, fill);
        strokeRound(graphics, rect, 12.0f, C_BORDER, 1.0f);

        wstring label = (id == ID_BACK) ? L"BACK" : L"BACK TO LOBBY";

        drawText(graphics, label, L"Segoe UI", 14, FontStyleBold,
                 C_TEXT, rect,
                 StringAlignmentCenter, StringAlignmentCenter);
    }
}

// ============================================================
//  Student painting
// ============================================================

void paintStudent(Graphics &g, int width, int height) {
    StudentLayout layout = getStudentLayout(width, height);

    drawBackground(g, width, height);

    // ----- Left card -----
    drawCard(g, layout.side);

    float sideX = layout.side.X;
    float sideY = layout.side.Y;

    fillRound(g, RectF(sideX + 24, sideY + 24, 92, 26), 13.0f, C_BLUE);
    drawText(g, L"QUEUE", L"Segoe UI", 12, FontStyleBold,
             Color(255, 255, 255, 255),
             RectF(sideX + 24, sideY + 24, 92, 26),
             StringAlignmentCenter, StringAlignmentCenter);

    drawText(g, L"School", L"Segoe UI", 34, FontStyleBold,
             C_TEXT, RectF(sideX + 24, sideY + 62, 300, 44));
    drawText(g, L"Queuing System", L"Segoe UI", 30, FontStyleBold,
             C_TEXT, RectF(sideX + 24, sideY + 102, 320, 42));

    drawText(g, L"Take a number and watch\nyour turn in real time.",
             L"Segoe UI", 15, FontStyleRegular,
             C_MUTED, RectF(sideX + 24, sideY + 150, 320, 42));

    drawText(g, L"Documents are handled by the\nRegistrar. Fees by the Cashier.",
             L"Segoe UI", 13, FontStyleRegular,
             C_MUTED, RectF(sideX + 24, sideY + layout.side.Height - 126,
                            320, 54));

    drawText(g, L"FIFO  \x2022  First come, first served",
             L"Segoe UI", 12, FontStyleRegular,
             C_DIM, RectF(sideX + 24, sideY + layout.side.Height - 38,
                          320, 22));

    // ----- Right card -----
    drawCard(g, layout.right);

    float rightX = layout.right.X;
    float rightY = layout.right.Y;
    float rightWidth = layout.right.Width;

    wstring smallTitle = L"GET A NUMBER";
    wstring smallSub = L"Step 1 of 2  \x2022  Choose a service";

    if (studentScreen == SCREEN_CONFIRM) {
        smallTitle = L"CONFIRM SERVICE";
        smallSub = L"Step 2 of 2  \x2022  Generate your ticket";
    } else if (studentScreen == SCREEN_TICKET) {
        smallTitle = L"YOUR TICKET";
        smallSub = L"Queue number";
    }

    drawText(g, smallTitle, L"Segoe UI", 12, FontStyleBold,
             C_MUTED, RectF(rightX + 32, rightY + 22, 400, 20));
    drawText(g, smallSub, L"Segoe UI", 12, FontStyleRegular,
             C_DIM, RectF(rightX + 32, rightY + 46, 420, 18));

    if (studentScreen == SCREEN_LOBBY) {
        float boxTop = rightY + 78;
        float boxHeight = layout.primaryButton.Y - boxTop - 28;

        GraphicsPath dashedPath;
        addRoundRect(dashedPath,
                     RectF(rightX + 32, boxTop, rightWidth - 64, boxHeight),
                     16.0f);
        Pen dashed(C_BORDER, 2.0f);
        dashed.SetDashStyle(DashStyleDash);
        g.DrawPath(&dashed, &dashedPath);

        float centerY = boxTop + boxHeight / 2 - 50;
        drawText(g, L"Choose a service", L"Segoe UI", 30, FontStyleBold,
                 C_TEXT, RectF(rightX + 32, centerY, rightWidth - 64, 44),
                 StringAlignmentCenter, StringAlignmentCenter);
        drawText(g, L"Select Documents or Tuition / Fees on the left.",
                 L"Segoe UI", 14, FontStyleRegular,
                 C_MUTED, RectF(rightX + 32, centerY + 50,
                                rightWidth - 64, 26),
                 StringAlignmentCenter, StringAlignmentCenter);
        drawText(g, L"Then confirm and generate your number.",
                 L"Segoe UI", 13, FontStyleRegular,
                 C_DIM, RectF(rightX + 32, centerY + 84,
                              rightWidth - 64, 24),
                 StringAlignmentCenter, StringAlignmentCenter);

        if (notice.empty() == false) {
            drawText(g, widen(notice), L"Segoe UI", 13,
                     FontStyleRegular, C_AMBER,
                     RectF(rightX + 62, centerY + 126,
                           rightWidth - 124, 60),
                     StringAlignmentCenter, StringAlignmentCenter);
        }
    } else if (studentScreen == SCREEN_CONFIRM) {
        float centerX = rightX + rightWidth / 2;

        RectF chip(centerX - 150, rightY + 92, 300, 44);
        fillRound(g, chip, 22.0f, accentFor(selectedOffice));
        drawText(g, widen(categoryName[selectedOffice]), L"Segoe UI", 17,
                 FontStyleBold, Color(255, 255, 255, 255), chip,
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, L"You selected", L"Segoe UI", 14, FontStyleRegular,
                 C_MUTED, RectF(rightX + 20, rightY + 154,
                                rightWidth - 40, 24),
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, widen(officeName[selectedOffice]), L"Segoe UI", 36,
                 FontStyleBold, C_TEXT,
                 RectF(rightX + 20, rightY + 182,
                       rightWidth - 40, 50),
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, widen("Proceed to " + windowName[selectedOffice]),
                 L"Segoe UI", 14, FontStyleRegular, C_MUTED,
                 RectF(rightX + 20, rightY + 238,
                       rightWidth - 40, 24),
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, L"Press GENERATE NUMBER to receive your ticket.",
                 L"Segoe UI", 14, FontStyleRegular, C_TEXT,
                 RectF(rightX + 40, rightY + 300,
                       rightWidth - 80, 30),
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, L"You can go back if you chose the wrong service.",
                 L"Segoe UI", 12, FontStyleRegular, C_DIM,
                 RectF(rightX + 40, rightY + 334,
                       rightWidth - 80, 24),
                 StringAlignmentCenter, StringAlignmentCenter);

        if (notice.empty() == false) {
            drawText(g, widen(notice), L"Segoe UI", 13,
                     FontStyleRegular, C_AMBER,
                     RectF(rightX + 40, rightY + 372,
                           rightWidth - 80, 60),
                     StringAlignmentCenter, StringAlignmentCenter);
        }
    } else {
        // ----- Ticket screen -----
        string id = ticketId[myOffice][myIndex];
        string status = ticketStatus[myOffice][myIndex];
        float centerX = rightX + rightWidth / 2;

        drawText(g, widen(id), L"Segoe UI", 92, FontStyleBold,
                 C_TEXT, RectF(rightX + 20, rightY + 58,
                               rightWidth - 40, 122),
                 StringAlignmentCenter, StringAlignmentCenter);

        RectF chip(centerX - 125, rightY + 184, 250, 34);
        fillRound(g, chip, 17.0f, accentFor(myOffice));
        drawText(g, widen(categoryName[myOffice]), L"Segoe UI", 13,
                 FontStyleBold, Color(255, 255, 255, 255), chip,
                 StringAlignmentCenter, StringAlignmentCenter);

        drawText(g, widen("Proceed to " + windowName[myOffice]),
                 L"Segoe UI", 14, FontStyleRegular,
                 C_MUTED, RectF(rightX + 20, rightY + 228,
                                rightWidth - 40, 24),
                 StringAlignmentCenter, StringAlignmentCenter);

        float statusWidth = rightWidth - 80;
        if (statusWidth > 520.0f) {
            statusWidth = 520.0f;
        }
        RectF statusBox(centerX - statusWidth / 2, rightY + 266,
                        statusWidth, 88);

        if (status == "SERVING") {
            fillRound(g, statusBox, 15.0f, C_GREEN);
            drawText(g, L"NOW SERVING", L"Segoe UI", 30, FontStyleBold,
                     Color(255, 255, 255, 255),
                     RectF(statusBox.X, statusBox.Y + 12,
                           statusBox.Width, 38),
                     StringAlignmentCenter, StringAlignmentCenter);
            drawText(g, L"Please proceed to the counter now.",
                     L"Segoe UI", 13, FontStyleRegular,
                     Color(230, 255, 255, 255),
                     RectF(statusBox.X, statusBox.Y + 54,
                           statusBox.Width, 22),
                     StringAlignmentCenter, StringAlignmentCenter);
        } else if (status == "WAITING") {
            fillRound(g, statusBox, 15.0f, Color(45, 245, 158, 11));
            strokeRound(g, statusBox, 15.0f,
                        Color(160, 245, 158, 11), 1.5f);
            drawText(g, L"WAITING", L"Segoe UI", 30, FontStyleBold,
                     C_AMBER, RectF(statusBox.X, statusBox.Y + 12,
                                    statusBox.Width, 38),
                     StringAlignmentCenter, StringAlignmentCenter);
            drawText(g, L"Keep this number and watch the screen.",
                     L"Segoe UI", 13, FontStyleRegular,
                     C_MUTED, RectF(statusBox.X, statusBox.Y + 54,
                                    statusBox.Width, 22),
                     StringAlignmentCenter, StringAlignmentCenter);
        } else {
            fillRound(g, statusBox, 15.0f, Color(255, 30, 41, 59));
            drawText(g, L"COMPLETED", L"Segoe UI", 30, FontStyleBold,
                     C_MUTED, RectF(statusBox.X, statusBox.Y + 12,
                                    statusBox.Width, 38),
                     StringAlignmentCenter, StringAlignmentCenter);
            drawText(g, L"Thank you for your transaction.",
                     L"Segoe UI", 13, FontStyleRegular,
                     C_DIM, RectF(statusBox.X, statusBox.Y + 54,
                                  statusBox.Width, 22),
                     StringAlignmentCenter, StringAlignmentCenter);
        }

        if (status == "WAITING") {
            int position = waitingPosition(myOffice, myIndex);
            int ahead = position - 1;

            wstring detail = L"Position " + to_wstring(position)
                           + L" of " + to_wstring(countWaiting(myOffice))
                           + L"   \x2022   " + to_wstring(ahead)
                           + (ahead == 1 ? L" student ahead"
                                         : L" students ahead");

            drawText(g, detail, L"Segoe UI", 14, FontStyleRegular,
                     C_TEXT, RectF(rightX + 20, rightY + 370,
                                   rightWidth - 40, 24),
                     StringAlignmentCenter, StringAlignmentCenter);
        }

        if (notice.empty() == false) {
            drawText(g, widen(notice), L"Segoe UI", 13,
                     FontStyleRegular, C_MUTED,
                     RectF(rightX + 40, rightY + 404,
                           rightWidth - 80, 56),
                     StringAlignmentCenter, StringAlignmentCenter);
        }
    }
}
// ============================================================
//  Screen control and actions
// ============================================================

void showStudentScreen(HWND hwnd) {
    ShowWindow(hDocsButton,
               studentScreen == SCREEN_LOBBY ? SW_SHOW : SW_HIDE);
    ShowWindow(hFeesButton,
               studentScreen == SCREEN_LOBBY ? SW_SHOW : SW_HIDE);
    ShowWindow(hGenerateButton,
               studentScreen == SCREEN_CONFIRM ? SW_SHOW : SW_HIDE);
    ShowWindow(hBackButton,
               studentScreen == SCREEN_CONFIRM ? SW_SHOW : SW_HIDE);
    ShowWindow(hNewTicketButton,
               studentScreen == SCREEN_TICKET ? SW_SHOW : SW_HIDE);
    ShowWindow(hLobbyButton,
               studentScreen == SCREEN_TICKET ? SW_SHOW : SW_HIDE);

    InvalidateRect(hwnd, NULL, TRUE);
}

void chooseService(HWND hwnd, int office) {
    selectedOffice = office;
    notice = "";
    studentScreen = SCREEN_CONFIRM;
    showStudentScreen(hwnd);
}

void generateTicket(HWND hwnd) {
    int office = selectedOffice;

    if (totalIssued[office] >= MAX_TICKETS) {
        notice = "Sorry, this queue is full.";
        InvalidateRect(hwnd, NULL, TRUE);
        return;
    }

    int index = totalIssued[office];
    int number = index + 1;

    ticketId[office][index] = makeTicketId(office, number);
    ticketStatus[office][index] = "WAITING";
    totalIssued[office]++;

    hasTicket = true;
    myOffice = office;
    myIndex = index;
    notice = "Ticket issued. Please wait for your number.";

    studentScreen = SCREEN_TICKET;
    showStudentScreen(hwnd);
}

void backToLobby(HWND hwnd) {
    studentScreen = SCREEN_LOBBY;
    hasTicket = false;
    notice = "";
    showStudentScreen(hwnd);
}

// ============================================================
//  Layout and painting
// ============================================================

void moveDesignWindow(HWND control, RectF rect) {
    MoveWindow(control,
               (int)(rect.X * gScale),
               (int)(rect.Y * gScale),
               (int)(rect.Width * gScale),
               (int)(rect.Height * gScale), TRUE);
}

void applyStudentLayout(HWND hwnd) {
    RECT client;
    GetClientRect(hwnd, &client);

    StudentLayout layout = getStudentLayout(
        (int)(client.right / gScale), (int)(client.bottom / gScale));

    moveDesignWindow(hDocsButton, layout.docsButton);
    moveDesignWindow(hFeesButton, layout.feesButton);
    moveDesignWindow(hGenerateButton, layout.primaryButton);
    moveDesignWindow(hBackButton, layout.secondaryButton);
    moveDesignWindow(hNewTicketButton, layout.primaryButton);
    moveDesignWindow(hLobbyButton, layout.secondaryButton);
}

void paintWindow(HWND hwnd) {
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
        paintStudent(graphics,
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

LRESULT CALLBACK StudentWindowProc(HWND hwnd, UINT message,
                                   WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        gMainWindow = hwnd;
        setDarkTitleBar(hwnd);

        RECT client;
        GetClientRect(hwnd, &client);
        StudentLayout layout = getStudentLayout(
            (int)(client.right / gScale),
            (int)(client.bottom / gScale));

        hDocsButton = makeOwnerButton(
            hwnd, ID_TAKE_DOCS,
            (int)(layout.docsButton.X * gScale),
            (int)(layout.docsButton.Y * gScale),
            (int)(layout.docsButton.Width * gScale),
            (int)(layout.docsButton.Height * gScale));

        hFeesButton = makeOwnerButton(
            hwnd, ID_TAKE_FEES,
            (int)(layout.feesButton.X * gScale),
            (int)(layout.feesButton.Y * gScale),
            (int)(layout.feesButton.Width * gScale),
            (int)(layout.feesButton.Height * gScale));

        hGenerateButton = makeOwnerButton(
            hwnd, ID_GENERATE,
            (int)(layout.primaryButton.X * gScale),
            (int)(layout.primaryButton.Y * gScale),
            (int)(layout.primaryButton.Width * gScale),
            (int)(layout.primaryButton.Height * gScale));

        hBackButton = makeOwnerButton(
            hwnd, ID_BACK,
            (int)(layout.secondaryButton.X * gScale),
            (int)(layout.secondaryButton.Y * gScale),
            (int)(layout.secondaryButton.Width * gScale),
            (int)(layout.secondaryButton.Height * gScale));

        hNewTicketButton = makeOwnerButton(
            hwnd, ID_NEW_TICKET,
            (int)(layout.primaryButton.X * gScale),
            (int)(layout.primaryButton.Y * gScale),
            (int)(layout.primaryButton.Width * gScale),
            (int)(layout.primaryButton.Height * gScale));

        hLobbyButton = makeOwnerButton(
            hwnd, ID_LOBBY,
            (int)(layout.secondaryButton.X * gScale),
            (int)(layout.secondaryButton.Y * gScale),
            (int)(layout.secondaryButton.Width * gScale),
            (int)(layout.secondaryButton.Height * gScale));

        showStudentScreen(hwnd);
        SetTimer(hwnd, 1, 1000, NULL);
        return 0;
    }

    case WM_SIZE:
        if (wParam != SIZE_MINIMIZED) {
            applyStudentLayout(hwnd);
            InvalidateRect(hwnd, NULL, TRUE);
        }
        return 0;

    case WM_GETMINMAXINFO: {
        MINMAXINFO *info = (MINMAXINFO *)lParam;
        info->ptMinTrackSize.x = scaled(900);
        info->ptMinTrackSize.y = scaled(650);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
        paintWindow(hwnd);
        return 0;

    case WM_DRAWITEM:
        drawStudentButton((LPDRAWITEMSTRUCT)lParam);
        return TRUE;

    case WM_COMMAND: {
        (void)lParam;
        int id = LOWORD(wParam);

        if (id == ID_TAKE_DOCS) {
            chooseService(hwnd, DOCUMENTS);
        } else if (id == ID_TAKE_FEES) {
            chooseService(hwnd, FEES);
        } else if (id == ID_GENERATE) {
            generateTicket(hwnd);
        } else if (id == ID_BACK) {
            backToLobby(hwnd);
        } else if (id == ID_NEW_TICKET) {
            generateTicket(hwnd);
        } else if (id == ID_LOBBY) {
            backToLobby(hwnd);
        }
        return 0;
    }

    case WM_TIMER: {
        string signature = queueSignature();

        if (studentScreen == SCREEN_TICKET && hasTicket &&
            myIndex >= totalIssued[myOffice]) {
            hasTicket = false;
            studentScreen = SCREEN_LOBBY;
            notice = "Your ticket is no longer in the queue.";
            lastStudentSignature = signature;
            showStudentScreen(hwnd);
        } else if (signature != lastStudentSignature) {
            lastStudentSignature = signature;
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
