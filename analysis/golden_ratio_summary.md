# Golden Ratio checkpoint analysis: summary

Executed 2026-12-19 by Muse, per Joshua Elfers' specification. Script:
`analysis/golden_ratio_checkpoints.py`. Full per-target table:
`analysis/golden_ratio_results.csv`.

## What was examined

All 5,006 retained checkpoints (decade checkpoints to 10⁷, then every
10⁷ integers to 5×10¹⁰; cross-file values asserted identical where the
10B, 20B, and 50B tables overlap). At each checkpoint, both conventions
(first-stabilization A, B, C and phase-normalized Aₙ, Bₙ, Cₙ) and all six
ordered ratios X/Y, signed and absolute: 120,068 ratio values per target,
5,162,924 ratio-target comparisons in total across 43 targets.

Targets: φ, 1/φ, φ², √2, log₂(3), log₂(φ); Fibonacci ratios F_{k+1}/F_k
and Lucas ratios L_{k+1}/L_k for k = 2..16; controls √3, e, π
(irrational) and 3/2, 5/3, 7/5, 4/3 (rational).

Null model: 40 simulated experiments of the same size, each checkpoint's
triple drawn from the pooled observed components with A + B + C = 0
enforced, so magnitudes and the algebraic dependency match the real data.
The percentile reported for each target is the share of null runs whose
best (smallest) distance to that target was worse than the observed best.

## Findings

- **φ**: best distance 4.13×10⁻⁵, at N = 26,130,000,000, ratio |B/C|
  (first-stabilization). Null median best 8.75×10⁻⁵; observed sits at the
  70th percentile of the null. Better than a typical random draw, well
  inside the chance range.
- **√2**: best 1.98×10⁻⁵ at N = 11,790,000,000 (|A/B|), 72.5th null
  percentile. **log₂(3)**: 5.14×10⁻⁵, 67.5th percentile. **log₂(φ)**:
  2.92×10⁻⁵, 55th percentile. **φ²**: 7.69×10⁻⁵, 75th percentile.
- **The strongest outlier is a control.** √3 reached 5.95×10⁻⁶ at
  N = 44,050,000,000, the 95th null percentile, more extreme than every
  φ-family target. If proximity at this level were evidence, it would
  point at √3, which no hypothesis predicts. This is the signature of
  multiple comparisons across 5.16 million tests, not of a φ relationship.
- **Exact rational hits are common and meaningless here.** The rational
  controls 3/2, 5/3, and 4/3 are hit exactly (distance 0), as are the
  small Fibonacci and Lucas ratios F3/F2, F4/F3, F5/F4, L4/L3, L5/L4:
  integer triples realize small rational ratios exactly, at small N by
  triviality and occasionally at large N by shared factors.
- **The Fibonacci/Lucas family is one observation, not thirty.** Most of
  its best hits occur at the same checkpoint (N = 26,130,000,000) and the
  same ratio (|B/C|) that minimizes the φ distance, because the targets
  converge to φ. They add no independent evidence.
- **Proximity improves with N for a trivial reason.** Record lows keep
  falling as populations grow, in the null exactly as in the data:
  ratios of larger integers approximate any constant more finely. The
  engine's own √2 proximity record (5.5×10⁻¹¹ at m = 5,730,306,394,
  tracked over even populations, a different and much larger sample)
  is likewise consistent with Diophantine approximation density.

## Conclusion

Within this checkpoint sample, ratios among A, B, C approach φ, √2,
log₂(3), and log₂(φ) no more closely than magnitude-matched random
triples with A + B + C = 0 approach them, and a control constant (√3)
shows the single most extreme approach. Numerical proximity alone is not
evidence of a meaningful relationship, and none is claimed. Negative
result, preserved as specified.
