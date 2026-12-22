# The judges census: planted faults against every crop's judges

Status: census and fixes, 2026-12-20 (21:36 UTC), branch `judges-census-1220` from main `bc24cb0e8`. This is the Mac's
proposal 3 (`vm-proposals-1220.md`, "A census of the judges' negative controls") and item 215 widened
(`after-tag-followups-1218.md`, items 211-215). Its aim is precision (CLAUDE.md): a judge that passes a planted fault
proves nothing about the cases it passes.

## Method

A judge is the function that decides pass or fail at a gate step:
- a round trip's level (text bytes, trees or dumps, forms);
- a check's verdict against its record or known file;
- a divergence classifier, a token or tree check;
- REAP's and crops-score's judges.

Six faults are planted:

| # | Fault | What is planted |
|---|-------|-----------------|
| 1 | both empty | both sides empty (empty files, zero forms, zero rows) |
| 2 | one empty | one side empty |
| 3 | last dropped | the last declaration or form dropped from one side |
| 4 | token swapped | one token swapped |
| 5 | truncated | a print truncated mid-file |
| 6 | row missing/extra | a record row missing, extra or repeated |

The verdicts are:
- **C**: caught.
- **M**: missed.
- **L**: equal, and legitimately so. Both sides are empty only when the source is, for example a source-against-print
  byte level, or Python's empty `__init__.py`.
- **-**: not applicable.

Evidence:
- **D** marks a direct call on stage 0 (`ARBACE_HOST_EXE=target/seed/amd64/arbace`) with tiny inputs. The scripts are
  in `test/judges-census/` (`test/judges-census/run.sh SCRIPT.ae`; `h.ae` is the harness that plants faults 1-5 over a
  base text).
- **R** marks the code read, with the deciding line cited.
- The reading was done by three read-only passes over the crops' scripts and namespaces. Every miss marked D was
  reproduced here.
- Two claims of those passes were refuted by direct calls. Those rows say so.

Tier: **E** is reachable from an essential step, **F** from `--full`, **N** from nightly or weekly, **O** from the
oracle tier. The gate plans from test/gate/steps.edn alone. A fragment of test/gate/crops/ that is not yet spliced into
it reaches nothing but a run by hand: cpp-native.edn and natives.edn's ocaml-native-essential, which wait for their
batch (doc/GATE-DIET-SURVEY.md:1098-1099).

A general finding comes first. Almost every existing negative control is a crossed pair: two different real files
that must differ. That proves a judge is not trivially true, but no control planted an empty file, a dropped last form
or a truncated print. The exceptions plant finer faults:
- Rust's edit controls (`test/rust/roundtrip-edit-controls.edn`);
- Python's mutated prints;
- Scheme's `:read-count` and the extra newline;
- the C parse check's mutants;
- C23's four wrong prints;
- JVM's `:mutated`;
- JS's `_control/mutated`.

The crossed pairs still catch a reader that empties every file: two empty sides of different modules are equal, so
the control fails. A single emptied file goes through.

crops-score's `:controls` maturity item (test/crops/score.ae:192-198 and :220) is textual. It credits a family when its control
file exists and matches a regexp, not when a planted fault fails.

## The table

Before this branch. The "Fixed here" column names the fixes built on this branch. "Controls" lists the existing
negative controls.

| Crop | Judge (deciding line) | Tier | 1 | 2 | 3 | 4 | 5 | 6 | Ev | Controls | Fixed here |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Java | `compare-forms` roundtrip.ae:103 (`text?` :112, `diff` :114) | F | **M** | C | C | C | C | - | D | none in crops.edn for repr-java (the shell's edited Square/Shapes, bin/lib/repr-java/roundtrip:238) | yes |
| Java | text level `compare-text` roundtrip.ae:331 `Arrays/equals` | F | L | C | C | C | C | - | R | as above | - |
| Java | java-check `judge` bin/java-check:919, test/java/check.ae `report` :1322 | E | C | C | C | C | C | C | R | test/java/controls.edn, `golden --control` | - |
| Java | the same, when the JDK's two runs disagree (bin/java-check:926): status only | E | - | M | M | M | M | - | R | - | P4 built (891 (h)): M until the oracle tier records the digests |
| Haskell | `compare-forms-module` haskell.ae:423 (`not=` :432) | **E** (haskell-read-essential) | **M** | C | C | C | C (throws) | - | D | roundtrip-controls.edn :tree (crossed) | yes |
| Haskell | `compare-module` haskell.ae:225 (trees; item 212) | O | **M** | C | C | C | C | - | D | none at this level | yes |
| Haskell | `compare-iface-module` haskell.ae:646 | O | **M** | C | C | C | C | - | D | :iface (crossed) | yes |
| Haskell | `compare-bytes`/`compare-text` haskell.ae:313 | E | L | C | C | C | C | - | D | :text (crossed) | - |
| Haskell | hsi check bin/lib/hsi/check:903 (digests); own-verdicts `cmp -s` | E | C | C | C | C | C | C | R | hsi-controls.txt | - |
| Rust | `compare-file` rust.ae:254 (`not=` :267) | **E** (rust-read-essential) | **M** | C | C | C | C | - | D | roundtrip-controls.edn (crossed), edit controls (operator, literal, line, space, comment) | yes |
| Rust | `compare-text-file` rust.ae:418 | E | L | C | C | C | C | - | D | edit controls | - |
| Rust | `compare-dumps` rust/native.ae:507 | O | M | C | C | C | C | - | D | native-controls.txt (crossed) | proposal (low) |
| Rust | native-check `--trees` `cmp -s` bin/repr-rust:573 (item 213) | O | M | C | C | C | C | - | R | none | proposal (low) |
| Rust | `bin/rsi judge-test` → `arbace.c.run/compare-record` run.ae:142 | E | - | - | - | - | - | M (a missing record file is `[]`) | R | judge-test's planted `fmt.rs` | proposal |
| C | `same-tree?` parsecheck.ae:40 | F | L* | C | C | C | C | - | D | controls.edn :tree, the mutants part | - |
| C | `same-dump?` ppcheck.ae:276 (`norm` :262 drops `#error` lines) | F | L* | C | C | C | C | - | D | :lex :pp :gcc-digest | - |
| C | round trip `level1`/`level2` rtcheck.ae:98-106, `judge-row` :345 | F | L | C | C | C | C | - | R | :roundtrip* (4 families) | - |
| C | c23 `judge` c23check.ae:27 | E | M (zero rows exit 0) | - | C | C | C | M (a dropped file) | R | four wrong prints | proposal |
| C | ci `run-result`/`compare-record` run.ae:138-166 | E | - | C | C | C | C | M under `--only` (CI_SUBSET) | R | :run :dg | proposal |
| C++ | rtcheck `same?` :135 / `judge` :313 | E | L | C | C | C | C | C | D | roundtrip-controls.edn | - |
| C++ | ncheck `compare-file` :28 / `judge` :90 | by hand (cpp-native.edn is a GT9 fragment not spliced into steps.edn) | **M** (a missing dump, or a failed helper, is "clang-rejects") | - | - | - | - | **M** (an empty list exits 0) | D | native-controls.edn (crossed; "left" when not "same") | yes |
| C++ | ppcheck `judge` :344 (digests) | E | L | C | C | C | C | C | R | :pp :lex :pp-clang | - |
| LLVM | `roundtrip-one` llvm.ae:83-95; bin/repr-llvm:516 | E | C (`nf -gt 0`) | C | C | C | C | - | R | roundtrip-controls.txt, text-controls.txt | - |
| LLVM | llvmi `judge` llvm/check.ae:300 | E | - | - | - | - | - | C | R | controls.edn (a control with no run is dropped, :323) | proposal |
| Go | gocmp `compareFiles` tools/gocmp/tree.go:636 | F | C (empty corpus exit 2) | C | C | C | C | C | R | roundtrip-controls.txt | - |
| Go | text level go.ae:136 `Arrays/equals`, `report` :344 | F | M (zero dumps) | C | C | C | C | - | R | text rows (crossed) | proposal |
| Go | `same-package` annotate.ae:612 (native against helper) | F | M | C | C | C | C | - | D | native-controls.edn | proposal (low) |
| Clojure | `roundtrip` repr/clojure.ae:322 | F | L | C | C | C | C | C (counts with --known) | R | roundtrip-controls.edn | - |
| Clojure | suite `regressions` run_clojure_tests.clj:250 | E | C | C | - | - | - | M (a namespace absent from the expected file) | R | test/clojure/controls.edn | proposal |
| OCaml | native `verdict` ocaml/native.ae:190 | O (ocaml-oracle, steps.edn:2630) | M | C | C | C | C | - | D | native-controls.txt (crossed) | proposal (low) |
| OCaml | text level bin/repr-ocaml:577-581 (`[ -f print ] \|\| continue`) | E | L | M (missing print skipped; `full` at ocaml.ae:236 backs it) | C | C | C | - | R | roundtrip-controls.txt | proposal |
| OCaml | oi `judge` test/ocaml/oi_check.ae:190 | E | C | C | C | C | C | C | R | controls.txt | - |
| Scheme | read `compare-file` scheme/check.ae:130 | E | L | C | C | C | - | C | R | controls.edn :read (count, offset, write) | - |
| Scheme | si `regress-code` scheme/regress.ae:85 | E | - | - | - | - | - | M (no record exits 0; REAP's file check backs it) | R | si/controls.edn | proposal (low) |
| Python | `judge-file` python.ae:312 / `judge-text` :294 | F | L | C | C | C | C | - | R | controls-read.edn, mutated prints | - |
| Python | lex/parse `judge-dump` lexcheck.ae:51, parsecheck.ae:367 | E | L | C | C | C | C | M (empty list exits 0) | R | controls | proposal |
| Python | pyi `scope-judge` python.ae:126, `compile-judge` :338 | E | - | M (an error-form dump passes, :129, :340) | - | - | - | - | R | cscontrol (crossed) | proposal |
| Wasm | `check-one` repr/wasm.ae:117-126 | F | C (decode throws) | C | C | C | C | - | R | controls.txt (crossed, a flipped byte) | - |
| Wasm | `wasm.judge/main` test/wasm/judge.ae:76-108 | F | M (zero rows "ok") | - | - | - | - | C | R | - | proposal |
| asm (3) | `check-one` repr/asm.ae:301-306 | E | L | - | **C** | **C** | C | C (judge.ae:53-55) | D | controls*.txt (crossed), error controls | - |
| asm | object `compare-objects` obj.ae:1943; object_judge.ae | E | L | C (throws) | C | C | C | M (a corpus of no row drops out) | R | controls-object*.txt | proposal |
| asm | riscv64 relax relax.ae:164 | **E** (asm-riscv64-essential) | **M** (0 stated targets pass) | M (stated empty) | M (prefix compare) | C | C | - | D | relax-no-c | yes (1, 2) |
| asm | arm64 encode `judge-text` encheck.ae:121-149 | E | C | C | C | C | C | C | R | controls-encode-arm64.txt (an all-`A` encoding, mask 0, passes anything) | proposal |
| asm | object-verdict record arm64/objcheck.ae:1178, amd64 :506 (`:met` only) | E | - | - | M (a dropped unmet CHECK) | C | C | M | R | controls-objverdict*.txt | proposal |
| MLIR | read round trip repr/mlir.ae:221-245; read_judge.ae | E | M (`--only` of unknown ids) | C | C | C | C | C | R | essential-read-controls.txt | proposal |
| MLIR | FileCheck self-check lit.ae:378 | E (mlir-essential, whole; steps.edn:3305) | **M** (`--only nosuch`: ok) | - | M (status diffs printed only) | - | - | M (unrecorded printed only) | D | controls-filecheck.edn (whole runs only) | yes (1) |
| MLIR | attrs `judge-record` attrs/check.ae:143 | F | **M** (empty against empty: exit 0) | C | C | C | C | C | D | controls-attrs.edn | yes |
| MLIR | bytecode `first-diff` bytecode.ae:55, judge :1273 | F | C (read-bc errs) | C | C | C | C | M (a row absent from the run) | D | controls-bytecode.edn | proposal |
| JVM | round trip repr/jvm.ae:125-131; test/jvm/judge.ae:71-87 | E | C | C | C | C | C | C | R | controls-read.edn (other bytes, mutated, itself) | - |
| JVM | jvms derive bytecode_jvms.ae:932; bytecode check.ae:209 | E | M (0 = 0) | C | C | C | - | C | R | controls-checks.edn | proposal (low) |
| JS | repr/js round trip js.ae:131-139; check.ae:463 | F | M (no case run: ok) | - | C | C | C | M (counts by corpus, not id) | R | controls-read.txt (`_control/mutated`) | proposal |
| JS | jsi `judge-run*` js/check.ae:184-190 | E | M (essential: zero cases with controls held) | C | C | C | C | M (an extra record row, essential) | R | controls-eval.txt | proposal |
| records | `records.check/judge` test/records/check.ae:60 | E (records-check) | **M** | **M** (an empty results file) | - | - | - | **M** (a repeated row); a missing :pass row M (no plan count) | D | four mutations | yes (1, 2, repeated row) |
| REAP | `judge-source`/`judge-cell` test/reap/main.ae:1396-1520, `matrix-diffs` :1598 | E (reap) | C ("no case") | - | - | - | - | C (counts against matrix.edn; a repeated id; a non-pass in no class); **M**: a `:roundtrip` record of no level passes every row | D | self-test (19 cases) | yes |
| crops-score | maturity `:controls` score.ae:192-198, :220 | E | - | - | - | - | - | - | R | textual (see above) | P9 built (891 (h)): the census as data |

`L*` means equal only when the reference dump from the oracle's pack is empty too. That is legitimate for the token
check, since a file can preprocess to nothing.

Refuted claims (D):
- The asm round trip catches a dropped last form and a swapped token planted on the forms (text-differs, `asm.ae`).
  A reader that puts what it does not parse into the layer's `:end` is the business of proposal 2 (source coverage),
  not of this judge. MLIR and JS were not run.
- Haskell's `compare-module` on two empty files gives `{:status :ok}`, not an exception.

## Fixes built (each with a planted control)

For each fix, "before" is the control's result on main's code and "after" is its result on this branch.

1. **Haskell** (`arbace/repr/haskell.ae`). `compare-forms-module` takes an original read of no form as `:no-original`.
   `compare-module` and `compare-iface-module` do the same for an empty tree or interface (item 212). The new
   `empty-control!` judges two empty files at each level's command (`compare`, `compare-forms`, `compare-iface`). A
   pass fails the run.
   - Before: "main: two empty trees/reads/interfaces pass: true". The script was `hsctl-main.ae` against `bc24cb0e8`.
   - After: "control: two empty reads are no pass".
   - The deepseq round trip runs equal at both levels, with the control printed.
2. **Rust** (`arbace/repr/rust.ae`). `compare-file` takes an empty original tree as `:no-original`. The tree level's
   controls gain `empty-control`.
   - Before: two empty trees gave `{:status :ok}` (`rs.ae`).
   - After: "control empty-trees fails as it must". `roundtrip --only core/src/hint.rs` passes with the 7 edit
     controls.
3. **Java** (`arbace/repr/java/roundtrip.ae`). `compare-forms` fails `:forms` on an F1 file of no form ("the read of
   the original gave nothing"). `empty-control` runs in `-main` (forms levels).
   - Before: two header-only files gave `{:ae :pass :forms :pass}`.
   - After: `:forms :fail`, and the control is true.
4. **C++** (`arbace/repr/cpp/ncheck.ae`). A file with no cxxdump status is `no-dump`. A failed dump (status not 0, and
   not clang's rejection: status 1 with clang's `error:`, as rtcheck's `oracle-rejects?`) is `dump-failed`. Both fail.
   An empty list fails. The planted control is the first row under a name no dump has. It must not be `same` or
   `clang-rejects`. A standing control holds the verdict to failing an empty list (`run-fails?`, "control empty-list
   fails as it must").
   - Before: a file with no dump was "clang-rejects", judged `[[] []]`, a pass.
   - After: `no-dump` fails, and "control no-dump fails as it must".
5. **riscv64 relax** (`arbace/repr/asm/riscv64/relax.ae`, `bin/repr-asm`). No stated target means no pass.
   `_control/relax-empty` (an empty file) must fail.
   - Before: "0 stated targets, 0 equal", exit 0.
   - After: exit 1. The relax check is ok with both controls.
6. **MLIR attrs** (`arbace/repr/mlir/attrs/check.ae`). A summary of no symbol fails. The controls add an empty
   summary against an empty record.
   - Before: "the run equals the record, 0 symbols", exit 0.
   - After: exit 1, and the controls hold.
7. **MLIR FileCheck self-check** (`arbace/mlir/lit.ae`). A run of no test fails. The whole run's controls gain
   `_control/empty-run`, which holds the verdict (`self-check-fails?`) to failing a run of no test. The whole self-check
   passes with 8 of 8 negative controls (154 tests, 17 s).
   - Before: `bin/filecheck self-check --only nosuch` printed "self-check: ok".
   - After: "self-check: FAIL", exit 1.
8. **records-check** (`test/records/check.ae`). New kinds `empty` (a results file with no row) and `duplicate` (an id
   with two rows), each with a control.
   - Before: an empty results file judged `()`.
   - After: `[:empty ""]`. `bin/records-check`: 9 pairs, 0 problems, 6 controls ok.
9. **REAP** (`test/reap/main.ae`). A `:roundtrip` record with rows and no level is a problem. The self-test gains two
   cases (21).
   - Before: `[2 0 []]`.
   - After: "has 2 rows and no level: nothing was judged". `bin/reap`: 72 of 72 cells, 0 problems.

What to watch at the next runs:
- **(3)** The `jdk` corpus (clean-only) may hold a Java file that reads to no form. If so, it fails `:forms` once, and
  its entry belongs in the known file.
- **(4)** No gate step runs C++'s native check yet (above). In a run by hand, a cxxdump status other than 0, or a status
  1 without clang's located diagnostic, now fails where it passed.
  - The review of 2026-12-20 (judges-census-1220-review.md, F1) feared that gxx-mod.list's 90 rows that carry
    `-fmodules-ts` all become `dump-failed`. They do not: bin/lib/repr-cpp/native-check:63 leaves gcc's flag out of
    what goes to clang (so do roundtrip:108, :124 and pp-check:184, for rtcheck's `oracle-rejects?`).
  - With the pinned clang (`.tmp/llvm-23.1.5/bin/clang++ -fsyntax-only -x c++ -std=c++20 -iquote DIR FILE`, from the
    file's directory, as cxxdump runs it), all 90 rows exit 0, so they get a reference and are judged.
  - With `-fmodules-ts` added, all 90 give the driver's `clang++: error: unknown argument` and exit 1. That case would
    rightly be `dump-failed`: clang never read the file. The rule stays as built.

Neither could be checked here without a corpus run or the host's cxxdump.

## P4 built: the masked digest of Java's disagreeing runs (891 (h), 2026-12-21)

Main's assignment of 2026-12-21: P4 is the VM's. What varies, and what the VM could read:
- At 039cd0853, test/java/ref-jdk26.edn holds 222 runs whose two JDK runs disagreed even with identity hash codes masked
  (`:det false`, no `:det-masked true`): 216 in tests judged by `:status` (test/java/verdicts.edn; `judge` decides their
  oracle tier's row LEVEL.jdk), one in a `:stdout` test (t05322 SignWithOutputBuffer, action 1: "Signature len=" and a
  DER length that varies), and five in tests the JDK fails (never planned).
- The JDK's stdout of those runs is on no host: `--record-ref` keeps digests only, and the VM has no recorded run. Their
  sources at the platform's pin are on the VM. The 186 test files' `System.out` prints were read (166 print in their
  main file): timings (69 files: `end - start`, `nanoTime`, ms), counts and sizes (87), ports (20), thread names (31),
  printf-padded numbers (7: `%3d`, `%,12d`), random or hex values (5).
- So the mask (bin/java-check's `mask_vary`, after `mask_hashes`) turns every run of hex digits holding a decimal digit,
  with its points, commas and colons, into `#`, and every run of blanks into one space. Line order (threads printing
  together) is not masked.
- Only the oracle tier can say where the two runs agree under it: `--record-ref` now writes `runI.vary` and `runI.vary2`,
  and `java.check/gather` records `:out-vary` and `:det-vary` for a run that disagreed plain and hash-masked.

The judge and the plan:
- `java.check/plan` writes a line `vary I DIGEST` for an action with `:det-vary` true, and a ninth column on a control
  line whose reference has one (none otherwise: the plan of today's reference is the same, byte for byte).
- `judge` compares it when neither DET nor DET-MASKED is 1: stdout with its directories, identity hash codes and varying
  parts masked against DIGEST, a `differ` ("stdout differs with its varying parts masked") when not equal. An action
  with no vary line, or a control line of eight columns, judges its status alone, as before.
- The test is test/java/judge-test.bash (32 checks; part B on stage 0). Against 039cd0853's bin/java-check, a run whose
  stdout differs in an unmasked word passes. The gate would run it from bin/gate-tests through a registration
  test/gate/java-judge-test.bash, as test/gate/java-timeouts-test.bash registers timeouts-test.bash (wired at the user's
  ruling of 2026-12-21).
- The row above stays M until the oracle tier records the digests (`bin/java-check --record-ref`, main's). Then the
  runs that agree under the mask are judged, the rest by their status as before.
- Ruled (the user, 2026-12-21, relayed by main): `:status` stays for now. test/java/check.ae's `verdict-of` still gives a
  test whose every action disagreed plain and masked the verdict `:status` (D432-1 (a)), whatever `:det-vary` says; the
  masked digests are recorded and judged (the oracle tier's LEVEL.jdk row), and the 216 tests keep their verdict kind.

## P9 built: crops-score credits a family by the census (891 (h), 2026-12-21)

The table above is data now: test/judges-census/census.edn, one row a judge in the table's order, its Crop and Judge
cells verbatim, its six verdicts by fault (each cell by its first letter, "M" when the cell holds a **M**), the faults the
fixes above made caught (`:fixed`), and the crops and REAP check families (a regexp over a source's `:name` in
test/reap/cells.edn) whose verdicts the judge decides. A judge no REAP source runs names none, with a note.
- **The credit** (test/crops/score.ae, `census-credit`): a family is credited when at least one row holds it, and every
  row holding it has no "M" now (each planted fault caught, or equal and legitimately so) and one "C" at least. A
  control file's regexp (crops.edn's `:controls`) credits nothing; its files are printed beside.
- **The tie** (`census-drift`): `bin/crops-score --judge` reads this table and the data and fails on any difference:
  the count of rows, a row's Crop or Judge cell, a verdict, or fixes recorded where the "Fixed here" column does not
  begin with "yes" (and the reverse). The crops-score step declares this file among its inputs. A change to the table
  is a change to the data, in the same commit.
- **The controls** (crops-score's self-test, run by every `--judge`): a row's C turned M loses the family's credit; a
  family a control file's regexp matches and no row holds is not credited; a row of another crop, one of two rows
  missing a fault, and a row that caught nothing credit nothing; the data against a table that differs in a verdict, a
  Judge cell, a row or a fix, or against no table, drifts.

The scores move (test/crops/scores.edn, recorded at 039cd0853, every crop's `:controls` 1.0000). 156 check families:
40 credited, 43 held by a row that misses a fault, 73 held by no row.

| Crop | Credited | Maturity | Why |
|---|---|---|---|
| Clojure | 1 of 9 | 1.0000 → 0.8519 | the suite's four: row 29 misses fault 6; the oracle's three and the one-way rules: no row |
| Java | 0 of 6 | 1.0000 → 0.8333 | interp, compiled: row 4 (P4's runs) misses 2-5 until the oracle tier records; read, classes, diagnostics, print: no row |
| Go | 3 of 8 | 1.0000 → 0.8958 | native-check's two: row 27 misses 1; text: row 26 misses 1; goi's two: no row |
| C | 3 of 6 | 1.0000 → 0.9167 | ci dg, check, check --aot: row 19 misses 6 |
| C++ | 3 of 8 | 1.0000 → 0.8958 | dg and cppi's four: no row |
| OCaml | 4 of 6 | 1.0000 → 0.9444 | print: row 31 misses 2; read: no row |
| Scheme | 1 of 10 | 1.0000 → 0.8500 | si check, --aot: row 34 misses 6; r7rs, srfi, chibi-tests, ecraven, the round trip: no row |
| Haskell | 5 of 5 | 1.0000 → 1.0000 | none |
| Rust | 2 of 4 | 1.0000 → 0.9167 | rsi check, --aot: row 14 misses 6 |
| LLVM | 6 of 10 | 1.0000 → 0.9333 | the four verify-checks: no row |
| Python | 2 of 7 | 1.0000 → 0.8810 | lex-check, parse-check: row 36 misses 6; pyi's three: no row |
| x86-64 assembly | 2 of 10 | 1.0000 → 0.8667 | object-check: row 41 misses 6; decode, x86i's three, run-check, encode's two: no row |
| arm64 assembly | 4 of 13 | 1.0000 → 0.8846 | object-verdict: row 44 misses 3, 6; object-check: row 41 misses 6; a64i's six, run-check: no row |
| riscv64 assembly | 2 of 19 | 1.0000 → 0.8509 | seventeen with no row (encode, decode, rv64i, torture, object-verdict, lld, print-check) |
| WebAssembly | 0 of 8 | 1.0000 → 0.8333 | every family: row 39 (wasm.judge) misses 1 |
| MLIR | 0 of 10 | 1.0000 → 0.8333 | the round trip's two: row 45 misses 1; bytecode: row 48 misses 6; seven: no row |
| JVM .class | 2 of 9 | 1.0000 → 0.8704 | checks' two: row 50 misses 1; symbolic's two, jvmi's three: no row |
| JavaScript | 0 of 8 | 1.0000 → 0.8333 | repr-js's four: row 51 misses 1, 6; jsi's four: row 52 misses 1, 6 |

Completeness and independence do not move. The rule's choices are ruled (the user, 2026-12-21, relayed by main:
confirmed as built): every planted fault counts (not a subset), and a family no row holds is not credited. The census
grows by planting faults on the 73 families' judges (item 316 fills the rows), which raises the scores as it proves
them; main records test/crops/scores.edn after the merge.

## Proposals (not built: larger, or the user's)

Most severe first.
- **P1 (E). A floor on zero judged.** A run that judges nothing exits 0 in most crops:
  - Haskell, Rust and Python with `--only` selecting nothing;
  - the Go text level;
  - the Wasm judge;
  - C's c23 and token checks;
  - Scheme `--partial`;
  - OCaml native;
  - JS essential.

  The proposal is one shared rule: a step's judge fails when it judged no item, unless the step declares
  `:may-be-empty`. It would hold beside item 214's plan count (rows compared with the plan) and task 871's step 4.
- **P2 (E). A known row names the status it expects** (item 214, across crops). A known file entry excuses any failure
  by name: C's rtcheck `judge-row`, ppcheck :432, the Haskell and Python known entries, and Scheme's `:kind` alone.
- **P3 (E). A record row missing from a partial run.** Three judges skip it: ci `compare-record` under CI_SUBSET, asm
  object_judge (a corpus with no row drops out), and the MLIR `--only` reads. The essential lists should be held to
  their record's rows.
- **P4 (E). Java check.** When the JDK's two runs disagree, stdout is not judged at all (bin/java-check:926). A masked
  digest, or the user's ruling, is needed. Built by 891 (h): see "P4 built" below.
- **P5 (E). Python pyi.** `scope-judge` and `compile-judge` pass an error-form dump (python.ae:129, :340).
- **P6 (E). arm64.** An all-`A` stated encoding (mask 0) passes anything (encheck.ae:23-37). The arm64 and amd64
  object-verdict record judges compare `:met` only, so they should compare `:stated` as riscv64 does (:730).
- **P7 (E). Clojure suite.** A namespace absent from the expected file defaults to zeros (run_clojure_tests.clj:250).
- **P8 (O/low). Native-against-helper comparisons pass two empty dumps:** OCaml `verdict`, Rust `compare-dumps` and
  `native-check --trees` (item 213), Go `same-package`. Each would take a one-line guard like the fixes above. Their
  sides come from two independent readers, so the risk is low. The guards are left to their crops' next touch.
- **P9. crops-score's `:controls` item.** Credit a family by a census record (judge × planted fault, verdict) rather
  than by a regexp over its control file, so that the maturity item proves what it claims. This changes scores, so it
  is the user's call. Built by 891 (h) after the user's "yes, after the tag": see "P9 built" below.
