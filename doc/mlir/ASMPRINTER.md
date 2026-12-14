# ML7's printer: mlir-opt's canonical print (queue 633, track E2b)

ML7's exit criterion (doc/mlir/MLIR-SURVEY.md §5, "Judges" (3); §14, ML7's row): **the parse-and-print files' `CHECK` lines
pass on the canonical print**. This track builds that printer, `arbace.repr.mlir.asmprinter`, a port of llvmorg-23.1.5's
`mlir/lib/IR/AsmPrinter.cpp` above D's printer API (`arbace.repr.mlir.asm`, doc/mlir/ASM-API.md) and the ops' registered
printers, puts it in lit's tool table as `mlir-opt` (`arbace.mlir.lit`, doc/mlir/LIT.md) with `arbace.filecheck` as
FileCheck, and judges every parse-and-print file of the corpus by its own RUN and CHECK lines: `bin/repr-mlir print-check`.

The sources, all from the pinned `llvm-project-23.1.5.src.tar.xz` (`test/mlir/corpora.edn`), read-only under
`.tmp/mlir/src/llvm-project-23.1.5.src/`; no mlir-opt runs anywhere (there is none on the hosts), so every judge is the test
files' own CHECK lines. No case of LLVM 23.1.7 (the VM's `/usr/lib/llvm23/bin`) against the pin arose: the printer is judged
by the pinned tests alone.

## The files

| file | namespace | what |
|---|---|---|
| `arbace/repr/mlir/asmprinter.ae` | `arbace.repr.mlir.asmprinter` | the printer, the forms' normal form, the `mlir-opt` tool |
| `arbace/repr/mlir/apfloat.ae` | `arbace.repr.mlir.apfloat` | APFloat's semantics and printing (`printFloatValue`'s text); since queue 633's L2 the one port the bytecode shares (doc/mlir/BYTECODE.md §9): every builtin float type's semantics, the 8-, 6- and 4-bit kinds too |
| `arbace/repr/mlir/ops/names.ae` | `arbace.repr.mlir.ops.names` | the `getAsmResultNames` and `getAsmBlockArgumentNames` hooks of ops no hand port carries |
| `arbace/repr/mlir/ops/funclike.ae` | `arbace.repr.mlir.ops.funclike` | `ml_program.func` and `ml_program.subgraph` over `function_interface_impl` |
| `arbace/repr/mlir/ops/directives2.ae` | `arbace.repr.mlir.ops.directives2` | irdl's `SingleBlockRegion`, `NamedValueList(WithVariadicity)`, `AttributesOp`; ml_program's `SymbolVisibility` |
| `test/mlir/print_check.ae` | `mlir.print-check` | the verdict level: the suite, the files, the classes, the controls, the record |
| `bin/lib/repr-mlir/print-check.bash` | | `bin/repr-mlir print-check` |
| `test/mlir/print-results.edn` | | the record: `[FILE RESULT REASON]` per file |
| `test/mlir/divergences-print.edn` | | the classes of the non-passes |
| `test/mlir/controls-print.edn` | | the negative (and positive) controls |

The name hooks of E2's ops (linalg's region arguments, `linalg.generic`'s, `linalg.map`'s, `linalg.reduce`'s, `transpose`,
`broadcast`, `pack`, `unpack`) are in `arbace/repr/mlir/ops/linalg.ae`; a hook is registered with `asm/register-op!`'s
`:asm-result-names` (`(fn [op] -> [[result-index name] ...])`, in the order the C++ calls `setNameFn`) and
`:asm-block-argument-names` (`(fn [op region-index] -> [[argument-index name] ...])` of the region's entry block).
DECISION 633-E2b-1: the hooks of ops whose syntax another track ports (E1's memref, tensor, arith ...) live in
`ops/names.ae` so that no other track's file changes; a track may move them into its own file (`register-op!` merges).

## The pipeline

`(asmprinter/mlir-opt ctx args)` is the tool's contract of `arbace.mlir.lit` (`{:exit :stdout :stderr}`):

1. `parse-args`: the options the parse-and-print RUN lines use (below); any other option refuses (`arbace.mlir.lit.shell/refuse`:
   the file gets no verdict of its own, `:refused`).
2. The input (a file or stdin, bytes as Latin-1) split at `// -----` with `-split-input-file[=MARKER]`
   (`arbace.repr.mlir/split`, ToolUtilities.cpp's `splitAndProcessBuffer`); each chunk's buffer is named
   `within split at NAME:LINE offset ` as the C++ names it (the locations of `-mlir-print-debuginfo` carry it); the
   outputs joined by `// -----\n`; a chunk's error is `NAME:LINE:COL: error: MSG` on stderr, the exit 1.
3. `print-section` (MlirOptMain.cpp's `processBuffer`): `generic/parse-section` reads the chunk (D's reader with every
   registered custom syntax); a custom op the reader does not know stops it (`custom syntax not read: {...}`, the reason the
   classes match); the alias definitions applied (`resolve-aliases`); the implicit `module { }` of `parseSourceFileForTool`
   unless the chunk is one `builtin.module` or `-no-implicit-module`; the locations dropped, or made the parser's with
   `-mlir-print-debuginfo` (`add-locs`); the forms put in MLIR's normal form (`norm-op`); `print-top`.
4. `print-top` (`Operation::print`, `printTopLevelOperation`): SSANameState's names (`rename`), a visit pass over the op
   (AliasInitializer's `visit`), the aliases (`initialize-aliases`), then the print: the non-deferred aliases, the op
   (`asm/section-items` with every op `:canonical`: custom where a printer is registered, else generic), a newline, the
   deferred aliases.

### MLIR's normal form (`norm-op`, `norm-attr`, `norm-type`)

What MLIR holds after parsing, so that the printers print what mlir-opt prints: an integer attribute's value of its type's
width (`APInt`, signless printed signed, `i1` as `true`/`false`), an untyped one `i64`; a float's value through
`arbace.repr.mlir.apfloat` (`printFloatValue`: the six-digit exponential text when it reads back, else toString's
default form, else hex: infinities, NaNs and values whose default form has no '.'; every builtin float type since L2); `dense<...>` as `printDenseElementsAttr` (splat, nested brackets by shape, a hex string `"0x..."`
when not a splat and over 100 elements, `i1` one byte an element); affine maps and sets as `AffineExpr.cpp` builds them
(K's `arbace.repr.mlir.affine-simplify`, called for every map, also inside `affine.for`'s bounds through
`af/*built-print*`); memref's identity layout and memory space 0 dropped; `strided` with offset 0 shortened; a dialect
attribute's and type's parameters normalized as attributes and types; a location as `Location.cpp` holds it
(`canon-loc`: `FusedLoc::get`'s flattening and dropping, a file location of a line alone at column 0, a range of one
point a `FileLineColLoc`, a name location's unknown child dropped).

### SSANameState (`number-values`, `rename`)

The values numbered as `SSANameState::numberValuesInRegion` and `numberValuesInOp` do: a region stack with the counters
saved and restored per isolated region, `%argN` for entry-block arguments, `%N` for results, the hooks' names uniqued with
`_N` suffixes (`uniqueValueName`, the scoped used-name table), `sanitizeIdentifier` (`$._-` allowed, a leading digit or an
invalid character escaped), result groups (`%x:3`) as `getResultIDAndNumber` makes them; a multi-result op without
`OpAsmOpInterface` names the first value of each ODS result group as `genOpAsmInterface` generates; `^bbN` labels and their
predecessor comments (`// pred: ^bb0`, `// 2 preds: ...`); `-mlir-print-unique-ssa-ids` and the generic form number
uniquely (`shouldPrintUniqueSSAIDs`). `OpAsmPrinter::shadowRegionArgs` (SSANameState::shadowRegionArgs, called by an op's
custom printer: test.isolated_region's) is register-op!'s `:shadow-region-args` (`(fn [op] -> [[region-index [operand
...]] ...])`, the operands as written): the region's entry arguments take the operands' printed names after the numbering,
when the op prints custom. The hooks see the op's form and, for `arith.muli`'s vscale name, the operands'
defining ops (`names/*defining-op*`).

### AliasInitializer and AliasState (`initialize-aliases`)

Every attribute and type the print passes through is visited (a capture of `pr/*print-hook*`), its sub-elements first,
with its alias depth; the names from the builtin's `getAlias` (`map`, `set`, `loc`, `distinct`, `tuple` over 16
elements) and the dialects' hooks (`register-alias-hook!`): the mnemonic aliases of the defs with `genMnemonicAlias`
(llvm's loop and debug-info attributes, ml_program's extern, two test defs), sparse_tensor's `sparse`, the test dialect's
(TestDialectInterfaces.cpp); a final alias stops the search, an overridable one lets a later dialect override it. Sorted
by depth, types before attributes, then the name; the names uniqued (`uniqueAliasNameIndex`: `#map`, `#map1`, ... and the
`_N` rule for a name ending in a digit); an alias that can be deferred (a location's, or one only reached through
deferrable ones) printed after the op. A type alias is used only after it has been printed (`!tuple` inside a later
definition). `printAlias` (`(h :alias x nil)`) lets a dialect printer print an alias of its parameter
(`printStrippedAttrOrType`, `printConditionalAlias`).

### The file metadata (`{-# ... #-}`)

`printFileMetadataDictionary` and `printResourceFileMetadata`: the dialect resources the print reaches (builtin's
`dense_resource<KEY>`, the test dialect's `e1di64_elements`; recorded by the print hook in the order first printed) that
have data in the section's `dialect_resources`, as `"0x..."` in upper-case hex, then every `external_resources` entry the
section holds (FallbackAsmResourceMap: a blob, a bool, an escaped string), with the C++'s commas and the limit of
`--mlir-elide-resource-strings-if-larger`.

### Locations (`-mlir-print-debuginfo`)

The parser's locations: an op written without `loc(...)` at its name's token (`parseGenericOperation`'s `srcLocation`,
`parseCustomOperation`'s `opLoc`: mlir/lib/AsmParser/Parser.cpp:1529, 2085, 2181; its first result's token, `parseOperation`'s
`loc` at :1263, places only its errors; queue 633, L10), a block argument at its name, a built op or argument at its parent's,
but for linalg's built regions (LinalgOps.cpp): a named op's arguments and ops at the unknown location (`fillStructuredOpRegion`,
:151, :161), linalg.transpose's and linalg.broadcast's arguments at their operands' locations (`buildIdentityRegion`,
`buildGenericRegion` :1116-1134), linalg.map's and linalg.reduce's short-form arguments at the unknown location
(`addBodyWithPayloadOp`, :1546-1580), the implicit module at `0:0`, each `"BUFFER":LINE:COL`; printed as `loc(...)` after the
op, aliased `#locN` and deferred as AliasState does; a location nested in another (a fused location's, a name's child) printed
by its alias. `-mlir-print-local-scope` prints them inline.

## The hooks in D's and F's files

Additive, no behaviour change when unbound:

- `arbace.repr.mlir.print/*print-hook*` (`(f kind x print)`): `type-str`, `attr-str`, `label-str` and `loc-str` consult
  it (kinds `:type`, `:attr`, `:label`, `:loc`); `(f :alias x nil)` is `printAlias` (the alias's text or nil), asked by
  `attrs.ae`'s `print-stripped` and `attrs/test.ae`'s `ConditionalAlias` (F's files).
- `print/*bare*`: true while a printer prints an affine map's own text (`raw_ostream << AffineMap`), never aliased;
  `ops/common.ae`'s `affine-map-text` binds it (E1's file).
- `print/*mlir-opt*`: true while the canonical printer prints; DECISION 633-E2b-2: under it `linalg.map` and `linalg.reduce`
  print their short form (`{ arith.addf }`) whenever `canUseShortForm` holds, as the C++ does, where the read level keeps
  E2's DECISION E2-3 (the short form only for a body the parser built) for its round trip.
- `arbace.repr.mlir.affine/*built-print*`: an affine expression printed as built (K's simplification).

## The options

Mapped: `-split-input-file[=MARKER]`, `-allow-unregistered-dialect`, `-mlir-print-op-generic`, `-verify-roundtrip`
(accepted: the round trip itself is the read level's judge), `-mlir-print-local-scope`, `-mlir-print-unique-ssa-ids`,
`-no-implicit-module`, `-mlir-print-debuginfo`, `-mlir-elide-elementsattrs-if-larger=N` (`dense_resource<__elided__>`
for a non-splat elements attribute over N, a sparse one by its indices or values), `--mlir-elide-resource-strings-if-larger=N`
(a resource entry whose text is longer than N left out, 0: every entry), `--mlir-print-skip-regions` (a region printed
`{...}`, `print/*skip-regions*`), `-mlir-pretty-debuginfo` (printLocationInternal's pretty form, `print/*pretty-debuginfo*`
and `print/loc-suffix`), `-verify-each` (a pass manager option: with no pass named, nothing to verify after), `-o FILE`. DECISION 633-E2b-3: any other option refuses (no verdict) rather
than being ignored, so that a file whose output depends on it is never judged on a print that leaves it out. Refused today:
`-emit-bytecode` (13 files), `-mlir-print-value-users`, `--mlir-very-unsafe-disable-verifier-on-parsing`, `--irdl-file`,
`--run-reproducer`, `--show-dialects`. lit's `test` (`test -f %t`) is a tool of the suite (`print_check.ae`'s
`test-tool`).

## The verdict level: `bin/repr-mlir print-check`

`bin/repr-mlir print-check [--record] [--only ID,...] [--no-controls] [--logs DIR]` (Makefile: `mlir-print-check`,
`mlir-print-check-record`):

- The files: `test/mlir/corpus-files.tsv`'s rows of kind `parse-print` (`arbace.mlir.corpus`'s classifier on lit's reader:
  RUN lines of mlir-opt with no pass named, the `| mlir-opt | FileCheck`, `-mlir-print-op-generic` and `-verify-roundtrip`
  variants, `test/IR` alike): 184 files (the survey's approximate 188; doc/mlir/CORPUS.md, "Against the survey's
  whole-suite kinds").
- The suite: `mlir/test/lit.cfg.py` as data (`suite`): its suffixes and excludes, `FILECHECK_OPTS` (`-enable-var-scope
  --allow-unused-prefixes=false`), the substitutions, `mlir-opt` resolved in-process to `asmprinter/mlir-opt`, FileCheck
  to `arbace.filecheck`.
- Each file's lit verdict (`arbace.mlir.lit/run-test`), its reason the first failing stage's tool and first error line
  (paths relative to `mlir/test`), the logs of the non-passes in `.tmp/mlir-print-check/logs/ID.txt`.
- Compared with the record `test/mlir/print-results.edn` (`--record` writes it; a plain run fails on a row that differs);
  every non-pass in a class of `test/mlir/divergences-print.edn` (a row in no class fails the run).
- The controls (`test/mlir/controls-print.edn`), each must hold: `:positive` (the subject passes), `:foreign-checks` (the
  subject's RUN lines and text with another file's CHECK lines: must fail), `:broken` (the printer with one rule broken,
  `asmprinter/*broken*`: `:alias-hoisting`, `:result-names`, `:float-print`; must fail). 10 controls, 10 hold. A row edited
  in the record makes the run fail (checked by hand at 88b3c314d).

## The measure (mlir2-E2-ops at HEAD: mlir2-1208 f841552a7 with D, E1b, F, I, K merged)

**95 of 184 files pass** (of them `test/IR`: 19 of 32), 69 fail, 20 refused; 10 controls hold; 22.5 s for the 184. The
non-passes by class:

| class | files | what |
|---|---|---|
| `:custom-cpp` | 20 | an op's C++ parser not ported (omp's, wasmssa's, spirv's, async.execute, the test dialect's ...): P's |
| `:format-refusal` | 17 | the format engine refuses: ODS properties (llvm's overflowFlags, noWrapFlags), inferReturnTypes, defaults: D2's |
| `:bytecode` | 15 | `-emit-bytecode` or a `.mlirbc` input: ML7's bytecode, track L |
| `:custom-directive` | 15 | a `custom<...>` directive not ported (acc's Var, gpu's AsyncDependencies, test's OptionalLoc ...): P's |
| `:dialect-attr-type` | 7 | quant's types, sparse_tensor's encoding, xegpu's tensor_desc read opaque and printed as written; async's value type, a test type format not ported: F's |
| `:options` | 5 | an mlir-opt option the printer does not map (above) |
| `:op-unknown` | 3 | a test extension's transform op not in the ODS table |
| `:printed-generic` | 2 | written generic, its custom printer not ported (test.polyfor) or refused (llvm.getelementptr's property) |
| `:name-hooks-uses` | 2 | omp.new_cli's and omp.canonical_loop's name hooks walk the values' uses (since E1c: ported, the class gone) |
| `:other-tools` | 2 | mlir-rewrite, mlir-transform-opt |
| `:defaults` | 1 | `IR/core-ops.mlir`: the generic read does not populate ODS defaults (arith's fastmath): D's follow-up |

The printer's own failures are `:printed-generic`, `:name-hooks-uses` and `:defaults` (5 files, each waiting on another
part) and one option of `:options` (`-mlir-print-value-users`); the rest stop before the printer, in the reader, the
bytecode, a dialect's syntax or a tool. The measure moved from 56 (the first full run) through 61, 81 (E2b's locations,
aliases, ports of the reader blockers), 91 (E1b's ports merged) to 95 (the file metadata, the skip-regions, pretty
debug-info and resource-limit options).

Since queue 633's E1c (2026-12-08, on `mlir2-E1-ops` after `mlir2-1208` `c70058c23`): `rename` builds the ops' parents and
their results' uses (`value-uses`: an operand is the value its name has in the innermost region defining it) and binds them for
the hooks as `names/*parent-of*` and `names/*uses-of*`; omp's hooks (OpenMPDialect.cpp's `NewCliOp::getAsmResultNames` with
`decodeCli`, `CanonicalLoopOp::getAsmBlockArgumentNames`, both through `generateLoopNestingName`) are in
`arbace.repr.mlir.ops.omp`, and `:name-hooks-uses` is gone (its two files and `cli-canonical_loop.mlir` pass; the control
`:broken-result-names-omp`). `vector.mask` prints its masked op by its identity, custom as read, without results
(`asm/print-custom-or-generic-op`'s `results?`). The measure with D2 merged: 107 of 184 pass, 57 fail, 20 refused, 12 controls.

## What is left

- The printer: `-mlir-print-value-users` (it needs the op ids SSANameState gives ops without results under that flag; the
  use table is there since E1c).
- The reader blockers (`:custom-cpp`, `:custom-directive`): track P, measured by this check.
- `:format-refusal`, `:defaults`: D2. `:bytecode`: L. `:dialect-attr-type`: F's follow-up.
