# Track M: the diagnostic verifier and the structural verifier (queue 633, ML6)

As built on `mlir2-M-verify` (base `mlir2-1208` at `031e7afc4`, track D's `mlir2-D-asm` merged through `4d9ed0850`, then
`mlir2-1208` at `235bb4fa0`: D, E1, E2, F, G, H, J and K's work as the coordinator merged it). ML6 of
doc/mlir/MLIR-SURVEY.md (§4.3, §6.3): MLIR's `-verify-diagnostics` and the verification `mlir-opt` runs after the parse, over
repr/mlir's forms. Every port cites its source, paths under `mlir/` at the pin, llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`,
the pin of `test/mlir/corpora.edn`), and follows it: the same decisions in the same order, MLIR's messages at MLIR's places.
The ODS half of the invariants (the constraints' predicates) is track K's `arbace.mlir.verify-ods` (633-K2); the dialects' own
`verify()`s are the ports' (E1, E2: a registration's `:verify`).

## The diagnostic verifier: `arbace.mlir.diag`

A port of `lib/IR/Diagnostics.cpp`'s `SourceMgrDiagnosticVerifierHandler` (`computeExpectedDiags`, `computeRegex`, `process`,
`verify`) and of the parts of `SourceMgrDiagnosticHandler` it prints through (`emitDiagnostic`, `convertLocToSMLoc`), over
`llvm/lib/Support/SourceMgr.cpp`'s printing as `arbace.filecheck.sm` ports it, with `arbace.filecheck.regex` (the port of LLVM's
`Regex`, Henry Spencer's engine) for the directives and the `-re` patterns.

- `(diag/compute-expected TEXT)`: the expected diagnostics of a buffer, `{:diags :unknown :errors}`, each `{:kind :line :pos
  :substring :re}`; `@above`, `@below`, `@+N`, `@-N`, `@unknown`; a `-re` whose pattern does not compile is an error at its
  directive (`computeRegex`'s message).
- `(diag/verify-buffer NAME TEXT EMITTED {:level :all|:only-expected})`: the whole run, `{:ok :output :expected :unmatched}`,
  `:output` what mlir-opt prints on stderr (`unexpected error: MSG`, the near miss `'note' diagnostic emitted when expecting
  a 'error'`, then `expected error "TEXT" was not produced` in the file's order, the `@unknown` ones last, each through
  `SourceMgr::PrintMessage` with the source line and the caret).
- `(diag/judge-section NAME TEXT START END EMITTED {:level})`: the same for one section of a split file (the file's
  expected diagnostics whose line is the section's: MlirOptMain's one handler over the file, the chunks keeping the file's
  lines and columns), plus `:first-matched` (whether the first emitted diagnostic matched one, at its line, kind and text)
  and `:texts` (the expected texts).
- `(diag/error-at TEXT POS MSG [SEVERITY])`: an emitted diagnostic at a file offset.

An emitted diagnostic is `{:severity :error|:warning|:note|:remark :line L :col C :message M}`, the file's line and column; a
note follows its diagnostic. The reader's first error ends the parse, as MLIR's parser does; MlirOptMain verifies on the
parse unless `--mlir-very-unsafe-disable-verifier-on-parsing`.

## The structural verifier: `arbace.mlir.verify`

Two phases over the forms, as mlir-opt runs them:

1. **The parse's resolution** (`lib/AsmParser/Parser.cpp`, `Parser.h`: `OperationParser`): the SSA name scopes
   (`pushSSANameScope`, `popSSANameScope`; an isolated scope at the top, and a custom region parsed with
   `enableNameShadowing`, Parser.cpp:2310-2314: `test.isolated_region`'s, the only one at the pin, DECISION 633-M9; generic
   regions never isolate), `resolveSSAUse` (`use of value '%x' expects different type than prior uses: 'T'
   vs 'U'` with its note `prior use here`, `reference to invalid result number`, the forward placeholders), `addDefinition`
   (`redefinition of SSA value` with `previously defined here`, `definition of SSA value '%x#N' has type 'T'` with
   `previously used here with type 'U'`), `getReferenceLoc`'s `region entry argument '%x' is already in use`, the blocks'
   forward references (`reference to an undefined block`, sorted), `parseGenericOperation`'s order (the unregistered dialect
   at the token after the name, `successors in non-terminator` at the `[`, the results defined at their names), the operands
   resolved in their parser's order (DECISION 633-M6), each op's parse-time ODS checks as its parser makes it (DECISION
   633-M8: K's `vo/verify-properties-conversion`, `vo/verify-inherent-attrs`, `vo/verify-format-types`), then
   `finalize` (`use of undeclared SSA value name` sorted, the deferred location aliases: `operation location alias was never
   defined`, `expected location, but found 'X'`). The first error ends it.
2. **The verification** (`lib/IR/Verifier.cpp`'s `OperationVerifier`) of the parse's temporary `builtin.module`:
   - the walk: an op's entrance (its invariants, the token checks, its regions: `expects graph region #i to have 0 or 1
     blocks`, `entry block of region may not have predecessors`), a block's entrance (`empty block: expect at least a
     terminator` unless it may be valid without one; `operation with block successors must terminate its parent block`), the
     ops, a block's exit (`branching to block of a different region`, `block with no terminator, has OP`, OP printed generic
     in local scope as `adjustPrintingFlags` makes it, with `SSANameState`'s local numbering from the nearest isolated
     ancestor), an op's exit (its IsolatedFromAbove children verified, all of them, then its region invariants; an
     unregistered op's `created with unregistered dialect...` or `unregistered operation 'X' found in dialect ('d') that does
     not allow unknown operations`, the dialects that allow them llvm, nvvm, rocdl, shape, spirv and test);
   - dominance (`lib/IR/Dominance.cpp`: `properlyDominatesImpl`, the blocks' tree of each multi-block SSACFG region by Cooper,
     Harvey and Kennedy's algorithm, the tree LLVM's Semi-NCA gives): `operand #N does not dominate this use` with its note
     (`operand defined here (op in the same block|same region|a parent region|a child region|is neither...)`, or `operand
     defined as a block argument (block #i in ...)`);
   - a registered op's invariants in `OpDefinitionsGen`'s `genTraits` order: the size traits (`lib/IR/Operation.cpp`'s
     `verifyZeroOperands` and the rest), the structural traits (`SingleBlock`, `HasParent`, `ParentOneOf`, `HasAncestor`,
     `NoRegionArguments`, `AttrSizedOperandSegments` and `AttrSizedResultSegments` with the properties' semantics: a size
     attribute that is not a dense i32 array of the op's ODS group count is dropped by the generated `setInherentAttr`, so
     the trait reads zeros), `OpInvariants` (`op-invariants-hook`: K's `vo/verify-op`, the generated
     `verifyInvariantsImpl`; where it refuses, the required attributes in sorted order, DECISION 633-M8), the other traits that
     verify (`IsTerminator`, the `Same*` type traits, `Elementwise`, `ResultsAreFloatLike`, the Symbol interface's `verify`), then the op's `verify()` (`builtin.module`'s, `lib/IR/BuiltinDialect.cpp`, and a
     registration's `:verify`); at exit the region traits `SingleBlockImplicitTerminator`, `IsIsolatedFromAbove` (`using value
     defined outside the region` with `required by region isolation constraints`) and `SymbolTable` (`lib/IR/SymbolTable.cpp`:
     `redefinition of symbol named 'X'` with `see existing symbol definition here`);
   - `--no-implicit-module`'s container: `source must contain a single top-level operation, found: N` at the chunk's start
     (`0:0` for the first).

The API (for D's canonical text, E2's printer and K's ODS half):
- `(v/context NAME FILE-TEXT START SECTION-TEXT FORMS OPTS)`, OPTS `{:allow-unregistered :no-implicit-module :ods}` (`:ods
  false`: without K's ODS half); `(v/verify-forms CONTEXT FORMS)` → `{:diags [...] :stage :resolve|:verify|:container|nil
  :port-errors [...] :refusals [...]}`, the diagnostics in diag's shape (one emitted after a refusal marked `:after-refusal
  true`), the refusals `{:refused CLASS :why TEXT :op NAME :stage :parse|:verify}`;
- `(v/verify-section TEXT FORMS [OPTS])`: a section alone;
- `(v/first-failure FORMS)`: the first error's message or nil, asm's `verify-hook` shape; `(v/install-verify-hook!)` sets
  `asm/verify-hook` to it (opt-in: loading the namespace changes nothing);
- `v/op-invariants-hook`: an atom, `(fn [op-form aliases] -> nil, a message, {:message :at} or {:refused ...})`, K's
  `vo/verify-op` by default;
- `v/structural-messages`, `(v/structural-message? TEXT)`: the messages this namespace gives.

## The check: `bin/repr-mlir diag test|check` (`make mlir-diag-test`, `make mlir-diag-check`)

- `diag test`: `test/mlir/diag_unit.ae` (the directives' placement, the matching rules, MLIR's messages and places; MLIR's own
  tests of `-verify-diagnostics` judged by their CHECK lines through `arbace.filecheck`) and `test/mlir/verify_unit.ae` (small
  sections and MLIR's diagnostics for them), with their negative controls.
- `diag check [--verify] [--record] [--only LIST] [expects] [valid]`: the core tier's sections (`test/mlir/corpus-tier.tsv`):
  `expects`, those with an expected-* line; `valid`, those of kinds pass, parse-print and execution with none. Each read as the
  read level reads it (the dialects' ports loaded), with mlir-opt's options since D3 (its RUN line's
  `-allow-unregistered-dialect`, the errors MLIR emits after the reader's, K's parse-time checks through the reader's hook:
  DECISION 633-M10); its reader error, else (with `--verify`) the verifier's diagnostics, judged
  by `diag/judge-section` against its own expected-* lines with the options of its file's RUN lines (`-allow-unregistered-dialect`,
  `--no-implicit-module`, `-verify-diagnostics=only-expected`, `--mlir-very-unsafe-disable-verifier-on-parsing`). Rows `[ID
  RESULT REASON CORPUS]` against `test/mlir/diag-results.edn` (`--record` rewrites the run corpora's rows), every non-pass in a
  class of `test/mlir/divergences-diag.edn`, the controls of `test/mlir/controls-diag.edn` failing as they must. A section of
  kind pass-diagnostics or translation that reads and verifies with no diagnostic is `:left` (its diagnostics are its
  passes', ML7's); a custom op the reader has no port of is `:custom`; a section that does not pass, where K's ODS half
  refused an op and no diagnostic was emitted before that refusal, is `:refused` (DECISION 633-M8, class `:ods-refused`).
  `--no-ods` runs the verifier without the ODS half (a measurement: the record is neither compared nor written). A section whose expected diagnostics all are the
  structural verifier's (`v/structural-message?`) and that does not pass fails the check unless its class is marked
  `:structural true` (none since D3: `:structural-in-reader` held the three the reader owed until then). The reader's error is emitted with its notes: Parser.cpp's
  `Available dialects: ...` after `Dialect `d' not found for custom op`, and a reader's own `:mlir/notes` (`[[AT MSG] ...]`, AT a
  section offset). A section with check lines in a file whose run checks the handler's own output (`not mlir-opt ...
  -verify-diagnostics ... 2>&1 | FileCheck ARGS`) is judged as that run judges it: the handler fails (`not`) and FileCheck
  passes the section's check lines over what the handler printed for it (DECISION 633-M25).

## The roads: a module verified at its read (mlir-verify-road-1224)

MLIR verifies a module before anything runs it, at llvmorg-23.1.5: mlir-opt on parse (Parser.cpp:969, `verifyAfterParse`
true by default, AsmState.h:475; MlirOptMain.cpp:519), mlir-runner after its parse (JitRunner.cpp:148), mlir-translate after
its parse (Translation.cpp:150). Until mlir-verify-road-1224 the four roads that run or translate a module read it and went on
unverified, so a module mlir-opt refuses ran, read out of bounds (vector.shuffle's mask, vector.extract's position), ended in
mliri's internal errors (rc 70) or crashed the translation (llvm.cond_br's operand count). Built as recommended, not ruled by
the user: each road now reads through `arbace.mlir.verify-road/read-verified`, which installs K's parse-time hook (its
`*parse-time*` refusals, the reader's own errors), reads, and verifies the forms with `arbace.mlir.verify/verify-forms`
(`:allow-unregistered true` stays, as the roads read), the first error refusing the module before its lowering, in the
verifier's words and at its place:

- mliri's `prepare` (`bin/repr-mlir eval`, its AOT level): the file unread, its row `FILE :unread "error: {:line :col :msg
  :verify true}"`;
- MLIR on the core's `runs-of` (`arbace.kernel.mlirflat`, `bin/lib/core/mlir-flat`): the run refused, class `verify`;
- the translation's `translate-chunk` (`arbace.mlir.llvm.tool`, mlir-translate's stand-in): the chunk's error, as its parse's;
- mlir-runner's `prepare` (`arbace.mlir.runner`): `FILE:L:C: error: MSG`, then `could not parse the input IR`, exit 1.

The control: `REPR_MLIR_VERIFY_OFF=1` turns the verification off on every road, `REPR_MLIR_VERIFY_OFF=mliri,runner` (a comma
list of `mliri`, `mlirflat`, `translate`, `runner`) on those; an unknown name is an error. With it off a road is as it was.

The verifier's own throw is a class of its own, "the verifier threw" (a073's note; built as recommended, not ruled by the user):
when `verify-forms` throws, `failure` (and `passes-failure`) rethrow it as `the verifier threw: MSG` with `:verify-road/threw`
(`arbace.mlir.verify-road/threw?`), never a refusal and never counted beside them. Where it is met it fails the check: mliri's
row `FILE :verifier-threw "the verifier threw: ..."` (files.tsv's status `verifier-threw`), which no class of the divergences
holds (`class-of` gives it none); mlirflat's run a `THROW` of the census (`lowered`'s `:throw`), not a refusal; the translation's
`translate-chunk` and mlir-runner's `prepare` throw it.

A stated difference: mlir-opt verifies again after each pass (MlirOptMain.cpp:586, `verifyPasses`); the roads' own passes (mliri's
math passes, `arbace.mlir.math-approx` and `math-expand`) are not verified after by default. `REPR_MLIR_VERIFY_PASSES=1` verifies
their result too (a pass of ours that makes a wrong module is worth finding), its refusal `after the math passes: MSG`.

Its cost is the read's: div-f32.mlir (34,892 bytes) reads in 311 ms and verifies in 334 ms; sparse_binary.mlir 74 ms and 242 ms
(best of three, stage 0, 4 threads). Of that, a section that defines no alias (no `#name = ...` or `!name = ...`, its forms no
`attr-alias-def` or `type-alias-def`) is no longer walked whole for an alias by each port run through `with-ods-verify`
(`arbace.repr.mlir.ops.common/written-through-alias?`): func.func's walk of its whole body was 117 ms of complex/mul-f32.mlir's
verification. Best of five, before and after (a073's note, mlir-verify-road-1224): complex/mul-f32.mlir 340 and 261 ms,
arith-int/scalar-i33.mlir 398 and 293 ms, sparse_binary.mlir 249 and 246 ms, the diagnostics the same; `diag check --verify`
over the 574 tier sections that define an alias, where the walk stays: expects 112 pass, 0 fail, 33 left; valid 429 pass, 0 fail. Its mutant (the walk always skipped) fails 69 of them (expects 37, valid 32).

The fixtures: `test/mlir/verify-road/`, 51 modules of Arbace's own (38 on func, scf, memref, arith and vector; 13 on the llvm
dialect), each wrong in one way mlir-opt refuses but one (`30-private-decl`, valid), each with mlir-opt's verdict on its second
line, **by reading its source** at llvmorg-23.1.5 (there is no mlir-opt at the pin here): `error L:C: MSG (SOURCE:LINE)`.
`diag test` runs them through the four roads' own entries (`test/mlir/verify_road_check.ae`): each refused before its lowering
with mlir-opt's message at its place (mlirflat's reason holds the message alone), the valid one refused by none; the controls:
every road off (no road refuses the modules the verifier alone refuses), each road off alone (that road refuses none, the
others each), `REPR_MLIR_VERIFY_PASSES` (a wrong module as a pass's result refused only with the option), the verifier threw (with `verify-forms` made to throw on the first module, each road's own class as above, no refusal). The llvm dialect's
branches came with it: BranchOpInterface's successor operands (ControlFlowInterfaces.cpp, `detail::verifyBranchSuccessorOperands`)
for llvm.br, cond_br, switch, invoke and indirectbr (LLVMOps.td:730-732, 1106-1107, 1126-1129, 1216-1219, 1885-1886).

Measured once (mlir-verify-road-1224, `read-verified` over the three corpora and translate's sections): eval's 296 files, 288
verified and 8 refused; runner's 18, synth's 566 and translate's 715 sections all verified. The eight: Vector/CPU/X86/AMX's
seven, refused as mlir-opt refuses them (their tiles vectors where X86.td's AnyAMXTile requires `!x86.amx.tile`, under
`qualified(type($res))`: the ODS type constraint; eval's class `:pin-rejects`, n/a since 633-N11 (d)), and our own
`test/mlir/mliri-own/mask.mlir`, whose vector.mask passed a passthru to a vector.gather (MaskOp::verify, VectorOps.cpp:7983-7985:
gather keeps MaskableOpInterface's `supportsPassthru` default, false), corrected (no passthru: the masked-off lanes zero, as
LowerVectorMask.cpp's MaskedGatherOpPattern lowers it). So was test/core/kernel/mlir-flat/casts.mlir, whose linalg.fill took an
i32 into an i64 memref (LinalgInterfaces.cpp:1146-1149, 1166: a fill's value is of the output's element type): mlir-opt refuses
the old text.

## Measured (2026-12-08, on the tools' host through the guard, 4 threads; rows in `test/mlir/diag-results.edn`)

The core tier (`test/mlir/corpus-tier.tsv`): `expects`, its 2,723 sections with an expected-* line; `valid`, its 4,707 sections
of kinds pass, parse-print and execution with none.

| | before the merge (`e7886448b`: `mlir2-1208` 031e7afc4 with D through 4d9ed0850) | with D, E1, E2 and F merged (`mlir2-1208` 235bb4fa0; recorded at `c2747c400`, the plain run at `4a90dcd30`) |
|---|---|---|
| expects: pass / fail / custom / left | 460 / 1,098 / 813 / 352 | 604 / 1,300 / 314 / 505 |
| the reader's error: sections; its first error matched at its line with its text | 270; 252 (248 pass whole) | 412; 396 |
| the verifier's diagnostics: sections (resolution, verification, container); all matched | 482 (25, 455, 2); 212 | 535 (31, 502, 2); 231 |
| no diagnostic where some is expected (the ports' and K's checks) | 1,158 | 1,462 |
| the sections whose expected diagnostics all are structural; pass | 149; 146 | 169; 166 |
| valid: pass (no diagnostic) / fail / custom | 2,094 / 0 / 2,613 | 3,910 / 0 / 797 |
| wall, peak RSS (both corpora, one process) | 276 s, 1.51 GB | 335-419 s, 1.76-1.91 GB (four runs) |

The three structural sections that do not pass are the reader's to give (class `:structural-in-reader`). The classes of the
recorded run: 1,111 custom-not-ported, 505 left-to-passes, 790 not-ported, 268 ods-invariants, 199 op-verifier, 38
reader-diverges, 3 structural-in-reader, 2 verifier-self-test. `bin/repr-mlir diag test`: 52 cases (diag's 18 with MLIR's own
tests of the handler, verify's 33 and its control), 3.5 s, peak 1.0 GB.

### At M2 (queue 633): K's ODS half, on `mlir2-1208` c561349be (merged at `0838e3140`)

The same corpora on the merged tree (the reader reads far more: 29 expects and 23 valid sections custom, against 314 and 797),
without the ODS half (`--no-ods`, at `37106678e`) and with it (recorded at `eaea40a5b`, the plain run at `9a433b15d`):

| | without the ODS half (`--no-ods`) | with it (`vo/verify-op` and the parse-time checks) |
|---|---|---|
| expects: pass / fail / refused / custom / left | 630 / 1,348 / 0 / 29 / 716 | 845 / 1,012 / 141 / 29 / 696 |
| the reader's error: sections; its first error matched at its line with its text | 434; 417 | 434; 417 |
| the verifier's diagnostics: sections (resolution, verification, container); all matched | 560 (31, 527, 2); 246 | 732 (72, 658, 2); 461 |
| no diagnostic where some is expected | 1,700 | 1,528 |
| the sections whose expected diagnostics all are structural; pass | 183; 180 | 183; 180 |
| valid: pass / fail / custom (pass with a refusal) | 4,683 / 1 / 23 | 4,684 / 0 / 23 (508) |
| wall, peak RSS (both corpora, one process, the host shared) | 661 s, 2.08 GB | 566 s, 2.15 GB (record); 344 s, 2.07 GB (plain: ok, the 9 controls failing) |

The one valid failure without the ODS half, `Dialect/Bufferization/ops.mlir#0` (`requires the same shape`), was the `Same*`
traits' blindness to ShapedTypeInterface's dialect types (`!test.test_memref<[42], f32>`), fixed at `eaea40a5b` before the
recorded run; with the ODS half, valid has no failure: 0 false positives over 4,684 sections read and verified (K measured 0
over 6,187 with its own driver). The ODS half's 72 resolution diagnostics are its parse-time checks (resolution 31 → 72).

The 268 sections of class `:ods-invariants` in the record at 235bb4fa0 (`4a90dcd30`), judged now: 196 pass, 25 `:refused`
(K's `:out-of-tier`), 12 `:ods-invariants`, and 35 in the classes of C++ verifiers (22 `:not-ported`, 13 `:op-verifier`: their
expected message is an op's, an interface's or a type's verifier written with ODS's words, which the old class's wider pattern
took for ODS's, e.g. `'arith.constant' op integer return type must be signless`, `elements literal must be a shaped type`).
The 12 left: `Dialect/Bufferization/invalid.mlir#18`-`#23` (Bufferization_TensorAndBufferMatch's predicate calls
`typesMatchAfterBufferization`, whose `verifyCompatibleBufferType` emits `shapes do not match` or `element types do not match`
before the trait's message, BufferizationDialect.cpp:42-60: K's evaluator gives the trait's alone), `Dialect/Vector/invalid.mlir#174`,
`#175` (the right text one line up: verifyInherentAttrs reports at the attr-dict, 633-K9, D's), `IR/test-verifiers-type.mlir#6`,
`#9`, `#12` (a type's generated verifier, F's) and `Dialect/Linalg/invalid.mlir#24` (IndexingMapOpInterface.cpp:39, an
interface's verifier with ODS's words).

The 141 `:refused` sections: 140 with K's `:out-of-tier` (the refusing dialects nvvm 55, test 28, transform 25, gpu 16, xevm
12, rocdl 4) and 1 `:structural`. The classes of the recorded run: 761 not-ported, 696 left-to-passes, 178 op-verifier, 141
ods-refused, 52 custom-not-ported, 49 reader-diverges, 12 ods-invariants, 7 format-type-parse, 3 structural-in-reader, 2
verifier-self-test. `format-type-parse` (7, new): MLIR's parse rejects the op's type (`invalid kind of type specified`, a
format's typed type directive, OpImplementation.h:1315), the reader reads it and the ODS half then reports the operand's
constraint (`Target/LLVMIR/llvmir-invalid.mlir#22`, `#24`, `#25`, `#26`, `#31`, `Dialect/Tensor/invalid.mlir#50`,
`Dialect/Vector/invalid.mlir#18`): D's. `bin/repr-mlir diag test`: 64 cases, with the verify controls `control-swap` and
`control-shadow` (the name-shadowing case without the parsers' table gives MLIR's `region entry argument '%0' is already in use`).

K's check, `bin/repr-mlir verify-ods check`, on the merged tree with diag's matcher (re-recorded on `0838e3140`, committed at `37106678e`; 125 s, 1.46 GB):
A 236 match, 67 refused, 15 unread, 2 wrong-line; false positives 0; its controls failing. Against the head's record (made at
1d5cab16d) it moved by `IR/diagnostic-handler-verify-regex.mlir#0`, `#1` (C/none → N/clean: their `-re` regexes are malformed,
computeExpectedDiags reports them and expects nothing, as diag does) and one valid section B/unread → B/clean (the reader's
change since 1d5cab16d: E1c and N3 were merged after that record, and no reader file of this branch differs from the head).

### At M2 after D3: on `mlir2-1208` 6d621e8ff (merged at `0c5abfc0a`)

D3 (with Q, P and L3) gave the reader mlir-opt's options and K9's positions; the check takes them (`9c6670640`): it binds
`builtin/*allow-unregistered-dialect*` as the section's RUN line implies, emits a reader error's `:mlir/more` (MLIR's second
errors) and E1's `:mlir/also` after it (`Dialect/LLVMIR/invalid.mlir#33`, `#35`), and runs K's three parse-time checks through
`g/op-parsed-hook` (DECISION 633-M10); a line two sections share gives its directives to the section they are written in
(633-M11: `IR/invalid-builtin-attributes.mlir#69` had `#68`'s `@+1` directive, the split `"J// -----` inside line 532); a
dotless op name has no dialect (`StringAttr::getReferencedDialect`, MLIRContext.cpp:1170: `IR/parser.mlir#0`'s `"index"()`,
the valid corpus's one failure once D3 read it, fixed at `32f2731de`); verifyInherentAttrs at the dictionary only for an
attribute written in it (633-M12, `3cec56d3d`). Without the ODS half (`--no-ods`, at `3cb1dbbb9`, before the dotless fix) and
with it (recorded at `e665bcb93`, the plain run on it):

| | without the ODS half (`--no-ods`) | with it |
|---|---|---|
| expects: pass / fail / refused / custom / left | 693 / 1,296 / 0 / 23 / 711 | 914 / 949 / 141 / 23 / 696 |
| the reader's error: sections; its first error matched at its line with its text | 454; 450 | 450; 450 |
| the verifier's diagnostics: sections (resolution, verification, container); all matched | 557 (31, 524, 2); 246 | 724 (73, 649, 2); 467 |
| no diagnostic where some is expected | 1,689 | 1,526 |
| the sections whose expected diagnostics all are structural; pass | 183; 183 | 183; 183 |
| valid: pass / fail / custom (pass with a refusal) | 4,697 / 1 / 9 | 4,698 / 0 / 9 (513) |
| wall, peak RSS (both corpora, one process, the host shared) | 307 s, 2.17 GB | 476 s, 2.18 GB (record); 513 s, 2.16 GB (plain: ok, the 9 controls failing) |

Against the record at c561349be (845 pass): 69 more expects sections pass (47 of `:reader-diverges`, 14 of `:not-ported`, 6
`:custom`, 2 of `:ods-invariants`: `Dialect/Vector/invalid.mlir#174`, `#175`, the attr-dict's place) and 14 more valid sections
(`:custom` before); none passes less. Valid has no failure: 0 false positives over 4,698 sections read and verified. The classes
of the recorded run: 756 not-ported, 696 left-to-passes, 178 op-verifier, 141 ods-refused, 32 custom-not-ported, 10
ods-invariants, 3 reader-diverges, 2 verifier-self-test; `:structural-in-reader` and `:format-type-parse` are removed, empty
since D3 (`IR/invalid.mlir#26`, `IR/invalid-unregistered.mlir#1`, `#2`; the format's typed type parse). The 268 sections of the
old `:ods-invariants`: 198 pass, 25 `:refused`, 22 `:not-ported`, 13 `:op-verifier`, 10 `:ods-invariants`
(`Dialect/Bufferization/invalid.mlir#18`-`#23`, `Dialect/Linalg/invalid.mlir#24`, `IR/test-verifiers-type.mlir#6`, `#9`,
`#12`). D3's own scratch measure of this check with these options (its patch, a hook that throws) gave 714 pass, 19
`:reader-diverges`, 237 `:ods-invariants`; here 693, 7 and 235 without the verifier's ODS half, 914, 3 and 10 with it.
`bin/repr-mlir diag test`: 69 cases (the shared line's, the dotless op name's two, the dictionary's place's).

On `mlir2-1208` 5ef230404 (E1d and N5, merged at `004a3a4db`; recorded at `5a92e9d98`, the plain run on it): expects 923 pass
(10 with an op the ODS half refused), 949 fail, 135 refused, 23 custom, 693 left; valid 4,698 pass, 0 fail, 9 custom (513); 410 s,
2.28 GB (record); 380 s, 2.25 GB (plain: ok, the 9 controls failing). Nine sections more pass, none less: `Dialect/LLVMIR/invalid.mlir#89`, `#90`, `#92`-`#95` (`:refused`
before: E1d's `nvvm.mma.sync` verifier gives MLIR's message, K's predicates still refused out of tier),
`Target/LLVMIR/nvvmir-invalid.mlir#79`, `Target/LLVMIR/openmp-llvm-invalid.mlir#5`, `#6` (`:left` before: E1d's verifiers).
The classes: 756 not-ported, 693 left-to-passes, 178 op-verifier, 135 ods-refused, 32 custom-not-ported, 10 ods-invariants, 3
reader-diverges, 2 verifier-self-test; the 268 as above. K's check re-recorded there at `4099f4c6d` (B2/clean 711 → 713, B2/unread
12 → 10; A unchanged, 0 false positives), and the preds cases (the pool follows read-results.edn's re-record at E1d: 150 leaves
take other values, none names an undefined alias; `preds test` at its record).

On `mlir2-1208` ec0f2933c (D4, the format engine's last refusals, merged at `aa8eecd84`; recorded at `f2eb33647`, the plain run on
it): expects 928 pass (10 with an op the ODS half refused), 949 fail, 144 refused, 9 custom, 693 left; the structural sections
185, all pass; valid 4,703 pass, 0 fail, 4 custom (514); 341 s, 2.21 GB (record); 462 s, 2.16 GB (plain: ok, the 9 controls failing). D4 reads 19 more sections: 10 pass
(`IR/token-type.mlir#3`, `#5`, `#6`, `#10`, `#11`, `Dialect/Affine/affine-loop-invariant-code-motion.mlir#28`,
`Dialect/Affine/scalrep.mlir#0`, `Dialect/LLVMIR/canonicalize.mlir#35`, `Dialect/LLVMIR/roundtrip.mlir#0`,
`Dialect/MemRef/ops.mlir#0`), 9 are `:refused` (`IR/test-op-property-predicates.mlir#2`-`#10`: K's predicates of
`test.op_with_property_predicates`, out of tier). The token sections needed the traits OpDefinitionsGen derives from a statically
token operand or result (OpDefinitionsGen.cpp:4167-4178, TokenConsumerTrait and TokenProducerTrait; not in the ODS table's
traits), now in the verifier's trait lookup (`24c368d69`; `IR/token-type.mlir#5` was a structural section failing). D4
also gives K's `verify-inherent-attrs` the attr-dict's place for a declarative op (K's check: no wrong-line, A 239 match, re-recorded
at `630fa8294`); the check keeps 633-M12 for an attribute written in a structured op's first dictionary. The preds cases do not
move there, and `preds test` holds. The classes: 756 not-ported, 693 left-to-passes, 178 op-verifier, 144 ods-refused, 13
custom-not-ported, 10 ods-invariants, 3 reader-diverges, 2 verifier-self-test; the 268 as above.

### At M2 with E1e's hand verifiers: on `mlir2-1208` 94eed29a9 (E1e and Q2, merged at `d1530cb47`)

E1e ports the 160 core ops' `verify()`, `verifyRegions()` and `verifySymbolUses()` (`:verify`, `:verify-regions`,
`:verify-symbol-uses` registrations); the verifier runs them in MLIR's places (DECISION 633-M13, `1081c4d90`). Recorded at `f5bcb2586`,
the plain run on it:

| | before (D4's merge, `f2eb33647`) | with E1e's verifiers |
|---|---|---|
| expects: pass / fail / refused / custom / left | 928 / 949 / 144 / 9 / 693 | 1,743 / 150 / 144 / 9 / 677 |
| the verifier's diagnostics: sections (resolution, verification, container); all matched | 738 (74, 662, 2); 481 | 1,370 (74, 1,294, 2); 1,296 |
| no diagnostic where some is expected | 1,526 | 894 |
| the sections whose expected diagnostics all are structural; pass | 185; 185 | 185; 185 |
| valid: pass / fail / custom (pass with a refusal) | 4,703 / 0 / 4 (514) | 4,703 / 0 / 4 (514) |
| wall, peak RSS (both corpora, one process, the host shared) | 341 s, 2.21 GB | 427 s, 2.54 GB (record); 419 s, 2.48 GB (plain: ok, the 9 controls failing) |

815 expects sections pass that did not (626 of `:not-ported`, 172 of `:op-verifier`, 15 `:left`, 1 `:ods-invariants`, 1
`:refused`); none passes less, and valid has no failure: 0 false positives over 4,703 sections. The classes: 677 left-to-passes,
144 ods-refused, 132 not-ported, 13 custom-not-ported, 9 ods-invariants, 4 op-verifier, 3 reader-diverges, 2 verifier-self-test.
The 268: 227 pass, 25 `:refused`, 9 `:ods-invariants`, 7 `:not-ported`. The four `:op-verifier`: `Dialect/Func/invalid.mlir#2`
and `IR/diagnostic-handler-verify-regex.mlir#2` (FuncOp::verifyRegions emits at the return, `returnOp->emitOpError`,
FuncOps.cpp:304; a port returns its message alone, so the verifier gives it at the func: the port's API needs the op it
emits at), `Dialect/Vector/invalid.mlir#24`, `#25` (`failed to infer returned types`, InferTypeOpInterface's verification).
The 132 `:not-ported`: 83 with no diagnostic (37 of `IR/invalid-builtin-attributes.mlir`, 12 of
`IR/invalid-builtin-types.mlir`: the builtin attributes' and types' verifiers, F's), 49 another diagnostic first. K's check holds
its record there; the preds cases re-recorded (`b2b6d21a5`: 12 leaves, the read re-record at E1e).

K's check on the merged tree (re-recorded at `3cb1dbbb9`; 88 s, 1.57 GB): A 236 match, 67 refused, 15 unread, 2 wrong-line;
false positives 0; its control failing; against the head's record the move of `37106678e` again (C/none 1,441 → 1,439, N/clean
58 → 60: `IR/diagnostic-handler-verify-regex.mlir#0`, `#1` under diag's matcher). K's preds picker (`find-cases`) takes a value
only when its text reads alone to the same answer (an alias its section defines is not in the text: the
DIGlobalVariableExpressionAttr positive named `#di_compile_unit`); `test/mlir/preds-cases.edn` re-recorded at `fcb95feba` (257
of 264 leaves take other values, the read level's passing sections far more than at the old record; no text names an alias it
does not define), `bin/repr-mlir preds test` at its record byte for byte (59 s, 2.63 GB and 5 s).

The negative controls (`test/mlir/controls-diag.edn`, each subject passing first, each control failing):
- `swap-no-terminator`, `swap-dominance`, `swap-dominance-graph`, `swap-valid-invalid`: a section's expected-* lines judged
  against another section's emitted diagnostics;
- `drop-terminator`: `Dialect/Arith/canonicalize.mlir#0` with its first block's terminator removed gives `block with no
  terminator, has %0 = "arith.select"(...)`;
- `use-before-def`, `use-before-def-2`: `Dialect/Arith/canonicalize.mlir#0` and `#5` with a use moved before its definition give
  `operand #0 does not dominate this use`;
- `structural-rule`, `structural-rule-2`: `IR/invalid.mlir#38` (`redefinition of symbol named 'redef'`) and `IR/invalid.mlir#7`
  (`entry block of region may not have predecessors`), passing structural sections, judged with their diagnostics dropped:
  the check's structural rule must report them (until M2 their subjects were `IR/invalid.mlir#26` and
  `IR/invalid-unregistered.mlir#1`, failing sections a `:structural` class excused; D3 made them pass);
- `bin/repr-mlir diag test`'s `verify control-swap` (one case's diagnostics as another's) and diag's own.


### At M3 (queue 633): the ODS half beyond the core tier, on `mlir2-1208` e3bde2a86

M3 takes K's refusals (633-M16): the predicate table maps gpu, nvvm, rocdl, xevm, transform and test (doc/mlir/PREDS.md §8),
the ODS half converts every property by its interface type, a predicate helper's own errors come before its trait's (633-M14,
Bufferization/invalid.mlir#18-#23), and `run-port` takes E1f's result maps (633-M15). Recorded on `mlir2-M-verify` over
e3bde2a86 (762 s, 2.45 GiB, the host shared with other tracks; the plain run on it ok, the 9 controls failing, 899 s, 2.47
GiB); before: the record at e3bde2a86 (M2's final):

| | before (e3bde2a86's record) | M3 |
|---|---|---|
| expects: pass / fail / refused / custom / left | 1,743 / 150 / 144 / 9 / 677 | 1,819 / 245 / 3 / 3 / 653 |
| valid: pass / fail / custom (pass with a refusal) | 4,703 / 0 / 4 | 4,704 / 0 / 3 (19) |
| classes | 677 left-to-passes, 144 ods-refused, 132 not-ported, 13 custom-not-ported, 9 ods-invariants, 4 op-verifier, 3 reader-diverges, 2 verifier-self-test | 653 left-to-passes, 195 not-ported, 42 op-verifier, 6 custom-not-ported, 3 ods-refused, 3 ods-invariants, 3 reader-diverges, 2 verifier-self-test |

The moves, section by section:
- the 144 `:ods-refused`: 41 pass (Dialect/LLVMIR/invalid.mlir#143, #220, #243, rocdl-cache-policy-invalid.mlir#0-#2, the
  nvvm, gpu, xevm and transform tests' ODS messages), 62 `:not-ported` and 38 `:op-verifier` (the op's ODS check passes and
  its C++ verifier, not ported, is what the test expects: NVVM's `is not supported on sm_NN` target checks, wmma's and
  tcgen05's verifiers, the transform match ops', ConvertF32x4ToF8x4's rounding checks; six nvvm.shfl.sync sections reach the
  later `block with no terminator`, the deferral of 633-M7, as MLIR checks a block's terminator on exit, Verifier.cpp:252-266),
  3 left (IR/test-successor-verifier.mlir#2, #3: test.fallthrough_br's successor predicates, refused `:parse`;
  Target/LLVMIR/arm-sme-invalid.mlir#2: arm_sme outside the table);
- 28 `:left` sections pass: translation and pass tests whose expected errors are the verifier's (Target/LLVMIR/nvvm's
  `*_invalid.mlir`, Dialect/MemRef/transform-ops.mlir#4); one goes to `:not-ported` (Target/LLVMIR/nvvm/convert_fp8x2_invalid.mlir#0,
  ConvertBF16x2ToF8x2Op::verify's rounding check);
- the 6 `:ods-invariants` of Bufferization/invalid.mlir#18-#23 pass (633-M14); the 3 left are the test dialect's types'
  generated verifiers (IR/test-verifiers-type.mlir#6, #9, #12, F's);
- 8 moves are the tree's, not M3's: e3bde2a86 reads the transform test ops (Linalg/transform-op-match.mlir#0-#2, #4,
  transform-op-tile.mlir#2 to `:left`, match-ops-invalid.mlir#2 to `:not-ported`, transform-tile-and-fuse.mlir#1 passes) and
  P2's printer gives IR/invalid-custom-print-parse.mlir#5 MLIR's message (passes).
None passes less, and valid has no failure: 0 false positives over 4,707 sections. Func/invalid.mlir#25 and #26 give
FuncOp::verifyRegions's message at the func instead of the terminator (the test dialect's terminator passes its ODS check
now): E1f's ports giving `:at` (633-M15) place them. The unit cases (`bin/repr-mlir diag test`, 78 of 78) add
`ods-helper-errors`, `ods-property-optional` (an OptionalProp's `-1` sign-extended fails `>= 0`, as MLIR's),
`ods-property-enum-attr-form` (an EnumPropWithAttrForm property in its attribute form, no refusal; it fails, as it must,
with the enums left out of the conversion) and `port-result-map`; `ods-after-refusal` takes an arm_neon op for its out-of-tier refusal (its rocdl op gives MLIR's error now).

K's check (re-recorded; plain run byte for byte): A 309 match, 6 refused, 5 unread; B and B2 0 false positives; the seven
controls fail (doc/mlir/VERIFY-ODS.md §3, M3). `preds cases` and `preds test` re-recorded (PREDS.md §8: 626 leaves, 617 with
both values).

**On mlir2-1208 89a108b3f merged** (53c87e7d9, D5's reads, then the coordinator's OK'd head with L6; `mlir2-M-verify`
after `62aa38d95`). Recorded (652 s, 2.43 GiB): expects 1,821 pass, 245 fail, 3 refused, 0 custom, 654 left; valid 4,707
pass, 0 fail, 0 custom (19 pass with an op the ODS half refused); the plain run ok, the 9 controls failing (602 s, 2.47 GiB); the classes 654 left-to-passes, 195 not-ported, 42
op-verifier, 3 reader-diverges, 3 ods-refused, 3 ods-invariants, 2 verifier-self-test. Against M3 on e3bde2a86 the moves are
the merged reader's: the 6 `:custom-not-ported` sections read now, 5 pass (Linalg/transform-ops-invalid.mlir#14,
transform-tile-and-fuse-pack-unpack.mlir#2, Vector/invalid.mlir#234, IR/enum-attr-roundtrip.mlir#0, IR/properties.mlir#0) and
1 is `:left` (Linalg/scalable-pack-consumer-fusion.mlir#3); valid's 3 custom pass. Vector/invalid.mlir#234 passes by 633-M17
(before it, a first record on the merge gave the use's type mismatch first, `:ods-invariants`); IR/enum-attr-roundtrip.mlir#0
passes without a refusal by EnumPropWithAttrForm's attribute form (VERIFY-ODS.md §3). The unit cases 79 of 79 (`format-types-before-operands` added);
roundtrip ok on the merge of 53c87e7d9 (core 8,886, conversion 782 of 785, samples 10; 239 s, 2.32 GiB; L6 changes only the
bytecode's files and the oracle's).

### At M4 (queue 633): the C++ verifiers the table reaches, five dialects more, on `mlir2-1208` c80d119b1

M4 ports the C++ verifiers M3's table reached (633-M18: NVVMDialect.cpp's sm_NN target checks, wmma, tcgen05, shfl.sync,
pmevent, the converts and the rest of its ops' `verify()`, XeVMDialect.cpp's, the transform match ops' and four of
LinalgTransformOps.cpp's, GPUModuleOp::verify with NVVMTargetAttr::verifyTarget), the dialects' verifyOperationAttribute at
verifyOnEntrance (633-M19, 633-M23: NVVM, ROCDL, Bufferization), the properties' conversion and test_dyn's op (633-M23),
the table to arm_sme, arm_neon, shard, acc and omp (633-M21) and the successor predicates (633-M22). Recorded on
`mlir2-M-verify` at the merge of c80d119b1 (`4a7194a5a`, M4's commits before it; 420 s, 2.47 GiB, the host shared with other
tracks); before: the record at 92848aa8b (M3's, merged):

| | before (92848aa8b's record) | M4 |
|---|---|---|
| expects: pass / fail / refused / custom / left | 1,933 / 133 / 3 / 0 / 654 | 2,244 / 21 / 0 / 0 / 458 |
| valid: pass / fail | 4,707 / 0 | 4,707 / 0 (7 with an ODS refusal: ops outside the table) |
| classes | 654 left-to-passes, 93 not-ported, 37 op-verifier, 3 ods-refused, 2 verifier-self-test, 1 reader-diverges | 458 left-to-passes, 18 not-ported, 2 verifier-self-test, 1 reader-diverges |

The moves, section by section (311 to pass, none from pass):
- 196 `:left` pass: translation and pass tests whose expected errors are the ports' (Target/LLVMIR/nvvm's `*_invalid.mlir`,
  arm-sme-invalid.mlir#0, #1, #3, the xevm and transform tests);
- 75 `:not-ported` pass: NVVM's target checks and ops (Dialect/LLVMIR/invalid.mlir, nvvm/*), the transform match ops',
  Bufferization/invalid.mlir#5 and #17 (633-M23), the nine shfl.sync and pmevent sections 633-M7 deferred (633-M20);
- the 37 `:op-verifier` pass (wmma, tcgen05, the converts' rounding checks, the match ops);
- the 3 `:ods-refused` pass: IR/test-successor-verifier.mlir#2, #3 (633-M22), arm-sme-invalid.mlir#2 (633-M21);
- IR/invalid-properties.mlir#1-#5 and IR/dynamic.mlir#16, E1's argued to M, pass (633-M23).
The 21 left failing: 18 `:not-ported` (LLVMIR/invalid.mlir#116's data layout and tbaa-invalid.mlir#2: E1's hooks;
MemRef/invalid.mlir#16, memref.transpose's verifier; invalid-file-metadata.mlir#6-#10, the reader's resources; invalid-func-op.mlir
#8, #9, the test dialect's attribute hook; test-branch-types-compatible.mlir#1, #3, #4, RegionBranchOpInterface's type checks;
test-verification-order.mlir#1-#3, remarks; traits.mlir#76, #78, the type and attribute traits: most are E1g's, not merged
yet), 2 `:verifier-self-test`, 1 `:reader-diverges` (Linalg/invalid.mlir#181's warning). Valid has no failure: 0 false
positives over 4,707 sections. The unit cases (`bin/repr-mlir diag test`, 89 of 89) add the hooks' and the conversion's
(`dialect-attribute-bufferization-*`, `properties-conversion-*`, each with a case that must give none). ops-test's three new groups (`test/mlir/ops-e1e/nvvm.edn`,
`xevm.edn`, `transform.edn`: the pinned tests' sections whose first failure is the port's, 231 checks) each with `:verify`
controls (a valid section against an invalid one's message, a section against another op's) and `:mute-verify` controls
(the op's port removed: nvvm shfl.sync, wmma.mma, convert.f32x4.to.f8x4, pmevent; xevm blockload, blockstore2d, truncf;
transform match.structured, match.structured.dim, structured.interchange, structured.pad), 17 in all, every one differing as
it must.

K's check (re-recorded; doc/mlir/VERIFY-ODS.md §3, M4): A 316 match, 4 unread; B and B2 0 false positives; C 11 matched (the
five invalid-properties sections), 1,866 none, 523 unread (nvvm-target-invalid.mlir#1 now unread: its read fails with
NVVMTargetAttr::verify's message, as mlir-opt's parse does); the controls fail as they must. `preds cases` and `preds test`
re-recorded (PREDS.md §9).

### At M5 (queue 633): the dialect hooks on E1g's registry, E1's three calls, on `mlir2-1208` 9b3c69451

M5 moves NVVM's, ROCDL's and Bufferization's verifyOperationAttribute onto E1g's registry and makes E1's three calls
(633-M24). Recorded on `mlir2-M-verify` at the merge of 9b3c69451 (`89154bcb9`, M5's commits after it; 449 s, 2.48 GiB);
before: 9b3c69451's own record (mlir2-1208 with E1g, without M4):

| | before (9b3c69451's record) | M4 and M5 |
|---|---|---|
| expects: pass / fail / refused / custom / left | 1,947 / 119 / 3 / 0 / 654 | 2,263 / 2 / 0 / 0 / 458 |
| valid: pass / fail | 4,707 / 0 | 4,707 / 0 (7 with an ODS refusal: ops outside the table) |
| classes | 654 left-to-passes, 79 not-ported, 37 op-verifier, 3 ods-refused, 2 verifier-self-test, 1 reader-diverges | 458 left-to-passes, 2 verifier-self-test |

The moves (316 to pass, none from pass): 196 `:left`, the 79 `:not-ported`, the 37 `:op-verifier` and the 3 `:ods-refused`
are M4's (above) with E1g's ports beside them (E1g's merge had taken tbaa, the reader's resources, the test dialect's
attribute hook, RegionBranchOpInterface's type checks, the traits and MemRef/invalid.mlir#16 from M4's 18); M5's own: IR/test-verification-order.mlir#1-#3 (the test
dialect's remarks through `port-remarks-at`), Dialect/LLVMIR/invalid.mlir#116 (LLVM's data layout hook through
`asm/verify-op-attributes` in M's verifier) and Dialect/Linalg/invalid.mlir#181, the one `:reader-diverges` (the linalg
builder's warning at an unknown place, `asm/*reader-warnings*`); IR/test-verifiers-op.mlir#0 and test-verification-order.mlir#0
still pass (their remarks are not a valid section's failure). Left: the two `:verifier-self-test` sections
(IR/diagnostic-handler-verify-regex.mlir#0, #1: the -verify-diagnostics handler's own errors) and the 458 `:left`, ML7's.
Valid has no failure: 0 false positives over 4,707 sections. The unit cases 89 of 89, the controls failing as they must.

The three hooks have a group of their own, `test/mlir/ops-e1e/dialect-attrs.edn` (ops-test): the ten pinned sections whose
expected error is one of theirs (Dialect/LLVMIR/nvvm.mlir#1 and rocdl.mlir#21, the kernel attribute off llvm.func;
Dialect/Bufferization/invalid.mlir#5 and #17; Target/LLVMIR/nvvmir-invalid.mlir#0-#5), two valid ones that use the
attributes as they must (Target/LLVMIR/nvvmir.mlir#1; dealloc-memoryeffect-interface.mlir#6, `bufferization.manual_deallocation`
on allocating and freeing ops), each judged whole by asm/verify-failure, and seven controls: each dialect's hook taken off
the registry (E1g's `:mute-op-attr`) on a section only it catches, and three cross judgments; 19 of 19. Its valid case found a
false positive of M4's Bufferization hook: `alloc-or-free-effect?` matched `MemAlloc`/`MemFree` and not `MemAllocAt`/`MemFreeAt`
(SideEffectInterfaces.td:57, 67; memref.dealloc's operand is `MemFreeAt<0, FullEffect>`), so `manual_deallocation` on
memref.dealloc failed; fixed. No row of the diag record moves with the fix (the 388 sections that touch the three hooks'
attributes run again, `--only`, verdicts the record's); the full run above is before it.

The other checks at M5: `verify-ods check` against 9b3c69451's record moves by M4's sections alone (A 316 match, 0 refused;
B 5,483 clean, 11 with refusals; B2 1,045, 3; C 11 matched, 1,860 none, 0 none with refusals, 1 unexpected, 529 unread:
C's one more unread Dialect/LLVMIR/nvvm-target-invalid.mlir#1, its five more matched IR/invalid-properties.mlir#1-#5; 0 false
positives, the seven controls failing; 96 s, 1.69 GiB), re-recorded; `preds check`, `preds cases` and `preds test` the
records' byte for byte, not re-recorded. The roundtrip (`bin/repr-mlir roundtrip`): one row moves,
Dialect/LLVMIR/nvvm-target-invalid.mlir#1, core tier `:pass` to `:expects-errors` (NVVMTargetAttr::verify at the read,
M4), the coordinator's to re-record in `read-results.edn`; core tier 8,807 pass, 2 empty-entry-block, 534 expects-errors.

At the merge of mlir2-1208 3280daa76 (E1i; `c98845904`, clean), with E1e's copy of NVVM's checks removed from llvm.func's port
and E1's control `llvm-mute-func-nvvm` on the registry (633-M24): `diag check --record --verify expects valid` the same rows
(expects 2,263 / 2 / 0 / 0 / 458, valid 4,707 / 0; 603 s, 2.46 GiB), `diag test` 89 of 89, `verify-ods check` the record's
byte for byte, `ops-test` 0 failing (1,678 checks, the 311 controls as they must, `dialect-attrs` and `llvm-mute-func-nvvm`
among them), the roundtrip moving Dialect/LLVMIR/nvvm-target-invalid.mlir#1 alone.

### At M6 (queue 633): the handler's own output, on `mlir2-1208` 64fe35cc6

The two `:verifier-self-test` sections, IR/diagnostic-handler-verify-regex.mlir#0 and #1, are MLIR's test of
`-verify-diagnostics` itself: their `-re` directives are malformed on purpose, and the file's run, `not mlir-opt
-allow-unregistered-dialect %s -split-input-file -verify-diagnostics 2>&1 | FileCheck %s`, checks the handler's errors with
FileCheck. The handler's messages were ported since ML6 (computeRegex's `found start of regex with no end '}}'` and `invalid
regex: ` with llvm::Regex's error text through arbace.filecheck.regex, printed through SourceMgr::PrintMessage's port with
the directive's range; `expected K "TEXT" was not produced`, `unexpected K: MSG`), and `diag test` judged the whole file by its
CHECK lines; the check judged its sections by their expected-* lines alone, so they failed by design. M6 judges such a section
as its run does (633-M25): the handler must fail, and FileCheck, the section's check lines as the check file, must pass over
what the handler printed for the section. Recorded on `mlir2-M-verify` at 64fe35cc6 (09:47:20Z-09:57:18Z, 586 s):

| | before (64fe35cc6's record) | M6 |
|---|---|---|
| expects: pass / fail / refused / custom / left | 2,263 / 2 / 0 / 0 / 458 | 2,265 / 0 / 0 / 0 / 458 |
| valid: pass / fail | 4,707 / 0 | 4,707 / 0 |
| classes | 458 left-to-passes, 2 verifier-self-test | 458 left-to-passes |

The record differs from 64fe35cc6's in those two rows alone (`:fail` to `:pass`); the class `:verifier-self-test` is removed,
empty. Two controls (`test/mlir/controls-diag.edn`, kind `:broken`): `handler-no-end-message` prints computeRegex's first
message without its `'}}'` and `handler-regex-error-text` the second without llvm::Regex's text (arbace.mlir.diag's
`*broken*`); each section then fails at its own CHECK line (`IR/diagnostic-handler-verify-regex.mlir:3:11` and `:8:11: error:
CHECK: expected string not found in input`). The third section, #2, has no check line and is judged by its expected-* line as
before (it passes). The core tier's other files whose run pipes the verifier's stderr into FileCheck are not such runs:
IR/diagnostic-handler-metadata.mlir has no `not` (its CHECK lines check the printed IR; `:left`), and
Dialect/Linalg/named-ops-fail.mlir's sections have no expected-* line (in neither corpus). `diag test` 90 of 90 (the new
`handler-run`: the run found, a run without `not` not taken, the prefixes of `--check-prefix`/`--check-prefixes`, a section's
check lines and its check text), `ops-test` 0 failing (1,710 ok, the controls as they must), `bin/filecheck self-check` ok
(the port's `:files`, FILECHECK.md's DECISION 7).

### Tier 2 (queue 633 M, after M6): its false positives, its resolution failures, its nil forms, on `mlir2-1208` 64fe35cc6

E1k measured tier 2 (doc/mlir/OPS-E1.md, "E1k"; `mlir2-E1-ops`): `test/mlir/corpora.edn`'s `:mlir-test-all` less the core
tier's and the core conversions' files, 1,731 files, 10,975 sections; the diag check's list of them, 8,671 (kinds pass,
parse-print and execution, or an expected-* line), and the round trip's, 10,975, in m2-e1's `.tmp/e1/e1k/`. The coordinator
gave M (2026-12-09T09:44:01Z) the verifier's 16 false positives on valid sections, the 7 that fail at resolution and the 5
nil forms the reader lets through. Tier 2 enters no cell: nothing of it is recorded, the measure is this section's alone
(E1k's method: `arbace_tool -m arbace.mlir.diag.check LIST ROWS LIST test/mlir yes "" partial ""` and `-m arbace.repr.mlir
check LIST ROWS --level roundtrip --threads 4`, through the guard, one at a time; its "not recorded" lines and the core
tier's controls' absence expected). Measured on `mlir2-M-verify` at 2343721cd (M6) with the changes of 633-M26: the diag
check 10:21:12Z-10:33:48Z (752 s, 2.07 GiB peak), the round trip 10:34:34Z-10:36:14Z (100 s, 2.28 GiB peak).

| tier 2 | E1k (009a7723f) | M |
|---|---|---|
| diag, valid: pass / fail / custom | 4,277 / 82 / 134 | 4,297 / 62 / 134 |
| diag, expects: pass / fail / refused / custom / left | 927 / 736 / 1,107 / 187 / 1,221 | 930 / 716 / 1,083 / 187 / 1,262 |
| round trip: pass / custom / error (n/a 354 of them, then 359) / fail | 9,904 / 527 / 498 / 46 | 9,904 / 527 / 503 / 41 |

The valid sections that still fail, 62, are none the verifier's: E1's alias bug 60 (vector.transfer_read and transfer_write
59, memref.global's `!shmemlhs` 1: the reader's error, E1 fixing it), `Dialect/IRDL/test-cmath.mlir#0` (its run loads cmath
with `--irdl-file`: the reader's, P7's on `mlir2-1208` fa86498d6, not merged here) and `Dialect/Shape/remove-shape-constraints.mlir#0`
(its RUN lines read the file as `<%s`, which the corpus's run reading does not take for the file, so the file is one section
where mlir-opt splits it: `redefinition of symbol named 'f'` across two of its chunks; `Dialect/Shape/bufferize.mlir` the
same; the corpus's, not the verifier's). The 20 valid sections that pass now: tosa.cond_if 4 (controlflow #1, #2, inlining
#0, tosa-convert-integer-type-to-signless #10: `SingleBlockImplicitTerminator<"YieldOp">` in namespace `mlir::tosa`),
transform.smt.constrain_params 3 and smt.check 1 (the same, `smt::YieldOp` from ` mlir::transform::smt ` and `mlir::smt`),
wasmssa.import_global 3 (WasmSSA's getVisibility), spirv.Tosa.AvgPool2D 1 (K's storage test on a value over an opaque type),
transform.test_transform_op 1 (the transform test extension's C++ op, registered), the resolutions 7 (SPIR-V's
`array<1 x vector<2 x i32>>` 2, Quant's scale `1.0` 2, XeGPU's encoding of defaults 1, test_irdl_to_cpp registered 2). Of
the expects sections, 41 more are `:left` (17 failed, 24 refused before: they read and verify, their diagnostics a pass's or
a translation's: the transform interpreter's 8, the transform SMT extension's 8, Tosa's validation 15, SMTLIB's export 10,
which the false terminator, registration and resolution errors had failed or refused), 3 more pass (SMT/core-errors #11,
#12 and #41: EqOp's and DistinctOp's verify, `ops/verify_smt.ae`), 2 are refused where they failed (SPIR-V's matrix-ops #9,
#10: the false resolution error gone, the ODS half's refusal of spirv.MatrixTimesMatrix shows), and 8 still fail with another
reason, the false error gone and the C++ verifier that gives the expected one not ported (SMT's solver and check 5, the
transform test extension's region checks 2, ConstrainParamsOp::verify 1, which MLIR runs before the region trait). No row
moves the other way (nothing that passed fails or is refused). The round trip's five nil forms
(`Dialect/OpenMP/invalid.mlir#226`, `#228`, `#230`, `#237`, `Dialect/SMT/core-errors.mlir#11`), each an expects section whose
`:full` layer's custom print cannot print its IR (a depend clause without its kinds, an smt.eq of no input), are now the
verifier's rejection, `verify error at line L:C: MSG (the section expects errors)`, n/a as a reader's rejection is
(`:expects-errors`); no other round trip row moves. Two `unclassed` lines of the measure are not M's: remove-shape-
constraints #0 above, and `Dialect/Transform/ops-invalid.mlir#79` (transform.include's `failure_propagation_mode`, the same
row as E1k's).

The core tier's records do not move (the proofs below). The cases and their controls: `diag test`'s verify cases
`tier2-*` (`test/mlir/verify_unit.ae`): each fix's valid case and a control the check still fails (a wrong terminator under
smt.check, a public declaration, an opaque body, a float and an XeGPU encoding that do differ, conditional's `cond` region
without its argument, an op the transform dialect does not register, an smt.eq of no input).

### Tier 2: `--irdl-file` (queue 633, P11), on mlir2-P-print at 159724ad8

The diag check read no RUN line's `--irdl-file`, so the five tier-2 files whose runs name one (`grep -l 'RUN:.*irdl-file'` over
the tier's 1,461 files: Dialect/IRDL/cyclic-types.mlir, test-cmath.mlir, test-type.mlir, testd.mlir and variadics.mlir; none of
the core tier's 1,136) failed all their 59 sections at the read, `!"testd"<...>` a type of an unregistered dialect. Now:
`run-options` takes `:irdl-file` (`--irdl-file=F` or `--irdl-file F`, one dash or two, the first run that names one);
`file-options` loads its dialects once per file before any section is read, as MlirOptMain.cpp:667-668's loadIRDLDialects
(lit's `%S` the file's directory; arbace.repr.mlir.irdl/load-text, the read level's loader since P7; a file that does not load
throws); `section-diags` binds them as b/*dynamic-dialects* for the read and the verifier. In arbace.mlir.verify a dynamic
dialect is registered, and its defined ops are registered ops (DynamicOpDefinition, IRDLLoading.cpp:421-425) with no trait, whose
verifyInvariants is IRDL's verifier (irdlOpVerifier then irdlRegionVerifier, :384-392; irdl's `verify-op-form`), each error at
its place with its notes; an op the dynamic dialect does not define keeps Verifier.cpp's `unregistered operation ... does not
allow unknown operations`. Without b/*dynamic-dialects* bound (every core-tier section, every other level) none of it acts.

Measured on those 59 sections alone (`.tmp/p/p11/diag.sh LIST ROWS`, `arbace_tool -m arbace.mlir.diag.check LIST ROWS LIST test/mlir
yes "" partial ""` through the guard, 2026-12-09T14:56:23Z, 1 s) against D-format5's rows of the same sections
(m2-df's `.tmp/df5/diag-rows-t2-final.edn`): 59 from `:fail` to `:pass`, 58 expects (6 at the read, their first error matched at
its line; 52 at the verification, all matched) and test-cmath.mlir's valid one. The other tier-2 sections are out of its reach
(no `--irdl-file`), not rerun. `bin/repr-mlir diag test`: 112 of 112, with its new cases: the option's two spellings, and
testd.mlir's `@failedEqConstraint` passing with its dialects loaded, its two negative controls failing as they must (the file's
dialects not loaded: the read's `operation being parsed with an unregistered dialect`; irdl's `:irdl-no-verify`: the expected
`expected 'i32' but got 'i64'` not produced). The core tier's diag check was not rerun: no core-tier file names `--irdl-file`.
### Tier 2, M7 (queue 633 M): MLIR's spellings, the C++ verifiers, `<%s`, the invalid canonical layer, ptr's accesses; on `mlir2-1208` 074c22a0f

The coordinator's M7 items 1-4 (2026-12-09) and ptr's verifier (L's row `bc-v0/Target/LLVMIR/ptr.mlir#0`, the class
`:verifier-after-read-unported` of `test/mlir/divergences-oracle-bytecode.edn`, L's to re-record), DECISION 633-M27. Tier 2
enters no cell: measured as the section above measures it, nothing recorded, on E1k's lists regenerated from
`corpus-files.tsv` after item 3 (8,675 diag sections, 10,979 round trip sections: `Dialect/Shape/remove-shape-constraints.mlir`
four sections where it was one, `Dialect/Shape/bufferize.mlir` two). Items 1-4 were measured first on `mlir2-M-verify` at
a3a48afbb (on 64fe35cc6, E1k's old list); the merge of `mlir2-1208` 074c22a0f (at b22c9de16) brings the other tracks' work
of the batch, so the second column moves by theirs too:

| tier 2 | M6 (2343721cd) | items 1-4 (a3a48afbb) | merged (b22c9de16) |
|---|---|---|---|
| diag, valid: pass / fail / custom | 4,297 / 62 / 134 | 4,297 / 62 / 134 | 4,485 / 1 / 11 |
| diag, expects: pass / fail / refused / custom / left | 930 / 716 / 1,083 / 187 / 1,262 | 954 / 700 / 1,083 / 187 / 1,254 | 993 / 704 / 1,203 / 0 / 1,278 |
| round trip: pass / custom / error / fail | 9,904 / 527 / 503 / 41 | | 10,492 / 12 / 451 / 24 |
| round trip: `canonical (the section expects errors)` | 18 | | 14 |

Items 1-4 (a3a48afbb, 24 rows): SMT/core-errors #3-#7 (the solver's and check's regions), Transform/ops-invalid #0, #1, #2,
#4, #8, #11, #17, #18, #23, #25 (PossibleTopLevelTransformOpTrait) and test-smt-extension-invalid #0 fail to pass, #1-#8
left to pass (ConstrainParamsOp); ops-invalid #12 still fails with another reason (the trait's error fires, MLIR gives
WithPDLPatternsOp::verify's "expects only one non-pattern op" first, not ported); no valid row moved. At the merge
(b22c9de16, diag 12:45:13Z-12:58:44Z, 802 s, 2.14 GiB peak; round trip 106 s, 2.32 GiB): ptr's port, Dialect/Ptr/invalid
#2, #3 refused to pass; item 3, remove-shape-constraints #0 fail to pass (its four sections and bufferize's two pass); the
others' merged work: 60 valid sections fail to pass (E1's alias fix: X86's vector-contract files 55, VectorToGPU 4, a CUDA
integration test 1), 123 valid and 37 expects sections custom to pass, 24 to left, 122 custom to refused (the ops now read,
the ODS half refuses their dialects: SPIR-V's image, structure, control flow, atomic and composite ops 86, EmitC's 24,
arm_sve 6, pdl and pdl_interp 4, shape 2: item 5's), and 4 custom to fail: `Dialect/EmitC/invalid_ops.mlir` #48, #50, #65,
#84, read now, whose diagnostics are EmitC's C++ verifiers' (ReturnOp, FuncOp, GlobalOp, FieldOp::verify, EmitC.cpp:826-862,
:1423-1460, :1713-1726), not ported yet (633-M28, to come). No row moves the other way: nothing that passed fails or is
refused, and the one valid section that fails is test-cmath #0 (P7's `--irdl-file`, as above); the 11 valid custom are
pdl_interp.get_value_type's (D-format4's, merged on `mlir2-1208` after 074c22a0f). Item 4 on the round trip: Dialect/ArmSME/
invalid #13, #14, OpenACC/invalid #67 and Transform/test-smt-extension-invalid #0 pass (their canonical layer generic as
mlir-opt prints an invalid op's); the 14 left are sections the verifier does not reject (OpenACC's, GPU's and SparseTensor's
C++ verifiers not ported: GPU #43, OpenACC #8-#11, #20, #23, #30, #33, #34, SparseTensor #97; SPIR-V's ODS-refused:
function-decorations #10, structure-ops #5, #7).

The refused expects sections, 1,203, by the first refusing op's dialect: spirv 411, tosa 217, amdgpu 110, emitc 98, xegpu
94, sparse_tensor 58, quant 35, nvgpu 32, smt 27, irdl 26, shape 25, pdl 25, x86 17, wasmssa 9, arm_sve 8, ptr 6,
pdl_interp 3, async 2 (633-M27 (e) for ptr's six).

The core tier's records do not move, on `mlir2-M-verify` at b22c9de16: `diag check --verify expects valid` 2,265 pass, 0
fail, 0 refused, 0 custom, 458 left, valid 4,707 of 4,707, every control failing as it must (12:22:37Z-12:35:01Z, 743 s);
`roundtrip` core-tier 8,807 pass, 2 empty-entry-block, 534 expects-errors, core-conversion 784 and 1 printer-elides,
samples 10, `read-results.edn` unchanged (12:35:13Z-12:39:37Z); `ops-test` 0 failing; `verify-ods check` the record's byte
for byte, its controls failing; `diag test` 138 of 138; `corpus classify` ok, its controls failing (its records item 3's,
re-recorded at a3a48afbb); `oracle judge` and `oracle judge --canonical` ok, 7,523 sections: 5,983 pass, 1,540
expected-error, their controls failing (12:58:55Z-13:01:49Z, on the coordinator's oracle results and bundles).

### Tier 2, M7 item 5 (queue 633 M): the predicate table over tier 2's eighteen dialects; on `mlir2-M-verify` at 9b7ae06af

The coordinator's item 5, stopped at its first proven point (2026-12-09): mlir/preds.edn widened to the eighteen dialects
whose sections the ODS half refused out of tier (PREDS.md §10). Tier 2 enters no cell: measured on the dialects the change
can move, E1k's diag list's 4,204 `Dialect/<D>/` rows of SPIRV, Tosa, AMDGPU, XeGPU, EmitC, SparseTensor, Quant, NVGPU,
SMT, IRDL, PDL, Shape, X86, WasmSSA, Ptr, Async, ArmSVE and PDLInterp (`.tmp/t2/diag-t2.sh`, the check's judge, nothing
recorded; 15:59:18Z-16:02:56Z, 218 s, 1.89 GiB), against the merge's measure (b22c9de16) on the same rows:

| tier 2, the 18 dialects | merged (b22c9de16) | item 5 |
|---|---|---|
| diag, valid: pass / fail | 1,589 / 1 | 1,589 / 1 |
| diag, expects: pass / fail / refused / left | 392 / 340 / 1,201 / 681 | 681 / 1,228 / 54 / 651 |

No valid row moves (the one failing is test-cmath #0, P7's `--irdl-file`). Expects: 255 refused to pass (spirv 163, emitc
24, amdgpu 16, sparse_tensor 14, tosa 9, xegpu 9, arm_sve 8, quant 5, smt 3, x86 2, async 1, nvgpu 1), 30 left to pass (tosa
24, spirv 6), 4 fail to pass (EmitC's #48, #50, #65, #84: 633-M28's verifiers, read now past the ODS half); 892 refused to
fail, the ODS half passing them and their expected diagnostic a C++ verifier's not ported (spirv 241, tosa 195, amdgpu 94,
xegpu 85, emitc 74, sparse_tensor 44, nvgpu 31, irdl 25, shape 25, smt 24, pdl 21, x86 15, wasmssa 9, ptr 6, pdl_interp 2,
async 1: owed, the split's rows). Left refused, 54: quant's dcast, qcast and scast 30 (the `:unbound` wrappers, PREDS.md
§10), tosa's cast and const 13 and pdl's operands, range, types and pdl_interp's create_range 4 (`:eval`: a value the
vocabulary does not take), spirv.ARM.Graph 7 (`:unknown-class` GraphType).

The measure found two translator bugs first (the first run, 15:17:45Z-15:21:52Z: 178 valid rows pass to fail): a
DenseArrayAttr's `size()` compiled to the form's length (Tosa's `kernel`, `pad`, `dilation`, `out_pad`, 45 rows; latent in the
core's `DenseArrayCount<3>`) and the ODS dialect types with ShapedTypeInterface not shaped at runtime for getElementTypeOrSelf
(XeGPU's AllElementTypesMatch over a tensor_desc or mem_desc, 133 rows). Both fixed (PREDS.md §10); the cases show it, the
valid `xegpu.load_nd` of `Dialect/XeGPU/array-len-op-unit.mlir#0` its leaf's positive where it was its negative.

The core does not move: `diag check --verify expects valid` 2,265 pass, 0 fail, 0 refused, 458 left, valid 4,707 of 4,707
(valid's "with an op the ODS half refused" 7 to 1), ok, every control failing as it
must (15:53:40Z-15:59:12Z); `diag test` 149 of 149 (its cases on the table: `ods-after-refusal`'s out-of-tier op mpi's
comm_rank, x86's now in the table; ten M7 cases and `tier2-smt-eq-control` without `:after-refusal`, their ops' ODS checks
evaluated now; `shaped-opaque-type` refused by SameOperandsShape alone, EmitC's array shaped in the table). `verify-ods
check`, 0 false positives and every control failing, moves its shared record (test/mlir/verify-ods-results.edn, the
coordinator's to re-record on the merged tree, not recorded here): B/clean 5,483 to 5,492, B/clean-with-refusals 11 to 2,
B2/clean 1,045 to 1,048, B2/clean-with-refusals 3 to 0, the refusals B/out-of-tier 10 and B2/out-of-tier 3 to none and
B/unbound 1 (Target/LLVMIR/arm-sve.mlir#0's svbool intrinsics), the refusing dialects async, nvgpu, ptr, shape, spirv, tosa
and x86 gone (arm_sve 1 and bufferization 1 left).

### M7-fix (queue 633 M): the closing tier-2 measure's findings, on `mlir2-1208` 6cf7f359d

The coordinator's closing measure on the final batch (6cf7f359d, `.tmp/t2final/` of the integration worktree) raised two
rows; a third came up in `diag test`.

- Seven valid sections failing, `Integration/Dialect/Vector/CPU/X86/AMX/{mulf-full,mulf,muli-ext,muli-full,muli,
  tilezero-block,tilezero}.mlir#0`: `'x86.amx.tile_load' op result #0 must be tile of ... values, but got
  'vector<2x4xbf16>'` (tile_zero's for the last two). The verdict is MLIR's own: the tests write the AMX tiles as vectors,
  where the pin's X86.td:746 and :861 require `!x86.amx.tile` (AnyAMXTile, a ShapedContainerType over isa<AMXTileType>), so
  mlir-opt rejects each file; lit marks the directory unsupported unless MLIR_RUN_X86_AMX_TESTS. Item 5 put x86 in the
  predicate table: the op's constraint, refused out of tier before (a refusal taken as a pass), is evaluated now. Not a
  translator bug (amx.tile's shaped-parts is not involved: the value is a builtin vector). The eval level holds the same
  seven files in its n/a class `:pin-rejects` (633-N11 (d)); the diag level gains the class `:pin-rejects` (n/a, its ids the
  seven sections), and `diag test` the case `m7-amx-tile-as-vector` (ODS's message) with its control `m7-amx-tile-control`
  (the op on `!x86.amx.tile<2x4xbf16>`: no diagnostic).
- `diag test` failed 2 of 155 on 6cf7f359d: `tier2-type-opaque-control` and `tier2-type-float-control`. P9 moved the
  resolution's `use of value '%x' expects different type than prior uses` into the reader (arbace/repr/mlir/names.ae), which
  printed the types by the canonical form's text (`!spirv.array<1 x vector<2 x i32>>` as written, Quant's scale `2.0`),
  where MLIR prints them by Type::print (`vector<2xi32>`, `2.000000e+00`); the verifier printed them so before (M6, M7). The
  reader's type-arg prints by arbace.mlir.verify's diag-type-str now, loaded on that error's path alone (633-M1): 155 of
  155. The round trip, verify-ods check and the core diag check do not move with it (each run at 6cf7f359d with and without
  it: the same rows).
- `Dialect/OpenMP/invalid.mlir#237`'s round trip, `fail` with `internal: repr/mlir print: not an attribute form: nil` in the
  measure, is `error` (the verifier's `expected as many depend values as depend variables`, as every track's measure gave)
  in every run here at 6cf7f359d on the measure's list and environment: three whole runs of its 10,979 sections at four
  threads, the file's 359 sections at one and four threads, and 120 cold-start repetitions of #236-#237 at four threads. Not
  reproduced, so not fixed: the failing row's 6 ms (the passing `error` rows 32-51 ms) suggests the verifier did not flag the
  op in that run and its custom printer met the missing `depend_kinds`; what made the verifier miss it is open (the shared
  state read: `asm/register-op!`'s registrations happen at load, before the threads; the caches on the path are concurrent
  or locked but asmprinter's `ods-names-cache`, a plain HashMap whose race loses a result name, not an attribute).

### M7-fix2 (queue 633 M): P9's name scopes and preds' case texts, on `mlir2-1208` 6cf7f359d

v42's `preds test` stopped at `text-value` (`a case's text does not read: %even, %odd = "vector.deinterleave"(%arg0) ...
use of undeclared SSA value name`), judging 626 of 1,351 leaves, and its `preds cases` ran 49 minutes (7.5 on 72f1f7f85).
One cause: an op case's text is the op alone, printed generic (`value-text`), so its operands are defined nowhere, and P9's
reader now refuses such a text, as mlir-opt does. `preds test` threw on the first; `preds cases`' `holds?` caught the throw
for every op candidate it tried, so no op case held, every owner's search ran to its cap, and each candidate paid for an
exception's stack trace. A case is a value judged alone, outside any op (doc/mlir/PREDS.md), so the texts stay fragments,
and the records keep their texts; they are read as P's tooling reads fragments: `read-case-text` binds
`arbace.repr.mlir.names/*broken*` to `names/knobs` (`*case-read-knobs*`), as format-test's and asm-test's harnesses do. A
text that still does not read is a value (`text-value`'s `not-read`), not an exception: no candidate in `cases`, `:fail` in
`test`. Its control `case-texts-scoped` (test/mlir/controls-preds.edn) reads the cases with the scopes on and must fail.

`preds cases` now takes 8.0 minutes. Five leaves change values, none from this change: their first pool value came from
sections that expect P9's errors and that the reader now rejects as MLIR does (`Dialect/SPIRV/IR/arithmetic-ops.mlir#32`,
`Dialect/ArmSVE/invalid.mlir#1` and `#4`: `use of value ... expects different type than prior uses`), so the next section's
value is taken (`#33`/`#34`, `#2`/`#5`). Their verdicts in `preds test` are the record's.

## Decisions

**DECISION 633-M1 (the verify hook is opt-in).** `arbace.mlir.verify` sets `asm/verify-hook` only when `(v/install-verify-hook!)`
is called; loading it changes nothing. D's canonical text prints a section generic when the hook reports a failure, so
installing the hook on load would change the read level's records whenever a namespace that requires the verifier is loaded,
and asm cannot require the verifier (the verifier requires asm). Alternatives considered: installing on load (a side effect of
a require), and asm calling the verifier through a resolved var (the same cycle at run time). The caller that wants the
canonical text to follow MLIR's verifier (D's judge, E2's printer) installs it.

**DECISION 633-M2 (mlir-opt's registry from the ODS table).** The dialects mlir-opt registers are the ODS table's (`mlir/ods.edn`
`:dialects`): `registered-dialect?` decides the unregistered dialect errors, and Parser.cpp's note for a custom op of an unknown
dialect lists them with builtin marked `(*)` (loaded but not registered: MLIRContext loads builtin itself). The ops of a
registered dialect are its ODS records plus the test dialect's run-time ops (`TestDialect.cpp`'s `DynamicOpDefinition`s); the
dialects that allow unknown ops are those whose constructor calls `allowUnknownOperations()` at the pin: llvm
(`LLVMDialect.cpp:4518`), nvvm (`NVVMDialect.cpp:6365`), rocdl (`ROCDLDialect.cpp:65`), spirv (`SPIRVDialect.cpp:139`), shape
(`Shape.cpp:144`) and test (`test/lib/Dialect/Test/TestDialect.cpp:356`). Alternative considered: mlir-opt 23.1.7's own list (`--show-dialects`): there is no mlir-opt here.

**DECISION 633-M3 (what ML6 judges).** A section of kind diagnostics is judged on the reader's error, else the verifier's
diagnostics (none expected of a valid one). A section of kind pass-diagnostics or translation that reads and verifies with no
diagnostic is `:left`: its expected diagnostics are its passes' (ML7); one that gives a diagnostic is judged (mlir-opt stops
there). A custom op the reader has no port of is `:custom`, no verdict. Alternative considered: judging every section as
diagnostics, which counts the passes' diagnostics as ML6's misses.

**DECISION 633-M4 (the first error, measured).** "The reader's first error matches the expected one at its line and with its
text" is the judge's own answer for the first emitted diagnostic: `process` matched it to an expected diagnostic of its kind at
its line whose text it holds (a substring, or the `-re` regex), as -verify-diagnostics matches it (`:first-matched`). A section
passes only when every expected diagnostic is produced and nothing else is: the first error can match while a note expected
with it is missing.

**DECISION 633-M5 (what the verifier does not model).** The asm result names (`OpAsmOpInterface::getAsmResultNames`): an op
printed in a diagnostic (`block with no terminator, has OP`) numbers its results `%N` where MLIR may write `%c1_i32` (E2's
printer, ML7's `SSANameState`); the tests quote that message's prefix. A custom region's name shadowing (`parseRegion`'s
`enableNameShadowing`) was listed here until M2; it is modelled from a table since (DECISION 633-M9). The `Same*` traits and the uses compare types by their forms after the aliases and the uniquing of the default spellings
(`unique-form`); a spelling the uniquing makes one that `unique-form` does not know would give a false type mismatch (one met
in the valid corpus, `Dialect/MemRef/subview.mlir#0`, now known).


**DECISION 633-M6 (when an op's operands resolve).** The forms do not say when a parser called `resolveOperands`; the build
follows the parser's kind at the pin (`early-operands`): `parseGenericOperation` and every generated parser (OpFormatGen.cpp:
1416-1431, the type resolution after every element) resolve after the regions; a hand-written parser (`hasCustomAssemblyFormat`)
before them (`AffineForOp::parse`'s `parseBound`, `scf.if`, `scf.while`, `scf.forall`, `gpu.launch`, linalg's
`parseCommonStructuredOpParts`, ...), except the five a survey of `mlir/lib/Dialect` and `test/lib/Dialect` finds resolving after
`parseRegion`: `scf.for` (SCF.cpp:583-598, "This should be done after parsing the region to catch invalid IR where operands were
defined inside of the region"), `omp.loop_nest`, `vector.mask`, `test.region_if`, `acc.compute_region`, and `scf.parallel` its bounds
and steps before, its init values after (SCF.cpp:2879-2925). The order shows only when an operand names a value of its own region:
`region entry argument '%x' is already in use` (resolved first, `Dialect/Affine/invalid.mlir#44`), `use of undeclared SSA value
name` (resolved after, the region's scope gone, `Dialect/SCF/invalid.mlir#64`), else a dominance error. The survey reads direct
calls; a parser that resolves through a helper after its region would be missed (none met). Alternative considered: one order
for every custom op (first written so, it gave `SCF/invalid.mlir#64` a dominance error in place of MLIR's).

**DECISION 633-M8 (K's ODS half in the verifier; queue 633's M2).** K's `arbace.mlir.verify-ods` runs where MLIR runs its
generated code: `vo/verify-op` is `op-invariants-hook`'s default, at `OpInvariants`' place in the `genTraits` order
(`verifyInvariantsImpl`: the attributes, the operands', results', regions' and successors' constraints, the PredOpTraits); the
parse-time checks run as each op is made, before its results are defined (in this order: `setPropertiesFromAttr`'s conversion
for a generic op's `<{...}>`, `verifyInherentAttrs`, a format's type resolution: K's three, each reporting at the op's name).
A refusal (K's classes: `:out-of-tier`, `:not-in-table`, `:eval`, `:alias`, `:property`, `:storage`, `:structural`) is recorded
with its stage and is never a pass (633-K11): at `OpInvariants` the walk goes on with the required attributes checked as before;
a diagnostic emitted after a refusal is marked `:after-refusal`, since MLIR's walk might have stopped at the refused op. A
section that does not pass, with a refusal and no diagnostic before it, is `:refused` (class `:ods-refused`); a valid section
with refusals and no diagnostic still passes (nothing was emitted; the summary counts them apart, "with an op the ODS half
refused"). Alternatives considered: a refusal as a skip (a silent pass, against 633-K11), and `:refused` for every section with
a refusal (it would hide the passes and the failures the refused op cannot have caused).

**DECISION 633-M9 (name shadowing from the parsers, not from the printer).** `parseRegion(..., enableNameShadowing=true)` pushes
an isolated name scope (Parser.cpp:2310-2314); at the pin only `test.isolated_region`'s parser asks for it (TestOpDefs.cpp:131,
region 0), so the build keeps a table, `name-shadowing-parsers`, read when the op is in custom form. E2b's `:shadow-region-args`
registrations are the printer's (`SSANameState::shadowRegionArgs`, `emitc.expression`'s printer): its parser does not shadow, so
they are not the parse's data. Alternative considered: deriving the scopes from `:shadow-region-args` (wrong for
`emitc.expression`, and silent for `test.isolated_region`).

**DECISION 633-M10 (K's parse-time checks through the reader's hook, recorded; queue 633's M2 after D3).** D3's
`g/op-parsed-hook` runs on each op as the reader makes it; the check sets it to K's three parse-time checks in MLIR's order
(`verifyInherentAttrs`, at a custom parser's `:mlir/attr-dict`; a format's type resolution; `setPropertiesFromAttribute`) and
has it record the first failure and the refusals before it, not throw. A read that succeeds goes to the verifier, whose
`parse-time-ods!` makes the same checks in their place among the resolution's errors (a redefinition or a type mismatch of a
use before the failing op is MLIR's first error, and a hook that threw would report the later op); a read that stops later
(a reader error, or a custom op the reader has no port of) gives the recorded failure, MLIR's first error, since MLIR's parse
stopped there (a resolution error before it is then not seen: the forms are not returned). A reader error after a refusal is
marked `:after-refusal` (633-M8). Under `--mlir-very-unsafe-disable-verifier-on-parsing` the parse-time checks still run
(they are the parser's). Alternative considered: the hook throwing, as D3's measure had it (it reverses the order against a
resolution error earlier in the text).

**DECISION 633-M11 (a line two sections share).** mlir-opt computes the expected diagnostics once over the whole file and
matches every chunk's diagnostics against them, the locations in the file's lines (`MlirOptMain.cpp:653`, `:780`,
`Diagnostics.cpp:897`); the split is at the marker anywhere in a line (`ToolUtilities.cpp:37`). The per-section judge gives a
section the directives whose line is its own; on a line two sections share (a split inside a line:
`IR/invalid-builtin-attributes.mlir`'s `"J// -----`) those written in the section (`d/section-expected`; K's adapter uses it
too). Alternative considered: by the written position alone (it loses a directive written before a separator for the next
section's first line, which mlir-opt's file-wide matching satisfies).

**DECISION 633-M12 (where a parse-time verifyInherentAttrs failure is).** A custom parser's verifyInherentAttrs checks
`result.attributes` as it stands at the dictionary (OpFormatGen.cpp:1631; LinalgOps.cpp:274, :326 in
parseCommonStructuredOpParts), so it reports there only an attribute written in that dictionary; an attribute a hand-written
parser reads after it (parseDstStyleOp's `dimensions`, LinalgOps.cpp:1490-1513, for linalg.reduce, map, transpose and broadcast)
is the op verifier's, at the op, once the parse is done (`v/inherent-attrs-place`: the dictionary's names read from the text at
the reader's `:mlir/attr-dict`; K's `written-dict` takes all of a structured op's properties). A message that names no attribute
keeps the dictionary's place; a generic op's stays at its name. `Dialect/Linalg/invalid.mlir#71`, `#72`. Alternative considered:
narrowing K's `written-dict` for parseDstStyleOp's ops (the dictionary's own names are still not in the forms).

**DECISION 633-M13 (the ports' verifiers in MLIR's places).** The verifier runs E1e's registrations where OperationVerifier
does: an op's `:verify` at its entry after the traits (`run-port`, as before), its `:verify-regions` at its exit after the region
traits (the generated verifyRegionInvariants: verifyRegionTraits, then verifyRegions()), and the symbol users'
`:verify-symbol-uses` at the end of the SymbolTable trait's check of their table (detail::verifySymbolTable, SymbolTable.cpp:507-524,
walkSymbolTable's worklist, a nested table not entered; the temporary module of the parse included), all with
`asm/*verify-forms*` bound to the section's forms (E1e's verify-util asks of the IR around the op through it).
`asm/verify-failure`, the canonical print's, runs the symbol uses after every op instead; the verifier keeps MLIR's order, the
first error being what a section expects. SymbolUserAttrInterface's uses are not ported. Alternative considered: calling
`asm/verify-failure` once per section (its order differs, and it gives a message without a place).

**DECISION 633-M7 (the classes).** A non-pass is classed by the stage that emitted the section's first diagnostic and the
first expected diagnostic left unproduced (the reason `STAGE: MESSAGE (at L:C) / not produced: TEXT`): `:reader-diverges` the
reader's errors that are not MLIR's (D's, F's: reported on the board), `:ods-invariants` an ODS invariant's message left (K's
633-K2), `:op-verifier` an op's own verifier's (`'NAME' op ...`), `:not-ported` any other verifier's (attributes', types',
properties', the test dialect's remarks). A deferred class takes a section whose walk went past the unported check and
reached a later structural one (`block with no terminator` after an op whose ODS check would have stopped the walk): the
first message is ours, the cause the missing check. The sections whose expected diagnostics are all structural are counted
apart (`v/structural-messages`), so a structural miss cannot hide in a deferred class.

**DECISION 633-M14 (a predicate helper's own errors, before its trait's).** typesMatchAfterBufferization, the helper of
bufferization.to_buffer's and to_tensor's PredOpTrait, emits verifyCompatibleBufferType's errors through the op before it
returns false (BufferizableOpInterface.cpp:1085-1092, BufferizationDialect.cpp:42-60: `shapes do not match`, `element types do
not match`), so MLIR reports them before the trait's `failed to verify that specified tensor and buffer types match`. The
predicate table's runtime collects a helper's messages in `arbace.mlir.preds/*emitted*`, which the ODS half binds while it
evaluates a PredOpTrait; the trait's failure carries them as `:before`, and `op-invariants!` emits each at the op ahead of the
failure's message (Dialect/Bufferization/invalid.mlir#18-#23; the unit case `ods-helper-errors`). Alternatives considered: a
hand entry per helper message in the diag check's classes (it would excuse, not produce, MLIR's diagnostics), and the helper
returning a diagnostic instead of a boolean (the table's expressions are booleans, as the C++ predicates are).

**DECISION 633-M15 (a port's result: the check side of E1f's shape).** Agreed with E1 on the board (2026-12-08T15:12:15Z,
15:16:42Z): a registration's `:verify`, `:verify-regions` and `:verify-symbol-uses` return nil (success), a message (an error at
the op, as before), or a map `{:message MSG :at FORM :notes [[FORM-or-nil MSG] ...] :more [MSG ...]}`: the error at the op whose
form is identical to `:at` (absent or not found: at the op itself), each note at its form or, nil, at the error's place, and
each `:more` message an error at the op after them. That is `emitOpError` on another op (FuncOp::verifyRegions's
`returnOp->emitOpError`, FuncOps.cpp:304), `attachNote`, and a verifier that emits more than once. The verifier sets D's
`asm/port-results-at` when the var exists and calls `asm/attr-symbol-uses` (SymbolUserAttrInterface's uses, E1f's registry)
right after an op's `:verify-symbol-uses`, both through `ns-resolve`, so M3 and E1f merge in either order: before E1f the
vars are absent and nothing changes. The unit case `port-result-map` registers a port for itself and checks the three places.
Alternatives considered: a vector of diagnostics with their positions (the ports have forms, not positions, and the verifier
owns the positions), and a second registration key for the map shape (two shapes of one thing).

**DECISION 633-M16 (the predicate table beyond the core tier: six dialects).** M3 maps the predicates of gpu, nvvm, rocdl,
xevm, transform and test (K's 633-K10, option (b): by the dialects the diag check's refused sections name), with the
translator's additions of doc/mlir/PREDS.md §8 and no new hand entry (one less: DenseArrayStrictlySorted's adjacent_find is
the translator's now). arm_sme stays out (its one diag section's op brings 38 leaves, 15 refused); omp, shard and the rest
are left to the readers' reach. A property's value is its interface value by the interface type (ODSSupport.cpp's sign
extension; OptionalProp, ArrayProp), not the attribute's integer zero-extended as before: with the six dialects' properties
(the test dialect's `int64_t` ones) a zero extension would have passed `-1 >= 0`. Alternatives considered: all 48 dialects at
once (K10's option (a): 1,409 leaves, 383 of them refused by K's translator: refusals moved, not removed), and per-section hand classes for the
refusing ops (no check at all).

**DECISION 633-M17 (a declarative format's parse-time checks before its operands resolve).** A generated parser checks the
inherent attributes as it reads its attr-dict and the types it resolves through a transformer (genParserTypeResolution,
OpFormatGen.cpp:1700) before it resolves its operands at its end (OpFormatGen.cpp:1416-1431); the resolve stage now runs
`verify-inherent-attrs` and `verify-format-types` for an op read by its declarative format after its regions and before its
late operands, and `verify-properties-conversion` once the op is made, as before; a generic op and a hand-written parser
keep all three after the operands. Dialect/Vector/invalid.mlir#234 (D5 reads it: `vector.from_elements %a, %b :
vector<[2]xf32>` with `%b: i32`) gives MLIR's `'dest' must be fixed-length vector ...`, not `use of value '%b' expects
different type than prior uses` (the unit case `format-types-before-operands`). Alternative considered: the checks after the
operands for every op, as at M2 (the first error is then the resolution's, which MLIR never reaches).

**DECISION 633-M18 (the C++ verifiers the widened table reaches: M4's ports).** M3's table made the ODS checks of nvvm, xevm,
gpu and transform pass, and the sections then wanted the ops' own C++ (62 `:not-ported`, 38 `:op-verifier`). M4 ports it at
the pin into new files, by E1e's registration (`verify-util/port!` with `:by "M4"` and the C++ cited per op; E1's verify files
untouched): `arbace/repr/mlir/ops/verify_nvvm.ae` (NVVMDialect.cpp's op verifiers: the TMA loads, stores, prefetches and
reductions, cp.async and cp.async.bulk, the mbarrier ops, the conversions with their rounding and saturation rules, prmt,
st.bulk, pmevent, shfl.sync, the WMMA table built from NVVMOps.td's NVVM_MMA_OPS, ldmatrix, stmatrix, movmatrix, wgmma, the
fences, setmaxregister, tcgen05's cp, ld, st, mma, mma.sp, block_scale and ld.red, match.sync, vote.sync, prefetch,
clusterlaunchcontrol, redux, tensormap.replace, the f32 arithmetic ops, the special registers' range attribute;
NVVMTargetAttr::verify as getChecked's verifier, `attrs/register-verify!`; GPUModuleOp::verify's walk of NVVMTargetAttr's
verifyTarget, each op's NVVMRequiresSM trait read from its ODS trait name, `is not supported on sm_NN` at the op, `:at`),
`verify_xevm.ae` (XeVMDialect.cpp's nine and XeVMTargetAttr::verify, its file-exists check not judged),
`verify_transform.ae` (LinalgMatchOps.cpp whole, with StructuredOpPredicateOpTrait's verifyTrait on the eleven structured
predicates, MatchInterfaces.cpp's verifyTransformMatchDimsOp, and LinalgTransformOps.cpp's InterchangeOp, PadOp,
MultiTileSizesOp and PackGreedilyOp, the four the tests reach). tcgen05.ld and st emit several errors: the first is the
`:message`, the rest `:more` (633-M15). A check that needs the IR around the op (a defining constant, the parent, a block's
arguments) asks verify-util and is skipped without the section's forms. Alternatives considered: porting LinalgTransformOps.cpp's
other thirteen verifiers (no section of the tier reaches them: no measure, only risk over valid) and leaving the target walk to
a pass (MLIR runs it in the verifier, GPUModuleOp::verify).

**DECISION 633-M19 (the dialects' verifyOperationAttribute, at the op's entrance).** Verifier.cpp:299-309 asks, before an op's
invariants and for registered and unregistered ops alike, each discardable attribute whose name's prefix is a loaded dialect
for that dialect's `verifyOperationAttribute`, in the dictionary's order. `arbace.mlir.verify`'s `on-entrance-op!` now calls
`arbace.repr.mlir.ops.verify-dialects/verify-op` there (resolved once the namespace is loaded), with NVVM's (`nvvm.kernel`
off llvm.func, its name a StringRef, unquoted; maxntid, reqntid, cluster_dim, minctasm, maxnreg, cluster_max_blocks,
blocksareclusters) and ROCDL's (`rocdl.kernel`, a StringAttr, quoted): Dialect/LLVMIR/nvvm.mlir#1, rocdl.mlir#21. E1 proposed
one registry in D's asm.ae for both walks (the board, 17:24:43Z; agreed 17:31:59Z): when it lands, the two ports move onto it
and this namespace's registry goes; LLVMDialect's and the test dialect's are E1's. asm/verify-failure (ops-test) does not run
these hooks: the unit cases `dialect-attribute-*` test them. Alternative considered: a check in E1e's llvm.func port (it sees
llvm.func only, and the error is about the other ops). Since M5 the ports are on E1g's registry (633-M24).

**DECISION 633-M20 (633-M7's deferral lifts for shfl.sync and pmevent).** The six nvvm.shfl.sync sections
(Dialect/LLVMIR/invalid.mlir#86-#88, Target/LLVMIR/nvvm/shfl-sync-invalid.mlir#1-#3) and pm_event_invalid.mlir#0-#2 reached
`block with no terminator`: their functions end without a terminator, and with the op's verify() unported the walk went on
to the block's exit check. MLIR verifies an op on entrance (Verifier.cpp's verifyOnEntrance: verifyInvariants, the op's
verify()) and a block's terminator on exit (verifyOnExit(Block&), :252-266), and a failure ends the walk: with ShflOp::verify
and PMEventOp::verify ported the op's message comes first, as mlir-opt's, and the terminator is never checked; so for
Bufferization/invalid.mlir#5 and #17 with the dialect's verifyOperationAttribute (633-M23). The deferral stays for a section
whose op is still unported (Dialect/MemRef/invalid.mlir#16, memref.transpose's, of the twelve the record of 92848aa8b
deferred); the structural sections are counted apart as before (633-M7).

**DECISION 633-M21 (the table to arm_sme, arm_neon, shard, acc and omp).** `m4-dialects` adds the five (`preds gen` per
dialect: arm_sme 35 leaves, 15 refused; arm_neon 13, 6 refused; shard 7, none; acc 15, 2 refused; omp 30, 1 refused). acc's
and omp's refusals were interfaces no ODS definition implements, attached in C++ instead: `external-models` takes
omp::PointerLikeType (MemRefType, LLVMPointerType; OpenMPDialect.cpp:324-326), acc::PointerLikeType (MemRefType,
UnrankedMemRefType, LLVMPointerType, acc::PrivateType; OpenACC.cpp:502-508) and acc::MappableType (none at the pin in
mlir-opt: false), a class of a dialect tested as class-test tests it. arm_neon's six are mapped by hand (ArmNeon.td's Sdot2dOp
traits, SMullOp's scaleElementBitwidth, SdotOp's VectorType::get). arm_sme's 15: `VectorType::allDimsScalable` joins the
translator's method table (BuiltinTypes.td:1550-1555, `all-dims-scalable`: 28 uses), the other 14 are mapped by hand over
the vocabulary and one new function, `drop-front` (ArrayRef::drop_front; VectorType::Builder's dropDim(0)): the masks'
`cloneWith({}, i1)` (HasMatchingMaskTypeConstraint), the tile slices' `VectorType::Builder(..).dropDim(0)` with and without
`setElementType(i1)`, insert_tile_slice's `VectorType::get(shape.drop_front(), elt, {true})`, the outer products' result
tile lambda, `bool(getLhsMask()) == bool(getRhsMask())` and tile_load's padding and mask, the widening ops' `getTileType()`
widths (their result's, ArmSMEOps.td:820-826; `:ops` the six 2-way and eight 4-way ops). The table: 728 leaves, 697 by the
translator, 31 by hand, none refused; every operand, result and attribute use of the 27 dialects mapped (8,720). The
palette gains a section of the five dialects' enum attributes and acc's types (the tier holds none of their sections) and
one of three arm_sme ops for the hand leaves the op search does not reach;
acc's par_dim and par_dims, which the reader reads opaquely, and the successor predicates (633-M22) are reviewed
exemptions of `preds test`. `preds cases` peaks at 2.53 GiB (the guard's GOMEMLIMIT): the pool did not need sharding. Alternatives considered:
omp alone first (the coordinator's order puts it last; all five measured one by one above); leaving arm_sme's 15 refused
(no section of the tier meets them, but a refusal is a hole the next section falls into, and each maps in a few lines).

**DECISION 633-M22 (a successor's predicate: the op's block).** test.fallthrough_br's FallthroughSuccessor and
ForwardSuccessor read `($_op).getBlock()` and the blocks after it; the hand table maps them over two new vocabulary
functions, `op-block-next-node` and `op-blocks-after`, of an op view whose `:blocks-after` verify-ods finds in the section's
forms (asm/*verify-forms*, the op by identity; `verify-ods check` binds them now); without them the use is refused, never
judged false. genSuccessorVerifier's message is `successor #N ('NAME') failed ...` (CodeGenHelpers.cpp:246-247): the check
had `('NAME)'`. IR/test-successor-verifier.mlir#2, #3 pass and #0, #1 stay valid. Alternative considered: a hand class for
the two sections (no check).

**DECISION 633-M23 (Bufferization's verifyOperationAttribute, and E1's two rows).** BufferizationDialect::
verifyOperationAttribute (BufferizationDialect.cpp:135-153) joins NVVM's and ROCDL's in `verify_dialects.ae` (633-M19):
`bufferization.manual_deallocation` on an op without an allocation or free effect (mlir::hasEffect, SideEffectInterfaces.cpp:
216-228, from the op's ODS record: a MemAlloc or MemFree decorator or MemoryEffects trait; an op whose C++ computes its
effects not judged), `'NAME' op attribute 'bufferization.manual_deallocation' can be used only on ...`; any other of the
dialect's attributes `attribute '"NAME"' not supported as an op attribute by the bufferization dialect`
(Bufferization/invalid.mlir#5, #17). E1 argued two rows to M (the board, 17:41:57Z), taken: IR/invalid-properties.mlir#1-#5,
setPropertiesFromAttr's properties after its attributes (OpDefinitionsGen.cpp:1360-1371, :1460-1497), each written property
through its default convertFromAttribute (ODSSupport.cpp: IntegerAttr, StringAttr, BoolAttr, DenseI64ArrayAttr and
DenseI32ArrayAttr by the storage type; another conversion not judged), `invalid properties DICT for op NAME: for `P`:
expected C` (Parser.cpp:1607-1612), in `verify-properties-conversion` (its DICT, as for the attributes' conversion, the
reader's properties with their defaults filled in, where MLIR prints the dictionary as written: `{b = "foo", c = 32 : i64}`;
the tests' expected text is the part after it; the written dictionary is D's `:mlir/prop-dict`, asked at K2); IR/dynamic.mlir#16, the dynamic dialect test_dyn's
one op (TestDynDialect.cpp:21-33) among the verifier's dynamic ops, `expected a single result, no operands and no regions`
by op->emitError. Alternative considered: leaving the two rows to E1 (their checks live in M's files: E1 would edit them).

**DECISION 633-M24 (the dialect hooks on E1g's registry; E1's three calls).** E1g's asm.ae holds the one registry of the
dialects' verifyOperationAttribute (`asm/register-op-attribute-verifier!`, `asm/verify-op-attributes`: the op's discardable
attributes, the inherent ones left out as Operation::getDiscardableAttrDictionary leaves them, by name), which
`asm/verify-result` walks before each op's `:verify`. M5 registers NVVM's, ROCDL's and Bufferization's there (`verify_dialects.ae`,
each on the op's copy with the section's aliases applied, as E1g's LLVM and test hooks are) and removes M's own registry;
`on-entrance-op!` calls `asm/verify-op-attributes` (through `run-port`), so both walks ask the same hooks: M's verifier and
asm/verify-failure, which prints a section whose op fails them in generic form (verifyOpAndAdjustFlags runs verifyOnEntrance
too). A dialect counts as loaded when it registers a hook (mlir-opt registers the ODS table's dialects; 633-M19's
`registered-dialect?` gave the same answer). E1's three calls (the board, 2026-12-08T18:12:11Z, measured on a scratch copy of
M's files): `port-remarks-at` set where `port-results-at` is (a result map of remarks alone a success, `run-port` emitting
them since M4); `asm/verify-op-attributes` in `on-entrance-op!`; the check binds `asm/*reader-warnings*` around the read and
emits the warnings first (a nil location unknown, `expected-warning @unknown`; Linalg/invalid.mlir#181), and judges a valid
section whose RUN lines do not verify diagnostics on its errors alone (mlir-opt prints remarks and warnings and exits 0:
IR/test-verifiers-op.mlir#0). E1e's copy of NVVM's checks in llvm.func's port (`verify_llvm.ae`'s
`verify-nvvm-operation-attributes`, written while asm/verify-failure walked no hook) is removed, LLVMFuncOp::verify having none
of it, and E1's control `llvm-mute-func-nvvm` takes NVVM's hook off the registry (`:mute-op-attr`) instead of llvm.func's port:
with both, muting either left the other catching its subject (the coordinator's call, 2026-12-09). Alternative considered:
keeping M's registry beside E1g's (two walks asking two lists, the roundtrip's canonical print blind to M's hooks).

**DECISION 633-M25 (a section of a run that checks the handler's own output).** A file whose run is `not mlir-opt ...
-verify-diagnostics ... 2>&1 | FileCheck ARGS` tests the handler: lit's verdict is the run's failure and FileCheck's pass over
its stderr. Its sections with check lines (ARGS' prefixes, CHECK by default) are judged so, section by section as the check
judges every split file: `judge-section`'s status must be false and FileCheck (arbace.filecheck, the RUN line's ARGS with `%s`
the file) must pass over `judge-section`'s output, the check file being the file's text with the lines before the section
empty and nothing after it (its lines keep their numbers, as mlir-opt's chunks keep theirs; arbace.filecheck's `:files`); a
section without check lines keeps its expected-* judgment. A failure's reason is `STAGE: FileCheck: FIRST LINE` (the path
under mlir/test) or `STAGE: the handler passed: its run is under `not``. Alternatives considered: keeping the class by design
(the handler's messages were ported, so the check could give what mlir-opt gives); judging the whole file once (the rows are
sections; #2's own directive judges it); matching the handler's message against the CHECK text by hand (FileCheck's own
semantics, its prefixes and directives, would be re-implemented).

**DECISION 633-M26 (tier 2's false positives, its resolution failures and its nil forms).** Tier 2 enters no cell (the
coordinator, 2026-12-09T09:44:01Z), so nothing of it is recorded; each fix is judged on E1k's lists and must leave the core
tier's records as they are. (a) A trait's C++ class names its op through the op's dialect's cppNamespace split into its
parts, a leading `::` and blanks dropped (SMT's `mlir::smt`, Tosa's `mlir::tosa`, the transform SMT extension's
` mlir::transform::smt `: one namespace to C++), so `SingleBlockImplicitTerminator<"smt::YieldOp">` and `<"YieldOp">` find
smt.yield and tosa.yield as C++'s qualified lookup does from the op's namespace. (b) WasmSSA's ops override
SymbolOpInterface's getVisibility (WasmSSAOps.td): the four imports are Nested, the four definitions Public when `exported`
is set, else Nested; the declaration rule reads that visibility. (c) One registry: the verifier's registered dialects and
ops are the reader's (asm/dialect-registered?, asm's ops-outside-the-table: test_irdl_to_cpp, test_dyn, the transform test
extension's C++ ops), and test_irdl_to_cpp's four ops carry what mlir-irdl-to-cpp generates for them (IRDLToCpp.cpp:269-283's
traits, :354-429's region constraints). (d) The parser's `expects different type than prior uses` compares uniqued types
(TypeUniquer): two spellings of one type are one type. The reader's forms keep the spelling (the faithful forms, and the
diagnostics print them as written); resolve-use! compares a type key: an opaque dialect body without the blanks its
dialect's lexer skips (one kept between two word characters, none around a dimension list's `x`: SPIR-V's
`array<1 x vector<2 x i32>>` is `array<1 x vector<2xi32>>`), a float of f64 or f32 by the value it denotes (Quant's scale
`1.0` is `1.000000e+00`), XeGPU's tensor_desc without an encoding of defaults alone (BlockTensorDescAttr::hasDefaultsOnly:
TensorDescType::parse gives that encoding when none is written). (e) K's storage test (`verify_ods.ae`'s stored?) cannot tell
the class of a value over an opaque dialect type (SPIR-V's `kernel = [3, 3]` on `!spirv.arm.tensor<2xi32>`, a
DenseIntElementsAttr to MLIR): such a value that fails the test is ::unknown, kept, as an unknown storage class is; and
with-storage's local set no longer shadows `drop`, which its rebuild of the form calls (the set called with two arguments
returned the op, doubling the form's head: harmless to the options read from it, wrong all the same). (f) A section that
expects errors and whose read cannot finish (mode `:full`'s layer prints every op written custom, and MLIR's custom printers
assume verified IR: AsmPrinter's verifyOpAndAdjustFlags) is the verifier's to judge: when arbace.mlir.verify gives exactly the
section's expected diagnostics (arbace.mlir.diag over the section's text), the round trip's row is the verifier's rejection,
`verify error at line L:C: MSG (the section expects errors)`, an `:error` as the reader's rejection is (class
`:expects-errors`, n/a), else the read's internal error stands. SMT's EqOp::verify and DistinctOp::verify (SMTOps.cpp:123-150)
are ported for it (`ops/verify_smt.ae`, M's). Alternatives considered: canonicalizing the reader's forms (unfaithful to the
text: the forms stay as written, 633-M5's rule for the diagnostics' spellings); a type-equality table per dialect (the key
covers the three spellings tier 2 holds; a dialect parser whose normal form differs otherwise waits for a section that shows
it); installing the verify hook for the whole round trip, which prints every invalid section's canonical layer generic
(verifyOpAndAdjustFlags, `:canonical-invalid`'s deferral: it moves the read record, D's, and is left to D and the coordinator);
leaving the nil forms to P (the printers are right to assume verified IR: the verifier is what tells those sections apart, as
`:canonical-invalid`'s class says).

**DECISION 633-M27 (M7: MLIR's spellings, the C++ verifiers, `<%s`, the invalid canonical layer, ptr's accesses).** Tier 2
enters no cell; each item is judged on E1k's lists and leaves the core tier's records as they are. (a) A resolution message
prints a type as MLIR holds it: `diag-type-str` is AsmPrinter's (printFloatValue for a float parameter, Quant's `2.0` as
`2.000000e+00`) with SPIR-V's opaque bodies replaced by SPIRVDialect's printType text, from `arbace/mlir/spirv_types.ae`, a
port of SPIRVDialect.cpp:321-1024's parseType and printType used by the verifier alone (never the reader's parser: the read
records stay); `type-key` uniques a SPIR-V type by its parameters and an unregistered dialect's opaque type by its body as
written (OpaqueType, DialectSymbolParser.cpp:325). (b) SMT's SolverOp and CheckOp verifyRegions (SMTOps.cpp:59-88) and the
transform SMT extension's ConstrainParamsOp::verify (SMTExtensionOps.cpp:43-129) in `ops/verify_smt.ae`;
PossibleTopLevelTransformOpTrait's verifyPossibleTopLevelTransformOpTrait (TransformInterfaces.cpp:1687-1748) for the ops
whose traits name it and for the test extension's C++ op `transform.test_transform_unrestricted_op_no_interface`
(TestTransformDialectExtension.cpp:85-115). (c) The corpus reads a stage's `<%s` as its input file when the tool has no
input argument or `-` (lit's substitution; `arbace/mlir/corpus.ae`'s stage-info): corpus-files.tsv's two rows and
corpus-counts.edn's `mlir-test-all` re-recorded, the core lists equal. (d) The round trip prints an expects section's
canonical layer generic when the verifier rejects its forms, as verifyOpAndAdjustFlags does (AsmPrinter.cpp:2094;
`arbace/repr/mlir.ae`'s canonical-print); the read records do not move (the core tier's expects sections print their
canonical layer as they did), and the alternative, installing the verify hook for every section (633-M26's), stays
rejected. (e) ptr's memory accesses' verifiers (`ops/verify_ptr.ae`, 205399e20): ptr.load and ptr.store's
verifyAtomicMemOp (PtrDialect.cpp:147-195: a non-atomic access with a syncscope, what bytecode below version 5 makes of
Target/LLVMIR/ptr.mlir#0's atomic ones), masked_load, masked_store, gather and scatter (:216-291, :319-330) over
MemorySpaceAttrInterface's isValidLoad and isValidStore (#ptr.generic_space any type, PtrAttrs.cpp:24-36; #llvm.address_space
and #nvvm.memory_space through isValidLoadStoreImpl, LLVMAttrs.cpp:60-100, NVVMDialect.cpp:6454-6468) and verifyAlignment
(:49-58, :122-135). Cases: `diag test`'s `tier2-type-*` spellings, the 16 `m7-*` SMT and transform cases, `verify
canonical-expects` with its two controls, `run-cases.edn`'s stdin-file and stdin-other-file with the control
run-case-stdin-file-vs-other, the 10 `m7-ptr-*` (8 errors, 2 valid controls). Alternatives: registering spirv_types as
SPIR-V's type parser (it moves the read records, D's; left), WithPDLPatternsOp::verify with ops-invalid #12 (one section,
left).

**DECISION 633-M28 (EmitC's C++ verifiers).** The coordinator's item (A), 2026-12-09: `Dialect/EmitC/invalid_ops.mlir` #48,
#50, #65 and #84 read since E1k and failed on EmitC's C++ verifiers. `ops/verify_emitc.ae` ports FuncOp::verify
(EmitC.cpp:826-838: an lvalue argument, more than one result, an array result), ReturnOp::verify (:845-862: the operand count
against the enclosing emitc.func's results, `'emitc.return' op has N operands, but enclosing function (@F) returns M`; the
type, emitError's bare message, the types quoted as Diagnostic prints a Type), GlobalOp::verify (:1423-1460: the type
isSupportedEmitCType, an elements initial value against getInitializerTypeForGlobal's tensor of an array's shape, an integer
or float initial value's type, static and extern together) and FieldOp::verify (:1713-1726: the type, the parent an
emitc.class, a non-empty name), over `arbace/mlir/emitc_types.ae`, isSupportedEmitCType, isSupportedIntegerType,
isIntegerIndexOrOpaqueType, isSupportedFloatType and isPointerWideType (:62-131), which the ODS table's predicates share
(633-M29). An emitc.array or emitc.ptr body the port cannot read gives no judgment (no error, no pass of its own). Cases: 11
`m7-emitc-*` in verify_unit.ae, 6 errors and 5 valid controls (the generic form for the initial value's type, which the custom
syntax types by the global's). Tier 2's EmitC sections (294 on the merged lists): #48, #50, #65, #84 pass, and #47, #49,
#51, which the ODS half refused, pass; valid 90 of 90. Left, listed: the other C++ verifiers of EmitC (AddressOfOp, AddOp,
AssignOp, CallOpaqueOp's `index argument is out of range` and `callee must not be empty` (#4, #6), MemberCallOpaqueOp,
ConstantOp, DereferenceOp, ExpressionOp, ForOp::verifyRegions, CallOp's, DeclareFuncOp's (#54), GetGlobalOp's and
GetFieldOp's verifySymbolUses, LiteralOp, MemberOp, SubOp, VariableOp, YieldOp, SubscriptOp, VerbatimOp, SwitchOp, DoOp),
E1k's other C++ ops' (pdl_interp.func, shape.func and shape.function_library, test.with_bounds_region and
test.conversion_func_op: no tier-2 row expects their diagnostics), and `Dialect/EmitC/invalid_types.mlir` #2-#10, whose
errors are EmitCTypes.cpp's type parser's and verifiers' (the reader's).

## 23.1.7 against the pin

None found. The oracle host's LLVM 23.1.7 (`/usr/lib/llvm23/bin`) has no MLIR tool (no `mlir-opt`), so nothing of ML6 was run
against 23.1.7; every message and rule here is the pin's source (llvmorg-23.1.5), and the expected diagnostics are the pin's
tests'. `lib/IR/Diagnostics.cpp`, `lib/IR/Verifier.cpp`, `lib/IR/Dominance.cpp`, `lib/IR/SymbolTable.cpp` and
`lib/AsmParser/Parser.cpp` are what the 23.1.x point releases would have to change for a case to appear. Tier 2's (633-M26)
the same: none found, every rule read from the pin (SMTOps.cpp, SMTOps.td, WasmSSAOps.td, SMTExtensionOps.td,
IRDLToCpp.cpp, XeGPUDialect.cpp, AsmPrinter.cpp, Parser.cpp).

## D-verify: tier 2's C++ verifiers (as built)

Queue 633's track D-verify (branch `mlir2-D-verify`, on D-format5's 0ed8026a3 over `mlir2-1208` 9c206776e) ported the C++
verifiers behind tier 2's `:fail` rows "none: expected error ... was not produced" for the dialects the coordinator gave it,
by hand at llvmorg-23.1.5, line by line, in the C++'s order and with its messages; each file's docstring names every function
with its lines. Each port registers with `verify-util/port!` (`:by "D-verify"`, its `:cpp` the source and lines), so
`asm/verify-failure` and track M's verifier run it where MLIR runs it (`:verify`, `:verify-regions` after the nested ops,
`:verify-symbol-uses` after the symbol table's ops); a check that needs IR the forms do not give is skipped, never guessed.

| dialect | file | pin |
|---|---|---|
| Shard | `ops/verify_shard.ae` | ShardOps.cpp: GridOp :409-422, ShardingOp :529-565, the ops' verifySymbolUses :428-1539 with their helpers :49-210, :1014-1164; ShardOps.h:122-169 |
| OpenACC | `ops/verify_acc.ae`, D-verify's sections | OpenACC.cpp's data clause ops, recipes, compute constructs, host_data, data, declare, routine, init/shutdown/set, atomics; OpenACCCG.cpp's ops |
| GPU | `ops/verify_gpu.ae`, `attrs/gpu.ae` | GPUDialect.cpp: verifyOperationAttribute :407-437, AllReduceOp :559-591, LaunchFuncOp :1335-1441, ReturnOp :1968-1987, RotateOp :1513-1522, BarrierOp :1528-1535, MemcpyOp :2084-2095, the MMA ops :2143-2206, AllocOp :2295-2311, DynamicSharedMemoryOp :2425-2441, SubgroupBroadcastOp :2653-2667; MMAMatrixType::verifyInvariants :212-233 at the parse |
| SparseTensor | `ops/verify_sparse.ae`, `attrs/sparse_tensor.ae` | SparseTensorDialect.cpp: ConvertOp :1394-1413, verifyNumBlockArgs :1754-1785, BinaryOp :1787-1822, UnaryOp :1824-1856, ConcatenateOp :1875-1931, ForeachOp :1985-2022, ReduceOp :2050-2055, SelectOp :2057-2064; verifyEncoding :922-968, run by the tensor type's parse as TypeParser.cpp:430-434 does |
| NVGPU | `ops/verify_nvgpu.ae` | NVGPUDialect.cpp: verifyMmaSyncOp :142-266, MmaSyncOp :268-275, MmaSparseSyncOp :288-300, verifyConversionShapes :707-723, TruncfOp :725-779, ExtfOp :785-817 |
| Quant | `attrs/quant.ae` | QuantTypes.cpp's verifyInvariants at the type's parse: QuantizedType :47-75, AnyQuantizedType :261-278, UniformQuantizedType :299-326, per-axis :356-395, sub-channel :433-497, CalibratedQuantizedType :540-552, QuantileType :575-610 |
| DLTI | `ops/verify_dlti.ae`, `attrs/dlti.ae` | DLTI.cpp: verifyOperationAttribute :650-681, verifyEntry :614-638, verifyEntries :134-156, TargetSystemSpecAttr::verify :473-501, combineOneSpec :294-351, combineWith :353-378; DataLayoutInterfaces.cpp: collectParentLayouts :380-408, getCombinedDataLayout :412-439, verifyDataLayoutOp :441-461, verifyDataLayoutSpec :795-882 |
| MLProgram | `ops/verify_ml_program.ae` | MLProgramOps.cpp: GlobalOp :170-174, the global ops' getGlobalOp and verifySymbolUses :180-319, OutputOp :347-366, ReturnOp :372-391 |
| Async, PDL, Shape, traits, DSOI | `ops/verify_tier2b.ae` | Async.cpp: FuncOp :339-362, ReturnOp :411-427; PDL.cpp: PatternOp::verifyRegions :315-384 with visit :62-84; Shape.cpp: verifyOperationAttribute :168-216; Traits.cpp: verifyCompatibleOperandBroadcast :228-275 with :59-113, :194-226 (for test.broadcastable; tosa's ops carry the trait too, track M's); DestinationStyleOpInterface.cpp's verifyDestinationStyleOpInterface (E1e's port) for test.destination_style_op |

Two shared pieces, added lines only (board posts): `builtin_checked.ae`'s tensor encoding registry
(`register-tensor-encoding-verifier!`, `check-tensor-encoding!`) with one call in `builtin.ae`'s `parse-memref-or-tensor`
(TypeParser.cpp:430-434, the encoding's verifyEncoding at the type's parse), and the `requires` of the new files in
`dialects.ae`.

Measured: tier 2's diag judge whole over D-format5's list (`diag-all.tsv`, nothing recorded), through the guard, against
D-format5's final rows (`.tmp/df5/diag-rows-t2-final.edn`): the diag check 14:23:25Z-14:33:27Z (594 s), then the 2,661 sections whose path names GPU, gpu, DataLayout, DLTI, NVVM,
ROCDL or SPIRV again after its 7 regressions were fixed (e5325f7f5; 14:34Z-14:37Z), their rows put in place of the first
run's.

| tier 2, diag | D-format5 (0ed8026a3) | D-verify |
|---|---|---|
| pass | 5,523 | 5,867 |
| fail | 681 | 348 |
| refused | 1,181 | 1,174 |
| left | 1,286 | 1,282 |
| valid sections failing | 2 | 2 (the same) |

344 rows moved to `:pass`, none away: 333 from `:fail` (Shard 71, OpenACC 69, GPU 49, SparseTensor 42, NVGPU 36, Quant 19,
DLTI 17, MLProgram 13, Async 4, traits.mlir 5, DestinationStyleOpInterface 4, PDL 2, Shape 2), 7 from `:refused`
(PDL/invalid.mlir #15-#17, Shape/invalid.mlir #17, #18, #20, #21: an op the ODS half refused, now judged by its port) and 4
from `:left` (Interfaces/DataLayoutInterfaces/types.mlir #0-#3: verifyDataLayoutSpec's builtin-type checks). The first whole
run showed 7 regressions, each fixed before the final rows: LaunchFuncOp's kernel checked as a builtin function type where
MLIR asks FunctionOpInterface (GPUDialect.cpp:1405; `llvm.func` kernels, Conversion/GPUCommon/lower-launch-func-bare-ptr.mlir#0,
lower-launch-func-to-gpu-runtime-calls.mlir #0, #1, #3), a type held opaque taken for a builtin type in verifyDataLayoutSpec
(DataLayoutInterfaces/module.mlir#0, query.mlir#0: `!test.test_type_with_layout<...>`, whose DataLayoutTypeInterface is not
known here, so skipped), and the `index` entry's type unquoted (Diagnostics.cpp:72-74 quotes a type argument; types.mlir#0).


Rows a verifier cannot reach (each left, with its cause):
- OpenACC/invalid-cg.mlir#1, #2: parseProcessorValue's error (OpenACCCG.cpp:235-247), a parser's; the reader holds
  `#acc<par_dims[...]>` opaque.
- GPU/invalid.mlir#90: an ODS constraint's message, not a C++ verifier's; #102: KernelTableAttr::verify and then the generated
  parser's second error, the reader stopping at its first.
- PDL/invalid-types.mlir#0: RangeType::parse's error (PDLTypes.cpp:80-84), a parser's; the range type is held as
  `(opaque-type "pdl" "range<range<value>>")`.
- mlir-tblgen/attr-or-type-format.mlir#13, #17, #18, testdialect-attrdefs.mlir#1, types.mlir#68: the test dialect's attributes and types
  held as `opaque-attr` and `opaque-type`, their parsers' errors and the generated verify out of reach.

Cases and controls (format-test, 450 judgments, 387 before): `test/mlir/format-cases.edn`'s 27 `:verify` cases of D-verify (23
failing, one a port group, the message asm/verify-failure gives; 4 sections that verify) and 5 `:errors` cases (the types' and
attributes' verify at their parse), and `test/mlir/controls-format.edn`'s 31 controls of three new kinds: `:without-verifiers`
(the op's `:verify`, `:verify-regions` and `:verify-symbol-uses` taken away, its parser and printer kept: the case's message
must go; 20), `:without-attr-verifier` (a dialect's verifyOperationAttribute taken away; 3), `:without-def-verify`
(`attrs/*verify-defs*` false and verifyEncoding a no-op; 5), and a `_check` of each. D-format5's `_control/expects-off-acc-atomic`
became a `_check`: AtomicUpdateOp::verifyRegions is ported now, so its section prints generic with or without track M's
verifier, as MLIR's does.

Tier 2's round trip (D-format5's list, `.tmp/df/tier2.tsv`, nothing recorded; 78 s): pass 10,512 -> 10,478, error 453 -> 487,
fail 10 -> 10. The 34 rows that moved are sections that expect errors whose read now fails with MLIR's own error, as
mlir-opt's parser does at getChecked or parseTensorType (the round trip's "read error ... (the section expects errors)", 387
rows of it before): DLTI/invalid.mlir #5-#8, #21, #22; GPU/invalid.mlir #76-#78; Quant's 19 (invalid-quantile-types #0-#5,
parse-any-invalid #9, #10, parse-calibrated-invalid #4, #5, parse-uniform-invalid #13, #14, #25, #30-#32, #51-#53);
SparseTensor/invalid_encoding.mlir #8, #57, #58, #61-#63. The 66 other error rows are unchanged.

Core checks on the head, nothing recorded, all rc 0: ops-test 0 failing (1,810 ok; E1's `shard.grid` section case lost its
`@grid2(shape = [])`, which GridOp::verify rejects as Shard/invalid.mlir:3 expects, so that its control `mute-dimension-list`
judges a section that prints custom again; the `[]` spelling stays in `test.custom_dimension_list_attr`'s case), ops-test-e2
and ops-test-p 0 failing, `diag test` 108 of 108, format-test ok (450), roundtrip ok against `read-results.edn` (core tier
9,343 = 8,807 / 2 / 534, conversion 784 of 785, samples 10 of 10), print-check 181 of 184 (3 refused), `diag check --verify
expects valid` expects 2,265 pass, 0 fail, 458 left, valid 4,707 of 4,707, the oracle's pack, ingest, judge and judge
`--canonical` 5,983 pass, 1,540 expected-error, controls as they must; gate_key 7ba746101d6c14baf188.

23.1.7 against the pin: none found; every rule read from the pin's sources named above.

## What is left

- The dialects still outside the predicate table (x86, arm_sve, tosa and the rest: their sections
  `B/clean-with-refusals` in K's check; 7 valid sections with an ODS refusal). M4 took the last `:ods-refused`
  (test.fallthrough_br's successor predicates, 633-M22; arm_sme, 633-M21) and every leaf of the 27 dialects (728, none
  refused); until M3: 144 sections (633-M14, 633-M16).
- The C++ verifiers of the widened table that no section of the tier reaches (LinalgTransformOps.cpp's other verifiers,
  NVVM's ops without an invalid test) and those of the dialects M4 added (omp's are E1e's `omp_verify.ae`; acc's, shard's,
  arm_sme's, arm_neon's not ported); memref.transpose's (MemRef/invalid.mlir#16, still 633-M7's deferral); the dialects'
  verifyOperationAttribute beyond the five on E1g's registry (NVVM, ROCDL and Bufferization M's, LLVM and test E1g's:
  633-M24).
- The read level's rows M's ports move (`read-results.edn`, the coordinator's to re-record at M's merges: the board, M4 and
  M5): Dialect/LLVMIR/nvvm-target-invalid.mlir#1 (NVVMTargetAttr::verify at the parse, getChecked, as mlir-opt's), the one
  row that moves at M5. E1's control `mute-match-dims`, which M4's port of verifyStructuredOpPredicateOpTrait made `:same`, has
  its subject nested in transform.match.structured since M4 (the coordinator's call).
- No `:not-ported` and no `:reader-diverges` section at M5 (M3's 132, M4's 18: E1f's, F's and E1g's ports with M4's and
  M5's); no expects section fails since M6 (the two `:verifier-self-test` judged by their run's FileCheck, 633-M25).
- The ports' messages emitted at another op (E1e's API returns the message alone: `Dialect/Func/invalid.mlir#2`, `#3`, `#25`,
  `#26`, `IR/diagnostic-handler-verify-regex.mlir#2`; the check side takes E1f's maps since M3, 633-M15), InferTypeOpInterface's `failed to infer returned types`
  (`Dialect/Vector/invalid.mlir#24`, `#25`), SymbolUserAttrInterface's symbol uses.
- 633-M12 against D4's `verify-inherent-attrs` (board, 13:08:38Z: "take :at from the result as it is"): the two agree on a
  declarative op's dictionary and on a structured op's attribute read after its dictionary; for an attribute written in a
  structured op's first dictionary MLIR reports at attrsLoc (LinalgOps.cpp:326), where 633-M12 puts it and K's puts the op.
- The reader's divergences: none at M5 (M3's three pass: `Dialect/Linalg/elementwise/invalid.mlir#4`, `#5` by D3's
  `:mlir/more`, `Dialect/Linalg/invalid.mlir#181` by E1g's reader warnings, 633-M24).
- The asm result names in `block with no terminator, has OP` (DECISION 633-M5); the DICT of `invalid properties DICT for op
  NAME: ...`, the reader's properties with their defaults where MLIR prints the dictionary as written (633-M23).
- The custom ops the reader has no port of (none `:custom` at M5); a pass or translation section's diagnostics (458 `:left`
  at M5, ML7).
- Tier 2 (633-M26, 633-M27, nothing recorded): no false positive of the verifier on its valid sections; the ODS table's
  reach to its dialects (1,203 sections refused by the ODS half at b22c9de16, item 5, as M3 and M4 did for the core's); its
  C++ verifiers not ported: EmitC's (invalid_ops #48, #50, #65, #84; 633-M28 to come), WithPDLPatternsOp::verify
  (Transform/ops-invalid #12), OpenACC's, GPU's and SparseTensor's (the 14 `canonical (the section expects errors)` rows of
  the round trip). Not M's: test-cmath's `--irdl-file` (P7, on fa86498d6).
