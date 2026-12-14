"""Draws the diagrams used by make_pptx.py.

    flow_student.png   flowchart of the student panel
    flow_staff.png     flowchart of the staff panel (Call NEXT / Complete)
    fifo.gif           animated FIFO walk-through on one counter's array

Run:  python make_gifs.py
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parent

PAPER = (240, 238, 230)
WHITE = (251, 250, 247)
INK = (20, 20, 19)
MUTED = (94, 90, 82)
LINE = (217, 212, 197)
ARROW = (120, 114, 104)
ACCENT = (193, 95, 60)
ACCENT_BG = (246, 231, 223)
AMBER = (161, 98, 7)
AMBER_BG = (247, 238, 219)
GREEN = (63, 107, 79)
GREEN_BG = (231, 240, 233)
GREY_BG = (233, 230, 222)

FB = 'C:/Windows/Fonts/segoeuib.ttf'
FR = 'C:/Windows/Fonts/segoeui.ttf'
FM = 'C:/Windows/Fonts/consolab.ttf'


def ft(path, size):
    return ImageFont.truetype(path, size)


# ------------------------------------------------------------
#  Flowchart helpers
# ------------------------------------------------------------
class Node:
    def __init__(self, kind, cx, cy, w, h, label):
        self.kind, self.cx, self.cy, self.w, self.h, self.label = kind, cx, cy, w, h, label

    @property
    def top(self):
        return (self.cx, self.cy - self.h / 2)

    @property
    def bottom(self):
        return (self.cx, self.cy + self.h / 2)

    @property
    def left(self):
        return (self.cx - self.w / 2, self.cy)

    @property
    def right(self):
        return (self.cx + self.w / 2, self.cy)


def draw_node(d, n, size=24):
    x0, y0 = n.cx - n.w / 2, n.cy - n.h / 2
    x1, y1 = n.cx + n.w / 2, n.cy + n.h / 2
    if n.kind == 'term':
        d.rounded_rectangle([x0, y0, x1, y1], radius=n.h / 2, fill=ACCENT_BG, outline=ACCENT, width=3)
    elif n.kind == 'proc':
        d.rectangle([x0, y0, x1, y1], fill=WHITE, outline=MUTED, width=3)
    elif n.kind == 'io':
        k = 22
        d.polygon([(x0 + k, y0), (x1 + k * 0, y0), (x1 - k, y1), (x0, y1)], fill=AMBER_BG, outline=AMBER)
        d.line([(x0 + k, y0), (x1, y0), (x1 - k, y1), (x0, y1), (x0 + k, y0)], fill=AMBER, width=3)
    elif n.kind == 'dec':
        pts = [(n.cx, y0), (x1, n.cy), (n.cx, y1), (x0, n.cy)]
        d.polygon(pts, fill=GREEN_BG)
        d.line(pts + [pts[0]], fill=GREEN, width=3)
    elif n.kind == 'conn':
        d.ellipse([x0, y0, x1, y1], fill=WHITE, outline=ACCENT, width=3)
    font = ft(FB if n.kind in ('term', 'dec', 'conn') else FR, size)
    d.multiline_text((n.cx, n.cy), n.label, font=font, fill=INK, anchor='mm', align='center', spacing=6)


def edge(d, pts, label=None, at=None, color=ARROW):
    d.line(pts, fill=color, width=3, joint='curve')
    (ax, ay), (bx, by) = pts[-2], pts[-1]
    dx, dy = bx - ax, by - ay
    ln = (dx * dx + dy * dy) ** 0.5 or 1
    ux, uy = dx / ln, dy / ln
    px, py = -uy, ux
    head = 16
    base = (bx - ux * head, by - uy * head)
    d.polygon([(bx, by), (base[0] + px * head * 0.5, base[1] + py * head * 0.5),
               (base[0] - px * head * 0.5, base[1] - py * head * 0.5)], fill=color)
    if label:
        lx, ly = at
        f = ft(FB, 20)
        tw = d.textlength(label, font=f)
        d.rectangle([lx - tw / 2 - 6, ly - 14, lx + tw / 2 + 6, ly + 14], fill=PAPER)
        d.text((lx, ly), label, font=f, fill=ACCENT, anchor='mm')


def connector(d, cx, cy):
    draw_node(d, Node('conn', cx, cy, 46, 46, 'A'), size=22)


# ------------------------------------------------------------
#  Student panel flowchart
# ------------------------------------------------------------
def make_student_flow():
    W, H = 2300, 1190
    im = Image.new('RGB', (W, H), PAPER)
    d = ImageDraw.Draw(im)

    start = Node('term', 1150, 55, 220, 70, 'START')
    menu = Node('io', 1150, 185, 600, 96, 'Show kiosk menu\nSHS / College  ·  Documents / Fees')
    choice = Node('dec', 1150, 355, 300, 150, 'Choice?')

    load = Node('proc', 420, 530, 400, 88, 'loadData()\nread queue_data.txt')
    full = Node('dec', 420, 700, 320, 160, 'Queue full?\n(100 tickets)')
    fullmsg = Node('io', 800, 700, 320, 88, 'Show\n"queue is full"')
    make = Node('proc', 420, 870, 460, 88, 'Ticket = prefix + next number\ne.g. SD001, CF002')
    store = Node('proc', 420, 990, 460, 88, 'Store as WAITING at the rear\nsaveData()')
    receipt = Node('io', 420, 1110, 460, 88, 'Print ticket: window,\nposition, students ahead')

    ask = Node('io', 1300, 530, 400, 88, 'Enter ticket number')
    found = Node('dec', 1300, 700, 280, 150, 'Found?')
    nf = Node('io', 1660, 700, 300, 88, '"Ticket not found"')
    status = Node('dec', 1300, 880, 280, 150, 'Status?')
    s_wait = Node('io', 1000, 1070, 280, 96, 'WAITING:\nshow position')
    s_serv = Node('io', 1300, 1070, 280, 96, 'SERVING:\ngo to window')
    s_done = Node('io', 1600, 1070, 280, 96, 'COMPLETED:\nalready done')

    end = Node('term', 2020, 530, 220, 70, 'END')

    # edges
    edge(d, [start.bottom, menu.top])
    edge(d, [menu.bottom, choice.top])
    edge(d, [choice.left, (load.cx, choice.cy), load.top], '1 – 4  take ticket', (700, choice.cy))
    edge(d, [choice.bottom, (1150, 460), (ask.cx, 460), ask.top], '5  check', (1150, 455))
    edge(d, [choice.right, (end.cx, choice.cy), end.top], '0  exit', (1700, choice.cy))

    edge(d, [load.bottom, full.top])
    edge(d, [full.right, fullmsg.left], 'yes', (604, 700))
    edge(d, [full.bottom, make.top], 'no', (420, 800))
    edge(d, [make.bottom, store.top])
    edge(d, [store.bottom, receipt.top])

    edge(d, [ask.bottom, found.top])
    edge(d, [found.right, nf.left], 'no', (1468, 700))
    edge(d, [found.bottom, status.top], 'yes', (1300, 790))
    edge(d, [status.left, (s_wait.cx, status.cy), s_wait.top])
    edge(d, [status.bottom, s_serv.top])
    edge(d, [status.right, (s_done.cx, status.cy), s_done.top])

    # connector A = back to the menu
    edge(d, [(760, 185), menu.left])
    edge(d, [fullmsg.bottom, (800, 790)])
    edge(d, [receipt.right, (700, 1110)])
    edge(d, [nf.bottom, (1660, 790)])
    for n in (s_wait, s_serv, s_done):
        d.line([n.bottom, (n.cx, 1150)], fill=ARROW, width=3)
    edge(d, [(1000, 1150), (1830, 1150)])

    for n in (start, menu, choice, load, full, fullmsg, make, store, receipt,
              ask, found, nf, status, s_wait, s_serv, s_done, end):
        draw_node(d, n)
    for cx, cy in [(737, 185), (800, 813), (723, 1110), (1660, 813), (1853, 1150)]:
        connector(d, cx, cy)

    im.save(ROOT / 'flow_student.png')
    print('flow_student.png')


# ------------------------------------------------------------
#  Staff panel flowchart
# ------------------------------------------------------------
def make_staff_flow():
    W, H = 2300, 1190
    im = Image.new('RGB', (W, H), PAPER)
    d = ImageDraw.Draw(im)

    start = Node('term', 130, 90, 200, 70, 'START')
    select = Node('io', 500, 90, 440, 96, 'Select counter\nSHS / College · Registrar / Cashier')
    load = Node('proc', 920, 90, 280, 88, 'loadData()')
    panel = Node('io', 1330, 90, 440, 96, 'Show panel: now serving,\nwaiting line, counts')
    action = Node('dec', 1330, 280, 300, 150, 'Action?')

    serving1 = Node('dec', 560, 460, 320, 160, 'A ticket is\nSERVING?')
    finish1 = Node('proc', 960, 460, 300, 88, 'Set it\nCOMPLETED')
    scan = Node('proc', 560, 650, 460, 88, 'firstWaiting(): scan\nfrom index 0 (the front)')
    found = Node('dec', 560, 830, 320, 160, 'WAITING\nticket found?')
    none = Node('io', 175, 830, 300, 96, '"No students\nwaiting"')
    serve = Node('proc', 560, 1000, 460, 88, 'Set it SERVING\nsaveData()')
    shout = Node('io', 560, 1120, 460, 88, '>>> NOW SERVING: SD001\ndisplay updates')

    end = Node('term', 1330, 470, 220, 70, 'END')

    serving2 = Node('dec', 1760, 460, 320, 160, 'A ticket is\nSERVING?')
    finish2 = Node('proc', 1760, 650, 380, 88, 'Set it COMPLETED\nsaveData()')
    idle = Node('io', 2110, 650, 280, 96, '"No ticket\nbeing served"')

    edge(d, [start.right, select.left])
    edge(d, [select.right, load.left])
    edge(d, [load.right, panel.left])
    edge(d, [panel.bottom, action.top])
    edge(d, [action.left, (serving1.cx, action.cy), serving1.top], '1  NEXT', (850, action.cy))
    edge(d, [action.right, (serving2.cx, action.cy), serving2.top], '2  COMPLETE', (1620, action.cy))
    edge(d, [action.bottom, end.top], '0  back', (1330, 395))

    edge(d, [serving1.right, finish1.left], 'yes', (760, 460))
    edge(d, [serving1.bottom, scan.top], 'no', (560, 560))
    edge(d, [finish1.bottom, (finish1.cx, 588), (serving1.cx + 4, 588)])
    edge(d, [scan.bottom, found.top])
    edge(d, [found.left, none.right], 'no', (380, 830))
    edge(d, [found.bottom, serve.top], 'yes', (560, 930))
    edge(d, [serve.bottom, shout.top])

    edge(d, [serving2.bottom, finish2.top], 'yes', (1760, 565))
    d.line([serving2.right, (idle.cx, serving2.cy)], fill=ARROW, width=3)
    edge(d, [(idle.cx, serving2.cy), idle.top], 'no', (2050, 460))

    # connector A = back to the counter panel
    edge(d, [(1600, 90), panel.right])
    edge(d, [none.bottom, (175, 905)])
    edge(d, [shout.right, (835, 1120)])
    edge(d, [finish2.bottom, (1760, 745)])
    edge(d, [idle.bottom, (2110, 745)])

    for n in (start, select, load, panel, action, serving1, finish1, scan, found, none,
              serve, shout, end, serving2, finish2, idle):
        draw_node(d, n)
    for cx, cy in [(1623, 90), (175, 928), (858, 1120), (1760, 768), (2110, 768)]:
        connector(d, cx, cy)

    im.save(ROOT / 'flow_staff.png')
    print('flow_staff.png')


# ------------------------------------------------------------
#  FIFO animation: one counter's array, step by step
# ------------------------------------------------------------
FIFO_STEPS = [
    (['W', 'W', 'W'], 'Three students are waiting. The FRONT is the first WAITING ticket: SD001.'),
    (['W', 'W', 'W', 'W'], 'A new student takes a ticket. SD004 is stored at the REAR (index 3).'),
    (['S', 'W', 'W', 'W'], 'Staff presses NEXT. firstWaiting() finds SD001 at index 0, so SD001 is SERVING.'),
    (['C', 'S', 'W', 'W'], 'NEXT again. SD001 becomes COMPLETED and SD002 is SERVING. The new FRONT is SD003.'),
    (['C', 'S', 'W', 'W', 'W'], 'SD005 joins at the REAR. It can never pass SD003 or SD004.'),
    (['C', 'C', 'S', 'W', 'W'], 'NEXT. SD003 is called, because it is now the first WAITING ticket.'),
    (['C', 'C', 'C', 'S', 'W'], 'NEXT. SD004 is called.'),
    (['C', 'C', 'C', 'C', 'S'], 'NEXT. SD005 is called.'),
    (['C', 'C', 'C', 'C', 'C'], 'Done: served in arrival order  SD001 > SD002 > SD003 > SD004 > SD005.'),
]


def make_fifo():
    W, H = 1600, 430
    slots = 7
    tw, th, gap = 190, 112, 20
    x0 = (W - (slots * tw + (slots - 1) * gap)) / 2
    frames = []
    for states, caption in FIFO_STEPS:
        im = Image.new('RGB', (W, H), PAPER)
        d = ImageDraw.Draw(im)
        d.text((x0, 26), 'SHS REGISTRAR QUEUE  ·  ticketId[SHS_REGISTRAR][ ]', font=ft(FB, 20), fill=MUTED)
        front = next((i for i, s in enumerate(states) if s == 'W'), None)
        rear = len(states)
        for i in range(slots):
            x = x0 + i * (tw + gap)
            y = 120
            d.text((x + tw / 2, y - 22), f'index {i}', font=ft(FR, 17), fill=MUTED, anchor='mm')
            if i < len(states):
                s = states[i]
                name = f'SD{i + 1:03d}'
                if s == 'W':
                    fill, col, word = WHITE, AMBER, 'WAITING'
                elif s == 'S':
                    fill, col, word = GREEN_BG, GREEN, 'SERVING'
                else:
                    fill, col, word = GREY_BG, MUTED, 'COMPLETED'
                d.rounded_rectangle([x, y, x + tw, y + th], radius=12, fill=fill, outline=col, width=3)
                d.text((x + tw / 2, y + 42), name, font=ft(FM, 34), fill=INK if s != 'C' else MUTED, anchor='mm')
                d.text((x + tw / 2, y + 86), word, font=ft(FB, 15), fill=col, anchor='mm')
            else:
                d.rounded_rectangle([x, y, x + tw, y + th], radius=12, fill=PAPER, outline=LINE, width=2)
                d.text((x + tw / 2, y + th / 2), 'empty', font=ft(FR, 18), fill=LINE, anchor='mm')

            mark_y = y + th + 18
            if front is not None and i == front:
                d.polygon([(x + tw / 2, mark_y), (x + tw / 2 - 11, mark_y + 16), (x + tw / 2 + 11, mark_y + 16)], fill=ACCENT)
                d.text((x + tw / 2, mark_y + 34), 'FRONT', font=ft(FB, 17), fill=ACCENT, anchor='mm')
                d.text((x + tw / 2, mark_y + 56), 'firstWaiting()', font=ft(FR, 15), fill=ACCENT, anchor='mm')
            if i == rear and rear < slots:
                d.polygon([(x + tw / 2, mark_y), (x + tw / 2 - 11, mark_y + 16), (x + tw / 2 + 11, mark_y + 16)], fill=MUTED)
                d.text((x + tw / 2, mark_y + 34), 'REAR', font=ft(FB, 17), fill=MUTED, anchor='mm')
                d.text((x + tw / 2, mark_y + 56), 'totalIssued', font=ft(FR, 15), fill=MUTED, anchor='mm')

        d.line([(x0, 352), (W - x0, 352)], fill=LINE, width=2)
        d.text((W / 2, 388), caption, font=ft(FB, 22), fill=INK, anchor='mm')
        frames.append(im)

    durations = [2600] * (len(frames) - 1) + [3600]
    frames[0].save(ROOT / 'fifo.gif', save_all=True, append_images=frames[1:],
                   duration=durations, loop=0, optimize=False)
    frames[3].save(ROOT / 'fifo_still.png')
    print('fifo.gif')


if __name__ == '__main__':
    make_student_flow()
    make_staff_flow()
    make_fifo()
