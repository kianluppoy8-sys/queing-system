# SCHOOL QUEUING SYSTEM

The **School Queuing System** is a clean, professional, and beginner-friendly digital solution designed to organize students processing school administrative transactions.

The system uses a strict **First-In, First-Out (FIFO)** queuing process across two distinct transaction categories:

| Transaction | Office | Queue Prefix | Example Numbers |
| :--- | :--- | :--- | :--- |
| **Documents** | **Registrar** | `D` | `D001`, `D002`, `D003` |
| **Tuition / Fees** | **Cashier** | `F` | `F001`, `F002`, `F003` |

---

# 1. INTRODUCTION

The **School Queuing System** replaces chaotic physical lines with an organized digital queue system. 

Students can:
1. Select their desired transaction.
2. Receive a generated queue number.
3. Monitor their waiting status in real time.
4. Receive a visual notification when their number is called.

Staff members can:
1. View their active queue line.
2. Press `NEXT` to call the first student in line.
3. Efficiently serve students in strict arrival order.

The purpose of this system is to streamline school counter operations, eliminate standing crowd bottlenecks, and ensure fair processing for all students.

---

# 2. PROBLEM / GAP

Students processing documents, tuition payments, or other school transactions often face unorganized physical lines.

### Key Issues in Manual Lines:
* **Unorganized Queues:** Physical crowding around service counters.
* **Line Confusion:** Students arguing or failing to track who arrived first.
* **Constant Interruptions:** Students repeatedly asking staff who is currently being served.
* **Staff Stress:** Difficulty for staff members in managing crowd traffic while trying to process requests.
* **Position Loss:** Students losing their spot when stepping away momentarily.

The School Queuing System addresses these gaps by assigning unique queue numbers and maintaining an automated, transparent FIFO waiting line.

---

# 3. PROPOSED SOLUTION

The system provides a simple digital queuing platform divided into student and staff interfaces.

### For Students:
1. Select the transaction category (**Documents** or **Tuition / Fees**).
2. Receive a unique queue number (`D001` or `F001`).
3. Wait comfortably while tracking their status.
4. Monitor screen updates for their turn.
5. Proceed to the designated office when their ticket status turns **GREEN**.

### For Staff:
1. View the live waiting line for their office.
2. See the current active student ticket.
3. Press `NEXT` to call the next student in line.
4. Process the transaction smoothly.
5. Press `NEXT` again to continue to the next student.

---

# 4. SYSTEM USERS

The system serves two distinct user roles:

## 👨‍🎓 Student
Students use the **Student Panel** to:
* Choose a transaction category.
* Generate and view their unique queue number.
* Track their waiting status (`WAITING` vs. `NOW SERVING`).
* Identify the exact office/window to proceed to when called.

## 👨‍💼 Staff
Staff members access their designated office counter panel:

### 🏛️ Registrar
Manages and serves the **Documents** queue line (`D001`, `D002`, `D003`...).

### 💳 Cashier
Manages and serves the **Tuition / Fees** queue line (`F001`, `F002`, `F003`...).

---

# 5. TRANSACTION CATEGORIES

The system operates two completely independent queue sequences:

## 📜 DOCUMENTS
Handled by: **Registrar Office**

Queue Number Format:
```text
D001
D002
D003
D004
```

## 💰 TUITION / FEES
Handled by: **Cashier Office**

Queue Number Format:
```text
F001
F002
F003
F004
```

Documents and Tuition / Fees operate as separate, non-interfering queue sequences.

---

# 6. COMPLETE WEBSITE FLOW

```mermaid
flowchart TD
    A[STUDENT ARRIVES] --> B[STUDENT PANEL]
    B --> C{CHOOSE TRANSACTION}
    
    C -->|Option 1| D[DOCUMENTS]
    C -->|Option 2| E[TUITION / FEES]
    
    D --> F[Generate D001]
    E --> G[Generate F001]
    
    F --> H[DOCUMENTS QUEUE]
    G --> I[FEES QUEUE]
    
    H --> J[Status: WAITING]
    I --> J
    
    J --> K[STAFF PRESSES NEXT]
    K --> L[FRONT TICKET CALLED]
    L --> M[NOW SERVING - Status turns GREEN]
    M --> N[STUDENT PROCEEDS TO OFFICE]
    N --> O[TRANSACTION COMPLETED]
    O --> P[Ticket Leaves Active Queue]
    P --> Q[STAFF PRESSES NEXT]
    Q --> K
```

---

# 7. STUDENT PANEL FLOW

### Step 1 — Student Opens the Student Panel
The student arrives at the kiosk or website and views the transaction selection screen.

### Step 2 — Student Selects a Transaction
The student chooses their transaction category:
* **Documents** → Joins the Registrar Queue.
* **Tuition / Fees** → Joins the Cashier Queue.

### Step 3 — Queue Number Is Generated
The system assigns the next sequential queue number:
* **Documents:** `D001`, `D002`, `D003`...
* **Tuition / Fees:** `F001`, `F002`, `F003`...

### Step 4 — Ticket Is Displayed
The website displays a digital ticket card:

```text
=======================================
             QUEUE TICKET              
=======================================
             
                D001                   
             
         Category: DOCUMENTS           
         Status:   WAITING             
         Proceed:  REGISTRAR           
=======================================
```

### Step 5 — Student Waits
The ticket status remains **`WAITING`**. The queue engine controls the serving order, freeing the student from manually managing their position.

### Step 6 — Student's Number Is Called
When staff presses `NEXT` and the student reaches the front of the queue, their status changes dynamically:

* **From:** `WAITING`
* **To:** `NOW SERVING`

The notification box visually changes to **GREEN**:

```text
=======================================
           NOW SERVING: D001           
=======================================
       Please proceed immediately to:   
            REGISTRAR - Window 1       
=======================================
```

### Step 7 — Student Proceeds to the Office
The student walks to the specified counter:
* **Documents** → Registrar Counter
* **Tuition / Fees** → Cashier Counter

### Step 8 — Transaction Is Completed
The staff processes the request. The ticket is marked as completed and removed from the active waiting queue.

---

# 8. REGISTRAR PANEL FLOW

The Registrar Panel manages the **Documents queue**.

### Initial Queue State:
```text
DOCUMENTS QUEUE
- D001 (Front)
- D002
- D003
- D004
```

The Registrar screen displays:
```text
NOW SERVING: None
```

### Staff Action:
When the Registrar presses **`NEXT`**, the system:
1. Retrieves the first ticket at the front of the queue (`D001`).
2. Marks `D001` as `NOW SERVING`.
3. Displays `D001` as the active counter number.
4. Turns ticket `D001` GREEN on the student display.
5. Removes `D001` from the active waiting line once completed.
6. Moves remaining tickets forward (`D002` becomes new front).
7. Prepares the next student for calling.

### Queue Transition:
* **Before:** `D001`, `D002`, `D003`
* **After serving D001:** `D002`, `D003`
* **Next in line:** `D002`

---

# 9. CASHIER PANEL FLOW

The Cashier Panel manages the **Tuition / Fees queue**.

### Initial Queue State:
```text
FEES QUEUE
- F001 (Front)
- F002
- F003
- F004
```

### Staff Action:
When the Cashier presses **`NEXT`**, the system:
1. Calls the front ticket (`F001`).
2. Updates counter status: `NOW SERVING: F001`.
3. Displays GREEN serving notification on student panel.
4. Student proceeds to Cashier counter.
5. Once complete, pressing `NEXT` shifts `F002` to the front.

### Queue Transition:
* **Before:** `F001`, `F002`, `F003`
* **After serving F001:** `F002`, `F003`
* **Next in line:** `F002`

---

# 10. FIFO QUEUE LOGIC

The system is built on **First-In, First-Out (FIFO)** logic.

> **FIFO Concept:** The student who enters the queue first MUST be served first.

### Example Sequence:
```text
1st Arrival -> D001 enters
2nd Arrival -> D002 enters
3rd Arrival -> D003 enters
```

Strict Execution Order:
```text
D001  ===>  D002  ===>  D003
```

The system will never skip `D001` or serve `D003` ahead of earlier arrivals. The same rule applies independently to the Cashier Fees queue.

---

# 11. QUEUE OPERATIONS

The core data operations governing the queue include:

## ➕ ADD / ENQUEUE
Adds a newly generated ticket to the end of the line:
```text
Line: D001, D002
New:  D003
Result: D001, D002, D003
```

## 🔔 SERVE / NEXT
Promotes the ticket at index `0` to active serving status:
```text
Line: D001, D002, D003
Press NEXT -> NOW SERVING: D001
```

## ➖ REMOVE / DEQUEUE
Removes the served ticket from active waiting storage and shifts remaining tickets forward:
```text
Active Line Remaining: D002, D003
```

## 📺 DISPLAY
Renders current active waiting list and serving state to UI screens.

---

# 12. QUEUE STATUS

A queue ticket moves through three distinct states:

### 🟡 WAITING
The ticket is generated and waiting in the line.

### 🟢 NOW SERVING
The ticket has reached the front and staff pressed `NEXT`. The screen status visually turns **GREEN**.

### ⚪ COMPLETED
The transaction is finished and the ticket leaves active queue memory.

---

# 13. STUDENT INTERFACE

The Student Panel contains four primary visual components:

1. **Transaction Selection:** Two large, clear buttons for `Documents` and `Tuition / Fees`.
2. **Ticket Display Card:** Displays generated ticket number, category, and target counter.
3. **Waiting Status:** Displays `Status: WAITING` with waiting instructions.
4. **Green Serving Banner:** Highlights `NOW SERVING: D001` in vibrant **GREEN** (`#28a745`) with direction to proceed to the Registrar or Cashier window.

---

# 14. STAFF INTERFACE

The Staff Panel provides:
* Current active serving ticket number (`NOW SERVING`).
* Waiting queue list displaying students currently in line.
* Active transaction category title.
* Large, easy-to-click **`NEXT`** button.
* Counter status indicator.

The Registrar manages Documents (`D`), while the Cashier manages Tuition / Fees (`F`).

---

# 15. SEPARATE QUEUES

Documents and Tuition / Fees queues operate completely independently:

```text
DOCUMENTS QUEUE (Registrar)          FEES QUEUE (Cashier)
         D001                                F001
         D002                                F002
         D003                                F003
```

* A Documents student never enters the Cashier queue.
* A Fees student never enters the Registrar queue.
* Either office can press `NEXT` without affecting the other line's progress.

---

# 16. EXAMPLE SCENARIO

### Arrival Order:
1. Student 1 selects **Documents** → Receives `D001`.
2. Student 2 selects **Documents** → Receives `D002`.
3. Student 3 selects **Tuition / Fees** → Receives `F001`.

### Active Queues:
```text
REGISTRAR QUEUE:  D001, D002
CASHIER QUEUE:    F001
```

### Counter Action:
* Registrar presses `NEXT` → `NOW SERVING: D001` (D001 goes to Registrar).
* Cashier independently presses `NEXT` → `NOW SERVING: F001` (F001 goes to Cashier).
* Registrar completes D001 and presses `NEXT` → `NOW SERVING: D002`.

Both queues move forward smoothly according to their respective FIFO lines.

---

# 17. COMPLETE USER JOURNEY

### 📜 Documents User Journey
```text
Student Arrives
      ↓
Student Panel
      ↓
Selects "Documents"
      ↓
Generates Ticket D001
      ↓
Status displays WAITING
      ↓
Waits in line
      ↓
Registrar presses NEXT
      ↓
D001 status turns GREEN (NOW SERVING)
      ↓
Student proceeds to Registrar
      ↓
Transaction completed
      ↓
D001 leaves active queue
      ↓
Registrar presses NEXT -> D002 called
```

### 💰 Tuition / Fees User Journey
```text
Student Arrives
      ↓
Student Panel
      ↓
Selects "Tuition / Fees"
      ↓
Generates Ticket F001
      ↓
Status displays WAITING
      ↓
Waits in line
      ↓
Cashier presses NEXT
      ↓
F001 status turns GREEN (NOW SERVING)
      ↓
Student proceeds to Cashier
      ↓
Transaction completed
      ↓
F001 leaves active queue
      ↓
Cashier presses NEXT -> F002 called
```

---

# 18. SYSTEM ARCHITECTURE

```text
+-------------------------------------------------+
|                 STUDENT PANEL                   |
|   (Category Selection, Ticket & Serving Screen) |
+-------------------------------------------------+
                        |
                        v
+-------------------------------------------------+
|              QUEUE CONTROL LOGIC                |
|      (FIFO Queue Management & Enqueue/Dequeue)   |
+-------------------------------------------------+
                        |
            +-----------+-----------+
            |                       |
            v                       v
+-----------------------+ +-----------------------+
|    DOCUMENTS QUEUE    | |      FEES QUEUE       |
|    (Prefix D Array)   | |    (Prefix F Array)   |
+-----------------------+ +-----------------------+
            |                       |
            v                       v
+-----------------------+ +-----------------------+
|    REGISTRAR PANEL    | |     CASHIER PANEL     |
|   (Now Serving & NEXT)| |   (Now Serving & NEXT)|
+-----------------------+ +-----------------------+
```

---

# 19. TECHNOLOGY

The project is implemented using standard, beginner-level technologies:

### 💻 C++ Console Application (CLI)
* Input and output (`cin`, `cout`)
* Primitive data types and variables
* Conditional statements (`if`, `else`, `switch`)
* Iterative loops (`for`, `while`)
* Fixed arrays for queue storage
* Modular functions & FIFO queue operations

### 🌐 Web Application Interface
* **HTML:** Page structure for Student, Registrar, and Cashier views.
* **CSS:** Clean button styling, card layouts, and GREEN serving status styling.
* **JavaScript:** Beginner DOM manipulation for button click state updates.

---

# 20. PROJECT LIMITATIONS

To maintain a simple academic focus, the system explicitly does **NOT** include:
* ❌ Online payment gateways
* ❌ Database servers or SQL integration
* ❌ SMS or email notifications
* ❌ Student login authentication
* ❌ Priority queues or complex scheduling
* ❌ Cloud web deployment

The core scope is strictly to demonstrate a digital FIFO queuing engine.

---

# 21. FINAL SYSTEM CONCEPT

The **School Queuing System** digitizes student line management. It enables students to join the correct service queue, receive a ticket number, wait in organized FIFO order, and get notified with a prominent **GREEN `NOW SERVING` status** when it is their turn.

By maintaining separate FIFO queues for the **Registrar (Documents)** and **Cashier (Tuition / Fees)**, the system achieves its ultimate goal:

> **Organize the line, clearly identify who is next, and ensure students are served in the correct order.**
