# The core's kernel: units, operations, identity and the two families (CR1)

The kernel is the shape every core form has (doc/CORE-SURVEY.md, CRS1 (c), CRS2 (b)) and what D1 ruled about it (the survey's
"Decided (the user, 2026-12-15)": CRS3 (b), CRS8 (b), CRS9 (b), CRS13 (b), the two families). It is CR1 of doc/core/PLAN.md.
§1-§7 are the forms and their rules; §8 the checks; §9 as built; §10 the flat dialect, CR2, as built; §11 the structured
dialect, CR4a; §12 the flat dialect's evaluator, CR3. The namespaces:
`arbace.kernel` (`arbace/kernel.ae`: the reader, the printer, the checks of shape and identity), `arbace.kernel.mlir`
(`arbace/kernel/mlir.ae`: MLIR's forms as units and back, MLIR's dialects' definitions from ODS) and `arbace.kernel.c`
(`arbace/kernel/c.ae`: C's node program as units and back, §10); the command `bin/core-kernel`.

## 1. Principles

- **The kernel's forms are the MLIR crop's.** CRS2 (b) took MLIR's generic shape as Clojure data on the condition that the MLIR
  crop's forms double as the kernel's. They do, unchanged: an operation, its regions and blocks, its types, attributes and
  locations are written as doc/mlir/SPEC.md §2-§5 and doc/mlir/ATTRS.md write them. The kernel adds what MLIR's text has not:
  a unit's header, every operation's and every block's stable id and the ids it supersedes (§6), and the definitions' families
  and effects (§7). An MLIR section is a unit once its operations and blocks have ids; a unit is MLIR's generic text once they
  are dropped.
- **Plain data for the Clojure reader**, as MLIR's forms are (doc/mlir/SPEC.md §1): lists, vectors, maps, sets (`#{...}`, the
  one `#` dispatch allowed), symbols, keywords, strings, integers, booleans and nil; no data reader, no tagged literal, no other
  `#` dispatch. go-whim's `#N` marks (its doc/GRAPH.md) are keys here: `:id N`.
  - **Numbers are integers**: longs and big integers (`340282366920938463463374607431768211456N`). Doubles (`1.5`, `##NaN`,
    `##Inf`), ratios, decimals (`1.5M`) and characters are refused: a double's equality is not its identity (`(= ##NaN ##NaN)`
    is false and `(= 0.0 -0.0)` true), so the judge that compares the forms read back by equality could not hold. A
    floating-point value is an attribute, `(float "1.5" f32)`, as MLIR's forms write it. MLIR's read corpora hold no other
    number (measured 2026-12-15 over the 9,573 sections §9 passes: 236,263 numbers, all integers, 15 of them big; no double, no
    set).
  - **Every symbol and keyword reads back to itself** from its printed text: a name built in memory such as `(keyword "a b")`
    or `(symbol "nil")` is refused, since its text reads as something else. MLIR's read corpora hold none.
- **One canonical text.** A unit has one printed text. The reader takes it back to the same forms and the printer gives the
  same bytes (§2's layout). Text written by hand is read when it is well formed and printed canonically; keeping a writer's
  spacing is a crop's business (MLIR's mode `:full`), not the kernel's: the crop forms stay the source of truth, and only
  transpiled or rewritten code prints from the core (CRS13 (b)).
- **A syntactic kernel, declared semantics.** The reader checks a unit's shape and identity, never a dialect's rules. What an
  operation means, its operands' and results' types, its effects and its verifier are its definition's (§7), and a dialect's
  checks are run by the stage that defines the dialect.

## 2. The unit

```
(core/unit {:next-id 8 :source {:crop :mlir :id "Dialect/Arith/ops.mlir#3"}})
(op [%0] arith.constant [] :attrs {:value (int 1 i32)} :id 1)
(op [] func.func [] :regions [
  (region
    (block bb0 [[%a i32]] :id 3
      (op [%1] arith.addi [%a %a] :type (fn [i32 i32] [i32]) :id 4)
      (op [] func.return [%1] :type (fn [i32] []) :id 5)
    )
  )
] :attrs {:function_type (fn [i32] [i32]) :sym_name "f"} :id 2)
```

A unit is one text: a header, then its top-level forms. The header is `(core/unit H)`, H a map:

| key | value |
|---|---|
| `:next-id` | required: the id the unit's next new operation or block takes (§6), a positive integer above every id the unit has given |
| `:source` | optional: where the unit came from, a map: `:crop`, required, a keyword; the crop's own names for the place (a file, a section, a form), each a string, an integer, a keyword or a vector of them. `:parent` is refused: no unit is split before D3 (§6) |

The header is plain data like the forms (§1).

The top-level forms are operations (§3) and MLIR's top-level forms: `(attr-alias-def "n" A)`, `(type-alias-def "n" T)` and
`(file-metadata ...)` (doc/mlir/SPEC.md §5). A unit is MLIR's section: its operations are the implicit module's body.

**The layout** (the printer's, so the reader's input when the text is canonical): the header on the first line; each top-level
form from column 0; an operation without regions on one line; an operation with regions over lines, `(op RESULTS NAME OPERANDS`,
the keys before `:regions`, ` :regions [`, a newline, each region `(region` on a line of its own one depth in, each block
`(block NAME ARGS` with its keys (`:id N :from [...]`) on one line one depth further, the block's operations one depth further
still, each block's and region's `)` on a line of
its own at its opening's depth, then `]` at the operation's depth with the keys after `:regions` and the closing `)`. A depth is
two spaces. A map's entries are printed in the order of their keys' printed text, with no commas; a set's members the same; every
other value as `pr-str` prints it. The text ends with a newline.

## 3. Operations

```
(op [RESULTS] NAME [OPERANDS] :succ [B ...] :props P :regions [R ...] :attrs {..} :type T :loc L :id N :from [N ...])
```

| part | value |
|---|---|
| RESULTS | a vector of value names (§4): `%x`, or `%x:3` for three results |
| NAME | the operation's name, `dialect.op`: a symbol, or a string when not a bare identifier (doc/mlir/SPEC.md §2) |
| OPERANDS | a vector of value uses: `%x`, `%x#1` |
| `:succ` | the successors: a vector of block names (§4) |
| `:props` | the properties (MLIR's `<{...}>`): an attribute, usually a map |
| `:regions` | a vector of regions (§4) |
| `:attrs` | the attribute dictionary: a map from keywords (or strings) to attributes (§5) |
| `:type` | the operation's function type `(fn [OPERAND-TYPES] [RESULT-TYPES])`, or an alias naming one |
| `:loc` | the location (§5) |
| `:id` | the operation's stable id (§6): required in a unit |
| `:from` | the ids it supersedes (§6): a vector, ascending, without repeats |

The keys after the operands are present only when they hold something, in that order: `:succ` and `:regions` are non-empty
vectors, `:attrs` a non-empty map, `:from` a non-empty vector (the reader refuses an empty one). `:props` is an attribute,
which may be the empty dictionary `{}`: MLIR's `<{}>`, which the text writes and the MLIR crop's forms keep (2 operations of
MLIR's read corpora); MLIR's reader never gives an empty `:succ`, `:regions` or `:attrs` (measured over the same sections). A
successor with arguments is not
MLIR's generic syntax and is not a kernel form either: a branch passes values through its operands, the definition saying which
go to which successor.

## 4. Regions, blocks, values and names

```
(region BLOCK ...)                                       a region: its blocks, the first the entry; (region) has none
(block NAME [[%a T] [%b T L] ...] :id N :from [N ...] OP ...)
                                                         a block: its name, its arguments (a type, a location third when
                                                         written), its keys, its operations
```

A block's name is a symbol (`bb0`) or a string; an entry block written without a label is `nil`. A block's keys follow its
arguments and come before its operations, in this order: `:id`, the block's stable id (§6), required in a unit; `:from`, the
ids it supersedes (§6), a vector, ascending, without repeats, present only when it holds something. The form is unambiguous:
the keys are keywords, an operation is a list. MLIR's blocks have no keys; the kernel's are dropped with the operations' (§1).
Values are named by symbols
starting with `%`: a definition (an operation's result, a block's argument) names one value or, as `%x:N`, N of them, used as
`%x#0` to `%x#(N-1)`. Names are the text's: the forms do not resolve a use to its definition, and a pass that does keeps the
resolution beside the forms (doc/CORE-SURVEY.md, "How it meets the core": in memory, resolved edges; in text, names). Symbols
of the symbol table (`@f`) are `(sym "f")`, nested `(sym "a" "b")`: units refer to each other's operations by symbol, never by id.

## 5. Types, attributes and locations

Types, attributes and locations are MLIR's forms (doc/mlir/SPEC.md §3, §4): the builtin types (`i32`, `index`, `f64`,
`(vector [4] f32)`, `(memref [4 ?] f32)`, `(fn [A] [B])`, ...), the builtin attributes (`(int 1 i8)`, `(float "1.5" f32)`,
strings, `[A ...]`, `{:k V}`, `(dense ...)`, `(affine-map ...)`, ...), the locations (`unknown-loc`, `(file-loc "f" 1 2)`,
`(name-loc "n" L)`, `(callsite-loc A B)`, `(fused-loc [L ...])`) and the aliases (`(attr-alias "n")`, `(type-alias "n")`). A
dialect's types and attributes are `(dialect-type "D" "M" {PARAMS})` and `(dialect-attr "D" "M" {PARAMS})` (doc/mlir/ATTRS.md),
an unparsed one `(opaque-type "D" "BODY")`, `(opaque-attr "D" "BODY")`. The core's own dialects write theirs the same way.

- **Types (CRS8 (b)).** The types in an operation's signature, its results and its blocks' arguments are representation types:
  what the kernel's dialects check (an `i32`, a flat address, a managed reference, a vector of a length). A crop's source type
  is an attribute named in the crop's dialect (`:c.type`, `:java.type`, `:rust.type`), carried for the printers and for
  transpilation; the crop's own checker stays the judge of its type system.
- **Numerics and undefined behaviour (CRS9 (b)).** Every core operation has one defined result or traps; its overflow behaviour
  is part of the operation (its name or an attribute its definition requires). A licence to assume no overflow or no poison
  (LLVM's `nsw`, `nuw`, `exact`, `inbounds`) is an attribute: the evaluator's checked mode traps where it is violated, the
  compiler may ignore it.
- **Memory (CRS3 (b)).** Two worlds: managed objects on Go's heap and flat memory as address spaces with a layout. Which world a
  value lives in is its type's (a managed reference, a flat pointer with its address space); crossing is an operation of the
  boundary dialect, never a cast; a lifetime is an attribute of the allocation.

## 6. Identity and provenance (CRS13 (b))

- **Every operation and every block of a unit has an id**, `:id N`, a positive integer, unique in the unit (an operation's and
  a block's ids never equal) and below the header's `:next-id`. go-whim's rule (its doc/GRAPH.md; doc/CORE-SURVEY.md, "The
  program as a graph"): an id survives every edit around its operation or block, and is never given twice. A new operation or
  block takes `:next-id`, which then grows by one; a removed one's id is not given again, because `:next-id` never goes down.
  (Blocks take ids by the user's ruling, 2026-12-15: a pass that splits or merges blocks says which blocks it replaced.)
- **One id space a unit.** A unit's versions (the unit a pass is given and the unit it gives back) share one id space: an id
  names the same operation or block in every version where it is live, and keeps its kind (an operation's id never names a
  block in a later version, nor a block's an operation). Another unit's operation is named by its symbol, never by an id.
- **No unit is split before D3** (the user, 2026-12-15): CRS21 decides a unit's granularity, the keys of units across files
  and a split's ids together, and until then the reader refuses a header whose `:source` names a `:parent`. The reason is the
  ids: a parent split into children A and B, each a version of the parent's id space, would each give the new id 3 to a
  different operation, and no check of one child against the parent sees the other. D3 must also tie a child's `:parent` to
  the `:source` of the version it was split from (succession across a split).
- **Supersession.** An operation or a block that replaces others (a pass's rewrite, a lowering's operation made from a crop's
  form, a split or a merge, of operations or of blocks) names their ids in `:from`: ids of the same id space, given in an
  earlier version of the unit. Within a unit each is below `:next-id` and none is live: what is superseded is gone. Two
  operations may supersede the same id (an operation split in two). An operation may supersede a block's id and a block an
  operation's, when a pass turns one into the other. `:from` names what the operation replaced in the version before, not
  the earliest ids: once a superseding operation is superseded in turn, its `:from` goes with it. The chain back to the
  operations a crop's import made (whose locations lead to the crop's forms) holds over the sequence of versions, a log of
  the passes (go-whim's acts, its crefactor/pipeline/hybrid.go), not within one version; keeping that log is D3's or CR6's
  concern.
- **Across versions** (`succession-problems OLD NEW`, `bin/core-kernel succession OLD NEW`; each pass's input and output from
  CR2 on): NEW's `:next-id` is not below OLD's; every id live in NEW is live in OLD or new (at or above OLD's `:next-id`):
  never given again, nor resurrected (live again after OLD's `:from` superseded it); an id live in both names an operation in
  both or a block in both; every id in NEW's `:from` was given by OLD (below its `:next-id`) and was live in OLD or already
  superseded there.
- **What has no id.** Regions are positional, an operation's parts fixed by its definition: addressed by its id and a region's
  index. A block's arguments are addressed by the block's id and an argument's index; values are named by the text's names,
  or addressed by an operation's id and a result's index.
- **Locations** are MLIR's: a crop's import gives each operation its form's place in the crop's source (`(file-loc "f" L C)`,
  or `(name-loc ...)` and `(fused-loc ...)` where a form has more than one), and a pass keeps or fuses the locations of what it
  replaces.
- **The order of ids is the order of creation**, not of the text: an import gives ids in the order it makes the operations and
  blocks (the MLIR bridge, `arbace.kernel.mlir/unit-of`: an operation, then each of its regions' blocks in turn, a block's id
  after its operation's and before its own operations'), and later operations and blocks take larger ones wherever they are
  put.

## 7. Definitions and the two families (D1)

An operation's definition is data:

```
{:name arith.addi :family :value}
{:name memref.load :family :place :effects [[:read :default [:operand 0]]]}
{:name gpu.memcpy :family :place :effects [[:write :default [:operand 1] {:full true}] [:read :default [:operand 2] {:full true}]]}
{:name scf.for :family :value :recursive true}
{:name func.call :family :place :effects :unknown}
```

| key | value |
|---|---|
| `:name` | the operation's name |
| `:family` | `:value` or `:place` |
| `:effects` | a place operation's effects: a vector of `[KIND RESOURCE ON]` or `[KIND RESOURCE ON OPTS]`, KIND `:read`, `:write`, `:alloc` or `:free`, RESOURCE a keyword (`:default`, the memory of the world its operand is in; a named resource), ON `:op`, `[:operand I]` or `[:result I]`, OPTS a map of `:full true` (the effect covers the whole of what it is on) and `:stage N` (its order among the operation's effects, from 0); or `:unknown`, every effect on every resource |
| `:recursive` | true when the operation's own effects are none and those of its regions' operations count as its own |
| `:speculatable` | true when a value operation may run where its result is not used (no trap) |

**The two families** ("Values immutable, places explicit", doc/CORE-SURVEY.md, ruled in D1):

- **Value operations** are pure: no effect. A pass may reorder them, remove one whose results are unused, merge two that are
  equal, and run a speculatable one earlier. A value operation that may trap (an integer division) is not speculatable; its
  trap is its defined result (CRS9 (b)), not an effect.
- **Place operations** declare their effects. Two place operations keep their order when their effects conflict: a write
  against a read or a write of the same resource, an allocation or a free against any use of what it allocates. An atomic
  operation's ordering is its attribute, under the memory model the unit's crop declares (the axis `:concurrency`: `:jmm`,
  `:go`, `:c11`, `:x86-tso`, `:arm64-mca`, `:rvwmo`, `:ocaml5`, ...), and says what else may move across it. A place a proof
  shows unobserved may be erased (scalar replacement, escape analysis, reuse in place): the optimisations the principle relies on.
- **An effect's operand and result** are the definition's operand and result groups, not positions: in `[:operand I]` I is the
  index of the definition's I-th operand group (MLIR's ODS operand, which may be variadic or optional), resolved to the
  operation's operands through its group sizes (`operandSegmentSizes`, or the one variadic group's length when there is one);
  `[:result I]` likewise (`resultSegmentSizes`). `gpu.memcpy`'s write is `[:operand 1]`, its `dst`, which stands after the
  variadic `asyncDependencies`: with two dependencies, the operation's third operand. Six of MLIR's operations with effects on
  operands have a variadic or optional group before the operand (`amdgpu.gather_to_lds`, `amdgpu.global_load_async_to_lds`,
  `gpu.dealloc`, `gpu.memcpy`, `gpu.memset`, `nvgpu.device_async_copy`).
- **A partial effect** (the default, MLIR's `PartialEffect`) touches some of what it is on; a full one (`:full true`, MLIR's
  `FullEffect`: `memref.copy`'s `MemReadAt<0, FullEffect>` and `MemWriteAt<0, FullEffect>`) all of it. Only a full write
  makes an earlier write to the same thing dead; a partial write kills nothing. ODS's stage (`MemReadAt<1, ...>`, the order
  of an operation's own effects) is kept as `:stage`, when not 0.
- **An operation with regions** whose definition is `:recursive` has its regions' effects, so its family is decided where it
  stands: a value operation where its regions hold no place operation (a loop or a branch over value operations), a place
  operation where they do. What its regions hold counts transitively through the recursive operations among them; a
  non-recursive operation counts by its own definition, its regions not entered (MLIR's `getEffectsRecursively`); a definition
  (below) runs nothing where it stands and does not count.
- **No definition** is a place operation with `:effects :unknown`: nothing moves across it. This is MLIR's rule for an operation
  without the memory-effect interface, and the kernel's for an unregistered one.

**MLIR's dialects' definitions** come from MLIR's ODS (mlir/ods.edn, doc/mlir/ODS.md), by the traits and decorators MLIR's
own `MemoryEffectOpInterface` reads:

| ODS | definition |
|---|---|
| `Pure`, `NoMemoryEffect` (and `ConstantLike` with it), no decorated operand or result | `:value`; `:speculatable` with `AlwaysSpeculatableImplTrait` |
| `MemoryEffects<[MemRead, MemWrite, ...]>` (each `<Resource>` named) | `:place`, those effects on `:op` |
| an operand's or result's decorator `MemRead`, `MemWrite`, `MemAlloc`, `MemFree` (`Arg<..., [MemRead]>`, `Res<..., [MemAlloc]>`) | `:place`, those effects on that operand or result, with the trait's |
| `RecursiveMemoryEffects` | `:recursive`, `:value` unless it also declares effects |
| the interface declared with its methods (`DeclareOpInterfaceMethods<MemoryEffectsOpInterface>`), or named alone with no decorated operand or result (a trait's `getEffects`): effects computed in C++ | `:place`, `:effects :unknown` until the method is ported |
| none of these | `:place`, `:effects :unknown`; counted apart, as a definition, when the operation is a symbol that runs nothing where it stands (`Symbol` and one of: `IsolatedFromAbove`, a function or a module; `SymbolTable`, its region a table of symbols, `llvm.comdat`; no operand, no result and no region, a global or a declaration, `memref.global`, `llvm.comdat_selector`, `gpu.binary`, `omp.critical.declare`) |

The core's own dialects (flat, managed, places, control, numerics, ...) are defined in this shape by the stages that build
them, from the ruled vocabulary (test/core/candidates.edn): CR2 and CR3 the flat dialect, CR7 the managed and control ones.

## 8. The checks (`bin/core-kernel`)

- **`check`**: the samples (`test/core/kernel/*.core`) read and print back byte for byte, with no problem; the pairs of versions
  (`test/core/kernel/succession.edn`: `flat-0.core`, a C function as a C import would give it, then `flat.core`, lowered into
  would-be core dialects, then `flat-2.core`, its accumulator's place erased), each later version judged against the earlier
  (§6, across versions); then the negative controls (`test/core/kernel/controls.edn`), each a sample or a pair changed one way,
  which the reader or the judge must reject with the message the control names:
  - a unit's identity: an id given twice (two operations; an operation and a block), an operation or a block without an id,
    an id at or above `:next-id`, a superseded id still live (by an operation, by a block), a superseded id at or above
    `:next-id`, `:from` out of order;
  - a unit's shape: an operation's key out of order or unknown, a block's key out of order or unknown, an empty `:attrs`,
    `:succ` or `:regions`, a block without its argument vector, a block argument without its type, an operand or a result that
    is not a value name, a block's form that is not an operation, a top-level form of no kind;
  - plain data (§1): a regular expression (in a form; in the header's `:source`), an instant in `:source`, `##NaN`, a double,
    a keyword and a symbol that do not read back (made in memory, as no text can write them);
  - the header: none, a key of no kind, a `:source` without its crop, a `:source` naming a `:parent` (a split, refused before
    D3); a text that does not
    read;
  - the canonical text: a spacing, a map's keys out of order, a region's indentation, a block's keys on a line of their own;
  - across versions: an operation's id given again, a block's id given again, an id that changes kind (an operation's and a
    block's ids swapped), a lowered `:next-id`, a resurrected id, a `:from`
    naming an id the earlier version never gave, a `:from` naming an id neither live nor superseded there, a version that fails
    as a unit.
- **`succession OLD NEW`**: NEW judged as a later version of OLD, each read with no problem first.
- **`c-sample`** and **`c`**: the flat dialect's sample and its run over C's corpora (§10.4, §10.5).
- **`mlir`**: every section of the MLIR crop's read corpora (its core tier, its core conversions' inputs and its samples,
  doc/mlir/SPEC.md §7.1) that MLIR's reader reads, as a unit: its forms given ids, printed, read back to the same unit,
  printed again the same bytes, with no problem; its ids dropped, the same forms as MLIR's reader gave; printed with its layer,
  the section's text byte for byte. Every section the read level passes (test/mlir/read-results.edn) must pass; the sections
  MLIR's reader does not read (custom forms not ported, the invalid cases) are counted and left to the MLIR crop's classes.
  Then MLIR's dialects' definitions from mlir/ods.edn by §7's table, and the census: every operation of the passing sections
  counted by its family where it stands (§7: a recursive operation by what its regions hold). The counts must equal the record,
  `test/core/kernel/mlir-results.edn` (`--record` writes it). Its negative controls, on the first three passing sections, each
  rejected with the message only its judge gives: an operation renamed in the unit's text (the forms read back,
  `judge-forms`), the header's `:next-id` lowered to 1 (`arbace.kernel/identity-problems`: "id 1 is not below :next-id 1"), a
  space added (the bytes printed again, `judge-bytes`), the section's layer dropped (MLIR's text, `judge-mlir-text`). Then the
  same four on the first passing section with each control's judge stubbed (the judges are vars,
  `arbace.kernel.mlir/judges`; `control-stubs`): none may be rejected as it names, so each control's message stays its judge's
  alone.

## 9. As built (2026-12-15, branch core-1215; the review's fixes on branch core-cr1fix-1215)

The pieces: `arbace/kernel.ae` (the forms' walks, `assign-ids` and `strip-ids`, the printer, the reader and its checks of shape,
data and identity, `succession-problems`, the samples, pairs and controls), `arbace/kernel/mlir.ae` (MLIR's forms as units and
back, the corpus run and its judges, the definitions from ODS and the census, the record), `bin/core-kernel` (`make
core-kernel`), `test/core/kernel/`: five samples (`mlir.core`, MLIR's dialects with branches, successors, properties, block
arguments' locations and an alias; `flat-0.core`, a C function as a C import would give it; `flat.core`, the same lowered into
would-be core dialects, with a source type, an overflow licence and `:from` on operations and blocks; `flat-2.core`, its
accumulator's place erased into a loop-carried value; `top.core`, MLIR's top-level forms, a module, an empty region, a big
integer, a set, a map of ten keys and empty properties), `succession.edn` (two pairs of versions), `controls.edn` (46 controls)
and `mlir-results.edn` (the record). The full tier's step `core-kernel`; the kernel's paths are out of every key until a stage embeds
them (`bin/lib/version.bash`, `arbace/j2g/embed.ae`, `test/gate/audit.ae`; `test/gate/gate-key-crops-test.bash`).

| level | judged | result |
|---|---|---|
| the samples | 5 | read with no problem, printed back byte for byte |
| the pairs of versions | 2 | each later version holds against the earlier |
| the controls | 46 | each rejected with the message it names |
| MLIR's read corpora | 10,138 sections | 9,573 pass as units (91,389 operations, 2,301 names; their blocks given ids too); 565 not read by MLIR's reader, all of them read errors (the invalid cases); 0 fail. Every one of the read level's 9,569 passes passes |
| the MLIR level's controls | 12 (4 on each of 3 sections) | each rejected by the judge it names, with that judge's own message; each not rejected so when its judge is stubbed (4 more, on the first section) |

**The finding.** Before a fix, 8 sections failed the last judge, MLIR's text: their forms equal to what MLIR's reader gave, their
bytes not (Linalg's `flatten-elementwise.mlir` #2 and #3, `flatten-unsupported.mlir` #1, `generalize-named-ops.mlir` #15,
`match-ops-interpreter.mlir` #4, `one-shot-bufferize-analysis.mlir` #2, `transform-pack-greedily.mlir` #5; Tensor's
`scalarize-single-elem-return.mlir` #3). MLIR's reader marks an operation it builds and the text does not write (a short form's
payload) in the form's metadata, `:mlir/form :implicit`, and `linalg.map`'s and `linalg.reduce`'s printers chose their short form
by that metadata, which no text keeps: the MLIR crop's own `.ae` text loses it too, since its round trip compares the forms read
back by equality (which ignores metadata) and prints from the reader's forms. Fixed in the MLIR crop: the printers ask the
printer's flags (`asm/written-as`: mode `:full`'s `c`, `i`, `g`, which the layer keeps), equal to the metadata whenever the forms
come from the reader; the read level holds its record (`bin/repr-mlir roundtrip`: ok). doc/mlir/SPEC.md §6 states the rule.

**The definitions** (§7's table over mlir/ods.edn's 3,460 operations): value 1,501 (1,449 with no effect, 52 recursive; 1,338
speculatable); place 1,959 (191 with declared effects, 325 computed in C++, 52 definitions, 1,391 undeclared). **The corpus by
family where it stands** (the 91,389 operations of the passing sections):

| family | rule | operations | share | names |
|---|---|---|---|---|
| value | no effect | 47,403 | 51.9% | 751 |
| value | recursive, its regions holding no place operation | 1,063 | 1.2% | 29 |
| place | declared | 5,420 | 5.9% | 116 |
| place | computed (C++'s `getEffects`) | 9,569 | 10.5% | 236 |
| place | recursive, its regions holding a place operation | 3,280 | 3.6% | 28 |
| place | definition (a symbol that runs nothing where it stands) | 16,165 | 17.7% | 17 |
| place | undeclared | 6,634 | 7.3% | 707 |
| place | unregistered (no definition) | 1,855 | 2.0% | 441 |

Value operations where they stand: 48,466 (53.0%); place operations 42,923 (47.0%). (A name counts in both recursive rows
when its occurrences differ: `scf.for` over value operations and over a store.) CR1 had counted the 4,343 recursive operations
as value operations by their definition, 56.6% in all; §7 decides where each stands. The review's count, 3,304 recursive
operations holding a place operation (48,442 value, 53.0%), entered the regions of every operation; MLIR's
`getEffectsRecursively` enters only a recursive operation's, and so does the census: 24 occurrences differ, whose only place
operations sit in a pure operation's regions. The definitions' rule now takes a `Symbol` operation that is a symbol table or
has no operand, no result and no region (19 more definitions, 72 occurrences: `memref.global`, `gpu.binary`, `llvm.comdat`,
`llvm.comdat_selector`, `omp.critical.declare`), which were undeclared; it moves no operation between the families, and no
recursive operation's count (each count measured with both rules). `test.symbol_with_result` (a symbol with a result, 1
occurrence) stays undeclared: a result is a value it gives where it stands.

More than half of what MLIR's tests write is value operations where they stand. The place operations are of five kinds, and
only one is a fact about memory: the declared (memref's loads and stores, allocations). The recursive ones are places by what
their regions hold; the computed (LLVM's load and store, the vector transfers, Linalg's structured operations, the transform
dialect) wait for their `getEffects` ports; the definitions (`func.func`, `llvm.func`, `builtin.module`, the globals) run
nothing where they stand and are unknown only by MLIR's rule; the undeclared are calls and intrinsics (NVVM's, OpenMP's),
which are unknown by nature, and a few operations whose ODS declares nothing though they touch memory: `llvm.atomicrmw` is
undeclared at its source (LLVMOps.td:2335 names no memory-effect trait or interface on it and no decorator on its operands,
so MLIR itself takes its effects as unknown), not lost by the ODS reader. No operation needed a third family.

**The effects' operands** are ODS's operand groups (§7): six operations' effects name an operand after a variadic or optional
group (measured over mlir/ods.edn), and `:full` and `:stage` keep ODS's `FullEffect` and stage (20 definitions carry one). No
pass reads the effects yet; the census counts families, not effects, so neither changes its numbers.

**The review's fixes** (2026-12-15, branch core-cr1fix-1215): blocks take ids (the user's ruling); identity across versions
(`succession-problems`, §6, an id's kind kept); the header checked as plain data and `:source` by its documented contents, a
split (`:parent`) refused before D3;
numbers integers only and names that read back (§1); empty `:succ`, `:regions` and `:attrs` refused (§3); the MLIR level's
`:next-id` control names its judge's own message (it had expected `unit: `, which every judge's message starts with, and passed
with the identity judge stubbed); the census decided where each recursive operation stands; the effects' operand groups and
ranges; the definitions' rule. The MLIR crop's records do not move (rule 1): nothing of `arbace/repr/mlir/` changed.

**Bounds** (doc/core/PLAN.md §1, rule 4). The MLIR level: 62 to 70 s for the 10,138 sections in one process on 4 threads (MLIR's
read, the unit's print, read and print again, the ids dropped, MLIR's print with the layer); the whole step 98 s, peak 1.6 GiB.
The crop's own read level on the same host the same day: `bin/repr-mlir roundtrip`, 6 min 13 s for the same three corpora with
its attributes' level and its controls, peak 2.5 GiB. The kernel's share of the 62 to 70 s (its print and read alone) was not
measured apart. With the review's fixes (blocks' ids, the names' read-back check, the census where each operation
stands), on the same host beside GG5's clean run: the MLIR level 76 to 97 s, the whole step (`check` then `mlir`) 111 s, peak
1.8 GiB (three runs; the step's `:mem-gib` 2.5 holds). With the second round (an id's kind, splits refused, the stubbed
controls): the MLIR level 63 to 73 s, the record's run 92 s, the whole step 110 s, peak 1.8 GiB.

**Left for the stages that need it**: the core's own dialects' definitions in §7's shape (CR2, CR3, CR7); a structural check of
values (each name defined once in its scope, each use defined: MLIR's verifier in the crop, `arbace.mlir.verify`, does it for
MLIR's dialects); units across files and ids beyond a unit (D3, CRS21).

## 10. The flat dialect (CR2, as built)

CR2 of doc/core/PLAN.md §5: C's node program (ci's input, doc/C23-SURVEY.md; `go/arbace/ci/load.ae` reads it) raised into core
forms, one operation per node, and lowered back to the node program byte for byte. The namespace `arbace.kernel.c`
(`arbace/kernel/c.ae`); the definitions `test/core/flat.edn`; the sample `test/core/kernel/c-sample.{c,nodes,core}`; the verbs
`bin/core-kernel c-sample` and `bin/core-kernel c`.

### 10.1 The unit

- **One unit a program**: its whole node program, a C program with musl's parts linked, as `bin/ci check` builds it (`arbace.c.run/nodes`). The
  header is `{:next-id N :source {:crop :c :nodes "CORPUS/NAME.c"}}`. Its top-level forms are the program's commands, one
  operation each, in the text's order; each command's operation has the location `(file-loc "CORPUS/NAME.c.nodes" LINE 1)`, its
  line in the node text (the node program carries no source location: the line is the only place a C form could be named
  from, and `lower` checks it).
- **Ids** start at 1 and follow creation order (§6): an operation, then each of its regions' blocks, a block's id before its
  operations'. The raising gives each id as it makes the operation or block (`next-id!`), not by a pass over the finished forms;
  the sample's check proves the order: `k/assign-ids` over the same forms with their ids stripped gives the same forms and the same
  `:next-id`. No operation has `:from`: the raising is an import, the first version of its unit.
- **No split** (the user, 2026-12-15): one unit is the whole node program, musl's part included; there is no unit per
  function or command and no `:source` `:parent`. A finer granularity waits for D3 (CRS21). The rule is checked, since the
  kernel's refusal of `:parent` catches only a split that declares itself (two children of one program without `:parent`
  would each hold as a later version of it while giving the same new id): every program of a run raised into exactly one
  unit, whose `:source` names it, and no two units of a run with one `:source` (`one-unit-problems`, with its two controls).
- **Blocks**: every region the raising makes has one block, written `(block nil ARGS :id N OP ...)`; the only place that writes
  the form is `mk-block`. A code command's region's block has the parameters as its arguments (`%a0`, ...). Nothing is keyed
  by a block's position: the labels and jumps are operations with their codes as attributes (below), not blocks.
- **Values**: `%0`, `%1`, ... a command (the counter restarts at each top-level operation: a value never crosses a command). Each
  value is used once, in its own block, by the operation that consumed the node it stands for, in ci's order (10.4, the stack
  discipline); the lowering refuses a value used twice, not defined, of another block, out of order, or pending under an
  operation with no result (queue 665).
- **The entry block's arguments** `%a0`, ... (a code command's parameters, typed by class) are never used: ci passes the
  parameters through the frame's slots (the binding `:params`, `[:slot K]` or `[:mem OFF T SIZE]`), so the body reads them with
  `place.get` and `flat.load` like any local.

### 10.2 The representation (CRS8 (b), CRS9 (b), CRS3 (b))

- **Types are the node classes**: `i64` (ci's I: integers and addresses), `f64` (F: a float held widened) and
  `(dialect-type "flat" "wide" {})` (W: crt's Wide, the 128-bit and decimal and x87 types). Each operation carries
  `:type (fn [OPERAND-TYPES] [RESULT-TYPES])`. The C type an operation computes in (`i32`, `u8`, `p`, `f32`, `s128`, `q80`,
  ...) is its attribute `:ty`, as ci's node carries it: the representation type is checked, the source type is an attribute.
- **Overflow is the operation's** (CRS9 (b)): `num.int` wraps to its `:ty` (ci's normalisation), `:overflow :wrap` in its
  definition; its division traps, so it is not speculatable.
- **Two memory worlds** (CRS3 (b)): the flat one is ci's single memory, resource `:default`, reached by addresses (`flat.load`,
  `flat.store`, the bit-fields, `flat.copy`, `flat.zero`); the function's slots are places, resource `:frame` (`place.get`,
  `place.set` on `:slot`); the C stack's pointer is `:stack` (alloca and the VLAs).
- **An effect's value unused is the effect**: ci's `ei`, `ef`, `ew` (an expression run for its effects) are not operations; the
  raised operation's result is simply not used, and the lowering wraps an unused result back by its type. A statement `x` is
  implicit the same way.
- **Evaluation order is the operations' order**: operands are emitted left to right, except a call's, whose callee comes first
  and its arguments right to left (ci's order, CS31 (a)); the order in a block is the order ci evaluates.

Rejected, with the reasons:

| alternative | why not |
|---|---|
| addresses as a pointer type `!flat.ptr` beside `i64` | the node program erases the distinction (an `adds` adds an integer to either; `pdiff`, `cv` move between them); a pointer type would be a guess the lowering cannot check |
| a value type per C type (`i8` ... `u64`, `f32`) | ci computes in its three classes and normalises by `:ty`; per-C-type values would need conversions the node program does not write, and the round trip would have to invent them |
| an explicit discard operation for `ei`/`ef`/`ew` | an unused result says the same; a discard would be an operation with no meaning in the core |
| a control-flow graph: labels as blocks, `jmp` as `cf.br` to a block | a jump would name a block (an id since the review's finding 5) the node program does not have, and C's `goto` into a scope cannot be a CFG without restructuring the scopes; the labels stay operations with their codes (`cf.label {:label N}`, `cf.br {:label N}`), independent of the blocks; the structured dialect (CR4a) builds the graph |
| one operation per candidate, its node kind an attribute (`flat.load {:kind "fld"}`) | an operation is one evaluation rule: the kinds of one rule (`ld`, `fld`, `wld`) share an operation, told apart by their classes; kinds of different rules (`bld`, a bit-field) are other operations |
| `num.conv` by kind (`f2i`, `i2f`, ...) | the direction is the operand's and the result's class; `r32`, `r16` (rounding to a narrower float) keep `:round` |

### 10.3 The operations (test/core/flat.edn)

60 operations in 9 dialects of the ruled vocabulary (test/core/candidates.edn; `core.nop` and `scf.yield` realise none). Their
`:kinds` are the node kinds of ci's loader each comes from, and the kinds cover the loader's universe (the inventory's `:nodes`
level, test/core/inventory/c.edn) exactly:

| family | operations |
|---|---|
| commands (place, `:effects :unknown`, `:definition`) | `core.func` (fn native), `core.code` (code, its parameters pi pf pm pw), `mach.fetch` (mcode), `flat.static`, `flat.static-alias`, `flat.static-at`, `unit.fn-alias`, `unit.entry` (entry start), `unit.init` (init); `flat.data` writes its static (`[[:write :default :op]]`) |
| value, no effect | `core.const` (i f w), `core.fn-ref` (fa), `core.label-addr`, `flat.global` (g), `flat.frame` (fp), `flat.offset` (adds), `flat.ptr-diff`, `num.int` (bin wbin wsh neg bnot wneg wnot), `num.float` (fbin fneg), `num.conv` (cv f2i i2f r32 r16 w2i w2f i2w w2w f2w), `num.cmp` (cmp wcmp fcmp), `num.not` (lnot), `num.truth` (ftest wtest), `core.va-addr`, `core.va-pack-len`, `core.nop` |
| place, unknown: control | `core.return` (ret and its reti retf retw retm), `cf.label` (lab), `cf.br` (jmp), `cf.indirect-br` (igoto), `core.trap` (trap) |
| value, recursive | `scf.scope` (do x), `scf.if` (if fif wif when), `scf.and`, `scf.or`, `scf.elvis`, `scf.seq` (seq fseq wseq ei ef ew), `scf.stmt-expr` (sx fsx), `scf.loop`, `scf.switch` (sw), `scf.yield` |
| place, declared | `place.get` (il fl), `place.set` (is fs), `flat.load` (ld fld wld), `flat.store` (st fst wst), `flat.load-bits` (bld wbld), `flat.store-bits` (bst wbst), `flat.copy`, `flat.zero`, `flat.stack-alloc` (alloca), `flat.vla-mark`, `flat.vla-alloc`, `flat.vla-restore`, `core.va-arg` (vaarg), `core.va-start` |
| place, unknown | `core.call` and `core.call-indirect` (call fcall wcall ecall, the arguments ai af aw am apack), `dc.capture` (sj: setjmp's capture) and `dc.prompt` (sjbody) |

**The control operations are places with unknown effects** (the review of 2026-12-15): a label, a jump, a return and a trap stand
mid-block, where a statement stands, not at a block's end as MLIR's pure terminators do. As value operations (no result, or a
trap's result unused in a statement's place) §7 would let a pass move a `flat.store` across them or remove them as unused, and a
trap's SIGILL (exit 132) would be lost. `:effects :unknown`, MLIR's rule for an operation without the interface, keeps them where
they stand within D1's two families; a control mark in §7 is D4's (CRS7). No code emits a trap node today (`__builtin_trap` is
a native of ci's), so `core.trap` is defined and never met.

**`unit.init` is a definition**: ci's loader appends each `init` to the program's initializers (`go/arbace/ci/load.ae`, Prog.Inits)
and runs them at the program's start, after every command has loaded (`prog.ae`): its effects run there, in the order of the
`init` commands, not where it stands.

**Effects** name operands by position, `[:operand I]`: no operation here has a variadic group before an operand an
effect names, so the group is the position. Every effect is partial, the kernel's default (§7): a flat address names no whole
object (a store of 4 bytes does not kill one of 8 at the same address), so none is `:full`; an extent rule (the size attribute)
waits for a pass that reads it. A bit-field's store reads and writes its unit. `place.get` and `place.set` name the resource
`:frame` on `:op`, so every two slot accesses of a function conflict, whatever their slots; a target by slot is a later pass's.

**Rules for passes over this dialect:**

- **Values are block-local, each used once, in ci's order** (CR4a's contract, which the structured dialect's lowering keeps):
  a value is used in the block that defines it, by one operation, and an operation's operands are the values last pending in
  its block in the order ci evaluates them. A value shared by two uses, or hoisted out of the region that computes it (out of a
  loop's condition), has no node form: it needs a spill to a fresh slot (the frame's `:ni` plus one) and a `place.get` at each
  use, a later lowering's job. §7's "merge two that are equal" therefore gives units this dialect refuses until that spill
  exists.
- **A loop is never removed as dead because its condition is empty or constant**: C11 6.8.5p6 lets an implementation assume
  termination only of a loop whose controlling expression is not a constant expression, so `for (;;)` and `while (1)` stay.
- **Labels stand mid-region**: a `cf.br` re-enters statements at a `cf.label` inside a scope, a branch or a loop, as ci's
  evaluator does (its statements' Has and Enter). An evaluator of the `scf` operations (CR3) needs that protocol, not plain
  structured evaluation.

### 10.4 The lowering and the judges

`lower` reads a unit back into the node program. **The stack discipline**: each block keeps the stack of its values defined and
not yet used; an operation's operands must be the top of that stack in ci's order (a call's callee, then its arguments right to
left), and are popped; a value of another block is refused. **An operation with no result** (a statement or an effect: a
label, a jump, a return, a call whose value is unused, a scope, a branch or a loop as a statement) is a whole node of its own,
which consumes its operands just before it: it leaves a barrier on the stack, and a value pending under a barrier is never an
operand (queue 665: a leaf moved above a label, or a load of an array moved above the loop that fills it, was lowered to the
same text). A block's arguments are only a code command's (its parameters), and an operation lowered by hand takes the number of
operands its node has (`scf.scope` none, `scf.if` one, `core.return` none or one): an argument or an operand more would be a
value no node holds, and is refused. A value still pending at a block's end is an unused value, which
this representation defines as an effect (10.2), and is lowered as one (`ei`, `ef`, `ew`) at its place; a block's value is its
`scf.yield`'s operand, the top of the stack. So an operation in the wrong block or the wrong order is refused, not lowered to
the same node tree. Then each operation's signature, `[NAME OPERAND-CLASSES RESULT-CLASS ATTR-KEYS]`
(the classes from its `:type`), names the node kind, the definition's fixed attributes telling apart kinds of one signature;
each operand's declared type must be its definition's, each value used once, each top-level operation's location the line of
its command. `arbace.c.build/program-text` prints the program. `judge` runs, in order: the node text read
(`arbace.c.build/read-program`), raised, printed; read back (`k/read-unit`, its problems); the same header and forms; printed
again, the same bytes; lowered; printed by `program-text`, the original's bytes. A pass is the node text byte for byte, so ci
runs the lowered program exactly as `bin/ci check` runs the original: its verdicts are `test/c/check*.edn`'s by construction,
and the run of the corpus runs no program.

**The controls** (each must fail with its message; on the sample, and on the first three passing programs of a corpus run):

| control | the change | rejected by |
|---|---|---|
| renamed | `num.int` renamed `num.intx` | `lower: num.intx ...: no node kind has this operation's name, classes and attributes` |
| attr-dropped | a `num.int`'s `:ty` removed | the same signature check |
| type-changed | `core.return`'s operand declared `f64` | `... is declared f64, not its definition's type i64` |
| class-changed | a `core.const`'s result `f64` | the signature check |
| command-dropped | the first `core.func` line removed | `its location is not the command's line` |
| used-twice | a value used by two operations | `the value %N used twice` |
| next-id | `:next-id` lowered to 1 | the kernel's identity: `... id 1 is not below :next-id 1` |
| spacing | a space added | `unit: printed again, other bytes` |
| nodes-changed | a newline appended to the lowered text | `nodes: other bytes` |
| reordered | the first two adjacent operations of a block whose second is a leaf with a later use swapped (the review's (A): a `place.get` of slot 1 above the `place.set` of slot 1 before it) | `its operands [...] are not the last values pending in its block, in ci's order` |
| hoisted | a loop condition's first operation, a leaf, moved out before the loop (the review's (B): a `place.get` of the loop's counter read once) | `the value %N is defined in another block` |
| barrier | a leaf whose value the next operation uses moved above the one-line operation with no result before it (queue 665's (C1): the sample's frame address above `cf.label 19`) | `its operand %N is pending under cf.label (id N), an operation with no result, which ci evaluates after it` |
| two-units | a program raised into two units with its `:source` (the run's record of its units changed) | `one unit a program: ... raised into 2 units` |
| shared-source | a second program's unit given the first's `:source` | `one unit a program: 2 units share :source ...` |

The unit rule is also live in a run: rows are kept by the list's line, not by program, so a list that names a program twice
fails (`2 units share :source`, tried 2026-12-15 on a list of three lines naming one torture program twice).

The sample's check also proves the ids' order (10.1), the unit read back holds as a later version of the raised one
(`k/succession-problems`), and `test/core/flat.edn` against the raising (every emitted operation defined with its kinds, every
definition emitted, ci's loader's kinds covered, the effects in §7's shape, the candidates in candidates.edn). The census
counts the operations by family where they stand (§7, as the MLIR level's).

### 10.5 As built: results and bounds (2026-12-15, branch core-cr2-1215)

**The sample** (`bin/core-kernel c-sample`, seconds): `c-sample.c`, a program of varargs, a bit-field, statics, a long double,
`__int128`, a function pointer, a returned struct, a VLA, a switch with a case range and a fall-through, a statement expression,
a `goto` and `?:`, built without musl into `c-sample.nodes` (18 commands) and raised into `c-sample.core` (295 operations and
49 blocks, `:next-id 345`): byte for byte both ways, the ids in creation order, the succession, the definitions, one unit a program,
and every control rejected (19 judged, 0 failed; 20 with queue 665's barrier control). By family where they stand
(since the review: the control operations places, `unit.init` a definition): value 132 with no effect and 1 recursive; place 96
declared, 14 unknown, 17 definitions, 35 recursive (before: value 143 and 1; place 96, 3, 14, 38).

**Eight programs** of C's run corpora (`bin/core-kernel c --only`, one of each kind: benchmarksgame's binary-trees, ci-run's
atomic-gcc, compcert's fft, gcc's bitint-122 and c23-float-7a, mir's lacc long-double-load, tcc's 85_asm-outside-function, a
function of machine code, and torture's 20000112-1), each with musl's parts linked: 8 pass, 13,348 commands, 199,063
operations; the 35 controls (11 on each of three programs, the unit rule's 2) rejected. By family where they stand: value
104,830 with no effect (52.7%), 627 recursive over value operations (53.0% value in all); place 50,083 declared, 19,754
recursive (their regions hold a place operation: C's statements read and write slots), 10,421 unknown (the calls, and since
the review the 3,315 labels, jumps and returns), 13,348 definitions (the commands, since the review with the 229 `init`s).
Before the review: value 108,145 and 1,165 (54.9%); place 50,083, 19,445 recursive, 7,106 unknown, 13,119 definitions.
**End to end through ci**: five programs (the sample, fft, bitint-122, long-double-load, 20000112-1) raised, printed, read back
from the printed text, lowered, and run by stage 0's ci (`arbace.c.repl run-nodes`) beside the originals: the lowered text
identical, the same exit status and stdout's SHA-256, which are gcc's recorded ones (`test/c/ref-gcc15.edn`).

**The record** `test/core/kernel/c-results.edn` is written by the first whole run, `bin/core-kernel c --record`, at the merged
head (the step `core-kernel-c`, the full tier, heavy); until then the run reports it MISSING and fails.

**Bounds** (doc/core/PLAN.md §1, rule 4), on the host beside other work:

| what | time | peak |
|---|---|---|
| ci's own build of a node program (`bin/ci nodes`, hello with musl, a fresh process) | 15 s | 1.1 GB |
| c-check-essential, ci's build and run (clean run of arbace-reaps-4, 49 programs) | 405 s wall, 1,401 CPU-s: 29 CPU-s a program | 1.6 GB |
| the judge of binary-trees (49,401 operations, 6 MB of core text, one thread, warm) | 25-30 s: read-program 0.3, raise 1.4-1.7, print 4.8-5.8, read-unit 8-11, lower 2.5-4, program-text 0.3 (the rest the second print) | |
| the judge of a torture program (8,650 operations) | 5 s | |
| eight programs, 4 threads, GOMEMLIMIT 4GiB | 47 s for the programs; 278 s with the corpora's lists and the controls; 1,159 CPU-s | 4.2 GiB |
| the same with the stack discipline and 35 controls (after the review) | 50 s for the programs; 318 s in all; 1,441 CPU-s | 4.2 GiB |
| the same, 2 threads, no limit (before the controls ran on the workers) | 82 s for the programs; 583 s in all | 2.8 GiB |
| the same, 4 threads, no limit, under a 6 GiB address-space cap | out of memory after 78 s | |

The kernel's reader is the cost: `k/read-unit` takes a third of a judge, the canonical print another third; the unit's text is
about 11 times the node text (its indentation, the `:type` of each operation and the ids). The raising gives ids as it goes
(no `assign-ids` pass: 1.5 s instead of 4-5.7 s on binary-trees). **The whole corpus**: 2,359 programs in C's run corpora's
records, about 2,100 that gcc builds; three quarters torture and gcc's tests at about 6 s a program, mir's 312 at about 15 s,
the rest at about 20 s: about 18,000 thread-seconds, **about 1.25 to 1.5 h on 4 threads, peak about 4.5 GiB** with
GOMEMLIMIT 4GiB (`bin/core-kernel c` sets it). Unmeasured: the corpora's largest programs; a unit ten times binary-trees'
would hold several GiB alone.

**Findings for the C crop** (nothing of its records changed): ci's loader takes an integer node as an effect without `ei`, but
the builder always wraps it, so the raising refuses the bare form (a program with one would fail as `raise:`); `static` commands
carry a sixth element, the name, which the loader ignores and the raising keeps as `:name`; the node program carries no source
location, so a command's line is the only location a raised operation has.

## 11. The structured dialect (CR4a)

CR4a of doc/core/PLAN.md §5 (D2: right after CR2; K2's c2r is written over it, from its first line, as core passes): C's forms
(repr/c's reader output, doc/c/SPEC.md) and the C checker's results raised into core forms. Loops, branches, scopes, labels and
expressions are kept as C writes them, and every decision of the checker is written into the unit. That covers types, constants,
layout, linkage, conversions and the chosen `_Generic` association. Lowered, the unit gives §10's flat dialect and ci's node
program, equal to what the builder and CR2's raising give.
The namespace `arbace.kernel.cstruct` (`arbace/kernel/cstruct.ae`); the definitions `test/core/cstruct.edn`.

Where §10 is the level of ci's machine (three classes of value, slots, frame offsets, label codes), §11 is the level of C's
checked program: C's types, C's objects and places, C's operators. K2 and CR4b read it, and the builder's decisions (slots, the
frame, label codes, the conversions' nodes, ci's order) are the lowering's. The questions this section leaves to the user are
§11.7's. Until the user rules, each takes its recommendation, marked **(Qn, taken)** where it is used.

### 11.1 The unit

- **One unit a program** (D3 not yet; **Q1, taken**). The unit holds the program's own translation units and their header
  units, as ci's check reads them (`arbace.c.run/read-unit`). musl is a library linked at the node program's level
  (`arbace.c.runtime/link-text`), not part of a program's unit. musl's sources are a corpus of their own, raised and printed
  back one unit to a translation unit, since the library is no program. The header is `{:next-id N :source {:crop :c :program
  "CORPUS/NAME.c"}}`, plus `:std`, `:unsigned-char` and `:no-builtin`: the read's configuration, which the builder takes beside
  the forms.
- **Translation units.** Each file is one top-level operation `unit.tu`: a header unit (`rd`'s `:units`, in the order of first
  inclusion) before the main file. Its attributes are the file's own form, `:c.file` (`c/file`), its namespace and, for a
  header unit, its key (`:c.unit`). Its one region's block holds the file's top-level forms in order, one operation each.
- **Ids** follow creation order as §10.1 says (an operation, then its regions' blocks, a block's id before its operations'),
  given as the raising makes them. No operation has `:from`.
- **Locations.** A form with a `:line` has `:loc (file-loc FILE LINE 0)`, FILE its translation unit's file and column 0 for
  unknown (C's forms keep lines, not columns, in mode `:lines`). A header unit's forms carry no line and have no `:loc`.

### 11.2 The representation

- **One operation a form** of code and declarations (§11.3). An expression form is an operation with one result, unless its
  type is `void`. A statement is an operation with no result, or an expression whose result is unused. A declaration is an
  operation. C's syntax that has no meaning of its own stays attributes: a form's metadata, `:c.meta` (its `:tag` type
  syntax, `:c/paren`, `:c/macro`, ...), and its head where several heads share an operation (`:c.head`). The printers take
  them back. `:line` is the operation's `:loc`.
- **Every decision of the checker is data on the operation.** `:c.type` is the checker's type of the form's result (`:t`),
  written as a resolved type (below). `:value` is its constant value (`:v`), when it has one. `:c.res` holds the result's
  other keys (`:lv`, `:bits`, `:member`, `:entry`, a declarator's `:linkage`, `:kind`, `:feats`, `:dalign`, ...). A
  sub-form that is not an operation of its own (a parameter vector, a type syntax's array size) keeps its result in its
  operation's `:c.sub {PATH RES}`. **The checker is never run again**: the lowering rebuilds the checker's results from these
  attributes alone (§11.4).
- **Resolved types** use C forms' type syntax (doc/c/SPEC.md §5.1) with every name resolved. The base types are symbols (`int`,
  `unsigned-long`, `long-double`, `_Bool`, `__int128`, ...). The derived types are `(* T)`, `(array N T)`, `(array T)`
  (incomplete), `(vla T)`, `(fn [T ...] R)` with `&` for a variadic one, `(bit-int N)`, `(unsigned-bit-int N)`, `(complex T)`,
  `(vector N T)`, and the qualifiers `(const T)`, `(volatile T)`, `(restrict T)`, `(atomic T)`. A typedef name is its type. A
  tag is `(struct K)`, `(union K)` or `(enum K)`, K the tag's key in the unit, which names its `type.tag` operation. That
  operation carries the layout, the checker's: `:size`, `:align`, `:complete`, `:packed`, and each member's name, type, offset
  and, for a bit-field, its width and bit offset.
- **Representation types (CRS8 (b); Q8, taken)** are a function of the resolved type, in each operation's `:type`:
  - `i8`, `i16`, `i32`, `i64` and `i128` for the integer types by size (`_Bool` is `i8`, an enumeration its compatible type's),
    and `iN` for `_BitInt(N)`;
  - `f16`, `bf16`, `f32`, `f64`, `f80` (x87's extended: `long double`) and `f128`;
  - `(dialect-type "num" "dec" {:bits N})` for the decimal types, `(complex T)` and `(vector [N] T)`;
  - `!flat.ptr`, written `(dialect-type "flat" "ptr" {})`, for pointers and `nullptr_t`;
  - `!flat.place`, `(dialect-type "flat" "place" {})`, for an lvalue: an object's address, with the object's resolved type
    as its `:c.type`;
  - `!flat.agg`, `(dialect-type "flat" "agg" {})`, for a struct, union or array value.
  `void` gives no result.
- **Values** follow §10.3's first rule: a value is used once, in the block that defines it, by the operation that consumes
  its form, and an operation's operands are the values last pending in its block. **The order is the form's (Q2, taken)**:
  operands left to right as the form writes them, a callee before its arguments. C leaves the order of most operands
  unspecified (6.5p3). The definitions mark C's sequenced operations (`scf.and`, `scf.or`, `scf.select`, `scf.comma`, a call's
  sequence point), and the lowering takes ci's order (CS31 (a): a call's arguments right to left), as the builder does.
- **Places (Q4, taken).** A declared object's place is the value its declaration defines (`place.local`, `place.param`). It
  is the one exception to single use: every reference in its scope uses it, through `place.ref`, which makes a single-use
  place of it. A file-scope object or function is named by its symbol, `(sym TU NAME)`, `TU` its translation unit's
  namespace. An lvalue is a place. A place is read by an explicit `flat.load` (lvalue conversion) and decays by an explicit
  `flat.decay` (array and function designators).
- **Conversions are explicit (Q3, taken).** This covers C's implicit conversions: lvalue conversion, array and function
  decay, the integer promotions, the usual arithmetic conversions, the conversions as if by assignment (an assignment, an
  argument with a prototype, a return, an initializer), the default argument promotions, and a condition's comparison with
  zero. Each is an operation marked `:implicit true` (`num.conv`, `flat.load`, `flat.decay`), its types the checker's
  rules' (`chk/decay`, `chk/promote`, `chk/usual`, the builder's `promoted`). The printers drop them. A cast is `num.conv`
  without `:implicit`. Pointer arithmetic is `flat.offset` and `flat.ptr-diff`, their scale the pointee's size, so no pass
  derives a conversion or a scale.
- **Regions** hold what C evaluates conditionally, repeatedly or apart. These are a block's statements (`scf.scope`), a
  branch's arms, a loop's parts (`for`'s init, condition, step and body; an omitted part an empty region), a switch's body,
  the second operand of `&&` and `||`, `?:`'s arms, the comma's operands, a statement expression, and the unevaluated
  operands of `sizeof`, `_Generic` and the case labels' constants. Each region has one block (`(block nil [] :id N ...)`). A
  region that gives a value ends in `scf.yield`.
- **Labels stand mid-region** (§10.3's third rule): `cf.label`, `scf.case` and `scf.default` are operations among a region's
  statements, `cf.br` names its label by name. A `case` inside a loop of its switch (Duff's device) stands where C writes it.
- **What is not raised yet stays data (Q7, taken).** A form that has no structural raising yet is one operation `core.form`.
  The form itself is written as a datum (below), and its sub-forms' results are in `:c.sub`. Printing and lowering hold for
  it as for any operation. The share of forms kept this way is the dialect's measure of what is still implicit, and it is
  counted in every run (§11.5). The target is none over the corpora.
- **Data that the kernel's text cannot hold (§1)** is written as tagged lists, their heads in the namespace `d`, which no C
  identifier and no C form uses:
  - `(d/double "1.5")` for a double, `(d/bigdec "1.50")` for a BigDecimal (with its scale), `(d/ratio N D)` for a ratio, and
    `(d/char N)` for a character;
  - `(d/meta X M)` for a form X with metadata M;
  - `(d/obj N)` for the checker's identity objects (a declarator's `:id`), numbered in the unit;
  - `(d/rec N)` for a tag's record, `type.tag`'s.
  Decoding a datum gives back the same form, metadata, identity and sharing.

### 11.3 The operations (test/core/cstruct.edn)

The table gives each operation its forms (the C heads it comes from), family, effects, operands, regions and attributes, and
the candidates it realizes (test/core/candidates.edn). **Names (Q6, taken).** Where an operation's rule and family are the
flat dialect's, it takes the flat dialect's name, and each level's table gives its attributes. These are `scf.scope`,
`scf.if`, `scf.switch`, `scf.and`, `scf.or`, `scf.elvis`, `scf.stmt-expr`, `scf.yield`, `cf.label`, `cf.br`,
`cf.indirect-br`, `core.return`, `core.call`, `core.call-indirect`, `core.label-addr`, `core.va-arg`, `flat.load`,
`flat.store`, `flat.offset`, `flat.ptr-diff`, `num.conv`, `num.cmp` and `num.not`. Where the rule or the shape differs, the
operation has a name of its own: C's operators at C's types, places, declarations, C's loops. A unit's level is its header's
`:source`: `:nodes` for §10, `:program` for §11. In outline:

| family | operations |
|---|---|
| definitions (place, `:effects :unknown`, `:definition`) | `unit.tu`, `unit.directive` (c/include, c/define, c/undef, c/pragma, c/directive), `unit.defn` (c/defn), `unit.declare` (c/declare), `unit.var` (c/var at file scope), `type.tag` (c/struct, c/union, c/enum), `type.typedef`, `unit.group` (c/group), `unit.static-assert` |
| value, no effect | `core.lit` (numbers, characters, `true`, `false`, `nil`, `lit`), `core.enum-ref` (an enumerator), `num.conv` (conv, and the implicit conversions), `num.arith` (`+ - * / % << >> bit-and bit-or bit-xor` at a C type), `num.unary` (`- + bit-not`), `num.not`, `num.cmp`, `flat.offset` (a pointer plus or minus an integer, its scale the pointee's size), `flat.ptr-diff`, `flat.addr` (addr), `flat.decay`, `core.query` (sizeof, alignof, sizeof-type, alignof-type, offsetof, types-compatible?), `core.generic`, `core.init-list` (init), `core.label-addr`, `num.bit-cast`, `num.part` (real, imag) |
| value, no effect: a place computed | `place.ref` (an identifier: an object or a function), `flat.deref` (deref), `place.index` (aget), `place.member` (`.-f`), `place.arrow` (->), `flat.string` (string literals: an array of static storage) |
| place, declared | `flat.load` (lvalue conversion, `va-arg`'s value: a read of its operand), `flat.store` (set!, aset: a write), `flat.update` (`set!` with an operator, `inc!`, `dec!`, `pre-inc!`, `pre-dec!`: a read and a write), `place.local` (c/var in a block, and a `let` binding: an allocation), `place.param` (a parameter's object: an allocation and the argument written), `place.init` (an initializer stored), `place.compound-lit`, `core.va-arg` (the next argument's place; the va_list advanced) |
| place, unknown | `core.call` (a call of a function by its name), `core.call-indirect` (a call through a pointer, the callee an operand; c/call), `core.builtin` (a call of a builtin), `mach.asm` (c/asm), `core.form` (a form kept as data) |
| value, recursive | `scf.scope` (let, do), `scf.if` (if, when, cond; `?` with three operands, its two value regions), `scf.for` (while, do-while, for: init, condition, step and body, an empty region for a part C omits), `scf.switch`, `scf.and`, `scf.or`, `scf.elvis` (`?` with two operands), `scf.comma`, `scf.stmt-expr`, `scf.yield` |
| place, unknown: control | `core.return`, `cf.label` (label), `cf.br` (goto), `cf.indirect-br` (goto*), `scf.break`, `scf.continue`, `scf.case`, `scf.default` |

The address computations (`place.ref`, `flat.deref`, `place.index`, `place.member`, `place.arrow`, `flat.string`) read nothing:
they are values in §7's sense, their result a place, and reading it is `flat.load`'s effect. A call of a function named by its
own identifier is `core.call`: the callee is the symbol, and its form's data is the call's. That makes a direct call explicit for
c2r. Any other callee is an operand of `core.call-indirect`.

### 11.4 The relation to §10, and the lowering

- **What lowers to what.**
  - The structured unit's definitions become §10's commands: `unit.defn` a `core.func` and a `core.code`, `unit.var` a
    `flat.static` with its `flat.data` and `unit.init`.
  - Its places become slots or frame memory (the builder's choice by address-taking).
  - Its operators at C types become `num.int`, `num.float` and `num.conv` at ci's classes with `:ty`.
  - Its control keeps its shape: `scf.for`, `scf.if` and `scf.switch` become §10's `scf.loop`, `scf.if` and `scf.switch`,
    and `cf.label`, `cf.br`, `scf.case` and `scf.default` take label codes.
  - The implicit conversions become ci's conversion nodes or nothing, when the class does not change.
- **§10.3's rules are kept.** Values are block-local and used once (except a declaration's place, §11.2). The order becomes
  ci's in the lowering. A loop is never removed. Labels stand mid-region.
- **The lowering (Q5, taken)** rebuilds, from the unit alone, the C forms ci's check would check (the reader's, with ci's two
  rewrites, `build/lower-asms` and `run/patch-fmt-fp`, which the unit holds) and the checker's results (identity included:
  the declarators' entries, the tags' records). It then runs the builder (`build/unit-fragment`, `build/link-text`). The
  checker does not run. The node program must be the original's byte for byte, and CR2's raising of it is the flat unit. This
  proves the unit holds every decision the builder takes from the checker. A lowering operation by operation, the builder's
  emission written over this dialect, is the next stage's, CR3's or K2's: its judge will be this one's output.

### 11.5 The judges

For a program, in order:

1. Its files read and checked as ci's check does them.
2. Raised, printed, read back (`k/read-unit`, no problem), printed again: the same bytes.
3. **Printed back to C forms**: equal, by `=` with metadata at every depth, to the reader's forms (and the header units'),
   and their text by `arbace.repr.c.print/print-unit` byte for byte the reader's forms' text.
4. **Lowered** (§11.4): the node program byte for byte the builder's from the original read; CR2's raising of it gives the same
   flat unit.
5. The type rules of `test/core/cstruct.edn` hold over every operation. An operation's operands have the types its rule
   says, after the explicit conversions: an arithmetic operation's operands and result one type, a store's value the
   place's unqualified type, a call's arguments the callee's parameter types or promoted. The checker's types end every
   chain.

The ids follow creation order (`k/assign-ids` over the stripped forms gives the same forms), and the unit read back holds as
a later version of the raised one (`k/succession-problems`). The census counts operations by family where they stand (§7),
and `core.form` operations apart.

### 11.6 The verbs and the corpora

`bin/core-kernel cstruct-sample` runs the sample, `test/core/kernel/c-sample.c`, the same program as §10's (its nodes are
`c-sample.nodes`, built without musl), and `bin/core-kernel cstruct` runs C's run corpora as `bin/core-kernel c` does (its
list, `c_list`), with the controls. musl's round trip is a corpus of its own, `bin/core-kernel cstruct-musl`: units of one
translation unit (Q1), each judged by its fragment, since a library has no `main` to link.

### 11.7 The questions for the user

Ruled by the user, 2026-12-16: Q1 to Q8 each (a), as recommended, and Q9 (b), as recommended and taken at 63ffb2107. The
options stay below as they were put.

1. **Q1, a unit's scope.**
   - (a) A program's own translation units and their header units. musl stays linked at the node program's level, and
     musl's sources are round-tripped as units of one translation unit.
   - (b) A program's unit including musl's translation units, as §10's unit includes musl's linked parts: every program's
     unit would hold the library.
2. **Q2, the order of operations in a block.**
   - (a) The form's order, operands left to right, with C's sequenced operations marked and the lowering taking ci's.
   - (b) ci's order, a call's arguments right to left as in §10. The printers would reorder, and c2r would inherit ci's
     choice where C leaves it open.
3. **Q3, the implicit conversions.**
   - (a) Explicit operations marked `:implicit`, from the checker's rules.
   - (b) Left implicit, each operation's types the only record. Every pass would derive C's conversions again, as the
     builder does.
4. **Q4, places and declared objects.**
   - (a) A declaration defines its object's place as a value that only references use, any number of times. File-scope
     objects and functions are named by symbol.
   - (b) References by name, resolved by a pass.
   - (c) Every reference a use of the declaration's value, multi-use without a reference operation. The reference's own form
     (its line, its metadata) would then have no operation to hold it.
5. **Q5, the first lowering.**
   - (a) The C forms and the checker's results rebuilt from the unit, the builder run on them: equal by construction where
     the unit is complete. The builder ported onto the dialect is the next stage's.
   - (b) The port now, a CR4a of weeks more.
6. **Q6, the operations' names.**
   - (a) The flat dialect's names where an operation's rule and family are the same at both levels, each level's table
     giving its attributes. Names of their own where the rule or shape differs. A unit's level is its header's (`:nodes`
     or `:program`). One vocabulary is the core's purpose (CRS1 (c)).
   - (b) No name shared with the flat dialect: passes tell the levels apart by name alone.
7. **Q7, syntax and unraised forms.**
   - (a) Metadata and spellings kept as attributes for the printers; mode `:lines` only (`:full`'s text layer is the crop's);
     a form without a structural raising kept as `core.form`, counted, its count driven to none.
   - (b) Every form raised structurally before anything is pushed.
8. **Q8, representation types.**
   - (a) By size and kind (`i8` ... `i128`, `iN`, `f16` ... `f128`, `!flat.ptr`, `!flat.place`, `!flat.agg`), `_Bool` an
     `i8`.
   - (b) `_Bool` an `i1`.
   - (c) ci's three classes, as §10: the dialect would lose the widths c2r needs.
9. **Q9, a void expression returned.** gcc accepts `return f();` in a void function where f returns nothing (C forbids it;
   torture-execute's `20000314-3.c`: `return attr_rtx (attr_string (name), attr_string (value));`). Its value is none, and
   `core.return [nil]` is no unit (the read-back refused it: "the operands are a vector of value names").
   - (a) `core.return` given a region holding the expression's operations: a shape of its own for one case.
   - (b) The expression raised as a statement, its operations in order before the return, then `core.return` of no operand,
     marked `:c.return-void-expr` so the lowering rebuilds `(return f ...)` byte for byte. The operation set stays as it is,
     the semantics are explicit (evaluate, then return), and Go, which CR4b prints, forbids `return f()` where f returns
     nothing.
   - (c) A void value as the return's operand: D1's values would hold one of no type.

   *Recommended and taken: (b).*

### 11.8 As built (slices 1 to 4)

`arbace/kernel/cstruct.ae`, 2026-12-16. Where the build departs from §11.1 to §11.5:

- **`:c.type` is the checker's type map as data**, not C forms' type syntax (`{:k :int}`,
  `{:k :ptr :to {:k :char :q #{:const}}}`). A tag's record is `(d/rec N)`, N its `type.layout` operation's `:c.key`. That
  operation holds the record (`:c.rec`: `:tag`, `:members` with offsets and bit-fields, `:size`, `:align`, ...). `type.tag` is
  the `c/struct`, `c/union` or `c/enum` form as written. The map rebuilds the checker's own value exactly, which a printed type
  syntax would not (its decorations, its typedef names). A printer of resolved types is a reading aid still to come.
- **No `:loc`.** A form's `:line` stays in `:c.meta` with the rest of its metadata, which is kept even when empty (`{}`; the
  reader gives some symbols empty metadata, and `=` with metadata tells it from none).
- **A form's shape is attributes.** A leaf, kept whole as data, is `:c.form`: an identifier, a literal, a declaration, a
  label, a directive. An operation with operands or regions has `:c.head` (when the head is data), `:c.data` (its other data
  positions: a type name, an operator, a designator, `_`) and `:c.n` (its length). Its kids fill the remaining positions in
  order: its operands' forms, then its regions' items. Implicit operations print as their operand. Two kinds of operation have
  no form of their own and print as their operands spliced into their parent's form: a fold's inner steps (`:c.fold`: `(+ a b
  c)` is `num.arith` of a `num.arith`) and `aset`'s `place.index` (`:c.part`). An expression statement's `c/expr` is
  `:c.wrap` on its expression's operation. A void expression returned (Q9) is raised as a statement, and its `core.return`
  has no operand and `:c.return-void-expr`: the lowering takes the statement before it back as the return's operand. A `cond` is an `scf.if` per clause, each later clause (`:c.clause`) in the earlier
  one's else region. A `let` is an `scf.scope` whose first `:c.bind` vector elements are its bindings: `place.local`, with
  `:c.pair` for a declarator and initializer pair, or `:c.var` for a `c/var` form.
- **Visibility.** A declaration's place is used by references outside the region that defines it in two cases: a `for`'s init
  region defines what its condition, step and body use, and a `c/group`'s region what the rest of its block uses. The kernel
  checks a value's shape, not its dominance (§3), and §11.2's rule is widened to these two.
- **More data codecs**: `(d/int N)` for an Integer, `(d/biginteger "N")`, `(d/nan BITS)` for a NaN by its raw bits (the
  builder writes a NaN's sign, and x86_64's `0/0.0` is a negative NaN, which `(d/double "NaN")` lost), and `(d/tree-set X ...)`,
  `(d/hash-set X ...)` and `(d/array-list X ...)` for the checker's Java collections (a declarator's `:feats`).
- **ci's rewrites.** A top-level form that `check-read` rewrote (`build/lower-asms`, `patch-fmt-fp`) is raised from the
  rewritten form, and the reader's form is kept as data on its operation (`:c.read`), counted (`:rewritten`). A form the
  rewrite added (`patch-fmt-fp`'s declaration of `__ci_fmt_fp` before musl's `fmt_fp`) is marked `:c.inserted`, counted
  (`:inserted`). The print-back takes the reader's forms and leaves the added ones out; the lowering takes the rewritten ones.
- **A function type's parameter forms.** The checker keeps in a prototyped function type's `:proto` the declaration's
  parameter forms (their names and lines), so one type declared twice gives two unequal maps. Types are compared with `:proto`
  as a boolean at every depth: the raising emits no implicit conversion between two such types, and judge 5 holds them equal.
- **The lowering's judge** compares the node programs with the names of statics that have no name made equal
  (`Object@[0-9a-f]+` to `Object@`). Those names printed an identity's hash (`build/static-idx`), and a rebuilt identity printed
  another one; since queue 885 (after-tag 288) the builder names them by their item's count (doc/c/SPEC.md §4.5), the same in
  every run, and `arbace.c.runtime`'s link check compares the texts as they are. musl's units, which have no `main`, are
  judged by their fragments (`build/unit-fragment`, printed).
- **Implicit conversions are raised for:**
  - lvalue conversion and decay;
  - an arithmetic operator's operands, to its type;
  - a shift's operands, each promoted;
  - a comparison's operands, by the usual conversions;
  - a compound assignment's value, to `:c.op-type`;
  - an assignment's, an initializer's and a return's value, to the place's, the object's and the function's type;
  - a call's arguments, to the prototype's parameter types, or by the default argument promotions.
  A condition's comparison with zero is not raised yet. A fold's inner steps take their types from `chk/usual` and
  `chk/promote`, since the checker types only the whole form. C's sequenced operations are not marked yet (Q2).
- **The lowering to the flat dialect (slice 3).** The lowered units go on two ways.
  - Without musl (the sample, built as `CI_NO_MUSL=1 bin/ci nodes` built `c-sample.nodes`): the node program is the
    committed `c-sample.nodes` byte for byte, and CR2's raising of it (`arbace.kernel.c/raise`) is the committed
    `c-sample.core` byte for byte.
  - In the corpus run, linked with musl as ci's check links them (`arbace.c.run/nodes` with `*musl*`, the prebuilt
    library): the node program is the original program's, linked the same way, byte for byte under the normalization
    above. So CR2's raising of it is the original's flat unit, and CR2's judge on it must pass: raised, printed, read back,
    and lowered to the same text.
  ci's loader reads a static's index, size, alignment and kind, never its name (`go/arbace/ci/load.ae`, `static`). The
  normalized names therefore change nothing ci runs, and the per-test verdicts are the original program's, as the bytes
  imply (as `bin/core-kernel c` argues for §10). `bin/core-kernel cstruct` links with musl unless `CI_NO_MUSL` is set.
- **Judge 5, the type rules (slice 4).** `type-problems` walks every operation of the unit read back. A value's type is its
  producer's `:c.type` (a literal without a checker result has `:c.lit-type`). After the explicit conversions:
  - an arithmetic `num.arith`'s two operands have its type (a fold's inner steps excepted: their types are derived), and a
    shift's left operand its type;
  - a `num.cmp`'s operands have its `:c.op-type`;
  - a scalar `flat.store`'s value has its place's type;
  - an arithmetic `flat.update`'s value has its `:c.op-type` (a pointer's `+=` offsets, scaled, without a conversion);
  - a scalar `place.init`'s value has its object's type;
  - a `core.return`'s value has the function's return type;
  - a prototyped `core.call`'s scalar arguments have their parameters' types;
  - an implicit `num.conv` never converts to its operand's own type.
  The rules are compared with the top qualifiers dropped. The other operations' `:rule` names stand in the table for the
  rules still to write. Judge 5 runs after the read-back and before the print-back, so a dropped implicit conversion, which
  the printers and the builder never see, fails here. On its first run it found one rule of its own wrong (a pointer's
  compound assignment), fixed before any push.
- **Ids and succession.** After the lowering, the ids are checked: `k/assign-ids` over the stripped forms gives the same
  forms and `:next-id`, and the unit read back is a later version of the raised one (`k/succession-problems`).
- **The controls (slice 4)** are mutations of the raised unit's text, run on the sample by `bin/core-kernel cstruct-sample`.
  Each must fail with the judge it names:
  - a scope's block moved out (an `scf.scope` replaced by its region's operations): print back, the unit does not rebuild;
  - a loop's body swapped with its condition: print back;
  - a goto's target renamed: print back;
  - a line changed in a form's metadata: print back;
  - a tag's layout changed (its record's `:size`, 8 more): lower, the node program differs;
  - an implicit conversion dropped (its consumer given its operand): type;
  - two operations' ids swapped: ids.
- **The gate fragment** is `test/gate/core-cstruct-steps.edn`, for the main host to splice beside `core-kernel-c`:
  `core-kernel-cstruct-sample` (light), `core-kernel-cstruct` and `core-kernel-cstruct-musl` (heavy). `bin/core-kernel`'s
  default run is unchanged.
- **Proofs on the VM, on stage 0.**
  - `bin/core-kernel cstruct-sample`: the sample passes, 218 operations, no `core.form`. Its lowered node program is
    `c-sample.nodes` and its flat unit `c-sample.core`, both byte for byte. 37 type rules checked (38 before a function
    pointer's conversion between two declarations of one type was dropped); the seven controls are rejected, each by its judge.
    The regression cases `test/core/kernel/cstruct-cases.c` (a function type declared twice, a negative NaN) pass, judged
    by their fragment as musl's units are. About 3 s.
  - musl's 16 non-passes of the main host's first whole run (13 of src/math, a negative NaN; src/network/netlink.c and
    src/regex/glob.c, a function type's parameter forms; src/stdio/vfprintf.c, `patch-fmt-fp`'s added declaration): 16 pass
    on the VM (`CSTRUCT_ONLY=LIST bin/core-kernel cstruct-musl` runs a list of sources alone).
  - With every judge, `test/c/run`'s 23 programs pass (8,289 type rules checked), as do musl's every 40th source (34).
  - Five of `test/c/run`'s programs linked with musl (`ptr-sub-unsigned.c`, `va-arg-pack.c`, `complex-int.c`,
    `signal-sync.c`, `vla-struct.c`): all pass the linked judge and CR2's, 2 to 7 s each, with musl's fragments made on
    demand.
  - `test/c/run`, the 23 programs, each judged with `-std=gnu23`: 23 pass, no `core.form` (6 `core.generic`), in about 55 s
    in one thread.
  - musl, every 40th source: 34 units, 34 pass, in 44 s. Every 100th: 14 units, 14 pass, in 10 s on two threads.
  - The whole corpora are the main host's run (the C corpora's trees are not on the VM).

## 12. The flat dialect's evaluator and compiler (CR3)

CR3 of doc/core/PLAN.md §5, under D2's CRS17 (c) and CRS18 (a) and D1's CRS9 (b): the core runs a flat-dialect unit (§10) itself,
not by lowering it back to the node program for ci, from staged definitions; ci stays the crop's oracle, judged per program.
The pieces: `arbace.kernel.flat` (`arbace/kernel/flat.ae`: the table of evaluations, its generator, the programs' units), the Go
package `arbace/coreflat` (`go/arbace/coreflat.ae`; `coreflat/read.ae` the kernel's text read, `coreflat/load.ae` the loader and
the control, `coreflat/table.ae` generated), `tools/flatrun` (the runner, built as tools/cirun is: `bin/lib/core/flat-build`) and
the verbs `bin/core-kernel flat-gen`, `flat-build`, `flat-sample` and `flat`.

### 12.1 One table, several template sets

`defnode` (doc/FUTAMURA-SURVEY.md, F7) wrote a node kind once and generated the evaluator's node and c2j's template from it. The
core's table is CR2's: `arbace.kernel.c/kinds` gives each node kind its operation, its operands' classes, its attributes and the
attributes it fixes, which the raising and the lowering already share (one signature a kind, §10.4). CR3 adds columns:

- **the body** (`arbace.kernel.flat/bodies`, since slice 3, FL1 (b); 12.9): each value and effect kind's Go forms over the
  operation's operands and attributes with staged choices, e.g. `cv`'s `(norm ($s :ty) ($i 0))`, `norm` a macro of the bodies
  whose `static-case` on the type gives cf2g's conversion. It is the one text both halves read. The compiler (12.5) reads it with
  the attributes constants; the generator stages it into `go/arbace/coreflat/table.ae`: the signatures the evaluator resolves
  an operation by, and one constructor a kind, which takes the body's choices when the operation loads and gives a closure over
  the frame. `flat-sample` checks the file the generator's text byte for byte (as `bin/generated-check` holds
  `CompilerNodes.ae`) and the table whole (every kind a body or control, no body more). Before slice 3 the column was the
  evaluation, a call of ci's constructor (`bin`'s `(ci/IBin ($s :op) ($s :ty) ($i 0) ($i 1))`);
- **the own back end's** (CR12): a third reading of the same bodies, not a third implementation.

**The binding times are the holes** (the survey's "Futamura's lessons", 4): `($s :K)`, `($n :K)`, `($wt :K)` are attributes,
known when the unit loads, so the evaluator binds them once into the operation's closure and the compiler writes them as
constants; `($i N)`, `($f N)`, `($w N)` are operands, known when the operation runs: a register's read in the evaluator, a Go
expression in the compiler. A body names nothing else of either half but the frame's parts (`($M)`, `($t)`, `($base)`, ...),
each half's own spelling of the same thing.

**What the bodies do not hold** are the operations whose evaluation is control or a frame (F7's per-half escapes): the
regions' operations (`scf.*`), the calls, the return, setjmp's capture and prompt, the three control kinds of the table
(`cf.label`, `cf.br`, `cf.indirect-br`: `control-kinds`, since slice 3) and the commands; the commands that run nothing where
they stand (§10.3's definitions) are given to ci's loader as the data they are, as cf2g's compiled programs give theirs, so the
address space is laid out alike, and a code command and an initializer are the evaluator's. `coreflat/load.ae` gives each its
evaluation by hand (15 operations, the 3 control kinds, the 10 commands), `arbace.kernel.flatc` its compilation (cf2g's rules),
against the 60 kinds with a body.

**Until slice 3 the evaluation column called ci's constructors** (each kind's semantics ci's definition of it, staged over
registers): every operation evaluated as ci's did by construction. Since slice 3 (FL1 (b)) the semantics is the body's, ci stays
the oracle: the evaluator is judged equal to ci per program (12.7, 12.9), and the compiler equal to cf2g per program.

### 12.2 Registers, and the order of evaluation

- **A value is a register.** An integer's and a float's are slots of the frame past the function's own (`:ni`, `:nf`): §10.3's
  spill to a fresh slot, for every value. A wide one's (crt's limbs) is in a side table keyed by the frame, live while its body
  runs, since ci's Frame has no wide slots (Q2).
- **Each operation runs where it stands**, in its block's order, which is ci's order of evaluation (§10.2: operands left to
  right, a call's callee then its arguments right to left). A value operation writes its register; an operation of no result
  is an effect or a statement. A call reads its arguments from their registers; ci's `evalArgs` reads them right to left,
  which, reading registers, has no effect of its own.
- **The evaluator needs less than the lowering.** A value used twice, or defined in an enclosing block, is a register read
  twice or read from inside a region: the evaluator runs it as written. §10.3's first rule (values block-local, used once, in
  ci's order) stays the dialect's, because the lowering back to the node program needs it; the evaluator's own rule is the
  next one.
- **No value is live across a `cf.label`.** A jump enters a block at a label (12.3) and skips what stands before it there, so a
  register read after a label must be written after it. §10.4's barrier rule (no value pending under an operation with no
  result) gives it for every unit the raising makes; a pass must keep it (the label is a join point: SSA's dominance).

### 12.3 Labels mid-region (§10.3's third rule)

A statement region is ci's statement list (`ci.NewSeq`) of its steps: the effects between two statements one expression
statement, every statement operation ci's own statement (`ci.Label`, `ci.Jump`, `ci.IGoto`, `ci.Return`, `ci.NewIf`,
`ci.NewLoop`, `ci.NewSwitch`, `ci.SjStmt`, `ci.SjBody`). A `cf.br` returns its label's code; ci's lists, branches, loops and
switches find the label among their statements by `Has` and run from it by `Enter`, at any depth (a jump into a scope, a branch
or a loop; a switch entering its body at its case's label). So the evaluator keeps ci's protocol, not plain structured
evaluation. A value region (`scf.and`, `scf.or`, `scf.elvis`, `scf.if` with a result, `scf.seq`, `scf.stmt-expr`) runs its
steps in order and gives its `scf.yield`'s register; a statement inside one has its control ignored, as ci's `IStmt` ignores it
(a jump out of a statement expression is not followed: ci's behaviour, inherited).

### 12.4 Numerics (CRS9 (b))

Every operation has one defined result or traps, and here it is ci's (CS10 (a)): integers wrap to their `:ty` (ci's `Norm`),
shift counts are masked, an integer division by zero or MIN / -1 raises SIGFPE, a float is rounded to float after each
operation when `:f32` says so, conversions are cvttsd2si's, the wide types (`__int128`, `_BitInt`, x87's extended, `_Float128`,
the decimal types) are crt's. The flat dialect carries no licence to assume (no `nsw`, `nuw`, `inbounds`): C's node program
holds none, so the checked mode CRS9 (b) describes has nothing to check yet. It comes with the first dialect that carries one
(LLVM IR's, CR5): the licence an attribute, the evaluator's checked mode a trap where it is violated, the compiler ignoring it
(Q3).

### 12.5 The compiler (slice 3, `arbace.kernel.flatc`)

cf2g translates the node program's expression trees; the flat dialect holds the same trees as SSA values used once in ci's
order. The compiler (FL4 (a)) rebuilds each block's trees from the single-use values (§10.4's stack discipline: a value
pending until the one operation that uses it, a value no operation uses a root, an effect, where it stands; a region's block
rebuilt when its operation compiles), then compiles each expression as cf2g does: a table operation's operands first, in
order, under cf2g's `seqx` (an operand bound to a temporary when a later one has statements and it is not stable), then its
kind's body with the attributes constants (its macros expanded, its static choices taken, `let-stable` and `let-bind` cf2g's
temporaries); the control operations, the calls, the returns, setjmp's and the commands by the compiler's own code, cf2g's
statement and function rules (labels, gotos, the igoto dispatch, `unconst`, the declarations). The data commands are the
node program's text, as cf2g's (FL3). The bodies resolved are kept by kind and attributes for a unit (binary-trees: 19 s
without, 5 s with; cf2g 1.5 s).

**The bar** (FL4 (a)): the compiler's forms are cf2g's of the same program's node program, compared printed with their tags
(the reader's places left out) and, on the sample, as repr/go's Go text, byte for byte; cf2g runs on the whole program, no
prebuilt library units (RES34's; FL9). Once the records hold, the bodies are free to differ (FL4).

### 12.6 The checks

- **`bin/core-kernel flat-sample`** (seconds): the table whole and `table.ae` the generator's text, with three controls (a kind
  without its evaluation, an evaluation of no kind, the text a byte off); the evaluator built; `c-sample.core` run by the
  evaluator and `c-sample.nodes` by ci in the same executable (`flatrun --nodes`): the same status, output and fault line. Then
  the evaluator's negative controls, each a run that must differ from ci's: `add-sub` (num.int's add evaluated as sub),
  `if-swap` (a branch's arms swapped), `label-skip` (a label's re-entry not found), `unit-changed` (the unit's text changed
  alone, `twice`'s constant 2 made 3: the unit is what runs).
- **`bin/core-kernel flat [--record] [--only LIST] [--corpus C,...]`**: C's run corpora's programs as `bin/core-kernel c`
  enumerates them, each built with musl's parts and raised (`arbace.kernel.flat units`), its unit run on the evaluator and its
  node program on ci, each with 4 times its budget (test/c/check-budget.edn) on an empty standard input: equal when the status,
  the standard output's SHA-256 and size and the fault line are; ci's run is compared with gcc's record
  (test/c/ref-gcc15.edn) beside it. `--record` writes test/core/kernel/flat-results.edn.
- **`bin/core-kernel flat-compile-sample`** (seconds; the full tier's `core-flat-compile-sample`): `c-sample.core` compiled
  against cf2g's forms of `c-sample.nodes`, the forms and the Go text byte for byte; three controls, each must give other forms:
  `macro-changed` (the bodies' macro `norm` takes `i32` as `u32`), `body-changed` (`adds`'s body a subtraction), `unit-changed`
  (the unit's text alone: `twice`'s constant 2 made 3).
- **`bin/core-kernel flat-compile [--only LIST] [--corpus C,...]`**: C's run corpora's programs built and raised as `flat`'s
  (`arbace.kernel.flat units`), each unit compiled against cf2g's forms of its node program
  (`arbace.kernel.flatc compare`): `.tmp/core-kernel/flat-compile/compile.tsv`, a row a program; no program is built or run.

### 12.7 As built: results and bounds (2026-12-16, branch core-cr3-1216)

**The sample** (`bin/core-kernel flat-sample`, 2.3 s with the evaluator built, 0.8 GB): `c-sample.core` runs on the evaluator
with ci's status (18), output and fault line; the four controls give 139 (`add-sub`: a segmentation fault), 9 (`if-swap`), 0
(`label-skip`) and 22 (`unit-changed`); the table's three controls are rejected. The evaluator's build (`flat-build`: repr-go
prints crt, ci, emu, x86i, cix86 and coreflat, Go builds tools/flatrun with its own cache): 22 s, 0.9 GB, 65 MB kept.

**Eight programs** (§10.5's, `bin/core-kernel flat --only`, 2 threads raising, 4 jobs running, GOMEMLIMIT 2GiB, under a 6 GiB
address-space cap): 8 equal to ci, 0 differ; ci's run is gcc's recorded one for 7, the eighth (ci-run's atomic-gcc) has no gcc
record. 110 s in all, 2.0 GB peak (the raising's process); the runs:

| program | ci s | evaluator s | ci MB | evaluator MB |
|---|---|---|---|---|
| benchmarksgame/binary-trees.c (status 139, gcc's too) | 0.07 | 0.24 | 44 | 110 |
| compcert/fft.c | 4.40 | 10.23 | 64 | 119 |
| the other six | 0.04-0.05 | 0.05-0.15 | 30-35 | 48-76 |

The evaluator is 2.3 times ci on fft (its one long run): every value a register's write and read where ci's tree passes it
back; its memory is the unit's operations held beside ci's loaded data. Merging the effects between two statements into one
step took fft from 12.0 s to 10.2 s.

**Not run** (the main session's, light, after the merge): `bin/core-kernel flat --record` over C's 15 run corpora. Expected: 2,280
programs (test/c/check-linux-amd64.edn's rows of those corpora less ref-gcc15's no-build), every one equal to ci; ci as gcc's
record for about 2,274 (the record's passes; its four fails are three compcert timeouts and lacc's union-bitfield). A run whose
evaluator times out where ci did not (4 times the budget, the evaluator 2.3 times slower) is the one foreseeable difference.

### 12.8 Questions (FL1-FL11 ruled as recommended, the user, 2026-12-16)

- **FL1. Where the bodies live.** (a) the evaluation column calls ci's constructors (built: equal to ci per kind by
  construction; the table holds the binding of operands and attributes, not the semantics); (b) the table holds each kind's
  body as Go forms with operand holes, generating the evaluator's closure and the compiler's expression from one text, ci
  kept as the oracle; (c) the bodies in the kernel's own forms, interpreted, with Go generated from them (CR12's way).
  Recommended and taken: (a) now, (b) with the compiler slice (one definition, two template sets, F7's lesson), (c) for CR12.
- **FL2. Wide values.** (a) a side table keyed by the frame (built: ci unchanged); (b) wide slots in ci's Frame (a change of
  the C crop's machine, rule 1's records unchanged but its code touched). Recommended and taken: (a).
- **FL3. The data commands.** (a) given to ci's loader as data, as cf2g's programs do (built: one address space layout);
  (b) the evaluator's own loader. Recommended and taken: (a); (b) when a second dialect has data of its own.
- **FL4. The compiler's first bar.** (a) rebuild each expression tree from single-use values and apply cf2g's templates, byte
  for byte per program, then free (the plan's); (b) compile the SSA as it stands (one Go local a value), judged only by runs.
  Recommended and taken: (a), the plan's row.
- **FL5. CRS9's checked mode.** (a) none until a dialect carries a licence (LLVM IR's, CR5): C's node program has none;
  (b) a flag now with nothing to check. Recommended and taken: (a).
- **FL6. The corpus run's place.** (a) a full-tier step beside `core-kernel-c` (light: the raising is the cost, 2 GiB);
  (b) the sample only in the gate, the corpus by hand. Recommended and taken: (a) for the sample at once, the corpus step
  after its first record.

Slice 3's questions (FL7-FL11; each recommendation taken in the build and marked, the user's ruling open):

- **FL7. The statics' two readings.** The static functions (`sWidth` ...) are written twice, Clojure for the compiler
  (`static-fns`) and Go for the evaluator (`load.ae`), checked only by the runs. (a) Keep the two, as F7's `static` forms were
  (built); (b) generate the Go from a restricted reading of the Clojure; (c) write the statics in the bodies' own forms, so one
  generator reads them for both. Recommended and taken: (a) now; (c) with CR12, whose back end needs a third reading anyway.
- **FL8. The compiler's verdict.** (a) The forms byte for byte cf2g's (built): cf2g's output is the C crop's AOT level, judged
  per test by `bin/ci check --aot` (test/c/check-aot-linux-amd64.edn), so equal forms imply its verdicts and no program is built;
  (b) also build and run each compiled program (a Go build a program, heavy). Recommended and taken: (a) while FL4's first bar
  holds; (b) from the first body that differs from cf2g's on purpose.
- **FL9. cf2g's prebuilt library units** (RES34). `bin/ci check --aot` translates a program's own code and links musl's units
  compiled once; the compiler compiles the whole unit (one unit a program, §10.1). (a) Compare with cf2g on the whole program, no
  prebuilt units (built); (b) the compiler learns library units (a unit per library item: D3, CRS21). Recommended and taken:
  (a) until D3.
- **FL10. The corpus run's place.** (a) The sample in the full tier now (`core-flat-compile-sample`, light), the corpus step
  (`bin/core-kernel flat-compile`) after its first whole run on the main host, as `core-flat`'s; (b) the compiler's corpus
  judged inside `bin/core-kernel flat`'s run, reusing its units (one build and raising for both halves, about half the cost of
  two runs). Recommended and taken: (a) now; (b) when both corpus steps run in the same tier.
- **FL11. cf2g beside the compiler.** The compiler's control and function code is cf2g's, a second copy (about 600 lines).
  (a) Keep both until the corpus record holds, then the C crop's AOT compiles from the unit (`bin/ci check --aot` through the
  raising and the compiler) and cf2g's expression cases retire; (b) make cf2g read the bodies now (one copy, but the compiler's
  bar would be judged against itself). Recommended and taken: (a).

### 12.9 As built: the compiler and the bodies (slice 3, 2026-12-16, branch core-cr3c-1216)

**The bodies** (FL1 (b)): 60 kinds with a body, 3 control kinds, 9 macros (`norm`, `load`, `store`, `bin-int`, `cmp-op`, `uw`,
`u64p`, `fround`, `fop`), 6 static functions (`sBitN`, `sBitSigned`, `sUnsigned`, `sWidth`, `sStoreWidth`, `sWideFloat`), whose
two readings are `static-fns` (the compiler's) and `load.ae`'s Go (the evaluator's; FL7). The evaluator's constructors
(`table.ae`, 1,485 lines generated) switch on an attribute where the body's choice depends on it (a case a value the bodies
name, the default its `:else`: `bin`'s 10 operators by 7 named types and the rest) and test a computed static (a `_BitInt`'s
width) with an `if`; each way's closure reads its operands' registers and the attributes bound when the operation loaded.

**The sample**: `flat-compile-sample` 4 judged, 0 failed (2.6 s, 1.0 GB): 10,101 characters of forms, 7,194 bytes of Go,
cf2g's; each control rejected at its first difference. `flat-sample` (the evaluator from the bodies): 5 judged, 0 failed, the
table's three controls too (renamed: a kind without its body, a body of no kind, the text stale), 17 s with the build (0.9 GB).

**Eight programs** (12.7's, `--only`, the corpora torture-execute, tcc-tests2, compcert, mir, benchmarksgame, gcc-c23-run,
gcc-bitint-run, ci-run; 2 threads, GOMEMLIMIT 2GiB, under a 6 GiB address-space cap):

- the compiler: 8 cf2g's byte for byte, 0 not (forms of 289,308 to 1,499,479 characters); `flat-compile --only` 76 s in all
  (the lists, the units' step and the compare), 2.3 GB peak (the units' process); the units' step (build, raise, print) 45-77
  thread-s (two runs), the compare 75-78 thread-s (3.3 s for a torture program, 18 s for binary-trees, of which reading the unit
  8.5 s, the compiler 5 s, cf2g 1.5 s, printing the forms twice 2.5 s).
- the evaluator (FL1 (b)): 8 equal to ci, 7 as gcc's record, 1 without one (atomic-gcc); fft 10.21 s against ci's 4.63 (12.7:
  10.23 s from ci's constructors), the others 0.07-0.28 s; peak 107 MB a run; 51 s in all, 2.4 GB (the raising's process).

**Not run** (the main host's, light): `bin/core-kernel flat-compile` over C's 15 run corpora: 2,280 programs (12.7's), each
cf2g's byte for byte expected. ESTIMATED from the eight: about 10-13 thread-s a torture-sized program and 25-30 the others,
about 32,000-39,000 thread-s: **about 2 to 2.7 h on 4 threads (CORE_KERNEL_THREADS=4, GOMEMLIMIT=4GiB), peak about 4.5 GiB**; the units' step is `flat`'s, so a run beside `flat` could reuse its nodes (FL10). A
program whose forms differ is a fault of the compiler or of a body, fixed or classified; an unexpected refusal
(`flatc-unit`, `flatc-node`) the same.

## 13. LLVM IR, C++ and Rust on the core (CR5)

CR5 of doc/core/PLAN.md §5: the three crops that end in `arbace.cpp.lower` (llvmi, cppi, rsi) move onto the core, the plan's
proof "llvmi's, cppi's and rsi's records per test unchanged". This section is the design (queue 668, slice 1); what was built
follows in §13.8, and slice 4's leftovers in §13.9.

### 13.1 The three paths today (read: bin/llvmi, bin/cppi, bin/rsi, arbace/llvm/run.ae, arbace/rust/lower.ae)

All three end in one function, `arbace.cpp.lower/lower-module`: LLVM forms (repr/llvm's) to C forms, printed as C text, read
again by repr/c, typed by C's checker and built by C's builder into ci's node program, linked with musl's fragments.

- **llvmi** (doc/llvm/LLVM-CROP-SURVEY.md): an IR module lowered with `*ci*` (the IR's SysV va_list kept, dynamic allocas on a
  heap chain: LL6), the personality-free layer `arbace/llvm/rt/none.c.ae` appended (`arbace.llvm.run/lower-one`), built by
  `arbace.c.run nodes-list` (`-std=gnu23`) and run by ci. A module that unwinds (C++'s personality) is lowered without the layer
  and linked with C++'s lowered runtime (`arbace.cpp.run`). The record `test/llvm/check-eval-linux-amd64.edn`: 562 modules, all
  pass (ee 82, c-O0 81, c-O2 81, tx-O0 152, tx-O2 152, cpp 14), each by its own verdict (lit's RUN and CHECK lines, the torture
  harness's exit 0), else lli's recorded run.
- **cppi** (doc/cpp/CPP-SURVEY.md): C++ to LLVM forms by clang's recorded IR (the pack `cpp-ir-samples`) or by Arbace's own
  parser, `arbace.cpp.sema` and `arbace.cpp.codegen`; the same lowering; linked with the lowered runtime (libsupc++, libstdc++
  and the pending-flag layer `arbace/cpp/rt/eh.c.ae`: `bin/cppi runtime-ci`, built from the pack `cpp-runtime-ir`) and musl.
  Records: `test/cpp/check-linux-amd64.edn` (15 programs, all pass), `check-every-25-linux-amd64.edn` (67: 66 pass, 1 fail).
- **rsi** (doc/rust/EVAL.md): rustc's IR (the packs `test/rust/ir/samples`, `synthetic`, `ui` by its pin) through
  `arbace.rust.lower` (the lowering, std's pre-pass, catch_unwind's `__rust_try`), linked with Rust's lowered std (`bin/rsi
  runtime-ci`, 95 units) and musl. Records: `test/rust/check-linux-amd64.edn` (the samples, 6, all pass), the synthetic and UI
  corpora's.

The runtimes are the costly part: cppi's is 10 to 20 minutes and 11 GiB when its key moves, rsi's 2.5 to 3 hours and 8 GiB
(test/gate/steps.edn, `cpp-runtime`, `rsi-runtime`). A program's own unit is seconds.

### 13.2 What the lowering's C carries for LLVM (arbace/cpp/lower.ae, read)

C is the lowering's target because C's semantics, as ci defines them, can say what the IR says. Each of these is a C
construct today; a unit that replaces the C must say it itself:

- **Integers.** `iN` is C's unsigned type of its container (8 to 128 bits; `_BitInt(N)` past 128), so every operation wraps;
  the signed operations (`sdiv`, `srem`, `ashr`, the signed comparisons, `sext`) convert to the signed type explicitly. The
  licences (`nsw`, `nuw`, `exact`, `disjoint`, `nneg`, `inbounds`, the fast-math flags) are dropped: wrapping arithmetic is the
  IR's without them, a refinement LangRef allows.
- **`undef` and `poison`** are the type's zero (a null pointer, 0, a zeroed aggregate), and `freeze` a copy: zero is a value
  `undef` may take, and a program's run may not depend on a poison.
- **Layout.** The data layout must be clang's x86-64 (`expected-layout`, else refused). An aggregate is a struct of bytes of its
  size (`lt$HASH`), with a static assertion of that size; `getelementptr` is byte offsets the lowering computes from the
  data layout; an `alloca` is an aligned byte array; `x86_fp80` is C's `long double` (ci's CS35 class).
- **Control.** A function's blocks are labels and gotos in one body, a `phi` is copies on the edges, `switch` is C's, and
  `indirectbr` is a switch over `blockaddress` tokens (small integers a function's block).
- **Intrinsics** go by a table: `memcpy`, `memset` and `memmove` as libc's; the `with.overflow` family as gcc's
  `__builtin_*_overflow`; the saturating ones as statement expressions; the bit counts as builtins; `va_start`, `va_end`
  and `va_copy` over the IR's SysV `va_list` kept in memory; `stacksave` and `stackrestore` as a heap chain (`cx$dyn_alloc`,
  `cx$dyn_restore`).
- **Exceptions** (C++'s and Rust's) use a pending flag, the thread-local `cx$pending`. A call that may unwind is tested after
  it; an invoke's unwind edge is taken while the flag is set; a landing pad's clauses are matched by the runtime
  (`cx$exception`, `cx$catches`); `resume` is `cx$resume`. `main` is renamed `cx$main` under a C `main` that calls
  `cx$uncaught`, and `pthread_create` and the exit handlers go through the layer.
- **Rust's panics and overflow checks** are rustc's IR (the `with.overflow` intrinsics, branches to core's panic functions)
  and unwind as C++'s do. rsi's own part is std's pre-pass (cpuid answered, `f16` and `f128` made stubs) and `__rust_try`.

### 13.3 The dialects, and why the target is the flat one (Q1)

- **The structured dialect** (§11) is C's semantics made explicit: the lowering's C raises into it today (13.4), so it is the
  judge's reference. A direct emission into it would have to compute C's types, promotions and conversions of the C the
  lowering itself writes, a second C checker for a subset, and it would still reach the node program through C's builder.
- **The flat dialect** (§10) is ci's machine: typed integer operations that wrap, loads and stores of bytes, offsets, frame
  slots, labels and jumps, calls. LLVM's instructions are already that machine's, so an emitter maps them one to one, with no C
  between. CR3's evaluator runs it, and CR2's lowering gives ci's node program.
- **An `llvm` dialect** (the IR's instructions as operations, one to one with repr/llvm's forms, lowered by core passes) is
  the core's long-term shape, the place for the licences and for MLIR's `llvm` dialect (CR1's) to meet. It is more than CR5.

The target is the flat dialect (Q1 (a)). Its unit today is a linked program; a translation unit has no flat form. So CR5 adds
one (Q2).

### 13.4 The composed path (slice 2): the judge

Each test's lowered C goes through the core:
1. It is raised into the structured dialect (§11; `arbace.kernel.cstruct`, the C path's own reading of it), printed back byte
   for byte, typed by judge 5, and lowered to the node program. That program must equal the C path's, byte for byte, with
   musl's fragments and the layer linked: ci's run, and so the record's verdict, follow.
2. The flat unit (CR2's raising of that program) is run by CR3's evaluator, and the run goes through the tool's own judge
   against its record.

On the VM: llvmi's modules that do not unwind (the C pack `test/llvm/ir/c.tar.xz`, 165 of its 176, the 11 that unwind
being C++'s samples; ee from the pinned LLVM tarball; the torture pack `tx.tar.xz`). For cppi and rsi, without their
runtimes, each program's own unit is judged by its fragment (the C path's `unit-fragment`, as musl's sources are in §11).
The linked runs of all three are the main host's.

### 13.5 The fragment unit and the link (Q2)

A **fragment unit** is the flat dialect at one translation unit: the C builder's fragment (`arbace.c.build/unit-fragment`:
`{:fns :sts :objs :fcands}`, and `:cdtors` when the unit has constructors or destructors, symbols by name, internal keys
`[:self NAME]`) as operations. As built (`arbace.kernel.llvm`,
`fragment-raise`, `fragment-lower`, `fragment-judge`):
- `unit.fn-key` `{:key :name}` a function key of `:fns`, `unit.static-key` `{:spec}` a static of `:sts`, `unit.cdtor` `{:spec}` an entry
  of `:cdtors` (`[KEY NAME {:ctor PRIORITY :dtor PRIORITY}]`, queue 870), in their order;
- `unit.object` an object candidate (its attributes the builder's `:size :align :ro :k :init :def`, and its item's `:ev`),
  `unit.function` a function candidate (`:k :weak :ev`); each holds in its one region's one block the candidate's node
  command (`core.code`, `unit.init`) raised by CR2 (§10), the fragment's holes `?fN` and `?sN` kept as symbols, its location
  line 1. An object of no initializer has no region (its `:item` absent).
- Lowered, each candidate's map is rebuilt in the builder's key order and its command lowered by CR2 and printed as the
  builder prints it: the fragment's `pr-str` is the builder's, byte for byte, and the unit's printing is a fixpoint.
- The link stays C's builder's: fragment units are lowered to fragments and linked by `link-text`, as musl's are. The node
  program it gives is CR2's to raise.
- The first proof is C's own: the composed path's fragments of llvmi's lowered C (and musl's 1,330, the main host's), raised
  and lowered byte for byte.

### 13.6 The direct emission (slice 3)

`arbace.kernel.llvm` emits a module's fragment unit from its LLVM forms, with no C: each define a function, each SSA value a
frame slot (`place.set` where it is made, `place.get` where it is used: §10.3's rule that values are block-local and used
once holds by construction), each block a `cf.label`, a `br` a `cf.br`, a `phi` slot copies on the edges, an `alloca` bytes
of the frame, `getelementptr` byte offsets from the data layout, a global a static with its bytes, a call `core.call` of a
named function resolved at link. The fragment is linked with the layer's and musl's fragments (C's, unchanged: Q5).
The bar (Q6):
- **byte for byte**, with the composed path's fragment, what is LLVM's own: each static's size, alignment, read-only bit and
  bytes, and the functions' names, linkage and arities;
- **by runs**, the code: the slot numbers and the expression trees are the C builder's incidental choices, so the program is
  run by ci (CR2's lowering of the linked unit) and by CR3's evaluator, each run through llvmi's judge against the record and
  against the composed path's run.
A construct the emitter does not take refuses the module with a class (`:direct/CLASS`), counted; the module stays on the
composed path.

### 13.7 The questions for the user (ruled as recommended, (a) each: the user, 2026-12-16)

- **CR5-Q1. The target dialect.** (a) the flat dialect (the plan's row: LLVM's instructions are its machine; the composed
  path through the structured one is its judge); (b) the structured dialect (the lowering's C raises into it, but a direct
  emission must recompute C's semantics of that C); (c) an `llvm` dialect first, lowered by core passes. Recommended: (a);
  (c) when a second consumer of LLVM's operations comes (MLIR's `llvm` dialect, CR1's).
- **CR5-Q2. The translation unit and the link.** (a) a fragment unit (13.5), lowered to the C builder's fragment and linked by
  `link-text`; (b) the kernel's own linker now, its program equal to `link-text`'s; (c) no fragment: the module's part spliced
  into the composed path's linked unit, its numbering taken from it. Recommended: (a); (b) with CR12, which links machine
  code.
- **CR5-Q3. The licences, `undef` and `poison`.** (a) dropped as the C path drops them (wrapping arithmetic, zero), and counted
  per module; carried as attributes with CR3's checked mode (FL5 (a)'s condition: CR2's table and the evaluator taught them
  together); (b) carried now as attributes, which CR2's lowering refuses today (`attrs!`: a kind's exact keys). Recommended:
  (a).
- **CR5-Q4. Exceptions.** (a) the pending-flag protocol emitted as the lowering writes it (runtime calls, the flag tested
  after a call that may unwind); (b) core operations for `invoke`, `landingpad` and `resume`, lowered to the protocol by a
  pass. Recommended: (a); (b) when the core's calls have frames of their own (CR3's compiler).
- **CR5-Q5. The runtimes** (the layers `none.c.ae` and `eh.c.ae`, libsupc++, libstdc++, Rust's std, musl). (a) they stay the
  C path's fragments, linked as musl's are; (b) their IR through the direct emission too (cppi's and rsi's runtimes are hours:
  the main host's). Recommended: (a) now, (b) once the programs hold.
- **CR5-Q6. The direct emission's bar.** (a) 13.6's: byte for byte for what is LLVM's own, runs for the code; (b) byte for
  byte for everything (the C builder's slot numbers and trees imitated); (c) runs only. Recommended: (a).
- **CR5-Q7. The order and the scope.** (a) the composed path for all three; the direct emission for llvmi's modules that do
  not unwind; C++ and Rust after it, with their runtimes; (b) all three at once. Recommended: (a).
- **CR5-Q8. Where it lives.** (a) `arbace.kernel.llvm`, beside the lowering. The C path stays as the oracle (as ci is CR3's)
  until the records hold on the direct path and the user retires it; (b) the lowering changed in place. Recommended: (a).

### 13.8 As built (slices 2 to 4, 2026-12-16, branch core-cr5-1216)

The verbs (`bin/core-kernel`; their logic in `arbace.kernel.llvm`, `arbace.kernel.llvm.emit`, `arbace.kernel.llvm.cpp`,
`arbace.kernel.rust` and `bin/lib/core/llvm-*`), each with its numbers on the VM (stage 0, arm64; the x86_64 runs are the main
host's):
- **`llvm`, the composed path for llvmi** (§13.4): llvmi's modules lowered by `arbace.llvm.run lower-list` (the layer
  appended), the lowered C judged by cstruct linked with musl (`cstruct c --units` writes each passing program's node program
  and CR2's flat unit of it), the unit run by CR3's evaluator (`flatrun UNIT.core`, 40 s) and the node program by ci (`flatrun
  --nodes`, 10 s), each run through llvmi's own judge (`arbace.llvm.check judge`) against
  `test/llvm/check-eval-linux-amd64.edn` with llvmi's controls, and the two runs compared. On the VM, all of llvmi's corpora
  (ee 82, c-O0 81, c-O2 81, cpp 14, tx-O0 and tx-O2 152 each, the sample): 562 modules, 13 that unwind left to bin/llvmi
  (C++'s runtime linked); cstruct 549 of 549 linked with musl, the node program llvmi's byte for byte (708,121 operations;
  c-O0.run.builtin-stdc alone, 128,950 of them, at one thread, 192 s); the evaluator's run ci's for 549 of 549; llvmi's judge
  544 of 549 on each side, llvmi's controls rejected (8). The 5 (c-O0.synth.decl-type-specifiers, tx-O0.20080502-1,
  tx-O0.960513-1, tx-O0 and tx-O2 ieee.copysign2) fail llvmi's own check on the same host the same way, byte for byte: the
  record is x86_64's and the VM arm64, its run of the same node program another (long double and NaN-sign tests, the O0 builds
  computing at run time what O2's fold; the cause is llvmi's crop's to class). About 2.5 hours at 2 threads, peak 4.3 GB.
  (Queue 800, §13.9: for decl-type-specifiers the cause found is the lowering's x86_fp80 store, not the host; the 13 that
  unwind are now judged at the fragment level.)
- **The fragment unit** (§13.5; `fragment-raise`, `fragment-lower`, `fragment-judge`; the verb `arbace.kernel.llvm fragments`):
  all 175 of llvmi's lowered C modules byte for byte (C++'s 14 included; 273 s). Its judge holds the ids' creation order
  (`k/assign-ids` over the stripped forms, as §11's judge), a rule slice 4's control found missing.
- **`llvm-cpp`, cppi's programs at the fragment level**: cppi's 15 recorded programs and check-every-25's 67, clang's IR from
  the pinned packs cpp-ir-samples and cpp-ir-gxx-dg-run (6 that clang rejected counted no-ir), lowered by
  `arbace.cpp.run/lower-ll` and read as cppi's ci build reads them; cstruct by the fragment 76 of 76 (423,029 operations), the
  fragment unit 76 of 76 (an alias's function candidate, `[:k :weak :alias :fn :e :te]`, taken); about 18 minutes at 2 threads.
  `--linked RUNTIME-DIR` (the main host's): linked with the lowered runtime and musl as `arbace.cpp.run`'s build links them,
  the libraries loaded once a run (`link-libs`). In both linked modes CR2's judge on the whole linked program (its flat unit
  about ten times the node text) runs below `CSTRUCT_CR2_MAX` characters of node text (default 2,000,000); past it the
  verdict is `:equal`, the node program the C path's byte for byte (§13.4's claim) and its size in the reason. The linked run
  on the main host (x86_64, 63f215bbd, 6 GiB, 2 threads, 56 min): lowered 76 of 76; cstruct linked with the lowered runtime
  and musl 76 of 76, 73 `:pass` and 3 `:equal` (samples/io.cpp 7,755,713 characters, runtime/hello.cpp 8,032,250,
  runtime/library.cpp 12,137,797), 423,029 operations, 3,138 s; the fragment units 76 of 76, 309,614 operations, 231 s.
- **`llvm-rust`, rsi's programs at the fragment level**: samples 6 and synthetic 67, the packs' `x.ll` with Arbace's own
  allocator shims, lowered by `arbace.rust.run/lower-ll`, read as rsi's read-program reads them, x and the shim one unit;
  cstruct and the fragment unit 73 of 73: 68 on the VM (6 GiB), and the 5 programs of 3.4 to 7 MB of IR on the main host
  (x86_64, 12 GiB, one a process, 52392dba1: 1,708,758 operations, 5,052 s judging). `--linked RTLIB` links with
  `arbace.rust.run/libs` as rsi's ci route does.
- **`llvm-direct`, the direct emission** (§13.6; `arbace.kernel.llvm.emit`): each item written as ci's node command and
  raised by CR2 into §10's operations (valid by construction, judged by the fragment unit's judge anyway); the semantics the
  lowering's (`*ci*`: an iN held zero-extended, undef and poison zero, the licences dropped; `main` as `cx$main` under the
  pending check; the constructors' wrappers). On the C pack's 162 modules that do not unwind (c-O0, c-O2): 154 pass, 8
  refused. Each passing module is emitted, linked with the layer's and musl's fragments, judged by CR2, run by ci and by
  CR3's evaluator, each run passing llvmi's judge and equal to the composed path's run (status, output, error output); the
  bar byte for byte on all 154 (each static's size, alignment, read-only bit and bytes; each function's name, linkage and
  arity), no difference. 152 of them on the VM, about 16 s a module, one thread; the 2 of musl's tables (a linked program of
  6.3 MB, past the VM's `DIRECT_MAX_NODES`) on the main host (x86_64, f5912c770, `DIRECT_MAX_NODES` 10M, 10 GiB: 1,096
  operations, 1,363 s). Refused 8 by class: `direct/wide` 6 (x86_fp80, i128, i256), `direct/const` 1 (a vector constant),
  `direct/vector` 1.
- **`llvm-sample`** (slice 4; seconds, no Go build, no run): c-sample.c's fragment and c-O0.synth.decl-auto's composed fragment
  (the module taken from the C pack by its pin) through the fragment unit; the module emitted with no C, judged, linked,
  judged by CR2 and by the bar (17 objects, 2 functions). Its controls, each refused by the judge it names: a static's bytes
  changed in the unit (the lowering's byte for byte), an object's `:align` dropped (the lowering's refusal), two operations'
  ids swapped (the creation order), a hole renamed `?f0` to `?f1` (byte for byte), a static's byte changed in the emitted
  fragment and main's arity changed (the bar). An add emitted as sub is a row, not a control: every static judge holds it, as
  §13.6's bar intends (code is judged by runs: llvm-direct's, and CR3's add-sub mutation). MEASURED: 26 s, 1.8 GB.
- **The gate** (`test/gate/steps.edn`, the `core-kernel-llvm` chain, `:full`): `core-kernel-llvm-sample`, then the heavy
  `core-kernel-llvm`, `-llvm-direct`, `-llvm-cpp` and `-llvm-rust` (one process at a time, 12 GiB). The cstruct steps (§11)
  share one chain, `core-kernel-cstruct`, so their needs are waited on (chain-needs-test).

Left for later slices: x86_fp80, integers past 64 bits and vectors in the direct emission (taken: §13.9); C++ and Rust in the
direct emission (unwinding, their runtimes); Arbace's own front ends' IR (cppi's own route for the 6 programs clang rejects,
rsi's `--front own`); cstruct's peak on units of megabytes.

**Decisions (ruled as recommended, the user, 2026-12-16).**
- **668-cpp-1:** C++'s IR is clang's, from the pinned packs; the 6 programs clang rejects are counted no-ir (Arbace's own
  front end's route for them a follow-up).
- **668-rust-1:** Rust's IR is the packs' `x.ll` with Arbace's own allocator shims (`--front own` a follow-up).
- **668-rust-2:** the 5 programs past the VM's 6 GiB are left to the main host's memory; cstruct's peak is not reduced now.
- **668-direct-1:** the direct emission writes each item as ci's node command and CR2 raises it into §10's operations (no
  second raise by hand).
- **668-direct-2:** no pending check after calls (no unwinding in its scope); the main wrapper's and the constructors'
  wrappers' kept.
- **668-direct-3:** atomicrmw and cmpxchg as plain load, operation and store (ci switches threads only at calls).
- **668-direct-4:** a linked program past `DIRECT_MAX_NODES` is `:heavy`, counted with its bar checked, not judged.
- **668-direct-6:** x86_fp80, integers past 64 bits and vectors stay refused for a later slice (taken by queue 800: §13.9).
- **668-ctl-1:** an add emitted as sub is a sample row proved held by every static judge, not a refused control.
- **668-ctl-2:** `core-kernel-llvm-rust` runs one process at a time at 12 GiB.
- **The linked modes' cap:** CR2's judge of a whole linked program runs below `CSTRUCT_CR2_MAX`; past it the verdict is
  `:equal`, kept apart from `:pass` in every record and summary line, with the program's size.

### 13.9 As built: slice 4's leftovers (queue 800, 2026-12-18, branch core-cr5-rest-800-1218)

§13.8 left four things to a later slice: x86_fp80, integers past 64 bits and vectors in the direct emission (668-direct-6),
and the 13 modules that unwind, left to bin/llvmi. Each is now lowered onto the core or classed with its evidence. Numbers are
the VM's (stage 0, arm64).

**The cases, counted.** The emission alone (`arbace.kernel.llvm.emit/emit-module` over all 562 of llvmi's modules, base
df7ccf665 against this branch): before, 477 emitted, 70 refused, 2 threw, 13 unwind; after, 524 emitted, 25 refused, none
threw, 13 unwind. The 154 C-pack modules that already passed emit the same fragment, printed form for printed form, so their
runs and bars stand as §13.8 measured them. 47 modules emit that did not: the C pack's 8 below, and 39 of ee and tx (outside
llvm-direct's corpora: the main host's to run).
- **The C pack's 8** (llvm-direct's scope, §13.8's refused 8): `direct/wide` 6: c-O0.synth.decl-bitint-wide (i256, and a
  byval parameter), c-O0.synth.decl-type-specifiers, c-O0.synth.lib-math-builtins and c-O2.synth.lib-math-builtins
  (x86_fp80), c-O0.run.builtin-stdc (i256), c-O2.run.builtin-clear-padding (i128); `direct/const` 1: c-O2.run.builtin-stdc
  (a vector constant; also i575 and i576 and vector reductions); `direct/vector` 1: c-O2.run.ptr-sub-narrow. All 8 lowered.
  `bin/core-kernel llvm-direct --only` the 8 (282 s, one thread): 8 pass, none refused; the bar 8 of 8 byte for byte (103,130
  operations); each run, ci's and the evaluator's, passing llvmi's judge 8 of 8 (its controls rejected); each side's run the
  composed path's for 7 of 8, the eighth differing by its recorded class (c-O0.synth.decl-type-specifiers, below).
- **The 2 that threw**: ee.Interpreter.test-interp-target-ext-type (the lowering's size refusal of `(target "spirv.Event")`
  escaping) now refused `direct/type`; tx-O0.ieee.copysign2 (an x86_fp80 infinity converted to float) now emitted.
- **The 25 still refused**, none in the C pack, each with its class: `direct/va` 12 (va_start, va_arg: tx-O0 and tx-O2
  20071213-1, 931004-12, user-printf, va-arg-17, va-arg-4, tx-O2.20041214-1, ee.Interpreter.test-interp-variable-arguments),
  `direct/intrinsic` 5 (llvm.returnaddress: tx-O0 and tx-O2 20010122-1 and 20030811-1; llvm.usub.sat: tx-O2.pr80421),
  `direct/const` 3 (an address truncated by ptrtoint to i32 or i1: ee.MCJIT 2003-10-18-PHINode-ConstantExpr-CondCode-Failure,
  test-common-symbols-alignment, test-constantexpr), `direct/alias` 1 (ee.Interpreter.alias), `direct/datalayout` 1
  (ee.MCJIT.2008-06-05-APInt-OverAShr, 32-bit pointers), `direct/indirectbr` 1 (tx-O0.20041214-1), `direct/odd-int-mem` 1
  (cpp.samples.bitfields, an i24 in memory), `direct/type` 1 (above). They stay on the composed path.
- **The 13 that unwind**: ee.MCJIT.eh and eh-lg-pic; cpp.samples classes, coroutine, io and p1-first; cpp.runtime atomics,
  ctor-throw, hello, library, thread-throw, threads and uncaught. Their IR is llvmi's (not cppi's packs' `x.ll`: the module
  ids and paths differ), so llvm-cpp's rows do not cover them.

**What was lowered** (`arbace.kernel.llvm.emit`; every node kind already in `test/core/flat.edn`, no dialect change):
- **Integers past 64 bits** are crt's Wide at the container type the lowering's C gives them (`u128` up to 128 bits, `uN`
  rounded up to 64 bits past it), held in frame memory as the lowering holds an iN under `*ci*` (zero-extended); arithmetic,
  shifts, comparisons, casts and calls by crt's `w*` nodes (`wbin`, `wsh`, `wcmp`, `w2w`, `i2w`, `w2i`, `wcall`, `aw`, `pw`,
  `retw`), a signed operation through a sign-extended copy (`sN`). A load or store whose store size is not the container's
  goes through a zeroed temporary and copies the IR's store size. The intrinsics on them: smax, smin, umax, umin, abs, ctpop,
  ctlz and cttz (by 64-bit limbs), fshl, fshr, scmp and ucmp. Refused still (`direct/wide`): a switch on one (the lowering
  refuses it too) and with.overflow on one; neither is in the corpora.
- **x86_fp80** is crt's `q80` (x87's encoding, 16 bytes in memory, the IR's 10 stored): its constants from the IR's `0xK`
  hex, its decimals rounded to nearest even, and infinities and NaNs; arithmetic by `wbin` on `q80`, frem by `fmodl`, the
  math intrinsics by musl's `l` functions, conversions by `f2w`, `w2f`, `w2i` and `i2w`.
- **Vectors** are arrays of lanes in frame memory, laid out as the IR's memory (each lane its element's store size, an i1
  vector of at most 64 lanes packed into bits), each operation scalarized lane by lane as the lowering's LL5 does:
  arithmetic, comparisons, casts, bitcasts, select, insertelement, extractelement, shufflevector (an undefined lane of the
  mask taken as lane 0 of the first operand, as the lowering's shuffle-indices: poison, so any value), loads and stores,
  vector constants and splats, the reductions (add, mul, and, or, xor, smax, smin, umax, umin) and
  `llvm.experimental.cttz.elts`. A vector returned by a function stays refused (`direct/vector`; none in the corpora). An
  index past the vector (800-vec-2, the review's M1) is clamped into it, as LLVM's backend clamps
  (`clampDynamicVectorIndex`): a constant to lane n-1, a variable by `and n-1` when n is a power of two, else to n-1 when not
  below n; the result is poison either way (an extract any lane's value, an insert a poison vector), and no byte outside
  the vector's place is read or written.
- **byval parameters**: the caller passes `(am PTR SIZE)`, the callee copies it into its frame (`pm`) and its pointer is the
  copy's, aligned at the type's alignment or the attribute's `align N`, the larger (the review's L1: past the frame base's
  16, the copy copied again to an address rounded up, as an over-aligned alloca is; the review's byv2.ll now prints
  `al32_ 0` on ci and the evaluator, the composed path still 16).
- **The bar** reads a static whose initializer the C builder writes as a Wide constant's store (`wst TY ADDR (w TY TEXT)`:
  the value's bytes, wrapped to N bits, sign-filled for `sN`), as the composed path writes a long double's or an i128's.

**The fixture** `test/core/kernel/llvm-wide.ll` (x86_fp80, i128 to i256, vectors and byval in one module, written for this
slice): the base's emitter refuses it (`direct/wide`). `llvm-sample` gains three rows (its composed fragment byte for byte,
its direct unit judged and linked, the bar on its 7 objects and 9 functions) and two controls (`wide-static-byte`: the
x86_fp80 static's exponent changed in the emitted fragment, refused by the bar; `wide-image`: the composed fragment's long
double initializer changed, refused by the bar's reading of `wst`): 11 rows before, 16 after, 41 s. `llvm-direct` runs it on
ci, on CR3's evaluator and by the composed path, each run's output its header's four lines (LLVM's semantics) with an empty
error output; the composed run's `2.625 0 1` (below) held by its row in `llvm-direct-differs.edn` with its run recorded.
`test/core/kernel/llvm-vidx.ll` (the review's M1: indices past the vector, a variable one at -1, 4, 5 and 10^9 over 4 and 3
lanes, constant ones at 5 and 7, in-range ones beside them) prints only what LLVM defines: the unrelated vectors beside the
poisoned ones, the in-range lanes and a guard's select that drops a speculated extract. `llvm-direct` runs it on ci and the
evaluator only: the composed path faults on it the same way (arbace.cpp.lower's LL5 indexes unclamped: main's after-tag
item 10). On 39eebd08d's emitter both runs fail (status 139, `keep 1 2 3 99` first: lane 3 of the unrelated vector
written); after, both print its header's seven lines.

**The composed path's x86_fp80 store** (evidence for c-O0.synth.decl-type-specifiers, one of §13.8's 5): the direct
emission's run prints lli's recorded output (`test/llvm/ref-lli23.edn`: stdout 5bfda48d, 202 bytes), the composed program's
another (d76c1c0f, 200 bytes): its line 20 `(double)ld = 0` for `3.5`. The cause is `arbace.cpp.lower`'s x86_fp80 store
under `*ci*` (small-tails, 2026-11-21): it writes the long double and then two zero bytes at offset 8, a rule written for
CS35's binary64 long double; ci's long double is x87's in 16 bytes (`c/target/abi.edn`, LDBL p 64), its sign and exponent in
bytes 8 and 9, which the rule zeroes. The fixture shows it alone: a stored 3.5 read back prints 0 on the composed path.
llvm-direct counts this difference by its class and the composed run recorded (`test/core/kernel/llvm-direct-differs.edn`,
`:composed-fp80-store`, the composed run's status and digests: `0 d76c1c0f… 200`, the review's L2) and fails on any other,
another composed run of the module included; a recorded module or fixture whose runs are now equal passes, named "FIXED
UPSTREAM", its row to remove. The x86_64 record passes this module, so the main host's composed run is to be confirmed (it may run
another C target or predate the x87 long double).
**Already fixed on main** (the main session, 2026-12-18): queue 671's f6a3d21d3 (2026-12-16, "llvmi's x86_fp80 store and
bitcast for ci's q80 long double") replaced the rule: main's `arbace/cpp/lower.ae` writes an x86_fp80's 10 bytes by
`__builtin_memcpy` under `*ci*`, its comment naming this bug. It is not in this branch's base (df7ccf665, the CR5 line), which
keeps the old rule. So no records move and no follow-up is owed: the row of `llvm-direct-differs.edn` holds only until the CR5
line takes main, when decl-type-specifiers' composed run prints `3.5` and the row is retired (the merge plan's CR5 step).

**The 13 that unwind, judged at the fragment level.** `bin/core-kernel llvm` takes llvmi's lowered C for them (the lowering
`arbace.llvm.run lower-list` writes, C++'s check route) and judges it as llvm-cpp judges cppi's programs (`arbace.kernel.llvm.cpp
judge`, which now takes an already lowered `.c`): cstruct by the fragment 13 of 13 (319,085 operations, 347 s) and the
fragment unit 13 of 13 (237,831 operations, 139 s), at one thread (at two, cpp.runtime.library's 1.7 MB of C ran out of
6 GiB), peak 6.3 GB, 8 minutes. `--linked RTLIB` links them with C++'s lowered runtime and musl instead (the main host's:
bin/cppi runtime-ci's library, 10 to 20 minutes and 11 GiB to build). Their runs stay bin/llvmi's (its eh link with that
runtime), counted and not run here; their direct emission stays refused (CR5-Q4's protocol is not emitted).

**Decisions.** 800-wide-1, 800-f80-1, 800-vec-1 and 800-eh-1: ruled (the user, 2026-12-18), as recommended. 800-vec-2: the
main session's ruling on the review (2026-12-18). 800-ld-1: carried (the main session, 2026-12-18): retired at the merge with
f6a3d21d3 (the merge's mechanics, not a design choice).
- **800-wide-1. Integers past 64 bits.** (a) crt's Wide at the lowering's container type, in frame memory, by crt's `w*`
  nodes; (b) 64-bit limbs in I slots, the carries and products written by the emitter; (c) stay refused. Recommended and
  built: (a), the arithmetic the composed program's node program runs, so the two runs compare one arithmetic.
- **800-f80-1. x86_fp80.** (a) crt's `q80`, x87's encoding, the IR's 10 bytes stored; (b) as double (CS35's former rule),
  losing the 11 bits and lli's output. Built: (a).
- **800-vec-1. Vectors.** (a) arrays of lanes in frame memory, scalarized, no dialect change; (b) vector types and operations
  in the flat dialect (dialects append-only: new ops, their lowering to ci). Built: (a); (b) when a target wants SIMD.
- **800-vec-2. An index past the vector** (the review's M1). LLVM's result is poison and nothing is written: (a) the index
  clamped into the vector (`and n-1`, else the smaller of the index and n-1; a constant to n-1), every access inside the
  vector's place, the result poison anyway; (b) a bounds test choosing between the lane's access and a poison value (zero),
  a branch or select per access; (c) recorded as a divergence by its class. Built: (a), LLVM's backend's own choice and the
  cheapest; the composed path's same fault is main's (after-tag item 10).
- **800-eh-1. The 13 that unwind.** (a) judged at the fragment level from llvmi's own lowered C, linked with C++'s runtime
  under `--linked`, their runs llvmi's; (b) the direct emission of CR5-Q4's protocol, linked with C++'s lowered runtime
  (the main host's build); (c) counted only, as before. Built: (a); (b) the next slice's, with C++ and Rust in the direct
  emission.
- **800-ld-1. A run that differs by the composed path's own failure.** (a) recorded with its class, the composed run (status
  and digests) and evidence in `test/core/kernel/llvm-direct-differs.edn`, any other difference failing the step, a recorded
  one now equal passing as "FIXED UPSTREAM" (the fixture's header holds LLVM's value, so the merge breaks nothing); (b) the lowering's store fixed (drop the
  two zero bytes at offset 8 under `*ci*`), which changes llvmi's lowering and so its records per test, outside this slice.
  Built: (a), until the merge with main: (b) is already main's, queue 671's f6a3d21d3 (above), so the row is retired at the
  merge and nothing is owed to llvmi's crop.

**For the main host**: llvm-direct over the C pack's 162 (154 emit as before; the 8 measured here on the VM), llvm over all
of llvmi's corpora (the 13 at the fragment level, and `--linked` with C++'s runtime), the 39 newly emitted ee and tx modules
through the direct emission's runs (outside llvm-direct's corpora today), and the x86_64 confirmation of decl-type-specifiers'
composed run. The review's fixes (800-vec-2's clamp, byval's alignment) move no module's fragment: the C pack's 162 and the
39 emit the same fragments as 39eebd08d's emitter, printed form for printed form (no variable or out-of-range vector index,
no byval aligned past 16 among them), so their runs stand; only the fixtures moved.

### 13.10 As built: the exception protocol in the direct emission (queue 820, 2026-12-19, branch cr5-eh-820-1219)

CR5-Q4 (a), as ruled (the user, 2026-12-16): the pending-flag protocol emitted as the lowering writes it, so that the modules
that unwind (800-eh-1 (b)) are emitted directly too. Numbers are the VM's (stage 0, arm64).

**What is emitted** (`arbace.kernel.llvm.emit`), only in a module that unwinds (`unwinds?`, arbace.llvm.run's test: a
personality, or an invoke, a landingpad or a resume anywhere): every other module emits as before (820-eh-1).
- **A call that may unwind** (the lowering's `may-unwind?`: neither the call's attributes nor its callee's, their groups
  resolved, say `nounwind`; not an intrinsic, not inline assembly) is followed by the flag's test, `(when (ld "i32" cx$pending)
  (do DUMMY))`. DUMMY is the lowering's `cx$z` return, a zero of the result's class: `(ret)`, `(reti (i 0))`, `(retf (f 0))`,
  `(retw (w TY "0"))`, or an aggregate's zeroed frame place returned by `retm`.
- **invoke** is its call, then `(when PENDING (do UNWIND-EDGE) (do NORMAL-EDGE))`, each edge with its phis' copies (a phi on a
  landing pad's edges included). An invoke of a callee that cannot unwind takes its normal edge alone, as the lowering's.
- **landingpad** writes its value's two fields (its type must be `{ptr, i32}`, else `direct/unwind`):
  - field 0 is `cx$exception()`;
  - field 1 is the selector. Its clauses are asked in order and lazily, as an `if` chain:
    - a catch asks `cx$catches(TI)` (null for `catch (...)`), giving the type's number;
    - a filter gives -1 unless `cx$spec_catches` takes one of its types (each asked in order until one does);
    - when nothing matches, the value is 0 with a cleanup, else no match (-2147483647), which returns the dummy at once with
      the flag still set.
  - Then the flag is lowered.
  - The type numbers are the lowering's: per module, on first use, a landing pad's clauses last first. `llvm.eh.typeid.for`
    is the type's number.
- **resume** is `cx$resume(field 0)`, then the dummy return.
- **The personality:** C++'s (`__gxx_personality_v0`, `__gcc_personality_v0`) is taken and emits no code (the matching is the
  runtime's). Any other is refused `direct/personality`, as llvmi links C++'s runtime alone.
- **A function that restores the stack** (`llvm.stackrestore`) is refused `direct/unwind` in a module that unwinds. Its
  chain's `cx$dyn_alloc` belongs to the personality-free layer, which neither eh.c.ae nor C++'s runtime defines. None of the
  13 has one.
- **The rest is as before:** the C `main` and the constructors' wrappers already test the flag (`cx$uncaught`), and
  `pthread_create`, `atexit`, `at_quick_exit` and `__cxa_atexit` are renamed to the layer's.

**The link.** A module that unwinds links the protocol's layer, `arbace/cpp/rt/eh.c.ae` (its C read and built as the
personality-free layer is: C's fragment, CR5-Q5 (a)), in place of `none.c.ae`, with musl (820-eh-2).
- **When it names what only C++'s lowered runtime defines** (a name neither the module, the layer nor musl defines:
  `__cxa_throw`, a `type_info`, libstdc++'s), it is `unit` (820-eh-3): its fragment unit is judged and its bar checked against
  the composed path's fragment (C++'s check route, `*ci*` false, as llvmi lowers a module that unwinds), and it is counted.
  Only C++'s runtime's names may stay unresolved: Itanium's mangled names (`_Z`), `__cxa_`, `__gxx_`, `_Unwind_`,
  `__dynamic_cast` (libsupc++'s dyncast.cc; cpp.runtime.hello names it) and `__gcc_personality_v0`. A module
  that leaves any other name unresolved `fail`s, with the names given (820's review, L1; 820-eh-3 (c)).
- **Its link and runs are `bin/core-kernel llvm --linked RTLIB`'s:**
  - the fragment is linked with C++'s lowered runtime and musl as `arbace.cpp.run`'s build-linked-prebuilt links a program
    (the libraries' closure, the runtime's constructors called by an `_init` unit, the C++ libraries pruned);
  - CR2's judge and the flat unit run only below `DIRECT_MAX_NODES` (820-eh-6);
  - it is run on ci, and on CR3's evaluator where it has a flat unit, each run through llvmi's judge against
    `test/llvm/check-eval-linux-amd64.edn`;
  - this mode is UNTESTED on the VM, which has no lowered runtime.
- **The composed run** of a module that links the layer (the fixtures): its C, C++'s check route, linked with the layer as a
  unit of its own and musl.

**The fixtures** `test/core/kernel/llvm-eh-catch.ll`, `-cleanup.ll`, `-nested.ll` and `-rethrow.ll`, and after 820's review
`-filter.ll`, `-clauses.ll`, `-calls.ll` and `-rets.ll` (the review's probes, adopted). They are Arbace's own IR. Each module
carries a small Itanium ABI in IR, as little as eh.c.ae's layer asks (820-eh-4):
- `__cxa_allocate_exception` and `__cxa_throw` (libsupc++'s header layout, the class `GNUCC++\0`, `_Unwind_RaiseException`);
- `__cxa_begin_catch`, `__cxa_end_catch`, and `__cxa_rethrow` (`_Unwind_Resume_or_Rethrow`);
- `std::terminate`, and `type_info`s whose vtable's slot 4, `__do_catch`, takes its own type alone (and in the four adopted,
  a Base that also takes A).
- `__cxa_throw` and `__cxa_rethrow` end as libsupc++'s do: gcc-15.2.0/libstdc++-v3/libsupc++/eh_throw.cc, functions
  `__cxa_throw` and `__cxa_rethrow`, from test/cpp/corpora.edn's pinned `:gcc-15.2.0` tarball. A raise that returns begins a
  catch and calls `std::terminate`. The C++ runtime's own throw relies on the test after the raise, so a missing test there
  prints `terminate` (status 3), as it would with libsupc++. Before the review they returned instead, which hid it (820's
  review, M2).

The constructs:
- **catch:** an invoke whose callee returns, then one that throws, into a landing pad whose first clause misses and whose
  second takes it; phis on both edges, and the selector against `llvm.eh.typeid.for`.
- **cleanup:** a cleanup with a catch clause that misses (selector 0), then resume of a value rebuilt by insertvalue (clang's
  shape).
- **nested:** a plain call that returns at the flag's test (its dummy unseen here), a landing pad that does not take the
  exception passing it on, and an invoke inside a handler caught by a second landing pad.
- **rethrow:** `catch (...)`, `__cxa_rethrow` invoked into a cleanup pad that ends the catch and resumes.
- **filter:** filters that reject, admit with a cleanup, admit before a catch, are empty, follow a missing catch, and admit
  with no cleanup (the exception passed on).
- **clauses:** a cleanup with several catches, the clauses' order (two that take the exception: the first wins), an upcast
  (Base takes A), a typeid asked before any landing pad names its type, and three frames with cleanups in two.
- **calls:** `may-unwind?`'s cases: a callee or a call site nounwind by an attribute group, indirect invokes and calls, an
  invoke of a nounwind callee while the flag is set, an empty inline asm, and a throw whose raise is an external call.
- **rets:** the dummy return of every result class (a struct, a small struct, an array, i128, i256, double, float, ptr,
  x86_fp80, i1, i16), each seen through a call site marked nounwind.

How they are run and judged:
- `llvm-direct` runs each on ci, on CR3's evaluator and by the composed path. Each run's status is 0, its error output empty,
  and its output its header's lines.
- The base, e5d00a606, refuses all eight: the first four `direct/unwind` (a personality), the four adopted
  `direct/intrinsic` (`llvm.eh.typeid.for`, met before any personality).
- **The controls** (`DIRECT_EH_MUTANT`, the emitter's `*eh-mutant*`, 820-eh-5), each run on ci and the evaluator, each
  required to fail:
  - `no-flag-test` (no test after a call; an invoke always takes its normal edge) on catch and nested: status 3, `terminate`
    (the raise's return reaches libsupc++'s tail; before the tails, status 132, the `unreachable` after the thrower reached);
  - `drop-cleanup` (a landing pad's cleanup clause dropped) on cleanup and rethrow: the cleanup's line is missing;
  - after 820's review (M1), `filter-admits` (a filter never rejects) on filter: status 3, `terminate` (f-reject's exception admitted, passed on and never caught);
  - `reverse-clauses` (a landing pad's clauses asked last first) on clauses: status 0, but `m(A): type A` for `type Base` and `m-order(A): type Base` for `type A`;
  - `externals-nounwind` (a call of a function the module only declares taken as nounwind) on calls and catch:
    status 3, `terminate`, on both. With the fixtures' former `__cxa_throw` (a `ret void` after the raise), catch and nested
    passed this mutant on all three sides (rerun here), which is what M2 named.
- Only the control loop sets `DIRECT_EH_MUTANT`. llvm-direct and `bin/core-kernel llvm` unset it first, so an exported one
  never reaches the corpus's emission or the fixtures' (820's review, L2).

**The 13 that unwind.** Emitted, their units judged and their bars checked (`bin/core-kernel llvm --only` the 13, the VM,
one thread): 12 `unit`, each unit judged byte for byte (62,589 operations in all; cpp.runtime.hello's 22,113 the largest, 21
s) and each bar byte for byte against the composed path's fragment; 62 s. Beside them, at the fragment level, cstruct passed
13 of 13 and the fragment units 13 of 13, as in §13.9. cpp.runtime.library is refused `direct/intrinsic`: `llvm.frexp` and `llvm.is.fpclass` on float, double and x86_fp80. These
are intrinsics outside Q4 (a) that the lowering has and the emitter does not yet (820-eh-7). It stays on the composed path.
Their runs are the main host's (`--linked`).

**Nothing else moved.** Proved by the emission alone (`emit-module` over all 562 of llvmi's modules, the base's emitter loaded
in the same process against this branch's): the 549 modules that do not unwind emit the same fragment, printed form for printed
form (their items' command texts included), and the 25 refusals keep their classes. The 13 now emit (12) or are refused by
their class (1). So no C-pack fragment moves, and §13.8's and §13.9's runs and bars stand.

**Decisions** (ruled as built, the user, 2026-12-19: 820-eh-1..7 as recommended, 820-eh-3 with (c)):
- **820-eh-1. Where the protocol is emitted.** (a) Only in a module that unwinds. (b) In every module, as the lowering writes
  it: a test after every call that may unwind, which would move every C module's fragment and 668-direct-2's ruling. Built:
  (a). A module that does not unwind never raises the flag, so its tests are never taken.
- **820-eh-2. The layer of a module that unwinds.** (a) eh.c.ae's fragment, linked whole in place of none.c.ae when the module
  links without C++'s runtime; C++'s runtime's own copy when it links with it. (b) eh.c.ae for every module. Built: (a).
- **820-eh-3. A module that names C++'s runtime, with no runtime.** (a) `unit`: its unit is judged and its bar checked, and
  it is counted, not linked. (b) Linked anyway with the names undefined, so its run fails at the first call. Built: (a). Added
  after 820's review (L1): (c) `unit` only when every name left unresolved is C++'s runtime's (`_Z`, `__cxa_`, `__gxx_`,
  `_Unwind_`, `__dynamic_cast`, `__gcc_personality_v0`), any other `fail` with its names. Built: (a) with (c). Without (c), a module's own missing function would pass as
  "names C++'s runtime".
- **820-eh-4. The fixtures' runtime.** (a) Each fixture carries a small Itanium ABI in IR, so the protocol runs on the VM
  with eh.c.ae and musl alone. (b) Fixtures linked with C++'s lowered runtime only (the main host's). Built: (a).
- **820-eh-5. The controls' mutants.** (a) A dynamic var of the emitter (`*eh-mutant*`), bound by the verb from
  `DIRECT_EH_MUTANT` and never by a check that records. (b) The emitted text edited after emission. Built: (a), because the
  mutant is the rule's own code path.
- **820-eh-6. A program linked with C++'s runtime past `DIRECT_MAX_NODES`.** (a) It passes with its node program: ci's run
  only, CR2's judge and the evaluator's run not taken, named in its reason. (b) It is `heavy` and not run, as a C program
  past the cap is. Built: (a), so that every linked module has a run.
- **820-eh-7. cpp.runtime.library's intrinsics.** (a) Refused by their class, the module left on the composed path. (b)
  `llvm.frexp` and `llvm.is.fpclass` emitted (the latter on x86_fp80 by q80's bits). Built: (a); (b) is the direct emission's
  next intrinsics, outside Q4 (a).

**For the main host:**
- `bin/core-kernel llvm` over all corpora;
- `bin/core-kernel llvm --linked RTLIB`, with C++'s lowered runtime: the 13's composed fragments linked, and the direct
  emission's 12 linked and run;
- `llvm-direct` over the C pack's 162 (their fragments unchanged);
- the 39 ee and tx modules' runs.

### 13.11 As built: three correctness fixes (queue 833, 2026-12-19, branch llvm-fixes-833-1219; after-tag 44, 46 and 47)

Three defects found by 820 and its review, each with a fixture that fails on the base (390f780ff) and passes here, and a mutant
of the fix that the fixture's judge catches.

**44. The bar keys both sides by the builder's C name.** The direct emitter keys an external global by its asm name (`ti.A`, the
name the link resolves), and C's builder keys it by the C name the lowering gives it (`g$ti$_A`, its asm label kept). The bar
then saw `object "ti.A": only the direct emission's` beside `object "g$ti$_A": only the composed path's`, and a relocation to
it differed in name only. `emit-module` gives its fragment the metadata `:c-keys`, each module name the emitter keys by its asm
name mapped to the C name `c-name` gives it (the lowering's `c-global-name`); `direct-side` carries it to the fragment read
back, and `bar` takes a direct key through it, in the candidates' keys and in the images' relocations. The emitter's keys, and
so its link, are unchanged. 820's fixtures name their type infos `@ti.A` ... `@ti.Base` again (the renaming around 44 undone).
- **The fixture:** test/core/kernel/llvm-dotted.ll, a dotted global, a dotted function and a private dotted one, with two
  objects of relocations to them. On the base, the bar's 8 problems; here, 9 objects and 3 functions byte for byte
  (`bin/core-kernel llvm-sample`'s row), and its runs on ci, the evaluator and the composed path its header's
  (`bin/core-kernel llvm-direct`).
- **The control** (llvm-sample's `dotted-c-keys`): the fragment's `:c-keys` dropped, the bar refuses
  (`object "ti.A": only the direct emission's`, ...).

**46. An invoke that cannot unwind takes its normal edge on the composed path.** arbace/cpp/lower.ae's `call-stmts` returned
an intrinsic's statements, and nothing for an empty asm, before an `invoke`'s edges, so `invoke void @llvm.donothing() to label
%ok unwind label %lp` fell into the next block. Both branches now end with the normal edge (its phi copies, then the goto), as
the direct emission's `invoke-stmts` does. The lowering is llvmi's, cppi's, rsi's and the MLIR runner's: no module of llvmi's
562, of cppi's 78 IR files on the VM, nor of rsi's 120 (/root/arbace-mac/.tmp/rsi/std-sgn/ir/, whose 12 invokes are all of
non-empty inline asm, refused `:inline-asm` before and after) invokes an intrinsic or an empty asm, so no record moves.
- **The fixture:** test/core/kernel/llvm-donothing.ll, an invoke of `llvm.donothing` and one of an empty asm, each with a phi
  on its normal block, which is not the next. On the base the composed run faults in `cx$match` (status 139); here it prints its
  header on all three sides.

**47. The direct emission's link refuses a function nothing defines.** C's link gives an undefined function an id that faults
only when called, so CR2's judge held such a program. `direct-side` now asks, for a module that does not unwind, which of its
functions neither it, its layer, musl nor ci's natives define (ci's natives: the lowering's `builtin-externals`,
`__atomic_is_lock_free`; since queue 837 the builder's `ci-natives`, §13.12), and refuses the module by their names: `direct/unresolved: the link: N functions that neither the
module, the layer, musl nor ci's natives define (NAMES)`. A module that unwinds keeps §13.10's rule (`unit` or a `fail`, 820-eh-3
(c)).
- **Functions only.** An undefined external object still links as a zero static of its type's size (833's review, L2: a load of
  it reads 0, where lli refuses the module). No module of llvmi's 562 has one. That is after-tag 76, not fixed here.
- **The record,** test/core/kernel/llvm-direct-unresolved.edn (test/c/link-unresolved.edn since queue 837, §13.12),
  `[ID NAME CLASS EVIDENCE]`, read strictly: a row of another shape,
  a blank evidence or two rows of one ID and NAME stop the run (833's review, L1).
  - A row of class `:refused` expects the refusal. A module is refused only when its unresolved functions are exactly its
    `:refused` rows' names; any other set is a `fail` of the step, `direct/unresolved, not as ... records`, naming the
    functions and the rows (833's review, M1: a rule that refuses too much, ci's natives or a musl name lost, or a row dropped,
    turned passing modules into refusals and left the step green).
  - A row of any other class takes its function: the module links and runs.
  - A row whose module ran and left no such function unresolved is stale: the verb names it, `STALE ID NAME: ... row to
    remove`, as llvm-direct-differs.edn's rows are named when fixed upstream (after-tag 78, retired here).
- **The fixture:** test/core/kernel/llvm-undef.ll, main calling `not_defined_anywhere`, `__atomic_is_lock_free` and `puts` on a
  path its run never takes, and an extern_weak function behind a test of its address. The base passes it (its runs fault at the
  weak call). Here `bin/core-kernel llvm-sample` requires the refusal naming exactly `not_defined_anywhere weak_absent`, its two
  `:refused` rows: a native or a musl function named too fails the row.
- **The corpora:** of llvmi's 562 modules, the 536 the emitter takes, the 524 that do not unwind name three such functions, in
  four modules. `__atomic_is_lock_free` (c-O0 and c-O2's run.builtin-lockfree) is ci's native, so it resolves. `link_error`
  (tx-O0.ieee.fp-cmp-7, gcc's torture idiom at -O0) is refused, recorded `:refused`, as lli refuses it (its recorded run: "JIT
  session error: Symbols not found: [ link_error ]"). `__muldc3` (c-O0.synth.decl-complex, compiler-rt's complex multiply,
  reached only when an inline product is NaN) is recorded `:compiler-rt-uncalled`, and the module still links and runs.

**Decisions** (built as recommended, for the user; not ruled):
- **833-1. Where 44's one key lives.** (a) The bar maps the direct side's asm-name keys to the builder's C names, the emitter's
  link names unchanged. (b) The emitter keys by the C name, as the composed program does: the bar is then equal by
  construction, but the direct program's link names stop being LLVM's (a name the lowering escapes, `__atomic_*` or one
  starting `cx`, would no longer meet musl's or ci's definition). **Recommended and built: (a).**
- **833-2. What the link does with a function nothing defines.** (a) The module is refused by its class, `direct/unresolved`,
  with the names, and stays on the composed path, counted, as recorded (`:refused` rows; any other refusal fails the step):
  LLVM's own link refuses it. (b) A `fail` of the step for every such module, as 820-eh-3 (c)'s names in a module that unwinds.
  (c) A refusal in C's `link-text` itself, for every crop: it would move C's records (gcc's torture programs that name
  `link_error` and other functions their runs never call). **Recommended and built: (a).**
- **833-3. A function the platform's compiler runtime defines, never called.** (a) Recorded per module in
  test/core/kernel/llvm-direct-unresolved.edn, `[ID NAME CLASS EVIDENCE]`; the module links and its runs are judged as before.
  (b) Refused like any other (c-O0.synth.decl-complex leaves the 162's passes). (c) compiler-rt's complex arithmetic
  (`__muldc3`, `__divdc3`, ...) defined in the layer, by gcc's formulas. **Recommended and built: (a)**; (c) would retire the
  row.
- **833-4. ci's natives in the link's view.** (a) The lowering's `builtin-externals` (made public), the one set of declared
  functions the lowering already routes to ci's natives. (b) ci's whole native table (go/arbace/ci/builtins.ae), which no
  tool reads today. **Recommended and built: (a).**
- **833-5. An unresolved extern_weak function** (833's review, L3). LLVM links it as null and runs: a test of its address skips
  the call. C's link gives it a callable id, so on both paths the test passes and the call faults (`undefined function`).
  (a) Refused with the other names, `direct/unresolved`, recorded like them. (b) Linked as null in the direct link, as LLVM
  does, and run (after-tag 75): the program then passes. **Recommended and built: (a)** until (b) is built; (b) is the faithful
  one.

**For the main host:**
- `bin/core-kernel llvm` over all corpora;
- `bin/core-kernel llvm-direct` over the C pack's 162 (decl-complex still passes; nothing else moves) and `--corpus
  ee,tx-O0,tx-O2 --only` the 39 (tx-O0.ieee.fp-cmp-7, if among them, refused as recorded);
- lower.ae is shared: `bin/llvmi check`, `bin/cppi check`, `bin/rsi check` (or `bin/core-kernel llvm-cpp` and `llvm-rust`);
- the oracle tier: lli on llvm-dotted.ll and llvm-donothing.ll (their headers' lines); lli on llvm-undef.ll and 833's review's
  addr47.ll and obj47.ll ("Symbols not found" for not_defined_anywhere, only_addr and ext_obj, none for weak_absent); `llvm-as`
  or `opt -passes=verify` on the three new fixtures.

### 13.12 As built: C's link refuses a function nothing defines (queue 837, 2026-12-20, branch c-link-undef-837-1219; after-tag 82)

C's `link-text` gave an undefined function an id, and ci resolved it by name at its first call: a native, else the fault
`undefined function NAME`. So a program that names a function nothing defines linked, and failed only if it made the call. 833
refused such a module on LLVM's direct path (§13.11, 47). C's link now refuses it too, by the same rule, the same natives and
the same table, so the two paths agree.

**What "called" means on each path** (the investigation asked first):
- **The direct emission** (`direct-side`): the names in the module's fragment's function references (`:fns`). These are a call by
  name (call, invoke), an address taken (a `ptr @f` operand, or one in an initializer), and an extern_weak function's address test
  and call. A declaration no instruction uses names nothing. A call through a pointer names nothing. Only the module's own
  references are asked: not the layer's, not musl's.
- **C's link** (the composed path, `bin/ci check`, llvmi's check, the kernel's C runs: a program linked under its id): the
  names in the function references of what gcc -O0 keeps of the program's own units (`arbace.c.build/kept-refs`, 837's review,
  M2; queue 869): each unit's functions of external linkage, its static functions, called or not, its objects' initializers,
  and what those reach of the functions gcc emits only when reached (below). The references are the builder's `fn-id`s: a
  call by name, an address taken, a weak declaration's reference, an alias's target. A declaration nothing
  uses names nothing; a call through a pointer names nothing. musl's own references are not asked. musl leaves some functions undefined (`__libc_calloc`, which atexit.c calls past 32
  handlers), and only paths these programs never take call them.
- **The static functions gcc -O0 emits** (queue 869, read in gcc 15.2's source and seen in its output, test/c/static-kept/README.md:
  s01, a plain static function nothing calls, is in the object, and the link fails on its undefined `roundeven`; s02, the same
  function `static inline`, is not, and the program links). Without optimization, `finalize_function` (gcc/cgraphunit.cc:488-501)
  forces out every function but one that is `inline`, `always_inline`, nested, comdat or external. So:
  - a plain static function is kept, called or not, `unused` or not;
  - a static function declared `inline` or `always_inline` is kept only when something kept reaches it, by a call or an address.
    Either word counts on a declaration up to the definition, not after it (`merge_decls`, gcc/c/c-decl.cc:2975-3000);
  - a constructor, a destructor and a `used` function are kept though `inline` (`needed_p`, gcc/cgraphunit.cc:240-275), whichever
    declaration says so;
  - a nested function is kept only when its enclosing function, kept, reaches it. Its calls stand in its parent's item, so the
    candidate lists those that only unreached nested functions make (`:unreached`), and kept-refs leaves them out.
  - but a nested constructor or destructor of the default priority (none given, or 65535) is emitted with its enclosing
    function, called or not (869's review; gcc 15.2's runs on the main host, 2026-12-20: inside an uncalled plain static
    function too, not inside an uncalled inline one; with another priority gcc emits none of it), and so is a `used` one
    (gcc/cgraphunit.cc:840, read, not run): `nested-kept`;
  - a static function declared, reached and never defined is an undefined symbol (gcc/c/c-decl.cc:13586: "used but never
    defined" is a pedwarn, and the object calls it), so the link names it (869's review).

  The builder marks the second kind `:inline true` in the fragment (`static-lazy`), and the kernel's fragment unit carries the
  mark (it refuses a function with nested functions, its item several commands). A `__builtin_roundeven` (and its f and l) that nothing defines is a reference to `roundeven`, as gcc calls it
  (`builtin-calls`); no other unimplemented builtin is named by this link (§14 of doc/c/SPEC.md).
- **Where they differ:**
  - **What each path folds.** Each path names what its own code still calls. C's builder folds some constant conditions: of the
    nine torture programs gcc links that name `link_error`, ci's builder keeps the call in two. clang -O0 folds others. The rule
    is the same; the code it reads is each path's. Inside a kept function, C's link still counts a call gcc -O0 drops as dead
    code: `if (0) nowhere();` and a call after `return` are refused (837's review, M2, the probes dead-if0.c and
    dead-after-return.c, which the base linked). gcc's verdicts on them are owed to the oracle tier. Folding them is 837-2 (c).
    Since queue 880 (decision 86, the user 2026-12-20: drop what gcc 15.2 drops at -O0, and only that) C's link counts no
    reference of code gcc -O0 drops, by gcc's table of 92 programs (doc/c/SPEC.md §7.8, "Dead code and the link"): both probes,
    medce-1.c and 20030330-1.c link again; the direct path is unchanged.
  - **The unreached inline function** (837's review, M2; queue 869): the direct path counts every function of the module's
    fragment; C's link leaves out a static inline function nothing kept reaches. A module's IR has no `inline` for it to read
    (the lowered C declares an internal function plain static), so the two agree on every internal function a module holds.
  - **An inline definition of external linkage** that gcc emits no body of (C99's without `extern`, `gnu_inline`'s) still counts
    here as any external function does; queue 854's `inline-only` is that rule (the merge note below).
  - **"Defined".** The direct path asks musl's index by name (`:by-name`). C's link asks the linked program's text: a `code`,
    `native` or `mcode` command for the name's id, or a `fnalias` whose chain of targets ends at one (837's review, L1: an
    alias of an undefined function linked and faulted with 139, where gcc refuses it at compile time). This is the same set,
    since musl's closure links each name the index holds.
  - **The lowered C** may name what the IR does not: the lowering's helpers, libm's functions for intrinsics. The layer or musl
    defines each of them.
  - **The exceptions.** The direct path reads the module's rows itself: the `:refused` rows exactly, the others taken. C's link
    takes only the rows whose class is not `:refused`, and only under the program's id (`arbace.c.runtime/*link-id*`). It
    refuses every other name. Its refusals show in the crops' records, not in the table. A row is stale when its program does
    not leave its function unresolved: C's link refuses the program naming the row, and llvm-direct fails naming it (`STALE`;
    837's review, L2), so each judge that links a row's program catches it.
  - **A module that unwinds.** On the direct path, §13.10 still applies. On the composed side, the module is linked with musl
    alone only when its direct side passed (the fixtures), with the protocol's layer (arbace/cpp/rt/eh.c.ae) as a unit of its
    own. To C's link that unit is a library's (`:link-layer`): its references to C++'s runtime, which no fixture's run reaches,
    are not asked, as the direct path asks only the module's. Without that mark the eight eh fixtures and llvm-donothing.ll
    were refused on the composed side (`_ZSt10unexpectedv`, `__cxa_throw`, ...). llvmi's check links such modules through C++'s link
    (`arbace.cpp.run`), which does not ask yet; nor does Rust's (proposed as an after-tag item).

**The one rule, table and natives:**
- **The rule:** `arbace.c.build/unresolved-fns`. Of the names a program's own units reference, it keeps those that are not
  defined, not ci's natives, not spelled `__builtin_` nor the X of a `__builtin_X` referenced, and not among the program's
  exceptions; sorted. LLVM's direct emission (`unresolved`) calls it with no exceptions, its `defined?` the module, the layer and
  musl's index.
- **The natives:** `arbace.c.build/ci-natives`, the 51 names go/arbace/ci's natives table holds that are not spelled
  `__builtin_`: setjmp's and longjmp's names, the syscalls, `__atomic_is_lock_free`, musl's arch helpers and the others. They
  replace 833-4's `builtin-externals` (a program that calls `setjmp` would have been refused). `bin/core-kernel llvm-sample`'s
  row `ci-natives` requires the set to equal the names ci's sources register: `(aset Natives "X" ...)`, `(aset S "X" ...)` for
  each S a file binds to the table (`[S Natives]`), and the `(range [_ n (lit (slice string) ...)])` lists. Every other mention of
  `Natives` must be a read (`(aget Natives ...)`), the table's definition or its doc, else the row fails naming the file (837's
  review, L3). Its controls: `setjmp` dropped; a native registered through `(let [tbl Natives] (aset tbl ...))`; the table
  passed to a function. Each must fail.
- **The table:** test/c/link-unresolved.edn, moved from test/core/kernel/llvm-direct-unresolved.edn. It is in `:c` now (`test/c/`),
  so every C step keys on it. `arbace.c.runtime/unresolved-table` reads it strictly (moved from the emitter): a row's class
  must be one of `link-classes`, `:refused` or `:compiler-rt-uncalled` (837's review, L2: a misspelt `:refuse` exempted). C's
  link reads it once a process, by its id.
- **C's link:** `arbace.c.runtime/check-unresolved` runs on the node program's text after `link-text` (both builders: the
  fragments' link and CI_PREBUILT=0's direct build, so CI_LINK_CHECK=1 compares equal refusals) and after `link-traced` (AOT,
  cf2g's compile-list), on the references of the program's own units (a unit marked `:link-layer` excepted). A refusal reads `:link-unresolved`, `the link: N functions that neither the program, musl nor ci's natives
  define (NAMES)`. `*link-id*` is bound by arbace.c.run's nodes-list, cf2g's compile-list, arbace.kernel.c's run-list and controls,
  arbace.kernel.flat's units, and the emitter's composed side. **Unbound, C's link applies no rule** (837's review, H1; 837-1):
  `bin/ci nodes`, and the other crops' C that `link-text` links, whose functions their own Go registers in ci's natives table
  at run time: OCaml's stubs (test/ocaml/capi/cnodes.ae: `__oi_*`, `caml_raise`, ...), Haskell's C (test/haskell/eval/cnodes.ae:
  `hs_init`, `hs_exit`, the program's foreign exports), pyi's C libraries (bin/pyi-clib: `pysqlite_func`, ...), Bun's
  (bin/lib/jsi/ccomp.bash) and the MLIR runner's (bin/lib/repr-mlir/runner.bash), the last three through `bin/ci nodes`.
- **Objects** (queue 885, after-tag 296; gcc's answer r19, `extern int ug; ... return ug;`: "undefined reference to `ug'"):
  C's link asks for an object as for a function. `arbace.c.build/kept-obj-refs` names the objects of external linkage that what
  gcc -O0 keeps of a unit references (kept-refs's walk; a reference in code gcc drops, `::dead`'s, is the candidate's
  `:unreached` `[:o L]`, beside the functions' L). Of those, the ones the linked text leaves at address 0 (`(at IDX 0)` with no
  `alias`: `text-undefined-objects`) refuse the link, but one a declaration of its unit makes weak (`weak-names`: gcc's link
  leaves it at 0 too) and the table's rows as for a function: `the link: N objects that neither the program nor musl defines
  (NAMES)`, after the functions' clause (`; `) when both. The direct path is unchanged.

**The controls** (each failing at the base, e7ee0d0b3):
- llvm-undef.ll on the composed path. At the base, C's link takes it, and its run faults at the weak call. Now it is refused by
  name, `(not_defined_anywhere weak_absent)`, the direct emission's two names: llvm-sample's row `llvm-undef.ll C's link`.
- test/core/kernel/llvm-uncalled.ll (new): main calls `__muldc3` only with more than 100 arguments. Its row is class
  `:compiler-rt-uncalled`. Both links take it under its id, and C's link refuses it with no id: llvm-sample's row `llvm-uncalled.ll
  both links`. llvm-direct runs it on ci, on the evaluator and by the composed path, printing its header's line.
- Torture's `link_error` programs. Fifteen files of gcc 9.1's torture tree name it. builtins/lib/main.c is a helper, and the
  four builtins/ tests gcc cannot link (no main), so the corpus does not run them. Nine gcc links at -O0, and C's builder already
  folds seven of their calls. Refused by C's link: ieee/fp-cmp-7.c (gcc: "undefined reference to `link_error'", not in C's
  records), 20030330-1.c (its call is in a plain static function, which gcc emits; gcc folds the constant-false `if` around
  it, queue 869) and medce-1.c. Refused by the direct path: tx-O0.ieee.fp-cmp-7 (§13.11), now by llvmi's composed path too.
- The mutant: `check-unresolved` returning the text unchecked (the id kept for an unresolved name). llvm-sample's `llvm-undef.ll
  C's link` row and its `llvm-uncalled.ll both links` row catch it.

**837's review, the fix round** (each control failing at 3f35a4251, each mutant an overlay of arbace/c/runtime.ae, caught by
llvm-sample, 30 rows then, 31 since queue 869):
- H1, the scope: `llvm-uncalled.ll both links` now requires C's link with no id to link it, and refuses it under an id with no
  row. The probes (837's review's): OCaml's one-line stub as `bin/oi` links stubs, GHC's ffi002_c.c as `bin/hsi cnodes` links
  it, and a C file taking `pysqlite_func`'s address through `bin/ci nodes` with the checkout's builder: each refused at
  3f35a4251 (16, 3 and 1 names), each linked now as at the base. Mutant: the check unscoped.
- M1: `llvm-undef.ll C's AOT link`, link-traced refusing as link-text does (mutant: link-traced unchecked). And C's judge
  (`arbace.c.run/compare-record`): a row recorded refused `link-unresolved: ...` that now passes is a regression, no longer an
  improvement (after-tag 132's rule, scoped to the link's refusals).
- M2, L1, L4: test/core/kernel/c-unresolved.c, refused naming exactly `addr_code addr_init alias_name alias_target
  plain_static_only`: two address-only functions (code and an initializer), an alias of an undefined function, what an
  unreferenced plain static function calls (since queue 869), and not `inline_static_only`, which only an unreferenced static
  inline function calls. test/core/kernel/llvm-addronly.ll: two address-only functions on the composed path.
  Mutants: every fragment reference counted; a fnalias counted as defined; calls alone counted.
- L2: `link-unresolved.edn's classes` (a `:refuse` row refused by the reader; mutant: the class unchecked) and
  `link-unresolved.edn's stale row` (a row added for llvm-uncalled, `*link-table*` a control's copy: refused naming it;
  mutant: no stale refusal). llvm-direct's verb exits 1 on a stale row.
- L3: the controls `ci-natives-other-local` and `ci-natives-unknown-form`.
- The C probes moved (837's review's p/c, by nodes-list under their ids): an uncalled plain static function's linked again
  there (refused since queue 869, as gcc's link refuses its shape, test/c/static-kept/s01-static-dead.c); alias.c and alias2.c
  are refused (`f g`), at the base linked, alias2.c then faulting with 139. The others as at 3f35a4251.
- The caches the review found (H1): OCaml's cstubs key (bin/oi's cstubs_nodes) takes arbace/c, and Haskell's C node program
  (bin/lib/hsi/check's c.ok) holds arbace/c's hash. Before, a reused checkout's warm caches served node programs an older C link
  made.

**The rows that moved** (each from `:pass` to the link's refusal, at eval and AOT alike: C's rows `:refused "link-unresolved:
the link: ..."`, llvmi's `:build "refused link-unresolved: the link: ..."`):
- C (test/c/check-linux-amd64.edn and check-aot-linux-amd64.edn; the whole run corpora's 2,359 programs built by the tip's link,
  these three refused; 20030330-1.c, refused at 3f35a4251, linked again by 837-6 and is refused since queue 869, class `:link-test`):
  - torture-execute/medce-1.c (`link_error`), gcc-c23-run/gcc.dg/c23-unreachable-1.c (`not_defined`, after
    `unreachable ()`): class `:link-test`, gcc's link tests whose call gcc folds and ci's builder keeps;
  - benchmarksgame/nbody-4.c, seven `_mm_` functions: class `:intrinsics-declared`. Arbace's <xmmintrin.h> and <emmintrin.h>
    declare them only, and "a call does not link" (c/include/). Its gcc run and the base's run faulted on `atoi(argv[1])` before
    any call.
- llvmi (test/llvm/check-eval-linux-amd64.edn and check-aot-linux-amd64.edn): tx-O0.ieee.fp-cmp-7 (`link_error`). Its new class
  is `:link-unresolved`; lli refuses it too ("Symbols not found"). Of llvmi's 562 modules, the 549 that do not unwind were lowered
  and linked by C's link under their ids, and only this one is refused (c-O0.synth.decl-complex taken by its row, the
  builtin-lockfree pair by `__atomic_is_lock_free`'s native); the 13 that unwind link through C++'s.
- The essential subsets gain medce-1.c and nbody-4.c (eval) and medce-1.c (AOT): one program of each new class.

**Decisions** (built as recommended, for the user; not ruled):
- **837-1. Where C's check lives, and for whom.** Where: (a) in arbace.c.runtime, after the link, on the node program's text,
  both builders; (b) inside arbace.c.build/link-text, given which fragments are the program's: C++'s and Rust's links too, whose
  records would move, and CI_PREBUILT=0's direct build would need its own. **Recommended and built: (a)**; C++'s and Rust's
  links are proposed as an after-tag item. For whom: `arbace.c.runtime/link-text` is not C's link alone (837's review, H1): OCaml's
  stubs, Haskell's C, pyi's and Bun's C libraries and the MLIR runner link through it, and their functions are natives their own
  Go registers at run time. (i) Every caller, as 3f35a4251 built: it refused every OCaml program with C stubs, GHC's ffi002 and
  pyi's sqlite. (ii) Only a program linked under its id (`*link-id*` bound: C's lists, llvmi, the kernel's). (iii) Every
  caller, each passing its crop's natives, read from its sources as `ci-natives` is. **Built: (ii)**, the smaller; main
  prefers (iii), filed as after-tag 133's addendum. (iii) is larger: five callers' plumbing (two cnodes.ae, and `bin/ci nodes`
  for pyi-clib, Bun's ccomp and the MLIR runner) and a reader per crop, of forms (ii) does not need: OCaml's table is a Go
  method's map (go/arbace/oicapi/capi.ae, about 27 names, and hostNatives), pyctypes registers through four computed sites,
  pysqlite3 11 literal names, Bun's sqlite 7; and Haskell's are open: hsi's RTS table (ffiTable) and each program's foreign
  exports, known only after its dump, so bin/lib/hsi/check would pass them to cnodes. Each crop's records would be re-run
  cold.
- **837-2. A call the reference compiler folds and ci's builder keeps** (gcc's link tests medce-1.c and c23-unreachable-1.c;
  20030330-1.c until 837-6, and again since queue 869). (a) Refused: the test's own verdict is its link, and ci's builder does not fold the call, so the test fails
  as its author meant. Class `:link-test`, two C rows move. (b) Recorded as uncalled in test/c/link-unresolved.edn, so the
  passes stay. (c) ci's builder folds what gcc -O0 folds (`__builtin_constant_p` of a parameter, an `if (0)` body entered by a
  label). **Recommended and built: (a)**; (c) would win them back.
- **837-3. ci's natives.** (a) The builder's table `ci-natives`, kept equal to ci's sources by llvm-sample's row. (b) Read from
  ci's sources at link time. (c) 833-4's `builtin-externals` alone. **Recommended and built: (a)**, superseding 833-4 (a).
- **837-4. A function declared by Arbace's own headers and defined nowhere** (nbody-4.c's SSE intrinsics). (a) Refused, as the
  header says, class `:intrinsics-declared`. (b) Exempted until ci has SIMD. **Recommended and built: (a).**
- **837-5. An unresolved extern_weak function on C's link.** It is refused like the others, as 833-5 (a) on the direct path.
  Linking it as null on both paths is after-tag 75's.
- **837-6. A call gcc -O0 does not emit** (837's review, M2; corrected by queue 869). (a) Count what gcc -O0 keeps of each unit;
  dead code inside a kept function still counts (stated under "Where they differ"). (b) Count every reference and record the
  static case as a class. **Recommended and built: (a)**, confirmed by the user 2026-12-20 as 837 then built it, with a wrong
  premise: that gcc emits no static function nothing references. It emits every one that is not `inline`, `always_inline` or
  nested ("The static functions gcc -O0 emits" above). Queue 869 keeps (a) and corrects what it counts. **Open for the user:**
  the correction moves one row, eval and AOT, from `:pass` to the link's refusal, class `:link-test`:
  torture-execute/20030330-1.c, whose `link_error` call is in `usb_hub_port_wait_reset`, a plain static function nothing calls.
  gcc links that program for another reason: the call stands under `if (__builtin_constant_p (delay))`, which is 0 at -O0, and
  gcc folds the `if` away. That is 837-2's case, and 837-2 (a) as ruled refuses it; 837-2 (c) would win it back.
- **837-7. A stale row of test/c/link-unresolved.edn** (837's review, L2). (a) C's link refuses the program under its id naming
  the row, and llvm-direct fails on it. (b) Printed only, as 833 built. **Recommended and built: (a)**: a table of exceptions
  that no judge can find stale would let a row outlive its reason.

**Queue 869's merge note, with queue 854** (026465a84, not merged here). Two walks over the same fragments, and both stay:
- `kept-refs` (here) answers "which undefined functions would gcc's link see?". Its roots are what gcc -O0 emits: every object,
  every external function and every plain static one, called or not.
- `unimplemented-builtin` (854) answers "can a run get to a builtin ci lacks?". Its roots are the objects and the external
  functions; every static function waits until something reaches it. A plain static function nothing calls is a root of the
  first and not of the second: s01 shape with a builtin gcc expands inline links under gcc, and ci can run it.
- One rule, one mark. Both read `:inline true` on a candidate as "gcc emits it only when reached". 854 sets it by `inline-only`
  (external linkage, a set of names), this by `static-lazy` (internal linkage, a set of keys). A name is its own key, so at the
  merge the set is `(into (inline-only ds std) (static-lazy ds))`, asked with `global-key` as both do.
- What the merge must do: (1) unite the two sets; kept-refs then leaves 854's unreached external inline definitions out with no
  change of its own (its controls j1 to j5 under a program's id link, as gcc's do); (2) the candidate's keys keep the
  order `[:k :weak :inline :item]` (arbace/kernel/llvm.ae's `fcand-keys`; 854 writes `:inline` last, and the fragment
  unit refuses that); (3) 854's `[:b NAME]` events pass kept-refs, which reads `[:f L]` alone; (4) 854 counts a nested function's
  calls as its parent's, called or not, and may read `:unreached` later.
- Tried in scratch on the merge of the two branches' build.ae, its three conflicts resolved so: both judge tests' link and refusal
  rows hold, an unreached C99 `inline` definition calling an undefined function links under an id, an `extern inline` one is refused,
  and where both walks refuse a program 854's speaks first (it is inside `link-text`'s link, before check-unresolved).

**Queue 869's census** (2026-12-20, each program linked under its id by the new rule, none run; against 837's same scan): of the C
run corpora's 2,359 programs 2,355 link and 4 are refused, 837's three and torture-execute/20030330-1.c; of llvmi's 548 modules
that are not C++'s the answers are the same (2 unwind, 545 link, tx-O0.ieee.fp-cmp-7 refused). No corpus program calls `__builtin_roundeven`.

**Queue 869's controls** (each failing at 150bf2058 but s02's, which links at both): `c.judge-test/static-functions-kept` (gcc's two
answers, 24 small programs, the mark through the fragment unit), llvm-sample's `static-kept's s01 and s02 C's link` and
`c-unresolved.c C's link`, and ci-run's static-inline-dead.c, run at eval and AOT. Mutants, overlays of arbace/c/build.ae, each
caught by the judge test: a plain static function dropped (837's rule), an inline one always kept, a nested one's calls always
its parent's, a constructor and a destructor dropped, `used` dropped, `inline` counted after the definition, `always_inline`
not counted, `builtin-calls` empty.

**For the main host:**
- `bin/ci check` whole and `bin/ci check --aot` whole (`--record` should change only the rows above, 20030330-1.c and ci-run's
  static-inline-dead.c among them);
- `bin/llvmi check` and `bin/llvmi check --aot` whole (only tx-O0.ieee.fp-cmp-7 moves), and `bin/llvmi check --essential`;
- `bin/core-kernel llvm-direct` whole (llvm-uncalled.ll among its fixtures), `bin/core-kernel llvm`, `bin/core-kernel c` and the
  flat steps (they bind `*link-id*` now);
- `bin/reap` and `bin/crops-score` after the records (C's eval and AOT cells, LLVM's);
- the oracle tier: lli on llvm-uncalled.ll (status 0, its header's line); `opt -passes=verify` on it; gcc -O0 on 837's review's
  probes dead-if0.c and dead-after-return.c (the review expects each to link and exit 0), on
  test/c/run/static-inline-dead.c (expected to link and exit 0), and on alias.c and alias2.c (expected refused at compile time) and weak.c (expected to link and exit 0);
- with cold caches: `bin/oi check`'s rows with C stubs and `bin/hsi check`'s FFI programs (ffi002, T5402), and `bin/pyi-clib
  verify sqlite`, which the keys now rebuild.

## 14. C → Go printed idiomatically from the structured dialect (CR4b)

CR4b of doc/core/PLAN.md §5, the second pair of CRS15 and the route of CRS16 (b): a program's structured unit (§11) raised into
Go forms, printed by repr/go's printer (byte for byte tested), judged by goi's checker before anything is built. The pair today
is cf2g (`arbace.c.cf2g`): machine-level Go over ci's node program and `go/arbace/crt`, every function one block of assignments,
conditional gotos and labels. CR4b keeps cf2g's address space and libc, and prints as plain Go what §14.4's ladder admits.
The namespaces: `arbace.kernel.cgo` (the raiser, slice 2) and `arbace.kernel.cgo.census` (§14.6, this slice). Until the user
rules, each question of §14.9 takes its recommendation, marked **(CR4b-Qn, taken)** where it is used.

### 14.1 The program: one Go package, two tiers a function

- **One Go package a program (CR4b-Q1, taken).** The program's data is laid out as cf2g lays it out: the node program's data
  commands (fn, native, static, data, at, alias, fnalias, start) stay node-program text, loaded by ci's Loader into crt's
  address space (`ci.AotMain`'s setup, `l.TopText`), so the static addresses, the string literals and musl's memory are ci's.
  Every function of the program keeps its `Func` and its `Code`.
- **Two tiers, chosen per function.**
  - **plain** (P1, P2, P3: §14.4): the function printed from its structured operations as Go under its own Go name (the C name,
    `Go_` before a Go keyword or a predeclared name it would shadow), with a thin adapter `cfID` of cf2g's signature
    (`func(t *ci.Thread, args []ci.Arg) ci.Arg`) that reads its arguments from `args`, calls it and writes the result; the
    adapter is the Func's Native (`l.SetCompiled`), so ci, machine functions and function pointers reach it unchanged.
  - **machine** (M): cf2g's function, unchanged, from the node program the unit lowers to (§11.4; **CR4b-Q5, taken**).
- **Calls.** Plain calls plain directly, by its Go name, with Go values. Every other call goes through ci's call path, as cf2g
  calls: a machine function (`.Call P t (aget F id) argv`), musl's libc (the native or musl's compiled function of its name), a
  call through a pointer (`.CallAddr`), a variadic callee. A plain function that calls through ci, or has a C frame (below),
  takes `t *ci.Thread` first; a P3 function takes nothing but its C parameters.
- **libc is musl (CR4b-Q4, taken)**, linked and run as ci and cf2g run it: printf, malloc, the string and math functions
  through ci's call path. Go's library is used by no translated program.

### 14.2 What maps to Go directly

What the structured unit holds as structure, and Go has with the same meaning:

- **Control.** `scf.if` is `if`/`else` (a `cond`'s clauses an `else if` chain); `scf.for` is `for`: `while` `for cond {}`,
  `for` `for init; cond; step {}` when its parts are simple statements, else `for { if !cond { break }; body; step }` with the
  step reached by a labelled `continue`; `do-while` `for { body; if !cond { break } }`, or with a `continue` in its body
  `for ok := true; ok; ok = cond {}`. `scf.switch` is Go's `switch` when every `scf.case` and `scf.default` stands in the switch's
  own block (§14.4): a case falling into the next ends in `fallthrough`, a range `case 3 ... 5` is `case 3, 4, 5` (a tagless
  `case x >= lo && x <= hi` for a wide range), `break` and `continue` mean what C's mean. `scf.break`, `scf.continue` and
  `core.return` are Go's. `scf.and`, `scf.or` and `scf.elvis` are `&&`, `||` and an `if`; `?:` an `if` into a temporary
  unless both arms are pure. `cf.label` and `cf.br` are Go's labels and `goto` when the label stands in a block enclosing the jump (Go
  enters no block); every local is declared at the top of its function (Go's goto jumps over no declaration), and an unused
  label is not printed.
- **Scalars.** C's integer types are Go's fixed-width ones by size and sign (`_Bool` `bool` where only tested, else `uint8`,
  `char` `int8` or `uint8` by `-funsigned-char`, `long` `int64`), `float` `float32`, `double` `float64`. Every implicit
  conversion of the unit (§11.2, Q3: promotions, the usual arithmetic conversions, as-if-by-assignment) is a Go conversion where
  the Go types differ, and nothing where they are the same; a comparison's `int` result is a Go `bool`, converted to
  an integer only where it is used as a number.
- **Structs and arrays** that no address leaves (§14.4's escape rule): Go struct types (one a C tag, its members in order, a
  bit-field a field of its declared type's Go width) and Go arrays `[N]T`, copied by value as C copies them; a VLA that does
  not escape is a Go slice `make([]T, n)`.
- **Functions**: Go functions, parameters and results by value (a struct by value a Go struct value).
- **Statics** that no address leaves and no machine function names: Go package variables, initialized from their initializer's
  constants (**CR4b-Q3, taken**); a block-scope static the same, under a package-level name.
- **Expressions** in ci's order of evaluation (**CR4b-Q6, taken**): Go evaluates calls left to right but leaves a variable's
  read against a call unordered, so an operand is bound to a temporary when a later operand may write what it reads (cf2g's
  `seqx`, kept only where an effect could interfere: a constant, a Go local no call writes, a P3 call stay inline). An
  assignment used as a value, `++` inside an expression, the comma operator and a statement expression become statements before
  the expression (Go has none of them as expressions).

### 14.3 What needs the runtime, and how

- **Memory is crt's.** A pointer is a crt address, cf2g's `int64`, read and written through crt's accessors by width
  (`M.Load32(uint64(p))`, `M.Store32`, `M.LoadF32` ...): what a plain function names through a pointer, every address-taken
  local, every static that is not a Go variable, musl's data. Go pointers into crt's memory (cxgo's and ccgo's
  `unsafe.Pointer`) are not used (**CR4b-Q7, taken**): vet's unsafe checks, the collector and crt's own layout stay out of it.
- **Pointers into arrays and struct fields.** `flat.decay` is the object's address; `place.index` on a pointer `p + i*size`;
  `place.member` and `place.arrow` `p + off`, the member's offset from the tag's `type.layout` (§11.8); a Go-value object's
  member or element is Go's `x.f`, `a[i]` instead. **Pointer arithmetic** (`flat.offset`, `flat.ptr-diff`) is `int64`
  arithmetic with the scale the unit writes; a comparison of pointers an unsigned comparison of addresses.
- **Address-taken locals** live in the function's C frame, `ci.Enter` with the lowered node program's frame size and the
  builder's offsets (§11.4), `ci.Leave` at every return: their addresses are then ci's, so a program printing `%p` of a local
  prints ci's. A function with a C frame is P1.
- **Unions** are layout-visible (a member written, another read): every union object lives in crt memory (a local in the C
  frame), and a union value passed or returned crosses as bytes in crt memory, as cf2g passes an aggregate (`ci.Arg` K `m`).
- **Bit-fields**: in crt memory, crt's load and store of the storage unit with the field's bit offset and width, as cf2g; in a
  Go-value struct, a field masked and sign-extended on every store (`x.flag = v & 7`), read as it stands.
- **Varargs.** A call to a variadic function (printf) is a ci call, its arguments promoted (the unit holds the default argument
  promotions) and passed as `ci.Arg`s; a variadic definition reads its arguments from ci's frame (`va_list` in the VA area) and
  is machine (§14.4). `va_copy`, `__builtin_va_arg_pack` likewise.
- **setjmp and longjmp.** A function that calls setjmp is machine (cf2g's `ci.SjRun`, which re-enters the body at the setjmp's
  code). longjmp is ci's Go panic, recovered by the SjRun of the frame that set the buffer, which restores the thread's stack
  pointer, depth and top (`sjTry`): plain Go frames between them unwind as any Go frames, their C frames released with it.
- **goto into a block** (a label in no block enclosing the jump, Duff's device's cases inside the loop): machine.
- **C's integer promotions and wrapping.** The promotions are the unit's explicit conversions (§14.2); Go's fixed-width
  arithmetic wraps as ci's `Norm` does, so `+ - * & | ^` need nothing. Where ci and Go differ, a helper of ci's: integer
  division and remainder by a non-constant (`ci.SDiv`, `ci.SRem`, `ci.UDiv`, `ci.URem`: SIGFPE on zero and on MIN / -1, which Go
  answers with a panic and with MIN), a shift by a non-constant count masked as x86 masks it (`x << (uint(n) & 31)`), a float
  converted to an integer by cvttsd2si's rule (crt's, where Go's conversion of an out-of-range value is the platform's), a float
  product kept apart from a sum by an explicit conversion (`float64(x*y) + z`: Go's spec allows fusing, arm64's gc fuses, ci
  does not), a `float` result rounded to float as ci rounds it.
- **Signed overflow** wraps (**CR4b-Q2, taken**): C leaves it undefined, ci (CS10 (a)) and Go both wrap, and §12.4's flat
  dialect carries no licence to assume otherwise.
- **Wide types** (`__int128`, `_BitInt` over 64 bits, `long double` as x87's extended, `_Float128`, the decimal types): crt's
  `Wide` values and their functions, as cf2g (`crt.WType`, `ci.MustWide`); `_Complex double` and `_Complex float` are Go's
  `complex128` and `complex64` only for `+ - real imag conj`, crt's multiplication and division otherwise (Annex G's
  infinities, gcc's `__muldc3`).
- **Alignment and layout-visible casts.** A cast between pointer types is the same address (nothing to print); a cast between a
  pointer and an integer `int64`; a read through a cast pointer is crt's load of the pointee's type at that address, which is
  why memory stays crt's and not Go's: the layout is the checker's (`type.layout`), never Go's.

### 14.4 The idiom ladder

Each function stands on the highest rung whose admission rule its operations meet. Every rule is read off the structured unit
alone: the operations' names, their operands and uses (values are used once, a declaration's place by its references, §11.2),
the checker's types (`:c.type`) and results (`:c.res`), and the tags' layouts.

- **The escape rule (an object's fate).** An object's place (`place.local`, `place.param`, a static's `place.ref`) is followed
  through `place.ref`, `place.member` and `num.part` to its uses. It is a Go value when every use is `flat.load`, `flat.store`,
  `flat.update` or `place.init`, or a `flat.decay` whose every use is a `place.index` on it (an array indexed). Any other use lets
  its address out: `flat.addr` (address-taken), a decay into anything but an index (array-decayed: passed, assigned, offset),
  `core.va-arg` or a builtin (a `va_list`), a region's yield.
- **M, machine** (cf2g's function), when the function holds any of: `core.form` (unraised); `mach.asm`; `cf.indirect-br` or
  `core.label-addr` (computed goto); a variadic definition (its type's `:variadic`); a call of setjmp (`setjmp`, `_setjmp`,
  `sigsetjmp`, `__builtin_setjmp`, `vfork`, `getcontext`); a frame builtin (`__builtin_alloca`, `__builtin_frame_address`,
  `__builtin_return_address`, `__builtin_apply*`, `__builtin_va_arg_pack*`); an `scf.case` or `scf.default` whose parent is not
  its `scf.switch` (a case in a nested block); a `cf.br` whose `cf.label` stands in no C block enclosing it (a let
  scope's block, a declaration after statements, continues the C block it stands in: the raiser hoists the declarations); a
  return, goto, or a break or continue leaving an `scf.stmt-expr`.
- **P1, structured over crt** (no machine cause): Go's control and Go locals for the objects that do not escape; the escaping
  ones in the C frame, pointers and crt statics through crt's accessors, calls out of the plain set through ci.
- **P2, Go values**: P1, and every own object (local and parameter) is a Go value: none escapes, none is or holds a union, no
  operation's value is a union.
- **P3, pure Go**: P2, and nothing of crt or ci: no operation whose value is a pointer (but a decay only indexed), no
  `flat.deref` or `place.arrow`, no static that is not a Go variable (by the static rule below), no string literal, no call
  through a pointer, no builtin but the pure ones (bits, constants, `__builtin_expect`, ...), and every direct callee P3 (a
  fixpoint over the call graph; a callee the unit does not define is musl's).
- **Statics.** A file-scope or block-scope static is a Go variable when no reference to it (in a function or in another
  static's initializer) lets its address out, its initializer holds no address (`flat.addr`, a pointer-valued operation), its
  type holds no union, and no machine function names it. Otherwise it stays in crt (cf2g's `G[i]` addresses), and its readers
  use crt's accessors.
- **Rungs to come, counted now** (they need the callers' agreement, so they are admitted per call graph, not per function):
  - **slices**: a pointer parameter only indexed (`place.index` on its loaded value) or dereferenced, never assigned, offset,
    stored, passed on or compared, is a Go slice `[]T` when every caller passes a Go array or a slice of one;
  - **out-parameters**: a pointer parameter only dereferenced (`flat.deref` then a store or load) is a Go pointer `*T`, or a
    result when it is written before it is read on every path, when every caller passes `&x` of a Go-value local;
  - **struct references**: a pointer parameter only used by `->` is a `*T` to a Go struct, under the same condition;
  - **address-taken locals passed to such parameters** then stay Go values: today they are most of P1's address-taken cause.
  The census counts each shape; the raiser takes them after P1 to P3 hold the sample (§14.7).

### 14.5 What the raiser builds on (the provisional architecture, kept with these changes)

The architecture the raiser was started on (one package, plain and machine tiers per function, plain calls plain, the rest
through ci, statics in crt unless the ladder makes them Go variables, libc musl's) stands. The census refines it:

1. **The plain tier is the bulk, and P2 is its common case**: on the sample's 161 functions 1 is machine, and 125 are P2. The
   raiser starts at P2 and P1 (Go locals, memory through crt), not at P3: P3 holds 14 functions and 124 of 13,559 operations.
2. **Pointers are crt addresses in every plain rung** (CR4b-Q7): the provisional "pointers into arrays" through Go slices is
   the later slices rung, admitted per call graph.
3. **A P1 function keeps the builder's C frame** (`ci.Enter` with the lowered code's frame size, the builder's offsets), so
   address-taken locals have ci's addresses; its other locals are Go variables.
4. **A static's tier is decided after the functions' machine causes** (a static a machine function names stays in crt, since
   the machine function is cf2g's unchanged), and a function's P3 admission after the statics'.
5. **An adapter for every plain function**, P3 included: a Func's Native is reached by index from ci, a machine function or a
   function pointer, and the census cannot see a program's indirect targets.
6. **The machine tier's forms come from the unit** (CR4b-Q5): the unit lowered to the node program (§11.4, byte for byte the
   builder's by CR4a's judge), then cf2g on the node program's machine functions; the same node program's data commands are the
   package's data. FL11 (a) holds: when cf2g's expression cases retire, flatc's forms replace them.

### 14.6 The census (measured, `arbace.kernel.cgo.census`, 2026-12-16)

`arbace.kernel.cgo.census` raises each program with `arbace.kernel.cstruct` (`read-tu` with the list's options, `raise`) and
places each function on the ladder by §14.4's rules, with the causes that keep it below each rung. `-main files ROOT FILE...` takes
files, `-main list ROOT LIST THREADS` a list of `bin/core-kernel`'s `c_list` (lines ID BASE STD ARGS FILE); `CGO_CENSUS_FNS=FILE`
writes a row per function. Run on stage 0, two threads, GOMEMLIMIT 3GiB, under a 6 GiB address-space cap. Operations are counted
inside each function's `unit.defn`, the definition included.

| list | programs | functions P3 / P2 / P1 / M | operations P3 / P2 / P1 / M | time |
|---|---|---|---|---|
| c-sample.c, cstruct-cases.c | 2 | 6 / 3 / 1 / 1 | 46 / 168 / 16 / 37 | 3 s |
| slice 2's sample (cgo-sample.txt's 23) | 23 | 8 / 122 / 20 / 0 (5.3 / 81.3 / 13.3 / 0 %) | 78 / 10,978 / 2,236 / 0 (0.6 / 82.6 / 16.8 / 0 %) | 8 s |
| test/c/essential-check.txt (48; one not read: c23-float-7a, a read error, "FLT_SNAN undefined") | 47 | 10 / 153 / 231 / 0 (2.5 / 38.8 / 58.6 / 0 %) | 103 / 13,321 / 11,459 / 0 (0.4 / 53.5 / 46.1 / 0 %) | 19 s |
| a stratified list of seven run corpora (123: every 40th of torture-execute, every 4th of tcc-tests2, every 20th of mir, every 2nd of compcert, every 3rd of benchmarksgame, all of ci-run and cxgo; one not read: ci-run/builtin-lockfree, no `<stdatomic.h>`) | 122 | 68 / 391 / 64 / 15 (12.6 / 72.7 / 11.9 / 2.8 %) | 1,193 / 48,097 / 41,167 / 593 (1.3 / 52.8 / 45.2 / 0.7 %) | 31 s |

**Machine causes** (the stratified list, a function counted under each of its causes): variadic definition 8 (ci-run's
va-arg-pack and vla-struct, torture's 20020412-1), of which 4 with a frame builtin (`__builtin_va_arg_pack`); `asm` 5 (torture's
bitfld-5, pr49390, pr65053-2, pr84524: every template empty, `asm("")` or `"+r"(x)`, an optimization barrier; an
empty template whose operands only pass through could print as nothing, a later refinement of the rule); setjmp 1
(ci-run/signal-sync's main);
goto into a block 1 (torture's 20040704-1). None on slice 2's sample but c-sample's `sum` (variadic). No `core.form`, no case in a
nested block, no computed goto in these lists (they are in gcc's torture tests at large: the main host's run, §14.7).

**P1's causes** (what keeps a plain function off P2): address-taken locals 11 / 27 (sample / stratified), an array decayed into
something but an index 1 / 21, a union object 8 / 21, a union value 0 / 2. By operations P1 is a few large functions: ci-run's
builtin-stdc, builtin-bitg and ms-struct and tcc's 95_bitfields_ms hold 31,135 of the stratified list's 41,167 P1 operations
(their `main`s take addresses to check layouts). In the essential list gcc-bitint-run's bitint-29 alone has 204 P1 functions
(each passes a `_BitInt`'s address to a checker).

**P2's causes** (what keeps it off P3; a function under each): a pointer value 50 / 214, a call to libc 66 / 167, a call to a
plain non-P3 function 64 / 139, a string literal 18 / 88, a crt static 7 / 36, a memory builtin 18 / 20, a call through a pointer
0 / 4, a call to a machine function 0 / 2.

**Statics** (stratified): 91 Go variables, 23 address-taken, 12 with an address in their initializer, 7 named by a machine
function, 180 unreferenced (header-defined, or never read); block-scope statics: 10 Go variables, 7 crt. On the sample: 21 Go
variables, 7 address-taken, 2 address in initializer, 32 unreferenced. Of the referenced statics, 68 % (stratified) and 70 %
(sample) are Go variables.

**Objects of plain functions** (stratified): 1,285 scalar locals and 59 aggregate locals are Go values, 321 locals are in the C
frame; 784 scalar and 6 aggregate parameters Go values, 3 in the C frame. **Pointer parameters of plain functions** by shape:
slice 59, out-parameter 9, struct reference 9, other 136, unused 12 (sample: 14, 5, 1, 42, 2).

**The helpers plain Go needs** (operations in plain functions, stratified / sample): a wide value 3,581 / 344 (crt's `Wide`),
an assignment used as a value 442 / 9, a comma or statement expression 268 / 60, a fusable float `+ - *` 223 / 75 (the explicit
conversion), a shift by a variable 163 / 2 (the mask), a bit-field member 48 / 3, an integer division by a non-constant 43 / 8,
a float converted to an integer 12 / 9, a `float` operation 6 / 0.

What the numbers decide: per function is enough (CR4b-Q1): 0.7 % of the stratified list's operations are in machine functions,
and the sample's only one is variadic. P2 is where the raiser's work is. Statics as Go variables pay (CR4b-Q3). The idiom rungs to
come (slices, out-parameters) touch 68 of 225 pointer parameters (stratified), and the address-taken locals they would free are
P1's largest cause.

### 14.7 The judges and the sample

- **The sample of slice 2** is `test/core/kernel/cgo-sample.txt`: `test/core/kernel/c-sample.c` and `cstruct-cases.c` taken by
  path (cstruct-cases has no `main`: built and vetted, not run) and 23 programs of the run corpora, each passing ci's record
  (`test/c/check-linux-amd64.edn`) and cf2g's (`test/c/check-aot-linux-amd64.edn`): mir's 0001-sanity, 0002-global1 and
  long-double-load; cxgo's main no args; tcc-tests2's 00_assignment; torture-execute's 20021127-1, 20000113-1, 20000112-1;
  torture-execute-mirror's 20030913-1, 20030125-1, 20101011-1; ci-run's ptr-sub-unsigned, ptr-sub-narrow, pack-in-include,
  nan-to-unsigned, include-in-body, atomic-gcc; benchmarksgame's fannkuchredux, binary-trees, mandelbrot-3, fasta; compcert's
  fft and bisect. It is the gate step's list (light, beside `core-kernel-cstruct-sample`).
- **The judges, a program at a time, in order:**
  1. the structured unit raised and its judges (§11.5) pass;
  2. the raiser's Go forms are checked by goi's checker (no error), before any text is printed;
  3. printed by repr/go's printer, read back, printed again: the same bytes;
  4. built by gc with the pinned toolchain only (`seed/goroot.sha256`, `ARBACE_GOROOT`, TamaGo's go1.27.1; never a host `go`;
     `CGO_ENABLED=0`), beside ci, crt and their imports as cf2g's packages are built;
  5. run with the program's budget on an empty standard input: the status, the standard output (its SHA-256 and size) and the
     fault line equal ci's run of the same program;
  6. idiom measured by `bin/lib/core/go-idiom` (the pinned gofmt and vet): `gofmt-changed` (files gofmt would change) and
     `vet-findings` with their kinds, recorded per program and per corpus, and the fallback share (machine functions and
     operations, §14.6's columns).
- **cf2g's baseline** (the harness, `go-idiom` on cf2g's packages of the 23): gofmt changes no file (repr/go's printing is
  gofmt-clean); vet reports 4 to 16 findings a package, almost all "unreachable code" from cf2g's flattened gotos, and one
  self-assignment in compcert/fft; every run is ci's. CR4b's bar on the same 23: gofmt 0, vet's findings fewer than cf2g's in
  every package and no "unreachable code" in a plain function, every run ci's, the machine share recorded.
- **The run corpora** (slice 3): C's 15 run corpora as `bin/core-kernel flat` lists them; the main host's run.

### 14.8 Prior art

- **ccgo** (modernc.org/ccgo, cznic; the ccorpus2 module our corpora come from, test/c's cxgo and others): C to Go at the
  machine level, every pointer a `uintptr` into memory its Go libc (modernc.org/libc, a translation of musl) allocates, a `*TLS`
  first parameter, address-taken locals on a stack of its own (`tls.Alloc`), the others Go locals, varargs as a pointer to a
  packed area. Complete and exact, unidiomatic. cf2g with ci and crt is the same design; we take its split of locals (P1) and
  keep its exactness; we leave its libc (ours is musl itself, run as ci runs it).
- **cxgo** (github.com/gotranspile/cxgo; its tests are the cxgo corpus here): C to readable Go, its own Go libc (`runtime/libc`,
  `stdio`: printf by its own formatter), C pointers as Go pointers `*T` and `unsafe.Pointer` with `unsafe.Add` for arithmetic,
  fixed arrays as Go arrays and, by configuration, chosen pointers as slices; gotos kept as Go's, switches with `fallthrough`,
  variadics as `...interface{}`, signed arithmetic Go's. It aims at code a human finishes porting, not at exact runs, and its
  rewrites are taken whether or not they hold. We take its target shapes (Go arrays, slices, `*T` for structs, Go's `switch`
  and `goto`), each only where §14.4's rule proves it; we leave unsafe pointers into Go memory, its libc and its
  configuration-driven types.
- **c2go** (github.com/elliotchance/c2go, unmaintained since 2019): C to Go from clang's AST dump, its libc in Go (`noarch`,
  `linux`), arrays and many pointers as slices, the rest through `unsafe`, many C constructs refused. Taken: nothing beyond
  cxgo's lessons; left: the dependence on clang's AST and a Go libc.
- None of the three measures idiom; CR4b counts it per program (§14.6, §14.7) with gofmt and vet.

### 14.9 Questions for the user (CR4b-Q1-Q8 ruled as recommended, the user, 2026-12-16)

1. **CR4b-Q1, the tier boundary.** (a) Per function: a function is plain or machine whole, plain functions differing inside
   only by where each object lives (a Go value or the C frame); (b) finer: a machine island (cf2g's flattened statements) inside a
   plain function, around a goto into a block or Duff's switch; (c) per program: plain only when every function is.
   *Recommended and taken: (a).* §14.6: machine functions hold 0.7 % of the stratified list's operations; (b) would double the
   printer's control rules for that, (c) would lose the plain share of any program with one variadic function.
2. **CR4b-Q2, signed overflow.** (a) Wrap, as ci and Go do (CS10 (a)); (b) a checked mode trapping where C's behaviour is
   undefined (CRS9 (b)), off by default. *Recommended and taken: (a)*; (b) with the first dialect that carries a licence (§12.4,
   FL5).
3. **CR4b-Q3, statics.** (a) Always crt memory, read and written through accessors; (b) a Go variable when §14.4's static rule
   admits it, crt otherwise; (c) always a Go variable, mirrored into crt where an address leaves. *Recommended and taken: (b)*:
   about 70 % of the referenced statics qualify; (c) would keep two copies coherent across ci's calls.
4. **CR4b-Q4, libc.** (a) musl through ci's call path, as ci and cf2g run it; (b) Go's library for some calls (printf through
   `fmt`, the math functions through `math`); (c) a Go libc as cxgo's or ccgo's. *Recommended and taken: (a)*: the runs equal
   ci's by construction (Go's `fmt` formats floats and `%p` otherwise, Go's `math` rounds otherwise in the last place); (b) is a
   later idiom rung for calls whose result is proved the same.
5. **CR4b-Q5, where the machine tier's forms come from.** (a) The structured unit lowered to the node program (§11.4, equal to
   the builder's by CR4a's judge), then cf2g on it; (b) ci's builder on the C forms, as `bin/ci aot` does today; (c) the flat
   unit compiled by flatc (§12.5). *Recommended and taken: (a)*: one source, the unit, and the same node program's data;
   (c) once FL11 (a) retires cf2g's expression cases (flatc's forms are cf2g's byte for byte meanwhile).
6. **CR4b-Q6, the order of evaluation.** (a) ci's order (the lowering's: a call's arguments right to left), temporaries where two
   operands' effects could interfere; (b) the form's order, left to right (§11, Q2), leaving C's unspecified orders to Go's
   left-to-right calls. *Recommended and taken: (a)*: §14.7's fifth judge requires ci's run, and a program whose output depends on
   the order C leaves open (two calls with output in one printf) would differ under (b); the temporaries are counted.
7. **CR4b-Q7, pointers in plain code.** (a) crt addresses (`int64`) through crt's accessors, Go pointers and slices only for
   Go-value objects under the call graph's agreement (§14.4's rungs to come); (b) Go pointers into crt's memory through `unsafe`
   (cxgo's, ccgo's). *Recommended and taken: (a)*: vet's unsafe-pointer findings, the collector and crt's layout stay out.
8. **CR4b-Q8, Go's bounds checks.** A C program reading past a Go-value array reads ci's neighbouring memory, where Go panics.
   (a) Go arrays where §14.4 admits them, a run differing from ci's only in undefined behaviour, then classified (a divergence
   class of its own, `cgo-bounds`); (b) every array in crt memory. *Recommended and taken: (a)*: the sample's programs pass, and
   (b) gives up Go arrays, the first idiom of the ladder.

Raised by slice 2 (the raiser, 4835efc2f); CR4b-Q9 (c), Q10 (b) and Q11 (a) ruled as recommended (the user, 2026-12-16):

9. **CR4b-Q9, the vet bar.** Every package carries musl's linked functions as cf2g's code, the same in cf2g's package, and
   they hold about 4 "unreachable code" findings in both: where cf2g's findings in the program's own functions are none
   (cxgo's main, 20000112-1, 20101011-1, 20030913-1), the package's count cannot go below cf2g's. (a) The program's own
   functions' findings fewer than cf2g's, or none, and the package's not above cf2g's; (b) the package's below cf2g's, as
   §14.7 first said; (c) (a) now, and musl's linked functions raised too, a later rung, after which (b) holds.
   *Recommended and taken: (c)*: the rows carry both counts.
10. **CR4b-Q10, the P1 frame's offsets.** A P1 function's address-taken objects and aggregates stand in ci's C frame at the
    builder's offsets. (a) Recomputed from the unit in `arbace.c.build`'s order (`bind-local!`, `frame-alloc!`), checked
    against the Func's FrameSize, the function machine on a mismatch; (b) a public function of `arbace.c.build` giving a
    function's `:locals` offsets, one source. *Recommended and ruled: (b)*, a one-function hook in C's crop, no behaviour
    change; (a) until the hook lands, guarded by the FrameSize check.
11. **CR4b-Q11, frame addresses.** `ci.Enter` lowers the thread's stack pointer by the frame and 16 bytes a call; a plain
    function without a C frame does not, so a P1 frame's addresses equal ci's only when no plain frame stands between it and
    the last ci frame. (a) Every plain function that takes the thread lowers and restores `t.SP` as `ci.Enter` does, so every
    address is ci's (a printed `%p`, an address hashed or compared); (b) left as is, a run that differs by an address alone
    classed. *Recommended and taken: (a)*, as the next change to the raiser: the runs are judged equal to ci's, and the cost is
    two statements a function.

Raised by slices 3 and 4 (the driver, cdc5d0160); CR4b-Q12 (b) ruled as recommended (the user, 2026-12-16):

12. **CR4b-Q12, findings in machine functions.** Under Q9 (c) a package fails when its own functions' findings are not fewer
    than cf2g's; where every finding stands in a function left machine (cf2g's code, the same in both packages), they are
    equal by construction: 36 of the stratified list's 122 packages, and c-sample.c's, whose `sum` is a varargs definition
    (machine by Q1). (a) "Own" read as the plain functions: none of their findings, the package's not above cf2g's; (b) Q9 (c)
    as written, a package whose findings all stand in machine functions a classed idiom gap (`cgo-vet-machine`, the functions
    named as its evidence), counted per corpus, the bar failing only on a finding in a plain function or a package above
    cf2g's; (c) as written, the step failing until every function holding a finding is raised. *Recommended and taken: (b)*:
    the bar's words stay, each package short of it is recorded with its evidence, and the count falls as functions are raised.

Raised by round 2 (the value side, b85f83730); CR4b-Q13 (a) ruled as recommended (the user, 2026-12-16):

13. **CR4b-Q13, the builder's private functions.** The raiser does what ci's builder does by the builder's own functions,
    read through their vars as private ones (`#'build/...`): `hex-of`, `string-units`, `units->bytes`, `q128-hex`,
    `atomic-name`, `builtin-aliases`, `builtin-natives`. (a) Made public in `arbace.c.build`, no behaviour change (the
    `^:private` dropped), C's essential check rerun as for Q10; (b) left private, read through their vars (a rename in C's crop
    breaks the raiser at load, not silently); (c) copied into the raiser (two sources of one rule). *Recommended and ruled:
    (a)*, in a commit of `arbace/c/build.ae` alone.

### 14.10 As built (slices 1 to 4, 2026-12-16, branch core-cr4b-1216 at e9e47827a)

**What was built, and where.**
- `arbace/kernel/cgo.ae` (`arbace.kernel.cgo`, the raiser): a program read and checked as ci's check reads it, raised by
  cstruct, lowered to its node program and linked with musl; cf2g's package of that node program, with every function §14.4
  admits replaced by Go printed from the unit, the adapter `cfID` its Native. goi's checker runs on the forms before they are
  printed.
- `arbace/kernel/cgo/census.ae` (§14.6): the ladder's rungs read off the unit, and `-main ops` (090ab27c2): each operation of
  `test/core/cstruct.edn` and each attribute value a translation depends on, counted inside plain functions. Before the
  fixtures 37 of 46 translated operations and 112 of 548 values were covered; after, 44 of 46 and 548 of 548.
- `bin/lib/core/cgo` (the driver, sourced by `bin/core-kernel`): `cgo-sample [--only LIST] [--controls]`, `cgo-controls`, and
  `cgo [--corpus C,...] [--only LIST] [--sample N] [--jobs N] [--resume] [--record]`. `test/core/cgo.ae` is the corpus judge,
  and `test/core/cgo-divergences.edn` holds the classes: `ci-record`, `ci-unrecorded`, `cgo-bounds` (design, Q8 (a)),
  `cgo-vet-machine` (an idiom gap, Q12 (b)), `cgo-raise`, `cgo-goi`, `cgo-build`, `cgo-read`, `cgo-internal`, `cgo-timeout` and
  `cgo-run`.
- The fixtures in `test/core/kernel/`: `cgo-frames.c`, `cgo-gotos.c` and `cgo-ops-{arith,update,control,builtins}.c`, every
  plain operation and attribute value with an effect the run checks; `cgo-sample.txt` (31 programs, §14.7's 25 and the
  fixtures); `cgo-resume-test.bash`.
- In `arbace/c/build.ae`, C's crop: `fn-frames` (312497513, Q10 (b)) and seven helpers made public (a5e6d7541, Q13 (a)), with no
  output changed.
- The gate steps, in `test/gate/steps.edn` beside `core-kernel-cstruct-sample`'s: `core-kernel-cgo-sample` (full tier, 2.5 GiB:
  `bin/core-kernel cgo-sample --controls`) and `core-kernel-cgo` (full tier, heavy, 6 GiB: `bin/core-kernel cgo --jobs 4`,
  against `test/core/kernel/cgo-results-ARCH.edn` once recorded).

**Where the build departs from §14.1-14.8, or sharpens it.**
- **goto is Go's goto** (a4c3b9a33). In a function with a goto, every variable is declared at its start and assigned where C
  declared it. cstruct's let scopes (a declaration after statements) are spliced back into their block, and a declaration
  without an initializer assigns nothing, so a backward goto keeps the value, as ci's slot does. A label no goto names is
  dropped. Machine: a goto into a real C block, a label twice, a statement after a goto. The census reads blocks the same way
  (4a698d104): a let scope's block is no C block. Case ranges are a Go case list of up to 64 values.
- **Frames come from `fn-frames`** (Q10 (b), 65b282ac7). Locals are matched by name and line, then by bind order; parameters by
  name. A FrameSize mismatch is an assertion. A struct crossing into ci takes free bytes inside the builder's frame (first fit);
  the frame never grows, and the function is machine when nothing fits.
- **t.SP** (Q11 (a), 65b282ac7). A plain function that takes the thread and has no C frame of its own runs
  `sp := spDown(t, FS+16)` and `defer spUp(t, sp)`, so every address is ci's. Depth is not incremented.
- **vet's findings in machine functions** (Q12 (b), f496af2f1). A package whose own-function findings all stand in machine
  functions is `cgo-vet-machine`, recorded with those functions as evidence. The bar fails on a finding in a plain function, or
  on a package above cf2g's.
- **The builder's helpers** (Q13 (a), a47bf9273): `hex-of`, `string-units`, `units->bytes`, `q128-hex`, `atomic-name`,
  `builtin-aliases` and `builtin-natives` are read as public functions. The raiser copies the builder's semantics where ci's
  differ from C's: `abs`, `labs`, `llabs` and `imaxabs` expanded, `__builtin_X` aliases, undeclared library calls by name, and a
  function's address `4194304 + 16*id`, as cf2g computes it.
- **long double is crt's Wide** (LD1, 7b3f1353f): q80, ci's x87 extended in software since queue 522. This supersedes CS35's
  "a double"; float64 and big.Float were rejected (neither is ci's rounding).
  - Wide constants are package variables `WTwty_N = ci.MustWide(WTwty, hex)`, the builder's encoding (LD2).
  - Every wide type has its own marker (s128, u128, q128, d32, d64, d128, LD6).
  - Every zero Go would leave nil is spelled out (LD5); over 64 of them in one array is machine.
  - Atomics are crt's loads and stores in the builder's order (LD3; sync/atomic would need unsafe pointers, against Q7).
  - Library and native builtins go through ci's call path, and the classifications of a wide value are inline (LD4); math/bits
    is a later rung.
  - A constant `scf.if` keeps only its branch (LD8): 114 folds in the sample, no run changed.
- **Statics** (N3): a Go variable when its type is a scalar or a fixed array of scalars, its initializer constants and no
  address leaves; a fixpoint over the plain set. A block-scope static is a package variable `FUNC_NAME`, its crt copy left
  unused.
- **Struct values** are Go structs of keyed fields, passed and returned between plain functions. They meet crt memory member by
  member at the C layout (`TAG_load`, `TAG_store`, bit-fields through `ci.BitLoad` and `ci.BitStore`).
- **Unions** of 1, 2, 4 or 8 bytes whose members are all scalars at offset 0 are one `uintN` word: a member read takes its low
  bits, a write merges `(w &^ mask) | bits`. Every other union stays in the C frame (§14.3).
- **VLAs** are `make([]T, n)`. In the outermost block of a function with no label before them, they lower the C stack as ci's
  VlaAlloc does (`vlaDown`, 6704a02e4). Machine: a VLA in a nested block beside ci frames, a VLA of wide values, a size over an
  unsigned name.
- **gcc's N-bit bit-fields** are plain under a usage check (converted, stored, passed, returned, tested, an operand beside a
  64-bit one, a shift count, the target of `+ - * & | ^ << ++ --`). Any other use, and a 128-bit field, is machine.
- **Statement expressions** become their statements, then their last value. A jump out of one, or a label in one, is machine.
- **effect-region** (e9e47827a) is the one helper for a value not wanted: a comma's parts before its last, every part of a void
  comma, and a void cast's expression. Its yield counts as no use.
  - The fault it fixes: cstruct holds `(void)E` as `num.conv` with no operand and E in a region, and the raiser had dropped E's
    effects (`(void)(vn += x)` printed as nothing).
  - A void comma statement (§11.7 Q9 (b), ruled) is now plain.
- **The run-corpus gaps** of the stratified list (2ca2bcaab), among them:
  - a pointer's `++` and `--` step by the pointee's size;
  - every operand of `scf.and` and `scf.or` is raised (only the first had been);
  - a do-while's condition statements run once, after the body;
  - `$` in a C name is U+A7A9.

**The judges and the controls as built.** The corpus judge is ci's own rule, `arbace.c.run/result` against ci's reference; the
sample's comparison with cirun leaves out the frame a fault line names. goi's errors are judged before the build. Each control
must be refused by its judge, and the unchanged package and the unfaulted fixtures pass every judge:

| control | planted | refused by |
|---|---|---|
| gofmt | a function of another layout appended | gofmt-changed above 0 |
| type | `twice`'s integer constant a string in the forms | goi's checker |
| const | `twice`'s constant 2 made 3 in the forms | the run against ci's |
| unreach | a panic before `twice`'s first statement | vet's unreachable code in a plain function |
| vet | self-assignments appended past cf2g's count | the package's findings above cf2g's (Q9 (c)) |
| plain-finding | a self-assignment in `twice` and `args = args` in the first own machine function | a finding in a plain function (Q12 (b)) |
| admit | cstruct-cases.c's `walk` admitted at P2 by force | the census: P1, address-taken |
| and-or-last, do-while-twice, call-args, static-crt (CGO_FAULT) | the raiser's fault, alone, into cgo-ops-control.c | the run against ci's |
| ptr-step (CGO_FAULT) | into cgo-ops-update.c | the run against ci's |
| conv-narrow (CGO_FAULT) | into cgo-ops-arith.c | the run against ci's |

The verb fails when a fault passes or its row is missing, which a temporary no-op fault proved (805fddab6, f3a5255ab).

**The corpus driver** (slices 3 and 4, from cdc5d0160).
- **Shards.** C's run corpora, as `c_list` lists them, run in shards of `CGO_SHARD` programs (default 20). Each shard is raised
  by one process with `--jobs` threads, then measured, built and run `--jobs` at once, and its files deleted.
- **Rows.** A program's row is written whole into `done/`; `rows.tsv` holds them in the list's order.
- **--resume** runs only the programs with no row; a program stopped from outside has none.
- **Crash isolation.**
  - A raiser's own crash (Go's fatal error or panic, exit 2; an uncaught exception, exit 1) splits its shard: each program is
    raised alone, and the one whose lone raise crashes gets a `cgo-raise` row with deterministic evidence.
  - A kill from outside (128+N, "signal: killed", out of memory) gives no verdict: exit 3, the shard left for `--resume`.
  - `CGO_CRASH=ID` plants a real Go stack overflow. `cgo-resume-test.bash` A-E (an uninterrupted run, a group kill, a shard
    kill, a planted crash, a crash then a lone kill) each resume equal.

**The numbers** (MEASURED, the VM, arm64, stage 0, e9e47827a).
- `bin/core-kernel cgo-sample --controls`: exit 0, 618 s, peak 3.2 GB.
- 31 programs: 282 of 287 functions plain (98.3 %), P3/P2/P1/M 44/203/35/5 against the census's 45/205/35/2.
- 30 runs equal to ci's; the 31st, cstruct-cases.c, has no `main`.
- gofmt 0, goi 0, unreachable code 0. vet finds 202 against cf2g's 231: no package above cf2g's, none in own functions (cf2g
  29), `cgo-vet-machine` 0. 13 controls, all refused.
- **The 5 machine functions:**
  - `sum` (c-sample.c) and `shift` (cgo-frames.c): varargs definitions, the ladder's M (Q1);
  - mandelbrot-3's `worker`: a GNU vector value (LD7);
  - cstruct-cases.c's `e_call` (a static with no index) and `run` (a string literal with no static): a unit with no `main` has
    no node program to place them.
  The census's 2 are the varargs pair; the raiser's other 3 are its own limits, not the ladder's.
- **The stratified list** (a9b20d4d4, before the gap fixes): 123 tests, 119 pass, 4 `cgo-goi`, each fixed since (2ca2bcaab; pr58277-1's bound untyped constant acfcd0aaf).
- **The whole corpora are run nowhere yet.** They are the main host's run, heavy:
  `bin/core-kernel cgo --jobs 4 --record`, resumable with `--resume`, over C's 15 run corpora.
  - Expected: about 2,280 programs (§12.7's list), each judged against ci's record.
  - Measured on the VM at `--jobs 2`: the stratified list's 123 tests in 952 s (a9b20d4d4), the sample's 31 programs in
    478 s; the whole corpora's time is the main host's run to measure. The step declares 6 GiB.
  - It writes `test/core/kernel/cgo-results-ARCH.edn`, and from then on `core-kernel-cgo` holds it.

**What remains.**
- Decimal constants that are not integer conversions stay machine: build's `dec-hex` is still private. Making it public under
  Q13's rule is a commit of `arbace/c/build.ae` alone.
- A vector rung (LD7): lanes as a Go array, lane-wise operators, masks as integer lanes.
- Q9 (c)'s later part: musl's linked functions raised too, after which the package's vet count is below cf2g's (§14.7's first
  bar).
- The five machine causes: varargs definitions (a Go `...ci.Arg` rung), GNU vectors, and the no-`main` unit's statics and
  strings.
- The rungs to come of §14.4 (slices, out-parameters, struct references), and math/bits for the bit builtins.
- The cfacts factoring: the facts the census and the raiser each read off the unit, written once (SPEC §15.7, K2-Q11, on
  core-k2-1216).
- §11.7's Q9 and CR4b-Q1-Q13 are ruled.

## 15. C → Rust from the structured dialect (K2, c2r)

K2 of doc/core/PLAN.md §5 (D2: written over CR4a's structured dialect from its first line, as core passes, CRS14 (c)), the
first pair of CRS15 and the route of CRS16 (b): a program's structured unit (§11) raised into Rust forms, printed by repr/rust's
printer, judged by Arbace's own Rust before anything else. It is CR4b's sibling (§14): the same unit, the same ladder's analysis,
another target. Its scope is doc/KERNEL-DEMO-SURVEY.md §8's K2: types, layout, integers, pointers, unions, bit-fields, statics,
symbols, calls, goto's tiers 1 and 2, varargs; its proof GCC's torture `execute` on the hosted target. The namespace is
`arbace.kernel.c2r` (the raiser, slice 2; K2-Q12). Until the user rules, each question of §15.10 takes its recommendation,
marked **(K2-Qn, taken)** where it is used. §15.5 is the measurement this slice was asked for: which Rust runs c2r's output at
check time.

### 15.1 The program: one `no_std` crate, musl beneath it, no ci

- **One crate a program, a module a translation unit** (§11.1's one unit a program). The crate is `#![no_std]` and `#![no_main]`
  (**K2-Q7, taken**), edition 2024; C's `main` is `#[unsafe(no_mangle)] pub unsafe extern "C" fn main(argc: c_int, argv: *mut *mut
  c_char) -> c_int`, started by musl's crt as a C program is; a `#[panic_handler]` calls musl's `abort` (a Rust panic is
  C's abort: status 134; where the program's `abort` is not `noreturn void abort(void)` - declared without noreturn, its own
  function, an object's or a local's name - c2r's own calls, the handler's and `__builtin_abort`'s, go through `c2r_rt::stop`,
  whose extern block is its own: queue 875, after-tag 225; a program defining `abort` with external linkage is refused by
  name, `c2r-reserved`: queue 883, §15.3). Each translation unit is a `mod`; external definitions are `#[unsafe(no_mangle)] pub`, internal ones
  private; a C name that is a Rust keyword is a raw identifier (`r#match`; `self`, `super`, `crate`, `Self` take a suffix).
- **Nothing of ci beneath it.** CR4b keeps ci's loader, crt's address space and ci's call path under its Go because cf2g's Go
  runs on them. c2r's Rust must also run natively (rustc in the oracle tier, the kernel demo's objects linked beside C's), so
  it can depend on nothing but core and musl: no machine tier through ci (§15.2), memory Rust's own (**K2-Q5, taken**), libc
  musl's declared in `unsafe extern "C"` blocks (**K2-Q6, taken**).
- **A runtime module printed into the crate, `c2r_rt`**, in Rust source, no crate dependency: the few helpers where C as ci
  runs it and Rust differ (§15.3): integer division and remainder, float to integer, the null function pointer call, a
  bit-field's store. It grows only by rule, each helper with its probe (§15.5's harness).
- **The TU shape (K3-S1, K3-D1 (a), queue 817)**, the second program shape beside the hosted one: a translation unit as the
  kernel holds it, no `main` needed. Its roots are its definitions of external linkage (and `main` when it has one), each
  printed under its C name, `#[unsafe(no_mangle)] pub` (`unsafe extern "C" fn`, or `extern "C" fn` when safe); its external
  objects are `#[unsafe(no_mangle)] pub static mut` (another unit may write one); the names it declares and does not define
  are its `unsafe extern "C"` block (an object `static mut`, an array of no size `[T; 0]`, indexed through its address as a
  flexible member is). Its `c2r_rt` is the **kernel profile**: no libc, so what C as ci runs it signals (SIGFPE, SIGSEGV) and
  `__builtin_trap`/`__builtin_abort` are `panic!()`, the crate's handler (the demo's, which calls the kernel's `panic()`); an
  `alloca` or a variable length array needs a heap the profile has not (refused `c2r-vla` in the function using one, its
  reason naming the construct, 817's review M3; the kernel builds with `-Wvla`; a one-dimensional VLA parameter needs none).
  A TU is printed as a module (`mod tu`) of its crate's root, which holds the crate's attributes and panic handler.

### 15.2 The tiers and the ladder

Each function stands on the highest rung whose rule its operations meet; every rule is read off the structured unit alone, as
§14.4's (operations, operands and uses, `:c.type`, `:c.res`, the tags' layouts). §14.4's escape rule (an object's fate) is used
unchanged. The rungs, top down:

- **S, safe Rust**: a safe `fn` (`pub extern "C" fn` when external or its address is taken). Admitted when the function holds
  no unsafe operation: no operation whose value is a pointer (a decay only indexed excepted), no `flat.deref` or `place.arrow`,
  no read of a union's member, no static that is written anywhere in the program (a `static mut`; a never-written static is a
  Rust `static`, safe to read), no string literal, no call through a pointer, no call of musl (an extern call is unsafe), no
  builtin but the pure ones, and every direct callee S (a fixpoint over the call graph, §14.4's P3 fixpoint). Every own object is
  a Rust value. It is census's P3 with two differences: a union value is admitted (a Rust union is a value; only reading a
  member is unsafe), and a read-only static is admitted.
- **V, Rust values**: §14.4's P2 (no own object escapes: no `&raw` of a local) but unsafe operations present; an `unsafe fn`
  (or `unsafe extern "C" fn`) whose unsafe operations each stand in an `unsafe { }` block of their own statement (edition
  2024's `unsafe_op_in_unsafe_fn`), so the unsafe share counts operations, not functions. A union object is admitted here too.
- **U, unsafe structured**: §14.4's P1: an own object escapes; it stays a Rust local (or parameter copied to a local) and its
  address is `&raw mut x` (never `&mut x`: no reference to a C object is made, so no borrow rule applies to it). Memory reached
  through pointers is whatever the pointer names: Rust locals, statics, musl's heap.
- **D, dispatch** (KDS §4.4's tier 3): the function's control as `let mut st: u32; 'd: loop { match st { ... } }` over its
  blocks, each expression printed as in U. Caused by: a `cf.br` whose label stands in no C block enclosing it (census's goto
  rule, as §14.4), an `scf.case` or `scf.default` outside its switch's own block (Duff's device), `cf.indirect-br` or
  `core.label-addr` (a label's address is its state number, cast to a pointer where C stores it), a return or jump leaving an
  `scf.stmt-expr`, and labels whose regions cross (below). Measured: a dispatch loop runs on rust-front (§15.5, p16); printed
  since round 9 (§15.3, the dispatch tier).
- **Refused, classed** (no tier; the program's row a class of `test/core/c2r-divergences.edn` with the function named; of a
  function's or a program's several causes the first in one precedence, c2r's `refusal-order`: unraised, setjmp, asm, a frame
  builtin, a wide type, a VLA, va, a nested function's frame or name, an escape (c2r-escape, §15.3), an object's symbol made in
  module asm (c2r-symbol, §15.16), never by the causes' or the functions' names, 768b's L1):
  `core.form` (unraised), `mach.asm` with a non-empty template or an asm goto in `main` or in a function K3-S6's C shim
  cannot take (§15.12: naming another of the unit's functions or a file-scope object; an empty one, an optimization barrier, prints as
  nothing since queue 767: the refinement §14.6 names; ci's builder's lower-asm makes one with an output, `"=` or `"+`, its
  operands' C statements within a small grammar (each input's and output place's effect once, a tied output its input's
  value), the unit's operations after it, so c2r prints those and a dropped output place with an effect as its address, its
  effect once; one lower-asm leaves, input-only or outside its grammar, ci builds as nothing, its operands unevaluated, so one
  with an operand of an effect, a call, `++`, `--` or an assignment, is refused on both sides since 777's M2, ci's
  `asm-effects?` reading the statement's tokens, c2r's `c-effect?` its operands' forms, a superset. **Fixed (review 803)**
  (queue 803's review, M1 and M2: ci and cgo dropped a call gcc makes, their runs agreeing): `asm-effects?` took only an
  identifier before `(` for a call and an operand `asm-operands` could not parse for none; now any call expression is an
  effect, its callee an identifier (sizeof's kin aside), a `]` (`fa[0]()`), a member's name (`s.fp()`, `p->fp()`) or a `)`
  (`(*fp)()`, `((fn_t) p)()`, `f()()`), a `)` closing a cast to a type of keywords alone (`(unsigned long)(x)`) excepted,
  and operands `asm-operands` cannot parse (a statement expression, printed over lines) are an effect: the asm no barrier,
  refused, the safe side. A cast to a typedef's name, `(T)(x)`, counts as a call: a harmless asm refused, never an effect
  dropped. Control: ci's judge test `asm-effects` (test/c/judge_test.ae, test/c/judge/asm-effects.c, one spelling a
  function: `(*fp)()`, `fa[0]()`, `((fn_t) vp)()` and `({ next(); })` were barriers before; an identifier's call, `s.fp()`,
  `p->fp()` and `f()()` were refused already; a pure input, a keyword cast and no operand stay barriers). **Narrowed, ruled by
  the user (2026-12-21, the C line's review F1: "inputs as gcc, outputs refused")**: ci's `asm-effects?` asks the outputs
  only, so an input's effect makes no refusal: the C line's `asm-refs!` (queue 885, item 295) evaluates an empty asm's inputs
  in order, as gcc 15.2 does; an output with an effect outside lower-asm's grammar stays refused (fixture's `o_call`, the
  review's s2); c2r's `c-effect?` stays as it is, a superset. This rule holds as written once the C line is merged: on this
  line alone an input's effect is built as nothing, as before 777's M2, so the two lines merge together. With no optimizer, the
  check-time judge sees nothing of a barrier: a `memory` clobber or a `"+r"` operand constrains an optimizing compiler's
  reordering (a spin loop on a flag a handler sets), which c2r's print drops (no `compiler_fence`, no `black_box`: 670-D51,
  confirmed by the user, 2026-12-18);
  rustc -O's behaviour there is the oracle tier's, 777's L4), a call of setjmp or its kin (Rust has no sound setjmp; the kernel has none), a frame builtin other than
  `__builtin_alloca` (`__builtin_frame_address`, `__builtin_return_address`, `__builtin_apply*`, `__builtin_va_arg_pack`;
  alloca is printed since queue 767, §15.3), a VLA c2r does not print yet (one of more than one variable length, or in a
  struct, a typedef's or a static: §15.3's variable length arrays, printed since queue 799), the wide types Rust lacks
  (§15.3), and a GNU nested function needing a frame per activation of its enclosing function or jumping
  to its label (`c2r-nested`, §15.3's nested functions). **K2-Q4, taken.**
- **Rungs to come, by call graph** (§14.4's, unchanged in their rules, now with Rust's types): a pointer parameter only indexed
  is `&[T]` or `&mut [T]`, one only dereferenced `&T`, `&mut T` or a result, one only used by `->` a reference to the struct.
  Rust adds a condition Go does not need: **the borrow rules**. A reference argument must be made at the call (`&mut x`), used
  only during the call, not stored, returned or compared, and no two arguments of one call may name one object when either is
  `&mut` (C's `f(&x, &x)`); the object must be an own Rust value of the caller (no `&raw` of it elsewhere), so no raw pointer
  aliases the reference (Stacked or Tree Borrows hold by construction). rust-front has no borrow checker (doc/rust/
  FRONTEND-SURVEY.md, RFS5 (a): regions erased), so these rules must imply acceptance: rustc's acceptance is the oracle tier's
  check of them.

**goto's tiers 1 and 2** within S, V and U (KDS §4.4): a label all of whose jumps are forward and stand in blocks it encloses is
a labelled block, `'l: { ...; break 'l; ... }` followed by the label's statements; one whose jumps are all backward is a labelled
loop, `'l: loop { label's statements ...; continue 'l; ...; break 'l; }`, from the label to the end of the region holding the
last jump. The regions of a block's labels must nest (an interval check over the block's statements); declarations inside a
region used after it are hoisted before the region, as CR4b's `hoist-decls` does for Go's goto. Anything else is D.

**Control** otherwise: `scf.if` is `if`; `while` is `while`; `for` is `while cond { 'b: { body } step }` with C's `continue` as
`break 'b`; `do-while` is `loop { 'b: { body } if !cond { break; } }`. `scf.switch` with no fallthrough is `match` on the integer
(ranges `lo..=hi`, alternatives `a | b`, measured, p10); with fallthrough, nested labelled blocks entered by a `match` that
breaks to the case's block (c2rust's shape), C's `break` a `break` to the switch's outer label. Rust's blocks are expressions,
so the comma operator, a statement expression and an assignment used as a value print as block expressions (`{ x = v; x }`):
no hoisting into statements as Go needs.

### 15.3 C's semantics in Rust

- **Integer arithmetic (K2-Q3, taken).** Every `+ - *`, unary `-` and shift of the unit's arithmetic types prints as the
  `wrapping_*` method of the operand's Rust type (signed and unsigned alike: Rust's unsigned `+` also panics on overflow when
  checks are on); `& | ^ !` and comparisons are Rust's operators. The integer promotions and the usual arithmetic conversions are
  the unit's explicit `num.conv` (§11.2, Q3) and print as `as` casts, whose integer-to-integer meaning is C's (truncation, sign
  extension); a comparison's `int` value is `(a < b) as i32` where it is used as a number. Signed overflow wraps (CR4b-Q2's
  ruling holds for c2r). The judge runs with overflow checks on (§15.5), so a plain operator c2r should have printed as
  `wrapping_*` is a failing test, not a silent wrap (probe r03: the check fires).
- **Shifts**: `wrapping_shl`, `wrapping_shr`, whose count is taken modulo the width, as ci masks it (x86's rule for 32 and 64
  bits; C's narrower operands are promoted first). `>>` of a signed type is arithmetic in both.
- **Division and remainder** by a non-constant: `c2r_rt::sdiv`, `srem`, `udiv`, `urem`, which raise SIGFPE through musl's
  `raise` on a zero divisor and on MIN / -1, as ci's `SDiv` (Rust's `/` panics on both, `wrapping_div` panics on zero);
  **K2-Q9, taken.**
- **Float to integer**: `c2r_rt::f2i32` and kin, cvttsd2si's rule as crt's (NaN and out of range give the minimum), where Rust's
  `as` saturates; integer to float and float to float are `as` (round to nearest, as C). rustc never contracts `x*y + z` into a
  fused multiply-add, so the explicit conversion CR4b needs (§14.3) is not needed.
- **Pointers and provenance.** A C pointer is a raw pointer of its pointee's Rust type, `*mut T` (`*const T` for a pointer to
  const). Arithmetic is `wrapping_add`, `wrapping_sub` or `wrapping_offset`, never `add` or `offset` (Rust's in-bounds
  requirement; C's one-past and the out-of-bounds arithmetic ci tolerates); a difference is integer arithmetic on the addresses
  divided by the size (`offset_from` requires one object). A pointer to integer is `p as usize` (Rust's exposed provenance),
  back `a as *mut T`; comparisons compare addresses; a cast between pointer types is `as`. Rust's raw pointers carry no
  type-based aliasing, which is ci's (and gcc's `-fno-strict-aliasing`) behaviour; no reference is ever made from a raw pointer
  below the rungs to come. `volatile` accesses are `read_volatile` and `write_volatile`.
- **Unions** are `#[repr(C)] union`s with every member `Copy`; writing a member and reading another is Rust's defined
  reinterpretation of the bytes (probe q06: runs). Unlike CR4b, a union object is a Rust value, not crt memory.
- **Structs and layout.** `#[repr(C)]` structs, `#[repr(C, packed(N))]` and `#[repr(align(N))]` from the checker's layout (packed(N)
  where the checker aligns the struct under its fields, gcc's packed and aligned members: each field aligned at most N; a
  union so aligned is not yet); a trailing array of no size (C's flexible member) or of size 0 (gcc's) is a `[T; 0]` field,
  its value `[]`, indexed and decayed through its address (`(&raw mut s.r as *mut T).wrapping_add(i)`: a Rust index would be
  out of bounds); each type is followed by `const _: () = assert!(size_of::<S>() == N && align_of::<S>() == A && offset_of!(S, f) == O ...)` with
  the checker's numbers (KDS §4.1). At check time the judge compares rust-front's own layout of each type (mono's layouts are
  native, §15.5) with the unit's `type.layout`; rustc checks the assertions in the oracle tier.
- **Bit-fields**: one private integer field per storage unit at the checker's offset, read and written by `#[inline(always)]`
  accessors `get_NAME` and `set_NAME` that mask and sign-extend; unnamed padding explicit `_pad` fields (KDS §4.1).
- **Anonymous members** (C11 6.7.2.1 p13; K3-S3, queue 816): a struct or union member of no name is a field `__anon_N` (N in
  order, past every name C can write for a member of the record, its anonymous members' members' too) of the anonymous type's
  own `#[repr(C)]` struct or union, named by its container and field (`outer__anon_0`, nested `outer__anon_0__anon_1`: from
  the C definition alone, the same in every unit; an untagged record a named member holds `dev__pos`, one no member holds its
  typedef's name, else `anon_` and its content's hash: §15.12's L6); a member of it is reached by its path, `s.__anon_0.__anon_1.y`, found from the
  checker's resolution of the name; a union on the way, the record the path starts in included, makes the access unsafe, and
  c2r checks that against the C records (`c-union-member`: a safe fn touching a union's member is c2r's error, Rust's E0133,
  which rust-front does not check); a bit-field inside is its struct's run with its accessors. In an initializer the anonymous member is the
  subobject in its place (braced or elided as any member), and a designator naming a member inside goes through it
  (`.y = 1` is `.__anon_0.__anon_1.y = 1`); a positional element after such a designator is not yet.
- **Statics**: a file-scope or block-scope static is a Rust `static` when nothing writes it and no address of it is stored where
  it could be written through and its type holds no raw pointer (a Rust `static` must be `Sync`), else `static mut`; a static's
  address is always `&raw mut S` or `&raw const S` (edition 2024 denies a reference to a `static mut`, `static_mut_refs`). An
  initializer holding an address is `&raw` in the static's initializer (valid in a Rust static; a whole static's address or a
  static array's first element, and the statics so named are printed too); one whose value is an address
  as an integer (`(long)&x + 4`) is not const-evaluable: the static is set by an initializer function in `.init_array` (musl
  runs it before `main`), or classed (KDS's R7) until then. String literals are private statics `[u8; N]` with their NUL, a
  pointer to one `&raw const STR_n as *const c_char`; a wide one (`L"..."`, `u"..."`, `U"..."`) a static of its element type,
  `[i32; N]` for wchar_t; a string literal indexed (`"abc"[i]`) through that pointer. A block-scope static's initializer is
  constant as a file-scope one's (numbers, string literals, a whole static's or a function's address, lists of them).
- **`__func__`** (C11 6.4.2.2; K3-S2, queue 816; gcc's `__FUNCTION__` and, in C, `__PRETTY_FUNCTION__` the same name, repr/c's
  macros for it): the function's C name as a string
  literal's static, `STR_n`, so `&raw const STR_n as *mut c_char` where it decays, indexed, compared as an address, `sizeof` the
  checker's constant. It shares the static of a string literal of the same bytes: C makes `__func__` an object of its own,
  so `__func__ == "main"` in `main` is 1 here, where gcc gives 1 or 0 as its linker merges string constants or not.
  `&__func__` (the array's address) is not yet ("an address of no place").
- **Initializers** as ci's builder fills them (C23 6.7.11; `arbace.c.build`'s `fill`, `fill-list`, `fill-designated`): a
  list's elements, its designators among them (a member, an index, a GNU range, a path of them), put into a tree of the
  object's subobjects, braces elided taking as many elements as the subobject needs, a later initializer of a subobject
  replacing the earlier; the tree printed as Rust's literal by member or element in order, the rest zero. A list with both a
  designator and an effect is not yet (Rust evaluates a literal's fields in the members' order, C in the list's), as is an
  overwritten initializer with effects (gcc drops its effects).
- **Compound literals** (C23 6.5.2.5: an unnamed object, initialized each time it is evaluated, living to the end of the
  enclosing block). Only read (each consumer a load: `return (struct A) {..}`, `a.c = (struct S) {..}`), it is its value, the
  Rust literal. Otherwise (its address taken, an array decayed, a member written) it is a Rust local of the enclosing C
  block, declared zero at the block's head, `let mut clN: T = ZERO;`, and the compound literal is the place
  `*{ clN = INIT; &raw mut clN }`: set where C evaluates it, in C's order, its lifetime the block's (a loop's body a block
  each iteration). An expression's regions (a condition, `?:`'s arms, a comma's parts) are no block: their compound literals
  belong to the C block around the expression; a statement expression's body is one. At file scope (a static's initializer)
  not yet.
- **Uninitialized locals**: Rust requires a value; c2r prints the type's zero (`0`, `[0; N]`, a struct of zeros, a union by its
  first member). A program reading an indeterminate value differs only in undefined behaviour, classed.
- **Calls.** Direct calls by name; a function pointer is `Option<unsafe extern "C" fn(..) -> R>` (the null niche: C's size),
  called by `match f { Some(g) => g(..), None => c2r_rt::null_call() }` (no core method; probe q11 runs), `null_call` raising
  SIGSEGV as ci's fault does. A function pointer converted to another prototype, to a pointer or to an integer and back, and
  two compared, go by its bits: `{ let x: Option<F> = e; unsafe { *(&raw const x as *const T) } }` (Rust has no `as` between
  them; raw pointers only, no transmute), a function's address a constant a static may hold. A call's arguments are bound to
  temporaries in ci's order (right to left, CS31 (a)) where two of them have effects that could interfere, as CR4b-Q6 (a);
  Rust otherwise evaluates operands left to right, and an assignment's right side before its place. An update of a place with
  effects (`*--p += 1`, `a[i++] *= 2`) binds the place's address once, `let q = &raw mut PLACE;`, and reads and writes `*q`,
  as ci evaluates the place once.
- **Varargs.** A call of a variadic function (printf) passes the unit's promoted arguments to musl's declaration
  `fn printf(fmt: *const c_char, ...) -> c_int` (probe q03: runs, printf's output ci's). A variadic definition is `unsafe extern
  "C" fn f(n: c_int, mut args: ...)` reading `args.next_arg::<T>()` (`c_variadic` is stable since 1.99.0, KDS §1.6); `va_list`
  passed on is `VaList`; `va_copy` is `.clone()`.
- **Wide types.** `__int128` and `unsigned __int128` are `i128`/`u128`, their arithmetic C's as any integer's (`wrapping_*`,
  `c2r_rt`'s division), passed through `...` as words (the variadics below); gcc's `__builtin_add_overflow`, `_sub_` and `_mul_`
  storing into one (queue 799, pr84169) compute the exact result of operands of 64 bits or less in `i128` (`u128` for two
  unsigned 64-bit factors), its overflow a negative value into `u128` or a value above `i128::MAX` into `i128`, none in the
  result's own type; a 128-bit operand of theirs is not yet. `long double` (and `_Float64x`) is x87's 80 bits in a `u128`, its
  arithmetic `c2r_rt`'s `f80_*`, a port of crt's (queue 818, 818-D1), and `_Complex` a `#[repr(C)]` struct of its two parts,
  its operators ci's builder's (818-D2); both refused `c2r-wide` by name where no Rust type passes them (§15.13).
  `_BitInt(N)` of any N, `_Float128` and the decimal types are classed `c2r-wide`: a `_BitInt(N)` of N up to 128 needs its N
  bits kept on every store and operation (masked as CR4b's, its overflow at N bits, its conversions from N bits), not printed
  yet (queue 799 left it: the corpus holding them, gcc-bitint-run, is outside te10, the mirror and c2r-sample, and most of its
  programs hold wider ones too); `_Float128` a second format of the same port (binary128). Fixtures:
  test/core/kernel/c2r-int128.c, c2r-ldouble.c, c2r-ldouble-refusals.c, c2r-complex.c.
- **GNU vectors** (round 8; ci's builder's CS320 (a): `vec-binary`, `vec-unary`, `vec-shuffle`, `vec-as-array`). A vector
  type is `#[repr(C, align(N))] #[derive(Clone, Copy)] struct VecT { v: [T; L] }` (`VecI32x4`, one a lane type and count), N the
  checker's size and its alignment (GCC's: a vector is aligned to its size), held by its layout line `size_of == N &&
  align_of == N && offset_of!(VecT, v) == 0`; a vector is a Rust value, passed, returned, copied and held in structs, unions
  and statics as one. Each operator is a safe helper printed once a program, `fn vec_i32x4_add(a: VecI32x4, b: VecI32x4) ->
  VecI32x4`, its lanes set in a `while` loop over the lane index, as ci's builder computes each lane: `+ - *` the lane type's
  `wrapping_*` (ci computes them in the promoted type and truncates: the same bits); `/` and `%` `c2r_rt`'s `sdiv`, `srem`,
  `udiv`, `urem` on the promoted lanes (`c2r_rt::sdiv_i32(a.v[i] as i32, b.v[i] as i32) as i8`: SIGFPE on a zero divisor
  and on MIN / -1 of `int` and wider, none for a narrower lane, as ci); `<<` and `>>` `wrapping_shl`/`wrapping_shr` on the
  promoted lane by the count as `u32` (modulo the promoted width), truncated; `& | ^` and `~` the operators; unary `-`
  `wrapping_neg` (a float lane's `-`); float lanes `+ - * /`. A scalar operand is converted to the lane type and broadcast,
  `VecT { v: [x; L] }` (x evaluated once), as ci's builder takes it (cstruct's implicit conversion of a scalar to the vector
  type, a `num.conv` with no cast's head, is that broadcast). A comparison gives each lane `-1` where it holds, else `0`, in
  the signed integer of the lane's size (`VecI64x2` for `VecF64x2`'s). A lane `v[i]` is the place `v.v[i]` of the vector's
  place (cstruct's `place.index` over the vector's `flat.load`, that load's only use), read, assigned and updated as any
  array element's; a vector value's lane is read as `(..).v[i]`. A cast between vector types of the same size, or between a
  vector and a scalar of its size, is the bits (§15.3's `reinterp`, raw pointers only), as ci copies the bytes; a vector's
  compound assignment is the operator's helper. Initializers fill the lanes as an array's (ci's `vec-as-array`), the elided
  lanes zero, a vector from a vector expression whole. `__builtin_shuffle (a, [b,] m)` is a helper whose lane i is lane
  `(m.v[i] as usize) & (2L - 1)` of a then b (masked to their number, as ci); `__builtin_shufflevector (a, b, i...)` a helper
  of its constant indices modulo the lanes there; SSE2's `__builtin_ia32_cmplepd`, `cmpltpd` and `cmpeqpd` give each double
  lane all ones (`f64::from_bits(u64::MAX)`) or `0.0`, and `movmskpd`/`movmskps` the lanes' sign bits by `to_bits`, lane 0
  the lowest. `__builtin_convertvector` is not printed: repr/c's reader refuses its type argument under gnu23 (a fixture's line, round 8) and no program of the corpora uses it. No SIMD intrinsic, no
  `core::simd`: the route runs the helpers as it runs any loop. Fixture: test/core/kernel/c2r-vectors.c.
- **`__builtin_constant_p` and `__builtin_object_size`** (K3-S4, K3-D4 (a), queue 817): the checker's fold, the constant
  printed and the operand never evaluated. `__builtin_constant_p` is gcc 15.2's `fold_builtin_constant_p` at `-O0`
  (gcc/builtins.cc:9145-9187; **decision 51, ruled (the user, 2026-12-19): "Refine as gcc folds"**, refining K3-D4 (a)): 1
  when its operand has the checker's constant value (an integer, floating or null-pointer constant, the folds gcc's front end
  makes too, `1 ? 2 : x`; lines 9152-9155), and 1 for a string literal's address after STRIP_NOPS (`"abc"`, `&"abc"[0]`,
  either converted to a pointer type, or outermost to an integer of a pointer's width: lines 9156-9163; arbace.c.check's
  `string-address?`); else 0 (a pointer expression past it, `"abc" + 1` and `&"abc"[1]`, another object's address, a side
  effect, an aggregate: lines 9172-9178; what gcc leaves for later is 0 at `-O0`). ci's builder takes the checker's value,
  so ci and c2r answer alike; the kernel's trace_puts and trace_printk choose their arm by a string literal this way. ci's
  test test/c/run/constant-p-string.c checks itself. Wide strings and a string's offset or conversion to an integer inside
  another conversion are 0 here (gcc: 1 for a wide string), outside the kernel's use. **R8, a class for the oracle tier, for
  what only gcc's optimizer folds** (817's review, L7): at `-O1` and above gcc folds every operand inlining or constant
  propagation proves constant (an inlined argument, `static inline int f(int n) { return __builtin_constant_p(n) ? .. : ..;
  }` called with 3; a local whose value is known, a `static const` object, `x + 1` of a known x), where ci and c2r answer 0;
  the kernel's two arms agree by contract, so only code size differs, and a program whose output shows it is classed so
  against gcc's run, never against ci's. For c2r-constant-p.c gcc at `-O2`/`-Os` is expected (worked out by the review,
  not run) to print `not 1 1 1`, `ilog2 12 3 12 calls 0`, `pick 103 105` and the objsize line of FORTIFY's class. `__builtin_object_size` as ci's builder answers with FORTIFY off (KDS §4.7): `(size_t)-1` for types 0 and 1,
  0 for 2 and 3, `__builtin_dynamic_object_size` -1 (gcc at `-O2` computes the size of a known object: that difference is
  ci's, the same class's). Fixture test/core/kernel/c2r-constant-p.c; the control constant-p-zero (always 0, D4 (b): the
  run).
- **Builtins**: `__builtin_expect` dropped; `clz`, `ctz`, `popcount`, `bswap`, `ffs` the integer methods (`leading_zeros`, ...);
  `memcpy`, `memset`, `memmove`, `memcmp`, `strlen` calls of musl's, as C calls them; `__builtin_unreachable` and `__builtin_trap`
  musl's `abort`; NaN and infinity constants by their bits (`f64::from_bits`); atomics through `AtomicT::from_ptr` (stable
  since 1.75). A `__builtin_X` that is the library's X (ci's builder's `builtin-aliases`: `__builtin_memcpy`, `__builtin_strncpy`,
  `__builtin_strlen`, ...) is a call of musl's X, as ci's builder calls it by name. `__builtin_add_overflow`, `_sub_` and
  `_mul_` as ci's builder (`overflow-call`, gcc's rule for mixed types): the exact result in `i128` (in `u128` for a product of
  two unsigned 64-bit operands), its wrap `e as R` stored through the third argument, the flag `r as i128 != e`. The
  classifications (`isnan`, `isinf`, `isfinite`, `isnormal`, `signbit`) and the quiet comparisons (`isunordered`, `isgreater`
  and kin) as ci's natives: each operand as `f64`, infinity by its bits; `__builtin_prefetch` its arguments' effects alone.
- **The dispatch tier** (§15.2's D, round 9; c2r's `d-plan`, `d-flat`, `d-body`). A D function is printed as its hoisted
  declarations, `let mut st: u32 = 0;` and `'d: loop { match st { 0 => { .. } 1 => { .. } .. _ => { .. } } }`.
  - *What is flattened.* The statements holding a state's entry: every statement enclosing a C label that a goto or `&&`
    names, and for a case of a switch outside the switch's own block (Duff's device) every statement from that switch down
    to the case. Every other statement keeps §15.2's structured form (`if`, `while`, `loop`, `match`, labelled blocks); a jump
    in it to a state is `st = N; continue 'd;` (a labelled `continue` leaves any inner loop or block expression). A flattened
    `if` is a test jumping to its else state; a loop is three states (its test, its continue point after the body, its end),
    C's `break` and `continue` jumps to them; a switch is a `match` on the selector whose arms jump to its cases' states (no
    default: to the end), each case starting its state wherever it stands; a block is its statements.
  - *The states.* State 0 is the entry. The C labels jumped to are 1 to K in the text's order, so a label's address is never
    null; the flattened statements' states follow, in the stream's order. The arms stand in the stream's order, the last one
    `_` (the match exhaustive without a panic). A function with a computed goto names every state's arm and adds `_ =>
    c2r_rt::null_call()`: a state number its labels never gave (another function's label address, undefined in GNU C) faults
    as a jump to no code, never landing at the last state (768b's L2). A statement after a jump or a return and before the next state is never
    reached and not printed.
  - *Declarations.* Every local the states declare is hoisted to the function's head as `let mut x: T = ZERO;` (§15.3's zero)
    and set where C initializes it. A local of an inner C block so lives across states, and keeps its value where a goto
    skips its initializer, as ci's slot does. Each local of a D function has one name (`x`, `x_1`, ...), `st` reserved; an
    escaping one is `&raw mut x` as in U; statics and compound literals as elsewhere. A statement's own block that holds no
    entry keeps its `let`s.
  - *A computed goto.* `&&L` is L's state number as the pointer's type (`2usize as *mut u8`), constant, so a static's table
    holds it (rust-front's CTFE evaluates the cast since G14). `goto *p` is `st = p as usize as u32; continue 'd;`. GNU's
    label difference `&&a - &&b` is the states' difference, a constant, and `&&b + d` the pointer moved by `wrapping_add`,
    so the pair gives a's state back (pr70460's static table of differences).
  - *Causes the printer finds.* Labels whose regions cross, or a label jumped to both forward and backward, fail goto's tiers 1
    and 2 (`resolve-labels`, cause `:dispatch`); the function is then printed again on D.
  - *A jump out of a statement expression alone* (census's only cause `jump-out-of-stmt-expr`): the function is printed
    structured first, since Rust's `return`, `break 'l` and `continue 'l` (and tier 1's `break 'go_L`) stand in a block
    expression as C's do. It is printed on D only when that fails, and its row gives the rung it is printed on.
  - *Not printed.* A goto to a label of an enclosing function (GNU's nonlocal goto from a nested function, pr51447's `bar`: a
    jump out of a frame, as longjmp's) is refused, `c2r-nested` (queue 753); a case inside a statement expression is not yet
    (ci's checker refuses it since queue 680, as gcc). A nested function's labels and
    gotos are its own, not its enclosing function's states.
  - *ci and jumps out of statement expressions.* Until queue 680 ci's run, the judge's reference, dropped a jump out of a
    statement expression: `return`, `continue` and `goto` there went on with the statement expression's slot, its stale value
    (round 9's finding, on ci's own: `1 + ({ if (n < 0) return -100; n * 2; })` gave 1 for n = -1), and the fixture's such
    jumps were never taken (670-D40 (a)). Since 680 (its fixture test/c/run/stmt-expr-jumps.c) ci takes them at eval and AOT,
    and the fixture takes each, as well as not: a `return`, `break`, `continue` and `goto` out of a statement expression in
    D functions (`into`, `cross`) and in ones printed structured (`sx`, `sxr`), and a `continue` and a `break` in an inner
    loop's condition, the outer loop's (`sxc`). Taking them found four faults of c2r's printing, all fixed: a loop whose
    only `continue` stands in an inner loop's condition or step printed `break 'cN` with no block `'cN` (`loop-continues?`
    skipped a nested `for` whole, its body alone the inner loop's); a statement expression with a declaration inside, as a
    declaration's initializer, left its declaration's marker unprinted (`finish-lets` did not finish a `let`'s initializer);
    a statement expression's constant value as a method's receiver was an unsuffixed literal (`{ ..; 3 }.wrapping_add(1)`,
    rustc's E0689), now suffixed (`3i32`), as `typed-lit` suffixes a constant receiver (`sxk`, `sxm`); a struct's member of a
    statement expression with statements (`({ struct large t; t.x = 2; t; }).x`, 20020320-1) printed the block's statements
    and no value (`{ ..; t.x = 2; }`): the place is read, the member the block's (`{ ..; t }.x`), and a value's member that
    no place operation consumes is read where it stands (`sxp`). Fixture test/core/kernel/c2r-sxj.c (the user's sxj-1 (b))
    is ci's own test/c/run/stmt-expr-jumps.c less its long double and setjmp rows (c2r refuses both, which would refuse the
    whole program), 69 rows of 34 functions, and six functions of K2's for the faults its rows do not reach (a declaration
    inside an initializer's statement expression, a literal receiver in a let, a struct's member of one, a static's, an
    unused place value: 20000703-1); each of the four fixes undone, it fails.
  - *Checks.* Fixture test/core/kernel/c2r-dispatch.c covers a goto into a loop's body with its locals (one addressed), Duff's
    device, a computed goto through a static table and a local compared, jumps out of a statement expression taken and not,
    and crossing regions; c2r-sxj.c the jumps out of statement expressions of ci's fixture. Control `dispatch-state` (a goto to a C label lands at the next state) is caught by the run,
    and `dispatch-addr` (queue 753: a label's address `&&L` the next state's, so a computed goto's state is corrupted;
    c2r-controls.c's `cgoto`, a static table of three label addresses) by the run too.
    The controls of 768b's and 777's reviews raise a fixture refused unfaulted, the refusal skipped (bin/lib/core/c2r's
    NAME:JUDGE:PATH): `nested-reenter` (c2r-nested-reentered.c's owner lowered with one static: walk 0 against walk 60) and
    `escape` (c2r-nested-escape.c's escaping nested function printed: the last activation's value against ci's dead frame's),
    each caught by the run.
- **Variadics** (round 10, over G6 and G15, §15.5). ci's `va_list` is one pointer (`typedef void *__builtin_va_list`, repr/c),
  passed and copied by value, `va_arg` reading the 8-byte slot it points at and advancing it; Rust's is `core::ffi::VaList`,
  whose clone is `va_copy` and whose drop is `va_end`. A C object is a va_list by its declared type's name (`va_list`,
  `__gnuc_va_list`, `__isoc_va_list`, `__builtin_va_list` and the program's typedefs of them: the checker's type is `void *`).
  - A variadic definition is `unsafe extern "C" fn f(n: i32, c2r_va: ...)` (Rust's rule for a C-variadic function; `c2r_va` a
    reserved name, a C name `c2r_va` suffixed `_`), V by the call graph, its calls in unsafe blocks.
  - A va_list local is `let mut ap: core::ffi::VaList;`, declared with no value (it has no zero), a va_list parameter `ap:
    core::ffi::VaList` (of the program's functions and of libc's: musl's `vprintf`, `vsnprintf` and kin in the extern block).
  - `va_start(ap, n)` is `ap = c2r_va.clone();` (a second `va_start` after `va_end` another such assignment); `va_copy(aq, ap)`
    is `aq = ap.clone();`; `va_end` prints nothing (the old value's drop at the next assignment or the scope's end is `va_end`).
  - A va_list read as a value, an argument to a va_list parameter above all, is its clone (`vprintf(fmt, ap.clone())`): ci
    passes the pointer by value, so the callee's `va_arg` never moves the caller's list, and the clone keeps that in Rust with
    no liveness analysis.
  - `va_arg(ap, T)` is `unsafe { ap.next_arg::<T>() }`, an operation with an effect (bound in ci's order among a call's
    arguments, read once where its value is dropped). T is a type `next_arg` takes (`VaArgSafe`): `i32`, `u32`, `i64`, `u64`,
    `f64` and raw pointers, which are C's promoted types. A narrower type (`char`, `short`, `float`, `_Bool`: undefined in C
    after the promotions) is read as ci reads it since queue 864 (864-D1: the promoted slot narrowed); a function pointer, a
    va_list in a struct or in a static (behind a pointer: 818-D5, and 864-D2's va_start and va_copy through one), a va_list
    converted, compared, passed to a `...` or to a parameter of another type, and the address of a function with a va_list
    parameter are refused, classed `c2r-va`.
  - *Words* (queue 799). A value `next_arg` cannot read (a struct, a union, a GNU vector, `__int128`, `unsigned __int128`)
    passed to the program's own variadic function goes as its bytes in u64 words, ceil(size / 8) of them, each
    `c2r_rt::va_word(p, n)` over the value bound once (its argument bound as `bound-args` binds an order-sensitive one, ci's
    right-to-left order kept); `va_arg(ap, T)` of such a T reads as many `next_arg::<u64>()` in order into a zeroed T's bytes
    (`c2r_rt::va_put`). Both ends are the crate's: within the program the words agree by construction, on rust-front's route
    and natively; an outside C caller passing such a value to a printed variadic function would pass it by the ABI's
    classification instead (a struct of one INTEGER eightbyte agrees, x86-64's SysV; a wider one, a float's or a 128-bit
    integer does not), which a whole program never has. Such a value passed to a function not the unit's (`printf`) stays
    not yet. A constant such argument is bound with its type's suffix (`129127208515966861312i128`), never as a bare
    literal, Rust's i32 (799's review, H3). Fixture: test/core/kernel/c2r-va-words.c (its `lit` line: 128-bit constants, large,
    small and negative); control `va-words` (the words read back in reverse).
  - The callers' arguments past the fixed ones are the unit's promoted values (`num.conv`, as for printf): `c as i32`, `f as
    f64`, a constant suffixed (`2.5f64`); rustc refuses a missing cast (E0617, G15), as the front does, the control
    `va-promote`. A struct passed to `...` stays not yet (VaList cannot read it back).
  - Fixture: test/core/kernel/c2r-variadic.c.
- **GNU's nested functions** (queue 753; c2r's `nested-frames`). gcc reaches an enclosing function's frame from a nested one
  through the static chain, and a nested function's address is a trampoline built on the stack per activation. Rust has
  neither (a fn pointer carries no environment, a closure that captures is no `extern "C" fn`), so:
  - *The function.* A nested function is a function of the module under its C name, printed as any other (a nested
    definition in its enclosing function's body prints nothing there); calls by name and its address (`Some(f2)`, an `unsafe
    extern "C" fn`) are as for any function. Its labels and states are its own (§15.3's dispatch tier).
  - *The objects it names.* A local or parameter of an enclosing function that a nested function names (a value of the
    enclosing tree used inside the nested function, by the unit's operands) is a `static mut` of the module, named
    `OWNER_NAME` (unique, `_` suffixed), zero at first and set where C initializes it (`(&raw mut S).write(v)`, a local of a loop
    body on every pass); every use, the owner's included, is the static's (§15.3's static mut spelling). A parameter keeps its
    Rust parameter, the static set from it at the function's head.
  - *The rule.* One static stands for the owner's one live frame, which holds when the owner is never active twice: no path
    of the call graph leads from the owner back to it. The graph is census's callees (an enclosing function's include its
    nested ones'), a call through a pointer and a call of a function not the unit's (musl's qsort calls its comparator) each
    reaching every function of the unit whose address is taken, in a function or in a file-scope initializer (`static int
    (*fp)(int) = walk;`, a table of function pointers: 768b's H1). The check is the unit's alone. A signal raised by a fault
    (SIGFPE, SIGSEGV) or arriving asynchronously, whose handler re-enters an owner that calls no external function, is outside
    it (768b's L5): `raise`, `kill`, `alarm`, `signal` and `sigaction` are external, so a handler the program installs and
    raises itself is seen.
  - *Refused* (`c2r-nested`): an owner that may be active twice (a frame per activation is gcc's trampoline), and a goto to
    an enclosing function's label (a jump out of a frame). *Refused* (`c2r-escape`, 777's M5, L2): a capturing nested
    function whose address is returned by a function enclosing it (a sibling's return is inside the owner's activation:
    defined, printed), stored into any place but a local of the unit (a global, a member reached through a pointer), or given
    to `atexit`, `at_quick_exit` or `on_exit` (768b's M1): called after the frames it names ended it reads them, undefined in GNU
    C, where one static would read the last activation's. The address is followed (c2r's `escapes`) through conversions,
    loads, casts, arithmetic, an `scf.if`'s yields (a conditional) and a local's initializer or store and its loads back (an
    element or member of a local aggregate too); not through a call's argument (a callee storing it) or a call's result. A
    defined program storing one into a global and calling it while the owner is active (768b's n14) is refused too: the rule's
    price. *Not yet:* a block-scope static or an over-aligned object
    (`:talign`, `:dalign`) named by a nested function, a value other than a local or parameter, and a nested function's name
    defined twice in the unit or another file-scope name's: a file-scope object's (two Rust items of one name, rustc's E0428;
    768b's H2), a declared function's or a builtin's a call names (`abs`: GNU C's scope makes the call the nested function's,
    ci's builder and c2r take the builtin; 768b's M3).
  - *Names.* A local or parameter named as a module static (a file-scope object's, a captured object's `OWNER_NAME`, a block
    static's, every block static named before any function is translated: 777's M4) is printed `c2r_l_NAME`, `_` suffixed
    until free: a let binding shadowing a static is rustc's E0530, which rust-front does not model (768b's M2; the oracle tier's
    rustc sees it). A nested function named as a local or parameter of its top-level function's tree is not yet (the local
    hides it in GNU C, the Rust local hides the module's function: rustc's E0618, 777's M6). Every name c2r makes is in the
    prefix `c2r_` (a temporary `c2r_a1`, `c2r_mark`, `c2r_r`, `c2r_l_NAME`, `c2r_va`), and a C name in it is printed
    `c2r_c_NAME` (§15.1, 777's M1).
  - Fixtures of 768b's review: c2r-nested-global-fp.c and c2r-nested-global-table.c (H1, refused), c2r-nested-var-name.c
    (H2, not yet), c2r-nested-escape.c (M1, refused), c2r-nested-libc-name.c (M3, not yet), c2r-nested-clash.c (M2, printed).
  - Fixtures: test/core/kernel/c2r-nested.c (every shape: a captured local written through a pointer to a nested function
    called back, a loop body's local, a parameter, a struct and an array, two levels, qsort's comparator, no capture, a nested
    function's block static, a computed goto through the owner's label pointer) and c2r-nested-reentered.c (refused).
- **A block-scope extern object** (777's H1). `extern int g;` in a block declares no object of the block's: its uses are the
  file-scope object's static (or the extern's, an object not the unit's), no `let` printed, a nested function naming it no
  capture. Fixture: test/core/kernel/c2r-block-extern.c.
- **Reachable functions** (777's M3). The functions printed are those main reaches through calls, addresses and the
  file-scope objects a reached function names, an object's initializer naming functions and objects (a command table's,
  `static int (*cb)(int) = leaf;`). An address under sizeof's or alignof's unevaluated operand (`sizeof(&walk)`, a
  `core.query`) counts neither there nor among the taken functions of the nested functions' rule (777's L1). Fixture:
  test/core/kernel/c2r-table-fn.c.
- **alloca** (queue 767; `c2r_rt::alloca`). `__builtin_alloca(n)` is `c2r_rt::alloca(n)`: a block of musl's `malloc(n + 16)`,
  its first word the link of a list whose head is `c2r_rt`'s static, the caller given the block 16 bytes in (malloc's 16-byte
  alignment kept, gcc's BIGGEST_ALIGNMENT on amd64). A function that calls it marks the head at its entry (`let c2r_mark =
  c2r_rt::alloca_mark();`) and frees the blocks above the mark at every exit (`c2r_rt::alloca_release(c2r_mark)`): a return's
  value is computed first (`return { let c2r_r = e; release; c2r_r }`), the tail's too, and a function falling off its end
  releases there. A block lives until its function returns, as C's, in a loop too; a recursive activation's blocks are its
  own. A function left by longjmp is refused anyway (setjmp), and by `exit` needs no release. alloca's other spellings
  (`alloca`, `__builtin_alloca_with_align`) stay `c2r-frame`. Fixture: test/core/kernel/c2r-alloca.c (a block read back,
  blocks in a loop, the alignment, a size of 0, a void function's end, an early return, recursion, a dispatch-tier function, a
  struct in a block).
  A block returned by its function or stored outside its locals (a global, through a pointer not into a block of its own)
  is refused, `c2r-escape` (used after the return it reads a dead frame, undefined in C; 777's L6). The controls
  alloca-release-first (a 1 MiB block, which musl's malloc maps and free unmaps, read in a return's value) and alloca-leak
  (2000 calls' 32-byte blocks noted by address: released, musl's malloc hands out 138 again and again, never released 2000)
  each make the run differ (bin/lib/core/c2r's c2r_faults, 777's test gaps).
- **Variable length arrays** (queue 799; cstruct's place.local regions, c2r's `vla-decl`). cstruct raises a VLA's sizes as its
  `place.local`'s regions (`vla-sizes`), outermost first, each the size's operations and its value yielded: evaluated where the
  declaration stands, as C evaluates them, once (`char b[k++ + 3]`); the declarator's form keeps them as written, so the lowering
  back to C forms is unchanged (test/core/cstruct.edn's place.local: `:regions [[:rest :value]]`). c2r prints the array as its
  first element's pointer, `let a: *mut T = c2r_rt::vla(&raw mut c2r_vbN, LEN, SIZE) as *mut T`: `c2r_rt::vla` frees the block
  the declaration took when it last ran (a jump back before the declaration, a loop's next pass: the earlier array's lifetime
  over, gcc's deallocation, PR 19771), takes LEN elements of SIZE bytes from musl's malloc after a 16-byte header holding their
  size, and records the block in `c2r_vbN`, a local of the function's head (null), freed at every exit with alloca's release
  (the same return wrapping). Its decay is the pointer, its `sizeof` the header's size (`c2r_rt::vla_size`: the bytes fixed at
  the declaration, the length's variable changed after or not); the sizeof's operand is the `core.query`'s region, a
  reference to the array, read by c2r (no operation added). A recursive activation's arrays are its own (`c2r_vbN` a local),
  the dispatch tier hoists the pointer as any declaration (vla-dealloc-1, 20040811-1: a goto back before it). Not yet (refused
  `c2r-vla`): more than one variable length, or a fixed length of a variable element (`int a[2][n]`: pr22061-4); a VLA in a
  struct (GNU's), a VLA a nested function names, a typedef's VLA (its length evaluated at the typedef: no region), a static
  VLA, a pointer to a VLA type (pr22061-1's parameter), and an element aligned above 16 (`_Alignas(32)`: malloc's block and
  its header give 16, 799's review, M1). A VLA's pointer returned by its function is refused
  `c2r-escape`; its address stored (vla-dealloc-1's `p = x`) stays printed, defined while it is not read after the array's
  scope. Fixture: test/core/kernel/c2r-vla.c; control `vla-leak` (every block kept: 2000 passes at 2000 addresses).
- **Default argument promotions** (queue 767). A variadic argument the unit left unpromoted (a builtin's call, cstruct giving
  `__builtin_printf` no prototype: pr69691's `char`) is promoted by c2r, a narrower integer to `i32` and `f32` to `f64`, as C
  requires and rustc's E0617 demands.
- **A program defining `abort` (queue 883, 875's review, finding 4; (b) ruled by the user, 2026-12-21 (decision 98)).** c2r_rt's stops
  call musl's `abort` by its symbol as `fn abort() -> !`: `stop` (the panic handler's and `__builtin_abort`'s where the
  program's `abort` is not `noreturn void abort(void)`, queue 875), `null_call` and `sdiv`, `srem`, `udiv`, `urem` after their
  `raise`, a failed `malloc` of alloca's or a VLA's; and the panic handler itself where it calls the extern block's `abort`.
  A program defining `abort` with external linkage, as a function or an object, is undefined in C (C17 7.1.3: the library's
  identifiers of external linkage are reserved), and C's link gives that definition every call of `abort`, libc's own among
  them. In the TU shape c2r prints an external definition under its C symbol (`#[unsafe(no_mangle)]`), so a returning `abort`
  would make each stop return from a `-> !` function, undefined in the Rust too (test/core/kernel/c2r-abort-null.c, its TU's
  `abort`, and c2r-abort-sdiv.c, its harness's: the stop reached once the signal is handled or ignored). In the hosted shape
  the program's `abort` is a private Rust item under a Rust symbol (or not printed, main not reaching it), so the stops reach
  musl's, and the run differs from ci's, which calls the program's (c2r-abort-def.c, the review's program: ci prints `x` and
  exits 0, the Rust 134).
  The review's two cures: (a) reach the process's own abort, not the symbol, or (b) refuse a program that defines an external
  `abort` by name. **Built: (b), ruled by the user, 2026-12-21 (decision 98)**, class `c2r-reserved` (test/core/c2r-divergences.edn), the program refused
  before any function's class (`reserved-abort` in arbace/kernel/c2r.ae; the reason names a function or an object). Why: a
  census of the run corpora (the 15 of `c2r_all`, gcc 15.2's gcc.dg and c-c++-common read whole for its runs) and of the
  sample (test/core/kernel, test/c/run) found no definition of `abort` with external linkage, of a function or an object, and
  one static one (c2r-abort-own.c, which stays printed: internal, a Rust symbol of its own), so (b) refuses no program that
  passes; the refusal is honest (the C is undefined); and (a) has no plain spelling that keeps ci's and gcc's status 134
  (SIGABRT): musl exports its abort under no other name, a trap instruction ends by SIGILL or SIGTRAP, and a `raise(SIGABRT)`
  of c2r_rt's own returns where the program handles or ignores the signal, so it would need musl's whole sequence (unblock,
  reset to SIG_DFL, raise again) in c2r_rt. A kernel's own crate (no harness, no libc) may define `abort` legitimately (a
  freestanding program's names are not the library's); its c2r_rt, the kernel profile, calls no `abort`, so the rule would
  not be needed there, but every program c2r prints today is hosted (a TU with its harness), and the rule refuses in every
  shape. Fixtures: c2r-abort-def.c, c2r-abort-null.c, c2r-abort-sdiv.c and c2r-abort-obj.c (an object), each refused with its
  reason pinned (`c2r-expect:`); control `abort-reserved` (the rule off: c2r-abort-def.c refused by the run judge).
- **A program defining `raise`, `malloc` or `free` (queue 887, after-tag 294, 883's finding C; 887-D2, ruled by the user, 2026-12-21 (decision 98), with the
  narrowing to the TU shape; it extends the rule above, 883's (b)).** c2r_rt calls `raise` (`null_call`, `sdiv`, `srem`,
  `udiv`, `urem`) and `malloc` and `free` (alloca's and a VLA's blocks) by their symbols as it calls `abort`, so in the TU shape
  a definition of the program's is reached: a TU's `raise` returning 0 has `null_call` abort (134) where ci's run faults (139);
  a TU's `malloc` gives c2r_rt's alloca its block (its count 1, ci's 0), which musl's `free` then meets at the release (139 in
  musl's get_meta, where ci's run exits 0); a TU's `free` is called by alloca's release (its count 1, ci's 0) (the runs of
  2add1a163's raiser, queue 887). Refused likewise, by name (`reserved-lib`, class `c2r-reserved`), a function's or an
  object's, **in the TU shape, where the definition is printed under its C symbol** (narrowed after the non-author review's
  finding 1 and so ruled by the user, 2026-12-21: 887 refused it in every shape). In the hosted shape a whole program's `raise`, `malloc` and `free` are
  private Rust items under Rust symbols (ext-fns empty, 883's finding B), so c2r_rt's calls by symbol reach musl's, and ci's
  run never calls the program's implicitly either: a whole program replacing malloc and free (glibc's and musl's manuals allow
  it) or defining its own raise translates and runs as ci runs it (the review's probes h1 and h2: c2r-hosted-malloc.c and
  c2r-hosted-raise.c, each pinned `c2r-run: equal`). `abort` differs, and reserved-abort keeps every shape: in the hosted shape
  `__builtin_abort` reaches the program's abort in ci and musl's in the Rust (c2r-abort-def.c). A census of the same corpora as
  883's found no such definition (§15.17). Fixtures: c2r-reserved-raise.c, c2r-reserved-malloc.c and c2r-reserved-free.c (each
  with its .main.c), each refused with its reason pinned; control `lib-reserved` (the rule off: c2r-reserved-raise.c refused by
  the run judge).

### 15.4 The runtime and the memory

- **libc is musl, declared (K2-Q6, taken).** c2r prints an `unsafe extern "C"` block of the musl functions the unit calls, from
  the unit's declarations (no `libc` crate, no bindgen). At check time ci links musl's forms (§15.5: musl's puts, printf, exit
  and abort reached through rust-front's route); in the oracle tier rustc links the pinned toolchain's musl. Output formatting
  is musl's in both, so a run compares with ci's run of the C program byte for byte.
- **Memory is Rust's (K2-Q5, taken).** Locals are Rust locals, statics Rust statics, the heap musl's `malloc`. CR4b keeps ci's
  addresses because its Go runs on ci; c2r's cannot, so a program whose output depends on an address (a printed `%p`, the order
  of two objects' addresses, a hash of an address) differs from ci's and is classed `c2r-address` (built in queue 799 for
  printed addresses, 799-D10: an output ci's once every address printed in cirun's heap, mmap or stack is one token; an order
  or a hash still differs). The
  frames' offsets (CR4b-Q10's `arbace.c.build/fn-frames`) are not needed.

### 15.5 The judge, measured

CLAUDE.md: no host toolchain at check time. `bin/rsi run` compiles with the pinned rustc to LLVM IR (the oracle tier's route);
`bin/rust-front run-built` and `rsi-build` run Arbace's own pipeline (the native reader, expansion, resolution, HIR, collection,
typeck, MIR building, the ported passes, mono's facts, codegen to LLVM forms, rsi's lowering to C forms, ci with musl), but
take each program's record (rustc's `--mono-mir` dump, made once in the oracle tier and packed): library bodies, statics and
some facts come from it. 668's Rust used rsi's packed IR (`test/rust/ir/*.tar.xz`, rustc's), `--front own` left as a follow-up.
A record cannot serve c2r: c2r's output is new on every change of c2r.

**The measurement** (`test/core/k2/probes/run.bash`, 2026-12-16, stage 0, one batch process and one ci session, about 2
minutes for 30 probes, under an 8 GiB address-space cap): each probe through rust-front's route **with no record** (an empty
one), rustc, rustdoc, cargo, gcc, cc and clang stubbed on PATH (0 calls). Two module modes: run-built's no_std default, where
every function the program does not define is a stub calling abort, and the std-linked mode (`build-run batch --std`, K2_STD=1),
where they are declared and ci links them from musl. The p probes write the Rust c2r would print; the q and r probes write the
same construct without core's methods, or one construct alone, to tell the construct from the library.

| probe | construct | no_std mode | std-linked mode |
|---|---|---|---|
| p01 | `#![no_std]`, `#![no_main]`, `extern "C" fn main` | runs, 0 | runs, 0 |
| p02 | std's `fn main`, `std::process::exit` | ci: no `main` (std's runtime is rsi's lowered std, the main host's) | same |
| p03 | `extern "C"` printf (varargs) and puts, `c"..."` literals | codegen's printing fails on the variadic stub | `CStr::as_ptr` not collected (core) |
| q03 | puts and printf, strings local byte arrays (`&raw const a as *const c_char`) | the same printing failure | **runs: status 0, printf's output** |
| r04 | `b"..\0" as *const u8` (array reference to pointer) | the pipeline: cast unsupported | same |
| p04 | raw pointers by core's methods (`add`, `offset`, `wrapping_add`, `read`, `write`, `ptr::null`, `offset_from`) | codegen: `PointerCoercion(MutToConstPointer)` refused | `wrapping_add`: no callee |
| q04 | `*mut` → `*const` by `as` | codegen: `MutToConstPointer, AsCast` refused | same |
| r02 | `&raw mut`, deref, address arithmetic on `usize`, pointer ↔ `usize` | **runs, 0** | **runs, 0** |
| p05 | `wrapping_*`, `as` casts of every width and float | core's methods stubbed: aborts (134) | `wrapping_add`: no callee |
| q05 | plain operators (checks off), `as` casts incl. float → int | ci faults: `__builtin_ldexpl` undefined (rsi's lowering of `fptosi.sat`) | same |
| r03 | a plain `+` overflowing, overflow checks on | the check fires: the stub aborts (134) | the check fires: core's panic undefined (139) |
| p06 | `#[repr(C)]` struct and union, `size_of`, `offset_of!` | codegen: `main::{constant#0}` unevaluated | same |
| q06 | `#[repr(C)]` struct copied, union punned, no constant | **runs, 0** | **runs, 0** |
| p07 | `static mut`, `&raw mut` in a static's initializer | the pipeline: a static's value `:addr-of` | same |
| q07 | `static mut` of scalars and arrays, no address | the pipeline: no static in the record | same |
| r01 | an immutable `static` array | the pipeline: no static in the record | same |
| p08 | arrays, 2-D arrays, `&a[2..5]` | the range index is core's: aborts | not collected |
| q08 | arrays, 2-D arrays, a slice passed whole, `len`, index | **runs, 0** | **runs, 0** |
| p09 | `for i in 0..n`, while, labelled break and continue, labelled block | `Range`'s iterator is core's: aborts | not collected |
| q09 | `loop`, `while`, `break 'a`, `continue 'a`, a labelled block with a value | **runs, 0** | **runs, 0** |
| p10 | `match` on integers with ranges and alternatives | **runs, 0** | **runs, 0** |
| p11 | `Option<unsafe extern "C" fn>` in a `static` table | the pipeline: a static's value `:call` | same |
| q11 | function pointers as locals, arguments, `Option` matched | **runs, 0** | **runs, 0** |
| p12 | `u128`/`i128` with `wrapping_mul` | core's method: aborts | no callee |
| q12 | `u128`/`i128` by operators: `* / %`, shifts, casts | **runs, 0** | **runs, 0** |
| p13 | `to_bits`, `from_bits`, `f32::consts::PI` | codegen: a library constant unevaluated | same |
| q13 | `mem::transmute` f64 ↔ u64, a union | codegen: intrinsic `transmute` refused | same |
| p14 | a C-variadic definition, `VaList::next_arg` | the pipeline: `next_arg` without its callee | same |
| p15 | musl's `exit` and `abort` declared and called | stubbed: abort calls itself, stack overflow (139) | **runs, 0** |
| p16 | goto's tier 3: a dispatch loop (`'d: loop { match st { .. } }`), Duff's device | **runs, 0** | **runs, 0** |

**What rust-front runs today without a record**: the program shape c2r prints (no_std, no_main, C's `main`), musl's functions
declared and linked by ci including printf's varargs (std-linked mode), plain operators and integer casts, `#[repr(C)]` structs
and unions, arrays and whole slices, `loop`, `while`, labelled `break` and `continue`, labelled blocks with values, `match` with
ranges, dispatch loops, function pointers as values, `i128` by operators, raw pointers through `&raw`, deref and `usize`
arithmetic; overflow checks fire when on. **What is missing** (each a widening of rust-front, none of c2r's):

- **G1, core's bodies.** Every call into core (`wrapping_*`, the pointer methods, `to_bits`/`from_bits`, `Range`, a range index,
  `CStr`, the panics) is a stub or an undefined function: without a record nothing supplies them. c2r's vocabulary of core is
  closed and small (the methods §15.3 names, on the ten integer types, two float types and raw pointers): **K2-Q2**.
- **G2, statics.** Any static, mutable or not, is a record-only fact ("no static X in the record"); a static's value with an
  address (`:addr-of`) or a call (`Some(f)`) is refused. C programs need statics everywhere: no sample program runs without it.
- **G3, pointer casts**: `PointerCoercion(MutToConstPointer)`, implicit and by `as`, refused in codegen; an array reference cast
  to a pointer refused in MIR building.
- **G4, intrinsics and lowering**: `transmute` refused in codegen; rsi's lowering of the saturating `fptosi.sat` calls
  `__builtin_ldexpl`, which ci lacks (§15.3's `c2r_rt::f2i*` avoids the saturating cast, but any `as` from float takes it).
- **G5, constants at codegen**: a library constant (`f32::consts::PI`) and a `size_of`/`offset_of!` constant unevaluated.
- **G6, C-variadic definitions**: `VaList::next_arg` has no callee.
- **G7, the module's mode**: run-built's no_std mode stubs musl's functions (abort then calls itself: a stack overflow); the
  std-linked mode declares them. c2r's judge takes the std-linked mode for its no_std programs (a flag, not a new route); the
  printing failure on a variadic stub goes with it.
- **G8, free constants** (found by c2r's round 3, 2026-12-16): a module-level `const _: () = assert!(..)` was not evaluated,
  so a false assert, which rustc refuses with E0080, ran with status 0. A front that runs what rustc rejects accepts wrong
  code: c2r's layout lines (`size_of`, `align_of`, `offset_of!` against the checker's numbers) judged nothing.

**Status (2026-12-16):**
- **Closed:** G1 (6f6469c7a: c2r's vocabulary of core exported once and packed as rust-c2r-core, its keys judged by
  test/core/k2/c2r-core-judge.edn; 531 keys, then 681 with core::sync::atomic's at 71c9aa0cc), G2 (50b800c3e), G3 (431767fd2)
  and G5 (1bb7cee10).
- **G8, closed** at 59daa44a4: every free `const` item without generics is evaluated at front time with mono's layouts, and
  CTFE's own error (a panic, a failed assert) refuses the program as rustc's E0080 does. Probe s04 (a false assert) is its
  negative control, s05 its positive one. With it, a local ADT's `repr(align(N))` lost its N in lowering (`align_of` 1):
  laid out in lower.ae and mono.ae, codegen's layouts included.
- **G4, closed:**
  - 7abf07fa6: the saturating cast's bounds 2^k are exact double constants in rsi's lowering, with no `__builtin_ldexpl`;
  - 0a7cc6f1d: an integer constant's `transmute` to a float is folded to that float's constant, as LLVM's IRBuilder does,
    and LLVM's `+nan(0x..)` text is lowered;
  - probe s08 checks NaN, ±inf and the exact bounds at every width. The three sample programs that faulted there now run
    equal.
- **Open:** G7 (taken as the std-linked mode), G13 (no type with a Drop impl in c2r's text) and G16 (a static the CTFE
  refuses runs undefined); G6, G9 to G12, G14 and G15 closed (below).
- **G9, closed** at 29b2e6686 (found by the corpus driver's compcert shard, 2026-12-16): compcert's perlin was refused by
  rust-front's run-built, "a local instance not collected". c2r calls through a function pointer as `match Some(init) {
  Some(g1) => g1() .. }`, a local whose type is `init`'s function item. rustc's collector takes a callee by its type
  (`MirUsedCollector::visit_terminator`); rust-front's took only constant callees. mono.ae's walk over the local items and
  `ext-items` (the upstream instances) now take a local's callee too. Probe s09 calls through a local four ways and runs; perlin
  runs equal to ci.
- **G10, closed** at b62752625 (found by c2r's round 6, 2026-12-16, on pr97421-2): a static's initializer naming a value
  defined nowhere (`static mut f: *mut *mut i32 = &raw mut missing;`) was accepted by rust-front's front and ran (its address
  0), where rustc refuses it (E0425). c2r had printed a static whose initializer named a static it did not print (its bug,
  fixed: the statics named by printed statics' initializers to a fixpoint); the front's acceptance was the gap. The cause:
  build's mirror-path refused the initializer's body (`unsupported a path`, res-def's `[:unresolved ..]`), build-program keeps
  a failed body as its error, and the run's CTFE of a static without its built body left the static zero. The fix: in a run
  with no record (build-run's native-run), build's `*refuse-unresolved*` refuses such a path with rustc's words (`E0425:
  cannot find value `x` in this scope`) and build-run raises the first such body to the program's refusal, as rustc's
  resolver refuses before any body is built; a record's run keeps its refused bodies' classes. Probe s10 is its negative
  control, with s11 (a function body, a function pointer's value), s12 (a constant's initializer) and s13 (a static's
  `Some(missing)`, which ran and faulted at address 0); s11 and s12 failed before without rustc's words. An array length
  naming nothing (`[i32; missing]`) stays refused by codegen (an unevaluated constant), not with E0425: collect lowers it as
  a constant expression, not a body.
- **G11, closed** at 8b13f822b (found by c2r's round 7, 2026-12-17, on 20050613-1): a repeat expression of length 0 (`[0; 0]`,
  rustc's empty array) was refused by rust-front's pipeline ("no body for main (a zero-length repeat)"). c2r prints a `[T; 0]`
  field's value as `[]`, which runs, so no program of c2r's needed it. The cause: build.ae's `as-rvalue` refused a repeat whose
  count is 0. The fix: rustc_mir_build's `build_zero_repeat` (1.99.1): the operand evaluated (a constant's category none, as
  THIR's Scope wraps every operand), a moved one dropped (`Drop`, unwind continue, its cleanup diverged) and recorded as moved,
  the value the empty `Aggregate(Array(T), [])`. Probe s14 runs; its `size_of_val(&z)` (core's, outside c2r's vocabulary, G1)
  became `z` passed by value. A moved operand's drop is built, but record-less drop glue of a local `Drop` type is not linked
  (rsi's lowering: an unknown `drop_glue` global, as for any local `Drop` value), so only Copy operands run.
- **G12, closed** at 8b13f822b (found by c2r's round 7, 2026-12-17, on strct-pack-2): `#[repr(C, packed(N))]` with N over 1
  was laid out with alignment 1, as `packed` alone; rustc's is the least of N and the fields' greatest (2 for strct-pack-2's
  struct, size 18), so the front refused c2r's true layout line as E0080. The cause: lower.ae wrote `packed(N)` as a bare
  `ReprPacked` and mono.ae's ReprOptions held `:packed true`, univariant capping every field at 1. The fix: lower writes
  `ReprPacked(Align(N bytes))`, mono reads it (and a source ADT's `packed(N)`, repr-flags) as `:packed N` (`packed` alone
  1); univariant caps each field at `field.align.min(pack)`, and layout_of_union takes `align.min(pack)` after its fields'
  greatest (before, a packed union kept its greatest field's alignment). Probe s15 runs; c2r's `gaps` and bin/lib/core/c2r's
  `c2r_live_gaps` no longer name G12; c2r's sample runs test/core/kernel/c2r-packed.c equal (30 equal, 0 judge gaps), and
  torture-execute/strct-pack-2 passes.
- **G13, open** (found while closing G11, 2026-12-17; numbered at the main host's request, not worked on): a type with a `Drop`
  impl does not run through rust-front's route. Its drop is built (the `.ll` calls `drop_glue`), but rsi's lowering refuses
  the unknown `drop_glue` global, even for a plain `{ let _s = S { .. }; }`. c2r never prints a type with a Drop impl, so K2
  does not need it: rust-front's own crop matter. No probe yet.
- **G6, closed** at aafd511b9: a C-variadic definition (`unsafe extern "C" fn sum(n: c_int, mut args: ...)`, core::ffi::VaList
  stable since 1.99.0) did not run: "no body for sum (a method call without its callee: next_arg)". The causes, one a stage:
  lower.ae lowered the `...` (CVarArgs) as an error type, so typeck had no VaList to resolve `next_arg` on; nothing marked the
  body C-variadic for codegen; and VaList's methods have no body without a record (c2r's vocabulary of core has none). The fix,
  as rustc at 1.99.1: the `...` stays a parameter of the body, out of the signature's inputs (FnSig::c_variadic), typed
  `VaList<'_>` by typeck's check_fn and THIR's explicit_params (collect's body-inputs), the body marked; codegen makes it an
  alloca started by `llvm.va_start` (arg_local_refs), ends it at each return (codegen_return_terminator's `llvm.va_end`),
  defines the function `(i32, ...)` and calls it so (mono's callee fact carries a local definition's fixed count). VaList's
  next_arg, clone and Drop::drop are each `#[inline]` and one call of an intrinsic on the same arguments; mono takes them as
  that call (va_arg, va_copy, va_end) and VaList's drop glue as none, va_end's fallback body being nothing **(DECISION, taken:
  the bodies' keys are not added to rust-c2r-core, whose 681 the oracle tier judged; adding them, re-exported and judged, is the
  faithful alternative for a later pack)**. Codegen writes va_arg as LLVM's `va_arg` instruction (rustc_codegen_llvm expands
  x86-64's SysV read inline over the register save area; LLVM's own instruction is the same read, and the one rsi's lowering
  takes as C's `va_arg`, ci's) and va_copy as its fallback, a copy of the VaList's bytes. rsi's lowering, under run-built's
  `*va-list-storage*`: a VaList passed to libc's v* functions (`vprintf(fmt, ap)`, VaList passed indirectly) is its storage's
  address, so the call passes the va_list the storage holds, ci's pointer. Probe p14 runs in both modes; s20 (next_arg of c_int,
  c_uint, c_long, c_ulong, c_longlong, c_double and pointers; the callers' C promotions written as casts, rustc refusing f32 and
  the integers narrower than c_int with E0617; a VaList by value to a Rust and to an `extern "C"` function; clone as va_copy,
  the original unmoved) runs in both; s21 (musl's vprintf of the definition's VaList, of a copy, and of one forwarded through a
  Rust function's parameter) runs std-linked, its output the format's text, and aborts in the no_std mode, where vprintf is the
  abort stub (G7). c2r prints variadic definitions since round 10 (§15.3's variadics: test/core/kernel/c2r-variadic.c runs
  equal); its refusals are classed `c2r-va`.
- **G15, closed** at 9704797e3 (found with G6, 2026-12-17): an argument C's default argument promotions would widen, passed to a
  C-variadic function without its cast (`first(1, x)` with `x: f32`), which rustc refuses (E0617, rustc_hir_typeck's
  check_argument_types: f16 and f32 to be cast to c_double; i8, i16 and bool to c_int; u8 and u16 to c_uint; a function item to a
  pointer), ran on rust-front's route. c2r writes the casts (`promoted`); a front that accepts their absence judges nothing of
  them. The fix: in a run with no record, build's call of a C-variadic callee (a function item's signature) refuses such an
  argument past the fixed ones with rustc's words, and build-run raises it to the program's refusal, as G10's E0425. Probe s22 (an
  f32 to a local variadic definition) is its negative control, s20 and p03 its positive ones.
- **G14, closed** at 507f47d42 (found by c2r's round 9, 2026-12-17, on torture-execute/20040302-1): an integer cast to a thin
  pointer in a static's initializer (`static mut TAB: [*mut u8; 2] = [1usize as *mut u8, 2usize as *mut u8];`, the dispatch
  tier's label addresses in C's `static const void *l[] = { &&a, &&b }`) was refused by rust-front's CTFE of the static
  ("promoted: a non-scalar operand": eval-promoted's cast took the pointer for no scalar), rustc accepting it. The static
  was then declared and not defined (G16), and the program faulted reading it (at 0x8). The fix, a few lines: the cast
  `PointerWithExposedProvenance` is CTFE's ptr_from_addr_cast, the address's 8 bytes with no relocation (no provenance).
  Probe s16 (a local's and a static table's `N usize as *mut u8`, read back as `usize` and `u32`) runs in both modes;
  20040302-1 runs equal to ci.
- **G16, open** (found with G14, 2026-12-17): a program static whose initializer rust-front's CTFE refuses is declared, not
  defined; the refusal is only a line of build-run's log ("static refused P: promoted: a call"), and the program runs on to
  a fault where it reads the static (address 0). rustc defines such a static or refuses the program. Probe s17 (`static mut
  P: *mut i32 = (&raw mut A as *mut i32).wrapping_add(2);`, a const fn's call, which rustc accepts since 1.61) faults at
  0x0 in both modes. c2r prints no such initializer today (numbers, `&raw` of a static, a function's `Some`, a label's
  state number), so no c2r row depends on it. A run whose static the CTFE refused judges nothing: as G10's E0425, the
  refusal should refuse the program. (Queue 828's fix round, §15.14 item 7's H2: it does now, by name, "no value for static
  P", in the record-less mode; s17's line is that refusal. The CTFE of the const fn's call stays open.)

- **E0133, the unsafety check, closed** (queue 827, after-tag 43; found by 816's review, H1 and P4: c2r printed safe functions
  reading a union's member through an anonymous member, and every Arbace judge passed them, rustc alone refusing; 827's review's
  fixes, the same day). A front that accepts an unsafe operation outside `unsafe` judges nothing of c2r's placement of `unsafe`.
  The pass, arbace.rust.front.unsafety, ports rustc 1.99.1's THIR unsafety check (rust-lang/rust at
  58cf8f9c35b355199727627d07ae34a4e2846d67, compiler/rustc_mir_build/src/check_unsafety.rs, its words from diagnostics.rs) over
  the THIR build's mirror makes, after name resolution and typeck and before MIR is built, as rustc runs it before mir_built.
  **Its rules:** E0133 for a call of an `unsafe fn` (a function item whose signature is unsafe: an `unsafe fn`, an extern
  block's function not marked `safe`, std's unsafe functions by the interface) or through an `unsafe fn` pointer; a raw
  pointer's dereference (`&raw const *p` is safe); a union field's read (an assignment to one is safe, `&raw const u.f` too; a
  compound assignment reads; a pattern destructuring a union reads, a parameter's too); a use of a `static mut` or of an extern
  block's static not marked `safe` (`&raw mut S` is no use); and `asm!` (rust-front builds no inline assembly: MIR building
  refuses it next). Each outside an `unsafe` block or an `unsafe fn`'s body is refused with rustc's words and the operation's
  place (`E0133: access to union field is unsafe and requires unsafe block --> FILE:L:C`, the program refused as G10's E0425
  is); a block a macro made unsafe (`UnsafeSource::CompilerGenerated`) is a builtin unsafe context; a closure's and an inline
  const's body take their owner's context at their expression (visit_inner_body); a const's and a static's initializer are a
  safe context. The place is the operation's expression's; an operation a macro made with no place of its own takes the nearest
  placed expression's, and `asm!`'s is its call's (`core::arch::asm!(..)`'s first token, as rustc's InlineAsm expression has the
  call's span); a `macro_rules!` operation's is in the macro's definition (the review's n50: 8:34, the definition's `*`, where
  rustc's primary span is expected, its run owed with the oracle tier's below). Rust 2024's rules where the edition says so: an
  `unsafe extern` block's items marked `safe` are safe to call and read; **unsafe_op_in_unsafe_fn** is warn-by-default from 2024
  (allow before, where the words say "requires unsafe function or block"): an unsafe operation in an `unsafe fn`'s body outside
  a block is no error by default, a warning (the report below lists it), and an error with RF_DENY_LINTS=unsafe_op_in_unsafe_fn,
  rustc's `-D unsafe_op_in_unsafe_fn`; and a **deprecated-safe** function (std's `#[rustc_deprecated_safe_2024]`:
  std::env::set_var, std::env::remove_var, CommandExt::before_exec, rust-src's library/std) is `unsafe fn` in 2024 and before
  2024 a call of it is the lint deprecated_safe_2024's (allow-by-default), no error (emit_deprecated_safe_fn_call; u26 and u27).
  **Left out:** `unsafe` attributes (2024's `#[no_mangle]` without `unsafe(..)`, an error of rustc's attribute parsing, not
  E0133: the expansion refuses it since queue 831, §15.15), `unsafe impl` and `unsafe trait` (E0199/E0200, coherence's), extern blocks without `unsafe` (2024's error is the
  parser's), unsafe fields (unstable), `#[target_feature]` calls, explicit `Drop::drop` calls, unsafe binders,
  layout-constrained fields, the unused_unsafe lint, lint attributes (`#[allow(unsafe_op_in_unsafe_fn)]`: the level is the
  edition's or RF_DENY_LINTS's), and an `asm!`'s operands (the expansion keeps none, so an unsafe operation in one is not seen).
  A callee whose signature collect cannot give is taken as safe: no false refusal, a missed one possible. **Where it runs:** it
  refuses only in a run with no record (build's `*refuse-unresolved*`, as G10 and G15): a record's run takes rustc's MIR for
  programs rustc built, and its bodies' refusals would change classes outside K2. **The report** (the review's M1, for decision
  (c)'s survey): with RF_UNSAFETY_REPORT=FILE it runs over every program's own bodies (build-check's build-program: build-check,
  run-built and mono-check, a record's run too, never the library's bodies a run builds after them) and appends to FILE a line
  an operation found, tab-separated: the program, FILE:L:C, the kind (union, deref, call, static-mut, extern-static, asm), the
  level (error: E0133; warn: unsafe_op_in_unsafe_fn) and the words; in a record's run it refuses nothing. Its control
  (c2r_unsafety_report_control): a6.rs's record run with an unblocked operation planted (RF_UNSAFETY_FAULT=block: a6's one
  `unsafe` block no context) reports one line and builds as many bodies as without, rustc's status. **Controls:** probes u01-u27
  (test/core/k2/probes, `// expect:` lines: `refused WORDS`, `ready`, `failed WORDS`, `line WORDS`; a `// rf: edition N` line a
  probe's edition): each rule refused outside `unsafe` and ready inside, the 2024 `safe` items, a closure in and out of a block,
  unsafe_op_in_unsafe_fn warn-only by default, `asm!` passed by the check and refused by MIR building, and u13's place; u18-u25
  (827's review's n02, n05, n08, n17, n21, p08, n22, n45) the sub-rules the review's four code mutants passed every earlier
  probe with (a union destructured by a `let` and by a parameter, `+=` on a union's field, an `unsafe fn` pointer's call, an
  inline const in a safe fn and in a block, a const's and a static's initializer; u23, the inline const in a block, is refused
  by codegen after the check passes it: rust-front evaluates no inline const in a record-less run, a gap of its own); u26 and
  u27 deprecated-safe by edition; h1 (816's H1 input), h2 (its fixed output) and h3 (c2r-tu-initcall.c's shape below), run by
  c2r-controls (c2r_unsafety_controls: the u probes at rustc's defaults, the h probes as c2r's judge runs them, std-linked with
  the lint denied; a batch judging fewer probes than it was given fails, the review's L1); on the base (2b335ef89) every
  negative one was `ready` but u13, whose `asm!` failed MIR building unchecked ("an expression :err"), and h1 ran equal to ci.
  The mutants, RF_UNSAFETY_FAULT=KIND[,KIND..], are each caught by a probe: a rule's kind (call, deref, union, static-mut,
  extern-static, asm: `union` leaves u01 and h1 ready), union-pat (u18, u19), fnptr (u21), const-init (u24, u25), inline-const
  (u22), deprecated-safe (u26), report-refuses (the report's control: a6 builds one body fewer). **In c2r's judge** the front
  runs with unsafe_op_in_unsafe_fn denied (c2r_batch, in the batch's subshell alone): §15.2's V rung promises each unsafe
  operation a block of its own, so its absence is c2r's fault even where rustc only warns. A program the front refuses with
  E0133 is the verdict `unsafety` (`run=unsafety`, the class `c2r-unsafety`, a failure), never a gap nor a plain refusal;
  c2r-controls' fault unsafe-bare (an unsafe place's read printed outside its block) is refused by it, and 816's H1 input (a9.c
  printed by 0d4424a8b's c2r: `fn lo_of` safe, `w.__anon_0.lo` bare), which ran equal, is refused by it. **Its first finding**
  (c2r-sample's first run with it, 2026-12-19): c2r-tu-initcall.c run=unsafety, `match late { .. }` in `unsafe extern "C" fn
  tu_late`: a static never written but holding a pointer is printed `static mut` (static-form: a Rust static must be Sync) and
  was read bare, as a never-written one (place-of read it as `static mut` only when written or external). rustc warns there
  (2024) and refuses the same read in a safe fn (827's review's sm1.c: a safe `only_read` refused with 3b15545b1's front and
  2b335ef89's c2r); c2r now reads it as any `static mut`, `(&raw const late).read()` in its block (probe h3 keeps the shape).
  c2r-sample's 75 programs: 58 equal to ci before (818's, §15.13) and after, the unsafety judge failing 0 (1 before c2r's fix).
  **Decisions for the user (built on the recommendation, not ruled):** (a) the pass is THIR-level, a port of rustc's own check
  over build's mirror, before MIR building; the alternatives were a walk of typeck's HIR (the adjustments re-derived by hand,
  which the mirror already applies) or a MIR-level check over source scopes' safety (rustc's pre-1.78 check_unsafety in
  rustc_mir_transform, removed upstream; MIR loses the places' THIR shapes, `&raw const *p`'s rule among them). (b) c2r's judge
  denies unsafe_op_in_unsafe_fn (the alternative: rustc's 2024 default, a warning, which would let a V function's unblocked
  operation pass every judge). (c) Record runs keep the refusal off until the main host's whole rust-front suites, run with
  RF_UNSAFETY_REPORT, have reported no error line (proposed as an after-tag item). **The oracle tier's check** (the main host,
  rustc at its pin: bin/lib/repr-rust/rustc-pin.bash's `rustc_pin_path` exports ARBACE_RUSTC): `"$ARBACE_RUSTC" --edition E
  --crate-type bin -C panic=abort --emit=metadata -o /dev/null FILE` over u01-u27 (E the probe's `// rf: edition`, else 2024),
  E0133 exactly where the front refuses and at its place (u13's 9:14 among them), u15 a warning only, u26 clean; the same with
  `-D unsafe_op_in_unsafe_fn` over h1-h3, h1 and h3 refused, h2 clean.
- **The types check** (queue 875, after-tag 225). rust-front's typeck infers and never refuses: a coercion that fails leaves
  the expression its own type, and the program is built and run. rustc refused 6 of c2r-sample's 74 printed programs (E0308)
  that every Arbace judge had passed. arbace.rust.front.types is Arbace's own pass, no port, over the THIR the unsafety
  check reads: typeck's types, its coercions nodes of their own, compared where Rust wants them equal. **Its sites and
  rustc's codes:** E0308 for an argument, a `let`'s initializer, an assignment, a built-in operator's two sides (a compound
  assignment's too), a `return`, a body's, a block's, a constant's and a static's value, a condition, an `if`'s and a
  `match`'s arms, an expression statement without `;`, a struct's field, an array's element, a literal pattern; E0061 (E0060
  for a C-variadic) a call's number of arguments; E0063 a missing field; E0069 a bare `return`; E0317 an `if` without
  `else`; E0277 an operator between two scalars that no impl gives, an index that is no usize; E0369 and E0600 an operator
  its operand does not have; E0618 a scalar called; E0054, E0604, E0605 and E0606 a cast Rust has not. The refusal carries
  the code, the site, the two types and the place. **Where it stays silent** (a miss is better than a false refusal): a type
  typeck left open or does not resolve (an inference variable, a projection, an opaque type, a generic parameter, the
  unknown type), a closure's, a function item's or a trait object's type; two different types named by another crate's path
  (a re-export); an array length that is no number; a value of type `!` anywhere; every coercion typeck applied (a reborrow,
  `&mut T` to `*mut T`, `*mut T` to `*const T`, a function item to a function pointer, unsizing: the coerced type is the one
  compared), and a `*mut` right side of a `*const` comparison; a `break`'s or a `yield`'s value, a coroutine's and an inline
  const's, a closure call's arguments, patterns other than literals and ranges against a scalar, an enum's and a std type's
  fields, operators on references, a function pointer's ABI and safety, a C-variadic's further arguments (E0617's, G15), and
  the casts not listed. Lifetimes, mutability and moves are the borrow checker's (E0381 below). **Where it runs:** off by
  default; RF_CHECK_TYPES=1 turns it on in a run with no record, c2r's judge alone (c2r_batch), whose verdict is `types`
  (`run=types`, the class `c2r-types`, a failure); RF_TYPES_REPORT=FILE writes each finding as a line (UNIT, FILE:L:C, CODE,
  the words), in every run and over the library's bodies too, and refuses nothing: over code rustc accepts each line is a
  false one. **Controls** (c2r_types_controls): probes t01-t35, one wrong program a site, its refusal held to the code, the
  site's words and the two types, so a site unchecked or checked by another fails; t00, the silent places together, ready;
  the report switch over t03, one line and nothing refused; and c2r's faults handler-abort and handler-const, the two texts
  rustc refused (c2r-abort-plain.c, c2r-tu-panic.c). **As measured** (the VM, 2026-12-20): c2r-sample's 74 printed programs
  ready with it on, the p, q, r, s, u and h probes as without it, the six programs rustc refused and nine written for the
  task each refused with the code expected; core-essential's 567 bodies, 0 lines reported (34 lines over core::bool's five
  bodies with every comparison made false, so the bodies are reached).
- **E0596 and E0594, the mutability check** (item 312; found by queue 865's author, 2026-12-21: q/data/865/rustc/
  raw_static_mut.rs, `let p = &raw mut K;` of an immutable `static K`, which rust-front's route ran, printing `4`, and rustc
  1.99.1 refuses, `error[E0596]: cannot borrow immutable static item `K` as mutable`, main's rustc 2026-12-21 08:49 UTC; c2r
  printed that shape before 865 and no judge saw it). arbace.rust.front.mutability ports the part of rustc's borrow checker
  that needs no dataflow: check_access_permissions for a mutable borrow and a mutation, is_mutable over the place, and
  report_mutability_error's words (rustc_borrowck's lib.rs, diagnostics/mutability_errors.rs, diagnostics/mod.rs's
  describe_place_with_options, borrowck_errors.rs; rust-lang/rust at 58cf8f9c35b355199727627d07ae34a4e2846d67), over the THIR
  the unsafety check reads, after it and the types check, before MIR is built. **Its rules:** a mutable borrow (`&mut`,
  `&raw mut`, `core::ptr::addr_of_mut!`'s, a mutable autoref: a method's `&mut self`, an overloaded index's, deref's or compound
  assignment's) of a place of field and array-element projections over an immutable static of the crate (an extern block's
  too, its StaticRef a `*const T`) is E0596 (`cannot
  borrow immutable static item `K` as mutable`; with a projection `cannot borrow `S.b` as mutable, as `S` is an immutable
  static item`, an element `T[_]`: MIR's index is a temporary, as_temp in lower_index_expression); the same over a binding not
  declared `mut` and initialized where it is bound (a parameter, a `let` with an initializer, a match arm's or an `if let`'s
  pattern) is E0596 (`cannot borrow `x` as mutable, as it is not declared as mutable`, `cannot borrow `s.a` as mutable, as `s`
  is not declared as mutable`); an assignment or a compound assignment to such a place over an immutable static is E0594
  (`cannot assign to immutable static item `K``, `cannot assign to `S.a`, as `S` is an immutable static item`). The static's
  StaticRef is a `&T` (static_ptr_ty; an extern block's a `*const T`), whose deref is never mutable, interior mutability or
  not. The refusal carries the code,
  the words and the borrow's or the assignment's place (`E0596: WORDS --> FILE:L:C`), the program refused as G10's E0425 is.
  **Left alone** (a miss is better than a false refusal): a place through any other deref (a reference's, a raw pointer's, a
  Box's: `&mut *r`, `&raw mut *p`); a closure's captured variables and its capture borrows (limit_capture_mutability makes a
  mutable capture of an immutable binding `&uniq`, and rustc's error is then the closure body's); a match guard (its bindings
  reached through references for the guard); a `let` without an initializer (check_access_permissions reports only where the
  place's local was ever initialized: rustc refuses data/rf312's m3, `&raw mut x` before `x`'s assignment, with E0381 alone,
  `used binding `x` isn't initialized on any path leading to this point`, item 424's check below); an assignment to a binding
  (E0384, the dataflow's); another crate's static.
  **Where it runs:** in a run with no record (build's `*refuse-unresolved*`, as G10, G15 and E0133), over the program's own
  bodies alone (build-check's build-program binds `*unsafety-unit*`): a function's, a closure's and a static's initializer
  (borrow-checked as a fn's body: rustc refuses data/rf312's m1 at the initializer's `&raw mut K` with no const-checking error
  first), and (item 426) a constant's initializer and an inline const's block (rustc refuses data/rf312's m4, `const P: *mut
  i32 = &raw mut K;`, with E0596 alone at the borrow, 11:21, no const-checking or final-value error first or instead; an
  immutable static's initializer the same, m5b's `static P: S = S(&raw mut K);` of a Sync `S`, 9:17 alone); a record's run refuses nothing. In c2r's judge a program it refuses is the verdict `refused`
  (the front's, a failure), as E0425 and E0617 are. **Controls** (c2r_mutability_controls, in c2r-controls): probes b01-b12,
  std-linked: b01 the item's program, b02 `&mut K`, b03 `addr_of_mut!(K)`, b04 a static's field, b05 a static's element, b06
  an assignment, b07 a field's compound assignment, b08 a local, b09 a local's field, b10 a parameter, b12 a method's
  autoref (`a.as_mut_ptr()`), b13 a static's initializer (m1) and b14 an extern block's static (m2), each refused with rustc's
  code and words; b11, the places left alone, ready and run (status 0).
  On the base (3c020f741, the VM 2026-12-22) the route built the negative probes b01-b12 (`ready`), and b13 and b14 before
  their rule (e7886312f); with the check each is refused as written and b11 runs, status 0. The mutants: a `static mut` taken
  for an immutable static (static-name without its mutability test) refuses b11 (`&raw mut M`), caught; no static's
  initializer checked leaves b13 ready, caught (only a `static mut`'s initializer checked passes every probe: an immutable
  static's initializer borrowing mutably wants a Sync type holding a mutable pointer, a shape rustc's answer is not known for).
  The place is the borrow's or the assignment's; an expression a macro made with none takes its outermost macro call's site
  (rustc's primary span: b03's `addr_of_mut!(K)` at 11:13). **Main's rustc** (1.99.1, 2026-12-22 04:36 UTC, data/rf312's
  answers-amd64.txt): b01-b12 refused with the code, the words and the line:column written (b03 at the macro's call), b11
  built, status 0; m1 and m2 E0596 (b13 and b14 since); m3 E0381 alone. Round 2 (2026-12-22 05:55 UTC, answers-amd64-round2.txt): b13 and b14 as written; m4 E0596 alone (11:21);
  m5b E0596 alone (9:17); m5a (m5b's shape without the Sync wrapper, `static P: *mut i32 = &raw mut K;`) E0277 first
  (`*mut i32` cannot be shared between threads safely, 7:11), then E0596: rust-front has no check of a static's Sync bound,
  so it refuses m5a with E0596 alone (the program refused either way, by another code first). **Item 426's controls:** b15
  (m4's shape), b16 (m5b's), b17 (an inline const's `const { &raw mut K }`, rustc's answer asked: .tmp/for-main/rf426), each
  held to its words and its line:column. On the base (7c5bcce6f) b15 and b17 were refused by codegen (`unsupported const
  unevaluated const P`), not by the check, and b16 already refused (an immutable static's initializer was checked): b16 is the
  control of the mutant "only a `static mut`'s initializer checked". **Decisions, ruled by the user as built (2026-12-22, after-tag 425):** (a) the check is THIR-level, beside the
  unsafety check, a port of is_mutable's part that needs no dataflow; the alternative, a borrow check over rust-front's MIR
  (rustc's own place, with ever-initialized dataflow), would also reach E0384 and E0381 (below) but needs every local's
  mutability in rust-front's MIR to be rustc's. (b) No verdict of its own in c2r's judge (the front's `refused`, as E0425's and
  E0617's); one like `unsafety` and `types` when c2r first prints such a program. E0381 is item 424's check (below); E0384 stays open.
- **E0381, the initialization check** (item 424; after-tag 63, 818's review L2 and M1; data/rf312's m3, main's rustc
  2026-12-22: `let x: i32; let p = &raw mut x;` is E0381 alone at 12:13, `used binding `x` isn't initialized on any path
  leading to this point`, and rust-front built it). arbace.rust.front.mutability's check-init ports the part of rustc_borrowck
  that reports E0381 (lib.rs's check_if_full_path_is_moved and check_if_path_or_child_is_moved over MaybeUninitializedPlaces,
  uninitialized_error_reported's one error a local; diagnostics/conflict_errors.rs's report_use_of_moved_or_uninitialized,
  E0381 where no move reaches the use, else E0382, and report_use_of_uninitialized's words with is_init_reachable and
  ConditionVisitor), over the same THIR, as a flow over its structured control instead of MIR's dataflow. **Its rule:** a
  use of a binding declared by a `let` without an initializer, where the binding may be uninitialized on a path reaching the
  use, is E0381 `used binding `x` WORDS`: a read or a move at the operand's place (as_operand's temporary: `x`, `s.a`, `a[i]`
  whole), a shared, mutable or raw borrow (an autoref's too) at the borrow's; WORDS `isn't initialized` when no assignment
  of it but one holding the use exists, `isn't initialized on any path leading to this point` when assignments exist and none
  reaches the use, `is possibly-uninitialized` when one does (on a path to it, or later in the use's basic block: the
  init's block dominates the use's, is_init_reachable), ConditionVisitor's filter applied (an `if` or a `match` after the use
  with an arm assigning the binding and one not counts no reaching assignment). The flow: `if`, `match`, `&&` and `||` join
  their arms' states, a labeled block its breaks' and its end's, a `loop` its breaks'; `return`, `break`, `continue` and an
  expression of type `!` end the path, and code no path reaches is not judged (the dataflow's bottom). Basic blocks are
  counted where MIR building ends one: a call, a branch, a loop, an index's bounds check, a division's and (with overflow
  checks) an arithmetic's or a negation's Assert, inline assembly, and (the fix round's W1, W2) an assignment to a place
  whose type needs drop (build_drop_and_replace's Drop first; its init's span the left side's) and a block's end dropping
  its bindings that need drop; a labeled block ends one only when a break targets it (W3).
  The errors of the mutability check and this one are ordered by their places (rustc's borrowck emits its buffered errors
  sorted by span), the first refusing the body, `E0381: WORDS --> FILE:L:C`, raised by build-run to the program's refusal
  (the record-less regex) as E0596's. **Decisions (not ruled; the recommended options, built):** (a) a flow over THIR's
  structured control, not MIR's dataflow (rust-front's MIR keeps no spans, so MIR's errors would have no place); the basic
  block count for the words is an approximation (a statement temporary's drop not counted). (b) **Left** (no judgment, a
  miss rather than a false refusal), each named: a binding assigned anywhere inside a loop (the back edge; rustc's
  StorageDead counts as a move there: data/rf426's n6, rustc's `is possibly-uninitialized` at 12:28), assigned in a match
  guard (the guards' fake edges), a match's or an `if let`'s scrutinee place (n2: rustc's E0381 at the match, 11:5), a
  destructuring `let`'s or `let _`'s initializer place (rustc reads it only by the bindings' places: PlaceMention; n1 is
  built), a struct base `..b`, a deref's or an index's assignment, or a field's of a type that needs drop (Assignment),
  while the binding may be uninitialized, a compound assignment of a projection while it may be uninitialized, a binding
  moved on a path (E0382's), a `let` without an initializer whose pattern is not a by-value binding, and (the fix round's
  FP3) every body holding inline assembly (its operands are not kept, so an `out(reg) x` assignment is unseen; such a body
  stays the pipeline's `inline assembly` failure, as at the base). **Controls**
  (c2r_mutability_controls, beside the mutability check's): b18 (m3's shape), b19 (a read, no assignment: `isn't
  initialized`), b20 (an assignment on one branch: `is possibly-uninitialized`), b21 (a shared borrow), b22 (a field's read:
  the binding named), b23 (an assignment later in the use's basic block: `is possibly-uninitialized`), each held to its words
  and line:column; b24, the shapes initialized on every path (both arms, every match arm, a loop assigning before its break,
  a labeled block's break, a returning and a diverging branch, a `let`-`else`, a raw borrow and a capture after the
  assignment), ready and run (status 0). b19-b24 are read from rustc's sources; their answers are asked of main's rustc
  (.tmp/for-main/rf426). On the base (7c5bcce6f, the VM 2026-12-22) b18-b23 were built (`ready`). The mutants (the VM,
  2026-12-22): a borrow taken for no use (b18 and b21 fail), no assignment later in the use's block reaching (b23's words), an
  assignment initializing nothing (b24 refused), only a binding uninitialized on every path judged (b20 ready), an
  expression of type `!` not ending the path (b24 refused at `n`): each caught; a `return` not ending the path is
  equivalent (a `return` is of type `!`, so the rule above ends it). **The fix round** (rf-426-1222's review,
  q/reports/review-rf-426-1222.md; rustc 1.99.1's answers q/data/rv-rf426 and q/data/rf426): (FP4) a destructuring
  assignment of an array, a struct or a tuple struct is lowered as destructure_assign_mut does (lower.ae: `{ let PAT = rhs;
  a = lhs; .. }`, a slice, struct or tuple struct pattern, `..` a rest pattern), not only a tuple's, so its places are plain
  assignments (b31-b33, ready and run; at the base they were refused with E0381); (FP1) an `if` condition's `&&`, `||`, `!`,
  scopes and uses follow then_else_break_inner (ev-cond: the then and else states apart; b25-b28: `&&`, `||`, `!(..&&..)`, a
  let chain, ready); (FP2) a call whose type is uninhabited ends the path (LintAndRemoveUninhabited runs in mir_built,
  before borrowck: b29, ready; b44, an empty match on a Void, ready); (FP3) above; (W1-W4) the words: b34 (an assignment of a
  Drop type after the use: `isn't initialized on any path leading to this point`, 15:13), b35 (an inner block's Drop value
  between: the same, 14:13), b36 (a labeled block no break targets: `is possibly-uninitialized`, 12:21), b37
  (ConditionVisitor's ReferencedStatementsVisitor finds only an `x = ..;` statement, not a match arm's `1 => x = 2`: `is
  possibly-uninitialized`, 14:13); and three shapes judged now: a compound assignment `x += 1` of a binding that may be
  uninitialized, a use at the whole (b38, `isn't initialized`, 12:5; data/rf426's n3 at 11:5), a field assignment of one
  (check_if_assigned_path_is_moved's check_parent_of_field: `partially assigned binding `s` isn't fully initialized`, at the
  assignment, b39; n7), and a closure's captures, each binding once in capture order at the closure's fn_decl_span (from
  `move` through its bars: b40 `||`, b41 `move ||`, b42 two captured, `x` first; n5, n8, n9). b43 (nested labeled blocks,
  a break out of both, `break value`) ready. Each probe's `// expect:` line is rustc's answer (b41 and b42 are n8's and n9's
  shapes in a no_std frame, their places by the same rule).

**The judges, a program at a time, in order (K2-Q1, taken):**
1. the structured unit raised and its judges (§11.5) pass;
2. c2r's Rust forms printed by repr/rust's printer, read back, printed again: the same bytes;
3. **rust-front's front** accepts the text: expanded, resolved, lowered, collected, typechecked, its unsafety checked (E0133,
   unsafe_op_in_unsafe_fn denied: queue 827's verdict `unsafety`), its types compared (E0308 and its kin: queue 875's verdict
   `types`), its places' mutability checked (E0596 and E0594: item 312), its bindings' initialization (E0381: item 424) and built to MIR with no error
   (goi's checker's counterpart in CR4b; there is no borrow checker, §15.2, but item 312's mutability check and item 424's initialization check), and each `#[repr(C)]` type's layout by rust-front's
   mono equal to the unit's `type.layout`;
4. **run by rust-front's route** with no record, std-linked, overflow checks on (build-run's `:overflow-checks`), panic abort, the
   toolchains stubbed (no call): the status and the standard output (its SHA-256 and size) equal ci's run of the C program, a
   fault by its class (since queue 887, after-tag 292: a run ended by a signal on both sides judged by its status and its
   standard output, a runner's fault line on ci's side alone left out, §15.17 887-D1);
5. the idiom measured on the Rust forms (§15.6), per program and per corpus;
6. **the oracle tier**: the gate's step `c2r-rustc` (queue 875; `bin/core-kernel c2r-rustc`, bin/lib/core/c2r-rustc; with
   `bin/gate --oracle` alone): rustc at its pin, 1.99.1, builds every program of c2r-sample's at debug and at -O, overflow
   checks on in both, for x86_64-alpine-linux-musl (the pinned tree has no other target's core), with no RUSTC_BOOTSTRAP, linked
   by gcc at its pin with test/core/kernel/rustc-eh.s (a debug build names rust_eh_personality, which no std defines here);
   each run's status and standard output ci's; a TU's own crate compiled alone; a refusal a failure, counted by its code; a
   planted E0133 and a planted E0308 each refused with that code and no other. Since queue 883 (875's review, finding 2) each
   program rust-front's own checks refused before its run (c2r-sample's verdicts `types` and `unsafety`) is built too, once
   (rustc's checks are the same at -O): rustc must refuse it with the code of the front's line among its own (queue 883's choice,
   ruled by the user, 2026-12-21 (decision 98); the front stops at
   its first error); rustc building it, or failing only at its link, is the front's false refusal, a failure of the step and
   rust-front's, not c2r's; a refusal without the front's code is a failure too. The stub test
   (test/core/kernel/c2r-rustc-test.bash) holds the three cases. rustfmt and clippy at the same pin counted by
   hand. Its first pass by hand (the main host, 2026-12-20, 74 programs at 3f7ec28fd): 6 refused, E0308; with the six
   repaired all 74 compile and 73 equal ci's run, cgo-frames but for the addresses it prints.

Until G1-G7 land, judges 1-3 and 5 run on every program and judge 4 on those whose Rust needs nothing missing; every other
program's row is the class `c2r-judge-gap` with the gap named (G1 ... G7) as its evidence, counted per corpus, never passed.

### 15.6 The idiom measure

- **At check time, on the Rust forms (exact, Arbace's):** per program and per corpus, the functions by rung (S, V, U, D,
  refused) and their operations; the **unsafe share** (operations inside `unsafe` blocks over all, and `unsafe fn`s over all
  functions); the **raw-pointer share** (expressions whose type is a raw pointer, and raw-pointer parameters, locals and statics
  over all); `static mut`s over statics; `as` casts; labelled blocks and loops made for goto; dispatch loops. These are the
  measures of c2rust's successors (Laertes, CRustS: the unsafe ratio by functions and by lines) and CRS15's "share of `unsafe`
  and raw pointers".
- **rustfmt and clippy are host tools**: the oracle tier only (**K2-Q10, taken**: pin Alpine's rustfmt and clippy 1.99.1 apks
  beside rustc's in `tools/rsdump/rustc-apks.sha256`, by hand). There is no Arbace rustfmt; repr/rust's printer follows
  rustfmt's layout where its SPEC says so, and the oracle tier's `rustfmt --check` count is the measure of the rest. An
  Arbace-side lint census at check time counts a few of rustc's and clippy's rules on the forms (an `unsafe` block with no
  unsafe operation, a cast to the same type, an unused label, `0 as *const T`, a needless `return`, a reference to a `static
  mut`), recorded beside clippy's counts and never claimed equal to them.

### 15.7 What c2r shares with CR4b, and the move

Both raisers read the same unit and decide the same facts. What is target-neutral:

- the unit's accessors (census's `attrs`, `regions`, `results`, `operands`, `oname`, `un`, `walk`, `uses`, `producers`; cgo's
  `op-res`, `op-nm`, `op-args`, `region-ops`, `ops-of`: today two copies);
- the ladder's analysis: `place-fate` and `fate-cause` (the escape rule), `local-objects`, `ptr-param-shape`, `c-blocks`,
  `goto-into-block?`, `jump-out-of-stmt-expr?`, `setjmp-names`, `frame-builtins`, `pure-builtin?`, `has-union?`, `wide?`, the
  statics' classes (census's `sclass`) and the call-graph fixpoint, with the target's causes as data (Go makes a variadic
  definition machine, Rust does not; Rust admits a union value to S);
- the C side of the printing: the checker's sizes and layouts (`ctype`, `csize`, `calign`, `rec-of`, the member offsets of
  `agg-info`), the bit-field arithmetic (`bit-unit`, `bits-mask`), constant folding at a width (`wrap-int`, `fold-int`,
  `fold-float`, `lit-of`), the default argument promotions (`promoted`), string literals' bytes (`arbace.c.build`'s
  `string-units`, `units->bytes`, public by CR4b-Q13), the static initializers (`init-expr`, `const-init?`, `zero-init?`), ci's
  order of evaluation (`seqv`, `stable-past?`, `bound-in-order`, `evaluated-walk`), and the control analyses (`label-of`,
  `terminating?`, `has-break?`, the switch's case grouping, `goto-pass`, `hoist-decls`).

What is not shared: Go's and Rust's types and names, crt's accessors and wide values, the adapters, the frames (CR4b-Q10's
`fn-frames`: c2r's memory is Rust's).

**The move (K2-Q11, taken), after CR4b's live slices merge, never under them:**
1. A namespace `arbace.kernel.cfacts` (`arbace/kernel/cfacts.ae`) takes census's accessors and facts, census requiring it; the
   judge: census's rows and totals on its four lists unchanged. One commit.
2. cgo's target-neutral functions above move into it, cgo requiring them; the judge: cgo-sample's Go packages byte for byte
   and the stratified list's rows unchanged. One commit a group (types and layout; constants; order of evaluation; control).
3. c2r requires `arbace.kernel.cfacts` alone. Until step 1, c2r's slice 2 reads the ladder's facts through census's public
   `census` (its `:functions` with their causes) and maps them to §15.2's rungs; it copies nothing of cgo's.

### 15.8 The proof and the sample

- **The sample of slice 2** is CR4b's `test/core/kernel/cgo-sample.txt` (c-sample.c, cstruct-cases.c by path, and the 23
  programs), so c2r's and CR4b's rows compare program by program; its torture-execute part (20021127-1, 20000113-1, 20000112-1
  and the mirror's 20030913-1, 20030125-1, 20101011-1) first. Judges §15.5's 1 to 5.
- **Slice 3**: torture-execute whole through c2r on the hosted target, each test by its own verdict as `bin/ci check` judges it
  (abort or exit 0), every non-pass in a class of `test/core/c2r-divergences.edn` (`c2r-judge-gap`, `c2r-wide`, `c2r-setjmp`,
  `c2r-asm`, `c2r-vla`, `c2r-address`, `c2r-bounds` for a Rust bounds check where C read past an array, each with its evidence);
  the VM's share light, the whole list the main host's (`bin/core-kernel c2r` over C's `c_list` for torture-execute).
- **Determinism**: c2r twice on the same unit gives the same Rust forms and the same printed bytes; rust-front's route twice
  the same module.
- **The idiom per corpus**: §15.6's counts in the record (`--record`).
- **Negative controls** (slice 4, as CR4b's `CGO_FAULT`): a `C2R_FAULT` planted in the raiser (a `wrapping_add` printed
  `wrapping_sub`; a branch inverted; a `wrapping_*` printed as a plain operator, caught by the overflow checks; a struct's
  member offset changed, caught by the layout judge), each refused by the judge it names.

### 15.9 Prior art

- **c2rust** (Immunant, BSD-3; from memory, unverified here): C to unsafe Rust from clang's AST; every function `unsafe extern
  "C"`, `#[no_mangle]`, raw pointers with `.offset(n as isize)`, `static mut`, types from the `libc` crate, `wrapping_*` for
  unsigned arithmetic and plain operators for signed (debug panics where C's behaviour is undefined), a relooper for goto
  (`current_block` states), a derive crate for bit-fields, `c_variadic` for variadic definitions, and a refactoring tool and
  `c2rust-analyze` to lift pointers to references afterwards. Taken: the shapes (`extern "C"`, raw pointers, `repr(C)`,
  labelled blocks and a dispatch loop), the switch as nested labelled blocks. Left: the `libc` crate, `offset` (UB out of bounds),
  plain signed operators, the derive crate, nightly features.
- **corrode** (Jamey Sharp, Haskell, 2016-2017, unmaintained; from memory): C to Rust from language-c's AST aiming at readable
  unsafe Rust; it refused `goto` and much of C's control. Taken: the aim of Rust that a reader can follow; left: the refusals.
- **Laertes and CRustS** (research on c2rust's output: removing raw pointers with the compiler's feedback, rewriting by rules)
  define the unsafe ratios §15.6 counts. **DARPA's TRACTOR** is the context (KDS §10.2).
- None judges each test against the C program's own run with every pin recorded and no host toolchain at check time; that is
  §15.5's addition, at the cost G1-G7.

### 15.10 Questions for the user

Ruled by the user, 2026-12-16: K2-Q1 (a), rust-front judges, rustc 1.99.1 in the oracle tier only, a program the route cannot
run classed `c2r-judge-gap` with its gap and never passed; K2-Q2 to Q12 each as recommended, as taken at 30739e161. The options
stay below as they were put.

Queue 753's and 767's decisions, 670-D46 to D54, each taken on its recommended option, confirmed by the user, 2026-12-18: D46 a
nested function's address counted taken anywhere in the unit, a capturing one whose address leaves by return or atexit refused
(since 777's M5 `c2r-escape`); D47 a nested name clashing with a file-scope name not yet; D48 a local named as a module static
printed `c2r_l_NAME`; D49 one fixed precedence of the refusal causes; D50 a `null_call` arm in the computed goto's dispatch; D51
an empty-template asm printed as nothing, no `compiler_fence`; D52 alloca as `c2r_rt`'s scoped allocator, released at every
exit; D53 c2r applying the default argument promotions; D54 the classes left out (VLA, the wide types, setjmp, the other frame
builtins) staying refused.

1. **K2-Q1, the judge.** (a) rust-front's route (Arbace's own Rust: front, MIR, codegen, rsi's lowering, ci with musl) with no
   record, std-linked, overflow checks on, as §15.5's judges 3 and 4, widened by G1-G7 (rust-front's work, not c2r's); rustc
   1.99.1 the oracle tier's second check; (b) rustc at check time (refused by CLAUDE.md unless the user rules otherwise); (c) no
   run at check time: rust-front's front accepts the text and repr/rust's round trip holds, runs only in the oracle tier;
   (d) c2r restricted to what rust-front runs today (plain operators under overflow checks off, no statics). *Recommended and
   taken: (a)*, with (c)'s judges before the run and each program the route cannot run yet classed by its gap. (d) leaves out
   what C programs use throughout, statics and string literals (G2), and makes the Rust's arithmetic a build flag's meaning.
2. **K2-Q2, core's bodies at check time (G1).** (a) c2r's closed vocabulary of core exported once from core's sources by
   rust-front's own pipeline (lib-unit's `export` at a committed key list, `test/core/k2/c2r-core-keys.txt`), each body judged
   once against rustc's built MIR in the oracle tier and packed, then read at check time with no record; (b) a record per
   program from rustc (rustc at every change of c2r: (b) of Q1 in disguise); (c) `c2r_rt` re-implementing the vocabulary without
   core (not possible for `wrapping_*` on 64 and 128 bits without overflow-free operators). *Recommended and taken: (a).*
3. **K2-Q3, arithmetic.** (a) `wrapping_*` for every C operation that can overflow, `as` for conversions, judged with overflow
   checks on; (b) plain operators, `-C overflow-checks=off` a build contract of the output; (c) `core::num::Wrapping<T>` values.
   *Recommended and taken: (a)*: the Rust means C's under any profile, and the judge catches a missed operator (probe r03).
4. **K2-Q4, the fallback.** (a) The dispatch tier D inside the structured printer, and classed refusals for setjmp, non-empty
   asm, frame builtins, VLAs and the wide types; (b) a flat-dialect Rust emitter (§12's table with a Rust template set, CRS18's
   "one more template set"): every refused function printed mechanically over a byte-array frame; (c) a machine tier through
   ci's call path, as CR4b's: impossible, c2r's Rust runs natively. *Recommended and taken: (a)*; (b) if the classes of slice 3
   ask for it.
5. **K2-Q5, memory.** (a) Rust's own: Rust locals and statics, musl's heap, addresses not ci's (`c2r-address` classed); (b) one
   `static mut` arena holding every C object at ci's offsets, read and written by address, as crt: exact addresses, no Rust
   objects at all. *Recommended and taken: (a)*: (b) is cf2g in Rust's syntax and no rung above it could exist.
6. **K2-Q6, libc.** (a) musl, declared in `unsafe extern "C"` blocks from the unit's declarations, linked by ci at check time and
   natively in the oracle tier; (b) the `libc` crate's declarations (a dependency, the same musl); (c) a Rust libc (printf in
   Rust, cxgo's way). *Recommended and taken: (a)*: the runs equal ci's by construction (measured: q03's printf).
7. **K2-Q7, the program's shape.** (a) `#![no_std]`, `#![no_main]`, C's `main` as `extern "C"`, a panic handler calling musl's
   abort; (b) std's `fn main` and `std::process::exit` (needs rsi's lowered std at check time, the main host's runtime, hours to
   build). *Recommended and taken: (a)*: measured to run (p01, p15), and the kernel's shape.
8. **K2-Q8, a safe rung in K2.** (a) S as §15.2 defines it (census's P3 facts, no new analysis: a function with nothing unsafe
   is printed without `unsafe`), and the reference rungs after slice 3; (b) KDS7 (a) to the letter: every function unsafe until
   K8. *Recommended and taken: (a)*: it proves no safety beyond what the operations show, which is KDS7's line, and the unsafe
   share then means what it says.
9. **K2-Q9, where ci and Rust differ on undefined behaviour.** (a) `c2r_rt` helpers that do what ci does (SIGFPE on division by
   zero and MIN / -1, cvttsd2si's float to integer, SIGSEGV on a null call); (b) Rust's own (`wrapping_div`'s panic, `as`'s
   saturation), each difference classed. *Recommended and taken: (a)*: the judge is ci's run, as CR4b's (§14.3).
10. **K2-Q10, the idiom tools.** (a) rustfmt and clippy 1.99.1 pinned beside rustc for the oracle tier, and the Arbace-side
    census and lint counts at check time (§15.6); (b) the oracle tier only, nothing at check time. *Recommended and taken: (a).*
11. **K2-Q11, the factoring.** (a) `arbace.kernel.cfacts` after CR4b's live slices merge, in §15.7's three steps, each judged by
    census's and cgo's outputs unchanged, c2r reading census's public `census` until then; (b) c2r copies what it needs; (c) c2r
    reads cgo's private functions through their vars. *Recommended and taken: (a).*
12. **K2-Q12, c2r's place.** (a) `arbace.kernel.c2r` beside `arbace.kernel.cgo` (D2's core passes), its verbs in
    `bin/core-kernel` (`c2r-sample`, `c2r`) and its records under `test/core/`; (b) KDS10 (a)'s `arbace/c2r/` and `bin/c2r`.
    *Recommended and taken: (a)*: D2 made c2r a core pass after KDS10; a `bin/c2r` for the kernel demo can be a thin alias later.

### 15.11 Round 13's decisions (queue 799)

Each taken on its recommended option, for the user to confirm; the classes left keep their reasons (§15.3,
test/core/c2r-divergences.edn).

1. **799-D1, a VLA's length.** (a) cstruct raises each variable size as a region of the declaration's `place.local`, its value
   yielded, the declarator's form unchanged (no operation or attribute added; the lowering back to C forms unchanged);
   (b) a new value operation before the `place.local` holding the length, its operand; (c) c2r reads the declarator's C form
   itself, as cgo's `vla-size` does (names, constants, + - * / %). *Recommended and taken: (a)*: the length is any C expression
   (an effect, a call), evaluated once where C evaluates it, and every pass after cstruct reads it as operations; (b) adds an
   operation to the dialect for what a region holds; (c) is C again after the raising.
2. **799-D2, a VLA's storage.** (a) `c2r_rt::vla`, one block a declaration, freed when the declaration runs again and at every
   exit of the function; (b) alloca's list with a mark taken at each declaration and released when it runs again: a mark goes
   stale when an earlier declaration's release frees past it (pr43220's two blocks in turn); (c) the blocks freed at the
   function's exit only: vla-dealloc-1's million passes hold 2 GB; (d) a Rust array of a bound: no bound is known.
   *Recommended and taken: (a)*: C's lifetime (an array dead when its declaration runs again, gcc's PR 19771) with no list.
3. **799-D3, a VLA's sizeof.** (a) The block's header holds the bytes taken at the declaration, `c2r_rt::vla_size`, the
   operand read from the `core.query`'s region; (b) a length local beside the pointer (two names a declaration, both hoisted
   by the dispatch tier); (c) cstruct raising sizeof into arithmetic over the length's value: the value is the region's, out
   of scope where a later sizeof stands. *Recommended and taken: (a).*
4. **799-D4, a VLA's escape.** (a) Its pointer returned by its function refused `c2r-escape`, its address stored printed
   (vla-dealloc-1, 20040811-1 and pr43220 store it into a volatile global and never read it after the scope); (b) both
   refused, as an alloca block's (777's L6): three defined programs lost. *Recommended and taken: (a).*
5. **799-D5, values VaList cannot read.** (a) A struct, a union, a vector or a 128-bit integer passed to the program's own
   variadic function as its bytes in u64 words, read back word by word: both ends the crate's, they agree on rust-front's
   route and natively; (b) x86-64 SysV's classification (an INTEGER eightbyte as u64, an SSE one as f64, MEMORY on the stack):
   `next_arg` cannot follow it where registers run out midway (a two-eightbyte struct goes whole to the stack, later scalars
   still take the registers left); (c) refused as before. *Recommended and taken: (a)*; an outside C caller of a printed
   variadic function passing such a value is the only case it does not cover, which a whole program never has.
6. **799-D6, 128-bit results of the overflow builtins.** (a) Operands of 64 bits or less computed exactly in `i128` or `u128`,
   the overflow by the result's sign or range; a 128-bit operand not yet (no program of the corpora); (b) every 128-bit case
   through `overflowing_*` pairs (a 129-bit sum's carry, a 256-bit product's high half): not built for want of a program.
   *Recommended and taken: (a).*
7. **799-D7, `_BitInt(N)` of N up to 128.** (a) Left `c2r-wide` with its reason (its N bits kept on every store and operation,
   its overflow at N bits, its conversions from N bits); (b) printed as `i128`/`u128` masked after every operation, as CR4b's.
   *Recommended: (a) this round*, (b) the next: its corpus (gcc-bitint-run, 90 programs, all refused) is outside te10, the
   mirror and c2r-sample, and most of its programs hold wider ones too (11 hold no literal width above 128).
8. **799-D8, a va_list that is no own object.** (a) Left `c2r-va` (pr64979's `va_list *` parameter, va-arg-13's struct member,
   va-arg-14's static, va-arg-21's malloc'd lists, va-arg-trap-1's static); (b) a pointer to a VaList for a `va_list *`
   parameter (pr64979 alone; a member or a static needs VaList's lifetime in a struct or a static, which Rust's VaList does not
   allow). *Recommended: (a)*, (b) when a corpus asks for more than one program.
9. **799-D9, the controls.** `vla-leak` (every block kept: c2r-vla.c's 2000 passes at 2000 addresses against ci's two) and
   `va-words` (the words read back in reverse: c2r-va-words.c's two-word values swapped), each caught by the run.
10. **799-D10, a run differing only in printed addresses.** cgo-frames.c (CR4b's sample, in c2r-sample's list) was refused
    `c2r-vla` until this round; printed now, its run is ci's but for the `%p` lines of leaf and addr_param (Rust's frames are
    not ci's, §15.4). (a) The class §15.4 names, `c2r-address`, built: the run's status and fault line ci's, neither a fault
    nor a timeout, and its whole standard output ci's once every address printed in cirun's memory is one token (as fixed by
    the review, below), a verdict `address` of its own, counted apart and never a pass of itself (a test whose own verdict
    passes the run keeps its pass), its evidence the differing lines' count and the first pair; (b) cgo-frames.c out of c2r's
    list (the list is cgo-sample's, shared; its other checks lost); (c) the row left differing, c2r-sample failing; (d) refused
    at the raise when a format prints `%p` (a format is not always a constant). *Recommended and taken: (a)*; its price,
    bounded by the review's fix: a number printed in lowercase hex that falls in cirun's heap or above it, [2^32, 2^33) as
    `0x1` and 8 digits or [0x7f0000000000, 2^47) as `0x7f` and 10, is taken for an address; a 64-bit hash's `%#lx` (a chance of
    about 2^-24 to fall there), a 32-bit `%#x` and a static's address (cirun's Data, 7 digits) stay `differs`.

**Fixed (review).** The review of 00d2379c7 (reports/799-review.md) found three faults and one gap, each shown failing at
00d2379c7 and passing after by its fixture or control:

- *H1, the address rule hid real differences.* The kept outputs were cut to their first MiB and compared through `$(...)`,
  which drops trailing newlines and NULs, and the token (`0x` and 8 or more hex digits) took any 64-bit value for an address:
  bigout.c under C2R_FAULT=post-pre (its difference past the first MiB) and hash.c (an FNV-1a `%#lx`) were `address`. Now
  `c2r_run_keep` keeps the sha256 of the whole output through `c2r_unaddr` beside the first MiB, `c2r_addr_only` compares the
  two digests byte for byte and refuses a timeout's run, and `c2r_unaddr`'s token is an address of cirun's heap, mmap or stack
  (crt's regions, go/arbace/crt/mem.ae) as a whole token. The runs differ as they are (cgo_same), so a differing address is
  required. The controls hold eight planted pairs through the same functions (`control address`): a stack's and a heap's
  address `address`; extra trailing newlines, a NUL, a 64-bit hash, a 32-bit `%#x`, a difference past the first MiB and two
  timeouts `differs` (six of the eight fail under 00d2379c7's rule).
- *H2, address overrode a test's own verdict.* torture-execute-mirror's return-addr.c (its reference `:o2 :differ`, the status
  alone compared) passed before the rule and was `c2r-address` after: the mirror 90/100 at 00d2379c7, not the 91 reported.
  test/core/c2r.ae's outcome asks arbace.c.run/result first and classes `c2r-address` only a run it does not pass.
- *H3, a constant 128-bit argument through `...` lost its type.* arg-for's word branch passed the bare literal, bound as Rust's
  i32 (`f(1, (__int128) 7 << 64, 5)`: "big 5" against ci's "big 7005"; `(__int128) 9` read 16 bytes from 4): it passes
  `typed-lit`'s form now. rust-front took the out-of-range literal where rustc refuses it (overflowing_literals): a judge gap,
  left open, for the oracle tier's rustc to catch.
- *M1, a VLA's element aligned above 16.* `c2r_rt::vla`'s data is malloc's plus 16; valign.c's `_Alignas(32)` element is
  refused `c2r-vla` now (ci's own VlaAlloc is 16-aligned too, so ci's "align 129" is not gcc's either).

The counts after (each corpus's rows the fixes can reach rerun with `--only`: a differing or address row, a 128-bit argument
through `...`, an aligned type): c2r-controls' 17 faults each refused by its judge, the base passing, the 8 planted pairs right;
c2r-sample's 58 programs 46 equal, 2 both faulting, 1 c2r-address (cgo-frames.c), none differing; the mirror's return-addr.c,
pr92904.c and pr91597.c pass, the mirror 91/100 again; te10's 931004-6.c, align-1.c and strct-pack-2.c pass, te10 148 as
reported (it has no differing row for the rule to take).

Left, the review's L's: vla-leak's fixture sees the blocks kept on re-entry, not the frees at the exits (the review's vxnest.c
shows them freed); `sizeof(int[k++])` is not yet as a query of no constant, and `int (*p)[n]` and `&a` have the bare reason;
va_word reads a struct's padding bytes (uninitialized to Rust, harmless here).

### 15.12 K3: the brief (queue 804)

K3 (doc/KERNEL-DEMO-SURVEY.md §8: the ladder, the first ten TUs in Rust booting to the same transcript) on c2r's core passes:
doc/core/K3-BRIEF.md. It holds the boot path in Linux 7.3.8's pinned tree, the raise-only measurement of 22 TUs on that path
under an approximate configuration (2026-12-18), and the slices with their sizes (K3-S0 to S7). It also holds the decisions
K3-D1 to D8 (nothing taken) and the coordinator's answers to its questions K3-Q1 to Q11, read from the demo's tree the same
night. They correct the configuration: the demo's resolved `.config` is kept on its host, so the measurement is to be repeated on
it, with the `-E` texts regenerated and checked by their recorded digests. Nothing is built.

The measurement found four gaps in Arbace's general GNU C:

- three in repr/c's preprocessor: GNU's comma paste with a named variadic parameter, `,##` with no space before it, and
  `_Pragma` of a macro-expanded operand;
- one in the checker: a packed enum's size is 4, not gcc's 1. This is a layout bug that c2r's layout lines would carry.

The note's §3.1 has their places.

**The user's ruling (2026-12-19, about 07:25 UTC, relayed by main for queue 816):** "K3-D1..D8 all as recommended": D1 to D8 (a),
with D3 (b) as K4's first slice. So: D1 a second program shape in c2r, the TU; D2 each TU-shaped fixture judged hosted by a
harness against ci; D3 asm in C shims printed by repr/c for K3, K4 opening with `asm!` for register-operand asm; D4
`__builtin_constant_p` by the checker's integer-constant-expression rule, classed where gcc's inlining folds otherwise; D5 the
checker's packed enum fixed as general GNU C; D6 K3's reads from gcc's `-E` on the demo's host, regenerated and checked by
digest; D7 `__func__` and anonymous members in c2r's core rules; D8 the brief's §5 ten, reordered by the executed set.

**D5, as built (queue 816):** arbace.c.check gives a packed enumeration without a fixed underlying type gcc's narrowest type
(doc/c/SPEC.md §12.3; gcc 15.2's c-decl.cc `finish_enum`), for the attribute after `enum` and after `}`, which repr/c's forms
keep as the declaration's `:c/type-attrs`; packed after `}` stays off the member. The fixture is test/c/run/packed-enum.c (self-
checking, in the essential check and AOT lists; gcc's run owed to the oracle tier). c2r's layout lines read the checker's
`:under`, so they follow.

**D7, as built (queue 816):** K3-S2's `__func__` and K3-S3's anonymous members are c2r's core rules (§15.3's bullets), each with
a fixture in c2r-sample (test/core/kernel/c2r-func.c, c2r-anon.c: run equal to ci's) and a control in c2r-controls (func-name,
anon-path: refused by the run judge). c2r-sample went from 58 programs (46 equal, 2 both-fault, 1 c2r-address) to 60 (48 equal,
the same others), no other row moving. The review's fixes (reports/816-review.md): a union the path starts in makes the access
unsafe (H1), checked by c2r against the C records; generated names past every name reachable (M1); anonymous types named by
their container (L6); c2r-anon.c's rows for each, and the control anon-union-sibling (a member of a union's later anonymous
struct resolved through the first: refused by the run judge).

**D1, D2 and L6's rest, as built (queue 817; built as recommended, not ruled beyond K3-D1..D8):**
- **L6's rest:** an untagged record takes the name of the typedef naming it (`typedef struct {..} T` is `T`, its anonymous
  members' types `T__anon_0`); one a named member holds its container's and the member's (`struct {..} pos;` in `dev`:
  `dev__pos`); one no typedef or member holds (`struct {..} x;`, a cast's) takes `anon_` and 8 hex digits of the sha-256 of
  its C content (kind, members' names, qualifiers, types and widths, a member's record by its own name, its packing and
  alignment; 817's review L2: no longer Java's 32-bit hash): mechanical, the same in every unit, never the checker's key.
  Chosen over the declarator's name, which a record of several declarators (or none, a cast's) does not have once. A C tag
  keeps its name: a generated name never takes another record's tag (L1); two records of one generated name still take `_`
  by the order c2r registers them (the names judge refuses a cross-unit mismatch, never silent).
- **D1 (a):** the TU shape, §15.1's bullet.
- **D2 (a), the judge of the shape:** a TU fixture `X.c` with a hosted harness `X.main.c` beside it (main, the objects and
  functions the TU declares and does not define, its calls of the TU's functions through their declarations). ci runs the two
  units linked (`link-text` of both); c2r prints each in the TU shape, the harness the crate's root and the TU its module `tu`,
  and §15.5's route runs the crate against ci's run. **The judge's crate linked the units by path, not by symbol (decision
  49, ruled (the user, 2026-12-19): "Confirm"):** a name one
  unit declares and the other defines was the other's item by `use` (`use tu::tu_sum;`, `use super::table;`), and a type both
  define (the same C content: the names judge below) is the root's, because rust-front's codegen neither joined a foreign
  declaration to the crate's own definition of its symbol (the first one met was kept: a `static mut` the harness defines
  under `no_mangle` was declared external and read as address 0) nor emitted a `no_mangle` static reached only through another
  unit's declaration (rustc's collector roots it). **Queue 828 retires that workaround (§15.14; awaiting the user's word,
  decision 49 stays the user's ruling until then):** rust-front's codegen now does both (after-tags 51 and 52), so each unit's
  undefined names are in its own extern block and link by symbol to the other's `#[unsafe(no_mangle)] pub` items, as ci and
  the kernel link them; the shared types alone stay the root's by `use`. What the retirement cost: at 828's first commit,
  one shape the `use` paths ran equal was refused, a TU static initialized with a pointer to a function the harness defines
  (`int (*tu_fp)(int) = h_fn;`, an ops table naming another unit's function: "no body for", mono rooting the extern block's
  function as an item of the crate); 828's fix round lays that pointer out as a function allocation by its link symbol
  (§15.14 item 7, H1; c2r-tu-fnptr.c), after which no shape is known that the `use` paths ran and the symbol linking does not. The TU as the kernel holds it, its
  extern block whole and its types its own, is printed beside (`pN.tu.rs`), round-tripped by repr/rust, and compiled only by
  rustc in the oracle tier.
- **The names judge:** a record both units define with the same C content (c-sig: tag, or kind and members, nested records by
  their content, packing and alignment) is printed under the same Rust name in both, else the row's print judge refuses it
  (`det=names ...`).
- **The symbol judge (817's review, M4):** path linking hides the TU's external interface, so the TU as the kernel holds it
  (`pN.tu.rs`'s forms) is compared with its C unit's external definitions: its top-level `#[unsafe(no_mangle)] pub` statics
  and functions, with the external functions its C shim holds, against the unit's definitions of external linkage, by name
  and kind (object or function); a difference refuses the row in the print judge (`det=symbols [:missing [:fn tu_mean]]`).
  Control tu-nomangle (the TU's external items without `no_mangle`). The summary counts the names or symbols judge failing.
- **Two alternatives not taken (L8):** a `const` external object is `static mut` (sound: another unit may declare it without
  `const`), not `pub static` (read only, as gcc's .rodata; writing one is undefined in C); `__builtin_unreachable` is
  `panic!()` in the kernel profile (§15.3 musl's abort hosted), not `core::hint::unreachable_unchecked()` (gcc's meaning:
  undefined if reached), the checked choice while K3 runs.
- **Fixtures** (test/core/kernel, each with its `.main.c`): c2r-tu-array.c (an extern array of no size, an extern object, a
  typedef'd struct the harness shares after a struct of its own, so the checker's keys differ), c2r-tu-initcall.c (an
  external array of function pointers the harness walks to its null, static functions reached only through it, a static of a
  function pointer), c2r-tu-object.c (an extern struct object read and written, the TU's external object the harness writes,
  a division through the kernel profile). **Controls:** tu-roots (its external objects no roots: the TU's table of
  function pointers unprinted; the symbol judge refuses it first since 817's review, the front the harness's use after) and tu-key-name (the checker's key's name, L6's before:
  the print judge's names). The `[T; 0]` of an extern array is in the TU's extern block, linked by symbol to the harness's
  definition since queue 828 (c2r-tu-array.c's run reaches it; before, the judge's crate replaced it by the definition's path).
- **S4 (K3-D4 (a)):** §15.3's `__builtin_constant_p` bullet; R8 there.
- **S6 (K3-D3 (a)), asm on the ladder:** a function holding an asm statement that runs an instruction (census's `:asm`, not
  every one a barrier) is C's: printed by repr/c into a C shim TU beside the Rust, one a unit (`pN/shim.c`, a pair's TU's
  `pN/shim.tu.c`; arbace.kernel.c2r's `shim-text`), and called from the Rust through its wrapper `c2r_asm_U_NAME`, U 8 hex
  digits of the sha-256 of the unit's path (817's review, H1: two units' static functions of one name, and a header's inline
  one shimmed in every TU that reaches it, never one symbol), of external linkage (`T c2r_asm_U_NAME(PARAMS) { return
  NAME(ARGS); }`), declared in the Rust's `unsafe extern "C"` block; an external function its own C symbol, no wrapper, the
  shim keeping it external and the other unit linking it by symbol, never by path (M1). Its rung **C** (the functions'
  column `NAME:C`, the `rust=` column S/V/U/D/C/refused and the summary's "C N", L3), its class `c2r-asm` counted as the C
  share, never a refusal. The shim holds the unit's directives and declarations (a
  system header's include kept, a local header's forms spliced in its include's place, so the shim reads alone), no function
  and no object of the unit's but the shimmed ones as written (a header's inline one too) and their wrappers. **Built as
  recommended, not ruled:** a function is shimmed when its body calls none of the unit's functions but another shimmed one
  (in C, within the shim), names no function by address and no file-scope object, is not variadic, takes no aggregate by
  value (the route's extern ABI lowers such a call SysV's way while ci passes the struct: 817's review M6, the ABI main's)
  and is not `main`, and no function or object initializer of the unit takes its address (a Rust pointer would name no
  Rust function: M2); any other stays refused `c2r-asm`, its reason naming the condition (`asm, no C shim: it calls plain,
  the unit's, not shimmed`; L5, fixture c2r-asm-refusals.c) (its objects would need the Rust's statics exported to C: K4's,
  or S6's next step). The
  wrapper, not a rename, keeps the C text as written (a static inline function of a header stays one). **The judge:** the
  shim is linked beside the Rust's lowered program in ci's batch (bin/lib/core/c2r's `ci.list`), its run judged against
  ci's run of the C as §15.5's route; ci runs only the asm lower-asm makes C (an empty template, x87's `fsqrt` and
  `fpatan`), so a fixture's asm is those, the kernel's (cr reads, `native_save_fl`) the oracle tier's: gcc on the shim,
  rustc on the Rust, linked. Fixture test/core/kernel/c2r-asm-shim.c with its header c2r-asm-shim.h (an own asm, a header's
  inline asm, a shimmed function calling another, callers in Rust) and c2r-tu-shim.c with its .main.c (each unit's static
  `sq`, ci's `104.000 6.000 5.000`; the TU's external `tu_sq` called from the harness); controls asm-shim-args (the
  wrapper's arguments reversed: the run) and asm-unqualified (the wrapper named by the function alone: the run).
- **Left of S1:** the attributes of K3-BRIEF §4 (`section`, `used`, `weak`, `alias`, `noreturn`, the inline ones); the TU as a
  crate of its own with the demo's panic handler (today the TU is a module, its crate's root another's).

### 15.13 Round 14's decisions (queue 818)

Each taken on its recommended option, for the user to confirm (none is ruled); the classes left keep their reasons (§15.3,
test/core/c2r-divergences.edn).

1. **818-D1, `long double`.** ci's is x87's 80-bit extended in software (crt's `Wide` of N 80, wty `q80`, queue 522's CR3 (a)),
   16 bytes aligned 16 as the psABI lays it out. (a) A `u128` holding its bits (the 64-bit significand with its integer bit in
   bits 0-63, the sign and exponent in 64-79, the rest 0: x87's bytes in memory), its arithmetic `c2r_rt`'s `f80_*`, a port of
   crt's exact paths (fpack, qun, qAddSub, qMul, qDiv, qCmp, qtrunc, fbits, WFromFloat64): each result the exact one rounded
   once to nearest even, a NaN operand giving x87's default NaN (negative, quiet), the integers' conversions exact up to 64 bits
   and rounded once beyond, the binary formats' conversions rounded once (no double rounding through f64), a conversion to an
   integer the low bits of its value truncated toward zero (ci's W2I: crt's Uint64 of qtrunc, a NaN or an infinity 0), a
   constant's bits ci's builder's (arbace.c.build's q128-hex of the checker's exact decimal), an operation of two constants
   folded the same way where no special value takes part and its result is no zero (a static's initializer: complex-7's `1.1L +
   2.2iL`), gcc's classification builtins of a long double inline as ci's builder's wide case (`__builtin_isnanl`, `isinfl`,
   `finitel`, `signbitl`, `fabsl`), musl's `fabsl` and `copysignl` as their bit operations on the sign; (b) `f64` (CS35's old
   rule, which ci left at queue 522: every line printing more than 53 bits differs from ci); (c) a `#[repr(C, align(16))]`
   struct of `[u8; 16]` with the same functions (the same layout, a name instead of `u128`, and a derive on every program); (d)
   C shims (rung C, ci's own arithmetic: no Rust in the program's arithmetic at all); (e) Rust's `f128` (binary128: not x87's
   format, and rust-front's back end stubs it). *Recommended and taken: (a).* What it does not cover is refused `c2r-wide` by
   its construct: a long double through a C function's `...` (printf's `%Lf`: x87's class passes it in memory, no Rust type's
   does), a C function's long double parameter or result (musl's `sqrtl`), a conversion to a 128-bit integer, `_Float128`
   (binary128: a second format of the same port, not built: no program of te10, the mirror or c2r-sample holds one alone). The
   `...` case is the one the sample meets (mir/lacc's long-double-load.c and cgo-ops-builtins.c print through `%Lf`): (f) a call
   of a C variadic function holding a long double made a per-unit C shim (K3-S6's, rung C: `printf (fmt, x)` with x's bits
   copied into a `long double`), the C share growing by each such call, is the alternative for the user, not built. Fixtures:
   test/core/kernel/c2r-ldouble.c (equal to ci), c2r-ldouble-refusals.c (each refusal by name); controls `f80-round` (a tie
   rounded up: c2r-ldouble.c's `even` line) and `f80-fold` (below).
2. **818-D2, `_Complex`.** (a) `#[repr(C)] #[derive(Clone, Copy)] struct CplxT { re: T, im: T }`, one a part type (`CplxF64`,
   `CplxF32`, `CplxLd` of 818-D1's parts, `CplxI32` and the other integer parts of GNU's complex integer types, CS105), its
   operators ci's builder's (carith, icarith, wcarith: + and - by parts, * as (ac - bd) + (ad + bc)i, / of floating parts as
   ((ac + bd) + (bc - ad)i) / (cc + dd), gcc -O0's formulas without __muldc3's and __divdc3's care for infinities, SPEC §13's
   complex-edge class on ci's side), each part's arithmetic its type's (float's in f32, an integer part's wrapping), == and !=
   by parts, `~` the conjugate, GNU's `__real__` and `__imag__` the struct's fields (lvalues too), a conversion by parts (a real
   value the real part, the imaginary 0; to a real type the real part; to _Bool either part nonzero), musl's creal, cimag and
   conj (and their f, l and `__builtin_` spellings) inline as the part, the part and the negated imaginary part, its operands
   bound once in order; (b) `[T; 2]` (no field names, the same layout, `__real__` an index); (c) rung C shims for every
   operator. *Recommended and taken: (a).* Refused `c2r-wide` by name: a complex value through a C function's `...` or to or
   from a C function (their SSE and x87 classes are no struct's in every case), a division of complex integers (gcc's wide
   method, an integer division with a zero test of its own: not built), a part type wider than 64 bits other than
   long double's. Fixture: test/core/kernel/c2r-complex.c.
3. **818-D3, a constant expression of long double.** ci's builder emits the checker's value for any expression the checker
   folds (build.ae's `const-node` of `:v`, build.ae:1574-1575), and the checker keeps an exact value (`:ld`) for a literal, a
   sign and a conversion to long double only: an operation of long double constants, a comparison of them (check.ae:1702-1717)
   and a conversion of one to another type (check.ae:2470) are folded through double. `static long double third = 1.0L / 3;`
   holds the double 1/3 widened, where gcc folds in x87's precision (`third * 3 == 1.0L` is 1 under gcc, 0 under ci), and
   `(long long) 1e30L` is the double's conversion. (a) c2r follows ci: the operation's `:value` as the constant, as the
   builder takes it, for an arithmetic operation, a comparison, a conversion and `!` whose operand is a long double (the
   review's H1: the comparisons and conversions first used the exact value); the run equal to ci's; (b) c2r computes it at
   run time, exact to 64 bits, gcc's answer, ci's run differing; (c) the checker keeps exact values through the operations of
   long double, ci and c2r both gcc's (a checker change, out of this round). *Recommended and taken: (a)*, with (c) owed to ci:
   the oracle tier's gcc will show it, and the fix belongs to the checker. When after-tag 58 moves ci's constants to f80, c2r
   moves with it: it takes the checker's value wherever ci's builder does, so the exact value is read where `:value` is now
   (f80-folded and num.arith's fold, as a literal's exact decimal is). Controls
   `f80-fold` (an arithmetic operation at run time: c2r-ldouble.c's `third` and `t*3==1` lines differ from ci's) and
   `f80-fold-cmp` (a comparison, a conversion or `!` at run time: its `c cmp` and `c int` lines differ).
4. **818-D4, the classes left this round.** `_BitInt` stays `c2r-wide` (799-D7); `_Float128` and the decimal types stay
   `c2r-wide` with their reasons (torture-execute's only one left besides 990413-2's shimmed `sqrtl` is pr80692's `_Decimal64`).
   c2r-vla's rest and c2r-va's rest but 818-D5's are round 15's, each refusal naming its construct (fixtures
   test/core/kernel/c2r-vla-refusals.c and c2r-va-refusals.c, refused by their reasons):
   - *c2r-vla* (the hosted profile; the kernel profile refuses every VLA and alloca, 817's rule, unchanged): a VLA member of a
     structure (GNU's: 20020412-1, 20040308-1, 20070919-1, align-nest, pr82210; its members' offsets computed where the
     definition stands, ci's dynamic members, which a `#[repr(C)]` struct cannot hold: the options are a byte buffer with
     offsets computed at run time, or no Rust struct at all), a pointer to a VLA and a VLA parameter (pr22061-1, -3, -4: its
     stride the VLA's size, a value computed at the function's entry; cstruct keeps its length only in the declaration's tag,
     not as a region c2r could print: a cstruct change first), a typedef's VLA (its length evaluated at the typedef, no region
     either), and a static VLA, now refused as the program's error (a constraint of C23 6.7.7.3p2, C11 6.7.6.2p2, which ci's
     checker accepts: owed to ci, not to c2r). The refusal of a VLA as a type names its constructs (a structure's member, a
     pointer to one, a parameter's, a cast's). A VLA a GNU nested function names refuses its function's tree (921017-1, an
     error before: the nested functions' statics typed it outside any function's refusal).
   - *c2r-va:* a va_list in a struct (va-arg-13), in a static (va-arg-14, stdarg-1's `gap`, va-arg-trap-1), in the heap
     (va-arg-21), a static `va_list *` (stdarg-1's `pap`). ci's va_list is a `void *` (8 bytes, doc/c/SPEC.md §7.9) and
     Rust's `VaList` is no such object (a lifetime, and its size the target's `va_list`'s): the options are (a) the VaList's
     bytes kept in the object (a struct's, a static's) and read back through a pointer, which needs VaList's layout pinned,
     or (b) a struct's va_list member a VaList member (the struct no longer ci's layout, its layout line refused). Round 15's,
     *(a) recommended* once the layout is known. The promotions-undefined types (`va_arg (ap, char)`, `short`, `float`)
     appear in no program of te10, the mirror or c2r-sample: ci reads the slot's low bytes (build.ae's va-arg: a place of the
     type at the slot), gcc's build of the same call traps when reached (gcc/gimplify.cc's gimplify_va_arg_expr), so a rule
     would follow ci against gcc; left
     refused until a program asks.
5. **818-D5, a va_list behind a pointer.** A `va_list *` parameter or local (by its declared type as written, `(* va_list)`,
   as 799's va_list objects) is a `*mut core::ffi::VaList`; a va_list's address `&raw mut ap`; va_arg through it the
   pointee's `next_arg` (the caller's list advanced by its callee's reads, as C shares it: pr64979); a read through it the
   pointee's clone; another pointer given to a `va_list *` parameter cast to it, as C converts it (pr64979's
   `(va_list *) (void *) &ap`, a null pointer tested). Refused c2r-va: va_start and va_copy through the pointer (an
   assignment through a raw pointer drops the VaList there, which may hold none; va_copy is parse.ae's `dst = src`, so the
   refusal is the store's: a VaList stored into a place that is no own va_list object, the review's M1, and one stored into
   an object holding no VaList, an array of va_list's element, L6), a function with a `va_list *` parameter
   taken as a value (its pointer type would not be the definition's). Options: (a) this; (b) the va_list object's bytes
   behind a `*mut *mut c_void`, the callee rebuilding a VaList from them, which needs VaList's layout pinned (D4's (a));
   (c) leave it refused. *Recommended and taken: (a).* Fixture test/core/kernel/c2r-va-pointer.c (refused c2r-va at
   6646f82b4, equal to ci now); control `va-ptr-copy` (va_arg through the pointer a clone's, the caller's list never
   advanced: the run differs).
6. **818-D6, `__builtin_classify_type`.** The three programs long double freed (20040709-1, -2, -3) ask gcc's type class of
   an operand. (a) The operand's C type, from the operation producing it (a literal's its `:c.lit-type`, the review's H2; an
   operand of no C type refused by name), classed as ci's builder classes it (build.ae's `__builtin_classify_type`: the type
   decayed, an enum its underlying integer's class 1, `_Bool` 4, a floating type 8, a complex 9, a pointer 5, a structure 12,
   a union 13, anything else -1), the operand never evaluated (one with an effect refused, not dropped); (b) the class from
   the operand's Rust type, which cannot tell `_Bool` from `unsigned char` (both `u8`) nor an enum from its integer; (c) leave
   it not yet. *Recommended and taken: (a).* gcc promotes an expression operand as an argument of `...` (its manual, Other
   Builtins): an enum and `_Bool` are int, class 1. So `_Bool`'s 4 is ci's difference from gcc (build.ae:2037), owed to ci's
   builder and shown by the oracle tier's gcc (c2r-classify.c's first line reads `1 1 1 1 8` under gcc, `4 1 1 1 8` under
   ci); an enum agrees. Fixture test/core/kernel/c2r-classify.c (not yet at 2b7922ce3, equal to ci now); control
   `classify-bool` (`_Bool` an integer's 1: gcc's answer, which the run judge against ci refuses).
7. **Left for the oracle tier and later rounds (the review's L1, L2).** A refusal's reason is keyed by the function's C name:
   two trees' nested functions of one name (p3/vla-nest4.c's `size`) share one row, and such a program is not translated
   before 818 either (the name defined twice, not yet). A va_list's address taken where va_start does not dominate it
   (`va_list *p = &ap; va_start (ap, n);`) prints `&raw mut` of an unassigned VaList: rust-front runs it, rustc refuses it
   (E0381); refusing it needs a dominance test c2r does not have, so it is owed to the oracle tier's rustc. The refusal
   fixtures pin each refused function's reason (`c2r-expect:` lines c2r-sample checks, with a planted negative control: the
   review's M2).
8. **The runs owed to the main host** (the oracle tier, at its pins), at this round's tip:
   - rustc: the step `c2r-rustc` (§15.5's judge 6, queue 875) runs it over c2r-sample's programs, c2r-ldouble.c, c2r-complex.c,
     c2r-va-pointer.c and c2r-classify.c among them; `bin/core-kernel c2r-rustc --only LIST` over LIST, the 58 programs that moved
     (the counts below). No `RUSTC_BOOTSTRAP` (c_variadic is stable since 1.99.0, §15.3) and Alpine's target triple, not
     x86_64-unknown-linux-musl, as this item first had it. Still by hand: the review's p2/va-uninit.c, expected E0381.
   - gcc (the oracle tier's x86-64 gcc), `gcc -std=gnu23 -O0 F.c -lm` and the same at `-O2`, each run compared with ci's:
     c2r-ldouble.c (the `third`, `t*3==1`, `c cmp`, `c int`, `c dbl`, tie and `fabs nz` lines: D3), c2r-complex.c (the
     `1/0` line, libgcc's `__divdc3`), c2r-classify.c (`_Bool`'s 1: D6), c2r-vla-refusals.c (an error at `static int a[n]`),
     and the torture rows complex-6, complex-7, conversion, ieee/inf-1, inf-2, pr39228, 20030914-1, ieee/copysign1, -2 and
     ieee/fp-cmp-8l.

Round 14's counts (queue 818, from 720bd68e3): torture-execute's te10 148 → 150 of 154 (complex-6 and 20030914-1; left
20020412-1 `c2r-vla`, bitfld-5 not yet, frame-address and va-arg-pack-1 `c2r-frame`); the mirror 91 → 96 of 100 (complex-6,
conversion, ieee/inf-1, inf-2 and pr39228; left 20031003-1 both faulting, an out-of-range conversion, pr51447 `c2r-unraised`,
pr64242 and pr84521 `c2r-setjmp`); c2r-sample 68 programs, 54 equal to ci → 75, 58 equal (the seven fixtures, three refused
by their reasons); torture-execute raised whole (1532 programs) ok 1376 → 1434, `c2r-wide` 60 → 2 (pr80692's `_Decimal64`,
990413-2's shimmed `sqrtl`), not yet 61 → 61, `c2r-va` 5 → 6 (stdarg-1 and -2 in from `c2r-wide`, pr64979 out), `c2r-vla` 8
→ 9, error 2 → 0 (ieee/fp-cmp-8l translated, 921017-1 refused `c2r-vla`), each of the 58 programs that moved to translated
judged equal to ci's run.

### 15.14 rust-front's statics across units (queue 828, after-tags 51 and 52)

Each taken on its recommended option, for the user to confirm (none is ruled). rust-front's codegen (arbace/rust/back/codegen.ae's
`alloc-sym!`) kept the first static it met for a symbol, gave every static `internal` linkage, emitted only the statics a body
named, and build-run found a static by its name alone (`fix-static`; mono's `:statics` keyed by name, the last of a name
kept). So a crate of two units linked by symbol read address 0: the harness's extern `tu_total` declared and never joined to
the TU's definition (c2r-tu-object.c), a static named only in another's initializer `external global [0 x i8]` (817's review
t4, `int *tu_px = &tu_x;`, and s1b), the kernel's `LIST_HEAD` self-reference and ops tables likewise; and two modules'
`STR_0` became one symbol holding the first one's bytes.

1. **828-D1, a symbol's definition wins over its declarations.** A static of the crate's extern block (`unsafe extern "C" {
   static mut X: T; }`) is a declaration (`@X = external global [0 x i8]`), never defined from another static's value found by
   its name; the crate's definition of the same symbol replaces that declaration whenever codegen meets it (rustc predefines
   every static of the unit before any body, and a foreign item's `get_static` finds that global by its symbol). Options: (a)
   this, in codegen, by symbol; (b) build-run resolving a foreign item to the crate's definition of its link name before
   codegen (one place, but a second resolution beside codegen's, which meets the same symbol from std's bodies too); (c) keep
   the first static met and keep linking by path (decision 49). *Recommended and taken: (a).* Control `rf-static-first` (the
   first one kept: c2r-tu-object.c's `tu_total` declared, the run faults at address 0).
2. **828-D2, every static a root.** rustc's collector roots every static of the crate, whatever its visibility or attributes
   (rust-src 1.99.1, compiler/rustc_monomorphize/src/collector.rs:1650-1654, RootCollector::process_item: each
   `DefKind::Static` a `MonoItem::Static`); a static with an extern indicator or `#[used]` is reachable
   (compiler/rustc_passes/src/reachable.rs:433-456, has_custom_linkage), so static_visibility never internalizes it
   (compiler/rustc_monomorphize/src/partitioning.rs:779-800). (828's first commit rooted only the statics an extern indicator
   names and said that was the collector's rule; it was narrower, and a `#[used]` static nothing names was dropped: the
   review's M3.) With no record (c2r's route, build-run's record-less run), every static of the crate but an extern block's
   is laid out from its own value (the run's CTFE of its body, `:static-value`) into the allocations of the crate's last body
   (`*root-statics*`, marked `:root`), and codegen defines each after that body, so after every body has named what it names
   (a foreign declaration of a root's symbol met first, D1's case); a root neither exported nor `#[used]` whose value the CTFE
   cannot give is left out (internal and named by nothing, it is unobservable; rustc would evaluate it, and its E0080 is
   not Arbace's to invent), an exported one so is refused by name (item 7, H2). Options: (a) rustc's whole rule, as now; (b)
   828's first rule, extern indicators alone (smaller, but 831's `#[used]` and `#[link_section]` statics, which only a section
   names, would be dropped); (c) a module-level form of roots (`mir/roots`) codegen reads apart from the bodies, so that the
   roots do not ride the last body of `:order` (the review's L9: if that body ever dropped out of the module the roots would go
   with it; with no record a refused body refuses the module, so it cannot happen today, but a record's run would meet it);
   (d) roots in a run with a record too (the record's statics carry no value for a static no body names: no CTFE there, and
   build-run's `:static-value` is the record-less run's; large, proposed for filing). *Recommended and taken: (a)*, with no
   record only, the carrier the last body (c) left for when a record's run roots.
3. **828-D3, external linkage.** A static `no_mangle` names, or `#[used]`, is emitted `@X = global`, not `internal`, as
   rustc's static_visibility leaves a reachable static uninternalized (partitioning.rs:779-800; reachable.rs:433-456); the
   crate's other statics stay `internal` (rustc's Visibility::Hidden, then internalized). Mono's `:static-defs` carry
   `:export`, in both modes since the fix round (item 7, main's (b)). Not as rustc: an immutable static is `global`, never
   `constant` (rustc's codegen_static marks a non-mut Freeze static constant; build-run's record-less values carry no
   mutability, which predates 828, and c2r prints every external object `static mut`: the review's L3, for main);
   `dso_local` is not printed (rustc's should_assume_dso_local for an executable's own statics, mono_item.rs; check.ae's
   comparison drops linkage); `export_name` gives no external name (the symbol stays the mangled one, which predates 828; c2r
   never prints `export_name`: the review's L4, for main). Options: (a) this, exported or `#[used]` external and every other
   static internal; (b) every crate static external and hidden (simpler, a C unit could then bind a symbol rustc keeps
   internal, which hides a missing `no_mangle`); (c) rustc's whole rule, `constant`, `dso_local` and `export_name`'s name
   included (L3 and L4: the values' mutability and the symbol's name, beyond this round). *Recommended and taken: (a)*, (c)'s
   parts proposed for filing. Control `rf-export-internal` (every no_mangle static internal: the run equal, the link judge
   refuses it).
4. **828-D4, a static by its def path.** A built body carries each static allocation's def path (`:alloc-statics`, as
   def_path_str writes it: `tu::tu_x`), a static's value's relocation carries it (`:path`), and build-run finds the static by
   it before its name (mono's `:static-defs`: every static by its path, marked `:export` or `:extern-block`); an allocation's
   text keeps its name as before (rustc's dump prints `static: tu::tu_x`: changing the text, which the rust crop's records
   would see, is left to a round that reruns them). Options: (a) this side map; (b) the text's name the def path (closer to
   rustc's dump, but every record's MIR text judged again); (c) names kept, a crate with two statics of one name refused.
   *Recommended and taken: (a).*
5. **828-D5, the link judge.** One module's run cannot see a symbol's linkage, so a new judge reads rust-front's module: each
   `#[unsafe(no_mangle)]` static of the printed crate is a definition of external linkage in `pN.ours.ll` (bin/lib/core/c2r's
   `c2r_link_bad`), checked after a run that passes or is classed (equal, both-fault, address); a failure is the row's
   `run=link` (the summary's "differing or refused", the corpus judge's `c2r-front`), its evidence the statics (`tu_x internal
   global`, `tu_seen declared only`, `tu_ops absent`). Options: (a) this; (b) a C shim of the fixture reading the Rust's static
   by symbol, the run then seeing it (S6 refuses a shim naming an object today); (c) the symbol judge's (M4), which reads the
   printed text only and cannot see codegen. *Recommended and taken: (a).*
6. **The judge's crate links by symbol** (§15.12's D2): translate-pair's `use`-path imports removed; decision 49's workaround
   retired, awaiting the user's word. Fixtures (test/core/kernel, each with its `.main.c`): c2r-tu-addr.c (817's review t4, its
   run2/judge/p3/p3.ours.ll:19-20 shape: a static reached only through another's initializer), c2r-tu-hidden.c (s1b: a const
   external object, an internal static whose address an external one holds, written through it), c2r-tu-listhead.c
   (`LIST_HEAD`'s self-reference, an ops table of static functions behind an external pointer, a `no_mangle` static only the
   harness names, the harness's counter the TU declares). Each faults at address 0 at 0376489d1 (c2r-tu-object.c too, linked
   by symbol) and runs equal to ci at queue 828. The controls `rf-static-first` and `rf-export-internal` are rust-front's: the
   fixture raised unfaulted, the fault planted in codegen for that program alone (`RF_FAULTS=pK=NAME`, read by
   arbace.rust.back.check's `emit-mono`, and since the fix round by build-run's `batch-main` too).
7. **828's fix round (its review: ready with fixes).** None of these is ruled either.
   - **H1, a foreign function's pointer in a static's value.** Mono rooted every function a static's initializer reifies,
     an extern block's function too, which has no body: its name nil in `:order`, build-run's "no body for " with nothing
     after it (arbace/rust/front/build_run.ae's `body-form`). The extern block's function is no mono item (rustc's
     should_codegen_locally is false for a foreign item, collector.rs:1075-1080), as mono's walk of the bodies already drops
     it; its pointer in a static's value is CTFE's function allocation by its link symbol (`fn-ptr-symbol`), which codegen's
     `:fn` allocation declares when the module lacks it. Fixture c2r-tu-fnptr.c (the review's q3: `110 5 5 5`, `112 102`),
     refused at 828's first commit; the review's r8m, r8a and r8b at rust-front's base too.
   - **H2, a crate static with no value.** With every local static in mono's `:static-defs`, build-run found one whose value
     the CTFE could not give and codegen declared it `external global [0 x i8]`: a read of address 0, where the base refused
     by name ("no static a::D in the record"; the review's r5b, `&dyn T` statics, and r9). Now a static of the crate (its
     allocation's `:crate-static`, its path) that no body's allocation defines by the module's end is refused, "no value for
     static a::D" (codegen's `static-refusal`, emit-mono's), never declared as another unit's: rustc's CTFE evaluates every
     static and never declares one of its own crate. Options: (a) this, at the module's end (a static declared by one body and
     defined by another stays right); (b) build-run throwing in `fix-static` when a static has no bytes and no CTFE value
     (earlier, but a record's run whose body lacks a static's bytes another body defines would be refused wrongly); (c)
     codegen refusing each `:static` allocation of the crate without bytes (the same as (b)). *Recommended and taken: (a).*
     Control `rf-static-novalue` (build-run losing every crate static's value: refused by the front by name; without the
     rule, the run's address-0 fault).
   - **M1 and L5, two definitions of one symbol.** Codegen kept the first definition and dropped a second silently (two
     modules' `#[no_mangle] static G`: both read the first's value; a TU's `int g = 1;` and the harness's `int g = 2;`). Now a
     static's definition meeting another static's definition of its symbol (another `:def`), or a function the module
     defines of that symbol, is refused, "symbol G already defined", as rustc's predefine_static fails define_global
     (rustc_codegen_llvm/src/mono_item.rs:27-45, SymbolAlreadyDefined); the same static met again stays one. Control
     `is-dup-def` (c2r-tu-dupdef.c, the review's q1, as it is: refused by the front; merged, the run would differ). ci's
     side, which links the two units' `g` (after-tag 87), is not this rule's.
   - **M2, D4's control.** c2r-tu-samename.c (the review's q2 and q8: internal objects and string literals whose names the
     harness's share, and a root whose initializer names one of them) runs equal; control `rf-static-name` (the def path
     ignored when a name is known, the review's mutant MC: the run differs).
   - **Main's (b) and (d), one rule for both modes.** With a record, build-run's statics were the record's by their last
     segment and mono's `:statics` by name, the last of a name kept: two modules' statics of one name became one, and a
     `no_mangle` static was `internal`. Now mono's `:static-defs` by def path join the statics in both modes, so a record's run
     finds a static by its path first and gives an exported one external linkage, as the record-less run does. Roots stay the
     record-less run's (item 2's (d), large: proposed for filing).
   - **The link judge** (item 5) finds a `no_mangle` static past other attributes (`#[used]`) and of any visibility
     (`pub(crate)`) (M4), reads `@"NAME"` and `dso_local` as LLVM writes them (L2) and prints its findings with no trailing
     comma (L1); c2r-controls plants its inputs (c2r_link_controls: each of those found or passed).
   - **D1 and D2 depend on each other (L6).** A declaration met after the crate's definition of its symbol would replace it
     (the review's mutant MA) were the roots not defined after the last body: a root defines over the declaration again, so
     codegen's guard against a declaration replacing a definition is untested and redundant today, kept for a module whose
     roots do not come last (item 2's (c)).

### 15.15 K3-S5: the attributes and the unit as its own crate (queue 831)

None of these is ruled: each is taken on its recommended option, for the user to confirm. Before 831 c2r printed no GNU
attribute: c2r-attrs.c's Rust at 828's tip carries no section, no `#[used]` (keep_me and tu_initcall, which no function reads,
were not printed at all), no inline hint, no `-> !` (tu_stop), and nothing for `weak` or `alias` (hook_alias absent).
rust-front's expander refused `global_asm!` ("expand: no macro global_asm"), its codegen gave no section and no function
attribute, and `export_name` kept the mangled symbol (828's review, L4).

1. **The attributes, as c2r prints them** (K3-BRIEF §4, KDS §4.6-§4.7). c2r reads every place the checker keeps a declaration's
   GNU attributes (`:c/attrs`, `:c/decl-attrs`, `:c/after-attrs`, ... as arbace.c.check's attr-items), each name's
   declarations merged (gcc's duplicate_decls): `section("S")` `#[unsafe(link_section = "S")]` on a static or a function;
   `used` on an object `#[used]`, and the object a root as an external one is (gcc keeps it though nothing names it);
   `noinline` `#[inline(never)]`, `always_inline` `#[inline(always)]`, `cold` `#[cold]`; `noreturn` (or C11's `_Noreturn`) on
   a void definition `-> !`, but for one whose end c2r finds reachable, with a return statement, or printed as §15.2's
   dispatch (C: undefined, gcc warns), printed as before without it (831-D6 below); `weak` and `alias`
   through one `global_asm!` item of the unit (item 2). External definitions keep `#[unsafe(no_mangle)]` (K3-S1).
   `export_name` is never printed: c2r prints an external item under its C name, and an asm label (`int x asm("y")`) is not
   in the checker's entries c2r reads (left for filing). A function's `used` (rust has `#[used]` for statics only) is not
   printed.
2. **831-D1, weak and alias through `global_asm!`.** A weak definition is `.weak NAME`, an alias's declaration `.globl A` and
   `.set A, T`, all in one `core::arch::global_asm!(...)` at the unit's end, each NAME and T a symbol the unit defines under
   its C name (no_mangle); one of internal linkage (a mangled symbol) is not yet, the program's `(attributes)` cause. A hosted
   program (one unit) prints no `.weak` (its weak definition is its symbol's only one) and no alias that none of its
   functions calls. Options: (a) this; (b) `#[linkage = "weak"]` (unstable, feature `linkage`; the kernel's Rust does not use
   it); (c) an alias as a Rust function calling its target (another address and another symbol: code comparing the two
   addresses, or a table of them, sees two). *Recommended and taken: (a)*, KDS §4.7's. **Changed by 831's fix round (H1),
   item 11:** `.weak NAME` before a no_mangle definition of NAME is an error in rustc's LLVM, so a weak function is now
   defined under `__c2r_weak_NAME` and NAME is `.weak NAME` with `.set NAME, __c2r_weak_NAME`.
3. **831-D2, the attributes judge.** One run cannot see a section or a binding, so a judge reads what the link would: c2r
   writes each attribute's fact from the C alone (pN/attrs.tsv: section, used, weak, alias, fnattr, noreturn, and since
   the fix round (item 11) bind and fnattrs, for unattributed items too; what the
   printing did not matter, so a fault dropping one is seen), and bin/lib/core/c2r's `c2r_attrs_bad` checks them after a run
   that passes or is classed: the object's facts in a skeleton of rust-front's module (`c2r_attrs_skeleton`: each definition
   a label of one byte in its section, `.globl` or `.weak` by its linkage, an alias `.set`, the module's `module asm` lines
   as they are), assembled by Arbace's assembler (`bin/repr-asm object`) and read back by arbace.asm.elf (`object-dump`):
   a symbol's section, its binding (STB_WEAK), an alias global at its target's section and value; the function attributes
   on the module's `define` (no object carries them); `-> !` in the printed text. A failure is the row's `run=attrs` (the
   corpus judge's `c2r-front`). No host tool. Options: (a) this; (b) an object of the whole module (Arbace has no LLVM code
   generator to x86 machine code; large); (c) the printed text alone (cannot see codegen: rust-front's faults would pass).
   *Recommended and taken: (a)*; the main host owes the oracle's view (item 10).
4. **831-D3, `global_asm!` in rust-front.** The expander leaves no item for it (rustc's `ItemKind::GlobalAsm`, which the
   MIR does not hold); mono reads the root file's `global_asm!` string templates in order (`:global-asm`; since the fix
   round (M5) as tokens, item 11), build-run passes them (`mir/module-asm`) and codegen writes them
   as `module asm` (rustc_codegen_ssa's codegen_global_asm). ci's lowering (arbace.cpp.lower's `module-asm-symbols`)
   applies the symbol directives an assembler would: `.weak X` X's definition weak, `.globl A` with `.set A, T` an alias of
   the function T (an `llvm/alias`, lowered to C's alias attribute); any other line is refused as before ("module asm").
   Options: (a) this; (b) the template parsed into an item carried through lowering and HIR (rustc's own path; the front's
   HIR records would then hold GlobalAsm items). *Recommended and taken: (a)*, (b) proposed for filing.
5. **831-D4, rust-front's attributes.** `#[unsafe(link_section = "S")]` and `#[unsafe(export_name = "S")]` keep their
   string (mono's local-attrs, `link_section=S`, `export_name=S`, from the literal lowering keeps); a static's and a
   function's section is codegen's `section "S"`; `#[inline(never)]`, `#[inline(always)]` and `#[cold]` codegen's
   `noinline`, `alwaysinline` and `cold` (rustc_codegen_llvm's from_fn_attrs); an `export_name` item's symbol is its name
   (rustc's symbol_name; 828's review L4). Not as rustc: no `noreturn` on a `-> !` definition, `inlinehint` for `#[inline]`
   never emitted (rustc's at opt-level 0 too), and a `#[used]` static stays external as 828-D3 made it (rustc: reachable,
   hidden visibility). Options: (a) this; (b) also the attributes rustc derives (noreturn, inlinehint, nounwind; codegen's
   comparisons with rustc's IR drop attributes today). *Recommended and taken: (a).* Since the fix round: a `#[used]`
   static is in the module's `@llvm.used` (rustc's USED_LINKER, rustc_codegen_llvm's add_used_global; M3), and from edition
   2024 `no_mangle`, `export_name` and `link_section` without `unsafe(...)` are refused as rustc refuses them (L6; rustc's
   rustc_attr_parsing/src/attributes/link_attrs.rs:497-499, `unsafe_since: Some(Edition2024)`): expand's "unsafe attribute
   used without unsafe".
6. **831-D5, the unit as its own crate.** A pair's `pN.tu.rs` (`:tu-forms`, K3-S1's "the TU as the kernel's crate holds
   it") is now a crate, not a module: a library `#![no_std]`, the TU's items at its root with the kernel profile of c2r_rt,
   no panic handler (KDS §6.1: one hand-written demo object holds it for every TU). The judge's crate (the harness's root
   with `mod tu`) selects its handler by the TU shape: when its units name `panic` (the kernel's panic(), defined as the
   harness's stand-in or declared), the handler is the demo's, `panic(b"c2r: a Rust panic\0".as_ptr() as *const _)`; else
   musl's abort as before. Options: (a) this; (b) each TU's crate its own handler (one crate links, two do not: rustc's
   duplicate lang item, and vmlinux would hold several); (c) the handler in the TU crate behind a cfg. *Recommended and
   taken: (a).* The handler judge (since the fix round, after-tag 128, `c2r_handler_bad`): a crate with the demo's handler
   (pN/handler.txt, its argument, which the stand-in writes to its standard error) whose Rust run ends abnormally, by a
   signal's status (128 and above, a timeout) or by a status ci's run does not have, holds that text in its standard error
   (c2r_run_keep keeps it), else `run=handler`: whatever the status, not 134 alone (a handler exiting 1 is caught). The
   handler is chosen only for a function named panic (L1: an object `panic` leaves musl's abort). Its limit (L2): a harness
   that aborts by itself, both runs 134 and no panic, is taken for a handler not reached (no such harness in the sample). Fixture
   c2r-tu-panic.c with its harness's stand-in writing its argument to standard error: ci's run aborts in the TU, the Rust's
   in the stand-in, both alike (c2r-both-fault); 828's handler (musl's abort, what the control tu-panic-abort prints)
   never reaches the stand-in, the run's status the same.
7. **831-D6, a noreturn function that may return.** Options: (a) printed without `-> !` and no fact (the corpus's programs
   whose noreturn function c2r cannot prove diverging stay translated); (b) not yet, the function's cause (stricter, but a
   hosted program's run would no longer judge it); (c) `-> !` with an `unreachable_unchecked()` at the end (C's undefined
   behavior made Rust's). *Recommended and taken: (a).* The same holds for a noreturn function that is not void
   (`__attribute__((noreturn)) int f(void)`; gcc warns): no `-> !` and no fact, a Rust function returning its type (the
   review's L4).
8. **831-D7, a shim naming an external object** (K3-S6, main's note on 828's (e)). A function held in C (an asm statement
   that runs an instruction) was refused when it named any file-scope object ("it names the file-scope object X"). Since
   828 a TU-shaped unit's external object is the Rust's `#[unsafe(no_mangle)] pub static mut`, so the shim declares it
   `extern` (its definition's form, no initializer; shim-text's OBJS) and links it by symbol: one object for the shim's
   asm, the Rust and the harness. An internal object, or any object of a hosted program (its statics mangled), is still
   refused. Options: (a) this; (b) the object passed to the shim's wrapper by address (no symbol needed, internal objects
   too, but the function's C text changed); (c) keep the refusal. *Recommended and taken: (a)*, (b) for internal objects
   later. Fixture c2r-tu-shim-obj.c (refused at 831's first commit, `3.000 7.000 49.000 4.000` now); control
   shim-obj-static (the shim's object a static of its own: the run differs).
9. **Fixtures and controls.** c2r-attrs.c (with c2r-attrs.main.c: `4 40 9 12`, the alias called by its own symbol) and
   c2r-tu-panic.c join c2r-sample's list (and item 8's c2r-tu-shim-obj.c). Controls, each the fixture faulted and caught: attr-section, attr-used,
   attr-noinline, attr-always-inline, attr-cold, attr-weak and attr-noreturn (c2r's, the attributes judge), attr-alias (the
   run: the harness's hook_alias defined nowhere, cirun's "undefined function hook_alias"), rf-section and rf-fn-attrs
   (rust-front's codegen, the attributes judge), rf-module-asm (rust-front's, the run likewise), tu-panic-abort (the handler
   judge).
10. **Owed by the main host (the oracle tier), as commands.** That rustc accepts these programs, links them with their shims and
   runs them as ci does is the step `c2r-rustc`'s since queue 875 (§15.5's judge 6); the facts of the objects below stay by
   hand. From the checkout's root, after GT7, with c2r-sample's work of the
   fixtures (`bin/core-kernel c2r-sample --only L`, L listing c2r-attrs.c, c2r-tu-panic.c, c2r-tu-shim-obj.c and
   c2r-tu-once.c), each fixture's id `N=$(awk -F'\t' -v f=test/core/kernel/c2r-attrs.c '$1 == f {print $2}' $cw/c2r.tsv)`:

   ```
   root=$PWD; . bin/lib/tmpdir.bash; . bin/lib/repr-rust/rustc-pin.bash; rustc_pin_path   # exports ARBACE_RUSTC
   $ARBACE_RUSTC -vV          # expected: release 1.99.1 and its "LLVM version:" line, to be recorded as the pin's LLVM
   cw=$root/.tmp/core-kernel/c2r; o=$root/.tmp/c2r-owed; mkdir -p $o
   F="--edition 2024 -Copt-level=0 -Ccodegen-units=1 -Cpanic=abort"
   # (a) the unit as its own crate (D5), then the judge's crate beside it
   $ARBACE_RUSTC $F --crate-type lib --crate-name tu --emit obj,llvm-ir,link -o $o/libtu.rlib $cw/rs/$N.tu.rs
   readelf -sSW $o/tu.o        # expected: .init.text, .init.data, .initcall6.init; tu_initcall and keep_me present;
                               # hook STB_WEAK at __c2r_weak_hook's value; hook_alias STB_GLOBAL at the same value;
                               # keep_me's and tu_initcall's sections SHF_GNU_RETAIN ("R", #[used]: llvm.used)
   grep -E '^define .*@(slow_add|rare|_R.*quick|init_fn)\(' $o/tu.ll   # expected: noinline, cold, alwaysinline, section
   $ARBACE_RUSTC $F --crate-type bin --extern tu=$o/libtu.rlib --emit obj,llvm-ir -o $o/$N.o $cw/rs/$N.rs
   # (b) H1: 01176e23f's printing (git show 01176e23f's c2r, its pN.rs: `#[unsafe(no_mangle)] pub fn hook` and
   # global_asm!(".weak hook")): expected an error naming "hook changed binding to STB_GLOBAL" (MCELFStreamer.cpp:168-177);
   # this tree's printing (export_name __c2r_weak_hook, `.weak hook`, `.set hook, __c2r_weak_hook`): accepted, (a)'s readelf
   # (c) the shim's object (K3-S6, D7): the C shim compiled and linked with the Rust object, one tu_scale
   gcc -c -O0 -o $o/shim.tu.o $cw/$N/shim.tu.c && readelf -sW $o/shim.tu.o | grep tu_scale   # expected: UND (extern)
   # (d) export_name's ui tests, the rows that may move (rust-front-essential, rsi-check):
   #   tests/ui/attributes/mixed_export_name_and_no_mangle.rs and mixed_export_name_and_no_mangle-2.rs
   ```

   And the review's: `rustc --edition 2024 --crate-type lib -Copt-level=0 -Ccodegen-units=1 --emit obj,llvm-ir pN.tu.rs`,
   then `readelf -sSW pN.tu.o`, for each TU fixture (c2r-tu-once.c's two flags in .data.once, local, each its own).
11. **831's fix round.** The review (ready with fixes, one High) moved no recorded row; each finding has a control that
   fails at 01176e23f and a mutant that is caught (c2r_faults; c2r_attrs_controls and c2r_handler_controls' planted runs).
   - **H1, the weak route.** LLVM's AsmPrinter (llvm-project 23.1.5, llvm/lib/CodeGen/AsmPrinter/AsmPrinter.cpp) emits the
     module asm first (doInitialization, :529, the module's inline asm :612-627), then each function (emitFunctionHeader
     :1016 calls emitLinkage :1041), then the global variables (doFinalization :2912-2914, emitGlobalVariable then
     emitLinkage); emitLinkage gives an external symbol MCSA_Global (:749-750), and MCELFStreamer (llvm/lib/MC/
     MCELFStreamer.cpp:168-177) refuses MCSA_Global on a symbol whose binding is set and not STB_GLOBAL ("NAME changed
     binding to STB_GLOBAL", .local included). So item 2's `.weak hook` before a no_mangle `hook` is refused by rustc's LLVM.
     The skeleton now has LLVM's order (asm, functions, globals, aliases); Arbace's assembler refuses `.globl` of a symbol
     bound weak or local, as MC does (arbace/asm/obj.ae; test/asm/obj-err/weak-globl.s and local-globl.s, their
     diagnostics hand-derived); a weak function is defined under `__c2r_weak_NAME` (`#[unsafe(export_name = ...)]`) and
     NAME is `.weak NAME` with `.set NAME, __c2r_weak_NAME`; an alias of a weak function `.set`s to its definition, as gcc's
     alias of a weak function binds to that definition. A call inside the unit names the Rust function, so it binds to the
     unit's own definition even when another unit's strong one overrides NAME (gcc calls through the symbol); routing those
     calls through NAME is proposed. A weak object is not yet (ci's lowering takes an alias of a function alone). Control
     attr-weak-nomangle (01176e23f's printing: the skeleton not assembled). ci's lowering (module-asm-symbols) follows ELF's
     rules (L3): `.globl` after `.weak` refused, `.globl` or `.weak` of an internal definition not yet, `.set` of a symbol
     neither `.globl` nor `.weak` (a local symbol) not yet, `.weak A` with `.set A, T` a weak alias.
   - **M1, after-tag 127: a symbol by its path.** A fact `~P` is the Rust item whose v0 symbol's path (c2r_v0_path: the
     crate's name and each nested identifier) is the program's crate's `N::P`; exactly one row, else "ambiguous" or "no
     symbol". Fixtures c2r-attrs-sfx.c, c2r-attrs-sfx2.c, c2r-tu-attrs-sfx.c (the review's hb.c, hb2.c, tb2.c); control
     attr-section-count (count's section dropped beside xyzw5count's); planted: count beside xyzw5count and a5count,
     tu::count beside tu::zz2tu5count, two symbols of one path.
   - **After-tag 128: the judges after the run** (`c2r_post_judges`): the link, handler and attributes judges each run
     whatever the run's verdict and the others'; a run that passes takes the first failing judge's word, any other keeps
     its own, and the detail names every finding. The handler judge as item 6 says. Planted: a handler exiting 1 (caught,
     though the run differs), a run failing the link and the handler judges (both named), a harness's own abort (passes).
   - **M2: a block-scope static's attributes** are printed on its module static as a file-scope object's (section, `used`),
     with facts. Fixture c2r-tu-once.c (a do-once flag in .data.once at two call sites; the shape's source linux-7.3.8,
     include/linux/once_lite.h, written fresh); control attr-section-bs.
   - **M3: facts for every item of an attributed unit**, compared as equality: each printed function's section (`-` a
     default) and inline hints (`fnattrs`, a set), each printed object's section and `used` (yes or no: @llvm.used), each
     external definition's binding (`bind global`, or `weak`). A unit with no judged attribute writes no facts (its
     skeleton not assembled: the sample's time). Controls attr-section-leak (C3), rf-noinline-all (C2), attr-used-keep
     (U1), rf-used; planted: an alias's target by value (J1), its own target refused (W1, and control attr-alias-self), an
     external definition global (J2), the noreturn function's own `-> !` (N1). `-> !` stays judged from the printed text:
     rust-front's module carries no `noreturn` attribute (rustc's does); judging it from the module is proposed with it.
   - **M4: an alias of an object** is not yet, by name ("the alias A of the object T, not yet"; c2r-tu-alias-obj.c), never
     left undefined.
   - **M5: global_asm! read as tokens** (mono's rs-tokens and global-asm-lines): comments dropped, strings cooked or raw,
     the forms `()`, `[]`, `{}`; refused by name: a call inside macro_rules!, a call under an attribute (#[cfg] not
     evaluated), an operand (`sym`, `const`), options(..), a placeholder. HIR's GlobalAsm stays after-tag 129 (b). The
     review's probes are test/core/k2/probes/m5_*.rs and l6_*.rs, outside run.bash's default glob, run as
     `K2_STD=1 test/core/k2/probes/run.bash test/core/k2/probes/m5_*.rs test/core/k2/probes/l6_*.rs`: g1, g2 and g10 (a
     comment, a string) run with no module asm, g6 to g9 (braces, a tab, a raw string, a module) with `.weak target`, g3, g4
     and g5 stop at the front with "mono: global_asm!: ..." by name, l6's two with "expand: unsafe attribute used without
     unsafe" (the front's "the pipeline failed" line, not run.bash's `refused (` form: no `// expect:` line, proposed).
   - **M6: a shim's object with an attribute the Rust static does not carry** (`aligned`): the shim refused by name
     (c2r-tu-shim-aligned.c). Carrying the alignment (`#[repr(align)]` on a wrapper) is proposed.
   - **L1, L4, L5, L6** as items 6, 7, the gate's MEASURED line and item 5 say.

### 15.16 Round 15's decisions (queue 864, part 2)

Each built on its recommended option and **ruled by the user, 2026-12-21: 864-D1 to D6 as built** (864-D6: (h), left
refused, the proposal (f) not built; 864-D5 with the change of item 5). The base is
fe9457190 (864 part 1's merge 3f7ec28fd, then 875 and 883). Its census (c2r-sample's default list, te10 and the mirror, each
program's verdict and class before any change) is the round's order: te10 150 of 154 equal to ci (left 20020412-1 `c2r-vla`, a
VLA member, bitfld-5 not yet, an N-bit field's arithmetic, frame-address and va-arg-pack-1 `c2r-frame`), the mirror's
refusals pr51447 `c2r-unraised`, pr64242 and pr84521 `c2r-setjmp`, none of this round's list; c2r-sample's three programs
not yet translated (864-D5) and its fixtures refused `c2r-va`, `c2r-vla` and `c2r-wide` are this round's. So the order is
the task's, and each construct has its fixture, refused at the base and equal to ci at the tip.

1. **864-D1, va_arg of a type the default promotions make undefined** (`char`, `signed char`, `unsigned char`, `short`,
   `unsigned short`, `_Bool`, `float`: C17 7.16.1.1p2; gcc's build of one traps where it is reached, gimplify.cc's
   gimplify_va_arg_expr). ci reads a place of the type at the next 8-byte slot (build.ae's va-arg), the slot's low bytes.
   (a) c2r reads as ci: `ap.next_arg::<i32>() as T` (the promoted int's narrowed value), a float
   `f32::from_bits(ap.next_arg::<f64>().to_bits() as u32)` (the low 32 bits of the promoted double); (b) gcc's trap (`panic!`
   where reached): every such run differs from ci's; (c) left refused (818-D4's "until a program asks": none of te10, the
   mirror or c2r-sample holds one). *Recommended and taken: (a)*, the run judged against ci's; gcc's run of the fixture
   traps (the oracle tier shows it). Fixture test/core/kernel/c2r-va-narrow.c (refused c2r-va at fe9457190); control
   `va-narrow` (a float read as the double's value rounded, not its bits).
2. **864-D2, va_start and va_copy through a `va_list *`** (818-D5 refused them: an assignment through the pointer drops the
   VaList there, which may hold none). (a) In a variadic definition the pointee is written with no drop, `p.write(v)` (C's
   va_start and va_copy end no list), and each va_list local whose address the function takes is declared holding
   `c2r_va.clone()`, so rustc's borrowck sees every such pointee initialized (818's L2, E0381, cured there too); outside a
   variadic definition (no c2r_va to declare the pointee with) the store is refused c2r-va by name, as is one used as a
   value; (b) `*p = v` with the declaration's clone (a drop of a VaList the pointee holds: right only when it holds one);
   (c) `MaybeUninit<VaList>` locals, every use `assume_init_mut` (every va_list local printed heavier). *Recommended and
   taken: (a).* The declaration's clone is leaked when written over: VaList's drop is va_end, nothing on x86-64's and
   aarch64's ABIs. A va_list local of a variadic definition whose address is taken prints `= c2r_va.clone()` now
   (c2r-va-pointer.c's `ap` among them: its print moved, its run ci's). Fixture c2r-va-ptr-start.c (a list restarted
   through the pointer after its arguments were read, copied twice through one); control `va-ptr-store` (the write
   dropped); c2r-va-refusals.c keeps a va_copy into `*q` outside a variadic definition.
3. **864-D3, a long double to `__int128` or `unsigned __int128`.** ci's builder converts it by w2w, crt's Conv of q80 to
   s128 or u128 (go/arbace/crt/wide.ae): qtrunc (toward zero), then saturated to the type's range, an infinity or a NaN its
   sign's end (x87's default NaN is negative: the minimum), where a conversion to 64 bits or less keeps W2I's low bits.
   (a) c2r_rt's `f80_to_u128(x, signed)`, crt's rule; (b) the low 128 bits (W2I's rule widened): differs from ci out of
   range. *Recommended and taken: (a).* C leaves an out-of-range conversion undefined; gcc (libgcc's __fixxfti) agrees with
   both in range only. A constant operand takes the checker's fold (818-D3), as before. Fixture c2r-ldouble-int128.c (every
   value at run time: 2^64, 2^126, 2^127, the largest below 2^128, 2^128, 1e40, the infinities, the default NaN, a
   subnormal, -0, negative values to the unsigned type); control `f80-i128-wrap` (the low bits, not saturated).
   *gcc 15.2's run of the fixture* (main, 2026-12-21, the queue's data/864p2/answers-amd64.txt; -O0 and -O2 the same): every
   in-range half equal to crt's, and out of range libgcc's values are neither crt's saturation nor the low bits, the signed
   and the unsigned conversion giving the same 128 bits:

   | value | crt (ci, c2r) signed | crt unsigned | libgcc (gcc), both |
   |---|---|---|---|
   | 2^127 | 7fff...f | 8000...0 | 8000...0 |
   | the largest below 2^128 | 7fff...f | ffffffffffffffff0000000000000000 | ffffffffffffffff0000000000000000 |
   | 2^128, 1e40 (huge), -1e40, inf, -inf | 7fff...f or 8000...0 by the sign | ffff...f or 0 by the sign | 0 in both halves |
   | the default NaN | 8000...0 | 0 | 80000000000000008000000000000000 |

   D3 stands (the run judged against ci's, crt's rule; the values are C's undefined ones), the difference recorded here for
   the user: following libgcc instead would be (c), crt's Conv changed for ci and c2r_rt's beside it.
4. **864-D4, a division of complex integers.** ci's builder's icarith: gcc's wide method (tree-complex.cc's
   expand_complex_div_wide) with integer division, every intermediate in 64 bits wrapped to the part type: |c| < |d|
   (since queue 886 ABS_EXPR in the part type, compared in its signedness) ratio = c/d, div = c*ratio + d,
   re = (a*ratio + b)/div, im = (b*ratio - a)/div, else ratio = d/c, div = d*ratio + c, re = (b*ratio + a)/div,
   im = (b - a*ratio)/div. (a) Printed the same (cplx-idiv): the parts bound once in
   i64 (u64 for an unsigned part), the branch's values `if lt {..} else {..}` (only the taken branch divides), the
   divisions c2r_rt's sdiv_i64 or udiv_u64 (SIGFPE as ci's), the real part first; (b) the floating parts' formula
   ((ac + bd) + (bc - ad)i)/(cc + dd) in integers: neither ci's nor gcc's. *Recommended and taken: (a).* Fixture
   c2r-complex-idiv.c (both branches, a ratio of 1 and -1, a zero part, unsigned and narrow parts, compound assignments);
   control `cplx-idiv` (the branches swapped).
   *gcc 15.2's run of the fixture* (data/864p2, -O0 and -O2 the same) wraps every step to the part type, and ten of its
   twelve lines were ci's; two were not, `uchar` (250+13i)/(3+200i) (gcc 0 0, ci 0 255) and `short`
   (-30000+29999i)/(7-7i) (gcc 395 0, ci -4285 0): **queue 886** found the cause in the operation's type, not in the wraps.
   icarith wrapped each step to the part type of the type it was given, and ci's checker gave `_Complex int`: its usual
   arithmetic conversions promoted the parts (6.3.1.8's integer promotions), where gcc's c_common_type forms the type from
   the parts unpromoted (default_conversion promotes integer types only, a complex one not: `_Complex unsigned char /
   _Complex unsigned char` is `_Complex unsigned char`, so im = (13*0 - 250) is 6 in unsigned char, and 6/200 is 0; in int
   it was -250/200, -1, stored as 255). Cured at that level, `chk/usual` (arbace/c/check.ae's complex-int-part), which ci's
   builder, cstruct and so c2r all take: of two complex operands' narrow parts (char, short) the wider, of one width the
   unsigned one; a real operand still promoted (`_Complex unsigned char + 6` is `_Complex int`, as gcc's); any part of
   int's rank or more as before. **886-D1** (ruled by the user, 2026-12-21 (decision 98): (a)): (a) this, the operation's type gcc's (its value, sizeof,
   _Generic and a sum, difference or product used unnarrowed all gcc's: `__real__ (u + w)` of unsigned char parts 250 and 10
   is 4, it was 260); (b) a local change in icarith alone, the parts' arithmetic in the narrow type and the result widened to
   the checker's `_Complex int` (the values gcc's, the type and sizeof still not, c2r's cplx-idiv likewise); (c) `cv`'s
   meaning changed everywhere: not the cause (`cv` to a narrow type does wrap, ci.Norm). *Recommended and taken: (a)*: the
   wraps were right; the type was not, and (b) would leave the checker and the builder disagreeing about one expression.
   Also queue 886, **886-D2** (ruled by the user, 2026-12-21 (decision 98): (a)): gcc's |c| < |d| is ABS_EXPR in the part type, whose minimum is its own
   absolute value (negative), compared in the part type's signedness; ci and c2r took i64's magnitude compared unsigned, so a
   divisor part at the minimum (INT_MIN, SHRT_MIN, LLONG_MIN) took the other branch: (7+5i)/(INT_MIN+3i) gave 0 0, gcc's
   rule -238609291 238609293. (a) ABS_EXPR's wrap and the signed comparison, as gcc -O0 computes them (taken); (b) left.
   The rows are the fixture's `min` lines, sent to main for gcc (.tmp/for-main/886/), gcc's -O2 to confirm (ABS_EXPR's
   overflow is undefined inside gcc's lowering). Fixtures: c2r-complex-idiv.c's uchar and short lines now gcc's, with
   schar, ushort and the min lines; test/c/judge/complex-int-wrap-run.c (`bin/ci judge-test`'s complex-int-wrap-run, ci
   alone: 31 checks of + - * /, negation, conjugation, sizeof, _Generic, mixed parts, a real operand, the min divisors).
   Controls `cplx-idiv-wrap` (no step wrapped) and `cplx-idiv-abs` (the magnitudes as before 886), each refused by the run
   judge.
5. **864-D5, the programs not yet translated at the base** (three, the task's item): each refused in a named class, its
   reason pinned by a `c2r-expect:` line. c2r-nested-var-name.c's `tick` and c2r-nested-libc-name.c's `abs`: a nested
   function named as another nested function or a file-scope name, a library function's among them, is `c2r-nested` by
   name (not yet before): two Rust items of one name (rustc's E0428), and for a library function's name GNU C's scope calls
   the nested one where ci's builder calls the library's (768b's n18), so no print is both ci's and C's.
   **Ruled by the user (2026-12-21), after the non-author review's finding 3: "keep them 'not yet'".** `c2r-nested` means a
   shape that cannot be translated: the library-name case alone (a declared function's or a builtin's name, c2r-nested-libc-
   name.c's `abs`). A nested function whose name is only another's (defined twice in different owners, c2r-nested-twice.c; a
   file-scope object's, c2r-nested-var-name.c's `tick`; hidden by its owner's local, c2r-nested-hidden.c) fails only Rust's
   one item a name (rustc's E0428, E0618) and goes back to `not yet` (`:kind :rung`, work owed) until c2r renames it
   (`ndup` in arbace/kernel/c2r.ae, :lib or :name; queue 887's fix round). Each pinned by `c2r-expect: F not-yet ...`
   (c2r_expect's class `not-yet`, the function's rung's "not yet"); with every clash classed as 864 did, the three not-yet
   lines fail and the library one holds (887's fix round, a hand mutant, 06:39:56-06:40:03 UTC). c2r-tu-alias-obj.c:
   an object's symbol made in module asm (an alias of an object; a weak object likewise) is the new class `c2r-symbol`
   (test/core/c2r-divergences.edn), last in refusal-order: ci's lowering of module asm (module-asm-symbols, §15.15)
   takes a `.set` for a function alone, so a print would leave the harness's write undefined. Options: (a) this; (b) the
   nested function renamed (`tick` translated, ci's answer; `abs` would print C's answer against ci's, owed to ci's
   builder), and an object's alias printed with ci's module-asm-symbols extended to objects (a change of ci's, outside
   c2r). *Recommended and taken: (a)*; (b) proposed for a later round.
6. **864-D6, D1's option (f): a long double or complex value through a C function's `...`** (printf's `%Lf`, `%La`).
   **Not built** (the user ruled (h), below). What it would be: each call of a C variadic function whose `...` holds a long
   double or complex value made a call of a per-unit C shim (K3-S6's machinery, rung C), the shim's parameters the call's
   fixed ones and, for each such value, a pointer to its bytes (`*const u128`, `*const CplxLd`, ...), the shim copying them
   into a `long double` (x87's 10 bytes of the u128, memcpy: exact) and calling the function, e.g.
   `int c2r_shim_3(const char *f, const unsigned char *x) { long double v; memcpy(&v, x, 10); return printf(f, v); }`.
   Its cost: a shim a call site's signature (the census's programs: test/core/kernel/cgo-ops-builtins.c, 19 calls with `%La`
   in five functions and main, and mir/lacc/long-double-load.c, 6 with `%Lf` in three functions; none in te10, the mirror or
   torture-execute's `%L` calls), each linked beside the Rust as K3-S6's are (ci builds them at check time, the oracle tier's
   gcc beside rustc), so the C share of those programs grows by a function per call site's signature (crops-score's
   independence counts it), and the Rust of those programs is no longer Rust alone; a complex value needs the same per part
   type. Alternatives: (g) musl's fmt_fp for long double ported into c2r_rt over the f80 bits (printf's `%L` conversions in
   Rust: no C, but a port of some 300 lines covering printf alone, every other C function's `...` still refused); (h) left
   refused, the two sample programs refused c2r-wide by name. *Recommended: (f)* when those programs are wanted translated,
   since it carries any C variadic function and its exactness is the shim's memcpy; until then (h), as built. **Ruled by the
   user, 2026-12-21: (h) as built.**
7. **Two type errors the base's mirror showed** (not decisions: bugs of c2r's print that rust-front's types judge, queue 875,
   finds since; ieee/inf-2, loop-2f and loop-2g were equal at 818 and are `c2r-types` at fe9457190, the mirror 93 of 100):
   `__builtin_inf ()` and `__builtin_huge_val ()` printed as f32 (any builtin's name ending in f taken for float's), E0308
   beside an f64; and a negative integer constant converted to a pointer printed bare, `-1 as usize`, which the cast types as
   a usize literal, E0600. Cured: only `__builtin_nanf`, `__builtin_inff` and `__builtin_huge_valf` are float, and such a
   constant carries its type's suffix (`-1i32 as usize`). Fixtures c2r-builtin-inf.c and c2r-int-ptr-neg.c (`c2r-types` at
   fe9457190), controls `inf-f32` and `ptr-neg-lit`, each refused by the types judge.
8. **Left for round 16**, each refusal naming its construct:
   - *c2r-vla:* a VLA parameter or a pointer to a VLA (pr22061-1, -3, -4: the stride a length evaluated at the function's
     entry; cstruct's place.param keeps the length only in the declarator's tag, so cstruct must raise it as place.local's
     regions first, a change of its own commit whose judges are cstruct's (the lowered node programs byte for byte), cgo's
     (cgo-sample's packages byte for byte) and c2r's (every print), not made this round); a typedef's VLA (its length
     evaluated at the typedef: type.typedef's region, cstruct's likewise); a VLA member of a structure (20020412-1).
   - *c2r-va:* a va_list in a structure, a static or the heap (stdarg-1, va-arg-13, -14, -21, va-arg-trap-1): 818-D4's (a),
     the VaList's bytes kept in the object, needs VaList's layout pinned.
   - *c2r-wide:* `_Float128`. ci's checker types it and ci runs it (crt's q128, binary128), so what is missing is c2r_rt's:
     a binary128 port of qAddSub, qMul and qDiv (a 113-bit significand, a 226-bit product), not built: no program of te10,
     the mirror or c2r-sample holds one but the refusal fixture.
   - 864-D6's shim, as the user rules.
   - *not yet:* te10's bitfld-5, the one program of the census not yet translated outside c2r-sample (not among the task's
     three): `s.b - 8` of a 40-bit `unsigned long long` field is gcc's N-bit arithmetic (it wraps at 40 bits; ci's builder
     types the operand `_BitInt(40)`, build.ae's promoted), which c2r reads under CR4b's rule (cgo's nbit-uses!) and leaves
     not yet. Printing it needs each N-bit operation's result masked to its width; a round's item of its own.

### 15.17 The K2 line's small items (queue 887; 887-D1 and D2 ruled by the user, 2026-12-21 (decision 98), each with the narrowing of 887's fix round)

1. **The attributes judge's message and the work path** (after-tag 297; not a decision). c2r_attrs_bad cut the assembler's
   first line at 160 characters, and that line names the skeleton `$d/skel.s` by its absolute path: under a work directory of
   about 60 characters the words the attrs-order control expects ("hook changed binding to STB_GLOBAL") were cut away, and the
   control failed though the refusal was right. The path is dropped before the cut, which also keeps work paths out of the
   rows; the order control is judged under a directory of 100 characters whatever c2r-controls' own, so it always holds the
   long path (the cut without the strip fails it).
2. **887-D1, the run judge and a fault's line** (after-tag 292; 883's finding A). Judge 4 compared ci's fault line ("cirun:
   fault: call of a non-function at 0x0 in ...", the runner's diagnostic on standard error) with the Rust's, and the Rust's
   `null_call`, `sdiv`, `srem`, `udiv` and `urem` end by `raise`, which crt ends as an exit of 128 + N with no line: a null call
   or a division by zero of the same status and output was `differs` (c2r-abort-null.c 139/139 and c2r-abort-sdiv.c 136/136 at
   883's base). **Built: (a), ruled by the user, 2026-12-21 (decision 98), with the narrowing below (ci's side alone)**: the comparison `c2r_same` (bin/lib/core/c2r): cgo_same's, or the same status of a signal's
   (129 and above), the same standard output (its SHA-256 and size) and a runner's fault line (`cirun: fault: ...`,
   `ciaot: fault: ...`) on ci's side alone; such a run is `both-fault` (the user's rule of 2026-12-16: never a pass, never
   failing), its row's evidence naming ci's line and that one side's line alone was left out. **Only the Rust's side may lack
   the line** (887's fix round, the non-author review's finding 2): the other direction has no cause, since the Rust's
   `raise` is libc's as the C's is, so a Rust with a fault line where ci's C raised the signal itself faulted where it should
   not (c2r-fault-raise.c under C2R_FAULT static-write: the static's store dropped, the Rust's load of it faults; 887's first
   rule took the pair as the same, both-fault, where cgo_same said differs). Two fault lines are still
   compared (the Rust's own faults, a null load in its code, are cirun's as ci's are), and any other line (`cirun: internal`,
   a Go runtime's fatal error or panic) is never left out. (b) Leave every fault line out once the status is a signal's: it
   would also pass two faults of the same signal at different places that both print a line, which today's rule still
   tells apart. (c) Make c2r_rt's stops print ci's words: they would have to name ci's place and trace, which the Rust does
   not know.
   **What the rule cannot see:** a Rust that raises the signal at another place than ci's fault, after the same output (a
   `null_call` where ci faulted on a load, a `sdiv` before or after ci's): its row is both-fault, not differs. What still
   sees it: nothing compares the place. The standard output before the fault is compared byte for byte; the row is never a
   pass, and ci's line stays in its evidence; the oracle tier's c2r-rustc compares rustc's runs by status and output alone
   (it never read the fault line). Fixtures: test/core/kernel/c2r-fault-null.c and c2r-fault-sdiv.c (no `abort` defined),
   each `differs` at 2add1a163 and both-fault since (each pinned `c2r-run: both-fault`), and c2r-fault-raise.c (the C raises
   SIGSEGV itself: both-fault, pinned); control `null-call-sig` (c2r_rt's null_call raising SIGFPE: 136 against ci's 139,
   refused by the run judge) and `static-write@raise` (static-write in c2r-fault-raise.c: the Rust's line alone, refused by
   the run judge); the planted pairs of `c2r_faultline_controls` (ci's line left out at 139 and 136; the Rust's line alone,
   another signal's status, another output, two lines of other words, a panic's line, a status that is no signal's, each
   still differing).
3. **887-D2, raise, malloc and free defined by the program** (after-tag 294; 883's finding C). It extends 883's reserved rule
   (§15.3, (b) of 875's review, ruled by the user, 2026-12-21 (decision 98)).
   **The census first** (queue 883's census.py extended to the four names, .tmp/887/census.py on the VM): the 15 run corpora
   of `c2r_all` (ccorpus2 v1.6.0's trees, gcc 15.2's gcc.dg and c-c++-common whole, test/c/run) and test/core/kernel, then the
   whole of ccorpus2 v1.6.0's assets and the checkout's test/. No program of any run corpus defines `raise`, `malloc` or
   `free` with external linkage, as a function or an object. gcc 15.2's gcc.dg holds five definitions, none in any corpus of
   test/c/corpora.edn: `malloc` in Winfinite-recursion.c and Winfinite-recursion-2.c (dg-do compile), in
   tree-prof/indir-call-prof-malloc.c and tree-prof/pr97461.c (profile tests), `free` in tree-prof/pr97461.c and
   torture/pr59330.c (dg-do run). The "object" rows the scan prints are `__attribute__((malloc))` and
   `__attribute__((malloc (free)))` uses, no object of the name. **Built: (a)** refuse them by name (`reserved-lib` in
   arbace/kernel/c2r.ae, class `c2r-reserved`, C2R_FAULT `lib-reserved`), **in the TU shape, where the definition is printed
   under its C symbol** (ruled by the user, 2026-12-21 (decision 98), with this narrowing; 887 had built it in every shape): the non-author review's finding 1 showed that in the hosted shape nothing reaches the program's definitions
   but its own calls (c2r-hosted-malloc.c and c2r-hosted-raise.c translate and run equal to ci; at e0f4434bd both were refused
   c2r-reserved). (b) Reach libc's own: musl exports `raise`,
   `malloc` and `free` under no other name (`__libc_malloc` is internal to musl's build, not in its ABI), so c2r_rt would need
   a syscall-level raise (tkill of SIGSEGV with the handler reset, as musl's abort does for SIGABRT) and an allocator of its
   own, and the C would still give the program's definition every other call (musl's own `free` in fclose). (c) Print a
   program's external `raise`, `malloc` and `free` under a Rust symbol in the TU shape: the harness, C, would then not reach
   them, as C's link does.
4. **++ and -- of a complex value** (887's fix round, the non-author review's finding 4; not a decision: a crash, earlier than
   these queues). update-place* took ++ and -- of any non-pointer, non-vector place as a scalar's, and a complex place has no
   `:c.op-type` there, so `(int-info rt)` of its struct type was nil and the raiser threw (not raised, class c2r-raise).
   Printed now as ci's builder's incdec computes it: the value plus a complex delta (1 or -1, and 0i) at its own type, each
   part wrapping (cplx-bin), which is gcc's build_unary_op (the real part's ++ or --, the imaginary part kept) but for an
   imaginary -0.0, which ci's sum makes +0.0 (c2r follows ci, the judge). Fixture c2r-complex-incdec.c (the review's r6 and
   r7 and more: unsigned char and signed char wrapping, int's prefix and postfix and their values, unsigned long long through a
   pointer, double), pinned `c2r-run: equal`: not raised at e0f4434bd (06:35:30-06:36:36 UTC); control `cplx-incdec` (the
   delta on the imaginary part, refused by the run judge). A postfix's value: ci's builder gave a complex postfix's value
   as the new one (arbace/c/build.ae's incdec saved the place's address, a complex value's node kind :m, and read it after
   the store), C and gcc the old, as the Rust has it; the fixture's `a = i++` and `c = i--` ran `differs` (ci "int 1 2 2 1
   1" and "int 1 0 0 1", the Rust C's "int 0 2 2 1 1" and "int 2 0 0 1"; 887's fix round's proof at 6bb867610, 06:41:35-
   07:06:38 UTC), so 4cd1f442a left them out. ci copies the old value since item 310 (887's third round; doc/c/SPEC.md
   §11, test/c/judge/complex-postfix-run.c), and the fixture holds them again, its eight lines gcc 15.2's at -O0 and -O2
   (the main host, 2026-12-21).

### 15.18 K3-S6's harder shims (queue 865)

865-D1 to D5 are each built on its recommended option and **ruled by the user, 2026-12-21: as built** ("Confirm as built");
865-D6 and D7 (865's fix round, items 11 and 12), 865-D8 (item 340, item 13), 865-D9 (item 350, item 14), 865-D10
(item 354, item 15) and 865-D11 (item 355, item 16; items 356 and 361 too) are not ruled. Before 865 a function
holding an asm statement that runs an instruction went to the C shim whole (§15.12's S6) or stayed refused `c2r-asm` when
the shim could not hold it: it calls one of the unit's functions the shim does not hold, main holds it, its address is
taken, it is variadic, it takes an aggregate by value, it names a function by address or a file-scope object other than
a TU's external one (831-D7).
The kernel's own asm functions are of that kind (`start_kernel`, `vprintk_emit`, `console_trylock_spinning`, `strlcat`:
K3-BRIEF §3, each calling many of the unit's functions), and ci ran no `asm goto` (refused by design, "inline assembly").

1. **865-D1, an asm statement outlined.** A function the shim cannot hold whole keeps its Rust; each of its own asm
   statements that runs an instruction (a nested function's are its own) is outlined into the program's C shim (`shim.c`,
   a TU's `shim.tu.c`) as a function of its own, `void c2r_stmt_U_F_K(T0 *c2r_p0, ...)` (U the unit's 8 hex digits, as the
   wrappers'; F the function's C name; K the statement's index among its own, in order), its body the statement as written
   with each operand `*c2r_pI`; the Rust calls it in an unsafe block with each operand's address, `&raw mut x`, declared in
   its extern block (arbace/kernel/c2r.ae's outline-stmt; translate-program's :outline and :outlined; shim-text). The
   Rust keeps every object: a local or a parameter (`mut`), a block-scope static, a file-scope object (made `static mut`,
   `&raw mut` of a `static` being rustc's E0596, which rust-front does not refuse: its gap, for its own queue). ci's lowering of the statement (its `do`, arbace.c.build's lower-asm) is
   ci's meaning of the asm and is not printed: the shim runs the asm. The function's rung is then its own (S, V, U, D), the
   asm no longer its cause. Options: (a) outline only where the shim cannot hold the function whole; (b) outline every asm
   statement, the whole-function shim retired (more Rust, but K3-D3 (a), as ruled, holds the shimmed functions in C); (c)
   keep the refusals. *Recommended and taken: (a).* **Ruled by the user, 2026-12-21: as built.**
2. **865-D2, the operands by address, each a name.** An operand is outlined when its expression is a name of an object:
   one declaration of the name in the function before the statement (c2r reads the name, not the checker's resolution, which
   cstruct does not keep for an asm's operands: two declarations of the name in the function, or a local's and a file-scope
   object's, are not yet), its type the one its declaration writes (the shim's parameter `T *`; one declared by typeof, the
   kernel's percpu locals' `typeof(var) pfo_val__`, is not yet: the shim may not declare what it names; c2r-asm-refusals.c's
   typed, pinned). An expression (`v * g`,
   `p->counter`, `*addr`) is not outlined: the function stays refused `c2r-asm`, its reason naming both (`asm, no C shim: ...;
   not outlined: the asm operand (* v g) not a name`). Options: (a) this; (b) an lvalue expression's address and an input's
   value computed by the Rust (cstruct holds an asm statement as data, its operands unraised: they would need raising first);
   (c) every operand by value and every output copied back (two copies; an `"m"` operand's address would differ from the
   object's). *Recommended and taken: (a)*, (b) for later, when the kernel scan shows which expressions matter. **Ruled by
   the user, 2026-12-21: as built.**
3. **865-D3, asm goto: the label taken returned.** An outlined asm goto's function returns `int`: 0 when the statement falls
   through, I when it jumps to its I-th label (its body the statement, `return 0;`, then each label with `return I;`); the
   Rust binds the value and branches, `if g == 1 { goto L1 } else if g == 2 { goto L2 }`, each goto resolved by goto's tiers
   (§15.2: a labelled block it breaks out of, a loop it continues). A label that is not the function's own (GNU C's
   nested function naming its enclosing function's `__label__`: a frame left, as c2r-nested's nonlocal goto) is refused by
   name (`not outlined: the asm goto's label L not the function's own (it escapes the function)`; fixture
   c2r-asm-goto-escape.c, pinned). Options: (a) this; (b) the shim jumping by longjmp to a jmp_buf the Rust set (no
   setjmp in Rust); (c) refuse every asm goto. *Recommended and taken: (a).* **Ruled by the user, 2026-12-21: as built.**
4. **865-D4, ci runs an asm goto that only jumps.** arbace.c.build's lower-asm (asm-goto-lowered) now lowers an asm goto
   of an empty template (no instruction: it falls through; the kernel's arch_static_branch before its patching) or of one
   x86 `jmp` to one of its labels (`jmp %l[NAME]`, or `jmp %lN` with N counting the operands then the labels: gcc's
   numbering; arch_static_branch_jump) into `(do (c/asm ...) (goto :L))`, the asm marked :ci/lowered as the empty template's
   barrier is; no output, each input a name, a constant or operators of no effect over them. Any other template stays the
   refusal it was ("inline assembly", by design). No run corpus of ci's holds an asm goto (torture-compile's asmgoto-*.c are
   read and printed only), so no recorded row of ci's is expected to move: the C crop's checks are owed by main at the merged
   head. Options: (a) this; (b) no change to ci, asm goto judged only in the oracle tier (rustc and gcc, by hand); (c) a
   general x86 interpreter of templates (ci's SPEC §14 refuses it by design). *Recommended and taken: (a)*: the outlined
   statement's protocol is then judged at check time. **Ruled by the user, 2026-12-21: as built.**
5. **Fixtures and controls.** c2r-asm-outline.c (a local written and read, two parameters read by fpatan, a block-scope
   static and a file-scope object, main's own statement, a function whose address main takes; `c2r-run: equal`; refused at
   3ffb56fff, `asm, no C shim: it names the file-scope object gain`, `its address taken`, `main holds it`),
   c2r-asm-goto.c (a `jmp %l[l_yes]`, an empty template's fall-through, a list of two labels by `%l3`, main's in a loop;
   `c2r-run: equal`; at 3ffb56fff ci refused an asm goto, "inline assembly", and c2r refused the functions, `it calls count,
   the unit's, not shimmed`, `main holds it`), c2r-asm-goto-escape.c (refused, its reason pinned). c2r-asm-refusals.c's functions
   that only call or are called now outline (calls_plain, taken, names_fn, vararg, main). Controls: asm-outline-args (the
   call's addresses reversed: the run) and asm-goto-swap (the labels branched to in reverse order: the run).
6. **865-D5, an internal object the shim owns** (831-D7 (b), as the task names it; main's note on 828's (e)). An object the
   unit defines that a function the shim holds whole names, and that the Rust does not own by symbol (an internal one; any
   object of a hosted program, whose statics are mangled), is the shim's: its definitions and declarations as written (its
   initializer, its attributes, `aligned` too: the C declares and defines it), and at the shim's end its alias, `extern T
   c2r_obj_U_NAME __attribute__((alias("NAME")));` (U the unit's, as the wrappers'), an external symbol for the internal
   object (gcc takes an alias of a static object in its unit: gcc.c-torture/execute/alias-3.c, which ci runs equal, its
   linker's `(alias ...)`). The Rust prints no static for it and names it by the alias, a `static mut` of its extern block,
   so the shim's asm, its C and the Rust's functions share one object (place-of; shim-text's OWN); its attributes are the
   C's as written, so the attributes judge writes no fact for it. An object whose
   initializer names a function or an object (the Rust's, internal: no C symbol) stays refused, the reason naming it (`it
   names the file-scope object X, whose initializer names Y`). Options: (a) this; (b) the Rust owns it under
   `export_name = "c2r_obj_U_NAME"` and the shim declares it with an asm label `extern T NAME __asm__("c2r_obj_U_NAME")`
   (ci's linker reads no asm label: arbace.c.build links by the C name); (c) the object passed to the wrapper by address
   (831-D7 (b)'s first wording: every call site's arguments changed, the C text no longer as written); (d) the object renamed
   in the shim's text (a local of its name hides it: the rename by resolution, not by name). *Recommended and taken: (a).*
   **Ruled by the user, 2026-12-21: as built.**
7. **An object the unit only declares** (`extern T x;`, another unit's or libc's) named by a function the shim holds is
   the shim's extern declaration as written, linked by symbol to the unit defining it (the harness's Rust under its C name,
   828), as 831-D7's external object is: no longer refused. Not a decision: D7 (a)'s rule for objects defined elsewhere.
8. **M6 and the outlined route.** 831's fix round refused a shim naming an external object whose attribute the Rust static
   does not carry (`aligned`). The shim cannot hold such a function whole still; since 865-D1 its asm statement is outlined,
   the object passed by its address, so the shim declares nothing of it and promises no alignment (c2r-tu-shim-aligned.c
   now translates, `c2r-run: equal`). The Rust static's alignment (`aligned` not printed on statics) is the older gap the
   review named, not the shim's.
9. **Fixture and control (865-D5).** c2r-tu-shim-static.c with its harness (an internal scalar the shimmed function reads
   and a Rust function writes, an internal counter the shimmed function writes and a Rust function reads, an internal
   `aligned(16)` array an external shimmed function indexes, an object the TU only declares and the harness defines; ci's
   `3.000 7.000 9.000 7.000 3`, `c2r-run: equal`; refused at 3ffb56fff, `it names the file-scope object h_bias` and
   `... tu_table`); in
   c2r-asm-refusals.c names_obj (its object g internal) is now held whole. Control shim-static-dup (the Rust's own static
   besides the shim's: tu_set_cal writes one, the asm reads the other; the run).
10. **What the kernel scan should count, per shape** (K3-BRIEF §3 gives no count by shape: its 22 own and 145 (51 distinct)
   header functions holding asm are counted by function). For each function holding a non-empty asm statement: whether the
   shim holds it whole (§15.12's conditions) or not, and then (a) its asm statements' operands: each a name (outlined) or an
   expression (`"m"(var)` of a percpu variable is a name; `"+m"(v->counter)`, `"m"(*addr)` are expressions: not yet, 865-D2);
   (b) asm goto statements, their templates (empty, one `jmp`, other: ci runs the first two only) and whether a label is
   another function's (refused); (c) the file-scope objects a held function names: external (831-D7 (a)), internal with a
   constant initializer (865-D5), internal with an initializer naming a function or object (refused), declared only (item 7).
11. **865's fix round** (the non-author review of 3ffb56fff..37575845e: F1-F5, F9, F11, F12). The outlining path took a few
   shapes 3ffb56fff refused and printed them wrong; each is now refused by name, class `c2r-asm` (outline-stmt, `not yet
   outlined`), its fixture pinned by `c2r-expect:` and failing at 37575845e:
   - **F1:** a nested function's operand named as an object another function of its tree declares (nested-frames'
     :fenames): outline-stmt reads an operand's name in the function's own declarations, then the unit's objects, so an
     enclosing function's local hiding a file-scope object gave the file-scope one (c2r-asm-nested-shadow.c; ci `9.000
     4.000 1`, the Rust's `2.000`).
   - **F2:** a register variable (`register int k asm("eax")`, the kernel's file-scope `current_stack_pointer asm("rsp")`):
     the asm's operand is its register, which no address passes (c2r-asm-regvar.c). The shim owns no register variable
     either (no symbol to alias: own-bar).
   - **F3:** a parameter written as an array or a function, or a typedef of either (`int a[4]`; the kernel's cpumask_var_t
     without CPUMASK_OFFSTACK): C adjusts it to a pointer, and the shim's `T *` of the type as written made `*c2r_pI` the
     address of the Rust's pointer variable (c2r-asm-array-param.c).
   - **F4:** the shim owns no thread-local object (own-bar): gcc makes the alias TLS too and ld refuses the Rust's plain
     `static mut` reference of it ("TLS definition ... mismatches non-TLS reference", main's gcc answer to the review's
     r12). A function naming one is outlined, the object the Rust's as any thread-local object is today (c2r prints no
     `#[thread_local]`, an older gap); c2r-asm-tls.c's operand is an expression, so it is refused, both reasons named.
   - **F9:** a file-scope object declared by typeof, and a local of a type its function declares (a block-scope typedef,
     struct, union or enum, or an untagged one written in place): the shim's file scope is the unit's and declares none of
     them (c2r-asm-decl-types.c; at 37575845e the shim was refused by ci, `run=refused`, no class).
   - **F5:** a translated program whose C ci's node program refuses for an asm statement ("inline assembly": a template ci
     does not run, `pause`, an asm goto with an output, a `"+t"`), an outlined statement's or a function the shim holds
     whole, is classed `c2r-asm` with ci's reason (`ci runs no such asm statement, its run no verdict: ...`), as 3ffb56fff
     refused such a function, not an error row ("not raised"; c2r-asm-ci-refused.c, c2r-asm-ci-refused-whole.c).
   - **F11:** C2R_FAULT asm-no-outline (no statement outlined, the function refused as before 865) is c2r-controls' 78th
     fault, judged by its fixture's pins (`asm-no-outline:pin:test/core/kernel/c2r-asm-outline.c`: refused, `run=n/a`,
     not the pinned equal).
   - **F12:** c2r-asm-effects.c's refusal is pinned (`c2r-expect: main c2r-asm ...`), as 37575845e's message said it was.

   **865-D6, a refusal where a resolution was open** (F1, F3). Options: (a) refuse by name; (b) resolve: F1's operand
   through the nested function's captures (a captured object's frame static, :fcaps; an operand ci's lowering does not
   reference is no capture today), F3's parameter by its adjusted type (`int *`, the shim's `int **`: no printer of a
   checker's type as a C type name exists in c2r, and a typedef of an array needs one). *Recommended and taken: (a)*: the
   kernel has no nested function, and an array parameter as an asm operand is rare; (b) when the kernel scan counts one.

12. **Item 328, an immediate's constant folded into the shim** (865's fix round; the review's F7; the user's ruling,
   2026-12-21, "Fold into the shim"). An outlined statement's input whose constraint admits an immediate (`i`, `n`, as in
   `ir`) is evaluated by ci's checker at translation time (arbace.c.check's asm-operands!: the result recorded as any
   expression's, cstruct's `:c.sub` of the asm, its annotations not written and its diagnostics not the unit's: an
   impossible constraint is gcc's to diagnose), and the shim's statement keeps it as a literal, as gcc does, no address
   passed: an integer constant (an enumerator, a file-scope one or one its function declares, sizeof and _Alignof of a type
   the shim may not declare, an expression over them, the preprocessed `__LINE__`), its value as gcc's CONST_INT holds it
   in the operand's mode (sign-extended from its width: `(unsigned)-1` is `-1`, gcc's `$-1`); a string literal (the
   preprocessed `__FILE__`) or a number as written. Under an immediate constraint alone (`i`, `n`), an address constant
   (an object's address, a function: the Rust's, which the shim does not name) and a value ci does not evaluate (a
   parameter: gcc's "impossible constraint in 'asm'") are refused by name, `c2r-asm`, `the asm operand X of constraint
   i, an address constant ...` and `..., not a constant ci evaluates ...` (at 37575845e a parameter was passed by address,
   `"i" (*c2r_pI)`). ci's asm goto of a jump (865-D4) now also runs one whose inputs are such constants
   (arbace.c.build's asm-goto-lowered: a type's size or alignment with no variable length array's size expression, a
   cast, the bitwise and shift operators are of no effect too). Fixtures c2r-asm-imm-int.c, c2r-asm-imm-enum.c,
   c2r-asm-imm-sizeof.c and c2r-asm-imm-string.c (`c2r-run: equal`; at 37575845e refused, `not a name` or `not an object
   of the function or the unit`, the sizeof one not run by ci) and c2r-asm-imm-refused.c (three reasons pinned). No
   template ci runs shows an immediate's value: the shim's text shows it, gcc's run is the oracle tier's.

   **865-D7, the fold's edges** (the ruling names `i` and `n`; the rest left open). Options: (a) as above: a constraint
   admitting an immediate among others (`ir`) folded when its value is a constant and passed by address otherwise, an
   address constant refused by name, the integer literal sign-extended in its type's width, ci's asm goto lowering
   widened to the constant expressions it now folds; (b) only `i` and `n` alone folded, the rest as before; (c) an
   address constant kept as the shim's extern declaration of the object or function (the Rust's symbol under its C name:
   a unit's static has none today). *Recommended and taken: (a)*, not ruled.

13. **Item 340, what a held function's text names where no operation does** (865's fix round's finding n1). The shim
   prints a function it holds whole as written, so every file-scope object and function its text names must be the shim's
   or declared there; c2r read them from the raised operations (obj-refs, fn-refs: a place.ref), which hold none of: an
   asm goto's operands (ci's lowering of its lone `jmp` or empty template, 865-D4, references none), a barrier's (an empty
   template built as nothing, a read-write `"+r"` one too), an empty template's untied input beside a tied pair, an operand
   under sizeof (`"i" (sizeof(g))`), and sizeof's or alignof's operand in the body (a core.query's, left out of obj-refs as
   no use that reaches). At 0f5d524ec the shim named such an object undeclared (n1, `"r" (gobj)`: gcc's "'gobj'
   undeclared", main's answer) while ci's checker, which reads no asm operand, ran it equal. Now held-refs reads them too:
   every asm statement's operands in the function's tree (c-names: an expression's names, a member's, a label's and a
   type's not, a typeof's operand yes) and the place.refs under an unevaluated operand, at each of the shim's decisions
   (shim-why's object and function reasons, shim-own, the extern declarations of :shim-objs). An object so named is the
   shim's as 865-D5 and item 7 rule (an internal one owned with its alias, the Rust naming it by the alias; a declared one
   or a TU's external one declared extern), or, when the shim may not own it (a thread-local object, a register variable,
   an initializer naming a function or an object), the function is not held and its statements outline, the object passed
   by address; a function an asm operand names keeps the function from the shim as a function by address does, and the
   outline path refuses the operand by name (`the asm operand helper not an object of the function or the unit`). An
   outlined statement's operands miss nothing: each is a name outline-stmt resolves, a literal (item 12) or refused.
   Fixtures c2r-asm-held-operands.c (`c2r-run: equal`, and `c2r-shim:` lines, each a text the program's shim must hold,
   c2r_shim_pin with a planted control: no run shows an asm operand's value and ci's checker does not yet refuse the
   undeclared name, the C line's side of item 340) and c2r-asm-held-fn.c (pinned), both failing at 0f5d524ec.

   **865-D8, the names read as written** (not ruled). Options: (a) every name an operand writes that is one of the unit's
   file-scope objects or functions counts, a local of the same name too (an object then owned, or the function outlined,
   though gcc would read the local: harmless, never a wrong shim); (b) a name the function declares as a local left out
   (a local declared after the statement, or in another block, would leave the file-scope one undeclared again); (c) the
   checker's resolution of each operand recorded by cstruct (ci's checker evaluates no asm operand but an immediate, the C
   line's to change). *Recommended and taken: (a)*, (c) when the C line's checker reads every operand.

14. **Item 350, what a held function's types name** (item 340's finding). A type is a declaration's data, no place.ref: a
   local's `__typeof__(gt) w`, `sizeof(__typeof__(gs))` (the kernel's percpu `typeof(var) pfo_val__` when no asm operand
   also names var), so held-refs (item 13) read none of them, and at 02d8cd7e4 the shim printed such a function as written,
   the object undeclared (ci's checker: "'gt' undeclared", the run refused; main's gcc answer to item 340's f1: "'gt'
   undeclared", "'gs' undeclared"). Now held-refs also reads the names the types of the function's tree write, as the
   checker resolved them (it computes each type): cstruct's :c.sub, each operation's results under its data, a call's
   callee aside (the census's). That is a local's type, a parameter's and the return type, a cast's, sizeof's and alignof's
   type operand, a compound literal's, a typedef or a tag the function declares, a typeof at any depth (in a pointer, an
   array or a function type; of an expression calling a function) and an array's size (`sizeof(char[sizeof g])`). An
   object of file scope (or a block-scope extern one) so named is the shim's as item 13 rules: an internal one owned with
   its alias (865-D5), a declared one or a TU's external one declared extern (item 7); one the shim may not own (a
   thread-local object, a register variable, an initializer naming a function or an object) keeps the function from the
   shim, its statements outlined. A function so named is the shim's as a callee is: one the shim holds, or one the unit
   only declares (libc's `abs`), leaves the function held; one the Rust holds keeps it from the shim (`it names the
   function calc in a type, the unit's, not shimmed`), its statements outlined. c-names (item 13's, an asm operand's
   names) now reads repr/c's own heads, `typeof` and `typeof-unqual` (GNU's spellings are their :c/gnu mark): an asm
   operand's `(__typeof_unqual__(g))v` was missed. Fixture c2r-asm-held-types.c (`c2r-run: equal`, 17 `c2r-shim:` lines:
   twelve objects' definitions, the two held functions' wrappers, the three outlined statements), failing at 02d8cd7e4
   (run=refused, ci's checker "'gu' undeclared", "'gt' undeclared"; 15 texts missing). Not covered: a file-scope
   declaration the shim prints whatever it holds (a typedef, a tag, a prototype; an owned or extern object's own declared
   type, `static __typeof__(g) h;`) naming an object, which item 350's report gives as a finding. The same misreading
   left 865-D2's refusal of an outlined operand declared by typeof (typeof-tag?) blind to typeof_unqual: such an operand
   was outlined, the shim's parameter `__typeof_unqual__(g) *` naming g undeclared (ci's checker: "'g' undeclared",
   run=refused); it is refused by name now, `the asm operand r declared by typeof: not yet outlined`
   (c2r-asm-typeof-unqual.c, pinned, failing at f9bda4c54). Item 357 (item 354's finding n2): the definition's own types,
   its parameters' and the return type, are the data of the unit.defn itself (its :c.sub at the declarator's paths), and
   census/walk leaves its root out, so at 1e484edbb held-refs read none of them: `static __typeof__(gq) held(__typeof__(gz)
   v, int a[sizeof gr])` was printed with gz, gr and gq undeclared, and a function whose parameter's type names the
   Rust's function (`__typeof__(calc(1)) v`, calc with no prototype) was held whole, calc undeclared (ci's checker
   refuses that shim: run=refused); c2r-asm-held-types.c's held_param passed only because held_types names gu too. Now
   held-refs reads the definition with its tree. No other walk of c2r.ae reading :c.sub leaves its root out: item 354's
   tsub reads each operation itself, and type-names reads a declaration's own :c.sub (a local's place.local, the
   definition at a parameter's path, a unit.var). Fixture c2r-asm-held-own-types.c (`c2r-run: equal`, 4 `c2r-shim:`
   lines: gz, gr and gq owned, names_calc's statement outlined), failing at 1e484edbb.

   **865-D9, a type's names declared, not refused** (not ruled). Options: (a) declared: each object the shim's under 865-D5
   and item 7, the function not held when the shim may not own it, a function as a callee is (the rule item 13 states:
   what a held function's text names is the shim's or declared there; a type's name is unevaluated, as item 13's sizeof
   operand is, and the same rule takes both); (b) a held function whose type names one of the unit's objects or functions
   refused by name (its statements outlined: the kernel's percpu accessors would all leave the shim, and an outlined
   operand declared by typeof is refused, 865-D2); (c) for a name only types write, the shim's own copy of the
   declaration: the object's type without its initializer (no access through a type, so no second object is read; but a
   thread-local or an initializer-naming one would need its own rules), the Rust's function as a prototype (gcc's
   pop_maybe_used: an internal function named only unevaluated is not used). The names are the checker's resolution, not
   read as written as 865-D8 (a) reads an asm operand's: ci's checker resolves every type's names, so a local hiding a
   file-scope object counts as the local. *Recommended and taken: (a)*: the rules item 13 implies, no new refusal; (c)
   if the kernel scan finds owned objects the Rust's own functions need under their own symbols.

15. **Item 354, what the shim's file-scope declarations name in their types** (item 350's finding). The shim prints every
   file-scope declaration of the unit but a function's definition and an object's (a typedef, a tag: a member's type, an
   enumerator's value; a prototype: a parameter's type; any other) whatever it holds, a statement outlined or a function
   held, and an object it owns or declares as its declarations write it (`static __typeof__(gt) gw`): their types name
   objects and functions no held function's text names (`typedef __typeof__(gt) T;`, `struct S { int n[sizeof gk /
   sizeof gk[0]]; };`, `enum { NM = sizeof gm };`, `static int proto(int a[sizeof gp]);`), and at 84d998efa the shim
   declared none of them (main's gcc answer to item 350's f2: "'gt' undeclared here (not in a function)"; ci's checker
   refuses that shim, run=refused). Now translate-program reads the names those types write as the checker resolved them
   (cstruct's :c.sub, item 14's reading; fd-es over the unit.tu's operations but unit.defn and unit.var, tclose over an
   object's own declarations, transitively), per kind of declaration:
   - **an object a typedef's, a tag's, a prototype's or another file-scope declaration's type names** is the shim's as a
     held function's is (items 13 and 14): an internal one owned with its alias (865-D5), the Rust naming it by the alias,
     a declared one or a TU's external one declared extern (item 7), each printed at its own declaration's place in the
     unit's order, so before any declaration naming it (as the C's). One the shim may not own (a thread-local object, a
     register variable, an initializer naming a function or an object) keeps every function from the shim and refuses
     every outlined statement by name (`a file-scope declaration's type names the file-scope object gtl, thread-local,
     ...`): those declarations are the shim's whatever it holds, so nothing narrower than the shim answers for them.
   - **an object an owned or declared object's own type names** (`static __typeof__(gu) gw`, gw named by a held
     function) is the shim's too, transitively; one the shim may not own keeps the function naming the first from the
     shim (`it names the file-scope object gw, whose type names gu, thread-local, ...`), its statements outlined.
   - **a function a file-scope declaration's type names** (`typedef __typeof__(calc(1)) R;`, unevaluated) needs only a
     declaration: one the unit only declares, one with a prototype (printed as written, the shim's whatever it holds) or
     one the shim holds leaves the shim as it is; one the Rust holds with no prototype keeps every function from the shim
     and refuses every outline by name (`... names the function calc2, the unit's, not shimmed and no prototype`).
   - **the shim printed for an owned object alone**: shim-text now prints the shim when it owns an object even if no
     function is held and no outlined statement printed, since the Rust names the object by its alias.
   Fixture c2r-asm-decl-names.c (`c2r-run: equal`, 10 `c2r-shim:` lines: gt, gk, gm and gu owned, gd declared extern, T's
   and gw's declarations, the held function's wrapper, two aliases), failing at 84d998efa. Not covered: a function an
   owned object's own type names (`static __typeof__(calc(1)) gw`; tclose follows objects only).

   **865-D10, the file-scope declarations' names declared, not the declarations dropped** (not ruled). Options: (a)
   declared: each object the shim's as items 13 and 14 rule, a function needing only a declaration, one the shim may not
   have keeping the whole shim from the program (every function refused or outlined statement refused by name); (b)
   dropped: print only the file-scope declarations the shim's text uses (a closure over the names of typedefs, tags and
   prototypes the held functions, the outlined statements and the printed objects write), the rest left out: those it
   uses still need (a), so (b) adds a closure to (a) and spares only an unused declaration's objects (a typedef no held
   function uses); (c) for a name only types write, the shim's own declaration of the object, `extern T x;` without its
   initializer (unevaluated, no symbol referenced; no change to the Rust's ownership, a thread-local's and an
   initializer-naming one's too, 865-D9 (c)). *Recommended and taken: (a)*: the rule 865-D9 (a) takes for a held
   function's types, no new mechanism; (b) or (c) if the kernel scan finds whole shims refused for an unused declaration.

16. **Item 355, an outlined operand's type read as the checker resolved it** (item 350's finding). The shim's function of
   an outlined statement takes each operand by its address, its parameter `T *` of the type as the operand's declaration
   writes it (865-D2), so its type must name nothing the shim's file scope lacks. 865-D2's refusal of an operand declared
   by typeof (typeof-tag?) read typeof's head only: `int arr[sizeof gk / sizeof gk[0]]`, a local's or a file-scope
   object's, was outlined as `int (*c2r_p0)[sizeof gk / sizeof gk[0]]`, gk the Rust's and undeclared in the shim (main's
   gcc answer to item 350's f3: "'gk' undeclared here (not in a function)"). Now outline-stmt reads the declaration's
   type as the checker resolved it (type-names: cstruct's :c.sub of a local's place.local, of the function's definition
   at a parameter's path, of a file-scope object's unit.var ops): an operand whose type names an object or a function,
   a local or a parameter included (`__typeof__(v) t`, `int n, __typeof__(n) m`), is refused by name, `the asm operand arr
   of a type naming the object gk: not yet outlined` (`... naming a parameter` for one named in its prototype's scope,
   whose resolution has no name). That covers what typeof-tag? covered (typeof and typeof_unqual of an object: their
   fixtures' pins now read `of a type naming the object g`); a typeof of a type (`__typeof__(int) t`) names nothing and
   is outlined now. Why a refusal and not item 354's declaration: the outlined statement's objects are the Rust's
   (865-D1: the Rust keeps every object, each passed by address), and 865-D2 (ruled) refuses what the shim may not
   declare; owning or declaring an object only because a parameter's type names it would move it from the Rust (865-D9
   (a) declares what a function the shim holds whole names, a text the shim prints as written, which the outlined
   statement is not), and a local or a parameter named in a type has no file-scope declaration at all. Fixture
   c2r-asm-outline-type-names.c (four functions' reasons pinned, `c2r-expect:`), failing at 84d998efa (sized and names_fs
   outlined, the other two refused as `declared by typeof`). Item 356 (item 354's finding n1): an enumerator a function
   declares has no :entry in the checker's resolution (it resolves to its value), and F9's block-type-tag reads tags and
   typedefs only, so `enum { LK = 3 }; int al[LK];` was outlined as `int (*c2r_p0)[LK]`, LK undeclared at the shim's
   file scope (gcc's "'LK' undeclared here (not in a function)" on the finding's shim). Now such an operand is refused by
   name, `the asm operand al of a type naming the enumerator LK its function declares: not yet outlined` (block-enum over
   translate-program's :benums: the constants of each enum a function's tree defines, in a block-scope declaration, a
   local's type, sizeof's operand or a typedef, and of each enum its definition's own data defines, a parameter's type
   or the return type: one of file scope, but the shim prints no definition it does not hold). :benums is the whole
   program's, as F9's :btypes is, so a file-scope enumerator spelled as one a function declares is refused too (never a
   wrong shim). An enumerator of a file-scope declaration is the shim's, which prints the unit's file-scope declarations,
   and stays outlined. A function the shim holds whole prints the enum's definition with it, so nothing is refused there
   (c2r-asm-held-block-enum.c, `c2r-run: equal`, its `enum { HK = 3 };` pinned). Refused, not folded: the checker gives
   the array size's value (`{:v 3}` at the tag's path), so `int (*c2r_p0)[3]` could be printed as item 328 keeps an
   immediate, but that is a type other than the declaration writes, 865-D11 (c)'s printer in part (an enumerator under
   a cast or a typeof in the type would need the rest of it), while 865-D11 (a) refuses by name an operand whose type
   names what the shim's file scope lacks, as F9 refuses a type its function declares; item 328's fold is of a value the
   asm reads, not of a type. Fixture c2r-asm-outline-block-enum.c (five functions' reasons pinned, `c2r-expect:`; the
   file-scope enumerator's file_enum outlined), failing at 1e484edbb (all six outlined).

   **865-D11, an outlined operand's type names refused, not declared** (not ruled). Options: (a) refused by name, as
   above; (b) declared as item 354 declares a file-scope declaration's names (an internal object owned with its alias, a
   declared one extern), a local's or a parameter's still refused; (c) the shim's parameter typed by the checker's type
   (no printer of a checker's type as a C type name exists in c2r, 865-D6 (b)'s gap). *Recommended and taken: (a)*: it
   keeps 865-D1's rule that the outlined statement's objects are the Rust's and 865-D2's ruled refusal; (b) or (c) when
   the kernel scan counts such operands (the percpu locals' `typeof(var)` are the likely ones). Item 356 takes (a) for an
   enumerator a function declares too (not ruled); its alternative, the enumerator's value folded into the type as the
   checker resolved it, is (c) in part.

17. **Item 361, a tag a function's definition declares in its own data, as an outlined operand's type** (items 356-357's
   finding n2). F9's :btypes read the type.tag and type.typedef operations inside a function's tree, not its
   definition's own data (cstruct's :c.data of the unit.defn: each parameter's type, the return type), which item 356's
   :benums reads. So `static struct R { int x; } mk(int v)`'s operand `struct R r` was outlined as `struct R *c2r_p0`:
   the shim prints no definition it does not hold, so its `struct R` is declared in the shim function's parameter list,
   another type and incomplete. gcc only warns ("'struct R' declared inside parameter list will not be visible outside
   of this definition or declaration", main's gcc answer to data/357's k5-ret-struct-shim, status 0), and the run prints
   ci's `5`: a silent type mismatch, which no run of these shims can show, since the shim's statement passes the operand
   by address only (a member read through the shim's incomplete `*c2r_p0` would not compile; none is printed). Now
   translate-program's :dtags holds the tag of each struct, union and enum a definition's :c.data defines (its members
   or constants written: `(struct R [x])`, not `(struct R)`, which only names one; a member's type within read too), and
   each file-scope typedef naming one, transitively (`typedef struct R RT;`, which the shim prints, its `struct R`
   incomplete there), and outline-stmt refuses an operand whose written type names one, `the asm operand r of a type a
   function's definition declares, struct R: not yet outlined` (`..., struct R (by RT): ...` through the typedef). Like
   :btypes and :benums it is the whole program's: the return type's tag is of file scope, so another function's operand
   of `struct R` is refused too (the shim lacks it there as well), and one spelled as such a tag elsewhere would be
   refused (never a wrong shim). A parameter's tag (`struct P { int x; } *pp`, of the definition's block scope, C11
   6.2.1p4) is read the same way: an operand `struct P *lp = pp;` is refused; ci's checker gives such a tag the
   prototype's scope only (a body's `struct P q` is incomplete to it, "invalid use of incomplete type 'struct P'"), the
   C line's, as items 356-357's finding n1 for an enumerator; the parameter itself as an operand was already refused by
   F9 (its type defines the tag in place). A file-scope declaration's tag is the shim's and stays outlined; a function
   the shim holds whole prints its definition, tag and all. This is 865-D11 (a) for a tag (not ruled); its alternative
   for a tag, the definition's tag printed at the shim's file scope (`struct R { int x; };`: a tag names no object, so
   865-D1's rule would hold, but its members' types may name what the shim lacks, item 354's closure), is (b) in part,
   when the kernel scan counts one. Fixture c2r-asm-outline-def-tags.c (six reasons pinned, `c2r-expect:`: a struct, a
   union and an enum tag of the return type, a parameter's struct tag, the return type's tag in another function, and a
   file-scope typedef of it; file_struct's file-scope tag outlined), failing at 9d3a52efb (all seven outlined). Not
   covered (findings): a tag or an enumerator a file-scope object's definition declares (`static struct G { int x; }
   gs;`, unit.var's :c.data: the shim prints no object's definition it does not own), and a file-scope declaration whose
   type names such a tag (`struct S { struct R r; };`, printed by the shim with R incomplete, item 354's family).
