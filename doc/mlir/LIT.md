# arbace.mlir.lit: lit's RUN-line subset, as built

Queue 631 (MLIR burst 1), track A2 (ML5; doc/mlir/MLIR-SURVEY.md, MLS9 (a), §6.2). The interpreter of the part of
lit that the suites use, in Arbace. Its first suite is `llvm/test/FileCheck` at the pin `llvmorg-23.1.5`
(`llvm-project-23.1.5.src.tar.xz`, `test/cpp/corpora.edn`); MLIR's own suite (track C) reuses it through the table of tools.

## Layout

| file | what |
| --- | --- |
| `arbace/mlir/lit.ae` | `arbace.mlir.lit`: discovery, the default substitutions, `run-test`, the reference comparison, the negative controls, `self-check`, `-main` |
| `arbace/mlir/lit/script.ae` | TestRunner's directive scan (`parse-script`: RUN, DEFINE, REDEFINE, REQUIRES, UNSUPPORTED, XFAIL, ALLOW_RETRIES, END; `\` continuations), BooleanExpression (`evaluate`), `applySubstitutions` with `%if %{ %} %else %{ %}`, `%%` |
| `arbace/mlir/lit/shell.ae` | lit's internal shell: ShUtil's lexer and parser (globs as nodes), `_executeShCmd` (`env`, `not`, `!` taken off the front, builtins `cd pushd popd export echo mkdir rm :` , processRedirects, pipes, `&&` `||` `;`, pipefail as the last failing status) over bytes |
| `arbace/mlir/lit/tools.ae` | the table of tools: `FileCheck`, `not`, `count`, `split-file` (ports), `printf`, `sed` (s, d, p, BRE and ERE), `echo`, `cat`, `cp`, `true`, `false`, `:` |
| `arbace/mlir/lit/config.ae` | a suite's configuration as data: `llvm-filecheck-suite` (lit.cfg.py's and FileCheck/lit.local.cfg's substitutions, environment, features) |
| `test/mlir/lit-host-features.edn` | the feature set of an amd64-like Linux host without GPUs, with where each comes from |
| `test/mlir/lit-self/*.txt` | Arbace's 65 tests of the lit layer, each with lit's own verdict |
| `test/mlir/lit-unit.edn` | lit's own unit cases (`ShUtil.py`, `BooleanExpression.py`) as data: 82 cases |
| `test/mlir/lit-ref/` | the reference: `run.sh` (real lit by hand), `lit.cfg.py` (a minimal site config derived from the pin's), `mkref.py`, `host-diff.sh` (split-file and count against the host's) |
| `test/mlir/lit-ref-filecheck.edn`, `lit-ref-self.edn` | lit's own results (status, RUN lines after substitution), 89 and 65 tests |
| `test/mlir/filecheck-results.edn` | the rows `[TEST RESULT REASON]`, written by `--record` |
| `test/mlir/divergences-filecheck.edn` | the classes of every non-pass row (goi's format) |
| `test/mlir/controls-filecheck.edn` | the negative controls |

An unmapped tool, or an option of a mapped one that is not ported, raises `{:refused NAME}`: the test gets the result `:refused`
and no verdict of its own (never a pass, never a fail). `bin/filecheck self-check` is the only entry point so far.

`arbace.mlir.corpus.runs` (the corpus' RUN-line classifier, queue 633 track J) reads through this layer: `script/parse-script` (option `:unterminated-ok?`), `apply-substitutions` (conditions `:first-branch`: every `%if` takes its first branch), `shell/parse` and `shell/strip-prefix` (the `env`, `not` and `!` taken off the front, which `run-pipeline` uses too).

## The tool contract

A tool is `(fn [ctx args]) -> {:exit int :stdout bytes :stderr bytes}` over byte arrays, `args` the whole argv with the name first,
`ctx` `{:cwd :env :stdin bytes ...}`; the suite's `:tools` table maps a name (path stripped) to it, and `(arbace.mlir.lit.tools/resolver suite)`
is lit's `:resolve`. `FileCheck` is `arbace.filecheck/run` found by `requiring-resolve` (A1's contract:
`(run argv {:stdin :env :cwd})` -> `{:exit :stdout :stderr}`); until it exists `FileCheck` is refused with "arbace.filecheck/run is not
available". The suite option `:filecheck :host` (`--filecheck host`) runs the host's `/usr/lib/llvm23/bin/FileCheck` as a process: a
development mode that proves the lit layer alone, never the default, never recorded (`--record` refuses it).

## The verdicts

`run-test` follows `TestRunner.executeShTest` and `lit.formats.ShTest`: REQUIRES (a missing feature: UNSUPPORTED), UNSUPPORTED, XFAIL
(PASS -> XPASS, FAIL -> XFAIL, `*` always), the script's substitutions in lit's order (the suite's, the directories', lit's defaults:
`%s %S %p %t %T %{pathsep} %basename_t %{s:basename} ... %:s %/s %{s:real}`), then every RUN line parsed and run, joined by `&&` as lit
does, in one shell environment (cwd, exported variables). The first non-zero status fails the test; a flaky pass with ALLOW_RETRIES;
a script error (no RUN line, an unterminated `RUN:` with `\`, a shell parse error, DEFINE twice, a malformed boolean expression) is
UNRESOLVED. An `InternalShellError` (an `echo` with `2>`, `env` with a builtin, `not` with nothing) fails with 127.

`bin/filecheck self-check [--record] [--only LIST] [--filecheck arbace|host] [--work DIR] [--verbose]` runs `llvm/test/FileCheck`'s 89
tests (read in place from the pin tree, `LIT_PIN_TREE`, default `$MAIN/.tmp/mlir/src/llvm-project-23.1.5.src`; the tests are not
copied) and `lit-self`'s 65, and judges:

1. every non-pass row in a class of `test/mlir/divergences-filecheck.edn` (lit-self's non-passes are its point: its rows are judged
   by lit's status, only a refused one needs a class);
2. no recorded pass failing (`filecheck-results.edn`);
3. the RUN lines after substitution and the status equal to real lit's (`lit-ref-*.edn`), per test;
4. lit's unit cases;
5. the negative controls (`controls-filecheck.edn`): a subject run against another test's check file, or with a planted wrong
   expectation, must not pass; two positive checks must; a lit-self test compared with a reference claiming another status must be
   reported different; a lit-self test whose reason names its own output's file must hold the host path as run and not as recorded;
6. no row holds a host path (below).

### No host path in a record

DECISION 633-E1-33 (queue 633, E1h). A row's REASON is lit's message, and lit names the test's files by their host paths:
`lit-self/missing-input-file.txt`'s exception, `[Errno 2] No such file or directory: 'PATH'`, held the recording checkout's work
directory (`.../worktrees/mlir-fc/.tmp/lit-filecheck/...`). The record now writes each reason with the suite's roots as the
reference spells them, `@SRC@` and `@OUT@` (`norm-text`, the function the RUN lines' comparison with real lit already used):
`'@OUT@/lit-self/Output/missing-input-file.txt.tmp.does-not-exist'`. A run whose rows (with `--record --only`, every row it would
write) hold the pin tree, the work directory or the checkout (`arbace.mlir.mliri/host-leak`, eval's check, resolved when called:
mliri is not this namespace's dependency) fails, and `--record` writes nothing; the control `path-leak-missing-input` requires that
check to see the path in the subject's reason as run and not in its row. Proof: `--record` on the shared tree and on a private
extraction (`REPR_MLIR_SRC` under the worktree's `.tmp/`, `bin/repr-mlir corpus src`), the records byte for byte equal, and so for
`bin/filecheck bench`'s (doc/mlir/FILECHECK.md, "The measure"). Rejected: eval's `@MLIR_TEST@` here (the directory is lit's
output, not MLIR's tests: the reference's `@OUT@` names it); dropping the reason's path (lit's message is the row's evidence).

Exit 0 when all hold. A1 owns the final numbers: the recorded rows are written once `arbace.filecheck` is merged
(`make filecheck-self-check-record`); the placeholder `filecheck-results.edn` is empty until then.

### Measured (the host's FileCheck, `--filecheck host`, the VM, one core of the 4)

`bin/filecheck self-check --filecheck host`: 154 tests in 1.8 s: pass 118, refused 1, unresolved 10, fail 17, unsupported 3, xfail 3, xpass 1,
flaky-pass 1; 0 status differences and 0 RUN-line differences against lit's own; 82 unit cases, 0 failing; 6 controls and 3 positive
checks as they must. The one refused: `lit-self/missing-tool-fails.txt` (`:unmapped-tool-by-design`). All 89 FileCheck tests pass.
`--filecheck arbace` today: the tests that run FileCheck are refused for the missing `arbace.filecheck/run`, so the self-check fails there until A1 merges.

## The reference

Real lit (the host's `/usr/lib/llvm23/bin/lit`, 23.1.7, python 3.14) run by hand over a copy of `llvm/test/FileCheck` and of `test/mlir/lit-self`
with a minimal site configuration (`test/mlir/lit-ref/lit.cfg.py`: the pin's `llvm/test/lit.cfg.py` reduced to the substitutions and tools these
suites use, the features of `lit-host-features.edn`): `test/mlir/lit-ref/run.sh PIN_TREE WORK` (`lit -a -o json`, the per-RUN "# RUN: at line N"
texts, `@SRC@` and `@OUT@` for the two roots). It finds 89 tests in FileCheck (not 90) and all pass; `lit-self`'s 65 give lit's own
mix (29 pass, 18 fail, 10 unresolved, 3 unsupported, 3 xfail, 1 xpass, 1 flakypass). Recorded as data: `lit-ref-filecheck.edn`, `lit-ref-self.edn`.

### 23.1.7 against the pin

The pin is 23.1.5, the host's lit 23.1.7. The python of lit's `llvm/utils/lit/lit` in the pin tree and in the host's package: `diff -r`
shows no difference but `__init__.py`'s version. split-file and count: the pin's sources read (`split-file.cpp`, `count.c`) and the port checked against the host's
binaries (23.1.7) by hand, `test/mlir/lit-ref/host-diff.sh WORK`: split-file on 20 inputs by 3 modes (60 cases, the part tree, the status and the
messages equal after the fixes of this run: `fatal` keeps the errors printed before it; `..` in a part name made as `create_directories` does; a part
named as an existing directory is LLVM's "IO failure" exit 1), count on 7 inputs by 12 argument lists (84 cases, status, stdout, stderr equal;
`-1` printed as unsigned 64 bits). `not`: lit takes it off the front itself (`_executeShCmd`), so the binary matters only under `env`; read, not run against the host's. FileCheck: A1's.
No case found where 23.1.7 differs from what the pin's sources say.

## Decisions (queue 631, A2)

- **DECISION 1: `2>&1` of an in-process pipeline merges stderr first, then stdout.** Real lit runs processes whose stderr is unbuffered and stdout buffered,
  so a tool's diagnostics come first in `2>&1`; an in-process tool has the two as separate byte arrays, so the merge is that order. No test of FileCheck's
  suite interleaves, the 89 agree with lit.
- **DECISION 2: `%python` is a narrow table, not an interpreter** (the coordinator, 2026-12-08). `arbace.mlir.lit.tools/python-programs` maps the exact `-c` programs the corpora use,
  matched byte for byte after substitution, to Arbace equivalents: `print("x\n" * 10**5, end="")` (annotations.txt line 87: 100,000 lines of `x`). Any other program or
  option is refused with the tool's name (class `:python-tool`, now holding no FileCheck test). By hand, `test/mlir/lit-ref/python-diff.ae`: the 200,000 bytes equal the host's python3's.
  Control `python-program-one-char-changed` (`10**5` -> `10**4`) must be refused.
- **DECISION 3: the host's FileCheck is a development mode only** (`--filecheck host`), never a default, never recorded.
- **DECISION 4: the features are data, not the host's.** `test/mlir/lit-host-features.edn`: an x86_64 Linux host without GPUs, `non-root-user` deliberately absent.
- **DECISION 5: `cp` is in the table** (one test, `dump-input/context.txt`, copies a file), as `cp SRC DST` with no option; any option is refused.
- **DECISION 6: the shell is lit's, not sh's**: `echo` is the builtin only when it is the whole pipeline, `cd` in a pipeline is the internal-shell error lit gives,
  globs expand in the cwd after `%` substitution and stay literal when nothing matches (the lit-self tests keep each of these).

## Phase 2: what `arbace.filecheck` would unlock in the crops (measured, nothing changed there)

Counted on the pin's files (`llvm-project-23.1.5.src.tar.xz`, extracted in `.tmp`) against the committed records of the crops. "No own verdict" is the crop's
own notion: a test judged by the record of a reference tool (lli's, opt's) or by nothing, not by the test's own CHECK lines.

| crop | tests counted | no own verdict now | of those, RUN lines of `llvm-mc`/`llvm-as`/`opt` verify + `not`/`split-file`/`FileCheck` only |
| --- | ---: | ---: | ---: |
| LLVM IR, llvmi (`ee.*`, `arbace.llvm.check/own-verdict`) | 82 | 0 | 0 |
| LLVM IR, verify (`bin/repr-llvm own_verdicts`, `test/llvm/llvm-test-*-verify.tsv`, 6 lists) | 1737 | 307 | 65 |
| x86-64 (`test/asm/encode-results-amd64.edn`, MC/X86 `.s`) | 619 | 143 | 41 |
| arm64 (`encode-results-arm64.edn`, MC/AArch64 top-level `.s`) | 408 | 154 | 60 |
| RISC-V (`encode-results-riscv64.edn`, MC/RISCV `.s`) | 601 | 278 | 82 |

How: llvmi: `own-verdict` run on the 82 `ee.*` modules of `test/llvm/check-eval-linux-amd64.edn` (all 82 have one; the six that use CHECK lines use plain `CHECK:`;
141 ExecutionEngine tests have `@main`, the other 59 are out of the crop for lli options, not for FileCheck). LLVM verify: the last column of the six
`llvm-test-*-verify.tsv` is `own` for a module judged by its RUN lines and `same`/`differs` for one judged by opt's record; the 307 others are classed from their
RUN lines: 201 run another tool (`llc` 129, `llvm-dis`, `llvm-link`, `llvm-profdata`, ...), 29 have no FileCheck, 12 run opt passes beyond verify, and
**65 run only `not llvm-as|opt -passes=verify`, `split-file` and `FileCheck`**, mostly split-file tests with `--check-prefix` and `--implicit-check-not`, which
`own_verdicts`'s awk sends to `-` (split-file) or to a first-check-line fragment. Asm: the crops' results files hold a row for each file with a judged element (stated
encodings, errors, rejects); a file with none is "no own verdict", and its RUN lines are classed the same way (the rest need `llvm-objdump`, `llvm-readobj`,
`llvm-readelf` ...).

Reading it: `arbace.filecheck` alone unlocks none of these: each of the 65 + 41 + 60 + 82 candidates needs a tool in the table that runs the crop's own front or back
end like `llvm-as`, `opt -passes=verify` or `llvm-mc -show-encoding` (Arbace's verifier, assembler and printer behind `arbace.mlir.lit.tools`'s table: the
table is designed for it, no such tool is written), after which lit plus FileCheck judges them by their own CHECK lines in place of the crops' awk and homemade matchers.
A sample of how many would pass was not possible: A1's port was not merged (its branch had `arbace.filecheck.regex` only).

## What is left

- `--filecheck arbace` untested until `arbace.filecheck/run` exists: record `filecheck-results.edn`, class the rows A1's port leaves non-passing.
- Tools for track C (MLIR's suite): `mlir-opt`, `mlir-translate` and the rest are the table's to take; every unmapped option of a mapped tool is a refusal.
- Not ported: `%python` beyond its table, `win32Escapes`, lit's external shell (`execute_external`), `Output/` cleanup between runs, timeouts, `--per-test-coverage`.
