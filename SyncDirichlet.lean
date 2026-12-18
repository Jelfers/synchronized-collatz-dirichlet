/-
Synchronized Collatz Transformation of Alternating Dirichlet Expressions —
Lean 4 formalization of the 11 prioritized statements (§11 of the manuscript).

Build status (2026-12-18): compiles clean with Lean 4.36.0 / Mathlib v4.36.0
(lean-collatz project environment). No `sorry`, no `admit`, no custom axioms.
Axiom audit (`#print axioms`): every theorem below depends only on the
standard axioms [propext, Classical.choice, Quot.sound] or on no axioms at
all; none depends on sorryAx. Neither the Collatz conjecture nor the Riemann
hypothesis is assumed anywhere.
-/
import Mathlib.Tactic
import Mathlib.Analysis.SpecialFunctions.Log.Base
import Mathlib.Analysis.SpecialFunctions.Pow.Real
import Mathlib.Analysis.SpecialFunctions.Pow.Continuity
import Mathlib.NumberTheory.Real.Irrational

open Real Finset

/-- The standard (non-shortcut) Collatz map on ℕ. -/
def C (n : ℕ) : ℕ := if n % 2 = 0 then n / 2 else 3 * n + 1

-- 1. The Collatz map fixes zero.
theorem C_zero : C 0 = 0 := rfl

-- The 1-2-4 cycle, step by step.
theorem C_one : C 1 = 4 := rfl
theorem C_four : C 4 = 2 := rfl
theorem C_two : C 2 = 1 := rfl

-- 2. The third iterate fixes each member of {1, 2, 4}.
theorem C_iter3_one : C^[3] 1 = 1 := rfl
theorem C_iter3_two : C^[3] 2 = 2 := rfl
theorem C_iter3_four : C^[3] 4 = 4 := rfl

theorem C_iter3_of_mem {n : ℕ} (h : n = 1 ∨ n = 2 ∨ n = 4) : C^[3] n = n := by
  rcases h with rfl | rfl | rfl
  · exact C_iter3_one
  · exact C_iter3_two
  · exact C_iter3_four

-- 3. Stabilization of one operand implies period-3 stabilization from then on.
theorem stabilize_period3 {n K : ℕ} (h : C^[K] n = 1 ∨ C^[K] n = 2 ∨ C^[K] n = 4) :
    C^[K + 3] n = C^[K] n := by
  rw [add_comm K 3, Function.iterate_add_apply]
  exact C_iter3_of_mem h

-- 3'. The same for a whole tuple of operands (hence for any expression in them,
-- by congruence: the ordered tuple of operands is unchanged).
theorem stabilize_tuple {ι : Type*} {v : ι → ℕ} {K : ℕ}
    (h : ∀ j, C^[K] (v j) = 1 ∨ C^[K] (v j) = 2 ∨ C^[K] (v j) = 4) :
    (fun j => C^[K + 3] (v j)) = (fun j => C^[K] (v j)) := by
  funext j
  exact stabilize_period3 (h j)

-- Part 2: populations, algebra, analysis. Appended to SyncDirichlet.lean after Part 1 compiles.

/-- Signed terminal population at value `v`, for operands `1, …, N` at phase `K`.
The operand `n + 1` (for `n ∈ Finset.range N`) carries the sign `(-1)^n`. -/
def popAt (N K v : ℕ) : ℤ :=
  ∑ n ∈ Finset.range N, if C^[K] (n + 1) = v then (-1 : ℤ) ^ n else 0

-- 4. The three signed populations partition the alternating sum,
-- provided every operand has stabilized into {1, 2, 4}.
theorem pop_partition {N K : ℕ}
    (h : ∀ n < N, C^[K] (n + 1) = 1 ∨ C^[K] (n + 1) = 2 ∨ C^[K] (n + 1) = 4) :
    popAt N K 1 + popAt N K 2 + popAt N K 4
      = ∑ n ∈ Finset.range N, (-1 : ℤ) ^ n := by
  rw [popAt, popAt, popAt, ← Finset.sum_add_distrib, ← Finset.sum_add_distrib]
  apply Finset.sum_congr rfl
  intro n hn
  have hn' : n < N := Finset.mem_range.mp hn
  rcases h n hn' with h1 | h2 | h4
  · rw [if_pos h1, if_neg (by omega : ¬ C^[K] (n + 1) = 2),
      if_neg (by omega : ¬ C^[K] (n + 1) = 4)]; ring
  · rw [if_neg (by omega : ¬ C^[K] (n + 1) = 1), if_pos h2,
      if_neg (by omega : ¬ C^[K] (n + 1) = 4)]; ring
  · rw [if_neg (by omega : ¬ C^[K] (n + 1) = 1),
      if_neg (by omega : ¬ C^[K] (n + 1) = 2), if_pos h4]; ring

-- 5. The alternating sum over an even number of terms is zero.
theorem alt_sum_even (m : ℕ) :
    ∑ n ∈ Finset.range (2 * m), (-1 : ℤ) ^ n = 0 := by
  induction m with
  | zero => simp
  | succ m ih =>
    have h1 : (-1 : ℤ) ^ (2 * m) = 1 := by
      rw [pow_mul]; norm_num
    have h2 : (-1 : ℤ) ^ (2 * m + 1) = -1 := by
      rw [pow_succ, h1]; norm_num
    rw [show 2 * (m + 1) = 2 * m + 1 + 1 by ring, Finset.sum_range_succ,
      Finset.sum_range_succ, ih, h1, h2]; norm_num

theorem pop_sum_zero {m K : ℕ}
    (h : ∀ n < 2 * m, C^[K] (n + 1) = 1 ∨ C^[K] (n + 1) = 2 ∨ C^[K] (n + 1) = 4) :
    popAt (2 * m) K 1 + popAt (2 * m) K 2 + popAt (2 * m) K 4 = 0 := by
  rw [pop_partition h, alt_sum_even]

-- 6. The terminal factorization, over ℂ (any commutative ring would do).
theorem terminal_factor {A B Cc : ℂ} (h : A + B + Cc = 0) (z : ℂ) :
    A + B * z + Cc * z ^ 2 = (1 - z) * (A - Cc * z) := by
  have hB : B = -A - Cc := by linear_combination h
  rw [hB]; ring

-- 7. The three cyclic factorizations.
theorem terminal_factor_cycle {A B Cc : ℂ} (h : A + B + Cc = 0) (z : ℂ) :
    (A + B * z + Cc * z ^ 2 = (1 - z) * (A - Cc * z))
    ∧ (B + Cc * z + A * z ^ 2 = (1 - z) * (B - A * z))
    ∧ (Cc + A * z + B * z ^ 2 = (1 - z) * (Cc - B * z)) := by
  refine ⟨terminal_factor h z, terminal_factor (by linear_combination h) z,
    terminal_factor (by linear_combination h) z⟩

-- 8. The product of the three second-factor roots is 1 (in ℚ).
theorem roots_product {A B Cc : ℚ} (hA : A ≠ 0) (hB : B ≠ 0) (hC : Cc ≠ 0) :
    (A / Cc) * (B / A) * (Cc / B) = 1 := by
  field_simp

-- 9. The sum of the three logarithmic real coordinates is 0 (in ℝ).
theorem sigma_sum_zero {A B Cc : ℤ} (hA : A ≠ 0) (hB : B ≠ 0) (hC : Cc ≠ 0) :
    Real.logb 2 |(Cc : ℝ) / (A : ℝ)| + Real.logb 2 |(A : ℝ) / (B : ℝ)|
      + Real.logb 2 |(B : ℝ) / (Cc : ℝ)| = 0 := by
  have hprod : |(Cc : ℝ) / (A : ℝ)| * |(A : ℝ) / (B : ℝ)| * |(B : ℝ) / (Cc : ℝ)| = 1 := by
    rw [← abs_mul, ← abs_mul]
    have : (Cc : ℝ) / (A : ℝ) * ((A : ℝ) / (B : ℝ)) * ((B : ℝ) / (Cc : ℝ)) = 1 := by
      field_simp
    rw [this]; norm_num
  have h1 : |(Cc : ℝ) / (A : ℝ)| ≠ 0 :=
    abs_ne_zero.mpr (div_ne_zero (Int.cast_ne_zero.mpr hC) (Int.cast_ne_zero.mpr hA))
  have h2 : |(A : ℝ) / (B : ℝ)| ≠ 0 :=
    abs_ne_zero.mpr (div_ne_zero (Int.cast_ne_zero.mpr hA) (Int.cast_ne_zero.mpr hB))
  have h3 : |(B : ℝ) / (Cc : ℝ)| ≠ 0 :=
    abs_ne_zero.mpr (div_ne_zero (Int.cast_ne_zero.mpr hB) (Int.cast_ne_zero.mpr hC))
  have hsum : Real.logb 2 (|(Cc : ℝ) / (A : ℝ)| * |(A : ℝ) / (B : ℝ)| * |(B : ℝ) / (Cc : ℝ)|)
      = Real.logb 2 |(Cc : ℝ) / (A : ℝ)| + Real.logb 2 |(A : ℝ) / (B : ℝ)|
        + Real.logb 2 |(B : ℝ) / (Cc : ℝ)| := by
    rw [Real.logb_mul (mul_ne_zero h1 h2) h3, Real.logb_mul h1 h2]
  rw [← hsum, hprod]; simp [Real.logb]

-- 10. No nonzero integer ratio has absolute value 1 / √2.
theorem no_ratio_inv_sqrt_two {A Cc : ℤ} (hA : A ≠ 0) (hC : Cc ≠ 0) :
    |(A : ℝ) / (Cc : ℝ)| ≠ 1 / Real.sqrt 2 := by
  intro h
  have hsqrt_pos : (0 : ℝ) < Real.sqrt 2 := Real.sqrt_pos.mpr (by norm_num)
  have hsqrt_ne : Real.sqrt 2 ≠ 0 := ne_of_gt hsqrt_pos
  have hval : |(Cc : ℝ) / (A : ℝ)| = Real.sqrt 2 := by
    have hinv : |(Cc : ℝ) / (A : ℝ)| = (|(A : ℝ) / (Cc : ℝ)|)⁻¹ := by
      rw [abs_div, abs_div, inv_div]
    rw [hinv, h, one_div, inv_inv]
  have hrat : ((|Cc| / |A| : ℚ) : ℝ) = |(Cc : ℝ) / (A : ℝ)| := by
    simp only [abs_div, Rat.cast_div, Rat.cast_abs, Rat.cast_intCast, Int.cast_abs]
  exact irrational_sqrt_two ⟨_, by rw [hrat, hval]⟩

-- 11. Critical-line convergence ⇔ coefficient-ratio convergence to √2.
open Filter Topology in
theorem sigma_tendsto_iff {A Cc : ℕ → ℤ} (hA : ∀ j, A j ≠ 0) (hC : ∀ j, Cc j ≠ 0) :
    Tendsto (fun j => Real.logb 2 |(Cc j : ℝ) / (A j : ℝ)|) atTop (𝓝 (1 / 2))
      ↔ Tendsto (fun j => |(Cc j : ℝ) / (A j : ℝ)|) atTop (𝓝 (Real.sqrt 2)) := by
  constructor
  · intro h
    have hcont : ContinuousAt (fun x : ℝ => (2 : ℝ) ^ x) (1 / 2 : ℝ) :=
      (Real.continuous_const_rpow (show (2 : ℝ) ≠ 0 by norm_num)).continuousAt
    have hcomp := hcont.tendsto.comp h
    have hpow : ∀ j, (2 : ℝ) ^ (Real.logb 2 |(Cc j : ℝ) / (A j : ℝ)|)
        = |(Cc j : ℝ) / (A j : ℝ)| := fun j =>
      Real.rpow_logb (by norm_num) (by norm_num)
        (abs_pos.mpr (div_ne_zero (Int.cast_ne_zero.mpr (hC j)) (Int.cast_ne_zero.mpr (hA j))))
    simp only [Function.comp_def, hpow] at hcomp
    have hsqrt : (2 : ℝ) ^ ((1 : ℝ) / 2) = Real.sqrt 2 := by
      rw [← Real.sqrt_eq_rpow]
    rwa [hsqrt] at hcomp
  · intro h
    have hlog : Tendsto (fun x : ℝ => Real.logb 2 x)
        (𝓝 (Real.sqrt 2)) (𝓝 (Real.logb 2 (Real.sqrt 2))) :=
      (Real.continuousAt_logb (show Real.sqrt 2 ≠ 0 by positivity)).tendsto
    have hcomp := hlog.comp h
    have hval : Real.logb 2 (Real.sqrt 2) = 1 / 2 := by
      have h1 : Real.sqrt 2 = (2 : ℝ) ^ ((1 : ℝ) / 2) := Real.sqrt_eq_rpow 2
      rw [h1]
      exact Real.logb_rpow (by norm_num) (by norm_num)
    rwa [hval] at hcomp
