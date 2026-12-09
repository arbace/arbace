# arbace.filecheck: LLVM's FileCheck in Arbace (ML5)

MLIR crop, queue 631, track A (doc/mlir/MLIR-SURVEY.md §6.1, MLS8 (a)). `arbace.filecheck` is a port of FileCheck at the pin
llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of `test/cpp/corpora.edn`), so that the crops that judge by CHECK
lines need no FileCheck of the host. It is a crop's namespace (under `arbace_crop_paths`' rule: evaluated from the checkout,
embedded nowhere, in no key). The host's `/usr/lib/llvm23/bin/FileCheck` (23.1.7) is an oracle by hand only.

## The contract

```
(arbace.filecheck/run argv opts) -> {:exit int :stdout String :stderr String}
  argv  the arguments without the program's name
  opts  {:stdin String-or-bytes, :env {"FILECHECK_OPTS" ...}, :cwd path, :argv0 name, :files {name String-or-bytes}}
```

It never calls `System/exit`; `-main` wraps it for `bin/filecheck ARGS < INPUT` (stdin read whole, `FILECHECK_OPTS` from the
environment, the output bytes written, then the exit status). `:argv0` is optional (default `FileCheck`): the C++ tool's
messages name its `argv[0]` (`FileCheck: Unknown command line argument ...  Try: 'ARGV0 --help'`), and lit runs it by its
full path, so the oracle passes the host tool's path there to compare byte for byte. A String `:stdin` is encoded as UTF-8;
bytes are taken as they are. `run-bytes` is `run` with `:stdout` and `:stderr` left as byte strings (one char per byte).
`:files` (optional) names files the run opens from memory instead of the disk, by the name argv gives (DECISION 7).

## The files

| file | ports (llvm-project 23.1.5) |
|---|---|
| `arbace/filecheck.ae` | `llvm/utils/FileCheck/FileCheck.cpp`: the driver, its options, the input dump (`-dump-input`, its filter, context, label width, `-v`/`-vv` annotations), `DumpInputAnnotationHelp`; `run`, `run-bytes`, `-main` |
| `arbace/filecheck/core.ae` | `llvm/lib/FileCheck/FileCheck.cpp`, `FileCheckImpl.h`, `llvm/include/llvm/FileCheck/FileCheck.h`: patterns, every directive and modifier (`CHECK`, `-NEXT`, `-SAME`, `-NOT`, `-DAG`, `-LABEL`, `-EMPTY`, `-COUNT-n`, `{LITERAL}`, comments), string and numeric variables, numeric expressions (formats `%u %d %x %X`, `#` and precision, `add sub mul div max min`, `@LINE`), `-D`/`-D#`, `--enable-var-scope`, implicit `CHECK-NOT`, `--match-full-lines`, `--strict-whitespace` (canonicalization), `--ignore-case`, the diagnostics (`printMatch`, `printNoMatch`, `printFuzzyMatch`, the substitutions' notes); `StringRef`'s integer parsing (`consumeInteger`, `getAsInteger`, the auto-sensed radix) and `APInt` as an exact integer |
| `arbace/filecheck/regex.ae` | `llvm/lib/Support/Regex.cpp` and Henry Spencer's engine: `regcomp.c`, `regengine.inc`, `regexec.c`, `regerror.c`, `regex2.h`, `regex_impl.h` |
| `arbace/filecheck/sm.ae` | `SourceMgr.cpp` (buffers, line and column, `SMDiagnostic::print` with its caret and range lines), `raw_ostream.cpp`, `WithColor.cpp`, `Process.cpp`/`Unix/Process.inc` (the colour escapes), `Error.cpp` (`llvm::Error` as a value, `logAllUnhandledErrors`), `write_escaped`, `edit_distance.h` |
| `arbace/filecheck/cl.ae` | `CommandLine.cpp` for FileCheck's options: GNU tokenizing, response files (`@file`), `FILECHECK_OPTS`, grouping (`-vv`), prefix options (`-DX=1`), `=` values, lists, booleans, enums, the errors' texts and "Did you mean" |
| `arbace/filecheck/xxhash.ae` | `xxhash.cpp`'s `xxh3_64bits` and `StringMap.cpp`'s table: the order of a pattern's numeric variables (DECISION 3) |
| `arbace/filecheck/help.ae` | the texts of `--help`, `--help-hidden`, `--help-list`, `--help-list-hidden` and `--version` (data, DECISION 2) |
| `bin/filecheck` | the command line, `self-check` (A2's, doc/mlir/LIT.md), `oracle` and `bench` |
| `test/mlir/filecheck_oracle.ae` | `bin/filecheck oracle`: the oracle pairs |
| `test/mlir/filecheck_bench.ae` | `bin/filecheck bench`: the speed's workloads, their output digests in `test/mlir/filecheck-bench.edn` ("Speed: as built") |

### How the C++ maps

- Byte strings: FileCheck works on bytes. The input, the check file and (since 2026-12-08) argv and `FILECHECK_OPTS` are held
  as strings of one char per byte (ISO-8859-1), compared as unsigned chars as Spencer's engine and `StringRef` do; a file
  name is decoded back to UTF-8 when the file is opened. `run` decodes the output as UTF-8 at the end.
- Locations: `SMLoc` is a long in one address space, each buffer at its own base with a gap, so that a pointer one past a
  buffer's end still belongs to it (`SourceMgr::FindBufferContainingLoc`). `StringRef` is a slice `R [s b e base]` of the
  buffer, never a copy.
- `llvm::Error` is a value (`Err`, a vector of infos: `:diag`, `:undef`, `:overflow`, `:not-found`, `:string`), joined as
  `joinErrors` does and handled in the C++'s order; `ErrorDiagnostic` keeps its range for the diagnostics only.
- `APInt`: FileCheck widens on overflow (`ExpressionValue` arithmetic over `APInt` with `sadd_ov` and friends and
  `toSigned`/`toUnsigned` checks), so an exact `BigInteger` with the same range checks gives the same answers and
  messages.
- Colours (`--color`): `raw_ostream::changeColor` writes `ESC[0;` + `1;` when bold + `3N`/`9N` (or `4N`/`10N` for the
  background) + `m`, `SAVEDCOLOR` `ESC[1m`, `resetColor` `ESC[0m`, exactly as the Unix `Process` does; `WithColor`'s labels
  (error red bold, warning magenta bold, note black bold, remark blue bold) and the caret line green bold.
- The exits: a check failure 1, `<check-file> not specified` 2, a command-line error 1, `--help`/`--version` 0 on stdout,
  `FindRegexVarEnd`'s "missing closing ]" `exit(1)` (an exception carrying the status inside `run`).

## The regex (DECISION 1)

FileCheck matches with `llvm::Regex`, Henry Spencer's POSIX engine: extended syntax, leftmost-longest, `REG_NEWLINE` (`.` and
`[^...]` do not match a newline, `^`/`$` at lines), `REG_ICASE` for `--ignore-case`, backreferences `\1`-`\9` in an ERE (an
extension of LLVM's copy), `[[:alpha:]]` classes, `[[.a.]]` and `[[=a=]]`, bounds up to 255, and its error messages
(`regerror`'s texts: "parentheses not balanced", "invalid character range", ...). `java.util.regex` is a backtracking,
leftmost-first engine with another syntax: `a|ab` on `ab` matches `a` there and `ab` here, and `\d`, `\w`, lazy quantifiers
and lookarounds would be accepted where FileCheck reports an error. So the engine is ported, not mapped:

- `regcomp.c` whole: the parser (`p_ere`, `p_bracket` and the rest) into the same strip of opcodes, `categorize`,
  `findmust` (the longest literal every match must contain) and `pluscount`;
- `regengine.inc`: `matcher` (the `must` prescreen, then `fast` to find a match's end, `slow` its start, `dissect` or
  `backref` for the subexpressions) with the same state sets and the same `step`. Spencer runs the state sets anew per
  character (`smatcher` over bit vectors, `lmatcher` over byte arrays); the port runs the same `step` but caches each
  distinct set's successor per character and per flag (`BOL`, `EOL`, `BOW`, `EOW`) in a lazy DFA kept with the compiled
  regex: the same sets in the same order, so the same matches, computed once.
- `Regex.cpp`: `Regex(pattern, flags)`, `isValid`, `getNumMatches`, `match` with `REG_STARTEND` (the buffer is matched in
  place from an offset, so `^` and the `BOL` flags see the character before), `escape`.

FileCheck builds a pattern's regex text (`AddRegExToRegEx`, the variables' captures, the substitutions escaped by
`Regex::escape`) and compiles it for every match; the port caches the compiled regex by its text and flags (the result is a
pure function of them). Queue 633 made the matcher faster without changing an answer (a fixed-length plan, a sparse `step`,
`fast`'s skip over chars that keep its fresh set: "Speed: as built").

## Decisions

- **DECISION 1: the regex is a port of LLVM's Spencer engine, not java.util.regex** (above): POSIX leftmost-longest and
  LLVM's syntax and errors byte for byte; the lazy DFA caches the same `step`'s results.
- **DECISION 2: the help texts are data.** `--help` and its three siblings print every option of the process, FileCheck's
  and those LLVM's Support libraries register (`--color`, `--print-options`, `--version`, ...), formatted by `CommandLine`'s
  printers. The texts were taken once from the host's FileCheck 23.1.7 and kept in `arbace/filecheck/help.ae`; every
  `cl::desc` of the pin's `llvm/utils/FileCheck/FileCheck.cpp` is in them unchanged (checked 2026-12-08: 20 of 20), and
  `--version` says the pin, `LLVM version 23.1.5`. Porting the printer would add nothing a check reads.
- **DECISION 3: hash orders: the StringMap of a pattern's numeric variables is ported, the option map's ties are not.**
  Two places print in the order of an `llvm::StringMap`. A pattern's numeric variables (`NumericVariableDefs`) are listed in
  its order by "pattern attempts to capture variables" and `-vv`'s capture notes: `arbace/filecheck/xxhash.ae` ports
  `xxh3_64bits` (`llvm/lib/Support/xxhash.cpp`, every length branch, its scalar path) and `StringMap`'s table (the low 32 bits
  as the hash, linear probing, 16 buckets, doubled past three quarters), so the order is the C++'s (the oracle found the
  difference, `numeric:2`, and its `cl` pairs hold 32 names of 1 to 301 bytes against the host). The "Did you mean
  '--NAME'?" suggestion breaks ties of edit distance by the order of `CommandLine`'s option map, a `StringMap` of every option
  the process registers, inserted in the order of the static constructors of the linked libraries: that order is not
  reproduced, `cl.ae`'s `nearest-order` fixes one; no test of `llvm/test/FileCheck` or of the oracle has such a tie.
- **DECISION 4: Support's generic options are accepted, not acted on.** `--print-options`, `--print-all-options`, `--debug`
  options, `--rng-seed` and the rest of what Support registers parse as the C++ tool parses them and change nothing (they
  print LLVM's internals or tune nothing FileCheck uses).
- **DECISION 5: `:argv0`.** The contract's `run` gets an optional `:argv0` (default `FileCheck`), the name the messages use
  for the program (above).
- **DECISION 6: bytes in, bytes out.** The tool reads and writes bytes; `run` gives Strings decoded as UTF-8 (lit compares
  text), `run-bytes` the bytes, and `-main` writes the bytes.
- **DECISION 7: `:files`, a check file from memory (queue 633 M6).** MLIR's diag check judges one section of a split test
  by the section's own check lines (`not mlir-opt ... -verify-diagnostics 2>&1 | FileCheck %s`, doc/mlir/VERIFY.md, 633-M25):
  the check file is the test file with the other sections' lines left empty, which exists nowhere on disk. `:files` maps a
  name to its contents; MemoryBuffer::getFileOrSTDIN's port opens such a name from the map (a String as UTF-8, bytes as they
  are) and every other name from the disk as before. Alternative considered: a temporary file per section (the check runs
  sections on four threads; a file each, written and removed, for a text already in memory).

## Divergences known and left

- `-D#VAR=` with an empty expression: the C++ dereferences a null expression tree and dies of SIGSEGV (status 139 under a
  shell, LLVM's crash banner and stack dump on stderr). The port stops at the same point with status 139 and one line,
  `FileCheck: crash: null expression AST (the C++ tool crashes here)`: the status is the same, the stack dump is not
  reproduced.
- A pattern at the end of the input (`CHECK-EMPTY` past the last line, the EOF pattern) is located at 0 internally where the
  C++ keeps a pointer; no printed text depends on it.

## The checks

### The exit criterion: llvm/test/FileCheck through lit (`bin/filecheck self-check`)

A2's lit (doc/mlir/LIT.md) runs llvm/test/FileCheck's 89 tests and lit-self's 65 with `FileCheck` bound to
`arbace.filecheck/run`. Merged 2026-12-08 (`mlir-lit` at 3d73ef7bf):

```
bin/filecheck self-check
lit self-check, llvm/test/FileCheck at the pin (89) and test/mlir/lit-self (65), filecheck arbace: 154 tests in 15.2 s
 results: {:fail 17, :flaky-pass 1, :pass 118, :refused 1, :unresolved 10, :unsupported 3, :xfail 3, :xpass 1}
 reference (lit's own, by hand): 0 status differences, 0 RUN lines' text differences
 non-pass rows classed: {:unmapped-tool-by-design 1} ; unclassed: 0
 lit's unit cases (ShUtil.py, BooleanExpression.py): 82 cases, 0 failing
 recorded passes now failing: 0 () ; tests not recorded: 0
 negative controls: 6 of which failing as they must: 6 ; positive checks passing: 3
self-check: ok
```

All 89 tests of `llvm/test/FileCheck` pass on the port (their RUN lines run FileCheck 410 times on a check file of their own, most of them
checked by another FileCheck reading their diagnostics and input dumps through `2>&1 |`); the non-passes are lit-self's, whose statuses
are their point and equal lit's own. Recorded in `test/mlir/filecheck-results.edn` (`make filecheck-self-check-record`), the
classes in `test/mlir/divergences-filecheck.edn`, the controls in `test/mlir/controls-filecheck.edn`. One run: 19.9 s wall,
990 MB peak (one process).

### Oracle pairs (`bin/filecheck oracle`, by hand)

`test/mlir/filecheck_oracle.ae` runs the port and the host's FileCheck 23.1.7 on the same (check file, input, options) and
compares the exit status, stdout and stderr byte for byte. The triples:

- `FileCheck/...`: every FileCheck command of llvm/test/FileCheck's RUN lines after lit's substitutions
  (`test/mlir/lit-ref-filecheck.edn`), a FileCheck fed by another's `2>&1 |` given that one's output as the host gives it;
- `mlir:...`: every tenth MLIR test file of `mlir/test` (`--mlir-all`: every one) under each of its first three prefix sets,
  run against itself (`:self`) and against itself without its directive lines (`:stripped`, so that its checks fail and
  the diagnostics, fuzzy matches and input dumps are compared);
- `regex:N`: 400 generated regexes (brackets, classes, collating elements, bounds, alternation, nesting, anchors) in
  `{{...}}`, captures and their uses, `CHECK-NOT` and `CHECK-DAG`, with `-v`, `-vv`, `--match-full-lines`, `--ignore-case`,
  `--strict-whitespace`, always with the input dump;
- `numeric:N`: 300 generated numeric captures and expressions (formats, precision, `#`, functions, `@LINE`, `-D#`, and the
  malformed ones, for their errors);
- `cl:N`: command lines: unknown options and their suggestions, bad values, `-D` forms, prefixes' validation, response
  files, `--color`, the dump's options.

The record `test/mlir/filecheck-oracle.edn` (`--record`) holds each pair's agreement; a plain run fails on a recorded
`:same` that now differs. The negative controls, `test/mlir/controls-filecheck-oracle.edn`: a pair's port output judged
against another pair's host output (`:other`), and against its own host output with one byte of stderr flipped (`:flip`);
each must disagree.

Results, 2026-12-08 (the VM, one process at a time against the host's tool):

```
bin/filecheck oracle --record
oracle pairs: 1811, the same 1811, differing 0 (132.0 s; the port's runs 122.6 s)
 by source: {FileCheck [410 410], cl [39 39], mlir [662 662], numeric [300 300], regex [400 400]}
 negative controls: 7 judged, 7 disagreeing as they must
 recorded 1811 rows in test/mlir/filecheck-oracle.edn

bin/filecheck oracle --mlir-all            (every MLIR test file; compared against the record)
oracle pairs: 7901, the same 7901, differing 0 (1120.1 s; the port's runs 1057.7 s)
 by source: {FileCheck [410 410], cl [39 39], mlir [6752 6752], numeric [300 300], regex [400 400]}
 negative controls: 7 judged, 7 disagreeing as they must
 recorded :same now differing: 0 []
```

2 min 13 s and 1.08 GB peak for the default set; 18 min 42 s and 2.08 GB for `--mlir-all`. The one difference the first full
run found, `numeric:2` (the order of "pattern attempts to capture variables"), was the StringMap order of DECISION 3, ported
since.

### Speed

Burst 1's measure (since queue 633's changes, "Speed: as built" below). Measured 2026-12-08 on the VM (arm64, stage 0 of
q620 as the tools' host, the namespaces evaluated from the checkout, one process, `GOMEMLIMIT=2500MiB`), against the host's
FileCheck on the same files. The input is MLIR's biggest test by CHECK lines, `mlir/test/Dialect/Vector/canonicalize.mlir`
(4,424 lines, 194 KB); the check files are made from it (`.tmp/bench/`, not kept):

| check file | directives | host | port | port's peak |
|---|---|---|---|---|
| every line as an anchored `CHECK-NEXT: {{^}}LINE{{$}}` (a regex each) | 4,425 | 0.07 s | 6.5 s | 1.46 GB |
| every line with its SSA names as `{{%[[:alnum:]_]+}}`, a `CHECK-NOT` of an alternation every third | 4,998 | 0.05 s | 4.9 s | 1.19 GB |
| the file's own CHECK lines over the file itself (267 failures, each with its fuzzy match) | 1,277 lines with CHECK | 0.07 s | 3.2 s | 0.89 GB |
| `CHECK: z` over an empty input (start-up) | 1 | 0.00 s | 0.44 s | 0.67 GB |

The port is 60 to 100 times slower than the C++ tool, a few milliseconds a directive. Where the time goes (the first row,
by wrapping the functions): 4.5 s matching (the lazy DFA of each of the 4,424 distinct regexes is built as it is used: each
transition met is first computed by `step` over the strip), 1.0 s compiling (11,371 compiles: each `{{...}}` validated at
parse as `AddRegExToRegEx` does, then the pattern's whole regex once) and 0.6 s reading the check file. The third row took
9.5 s with `edit_distance.h`'s row-by-row dynamic programming (printFuzzyMatch measures up to 4,096 bytes of lines against a
pattern's text, quadratic); the port computes the same distance by Myers' bit-vector algorithm, 25 times faster on 400 by
400 characters, the same numbers (3,000 random pairs checked against the dynamic programming). The self-check's 154 tests
take 14 s.

### 23.1.7 against the pin

The host's FileCheck is 23.1.7; the port follows 23.1.5 (the pin wins). Known differences:

- `--version` prints `LLVM version 23.1.7` on the host, `23.1.5` in the port (the oracle has no `--version` pair).

No other difference was met: every option description of the pin's driver is in 23.1.7's `--help` unchanged, and no pair
differs for a reason that goes back to the release.

## Speed: as built (queue 633, burst 2)

Track I of queue 633 made the port faster without changing a byte of its output. The namespaces stay evaluated (compiling
the crop is another track's, `rf14a-compiled-front`) and the engine stays Spencer's (DECISION 1): what changed is work the
port did that the answer does not need.

### The measure: `bin/filecheck bench`

`test/mlir/filecheck_bench.ae` (`bin/filecheck bench`, `make filecheck-bench`) makes nine workloads from MLIR's tests at the
pin into `.tmp/filecheck-bench/` (kept there, so that the host's FileCheck can be run on the same files by hand), runs each
in one process through `arbace.filecheck/run-bytes` (the namespaces loaded once) and prints its seconds from the clock, its
exit status and the digest of its output (the first 16 hex digits of the SHA-256 of stdout, a NUL and stderr):

| workload | check file over input | directives |
|---|---|---|
| `anchored` | `Vector/canonicalize.mlir` (4,424 lines, 194 KB) as `CHECK: {{^}}LINE{{$}}` then `CHECK-NEXT:`s (an empty line `CHECK-EMPTY:`), over itself | 4,424 |
| `ssa-not` | its non-empty lines trimmed with each SSA name as `{{%[[:alnum:]_]+}}`, and `CHECK-NOT: {{xyzzy\|plugh[0-9]+\|frotz_[a-f]+}}` every third line | 2,472 + 1,475 |
| `own` | the file's own checks over itself: 267 failures, each with its fuzzy match, and the input dump (475 KB of stderr) | 1,277 lines with CHECK |
| `typical-pass` | `SCF/trip_count.mlir` over itself, `--allow-unused-prefixes` | 104 |
| `typical-vars` | `Builtin/Bytecode/attrs.mlir` over itself (variables) | 126 (38 DAG) |
| `dag-pass` | `Analysis/test-alias-analysis.mlir` over itself | 117 (108 DAG) |
| `typical-strip` | `Tensor/tiling.mlir`'s checks over the file without its directive lines (diagnostics, fuzzy matches, dump) | 102 (35 DAG) |
| `dag-fail` | `Math/polynomial-approximation.mlir` over itself (fails) | 740 (356 DAG) |
| `ignore-case` | `canonicalize.mlir`'s lines upper-cased as fixed `CHECK:` strings, `--ignore-case` | 2,460 |

The digests are recorded in `test/mlir/filecheck-bench.edn` (`--record`, `make filecheck-bench-record`), made on the base
679399aee; a plain run requires them unchanged, and its negative controls (`test/mlir/controls-filecheck-bench.edn`: each
run judged against another workload's differing record, and against its own record with the digest's first digit changed:
18) must fail. The host's FileCheck 23.1.7 gives the same nine statuses and digests (by hand).

**No host path in the record** (DECISION 633-E1-33; queue 633, E1h, N's find on the board 2026-12-08T18:35:03Z). The three
failing workloads (`own`, `typical-strip`, `dag-fail`) name their check file, one of the pin's, by its absolute path under
`LIT_PIN_TREE`, and FileCheck's diagnostics print it, `PATH:L:C: error: ...`: their digests held the host's path (another
`LIT_PIN_TREE`, `REPR_MLIR_SRC` or checkout changed them; on a private extraction `own`'s was `212914d1d10628da` against the
shared tree's `0466752b51df8614`). Now the digest is of the output with the pin's `mlir/test` (as given, and canonical) written
`@MLIR_TEST@`, by eval's `arbace.mlir.mliri/host-text` (queue 633, N8; reused, not copied: the bench requires
`arbace.mlir.mliri`, its peak 1.0 to 1.6 GB); the files the bench makes into its work directory are passed relative to it
(FileCheck's cwd), so a failing one names `anchored.check`, not a path; and a run whose output as digested still names the pin
tree, the work directory or the checkout (`arbace.mlir.mliri/host-leak`, each as given and canonical) fails the verb, with
`--record` writing nothing. Its control `[:path-leak "own" nil]` runs that check on `own`'s output as run, which must see the
pin's path (19 controls). The outputs themselves are unchanged: as run on the shared tree they still digest to the old record's
three values; only the token differs (`own` `b454b42fafd7ca10`, `typical-strip` `7e26384ca0b6bf3b`, `dag-fail`
`76923451bedd2ac2`). Rejected: every pin file relative to a cwd in the pin's `mlir/test` (the made files live in the work
directory, and the failing workloads would no longer be the command a person types to reproduce them by hand with the host's
FileCheck); a token of the bench's own (eval's is the crop's spelling for the same directory).

### Where the time went (the base, counted)

By wrapping the port's functions (counts, and the time of the outermost call; a by-hand namespace, not kept) and by Go's CPU
profile of the executable (`ARBACE_CPUPROFILE`):

- `anchored`: 5.4 s of its 6.1 s matching: 403,534 calls of `step` building the lazy DFAs of its 2,522 distinct regexes
  (628,000 sets interned), each `step` a pass over every op of a strip of hundreds; 1.1 s compiling (11,371 compiles: each
  `{{...}}` checked at parse, then each distinct line's regex).
- `ssa-not`: 3.4 s of its 4.2 s matching, the same way.
- `own`: 1.5 s of its 2.9 s in `printFuzzyMatch`: 37,036 edit distances (up to 4,096 positions per failure).
- `ignore-case`: all but 0.2 s of its 32.8 s in `find_insensitive` (after change 1 it took 0.16 s): the remaining buffer
  lowered char by char for each of the 2,460 patterns.
- A process's start: about 0.5 s, of which 0.12 s the bare executable and about 0.35 s loading the namespaces (regex
  0.11 s, core 0.12 s, evaluated).
- Go's profile: the evaluator's nodes (`arbace/lang.(*Compiler_Code*`) 42 to 50% of the samples, `arbace/lang`'s runtime
  (numbers, vars, collections) 11 to 22% more.

### What changed

Each change keeps the output byte for byte; the reason is given with it, the proofs below. One commit each, on
`mlir2-I-fcspeed`.

1. **Fixed strings searched in place** (`core.ae`, `regex.ae`'s `index-of`). `index-of` searches `s[from, to)` with jrt's
   `String.indexOf(str, from, to)`, which never scans past `to` and copies nothing (CHECK-NOT's region is short and the
   input after it long). `--ignore-case`'s `find_insensitive` lowered the whole remaining buffer for every pattern (a copy
   of up to 194 KB, char by char in the evaluator, for each of the 2,460 patterns: 33 s); the buffer's text is now lowered
   once (A-Z to a-z by 26 native `String.replace`s, the C locale's `tolower`) and kept beside it (an `AtomicReference`
   holding the last text and its lowered copy, compared by identity), and the fixed string is searched in it from the same
   offset: the lowered texts have the same offsets, so the same first match. `CanonicalizeFile` (`canonicalize`) is
   `String.replace("\r\n", "\n")` then a native `replaceAll("[ \t]+", " ")` unless `--strict-whitespace`: the C++ drops a
   `\r` before a `\n` and folds each run of blanks in one pass, and a dropped `\r` is always followed by a `\n`, never by a
   blank, so the two passes give the same text.
2. **The fixed-length plan** (`regex.ae`'s `Fixed`, `fixed-plan`, `fixed-match`). A strip that is a concatenation of
   single-character pieces (`OCHAR`, `OANY`, `OANYOF`), anchors (`OBOL`, `OEOL`) and parentheses (`OLPAREN`, `ORPAREN`),
   with no alternation, repetition, word boundary or back-reference (a `{n}` of such pieces is such a concatenation once
   `repeat` has copied it; `{0}` drops its group), matches strings of one length only. Every match then starts at a position
   where every piece matches and every anchor holds, and the engine's answer is the leftmost of them: `fast` finds the first
   match's end, `slow` its start, and `dissect` puts each subexpression at its fixed offset (a duplicated group's last copy
   winning, as `dissect` overwrites it; a dropped group -1). The plan finds that position by searching the strip's longest
   run of `OCHAR`s with `String.indexOf` (bounded to the candidates that fit before `stop`) and checking the other pieces at
   each occurrence: `BOL` at `start` (`REG_STARTEND`'s `BOL`) or after a newline under `REG_NEWLINE`, `EOL` at `stop` or
   before a newline, `OANY` any char below 256, a set by its bits. A plan needs at least one `OCHAR`; under `REG_ICASE` a
   letter is a set, so the run is the non-letters'. FileCheck's anchored lines (`{{^}}TEXT{{$}}`), `CHECK-NEXT`s of escaped
   text and `--match-full-lines` patterns are of this class.
3. **`step` visits the states present only** (`regex.ae`'s `step!`). Spencer's `step` passes over every op of the strip: a
   char-consuming op moves `bef`'s state on when it takes `ch`, every other op propagates `aft`'s state forward (`O_PLUS`
   also back to its `OPLUS_`, the pass resuming there); `aft` ends as the least set closed under those rules. The port
   computes the same set from the states that are set: `bef`'s states that take `ch` first, then `aft`'s in increasing order
   by `BitSet.nextSetBit`, each rule applied once its state is set, resuming at a back edge's target when it is newly set.
   When `bef` is `aft` (the flag steps, `BOL`/`EOL`/`BOW`/`EOW`), a char-consuming op reads states set during the same pass,
   so there its move is one more rule of the closure. A set of a few states in a strip of hundreds of ops was a pass over
   all of them per transition.
4. **`fast` passes over chars that keep the fresh set** (`fresh-first`, `next-first`). While `fast`'s state set is the fresh
   one (the start state's closure) and the fresh set holds no anchor, word boundary, `OANY` or stop state, a char that none
   of its states takes leaves it fresh (`step` starts `aft` from fresh, and the flag steps cannot move it), and `coldp` is
   set to each such position in turn. So `fast` jumps to the next char that one of its states takes (at most four distinct
   chars, searched with `String.indexOf(ch, from, to)`), with the state and the char before it as reading them would leave
   them.
5. **printFuzzyMatch measures only the candidates that can win** (`core.ae`'s `print-fuzzy-match`, `sm.ae`'s
   `edit-distance-bytes`). It computes, for each of up to 4,096 positions, the edit distance of the pattern's text from the
   prefix there (up to the text's length, cut at a newline) plus a hundredth per newline passed, and keeps the first lowest.
   A position replaces the best only when its quality is lower; the bag distance of its prefix (the larger of the counts of
   chars the prefix has in excess and lacks, kept by a window that slides with the position) is a lower bound of the edit
   distance (one edit changes each count by at most one), and adding the same newline term to two doubles keeps their order,
   so a position whose bound already reaches the best quality cannot replace it and is passed over. The others are measured
   as before. A char above 255 in the prefix or the text turns the bound off.
6. **AddRegExToRegEx's checks kept process-wide** (`core.ae`'s `validated-regex`). Each `{{...}}` is compiled once more at
   parse to check it (`Regex(piece)`, `isValid`, `getNumMatches`): a pure function of the piece's text, never matched, so
   its compiled form is kept by text in a `ConcurrentHashMap` (cleared past 4,096 entries) shared by the runs of a process
   (`{{^}}`, `{{$}}`, `{{[0-9]+}}` recur in every file).
7. **Runs of literal atoms parsed at once** (`regex.ae`'s `p-literals!`). `p_ere_exp` on a plain char (not `( ) ^ $ | * + ?
   . [ \ {`) or on a backslash before a char other than `1`-`9` and `g`, with no repetition operator after it, emits `OCHAR`
   of it (without `REG_ICASE`, under which a letter becomes a set); the parse takes such a run in one loop, the atom before
   an operator left to `p_ere_exp`. The strip, its errors and every register are the same.

### The proofs

For each change, at its own commit (a copy of the crop's files at that stage, `.tmp/stage-N/` of the worktree):
`bin/filecheck bench` (9 of 9 digests as recorded, 18 controls failing), `bin/filecheck self-check --record` (ok; its record
equal to the committed one but for the work directory, an absolute path in one reason, lit-self's `missing-input-file.txt`:
the record is not rewritten), `bin/filecheck oracle` (1,811 the same, 7 controls disagreeing). At the head, `bin/filecheck
oracle --mlir-all`:

```
bin/filecheck oracle --mlir-all            (head 32580c979; the base 679399aee before it, same command)
oracle pairs: 7901, the same 7901, differing 0 (433.3 s; the port's runs 368.1 s)
 by source: {FileCheck [410 410], cl [39 39], mlir [6752 6752], numeric [300 300], regex [400 400]}
 negative controls: 7 judged, 7 disagreeing as they must
 recorded :same now differing: 0 []
```

7 min 16 s and 2.11 GB peak, where the base took 22 min 36 s and 2.09 GB (the port's runs 1,259.5 s, the same 7,901).

The engine's changes (2, 3, 4 and 7) were also compared with the base's engine on random input, by hand (a namespace loading
both, not kept; its runs' logs in the worktree's `.tmp/logs/rx-*` and `stage-*-rx*`): random patterns (pieces, brackets,
classes, collating elements, escapes, anchors, word boundaries, bounds, alternation, nesting, back-references) compiled with
each flag set, their strips, `must`, `nsub` and errors compared, then matched over random subjects, ranges and flags, the
matches and every subexpression compared: 100,000 fixed-length patterns (51,404 with a plan), 50,000 general ones without
back-references, 3,000 with them, and 20,000 + 20,000 at each of the commits of changes 2, 3 and 4: no difference. Both
engines throw alike on two inputs, found so and left (they are the base's): a `StackOverflowError` in `backref`'s recursion
on one pattern, and an `ArrayIndexOutOfBoundsException` in `findmust` on `(\ab{1}){0}[[.a.]](\a[^]b]\{%{0,})*\g{1}+`, a
back-reference to a group that `{0}` dropped, where the host's FileCheck reports `invalid regex: "can't happen" -- you found
a bug` (the C reads past the strip's used part, which the port's strip does not have).

### Results

Measured 2026-12-08 between 09:55 and 10:00 UTC on the VM (arm64, 8 cores, other agents' jobs running, the load between 3
and 7), stage 0 of q620 as the tools' host, every run through the queue's guard (nice 15, `GOMEMLIMIT=2500MiB`). The base is
679399aee's crop files with this burst's bench beside them, the head 32580c979 (the code of the last change); the same
commands, `bin/filecheck bench` three times each, base and head interleaved, the best of three; the host's FileCheck 23.1.7
by hand on the same files, the best of three:

| workload | host | base | head | base / head | head / host |
|---|---:|---:|---:|---:|---:|
| `anchored` | 0.079 s | 6.053 s | 0.765 s | 7.9 | 10 |
| `ssa-not` | 0.069 s | 4.200 s | 1.821 s | 2.3 | 26 |
| `own` | 0.134 s | 2.911 s | 1.414 s | 2.1 | 11 |
| `typical-pass` | 0.002 s | 0.019 s | 0.008 s | 2.4 | 4 |
| `typical-vars` | 0.002 s | 0.027 s | 0.016 s | 1.7 | 8 |
| `dag-pass` | 0.002 s | 0.012 s | 0.008 s | 1.5 | 4 |
| `typical-strip` | 0.008 s | 0.173 s | 0.097 s | 1.8 | 12 |
| `dag-fail` | 0.011 s | 0.259 s | 0.208 s | 1.2 | 19 |
| `ignore-case` | 0.004 s | 30.638 s | 0.140 s | 219 | 35 |
| the nine | 0.311 s | 44.29 s | 4.48 s | 9.9 | 14 |

The bench's process peaked at 2.4 GB on the base and 1.0 GB on the head. The other measures, the same way:

| measure | base | head |
|---|---|---|
| `bin/filecheck self-check` (154 tests; two runs each) | 15.1 to 15.8 s in lit, 19.7 to 20.5 s wall, 1.04 GB | 8.2 to 8.3 s in lit, 11.1 to 11.2 s wall, 0.93 GB |
| `bin/filecheck oracle --mlir-all` (7,901 pairs, one run) | 22 min 36 s, the port's runs 1,259.5 s, 2.09 GB | 7 min 16 s, the port's runs 368.1 s, 2.11 GB |
| `bin/filecheck CHECK-FILE < /dev/null` (start-up; three runs each) | 0.47 to 0.49 s | 0.49 to 0.51 s |

Start-up does not change (the head has a little more code to evaluate as it loads). The changes' shares, from each commit's
bench (one run each, under a heavier load, so indicative only): change 1 took `ignore-case` from 35 s to 0.16 s; change 2
`anchored` from 7.9 to 2.9 s; changes 3 and 4 `anchored` and `ssa-not` from 2.9 and 6.9 s to 1.5 and 3.6 s; change 5 the
oracle's default set from 165 s of the port's runs to 69 s (the stripped MLIR pairs fail, each failure with its fuzzy
match); changes 6 and 7 `anchored` and `own` the rest.

### The evaluator's share, and a compiled crop (an estimate)

Go's CPU profile of the head (`ARBACE_CPUPROFILE`, one `bench --only W` process each, its start-up's 0.58 s of CPU taken off
by a profile of a bare start-up, in which the evaluator's nodes take no sample: the namespaces' analysis is
`arbace/lang`'s):

| workload | CPU less start-up | the evaluator's nodes | jrt (String, HashMap, BitSet) | Go's runtime (GC, allocation) | `arbace/lang` |
|---|---:|---:|---:|---:|---:|
| `anchored` | 0.80 s | 41% | 25% | 26% | 8% |
| `ssa-not` | 2.04 s | 37% | 25% | 31% | 6% |
| `own` | 1.55 s | 41% | 29% | 21% | 9% |
| `dag-fail` | 0.20 s | 33% | 17% | 46% | 4% |

(Each share of the samples that the run adds to a bare start-up's; 100 samples a second, so the small totals are rough.) On
the base the evaluator's nodes took 42 to 50% of whole runs and `arbace/lang`'s runtime 11 to 22% more. So 35 to 40% of what
is left is the evaluator walking its trees, a quarter jrt's natives (the strings, maps and bit sets the code calls), a
quarter to a third Go's collector and allocator (boxed numbers and the evaluator's frames among what it collects).

**An estimate, not a measurement**: compiled, the crop would lose most of the evaluator's 35 to 40% and run the same calls
natively. `doc/STANDALONE-NOTES.md` ("Benchmarks and T3", SA139) measured code evaluated beside a compiled `arbace.core`
against the same code compiled: 2.1 times slower in the geometric mean of 19 benchmarks, 2.3 to 7.6 times on its primitive
loops (geometric 4.1). The profile gives the other side: the evaluator's share gone and nothing else changed would be
1/(1-0.4) = 1.7 times, and fewer boxed numbers would also cut part of the collector's share. So a compiled crop would take
these workloads roughly 1.7 to 3 times further (`anchored` near 0.25 to 0.45 s, `ssa-not` near 0.6 to 1.1 s, against the
host's 0.07 s), and a process's start-up from about 0.5 s towards the bare executable's 0.12 s if the crop's namespaces were
embedded compiled (evaluating them is about 0.35 s of it). The factor of 3 to 15 that would remain against the C++ tool is
the Go-hosted runtime's (jrt's strings and maps, the collector).

### DECISION 633-I1: java.util.regex for a class of patterns

DECISION 1 (the user's, 631-A1) stands: the engine is Spencer's, ported. The question the burst asked is whether
`java.util.regex` would be exact for a class of patterns.

- **Exact for the fixed-length class, and not needed there.** When every match of a pattern has the same length (the class
  of change 2), leftmost-first and leftmost-longest pick the same match, and the subexpressions sit at fixed offsets, so
  `java.util.regex` would answer as Spencer's engine does, given an exact translation of the syntax (POSIX brackets with
  classes, collating elements and a leading `]`; `REG_NEWLINE`'s `.` and `[^...]` that never take a newline; `^`/`$` as
  `MULTILINE` with `REG_STARTEND`'s `BOL` at the range's start, `Matcher.region` with anchoring bounds; the bytes as chars
  below 256). But that class is now answered natively without it (`String.indexOf` of the literal run and a check per
  candidate), so it would add a second engine and a translator for no time.
- **Exact as a no-match test for every pattern without back-references.** Whether a match exists in `[from, to)` does not
  depend on the policy (both engines accept the same strings), so `Matcher.find()` returning false proves the port's answer
  is nil. A native prefilter would answer the failed searches (CHECK-NOT's regions, CHECK-DAG's misses, the failing checks'
  scans to the end) without the evaluator, and the port would still produce every match.
- **Not exact otherwise**: with alternation or repetition two lengths can start at one position (`a|ab`), and POSIX's
  subexpression rules are not Perl's; DECISION 1's reasons hold.

Options: **(a)** keep the port alone, as built (recommended); **(b)** a `java.util.regex` no-match prefilter for patterns
without back-references, its translation proven by a random comparison like this burst's (both engines' answers on generated
patterns) and by the oracle; **(c)** switch (not exact). Recommended (a): after this burst the workloads made of failed
searches are not where the time is (`ssa-not`'s 1,475 CHECK-NOTs, all failing, take about 0.15 s of its 1.8 s: the same
check file without them runs in 2.23 to 2.28 s against 2.35 to 2.47 s, each a process of its own), and a compiled crop (the
host agent's `rf14a-compiled-front`) speeds the whole port, the engine included, with no second engine to keep exact. (b) is
worth it only if the compiled crop is far off and failed searches over long inputs turn out to dominate a crop's runs.

## What is left

- Speed: after queue 633 the port is 4 to 35 times slower than the C++ tool on the bench's workloads, 0.5 s to start
  ("Speed: as built"). What is left is mostly the evaluator (35 to 40%), jrt's natives and Go's collector: the compiled crop
  (`rf14a-compiled-front`) is the next step, estimated at 1.7 to 3 times on the workloads and most of the start-up.
  Algorithmically, the lazy DFA is still built per distinct regex, and most CHECK lines' regexes are matched once or twice
  (`anchored`, `ssa-not` and `own` together: 208,881 `step`s and 314,145 sets interned, `match` 2.6 s of their 4.8 s); a
  regex matched once could run Spencer's sets without interning them. DECISION 633-I1 (`java.util.regex` as a no-match
  prefilter) is the user's.
- Two inputs throw in the engine, the base's as much as the head's (found by this burst's random comparison): a
  `StackOverflowError` in `backref`'s recursion on one generated pattern, and an `ArrayIndexOutOfBoundsException` in
  `findmust` on a back-reference to a group that `{0}` dropped, `(\ab{1}){0}[[.a.]](\a[^]b]\{%{0,})*\g{1}+`, where the
  host's FileCheck reports `invalid regex: "can't happen" -- you found a bug` (`REG_ASSERT`, which the C's `findmust` sets
  when its walk meets an op it does not expect; the port's walk runs off the strip's end first).
- Done (queue 633, E1h, DECISION 633-E1-33): `test/mlir/filecheck-results.edn` held an absolute path, the recording
  checkout's work directory, in one reason (lit-self's `missing-input-file.txt`), and `filecheck-bench.edn`'s three failing
  workloads held the pin tree's through their digests; both records now hold none (doc/mlir/LIT.md, "No host path in a
  record"), each with a control.
- The "Did you mean" ties (DECISION 3) and `--print-options` (DECISION 4).
- A crash of the C++ tool is reproduced only as its status (the `-D#VAR=` case); no other crash is known.
- The crops' use: A2's measure of what `arbace.filecheck` unlocks in the crops (doc/mlir/LIT.md, "Phase 2") can now run with
  `--filecheck arbace`.
