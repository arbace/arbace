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
| `props.ae` (queue 633, D2) | `include/mlir/IR/Properties.td` (Property, UnitProp, BoolProp, IntProp, StringProp, DefaultValuedProp, ConfinedProp), `include/mlir/IR/EnumAttr.td` (EnumProp, EnumPropWithAttrForm, NamedEnumProp, NamedEnumPropWithAttrForm), `include/mlir/IR/ODSSupport.h` and `lib/IR/ODSSupport.cpp` (convertFromAttribute/convertToAttribute's overloads), `tools/mlir-tblgen/EnumsGen.cpp` (the enums' FieldParser and its `std::optional` variant), `lib/AsmParser/AsmParserImpl.h` (parseOptionalIntegerAndCheck) |
| the property elements of `format.ae` | `tools/mlir-tblgen/OpFormatGen.cpp`: genPropertyParser (:1213), the elided unit anchor (:1452, :877), the oilist's unit properties, genNonDefaultValueCheck on properties (:1987-2030), genPropDictPrinter (:2031), `setPropertiesFromParsedAttr` (:1284: the prop-dict's properties, then its attributes, then `unknown key` from OpState::parseProperties); `tools/mlir-tblgen/OpDefinitionsGen.cpp`'s getPropertiesAsAttr, initProperties and setPropertiesFromAttr (every property in the forms, a missing one at its storage's initial value) |
| `ops/infer.ae` (queue 633, D2) | `lib/Dialect/Vector/IR/VectorOps.cpp:3341` (ShuffleOp::inferReturnTypes), `lib/Dialect/Bufferization/IR/BufferizationOps.cpp:923` (DeallocOp::inferReturnTypes) |
| `asm.ae` (the framework) | `lib/AsmParser/Parser.cpp` (`parseCustomOperation`, `parseCustomOperationName`, `parseSSAUse`, `parseFloatFromLiteral`, CustomOpAsmParser), `AsmParserImpl.h`, `AffineParser.cpp`, `include/mlir/IR/OpImplementation.h`, `lib/IR/AsmPrinter.cpp` (OperationPrinter: regions, blocks, `shouldAlwaysPrintBlockHeader`, `printCustomOrGenericOp`, `printFunctionalType`, `verifyOpAndAdjustFlags`), `include/mlir/IR/OpDefinition.h` (`printOpName`) |

## How a section is read and printed

- **Dispatch.** A custom op's name is resolved as `parseCustomOperationName` resolves it (a registered or ODS name; else the default
  dialect's prefix, the stack's top, `builtin` at the top level). Its parser is the registration's (`register-op!`), else the format
  engine's when the ODS record has an `assemblyFormat`. A name nobody knows fails as MLIR fails: `custom op 'X' is unknown` (with
  ` (tried 'func.X' as well)` when the default dialect made the name), or `` Dialect `foo' not found for custom op 'foo.X' `` when the
  dialect is not in the table; the three names TestDialect::getParseOperationHook parses, the test dialect's dynamic ops
  (`test.dynamic_*`), and what mlir-opt registers outside the table (`mlir/ods.edn` reads mlir/include and test/lib/Dialect/Test:
  the transform dialect's test extension, 53 ODS ops of test/lib's TestTransformDialectExtension.td, TestTilingInterfaceTransformOps.td
  and TestTransformsOps.td and two C++ ops, test.manual_cpp_op_with_fold, the dialects test_dyn and test_irdl_to_cpp) stay listed as
  custom (`custom: OP`). A dialect an `--irdl-file` loads at run time is not known here (no core-tier file does). An op with a C++
  format not ported, or whose format the engine refuses, stops the read:
  the section is listed with the reason (`custom C++: OP`, `custom format: OP: DETAIL`, `custom directive: OP: custom<NAME>`), never
  guessed.
- **The forms.** A custom op reads to the same `(op ...)` form its generic text gives (MLS4 (a)): ODS's attributes in `:props`, the
  others in `:attrs`, the defaults populated, enums stored as their attribute (an I64EnumAttr `1 : i64`, an EnumAttr
  `#arith.fastmath<none>`). Metadata, which equality ignores: `:mlir/form` (`:custom`, `:implicit` for a built terminator) and
  `:mlir/at` (the name token's section offset) on op forms, `:mlir/at` on SSA symbols. Every ODS property is in `:props` as
  getPropertiesAsAttr gives it (one the text left out at its storage's initial value), and since D2 a registered op read generic
  holds the same defaults (DECISION 633-D4; `:mlir/populated` names the keys the read added).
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
  failure. The canonical judge's equality is also taken up to the defaults the printer elides (DECISION 633-D2).
- **The builtin integer attribute** checks what Parser::parseDecOrHexAttr checks (AttributeParser.cpp:361-444, buildAttributeAPInt):
  the range of the type's width (index 64), a positive signed or index value without the sign bit, a negative one whose negation
  sets it (so `-0` is refused, as there), no negative literal of an unsigned type, no decimal literal of a float type (also a type
  after `:`); the core tier's 31 sections of IR/invalid-builtin-attributes.mlir and IR/attribute.mlir that expect these messages
  now fail with them.

## The spacing

The printer's spaces are OpFormatGen's, decided when the format is compiled: a literal is preceded by a space when
`shouldEmitSpaceBefore` says so (not after `(`, `[`, `{`, `<`; not before `)`, `]`, `}`, `>`, `,` after punctuation), a variable by
one unless the previous element was punctuation that suppresses it. One consequence is visible in the corpus: an operand list that
is empty still gets its space, so `tensor.from_elements : tensor<0xindex>` prints `tensor.from_elements  : tensor<0xindex>`, two
spaces, as mlir-tblgen's code prints it (`_odsPrinter << ' '; _odsPrinter << getElements();`); the test's CHECK line matches either,
FileCheck folding horizontal whitespace (test/mlir/format-cases.edn's `from-elements-empty`).

## Properties (queue 633, D2): as built

**The table.** `arbace/mlir/ods.ae` records, for each property constraint of `mlir/ods.edn` (`:kind :prop`), the Property
record's code as TableGen resolves it: `:parser`, `:optional-parser`, `:printer`, `:convert-to-attribute`,
`:convert-from-attribute`, `:storage-type`, `:interface-type`, `:default-value`, `:storage-default` (storageTypeValueOverride),
`:base-property`, the enum's `:enum`, `:mnemonic` and `:attr-form` (EnumProp and its kin), `:store-in-custom-attribute`, and
`:classes`, the record's TableGen superclasses (doc/mlir/ODS.md). `bin/repr-mlir ods gen`, `ods check` and `ods oracle` agree byte
for byte with the table regenerated on the branch.

**The families** (`arbace.repr.mlir.props`). A property is interpreted only when its code is its family's own, text for text
(whitespace aside), so nothing is guessed from a name: UnitProp (`unit`/`unit_absent`; its attribute a UnitAttr when true, a
BoolAttr `false` when false), BoolProp (an integer read through parseInteger, `true`/`false` too; printed `true`/`false`; a BoolAttr),
IntProp of ODSSupport's four storages (`int64_t`, `int32_t`, `int8_t`, `uint8_t`: parseOptionalIntegerAndCheck's range,
`integer value too large`; an IntegerAttr of the width), StringProp (parseOptionalString, printString; a StringAttr), EnumProp and
EnumPropWithAttrForm (EnumsGen's FieldParser, its `std::optional` variant for an optional parse, their messages with the allowed
keywords; the attribute an IntegerAttr of the enum's width, `static_cast` of the underlying type), NamedEnumProp and
NamedEnumPropWithAttrForm (`mnemonic<...>`), and DefaultValuedProp and ConfinedProp of them (which copy their base's code; the
default evaluated by the family's own literal rules). An ArrayProp, an OptionalProp, a property with code of its own, a
storageTypeValueOverride or a default the family cannot read is refused by name.

**The engine.** A property variable parses with genPropertyParser's code (the property's parser, then `invalid value for property
NAME, expected SUMMARY` when it fails) and prints with the property's printer; an optional group anchored on a property, or
starting with one, takes the property's optional parser (only when the property has a default and an optional parser, as
OpFormatGen requires); a UnitProp anchor that is not the group's first element is elided and set to true when the group is
taken (OpFormatGen.cpp:1452); an oilist clause's unit property likewise; genNonDefaultValueCheck compares a property with its
default value. `prop-dict` reads a dictionary of the properties the format does not print, then the attributes, and fails on a
key neither names (`invalid properties {...} for op NAME: unknown key '"KEY"' when parsing properties dictionary`, at the op, as
OpState::parseProperties says); its print lists the properties not printed elsewhere and not at their default. `attr-dict` holds
no pure property. The forms hold every property (getPropertiesAsAttr), a property the text left out at its storage's initial
value (initProperties: the default value, else the value-initialized storage), so a custom text and its generic print read to
the same forms: `llvm.getelementptr inbounds|nuw %p[1]` holds `noWrapFlags = 7 : i32`, `llvm.add %a, %b overflow<nsw, nuw>`
`overflowFlags = 3 : i32`, affine.linearize_index without `disjoint` `disjoint = false`.

**The canonical judge** compares properties as read (DECISION 633-D3, withdrawn).

**Operation::setAttrs.** An inherent attribute written in the attribute dictionary goes to the properties over what the parser
set (setInherentAttr), with no duplicate error (MLIR checks the attributes alone, Parser.cpp:1659); the segment sizes'
setInherentAttr ignores an array of another length than the properties', so `omp.target ... {operandSegmentSizes = array<i32:
0,0,3,0,0,0,0,0,0,0,0,0,0,0>}` (14 sizes of 15, Dialect/OpenMP/ops.mlir:2417) keeps the computed sizes (cases
`segment-sizes-other-length`, `segment-sizes-same-length`).

**inferReturnTypes.** `ops/infer.ae` ports ShuffleOp::inferReturnTypes (the mask's length, at least 1, then v1's trailing
dimensions, its element type; `expected vector type` when v1 is not a vector) and DeallocOp::inferReturnTypes (an `i1` per
retained memref, the third operand segment); a v1 given by a type alias is refused.

## The reader's diagnostics (queue 633, D3): as built

Track M's `bin/repr-mlir diag check` judges the reader's error against each section's `expected-*` lines; D3 takes the reader's
divergences M classed `:reader-diverges` and `:structural-in-reader` (board, 10:46:19Z) and K's 633-K9. Each is a port, at the pin:

| MLIR | here |
|---|---|
| Parser::emitError(message), Parser.cpp:192: at EOF one character back | `lex/fail!`'s default place |
| Parser::emitError(loc, message), Parser.cpp:240: abandoned when the current token is an error (the lexer reported it) | `lex/fail!`: the lexer's error stands |
| Parser::emitWrongTokenError, Parser.cpp:254, findCommentStart :204 | `lex/wrong-token!` (blank lines and line comments backed over) |
| Diagnostic::attachNote; parseFloatFromIntegerLiteral's note, Parser.cpp:432 | `:mlir/notes [[AT MSG] ...]` in the error's ex-data |
| a caller's error after a callee's failure (AttrOrTypeFormatGen.cpp:193 `failed to parse X parameter 'Y' which is to be a `T``, :535 `expected a parameter name in struct`) | `:mlir/more [[AT MSG] ...]` (`lex/more-errors`), attrs.ae's parse-var! and struct keys |
| OpFormatGen.cpp:547 propertyParserCode's `invalid value for property X, expected SUMMARY` at the property's start; AffineParser.cpp:277 `missing operand of negation`; LinalgOps.cpp:4964 `expected operation 'kind' attribute` | `:mlir/more` through `asm/more-errors` (the `custom op` prefix as CustomOpAsmParser::emitError gives it), affine.ae, ops/linalg.ae |
| parseExtendedAttr/Type's resetToken(curLexerPos) after the dialect's parse, failed or not (DialectSymbolParser.cpp:279) | builtin.ae's parse-extended: the lexer after the symbol when its dialect's parser fails, so the caller's error is at the next token |
| parseGenericOperationAfterOpName's `successors in non-terminator`, Parser.cpp:1441 (mightHaveTrait<IsTerminator>) | generic.ae at the `[`; `asm/might-be-terminator?` |
| OpaqueAttr::verify, OpaqueType::verify (BuiltinAttributes.cpp:432, BuiltinTypes.cpp:314) through getChecked | builtin.ae's opaque symbols under `*allow-unregistered-dialect*` false |
| parseDenseElementsAttrTyped, AttributeParser.cpp:965 (shaped, static, convertFromAttribute of the builtin element types) | builtin.ae's type-first `dense<...>` |
| SparseElementsAttr::verify, BuiltinAttributes.cpp:1594 | builtin.ae's `sparse<...>` (a static builtin type, integer indices) |
| the typed parses: parseType<T>, parseCustomTypeWithFallback<T> (OpImplementation.h:1300-1360), parseAttribute<A>, parseCustomAttributeWithFallback<A> (:1015-1135), parseOptionalAttribute<A> (:1167) | format.ae's `type-isa`, `attr-isa`, `check-type-kind!`, `check-attr-kind!`; the functional-type directive's `expected builtin.function, but found 'T'` at the type's start |
| OpFormatGen.cpp:1630 attr-dict's `loc`, LinalgOps.cpp's attrsLoc; parseCustomOperation's setPropertiesFromAttribute after a parser set propertiesAttr (Parser.cpp:2199) | `:mlir/attr-dict AT`, `:mlir/prop-dict AT` on the op form (633-K9) |
| CustomOpAsmParser::emitError's `custom op 'NAME' ` on what an attribute or type emits when it parses itself through the op's parser (parseCustomAttributeWithFallback, parseCustomTypeWithFallback), none through a dialect symbol's CustomDialectAsmParser | `l/*op-asm-parser*` bound by the format engine around a class parser, unbound by parse-extended; attrs.ae's emitError and chained errors |
| OpAsmParser::parseCustomOperationName, parseGenericOperationAfterOpName (P's request) | `asm/parse-custom-operation-name`, `asm/parse-generic-operation-after-op-name` |

The kind checks decide only where the forms tell: a builtin form against a builtin class, any builtin form against a dialect's
class and any dialect form against a builtin one, a dialect symbol against its dialect's class by its mnemonic; an unported
symbol against its own dialect's class, or an interface a dialect type may implement, is not checked (DECISION 633-D6).

The unit cases (asm-test, test/mlir/asm_unit.ae): 24 errors (the message, line, column, notes and chained errors of each), 5 reads
(a terminator's successors, the opaque symbol with the option, the custom name with and without a prefix, the generic tail), 4
metadata cases (633-K9), and 4 controls: case 0's error against case 3's expectation, case 4 read with the option, case 6 without
its notes, the attr-dict's place against the op's (each must fail).

Measured (through the guard; the diag check on a scratch merge of this branch and `mlir2-M-verify` 45ff636c6, `bin/repr-mlir
diag check --verify expects`, 2,723 sections): before D3 618 pass, 57 `:reader-diverges`, 3 `:structural-in-reader`; with D3's
reader 647 pass, 44 and 2; with M's check also taking D3's options (DECISION 633-D5: `*allow-unregistered-dialect*` from the RUN
lines, `:mlir/more` emitted after the first error, verify-ods' three parse-time checks as `g/op-parsed-hook`; a scratch patch,
M's to adopt) 713 pass, 20 and 0 (`:ods-invariants` 275 to 237). The 20 left: LLVMIR/invalid#33, #35 (E1's chained error is
`:mlir/also`), Vector/invalid#174, #175 (verify-inherent-attrs at the op, `:mlir/attr-dict` is MLIR's place: K's), test dialect
ops not ported (eight transform tests, invalid-custom-print-parse#0, #2), Linalg/elementwise#4, #5 and
transform-ops-invalid#9 (their ops' parsers), Linalg/invalid#181 (a warning), invalid-builtin-attributes#69 (the split: the
marker in the middle of line 532 ends #69 and starts #70, line 534's expectation is #70's); Vector/invalid#136 passed once the
prefix row above was in (the last measure, b402ae39f: 714 pass, 19 `:reader-diverges`). The roundtrip core tier gives 8,800 pass, 0 unclassed, samples 10 of 10: the 12
sections that leave `pass` (Dialect/Func/invalid#0, Tensor/invalid#50, #74, #75, Vector/invalid#0, #18, #130,
Target/LLVMIR/llvmir-invalid#22, #24-#26, #31) expect errors and are now read errors with mlir-opt's message, which M's check
passes. `test/mlir/read-samples.mlir#3`'s `dense<tensor<2xi32> : [1, 2]>` was invalid (IntegerType::convertFromAttribute
takes an IntegerAttr of its own type, an untyped literal is i64): written `[1 : i32, 2 : i32]`.

**DECISION 633-D5 (the reader's options and the parse-time checks; taken by D in D3, the user may revisit).** Two of MLIR's
parse-time diagnostics depend on what the run loads: OpaqueAttr/OpaqueType::verify on mlir-opt's -allow-unregistered-dialect,
and the generated parsers' verifyInherentAttrs, genParserTypeResolution's constraint checks and setPropertiesFromAttribute on the
ODS predicates (track K's verify-ods). Options: (a) as built: the reader keeps its default behaviour (`*allow-unregistered-dialect*`
true, `g/op-parsed-hook` nil), the checks that know the run (M's diag check, which knows the RUN lines and loads verify-ods) bind
the option and set the hook; the hook runs once the op is read (after its trailing location), so an error later in the same op's
own text is reported first where MLIR would report the attr-dict's (no such section in the core tier's `:reader-diverges`);
(b) the reader requires verify-ods and runs its checks at their own places in the parse (the format engine after the attr-dict):
exact, but every read (the roundtrip, the bytecode, the printers) pays for the predicates and depends on K's table; (c) leave them
to the verifier after the read: the sections whose reader stops later (a missing `}` after the op, an unknown op) keep reporting
the later error. Recommended (a).

**DECISION 633-D6 (the typed parses' kind checks where the forms do not tell; taken by D in D3, the user may revisit).** An
attribute or type the reader keeps opaque (its dialect's syntax not ported), or a dialect type against an interface class
(FloatType, ShapedType), cannot be told to be or not to be of the class. Options: (a) as built: not checked (the read goes on as
before D3); (b) refuse the op (listed `custom format`), losing sections that read today; (c) assume it is not of the class (false
errors). Recommended (a).

## The engine's remaining refusals (queue 633, D4): as built

D4 takes the 36 core-tier sections the engine still refused at `6d621e8ff` (P's count, 13 print-check files) and K's place for
the inherent attributes. Each is a port at the pin; what is not ported is refused by name, as before.

| MLIR | here |
|---|---|
| a type without a TypeDef as a buildable type: GPUDialect::printType (GPUDialect.cpp:384: AsyncTokenType `!gpu.async.token`, NamedBarrierType, the three sparse handles), LLVMTypes.h's DEFINE_TRIVIAL_LLVM_TYPE (`!llvm.void`, `!llvm.label`, `!llvm.metadata`), builtin's TokenType (`token`) | format.ae's `handwritten-types` and `builtin-type-classes` |
| builderCalls: `getIntegerType(N, /*isSigned=*/true)` (`siN`), `LLVMStructType::getLiteral(ctx, {...})`, `RankedTensorType::get({ShapedType::kDynamic}, E)`, `pdl::RangeType::get(E)` (RangeType::print, PDLTypes.cpp: `!pdl.range<M>`), a trailing `;` | format.ae's `build-type` |
| TypesMatchWith's transformers: `pdl::RangeType::get($_self)` (pdl_interp.extract, pdl.types' builder), SMT's `cast<ArrayType>($_self).getRangeType()` and `getDomainType()` (smt.array.broadcast, smt.array.select), `cast<SMTFuncType>($_self).getRangeType()`/`getDomainTypes()` (smt.apply_func; the function type read from its parameters or from its opaque text, SMTTypes.td's format), `PtrMetadataType::get(cast<PtrLikeTypeInterface>($_self))` (ptr.get_metadata: `!ptr.ptr_metadata<T>`, PtrDialect.td:103), Async's `::llvm::cast<ValueType>($_self).getValueType()` (async.runtime.load/store, on `!async.value<T>` as P2's attrs/async.ae structures it: P's 13:14:37Z note; until that merge the opaque text is refused), x86's `VectorType::get({shape[0]}, i1)` mask | format.ae's `apply-transformer*` |
| inferReturnTypes: DistinctObjectsOp (MemRefOps.cpp: the operands' types), PtrAddOp (PtrDialect.cpp: the base's type, a scalar base over a shaped offset the offset's shape of the base, `the shaped containers type must match`, `shapes of base and offset must match`), BVConstantOp (SMTOps.cpp:22: the value's type), ConcatOp (SMTOps.cpp:174: `!smt.bv<W1+W2>`), LocalOp and LocalGetOp/LocalTeeOp (WasmSSAOps.cpp: `!wasmssa<local ref to T>`, its element type) | `ops/infer.ae` |
| Properties.td's ArrayProp, IntArrayProp and OptionalProp (:458, :580, :603) | `arbace.repr.mlir.props`' families `:array`, `:int-array`, `:optional` |
| Tosa_I32Enum<...> of TOSA's EnumAttrs (TosaOpBase.td:228): an anonymous EnumInfo no def names | `arbace/mlir/ods.ae`'s `anonymous-enums`: `mlir/ods.edn`'s `:enums` (DECISION 633-D7) |
| OpFormatGen.cpp:1630: a declarative format's verifyInherentAttrs reports at the attribute dictionary | `arbace.mlir.verify-ods/verify-inherent-attrs` at `:mlir/attr-dict` for an op read by its format (K's file); a generic op and a linalg structured op at the op (the dictionary K gives the latter also holds what its C++ parser reads after LinalgOps.cpp:327's check: linalg.reduce's `dimensions`, Linalg/invalid#71, #72, reported by the verifier at the op) |
| isCompatiblePtrType (LLVMTypes.cpp:750): an LLVMAddrSpaceAttrInterface memory space | K's `llvm-compatible-ptr-type?` (`arbace/mlir/preds.ae`) takes NVVM's `#nvvm.memory_space<S>` (NVVMOps.td:109) besides `#llvm.address_space`: Target/LLVMIR/ptr.mlir#0's `!ptr.ptr<#nvvm.memory_space<global>>`, read since D4, was verify-ods' one false positive |

**The array and optional properties.** A wrapper is interpreted when its code is Properties.td's template instantiated with
its element's code, text for text (`array-code`, `optional-code`: `_makePropStorage`, the element's parser, optional parser,
printer and conversions substituted as TableGen substitutes them), so nothing is taken from the name. The element is the
record the key names (`ArrayProp<NonNegativeI64Prop>`); an application the table does not list because only another uses it
(`IntProp<"int8_t">`, `DefaultValuedProp<I64Prop, "0">`, `ArrayProp<I32Prop>`) is made from its own template; a def that
does not spell its element (`def AlignmentProp : OptionalProp<I64Prop>`, PtrOps.td:25) takes the table's records of the
element's storage type whose instantiated template is its code, when they all have one family (ConfinedProp's predicates
change neither), else it is refused. Their semantics: ArrayProp parses `[e, ...]` with its element's parser
(parseCommaSeparatedList Square; the optional parser OptionalSquare: nothing without `[`), prints `[e, ...]` with its
element's printer, and its attribute is an ArrayAttr of the elements' (IntArrayProp's a DenseI64ArrayAttr/DenseI32ArrayAttr,
ODSSupport's convertToAttribute); OptionalProp delegates to its element's optional parser when the element has one and no
default (`none` or the element; a delegated parser that finds nothing fails with no diagnostic of its own, so the
property's `invalid value for property X, expected optional T` stands alone), else `none` | `some<P>` (`expected 'none' or
'some<prop>'`); its attribute is `[]` or `[a]`, its default `std::nullopt` (elided as an anchor and in prop-dict). The
storage of a present optional is `(props/present v)`, apart from `props/nullopt`, so `some<none>` of
`OptionalProp<OptionalProp<I64Prop>>` keeps its two levels (`nested = [[]]`). A storageTypeValueOverride is taken when it is
the value-initialized storage `T{}` (DefaultValuedProp<ArrayProp<I64Prop>, "::llvm::ArrayRef<int64_t>{}", ...>, its default
`[]`). Every property family of the table is now interpreted but the five with C++ of their own
(PropertiesWithCustomPrint, MyStructProperty and MyStructProperty2, VersionedProperties, IntPropertyWithWorseBytecode) and
TestEnumPropAttrFormAlways (stored in its custom attribute). L4 codes the same families in bytecode (board, 13:07:45Z).

**DECISION 633-D7 (which anonymous enums the table records; taken by D in D4, the user may revisit).** `mlir/ods.edn`'s `:enums`
held the EnumInfo records a def names; TOSA's EnumAttrs instantiate their EnumInfo inline (`EnumAttr<Tosa_Dialect,
Tosa_I32Enum<"NanPropagationMode", ...>, "nan_mode">`), so a `DefaultValuedAttr<Tosa_NanPropagationModeAttr,
"...::PROPAGATE">` had no enum and the engine could not build its default (P's stand-in, DECISION 633-P5). Options: (a) as
built: every anonymous EnumInfo record of the files read, keyed as the field that names it (CLASS<ARGS>, an EnumParameter's
`:enum`): TOSA's 8 and SPIR-V's 44 (SPIRV_I32Enum and SPIRV_BitEnum of its EnumAttrs), 1,573 lines; (b) TOSA's alone, by a list
of names, which the generator does not otherwise keep; (c) leave the table and keep 633-P5's stand-in. Recommended (a): the table
holds what TableGen makes, no dialect is singled out, and SPIR-V's enum attributes find their cases the same way; with them the
roundtrip changes no SPIR-V section's verdict (the 33 rows D4 changes are listed below, none SPIR-V's), `bin/repr-mlir preds check`
gives `mlir/preds.edn` byte for byte, and `ods check` the regenerated table.

**Measured.** At `6d621e8ff` with D4 (`bin/repr-mlir roundtrip`, through the guard): the core tier 8,857 of 9,343 pass (8,824 at
the base), the format engine's refusals 36 -> 3 (IR/properties.mlir#0, PropertiesWithCustomPrint; IR/enum-attr-roundtrip.mlir#0, an
EnumPropWithAttrForm's attribute form; Vector/invalid.mlir#234, kept), 33 rows custom -> pass and no other row changed (gpu's async
token 7, llvm.mlir.metadata_as_value 4, test.op_with_property_predicates' OptionalProp 11, the token types 7, llvm.intr.coro.suspend,
x86's mask, memref.distinct_objects, ptr.ptr_add with ptr.load's AlignmentProp), the 1 unclassed row the base's
(IR/test-region-branch-op-verifier.mlir#1), the samples 10 of 10. print-check (`bin/repr-mlir print-check`): 144 of 184 files
pass (134 at the base), its format refusals 13 -> 1 (IR/properties.mlir); one file passes the read now and fails at FileCheck,
Dialect/SMT/bitvectors.mlir:5 (smt.bv.constant's result named `%0`: BVConstantOp::getAsmResultNames, `%c5_bv32`, is not among
`ops/names.ae`'s hooks, and BitVectorAttr's printer, which prints the value in decimal, `#smt.bv<92>` for `0x5c`, is not ported);
the base's four unclassified rows are unchanged. verify-ods: Vector/invalid.mlir#174, #175 :wrong-line -> :match, IR/token-type.mlir#3
:unread -> :match, nine :unread -> :refused, no false positive (Target/LLVMIR/ptr.mlir#0 was one, through K's isCompatiblePtrType
port, above), a new control (`load-ptr-generic-space`). `bin/repr-mlir bytecode check` (L's): the run rows D4 lets read further
end in other tracks' parts, four of them unclassed beside the base's one (SMT/integers.mlir): LLVMIR/roundtrip.mlir:840 (a
CHECK of `#alias_scope`) and SMT/basic.mlir:10 (`%a = smt.declare_fun`), which print-check's runs of the same files pass, so the
bytecode run's own; Ptr/ops.mlir (ptr.gather's AlignmentProp has no bytecode code yet: L4); SMT/bitvectors.mlir:5 (as in
print-check); the text rows D4 adds pass but Ptr/ops.mlir#0's (the same AlignmentProp refusal).

## The core conversions' inputs and the core tier's last refusals (queue 633, D5): as built

**The core conversions' inputs at the read level.** `test/mlir/corpora.edn`'s `:core-conversion` (70 files under `Conversion/`,
785 sections) is a corpus of `bin/repr-mlir roundtrip`, named `core-conversion`. `bin/repr-mlir corpus classify --record` writes
its sections into `test/mlir/corpus-conversion.tsv` as it writes the core tier's into `corpus-tier.tsv` (`arbace.mlir.corpus`'s
`conversion-id`; J's lit RUN-line reader gives each file's kind and each section's expected errors; the other records unchanged),
`bin/lib/repr-mlir/read.bash`'s `read_list core-conversion` takes the section list from it, and `test/mlir/read_judge.ae` gives the
ids under `Conversion/` their corpus. Measured (through the guard): 785 sections, 782 pass, the corpus alone 8 s with its process
start; the three others classed in `test/mlir/divergences-read.edn`: `:printer-elides` (Conversion/FuncToLLVM/convert-funcs.mlir#4:
`func.func ... attributes {res_attrs = []}`, which MLIR's own printFunctionOp leaves out, FunctionImplementation.cpp:176, and
addArgAndResultAttrs never writes back empty, CallInterfaces.cpp:146: the canonical print reads again without it, as `mlir-opt |
mlir-opt` does) and `:tier-2-op` (Conversion/ControlFlowToSCF/invalid.mlir#0 and unknown-cf-op.mlir#0, the pass's negative cases
written with SPIR-V's spirv.mlir.loop and spirv.Variable: SPIR-V is tier 2, MLS3 (a)). No core op of the conversions' inputs is
refused: they are the core dialects' IR the core tier's ports read. Controls (`test/mlir/controls-read.txt`): two conversion
sections against each other and one against a core-tier section must differ, a section against itself must not, an attribute
taken out of a conversion section must be seen. `bin/repr-mlir verifier-scan --corpus core-conversion` (E1e's scan over the
conversion list; `bin/lib/repr-mlir/verifiers.bash`, `test/mlir/verifiers.ae`): 0 match, 0 other, 9 none, 0 false positives,
its 6 controls holding; the 9 sections expecting errors no verifier gives are the passes' own diagnostics (BufferizationToMemRef#4,
ControlFlowToSCF/unreachable-blocks#0, FuncToLLVM/convert-funcs#2 and #3, MemRefToLLVM/invalid#0-#4: `-verify-diagnostics` on the
conversion's output), not the verifier's.

**DECISION 633-D8 (the conversions' corpus in the default roundtrip; taken by D in D5, the user may revisit).** Options: (a) as
built: `core-conversion` joins `bin/repr-mlir roundtrip`'s default corpora (core-tier, core-conversion, samples; the lexical level,
`bin/repr-mlir check`, keeps core-tier and samples), its rows in `test/mlir/read-results.edn` beside the others (one level, one
judge, one record: a row's corpus is its id's prefix, and `--record CORPUS` rewrites that corpus's rows alone); (b) a named corpus
only, outside the default: every merge's proof would miss a regression of the core dialects' IR it holds; (c) a record of its own
(`read-conversion-results.edn`): a second file for the same level and judge, which the samples, also a corpus of their own, do not
have. Recommended (a): 785 of the default run's 10,138 sections, about 8 s of its 140 s (the cost of every merge's proof), for IR
of the core dialects the core tier's merges should see.

**print-check over the conversions' inputs is not owed.** Their RUN lines run a conversion pass (`-convert-func-to-llvm`,
`-finalize-memref-to-llvm`, ...) and their CHECK lines are the pass's output, which no reader-printer level produces; print-check
judges the files whose RUN lines print their input back. Not measured.

**The core tier's last refusals.** At the merge of mlir2-1208 bfd0ce972 (P2's and L5's merges) the core tier had 8,875 passes and,
besides the sections that expect errors, 9 `:custom-syntax` rows, 1 `:custom-directive`, 2 `:format-engine` and 2
`:empty-entry-block` (P2's TestTransformDialectExtension.td had taken 8 of the brief's 18 custom-syntax rows, the test_* transform
ops, and D5's first commit IR/dynamic.mlir#11). Each:

- IR/dynamic.mlir#11, `test.dynamic_custom_parser_printer custom_keyword`: TestDialect.cpp's getDynamicCustomParserPrinterOp (a
  DynamicOpDefinition, no ODS), ported: `arbace/repr/mlir/ops/test_dynamic.ae`, its parser, printer and verifier.
- Dialect/Linalg's 9 transform.test.fuse_consumer and fuse_consumer_using_slice sections: the ops are in
  `mlir/test/lib/Interfaces/TilingInterface/TestTilingInterfaceTransformOps.td`, which `bin/lib/repr-mlir/ods.bash` now reads (after
  P2's TestTransformDialectExtension.td, the same way; `mlir/ods.edn` regenerated: 9 ops; the file read alone by llvm-tblgen 23.1.7
  `--dump-json` and by Arbace's TableGen is `equal` record for record, as P2's file is). Their formats are the engine's,
  `custom<InnerTileAlignmentArray>` E1's; TestFuseConsumerOp::verify (TilingInterface.cpp's verifyInnerTileAlignments) is ported in
  `ops/test_tiling.ae`. 8 pass; Linalg/transform-ops-invalid.mlir#14 is a read error with MLIR's message (`expected one of
  'Unknown', 'Multiple' or 'Equal', but got 'Xyz'`), `:expects-errors`.
- IR/properties.mlir#0, `custom<UsingPropertyInCustom>($prop)` and `custom<SumProperty>($second, ref($first))`: a property as a
  custom directive's parameter. The engine passes its storage and binds the value the parser returns (OpFormatGen.cpp:1030, the
  storage by reference), the printer gets the storage (:2200); `can-print?` no longer excludes such a directive. The test
  dialect's three directives are ported in `ops/test_props.ae` (TestFormatUtils.cpp). The section passes (its other ops are P2's).
- IR/enum-attr-roundtrip.mlir#0, `test.op_with_enum_prop_attr_form <{value = #test<enum second>}>`: EnumPropWithAttrForm's
  convertFromAttribute takes its attribute form before the IntegerAttr (EnumAttr.td:626). `arbace.repr.mlir.props` reads the form
  (the EnumAttr def of the record's `:attr-form`: dialect, mnemonic, parameter; a bit enum's list of cases OR-ed) and, for
  storeInCustomAttribute (test.op_with_enum_prop_attr_form_always), writes it; the enum families' convertFromAttribute and
  convertToAttribute are now compared text for text with EnumAttr.td's (all 16 enum properties of the table keep their family,
  TestEnumPropAttrFormAlways gains one). LLVM_IntegerOverflowFlagsProp, a NamedEnumPropWithAttrForm, gains its attribute form too
  (`#llvm.overflow<nsw>` in a generic llvm op's properties reads as its storage); no row changed by it.
- Dialect/Vector/invalid.mlir#234, `vector.from_elements %a, %b : vector<[2]xf32>`: ShapedTypeMatchesElementCountAndTypes'
  transformer, `ShapedType::getNumElements`, counts a scalable dimension by its size (VectorType::getShape holds `2` for `[2]`,
  the scalability apart); the engine refused it. The section now reads: the reader resolves no use's type against its definition
  (M's resolve stage, `arbace.mlir.verify`, does), and MLIR's error, genParserTypeResolution's `'dest' must be fixed-length vector
  of any non-token type values, but got 'vector<[2]xf32>'` before the operands resolve, is verify-ods' `verify-format-types`,
  which the checks that know the run set as `g/op-parsed-hook` (DECISION 633-D5): it runs once the op is read, before M's resolve
  stage, so MLIR's message comes first there too. At the read level the section passes.
- IR/test-region-branch-op-verifier.mlir#1 and IR/region.mlir#7, `:empty-entry-block` (by design, DECISION 633-P6): `case 0 {
  ^bb: }` holds an entry block without arguments or ops; OperationPrinter::printRegion prints the entry block's header only with
  printEmptyBlock or printed arguments, so MLIR prints `case 0 {\n}`, and OperationParser::parseRegion reads `{}` as a region with
  no block: `mlir-opt | mlir-opt` changes the IR the same way. Our canonical print is MLIR's, so it reads back as MLIR's does;
  porting the section would mean printing what MLIR does not. The class stands.

After D5 the core tier has no refusal left: 8,886 of 9,343 pass, 455 expect errors and are rejected as mlir-opt rejects them, 2 are
`:empty-entry-block`. Controls of D5's features (`test/mlir/controls-format.edn`, `bin/repr-mlir format-test`): the property
parameters not bound (`:no-prop-params`), the families without the attribute form (`:no-attr-form`, with a `_check/` on the
IntegerAttr form), getNumElements on static integers only (`:no-scalable-count`), and each hand port taken away (`:without-port`:
the dynamic op's parse and its verifier, two directives, the tiling op's verifier, with a `_check/` on an op that has none); new
cases in `test/mlir/format-cases.edn` (:canonical 4, :generic 5, :errors 2, :transformer 3, and `:verify`, a new list: a section's
asm/verify-failure, 4).

**Proofs (D5 at `d7ebec12c`, mlir2-1208 e3bde2a86 merged; each through the guard, one process at a time, 2026-12-08 15:02-15:13Z
and 15:15-15:18Z).** `bin/repr-mlir roundtrip` (its default corpora) exit 0: core-tier 8,886 pass, 2 `:empty-entry-block`, 455
`:expects-errors`; core-conversion 782 pass, 1 `:printer-elides`, 2 `:tier-2-op`; samples 10 of 10; 10,138 sections in 102 s (108 s
with the process's start). `format-test` ok (218 cases and checks, 76 controls failing as they must), `asm-test` ok, `ops-test` 0
failing (and its E2 and P sets). `verify-ods check`: 0 false positives; its record (made at D4's merge, `630fa8294`, before P2's)
differs only by sections it has `:unread` that read now, D5's 12 (each probed) and 7 the head reads since P2's merge (A:
Vector/invalid.mlir#234 `:unread` to `:match`, MLIR's message from verify-format-types; B, B2, C and N: 18 read, their refusals
`:out-of-tier`, and IR/enum-attr-roundtrip.mlir#0 a `:property` refusal: verify-ods' check-properties takes an enum property's
interface value from an IntegerAttr only, not from its attribute form `#test<enum ...>`), left to M's re-record at the merge as
before. `verifier-scan`: the core tier 1,024 match, 18 other, 1,150 none, 0 false; the conversions 0 match, 0 other, 9 none,
0 false; 6 controls each. `print-check`: 175 of 184 (P2's record 174), IR/properties.mlir `:fail` to `:pass`, the one row differing,
20 controls holding; the record left to P. `bytecode`: ok, as recorded. `ods check`: `mlir/ods.edn` the generator's byte for byte,
the five table controls differing as they must, D5's `tiling-fuse-consumer-format` at the edited format (line 53,132).

## Tier 2's share (queue 633, D, `mlir2-D-format2`): as built

Tier 2 enters no cell (MLS3 (a)); E1k measured it (OPS-E1.md's E1k section on `mlir2-E1-ops`; its lists in m2-e1's
`.tmp/e1/e1k/tier2.tsv`, read only). D's share was two refusals of the engine and the custom directives of tier 2's dialects.

**The types no resolver gave (95 rows) and the TypesMatchWith transformers (5).** OpFormatGen.cpp:2826-2850 (OpFormatParser::verify)
resolves a variable's type by a trait's class, `isSubClassOf("AllTypesMatch")` (its `values`), `isSubClassOf("TypesMatchWith")`
(`lhs`, `rhs`, `transformer`; handleTypesMatchConstraint, :3290) and `ShapedTypeMatchesElementCountAndTypes` (`shaped`,
`elements`), besides the names SameTypeOperands and SameOperandsAndResultType. `format.ae` matched the trait's def by its text
(`AllTypesMatch<`, `TypesMatchWith<`, ...), so the subclasses were not seen: ArmSME's HasMatchingMaskTypeConstraint,
OuterProductResultTileTypeConstraint and TileSliceMaskConstraint, ArmSVE's SvboolTypeConstraint, SPIR-V's PointeeTypeMatchTrait,
Vector's ResultIsHalf/DoubleSourceVectorType, OptionalTypesMatchWith and RangedTypesMatchWith. ML2's generator
(`arbace/mlir/ods.ae`, trait-entry's PredTrait branch; a shared file, announced) now writes those fields of the subclasses of the
three families into `mlir/ods.edn` (`bin/repr-mlir ods gen`: 514 PredTrait lines gain them, nothing else changes; every direct
instantiation's fields equal what its text gave, 0 differ), and `type-resolvers` reads the fields, as OpFormatGen reads the
record. The subclasses' transformers are ported in `apply-transformer*`, each from its .td at the pin: HasMatchingMaskTypeConstraint
(`VectorType::cloneWith({}, i1)`: the shape and its scalable dimensions kept), OuterProductResultTileTypeConstraint (its `[{...}]`
lambda: `VectorType::get({size, size}, element, {true, true})`, size getDimSize(0), a scalable dimension's base size),
SvboolTypeConstraint (`VectorType::Builder::setDim(rank - 1, 16)`, the dimension's scalability kept), PointeeTypeMatchTrait
(`PointerType::getPointeeType`, `!spirv.ptr<T, SC>`'s T), spirv.Image's `SampledImageType::getImageType`, emitc.load's
`LValueType::getValueType`, and emitc.address_of's `PointerType::get(...getValueType())` and emitc.dereference's
`LValueType::get(...getPointee())` (Target/Cpp/global.mlir#0's next refusal once GlobalOp's directive was ported). A dialect
type's parameter is read in the op's context (`dialect-type-param`, `wrap-dialect-type`); a cast the C++ would assert on (a scalar
for a vector, another dialect's pointer, a 0-d vector's getDimSize(0)) is a refusal, never a guess. TileSliceMaskConstraint's
variable is always written in its ops' formats, so the engine never needs it.

**The custom directives (110 rows).** `arbace/repr/mlir/ops/directives3.ae` ports, whole at the pin: `custom<ImageOperands>`
(SPIRVOpDefinition.cpp's parseImageOperands and printImageOperands, with SPIRVParsingUtils.h's parseEnumStrAttr: `["Bias", ...]`,
the attribute built through `#spirv.image_operands<...>`), `custom<SwitchOpCases>` (SPIRVOpDefinition.cpp's parseSwitchOpCases and
printSwitchOpCases), `custom<ApplyRegisteredPassOptions>` (TransformOps.cpp: the dictionary sorted, an operand a ParamOperandAttr
printed as its operand, arrays, MLIR's duplicate-key and key messages), `custom<AlternativesOpSelectedRegion>` (TuneExtensionOps.cpp:
an index attribute or an operand), `custom<EmitCGlobalOpTypeAndInitialValue>` and `custom<EmitCFieldOpTypeAndInitialValue>`
(EmitC.cpp: an `!emitc.array`'s initializer typed as a tensor of its shape), emitc's `custom<SwitchCases>`, PDL's and PDLInterp's
`custom<RangeType>` and PDL's `custom<ResultsValueType>`, registered as `DIALECT.Name`.

**Measured** (through the guard, one process, 4 threads, the private source tree): the 100 rows of the first part, 97 pass;
Dialect/SPIRV/IR/availability.mlir#0 fails at mode :full (spirv.module's added block, P's: P8 fixes it on `mlir2-P-print`), and
Target/Cpp/subscript.mlir#0 and Target/SPIRV/debug.mlir#0 now stop at E1's C++ ops (emitc.func, spirv.CompositeInsert). The 110
directive rows: 90 pass; 13 are sections that expect errors and stop at the directive's own message, each at MLIR's line
(arbace.mlir.diag.check's judge-one with `--verify`: all 13 pass); 7 now stop at E1's C++ ops (emitc.func 6, emitc.expression 1).
The other sections of the 110 that expect errors read, and their errors are op verifiers' (51 refused by the ODS half as out of
the tier, 7 not given: emitc.global's and emitc.field's verifiers, the transform interpreter's and transform.tune's), not the
directives'. The core tier did not move: `bin/repr-mlir roundtrip` ok against its record (core-tier 9,343 sections: 8,807 pass, 2
`:empty-entry-block`, 534 `:expects-errors`; core-conversion 784 of 785, 1 `:printer-elides`; samples 10 of 10; 280 s with its
start, peak 2.54 GB), `ods check` (the regenerated table byte for byte, its controls) and `preds check` ok.

**Cases and controls** (`bin/repr-mlir format-test`: ok, 291 judgments): 17 `:canonical` cases of the directives (MLIR's print where it
differs from the test's text: OpFormatGen's space before a custom directive, `pdl.results 1 of %op  -> T`, emitc.switch's cases'
terminators printed and its default region's elided), 14 `:generic` (each transformer's op, and spirv.Switch in a func: its
successors), 3 `:errors` (the directives' messages) and 11 `:transformer` unit cases with their refusals. 28 controls: each
transformer answering its own argument (8), a TypesMatchWith subclass taken from the op by its def (2), the ops' PredTraits without
the fields (`:no-trait-fields`, 2: no resolver by a name is left), each directive's registration taken away (10, `:without-port`,
which also takes a `:generic` case now), a directive's message against another's (1), each with a `_check/` that holds (5). The
`:canonical` judge takes a text whose every op is custom (an op with regions: emitc.switch, emitc.class), as before one op.

**TestTransformsOps.td (E1's find; `mlir2-D-format3`).** Tier 2's 25 sections of Transforms/move-operation-deps.mlir (24) and
Transforms/make-composed-folded-affine-apply.mlir (1) use three ops of `mlir/test/lib/Transforms/TestTransformsOps.td`,
transform.test.move_operand_deps, transform.test.move_value_defns and transform.test.make_composed_folded_affine_apply, which
mlir-opt registers (TestTransformsOps.cpp:92-112, tools/mlir-opt/mlir-opt.cpp:345) and the table did not read: they stopped as
custom C++ (asm.ae's `ops-outside-the-table`). `bin/lib/repr-mlir/ods.bash` reads the file now, as P2's and D5's
(doc/mlir/ODS.md); the table gains the three ops and one constraint, `ods check` holds byte for byte with its new control
`transforms-move-operand-deps-format`, and the file read alone by llvm-tblgen 23.1.7 and by Arbace's TableGen is `equal`. Their
formats are the engine's as they are (`functional-type(operands, results)`, a variadic's types in parentheses then an empty
literal). `ops-outside-the-table` keeps only the three ops the table cannot hold (TestTransformDialectExtension.cpp's two C++ ops,
TestDialect.h's ManualCppOpWithFold): the 53 others it listed have been in the table since P2, D5 and this file, and the parser
asks it only for an op without an entry. **Measured** (through the guard, the private source tree): the 25 sections' round trip
25 of 25 pass, every op custom; diag's judge reads and verifies each with no diagnostic (17 valid; the 8 with `expected-remark`
lines expect the transform interpreter's remarks, a pass's: `:left-to-passes`'s kind). The core tier did not move:
`bin/repr-mlir roundtrip` ok against its record (core-tier 8,807 pass / 2 / 534, conversion 784 of 785, samples 10; 172 s, peak
2.48 GB), `format-test` (291), `asm-test`, `ops-test` and `preds check` (`mlir/preds.edn` regenerated) ok.

## Tier 2's last gaps of the engine (queue 633, D, `mlir2-D-format4`): as built

The gaps E1k's and P's measures left to D (OPS-E1.md's E1k "Remaining" item 2; P's note for D), each ported from the pin.

**pdl_interp.get_value_type's transformer.** PDLInterpOps.td:949-951 resolves the operand's type by
`TypesMatchWith<"`value` type matches arity of `result`", "result", "value", "getGetValueTypeOpValueType($_self)">`;
PDLInterp.cpp:238-242 returns `pdl::ValueType`, or `pdl::RangeType::get(ValueType)` when the result's type `isa<pdl::RangeType>`
(an isa, no cast: any other type gives a value). `apply-transformer*` ports it: `!pdl.range<...>` (the reader keeps it as
`(opaque-type "pdl" "range<...>")`) gives `!pdl.range<value>`, anything else `!pdl.value`.

**The test dialect's `custom<CustomDirective*>`.** TestOpsSyntax.td:519-632's ops use ten file-static directives of
TestOpsSyntax.cpp (parsers :37-155, printers :167-236); `directives3.ae` ports them whole, registered as `test.Name`:
Operands, Results, WithTypeRefs (the `ref(...)` arguments compared with the types parsed again: a mismatch is the C++'s silent
`failure()`), OperandsAndTypes, Regions, Successors (the C++ appends the second successor twice: `[^bb1, ^bb2, ^bb2]` in the
generic form, as mlir-opt gives it), Attributes (parseAttribute into an IntegerAttr: OpImplementation.h:1014-1028's
`invalid kind of attribute specified`), Spacing (a StringAttr), AttrDict and OptionalOperandRef. mlir-tblgen/op-format.mlir#0 then
stopped at two further things of the same file, both ported: `operands` resolved by a single ODS operand
(OpFormatGen.cpp:1824-1847: one operand's resolver is passed bare, a Type broadcast to every parsed operand by
OpImplementation.h:1671-1682's resolveOperands; with several each is an ArrayRef, concatenated), and the inferReturnTypes of the
FormatInferType ops (TestOpsSyntax.td:713-821: `i16`; the operands' types; the first region's first block's argument types; the
variadic operands' types) and of test.with_properties_and_inferred_type (TestOpDefs.cpp:1297-1306: `i{lhs+rhs}`) in `infer.ae`.

**emitc.file's default dialect.** EmitC.td:73-112's FileOp implements OpAsmOpInterface's getDefaultDialect (`emitc`), so the ops
of its region print without `emitc.` (Target/Cpp/file.mlir); asm.ae's `default-dialect-table` lacked it.

**The typed parse of a type interface.** When an operand's constraint has a C++ class, OpFormatGen.cpp:1680-1686 (typeParserCode,
with :640-646) parses the type by `parseCustomTypeWithFallback<CppT>`, whose dyn_cast (OpImplementation.h:1300-1320) fails with
`invalid kind of type specified`; an interface has no static name, so the message has no `: expected ...` suffix. `type-isa`
knew TypeDef classes and builtin bases, not interfaces: acc.atomic.update's and omp.atomic.update's `%x : i32` (a PointerLikeType
operand) read. It now asks M's `arbace.mlir.preds/class-test` for the isa (mlir/ods.edn's interfaces with the external models
attachInterface adds, OpenACC.cpp:502-508, OpenMPDialect.cpp:324-326: the same test M's verifier evaluates), resolved at run time
(preds requires repr/mlir, read only). A dialect type the table does not define, or one the reader kept opaque, is not checked:
whether its class implements the interface is unknown (Examples/transform/Ch3/sequence.mlir's `!transform.my.call_op_interface`,
which its own tool registers, against TransformHandleTypeInterface).

**Cases and controls** (`bin/repr-mlir format-test`: ok, 347 judgments): 17 `:canonical` (get_value_type on a range, each
test directive with OpFormatGen's spacing, the infer ports, emitc.file's region, a memref for PointerLikeType, an extension's type
not checked), 8 `:generic` (get_value_type both ways, the directives' operand segments, successors and regions, the inferred types),
3 `:errors` (the two PointerLikeType messages at MLIR's line, the directive's attribute kind), 3 `:transformer`. 26 controls:
getGetValueTypeOpValueType answering its argument and answering a range for a single case (with its `_check/` on another type),
each of the ten directives' registrations taken away (`:without-port`, with a `_check/` on a name no op uses), the infer ports
answering wrong (2, with a `_check/`), SameOperandsAndResultType stripped from the broadcast's op, two new kinds:
`:default-dialect` (emitc.file without its default dialect must fail, with it hold) and `:no-interface-isa` (the interface check
off: the acc and omp error cases must then miss MLIR's message, the memref and extension cases hold), and the attribute-kind
message against the type-kind one (with its own `_check/`).

**Measured** (through the guard, the private source tree; tier 2 enters no cell, nothing recorded): E1k's lists (m2-e1's
`.tmp/e1/e1k/tier2.tsv`, 10,975 sections, and `diag-all.tsv`, 8,671), the round trip (`arbace.repr.mlir check --level roundtrip`)
and diag's judge with `--verify` run on the branch and on its start `mlir2-1208` c0801e6e8 (a detached worktree), row by row. The
round trip: 12 rows from `custom` to `pass` (Rewrite/pdl-bytecode.mlir #1, #11, #18, #20, #23, #26, #27, #34, #36, #38, #45 and
mlir-tblgen/op-format.mlir#0), 2 from `pass` to the read error the section expects (Dialect/OpenACC/invalid.mlir#68 at 603:26,
Dialect/OpenMP/invalid.mlir#91 at 1111:26: `custom op '...atomic.update' invalid kind of type specified`), no other row changed, in
status or reason (10,494 pass, 453 error, 28 fail, 0 custom). Diag's judge: the 11 pdl-bytecode rows `:custom` to `:pass`, the two
`:fail` to `:pass` (`:stage :read`, the expected error at its line), no other row changed (5,460 pass, 1,286 left, 1,205 refused,
720 fail). Target/Cpp/file.mlir#0 passed before and after (the default dialect changes the canonical print alone: its
`:canonical` case). The core tier did not move: `ops-test` 0 failing; `bin/repr-mlir roundtrip` ok against `read-results.edn`
(core-tier 9,343: 8,807 pass, 2 `:empty-entry-block`, 534 `:expects-errors`; core-conversion 784 of 785, 1 `:printer-elides`;
samples 10 of 10); `print-check` 184 files, 181 pass, 3 refused; `diag check --verify expects valid` ok (expects 2,723: 2,265 pass,
0 fail, 458 left; valid 4,707 of 4,707); the oracle (pack, ingest, judge): 7,523 sections, 5,983 pass, 1,540 expected-error, the
generic and canonical judges ok with their controls.

## What the engine refuses (each a `custom format: OP: DETAIL` row, never a guess)

- **ODS properties** (`the ODS property NAME: ...`, `the prop-dict's ...`): since D2 (below, "Properties") the engine reads and
  prints the families of Properties.td and EnumAttr.td whose code is the family's own, since D4 ArrayProp, IntArrayProp and
  OptionalProp too; it refuses the rest, each by name: a bit enum property stored in its custom attribute, a property whose code is
  its own, a prop-dict value whose convertFromAttribute fails. None in the core tier since D5 (EnumPropWithAttrForm's attribute form
  and a directive's property parameter, above; P2's test.with_nice_properties).
- **C++ result inference** (`the result types (inferReturnTypes in C++)`): vector.shuffle and bufferization.dealloc are ported
  (`ops/infer.ae`, D2), memref.distinct_objects, ptr.ptr_add, smt.bv.constant, smt.bv.concat and wasmssa's local, local_get and
  local_tee since D4; none left in the core tier. A port registers it with `(format/register-infer-return-types! "OP" f)`.
- **Defaults the engine cannot build** (`the default value of NAME`): none left in the core tier. It builds integer, float, bool,
  string, unit, dense array, array (BoolArrayAttr's too, D2), dictionary and enum defaults, an attribute without parameters
  (`#ub.poison`), `static_cast<[u]intN_t>(V)`, `std::numeric_limits<unsigned>::max()` and hexadecimal integers wrapped to the
  attribute's width (transform.apply_patterns' `max_iterations`, `-1 : i64`: 108 sections once refused), a string's
  `X::getOperationName()` by the op of that C++ class (transform.structured.pad's `copy_back_op`, 23), and (D2) an AttrDef's
  `X::get($_builder.getContext(), $0)` with one parameter, an enum's case (llvm.inline_asm's `TailCallKind::None`,
  `#llvm.tailcallkind<none>`) or an empty ArrayRef (llvm.intr.dbg.value/declare's `locationExpr`, `#llvm.di_expression<>`), printed by
  F's printer and read again: 28 sections.
- **Buildable types and transformers in C++** the engine does not evaluate (`the buildable type ...`, `the transformer ...`): since
  D4 none in the core tier (the token types, `!llvm.metadata`, gpu's async token, pdl's ranges, x86's mask vector, SMT's array and
  function parts and ptr's metadata type are built); another is refused by its text.
- **Attribute and type classes with no parser registered** (`the attribute class C (dialect.mnemonic) has no parser registered`): an
  attribute written stripped inside an op's format whose AttrDef is not ported (F's).
- **`custom<NAME>` directives not registered** (`custom directive`): 480 sections in the final merged measure, the OpenMP clauses
  (about 270: omp.map.info 61, omp.parallel 52, omp.wsloop 39, ...), the transform ops' (transform.structured.tile_using_forall 38,
  transform.match.structured 34, transform.structured.fuse 28, ...), shard's DimensionList 10.

## Decisions

**DECISION 633-D1 (the entry block's name; taken by D, the user may revisit).** MLIR's generic printer writes a label for every
region's entry block that it prints a header for (`^bb0(%arg0: i32):`), while a custom op's text names none (func.func's body). The
forms keep `nil` for an entry block the text does not label; the generic print invents `^bb0` (a name fresh in its region) where it
must print a header; the round trip's equality is taken up to the entry blocks' names (`asm/normalize`), which is sound because an
entry block has no predecessors and so its name is never referenced. Options: (a) as built; (b) the custom reader names the entry
block `bb0` as the printer would, and mode :full remembers that it was not written (a mark per region); (c) the generic print leaves
an unlabeled entry block unlabeled (not MLIR's generic text). Recommended (a): the forms say what the text said, the generic text is
MLIR's, and the one place the two differ is a name nothing can use.

**DECISION 633-D2 (the canonical judge and the defaults the printer elides; taken by D, the user may revisit).** OpFormatGen's
printer leaves out an attribute equal to its default (genNonDefaultValueCheck: `attr-dict`'s elided attributes, an optional group's
or oilist clause's anchor), and a DefaultValuedOptionalAttr is not populated when its text is absent (only a non-optional
DefaultValuedAttr is). So a text that writes one at its default, `transform.structured.vectorize %0 vector_sizes [] : ...`
(Dialect/Linalg/transform-ops.mlir; the test's CHECK line is the print without it) or `memref.load %m[%i] {nontemporal = false}`,
reads to an op that holds it and prints to a text whose read does not: MLIR's own op read again from its print lacks it too, so
the canonical judge (the canonical print read again to the same forms) cannot hold as stated. Options: (a) as built: the
canonical judge compares the forms up to those attributes (`format/drop-elided-defaults`: of an op the format engine prints, a
DefaultValuedOptionalAttr equal to its default, on both sides); the read keeps what the text wrote, the generic judge and mode
:full are unchanged; (b) a class of its own, a non-pass recorded as MLIR's (one section in the core tier now, more as the
transform ops come in); (c) the read drops such an attribute (not MLIR's memory: the generic print would lose it). Recommended (a):
the print is MLIR's and stable (print, read, print gives the same text), and the difference is one MLIR makes itself. Its case and
control: format-test's `load-nontemporal-default` (passes with it) and `_control/no-elision-load` (the equality without it fails).

**DECISION 633-D3 (properties compared as their storage; withdrawn in D2).** The canonical judge compared each property as its
storage (its attribute converted from and back, dropped at its storage's initial value), so that two attributes MLIR stores alike
would agree. Once the generic read holds Operation::create's defaults too (633-D4), no verdict depends on it: the core tier's
round trip with it switched off gives the same rows (8,809 pass), and the unit cases hold. Withdrawn, so that the judge compares
properties as read and stays the stricter.

**DECISION 633-D4 (the generic read holds Operation::create's defaults; taken by D in D2, the user may revisit).** MLIR's
Operation::create populates a registered op's default-valued attributes (populateDefaultAttrs) and initializes its properties
(initProperties), whatever syntax the op was read from; until D2 the custom read did and the generic read did not, so
`"arith.addf"(%a, %b) : (f32, f32) -> f32` and `arith.addf %a, %b : f32` read to different forms, and our generic print of the
former was not MLIR's (`<{fastmath = #arith.fastmath<none>}>`). Options: (a) as built: the generic read adds what Operation::create
adds (`generic/populate-hook`, `format/populate-generic`: each non-optional DefaultValuedAttr that neither the properties nor the
attribute dictionary wrote, each property the text left out at its storage's initial value; a default the engine cannot build
and a property family it refuses left out, since the generic read never refuses), the op's metadata `:mlir/populated` names the
keys, and mode :full prints the text as written through the layer's item text (so an edited `.ae` prints MLIR's generic text);
(b) the same with the keys in the layer and the printer omitting them in :full (smaller layers, but an edited value of a
populated key would be dropped); (c) as before: forms as written, the generic print not MLIR's for these ops. Recommended (a): one
vocabulary for both syntaxes (MLS4 (a)), the generic print MLIR's, and :full byte for byte. In the core tier 102 sections hold
such an op (153 ops); no verdict changed. Cases `generic-populated-*`, controls `_control/no-generic-defaults-*` (the hook off
must make the forms differ) and `_control/generic-as-written-gep-empty-layer` (the populated op printed without its layer must not
give the text back).

## The unit cases and their controls (bin/repr-mlir format-test, make mlir-format-test)

`test/mlir/format_unit.ae` over `test/mlir/format-cases.edn`: 14 canonical cases (read custom, every judge of the section passing,
the canonical print equal to the pinned test's CHECK line: arith.cmpi, index_castui's unit keyword, truncf's optional rounding mode,
arith.constant's dense value, tensor.from_elements with two operands and none, tensor.extract, memref.store at rank 2 and 0 (a
TypesMatchWith transformer), ub.poison (a default without parameters), index.add, index.constant, memref.load with a
DefaultValuedOptionalAttr at its default (DECISION 633-D2), test's oilist), 4 custom-generic
equivalences (arith.addi's populated overflowFlags, arith.cmpf's I64EnumAttr predicate and fastmath default, ub.poison's value, the
oilist's unit attributes), 9 of MLIR's messages (`expected string or keyword containing one of the following enum values` four ways,
`expected ':'`, `expected SSA operand`, and parseDecOrHexAttr's three: `integer constant out of range for attribute` twice,
`negative integer literal not valid for unsigned integer type`), each case citing its test at the pin; only ops whose formats need nothing of the other tracks'
ports, so the engine is tested alone. The negative controls, as data in `test/mlir/controls-format.edn` (each `_control/` must fail,
each `_check/` hold, else the verb fails): a canonical print against another case's text; a custom text's forms against another
case's generic text; populateDefaultAttrs switched off (the custom and generic forms must then differ, twice); shouldEmitSpaceBefore
forced true or false (the canonical print must then differ from the CHECK line, three times); SameOperandsAndResultType stripped from
arith.addi's record (the engine must refuse it), against IsCommutative stripped (must still pass); CmpIPredicate's `slt` and `sgt`
exchanged in stringify (the canonical judge must fail); an error case against another case's message (must fail) and against its
own (must hold); boundary values the range check must take (`-128 : i8`, `255 : i8`, `127 : si8`, `0x7FFFFFFFFFFFFFFF : index`,
`-9223372036854775808 : index`: the read must not fail, twice); the canonical judge without DECISION 633-D2's equality (must fail on
memref.load, hold on arith.cmpi). 18 controls in all. All pass on the branch and in the merged tree; `bin/repr-mlir asm-test`
(the API's unit cases with a toy dialect) passes in both too.

D2 added 20 canonical cases (16 of properties: test.with_default_valued_properties elided and given, the enum properties of
IR/enum-attr-roundtrip.mlir plain, bit, named and at their defaults, llvm's `overflow<...>` (Target/LLVMIR/openmp-simd-linear.mlir),
mlir-tblgen/op-format.mlir's elided unit anchor present and absent and its unit not elided, the oilist's unit properties,
TestPropPatternOp1's string, integer and bool; 4 of inferReturnTypes), 11 generic (populated properties and GEP's flags, the two
inferred ops, the three defaults of AttrDef builders and BoolArrayAttr, the generic read's defaults three ways), 9 errors (the seven
of IR/enum-attr-invalid.mlir, the prop-dict's unknown key of IR/invalid-custom-print-parse.mlir, `expected vector type`) and 16
controls: a property's printer forced wrong three ways (NamedEnumProp's mnemonic dropped, UnitProp's two keywords exchanged, an
IntProp printed plus one; must fail) and itself (must hold), populateDefaultAttrs off for the properties and the three new defaults
(must differ), a populated text's forms against the given one's, a wrong inferReturnTypes port twice (v1's type answered) and the port
itself, the generic read's defaults off twice, the populated generic op printed as written (holds) and without its layer (must
differ). With the two segment sizes' cases, 35 canonical, 16 generic, 18 errors, 34 controls: 103 ok. asm-test adds five cases of empty regions (`{}` an op's printer
leaves out, written on one line and two, absent, with a block, printed) and a control (the empty region's forms printed with the
bodiless text's layer must not give the braces): 69 ok.

D4 added 23 canonical cases (gpu.wait async, test.token.produce and consume, llvm.mlir.metadata_as_value, pdl_interp.extract,
smt.array.broadcast and select, smt.apply_func, ptr.get_metadata, the inferred results of smt.bv.concat and bv.constant,
memref.distinct_objects, ptr.ptr_add twice, wasmssa.local and local_get; test.with_properties' IntArrayProp,
test.with_optional_properties four ways (`some<none>` of a nested optional among them, a default elided), test.with_array_properties
with its anchor elided and given), 16 generic (each new buildable type, transformer and port with its types written out, the
properties' attribute forms), 6 errors (OptionalProp's delegated parser failing silently, Properties.td:698, and its general
syntax, :727; an array's element; IntProp<int8_t>'s range; ptr_add's two messages, Ptr/invalid.mlir:61, :69), the list
`:inherent-at` (vector.gather's `alignment` reported at the dictionary, Vector/invalid.mlir:1550) and the list `:class-default`
(TOSA's two anonymous enums' defaults built from `mlir/ods.edn`), and 24 controls: each buildable type with the hand list emptied
(must refuse), each transformer and port answered wrong (the operand's own type: must differ), a property printer wrong two ways
(`some<...>` dropped, an array's last element dropped: must fail), two forms-vs pairs (`some<none>` against `none`, an IntArrayProp
against an ArrayProp's text), the inherent attribute at the op (must miss MLIR's place) and an anonymous enum looked up by its
name alone (must not build), with their `_check/` twins; the list `:transformer` (apply-transformer* on a type form: Async's
ValueType structured and opaque) with its control (a type of another dialect with the same parameter must not answer). In all 58
canonical, 32 generic, 24 errors, 1 inherent-at, 2 class-default, 2 transformer and 60 controls: 179 ok.

## Measured (the core tier's 9,343 sections, with the samples; `bin/repr-mlir roundtrip core-tier samples` through the guard)

| tree | pass | read, a judge failing | rejected as the section expects | read errors not expected | still custom |
|---|---|---|---|---|---|
| D alone (`3ea31b2cc`, the integration's base table) | 284 | 0 | 78 | 0 | 8,981 (func.func the first blocker of 7,190) |
| D with the integration (`cc1f463f9`: E1 merged) | 4,546 | 3 | 271 | 0 | 4,523 |
| D, the integration (E1, E2, H, K) and F (`811a3bf1a`) merged | 7,173 | 13 | 375 | 16 | 1,766 |
| D's branch at `a72a07077` (its range checks, D2, the defaults; E1 and H merged at `4d9ed0850`) | 4,515 | 3 | 302 | 0 | 4,523 |
| D (`a72a07077`), the integration (`25df86de2`: E1, E2, F, G, H, J, K), E1b (`311caa4ec`) merged | 7,970 | 11 | 416 | 16 | 930 |
| D2's base, `mlir2-1208` at `235bb4fa0` (D merged, without E1b) | 7,146 | 9 | 413 | 1 | 1,774 |
| D2 (properties, inferReturnTypes; `2b5bbee48`) on `235bb4fa0` | 7,397 | 9 | 426 | 2 | 1,509 |
| D2 whole (also the empty regions, the AttrDef defaults, the generic read's defaults) on `235bb4fa0` | 7,410 | 9 | 426 | 2 | 1,496 |
| `mlir2-1208` at `f841552a7` (E1b merged) | 8,415 | 11 | 422 | 0 | 495 |
| D2 whole with `f841552a7` merged (`8fa434475`) | 8,809 | 11 | 435 | 1 | 87 |
| `mlir2-1208` at `1a673549a` (E2b, L, N merged), the coordinator's figure | 8,417 | | | | |
| D2 whole with `1a673549a` merged (the setInherentAttr rule too) | 8,811 | 9 | 435 | 1 | 87 |
| `mlir2-1208` at `6d621e8ff` (D3, Q, P, L3 merged), D4's base | 8,824 | 9 | 453 | 1 | 56 |
| D4 on `6d621e8ff` | 8,857 | 9 | 453 | 1 | 23 (format engine 3, directives 2, C++ syntax 18) |
| `mlir2-1208` at `bfd0ce972` (D4, E1e, Q2, P2, L5 merged) with D5's first commit (`9dc525fb7`), D5's base | 8,875 | 2 | 454 | 0 | 12 (format engine 2, directive 1, custom syntax 9) |
| D5 (`e55287036`) | 8,886 | 2 | 455 | 0 | 0 |

With `1a673549a` merged, E2b's print check (`bin/repr-mlir print-check`) goes from 95 to 102 of 184 files (Bufferization/ops,
LLVMIR's alias, dynamic-gep-index, indirectbr, opaque-ptr and tbaa-roundtrip, IR/core-ops); of the 14 rows that differ from its
record the other 7 now stop later, three of them unclassed and none D's: LLVMIR/debuginfo.mlir:63 (F's `#llvm.di_derived_type`
prints `flags = "Zero"`, MLIR elides it), OpenMP/cli-canonical_loop.mlir:8 (omp.canonical_loop's induction variable is named
`%iv` by its OpAsmOpInterface, the printer's), and E1's vector.contract.

D2's rows: the format engine's refusals 368 -> 32 on `235bb4fa0` and 452 -> 39 with E1b. The read errors the sections expect gain
13 (IR/enum-attr-invalid.mlir's seven, Dialect/LLVMIR/invalid.mlir's three of llvm.getelementptr, IR/invalid-custom-print-parse.mlir's
unknown key, Dialect/Vector/invalid.mlir's `expected vector type`, Dialect/Bufferization/invalid.mlir's result count), every message
MLIR's, listed as regressions of `test/mlir/read-results.edn` until the coordinator records them. The one read error not expected is
E1's: Dialect/Vector/ops.mlir#0 now reads to vector.contract, whose `#contraction_trait1` names its `iterator_types` by the alias
`#iterator_types1` inside the dictionary alias (ContractionOp::parse's port resolves the dictionary's alias, not the value's;
the board, 10:53). The 11 failing are the 9 canonical-invalid and E2's two (fixed on `mlir2-E2-ops`). The 87 still custom: the
engine 39 (properties 13, buildable types 19, transformers 5, inferReturnTypes 2), 17 at a directive nobody
registered, 13 C++ ops not ported, 18 of no parser (the transform test extension, test.dynamic_custom_parser_printer).

The last row is the exit measure: of the 9,343 sections, 8,413 read with every custom op structured (no op left at a parser not
ported or a format refused), and 7,970 pass the whole judge; the 11 failing are 9 canonical-invalid (sections that expect errors,
recorded) and 2 (E2's, below); the 432 read errors are 416 the sections' own expected rejections and 16 not expected (F's 15 DI flags,
waiting on H's `:print-quoted`; E1's vector.outerproduct through a type alias, Dialect/Linalg/standard.mlir#1). The 930 still
custom, by first blocker: 369 refused by the engine (ODS properties 270, inferReturnTypes in C++ 67, defaults 9, buildable types,
transformers and attribute classes 23), 480 at a directive nobody registered, 65 at a C++ op nobody ported (omp.canonical_loop 10, nvvm.mma.sync 10,
transform.structured.split 9, ...), 16 at ops with no parser (15 of the transform test extension, outside the table;
test.dynamic_custom_parser_printer). Of E1's and E2's C++ ops none is
a first blocker; their dialects' 330 sections wait on the engine (llvm's and affine's properties, vector.shuffle's and
bufferization.dealloc's result inference). Wall time 25 s on D's branch, 55 to 80 s merged (one process, 4 threads); peak RSS
1.47 GB on the branch, 1.82 GB merged.

## Left, and where the next burst starts

1. ODS properties: done in D2, ArrayProp, IntArrayProp and OptionalProp in D4, the directives that take a property and
   EnumPropWithAttrForm's attribute form in D5 (P2 the test dialect's properties with C++ of their own). The core tier has no
   refusal left (D5, above); tier 2's share of the engine (its type resolvers, transformers and custom directives) is done
   (above), its other refusals E1's and P's.
2. Operation::create's defaults in the generic read: done in D2 (DECISION 633-D4).
3. The OpenMP clauses' directives (`OpenMPDialect.cpp`), transform.named_sequence and transform.sequence, gpu.warp_execute_on_lane_0.
4. The own-verdict level (the tests that run `mlir-opt -mlir-print-op-generic` with no pass, their CHECK lines against our generic
   print by arbace.filecheck) was not built in this burst.
5. E2's namer (`arbace.repr.mlir.ops.build/section-ssa-names`) takes the names of the whole text, its comments too, so a built
   block's arguments are named apart from the CHECK lines' `%argN`, and the canonical print (no comments) reads them again under
   other names: Dialect/Linalg/transform-op-peel-and-vectorize.mlir#0 and vectorization/convolution-with-patterns.mlir#14 (the two
   unclassed failures of the merged measure); the names taken from the tokens alone would agree.
6. The reader's diagnostics after D3 (DECISION 633-D5): M's check to take the reader's options (`*allow-unregistered-dialect*`,
   `:mlir/more`, `g/op-parsed-hook` with verify-ods' parse-time checks); E1's `chain-error!` to give `:mlir/more` (done in E1d);
   K's verify-inherent-attrs at `:mlir/attr-dict` for a custom op: done in D4 (Vector#174, #175 at MLIR's line).
7. P's request of 11:40:11Z (1): mlir/ods.edn's `:enums` lacked TOSA's anonymous EnumParameter enums: done in D4
   (`anonymous-enums`, DECISION 633-D7); P's stand-in (DECISION 633-P5) can go.

## D-format5: tier 2's canonical prints (as built)

Tier 2's 28 round-trip rows `fail` after D-format4 (`canonical: the canonical print reads again to other forms` or `does not read
again`), each traced to its cause at the pin (llvm-project 23.1.5).

**18 rows: MLIR prints an op that fails verification generic.** AsmPrinter.cpp:2094-2120 (verifyOpAndAdjustFlags) verifies the op it
prints, the section's top, and prints it generic when that fails; every one of these 18 sections expects errors, so mlir-opt never
prints them canonically, and our canonical print of their custom form lost what the custom form cannot carry (ArmSME's tile_load
`%pad` without a mask, an acc.atomic.update whose region ends in `acc.terminator`, a duplicated device_type, ...). Two parts:

- the round trip's canonical stage of a section that expects errors asks track M's whole verifier (`arbace.mlir.verify/first-failure`)
  and prints the section generic when it rejects it: M7's `canonical-print` (a3a48afbb, VERIFY.md 633-M27), taken here verbatim
  (the same hunk on both branches merges clean; DECISION 633-M1: the caller installs the verifier). ArmSME/invalid.mlir#13, #14,
  OpenACC/invalid.mlir#67 and Transform/test-smt-extension-invalid.mlir#0 needed nothing more;
- the C++ verifiers the other 14 need, ported by hand through `vu/port!` (so the registry's `asm/verify-failure`, the canonical
  print's own rule, and M's verifier both run them): `ops/verify_acc.ae`, OpenACC.cpp's LoopOp::verify (:3525-3738, with
  checkDeviceTypes, verifyDeviceTypeCountMatch, verifyDeviceTypeAndSegmentCountMatch, the gang values and the container-like walk
  over LoopLikeOpInterface ops), UpdateOp (:5045-5068), WaitOp (:5185-5194), ExitDataOp (:4262-4283) and EnterDataOp
  (:4353-4380), checkWaitAndAsyncConflict (:724-747) with the DeviceType order of OpenACCOps.td:397-409 (OpenACC/invalid.mlir#8,
  #9, #10, #11, #20, #23, #30, #33, #34); `ops/verify_tier2.ae`, GPUDialect.cpp's SubgroupReduceOp::verify (:638-674) with
  verifyReduceOpAndType (:539-557) (GPU/invalid.mlir#43), SPIRVOps.cpp's ConstantOp::verify (:685-690) with verifyConstantType
  (:602-683) (SPIRV/IR/structure-ops.mlir#5, #7), spirv.func's FunctionOpInterface verifyTrait (FunctionInterfaces.h:158-215) with
  FuncOp::verifyType (:1127-1196) and verifyBody (:1198-1241) (SPIRV/IR/function-decorations.mlir#10), and SparseTensorDialect.cpp's
  verifySparseLoopOp (:2543-2555) for iterate and coiterate (SparseTensor/invalid.mlir#97). A check that needs the section around
  its op (a defining op, an ancestor) decides nothing when the op is verified alone (`vu/known?`).

**10 rows MLIR itself cannot round-trip** (our canonical print is MLIR's; reported to the coordinator, not classed here):

- Analysis/DataFlow/test-dead-code-analysis.mlir#0: scf.if without results elides its terminators (SCF.cpp:2073-2093,
  printBlockTerminators false; AsmPrinter.cpp:3901-3907 drops the block's last op), `scf.yield {then}`'s attribute with them;
- Dialect/EmitC/ops.mlir#0, Target/Cpp/expressions.mlir#0: ExpressionOp::print (EmitC.cpp:535-549) never prints `noinline`, which
  ExpressionOp::parse (:491-493) reads into `do_not_inline`;
- Dialect/OpenACC/acc-compute-lowering-loop-device-type.mlir#0: printDeviceTypeOperandsWithKeywordOnly (OpenACC.cpp:2745-2762)
  prints keyword-only device types without operands as `vector([#acc.device_type<nvidia>])`, which
  parseDeviceTypeOperandsWithKeywordOnly (:2683-2743) rejects (`expected ','`: needCommaBeforeOperands);
- Dialect/OpenMP/canonicalize.mlir#9: an omp.target with no clauses and an explicit `^bb0(%arg0: !llvm.ptr)`: printBlockArgRegion
  prints the region without its entry block's arguments (OpenMPDialect.cpp:1566) and parseBlockArgRegion parses it with none
  (:1297): the argument is lost;
- Dialect/SPIRV/IR/group-ops.mlir#12, #13, Target/SPIRV/subgroup-block-intel.mlir#0: INTELSubgroupBlockWriteOp::print
  (SPIRVOps.cpp:1502-1505) omits the storage class its parser (:1478-1500, parseEnumStrAttr) requires (the tests' CHECK lines show
  the same print); with the storage class put back the re-read forms are equal;
- Target/SPIRV/memory-ops.mlir#5: CopyMemoryOp::print (MemoryOps.cpp:457-478) passes the absent source memory access, and
  printSourceMemoryAccessAttribute (:106-133) falls back to the target's: `["Aligned", 4]` alone prints twice and re-reads with a
  `source_memory_access`;
- Dialect/WasmSSA/custom_parser/if.mlir#0: printElseRegion prints `printKeywordOrString("else ")`, a quoted `"else "`
  (WasmSSAOps.cpp:36-42; the test's CHECK line 9), which parseElseRegion (:27-33) compares with `else` and so drops the region;
  with `else` put back the re-read forms are equal.

E1k had kept three of them faithful already (OPS-E1.md's pin lines).

**Cases and controls** (`bin/repr-mlir format-test`: ok, 387 judgments): 17 `:verify` (each port's message on its failing op, in
generic text, and three ops that verify), 3 `:canonical` (an op its port rejects prints generic: acc.wait, spirv.Constant; a
spirv.Constant that verifies prints custom), and a new kind, `:expects` (3: `[ID TEXT SOURCE]`, a section that expects errors
passes the round trip with M's verifier at its canonical print: ArmSME's tile_load, acc.atomic.update's acc.terminator, and a
valid acc.wait). 17 controls: each port taken away (`:without-port :cases :verify`, 10, with a `_check/` on a name no op uses),
two new kinds: `:without-verify` (the op's registered `:verify` alone taken away, its parser and printer kept: the generic
canonical cases must then fail, 2, the verifying spirv.Constant hold) and `:expects-off` (the section judged as one that expects no
errors: the ArmSME and acc.atomic cases must fail, the valid acc.wait hold).

**Measured** (through the guard, the private source tree; tier 2 enters no cell, nothing recorded): E1k's lists (10,975 sections
for the round trip, 8,671 for diag's judge with `--verify`) on the branch's start `mlir2-1208` 9c206776e (equal to D-format4's
final rows) and on the branch, row by row. The round trip: 18 rows from `fail` to `pass` (the 18 above), no other row changed in
status, reason or stats (10,512 pass, 453 error, 10 fail). Diag's judge: 63 rows to `:pass`, none away from it: 39 `:fail`
(GPU/invalid.mlir #40-#43, #46, #47; OpenACC/invalid.mlir #0-#14, #16, #19-#23, #29-#36, #38, #59,
#86, #87) and 24 `:refused` (SPIRV/IR/control-flow-ops.mlir #40, #41, #44-#46; function-decorations.mlir
#5-#10; structure-ops.mlir #5-#15, #40; SparseTensor/invalid.mlir#97): 5,523 pass, 1,286 left, 1,181 refused, 681 fail (was 5,460,
1,286, 1,205, 720). The core tier did not move: `ops-test` 0 failing; `bin/repr-mlir roundtrip` ok against `read-results.edn`
(core-tier 9,343: 8,807 pass, 2 `:empty-entry-block`, 534 `:expects-errors`; core-conversion 784 of 785; samples 10 of 10);
`print-check` 184 files, 181 pass, 3 refused; `diag check --verify expects valid` ok (expects 2,723: 2,265 pass, 0 fail, 458 left;
valid 4,707 of 4,707); the oracle (pack, ingest, judge): 7,523 sections, 5,983 pass, 1,540 expected-error, the generic and
canonical judges ok with their controls. gate_key 7ba746101d6c14baf188, unchanged.
