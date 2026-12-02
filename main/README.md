# SCHOOL QUEUING SYSTEM — Desktop App + CLI

This project has two separate builds:

```text
main/
├── build_all.bat          builds both editions
├── README.md
│
├── desktop/               modern GUI application
│   ├── queue_desktop.cpp
│   ├── student_window.h
│   ├── admin_window.h
│   ├── display_window.h
│   ├── ui_common.h
│   ├── build.bat
│   └── queue_desktop.exe
│
└── cli/                   console application
    ├── student_panel.cpp
    ├── staff_panel.cpp
    ├── build.bat
    ├── student_panel.exe
    ├── staff_panel.exe
    └── queue_data.txt     (created when the CLI runs)
```

---

## 1. Desktop app — `desktop/`

One program with **three separate windows** that share the same in-memory
arrays:

1. **Student Queue Kiosk**
2. **Queue Control Center** (Registrar + Cashier)
3. **Now Serving Display** (public screen)

### Student flow
1. **Lobby:** choose **DOCUMENTS** or **TUITION / FEES**.
2. **Confirm:** press **GENERATE NUMBER** (or **BACK**).
3. **Ticket:** the number appears; staff see it in their panel.
   - **NEW TICKET** — generate another number for the same service.
   - **BACK TO LOBBY** — return to service selection.

### Queue database = arrays
The desktop app has **no database file**. The queue lives in arrays:

```cpp
const int MAX_TICKETS = 100;
string ticketId[2][MAX_TICKETS];       // row 0 = Documents, row 1 = Fees
string ticketStatus[2][MAX_TICKETS];   // WAITING / SERVING / COMPLETED
int totalIssued[2] = {0, 0};
```

All three windows read and update these arrays directly, so they stay in sync.
Closing the app clears the queue; **RESET DATA** clears it during a demo.

### Build and run
```bat
cd desktop
build.bat
queue_desktop.exe
```

Windows can be moved, resized, minimized, and maximized independently.

---

## 2. CLI edition — `cli/`

Two separate console programs:

* `student_panel.exe` — take a ticket, check status.
* `staff_panel.exe` — Registrar and Cashier panels, call next, complete, reset.

Because they are separate processes, they share the queue through
**`queue_data.txt`** in the `cli` folder.

### Build and run
```bat
cd cli
build.bat
```
Then open two terminals in that folder:
```bat
student_panel.exe
staff_panel.exe
```

---

## 3. Build everything

Double-click **`build_all.bat`** in `main/`, or run each folder's `build.bat`.

### Compiler setup (once)
```bat
winget install -e --id MSYS2.MSYS2
```
Open **MSYS2 UCRT64** and run:
```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
```

Manual commands:

```bash
# Desktop
g++ -std=c++17 -O2 -Wall -Wextra -mwindows -o queue_desktop.exe queue_desktop.cpp -lgdiplus -ldwmapi

# CLI
g++ -std=c++17 -O2 -Wall -Wextra -o student_panel.exe student_panel.cpp
g++ -std=c++17 -O2 -Wall -Wextra -o staff_panel.exe staff_panel.cpp
```

---

## 4. Queue rules

```text
WAITING  ->  SERVING  ->  COMPLETED
```

* **FIFO:** the earliest waiting ticket is always called first.
* **Two independent queues:** `D` tickets (Documents/Registrar) and `F` tickets
  (Tuition/Fees/Cashier) never mix.
* Each office holds up to 100 tickets.

---

## 5. Programming Fundamentals used

Output, escape sequences, input, arithmetic/assignment operators, strings,
typecasting, character functions, selection (`if`, `switch`), loops
(`for`, `while`, `do...while`, `break`), one-dimensional arrays, and
two-dimensional arrays. The desktop UI additionally uses the Win32 API and GDI+
for drawing.

---

## 6. Limitations

* Desktop data is in memory only; closing the app clears the queue.
* CLI data is saved in `queue_data.txt`.
* One counter per office.
* No login, online payments, SMS, or email.
* The HTML pages in `raven/` and `heart/` are separate weekly exercises and are
  not connected to this program.
