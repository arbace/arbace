# The declarative op format engine and the custom syntax framework (ML4, queue 633 track D): as built

Track D of queue 633 (MLIR burst 2, ML4: custom syntax) built two namespaces of repr/mlir: `arbace.repr.mlir.asm`, the custom syntax
API the hand ports code against (its contract and additions: doc/mlir/ASM-API.md), and `arbace.repr.mlir.format`, the declarative op
format engine: an op's `assemblyFormat`, read from `mlir/ods.edn` (doc/mlir/ODS.md), interpreted in both directions as the code
mlir-tblgen generates from it. `arbace.repr.mlir.dialects` loads every port (one line a namespace, each track its own). All sources are
at llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of `test/mlir/corpora.edn`), read line by line; there is no mlir-opt and no
mlir-tblgen here (the VM's LLVM 23.1.7 has `llvm-tblgen` only), so every behaviour is the pinned C++'s as read, proved by the corpus's
own texts.

## What was ported, from where (paths under `mlir/` at the pin)

| Arbace | the pinned source |
|---|---|
| `format.ae`: `lex-format`, `parse-element`, `parse-directive`, `parse-optional-group` | `tools/mlir-tblgen/FormatGen.cpp` (FormatLexer, FormatParser: literals, variables, directives, optional groups with anchors, `else`, `!`-inverted groups, `oilist`, `qualified`, `ref`, `custom<...>`, `prop-dict`, whitespace literals) |
| `verify-format`, `type-resolvers` | `tools/mlir-tblgen/OpFormatGen.cpp`: OpFormatParser::verify (attr-dict present, operand, result and region coverage, the type resolution from the traits SameOperandsAndResultType, SameTypeOperands, AllTypesMatch, TypesMatchWith/RangedTypesMatchWith/OptionalTypesMatchWith with their transformers, ShapedTypeMatchesElementCountAndTypes, buildable types (a variable-length entry by its base type's builder), InferTypeOpInterface) |
| `parse-with-format` and the `parse-*-el` functions | OperationFormat::genParser's code, interpreted: literals, enum attributes (`canFormatEnumAttr`, `parseOptionalKeywordOrString` and the enum's `symbolize`), attributes by storage type (`parseOptionalAttribute`'s overloads: ArrayAttr at `[`, StringAttr at a string, SymbolRefAttr at `@`; `parseCustomAttributeWithFallback` with the class's registered parser), types (`parseCustomTypeWithFallback`), operand lists, regions with SingleBlockImplicitTerminator's terminator, successors, `functional-type`, the segment sizes, `attr-dict` and `prop-dict`, optional groups and oilist clauses (tried in order), `custom<...>` through `register-directive!` |
| `printer-plan`, `gen-printer`, `print-instr` | OperationFormat::genPrinter: `shouldEmitSpaceBefore` and `lastWasPunctuation` decided once per format, as the generator decides them (an optional group's then-elements, then its else-elements), the elided attributes (defaults equal, unit anchors, the segment sizes), `printStrippedAttrOrType` (an alias stays the alias; a value of the class its registered stripped printer's text, else its text less `#dialect.mnemonic` or less `#dialect<mnemonic`/`>`), `printOptionalAttrDict` |
| `symbolize`, `stringify` | `tools/mlir-tblgen/EnumsGen.cpp`: the strToSym and symToStr functions (bit enums with their separator, groups printed first when `printBitEnumPrimaryGroups`, the all-bits-unset case) |
| `populate-defaults`, `default-text` | `tools/mlir-tblgen/OpDefinitionsGen.cpp`'s genPopulateDefaultAttributes (`Operation::create`, `lib/IR/Operation.cpp:70`): a non-optional DefaultValuedAttr the text left out takes its default, its constant builder evaluated for the shapes the table uses (integer, float, bool, string, unit, array, enum by its def's format, an attribute without parameters such as `#ub.poison`); a default the engine cannot evaluate refuses the op |
| `asm.ae` (the framework) | `lib/AsmParser/Parser.cpp` (`parseCustomOperation`, `parseCustomOperationName`, `parseSSAUse`, `parseFloatFromLiteral`, CustomOpAsmParser), `AsmParserImpl.h`, `AffineParser.cpp`, `include/mlir/IR/OpImplementation.h`, `lib/IR/AsmPrinter.cpp` (OperationPrinter: regions, blocks, `shouldAlwaysPrintBlockHeader`, `printCustomOrGenericOp`, `printFunctionalType`, `verifyOpAndAdjustFlags`), `include/mlir/IR/OpDefinition.h` (`printOpName`) |

## How a section is read and printed

- **Dispatch.** A custom op's name is resolved as `parseCustomOperationName` resolves it (a registered or ODS name; else the default
  dialect's prefix, the stack's top, `builtin` at the top level). Its parser is the registration's (`register-op!`), else the format
  engine's when the ODS record has an `assemblyFormat`. A name nobody knows fails as MLIR fails: `custom op 'X' is unknown` (with
  ` (tried 'func.X' as well)` when the default dialect made the name), or `` Dialect `foo' not found for custom op 'foo.X' `` when the
  dialect is not in the table; the three names TestDialect::getParseOperationHook parses and the test dialect's dynamic ops
  (`test.dynamic_*`) stay listed as custom. An op with a C++ format not ported, or whose format the engine refuses, stops the read:
  the section is listed with the reason (`custom C++: OP`, `custom format: OP: DETAIL`, `custom directive: OP: custom<NAME>`), never
  guessed.
- **The forms.** A custom op reads to the same `(op ...)` form its generic text gives (MLS4 (a)): ODS's attributes in `:props`, the
  others in `:attrs`, the defaults populated, enums stored as their attribute (an I64EnumAttr `1 : i64`, an EnumAttr
  `#arith.fastmath<none>`). Metadata, which equality ignores: `:mlir/form` (`:custom`, `:implicit` for a built terminator) and
  `:mlir/at` (the name token's section offset) on op forms, `:mlir/at` on SSA symbols.
- **Mode :full** prints each op as it was written: custom from its form through its printer, generic generically, a built op never.
  How each op was written is the layer's `:ops` string in pre-order (c, g, i); since `d931fd6ef` the printer looks it up by the op
  itself (its pre-order index, by identity), whatever order a printer visits the ops in.
- **The canonical print** (`canonical-text`): the ops read custom printed in their custom form, the others generic; an entry block's
  header only when OperationPrinter::printRegion's `shouldAlwaysPrintBlockHeader` holds (an empty block with print-empty-block, or
  arguments with print-entry-block-args); the whole section generic when an op fails verification (`verifyOpAndAdjustFlags`: a
  registration's `:verify`, or `asm/verify-hook`, track M's).
- **The read level's judges** (bin/repr-mlir roundtrip; doc/mlir/SPEC.md §7): mode :full byte for byte, the `.ae` read back, the
  generic print read again to the same forms, and the canonical print read again to the same forms. A canonical print whose re-read
  stops at an op the reader cannot take back (a stripped attribute whose class has no parser registered yet) is a custom row, not a
  failure.

## The spacing

The printer's spaces are OpFormatGen's, decided when the format is compiled: a literal is preceded by a space when
`shouldEmitSpaceBefore` says so (not after `(`, `[`, `{`, `<`; not before `)`, `]`, `}`, `>`, `,` after punctuation), a variable by
one unless the previous element was punctuation that suppresses it. One consequence is visible in the corpus: an operand list that
is empty still gets its space, so `tensor.from_elements : tensor<0xindex>` prints `tensor.from_elements  : tensor<0xindex>`, two
spaces, as mlir-tblgen's code prints it (`_odsPrinter << ' '; _odsPrinter << getElements();`); the test's CHECK line matches either,
FileCheck folding horizontal whitespace (test/mlir/format-cases.edn's `from-elements-empty`).

## What the engine refuses (each a `custom format: OP: DETAIL` row, never a guess)

- **ODS properties** (`the ODS properties NAME, ...`): `mlir/ods.edn` records a property's storage and default but not its `parser`,
  `optionalParser`, `printer`, `convertToAttribute` and `convertFromAttribute` code, nor its TableGen class (UnitProp, EnumProp,
  NamedEnumPropWithAttrForm, ...). The core tier's sections first blocked by one: llvm.getelementptr 99, affine.linearize_index 80,
  llvm.add 46, llvm.sub 10, llvm.shl 5, llvm.mul 4, llvm.trunc 3, the test dialect's property ops 19.
- **C++ result inference** (`the result types (inferReturnTypes in C++)`): vector.shuffle 40, bufferization.dealloc 26; a port registers
  it with `(format/register-infer-return-types! "OP" f)`.
- **Defaults the engine cannot build** (`the default value of NAME`): llvm.intr.dbg.value/declare's `locationExpr` 6, llvm.inline_asm 3.
- **Buildable types and transformers in C++** the engine does not evaluate (`the buildable type ...`, `the transformer ...`): the
  token types (test.token.*, llvm.intr.coro.suspend), `!llvm.metadata`, x86's mask vector, a few element-type casts (about 10).
- **Attribute and type classes with no parser registered** (`the attribute class C (dialect.mnemonic) has no parser registered`): an
  attribute written stripped inside an op's format whose AttrDef is not ported (F's).
- **`custom<NAME>` directives not registered** (`custom directive`): 370 sections in the merged measure, the OpenMP clauses (about
  250: PrivateReductionRegion, MapClause, ScheduleClause, ...), transform.sequence's SequenceOpOperands 36, shard's DimensionList 10,
  gpu.binary's OffloadingHandler 9.

## Decisions

**DECISION 633-D1 (the entry block's name; taken by D, the user may revisit).** MLIR's generic printer writes a label for every
region's entry block that it prints a header for (`^bb0(%arg0: i32):`), while a custom op's text names none (func.func's body). The
forms keep `nil` for an entry block the text does not label; the generic print invents `^bb0` (a name fresh in its region) where it
must print a header; the round trip's equality is taken up to the entry blocks' names (`asm/normalize`), which is sound because an
entry block has no predecessors and so its name is never referenced. Options: (a) as built; (b) the custom reader names the entry
block `bb0` as the printer would, and mode :full remembers that it was not written (a mark per region); (c) the generic print leaves
an unlabeled entry block unlabeled (not MLIR's generic text). Recommended (a): the forms say what the text said, the generic text is
MLIR's, and the one place the two differ is a name nothing can use.

## The unit cases and their controls (bin/repr-mlir format-test, make mlir-format-test)

`test/mlir/format_unit.ae` over `test/mlir/format-cases.edn`: 13 canonical cases (read custom, every judge of the section passing,
the canonical print equal to the pinned test's CHECK line: arith.cmpi, index_castui's unit keyword, truncf's optional rounding mode,
arith.constant's dense value, tensor.from_elements with two operands and none, tensor.extract, memref.store at rank 2 and 0 (a
TypesMatchWith transformer), ub.poison (a default without parameters), index.add, index.constant, test's oilist), 4 custom-generic
equivalences (arith.addi's populated overflowFlags, arith.cmpf's I64EnumAttr predicate and fastmath default, ub.poison's value, the
oilist's unit attributes), 6 of MLIR's messages (`expected string or keyword containing one of the following enum values` four ways,
`expected ':'`, `expected SSA operand`), each case citing its test at the pin; only ops whose formats need nothing of the other tracks'
ports, so the engine is tested alone. The negative controls, as data in `test/mlir/controls-format.edn` (each `_control/` must fail,
each `_check/` hold, else the verb fails): a canonical print against another case's text; a custom text's forms against another
case's generic text; populateDefaultAttrs switched off (the custom and generic forms must then differ, twice); shouldEmitSpaceBefore
forced true or false (the canonical print must then differ from the CHECK line, three times); SameOperandsAndResultType stripped from
arith.addi's record (the engine must refuse it), against IsCommutative stripped (must still pass); CmpIPredicate's `slt` and `sgt`
exchanged in stringify (the canonical judge must fail). All pass on the branch and in the merged tree; `bin/repr-mlir asm-test`
(the API's unit cases with a toy dialect) passes in both too.

## Measured (the core tier's 9,343 sections, with the samples; `bin/repr-mlir roundtrip core-tier samples` through the guard)

| tree | pass | read, a judge failing | rejected as the section expects | read errors not expected | still custom |
|---|---|---|---|---|---|
| D alone (`3ea31b2cc`, the integration's base table) | 284 | 0 | 78 | 0 | 8,981 (func.func the first blocker of 7,190) |
| D with the integration (`cc1f463f9`: E1 merged) | 4,546 | 3 | 271 | 0 | 4,523 |
| D, the integration (E1, E2, H, K) and F (`811a3bf1a`) merged | 7,173 | 13 | 375 | 16 | 1,766 |

Wall time 20 s alone, 87 s merged (one process, 4 threads); peak RSS 1.12 GB alone, 1.75 GB merged. In the merged tree the first
blockers left: transform.named_sequence 893 (C++: function_interface_impl's parseFunctionOp and printFunctionOp, which E1 ported for
func.func), gpu.warp_execute_on_lane_0 84 (C++), the OpenMP directives about 250, the property ops above about 250, vector.shuffle 40
and bufferization.dealloc 26 (inferReturnTypes), transform.sequence's directive 36; no E1 or E2 C++ op is a first blocker any more.

## Left, and where the next burst starts

1. ODS properties in formats: track H's table to record, per property constraint, its `parser`, `optionalParser`, `printer`,
   `convertToAttribute`, `convertFromAttribute` and base property class; the engine then follows OpFormatGen's genPropertyParser (an
   optional group anchored on a property with a default and an optional parser), the printer's `getPrinterCall`, and the forms of
   `getPropertiesAsAttr` (every property present, a UnitProp `false` as a BoolAttr, an EnumProp as its IntegerAttr). About 250
   sections.
2. Operation::create's defaults in the generic read too (a generic op that leaves out a DefaultValuedAttr has it in MLIR's memory):
   the populated keys marked in metadata so that mode :full prints the generic op as written.
3. The OpenMP clauses' directives (`OpenMPDialect.cpp`), transform.named_sequence and transform.sequence, gpu.warp_execute_on_lane_0.
4. The own-verdict level (the tests that run `mlir-opt -mlir-print-op-generic` with no pass, their CHECK lines against our generic
   print by arbace.filecheck) was not built in this burst.
