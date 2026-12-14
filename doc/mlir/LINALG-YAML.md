# Linalg's named structured ops from their YAML (MLS17 (a), ML2)

As built, queue 631 (MLIR burst 1), track B, 2026-12-08. doc/mlir/MLIR-SURVEY.md §2.5 and MLS17 give the why: Linalg's 81
named structured ops (`copy`, `matvec`, `conv_2d_nhwc_hwcf`, ...) are not written in ODS. The Python OpDSL
(`mlir/python/mlir/dialects/linalg/opdsl/`) wrote them as YAML, `mlir/include/mlir/Dialect/Linalg/IR/
LinalgNamedStructuredOps.yaml` (6,268 lines at the pin), and MLIR's build turns that into `LinalgNamedStructuredOps.yamlgen.td`
(included by `LinalgStructuredOps.td`, line 1220) and `LinalgNamedStructuredOps.yamlgen.cpp.inc` with
`mlir/tools/mlir-linalg-ods-gen/mlir-linalg-ods-yaml-gen.cpp` (1,280 lines). The tarball holds neither output, so neither
llvm-tblgen nor Arbace's TableGen can read `LinalgStructuredOps.td` without them. This is the port.

## Sources at the pin

All from `llvm-project-23.1.5.src.tar.xz` (`test/cpp/corpora.edn`'s `:llvmorg-23.1.5`, SHA-256 fb50b1ea...6a6e):

| Ported | From |
|---|---|
| `arbace/mlir/linalg_yaml.ae` (`arbace.mlir.linalg-yaml`) | `mlir/tools/mlir-linalg-ods-gen/mlir-linalg-ods-yaml-gen.cpp` (all of it: the structs, the mapping traits, `generateNamedGenericOpOds`, `generateNamedGenericOpDefns`, `main`); `llvm/lib/Support/FormatVariadic.cpp` (`splitLiteralAndReplacement`, `parseReplacementItem`); `llvm/lib/Support/YAMLTraits.cpp` and `llvm/include/llvm/Support/YAMLTraits.h` (`preflightKey`, `endMapping`, `beginSequence`, `matchEnumScalar`, `scalarString`, `processKeyWithDefault`'s `<none>`, `isNull`); `llvm/lib/Support/StringRef.cpp` (`getAsSignedInteger`, `getAutoSenseRadix`); `llvm/lib/Support/raw_ostream.cpp` (`operator<<(std::nullopt_t)`, "None"); `mlir/lib/AsmParser/AffineParser.cpp` (the affine map's grammar and its errors); `mlir/lib/IR/AffineExpr.cpp` (`simplifyAdd`, `simplifyMul`, `orderCommutativeArgs`); `mlir/lib/IR/AsmPrinter.cpp` (`printAffineMap`, `printAffineExprInternal`) |
| `arbace/mlir/yaml.ae` (`arbace.mlir.yaml`) | `llvm/lib/Support/YAMLParser.cpp` (`scanPlainScalar`, `scanFlowScalar`, `scanBlockScalar`, `findBlockScalarIndent`, `scanBlockScalarIndent`, `getChompedLineBreaks`, `ScalarNode::getPlainValue`, `getSingleQuotedValue`, `parseScalarValue`) |

The parts of `llvm/lib/Support` above are not in the shared extraction (`.tmp/mlir/src`): they were read from the tarball
(`tar -xJf ... llvm-project-23.1.5.src/llvm/lib/Support/{YAMLParser,YAMLTraits,FormatVariadic,StringRef}.cpp` and their
headers, plus `raw_ostream.h` and `Optional.cpp`) into the track's worktree's `.tmp/llvmsrc/`, read only.

No YAML reader existed in the repository (`grep -ril yaml arbace/ bin/` found only a `yaml2obj` name in
`arbace/asm/riscv64/lldcheck.ae`), so `arbace.mlir.yaml` is new, and minimal.

## The YAML subset

`arbace.mlir.yaml/read-stream` reads what LLVM's scanner reads, for the constructs the file uses, and refuses everything
else with its line, column and what it is (`YAML:L:C: outside the subset of LinalgNamedStructuredOps.yaml
(arbace.mlir.yaml): ...`), never guessing:

- documents: `---` with an optional tag (`--- !LinalgOpConfig`), the first one also implicit; comments (`#` at a line's
  start, or after a blank); an empty document is skipped (YAMLTraits' `setCurrentDocument`).
- block mappings with plain keys; block sequences, indented or, as a mapping's value, at the key's column (the file's
  `args:` / `  - ...`); a tag before a nested collection (`- !LinalgOperandDefConfig`), kept as `:tag` and ignored, as the
  tool's MappingTraits ignore tags.
- plain scalars over several lines, folded as `ScalarNode::getPlainValue` folds them at the pin (a break between two lines a
  space, each empty line a newline, the lines' blanks trimmed): the file's wrapped affine maps
  (`affine_map<()[s0, ..., s10] ->` / `(s2, s6)>`).
- single-quoted scalars on one line (`'2147483647 : i64'`, `''` a quote).
- literal block scalars `|`, `|-`, `|+` (the file's 81 `doc: |-`), by `scanBlockScalar`'s algorithm: the indentation of the
  first non-empty line, empty lines counted as breaks, a line at or below the enclosing collection's indentation ending it,
  chomping by `getChompedLineBreaks`.
- the empty flow collections `[]` (the file's `iterator_types: []`) and `{}`; empty values (YAMLTraits' EmptyHNode).
- refused: tabs, carriage returns, directives, `...`, anchors and aliases, `?` keys, double-quoted and folded (`>`)
  scalars, non-empty flow collections, compact mappings in sequence entries (`- key: value`), tagged scalars, a tag on an
  empty node, block scalars' indentation indicators (LLVM reads the digit as an absolute column, a quirk the port does not
  copy), a `key:` inside a plain scalar's continuation.

`arbace.mlir.linalg-yaml/read-configs` then maps the documents as the tool's `MappingTraits` say: each key required or
optional in the tool's order, the first error stopping the read with YAMLTraits' message (`missing required key 'name'`,
`unknown key 'x'`, `unknown enumerated scalar`, `not a mapping`, `not a sequence`, `unexpected scalar`, `invalid number`,
`could not parse as an affine map attribute`), `<none>` as an absent `std::optional`, a scalar `null`/`~` as an empty
sequence. Messages are printed as `YAML:LINE:COL: error: MESSAGE` (the tool's SourceMgr names the buffer `YAML`); the
source line and caret that SourceMgr adds are not printed.

## Affine maps

The tool parses every affine map of the YAML with `mlir::parseAttribute` (a failure is an error) and the C++ output prints
them back. The port parses `affine_map<(dims)[symbols] -> (results)>` with AffineParser's grammar for dims, symbols, integer
constants, `+`, `-`, `*`, unary `-` and parentheses, builds each expression with AffineExpr's construction-time
simplifications (`simplifyAdd`, `simplifyMul`, `orderCommutativeArgs`; their rules about `floordiv` never fire without one),
checks the multiply's operands as AffineParser does, and prints with AsmPrinter's rules. `floordiv`, `ceildiv`, `mod`,
`symbol(...)`, SSA ids and hexadecimal integers are refused (none is in the file). All 564 maps of the file (188 distinct)
print back equal to their YAML text; `d1 + d0`, `2 * d0`, `d0 + d0`, `(d0 + 1) + 2`, `d0 * 1` and `s * a` print as MLIR
prints them (`d0 + d1`, `d0 * 2`, `d0 * 2`, `d0 + 3`, `d0`, `d0 * s0`).

## Generation

`gen-ods` and `gen-defns` follow `generateNamedGenericOpOds` and `generateNamedGenericOpDefns` line for line. The 22 raw
string templates are copied verbatim (`raw-templates`, C++ name and line each) and `check-templates` holds them to the pinned
source, byte for byte, in order; `formatv` is FormatVariadic.cpp's parse (`{{` escapes, a `{` followed by another `{`
before its `}` literal, as in `structuredOpSymbolBindingsFormat` and the index attribute's `"{ {1} }"`). The plain format
strings (`"let {0} = 1;\n"`, `"DefaultValuedOptionalAttr<{0}, \"{1}\">:${2}"`, `"maps.back() = " "simplifyAffineMap(...)"`,
the error messages, ...) were reviewed one by one against the source (lines 406-1187; each of the 68 literals of the
generation's code is in the port, but `"unsupported function kind"`, unreachable).

Where the C++ tool asserts (a function attribute without `default_fn`, an index attribute without its map or defaults, or
with defaults of another length, a type variable missing on a tensor, a symbol position past the first map's symbols, a
scalar function with neither name), a release build would print `None` or read out of bounds: the port refuses with a
message instead. Errors of the generation print as `loc("CppClassName"): error: MESSAGE`, MLIR's default handler's form;
on an error the outputs named as files are removed and `-` keeps what was written, as `ToolOutputFile` does. Both outputs
to `-` share one stream, an op's ODS then its C++, as in the tool.

## The commands

`bin/repr-mlir ods linalg-yaml` (`bin/lib/repr-mlir/linalg-yaml.bash`, sourced by `bin/lib/repr-mlir/ods.bash`):

- `[-o FILE] [--impl FILE] [--yaml FILE]`: the `.td` (and the `.cpp.inc`); `arbace_tool -m arbace.mlir.linalg-yaml gen
  INPUT -o-ods-decl=F -o-impl=F` is the tool's own command line.
- `--check`: the templates against the source; the pinned YAML generated again into `.tmp/repr-mlir/linalg-yaml/`, both
  outputs' SHA-256 against `test/mlir/linalg-yamlgen.sha256` and the 81 ops against `test/mlir/linalg-yamlgen-ops.txt`
  (name and C++ class); the 7 negative controls of `test/mlir/controls-linalg-yaml.edn`, each the YAML edited by one field
  and judged by the same judge, each of which must fail and change what it says it changes (`.td`, `.cpp.inc`, or no
  output); then `--lit` once arbace.filecheck is there.
- `--record`: the two records, after a reviewed change.
- `--lit`: the generator's own lit test, `mlir/test/mlir-linalg-ods-gen/test-linalg-ods-yaml-gen.yaml` (5 ops, its `ODS`
  and `IMPL` CHECK lines), both RUN lines run with the port and judged by `$LINALG_YAML_FILECHECK` (default `bin/filecheck`,
  arbace.filecheck, queue 631's track A); its controls: the ODS output under the `IMPL` prefix, the C++ output under `ODS`,
  and the ODS output of the test edited by one default index, each of which must fail.
- `--oracle` (by hand only, never a verdict): llvm-tblgen reads `LinalgStructuredOps.td` with the generated `.td` on its
  include path, and `test/mlir/linalg_yaml_oracle.py` judges its records against the OpDSL's own definitions; its control:
  the first control's edited YAML must show differences.

Measured (the VM, aarch64, stage 0 of `q620`, 2026-12-08): `--check` 2.0 s wall, peak RSS 740 MB; the generation of both
outputs 0.5 s. The outputs: `.td` 262,379 bytes (SHA-256 `657c3e5b...3a57`), `.cpp.inc` 402,777 bytes (`b791246e...134f`).

## The evidence

No MLIR build exists (MLS18 (b)), so the C++ tool's own output is not available to compare with. What holds instead:

1. **llvm-tblgen reads it** (by hand, the VM's 23.1.7): `llvm-tblgen --dump-json -I mlir/include -I DIR
   mlir/include/mlir/Dialect/Linalg/IR/LinalgStructuredOps.td` with the generated `.td` in DIR exits 0 (without it:
   `could not find include file`), and its records hold exactly 81 `Op` defs located in the generated file.
2. **The records equal the OpDSL's definitions** (by hand, `test/mlir/linalg_yaml_oracle.py`, Python's own parser of
   `core_named_ops.py`, no YAML involved): for each of the 81 ops the C++ class (`dsl.py`'s rule or `op_class_name`), the
   mnemonic, the dialect and `cppNamespace` (`::mlir::linalg`), the arguments (`inputs`, `outputs`, then the 89 attributes in
   order, each `DefaultValuedOptionalAttr` with its base, `XFnAttr` or `RankedI64ElementsAttr` of the right rank, and its
   default), the three Linalg interfaces among the traits, `AttrSizedOperandSegments`, `hasCanonicalizer`, `hasFolder`,
   `hasCustomAssemblyFormat`, the results and the region, and the summary and description (the docstring as
   `inspect.getdoc` gives it, split as the generator splits it, which checks the block scalars): 0 differences, and 1 known:
   `FillOp`'s description, whose docstring upstream reworded after the YAML was last generated (the YAML, the build's input,
   keeps the old text; the port follows the YAML). The control (`copy`'s `default_fn` edited) shows the difference.
3. **The generator's own lit test passes** (by hand with the VM's FileCheck 23.1.7, `LINALG_YAML_FILECHECK=/usr/lib/llvm23/bin/
   FileCheck bin/repr-mlir ods linalg-yaml --lit`): both RUN lines, 41 `ODS` and 53 `IMPL` CHECK lines, including the
   exact `DefaultValuedOptionalAttr<RankedI64ElementsAttr<[2]>, "{ static_cast<int64_t>(1), static_cast<int64_t>(2) }">`,
   the builders' text, `getDpsInitsMutable`, the region builders' statements, the symbol bindings and the printed affine
   maps; its 3 controls fail. With arbace.filecheck (track A) this becomes the check's own verdict.
4. **The templates are the source's**, byte for byte (`check-templates`: 22 of 22), and the plain format strings were
   reviewed (above).

## 23.1.7 against the pin

None found. llvm-tblgen and FileCheck 23.1.7 were used only as oracles by hand: the tblgen read of the pin's `.td` files
gave no diagnostic, and FileCheck's verdicts on the lit test and its controls were the expected ones. The generator itself
and the LLVM Support code it relies on were ported from the pin's sources alone.

## Left

- The generated `.td` is the input B1's `arbace.mlir.ods` needs to read `LinalgStructuredOps.td` (the hook: B1's
  `bin/lib/repr-mlir/ods.bash` adds `linalg-yaml) . "$root/bin/lib/repr-mlir/linalg-yaml.bash" "$@" ;;` and puts
  `.tmp/repr-mlir/linalg-yaml/` (after `--check`, or `ods linalg-yaml -o DIR/mlir/Dialect/Linalg/IR/
  LinalgNamedStructuredOps.yamlgen.td`) on its include path).
- `--lit` becomes part of `--check`'s verdict when arbace.filecheck lands (it is skipped with a message until then).
- No gate step yet (the crop is scored apart until ML11): a light step would run `--check` (2 s, under 1 GiB).
- The `.cpp.inc` has no independent evidence beyond the lit test's `IMPL` lines: it is recorded by digest only.
