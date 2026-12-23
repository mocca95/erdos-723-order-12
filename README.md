# Erdős 723 · Ternary ranks and restrictions at order twelve

**Partial results on [Erdős problem 723](https://erdosproblemaday.com/problem/723).** The prime-power conjecture and the existence of a plane of order 12 remain open. No collineations are assumed.

[Second report](output/pdf/followup.pdf) · [First report](output/pdf/order12.pdf) · [Research log in Spanish](RESEARCH.md)

## Second report

* **Direction triples.** For n ≥ 6 divisible by 3 exactly once, at least n(n+1)(n−3)/126 triples of directions in an affine plane have ternary rank 3n−2. [Relations](relations.tex) and [the general proof](density.tex) use no enumeration. At order 12 [a stronger count](links.tex) forces at least **85 of the 286 triples** to have rank 34. [Complementary ranks](complements.tex) give at least 255 additions of an eleventh direction with rank increment one. An abstract model shows the limits of these conditions.
* **Support bounds.** The dual ternary incidence code at order 12 satisfies **d₄ ≥ 34 and d₅ ≥ 36**. [The proof](further.tex) uses Parts II and III of the first report, [the length-33 reduction](columns33.tex), and [Tomar, Theorem A](https://hexagonmath.org/pdf/2611.00389v1). It improves the earlier d₄ ≥ 32 and excludes a projective ternary code of length 35 and dimension five with nonzero weights in {18, 24, 27, 30, 33}.

## First report

| Part | Statement | Source |
|---|---|---|
| I | Three parallel classes of an affine plane of order 12 cannot induce a Latin square isotopic to a Moufang loop table. This includes every group table. A mutually orthogonal family containing such a square has at most eight squares. | [Latin squares](latin723.tex) |
| II | No Steiner triple system on 27 points of ternary rank at most 24 has a class cover. In particular any maximal arc of degree three at order 12 has rank 25 or 26. | [Class covers](arcs.tex) |
| III | The dual ternary incidence code of a plane of order 12 satisfies d₃ ≥ 30 and d₄ ≥ 32. The proof uses II. | [Generalized weights](weights723.tex) |
| IV | A maximal arc of degree four at order 12 contains at most five order-three subplanes. | [Subplanes](planes723.tex) |

Part II proves the rank-24 case by exhaustive search. Its rank-23 case uses [Tomar, Theorem 5.3](https://hexagonmath.org/pdf/2611.00389v1). Part IV uses Tomar's Theorem A on three subplanes sharing a line and improves its numerical bound of fourteen. Those external computations were not rerun here. See [Song, Section 6](https://hexagonmath.org/pdf/2612.00401v1) for the earlier sample and [Jungnickel et al.](https://doi.org/10.1007/s10623-018-0502-5) for the classification.

## Reproduction

Use a 64-bit machine with GCC or Clang supporting unsigned 128-bit integers, Make, gzip and Python 3.10 or later. Run from this directory. Keep assertions enabled. The mathematical checks use the Python standard library. To rebuild the PDF, use pdfLaTeX with the AMS packages, hyperref, xcolor, geometry and booktabs, and Python with pypdf 6.21.4.

| Command | Check |
|---|---|
| `make followup` | Run all four checks below for the second report, including the separate exploratory sample. |
| `make audit-followup` | Repeat the graph, parity and partition checks with [the alternative implementations](independent/README.md). |
| `make links` | Recompute [the order-12 link profiles](links.cpp) and compare [all elimination rounds](links.txt). |
| `make supports` | Generate the [32-point](columns32.py) and [33-point](columns33.py) designs. Test all partitions by [block](resolutions.cpp), check the [forced arcs and subplanes](supports.py) and compare [158 outcomes](supports.txt). |
| `make odd` | Run [the odd-weight enumeration](odd.cpp) and compare with [its log](odd.txt). |
| `make sample30` | Check a [fixed sample](sample30.dat) of ten 30-point designs against [the log](sample30.txt). This experiment is outside the proof. |
| `make verify` | Check all 5,898,607 nodes from [the compressed certificate](pivots.txt.gz) against [the 2,624 cases](counts.txt), including ranks and pairwise distinct isomorphism invariants. |
| `make audit-arcs` | Repeat with the separate checker in [independent/arcs.cpp](independent/arcs.cpp), which compares classes by their shared blocks. |
| `make regenerate` | Reconstruct the 191 sign orbits and 2,625 systems. Skip the affine case, recompute all other trees and compare both outputs byte for byte after decompression. |
| `make weights` | Check the finite profiles and moment arithmetic of III against [the log](weights723.txt). |
| `make planes` | Enumerate the two membership patterns in IV and compare with [the log](planes723.txt). |
| `make alternate` | Check IV again with a different symmetry reduction and exact-cover implementation. See [the method and output](independent/README.md). |
| `make latin` | Run all group cases of I and compare the block counts with [the full list](latin723.txt). This is the longest step. |
| `make positive` | Recover two compatible pencils when the global normalization is relaxed. |
| `make moufang` | Check the nonassociative loop against [its log](latin723_moufang.txt). |
| `make audit-latin` | Alternate enumeration for A₄, D₁₂ and blocks 7–52 of V₄ × C₃. To include blocks 1–6, run `tmp/audit-latin 2` after building it. |
| `make check` | Run the main checks, regeneration, positive control and alternate six-subplane search. |
| `make papers` | Build both reports. Set `PYTHON` to the interpreter with pypdf if needed. |

The file [experiment.py](experiment.py) separately explores equality in the fourth generalized weight. Run `python3 experiment.py` and compare with [experiment.txt](experiment.txt). The example passes a local test. In the second report it fails the simultaneous partition condition. The proof enumerates all cases independently of this example.

## Authorship and review

Submitted under the name **Tony Montero Canete**. At the submitter's request, OpenAI Codex (GPT-6) developed and wrote the arguments, code and manuscript. Separate Codex agents conducted adversarial reviews, including independent implementations. The review did not establish publication priority. No personal verification by the submitter, external referee decision or formal proof is claimed.
