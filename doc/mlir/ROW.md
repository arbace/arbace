# MLIR's row (ML11), write-ahead

Status: **write-ahead** (queue 633, track D, D6; 2026-12-08). Built on the branch `mlir2-row` for the main session, which lands it on
main after the milestone gate, splices the fragment and measures the budget. Nothing here is on main, nothing is spliced, and no
record outside MLIR's is re-recorded. The plan is doc/mlir/MLIR-SURVEY.md §12.3 (the row), §12.4 (the fragment), §12.5 (the
budget), §13 (MLS2 (a), the user 2026-12-01: `:mlir` enters `cells.edn` and `crops.edn` in one commit) and §14's ML11 line.

The user's decisions of 2026-12-08 (about 17:15 UTC, through the main session): MLIR counts as a crop, with its REAP row and its
crops-score entry, ML11 going ahead write-ahead here; the core (doc/CORE-SURVEY.md, CRS1 (c), CRS2 (b)) borrows MLIR's generic
op/region shape as Clojure data and is probably not identical to it, so MLIR's forms stay faithful to MLIR as ML1's SPEC defines
them, and the row holds nothing that presumes the core.

The user's rulings of 2026-12-08 on the row's two questions (relayed on queue 633's board at 2026-12-08T17:28:44Z): **D633-11
(a)**, read's `:expects-errors` and diag's `:left-to-passes` are n/a, cases the level cannot apply to; **D633-13 (a)**, MLIR's
four `:na` classes stand (print's `:other-tools`, `:pass-pipeline`, `:tool-cli`, the runner's `:asserts`). D7 wrote both into
the classes' `:decided` (§5); `bin/crops-score --judge --strict` names none of MLIR's classes since.

The main session's two conditions, kept:

1. The row's records and readers are the shapes the crops use already. Every source is a `[ID RESULT REASON]` record read by
   `:asm-rows` or `:results` (WebAssembly's, the assembly rows', goi's), no new reader, no new record field (DECISION 633-D9). One
   record needed an adapter, written on MLIR's side as the condition asks: R2's mlir-runner record, a map whose classes name runs by
   `:id-match`, given to `bin/reap` as `test/mlir/runner-reap.edn` by `bin/repr-mlir reap-rows` (DECISION 633-D15). Nothing here
   fixes the MLIR forms' design beyond ML1's SPEC: the row reads the checks' verdicts, never the forms.
2. Each step's measured `:mem-gib` and its machine are in the fragment's comments (§4).

## 1. What was built (write-ahead)

| file | what |
|---|---|
| `test/reap/cells.edn` | `:mlir` ("MLIR") in `:languages` and `:names`, after WebAssembly; its four cells (§2) |
| `test/crops/crops.edn` | the crop `:mlir` (`:steps #"^(mlir\|mliri)-"`, `:branches #"^mac/mlir-"`, eight controls by family), and `:na-rules :mlir` (D625-2 (a)) |
| `test/crops/independence.edn` | `:mlir`'s five stages, each 1 (§3) |
| `test/gate/crops/mlir.edn` | the GT9 fragment, unspliced (§4) |
| `test/mlir/essential-read.txt`, `essential-diag.txt`, `essential-read-controls.txt` | the essential chain's subsets, each fixed by a rule written in its header (§4.2) |
| `bin/lib/repr-mlir/read.bash` | `bin/repr-mlir roundtrip` and `check` take `--controls FILE` (`controls-read.txt`'s format; without it nothing changes) |
| `bin/repr-mlir reap-rows [--check]` (`bin/lib/repr-mlir/reap-rows.bash`, `test/mlir/reap_rows.ae`, `test/mlir/controls-reap-rows.edn`) | the adapter: `test/mlir/runner-reap.edn` (derived, never edited) from R2's record with the class R2's own judge gives each run (DECISION 633-D15); `--check` holds the file to its regeneration and runs its two controls; one line in `bin/repr-mlir`'s dispatch |
| `test/mlir/subsets.edn` | `mliri-aot`'s rotation subset, `:subset-aot`, 108 of 295 files at 9b3c69451 (116 of 293 at N7, 113 of 290 at D6), written by `bin/gate-subsets crops` on a scratch splice (DECISION 633-D14; the `crop-rotations` entry is the landing's, §7) |
| `test/gate/caches.edn` | six rows of the row's, all `:keep`: `.tmp/mlir` (main; the shared source tree, never pruned), `repr-mlir`, `mlir-print-check`, `mlir-oracle`, `mlir-runner`, `mlir-synth`. N10's `.tmp/mliri` and `.tmp/mliri-aot` rows came with 60981d63b; D6's `.tmp/mliri` row was dropped at that merge. |
| `Makefile` | `mlir-essential` (the chain as the gate runs it), `mlir-print` (one file printed back, the one verb without a target), `mlir-bytecode-versions` (the weekly versions 0-5), `mlir-reap-rows` (`CHECK=1`); `make check-makefile` passes |
| `test/mlir/divergences-{read,diag,print,runner}.edn` (D7, branch `mlir2-D-asm`, merged here) | the user's rulings in six classes' `:decided`: `:expects-errors` (read, D's) and `:left-to-passes` (diag, M's: its `:kind` and `:decided` lines only) `:kind :na` by D633-11 (a); print's `:other-tools`, `:pass-pipeline`, `:tool-cli` and the runner's `:asserts`, `:na` already, by D633-13 (a) (§5) |
| S2's AOT level (`test/reap/cells.edn`, `test/crops/crops.edn`, `test/gate/crops/mlir.edn`) | the AOT cell's second source `bin/repr-mlir synth eval --aot` (`test/mlir/synth-aot-results.edn`, S2's), its control rule (`controls-synth-aot.edn`'s `:foreign`), the weekly step `mliri-synth-aot` (DECISION 633-D18) |
| (dropped at L9) `test/mlir/divergences-bytecode-rejected.edn` | the print cell's class for 633-L17's `:rejected` bytecode rows. It sat after L's classes until L9 took `:rejected-by-both` into L's `divergences-bytecode.edn` (DECISION 633-D16); the file and the source's classes vector were dropped on `mlir2-row-3` |
| P4's oracle records beside the print cell (`test/reap/cells.edn`), `test/mlir/divergences-oracle-expected.edn` | `oracle-results.edn` and `oracle-canonical-results.edn` (pinned by `oracle-pin.edn`) as `:role :beside` sources: shown, not counted (DECISION 633-D17 (b)); D's class for their `:expected-error` rows (1,543 each since E1i), after the judges' classes, n/a by the user's ruling 633-D19 (a) of 2026-12-09 |
| `test/reap/matrix.edn`, `test/crops/scores.edn` | MLIR's cells and scores recorded (§6) |

## 2. The cells (write-ahead)

Each source's classes are the ones its own judge reads, and the reader is chosen to give each non-pass the class that judge gives
it. A probe (`.tmp/row/p-cmp.ae`, D6's scratch) classified every non-pass row of the eight records both ways at 546ba85e5:
**0 differences** (read 460, lex 11, diag 984, eval 44, eval-beside 0, AOT 44, print-check 10, bytecode 115 rows).

| cell | source (role) | record | reader | classes |
|---|---|---|---|---|
| read | `bin/repr-mlir roundtrip` (check) | `test/mlir/read-results.edn` | `:asm-rows :class-of :reason` (read_judge: `:ids`, then REASON) | `divergences-read.edn` |
| read | `bin/repr-mlir diag check --verify` (check) | `test/mlir/diag-results.edn` | `:asm-rows :class-of :reason` (diag's `:results` filters are implied by its reasons' prefixes: 0 differences) | `divergences-diag.edn` |
| read | `bin/repr-mlir check`, the lexical level (beside) | `test/mlir/lex-results.edn` | `:asm-rows :class-of :reason` | `divergences-read.edn` |
| eval | `bin/repr-mlir eval` (check) | `test/mlir/eval-results.edn` | `:results` (mliri's class-of: `:ids`, then "RESULT REASON"; no class uses `:id-match`) | `divergences-eval.edn` |
| eval | mliri's parser held to the reader (beside) | `test/mlir/eval-beside.edn` | `:results` | `divergences-eval.edn` |
| eval | `bin/repr-mlir synth eval` (check; DECISION 633-D12) | `test/mlir/synth-results.edn` | `:results` (synth's classify: `:ids`, then "RESULT REASON"); the cell's `:kind-map` takes `:mliri-bug` as `:deferred` | `divergences-synth.edn` |
| eval | `bin/repr-mlir runner check` (check; DECISION 633-D15) | `test/mlir/runner-reap.edn`, derived from `test/mlir/runner-results.edn` by `bin/repr-mlir reap-rows` | `:asm-rows :class-of :result` (each non-pass's class R2's own `class-of` gave it: `:ids`, `:id-match`, then "RESULT REASON") | `divergences-runner.edn` |
| AOT | `bin/repr-mlir synth eval --aot` (check; S2, DECISION 633-D12) | `test/mlir/synth-aot-results.edn` | `:results`, `:same-cases test/mlir/synth-results.edn`; the cell's `:kind-map` takes `:mliri-bug` as `:deferred`, as eval's | `["divergences-synth-aot.edn" "divergences-synth.edn"]`: a program eval does not pass is "as eval", in eval's class by its `:ids` |
| AOT | `bin/repr-mlir eval --aot` (check) | `test/mlir/eval-aot-results.edn` | `:results`, `:same-cases test/mlir/eval-results.edn` (goi's AOT precedent) | `["divergences-eval-aot.edn" "divergences-eval.edn"]`: a run eval does not pass is "as eval", in eval's class by its `:ids` |
| print | `bin/repr-mlir roundtrip`'s print side (check) | `test/mlir/read-results.edn` | `:asm-rows :class-of :reason` | `divergences-read.edn` |
| print | `bin/repr-mlir print-check` (check) | `test/mlir/print-results.edn` | `:results` | `divergences-print.edn` |
| print | `bin/repr-mlir bytecode roundtrip, check` (check) | `test/mlir/bytecode-results.edn` | `:results` (bytecode's classify: `:ids`, then "RESULT REASON"; its `:rejected` rows, which L's judge leaves unclassed, by `:rejected-by-both`, in L's file since L9: DECISION 633-D16) | `divergences-bytecode.edn` |
| print | `bin/repr-mlir oracle judge --canonical`, the by-hand oracle (beside; DECISION 633-D17 (b)) | `test/mlir/oracle-canonical-results.edn` (P4's, pinned by `oracle-pin.edn`) | `:results` | `["divergences-oracle-canonical.edn" "divergences-oracle-expected.edn"]` (the judge's, then D's for `:expected-error`, DECISION 633-D19) |
| print | `bin/repr-mlir oracle judge`, generic (beside; DECISION 633-D17 (b)) | `test/mlir/oracle-results.edn` (P4's) | `:results` | `["divergences-oracle.edn" "divergences-oracle-expected.edn"]` |

The synthetic corpus and the runner joined the eval cell after the coordinator's question (2026-12-08): ML8 names "the synthetic
programs" and ML9 "the test/mlir-runner programs", the survey's eval cell (§2) lists both and MLS10 (a) owes them, and rv64i's and
Python's synthetic programs are counted in their eval cells. The runner has no AOT level (no compiled path for its runs); the
synthetic corpus has one since S2 (`synth-aot-results.edn`, merged with d59b4c229), the AOT cell's second source.

The round trip is in both read and print, as WebAssembly's is: a pass is a section read in mode `:full`, its `.ae` read back,
printed back byte for byte and its generic print read again to the same forms. The bytecode record is the print cell's only
(DECISION 633-D10): every row of it writes bytes.

`bin/reap` at the merged head d6f12a67a (mlir2-1208's 7d8081b9b: M5 and the coordinator's read-results re-record, after E1i
3280daa76 and 9fa837055's import fix; 8a4c9aaa3 before, 60981d63b: E1g, N8 with its digest fix, P4 and E1h at 9b3c69451, then Q5,
P5, N9 and N10; before them cdb8790bd, d59b4c229's M3, E1f, N7, R's runner record, L7, D7's classes, the user's oracle pin, S2 and
Q4; D6 measured at fd6ba1011, d651f058f merged) with this branch's changes (64 of 64 cells checked, none of MLIR's failing; at the landing its 10 problems were the Java rows of
`test/reap/matrix.edn`, stale at the baseline already, §7; on next and `mlir2-row-3` it reports 0), MLIR's row and its sources:

| | read | eval | AOT | print |
|---|---|---|---|---|
| MLIR | 16,541 / 0 / 0 (1,027 n/a, not in the denominator) | 1,228 / 0 / 0 (12 n/a, not in the denominator) | 1,195 / 0 / 0 (10 n/a, not in the denominator) | 17,132 / 0 / 0 (676 n/a, not in the denominator) |

At r10 (mlir2-1208's ce2339b62, the final batch, merged at 4644f3ea5; the figures in the row above): read and print each gain one pass and lose one n/a against r9 (16,540 / 1,028 and 17,131 / 677). IR/invalid.mlir#7, which 633-D27 (a) (the user, 2026-12-09) put in `:empty-entry-block`, passes since M7's item 4 (DECISION 633-M27: an op the verifier rejects is printed generic, as AsmPrinter.cpp's verifyOpAndAdjustFlags does): its print carries the entry block's header and reads back, so the row no longer fails and needs no n/a. This is no new decision; the id left the class (`test/mlir/divergences-read.edn`) and `read-results.edn` records the pass. The r9 figures, and what follows, are the earlier heads'.

At 0e3f040c9 (the row with mlir2-1208's 6f199686f merged: the 4th batch, N13/N14, L12, Q8-1, P9) and the row's 633-D27 (a) (the user, 2026-12-09): the figures above. P9 moved 33 read pass rows: 30 `:expects-errors`, 2 `:rejected-by-mlir` (n/a, 633-D25 (a), the user, 2026-12-09) and IR/invalid.mlir#7, now `:empty-entry-block`, n/a by 633-D27 (a). Eval and AOT hold no by-design or deferred row; print's `:pass-not-simulated` is closed (L12). The earlier head's row, 96f2a8105: read 16,573 / 0 / 0 (995 n/a), eval 1,223 / 4 / 1 (12 n/a), AOT 1,194 / 0 / 1 (10 n/a), print 17,161 / 0 / 3 (644 n/a). The paragraphs and tables below describe the heads before, unless a row says otherwise.

That is the row on `mlir2-row-3` at 96f2a8105 after 633-D20 (a), D21 (a), D23 (a), D24 (a) (the user, 2026-12-09) and 1208's L10-L11, M6, E1k and the rsqrt recorder (read 16,571 / 5 / 0 (992 n/a), eval 1,220 / 7 / 4 (9 n/a), AOT 1,191 / 3 / 4 (7 n/a), print 17,161 / 107 / 3 (537 n/a) before). Before that, on `mlir2-row-3` (next's 60510e7a9, where the row landed, then `mlir2-1208`'s 063184d1c: P6, Q6b, N11 and the
oracle re-record after M5; then 64fe35cc6: Q7's first step, E1j and L9; then fa86498d6: P7 and N12). With 64fe35cc6 and not
fa86498d6: eval 1,219 / 15 / 4 (2 n/a), AOT 1,190 / 11 / 4, print 17,160 / 107 / 4 (537 n/a), read as now. With 063184d1c alone: read 16,569 / 5 / 2 (992 n/a),
print 17,153 / 99 / 19 (537 n/a), eval and AOT as now. At e6f44a606, the head that landed: eval 1,214 / 7 / 16 (2 n/a), AOT 1,185 / 3 / 16, print 17,152 / 99 /
19 (538 n/a), read as now. At 8a4c9aaa3, before M5: read 16,254 / 5 / 122 (1,187 n/a), print 17,153 / 99 / 19 (537 n/a), eval and AOT as now. At cdb8790bd (S2's step): read 16,246 / 5 / 136 (1,181 n/a), eval 1,190 / 7 / 38 (2 n/a), AOT 1,161 / 3 / 38, print 17,158 / 100 /
19 (531 n/a). At fd6ba1011, before the rulings, the M3 and E1f records and N7: read 16,124 / 1,137 / 307, eval 1,072 / 7 / 46, AOT 589 / 3 / 41,
print 17,192 / 555 / 22 (4 n/a). The n/a
counts are D633-11 (a)'s: read's 534 `:expects-errors` (533 before M5, whose NVVM target attribute verifier rejects
`Dialect/LLVMIR/nvvm-target-invalid.mlir#1` at the read; 527 before E1g, which rejects six more sections at the read; 455 before E1f: the reader now rejects 72 invalid sections it read before,
E1f's builtin attribute and type verifiers thrown by the reader) and 458 `:left-to-passes` (654 before M5, 677 before M3), print's 534 `:expects-errors` and print-check's three (four before P6;
D633-13 (a)).

| cell | source | passes, non-passes |
|---|---|---|
| read | `bin/repr-mlir roundtrip` | 9,569 sections pass, 569 not (`:expects-errors` 564, `:empty-entry-block` 2, 9,568 and 570 before r10, `:rejected-by-mlir` 2, `:printer-elides` 1; 9,601 and 537 before P9, 9,599 and 539 before E1j, 9,600 and 538 before M5, 9,606 and 532 at cdb8790bd, 9,678 and 460 at fd6ba1011) |
| read | `bin/repr-mlir diag check --verify` | 6,972 sections pass, 458 not, all classed n/a (6,970 and 460 before M6; 6,654 and 776 before M5, 6,640 and 790 at cdb8790bd, 6,446 and 984 at fd6ba1011) |
| read | the lexical level (beside) | shown, not counted: 9,342 sections pass, 11 not (`:expects-errors`) |
| eval | `bin/repr-mlir eval` | 629 runs pass, 10 not (628 and 11 before N13, 625 and 14 before E1k and the rsqrt recorder, 624 and 15 before N12, 619 and 19 before N11, 601 and 35 at N7, 589 and 44 before) |
| eval | `bin/repr-mlir synth eval` | 566 programs pass, 0 not (since N9; 560 and 6 at S2's 566 programs, 459 of 459 at N7) |
| eval | `bin/repr-mlir runner check` (through `reap-rows`) | 33 runs pass, 2 not (`:asserts`; 29 and 6 before the batch, 27 and 8 before R's re-record) |
| eval | mliri's parser held to the reader (beside) | shown, not counted |
| AOT | `bin/repr-mlir eval --aot` | 629 runs pass, 10 not (628 and 11 before N13, 625 and 14 before E1k and the rsqrt recorder, 624 and 15 before N12, 619 and 19 before N11, 601 and 35 at N7, 589 and 44 before) |
| AOT | `bin/repr-mlir synth eval --aot` | 566 programs pass, 0 not (560 and 6, all "as eval", at S2) |
| print | the round trip's print side | 9,569 sections pass, 569 not (9,568 and 570 before r10, 9,601 and 537 before P9, 9,599 and 539 before E1j, 9,600 and 538 before M5) |
| print | `bin/repr-mlir print-check` | 181 files pass, 3 not (180 and 4 before P7, 179 and 5 before P6, 178 and 6 before P5) |
| print | `bin/repr-mlir oracle judge --bytecode` (beside) | shown, not counted: 16,069 rows pass, 6,500 not, all in the classes of `divergences-oracle-bytecode.edn` and `divergences-oracle-expected.edn`: `:rejected` 6,417 (n/a, 633-D21 (a), the user, 2026-12-09), `:props-below-v5` 73, `:distinct-across-textual-entries` 6, `:unreadable-by-both` 3, `:verifier-after-read-unported` 1 |
| print | `bin/repr-mlir bytecode roundtrip, check` | 7,382 checks pass, 104 not (7,379 and 107 before L12), all n/a (633-D20 (a) (1), (2), (3)), 8 of them `:rejected` (7,374 and 112 before L9, 7,336 and 115 before L7) |
| print | `bin/repr-mlir oracle judge --canonical` (beside) | shown, not counted: 5,983 cases pass, 1,540 not, all `:expected-error`, n/a (633-D19 (a)); 5,981 and 1,542 before P7, 5,980 and 1,543 at E1i, 5,899 and 1,624 at P5 |
| print | `bin/repr-mlir oracle judge` (beside) | shown, not counted: 5,983 cases pass, 1,540 not, all `:expected-error`, n/a; 5,981 and 1,542 before P7, 5,980 and 1,543 at E1i, 5,714 and 1,809 at P5 |

The whole matrix as `bin/reap` printed it (`.tmp/row/r1-reap.log` in the worktree): Clojure, Java, Go, C, C++, Scheme, OCaml, Python,
LLVM, Rust, Haskell, the three assembly rows and WebAssembly as recorded, then MLIR's row above (sixteen rows, 64 cells).
`test/reap/matrix.edn` holds MLIR's four cells as `bin/reap --record` writes them (reap.main's `judge-cell`, `cell-record` and
`matrix-text`, the other cells as recorded: `--record` writes nothing while Java's rows are stale); `bin/reap` finds no difference
in MLIR's cells. N7 is in (eval 293 files, 623 runs, 601 pass, AOT the same, synth 459 of 459; its AOT rows `[ID RESULT REASON
DIGEST OPS COUNTS]`, read by `:results` as they are), and R's runner record re-recorded with it (`test/mlir/runner-reap.edn`
regenerated by `bin/repr-mlir reap-rows`: 35 rows, 29 pass); the cells were re-recorded on it. Since N7 and R's re-record the
classes `:unread-custom`, `:unread-error` (eval), `:mliri-bug`, `:unread` (synth), `:mliri-op` and `:mliri-runtime-function`
(runner) hold no row; they stay, their owners' to retire. Since N9 (60981d63b, merged here at 8a4c9aaa3) `:pin-contradiction` holds no row
either: synth passes 566 of 566 at eval and AOT, and N8's `:pin-print` is retired. The cells were re-recorded on 8a4c9aaa3 (§8).

### 2.1 The classes in the matrix's vocabulary (write-ahead)

Every class of the row's classes files at the merged head (d6f12a67a; 8a4c9aaa3 and cdb8790bd before), with the kind the matrix gives it (`:kind-map {:by-design
:design :mliri-bug :deferred}` in eval and AOT, `{:by-design :design}` in read and print; `:design`, `:deferred`, `:na` and `:budget`
directly). None is pending (`:decided :pending`); every class of the kind `:na` cites the user's ruling with its date (D625-2 (a)):
"D633-11 (a), the user, 2026-12-08" or "D633-13 (a), the user, 2026-12-08" (§5), and beside the print cell "633-D19 (a), the
user, 2026-12-09". Since the user's rulings of 2026-12-09 (§5): "633-N11 (d) n/a, the user, 2026-12-09" (`:pin-rejects`) and
"633-D20 (a) (N), the user, 2026-12-09" (N the ruling's group, 1 to 4: the twelve classes that were by design in the counted cells'
files, now `:na`); the oracle bytecode record's `:rejected` rows are n/a by 633-D21 (a), in its classes file's header (its judge
classes no such row).

| file | cell | by design | deferred | n/a |
|---|---|---|---|---|
| `divergences-read.edn` | read, print | (none since 633-D20 (a)) | `:custom-syntax`, `:custom-cpp`, `:format-engine`, `:custom-directive`, `:canonical-invalid`, `:tier-2-op` (closed by E1j: none of these holds a row) | `:expects-errors` (D633-11 (a)); `:empty-entry-block`, `:printer-elides` (633-D20 (a) (3), by design until then; IR/invalid.mlir#7 was in `:empty-entry-block` at r9, 633-D27 (a), the user, 2026-12-09, and left it at r10: it passes since M7's item 4, 633-M27); `:rejected-by-mlir` (P9's, 633-D25 (a), the user, 2026-12-09) |
| `divergences-diag.edn` | read | (none: `:verifier-self-test` holds no row since M6 and is out of the matrix's record) | `:custom-not-ported`, `:ods-refused`, `:reader-diverges`, `:ods-invariants`, `:op-verifier`, `:not-ported`: no row since M5 (`:not-ported` 79, `:op-verifier` 37, `:ods-refused` 3 and `:reader-diverges` 1 at 8a4c9aaa3), kept as M's | `:left-to-passes` (D633-11 (a)); `:pin-rejects` (M7-fix's: the seven Integration X86/AMX files, eval's class at the diag level, 633-N11 (d), the user, 2026-12-09; tier-2 ids only, no core row) |
| `divergences-eval.edn` | eval, AOT | `:vl-below-svl` (N11's, emptied by N12: VL 512 bits) | `:unread-custom`, `:unread-error`, `:target-intrinsics` (no row since 633-D22 (a)) | `:pin-rejects` (N11's, n/a since N12: 633-N11 (d), the user, 2026-12-09, extending 633-D19 (a)); `:pipeline-representation`, `:transform-not-preserving`, `:undefined-contents` (633-D20 (a) (4), by design until then) |
| `divergences-synth.edn` | eval, AOT | `:pin-contradiction` (S2's, no row) | `:mliri-bug` (kind `:mliri-bug`, mapped), `:unread` | |
| `divergences-synth-aot.edn` | AOT | (none: the AOT rows take eval's classes) | | |
| `divergences-runner.edn` | eval | (none: `:object-file` closed by 633-D26 (a); `:math-approximation`, `:math-expansion` by D-math, MLIRI.md §18) | `:mliri-op`, `:mliri-runtime-function` | `:asserts` (D633-13 (a)) |
| `divergences-eval-aot.edn` | AOT | (none: the AOT rows take eval's classes) | | |
| `divergences-print.edn` | print | (none: `:unverified-ir` closed by P5) | `:bytecode`, `:custom-cpp`, `:custom-directive`, `:format-refusal`, `:op-unknown`, `:dialect-attr-type`, `:defaults`, `:irdl-dynamic` (closed by P7: no row), `:options`, `:byte-tools` | `:pass-pipeline`, `:tool-cli`, `:other-tools` (D633-13 (a)) |
| `divergences-bytecode.edn` | print | (none since 633-D20 (a)) | `:custom-encoding`, `:native-properties`, `:test-dialect-interfaces`, `:run-input-not-read` (L9 closed `:textual-print` and the rest; L12 `:pass-not-simulated`, BYTECODE.md §18.1) | `:invalid-bytecode`, `:rejected-by-both` (since L9, from the row's file, DECISION 633-D16) (633-D20 (a) (1)); `:test-dialect-1.12`, `:unregistered-props-below-v5`, `:native-props-below-v5`, `:distinct-across-textual-entries` (L9) (633-D20 (a) (2)); by design until then |
| out of the matrix: `divergences-translate.edn` | (D12) | `:other-tools` (`:design`; `:cross-section-checks` gone with Q8's whole-output judgment, doc/mlir/TRANSLATE.md) | `:reader`, `:other-dialects`, `:llvm-constructs`, `:dialect-builders` | `:no-check-lines` |
| out of the matrix: `divergences-import.edn` | (D12) | `:cross-section-checks` (`:design`) | `:debug-info`, `:intrinsics`, `:datalayout-parse` | `:asserts`, `:no-checks` |
| out of the matrix: `divergences-filecheck.edn` | | `:python-tool`, `:unmapped-tool-by-design` | | |
| beside the print cell, not counted (DECISION 633-D17 (b)): `divergences-oracle.edn`, `divergences-oracle-canonical.edn` (P's, the by-hand oracle) | print (beside) | `:oracle-timeout` | `:verifier-memoized-maps` (generic), `:default-dialect-foreach` (canonical), `:reader-undeclared-value`, `:inherent-attr-kind`, `:oracle-rejects`, `:reader-rejects`, `:printer-fails` | (`:version-23.1.7`: `:kind :version`, the oracle's own, no row) |
| `divergences-oracle-expected.edn` (the row's, DECISION 633-D19) | print (beside) | | | `:expected-error` (633-D19 (a), the user, 2026-12-09; `:by-design` until then); `:rejected` (633-D21 (a), the user, 2026-12-09: the oracle bytecode record's rows mlir-opt rejects, by both; 6,417 rows, in this file since the row after L11) |
| beside the print cell, not counted since L11 (633-D21 (a), the user, 2026-12-09): `divergences-oracle-bytecode.edn` (by hand; L's record `oracle-bytecode-results.edn`, 22,569 rows: 16,069 pass, 6,500 not) | | `:oracle-timeout`, `:props-below-v5`, `:unreadable-by-both` | `:inherent-attr-of-another-kind` | `:distinct-across-textual-entries` (633-D20 (a) (2)); the record's `:rejected` rows are `divergences-oracle-expected.edn`'s (633-D21 (a)); `:props-below-v5` classes the 73 rows of attributes and properties lost at version 0 (its `:match` reads both the judge's "ID REASON" text and the matrix's "RESULT REASON"); (`:version-23.1.7`) |

## 3. The crop and its independence (write-ahead)

`test/crops/crops.edn`'s `:mlir`: nine control rules, one a family of the cells' `:check` sources, each the family's own negative
control as data: `controls-read.txt`'s `_control/` lines (the round trip, both cells), `controls-diag.edn`'s `:swap` (a section's
emitted diagnostics against another's `expected-*`), `controls-eval.edn`'s `:swap-check` (a program's output against another's
CHECK lines), `controls-synth.edn`'s `:foreign` (a synthetic program's run judged by another's CHECK lines),
`controls-runner.edn`'s `:swap-check` (a runner program's output against another's CHECK lines), `controls-eval-aot.edn`'s
`:m2g-swap`, `controls-synth-aot.edn`'s `:foreign` (a synthetic program's AOT output against another's CHECK lines; its rule before
the eval level's, which its source's name would match too), `controls-print.edn`'s `:foreign-checks`, `controls-bytecode.edn`'s `_control/` entries. The adapter's own controls
(`controls-reap-rows.edn`) are the gate step's, not a family's: it judges nothing.

`test/crops/independence.edn`'s `:mlir`: read, eval, AOT, print and judge each 1, reviewed: no MLIR tool runs at check time (there
is none on the hosts); the inputs are the pinned tarball's sources and tests; mliri's driver and m2g's programs are built by
TamaGo's go (the seed's toolchain); the runner's programs in the llvm dialect go through Arbace's mlir-runner, Q's translation,
llvmi's lowering to C and ci (Arbace's C interpreter); every judge is the input's own. One fact is stated for review: FileCheck's port is itself held
to llvm/test/FileCheck's tests and, there, compared with the VM's lit's record (`test/mlir/lit-ref-filecheck.edn`, made by hand);
that record judges no cell's case, so the judge stage stays 1. Each stage's steps are the fragment's; `bin/crops-score
--strict` cross-checks them against the steps' hosts (`:stage0`, `:go`: no toolchain host).

## 4. The fragment (write-ahead)

`test/gate/crops/mlir.edn` (not spliced): four groups (`:mlir`, `:mliri`, `:mlir-filecheck`, and `:mlir-runner` for the runner's
llvmi and ci), fourteen steps (`mliri-synth-aot` since S2), the crop's list and each check's controls. Every step runs on `:stage0` (and `:go` where mliri's driver
or m2g's programs are built by TamaGo's go), `:never-loads [arbace.j2g]`, pinned by `test/mlir/corpora.edn`; no MLIR tool, no host
toolchain. Each chain's first command is `bin/repr-mlir corpus src`, which extracts the pinned tarball's parts into the main checkout's
`.tmp/mlir/src` only when its stamp differs and otherwise writes nothing (the trees every MLIR check reads; the clean run's too).
`gate.crops check` on a scratch splice with the landing's hand edits (§7): **0 problems**.

### 4.1 Measured (write-ahead)

On the VM, arm64 (aarch64), 8 cores, 62 GB, 2026-12-08 and 12-09, each command once through queue 633's guard (nice 15, GOMEMLIMIT 2500MiB,
the tools' GOMAXPROCS 4 and REPR_MLIR_THREADS 4), `/usr/bin/time -f "%e s %M KB"`, the host shared with the burst's other tracks
(load about 16 on 8 cores: the walls are loaded ones). `:mem-gib` is the peak with at least 10% above it, rounded up to the next
half GiB. The peaks are the processes' (GOMEMLIMIT-bound, about the same on amd64); the walls scale with the cores and the load.

| step | tier, chain | wall (s) | peak (GiB) | `:mem-gib` | head |
|---|---|---:|---:|---:|---|
| `mlir-essential` | essential, `mlir-essential` | 108.8 | 1.88 | 2.5 | 8a4c9aaa3 (60981d63b, N10's shared AOT cache warm; 131.0 s at N7, 140.4 s and 1.97 GiB at da2a5d9a3) |
| `mlir-units` | nightly, `mlir-full` | 51.0 | 1.35 | 1.5 | da2a5d9a3 |
| `mlir-roundtrip` | nightly | 321.7 | 2.31 | 3 | 546ba85e5 (pieces) |
| `mlir-print-check` | nightly | 111.7 | 1.86 | 2.5 | da2a5d9a3 |
| `mlir-bytecode` | nightly | 72.5 | 1.88 | 2.5 | da2a5d9a3 |
| `mliri-check` | nightly | 214.5 | 1.77 | 2 | 6c3f4e8dd (N7; 158.9 s at fd6ba1011) |
| `mliri-aot` | nightly, rotated | 61.6 a night warm (141 files, 255 runs); 48.0 warm and 316.7 cold at N7 (146 files, 280 runs; 147 programs built); whole 173.3 warm, 774.6 cold | 1.68 | 2 | 8a4c9aaa3, peak 1.39 GiB (N10's shared AOT cache); N7 at 6c3f4e8dd, peak 1.48 GiB; 42.1 s warm, 139 files, at fd6ba1011, the peak's; whole at 546ba85e5 |
| `mlir-translate` | nightly | 86.6 | 1.71 | 2 | da2a5d9a3 |
| `mlir-filecheck` | nightly | 13.1 | 0.89 | 1 | 546ba85e5 |
| `mlir-diag` | weekly, `mlir-weekly` | 565.5 | 2.47 | 3 | f22c20f85 (D7; 889.2 s, 2.45 GiB at 546ba85e5, pieces) |
| `mlir-read` | weekly | 289.4 | 2.03 | 2.5 | pieces (verify-ods at da2a5d9a3) |
| `mlir-bytecode-weekly` | weekly | 304.6 | 2.44 | 3 | da2a5d9a3 (one stale record row, §7) |
| `mlir-tables` | weekly | 224.2 | 1.32 | 1.5 | 546ba85e5 (pieces) |
| `mliri-synth-aot` | weekly | 125.1 warm; 1,121.7 cold (570 modules built) | 1.82 | 2.5 | S2's runs (doc/mlir/SYNTH.md): cold at N7's trial merge, warm at 408e09002 |

"pieces": the step's commands measured one by one and summed (each `bin/repr-mlir corpus src` a no-op but the first). The
essential chain is near GTS215's `:chain-s 120` on this loaded VM (108.8 s at 8a4c9aaa3, 131.0 s at N7, 140.4 s before; its pieces apart 127.7 s): the
host's warm passes decide (DECISION 633-D14). At N7 its `eval --aot --essential` and `mliri-aot` exit 1 when the pinned sources are
not at the path the AOT record was made under (§7, step 4): the walls above are complete runs, only their final comparison failed.
N8 fixed that (dfb4c9fd7): at 8a4c9aaa3 both exit 0 against a private `REPR_MLIR_SRC`, with no row differing from the record. That
includes the night's six runtime-verification files and the essential list's six. Since N10, m2g's programs are in one cache per
host, `MAIN/.tmp/mliri-aot/KEY` (`test/gate/caches.edn`: N10's row, `[:size 8 :lru]`). A worktree's run or the gate's builds a
program at most once per key on the host. At 8a4c9aaa3 the night and the essential list built none: 334 and 240 programs were
already cached.

**The budget (§12.5, MLS20 (a): half a crop's share).** With `:crops` 12.5 a share of `:nightly-s` 21600 is at most 1,728 s, half a
share at most 864 s (less the essential and shared parts `bin/gate --costs` subtracts). The nightly chain `mlir-full` measured here
sums to 932.7 s warm at 8a4c9aaa3 (`mliri-check` 214.5 s at N7, m2g's night 61.6 s; 919.1 s at N7 with its 48.0 s night, 857.6 s
at fd6ba1011), over that bound by 69 s, and to
1,187.8 s on a night after a change to m2g, mliri or a module (m2g's night cold: 316.7 s measured), over it; both on a VM loaded
about twice over. GTS222 (a) keeps MLIR "measuring"
until each step has two passes on the host, which then decide. If the host's passes are over, DECISION 633-D14's fallbacks in
order: `mlir-translate` (out of the matrix) and `mlir-units` weekly (137.6 s), then m2g weekly whole with its essential subset
nightly (LLVM IR's `llvmi-aot` precedent). The weekly chain `mlir-weekly` adds 1,508.8 s warm with `mliri-synth-aot`
(2,505.4 s on a week after a change to m2g, mliri or the generator; 1,383.7 s without the step, 1,707.4 s with diag's 889.2 s at
546ba85e5), out of the nightly sums (GD3).

### 4.2 The essential subsets (write-ahead)

Each list is fixed by a rule written in its header, so that the main session (or a later track) can make it again from the
records: no hand-picked section.

| list | rule | size | controls |
|---|---|---|---|
| `test/mlir/essential-read.txt` | per family (`Dialect/X`, `Conversion/X`, else the top directory), the first passing section of each of its first three files, in `read-results.edn`'s order at 546ba85e5 | 103 sections | `test/mlir/essential-read-controls.txt`: three lines of `controls-read.txt` as they are there (a sample's `:full` print against a core section's bytes, a section's attributes made wrong: both must fail; a section against itself: must pass), run by the new `--controls FILE` of `bin/repr-mlir roundtrip` and `check` (DECISION 633-D14) |
| `test/mlir/essential-diag.txt` | per family and corpus (expects, valid), the first passing section of each of its first two files; then every section a control of `controls-diag.edn` names, not yet listed | 68 sections | diag's 9 controls, all (they run on the whole list, whatever `--only` keeps) |
| `test/mlir/eval-aot-essential.txt` (N6's, unchanged) | N6's subset | 80 programs | `controls-eval.edn` at the AOT level and `controls-eval-aot.edn` |
| FileCheck's self-check | whole (13 s) | llvm/test/FileCheck | `controls-filecheck.edn`, 6 |

`bin/repr-mlir roundtrip --controls FILE` (and `check --controls FILE`) is the one change to a tool: the read verbs ran
`controls-read.txt` whole (15 controls, one process each, about 6 s each: about 88 s, most of the chain's budget); `--controls` names
another file of the same format. Its usage lines say so; without it nothing changes.

## 5. DECISIONs (write-ahead)

Each recommends one option; "taken by D" marks what this branch builds, "for the user" what only the user can rule.

**DECISION 633-D9 (the readers; taken by D in D6, the user may revisit).** Each source is read by a reader `test/reap/main.ae`
has, chosen so that the matrix's class of every non-pass is the one its own check's judge gives it. Options: (a) as built: `:asm-rows
:class-of :reason` where the judge matches REASON (the round trip's `read_judge`, diag's), `:results` where it matches "RESULT
REASON" (print-check's, mliri's, bytecode's); the AOT source with eval's classes after its own (the AOT judge's "as eval" rule, by
`:ids`) and `:same-cases` eval's record; (b) an adapter in `bin/lib/repr-mlir` writing every record again in one shape for one
reader (a derived record to keep in step); (c) a reader of MLIR's own in `test/reap/main.ae`. **Recommended: (a)**: nothing new,
the main session's first condition, and the probe's 0 differences over every non-pass row. (b) and (c) only if a later record
leaves the `[ID RESULT REASON]` kind (translation's map record is such a case, DECISION 633-D12).

**DECISION 633-D10 (what the read and print cells read; taken by D in D6, the user may revisit).**
- diag's record: (a) a `:check` source of the read cell (as built): the survey's §1 gives the read cell MLIR's `-verify-diagnostics`
  rule (a section with expected-* lines must be rejected with each at its line and with its text, a valid one read and verified
  with none), and `bin/repr-mlir diag check --verify` is that judge; (b) `:beside` (shown, not counted); (c) out of the matrix.
  **Recommended: (a).**
- verify-ods: (a) out of the matrix (as built): its record is a summary map, not rows; it is K's ODS half, whose verdicts diag
  `--verify` already gives section by section; it stays a gate check of its own (`verify-ods check` in the weekly `mlir-read`); (b) a reader for its map: a new
  reader, against the first condition. **Recommended: (a).**
- the lexical level (`bin/repr-mlir check`): (a) `:beside` in read (as built): the same sections at a sub-level of the round trip;
  (b) counted, as C's token check is: the same sections twice in one cell. **Recommended: (a).**
- bytecode's record: (a) the print cell's only (as built): every row writes bytes (a `.mlirbc` written back, a RUN line's
  `-emit-bytecode`, a section's text written at each version); (b) also read with `:include #"^mlirbc/"` (6 passes, 28 by design: the
  invalid files), the same rows in two cells. **Recommended: (a).**

**DECISION 633-D11 (the rows a level cannot apply to: the round trip's `:expects-errors`, diag's `:left-to-passes`; for the
user).** The round trip's 455 `:expects-errors` rows are sections MLIR rejects on purpose (they carry expected-* lines): no round
trip applies, and diag judges each of them in the same cell (they pass there). diag's 677 `:left-to-passes` rows are pass and
translation sections that read and verify with no diagnostic: their expected diagnostics are a pass's, which the row does not owe
(MLS10). Both are by design today, so they sit in the denominator: the read cell 1,137 by design of 17,568 (91.8%), the print cell
455 of its 555 by design (96.8%). Options: (a) the user rules both n/a (D625-2 (a): an n/a class cites the user's decision with its
date; the precedent is D629-2 (a)'s Scheme `:suite-ill-formed`, cases the level cannot apply to): read 16,124 / (16,124 + 5 + 307) =
98.1%, print 17,192 / (17,192 + 100 + 22) = 99.3%, the `:kind :na` and `:decided "...; n/a: D633-x (a), the user, DATE"` written by
the classes' owners (`divergences-read.edn`: D; `divergences-diag.edn`: M); (b) keep them by design (as built); (c) an adapter that
writes one read-level row a section (diag's verdict for a section with expected-* lines, the round trip's for the others): a derived
record that duplicates two judges. **Recommended: (a)**, the user's to rule; (b) until then.
**Ruled: (a), the user, 2026-12-08 (D633-11 (a); relayed on queue 633's board at 2026-12-08T17:28:44Z).** D7 (branch `mlir2-D-asm`,
93d2968ed) made both classes `:kind :na` with `:decided "...; n/a: D633-11 (a), the user, 2026-12-08 (cases the level cannot apply
to)"`, diag's by its `:kind` and `:decided` lines alone (M's file, announced on the board). At 6a011c14b (92848aa8b's records): read
16,246 / (16,246 + 5 + 136) = 99.1% (1,181 n/a: 527 `:expects-errors`, 455 before E1f, and 654 `:left-to-passes`, 677 before M3),
print 17,120 / (17,120 + 100 + 22) = 99.3% (531 n/a).

**DECISION 633-D12 (the synthetic corpus in eval; translation and import out of the matrix; taken by D in D6, the user may revisit).**
- The synthetic corpus (`test/mlir/synth-results.edn`, track S, ML8 "the synthetic programs"; the survey's eval cell, §2, and
  MLS10 (a)): programs Arbace's generator writes, each judged by CHECK lines the generator computed from the ops' definitions and
  its exit status. (a) counted in the eval cell (as built), as rv64i's synthetic programs (`bin/rv64i synth --run`) and Python's
  synthetic corpus are in their eval cells: reader `:results` as it is, classes `divergences-synth.edn`, whose `:mliri-bug` kind
  (3 programs: mliri's defects the corpus found, named with their cause) the cell's `:kind-map` takes as `:deferred` (C's and
  C++'s `:gap` precedent: work owed, counted against the cell); (b) `:beside` (shown, not counted); (c) out of the matrix, a gate
  step only. **Recommended: (a)**. Its AOT level (S2's `synth-aot-results.edn`, N7's `[ID RESULT REASON DIGEST OPS COUNTS]`
  rows) is the AOT cell's second source since d59b4c229: reader `:results` with `:same-cases "test/mlir/synth-results.edn"`, classes
  `["divergences-synth-aot.edn" "divergences-synth.edn"]`, the cell's `:kind-map` taking `:mliri-bug` as eval's does; where its step
  runs, DECISION 633-D18.
- Translation and import (`test/mlir/translate-results.edn` 359 of 707, `import-results.edn` 373 of 375, ML9): the llvm dialect
  exported to LLVM IR and LLVM IR imported into it, judged by Target/LLVMIR's own CHECK lines: none of MLIR's read, eval, AOT or
  print of MLIR's text. (a) out of the matrix (as built): the nightly step `mlir-translate` with their controls
  (`controls-translate.edn`, `controls-import.edn`), counted in the crop's maturity (its gate steps), in no cell; (b) `:beside` in
  the AOT cell (translation is the first step of MLIR's own AOT path, `mlir-translate | llc`): both records are maps
  `{:sections :files}` whose classes match "RESULT REASON", which no reader reads as their judges do, so an adapter like 633-D15's
  would be needed, and their `:na` classes (`:no-check-lines`; import's `:asserts`, `:no-checks`) would join 633-D13's list; (c) a
  fifth column: not the row's to add. **Recommended: (a).**

**DECISION 633-D13 (`:mlir` in `:na-rules`; for the user).** D625-2 (a) (the user, 2026-12-08) holds every crop's `:na` and
`:budget` classes to a decision of the user's with its date, and `crops.edn` lists every crop in `:na-rules`. MLIR's cells' `:na`
classes cite none: `divergences-print.edn`'s `:other-tools` (2 rows: another tool than mlir-opt) at 546ba85e5, and after P3's merge
also `:pass-pipeline` and `:tool-cli` (DECISION 633-P8), and with the runner's programs in eval (633-D15)
`divergences-runner.edn`'s `:asserts` (2 runs: lit's `REQUIRES: asserts`, a debug build's output; riscv64's `:requires-asserts` is
`:na` by the user's RVS104 (a), 2026-12-07, a ruling for that crop alone). Options: (a) `:mlir` in `:na-rules` (as built) and the user rules them at
the landing (n/a, or another kind); until then `bin/crops-score --judge` names them, one problem each; (b) their owner (P)
re-kinds them `:deferred` or `:design` until a ruling (counted: the print cell about 0.01% to 0.03% lower); (c) `:mlir` out of
`:na-rules`: refused, it bypasses the user's rule. **Recommended: (a)**, with (b) the fallback if the landing cannot wait.
**Ruled: (a), the user, 2026-12-08 (D633-13 (a); relayed on queue 633's board at 2026-12-08T17:28:44Z): the four classes stand n/a.**
D7 (93d2968ed) appended "n/a: D633-13 (a), the user, 2026-12-08" to the `:decided` of print's `:other-tools`, `:pass-pipeline` and
`:tool-cli` and the runner's `:asserts` (their `:kind` was `:na` already). `bin/crops-score --judge --strict` at 6a011c14b names
none of MLIR's classes.

**DECISION 633-D14 (the essential chain and the rotation; taken by D in D6, the user may revisit).** Three parts.
- The essential chain (GTS215: at most `:chain-s` 120 s warm, at most 3 GiB, never heavy): (a) as built: one step,
  `mlir-essential`, of the cells' small subsets with their controls (the round trip's read and print, diag's read, FileCheck's
  self-check, m2g's AOT), measured 140.4 s at the merged head (its pieces apart 127.7 s), peak 1.97 GiB; the full lists' controls replaced by a subset through the new `--controls FILE` of
  the read verbs (the whole `controls-read.txt` is 15 processes, about 90 s); (b) the survey's sketch (§12.4: ODS's core check, the
  lexical level, mliri and m2g subsets): `ods check` alone is about 3 minutes, over the chain's budget. **Recommended: (a).**
- The tiers: (a) as built: the nightly (`:phase :full`, chain `mlir-full`) runs the cells' checks whole (the round trip with the
  attributes and AffineExpr, print-check, the bytecode level, mliri, m2g rotated) and FileCheck's self-check and the translation;
  the weekly (`:phase :weekly`, chain `mlir-weekly`, GD3: out of the nightly sums, the clean run's whole) the diagnostic verifier
  over the whole tier (882 s; its subset nightly in `mlir-essential`), the lexical level with the verifier census and scan and ODS's
  verifier checks, and the generated tables regenerated byte for byte (ODS, the directives, the linalg tables, the predicates); (b)
  everything nightly: 2,565 s measured (m2g rotated), about 3 times half a share (§4.1); (c) diag rotated nightly as well (GT8.4,
  a seventh a night): its record is per section and `--only` exists, but it needs a second rotation entry and the diag subset
  already runs nightly. **Recommended: (a)**; (c) if the weekly gap proves too long.
- m2g's rotation (asked by the coordinator; the survey's §12.4 sketch "`:rotate` a seventh nightly"): measured whole 774.6 s
  cold (287 of 290 programs built by TamaGo's go, 623 s of builds) and 173.3 s warm (every program cached by key in
  `.tmp/mliri/aot`): a change to m2g, mliri or a program's module makes a night cold. (a) as built: `mliri-aot`'s part `programs`
  rotates (GT8.4, GDS31 (a)'s crop rotations: `--only {list}` over `test/mlir/eval-aot-results.edn`'s files, the subset
  `test/mlir/subsets.edn`'s `:subset-aot` with the controls' 47 subject files, the non-passes and `eval-aot-essential.txt`'s 82
  files kept (80 before N7), the rest in seven slices; `--weekly` and the clean run whole), which needs one entry in `test/gate/subsets.ae`'s
  `crop-rotations`, the landing's with the splice (gate.subsets' `step-parts` throws on a rotation whose step is not in the table,
  so the entry cannot wait on this branch; its text in §7), `test/mlir/subsets.edn` made by it on a scratch splice here (a night at
  N7: 116 + 30 of 293 files, the largest slice, 48.0 s warm, 316.7 s cold; 113 + 26 of 290, 42.1 s warm, at D6); (b)
  whole every night (no tooling; a cold night costs about 13 minutes, the half share's whole nightly); (c) weekly whole, the nightly
  AOT the essential subset alone (LLVM IR's `llvmi-aot` precedent, GDS4 (a)). **Recommended: (a)**, (c) if the rotation's
  entry is not wanted.

**DECISION 633-D15 (the mlir-runner programs in eval, through an adapter; taken by D in D6, the user may revisit).** R2's record
`test/mlir/runner-results.edn` (ML9 "the 23 test/mlir-runner programs on llvmi"; the survey's eval cell, §2, and MLS10 (a) name
them) is a map `{:runs [[ID RESULT REASON PATH] ...] :files [...]}` and its classes name two runs by `:id-match` and the rest by
`:match` on "RESULT REASON". No reader takes both: `:results` reads a vector and its classify knows `:ids`, `:tests` and `:match`
but not `:id-match`; `:asm-rows` takes a map's rows (`:rows-key`) but matches REASON alone. (a) as built: an adapter on MLIR's side
(the main session's condition 1), `bin/repr-mlir reap-rows` (`bin/lib/repr-mlir/reap-rows.bash`, `test/mlir/reap_rows.ae`), writes
`test/mlir/runner-reap.edn` from the record's `:runs`, each non-pass with the class R2's own judge gives it (its `class-of`, loaded
from `test/mlir/runner_check.ae`, not copied; `:unclassified` when none does, which bin/reap fails on), the `:asm-rows :class-of
:result` shape of the x86i and object judges' records; R2's record and classes stay as R2 writes them; `reap-rows --check` in the
nightly `mliri-check` requires the file equal to its regeneration and its two controls (`test/mlir/controls-reap-rows.edn`: a class
removed must give `:unclassified`, a run changed must differ) caught; the cost, a derived record to regenerate after the runner's
`--record` (one command; the check catches a forgotten one); (b) two generic changes to `test/reap/main.ae`: `:results` taking
`:rows-key`, and its classify honouring `:id-match` as `asm-class :arm64` does (no derived file; a reader change every crop's
`:results` sources then run through); (c) R2's two `:id-match` classes rewritten with `:ids` (the same four ids) and only `:rows-key`
added to `:results` (one reader change, a change to R2's classes); (d) the runner out of the matrix, a gate step only. **Recommended:
(a)** for the landing, as the condition asks; (b) when the matrix's readers are next revised, which retires the adapter. The runner
has no AOT level (no compiled path for the llvm dialect's runs yet): the AOT cell does not take it.

**DECISION 633-D16 (633-L17's `:rejected` bytecode rows in the print cell; taken by D in D7, the user may revisit; (b) since L9).** At
the coordinator's preference, L9 took `:rejected-by-both` into L's `divergences-bytecode.edn` (64fe35cc6). `mlir2-row-3` dropped
the row's file and the classes vector, and the 8 rows are classed as before. Since L7
(633-L17) the bytecode record writes a text that uses an undefined value as `:rejected`: mlir-opt rejects it and the writer refuses
it, no bytes exist on either side, and L's judge classes no such row. 8 rows at a734cb112: `samples/read-samples.mlir#9` unversioned
and at versions 0-5, and core-tier `IR/print-unsafe-null-operand.mlir#0`. `bin/reap`'s `:results` reader takes every row that is
not `:pass` as a case in a class, so the 8 failed the print cell ("in no class"). Options: (a) as built: a class of the row's own,
`:rejected-by-both` (`:by-design`, matching "rejected mlir-opt rejects the text: "), in `test/mlir/divergences-bytecode-rejected.edn`,
read after L's classes (the source's `:classes` a vector, the AOT source's shape); L's file and judge stay as 633-L17 left them;
(b) the same class in L's `divergences-bytecode.edn`: the class 633-L17 dropped, back in L's file for the matrix alone; (c)
`test/reap/main.ae`'s `:results` reader skipping `:rejected` rows as no case: a reader change that every crop's `:results` sources
run through (Python's `:rejected` files are judged by their own verdicts instead, a different case); (d) `:kind :na`: these are
cases the level cannot apply to, D633-11 (a)'s kind, but D625-2 (a) holds an n/a class to a decision of the user's with its date.
**Recommended: (a)** now, and (d) for the user to rule. By design, the 8 count against the print cell's completeness (99.3%; 99.4%
were they n/a) but not against what is meant to pass. The coordinator prefers (b) (2026-12-08, after 98c44d582): L takes
`:rejected-by-both` into `divergences-bytecode.edn` with L9's re-record of that record, then this branch drops its file and the
vector; until L's next head, (a) stays. **Option (d) ruled by the user, 2026-12-09: 633-D20 (a) (1) (below), the class `:kind
:na` in L's file.**

**DECISION 633-D18 (where `synth eval --aot` runs; taken by D in D7, the user may revisit).** S2's AOT level builds a Go program for
each of the 566 synthetic programs (`.tmp/mliri/aot-synth/progs`, kept by key): S2 measured 125.1 s with every module kept and
1,121.7 s when every module is built again, which a change to m2g, mliri or the generator causes (doc/mlir/SYNTH.md, "The AOT
level"). The nightly chain is already at 919.1 s warm against half a share's 864 s (§4.1). Options: (a) as built: a weekly step
`mliri-synth-aot` at the end of `mlir-weekly` (`:needs [mlir-tables]`; the clean run's whole), `bin/repr-mlir corpus src && bin/repr-mlir
synth eval --aot`, its controls `controls-synth-aot.edn`, `:mem-gib 2.5` (S2's peak 1.82 GiB); (b) in `mliri-aot`'s nightly command
(`... eval --aot {only} && bin/repr-mlir synth eval --aot`, the rotation's list kept on eval's): +125.1 s a warm night, +1,121.7 s a
cold one; (c) a second rotated part of `mliri-aot` over `synth-aot-results.edn`'s programs (a seventh a night with a subset, about
18 s warm): a second `crop-rotations` entry and subset key. **Recommended: (a)**; (c) if a week's gap proves too long.

**DECISION 633-D17 (the oracle's records and the row; a recommendation for the landing, asked by the coordinator, nothing
built).** The by-hand oracle (doc/mlir/ORACLE.md, track G; the user's run pinned by `test/mlir/oracle-pin.edn`: Homebrew's mlir-opt
23.1.7 on the Mac, bundle v2, 7,523 cases, started 2026-12-08T18:01:35Z) gives three records, which P4 (generic, canonical) and L
(bytecode) are judging: the generic print against mlir-opt's `g.out`, the canonical print (ML7's asmprinter) against mlir-opt's
`c.out` byte for byte (DECISION 633-P7), and the writer's bytes against mlir-opt's at three versions. None is a source of the row
today. The canonical judge is the one the row lacks most: MLIR itself judging the canonical printer over the core tier, where the
print cell's own verdicts reach the canonical print only through print-check's 184 parse-and-print files' CHECK lines (the round
trip and the bytecode level judge Arbace against itself). Against counting it stands the user's ruling of 2026-11-07
(doc/CROPS-SCORE.md, "Decided"): a test's own verdict is the judge wherever the test has one, "the toolchain's records move to the
oracle tier, checked by hand at a tag", and a case whose only reference is a toolchain's recorded output scores 0.5 in the judge
stage. Options:
- (a) none in the row (as built): the three stay the oracle tier's, `bin/repr-mlir oracle judge` by hand at a tag (ORACLE.md, "What
  is left"); the cells judged by their own verdicts alone, independence 1.
- (b) each `:beside` its cell once its judged record is committed under `test/mlir/`: the canonical and the generic beside the
  print cell's sources, the bytecode one beside the bytecode source, with their classes (`divergences-oracle{,-canonical,
  -bytecode}.edn`): `bin/reap` shows MLIR's verdicts next to the counted ones, nothing is counted, no score moves; the record
  changes only at the user's runs, and the oracle tier's `oracle judge` (seconds, no mlir-opt) shows its drift. The judge stage's
  facts name the counted sources' judges, so independence stays 1 (for the main session to confirm with `crops-score --strict`'s
  cross-check once the step exists).
- (c) the canonical record a `:check` source of the print cell: its cases are recorded-reference cases, M in the judge stage's
  case-weighted mean (the user's mixed-stage rule of 2026-11-07, `0.5 + 0.5 N / (N + M)`): with the four cells' 35,428 counted
  cases at 78cc6a003 (N) and up to 7,523 recorded (M), the judge stage about 0.91 and independence about 98.2%; with it the version
  gap (23.1.7 against the pin 23.1.5, class `:version-23.1.7`) and a cell no gate step can re-record: every printer change leaves
  it stale until the user's next run.

**Recommended: (b), the canonical record first** (the generic and bytecode ones with it), when P4 and L commit the judged records;
(a) until then. Not (c): it lowers independence for evidence (b) shows as well, and the cell would go stale between the user's
runs.

**Wired as (b) at 9b3c69451 (write-ahead; the coordinator's word, 2026-12-08).** P4's records are in the tree
(`test/mlir/oracle-results.edn`, `oracle-canonical-results.edn`, pinned by `oracle-pin.edn`): both are `:role :beside` sources
of the print cell in `test/reap/cells.edn`, after its counted ones, each with its judge's classes and D's
`test/mlir/divergences-oracle-expected.edn` after them (DECISION 633-D19). The print cell's counts did not move (17,152 / 100 /
19, 537 n/a, at 9b3c69451). The pin's facts argue for beside, not against it: mlir-opt 23.1.7 against the pinned 23.1.5 sources, the user's
Mac as the host, a record no gate step makes again. The bytecode oracle's record is not in the tree yet; it goes beside the
bytecode source the same way when L commits it.

**DECISION 633-D19 (the oracle records' `:expected-error` rows), decided (a) by the user, 2026-12-09.** The judges
(`arbace.mlir.oracle`, `oracle-canonical`) give no verdict on `:pass`, `:not-read` and `:expected-error` rows, and they classify
none of them. `bin/reap`'s `:results` reader needs a class for every row that is not `:pass`, so the `:expected-error` rows are
classed in D's file, `test/mlir/divergences-oracle-expected.edn`. These are sections with expected-error directives that the
user's mlir-opt rejects, as they expect: 1,621 per record at P4, 1,620 at P5, 1,543 at E1i (3280daa76).
- The class was `:by-design` at first, as 633-D16 classes bytecode's `:rejected-by-both`.
- These sections are the read level's `:expects-errors`, which D633-11 (a) ruled n/a.
- The user's ruling, 633-D19 (a) (2026-12-09, relayed by the main session, recorded in next's journal), extends D633-11 (a) to
  them. The class is now `:kind :na`, citing "633-D19 (a), the user, 2026-12-09" as D625-2 (a) asks.
- Nothing counted moves: the sources are beside the print cell, not counted.
- The records have no `:not-read` row at P4, P5 or E1i; such a row would need a class there too.

**The oracle judges' record gap (the coordinator, 2026-12-08).** Before P5, the plain `bin/repr-mlir oracle judge` and `oracle
judge --canonical` did not compare their output with their records. As a result, six of E1g's rows (the sections E1g rejects at
the read) passed against stale records. Both records were made again at ce2a145dd (generic 5,331 pass, 571 fail, 1,621
expected-error; canonical 5,823 / 79 / 1,621). P5 (mlir2-P-print's head f4e8d4d25, in `mlir2-1208` since 60981d63b and merged
here) makes the plain runs hold their record byte for byte, with a control. Its records are generic 5,714 pass, 189 fail,
1,620 expected-error and canonical 5,899 / 4 / 1,620. Since E1i (3280daa76) both judges have 0 fail: 5,980 pass and 1,543
expected-error each. D's `:expected-error` class, n/a since 633-D19 (a), covers them.

**DECISIONs 633-D20 and 633-D21 (the row's by-design rows and the bytecode oracle record's `:rejected` rows), decided (a) by the
user, 2026-12-09** (asked by the main session after its estimate of MLIR's completion: 133 rows left in the denominator at
969b330a3, 122 of them by design; recorded in next's journal, b3dd1d65d). D's review of the by-design rows (the coordinator's item,
under the user's rule that a reader or printer gap is owed work, never by design) found every class MLIR's own behaviour at the pin
but diag's `:verifier-self-test`, a judge gap that M6 closed.
- **633-D20 (a): all four groups n/a**, outside the denominator, as 633-D19 (a) did for `:expected-error`. Each class is `:kind :na`
  with `:decided "...; n/a: 633-D20 (a) (N), the user, 2026-12-09 (...)"`, N its group:
  - (1) the rejected inputs, 33 rows in the print cell: bytecode's `:invalid-bytecode` 25 (test/Bytecode/invalid/'s files,
    malformed on purpose, and versioning/versioned-op-2.2.mlirbc, newer than the test dialect's 2.0) and `:rejected-by-both` 8
    (mlir-opt's parser rejects the section and the writer refuses it: no bytes to compare; 633-D16's option (d));
  - (2) mlir-opt's own losses, 71 rows in the print cell: bytecode's `:native-props-below-v5` 55 and `:unregistered-props-below-v5`
    5 (below kNativePropertiesEncoding mlir-opt loses the property's value as Arbace does), `:distinct-across-textual-entries` 8
    (mlir-opt's reader makes two attributes too; also the bytecode oracle's class of that name, beside no cell), `:test-dialect-1.12`
    3 (MLIR 17's files, whose bytes mlir-opt's own writer does not give back);
  - (3) the printer's own elisions, read's `:empty-entry-block` 2 and `:printer-elides` 1, in the read and print cells
    (`divergences-read.edn`); diag's `:verifier-self-test`, ruled with them, holds no row since M6 judges the file's own `not ... |
    FileCheck` verdict;
  - (4) the test-specific runs, eval's `:pipeline-representation`, `:transform-not-preserving` and `:undefined-contents`, one run each
    in eval and in AOT (the AOT rows "as eval", in eval's classes).
- **633-D21 (a): the bytecode oracle record's `:rejected` rows n/a** (633-D19 (a) extended to L9's
  `test/mlir/oracle-bytecode-results.edn`, mlir-opt 23.1.7's bytecode side: 4,959 rows at L9). Its judge
  (`arbace/mlir/oracle_bytecode.ae`) gives no verdict on `:pass`, `:not-read` and `:rejected` rows and classes none of them, so
  the ruling is written in `test/mlir/divergences-oracle-bytecode.edn`'s header, with no class. The record joins the print cell
  (beside it, as 633-D17 (b) put the other two) only once its 1,458 `:not-read` rows are read, queue 633's L11, so the cell's
  completeness never drops for it.
- Applied on `mlir2-row-3` after next's 8297c190a, alone, before the re-record. The row's expected counts after the re-record at the
  batch's 1208 head (the coordinator's): read 16,573 / 0 / 0 (diag's 2 `:verifier-self-test` rows pass with M6), eval 4 by design
  (the runner's `:math-approximation`, `:math-expansion`, `:object-file` 2) and 4 deferred, AOT 0 by design and 4 deferred, print 0
  by design and 3 deferred (`:pass-not-simulated`), the n/a counts up by what moved. Still by design: the runner's
  `:math-approximation` and `:math-expansion` (two passes to port, D's next: not rulings) and `:object-file`, beside no cell the
  bytecode oracle's `:oracle-timeout`, `:props-below-v5` and `:unreadable-by-both`, and out of the matrix translation's, import's
  and FileCheck's.

## 6. Scores (write-ahead)

r10 (2026-12-09, mlir2-1208's ce2339b62 merged, IR/invalid.mlir#7 recorded as a pass): 1.0000 completeness and 1.0000 of what is meant, read 16,541, eval 1,228, AOT 1,195, print 17,132 pass, none by design, deferred or pending; maturity and independence 1.0000. Earlier: `bin/crops-score --crop mlir` on `mlir2-row-3` at 0e3f040c9 plus 633-D27 (a) (r9, 2026-12-09: 1.0000 completeness and 1.0000 of what is meant, every cell with 0 by design, 0 deferred, 0 pending: read 16,540, eval 1,228, AOT 1,195, print 17,131 pass; the table below is that head's). Before, at 96f2a8105 (r8, 2026-12-09: 1208's 074c22a0f merged, with the rulings 633-D20 (a), D21 (a), D23 (a), D24 (a), the user, 2026-12-09: 0.9987 and 0.9995, the table below being the next re-record's). Before, with `mlir2-1208`'s fa86498d6 merged (5065e8e7b: P7 and N12, after 64fe35cc6's Q7
first step, E1j and L9):

| crop | completeness | (without by design) | maturity | independence |
|---|---|---|---|---|
| MLIR | 100.0% | 100.0% | 100.0% | 100.0% |

(1.0000 and 1.0000 at 0e3f040c9 plus D27; 0.9987 and 0.9995 at 96f2a8105; 0.9946 and 0.9983 before the rulings of 2026-12-09 and 1208's L11, M6, E1k. Before P7 and N12, with 64fe35cc6 merged: 0.9914 and 0.9983. Before L9 and E1j, with 063184d1c merged: 0.9912 and 0.9980. The row as landed, e6f44a606: 99.0% / 99.3% /
91.7% / 100.0%. At 8a4c9aaa3, before M5: 98.8% / 99.1%; at cdb8790bd, S2's step: 97.8% / 98.2%; at fd6ba1011, before the
rulings: 94.2% / 96.8% / 91.7% / 100.0%.)

- **Completeness 100.0%** at r10 and at r9 (every cell 100.0%, nothing by design or deferred; the text from here is the heads before). **Before: 99.9%**, the mean of read 100.0%, eval 99.6%, AOT 99.9% and print 100.0% (at 96f2a8105; the figures below are the earlier head's unless the text says 96f2a8105). Without by design it is 100.0% (100.0%, 99.9%, 99.9%, 100.0%; before: 99.8%: 100.0%,
  99.7%, 99.7%, 99.98%).
  - What keeps it short of 100 is the classed non-passes; every one is in a class.
  - **At 96f2a8105:** read 16,573 / 0 / 0 (995 n/a); eval 1,223 / 4 / 1 (12 n/a: by design `:math-approximation`, `:math-expansion` and `:object-file` 2, deferred `:target-intrinsics` (rsqrt)); AOT 1,194 / 0 / 1 (10 n/a); print 17,161 / 0 / 3 (644 n/a; deferred `:pass-not-simulated` 3). The by-design classes of the counted cells' files are n/a since 633-D20 (a) (the user, 2026-12-09); the earlier head's text follows.
  - **Read:** its 992 n/a are outside the denominator: 534 sections MLIR rejects on purpose and 458 whose diagnostics are a pass's
    (D633-11 (a), the user, 2026-12-08). Its 5 by design are `:empty-entry-block` 2, `:printer-elides` 1 and diag's
    `:verifier-self-test` 2 (none at 96f2a8105: n/a by 633-D20 (a), and `:verifier-self-test` leaves the record with M6). It has nothing deferred since E1j closed `:tier-2-op`. Since M5, diag's deferred classes hold no row
    (at 8a4c9aaa3: `:not-ported` 79, `:op-verifier` 37, `:ods-refused` 3 and `:reader-diverges` 1).
  - **Eval:** its 7 by design are eval's own three and the runner's four. Its 9 n/a are N11's `:pin-rejects` 7 (n/a since N12,
    633-N11 (d)) and the runner's `:asserts` 2 (D633-13 (a)). N12's VL of 512 bits emptied `:vl-below-svl` (1 before N12, when
    the 15 by design held it and `:pin-rejects`). Its 4 deferred are `:target-intrinsics`, x86's VRSQRTPS approximation and inline
    assembly: 16 before N11, 32 before N8. The synthetic corpus has none since N9, and the runner has none since R's re-record.
    AOT's 3, 4 and 7 n/a are the same runs, "as eval".
  - **Print:** 17,161 pass. Its 3 deferred are the bytecode level's `:pass-not-simulated` 3 (-canonicalize and
    -test-lazy-loading's materialization); 4 before P7 closed print-check's `:irdl-dynamic` (test-cmath.mlir passes, print-check
    181 of 184), 19 before L9 and E1j. Its 107 by design come from
    the round trip (3), and from the bytecode level: `:native-props-below-v5` 55, `:invalid-bytecode` 25, `:rejected-by-both` 8 (in
    L's file since L9, DECISION 633-D16), L9's `:distinct-across-textual-entries` 8, `:unregistered-props-below-v5` 5 and
    `:test-dialect-1.12` 3. Its 537 n/a are the round trip's 534 `:expects-errors` and print-check's three (D633-13 (a)).
  - **Not counted:** the oracle's two text records, beside the print cell (DECISION 633-D17 (b)): canonical and generic each pass
    5,983 of 7,523, the other 1,540 n/a (633-D19 (a)); 5,981 and 1,542 before P7's re-record (IR/invalid-unregistered.mlir#1
    and #2 now pass). L9's bytecode oracle record (`test/mlir/oracle-bytecode-results.edn`,
    22,569 rows) is not wired; §5, D17.
- **Maturity 100%** since the landing on next (60510e7a9), where the steps are gated: six items at 100% (the four cells recorded,
  every non-pass in a class, 10 of 10 check families with negative controls, the gate steps, the REAP row, records without a host
  path). At e6f44a606 it was 91.7%: the gate steps were in the GT9 fragment only, not spliced, at 50%.
- **Independence 100%**: the five stages each 1, the facts reviewed (§3), cross-checked with the fragment's steps' hosts (`:stage0`,
  `:go`: no toolchain host), 0 refuted, 0 unverified.

`test/crops/scores.edn` holds MLIR's line as `--record` writes it (crops.score's `score-crop` and `score-line`; `--record` writes
nothing while Java's matrix rows are stale). `bin/crops-score --judge --strict` names 2 problems, Java's two stale matrix cells
(the baseline's), and none of MLIR's: its six `:na` classes cite the user's rulings (D633-11 (a), D633-13 (a), §5). At fd6ba1011 it
named 6: those two and the four `:na` classes that awaited D633-13.

## 7. Landing checklist (for the main session; write-ahead)

In order, after the milestone gate, on main with `mlir2-row` merged (through `mlir2-1208`):

1. **The user's rulings**: given, 2026-12-08: D633-11 (a) (`:expects-errors`, `:left-to-passes` n/a) and D633-13 (a) (print's
   `:other-tools`, `:pass-pipeline`, `:tool-cli` and the runner's `:asserts` n/a), written into the classes' `:decided` by D7
   (`mlir2-D-asm`, 93d2968ed, merged here and into `mlir2-1208` by the coordinator); nothing left to rule.
2. **Splice** `test/gate/crops/mlir.edn` into `test/gate/steps.edn` (`gate.crops splice`, as batch 1's fragments: the sections
   `;;@ groups`, `;;@ steps`, `;;@ crops`, `;;@ controls`).
3. **`test/gate/steps.edn`'s hand edits** (the fragment's sections do not reach them):
   - `:budgets`: `:new-crops` gains `:mlir`; `:shares` gains `:mlir 0.5` (§12.5, MLS20: half a share, as LLVM IR's, the assembly
     crops' and WebAssembly's); `:crops 12.0` becomes `12.5` (gate.crops check: the four and the new crops' weights sum to `:crops`);
     nothing for the chains: `mlir-full` (every step at most 3 GiB, its `:needs` in the chain) qualifies for `:night-concurrent`
     (GTS216 (a)) and is admitted beside the serial night when the earlier chains' peaks leave 3 GiB of `:max-gib 24`.
   - `:crop-paths`: `:mlir ["bin/repr-mlir" "bin/lib/repr-mlir/" "bin/filecheck" "arbace/repr/mlir.ae" "arbace/repr/mlir/"
     "arbace/mlir/" "arbace/filecheck.ae" "arbace/filecheck/" "go/arbace/mliri.ae" "go/arbace/mliri/" "mlir/" "test/mlir/"
     "test/gate/crops/mlir.edn"]` (the crops tier: the essential step runs only when these, its declaration or its environment
     changed).
   - `:crop-pins`: `[:mlir "the llvm-project-23.1.5 tarball (test/mlir/corpora.edn, C++'s pin too)" "bin/repr-mlir corpus check"]`.
   - `:tools`: `"!arbace/repr/mlir.ae" "!arbace/repr/mlir/" "!arbace/mlir/" "!arbace/filecheck.ae" "!arbace/filecheck/"`, as the
     other crops' namespaces (GDS8 (a)): they are in `bin/lib/version.bash`'s `arbace_crop_paths` already, but not out of `:tools`,
     so that without this edit every MLIR commit would rerun every step on stage 0 that declares `:tools`.
   - `test/gate/subsets.ae`'s `crop-rotations` (not a steps.edn edit; kept out of this branch because `gate.subsets`' `step-parts`
     throws on a rotation whose step is not in the table, so the entry would break `bin/gate-subsets` until the splice), after the
     `haskell-lib-stg` entry, exactly:
     ```
        ;; ML11 (doc/mlir/ROW.md, DECISION 633-D14): mliri-aot's programs (test/gate/crops/mlir.edn), ids the record's files (its
        ;; rows FILE#LINE, and FILE for a file of no run), the AOT essential programs kept
        {:step "mliri-aot" :nonpass #"^\s*\[\"([^\"#]+)(#[^\"]*)?\" :(?!pass\b)" :keep ["test/mlir/eval-aot-essential.txt"]
         :area (first-of "/" 3)}
     ```
     then `bin/gate-subsets crops --check` (test/mlir/subsets.edn as committed here, made by that entry on a scratch splice; a moved
     `eval-aot-results.edn` makes it again with `bin/gate-subsets crops`).
   - the `reap` step's `:inputs`: `"test/mlir/*.edn"` (its records and classes; WebAssembly's and the assembly rows' records are
     not there either: `test/wasm/` and `test/asm/` might join in the same edit); its `:summary` regex may add `MLIR`.
4. **Records that moved under the row** (their owners', not D6's): the bytecode record's version-5 row
   `text-v5/bytecode-tests/Dialect/Ptr/ops.mlir#0` passes since D5's merge where `test/mlir/bytecode-results.edn` says `:fail`
   (`mlir-bytecode-weekly` failed on it until L's `bin/repr-mlir bytecode check --version 5 ... --record`: done by L7, 802847f81,
   in `mlir2-1208` since c80d119b1 and here since 78cc6a003, the print cell's bytecode source re-recorded with 633-L17's `:rejected`
   rows, DECISION 633-D16). **N7's AOT record holds the sources' absolute path** (found by D, 2026-12-08, on the board at
   18:19:20Z; N8 fixes it, the coordinator said: every digest with the source root as a fixed token, with a control): `test/mlir/eval-aot-results.edn`'s DIGEST is the run's stdout's SHA-256, and the
   runtime-verification programs (27 rows) print `Location: loc("MAIN/.tmp/mlir/src/llvm-project-23.1.5.src/mlir/test/...":L:C)`;
   the record was made at `/root/arbace-mac`, so on a checkout whose `MAIN/.tmp/mlir/src` is elsewhere (the host's if its path
   differs, the clean run's `.tmp/gate-clean/SHA` always, a private `REPR_MLIR_SRC`) `mliri-aot` fails on those rows and
   `mlir-essential`'s `eval --aot --essential` on 11 (here, with a private tree: 13 of a night's 280 runs, 11 of the essential
   156; `subview-runtime-verification.mlir#11`'s stdout with the private root replaced by `/root/arbace-mac/.tmp/mlir/src` hashes
   to the recorded `bf34d8da4ad1a69c` exactly). The fix: the digest over the stdout with the sources' root replaced by a fixed
   token (or the runs given paths relative to it), then `eval --aot --record`; until then the two steps pass only at that path.
   **Fixed by N8** (633-N8 (h), dfb4c9fd7, in `mlir2-1208` since 9b3c69451, merged here at 860a3df7c): the digest is taken with
   the source root as a fixed token, with a control. Re-measured at 8a4c9aaa3 (60981d63b merged) against the private tree. The
   `mliri-aot` night (141 files, 255 runs) and `mlir-essential` (86 programs, 161 runs) both exit 0, with no row differing from
   the record.
   S2's `test/mlir/synth-aot-results.edn` is in since d59b4c229: MLIR's AOT cell takes it (DECISION 633-D12), its control rule is
   in `crops.edn` and its step is the weekly `mliri-synth-aot` (DECISION 633-D18). L9 (633-D16): L's
   `divergences-bytecode.edn` holds `:rejected-by-both` since 64fe35cc6, and `mlir2-row-3` dropped
   `test/mlir/divergences-bytecode-rejected.edn` and the bytecode source's classes vector.
5. **Re-record** on the landed tree: `bin/reap --record` (`test/reap/matrix.edn`: MLIR's four cells, and whatever moved since) and
   `bin/crops-score --record` (`test/crops/scores.edn`).
6. **Run** (the baseline's own failures, not the row's, at 546ba85e5 and still: `bin/reap`'s and `crops-score --judge`'s Java
   matrix rows (stale at the baseline), `caches-test.bash --coverage`'s `guest-goroot`, `rv64i`, `rv64i-torture`, `claude-md`'s RV9
   lines (`rv64i*` libraries and weekly steps, "fifteen")): `make check-makefile`, `bin/markers-check`, `test/gate/gate-key-crops-test.bash`, `test/gate/caches-test.bash --coverage`,
   `bin/records-check`, `bin/reap`, `bin/crops-score --judge --strict`, `test/docs/claude-md-test.bash`, `gate.crops check` on the
   table (`test/gate/crops-test.bash`), then `bin/gate --plan` (the crops tier: `mlir-essential` deferred unless its paths changed)
   and `bin/gate --costs` (MLIR "measuring" until two passes of each step, GTS222 (a)).
   **The essential step `caches-table` (`test/gate/caches-test.bash --coverage`), a landing note** (the coordinator, 2026-12-09).
   - On `mlir2-1208` it fails on ten names. Seven are MLIR's (`mlir`, `mlir-oracle`, `mlir-print-check`, `mlir-runner`,
     `mlir-synth`, `mliri`, `repr-mlir`), because `mlir2-1208` does not carry this branch's rows. This branch has a row for each
     in `test/gate/caches.edn`, all `:keep`: they are replaced by each run, or keyed by their tool, or (`mlir-oracle`) an
     oracle's packs.
   - `.tmp/mlir` is `:where :main`. It is the shared source tree, `REPR_MLIR_SRC`'s default, and no prune removes it under a
     running track.
   - N10's two rows reach this branch with the next `mlir2-1208` head: the shared `.tmp/mliri-aot`, and the per-checkout
     `.tmp/mliri`, which replaces D6's row at that merge.
   - The other three, `guest-goroot`, `rv64i` and `rv64i-torture`, are not MLIR's. They come with the RISC-V scripts that
     `mlir2-1208`'s base carries (RV8, c69939a10, also on `610-rv64i-arm64` and other branches): `bin/rv64i` (`.tmp/rv64i`),
     `bin/lib/rv64i/guest-goroot.bash` (`.tmp/guest-goroot`) and `bin/rv64i-torture` (`.tmp/rv64i-torture`). Main already holds
     their rows (a8f5ac75c, on the milestone line), the main session confirmed (2026-12-09). `mlir2-1208`'s base predates
     a8f5ac75c, and the landing's merge of main or of next (5fbf2096a) brings the rows in. Nothing for MLIR to add; this branch
     adds none.
7. **CLAUDE.md** (not edited here), the exact text:
   - `fourteen rows, 56 cells since WA2,` becomes `sixteen rows, 64 cells since ML11, 2026-12-DD, doc/mlir/ROW.md; fifteen rows,
     60 cells since RV9, 2026-12-07; fourteen rows, 56 cells since WA2,` (the test wants `sixteen rows, 64 cells since`; RV9's row
     is the baseline's gap, "fifteen" today);
   - the row list `... arm64 assembly and WebAssembly (` gains `, riscv64 assembly` (the baseline's gap) and `and MLIR`;
   - `each of the fourteen crops'` becomes `each of the sixteen crops'`;
   - the crops' script libraries `bin/lib/{...}` gain `repr-mlir,mliri` (with RV9's `rv64i,rv64i-torture`, the baseline's gap), and
     the Go forms `go/arbace/{...}` gain `mliri` (with `rv64i`);
   - the crops tier's list "where their keys agree (`asm-amd64-essential`, ..., `rust-read-essential`" may name `mlir-essential`
     (the test then requires it an essential step with `:essential-when-changed`, which it is);
   - a paragraph for the row, after WebAssembly's, in the crops' style: "MLIR's row since ML11 (doc/mlir/ROW.md, write-ahead;
     doc/mlir/MLIR-SURVEY.md): read `bin/repr-mlir roundtrip` and `diag check --verify` (`test/mlir/{read,diag}-results.edn`, the
     lexical level beside), eval `bin/repr-mlir eval` (mliri), AOT `eval --aot` (m2g), print the round trip's print side,
     `print-check` and the bytecode level, classes `test/mlir/divergences*.edn`, judged by the tests' own verdicts; no MLIR tool;
     its gate steps `test/gate/crops/mlir.edn`'s"; with eval's synthetic corpus (`bin/repr-mlir synth eval`) and runner programs
     (`bin/repr-mlir runner check`, read through `bin/repr-mlir reap-rows`' `test/mlir/runner-reap.edn`), and the steps by name: the
     crops tier's `mlir-essential`; nightly `mlir-units`, `mlir-roundtrip`, `mlir-print-check`, `mlir-bytecode`, `mliri-check`,
     `mliri-aot` (rotated, `test/mlir/subsets.edn`), `mlir-translate`, `mlir-filecheck`; weekly `mlir-diag`, `mlir-read`,
     `mlir-bytecode-weekly`, `mlir-tables`, `mliri-synth-aot` (the test requires every `:phase :weekly` step named: these five fail
     it until named).
   - `test/docs/claude-md-test.bash`'s two count controls move with the text: `s/sixteen rows, 64 cells since/fifteen rows, 60
     cells since/` and `s/each of the sixteen crops'/each of the fifteen crops'/` in place of the fourteen/thirteen lines.
8. **AGENDA and JOURNAL** (not edited here): AGENDA's MLIR line "ML11 the row: landed (doc/mlir/ROW.md), the budget measuring"; a
   JOURNAL entry naming this branch's commits, the decisions taken (633-D9, D10, D12, D14, D15, D16, D18, D19 with the user's (a)), the recommendation 633-D17 (the
   oracle's records; wired as (b) at 9b3c69451, the coordinator's word), the user's rulings (D633-11 (a), D633-13 (a), 2026-12-08), the measured
   table (§4.1) and the landing's re-records.

## 8. Proofs (write-ahead)

**D7 (2026-12-08)**, through the guard, one process at a time, the logs in `.tmp/row/d7*`. First at f22c20f85 (mlir2-1208's
acc1a0752, M3 and E1f, merged into `mlir2-D-asm` and D7's classes committed there, 93d2968ed; that branch merged here), then at
6a011c14b (92848aa8b, acc1a0752 with the M3 and E1f records, merged into `mlir2-D-asm`, b0b11c1bc, and that merged here):

- At f22c20f85, `bin/crops-score --judge --strict` before the re-records (17:32:23Z): 4 problems, Java's two and MLIR's read and
  print matrix cells (judged with the new kinds, recorded without them); after p-matrix and p-scores re-recorded MLIR's cells and
  line (17:33:23Z): 2 problems, Java's two stale cells (the baseline's). `bin/reap` (17:34:06Z): 10 problems, Java's alone.
- At 6a011c14b: `bin/reap` (17:53:14Z) gives `:expects-errors` the round trip's 527 rows (the 72 E1f moved there among them: every
  row whose reason ends in "(the section expects errors)", 527 of `read-results.edn`, none taken by an earlier class); MLIR's cells
  and line re-recorded (p-matrix, p-scores); then `bin/crops-score --judge --strict` (17:53:33Z): **2 problems, Java's two stale
  cells (the baseline's)**, none of MLIR's; `bin/crops-score --crop mlir`: 96.7% / 97.1% / 91.7% / 100.0%, 0 problems; `bin/reap`
  (17:54:15Z): 64 of 64 cells checked, 10 problems, Java's stale rows alone (as at 546ba85e5); MLIR's row as §2 shows.
- The essential subsets (`test/mlir/essential-diag.txt`, 72 lines, and `essential-read.txt`, both fixed at 546ba85e5): every
  section is in 92848aa8b's `diag-results.edn` and `read-results.edn` and passes.
- `mlir-diag` measured again (its inputs moved with M3 and E1f), the step's command against a private extraction
  (`REPR_MLIR_SRC` in the worktree's `.tmp/mlir-src`, from the pinned tarball; the shared `.tmp/mlir/src` not touched): 565.5 s
  (17:34:46Z to 17:44:12Z, load about 15 on 8 cores), peak 2.47 GiB, `:mem-gib` 3 unchanged; exit 0, its 9 controls failing as they
  must; expects 1,933 pass, 133 fail, 3 refused, 654 left; valid 4,707 of 4,707. It also said "112 recorded non-passes pass now
  (--record to keep them)": `diag-results.edn` at acc1a0752 was behind its code by 112 sections; 92848aa8b's records commit (the
  same code) re-recorded it to exactly this run (expects 1,933 / 133 / 3, valid 4,707 / 0), so the measurement stands for
  92848aa8b.

**P7 and N12 (2026-12-09)**, at 5065e8e7b on `mlir2-row-3`. That is `mlir2-1208`'s fa86498d6 merged onto 938a2f49a, to which next
was fast-forwarded. Logs are in `.tmp/row/r5*`.
- `bin/reap` before the re-record, the moves expected:
  - eval 1,219 / 15 / 4 (2 n/a) -> 1,220 / 7 / 4 (9 n/a) and AOT 1,190 / 11 / 4 -> 1,191 / 3 / 4 (7 n/a). eval and eval --aot
    pass 625 runs and not 14. N12 runs at VL 512 bits (633-N9 (b)): `:vl-below-svl` is emptied (load-store-128-bit-tile.mlir
    passes), and `:pin-rejects` 7 is `:na`, its `:decided` citing 633-N11 (d).
  - print 17,160 / 107 / 4 -> 17,161 / 107 / 3 (537 n/a): P7's test-cmath.mlir passes (print-check 181 of 184) and
    `:irdl-dynamic` is closed.
  - read did not move.
  - The beside oracle records: 5,983 pass and 1,540 n/a each (P7's re-record).
- MLIR's matrix cells and scores line were re-recorded: 0.9946 / 0.9983 / 1.0000 / 1.0000.
- `bin/gate-subsets crops --check` found `test/mlir/subsets.edn` stale, because `:vl-below-svl`'s file left the classed set.
  `bin/gate-subsets crops` wrote it again: 103 of 296 (always 47, classed 14, essential 86). The other crops' subsets files were
  put back; after it only llvm's, c's and scheme's differ, as on next.
- `bin/reap`: 64 of 64 cells, 0 problems. `crops-score --judge --strict`: 0 problems. crops-mlir: 0 problems. records, markers and
  `gate-key-crops-test` are ok.
- gate_key: `env -u ARBACE_HOST_EXE bin/arbace-go --gate-key` gives 7ba746101d6c14baf18889d12de501405920da966399d31cacf3aff7fddbfc90,
  as at 938a2f49a: unchanged. The changes outside the crop paths are `LICENSE.md` and test/ and doc/ files.

**L9, E1j and Q7's first step (2026-12-09)**, at adea35ab9 on `mlir2-row-3`. That is `mlir2-1208`'s 64fe35cc6 merged onto
eaf523183, to which next was fast-forwarded. Logs are in `.tmp/row/r4*`.
- `test/mlir/divergences-bytecode-rejected.edn` and the bytecode source's classes vector in `test/reap/cells.edn` are dropped: L9
  took `:rejected-by-both` into `divergences-bytecode.edn` (DECISION 633-D16).
- `bin/reap` before the re-record:
  - read went from 16,569 / 5 / 2 to 16,571 / 5 / 0 (992 n/a), as expected: E1j closes `:tier-2-op`.
  - print went from 17,153 / 99 / 19 to 17,160 / 107 / 4 (537 n/a):
    - the round trip gains E1j's 2 (9,601 pass, 537 not);
    - the bytecode check passes 7,379 and 107 not (7,374 and 112);
    - `:pass-not-simulated` goes from 16 to 3, and L9's `:distinct-across-textual-entries` (8, by design) is new.
  - eval and AOT did not move.
- MLIR's matrix cells and scores line were re-recorded: 0.9914 / 0.9983 / 1.0000 / 1.0000.
- `bin/reap`: 64 of 64 cells, 0 problems. `crops-score --judge --strict`: 0 problems. crops-mlir: 0 problems. records, markers and
  `gate-key-crops-test` are ok.
- `bin/gate-subsets crops --check`: `test/mlir/subsets.edn` is current. Only llvm's, c's and scheme's files differ, as on next.
- gate_key: `env -u ARBACE_HOST_EXE bin/arbace-go --gate-key` gives 7ba746101d6c14baf18889d12de501405920da966399d31cacf3aff7fddbfc90
  here and at next's eaf523183 (computed in a temporary detached worktree, removed after): unchanged. The changes outside the crop
  paths are `LICENSE.md` and test/ and doc/ files.
- L9's bytecode oracle record (`test/mlir/oracle-bytecode-results.edn`: 16,066 pass, 86 fail, 1,458 `:not-read`, 4,959
  `:rejected`) is not wired beside the bytecode source yet. `:not-read` and `:rejected` would need classes, as 633-D19 did for
  the text records; that is the coordinator's call.

**`mlir2-row-3` (2026-12-09)**, created from next's 60510e7a9 (the row landed: bd8258eb7 and `mlir2-row-2` e6f44a606), with
`mlir2-1208`'s 063184d1c merged as a fast-forward (next merged into it, then P6, Q6b, N11 and the oracle re-record after M5). Logs
are in `.tmp/row/r3*`.
- `bin/reap` on the merge, before the re-record:
  - eval 1,214 / 7 / 16 -> 1,219 / 15 / 4 (2 n/a) and AOT 1,185 / 3 / 16 -> 1,190 / 11 / 4. eval and eval --aot pass 624 runs
    and not 15. N11 adds `:pin-rejects` 7 and `:vl-below-svl` 1, by design until N12; `:target-intrinsics` goes from 16 to 4.
  - print 17,152 / 99 / 19 (538 n/a) -> 17,153 / 99 / 19 (537 n/a): P6's print-check passes 180 of 184, and its `:other-tools`
    holds 1.
  - read did not move.
  - The beside oracle records: 5,981 pass and 1,542 n/a each.
- `bin/gate-subsets crops --check` found `test/mlir/subsets.edn` stale, because the record has 296 files now. `bin/gate-subsets
  crops` wrote it again: 104 of 296 (always 47, classed 15, essential 86). The other crops' subsets files, which also differ on
  next, were put back.
- MLIR's matrix cells and scores line were re-recorded: 0.9912 / 0.9980 / 1.0000 / 1.0000.
- `bin/reap`: 64 of 64 cells, 0 problems. `crops-score --judge --strict`: 0 problems. crops-mlir: 0 problems. records, markers and
  `gate-key-crops-test` are ok.
- No change is outside MLIR's crop paths but `LICENSE.md`, `doc/` and `test/`, none of them in `gate_key` (`bin/arbace-go`'s
  `gate_key` hashes the embedded sources, `go overlay jdk x509roots bin/lib test/java-fixtures tamago/goroot tools/godump`, less
  the crops' paths). next's gate_key does not move.

**M5 (2026-12-09)**, at d6f12a67a: the merge of `mlir2-1208`'s 7d8081b9b, which carries M5 and the coordinator's read-results
re-record, in which `nvvm-target-invalid.mlir#1` is rejected at the read, expecting errors. Logs are in `.tmp/row/n12*`.
- `bin/reap` on the merge, before the re-record: read went from 16,254 / 5 / 122 (1,187 n/a) to 16,569 / 5 / 2 (992 n/a), as E1's
  judge expected (about 16,570 / 5 / 2). Print went from 17,153 / 99 / 19 (537 n/a) to 17,152 / 99 / 19 (538 n/a), the same
  section n/a there. Eval and AOT did not move.
  - diag: 6,970 sections pass and 460 do not (6,654 and 776 before). Its deferred classes `:not-ported`, `:op-verifier`,
    `:ods-refused` and `:reader-diverges` hold 0, and `:left-to-passes` holds 458 (654 before).
  - The round trip: 9,599 pass and 539 do not.
- MLIR's matrix cells and scores line were re-recorded: 0.9896 / 0.9931 / 0.9167 / 1.0000.
- `bin/reap` reports 10 problems and `crops-score --judge --strict` 2, all Java's. crops-mlir reports 0, and records and markers
  are ok.
- The intermediate merge 321789d57 (9fa837055: Q6's translate and the coordinator's import fix) moved no cell. Its checks were
  `bin/reap` 10 problems and crops-score 2, all Java's.

**633-D19 (a) and E1i (2026-12-09)**, at the merge of `mlir2-1208`'s 3280daa76. That head carries E1i, under which both text
judges have 0 fail, and the beside records changed. Logs are in `.tmp/row/n10*`.
- `divergences-oracle-expected.edn`'s class is now `:kind :na`, citing "633-D19 (a), the user, 2026-12-09". crops-score's
  D625-2 (a) pattern finds the citation.
- MLIR's matrix cells and scores line were re-recorded. The row line did not move: 16,254 / 5 / 122 (1,187 n/a), 1,214 / 7 / 16
  (2 n/a), 1,185 / 3 / 16, 17,153 / 99 / 19 (537 n/a), and 0.9878 / 0.9913 / 0.9167 / 1.0000.
- Only the two beside lines in `test/reap/matrix.edn` changed: from 5,899 / 1,624 (canonical) and 5,714 / 1,809 (generic) to
  5,980 / 1,543 each, every non-pass `:expected-error` (n/a).
- `bin/reap` reports 10 problems and `crops-score --judge --strict` 2, all Java's. crops-mlir reports 0, and records and markers
  are ok.

**The refresh on 60981d63b (2026-12-09), at 8a4c9aaa3** (mlir2-1208's 60981d63b merged: Q5, P5 f4e8d4d25, N9, N10 on
9b3c69451). Logs are in `.tmp/row/n9*`; every run went through the guard, one process at a time.
- **The merge:** no conflict. `test/gate/caches.edn` then held two `.tmp/mliri` rows. D6's was dropped and N10's kept, with N10's
  `.tmp/mliri-aot`.
- **Cleanup:** the private `m2-row/.tmp/mliri/aot/progs` (2.5 GB, dead under N10's key) was removed. The runs use N10's shared
  cache `MAIN/.tmp/mliri-aot` and the shared GOCACHE `MAIN/.tmp/cache/gocache`.
- **The subsets:** the batch changed neither `eval-aot-results.edn` nor the universe, so `test/mlir/subsets.edn` (108 of 295) and
  the night list stay.
- **Setup:** `bin/repr-mlir corpus src` on the private tree re-extracted the pin's 61 `:extract` paths, because the list gained
  Q4's `OMPKinds.def` and `Attributes.td`. `eval build` then took 2.1 s, the driver at its key.
- **The night:** `REPR_MLIR_SRC=$PWD/.tmp/mlir-src bin/repr-mlir eval --aot --only .tmp/row/aot-night-n8.txt` ran 141 files,
  255 runs, 249 pass and 6 fail (eval's classes). 0 programs were built and 334 cached. It took 61.6 s, peak 1.39 GiB, exit 0,
  with no "rows differ" line. It includes six runtime-verification files, the rows that differed at N7.
- **`mlir-essential`** (the fragment's command) took 108.8 s, peak 1.88 GiB, exit 0:
  - the round trip 103 of 103 sections, with its three controls;
  - diag `expects` 27/27 and `valid` 41/41, with their controls;
  - FileCheck's self-check ok;
  - `eval --aot --essential` 86 files, 161 runs, 158 pass, 3 fail; 0 built, 240 cached; no row differing.
- **Re-recorded:** MLIR's four cells in `test/reap/matrix.edn` (`.tmp/row/p-matrix.ae`) and MLIR's line in
  `test/crops/scores.edn` (`p-scores.ae`): 0.9878 / 0.9913 / 0.9167 / 1.0000.
- **`bin/reap`:** 64 of 64 cells and 10 problems, all Java's. MLIR's cells are as recorded.
- **`bin/crops-score --judge --strict`:** 2 problems, Java's two. `--crop mlir`: 0 problems, 0 refuted, 0 unverified.
- **The other checks:** `bin/records-check` and `bin/markers-check` ok. `test/gate/caches-test.bash --coverage` fails only on
  `guest-goroot rv64i rv64i-torture`, which main holds (a8f5ac75c, §7 step 6).

**The caches table (2026-12-09), at 607dd380c and the commit after it.** The coordinator found that `caches-table` fails on
`mlir2-1208`. This branch already had the seven MLIR rows (D6's, bc57ce612). Their `:owner` and `:doc` are now sharpened:
- `.tmp/mlir`'s owner is `bin/repr-mlir corpus src`. Its doc says it is never pruned, and that corpus src extracts over the
  tree but never removes from it.
- `repr-mlir` and `mlir-oracle` have their sizes and contents.
- `.tmp/mliri` is left for N10's row.

`test/gate/caches-test.bash --coverage` fails only on `guest-goroot rv64i rv64i-torture`, the RISC-V names (§7 step 6). Without
`--coverage`, the rules on the scratch tree are 18 ok, exit 0. `bin/markers-check`, `make check-makefile`,
`test/gate/gate-key-crops-test.bash` and `bin/records-check` are ok (logs `.tmp/row/n8e-*`).

**9b3c69451's refresh, part one (2026-12-08 and 12-09), at 860a3df7c** (mlir2-1208's 9b3c69451: E1g, N8 with the digest fix
dfb4c9fd7, P4, E1h, merged here). Logs are in `.tmp/row/n8*`; every run went through the guard, one process at a time.
- `bin/reap` with P4's two records beside the print cell (DECISION 633-D17 (b)): before D's class file it reported 3,289
  problems, 2 × 1,621 of them `:expected-error` rows in no class. With `divergences-oracle-expected.edn` (DECISION 633-D19) it
  reported 47: Java's 10 and `test/reap/matrix.edn`'s MLIR lines, which are not re-recorded yet. The print cell's counted
  totals are the same with and without the beside sources (17,152 / 100 / 19, 537 n/a). The beside lines read: canonical
  5,823 cases pass, 79 classed in the judge's classes, 1,621 `expected-error`; generic 5,331 pass, 571 classed, 1,621.
- N8's `:pin-print` (4 synth rows) has `:kind :by-design`, which the eval and AOT cells' `:kind-map` already map.
- `bin/gate-subsets crops` on the scratch splice (`.tmp/row/subsets.sh`, the other crops' files put back): `test/mlir/subsets.edn`
  108 of 295 files (always 47, classed 19, essential 86 overlapping, 19 strata, 36.6%). The night list for the re-measure is
  `.tmp/row/aot-night-n8.txt`: the subset plus slice 5 (sha256 mod 7 over the rest), the largest at 33 files, 141 files in all.
- The private `.tmp/mliri/gocache` (3.2 GB) was removed at the coordinator's question (the disk at 89%, 2026-12-09). The row's
  runs now use the host's shared Go build cache.
- Held (the coordinator, 2026-12-09) until the batch's head (P5, E1i, N9, M5): the `mliri-aot` night and `mlir-essential`
  against the private tree, MLIR's matrix and scores re-recorded, `crops-score --judge --strict`.

**S2's step (2026-12-08), at cdb8790bd** (mlir2-1208's d59b4c229: S2 93c3d2b0e, Q4 and the oracle pack's pin, merged here), the
logs in `.tmp/row/s2*`:

- `bin/reap` (18:46:42Z) with the AOT cell's second source: `synth-aot-results.edn` 560 programs pass, 6 not, all `:mliri-bug` as
  eval (`synth-results.edn` the same 560 and 6), none unclassed; MLIR's cells and line re-recorded (p-matrix, p-scores); then
  `bin/crops-score --judge --strict` (18:47:03Z): **2 problems, Java's two stale cells**; `bin/crops-score --crop mlir`: 97.8% /
  98.2% / 91.7% / 100.0%, 10 of 10 check families with negative controls (`controls-synth-aot.edn` the AOT source's), 0 problems;
  `bin/reap` (18:47:42Z): 64 of 64 cells checked, 10 problems, Java's alone; `bin/records-check`: 0 problems.
- The fragment with `mliri-synth-aot` spliced on a scratch table with the landing's edits (`.tmp/row/splice-check.sh`):
  `gate.crops check`: 0 problems. MLIR's independence facts name the step under AOT and judge (and their evidence lines moved with
  N7 and S2: `aot.bash:136-138`, `:212`, `synth.bash:35`, `:153`, `read.bash:107`); `bin/crops-score --judge --strict` again
  (18:48:37Z): 0 facts refuted, the AOT stage's steps `mlir-essential, mliri-aot, mliri-synth-aot on no toolchain host`, Java's 2.
- `mliri-synth-aot` not run here: S2's measurements of the same command on this VM stand (doc/mlir/SYNTH.md; the brief's one
  guarded process at a time, and a cold run is 18.7 minutes).

**L7's refresh (2026-12-08), at 78cc6a003** (mlir2-1208's a734cb112: c80d119b1, which holds L7 802847f81 and D7, with the user's
oracle pin and a bytecode judge fix; merged here), the logs in `.tmp/row/l7*`:

- `bin/reap` (18:33:35Z) before any change: the bytecode source 7,374 checks pass, 112 not, 8 of them `:rejected` rows in no class
  (`samples/read-samples.mlir#9` at every version, `IR/print-unsafe-null-operand.mlir#0`), and the print cell's recorded numbers
  stale. With `test/mlir/divergences-bytecode-rejected.edn` after L's classes (DECISION 633-D16), `bin/reap` (18:35:47Z): the 8 in
  `:rejected-by-both`, print 17,158 / 100 / 19 (531 n/a), only recorded-against-judged differences left; MLIR's cells and line
  re-recorded (p-matrix, p-scores); then `bin/crops-score --judge --strict` (18:36:07Z): **2 problems, Java's two stale cells**;
  `bin/crops-score --crop mlir`: 97.4% / 97.8% / 91.7% / 100.0%, 0 problems; `bin/reap` (18:36:46Z): 64 of 64 cells checked, 10
  problems, Java's alone; `bin/records-check`: 0 problems.

**N7's refresh (2026-12-08), at 6c3f4e8dd** (mlir2-1208's 408e09002, N7 81b989e46 with R's runner record re-recorded, merged
here), the logs in `.tmp/row/n7*` and `.tmp/row/subsets-n7.log`:

- `bin/repr-mlir reap-rows` wrote `test/mlir/runner-reap.edn` again (35 rows, 29 pass, 0 unclassified: `memref-reshape.mlir#1` and
  `utils.mlir#4` pass now).
- `bin/reap` (18:03:09Z) before the re-records: MLIR's eval and AOT cells judged 1,089 / 7 / 32 and 601 / 3 / 32 against their
  recorded numbers, Java's 10; after p-matrix and p-scores (18:03:46Z): `bin/crops-score --judge --strict`: **2 problems, Java's
  two stale cells**; `bin/crops-score --crop mlir`: 97.4% / 97.8% / 91.7% / 100.0%, 0 problems; `bin/reap` (18:05:04Z): 64 of
  64 cells checked, 10 problems, Java's alone.
- `bin/gate-subsets crops` on a scratch splice (`.tmp/row/subsets.sh`: the fragment spliced with the landing's edits, the
  `crop-rotations` entry of §7; both put back after, and the LLVM, C and Scheme subsets files it rewrote from their own records
  put back from HEAD): `test/mlir/subsets.edn` 116 of 293 files (always 47, classed 33, essential 82 overlapping, 19 strata).
- Measured against a private extraction (`REPR_MLIR_SRC` in the worktree's `.tmp/mlir-src`): `mliri-check` 214.5 s (18:06:31Z
  to 18:10:06Z), peak 1.77 GiB, exit 0: eval 623 runs, 601 pass; beside 293 of 293; synth gen `--check` byte for byte and synth
  eval 459 of 459; the runner 35 runs, controls 11 of 11; `reap-rows --check` with its 2 controls. `mliri-aot` a night (the subset
  and slice 3, the largest, 146 files, 280 runs, 258 pass): cold 316.7 s (147 programs built after N7's m2g change), warm 48.0 s,
  peak 1.48 GiB, every control failing as it must, exit 1 on 13 rows' digests (the record's path, §7 step 4).
  `mlir-essential` 131.0 s, peak 1.88 GiB: the round trip (103 sections), diag (68), FileCheck's self-check pass, m2g over the 82
  essential programs (156 runs, 151 pass) exit 1 on 11 rows' digests, the same cause.

**D6, at fd6ba1011:**

All on the VM, 2026-12-08, through queue 633's guard, one process at a time, at the merged head (fd6ba1011, mlir2-1208's d651f058f
merged) with this branch's changes, the logs in the worktree's `.tmp/row/` (scratch, not committed):

- `bin/reap` (17:20:05Z): 64 of 64 cells checked, 0 with no check yet, 10 problems, all of them Java's stale rows of
  `test/reap/matrix.edn` (the same 10 at 546ba85e5 before any change here); MLIR's row as §2 shows, no difference from its recorded
  cells. `bin/reap --self-test`: ok.
- `bin/crops-score --crop mlir`: 94.2% / 96.8% / 91.7% / 100.0% (§6). `bin/crops-score --judge --strict` (17:21:18Z): 16 crops, 0
  facts refuted, 0 unverified, 6 problems: Java's two stale cells (the baseline's) and MLIR's four `:na` classes (DECISION 633-D13);
  no difference from `test/crops/scores.edn`.
- `gate.crops check` on a scratch splice of the fragment with the landing's hand edits (`gate.crops splice`, then §7's edits applied
  by a script that requires each to match once): **0 problems**; `test/gate/crops-test.bash`: pass.
- `bin/gate-subsets crops` on that splice (with the landing's `crop-rotations` entry, both put back after): wrote
  `test/mlir/subsets.edn` (113 of 290 files: always 47, classed 36, essential 80 overlapping, 19 strata); the other crops' subsets
  files it rewrote from their own moved records were put back untouched.
- Each step's command once (§4.1), every control failing as it must: the essential chain's (the round trip's 3, diag's 9,
  FileCheck's 6 with 3 positive checks, eval's and m2g's at the AOT level); units' (format, ops E1, E2, P, diag); the round trip's
  (`controls-read.txt`, attrs, affine 4 kinds); print-check 24 of 24; bytecode's `_control/` entries (and every version's); mliri's
  eval controls, synth's, the runner's 11 of 11 and the adapter's 2 of 2; m2g's table controls and eval's at the AOT level;
  translate 35 of 35 and import 21 of 21; FileCheck's; diag's 9; the corpus's, the lexical level's, verify-ods' and the verifiers';
  the tables' (ODS, the directives, the linalg YAML and named ops, the predicates, the bytecode tables, the intrinsics). Every step
  exited 0 but `mlir-bytecode-weekly`, on the one stale record row of §7 (version 5's `Dialect/Ptr/ops.mlir#0` passes, the record
  says `:fail`).
- The adapter: `bin/repr-mlir reap-rows` wrote `test/mlir/runner-reap.edn` (35 rows, 27 pass, 0 unclassified); `--check` passes and
  its two controls are caught; the file with one class changed by hand fails `--check` (exit 1), then put back.
- N7's AOT rows: the AOT cell over a copy of `eval-aot-results.edn` with two trailing fields a row: the same cell, 0 problems.
- `test/gate/gate-key-crops-test.bash`: PASS (no key moves). `bin/markers-check`: ok. `make check-makefile`: ok. `bin/records-check`:
  ok. `test/gate/caches-test.bash --coverage`: every `.tmp` name of MLIR's scripts has its row (`mlir`, `repr-mlir`, `mliri`,
  `mlir-print-check`, `mlir-oracle`, `mlir-runner`, `mlir-synth`); it still fails on the baseline's `guest-goroot`, `rv64i`,
  `rv64i-torture`. `test/docs/claude-md-test.bash`: fails only on CLAUDE.md's text, the lines §7 lists (and the baseline's RV9
  lines).

All on the VM, 2026-12-09 (12:26Z to 12:50Z), through queue 633's guard, one process at a time, at 96f2a8105 (`mlir2-row-3`: next 7e4142785
and `mlir2-1208` 074c22a0f merged, the class files' `:props-below-v5` `:match` fixed at 5d6054e1e), the logs in the worktree's `.tmp/row/`
(r8, scratch, not committed):

- The matrix (`r8-p-matrix.log`): MLIR's four cells re-recorded, read 16,573 / 0 / 0 (995 n/a), eval 1,223 / 4 / 1 (12 n/a), AOT
  1,194 / 0 / 1 (10 n/a), print 17,161 / 0 / 3 (644 n/a); the print cell now holds `bin/repr-mlir oracle judge --bytecode` (16,069
  pass, 6,500 not, in the classes of `divergences-oracle-bytecode.edn` and `divergences-oracle-expected.edn`) beside the sources, not
  counted. A first run (r7, on 0085938f6) wrote nothing: the 73 `:props-below-v5` rows were in no class, as the `:match` was anchored on the
  judge's row id. `[:verifier-self-test 2]` is gone from the diag source's classes.
- The asm row's x86-64 eval source `bin/repr-asm x86i-decode-check` (231 pass, 256 `:encoding-deferred`, from a record that came with
  the merge; 163 and 324 recorded) was re-recorded by the same function on a copy of the cell script (`r8-p-matrix-x86.log`): the cell
  stays 138 / 0 / 0; nothing else of the asm row moved.
- Scores (`r8-p-scores.log`): MLIR 0.9987 completeness, 0.9995 of what is meant, maturity 1.0, independence 1.0.
- `bin/repr-mlir roundtrip` (`r8c-roundtrip.log`): ok, 785 core-conversion sections (784 pass), 9,343 core-tier (8,807 pass), 10
  samples. `bin/repr-mlir check --census` (`r8d-census.log`): ok, lex 9,343 core-tier sections (9,332 pass, 11 expects-errors),
  10 samples. `test/mlir/lex-results.edn` did not move (`cmp` against the judge's own record: identical). `test/mlir/custom-census.edn`
  moved: it lists the sections the read level lists as custom, and no section is custom since the reader takes them all (the file
  held the 9,098 sections of ML3's first record, 0 now).
- `bin/reap`, `bin/crops-score --judge --strict`, `bin/records-check`, `bin/crops-score --crop mlir`, `bin/markers-check` and
  `test/gate/gate-key-crops-test.bash` (`r8e.status`): all exit 0. `bin/gate-subsets crops --check` exited 1 on `test/mlir/subsets.edn`
  alone (the other crops' files agree since next 7e4142785): the rule's subsets had moved with the merged records, the crop being spliced
  into `test/gate/steps.edn` here. `bin/gate-subsets crops` wrote it again (982d8f2d6: `X86/inline-asm-vector-avx512.mlir` out of the
  classed list, passing since N13's inline-asm bridge; no other file), then `--check` rc 0. On 982d8f2d6 also, the main session's two:
  `test/gate/crops-test.bash` ok and `bin/gate --costs` rc 0; `bin/reap`, `bin/crops-score --judge --strict` and `bin/markers-check` again
  exit 0.
- gate_key (`bin/arbace-go --gate-key`): 7ba746101d6c14baf18889d12de501405920da966399d31cacf3aff7fddbfc90, unchanged.

All on the VM, 2026-12-09 (14:43Z to 14:55Z), through queue 633's guard, one process at a time, at 0e3f040c9 (`mlir2-row-3`, with
mlir2-1208's 6f199686f merged: N13/N14, L12, Q8-1, P9) plus 633-D27 (a) (the user, 2026-12-09: IR/invalid.mlir#7 added to
`:empty-entry-block` in `test/mlir/divergences-read.edn`, n/a, extending 633-D20 (a) (3)), the logs in the worktree's `.tmp/row/` (r9,
scratch, not committed):

- The matrix (`r9a-p-matrix.log`, 4 cells written, no problems): read 16,540 / 0 / 0 (1,028 n/a), eval 1,228 / 0 / 0 (12 n/a), AOT
  1,195 / 0 / 0 (10 n/a), print 17,131 / 0 / 0 (677 n/a). The asm row's x86-64 eval source needed no re-record this time.
- Scores (`r9b-p-scores.log`): MLIR 1.0000 completeness, 1.0000 of what is meant, maturity 1.0, independence 1.0.
- `bin/repr-mlir roundtrip` (`r9c-roundtrip.log`): ok; core-conversion 785 sections (784 pass, 1 printer-elides), core-tier 9,343
  (8,775 pass, 3 empty-entry-block, 564 expects-errors, 1 rejected-by-mlir), samples 10 (9 pass, 1 rejected-by-mlir).
  `bin/repr-mlir check --census` (`r9d-census.log`): ok; `test/mlir/lex-results.edn` did not move (`cmp` against the judge's own
  record: identical) and `test/mlir/custom-census.edn` did not move (0 sections).
- `bin/reap`, `bin/crops-score --judge --strict`, `bin/records-check`, `bin/crops-score --crop mlir`, `bin/markers-check`,
  `test/gate/gate-key-crops-test.bash` (`r9e.status`), `bash test/gate/crops-test.bash` and `bin/gate --costs`: all exit 0.
  `bin/gate-subsets crops --check` exited 1 on `test/mlir/subsets.edn` alone (the rule's subsets moved with the merged records:
  `Integration/Dialect/Vector/CPU/X86/rsqrt.mlir` is out of the classed list, it passes since N13); `bin/gate-subsets crops` wrote it
  again, 95 classed-and-always files in the aot subset, and `--check` then exits 0.
- gate_key (`bin/arbace-go --gate-key`): 7ba746101d6c14baf18889d12de501405920da966399d31cacf3aff7fddbfc90, unchanged.

All on the VM, 2026-12-09 (17:50Z to 18:10Z), through queue 633's guard, one process at a time, at 4644f3ea5 (`mlir2-row-3`: the r9 head 47d624e6d, main's x86i record, with mlir2-1208's ce2339b62 merged: D-verify, P10/P11, L13, M7 with M7-fix and M7-fix2), the logs in the worktree's `.tmp/row/` (r10, scratch, not committed):

- `bin/repr-mlir roundtrip` found one recorded non-pass passing: IR/invalid.mlir#7, in `:empty-entry-block` since 633-D27 (a) (the user, 2026-12-09). Cause: M7's item 4 (DECISION 633-M27) prints an op the verifier rejects generic, as AsmPrinter.cpp's verifyOpAndAdjustFlags does, so the print has the entry block's header and reads back. `roundtrip --record` (`r10c-record.log`) wrote `test/mlir/read-results.edn` (that one row `:fail` to `:pass`), a plain run is byte for byte (`r10c-roundtrip2.log`: core-tier 9,343 sections, 8,776 pass, 2 empty-entry-block, 564 expects-errors, 1 rejected-by-mlir). The id left `:empty-entry-block` in `test/mlir/divergences-read.edn`, the class's `:decided` saying so.
- The matrix (`r10d-p-matrix.log`): read 16,541 / 0 / 0 (1,027 n/a), eval 1,228 / 0 / 0 (12 n/a), AOT 1,195 / 0 / 0 (10 n/a), print 17,132 / 0 / 0 (676 n/a). Scores (`r10d-p-scores.log`): 1.0000, 1.0000, maturity 1.0, independence 1.0. A first matrix run before the record changed nothing.
- `bin/repr-mlir check --census` (`r10e-census.log`): ok, `test/mlir/custom-census.edn` did not move; `lex-results.edn` identical to the judge's own record.
- `bin/reap`, `bin/crops-score --judge --strict`, `bin/records-check`, `bin/crops-score --crop mlir`, `bin/markers-check`, `test/gate/gate-key-crops-test.bash` (`r10f.status`), `bin/gate-subsets crops --check`, `bash test/gate/crops-test.bash` and `bin/gate --costs`: all rc 0 (`--check` needed no rewrite).
- gate_key: 7ba746101d6c14baf18889d12de501405920da966399d31cacf3aff7fddbfc90, unchanged.
