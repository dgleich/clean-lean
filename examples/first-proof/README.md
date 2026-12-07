:::llm gpt-6 2026-12-07 role=assisted

# First workflow: a Clean statement with a checked Lean proof

Clean is an experimental, human-directed, LLM-assisted project. An agent can help
write a formalization and discover missing language or library support. The agent's
explanation is not the evidence that a theorem is proved: Lean must check a proof
of the statement generated from your Clean source. You must also review whether
that statement captures the mathematics you intended.

This small example proves that the determinant of the transpose of a product is
the product of the determinants. It uses existing syntax and library declarations.
It requires no compiler edits and does not import `CleanPapers`.

## Start here

With Git, Python 3.10+ and elan/Lake installed:

```sh
git clone https://github.com/dgleich/clean-lean.git
cd clean-lean
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -e .
lake exe cache get
python examples/first-proof/verify.py
```

Keep the committed `lean-toolchain` and `lake-manifest.json`: the example uses the
repository's pinned Lean and Mathlib versions. `lake exe cache get` obtains the
Mathlib build cache; initial dependency downloads can take time. The example
uses no optional BibTeX or parser-development dependencies. If Lake is not on
PATH, set `LAKE` to its executable path when running the verifier.

Successful verification ends with:

```text
PASS: Lean checked the proof of the freshly generated Clean statement.
```

Use this targeted command for the walkthrough. Full repository discovery is not
a prerequisite: the broader regression suite is unresolved and has included
pathologically long-running review tests.

## 1. Agree on the mathematical statement

Start with “For complex square matrices A and B of the same size, prove
`det((AB)ᵀ) = det(A) det(B)`.” Fix the field, dimensions and any hypotheses before
asking for a proof. Here no invertibility assumption is needed.

[Statement.clean](Statement.clean) is the authored source:

```text
Import "../../library/linear_algebra.clean"
Import "../../library/sources.clean"

Result determinant of transposed product:
  Attribution: mathlib; Matrix.det_transpose; adapted; scope: combined with Matrix.det_mul
  Let n: Natural
  Let A, B: Matrix(n,n,Complex)
  Conclude: det(transpose(A*B)) = det(A)*det(B)
```

These imports explicitly provide the types, operations and source metadata.
The `mathlib` source checks declaration names, so its location names one actual
declaration; the scope records the combination with the second result.

## 2. Translate and inspect

From the repository root:

```sh
python -m cleanlang check examples/first-proof/Statement.clean
python -m cleanlang lean examples/first-proof/Statement.clean \
  --output examples/first-proof/generated/Statements.lean
```

`check` checks Clean syntax and supported signatures. It does not invoke Lean or
prove the result. The second command produces [Statements.lean](generated/Statements.lean),
including explicitly declared wrappers and the proposition
`CleanStatements.determinant_of_transposed_product`.

Inspect that declaration and its imported definitions. In ordinary mathematical
Lean notation, its claim is:

```lean
∀ (n : ℕ) (A B : Matrix (Fin n) (Fin n) ℂ),
  Matrix.det (A * B).transpose = Matrix.det A * Matrix.det B
```

This is a readable equivalent, not a verbatim copy of the wrapper-based generated
code. The generated proposition itself is the target of the next step.

## 3. Prove that generated proposition

[Proof.lean.inc](Proof.lean.inc) is an authored Lean fragment:

```lean
namespace FirstProof

theorem determinant_of_transposed_product_checked :
    CleanStatements.determinant_of_transposed_product := by
  intro n A B
  change Matrix.det (A * B).transpose = Matrix.det A * Matrix.det B
  rw [Matrix.det_transpose, Matrix.det_mul]

end FirstProof
```

`intro` introduces the matrices and dimension. `change` exposes the familiar
Mathlib expression; Lean checks that it is definitionally equal to the generated
goal. The two rewrite lemmas then prove it. There is no `sorry` or new axiom.

The `.inc` file is a fragment, not a standalone Lean module. [verify.py](verify.py)
regenerates the statement through the public CLI, appends that fragment to
[Verified.lean](generated/Verified.lean), and runs `lake env lean` on the combined
file. It exits unsuccessfully if either translation or Lean checking fails.

```sh
python examples/first-proof/verify.py
```

Edit `Statement.clean` and `Proof.lean.inc`, then rerun the verifier. Do not edit
the generated files to make a proof pass. A proof of a separately handwritten
lookalike theorem would not establish the generated claim. Compilation of the
statement alone would not establish it either.

## Give an agent this task

After pointing the agent at your checkout, adapt this prompt:

> Read AGENTS.md and examples/first-proof/README.md. Formalize the following
> mathematical claim within Clean: [state the claim and cite its source]. First
> propose the Clean statement and explain its assumptions, domains and definitions
> so I can review its meaning. Use explicit existing modules, and author new
> mathematical definitions in Clean where supported. If a definition, inference
> rule or syntax feature is missing, report the precise gap and a proposed addition;
> do not silently weaken the theorem, assume its conclusion, or hide the missing
> mathematics in an opaque Lean adapter. Then generate Lean from the accepted Clean
> source and write a Lean proof of that generated proposition. Keep the authored
> source and proof separate from generated output, provide a reproducible checking
> command, and report exactly what checked and what remains unproved. Follow the
> repository's provenance and language-change acceptance rules.

Two useful outcomes are a checked formalization, or a concrete account of what
Clean needs to express it. Missing syntax, missing Mathlib mathematics, and an
unfinished proof are different problems; ask the agent to distinguish them.
A language extension needs the repository's parsing and exact Lean-target checks,
not just a successful proof of one example.

For larger applications, start with one definition or lemma and follow the same
loop. The [magnetic study](../../studies/magnetic/README.md) shows a paper-scale
version, with source statements, generated statements, proofs and documented
limitations. Proposed study files elsewhere in this repository are not necessarily
implemented examples. The [current integration report](../../docs/language-integration.md)
and [topology acceptance audit](../../studies/topology/implementation-status.md)
record broader gaps; older “running” notes are historical, not live job status.
:::
