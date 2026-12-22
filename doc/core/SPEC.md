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

Ruled by the user, 2026-12-16: Q1 to Q8 each (a), as recommended. The options stay below as they were put.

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
  `:c.wrap` on its expression's operation. A `cond` is an `scf.if` per clause, each later clause (`:c.clause`) in the earlier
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
  label). **Recommended and built: (a)**; (c) would win them back. **Superseded by decision 86** (queue 880's dead-forms, and
  item 134's ruling, the user 2026-12-22: (c), C's link counting no reference of what gcc -O0 drops). The three rows pass at eval
  and AOT, and the class `:link-test` is retired (doc/c/SPEC.md §7.8, "Where gcc 15.2 drops a constant statement's dead code").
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
