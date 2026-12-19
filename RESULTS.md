# Synchronized Collatz–Dirichlet: results, data, and code

Joshua Elfers' Relative Collatz Dynamics investigation: the synchronized
Collatz transformation of finite alternating Dirichlet expressions.

Repository (public): https://github.com/Jelfers/synchronized-collatz-dirichlet

## The framework in brief

The Collatz map T (halve the evens, triple the odds and add one) is
applied to every integer constituent of a finite alternating Dirichlet
expression simultaneously, one click at a time, before and during
evaluation. For a cutoff N, τ(n) is the clicks until n first reaches
the terminal cycle {1, 2, 4}, and K(N) = max τ(n) over n ≤ N. At click
K(N) the signed terminal populations are

A = Σ (−1)^(n−1) over n with terminal value 1,
B = Σ (−1)^(n−1) over n with terminal value 2,
C = Σ (−1)^(n−1) over n with terminal value 4,

and the expression reduces to the terminal polynomial
P(z) = A + Bz + Cz² = (1 − z)(A − Cz), with zeros z = 1 and z = A/C and
zero coordinates σ_j (z_j = 2^(−σ_j)) satisfying σ₀ + σ₁ + σ₂ = 0.

Full text: [MANUSCRIPT.md](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/MANUSCRIPT.md).
Independent verification, with corrections:
[VERIFICATION.md](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/VERIFICATION.md).

Theorems I–V (terminal reduction, cyclic coefficient permutation, the
σ invariant, the finite critical-line obstruction, the √2 limit
equivalence) are proven and formalized in Lean 4 with no `sorry`:
[SyncDirichlet.lean](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/SyncDirichlet.lean),
and submitted to Mathlib as
[PR #47556](https://github.com/leanprover-community/mathlib4/pull/47556).
Neither the Collatz conjecture nor the Riemann hypothesis is assumed.

Disclosure, as stated in the PR: the manuscript's numerical calculations
were run by ChatGPT (OpenAI) from the author's logic and interpreted by
ChatGPT; Muse (Meta) independently reproduced them, extended them to
5×10¹⁰, and produced the Lean code with substantial AI assistance.

## Headline computational results

| N | K(N) | argmax | Phase-normalized (A, B, C) |
|---|---|---|---|
| 10⁷ | 683 | 8400511 | (735, −844, 109) |
| 2×10⁹ | 1006 | 1674652263 | (108148, −66429, −41719) |
| 10¹⁰ | 1130 | 9780657630 | (−421969, 50990, 370979) |
| 2×10¹⁰ | 1211 | 17828259369 | (614394, −602614, −11780) |
| 5×10¹⁰ | 1217 | 31694683323 | (1169820, 383426, −1553246) |

Closest approach to the critical line: D = 5.5×10⁻¹¹ at
m = 5730306394 (coefficients 47321, −161564, 114243; exact residual
B² − 2C² = −2), set during the 10¹⁰ run and unbeaten through 5×10¹⁰.
A + B + C = 0 holds at every checkpoint and is machine-checked at every
block.

## Data

In [data/](https://github.com/Jelfers/synchronized-collatz-dirichlet/tree/main/data).
Direct download: `https://raw.githubusercontent.com/Jelfers/synchronized-collatz-dirichlet/main/data/<file>`

| File | Contents | Format |
|---|---|---|
| `per_integer_10m.csv.gz` | Every n ≤ 10⁷: `n,steps,cycle_value` (steps = τ(n); cycle_value = first terminal-cycle value reached) | gzipped CSV with header |
| `checkpoints.txt` | Decade checkpoints to 10⁷: N, K, A, B, C (first-stabilization) | text |
| `checkpoints_10b.txt` | Every 10⁷ block to 10¹⁰: N, K, argmax, A, B, C, phase-normalized Aₙ Bₙ Cₙ, unsigned U1 U2 U4, proximity record, elapsed | whitespace rows, header in file |
| `checkpoints_20b.txt` | Same fields, every 10⁷ to 2×10¹⁰ (2,000 blocks) | `key=value` lines |
| `checkpoints_50b.txt` | Same fields, every 10⁷ to 5×10¹⁰ (5,000 blocks) | `key=value` lines |

Complete job results in JSON (every checkpoint, proximity records):
`run10b_result.json`, `run20b_result.json`, `run50b_result.json` in the
repository root. Per-integer records exist only through 10⁷; the larger
runs retained checkpoint data only, and no per-integer values beyond
10⁷ exist in this record.

## Code and reproducibility

In [scripts/](https://github.com/Jelfers/synchronized-collatz-dirichlet/tree/main/scripts):

- `terminal_populations.c`: the original straightforward implementation
  (per-integer τ, two passes). The reference implementation.
- `dirichlet_populations.c`: the optimized implementation behind the
  2×10⁹ reproduction and the 10¹⁰, 2×10¹⁰, and 5×10¹⁰ runs: single-pass
  absolute-phase counting, ctz stripping, fused odd steps, odd-only
  cache, exact-integer proximity screening, atomic per-block
  checkpoints with crash resume.
- `make_figures.py`: figures.

Reproduce the 10⁷ checkpoint in about a second:
`gcc -O3 -march=native -o dirichlet_populations scripts/dirichlet_populations.c -lm`
then `./dirichlet_populations --limit 10000000`
(expected: K = 683, first-stabilization (109, 735, −844)).

The large runs executed on the author's server as a compute engine;
each job result records the SHA-256 of the source it compiled, and the
deployed source was hash-verified against this repository.

## Limitations and corrections on record

- n = 12327829503 is the least integer whose Collatz trajectory exceeds
  2⁶⁴ − 1 (peak 20722398914405051728, τ = 541, verified in arbitrary
  precision). It stopped the first 2×10¹⁰ attempt at the program's
  overflow guard; the program now uses unsigned __int128 trajectory
  arithmetic, with results at 10⁷ and 10⁸ unchanged.
- Of two early 2×10⁹ triples, only (108148, −66429, −41719)
  phase-normalized is authoritative; both implementations reproduce it.
- Verification precision points (branch convention for 4^(−s);
  "nondegenerate" in Theorem IV; Theorem II's normalized polynomials;
  the σ branch for negative roots) are documented in VERIFICATION.md.
- Whether |C/A| → √2 along K(N) remains open. The computations
  constrain it; they do not settle it.
