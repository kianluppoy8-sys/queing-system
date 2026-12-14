# School Queuing System — Defense Presentation

`School_Queuing_System_Presentation.pptx` has 17 slides in 16:9. It covers the
CLI edition, meaning `student_panel.exe`, `staff_panel.exe`, the
`display_panel.exe` Live Counter Display, and four counters. All three
programs share the `queue_data.txt` file.

## Slides

1. Title and members
2. Statement of the Problem: general statement
3. Statement of the Problem: the four specific problems
4. Objectives: general and the four specific objectives
5. Problem → objective → feature mapping
6. System overview: 3 programs, 4 counters (SD / SF / CD / CF), the shared file
7. Flowchart: student panel (take a ticket, check status)
8. Flowchart: staff panel (NEXT / COMPLETE)
9. FIFO concept: First In, First Out, with four independent queues
10. How FIFO works in the array (animated GIF, REAR = `totalIssued`, FRONT = `firstWaiting()`)
11. FIFO trace: `queue_data.txt` after each action
12. FIFO in the code: `takeTicket()`, `firstWaiting()`, `callNext()`
13. Live Counter Display screenshot
14. Panel questions 1/3: design
15. Panel questions 2/3: how it works
16. Panel questions 3/3: edge cases and limitations
17. Conclusion / Questions

Each slide has a script in its speaker notes. On the panel-question slides,
the notes also carry a follow-up line ("If they ask more: …").

## Files

| File | What it is |
|---|---|
| `make_gifs.py` | Draws `flow_student.png`, `flow_staff.png`, `fifo.gif` (+ `fifo_still.png`) |
| `make_pptx.py` | Builds the .pptx from those images and `live_display.png` |
| `live_display.png` | Screenshot of `display_panel.exe` |
| `deck.html` | Old browser deck from the desktop edition (outdated) |

Regenerate with:

```bash
python make_gifs.py
python make_pptx.py
```
