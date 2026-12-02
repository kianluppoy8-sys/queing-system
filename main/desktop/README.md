# Desktop App

Modern Win32/GDI+ desktop application for the School Queuing System.

## Run

```bat
build.bat
queue_desktop.exe
```

The app opens three windows that share the same in-memory arrays:

* **Student Queue Kiosk** — select Documents or Tuition/Fees, confirm,
  generate a ticket, then choose **New Ticket** or **Back to Lobby**.
* **Queue Control Center** — Registrar and Cashier cards with **Call Next**,
  **Complete**, and **Reset Data**.
* **Now Serving Display** — public screen with the current serving number,
  waiting counts, and the next tickets in line.

## Data

The queue is stored in two-dimensional arrays in `ui_common.h`
(`ticketId[2][100]`, `ticketStatus[2][100]`, `totalIssued[2]`). There is no
database file. Closing the app clears the queues.

## Build requirements

* Windows
* C++17 compiler (MinGW-w64 g++, clang++, or MSVC with the Windows SDK)
* Link libraries: `gdiplus`, `dwmapi`

All source files must stay together in this folder.
