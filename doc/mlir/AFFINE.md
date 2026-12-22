# AffineExpr as MLIR builds it

As built by queue 633, track K's follow-up (2026-12-08). MLIR simplifies an affine expression when it constructs it, so
mlir-opt prints `affine_map<(d0) -> (d0 + 0)>` as `affine_map<(d0) -> (d0)>`. The reader keeps an expression as written
(`arbace/repr/mlir/affine.ae`). Three consumers need MLIR's value: the canonical print (ML7), the oracle's comparison of
our generic print with mlir-opt's (track G's judge), and `isStrided` (doc/mlir/PREDS.md, decision 633-K3). This is a port
of that simplification, the check that judges it by the tests' own verdicts, and its use in `isStrided`.

- `arbace/repr/mlir/affine_simplify.ae` (`arbace.repr.mlir.affine-simplify`): the port.
- `test/mlir/affine_check.ae` (`mlir.affine-check`): the check, on the tools' host.
- `test/mlir/affine-units.edn`: AffineExprTest.cpp's assertions and `isStrided`'s answers, as data.
- `test/mlir/controls-affine.edn`: the negative controls.
- `test/mlir/affine-results.edn`: the record (`bin/repr-mlir affine check --record`).
- `bin/lib/repr-mlir/affine.bash`, `bin/repr-mlir affine check [--record]`, `make mlir-affine-check`.

The sources are those of llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of `test/cpp/corpora.edn`'s
`:llvmorg-23.1.5`). Each function of the port cites its file and line.

## 1. The tree

An expression is MLIR's tree in the forms' vocabulary (doc/mlir/SPEC.md §4.6), less `-` and `neg`:

- a long is a constant, `dN` a dimension, `sN` a symbol;
- `(+ a b)`, `(* a b)`, `(floordiv a b)`, `(ceildiv a b)`, `(mod a b)` are the binary nodes.

MLIR has no subtraction node and no negation node: `a - b` is `a + b * -1` and `-a` is `a * -1`. MLIR uniques its
expressions, so its `==` is this tree's `=`.

`build` makes the tree from the reader's tree as AffineParser.cpp does while it parses: every node goes through its
constructor. `build-map` and `build-set` do the same for a map and an integer set. A set's constraint becomes `(>= e 0)`
or `(== e 0)`: `a >= b` is `a - b >= 0`, `a <= b` is `b - a >= 0`, `a == b` is `a - b == 0`, and a set with no
constraint is `0 == 0`. `AffineMap::get` and `IntegerSet::get` do not simplify.

## 2. What is ported

From `mlir/lib/IR/AffineExpr.cpp`:

- the constructors `operator+`, `operator*`, `floorDiv`, `ceilDiv` and `operator%`, with `simplifyAdd`, `simplifyMul`,
  `simplifyFloorDiv`, `simplifyCeilDiv` and `simplifyMod` (:349-645, :648-1086);
- the constant folding with its overflow checks (llvm/include/llvm/Support/MathExtras.h's `divideFloorSigned`,
  `divideCeilSigned`, `mod`, `AddOverflow`, `MulOverflow`): an overflow keeps the node, as MLIR does;
- the canonical operand order: a constant on the right, a symbolic operand on the right of a dimensional one;
- `getLargestKnownDivisor`, `isSymbolicOrConstant`, `isPureAffine`;
- `simplifyAffineExpr` (:1607): the semi-affine pass `simplifySemiAffine` (:735-787, with `symbolicDivide`,
  `canSimplifyDivisionBySymbol`, the mod-of-mod rule), the flattener `SimpleAffineExprFlattener`
  (include/mlir/IR/AffineExprVisitor.h; :1322-1585, its local divisions and semi-affine locals), and the expression back
  from the flat form (`getAffineExprFromFlatForm`, :1101; `getSemiAffineExprFromFlatForm`, :1148).

From `mlir/lib/IR/AffineMap.cpp`: `isIdentity` (:343) and `simplifyAffineMap` (:770).

From `mlir/lib/IR/AsmPrinter.cpp`: the print of an expression (weak and strong binding, `-x` for a product by -1,
`a - b` for `a + b * -1`, `a - b * c` for a product by a constant below -1, `a - c` for a negative constant), of a map
and of an integer set (`e >= 0`, `e == 0`). `attr-text` gives a reader form's text as mlir-opt prints it.

From `mlir/lib/IR/BuiltinAttributeInterfaces.cpp`: `getStridesAndOffset` of an affine layout and `extractStrides`
(:86-222), with `makeCanonicalStridedLayoutExpr` (`mlir/lib/IR/BuiltinTypes.cpp:943`). A dynamic size or stride is
`ShapedType::kDynamic`, Long/MIN_VALUE.

Not ported: `simplifyIntegerSet` (`mlir/lib/Dialect/Affine/Analysis/Utils.cpp`) rests on the Presburger library, and only
passes call it; mlir-opt prints a set as constructed.

## 3. The check

`bin/repr-mlir affine check` judges the port by the tests' own verdicts. It needs the pinned `mlir/test`. It takes about
9 s and stays under 1 GiB.

**Pairs.** The parse-and-print files are those of kind `parse-print` in `test/mlir/corpus-files.tsv`: their RUN lines
print what mlir-opt parsed, and no pass runs. In each, a definition `#NAME = affine_map<...>` or `affine_set<...>` pairs
with the latest CHECK line before it in its paragraph (lines between blank lines or `// -----`) that checks an affine
value (`= affine_map<` or `= affine_set<`). A definition with none pairs with the first alias CHECK line after it in its
`// -----` section that no definition took, when no other definition lies between (Dialect/Affine/ops.mlir checks some
definitions after them). The definition is read by the reader, built, and printed as mlir-opt prints an alias
(`#map = ...`, `#set = ...`). arbace.filecheck matches that line against the CHECK line alone, with
`--match-full-lines`.

| files | definitions | pass | fail | unpaired |
|---|---:|---:|---:|---:|
| IR/affine-map.mlir | 77 | 73 | 0 | 4 |
| IR/affine-set.mlir | 18 | 18 | 0 | 0 |
| IR/parser.mlir | 18 | 12 | 0 | 6 |
| the 6 other files with definitions | 13 | 3 | 0 | 10 |
| all | 126 | 106 | 0 | 20 |

The 20 unpaired definitions have no CHECK line that checks their print: IR/affine-map.mlir's `#map0`, `#map1` and
`#map60` are identity maps the file does not check, `#map48` has only a CHECK-NOT, and the rest are in tests of other
things (locations, Linalg, SparseTensor, Dialect/Affine/ops.mlir's `#set` of line 241). 56 affine CHECK lines pair with no
definition: 17 check an alias mlir-opt makes for a map written inline in an op, and 39 check an attribute's inline map
(`bytecode.binop_add = affine_map<...>`, the bytecode tests).

**The print's round trip.** Every definition of every corpus file (1,696): our print, read again and built, is the same
value for 1,693. For 3 the value differs but the print is the same: MLIR's printer drops the parentheses of a sum whose
right operand is a sum (`d0 + (d1 + 5)` prints as `d0 + d1 + 5`, which parses as `(d0 + d1) + 5`). This is MLIR's own
behaviour. 103 of the 1,696 print otherwise than as read.

**Units.** `test/mlir/affine-units.edn` holds 30 assertions of `mlir/unittests/IR/AffineExprTest.cpp` (constant folding
and its overflows, the commutative order, the division rules, the regressions) and 7 answers of `isStrided` on layouts
that need the simplification. All 37 pass.

**Strides.** `test/Dialect/Affine/memref-stride-calculation.mlir` runs `-test-memref-stride-calculation`
(`mlir/test/lib/Analysis/TestMemRefStrideCalculation.cpp`). For each `memref.alloc`, the check prints the pass's line
(`MemRefType offset: O strides: S, ...`, or `MemRefType T cannot be converted to strided form`) and matches it against
the CHECK line after it. All 34 pass.

**The core count (633-K3).** Before this port, `isStrided` refused a layout with one result that has a floordiv, ceildiv
or mod. Of the core tier's 9,343 sections, 2 have such a memref type (Dialect/Affine/memref-stride-calculation.mlir#0 and
Dialect/MemRef/normalize-memrefs.mlir#0), with 5 distinct layouts. `isStrided` is false for all 5. The memref types are
found in each section's text and read alone, after the section's alias definitions, with aliases resolved. 6 types do
not read, each in a diagnostics section whose expected-error is the reader's own error: IR/invalid-builtin-types.mlir#7
and #9 (an undefined alias), and, since E1f's builtin checks (arbace.repr.mlir.builtin-checked), #10 and #11 (the memory
space list), #12 and Dialect/MemRef/invalid.mlir#116 (the layout's rank). No such section names an op whose ODS constraints call `isStrided` (`AnyStridedMemRef` and its kin). So no
verdict of the predicate table changes: `bin/repr-mlir preds cases`, `preds test` and `preds check` are the records',
byte for byte.

## 4. The controls

`test/mlir/controls-affine.edn` holds the controls as data. Each is judged by the family's own judge, and every
judgment it makes must fail. A control that passes fails the check.

| control | what it judges | judgments |
|---|---|---:|
| `cross` | each paired definition's print against the CHECK line of the next whose print differs | 106 |
| `written` | each paired definition's print unsimplified (the forms as read) against its own CHECK line, where the two differ | 70 |
| `map65-as-written`, `set7-as-written`, `map3k-unfolded` | a line of the control's own against a definition's CHECK line | 3 |
| `units` | each unit's result against the next unit's differing expectation | 37 |
| `strides-cross` | each stride line against the next case's differing CHECK line | 34 |
| `strides-unsimplified` | the strides without `simplifyAffineExpr`, where they differ, against their CHECK line | 2 |

The `written` control is the proof that the CHECK lines show MLIR's simplification: on 70 of the 106 pairs the print of
the forms as read fails its CHECK line.

## 5. `isStrided`

`arbace.mlir.preds/is-strided` builds the layout's map, simplifies its result and extracts the strides with this port
(decision 633-K3, settled by option (a)). A layout the reader kept as an alias use (`memref<8xf32, #m>`) is refused, an
evaluation refusal: whether the alias names a layout or a memory space is the definition's, and the value lacks it.

## 6. Decisions

- **633-K5, the forms keep the expression as written** (open, for the user and track E2). See §7.
- **633-K6, the release build's answer where an assertion guards.** `getSemiAffineExprFromFlatForm` asserts that no
  index is added twice. A build without assertions, as mlir-opt ships, pushes the index again and keeps the first value
  in its DenseMap. The port does the same. No input of the check is known to reach it; this is not instrumented.
- **633-K7, the reader checks the written tree, MLIR the built one** (for track E2). AffineParser checks a product's and
  a division's operands after their constructors ran, so `(d0 - d0) * d1` is affine to MLIR (the left operand folds to
  0). `affine.ae` checks the written operands and rejects it.

## 7. Should the forms store MLIR's value?

The options:

- **(a) The forms store the built tree, and `:full` keeps the written text.** The forms' heads lose `-` and `neg`. The
  `.ae` text of 103 of the corpus's 1,696 definitions changes, and the reader's records (`read-results.edn` and the
  round trip) are recorded again. The generic print becomes mlir-opt's, so track G's judge compares directly, and ML7's
  canonical print needs nothing more. `:full` prints the written text back byte for byte, as today.
- **(b) The forms keep the written tree; each consumer calls `build`.** Nothing is recorded again. Every consumer must
  remember to build, and two forms with the same MLIR value are not `=`.
- **(c) Both: the written tree in the forms and the built tree beside it** (a layer, like `:full`'s). The records change
  by the layer's line. Every consumer can choose, at the cost of two trees to keep in step.

Recommended: (a). MLIR's value is what every consumer wants, the reader is then exact (decision 633-K7 goes away, since
the reader would check the built operands as AffineParser does), and `:full` already keeps what was written.
