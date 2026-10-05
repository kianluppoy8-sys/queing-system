# RAVEN — WEEKLY CODING TASK TRACKER
# GOODLUCK sabi ng leader nyong si dwight ramos

**Role:** Student Panel Frontend (Basic HTML & Basic CSS)  
**Project:** School Queuing System (6-Week Task Planner)  
**Instruction Rule:** 🎓 Teacher-style task guides (no direct solution code provided).

---

## 📌 ROLE RESPONSIBILITIES
- Build basic HTML page structures for the Student Panel.
- Apply basic CSS styling for category selection buttons, ticket displays, and waiting screens.
- Implement GREEN visual status box states for active calling.
- Add simple JavaScript for button click ticket display interactions.
- Present the Student Panel HTML/CSS layout during final presentation defense.

---

## 📅 6-WEEK CODING TASK SCHEDULE

### WEEK 1 — Basic HTML Student Panel Structure
- [ ] **Task:** Create a simple HTML Student Panel structure with a page heading and service choice buttons.
- **Goal:** Learn HTML page setup and button elements.
- **Requirements:**
  1. Include `<!DOCTYPE html>`, `<html>`, `<head>`, and `<body>`.
  2. Add a main heading for the Student Panel.
  3. Add two clickable buttons: one for Documents and one for Tuition / Fees.
- **Concepts to Use:** `<!DOCTYPE html>`, `<html>`, `<h2>`, `<button>`
- **Helpful Hint:** Use `<button>` tags inside the `<body>` to create clickable options.
- **Expected Output:** A simple web page displaying the panel heading and two service buttons.
- **Submission:** `raven/week-1/student_panel.html`

---

### WEEK 2 — Styled Student Panel Buttons (CSS)
- [ ] **Task:** Add CSS styles to the Student Panel buttons to make them visually distinct and appealing.
- **Goal:** Learn basic CSS button properties (`background-color`, `color`, `padding`, `border-radius`).
- **Requirements:**
  1. Style the Documents button with a custom Blue background.
  2. Style the Tuition/Fees button with a custom Green background.
  3. Add padding around text inside buttons.
  4. Add rounded corners to buttons.
- **Concepts to Use:** `<style>`, `background-color`, `color`, `padding`, `border-radius`, `border: none`
- **Helpful Hint:** Use CSS class selectors (e.g., `.btn-docs`, `.btn-fees`) to style each button differently.
- **Expected Output:** Web page displaying two colorful, styled buttons side-by-side.
- **Submission:** `raven/week-2/student_panel_styled.html`

---

### WEEK 3 — Student Queue Ticket Screen HTML/CSS
- [ ] **Task:** Create an HTML/CSS Student Queue Ticket card UI showing ticket number `D001` and instructions.
- **Goal:** Build a visual paper-style ticket receipt layout.
- **Requirements:**
  1. Create a styled container `<div>` representing a ticket card.
  2. Add a dashed border and centered text alignment.
  3. Display ticket number `D001` in large text size.
  4. Add note: `Please wait for your number to be called`.
- **Concepts to Use:** `border: 2px dashed`, `text-align: center`, `font-size`, `padding`
- **Helpful Hint:** Use `border: 2px dashed #004488;` to give the container a ticket stub appearance.
- **Expected Output:** A styled paper ticket receipt card centered on the page.
- **Submission:** `raven/week-3/ticket_display.html`

---

### WEEK 4 — GREEN "NOW SERVING" Status Box
- [ ] **Task:** Create a Student Panel HTML page displaying a bright GREEN status box when the student's ticket is called.
- **Goal:** Highlight active ticket calling using bright GREEN visual styling.
- **Requirements:**
  1. Create a large status box container `<div>`.
  2. Give the box a bright GREEN background color (`#28a745`) and white text.
  3. Display message: `NOW SERVING: D001 - Please proceed to Window 1`.
- **Concepts to Use:** `background-color: #28a745`, `color: white`, `padding: 25px`, `border-radius`
- **Helpful Hint:** Use a bright green hex code like `#28a745` for the background.
- **Expected Output:** A vibrant GREEN status box informing student to proceed to counter.
- **Submission:** `raven/week-4/student_panel_green_status.html`

---

### WEEK 5 — Interactive Student Panel Page
- [ ] **Task:** Add simple JavaScript to Student Panel so clicking "Documents" generates "D001" and clicking "Tuition" generates "F001".
- **Goal:** Make Student Panel dynamically display generated ticket.
- **Requirements:**
  1. Add `onclick` attributes to buttons.
  2. Write simple JavaScript functions updating ticket display element.
- **Concepts to Use:** `onclick`, `document.getElementById().innerHTML`
- **Expected Output:** Interactive Student Panel HTML page generating ticket numbers on click.
- **Submission:** `raven/week-5/student_panel_interactive.html`

---

### WEEK 6 — Final Student Panel Page & Presentation Material
- [ ] **Task:** Finalize Student Panel HTML/CSS layout and prepare 2-minute defense demonstration.
- **Goal:** Deliver production-ready Student Panel page.
- **Submission:** `raven/week-6/final_student_panel.html`
