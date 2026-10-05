# HEART — WEEKLY CODING TASK TRACKER
# GOODLUCK sabi ng leader nyong si dwight ramos

**Role:** Registrar & Cashier Panel Frontend (Basic HTML & Basic CSS)  
**Project:** School Queuing System (6-Week Task Planner)  
**Instruction Rule:** 🎓 Teacher-style task guides (no direct solution code provided).

---

## 📌 ROLE RESPONSIBILITIES
- Build basic HTML page structures for Registrar and Cashier Staff Panels.
- Apply basic CSS styling for active queue lists, counter windows, and control buttons.
- Implement `NEXT` button controls and `NOW SERVING` counter sections.
- Add simple JavaScript for NEXT button click interactions.
- Present Staff Panel HTML/CSS layout during final presentation defense.

---

## 📅 6-WEEK CODING TASK SCHEDULE

### WEEK 1 — Basic HTML Staff Panel Structure
- [ ] **Task:** Create a simple HTML Staff Panel structure for counter operators.
- **Goal:** Learn basic HTML layout for Registrar and Cashier window views.
- **Requirements:**
  1. Include standard HTML page tags.
  2. Add heading for Registrar & Cashier Staff Panel.
  3. Add text showing `Current Serving: None`.
  4. Add a button for calling the NEXT student.
- **Concepts to Use:** `<html>`, `<body>`, `<h2>`, `<p>`, `<button>`
- **Helpful Hint:** Structure your text and NEXT button using standard paragraph and button tags.
- **Expected Output:** A web page showing staff counter controls and a NEXT button.
- **Submission:** `heart/week-1/staff_panel.html`

---

### WEEK 2 — Styled Staff Counter Panel (CSS)
- [ ] **Task:** Add CSS styles to the Staff Panel to highlight the `NOW SERVING` section and NEXT button.
- **Goal:** Build a clean counter display for staff operators.
- **Requirements:**
  1. Style a prominent `NOW SERVING` box with padding and background color.
  2. Style a large `NEXT STUDENT` button with bold text and custom background color.
- **Concepts to Use:** `<style>`, `background-color`, `padding`, `border-radius`, `text-align: center`
- **Helpful Hint:** Create a container `<div>` around the serving text and give it custom padding and background.
- **Expected Output:** Web page displaying a styled "NOW SERVING" box and bold NEXT button.
- **Submission:** `heart/week-2/staff_panel_styled.html`

---

### WEEK 3 — Registrar & Cashier Queue List View HTML/CSS
- [ ] **Task:** Create an HTML/CSS layout displaying active waiting queues for Registrar and Cashier windows.
- **Goal:** Build structured queue list displays for staff monitoring.
- **Requirements:**
  1. Create two side-by-side columns: `Registrar Queue` and `Cashier Queue`.
  2. List sample waiting ticket numbers under each column using unordered lists (`<ul>`, `<li>`).
- **Concepts to Use:** `display: inline-block` or flexbox, `width`, `<ul>`, `<li>`
- **Helpful Hint:** Use `display: inline-block; width: 45%;` on column containers to place them side-by-side.
- **Expected Output:** Web page displaying two columns for Registrar and Cashier waiting lines.
- **Submission:** `heart/week-3/waiting_queue_view.html`

---

### WEEK 4 — Interactive NEXT Button Action (Simple JS)
- [ ] **Task:** Add a simple JavaScript function to Staff Panel so clicking the `NEXT` button updates displayed `NOW SERVING` number from `D001` to `D002`.
- **Goal:** Practice updating webpage text using beginner JavaScript.
- **Requirements:**
  1. Add `<button onclick="nextStudent()">NEXT</button>`.
  2. Write a `<script>` tag with function `nextStudent()`.
  3. Inside function, use `document.getElementById("serving").innerHTML = "D002"`.
- **Concepts to Use:** `onclick="functionName()"`, `<script>`, `document.getElementById("id").innerHTML`
- **Helpful Hint:** Make sure the element displaying the ticket number has `id="serving"`.
- **Expected Output:** Clicking NEXT button updates displayed ticket number from D001 to D002.
- **Submission:** `heart/week-4/staff_panel_next_action.html`

---

### WEEK 5 — Multi-Window Staff Queue Switcher
- [ ] **Task:** Add simple JavaScript to Staff Panel allowing switching between Registrar (D) and Cashier (F) queue views.
- **Goal:** Enable multi-window staff control interface.
- **Requirements:**
  1. Add tab/buttons for Registrar View and Cashier View.
  2. Use JS function to show/hide corresponding queue list containers.
- **Concepts to Use:** `onclick`, `element.style.display = 'block'` / `'none'`
- **Expected Output:** Interactive Staff Panel HTML page switching between counter views.
- **Submission:** `heart/week-5/staff_panel_interactive.html`

---

### WEEK 6 — Final Staff Panel Page & Presentation Material
- [ ] **Task:** Finalize Staff Panel HTML/CSS layout and prepare 2-minute defense demonstration.
- **Goal:** Deliver production-ready Staff Panel page.
- **Submission:** `heart/week-6/final_staff_panel.html`
