# Independent staged macOS replay of the upstream Lean proof

## Provenance and result
Author of the proof: Siddharth Ravi. Source: https://github.com/lefttosolve2/open-math-agents/issues/422331 (corrected ZIP attached to the issue).
Corrected archive SHA-256: `ab53a8de4f9091610c8f79c926c90d0c9e6ddddd3a592a29d18ffb6905680443`.
The archive was inspected independently; its `anc/lean/src/covering-array-binary-strength3/Branches.lean` hashes to `6cbf19b0b6760ccd1e1bc7748c068669bce0b11cbc1e702173a9931e23c0d7d9`, identical to the final Mac log.
Local compiled Branches.olean SHA-256: `451dba78fbe2144b3066fe5b9be8530889f9e96404383c6f32ace8f2ca557042` (diagnostic only, not a cross-platform reproducibility requirement).
Lean 4.33.1, arm64-apple-darwin24.6.0, commit `819816b2e0a3bf405af45ae5c7af2491d8f5bee6`.
formal-conjectures revision `9097e2f90e66d2f6244209cb1c07f7120d17ec53`; Mathlib revision `0df444a360eaa60ab8c11dca51a86af692955474`.

The final import check succeeded at approximately 22:59 JST 1 January 2027. Output includes:
```
SmallCell.Prices.minima : Minimum19 21 ∧ Minimum19 22
'SmallCell.Prices.minima' depends on axioms: [propext, Classical.choice, Quot.sound]
FINAL THEOREM CHECK PASS
```
The final shell's separate outer exit status line was not present in the uploaded log; the successful final import and subsequent hash/version/disk output are recorded. No mathematical proof source changes were requested; the terminal source hash matches. Stage logs include the recovered missing dependency in the Slot stage; no such failed check was counted as completed.

## Independent reproduction on Linux (recommended)
1. Obtain the corrected archive at the cited issue and verify SHA-256 before extraction. The original first archive is incomplete.
2. Use a sufficiently provisioned Linux environment (upstream estimates about 16 GB RAM and 11 hours, not guaranteed). Install required Lean 4.33.1/lake, uv, Git, GCC, curl and flock. Follow the archive's README.
3. From the freshly extracted `anc/lean` directory run the upstream command `bash scripts/covering-array-binary-strength3/check.sh`. Save the entire log and exit status; there is no need to use our hybrid tables or supplemental Lean files for this proof.
4. The pinned dependency revision and final source hash should match above. Verify the theorem and axioms as printed, with no unproved hypotheses or nonstandard axioms. On a completed build, `check_final.lean` in this directory provides a separate final import check when LEAN_PATH points to the generated modules and pinned dependencies.

The original author described an unfinished clean regeneration at the time this archive was published; we verified the full staged route on macOS, not a byte-identical rerun of the Linux entry point.

## macOS execution notes (the approach actually used)
The investigator had an Apple Silicon Mac with 48 GB memory. The machine had limited free disk space; the sequential helper stopped before a new module when free space dropped below 8 GiB.
- Extract the corrected archive. Pin Lean 4.33.1 and the formal-conjectures/Mathlib revisions above. Use selective Mathlib cache retrieval for imports rather than downloading unnecessary modules.
- Use Python 3.12 through uv, with scipy 1.18.1 and pynauty 2.8.8.1. The original generated code requires GNU sed (the observed version was 4.10); macOS wc can yield padded counts, so normalizing output is needed when shell tests compare exact numeric strings.
- The original scripts use GCC and Linux-specific flock and /proc. Our Mac adaptation supplied a C++ compatibility wrapper and used sequential Lean invocations, without editing mathematical Lean sources. Earlier modules were compiled with ordinary Lean; later stages used the options `-j1 -DElab.async=false -DautoImplicit=false -DrelaxedAutoImplicit=false`.
- Follow the module and generator order in the upstream `check.sh` and `balanced/check_bridge.sh`, preserving earlier successful .olean outputs. For missing Mathlib imports, install the specific pinned dependency and rerun the failed module only. Do not treat partial .olean files, an unfinished generator, or a failed batch as success.
- The final bridge validates the 1,072 starts against the pinned replay data and runs all 190 certificate groups, then LateEnds and Branches. Our match check and PASS entries are included.
- To verify the final theorem, use the exact same pinned LEAN_PATH, run `lean --stdin < check_final.lean` using the included file path, and inspect the theorem, definitions and axioms. It is not necessary to bundle any of the upstream Lean sources in this supplemental archive.
- The local procedure was staged interactively, and this document does not claim a newly tested one-command macOS installer.

## Evidence format
`log-extracts/`: allow-listed lines from the user-supplied logs. Private paths, tool notices, machine names, warnings and other nonessential text were excluded. Original full logs remain privately retained; their SHA-256 hashes appear in `log_counts.tsv`.
`interactive_early_stage.tsv`: 51 module successes reported in the earlier interactive verification; not raw log extracts. The included log extracts account for 1,072 other distinct module PASS lines. This is how the cumulative 1,123 count is obtained.
`verify_replay.py`: validates coverage of the extracts, uniqueness, 190 final batches, final theorem and standard dependencies. It does not re-execute Lean or independently establish the mathematical premises; use the upstream source and kernel to do that.

No upstream archive/source files are redistributed here. Cite Ravi for the proof, this package as an independent verification record.
