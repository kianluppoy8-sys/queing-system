# CLI Edition

Two separate console programs for the School Queuing System.

See **[flow.md](flow.md)** for a full explanation of how the two programs
share the queue and how FIFO calling works.

System documentation with screenshots:
**[School_Queuing_System_CLI_Documentation_with_Code.docx](../documentation/School_Queuing_System_CLI_Documentation.docx)**

## Build

```bat
build.bat
```

## Run

Open two terminals in this folder:

```bat
student_panel.exe
staff_panel.exe
```

## Programs

* **student_panel.exe** — take a Documents (`D###`) or Tuition/Fees (`F###`)
  ticket, and check ticket status.
* **staff_panel.exe** — Registrar and Cashier panels with **Call NEXT**,
  **Mark COMPLETED**, **Show full queue**, and **Reset all data**.

## Data

The two programs are separate processes, so they share the queue through
`queue_data.txt` in this folder. Keep both `.exe` files and the data file
together, and start both programs from this folder.

Each line of `queue_data.txt` is one ticket:

```text
D001 WAITING
D002 SERVING
F001 WAITING
```

`SERVING` is displayed as **NOW SERVING** on screen.
