# The core's kernel: units, operations, identity and the two families (CR1)

The kernel is the shape every core form has (doc/CORE-SURVEY.md, CRS1 (c), CRS2 (b)) and what D1 ruled about it (the survey's
"Decided (the user, 2026-12-15)": CRS3 (b), CRS8 (b), CRS9 (b), CRS13 (b), the two families). It is CR1 of doc/core/PLAN.md.
§1-§7 are the forms and their rules; §8 the checks; §9 as built. The namespaces: `arbace.kernel` (`arbace/kernel.ae`: the
reader, the printer, the checks of shape and identity) and `arbace.kernel.mlir` (`arbace/kernel/mlir.ae`: MLIR's forms as
units and back, MLIR's dialects' definitions from ODS); the command `bin/core-kernel`.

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
