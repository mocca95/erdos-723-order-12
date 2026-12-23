"""Combine independently numbered papers. Tested with pypdf 6.21.4."""
import sys
from pathlib import Path
from pypdf import PdfReader, PdfWriter

titles = {
    "overview": "Overview and scope",
    "latin723": "I. Parallel classes and Moufang loops",
    "arcs": "II. Steiner triple systems and class covers",
    "weights723": "III. Small ternary supports",
    "planes723": "IV. Subplanes in a maximal arc",
}
title = "Four restrictions on a projective plane of order twelve"
name_out = "order12"
if sys.argv[1:] == ["followup"]:
    title = "Ternary ranks of direction triples and small supports at order twelve"
    name_out = "followup"
    titles = {
        "followup": "Overview and scope",
        "directions": "I. Ternary ranks of direction triples",
        "further": "II. Extending small supports to maximal arcs",
    }
writer = PdfWriter()
for name, label in titles.items():
    reader = PdfReader(f"tmp/pdfs/{name}.pdf")
    writer.append(reader, outline_item=label, import_outline=False)
writer.add_metadata({
    "/Title": title,
    "/Author": "Tony Montero Canete",
    "/Subject": "Partial results on Erdős problem 723",
})
out = Path(f"output/pdf/{name_out}.pdf")
out.parent.mkdir(parents=True, exist_ok=True)
writer.write(out)
print(len(writer.pages), "pages")
