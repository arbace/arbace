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
| `check [--record] [--version N] [--only RE] [runs] [samples] [bytecode-tests] [core-tier]` | `runs`: the RUN lines of `test/Bytecode` and `test/Dialect/Builtin/Bytecode` run as lit runs them; the others: each section's text written to bytecode (at version N, default 6), read back to the same normal form and written again to the same bytes |
| `td [--record]` | `mlir/bytecode-builtin.edn` regenerated from the pin's `BuiltinDialectBytecode.td` and compared byte for byte, with its negative control |

Rows against `test/mlir/bytecode-results.edn`, every non-pass in a class of `test/mlir/divergences-bytecode.edn` (goi's
format), the negative controls of `test/mlir/controls-bytecode.edn` failing and their checks passing. `REPR_MLIR_THREADS`
(default 4): the files or sections judged at once in the one process.

## 2. Sources (all at the pin, `llvm-project-23.1.5.src.tar.xz`, the pin of `test/mlir/corpora.edn`)

Read from `/root/arbace-mac/.tmp/mlir/src/llvm-project-23.1.5.src/` (the shared extraction); `llvm/lib/Support/APFloat.cpp`,
`APInt.cpp` and `llvm/include/llvm/ADT/APFloat.h`, which that extraction does not hold, were extracted from the same tarball
into the worktree's `.tmp/llvm-src/llvm-project-23.1.5.src/` (scratch, not committed).

| namespace | ports |
|---|---|
| `arbace.repr.mlir.bytecode-io` | `mlir/include/mlir/Bytecode/Encoding.h` (magic, versions 0-6, sections, the op mask); `BytecodeReader.cpp`'s `EncodingReader` (the prefix varints, their errors); `BytecodeWriter.cpp`'s `EncodingEmitter` (`emitVarInt`, `emitMultiByteVarInt`, `emitSignedVarInt`, sections and alignment) |
| `arbace.repr.mlir.bytecode-td` | `mlir/tools/mlir-tblgen/BytecodeDialectGen.cpp`'s reading of `mlir/include/mlir/IR/BuiltinDialectBytecode.td` (records by `arbace.asm.tablegen`'s evaluator): the table `mlir/bytecode-builtin.edn`, data, not code |
| `arbace.repr.mlir.bytecode-builtin` | `mlir/lib/IR/BuiltinDialectBytecode.cpp`'s helpers (the dense i1 packing, `readPotentiallySplatString`, `FileLineColRange`'s values); `mlir/lib/IR/AttributeDetail.h`'s `getKey` (a splat when all elements are equal); `AsmPrinter.cpp`'s `printDenseElementsAttrImpl`, `printDenseIntElement`, `printDenseArrayAttr` |
| `arbace.repr.mlir.apfloat` (`apfloat.ae`, shared with the printer since L2) | `llvm/lib/Support/APFloat.cpp` (the semantics table of every builtin float type, `initFromIEEEAPInt`, `convertIEEEFloatToAPInt`, one rounding `round-rational` for `convertFromString` and `convert`, one `toString`), `APInt.cpp`'s printing; `AsmPrinter.cpp`'s `printFloatValue`; the parser's literal reading (`StringRef::getAsDouble`, then `convert`). Track E2b's and track L's ports unified by L2 (§9) |
| `arbace.repr.mlir.bytecode-read` | `mlir/lib/Bytecode/Reader/BytecodeReader.cpp` (every section, versions 0-6, the lazy-loading structure read eagerly, its error messages), `BuiltinDialectBytecode.cpp`'s `readAffineExpr` through `arbace.repr.mlir.affine-simplify` (track K's port of `AffineExpr.cpp`'s constructors), `BuiltinAttributes.cpp`'s `DenseArrayAttr::verify` size check |
| `arbace.repr.mlir.bytecode-dialects` | `OpDefinitionsGen.cpp`'s `genPropertiesSupportForBytecode` and the legacy segment-size index; `mlir/test/lib/Dialect/Test/TestDialectInterfaces.cpp` (`TestBytecodeDialectInterface`), `TestOpDefs.cpp` (`TestVersionedOpA`, `TestOpWithVersionedProperties`), `TestDialect.cpp`'s `getPropertiesAsAttribute`; `BytecodeImplementation.h`'s `readSparseArray`/`writeSparseArray` |
| `arbace.repr.mlir.bytecode-write` | `mlir/lib/Bytecode/Writer/IRNumbering.cpp` (the walk, reference counts, `groupByDialectPerByte`, isolation, dialect resources) and `BytecodeWriter.cpp` (string, dialect, attribute/type, IR, resource, properties sections, use-list orders); `OpDefinitionsGen.cpp:1646-1702`'s `populateInherentAttrs` of the segment sizes; `AsmPrinter.cpp`'s `FallbackAsmResourceMap` (`buildResources`), `Parser.cpp:2662`'s `ParsedResourceEntry::getKind` |
| `arbace.repr.mlir.bytecode` | the verbs; lit's RUN-line semantics (`llvm/utils/lit`: pipefail, `not`, `2>&1`, `%s %S %p %t`), `MlirOptMain.cpp`'s options of the bytecode tests, `llvm-strings`' output |

## 3. The reader

Versions 0 to 6 and every section (string, dialect, attribute/type and offsets, IR, resource and offsets, properties), with
BytecodeReader.cpp's errors word for word (the 24 invalid files' RUN lines pass on them). The builtin dialect's attributes
and types are read by interpreting the table `mlir/bytecode-builtin.edn` (BuiltinDialectBytecode.td as
BytecodeDialectGen.cpp reads it); an attribute or type stored as its assembly text (any dialect without a custom encoding)
is read by the text reader (`arbace.repr.mlir.builtin`, F's `dialect-attr`/`dialect-type` forms). The test dialect's
encodings and versioned properties are ported (the corpus needs them); LLVM's and quant's custom encodings are refused,
named. Operations come out as the generic forms, named as MLIR's printer names them. The layer keeps what the forms cannot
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

Use-list orders are written from the layer's (a file read and written back keeps them). Text input has none: the writer
does not model the in-memory use order mlir-opt's parser leaves (uses created at op creation, forward references replaced),
so a text with forward-referenced multi-use values would lack the orders mlir-opt writes (DECISION 633-L5; no reference
bytes for text exist here, and builtin_fixed.mlir's own `cmp` against builtin_fixed_0.mlirbc passes).

## 5. The checks

- **roundtrip**: read, write back (the file's version, producer and orders), compare bytes; print generically, read the
  print again, equal forms (asm/normalize, else the normal forms' entries); that text written, the same bytes.
- **runs**: each RUN line of `test/Bytecode/**` and `test/Dialect/Builtin/Bytecode/*` as lit runs it: pipefail, `not`, `2>&1`,
  `%t` shared across a test's lines, mlir-opt simulated for `-allow-unregistered-dialect`, `-emit-bytecode`,
  `-emit-bytecode-version`, `-emit-bytecode-producer`, `-mlir-print-local-scope`, `-o`, `-split-input-file`,
  `-elide-resource-data-from-bytecode`, `-verify-roundtrip` (anything else, a pass, `unsupported:`, classed), its output the
  canonical print (`asm/canonical-text` where an op printer is registered, generic otherwise), FileCheck by
  `arbace.filecheck` (the line's own verdict), `cmp`, `diff`, `llvm-strings`. Errors as mlir-opt prints them.
- **text**: a section's text read (`arbace.repr.mlir`), written at the version, read back: the same normal form (values
  numbered by definition, attributes and types by their writer entries, MLIRContext's uniquing; distinct ids renumbered by
  first occurrence; a registered op's properties merged with its attributes), then written again to the same bytes.
  Corpora: `samples` (test/mlir/read-samples.mlir and oracle-samples.mlir), `bytecode-tests` (the RUN tests' sections),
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
| text/core-tier | 6,137 of 6,195 (the sections the read level reads among the 6,620 with no expected diagnostic); 51 LLVM custom encodings, 3 native properties, 5 test dialect interfaces, 1 undefined value |
| check (runs, samples, bytecode-tests) | 37.7 s, 1.19 GB peak |
| check core-tier | 2 min 1 s in seven processes, 2.24 GB peak |

By hand (oracles, never in a verdict; the VM's LLVM 23.1.7): `llvm-tblgen --print-records` of the pin's
BuiltinDialectBytecode.td gives the table's 26 attribute and 35 type codes in the same order; `REPR_MLIR_BC_FC_KEEP=DIR
bin/repr-mlir bytecode check runs` keeps each FileCheck stage's input and words, and FileCheck 23.1.7 run on the 49 gives
arbace.filecheck's exit on every one (44 pass; 5 fail: attrs.mlir's complex print, versioned_op_with_native_properties'
CHECK1 and CHECK3, and the two FileCheck controls). No case where 23.1.7 and the pin differ was found.

Controls (`test/mlir/controls-bytecode.edn`, 19): bytes (a file's written bytes against another file's), print, version
(7 and -1 refused, 0 written), FileCheck (a check prefix on the wrong input), text (a section's forms against another's, and
read-samples#7 at version 4 against itself: differs, at 5: same); `td`'s control (the table against a copy with one code
changed). Each fails as it must; each paired check passes.

## 7. Decisions

- **633-L1**: the core tier's text check takes the sections with no expected-* directive (6,620 of 9,343).
- **633-L2**: the read forms keep in their metadata what the print loses (§3); the writer and the normal form use it.
- **633-L3**: an unregistered op's properties written below version 5 are lost, as in MLIR (MLIRContext.cpp:903): by design.
- **633-L4**: LLVM's custom bytecode encodings (LLVMDialectBytecode.td) are not ported: the bytecode corpus has none; every
  attribute entry is checked (IRNumbering's numbering), refused with its mnemonic, classed (`:llvm-custom-encoding`).
- **633-L5**: text input's use-list orders are not modelled (§4).
- **633-L6**: the mlir-opt of the RUN lines is simulated for the bytecode options only; a pass is `unsupported:` and classed.

## 8. What is left

- LLVM's custom encodings (LLVMDialectBytecode.td through the same table reader: 51 core-tier rows), quant's.
- Native properties' bytecode encodings (`writeToMlirBytecode` of ODS's Property classes).
- The test dialect's DenseElementTypeInterface type, resources and custom location.
- The canonical prints of D's engine: VersionedProperties' custom printer, the complex dense element `(a,b)`.
- The passes of the RUN lines (`-test-bytecode-roundtrip`, `-test-verify-uselistorder`, `-canonicalize`, lazy loading's pipeline).
- Use-list orders of text input (633-L5).
