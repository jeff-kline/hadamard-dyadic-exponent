# Verification

Run `make paper` twice to produce the five-page paper, and `make verify` for the two finite checks. The build uses pdfLaTeX, Make, a C++17 compiler and Node.js. The reference environment used TeX Live 2021 and Node.js 24.22.3. The Makefile fixes the PDF build date to 4 December 2026. Verification compares both programs' output against the tracked evidence files.

- The JavaScript check uses direct integer sums for every off-zero aperiodic autocorrelation of quadruples of lengths 96 and 1536. It also verifies integer decompositions on 4,096 consecutive and 48 larger inputs.
- The C++ check independently builds binary quadruples of lengths 144, 5760, and 967680. It checks that the first two sequences in each output do not form a complementary pair, so later steps exercise the general quadruple input. One changed sign in the last output must fail.
- The large check pads each sequence with zeros to a power of two at least twice the length. At every frequency it verifies the aggregate power spectrum modulo 998244353. This prime admits the required primitive power-of-two roots of unity. The transform is invertible, so a constant spectrum forces each off-zero aperiodic coefficient to vanish modulo the prime. Its absolute value is at most four times the sequence length, below the prime at all three sizes. The result therefore gives exact integer complementarity.
- The supplied independent script compared the first two iterations using rounded floating-point transforms and a sign-flip control. The three-iteration check included here uses integer arithmetic and makes all three sizes directly reproducible.

The uniform rate, gap conclusion and restricted counting bounds use the mathematical proofs. The finite test sizes do not identify an asymptotic crossover. The formalization is outside this release.

| Paper PDF | SHA-256 |
|---|---|
| [Archived v0.1.0](https://doi.org/10.5281/zenodo.24842654) | `a3d1b1b29082fded186916901a51f814d6b360927c81c33f1ffdd37dac144f1d` |
| [Default-branch reading copy with the DOI in its title block](paper/main.pdf) | `11c69cb915a4018479c2cce40487c7e5c94d739a9b818a89f76ed4240598c686` |
