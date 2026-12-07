-- generated: gpt-6 2026-12-07 role=assisted; see PROVENANCE.md
-- Appended after freshly generated statements by verify.py; not a standalone module.
namespace FirstProof

theorem determinant_of_transposed_product_checked :
    CleanStatements.determinant_of_transposed_product := by
  intro n A B
  change Matrix.det (A * B).transpose = Matrix.det A * Matrix.det B
  rw [Matrix.det_transpose, Matrix.det_mul]

end FirstProof

-- generated: gpt-6 2026-12-07 role=assisted; LLM-authored portions; see PROVENANCE.md
