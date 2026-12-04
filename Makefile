SHELL := /bin/sh
CXX ?= c++
export SOURCE_DATE_EPOCH := 1796342400
export FORCE_SOURCE_DATE := 1

.PHONY: paper verify
paper:
	@mkdir -p build
	@cd paper && pdflatex -halt-on-error -interaction=batchmode -output-directory=../build main.tex >/dev/null
	@cd paper && pdflatex -halt-on-error -interaction=batchmode -output-directory=../build main.tex >/dev/null
	@! grep -E 'Warning:|Overfull|undefined references|undefined citations' build/main.log
	@cp build/main.pdf paper/main.pdf

build/check-product: code/check-product.cpp
	@mkdir -p build
	$(CXX) -O2 -std=c++17 $< -o $@

verify: build/check-product
	@node code/check.mjs > build/check.txt
	@build/check-product > build/product.txt
	@cmp evidence/check.txt build/check.txt && echo 'MATCH direct autocorrelations and integer sums'
	@cmp evidence/product.txt build/product.txt && echo 'MATCH three exact products and negative control'
