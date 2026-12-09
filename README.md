:::llm gpt-6 2026-10-23 role=assisted

# Clean: readable mathematics for Lean

Clean is an experimental language for writing mathematical definitions and theorem
statements in a form you can read aloud. The same source translates to Lean and
renders as LaTeX, with attribution attached to each result.

:::llm gpt-6 2026-12-04 role=assisted

## Clean and Lean theorem statements

Here are statements in Clean alongside their ordinary Mathlib/Lean form.
The first three Lean examples include imports and one-line proofs so they can be
checked as written. The contraction example links to its longer proofs. Everything before `:= by` is the theorem statement.
These are readable, handwritten equivalents: the translator preserves explicit
module wrappers in its generated Lean. Clean does **not** generate the proofs
shown here. Attribution remains in the Clean source; Lean has no required
bibliographic field in a theorem declaration.

### A determinant identity

The determinant of a product is the product of the determinants.

**Clean**

```text
-- Import mathematical vocabulary and bibliography entries.
Import "../library/linear_algebra.clean"
Import "../library/sources.clean"

Result determinant product:
    Attribution: mathlib; Matrix.det_mul; specialized
    -- Introduce a dimension and two matrices of that size.
    Let n be a natural number
    Let A, B be complex n×n matrices
    Conclude: det(A*B) = det(A)*det(B)
```

**Lean**

```lean
import Mathlib.Data.Complex.Basic
import Mathlib.LinearAlgebra.Matrix.Determinant.Basic

theorem determinant_product (n : ℕ) (A B : Matrix (Fin n) (Fin n) ℂ) :
    Matrix.det (A * B) = Matrix.det A * Matrix.det B := by
  exact Matrix.det_mul A B
```

Lean indexes matrices by row and column types: `Fin n` supplies n indices,
so `Matrix (Fin n) (Fin n) ℂ` is the type of complex n×n matrices.

`Let` introduces the objects; `Conclude` states the claim. `Attribution` records
where the result comes from—here, Mathlib's determinant theorem, specialized to
complex matrices. The two imports supply the mathematical vocabulary and source
details. Import paths in this example are relative to a file in `examples/`.

### Adjacency symmetry

For an undirected graph, an edge from u to v is also an edge from v to u.

**Clean**

```text
Import "../library/graph_theory.clean"
Import "../library/sources.clean"

Result adjacency symmetry:
    Attribution: mathlib; SimpleGraph.adj_symm; specialized
    Let n: Natural
    Let G: Graph(n)
    -- Both vertices belong to the same finite vertex type.
    Let u, v: Vertex(n)
    Assume edge: adjacent(G,u,v)
    Conclude: adjacent(G,v,u)
```

`Let n: Natural` is the compact alternative to `Let n be a natural number`.
The [graph module](library/graph_theory.clean) supplies the meaning of `adjacent`.

**Lean**

```lean
import Mathlib.Combinatorics.SimpleGraph.Basic

theorem adjacency_symmetry (n : ℕ) (G : SimpleGraph (Fin n))
    (u v : Fin n) (edge : G.Adj u v) : G.Adj v u := by
  exact G.adj_symm edge
```

The named Clean assumption becomes a named Lean argument, `edge : G.Adj u v`.
`Fin n` is the type of n vertices, indexed from 0 to n−1.

### Continuity of a composition

The composition of two continuous real functions is continuous.

**Clean**

```text
Import "../library/analysis.clean"
Import "../library/sources.clean"

Result continuous composition:
    Attribution: mathlib; Continuous.comp; specialized
    -- The two type arguments are the domain and codomain.
    Let f, g: Function(Real,Real)
    Assume hf: continuous(f)
    Assume hg: continuous(g)
    Conclude: continuous(compose(f,g))
```

Here `hf` and `hg` name the two hypotheses. Result names can contain spaces;
the current parser requires each assumption name to be a single identifier.

**Lean**

```lean
import Mathlib.Topology.Instances.Real.Lemmas

theorem continuous_composition (f g : ℝ → ℝ)
    (hf : Continuous f) (hg : Continuous g) : Continuous (f ∘ g) := by
  exact hf.comp hg
```

Lean writes the function type as `ℝ → ℝ` and composition as `f ∘ g`.
Both versions assert continuity of f after g.

:::llm gpt-6 2026-12-09 role=assisted

### A contraction error bound

Both versions name the contraction condition before stating the theorem.
In Clean, `distance(x,y)` is defined as `abs(x-y)`; Lean already supplies `dist`.

**Clean definition**

```text
Condition contraction(f: Function(Real,Real),q: Real):
  Holds when:
    0 ≤ q and q < 1 and
    for every (x: Real,for every (y: Real,distance(f(x),f(y)) ≤ q*distance(x,y)))
```

**Lean definition**

```lean
def IsContraction (f : ℝ → ℝ) (q : ℝ) : Prop :=
  0 ≤ q ∧ q < 1 ∧ ∀ x y, dist (f x) (f y) ≤ q * dist x y
```

**Clean statement**

```text
Result residual bounds fixed point error:
  Attribution: contraction_estimates; a posteriori error estimate; adapted
  Let f: Function(Real,Real)
  Let q,p,x: Real
  Assume shrinking: contraction(f,q)
  Assume fixed: f(p) = p
  Conclude: distance(x,p) ≤ distance(x,f(x))/(1-q)
```

**Lean statement** (theorem header; proof omitted here)

```lean
theorem residual_bounds_fixed_point_error
    {f : ℝ → ℝ} {q p : ℝ} (x : ℝ)
    (hf : IsContraction f q) (hp : f p = p) :
    dist x p ≤ dist x (f x) / (1 - q)
```

Lean's braces mark arguments inferred at use sites; the named hypotheses are
ordinary theorem arguments. Both versions assume that p is a fixed point and
bound the error at x by its residual. See the [walkthrough](examples/contraction-proof/README.md)
for the complete Clean source and [handwritten Lean](examples/contraction-proof/Natural.lean)
for the definition and checked proofs.

:::

:::

For a result with hypotheses, use named `Assume` clauses. The
[eigenvector example](examples/similarity.clean) shows how an eigenvector changes
under a change of basis, using phrases such as `Let x be a complex n-vector` and
`Assume eigenpair: A*x = μ*x`.

Clean currently translates **statements, not proofs**. The repository includes
92 statements checked against their Mathlib proofs, along with exploratory
examples that show where the language still needs work.

See the [typeset examples](generated/specimen.pdf),
[Clean-to-Lean reference](docs/clean-to-lean.html),
[Clean and Dafny comparison](docs/clean-and-dafny.html),
[topology study and theorem comparisons](studies/topology/README.md),
[LAProof in Clean: models, error bounds and pending IEEE theorems](studies/laproof/README.md),
[checked zigzag bases](studies/zigzag-bases/README.md),
[maps of diagrams](studies/diagram-maps/README.md),
[changes of diagram shape](studies/shape-pullbacks/README.md), or
[language specification](docs/spec.md). For the direction of the design, see
[aspirational syntax](docs/aspirational-syntax.md).

See the [current compiler integration report](docs/language-integration.md) for
classified type values, dependent carrier records, stored replay and validation
status.

## More examples, with annotations

Clean supports full-line and trailing `--` comments. Nested block comments use
`/- … -/`, including within a line. See [comment rules](docs/spec.md#comment-lexing-implemented)
for quoted text and embedded Lean/LaTeX fields.
Comments explain the source without becoming part of the mathematical statement
or its LaTeX rendering. Use line comments for short explanations and block comments
for longer notes. Each block below is a separate example, with import paths
relative to `examples/`.

### State hypotheses and name an intermediate expression

A change of basis carries an eigenvector to an eigenvector of the transformed
matrix. Named assumptions make the conditions explicit.

```text
Import "../library/linear_algebra.clean"
Import "../library/sources.clean"

Result similarity transforms eigenvector:
    -- Cite just the part of Stewart's theorem being adapted.
    Attribution: stewart2001; Theorem 1.10, page 9; adapted; scope: eigenvector part
    Let n be a natural number
    Let A, S be complex n×n matrices
    Let x be a complex n-vector
    Let μ be a complex number

    -- Every assumption has a name for later reference.
    Assume invertibility: det(S) ≠ 0
    Assume nonzero: x ≠ 0
    Assume eigenpair: A*x = μ*x

    -- Give the transformed vector a local name.
    Let y = inverse(S)*x
    Conclude:
        y ≠ 0
        and
        (inverse(S)*A*S)*y = μ*y
```

The word `and` joins two claims in one conclusion. Indentation groups the
multiline expression. See the [source example](examples/similarity.clean).

### Define your own mathematical expressions

Definitions can be written directly in Clean and reused by later definitions.
This block is a definitions module rather than a theorem statement.

```text
Import "../library/types.clean"

Define square(x: Real): Real:
    -- Equals gives the definition in Clean.
    Equals: x^2
    -- The rendering template substitutes the actual argument for {x}.
    Render latex: ({x})^{{2}}

Define squared distance(x: Real, y: Real): Real:
    -- Multiword names work in function calls too.
    Equals: square(x-y)
```

The header declares argument types and a return type. `Render latex` is optional;
its doubled braces preserve literal LaTeX braces. Definitions in one file can be
used in another through an explicit `Import`.

### Give an existing Lean definition a readable interface

When a definition already exists in Lean, `Notation` supplies its Clean spelling,
type, and mathematical rendering. This is another standalone definitions module.

```text
Import "../library/types.clean"

Notation cos(x: Real): Real:
    -- Means is a Lean expression, using the declared argument x.
    Means: Real.cos x
    Render latex: \cos({x})
```

Use `Define … Equals:` to author an expression in Clean; use `Notation … Means:`
to expose an existing Lean expression. Both typed headers currently need the final
block colon, including the colon after the return type.

### Share a context across several results

State common objects once when presenting a family of related theorems.

```text
Import "../library/linear_algebra.clean"
Import "../library/sources.clean"

Context complex square matrices:
    Let n be a natural number
    Let A, B be complex n×n matrices

    -- Both results inherit the declarations above.
    Result determinant product:
        Attribution: mathlib; Matrix.det_mul; specialized
        Conclude: det(A*B) = det(A)*det(B)

    Result determinant transpose:
        Attribution: mathlib; Matrix.det_transpose; specialized
        Conclude: det(transpose(A)) = det(A)
```

LaTeX can repeat the declarations in each result or show the context once and
explicitly say “Using Context (1).” See the [rendering comparison](generated/contexts.pdf).

### Use readable names for algorithms

This statement says that sorting preserves the number of list elements.

```text
Import "../library/algorithms.clean"
Import "../library/sources.clean"
Import "modules/sorting.clean"

Result insertion sort preserves length:
    Attribution: mathlib; List.length_insertionSort; specialized
    Let xs: List(Natural)
    -- Here, insertion sort is one function name, including the space.
    Conclude: length(insertion sort(xs)) = length(xs)
```

This example exposes Mathlib's insertion sort. To explore defining the algorithms
in Clean itself, see the proposed [insertion-sort](examples/proposed/insertion-sort.clean)
and [heapsort](examples/proposed/heap-sort.clean) specimens. Their recursive syntax
is not implemented; [sorting examples and proof status](docs/sorting-examples.md)
explains the distinction and the independent Lean comparison-complexity proof.

:::

:::llm 2026-10-23 role=assisted

## Write a paper around the statements

Published prose can use indented `Text:` blocks or equivalent triple-quoted blocks.
There is no separate Clean heading syntax: put headings inside a tagged payload.

```text
Text latex:
    \section{Matrix products}
    We study $n \times n$ matrices.

"""latex
\section{Matrix products}
We study $n \times n$ matrices.
"""
```

Untagged text is plain prose. `/-! … -/` supplies free prose, while `/-- … -/`
attaches documentation to the following definition or result and its generated
Lean declaration. Ordinary comments remain unpublished. See the
[literate source](examples/literate.clean), [typeset specimen](generated/literate.pdf),
and [precise syntax and limits](docs/literate-text.md). LaTeX rendering is implemented;
Typst payloads are preserved but require a future Typst renderer.

:::llm gpt-6 2026-12-07 role=assisted

## Using Clean with an agent

The practical workflow is to point an agent at this repository and ask it to
formalize your theorem **within Clean**, or explain precisely what Clean needs
to add to express it. Review the Clean statement and its assumptions first; then
have the agent generate Lean and prove that generated proposition.

Follow the [first-proof walkthrough](examples/first-proof/README.md) for a complete
example: an authored Clean theorem about determinants, its generated Lean statement,
a separate Lean proof, and one command that regenerates and checks the result:

```sh
python examples/first-proof/verify.py
```

For a more substantial example, try the [contraction walkthrough](examples/contraction-proof/README.md):
define distance and a quantified contraction condition in Clean, then prove a
residual error bound and uniqueness of an existing fixed point in Lean.

```sh
python examples/contraction-proof/verify.py
```

The walkthrough includes setup instructions and a prompt you can give an agent.
Clean is an early, human-directed, LLM-assisted prototype: language design and
mathematical scope have been guided by David Gleich, while much of the implementation
and documentation was drafted by LLMs. Expect missing features and uneven repository
organization. A successful translation is not a proof, and a checked proof still
needs human review of whether the formal statement means what was intended.
See the [magnetic study](studies/magnetic/README.md) for a larger application.

:::

## Try it

Python 3.10+ is sufficient for the core translator. BibTeX imports use an optional dependency: install with `python3 -m pip install -e ".[bibtex]"`. Run from this directory:

```sh
python3 -m cleanlang check corpus/*.clean
python3 -m cleanlang build examples/determinants.clean
python3 -m cleanlang lean examples/notation.clean
python3 examples/first-proof/verify.py
```

`check` validates supported Clean syntax and signatures. It does not run Lean. Generated wrappers allow Lean to check each declared `Means` expression, including parameter and return types.

For [BibTeX attribution](docs/spec.md#bibtex-sources), use `Import BibTeX "references.bib"`; see [the specimen](examples/bibtex.clean). Citation keys become source keys. This imports bibliography data, not mathematical definitions.

## Lean checking

The project pins Lean and Mathlib v4.24.0. With elan/Lake installed, obtain the pinned dependencies using `lake build`; use `lake exe cache get` for Mathlib's precompiled modules when needed.

```sh
python3 verify_corpus.py
python3 verify_notation.py
lake env lean generated/VerifiedCorpus.lean
lake env lean generated/VerifiedNotation.lean
lake env lean generated/similarity.lean
lake env lean generated/extension.lean
```

Normal translation defines propositions; it does not prove them. The corpus fixture proves all **92 statements, 23 each** in linear algebra, graph theory, analysis, and CLR-aligned undergraduate algorithms against their Mathlib sources. Algorithm coverage is sorting and arithmetic, not a complete CLR formalization. The Stewart proof lives in the sibling `stewart-lean` project; this project's generated Stewart output is a statement.

## Recent paper statements

Three [working Clean statements](examples/recent-papers.clean) now use complete [Lean mathematical definitions](CleanPapers/Definitions.lean): magnetic walk profiles, size-specific conductance, and an SDP certificate. See [definitions, domain choices, and reproduction commands](docs/paper-translations.md), [generated Lean](generated/RecentPapers.lean), and the [PDF](generated/recent-papers.pdf). The magnetic forward identity now has a proof; the Cheeger and SDP statements remain typechecked but unproved. Independent Lean checks also verify their translated shapes.

:::

:::llm gpt-6 2026-10-29 role=assisted

## Magnetic matrices: Clean statements with Lean proofs

The [magnetic formalization](studies/magnetic/README.md) proves the forward
walk-profile/Fourier identity for all walk lengths, Hermitian symmetry, and supporting
results. Read the [Clean definitions](studies/magnetic/Statements.clean),
[annotated statements](studies/magnetic/Statements.clean), [Lean proof](studies/magnetic/Reference.lean),
or [PDF](studies/magnetic/generated/magnetic.pdf). The verification also identifies an odd-length
endpoint counterexample to the pinned v1 inverse formula. The study provides five artifacts, from authored statements to generated Lean proofs. Its Clean source imports the placeholder [Common library](library/Common.clean); the Lean files import only Mathlib.

:::

:::llm 2026-10-23 role=assisted

## LaTeX

The [clean.sty package](latex/clean.sty) inputs generated fragments, not raw Clean syntax. No shell escape is required. Compile each specimen twice:

```sh
pdflatex -interaction=nonstopmode -halt-on-error -output-directory generated latex/specimen.tex
pdflatex -interaction=nonstopmode -halt-on-error -output-directory generated latex/specimen.tex
```

The same commands apply to `latex/contexts.tex` and `latex/notation.tex`. Context rendering is selected explicitly with `\CleanInput[contexts=expanded]{examples/determinants.clean}` or `contexts=referenced`. Expanded is the default; referenced results always say which context they use. See the [comparison](generated/contexts.pdf).

## Files and workflow

Every language change must satisfy the [hard acceptance requirements](docs/language-change-acceptance.md): a unique parse and a precise, unique fully elaborated Lean target. [AGENTS.md](AGENTS.md) requires grammar and translation rules, a uniqueness argument, and independent test oracles. The [initial acceptance cases](tests/acceptance/language-contract.json) are pending; existing regression tests do not certify the prototype.

- `library/*.clean`: authored types, notations, phrases, imports, and sources.
- `examples/modules/square-matrices.clean`: a derived type alias and prose phrase.
- `corpus/*.clean`: statements with explicit imports.
- `corpus/catalog.json`, `corpus/references.json`: generated scholarly provenance, not mathematical definitions or function mappings.
- `generated/`: Lean, TeX, metadata, and small reviewable PDFs.
- `build_corpus.py`: recreates corpus statements and provenance at the pinned Mathlib revision.

See [AGENTS.md](AGENTS.md) for Git rules: retain a linear local history of intermediate steps, including failing states. Checks document progress; they do not gate commits. Do not squash history or publish without explicit authorization.

See [recent-paper specimens](docs/recent-paper-examples.md) for source-based aspirational statements beyond the verified corpus.

## Limits

See [module syntax and limitations](docs/notation-prototype.md). Clean remains a statement-language prototype: it has no proof language, unrestricted mathematical English, general dependent-type inference, or Lean typeclass declaration syntax. The initial matrix operation module uses complex scalars; composition uses real functions. Imported modules currently contain definitions, not results. See [THIRD_PARTY.md](THIRD_PARTY.md) for attribution and licensing.

Authored `Define … Equals:` now supports reusable Clean expressions and predicates.
The corpus has 92 statements (23 per subject; 80 distinct Mathlib source lemmas).
See [porting findings and next gaps](docs/porting-findings.md). Run
`python3 verify_definitions.py` followed by
`lake env lean generated/VerifiedDefinitions.lean` for the bounded structural
translation checks, in addition to the existing corpus checks.

## Review and editor support

Open the [local review workspace](docs/review.html) to browse highlighted Clean
files beside their generated Lean, follow imports, and export review notes.
See the [review walkthrough](docs/review-workflow.md) and
[VS Code / Emacs / Vim setup](editors/README.md). Rebuild the offline snapshot with
`python3 tools/build_review.py`; highlighting does not certify parsing or proofs.

## Authored sorting examples

See [sorting examples and proof status](docs/sorting-examples.md) for proposed Clean insertion sort and heapsort, and an independent Lean proof of heapsort comparison complexity.

## Provenance

This human-directed prototype includes LLM-authored code and text. See [provenance and source boundaries](PROVENANCE.md), including the distinction between generated adaptations and upstream mathematics. Historical commits predate the retrospective tags.


:::llm gpt-6 2026-10-30 role=assisted

Named [conditions](docs/conditions.md) now support readable assumption names:

```text
Condition positive(x: Real):
    Holds when: x > 0
    Assumption name: positivity of {x}

-- Within a result declaring x and y:
Assume positive(x), positive(y)
```

See the [working example](examples/conditions.clean). Commas inside function arguments
stay inside the expression; commas outside parentheses separate assumptions.
:::


:::llm gpt-6 2026-11-05 role=assisted

Clean now uses a **generated parser**: [grammar/clean.lark](grammar/clean.lark) is
the executable syntax source. After editing it, run:

```sh
python3 -m pip install -e ".[parser]"
python3 tools/generate_parser.py
python3 tools/generate_parser.py --check
```

The checked-in parser runs without Lark installed. Generation rejects grammar and
lexer conflicts; tests check independent syntax trees and detect stale output.
[The parser guide](docs/generated-parser.md) explains layout, name/type checking,
and Lean translation boundaries.
:::

:::llm gpt-6 2026-11-07 role=assisted

Current implementation checkpoint: [declared operators and numerals](docs/operator-numeral-integration.md) are in the working compiler, and all 92 curated Mathlib corpus proofs check. The wider library/test migration is incomplete; the full regression suite is not passing.
:::
