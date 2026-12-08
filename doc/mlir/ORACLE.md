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

## Judge

`bin/repr-mlir oracle judge [--record]` reads the record alone; no mlir-opt runs. For each manifest case, in order:

1. Our reader (`arbace.repr.mlir/read-section`) reads the case text. A custom form: **`:not-read`** (no verdict, not a failure, the
   reason names the operation). A reader error with mlir-opt's run: see 4.
2. No result for the case, or `timeout`: `:fail` (classes `:oracle-timeout`).
3. mlir-opt exited 0 and we read it: our generic print (`arbace.repr.mlir.print/section-text`) against mlir-opt's `g.out`, after the
   normalisations below: `:pass`, or `:fail` with the first differing normalised line, `line N: ours ... | theirs ...`. mlir-opt
   exited 0 and we reject: `:fail` (`we reject what mlir-opt reads: line:col: message`, class `:reader-rejects`).
4. mlir-opt exited non-zero: if we reject too, `:pass` (`both reject`, with its first error); if we read it and the section expects
   errors, **`:expected-error`** (recorded as such: not a failure; mlir-opt's exit status and first error in the reason); if we read it
   and the section does not expect errors, `:fail` (`mlir-opt rejects, we read it`, class `:oracle-rejects`).

The normalisations, all of them, applied to both texts (`arbace.mlir.oracle/normal`), each with its reason:

- **Final newlines** trimmed (`trim-end`): mlir-opt ends its output with one newline, our print may not.
- **The implicit module** (`unwrap`): when mlir-opt's output is `"builtin.module"() ({` ... `}) : () -> ()` and our print is not itself
  one top-level `builtin.module` op, the first and last lines are dropped and the body dedented by two spaces. mlir-opt wraps its input
  in a module unless the input is one module op. An empty body that mlir-opt prints with an entry-block label `^bb0:` is taken as empty
  (a case where the real print is not known here: **unverified**, to be confirmed by the record).
- **Alpha-renaming of SSA values and blocks** (`rename`): the text is lexed (`arbace.repr.mlir.lex`, so strings and dialect bodies are
  not touched); a value defined (the results before `=` of a line's first token, block arguments in `^bb(...)`) is renamed `%vN` by
  order of definition over the whole text, a block `^bN` by order of first mention in its region; a use takes the innermost scope's
  name; a `{` followed by a newline opens a region scope (its definitions end at its `}`), any other `{` is a dictionary and opens none
  (mlir-opt reuses names in sibling regions as `%0` again, a source may reuse `%a`: scopes make both the same); a use before any
  definition (a graph region, a branch to a later block) is entered in the current scope and the definition finds it. `%x#2`'s `#2` stays.
  Done by scopes and not by a global map so that a name reused in sibling regions is two values, as in the print of mlir-opt.

Nothing else is normalised. Differences that remain and are expected to show in the record, and will be classed, not hidden:
alias hoisting (`#map = ...` lines that mlir-opt makes for dialect attributes and locations, ours not), explicit `loc(...)`
that mlir-opt drops without `--mlir-print-debuginfo`, an explicit entry-block label, attribute spellings (`dense<...>`, floats), and
custom-syntax prints (canonical mode is recorded, not judged: ML4's reference). `divergences-oracle.edn` has the classes that follow
from the judge's rules, goi's format; the others wait for the record (DECISION for the main session, when the record is in).

Rows go in `test/mlir/oracle-results.edn` (`[ID RESULT REASON]`, RESULT `:pass`, `:fail`, `:not-read` or `:expected-error`) with
`--record`, and a plain run compares with it: a recorded `:pass` that does not pass now, a case not recorded, a `:fail` outside
every class. The record exists only for the real oracle: the self-test writes `.tmp/mlir-oracle/selftest/oracle-results.edn`,
labelled SELF-TEST in its header.

### Controls

`test/mlir/controls-oracle.edn` (data, GTS81 (a)), judged from the same record: `:cross` (a case's print against another case's
mlir-opt print) must fail; `:mutate-use` (the case's print with its first value use replaced once by another name: what an
alpha-renaming must not hide) against its own reference must fail; `:same` must pass. 14 controls on Arbace's own samples; a control
whose cases are not read in a run is "left", with its reason.

## The self-test, without a Mac (`bin/repr-mlir oracle selftest [--full]`)

Labelled SELF-TEST in its pin, results header, `env.txt` (`kind: selftest`) and every message; ingest and judge refuse to mix it
with the oracle (shown: `ingest` of its tarball without `--self-test` is refused; `judge` finds no record and exits 3).

1. `run.sh` under `busybox sh` with a stub `mlir-opt` (written by the verb into `.tmp/mlir-oracle/selftest/stub/`: a version line,
   else the input file echoed; case `c00007` sleeps 5 s under a 2 s limit): the 23.0 version refused; the `timeout` rc recorded by both
   the perl and the shell watchdog; the pack, ingest and pin checked. `--limit 200` by default, all 7,523 cases with `--full`.
2. Synthetic results (`oracle-tool selftest`): for each case our reader reads, our generic print renamed by an **independent**
   implementation (regexps over the text outside string literals, a global first-appearance map: `%0`, `^bb0`) and wrapped in the
   implicit module; for the others exit status 1 and an error line. Ingested with `--self-test`, judged with `--self-test --record`.
3. Result, 2026-12-08: 7,523 cases, **198 pass** (124 compared and equal, 74 both reject), 7,325 not read (custom syntax: the reader's
   state), 0 fail; controls: 4 `:cross` and 6 `:mutate-use` fail as they must, 4 `:same` pass. The negative controls of the checks
   themselves: a results tarball with one byte of one file changed is refused by `SHA256SUMS`; the same changed file unpacked in the
   self-test directory made `judge` report `was :pass, now :fail: Dialect/Affine/loop-tiling.mlir#11` (before ingest unpacked into a
   side directory: it was a bug, fixed, and the case proved the judge catches a changed print).

Nothing about mlir-opt's real output is claimed: no real print was seen. In particular the judge's assumptions about the shape of
mlir-opt's generic print (the module wrapper, an empty module, `%0:2` result groups and `%0#1` uses, regions as `({` newline) are
those of the generic form in the sources (`mlir/lib/IR/AsmPrinter.cpp`) and of the samples in the corpus.

## 23.1.7 versus the pin

None found, none can be: no 23.1.7 print was available. The class `:version-23.1.7` exists, empty; members are added by id once a
difference is shown by the record and the cause is confirmed in the 23.1.5 sources.

## What is left

- The user's run (`./run.sh` on the Mac), then `bin/repr-mlir oracle ingest`, `judge --record`, the classes of the real divergences.
- The decision on where the results live.
- Canonical mode's use: since queue 633's P3 `bin/repr-mlir oracle judge --canonical` judges ML7's canonical print against the
  `c.out` files, byte for byte (doc/mlir/OPS-P.md, "P3", DECISION 633-P7; its rows `test/mlir/oracle-canonical-results.edn`).
- The 1,836 sections that need `mlir/test/lib`: a pinned build with the test library, a later DECISION as the census says.
- A gate step is not added (the record is the user's, by hand); `oracle judge` exits 3 until a record is ingested. When one exists
  the step is `bin/repr-mlir oracle judge` (seconds on the tools' host), its inputs the record, the pin, the classes and the controls.
