# Synchronized Collatz Transformation of Alternating Dirichlet Expressions

*Relative Collatz Dynamics* — a synchronized operand-level Collatz transformation
acting on finite arithmetic expressions, applied to finite alternating Dirichlet
expressions.

For a finite alternating Dirichlet expression whose operands reach the standard
Collatz cycle {1, 2, 4}, the stabilized expression reduces to a quadratic
polynomial in `z = 2^{-s}`:

```
F_{N,K}(s) = T^K(1) · (A + Bz + Cz²) = T^K(1) · (1 - z)(A - Cz),
```

where `A, B, C` are the signed terminal populations and `A + B + C = 0`.

## Contents

- `MANUSCRIPT.md` — the proposed framework: definitions, Theorems I–V, scope.
- `VERIFICATION.md` — independent verification report, including a second review
  obtained through a ChatGPT thread, with strengthenings and corrections.
- `data/` — numerical dataset through ten million integers:
  `per_integer_10m.csv.gz` (steps to the cycle and cycle value reached, for
  every `n ≤ 10^7`), `checkpoints_10b.txt` (1000 block checkpoints of the verified 10^10 server run), and `checkpoints.txt` (signed terminal populations at
  decade checkpoints; `A + B + C = 0` at every checkpoint).
- `scripts/` — reproducible computation: `terminal_populations.c` (dataset)
  and `make_figures.py` (figures).
- `figures/` — research figures generated from the dataset.
- `mathlib/` — the Mathlib-master port, split into four reusable files
  (Dynamics / Number Theory / Polynomial / Special Functions), as prepared
  for submission to Mathlib4. Each file carries an AI-assistance disclosure.
- `SyncDirichlet.lean` — Lean 4 formalization of the 11 prioritized statements:
  the Collatz map fixes 0; its third iterate fixes 1, 2, 4; stabilization implies
  period-3 expression periodicity; signed populations partition the alternating
  sum and sum to zero; the terminal factorization and its three cyclic forms;
  the product of the three second-factor roots is 1; the sum of their
  logarithmic real coordinates is 0; no nonzero integer ratio has absolute
  value `1/√2`; and critical-line convergence of a sequence is equivalent to
  its coefficient ratios converging to `√2`.

Neither the Collatz conjecture nor the Riemann hypothesis is assumed anywhere.

## Build

With Lean 4.36.0 and Mathlib v4.36.0:

```
lake exe cache get
lake build
```

Verified 2026-12-18: compiles clean, no `sorry`, no custom axioms; `#print axioms`
shows only the standard axioms (propext, Classical.choice, Quot.sound) or none.
