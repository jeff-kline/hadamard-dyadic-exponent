# Admission record

Current verdict: ADMITTED

Version 0.1.0 was admitted on 4 December 2026 under the project’s public research standard. Admission records the scope of the prior-work search, internal proof review, reproducibility checks and archive verification. Independent expert peer review and external certification of correctness remain outstanding. [Public research standard](https://jeff-kline.github.io/posts/research-program/index.html)

| Gate | Decision and evidence |
|---|---|
| P1 · Prior work and credit | Pass within the dated search. The posting-day scan found no earlier statement of the uniform square-root rate among the records screened. W. D. Smith’s unpublished gap manuscript was unavailable, so its quantitative strength remains unresolved. [Prior-work record](audit/prior-art.md) |
| A1 · Claims and proof | Pass. The paper proves the uniform exponent, the interval bound and the counting bounds for its two specified families of summands. Internal reviewers checked the hypotheses of the product and transfer, the approximation argument and the interval endpoints. [Paper](paper/main.pdf) · [Review findings](audit/review.md) |
| R1 · Reproducibility and archive | Pass. Two builds with `make paper` agreed byte for byte. Both checks in `make verify` matched the tracked evidence, including the one-sign negative control. The Zenodo download matched the GitHub archive of the tag byte for byte, and its internal file manifest verified. [Verification](VERIFICATION.md) · [Correction policy](CORRECTIONS.md) |

## Archived release

| Item | Verified value |
|---|---|
| Tag and commit | [v0.1.0](https://github.com/jeff-kline/hadamard-dyadic-exponent/releases/tag/v0.1.0) at [95be55d659f25a5e9f94d9ca75bf85c187b32580](https://github.com/jeff-kline/hadamard-dyadic-exponent/commit/95be55d659f25a5e9f94d9ca75bf85c187b32580) |
| Version DOI | [10.5281/zenodo.24842654](https://doi.org/10.5281/zenodo.24842654) |
| All-versions DOI | [10.5281/zenodo.24842653](https://doi.org/10.5281/zenodo.24842653) |
| Public Zenodo file | `jeff-kline/hadamard-dyadic-exponent-v0.1.0.zip`, 286,432 bytes. [Record 24842654](https://zenodo.org/records/24842654) |
| SHA-256 | `418e28cee4e0262f3bbb1674bb02a6d3a7b597bef383bbe10e25d1457e626c1c` |
| Zenodo MD5 | `a32b08d3b766af6a2e86c5563e5d0281` |

Zenodo archived the tag before the DOI was available. Its README and paper retain their candidate wording. The default branch supplies the active citation and the dated admission decision. [Version history](CORRECTIONS.md)
