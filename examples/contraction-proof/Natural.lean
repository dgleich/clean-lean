-- generated: gpt-6 2026-12-09 role=assisted; see PROVENANCE.md
import Mathlib.Topology.Instances.Real.Lemmas
import Mathlib.Tactic.Linarith

namespace ContractionExample

def IsContraction (f : ℝ → ℝ) (q : ℝ) : Prop :=
  0 ≤ q ∧ q < 1 ∧ ∀ x y, dist (f x) (f y) ≤ q * dist x y

theorem residual_bounds_fixed_point_error
    {f : ℝ → ℝ} {q p : ℝ} (x : ℝ)
    (hf : IsContraction f q) (hp : f p = p) :
    dist x p ≤ dist x (f x) / (1 - q) := by
  obtain ⟨_, hq, contract⟩ := hf
  have hden : 0 < 1 - q := by linarith
  have hcontract : dist (f x) p ≤ q * dist x p := by
    simpa only [hp] using contract x p
  have htriangle := dist_triangle x (f x) p
  apply (le_div_iff₀ hden).2
  nlinarith

theorem fixed_point_unique
    {f : ℝ → ℝ} {q p r : ℝ}
    (hf : IsContraction f q) (hp : f p = p) (hr : f r = r) :
    p = r := by
  obtain ⟨_, hq, contract⟩ := hf
  have hcontract : dist p r ≤ q * dist p r := by
    simpa only [hp, hr] using contract p r
  have hnonneg : 0 ≤ dist p r := dist_nonneg
  have hzero : dist p r = 0 := by nlinarith
  exact dist_eq_zero.mp hzero

end ContractionExample

-- generated: gpt-6 2026-12-09 role=assisted; LLM-authored portions; see PROVENANCE.md
