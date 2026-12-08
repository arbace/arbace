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
  read level reads it (the dialects' ports loaded); its reader error, else (with `--verify`) the verifier's diagnostics, judged
  by `diag/judge-section` against its own expected-* lines with the options of its file's RUN lines (`-allow-unregistered-dialect`,
  `--no-implicit-module`, `-verify-diagnostics=only-expected`, `--mlir-very-unsafe-disable-verifier-on-parsing`). Rows `[ID
  RESULT REASON CORPUS]` against `test/mlir/diag-results.edn` (`--record` rewrites the run corpora's rows), every non-pass in a
  class of `test/mlir/divergences-diag.edn`, the controls of `test/mlir/controls-diag.edn` failing as they must. A section of
  kind pass-diagnostics or translation that reads and verifies with no diagnostic is `:left` (its diagnostics are its
  passes', ML7's); a custom op the reader has no port of is `:custom`; a section that does not pass, where K's ODS half
  refused an op and no diagnostic was emitted before that refusal, is `:refused` (DECISION 633-M8, class `:ods-refused`).
  `--no-ods` runs the verifier without the ODS half (a measurement: the record is neither compared nor written). A section whose expected diagnostics all are the
  structural verifier's (`v/structural-message?`) and that does not pass fails the check unless its class is marked
  `:structural true` (`:structural-in-reader`, the three the reader owes). The reader's error is emitted with its notes: Parser.cpp's
  `Available dialects: ...` after `Dialect `d' not found for custom op`, and a reader's own `:mlir/notes` (`[[AT MSG] ...]`, AT a
  section offset).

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

The negative controls (`test/mlir/controls-diag.edn`, each subject passing first, each control failing):
- `swap-no-terminator`, `swap-dominance`, `swap-dominance-graph`, `swap-valid-invalid`: a section's expected-* lines judged
  against another section's emitted diagnostics;
- `drop-terminator`: `Dialect/Arith/canonicalize.mlir#0` with its first block's terminator removed gives `block with no
  terminator, has %0 = "arith.select"(...)`;
- `use-before-def`, `use-before-def-2`: `Dialect/Arith/canonicalize.mlir#0` and `#5` with a use moved before its definition give
  `operand #0 does not dominate this use`;
- `structural-rule`, `structural-rule-2`: `IR/invalid.mlir#26` and `IR/invalid-unregistered.mlir#1` judged against the classes
  without their `:structural` marks: the check's structural rule must report them;
- `bin/repr-mlir diag test`'s `verify control-swap` (one case's diagnostics as another's) and diag's own.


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

**DECISION 633-M7 (the classes).** A non-pass is classed by the stage that emitted the section's first diagnostic and the
first expected diagnostic left unproduced (the reason `STAGE: MESSAGE (at L:C) / not produced: TEXT`): `:reader-diverges` the
reader's errors that are not MLIR's (D's, F's: reported on the board), `:ods-invariants` an ODS invariant's message left (K's
633-K2), `:op-verifier` an op's own verifier's (`'NAME' op ...`), `:not-ported` any other verifier's (attributes', types',
properties', the test dialect's remarks). A deferred class takes a section whose walk went past the unported check and
reached a later structural one (`block with no terminator` after an op whose ODS check would have stopped the walk): the
first message is ours, the cause the missing check. The sections whose expected diagnostics are all structural are counted
apart (`v/structural-messages`), so a structural miss cannot hide in a deferred class.

## 23.1.7 against the pin

None found. The oracle host's LLVM 23.1.7 (`/usr/lib/llvm23/bin`) has no MLIR tool (no `mlir-opt`), so nothing of ML6 was run
against 23.1.7; every message and rule here is the pin's source (llvmorg-23.1.5), and the expected diagnostics are the pin's
tests'. `lib/IR/Diagnostics.cpp`, `lib/IR/Verifier.cpp`, `lib/IR/Dominance.cpp`, `lib/IR/SymbolTable.cpp` and
`lib/AsmParser/Parser.cpp` are what the 23.1.x point releases would have to change for a case to appear.

## What is left

- K's refusals (141 sections of `:ods-refused`): the predicates of the dialects outside K's tier (`:out-of-tier`: nvvm, test,
  transform, gpu, xevm, rocdl), K's to extend (633-K10); the predicates' helpers that emit their own errors (12 `:ods-invariants`,
  above).
- The positions the forms do not give (633-K9, asked of D): the attr-dict's offset, where `verifyInherentAttrs` reports
  (`parser.getCurrentLocation()` before `parseOptionalAttrDict`; `Dialect/Vector/invalid.mlir#174`, `#175`: the right text one
  line up), and `:mlir/prop-dict`.
- The dialects' own `verify()`s and `verifyRegions()`s (178 sections of `:op-verifier` at M2): the ports' `:verify` registrations.
- The format's typed type parse (7 `:format-type-parse`, D's).
- The reader's divergences new at M2 (11 of the 49, sections the reader reads since c561349be; D's): `Dialect/LLVMIR/invalid.mlir#16`
  (`invalid kind of type specified` without its `: expected builtin.function, but found '!llvm.ptr'`, and at the line's start),
  `Dialect/Linalg/transform-ops-invalid.mlir#9` (`expected SSA value or integer`), `IR/enum-attr-invalid.mlir#4`, `#5`, `#7`, `#8`,
  `#10`-`#12` (`invalid value for property value, expected a test enum`: an enum property's parse), `IR/invalid-custom-print-parse.mlir#0`,
  `#2` (`Failed parsing dimension list.`, a custom directive's error).
- The reader's divergences (49 `:reader-diverges` at M2, 3 `:structural-in-reader`), reported to D and F on the board at 10:46:19Z:
  Parser::emitError's step back at EOF, `successors in non-terminator` at the `[`, OpaqueAttr/OpaqueType's verify, the notes a
  reader error carries (`:mlir/notes`), AttrOrTypeFormatGen's `failed to parse X parameter`.
- The asm result names in `block with no terminator, has OP` (DECISION 633-M5).
- The custom ops the reader has no port of (52 sections `:custom` at M2); a pass or translation section's diagnostics (696
  `:left`, ML7).
