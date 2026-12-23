"""Combine independently numbered papers. Tested with pypdf 6.21.4."""
from pathlib import Path
from pypdf import PdfReader, PdfWriter

titles = {
    "overview": "Overview and scope",
    "latin723": "I. Parallel classes and Moufang loops",
    "arcs": "II. Steiner triple systems and class covers",
    "weights723": "III. Small ternary supports",
    "planes723": "IV. Subplanes in a maximal arc",
}
writer = PdfWriter()
for name, label in titles.items():
    reader = PdfReader(f"tmp/pdfs/{name}.pdf")
    writer.append(reader, outline_item=label, import_outline=False)
writer.add_metadata({
    "/Title": "Four restrictions on a projective plane of order twelve",
    "/Author": "Tony Montero Canete",
    "/Subject": "Partial results on Erdős problem 723",
})
out = Path("output/pdf/order12.pdf")
out.parent.mkdir(parents=True, exist_ok=True)
writer.write(out)
print(len(writer.pages), "pages")
