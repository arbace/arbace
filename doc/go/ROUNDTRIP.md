# The round trip of Go through forms: the oracle

> Names: since 2026-10-17 g2a is repr/go and j2a repr/java (doc/NAMING-SURVEY.md, "Decided"):
> `arbace.g2a.*` is `arbace.repr.go(.*)`, its build `arbace.g2a.build` is `arbace.build.go`;
> `bin/g2a convert` is `bin/repr-go read` (`bin/g2a read`: `read --dump`), `bin/g2a build`
> `bin/build-go`, `bin/g2a-print` `bin/repr-go print`, `bin/g2a-check` `bin/repr-go check`,
> `bin/g2a-convert-tests` and `-print-tests` `bin/repr-go test read` and `test print`,
> `bin/g2a-build-tests` `bin/build-go test`; `G2A_GOROOT` is `ARBACE_GOROOT`, the other `G2A_*`
> `REPR_GO_*`, `J2A_*` `REPR_JAVA_*`; `bin/j2a-check` is `bin/repr-java check`. a2g is j2g
> (`arbace.a2g.*`, `bin/a2g*`, `A2G-SPEC.md`, `A2G_*`, the printed `a2g_*`, `A2g_*`, `a2g/*`: `j2g`
> likewise), and class forms are Java forms (the front end keeps `arbace.classes.*`). This document
> uses the current names throughout, its dated passages included; branch names keep theirs.

repr/go's milestone G2 ([G2C-SURVEY.md](../G2C-SURVEY.md) §6.1, §7) is the round trip
**original Go package → forms (converter) → Go (printer)**. This document describes the oracle
that judges it, independently of forms: given the original source of a package and a candidate
re-printed source, it decides whether they are the same program, with three checks of
increasing strength.

| level | compares | catches |
|---|---|---|
| `tree` | the `go/ast` trees, after normalizations that cannot change the program | any change of the program's text beyond spelling |
| `export` | gc's export data: types, method sets, constants, linknames, pragmas, inlinable and generic bodies | what the package shows its importers |
| `code` | gc's generated code, symbol by symbol: instructions, machine code, relocations, data, type descriptors, DWARF | what the package compiles to |

The tools are Arbace's own code (EPL, standard library only):

- `tools/gocmp/`, a Go module, the comparator (`gocmp`), plus two candidate makers used to prove
  it (`gocmp reprint`, `gocmp mutate`);
- `bin/repr-go check`, the corpus driver.

## How to run

```sh
bin/repr-go check CANDIDATE                     # all of the corpus, three levels, tamago/amd64
bin/repr-go check --arch arm64 CANDIDATE        # tamago/arm64
bin/repr-go check --goos linux --arch arm64 CANDIDATE   # linux/arm64 (or --arch linux/arm64)
bin/repr-go check --levels tree --only '^fmt$' CANDIDATE
bin/repr-go check --reference OLD.edn CANDIDATE # fail only on regressions against OLD.edn
bin/repr-go check --record REF.edn CANDIDATE    # also write the results as a reference
bin/repr-go check --known KNOWN.edn CANDIDATE   # failures listed there (with reasons) expected
bin/repr-go check --with-tests --no-tests CANDIDATE   # std with its _test.go files
bin/repr-go check --list-tests                  # the test programs of the corpus
bin/repr-go check --dirtests CANDIDATE          # $GOROOT/test's directory tests, four levels
bin/repr-go check --list-dirtests               # the directory tests of the corpus
bin/repr-go check --make identity|reprint|canon DIR   # candidates made without forms
bin/repr-go check --mutations [--seed N]        # the oracle's self-test (below)
```

`CANDIDATE` is laid out like `GOROOT`: `CANDIDATE/src/<package dir>/*.go` and
`CANDIDATE/test/...`. The driver builds `gocmp` for the host into `.tmp/repr-go-check/bin/`, runs
one comparison per corpus entry in parallel (`-j`, default all cores), and writes under
`.tmp/repr-go-check/GOOS-GOARCH/`:

- `results.edn`, read by the Clojure reader: `{:config ... :candidate ... :levels [...]
  :results [...]}` with one entry per line, `[:package "fmt" {:tree :pass :export :pass :code
  :pass :ms 412} ""]`, the string being the first line of the first difference;
- `logs/`, gocmp's full output per entry;
- a summary table on stdout (pass/fail/error/skip per level and kind).

With `--reference`, an entry and level passing in the reference and not now (or missing from
a run that includes it) is a regression and fails the run; without, any failure does, or,
with `--known`, any failure not listed in the known-differences file (`[KIND "PATH" {LEVEL
STATUS ...} "reason"]` per line; the run also reports listed levels that now pass). `--record FILE`
writes the results as a reference: `results.edn` without times, date or candidate path. Queue 871's
rule 2 (after-tag 214; ruled by the user (2026-12-21, "accept with the additions")): every entry of the corpus must have its line
in the run (a worker killed before it printed one left no row, which neither the counts nor an entry new to the reference
would miss); a run with entries without their line fails, naming them, and records nothing. Rule 3: a known level names the
status it expects, and a level the reference records as not passing keeps its status (`fail -> error`, `skip -> fail` are
regressions; until 871 a known level took either status and the reference held only its passes).

**Queue 871, ruled (the user, 2026-12-21, "accept with the additions"):** 871's decisions (a)-(f) stand, each with the review's
addition: (a) the known-row form `{:status S :reason R}`, plus an optional `:detail RE` that the result's detail must match (F4,
item 300); (b) a bare reason excuses nothing, Go's forms converted (f); (c) rule 1's exemptions (the source itself, the sides of
one process), plus a "no form" guard where the read always yields a wrapper form (Haskell, Rust, C++; Java's read does not,
doc/classes/PRINTER-NOTES.md); (d) each judge's plan as built, with the floor against an empty plan; (e) C's and Python's class
-> levels tables moved into the known files, each class's `:levels`; (f) Go's level -> status map, with reap's reader, a reap
self-test case and a check of the listed levels and statuses. F5, ruled "in each crop's fragment": `test/judges/go.bash` runs as
the gate step `repr-go-rt-judges` (test/gate/steps.edn beside repr-go: Go has no fragment and no crop tier, so it is a step of
the full tier, run there when its inputs change). Here: (f) is the next paragraph.

Decision (f), with (b) (871's round 3; ruled by the user (2026-12-21, "accept with the additions"): either notation, shipped with reap's
reader, a reap self-test case and a check of the listed levels and statuses): a known entry names a status per level, the
level -> status map `{:tree :fail :code :error}` (results.edn's shape; `:fail` the comparison found a difference, `:error`
gocmp could not compare), chosen over the `:LEVEL/error` notation of the first round because it leaves Go no exception to (b):
the form before, a vector of levels (`[:tree]`, a failure then; `[:tree/error]`, an error), names no status and excuses nothing,
and the check fails on it ("no status (a vector of levels, the form before)"), as on a level or status it does not know (a
misspelled `{:tree :fial}` or `{:tre :fail}`, or the old `[:tree/fial]`, which excused nothing silently). The text level's known
rows are `{:status :differs :reason R}` (a difference at a line) or `{:status :missing :reason R}` (a file not printed); a
bare reason (`:differs` before) excuses nothing, and a row it cannot hold (a bare reason, a status of another name) fails the
text level ("TEXT KNOWN, NOT HELD"). No data moved: every Go known file was empty. bin/reap reads both forms so
(test/reap/main.ae's `:roundtrip` and `:text-known`; F10: a `[:tree/error]` entry was classed `:fail`), with its self-test's
cases. Planted cases:
test/judges/go.bash (a stub Go and gocmp). repr/go's
round trip keeps its references under `test/repr/go/` (`bin/repr-go roundtrip`,
[CONVERTER-NOTES.md](CONVERTER-NOTES.md)). The environment overrides the defaults:
`ARBACE_GOROOT` (`/root/tamago-go`), `REPR_GO_GOOS` (`tamago`), `REPR_GO_GOARCH` (`amd64`), and
`REPR_GO_GOCMP_FLAGS` passes flags to gocmp. The driver runs every go command with
`CGO_ENABLED=0`, `GOTOOLCHAIN=local`, `GOFLAGS=` and `GOWORK=off` (`CGO_ENABLED=0` explicitly:
amendment L5, accepted 2026-10-08, folded into SPEC §12.4).

`gocmp` alone:

```sh
GOROOT=/root/tamago-go GOOS=tamago GOARCH=amd64 \
  gocmp [-levels tree,export,code] [-keep-positions] [-tests] A B
GOOS=linux GOARCH=amd64 gocmp tests [-v] [-dirs] $GOROOT/test
GOOS=linux GOARCH=amd64 gocmp -dirtest [-levels tree,export,code,run] $GOROOT/test/F.go CAND/test/F.dir
```

A is the original, a package directory or a program (a `.go` file, or `F.go,G.go,...`: files of one
directory, the others named relative to F's) that the go command can build for the configuration in
the environment; B is the candidate, a directory with a file of the same name for each of A's files
for the configuration (other files in B are ignored), or the files of a program, spelled as A. gocmp
sets `CGO_ENABLED=0` unless the environment sets it (on a linux host the go command would otherwise
turn cgo on for `GOOS=linux`). With `-tests`, A is a package directory with its `_test.go` files
(see "Test files" below). `gocmp tests` prints the corpus's test programs (below). The go command is
`$GOCMP_GO`, else `$GOROOT/bin/go`, else `go`. The output gives, per level, `pass`, `fail` with the
first difference (path to the node, the symbol or the export data element, with both sides' source
or listing), `error` or `skip`, then a line `RESULT tree=... export=... code=...`. Exit status: 0
equal, 1 different, 2 error, 3 the original does not build (export and code skipped). Its unit
tests: `cd tools/gocmp && go test`.

## The corpus and the configuration

A configuration is `GOOS/GOARCH`: `tamago` or `linux`, `amd64` or `arm64`, cgo off
(`CGO_ENABLED=0`), go1.27.1, TamaGo's toolchain at `/root/tamago-go` (`VERSION` go1.27.1,
2026-08-28). `tamago` is the configuration of the survey's §9 (the box, B1b); `linux` that of
B1a, the static executable (B1-PLAN.md, decided 2026-10-08). One toolchain serves both: TamaGo's
tree differs from upstream go1.27.1 (the system `/usr/lib/go`, Alpine's package) outside `cmd`
only by `tamago` build constraints, its own `*_tamago*` files, and the GOOS tables
(`internal/goos`, `internal/syslist`, `internal/platform`), so for `linux` it compiles the same
std as upstream, with the build cache and the converted tree shared with `tamago`. (The
four configurations, cgo off in each, with this one toolchain, and one forms tree per
configuration: amendments L1 and L4, accepted 2026-10-08, folded into SPEC §1 item 7, §4.1
and §15 Q20; `:goos` `"tamago"` or `"linux"` and the cgo-only lists empty everywhere, L2,
SPEC §4.2; cgo out of scope for every configuration, L3, SPEC §9.4.)

- **Packages:** every package of `go list std` (which leaves out `cmd`) with Go files for the
  configuration: for tamago 373 of 379 on amd64, 372 on arm64; for linux 376 of 382 on amd64, 374 of
  380 on arm64 (linux adds `internal/cgrouptest`, `internal/runtime/syscall/linux` and, on amd64,
  `runtime/race/internal/amd64v1`; its std has 1,834 Go files on amd64 against tamago's 1,742: 173
  files for linux only, the system calls, `os`, `net`, `internal/poll`, `internal/syscall/unix` and
  the runtime's linux files, 81 for tamago only). The six without Go files are test-only
  (`crypto/internal/fips140test`, `embed/internal/embedtest`, `internal/copyright`,
  `internal/coverage/test`, `internal/runtime/wasitest`, `net/internal/cgotest`). The files compared
  are the package's `GoFiles` for the configuration (not its `_test.go` files). `unsafe` has no
  export data or code: those two levels report `skip` for it.
- **Test programs** (`gocmp tests`, the one rule for the oracle's corpus and the helper's, `bin/repr-go
  corpus test`): the `.go` files of the directories of Go's test driver (`cmd/internal/testdir`,
  `dirs`) whose action (the first line after build constraints, read as the driver reads it, `//run`
  too) is `run`, `runoutput`, `build`, `buildrun`, `compile` or `asmcheck`, that need no other
  `GOEXPERIMENT` (`-goexperiment` on the action line), and that go/build matches for the
  configuration (build constraints and file name, cgo off): for tamago 1,707 on amd64, 1,702 on
  arm64; for linux 1,713 on amd64 (29 left out by their build constraints or names, against tamago's
  35), 1,707 on arm64. The extra files an action line names join the program
  (`cmplxdivide.go,cmplxdivide1.go`). Programs are compiled as the test driver compiles them,
  without `-complete` (`-gcflags=-complete=false` after the go command's own `-complete`), so that
  the 18 `compile` programs declaring functions without bodies build; the flag only allows body-less
  functions (`noder/writer.go`) and changes no code. (Until 2026-10-08 the oracle took every
  directory and the programs that `go list -export F.go` compiles, which applies no build
  constraints to named files: 19 programs differed from the helper's list either way.) The list is
  written to `corpus-tests.txt`.

## Directory tests

Since 2026-10-17 (`bin/repr-go check --dirtests`, `bin/repr-go roundtrip --dirs`), the oracle
also takes `$GOROOT/test`'s directory tests: a test `F.go` whose action is a `*dir` one, its
packages the files of `F.dir`, which import each other by local paths (`"./a"`), so that the go
command cannot build them as packages. `gocmp tests -dirs` lists them (one rule for the oracle's
corpus and the helper's, `godump -dirs`, HELPER-NOTES.md "Directory tests"): the test files of
the driver's directories whose action is `compiledir`, `rundir`, `builddir`, `buildrundir` or
`runindir`, with no other `GOEXPERIMENT`, matched by go/build for the configuration. Left out:
`errorcheckdir` (26) and `errorcheckandrundir` (5), error tests like the single-file
`errorcheck` ones; the two runindir tests that need `GOEXPERIMENT=fieldtrack`; and those the
configuration's build constraints exclude (`wasmmemsize.go`, `fixedbugs/issue19507.go` (arm),
`issue47185.go` (cgo), and on tamago or arm64 `issue37513.go`, `linknameasm.go`,
`issue74648.go`). For tamago/amd64 that is 253 tests (125 compiledir, 116 rundir, 2 builddir,
3 buildrundir, 7 runindir), linux/amd64 254 (4 buildrundir), tamago/arm64 and linux/arm64 251
(2 buildrundir, 6 runindir); `gocmp tests -v -dirs` says why each other one is left out.

`gocmp -dirtest F.go B` compares the test with a candidate directory `B` (the candidate's
`test/F.dir`) as Go's test driver compiles it (`cmd/internal/testdir`, go1.27.1: `goDirPackages`,
`compileInDir`, the importcfg, `linkFile`, the cases `builddir` and `runindir`):

- **compiledir, rundir:** the directory's `.go` files grouped into packages by their package
  clause, in file order (each file its own package with the action's `-s`); each package
  compiled by `go tool compile -e -D test -importcfg CFG -p P`, `P` `test/STEM` (its first
  file's name without `.go`, which `"./a"` resolves to under `-D test`) or `main`, in that
  order, each side against its own earlier packages. **builddir, buildrundir:** every `.go`
  file as one package `main` (`-D .`), with the directory's assembly (`go tool asm
  -gensymabis`, the compiler's `-symabis` and `-asmhdr`; for the program, `asm`, `pack` and
  `link` as the driver does). Both sides are compiled from the canonical layout (flattened
  copies, unless `-keep-positions`) positioned at the original's directory (`-trimpath
  COPY=>ORIG`), with the action line's compiler flags (`-l=4`, `-c=2`), `-S` and
  `-d=syncframes=0`; the standard library from one importcfg of `go list -export
  -gcflags=all=-d=syncframes=0 std` for the configuration (written once per run by `bin/repr-go
  check`, `GOCMP_STDCFG`). The export data and the code are compared per package, by gc's path.
- **runindir:** the driver copies `F.dir` into a module of its own, named by the directory's
  base name, `go` line 1.14 (or the action's `-gomodversion`), and runs `go run .` there. gocmp
  makes that copy for each side (the candidate's with its printed `.go` files in place of the
  original's, both flattened), lists both with `go list -export -deps -trimpath ./...` (so that
  positions are module-relative on both sides, and the build cache's replay is guarded as for
  packages), and compares the export data and `-S` listings of every package of the module.
- **The level `run`** (only `-dirtest`'s): for `rundir`, `buildrundir` and `runindir`, both
  sides linked (or built) from their own positions, not the canonical layout (a test may check
  its own line numbers: `fixedbugs/issue29919.go` checks `runtime.Callers`' lines), run in their
  directory with the action's arguments, and the candidate's output compared with `F.out`
  (empty when there is none), as the driver's `checkExpectedOutput`; `skip` when the original
  does not give the expected output, for the actions that only compile, and where the
  configuration does not run on this machine (tamago; linux/arm64 on amd64 runs through
  `GOCMP_EXEC`, a command prefix such as the driver's `go_GOOS_GOARCH_exec`: `bin/repr-go check`
  sets `qemu-aarch64` when it is installed). The level relies on the printed lines being the
  original's, as the `:lines` layout keeps them ("Positions" below).

The tree level compares every file of every package, as for packages. The results' kind is
`:dirtest`, keyed by `F.go`; the work directory `.tmp/repr-go-check/GOOS-GOARCH-dirtests/`.
The identity candidate (`--make identity`) passes every level of every test in the four
configurations, and hand-made mutations of a dependency package (a reordered operand: tree;
a statement added: tree, export, code) and of a runindir test's main (a changed argument:
tree, code and run) are caught; `--mutations` does not take directory tests.

## Level 1: the trees

Both files are parsed with `go/parser` (`ParseComments`) and compared by reflection over the
`go/ast` nodes, field by field, after the normalizations below. This is go-lisp's method
(`/root/go-lisp`, commit `2483a496`: `src/cmd/compile/internal/syntax/lisp_roundtrip_test.go`,
`lispCompare`, and `golisp/SPEC.md` §8), on `go/ast` instead of the compiler's `syntax` trees,
with more normalizations, since a printer from forms has more freedom than one from go-lisp.

Not compared, because they carry no meaning for the program:

- **positions**, except where the presence of a position is syntax: `TypeSpec.Assign` (an alias
  `type A = B` against a definition `type A B`), `CallExpr.Ellipsis` (`f(x...)`) and
  `GenDecl.Lparen` (a group, see below);
- **comments**, except directives (below), and parser bookkeeping (`Incomplete`, `Implicit`,
  `Obj`, `Scope`, and the derived `File.Imports`, `File.Unresolved`).

Normalizations, each identifying two spellings that the Go specification defines to mean the
same program:

1. **Parentheses** are skipped. The tree's shape already encodes precedence, so a redundant
   pair adds nothing, and a needed one is visible as the shape it produces.
2. **Literals** are compared by kind and exact value (`go/constant`): `0x10` and `16`, `1_000`
   and `1000`, `"a"` and `` `a` `` (carriage returns are dropped from raw strings, as the spec
   says), `'\x61'` and `'a'`. The kind stays significant: `'a'` is an untyped rune and `97` an
   untyped int, `1e3` a float: their default types differ.
3. **Imports** are compared per file as a multiset of (name, path), regardless of order and
   grouping. Within a file the import order has no meaning: the linker orders initialization by
   the dependency graph and then by import path (`cmd/link/internal/ld/inittask.go`).
4. **Declaration groups:** `var` and `type` groups are split into one declaration per spec, and
   empty groups (`var ()`) are dropped, at the top level and in function bodies. A group only
   shares the keyword. A `const` group of one spec counts as ungrouped; a `const` group of
   several specs is kept as it is, since `iota` and implicit repetition depend on it.
5. **Field groups** `(a, b T)` become one field per name `(a T, b T)` in parameters, results,
   struct fields (with the tag repeated) and method lists: the language gives each name the
   type `T` either way. **Except** in type parameter lists and anywhere inside a generic
   declaration (a function with type parameters or a generic receiver, a type with type
   parameters): there the two spellings are the same program for the language, but not for
   gc. Each written `[]T` is a type object of its own and the generic dictionary lists derived
   types by identity, so the expanded spelling gets a larger dictionary and different code
   (measured below, "also generic").
6. **Empty statements** are dropped from statement lists (not as the statement of a label):
   `a(); ; b()` is `a(); b()`. `for ;; {}` and `for {}` already parse the same.
7. **Elided composite literal types:** in a literal whose type is written as an array, slice or
   map type, an element (or key) `T{...}` whose type equals the element type is the elided
   `{...}`, and `&T{...}` with element type `*T` is too (the spec's rule for elision). Only
   types known from the syntax are used; a named slice type's element type is not looked up.
   Elision through a named pointer type or a type parameter is not valid Go: the tree level
   identifies `[]PS{PS{...}}` with `[]PS{{...}}` all the same, and the compile of the export
   and code levels rejects it.

**Directives** are compared separately, per file, as a multiset of (anchor, text): `//go:`
comments (`go:build`, `go:linkname`, `go:noinline`, `go:nosplit`, `go:embed`, `go:generate`,
...) and `// +build` lines. The anchor is what the directive precedes: `header` (before the
package clause), the next declaration or spec, named by kind and name and an ordinal
(`func (*T).M#0`, `var x#0`; independent of grouping), `imports` for any import spec (they are a
set), `inside` a declaration (a directive in a function body), or `eof`. A `//go:build` line is
compared as its parsed constraint (`a&&b` is `a && b`). `//line` directives are positions and
are not compared (see "Positions").

## Level 2: the export data

Both sides are compiled by the go command of the configuration, B **in A's place**: `go list
-export` with an `-overlay` that maps each of A's files to B's (to their canonical layouts, see
level 3). So both sides have the same import path, file names, flags, and dependencies: the
original's, from the build cache. The export data of the package archive's `__.PKGDEF` member is
then compared.

gc writes it in the Unified IR format (`internal/pkgbits`). With `-d=syncframes=0` (for every
package: an export file copies parts of its dependencies' export data as they are,
`noder/linker.go`, `relocCommon`) the format is self-describing: every value is preceded by a
sync marker giving its kind (`Bool`, `Int64`, `Uint64`, a reference) and every step of the
grammar by a marker naming it. gocmp decodes this generic structure, without the compiler's
grammar, and compares the two element graphs from the roots of the `Meta` section, following
references. Pairs under comparison count as equal when met again, so cyclic graphs compare as
the largest bisimulation; element numbering and sharing do not matter. An object's companions
(`Name`, `ObjExt` with its pragmas, linkname, inlining cost and body, and `ObjDict`, its
dictionary), which share its index instead of being referenced, are compared with it. The flag
changes only the encoding of the export data: the `-S` listings of `fmt`, `strings`, `runtime`,
`encoding/json`, `sync` and `net/http` with and without it are byte-identical.

Normalizations:

1. **Positions** (a `Pos` marker, its known flag, base, line and column) are left out.
2. **The imports of a package element** are compared in the order of their paths: gc lists
   them in the order the source first mentions them (`noder/writer.go`, `pkgIdx`).
3. **Constants** are compared by exact value: gc writes an `int64`, a big integer, a rational or
   a float depending on how `go/constant` happened to represent the value (`1000` against
   `1e3`, a small value computed through big ones).
4. **A constant of a basic floating-point or complex type** is compared rounded to that type:
   types2 records some constants in a typed context exactly and others rounded, depending on
   parentheses around them; the compiler rounds them where it uses them.
5. **Derived types** (in generic code, a type is an index into the object's dictionary,
   numbered in the order gc met the types) are compared by the type the index stands for.

## Level 3: the generated code

The same compiles as level 2 print their code with `-S`: for every symbol gc emits (functions,
closures, wrappers, their funcdata, read-only data, static data, type descriptors, DWARF), its
header (kind, size, flags, frame), instructions with offsets, machine code bytes and
relocations. The listing is split per symbol and compared symbol by symbol, by name; the first
difference is shown with context and both sides' positions. Normalizations:

1. The source position printed on every instruction is removed.
2. The `R_INITORDER` relocations of a package's `..inittask` are compared in sorted order: they
   list the imported packages in source order, which the linker does not use for ordering
   (as level 1, imports).

### The canonical layout

gc's generated code depends on source positions beyond the position tables and DWARF:

- the instruction scheduler orders otherwise unordered values by position ("favor in-order
  line stepping", `ssa/schedule.go`);
- an inline mark becomes a `NOP` (`XCHGL AX, AX` on amd64) when no instruction of the same line
  can carry it;
- frame slot merging orders same-named variables by their position's text
  (`liveness/mergelocals.go`, `nameLess`);
- physical lines matter as well as the lines that `//line` directives give: layouts that
  agreed on the latter but not on the former still gave closures inlined elsewhere other
  names.

So a printer that does not reproduce the original's layout changes the code of some functions
without changing the program: compiled from their own layouts, the `reprint` candidate below
differs in code from the original in 52 packages and 26 test programs (with DWARF left out),
all by instruction order, `NOP`s and stack slot order. To compare the code of the trees rather
than of the layouts, **both sides are compiled from a canonical layout of their tokens**
(`tools/gocmp/flatten.go`), the same for every two spellings that level 1 identifies:

- every top-level function and every spec starts with `//line FILE:1` (FILE the original file's
  path), so lines count from the start of their declaration;
- every line starts with 256 spaces, past which gc's position encoding saturates the column
  (`cmd/internal/src`, `colMax` 255): a position is a line;
- a new line starts after every `;` and `{`, except inside the braces of a struct or interface
  type, unless the next token is `;`, `)` or `}` or a top-level declaration keyword;
- directives stand on their own lines; automatic semicolons become explicit; other comments are
  dropped; raw strings become interpreted ones (their newlines would count).

Parentheses, trailing commas, literal spellings, elided literal types, import order and grouping,
the grouping of declarations, fields and parameters then change neither a position nor a physical
line (`tools/gocmp/tree_test.go` checks an example). Positions must not all be equal: with every
token at one position, frame slot merging was found to depend on map order
(`internal/trace/internal/tracev1`), so the layout keeps statements apart. Under the canonical
layout DWARF is compared too (variable names, scopes, inlining); with `gocmp -keep-positions` both
sides compile from their own layouts and DWARF is left out.

## Positions: what is compared

No level compares line numbers. A candidate printed without the original's positions compiles
to a program whose position tables (pclntab, DWARF line programs) name other lines, so whatever
observes them differs: `runtime.Caller` and `runtime.Callers` frames, stack traces of panics and
`runtime/debug.Stack`, `testing`'s file:line in messages, and programs that check their own
lines (go-lisp excluded 15 such run programs, its F12). The code level compares the program
apart from those tables. A printer that writes the original positions back (`//line`
directives from the forms' `:line` and `:column` metadata) would make them equal too; this
oracle does not require it.

## Proving the oracle

Candidates made without forms, on tamago/amd64 and tamago/arm64 (2026-10-08, 64 cores):

| candidate | tree | export | code |
|---|---|---|---|
| identity (`--make identity`, a copy) | 373 + 1,705 | 372 + 1,705 | 372 + 1,705 |
| reprint (`--make reprint`) | 373 + 1,705 | 372 + 1,705 | 372 + 1,705 |
| canon (`--make canon`) | 373 + 1,705 | 372 + 1,705 | 372 + 1,705 |

(packages + test programs passing, amd64; arm64 the same with 372 and 371 packages; the one
package fewer at export and code is `unsafe`, skipped. With the corpus of `gocmp tests`, the
same three candidates on amd64 pass 373 + 1,707, 372 + 1,707, 372 + 1,707, re-run
2026-10-08.) For linux (2026-10-08) `reprint` and `canon` pass every entry at every level:
376 + 1,713, 375 + 1,713, 375 + 1,713 on amd64, 374 + 1,707, 373 + 1,707, 373 + 1,707 on
arm64.

- **reprint** is `gocmp reprint`: each file parsed, its comments dropped except the directives,
  every position reset, printed again by `go/printer`, the directives put back before what they
  preceded, then `go/format`ted (which also sorts imports). It is what a printer from a tree
  without positions or comments produces, which is what a forms printer without positions
  would produce; the forms printer keeps lines (its lines layout, PRINTER-NOTES.md). The files
  that do not parse (45 under `testdata/`, 80 error tests of `$GOROOT/test`) are copied as they
  are and listed; none is in the corpus.
- **canon** is `gocmp reprint -canon`: reprint after respelling the trees in every way level 1
  normalizes: imports one per declaration in reverse order, `var` and `type` groups split, field
  groups expanded (outside generic declarations), parentheses around every operand of a binary
  expression (except of `&&` and `||`), integers in decimal, raw strings interpreted, elided
  composite literal types written out (where the element type is an array, slice, map, struct
  or pointer type). It passes all three levels: the normalizations do not change the program,
  for gc either.
- Two respellings that are the same program for the language but not for gc, measured with
  `GOCMP_CANON_ALSO`:
  - **logical:** parentheses around the operands of `&&` and `||`. gc's front end removes dead
    branches of `if false && x` by syntax (`noder/writer.go`, `staticBool`) and does not look
    through parentheses; the dead code it keeps changes inlining and register allocation.
    Level 1 passes all (parentheses are normalized); export differs in 1 package
    (`crypto/rsa`), code in 11 packages and 1 test program.
  - **generic:** field groups of generic declarations expanded. Level 1 reports it (31 packages,
    54 tests); export differs in 6 packages and 3 tests, code in 1 package and 10 tests (the
    dictionaries).

  The forms printer therefore adds no parentheses around `&&` and `||` operands beyond
  precedence (the source's are kept, `^:go/paren`, amendment C3) and keeps the field groups of
  generic declarations (`^:go/grouped`, A1; PRINTER-NOTES.md).
- **Mutations** (`--mutations`): for each corpus entry and operation, one site of its files,
  chosen from the seed, is changed, and the result compared with the original. Every mutant is
  caught by the tree level (swaps whose operands are equal trees are not generated: that
  mutant is the same program). Mutants that do not compile count as caught by export and code.

  | operation (amd64) | mutated | tree | export | code | do not compile |
  |---|---:|---:|---:|---:|---:|
  | swap `x op y` → `(y) op (x)`, seed 1 | 1,384 | 1,384 | 182 | 617 | 42 |
  | const `n` → `n+1`, seed 1 | 1,611 | 1,611 | 292 | 1,426 | 103 |
  | drop a statement, seed 1 | 1,763 | 1,763 | 562 | 1,671 | 387 |
  | swap, seed 2 | 1,384 | 1,384 | 172 | 563 | 28 |
  | const, seed 2 | 1,611 | 1,611 | 279 | 1,441 | 93 |
  | drop, seed 2 | 1,763 | 1,763 | 551 | 1,666 | 369 |

  On arm64 (seed 1): swap 1,384/182/627, const 1,611/293/1,425, drop 1,763/563/1,670. On
  linux/amd64 (seed 1, mutated/export/code): swap 1,387/182/614, const 1,614/295/1,428, drop
  1,770/557/1,677, every mutant caught by the tree level. The
  rest (entries without a site) have no binary expression, integer literal or droppable
  statement. Export catches what changes the package's interface or an inlinable body; code
  misses what compiles the same: swapped operands of commutative operators, constants and
  statements in code that is not compiled (unused constants, uninstantiated generic code,
  branches on constants).

Timings (64 cores): a run over the whole corpus at three levels takes about 10 s with a warm
build cache, 56 s from an empty one (the cache grows by about 1.5 GB: the standard library
compiled with `-d=syncframes=0`, and each package's two canonical compiles). The first run for
a new configuration takes about a minute (it also finds the test programs that compile): 49 s
for linux/amd64 and 46 s for linux/arm64 (2026-10-08), 10 to 11 s after. `--make reprint` takes
2.4 s; `--mutations` 30 to 45 s for its three operations.

## Tests that embed their own sources

TamaGo has no file system at test time, so its `testdata_tamago_test.go` files embed what a
package's tests read, the package's own Go files among them (`//go:embed *.go`, `*`,
`example_test.go`, ...). The code level compiles the candidate in the original's place through
the go command's `-overlay`, which `//go:embed` reads too: the test binary embedded the
candidate's text, under the canonical layout the flattened text of either side, and a string
symbol differed whatever the candidate (`symbols only in A: go:string..gostring...`). Nine
packages were known so at the code level (crypto, go/format, go/parser, go/printer,
internal/trace, io/ioutil, net/http, os, sync).

Since the user's decision of 2026-11-22, `bin/repr-go roundtrip --tests` prints those files in
mode `:full` (`bin/repr-go`'s `roundtrip_tests_embedded`): after the corpus is converted and
printed (mode `:lines`), the Go files a package embeds from its own directory (the `EmbedFiles`
of `go list -test`'s packages and test variants; only the package's own files are compiled in
the original's place, gocmp's overlay) that the candidate holds are replaced by their print from
mode `:full` (`bin/repr-go read --full --tests` of the packages that hold them, printed into
`cand-tests-full`), each compared with its original byte for byte (a difference fails the round
trip). The test binary then embeds the original's text, and the code level compares the
program's code. Twelve packages have such files (the nine, and internal/types/errors,
path/filepath and runtime/metrics, whose `:lines` prints flattened as their originals do); the
other files of each package stay printed from mode `:lines`, and the text level (`roundtrip
--text --tests`) proves mode `:full`'s print of every file of the corpus.

The negative controls `embed PACKAGE` (test/repr/go/roundtrip-controls.txt, one for each of the
nine; `bin/lib/repr-go/check`'s `--controls`, judged only with `--with-tests`) alter one of the
package's embedded files in its text alone (the first of `cand-tests.embedded.txt`'s in its
directory, an empty declaration group appended, which the tree level identifies away) and compare
the package with its original at the levels tree and code: the tree level passes, the code level
must fail, or the control fails the run. Restoring the files' `:lines` prints instead, the state
before the decision, fails the code level for seven of the nine: go/format's `format_test.go` and
sync's `example_test.go` print from mode `:lines` with their originals' tokens today, so their code
passed either way (the known entries dated from an earlier printer).

## Known gaps

- **Line numbers** are not compared (see "Positions").
- **gc is not the language.** Level 1 identifies spellings by the language's semantics; gc's
  output can still differ for two of them (parentheses around `&&`/`||` operands, generic field
  groups, measured above). The first is reported only by the export and code levels.
- **Elision** is normalized only where the element type is written in the literal's type, and
  identifies invalid spellings through named pointer types (caught by the compile).
- **Test files** (`_test.go`) of the packages are compared only with `--with-tests` (`gocmp
  -tests`): the trees of the package's `GoFiles`, `TestGoFiles` and `XTestGoFiles`, and the
  export data and code of every package `go list -test -export` compiles (the package, its
  test variant, the external test package, the generated test main), paired by import path,
  the code split by the go command's `# pkg` headers; test-only packages are included (379
  packages for tamago/amd64). Packages are compared per configuration: files of other
  GOOS/GOARCH or build tags are not. A test that embeds the package's own Go sources (TamaGo's
  `testdata_tamago_test.go`, `//go:embed *.go`) embeds the candidate's text, so its code
  differed whatever the candidate (9 std packages) until 2026-11-22: those files are printed in
  mode `:full` since (below, "Tests that embed their own sources").
- **Export data** must be Unified IR version 4 with sync markers (go1.27); dictionaries are
  read only for their derived types. Other dictionary lists (runtime types, itabs,
  subdictionaries) are compared by index, which would report a renumbering as a difference.
- **The code level** compares gc's `-S` listing, not the object file: the object's own
  metadata (header, build ID, symbol indexes) and what the linker makes of it (dead code
  elimination, final addresses) are not compared, and DWARF only under the canonical layout.
- **The build cache's replay.** The go command prints a cached compile's `-S` listing from
  the build cache, and prints nothing, silently, when that entry is missing
  (`cmd/go/internal/work/buildid.go`, `showStdout`). Two programs (`chanlinear.go`,
  `maplinear.go`, linux/amd64, 2026-10-08) were found with compiles cached without their
  output: both sides listed nothing, and the code level passed vacuously. gocmp now compiles a
  side again under a fresh cache key when a package's listing is empty (each file with a
  comment appended, which changes no position or code), and reports `error` if it is still
  empty. Re-run with the guard, every entry of the four configurations' round trips has
  non-empty listings and passes.
- **gc's own nondeterminism** under equal positions (above) is avoided by the layout, not
  excluded in general: a difference that comes and goes between two runs of the same comparison
  would be gc's.

**The negative controls** (doc/GATE-SURVEY.md, GTS88 (b), 2026-11-07): `test/repr/go/roundtrip-controls.txt`, lines `package|test|text SUBJECT REFERENCE`: the candidate of one entry judged against the original of another, by gocmp at the tree level (`package`, `test`; `bin/lib/repr-go/check --controls`) or byte for byte (`text`), which must fail; a control that passes fails the run. `test/repr/go/controls-test.bash` proves the wiring on a few files.
