from __future__ import annotations

import re
import shutil
import subprocess
import textwrap
from pathlib import Path

from docx import Document
from docx.enum.section import WD_SECTION
from docx.enum.table import WD_ALIGN_VERTICAL, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Inches, Pt, RGBColor
from PIL import Image, ImageDraw, ImageFont


ROOT = Path(__file__).resolve().parents[1]
OUT_DIR = ROOT / "laporan_assets_template"
OUT_DOCX = ROOT / "Laporan Makalah Alpro - Sistem Catatan Pesanan Kasir ke Dapur Sesuai Template.docx"
EXE = ROOT / "kasir_dapur.exe"
PY_FONT_CANDIDATES = [
    Path("C:/Windows/Fonts/consola.ttf"),
    Path("C:/Windows/Fonts/Consolas.ttf"),
    Path("C:/Windows/Fonts/cour.ttf"),
]
TEXT_FONT_CANDIDATES = [
    Path("C:/Windows/Fonts/times.ttf"),
    Path("C:/Windows/Fonts/arial.ttf"),
]


def ensure_dir() -> None:
    OUT_DIR.mkdir(exist_ok=True)


def font(size: int, mono: bool = False, bold: bool = False):
    candidates = PY_FONT_CANDIDATES if mono else TEXT_FONT_CANDIDATES
    if not mono and bold:
        candidates = [Path("C:/Windows/Fonts/timesbd.ttf"), Path("C:/Windows/Fonts/arialbd.ttf")] + candidates
    for candidate in candidates:
        if candidate.exists():
            return ImageFont.truetype(str(candidate), size=size)
    return ImageFont.load_default()


def set_cell_shading(cell, fill: str) -> None:
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:fill"), fill)
    tc_pr.append(shd)


def set_cell_border(cell, color: str = "FFFFFF", size: str = "8") -> None:
    tc = cell._tc
    tc_pr = tc.get_or_add_tcPr()
    borders = tc_pr.first_child_found_in("w:tcBorders")
    if borders is None:
        borders = OxmlElement("w:tcBorders")
        tc_pr.append(borders)
    for edge in ("top", "left", "bottom", "right"):
        tag = "w:{}".format(edge)
        element = borders.find(qn(tag))
        if element is None:
            element = OxmlElement(tag)
            borders.append(element)
        element.set(qn("w:val"), "single")
        element.set(qn("w:sz"), size)
        element.set(qn("w:space"), "0")
        element.set(qn("w:color"), color)


def set_cell_text(cell, text: str, bold: bool = False, color: str = "000000", size: int = 12) -> None:
    cell.text = ""
    paragraph = cell.paragraphs[0]
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER if bold else WD_ALIGN_PARAGRAPH.LEFT
    run = paragraph.add_run(text)
    run.bold = bold
    run.font.name = "Times New Roman"
    run.font.size = Pt(size)
    run.font.color.rgb = RGBColor.from_string(color)
    cell.vertical_alignment = WD_ALIGN_VERTICAL.CENTER


def run_program(name: str, inputs: list[str]) -> str:
    input_text = "\n".join(inputs) + "\n"
    result = subprocess.run(
        [str(EXE)],
        input=input_text,
        text=True,
        encoding="utf-8",
        errors="replace",
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        cwd=ROOT,
        timeout=20,
    )
    output = result.stdout.replace("\r\n", "\n")
    (OUT_DIR / f"{name}.txt").write_text(output, encoding="utf-8")
    return output


def chunk_text(text: str, max_lines: int = 32) -> list[str]:
    lines = [line.rstrip() for line in text.splitlines()]
    chunks: list[list[str]] = []
    current: list[str] = []
    for line in lines:
        if len(line) > 110:
            wrapped = textwrap.wrap(line, 110) or [line]
        else:
            wrapped = [line]
        for item in wrapped:
            current.append(item)
            if len(current) >= max_lines:
                chunks.append(current)
                current = []
    if current:
        chunks.append(current)
    return ["\n".join(chunk) for chunk in chunks]


def terminal_image(title: str, body: str, filename: str, max_lines: int = 34) -> Path:
    lines = body.splitlines()[:max_lines]
    mono = font(17, mono=True)
    title_font = font(22, bold=True)
    line_h = 24
    pad = 30
    width = 1280
    height = pad * 2 + 44 + max(1, len(lines)) * line_h
    img = Image.new("RGB", (width, height), "#111827")
    draw = ImageDraw.Draw(img)
    draw.rounded_rectangle((16, 16, width - 16, height - 16), radius=18, fill="#0B1220", outline="#334155", width=2)
    draw.rectangle((16, 16, width - 16, 62), fill="#1E293B")
    draw.text((pad, 30), title, font=title_font, fill="#E5E7EB", anchor="lm")
    y = 84
    for line in lines:
        draw.text((pad, y), line, font=mono, fill="#D1D5DB")
        y += line_h
    path = OUT_DIR / filename
    img.save(path)
    return path


def code_image(title: str, source_path: Path, start: int, end: int, filename: str) -> Path:
    lines = source_path.read_text(encoding="utf-8").splitlines()
    snippet = lines[start - 1 : end]
    mono = font(17, mono=True)
    title_font = font(22, bold=True)
    line_h = 24
    pad = 30
    width = 1320
    height = 92 + len(snippet) * line_h + pad
    img = Image.new("RGB", (width, height), "#0F172A")
    draw = ImageDraw.Draw(img)
    draw.rounded_rectangle((16, 16, width - 16, height - 16), radius=18, fill="#111827", outline="#334155", width=2)
    draw.rectangle((16, 16, width - 16, 62), fill="#1F2937")
    draw.text((pad, 39), title, font=title_font, fill="#F9FAFB", anchor="lm")
    y = 84
    for idx, line in enumerate(snippet, start=start):
        draw.text((pad, y), f"{idx:>3}", font=mono, fill="#94A3B8")
        draw.text((pad + 62, y), line.replace("\t", "    "), font=mono, fill="#E5E7EB")
        y += line_h
    path = OUT_DIR / filename
    img.save(path)
    return path


def flowchart_image() -> Path:
    width, height = 1500, 1900
    img = Image.new("RGB", (width, height), "#FFFFFF")
    draw = ImageDraw.Draw(img)
    title_font = font(38, bold=True)
    box_font = font(24, bold=True)
    small_font = font(21)
    draw.text((width / 2, 55), "Flowchart Alur Logika Sistem Kasir ke Dapur", font=title_font, fill="#0F172A", anchor="mm")

    boxes = [
        ("Mulai", "Program melakukan seed data menu awal", 80),
        ("Menu Utama", "Pilih role: Kasir, Koki, atau Keluar", 230),
        ("Kasir", "Lihat menu, buat pesanan, tambah item, cek detail", 390),
        ("Validasi Pesanan", "Jika belum ada item, pesanan tidak dikirim", 550),
        ("Kirim ke Dapur", "Pesanan masuk ke Queue antrean dapur berstatus Menunggu", 710),
        ("Koki", "Lihat antrean dan proses pesanan berikutnya", 870),
        ("Pesanan Aktif", "Queue di-dequeue, status berubah Diproses, masuk Double Linked List", 1030),
        ("Selesai", "Koki menandai selesai, pesanan masuk Stack riwayat", 1210),
        ("Riwayat", "Riwayat tampil dengan prinsip LIFO dan pesanan terakhir dapat dilihat", 1370),
        ("Keluar", "Program selesai", 1530),
    ]
    x, w, h = 250, 1000, 96
    for i, (head, desc, y) in enumerate(boxes):
        fill = "#E0F2FE" if i in (1, 2, 5) else "#F8FAFC"
        outline = "#0369A1" if i in (1, 2, 5) else "#64748B"
        draw.rounded_rectangle((x, y, x + w, y + h), radius=18, fill=fill, outline=outline, width=3)
        draw.text((x + 26, y + 28), head, font=box_font, fill="#0F172A", anchor="lm")
        draw.text((x + 300, y + 28), desc, font=small_font, fill="#334155", anchor="lm")
        if i < len(boxes) - 1:
            ax = width // 2
            draw.line((ax, y + h + 8, ax, boxes[i + 1][2] - 12), fill="#334155", width=4)
            draw.polygon([(ax - 12, boxes[i + 1][2] - 12), (ax + 12, boxes[i + 1][2] - 12), (ax, boxes[i + 1][2] + 8)], fill="#334155")
    path = OUT_DIR / "flowchart_alur_logika.png"
    img.save(path)
    return path


def compile_if_needed() -> None:
    if EXE.exists():
        return
    command = [
        "g++",
        "-std=c++17",
        "-Wall",
        "-Wextra",
        "-pedantic",
        "main.cpp",
        "src/MenuList.cpp",
        "src/OrderQueue.cpp",
        "src/HistoryStack.cpp",
        "src/ActiveOrderList.cpp",
        "src/CategoryTree.cpp",
        "-o",
        "kasir_dapur.exe",
    ]
    subprocess.run(command, cwd=ROOT, check=True, timeout=30)


def create_program_captures() -> dict[str, list[Path]]:
    normal_inputs = [
        "1", "1", "2", "Meja 4", "3", "1", "2", "Tidak pedas", "y",
        "4", "2", "Es sedikit", "n", "4", "5", "7", "8",
        "2", "1", "2", "3", "1", "3", "1", "4", "4", "1", "5", "6", "3",
    ]
    extreme_inputs = [
        "1", "2", "Meja 99", "3",
        "1", "100", "Pesanan jumlah besar", "y",
        "2", "80", "Untuk rombongan", "y",
        "3", "75", "Tanpa kecap", "y",
        "4", "120", "Es normal", "y",
        "5", "90", "Jeruk banyak", "y",
        "6", "60", "Panas", "y",
        "7", "45", "Potong kecil", "y",
        "8", "30", "Porsi kecil", "n",
        "4", "5", "7", "8", "3",
    ]
    invalid_inputs = [
        "x", "9", "2", "1", "2", "4", "1", "5", "6",
        "1", "5", "3", "2", "",
        "3", "99", "n", "3", "1", "0", "abc", "1", "", "n",
        "5", "8", "3",
    ]
    outputs = {
        "normal": run_program("output_normal", normal_inputs),
        "extreme": run_program("output_extreme", extreme_inputs),
        "invalid": run_program("output_invalid", invalid_inputs),
    }

    captures: dict[str, list[Path]] = {}
    for key, text in outputs.items():
        paths = []
        chunks = chunk_text(text, max_lines=32)
        for i, chunk in enumerate(chunks[:4], start=1):
            paths.append(terminal_image(f"Capture Program - {key.title()} {i}", chunk, f"capture_{key}_{i}.png"))
        captures[key] = paths
    return captures


def create_code_captures() -> list[Path]:
    main = ROOT / "main.cpp"
    return [
        code_image("Kode Inti - Validasi Input Angka", main, 19, 34, "kode_validasi_input.png"),
        code_image("Kode Inti - Tambah Item ke Pesanan", main, 88, 124, "kode_tambah_item.png"),
        code_image("Kode Inti - Kirim Pesanan ke Dapur", main, 79, 85, "kode_kirim_dapur.png"),
        code_image("Kode Inti - Proses Pesanan oleh Koki", main, 271, 286, "kode_proses_koki.png"),
    ]


def add_paragraph(doc: Document, text: str = "", style: str | None = None, align=None):
    p = doc.add_paragraph(style=style)
    if text:
        p.add_run(text)
    if align is not None:
        p.alignment = align
    return p


def add_heading(doc: Document, text: str, level: int = 1):
    p = doc.add_heading(text, level=level)
    for run in p.runs:
        run.font.name = "Times New Roman"
        run.font.color.rgb = RGBColor(0, 0, 0)
    return p


def add_bullets(doc: Document, items: list[str]) -> None:
    for item in items:
        p = doc.add_paragraph(style="List Bullet")
        p.add_run(item)


def add_numbered(doc: Document, items: list[str]) -> None:
    for item in items:
        p = doc.add_paragraph(style="List Number")
        p.add_run(item)


def add_caption(doc: Document, text: str) -> None:
    p = add_paragraph(doc, text)
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    for run in p.runs:
        run.italic = True
        run.font.size = Pt(10)


def add_image(doc: Document, path: Path, caption: str, width: float = 6.2) -> None:
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    p.add_run().add_picture(str(path), width=Inches(width))
    add_caption(doc, caption)


def setup_styles(doc: Document) -> None:
    styles = doc.styles
    normal = styles["Normal"]
    normal.font.name = "Times New Roman"
    normal.font.size = Pt(12)
    normal.paragraph_format.line_spacing = 1.5
    normal.paragraph_format.space_after = Pt(6)
    for name in ["Heading 1", "Heading 2", "Heading 3"]:
        style = styles[name]
        style.font.name = "Times New Roman"
        style.font.color.rgb = RGBColor(0, 0, 0)
        style.paragraph_format.space_before = Pt(12)
        style.paragraph_format.space_after = Pt(6)
    styles["Heading 1"].font.size = Pt(14)
    styles["Heading 1"].font.bold = True
    styles["Heading 2"].font.size = Pt(12)
    styles["Heading 2"].font.bold = True
    styles["Heading 3"].font.size = Pt(12)
    styles["Heading 3"].font.bold = True


def add_cover(doc: Document) -> None:
    for _ in range(2):
        add_paragraph(doc)
    title = add_paragraph(doc, "SISTEM CATATAN PESANAN KASIR KE DAPUR", align=WD_ALIGN_PARAGRAPH.CENTER)
    title.runs[0].bold = True
    title.runs[0].font.size = Pt(16)
    add_paragraph(doc, "Laporan Makalah Algoritma dan Pemrograman", align=WD_ALIGN_PARAGRAPH.CENTER)
    add_paragraph(doc)
    add_paragraph(doc, "Dosen Pengampu:", align=WD_ALIGN_PARAGRAPH.CENTER)
    add_paragraph(doc, "Eko Hari Rachmawanto, M.Kom", align=WD_ALIGN_PARAGRAPH.CENTER)
    add_paragraph(doc)
    add_paragraph(doc, "Penyusun:", align=WD_ALIGN_PARAGRAPH.CENTER)
    team = add_paragraph(doc, "Nama Tim/Kelompok: Cah Plenger", align=WD_ALIGN_PARAGRAPH.CENTER)
    team.runs[0].bold = True

    table = doc.add_table(rows=1, cols=2)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.style = "Table Grid"
    header = table.rows[0].cells
    set_cell_text(header[0], "NIM", bold=True, color="FFFFFF", size=12)
    set_cell_text(header[1], "Nama", bold=True, color="FFFFFF", size=12)
    for cell in header:
        set_cell_shading(cell, "264653")
        set_cell_border(cell)
    members = [
        ("A11.2025.16442", "Yasin Muhammad Yusuf"),
        ("A11.2025.16443", "Daffa Fadhil Alkhalifi"),
        ("A11.2025.16435", "Raditya Bagus Wiryanto"),
    ]
    for nim, name in members:
        cells = table.add_row().cells
        set_cell_text(cells[0], nim)
        set_cell_text(cells[1], name)
        for cell in cells:
            set_cell_border(cell, color="808080")

    for _ in range(2):
        add_paragraph(doc)
    for line in [
        "PROGRAM STUDI S-1 TEKNIK INFORMATIKA",
        "FAKULTAS ILMU KOMPUTER",
        "UNIVERSITAS DIAN NUSWANTORO",
        "KOTA SEMARANG",
        "2026",
    ]:
        p = add_paragraph(doc, line, align=WD_ALIGN_PARAGRAPH.CENTER)
        p.runs[0].bold = True
        p.runs[0].font.size = Pt(14)
    doc.add_page_break()


def add_info_table(doc: Document, rows: list[tuple[str, str]], widths: tuple[float, float] = (2.2, 4.2)) -> None:
    table = doc.add_table(rows=1, cols=2)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.style = "Table Grid"
    table.rows[0].cells[0].text = "Bagian"
    table.rows[0].cells[1].text = "Keterangan"
    for cell in table.rows[0].cells:
        set_cell_shading(cell, "D9EAF7")
        set_cell_text(cell, cell.text, bold=True)
    for left, right in rows:
        cells = table.add_row().cells
        cells[0].text = left
        cells[1].text = right
        for cell in cells:
            cell.vertical_alignment = WD_ALIGN_VERTICAL.TOP


def build_docx(flowchart: Path, code_paths: list[Path], captures: dict[str, list[Path]]) -> None:
    doc = Document()
    setup_styles(doc)
    section = doc.sections[0]
    section.top_margin = Inches(1)
    section.bottom_margin = Inches(1)
    section.left_margin = Inches(1)
    section.right_margin = Inches(1)

    add_cover(doc)

    add_heading(doc, "Ringkasan Eksekutif", 1)
    add_paragraph(
        doc,
        "Program Sistem Catatan Pesanan Kasir ke Dapur dibuat untuk membantu proses pencatatan pesanan restoran sederhana dari sisi kasir sampai dapur. Masalah utama yang diangkat adalah pencatatan manual yang mudah tercecer, urutan pesanan yang dapat tertukar, dan sulitnya melihat status pesanan secara cepat.",
    )
    add_paragraph(
        doc,
        "Solusi yang dibangun berupa program terminal C++ yang memisahkan alur kerja kasir dan koki. Kasir dapat membuat pesanan, menambahkan item, melihat detail pesanan, serta mengirim pesanan ke dapur. Koki dapat melihat antrean, memproses pesanan, menandai pesanan selesai, dan melihat riwayat pesanan.",
    )
    add_bullets(
        doc,
        [
            "Masalah: pencatatan pesanan perlu dibuat lebih runtut dan mudah dipantau.",
            "Solusi: sistem terminal C++ dengan struktur data linked list, queue, stack, double linked list, dan tree kategori.",
            "Dampak: pesanan dapat diurutkan berdasarkan antrean, statusnya jelas, dan riwayat selesai dapat ditelusuri.",
        ],
    )

    add_heading(doc, "BAB I PENDAHULUAN", 1)
    add_heading(doc, "1.1 Latar Belakang", 2)
    add_paragraph(
        doc,
        "Dalam kegiatan operasional tempat makan, komunikasi antara kasir dan dapur harus berjalan cepat dan jelas. Apabila pesanan dicatat secara manual tanpa alur yang baku, dapur dapat menerima urutan yang salah, catatan khusus pelanggan dapat terlewat, dan kasir sulit mengetahui pesanan mana yang masih menunggu atau sudah selesai.",
    )
    add_paragraph(
        doc,
        "Berdasarkan kebutuhan tersebut, proyek ini membangun simulasi sistem catatan pesanan berbasis terminal. Program dirancang sebagai latihan penerapan struktur data dalam kasus nyata, khususnya untuk menyimpan menu, mengantrekan pesanan, memproses pesanan aktif, dan menyimpan riwayat pesanan selesai.",
    )
    add_heading(doc, "1.2 Tujuan", 2)
    add_bullets(
        doc,
        [
            "Membuat program C++ yang dapat mencatat pesanan dari kasir ke dapur.",
            "Menerapkan struktur data single linked list, queue, stack, double linked list, dan tree.",
            "Menyediakan alur kasir dan koki yang mudah diuji melalui terminal.",
            "Menampilkan status pesanan dari Menunggu, Diproses, sampai Selesai.",
        ],
    )
    add_heading(doc, "1.3 Batasan Sistem", 2)
    add_bullets(
        doc,
        [
            "Program berjalan di terminal dan belum memiliki antarmuka grafis.",
            "Data hanya tersimpan selama program berjalan dan belum menggunakan database.",
            "Program tidak menghitung harga menu dan tidak menangani pembayaran.",
            "Menu awal bersifat statis melalui proses seed saat program dimulai.",
        ],
    )

    add_heading(doc, "BAB II DASAR TEORI", 1)
    add_paragraph(
        doc,
        "Dasar teori yang digunakan dalam proyek ini berhubungan dengan struktur data dasar. Single linked list digunakan untuk menyimpan daftar menu dan item pesanan karena data dapat ditambahkan secara berurutan. Queue digunakan untuk antrean dapur karena pesanan yang lebih dulu masuk harus diproses lebih dulu. Stack digunakan untuk riwayat selesai sehingga pesanan terakhir dapat dilihat dengan cepat. Double linked list digunakan untuk pesanan aktif agar data dapat ditelusuri maju dan mundur. Tree digunakan untuk mengelompokkan menu berdasarkan kategori.",
    )

    add_heading(doc, "BAB III ANALISIS DAN PERANCANGAN", 1)
    add_heading(doc, "3.1 Kebutuhan Sistem", 2)
    add_info_table(
        doc,
        [
            ("Pengguna", "Kasir dan koki."),
            ("Input", "Pilihan menu, nama pelanggan atau nomor meja, ID menu, jumlah pesanan, catatan khusus, dan nomor pesanan selesai."),
            ("Output", "Daftar menu, detail pesanan, antrean dapur, pesanan aktif, pesan validasi, dan riwayat pesanan selesai."),
            ("Fitur Kasir", "Melihat menu, membuat pesanan, menambah item, melihat pesanan saat ini, mengirim ke dapur, membatalkan, dan melihat pesanan terkirim."),
            ("Fitur Koki", "Melihat antrean, memproses pesanan berikutnya, melihat pesanan aktif, menandai selesai, dan melihat riwayat."),
        ],
    )
    add_heading(doc, "3.2 Alur Logika", 2)
    add_paragraph(
        doc,
        "Alur logika program dimulai dari menu utama. Pengguna memilih peran sebagai kasir atau koki. Pada sisi kasir, pengguna membuat pesanan, menambah item, lalu mengirim pesanan ke dapur. Pesanan yang dikirim masuk ke queue antrean dapur. Pada sisi koki, pesanan diambil dari queue, dipindahkan ke daftar pesanan aktif, lalu setelah selesai dipindahkan ke stack riwayat.",
    )
    add_image(doc, flowchart, "Gambar 3.1 Flowchart alur logika Sistem Catatan Pesanan Kasir ke Dapur", width=6.4)
    add_heading(doc, "3.3 Struktur Data", 2)
    add_info_table(
        doc,
        [
            ("Single Linked List", "Menyimpan daftar menu dan daftar item pada setiap pesanan."),
            ("Queue", "Menyimpan antrean dapur dengan prinsip FIFO."),
            ("Double Linked List", "Menyimpan pesanan yang sedang diproses agar dapat dilihat maju dan mundur."),
            ("Stack", "Menyimpan riwayat pesanan selesai dengan prinsip LIFO."),
            ("Tree", "Mengelompokkan menu berdasarkan kategori seperti Makanan, Minuman, dan Dessert."),
        ],
    )

    add_heading(doc, "BAB IV IMPLEMENTASI KODE", 1)
    add_heading(doc, "4.1 Teknologi", 2)
    add_bullets(
        doc,
        [
            "Bahasa pemrograman: C++17.",
            "Compiler: g++ dengan opsi -std=c++17 -Wall -Wextra -pedantic.",
            "Library standar: iostream, iomanip, limits, dan string.",
            "Struktur folder: main.cpp, include untuk header, src untuk implementasi struktur data, dan tests untuk pengujian.",
        ],
    )
    add_heading(doc, "4.2 Kode Inti", 2)
    captions = [
        "Gambar 4.1 Potongan kode validasi input angka.",
        "Gambar 4.2 Potongan kode penambahan item ke pesanan.",
        "Gambar 4.3 Potongan kode pengiriman pesanan ke antrean dapur.",
        "Gambar 4.4 Potongan kode pemrosesan pesanan oleh koki.",
    ]
    for path, caption in zip(code_paths, captions):
        add_image(doc, path, caption, width=6.4)

    add_heading(doc, "4.3 Antarmuka Program", 2)
    add_paragraph(
        doc,
        "Antarmuka program berbentuk terminal interaktif. Urutan berikut menunjukkan user flow dari menu utama, proses kasir membuat pesanan, pengiriman ke dapur, proses koki, sampai riwayat pesanan selesai.",
    )
    normal_captions = [
        "Gambar 4.5 Menu utama, menu kasir, dan tampilan daftar menu.",
        "Gambar 4.6 Proses membuat pesanan dan menambahkan item.",
        "Gambar 4.7 Pesanan dikirim ke dapur dan tampil pada antrean.",
        "Gambar 4.8 Koki memproses pesanan, melihat pesanan aktif, dan menyelesaikan pesanan.",
    ]
    for path, caption in zip(captures["normal"], normal_captions):
        add_image(doc, path, caption, width=6.4)

    add_heading(doc, "BAB V PENGUJIAN DAN HASIL", 1)
    add_heading(doc, "5.1 Skenario Uji", 2)
    add_info_table(
        doc,
        [
            ("Input Normal", "Kasir membuat pesanan Meja 4, menambah Mie Ayam dan Es Teh, mengirim ke dapur, koki memproses, lalu menandai selesai."),
            ("Input Ekstrem", "Kasir memasukkan banyak jenis menu dengan jumlah besar untuk menguji kemampuan program menampung item pesanan panjang."),
            ("Input Salah", "Pengguna memasukkan huruf pada input angka, pilihan menu tidak tersedia, jumlah kurang dari minimal, pesanan kosong, dan kondisi dapur kosong."),
        ],
    )
    add_heading(doc, "5.2 Hasil Aktual Input Normal", 2)
    add_paragraph(doc, "Pada skenario normal, program berhasil membuat pesanan, menambahkan dua item, mengirim pesanan ke antrean dapur, memprosesnya dari sisi koki, dan menyimpan pesanan ke riwayat selesai.")
    for i, path in enumerate(captures["normal"], start=1):
        add_image(doc, path, f"Gambar 5.{i} Capture pengujian input normal bagian {i}.", width=6.4)

    add_heading(doc, "5.3 Hasil Aktual Input Ekstrem", 2)
    add_paragraph(doc, "Pada skenario ekstrem, program menerima jumlah pesanan besar dan banyak jenis menu selama ID menu valid dan jumlah minimal 1. Data item tetap ditampilkan secara berurutan pada detail pesanan dan antrean dapur.")
    for i, path in enumerate(captures["extreme"], start=1):
        add_image(doc, path, f"Gambar 5.{i + 4} Capture pengujian input ekstrem bagian {i}.", width=6.4)

    add_heading(doc, "5.4 Hasil Aktual Input Salah", 2)
    add_paragraph(doc, "Pada skenario input salah, program menolak input non-angka, pilihan menu tidak valid, ID menu yang tidak ditemukan, jumlah kurang dari minimal, serta aksi yang tidak dapat dilakukan ketika data belum tersedia.")
    for i, path in enumerate(captures["invalid"], start=1):
        add_image(doc, path, f"Gambar 5.{i + 8} Capture pengujian input salah bagian {i}.", width=6.4)

    add_heading(doc, "5.5 Evaluasi", 2)
    add_bullets(
        doc,
        [
            "Validasi input angka berjalan baik karena pengguna akan diminta mengulang sampai memasukkan angka sesuai minimal.",
            "Queue berhasil menjaga urutan pesanan sehingga pesanan pertama yang masuk menjadi pesanan pertama yang diproses.",
            "Stack riwayat berhasil menampilkan pesanan yang selesai dan menyediakan akses ke pesanan selesai terakhir.",
            "Keterbatasan utama adalah data belum permanen dan belum ada validasi lanjutan seperti batas maksimum jumlah pesanan.",
        ],
    )

    add_heading(doc, "BAB VI KESIMPULAN DAN SARAN", 1)
    add_heading(doc, "6.1 Kesimpulan", 2)
    add_paragraph(
        doc,
        "Program Sistem Catatan Pesanan Kasir ke Dapur telah memenuhi tujuan utama, yaitu mencatat pesanan dari kasir, mengirimkannya ke dapur, memprosesnya dari sisi koki, serta menyimpan riwayat pesanan selesai. Program juga berhasil menerapkan beberapa struktur data sesuai kebutuhan alur, yaitu linked list, queue, stack, double linked list, dan tree.",
    )
    add_heading(doc, "6.2 Keterbatasan", 2)
    add_bullets(
        doc,
        [
            "Data belum disimpan ke file atau database sehingga hilang ketika program ditutup.",
            "Program belum menghitung harga dan belum memiliki fitur pembayaran.",
            "Antarmuka masih berbasis terminal sehingga tampilan masih sederhana.",
        ],
    )
    add_heading(doc, "6.3 Saran Pengembangan", 2)
    add_bullets(
        doc,
        [
            "Menambahkan penyimpanan data ke file atau database.",
            "Menambahkan fitur harga, total pembayaran, dan struk pesanan.",
            "Membuat antarmuka grafis agar lebih mudah digunakan oleh kasir dan koki.",
            "Menambahkan laporan harian berdasarkan riwayat pesanan selesai.",
        ],
    )

    doc.save(OUT_DOCX)


def main() -> None:
    ensure_dir()
    compile_if_needed()
    flowchart = flowchart_image()
    code_paths = create_code_captures()
    captures = create_program_captures()
    build_docx(flowchart, code_paths, captures)
    print(OUT_DOCX)


if __name__ == "__main__":
    main()
