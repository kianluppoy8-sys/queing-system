# SCHOOL QUEUING SYSTEM — 6-WEEK TEACHER-GUIDED TEAM TASK PLANNER

---

## 📋 TEACHER-STYLE INSTRUCTION RULE
* **NO SOLUTION CODE:** Task guides must **NEVER** provide copy-paste solution code or ready-made code snippets.
* **STUDENT OWNS THE CODE:** Team members must write their own code from scratch based on requirements and concepts.
* **INSTRUCTION STRUCTURE:** Every task provides:
  1. **Task Description:** What to create
  2. **Goal:** Why it matters
  3. **Requirements:** Minimum functional criteria
  4. **Concepts to Use:** Keywords/syntax tags (`cin`, `cout`, `switch`, `case`, `default`, `<h1>`, `<button>`, `padding`)
  5. **Helpful Hints:** Conceptual guidance (without code)
  6. **Expected Output:** Description of expected console/web behavior
  7. **Submission Path:** Folder & filename for submission

---

## 👥 TEAM ROLES & SCOPE OF WORK

### 📄 CRISHA — Papers, Flowcharts, & Presentation Slides
* **Role:** Project Documentation & Visuals
* **Focus:** Problem statement, system objectives, visual flowcharts, FIFO diagrams, draft/final documentation report, and final PowerPoint presentation slide deck.
* **Rule:** 🚫 **NO CODING REQUIRED.**

### 🎨 RAVEN — Student Panel Frontend (HTML + CSS)
* **Role:** Student Panel Frontend Developer
* **Focus:** HTML page structure & CSS styling for Student Panel (Category selection buttons, Queue ticket screen, waiting status, GREEN "NOW SERVING" status box).

### 🎨 HEART — Registrar / Cashier Panel Frontend (HTML + CSS)
* **Role:** Staff Panel Frontend Developer
* **Focus:** HTML page structure & CSS styling for Registrar and Cashier Panels (Active queue list view, NOW SERVING counter display, NEXT button, GREEN serving status box).

### 💻 RHIANNE — Basic Backend Concepts (C++)
* **Role:** Basic C++ Programming
* **Focus:** Console input/output (`cin`, `cout`), variables, selection logic (`if`, `else`, `switch`), and beginner ticket generator code exercises.

### 🧪 ASHLEY — Basic Backend Concepts & Testing
* **Role:** Basic C++ Arrays & System Testing
* **Focus:** C++ fixed arrays, loops (`for`, `while`), array element shifting (dequeuing), and creating/running manual test cases.

### ⚙️ PROJECT LEAD — Main Developer & Integrator
* **Role:** Core System Programming & Multi-Platform Integration
* **Focus:** Main C++ program, FIFO queue engine, Student & Staff panel implementation, CLI, Web application build, Desktop `.exe` executable, final integration, and testing.

---

# 📅 6-WEEK TASK SCHEDULE

---

## WEEK 1 — BASIC CODING & SETUP
**Goal:** Establish project documentation baseline, initial HTML panel structures, and basic C++ I/O.

### 📊 Week 1 Task Summary Table
| Member | Task | Technology | Expected Output File |
| :--- | :--- | :--- | :--- |
| **Crisha** | Write Problem Statement & System Objectives | Documentation / Paper | `crisha/week-1/problem_statement.md` |
| **Rhianne** | Write basic C++ console greeting program | C++ | `rhianne/week-1/hello_queue.cpp` |
| **Ashley** | Write basic C++ array storing queue IDs | C++ | `ashley/week-1/array_sample.cpp` |
| **Raven** | Create basic HTML Student Panel page | HTML | `raven/week-1/student_panel.html` |
| **Heart** | Create basic HTML Staff Panel page | HTML | `heart/week-1/staff_panel.html` |
| **Project Lead** | Setup project structure & main C++ CLI skeleton | C++ | `main/week-1/main_skeleton.cpp` |

---

### 🔹 Crisha — Week 1 Task Guide
* **Task:** Write the initial Problem Statement and System Overview documenting why a school queuing system is needed for Documents and Tuition/Fees.
* **Goal:** Define the background academic context and project purpose.
* **Requirements:**
  1. Explain why manual school lines cause long waiting times.
  2. Describe the Documents (Registrar) and Tuition/Fees (Cashier) categories.
* **Submission Path:** `crisha/week-1/problem_statement.md`

---

### 🔹 Rhianne — Week 1 Task Guide
* **Task:** Create a basic C++ console program that displays a welcome greeting for the School Queuing System.
* **Goal:** Practice basic C++ program structure and screen output.
* **Requirements:**
  1. Include standard input/output header library.
  2. Use standard namespace.
  3. Include a `main()` function.
  4. Print a short welcome message to the screen.
  5. End the program normally.
* **Concepts to Use:** `#include <iostream>`, `using namespace std;`, `main()`, `cout`, `endl`
* **Helpful Hint:** Think about how `cout` sends text to the console screen.
* **Expected Output:** Console displays: `Welcome to School Queuing System`.
* **Submission Path:** `rhianne/week-1/hello_queue.cpp`

---

### 🔹 Ashley — Week 1 Task Guide
* **Task:** Create a basic C++ program that declares a string array with 3 sample queue numbers and prints the first item.
* **Goal:** Learn how to declare a fixed list of strings and access the first position by index.
* **Requirements:**
  1. Include standard I/O and string libraries.
  2. Declare a string array holding 3 elements (`D001`, `D002`, `D003`).
  3. Print the first ticket number in the array (index 0).
* **Concepts to Use:** `string`, array square brackets `[]`, index `0`
* **Helpful Hint:** Remember that array indexing starts at `0`, not `1`.
* **Expected Output:** Console displays the first queue ticket number: `First in queue: D001`.
* **Submission Path:** `ashley/week-1/array_sample.cpp`

---

### 🔹 Raven — Week 1 Task Guide
* **Task:** Create a simple HTML Student Panel structure with a page heading and service choice buttons.
* **Goal:** Learn HTML page setup and button elements.
* **Requirements:**
  1. Include `<!DOCTYPE html>`, `<html>`, `<head>`, and `<body>`.
  2. Add a main heading for the Student Panel.
  3. Add two clickable buttons: one for Documents and one for Tuition / Fees.
* **Concepts to Use:** `<!DOCTYPE html>`, `<html>`, `<h2>`, `<button>`
* **Helpful Hint:** Use `<button>` tags inside the `<body>` to create clickable options.
* **Expected Output:** A simple web page displaying the panel heading and two service buttons.
* **Submission Path:** `raven/week-1/student_panel.html`

---

### 🔹 Heart — Week 1 Task Guide
* **Task:** Create a simple HTML Staff Panel structure for counter operators.
* **Goal:** Learn basic HTML layout for Registrar and Cashier window views.
* **Requirements:**
  1. Include standard HTML page tags.
  2. Add heading for Registrar & Cashier Staff Panel.
  3. Add text showing `Current Serving: None`.
  4. Add a button for calling the NEXT student.
* **Concepts to Use:** `<html>`, `<body>`, `<h2>`, `<p>`, `<button>`
* **Helpful Hint:** Structure your text and NEXT button using standard paragraph and button tags.
* **Expected Output:** A web page showing staff counter controls and a NEXT button.
* **Submission Path:** `heart/week-1/staff_panel.html`

---

### 🔹 Project Lead — Week 1 Task Guide
* **Task:** Initialize project codebase architecture and create main CLI entry point skeleton.
* **Goal:** Establish core repository structure for team module integration.
* **Expected Output:** Modular project directory structure and basic C++ CLI skeleton.
* **Submission Path:** `main/week-1/main_skeleton.cpp`

---

## WEEK 2 — LOGIC, FLOWCHARTS & BASIC CSS
**Goal:** Create system flowcharts, add CSS styling to HTML panels, and write C++ selection logic.

### 📊 Week 2 Task Summary Table
| Member | Task | Technology | Expected Output File |
| :--- | :--- | :--- | :--- |
| **Crisha** | Draw visual system flowchart (Ticket -> Wait -> Serve) | Flowchart Diagram | `crisha/week-2/system_flowchart.png` |
| **Rhianne** | C++ service selection menu using `switch` | C++ | `rhianne/week-2/service_selection.cpp` |
| **Ashley** | C++ array printing using a `for` loop | C++ | `ashley/week-2/display_array_loop.cpp` |
| **Raven** | Add CSS styling to Student Panel buttons | HTML / CSS | `raven/week-2/student_panel_styled.html` |
| **Heart** | Add CSS styling to Staff Panel & NEXT button | HTML / CSS | `heart/week-2/staff_panel_styled.html` |
| **Project Lead** | Implement C++ CLI menu navigation loop | C++ | `main/week-2/cli_menu_loop.cpp` |

---

### 🔹 Crisha — Week 2 Task Guide
* **Task:** Draw a simple visual system flowchart tracing a student from selecting a service to receiving a queue number and getting served.
* **Goal:** Graphically map out system decision paths.
* **Submission Path:** `crisha/week-2/system_flowchart.png`

---

### 🔹 Rhianne — Week 2 Task Guide
* **Task:** Create a C++ menu program that allows the user to pick between Documents (1) and Tuition / Fees (2).
* **Goal:** Practice console input reading and `switch` statement branch handling.
* **Requirements:**
  1. Display menu options for 1: Documents and 2: Tuition / Fees.
  2. Prompt the user for input and store it in an integer variable.
  3. Use a `switch` statement to check the input choice.
  4. Display which service category was selected.
  5. Include a `default` case for invalid menu numbers.
* **Concepts to Use:** `cin`, `switch`, `case`, `break`, `default`
* **Helpful Hint:** Remember that each `case` inside a `switch` statement requires a `break;` to prevent fall-through.
* **Expected Behavior:**
  * Input `1` → Displays selected Documents (Registrar)
  * Input `2` → Displays selected Tuition / Fees (Cashier)
  * Input `9` → Displays invalid choice message
* **Submission Path:** `rhianne/week-2/service_selection.cpp`

---

### 🔹 Ashley — Week 2 Task Guide
* **Task:** Create a C++ program that stores 3 queue numbers in an array and prints each element using a `for` loop.
* **Goal:** Master array traversal using a standard `for` loop.
* **Requirements:**
  1. Declare a string array containing 3 sample ticket numbers.
  2. Use a `for` loop iterating from index `0` up to `2`.
  3. Print each ticket number along with its position index.
* **Concepts to Use:** `string`, array `[]`, `for (int i = 0; i < 3; i++)`, `cout`
* **Helpful Hint:** Set your loop counter to start at `0` and continue while `i < 3`.
* **Expected Output:** Console displays:
  ```text
  Position 1: D001
  Position 2: D002
  Position 3: D003
  ```
* **Submission Path:** `ashley/week-2/display_array_loop.cpp`

---

### 🔹 Raven — Week 2 Task Guide
* **Task:** Add CSS styles to the Student Panel buttons to make them visually distinct and appealing.
* **Goal:** Learn basic CSS button properties (`background-color`, `color`, `padding`, `border-radius`).
* **Requirements:**
  1. Style the Documents button with a custom Blue background.
  2. Style the Tuition/Fees button with a custom Green background.
  3. Add padding around text inside buttons.
  4. Add rounded corners to buttons.
* **Concepts to Use:** `<style>`, `background-color`, `color`, `padding`, `border-radius`, `border: none`
* **Helpful Hint:** Use CSS class selectors (e.g., `.btn-docs`, `.btn-fees`) to style each button differently.
* **Expected Output:** Web page displaying two colorful, styled buttons side-by-side.
* **Submission Path:** `raven/week-2/student_panel_styled.html`

---

### 🔹 Heart — Week 2 Task Guide
* **Task:** Add CSS styles to the Staff Panel to highlight the `NOW SERVING` section and NEXT button.
* **Goal:** Build a clean counter display for staff operators.
* **Requirements:**
  1. Style a prominent `NOW SERVING` box with padding and background color.
  2. Style a large `NEXT STUDENT` button with bold text and custom background color.
* **Concepts to Use:** `<style>`, `background-color`, `padding`, `border-radius`, `text-align: center`
* **Helpful Hint:** Create a container `<div>` around the serving text and give it custom padding and background.
* **Expected Output:** Web page displaying a styled "NOW SERVING" box and bold NEXT button.
* **Submission Path:** `heart/week-2/staff_panel_styled.html`

---

### 🔹 Project Lead — Week 2 Task Guide
* **Task:** Implement C++ CLI menu navigation loop maintaining continuous execution until user exits.
* **Submission Path:** `main/week-2/cli_menu_loop.cpp`

---

## WEEK 3 — QUEUE CONCEPTS & TICKET DESIGNS
**Goal:** Illustrate FIFO queue concepts, create HTML ticket displays, and write C++ loop list displays.

### 📊 Week 3 Task Summary Table
| Member | Task | Technology | Expected Output File |
| :--- | :--- | :--- | :--- |
| **Crisha** | Create visual FIFO concept process diagram | Diagram Graphic | `crisha/week-3/fifo_diagram.png` |
| **Rhianne** | Write C++ queue ticket string generator (`D001...`) | C++ | `rhianne/week-3/number_generator.cpp` |
| **Ashley** | C++ active queue list display using `while` loop | C++ | `ashley/week-3/queue_list_display.cpp` |
| **Raven** | Create HTML Student Ticket receipt display | HTML / CSS | `raven/week-3/ticket_display.html` |
| **Heart** | Create HTML Registrar & Cashier queue list layout | HTML / CSS | `heart/week-3/waiting_queue_view.html` |
| **Project Lead** | Build C++ dual array storage (`D` & `F` queues) | C++ | `main/week-3/queue_storage.cpp` |

---

### 🔹 Crisha — Week 3 Task Guide
* **Task:** Create a clear visual diagram explaining the 3-step FIFO process (Step 1: Select Service -> Step 2: Wait -> Step 3: Serve).
* **Submission Path:** `crisha/week-3/fifo_diagram.png`

---

### 🔹 Rhianne — Week 3 Task Guide
* **Task:** Write a C++ program that generates ticket identifier strings (e.g., `D001`, `D002`) by combining a prefix string `'D'` with an integer counter.
* **Goal:** Learn how to format strings by appending integer count values.
* **Requirements:**
  1. Declare an integer ticket counter initialized to `1`.
  2. Print formatted ticket string combining prefix `D00` with the counter.
  3. Increment counter by `1`.
  4. Print the next generated ticket string.
* **Concepts to Use:** `int count = 1;`, `cout`, `count++`
* **Helpful Hint:** After printing ticket `D001`, use `count++` to increase counter value before printing ticket `D002`.
* **Expected Output:** Console displays:
  ```text
  Generated Ticket: D001
  Generated Ticket: D002
  ```
* **Submission Path:** `rhianne/week-3/number_generator.cpp`

---

### 🔹 Ashley — Week 3 Task Guide
* **Task:** Create a C++ program that displays all waiting queue items using a `while` loop.
* **Goal:** Practice `while` loop conditions with array indexing.
* **Requirements:**
  1. Declare a string array holding 4 waiting tickets (`D001`, `D002`, `D003`, `D004`).
  2. Initialize an index variable `i = 0`.
  3. Use a `while` loop that continues as long as `i` is less than array size (4).
  4. Display each ticket item and increment `i` inside the loop.
* **Concepts to Use:** `int i = 0;`, `while (i < 4)`, `i++`
* **Helpful Hint:** Make sure to increment `i++` inside the loop body so it doesn't loop infinitely.
* **Expected Output:** Console lists all 4 waiting queue numbers in order.
* **Submission Path:** `ashley/week-3/queue_list_display.cpp`

---

### 🔹 Raven — Week 3 Task Guide
* **Task:** Create an HTML/CSS Student Queue Ticket card UI showing ticket number `D001` and instructions.
* **Goal:** Build a visual paper-style ticket receipt layout.
* **Requirements:**
  1. Create a styled container `<div>` representing a ticket card.
  2. Add a dashed border and centered text alignment.
  3. Display ticket number `D001` in large text size.
  4. Add note: `Please wait for your number to be called`.
* **Concepts to Use:** `border: 2px dashed`, `text-align: center`, `font-size`, `padding`
* **Helpful Hint:** Use `border: 2px dashed #004488;` to give the container a ticket stub appearance.
* **Expected Output:** A styled paper ticket receipt card centered on the page.
* **Submission Path:** `raven/week-3/ticket_display.html`

---

### 🔹 Heart — Week 3 Task Guide
* **Task:** Create an HTML/CSS layout displaying active waiting queues for Registrar and Cashier windows.
* **Goal:** Build structured queue list displays for staff monitoring.
* **Requirements:**
  1. Create two side-by-side columns: `Registrar Queue` and `Cashier Queue`.
  2. List sample waiting ticket numbers under each column using unordered lists (`<ul>`, `<li>`).
* **Concepts to Use:** `display: inline-block` or flexbox, `width`, `<ul>`, `<li>`
* **Helpful Hint:** Use `display: inline-block; width: 45%;` on column containers to place them side-by-side.
* **Expected Output:** Web page displaying two columns for Registrar and Cashier waiting lines.
* **Submission Path:** `heart/week-3/waiting_queue_view.html`

---

### 🔹 Project Lead — Week 3 Task Guide
* **Task:** Build separate array storage modules in C++ for `documentsQueue[50]` and `feesQueue[50]`.
* **Submission Path:** `main/week-3/queue_storage.cpp`

---

## WEEK 4 — ADDING, SERVING & GREEN STATUS
**Goal:** Build GREEN serving status in HTML, draft project documentation, and complete CLI queue operations.

### 📊 Week 4 Task Summary Table
| Member | Task | Technology | Expected Output File |
| :--- | :--- | :--- | :--- |
| **Crisha** | Compile mid-project draft documentation report | Documentation Paper | `crisha/week-4/draft_documentation.md` |
| **Rhianne** | Create C++ `addStudentToQueue()` function snippet | C++ | `rhianne/week-4/add_student.cpp` |
| **Ashley** | C++ `serveNextStudent()` array shifting snippet | C++ | `ashley/week-4/serve_student.cpp` |
| **Raven** | Create Student Panel HTML with GREEN status box | HTML / CSS | `raven/week-4/student_panel_green_status.html` |
| **Heart** | Create Staff Panel HTML with NEXT button action | HTML / CSS / JS | `heart/week-4/staff_panel_next_action.html` |
| **Project Lead** | Complete functional C++ CLI queuing application | C++ | `main/week-4/cli_queuing_system.cpp` |

---

### 🔹 Crisha — Week 4 Task Guide
* **Task:** Compile all written materials (problem statement, flowchart, FIFO explanation) into a structured draft documentation report.
* **Submission Path:** `crisha/week-4/draft_documentation.md`

---

### 🔹 Rhianne — Week 4 Task Guide
* **Task:** Create a C++ function `addStudentToQueue()` that accepts a service type integer and prints ticket addition confirmation.
* **Goal:** Practice writing basic C++ functions with parameters.
* **Requirements:**
  1. Define function `void addStudent(int type)`.
  2. If `type == 1`, display `Generated Ticket: D001 (Documents)`.
  3. If `type == 2`, display `Generated Ticket: F001 (Tuition / Fees)`.
  4. Call the function twice from `main()` to test both options.
* **Concepts to Use:** `void functionName(int param)`, `if/else`, function call inside `main()`
* **Helpful Hint:** Declare your function above `main()` so compiler recognizes it.
* **Expected Output:** Console displays ticket generation messages for both categories.
* **Submission Path:** `rhianne/week-4/add_student.cpp`

---

### 🔹 Ashley — Week 4 Task Guide
* **Task:** Create a C++ program demonstrating serving a student by shifting array elements left by 1 position (FIFO dequeuing).
* **Goal:** Understand how array elements move forward when the front item is served.
* **Requirements:**
  1. Start with an array `queue[3] = {"D001", "D002", "D003"}`.
  2. Print the currently served student (`queue[0]`).
  3. Shift elements: move element index `1` to index `0`, index `2` to index `1`, and clear index `2`.
  4. Print updated front student (`queue[0]`).
* **Concepts to Use:** `queue[0] = queue[1];`, `queue[1] = queue[2];`, `queue[2] = "";`
* **Helpful Hint:** Overwriting `queue[0]` with `queue[1]` effectively removes the served student from the line.
* **Expected Output:** Console shows `D001` being served, then shows `D002` moved to front.
* **Submission Path:** `ashley/week-4/serve_student.cpp`

---

### 🔹 Raven — Week 4 Task Guide
* **Task:** Create a Student Panel HTML page displaying a bright GREEN status box when the student's ticket is called.
* **Goal:** Highlight active ticket calling using bright GREEN visual styling.
* **Requirements:**
  1. Create a large status box container `<div>`.
  2. Give the box a bright GREEN background color (`#28a745`) and white text.
  3. Display message: `NOW SERVING: D001 - Please proceed to Window 1`.
* **Concepts to Use:** `background-color: #28a745`, `color: white`, `padding: 25px`, `border-radius`
* **Helpful Hint:** Use a bright green hex code like `#28a745` for the background.
* **Expected Output:** A vibrant GREEN status box informing student to proceed to counter.
* **Submission Path:** `raven/week-4/student_panel_green_status.html`

---

### 🔹 Heart — Week 4 Task Guide
* **Task:** Add a simple JavaScript function to Staff Panel so clicking the `NEXT` button updates displayed `NOW SERVING` number from `D001` to `D002`.
* **Goal:** Practice updating webpage text using beginner JavaScript.
* **Requirements:**
  1. Add `<button onclick="nextStudent()">NEXT</button>`.
  2. Write a `<script>` tag with function `nextStudent()`.
  3. Inside function, use `document.getElementById("serving").innerHTML = "D002"`.
* **Concepts to Use:** `onclick="functionName()"`, `<script>`, `document.getElementById("id").innerHTML`
* **Helpful Hint:** Make sure the element displaying the ticket number has `id="serving"`.
* **Expected Output:** Clicking NEXT button updates displayed ticket number from D001 to D002.
* **Submission Path:** `heart/week-4/staff_panel_next_action.html`

---

### 🔹 Project Lead — Week 4 Task Guide
* **Task:** Complete functional C++ CLI queuing application integrating Add, Display, and Serve features.
* **Submission Path:** `main/week-4/cli_queuing_system.cpp`

---

## WEEK 5 — TESTING & DOCUMENTATION POLISH
**Goal:** Execute manual system testing, refine HTML/CSS panels, and build Web & Desktop `.exe` applications.

### 📊 Week 5 Task Summary Table
| Member | Task | Technology | Expected Output File |
| :--- | :--- | :--- | :--- |
| **Crisha** | Polish project documentation report & add visuals | Documentation Paper | `crisha/week-5/polished_documentation.md` |
| **Rhianne** | Add C++ input validation handling for menu choices | C++ | `rhianne/week-5/validated_input.cpp` |
| **Ashley** | Execute 5 manual test cases & record Pass/Fail results | Testing Report | `ashley/week-5/test_results.md` |
| **Raven** | Improve Student Panel HTML/CSS layout & interaction | HTML / CSS / JS | `raven/week-5/student_panel_interactive.html` |
| **Heart** | Improve Staff Panel HTML/CSS layout & interaction | HTML / CSS / JS | `heart/week-5/staff_panel_interactive.html` |
| **Project Lead** | Build Web version & Desktop (.exe) application builds | C++ / HTML / JS | `main/week-5/desktop_and_web_builds/` |

---

### 🔹 Crisha — Week 5 Task Guide
* **Task:** Polish draft documentation report, organize headings, format sections, and insert visual flowchart graphics.
* **Submission Path:** `crisha/week-5/polished_documentation.md`

---

### 🔹 Rhianne — Week 5 Task Guide
* **Task:** Add input validation loop in C++ so entering menu numbers outside 1 or 2 prompts user to re-enter valid choice.
* **Goal:** Improve user input reliability using `while` loop validation.
* **Requirements:**
  1. Prompt user for input choice (1 or 2).
  2. Use a `while` loop that checks `while(choice != 1 && choice != 2)`.
  3. Inside loop, display `Invalid input, try again:` and re-read `cin >> choice`.
* **Concepts to Use:** `while(choice != 1 && choice != 2)`, `cin`, `cout`
* **Helpful Hint:** Loop continues asking for input until user enters either 1 or 2.
* **Expected Behavior:** Program repeatedly asks for input until valid 1 or 2 is entered.
* **Submission Path:** `rhianne/week-5/validated_input.cpp`

---

### 🔹 Ashley — Week 5 Task Guide
* **Task:** Write and execute 5 manual test cases for queue operations and record Pass/Fail results in a markdown table.
* **Goal:** Conduct systematic testing of system logic.
* **Requirements:**
  1. Test Case 1: Add Document Ticket (D001)
  2. Test Case 2: Add Tuition Ticket (F001)
  3. Test Case 3: Serve Document Ticket (D001 served, D002 next)
  4. Test Case 4: Serve Tuition Ticket (F001 served)
  5. Test Case 5: Empty Queue check
* **Concepts to Use:** Test Case ID, Action Input, Expected Result, Actual Result, Status (Pass/Fail)
* **Expected Output:** Completed Test Execution Report table document.
* **Submission Path:** `ashley/week-5/test_results.md`

---

### 🔹 Raven — Week 5 Task Guide
* **Task:** Add simple JavaScript to Student Panel so clicking "Documents" generates "D001" and clicking "Tuition" generates "F001".
* **Goal:** Make Student Panel dynamically display generated ticket.
* **Requirements:**
  1. Add `onclick` attributes to buttons.
  2. Write simple JavaScript functions updating ticket display element.
* **Concepts to Use:** `onclick`, `document.getElementById().innerHTML`
* **Expected Output:** Interactive Student Panel HTML page generating ticket numbers on click.
* **Submission Path:** `raven/week-5/student_panel_interactive.html`

---

### 🔹 Heart — Week 5 Task Guide
* **Task:** Add simple JavaScript to Staff Panel allowing switching between Registrar (D) and Cashier (F) queue views.
* **Goal:** Enable multi-window staff control interface.
* **Requirements:**
  1. Add tab/buttons for Registrar View and Cashier View.
  2. Use JS function to show/hide corresponding queue list containers.
* **Concepts to Use:** `onclick`, `element.style.display = 'block'` / `'none'`
* **Expected Output:** Interactive Staff Panel HTML page switching between counter views.
* **Submission Path:** `heart/week-5/staff_panel_interactive.html`

---

### 🔹 Project Lead — Week 5 Task Guide
* **Task:** Build standalone Desktop `.exe` application bundle and Web application build.
* **Submission Path:** `main/week-5/desktop_and_web_builds/`

---

## WEEK 6 — FINALIZATION & PRESENTATION
**Goal:** Final paper, PowerPoint slide deck, multi-platform software delivery, and presentation defense rehearsal.

### 📊 Week 6 Task Summary Table
| Member | Task | Technology | Expected Output File |
| :--- | :--- | :--- | :--- |
| **Crisha** | Final Written Paper & Presentation Slide Deck (PPT) | Paper (PDF) & PPTX | `crisha/week-6/Final_Paper.pdf` & `Presentation_Slides.pptx` |
| **Rhianne** | Final C++ code explanation & 2-min defense script | C++ / Script | `rhianne/week-6/final_code_explanation.cpp` |
| **Ashley** | Final testing summary & 2-min FIFO defense script | Testing / Script | `ashley/week-6/final_test_report.md` |
| **Raven** | Final Student Panel HTML/CSS page & presentation material | HTML / CSS / PPT | `raven/week-6/final_student_panel.html` |
| **Heart** | Final Staff Panel HTML/CSS page & presentation material | HTML / CSS / PPT | `heart/week-6/final_staff_panel.html` |
| **Project Lead** | Final CLI, Desktop (.exe), & Web system integration | C++ / Multi | `main/week-6/final_integrated_system/` |

---

### 🔹 Crisha — Week 6 Task Guide
* **Task:** Finalize complete Project Documentation Paper and prepare presentation slide deck template for team defense.
* **Submission Path:** `crisha/week-6/Final_Paper.pdf` & `crisha/week-6/Presentation_Slides.pptx`

---

### 🔹 Rhianne — Week 6 Task Guide
* **Task:** Prepare commented C++ code sample and 2-minute defense explanation of `cin`, `cout`, and `switch` statements used.
* **Submission Path:** `rhianne/week-6/final_code_explanation.cpp`

---

### 🔹 Ashley — Week 6 Task Guide
* **Task:** Prepare final testing summary and 2-minute defense explanation of array-based FIFO queue storage and shifting.
* **Submission Path:** `ashley/week-6/final_test_report.md`

---

### 🔹 Raven — Week 6 Task Guide
* **Task:** Finalize Student Panel HTML/CSS page layout and prepare 2-minute defense demonstration of ticket generation and GREEN status.
* **Submission Path:** `raven/week-6/final_student_panel.html`

---

### 🔹 Heart — Week 6 Task Guide
* **Task:** Finalize Staff Panel HTML/CSS page layout and prepare 2-minute defense demonstration of NEXT button workflows.
* **Submission Path:** `heart/week-6/final_staff_panel.html`

---

### 🔹 Project Lead — Week 6 Task Guide
* **Task:** Deliver final integrated C++ CLI, Desktop `.exe`, and Web applications, run full system validation, and conduct team dry-run defense.
* **Submission Path:** `main/week-6/final_integrated_system/`
