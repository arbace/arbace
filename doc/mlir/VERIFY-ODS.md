# ODS's invariants: `arbace.mlir.verify-ods`

Queue 633, track K2: ML6's ODS half. Track M ports the verifier's structural half (`arbace.mlir.verify`, the walk, the
count and structural traits, the SSA checks) and the `expected-*` judge (`arbace.mlir.diag`); this half is what mlir-tblgen
generates from an op's ODS record: `verifyInvariantsImpl`, `verifyInherentAttrs`, the properties' conversion and the
declarative formats' type checks. It reads `mlir/ods.edn` (H's table) and evaluates each constraint through the predicate
table `mlir/preds.edn` (doc/mlir/PREDS.md: `use-expr`, `eval-expr` on `op-view`). Sources: the LLVM Project at
`llvm-project-23.1.5.src.tar.xz` (the pin of `test/mlir/corpora.edn`), cited by file and line below.

## 1. What is ported

`(verify-op OP [ALIASES])`: the op's `verifyInvariantsImpl` (OpDefinitionsGen.cpp:3864, `genVerifier`), in its order:

1. the properties' constraints (`genPropertyVerifier`; message OpDefinitionsGen.cpp:1045,
   `property 'X' failed to satisfy constraint: S`);
2. the attributes (`genAttributeVerifier`, :870). With properties (`usePropertiesForAttributes`, the default), each attribute of the op's
   metadata, sorted by name (`computeAttrMetadata`, :492, sorted at :547), that is required and absent:
   `requires attribute 'X'` (:966). Then each attribute's constraint in declaration order, when `canEmitAttrVerifier`
   holds: `attribute 'X' failed to satisfy constraint: S` (lib/TableGen/CodeGenHelpers.cpp:205-217);
3. the operands, then the results, group by group (`genOperandResultVerifier`, :3922). A group's size is checked against
   its kind (`operand group starting at #N requires 0 or 1 element, but found M`). With `AttrSized*Segments`, the
   segment sizes come from the size property; `verifyValueSizeAttr`'s messages are in `verify-trait`. Each value is checked
   against its type constraint: `operand #N must be S, but got 'T'` (CodeGenHelpers.cpp:193). The type is printed as
   mlir-opt prints it (aliases resolved, `arbace.repr.mlir.print`);
4. the `PredOpTrait`s: `failed to verify that S`;
5. the regions (:3996): `region #N ('name') failed to verify constraint: S`;
6. the successors (:4038): `successor #N ('name') failed to verify constraint: S`.

The messages are `'NAME' op ` followed by the generated text. The constraint's summary `S` is ODS's, as `mlir/ods.edn`
holds it.

The parse-time checks, which run in parse order (an op after the ops of its regions; the first failure ends the parse):

- `(verify-properties-conversion OP [ALIASES])`: `setPropertiesFromAttr` on an op written with `<{...}>` (Parser.cpp:1608
  for a generic op; :2199-2216 for a custom op once it is made, here a linalg structured op). Each inherent attribute is
  dyn_cast to its storage class; the first one that is not of that class fails:
  `invalid properties DICT for op NAME: Invalid attribute `X` in property conversion: VALUE`. The dictionary is printed
  sorted, with MLIR's float spelling (`2.000000e+00`, AsmPrinter's `printFloatValue` when six digits read back). A
  declarative format's `prop-dict` is not checked.
- `(verify-inherent-attrs OP [ALIASES])`: `verifyInherentAttrs` (OpDefinitionsGen.cpp:1711). Each inherent attribute of
  the dictionary, in sorted order, is checked against its constraint where mlir-tblgen emits a uniqued function for it.
  It applies to three dictionaries:
  - a generic op's dictionary when written without `<{...}>` (Parser.cpp:1592);
  - a declarative custom op's `attr-dict` (OpFormatGen.cpp:1637);
  - a linalg structured op's dictionary (LinalgOps.cpp:323, `parseCommonStructuredOpParts`), when written without
    `<{...}>`.
- `(verify-format-types OP [ALIASES])`: the declarative format's type resolution (OpFormatGen.cpp:1700-1724). Each
  variable resolved through a transformer (`TypesMatchWith`, ...) has its own type checked against its constraint:
  `'VAR' must be S, but got 'T'`. This message has no op prefix and is reported at the op's name. It uses D's
  `fmt/compile-format`.

The storage semantics: `setInherentAttr` dyn_casts a value to its storage class and silently drops it when the class
differs (`Operation::setAttrs`). So in a custom op's attribute dictionary (and a generic op's without `<{...}>`) an
attribute of the wrong class is absent to the verifier: `requires attribute 'X'` when it is required. A segment-size
attribute that is not a dense i32 array of the right size reads as zeros. `with-storage` applies this before the checks.

`(isolated? OP)`: IsolatedFromAbove, for the walk's scopes.

Each function returns nil (passes), a diagnostic `{:severity :error :at N :message M}` (`:at` the op's section offset,
`:mlir/at`), or a refusal `{:refused CLASS :why TEXT :at N :op NAME}`. A refusal is never a silent pass. Its classes:

- `:out-of-tier`: the op's dialect is outside the predicate table's dialects (`arbace.mlir.preds/table-dialects`: the 16
  core dialects, and since queue 633's M3 gpu, nvvm, rocdl, xevm, transform and test, doc/mlir/PREDS.md §8);
- `:not-in-table`;
- `:eval`: the predicate threw;
- `:alias`: an alias does not resolve;
- `:property`: a property whose interface value the table does not take (`arbace.mlir.preds/prop-interface-value`: since
  M3 every integer, bool, string, optional, array and enum property, an EnumPropWithAttrForm's attribute form too; an absent
  one its default when that is nullopt, an integer, an enum's flags 0 or an enum's case);
- `:storage`: an unknown storage class;
- `:structural`: the op's values do not fit its ODS groups, which is M's count traits.

`ALIASES` are the section's alias definitions (`section-aliases`); the types and attributes are resolved through them
before the checks.

### The call from M's verifier

M's `v/op-invariants-hook`, an atom `(fn [op-form def] -> nil or message)`, is called at OpInvariants' place, after the
count and structural traits and the required attributes. `verify-op` fits it: M plugs it in once both are merged, taking
`:message`, and must class a `{:refused ...}` as a refusal rather than a pass. `verify-trait` gives the `AttrSized*`
traits' messages; M keeps its own reading of them (IR/traits.mlir#51-#60).

Two positions the forms do not give yet, asked of D (decision 633-K9):

- `:mlir/prop-dict`: whether a custom op was written with `<{...}>`. Until then the dynamic var `*prop-dict-written?*`
  defaults to reading it from metadata, and the check binds a reading of the text.
- the `attr-dict`'s offset: verifyInherentAttrs reports there. Until then the diagnostic is at the op's name, which is
  the 2 wrong-line sections below.

## 2. The check

`bin/repr-mlir verify-ods check [--record]` (`make mlir-verify-ods`; `bin/lib/repr-mlir/verify-ods.bash`,
`test/mlir/verify_ods_check.ae`). It reads every section of `test/mlir/corpus-tier.tsv` and verifies it the way mlir-opt
does, with ODS's checks alone:

- the parse phase, as in §1;
- then the walk (lib/IR/Verifier.cpp's `verifyOnEntrance`/`verifyOnExit`):
  - the parser's top-level container comes first;
  - on entrance to each op: its `AttrSized*Segments` traits, then `verify-op`;
  - then its non-isolated ops, in pre-order; the first failure ends the op's scope;
  - at its exit, every IsolatedFromAbove op of its blocks, each a scope of its own, all of them.

A refusal counts as a pass for the walk, so the walk goes on. A diagnostic emitted after a refusal is marked as such:
MLIR may have stopped before it.

**The matcher (decision 633-K8).** The check has its own minimal matcher, `match` (SourceMgrDiagnosticVerifierHandler's
rules):

- a directive matches on the line, the kind, and the text: a substring, or `-re`'s regex with `{{...}}` parts;
- `@above`/`@below`/`@+N`/`@unknown` are handled;
- a directive may match several diagnostics.

M's `arbace.mlir.diag` was not merged when this was written. Cross-check: M's `diag/judge-section` (loaded from
mlir2-M-verify at 28859d469, not merged) was run on the same diagnostics for every A and C section that produced or
expected one. It agrees on all 255.

**The sets.**

| Set | Sections | Judged as |
|---|---|---|
| A | some expected error is ODS's: the words only mlir-tblgen writes, `must be S` or `'VAR' must be S` with S an ODS summary (or its start), `failed to verify that S` with S a PredOpTrait's summary, or a fragment of 16 or more characters of a summary | each such directive must be produced, and nothing unexpected |
| B | no directive, and the RUN lines need valid input (pass, parse-print, translation) | any diagnostic is a false positive |
| B2 | diagnostics and pass-diagnostics sections with no directive | any diagnostic is a false positive |
| N | in a file whose RUN line is under `not` | each diagnostic must agree with a CHECK line's text |
| C | the other sections with directives | informational: matched or not |

**The controls** (`test/mlir/controls-verify-ods.edn`). Each is judged by the check's own judge, and each must fail:

- `cross`: each matching A section's diagnostics are put at the lines of the next A section whose ODS texts are apart
  from its own (neither within the other), and judged against them;
- `shift`: each matching A section's diagnostics are moved one line lower;
- `addi-f64`: Arith/ops.mlir#0 (B, clean) with `@test_addi`'s i64 changed to f64. It must emit
  `'arith.addi' op operand #0 must be signless-non-zero-bitwidth-integer-like, but got 'f64'`;
- `cmpi-no-predicate`: a generic `arith.cmpi` without its predicate (`requires attribute 'predicate'`);
- `alloc-segments`: `memref.alloc` with `operandSegmentSizes = array<i32: 0, 0>` and one operand (`verifyValueSizeAttr`);
- `extf-attr`: `arith.extf` with `fastmath = 3 : i32` (the attribute constraint);
- `parse-time-hook-off` (queue 633, P10): Dialect/Vector/invalid.mlir#234 judged with the read's parse-time checks off
  (`*parse-time?*` false). It must lose its match; its positive half, the run's own verdict, must be `:match`.

The four text controls also check the positive half: the first diagnostic must be their `:expect`.

The check fails on any of:

- a false positive (B or B2 `:false-positive`, N `:disagrees-with-check`);
- a throw;
- a control that does not fail.

The results are compared byte for byte with `test/mlir/verify-ods-results.edn`. The record holds:

- the counts per set and verdict;
- the refusals per set and class;
- the dialects refused, counted per section;
- the false positives;
- each A section's verdict, with the texts when it is not a match;
- every C and N section that produced a diagnostic;
- the controls.

## 3. The results

The integration is mlir2-1208 at f841552a7 (D's engine, E1b, E2, F, H): 9,343 sections. 8,426 are read and judged; 917
the reader does not read (a custom syntax not ported, or a parse error).

| Set | Read | Verdicts |
|---|---|---|
| A (320) | 303 | **234 match**; 2 wrong-line; 67 refused (all `:out-of-tier`); 0 missing; 0 other diagnostic; 17 unread |
| B (5,494) | 5,095 | 4,300 clean; 795 clean with refusals; **0 false positives** |
| B2 (1,048) | 1,025 | 701 clean; 324 clean with refusals; **0 false positives** |
| N (70) | 67 | 7 agree with their CHECK lines; 60 clean; 0 disagree |
| C (2,403) | 1,928 | 6 matched; 13 unexpected; 1,909 none |

Notes:

- The 2 wrong-line sections are Vector/invalid.mlir#174 and #175. The text is right, but the attr-dict is on the
  next line, and verifyInherentAttrs reports at the attr-dict (633-K9).
- C's 13 unexpected are input MLIR rejects at parse time before any ODS check, and that the reader reads:
  - 11 are the formats' typed type parse, `invalid kind of type specified: expected builtin.vector, but found 'f32'`
    (`parseType<T>`, OpImplementation.h:1315): Vector/invalid.mlir#0, #18, #130; Tensor/invalid.mlir#50, #74, #75;
    llvmir-invalid.mlir#22, #24, #25, #26, #31. This is D's format engine;
  - 1 is Func/invalid.mlir#0's `constant ""`, the attribute kind's parse (D);
  - 1 is SCF/invalid.mlir#38's `expects different type than prior uses`, M's resolve stage, which precedes the
    verifier.
- The refusals are all `:out-of-tier`. The sections refusing an op, by its dialect: transform 896, nvvm 370, omp 213,
  test 73, gpu 57, xevm 26, rocdl 23, arm_sme 15, vcix 15, shard 10, arm_neon 8, nvgpu 2, tosa 2, shape 1, x86 1.

All six controls fail as they must. One run takes 75 s at 1.5 GB.

**D4 (queue 633, track D, 2026-12-08).** `verify-inherent-attrs` reports at the op form's `:mlir/attr-dict` (633-K9's second
position, given since D3) when the op was read by its declarative format; a generic op and a linalg structured op stay at the op
(the dictionary `written-dict` gives the latter also holds what its C++ parser reads after LinalgOps.cpp:327's check, linalg.reduce's
`dimensions`, which the verifier reports at the op: Linalg/invalid.mlir#71, #72 stay matches). Vector/invalid.mlir#174, #175 move
from wrong-line to match. `llvm-compatible-ptr-type?` (preds.ae) takes NVVM's `#nvvm.memory_space` as an LLVMAddrSpaceAttrInterface
memory space (NVVMOps.td:109): Target/LLVMIR/ptr.mlir#0, which D4's engine reads, was otherwise a false positive
(`'llvm.load' op result #0 must be LLVM type with size`); its control `load-ptr-generic-space` (a `#ptr.generic_space` pointer
loaded, which must be refused so) is the seventh. At `6d621e8ff` with D4: A 239 match, 0 wrong-line, 76 refused, 5 unread; B 0
false positives.

**M3 (queue 633, track M, 2026-12-08).** The predicate table maps the six dialects whose ops refused most (gpu, nvvm, rocdl,
xevm, transform, test; doc/mlir/PREDS.md §8), the property check takes every property's interface value by its type
(`pr/prop-interface-value`: an `int64_t` property sign-extended, OptionalProp's array of none or one, ArrayProp's elements; an
absent property its default when that is nullopt, an integer or an enum's flags 0), and a predicate's helper may emit its own
errors before the trait's (`pr/*emitted*`, bound while a PredOpTrait is evaluated; the failure's `:before`, which M's verifier
emits first: Bufferization/invalid.mlir#18-#23's `shapes do not match`, `element types do not match`). Recorded on
`mlir2-M-verify` over mlir2-1208 e3bde2a86 (127 s, 1.7 GB; the plain run on it the record's byte for byte, 109 s):

| Set | e3bde2a86's tree (the record of 1c80150ff) | M3 |
|---|---|---|
| A | 239 match, 76 refused, 5 unread | **309 match**, 6 refused, 5 unread |
| B | 4,548 clean, 942 clean with refusals, 3 unread | 5,154 clean, 337 clean with refusals, 3 unread; **0 false positives** |
| B2 | 715 clean, 327 clean with refusals, 5 unread | 1,038 clean, 5 clean with refusals, 5 unread; **0 false positives** |
| C | 6 matched, 1,443 none, 495 none with refusals, 1 unexpected, 451 unread | 6 matched, 1,903 none, 40 none with refusals, 1 unexpected, 451 unread |

(e3bde2a86's own record is older than its tree by D4's reads: B unread 4, B2 6, C 456; the coordinator's re-record at
1c80150ff gives the tree's.) The 6 refused A sections: IR/test-successor-verifier.mlir#2, #3 (`:parse`: test.fallthrough_br's
successor predicates, PREDS.md §8) and Target/LLVMIR/arm-sme-invalid.mlir#0-#3 (`:out-of-tier`, arm_sme). The sections refusing
an op, by its dialect: omp 339, shard 10, arm_sme 9, arm_neon 8, acc 4, test 4 (the two successor sections in A and B2), shape 2,
spirv 2, tosa 2, x86 2, nvgpu 2, arm_sve 1, async 1, bufferization 1 (B's `:eval`), ptr 1; gpu, nvvm, rocdl, transform, vcix
(its ops' leaves all in the table now) and xevm none. All seven controls fail as they must.

On mlir2-1208 53c87e7d9 merged (D5's reads; 128 s, 1.6 GB; the plain run the record's byte for byte): A 310 match, 6 refused,
4 unread (Vector/invalid.mlir#234 read and matched); B 5,157 clean, 337 clean with refusals, 0 unread; B2 1,043 clean, 5 with
refusals, 0 unread; N 7 agree, 64 clean, 1 unread; C 6 matched, 1,904 none, 40 none with refusals, 1 unexpected (SCF#38, as
before), 450 unread; 0 false positives; the seven controls fail. The merged reader reads IR/enum-attr-roundtrip.mlir#0's
test.op_with_enum_prop_attr_form_always, whose property is written in its enum's attribute form (`#test<enum first>`): the
property check takes it (EnumPropWithAttrForm's conversion, EnumAttr.td:631-644), which a first run on the merge refused
(`:property`). The same tree without M3 (the coordinator's record at mlir2-1208 01a2c9a45): A 240 match, 76 refused, 4 unread;
B 4,548 clean, 946 clean with refusals (that `:property` one among them); B2 716 clean, 332 with refusals; C 502 none with
refusals; 0 false positives.

**M4 (queue 633, track M, 2026-12-08).** The table maps arm_sme, arm_neon, shard, acc and omp too (PREDS.md §9), and a
successor's predicate sees the op's block (`:blocks-after` of the op view, from the section's forms bound as
asm/*verify-forms*, which the check now binds; DECISION 633-M22 of doc/mlir/VERIFY.md); genSuccessorVerifier's message is
`successor #N ('NAME') failed to verify constraint: ...` (CodeGenHelpers.cpp:246-247; the check had `('NAME)'`). Recorded on
`mlir2-M-verify` over mlir2-1208 92848aa8b (105 s, 1.75 GB):

| Set | 92848aa8b's record | M4 |
|---|---|---|
| A | 310 match, 6 refused, 4 unread | **316 match**, 0 refused, 4 unread |
| B | 5,157 clean, 337 clean with refusals | 5,483 clean, 11 clean with refusals; **0 false positives** |
| B2 | 1,043 clean, 5 clean with refusals | 1,045 clean, 3 clean with refusals; **0 false positives** |
| C | 6 matched, 1,832 none, 40 none with refusals, 1 unexpected, 522 unread | **11 matched**, 1,866 none, 1 unexpected, 523 unread |

A's six: IR/test-successor-verifier.mlir#2, #3 and Target/LLVMIR/arm-sme-invalid.mlir#0-#3 match. The sections refusing an op,
by its dialect: omp 339, shard 10, arm_sme 9, arm_neon 8, acc 4 and test 4 to none; x86 2, tosa 2, spirv 2, shape 2, nvgpu 2,
arm_sve 1, async 1, ptr 1 and bufferization 1 (B's `:eval`) left. C's one more unread is Dialect/LLVMIR/nvvm-target-invalid.mlir#1:
NVVMTargetAttr's verifier (M4's `verify_nvvm.ae`, registered with the attribute parser) rejects its `#nvvm.target<O = 4>` at
the read, MLIR's error there. C's five more matched are IR/invalid-properties.mlir#1-#5: the properties' convertFromAttribute
(`verify-properties-conversion`, after the attributes', in declaration order; DECISION 633-M23 of doc/mlir/VERIFY.md). N
unchanged (7 agree, 64 clean, 1 unread), other 8 none. The seven controls fail. Re-recorded at the merge of mlir2-1208
c80d119b1 (`4a7194a5a`; 99 s, 1.69 GiB): the same counts. Re-recorded at M5, on mlir2-1208 9b3c69451's merge (96 s, 1.69 GiB):
C 11 matched, 1,860 none, 1 unexpected, 529 unread, the rest as above; against 9b3c69451's own record (A 310 match, 6 refused;
C 1,826 none, 40 none with refusals, 528 unread: six sections from none to unread with mlir2-1208's merges since 92848aa8b)
the moves are M4's alone, and M5's dialect hooks on E1g's registry move none.

**The read through K's parse-time hook (queue 633, P10).** Since P9 the reader resolves the SSA names, so a section whose
first error in mlir-opt is a parse-time ODS check, made on an op before a later name error stops the parse, was read up to that
name error and left unread here. The check now reads as `diag check` reads (DECISION 633-M10): `read-section` binds
`chk/*parse-time*` with arbace.mlir.diag.check's hook installed as the reader's `g/op-parsed-hook`, so K's three parse-time checks
run on each op as the reader makes it, the first failure recorded and never thrown. When the read succeeds, the hook's record is
not used: `verify-section` makes the same checks in parse order from the forms, as before. When the read fails after a recorded
failure (a reader error or a custom op later in the section), mlir-opt stopped at that failure: it is the section's one diagnostic
(phase `:parse`, marked after a refusal when the hook met one first), judged against the directives. The controls' own texts are
read the same way. Re-recorded on mlir2-P-print at mlir2-1208 6f199686f (2026-12-09; 122 s): five A sections from `:unread` to
`:match`, each now giving mlir-opt's first error, which its directive expects:

| Section | Was unread at (the reader) | Now matched (K's parse-time check, mlir-opt's first error) |
|---|---|---|
| Dialect/Arith/invalid.mlir#36 | `expected operation name in quotes` | `'arith.cmpi'`'s `'lhs' must be signless-non-zero-bitwidth-integer-like` (format types) |
| Dialect/LLVMIR/invalid.mlir#124 | `custom op 'llvm.metadata' is unknown` | `'llvm.cmpxchg' op attribute 'access_groups' failed to satisfy constraint` (inherent attributes) |
| Dialect/Vector/invalid.mlir#161 | `custom op 'into' is unknown` | `'vector.maskedstore' op attribute 'alignment' failed to satisfy constraint` |
| Dialect/Vector/invalid.mlir#162 | `custom op 'into' is unknown` | the same |
| Dialect/Vector/invalid.mlir#234 | `use of value '%b' expects different type than prior uses` (P9's name error) | `vector.transfer_write`'s `'dest'` type check |

A 320 match (was 315 and 5 unread); nothing else moved; the eight controls fail as they must. The read level's round trip stays
without the hook (the coordinator, 2026-12-09; doc/mlir/OPS-P.md, "P9").

## 4. Decisions

- **633-K8 (taken): the matcher.** The check's own minimal matcher, cross-checked against M's on the 255 sections both
  judge; M's to replace it once merged, if the coordinator wants one.
  Replaced at queue 633's M2 (on `mlir2-M-verify`, the coordinator's request): `directives` is diag's computeExpectedDiags
  over the whole file (`d/compute-expected`, computed once per file and carried on its lines), those whose line is the
  section's; `text-matches?` is `d/match-expected?`. The record moved by two sections, `IR/diagnostic-handler-verify-regex.mlir#0`
  and `#1`, from `C/none` to `N/clean`: their directives' regexes are malformed (`{{{{}}`, `{{ {{(}} }}`), which
  computeExpectedDiags reports as the handler's errors and does not expect, so they have no directives, as in MLIR.
  Since M2 after D3 the section's directives are `d/section-expected`'s (DECISION 633-M11, doc/mlir/VERIFY.md): on a line two
  sections share (a split inside a line), those written in the section; the record did not move (re-recorded at `3cb1dbbb9`
  on mlir2-1208 6d621e8ff's merge, the same two sections' move against the head's record).
- **633-K9 (asked of D): two positions on the forms.** `:mlir/prop-dict`, and the attr-dict's offset. Until then the
  check reads the first from the text, and the second gives the 2 wrong-line sections.
- **633-K10 (taken in part at M3): widen the predicate table beyond the core dialects.** M3 widened it by the six
  dialects whose ops the diag check's sections refused (doc/mlir/PREDS.md §8), option (b). Over all 48 dialects of `mlir/ods.edn` the
  table would have 1,409 leaves, and today's translator maps 1,026 of them (operand, result and attribute uses: 10,891 of
  12,065). That would turn most of the 67 refused A sections and the 1,121 valid sections with refusals into checks.
  Options:
  - (a) widen now, with the unmapped leaves left as `:not-in-table` refusals;
  - (b) widen dialect by dialect, as the readers reach them.
- **633-K11 (taken): a refusal is a pass for the walk.** The walk goes on past a refusal, and a later diagnostic is
  marked, then judged `:refused` in A. Stopping at a refusal would hide every later check of the section.

## 5. What is left

- `prop-dict` formats' property conversion.
- The `<{...}>` of custom ops other than linalg's structured ones. Their C++ parsers call `parseOptionalProperties`;
  none are in the tier's A set.
- The C++ `verify()` methods: they are not ODS's, and run after `verifyInvariantsImpl`.
- The parse-time checks of attribute and type kinds (D's).

## 6. A format's own attribute written in the attr-dict (mlir-words-1224)

Built as main ruled, not ruled by the user. `arith.addf %a, %b {roundingmode = 9 : i32} : f32` verified, though 9 is no case of
Arith_RoundingModeAttr (ArithBase.td:180-195). The declarative parser checks all of `result.attributes`, the attr-dict's entries,
with `verifyInherentAttrs`, at the attr-dict (OpFormatGen.cpp:1630-1643). A format's own attribute is among them when the
attr-dict names it. `written-dict` left out every attribute the format reads, because the forms keep both kinds in `:props`. The
reader now records the names the attr-dict wrote (`asm/note-attr-dict-names!`, the form's `:mlir/attr-dict-names`), and
`written-dict` keeps those. The cases are test/mlir/verify_unit.ae's `ods-inherent-format-attr` (refused: `'arith.addf' op
attribute 'roundingmode' failed to satisfy constraint: Floating point rounding mode`, at 2:26) and
`ods-inherent-format-attr-case` (2 : i32, upward: verifies). Limit: when the format and the attr-dict both give the attribute,
the forms keep one value, and that value is the one checked.

The census page's other verifier row, sparse_tensor's `posWidth = 7`, is no gap. The type's parse refuses it ("unexpected
position bitwidth: 7", `attrs/sparse_tensor.ae`'s verify-encoding, as SparseTensorDialect.cpp:795-803). The page's probe had read
past the read's error.
