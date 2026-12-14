# How the CLI Edition Works

The CLI edition has **four counters** and **three separate programs**:

| Counter | Service | Tickets | Window |
| :--- | :--- | :--- | :--- |
| SHS Registrar | Documents | `SD001`, ... | Window 1 |
| SHS Cashier | Tuition / Fees | `SF001`, ... | Window 2 |
| College Registrar | Documents | `CD001`, ... | Window 3 |
| College Cashier | Tuition / Fees | `CF001`, ... | Window 4 |


| Program | Who uses it | What it does |
| :--- | :--- | :--- |
| `student_panel.exe` | Students | Takes a ticket and checks ticket status |
| `staff_panel.exe` | Registrar / Cashier staff (SHS and College) | Calls the next student, completes tickets, resets |
| `display_panel.exe` | Waiting area screen | GUI window that shows what each of the four counters is serving (no input) |

They are separate `.exe` files, so they cannot share variables directly.
Instead, all programs share the queue through one text file:
**`queue_data.txt`**.

```text
+-------------------------+        +-------------------------+
|   student_panel.exe     |        |     staff_panel.exe     |
|                         |        |                         |
|  Take D / F ticket      |        |  Registrar / Cashier    |
|  Check ticket status    |        |  NEXT / COMPLETE        |
+-----------+-------------+        +------------+------------+
            |                                   |
            |      read / write the file        |
            +---------------+-------------------+
                            |
                            v
                  +----------------------+
                  |   queue_data.txt     |
                  |  SD001 WAITING        |
                  |  SD002 SERVING        |
                  |  SF001 WAITING        |
                  +----------------------+
```

---

## 1. The queue "database" is an array

Inside each program the queue is stored in arrays:

```cpp
const int MAX_TICKETS = 100;
const int DOCUMENTS = 0;
const int FEES = 1;

const int NUM_OFFICES = 4;   // SHS Reg, SHS Cashier, College Reg, College Cashier

string ticketId[NUM_OFFICES][MAX_TICKETS];
string ticketStatus[NUM_OFFICES][MAX_TICKETS];   // WAITING / SERVING / COMPLETED
int totalIssued[NUM_OFFICES] = {0, 0, 0, 0};     // tickets issued per queue
string ticketPrefix[NUM_OFFICES] = {"SD", "SF", "CD", "CF"};
```

* Row `0` is **SHS Registrar** (`SD001`, `SD002`, ...).
* Row `1` is **SHS Cashier** (`SF001`, `SF002`, ...).
* Row `2` is **College Registrar** (`CD001`, `CD002`, ...).
* Row `3` is **College Cashier** (`CF001`, `CF002`, ...).
* A new ticket is stored at index `totalIssued[office]`, then the counter is
  increased. This is the **FIFO enqueue** operation.
* The arrays are also the display order: index `0` arrived first.

The text file is only the **bridge between the two programs**. It stores the
same data in a simple format.

---

## 2. The shared file: `queue_data.txt`

One ticket per line:

```text
SD001 WAITING
SD002 SERVING
SF001 WAITING
```

* The first two letters (`SD`, `SF`, `CD`, `CF`) tell which array row the ticket belongs to.
* The order of the lines is the arrival order, so FIFO is preserved.
* `SERVING` is stored as one word because the file is space-separated.
  The screens still print **NOW SERVING**.
* If the file does not exist yet, both programs start with empty queues.
* **Reset all data** in the staff panel writes an empty file.

---

## 3. Loading and saving

Both programs contain the same two functions.

### `loadData()`

1. Clears both array rows and sets `totalIssued` back to `0`.
2. Opens `queue_data.txt`.
3. Reads the file two words at a time: `id` and `status`.
4. Checks the first letter:
   * `SD` → row 0 (SHS Registrar)
   * `SF` → row 1 (SHS Cashier)
   * `CD` → row 2 (College Registrar)
   * `CF` → row 3 (College Cashier)
5. Adds the ticket to the next free index in that row.

### `saveData()`

1. Opens `queue_data.txt` for writing (overwrites the old file).
2. Writes every issued ticket of both rows in order:
   `ticketId + " " + ticketStatus + newline`.
3. Closes the file.

Every action does **load first, change the array, save afterwards**, so a
program always works with the latest data on disk.

---

## 4. Student panel flow

```text
+---------------------------+
|      STUDENT KIOSK        |
+---------------------------+
| 1-4. Take a ticket        |
|  (SHS / College,          |
|   Documents / Fees)       |
| 5. Check my ticket status |
| 0. Exit                   |
+---------------------------+
```

### 4.1 Taking a ticket

When the student chooses `1`, `2`, `3` or `4` (one of the four counters):

```text
takeTicket(office)
   |
   +-- loadData()
   |
   +-- Is totalIssued[office] >= 100?
   |      YES -> print "queue is full" and stop
   |
   +-- index  = totalIssued[office]
   +-- number = index + 1
   |
   +-- ticketId[office][index]     = makeTicketId(office, number)
   +-- ticketStatus[office][index] = "WAITING"
   +-- totalIssued[office]++
   |
   +-- saveData()
   |
   +-- showTicket() prints the receipt
```

`makeTicketId()` builds the ID:

```text
SD + 001  ->  SD001
F + 012  ->  SF012
```

The receipt shows:

* ticket number
* category and office
* target window
* `Status: WAITING`
* position in line
* number of students ahead

Position is calculated by `waitingPosition()`, which counts every `WAITING`
ticket from index `0` up to this ticket.

### 4.2 Checking a ticket

`checkTicket()` first calls `loadData()`, then searches both array rows for
the number the student typed (uppercase is accepted):

| Found status | What the student sees |
| :--- | :--- |
| `WAITING` | Position and number of students ahead |
| `SERVING` | `>>> NOW SERVING: SD002 <<<` and the window to proceed to |
| `COMPLETED` | “This transaction has already been completed” |
| not found | “Ticket not found” |

Because it reloads before searching, the student sees status changes made by
the staff program.

---

## 5. Staff panel flow

The staff program starts with a counter selection:

```text
+----------------------------------+
|  STAFF PANEL - CHOOSE A COUNTER  |
+----------------------------------+
| 1. SHS Registrar Panel           |
| 2. SHS Cashier Panel             |
| 3. College Registrar Panel       |
| 4. College Cashier Panel         |
| 5. Reset all queue data          |
| 0. Exit                          |
+----------------------------------+
```

Inside a counter panel:

```text
+----------------------------------+
| 1. Call NEXT student             |
| 2. Mark current ticket COMPLETED |
| 3. Show full queue               |
| 0. Back to staff menu            |
+----------------------------------+
```

### 5.1 Call NEXT student (FIFO)

This is the most important operation:

```text
callNext(office)
   |
   +-- loadData()
   |
   +-- Find the ticket with status "SERVING"
   |      If one exists -> change it to "COMPLETED"
   |
   +-- firstWaiting(office)
   |      Scan index 0, 1, 2, ...
   |      Return the FIRST ticket whose status is "WAITING"
   |      If none -> saveData(), print "No students are waiting"
   |
   +-- Change that ticket's status to "SERVING"
   |
   +-- saveData()
   |
   +-- Print: >>> NOW SERVING: SD002 <<<
```

`firstWaiting()` scanning from index `0` is what guarantees **FIFO**:
the earliest arrival is always called first.

### 5.2 Complete without calling the next

`completeCurrent()` finds the `SERVING` ticket, changes it to `COMPLETED`,
saves the file, and leaves the counter free.

### 5.3 Show full queue

`showFullQueue()` reloads the file and prints every issued ticket with its
status:

```text
SD001   COMPLETED
SD002   SERVING
SD003   WAITING
```

### 5.4 Reset

`resetAllData()` clears both array rows and `totalIssued`, then saves an
empty file. Both programs now start from an empty queue.

---

## 6. Ticket lifecycle

```text
        student takes a ticket
                 |
                 v
            +-----------+
            |  WAITING  |
            +-----+-----+
                  | staff presses NEXT
                  v
            +-----------+
            |  SERVING  |   <-- displayed as NOW SERVING
            +-----+-----+
                  | staff presses NEXT again
                  | or COMPLETE
                  v
            +-----------+
            | COMPLETED |
            +-----------+
```

* A ticket is **never deleted** from the arrays or the file; its status changes.
* `COMPLETED` tickets are not called again because `firstWaiting()` only looks
  for `WAITING`.
* Each office has its own status, so Documents and Fees never interfere.

---

## 7. Complete example

Start with an empty `queue_data.txt`.

| Step | Action | File after the action |
| :--- | :--- | :--- |
| 1 | Student takes Documents | `SD001 WAITING` |
| 2 | Student takes Documents | `SD001 WAITING`<br>`SD002 WAITING` |
| 3 | Student takes Fees | `SD001 WAITING`<br>`SD002 WAITING`<br>`SF001 WAITING` |
| 4 | Registrar presses **NEXT** | `SD001 SERVING`<br>`SD002 WAITING`<br>`SF001 WAITING` |
| 5 | Student checks `SD002` | Prints “WAITING, position 1 of 1” |
| 6 | Registrar presses **COMPLETE** | `SD001 COMPLETED`<br>`SD002 WAITING`<br>`SF001 WAITING` |
| 7 | Registrar presses **NEXT** | `SD001 COMPLETED`<br>`SD002 SERVING`<br>`SF001 WAITING` |
| 8 | Cashier presses **NEXT** | `SD001 COMPLETED`<br>`SD002 SERVING`<br>`SF001 SERVING` |

Notice that the Cashier calling `SF001` does not change the Documents queue.

---

## 8. How the two programs stay in sync

Neither program keeps the file open. Instead:

* **Student** reloads at the start of “take ticket” and “check status”.
* **Staff** reloads before showing the counter menu and before every action.
* After changing a status, the program writes the whole file back.

So if the staff calls a number, the student’s next status check reads the new
`SERVING` value.

> **Concurrency note:** if both programs save at exactly the same moment, the
> later save wins and the earlier change can be lost. For a classroom demo,
> let one action finish before starting the other.

---

## 9. Function map

### `student_panel.cpp`

| Function | Purpose |
| :--- | :--- |
| `loadData()` | Read `queue_data.txt` into the arrays |
| `saveData()` | Write the arrays back to the file |
| `makeTicketId()` | Build `SD001`, `SF012`, ... |
| `countWaiting()` | Number of waiting tickets in one office |
| `waitingPosition()` | 1-based position of a waiting ticket |
| `takeTicket()` | Enqueue a new ticket and print the receipt |
| `checkTicket()` | Search both queues and show the ticket status |
| `main()` | Student menu loop |

### `staff_panel.cpp`

| Function | Purpose |
| :--- | :--- |
| `loadData()` / `saveData()` | Same file bridge as the student program |
| `firstWaiting()` | Index of the earliest `WAITING` ticket |
| `servingIndex()` | Index of the ticket currently `SERVING` |
| `countWaiting()` / `countCompleted()` | Queue statistics |
| `showQueue()` | Print the current counter state |
| `callNext()` | Complete current + serve first waiting ticket |
| `completeCurrent()` | Mark the serving ticket completed |
| `showFullQueue()` | Print every ticket and its status |
| `resetAllData()` | Clear both queues and save an empty file |
| `staffMenu()` | Registrar/Cashier action loop |
| `main()` | Counter selection loop |

---

## 10. Build and run reminder

```bat
cd main\cli
build.bat
```

Open three terminals in the `cli` folder (the display opens its own window):

```bat
student_panel.exe
staff_panel.exe
display_panel.exe
```

All three programs must run from the same folder so they use the same
`queue_data.txt`.
