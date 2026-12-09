:::llm gpt-6 2026-12-07 role=assisted

# A second workflow: contraction error bounds and uniqueness

This example builds on the [determinant walkthrough](../first-proof/README.md).
It adds authored mathematical definitions, a quantified hypothesis, two theorem
statements, and proofs that combine several facts. It uses the same installed
Python and pinned Lean/Mathlib environment. From the repository root, run:

```sh
python examples/contraction-proof/verify.py
```

The verifier regenerates both statements from Clean, appends the authored Lean
proof fragment, and checks the combined file. Successful verification prints:

```text
PASS: Lean checked both proofs of the freshly generated contraction statements.
```

## The mathematical problem

Suppose a real function f has contraction factor q, with 0 ≤ q < 1:

```math
|f(x)-f(y)| \le q|x-y| \quad\text{for all }x,y.
```

If p is a fixed point, then the error in an approximation x is bounded by its
residual:

```math
|x-p| \le \frac{|x-f(x)|}{1-q}.
```

The residual can be evaluated without knowing p. For example, with q = 1/2,
a residual of at most 0.001 certifies an error of at most 0.002, provided the
hypotheses hold. The second result says that two fixed points must be equal.

These theorems **assume a fixed point exists**. They do not prove existence or
convergence of an iteration, and they do not cover floating-point evaluation
error. Those would be further formalization tasks. The source metadata identifies
standard contraction estimates, not a new research result or a direct invocation
of Mathlib's Banach fixed-point theorem.

## Define the mathematics in Clean

[Definitions.clean](Definitions.clean) imports the existing analysis module and
adds two authored definitions:

```text
Define distance(x: Real,y: Real): Real:
  Equals: abs(x-y)
  Render latex: \lvert {x}-{y}\rvert

Condition contraction(f: Function(Real,Real),q: Real):
  Holds when:
    0 ≤ q and q < 1 and
    for every (x: Real,for every (y: Real,distance(f(x),f(y)) ≤ q*distance(x,y)))
  Render: {f} is a contraction with factor {q}
```

`distance` returns a number. `contraction` returns a condition that can be assumed.
Its `for every` binders state the bound for all inputs, rather than testing a few
sample points. No mathematical definition is hidden in a new `Means` adapter.
There is no new language syntax in this example.

## State the results

[Statement.clean](Statement.clean) imports those definitions and supplies the
source metadata. Its main result is:

```text
Result residual bounds fixed point error:
  Attribution: contraction_estimates; a posteriori error estimate; adapted
  Let f: Function(Real,Real)
  Let q,p,x: Real
  Assume shrinking: contraction(f,q)
  Assume fixed: f(p) = p
  Conclude: distance(x,p) ≤ distance(x,f(x))/(1-q)
```

The second result uses the same condition:

```text
Result contraction fixed point is unique:
  Attribution: contraction_estimates; uniqueness of an existing fixed point; adapted
  Let f: Function(Real,Real)
  Let q,p,r: Real
  Assume shrinking: contraction(f,q)
  Assume first: f(p) = p
  Assume second: f(r) = r
  Conclude: p = r
```

The real domains, strict bound q < 1, and fixed-point equations matter. Review
those before asking an agent for the proof. In particular, changing q < 1 to
q ≤ 1 would permit the identity function, which has many fixed points.

:::llm gpt-6 2026-12-09 role=assisted

## The natural Lean statements

The Clean statements above use a named condition. In handwritten Lean we would
name that condition too, using the existing real distance `dist`:

```lean
def IsContraction (f : ℝ → ℝ) (q : ℝ) : Prop :=
  0 ≤ q ∧ q < 1 ∧ ∀ x y, dist (f x) (f y) ≤ q * dist x y
```

Then the theorem headers are:

```lean
theorem residual_bounds_fixed_point_error
    {f : ℝ → ℝ} {q p : ℝ} (x : ℝ)
    (hf : IsContraction f q) (hp : f p = p) :
    dist x p ≤ dist x (f x) / (1 - q)

theorem fixed_point_unique
    {f : ℝ → ℝ} {q p r : ℝ}
    (hf : IsContraction f q) (hp : f p = p) (hr : f r = r) :
    p = r
```

Proofs are omitted from these header excerpts. [Natural.lean](Natural.lean)
contains the complete, checked handwritten definitions and proofs. Its implicit
parameters use Lean's usual braces; it uses named hypotheses and ordinary metric
notation throughout. On real numbers, `dist x y` is the absolute difference used
by our Clean definition.

The workflow still separately proves the generated Clean propositions in
[Proof.lean.inc](Proof.lean.inc). The verifier checks both that generated proof
file and the handwritten comparison file; the latter does not replace the former.
:::

The proof has four mathematical steps:

1. From q < 1, establish that the denominator 1 − q is positive.
2. Substitute f(p) = p into the contraction inequality.
3. Use the triangle inequality to obtain
   `|x-p| ≤ |x-f(x)| + q*|x-p|`.
4. Rearrange and divide by the positive denominator.

The uniqueness proof applies contraction to two fixed points. Their distance d
satisfies d ≥ 0 and d ≤ qd; since q < 1, d = 0 and the points coincide.

In Lean, the main proof uses `abs_add_le`, `le_div_iff₀`, and `nlinarith` for the
algebraic consequence. `nlinarith` produces a proof checked by Lean; it is not
numerical testing of selected values. The fragment also exposes the generated
wrappers using `change` and simplifies natural-to-real casts of 0 and 1 using
`Nat.cast_zero` and `Nat.cast_one`. Those steps are needed because Clean's literals
retain their declared interpretation. The proof matches the generated grouping
of conjunctions explicitly.

## Repeat this workflow with an agent

Use the [first walkthrough's prompt](../first-proof/README.md#give-an-agent-this-task),
with a request such as:

> Formalize a residual error estimate for real contraction mappings. Define distance
> and contraction in Clean, state the assumptions explicitly, and prove both the
> estimate and uniqueness of an existing fixed point in Lean. Prove the propositions
> generated from the Clean statements. Identify any missing syntax or mathematical
> definitions; do not silently add an existence theorem or floating-point claim.

Edit `Definitions.clean`, `Statement.clean`, or `Proof.lean.inc`, then rerun the
verifier. It invokes the public Clean CLI, adds the `Mathlib.Tactic.Linarith` import
needed by the proof, and writes [generated/Verified.lean](generated/Verified.lean).
The proof fragment is not standalone; the generated file contains its definitions
and theorem targets. A failed translation or Lean check makes the command fail.

This is a worked example of the current compiler, not evidence that the full
language regression suite passes. The determinant walkthrough remains the smaller
starting point; this example shows how to extend the same process to authored
conditions and a multi-step argument.
:::
