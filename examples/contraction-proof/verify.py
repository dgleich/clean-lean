# generated: gpt-6 2026-12-07 role=assisted; see PROVENANCE.md
"""Regenerate contraction statements and kernel-check proofs of their exact targets."""
from pathlib import Path
import os
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
OUTPUT = HERE / 'generated'


def main():
    OUTPUT.mkdir(exist_ok=True)
    statements = OUTPUT / 'Statements.lean'
    subprocess.run(
        [sys.executable, '-m', 'cleanlang', 'lean', str(HERE / 'Statement.clean'),
         '--output', str(statements)], cwd=ROOT, check=True)
    statements.write_text(statements.read_text().rstrip() + '\n\n' +
                          '-- generated: gpt-6 2026-12-07 role=assisted; '
                          'LLM-authored portions; see PROVENANCE.md\n')
    verified = OUTPUT / 'Verified.lean'
    verified.write_text('import Mathlib.Tactic.Linarith\n' + statements.read_text() + '\n' +
                        (HERE / 'Proof.lean.inc').read_text())
    subprocess.run([os.environ.get('LAKE', 'lake'), 'env', 'lean', str(verified)],
                   cwd=ROOT, check=True)
    subprocess.run([os.environ.get('LAKE', 'lake'), 'env', 'lean',
                    str(HERE / 'Natural.lean')], cwd=ROOT, check=True)
    print('PASS: Handwritten Lean comparison checked.')
    print('PASS: Lean checked both proofs of the freshly generated contraction statements.')


if __name__ == '__main__':
    main()

# generated: gpt-6 2026-12-07 role=assisted; LLM-authored portions; see PROVENANCE.md
