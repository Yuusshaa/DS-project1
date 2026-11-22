"""Render Project_Report.md and its relative screenshot assets to PDF."""

from pathlib import Path
import re

from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER
from reportlab.lib.pagesizes import letter
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import inch
from reportlab.platypus import (
    Image,
    PageBreak,
    Paragraph,
    Preformatted,
    SimpleDocTemplate,
    Spacer,
    Table,
    TableStyle,
)


HERE = Path(__file__).resolve().parent
SOURCE = HERE / "Project_Report.md"
OUTPUT = HERE / "Vault_Heist_Project_Report.pdf"


def xml_escape(text):
    return (text.replace("&", "&amp;").replace("<", "&lt;")
            .replace(">", "&gt;"))


def inline_markup(text):
    text = xml_escape(text)
    text = re.sub(r"`([^`]+)`", r'<font name="Courier">\1</font>', text)
    text = re.sub(r"\*\*(.+?)\*\*", r"<b>\1</b>", text)
    text = re.sub(r"\*([^*]+)\*", r"<i>\1</i>", text)
    text = re.sub(r"\[([^]]+)\]\(([^)]+)\)", r"\1", text)
    return text


def footer(canvas, document):
    canvas.saveState()
    canvas.setStrokeColor(colors.HexColor("#b5c3bc"))
    canvas.setLineWidth(0.4)
    canvas.line(0.75 * inch, 0.58 * inch, 7.75 * inch, 0.58 * inch)
    canvas.setFont("Helvetica", 8)
    canvas.setFillColor(colors.HexColor("#52645b"))
    canvas.drawString(0.75 * inch, 0.38 * inch, "Vault Heist - Project Report")
    canvas.drawRightString(7.75 * inch, 0.38 * inch, str(document.page))
    canvas.restoreState()


def build():
    styles = getSampleStyleSheet()
    styles.add(ParagraphStyle(
        name="TitleCustom", parent=styles["Title"], fontName="Helvetica-Bold",
        fontSize=21, leading=26, textColor=colors.HexColor("#18352b"),
        alignment=TA_CENTER, spaceAfter=12,
    ))
    styles.add(ParagraphStyle(
        name="H1Custom", parent=styles["Heading1"], fontName="Helvetica-Bold",
        fontSize=16, leading=19, textColor=colors.HexColor("#18352b"),
        spaceBefore=8, spaceAfter=7, keepWithNext=True,
    ))
    styles.add(ParagraphStyle(
        name="H2Custom", parent=styles["Heading2"], fontName="Helvetica-Bold",
        fontSize=11, leading=14, textColor=colors.HexColor("#345b4c"),
        spaceBefore=7, spaceAfter=4, keepWithNext=True,
    ))
    styles.add(ParagraphStyle(
        name="BodyCustom", parent=styles["BodyText"], fontName="Helvetica",
        fontSize=8.2, leading=10.5, spaceAfter=4,
    ))
    styles.add(ParagraphStyle(
        name="SmallCustom", parent=styles["BodyText"], fontName="Helvetica",
        fontSize=7.2, leading=8.7, spaceAfter=1,
    ))
    styles.add(ParagraphStyle(
        name="CodeCustom", parent=styles["Code"], fontName="Courier",
        fontSize=6.6, leading=8, leftIndent=8, rightIndent=8,
        backColor=colors.HexColor("#f1f4f2"), borderPadding=5,
        spaceBefore=3, spaceAfter=5,
    ))
    styles.add(ParagraphStyle(
        name="QuoteCustom", parent=styles["BodyText"], fontName="Helvetica-Oblique",
        fontSize=8.2, leading=11, leftIndent=12, rightIndent=8,
        textColor=colors.HexColor("#46584f"), spaceAfter=5,
    ))

    document = SimpleDocTemplate(
        str(OUTPUT), pagesize=letter,
        rightMargin=0.75 * inch, leftMargin=0.75 * inch,
        topMargin=0.65 * inch, bottomMargin=0.78 * inch,
        title="Vault Heist Project Report",
        author="Vault Heist project team",
    )
    story = []
    lines = SOURCE.read_text(encoding="utf-8").splitlines()
    i = 0
    in_code = False
    code_lines = []
    first_title = True
    while i < len(lines):
        line = lines[i]
        if line.startswith("```"):
            if in_code:
                story.append(Preformatted("\n".join(code_lines), styles["CodeCustom"]))
                code_lines = []
                in_code = False
            else:
                in_code = True
            i += 1
            continue
        if in_code:
            code_lines.append(line)
            i += 1
            continue
        if line.startswith("## Page "):
            story.append(PageBreak())
            story.append(Paragraph(inline_markup(line[3:]), styles["H1Custom"]))
            i += 1
            continue
        if line.startswith("# "):
            style = styles["TitleCustom"] if first_title else styles["H1Custom"]
            first_title = False
            story.append(Paragraph(inline_markup(line[2:]), style))
            i += 1
            continue
        if line.startswith("### "):
            story.append(Paragraph(inline_markup(line[4:]), styles["H2Custom"]))
            i += 1
            continue
        if line.startswith("!["):
            match = re.match(r"!\[[^]]*\]\(([^)]+)\)", line)
            if match:
                image_path = (HERE / match.group(1)).resolve()
                if image_path.exists():
                    img = Image(str(image_path))
                    max_w, max_h = 6.6 * inch, 2.35 * inch
                    factor = min(max_w / img.imageWidth, max_h / img.imageHeight, 1.0)
                    img.drawWidth = img.imageWidth * factor
                    img.drawHeight = img.imageHeight * factor
                    img.hAlign = "CENTER"
                    story.append(img)
                    story.append(Spacer(1, 4))
            i += 1
            continue
        if line.startswith("> "):
            story.append(Paragraph(inline_markup(line[2:]), styles["QuoteCustom"]))
            i += 1
            continue
        if line.startswith("| "):
            rows = []
            while i < len(lines) and lines[i].startswith("|"):
                row = [cell.strip() for cell in lines[i].strip().strip("|").split("|")]
                if not all(re.fullmatch(r":?-{3,}:?", cell) for cell in row):
                    rows.append([Paragraph(inline_markup(cell), styles["SmallCustom"]) for cell in row])
                i += 1
            if rows:
                col_count = max(map(len, rows))
                width = 6.95 * inch / col_count
                table = Table(rows, colWidths=[width] * col_count, repeatRows=1, hAlign="LEFT")
                table.setStyle(TableStyle([
                    ("BACKGROUND", (0, 0), (-1, 0), colors.HexColor("#e5eee9")),
                    ("TEXTCOLOR", (0, 0), (-1, 0), colors.HexColor("#18352b")),
                    ("FONTNAME", (0, 0), (-1, 0), "Helvetica-Bold"),
                    ("GRID", (0, 0), (-1, -1), 0.35, colors.HexColor("#aebdb4")),
                    ("VALIGN", (0, 0), (-1, -1), "TOP"),
                    ("LEFTPADDING", (0, 0), (-1, -1), 4),
                    ("RIGHTPADDING", (0, 0), (-1, -1), 4),
                    ("TOPPADDING", (0, 0), (-1, -1), 3),
                    ("BOTTOMPADDING", (0, 0), (-1, -1), 3),
                ]))
                story.extend([table, Spacer(1, 5)])
            continue
        if re.match(r"^\s*[-*] ", line) or re.match(r"^\s*\d+\. ", line):
            item = re.sub(r"^\s*(?:[-*]|\d+\.)\s+", "", line)
            story.append(Paragraph("&#8226; " + inline_markup(item), styles["BodyCustom"]))
            i += 1
            continue
        if line.strip() == "---" or not line.strip():
            i += 1
            continue
        para = [line.strip()]
        i += 1
        while i < len(lines) and lines[i].strip() and not lines[i].startswith(("#", "> ", "![", "| ", "```")) and not re.match(r"^\s*(?:[-*]|\d+\.)\s+", lines[i]):
            para.append(lines[i].strip())
            i += 1
        story.append(Paragraph(inline_markup(" ".join(para)), styles["BodyCustom"]))

    document.build(story, onFirstPage=footer, onLaterPages=footer)
    print(OUTPUT)


if __name__ == "__main__":
    build()
