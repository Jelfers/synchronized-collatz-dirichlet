# Synchronized Collatz Transformation of Alternating Dirichlet Expressions — Independent Verification

Date: 2026-12-18. Reviewer: Muse. No use of the Collatz conjecture or the Riemann hypothesis anywhere below. Numerical observations are not used as proof.

## Verdict

All five theorems are correct as stated, under the hypotheses actually used. Four precision points must be made explicit for a formal version (they do not change any conclusion):

1. **Complex powers.** For a positive integer base `m`, `m^(-s)` must be read with the standard real logarithm of `m` (the principal branch for a positive real base). With that reading `4^(-s) = (2^(-s))^2` is exact, and every step of Theorem I is valid.
2. **"Nondegenerate" in Theorem IV** must mean the two coefficients in the ratio are both nonzero (phase 0: `A ≠ 0` and `C ≠ 0`). If `C = 0` the second factor has no (finite) root at all, and if `A = 0` its root is `z = 0`, which corresponds to no finite `s`. Under `A, C ≠ 0` the proof is complete.
3. **The scaling factor across phases.** `F_{N,K+1}(s) = T^{K+1}(1) · P_1(z)`, not `T^K(1) · P_1(z)`. Theorem II is stated for the *normalized* polynomials `P_i`, so it is correct as stated; the factor is a nonzero scalar (it lies in `{1,2,4}`), so the zeros are unaffected.
4. **A root `z` and its `s`.** For a nonzero root `r`, `σ = -log₂|r|` is the real part of every `s` with `2^(-s) = r`; `t` is then determined modulo `2π/ln 2` (and shifted by `π/ln 2` when `r < 0`). The invariant of Theorem III is about these real coordinates, exactly as proved.

## Theorem-by-theorem check

- **§1–2 (transformation, stabilization).** `T(0) = 0`; `T` cycles `1 → 4 → 2 → 1`, so `T³` fixes `0, 1, 2, 4`. If `T^K(n_j) ∈ {1,2,4}` for every operand, then `T^{K+3}(n_j) = T^K(n_j)` for every `j`, so the ordered expression repeats with period dividing 3. Correct. The existence of `K` is an explicit hypothesis for the finite set `{1,…,N}` — it is a finite check for each given `N`, not the universal conjecture.
- **Theorem I (reduction).** Partitioning the sum by terminal value gives `F_{N,K}(s) = T^K(1)·(A + B·2^(-s) + C·4^(-s)) = T^K(1)·(A + Bz + Cz²)` with `z = 2^(-s)`. `N` even gives `A + B + C = Σ_{n≤N} (-1)^(n-1) = 0`, hence `B = -A - C` and `A + Bz + Cz² = (1-z)(A - Cz)` (expand the right side: `A - (A+C)z + Cz²`). Correct. (In the manuscript's first display of this proof the `=` sign after `F_{N,K}(s)` is missing — typographical only.)
- **Theorem II (cyclic permutation).** `T` sends `1↦4, 4↦2, 2↦1`, so the signed populations at the next phase are `(A₁,B₁,C₁) = (B,C,A)`, then `(C,A,B)`, then back. Hence `P₀, P₁, P₂` as displayed, and each factors as `(1-z)(A - Cz)`, `(1-z)(B - Az)`, `(1-z)(C - Bz)` respectively by Theorem I applied to each triple (each triple also sums to 0). Correct.
- **Theorem III (invariant).** Second-factor roots: `r₀ = A/C`, `r₁ = B/A`, `r₂ = C/B` (all defined and nonzero under `ABC ≠ 0`). Their product is `(A/C)(B/A)(C/B) = 1`. With `σ_i = -log₂|r_i|`: `σ₀ = log₂|C/A|`, `σ₁ = log₂|A/B|`, `σ₂ = log₂|B/C|`, and the sum is `log₂|(C/A)(A/B)(B/C)| = log₂ 1 = 0`. Correct, and independent of `N`, `K`, and the starting integers, as claimed.
- **Theorem IV (finite obstruction).** If `Re(s) = 1/2` then `|z| = 2^(-1/2) = 1/√2`. A phase-0 root gives `|A/C| = 1/√2` with `A, C ∈ ℤ∖{0}`, so `C² = 2A²`, impossible for nonzero integers (irrationality of `√2`, equivalently infinite descent / unique factorization at the prime 2). Same for the other two phases (ratios `B/A`, `C/B`). Correct. Note the `z = 1` root from the `(1-z)` factor has `Re(s) = 0`, so it never interferes.
- **Theorem V (limiting condition).** `σ_j = log₂|C_j/A_j|` with `|C_j/A_j| > 0`; `log₂` and `x ↦ 2^x` are continuous inverse bijections of `(0,∞)` and `ℝ`, and `log₂(√2) = 1/2`. Hence `σ_j → 1/2` iff `|C_j/A_j| → √2`. Correct. This is an exact reformulation, not an approximation claim: approaching the critical line in this family is *equivalent* to the signed-population ratio approaching `√2`.

## Degenerate cases (§9)

Correct. `A = B = C = 0` gives the zero polynomial. Exactly one coefficient zero still gives the factorization, but the root pattern changes (e.g. `C = 0, A ≠ 0` forces `B = -A`, `P₀ = A(1-z)`, no second-factor root). The invariant is correctly restricted to `ABC ≠ 0`.

## Generalization — what survives, what does not

- **Any expression, any operands (§2):** full generalization. Synchronized iteration of *any* map with a period-`L` cycle gives period-`L` expression stabilization once all operands land on the cycle. No linearity needed.
- **Polynomial reduction (Theorem I):** this is the special step. It works because the terminal values `1, 2, 4` are consecutive powers of one base (`2⁰, 2¹, 2²`), turning `(value)^(-s)` into `1, z, z²`. For a general terminal cycle `{v₀,…,v_{L-1}}` one gets `Σ A_i · v_i^(-s)` — a Dirichlet-type sum, a polynomial in `z = d^(-s)` only if the `v_i` are powers of a common `d` in order.
- **Invariant (Theorem III):** the three-state proof does *not* carry over unchanged to longer cycles: for cycle length `L ≥ 4` the remaining factor (after removing `(1-z)`) has degree `L - 2 ≥ 2`, and its individual roots are not generally ratios of coefficients. The correct generalization runs through Vieta's formulas: across all `L` phases, the product of *all* remaining roots is 1 (the constant-term/leading-coefficient ratios telescope), so the sum of the real parts of all those roots' coordinates is 0. (Correction supplied by the second review, §"Second review" below; the direct-ratio version is special to `L = 3`, where the remaining factor is linear.)
- **Obstruction (Theorem IV):** within the rational-root setting of this family, a root can sit exactly on `Re(s) = σ*` only if `2^(-σ*)` is rational; for `σ* = p/q` in lowest terms, `2^(-p/q)` is irrational unless `q = 1`, so the obstruction holds for every non-integer rational `σ*`, and for every `σ*` with `2^(σ*) ∉ ℚ`. The critical value `1/2` is the case `√2 ∉ ℚ`. This does **not** extend to higher-degree remaining factors: `(1-z)(1-2z²)` has integer coefficients summing to zero and roots `z = ±1/√2`, which sit exactly at `Re(s) = 1/2`. (Boundary supplied by the second review.)
- **Signed expressions:** Theorems I–V use only (a) coefficients partitioned by terminal state, (b) the signs summing to zero. Any fixed sign pattern with total sum zero over the terminal partition gives the same factorization shape with `A+B+C = (total sign sum)`; the `(1-z)` factor appears exactly when that total is 0.

## Second review (ChatGPT thread "Website Access Check", 2026-12-18)

At Joshua's direction the manuscript and this report were sent to the ChatGPT thread titled "Website Access Check" for an independent accuracy check before submission. Its verdict: the five principal theorems are mathematically correct under their stated hypotheses — "mathematically accurate with the identified clarifications" — 5/5 verified, 0 invalid, no Collatz conjecture and no Riemann hypothesis required, suitable for Lean formalization following the precision revisions. It agreed completely with all four precision points above. It also supplied the following, which this report adopts:

- **Theorem IV strengthened:** the obstruction covers every complex zero of every *nonzero* stabilized polynomial, not only second-factor roots, because the `(1-z)` root has `Re(s) = 0`. The identically zero polynomial is the only necessary exclusion.
- **Imaginary companion to Theorem III:** for the three phases' full exponents, `s₀ + s₁ + s₂ ∈ (2πi/ln 2)ℤ`.
- **Consequence of Theorems III + V:** all three phase coordinates cannot simultaneously approach `1/2`; if two phases approach the critical line, the third necessarily satisfies `σ → -1`.
- **Degenerate cases, additions:** the repeated-root case `A = C ≠ 0` gives `P(z) = A(1-z)²` (with `B = -2A`), so the second-factor root need not be distinct from the first-factor root; `z = 0` never corresponds to a finite complex exponent; the zero polynomial occurs exactly when the positive and negative signed populations balance separately in all three terminal states.
- **Generalization corrections:** the longer-cycle invariant needs the Vieta argument, and the obstruction does not extend to higher-degree remaining factors (counterexample `(1-z)(1-2z²)`) — both incorporated in the generalization section above. Minor refinements also noted: in the polynomial-reduction generalization the terminal exponents need not be consecutive or in increasing order; `N` even is sufficient but not fundamental for a zero sign sum; and Theorem I strictly determines the *evaluated function*, not the complete ordered expression or its evolutionary history.
- **Not covered by that review:** the companion Lean file was not among the attachments sent, so its compilation status rests on the local build recorded in the Lean file itself.

## Numerical dataset (through ten million integers)

Computed 2026-12-18 with `scripts/terminal_populations.c` (reproducible: `gcc -O3`, runs in ~5 s). For every `n ≤ 10^7` the dataset `data/per_integer_10m.csv.gz` records the steps to first reach `{1,2,4}` and the cycle value reached (the cycle is always entered at `4`, except for the starting values `1, 2, 4` themselves — a forced consequence of the cycle's predecessor structure). At the first globally stabilized phase `K(N)` (the maximum stopping time over `n ≤ N`), the signed terminal populations are:

| N | K(N) | A | B | C | A+B+C |
|---|---|---|---|---|---|
| 10 | 17 | -1 | -1 | 2 | 0 |
| 100 | 116 | 1 | 0 | -1 | 0 |
| 1,000 | 176 | -3 | -4 | 7 | 0 |
| 10,000 | 259 | 6 | -13 | 7 | 0 |
| 100,000 | 348 | -10 | -13 | 23 | 0 |
| 1,000,000 | 522 | 320 | 204 | -524 | 0 |
| 10,000,000 | 683 | 109 | 735 | -844 | 0 |

`A + B + C = 0` holds at every checkpoint, as Theorem I requires. Figures: `figures/populations.png`, `figures/sigma.png`, `figures/stopping_steps.png` (generated by `scripts/make_figures.py`). These are computational observations about the dataset, not axioms and not proof ingredients.

## Extension to 2×10⁹ and 10¹⁰ (2026-12-18)

Computed with `scripts/dirichlet_populations.c` (single-pass absolute-phase accumulation, packed 16-bit odd-only memoization, exact integer screening for closest-approach records; design reviewed in the Website Access Check ChatGPT thread). Cross-validated: at 10⁷ and 10⁸ the fast cached path, the plain no-cache path, and the original two-pass program agree exactly.

**Independent reproduction of the thread's 2×10⁹ table.** The thread's later, persistent-output re-run (which it designated authoritative over its own earlier conflicting triple (−1413, 1274, 139), which this computation does not reproduce in any phase) is confirmed at every spot-checked checkpoint in the phase-normalized convention, e.g. 1.0×10⁹: (−49548, −19403, 68951); 1.5×10⁹: (81674, −40609, −41065); 2.0×10⁹: (108148, −66429, −41719). Exact values at 2×10⁹: K = 1006 (attained at n = 1674652263); first-stabilization triple (−66429, −41719, 108148); phase-normalized triple (108148, −66429, −41719). The same computation was repeated as a verified job on the author's server (job f079e05ba738489d) with identical results.

**Ten billion (server job 0a86164d9a314726, status verified, 1282 s on the Droplet).** K(10¹⁰) = 1130, attained at n = 9780657630. First-stabilization triple: (A, B, C) = (370979, −421969, 50990). Phase-normalized triple: (−421969, 50990, 370979). Unsigned populations: (3330890691, 3333440593, 3335668716), summing to 10¹⁰. Zero coordinates (phase-normalized): σ = (−0.185799, 3.048851, −2.863051), sum 0. Conservation A + B + C = 0 held at all 1000 block checkpoints (full table: `data/checkpoints_10b.txt`).

**A 64-bit threshold integer.** The first 20-billion attempt (job 11f926c1dcd44d2d) stopped at n = 12327829503, where the program's overflow guard fired. Arbitrary-precision verification (Python) confirms this is genuine, not a defect: 12327829503 has τ = 541, terminal value 4, and trajectory peak 20722398914405051728 > 2⁶⁴ − 1. Since the run had processed every smaller integer without the guard firing (and a dedicated scan of the surrounding block found no earlier case), **12327829503 is the least positive integer whose Collatz trajectory exceeds 2⁶⁴ − 1**. The program's trajectory arithmetic was widened to unsigned __int128 (results at 10⁷ and 10⁸ unchanged, no measurable slowdown), the fix was verified live on the server by source hash, and the 20-billion run was resubmitted as job 8b4044e77ad743d8.

**Mathlib pull request opened 2026-12-18: https://github.com/leanprover-community/mathlib4/pull/47556** (author Jelfers, branch `synchronized-collatz-dirichlet` on the fork). The description is Joshua's own text: his description of the discovery method (coupling the imposed, seemingly arbitrary Collatz rule to other expressions prior to calculation, and evaluating the relative dynamics through the four phases), edited at his direction to remove the name "Collatzulator" and all em dashes, plus factual sections (four files, build/lint/axiom checks) and the AI-assistance disclosure. Posted text: `PR_BODY.md`. Two amendments the same evening: at Joshua's correction, the Disclosure now also states that the manuscript's numerical calculations were run by ChatGPT from the logic he gave it and that ChatGPT interpreted those results (previously undisclosed); and the title's subject was lowercased at the title bot's request. Mathlib CI is fully green on the PR (build, lint, tests), and the welcome bot applied the `new-contributor` label; no human review yet.

**The run to 5×10¹⁰ (50 billion), verified 2026-12-18 (server job d70db6f335da4951, 128-bit program).** K(5×10¹⁰) = 1217, attained at n = 31694683323. First-stabilization populations (−1553246, 1169820, 383426); phase-normalized (1169820, 383426, −1553246); unsigned populations (16677951520, 16671203768, 16650844712), summing to 5×10¹⁰ exactly. The closest approach to the critical line remains the 10¹⁰-era record: no even population through 5×10¹⁰ beat D = 5.5×10⁻¹¹ at m = 5730306394. Full 5000-block checkpoint table: `data/checkpoints_50b.txt`.

**The run to 2×10¹⁰ (20 billion), verified 2026-12-18 (server job 8b4044e77ad743d8, 128-bit program).** K(2×10¹⁰) = 1211, attained at n = 17828259369. First-stabilization populations (−11780, 614394, −602614); phase-normalized (614394, −602614, −11780); unsigned populations (6671325652, 6662395776, 6666278572), summing to 2×10¹⁰ exactly. The closest approach to the critical line is unchanged from 10¹⁰: no even population in (10¹⁰, 2×10¹⁰] beat D = 5.5×10⁻¹¹ at m = 5730306394. Full 2000-block checkpoint table: `data/checkpoints_20b.txt`.

**Closest approach to the critical line through 10¹⁰.** D(10¹⁰) = 5.5×10⁻¹¹, attained at population m = 5730306394, phase 2, coefficients (47321, −161564, 114243): the ratio |B/C| = 161564/114243 = 1.414213562319 against √2 = 1.414213562373, with exact residual B² − 2C² = −2. (Through 2×10⁹ the record was 8.97×10⁻¹⁰ at m = 656849772, ratio 75041/53062, residual −7.) These are computational observations, not proof ingredients.

## Mathlib submission build (four-file split)

At Joshua's direction the formalization was also ported to current Mathlib master (Lean v4.38.0-rc1) and split into reusable contributions: `Mathlib/Dynamics/PeriodicOperands.lean` (general periodic operand transformations), `Mathlib/NumberTheory/SynchronizedCollatz.lean` (the map, stabilization, signed populations), `Mathlib/Algebra/Polynomial/TerminalReduction.lean` (terminal polynomial reduction and cyclic root invariants), `Mathlib/Analysis/SpecialFunctions/SynchronizedCollatz.lean` (complex zero coordinates and logarithmic invariants), all under the namespace `SynchronizedCollatz`, with an AI-assistance disclosure in each file header. Copies are in this repository under `mathlib/`.

**Build status (2026-12-18): all four files compile against Mathlib master with zero errors and zero warnings; Mathlib's style linter (`lake exe lint-style`) exits 0 on all four files.** Axiom audit (`#print axioms`): no `sorryAx` anywhere; every theorem depends only on the standard axioms `[propext, Classical.choice, Quot.sound]` or none — with one inherited exception: `sigma_tendsto_iff` on master also lists `dist_nonneg'✝`, which a two-line test file shows is carried by Mathlib's own continuity lemmas (`Real.continuous_const_rpow`, `Real.continuousAt_logb`) on this pre-release toolchain, not by anything in these files. (In the standalone v4.36.0 build the same theorem depends only on the standard three.)

## Scope (§10)

The manuscript's own scope statement is accurate: these are exact results about the transformed finite expressions. No step transfers a conclusion to the Riemann zeta function itself; the alternating Dirichlet series here is a finite, Collatz-transformed object, and Theorem IV is an obstruction *inside that family*, with Theorem V giving the exact ratio condition (`|C_j/A_j| → √2`) that any sequence in the family would have to meet to approach `Re(s) = 1/2`.

## Lean 4 formalization

`SyncDirichlet.lean` (companion file) formalizes, in order, the 11 prioritized statements: (1) `C 0 = 0`; (2) third iterate fixes `1, 2, 4`; (3) stabilization ⇒ period-3 for one operand and for a whole operand tuple; (4)–(5) signed populations over `Finset.range N` partition the alternating sum, which is 0 for even `N`; (6) factorization `(1-z)(A - Cz)`; (7) the three cyclic factorizations; (8) product of the three roots `= 1` in `ℚ`; (9) sum of the three `log₂` real coordinates `= 0` in `ℝ`; (10) no nonzero integer ratio has absolute value `1/√2` (equivalently `C² = 2A²` has no nonzero integer solutions); (11) for a sequence of nonzero integer pairs, `σ_j → 1/2` iff `|C_j/A_j| → √2`.

**Build status (2026-12-18): compiled successfully** with Lean 4.36.0 / Mathlib v4.36.0 in the lean-collatz project environment (targeted imports; a first attempt with a full `import Mathlib` timed out at 600 s on this machine with no errors reported, and was replaced by the targeted-import build, which compiles in seconds). No `sorry`, no `admit`, no custom axioms. Axiom audit by `#print axioms`: every theorem depends only on the standard axioms `[propext, Classical.choice, Quot.sound]` or on no axioms at all — no `sorryAx` anywhere.
