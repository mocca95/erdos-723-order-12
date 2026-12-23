CXXFLAGS = -O3 -std=c++17
CFLAGS = -O3 -std=c11
ifeq ($(shell uname -s),Darwin)
CXXFLAGS += -isystem $(shell xcrun --show-sdk-path)/usr/include/c++/v1
endif
PYTHON ?= python3
PAPERS = overview arcs planes723 weights723 latin723
.PHONY: all papers verify regenerate planes alternate weights latin positive quick check
all: papers
papers: output/pdf/order12.pdf output/pdf/followup.pdf
output/pdf/order12.pdf: $(PAPERS:%=tmp/pdfs/%.pdf) bundle.py
	$(PYTHON) bundle.py
tmp/pdfs/%.pdf: %.tex
	mkdir -p tmp/pdfs output/pdf
	pdflatex -halt-on-error -interaction=nonstopmode -output-directory=tmp/pdfs $<
	pdflatex -halt-on-error -interaction=nonstopmode -output-directory=tmp/pdfs $<
tmp:
	mkdir -p tmp
tmp/%: %.cpp | tmp
	$(CXX) $(CXXFLAGS) $< -o $@
tmp/independent: independent/check.c | tmp
	$(CC) $(CFLAGS) $< -o $@
latin723: latin723.c
	$(CC) $(CFLAGS) $< -o $@
verify: tmp/verify
	gzip -dc pivots.txt.gz > tmp/certificate.txt
	tmp/verify counts.txt tmp/certificate.txt
regenerate: tmp/generate tmp/cover
	tmp/generate > tmp/all.txt
	tmp/cover tmp/new-pivots.txt < tmp/all.txt > tmp/new-counts.txt
	diff counts.txt tmp/new-counts.txt
	gzip -dc pivots.txt.gz | cmp - tmp/new-pivots.txt
planes: tmp/planes723
	tmp/planes723 > tmp/planes.txt
	diff planes723.txt tmp/planes.txt
alternate: tmp/independent
	python3 independent/gen.py > tmp/configuration.txt
	tmp/independent < tmp/d2.dat
	tmp/independent < tmp/d3.dat
weights: | tmp
	python3 weights723.py > tmp/weights.txt
	diff weights723.txt tmp/weights.txt
positive: latin723
	python3 latin723_control.py
quick: weights positive alternate verify
latin: latin723 | tmp
	python3 latin723.py > tmp/latin.txt
	sed 's/, search calls.*//' tmp/latin.txt > tmp/latin-summary.txt
	diff latin723.txt tmp/latin-summary.txt
check: quick planes regenerate latin moufang
.PHONY: audit-arcs audit-latin
tmp/audit-%: independent/%.cpp | tmp
	$(CXX) $(CXXFLAGS) $< -o $@
audit-arcs: tmp/audit-arcs
	gzip -dc pivots.txt.gz > tmp/certificate.txt
	tmp/audit-arcs
audit-latin: tmp/audit-latin
	tmp/audit-latin 0
	tmp/audit-latin 1
	tmp/audit-latin 2 6
.PHONY: moufang
latin723_moufang: latin723_moufang.c
	$(CC) $(CFLAGS) $< -o $@
moufang: latin723_moufang | tmp
	python3 latin723_moufang.py > tmp/moufang.txt
	diff latin723_moufang.txt tmp/moufang.txt

.PHONY: supports odd
supports: tmp/resolutions
	python3 supports.py > tmp/supports.txt
	diff supports.txt tmp/supports.txt
odd: tmp/odd
	tmp/odd > tmp/odd.txt
	diff odd.txt tmp/odd.txt
tmp/pdfs/further.pdf: columns33.tex supportcounts.tex
tmp/pdfs/directions.pdf: relations.tex density.tex links.tex complements.tex
.PHONY: links sample30 followup
links: tmp/links
	tmp/links > tmp/links.txt 2>&1
	diff links.txt tmp/links.txt
sample30: tmp/resolutions
	python3 sample30.py > tmp/sample30.txt
	diff sample30.txt tmp/sample30.txt
followup: links odd supports sample30

output/pdf/followup.pdf: tmp/pdfs/followup.pdf tmp/pdfs/directions.pdf tmp/pdfs/further.pdf bundle.py
	$(PYTHON) bundle.py followup

.PHONY: audit-followup
audit-followup: tmp/audit-odd tmp/audit-resolutions tmp/audit-links
	tmp/audit-links > tmp/audit-links.txt
	diff independent/links.txt tmp/audit-links.txt
	tmp/audit-odd > tmp/audit-odd.txt
	diff odd.txt tmp/audit-odd.txt
	python3 independent/export_designs.py > tmp/audit-designs.in
	tmp/audit-resolutions < tmp/audit-designs.in > tmp/audit-resolutions.txt
	grep ' model ' supports.txt > tmp/audit-expected.txt
	diff tmp/audit-expected.txt tmp/audit-resolutions.txt
