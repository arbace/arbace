# MLS7: ODS's predicates as Arbace predicates

As built by queue 633, track K (2026-12-08). The verifier (ML6) needs the C++ predicates of ODS's constraints as Arbace
predicates. doc/mlir/MLIR-SURVEY.md's MLS7, decided (a) by the user: a reviewed table maps each C++ predicate the core tier
uses to an Arbace predicate, and an unmapped predicate is a classed refusal. This is that table, its translator, its hand
entries, its tests and its controls. The verifier itself (`verifyInvariantsImpl`'s order and messages) is ML6's.

- `arbace/mlir/preds.ae` (`arbace.mlir.preds`): the census, the translator, the vocabulary, the interpreter, the table's
  generation, the cases and the verbs.
- `mlir/preds.edn`: the table, generated (`bin/repr-mlir preds gen`), checked by regeneration byte for byte (`preds check`).
- `mlir/preds-hand.edn`: the reviewed hand table, an input of the generation.
- `test/mlir/preds-values.mlir`: the hand palette of values (generic syntax, read by the reader).
- `test/mlir/preds-cases.edn`: each mapped leaf's positive and negative value (`preds cases [--record]`).
- `test/mlir/preds-results.edn`: their verdicts (`preds test [--record]`).
- `test/mlir/controls-preds.edn`: the table's and the cases' negative controls.
- `bin/lib/repr-mlir/preds.bash`, `make mlir-preds-gen`, `mlir-preds-check`, `mlir-preds-cases`, `mlir-preds-test`.

## 1. The count

Since queue 633's M3 the table also maps six more dialects' predicates, nvvm, test, transform, gpu, xevm and rocdl (§8).
The counts of §1-§5 are the core tier's, as track K built it.

The core tier is the 16 dialects of MLS3: builtin, func, arith, math, cf, scf, memref, tensor, vector, affine, linalg, index,
complex, ub, bufferization and llvm. mlir/ods.edn gives them 690 ops and 153 attribute and type definitions. Their
verifier tests 2,887 uses of a predicate:

| role | uses | distinct constraints |
|---|---:|---:|
| operand | 1,238 | 99 |
| result | 612 | 67 |
| attribute | 774 | 120 |
| property | 7 | 3 |
| region | 118 | 4 |
| successor | 13 | 2 (no predicate: `AnySuccessor`) |
| attribute or type parameter | 1 | 1 |
| op trait (`PredOpTrait`, `TypesMatchWith`, `AllTypesMatch`, ...) | 124 | 90 |

There are 239 distinct constraints and 90 distinct traits. Their predicate trees have 264 distinct leaves: CPred bodies
after SubstLeaves' substitution, written as `Pred::getCondition` writes them. One text, arith.constant's `AllTypesMatch`,
names an attribute in one op and an operand in another. Keyed by text and free variables, that makes 265 leaves. There are
also 3 Concat wrappers: ShapedType's element-type lambda and two ArrayAttr `all_of` lambdas.

**The composition is complete.** Every predicate of mlir/ods.edn is a tree of only `:cpred`, `:and`, `:or`, `:not`,
`:subst` and `:concat` nodes (11,991, 3,366, 2,409, 299, 1,267 and 632 of them). There is no unexpanded reference. In each
of the 2,874 core uses that have a predicate, every leaf after substitution occurs verbatim in the use's `:condition`
(631-B3's getCondition). The table is keyed on the tree's leaves, not on `:condition`'s text, because the text loses the
And/Or/Not structure. `use-expr` composes a whole predicate from the leaves in getCondition's order: SubstLeaves applied
innermost first, Concat's prefix and suffix around its child.

**The shapes** (`leaf-shape`, from the parsed C++):

| shape | leaves | translator | hand |
|---|---:|---:|---:|
| `:isa`: a class test | 117 | 117 | |
| `:types-match`: an op's values' types compared | 66 | 66 | |
| `:method-test`: a method of the value's class (`isSignlessInteger(32)`, `hasStaticShape()`) | 31 | 31 | |
| `:op-level`: another test of the op (`$_op.getNumOperands()`, the op's methods) | 20 | 14 | 6 |
| `:compare`: a property compared with a constant | 15 | 15 | |
| `:function`: a free function (`isCompatibleOuterType`, `hasNItems`) | 9 | 9 | |
| `:lambda` | 2 | 1 | 1 |
| `:unparsed`: statements in a lambda, a comment | 3 | | 3 |
| `:logical`, `:true` | 2 | 2 | |

## 2. The translator

The translator has two parts:

- **The parser** (`lex-cpp`, `parse-cpp`) reads the C++ subset ODS predicates are written in. That covers qualified names
  with template arguments, calls, method calls, indexing, `! - ~`, the binary operators by C++ precedence, `?:`, braced
  lists, `T<..>{}` initializers, and lambdas whose body is one `return`. A comment, a statement, `&`, `*`, `->` or a data
  member is a refusal (`:parse`). Since M3 (§8) `*X` of an optional, `auto NAME = E;` before a lambda's return and a lambda
  parameter written `const T&` are taken.
- **The compiler** (`compile-node`) is typed. It follows each node's static C++ type: a class, `bool`, `int64_t`,
  `llvm::APInt`, `ArrayRef<...>`, `mlir::TypeRange`, `ods` for an op's `$name`, and so on. It emits a form over a closed
  vocabulary (`vocab`), which `eval-expr` interprets. There is no `eval`.

The compiler's main cases:

- `cast<T>(x)` and `dyn_cast<T>(x)` change only the static type.
- `isa<A, B>(x)` becomes a class test (`class-test`), which takes one of these forms:
  - A builtin class or interface: `(cpp-isa? x "mlir::VectorType")`, by `builtin-classes`.
    - Each derived class's `classof` is ported and cited. Examples are TensorType, BaseMemRefType, Fixed and Scalable
      VectorType, BoolAttr, FlatSymbolRefAttr, DenseInt/FPElementsAttr and the DenseArray classes.
    - Each builtin interface lists its builtin implementers. `check-builtin-interfaces` checks those lists against
      mlir/ods.edn's builtin definitions at every generation.
  - An interface with dialect implementers: `(or (cpp-isa? ...) (dialect-type? x "emitc" "array") ...)`. This covers
    every definition that declares the interface or one derived from it. External models, which mlir/ods.edn does not
    see, are a reviewed table (`external-models`): bufferization's `TensorLikeType` and `BufferLikeType` on the builtin
    tensors and memrefs. LLVM's `PointerElementTypeInterface` has none: its only model at the pin is the test dialect's.
    An interface that nothing implements, and that is not in the reviewed table, is refused (`:unknown-class`).
  - A dialect's attribute or type, by dialect and mnemonic: `(dialect-attr? x "llvm" "linkage")`, and the llvm dialect's
    C++-only types (`LLVMVoidType` and the rest, `llvm-cpp-types`).
  - An enum attribute that EnumsGen specializes. Its `classof` is the base predicate (EnumsGen.cpp:618): `(int-enum-attr? x
    64 [0 1 2])` or `(bit-enum-attr? x 32 3)`. The width comes from the enum's underlying type, which EnumAttr.td:213 makes
    `uint<width>_t` and no core definition overrides. An enum's class is tried before a dialect's definition in a nested
    namespace: `::mlir::LLVM::comdat::ComdatAttr` is the Comdat enum's (an IntegerAttr, `(int-enum-attr? x 64 [0 1 2 3
    4])`), not the dialect's `::mlir::LLVM::ComdatAttr` (`#llvm<comdat any>`). Until K2 the translator took the second, and
    llvm.comdat_selector's `comdat` failed on every valid op (K2's false positives, `bin/repr-mlir verify-ods`).
- `x.m(args)` is looked up in `method-table` by static class, then by its bases (`class-supers`). Its 67 entries are
  methods of Type, IntegerType, FloatType, ShapedType, VectorType, FunctionType, MemRefType, the typed attributes,
  IntegerAttr, APInt, TypeAttr, ArrayAttr, DenseArrayAttr, StringAttr and Operation.
- `hasTrait<T>()` becomes the definitions that carry the native trait.
- Free functions come from `functions`: `getElementTypeOrSelf`, the LLVM compatibility tests, `llvm::hasNItems`,
  `llvm::is_sorted`, `typesMatchAfterBufferization`, `llvm::all_of` with its lambda, and `std::equal_to<>()`.
- Functions of internal linkage (`static` in a dialect's .cpp) are resolved by the leaf's dialect (`file-static-functions`).
  `getI1SameShape` has one definition in arith and math (ArithOps.cpp:194, MathOps.cpp:24) and another in llvm
  (LLVMDialect.cpp:84: a vector of i1 only for a compatible vector, else i1). Such a leaf carries `$_dialect` among its
  variables.
- An immediately called lambda becomes a `let`.
- An op's `$name` follows OpDefinitionsGen.cpp:820's populateSubstitutions:
  - An operand or result becomes `(ods-value op "name")`.
  - An attribute becomes `(ods-attr op "name")`, typed by its getter's return type. Only the identity conversion
    (`convertFromStorage` `$_self`) is taken; another is refused (`:op-attribute`). None in the core needs it.
  - An implicit `getName()` naming one of the leaf's own `$name`s is that value. The getter's name follows
    Operator.cpp:877 with StringExtras.cpp:111's camel case.
  - Any other implicit `this` call, an op's own method, is refused (`:op-method`).

**The values.** The predicates take the forms of doc/mlir/SPEC.md §3-§5:

- A type is its form, and an attribute its form; a type form in attribute position is a TypeAttr.
- An SSA value is represented by its type. The verifier knows nothing else of it, and `.getType()` on a value is the
  identity. A variadic group is a vector of types, and an absent optional operand is nil, its getter's null Value.
- An op is `op-view` of its generic form under its ODS entry. The operands and results are split by segments, as
  `operandSegmentSizes` or the one variadic group decides.
- A property's value is its interface value. For the core's two enum properties, EnumProp's convertFromAttribute
  (EnumAttr.td:586) turns the IntegerAttr that stores it into its zero-extended value.
- The values are canonical: aliases resolved, as MLIR uniques types and attributes. That resolution is the verifier's part.
- A helper given the wrong kind of value throws, as the C++ `cast` would assert. ODS guards every cast by an isa first.

**The dialects' attributes and types are structured since track F** (ML4, doc/mlir/ATTRS.md). The reader gives
`!llvm.ptr<1>` as `(dialect-type "llvm" "ptr" {:addressSpace 1})` and `#vector.punctuation<newline>` as `(dialect-attr
"vector" "punctuation" {:value "newline"})`: the dialect, the mnemonic, and the ODS parameters by keyword, an absent or
default one left out. `dialect-type` and `dialect-attr` give the [dialect mnemonic] pair, `dialect-params` the map. A
symbol whose syntax is not ported, or of an unregistered dialect, stays opaque (`(opaque-type "d" "m<...>")`); the
helpers read its data's text as before. The helpers that look inside:

- `llvm-ptr-get-address-space` reads `:addressSpace` (0 when absent, its default).
- `llvm-is-loadable-type` reads a struct's `:opaque` (an identified struct written `opaque`; a bare `{:name N}` is only a
  recursive reference inside its own body, an initialized struct) and a target extension's `:extTypeName`.
- `enum-attr-keyword` reads the one parameter's case string (a bit enum of one case too, `{:value ["fast"]}`).
- `llvm-val-and-bool-struct-type` builds `(dialect-type "llvm" "struct" {:body [T i1]})`, the reader's form of
  `!llvm.struct<(T, i1)>`.
- isCompatiblePtrType reads `!ptr.ptr`'s `:memorySpace`, an `#llvm.address_space`.
- `attr-type` of a dialect attribute is its AttributeSelfTypeParameter's written type (the form's fifth element), else
  NoneType, the parameter's default.

**`isStrided`.** MemRefType::isStrided means getStridesAndOffset succeeds (BuiltinTypes.cpp:867-886,
BuiltinAttributeInterfaces.cpp:161):

- The identity layout succeeds, and so does a strided layout.
- An affine map of several results fails, unless it is the identity.
- A map of one result succeeds when extractStrides does on it simplified by simplifyAffineExpr: it fails on a floordiv,
  ceildiv or mod left after the simplification.

Since the follow-up of 633-K3 the affine map's case is `arbace.repr.mlir.affine-simplify`'s port (doc/mlir/AFFINE.md);
before it, `is-strided` threw on a floordiv, ceildiv or mod. A layout the reader kept as an alias use is refused: whether
the alias names a layout or a memory space is its definition's, which the value lacks.

## 3. The hand table

`mlir/preds-hand.edn` maps the 9 leaves the translator refuses (10 until M3, which translates DenseArrayStrictlySorted's
`std::adjacent_find`, §8). Each entry quotes its C++ text with white space
normalized, gives its variables, its Arbace expression and its source at the pin. An op-method entry also names `:ops`,
the ops whose class defines the methods it calls; a use by another op is refused (`:op-method`).

- `vector.print`'s `!getStringLiteral() || (!getSource() && getPunctuation() == PrintPunctuation::NewLine)`. An absent
  `punctuation` is its default, NewLine.
- `vector.scalable.extract` and `vector.scalable.insert`'s `getPos() % get{Result,Source}VectorType().getNumElements() == 0`.
  I64Attr's getter returns its zero-extended value.
- `llvm.intr.vector.{insert,extract}`'s `get{Src,Dst,Res}VectorBitWidth() <= 131072` (three leaves). The bit width is
  `getVectorNumElements(v).getKnownMinValue() * the element's bit width`.
- (Until M3) DenseArrayStrictlySorted's `std::adjacent_find` lambda, which means no two adjacent elements are equal: since
  M3 the translator's (§8), for the i64 array and the test dialect's i16.
- `SourceVectorEvenElementCount` (vector.deinterleave), a lambda with a statement.
- `ResultIsDoubleSourceVectorType` and `ResultIsHalfSourceVectorType<"res1">`, which use VectorType::Builder in statement
  lambdas. They are ported with `vector-set-shape` (setShape drops the scalable flags) and `vector-set-dim` (setDim keeps
  them).

A hand entry that the translator also maps, or that no use meets, is an error of the generation: the hand table stays
minimal.

## 4. The table

`mlir/preds.edn` has four parts:

- `:counts`: the leaves, how they are mapped, the refusals by class, the shapes, the wrappers, and the coverage per role.
- `:wrappers`: each Concat wrapper's prefix, suffix and variables, its expression with `hole` for the child, and the
  variables bound at the hole.
- `:leaves`: each leaf's text, `:vars`, `:shape`, `:uses`, and `:by :translator` or `:by :hand` with its `:arbace`
  expression (a hand entry also has `:ops` and `:source`). A refused leaf has `:refused CLASS` and `:why` instead.
- `:pin` and `:tier`.

The refusal classes are `:parse`, `:unknown-class`, `:unknown-method`, `:unknown-function`, `:op-method`, `:op-attribute`,
`:unbound` and `:types`. None occurs in the core today.

**Coverage.** Of the core ops' operand, result and attribute uses, all 2,624 are fully mapped: every leaf and wrapper of
their predicate has an expression. So are all 2,887 uses of every role. 13 of them, the successors, have no predicate.

## 5. The tests

`bin/repr-mlir preds cases` finds, for each mapped leaf, a value that makes it true and one that makes it false. Each value
is a form the reader produces. The candidates come in this order:

1. The values of the read level's passing sections (test/mlir/read-results.edn's 181 `:pass` rows, the samples'
   included): their types, attributes, regions and ops.
2. The hand palette test/mlir/preds-values.mlir.
3. For an op's leaf, ops built from the palette's types and attributes. Each is built uniformly from one type, then with
   one value of another type, with variadic groups of 1 or 2 and optional groups present or absent. Its attributes are
   absent or taken from the palette, and its segment sizes are set when the op has them.

Each case's value is stored as the generic text the reader reads back to it (`value-text`, `text-value`). The 526 values
come from:

| origin | values |
|---|---:|
| the corpus | 247 |
| the samples | 45 |
| the palette | 55 |
| ops built from the palette | 179 |

`bin/repr-mlir preds test` judges every case on mlir/preds.edn's expression. Of the 265 leaves:

- 264 have a positive and 262 a negative, each giving its answer.
- The missing ones are reviewed:
  - `(true)` is a constant.
  - `isa<LLVM::PointerElementTypeInterface>` is constant false in the core.
  - `isa<Type>(cast<TypeAttr>(..).getValue())` is true wherever its cast holds.
  - `$_op.getNumOperands() > 1` has one user, linalg.softmax, which has two operands.

  These are `:constant`, or `:exempt` with `case-exemptions`' reason.

**The controls.**

- Every case is also judged swapped: each value for the other's answer. All 262 + 264 swapped judgments fail, as they
  must.
- test/mlir/controls-preds.edn adds controls on the table (`preds check`): a hand entry negated, or a hand entry dropped
  (its leaf refused), must make the regenerated table differ, and the unperturbed table must be the same.
- It also adds controls on the cases (`preds test`). Each of these must fail its leaf's cases:
  - a translated class test negated;
  - a translated op-level leaf negated (arith's getI1SameShape);
  - a hand entry negated (vector.interleave's);
  - `isa<MemRefType>`'s cases judged on `isa<VectorType>`'s expression;
  - `isSignlessInteger(64)`'s cases judged on `isSignlessInteger(32)`'s expression;
  - the cases' texts read with P9's SSA name scopes on (`case-texts-scoped`, queue 633 M7-fix2): an op case's text is the
    op alone, generic, its operands defined nowhere, so the read refuses it. The cases are read with the scopes off
    (`read-case-text`, `names/*broken*` bound to `*case-read-knobs*`, `names/knobs`), as format-test's and asm-test's
    harnesses read their fragments; a text that still does not read judges `:fail` in `preds test` and is no candidate in
    `preds cases`, without an exception.

  The unperturbed cases must pass.

**Costs** (arm64 host, nice 15, GOMEMLIMIT 2500MiB):

| verb | time | peak RSS |
|---|---:|---:|
| `gen` | 1.6 s | 0.77 GB |
| `check` with its controls | 4.5 s | 0.96 GB |
| `cases` (reads 181 sections) | 19 s | 1.0 GB |
| `test` | 1.4 s | 0.77 GB |

## 6. For ML6

To verify an op, take each use's predicate tree from mlir/ods.edn. Compose it with `use-expr` over `table-index` of
mlir/preds.edn: for a constraint, the environment is `use-env`'s, with `$_self` of the constraint kind's C++ type; for a
trait, `$_op` with the op's attributes. Evaluate it with `eval-expr`:

- `{'self value}` for a constraint, with each element of a variadic group in turn, as ODS does;
- `{'op (op-view form ods-op)}` for a trait.

A `:refused` result, or an evaluation that throws (`isStrided` of an alias layout), is the verifier's classed refusal, never a
verdict. The order of the checks and their messages are ML6's.

## 7. Decisions

- **633-K1, an SSA value is its type** (taken). The predicates see only types, attributes and the op's shape.
- **633-K2, dialect attributes and types** (settled when track F merged): the helpers read F's structured forms, and the
  opaque forms of the symbols F does not port (§2). The palette's values are MLIR's: ten of its LLVM attribute values, which
  the opaque reader let through, are respelled as MLIR reads them (`#llvm.di_expression<>`, not `<[]>`; the required
  parameters of `memory_effects`, `denormal_fpenv`, `function_entry_count`, `tbaa_tag`, `di_label`, `di_local_variable`
  and `di_global_variable`; `#llvm<comdat any>`, ComdatAttr's format `$comdat` with no `<`), and `!llvm.token`, no type
  of MLIR 23's LLVM dialect, is gone. The cases changed only in those values' texts.
- **633-K3, `isStrided` with floordiv, ceildiv or mod** (settled by option (a), the coordinator's follow-up): first it
  threw; now simplifyAffineExpr is ported (doc/mlir/AFFINE.md) and `is-strided` answers. The core tier has 2 sections
  with such a layout, and no op whose constraints call `isStrided` sees one, so no recorded verdict changed.
- **633-K4, enum property values** (taken). They come from their attribute as EnumProp converts it. The opaque custom form
  of EnumPropWithAttrForm (`#llvm.overflow<nsw>`) is not converted yet. Since M3 every property's interface value comes
  from its interface type (§8, `prop-interface-value`), the enums' as before.

## 8. Beyond the core tier (queue 633, M3)

At M2 the verifier's ODS half refused 144 of the diag check's sections because an op outside the core tier had a
predicate the table did not map (`:out-of-tier`, doc/mlir/VERIFY.md's `:ods-refused`): nvvm 49, test 37, transform 25,
gpu 16, xevm 12, rocdl 4, arm_sme 1 (by the first refusing op's dialect). M3 maps those six dialects' predicates:
`table-dialects` is the core tier and `m3-dialects` (`["gpu" "nvvm" "rocdl" "xevm" "transform" "test"]`), the census
(`core-uses`) runs over both, the table's `:tier` lists both, and arbace.mlir.verify-ods takes an op of any of them as in
the table.

**The count.** 628 leaves (265 the core's): 617 by the translator, 9 by hand, 2 refused. Every operand, result and
attribute use of the 22 dialects' ops is mapped (7,353 of 7,353 at e3bde2a86; 7,393 of 7,393 on mlir2-1208 53c87e7d9's
mlir/ods.edn, D5's transform test ops using leaves the table had). There are 9 wrappers, none refused. The first generation
with the six dialects and no other change gave 624 leaves, 78 refused (`:unknown-method` 37, `:unknown-class` 18,
`:unbound` 10, `:parse` 8, `:unknown-function` 5).

**The translator's additions**, each citing its C++ at the pin:

- A dialect attribute's or type's parameter accessor (`param-getter`): `get` and the parameter's name in camel case
  (mlir/lib/TableGen/AttrOrTypeDef.cpp:278, getAccessorName, as `getter-name`), tried after `method-table`, on the one
  definition of the static class. It compiles to `(dialect-param x "name")`, or `(dialect-param-or x "name" DEFAULT)` when
  the parameter's default is one the table reads (`""`, a boolean, an integer, an empty container; an optional parameter
  without one: null). An EnumParameter's value is its case's integer (`enum-param-value` over the enum's {STRING VALUE}),
  as the C++ enum compares. This maps NVVM's `FPRoundingModeAttr::getValue() == FPRoundingMode::RN` and the like,
  transform's `OperationType::getOperationName() == "linalg.copy"`, and `LLVMStructType::getBody()[0]`.
- A qualified enumerator, `NS::Enum::Symbol` (`enum-case`), is its case's integer: EnumProp's predicate (EnumAttr.td:581-584)
  and an EnumParameter's value compared with a case.
- `Attribute::hasPromiseOrImplementsInterface<I>()` (mlir/include/mlir/IR/Attributes.h:84): the class test of I, or a
  dialect attribute the dialect promises I for (`promised-interfaces`): gpu::TargetAttrInterface for `#nvvm.target`,
  `#rocdl.target`, `#xevm.target` and `#spirv.target_env` (NVVMDialect.cpp:6368, ROCDLDialect.cpp:67, XeVMDialect.cpp:427,
  SPIRVDialect.cpp:140). The test dialect's TestExternalAttrInterface and TestExternalTypeInterface (test.promised_interfaces'
  constraints) give constant false: mlir/ods.edn lists them with no implementer, no dialect promises them, and only a unit
  test attaches a model (mlir/unittests/IR/InterfaceAttachmentTest.cpp), none of mlir-opt's.
- The gpu dialect's C++ types (`gpu-cpp-types`, GPUDialect.cpp:313-378's keywords): `isa<AsyncTokenType>` and the rest by
  dialect and keyword, and `MMAMatrixType::getElementType` (GPUDialect.cpp:208, `gpu-mma-element-type`).
- A class named from namespace mlir (`canon-class`): `gpu::MMAMatrixType` is mlir::gpu::MMAMatrixType. An enum of the
  global namespace (the test dialect's SomeI32Enum) is found under `::C` and `C`.
- `mlir::isa`, `mlir::cast`, `mlir::dyn_cast` (mlir/include/mlir/Support/LLVM.h's using-declarations).
- Properties (Properties.td): `$_self.has_value()` of an optional, `*X` its value (`optional-value`, which throws on an empty
  one, as C++ asserts), `.empty()` and `.size()` of any ArrayRef, and ArrayProp's predicate: `::llvm::all_of($_self, `
  around _makeStorageWrapperPred's lambda (Properties.td:437, :494), the lambda compiled to a function (a wrapper may be a
  lambda when its hole is all_of's function).
- `auto NAME = E;` before a lambda's return, a `let` (xevm's DenseI32ArrayAttr predicates).
- `std::adjacent_find(std::begin(a), std::end(a)) == std::end(a)`, `no-adjacent-equal` (DenseArrayStrictlySorted,
  CommonAttrConstraints.td:863-872): the hand entry for the i64 array is gone, the table staying minimal.
- `TupleType::get($_ctxt, T)` (`tuple-type-get`), `llvm::equal(llvm::make_range(r.begin(), r.end()), types)`
  (RangedTypesMatchWith, `ranges-equal`), `TupleType::getTypes` and `getFlattenedTypes` (TypeUtilities.cpp:39, TupleOf and
  NestedTupleOf's wrappers).

**Refused** (2 leaves): test.fallthrough_br's successor constraints, `$_self == ($_op).getBlock()->getNextNode()` and a
`for` statement over the following blocks (TestOps.td's successor predicates). They need the op's block among its region's
blocks, which the ODS half's successor check does not have; IR/test-successor-verifier.mlir#2 and #3 stay refused.
arm_sme stays outside the tier: its one section's op (arm_sme.intr.read.horiz) brings 38 leaves, 15 of them refused (op
methods, VectorType::Builder chains, `cloneWith`), for one section.

**Property values** (`prop-interface-value`, used by the cases and by the ODS half's property check): an integer's
IntegerAttr sign- or zero-extended by the interface type's signedness (mlir/lib/IR/ODSSupport.cpp:22-83), a bool's
BoolAttr, a string's StringAttr; OptionalProp's ArrayAttr of none or one element (Properties.td:631-645), nil or the
element; ArrayProp's ArrayAttr, each element converted (Properties.td:464-480), or a DenseArrayAttr's elements; any other
interface type, an enum, EnumProp's zero-extended IntegerAttr (EnumAttr.td:586), or EnumPropWithAttrForm's attribute form
(EnumAttr.td:631-644: `#test<enum first>`'s case; the ODS half passes mlir/ods.edn's enums, the reader reads that form since
D5). An absent property is its default: OptionalProp's std::nullopt, an integer default value, an enum's flags 0 or its
default case (`pr/enum-case-value`); another default is a refusal. Until M3 the ODS
half zero-extended every property, so a negative `int64_t` property passed `$_self >= 0`.

**A helper's own errors.** typesMatchAfterBufferization emits verifyCompatibleBufferType's errors through the op
(BufferizableOpInterface.cpp:1085-1092, BufferizationDialect.cpp:42-60: "shapes do not match", "element types do not
match") before the trait's. `*emitted*`, bound by the ODS half while it evaluates a PredOpTrait, collects them; the
failure carries them as `:before`, and the verifier emits them first at the op (Bufferization/invalid.mlir#18-#23).

**The cases.** The tier's read corpus holds none of the six dialects' test files, so the palette has their values:
gpu's C++ types (mma_matrix of each element type its predicates test, named_barrier, the sparse handles), transform's and
the test dialect's types, `tuple<i32>`, and nvvm's, gpu's, transform's, xevm's and the test dialect's attributes, spelled as
mlir/test writes them. Three more leaves are exempt with their reasons (`case-exemptions`): `(!$_self)`, true only of a null
attribute; test.four_equals_five's constant-false AllMatch; and TypeArrayAttr's element test, true wherever its cast holds
(as the core's `isa<Type>(cast<TypeAttr>(..).getValue())`). Two are `:constant` false, the TestExternal interfaces above.

Recorded on `mlir2-M-verify` (the head under §8's changes, 2026-12-08; the pool of values is the core tier's read corpus,
102,436 values): 626 leaves, 617 with both values, 5 without a positive and 4 without a negative, all `:constant` or
`:exempt`; every leaf the record had before keeps its values. `preds test`: 621 positives and 622 negatives give their
answers, the 622 + 621 swapped judgments fail, and the five controls of test/mlir/controls-preds.edn fail (the hand-dropped
control's subject is vector.scalable.extract's hand entry since the adjacent_find entry left the hand table). `cases` took
419 s at 2.54 GiB peak (the pool, not the six dialects, makes the cost: 337 s, 2.54 GiB before the palette's additions),
`test` 11 s at 1.2 GiB.

Re-recorded on mlir2-1208 53c87e7d9 merged (the pool 102,773 values; 307 s, 2.53 GiB): the same 626 leaves and values, two
positives now taken from sections the merged reader reads first (IR/properties.mlir#0, IR/enum-attr-roundtrip.mlir#0, the
same texts); `preds test` unchanged.

Since D5 (633-D8) test/mlir/read-results.edn also holds the core-conversion corpus's rows (Conversion/'s files, not in
corpus-tier.tsv); the pool stays the tier's files and the samples (`corpus-sections` leaves a file the tier does not list
out, and still fails on a tier file's section without a window).

## 9. Five dialects more (queue 633, M4)

`m4-dialects` adds arm_sme, arm_neon, shard, acc and omp to the table (`table-dialects` the core tier, M3's and M4's). Each
dialect measured by `preds gen` in turn (leaves / by the translator / refused, the hand entries apart), from M3's 628 / 617 / 0
(the successor predicates by hand, below):

| Added | Leaves | By the translator | Refused |
|---|---|---|---|
| arm_sme | 663 (+35) | 637 (+20) | 15 |
| arm_neon | 676 (+13) | 644 (+7) | 21 (+6) |
| shard | 683 (+7) | 651 (+7) | 21 |
| acc | 698 (+15) | 664 (+13) | 23 (+2) |
| omp | 728 (+30) | 693 (+29) | 24 (+1) |

**External models.** acc's two and omp's one refusals were `isa<I>` of an interface no ODS definition implements, attached
in C++ (`external-models`): omp::PointerLikeType to MemRefType and LLVMPointerType (OpenMPDialect.cpp:324-326),
acc::PointerLikeType to MemRefType, UnrankedMemRefType, LLVMPointerType and acc::PrivateType (OpenACC.cpp:502-508),
acc::MappableType to none (no model attached at the pin in mlir-opt's dialects: false). A model's class of a dialect
(acc::PrivateType) is tested as class-test tests it. 696 by the translator, 21 refused.

**By hand** (arm_neon's 6 entries; 17 hand leaves before arm_sme's below): ArmNeon.td's Sdot2dOp traits (the four getA/getB
shape constraints, `:ops ["arm_neon.2d.sdot"]`), SMullOp's `TypesMatchWith` through `VectorType::scaleElementBitwidth(2)`
(BuiltinTypes.cpp: an integer element of twice the width; the op's operands are integer vectors) and SdotOp's
`VectorType::get({b[0]/4}, i32)`. Two successor predicates of TestOps.td, `$_self == ($_op).getBlock()->getNextNode()` and
the `for` over the blocks after the op's, over two new vocabulary functions, `op-block-next-node` and `op-blocks-after`, of
an op view whose `:blocks-after` the ODS half fills from the section's forms (none: the use is refused, never judged false).

**arm_sme's 15**, refused at first (`:op-method` 7, `:unknown-method` 5, `:parse` 3), are mapped: `VectorType::allDimsScalable`
joins the method table (`all-dims-scalable`, BuiltinTypes.td:1550-1555: a 0-d vector fixed, else no fixed dimension; the
leaf `IsVectorTypeWithAllDimsScalablePred`'s, CommonTypeConstraints.td:55-57, 28 uses), and 14 entries by hand over the
vocabulary and `drop-front` (ArrayRef::drop_front, VectorType::Builder's dropDim(0)), each comparing the built type's
shape, scalable dims and element type with the operand's: the masks' `cloneWith({}, IntegerType::get($_ctxt, 1))`
(ArmSMEOps.td:146-150; BuiltinTypes.cpp:374-378), the tile slices' `VectorType::Builder(..).dropDim(0)` with and without
`setElementType(i1)` (:152-159, :648-654; BuiltinTypes.h:287-330), insert_tile_slice's `VectorType::get(shape.drop_front(),
elt, {true})` (:599-607), the outer product's result-tile lambda (:694-702), the optional operands' presence
(`bool(getLhsMask()) == bool(getRhsMask())`, tile_load's padding and mask) and the widening ops' `getTileType()` element
widths (:798-802, :820-826; `:ops` the 14 ops). The table: 728 leaves, 697 by the translator, 31 by hand, none refused; the
operand, result and attribute uses of the 27 dialects 8,720 of 8,720 mapped.

**The cases.** The tier's read corpus holds no section of the five dialects' attributes' or acc's types, so the palette
(test/mlir/preds-values.mlir) gains a section `"preds.m4"()` with them, spelled as mlir/test writes them, and a section
`"preds.m4_ops"()` of three arm_sme ops in generic form for the hand leaves `op-candidates` does not reach (its cap of 20,000
spends on the attributes' combinations before the one-off types, and it writes a group of optional operands all present or
all absent): an outer product whose result is a tile (the result-tile constraint's positive), one with `lhsMask` and no
`rhsMask` and a tile_load with padding and no mask (the presence leaves' negatives). Four leaves more are reviewed exemptions
(`case-exemptions`): the two successor leaves (a block is not a value of the pool) and acc's GPUParallelDimAttr and
GPUParallelDimsAttr, which the reader reads as opaque attributes. Recorded on `mlir2-M-verify` at the merge of mlir2-1208
c80d119b1 (pool 102,533 values; 265 s, 2.53 GiB): 728 leaves, 714 with both values, 10 without a positive, 6 without a
negative, each `:constant` or `:exempt`. `preds test`: 718 positives and 722 negatives as they must, the 722 + 718 swapped
judgments failing, the five negated and swapped controls failing and `cases-positive` passing, as they must. The peak is
the guard's `GOMEMLIMIT` (2,500 MiB) more than the pool's need, under the coordinator's 3 GiB: the pool did not need
sharding.


## 10. Tier 2's dialects (queue 633, M7 item 5)

`m7-dialects` adds tier 2's eighteen dialects to the table, the ones whose sections the ODS half refused out of tier (VERIFY.md,
"Tier 2, M7": 1,203 refused expects sections, by the first refusing op's dialect spirv 411, tosa 217, amdgpu 110, emitc 98,
xegpu 94, sparse_tensor 58, quant 35, nvgpu 32, smt 27, irdl 26, shape 25, pdl 25, x86 17, wasmssa 9, arm_sve 8, ptr 6,
pdl_interp 3, async 2), most refused rows first, by M3's and M4's method: `preds gen` measured and each refusal read in the
C++ at the pin. From M4's 728 leaves (697 by the translator, 31 by hand, none refused) to 1,408 leaves: 1,318 by the
translator, 33 by hand, 57 refused; the operand, result and attribute uses of the 45 dialects 12,065 of 12,084 mapped.

**The translator's vocabulary** (each function citing its C++):

- SPIR-V's types, opaque in the reader (`(opaque-type "spirv" BODY)`), by `arbace.mlir.spirv-types`' parse: the C++ classes
  of SPIRVTypes.h by their keywords (`spirv-cpp-types`), the attributes of SPIRVAttributes.h (`spirv-cpp-attrs`); the three
  of them that are ShapedType (TensorArmType, MatrixType, CooperativeMatrixType: SPIRVTypes.h:410-413, :451-453, :507-509)
  in `shaped-parts` and `class-supers`, a matrix's shape [rows, columns] and its element type the column vector's;
  an unqualified class in a dialect's leaf resolved in the dialect's namespace first, as the generated verifier's lookup is
  (`canon-class`: SPIR-V's `cast<PointerType>`).
- SPIR-V's file-static functions (SPIRVOpDefinition.cpp:24-60): isNestedInFunctionOpInterface, isNestedInGraphARMOpInterface,
  isDirectInModuleLikeOp over the op's parents (`Operation::getParentOp`: the op view's `:parents`, which verify-ods fills
  from the section's forms, the implicit builtin.module last when the section is not one; none known, the use is refused),
  and getMatchingBoolType. Three SPIR-V leaves by hand: SPIRV_ExecutionScopeAttrIs's two (SPIRVNonUniformOps.td:17-24) and
  SPIRV_ImageOperandIsPresent's bitEnumContainsAny (SPIRVImageOps.td:59-62).
- `getElementTypeOrSelf`'s Attribute overload (TypeUtilities.cpp:32-36), chosen by its argument's static type (spirv.Tosa's
  AllElementTypesMatch over attributes); `VectorType::get` of a value or a braced shape, `IntegerType::get`,
  `BFloat16Type::get`, `VectorType(VectorType::Builder(v).setDim(i, n))` (arm_sve's svbool conversions), a dialect type's
  default builder `X::get(params)` when its assembly format is declarative (the reader's form structured: emitc's ptr and
  lvalue, ptr's ptr_metadata; pdl.range's is custom and opaque in the reader, refused), `llvm::equal` of two ranges,
  `llvm::hasNItemsOrMore`, `Type::getTypeID`, `ShapedType::clone` and `getElementTypeBitWidth`; the ODS dialect types with
  ShapedTypeInterface shaped (`shaped-parts`, `class-supers`, and the runtime `cpp-isa?` of ShapedType by `:dialect-tests`, which
  getElementTypeOrSelf uses): x86's AMXTileType (X86.td:701), XeGPU's TensorDescType and MemDescType (XeGPUTypes.td:53-54,
  :187), EmitC's ArrayType (EmitCTypes.td:39, opaque in the reader, its body by `arbace.mlir.emitc-types/array-parts`).
- A correction of the translation since M3: a DenseArrayAttr's `size()` compiled to `(count self)`, the form's length (3 for
  every `(array T [...])`), so `DenseArrayCount<3>` held of any array and `DenseArrayCount<N>` of none for another N. It is
  `(count (dense-array-as-array-ref self))` now (BuiltinAttributes.td's DenseArrayAttr::size). The core's two such leaves
  (sizes 0 and 3) change their expression; no core verdict moves (the core's arrays where the size 3 is required have three
  elements). Tier 2's measure found it: 45 valid Tosa sections (`kernel`, `pad`, `dilation`, `out_pad`) failed on it.
- The dialects' free functions: `sparse_tensor::getSparseTensorEncoding` and `isSlice` (SparseTensorDialect.cpp:1056-1062,
  :419), `XeGPUDialect::isSharedMemory` (XeGPUDialect.cpp:184-195, with GPUDialect.cpp:239-245), `pdl::PDLType`'s classof
  (PDLTypes.td:23-24), smt's isAnySMTValueType and kin, EmitC's isSupportedEmitCType and kin (`arbace.mlir.emitc-types`,
  shared with 633-M28's C++ verifiers), tosa's isa_tosa_shape_type and verifyBlockScaledTensorType's no-block-scaled case,
  arm_sve's and pdl_interp's file-static getI1SameShape (ArmSVEDialect.cpp:27-33) and getGetValueTypeOpValueType
  (PDLInterp.cpp:238-242).
- arm_neon's SdotOp leaf, by hand since M4, is the translator's now (its VectorType::get of a braced shape): the hand entry
  removed, as `build-table` requires. Its negative case moves from `(i1, i1, i1) -> i1` to a vector typing: the translated
  expression reads `$b`'s shape, which an i1 does not have (ODS checks the operand's constraint first).

**Left refused, 57 leaves and 4 wrappers** (owed, item 5's rest): spirv.Tosa's 55 (53 of its ops' leaves: the op's
attribute and result getters, `getMaxVal()`, `getOutputUnsigned()`, `getPad().getValues<APInt>()[0]`, a method of the op
class or an indexed data member; and its two DenseElementsAttr constraints' `getValues<APInt>()` loops), spirv.ARM.Graph's
function_type `isa<GraphType>` (the reader reads it as a builtin function type: no GraphType form) and pdl_interp.extract's
`pdl::RangeType::get` (pdl.range is custom and opaque in the reader). The wrappers: three Concat wrappers over an op's value
(`[](::mlir::Type elementType) { ... }(cast<ShapedType>($res.getType()).getElementType())`, `$input`, `$result`; arm_sve's
four svbool and whilelt intrinsics, quant's dcast, qcast and scast) refused `:unbound`, since `translate-wrapper` compiles a
wrapper without the op's context (its leaves were never in the table before: all of them tier 2's), and SPIR-V's StructType
`getElementTypes()` wrapper (`:unknown-method`). In verify-ods' check this leaves one refusal on the tier's corpus: the
arm_sve intrinsics of Target/LLVMIR/arm-sve.mlir#0, `B/clean-with-refusals` by `:unbound` (it was `:out-of-tier`).

**The cases.** The tier's read corpus holds none of these dialects' sections, so `preds cases` takes their values from tier
2's own sections: `test/mlir/preds-tier2.tsv`, the windows of E1k's tier-2 list under `Dialect/<D>/` for the eighteen
dialects (4,103 sections, each row its dialect). The leaves with an owner of the earlier dialects (or none) are searched as
before, on the tier's pool and their earlier owners alone (`find-cases-tiers`' first pass: their cases are the record's,
byte for byte, but SdotOp's negative); the leaves of tier 2's dialects alone, grouped by their owners' dialects, each group
on the palette and its dialects' sections, read with their alias definitions resolved (tier 2's types and attributes are
mostly alias uses: `!barrierType`, `#CSR`; verify-ods' section-aliases and resolve-aliases), a section whose read throws
giving none (one of SMT's, in the reader's print). Its op search takes the owner's own types in the pool first, then the
palette's section `"preds.m7"`, uniform then one-off over the first 32 types before the attributes' combinations, at 4,000
built ops an owner. The palette gains two sections at its end (the earlier sections' values and order unchanged):
`"preds.m7"`, values no section of tier 2 holds (signed and unsigned integers, wide vectors, cooperative matrices of more
element types, dynamic arm tensors, `!wasmssa.funcref`, `!tosa.mxint8`, `!nvgpu.mbarrier.token`, a sparse encoding, a ptr
ordering's value), and `"preds.m7_ops"`, SPIR-V's dynamic vector access in generic form.

The cases recorded: 1,351 mapped leaves, 1,298 with both values, 37 without a positive and 24 without a negative, each in
`case-exemptions` (the structural ones: nvgpu's ldmatrix operand and result counts, VectorType's numElements of at least 1,
SPIR-V's three parent leaves, pdl's four range leaves, smt's two func leaves, tosa's block_scaled; and 26 leaves sharing one
reason, `tier2-search-exemptions`: no value of one answer in tier 2's search, the palette and the dialects' own sections).
`preds test`: 1,314 positives and 1,327 negatives as they must, the controls failing as they must.

**What it moves** (the shared records stay the base's; the coordinator re-records them on the merged tree): verify-ods
check's out-of-tier refusals on the tier's corpus, 13 (B 10, B2 3, by async, nvgpu 2, ptr, shape 2, spirv 2, tosa 2, x86 2,
arm_sve) to none: B/clean 5,483 to 5,492, B/clean-with-refusals 11 to 2 (bufferization's `:eval` and arm_sve's `:unbound`),
B2/clean 1,045 to 1,048, B2/clean-with-refusals 3 to 0; no other verdict moves and no false positive.
