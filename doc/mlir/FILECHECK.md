# arbace.filecheck: LLVM's FileCheck in Arbace (ML5)

MLIR crop, queue 631, track A (doc/mlir/MLIR-SURVEY.md §6.1, MLS8 (a)). `arbace.filecheck` is a port of FileCheck at the pin
llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of `test/cpp/corpora.edn`), so that the crops that judge by CHECK
lines need no FileCheck of the host. It is a crop's namespace (under `arbace_crop_paths`' rule: evaluated from the checkout,
embedded nowhere, in no key). The host's `/usr/lib/llvm23/bin/FileCheck` (23.1.7) is an oracle by hand only.

## The contract

```
(arbace.filecheck/run argv opts) -> {:exit int :stdout String :stderr String}
  argv  the arguments without the program's name
  opts  {:stdin String-or-bytes, :env {"FILECHECK_OPTS" ...}, :cwd path, :argv0 name}
```

It never calls `System/exit`; `-main` wraps it for `bin/filecheck ARGS < INPUT` (stdin read whole, `FILECHECK_OPTS` from the
environment, the output bytes written, then the exit status). `:argv0` is optional (default `FileCheck`): the C++ tool's
messages name its `argv[0]` (`FileCheck: Unknown command line argument ...  Try: 'ARGV0 --help'`), and lit runs it by its
full path, so the oracle passes the host tool's path there to compare byte for byte. A String `:stdin` is encoded as UTF-8;
bytes are taken as they are. `run-bytes` is `run` with `:stdout` and `:stderr` left as byte strings (one char per byte).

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
| `bin/filecheck` | the command line, `self-check` (A2's, doc/mlir/LIT.md) and `oracle` |
| `test/mlir/filecheck_oracle.ae` | `bin/filecheck oracle`: the oracle pairs |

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
pure function of them).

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

Measured 2026-12-08 on the VM (arm64, stage 0 of q620 as the tools' host, the namespaces evaluated from the checkout, one
process, `GOMEMLIMIT=2500MiB`), against the host's FileCheck on the same files. The input is MLIR's biggest test by CHECK
lines, `mlir/test/Dialect/Vector/canonicalize.mlir` (4,424 lines, 194 KB); the check files are made from it
(`.tmp/bench/`, not kept):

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

## What is left

- Speed: the port is 60 to 100 times slower than the C++ tool (a few milliseconds a directive, 0.44 s to start). The
  matcher's lazy DFA is built anew for every distinct regex; `step` could be dispatched by `case` over the opcodes, and the
  regexes could be compiled into the namespace by c2j once the crop is embedded (the namespaces are evaluated today).
- The "Did you mean" ties (DECISION 3) and `--print-options` (DECISION 4).
- A crash of the C++ tool is reproduced only as its status (the `-D#VAR=` case); no other crash is known.
- The crops' use: A2's measure of what `arbace.filecheck` unlocks in the crops (doc/mlir/LIT.md, "Phase 2") can now run with
  `--filecheck arbace`.
