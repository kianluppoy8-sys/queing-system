"""Builds School_Queuing_System_Presentation.pptx.

Coverage: statement of the problem, objectives, flowcharts, FIFO
(concept, arrays, step-by-step trace, code), the live display, and
the questions the panel is likely to ask.

Run:  python make_gifs.py   (diagrams)
      python make_pptx.py   (deck)
"""
from pathlib import Path

from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.enum.shapes import MSO_SHAPE, MSO_CONNECTOR
from pptx.oxml import parse_xml
from pptx.oxml.ns import nsdecls, qn
from lxml import etree

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "School_Queuing_System_Presentation.pptx"

SW, SH = 13.333, 7.5

PAPER = RGBColor.from_string("F0EEE6")
WHITE = RGBColor.from_string("FBFAF7")
SAND = RGBColor.from_string("ECE7DB")
INK = RGBColor.from_string("141413")
MUTED = RGBColor.from_string("5E5A52")
FAINT = RGBColor.from_string("8A857B")
LINE = RGBColor.from_string("D9D4C5")
ACCENT = RGBColor.from_string("C15F3C")
ACCENT_BG = RGBColor.from_string("F6E7DF")
AMBER = RGBColor.from_string("A16207")
AMBER_BG = RGBColor.from_string("F7EEDB")
GREEN = RGBColor.from_string("3F6B4F")
GREEN_BG = RGBColor.from_string("E7F0E9")

CODE_BG = RGBColor.from_string("262523")
CODE_TEXT = RGBColor.from_string("EDE9DF")
CODE_MUTED = RGBColor.from_string("9C978C")
CODE_KEY = RGBColor.from_string("D9A27C")
CODE_STR = RGBColor.from_string("E0B080")

SERIF = "Georgia"
SANS = "Segoe UI"
MONO = "Consolas"

prs = Presentation()
prs.slide_width = Inches(SW)
prs.slide_height = Inches(SH)


# ============================================================
#  Helpers
# ============================================================
def fade(slide):
    xml = '<p:transition %s spd="slow"><p:fade/></p:transition>' % nsdecls("p")
    slide.element.insert_element_before(parse_xml(xml), "p:clrMapOvr")


def animations(slide, shapes, step=90, duration=420):
    """Fade the given shapes in one after another when the slide opens."""
    effects = []
    eid = 5
    for i, shp in enumerate(shapes):
        sid = shp.shape_id
        effects.append(
            '<p:par><p:cTn id="%d" presetID="10" presetClass="entr" presetSubtype="0" '
            'fill="hold" grpId="0" nodeType="afterEffect"><p:stCondLst><p:cond delay="%d"/>'
            '</p:stCondLst><p:childTnLst><p:set><p:cBhvr><p:cTn id="%d" dur="1" fill="hold">'
            '<p:stCondLst><p:cond delay="0"/></p:stCondLst></p:cTn><p:tgtEl>'
            '<p:spTgt spid="%d"/></p:tgtEl><p:attrNameLst><p:attrName>style.visibility'
            '</p:attrName></p:attrNameLst></p:cBhvr><p:to><p:strVal val="visible"/></p:to>'
            '</p:set><p:animEffect transition="in" filter="fade"><p:cBhvr><p:cTn id="%d" '
            'dur="%d"/><p:tgtEl><p:spTgt spid="%d"/></p:tgtEl></p:cBhvr></p:animEffect>'
            '</p:childTnLst></p:cTn></p:par>' % (eid, i * step, eid + 1, sid, eid + 2, duration, sid)
        )
        eid += 3

    xml = (
        '<p:timing %s><p:tnLst><p:par><p:cTn id="1" dur="indefinite" restart="never" '
        'nodeType="tmRoot"><p:childTnLst><p:seq concurrent="1" nextAc="seek"><p:cTn id="2" '
        'dur="indefinite" nodeType="mainSeq"><p:childTnLst><p:par><p:cTn id="3" fill="hold">'
        '<p:stCondLst><p:cond delay="0"/></p:stCondLst><p:childTnLst><p:par><p:cTn id="4" '
        'fill="hold"><p:stCondLst><p:cond delay="0"/></p:stCondLst><p:childTnLst>%s'
        '</p:childTnLst></p:cTn></p:par></p:childTnLst></p:cTn></p:par></p:childTnLst></p:cTn>'
        '<p:prevCondLst><p:cond evt="onPrev" delay="0"><p:tgtEl><p:sldTgt/></p:tgtEl></p:cond>'
        '</p:prevCondLst><p:nextCondLst><p:cond evt="onNext" delay="0"><p:tgtEl><p:sldTgt/>'
        '</p:tgtEl></p:cond></p:nextCondLst></p:seq></p:childTnLst></p:cTn></p:par></p:tnLst>'
        '</p:timing>' % (nsdecls("p"), "".join(effects))
    )
    slide.element.insert_element_before(parse_xml(xml), "p:clrMapOvr")


def rect(slide, x, y, w, h, fill=WHITE, line=LINE, shape=MSO_SHAPE.RECTANGLE,
         radius=0.0, line_w=1.0):
    shp = slide.shapes.add_shape(shape, Inches(x), Inches(y), Inches(w), Inches(h))
    if fill is None:
        shp.fill.background()
    else:
        shp.fill.solid()
        shp.fill.fore_color.rgb = fill
    if line is None:
        shp.line.fill.background()
    else:
        shp.line.color.rgb = line
        shp.line.width = Pt(line_w)
    shp.shadow.inherit = False
    if shape == MSO_SHAPE.ROUNDED_RECTANGLE:
        shp.adjustments[0] = radius
    return shp


def text(slide, x, y, w, h, content, size=16, color=INK, bold=False,
         align=PP_ALIGN.LEFT, anchor=MSO_ANCHOR.TOP, spacing=1.0, font=SANS,
         italic=False):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.word_wrap = True
    tf.margin_left = tf.margin_right = tf.margin_top = tf.margin_bottom = 0
    tf.vertical_anchor = anchor
    paragraphs = [content] if isinstance(content, str) else content
    for i, value in enumerate(paragraphs):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.alignment = align
        p.line_spacing = spacing
        p.space_before = p.space_after = Pt(0)
        run = p.add_run()
        run.text = value
        run.font.name = font
        run.font.size = Pt(size)
        run.font.bold = bold
        run.font.italic = italic
        run.font.color.rgb = color
    return box


def rich(slide, x, y, w, h, paragraphs, size=15, spacing=1.1, font=SANS,
         align=PP_ALIGN.LEFT, after=0):
    """paragraphs = [[(text, color, bold), ...], ...]"""
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.word_wrap = True
    tf.margin_left = tf.margin_right = tf.margin_top = tf.margin_bottom = 0
    for i, segments in enumerate(paragraphs):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.alignment = align
        p.line_spacing = spacing
        p.space_before = Pt(0)
        p.space_after = Pt(after)
        for value, col, bold in segments:
            run = p.add_run()
            run.text = value
            run.font.name = font
            run.font.size = Pt(size)
            run.font.bold = bold
            run.font.color.rgb = col
    return box


def rule(slide, x1, y1, x2, y2, color=LINE, width=0.75):
    line = slide.shapes.add_connector(MSO_CONNECTOR.STRAIGHT, Inches(x1), Inches(y1),
                                      Inches(x2), Inches(y2))
    line.line.color.rgb = color
    line.line.width = Pt(width)
    return line


def arrow(slide, x1, y1, x2, y2, color=FAINT, width=1.25):
    conn = rule(slide, x1, y1, x2, y2, color, width)
    ln = conn.line._get_or_add_ln()
    tail = etree.SubElement(ln, qn("a:tailEnd"))
    tail.set("type", "triangle")
    tail.set("w", "med")
    tail.set("len", "med")
    return conn


def code_block(slide, x, y, w, h, lines, size=9.5):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.word_wrap = False
    tf.margin_left = tf.margin_right = tf.margin_top = tf.margin_bottom = 0
    for i, segments in enumerate(lines):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.line_spacing = 1.18
        p.space_before = p.space_after = Pt(0)
        for value, col in segments:
            run = p.add_run()
            run.text = value
            run.font.name = MONO
            run.font.size = Pt(size)
            run.font.color.rgb = col
    return box


def new_slide(note=""):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    fill = slide.background.fill
    fill.solid()
    fill.fore_color.rgb = PAPER
    rect(slide, 0.3, 0.3, SW - 0.6, SH - 0.6, None, RGBColor.from_string("E2DCCF"), line_w=0.75)
    if note:
        slide.notes_slide.notes_text_frame.text = note
    fade(slide)
    return slide


def header(slide, label, title, lead=""):
    """Section label, serif title, accent bar and an optional lead line."""
    shapes = []
    rect(slide, 0.9, 0.62, 0.075, 0.075, ACCENT, line=None)
    shapes.append(text(slide, 1.1, 0.55, 8.0, 0.25, label.upper(), size=9.5, color=MUTED, bold=True))
    shapes.append(text(slide, 0.9, 0.88, 11.6, 0.8, title, size=32, bold=True, font=SERIF, spacing=0.98))
    rect(slide, 0.9, 1.6, 0.9, 0.03, ACCENT, line=None)
    if lead:
        shapes.append(text(slide, 0.9, 1.75, 11.3, 0.4, lead, size=13, color=MUTED, spacing=1.15))
    return shapes


def footer(slide, number):
    rect(slide, 0.9, 7.12, 0.055, 0.055, ACCENT, line=None)
    text(slide, 1.08, 7.07, 5.0, 0.2, "School Queuing System  ·  Final Project Defense", size=8, color=FAINT)
    text(slide, SW - 1.5, 7.07, 0.6, 0.2, str(number), size=8, color=FAINT, align=PP_ALIGN.RIGHT)


def chip(slide, x, y, label, fill, line, color, w=0.95, h=0.4, size=11):
    r = rect(slide, x, y, w, h, fill, line, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.18, line_w=1.0)
    text(slide, x, y, w, h, label, size=size, color=color, bold=True, font=MONO,
         align=PP_ALIGN.CENTER, anchor=MSO_ANCHOR.MIDDLE)
    return r


slide_no = 0


def done(slide, shapes, step=90):
    global slide_no
    slide_no += 1
    animations(slide, shapes, step=step)
    footer(slide, slide_no)


# ============================================================
# 1 - TITLE
# ============================================================
s = new_slide(
    "Good morning. We are presenting the School Queuing System, our final project for IT 102, "
    "Integrative Programming 1. It replaces the physical lines at the Registrar and Cashier with "
    "numbered tickets that are served first come, first served, for both SHS and College students.")
a = []
a.append(text(s, 0.9, 0.55, 8.0, 0.25, "IT 102  ·  INTEGRATIVE PROGRAMMING 1  ·  FINAL PROJECT DEFENSE",
              size=9.5, color=MUTED, bold=True))
a.append(rich(s, 0.9, 1.35, 7.4, 1.9, [
    [("A fair line,", INK, True)],
    [("without the line.", ACCENT, True)],
], size=52, spacing=1.0, font=SERIF))
a.append(rect(s, 0.92, 3.2, 1.5, 0.045, ACCENT, line=None))
a.append(text(s, 0.9, 3.45, 6.9, 1.0,
              "School Queuing System: numbered tickets and first-come, first-served queues for the "
              "SHS and College Registrar and Cashier.",
              size=15, color=MUTED, spacing=1.2))
a.append(text(s, 0.9, 4.75, 7.0, 0.3, "3 PROGRAMS   ·   4 COUNTERS   ·   FIFO   ·   C++",
              size=9.5, color=FAINT, bold=True))
a.append(text(s, 0.9, 6.15, 7.0, 0.5,
              "College of Information Technology Education\nWorld Citi Colleges – Antipolo City  ·  December 2026",
              size=9.5, color=MUTED, spacing=1.25))

panel = rect(s, 8.55, 1.05, 3.95, 5.6, SAND, line=None)
a.append(panel)
text(s, 8.9, 1.35, 3.3, 0.25, "PRESENTED BY", size=8.5, color=ACCENT, bold=True)
members = ["Cano, Crisha E.", "Cammagay, Raven Joyce O.", "Luppoy, Kian T.",
           "Trampe, Ashley Nicole D.", "Monzaga, Heart Angel B.", "Delos Santos, Aicelle Rhianne M."]
for i, m in enumerate(members):
    y = 1.85 + i * 0.75
    rule(s, 8.9, y - 0.12, 12.15, y - 0.12)
    text(s, 8.9, y, 0.4, 0.3, f"0{i + 1}", size=9, color=ACCENT, bold=True)
    text(s, 9.35, y - 0.03, 2.9, 0.35, m, size=12, color=INK, bold=True)
done(s, a)

# ============================================================
# 2 - STATEMENT OF THE PROBLEM (general)
# ============================================================
s = new_slide(
    "General statement of the problem. Manual lines at school offices, specifically the Registrar and "
    "Cashier counters, often cause crowding, delays, and confusion. When students line up in person to "
    "get documents or pay tuition, both students and staff face several problems.")
a = header(s, "Statement of the Problem", "Manual lines cause crowding and confusion")
a.append(text(s, 0.9, 2.05, 6.4, 2.4,
              "Manual lines at school offices, specifically the Registrar and Cashier counters, often cause "
              "crowding, delays, and confusion. When students line up in person to get documents or pay "
              "tuition, both students and staff face several problems.",
              size=19, font=SERIF, spacing=1.3))
a.append(text(s, 0.9, 4.85, 6.0, 0.3, "WHO IS AFFECTED", size=8.5, color=ACCENT, bold=True))
for i, (who, what) in enumerate([
        ("Students", "Stand in a crowd, unsure of their turn or how long to wait."),
        ("Staff", "Get interrupted with questions while they process transactions.")]):
    y = 5.25 + i * 0.7
    rule(s, 0.9, y - 0.1, 7.0, y - 0.1)
    text(s, 0.9, y, 1.4, 0.3, who, size=12, bold=True)
    text(s, 2.3, y + 0.02, 4.7, 0.5, what, size=11, color=MUTED, spacing=1.1)

a.append(rect(s, 7.9, 2.05, 4.6, 4.4, SAND, line=None))
text(s, 8.2, 2.3, 4.0, 0.25, "THE TWO OFFICES", size=8.5, color=MUTED, bold=True)
for i, (office, need, col) in enumerate([
        ("REGISTRAR", "Request documents", RGBColor.from_string("2F5D8A")),
        ("CASHIER", "Pay tuition and fees", AMBER)]):
    y = 2.8 + i * 1.75
    rect(s, 8.2, y, 4.0, 1.45, WHITE, LINE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.06)
    rect(s, 8.2, y, 0.09, 1.45, col, line=None)
    text(s, 8.5, y + 0.22, 3.5, 0.4, office, size=17, bold=True, font=SERIF)
    text(s, 8.5, y + 0.72, 3.5, 0.4, need, size=11.5, color=MUTED)
done(s, a)

# ============================================================
# 3 - SPECIFIC PROBLEMS
# ============================================================
s = new_slide(
    "Specifically, the project aims to solve four issues. One: crowding and messy lines, because without "
    "a number system students crowd the counters, argue about who arrived first, and lose their spot if "
    "they step away. Two: constant interruptions for staff, because there is no screen showing who is being "
    "served, so students keep asking. Three: mixed lines for different needs, because document requests and "
    "tuition payments share one crowd. Four: slow and unclear line movement, because nobody tracks finished "
    "transactions, so it is hard to tell when a counter is free.")
a = header(s, "Statement of the Problem", "Specifically, the project aims to solve:")
problems = [
    ("01", "Crowding and Messy Lines",
     "Without a number system, students crowd around the counters: confusion about who came first, "
     "arguments in line, and lost spots when someone steps away."),
    ("02", "Constant Interruptions for Staff",
     "No screen shows who is being served, so students keep asking the staff for updates. This distracts "
     "the Registrar and Cashier and slows them down."),
    ("03", "Mixed Lines for Different Needs",
     "Students requesting documents stand in the same crowd as students paying tuition, creating "
     "bottlenecks and longer waits for everyone."),
    ("04", "Slow and Unclear Line Movement",
     "No one tracks finished transactions, so it is hard to tell when a counter is free. The next "
     "student steps up late."),
]
for i, (num, title, desc) in enumerate(problems):
    x = 0.9 + (i % 2) * 5.9
    y = 2.05 + (i // 2) * 2.35
    card = rect(s, x, y, 5.6, 2.1, WHITE, LINE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.04)
    a.append(card)
    text(s, x + 0.3, y + 0.25, 0.6, 0.4, num, size=20, color=ACCENT, bold=True, font=SERIF)
    text(s, x + 1.0, y + 0.27, 4.4, 0.4, title, size=15, bold=True)
    text(s, x + 1.0, y + 0.75, 4.35, 1.3, desc, size=11, color=MUTED, spacing=1.2)
done(s, a, step=110)

# ============================================================
# 4 - OBJECTIVES
# ============================================================
s = new_slide(
    "Our general objective is to create a School Queuing System that serves students in the exact order "
    "they arrive, separates the Registrar and Cashier queues, and shows live updates on a screen. The four "
    "specific objectives are: an automatic ticket generator; a live status screen for students; separate "
    "staff screens for the Registrar and Cashier; and automatic removal of finished transactions from the "
    "active queue.")
a = header(s, "Objectives of the Study", "What the system must achieve")
a.append(rect(s, 0.9, 2.05, 4.75, 4.6, ACCENT_BG, line=None))
text(s, 1.2, 2.3, 4.1, 0.25, "GENERAL OBJECTIVE", size=8.5, color=ACCENT, bold=True)
text(s, 1.2, 2.7, 4.2, 3.7,
     "To create a School Queuing System that serves students in the exact order they arrive to organize "
     "student lines, separate the Registrar and Cashier queues, and show live updates on a screen.",
     size=17, font=SERIF, spacing=1.3)

a.append(text(s, 6.05, 2.08, 6.0, 0.25, "SPECIFIC OBJECTIVES", size=8.5, color=MUTED, bold=True))
objectives = [
    "To build an automatic ticket generator that gives each student a queue number in order, based on "
    "whether they are processing documents at the Registrar or paying tuition at the Cashier.",
    "To create a live status screen that lets students see if they are still waiting and clearly "
    "notifies them when it is their turn to go to the counter.",
    "To make separate staff screens for the Registrar and Cashier so they can view their waiting lists "
    "and easily call the next student in line.",
    "To automatically remove finished transactions from the active queue so the line moves forward "
    "smoothly without confusion.",
]
for i, obj in enumerate(objectives):
    y = 2.5 + i * 1.05
    rule(s, 6.05, y - 0.08, 12.45, y - 0.08)
    a.append(text(s, 6.05, y + 0.04, 0.45, 0.3, f"0{i + 1}", size=11, color=ACCENT, bold=True))
    text(s, 6.55, y, 5.9, 0.95, obj, size=11, color=INK, spacing=1.15)
done(s, a, step=100)

# ============================================================
# 5 - PROBLEM -> OBJECTIVE -> FEATURE
# ============================================================
s = new_slide(
    "Each problem is answered by one objective, and each objective is a working feature. Crowding is solved "
    "by the ticket generator. Interruptions are solved by the live display and the ticket status check. "
    "Mixed lines are solved by four separate counters with their own queues. Slow movement is solved by "
    "NEXT, which completes the current ticket and calls the next one automatically.")
a = header(s, "From problem to feature", "Each problem has an objective and a feature",
           "Use this slide when the panel asks: how does your system solve that problem?")
cols = [(0.9, 3.4, "PROBLEM"), (4.5, 3.75, "OBJECTIVE"), (8.45, 4.05, "FEATURE IN THE SYSTEM")]
for x, w, label in cols:
    text(s, x, 2.3, w, 0.25, label, size=8.5, color=ACCENT, bold=True)
rows = [
    ("Crowding and messy lines", "Automatic ticket generator, numbers in arrival order",
     "Student panel issues SD / SF / CD / CF numbers, stored in FIFO order"),
    ("Constant interruptions for staff", "Live status screen for students",
     "Live Counter Display + option 5 \"Check my ticket status\""),
    ("Mixed lines for different needs", "Separate staff screens for Registrar and Cashier",
     "4 counters with 4 independent queues: SHS and College, Registrar and Cashier"),
    ("Slow and unclear line movement", "Remove finished transactions automatically",
     "NEXT marks the current ticket COMPLETED and calls the next WAITING one"),
]
for i, row in enumerate(rows):
    y = 2.7 + i * 1.0
    a.append(rule(s, 0.9, y - 0.1, 12.45, y - 0.1))
    for (x, w, _), value, bold in zip(cols, row, (True, False, False)):
        text(s, x, y, w - 0.25, 0.85, value, size=11.5, bold=bold,
             color=INK if bold else MUTED, spacing=1.15)
    arrow(s, 3.95, y + 0.17, 4.35, y + 0.17)
    arrow(s, 7.95, y + 0.17, 8.35, y + 0.17)
rule(s, 0.9, 6.6, 12.45, 6.6)
done(s, a, step=100)

# ============================================================
# 6 - SYSTEM OVERVIEW
# ============================================================
s = new_slide(
    "The system is made of three C++ programs. The student panel issues tickets and checks status. "
    "The staff panel runs the four counters. The Live Counter Display is a graphical window with no buttons. "
    "They are separate programs, so they share the queue through one text file, queue_data.txt. Each line "
    "in the file is a ticket and its status.")
a = header(s, "System overview", "Three programs, four counters, one shared file")
progs = [
    (0.9, "student_panel.exe", "STUDENTS  ·  CONSOLE", "Take a ticket for one of the four counters, or check a ticket status.", "writes"),
    (0.9 + 4.1, "staff_panel.exe", "STAFF  ·  CONSOLE", "Choose a counter, call NEXT, mark COMPLETED, show the full queue, reset.", "reads + writes"),
    (0.9 + 8.2, "display_panel.exe", "WAITING AREA  ·  GUI", "Shows what each counter is serving. No buttons. Re-reads the file every second.", "reads"),
]
for x, name, who, desc, verb in progs:
    card = rect(s, x, 2.0, 3.45, 1.95, WHITE, LINE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.05)
    a.append(card)
    text(s, x + 0.25, 2.2, 3.0, 0.25, who, size=8, color=ACCENT, bold=True)
    text(s, x + 0.25, 2.5, 3.0, 0.4, name, size=14, bold=True, font=MONO)
    text(s, x + 0.25, 2.98, 3.0, 0.9, desc, size=10, color=MUTED, spacing=1.15)
    arrow(s, x + 1.72, 3.98, x + 1.72 if x != 0.9 + 4.1 else x + 1.72, 4.42, ACCENT, 1.5)
    text(s, x + 1.85, 4.05, 1.5, 0.25, verb, size=8.5, color=ACCENT, bold=True)

filebox = rect(s, 0.9, 4.5, 6.6, 2.15, CODE_BG, line=None, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.04)
a.append(filebox)
text(s, 1.2, 4.68, 4.0, 0.25, "queue_data.txt", size=10, color=CODE_KEY, bold=True, font=MONO)
code_block(s, 1.2, 5.05, 3.0, 1.5, [
    [("SD001 ", CODE_TEXT), ("COMPLETED", CODE_MUTED)],
    [("SD002 ", CODE_TEXT), ("SERVING", RGBColor.from_string("9FD3A9"))],
    [("SD003 ", CODE_TEXT), ("WAITING", CODE_STR)],
    [("CF001 ", CODE_TEXT), ("WAITING", CODE_STR)],
], size=11)
text(s, 4.3, 5.05, 3.0, 1.5,
     "One ticket per line:\nID + status.\nLine order = arrival order.",
     size=10, color=CODE_MUTED, spacing=1.35)

a.append(text(s, 7.9, 4.55, 4.5, 0.25, "FOUR COUNTERS, FOUR QUEUES", size=8.5, color=MUTED, bold=True))
counters = [("SD", "SHS Registrar", "Documents · Window 1"), ("SF", "SHS Cashier", "Tuition / Fees · Window 2"),
            ("CD", "College Registrar", "Documents · Window 3"), ("CF", "College Cashier", "Tuition / Fees · Window 4")]
for i, (pre, name, info) in enumerate(counters):
    y = 4.92 + i * 0.44
    chip(s, 7.9, y, pre, ACCENT_BG, ACCENT, ACCENT, w=0.6, h=0.34, size=10)
    text(s, 8.65, y + 0.04, 1.9, 0.3, name, size=10.5, bold=True)
    text(s, 10.5, y + 0.06, 2.1, 0.3, info, size=9, color=MUTED)
done(s, a, step=90)

# ============================================================
# 7 - FLOWCHART: STUDENT
# ============================================================
s = new_slide(
    "Flowchart of the student panel. The menu shows SHS and College, Documents and Fees. Choices 1 to 4 load "
    "the file, check that the queue is not full, build the ticket number from the prefix and the next number, "
    "store it as WAITING at the rear, save, and print the ticket. Choice 5 asks for a ticket number, and if it "
    "is found, shows WAITING with the position, SERVING with the window, or COMPLETED. Connector A means back "
    "to the menu.")
a = header(s, "Flowchart  ·  Student panel", "Taking a ticket and checking its status")
pic = s.shapes.add_picture(str(ROOT / "flow_student.png"), Inches(1.05), Inches(1.78), height=Inches(5.05))
a.append(pic)
done(s, a)

# ============================================================
# 8 - FLOWCHART: STAFF
# ============================================================
s = new_slide(
    "Flowchart of the staff panel. Staff select one of the four counters and see its panel. On NEXT, if a "
    "ticket is being served it becomes COMPLETED; then firstWaiting scans from index 0 and the first WAITING "
    "ticket becomes SERVING and is saved, so the display updates. If nobody is waiting, the panel says so. "
    "COMPLETE closes the current ticket without calling anyone. Connector A means back to the counter panel.")
a = header(s, "Flowchart  ·  Staff panel", "Calling the next student (FIFO)")
pic = s.shapes.add_picture(str(ROOT / "flow_staff.png"), Inches(1.05), Inches(1.78), height=Inches(5.05))
a.append(pic)
done(s, a)

# ============================================================
# 9 - FIFO: CONCEPT
# ============================================================
s = new_slide(
    "FIFO means First In, First Out. It is how a normal line works: the person who arrives first is served "
    "first, and a newcomer goes to the back. In a queue there are two operations: enqueue adds to the rear, "
    "dequeue takes from the front. Nobody can be served before someone who arrived earlier. Our system keeps "
    "four FIFO queues, one per counter, and they never mix.")
a = header(s, "The FIFO concept", "First In, First Out",
           "The first student to get a number is the first student to be called. Like any fair line.")
a.append(text(s, 0.9, 2.45, 5.3, 1.0, "“The first one in line is the first one served.”",
              size=21, font=SERIF, color=ACCENT, spacing=1.15, italic=True))
rules = [
    ("Enqueue at the REAR", "A new ticket is added after the last ticket of its counter."),
    ("Dequeue at the FRONT", "Only the oldest WAITING ticket can be called by NEXT."),
    ("No skipping", "A later number can never overtake an earlier one. Staff cannot pick."),
]
for i, (title, desc) in enumerate(rules):
    y = 3.75 + i * 0.95
    rule(s, 0.9, y - 0.12, 6.0, y - 0.12)
    a.append(text(s, 0.9, y, 0.4, 0.3, f"0{i + 1}", size=10, color=ACCENT, bold=True))
    text(s, 1.4, y - 0.03, 4.6, 0.3, title, size=13, bold=True)
    text(s, 1.4, y + 0.35, 4.6, 0.5, desc, size=10.5, color=MUTED, spacing=1.1)

a.append(rect(s, 6.6, 2.15, 5.9, 4.5, SAND, line=None))
text(s, 6.9, 2.38, 5.3, 0.25, "FOUR INDEPENDENT FIFO QUEUES", size=8.5, color=MUTED, bold=True)
text(s, 11.0, 2.38, 1.3, 0.25, "FRONT  →", size=8.5, color=ACCENT, bold=True, align=PP_ALIGN.RIGHT)
lanes = [("SHS Registrar", "SD", ["C", "S", "W", "W"]), ("SHS Cashier", "SF", ["S", "W"]),
         ("College Registrar", "CD", ["W", "W", "W"]), ("College Cashier", "CF", ["C", "C", "S", "W", "W"])]
for i, (name, pre, states) in enumerate(lanes):
    y = 2.85 + i * 0.92
    text(s, 6.9, y + 0.08, 1.75, 0.3, name, size=10, bold=True)
    for j, st in enumerate(reversed(states)):
        n = len(states) - j
        x = 11.55 - j * 0.66
        if st == "W":
            fill, line, col = WHITE, AMBER, AMBER
        elif st == "S":
            fill, line, col = GREEN_BG, GREEN, GREEN
        else:
            fill, line, col = SAND, LINE, FAINT
        chip(s, x - 0.05, y, f"{pre}{n:03d}", fill, line, col, w=0.64, h=0.42, size=8.5)
    rule(s, 6.9, y + 0.65, 12.2, y + 0.65)
text(s, 6.9, 6.15, 5.4, 0.3, "Amber = WAITING   ·   Green = SERVING   ·   Grey = COMPLETED",
     size=9, color=MUTED)
done(s, a, step=100)

# ============================================================
# 10 - FIFO: HOW IT WORKS (ANIMATED)
# ============================================================
s = new_slide(
    "This is how FIFO works inside our program, on one counter. Each counter is one row of an array. "
    "A new ticket is stored at index totalIssued, which is the rear. When staff press NEXT, firstWaiting "
    "scans from index 0 and returns the first ticket that is still WAITING: that is the front. Tickets never "
    "move in the array; only their status changes from WAITING to SERVING to COMPLETED. That is why the "
    "order can never be broken. The animation plays the steps one after another.")
a = header(s, "How FIFO works in our system", "Tickets never move. Only the status changes.")
pic = s.shapes.add_picture(str(ROOT / "fifo.gif"), Inches(0.9), Inches(1.95), width=Inches(11.55))
a.append(pic)
points = [
    ("REAR = totalIssued", "The next free slot. takeTicket() stores the new ticket here, then adds 1."),
    ("FRONT = firstWaiting()", "Scans from index 0 and returns the first ticket that is still WAITING."),
    ("Status, not position", "Tickets never move. WAITING → SERVING → COMPLETED keeps the history."),
]
for i, (title, desc) in enumerate(points):
    x = 0.9 + i * 3.95
    if i:
        rule(s, x - 0.2, 5.25, x - 0.2, 6.45)
    a.append(text(s, x, 5.25, 3.7, 0.3, title, size=12, bold=True, font=MONO if i < 2 else SANS,
                  color=ACCENT if i < 2 else INK))
    text(s, x, 5.65, 3.6, 0.8, desc, size=10.5, color=MUTED, spacing=1.15)
done(s, a, step=120)

# ============================================================
# 11 - FIFO: STEP-BY-STEP TRACE
# ============================================================
s = new_slide(
    "A step-by-step trace. Three tickets are taken: SD001, SD002, and SF001. The SHS Registrar presses NEXT "
    "and SD001 is served, because it is the first WAITING SD ticket. After COMPLETE, NEXT calls SD002. "
    "The SHS Cashier then calls SF001. Notice that the Cashier never touches the SD queue: each counter is its "
    "own FIFO line.")
a = header(s, "FIFO trace", "Watching queue_data.txt, one action at a time")
text(s, 0.9, 2.05, 0.6, 0.25, "STEP", size=8.5, color=ACCENT, bold=True)
text(s, 1.6, 2.05, 4.0, 0.25, "ACTION", size=8.5, color=ACCENT, bold=True)
text(s, 6.2, 2.05, 6.0, 0.25, "queue_data.txt AFTER THE ACTION", size=8.5, color=ACCENT, bold=True)
trace = [
    ("Student takes SHS Documents", [("SD001", "W")]),
    ("Student takes SHS Documents", [("SD001", "W"), ("SD002", "W")]),
    ("Student takes SHS Tuition / Fees", [("SD001", "W"), ("SD002", "W"), ("SF001", "W")]),
    ("SHS Registrar presses NEXT", [("SD001", "S"), ("SD002", "W"), ("SF001", "W")]),
    ("SHS Registrar presses COMPLETE", [("SD001", "C"), ("SD002", "W"), ("SF001", "W")]),
    ("SHS Registrar presses NEXT", [("SD001", "C"), ("SD002", "S"), ("SF001", "W")]),
    ("SHS Cashier presses NEXT", [("SD001", "C"), ("SD002", "S"), ("SF001", "S")]),
]
style = {"W": (WHITE, AMBER, AMBER, "WAITING"), "S": (GREEN_BG, GREEN, GREEN, "SERVING"),
         "C": (SAND, LINE, FAINT, "COMPLETED")}
for i, (action, tickets) in enumerate(trace):
    y = 2.42 + i * 0.6
    row_line = rule(s, 0.9, y - 0.08, 12.45, y - 0.08)
    a.append(row_line)
    text(s, 0.9, y + 0.07, 0.6, 0.3, str(i + 1), size=12, color=ACCENT, bold=True, font=SERIF)
    text(s, 1.6, y + 0.08, 4.5, 0.3, action, size=11.5, bold="NEXT" in action or "COMPLETE" in action)
    for j, (tid, st) in enumerate(tickets):
        fill, line, col, word = style[st]
        x = 6.2 + j * 2.05
        chip(s, x, y, f"{tid}  {word}", fill, line, col, w=1.9, h=0.42, size=9)
text(s, 0.9, 6.68, 11.5, 0.3,
     "Steps 4 and 6: NEXT always takes the lowest-index WAITING ticket of that counter.   Step 7: the SD queue is untouched.",
     size=9.5, color=MUTED, italic=True)
done(s, a, step=110)

# ============================================================
# 12 - FIFO: THE CODE
# ============================================================
s = new_slide(
    "These are the three pieces of code behind FIFO. takeTicket is the enqueue: it writes the new ticket at "
    "index totalIssued, marks it WAITING, and increases totalIssued. firstWaiting finds the front by scanning "
    "from index 0. callNext is the dequeue: it completes the current ticket, asks firstWaiting for the next one, "
    "marks it SERVING, and saves the file so the other programs see it.")
a = header(s, "FIFO in the code", "Three small functions keep the line fair")
cards = [
    ("takeTicket()", "ENQUEUE  ·  student_panel.cpp", [
        [("int index  = totalIssued[office];", CODE_TEXT)],
        [("int number = index + 1;", CODE_TEXT)],
        [("", CODE_TEXT)],
        [("ticketId[office][index] =", CODE_TEXT)],
        [("    makeTicketId(office, number);", CODE_TEXT)],
        [("ticketStatus[office][index] = ", CODE_TEXT), ('"WAITING"', CODE_STR), (";", CODE_TEXT)],
        [("totalIssued[office]++;", CODE_TEXT)],
        [("", CODE_TEXT)],
        [("saveData();", CODE_TEXT)],
    ], "New ticket goes to the rear: the first free slot."),
    ("firstWaiting()", "FIND THE FRONT  ·  staff_panel.cpp", [
        [("for (int i = 0;", CODE_TEXT)],
        [("     i < totalIssued[office]; i++) {", CODE_TEXT)],
        [("    if (ticketStatus[office][i]", CODE_TEXT)],
        [("            == ", CODE_TEXT), ('"WAITING"', CODE_STR), (") {", CODE_TEXT)],
        [("        return i;", CODE_TEXT)],
        [("    }", CODE_TEXT)],
        [("}", CODE_TEXT)],
        [("return -1;   ", CODE_TEXT), ("// nobody waiting", CODE_MUTED)],
    ], "Scans from index 0, so the earliest arrival wins."),
    ("callNext()", "DEQUEUE  ·  staff_panel.cpp", [
        [("int current = servingIndex(office);", CODE_TEXT)],
        [("if (current != -1)", CODE_TEXT)],
        [("    ticketStatus[office][current]", CODE_TEXT)],
        [("        = ", CODE_TEXT), ('"COMPLETED"', CODE_STR), (";", CODE_TEXT)],
        [("", CODE_TEXT)],
        [("int next = firstWaiting(office);", CODE_TEXT)],
        [("ticketStatus[office][next]", CODE_TEXT)],
        [("    = ", CODE_TEXT), ('"SERVING"', CODE_STR), (";", CODE_TEXT)],
        [("saveData();", CODE_TEXT)],
    ], "Finish the current ticket, then serve the front."),
]
for i, (fn, tag, lines, note) in enumerate(cards):
    x = 0.9 + i * 3.92
    panel = rect(s, x, 2.0, 3.72, 4.15, CODE_BG, line=None, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.03)
    a.append(panel)
    text(s, x + 0.22, 2.18, 3.3, 0.25, tag, size=7.5, color=CODE_MUTED, bold=True)
    text(s, x + 0.22, 2.45, 3.3, 0.3, fn, size=12, color=CODE_KEY, bold=True, font=MONO)
    code_block(s, x + 0.22, 2.9, 3.35, 2.6, lines, size=9.2)
    text(s, x + 0.22, 5.62, 3.3, 0.45, note, size=9.5, color=CODE_MUTED, spacing=1.1)
text(s, 0.9, 6.4, 11.5, 0.3,
     "office = 0 SHS Registrar  ·  1 SHS Cashier  ·  2 College Registrar  ·  3 College Cashier",
     size=9.5, color=MUTED, font=MONO)
done(s, a, step=110)

# ============================================================
# 13 - LIVE COUNTER DISPLAY
# ============================================================
s = new_slide(
    "This is the Live Counter Display for the waiting area. It shows the four counters in a 2 by 2 grid, "
    "SHS on top and College below. Each card shows the number being served, the window, the waiting and "
    "completed counts, and who is next. It has no buttons: every second it reads queue_data.txt again and "
    "repaints only when something changed. This answers problem two, constant interruptions: students look at "
    "the screen instead of asking the staff.")
a = header(s, "Live Counter Display", "Students watch the screen, not the staff")
shot = s.shapes.add_picture(str(ROOT / "live_display.png"), Inches(0.9), Inches(2.0), width=Inches(7.6))
a.append(shot)
facts = [
    ("No buttons, no input", "A public screen. Nobody can change the queue from it."),
    ("Refreshes every second", "Reads queue_data.txt again and repaints only when something changed."),
    ("2 × 2 grid", "SHS on top, College below. Registrar in blue, Cashier in amber."),
    ("Next in line", "Each card also lists the next tickets, so students can get ready."),
]
for i, (title, desc) in enumerate(facts):
    y = 2.05 + i * 1.12
    rule(s, 8.9, y - 0.1, 12.45, y - 0.1)
    a.append(text(s, 8.9, y, 3.55, 0.3, title, size=12.5, bold=True))
    text(s, 8.9, y + 0.36, 3.55, 0.65, desc, size=10, color=MUTED, spacing=1.15)
done(s, a, step=100)

# ============================================================
# 14-16 - PANEL QUESTIONS
# ============================================================
QA = [
    ("Questions about the design", [
        ("Why FIFO and not a priority queue?",
         "FIFO is the fairest rule for a school line: whoever comes first is served first, and nobody can "
         "cut. A priority lane, for example for PWD or pregnant students, is a possible future feature.",
         "If asked further: priority would need a second rule that overrides arrival order. We kept one clear, "
         "fair rule that every student understands."),
        ("Why separate SHS and College counters?",
         "SHS and College students go to different offices. Separate counters keep the two groups out of one "
         "crowd: this is our answer to the \"mixed lines\" problem.",
         "Each counter has its own prefix (SD, SF, CD, CF), its own numbering, and its own window."),
        ("Why a text file instead of a database?",
         "The three programs are separate .exe files and cannot share variables. One small text file is the "
         "simplest bridge, and file handling is part of our subject.",
         "A database would be a good upgrade for many computers or many users at once."),
        ("Why three separate programs?",
         "Each user has their own screen: students at the kiosk, staff at the counter, and the public display "
         "in the waiting area. In real life these are different computers or monitors.",
         "Keeping them separate also means a student can never press a staff button."),
    ]),
    ("Questions about how it works", [
        ("How do you stop students from cutting in line?",
         "Numbers are given in sequence, and NEXT always calls the lowest-index WAITING ticket. Staff cannot "
         "choose a student and students cannot choose their number.",
         "This is firstWaiting(): it scans from index 0 every time."),
        ("How does the display update without buttons?",
         "Every second it reads queue_data.txt again. If anything changed, it repaints. A NEXT on the staff "
         "panel shows up on the display within one second.",
         "It compares a short signature of the whole queue, so it does not redraw when nothing changed."),
        ("What happens when a queue reaches 100?",
         "Each counter holds up to 100 tickets. When it is full, the student panel refuses new tickets for "
         "that counter and shows \"queue is full\". Staff can reset the queues.",
         "100 is the size of the array row (MAX_TICKETS). It can be raised in one constant."),
        ("Are finished tickets deleted?",
         "No. Their status becomes COMPLETED, so they leave the active line but stay as history. The staff can "
         "still see them in \"Show full queue\".",
         "This matches objective 4: finished transactions are removed from the active queue automatically."),
    ]),
    ("Edge cases and limitations", [
        ("What if a student is not there when called?",
         "The staff presses NEXT again: the absent ticket becomes COMPLETED and the next student is called, "
         "so the line keeps moving. A \"recall\" or \"skip\" button is a future improvement.",
         "Be honest: the current version has no separate 'no-show' status."),
        ("What if two programs save at the same moment?",
         "The later save wins, so one change could be lost. For our demo, one action finishes before the next. "
         "A database or file locking would solve this.",
         "In practice each save takes a fraction of a second."),
        ("What if the computer restarts?",
         "Nothing is lost. The queue is saved in queue_data.txt after every action, so the programs continue "
         "where they stopped when opened again.",
         "Only \"Reset all queue data\" clears the file, and it asks for confirmation first."),
        ("What would you improve next?",
         "A priority lane, a recall / no-show button, a sound or voice when a number is called, running on "
         "several networked computers, staff login, and daily reports.",
         "These are outside the scope of this prototype but fit the same FIFO design."),
    ]),
]
for page, (subtitle, items) in enumerate(QA):
    notes = "\n\n".join(f"Q: {q}\nA: {ans}\nIf they ask more: {extra}" for q, ans, extra in items)
    s = new_slide(notes)
    a = header(s, f"Panel questions  ·  {page + 1} of 3", subtitle)
    for i, (q, ans, _) in enumerate(items):
        x = 0.9 + (i % 2) * 5.9
        y = 2.05 + (i // 2) * 2.35
        card = rect(s, x, y, 5.6, 2.1, WHITE, LINE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.04)
        a.append(card)
        text(s, x + 0.3, y + 0.22, 0.4, 0.35, "Q", size=16, color=ACCENT, bold=True, font=SERIF)
        text(s, x + 0.72, y + 0.24, 4.7, 0.4, q, size=13, bold=True, spacing=1.05)
        text(s, x + 0.72, y + 0.72, 4.65, 1.3, ans, size=10.5, color=MUTED, spacing=1.2)
    done(s, a, step=110)

# ============================================================
# 17 - THANK YOU
# ============================================================
s = new_slide(
    "To conclude: the School Queuing System gives every student a number, serves them first come, first "
    "served at four separate counters, and shows the line live on a screen. Thank you. We are ready for your "
    "questions.")
a = []
a.append(text(s, 0.9, 0.55, 6.0, 0.25, "CONCLUSION", size=9.5, color=MUTED, bold=True))
a.append(text(s, 0.9, 0.95, 11.0, 0.9, "Fair. Ordered. Visible.", size=42, bold=True, font=SERIF))
a.append(text(s, 0.9, 2.0, 9.5, 0.5,
              "A numbered FIFO queue for the SHS and College Registrar and Cashier, visible to students, staff, and the room.",
              size=13, color=MUTED, spacing=1.15))
recap = [
    ("Problem", "Crowded, mixed, and unclear manual lines."),
    ("Solution", "Tickets, four separate FIFO queues, and a live display."),
    ("FIFO", "Rear = totalIssued, front = firstWaiting(), status changes only."),
]
for i, (title, desc) in enumerate(recap):
    y = 2.95 + i * 1.0
    rule(s, 0.9, y - 0.12, 6.4, y - 0.12)
    a.append(text(s, 0.9, y, 1.3, 0.25, title.upper(), size=8.5, color=ACCENT, bold=True))
    text(s, 2.25, y - 0.03, 4.1, 0.6, desc, size=11, color=INK, spacing=1.12)
a.append(rect(s, 7.3, 2.75, 5.2, 3.4, ACCENT_BG, line=None))
text(s, 7.65, 3.05, 4.5, 0.25, "THANK YOU", size=9, color=ACCENT, bold=True)
text(s, 7.65, 3.4, 4.5, 0.9, "Questions?", size=44, bold=True, font=SERIF)
text(s, 7.65, 4.55, 4.5, 1.2,
     "Statement of the problem  ·  Objectives\nFlowcharts  ·  FIFO concept and code\nLive display  ·  Limitations",
     size=11, color=MUTED, spacing=1.45)
done(s, a, step=100)

# ============================================================
#  Navigation arrows + save
# ============================================================
slide_list = list(prs.slides)
for idx, sl in enumerate(slide_list):
    if idx > 0:
        back = text(sl, 0.32, 7.0, 0.28, 0.24, "‹", size=15, color=FAINT)
        back.click_action.target_slide = slide_list[idx - 1]
    if idx < len(slide_list) - 1:
        nxt = text(sl, 12.74, 7.0, 0.28, 0.24, "›", size=15, color=FAINT, align=PP_ALIGN.RIGHT)
        nxt.click_action.target_slide = slide_list[idx + 1]

prs.core_properties.title = "School Queuing System - Final Project Defense"
prs.core_properties.subject = "Statement of the problem, objectives, flowcharts, FIFO, and panel questions"
prs.core_properties.author = "School Queuing System Team"
prs.save(OUT)
print("Saved:", OUT, "-", len(slide_list), "slides")
