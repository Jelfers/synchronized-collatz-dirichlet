The Collatz map is an imposed, seemingly arbitrary rule: halve the evens, triple the odds and add one. The discovery method is to couple that rule to other expressions prior to calculation (impose the even/odd rules on every integer contained in a given mathematical expression, before and during its evaluation) and then evaluate the relative dynamics of the expression at first calculation, during its non-repetitive cycling, at its entry into repetitive cycling, and at the completion of the first cycle of repetition. The coupling is arbitrary; nothing in the expression asks for it. What it exposes is the relative dynamics intrinsic to the integers, expressions, and sums produced throughout.

This submission is the case where the expression is a finite alternating Dirichlet series: every integer in it is advanced by the same Collatz clicks, and the results below describe what the relative dynamics force once the expression stabilizes into its terminal cycle. The zeros are the zeros of the terminal polynomial, and the critical value is 1/2.

## What this PR adds

Four new files, all in the namespace `SynchronizedCollatz`:

- `Mathlib/Dynamics/PeriodicOperands.lean`: a general lemma stating that for a cyclic transformation of a tuple, pointwise equality after one full period propagates to all later iterates.
- `Mathlib/NumberTheory/SynchronizedCollatz.lean`: the Collatz map and its 1 → 4 → 2 → 1 cycle, stabilization of finite tuples of positive integers under simultaneous iteration, and the signed populations over the terminal cycle, which sum to zero.
- `Mathlib/Algebra/Polynomial/TerminalReduction.lean`: the terminal reduction A + Bz + Cz² = (1 − z)(A − Cz) over an arbitrary ring, its evaluation forms, and the product of the terminal polynomial's roots over ℚ.
- `Mathlib/Analysis/SpecialFunctions/SynchronizedCollatz.lean`: the σ coordinates of the terminal zeros sum to zero; in the nondegenerate stabilized case no zero has σ = 1/2 (that would force C² = 2A² over ℚ); and σ_j → 1/2 for all j if and only if |C_j / A_j| → √2.

## Checks

- Builds clean against Mathlib master (Lean v4.38.0-rc1): 0 errors, 0 warnings.
- Style lint passes.
- `#print axioms`: no `sorryAx`; standard axioms only. One lemma also lists `dist_nonneg'✝`, inherited from Mathlib's own continuity lemmas on this pre-release toolchain, not from these files.
- Neither the Collatz conjecture nor the Riemann hypothesis is assumed anywhere.

## Disclosure

The numerical calculations behind the manuscript were run by ChatGPT (OpenAI) from the logic the author gave it, and ChatGPT interpreted those results. Muse (Meta) independently reproduced those calculations, extended them to 5×10¹⁰, and produced the Lean code in this PR with substantial AI assistance, disclosed in each file's header. The framework, the direction, and the description above are the author's own.

The manuscript, an independent verification report, and computation datasets through 5×10¹⁰ are in the standalone repository: https://github.com/Jelfers/synchronized-collatz-dirichlet
