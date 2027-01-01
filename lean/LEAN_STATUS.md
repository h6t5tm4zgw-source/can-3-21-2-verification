# Original supplemental Lean formalization: exact scope

Tested with Lean 4.38.0-rc2. Run from this directory:
```sh
lean ArithmeticAudit.lean
lean -o LogicalConclusion.olean LogicalConclusion.lean
LEAN_PATH=. lean UpperWitness.lean
```

- ArithmeticAudit: eight finite pricing/terminal inequality theorems, ordinary decide.
- LogicalConclusion: column restriction, row duplication, and minimality conditional on the lower-bound proposition.
- UpperWitness: 19-by-22 witness, all triples and eight Boolean patterns, ordinary decide. The final theorem conditionalMinimum19 receives the proposition that no 18-by-21 covering array exists as an explicit premise. Standard Lean logical axioms are reported; no sorryAx/native-evaluation axiom in these modules.
- Lower bound: independently reproduced exact computation, **not a fully kernel-checked proof in these files**.

## Complete formalization path
1. Define and prove strength-three projection, histogram, row/column symmetries, and the marked-pair reduction (with attribution to the public proof).
2. Prove completeness and soundness of canonical orbit enumeration and of the prior two-, four-, five-column exclusion tables; alternatively use the unpruned public reduction directly.
3. Define an exact finite extension certificate and sound checker: enumerate all necessary masks, justify every pruning bound, check that the branch partition is exhaustive. Supply certificates for all cases; prove the checker accepted them through Lean kernel reduction. Do not introduce a lower-bound axiom or accept an unproved native computation as kernel verification.
4. Instantiate the lower-bound statement and apply conditionalMinimum19, auditing all dependencies.

## Separate upstream proof replay completed
The public proof by Ravi was independently replayed in a staged macOS build on 1 January 2027. See upstream_replay/README.md for the result, pinned dependencies, hashes and verification recipe. The final theorem is unconditional. This does not change the conditional scope of the original supplemental files above and does not formalize our hybrid search.
