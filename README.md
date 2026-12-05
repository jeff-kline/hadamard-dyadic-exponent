# Hadamard orders $2^t m$ with $t=O(\sqrt{\log m/\log\log m})$

Jeffery Kline

**Status: version 0.1.0 admitted 4 December 2026.** Independent expert review is pending. [Tagged release](https://github.com/jeff-kline/hadamard-dyadic-exponent/releases/tag/v0.1.0) · [Version DOI](https://doi.org/10.5281/zenodo.24842654) · [All versions](https://doi.org/10.5281/zenodo.24842653) · [Admission record](ADMISSION.md)

**Superseded bound.** A later paper by the same author proves the stronger bound $t\le\exp(O(\sqrt{\log\log m}))$ with an elementary construction that does not use this paper's method. Kolpakov then proved $t\le C\cdot 3^{\log^* m}$ by an independent method, where $\log^* m$ counts the base-two logarithms needed to bring $m$ down to 2, and a third paper by the same author lowers the base to 2, assuming Dirichlet GRH. The result here remains correct. [Repository](https://github.com/jeff-kline/hadamard-subpower-doublings) · [DOI 10.5281/zenodo.24846998](https://doi.org/10.5281/zenodo.24846998) · [Kolpakov, Hexagon 2612.00445](https://hexagonmath.org/abs/2612.00445) · [Base-two bound](https://doi.org/10.5281/zenodo.24873383)

The Hadamard conjecture would give a real Hadamard matrix of order $4m$ for every odd positive integer $m$. It is known that some order $2^t m$ works. How large must $t$ be? In a recent preprint, Mark showed that $t=O(\log m/\log\log m)$ suffices for every sufficiently large odd $m$. We prove that $t=O(\sqrt{\log m/\log\log m})$ suffices.

Mark writes $(m-1)/2$ as a sum of Golay lengths and pays two doublings per term. We use dyadically scaled lengths of quadruples of complementary sign sequences. A product of Craigen, Holzmann and Kharaghani, in the recursive form used by Du and Jiang, lets one quadruple carry many factors. We choose those factors by successive approximation. Subtracting one term from a large $L$-bit remainder either finishes the sum or reduces its bit length by at least a constant times $\sqrt{L\log L}$. The final construction costs four doublings per term.

Consequently, for some constant $C$ and every sufficiently large $x$, each interval $(y,y+\exp(C\sqrt{\log x/\log\log x})]$ with $0\le y\le x$ contains a Hadamard order.

## What is new

1. **Uniform exponent bound.** For every sufficiently large odd multiplier, the upper bound on the number of doublings is the square root of the previous uniform rate. A product of several factors can be encoded by four complementary sign sequences of a single length. Choosing these factors by approximation reduces the number of lengths required in the final matrix construction.
2. **Consecutive-order gaps.** Substituting the new exponent into Mark's grid argument yields the stated quantitative gap bound.
3. **A limit of this representation.** For the positive summands built in the proof from powers of 2 and 10, some $L$-bit integers require at least a constant times $L^{1/3}$ summands. Adding 26 as a generator gives a lower bound of order $L^{1/4}$ for the enlarged family. The appendix proves both bounds by counting normalized products.

The product and the conversion of sequence lengths into ordinary Hadamard orders are due to earlier work. The [priority record](audit/prior-art.md) describes the scope of the comparison and the unpublished result attributed to W. D. Smith.

## Earlier work

Mark proved the previous uniform exponent in Theorem 4.2 and identified the limitation of a fixed family of Golay lengths in Remark 4.5. Craigen, Holzmann and Kharaghani gave the length product in 2002. Du and Jiang gave its recursive formulation and the Hadamard transfer in Proposition 2 and Corollary 6. Livinskyi had described a conditional square-root-log bound using fixed Golay lengths. The proof uses the one-sided estimate in Krenn, Suppakitpaisarn and Wagner’s Lemma 3. [Mark](https://aixiv.online/pdf/2611.00465) · [Du and Jiang](https://arxiv.org/abs/2401.15381) · [Krenn, Suppakitpaisarn and Wagner](https://arxiv.org/abs/1808.06330)

## Paper and checks

[Read the paper](paper/main.pdf) · [LaTeX source](paper/main.tex) · [Verification record](VERIFICATION.md)

Run `make paper` to build the reading copy and `make verify` to check the finite constructions. The proof establishes an asymptotic result. A useful finite crossover and a uniform constant bound for the number of doublings remain open.

The [review record](audit/review.md) identifies the role of AI, the internal proof checks and their scope. [Admission status](ADMISSION.md) · [Corrections](CORRECTIONS.md) · [Citation metadata](CITATION.cff)

## Citation

Jeffery Kline (2026). *Hadamard orders $2^t m$ with $t=O(\sqrt{\log m/\log\log m})$*. Version 0.1.0. Zenodo. [doi:10.5281/zenodo.24842654](https://doi.org/10.5281/zenodo.24842654)
