# MLIR's bytecode (ML7's bytecode half)

As built on `mlir2-L-bytecode` (queue 633, track L, 2026-12-08): MLIR's bytecode read into the MLIR forms and written
back, as mlir-opt reads and writes it at llvmorg-23.1.5, with its checks (`bin/repr-mlir bytecode`). The survey's plan is
doc/mlir/MLIR-SURVEY.md, ML7 and MLS16 (a).

## 1. The verbs

`bin/repr-mlir bytecode VERB` (`bin/lib/repr-mlir/bytecode.bash`, namespace `arbace.repr.mlir.bytecode`; Makefile
`mlir-bytecode-*`):

| verb | what it does |
|---|---|
| `read FILE.mlirbc [-o OUT.ae]` | the file's forms as `.ae` text, its layer in the last line; a read error as mlir-opt prints it (`FILE:0:0: error: ...` and the producer's note), exit 1 |
| `write IN.ae\|IN.mlir [-o OUT] [--version N] [--producer P] [--elide-resource-data]` | forms written as bytecode, as `mlir-opt -emit-bytecode` writes them (an `.ae` from `read` with its layer: the file's own version, producer and use-list orders unless given) |
| `roundtrip [--record] [FILE...]` | each `.mlirbc` of the pin's `mlir/test` (all 34 by default) read, written back byte for byte, its generic print read again to the same forms and that text written to the same bytes |
| `check [--record] [--version N] [--only RE] [--controls FILE] [runs] [samples] [bytecode-tests] [core-tier]` | `runs`: the RUN lines of `test/Bytecode`, `test/Dialect/Builtin/Bytecode`, the LLVM dialect's eight `--verify-roundtrip` tests (since L2) and the pin's other eight bytecode tests (since L3) run as lit runs them; the others: each section's text written to bytecode (at version N, default 6), read back to the same normal form and written again to the same bytes |
| `td [--record]` | `mlir/bytecode-builtin.edn`, (since L2) `mlir/bytecode-llvm.edn` and (since L4) `mlir/bytecode-quant.edn` regenerated from the pin's `BuiltinDialectBytecode.td`, `LLVMDialectBytecode.td` and `QuantDialectBytecode.td`, and (since L3) `mlir/bytecode-props.edn` from the op records of the dialects whose ops have native properties, compared byte for byte, each with its negative control |

Rows against `test/mlir/bytecode-results.edn`, every non-pass in a class of `test/mlir/divergences-bytecode.edn` (goi's
format), the negative controls of `test/mlir/controls-bytecode.edn` failing and their checks passing. `REPR_MLIR_THREADS`
(default 4): the files or sections judged at once in the one process.

**Queue 871, ruled (the user, 2026-12-21, "accept with the additions"):** 871's decisions (a)-(f) stand, each with the
review's addition: (a) the known-row form `{:status S :reason R}`, plus an optional `:detail RE` that the result's detail must
match (F4, item 300); (b) a bare reason excuses nothing, Go's forms converted (f); (c) rule 1's exemptions (the source itself,
the sides of one process), plus a "no form" guard where the read always yields a wrapper form (Haskell, Rust, C++; Java's read
does not, doc/classes/PRINTER-NOTES.md); (d) each judge's plan as built, with the floor against an empty plan; (e) C's and
Python's class -> levels tables moved into the known files, each class's `:levels`; (f) Go's level -> status map, with reap's
reader, a reap self-test case and a check of the listed levels and statuses. F5, ruled "in each crop's fragment":
`test/judges/mlir.bash` runs as the gate step `mlir-rt-judges` (test/gate/crops/mlir.edn and test/gate/steps.edn), when the
crop's paths change.

Queue 871's rules (after-tag 214 and 215; ruled by the user (2026-12-21, "accept with the additions")): a run of a whole kind
(`roundtrip` and `runs` with no files named, a text corpus whole or by `--only`) holds the record's rows of that kind, a
recorded row the run has not failing as `recorded, not run: ID` (rule 2; until 871 a row the run's list lost was missed);
a run of files named holds only its rows. A text corpus by `--only RE` holds the rows of its own corpus that RE finds,
and `--record` rewrites those alone (the review of 871, F3: an unanchored RE also found other corpora's rows, which then
failed as not run, or were dropped from the record). Rule 3 held already: a row's result and reason must be the record's.
Planted cases: test/judges/mlir.bash.

## 2. Sources (all at the pin, `llvm-project-23.1.5.src.tar.xz`, the pin of `test/mlir/corpora.edn`)

Read from `/root/arbace-mac/.tmp/mlir/src/llvm-project-23.1.5.src/` (the shared extraction); `llvm/lib/Support/APFloat.cpp`,
`APInt.cpp` and `llvm/include/llvm/ADT/APFloat.h`, which that extraction does not hold, were extracted from the same tarball
into the worktree's `.tmp/llvm-src/llvm-project-23.1.5.src/` (scratch, not committed).

| namespace | ports |
|---|---|
| `arbace.repr.mlir.bytecode-io` | `mlir/include/mlir/Bytecode/Encoding.h` (magic, versions 0-6, sections, the op mask); `BytecodeReader.cpp`'s `EncodingReader` (the prefix varints, their errors); `BytecodeWriter.cpp`'s `EncodingEmitter` (`emitVarInt`, `emitMultiByteVarInt`, `emitSignedVarInt`, sections and alignment) |
| `arbace.repr.mlir.bytecode-td` | `mlir/tools/mlir-tblgen/BytecodeDialectGen.cpp`'s reading of `mlir/include/mlir/IR/BuiltinDialectBytecode.td` and (L2) `mlir/include/mlir/Dialect/LLVMIR/LLVMDialectBytecode.td` (records by `arbace.tablegen`'s evaluator): the tables `mlir/bytecode-builtin.edn` and `mlir/bytecode-llvm.edn`, data, not code |
| `arbace.repr.mlir.bytecode-td`'s `props-table` (L3) | `mlir/tools/mlir-tblgen/OpDefinitionsGen.cpp`'s reading of an op's properties (`Operator`'s arguments: each `Property` record's `storageType`, `writeToMlirBytecode`, `readFromMlirBytecode`, an `OpVariable`'s constraint unwrapped) over `mlir/include/mlir/Dialect/Affine/IR/AffineOps.td`, `LLVMIR/LLVMOps.td`, `Ptr/IR/PtrOps.td` and `mlir/test/lib/Dialect/Test/TestOps.td`, `TestOpsSyntax.td` (the dialects of `mlir/ods.edn`'s ops with properties): the table `mlir/bytecode-props.edn`, 45 operations, 93 properties |
| `arbace.repr.mlir.bytecode-props` (L3) | `OpDefinitionsGen.cpp`'s `genPropertiesSupport` (the order: the attributes by name, the properties as declared, the segment sizes) and `genPropertiesSupportForBytecode`; the bytecode code of `mlir/include/mlir/IR/Properties.td`'s families (`BoolProp`, `UnitProp`, `IntProp`, `StringProp`, `ArrayProp`'s list, `writeMlirBytecodeWithConvertToAttribute`) and `EnumAttr.td`'s `EnumProp`, matched text for text; `mlir/lib/IR/ODSSupport.cpp`'s `convertToAttribute`/`convertFromAttribute` (integers as `IntegerAttr`, `SmallVector<int64_t>`/`<int32_t>` as `DenseI64ArrayAttr`/`DenseI32ArrayAttr`) beside track D2's `arbace.repr.mlir.props` (the families' values, defaults and initial values) |
| `arbace.repr.mlir.bytecode-quant` (L4) | `mlir/lib/Dialect/Quant/IR/QuantDialectBytecode.cpp` (`readDoubleAPFloat`, `readOptionalSignedVarInt`, their writers, the interface) over `mlir/bytecode-quant.edn` (QuantDialectBytecode.td's seven types, the records of the dialect BytecodeDialectGen selects); `mlir/lib/Dialect/Quant/IR/TypeParser.cpp` (the quant types' parse and print: `parseStorageType`, `parseQuantParams`, `printStorageType`, `printQuantParams`, `printDenseQuantizationParameters`) and `QuantTypes.cpp` (the storage types' default ranges, QuantStorageTypeInterface); `OpImplementation.h`'s double print (an `APFloat` through `printFloatValue`) |
| `arbace.repr.mlir.bytecode-llvm` (L2) | `mlir/lib/Dialect/LLVMIR/IR/LLVMDialectBytecode.cpp` (`readOptionalArrayRef`/`writeOptionalArrayRef`, `readOptionalInt`/`writeOptionalInt`, `LLVMDialectBytecodeInterface`); the members of `mlir/bytecode-llvm.edn` mapped to and from the parameters of `LLVMAttrDefs.td` as track F's forms hold them (`mlir/ods.edn`, `arbace.repr.mlir.attrs`: DWARF names by `arbace.repr.mlir.attrs.dwarf`, enums by EnumsGen's stringify, AttrOrTypeFormatGen's struct printer's `!(getX() == T())` for the parameters left out) |
| `arbace.repr.mlir.bytecode-builtin` | `mlir/lib/IR/BuiltinDialectBytecode.cpp`'s helpers (the dense i1 packing, `readPotentiallySplatString`, `FileLineColRange`'s values); `mlir/lib/IR/AttributeDetail.h`'s `getKey` (a splat when all elements are equal); `AsmPrinter.cpp`'s `printDenseElementsAttrImpl`, `printDenseIntElement`, `printDenseArrayAttr` |
| `arbace.repr.mlir.apfloat` (`apfloat.ae`, shared with the printer since L2) | `llvm/lib/Support/APFloat.cpp` (the semantics table of every builtin float type, `initFromIEEEAPInt`, `convertIEEEFloatToAPInt`, one rounding `round-rational` for `convertFromString` and `convert`, one `toString`), `APInt.cpp`'s printing; `AsmPrinter.cpp`'s `printFloatValue`; the parser's literal reading (`StringRef::getAsDouble`, then `convert`). Track E2b's and track L's ports unified by L2 (§9) |
| `arbace.repr.mlir.bytecode-read` | `mlir/lib/Bytecode/Reader/BytecodeReader.cpp` (every section, versions 0-6, the lazy-loading structure read eagerly, its error messages), `BuiltinDialectBytecode.cpp`'s `readAffineExpr` through `arbace.repr.mlir.affine-simplify` (track K's port of `AffineExpr.cpp`'s constructors), `BuiltinAttributes.cpp`'s `DenseArrayAttr::verify` size check |
| `arbace.repr.mlir.bytecode-dialects` | `OpDefinitionsGen.cpp`'s `genPropertiesSupportForBytecode` and the legacy segment-size index (`AttributeMetadata`'s count before `operand_segment_sizes`, the attributes alone: the native properties come after it); `mlir/test/lib/Dialect/Test/TestDialectInterfaces.cpp` (`TestBytecodeDialectInterface`), `TestOpDefs.cpp` (`TestVersionedOpA`, `TestOpWithVersionedProperties`), `TestDialect.cpp`'s `getPropertiesAsAttribute`; `BytecodeImplementation.h`'s `readSparseArray`/`writeSparseArray` |
| `arbace.repr.mlir.bytecode-write` | `mlir/lib/Bytecode/Writer/IRNumbering.cpp` (the walk, reference counts, `groupByDialectPerByte`, isolation, dialect resources) and `BytecodeWriter.cpp` (string, dialect, attribute/type, IR, resource, properties sections, use-list orders), `BytecodeReader.cpp`'s `sortUseListOrder` and `AsmParser/Parser.cpp`'s order of uses (L7, §14); `OpDefinitionsGen.cpp:1646-1702`'s `populateInherentAttrs` of the segment sizes (always appended, from the storage: zeros when the forms give none; the native properties never, L3); `AsmPrinter.cpp`'s `FallbackAsmResourceMap` (`buildResources`), `Parser.cpp:2662`'s `ParsedResourceEntry::getKind` |
| `arbace.repr.mlir.bytecode` | the verbs; lit's RUN-line semantics (`llvm/utils/lit`: pipefail, `not`, `2>&1`, `%s %S %p %t`), `MlirOptMain.cpp`'s options of the bytecode tests; `test/lib/IR/TestUseListOrders.cpp` (L7) |

## 3. The reader

Versions 0 to 6 and every section (string, dialect, attribute/type and offsets, IR, resource and offsets, properties), with
BytecodeReader.cpp's errors word for word (the 24 invalid files' RUN lines pass on them). The builtin dialect's attributes
and types are read by interpreting the table `mlir/bytecode-builtin.edn` (BuiltinDialectBytecode.td as
BytecodeDialectGen.cpp reads it); an attribute or type stored as its assembly text (any dialect without a custom encoding)
is read by the text reader (`arbace.repr.mlir.builtin`, F's `dialect-attr`/`dialect-type` forms). The test dialect's
encodings and versioned properties are ported (the corpus needs them); LLVM's are read through `mlir/bytecode-llvm.edn`
since L2 (§9); quant's through `mlir/bytecode-quant.edn` since L4 (§11). Operations come out as the generic forms, named as MLIR's printer names them. The layer keeps what the forms cannot
say: version, producer, dialect versions, registered flags, use-list orders, a location range's stored values.

Where MLIR's object is more than its print, the read form keeps the object in its metadata (DECISION 633-L2): an affine
map's or set's tree as the C++ reader rebuilds it (`readAffineExpr` calls `getAffineBinaryOpExpr`, which simplifies:
`build(parse(print(E)))` is not always E, e.g. Dialect/Affine/simplify-structures.mlir#6), a memref's identity layout the
print elides but which is not the parser's default (`affine_map<(d0)[s0] -> (d0)>`), a sparse attribute's indices and
values attributes (`sparse<[0], ...>`'s `tensor<1xi64>` indices print as the splat `0`, read back as `tensor<1x1xi64>`). The
writer and the normal form use them; the forms stay the print's.

## 4. The writer

Version 6 by default, any of 0-6 on request (`write --version`, an `.ae` from `read` keeps its file's), producer
"MLIR23.1.5" as mlir-opt's (`--producer`), the dialects' versions from the layer (the test dialect at 2.0 otherwise, as
mlir-opt's default config). The numbering is IRNumbering.cpp's (attributes and types by reference count, grouped by
dialect, op names likewise), sections as BytecodeWriter.cpp lays them out with their alignment. Properties: ODS's encoding of
the attribute properties and segment sizes (sparse arrays from version 6, a DenseI32ArrayAttr at the legacy index before),
the attribute dictionary with the inherent attributes merged below version 5; unregistered ops' properties from version 5.
Resources: the builtin dialect's blobs, the external resources (mlir-opt's FallbackAsmResourceMap: blobs, bools, strings),
the resource offset section always (its external count), `--elide-resource-data` writing no data and the entries still.

Use-list orders are written from the layer's (a file read and written back keeps them). Text input had none until L7 (DECISION
633-L5); since L7 the writer models the in-memory use order mlir-opt's parser leaves and writes the orders mlir-opt writes
(DECISION 633-L16, §14).

## 5. The checks

- **roundtrip**: read, write back (the file's version, producer and orders), compare bytes; print generically, read the
  print again, equal forms (asm/normalize, else the normal forms' entries); that text written, the same bytes.
- **runs**: each RUN line of `test/Bytecode/**`, `test/Dialect/Builtin/Bytecode/*` and (L2) the LLVM dialect's
  `--verify-roundtrip` tests (`Dialect/LLVMIR/{alias,bytecode,debuginfo,ifunc,indirectbr,mmra,ptr,roundtrip}.mlir`,
  `arbace.repr.mlir.bytecode/llvm-run-files`) and (L3) the pin's other tests with a bytecode RUN line (`other-run-files`:
  `Dialect/Math/ops.mlir`, `Dialect/Ptr/ops.mlir`, `Dialect/Quant/Bytecode/types.mlir`, `Dialect/SMT/{array,basic,bitvectors,integers}.mlir`,
  `IR/properties-bytecode-roundtrip.mlir`) as lit runs it: pipefail, `not`, `2>&1`,
  `%t` shared across a test's lines, mlir-opt simulated for `-allow-unregistered-dialect`, `-emit-bytecode`,
  `-emit-bytecode-version`, `-emit-bytecode-producer`, `-mlir-print-local-scope`, `-o`, `-split-input-file`,
  `-elide-resource-data-from-bytecode`, `-mlir-print-op-generic` (L3), `-verify-roundtrip` (its bytecode half, then the output as without it, as
  MlirOptMain.cpp's performActions: before L2 it printed nothing; anything else, a pass, `unsupported:`, classed), its output the
  canonical print (`asm/canonical-text` where an op printer is registered, generic otherwise; since L3 a text input's forms
  printed as read back from their bytecode, without the text's value and block names, DECISION 633-L7; since L4 named as
  AsmPrinter's SSANameState names them, DECISION 633-L9), FileCheck by
  `arbace.filecheck` (the line's own verdict), `cmp` and `llvm-strings` (P3's ports in arbace.mlir.lit.tools since L7, §14),
  `diff`. Errors as mlir-opt prints them. Since L7 also `-test-verify-uselistorder` and `-verify-diagnostics` over a text that
  expects no diagnostic (§14).
- **text**: a section's text read (`arbace.repr.mlir`), written at the version, read back: the same normal form (values
  numbered by definition, attributes and types by their writer entries, MLIRContext's uniquing; distinct ids renumbered by
  first occurrence; a registered op's properties merged with its attributes, since L3 an absent property at its storage's
  initial value, DECISION 633-L8; since L4 the resources read back too, each referenced dialect resource and every
  external one with the text's value), then written again to the same bytes.
  Corpora: `samples` (test/mlir/read-samples.mlir, oracle-samples.mlir and, since L4, bytecode-samples.mlir), `bytecode-tests` (the RUN tests' sections),
  `core-tier` (test/mlir/corpus-tier.tsv's sections with no expected-* directive, DECISION 633-L1: an expected
  diagnostic's input is invalid IR or a pass's error, the read level's to judge; in seven processes, each about 2.2 GB at
  its peak); with `--version N` the rows are `text-vN/...`.

Which tests expect the canonical print: every FileCheck'd one but bytecode-lazy-loading.mlir (its test pass prints
`"builtin.module"() ({`, `"func.func"() <{...}>` generically; its lines are classed with the passes). No RUN line passes
`-mlir-print-op-generic`; the registered ops their CHECK lines name in custom form are builtin.module (`module @X
attributes {...}`: attrs.mlir, types.mlir, builtin_fixed.mlir, resources*.mlir), func.func, arith.constant (i1_roundtrip),
test.graph_region (general.mlir), test.with_versioned_properties (its two lines classed, `:prop-custom-print`), and in
lines with a test pass test.isolated_region(s), test.one_region_op, test.two_region_op (lazy loading), spirv.module and
spirv.func; the unregistered ones (bytecode.*, unregistered.op, test.unknown_op, test.consumer, foo.asdf) are printed
generically by mlir-opt as here.

## 6. Measures (2026-12-08, worktree m2-l at mlir2-1208 f841552a7 merged)

The 34 files, declared versions (header): v0 23 (invalid files), v1 5, v5 3, v6 2, v127 1 (invalid-structure-version).
Read: 9 files (v1 4, v5 3, v6 2); versions 2, 3 and 4 occur in no file (the writer's sweep reaches them, text-v2..v4).

| file | version, producer | result |
|---|---|---|
| Bytecode/invalid/* (24 files) | v0 "test" (structure-producer: no NUL; structure-version: v127) | MLIR's error, class `:invalid-bytecode` |
| versioning/versioned-attr-1.12 | v1 "MLIR17.0.0git" | written at the test dialect's 2.0: bytes differ at 67, `:test-dialect-1.12` |
| versioning/versioned-attr-2.0 | v1 "MLIR17.0.0git" | byte for byte |
| versioning/versioned-op-1.12 | v1 "MLIR17.0.0git" | 189 B written for 167 (the upgrade's modifier), `:test-dialect-1.12` |
| versioning/versioned-op-2.0 | v1 "MLIR17.0.0git" | byte for byte |
| versioning/versioned-op-2.2 | v1 "MLIR17.0.0git" | "current test dialect version is 2.0, can't parse version: 2.2", `:invalid-bytecode` |
| versioning/versioned-op-with-native-prop-1.12 | v5 "MLIR17.0.0git" | 151 B written for 150 (value2), `:test-dialect-1.12` |
| versioning/versioned-op-with-native-prop-2.0 | v5 "MLIR17.0.0git" | byte for byte |
| versioning/versioned-op-with-prop-1.12 | v5 "MLIR17.0.0git" | byte for byte |
| versioning/versioned-op-with-prop-2.0 | v6 "MLIR18.0.0git" | byte for byte |
| Dialect/Builtin/Bytecode/builtin_fixed_0 | v6 "fixed" | byte for byte (5,470 B) |

| check | result |
|---|---|
| mlirbc (roundtrip) | 6 of 34 pass: every readable file but the three 1.12 downgrades; 3.5 s, 1.1 GB peak |
| run (RUN lines) | 46 of 67 pass; 18 a pass not simulated, 2 `:prop-custom-print`, 1 `:complex-dense-print` |
| text/samples, text-v5/samples | 15 of 16 (read-samples#9 uses undefined values) |
| text-v0..v4/samples | 14 of 16 (also read-samples#7: an unregistered op's properties below v5, as MLIR) |
| text{,-v0..v5}/bytecode-tests | 44 of 44 each |
| text/core-tier | 6,137 of 6,195 (the sections the read level reads among the 6,620 with no expected diagnostic); 48 LLVM custom encodings, 3 native properties, 6 test dialect interfaces, 1 undefined value (corrected by L2: this row said 51 and 5). Since L2: §9 |
| check (runs, samples, bytecode-tests) | 37.7 s, 1.19 GB peak |
| check core-tier | 2 min 1 s in seven processes, 2.24 GB peak |

By hand (oracles, never in a verdict; the VM's LLVM 23.1.7): `llvm-tblgen --print-records` of the pin's
BuiltinDialectBytecode.td gives the table's 26 attribute and 35 type codes in the same order; `REPR_MLIR_BC_FC_KEEP=DIR
bin/repr-mlir bytecode check runs` keeps each FileCheck stage's input and words, and FileCheck 23.1.7 run on the 49 gives
arbace.filecheck's exit on every one (44 pass; 5 fail: attrs.mlir's complex print, versioned_op_with_native_properties'
CHECK1 and CHECK3, and the two FileCheck controls). No case where 23.1.7 and the pin differ was found.

Controls (`test/mlir/controls-bytecode.edn`, 19; 24 since L2, §9): bytes (a file's written bytes against another file's), print, version
(7 and -1 refused, 0 written), FileCheck (a check prefix on the wrong input), text (a section's forms against another's, and
read-samples#7 at version 4 against itself: differs, at 5: same); `td`'s control (the table against a copy with one code
changed). Each fails as it must; each paired check passes.

## 7. Decisions

- **633-L1**: the core tier's text check takes the sections with no expected-* directive (6,620 of 9,343).
- **633-L2**: the read forms keep in their metadata what the print loses (§3); the writer and the normal form use it.
- **633-L3**: an unregistered op's properties written below version 5 are lost, as in MLIR (MLIRContext.cpp:903): by design.
- **633-L4**: LLVM's custom bytecode encodings (LLVMDialectBytecode.td) are not ported: the bytecode corpus has none; every
  attribute entry is checked (IRNumbering's numbering), refused with its mnemonic, classed (`:llvm-custom-encoding`).
  Superseded by **633-L4 (a)** (the coordinator, L2): ported through the same table reader (§9); the class is
  `:custom-encoding` (quant's types, an LLVM attribute held as text), with no row.
- **633-L5**: text input's use-list orders are not modelled (§4). Superseded by **633-L16** (L7, §14).
- **633-L6**: the mlir-opt of the RUN lines is simulated for the bytecode options only; a pass is `unsupported:` and classed.
- **633-L7** (L3): the runs print a text input's forms as read back from their bytecode (§10).
- **633-L8** (L3): an absent property holds its storage's initial value, in the writer and the normal form (§10).
- **633-L9** (L4): the runs print with the values and blocks named as AsmPrinter's SSANameState names them (§11).
- **633-L10** (L4): uselist_orders.mlir's two RUN lines stay classed: `-test-verify-uselistorder` is a test pass (§11).
  Superseded by **633-L16** (L7, §14): the pass simulated over the modelled use-lists; both lines pass.
- **633-L11** (L4): a composite property's code is generated from Properties.td's templates and compared with the record's
  text, never assumed from the storage type; the test dialect's own C++ is ported by hand, keyed by op and property (§11).
- **633-L12** (L5): a native property's values (storage, convertToAttribute, convertFromAttribute) are
  arbace.repr.mlir.props' family whenever it gives one (D4: ArrayProp, IntArrayProp, OptionalProp too), so the bytecode
  reads and writes the forms the text reader gives; the bytes stay the coding's (633-L11), the two agreeing shape for
  shape (§12).
- **633-L13**, **633-L14**, **633-L15** (L6): the oracle's bundle v2 (§13).
- **633-L16** (L7): a text input's use-list orders modelled from the parse and written as mlir-opt writes them (§14).
- **633-L17** (L7): a text that uses an undefined value is `:rejected`, by mlir-opt and by our writer (§14).

## 8. What is left

- LLVM's and quant's encodings checked against MLIR's own bytes: no `.mlirbc` of the pin carries one and the VM has no
  mlir-opt (§9, §11).
- Native properties (§10, §11): 91 of the table's 93 properties are coded; two are refused with the property named:
  `TestEnumPropAttrFormAlways` (an enum property stored in its custom attribute) and test.with_versioned_properties'
  `VersionedProperties` beyond its hand-written op. No row of the corpora has either. Their bytes are not compared with
  MLIR's own: no `.mlirbc` of the pin has a native property but the test ops' hand-written ones.
- Another dialect's DenseElementTypeInterface type (tosa's), resources of a dialect but builtin and test.
- The canonical prints of D's engine: VersionedProperties' custom printer, the complex dense element `(a,b)`.
- Others' rows (L5, §12): the runs' print through the asmprinter's aliases and SMT's result names and `#smt.bv` printer
  (P2's), ptr.gather's mask type in the read forms (D's).
- The passes of the RUN lines (`-test-bytecode-roundtrip`, `-canonicalize`, lazy loading's pipeline;
  `-test-verify-uselistorder` simulated since L7, 633-L16).

## 9. L2 (queue 633, 2026-12-08, worktree m2-l at mlir2-1208 1a673549a merged)

**One APFloat.** Track E2b's `apfloat.ae` (the printer's, `arbace.repr.mlir.apfloat`) and track L's (the bytecode's, moved
by the coordinator to `bytecode_apfloat.ae` at the merge) were two ports of the same `APFloat.cpp` at the pin. They are one
now, `arbace.repr.mlir.apfloat`: one semantics table (every builtin float type, the 8-, 6- and 4-bit kinds with their
non-finite behaviour and NaN encoding), one rounding (`round-rational`: `convertFromString` and `convert`, overflow as
`handleOverflow`), one `toString` (`AdjustToPrecision`), with the printer's value API (`from-bits`, `from-decimal`,
`convert`, `to-string`, `print-value`, `read-literal`, `canonical-text`) and the bytecode's bits API (`parse-literal`,
`convert-bits`, `bits-string`, `print-value` on bits) over them; `bytecode_apfloat.ae` deleted, `asmprinter.ae`'s and
`print_check.ae`'s callers unchanged in name. Its control: `*rounding*` bound to `:toward-zero` (truncation) fails both
callers' checks: `test/mlir/controls-print.edn`'s `:broken-apfloat-rounding` (Dialect/Complex/ops.mlir: `0.1 : f32` prints
`0.099999994`, its CHECK `[1.{{.*}} : f32` no longer holds; the only literal of print-check's passing files where the two
roundings differ) and `test/mlir/controls-bytecode.edn`'s `_control/run-builtin-fixed-rounding-toward-zero` (`3.14 : f32`
and `0.1 : f80` written one ulp low: builtin_fixed.mlir's `cmp` against builtin_fixed_0.mlirbc fails). Every record as
before: print-check 95 of 184 (11 controls), bytecode roundtrip, check (runs, samples, bytecode-tests, core tier) and td,
`bin/repr-mlir roundtrip core-tier samples` 8,417 (its rows identical, timing aside, to a clean worktree at 1a673549a),
asm-test, format-test, attrs.

**LLVM's encodings** (DECISION 633-L4 (a)). `LLVMDialectBytecode.td` is read by the same generator as the builtin table
(`bin/repr-mlir bytecode td`: `mlir/bytecode-llvm.edn`, its 19 attributes, DIBasicType to LoopAnnotation, codes 0-18; no
types), interpreted by the reader (`read-custom`'s llvm branch) and the writer (`llvm-attr-e`), with
`LLVMDialectBytecode.cpp`'s two helpers: `readOptionalArrayRef` (a bool, then a list of optional attributes, or of
varints for `uint64_t`) and `readOptionalInt` (a varint with a flag). `arbace.repr.mlir.bytecode-llvm` maps the members to
the parameters of track F's forms `(dialect-attr "llvm" MNEMONIC {PARAMS})` and back: the DWARF parameters as their names
(nil for 0), the `_raw*` EnumClassFlag members to the enum parameter their LocalVar names (a bit enum's strings by EnumsGen's
stringify, an int enum's case), the rest as F's fields; an optional parameter at its `T()` default is left out, as the
generated struct printer does (an attribute only when absent: a BoolAttr `false` is kept; a `std::optional<unsigned>` only
when absent). The 48 core-tier rows refused for LLVM's encodings pass (6,185 of 6,195 since; the old count, 51, was wrong).

By hand (no verdict): `Dialect/LLVMIR/bytecode.mlir` written and its attribute section decoded by a throwaway decoder of
BytecodeReader.cpp's layout, apart from the reader (scratch, not committed): DIFile `0d 13 17` (code 6, the strings "test.f90" and ""),
DISubroutineType `23 05 00` (code 17, DW_CC_program, no types), DICompileUnit `03 01 00 37 1d 5b 01 00 03 00 01 01 00`,
DIImportedEntity `13 75 2f 3d 5b 03 01 00` (scope and entity `readAttribute`, unflagged), DISubprogram's
`retainedNodes` `01 05 77 7f`, LoopAnnotation's `parallelAccesses` `01 05 8b 8f`: each member in the .td's order with its
helper's encoding. No `.mlirbc` of the pin carries an LLVM custom encoding and the VM has no mlir-opt, so the bytes are not
compared with MLIR's own writer: the evidence is the generated table (td, byte for byte), the round trips and this decode.

**LLVM's own runs.** The runs corpus takes the LLVM dialect's eight `--verify-roundtrip` tests
(`arbace.repr.mlir.bytecode/llvm-run-files`); the simulated mlir-opt now prints its output after `--verify-roundtrip` as
MlirOptMain.cpp's performActions does (before, it printed nothing, which no RUN line of test/Bytecode read). 4 of 8 pass
(bytecode.mlir, ifunc.mlir, mmra.mlir, ptr.mlir); the other 4 fail at the text read (llvm.add's overflowFlags,
llvm.intr.dbg.declare's locationExpr default: the read level's custom formats), class `:run-input-not-read`. Their 16
sections that read are bytecode-tests rows, all pass. The runs' reasons name the pin's files relative to `mlir/test`.

Controls added (`test/mlir/controls-bytecode.edn`, 24): `_control/run-llvm-bytecode-array-ref-unflagged` (the writer
without writeOptionalArrayRef's presence bool), `_control/run-llvm-bytecode-dwarf-names-shifted` (the reader naming a
DWARF value by the next: DW_LANG_Fortran95 as DW_LANG_PLI): LLVM's bytecode.mlir no longer round trips; its check
`_check/run-llvm-bytecode` passes; `bytecode-llvm/*broken*` is their knob. `td`'s control for the llvm table (one code
changed).

| check | result |
|---|---|
| mlirbc (roundtrip) | 6 of 34, as before; 3.6 s, 1.13 GB peak |
| run | 50 of 75 (46 of 67 and LLVM's 4 of 8); 25 non-passes classed |
| text/samples, bytecode-tests | 15 of 16; 60 of 60 (44 and LLVM's 16); at versions 0-5 as before for the samples, 60 of 60 each for the tests (10-16 s, 1.27 GB peak each) |
| text/core-tier | 6,185 of 6,195: 3 native properties, 6 test dialect interfaces, 1 undefined value |
| check (runs, samples, bytecode-tests) | 15.8 s, 1.27 GB peak |
| check core-tier | 1 min 41 s in seven processes, 2.33 GB peak |
| td (both tables) | 4.0 s, 0.71 GB peak |

## 10. L3 (queue 633, 2026-12-08, worktree m2-l at mlir2-1208 68cc4f69d merged)

**Native properties.** The table `mlir/bytecode-props.edn` is generated by the same verb as the builtin and LLVM tables
(`bin/repr-mlir bytecode td`, `arbace.repr.mlir.bytecode-td`'s `props-table`): the op records of the dialects whose
`mlir/ods.edn` ops have native properties (AffineOps.td, LLVMOps.td, PtrOps.td, the test dialect's TestOps.td and
TestOpsSyntax.td), read by `arbace.tablegen`'s evaluator as OpDefinitionsGen.cpp reads an op's arguments: each
`Property` (an `OpVariable`'s constraint unwrapped) with its storage type, `writeToMlirBytecode` and `readFromMlirBytecode`
as the records give them (45 operations, 93 properties: the same 45 operations as ods.edn's with `:properties`, their names
in the same order, checked at each use). `td` compares it byte for byte; its control a copy with one property renamed.

`arbace.repr.mlir.bytecode-props` interprets it. A property is coded only when its code is one of the families' own, text
for text with the whitespace normalized (Properties.td and EnumAttr.td at the pin):

| kind | write | read | families |
|---|---|---|---|
| bool | `writeOwnedBool` (a byte) | `readBool` | BoolProp, UnitProp |
| int | `writeVarInt($_storage)` | `readVarInt`, the C++ conversion to the storage type (`int64_t`, `int32_t`, ...) | IntProp (I64Prop, I32Prop) |
| enum | `writeVarInt(static_cast<uint64_t>($_storage))` | `readVarInt`, refused above `numeric_limits<UT>::max()` | EnumProp (overflowFlags, noWrapFlags, the test enums) |
| string | `writeOwnedString` | `readString` | StringProp |
| int-array | the length, then each element's varint | the same, each element cast | ArrayProp of IntProp (IntArrayProp) |
| attr | `writeAttribute(convertToAttribute($_ctxt, $_storage))` | `readAttribute`, `convertFromAttribute` | a property written through its attribute (`writeMlirBytecodeWithConvertToAttribute`) |

Anything else is refused with the property and the op named, never guessed: OptionalProp, the other arrays, a property's own
C++ `writeToMlirBytecode`. The values: the forms hold a property as its attribute (getPropertiesAsAttr's entry), the writer
takes its storage by `convertFromAttribute` and the reader gives `convertToAttribute` of what it read, by the property's
family: track D2's `arbace.repr.mlir.props` (UnitProp, BoolProp, IntProp, StringProp, EnumProp, their DefaultValuedProp and
ConfinedProp: the values, the defaults, the initial values), and here ODSSupport.cpp's for an IntArrayProp
(`DenseI64ArrayAttr`, `DenseI32ArrayAttr`: `(array i64 [...])`) and for a bare `Property<"int64_t">` with the default
conversions (`IntPropertyWithWorseBytecode`: an `IntegerAttr`); the coding and the family must agree (an enum family under a
bool code is refused).

The order is genPropertiesSupport's (OpDefinitionsGen.cpp:1356-1371): the attributes by name, the native properties as
declared, the segment sizes; the legacy segment index counts the attributes alone (`AttributeMetadata`, :555-568), so the
legacy array comes before the first native property when every attribute sorts before `operand_segment_sizes`. Below version 5
the native properties are not written (populateInherentAttrs appends the attributes and the segment sizes only,
:1646-1702) and are read back at their initial value, as MLIR loses them (no row of the corpora has a non-initial one
below 5; the control `_control/text-native-props-v4` shows it).

**The storage's values** (DECISION 633-L8). MLIR's operation holds every property: one the text leaves out holds its
storage's initial value (Operation::create's `getOrAddProperties`: the default value, else the value-initialized storage),
and a segment sizes array the generic text does not give is all zeros (`std::array<int32_t, N>{}`; the verifier admits it
only for an op with no operand in those groups), which populateInherentAttrs and getPropertiesAsAttr give. The writer takes
those values (`bytecode-write/filled-props`: the segment sizes written from it, below 5 in the attribute dictionary too) and
the normal form compares with them filled on both sides. Alternatives: (b) refuse a segment sizes array the forms do not
give (as before: openmp-llvm.mlir#5, #6, #7, #23's generic `"omp.wsloop"() ({...})` and `omp.simd` were refused), (c) fill
only in the normal form (the bytes would lack the zeros MLIR writes). (a) taken.

**The runs' print** (DECISION 633-L7). With llvm.add read since D2, the LLVM runs reach their FileCheck; indirectbr.mlir's
CHECK `^bb1(%[[A0:.*]] : i32)` failed because the simulated mlir-opt printed the text's own names (`^head`, `%dest`), which
mlir-opt does not keep. (a) A text input's forms are printed as read back from their bytecode (no names; the forms
themselves when the writer refuses them): indirectbr.mlir:1 passes, no other row moves. (b) Print through track E2b's
asmprinter (aliases, renaming; measured: indirectbr.mlir:1 passes, but builtin_fixed.mlir:5 and mmra.mlir:1 fail and
attrs.mlir:1 fails at another line): not taken, the printer is track E's and its record is being re-recorded (E1c).
(c) Keep the names: indirectbr fails. (a) taken. debuginfo.mlir:1 fails on its alias lines (`#di_imported_entity = ...`,
which canonical-text does not hoist; E2b's printer fails the same file at its line 63 in print-check): class
`:run-print-aliases`.

**By hand** (no verdict; scratch, not committed): a sample (`llvm.add ... overflow<nsw>`, `llvm.sub`, `llvm.mul ...
overflow<nsw, nuw>`, `llvm.getelementptr inbounds %p[%a]`, `llvm.getelementptr %p[1]`) written and its properties section
decoded by L2's throwaway decoder extended to section 8 (a count, each blob's size and bytes): llvm.add `03` (varint 1:
nsw), llvm.sub `01` (0), llvm.mul `07` (3: nsw | nuw), the GEPs `05 0b 07` and `05 0d 01` (elem_type's attribute 2,
rawConstantIndices' attribute 5 `[-2147483648]` or 6 `[1]`, then noWrapFlags 3 = inbounds, or 0): the attributes by name,
then the property, each by its code. No `.mlirbc` of the pin has a native property but the test ops' hand-written ones and
the VM has no mlir-opt, so these bytes are not compared with MLIR's own: the evidence is the table (td, byte for byte), the
round trips and this decode.

Of the table's 93 properties, 61 have a family's code and values (affine 1 of 1, llvm 6 of 6, ptr 11 of 17, test 43 of 69);
the other 32 are refused (§8).

Controls added (`test/mlir/controls-bytecode.edn`, 32): `_control/text-native-props-reversed` (the writer writes
test.with_properties' native properties in the reverse of their declared order), `_control/text-llvm-add-props-unwritten`
and `_control/run-llvm-alias-props-unwritten` (the writer writes none at version 6: llvm.add's overflowFlags read past its
empty blob; alias.mlir's `--verify-roundtrip` fails), `bytecode-props/*broken*` their knob (`:reversed`, `:unwritten`),
with `_check/text-native-props`, `_check/text-llvm-add-props`, `_check/run-llvm-alias`; `_control/text-native-props-v4`
(test.with_properties at version 4 loses its native properties, as MLIR does) with `_check/text-native-props-v5`; `td`'s
control for the properties table (one name changed). A `:text` control whose write or read back fails now counts as
differing (before, it errored).

**The pin's other bytecode tests.** The runs take the eight tests outside test/Bytecode, Builtin and LLVMIR whose RUN lines
run the bytecode (`-emit-bytecode` or `--verify-roundtrip`), with `-mlir-print-op-generic` simulated (math's second RUN
line): IR/properties-bytecode-roundtrip.mlir (`mlir-opt -emit-bytecode %s | mlir-opt | FileCheck`, its CHECK `value = 3`:
the attribute-coded native property end to end) and Dialect/Math/ops.mlir's two lines pass; Ptr's and SMT's four stop at
the text read (`:run-input-not-read`), quant's at its custom encoding (`:custom-encoding`). Their sections that read join
the bytecode-tests corpus (Math#0 and properties-bytecode-roundtrip#0 pass; quant's #0 is refused, `:custom-encoding`;
properties-bytecode-roundtrip#0 at versions 0-4 loses its property as MLIR does, new class `:native-props-below-v5`).

**The record** (`test/mlir/bytecode-results.edn`, re-recorded at 68cc4f69d merged): 7,252 rows (6,836 before). Every changed
row:

| row | before | now | kind |
|---|---|---|---|
| run/Dialect/LLVMIR/alias.mlir:1 | fail: the text read (llvm.add's overflowFlags) | pass | improvement (D2's read, L3's properties) |
| run/Dialect/LLVMIR/indirectbr.mlir:1 | fail: the text read (llvm.add) | pass | improvement (D2's read, L3's properties, 633-L7) |
| run/Dialect/LLVMIR/debuginfo.mlir:1 | fail: the text read (locationExpr's default) | fail: FileCheck 7:15, the alias lines | new class `:run-print-aliases` |
| run/Dialect/LLVMIR/roundtrip.mlir:1 | fail: the text read (llvm.add) | fail: the text read (llvm.mlir.metadata_as_value) | same class `:run-input-not-read` |
| text/core-tier/Dialect/LLVMIR/dynamic-gep-index.mlir#0 | refused: llvm.getelementptr's native properties | pass | improvement |
| text/core-tier/IR/invalid-properties.mlir#6 | refused: test.with_properties' | pass | improvement |
| text/core-tier/IR/properties-bytecode-roundtrip.mlir#0 | refused: test.using_int_property_with_worse_bytecode's | pass | improvement |

New rows, 416: 398 pass (365 core-tier sections the read level reads since the merge, among them openmp-llvm.mlir#5, #6, #7
and #23, whose generic `omp.wsloop`/`omp.simd` give no segment sizes, 633-L8; the bytecode-tests
`Dialect/LLVMIR/{alias.mlir#2,debuginfo.mlir#0,indirectbr.mlir#0}`, `Dialect/Math/ops.mlir#0` and
`IR/properties-bytecode-roundtrip.mlir#0` at version 6 and at 0-5 where they pass; the runs Math/ops.mlir:1, :2 and
IR/properties-bytecode-roundtrip.mlir:1), 18 classed: the runs Ptr/ops.mlir:1 and SMT's four (`:run-input-not-read`),
Quant/Bytecode/types.mlir:1 and its section #0 at 6 and 0-5 (`:custom-encoding`, 8), properties-bytecode-roundtrip.mlir#0 at
0-4 (`:native-props-below-v5`, new class, 5). No row is gone.

| check | result |
|---|---|
| mlirbc (roundtrip) | 6 of 34, as before; 6.5 s, 1.21 GB peak |
| run | 55 of 84 (50 of 75 before: alias, indirectbr, math's two, properties-bytecode-roundtrip); 29 non-passes classed |
| text/samples, bytecode-tests | 15 of 16; 65 of 66; at versions 0-4 14 of 16 for the samples and 64 of 66 for the tests, at 5 15 of 16 and 65 of 66 (9-21 s, 1.53-1.73 GB peak each) |
| text/core-tier | 6,553 of 6,560 (6,185 of 6,195 before): 6 test dialect interfaces, 1 undefined value |
| check (runs, samples, bytecode-tests) | 37 s, 1.62 GB peak |
| check core-tier | 2 min 55 s in seven processes, 2.22 GB peak |
| td (three tables) | 16.1 s, 0.89 GB peak |

print-check is untouched: its run (`ARBACE_LOADED_LOG`) loads none of the bytecode namespaces (it loads
`arbace.repr.mlir.props`, D2's, unchanged here); its differences from `test/mlir/print-results.edn` at this merge are the read
level's (E1c re-records it).

## 11. L4 (queue 633, 2026-12-08, worktree m2-l at mlir2-1208 6d621e8ff merged)

**The two rows: SMT/integers' run** (the other, the custom location, below). Dialect/SMT/integers.mlir:1 reads since
P's merge (smt.int.constant's C++ parser) and stopped at its FileCheck: `CHECK-NEXT: %c184467440737095516152 = smt.int.constant ...` expects the name smt.int.constant's
getAsmResultNames gives, which 633-L7's print (the forms as read back, no names) did not give. DECISION 633-L9: the runs
print the root with its values and blocks named as AsmPrinter's SSANameState names them (`arbace.repr.mlir.asmprinter/rename`,
track E2b's port: `%0`, `%arg0`, `^bb1`, the ops' getAsmResultNames hooks), then the canonical text as before. integers.mlir:1
passes; no other run moves (indirectbr.mlir:1, 633-L7's reason, still passes: SSANameState gives `^bb1(%0: i32)` as
mlir-opt). Alternatives: (b) P2's printer (print-forms, aliases) for the whole print: P's, announced on the board, not
merged; (c) keep 633-L7 and class the row. (a) taken; `*ssa-names*` false (the names as read) is its control. basic.mlir:1
now stops later, at smt.apply_func's type transformer (still `:run-input-not-read`).

**The test dialect's interfaces** (the 6 core-tier rows of `:test-dialect-interfaces`, all passing now):
- `#test.custom_location` (IR/pretty-locations.mlir#0): a LocationAttrDef (its record's trait `NativeAttrTrait<"IsLocation">`,
  mlir/ods.edn). TestBytecodeDialectInterface's writeAttribute writes only `#test.attr_params`, so MLIR writes this one as
  its assembly text in the attribute section and the op's location refers to that entry (TestDialectInterfaces.cpp:74-83
  writes `TestAttrParamsAttr` alone, failure otherwise); the reader's `parseAttribute(reader, opLoc)` into a `LocationAttr`
  (BytecodeReader.cpp:2570) accepts it because it is one. The writer takes a
  dialect attribute in a location's place when its AttrDef is a location (`bytecode-dialects/location-attr?`), the reader
  gives it back as `(loc ATTR)`.
- `!test.dense_element` (IR/dense-elements-type-interface.mlir#0-#2, Dialect/Tensor/fold-constant-extract-slice.mlir#3): a
  DenseElementTypeInterface type (TestTypes.cpp:604-627: 32 bits, an IntegerAttr of a 32-bit type stored as its int32_t's
  bytes, memcpy's little-endian; read back an IntegerAttr of i32). The builtin table's `DenseTypedElementsAttr` writes the
  type and the raw blob (one element when all are equal, DenseIntOrFPElementsAttrStorage's getKey).
- The test dialect's resources (IR/file-metadata-resources.mlir#0): `#test.e1di64_elements<handle>` printed as text
  references a resource (IRNumbering.cpp:368-380: the fallback's print numbers the handles printResourceHandle prints; the
  AttrDef's ResourceHandleParameter found in mlir/ods.edn), and TestResourceBlobManagerInterface's buildResources writes the
  blobs, numbered data first as the builtin dialect's. The text check now compares the resources read back with the text's
  too (`resources-difference`: each referenced dialect resource and every external one read back with the same value).

**The properties left** (DECISION 633-L11). The composites are matched as the brief asked for L3's families: the code a
template would generate for a candidate leaf (Properties.td at the pin: `OptionalProp` :603-780, `ArrayProp` :458-575,
`IntArrayProp` :580-589, `DefaultValuedProp`, `_makePropStorage` :425-430) is built by TableGen's `!subst` on the template's
text and compared with the record's `writeToMlirBytecode`, `readFromMlirBytecode`, `storageType`, `convertToAttribute` and
`convertFromAttribute`, recursively (`std::optional<...>`, `::llvm::SmallVector<...>`), exactly one candidate required; the
inner default a `_makePropStorage` initializer gives is the one part matched by shape. Coded since L4:
- OptionalProp (ptr's `AlignmentProp`, the test dialect's): a bool, then the value; its attribute a 0- or 1-element ArrayAttr
  (convertFromAttribute's "expected optional properties to materialize as arrays"); a nested optional held as `(::some x)`.
- ArrayProp of any element (strings, nested arrays, optionals, units): the count, then each element's code; its attribute an
  ArrayAttr of the elements'.
- DefaultValuedProp with a storage default (`ArrayRef<T>{}`, `SmallVector<T>{}`: an empty array).
- The test dialect's own C++, ported by hand and keyed by op and property, its text compared: `PropertiesWithCustomPrint`
  (test.with_nice_properties: the label as an owned string, then the value as a varint, an int on reading; its attribute
  `{label = "...", value = N : i32}`), `MyPropStruct` (test.with_wrapped_properties and its second: the content as an owned
  string; its attribute a StringAttr).

91 of the table's 93 properties are coded (L3: 61): bool 17, int 13, enum 22, string 6, int-array 4, attr 1, optional 18,
array 9, nice 1. The two refused: `TestEnumPropAttrFormAlways` and `VersionedProperties` (§8). No row of the corpora has a
composite; `test/mlir/bytecode-samples.mlir` (new, the samples corpus) holds 12 generic sections that reach every one: each
written, read back to the same normal form and written again to the same bytes, at 6 and 5; below 5 the 8 with a
non-initial property lose it, as MLIR (`:native-props-below-v5`).

**Quant's encoding.** `mlir/bytecode-quant.edn` is generated from QuantDialectBytecode.td by `td` (BytecodeDialectGen.cpp's
`-bytecode-dialect=Quant`: the .td includes BuiltinDialectBytecode.td, so the records are selected by their `dialect` field):
seven types, codes 1 to 7 (AnyQuantizedType without and with its expressed type, CalibratedQuantizedType, UniformQuantizedType,
UniformQuantizedPerAxisType, UniformQuantizedSubChannelType, QuantileQuantizedType), no attribute (the generated reader's
"unknown attribute"). QuantDialectBytecode.cpp's helpers: `readDoubleAPFloat` (64 bits as writeAPIntWithKnownWidth writes
them), `readOptionalSignedVarInt` (a bool, then a signed varint). The members come from the type's print parsed as
TypeParser.cpp parses it (storage type, range, expressed type, scales and zero points, axes, block sizes, quantiles; the
sub-channel scales a DenseElementsAttr of the expressed type, the zero points of the storage type's width), and the read
type is the text reader's form of the type as QuantDialect::printType prints it (printStorageType, printQuantParams,
printDenseQuantizationParameters; a double printed as OpImplementation.h's `operator<<(double)` does, an APFloat through
printFloatValue: `-0.998`, `1.232100e+00`). Dialect/Quant/Bytecode/types.mlir's run and its section at every version pass.
Its bytes are not compared with MLIR's own (no `.mlirbc` of the pin has a quant type).

**Use-list orders** (DECISION 633-L10). The format carries them (BytecodeWriter.cpp:1104-1190's writeUseListOrders: the
values of more than one use whose order is not the descending use IDs, `(ownerID << 32) | operandNumber`, as a full shuffle
or index pairs) and the reader and writer keep them in the layer since ML7 (a `.mlirbc` read and written back keeps them).
uselist_orders.mlir's two RUN lines run `-test-verify-uselistorder` (test/lib/IR/TestUseListOrders.cpp): the test pass
shuffles each multi-use value's use-list in memory by `std::shuffle` over `std::default_random_engine` (seeds 1 and 54),
writes at version 3, reads back, applies sortUseListOrder (BytecodeReader.cpp:2259-2370) and compares the orders. It is a
pass over the in-memory use-lists, which the forms do not hold (633-L5); its verdict is the pass's. Kept in
`:pass-not-simulated` (633-L6). Alternative: simulate it with the writer's encoding, the reader's sortUseListOrder and a
permutation of our own (the verdict does not depend on which): not taken, a test pass and a use-list model the forms lack.

**Fixed on the way.** `bytecode-dialects`' two caches of mlir/ods.edn's entries (`ods-op`, L3's, and `ods-attr-type-def`,
L4's) were unlocked HashMaps shared by the check's threads: the first core-tier record gave
Dialect/Bufferization/Transforms/lower-deallocations.mlir#5 a read-back failure ("attempting to parse a byte at the end of
the bytecode") that no rerun gave. Both now under the map's lock.

**Controls added** (`test/mlir/controls-bytecode.edn`, 26 controls and 24 checks; 17 before L4), each broken on one side
by a knob (`bytecode-dialects/*broken*`, `bytecode-quant/*broken*`, L3's `bytecode-props/*broken*`, or the run's `:names`):
`_control/run-smt-integers-names-read` (the runs print the names as read: integers.mlir's CHECK on
`%c184467440737095516152` fails), `_control/text-custom-location-unwrapped` (the reader takes `#test.custom_location` for
an attribute, not a location), `_control/text-dense-element-big-endian` (`!test.dense_element`'s elements written
big-endian), `_control/text-resource-data-inverted` (a test dialect resource's first byte inverted: caught by the resources
read back), `_control/text-optional-props-unflagged` (an OptionalProp written without its presence bool),
`_control/text-array-props-unsized` (an ArrayProp without its count), `_control/text-nice-props-swapped`
(PropertiesWithCustomPrint's value before its label), `_control/text-quant-scale-f32` and
`_control/run-quant-types-scale-f32` (readDoubleAPFloat's double taken rounded to float: the section reads back to other
types, types.mlir's CHECK on `9.987200e-01` fails); each with its `_check/...` passing. `td`'s quant table has its control
(one code changed), as the others.

**By hand** (no verdict): the VM's `llvm-tblgen` 23.1.7 `--print-records` of the pin's QuantDialectBytecode.td gives
`QuantDialectTypes`' eight elements (ReservedOrDead and the seven types) and each one's members in the order of
`mlir/bytecode-quant.edn`; no case where 23.1.7 and the pin differ.

**The record** (`test/mlir/bytecode-results.edn`, re-recorded at 6d621e8ff merged; the core tier again after the caches'
lock): 7,383 rows (7,252 before). Every changed row:

| row | before | now | kind |
|---|---|---|---|
| run/Dialect/SMT/integers.mlir:1 | fail: the text read (smt.int.constant's C++ parser) | pass | improvement (P's read, 633-L9) |
| run/Dialect/SMT/basic.mlir:1 | fail: the text read (smt.eq's C++ parser) | fail: the text read (smt.apply_func's type transformer) | same class `:run-input-not-read` |
| run/Dialect/Quant/Bytecode/types.mlir:1 | fail: quant's encoding not ported | pass | improvement |
| text/bytecode-tests/Dialect/Quant/Bytecode/types.mlir#0, and text-v0 to text-v5's (7 rows) | refused: quant's encoding | pass | improvement |
| text/core-tier/IR/dense-elements-type-interface.mlir#0, #1, #2 | refused: a typed dense literal of `!test.dense_element` | pass | improvement |
| text/core-tier/Dialect/Tensor/fold-constant-extract-slice.mlir#3 | refused: the same | pass | improvement |
| text/core-tier/IR/file-metadata-resources.mlir#0 | refused: dialect 'test' resources | pass | improvement |
| text/core-tier/IR/pretty-locations.mlir#0 | refused: not a location, `#test.custom_location` | pass | improvement |

New rows, 131: 91 pass (26 core-tier sections the read level reads since the merge: Bytecode/bytecode-lazy-loading#0,
bytecode_callback_with_spirv_and_custom_attr#0, IR/parser#0, IR/locations#0, pretty_printed_region_op#1-#3,
Target/LLVMIR/openacc-llvm#0-#3, openmp-cli-fuse01/02, tile01-03 and others; the bytecode-tests lazy-loading#0, spirv#0 and
Dialect/SMT/integers#0 at 6 and 0-5, 21; bytecode-samples.mlir's 12 at 6 and 5, and 4 of them at 0-4), 40 classed
(bytecode-samples.mlir's 8 sections with a non-initial native property at 0-4, `:native-props-below-v5`). No row is gone,
none regressed; the classes `:custom-encoding` and `:test-dialect-interfaces` hold no row now.

**Proofs** at 5b2b73a92 (2026-12-08T13:39:02Z to 13:43:26Z, `.tmp/l4/proofs.sh`, each under the guard, one at a time):

| check | result |
|---|---|
| roundtrip | 6 of 34, as before, its controls holding; 7.0 s, 1.24 GB peak |
| td (four tables, each with its control) | byte for byte; 19.5 s, 0.90 GB peak |
| check (runs, samples, bytecode-tests) | run 57 of 84 (55 before), text/samples 27 of 28, bytecode-tests 69 of 69, 0 unclassed, every control failing and every check passing; 28.9 s, 1.68 GB peak |
| check core-tier | 6,585 of 6,586 (the one: print-unsafe-null-operand#0's undefined value), 0 unclassed; 2 min 4 s in seven processes, 2.34 GB peak (2.50 GB in the first record) |
| `--version 0` samples bytecode-tests | 18 of 28 and 68 of 69, the rest classed; 12.8 s, 1.71 GB peak |
| `--version 5` samples bytecode-tests | 27 of 28 and 69 of 69; 13.0 s, 1.66 GB peak |
| print-check (`ARBACE_LOADED_LOG`) | 134 of 184, 4 unclassified, as at the coordinator's d7173be60 (P2's to class): it loads 93 namespaces, none of the bytecode ones; 58.3 s, 1.68 GB peak |

## 12. L5 (queue 633, 2026-12-08, worktree m2-l at mlir2-1208 927aa2bf5 merged)

**D4's property families.** D4 (arbace.repr.mlir.props) gives ArrayProp, IntArrayProp and OptionalProp families of its own:
an array's storage the vector of its elements', an optional's `props/nullopt` or `(props/present v)` (`{::props/some v}`),
their attributes an ArrayAttr, a DenseIxArrayAttr, a 0- or 1-element ArrayAttr; ArrayProp<I64Prop> is now `{:kind :array}`
(an ArrayAttr of IntegerAttrs), where L3's value-family fallback had made it an :int-array (a DenseI64ArrayAttr). At the
merge the bytecode refused it ("its coding and its family differ": L3's coding of ArrayProp<I64Prop> is IntArrayProp's
code, the family D4's array), so test.with_array_properties (bytecode-samples.mlir#3-#5, `_check/text-array-props`) and
test.op_with_property_predicates (#6, IR/test-op-property-predicates.mlir#0, #1) failed. DECISION 633-L12: the values are
D4's family whenever it gives one, so the bytecode reads and writes the forms the text reader gives; the bytes stay the
coding's (L3's family code, or L4's generated from the template and compared with the record, 633-L11); the two must
agree shape for shape (`bytecode-props/agree?`: an :int-array coding, a length and each element's varint, agrees with an
:int-array family and with an :array family of integers; an optional's coding with an optional family over an agreeing
element; an array's likewise). L4's own optional storage (`nil`, `(::some x)`) is gone: the composites' families now use
D4's representation (`:elem`, `props/nullopt`), and the conversions of :array, :int-array and :optional are props'.
Alternatives: (b) keep L4's families and convert at the edge (two representations of one storage); (c) take the coding's
family over D4's (the forms read back would hold `array<i64: ...>` where the text holds `[...]`: the control below). (a)
taken. The 91 of 93 properties stay coded (:int-array 9 codings, :array 4, :optional 18, the rest as L4).

**The rows that are not the bytecode's**, classed (`test/mlir/divergences-bytecode.edn`):
- `:read-level-type` (new): ptr.gather's mask. PtrOps.td:128's TypesMatchWith transformer
  `::llvm::cast<ShapedType>($_self).clone(IntegerType::get($_self.getContext(), 1))` is not applied by the format engine: the
  read forms hold the op's type with the mask typed as the result (`vector<4xf32>`) where `%mask` is `vector<4xi1>`. The
  bytecode writes each operand by its value, as MLIR, so the forms read back differ there (probed: op 42 of
  Target/LLVMIR/ptr.mlir#0, op 41 of Dialect/Ptr/ops.mlir#0). Not AlignmentProp: ptr.load's and ptr.gather's alignment are
  coded and bytecode-samples.mlir#11 passes. D's (the board, 2026-12-08); the rows: Ptr/ops.mlir:1, its section at 6 and
  5, Target/LLVMIR/ptr.mlir#0.
- `:native-props-below-v5`: the sections D4 lets read, LLVMIR/roundtrip.mlir#0 (llvm.add's overflowFlags) and
  Ptr/ops.mlir#0 (ptr.ptr_add's flags), at 0 to 4, their native properties lost as MLIR loses them.
- `:run-print-aliases`: LLVMIR/roundtrip.mlir:1, which reads since D4, stops at its line 840, `#alias_scope`: canonical-text
  prints the attribute in place; print-check passes the file through the asmprinter's aliases, which the runs take with
  P2's opt-print (announced, not merged at 927aa2bf5).
- `:run-print-p2` (new): SMT/bitvectors.mlir:1 at its line 5, `%c5_bv32` (BVConstantOp::getAsmResultNames) and at line 7
  `#smt.bv<92>` (BitVectorAttr's decimal printer): P2's; its section passes at every version.

**Control added**: `_control/text-array-props-coding-family` (`bytecode-props/*broken*` :family-of-coding: an :int-array
coding's values taken by the coding's own family, IntArrayProp's DenseI64ArrayAttr, not D4's ArrayProp family): the section
reads back to `ints = array<i64: 1, -2, 3>` where the text holds `[1, -2, 3]`, and differs; `_check/text-array-props`
passes.

**Proofs** at d3ee9630c (2026-12-08T14:21:33Z to 14:27:19Z, `.tmp/l5/proofs.sh`, each under the guard, one at a time;
peaks in GiB):

| check | result |
|---|---|
| check (runs, samples, bytecode-tests) | run 59 of 84 (57 at L4), samples 27 of 28, bytecode-tests 73 of 74 (74 at the merge), 0 unclassed, every control failing and every check passing; 35.4 s, 1.92 peak |
| check core-tier | 6,605 of 6,607 (print-unsafe-null-operand#0's undefined value; Target/LLVMIR/ptr.mlir#0, `:read-level-type`), 0 unclassed; 2 min 23 s in seven processes, 2.32 peak |
| `--version 0` samples bytecode-tests | 18 of 28 and 71 of 74, the rest classed; 14.7 s, 1.80 peak |
| `--version 5` samples bytecode-tests | 27 of 28 and 73 of 74; 15.3 s, 1.85 peak |
| bytecode roundtrip | 6 of 34, as before, its controls holding; 5.8 s, 1.24 peak |
| td (four tables, each with its control) | byte for byte; 14.0 s, 0.85 peak |
| format-test, asm-test, roundtrip (`ARBACE_LOADED_LOG`) | ok, none loading a bytecode namespace (82, 79 and 79 namespaces); roundtrip core-tier 8,858 of 9,343 as recorded at 927aa2bf5; 4.7 s, 3.9 s, 1 min 49 s; 2.05 peak |

`bytecode-results.edn` re-recorded (14:16:43Z to 14:21:07Z): 7,439 rows (7,383 at L4): 2 improved (SMT/array.mlir:1,
SMT/basic.mlir:1), 3 changed, 43 new passing, 13 new failing, all classed.

## 13. L6 (queue 633, 2026-12-08, worktree m2-l at mlir2-1208 e3bde2a86 merged)

MLIR's own bytes as the judge of the writer and the reader, through G's by-hand oracle: the bundle v2's bytecode runs and `oracle
judge --bytecode` (doc/mlir/ORACLE.md, "The bundle v2: bytecode", where the runs, ingest, the judge, the classes, the controls and
the self-test are described). No mlir-opt runs here; until the user's record exists the self-test runs the whole chain with a stub
that emits our own writer's bytes.

**DECISION 633-L13: the versions emitted.** mlir-opt's default (6 at 23.1.x), 5 and 0, each file read back by mlir-opt. Each
version boundary's feature is on in one run and off in another: ODS's segment sizes in the properties (6 against 5); the dialect
versions (1), lazy loading's sections of isolated regions (2), use-list orders (3), unknown block-argument locations elided (4)
and native properties (5) all at once (5 against 0); 0 is also the oldest reader's format, and the text check's other version
(`bytecode check --version 0|5`). Alternatives: (b) the default alone (2 runs a parsed case: nothing below the properties'
encoding judged); (c) all seven (14 runs a parsed case, each boundary alone: about seven times v1's runs, for the user's machine
to spend); (d) default, 5, 4 and 0 (8 runs a case; 4 against 0 would separate the properties' merge from the four older features).
(a) taken: 6 runs a parsed case, about three and a half times v1's runs in all; a difference at 0 and not at 5 is narrowed by hand
(`bin/repr-mlir bytecode write --version N`).

**DECISION 633-L14: the bundle v2 beside v1.** G's `oracle-run.sh` and `oracle-README.txt` stay v1's, byte for byte; v2's are new
files (`oracle-run-v2.sh`, `oracle-README-v2.txt`); `pack` makes both from one stage (the same cases and manifest), so either's
results ingest and G's judge reads either's (v2's `g` and `c` runs are v1's). Recommended to the main session: **v2**. It holds
v1's runs unchanged (`--text-only` is v1's exactly, a fallback on the Mac without another bundle) and adds MLIR's bytes, which
only the user's machine can make; its cost is the user's time, about three and a half times v1's runs. Note: v1 as G packed it
(SHA-256 f5ccf0fd..., manifest 86a81731..., 47d52d4de at 08:47Z) is stale: two of its supplement's sections,
`test/mlir/read-samples.mlir` #3 and #6, changed after it (b1b47de71 at 09:56Z, 633-F1 (a): the test dialect's symbols moved to an
opaque dialect; b402ae39f at 12:22Z, D3: #3's typed dense literal), so its results would not ingest against today's stage; v1
packed from the tree at e3bde2a86 is c1faa335... (manifest 04b7ca89...). Alternatives: (b) v2 in G's files, v1 from git only (v1
no longer made by `pack`); (c) v2 alone (the main session could not choose).

**DECISION 633-L15: the case as mlir-opt holds it.** The judge's forms are mlir-opt's after its parse: the parser's locations (the
bytecode carries every op's and block argument's location) by P's `asmprinter/add-locs` in the buffer `cases/cNNNNN.mlir`, which
is the path `run.sh` passes (its bytecode runs run from the bundle's directory: deterministic, no path of the user's machine in
the record), and the stock registry: `bytecode-dialects/*stock*` (bound by the oracle's judge and prep alone; false elsewhere, so
the text check is unchanged) makes the ODS operations of mlir/test/lib's .td files unregistered and gives the test dialect no
bytecode interface (no version entry, `!test.i32` and `#test.attr_params` written as their assembly text). Alternatives: (b)
`--strip-debuginfo` in the runs (a pass between the parse and the write: the explicit locations lost, the location encodings
unjudged); (c) absolute paths (the user's home in the record, the bytes differing from one machine to another); (d) the pin's
registry (the test dialect registered: every case with a test op would differ from Homebrew's bytes for that alone).

**The judge's own rules.** `read` below version 5 names a difference the version makes (`..., lost at version 0 (our own bytes
read alike; kept at version 5)`: our writer's bytes of the case at that version read back to mlir-opt's forms, and at 5 to the
case's own), and only those reasons are the class `:props-below-v5` (by design: BytecodeWriter.cpp writes no native property below
5, the text check's `:native-props-below-v5`); any other read difference at 0 stays unclassed. Found by the first self-test:
Dialect/Affine/affine-expand-index-ops.mlir#4 and #5, affine.linearize_index's `disjoint` (a UnitProp), at version 0. A control
that cannot run fails the judge. A case our reader reads but whose forms cannot be located as mlir-opt holds them (an undefined
alias, IR/invalid-locations.mlir#14: `loc(#invalid_alias)`) is `:rejected` when mlir-opt rejects it, else a `:fail` (`mlir-opt
reads the text, ours refuses its forms`); the first `--full` self-test stopped there in the stub's data (prep), fixed (prep also
survives a print or a read that throws). The second failed 27 cases at two or three versions each, every one a case that expects
errors which our text reader reads and mlir-opt rejects (invalid IR, or a test op's custom form): the stub rejects a case that
expects errors since (doc/mlir/ORACLE.md, the self-test's bytecode part).

**Checks before the self-test** (a probe over Arbace's 16 samples and the first 30 cases, written at the three versions under the
stock registry and read back to the same normal form): all pass but `samples/read-samples.mlir#7` at version 0 (test.two's
`<{...}>`, an unregistered op's properties, which MLIR's writer drops below 5) and `samples/read-samples.mlir#9` (a use of an
undefined value: our writer refuses, mlir-opt rejects the text).

**Proofs** (2026-12-08, the worktree m2-l at e3bde2a86 with L6's changes; every process under the guard, `GOMEMLIMIT=2500MiB`):

| check | result |
|---|---|
| `bin/repr-mlir oracle pack`, twice | equal bytes: v1 `c1faa335ed97ba4b4a99eca90236a490deca67301bec3951573980f03c91c68a` (1,172,840 bytes, G's files), v2 `f17ae3276b4ea44e0a331960be1eae40d1e8ebcfa7a4d4e144ad401e00d6cb33` (1,174,020 bytes); manifest `04b7ca89b0fa27ecbd6ed972e3a4a83b9386f9b05dcc9d3eac4970c60617cf5b` |
| `bin/repr-mlir oracle selftest --full` | exit 0, 1,387.82 s, peak 2,632,164 KiB; its controls as they must (doc/mlir/ORACLE.md, "Measured") |
| `bin/repr-mlir oracle selftest` | exit 0, 258.87 s, peak 2,519,028 KiB |
| `bin/repr-mlir bytecode check` | exit 0, 77.58 s, peak 1,993,880 KiB (after the `*stock*` change, false by default: run 66 of 84 pass, text 27 of 28 and 74 of 74, its 73 controls and checks as they must) |
| `make check-makefile` | exit 0 |
## 14. L7 (queue 633, 2026-12-08, worktree m2-l at mlir2-1208 89a108b3f merged)

**DECISION 633-L16: a text input's use-list orders, modelled from the parse** (supersedes 633-L5 and 633-L10). The forms hold no
use-lists, but the order mlir-opt's parser leaves in memory is a function of the parse, and the forms keep everything it depends
on: the operations' order and nesting, each operand's place and the value it names, where each value is defined. IR/UseDefLists.h:
IROperand::insertIntoCurrent puts a new use at its value's head; AsmParser/Parser.cpp: an operation is created (Operation::create,
its OpOperands made operand by operand) once its regions are parsed, so after every operation nested in it (post-order); a block's
arguments are defined at its header, an operation's results when it is created (addDefinition); a use of a value not yet defined
is a use of its forward reference's placeholder, whose uses replaceAllUsesWith moves to the value head first, so that they end in
their own order, the later uses in front of them. The writer's model (`bytecode-write/parse-orders`, on its own records of the IR)
applies that rule; writeUseListOrders' rule then writes an order for a value of two uses or more whose list is not by descending
use ID (`(ownerID << 32) | operandNumber`, the owner numbered in pre-order), the permutation from sorted position to memory
position, as index pairs when fewer than half the uses move (`shuffled < size / 2`, integer division), as BytecodeWriter.cpp:1104-1190
does. It is P3's rule for `-mlir-print-value-users` (asmprinter's use-lists), which IR/print-value-users.mlir checks against MLIR's
own lines; the two agree value for value on the corpus (below). A bytecode input keeps its layer's orders (a file read and written
back keeps what it holds); `write-forms`' `:memory-orders` gives a test its own lists. Where the parse's order differs from the
default: a value used by an operation and inside its region (scf.for's operands and its body, the commonest), two forward uses, a
use inside a region before one after it. Alternatives: (b) keep 633-L5, no orders for a text input: the user's record would put
every such case in a class, by design what is a function of the forms; (c) model the order in the oracle's judge alone and write
none: the writer would stay unlike mlir-opt and the text check blind to it; (d) take the order from the bytes of mlir-opt's record
when it exists: the writer would depend on a record it is judged by. Limits: a custom parser that creates operations itself
(linalg's named ops' region builder, ensureTerminator) creates them in their block's order, which the model assumes; a pass
between the parse and the write changes the lists and is not modelled (the text check, the runs and the oracle's bytecode runs
write straight after the parse).

**The checks of the model.** (1) The text check (`bytecode check`, every corpus, versions 3 to 6): each section's parse use-lists
(`use-orders` of the read forms) against the use-lists its bytes read back to (`file-orders`: sortUseListOrder over the file's
orders, BytecodeReader.cpp:2259-2370, a value of no order by descending use ID); a difference is the row's failure (`use-list
orders differ: ...`). It checks the encoding and our reader's rebuilding against the model, not the model. (2) The model against
P3's derivation (`printer-orders`, asmprinter's use-lists, names resolved by scope on the forms, where the writer's records resolve
them once): every section of every corpus, value for value (`use-lists differ from the printer's: ...`); P3's is checked against
MLIR's own output by IR/print-value-users.mlir's FileCheck lines (the users printed head first, `test.outerop`'s operand after the
use inside its region); Transforms/loop-invariant-subset-hoisting.mlir's comments state the same rule (the loop created second is
prepended to the use-list). (3) The `.mlirbc` round trip (`bytecode roundtrip`): a file at version 3 or more has the use-lists of
its forms' parse (the pin's files were written by mlir-opt from a text); at the pin it is vacuous: none of the 34 files has a
value of two uses or more, and none carries an order (five are at version 3 or more). (4) `-test-verify-uselistorder`
(test/lib/IR/TestUseListOrders.cpp), simulated in the runs' mlir-opt: every value of two uses or more has its parse use-list
shuffled as shuffleUseList does (the use at position i to position p[i]), the module written at version 3 with those lists
(`write-forms`' `:memory-orders`), read back, each value's list required to be the shuffled one ("found use-list order mismatch
for value ..."); a round trip at version 3 that fails fails the pass unless the original's at version 2 fails too (then the pass
does nothing), as runOnOperation does. The permutation is a Fisher-Yates over
minstd_rand0 seeded by `rng-seed` (default 1), not libstdc++'s std::shuffle (the verdict does not depend on which); with
`-verify-diagnostics` and a text that expects no diagnostic, any error fails the line. uselist_orders.mlir's two RUN lines pass
(seeds 1 and 54). (5) MLIR's own bytes, through the oracle's bundle v2 (doc/mlir/ORACLE.md): the judge's write check names a
use-list difference between mlir-opt's file and the model; L6's deferred class `:use-list-orders` is dropped.

**The controls** (test/mlir/controls-bytecode.edn): `:uselist`, a section written with its parse's use-lists (or a seed's shuffle)
and read back against a reference's: an order changed (the first value's list reversed), a foreign section, a foreign shuffle (seed
1 against 54), index pairs written swapped (`bytecode-write/*broken* :use-pairs`, on a sample where three of eight uses move in a
cycle: a swap would read back alike) and a full order written inverted (`:use-inverse`) must fail; the same cases unchanged pass.
`:run` uselist_orders.mlir with `:use-inverse` must fail. `:row`, a section's text-check result: the model in the text's order
(`bytecode-write/*broken* :use-order`) and P3's in the text's order (`asmprinter/*broken* :use-order`) each make a section with
orders fail. The oracle's judge: `:foreign-order` (doc/mlir/ORACLE.md).

**Samples** (test/mlir/bytecode-samples.mlir #12-#16): a value used by scf.for and inside its body and after it; two forward uses
across blocks; an op of two results both ordered and a block argument's order (the block's orders after its arguments); six uses of
which two move (index pairs, a swap); eight of which three move in a cycle (index pairs that are not a swap).

**DECISION 633-L17: a text that uses an undefined value is rejected, by mlir-opt and by ours.** The writer refuses a use of a name
no definition it can see names (`use of an undefined value %X`); mlir-opt rejects such a text: its parser when the name is never
defined in the section (AsmParser/Parser.cpp's finalize: `use of undeclared SSA value name`), its verifier when a region the use
cannot see defines it (IR/Verifier.cpp: `null operand found`, the forward reference resolved inside the region and its placeholder
destroyed with the parser, as IR/print-unsafe-null-operand.mlir shows under --mlir-very-unsafe-disable-verifier-on-parsing, P3's
`:unverified-ir`, 633-P8; or a use its definition does not dominate). No bytecode on either side: the text check's row is
`:rejected` (no verdict, as the oracle's `:rejected`; the summary counts it apart: `N of M pass, K rejected by mlir-opt and by
ours`), the reason naming which (the refusal's `:defined-elsewhere`, every name the section defines in any scope). The class
`:undefined-value` is dropped: samples/read-samples.mlir#9 (`%a`, never defined) and core-tier IR/print-unsafe-null-operand.mlir#0
(`%c`, defined inside scf.if's region) at every version. Controls (`:row`): both rejected; a valid section not rejected; #9 not a
pass. Alternatives: (b) keep the `:fail` rows in a by-design class (what L6 did): a row that agrees with mlir-opt counted as a
failure; (c) leave such sections out of the corpora as the core tier leaves out those that expect errors: the check would no longer
show that our writer refuses what mlir-opt rejects.

**cmp and llvm-strings** are P3's ports (arbace.mlir.lit.tools' tool-cmp, tool-llvm-strings) since L7; bytecode.ae's two copies are
gone (`diff`, which P3 has not ported, stays). A file the pipeline wrote (in memory) is given to them as `-` with its bytes on stdin.
The outputs are the same byte for byte: llvm-strings over the pin's 34 `.mlirbc` files and our writer's bytes of the 74 bytecode
tests' sections (108 inputs, 0 differ), `cmp -s - FILE` of each against each `.mlirbc` (3,672 verdicts, 0 differ; checked once, against the former copies), and the two
RUN lines that use them (builtin_fixed.mlir:3, bytecode_producer.mlir:1) pass.

**Found by the controls.** The judge's new comparison first skipped the `bd` runs (their version is mlir-opt's default, absent
from the mode): `:foreign-order` at `bd` passed; the default is taken as 6 since. Index pairs of a swap (six uses, two moved) read back alike
when written swapped, and a first cycle sample of seven uses (three moved) took the full encoding (`3 < 7 / 2` is false in
integer division), so `:use-pairs` changed nothing on either; on eight uses with three in a cycle it fails, as it must.

**The self-test's stub** (L6's, `oracle-bytecode prep`) also rejects since L7 a case that writes an operation of mlir/test/lib in its
custom form (`stock-unknown-custom`): Homebrew's mlir-opt has none and rejects the text (`custom op 'NAME' is unknown`). The first
`--full` self-test after the merge failed 15 rows, five cases the read level reads since D5 and E1 (Dialect/Linalg/
scalable-pack-consumer-fusion.mlir #0, #1, #2, #4, transform-tile-and-fuse-pack-unpack.mlir#2: transform.test.fuse_consumer's and
fuse_consumer_using_slice's native properties written under the stock registry as an unregistered op's, which reads back otherwise;
the same with and without the use-list orders, a probe): no mlir-opt writes those bytes. 10 cases are rejected so.

**Measures** (2026-12-08, the worktree m2-l at mlir2-1208 89a108b3f merged; every process under the guard, `GOMEMLIMIT=2500MiB`):

| check | result |
|---|---|
| text/core-tier | 6,618 of 6,619 pass and 1 `:rejected` (print-unsafe-null-operand#0), 0 unclassed; 302 sections with use-list orders in their bytes, 531 values ordered; every section's model equal to P3's |
| text/bytecode-tests | 74 of 74 at 6 and 5 (71 at 0-4, classed as before); 1 section with orders (uselist_orders.mlir#3's graph region, two forward uses) |
| text/samples | 32 of 33 and 1 `:rejected` at 6 and 5 (23 of 33 and 1 at 0-4, classed); 7 sections with orders, 9 values (the five new samples, two of read-samples') |
| run | 68 of 84 (66 before): uselist_orders.mlir:1 and :2 pass; the 16 others `:pass-not-simulated` (passes: `-test-bytecode-roundtrip`, `-pass-pipeline`, `-canonicalize`) |
| mlirbc | 6 of 34, as before (invalid files and three older versions, classed); 5 at version 3 or more, no value of two uses |

**Proofs** (2026-12-08, the worktree m2-l at 201520b77 with L7's changes; every process under the guard, `GOMEMLIMIT=2500MiB`):

| check | result |
|---|---|
| `bin/repr-mlir bytecode check` | exit 0, 43.65 s, peak 2,119,568 KiB (run 68 of 84, text 32 of 33 and 1 rejected, 74 of 74; 105 control and check outcomes as they must, the file's 72 with the text part's run per corpus) |
| `bin/repr-mlir bytecode check core-tier` | exit 0, 134.42 s in seven processes, peak 2,604,288 KiB |
| `bin/repr-mlir bytecode check --record ...` | runs, samples, bytecode-tests at 6 and at 0-5, the core tier: 403.67 s, peak 2,584,040 KiB; the record's changes: uselist_orders.mlir's two RUN lines pass, read-samples#9 at every version and print-unsafe-null-operand#0 `:rejected`, the five samples new, text-v5's Dialect/Ptr/ops.mlir#0 passes (D5's, reported stale by D) |
| `bin/repr-mlir bytecode roundtrip` | exit 0, 6.30 s (6 of 34, as recorded; the use-list check vacuous at the pin) |
| `bin/repr-mlir oracle selftest` | exit 0, 313.92 s, peak 2,525,760 KiB; its 14 bytecode controls and checks as they must (the three new: `:foreign-order` at `bd` and `b5`, `:same` on oracle-samples#3) |
| `bin/repr-mlir oracle selftest --full` | exit 0, 860.38 s, peak 2,587,708 KiB (doc/mlir/ORACLE.md, "Measured"); the first run after the merge failed 15 rows, fixed in the stub (below) |
| `bin/repr-mlir oracle pack`, twice (at f8b5de6b5) | equal bytes, unchanged by L7: v2 `f17ae3276b4ea44e0a331960be1eae40d1e8ebcfa7a4d4e144ad401e00d6cb33` (1,174,020 bytes), v1 `c1faa335ed97ba4b4a99eca90236a490deca67301bec3951573980f03c91c68a` (1,172,840 bytes); 44.15 s for both packs, peak 1,619,768 KiB |
| `make check-makefile` | exit 0 |

## 15. L8 (queue 633, 2026-12-08, worktree m2-l, commit b1a1b9bb6)

**DECISION 633-L18: the small, pin-exact test passes are simulated; the others are classed with their C++** (the coordinator's L8
item 1). The 16 `:pass-not-simulated` RUN lines of L7 named three passes. Two are small and their C++ is the test's whole
behaviour, so they are ported:
- `-test-bytecode-roundtrip` (test/lib/IR/TestBytecodeRoundtrip.cpp, its eight tests `test-kind=0..7` and its option
  `test-dialect-version=MAJOR.MINOR`, default 2.0). The writer's callbacks (BytecodeWriterConfig's attachTypeCallback and
  attachAttributeCallback, `bytecode-write/*callbacks*`): test 0's IntegerType in the group "funky" below version 2.0, test 1's
  and test 7's TestI32Type in builtin's encoding (7 with an unowned blob), test 3's TestAttrParamsAttr as a 2xi32 dense. The
  reader's callbacks (BytecodeReaderConfig's, `bytecode-read`): each reads through a dialect reader and falls through on failure,
  and the entry's reader is reset to its start after a failure (parseCustomEntry's `reader = EncodingReader(entry.data,
  fileLoc)`). Test 6 downgrades the native properties (writeProperties' `downgrading op properties...`). The test dialect's version
  is written by the writer.
- `-test-lazy-loading` below kLazyLoading: at version 1 nothing is lazy (BytecodeReader.cpp:2034), so it prints `Has 0 ops to
  materialize`.

The third pass is `-canonicalize` (i1_roundtrip.mlir:2 and :3: lib/Transforms/Canonicalizer.cpp over GreedyPatternRewriteDriver.cpp
and every dialect's patterns and fold hooks). It stays classed `:pass-not-simulated`, with `-test-lazy-loading` at version 6 (the
lazy-loadable IR sections and Operation::print of a partly loaded op, bytecode-lazy-loading.mlir:1): folding one operation would not
be the pass. The class now cites their C++.

Two more fixes go with it:
- **VectorType's getChecked.** BuiltinDialectBytecode.td's cBuilder makes the reader check a vector's element type:
  invalid-type-remapping.mlir's `!test.i32` in a vector is refused with "invalid vector type".
- **mlir-opt's two streams in order.** A pass's llvm::outs() is buffered and flushed before each write to llvm::errs() (tied to
  outs) and at exit. mlir-opt's own output (the prints, the bytes) is written at MlirOptMain's end. A RUN line's `2>&1` sees them
  merged in that order (`:merged`).

Alternatives:
- (b) Class every test-pass line, as L7 did. Rejected: these passes are short and pin-exact, and their lines test the bytecode's
  callbacks.
- (c) Port -canonicalize's greedy driver. Rejected: it is a pass framework, not the bytecode's level.

**Classes.** 13 of the 16 lines pass (run 81 of 84). The three left are `:pass-not-simulated`, with their C++ cited. Five classes
that no row named any more were removed: `:prop-custom-print`, `:complex-dense-print`, `:run-print-aliases`, `:run-print-p2` and
`:read-level-type`.

**Controls** (test/mlir/controls-bytecode.edn), each with its check:
- `:no-version`: the test dialect's version is not written, so test 0's reader leaves the "funky" group to a dialect it cannot load.
- `:callback-group`: TestI32Type is written in the test dialect's group.
- `:no-reset`: the entry's reader is not reset after a callback fails.
- `:vector-element`: VectorType is not checked.
- `:lazy-threshold`: the lazy threshold is taken as 1.

**The oracle judge's rejection reason.** A `:rejected` row whose text writes an operation of mlir/test/lib in its custom form says
so (`; why: `): Homebrew's stock mlir-opt does not register these ops. The summary counts such rows apart, with no verdict. The
`:stock-reason` check and its control (another rejection, IR/invalid.mlir#3's parser error, must not claim it) are in
test/mlir/controls-oracle-bytecode.edn.

## 16. L9 (queue 633, 2026-12-08 and 2026-12-09, worktree m2-l at mlir2-1208 d59b4c229, then 9b3c69451, then 063184d1c, merged): the user's record judged

**The record.** It is the user's run of the bundle v2: Homebrew's mlir-opt 23.1.7 on Darwin arm64, 7,523 cases, pinned at a734cb112
(test/mlir/oracle-pin.edn; since 633-G1 the pack `mlir-oracle-results-llvm-23.1.7` on oracle-packs). It is read in place. Each case's
`bd`, `b5` and `b0` bytes were judged three ways:
- **write**: our writer's bytes of the case as mlir-opt holds it must equal mlir-opt's bytes.
- **read**: our reader's forms of mlir-opt's bytes must equal the case's.
- **again**: our writer must reproduce the bytes it read.

Before L9's fixes, 687 of the `bc-default` rows passed. With the op-name rule alone, 4,513 passed. Each cause was found from the bytes (a decoder of the sections, the
first differing entry, mlir-opt's own read-backs rd, r5 and r0 and its generic print g). It was then fixed in the judge's model or
in the writer where the pin's source says how, or classed.

**The judge's model: the case as mlir-opt holds it after parsing** (`arbace.mlir.oracle-bytecode/located`):
- **An op's location is its name's token**, not its first result's: OperationParser::parseGenericOperation sets `srcLocation` at
  the op name's string (mlir/lib/AsmParser/Parser.cpp:1529), and parseCustomOperation sets it at the custom name's token (:2085,
  :2181). parseOperation's `loc` at the first result (:1263) only places its errors. asmprinter/add-locs used the first result's
  token, so every op with a result was off by its `%x = `. The judge strips the results' positions before add-locs (`at-op-name`).
  This is posted to P, whose add-locs it is.
- **linalg's built regions** (`built-locs`, LinalgOps.cpp):
  - A named op's region is built by fillStructuredOpRegion (:138-165): its arguments are at getUnknownLoc() (:151), and every op
    built in it by an ImplicitLocOpBuilder is at getUnknownLoc() (:161).
  - linalg.transpose and linalg.broadcast build their region by buildIdentityRegion (:2023, buildGenericRegion :1116-1134): each
    argument at its operand's location, the yield at the op's.
  - linalg.map's and linalg.reduce's short form uses addBodyWithPayloadOp (:1546-1580): the arguments at getUnknownLoc(), the
    payload op and the yield at the op's location.
- **The verifier's memoized maps.** mlir-opt verifies the parse. A named op of LinalgNamedStructuredOps.yaml with static maps
  answers getIndexingMapsArray (LinalgInterfaces.cpp:1337) by structuredOpIndexingMapsFormat
  (mlir-linalg-ods-yaml-gen.cpp:621-636). That caches the maps on the op as the discardable attribute
  `linalg.memoized_indexing_maps`, so mlir-opt's bytes hold it. The maps are those of M's verifier model (ops/verify-linalg).
- **`--no-implicit-module`**: the root is the op itself (bytecode-write's write-forms, `:implicit-module false`).

**The writer and reader, fixed where the pin says how:**
- **The textual fallback** (BytecodeWriter.cpp:890: an attribute or type of a dialect without an encoding of its own is written as
  its print, `RawEmitterOstream(attrTypeEmitter) << entryValue`, with an AsmState of its own):
  - Each entry's distinct attributes are numbered from 0 in that print's order (AsmPrinter.cpp's DistinctState):
    `bytecode-write/standalone-print`. Their identity is kept apart with `:dids`, so two entries that print alike but hold
    different distinct attributes stay two (they had merged into one in the first fix).
  - A dense literal whose elements are one value is printed as its splat (`uniqued-splats`): MLIR holds it so,
    DenseIntOrFPElementsAttrStorage::getKey.
  - The reader parses each textual entry's `distinct[N]` as that entry's own (`bytecode-read/own-distincts`):
    mlir::parseAttribute's ParserState starts with no distinct attributes (AttributeParser.cpp's parseDistinctAttr).
- **Fused locations** as FusedLoc::get makes them (mlir/lib/IR/Location.cpp:208-243, called by parseFusedLocation; `uniqued-loc`):
  a fused location of the same metadata is flattened, unknown ones dropped, each location kept once, and a single location
  without metadata becomes itself.
- **An unregistered op's properties** are read as an attribute (BytecodeReader.cpp:1292-1300). Only a registered op with a
  properties interface reads them natively.
- **ROCDL's cache policy** (`ROCDL_DefaultCachePolicyAttr`) derives from DefaultValuedAttr (ROCDLAttrs.td:113-114), so it is
  written by writeOptionalAttribute. This is not a 23.1.7 change: the 23.1.5 source says the same.
- **The parse's region order** (`bytecode-write/text-order`): scf.index_switch's format writes its case regions before its default
  region, which is its region 0 (SCFOps.td:1195-1199). The parser makes the use-lists in the text's order, so the use-list model
  takes the regions by their place in the text. The text check's second derivation (`bytecode/printer-orders`, over P3's
  use-lists) now orders the regions the same way. Three core-tier sections (SCF canonicalize#89, mem2reg#32, #33) had disagreed
  until it did.

**What is left, classed:**
- test/mlir/divergences-oracle-bytecode.edn:
  - `:distinct-across-textual-entries` (by design): a distinct attribute that a textual entry shares with another entry is two
    attributes once read. mlir-opt's own round trip does the same on both cases (Target/LLVMIR/attribute-alias-scopes.mlir#0,
    Dialect/LLVMIR/loop-metadata.mlir#1).
  - `:unreadable-by-both` (by design): IR/print-unsafe-null-operand.mlir#0. mlir-opt's own read of its bytes fails with
    `invalid value index: 0`, and ours fails alike.
  - `:textual-print` (deferred to P's printer, closed at L9's last step): MLIR's attribute or type printed differently from
    ours. An untyped integer parameter gets `: i64` (DLTI's `index = 32 : i64` among them), complex parts print as APFloat
    prints them, a nested `!llvm.struct` loses its prefix, and a nested `!llvm.ppc_fp128` keeps it (LLVMTypeSyntax.cpp:25-32's
    dispatchPrint). Ten cases at the first record: P5's printer (f4e8d4d25, in mlir2-1208 60981d63b) fixed three, and P6's
    `asmprinter/standalone-text` (bd3e0b1f0, in b255e4f84), which the writer's textual entry prints since, the other seven.
  - `:inherent-attr-of-another-kind` (deferred): Dialect/LLVMIR/inlining.mlir#2's `function_entry_count = 42 : i64`, which
    setInherentAttr's dyn_cast_or_null drops (LLVMOps.td:2042).
  - `:props-below-v5` (by design, L6): the native properties lost below version 5. Each of its 74 rows is a case on which
    mlir-opt's own read-back of its `b0` bytes differs from its print (below). The first record had 73: Target/LLVMIR/ptr.mlir#0's
    `bc-v0` row joined once P5 fixed its print.
  - `:version-23.1.7` stays empty: no cause the record shows is a 23.1.7 difference. Every one is in the 23.1.5 sources.
- test/mlir/divergences-bytecode.edn:
  - `:distinct-across-textual-entries` (by design): the text check's eight core-tier sections that now differ from their text
    by that identity alone (each row's normal forms equal once the distinct ids are dropped).
  - `:rejected-by-both`: D's class (633-D16, test/mlir/divergences-bytecode-rejected.edn on mlir2-row), moved here at the
    coordinator's request, so that D can drop the extra file.

**MLIR's own b0 round trip** differs on 75 cases: mlir-opt reading back its own `b0` bytes (`r0`) against its generic print
(`g`). The cases mostly lose native properties below version 5:
- 34 affine.linearize_index (`disjoint` read back as `disjoint = false`);
- 27 llvm.getelementptr (`noWrapFlags` read back as 0);
- 14 with llvm's integer ops' `overflowFlags` read back as 0 (llvm.add in 9, llvm.sub and llvm.mul in 8 each, llvm.trunc and
  llvm.shl in 2 each; some cases also have a getelementptr);
- four of the test dialect: test.symbol_with_result's and test.symbol's properties, test.two's and test.top's.

Below kNativePropertiesEncoding (5), no properties section is written: an op's attributes are its getAttrDictionary(), with the
inherent attributes merged in (BytecodeWriter.cpp:1019-1040). A native property that is not an attribute is lost: a UnitProp, an
IntProp, an enum property such as the overflow flags, or an unregistered op's `<{...}>`. mlir-opt's own bytes lack it. Each such row
of ours is in the class `:props-below-v5` (L6): our own bytes at that version read back alike, and are kept at version 5.

Two cases are the distinct identity above: loop-metadata.mlir#1 and attribute-alias-scopes.mlir#0, which also differ at `b5`
and `bd`.

Two more are unread:
- IR/print-unsafe-null-operand.mlir#0: `invalid value index: 0` at every version.
- Target/LLVMIR/ptr.mlir#0 at `r0`: version 0 lost ptr.load's atomic ordering and kept its syncscope, so its verifier rejects the
  op (`expected syncscope to be null for non-atomic access`).

The judge prints these counts in its summary ("MLIR's own round trip").

**VCIX under the stock registry** (L9, after the resume; P5 does the same in asm's `*stock*`). mlir/lib/RegisterAllDialects.cpp:112-160
at the pin, registerAllDialects' `registry.insert`, names neither the test dialect nor VCIX, so Homebrew's mlir-opt loads neither:
- `bytecode-dialects/stock-absent-dialects` and `stock-registered-dialect?`: under `*stock*`, an op of VCIX is unregistered, as an
  op of mlir/test/lib already was.
- The judge's `:rejected` reason says why for such an op in a case without `--allow-unregistered-dialect`
  (`stock-unloaded-op`): AsmParser/Parser.cpp:1541-1553, `operation being parsed with an unregistered dialect`. These are the
  record's 17 VCIX cases, Target/LLVMIR/vcix-rv32.mlir and vcix-rv64.mlir, 51 rows counted apart.
- The self-test's stub rejects such a case with the parser's words.
- Check `_check/stock-reason-vcix`, and its control `_control/stock-reason-vcix-loaded` (`:vcix-registered`: VCIX taken as
  loaded, so the reason must not claim the cause).

**The judge's `--only RE`** (`oracle judge --bytecode --only RE`) judges the cases whose manifest id RE finds, held to their rows of
the record alone, and refuses `--record`. **The non-self-test path is tested**: `oracle selftest`'s step h runs it on the pinned
record when it is unpacked (`env.txt`'s `kind: oracle`), with `--only '^samples/'`. It goes through the pin's check, the work
directory, the rows and the judgment against test/mlir/oracle-bytecode-results.edn, and it must print `oracle judge --bytecode: ok`.

**Controls** (test/mlir/controls-oracle-bytecode.edn, kind `:broken`, L9). Each undoes one finding with a switch of
`*broken*`, on a case of the record that it explains, and must fail; each has a `:same` check of the subject, which must pass:

| switch | what it undoes | subject |
|---|---|---|
| `:first-result-loc` | an op at its name's token | samples/oracle-samples.mlir#0 |
| `:no-built-locs` | fillStructuredOpRegion's unknown locations | dealloc-memoryeffect-interface.mlir#6 |
| `:no-built-locs` | buildIdentityRegion | one-shot-bufferize.mlir#13, `b5` |
| `:no-built-locs` | addBodyWithPayloadOp | transform-pack-greedily.mlir#5, `b0` |
| `:no-memo-maps` | the memoized maps | generalize-named-ops.mlir#7 |
| `:wrap-root` | --no-implicit-module | print-skip-regions.mlir#0 |
| `:region-order` | scf.index_switch's text order | SCF canonicalize.mlir#89 |
| `:text-distinct-ids` | each entry's ids from 0 | LLVMIR loop-metadata.mlir#0 |
| `:shared-distincts` | each entry's own distincts | the same, `b5` |
| `:no-splats` | the splat | mem2reg.mlir#45 |
| `:no-fused-uniquing` | FusedLoc::get | samples/read-samples.mlir#5, `b0` |
| `:stock-props` | the unregistered op's properties | IR/invalid-ops.mlir#16 |
| `:rocdl-policy-required` | ROCDL's optional policy | mmra.mlir#1 |

invalid-ops.mlir#16 expects errors, and the self-test's stub writes no bytes for such a case, so its pair runs on the user's record
alone and is skipped in the self-test. In the text check (test/mlir/controls-bytecode.edn, `:row`):
- `_control/row-index-switch-held-order`: the writer's `:region-order` must disagree with the printer's derivation.
- `_check/row-distinct-across-entries`: loop-metadata.mlir#1 must fail, by design.

**Measures** (2026-12-09, L8 and L9 together: the worktree m2-l at mlir2-1208 9b3c69451 merged, the record at 60981d63b merged; every process under the guard,
`GOMEMLIMIT=2500MiB`):

| check | result |
|---|---|
| the user's record (`oracle judge --bytecode`), at L9's last step | `bc-default` 5,380 pass, `bc-v5` 5,380, `bc-v0` 5,306; 4, 4 and 78 fail, all classed (74 `:props-below-v5`, 6 `:distinct-across-textual-entries`, 3 `:inherent-attr-of-another-kind`, 3 `:unreadable-by-both`); 1,653 rejected (45 a test op's custom form, 51 VCIX's) and 486 not read in each run; 0 unclassed |
| text/core-tier | 6,610 of 6,619 pass, 8 by design (`:distinct-across-textual-entries`) and 1 `:rejected`; 304 sections with use-list orders in their bytes, 534 values ordered; every section's model equal to P3's, its regions in the text's order |
| text/bytecode-tests | 74 of 74 at 6; versions 0-5 as recorded |
| text/samples | 32 of 33 and 1 `:rejected` at 6; versions 0-5 as recorded |
| run | 81 of 84 (68 at L7): the 13 `-test-bytecode-roundtrip` and `-test-lazy-loading` lines of L8 pass; 3 `:pass-not-simulated` |
| mlirbc | 6 of 34, as before |

**After the merge of mlir2-1208 9b3c69451** (at 55f5fb304, 2026-12-09): the plain judge said ok while every `:rejected` row's
reason differed from the record (the merged `oracle/first-error` drops the case's path and `error: `), and six cases that expect
errors went from `:rejected` to `:not-read`: the merged reader rejects them too (Dialect/LLVMIR/tbaa-invalid.mlir#2,
IR/invalid-file-metadata.mlir #6 to #10). Both changes are recorded. The plain judge then held only a `:pass` to the record, so
now it holds every row, result and reason (doc/mlir/ORACLE.md), with the self-test's step g2 as its control.

**L9's last step** (2026-12-09, the coordinator's: mlir2-1208 b255e4f84 merged, with P6 bd3e0b1f0). P's patch
(`m2-p/.tmp/p/p6/l-writer.patch`, applied as written) makes the writer's textual entry `asmprinter/standalone-text` of the
attribute or type, the attribute as MLIR holds it printed with an AsmState of its own (BytecodeWriter.cpp:890), in place of the
forms' print: the `:textual-print` class closed, its 21 rows pass. The writer's knobs map onto P's: `:text-distinct-ids` its
`:distinct-ids`, `:no-splats` its `:dense-splat`, and a new one, `:textual-raw`, its `:standalone-raw` (the forms as read), with
two pairs in test/mlir/controls-oracle-bytecode.edn: `_check/same-textual-i64` and `_control/broken-textual-raw-i64` on
Target/LLVMIR/gpu.mlir#1 (`bd`, `#gpu.select_object<1 : i64>`), `_check/same-textual-apfloat` and
`_control/broken-textual-raw-apfloat` on Dialect/Complex/attribute.mlir#0 (`b5`). Between, the merges of 60981d63b (P5), 3280daa76
(E1i) and 7d8081b9b (M5): P5 fixed three cases' nine rows, E1i moved none, M5's reader rejects
Dialect/LLVMIR/nvvm-target-invalid.mlir#1 as mlir-opt does (3 rows from rejected to not read).

**Proofs** (2026-12-09, the worktree m2-l at 55f5fb304 with L9's changes; every process under the guard, `GOMEMLIMIT=2500MiB`, one
at a time):

| check | result |
|---|---|
| `bin/repr-mlir oracle judge --bytecode --record` | exit 0, 251.32 s, peak 2,589,352 KiB; 22,569 rows, 0 unclassed, 43 control and check outcomes as they must (the VCIX pair among them); the record free of the Mac's paths |
| `bin/repr-mlir bytecode check`, then `core-tier` | exit 0, 194.21 s together, peak 2,586,544 KiB; run 81 of 84, text 32 of 33 and 1 rejected, 74 of 74; the core tier 6,610 of 6,619 as recorded, 304 sections with use-list orders, 534 values; 436 outcomes as they must |
| `bin/repr-mlir bytecode check --version V samples bytecode-tests`, V 0 to 5, then `bytecode roundtrip` | exit 0 (in 154.59 s with the packs and check-makefile, peak 2,190,908 KiB); `mlirbc` 6 of 34 |
| `bin/repr-mlir oracle selftest` | exit 0, 363.31 s, peak 2,482,404 KiB; 80 outcomes as they must, among them step g2 (a changed row of the record reported), step h (the real record's path: `bc-default` 16 rows, 15 pass, ok) and the VCIX pair |
| `bin/repr-mlir oracle selftest --full` | exit 0, 944.65 s, peak 2,590,524 KiB; `bc-default` 5,058 pass, 2 fail, 1,978 rejected (51 VCIX's), 485 not read, all classed |
| `bin/repr-mlir oracle pack`, twice | equal bytes, unchanged by L9: v2 `f17ae3276b4ea44e0a331960be1eae40d1e8ebcfa7a4d4e144ad401e00d6cb33` (1,174,020 bytes), v1 `c1faa335ed97ba4b4a99eca90236a490deca67301bec3951573980f03c91c68a` (1,172,840 bytes) |
| `make check-makefile` | exit 0 |

**Proofs of the merges and the last step** (2026-12-09; every process under the guard, `GOMEMLIMIT=2500MiB`, one at a time):

| tree | check | result |
|---|---|---|
| 60981d63b merged (477aa4012) | `oracle judge --bytecode` | 9 rows reported against the record (P5's three cases), the classes updated, `--record`: exit 0, 230.49 s, peak 2,595,336 KiB |
| 3280daa76 merged (2f0c70c49) | `oracle judge --bytecode` | exit 0, held byte for byte, 361.84 s, peak 2,601,748 KiB |
| 3280daa76 merged | `bytecode check`, `core-tier`, `oracle selftest --full` | exit 0, 1,615.46 s together, peak 2,600,912 KiB; as before |
| b255e4f84 merged, P's patch (c6f8a65c0) | `oracle judge --bytecode --record`, then plain, `bytecode check`, `core-tier`, `bytecode roundtrip`, `oracle selftest` | exit 0, 1,248.25 s together, peak 2,612,408 KiB; the record 5,380 / 5,380 / 5,306 pass, 0 unclassed, 47 outcomes as they must at each judge; run 81 of 84, text 32 of 33 and 1 rejected, 74 of 74, the core tier 6,610 of 6,619 as recorded (436 outcomes as they must); `mlirbc` 6 of 34; the self-test's 118 outcomes as they must |
| 063184d1c merged (9ee8af978) | `oracle judge --bytecode` | exit 0, held byte for byte, 376.34 s, peak 2,599,364 KiB, 47 outcomes as they must; the merge changes no file the bytecode level reads |

## 17. L10 (queue 633, 2026-12-09, worktree m2-l at mlir2-1208 64fe35cc6 merged): one model of each thing

The coordinator's two consolidations, so that the bytecode judge keeps no model of its own that another track owns.

**The IR mlir-opt holds: E1i's `arbace.mlir.held-ir`.** The judge's `held` (arbace/mlir/oracle_bytecode.ae) runs
`held-ir/held` on the reader's forms under the stock registry (`asm/*stock*`) before it locates them, in place of L9's own
memoized-maps model:
- **The parse's resolution.** Its error is a refusal: `:rejected` when mlir-opt rejects the text too (no row moved), else a
  failure.
- **The ops' creation.** setInherentAttr's `dyn_cast_or_null` drops an inherent attribute of another kind than its property's.
  This settles `:inherent-attr-of-another-kind`: Dialect/LLVMIR/inlining.mlir#2's `function_entry_count = 42 : i64`
  (LLVMOps.td:2042) is dropped as mlir-opt drops it, and its 3 rows pass. The class is closed, with a note in its place.
- **The verifier's side effects.** `linalg.memoized_indexing_maps` comes from ops/verify-linalg's registered effect
  (mlir-linalg-ods-yaml-gen.cpp:621-636). No row moved, so held-ir's maps are L9's.

`--emit-bytecode` writes with no printer verification, so `held`'s `generic?` is true: the verifier's effects are there unless
the parse ran without the verifier.

The judge's switches map onto held-ir's models: `:no-memo-maps` turns off its `:verify-effects`, and a new `:no-inherent-drop`
turns off its `:inherent-kind`. Each has a pair in test/mlir/controls-oracle-bytecode.edn: `_check/same-memoized-maps` and
`_control/broken-memoized-maps` (as at L9), `_check/same-inherent-drop` and `_control/broken-inherent-drop` (inlining.mlir#2,
`bd`).

**The location rules: `asmprinter/add-locs`.** P asked for this move, the coordinator lifted the bar on asmprinter.ae for it, and
the diff was posted on the board for P7's review. L9's `at-op-name` and `built-locs` are gone from the judge. add-locs now has
both rules itself:
- An op written without `loc(...)` is at its name's token (Parser.cpp:1529, :2085, :2181). Before, it was at its first
  result's (:1263, which places only errors).
- linalg's built regions are a region whose arguments the text does not write:
  - a named op's arguments and ops are at UnknownLoc (fillStructuredOpRegion, LinalgOps.cpp:151, :161);
  - linalg.transpose's and linalg.broadcast's arguments are at their operands' locations (buildIdentityRegion,
    buildGenericRegion :1116-1134);
  - linalg.map's and linalg.reduce's short-form arguments are at UnknownLoc (addBodyWithPayloadOp :1546-1580).

asmprinter's `*broken*` gains `:first-result-loc` and `:no-built-locs`. The judge passes its own switches of those names to it,
so L9's four location controls (oracle-samples#0, the three built-region cases) hold as before.

add-locs' other callers now get the same rules:
- the debuginfo print, which print-check covers: IR/locations.mlir, pretty-locations.mlir and the rest pass;
- mliri's `rv-table`: a runtime-verification error's location is now the op name's column, as mlir-opt's is. The Integration
  tests check `loc({{.*}})`, so no eval row should move.

P7 reviewed the diff (the board, 2026-12-09T09:43:56Z): OK to commit. P raised one point, not blocking. `env`, the values'
locations for buildIdentityRegion, is one flat map filled in walk order. So an operand defined later in the text (dominance
allows it) would take an earlier same-named value's location. That is said in a comment: no row of the user's record shows one.
P's replacement for doc/mlir/ASMPRINTER.md's Locations paragraph moved with the code, by P's request.

**Proofs** (the worktree m2-l at 1bade6c5c with L10's changes, mlir2-1208 64fe35cc6 merged; every process under the guard,
`GOMEMLIMIT=2500MiB`, one at a time, 2026-12-09T09:42:03Z to 10:04:53Z, 1,370.74 s, peak 2,600,204 KiB; `.tmp/l10/proofs.sh`):

| check | result |
|---|---|
| `bin/repr-mlir oracle judge --bytecode` before the record | 3 rows differ from the record, inlining.mlir#2's, now `:pass`; nothing else moved |
| `bin/repr-mlir oracle judge --bytecode --record`, then plain | exit 0, held: `bc-default` 5,381 pass / 3 fail, `bc-v5` 5,381 / 3, `bc-v0` 5,307 / 77; 1,653 rejected, 486 not read each; 74 `:props-below-v5`, 6 `:distinct-across-textual-entries`, 3 `:unreadable-by-both`; 0 unclassed; 49 controls and checks as they must |
| `bin/repr-mlir print-check` (add-locs' debuginfo print) | OK: 184 files, 180 pass, 4 refused, as recorded; 26 of 26 controls hold |
| `bin/repr-mlir oracle selftest` | exit 0; 120 outcomes as they must, the inherent-drop pair and step h among them |
| `bin/repr-mlir oracle pack`, twice | equal bytes, unchanged: v2 `f17ae3276b4ea44e0a331960be1eae40d1e8ebcfa7a4d4e144ad401e00d6cb33` (1,174,020 bytes), v1 `c1faa335ed97ba4b4a99eca90236a490deca67301bec3951573980f03c91c68a` (1,172,840 bytes) |
| `make check-makefile` | exit 0 |

The comment in add-locs came after these runs. The controls were run again on it: 49 hold.


## 18. L11 (queue 633, 2026-12-09, worktree m2-l at mlir2-1208 8faf00ae2 merged, 00b9d81d3): the record's not-read rows and the by-design classes

**The 486 `:not-read` rows a run (1,458).**
- None is our bytecode reader's, and none is a split or multi-input case.
- Each is a text that mlir-opt rejects too: its `g` run exits non-zero, and the manifest says it expects errors.
  - 484 a run: our text reader rejects it with mlir-opt's error.
  - 2 a run: not one operation under --no-implicit-module.
- The text judges count every one as a `:pass`, "both reject".

The judge looked at our text reader before mlir-opt's run. It now checks mlir-opt's rejection first. The row is `:rejected`, and
its reason adds `; ours too: ...`: our reader's rejection for 1,452 rows, "not one operation" for 6. `:not-read` is 0 in the
record. No port was owed.

By file, a run: IR/invalid-builtin-attributes.mlir 93, IR/invalid.mlir 49, IR/invalid-affinemap.mlir 34,
IR/invalid-builtin-types.mlir 34, Dialect/LLVMIR/invalid.mlir 32, Dialect/Vector/invalid.mlir 32, Dialect/Linalg/invalid.mlir 26,
Dialect/LLVMIR/types-invalid.mlir 24, Dialect/Affine/invalid.mlir 17, Dialect/Func/invalid.mlir 16, the rest fewer.

By area: IR 260, Dialect/LLVMIR 71, Linalg 36, Vector 32, Affine 19, Func 16, MemRef 14, Arith 12, Target/LLVMIR 8, SCF 6,
Tensor 5, ControlFlow 4, Builtin 2, Bufferization 1.

The control `:row` takes a section's text check to a result: `_check/row-both-reject` and `_control/row-reader-alone`, on
Dialect/Affine/invalid.mlir#39 `bd`.

**The by-design classes on mlir-opt's own read.** A read that differs or fails names mlir-opt's read-back of the same bytes beside
it (`their-read`, the runs `rd`, `r5`, `r0`):
- `:prints`: our generic print of what we read equals the run's output byte for byte;
- `:fails`: both fail with the same error.

A read whose IR differs is verified as BytecodeReader.cpp:2445 verifies it (track M's `first-failure`, the stock registry). Each
by-design class's `:match` requires the evidence. The controls are `_check/their-read-prints`, `_control/their-read-prints-other`,
`_control/their-read-unchecked`, `_check/their-read-fails` and `_control/their-read-fails-other`.

What the evidence found:
- **`:props-below-v5`, 73 rows, all `:prints`.**
  - Below v5 only the attribute dictionary is written (BytecodeWriter.cpp:1019-1040), and mlir-opt's r0 shows the same loss.
  - 16 of these rows were ours: llvm.add, sub, mul, shl and trunc's `overflowFlags`, and llvm.getelementptr's `noWrapFlags`.
    These native EnumProps are written with no attribute dictionary. mlir-opt creates them with their storage's initial value
    (r0 prints `<{overflowFlags = 0 : i32}>`). Our reader gave the initial storage only when a dictionary was written.
  - Fixed in bytecode_read.ae's ir-op. The control is `:props-init-with-attrs-only`, with `_check/their-read-native-init` and
    `_control/their-read-native-init-dropped` on Target/LLVMIR/nsw_nuw.mlir#0 `b0`.
- **Target/LLVMIR/ptr.mlir#0 `bc-v0` is ours** and leaves the class.
  - mlir-opt's r0 fails the verifier after the parse: `'ptr.load' op expected syncscope to be null for non-atomic access`
    (PtrDialect.cpp:147-165, verifyAtomicMemOp).
  - Our verifier has no port of it, so the row is in the deferred `:verifier-after-read-unported`, owner E1.
- **`:distinct-across-textual-entries`, 6 rows, all `:prints`.** Still by design. Each textual entry is parsed with a fresh
  parser state, so a fresh distinctAttributes map (AttributeParser.cpp:1364-1369; BytecodeReader.cpp:1566-1568).
- **`:unreadable-by-both`, 3 rows**, IR/print-unsafe-null-operand.mlir#0.
  - Our writer refuses, which is the pin's contract: IRNumbering.h:186-188 asserts `value not numbered`.
  - Homebrew's release build compiles the assert out, writes bytes anyway, and its own reader then fails (`invalid value index: 0`).
  - The text row (bytecode.ae), the oracle rows and the class's `:why` now say this once. No write-0 rule was added.

**D's review.** `:test-dialect-1.12`'s `:why` was corrected:
- writeVersion takes the writer config's target (TestDialectInterfaces.cpp:105-109), and TestVersionedOpA omits `modifier` below
  2.0 (TestOpDefs.cpp:1612-1627);
- only writeAttribute (:74-83) and with_versioned_properties (TestOpDefs.cpp:1659-1664) always write 2.0's encoding;
- it stays by design because mlir-opt's command line names no dialect version (MlirOptMain.cpp:88-110).

**The self-test's stub** used to print the case's synthetic text for every read-back. That gave the by-design rows no evidence. It
now prints our reader's read of its own bytes, generic, as their-read prints ours. A control whose subject our writer refuses runs
on the user's record alone.

**Proofs** (every process under the guard, `GOMEMLIMIT=2500MiB`, one at a time; `.tmp/l11/p1.sh`, then `.tmp/l11/p2.sh`):

| check | result |
|---|---|
| `bin/repr-mlir oracle judge --bytecode --record`, then plain (2026-12-09T11:07:46Z to 11:24:33Z) | exit 0, held: `bc-default` 5,381 pass / 3 fail / 2,139 rejected, `bc-v5` the same, `bc-v0` 5,307 / 77 / 2,139; 0 not read; 73 `:props-below-v5`, 6 `:distinct-across-textual-entries`, 3 `:unreadable-by-both`, 1 `:verifier-after-read-unported`; 0 unclassed; every control and check as it must |
| `bin/repr-mlir bytecode check --record runs samples bytecode-tests` | exit 0; the record unchanged: runs 81 of 84 (the 3 `:pass-not-simulated`), samples 32 of 33 and 1 rejected, bytecode-tests 74 of 74 |
| `bin/repr-mlir oracle selftest` (the first run, in p1, failed 11 problems: the stub gave the by-design rows no evidence; then the stub fixed, p2, 2026-12-09T11:28:28Z to 11:36:07Z) | exit 0, 458.56 s, peak 2,585,980 KiB; the bytecode part ok, the controls whose subject the stub has no bytes for skipped, the text and canonical parts ok |

### 18.1. Item 2: the print cell's last three `:pass-not-simulated` lines (L11's successor, L12; worktree m2-l at mlir2-1208 074c22a0f and mlir2-D-math 70e45b33c merged)

The class held three RUN lines. All three pass now, run 84 of 84, and the class is closed (a comment in
`test/mlir/divergences-bytecode.edn` names what closed it).

**`run/Bytecode/bytecode-lazy-loading.mlir:1`: lazy loading** (commit 9c0685228, from the drafts `.tmp/l11/drafts/lazy_read.py`,
`lazy_pass.py` and the lazy part of `controls.py`, applied by hand; one closing parenthesis of `read-bytes` was wrong in the draft).
- The reader (bytecode_read.ae): `read-bytes` takes `{:lazy true}`. Lazy loading is off below kLazyLoading
  (BytecodeReader.cpp:2034-2035). An isolated op whose regions are an IR section of their own (:2500-2519) gets a cell and a thunk:
  the thunk is materialize (:1660-1672), its regions parsed later in a value scope of their own. Materializing an op can add the
  isolated ops inside it to the list. The result carries `:lazy {:ops :render :remaining :materialize!}`. The op form carries the
  cell as metadata, and `number-distincts` keeps it.
- The pass (bytecode.ae's `lazy-loading`, TestLazyLoading.cpp:30-96): the module is written at the version (-1 the writer's default)
  and read lazily, and every lazy op is taken in the reader's order. Then `Has N ops to materialize`, and for each op in turn:
  Before Materializing, the op printed, Materializing, the op printed again, `Has N`. `print-in-top` is Operation::print
  (AsmPrinter.cpp:4205-4219): an AsmState over the top (the module). It is verified first, and the print is generic while it
  fails (verifyOpAndAdjustFlags, :2094-2120; track M's `first-failure`). Then printFullOpWithIndentAndLoc: no alias, indent 0, no
  location, the names the top's SSANameState gives.
- Checked from the run's output: the empty-region generic print is `({\n})`. The generic form holds while an empty SizedRegion<1>
  or an empty func.func body fails to verify. The custom form returns once the second `test.isolated_region` is loaded and the top
  verifies (`test.isolated_region %0#1 {`, with `arith.constant`'s `%c10` taking the custom print's name).
- Controls: `_check/run-lazy-loading-v6`; `_control/run-lazy-loading-eager` (lazy loading asked and not done: `Has 0`);
  `_control/run-lazy-loading-custom` (the custom form whatever the verifier says). The v1 pair's `:lazy-threshold` now moves the
  writer's and the reader's threshold together.

**`run/Bytecode/i1_roundtrip.mlir:2` and `:3`: `-canonicalize`** (commit afacb0546). This uses D-math's shared driver,
`arbace.mlir.greedy` (built from the WIP port of 7b83bcd66 and checked against GreedyPatternRewriteDriver.cpp), not a second copy.
- `canonicalize.ae` is now Canonicalizer.cpp's pass with its default options (Passes.td's CanonicalizerPass: top-down, region-simplify
  normal, 10 iterations, no rewrite limit, no CSE between iterations), `applyPatternsGreedily` on the module, the folds and
  materializeConstant of `arbace.mlir.fold`.
- `arith.extui`'s fold was added to fold.ae: ArithOps.cpp:1617-1630, extui of extui in place, else constFoldCastOp's zext.
- No canonicalization pattern is ported. An op whose ODS has a canonicalizer or canonicalize method is refused when the driver would
  try its patterns, and so is a loaded dialect with patterns of its own. At the pin none of arith, func or builtin has a pattern
  rooted at the ops of the test, or dialect-level patterns.
- The wiring (bytecode.ae's `mlir-opt`): `-canonicalize` is a known option. It is refused with options, beside the test passes,
  `-verify-roundtrip` or `-emit-bytecode`, and on a bytecode input with use-list orders. Each section's forms are canonicalized
  before the print.
- Result: test_in_memory_repr folds to `%cst = arith.constant dense<1> : tensor<32xi32>`, and test_i8_mixed's and test_i9_mixed's
  unused constants are erased, from the text and from its bytecode.
- Controls: `_check/run-i1-canonicalize`, `_check/run-i1-bytecode-canonicalize`, `_control/run-i1-canonicalize-no-fold` (the driver's
  `:no-fold` through `arbace.repr.mlir.canonicalize/*broken*`).

**Proofs** (every process under the guard, one at a time, 2026-12-09):

| check | result |
|---|---|
| targeted runs of the two tests (`arbace.repr.mlir.bytecode runs --trace FILE`, 11:41Z and 12:44Z) | each line passes, the new controls as they must |
| `bin/repr-mlir bytecode check --record runs` after the merge of 074c22a0f (12:22Z), then plain (12:23-12:24Z) | exit 0; the record: bytecode-lazy-loading.mlir:1 fail -> pass; runs 82 of 84, samples 32 of 33 and 1 rejected, bytecode-tests 74 of 74, 124 controls and checks as they must |
| `bin/repr-mlir bytecode check --record runs` with `-canonicalize` (12:45Z), then plain (12:45-12:47Z) | exit 0; the record: i1_roundtrip.mlir:2 and :3 fail -> pass; runs 84 of 84, samples 32 of 33 and 1 rejected, bytecode-tests 74 of 74, 127 controls and checks as they must (77.03 s, peak 2,436,876 KiB) |
| `bin/repr-mlir eval passes` (fold.ae changed; 12:47-12:48Z) | exit 0; D-math's math passes 5 of 5, 5 of 5 controls fail as they must |
| `bin/repr-mlir oracle judge --bytecode` (12:48-12:55Z) | exit 0, unchanged: `bc-default` and `bc-v5` 5,381 pass / 3 fail / 2,139 rejected, `bc-v0` 5,307 / 77 / 2,139; every control as it must (436.75 s, peak 2,607,120 KiB) |
| `bin/repr-mlir oracle selftest` (12:55-13:05Z) | exit 0, 570.14 s, peak 2,588,160 KiB; every part ok |

Print-check was not run: nothing P-side changed (the asmprinter, the printer and the oracle's text judges are untouched).
