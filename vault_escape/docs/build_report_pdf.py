#!/usr/bin/env python3
"""Build a six-page PDF version of Project_Report.md using ReportLab."""

from pathlib import Path
from xml.sax.saxutils import escape

from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER
from reportlab.lib.pagesizes import A4, landscape
from reportlab.lib.styles import ParagraphStyle
from reportlab.pdfgen import canvas
from reportlab.platypus import Paragraph, Table, TableStyle


ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "docs"
SCREENSHOTS = DOCS / "screenshots"
OUTPUT = DOCS / "Project_Report.pdf"
PAGE_W, PAGE_H = landscape(A4)
LEFT = 38
RIGHT = PAGE_W - 38
CONTENT_TOP = PAGE_H - 54
CONTENT_BOTTOM = 38

INK = colors.HexColor("#24332D")
MUTED = colors.HexColor("#65766D")
GOLD = colors.HexColor("#E7BE67")
TEAL = colors.HexColor("#3D8877")
PANEL = colors.HexColor("#EEF2EE")
GRID = colors.HexColor("#CBD5CE")
WHITE = colors.white

BODY = ParagraphStyle(
    "Body",
    fontName="Helvetica",
    fontSize=9.1,
    leading=12.4,
    textColor=INK,
    spaceAfter=0,
)
SMALL = ParagraphStyle(
    "Small",
    parent=BODY,
    fontSize=8.15,
    leading=10.4,
)
CAPTION = ParagraphStyle(
    "Caption",
    parent=SMALL,
    fontName="Helvetica-Oblique",
    textColor=MUTED,
    alignment=TA_CENTER,
)
CELL = ParagraphStyle(
    "Cell",
    parent=SMALL,
    fontSize=7.8,
    leading=9.4,
)
CELL_HEAD = ParagraphStyle(
    "CellHead",
    parent=CELL,
    fontName="Helvetica-Bold",
    textColor=WHITE,
)
NODE = ParagraphStyle(
    "Node",
    parent=SMALL,
    alignment=TA_CENTER,
    fontSize=8,
    leading=10,
    textColor=INK,
)


def draw_page_chrome(pdf, page, title):
    pdf.setFillColor(TEAL)
    pdf.rect(0, PAGE_H - 12, PAGE_W, 12, stroke=0, fill=1)
    pdf.setFillColor(INK)
    pdf.setFont("Helvetica-Bold", 9)
    pdf.drawString(LEFT, PAGE_H - 31, "VAULT HEIST  /  PROJECT REPORT")
    pdf.setFillColor(MUTED)
    pdf.setFont("Helvetica", 8)
    pdf.drawRightString(RIGHT, PAGE_H - 31, title)
    pdf.setStrokeColor(GRID)
    pdf.line(LEFT, 29, RIGHT, 29)
    pdf.setFont("Helvetica", 8)
    pdf.setFillColor(MUTED)
    pdf.drawString(LEFT, 17, "C++17 graph-algorithms game")
    pdf.drawRightString(RIGHT, 17, "Page %d of 6" % page)


def heading(pdf, text, y, size=17):
    pdf.setFillColor(INK)
    pdf.setFont("Helvetica-Bold", size)
    pdf.drawString(LEFT, y, text)
    pdf.setFillColor(GOLD)
    pdf.roundRect(LEFT, y - 8, 44, 3, 1.5, stroke=0, fill=1)
    return y - 24


def paragraph(pdf, text, x, top, width, style=BODY, gap=7):
    obj = Paragraph(text, style)
    _, height = obj.wrap(width, PAGE_H)
    bottom = top - height
    if bottom < CONTENT_BOTTOM:
        raise ValueError("Text overflow at y=%.1f: %s" % (bottom, text[:80]))
    obj.drawOn(pdf, x, bottom)
    return bottom - gap


def fit_image(path, max_width, max_height):
    from reportlab.lib.utils import ImageReader

    if not path.is_file():
        raise FileNotFoundError(
            "Missing screenshot %s. Run tools/make_screenshots first." % path
        )
    image = ImageReader(str(path))
    width, height = image.getSize()
    scale = min(max_width / float(width), max_height / float(height))
    return image, width * scale, height * scale


def place_image(pdf, path, x, top, max_width, max_height):
    image, width, height = fit_image(path, max_width, max_height)
    y = top - height
    if y < CONTENT_BOTTOM:
        raise ValueError("Image overflow: %s" % path)
    pdf.drawImage(image, x, y, width=width, height=height, preserveAspectRatio=True)
    return y, width, height


def draw_architecture(pdf):
    labels = [
        ("Player input", "GameApp"),
        ("Level controller", "LevelManager + mission controllers"),
        ("Graph + algorithms", "Graph + GraphAlgorithms"),
        ("Visualization", "Renderer + StatePanel + AnimationController"),
        ("Feedback", "Validator + ScoreManager"),
    ]
    gap = 8
    box_width = (RIGHT - LEFT - gap * 4) / 5.0
    box_height = 78
    x = LEFT
    y = 328
    for index, (title, modules) in enumerate(labels):
        pdf.setFillColor(PANEL if index % 2 == 0 else colors.HexColor("#E3ECE6"))
        pdf.setStrokeColor(TEAL)
        pdf.roundRect(x, y, box_width, box_height, 8, stroke=1, fill=1)
        text = Paragraph(
            "<b>%s</b><br/><font size='7'>%s</font>" % (escape(title), escape(modules)),
            NODE,
        )
        _, h = text.wrap(box_width - 12, box_height - 10)
        text.drawOn(pdf, x + 6, y + (box_height - h) / 2)
        if index < len(labels) - 1:
            start = x + box_width + 1
            end = x + box_width + gap - 1
            mid = y + box_height / 2
            pdf.setStrokeColor(TEAL)
            pdf.setLineWidth(1.5)
            pdf.line(start, mid, end, mid)
            pdf.line(end - 4, mid + 4, end, mid)
            pdf.line(end - 4, mid - 4, end, mid)
        x += box_width + gap


def draw_table(pdf, rows, widths, top, row_heights=None):
    cooked = []
    for row_index, row in enumerate(rows):
        style = CELL_HEAD if row_index == 0 else CELL
        cooked.append([Paragraph(value, style) for value in row])
    table = Table(cooked, colWidths=widths, rowHeights=row_heights, repeatRows=1)
    table.setStyle(
        TableStyle(
            [
                ("BACKGROUND", (0, 0), (-1, 0), TEAL),
                ("BACKGROUND", (0, 1), (-1, -1), WHITE),
                ("GRID", (0, 0), (-1, -1), 0.45, GRID),
                ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
                ("LEFTPADDING", (0, 0), (-1, -1), 5),
                ("RIGHTPADDING", (0, 0), (-1, -1), 5),
                ("TOPPADDING", (0, 0), (-1, -1), 4),
                ("BOTTOMPADDING", (0, 0), (-1, -1), 4),
            ]
        )
    )
    _, height = table.wrap(sum(widths), PAGE_H)
    bottom = top - height
    if bottom < CONTENT_BOTTOM:
        raise ValueError("Table overflow: bottom y=%.1f" % bottom)
    table.drawOn(pdf, LEFT, bottom)
    return bottom


def page_one(pdf):
    draw_page_chrome(pdf, 1, "1. Overview and gameplay")
    y = heading(pdf, "1. Overview and gameplay", CONTENT_TOP)
    y = paragraph(
        pdf,
        "<b>Prepared by:</b> Yusha (i252620) and Hussain (i252067)",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    y = paragraph(
        pdf,
        "Vault Heist is a C++17 learning game for Design and Analysis of "
        "Algorithms. Ten missions across five acts turn graph algorithms into "
        "player decisions: inspect a representation, choose a traversal step, "
        "relax a route, build a spanning tree, expose a cycle, or route flow.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    y = paragraph(
        pdf,
        "A mission controller accepts graph clicks and contextual actions, then "
        "publishes the algorithm state as a renderer-neutral Scene. The graph "
        "and state panel update together. Wrong decisions add mistakes and "
        "heat; a result clears only after independent validation.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    y = paragraph(
        pdf,
        "<b>Step</b> performs one assisted action. <b>Run</b> animates assisted "
        "actions; starting it caps the final score at one star. Invalid results "
        "or exhausted heat earn zero stars. Route level 2.1 uses its own "
        "reference-cost threshold; other levels score on mistakes plus assists.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    y -= 3
    image_path = SCREENSHOTS / "level_1_2_mid.png"
    _, image_width, image_height = fit_image(image_path, RIGHT - LEFT, 325)
    x = (PAGE_W - image_width) / 2
    y, _, _ = place_image(pdf, image_path, x, y, RIGHT - LEFT, 325)
    paragraph(
        pdf,
        "Figure 1. Level 1.2 after three bot actions: the live graph and panel "
        "show the traversal mission's current state.",
        LEFT,
        y - 5,
        RIGHT - LEFT,
        CAPTION,
        gap=0,
    )
    pdf.showPage()


def page_two(pdf):
    draw_page_chrome(pdf, 2, "2. Architecture")
    y = heading(pdf, "2. Architecture", CONTENT_TOP)
    draw_architecture(pdf)
    y = 296
    y = paragraph(
        pdf,
        "<b>Input to feedback.</b> GameApp interprets mouse and keyboard "
        "events. LevelManager creates a mission controller, which owns its "
        "graph and algorithm machine. The machine advances only on a valid "
        "decision; the controller composes its updated graph/state into Scene.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    y = paragraph(
        pdf,
        "<b>Rendering boundary.</b> Renderer draws vertices, edges, marks, and "
        "algorithm cues. StatePanel renders tables, chips, text, and recent "
        "actions. AnimationController schedules Run ticks without owning graph "
        "logic. None of these display modules is required by core tests.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    y = paragraph(
        pdf,
        "<b>Correctness and score.</b> Validator checks certificates from the "
        "controller's final machine state; ScoreManager derives heat, events, "
        "and stars. The result view reports both validation and scoring, while "
        "CampaignProgress persists each level's best stars.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    pdf.showPage()


def page_three(pdf):
    draw_page_chrome(pdf, 3, "3. Graph representation")
    y = heading(pdf, "3. Graph representation", CONTENT_TOP)
    sections = [
        (
            "Vertex and edge records",
            "A Vertex stores a stable integer ID, label, and drawing coordinates. "
            "An Edge stores its stable ID, endpoint IDs, weight, capacity, and "
            "directed flag. IDs follow insertion order and are used by scenes, "
            "algorithm machines, traces, and validators.",
        ),
        (
            "Adjacency lists and deterministic order",
            "Graph stores an edge list plus one adjacency list per vertex. An "
            "undirected edge appears in both endpoint lists; a directed edge "
            "appears only at its source. Each adjacency entry stores destination "
            "and edge ID. Entries are sorted by (destination, edge ID), yielding "
            "repeatable traversal and explicit identity for parallel edges.",
        ),
        (
            "Directedness, weights, and capacity",
            "One model supports directed/undirected edges, negative or positive "
            "weights, and flow capacities. Direction controls adjacency and "
            "reachability; weights serve shortest paths and spanning trees; "
            "capacities are used by the residual-flow algorithm.",
        ),
        (
            "Why lists, matrices, and edge lists",
            "Adjacency lists use O(V + E) storage and scan neighbours in O(deg(v)). "
            "A matrix uses O(V^2) storage and gives direct edge lookup, making "
            "the space/time trade-off concrete in level 1.1. The edge list stores "
            "each street once and is convenient for algorithms that inspect all "
            "edges, such as Bellman-Ford and Kruskal.",
        ),
    ]
    for title, text in sections:
        y = paragraph(pdf, "<b>%s.</b> %s" % (title, text), LEFT, y, RIGHT - LEFT)
    y = paragraph(
        pdf,
        "<b>Stable model boundary.</b> The core graph is Raylib-free. The GUI "
        "receives a Scene snapshot, so rendering styles and labels do not change "
        "the graph or algorithm data.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    pdf.showPage()


def page_four(pdf):
    draw_page_chrome(pdf, 4, "4. Algorithm approach")
    y = heading(pdf, "4. Algorithm approach", CONTENT_TOP)
    y = paragraph(
        pdf,
        "Every mission algorithm exposes a machine state and legal transitions "
        "for visible, player-paced execution. The costs below assume adjacency "
        "lists; heap bounds assume binary heaps. Kruskal includes sorting, and "
        "Dijkstra assumes non-negative edge weights.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    rows = [
        ["Algorithm", "Approach / assumptions", "Time"],
        ["BFS", "FIFO queue; scan vertices and adjacency entries.", "O(V + E)"],
        ["DFS", "Explicit traversal stack; scan vertices and adjacency entries.", "O(V + E)"],
        ["Dijkstra", "Lazy binary heap; non-negative weights.", "O((V + E) log V)"],
        ["Bellman-Ford", "Repeated directed-arc relaxation; reachable negative-cycle detection.", "O(VE)"],
        ["Kruskal + UF", "Sort edges; union by rank and path compression.", "O(E log E)"],
        ["Prim", "Lazy binary heap of edges crossing the current tree boundary.", "O(E log V)"],
        ["Kahn topological sort", "Queue of zero-in-degree vertices in a directed graph.", "O(V + E)"],
        ["Bipartite BFS", "Two-colour BFS across every component.", "O(V + E)"],
        ["Bridges / AP", "Iterative low-link DFS; parent edge IDs support parallel edges.", "O(V + E)"],
        ["Edmonds-Karp", "BFS shortest augmenting paths in the residual graph.", "O(VE^2)"],
    ]
    widths = [125, 530, RIGHT - LEFT - 655]
    draw_table(pdf, rows, widths, y)
    y = 160
    paragraph(
        pdf,
        "Mission support routines also compute connected components, "
        "undirected-cycle certificates, and graph representation facts. "
        "Machines return structured results; independent validators verify "
        "properties rather than replaying the machine's decision sequence.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    pdf.showPage()


def page_five(pdf):
    draw_page_chrome(pdf, 5, "5. Testing and validation")
    y = heading(pdf, "5. Testing and validation", CONTENT_TOP)
    y = paragraph(
        pdf,
        "<b>Recorded result:</b> the checked-in docs/TEST_REPORT.md summarizes "
        "<b>14 suites, 1,040 passed, 0 failed</b>. The table totals are copied "
        "from that report.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    suite_rows = [
        ["Suite", "Passed", "Suite", "Passed", "Suite", "Passed"],
        ["avl", "58", "bots", "250", "campaign-a", "42"],
        ["containers", "173", "cuts", "19", "flow", "31"],
        ["levels", "127", "mst", "45", "order", "54"],
        ["paths", "47", "random", "6", "score", "49"],
        ["traversal", "59", "validator", "80", "TOTAL", "1,040"],
    ]
    suite_table = Table(
        [[Paragraph(escape(value), CELL_HEAD if r == 0 else CELL) for value in row]
         for r, row in enumerate(suite_rows)],
        colWidths=[120, 55, 120, 55, 120, 55],
    )
    suite_table.setStyle(
        TableStyle(
            [
                ("BACKGROUND", (0, 0), (-1, 0), TEAL),
                ("GRID", (0, 0), (-1, -1), 0.45, GRID),
                ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
                ("LEFTPADDING", (0, 0), (-1, -1), 5),
                ("RIGHTPADDING", (0, 0), (-1, -1), 5),
                ("TOPPADDING", (0, 0), (-1, -1), 4),
                ("BOTTOMPADDING", (0, 0), (-1, -1), 4),
            ]
        )
    )
    _, height = suite_table.wrap(RIGHT - LEFT, PAGE_H)
    y -= height
    if y < CONTENT_BOTTOM:
        raise ValueError("Suite table overflow")
    suite_table.drawOn(pdf, LEFT, y)
    y -= 17
    y = paragraph(
        pdf,
        "<b>Validator coverage.</b> The independent checks cover traversal "
        "uniqueness and parents; shortest-path feasibility and routes; MST "
        "structure and minimum weight; topological orders and cycle certificates; "
        "bipartite colouring and odd cycles; bridges/articulation points by "
        "removal; and flow capacity, conservation, and minimum cuts.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    y = paragraph(
        pdf,
        "<b>Bot gate and random checks.</b> Bot tests cover perfect clears, "
        "assisted Step/Run scoring, mistakes, scene sizes, and randomized "
        "controller calls. The random suite cross-checks shortest paths against "
        "Bellman-Ford, MSTs against exhaustive subsets, flows against cuts, "
        "bridges against removal, and topological/bipartite certificates. "
        "The report logs six random-suite checks; engine notes describe 1,000 "
        "cases per property.",
        LEFT,
        y,
        RIGHT - LEFT,
    )
    paragraph(
        pdf,
        "The numbers above are the checked-in report's recorded totals; run "
        "make test and make report to refresh them after code changes.",
        LEFT,
        y,
        RIGHT - LEFT,
        SMALL,
        gap=0,
    )
    pdf.showPage()


def page_six(pdf):
    draw_page_chrome(pdf, 6, "6. Execution evidence / 7. Limitations")
    y = heading(pdf, "6. Execution evidence", CONTENT_TOP)
    gap = 18
    image_width = (RIGHT - LEFT - gap) / 2.0
    mid_path = SCREENSHOTS / "level_2_1_mid.png"
    end_path = SCREENSHOTS / "level_5_2_end.png"
    _, w1, h1 = fit_image(mid_path, image_width, 260)
    _, w2, h2 = fit_image(end_path, image_width, 260)
    max_height = max(h1, h2)
    image_top = y
    left_x = LEFT + (image_width - w1) / 2.0
    right_x = LEFT + image_width + gap + (image_width - w2) / 2.0
    place_image(pdf, mid_path, left_x, image_top, image_width, 260)
    place_image(pdf, end_path, right_x, image_top, image_width, 260)
    caption_top = image_top - max_height - 9
    paragraph(
        pdf,
        "Figure 2. Level 2.1 after three bot actions: Dijkstra has settled early "
        "vertices and exposes tentative distances.",
        LEFT,
        caption_top,
        image_width,
        CAPTION,
        gap=0,
    )
    paragraph(
        pdf,
        "Figure 3. Level 5.2 after bot completion: the final flow/cut state is "
        "visible after the residual-path sequence.",
        LEFT + image_width + gap,
        caption_top,
        image_width,
        CAPTION,
        gap=0,
    )
    limit_top = caption_top - 42
    limit_top = paragraph(
        pdf,
        "<b>7. Limitations.</b> The ten campaign graphs are small and fixed for "
        "instruction. Exhaustive MST/flow and removal-based validator checks "
        "are suitable for these fixtures, not large production graphs. The GUI "
        "requires Raylib and a desktop graphics context; Linux display behavior "
        "and other window configurations require target-machine verification.",
        LEFT,
        limit_top,
        RIGHT - LEFT,
    )
    paragraph(
        pdf,
        "The screenshot CLI advances bot actions, not arbitrary player input. "
        "The Level 5.1 bot marks and submits immediately, so its nominal mid "
        "capture may already represent completion.",
        LEFT,
        limit_top,
        RIGHT - LEFT,
        SMALL,
        gap=0,
    )
    pdf.showPage()


def main():
    if not (SCREENSHOTS / "level_1_2_mid.png").is_file():
        raise SystemExit(
            "Screenshots are missing; run tools/make_screenshots.sh or "
            "tools/make_screenshots.bat first."
        )
    pdf = canvas.Canvas(str(OUTPUT), pagesize=(PAGE_W, PAGE_H), pageCompression=1)
    pdf.setTitle("Vault Heist: The Escape Network - Project Report")
    pdf.setAuthor("Yusha (i252620); Hussain (i252067)")
    page_one(pdf)
    page_two(pdf)
    page_three(pdf)
    page_four(pdf)
    page_five(pdf)
    page_six(pdf)
    pdf.save()
    print("Wrote %s (6 pages)" % OUTPUT)


if __name__ == "__main__":
    main()
