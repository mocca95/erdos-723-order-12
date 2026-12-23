"""Feed the same 158 labeled designs to the second implementation."""
import sys
from contextlib import redirect_stdout
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import columns32
import columns33

for length, module in [(32, columns32), (33, columns33)]:
    with redirect_stdout(sys.stderr):
        cases = list(module.cases())
    for i, j, design in cases:
        masks = [sum(1 << x for x in b) for b in design]
        print(length, i, j, len(design), *masks)
