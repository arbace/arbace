# The by-hand oracle: Homebrew's mlir-opt on the Mac (queue 633, track G)

As built, 2026-12-08. `bin/repr-mlir oracle pack|ingest|judge|selftest` (`bin/lib/repr-mlir/oracle.bash`), the namespace
`arbace.mlir.oracle` (`arbace/mlir/oracle.ae`), the Mac's script `bin/lib/repr-mlir/oracle-run.sh` (the bundle's `run.sh`), its
README `bin/lib/repr-mlir/oracle-README.txt`, the data `test/mlir/{divergences-oracle,controls-oracle}.edn`, `oracle-samples.mlir`.
**No oracle record exists yet**: the run is the user's, by hand, after the milestone gate. Everything below that says "passes" about
the judge was shown on a labelled self-test (synthetic results), never on mlir-opt.

## The decision this serves

MLS18 (b): no mlir-opt is built on the VMs. The oracle is Homebrew's `mlir-opt` 23.1.7 on the user's M2 Max, run by hand over a
bundle. It reads each case and prints it back twice. The pin is 23.1.5 (`test/mlir/corpora.edn`); the pinned sources win where
23.1.7 differs (class `:version-23.1.7`).

## The cases

The core tier's 9,343 sections (`test/mlir/corpus-tier.tsv`) less the 1,836 that Homebrew's mlir-opt cannot judge
(`test/mlir/testlib-sections.tsv`, made by `test/mlir/testlib_census.ae`; they need `mlir/test/lib`): rows of class `lib` (1,346) and
`dialect` (291), and rows of class `generic` (428) whose file's RUN lines do not pass `--allow-unregistered-dialect` (199 of the 428; 229
do). 9,343 - 1,346 - 291 - 199 = **7,507**, recomputed from the two files by `arbace.mlir.oracle/cases`, which throws when the count
differs (`expected-cases`). Each case is exactly the section's text, bytes `[start, end)` of the file in the pinned extraction
(`.tmp/mlir/src/llvm-project-23.1.5.src/mlir/test/FILE`, read as Latin-1 so a byte is a character, as the reader does), its SHA-256 in
the manifest.

A supplement of 16 cases, beside the 7,507 and not counted in them: Arbace's own samples (`test/mlir/read-samples.mlir`, 9 sections;
`test/mlir/oracle-samples.mlir`, 6 sections with SSA names, results groups, block arguments, successors, sibling and nested regions
that reuse names). Reason: of the 7,507, the sections our reader reads today are almost all comment-only or nameless (the read level's
182 passes), so the judge's alpha-renaming and the controls would have nothing to work on. Ids are `samples/FILE#N`.

## The parse flags

Taken from the file's RUN lines, the union over the commands that run an mlir tool (`mlir-opt`, `mlir-translate`, ...), only those
that change what is parsed (`arbace.mlir.oracle/parse-flags`, in the manifest's `flags` column, comma-separated):

- `allow-unregistered-dialect`: without it `"test.x"` and unknown dialect types fail to parse. 2,110 cases (2,119 with the
  supplement's).
- `no-implicit-module`: without it mlir-opt wraps the input in `module {}`. 8 cases.
- `mlir-very-unsafe-disable-verifier-on-parsing`: the verifier does not run after parsing; our reader has no verifier. 1 case.

Not passed, and why: `-split-input-file` (the sections are already split; one case a file); every pass and every print or
debug option (`--canonicalize`, `--mlir-print-debuginfo`, ...): the oracle is the parse and the print alone, whatever the RUN line
then does; `--verify-diagnostics` (it would turn the errors a section expects into a success; errors are recorded instead: the
section expects them (`expects-errors`, the reader's rule: an `expected-error` in the section or a `not` RUN line), and mlir-opt's
exit status and stderr are the record).

## The bundle

`bin/repr-mlir oracle pack` writes `.tmp/mlir-oracle/mlir-oracle-bundle.tar.xz`, deterministic (GNU tar `--sort=name --mtime=@0
--owner=0 --group=0 --numeric-owner --format=gnu`, `xz -9e -T1`; packed twice, the same bytes): 1,173,428 bytes, SHA-256
`f5ccf0fdc07d262c73b34c32208cc77328b17822f75511151cc98a357d4f1cb5`, 7,523 cases (7,507 + 16), manifest SHA-256
`86a817313604110b9b6857502554f56e43cb8c84798675e852bd43416ba69a82` (made 2026-12-08; it changes when the cases, the flags or the
reader of the manifest do). Contents (`mlir-oracle/`): `README.txt`, `VERSION` (the source pin), `manifest.tsv`
(`id case file section sha256 flags expects-errors`), `run.sh`, `cases/cNNNNN.mlir`.

`run.sh` (POSIX sh; macOS's stock tools plus perl; busybox sh tested):
finds mlir-opt (`MLIR_OPT`, else `$(brew --prefix llvm)/bin/mlir-opt`, else PATH); runs `mlir-opt --version` and refuses anything
but `version 23.1.` unless `--force`; for each case runs `mlir-opt FLAGS --mlir-print-op-generic CASE` (mode `g`) and `mlir-opt
FLAGS CASE` (mode `c`), `-j N` cases at once through `xargs -P`, each run under a time limit (default 60 s: `perl -e 'alarm shift;
exec @ARGV'`, else a background watchdog `kill -9`, forced in the test by `MLIR_ORACLE_SHELL_TIMEOUT=1`; an expired run's exit status
is the word `timeout`); stores `cNNNNN.{g,c}.{out,err,rc}` (the `.rc` last, so a case with one is complete and a rerun resumes);
writes `env.txt` (kind, version, path, the manifest's SHA-256, run.sh's, host, times) and `SHA256SUMS` over every file; packs
`mlir-oracle-results.tar.xz` (`tar -cJf`, which macOS's bsdtar does without an xz binary; else `.tar.gz`) and prints its SHA-256.
The user's one command: `tar xf mlir-oracle-bundle.tar.xz && cd mlir-oracle && ./run.sh`.

### Run time on the Mac: unmeasured

mlir-opt's cost per run cannot be measured here. What was measured is the harness, with a stub mlir-opt that prints its input, on this
VM (aarch64, busybox sh, `-j 4`): all 7,523 cases, 15,046 runs, the whole script (runs, 45,000-file checksumming, packing) in 16 s of
wall time, peak 343 MB (`/usr/bin/time -v`; 2,695,940 bytes of results). So the script costs about 4 ms of CPU a run on Linux; on macOS
process creation is dearer, say 3 to 5 times. The estimate is therefore **mlir-opt's own start-up plus parse**: if a run takes 0.05
to 0.3 s (an LLVM tool with every dialect registered: a guess), the 15,046 runs take 13 to 75 CPU-minutes, 4 to 19 minutes at `-j 4`,
2 to 10 at `-j 8`. The README tells the user "15 minutes to an hour"; the first `./run.sh --limit 20` is the measure.

## Ingest

`bin/repr-mlir oracle ingest FILE`: unpacks into `results.new`, checks, and only then replaces `.tmp/mlir-oracle/results/`:
`SHA256SUMS` holds for every file and lists no other; `env.txt`'s kind is `oracle`, its mlir-opt version is 23.1.x, its manifest
SHA-256 is the staged bundle's (the results are of this bundle); every case declared has its two `.rc` and its `.out` and `.err`.
Then `test/mlir/oracle-pin.edn`: the results' SHA-256 and size, the manifest's, the version, run.sh's, the host, the times, the generic
runs' exit-status census. `bin/repr-mlir oracle judge` refuses unpacked results that are not the pinned ones. With `--self-test`
the same checks run on `kind: selftest` results, unpacked into `.tmp/mlir-oracle/selftest/` and pinned beside them, never into
`oracle-pin.edn`; each of the two refuses the other's kind.

DECISION: where the results live durably. The record is the user's hand-run result: about 2.7 MB packed (the stub's size; the real
one is of that order, the canonical prints being as large as the sources), 45,000 small files unpacked, not reproducible here.
Options: (a) an orphan data branch (as the Rust fronts are carried), `oracle-data`, holding `mlir-oracle-results.tar.xz` and the
pin, the main checkout fetching it by the pin's SHA-256 (fits "may always fetch what the main host has, by its pin"; keeps main
small; needs the branch kept and the gate to fetch it). (b) The tarball committed under `test/mlir/oracle/` (2-3 MB in every clone
for ever, no fetch). (c) Not kept: only the pin and `oracle-results.edn` in the tree, the tarball in the user's keeping, rerun to
rebuild (the cheapest, but the record is then not reproducible from the repository). **Recommended: (a)**: the record is data of the
oracle tier's kind, its bytes are pinned by SHA-256 in the tree, and a clone without the branch still judges nothing but fails with
a clear message (`oracle judge` exits 3). Until decided, the pin file and the results stay in `.tmp/` and `test/mlir/`.

Settled 2026-12-08 (queue 633-G1, by the main session: the oracle tier's established store, no new branch). The user's first
record (mlir-opt Homebrew LLVM 23.1.7, Darwin 25.6.0 arm64, bundle v2, 7,523 cases, 2026-12-08T18:01:35Z; results SHA-256
`1399561447c028419378a518c362446070af3e4e8b9f699bad24269f0dbf803e`, 9,351,640 B) is the pack `mlir-oracle-results-llvm-23.1.7` on
`oracle-packs`, in `bin/oracle-records`' format: its one member the results tarball byte for byte (the manifest
`test/mlir/records/mlir-oracle-results-llvm-23.1.7.tsv` names its SHA-256), the pack pinned by
`test/mlir/records/mlir-oracle-results-llvm-23.1.7.sha256` (`7e7fd1d2...`); `bin/oracle-records fetch` and `unpack` give the tarball
back, which `oracle ingest` takes; `test/mlir/oracle-pin.edn` pins the record ingested.

## Judge

`bin/repr-mlir oracle judge [--record]` reads the record alone; no mlir-opt runs. For each manifest case, in order:

1. Our reader (`arbace.repr.mlir/read-section`) reads the case text. A custom form: **`:not-read`** (no verdict, not a failure, the
   reason names the operation). A reader error with mlir-opt's run: see 4.
2. No result for the case, or `timeout`: `:fail` (classes `:oracle-timeout`).
3. mlir-opt exited 0 and we read it: ML7's generic print (`arbace.mlir.oracle-canonical/our-print` with `generic?`: asmprinter's
   `-mlir-print-op-generic`, the port of AsmPrinter.cpp's printGenericOp, aliases and all) against mlir-opt's `g.out`, **byte for
   byte**: `:pass`, or `:fail` with the first differing line, `line N: ours ... | theirs ...`. mlir-opt exited 0 and we reject: `:fail`
   (`we reject what mlir-opt prints: line:col: message`, class `:reader-rejects`); our printer throws: `:fail` (`:printer-fails`).
4. mlir-opt exited non-zero: if we reject too, `:pass` (`both reject`, with its first error); if we read it and the section expects
   errors, **`:expected-error`** (recorded as such: not a failure; mlir-opt's exit status and first error in the reason); if we read it
   and the section does not expect errors, `:fail` (`mlir-opt rejects, we print it`, class `:oracle-rejects`).

Since queue 633's P4 (2026-12-08, the user's record; doc/mlir/OPS-P.md, "P4", DECISION 633-P9) the generic judge is the canonical
judge's (P3, DECISION 633-P7) in generic mode: the same verdicts (`oracle-canonical/judge-case`), the print ML7's. G's read-level
print (`arbace.repr.mlir.print/section-text`, which keeps the source's spellings) with its normalisations (an alpha-renaming, the
implicit module unwrapped, final newlines) was judged against the record first: 2,456 failures, nearly all AsmPrinter's own choices
(aliases, the entry label, APFloat's spellings, result groups, `// pred:` comments) that undoing one by one would reach into values;
ML7's print equalled mlir-opt's on 1,858 of them as it is. **Nothing is normalised** in either judge: a difference is classed by
its root cause, argued from the pin's sources (`divergences-oracle.edn`, `divergences-oracle-canonical.edn`), never hidden.

**The oracle's registry** (DECISION 633-P10): Homebrew's mlir-opt has no mlir/test/lib (mlir/tools/mlir-opt/mlir-opt.cpp:339-344 at
the pin registers the test dialect and the test transform extension only under MLIR_INCLUDE_TESTS), so both judges read and print
with `arbace.repr.mlir.asm/*stock*` bound: an op of the test dialect or of a `Test*.td` file is unregistered (its generic form read
as any unregistered op's, its custom form rejected: `custom op 'X' is unknown`), as the bytecode judge's `bytecode-dialects/*stock*`.
Since P5 (2026-12-08) `*stock*` is mlir-opt's registry by dialect too (`asm/stock-dialects`, `dialect-registered?`): the 46
dialects of registerAllDialects (mlir/lib/RegisterAllDialects.cpp:113-160 at the pin; mlir-opt.cpp:331 calls it) and builtin.
Not among them: test, and vcix, which only mlir-translate registers (include/mlir/Target/LLVMIR/Dialect/All.h:31, 52). So an op
of either is unregistered, `registered-dialect?` (a dialect resource section, an opaque symbol) refuses them (`dialect 'test' is
unknown`, Parser.cpp:2844-2850: IR/invalid-file-metadata.mlir#8-#10 both reject at 6:5), and the case's
`-allow-unregistered-dialect` is the reader's: without it a generic op of a dialect mlir-opt does not register is refused at the
token after its name, as Parser.cpp:1541-1553 refuses it (`operation being parsed with an unregistered dialect. If this is
intended, please use -allow-unregistered-dialect with the MLIR tool used`; since P7 `arbace.repr.mlir.builtin/*allow-unregistered-dialect*`,
the reader's one flag as MLIRContext has one, which also makes OpaqueAttr::verify and OpaqueType::verify refuse an unregistered
dialect's symbol; P5's `arbace.repr.mlir.generic/*allow-unregistered*` before, bound by `our-print` from the case's flags). The 17 VCIX sections (Target/LLVMIR/vcix-rv32.mlir, written for mlir-translate) and
IR/invalid-unregistered.mlir#0 now pass in both judges as both rejecting, at mlir-opt's line and column.

**The IR mlir-opt holds** (queue 633, E1i; doc/mlir/OPS-E1.md, "E1i", DECISION 633-E1-34): both judges print, not the reader's
forms, but the IR mlir-opt holds once its parse and verifier have run (`arbace.mlir.held-ir/held`, called by `our-print`): the parse's
resolution (track M's `arbace.mlir.verify/build`: finalize's `use of undeclared SSA value name`, the ODS half's parse-time checks)
may reject the section, a verdict as the reader's own errors are (4. above); the ops' creation drops an inherent attribute that
setInherentAttr's `dyn_cast_or_null` rejects (track K's `verify-ods/stored?`); the verifier's side effects are applied
(`asm/register-verify-effect!`: the YAML Linalg ops' `linalg.memoized_indexing_maps`, which the generic print shows and the named ops'
custom print elides).

**Paths**: mlir-opt's diagnostics name the case by the absolute path of the Mac's run (`/.../mlir-oracle/cases/c00042.mlir:3:5:
error: ...`); `first-error` keeps `L:C: message`, and both judges refuse to record a reason that names a case's path (the bytecode
judge takes its reasons through the same function). The outputs `g.out` and `c.out` name no path: no case of the record prints a
location (`--mlir-print-debuginfo` is not among the flags).

Rows go in `test/mlir/oracle-results.edn` (`[ID RESULT REASON]`, RESULT `:pass`, `:fail`, `:not-read` or `:expected-error`) with
`--record`, and a plain run compares with it: since P5 the run's rows, written as `--record` writes them
(`oracle-canonical/record-text`), against the record **byte for byte**, header and all, as verify-ods and preds check theirs
(`check-record!`: the first line that differs, by number and both texts), then a recorded `:pass` that does not pass now and a
`:fail` outside every class by name. Before P5 a plain run compared only the recorded `:pass` rows, and six rows that went from
`:expected-error` to `:pass` after E1g kept the stale record "ok" (the coordinator's finding, 2026-12-08). The record exists only for the real oracle: the self-test writes `.tmp/mlir-oracle/selftest/oracle-results.edn`,
labelled SELF-TEST in its header.

### Controls

`test/mlir/controls-oracle.edn` (data, GTS81 (a)), judged from the same record: `:cross` (a case's print against another case's
mlir-opt print) must fail; `:mutate-use` (the case's print with its first value use replaced once by another name) against its own
reference must fail; `:same` must pass. Since P4 also `:token` (one token of the print changed, `oracle-canonical/change-token`:
an alias definition's integer, a resource blob's bytes) and `:full-registry` (the case printed with the pin's registry, its test
library: IR/attribute.mlir#0's `<{attr = 3 : i32}>` against the stock `{attr = 3 : i32}`), which must fail, and checks on an alias
case, a resource case and a test-dialect case, which pass: 20 controls and checks. The canonical judge's are
`controls-oracle-canonical.edn` (15, P4's `:full-registry` on IR/traits.mlir#58's getAsmResultNames). Since P5 two more kinds:
`:broken` (the case, which passes, printed with RULES broken through `oracle-canonical/with-broken`: `ap/*broken*`,
`asm/*broken*` and the judge's own `*broken*`, judged by `judge-case` against its own record: must fail), one for each of P5's
printer fixes and for the registry (`:allow-unregistered` on Target/LLVMIR/vcix-rv32.mlir#0; generic also `:full-registry` on
#1); and `:record` (the run's own record text with ROW's result swapped or a character added to its reason: the byte-for-byte
comparison must find it different). Since E1i also `:model-off` (the case printed with one model of the IR mlir-opt holds turned
off, `held-ir/call-with-off`: `:resolve`, `:inherent-kind`, `:verify-effects`, and in the canonical judge
`:default-dialect-foreach`, the reader's and printer's old default dialect of transform.foreach's region), which must fail, with a
check that passes for each. Now 38 generic (10 `:broken`, 2 `:record`, 3 `:model-off`) and 35 canonical (12 `:broken`, 2
`:record`, 3 `:model-off`). On the user's record every control fails as it must and every check passes. A control whose cases are
not read in a run is "left", with its reason (a `:model-off` control runs whatever its subject's row).

## The self-test, without a Mac (`bin/repr-mlir oracle selftest [--full]`)

Labelled SELF-TEST in its pin, results header, `env.txt` (`kind: selftest`) and every message; ingest and judge refuse to mix it
with the oracle (shown: `ingest` of its tarball without `--self-test` is refused; `judge` finds no record and exits 3).

1. `run.sh` under `busybox sh` with a stub `mlir-opt` (written by the verb into `.tmp/mlir-oracle/selftest/stub/`: a version line,
   else the input file echoed; case `c00007` sleeps 5 s under a 2 s limit): the 23.0 version refused; the `timeout` rc recorded by both
   the perl and the shell watchdog; the pack, ingest and pin checked. `--limit 200` by default, all 7,523 cases with `--full`.
2. Synthetic results (`oracle-tool selftest`): for each case our reader reads, our generic print renamed by an **independent**
   implementation (regexps over the text outside string literals, a global first-appearance map: `%0`, `^bb0`) and wrapped in the
   implicit module; for the others exit status 1 and an error line. Ingested with `--self-test`, judged with `--self-test --record`.
   Since P4 the stub's outputs are ML7's own prints in both modes (`g.out` generic, `c.out` canonical; the judges' plumbing, the
   pin, the classes and the controls are what the self-test proves: the print is judged by the user's record).
3. Result, 2026-12-08: 7,523 cases, **198 pass** (124 compared and equal, 74 both reject), 7,325 not read (custom syntax: the reader's
   state), 0 fail; controls: 4 `:cross` and 6 `:mutate-use` fail as they must, 4 `:same` pass. The negative controls of the checks
   themselves: a results tarball with one byte of one file changed is refused by `SHA256SUMS`; the same changed file unpacked in the
   self-test directory made `judge` report `was :pass, now :fail: Dialect/Affine/loop-tiling.mlir#11` (before ingest unpacked into a
   side directory: it was a bug, fixed, and the case proved the judge catches a changed print).

Nothing about mlir-opt's real output is claimed: no real print was seen. In particular the judge's assumptions about the shape of
mlir-opt's generic print (the module wrapper, an empty module, `%0:2` result groups and `%0#1` uses, regions as `({` newline) are
those of the generic form in the sources (`mlir/lib/IR/AsmPrinter.cpp`) and of the samples in the corpus.

## 23.1.7 versus the pin

None found. The class `:version-23.1.7` exists in both class files, empty: on the user's record (Homebrew's 23.1.7, 2026-12-08)
every difference from our prints is explained by the 23.1.5 sources themselves (each class's `:why` cites the pin's file and lines);
none needed the release diff. A member is added by id only when the 23.1.5 -> 23.1.7 diff proves it (the commit, or the file's
lines in both).

## What is left

- The user's run is in (2026-12-08; its pack on oracle-packs, 633-G1) and both text judges are recorded (P4): generic 5,325 pass,
  571 fail, 1,627 expected-error; canonical 5,817 pass, 79 fail, 1,627 expected-error; 0 unclassed. After P5 (doc/mlir/OPS-P.md,
  "P5": the printer's gaps and the VCIX registration closed) generic 5,714 pass, 189 fail, 1,620 expected-error; canonical 5,899
  pass, 4 fail, 1,620 expected-error; 0 unclassed; what failed was the reader's, E1i's four classes. After E1i (doc/mlir/OPS-E1.md,
  "E1i": the IR mlir-opt holds; the memoized Linalg maps, transform.foreach's default dialect, the undeclared value, the inherent
  attribute's kind) both judges have no failure: generic 5,980 pass, 0 fail, 1,543 expected-error; canonical 5,980 pass, 0 fail,
  1,543 expected-error; 0 unclassed (2026-12-09, P5 and E1i combined on mlir2-E1-ops); the classes left are the judge's own
  (`:oracle-rejects`, `:oracle-timeout`, `:version-23.1.7`, `:reader-rejects`, `:printer-fails`), none holding a row.
- Canonical mode's use: since queue 633's P3 `bin/repr-mlir oracle judge --canonical` judges ML7's canonical print against the
  `c.out` files, byte for byte (doc/mlir/OPS-P.md, "P3", DECISION 633-P7; its rows `test/mlir/oracle-canonical-results.edn`).
- The 1,836 sections that need `mlir/test/lib`: a pinned build with the test library, a later DECISION as the census says.
- A gate step is not added (the record is the user's, by hand); `oracle judge` exits 3 until a record is ingested. When one exists
  the step is `bin/repr-mlir oracle judge` (seconds on the tools' host), its inputs the record, the pin, the classes and the controls.

## The bundle v2: bytecode (queue 633, L6)

As built on `mlir2-L-bytecode`, 2026-12-08 (the decisions in doc/mlir/BYTECODE.md §13). MLIR's own bytes as the judge of
repr/mlir's bytecode writer and reader: the bundle v2 adds, for each case mlir-opt parses, its bytecode at three versions and
mlir-opt's reading of each file. Nothing here runs an mlir-opt: the judge reads the user's record, and until it exists the
self-test runs the chain with a stub that emits our own writer's bytes.

**The bundle.** `bin/repr-mlir oracle pack` writes both bundles from one stage, the same cases and `manifest.tsv`:
`mlir-oracle-bundle.tar.xz` (v1: `bin/lib/repr-mlir/oracle-run.sh` and `oracle-README.txt`, G's, unchanged) and
`mlir-oracle-bundle-v2.tar.xz` (`bin/lib/repr-mlir/oracle-run-v2.sh` and `oracle-README-v2.txt` as `run.sh` and `README.txt`, the
cases hard-linked from the stage, `VERSION` with a `bundle: v2` line), each deterministic (packed twice, the same bytes). Either's
results ingest against the stage, whose manifest both carry. v2's `run.sh` makes v1's runs `g` and `c` exactly as v1's (the same
command lines, files and layout: G's judge reads them unchanged), then for each case whose `g` run exited 0:

| mode | the run (from the bundle's directory) |
|---|---|
| `bd` | `mlir-opt FLAGS --emit-bytecode cases/cNNNNN.mlir` (the default version: 6 at 23.1.x, Encoding.h's `kVersion`) |
| `b5`, `b0` | the same with `--emit-bytecode-version=5`, `=0` |
| `rd`, `r5`, `r0` | `mlir-opt FLAGS --mlir-print-op-generic mlir-oracle-results/cNNNNN.bX.out`: mlir-opt reading its own bytes back |

A `b` run's `.out` is the bytecode. A bytecode run of a case whose `g` run failed, and the read-back of a `b` run that failed,
record the exit status `skipped` (no run, a reason in the `.err`). The bytecode runs pass the case's relative path,
`cases/cNNNNN.mlir`: the name the file's locations carry (no path of the user's machine in the record; the judge locates the forms
in that buffer). `env.txt` gains `bundle: v2` and `runs: g c bd rd b5 r5 b0 r0`; `--text-only` makes v1's runs alone (`runs: g
c`); `--cases FILE` (a manifest id a line) runs those cases alone (the self-test's; refused with `--force`, which would remove the
others' results). The resume, the time limit (`timeout`), the version check (23.1.x only, else `--force`) and the packing are
v1's.

**As packed** (L7, 2026-12-08, from `mlir2-L-bytecode` f8b5de6b5, mlir2-1208 89a108b3f merged; `bin/repr-mlir oracle pack` run
twice, each bundle the same bytes both times): v2 `mlir-oracle-bundle-v2.tar.xz`, 1,174,020 bytes, SHA-256
`f17ae3276b4ea44e0a331960be1eae40d1e8ebcfa7a4d4e144ad401e00d6cb33`; v1 `mlir-oracle-bundle.tar.xz`, 1,172,840 bytes, SHA-256
`c1faa335ed97ba4b4a99eca90236a490deca67301bec3951573980f03c91c68a`; manifest SHA-256
`04b7ca89b0fa27ecbd6ed972e3a4a83b9386f9b05dcc9d3eac4970c60617cf5b`, 7,523 cases. The same as L6's (e3bde2a86) and as the main
session's from mlir2-1208 89a108b3f: L7 changed our writer, the bytecode check and the judge, none of the bundle's inputs (run.sh
v1 and v2, the READMEs, the stage: the core tier's sections, read-samples.mlir and oracle-samples.mlir). A record of either
bundle is judged by the judge of the tree that reads it.

**The added runs.** 6 a parsed case. mlir-opt parses about 5,100 to 7,100 of the 7,523 cases, an estimate: 5,087 expect no error,
and our reader reads and locates 7,100 (the `--full` self-test's stub data); the real count is the record's. So 30,500 to 42,600
runs beside v1's 15,046, 45,600 to 57,700 in all, about three and a half times v1's. The README v2's estimate: 10 minutes to an
hour at the default `-j 4`, 5 to 30 at `-j 8`, at 0.05 to 0.3 s a run (mlir-opt's start, the unknown, as v1's). Measured sizes in
the self-test below.

**Ingest** checks each run `env.txt`'s `runs:` names (v1's `g c` when it names none): one `.rc` a case each, with its `.out` and
`.err`; the pin gains `:bundle`, `:runs` and the `bd` runs' exit statuses. (Fixed at L6: the pin read `env.txt` from the side
directory after its move, so its host, times and run.sh fields were empty.)

**The judge**, `bin/repr-mlir oracle judge --bytecode [--record] [--self-test]` (`make mlir-oracle-judge-bytecode`;
`bin/lib/repr-mlir/oracle-bytecode.bash`, `arbace.mlir.oracle-bytecode`; one dispatch line in `oracle_judge`), from the record
alone, a process a thousand cases of the record (at most 8, `ORACLE_BC_SHARDS`), one after another, each case once for each
bytecode run of the record; rows `bc-default/ID`, `bc-v5/ID`, `bc-v0/ID`:

- the case as mlir-opt holds it after the parse (`held`, then `located`):
  - our reader's forms as mlir-opt holds them, E1i's `arbace.mlir.held-ir/held` since L10 (under the stock registry): the
    parse's resolution (its error a refusal: `:rejected` when mlir-opt rejects the text too, else a failure), the ops' creation
    (setInherentAttr's `dyn_cast_or_null` drops an inherent attribute of another kind), the verifier's side effects (the YAML
    Linalg ops' `linalg.memoized_indexing_maps`, mlir-linalg-ods-yaml-gen.cpp:621-636; L9's own model of them before);
  - aliases resolved;
  - the implicit module, unless `--no-implicit-module` (then the op itself is the root, L9);
  - the parser's locations in the buffer `cases/cNNNNN.mlir` (`arbace.repr.mlir.asmprinter/add-locs`; Parser.cpp's
    `parseSourceFile`): a block argument at its name, the implicit module at 0:0, an op at its name's token (Parser.cpp:1529,
    :2085, :2181; the first result's token, :1263, places only errors), and linalg's built regions at UnknownLoc or at their
    operands' locations, by the op that builds them (LinalgOps.cpp's fillStructuredOpRegion, buildIdentityRegion,
    addBodyWithPayloadOp). L9 found the two rules in the user's record and modelled them in the judge (`at-op-name`,
    `built-locs`); L10 moved them into add-locs, P's, so that its other callers (the debuginfo print, mliri's rv-table) have them;
  - the file metadata;
  - mlir-opt's stock registry (`arbace.repr.mlir.bytecode-dialects/*stock*`): Homebrew's mlir-opt has no mlir/test/lib, so the
    ODS operations of its .td files are unregistered and the test dialect has no bytecode interface (doc/mlir/BYTECODE.md §16);
- **write**: our writer's bytes of it at the run's version, the producer `MLIR` and mlir-opt's version (`env.txt`;
  `MlirOptMain.cpp`'s default `BytecodeWriterConfig`), against mlir-opt's, byte for byte (the reason names the offset); since L7
  our writer writes the use-list orders of the parse's in-memory order (doc/mlir/BYTECODE.md §14, DECISION 633-L16), and where the
  bytes differ at version 3 or more and mlir-opt's file gives other use-lists than that model, the reason says so (`(use-list
  orders differ: N of M values (first KEY: OURS against THEIRS))`, each value's uses head first as `[owner-op operand]`, the ops
  numbered in pre-order);
- **read**: our reader of mlir-opt's bytes, to the same normal form as those forms (`arbace.repr.mlir.bytecode/normal-form`) and
  the same resources; below version 5 a difference the version makes is named as such (`lost at version 0`: our own bytes of the
  case at that version read back to the same forms as mlir-opt's, and at version 5 to the case's own; BytecodeWriter.cpp writes no
  native property below 5);
- **again**: our writer of what our reader read (its layer: version, producer, use-list orders) to mlir-opt's bytes again.

`:pass` when the three hold, else `:fail` with the failing ones (`write: ...; read: ...; again: ...`); `:rejected` (mlir-opt rejects
the text: no bytecode; G's level judges it; since L11 checked first, with `; ours too: ...` when our text reader rejects it as well)
and `:not-read` (our text reader does not read a case mlir-opt reads) are no verdict; a `b` run that fails is `:pass` when our
writer refuses too (`both refuse`). Since L11 a read that differs or fails names mlir-opt's own read of the same bytes beside it
(`their-read`: the read-back run `rd`, `r5` or `r0`, `mlir-opt FLAGS --mlir-print-op-generic`): `, as mlir-opt's own read of the
bytes prints them (rX)` when our generic print of what we read equals that run's output byte for byte, `... fails (rX)` when both
fail with the same error (ours the reader's, or the verifier's after the read, track M's `first-failure`, as BytecodeReader.cpp:2445
verifies). A by-design class requires that evidence in its `:match`. MLIR's own round trip, each `r` print against the `g` print
text for text, is counted beside (no row). Classes `test/mlir/divergences-oracle-bytecode.edn`, matched on "ID REASON" so that a
class can name a version: `:oracle-timeout`, `:props-below-v5` (by design, the `lost at version 0` reasons with mlir-opt's own
read beside, since L11),
`:version-23.1.7` (empty), and since L9, from the user's record, `:distinct-across-textual-entries` and `:unreadable-by-both` (by
design, since L11 on the same evidence), the deferred `:verifier-after-read-unported` (L11: mlir-opt's read fails the verifier
after the parse, ours has no port of that verifier yet; owner E1); the deferred `:textual-print` (P's printer) closed by P6 at L9's last step, `:inherent-attr-of-another-kind` by held-ir at L10. L6's deferred `:use-list-orders`, 633-L5's
consequence, was dropped at L7: the orders are modelled (633-L16), and a difference is a row to look at. Controls `test/mlir/controls-oracle-bytecode.edn`, on Arbace's samples: `:flip-byte` (one byte of mlir-opt's
file changed: the middle, in the producer string, the last), `:foreign-write` (a section's forms written against another's bytes,
and the default version's against version 0's of the same section), `:foreign-read` (another section's bytes read against a
section's forms) and, since L7, `:foreign-order` (in mlir-opt's place, our writer's bytes of `samples/oracle-samples.mlir#3` with
`%outer`'s use-list reversed: the write check must fail and name the use-list orders) must fail; `:same` must pass; a control that cannot run (its subject not read, its bytes not in the record) is a
problem too. Since L8, `:stock-reason`: a `:rejected` row whose text writes an op of mlir/test/lib in its custom form says why
(`; why: `, Homebrew's mlir-opt does not register it), and the summary counts such rows apart with no verdict. Its check is on
scalable-pack-consumer-fusion.mlir#0. Its control takes IR/invalid.mlir#3's rejection, a parser's error, and must not claim that
cause. Since L9, `:broken`: a subject judged against its own bytes with switches of the judge's model, the writer, the reader and
the dialects (`*broken*`), each undoing one of L9's findings. It must fail, and a `:same` check of its subject must pass (13
controls and 12 checks; the table is in doc/mlir/BYTECODE.md §16). The control and check whose subject expects errors run on the
user's record alone: the stub writes no bytes for such a case. Rows go to `test/mlir/oracle-bytecode-results.edn` with `--record` (the real oracle's only; the
self-test's are in `.tmp/mlir-oracle/selftest-bytecode/`). A plain run holds every row to the record, its result and its reason
(since L9, after the merge of mlir2-1208 9b3c69451 changed every rejected row's reason and the plain run still said ok: before,
only a `:pass` that no longer passed and a row not recorded were problems). The self-test's step g2 is its control: one row of the
self-test's record changed, the plain judge must report it. Without a record
with bytecode runs it exits 3. `--only RE` (L9) judges the cases whose manifest id RE finds, held to their rows of the record
alone. It refuses `--record`.

**The self-test's bytecode part** (`oracle selftest`, after its run.sh part, before its synthetic part; LABELLED SELF-TEST in
every line, the record's `kind: selftest`): the manifest's first 200 cases and Arbace's 16 samples (`--full`: all 7,523).
`oracle-bytecode prep` writes the stub's data: for each case our reader reads, synthetic text prints made as G's synthetic part
makes them (`synthetic-rename`, `wrap-module`) and our writer's bytes at each version with the producer MLIR23.1.7 (under the
stock registry); the stub `mlir-opt` prints them, and a read-back prints our reader's read of those bytes, generic, as their-read
prints ours (L11: `cNNNNN.bX.back.*`; else the case's synthetic generic print), so the self-test's by-design rows carry their
evidence by construction (no verifier after the stub's read). A control or check whose subject our writer refuses
(print-unsafe-null-operand#0) runs on the user's record alone, as one whose subject expects errors. A case that expects
errors (the manifest's `expects-errors`) the stub rejects, exit 1, as mlir-opt rejects those its parser or verifier reports: our
text reader does not verify, so it reads invalid IR that mlir-opt never writes (the second `--full` self-test, which accepted
them, failed 27 such cases at two or three versions each: a value's uses of different types, a hex float out of range, a symbol
with results, `transform.test_produce_param`'s custom form that Homebrew's mlir-opt cannot parse, ...); the expects-errors cases
whose errors are a pass's, which mlir-opt parses, are judged by the user's record alone. Since L7 the stub also rejects a case that writes an
operation of mlir/test/lib in its custom form (`stock-unknown-custom`: Homebrew's mlir-opt has none of them and rejects the text,
`custom op 'NAME' is unknown`): the first `--full` self-test after mlir2-1208 89a108b3f, whose read level reads five more cases,
failed them (Dialect/Linalg/scalable-pack-consumer-fusion.mlir #0, #1, #2, #4 and transform-tile-and-fuse-pack-unpack.mlir#2:
transform.test.fuse_consumer's and fuse_consumer_using_slice's native properties, written under the stock registry as an
unregistered op's, as no mlir-opt writes them; with or without the use-list orders). Then, under busybox sh: run.sh v2 refuses
a 23.0.4 stub; one `b5` run sleeping past a 2 s limit is recorded `timeout` and its read-back `skipped`; the resume (three cases'
version-0 runs removed, run.sh again: the same `SHA256SUMS` but `env.txt`'s); `--text-only` (20 cases, 40 runs, `runs: g c`);
ingest; `judge --bytecode --self-test --record` with its controls and checks (11 at L6, 14 at L7, 16 at L8, 41 at L9, the two
whose subject expects errors skipped); and one byte (offset 40) of an unpacked `.bd.out` changed: its row must fail (`write: bytes
differ at 40`). Since L9 a last step runs the real record's path when the pinned record is unpacked (`.tmp/mlir-oracle/results`,
`env.txt`'s `kind: oracle`): `oracle judge --bytecode --only '^samples/'`, not `--self-test`, so the pin's check, the work
directory, the rows and the judgment against `test/mlir/oracle-bytecode-results.edn` all run. It must print `oracle judge
--bytecode: ok`. Without the record it says so and goes on. (Before the coordinator's fix, line 37's `[ -n "$self" ] && ...`
ended that path under `set -e`.)

**Measured** (2026-12-08, L7: the worktree m2-l at f8b5de6b5 with the stub's custom-form rule, mlir2-1208 89a108b3f merged; the
self-test on HOST's arm64, every process under `GOMEMLIMIT=2500MiB`; SELF-TEST figures, Arbace's own text and bytes in mlir-opt's
place, not an oracle record; L6's at e3bde2a86 in git):

| | default (216 cases) | `--full` (7,523 cases) |
|---|---|---|
| `oracle selftest`, every part (P3's canonical part among them) | 313.92 s, peak 2,525,760 KiB | 860.38 s, peak 2,587,708 KiB |
| run.sh v2 under busybox sh, `-j 4` | 3.94 s, peak 78,264 KiB | 1 min 8.67 s, peak 973,872 KiB |
| cases our reader reads; of them rejected by the stub (they expect errors; a test op's custom form); written | 216; 10, 0; 206 | 7,109; 2,022, 10; 5,077 |
| the results unpacked | 14,504 KiB in 5,186 files | 514,544 KiB in 180,554 files |
| the results packed (`mlir-oracle-results.tar.xz`) | 160,208 bytes | 8,370,112 bytes |
| the bytecode among them | 310,398 bytes in 614 files | 10,917,205 bytes in 15,224 files |
| the `bd` runs' exit statuses | 0=205, 1=1, skipped=10 | 0=5,075, 1=2, skipped=2,446 |
| `bc-default` | 206 pass, 10 rejected | 5,077 pass, 2,033 rejected, 413 not read |
| `bc-v5` | 205 pass, 1 fail (`:oracle-timeout`), 10 rejected | 5,076 pass, 1 fail (`:oracle-timeout`), 2,033 rejected, 413 not read |
| `bc-v0` | 203 pass, 3 fail (`:props-below-v5`), 10 rejected | 5,005 pass, 72 fail (`:props-below-v5`), 2,033 rejected, 413 not read |
| MLIR's own round trip, the `rd`, `r5`, `r0` prints equal to `g`'s | 205, 204, 205 | 5,075, 5,074, 5,075 |
| controls and checks | the 10 controls fail, the 4 checks pass, as they must | the same |
| one byte changed (40 of oracle-samples#1's `.bd.out`) | `write: bytes differ at 40 ..., in section AttrTypeOffset (3)` | the same |

A `bd` run that exits 1 is a case our writer refuses too (`both refuse`, a pass: `samples/read-samples.mlir#9`'s undefined value
among them); the 2,033 rejected are the 2,022 cases that expect errors, the 10 that write a test op in its custom form and
`IR/invalid-locations.mlir#14`, whose undefined location alias our writer refuses when it locates the forms. The bundle v2's
results from the user's machine should be of the same order: about 10 MB packed, 500 MB unpacked while run.sh runs.

**The user's record, judged** (L9, 2026-12-08, recorded again 2026-12-09 on mlir2-1208 60981d63b merged, held byte for byte on
3280daa76 merged, recorded again on b255e4f84 merged with P6's patch and at L10 on 64fe35cc6 merged; doc/mlir/BYTECODE.md §16, §17). The record is Homebrew's mlir-opt 23.1.7 on Darwin arm64, the bundle v2, 7,523 cases, pinned at a734cb112 (test/mlir/oracle-pin.edn; the pack `mlir-oracle-results-llvm-23.1.7` on
oracle-packs, 633-G1). `oracle judge --bytecode --record` wrote `test/mlir/oracle-bytecode-results.edn`, 22,569 rows:

| run | pass | fail (classed) | rejected | not read |
|---|---|---|---|---|
| `bc-default` | 5,381 | 3 | 2,139 | 0 |
| `bc-v5` | 5,381 | 3 | 2,139 | 0 |
| `bc-v0` | 5,307 | 77 | 2,139 | 0 |

(Before L11: 1,653 rejected and 486 not read a run. The 486 were texts mlir-opt rejects too, judged before its rejection was
looked at: 484 our text reader's same rejection, 2 not one operation under --no-implicit-module; doc/mlir/BYTECODE.md §18.)

The 83 failing rows by class (L11, each by-design row with mlir-opt's own read of the same bytes beside it):
- `:props-below-v5`: 73.
- `:distinct-across-textual-entries`: 6 (two cases).
- `:unreadable-by-both`: 3.
- `:verifier-after-read-unported` (deferred, E1): 1, Target/LLVMIR/ptr.mlir#0 `bc-v0`.
- None unclassed, and none in `:version-23.1.7`.

The first record's `:textual-print` class (30 rows, ten cases: the textual fallback's print of a dialect attribute or type) is
closed. P5's printer (mlir2-P-print f4e8d4d25, in 60981d63b) fixed three cases, nine rows; the `bc-v0` row of one of them,
Target/LLVMIR/ptr.mlir#0, still fails as `:props-below-v5`. P6's `asmprinter/standalone-text` (bd3e0b1f0, in b255e4f84), which
the writer's textual entry prints since L9's last step (P's patch), fixed the other seven cases' 21 rows. With M5 (in 7d8081b9b)
our reader rejects Dialect/LLVMIR/nvvm-target-invalid.mlir#1 as mlir-opt does: 3 rows from rejected to not read. At L10 the
judge holds the IR as held-ir does: Dialect/LLVMIR/inlining.mlir#2's 3 rows pass, and `:inherent-attr-of-another-kind` is
closed. Six cases that mlir-opt rejects (they
expect errors) moved from rejected to not read with the merge of mlir2-1208 9b3c69451,
whose reader now rejects them too: Dialect/LLVMIR/tbaa-invalid.mlir#2 and IR/invalid-file-metadata.mlir #6 to #10. Of the
rejected rows, 45 (15 cases) write a test op in its custom form, and 51 (17 cases) write an op of VCIX, which the stock
registry does not load, in a case without --allow-unregistered-dialect. MLIR's own round trip differs on 75 cases at `b0`, with 2 unread;
on 2 at `b5` and `bd`, with 1 unread. Every control and check holds on the record: 49 (L10's inherent-drop pair among them), the two whose subject expects errors among
them, the VCIX pair and the textual fallback's two pairs (`:textual-raw`, P6's `:standalone-raw`) among them.

**What is left (bytecode).** L10 closed `:inherent-attr-of-another-kind` (held-ir's `created-forms`, its 3 rows pass). L11 opened
`:verifier-after-read-unported` (1 row, E1's port of PtrDialect.cpp:147-165's verifyAtomicMemOp). The other failing rows are by
design (`:props-below-v5`, `:distinct-across-textual-entries`, `:unreadable-by-both`), each on mlir-opt's own read of the same
bytes; the user's rulings 633-D20 (a) and 633-D21 (a) make them and the `:rejected` rows `:na` (D's change to the classes). A
record of a later mlir-opt is judged by the same verbs. A difference the 23.1.5 -> 23.1.7 diff of mlir/ explains goes into `:version-23.1.7`, and only then.
