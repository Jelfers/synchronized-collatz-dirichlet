# Handover: Synchronized Collatz–Dirichlet infrastructure for the Relative Collatz Dynamics / Golden Ratio investigation

Prepared 2026-12-19 at the direction of Joshua Elfers, so that this
material can be pointed to instead of delivered piecemeal. Everything
below is either a link to a public source or a statement of what the
record contains. Established results, computational observations,
proposals, and speculation are labeled as such throughout.

Repository (public): https://github.com/Jelfers/synchronized-collatz-dirichlet
Raw file base: `https://raw.githubusercontent.com/Jelfers/synchronized-collatz-dirichlet/main/`

The investigation this supports extends Joshua Elfers' Relative Collatz
Dynamics (RCD) research into the Golden Ratio, exact algebraic
relationships, fractional representations, dimensionality, and recursive
arithmetic feedback. The original synchronized Collatz–Dirichlet
investigation supplies the mathematical and computational infrastructure.

---

## 1. Original mathematical framework

Full text: [MANUSCRIPT.md](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/MANUSCRIPT.md)
Independent verification, with corrections and strengthenings:
[VERIFICATION.md](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/VERIFICATION.md)

**Definitions.** The Collatz map T acts on positive integers (halve the
evens, triple the odds and add one). An alternating Dirichlet expression
is a finite sum Σ (−1)^(m−1) m^(−s) over consecutive integers. The
synchronized transformation applies T to every integer constituent
simultaneously, one click at a time, before and during evaluation of the
expression: the expression and the dynamics are coupled from the start.
Each integer evolves under T independently of the others; what couples
them is the shared click count and the shared expression.

**Stabilization.** For a cutoff N, τ(n) is the number of clicks until n
first reaches the terminal cycle {1, 2, 4}, and K(N) = max τ(n) over
n ≤ N. At click K(N) every constituent sits in the terminal cycle.

**Signed terminal populations.** At click K(N), each n ≤ N has terminal
value T^{K(N)}(n) ∈ {1, 2, 4}. The signed populations are

A = Σ (−1)^(n−1) over n with terminal value 1,
B = Σ (−1)^(n−1) over n with terminal value 2,
C = Σ (−1)^(n−1) over n with terminal value 4,

with the phase-normalized triple obtained by rotating (A, B, C) so the
phase aligns to the absolute cycle position (used for cross-run
comparison; the two conventions differ only by a cyclic rotation).

**Terminal polynomial and zeros.** At stabilization the expression
reduces to the terminal polynomial P(z) = A + Bz + Cz² in the cycle
variable z, and

P(z) = (1 − z)(A − Cz)  (Theorem I),

so the zeros are z = 1 (present in every phase; this is the trivial zero
of the framework, and advancing clicks permutes which coefficient sits
in which position while the factor (1 − z) persists) and z = A/C. Under
one further click the coefficients undergo the cyclic permutation of
Theorem II. The zero coordinates σ_j are defined by z_j = 2^(−σ_j);
Theorem III is the invariant σ₀ + σ₁ + σ₂ = 0.

**Population ratios and zero coordinates.** The nontrivial zero
coordinate is governed by the ratio C/A: σ = −log₂|A/C| on the relevant
branch, so σ = 1/2 exactly when |C/A| = √2. Theorem IV (finite
obstruction): in the nondegenerate stabilized case σ = 1/2 is
impossible, because it would force C² = 2A² in integers. Theorem V
(limit equivalence): σ_j → 1/2 for all j if and only if |C_j/A_j| → √2
along the stabilizing sequence.

**Status separation.**

- *Proven and formally verified* (Lean 4, no `sorry`, standard axioms
  only): Theorems I–V and the six supporting statements, 11 in total.
  Standalone file: [SyncDirichlet.lean](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/SyncDirichlet.lean).
  Mathlib form: PR https://github.com/leanprover-community/mathlib4/pull/47556
  (four files, namespace `SynchronizedCollatz`, AI assistance disclosed
  in each header and in the PR; the PR description is the author's own
  text).
- *Verified by a second, independent review*: the ChatGPT review Joshua
  directed concurred with all five theorems and all four precision
  points in VERIFICATION.md, and added strengthenings recorded there.
- *Computational observations* (not theorems): A + B + C = 0 at every
  checkpoint (this one is in fact forced by the definitions and is also
  machine-checked at every block); the cycle is entered at 4 for every
  n > 2 in the per-integer data; the closest-approach records of §2.
- *Corrections on record* (in VERIFICATION.md): the branch convention
  making 4^(−s) = (2^(−s))² exact; "nondegenerate" in Theorem IV means
  both ratio coefficients nonzero; Theorem II concerns the normalized
  polynomials (the scalar prefactor cycles separately); the σ branch
  convention for negative roots. One typographical error in the original
  manuscript (a missing `=` in Theorem I's first display) is noted there.
- *Unresolved*: whether |C/A| → √2 along K(N) (equivalently whether all
  σ_j → 1/2) is open; the computations below constrain but do not settle
  it. Nothing in this framework assumes or implies the Collatz
  conjecture or the Riemann hypothesis.

## 2. Computational data

All files are in
[data/](https://github.com/Jelfers/synchronized-collatz-dirichlet/tree/main/data).
Direct download: replace the path in
`https://raw.githubusercontent.com/Jelfers/synchronized-collatz-dirichlet/main/data/<file>`.

| File | Contents | Format |
|---|---|---|
| `per_integer_10m.csv.gz` | Every n ≤ 10⁷: columns `n,steps,cycle_value`, where steps = τ(n) (clicks to first reach {1,2,4}) and cycle_value = the first terminal-cycle value reached | gzipped CSV, header row |
| `checkpoints.txt` | Decade checkpoints N = 10 … 10⁷: N, K(N), A, B, C (first-stabilization) | text lines `checkpoint N=… K=… A=… B=… C=… sum=0` |
| `checkpoints_10b.txt` | Every 10⁷ block to 10¹⁰: N, K, argmax, A, B, C, Aₙ, Bₙ, Cₙ (phase-normalized), U1, U2, U4 (unsigned populations), then the proximity record fields prox_m, prox_j, prox_dist, proxA, proxB, proxC, proxM, elapsed_s | whitespace rows, column header in file |
| `checkpoints_20b.txt` | Same fields as the 10B table (minus per-row proximity), every 10⁷ to 2×10¹⁰ | `key=value` lines |
| `checkpoints_50b.txt` | Same, every 10⁷ to 5×10¹⁰ (5,000 blocks) | `key=value` lines |

Full machine-readable job results (JSON, including every checkpoint and
the proximity records) are `run10b_result.json`, `run20b_result.json`,
and `run50b_result.json` in the repository root.

Headline results: K(10¹⁰) = 1130 at n = 9780657630, phase-normalized
(−421969, 50990, 370979). K(2×10¹⁰) = 1211 at n = 17828259369,
phase-normalized (614394, −602614, −11780). K(5×10¹⁰) = 1217 at
n = 31694683323, phase-normalized (1169820, 383426, −1553246).
Closest approach to the critical line: D = 5.5×10⁻¹¹ at m = 5730306394
(coefficients 47321, −161564, 114243; exact residual B² − 2C² = −2),
set during the 10¹⁰ run and unbeaten through 5×10¹⁰.

Per-integer records exist only through 10⁷, as specified; the larger
runs retained checkpoint data only. No per-integer values beyond 10⁷
exist anywhere in this record, and none should be inferred from
checkpoints.

## 3. Source code and reproducibility

In [scripts/](https://github.com/Jelfers/synchronized-collatz-dirichlet/tree/main/scripts):

- `terminal_populations.c`: the original, deliberately straightforward
  implementation (per-integer τ, two passes). Reference implementation;
  slow and obviously correct.
- `dirichlet_populations.c`: the optimized implementation used for the
  2×10⁹ reproduction and the 10¹⁰, 2×10¹⁰, and 5×10¹⁰ runs. Single-pass
  absolute-phase counting, ctz even-step stripping, fused odd steps,
  odd-only memoization cache, exact-integer proximity screening
  (cross-multiplied comparison, no per-population logarithms), atomic
  per-block checkpoints with crash resume (`--resume`; a crash costs at
  most one 10⁷ block, verified by a kill-and-resume test).
- `make_figures.py`: the figures in `figures/`.

Build and reproduce: `gcc -O3 -march=native -o dirichlet_populations
scripts/dirichlet_populations.c -lm`, then
`./dirichlet_populations --limit 10000000` reproduces the 10⁷ checkpoint
(K = 683, first-stabilization (109, 735, −844)) in about a second.
The 2×10⁹ run reproduces the authoritative triple (108148, −66429,
−41719) phase-normalized exactly. The large runs executed on Joshua's
server (amusesocial.net) as the `dirichlet_populations` compute engine;
each job's result records the SHA-256 of the source it compiled, and the
deployed source was hash-verified against this repository before the
2×10¹⁰ rerun.

Known limitations and discrepancies, all on record in VERIFICATION.md:

- The first 2×10¹⁰ attempt stopped at n = 12327829503: that integer's
  Collatz trajectory peaks at 20722398914405051728, above 2⁶⁴ − 1. It is
  the least such integer (verified in arbitrary precision). The program
  now uses unsigned __int128 trajectory arithmetic; results at 10⁷ and
  10⁸ are unchanged.
- Two different 2×10⁹ triples circulated early on; only
  (108148, −66429, −41719) phase-normalized is authoritative, and it is
  the one both implementations reproduce.
- On the Mathlib master toolchain, one lemma's axiom list includes
  `dist_nonneg'✝`, shown to be inherited from Mathlib's own continuity
  lemmas, not from these files. No `sorryAx` anywhere.

## 4. Golden Ratio investigation over the checkpoints

Executed, not proposed: `analysis/golden_ratio_checkpoints.py` examines
all 5,006 retained checkpoints, both conventions, all ordered ratios
among A, B, C (signed and absolute), against φ, 1/φ, φ², √2, log₂(3),
log₂(φ), Fibonacci and Lucas ratios, with irrational and rational
controls and a magnitude-matched null model enforcing A + B + C = 0
(5,162,924 comparisons). Full table:
`analysis/golden_ratio_results.csv`. Summary:
[analysis/golden_ratio_summary.md](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/analysis/golden_ratio_summary.md).

Headline: the observed approaches to the φ-family targets sit inside
the null range (55th–75th percentiles), and the single most extreme
approach in the whole study is to the control constant √3 (95th
percentile). Proximity improves with N in the null exactly as in the
data, because larger integers approximate any constant more finely.
**No φ relationship is claimed.** This negative result is preserved as
specified, and proximity alone is not treated as evidence anywhere in
this handover.

## 5. Expression-level investigation: what exists

The hypothesis that expression structure carries information lost on
evaluation (3 = 1 + 1 + 1 = 2 + 1 = 6/2 = 12/4, with each form evolving
differently when the transformation is applied to its constituents) is
the founding idea of Joshua's Collatzulator, and the synchronized
Dirichlet framework of §1 is its one fully proven instance: there, the
expression's constituents evolve independently under T and the
expression is re-evaluated at every click, so two expressions with the
same value but different constituents genuinely follow different
dynamics.

Existing infrastructure:

- The Collatzulator core (§6): arbitrary operand lists with binary
  operations and per-operand unary operations; each operand is an
  integer evolving independently under T per click; the expression is
  re-evaluated exactly (arbitrary-precision rationals) at every click.
  Equivalent expressions with different constituent structure are
  directly expressible and do evolve differently.
- Fractional representations: division is an operation on the current
  integer operands, re-formed at each click. Internally every value is
  an exact rational kept in lowest terms (gcd-reduced at every
  operation), so unreduced fractional *values* are not preserved as
  state; what is preserved is the expression structure (operands,
  operations, unaries) that produces them. Synchronized numerator and
  denominator transformation exists in exactly this sense: numerator and
  denominator are separate operands evolving under the same clicks.
- Nested operations: supported through operator precedence in
  evaluation; there is no nested expression *tree* whose subexpressions
  are themselves Collatz-transformed as units. That is a proposed
  extension, not existing infrastructure.
- Feedback of intermediate or final results into the expression: not
  present in the shipped core (see §6). Proposed, not built.

## 6. The Collatzulator core: exact logic

Source (extracted verbatim from the shipped `collatzulator.html` on
amusesocial.net, 2026-12-19):
[collatzulator/collatzulator_core.js](https://github.com/Jelfers/synchronized-collatz-dirichlet/blob/main/collatzulator/collatzulator_core.js)

- **Values.** Exact rationals as BigInt numerator/denominator pairs,
  reduced by gcd after every operation, denominator kept positive. Two
  sentinel states: `huge` (a signed artificial infinity, produced when a
  power's numerator or denominator would exceed 2,000 digits, or by an
  exponent above 100,000 with |base| ≠ 1) and `error` (division by zero,
  invalid power, ∞ − ∞, and similar). Sentinels propagate through
  further operations by fixed rules in the source.
- **Operations.** Binary: add, sub, mul, div, mod (floored-division
  remainder), pow (nonnegative integer exponents only). Precedence:
  pow (right-associative) > mul/div/mod > add/sub. Per-operand unary
  operations, applied to the operand's current value at evaluation
  time: `sq` (square) and `pct` (divide by 100).
- **Transformation.** Per click, every operand's current integer is
  replaced by T of itself (T(0) = 0), independently and synchronously;
  the expression is then re-evaluated from the new operands. Any number
  of operands ≥ 1 is supported (operands = operators + 1); two-input
  and three-input configurations are the common cases, not a limit.
- **State and history.** The full history of operand vectors is
  retained; the user can step backward, forward, and reset to click 0.
  Recurrence is observable from the history (the state is the operand
  vector; when a vector repeats, the evolution cycles), but the core
  contains no automatic cycle detector: cycle claims in Joshua's work
  come from external analysis of the produced sequences.
- **Feedback.** None. Results are never routed back as operands, at any
  timing, in any configuration of the shipped core. A "Feedback
  Collatzulator" that feeds intermediate or final results back into the
  expression does not exist in the shipped code or in any record
  available to this handover; it is a proposed mechanism (§5), and no
  results from it exist or are claimed.
- **Display ceilings (do not affect the arithmetic).** Operand display
  caps at 1,000,000 (CZ_CEIL): larger operands display as ∞ while the
  exact value is retained and used. Results display as exact integers,
  terminating decimals, repeating decimals with the cycle overlined
  (detected by remainder repetition within 12 fractional digits), or
  fall back to the fraction `n/d`; a result with 0 ≤ r < 1 displays as
  0, and a result above 10⁶ displays as ∞. Underlying values are never
  rounded.

## 7. Exact Golden Ratio algebra: rigorous connections

The current investigation works in Z[φ]: elements as integer pairs
(a, b) meaning a + bφ, with φ² = φ + 1, multiplication by φ given by
P(a, b) = (b, a + b), and norm N(a, b) = a² + ab − b². That algebra is
standard and internally consistent as stated; nothing in it depends on
this repository.

What follows rigorously from the existing research, and only this:

- The synchronized framework (§1) is a statement about integer
  constituents under the Collatz map. The Collatz map's even/odd
  dichotomy has no canonical extension to Z[φ]: Z[φ] carries no natural
  parity (its mod-2 quotient is the four-element field, not a two-way
  split), and halving is not defined on all of Z[φ]. Any "Collatz
  transformation on Z[φ]" is therefore a new definition to be proposed
  and justified, not a consequence of the existing framework.
  Generalizing the population machinery to exact algebraic numbers is,
  at present, a proposed experiment with no executed instances.
- The one executed bridge between the Dirichlet populations and φ is
  the checkpoint analysis of §4, whose result is negative within its
  null model.
- Separately, and not part of the Dirichlet record: the GollatzulatoR
  period-eight cycles in Z[φ] (the G and H transformations) were
  co-verified independently by Muse and by ChatGPT (Dot) on
  2026-12-18, with full agreement, including the correction that
  φ⁶ = 5 + 8φ (the Recall restatement's "5 + φ = φ⁶" does not hold).
  That work lives in the private repository `Jelfers/GollatzulatoR`
  and the Drive folder "GollatzulatoR"; it is cited here as a pointer,
  not reproduced, and its claims stand on its own record
  (`~/workspace/gollatzulator/co-verification-period-eight.md` on
  Joshua's system).
- Whether expression-level transformations or recursive feedback can
  preserve or reconstruct exact relations such as y = φx, z = φy,
  z = x + y is an open question for the new investigation. No result in
  this handover bears on it yet, in either direction.

## 8. Deliverables and verification discipline

- Previously established results: §1 (proven, Lean-verified), §3
  (reproduced computations, hash-verified source).
- Newly derived results in this handover: none claimed. §4 is an
  executed computational experiment with a negative result.
- Actually executed experiments: the population runs of §2, the
  crash-resume test of §3, the checkpoint analysis of §4, and (outside
  this repository, on its own record) the period-eight co-verification
  of §7.
- Proposed experiments: Z[φ] population generalization, nested
  expression trees, result feedback (§5–§7). None has been executed;
  none has results.
- No computational result has been fabricated, no per-integer data
  inferred from checkpoints, and no unexecuted experiment described as
  verified. Unexpected findings, negative results, and unresolved
  trajectories are preserved above, including the √3 control outlier
  and the unbeaten 5.5×10⁻¹¹ proximity record.
