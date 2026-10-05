# ASHLEY — WEEKLY CODING TASK TRACKER 
# GOODLUCK sabi ng leader nyong si dwight ramos

**Role:** Basic Backend Concepts (C++ Arrays, Loops, & System Testing)  
**Project:** School Queuing System (6-Week Task Planner)  
**Instruction Rule:** 🎓 Teacher-style task guides (no direct solution code provided).

---

## 📌 ROLE RESPONSIBILITIES
- Learn and practice C++ fixed arrays and loop structures (`for`, `while`).
- Demonstrate queue list traversal and element shifting (dequeuing).
- Develop manual test cases and record actual test results.
- Explain array FIFO queue handling during final presentation defense.

---

## 📅 6-WEEK CODING TASK SCHEDULE

### WEEK 1 — C++ Array Basics
- [ ] **Task:** Create a basic C++ program that declares a string array with 3 sample queue numbers and prints the first item.
- **Goal:** Learn how to declare a fixed list of strings and access the first position by index.
- **Requirements:**
  1. Include standard I/O and string libraries.
  2. Declare a string array holding 3 elements (`D001`, `D002`, `D003`).
  3. Print the first ticket number in the array (index 0).
- **Concepts to Use:** `string`, array square brackets `[]`, index `0`
- **Helpful Hint:** Remember that array indexing starts at `0`, not `1`.
- **Expected Output:** Console displays the first queue ticket number: `First in queue: D001`.
- **Submission:** `ashley/week-1/array_sample.cpp`

---

### WEEK 2 — Array Display Loop (`for`)
- [ ] **Task:** Create a C++ program that stores 3 queue numbers in an array and prints each element using a `for` loop.
- **Goal:** Master array traversal using a standard `for` loop.
- **Requirements:**
  1. Declare a string array containing 3 sample ticket numbers.
  2. Use a `for` loop iterating from index `0` up to `2`.
  3. Print each ticket number along with its position index.
- **Concepts to Use:** `string`, array `[]`, `for (int i = 0; i < 3; i++)`, `cout`
- **Helpful Hint:** Set your loop counter to start at `0` and continue while `i < 3`.
- **Expected Output:** Console displays:
  ```text
  Position 1: D001
  Position 2: D002
  Position 3: D003
  ```
- **Submission:** `ashley/week-2/display_array_loop.cpp`

---

### WEEK 3 — Waiting Queue Display (`while`)
- [ ] **Task:** Create a C++ program that displays all waiting queue items using a `while` loop.
- **Goal:** Practice `while` loop conditions with array indexing.
- **Requirements:**
  1. Declare a string array holding 4 waiting tickets (`D001`, `D002`, `D003`, `D004`).
  2. Initialize an index variable `i = 0`.
  3. Use a `while` loop that continues as long as `i` is less than array size (4).
  4. Display each ticket item and increment `i` inside the loop.
- **Concepts to Use:** `int i = 0;`, `while (i < 4)`, `i++`
- **Helpful Hint:** Make sure to increment `i++` inside the loop body so it doesn't loop infinitely.
- **Expected Output:** Console lists all 4 waiting queue numbers in order.
- **Submission:** `ashley/week-3/queue_list_display.cpp`

---

### WEEK 4 — Array Element Shift Example (Serving NEXT)
- [ ] **Task:** Create a C++ program demonstrating serving a student by shifting array elements left by 1 position (FIFO dequeuing).
- **Goal:** Understand how array elements move forward when the front item is served.
- **Requirements:**
  1. Start with an array `queue[3] = {"D001", "D002", "D003"}`.
  2. Print the currently served student (`queue[0]`).
  3. Shift elements: move element index `1` to index `0`, index `2` to index `1`, and clear index `2`.
  4. Print updated front student (`queue[0]`).
- **Concepts to Use:** `queue[0] = queue[1];`, `queue[1] = queue[2];`, `queue[2] = "";`
- **Helpful Hint:** Overwriting `queue[0]` with `queue[1]` effectively removes the served student from the line.
- **Expected Output:** Console shows `D001` being served, then shows `D002` moved to front.
- **Submission:** `ashley/week-4/serve_student.cpp`

---

### WEEK 5 — Manual Test Suite Execution
- [ ] **Task:** Write and execute 5 manual test cases for queue operations and record Pass/Fail results in a markdown table.
- **Goal:** Conduct systematic testing of system logic.
- **Requirements:**
  1. Test Case 1: Add Document Ticket (D001)
  2. Test Case 2: Add Tuition Ticket (F001)
  3. Test Case 3: Serve Document Ticket (D001 served, D002 next)
  4. Test Case 4: Serve Tuition Ticket (F001 served)
  5. Test Case 5: Empty Queue check
- **Concepts to Use:** Test Case ID, Action Input, Expected Result, Actual Result, Status (Pass/Fail)
- **Expected Output:** Completed Test Execution Report table document.
- **Submission:** `ashley/week-5/test_results.md`

---

### WEEK 6 — Final Test Report & Defense
- [ ] **Task:** Prepare final testing summary and 2-minute defense explanation of array-based FIFO queue storage and shifting.
- **Goal:** Present testing and array queue concept during defense.
- **Submission:** `ashley/week-6/final_test_report.md`
