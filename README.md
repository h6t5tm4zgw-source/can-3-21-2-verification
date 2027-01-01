# Binary strength-three covering arrays: complementary verification and formal proof replay

Verification report v2.0, 1 January 2027. The result is **CAN(3,21,2) = CAN(3,22,2) = 19**.

Our independent contribution is the computational replay of two public claims, additional exact searches using our earlier restrictions, and staged macOS reproduction of Ravi's published Lean proof through the unconditional final theorem. It is **not** a priority claim, a claim of peer review, or a complete formalization of our own hybrid search.

## Results

- 11,230 necessary marked-pair starting classes, of which 8,562 were excluded directly and the remaining 2,668 excluded by each of two exact independent implementations.
- Both independent searches agree on the candidate-domain cardinalities of all 2,668 classes, with no unresolved outcomes.
- The public 19-row witnesses at widths 21 and 22 pass exhaustive triple coverage.
- Ravi's proof: 190/190 final certificate batches, 1,123 cumulative module passes reported (1,072 distinct in the included text-log extracts plus 51 early interactive reports).
- Lean 4.33.1: `SmallCell.Prices.minima : Minimum19 21 ∧ Minimum19 22`, with only `propext`, `Classical.choice`, and `Quot.sound`. Source hash matches the corrected archive.

## Files
- `CAN19_Technical_Report.pdf`, `can19_verification.tex`: manuscript.
- `lean/`: original conditional minimality, arithmetic and upper witness proofs; see `LEAN_STATUS.md`.
- `lean/upstream_replay/`: the independent upstream replay record, pinned provenance, final import check, and reproducibility instructions. The upstream Lean source archive is not distributed here.
- `public_github_review_20270101/`: hybrid verification source, numerical input snapshots and recorded outputs.
- `scripts/verify_snapshot.py`: check recorded coverage and statuses.
- `scripts/reproduce_final.sh`: regenerate final-stage exclusions and both searches in a disposable copy. No paid service or network needed after the package is obtained and dependencies installed.
- `NOTICES.md`: attribution and provenance.
- `TIMELINE.md`: research history and decision points.
- `SHA256SUMS`: package integrity manifest.

## Verification
Run from package root:
```sh
sha256sum -c SHA256SUMS
python3 scripts/verify_snapshot.py
python3 lean/upstream_replay/verify_replay.py
sh scripts/reproduce_final.sh
```
On macOS, use `shasum -a 256 -c SHA256SUMS` if GNU sha256sum is unavailable. A Python 3 interpreter and C++17 compiler are needed for the hybrid rerun. The record checkers are not a replacement for Lean or rerunning the computations.

The hybrid search is conditional on the cited marked-pair reduction and prior exclusion tables. The complete previous certificate ledger is not distributed. For an independent end-to-end proof, download the corrected cited Ravi archive and run the upstream build (see replay guide). The data are supplied for independent review. Public release requires the investigator's review of attribution and license choices; this archive has not been publicly submitted.
