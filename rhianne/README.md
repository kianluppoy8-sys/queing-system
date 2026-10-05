# RHIANNE — WEEKLY CODING TASK TRACKER
# GOODLUCK sabi ng leader nyong si dwight ramos

**Role:** Basic Backend Concepts (C++ Console I/O & Selection Logic)  
**Project:** School Queuing System (6-Week Task Planner)  
**Instruction Rule:** 🎓 Teacher-style task guides (no direct solution code provided).

---

## 📌 ROLE RESPONSIBILITIES
- Write simple C++ programs using `cout` and `cin`.
- Implement basic decision logic using `if`, `else`, and `switch`.
- Create basic C++ helper functions for queue ticket string generation.
- Explain C++ input/output and selection logic during final defense.

---

## 📅 6-WEEK CODING TASK SCHEDULE

### WEEK 1 — C++ Console Greeting
- [ ] **Task:** Create a basic C++ console program that displays a welcome greeting for the School Queuing System.
- **Goal:** Practice basic C++ program structure and screen output.
- **Requirements:**
  1. Include standard input/output header library.
  2. Use standard namespace.
  3. Include a `main()` function.
  4. Print a short welcome message to the screen using `cout`.
  5. End the program normally.
- **Concepts to Use:** `#include <iostream>`, `using namespace std;`, `main()`, `cout`, `endl`
- **Helpful Hint:** Think about how `cout` sends text to the console screen.
- **Expected Output:** Console displays: `Welcome to School Queuing System`.
- **Submission:** `rhianne/week-1/hello_queue.cpp`

---

### WEEK 2 — Service Choice Selection (`switch`)
- [ ] **Task:** Create a C++ menu program that allows the user to pick between Documents (1) and Tuition / Fees (2).
- **Goal:** Practice console input reading and `switch` statement branch handling.
- **Requirements:**
  1. Display menu options for 1: Documents and 2: Tuition / Fees.
  2. Prompt the user for input and store it in an integer variable.
  3. Use a `switch` statement to check the input choice.
  4. Display which service category was selected.
  5. Include a `default` case for invalid menu numbers.
- **Concepts to Use:** `cin`, `switch`, `case`, `break`, `default`
- **Helpful Hint:** Remember that each `case` inside a `switch` statement requires a `break;` to prevent fall-through.
- **Expected Behavior:**
  * Input `1` → Displays selected Documents (Registrar)
  * Input `2` → Displays selected Tuition / Fees (Cashier)
  * Input `9` → Displays invalid choice message
- **Submission:** `rhianne/week-2/service_selection.cpp`

---

### WEEK 3 — Queue Number String Generator
- [ ] **Task:** Write a C++ program that generates ticket identifier strings (e.g., `D001`, `D002`) by combining a prefix string `'D'` with an integer counter.
- **Goal:** Learn how to format strings by appending integer count values.
- **Requirements:**
  1. Declare an integer ticket counter initialized to `1`.
  2. Print formatted ticket string combining prefix `D00` with the counter.
  3. Increment counter by `1`.
  4. Print the next generated ticket string.
- **Concepts to Use:** `int count = 1;`, `cout`, `count++`
- **Helpful Hint:** After printing ticket `D001`, use `count++` to increase counter value before printing ticket `D002`.
- **Expected Output:** Console displays:
  ```text
  Generated Ticket: D001
  Generated Ticket: D002
  ```
- **Submission:** `rhianne/week-3/number_generator.cpp`

---

### WEEK 4 — Ticket Generator Function
- [ ] **Task:** Create a C++ function `addStudentToQueue()` that accepts a service type integer and prints ticket addition confirmation.
- **Goal:** Practice writing basic C++ functions with parameters.
- **Requirements:**
  1. Define function `void addStudent(int type)`.
  2. If `type == 1`, display `Generated Ticket: D001 (Documents)`.
  3. If `type == 2`, display `Generated Ticket: F001 (Tuition / Fees)`.
  4. Call the function twice from `main()` to test both options.
- **Concepts to Use:** `void functionName(int param)`, `if/else`, function call inside `main()`
- **Helpful Hint:** Declare your function above `main()` so compiler recognizes it.
- **Expected Output:** Console displays ticket generation messages for both categories.
- **Submission:** `rhianne/week-4/add_student.cpp`

---

### WEEK 5 — Validated Input Menu Loop
- [ ] **Task:** Add input validation loop in C++ so entering menu numbers outside 1 or 2 prompts user to re-enter valid choice.
- **Goal:** Improve user input reliability using `while` loop validation.
- **Requirements:**
  1. Prompt user for input choice (1 or 2).
  2. Use a `while` loop that checks `while(choice != 1 && choice != 2)`.
  3. Inside loop, display `Invalid input, try again:` and re-read `cin >> choice`.
- **Concepts to Use:** `while(choice != 1 && choice != 2)`, `cin`, `cout`
- **Helpful Hint:** Loop continues asking for input until user enters either 1 or 2.
- **Expected Behavior:** Program repeatedly asks for input until valid 1 or 2 is entered.
- **Submission:** `rhianne/week-5/validated_input.cpp`

---

### WEEK 6 — Final Code & Concept Defense
- [ ] **Task:** Prepare commented C++ code sample and 2-minute defense explanation of `cin`, `cout`, and `switch` statements used.
- **Goal:** Present basic C++ backend logic during final defense.
- **Submission:** `rhianne/week-6/final_code_explanation.cpp`
