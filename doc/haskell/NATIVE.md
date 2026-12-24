# repr/haskell's native reader

Haskell text read into GHC 9.14.1's parsed tree (`HsModule GhcPs`) by Arbace code alone, no GHC at
read time, written as the helper's dump of mode `:lines` (SPEC §8.2), so that the converter
(`arbace.repr.haskell.convert`) makes the same Haskell forms from either reader. The helper
(`tools/hsdump`, GHC's own parser through its API) stays the oracle: `bin/repr-haskell
native-check` compares the two readers. Built on 2026-11-04 (branch `haskell-native`, from main at
`46d04247`), from the corpus's pinned source tarball, `ghc-9.14.1-src.tar.xz` (SHA-256
`2a83779c...101e77`), read in place; the tarball ships the Alex and Happy sources as
`Lexer.x.source`, `Lexer/String.x.source`, `HaddockLex.x.source` and `Parser.y.source` (GHC's
repository's `Lexer.x` ... `Parser.y`) beside their generated `.hs`.

## The parts

| part | file | ports |
|---|---|---|
| lexer | `arbace/repr/haskell/lex.ae` | `compiler/GHC/Parser/Lexer.x` (and `Lexer/String.x`, `Lexer/Interface.hs`, `String.hs`, `CharClass.hs`) |
| header and options | `header.ae` | `GHC/Parser/Header.hs`'s `getOptions` (as the helper records the pragmas), the `-X`, `LANGUAGE`, `OPTIONS_GHC` flags with `impliedXFlags` and the languages' sets (`GHC/Driver/{DynFlags,Flags,Session}.hs`), `mkParserOpts`' bits |
| LALR(1) tables | `happy.ae` (generator), `tables.ae` (generated) | Happy's construction over `GHC/Parser.y` (no Happy code: Happy's own output, the tarball's `Parser.hs`, is the check) |
| LR driver | `parse.ae` | the template of Happy's generated parser (`happyDoAction`, `happyFail`, the error token) |
| actions | `rules_module.ae`, `rules_decl.ae`, `rules_expr.ae` | `GHC/Parser.y`'s actions, one `defrule` per alternative, keyed by the rule as written |
| post-processing | `post.ae` (expressions, patterns, commands, bindings), `post_decl.ae` (declarations, types) | `GHC/Parser/PostProcess.hs`, the builders of `GHC/Hs/{Utils,Type}.hs` |
| Haddock | `haddock.ae`, `haddocklex.ae` | `GHC/Parser/PostProcess/Haddock.hs`, `GHC/Parser/HaddockLex.x` |
| data | `ast.ae` | the dump's representation: spans with their buffer positions, `(L span x)`, nodes, names; the action registry |
| unlit | `unlit.ae` | `utils/unlit/unlit.c` |
| C preprocessor | `cpp.ae` | none: a clean-room implementation of GCC's traditional mode, judged against gcc 15.2.0's `cpp -traditional` as a black box (below) |
| driver | `driver.ae` | `GHC/SysTools/Cpp.hs`'s doCpp (its arguments and macros), `GHC/Unit/State.hs`'s units in scope and preload closure, `GHC/Driver/Pipeline`'s order (unlit, then CPP), the installation's `settings` and package database read as data |
| entry | `native.ae` | `read-text`, the preprocessing, the dump's forms, the check |

## The decision: a generated LALR parser, not a hand-written one

The task named two ways to port `Parser.y`: a hand-written parser following the grammar, or a port
of Happy's LALR construction generating tables from it. Built: the second, with the generated
parser's driver written after Happy's template and the actions ported by hand.

- **Layout is half in the grammar.** The Haskell report's parse-error(t) rule, which closes an
  implicit block when the next token cannot continue it (`let x = 1 in x`, `(case x of y -> y)`, a
  `where` after a `case`'s alternatives), is in GHC Happy's error token: `close : vccurly | error
  {% popContext }`. Where it fires is decided by the LR automaton: the state in which a token has no
  action, after the default reductions Happy chose for that state, and whether that state shifts
  `error`. A hand-written parser would re-derive that rule per construct and differ from GHC wherever
  the derivation is off; the generated automaton is GHC's by construction.
- **The grammar's conflicts are resolved in the grammar.** 50 `%shift` annotations resolve 264
  state/terminal conflicts (the `if`'s body grabbing an operator chain, `exp10 -> fexp`, the empty
  activations of pragmas, `(,,)`...), and one grammar parses expressions, patterns and arrow
  commands alike (the `ECP` productions). Generating from `Parser.y` keeps all of that as GHC has it.
- **It is checkable.** `bin/repr-haskell tables --check` proves the generated tables equal to
  Happy 1.20.1.1's in the tarball's `Parser.hs`, state for state with the same numbering (907
  productions, 1,537 states, every action and goto, the default actions included), and the committed
  `tables.ae` equal to a fresh generation. A port read the other way (decoding `Parser.hs`'s tables)
  would carry generated data with no generator; it serves as the check instead.
- **It moves with GHC.** A new GHC's grammar regenerates the tables; its new or changed alternatives
  show up as rules without an action (`parse/missing-actions`), every action being keyed by its
  rule as `Parser.y` writes it (`"exp10 : '-' fexp"`), parameterized rules (`exp_gen(IEXP)`,
  `alts(PATS)`) once for all their instances.

The cost: a generator of 1,600 lines and a 209 KB table file (base-36 rows, decoded in about 0.1 s).
The lexer is the other way round: hand-ported from `Lexer.x`'s rules with Alex's semantics (at each
position the longest match among the current start code's rules whose predicates hold, the earlier
rule on a tie, empty rules included, also at the end of the input), not generated by a port of
Alex's DFA construction: its regular expressions are small and its actions are code, and a
hand-written scanner dispatches on the first character where a 256-byte DFA would need Alex's
Unicode trick (`adjustChar`'s classes) reproduced in its tables.

## How it reads

1. The header pragmas (`getOptions` with the lexer's `option_prags` start code) give the module's
   flags over the configuration's (the corpus's language, extensions and `-haddock`); the extensions
   on (implied ones included) give the lexer's bitmap (`ExtBits`, `mkParserOpts`).
2. The lexer (one mutable state, `PState`'s fields) gives tokens `[kind value span]`, spans
   `[file l1 c1 l2 c2 b1 b2]` with GHC's buffer positions (code points; columns code points with
   tab stops of 8); comments are skipped (mode `:lines` needs none), documentation comments are kept
   for the Haddock pass.
3. The driver runs `parseModuleNoHaddock` (`parseSignatureNoHaddock` for an `.hsig`); each reduction
   calls its rule's action with the lexer state (for `getBit`, `popContext`, `pushModuleContext`).
4. An `ECP` (`forall b. DisambECP b => PV (LocatedA b)`) is a fn of the mode, `:expr`, `:pat` (a
   `PatBuilder`) or `:cmd`; `DisambECP`'s methods are fns of the mode; `checkPattern` turns a
   `PatBuilder` into a `Pat`. A `PV` computation runs where GHC runs it: a monadic action's at the
   reduction, a pure action's when its value is used.
5. With `-haddock`, the Haddock pass inserts the documentation comments (`addHaddockToModule`).
6. The tree is written with the dump's spans (`[l1 c1 l2 c2]`, the file first when not the
   module's) and the dump's forms (`(hsdump/config ...)`, `(hsdump/pragmas ...)`).

Exact-print annotations are not built (mode `:lines`' dump has them as `nil`); where GHC computes
a node's location from a token (`comb2` with a token, `stmtsLoc`'s leading semicolon, an `@`'s
`InvisPat`), the token's span is used.

The nesting bound (queue 847, after-tag 74 and 45): a PV value runs the values it was made of, so
a text nested N deep is N nested calls when it runs, and GHC's own perf test `parsing001.hs` (one
application of 84,092 arguments) ended the evaluated reader in a `StackOverflowError`. The driver
now keeps each value's depth beside it (`arbace.repr.haskell.parse`'s `value-depth`: a PV value
one deeper than the deepest it was made of, a value passed through or not a PV value no deeper)
and refuses a value past `post/*max-nest*`, 1,000 (`REPR_HASKELL_MAX_NEST`, decimal digits 1 to
2^63-1, anything else refused naming the variable), before any of them runs: `haskell: the PV
values nest 1001 deep, past MAX-NEST (1000)`, ex-data `{:haskell/refused :nest}`; its stack is
bounded at 8 times that, a right-nested type's arrows (`haskell: the parser's stack entries nest
8001 deep, ...`). The flat chains, a list literal's elements, a do block's statements, a case's
alternatives and guards, whose forms are flat, are walked without recursion (`post/chain-pv`) and
count one level in all; an application's arguments and an operator chain nest in the forms
(`HsApp`, `OpApp`) and count one a link. Over GHC 9.14.1's testsuite (the 11,064 modules read
without CPP, 2026-12-20), the deepest value is 514 (`perf/compiler/T13379.hs`, a chain of `>>`),
then 507 (`perf/compiler/T8095.hs`, a type of 500 nested `Succ (`, also the deepest stack, 1,017
entries) and 409 (`ghci/should_run/GHCiPrimCall/GHCiPrimCall.hs`, an application of 400
arguments): a margin of 1.9 over GHC's own stress tests. Every module's tree and messages are the
same as before but `parsing001.hs`'s, now refused by name. A `forall` type, which nests with no PV
value, counts one level (847's review, H2). The tree's walks after the parse (`ast/to-dump`,
`native`'s `write-dump` and `write-form`) run under a red zone (`arbace.repr.haskell.stack`, a copy of
repr/rust's `ensure-sufficient-stack`: past 7,000 evaluated calls the walk goes on in a new thread),
so that a text the bound takes is also dumped: 999 nested lambdas, a `forall a. a ->` chain and
nested `forall a.` 999 deep read and dump through `bin/repr-haskell read --reader native` (the
review's 950 lambdas died in `write-dump` before). Queue 859 (item 168) put the later walks under the
same red zone, each function that is the only one on some cycle of its call graph: the Haddock pass
(`hdk-type`, and the run of `hdk-seq`, through which every computation that nests others runs), the
converter (`type-form`, `expr`, `pat`, `rhs-forms`, `stmt-form`, MINIMAL's formulas, `with-files`'
walks), the writer (`write-form`, `data-of`, `first-diff`), the printer (`type!`, `field-wrapper!`,
`expr!`, `pat!`, `decl!`, `stmt!`, MINIMAL's formulas, `lift-all`, `full-data`'s walk) and mode
:full's walks (`full`'s `walk-forms` and `rebuild`, and `native`'s `remap-tree`, which runs only on a
module with a `{-# LINE #-}` pragma of its own: its review's F1, 999 lambdas and one pragma died there
inside the bound of 1,000, the job with them). Before it, at a bound of 2,000 a `forall a. a ->`
chain 1,999 deep read and then died in the converter (`type-form`, `StackOverflowError`), and under
`-haddock` 7,993 documented arrows (the stack's 16,000 entries) died in the Haddock pass's run, the
job with them. At 2,000 every kind of the bound's test, as deep as the bound takes, now reads in
mode :full and prints back byte for byte through the real tool; at a bound of 6,000 the walks after
the parse hold as well, and since after-tag 197 so does the parse's own post-processing of patterns
(`post/check-pat` under the red zone, through which every recursion of `check-lpat` passes: 2,999
nested constructor patterns and 5,900 parentheses in a pattern died of `StackOverflowError` before;
`bounds_test` reads 2,999 and 5,998, as deep as 6,000 takes). One recursion inside the bound
is not under the red zone: the messages' printer (`pprhs` and `doc`), when a rejected module's message
prints a deep tree (`type (a -> ... 3,900 times) = b` dies of `StackOverflowError` in `doc`, the job
with it); the red zone alone does not cure it, since `doc` makes the whole layout, whose size grows
with the square of the depth (6,000,000 characters at 2,000 arrows).
`bin/repr-haskell bounds` holds the bound (the step `haskell-read-essential`):
test/haskell/bounds_test.ae; test/haskell/walks_test.ae, the walks on trees 12,000 levels deep and the
red zone's own properties, the exception it passes on and its headroom; the real tool on the 999 cases
and 1,000 lambdas; and in mode :full, at 1,000, four modules read and printed back (lambdas with a
LINE pragma, the `-haddock` forall chain and arrows, constructor patterns). `bin/repr-haskell bounds
--at-2000` is the 2,000 control, the step `haskell-bounds-2000` of the full tier.

## CPP, unlit, hsc2hs

Before 2026-11-04 (branch `haskell-pp`) left to GHC's driver, the helper's `cpp` verb writing the
text GHC parses (`FILE.hspp`, with its configuration `FILE.hspp.edn`); now native but for hsc2hs.
GHC's driver runs, before it parses (`GHC.Driver.Pipeline.preprocess`), unlit on a literate module,
then the Haskell C preprocessor when `CPP` is on (the configuration's flags, `-cpp`, or the header
pragmas of the module's text, unlit's for a literate one), and the native reader does the same:

- **unlit** (`unlit.ae`, a port of GHC's `utils/unlit/unlit.c` as `runUnlitPhase` runs it, `unlit -h
  FILE FILE OUT`): `#line 1 "FILE"` first, a bird track's line with a space for its `>`, a
  `\begin{code}` block's lines as they are, every other line blank; tabs outside the blocks expanded to
  stops of 8 (`egetc`), `#` lines kept, a `#!` line dropped; a program line next to a comment line, a
  missing `\end{code}` and a script without code are errors, as unlit's exit status makes them GHC's.
  Checked against the installation's `unlit` on the crop's two literate modules and five of the
  corpus's (the `Setup.lhs` scripts, `UseCases.lhs`, `Memo1.lhs`): byte for byte.
- **CPP** (`cpp.ae`): GHC's "Haskell CPP command" is `cc -E -undef -traditional` with `-x
  assembler-with-cpp`, GCC's traditional mode. `cpp.ae` is a clean-room implementation (2026-11-04,
  branch `haskell-cpp`, replacing the port of GCC's libcpp the branch `haskell-pp` made, GPL-3.0, not
  merged): written from the documented behaviour of traditional mode, no GCC code read, and judged
  against Alpine's gcc 15.2.0 `cpp -traditional` run as a black box, its output and line markers
  observed on probe inputs. The behaviour it implements, as observed:
  - the text is not tokenized: copied as it is, identifiers (`[A-Za-z_][A-Za-z0-9_]*`; no `$` in
    assembler mode, digits before a letter are not a number: `0x` with a macro `x` expands it) looked up
    as macros outside quotes; a quote (`'` or `"`) runs to its match or to the line's end (so in Haskell
    `foldl'` quotes the rest of its line: no macro after it expands, no `/*` after it opens a
    comment), a backslash outside quotes keeps the quote or backslash after it from counting; C block
    comments removed without a space in text and in a `#define`'s body (after its parameters are found:
    `a/**/b` substitutes both), as a space elsewhere in a directive; backslash-newlines (blanks between
    allowed) spliced before anything, a string gap's first backslash with them; CR LF and a lone CR are
    newlines;
  - directives only with the `#` in the line's first column (blanks and comments between it and the
    name); in assembler mode a `#` line whose name is no directive (`#!`, `#-}`, `# 12`) is text, its
    macros expanded; `#pragma`, `#ident`, `#warning` print nothing, but the pragmas libcpp runs
    itself (`once`, `push_macro`, `pop_macro`, `GCC poison`, `system_header`, `dependency`, `warning`,
    `error`) bring the output to the line after them, a `pop_macro` that restores a definition with one
    newline more, and a few others make gcc fail (`GCC diagnostic`, `GCC target`, `message`...); a
    skipped group still tracks comments and quotes, and its conditionals' structure is checked; a line
    is numbered by the line it begins on, a splice at its start included;
  - a function-like macro's `(` is looked for past blanks, comments and newlines, out of an expansion
    into the text after it; not found, the name and the blanks stay, newlines included (the output's
    line count then off, as gcc's), but at the end of the file; its arguments are taken as written,
    across lines (a newline a space, a quote running past the line's end, a `#` line inside them
    text), substituted unexpanded, in the body's quotes too (an argument's `"` backslashed in a `"`
    quote of the body), then the whole rescanned with the text after it (`f(1)(2)` with `f` giving a
    function-like name expands both; a quote an expansion opens runs on into the text); `F( )` of a
    macro without parameters is an error, `F()` of one with one parameter an empty argument;
  - a macro is disabled in the text of its own body, not in its arguments' text: each char of an
    expansion carries the set of the macros disabled where it was read (a function-like macro's at its
    `(`), and meeting a disabled macro is gcc's error "detected recursion" (traditional mode does not
    leave it unexpanded: `#define X X+1` then `X` fails), while `F(F(1))` and `#define F(a) a F` then
    `F(1)(3)` expand;
  - `#if` is expanded by the same scan (`defined X` and `defined(X)` kept, from a macro too;
    `__has_include` answered) and evaluated with C's conversions over 64 bits, a constant unsigned only
    with a `u` (`0xFFFFFFFFFFFFFFFF` is -1), `L'a'` but not `u'a'`, `true` 0, a division by zero an
    error only when evaluated; `__LINE__` is the line the scan has reached (the end of an invocation
    over lines), `__COUNTER__`, `__INCLUDE_LEVEL__`, `__BASE_FILE__`, `__FILE_NAME__` as gcc's;
  - the output: `# 0 "file"`, `<built-in>`, `<command-line>`, the `-D`/`-U` as that pseudo-file's lines
    1 to n, `stdc-predef.h` preincluded then the `-include` files at its line n, `# 1 "file"`; each
    logical line printed at its first line, its embedded newlines not counted; a gap before a line,
    from directives and skipped lines, of under 8 lines given as blank lines, else a marker `# N
    "file"` (` 3 4` in a system header); an `#include` brings the output to the line after it, then
    `# 1 "header" 1` (` 3 4` for one found in a system directory), and back `# N "parent" 2`; `#line`
    prints its marker at once;
  - the include search as gcc's: the including file's directory first for `"..."`, the `-I`
    directories (each kept once, a nonexistent or system one dropped) then the system ones; found files
    cached by name and directory, the search's first directory and the one the file was found in, so
    that a later search meeting either finds the same file: the multiple-include optimization (a file
    wholly inside `#ifndef X` or `#if !defined X`, `X` then defined, is not entered again, no marker)
    applies to it, while `MachDeps.h`'s `"ghcautoconf.h"` (found in its own directory, a directory
    object of its own) does not keep `<ghcautoconf.h>` out, its guard then skipping it.
  The host's answers it reads are recorded, never asked at read time (`cpp/host`: the system include
  directories, the macros gcc predefines under `-undef` in assembler mode, gcc 15.2.0's, Alpine's).
  Not covered (an error when met): `__DATE__`, `__TIME__`, `__TIMESTAMP__` (their value is the run's
  time), `#assert`, `#unassert`, `#embed`, `__has_feature` and the like (gcc too rejects variadic macros
  and `__has_embed` in traditional mode); `#pragma GCC system_header` and
  `GCC poison` only bring the output's lines up (their effect not kept); NUL bytes and gcc's diagnostics' wording are not reproduced (an error is
  an exception, a warning nothing).
- **GHC's arguments** (`driver.ae`, after doCpp): the `-D`, `-U` and `-optP` flags first (opt_P), the
  command line's `-I` directories, the include directories of the preload units, the command line's
  again (the home unit's), `-include` the rts's `ghcversion.h`, `-Dlinux_BUILD_OS
  -Dx86_64_BUILD_ARCH -Dlinux_HOST_OS -Dx86_64_HOST_ARCH` (the settings' target), `-D__GLASGOW_HASKELL_TH__`,
  `__GLASGOW_HASKELL_ASSERTS_IGNORED__` under `-O`, `__SSE__ __SSE2__` on x86, `-D__IO_MANAGER_MIO__=1`,
  and `-include` the header of `MIN_VERSION_pkg` macros of the units in scope (every exposed
  package's latest version, or under `-hide-all-packages` the `-package` ones). The installation is
  read as data from `--libdir` (`ghc --print-libdir`): its `settings` (the target, the CPP command, the
  base unit) and its package database (`package.conf.d/*.conf`: names, versions, ids, dependencies,
  include directories), so the dump's configuration has the helper's keys `:ghc-unit`, `:target`,
  `:os`, `:arch` for every module, and `:cpp` is the native reader's own record of its run.
  `-optP` is a hasArg flag, its option attached (`-optP-C`) or the next argument (`-optP -C`;
  `driver/opt-p-args`). Of its options the native CPP takes `-D` and `-U` as defines, `-C` (`:comments`:
  a text line's comments kept, their newlines moving the output's line on) and `-ffreestanding`
  (`:freestanding`: `__STDC_HOSTED__` 0, no `stdc-predef.h` preinclude); another is refused by name,
  `{:class :cpp-option}` (`driver/cpp-options`; hs-attach-14-1224, GHC's testsuite's driver/T3389.hs). A `-D`
  or `-U` with no name takes the next option as its name, as gcc's driver does (`-optP-D -optPX` is `-DX`), one at
  the end refused in gcc's words ("argument to '-D' is missing"); a bare `-optP` at the end is refused in GHC's,
  "missing argument for flag: -optP" (read-print-diff-3-1224; both had been empty).

  One choice is canonical where GHC's is not knowable: GHC writes the `MIN_VERSION` header's blocks,
  and closes the preload units from the `-package` flags, in the order of its unit map's keys, the
  uniques its process gave the units' names (a run of `ghc -E` on the same module gives the same
  order, nothing outside GHC's process can compute it). The native reader closes the units from the
  flags in their order and sorts the header's blocks; `:macros` (and `:files`' `<macros>`) is the
  SHA-256 of the header with its blocks sorted, the helper's too since its version 5. The order of
  the include directories GHC passes was the reader's in every module checked (it matters only when
  two directories hold a header of the same name). A literate module's CPP input is unlit's
  temporary file, `<unlit>` in the record (the helper's since version 5), and the MIN_VERSION
  header's `<macros>`, as its markers name them.
- **hsc2hs stays the helper's.** An `.hsc` module's text is what a C program prints: hsc2hs writes a C
  file from the `.hsc` (`#{size ...}`, `#{const ...}`, `#{peek ...}`), compiles and links it with the
  host's C compiler against the module's headers and runs it; the values are the target's ABI's,
  which only that compiler knows. The native reader reads the helper's hsc2hs output `X.hs`
  (written beside the `.hsc`, as a Cabal build's), preprocessed natively, with the helper's
  `:hsc2hs` record (its `cpp` verb's `X.hs.hspp.edn`).

## Faithful to the helper

The native dump reproduces the helper's dump, including two of its choices: an `OPTIONS_GHC`
pragma is recorded as `options`, as the helper's `pragName` reads the word three characters after
the token of the pragma's options (on the buffer's line that the token's line number names, as
`StringBuffer`'s `atLine` finds it, so in a preprocessed text the line its markers number); and, as
GHC's lexer does, a line marker inside a block comment leaves a `bol` start code pushed
(`popLinePrag1` does not pop in a comment, `parseNestedPragma` pops once), so the token after the
comment is checked against the layout.

The dump's configuration names what the reader knows: the GHC it reads for (`:ghc "9.14.1"`), the
GHC installation's keys (`:ghc-unit`, `:target`, `:os`, `:arch`, from its package database and
settings), the language, extensions, flags and unit, `:reader :native`, the preprocessing's record
(`:cpp`, `:unlit`) of its own run; `:hsc2hs` is the helper's (above). The check compares the forms
with the native configuration, not the helper's.

## Checks

```sh
bin/repr-haskell tables --check      # the generated tables against the tarball's Parser.hs
bin/repr-haskell native-check        # test/haskell/native-check.txt: the crop's samples and a sample
                                     # of the boot libraries, against the helper, as trees and as forms
bin/repr-haskell read --reader native -o DIR FILE... --ghc FLAG...   # read natively, then convert
```

`native-check` dumps each listed module with the helper (mode `:lines`, the corpus's flags and
hsc2hs arguments), preprocesses it natively from the helper's directory and compares the text with
the helper's `cpp` verb's, byte for byte (`pp` when it differs; the MIN_VERSION header's and unlit's
temporary names as `<macros>` and `<unlit>`), reads it natively with the dump's flags, compares the
trees and the header pragmas as data, then converts both dumps, the native one with the native
configuration, and compares the forms as text; report `.tmp/repr-haskell/native-check/report.edn`.
A module whose helper dump the converter rejects is counted apart (`converter`: the trees equal,
no forms).

Results on 2026-11-04 (stage 0 `/root/arbace/target/seed/amd64/arbace`):

- `tables --check`: 907 productions and 1,537 states equal to `Parser.hs`'s, 264 conflicts resolved by
  `%shift` as Happy resolves them; `tables.ae` equal to a fresh generation; 3.7 s.
- `native-check`: 54 of 54 modules equal (since: 60 of 60, with `test/haskell/rare/`'s four and
  `test/haskell/cpp/`'s two, the preprocessing native, below), trees, pragmas and forms: the crop's 17 samples
  (`test/haskell/`: the worked example, mode `:full`'s and the layout's samples, R5's and R6's cases
  with a CPP inclusion, a signature, boot files, two literate modules, an `.hsc`, alex's output with
  and without CPP, HR26's `{-# LINE #-}` module, the interface cases) and 37 boot-library modules of
  22 packages, 12 of the 54 through CPP, unlit or hsc2hs; 7.6 s natively (141 ms a module, at most
  1.2 s: `Data/Text/Lazy.hs`), 21 s with the helper's runs.
- Wider samples while building, not committed: 119 more modules without preprocessing (6 a package,
  seeded), 88 preprocessed ones (3 a package: CPP, `Setup.lhs`, `.hsc`), the 25 `.hs-boot` files, all
  equal; three modules of rare syntax (arrows, Template Haskell's quotes and splices, `TransformListComp`,
  linear and required type arguments, type abstractions, GADT records, data families, `RULES`,
  `SPECIALISE`, `ANN`, `COMPLETE`, foreign declarations, warnings naming identifiers) with and without
  `-haddock`: trees equal (the converter rejects all three, the helper's dumps as well: `HsProc`,
  `{-# ANN module #-}`'s nullary provenance, a quasi-quote in a type). The declarations' port was also
  run over the corpus's existing dumps (1,316 of its 1,345 modules: 879 without preprocessing, 347
  with CPP, 90 `.hsc`), trees equal; the Haddock pass over 178 corpus modules and 10 synthetic ones,
  from the helper's trees without `-haddock`, equal to its trees with.

Results with the native preprocessing (2026-11-04, branch `haskell-pp`, the helper at version 5):

- `native-check`: 60 of 60 modules equal, the preprocessed text, the trees, the pragmas and the
  forms (the native `:config` with its own `:cpp` record): 14 of them through CPP or unlit (the
  helper's 12, `test/haskell/cpp/Trad.hs`, GCC's traditional cases: quotes, primes, a comment,
  function-like macros over lines, an escaped newline, guarded headers included twice, `#!` and an
  indented `#` passed through; `Lit.lhs`, a literate module through CPP), 10.1 s natively.
- The first agent's 88 preprocessed modules (3 a package of the corpus: CPP, the `Setup.lhs`
  scripts, `.hsc`), as a native-check list: 88 of 88 equal, 36 s natively (one had shown the
  multiple-include optimization's keying, above).
- GCC's own output on a sample through `ghc -E -keep-tmp-files` (the command line and the
  MIN_VERSION header GHC wrote): byte for byte.

With the clean-room preprocessor (2026-11-04, branch `haskell-cpp`), the same checks: `native-check` 60
of 60 equal (`:full` 57 equal and the same 3 the converter rejects), the 88 preprocessed modules 88 of 88
(`:full` 84 and the same 4); and a differential probe set run through gcc's `cpp -traditional` with GHC's
flags shape (`-undef -traditional -I... -include ... -D... -U... -x assembler-with-cpp`, also with nine
`-D`s) and through `cpp.ae`, compared byte for byte: 1,072 small inputs (the behaviours above one by one,
`#if`'s arithmetic, includes and their markers, system headers, pragmas, and randomized mixes), 466
with an output equal to gcc's and 606 that gcc rejects rejected too.

## Mode `:full`

Since 2026-11-04 (branch `haskell-pp`) the native reader also writes the dump of mode `:full`
(`read --reader native --full`, `native-check --full`): what the converter's mode `:full`
(`arbace.repr.haskell.full`) reads of the helper's `dump --full`, made from the native lexer, so that
the forms keep the comments and the layout and print back byte for byte (the full layout, the text
level's `roundtrip --text` path). The helper's dump --full has, besides mode `:lines`' tree:

- the exact-print annotations, as discarded forms (`#_`): the converter reads none of them (its
  facts of the annotations are found in the tokens, `:hs/where`, `:hs/parens`), so the native dump
  has none, and its tree is mode `:lines`';
- `(hsdump/text ...)`, the text the positions refer to: the source, a literate module's own; a CPP
  module's module view (`module-view`: each line of the module's file, the output line the line
  markers attribute to it), with the HR26-HR28 `{-# LINE #-}` lines for a text with pragmas of its
  own (`module-view-pragmas`, `:cpp`'s `:view-markers`);
- `(hsdump/tokens ...)`, GHC's lexer's tokens of the module's file (lexTokenStream: the raw token
  stream, comments as tokens, `{-# LINE #-}` pragmas not applied; the native lexer's `tokens`), the
  layout's zero-width ones left out, a comment's marked `:c`; a literate module's text that unlit
  leaves out as comments (`literate-tokens`, the helper's literateTokens), also inside a token GHC read
  across those lines (a block comment, a string gap over bird tracks), which mode :full's converter drops
  (`full/uncovered`, hs-attach-14-1224: the token's text holds them; the dump stays the helper's), for a
  literate module's dump alone (`:unlit`; read-print-diff-3-1224: another's overlap a lexer's fault, refused loudly);
- for a module with `{-# LINE #-}` pragmas of its own (an `.hsc` module's hsc2hs output, alex's
  and happy's output), physOf's places (R6, HR25: `phys-of`): GHC's positions, which the pragmas put
  in the `.hsc` (or the `.x`) where an expanded construct makes more lines than it had, remapped to
  the places in the text of the tokens they name (the nearest pair of a start and an end), the
  tree's spans with them, the pragmas as comments.

`native-check --full` compares the text, the tokens, the tree, the forms of mode `:full` (the native
with its own configuration) and the native forms printed in the full layout with the text, byte for
byte. Results (2026-11-04): over `test/haskell/native-check.txt`, 57 of 60 equal and 3 that the
converter's mode `:full` rejects for the helper's dump as well, their texts, tokens and trees
equal (`Incl.hs` and `Trad.hs`, whose texts include Haskell from another file, `Lit.lhs`, a literate
module through CPP: R5's and R6's known limits of mode `:full`); over the first agent's 88
preprocessed modules, 84 equal and 4 the converter rejects for the helper as well (`filepath`'s and
`os-string`'s Windows and Posix modules, whose text is an `#include` of another file); the `.hsc`
module, alex's outputs with and without CPP and HR26's module included, equal.
`test/haskell/full/Space.hs` (tabs, a CRLF, trailing blanks, a form feed, Unicode syntax...) read
natively and printed: byte for byte.

### The converter's limits of mode `:full`, lifted (2026-11-04, branch `haskell-full2`)

The 3 modules of the list and the 4 of the 88 that the converter rejected in mode `:full`, for the
helper's dump as for the native one, had two causes, both in the pairing of the full layout's tokens
with the dump's (`arbace.repr.haskell.full`), neither in the tree:

- **Haskell from another file** (`Incl.hs`, `Trad.hs`, `filepath`'s and `os-string`'s Posix and Windows
  modules: a CPP `#include` of a file whose text is Haskell). The dump's text is the module view (SPEC
  §2.8: the other files' lines dropped) and its tokens are the module's file's, so the tokens of the
  included nodes (the converter marks the first form of each file with `:hs/file`, R5) are in no text. The
  full layout (`print.ae`) now follows the forms' files: a node of a file other than the module's
  (`:file`, or `:hs/module-file` for an `.hsc`'s output) prints no token (`foreign?`; `at!` takes the
  file of a form, a documentation form's included, a pragma's not: its file only names a `{-# LINE #-}`),
  so the printed module is the module view byte for byte, as §2.8 defines the text level's reference.
  The forms keep the included nodes (the layouts of mode `:lines` print them with `{-# LINE #-}`). What
  it does not do is HR18 (c): the other files' text and tokens in the forms, which the module view would
  then hold whole; the helper's dump has neither.
- **A macro expansion in a literate module** (`Lit.lhs`: unlit, then CPP). The dump's text is the
  literate source, its tokens the lexer's on unlit's and CPP's output, so `x = __GLASGOW_HASKELL__` has
  the token `914` at the columns of three of the source's characters. `full/expand-macros` finds, where
  the printer's token is not the source's at a position, the identifier there (the macro's name) and
  replaces it in the text by the token, when the dump's span has the token's width, so that the text is
  the source with its object-like macros expanded and the later tokens of the line at their columns: the
  text the forms print back (as a CPP module's, which is the preprocessed text, never the source with its
  macros). A function-like macro or an expansion of several tokens is still an error. `native-check`
  expects that text (`want`).

Results (same day, stage 0 as above): `native-check --full` 60 of 60 equal (`:lines` 60 of 60), the 88
preprocessed modules 88 of 88 in `:full` and in `:lines`, and `bin/repr-haskell test`'s ten steps ok
(the samples' round trips, mode `:full` byte for byte, unchanged).

## The converter's fixes (2026-11-04, branch `haskell-pp`)

The three rare-syntax modules the native reader was checked on showed bugs of the converter
(`arbace.repr.haskell.convert`) that the corpus never reached, the helper's dumps rejected as the
native ones. Fixed, with their forms in SPEC §5.5 and the printer's support:

- arrows: `HsProc` and every command (`HsCmdArrApp`, `HsCmdArrForm` prefix and infix,
  `HsCmdApp`, `HsCmdLam`, `HsCmdPar`, `HsCmdCase`, `HsCmdIf`, `HsCmdLet`, `HsCmdDo`): a command's
  form is an expression's (the dump's constructors tell them apart; `paren-of` takes `HsCmdPar` as
  `HsPar`); the arrow applications at the positions of `exp : infixexp '-<' exp`, under `Arrows`
  only (syntax's `exp-needs-parens?`; without it `proc` is a variable, `-<` an operator);
- `{-# ANN module #-}`: `ModuleAnnProvenance` is a bare constructor (`con`, not `first`);
- quasi-quotes: in a type (`HsSpliceTy`'s `HsQuasiQuote`), and their text in every place (the dump
  holds it as `(L span "text")`, read as `second` of the string before);
- met on the way: declaration quotes `[d| |]` (`(:quote-decls d*)`), `TransformListComp`'s
  `TransStmt` (`(then ...)`, the qualifiers it holds flattened before it), `OverloadedRecordDot`'s
  `FieldLabelString`, `rec` printed under `Arrows`, and the layout layout's `'[ 'A` (glued it read
  as the character literal `'['`).

The modules are `test/haskell/rare/` (the three and `S4.hs`, more commands and quasi-quotes), in
`native-check`'s list and in `bin/repr-haskell test`'s step 10 (braces and layout layouts' trees
and lines, mode `:full` byte for byte). The forms of the corpus's modules that use `proc` as a
variable (Cabal, process, unix) are unchanged.

Correction (2026-12-10, branch `hs-rare-1210`): of this section's work only the paragraph above reached main
(cc6d2bf10, 2026-11-07, which took branch `haskell-pp`'s text in): `test/haskell/rare/`, the converter's fixes and
step 10 of `bin/lib/repr-haskell/test` were never committed, so the oracle tier's `haskell-native-oracle` failed on
`native-check.txt`'s four `test:rare` lines. The four modules were recovered on 2026-12-10 from the repository's
unreachable blobs (`git fsck --unreachable --no-reflogs`; a `git add` of `haskell-pp` that no commit kept): `S1.hs`
81b6c2de, `S2.hs` 1cac40d6, `S3.hs` 2356dbdb, `S4.hs` 79a498e3, one blob each, a draft: GHC 9.14.1 rejects the
drafts of `S1.hs` (`type` in the export and import lists) and `S3.hs` (`\case`, a multi-way `if`) with
`native-check`'s flags (`-haddock`), so `ExplicitNamespaces` was added to `S1.hs`'s pragmas and `LambdaCase,
MultiWayIf` to `S3.hs`'s, nothing else changed. `native-check` over them, both modes: 4 of 4 trees equal, all four
counted `converter` (the trees equal, the converter rejecting both readers' dumps: `HsProc`, the quasi-quotes,
`S2.hs`'s `Don't know how to create ISeq from: arbace.lang.Symbol`), which the check counts as a pass. The
converter's fixes listed above and step 10 survive only as unreachable blobs too (`convert.ae` 1da00071, on
`da3f92d48`'s version, 84 lines apart; `bin/lib/repr-haskell/test` f0116702, step 10 on the helper live, before
ORS12's records); taking them in is left open: until then step 10 does not exist and the forms level of the rare
syntax is not checked.

## The native reads' inputs (2026-11-07, branch `haskell-90`)

Since the crop's independence work (doc/haskell/FRONTEND-SURVEY.md, "As built: the crop's independence") the native reader is
the default of `bin/repr-haskell read --corpus` and of the round trip (`roundtrip`, its tree, layout and text levels), both
sides of it: the originals and the printed modules, read again. The helper is the oracle's (`REPR_HASKELL_READER=helper`, the
oracle tier's `haskell-roundtrip-oracle`; `native-check` compares the two readers). No GHC runs at check time, but three things
the host's toolchains made are still read, and they come from one pinned pack, `haskell-native-inputs-ghc-9.14.1`
(`test/haskell/records/haskell-native-inputs-ghc-9.14.1.{sha256,tsv}`, the store of `test/oracle-records/oracle.bash`), recorded
by hand on a host with GHC (`bin/repr-haskell record-native-inputs`; `--verify` compares a fresh recording with it member for
member):

| part | what | made by | read by |
|---|---|---|---|
| `sysroot/` | the files the native preprocessing reads outside the corpus's tree, under their absolute paths: GHC's `settings` and package database (`package.conf.d/*.conf`), its units' include directories (`ghcversion.h`, `MachDeps.h`, `ghcautoconf.h`, `HsBaseConfig.h`, ... and the RTS's headers), the C library's `stdc-predef.h` (the preprocessor's preinclude) | GHC's build and installation (Alpine's ghc package), musl-dev | `arbace.repr.haskell.cpp/*sysroot*` (`--sysroot DIR`): an absolute path P is read as DIR/P while it is still named P, so the dumps, the line markers and the `:cpp` records are the same as on the host |
| `configured/` | the headers the packages' configure scripts make (Cabal's build-type Configure: `unix`, `directory`, `process`, `time`) | `sh ./configure`, which runs the C compiler | copied into the extracted tree, where Cabal's build puts them (`corpus_fetch` runs no configure when the pack is pinned; `REPR_HASKELL_CONFIGURE=1` does) |
| `hsc/PKG/` | the corpus's 90 `.hsc` modules through hsc2hs: `X.hs` and the helper's record `X.hs.hspp.edn` | hsc2hs, which compiles and runs a C program | `X.hs` copied beside `X.hsc`, the record read by `read --hspp` |
| `LIBDIR` | the installation's path the reads name | | `--libdir` |

The member list is what a live native read of the whole corpus in both modes read (every `:cpp` record's `:files` outside the
tree; 2026-11-07: 1,345 modules each mode, none failing, 528 of them preprocessed by CPP or hsc2hs), with the installation's data
and include directories. The pack is keyed by the source tarball's SHA-256, the helper's identity (its `cpp` verb ran hsc2hs)
and the corpus's plan: a change to any is STALE until it is recorded again.

What would make these 1 (no toolchain's product read): the configure products and `MachDeps.h`, `ghcautoconf.h`, `ghcplatform.h`
derived from the target's facts (they are a few dozen `#define`s of sizes and features), the installation's package database
from the corpus's own `.cabal` files, and hsc2hs's run on ci (the C program hsc2hs writes, run by Arbace's C interpreter, as
`bin/hsi`'s programs' own C already is): FRONTEND-SURVEY's proposal HFS-I2, decided (a) and built (the next section): the pack is
the oracle tier's since, `REPR_HASKELL_INPUTS=pack`.

## The native reads' inputs: derived (HFS-I2 (a), 2026-11-08, branch `hs-inputs`)

The user's decision of 2026-11-07 (doc/haskell/FRONTEND-SURVEY.md, HFS-I2 (a)): the inputs the pack above held are derived, data
first, then hsc2hs's C program on ci. Since this branch the native reads (`read --corpus`, the round trip, `bin/hsi check`'s RTS
headers through `native-libdir`) read the tree `bin/repr-haskell target derive` makes (`.tmp/repr-haskell/target/derived`, kept by
the key of its inputs); `REPR_HASKELL_INPUTS=pack` reads the pack as before (the oracle tier's). Its inputs are the corpus's
pinned tarball (the parts `tsrc_paths` names, extracted into `.tmp/repr-haskell/target/src`), musl 1.2.6's pinned tarball (C's,
`bin/ci musl prepare`), and `test/haskell/target/`: `installation.edn` (the installation's names and choices: the units' ids and
ABI hashes, the ABI directory, the triples, the toolchain's commands the settings file names, the .buildinfo and GMP
substitutions; each fact's reason in the file) and `answers.edn` (the configure answers, computed). No GHC and no C compiler runs.

| member | made by | from |
|---|---|---|
| `settings` | `arbace.repr.haskell.target/settings-text`: hadrian's `generateSettings` order (bindist Makefile's `lib/settings`) | the facts' `:toolchain`, the triple, `c/target/abi.edn`'s word size, base's unit id |
| `package.conf.d/*.conf` (47) | `arbace.repr.haskell.cabal`: Cabal-syntax 3.16's field parser and conditions (each unit's `.cabal` or `.cabal.in`, finalized for x86_64 Linux with hadrian's flags; the `.buildinfo.in` before the library's fields), its free text, `showInstalledPackageInfo` (ipiFieldGrammar's order, `renderFields` over `arbace.repr.haskell.doc`); the reexports resolved over the dependencies' records; then the bindist's `patchpackageconf` | the tarball's `.cabal` files, the facts' ids and ABI hashes (a unit without modules: the empty fingerprint) |
| the units' installed headers | each `.cabal`'s `install-includes` found in its `include-dirs` | the tarball (89 of the RTS's and the libraries') |
| `ghcversion.h`, `ghcplatform.h`, `HsIntegerGmp.h`, `ghc-gmp.h` | hadrian's and configure's `@VAR@` substitutions | the project version, the triples, the GMP facts |
| `rts/EventLogConstants.h`, `rts/EventTypes.h` | `rts/gen_event_types.py`'s two outputs, its table read from the tarball | the tarball |
| the configure headers (`ghcautoconf.h`, `HsBaseConfig.h`, `EventConfig.h`, `HsTimeConfig.h`, `HsUnixConfig.h`, `HsDirectoryConfig.h`, `HsProcessConfig.h`) | `arbace.repr.haskell.configure`: config.status's rewrite of each template (`ghcautoconf.h`: `rts/configure.ac`'s guard and PACKAGE_ undo) | `answers.edn` |
| `DerivedConstants.h` | `arbace.repr.haskell.constants`: deriveConstants' `wanteds` read from the tarball's `utils/deriveConstants/Main.hs` and expanded by its definitions, its C file of `char derivedConstantX[1 + EXPR]` checked by ci's checker, the arrays' sizes read from `bin/ci annot` where Main.hs reads nm's, `writeHeader` | the tarball, the derived headers |
| `hsc/PKG/X.hs` | `arbace.repr.haskell.hsc2hs`: hsc2hs 0.68.10's direct mode (HSCParser, C, DirectCodegen, UtilsCodegen), the C program and its utilities' file built and run by `bin/ci run` | the tarball's `.hsc` and `template-hsc.h`, the derived headers |
| `hsc/PKG/X.hs.hspp.edn` | the record's `:hsc2hs` (command, version, file, the input's and output's SHA-256), as the native read takes it | |
| `stdc-predef.h` | musl's own | musl's tarball |

**The answers** (`bin/repr-haskell target probe`, run by `bin/repr-haskell-target probe`; `--verify` computes them again and compares, the `--full` step `haskell-target-probe` since HFS-I9 (b)). Each `#undef` of a template is a
check; its autoheader comment names the autoconf macro that defines it (AC_CHECK_HEADERS, AC_CHECK_FUNCS, AC_CHECK_SIZEOF,
AC_CHECK_ALIGNOF, AC_CHECK_MEMBERS, AC_CHECK_TYPES, AC_CHECK_DECLS, FP_CHECK_CONST, FPTOOLS_CHECK_HTYPE), and the others are the
configure.ac's own AC_DEFINEs, ruled one by one in `configure.ae`'s `manual-rules` with the configure.ac's logic (HAVE_EPOLL: the
header and epoll_ctl; HAVE_LIBRT: musl's empty librt and clock_gettime in libc; the I/O managers; the rts.cabal flags; AC_SYS_LARGEFILE;
AC_USE_SYSTEM_EXTENSIONS). A header is present when musl's tree (`make install-headers`' layout) or Arbace's `c/include` holds it; a
function when musl's sources define it (`bin/ci musl read`'s index); a declaration, member, type, macro or integer constant when ci's
checker accepts the test's translation unit (`bin/ci diagnose`, AC_USE_SYSTEM_EXTENSIONS' defines and the product's headers before
it); sizes, alignments, constants and FPTOOLS_CHECK_HTYPE's choice are printed by one program a product built and run by `bin/ci run`.
The two facts of the build host, `/dev/ptmx` and `/dev/ptc` (AC_CHECK_FILE), are Linux's.

**The comparison** (the oracle tier: `bin/repr-haskell target compare`, the derived tree against the pack member for member, an
`.hspp.edn` on its `:hsc2hs`): 337 of the pack's 337 members equal (2026-11-08): the settings, the 47 records, the
104 installed headers with DerivedConstants.h and the seven configure headers, the four configured/ files, stdc-predef.h, LIBDIR, and the
90 .hsc modules with their records. GHCi/FFI.hsc's C includes libffi's `ffi.h` (rts.cabal's use-system-libffi: the system's libffi,
neither musl's nor GHC's tarball's): since HFS-I11 (a) (FRONTEND-SURVEY's "As built: HFS-I9 (b), HFS-I11 (a)") `ffi.h` and `ffitarget.h`
are derived from libffi 3.8.0's pinned release tarball (`test/haskell/target/libffi.edn`) as its configure makes them, into the tree's
`sysroot/usr/include`, named in `SYSTEM` (the comparison leaves them out: the pack holds no system header but stdc-predef.h), and
`target hsc` gives every module's program that directory last, as gcc's `/usr/include`.
The tree holds nothing the derivation does not make: DerivedConstants.h and the 90 `.hsc` modules' outputs are ci's, `bin/repr-haskell
target hsc` (below), never the pack's.

**ci's outputs read in place (decision 94 (b), the user, 2026-12-21; queue 889).** Until then the derived tree held the pack's
GHC-made DerivedConstants.h and the 90 `.hsc` modules' outputs (181 members, named in `BORROWED`), and every step but
`haskell-roundtrip` read them: after-tag 192 had made ci's outputs a thing a step asked for (`REPR_HASKELL_HSC=ci`, a copy of the
tree, `derived-ci`, with them in place). The user ruled that every step that reads the derived tree reads ci's outputs in place,
and that the keys move. As built:

- **The tree.** `target derive` copies nothing from the pack: no `BORROWED`, no `hsc/`, no DerivedConstants.h (`derive.log` says
  "no source for rts DerivedConstants.h"); it is the same byte for byte whether `target hsc` ran or not (192's rule kept). A tree
  made before (no `derived.own`) is derived again, and 192's `derived-ci` removed.
- **ci's outputs, where `target hsc` makes them.** `.tmp/repr-haskell/target/constants/DerivedConstants.h` (made first, a directory of
  its own: the `.hsc` programs whose C includes it, GHC.Internal.Stack's Constants.hsc and ConstantsProf.hsc and ghc-heap's
  PeekProfInfo_ProfilingEnabled.hsc, find ci's there by `-I`, as the tree holds none) and `target/hsc/PKG/X.hs` with its record,
  kept a package at a time by `hsc/PKG.key` (written when every `.hsc` module of PKG was made; `hsc/PKG.failed` names the ones ci
  could not make, which no read takes from anywhere else). The key: the tree's (`target_key`), `hsc2hs.ae`, `constants.ae`, the
  corpus's plan and ci's identity (`target_ci_key`: ci's front end and libc, `bin/ci` and its scripts, gcc's and musl's pins, and
  ci's own key's inputs, the back end `bin/lib/ci/cirun-build` hashes, with TamaGo's version), the files steps.edn's `:hsc-ci`
  declares. `target hsc` runs under the native reads' lock, and exits 1 when a module failed.
- **The reads.** `native_env` gives the native reads ci's `hsc/` as it is (`nhsc`, no copy into any tree); `native_place_inputs`,
  for each selected package that has `.hsc` modules, requires its outputs at their key: when they are not, it makes them first
  (`target hsc` for those packages; about 20 s on the VM for DerivedConstants.h and hpc's one module), and with
  `REPR_HASKELL_HSC=made` refuses by name instead; a package ci cannot make is refused by name. It then removes every selected
  `.hsc` module's `X.hs` an earlier read left in the extracted tree before putting ci's there (where Cabal's build puts it), so no
  read takes a stale one. `REPR_HASKELL_HSC` takes `ci` (the default) or `made`, any other value refused by name.
  `REPR_HASKELL_INPUTS=pack` (the oracle tier's, asked for by name) still reads the pack's.
- **The census** (every verb and step that reads the derived tree, and which of ci's outputs it reads):

  | verb or step | what of the tree it reads | before (BORROWED) | now |
  |---|---|---|---|
  | `read --reader native --corpus`, `roundtrip` (native), `lib-check`'s package read | the sysroot (CPP), the `.hsc` modules' `X.hs` and records | the tree's `hsc/`, the pack's (192: ci's only with `REPR_HASKELL_HSC=ci`, a copy) | ci's `hsc/PKG` in place, made first or refused |
  | `read --reader native FILE...` (`bounds`, lib-check's PrimopWrappers) | the sysroot | no `.hsc` output (an `.hsc` FILE goes through the helper, live), no module includes DerivedConstants.h | the same, from a tree with no member of the pack |
  | `native-libdir` (hsi check's RTS include directory, lib-check's `$libdir`) | Rts.h, HsFFI.h for hsi's programs' C | the pack's DerivedConstants.h in that directory, included by no program (none of samples', synthetic's or testsuite-core's C includes it or Cmm.h; hsi's Cmm has its own Cmm.h) | the directory without it: a program that included it would be refused by ci's preprocessor, by name |
  | `target hsc` | the RTS include directory for the `.hsc` programs' C | the pack's DerivedConstants.h, every run | ci's, made first, `-I target/constants` |
  | `target compare` (haskell-target-oracle) | the tree and ci's outputs | `derived-ci`, a copy | in place (`compare OUT PACK --hsc DIR --constants FILE`); refused by name when one is not made |
  | `target probe` (haskell-target-probe) | none (the extracted sources) | | |
  | haskell-read-essential | `bounds`, `test`, the order test, array, deepseq and containers | none of the `.hsc` outputs (no `.hsc` module in its selection) | none; its key unmoved |
  | hsi-essential, hsi-check, hsi-check-aot | `native-libdir` | DerivedConstants.h offered, not read | none |
  | haskell-roundtrip | the whole corpus | ci's (192: by asking) | the 90, made first by its `target hsc`; `:hsc-ci` |
  | haskell-lib-check, -lib-check-own, -lib-stg, -lib-stg-own | ghc-internal | the pack's 22 | ci's 22; `:hsc-ci` |
  | haskell-lib-own-base, -time, -unix, -directory, -process, -ghc-heap, -ghci, -old-time | the package | the pack's 4, 1, 48, 3, 1, 5, 3 (old-time's 1 was ci's) | ci's; `:hsc-ci` |
  | haskell-iface-own | 45 packages, the `.hsc` ones among them | the pack's | ci's; `:hsc-ci` |

- **The keys.** A step that reads ci's outputs declares `:hsc-ci` (test/gate/steps.edn: `bin/ci`, `bin/lib/ci/`, musl's hold,
  `bin/lib/repr-c/`, `c/`, `arbace/c`, `arbace/repr/c`, `tools/cirun/`, `test/c/host/`, `test/c/corpora.edn`, gcc's pin and
  `:c-run`, ci's own key's inputs); `hsc2hs.ae` and `constants.ae` are `:haskell`'s, the `.hsc` sources the corpus's pin.
  haskell-lib-check's load closure (test/gate/loads.edn) takes the files `target_ci_key` hashes and `hsc2hs.ae`, and drops `:c`
  from its `:never`; haskell-roundtrip's takes `arbace/c.ae`. The cost: a change to ci reruns those steps, and their first read makes
  ci's outputs again (on the VM, 2026-12-21: DerivedConstants.h and hpc's one module 23 s, ghc-heap's 5 made first by a read, then
  the other 84 by `target hsc` in 6 minutes, 3 jobs; the 90 were 46 minutes on the main host on 2026-11-08, one process).
- **lib-check's kept dumps** carry the package's key of ci's outputs (`bin/repr-haskell target hsc-key PKG`, `none` for a package
  without `.hsc` modules), so dumps read before 889 are read again.
- **The test** `test/haskell/target-order-test.bash` (haskell-read-essential, a target store of its own): the tree holds no member of
  the pack and is the same with and without ci's outputs; with ci's stood in at a key of the test's own (`REPR_HASKELL_HSC_KEY`,
  honored only with `REPR_HASKELL_TARGET_STORE`), hpc's read takes Trace/Hpc/Reflect.hs from them in place; without them it is
  refused by name; `REPR_HASKELL_HSC=yes` and `target compare` refused by name. 12 checks, about 20 s.
- **Ruled by the user, as built** (2026-12-21, choices 1-4 confirmed; the earlier ruling, decision 94 (b), settled the reading
  and the keys): (1) a
  read whose outputs are not made makes them first by default; refusing by name is asked for (`REPR_HASKELL_HSC=made`): the gate's
  steps then need no `target hsc` of their own, and a checkout's first read of a package pays ci's run; (2) the outputs' own key holds
  ci's identity, so a change to ci makes them again at the next read (the planner reruns those steps anyway); (3) a step whose
  selection has no `.hsc` module, and hsi's, keep their keys (they read none of ci's outputs); (4) `REPR_HASKELL_HSC_KEY`, the
  order test's way to stand in for ci's outputs without running ci, honored only in a store of its own.
- **Left as it was.** `target_key` does not hash ci (the tree is made by Arbace's code alone). hsi's programs are offered no
  DerivedConstants.h; should one ever include it, ci's could be given by `-I` as `target hsc` does (not built: none does).

## Messages

A module GHC rejects gets, from the native reader, the text `ghc -fno-code` prints for it on standard
error (built on 2026-11-04, branch `haskell-errors` from `haskell-native` at `61d0f191`): the parser's
messages in GHC's format, `FILE:LINE:COL: error: [GHC-NNNNN]` (or `warning: [GHC-NNNNN] [-Wflag]`)
hung over the message, its hints (`Suggested fix:`), the caret lines and a blank line.

- **The reference.** The helper's verb `errors` (`hsdump errors -o DIR ... FILE...`) writes
  `DIR/FILE.errors`, empty for a module GHC accepts, and `DIR/FILE.errors.hspp`, the text parsed (so a
  CPP module's messages are checked on the same text). It emulates the driver's two parses: the
  header first (`GHC.Parser.Header.getImports`' `parseHeader`, a `%partial` parser), its errors alone
  when it fails or records errors (the downsweep's, no `Compiling` line); else the module's, a failed
  parse's warnings and then its errors (`handleWarningsThrowErrors`), a parse that succeeds with errors
  its errors alone (the Hsc monad's warnings are dropped with the exception). It prints through GHC's
  own `printMessages` and `defaultLogActionWithHandles` at the module's flags, so the text is GHC's:
  checked equal to `ghc -fno-code`'s standard error on hand cases. The `dump` verb now rejects the
  modules the driver rejects as well (a header error, a parse with errors); the dumps of the modules
  it accepts are unchanged (the helper's version stays 4).
- **The messages as data** (`arbace.repr.haskell.errors`): `{:con :span :args}`, the constructor of
  `GHC.Parser.Errors.Types` (`:PsErrParse`, `:PsErrLexer`, `:PsErrInPat`...) with its fields as the
  native reader has them. A fatal one (`addFatalError`) is thrown (`lex/fatal!`, the message in the
  exception's `:ps-message`); a non-fatal one (`addError`) is kept in the lexer state's errors, a
  warning in its warnings (the tab warning counted as `getPsMessages` adds it, at the first tab;
  `-Wunrecognised-pragmas` with its suggestions, `-Woperator-whitespace-ext-conflict`,
  `-Wstar-is-type`, `-Wdeprecated-pragmas`' SPECIALISE), filtered by the module's `-W` flags
  (`header/warning-on?`: `-w`, `-W`, `-Wall`, `-Weverything`, `-Wcompat`, `-W<flag>`,
  `-Wno-<flag>`; `standardWarnings` by default). `native/read-text` gives `{:messages [warnings
  errors]}` in the driver's order, the header's parse run when the module's fails. A message holds
  values only, printed the same from run to run and equal between two reads (queue 849, 2026-12-20):
  where GHC's constructor carries an `SDoc` of the source (`PsErrParseErrorInCmd`,
  `PsErrIllegalTraditionalRecordSyntax`, `PsErrTypeSyntaxInPat`), the message holds the nodes it shows,
  with the document's kind (`[:list xs]`, `[:arrow arg arr res]`...), printed by `pprhs` with the message
  (`ppr-cmd-failure`, `ppr-type-syntax-in-pat`, `ppr-type`), and `PsErrIllegalQualifiedDo` the qualified
  keyword's text, a string (after-tag 174); a document made at parse time held its unions' lazy
  alternatives as `Delay` objects, which the message's data printed by their addresses.
  `test/haskell/messages_test.ae` (`bin/repr-haskell test`'s case 10) holds the rule: one module a kind
  (`test/haskell/messages/cases.edn`: the 20 kinds of a command's (a forall's since 858), the 4 of a pattern's, the record's two
  forms, the qualified do), each read twice, its messages equal, holding no document, `Delay` or fn,
  their text pinned and ghc's line (the testsuite's `.stderr`) in it, or, where ours is not ghc's yet, the
  item that would make it so. Since queue 858 (after-tags 183 and 172) no case is unlike ghc's: a forall in a
  command is the command's message, and the placeholders `<forall>`, `<context>`, `<record>`, `%<PatBuilderVar>`,
  `%<PatBuilderOverLit>` and `%<HsCmdPar>` are the nodes printed, a tuple's commas without a space, as ghc prints them
  (cmdFail007, 009, 010, 011 and T24159_pat_parse_error_2, 4, 5, 6 line for line their `.stderr`). Since 858's
  second round (after-tag 206) a splice in a command is printed too, `$(foo)`, `$foo` or the quasi-quote, where
  `<splice>` stood (`ppr-untyped-splice`, GHC's `pprUntypedSplice`), and the 17 cases no `.stderr` covered take
  ghc's line from GHC 9.14.1's output on the main host (the queue's `data/main-1220/ghc-9.14.1-messages.txt`):
  all 17 line for line; the three cases added then (a bare splice, a quasi-quote, a typed splice) too (the queue's
  `data/858-r2/ghc-9.14.1.txt`).
- **Where they are made.** The lexer: `reportLexError` with the span to where Alex's automaton
  stops (`lex/dfa-stop`: within a string or a character literal), a `\0` as a UTF-8 decoding error
  at its position, unterminated comments (a documentation comment's from after its decoration),
  OPTIONS pragmas and quasi-quotes to the end, a numeric escape out of range at its digit, smart
  quotes (`PsErrUnicodeCharLooksLike`), the suffix `@`, `Missing block`, lambda-case, numeric
  underscores, primitive strings. The parser: `srcParseErr` from the last token (its text, or none for
  a virtual token: the message's "possibly incorrect indentation"), with its details for the hints
  (the last 100 and 8 characters as `StringBuffer.decodePrevNChars` takes them, which leaves out the
  character before the position), `popContext`'s, and the `%partial` header parser's accept on the
  error token. The post-processing and the actions: every `PsErr` constructor the port raises, with
  GHC's spans and fields (patterns with the parse context: an infix function binding's operator,
  `bindpat`'s incomplete do block), and the non-fatal checks of `PostProcess.hs` and `Parser.y`
  (`BlockArguments`, an empty lambda, as-, lazy and bang patterns in expressions and `BangPatterns`,
  or-patterns, multi-way if, `forall`, linear arrows and `looksLikeMult`, qualified do, explicit
  namespaces, `ImportQualifiedPost`, `data T where`, `TraditionalRecordSyntax`, `DoAndIfThenElse`,
  `@` in a pattern).
- **The text.** `arbace.repr.haskell.doc` ports `GHC.Utils.Ppr` (Hughes and Peyton Jones's
  printer: `beside`, `above`, `sep`, `fill`, `best`, `display`, 100 columns and 1.5 ribbons) with
  Outputable's combinators (Unicode quotes); its reduction and its rendering walk long `vcat`s in loops,
  as a 1,400-line message needs (the interpreter's depth of 10,000 calls). `arbace.repr.haskell.errors`
  holds the codes (`GHC.Types.Error.Codes`' 123 of the parser), each constructor's documents, its
  reason and hints (`GHC.Types.Hint.Ppr`'s, the implied extensions from `impliedXFlags`, the pragma
  and role suggestions by `fuzzyLookup`), the header, `formatBulleted`, the caret lines
  (`getCaretDiagnostic`: tabs expanded, `\0` shown as U+FFFD, a multi-line span's `...`, the line read
  from the file the span names) and the order (`sortMsgBag`: by span, stably over the bag, whose
  newest message is first). `arbace.repr.haskell.pprhs` is the parsed tree as GHC's Outputable
  instances print it (expressions, patterns, `PatBuilder`, types, literals, matches, statements,
  bindings, signatures), with `pprDeeper`'s depth of 5 and `pprDeeperList`'s `....`.

- **The driver's header phase** (`arbace.repr.haskell.fileargs`, 2026-11-05, branch `haskell-errors2`).
  GHC's driver reads a module's header before it parses it (`getFileArgs`: `getOptions`, then the
  pragmas' flags through `parseDynamicFilePragma`, then `checkProcessArgsResult`), and what it finds there
  stops it or comes before the parse's messages. The helper's `errors` verb runs the same three
  functions (`driverHeader`); the native reader ports them. `getOptions'` over the pragma-state lexer's
  tokens: a LANGUAGE pragma that does not parse (`PsErrParseLanguagePragma`, at the token), an OPTIONS_GHC one
  (`toArgs` with GHC's locations: `PsErrParseOptionsPragma`, over the pragma), an extension GHC does not
  support (`PsErrUnsupportedExt`, with `fuzzyMatch` over `supportedLanguagePragmas`, in the order of the
  generated `arbace.repr.haskell.flags`; GHC throws it when `processArgs` reaches the argument, so after
  any pragma that does not parse); the misplaced pragmas' warnings (`-Wmisplaced-pragmas`), lazily. `processArgs`
  over the table of `flagsDynamic` (`flags.ae`, 2,300 names and `OptKind`s, generated by `hsdump flags`;
  `findArg`'s shortest rest, `processOneArg`'s kinds): a malformed argument (`-fmax-errors=x`) or a missing
  one is a usage error, printed as ghc's driver does (`ghc-9.14.1: FILE:L:C1-C2: malformed integer argument in
  -fmax-errors=x`, then the usage line); a flag no dynamic flag takes (`-fbogus`, `-XFooBar`) is
  `PsErrUnknownOptionsPragma`, one message each; an unrecognised `-W` flag a warning
  (`DriverUnrecognisedFlag`, `-Wunrecognised-warning-flags`), `-#include` a deprecation
  (`DriverDeprecatedFlag`), both printed before the parse's messages. The flag effects the messages need
  are `header/dyn-flags`'s (the extensions, the warnings, the diagnostics' flags below); other
  dynamic flags are checked for their shape and ignored.
- **`-Werror` and the warnings' flags.** `-W`, `-Wno-`, `-Werror=`, `-Wwarn=`, `-Wno-error=` and their groups
  (`-Wall`, `-Wcompat`, `-Weverything`...), `-fwarn-` and `-fno-warn-`, `-Werror`, `-Wwarn`, in the
  command line and in OPTIONS_GHC: a warning that is fatal is an error printed `error: [GHC-94817] [-Wtabs,
  Werror=tabs]`. As in GHC (`partitionMessages` does not see -Werror warnings) a failed parse prints
  every warning first (the fatal ones as errors) and then its errors; a parse that succeeds with only fatal
  warnings is rejected (`errorsOrFatalWarningsFound`), all its warnings in one batch.
- **The diagnostics' flags.** `-ferror-spans` (`FILE:L:C1-C2:`, `FILE:(L,C)-(L,C):`), `-fdiagnostics-show-caret`
  and `-fno-diagnostics-show-caret` (GHC 9.14 spells them so; `-fno-show-caret` is an unrecognised
  flag), `-dppr-cols=N` (the width of the rendering), and `-fdiagnostics-as-json` (schema 1.1: one JSON line a
  message, `GHC.Types.Error`'s `ToJson`: span, severity, code, message and hints rendered one by one, the
  warning's flag; the helper points standard error at the file while it prints, as the JSON log action
  writes there whatever the hook). In a pragma these apply to the messages after the header, as in
  GHC (checked: `-fno-diagnostics-show-caret` in OPTIONS_GHC).
- **Constructors added.** `PsErrIllegalDataTypeContext` (`mkDataDefn`), `PsErrUnpackDataCon`,
  `PsErrInvalidInfixDataCon`, `PsErrIllegalPromotionQuoteDataCon` (`mkUnpackednessPV`, `mkHsOpTyPV`,
  `tyToDataConBuilder`), `PsErrIllegalGadtRecordMultiplicity` (`mkGadtDecl`), `PsErrIllegalUnboxedStringInPat`
  and `...FloatingLitInPat` (`checkUnboxedLitPat`), `PsErrDeclSpliceNotAtTopLevel` (`cvBindsAndSigs`),
  `PsErrUnallowedPragma` (`rejectPragmaPV` at an infix operand, a type signature and a section),
  `PsErrInvalidPun` (`requireLTPuns`, seven rules), `PsErrInvalidPackageName` (`maybe_pkg`),
  `PsErrInvalidRuleActivationMarker`, `PsErrOverloadedRecordUpdateNoQualifiedFields` (fatal, at the first
  qualified field), and `-Wstar-binder`; the printing of `{-# SCC #-}`, declaration splices, `Float#` and
  `Double#` literals and strictness marks in record types.

The check: `bin/repr-haskell native-check --errors [--count N] [--seed S] [LIST]` gives each module
of the list, the rejected samples of `test/haskell/errors/` (119 small modules, one or a few errors
each, their flags in `errors.txt`) and N mutants of each listed module that GHC parses as it is
(`arbace.repr.haskell.mutate`: one edit at a token or a line from a seeded `java.util.Random`: a token
deleted, doubled, swapped, replaced or preceded by one of a pool of tokens and fragments, a line's
indentation changed, a line broken or joined) to the helper's `errors` verb and to the native reader,
and compares the texts (`accepted`: both accept; `equal`: the same messages); report
`.tmp/repr-haskell/errors-check/report.edn`. `native-check` compares a listed module the helper
rejects by its messages the same way (`test/haskell/native-check.txt`'s two rejected samples).

Results on 2026-11-04 (stage 0 `/root/arbace/target/seed/amd64/arbace`): the samples and the list
alone (`--count 0`): 135 modules, 80 equal, 55 accepted; with mutants, every run all equal or
accepted: seed 1 and 30 mutants a module 1,254 modules (782 equal, 472 accepted), seed 2 and 40
1,654, seed 3 and 40 1,654, seed 4 and 40 1,735 (1,096 equal, 639 accepted), seed 5 and 60 2,657 (1,724 equal, 933
  accepted, 2.7 minutes); about 0.1 s a
module natively, the helper's runs most of the two minutes of a run of 1,700. `native-check`: 54 of 54
trees equal, the 2 rejected modules' messages equal.

Results on 2026-11-05 (branch `haskell-errors2`; the same stage 0): the samples are 121 now (39 more: the
header phase, `-Werror`, the diagnostics' flags, the rarer constructors; `errors.txt`), and every one of
the 121 prints, from the helper and from the native reader, what `ghc -fno-code FLAGS FILE` prints on standard
error, byte for byte (checked against ghc itself, not only against the helper). Mutants of the list with
the samples: seed 6 and 40 a module 1,854 modules (1,186 equal, 668 accepted), seed 13 the same
(1,219, 635), seed 14 (after the last fixes) 1,857 (1,166, 691), all equal or accepted; and `test/haskell/errors-check.txt` (two accepted modules with rich
headers, `test/haskell/errors-base/`, the mutator's pool with header pragmas and flags added): seeds 7 to
12 and 15 and 150 mutants each 420 modules a run (about 300 equal, 120 accepted), after three differences
found and fixed (a record field's `!` in a message; Alex's last smart quote inside an unterminated
string; the stop point after a prefix of an escape's name, `'\\Foo`).
`native-check` (the trees): 54 of 54 equal, the 2 rejected modules' messages equal.

- **The rarer messages (2026-11-04, branch `haskell-errors3`).**
  `PsErrSpliceOrQuoteTwice` (`import splice M quote`: `importDeclLevelStyle`; ExplicitLevelImports).
  `PsErrExpectedHyphen` is a constructor of `GHC.Parser.Errors.Types` that nothing in GHC 9.14.1 raises
  (grep over `compiler/`: its type, its Ppr and its code only), so there is nothing to port.
  The warnings: `-Wunicode-bidirectional-format-characters` (`hscParse'`'s `checkBidirectionFormatChars`,
  which logs before the parse, so only a parse that goes through has it, in the one batch of a rejected
  `-Werror` module; the helper's `errors` verb has the same check now, `bidiWarning`, GHC's being
  unexported), `-Wview-pattern-signatures` (`addSigPatP`: both parses, `add_parens_sig` and
  `add_parens_view`, as a three-document message), the two Haddock warnings of `-Winvalid-haddock` (the
  comments left over, `PsWarnHaddockInvalidPos`, and `selectDocString`'s extra ones,
  `PsWarnHaddockIgnoreMulti`, whose state a `peekHdkM` rolls back; the pass ends GHC's parse of a module,
  so its warnings are the parse's), `-Wpattern-namespace-specifier` (the export and import items).
  `PsWarnTransitionalLayout` needs the alternative layout rule, which the native lexer does not run
  (`AlternativeLayoutRule` is a bit, not a mode), so it stays unraised.
  The deprecated flags: `flags.ae` holds `deprecated-flags` now, generated by `hsdump flags`, which runs
  each flag of `flagsDynamic` through `parseDynamicFlagsCmdLine` with the arguments 1 and 2 and records
  the `DriverDeprecatedFlag` it warns with (a message that names the argument is a template, `%s`: 189
  flags, `-fglasgow-exts`, `-fcontext-stack=N`, the `-fwarn-`/`-Wno-` names of removed warnings, the
  `-X` of deprecated extensions); `processArgs` adds `deprecate`'s warning when the flag took its
  argument. The command line's flags are processed the same way (`fileargs/command-line`): ghc's main
  prints their warnings first, `on the commandline: warning: ...`, newest first, and stops there when one
  is fatal (`-Werror`); the helper passes its flags located `on the commandline` (as ghc's main does) and
  prints that batch before the module's. Response files: `@file` in the command line and in an OPTIONS_GHC
  pragma, `parseResponseFile` over `unescapeArgs` (quotes, backslashes, nested files), the arguments
  located at the file's name (`resp.txt: warning: ...`), looked for in the module's directory; a file that
  cannot be read is the error `Could not open response file` (ghc's command line panics in that case, its
  pragma path was not checked).
  The placeholders of `pprhs`: arrow commands (`ppr_cmd`: application, lambda, case, if, let, do, the
  four arrow applications, `(| |)` forms, with `pprCmd`'s depth), quasi-quotes and splices in expressions
  and types, the quotation brackets (`[| |]`, `[e| |]`, `[p| |]`, `[t| |]`, `[d| |]` with value
  declarations, `[|| ||]`), `.field` selections and projections, `{-# SCC #-}` before an expression
  (and its unquoted name), parallel and transform comprehensions, the spacing of arithmetic sequences
  (`[x .. ]`); the location of `PsErrOverloadedRecordUpdateNotEnabled` (the record expression's). Still
  placeholders: type, class and instance declarations inside `[d| |]` (`<TyClD>`: the Outputable
  instances of `GHC.Hs.Decls`). Their samples are in `test/haskell/errors/` (`Pr*`, `Pq*`, `Pt*`
  for the placeholders, the others named by their message).

Results on 2026-11-04 (branch `haskell-errors3`; the same stage 0): the samples are 166 now, each printed
from the helper and from the native reader as `ghc -fno-code FLAGS FILE` prints it (the new ones checked
against ghc itself while written), all equal. The seeds the earlier branch ran and nobody re-checked, on
`test/haskell/native-check.txt` with 40 mutants a module: seed 6 1,899 modules, 1,209 equal and 689
accepted, and one difference (`PsErrUnexpectedTypeInDecl` of a family printed a trailing blank: the
words after the head are `empty` there, not `text ""`), fixed and run again: 1,210 equal, 689 accepted;
seed 13 1,899 (1,264 equal, 635 accepted); seed 14 1,899 (1,208 equal, 691 accepted); and the rich-header
list `test/haskell/errors-check.txt`, seed 16 and 150 mutants: 468 modules (352 equal, 116 accepted).
`native-check` (the trees): 54 of 54 equal. The mutator's pool did not change (the seeds stay
reproducible): its headers do not reach the deprecated flags or the response files, the samples do.

**A deep head's message (after-tag 207, 2026-12-22; main's choice (a) of 02:11 UTC, built on its measurement).** `type (a -> ...
-> a) = b` is inside the bound up to 3,993 arrows (one level of parentheses; the arrows a flat chain, 2 of the parser's
8 x 1,000 stack entries each, 3,994 refused by the stack's bound). GHC's message (`PsErrMalformedTyOrClDecl`, `text "Malformed head
of type or class declaration:" <+> ppr ty`, GHC/Parser/Errors/Ppr.hs:409; `ppr_fun_ty` is `sep [p1, arr <+> p2]`,
GHC/Hs/Type.hs:1506; no `pprDeeper` for types) prints the whole head as a staircase: past the line's 100 columns no sep fits, each
arrow's line 3 columns right of the one before, so n arrows are about 1.5 n^2 + 50 n characters (500: 406,875; 1,000: 1,563,626;
2,000: 6,127,126; 3,900: 23,062,776). doc.ae built that layout eagerly, each level's one-line alternative whole: quadratic in
time and memory, and an evaluated recursion as deep as the head (doc/one-liner's StackOverflowError at 3,900, the job ended
with it). Its reductions are lazy now as GHC.Utils.Ppr's (doc.ae's namespace docstring) and display's indentation is appended at
once; the text is unchanged (the same SHA-256 at 500, 1,000 and 2,000 as the eager printer's). Measured on the VM (stage 0,
the message alone, `read-text` then `messages-text`):

| arrows | characters | eager: message ms, process peak RSS | eager with 859's red zones | lazy: message ms, peak RSS |
|---|---|---|---|---|
| 500 | 406,875 | 1,201 ms, 1.14 GB | 1,471 ms, 1.18 GB | 24 ms, 0.85 GB |
| 1,000 | 1,563,626 | 5,214 ms, 2.07 GB | 5,741 ms, 2.03 GB | 48 ms, 0.86 GB |
| 2,000 | 6,127,126 | 22,348 ms, 4.22 GB | 23,109 ms, 5.32 GB | 97 ms, 0.90 GB |
| 3,900 | 23,062,776 | StackOverflowError | out of memory at 8 GiB (859's review) | 226 ms, 1.03 GB |

The message's size stays GHC's, quadratic in the arrows; the work is linear. A module whose read still overflows the stack is
that module's failure by name, the job's other modules read (`native/read-files`, after-tag 207's first part).
`bin/repr-haskell bounds` holds both: a job of the 3,900-arrow head and a plain module (GHC's staircase checked line by line,
the plain module read) and read-files over a module whose read throws StackOverflowError. GHC 9.14.1 confirmed the text (the main
host, 2026-12-22 02:41 UTC, `ghc -fno-code` at the pin on x86_64): its standard error equals the native reader's message by
SHA-256 for 500, 3,900 and 3,993 arrows (406,875, 23,062,776 and 24,169,755 characters), each under 0.6 s, and the plain
module's is empty in both.

**In the logs, a named cut (after-tag 411, main's rule of 2026-12-22).** The message stays whole where it is the result: the
errors check compares GHC's text with the whole, and its report holds both. Where a log shows it (`read-files`' rejection line,
the errors check's `--- ghc` and `--- native` blocks, `check`'s error line), a message of more than 40 lines is cut to its
first 20 and `... (N more lines; the whole in FILE)`. FILE holds the whole message: the read's OUT/FILE.errors (a stale one is
removed when the module is read again), the errors check's own reference file for GHC's side and ERRORS.native for the native
reader's, DUMP.native-errors for `check`. The bounds job's log went from 23,064,370 bytes to about 3 KB. The cut counts lines
only: a message of few but very long lines is still shown whole.

## Speed (2026-11-04, branch `parsers-speed`)

Profiled on stage 0 (the evaluator over the checkout's namespaces; the method and the evaluator's costs, one call 100 to 150
ns, an allocation 100 ns and more, `aset` of a boxed value into a typed array 50 to 100 times dearer, in doc/ocaml/OCAML-SURVEY.md,
"Speed (OC173)"). Where the time went, a 40 KB module of 4,520 tokens (Cabal's `PackageDescription/Parsec.hs`) before: lexing
218 ms (a token and its blank 30 to 60 µs: `scan!` allocated its accumulator, tried every rule's predicates by calls of the
character functions and walked `m-run` with a function per code point), the driver and the actions 270 ms (an `ArrayList` of
states and one of values, a sub-list copied to a vector for every reduction), the Haddock pass 10 ms, `to-dump` 55 ms and
`pr-str` 97 ms.

| | before | after |
|---|---:|---:|
| `Parsec.hs` (40 KB): lexing alone; parse with lexing; Haddock; `to-dump`; text | 218; 487; 10; 55; 97 ms | 140; 265; 10; 60; 79 ms |
| `Data/Fixed.hs` (15 KB), the same | 81; 158; 14; 20; 33 ms | 59; 97; 14; 19; 28 ms |
| `read` of 15 modules (407 KB), process start included | 11 s | 7 s |
| `read` of 128 modules (1.4 MB), process start included | 27 s | 16 s |
| `native-check` (54 modules), the native reads | 7.6 s (recorded) | 6.0 s |

What changed (`parse.ae`, `lex.ae`, `ast.ae`, `native.ae`; the dumps byte for byte the same on 15 and on 124 modules, the
failures the same): the LR driver keeps the states and the values in two arrays of a `loop`, and calls an action with its
arguments read from the array (no vector, no sub-list), the token's terminal found in a `HashMap` (the `Long/valueOf`
that was reflective is typed); the lexer has a table of the character classes (the predicates' answers for ASCII, computed
from the predicates themselves; macros `small?*`, `idchar?*`, `run*`... inline them) and `scan-fast`, which answers in the
start codes `:s0` and `:bol` when the byte alone decides (blanks, a lowercase letter's variable, a newline, a special
character, an operator that begins no comment or bracket, the empty `do_bol` rule), leaving `scan!` the rest; `scan!`
reuses its accumulator, `set-input!` and the span are made without intermediate vectors, `combine` without three; `read`
writes the dump with `write-form`/`write-dump`, a printer for the dump's data (lists, vectors, strings, symbols, keywords,
integers; any other value by `pr-str`) that also applies `to-dump`'s changes while it writes, the text the same as
`pr-str` of the converted tree (tried on all code points below 400 in a string). The start of the process (the namespaces
from source, `tables.ae` decoded) is about 2 s, unchanged. What is left: the lexer is a third of a module's time, the actions
25 µs a token (the ECP closures and `comb`s), the process start; compiled with the program (c2j) at a re-seed the next step.

On batch 3 (2026-11-07) the speed commits were re-applied onto the errors and preprocessing lines (merge plan §3 item 32):
the fused writer writes mode `:lines`' dumps (`read` without `--mode full`); mode `:full`'s dumps, whose tree `full-data`
remaps, are printed by `form-text` of the converted tree.

## What is left

- Messages: `PsWarnTransitionalLayout` (the alternative layout rule is a lexer bit, not run);
  declarations inside `[d| |]` in a message (`<TyClD>`, `<InstD>`, `<DerivD>`, `<ForD>`, `<FixSig>`,
  `<InlineSig>`, `<DefD>`, `<PatSynBind>`, `<SpliceD>`, `<RoleAnnotD>`, `<RuleD>`, `<AnnD>`: the Outputable
  instances of `GHC.Hs.Decls`); the effects of dynamic flags other than the extensions, warnings,
  diagnostics and `-cpp`/`-haddock` (shape only); `-fdiagnostics-color=always` and
  `-fprint-error-index-links=always` (escape sequences); a response file ghc cannot open (its command line
  panics); Alex's stopping point beyond strings and characters. `PsErrExpectedHyphen` is not raised by GHC
  9.14.1 itself.
- hsc2hs natively: it runs a C program (above); an `.hsc` module still needs the helper.
- Speed: on stage 0's evaluator about 0.06 to 0.2 s a module after the tuning above (0.1 to 0.3 s before); not yet
  compiled (c2j).

## Decided (the user, 2026-11-07: batch 2's proposal 9) and as built

**9 (a).** `bin/repr-haskell corpus fetch` in native mode no longer runs the packages' configure scripts: its test (`[ -n "$live" ] || [ !
-f "$ninputs_pin" ] || [ -n "${REPR_HASKELL_CONFIGURE:-}" ] && continue`) skipped exactly when configure was meant to run; now configure
runs only live, without the native-inputs pin, or with `REPR_HASKELL_CONFIGURE=1`; the configure products come from the pack
`haskell-native-inputs-ghc-9.14.1`. Proved on batch 3 (`bc4fb64f8`): a fresh worktree corpus fetched under stubs of the C compilers,
GHC's tools, curl and wget (exiting 99), none called; the control `REPR_HASKELL_CONFIGURE=1` calls the gcc stub. The native reads are
STALE until the night's `bin/repr-haskell record-native-inputs` (the pack is keyed by the helper's hash, which haskell-errors3's verbs
moved).
