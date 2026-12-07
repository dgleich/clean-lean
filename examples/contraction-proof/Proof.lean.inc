-- generated: gpt-6 2026-12-07 role=assisted; see PROVENANCE.md
-- Appended after freshly generated statements by verify.py.
namespace ContractionProof

theorem residual_bounds_fixed_point_error_checked :
    CleanStatements.residual_bounds_fixed_point_error := by
  intro f q p x shrinking fixed
  change ((((0 : ℕ) : ℝ) ≤ q ∧ q < ((1 : ℕ) : ℝ)) ∧ ∀ x y : ℝ, |f x - f y| ≤ q * |x - y|) at shrinking
  simp only [Nat.cast_zero, Nat.cast_one] at shrinking
  change f p = p at fixed
  change |x - p| ≤ |x - f x| / (((1 : ℕ) : ℝ) - q)
  simp only [Nat.cast_one]
  obtain ⟨⟨_, hq⟩, contract⟩ := shrinking
  have hden : 0 < 1 - q := by linarith
  have hcontract : |f x - p| ≤ q * |x - p| := by
    simpa only [fixed] using contract x p
  have htriangle : |x - p| ≤ |x - f x| + |f x - p| := by
    calc
      |x - p| = |(x - f x) + (f x - p)| := by rw [sub_add_sub_cancel]
      _ ≤ |x - f x| + |f x - p| := abs_add_le _ _
  apply (le_div_iff₀ hden).2
  nlinarith

theorem contraction_fixed_point_is_unique_checked :
    CleanStatements.contraction_fixed_point_is_unique := by
  intro f q p r shrinking first second
  change ((((0 : ℕ) : ℝ) ≤ q ∧ q < ((1 : ℕ) : ℝ)) ∧ ∀ x y : ℝ, |f x - f y| ≤ q * |x - y|) at shrinking
  simp only [Nat.cast_zero, Nat.cast_one] at shrinking
  change f p = p at first
  change f r = r at second
  change p = r
  obtain ⟨⟨_, hq⟩, contract⟩ := shrinking
  have hcontract : |p - r| ≤ q * |p - r| := by
    simpa only [first, second] using contract p r
  have hnonneg : 0 ≤ |p - r| := abs_nonneg _
  have hzero : |p - r| = 0 := by nlinarith
  exact sub_eq_zero.mp (abs_eq_zero.mp hzero)

end ContractionProof

-- generated: gpt-6 2026-12-07 role=assisted; LLM-authored portions; see PROVENANCE.md
