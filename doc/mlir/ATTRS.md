# repr/mlir's dialect attributes and types (ML4, queue 633 track F)

As built, 2026-12-08. The dialects' attributes and types (`#llvm.linkage<internal>`, `!llvm.struct<(i32, ptr)>`,
`#dlti.dl_spec<...>`) read into structured forms and print back, by three parts: a declarative format engine interpreted
from `mlir/ods.edn` (`arbace.repr.mlir.attrs`), the enum attributes (in the same namespace), and hand ports of the C++
syntax the formats do not cover (`arbace.repr.mlir.attrs.<dialect>`). All of it is a port of the LLVM Project at
llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of `test/mlir/corpora.edn`), read in place, rule for rule; no
code copied. The contract with tracks D, E1 and E2 is doc/mlir/ASM-API.md; the reader and printer are doc/mlir/SPEC.md's (D's).

## The forms

- `(dialect-attr "D" "MNEMONIC" {PARAMS})` and `(dialect-type "D" "MNEMONIC" {PARAMS})`: PARAMS a map from the ODS
  parameters' names (as keywords) to their values. An optional parameter that is absent, or equal to its default, is left out
  (MLIR's value is then the same). An attribute with a self type (`AttributeSelfTypeParameter`) keeps a written trailing type
  as a fifth element: `(dialect-attr "ptr" "address" {:value 4096} (dialect-type "ptr" "ptr" {...}))`.
- A parameter's value is the form of its C++ type, as FieldParser reads it: integers (a long, a bigint past 64 bits), strings,
  builtin attributes and types (builtin's forms), dialect attributes and types (these forms), arrays (vectors), affine maps
  (affine's forms), `std::optional` absent when not written. An enum parameter holds its case's string (`"internal"`); a bit
  enum a vector of case strings (`["nnan" "ninf"]`); a `StringRefParameter` a string.
- Hand ports keep the same heads. LLVM's types: `!llvm.struct<"name", (i32, ptr)>` is
  `(dialect-type "llvm" "struct" {:name "name" :body [...] :packed false})`, an opaque struct `{:name N :opaque true}`, a
  recursive reference `{:name N}` inside its own body. A DLTI entry is `(dialect-attr "dlti" "dl_entry" {:key K :value V})`,
  K a string or a type form. GPU's types (`!gpu.async.token`, `!gpu.mma_matrix<16x16xf16, "AOp">`) and the test dialect's
  (`!test.int<signed, 8>`, `!test.test_rec<a, test_rec<a>>`) likewise.
- The spellings MLIR normalizes are not kept in the structured form: `0x1` reads as `1`, a nested `!llvm.array` prints as
  `array`, a struct's parameters print in declaration order, defaults are elided, whitespace and comments go. Mode `:full`
  keeps the written text (SPEC.md's layer), so the source prints back byte for byte whatever the structured print gives.
  A float's spelling is kept as builtin's float forms keep it (`(float "2.")`), where MLIR prints `2.000000e+00`.
- An unregistered dialect's symbol, and a registered one whose syntax is not ported, stays opaque, as before ML4.

## The format engine (`arbace.repr.mlir.attrs`)

Interpreted from the table, not generated: a def's `:assembly-format` is lexed and parsed as `mlir/tools/mlir-tblgen/
FormatGen.cpp` does (`format-tokens`, `parse-format`), and run by the semantics of `AttrOrTypeFormatGen.cpp`'s generated
`parse`/`print`:

- elements: literals (with `shouldEmitSpaceBefore`'s spacing), `$param`, `params`, `struct(params)` and `struct($a, $b)`
  (any order on read, `duplicate or unknown struct parameter name`, `struct is missing required parameter`), `custom<Name>(...)`
  through registered directives, `qualified(...)`, optional groups `(...)?` with their anchor and else-group, `ref(...)`.
- FieldParser (`mlir/include/mlir/IR/DialectImplementation.h`): a parameter's parser and printer chosen by its C++ type
  (`field-of`): integer widths with their range checks, `std::string`, `std::optional<T>`, `SmallVector`/`ArrayRef`, `AffineMap`,
  the dense arrays, enums, the dialect's own attribute and type classes (parsed stripped, `parseCustomAttributeWithFallback`'s
  `invalid kind of attribute specified`), builtin attributes and types; a parameter's own `:parser`/`:printer` C++ text names a
  registered hand port, else the symbol is unported.
- `printStrippedAttrOrType` (`OpImplementation.h`): a nested def of the dialect prints without its `#dialect.` prefix when the
  parameter's class is its own (`compileUnit = <id = ...>`). `AttrOrTypeDefGen.cpp`'s dispatcher: the mnemonic, then the body with
  `needsLeadingSpace`; a def with a mnemonic and parameters but no format and no custom flag reads with the empty format
  (`with-empty-format`, the generated `parse` that reads nothing more).
- The dialect's generated `parseAttribute`/`parseType` (useDefaultAttributePrinterParser) for every dialect whose table has defs
  of the kind: the generated dispatch (`KeywordSwitch`: `expected valid keyword` without a mnemonic), else `unknown attribute
  `M` in dialect `D`` (`unknown  type`, MLIR's two spaces); an extensible dialect's unknown mnemonic (a dynamic attribute or type,
  C++ at run time) is unported unless the port registers its dynamic definitions (`register-dynamic!`, the test dialect's).

### Enum attributes

`EnumAttr`, `EnumInfo` and bit enums by `mlir/tools/mlir-tblgen/EnumsGen.cpp` and `mlir/include/mlir/IR/EnumAttr.td`: the
cases' keywords (`symbolize-int`), the bit enums' separators and groups (`symbolize-bits`, `stringify-bits`: the multi-bit
cases first, as `stringifyXxx`), `printBitEnumQuoted` (one quoted string, `"Definition|Optimized"`; the key `:print-quoted`
that `arbace.mlir.ods` adds at 2fdf79a2f), the enums' own `:parser` texts (`EnumAttrInfo`'s `parseOptionalKeyword` with its
message, `expected one of [...] for LLVM linkage types, got: X`). SPIR-V's enums are anonymous records (`SPIRV_I32Enum<...>`,
absent from the table's `:enums`): their cases come from the parameter's parser text (`enum-from-parser-text`).
`parse-op-enum-attr` and `print-op-enum-attr` read and print an op's enum attribute by its attribute def, for the op ports.

## The hand ports (`arbace.repr.mlir.attrs.<dialect>`)

Each registered with `register-dialect!` (the dialect's `parseAttribute`/`parseType` hooks), `register-def!` (one def's C++
`parse`/`print`) or `register-directive!` (a `custom<Name>` of an attribute or type format), citing its source at the pin:

| namespace | source (llvmorg-23.1.5) | what |
|---|---|---|
| `attrs.llvm` | `mlir/lib/Dialect/LLVMIR/IR/LLVMTypeSyntax.cpp` | `LLVMDialect::parseType`/`printType`: the types' keywords without `!llvm.` inside one another, the struct types (literal, identified, packed, opaque, recursive: `parseStructType`'s cyclic stack, `identifier already used for an enclosing struct`, `struct without a body only allowed in a recursive struct`, `only identified structs can be opaque`), `ptr`, `array`, `func`, `target` |
| | `LLVMTypes.cpp` | `custom<FunctionTypes>`, `custom<ExtTypeParams>` |
| | `LLVMAttrs.cpp` | `ConstantRangeAttr::parse/print`, `custom<ExpressionArg>` (DIExpressionElemAttr: the DWARF operations' arguments) |
| | `LLVMAttrDefs.td` | `LLVM_DIParameter`'s DWARF names (tags, languages, encodings, calling conventions, operations), `LLVM_TBAAMemberAttrArray` |
| `attrs.dwarf` | `llvm/include/llvm/BinaryFormat/Dwarf.def`, `llvm/lib/BinaryFormat/Dwarf.cpp` | the DWARF names with their values (`getTag`, `getLanguage`, `getAttributeEncoding`, `getCallingConvention`, `getOperationEncoding` and their inverses; Dwarf.cpp's `DW_OP_LLVM_` extensions) |
| `attrs.gpu` | `mlir/lib/Dialect/GPU/IR/GPUDialect.cpp` | `GPUDialect::parseType`/`printType` (`async.token`, `mma_matrix`, `named_barrier`, the sparse handles), `custom<Object>` |
| `attrs.x86` | `mlir/lib/Dialect/X86/IR/X86Dialect.cpp` | `amx::TileType::parse/print` |
| `attrs.dlti` | `mlir/lib/Dialect/DLTI/DLTI.cpp` | `DataLayoutEntryAttr`, the entry lists of `MapAttr`, `DataLayoutSpecAttr`, `TargetDeviceSpecAttr`, `TargetSystemSpecAttr` (`parseKeyValuePair`, `parseAngleBracketedEntries`) |
| `attrs.transform` | `mlir/lib/Dialect/Transform/IR/TransformDialect.cpp` | `parseType`/`printType`, `parseAttribute`/`printAttribute`: the mnemonic, then the class's parse (the dialect's and its extensions' types) |
| `attrs.test` | `mlir/test/lib/Dialect/Test/TestTypes.cpp`, `TestAttributes.cpp` | `TestDialect::parseType`/`printType` (`test_rec`, `unknown type!`), `TestRecursiveAliasType`, `TestIntegerType`, `SlashAttr`, `custom<ConditionalAlias>`, `custom<CustomStructAttr>`, `custom<CustomOptStructFieldAttr>`, `custom<CustomFloatAttr>`, the dialect's dynamic attributes and types (`dynamic_singleton`, `dynamic_pair`, `dynamic_custom_assembly_format`: their verifiers' messages) |
| `attrs` | `mlir/lib/IR/ExtensibleDialect.cpp` | the dynamic definitions (`register-dynamic!`): `typeOrAttrParser`, `typeOrAttrPrinter`, `DynamicAttr::parse`'s `getChecked` at the name; a form `{:params [A ...]}` |

`attrs.llvm` also holds the helpers E1's llvm ops use (`llvm-type-kind`, `llvm-struct-body`, `llvm-array-element-type`,
`llvm-function-type-parts`, `llvm-enum-attr`, `llvm-compatible-type?`, ...). `attrs.all` loads every port;
`arbace.repr.mlir.dialects` requires it.

### The DWARF names

`attrs/dwarf.ae` was made by hand with grep and awk over the pinned `Dwarf.def` (the `HANDLE_DW_TAG`, `_LANG`, `_ATE`, `_CC`
and `_OP` lines, each name with its value), then Dwarf.cpp's eight `DW_OP_LLVM_` names appended; a name's trailing `)` of the
`_CC` lines' macro was stripped (found by the check: `DW_CC_normal)`).

## Integration with D's `arbace.repr.mlir.asm`

- Builtin's `parseExtendedAttr`/`parseExtendedType` (D's `builtin.ae`) read a dialect symbol's trailing `: T`, then call the
  dialect's registered hook on the symbol's body; nil keeps the opaque form. F's hooks are wrapped (`guarded`): a part not
  ported throws `{:mlir/unported WHAT}`, recorded in the parse's state (`unported-notes`) and the symbol stays opaque.
- `register-form-printer!` makes D's printer print the two heads anywhere (an op's attributes, a type list, a nested symbol).
- Every def with a mnemonic is registered with `asm/register-attr-def!`/`register-type-def!` (`:parse`, `:print-stripped`,
  `:cpp-class`) and its class (`register-attr-class!`, `register-type-class!`: `mlir::LLVM::LinkageAttr`, the short name when
  unique), which D's op format engine uses for a `$attr` of a dialect class (`parseCustomAttributeWithFallback`) and for its
  stripped print; `LLVMStructType` (C++ only, no ODS def) is registered by hand. A parameter of a dialect class checks the
  value's kind (`invalid kind of attribute specified`) through an alias's value too (`asm/attr-alias-value`, the aliases
  defined so far), as MLIR resolves the alias before the `dyn_cast`.
- A def's C++ `verify` (genVerifyDecl) is registered with `register-verify!` and run by the generated parse's `getChecked`,
  its message at the body's start: `TargetFeaturesAttr::verify` (`LLVMAttrs.cpp`), `LLVMByteType::verify` (`LLVMTypes.cpp`), the
  test dialect's dynamic definitions' verifiers; the other defs' verifiers are not ported (the table does not mark
  genVerifyDecl; `.tmp/f/verify-cands.py` lists the symbols read on a line an `expected-error` targets).

## The check: `bin/repr-mlir attrs` (`make mlir-attrs`, `make mlir-attrs-record`)

Every dialect attribute and type written in the core tier's sections (`test/mlir/corpus-tier.tsv`; a `#d.x<...>`, `!d.x`,
`#d<...>` token of the lexical level) is read at its place by the registered parsers, with the section's aliases; its form
printed; the print read again. Verdicts (`arbace.repr.mlir.attrs.check`):

- `:canonical`: printed as written; `:normalized`: printed otherwise, the print reading again to the same form (MLIR's own
  print differs from the text the same way; mode `:full` keeps the text); `:partial`: structured, a symbol inside opaque;
  `:opaque`: no parser for the dialect (an unregistered dialect, or a registered one not ported); `:unported`: a part not
  ported, named; `:error-expected`: MLIR's error in a section that expects diagnostics.
- Failures: `:error` (an error in a section that expects none), `:differs` (the print reads to another form, or not at all),
  `:print-fails`, `:exception`.

`--record` writes `test/mlir/attrs-results.edn` (`[SYMBOL VERDICT COUNT]`, SYMBOL the dialect, `#`/`!` and the mnemonic);
a plain run compares (`the run equals the record`) and fails on any failure verdict or any changed count, then runs the
negative controls, `test/mlir/controls-attrs.edn`:

- 36 cases, each a text with its verdict and MLIR's message where it is an error (`#llvm.linkage<intrenal>`,
  `#nvvm.shape<m = 16, n = 8>`, `#nvvm.shape<m = 16, m = 8, k = 16>`, `!llvm.struct<"a">`, `!llvm.struct<opaque>`,
  `!x86.amx.tile<?x16xbf16>`, `#dlti.target_device_spec<>`, `#test<"x" -> "y">`, `!test.dynamic_pair<f64>`, `!test.nosuch`, `#llvm.target_features<["sme"]>`, `!llvm.byte<8388608>`, ...;
  `#llvm.di_expression<>` canonical and `#llvm.di_expression<[]>` MLIR's error: `LLVM_DIExpressionAttr`'s format
  ``` `<` ( `[` $operations^ `]` ) : (``)? `>` ``` (`LLVMAttrDefs.td`) prints the group only for a non-empty list, and after
  `[` the `ArrayRef`'s `FieldParser` (`DialectImplementation.h`) calls `parseCommaSeparatedList(Delimiter::None)`
  (`Parser.cpp`), which parses a first element unconditionally: `DIExpressionElemAttr`'s opcode, `parseKeyword`'s
  `expected valid keyword` (`OpImplementation.h`) at the `]`);
- 3 swaps: a symbol's parameter changed in the text (`linkage` to `private`, `nvvm.shape`'s `k` to 32, `!llvm.ptr`'s
  address space to 3), whose form must differ from the original's;
- the record itself: one count changed must fail the comparison, the record unchanged must pass.

Work files in `.tmp/repr-mlir/attrs/` (`run.tsv`: ID, offset, symbol, verdict, form key, detail; `run.summary.tsv`).
`REPR_MLIR_ODS` names another table (F's runs used their own until the coordinator regenerated `mlir/ods.edn` with
`:print-quoted`, add330457).

## Measured (2026-12-08, `.tmp/f/measure/` of the track's worktree)

`bin/repr-mlir attrs` over the core tier, on the table with `:print-quoted`, at 28ccef2b5 (D through 3ea31b2cc and E1 merged):
26,560 dialect symbol occurrences in 29 dialects and 229 symbols (dialect, sigil, mnemonic), 24 s, peak RSS 1.07 GB.

| verdict | count |
|---|---|
| canonical | 26,034 |
| normalized | 426 |
| error-expected | 36 |
| unported | 10 |
| opaque | 54 |

Structured: 26,460 of 26,560 (99.6%); of the 26,514 in registered dialects, 26,460 structured, 36 MLIR's rejections, 10
unported, 8 opaque. No `:error`, `:differs`, `:print-fails` or `:exception`. Every one of the 36 error-expected symbols fails
with the message of an `expected-error` of its section (checked by substring, 36 of 36; `.tmp/f/measure.py`). Of the 229
symbols, 179 read structured at every occurrence, 15 at some, 35 at none (23 of them in unregistered dialects).

By dialect (structured = canonical + normalized):

| dialect | total | structured | canonical | normalized | error-expected | unported | opaque |
|---|---|---|---|---|---|---|---|
| llvm | 13202 | 13186 | 12832 | 354 | 16 | 0 | 0 |
| transform | 7071 | 7071 | 7071 | 0 | 0 | 0 | 0 |
| nvvm | 5199 | 5199 | 5196 | 3 | 0 | 0 | 0 |
| test | 317 | 294 | 285 | 9 | 18 | 5 | 0 |
| omp | 146 | 146 | 143 | 3 | 0 | 0 | 0 |
| ptr | 123 | 123 | 120 | 3 | 0 | 0 | 0 |
| linalg | 122 | 121 | 121 | 0 | 1 | 0 | 0 |
| x86 | 81 | 81 | 81 | 0 | 0 | 0 | 0 |
| dlti | 67 | 67 | 18 | 49 | 0 | 0 | 0 |
| gpu | 58 | 58 | 56 | 2 | 0 | 0 | 0 |
| vector | 53 | 53 | 53 | 0 | 0 | 0 | 0 |
| shard | 21 | 21 | 21 | 0 | 0 | 0 | 0 |
| spirv | 13 | 8 | 8 | 0 | 0 | 0 | 5 |
| rocdl | 13 | 12 | 9 | 3 | 1 | 0 | 0 |
| xevm | 9 | 9 | 9 | 0 | 0 | 0 | 0 |
| arith | 4 | 4 | 4 | 0 | 0 | 0 | 0 |
| quant | 3 | 0 | 0 | 0 | 0 | 0 | 3 |
| sparse_tensor | 3 | 0 | 0 | 0 | 0 | 3 | 0 |
| complex | 2 | 0 | 0 | 0 | 0 | 2 | 0 |
| pdl, ub, async | 2 each | 2 each | 2 each | 0 | 0 | 0 | 0 |
| shape | 1 | 1 | 1 | 0 | 0 | 0 | 0 |
| unregistered: foo, bar, unknown, bytecode, unregistered_dialect, unreg | 46 | 0 | 0 | 0 | 0 | 0 | 46 |

The rest, by symbol:

- opaque, registered but not ported: `!spirv.array` 5 (`SPIRVDialect::parseType`, `mlir/lib/Dialect/SPIRV/IR/SPIRVTypes.cpp`
  and `SPIRVDialect.cpp`), `!quant.uniform` 3 (`QuantDialect::parseType`, `mlir/lib/Dialect/Quant/IR/TypeParser.cpp`).
- unported (10): `#sparse_tensor.encoding` 3 (`SparseTensorEncodingAttr::parse`); `#complex.number` 2
  (`Complex_NumberAttr`'s C++ parse, APFloat); `#test.e1di64_elements` 2 and `#test.i64_elements` 1 (the elements attributes'
  resource handles); `!test.ap_float` 1 (an APFloat parameter); `#test.sub_elements_access` 1.
- error-expected (MLIR's rejections, 36): `llvm # cconv`, `llvm # mlir.module_flag`, `rocdl # buffer_oob_mode_flag`,
  `!llvm.struct` 3, `!llvm.tensor`/`!llvm.f32`/`!llvm.ifoo` 4, `!llvm.target` 2, `llvm # target_features` 3, `!llvm.byte` 2,
  `linalg # elementwise_kind`, `test # bit_enum`, `test # custom_float` 5 (D's `parse-float`), `test # custom_struct` 7,
  `test # <enum>` 1, the test dialect's dynamic definitions' verifiers 4 (`expected 0 type arguments, but had 1`, ...).
- normalized (426): whitespace and comments inside the symbol (the bulk of llvm's debug info attributes), a nested `!llvm.`
  prefix dropped (61), nested debug info attributes printed stripped (57), `dlti.dl_spec`'s entries printed as `KEY = VALUE`
  (49), defaults elided (`#nvvm.target<chip = "sm_75">` is `#nvvm.target`), struct parameters in declaration order, a
  dictionary's keys sorted, hexadecimal integers in decimal (`#gpu.mask<0x1>`),
  `dynamic_custom_assembly_format<f32 : f64>` as `<f32:f64>`.

On the integration's `mlir/ods.edn` (no `:print-quoted` yet): 45 `:error`, the debug info flags written quoted
(`di_subprogram` 40, `di_derived_type` 3, `di_composite_type` 2): that table must carry the key before F's record holds. It does since add330457.

### The other levels with F's ports registered

- `bin/repr-mlir check` (the lexical level, `lex.ae`'s dialect-body path): unchanged, 9,332 pass and 11 expects-errors of
  9,343 sections, the samples 10 of 10, its controls hold, ok.
- `bin/repr-mlir roundtrip core-tier samples` (the read level). With D alone (30b721474): core tier 274 pass, 89
  expects-errors (D's alone: 283 and 78); 11 sections more expect errors and now fail with MLIR's error
  (`IR/custom-struct-attr-roundtrip.mlir#1-#7`, `IR/custom-float-attr-roundtrip.mlir#5`, `Dialect/LLVMIR/func.mlir#14`,
  `Dialect/LLVMIR/invalid.mlir#210`, `Dialect/LLVMIR/rocdl.mlir#23`), 2 custom sections now pass (`llvm.blockaddress`), and 53
  move past a format D refused for want of an attribute class (omp's `data_sharing_type`, ...) to their next blocker (49 a C++
  op, 4 another format). With D (3ea31b2cc), E1 (mlir2-1208 at 88c1221d0) and F at 28ccef2b5: core tier 4,731 pass, 3,551
  custom-cpp, 381 custom-directive, 9 custom-syntax, 311 expects-errors, 360 format-engine, none unclassed (E1's three
  `Target/LLVMIR/llvmir-invalid.mlir#34-#36` now fail with their expected `target features ...`; `Dialect/LLVMIR/tbaa-invalid.mlir#0-#1`
  with `invalid kind of attribute specified`), 69 s, peak RSS 1.61 GB. Two samples are invalid MLIR once the test dialect is
  registered: `test/mlir/read-samples.mlir#3`'s
  `tensor<2x!test.string>` (no such test type: `unknown type!`) and `#6`'s `!test<"opaque data">` and `#test<"x" -> "y">`
  (`expected valid keyword`); they fail with these and so do three of the read level's controls (`_control/full-samples-vs-core`,
  `_check/full-samples-6-itself`, `_control/attr-samples-3`): see DECISION 633-F1 below.

## Decisions

- DECISION 633-F1, the samples' test dialect symbols MLIR rejects. (a) Their three symbols in an unregistered dialect
  (line 30 `!opq.string`, line 72 `!opq<"opaque data">`, line 74 `#opq<"x" -> "y">`), the sections' intent kept, then
  read-results re-recorded: checked on a scratch copy, the samples 10 of 10 pass and the two controls behave; (b) F keeps a
  registered dialect's unknown or mnemonic-less symbol opaque. Recommended (a): (b) accepts what MLIR rejects.
  `read-samples.mlir` is not F's file.
- Float spellings: `custom<CustomFloatAttr>`'s value keeps its spelling, as builtin's float forms do (D's convention), where
  MLIR prints `printFloatValue`'s `2.000000e+00`; a canonical float print is the forms' printer's to add, for every float.
- Parameter order: a struct format reads in any order and prints in declaration order (MLIR's); `:normalized`, `:full` keeps
  the text.

## Left

- Not ported: SPIR-V's types (`SPIRVDialect::parseType`), quant's (`TypeParser.cpp`), `SparseTensorEncodingAttr`,
  `Complex_NumberAttr` and `TestTypeAPFloat` (APFloat parses), the test dialect's elements attributes (resource handles) and
  `TestSubElementsAccessAttr`; the other dialects' C++ syntax the core tier does not write (amdgpu, nvgpu, emitc's opaque
  types, ...). `TestIntegerType::verify` fails past 8 bits without a message of MLIR's; F's message is its own.
- The defs' C++ verifiers beyond the three ported (`ModuleFlagAttr::verify`'s `verifyModuleFlagValue`, the ODS parameter
  constraints' `genVerifyInvariants` of `test.type_pred_trait_combined`, ...), with a table key for genVerifyDecl (H's).
- DECISION 633-F1's sample edit (the coordinator's) and the re-record of `test/mlir/read-results.edn`.
