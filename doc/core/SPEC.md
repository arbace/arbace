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

**The tables' entries** (queue 721, as built). The core's tables (`test/core/flat.edn`, `cstruct.edn`, `managed.edn`,
`control.edn`, `bound.edn`, `cr11.edn`) are read with the Clojure reader, so a double quote in a `:doc` is written `\"`: a bare
one ends the string there, and the rest of the doc enters the entry as stray keys (the quoted word, a symbol) with string
values, and through `arbace.kernel.enc/dialect-defs` the dialects' SHA-256s (§16.6). Three were found and escaped (control.edn's
`dc.prompt` and `dc.abort`, `:tag "go"`; managed.edn's `obj.new`, `:class "list", "set", ...`), at `dc` 9 and `obj` 10. Each
table's header documents its entries' keys, a line `;;   :KEY  what it holds` (three spaces, under `;; :ops`); **`bin/core-kernel
enc`** (`arbace.kernel.enc/tables-problems`, a row a table; also `enc dialects`) checks every entry of every table enc reads
against the union of those keys (19 today, §7's five among them): each key a documented keyword, `:doc` one string, no other
value a string but `:forms`'s (cstruct.edn's "a description in a string"). A finding names the table, the entry and the key.
Its controls: a bare quote put back in `dc.prompt`'s doc (`:tag "python"`), refused naming the key `python`; an unknown key
`:docs` on `obj.new`, refused naming it; each not refused with the check stubbed (`:table-keys`). The check sits in enc and not
in `arbace.kernel.control` because enc reads all six tables (control reads five, not bound.edn) and hashes what a stray key
corrupts. A new key enters by a header line in its table.

**DECISION CR-T1: which keys a table's entry may carry.**
- (a) **The union of the six headers' documented keys, for every table**: the tables share §7's shape, a name two tables define
  names one rule (§11.3, Q6), and cr11.edn's and bound.edn's headers say their keys are flat.edn's and managed.edn's. One list,
  derived from the headers; a key misplaced in another table (`:kinds` in cstruct.edn) passes.
- (b) Per table: each table's header lists every key its entries use, and the check holds each table to its own (cstruct.edn
  would add `:overflow`; managed.edn `:candidates`, `:definition`, `:overflow`; control.edn, bound.edn and cr11.edn their lists in
  full): a misplaced key refused, six lists kept, an inherited key written again in each.
- (c) A schema as data (a `:keys` entry in each table, or a file of its own) read by enc: no comment parsed, but a second
  place beside the header's prose that says what each key holds.
- *Recommended and carried: (a).*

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
  (`Object@[0-9a-f]+` to `Object@`). Those names print an identity's hash (`build/static-idx`), and a rebuilt identity prints
  another one. `arbace.c.runtime`'s `normalize` makes them equal for the same reason. musl's units, which have no `main`, are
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
  C's abort: status 134). Each translation unit is a `mod`; external definitions are `#[unsafe(no_mangle)] pub`, internal ones
  private; a C name that is a Rust keyword is a raw identifier (`r#match`; `self`, `super`, `crate`, `Self` take a suffix).
- **Nothing of ci beneath it.** CR4b keeps ci's loader, crt's address space and ci's call path under its Go because cf2g's Go
  runs on them. c2r's Rust must also run natively (rustc in the oracle tier, the kernel demo's objects linked beside C's), so
  it can depend on nothing but core and musl: no machine tier through ci (§15.2), memory Rust's own (**K2-Q5, taken**), libc
  musl's declared in `unsafe extern "C"` blocks (**K2-Q6, taken**).
- **A runtime module printed into the crate, `c2r_rt`**, in Rust source, no crate dependency: the few helpers where C as ci
  runs it and Rust differ (§15.3): integer division and remainder, float to integer, the null function pointer call, a
  bit-field's store. It grows only by rule, each helper with its probe (§15.5's harness).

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
- **Refused, classed** (no tier; the program's row a class of `test/core/c2r-divergences.edn` with the function named):
  `core.form` (unraised), `mach.asm` with a non-empty template (an empty one, an optimization barrier, prints as nothing: the
  refinement §14.6 names), a call of setjmp or its kin (Rust has no sound setjmp; the kernel has none), a frame builtin
  (`__builtin_alloca`, `__builtin_frame_address`, `__builtin_return_address`, `__builtin_apply*`), a VLA (until `c2r_rt` has a
  scoped allocator), and the wide types Rust lacks (§15.3). **K2-Q4, taken.**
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
- **Wide types.** `__int128` and `_BitInt(N)` up to 128 bits are `i128`/`u128` (an N-bit one masked on every store, as CR4b's);
  `long double` (x87's 80 bits), `_Float128`, the decimal types, `_Complex` and `_BitInt` over 128 bits have no Rust type:
  classed (`c2r-wide`) in K2, then a `c2r_rt` port of crt's `Wide` (go/arbace/crt) as a later rung.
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
    `_` (the match exhaustive without a panic). A statement after a jump or a return and before the next state is never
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
    jump out of a frame, as longjmp's) and a case inside a statement expression are not yet. A nested function's labels and
    gotos are its own, not its enclosing function's states.
  - *ci and jumps out of statement expressions.* ci's run, the judge's reference, drops a jump out of a statement expression:
    `return`, `continue` and `goto` there go on with the statement expression's slot, its stale value (round 9's finding, on
    ci's own: `1 + ({ if (n < 0) return -100; n * 2; })` gives 1 for n = -1). The fixture's such jumps are never taken at
    run time; a program that takes one is ci's divergence from gcc, not c2r's.
  - *Checks.* Fixture test/core/kernel/c2r-dispatch.c covers a goto into a loop's body with its locals (one addressed), Duff's
    device, a computed goto through a static table and a local compared, jumps out of a statement expression, and crossing
    regions. Control `dispatch-state` (a goto to a C label lands at the next state) is caught by the run.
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
    after the promotions), an aggregate, a function pointer, a va_list behind a pointer, in a struct or in a static, a va_list
    converted, compared, passed to a `...` or to a parameter of another type, and the address of a function with a va_list
    parameter are refused, classed `c2r-va`.
  - The callers' arguments past the fixed ones are the unit's promoted values (`num.conv`, as for printf): `c as i32`, `f as
    f64`, a constant suffixed (`2.5f64`); rustc refuses a missing cast (E0617, G15), as the front does, the control
    `va-promote`. A struct passed to `...` stays not yet (VaList cannot read it back).
  - Fixture: test/core/kernel/c2r-variadic.c.

### 15.4 The runtime and the memory

- **libc is musl, declared (K2-Q6, taken).** c2r prints an `unsafe extern "C"` block of the musl functions the unit calls, from
  the unit's declarations (no `libc` crate, no bindgen). At check time ci links musl's forms (§15.5: musl's puts, printf, exit
  and abort reached through rust-front's route); in the oracle tier rustc links the pinned toolchain's musl. Output formatting
  is musl's in both, so a run compares with ci's run of the C program byte for byte.
- **Memory is Rust's (K2-Q5, taken).** Locals are Rust locals, statics Rust statics, the heap musl's `malloc`. CR4b keeps ci's
  addresses because its Go runs on ci; c2r's cannot, so a program whose output depends on an address (a printed `%p`, the order
  of two objects' addresses, a hash of an address) differs from ci's and is classed `c2r-address`. The frames' offsets (CR4b-Q10's
  `arbace.c.build/fn-frames`) are not needed.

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
  refusal should refuse the program.

**The judges, a program at a time, in order (K2-Q1, taken):**
1. the structured unit raised and its judges (§11.5) pass;
2. c2r's Rust forms printed by repr/rust's printer, read back, printed again: the same bytes;
3. **rust-front's front** accepts the text: expanded, resolved, lowered, collected, typechecked and built to MIR with no error
   (goi's checker's counterpart in CR4b; there is no borrow checker, §15.2), and each `#[repr(C)]` type's layout by rust-front's
   mono equal to the unit's `type.layout`;
4. **run by rust-front's route** with no record, std-linked, overflow checks on (build-run's `:overflow-checks`), panic abort, the
   toolchains stubbed (no call): the status and the standard output (its SHA-256 and size) equal ci's run of the C program, a
   fault by its class;
5. the idiom measured on the Rust forms (§15.6), per program and per corpus;
6. **the oracle tier** (by hand at its pin, never in the gate's other tiers): rustc 1.99.1 builds the crate at debug (overflow
   checks on) and at release for the pinned musl target, both runs equal to ci's; rustfmt and clippy at the same pin counted.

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

## 16. CR6: the binary encoding and keys per unit

CR6 of doc/core/PLAN.md §5, after the user's D3 (2026-12-17 06:17 UTC): **CRS20 (b)**, Arbace's own binary encoding after
MLIR's bytecode (a string and symbol table, varints, back-references for shared subtrees, per-unit sections decoded lazily, a
version per dialect; the text stays canonical; text ↔ binary byte for byte); **CRS21 (b) now, then (c)**, a content key per
unit at every stage, stable ids the identity and hashes the keys only (go-whim); **CRS19 (c)**, readers and printers as
crop programs speaking encoded forms over a pipe (CR10, after this stage). This section is CR6's design (queue 679, phase 1)
and its build (phase 2): the format's grammar (§16.2-§16.6), the contracts (§16.7), the units and their keys on the flat path
(§16.8), what was measured (§16.9), the encoder (§16.10), the decisions (§16.11), the proof (§16.12) and phase 2's own choices
(§16.13). **The user ruled CR6-D1 to CR6-D13 as recommended (2026-12-17)**; the grammar below is the ruled one, built in
`arbace.kernel.enc` (`arbace/kernel/enc.ae`, the container) and `arbace.kernel.units` (`arbace/kernel/units.ae`, the units on
the flat path and CR4a's). Phase 2's choices the rulings do not settle are §16.13's DECISION blocks, **not taken**: what is
built carries their recommendations, marked with their names.

### 16.1 Prior art: MLIR's bytecode as the MLIR crop reads it

The MLIR crop reads and writes MLIR's bytecode at llvmorg-23.1.5, versions 0 to 6 (doc/mlir/BYTECODE.md, ML7). What CR6 takes
from it, with the crop's files and lines (branch core-k2-1216 at a5b3fda67):

| MLIR's piece | the crop's port | what CR6 takes |
|---|---|---|
| the magic `ML\xEFR`, a version, sections framed as an id byte (the high bit: aligned), a varint length and the bytes | `arbace/repr/mlir/bytecode_io.ae` 14-30 (Encoding.h's constants), `section!` 115-124, `emit-section!` 155-168 | the framing, without alignment (§16.2) |
| PrefixVarInt: the first byte's trailing zeros count the bytes that follow, a first byte 0 is eight more; signed values zig-zagged | `varint!` 80-88, `zigzag` 90, `emit-varint!` 138-149, `emit-signed-varint!` 151 | taken as is (§16.3) |
| one string section for the file: the count, the sizes, the bytes; every name an index | `bytecode_read.ae` `strings!` 49-62, `string-at` 64-67 | the table; its scope is CR6-D2 |
| the dialect section: each dialect's name and, from version 1, a version entry of its own; an unknown dialect or a version the reader does not know is refused (`load-dialect!`) | `dialects!` 89-113, `load-dialect!` 117-140 | a version per dialect, an unknown one refused (§16.6) |
| attributes and types uniqued into a table with an offsets section, each entry parsed on first use and memoized (`resolve-entry`), the operations naming them by index | `attr-types!` 201-221, `resolve-entry` 257-291 | MLIR's back-references are this table; CR6-D3 weighs it against sharing any subtree |
| an operation as a mask of the parts present (attributes, results, operands, successors, regions, use lists, properties) and the parts | `ir-op` 751-816 | a record per operation, CR6-D5 (b) |
| an isolated operation's regions as a nested IR section, from version 2 materialized lazily (the op left as a cell, its regions' section parsed on demand) | `lazy-from` 235-239, `ir-op` 791-815 | the lazily decoded unit: a unit section and its index (§16.2) |
| what the forms cannot say kept beside them, the layer (the version, the producer, the dialects' version entries, the use-list orders, a location range's stored values), so the writer gives the file back byte for byte | the reader's docstring, `bytecode_read.ae` 1-12; `bytecode.ae` `roundtrip-file` 427 | the layer, CR6-D1 |

What MLIR has not and CR6 needs: Clojure's own data (symbols with namespaces, keywords, metadata, sets, big integers), the
reader's positions, go-whim's stable ids (`:id` and `:from`, §6), units that are keyed and replaced one at a time, and a text
that is not MLIR's.

### 16.2 The file

```
file     := magic version:varint section*
magic    := 0x41 0x45 0xEF 0x42                              "AE" 0xEF "B"
section  := id:byte length:varint byte{length}              ids ascending; an unknown id refused
  0  dialects  := count:varint (name:text version:varint){count}       names ascending
  1  index     := count:varint entry{count} digest:byte{32}
       entry   := name:text flags:byte base-line:svarint offset:varint length:varint
                  by-name-key:byte{32} content-key:byte{32}?
  2  units     := unit-section{index count}, one after the other, at the index's offsets
text     := length:varint wtf-8:byte{length}
```

An entry's name is the unit's name (§16.8) as the kernel prints data (`pr-data`); two units of a file never share one.

- **One format for every forms file**: a core unit's text (`.core`), a crop's forms (`jdk/forms`, `tamago/`, musl's forms).
  The dialects section says what the file holds (§16.6). The extension is `.aeb` (CR6-D13 (a)).
- **The index** names each unit, where its section starts and how long it is, and its keys (§16.8). A reader that wants one
  unit reads the dialects and the index and decodes that unit's section alone, the per-unit sections decoded lazily that the
  ruling asks for. The index ends with the SHA-256 of the bytes before it in the file (magic, version, dialects, index
  entries), so a flipped byte in an offset or a base line is refused, as one in a unit is by its key (§16.7).
- **`base-line`** is the line its unit's positions are relative to, the line of its first position (0 when it has none,
  CR6-P7); `content-key` is present, and `flags`' bit 0 set, when the file holds every unit the unit names (§16.8); the other
  bits are reserved and refused when set.
- **No alignment.** MLIR aligns sections for resources that are mapped in place (dense blobs); Arbace's forms have none.

```
unit-section := strings dialects positions header:value count:varint value{count} layer
dialects     := count:varint (name:varint version:varint){count}   the dialects this unit uses, names in its table, ascending
positions    := count:varint (line-delta:svarint column:varint){count}          (CR6-D4 (b)): the first delta from base-line
layer        := 0x00                                                 the unit's text is its printer's
              | 0x01 count:varint (copy:varint skip:varint n:varint text:varint{n}){count}
                     count:varint (run:varint text:varint){count}   (CR6-D1 (a)): the script, then the gaps
```

The positions come before the values so that a decoder gives each positioned value its position as it reads it. A crop's
forms unit has the header `nil` (tag 0). The texts of the layer are indices into the unit's table.

**The layer** (CR6-D1 (a)). A unit's text is split as the reader's lexer splits it, into tokens (a string, a character, a
number, a symbol, a delimiter, a prefix `'` `` ` `` `~` `~@` `@` `^` `#'` `#_` `#{` `#(` `#"`) and the gaps between them
(whitespace, commas, comments). The printer P gives the forms' text (`arbace.kernel/print-unit` for a kernel unit; for a
crop's forms the kernel's data printer with the reader's shorthands, `^Sym`, `^:k` and `'x`, where the metadata or the form
allows them, `arbace.kernel.enc/printed`). The layer is the text against P's: **the script**, a greedy diff of the tokens (copy
COPY of P's, skip SKIP of them, insert the text's), and **the gaps** that differ from the default, each after RUN default ones;
a gap's default is P's own between two of P's tokens that are neighbours in P, else none after an opener or a prefix or before
a closer, else one space. A unit whose text is P's has no layer (`0x00`); a decoder that wants forms skips it.

A unit section is self-contained (CR6-D2 (b)): its own string table, its own dialects and versions, its own back-references
(CR6-D3), its positions relative to its base line. The file's dialects section is the union of its units', so a reader refuses a
file it cannot read before it decodes a unit. Its bytes do not depend on the units around it, so they are the same in every file
that holds the unit, a store can keep them by their key, and the by-name key is their hash (§16.8).

### 16.3 The varints (built)

MLIR's PrefixVarInt, unsigned 64-bit: a value below 2^7 is one byte `(v << 1) | 1`; below 2^(7n), n bytes, the first byte's
n-1 trailing zeros then a one; above 2^56, a 0 byte then the value's 8 bytes, little-endian. A signed value is zig-zagged
first (`(v << 1) ^ (v >> 63)`). The ruling names varints after MLIR's bytecode, and the crop's port is already judged against
mlir-opt's files; the prototype's functions are its own (`emit-varint!`, `read-varint!`), not a dependence of the kernel on
`arbace.repr.mlir`. A read past the data is refused.

### 16.4 The string table (built)

```
strings := count:varint length:varint{count} wtf-8:byte{sum of lengths}
```

Every text a unit uses once: a symbol's and a keyword's namespace and name, a string's characters. Indices are given in the
order the encoder first meets the texts, so the table is a function of the forms. MLIR's texts are NUL-terminated ISO-8859-1;
a Clojure string is UTF-16 and may hold a NUL and **an unpaired surrogate**, which UTF-8 cannot carry: `jdk/forms`'
`sun/nio/cs/EUC_TWMapping.ae` and `GB18030.ae` write `"\ud800..."` escapes, and Java's UTF-8 encoder turned them into `?` in
the prototype's first full run (§16.9). So texts are **WTF-8**: UTF-8, an unpaired surrogate written as the three bytes
UTF-8's form of its code unit would be, a pair always one four-byte code point. A decoder refuses malformed bytes and a pair
written as two halves (CESU-8), so a text has one encoding. A count or a length that runs past the data is refused before
anything is allocated.

### 16.5 The values (built)

One tag byte, then the value's fields. These are the Clojure reader's kinds, every one the committed trees hold (measured:
§16.9); the kernel's own text uses the first twelve (§1).

| tag | value | fields |
|---|---|---|
| 0, 1, 2 | `nil`, `false`, `true` | none |
| 3 | a long | svarint |
| 4 | a big integer (`1N`, a literal past a long) | length, two's complement big-endian bytes |
| 5 | a string | its text's index |
| 6 | a symbol | namespace's index + 1 (0: none), name's index |
| 7 | a keyword | the same |
| 8, 9 | a list, a vector | count, the members |
| 10 | a map | count, key and value each entry, **in the kernel printer's order** (the entries sorted by their keys' printed text, `arbace.kernel/pr-data`) |
| 11 | a set | count, the members in the same order |
| 12 | a value with metadata | the metadata (a map), then the value |
| 13 | a character | its UTF-16 code unit, varint |
| 14 | a double | its 8 bytes, IEEE 754 bits, little-endian (so `##NaN`, `-0.0` exactly) |
| 15 | a big decimal (`1.50M`) | the scale, svarint; the unscaled value as tag 4's fields |
| 16 | a ratio | the numerator, the denominator, each as tag 4's fields |
| 17 | a back-reference (CR6-D3 (a)) | the index of an earlier subtree of the unit, varint |
| 18 | a positioned value (CR6-D4 (b)) | the value; its position the next of the unit's positions section |
| 19 | an int (`java.lang.Integer`, CR6-P1) | svarint, refused outside the int's range |

Maps and sets in a canonical order make the bytes a function of the value: two equal units encode the same, which the keys
need (§16.8); a decoder refuses members out of that order (CR6-D5 (a)). The reader's other kinds (a regular expression, an
instant, a UUID, a tagged literal, a record) are refused by the encoder until a tree holds one; none of the committed trees
does (§16.9).

**Back-references** (CR6-D3 (a)). Every subtree of a unit, a value with its metadata, has an identity: its kind, its value
(for a collection its members' identities), its metadata's identity apart from a position, and whether it is positioned; and a
plain size, the bytes it takes with no back-reference and no position. The encoder numbers the subtrees of plain size 4 or
more in the order it completes them; one met again is written as tag 17 and its number. The decoder numbers them the same
way (it computes the plain sizes as it reads) and gives the same object for every reference, so decoding gives structural
sharing. A reference to a subtree that holds positions takes the next positions of the section, so equal subtrees at two
places keep their own lines.

**Positions** (CR6-D4 (b)). A value is positioned when its metadata holds `:line` and `:column`, both `java.lang.Integer`, as
the Clojure reader (`LineNumberingPushbackReader`) gives them; the two are taken out of its metadata (the rest, if any, stays
under tag 12), it is written under tag 18, and its line and column go to the positions section, in the order the values are
written. A `{:line N}` that a crop's printer wrote (a long, or no `:column`) is metadata like any other.

### 16.6 Dialects and their versions

A dialect is a vocabulary whose meaning may change: a core dialect (`flat`, `num`, `scf`, `cf`, `core`, `place`, `type`,
`unit`, ..., from `test/core/flat.edn` and `test/core/cstruct.edn`; MLIR's dialects for an MLIR unit) or a crop's forms
(`java-forms`, `go-forms`, `c-forms`, `clojure`). The file lists the dialects its units use, each with a version, and each unit
the ones it uses. **A reader refuses a dialect it does not know and a version it was not built for**: the negative control
"an unknown dialect version". The encoding itself has the container's version after the magic (1); a change to §16.2-§16.5
is a new container version, and a reader refuses one it does not know.

**The registry** (CR6-D6 (a), as built): `test/core/dialects.edn`, `{:container 1 :dialects {NAME {:versions [[V SHA] ...]}}}`,
each dialect's versions in order, the last the one this reader is built for, each beside the SHA-256 of its definitions at that
version. The dialects (CR6-P6): each core dialect named by its operations' prefix (`cf`, `core`, `dc`, `flat`, `mach`, `num`,
`place`, `scf`, `type`, `unit`), its definitions its operations' entries in `test/core/flat.edn` and `test/core/cstruct.edn`;
`kernel`, the kernel's own syntax (`arbace.kernel`'s operation and block keys and its top-level heads); `mlir`, an MLIR unit's
operations (§9); and the crops' forms, `java-forms`, `go-forms`, `c-forms` and `clojure`, whose versions have no table here and
are raised by hand. A unit uses `kernel` and the prefix dialects of its operations' names (`mlir` for a name of no core
prefix); a crop's forms unit uses its crop's. **`bin/core-kernel enc dialects`** (and the default `enc` check) recomputes every
SHA-256 and fails when a table changed with its version unchanged, naming the new SHA-256; its control changes a definition and
is refused.

### 16.7 The contracts

- **The printer (encoder)** takes a unit's forms, as the reader of its text gives them (the kernel's `read-forms` for a core
  unit; the Clojure reader with positions for a crop's forms), and gives one sequence of bytes: a function of the forms, their
  metadata, their positions and (CR6-D1 (a)) their layer.
- **The reader (decoder)** gives back the same forms: the same kind (a list is not a vector), value and metadata at every
  depth, a double by its bits, a big decimal by its scale, positions on the forms the text's reader put them on. Over the
  committed trees, **forms → bytes → forms** is that equality and **bytes → forms → bytes** gives the same bytes.
- **Text ↔ binary byte for byte.** A core unit's text is canonical (§2's layout): text → forms → bytes → forms → printed text is
  the text, byte for byte, with no layer. A crop's forms tree is not canonical text (repr/java writes `0x7fffffff`,
  `^:public`, comments): byte for byte there needs the layer, CR6-D1.
- **Refusals.** The decoder never returns forms from bytes that are not exactly what the encoder wrote: an unknown section,
  tag, dialect or version; a count, a length, a string index or a back-reference out of range; trailing bytes in a section;
  a unit whose bytes do not hash to its index's by-name key (a flipped byte anywhere in it); an index whose digest does not
  hold; a section cut short. Each is a negative control of the proof (§16.12), each with its own message.
- **Lazy.** One unit is decoded from the dialects, the index and its own section; nothing else of the file is read.
- **The text stays canonical.** The encoding is never the source of truth: a file's text is printable from its bytes at any
  time (`print`), and records, reviews and diffs are of the text.

### 16.8 Units and keys on the flat path (CRS21 (b))

**A unit is a top-level form** (go-whim's unit, measured there: doc/CORE-SURVEY.md, "The program as a graph"), per dialect
(CR6-D7 (a)). As built (the names' rules are CR6-P2, CR6-P3 and CR6-P5):

| dialect | a unit | its name |
|---|---|---|
| the flat dialect (CR2, §10) | one command, one top-level operation: a `core.func` (a declaration or a native), a `core.code`, a `mach.fetch`, a `flat.static` or `flat.static-at`, a `flat.static-alias`, a `flat.data`, a `unit.fn-alias`, a `unit.init`, the `unit.entry` (CR6-P2) | `[KIND & NAME]`: `[:fn "f"]`, `[:native "f"]`, `[:code "f"]`, `[:mcode "f"]`, `[:static N]`, `[:alias N]`, `[:data N OFFSET]`, `[:fnalias "f"]`, `[:init H]`, `[:entry]`; a function by its symbol, a static by its name as the node program writes it (an internal one's `"[TU \"name\"]"`), an anonymous static `["anon" H]` by its data, an undefined object `["at" K]` by its order, an initializer by its text (H, 16 hex digits of a SHA-256) (CR6-P3) |
| the program's link (flat) | `unit.link` | the program's name, `:source {:crop :c :link P}` |
| the structured dialect (CR4a, §11) | a top-level operation: a `unit.tu` (a file: the main file or a header unit) or a `type.layout` (CR6-P5) | `[:tu N KIND KEY]` (the header unit's key or the file's namespace), `[:layout N]` |
| the program's link (CR4a) | `unit.link` | `:source {:crop :c :link P}` |
| a `.core` file | each `(core/unit H)` with the forms after it | its `:source`'s `:unit`, else its `:source` |
| a crop's forms (`jdk/`, `tamago/`, musl's forms, any `.ae`) | a top-level form | `[HEAD NAME]` (`[defclass Foo]`, `[go/func F]`, `[ns arbace.x]`), `[HEAD]` when its second member is not an atom (CR6-P10) |

A name met twice in a program or a file is taken again as `[NAME K]`, K its occurrence (2, 3, ...).

A program, a file or a translation unit is then a sequence of units: its text is the units' texts one after the other, each
beginning with its `(core/unit H)` header (§2), and its encoded file has one unit section per unit. Units refer to each other
by name, never by id or position (§6 already says "another unit's operation is named by its symbol, never by an id").

**Two facts measured** (§16.9) say what a flat unit must not hold for its key to survive an edit elsewhere: CR2's program-wide
ids given in creation order, and its locations, absolute lines of the node text, change every unit after an edit (11 of the
sample's 17 units for one function's two operations more); and the link's indices `:fn N`, `:static N` change every unit that
names a function or a static after one is inserted. Units keyed by their own bytes need ids of their own (CR6-D8), locations
relative to the unit (CR6-D4) and references by name (CR6-D7).

**The keys** (CR6-D9 and CR6-D10, the recommendation):

- **The by-name key** of a unit is the SHA-256 of `"arbace-unit 1\n"` and its unit section's bytes (§16.2: its table, its
  dialects and their versions, its header, forms, relative positions and layer). It moves exactly when the unit's own forms
  move. It names other units by name, so it does not move when they do (go-whim's nominal key: one struct member deleted moved
  72 forms by name against 1,149 by content).
- **The content key** is the SHA-256 of the by-name key and the content keys of the units it names, in their names' order. A
  cycle of units (mutual recursion, structs that point at each other) is hashed as one: its members' by-name keys in name order,
  one hash, each member's content key that hash and its name (Unison's and go-whim's scheme; names order the members, so no
  colour refinement is needed). It moves when anything the unit depends on moves.
- **Each stage declares which key its output depends on**, go-whim's rule: by name when the stage reads only the unit (the
  raising, the printing, the lowering to the node program by name, CR3's compiler of one function whose calls name their callee),
  by content when it reads what the unit names (a layout, an inlining, a type a call needs). Choosing wrong is either slow or
  unsound, so each declaration has its check: a stage declared by name, given a unit beside a changed unit it names, must give
  the same output (a stage that reads the named unit gives another, and the check names it wrong).

**The flat path as built** (`arbace.kernel.units`, CR6-D7 (a), D8 (a)). `split` takes a raised flat unit (`arbace.kernel.c/raise`,
one a program) and gives its units, one a command in the program's order, and its link unit:

- each unit's header `{:next-id N :source {:crop :c :unit NAME}}`, its ids from 1 in creation order (`k/id-items`' order, so a
  unit's ids are what `k/assign-ids` gives it), its location `(file-loc "" 1 1)`, line 1 of its own text (CR6-P7);
- every reference by name: a function's `:fn` (`core.func`, `core.code`, `mach.fetch`, `core.call`, `core.fn-ref`, `unit.fn-alias`'s
  `:fn` and `:to`, `unit.entry`'s `:fn` and `:start`) and a static's `:static` (`flat.static`, `flat.static-at`, `flat.data`,
  `flat.global`, `flat.static-alias`'s `:static` and `:of`) its name, not its index;
- the link unit `(core/unit {:next-id 2 :source {:crop :c :link P}})` with one `(op [] unit.link [] :attrs {:fns [NAME ...]
  :statics [NAME ...]} :id 1)`: the functions' names in index order from 0, the statics' from 1. It records the statics'
  numbering because the node program does not give statics their indices in its text's order (`at` commands come late).

`link` is `split`'s inverse: the units in order, each name its index, each unit's ids after the ones before it, each command's
location its line of `P.nodes`, the header `{:next-id N :source {:crop :c :nodes P}}`. **Linked, the units are the raised unit
byte for byte**, so the node program stays byte for byte: CR3's loader and compiler (`go/arbace/coreflat`,
`arbace.kernel.flatc`) take the linked unit unchanged, the names resolved to indices at the link (CR6-P4). A text of units is
their texts one after the other (`k/read-units`; `k/check-text` takes one; `test/core/kernel/c-sample-units.core` is
c-sample's units).

**CR4a as built.** `split-top` gives a structured program's top-level operations as units the same way (ids from 1; no
references by id between them; records and objects keep their program-wide numbers, `(d/rec N)`, `(d/obj N)`, CR6-P5), and its
link unit `unit.link {:units [NAME ...]}` their order; `link-top` gives the program back, byte for byte.

**CR4a's judge per program** (`arbace.kernel.units/judge-top`, branch cr6-cr4a-1217): a program's raised unit split per
top-level operation; every unit a kernel unit; the units' text read back the same units and printed again the same bytes; the
units and their link encoded to one `.aeb` (in memory: no file is written, CR6-P12) and decoded, each section checked against
its by-name key and the index against its digest, to the same forms; **the decoded units linked by `link-top` to the program's
unit, printed byte for byte**. `bin/core-kernel cstruct --units`, `cstruct-musl --units` and `cstruct-sample --units` run it on
every program that passes its own judges (`arbace.kernel.cstruct/units-judged`, CR6-P11): a failing or missing split makes the
program's row fail (`units: WHY`), a program that does not pass keeps its verdict, and the census sums `:units-units`,
`:units-aeb`, `:units-text` and `:units-ms` over the passing rows. Its controls (`top-controls`, in `bin/core-kernel units` and
`cstruct-sample --units`): a unit dropped from the decoded units ("which no unit is"), a byte of a unit's section changed in the
`.aeb` ("do not hash to its by-name key"), the link's first and last units swapped ("the decoded units linked, printed, other
bytes"), each a failing judge; and in `cstruct-sample --units` the wiring's own, c-sample judged whole with a unit dropped, a
failing row `units: ...`. CR4a's units name no other unit (records and objects are numbers, CR6-P5), so their content keys are
their own.

**How a rebuild finds its units.** A stage S with the key of its own code K(S) keeps a store from `(S, K(S), key(U))` to its
output for U (CR6-P8 for where). Given a program's index, S looks every unit up,
rebuilds those missing, and runs its whole-program step (the link, which numbers functions and statics, the program's order of
`unit.init`) over the outputs. A change to one unit then rebuilds that unit and, for the stages keyed by content, the units that
name it; the link runs again (its time is phase 2's to measure). On the C path the reader and the checker run per translation
unit (the checker's scope); the stages after them (CR4a's raising, its lowering, the builder's fragment item `build-fn`, CR3,
CR4b, c2r) run per unit. The builder already has the shape: `arbace.c.build/unit-fragment` gives a translation unit's items with
placeholders, `?fN` and `?sN`, resolved by name at `link-text`, and musl's forms and fragments are kept by key (`arbace.c.musl`,
`.tmp/shared/ci-musl-forms`).

As built, the stage is `flat-lower`, the lowering of one flat unit to its node command (`arbace.kernel.c/lower-command`, its
references still names); K(S) is the SHA-256 of `arbace/kernel.ae`, `arbace/kernel/c.ae`, `arbace/kernel/units.ae` and
`arbace/kernel/enc.ae`; the store is `STORE/flat-lower/K(S)/KEY.edn`, one command a file; the link numbers the names
(`link-commands`) and prints the program (`arbace.kernel.c/program-text`). The keys come from the program's `.aeb` index when
it is held encoded, else from each unit's section (an encoding a unit). Nothing of it reaches the gate's planner (CR6-D11 (a)).

**The content key as built**: the strongly connected components of the reference graph (Tarjan's, iterative), each component
hashed once as SHA-256 of `"arbace-scc 1\n"`, its members' names and by-name keys in name order, and the names and content keys
of the units outside it that its members name, in name order; a member's content key the SHA-256 of `"arbace-content 1\n"`,
that hash and its name. A unit naming a unit its file does not hold has none (flags' bit 0 clear). A flat unit names the units
of the functions and statics it names (their declarations, code, aliases and data); the link unit names every unit.

**What a key is not**: an identity. The ids are (§6); a key is computed at a stage's end, as a cache's key (CRS21's ruling).

### 16.9 Measured (2026-12-17, this host, stage 0, light runs)

All on stage 0 at `/root/arbace-mac/.tmp/worktrees/q620/target/seed/arm64/arbace`, one thread, `GOMEMLIMIT=3GiB`, under
`ulimit -v` 4 to 6 GiB, beside other agents' work; times from the runs' own clocks (`System/nanoTime`, `/usr/bin/time`). The
scripts: `test/core/enc_measure.ae` (§16.10).

**The trees and today's reader** (every `.ae` file; the reader is the Clojure reader of stage 0, compiled, with a
`LineNumberingPushbackReader`, timed on the text already in memory; 06:26-06:27 UTC):

| tree | files | bytes | top-level forms | nodes | read | read speed | the run's wall, peak |
|---|---:|---:|---:|---:|---:|---:|---|
| `jdk/forms` | 4,483 | 38,506,743 | 16,176 | 3,099,915 | 8.50 s | 4.5 MB/s | 39 s, 1.66 GB |
| `jdk/javac` | 2,512 | 18,598,268 | 9,093 | 1,595,674 | 3.82 s | 4.9 MB/s | 18 s, 1.19 GB |
| `jdk/ocaml` | 64 | 605,223 | 217 | 80,483 | 0.15 s | 4.0 MB/s | 1 s, 0.66 GB |
| `tamago/goroot` | 2,152 | 30,697,101 | 34,576 | 2,445,190 | 7.29 s | 4.2 MB/s | 31 s, 1.42 GB |
| `tamago/cmd` | 758 | 29,781,239 | 19,118 | 3,203,118 | 7.23 s | 4.1 MB/s | 32 s, 1.46 GB |
| musl's forms (`.tmp/shared/ci-musl-forms/7c2eecb9…`, `.ae`) | 1,833 | 8,376,334 | 71,297 | 1,078,428 | 2.63 s | 3.2 MB/s | 14 s, 0.87 GB |
| `test/core/kernel/*.core` | 6 | 43,287 | 34 | 7,296 | 0.04 s | | |
| **all** | **11,808** | **126,608,195** | | **11,510,104** | **29.7 s** | 4.3 MB/s | |

A node is a collection or an atom; the counts are one walk's. No file fails to read. "C's corpora's core forms" are not
committed: CR2's run (`bin/core-kernel c`) makes them in memory and keeps only its rows, CR3's (`bin/core-kernel flat`) keeps each
program's unit in `.tmp/core-kernel/flat/`, and this host holds none; the flat programs below stand in for them.

**The string table.** Symbols, keywords and strings are 2.50 million of `jdk/forms`' atoms; distinct within each file, 23.3% of
them; distinct over the tree, 6.3%. `jdk/javac` 21.0% and 5.8%, `jdk/ocaml` 16.7% and 7.3%, `tamago/goroot` 17.2% and 6.3%,
`tamago/cmd` 10.0% and 4.5%, musl 19.9% and 1.7%.

**What back-references would find**, in nodes: a subtree met before in the scope (positions left out of the identity, the rest
of the metadata in it), of two nodes or more, elided whole:

| tree | within a top-level form | within a file | within the tree |
|---|---:|---:|---:|
| `jdk/forms` | 22.0% | 22.0% | 39.4% |
| `jdk/javac` | 23.1% | 23.1% | 38.3% |
| `jdk/ocaml` | 25.5% | 25.5% | 32.9% |
| `tamago/goroot` | 13.4% | 26.8% | 37.0% |
| `tamago/cmd` | 36.1% | 56.3% | 61.6% |
| musl's forms | 9.0% | 33.6% | 74.1% |
| the core samples | 27.6% | 32.7% | 36.7% |

In bytes (the prototype's encoding with a back-reference, a tag and the varint index, for every subtree of 4 bytes or more met
before; the first 100 files of each 10% sample): `jdk/forms` 11.9% fewer bytes within a top-level form, 11.9% within a file;
`tamago/goroot` 6.6% and 13.3%; `tamago/cmd` 11.6% and 18.9%; musl 3.4% and 21.2%; the core samples 17.6% and 20.5%;
`c-sample.core` alone 21.2% and 24.9% (17,120 bytes to 13,494 and 12,865). Musl's sharing is across a file's top-level forms
(its header units' declarations repeat); within a unit it is small. A threshold of 8 bytes saves a little less (`jdk/forms`
10.9%, `tamago/cmd` 8.2% within a form).

**Sizes and read speed against the text** (every tenth file; the prototype, no back-references, no layer; decoded by the
prototype, evaluated `.ae` on stage 0, against stage 0's compiled reader):

| sample | text | positions as metadata | tree, positions apart | positions section | tree + positions | read | decode (evaluated) |
|---|---:|---:|---:|---:|---:|---:|---:|
| `jdk/forms`, 449 files | 3,824,202 | 3,319,022 (86.8%) | 1,981,796 | 170,672 (85,022) | 56.3% | 631 ms | 882 ms |
| `tamago/goroot`, 216 | 2,799,707 | 2,222,719 (79.4%) | 1,350,344 | 121,710 (57,752) | 52.6% | 510 ms | 604 ms |
| `tamago/cmd`, 76 | 1,064,556 | 1,188,387 (111.6%) | 620,080 | 75,451 (37,225) | 65.3% | 226 ms | 331 ms |
| musl, 184 | 986,861 | 1,370,857 (138.9%) | 757,264 | 84,803 (39,462) | 85.3% | 260 ms | 478 ms |

Positions are the reader's `{:line L :column C}` on every list: kept as metadata they are as large as the rest (musl's forms
grow to 139% of the text), kept apart and delta-coded they are 2 bytes a position (CR6-D4). Tag 18 would add a byte a position
(2.2% of `jdk/forms`' text). Musl's forms hold the least to share inside a form and the most outside it (the header units'
declarations repeat in every file), so they gain least from unit-local back-references. **The layer**, estimated over the same
samples (a scan of the text as the reader's lexer splits it; a whitespace or comment run other than "" and " " recorded as a
skip and an index into a table of the distinct runs): `jdk/forms` 5.4% of the text, `tamago/goroot` 14.2%, `tamago/cmd` 20.3%
(Go's comments are kept in the forms' text), musl 2.4%; the spellings (`0x7fffffff`, `\0`, `^:public`) not yet counted.

**The flat dialect** (19 whole programs, musl linked, CR5's flat units from `cr5-direct` at 4590003c5, `.tmp/d/r12/nodes`, every
third by size; copied; 06:32-06:38 UTC): 91,834,628 bytes of text, 51,464 top-level operations. The kernel's reader 25.99 s
(3.5 MB/s); the prototype's encoding 43,015,792 bytes (46.8% of the text) with one table a program, 44,277,749 (+2.9%) with
one table a unit (CR6-D2); its decode 51.2 s (2.0 times the read, evaluated). **Units keyed by their text as it stands: 51,464
distinct of 51,464. Normalized** (ids from 1 in each unit, `:loc` out, `:fn` and `:static` replaced by names, anonymous
statics named by their data): **1,567 distinct (3.0%)**, every reference resolved. The other programs' musl functions become
the same units. Normalizing took 17.1 s; the keys' 120.7 s were two canonical prints (`pr-data`, evaluated) per unit, not the
SHA-256: a key over the unit's encoded bytes needs no print. The run: 358.6 s, peak 1.93 GB.

**One edit, which units move** (c-sample.nodes edited as the builder would give it, raised by `arbace.kernel.c/raise`, 17 units):

| edit | units | moved, as they stand | moved, normalized |
|---|---:|---:|---:|
| e1: `twice`'s constant `2` made `(1 + 1)`, two operations more | 17 | 11 | 1 |
| e2: a static added before the first function (a new index) | 18 | 14 | 1 (the new one) |
| e3: two statics' link indices swapped | 17 | 5 | 0 |

**go-whim's figures, for scale** (its doc/GRAPH.md at 80c49bf53cd6, not rerun): its Lisp with ids three times the C's bytes; EDN
with tagged ids 1.5 times the Lisp and 1.8 times slower to read; a store of top-level units by their bytes 10.3% of the
snapshots; units distinct across 103 stored versions 2.7% (16,033 of 603,707). Today's reader at 3-5 MB/s is go-whim's Lisp
reader's order of magnitude (6.4 MB in 39 ms there is 160 MB/s in Go; stage 0's reader runs translated Java, `LispReader`
through j2g).

**Not measured here, for the main host** (§16.12): the encoding's speed compiled (in the executable or in Go), the whole C
corpora's flat units, a rebuild's time per unit.

### 16.10 The encoder (built: `arbace/kernel/enc.ae`, `arbace/kernel/units.ae`, `bin/core-kernel enc`, `units`)

Phase 2 (2026-12-17, branch cr6-p2-1217). `arbace.kernel.enc` holds the container: §16.3's varints, §16.4's table, §16.5's tags
0 to 19 with back-references and positions, the layer, a unit's section (`encode-unit`, `decode-unit`), the keys (`by-name-key`,
`content-keys`), the file (`encode-file`, `read-file-index`, `decode-entry`: one unit decoded from the index alone,
`decode-file`), a text's units (`text-units`) and the judge `difference` (kind, value and metadata at every depth, doubles by
bits, decimals by scale, an int apart from a long). It needs nothing but `arbace.kernel`. `arbace.kernel.units` holds §16.8's
flat and CR4a units, the store and the judges. The verbs:

- `bin/core-kernel enc` (`check`, also the default run's): the samples of `test/core/kernel/*.core` and three crop files (a
  `jdk/forms` class with comments and spellings, a small one, a Go file), each text → `.aeb` → text byte for byte, forms → bytes
  → forms the same, bytes → forms → bytes the same; the registry (§16.6) and its control; edge texts, a back-reference (a subtree
  written once, referenced twice, one object decoded), positions; eleven varints; the negative controls of §16.12, each
  refused with its own message (those with a stub not refused when their check is stubbed, `*stub*`), and phase 1's controls
  of the table (a text cut short, a string index past the table, a surrogate pair as two halves, a count past the data). 59
  checks.
- `bin/core-kernel enc roundtrip FILE|@LIST...`, `encode FILE OUT.aeb`, `print FILE.aeb`, `verify FILE.aeb...`, `index FILE.aeb`,
  `dialects`.
- `bin/core-kernel units` (`sample`, also the default run's): c-sample split, its units' text `c-sample-units.core` byte for
  byte, linked back, encoded and decoded, lowered per unit and linked to `c-sample.nodes` byte for byte; one edit (twice's
  constant) moving one unit by name; c-sample's C raised by CR4a and judged per unit (`judge-top`); eight controls (four of
  the flat path's, four of CR4a's).
  `units programs DIR...` judges every raised `CORE` with its `NODES` the same way; `units rebuild CORE NODES [STORE]` measures
  the store; `units split CORE`, `units link UNITS`.
- `bin/core-kernel c --units` (the env `CORE_KERNEL_UNITS=1`): each program CR2 passes also judged as `units programs` judges
  it, inside the corpus run.
- `test/core/enc_measure.ae` (namespace `core.enc-measure`): §16.9's measurements, for larger inputs.

The encoder is `.ae`, evaluated on stage 0; Go forms only when CR10 measures the pipe's cost (CR6-D12 (c)).

### 16.11 Decisions for the user (CR6-D1 to CR6-D13)

**Ruled: each as recommended (the user, 2026-12-17)**: D1 (a), D2 (b), D3 (a), D4 (b), D5 (a), D6 (a), D7 (a), D8 (a), D9 (a),
D10 (a), D11 (a), D12 (c), D13 (a). The blocks stay as they were put.

**DECISION CR6-D1: what "text ↔ binary byte for byte" means for the crops' forms trees.** A core unit's text is canonical and
needs nothing more. `jdk/`, `tamago/` and musl's forms were written by their crops' printers, not by a printer of forms: the
reader loses `0x7fffffff` (a long), `\0`, `^:public ^:static` (one map), the comments and the spacing.
- (a) **A layer section per unit** (MLIR's layer): the whitespace and comment runs that differ from a forms printer's default,
  the spellings of numbers and characters, the reader's shorthands (`^:k`, `'x`, `@x`, `#'x`, metadata's order); a printer that
  takes forms and layer gives the text byte for byte. Measured: 2.4% to 20.3% of the text for the runs (§16.9). A decoder that
  wants forms skips the layer.
- (b) Byte for byte for canonical texts only (core units); over the crops' trees the proof is forms → bytes → forms equal (with
  metadata and positions) and bytes → forms → bytes equal, which the prototype already shows on every file.
- (c) Canonical printers for the crops' forms first (repr/java's and repr/go's output re-printed canonically and committed
  that way), then (b) is byte for byte.
- *Recommended: (a).* It is the ruling's letter ("text ↔ binary byte for byte" over every committed forms tree), it keeps the
  trees as their crops print them (no record moves, rule 1), and CR10's attached readers will carry a crop's text through a pipe
  the same way. (b) is a weaker proof; (c) moves `jdk/` and `tamago/`, whose bytes the gate's keys and `bin/jrt-convert verify`
  hold.

**DECISION CR6-D2: the string table's scope.**
- (a) One table a file (MLIR's): smallest; a unit's bytes then depend on the file, so its key needs a re-encoding or the text.
- (b) **One table a unit**: a unit's section is self-contained, copied between files and stores as it is, its key the hash of
  its bytes. Measured: +2.9% bytes over 19 flat programs (44.28 against 43.02 MB).
- (c) (b) with a dialect's vocabulary preloaded (its operations' names and attribute keys, versioned with the dialect, §16.6):
  smaller than (b), the vocabulary in every reader.
- *Recommended: (b)*, (c) when a measurement shows the vocabulary's share worth it.

**DECISION CR6-D3: back-references.**
- (a) **Every repeated subtree of a unit** whose encoding is 4 bytes or more, by value with its metadata (hash-consing in the
  encoder), numbered in the order completed; the decoder gives the same object for each reference, so decoding gives structural
  sharing in memory, CRS21 (c)'s, at no cost. Measured: 3.4% to 21.2% fewer bytes within a form (§16.9).
- (b) MLIR's: a unit's table of attribute and type values (`:attrs`, `:type`, `:loc`), the operations naming them by index;
  meaningful for core units only, not for crop forms.
- (c) None in the first version.
- (d) Back-references across units of a file: 12% to 21% where (a) gives 3% to 12% on crop forms, but units stop being
  self-contained (CR6-D2).
- *Recommended: (a)*, unit-local: one rule for every dialect, the keys stay per unit.

**DECISION CR6-D4: positions and locations.**
- (a) As the reader's metadata, inline: 82% to 139% of the text over every file (§16.12), 79% to 139% in §16.9's samples.
- (b) **A positions section per unit**: the reader's `:line` and `:column` taken out of the metadata, delta-coded in pre-order,
  each positioned value marked by tag 18; lines relative to the unit's base line (the index's `base-line`), the kernel's own
  `:loc (file-loc F L C)` lines too. A unit moved in its file keeps its bytes and its keys; a stage whose output holds absolute
  lines takes the base at its link. 2 bytes a position, a byte a mark.
- (c) Positions left out of the encoding: refused by the ruling ("positions carried as the Clojure reader has them").
- *Recommended: (b).*

**DECISION CR6-D5: the byte layout's other choices.**
- (a) **One generic value grammar** (§16.5) for every dialect and every crop's forms: one encoder, one decoder; an operation is a
  list like any other.
- (b) A record per kernel operation, MLIR's mask: the parts present as bits, the name as an index into the unit's operation
  names, `:id` as a delta from the operation before. Fewer bytes for core units (the keywords `:attrs`, `:type`, `:id` are three
  bytes each today, before back-references), a second grammar to keep.
- With either: the magic `AE 0xEF B`, a container version, MLIR's section framing without alignment, little-endian fixed
  fields, maps and sets in the kernel printer's order (the bytes a function of the value), a decoder that refuses members out
  of that order (one encoding a value, so a key cannot be forged by reordering).
- *Recommended: (a)* now; (b) as a later container version if the flat path's sizes ask for it.

**DECISION CR6-D6: where a dialect's version comes from.**
- (a) **An integer in the dialect's table** (`:version 1` in `test/core/flat.edn`, `cstruct.edn`; a crop's in its repr), raised
  by hand on a change that alters what a unit means; a check records the table's SHA-256 beside its version, so a changed table
  with the same version fails the gate's check.
- (b) The table's hash as the version: automatic, but any edit of the table (a comment, a new operation) refuses every encoded
  file and moves every key.
- *Recommended: (a).*

**DECISION CR6-D7: the unit on the flat path.**
- (a) **A top-level form, per dialect as §16.8's table**; CR2's flat dialect names functions and statics by name (anonymous
  statics by their data, internal names by their translation unit's name), the link's indices given when the units are lowered
  to the node program (`link-text` already numbers by name), so the node program stays byte for byte. Measured: 1,567 distinct
  units of 51,464 over 19 programs, every reference resolved; one edit moves one unit.
- (b) CR2's linked program stays one unit (§10.1's rule); units only in the structured dialect (CR4a) and in the builder's
  fragments, the flat program made again by the link. CR2 and CR3 do not change; CR3's compiler gets no per-unit cache.
- (c) CR2's units with the link's indices as they stand: one edit moves most of the program (11 of 17; 51,464 distinct of 51,464).
- *Recommended: (a).* It is the ruling's unit ("one C function, one global") on the path the plan names, and the measurements
  show it holds. It changes CR2's representation of references (and CR3's loader, which resolves names to indices once).

**DECISION CR6-D8: ids across units.**
- (a) **One id space a unit, the unit a top-level form**: §6's rule at the new granularity. Each unit's header has its own
  `:next-id`; an operation of another unit is named by (unit name, id) where provenance needs it (`:from [UNIT N]`); an import
  gives each unit its ids from 1. §6's "no unit is split before D3" is answered: units are made per form by the import, not
  split from a program's unit; CR2's one-unit records are replaced, not succeeded.
- (b) One id space a program, the encoding storing a unit's ids relative to its smallest (a fresh import shifts them
  uniformly); a program's `:next-id` shared by its units, so two passes over two units must take ids from one counter.
- (c) As now (program-wide, absolute): keys move with every insertion before them.
- *Recommended: (a)*: go-whim's ids are per graph, its keys per unit; (a) makes a unit's bytes its own.

**DECISION CR6-D9: the hash for keys.**
- (a) **SHA-256**: Go's standard library (`crypto/sha256`, the arm64 SHA-2 instructions), the hash of every pin and gate key in
  this repository, go-whim's.
- (b) BLAKE3: faster on long inputs, not in Go's standard library (vendored, a license more).
- (c) A non-cryptographic hash (xxh3, FNV): fast, but a store shared by hosts and clean runs wants keys no one can make collide.
- *Recommended: (a).*

**DECISION CR6-D10: what the keys cover.**
- (a) **Both keys of §16.8**: the by-name key over the unit's section (its bytes, with its dialects' versions), the content key a
  hash over the reference graph with cycles as one; each stage declares the key it uses.
- (b) The by-name key only, the content key when a stage first needs it.
- (c) Per-node content hashes (Unison's identity): go-whim built it and kept it as a measurement only (175 ms a version, a fifth
  of the program re-identified by one struct member).
- *Recommended: (a).* The content key is one hash a unit once the by-name keys exist; a stage that needs it should not wait.

**DECISION CR6-D11: how keys reach the gate's planner.**
- (a) **Not in this stage**: the planner keys steps by their declared inputs as now; the per-unit stores live in the tools (a
  step that runs again finds its units in the store and is fast, not skipped). The store is keyed by the stage's code, so a pass
  of the gate never depends on a stale unit.
- (b) Unit manifests as declared inputs (`:inputs [:units ...]`), the planner skipping a step whose units' keys all passed.
- (c) GDS27's direction: the hosts keyed by the compiled units they load (`bin/gate-unit-keys` measures it per namespace).
- *Recommended: (a)* now, (c) with the definition-hash survey after the tag (doc/core/PLAN.md §5.1), which takes c2j's units.

**DECISION CR6-D12: where the encoder and decoder live.**
- (a) **`.ae` in `arbace/kernel/enc.ae`**, evaluated on stage 0 now, compiled into the executable when a stage embeds the kernel
  (CR10 needs it in every crop program). Measured evaluated: decode 1.2 to 1.8 times stage 0's compiled reader on crop forms
  without positions, 2.0 times on flat units.
- (b) Go forms in `go/arbace/` (a package as `go/arbace/coreflat` is), building the runtime's values directly: the fastest; a
  second implementation of the grammar.
- (c) (a) as the reference and the proof's judge, (b) when CR10 measures the pipe's cost, judged byte for byte against (a).
- *Recommended: (c)*, (b)'s half only when measured necessary.

**DECISION CR6-D13: the file extension.**
- (a) **`.aeb`** for every encoded forms file (the dialects section says what it holds).
- (b) `.coreb` for core units, `.aeb` for crops' forms.
- (c) `.aef`.
- *Recommended: (a).*

### 16.12 The proof (phase 2) and the main host's runs

Phase 2 builds the decisions as ruled, then proves at its head:

1. **Text ↔ binary byte for byte** over every committed forms tree (`jdk/`, `tamago/`, musl's forms) and over C's corpora's core
   forms (the flat units of `bin/core-kernel c`'s programs and the structured units of `cstruct`, encoded in the run beside the
   judges they have): text → bytes → text the same bytes, bytes → forms → bytes the same bytes.
2. **The negative controls**: a flipped byte (in a unit: its key; in the index: its digest), a truncated section, an unknown
   dialect version, an unknown tag, a back-reference out of range, members out of order; each refused with its own message,
   and each not refused when its check is stubbed (§8's practice).
3. **One unit changed rebuilds that unit alone**, measured on a corpus program: units rebuilt, time, against the whole
   program's rebuild; by name and by content.
4. **Sizes and read speed** against the text, every tree, with the bounds of rule 4 (time, peak).

The phase 1 run recorded here (`bin/core-kernel enc roundtrip`, every file of the six trees, forms → bytes → forms):

| tree | files | text | encoded (positions as metadata) | read | encode | decode | wall, peak |
|---|---:|---:|---:|---:|---:|---:|---|
| `jdk/forms` | 4,483 | 38,506,743 | 32,514,710 (84.4%) | 10.2 s | 43.1 s | 30.8 s | 153 s, 0.80 GB |
| `jdk/javac` | 2,512 | 18,598,268 | 16,749,508 (90.1%) | 4.3 s | 19.7 s | 14.0 s | 71 s, 0.80 GB |
| `jdk/ocaml` | 64 | 605,223 | 709,532 (117.2%) | 0.2 s | 1.0 s | 0.6 s | 4 s, 0.77 GB |
| `tamago/goroot` | 2,152 | 30,697,101 | 25,234,845 (82.2%) | 5.9 s | 22.9 s | 16.6 s | 82 s, 1.01 GB |
| `tamago/cmd` | 758 | 29,781,239 | 30,007,439 (100.8%) | 5.8 s | 26.8 s | 19.4 s | 95 s, 1.51 GB |
| musl's forms | 1,833 | 8,376,334 | 11,680,312 (139.4%) | 2.4 s | 11.9 s | 8.1 s | 41 s, 0.79 GB |
| **all** | **11,802** | **126,564,908** | **116,896,346 (92.4%)** | **28.7 s** | **125.4 s** | **89.5 s** | |

2026-12-17 06:46:23 to 06:53:50 UTC, one process a batch of files, one thread, beside other agents (a load of 13 to 17 on 8
cores). **Every file passes**: its forms decoded the same, positions and metadata included, and encoded again the same bytes.
The run before it (06:42) failed two files of `jdk/forms`, `sun/nio/cs/EUC_TWMapping.ae` and `GB18030.ae`, whose strings hold
unpaired surrogates: §16.4's WTF-8 is the fix, and the check's texts and its control hold it. Positions as metadata, the
prototype's form, make the bytes 82% to 139% of the text; §16.9's samples give 53% to 85% with positions apart (CR6-D4). The
evaluated decoder takes 3.1 times the compiled reader here, positions included (each `{:line :column}` map a metadata value).

**Phase 2's proof** (branch cr6-p2-1217; this host, stage 0, evaluated `.ae`, two processes at a time beside other agents'
work; times from `date -u` and the runs' clocks).

1. **Text ↔ binary byte for byte, every committed forms tree** (`bin/core-kernel enc roundtrip @LIST`, a run a tree, 2026-12-17
   09:40:59 to 09:47:30 UTC): each file's text split into its units, each unit's layer taken against its printer, encoded to an
   `.aeb`, decoded to the same forms (positions and metadata included), **printed back to the file's text byte for byte**, and
   encoded again to the same bytes.

| tree | files | units | with a layer | text | `.aeb` | layers | read | layer | encode | decode | print | wall, peak |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `jdk/forms` | 4,483 | 16,176 | 12,060 | 38,506,743 | 26,779,423 (69.5%) | 1,626,949 | 18.9 s | 35.3 s | 48.5 s | 16.9 s | 21.2 s | 193 s, 0.87 GB |
| `jdk/javac` | 2,512 | 9,093 | 6,763 | 18,598,268 | 12,677,807 (68.2%) | 767,327 | 9.8 s | 18.4 s | 25.0 s | 8.8 s | 11.1 s | 100 s, 0.86 GB |
| `jdk/ocaml` | 64 | 217 | 154 | 605,223 | 515,564 (85.2%) | 20,179 | 0.4 s | 0.8 s | 1.1 s | 0.4 s | 0.5 s | 5 s, 0.79 GB |
| `tamago/goroot` | 2,152 | 34,576 | 31,496 | 30,697,101 | 32,023,211 (104.3%) | 1,829,631 | 14.6 s | 43.8 s | 42.5 s | 17.4 s | 17.5 s | 188 s, 1.25 GB |
| `tamago/cmd` | 758 | 19,118 | 17,825 | 29,781,239 | 25,665,152 (86.2%) | 1,306,328 | 17.2 s | 34.0 s | 48.0 s | 18.1 s | 21.8 s | 198 s, 1.86 GB |
| musl's forms | 1,833 | 71,297 | 7,194 | 8,376,334 | 17,944,388 (214.2%) | 151,544 | 6.7 s | 7.1 s | 25.1 s | 11.0 s | 5.4 s | 86 s, 0.91 GB |
| **all** | **11,802** | **150,477** | **75,492** | **126,564,908** | **115,605,545 (91.3%)** | **5,701,958 (4.5%)** | **67.6 s** | **139.3 s** | **190.2 s** | **72.6 s** | **77.5 s** | |

   **Every file passes.** The layers are 4.5% of the text (§16.9 estimated 2.4% to 20.3% for the gaps alone; the printer's own
   gaps are defaults, so most of a file's spacing costs nothing). Phase 1's 92.4% with positions as metadata is now 91.3% with
   positions apart, back-references, keys, names and layers in: the per-unit costs (a table, a 64-byte pair of keys and a name
   a unit, CR6-P9) are what keep musl's forms (71,297 units of 117 bytes of text on average) at 214% and `tamago/goroot`'s
   34,576 at 104%; trees of larger units are at 68% to 86%. The evaluated decoder reads the bytes in 1.07 times the compiled
   reader's time for the text (72.6 s against 67.6 s); the time is the layer's and the encoder's.
2. **The flat path's units, C's corpus programs** (`bin/core-kernel units programs`, the 56 programs of CR5's run `r12`,
   `cr5-direct/.tmp/d/r12/nodes`, every program's raised flat unit with its node text, two processes, 09:14:53 to 09:40:51 UTC):
   **56 of 56 pass**: split into 150,403 units (2,686 a program on average), every unit a kernel unit, linked back to the raised
   unit byte for byte, the units' text read back the same units and printed again the same bytes, an `.aeb` of them decoded to the
   same forms and encoded again to the same bytes, and **lowered unit by unit and linked to the node text byte for byte**.
   267,996,567 bytes of raised text, 273,451,447 of units' text (+2.0%: a header a unit), 133,034,556 bytes of `.aeb` (49.6% of
   the raised text); 3,073 s of process time, 55 s a program. C's corpora's own runs are the main host's (below).
3. **The negative controls** (`bin/core-kernel enc`, `units`): a flipped byte in a unit (refused by its key: "unit U's bytes do
   not hash to its by-name key"), in the index and in the digest (refused by the digest: "the index's digest does not hold"), a
   truncated section ("section 2 of N bytes runs past the data"), an unknown dialect version and an unknown dialect, a map's and
   a set's members out of order, an unknown tag, a back-reference out of range, positions left over, trailing bytes, an unknown
   section, an unknown container version, a changed dialect table with its version unchanged: **each refused with its own
   message**, and the key's, the digest's, the dialects' and the order's controls **not refused with their check stubbed**
   (`*stub*`). On the units: a name the link does not number, a unit dropped, two units' ids overlapping, a stale store entry,
   CR4a's unit missing from the link and a unit outside it: each refused.
4. **One unit changed rebuilds that unit alone** (`bin/core-kernel units rebuild`, `c-O0.run.ptr-sub-unsigned`, 1,612 units,
   09:11:25 UTC): cold, 1,612 lowered in 6.5 s (the keys 4.8 s, the lowering 0.6 s, the link 1.0 s), the node text byte for
   byte; warm, 0 lowered, 4.9 s, the keys' 4.7 s an encoding a unit; one constant of `[:code "start_c11"]` changed, **1 lowered**,
   the node text the changed program's whole lowering byte for byte (0.9 s for the whole). With the keys read from the program's
   `.aeb` index, as a program held encoded gives them: cold 0.7 s, warm 0 lowered in 0.19 s, one unit changed 1 lowered in 0.19 s
   (the lowering's 0.09 s is the store's reads, the link's 0.09 s the numbering and the print). **Keys moved: 1 by name, 9 by
   content**, of 1,613 (the unit and the eight whose content reaches it: the units that name `start_c11`, the link among them). On c-sample (`units` sample): twice's constant 2 made 3 moves 1 unit by name of 17, 6 by content.
5. **Sizes and read speed**: above (1, 2) and §16.9.

The checks at the head (09:47:45 UTC): `bin/core-kernel enc` 59 checks, 0 failed (1.4 s); `check` 7 samples (with
`c-sample-units.core`), 2 pairs, 46 controls, 0 failed (0.4 s); `units` 10 judged, 0 failed (4.1 s); `c-sample` 20 judged, 0
failed (2.3 s); `cstruct-sample` 13 rows, 0 failed (4.4 s).

**CR4a's judge per program, a light slice** (branch cr6-cr4a-1217; this host, two threads; 10:06 to 10:24 UTC):

| run | programs | verdicts | units | units' text | `.aeb` | wall | the judge's own |
|---|---:|---|---:|---:|---:|---:|---:|
| `cstruct --corpus benchmarksgame` | 29 | 29 pass | | | | 149 s, 2.74 GB | |
| `cstruct --corpus benchmarksgame --units` | 29 | 29 pass, the same 35,834 operations | 443 | 10,124,484 | 2,885,221 (28.5%) | 232 s, 2.68 GB | 87.9 s |
| `cstruct-musl 40` (every 40th source) | 34 | 34 pass | | | | 62 s, 1.27 GB | |
| `cstruct-musl --units 40` | 34 | 34 pass, the rows the same (`cstruct-musl.tsv`'s ID, verdict, reason, operations) | 737 | 10,886,366 | 3,370,728 (31.0%) | 138 s, 1.42 GB | |

Every program's judge per unit passes; no verdict moves. A first `--units` run shared `c --units`' variable and ran CR2's flat
judge per unit inside judge 4's linked half too (each program with musl linked, about 55 s a program); it was stopped, and
the flags are now apart (CR6-P11).

**For the main host** (heavy):
- `bin/heavy-lock bin/core-kernel c --record --units`: C's run corpora's flat units, each CR2 passes also split, linked, encoded
  and lowered per unit in the run (about 1.25 to 1.5 h on 4 threads without `--units`, §10.5; `--units` adds about 55 s of one
  thread a program as measured here, so the run's own record without it first is the safer order).
- `bin/heavy-lock bin/core-kernel cstruct --units` and `bin/heavy-lock bin/core-kernel cstruct-musl --units`: CR4a's judge per
  program over the whole corpora and musl's 1,330 sources (below, the slices: about 3 s of one thread a program, 8.7 s a MB of
  units' text; musl's whole run about 50 minutes of one thread more than without, so about 12 minutes on 4).
- The per-unit rebuild over a whole corpus (`bin/core-kernel units rebuild` per program, the store shared, CR6-P8 (b)): the
  share of units another program already lowered.
- After CR6-D12: the encoder's and decoder's speed compiled, which needs a build that embeds `arbace.kernel.enc` (a gate build).

### 16.13 Phase 2's choices: decisions for the user (CR6-P1 to CR6-P10)

Choices the rulings did not settle, met in phase 2. **None is taken**: what is built carries each recommendation, and changes
with the ruling.

**DECISION CR6-P1: an int in the value grammar.** Stage 0's reader gives `:line` and `:column` as `java.lang.Integer`, and the
Go forms hold them outside a position too (`^{:line 28} @labels` read as `{:line 28 :column 5}`, a long and an int).
- (a) **Tag 19, an int** (svarint, its range checked): the forms decode the same, kind for kind (the judge tells an int from a
  long).
- (b) An int encoded as a long: one tag less; the decoded forms differ from the read ones in a kind no printer shows.
- (c) An int as a big integer (tag 4, what phase 1's prototype did unawares): the decoded value prints `28N`'s kind.
- *Recommended and carried: (a).*

**DECISION CR6-P2: a flat unit's extent.**
- (a) **One command a unit**, as the node program's commands are (a function's declaration, its code, a static, each of its data
  pieces apart): one unit one top-level operation; split and link keep the order.
- (b) A function's declaration and its code one unit, a static and its data one (§16.8's phase 1 table): fewer units (17 → 12
  in c-sample), a unit of two or more operations, the link reordering.
- *Recommended and carried: (a).* Its index costs 64 bytes of keys a unit (P9).

**DECISION CR6-P3: names on the flat path.** The node program names what CR2 raises: a function by its symbol, a static by
its name, an internal static by `[TU "name"]` with TU its translation unit's index in link order.
- (a) **The names as the node program gives them**, an anonymous static by 16 hex digits of the SHA-256 of its size, alignment,
  read-only flag and data, an undefined object (`at`) by its order, an initializer by its text with names, a name met again
  `[NAME K]`.
- (b) An internal static by its translation unit's file (§16.8's phase 1 recommendation): stable when a file is inserted
  before it; the node program does not hold the file, so CR2 would raise from the builder's fragments.
- *Recommended and carried: (a)* now, (b) when CR2 raises from the fragments (CR4a's path).

**DECISION CR6-P4: where the names become indices.**
- (a) **At the link, in `arbace.kernel.units`**: the linked unit, byte for byte CR2's, is what CR3's Go loader and compiler take,
  unchanged; the per-unit lowering's commands are numbered by `link-commands`.
- (b) In CR3's loader (`go/arbace/coreflat`): the loader reads the units and the link unit itself; the Go side learns names.
- *Recommended and carried: (a)*, (b) when CR3 runs per unit (its per-function cache).

**DECISION CR6-P5: CR4a's unit.**
- (a) **A top-level operation of the raised program** (a `unit.tu`, a whole file, or a `type.layout`): split and link exact
  today, the header units shared between programs as units.
- (b) A top-level operation of a `unit.tu` (`unit.defn`, `unit.var`, `type.tag`, ...), §16.8's phase 1 table: needs the records'
  and objects' program-wide numbers (`(d/rec N)`, `(d/obj N)`) named first, else one struct inserted moves every unit after it.
- *Recommended and carried: (a)* now, (b) after naming the records.

**DECISION CR6-P6: the dialects' granularity.**
- (a) **A core dialect per operation-name prefix**, `kernel` for the kernel's syntax, `mlir` for any other prefix, a dialect per
  crop's forms; `test/core/dialects.edn` keeps each dialect's versions as `[[V SHA] ...]`, its history.
- (b) One dialect per table (`flat.edn`, `cstruct.edn`): fewer, coarser; an edit to one operation moves both paths' versions.
- *Recommended and carried: (a).* Version 1 is not yet released: phase 2 re-recorded `unit`'s SHA-256 when it added `unit.link`.

**DECISION CR6-P7: lines relative to a unit.**
- (a) **A unit's base line its first position's line** (0 without positions), kept in the index, not in the section; a flat
  unit's command at `(file-loc "" 1 1)`, the link giving it the program's line.
- (b) The base line the unit's first line in the file's text: a unit's positions then depend on the comments before its form.
- *Recommended and carried: (a).*

**DECISION CR6-P8: where the per-unit stores live.**
- (a) **`bin/core-kernel`'s work directory** (`.tmp/core-kernel/units-store` of the checkout running it), a per-run cache.
- (b) The main checkout's `.tmp/` shared by the worktrees (as musl's forms are): the store reused across branches, keyed by the
  stage's code so never stale.
- *Recommended: (b)* when a stage is run by a gate step; carried (a) while only `units rebuild` uses it.

**DECISION CR6-P9: a small unit's overhead.** Each index entry holds a name and 32 or 64 bytes of keys, and each section its own
table: `jdk/forms/javax/script.ae`, 13 one-line forms in 474 bytes, is 2,164 encoded.
- (a) **As is**: one rule; trees of large forms pay little (§16.12).
- (b) Content keys only in a file of units that name each other (flat programs), not in crop forms files, whose units name none.
- (c) Units under a size grouped into one.
- *Recommended and carried: (a)*, (b) if the crop forms' `.aeb`s are stored.

**DECISION CR6-P10: a crop's forms unit and its text.** A unit is a top-level form; its text runs from its first token to the
next unit's first token (the file's first unit from the file's start), so the units' texts are the file's one after the other
and the comments before a form are the form's predecessor's layer.
- (a) **As above**, the whole file one unit `[:file]` when the lexer's count of forms is not the reader's (no file of the trees).
- (b) A form's leading comments its own (the text split at the last newline before its first token).
- *Recommended and carried: (a)*: simpler, exact; (b) if a stage reads a form's comments as its documentation.

**DECISION CR6-P11: how CR4a's judge per program is switched on.**
- (a) **A flag, `--units`, on `cstruct`, `cstruct-musl` and `cstruct-sample`** (the env `CORE_KERNEL_CSTRUCT_UNITS`), apart from
  `c --units` (`CORE_KERNEL_UNITS`): the runs' records and times stay as they were without it; a run with it fails a row whose
  split fails.
- (b) Always on in the cstruct runs: no flag to forget; every run about 1.5 times as long (the benchmarksgame slice: 232 s
  against 149 s).
- (c) One flag for both paths: `cstruct --units` then runs CR2's flat judge per unit inside judge 4's linked half as well, on
  each program linked with musl (about 55 s a program).
- *Recommended and carried: (a)*, (b) once the main host's whole run has measured it.

**DECISION CR6-P12: what CR4a's judge encodes.**
- (a) **One `.aeb` a program, in memory**, its units' sections and its link: the judge's bytes are never written; a store of
  CR4a's units waits for a stage that uses them.
- (b) One `.aeb` a unit: a section per file, the link apart; more files, the same bytes per unit.
- (c) (a) written beside the run's rows (`$work/cstruct/aeb/ID.aeb`): the encoded corpus kept for CR10's readers, its disk the
  units' (about 30% of their text).
- *Recommended and carried: (a).*


## 17. CR10: attachment, a crop's reader and printer over a pipe

CR10 of doc/core/PLAN.md §5, after the user's D3 (2026-12-17): **CRS19 (c)**, readers and printers as separately compiled crop
programs attached as processes that speak CR6's encoded forms over a pipe; (a), the evaluated namespaces in the REPL's own
process, kept for development; (b), compiled into the executable, for the core and its evaluator (doc/CORE-SURVEY.md §4.6).
Queue 681. This section is the protocol (§17.1-§17.7), written before the pilot, then the pilot's record (§17.8 onwards).
**Nothing in a DECISION block (§17.7) is taken**: what is built carries the recommendations, marked with their names.

### 17.1 The parts

- **The server**: a crop program, a process whose entry is `arbace.attach.server` with the crop's name (`-m arbace.attach.server
  c`). It serves one crop's verbs, one request after the other, for as long as its standard input is open. Its standard output
  carries the protocol and nothing else; its standard error is its log.
- **The client**: `arbace.attach` in the REPL's process. `(attach :c)` starts a server and checks its hello; `(detach :c)`
  stops it; `(attached)` lists the attachments; `(request :c REQ)` sends one request and returns its reply's value or throws.
  `arbace.attach/read` routes a crop's read through its attachment when there is one, else runs the crop's reader in process
  (§17.6).
- **Which executable serves** (CR10-A4, ruled (a)): the crop's compiled program when `ARBACE_ATTACH_<CROP>` names one (the
  main host's build, stored by its key, §17.9; `bin/core-kernel attach path CROP` prints the store's program at the checkout's
  key), else the client's own executable (`ARBACE_HOST_EXE`, else `/proc/self/exe`) run with the server's entry: the same
  protocol, the crop's namespaces as that executable loads them (compiled when it embeds them and the checkout's sources are
  the same, else evaluated: `RT.load`'s `toolSource`). No executable embeds the attach layer (CR10-A28 (a), §17.12), so on
  the client's own executable the server's namespaces are the checkout's, evaluated (`ARBACE_PATH`, which the server
  inherits). A compiled program built from other sources than the checkout's is refused at its hello (CR10-A10).

### 17.2 The frames

```
stream  := frame*
frame   := length:u32 (little-endian) aeb:byte{length}        length ≥ 4, at most 2^30; an .aeb file of CR6 (§16.2)
```

Every message is one CR6 `.aeb` file (container 1), its units named as below, its dialects section naming the dialect
`attach` at its version and the crop's forms dialect at its version (`c-forms`, `mlir`; `test/core/dialects.edn`). The length
says where the message ends without parsing it (CR10-A1); the reader of a frame refuses a length out of range and a stream that
ends inside a frame.

### 17.3 The messages (dialect `attach`, version 1)

Each message's first unit holds one map, its head; the units after it hold the large values, so that a crop's forms are units by
CR6's rule (each with its keys) and a reader can decode one without the others (CR10-A5).

| message | from | units |
|---|---|---|
| hello | server, once, first | `[:hello]` `{:protocol 1 :crop :c :verbs [:read :print] :pid N :root ROOT :key K :base B :key-from F}` |
| request | client | `[:request]` `{:id N :verb V ...arguments}`, then the arguments' units (§17.4) |
| reply | server | `[:reply]` `{:id N :status S ...}`, then the value's units (§17.4) |

- `:id` counts the client's requests from 1; a reply answers the request just sent (one request at a time, CR10-A2), and a reply
  whose `:id` is not that request's is refused (`:protocol`).
- `:status :ok`: the verb's value, whole: a reader's error (C's `{:error [...]}`, `{:refused CLASS :message M}`, MLIR's
  `{:error {:line :col :msg}}`, `{:custom ...}`) is a value like its forms, given as the in-process reader gives it.
  `:status :thrown`: the verb threw; `{:message M :class C :data D}`, D the exception's data when it encodes, and the client
  throws `ex-info` with M and D (CR10-A3 for what follows). `:status :unknown-verb`.
- `:key` is the crop's key (`arbace.attach/crop-key`, CR10-A29): one SHA-256 of the crop's sources' key (`source-key`: the
  crop's reader's and printer's sources, `arbace.attach/crop-sources`: the crop's reader, `arbace/attach*`,
  `bin/lib/attach/program.bash`; each file's path and bytes, in path order) and the base's key `:base` (`base-key`,
  bin/lib/version.bash's `arbace_aot_key`, §17.9). `:key-from` says whose: `:build`, a compiled program's own key and base,
  embedded when it was built (CR10-A10 (a)); `:checkout`, any other executable's: the sources' key alone, computed at start from
  the checkout the server reads (`:root`), with no `:base` (no server computes a base: review 813, H1; such a server runs the
  checkout's sources on its own executable, whose base no key names). The client computes the checkout's keys before it starts
  the server (a failure starts none and is refused `:start`, review 813, M1) and refuses at the hello, as a version mismatch, a
  server whose key or root differs (CR10-A9); a `:build` key that differs, or a `:build` hello with no `:base` or another one, is a stale
  program, refused with both keys and both bases (none, for a program built before CR10-A29) and the command that builds the
  current one. `:base` is a key the hello's map gained, the dialect `attach` staying at version 1: an older client ignores it,
  and refuses such a program's key anyway.

### 17.4 A value as units

A map value V of a reply (or a request's argument map) is written as: the head holds V without its `:forms` and `:units`;
V's `:forms` (a vector of forms) is the unit `[:forms]`, its forms that unit's forms; each entry `NAME → U` of V's `:units` (C's
header units) is the unit `[:unit NAME]`, whose forms are `U` without its `:forms` followed by `U`'s forms, and the head's
`:attach/units` names them in order (an empty vector for an empty `:units`, absent when V has none: §17.8). The receiver puts V
back from the head and those units. Every value keeps its metadata at every depth and its positions (CR6's tags 12 and 18), so
the forms are the in-process reader's, `=` and printed, metadata included. A value that is not a map is the head's `:value`.

The verbs of the pilots:

| crop | verb | arguments | value |
|---|---|---|---|
| C | `:read` | `:path` (absolute, or relative to `:base`), `:base`, `:opts` (gcc's options as repr/c's `file-config` takes them), `:std` (the default standard), `:full`, `:musl` (musl's own configuration, `arbace.c.musl/config`), `:include-inside`, `:reentry`, `:asm-units` (repr/c's dynamic settings) | `arbace.repr.c/read-c`'s map |
| C | `:print` | `:file-form`, `:forms` | the unit's C text (`arbace.repr.c/print-c`) |
| MLIR | `:read-section` | `:text` | `arbace.repr.mlir/read-section`'s map (`:forms`, `:layer`; or `:custom`, `:error`) |
| MLIR | `:print-section` | `:forms` | the section's generic print |
| any | `:ping` | none | `:pong` |

The server's controls (§17.5), refused unless the server runs with `ARBACE_ATTACH_CONTROLS=1` (CR10-A7): `:sleep` (`:ms`, then
`:pong`), `:truncate` (half a reply's frame, then exit), `:garble` (a reply with one byte of its unit flipped), `:exit` (exit 3
without a reply); and under the same variable two forged hellos, `ARBACE_ATTACH_FORGE_VERSION=N` (the `attach` dialect at
version N), `ARBACE_ATTACH_FORGE_KEY=K` (another `:key` from the checkout, a stale server) and
`ARBACE_ATTACH_FORGE_BUILD_KEY=K` (the hello a compiled program built at key K sends, `:key-from :build`).

### 17.5 Failures: refused, never a hang

Every failure throws `ex-info` whose message begins `attach :CROP:` and whose data holds `:attach/crop`, `:attach/class`, the
request's `:attach/id` and verb, and the server's last standard error (at most 4 KiB, kept by a thread that drains it):

| class | when |
|---|---|
| `:start` | the server cannot be started, or no hello within the start-up deadline |
| `:version` | the hello's container or dialect versions are not this client's (CR6's refusal, `enc/decode-file`), or its `:protocol`, `:crop`, `:root` or `:key` |
| `:died` | the server's output ends between frames (its exit status named) |
| `:truncated` | the output ends inside a frame (the bytes read and the length announced) |
| `:malformed` | a frame's length out of range, or bytes CR6 refuses (a key, the digest, a tag, ...): CR6's message |
| `:protocol` | a reply's `:id` not the request's, a unit a reply must have missing |
| `:deadline` | no reply within the request's deadline (`:deadline-ms`, default 120 s; start-up 60 s; CR10-A6) |
| `:detached` | a request to a crop with no attachment, or one closed after a failure |
| `:unknown-verb` | the reply's status `:unknown-verb` (the server goes on: not a failure of the attachment) |

A thread reads the server's output frame by frame into a queue; the client waits on the queue with the deadline, so a server
that hangs or writes half a frame costs the deadline, never more. After any failure the client stops the server (its process
destroyed) and closes the attachment: a later request refuses (`:detached`) until `(attach :CROP)` again (CR10-A3). A request's
`:thrown` is not a failure of the attachment: the server goes on.

### 17.6 At the REPL

`(arbace.attach/attach :c)` (options `{:exe PATH :deadline-ms N :start-ms N :env {...}}`), `(detach :c)`, `(attached)`.
`(arbace.attach/read :c ARGS)` reads through the attachment when `:c` is attached, else in process with the same function the
server runs (`arbace.attach.c/read-local`), so the two paths' values are comparable by construction. C's REPL reads its headers
(`c/include`, `arbace.c.repl/include!`) through `arbace.attach/read`, so `(attach :c)` routes the REPL's C reads through the
server.

### 17.7 Decisions for the user (CR10-A1 to CR10-A9)

Ruled (the user, 2026-12-17): A1 to A9 as carried, each (a).

**DECISION CR10-A1: the frame.**
- (a) **A 4-byte little-endian length, then one `.aeb`**: the reader knows where a message ends before it decodes it, a
  truncated message is told from a malformed one, and a corrupt message never desynchronizes the stream past its frame.
- (b) No frame: the `.aeb`'s own header and section lengths delimit it (the reader parses the sections' framing as it reads).
- (c) Text: one encoded message a line, base64.
- *Recommended: (a).*

**DECISION CR10-A2: requests in flight.**
- (a) **One at a time**: a request, its reply, the next; `:id` checks the pairing. A crop program serves one REPL.
- (b) Pipelined: several requests in flight, replies by `:id`, a server's own threads: faster for a corpus, more states.
- *Recommended: (a)*; (b) when a corpus run measures the pipe's idle time worth it (run N servers instead, one per thread).

**DECISION CR10-A3: after a failure.**
- (a) **The server stopped and the attachment closed**; a later request refused until `(attach :CROP)` again. No request is
  retried and no read silently changes path.
- (b) A fresh server started on the next request (the failed request still refused).
- (c) The in-process reader used for the failed request: never a refusal at the REPL, but two paths behind one name.
- *Recommended: (a).* A corpus run attaches again itself, and says so in its counts.

**DECISION CR10-A4: which executable serves.**
- (a) **The crop's compiled program when `ARBACE_ATTACH_<CROP>` names one, else the REPL's own executable** running
  `arbace.attach.server`: the protocol is the same, the light host serves while the compiled program is the main host's build.
- (b) Only a compiled crop program: no attachment without the build.
- *Recommended: (a).* **Ruled (a)**; the program named by its path, stored by its key (CR10-A10, A13).

**DECISION CR10-A5: a value's units.**
- (a) **The head and the large values as units** (§17.4): a C read's header units are units by CR6's rule, keyed, decodable one
  at a time.
- (b) One unit holding the whole value: simplest, a large read one unit.
- *Recommended: (a).*

**DECISION CR10-A6: the deadlines.**
- (a) **Start-up 60 s, a request 120 s, both per attachment and per request (`:deadline-ms`)**, the environment's
  `ARBACE_ATTACH_DEADLINE_MS` and `ARBACE_ATTACH_START_MS` over the defaults.
- (b) A deadline proportional to the request's size (bytes of the file).
- *Recommended: (a)*; (b) if a corpus's largest files need it.

**DECISION CR10-A7: the server's controls.**
- (a) **Verbs of the server (`:sleep`, `:truncate`, `:garble`, `:exit`), refused unless `ARBACE_ATTACH_CONTROLS=1`**: the
  negative controls run the real server and client.
- (b) A separate fake server for the controls: the real server has no control verbs; the controls test a program that is not
  the one attached.
- *Recommended: (a).*

**DECISION CR10-A8: the second crop.**
- (a) **MLIR's reader** (`arbace.repr.mlir/read-section`): a reader of another kind than C's: text in (a section, no file
  system, no preprocessor, no host configuration), its errors positions (`{:line :col :msg}`), its value a layer beside the
  forms. (Corrected by the pilot, §17.8: repr/mlir is not one of `arbace_crop_paths`, as this line said; stage 0 evaluates it
  here because the checkout's sources are not the seed's.)
- (b) Go's native reader: Go's `go/parser` compiled into the executable with goi's checker, its packages loaded through
  `tamago/goroot` and `arbace.box.plan` (entangled, CLAUDE.md "Parked and entangled": no new code may depend on them).
- *Recommended: (a).*

**DECISION CR10-A9: a stale server.**
- (a) **The hello's `:root` and `:key` (the SHA-256 of the crop's reader's sources) the client's own, else refused as
  `:version`**: a server of another checkout, or of other sources, is refused. (As first written, a compiled program's key was
  the checkout's it reads, on the reasoning that it reloads changed sources from the checkout; `toolSource` does not cover
  `arbace/mlir/` or `arbace/attach*`, so a compiled program sends its build's key instead: CR10-A10.)
- (b) No check beyond the dialects' versions.
- *Recommended: (a).* **Ruled (a).**

### 17.8 The pilot (C, then MLIR), and its light proof

**What is built.** `arbace/attach.ae` (the client and the protocol's frames and messages), `arbace/attach/server.ae` (the
server's loop, its controls), `arbace/attach/c.ae` and `arbace/attach/mlir.ae` (each crop's verbs: `read-local` and
`print-local`, the one function both paths run), `arbace/attach/check.ae` (the proof), `bin/core-kernel attach` (its verbs),
`bin/lib/attach/program.bash` (the compiled program's directory, §17.9), the dialect `attach` 1 in `test/core/dialects.edn`, the
gate step `core-attach` (`:full`, CR10-A11). C's REPL reads its headers through `arbace.attach/read` (`arbace.c.repl/include!`):
with no attachment the same `read-c` call in process as before (`bin/ci repl-session` passes), with `(attach :c)` through the
server. A request names every reader setting it needs: an absent `:include-inside`, `:reentry` or `:asm-units` is false, the
settings' defaults, so the server's value never depends on a binding of the client's (CR10-A12).

**The second crop: MLIR** (CR10-A8 (a)). Its reader differs from C's in kind: text in (a section; no file system, no
preprocessor, no host configuration), errors as values with positions (`{:error {:line :col :msg}}`), a layer beside the forms
that prints the section back byte for byte. Go's native reader (b) stays out: it needs `tamago/goroot` and `arbace.box.plan`.

**The values travel whole.** The first slice found one difference: a C read whose `:units` map was empty came back without
`:units` (`{}` against `nil`), since §17.4's units cannot say "an empty map". The head now carries `:attach/units`, the units'
names in order (an empty vector for `{}`), and the receiver refuses a named unit that is missing (`:protocol`); with it every
item of every slice is the same both ways.

**The proof's judge.** Each item read in process (`read-local`) and through the server (`arbace.attach/read` over the pipe),
then: `=`; CR6's `enc/difference` (kinds and metadata at every depth, so positions included); for C, `rc/unit-texts`, the `.ae`
texts of the unit and its header units, byte for byte. An item whose read throws is judged by its message both ways.

**The light proof** (the VM, arm64, 8 cores shared, at most two jobs; stage 0 serving, `ARBACE_HOST_EXE`; 2026-12-17 UTC):

| what | when (UTC) | items | same both ways |
|---|---|---|---|
| `bin/core-kernel attach check`: the samples, C's REPL, the ten controls | 13:21:02-13:21:32 | 16 judged | 16 ok |
| torture-execute, every 10th of 1672 (`attach lists`: repr/c's ppcheck lists) | 13:18:48-13:19:50 | 168 (167 forms, 1 error) | 168 |
| torture-compile, every 40th of 1791 | 13:22:24-13:22:46 | 45 forms | 45 |
| torture-execute-mirror, every 10th of 101 | 13:22:24-13:22:46 | 11 forms | 11 |
| musl 1.2.6's sources, every 20th of 1330 (musl's own configuration, `:include-inside` as ci reads them) | 13:17:29-13:18:44 | 67 forms | 67 |
| MLIR's core tier, every 40th section of 9343 (`test/mlir/corpus-tier.tsv`, llvm-project 23.1.5's `mlir/test`) | 13:23:28-13:24:06 | 234 (222 forms, 12 errors) | 234 |

The controls (`attach check`; each refused with its class, its message beginning `attach :c:`, within its bound):

| control | class | message (after `attach :c: `) | time |
|---|---|---|---|
| a killed server (`kill -9` its pid, then a request) | `:died` | the server died before request 1 (ping) (Stream closed, exit status 137) | 1 ms |
| a truncated reply (`:truncate`) | `:truncated` | a truncated reply to request 1 (truncate): 115 of 227 bytes, then the end (exit status 4) | 8 ms |
| a version mismatch (`ARBACE_ATTACH_FORGE_VERSION=2`) | `:version` | version mismatch: the start-up (its hello): enc: dialect attach version 2: this reader is built for version 1 at byte 7 | 1.2 s (the server's start) |
| a stale server (`ARBACE_ATTACH_FORGE_KEY=0000`) | `:version` | version mismatch: the server's key is "0000", this client's "2a0fc3..." | 1.3 s |
| a stale program (`ARBACE_ATTACH_FORGE_BUILD_KEY=1111`, CR10-A10; added after the pilot) | `:version` | version mismatch: a stale program, EXE: built from sources at key 1111, the checkout's are at key 1aa514... (bin/core-kernel attach build c) | 1.2 s |
| then a program at the checkout's key (the same variable, the key `attach key c` prints) | (none) | attached, `:key-from :build` | 1.2 s |
| a request past its deadline (`:sleep` 30 s, `:deadline-ms` 500) | `:deadline` | request 1 (sleep) past its deadline of 500 ms: the server stopped | 505 ms |
| a garbled reply (`:garble`) | `:malformed` | a malformed reply: request 1 (garble): enc: unit [:reply]'s bytes do not hash to its by-name key at byte 139 | 10 ms |
| an exit mid-request (`:exit`) | `:died` | the server died during request 1 (exit) (exit status 3) | 6 ms |
| a request after a failure | `:detached` | closed after a failure (died): (attach :c) again | 0 ms |
| a control verb with the controls off | `:unknown-verb` | the server has no verb :sleep | 3 ms |
| then a `:ping` on the same attachment | (none) | `:pong`: an unknown verb does not close it | 1 ms |

**Speed, both ways** (one path a process, so that each peak is its own: `corpus ... local` and `corpus ... attached`, the
attached run's client given a list so that it loads no crop; files a second over the reads alone; start-up: the in-process
reader's namespaces loaded, or the server started to its hello; peak: VmHWM). Runs 13:13:24-13:16:00 and 13:22:59-13:24:06:

| slice | in process | attached (the server's reader / the rest) | start-up: in process, server | peak: in process; server, client |
|---|---|---|---|---|
| torture-execute, 168 | 27.2 s, 6.2 a second | 31.3 s, 5.4 a second (28.0 s / 3.2 s: 19 ms a file) | 0.66 s, 1.16 s | 952 MiB; 952 MiB, 726 MiB |
| musl, 67 | 37.5 s, 1.8 a second | 39.8 s, 1.7 a second (35.2 s / 4.6 s: 69 ms a file) | 0.66 s, 1.11 s | 1190 MiB; 1176 MiB, 773 MiB |
| MLIR core tier, 234 sections | 1.37 s, 171 a second | 3.7 s, 63 a second (1.66 s / 2.1 s: 9 ms a section) | 5.1 s, 6.1 s | 1357 MiB; 1469 MiB, 723 MiB |

What the numbers say. The reader's own time is the same on both paths (the server is the same executable running the same
namespaces). The attachment's cost is the messages: encoding the reply's units (a C read's header units are most of its bytes),
the pipe, and decoding with CR6's checks (keys, digest): 19 ms a torture file, 69 ms a musl source (its many header units),
9 ms an MLIR section, so a fast reader (MLIR's 6 ms a section) runs at about a third of its in-process rate, a slow one (C's)
at 87-95 %. The empty stage-0 process's peak is about 663 MiB (`corpus c list:/dev/null local`), so the client's share of an
attached run is 60-110 MiB over it, while the server holds the reader's memory: the REPL's process no longer grows with the
crop's reader. Start-up: C's namespaces load in 0.66 s (by that time stage 0's compiled image; the server's 1.1 s is the
process's start and its hello on top), MLIR's in 5.1 s (repr/mlir and `arbace/mlir/` evaluated: the checkout's are not the
seed's), paid once an attachment. A compiled crop program (§17.9) changes the server's columns only; its numbers are the main host's.

### 17.9 The compiled crop program, and the main host's runs

The server as a crop program of its own is a user's program of `bin/arbace-go --build-program` (REAP7, doc/go/BUILD.md, "A
user's program"; RF14a's machinery, `bin/lib/repr-rust/compiled.bash`): `bin/core-kernel attach program CROP DIR` writes its
directory (`program.edn` `{:main attachexe.main :name "attach-CROP"}`, `src/attachexe/main.ae` requiring the attachment's
namespaces, its `-main` arbace.main's, so the program runs `-m arbace.attach.server CROP` as the arbace executable does), and
`bin/core-kernel attach build CROP` builds it. Its `src/` holds a copy of every file of `arbace_crop_paths` the server loads
(CR10-A28 (a), §17.12; until queue 807 this said that no source is copied, C's and MLIR's readers and `arbace/attach*` being
none of `arbace_crop_paths`, which was wrong for MLIR's, the kernel's and, since queues 740 and 787, the assembly's, Wasm's,
the JVM's and Haskell's): the attach layer and the kernel's encoding for every crop, and MLIR's, assembly's, Wasm's, the
JVM's and Haskell's readers, each file under one of the crop's sources (the key) or the program refused; the readers the
base embeds (repr/c, repr/scheme, repr/llvm, repr/cpp, repr/python) are the shipped build's. The client runs it with
`ARBACE_ATTACH_<CROP>` naming it (CR10-A4). Not built on the VM (a base build, c2j, j2g and Go's build are heavy).

**Stored by key** (CR10-A10 (a), the user 2026-12-17), as RF14a stores the Rust front (`rf_exe_store`, `rf_exe_build`,
`rf_exe_path`): the key is the crop's `arbace.attach/crop-key` (`bin/core-kernel attach key CROP`; its sources' `source-key`
and, since CR10-A29, the base's key, below), the one a server's hello compares; `attach build CROP` builds into the main checkout's `.tmp/attach-exe/KEY24/attach-CROP`, with `KEY24.key` (the whole
key) and `KEY24.build.log` beside, and keeps a program already there at the checkout's key; `attach path CROP` prints the
store's program at the checkout's key, or fails naming the build command. The key is embedded: the program's
`src/attachexe/main.ae` holds it and sets `arbace.attach/build-key` before the server starts, so its hello sends `:key K
:key-from :build`, and a program whose sources were since edited is refused as a stale program (§17.3). On the VM the program
directory's entry was run evaluated on stage 0 (`-p DIR/src -m attachexe.main -m arbace.attach.server c`): at the checkout's
key it attached and read; at a key of zeros it was refused, `version mismatch: a stale program, EXE: built from sources at key
000...0, the checkout's are at key 1aa514... (bin/core-kernel attach build c)`. The gate's control forges the build key
(`ARBACE_ATTACH_FORGE_BUILD_KEY`): stale refused, current attached (§17.8's table).

**The base in the key** (CR10-A29, queue 813, 2026-12-19; the main session's call, carried, not the user's ruling: it completes
CR10-A10 (a)'s "the client refuses a stale one"; 789's review, M2 general). A compiled program runs the base it was built on: the
namespaces the base embeds (repr/c, repr/scheme, repr/llvm, repr/cpp, repr/python, repr/go, goi's checker...) are the shipped
build's, not copied, so a key of the crop's sources alone served a program built before an edit of theirs, and its hello passed.
- **The base's key is the one the checkout already gives the base build:** bin/lib/version.bash's `arbace_aot_key`
  (version.bash:208), the key of a build's compiled namespaces (`aot.key`), which bin/lib/program.bash's `aot_key` (:32) wraps,
  `program_aot_current` (:171) compares and `program_base` (:142) takes a program's base by (its executable's runtime key, a part
  of it, compared too). Not the seed's pin (the base's code changes under a fixed seed), and no second keying: the client alone
  runs that function itself (`arbace.attach/base-key`: `bash -c '. bin/lib/version.bash && arbace_aot_key ROOT'`, about
  0.15-0.3 s, once an `attach`), and `attach_prog` at a build; a server never does (review 813, H1: a compiled program needs no
  bash, find or sha256sum at run time). `base-key` checks the function's parts first (review 813, L1), as `arbace_aot_key`
  itself does not and stays byte for byte: the discard file it writes stderr to is writable, each of arbace/lang, go/,
  overlay/jdk and jdk/ holds a file, and the embedded sources are not empty; else `:start`, naming the part.
- **One digest:** `crop-key` = SHA-256 of `arbace.attach/crop-key 1\nsources S\nbase B\n` (`key-of`), S the crop's
  `source-key`, B the base key. It is the store's key (`KEY24`, `KEY24.key`), the build key the program embeds
  (`attachexe.main`'s `key`, with `base` beside: `arbace.attach/build-key`, `build-base`) and the hello's `:key` (with `:base`).
  `attach_prog` takes the base and the key it makes with the crop's sources in one evaluation and refuses a program whose key is
  not the one asked for; `attach_build` reads the key again after the build and stores nothing when it moved (review 813, L3).
- **The client** refuses a `:build` hello whose `:key` is not the checkout's, or that lacks `:base` or names another, naming
  both keys and both bases: `version mismatch: a stale program, EXE: built at key K (base B | none: its hello names no base, a
  program built before CR10-A29), the checkout's key is K' (its sources' S', the base's B') (bin/core-kernel attach build CROP)`.
  `attach_path` refuses naming the checkout's key, the base's, and the store's programs of the crop at other keys.
- **What the key covers, one table for every crop** (a crop's server is its sources plus the base, whatever the crop):

| what a crop's compiled server runs | where | in the key |
|---|---|---|
| its reader and printer, the attach layer, the kernel and CR6's encoding, the program's maker; Go's also the sources that shape its forms beside repr/go (789's review, M2: goi's checker arbace/go/check, `arbace.box.plan`, the dumper's Go forms godump, gc's syntax driver gcsyntax), in both parts of the key | `arbace.attach/crop-sources` (copied into `src/` when of `arbace_crop_paths`, CR10-A28 (a)) | `source-key` |
| the base's namespaces: every namespace the base embeds (repr/c, repr/scheme, repr/llvm, repr/cpp, repr/python, repr/go, goi's checker arbace/go/check, `arbace.box.plan`, c2j, j2g, ...) | `arbace_embedded_sources`: arbace/ less repr/java and `arbace_crop_paths` | the base key |
| the runtime: the compiler's classes, jrt, goi's interpreter's back end, repr/go's Go forms (the dumper go/arbace/repr/go/godump, gc's syntax gcsyntax and internal/syntax, tamago/cmd's renamed copy), the JDK's forms and data | `arbace_runtime_key`: arbace/lang, go/, overlay/jdk, jdk/ less `arbace_crop_paths`, `arbace_runtime_not` and javac's | the base key |
| **not covered:** the embedded crops' Go forms the program build copies (`arbace_runtime_not`: oi, scm, scminterp, py, libm, clib, pyctypes, pybz2, pylzma, pyzstd, pytls; Python's name table go/arbace/py/builtins_unicodedata_table.ae is in Python's sources) | go/ | no (c2j never reads them) |
| **not covered:** goi's table's packages as the program build compiles them from tamago/goroot (go/parser, go/scanner, go/ast, go/token and the standard library the dumper imports) and tools/godump; si's psyntax.pp (`arbace_embedded_resources`) | tamago/goroot, tools/godump, scheme/psyntax | no (`gate_key` holds them; not the base's aot/) |
| **not covered:** Go's runtime as Arbace patches it, overlay/go (`program_overlay`, compiled into every program; the runtime key holds overlay/jdk alone) | overlay/go | no (`gate_key` holds overlay/) |
| **not covered:** the build's tools and pins: bin/arbace-go, bin/j2g, bin/build-go, bin/lib/program.bash, x509roots, jdk/edge.edn, Go's toolchain (seed/goroot.sha256) | bin/, seed/ | no (bin/arbace-go's `program_key` keys its own cache by them, not the store) |
| **never read by a compiled program:** an ARBACE_PATH overlay (CR10-A30, below) | the client's ARBACE_PATH | not needed: the client starts the program without it |
| **not covered:** a request's data outside the checkout (Go's `:goroot`, Haskell's `:inst`, the musl tree, the corpora) | outside | no (at their pins) |

- **Controls** (the VM, stage 0, 2026-12-19, each failing first at 300a229a1):
  - a comment appended to arbace/repr/c/print.ae (embedded) moved the base key (d0bcba67... to 61e3de54...); before, it moved the
    keys of C and C++ alone (their sources hold arbace/repr/c), the other ten crops' stayed and `attach_path` still served their
    programs (a scratch store, `attach_store` overridden in the shell); after, all twelve keys moved and `attach_path` refused
    C's, MLIR's, Go's and Python's, naming the checkout's key, the base's and the store's program at the old key;
  - a program directory made before the change (`attach program mlir|c DIR`, its entry run on stage 0 standing in for the
    compiled program: `ARBACE_PATH=DIR/src:ROOT arbace -m attachexe.main -m arbace.attach.server CROP`): before, the old client
    attached MLIR's with the base changed; after, the client refuses both, `base none: its hello names no base`; a program
    directory made after the change attached on the clean tree and, with the repr/c comment, was refused naming base d0bcba67...
    and the checkout's 61e3de54...;
  - a comment appended to doc/AGENDA.md (neither the base's nor a crop's) moved no key, before and after;
  - `attach check`'s controls gained `pre-base-program` (a forged build key of the sources alone, no `:base`:
    `ARBACE_ATTACH_FORGE_BUILD_BASE` empty) and `other-base-program` (a forged base); `stale-program` and `current-program`
    compare the base too.
- **DECISION CR10-A30: a compiled program reads no overlay** (queue 813, review 813's L5; the main session's call, carried,
  decisions item 36). The key names the checkout's files, but an executable given ARBACE_PATH loads a tool source there that
  differs from its embedded one (RT.ae's `toolSource`) and the files of `arbace_crop_paths` from its first entry, and a compiled
  program inherited the client's environment: with ARBACE_PATH=OVERLAY:ROOT its namespaces were the overlay's, which no key
  names. So the client starts a compiled program (`program-exe?`: any executable but its own, as `ARBACE_ATTACH_<CROP>` or
  `:exe` names one) with ARBACE_PATH removed from the child's environment: it is its embedded code, what its key claims, and
  it embeds its crop's sources (`attach_prog`), so it needs none; with no ARBACE_PATH, jrt's `ResourceOrPath` finds embedded
  resources alone. Stage 0 and every `:checkout` server keep ARBACE_PATH, how the tools run the checkout's code; RT.ae is
  unchanged. Whether the other compiled executables (pyi, jsi, the C programs) should ignore ARBACE_PATH is after-tag item 23.
- **Fixed (review 813)** (2026-12-19, the VM, stage 0, each failing first at 8dfae66cf; logs in the worktree's .tmp/813r/):
  - **H1, the server computed its base.** The server's `:base` is `build-base`, embedded by the build, alone: a forged build
    key keeps it unless `ARBACE_ATTACH_FORGE_BUILD_BASE` forges one, and a `:checkout` server sends none. The reviewer's input
    (a c program directory embedding d0bcba67..., stage 0 standing in, a comment in arbace/repr/c/print.ae, base 61e3de54...):
    at 8dfae66cf `current-program`'s logic passed with `hello :base 61e3de54...` while the same program attached plainly was
    refused; after, it is refused (`hello :base` the embedded d0bcba67...), as the plain attach. `current-program` forges only
    the key on a compiled program, so its `:base` is the program's own; on stage 0, which embeds none, it forges the base too.
  - **M1, a failed key left a server attached.** The client computes both keys before it starts the server. The reviewer's
    input (the client with PATH=/nonexistent, a forged stale server): at 8dfae66cf a raw IOException (`:attach/class` nil), the
    server still in `attached`, `:ping` answered `:pong`, `:read` by the stale server; after, refused `:start` ("the checkout's
    key is not computed, no server started"), `attached` empty, requests refused "not attached". New control `no-base-key`: a
    client process without bash on its PATH.
  - **L1, a key made from nothing.** At 8dfae66cf, with TMPDIR unusable, `base-key` gave 2108ee07... and a `:checkout` server
    of the same environment attached; at a root with no tree, 0f2e976c...; after, both refused, naming the part.
    `arbace_aot_key` is unchanged (version.bash untouched).
  - **L2, no control reached the base's comparison.** New control `other-base-same-key`: the checkout's own key with another
    base; with the comparison removed (an ARBACE_PATH overlay of attach.ae) it is the one row that fails, "not refused".
  - **L3:** `attach_prog` refuses a key that is not the checkout's now (shown with a key of ones: "the checkout moved ... the
    program is not made"); `attach_build`'s re-read after the build is shown by reading (no `attach build` on the VM).
  - **L4:** overlay/go in the table; the reflection warning `base-key` added is gone (`^java.util.List` on a local).
  - **L5 (CR10-A30):** the client with ARBACE_PATH=OVERLAY:ROOT (OVERLAY a changed copy of arbace/repr/c/print.ae) and
    `ARBACE_ATTACH_C` naming a stand-in that logs the environment it is given before running the program directory's entry
    (with an ARBACE_PATH of its own, DIR/src:ROOT, so that the stand-in still loads `attachexe.main`): at 8dfae66cf the program
    was given OVERLAY:ROOT; after, no ARBACE_PATH; stage 0 as a `:checkout` server is still given OVERLAY:ROOT. The stand-in
    shows the child's environment as the client builds it, not that a compiled program then loads only its image: the main
    host's real program shows that.
- **The main host's, after the tag:** every crop's compiled program is at a new key, so each is built again (heavy):
  `bin/heavy-lock bin/core-kernel attach build CROP` for each of c, mlir, scheme, asm, wasm, llvm, jvm, cpp, python, haskell,
  ocaml, go, then `attach check` with `ARBACE_ATTACH_<CROP>=$(bin/core-kernel attach path CROP)`: its attachments without a
  forged key pass only when the compiled program's embedded key and `:base` are the checkout's. On the VM no compiled program is
  built: the stand-in runs the program directory's own copies of the attach layer and its `attachexe.main` on stage 0, so it
  shows the hello and its refusals, not the compiled program's embedding, nor that its base is the one `program_base` took, nor
  that, started without ARBACE_PATH (CR10-A30), it loads its tool namespaces from its image alone.

The main host's runs (x86_64; each from the checkout, the musl tree by `bin/ci musl ensure`, MLIR's by `bin/repr-mlir corpus
src`):

```
bin/core-kernel attach check
bin/core-kernel attach lists .tmp/attach-lists
for id in torture-execute torture-execute-mirror torture-compile; do
  bin/core-kernel attach corpus c torture:.tmp/attach-lists/$id both 1; done
bin/core-kernel attach corpus c list:.tmp/attach-lists/musl.list both 1
bin/core-kernel attach corpus mlir tier:.tmp/mlir/src/llvm-project-23.1.5.src/mlir both 1
# the compiled programs into the store by key (kept when there), then every corpus again attached to them
bin/heavy-lock bin/core-kernel attach build c
bin/heavy-lock bin/core-kernel attach build mlir
export ARBACE_ATTACH_C=$(bin/core-kernel attach path c) ARBACE_ATTACH_MLIR=$(bin/core-kernel attach path mlir)
bin/core-kernel attach check
for id in torture-execute torture-execute-mirror torture-compile; do
  bin/core-kernel attach corpus c torture:.tmp/attach-lists/$id both 1; done
bin/core-kernel attach corpus c list:.tmp/attach-lists/musl.list both 1
bin/core-kernel attach corpus mlir tier:.tmp/mlir/src/llvm-project-23.1.5.src/mlir both 1
bin/core-kernel attach corpus c list:.tmp/attach-lists/musl.list attached 1     # the speed's third column: compiled server
bin/core-kernel attach corpus mlir tier:.tmp/mlir/src/llvm-project-23.1.5.src/mlir attached 1
```

With `ARBACE_ATTACH_C` set, `attach check`'s controls run the compiled program (`ARBACE_ATTACH_CONTROLS=1` reaches it as any
server); its forged-key controls then test the compiled program's hello.

ESTIMATED from the VM's rates, one thread: torture's 3564 files about 20 min both ways, musl's 1330 about 25 min, MLIR's 9343
sections about 4 min.

### 17.10 Decisions the pilot adds (CR10-A10 to CR10-A13)

Ruled (the user, 2026-12-17): A10 (a), built as §17.9 says; A11 and A12 as carried. A13 is open.

**DECISION CR10-A10: a stale compiled program.** As the pilot first built it, the hello's `:key` was computed by the server
from the checkout's files at start. For the namespaces `RT.load`'s `toolSource` reloads (`arbace/repr/`, `arbace/c/`) that is what the server runs; for
`arbace/mlir/` and `arbace/attach*` a compiled program runs its own, so a program built before an edit would pass the check.
- (a) **The program stored by its sources' key** (as RF14a's `rf_exe_store`: the key of `arbace/attach*` and the crop's
  reader's sources, the program built into `KEY24/attach-CROP` with `KEY24.key` beside), its key embedded at the build and
  sent in the hello; the client refuses a program whose key is not the checkout's.
- (b) As built: the key computed at start from the checkout (right on stage 0, which evaluates every changed namespace here).
- (c) `toolSource` extended to `arbace/mlir/` and `arbace/attach/` (RT's loader changes: keyed, every executable rebuilt).
- *Recommended: (a)*, with the compiled program's first build on the main host. **Ruled (a)** (the user, 2026-12-17: before
  the first program is built); built in §17.9.

**DECISION CR10-A11: the attachment in the gate.**
- (a) **Its own step, `core-attach`, `:full`** (`bin/core-kernel attach check`: seconds; inputs the attachment's sources, C's
  and MLIR's, the encoding and its dialects), the whole corpora both ways a night's.
- (b) Inside `core-kernel`'s default run.
- (c) None until the compiled program is built.
- *Recommended: (a).* **Ruled (a)**: the step in `test/gate/steps.edn` (no night step yet).

**DECISION CR10-A12: a request's reader settings.**
- (a) **The request names every setting its read needs; an absent one is false (the defaults)**: the server's value never
  depends on the client's bindings, and the REPL's read is the same request whichever path serves it.
- (b) The client's current bindings of repr/c's dynamic settings sent with every read.
- *Recommended: (a).* **Ruled (a).**

**DECISION CR10-A13: which compiled program, when `ARBACE_ATTACH_<CROP>` is unset.** The client could find the store's program
at the checkout's key itself: it computes that key for the hello already, and the store's layout is fixed.
- (a) **The variable names a path, as now; `bin/core-kernel attach path CROP` prints the store's one**
  (`ARBACE_ATTACH_C=$(bin/core-kernel attach path c)`): the client never looks for a program, and an unset variable is always
  the REPL's own executable.
- (b) `ARBACE_ATTACH_<CROP>=compiled`, as RF14a's `RF_EXE=compiled`: the client takes the store's program at the checkout's
  key, and refuses (`:start`) when there is none. The client then knows the store's place (the main checkout's `.tmp/`, from
  git's common directory).
- (c) The store's program whenever it is there and the variable is unset, else the REPL's own executable: the fastest server
  without a setting, but which executable serves changes with the store's contents, silently (against A3's "no read silently
  changes path").
- *Recommended: (a)*, then (b) if the REPL is to attach compiled programs routinely. Carried: (a).

### 17.11 The next readers (queue 740)

Queue 740 attaches the readers after C's and MLIR's that the design of §17.1-§17.6 allows as it stands: a reader written in
Arbace, evaluated (or embedded) on the tools' host, from a text or a file to forms that CR6 encodes (§16.5's values), with no
helper's dump and no build. **The order** is by the size of the crop's read corpora on the VM where it was done, smallest first,
the size counted in reads (a file, a script's command; each read is one request and one reply, so the reads set a run's time on
the pipe more than the bytes do) (CR10-A14): a small corpus is read whole within the VM's limits, so each crop's proof is as
complete as the host allows before a larger one is sliced. The JVM's corpora (44264 class files) and LLVM's (44893 files) are of
one size; LLVM went first, its corpus whole on the VM, seven eighths of the JVM's being javac's builds.

| crop | read corpora on the VM (2026-12-18) | reads | bytes | here |
|---|---|---:|---:|---|
| Scheme | test/scheme/corpora.edn's 17 corpora (the SRFI and Chez's mats fetched by their pins), and the probes | 334 files, 1249 probes | 15.7 MB | whole |
| assembly | test/asm/corpora.edn's read corpora, the three architectures' (bin/repr-asm --arch A corpus lists); a64-libgcc's 7 files absent (gcc 15.2.0's tarball is not on the VM) | 2054 of 2061 files | 23.4 MB | whole but 7 |
| Wasm | test/wasm/corpora.edn's testsuite, 293 .wast scripts, their 8274 module commands (the read level's rows of test/wasm/wast-results.edn); the Go-built modules (go-wasip1, go-js) are not built here | 8274 commands | 12.3 MB | whole testsuite |
| JVM | test/jvm/corpora.edn's: the frozen jar's 5781 class files and the essential pack's 321 (bytecode-check, java-jls, javac's samples) here; the platform (27598) and javac's classes (10564) are builds (bin/javac-vendor) | 6102 of 44264 class files | 15.9 MB (the jar) | all here |
| LLVM | llvm-project 23.1.5's llvm/test, 44893 .ll files (bin/llvm-corpus extract), repr/llvm's lists of them, its probes and hand-written modules, and the pinned pack rt (test/llvm/ir/rt.tar.xz); the split-file sections not made here | 44893 files | 732 MB | the lists whole (2211 modules), llvm/test every 10th (4490) |
| C++ (queue 760) | test/cpp/corpora.edn's corpora read in place from gcc 15.2.0's tarball (pp-check's lists): g++.dg 18066, g++.old-deja 3229, c-c++-common 3251, libstdc++'s testsuite 9725; and test/cpp/samples (9) | 34280 files | 45.5 MB | g++.dg, g++.old-deja and c-c++-common whole (24546 files), libstdc++'s testsuite every 40th (244), the samples |

**What each attached crop adds.** `arbace/attach/CROP.ae` (its verbs: `read-local` and `print-local`, the one function both paths
run), its entries in `arbace.attach`'s tables (`crop-dialects`, `crop-sources`, `local-readers`, `read-verbs`) and the server's
(`crop-verbs`), its forms dialect in `test/core/dialects.edn` (version 1, no table: raised by hand, CR10-A17), its crop in
`bin/lib/attach/program.bash`, its samples in `arbace.attach.check/crop-samples`, and its corpus to `bin/core-kernel attach
corpus CROP SPEC MODE`.

**The judge, since 740** (`arbace.attach.check/same`, every crop; its interface `(same CROP A B)`, nil or why not): since queue
786's review (M3), neither value may hold a sorted map, sorted set or record (`kind-refused`, asked first, before anything is
compared or sorted: CR10-A15 (a), the rule queue 784 enforces in the encoder; every crop but Wasm, whose reader still builds a
sorted map, `kind-exempt`, until 784); CR6's
`enc/difference` (kinds, values and metadata at every depth, a double by its bits: `=` without its NaN, so `=` is not asked
apart, review 769b's L2); the two values' CR6 encodings (one unit of the crop's dialect) byte for byte (CR10-A18); the crop's
`.ae` text byte for byte where it has one (`ae-texts`: C's unit texts, Scheme's forms file, assembly's, Wasm's, LLVM's and the
JVM's layouts, C++'s unit text, Python's forms written by `write-forms` after the judge's sort, `python-sorted`: not the text
`bin/repr-python read` writes for an attached value, CR10-P3 (b); Haskell's forms file written by `forms-text` after the
judge's sort, `haskell-sorted`, metadata maps included, CR10-H4; OCaml's forms file written by `write-forms` after the judge's
sort, `ocaml-sorted`, CR10-O4); and, since review 769b (M1), **the crop's printed output of both values** (`prints`): Wasm's
binary encoder with the layer (a script's commands each), the JVM's class file, as hex, the text crops' `:print` with the layer,
and C++'s `:print` of the file form and the forms (queue 773: mode `:full`'s original text, else mode `:lines`) and
Python's (queue 786: mode `:full`'s the file's bytes, else the printer's text) and Haskell's (queue 787: mode `:full`'s the
module's text, else the braces layout) and OCaml's (queue 788: mode `:full`'s the file's bytes, else the printer's text). The values and texts judge what the reader gave; the printed outputs judge what a consumer makes of it, where an order or a map's kind CR6 does
not keep could still matter (H1, Wasm's). A crop absent from `prints` (C's, MLIR's) is judged without; a crop attached later adds
its printer there.

**The controls, each crop** (`attach check`):
- `CROP garbled-forms`: the server's `:garble` with `:of`, a request of the crop's own: the server runs its first sample's read
  and flips one byte near the end of the reply's frame, which lies in the forms' unit; the client refuses it as `:malformed` with
  CR6's message (the unit's bytes do not hash to its by-name key), within 60 s. It proves the transport, not the judge: CR6's
  digest refuses the frame before any value exists (review 769b's M2).
- `CROP judge controls` (review 769b's M2): the first sample's real value changed in one place, each way that applies of six (a
  list made a vector; a form's metadata dropped, or added where it has none; a double's sign flipped; a long made one more; a
  string made longer; a keyword renamed), each fed to `same` against the value and each refused; at least three must apply.
- `CROP canon-removed` (M2): the crop's `.ae` writer with CR10-A15's order undone for the run (`unordered`: Scheme's
  `layer-str`, Wasm's `canon`, the JVM's `entries`, C's layout's `form-str` for assembly and LLVM, and for C++, whose forms hold
  no map but their metadata, C's layout's `meta-str` writing a form's metadata in its map's order, its flags and entries
  unsorted, queue 773; Python's judge's sort `python-sorted`, queue 786, CR10-P3 (b); Haskell's `haskell-sorted`, queue 787): some sample's attached value must be refused (the `.ae` texts differ), so the `.ae` comparison is shown to see an order its writer depends on.
- `wasm judge sees H1` (M1's control): `names-2.wasm`'s attached value is the same, and with `names-of`'s index order undone
  (e899e08f5's `names-of`) it is refused, the printed outputs differ. The reviewer's probe on e899e08f5's `names-of` and this
  judge, 2026-12-18 11:15:37 UTC: names-2-10 and names-0-11 **different** (the printed outputs), names-0-3 the same; with the fix
  (11:15:40) all three the same, each attached value encoded back to its file.
- `CROP printed back` (H1): each sample's value, in process and attached, printed back to its input byte for byte (Wasm's
  `:full` binary modules, the JVM's class files but the bare forms', the layered text crops', C++'s `:full` reads: queue 773; Python's `:full` reads: queue 786; Haskell's `:full` reads: queue 787).
- `scheme deep form` (M5): a list 20000 deep, read attached: refused with a message naming the value's depth (below).

**Review 769b's lows.** Taken: L1, a thrown exception without a message judged by its printed form, as the server's reply
writes it (queue 760's change, the same); L2, `=` not asked apart from CR6's difference (above); L3, repr/jvm's writer sorts by
`pr-str` as Wasm's does (CR6 keeps `k/pr-data`: the writers' order is their own text's, and `pr-str` tells apart the keys `str`
confused); L5, `:garble :of` runs its verb as any verb runs, so a throwing read's reply is garbled, not the server killed
(control `garbled-thrown`: `:malformed` where it was `:died`); L6, the stale texts (this section's judge, check.ae's doc,
core-attach's measure); L7, an unknown verb refused in process with the server's message and class (`:unknown-verb`), and a
corpus counting it as the read's refusal, not the attachment's failure (Wasm's sample 13). Left: L4, Scheme's layer printed in
its fixed order only when its keys are `:nodes` and `:end`: read-full builds no other layer, a nested map has none, and any
order difference a later layer brings shows as a judged difference (the `.ae` texts, the printed outputs), a false fail, never a
pass.

**A read's bounds (review 769b's M5, M6).** CR6's encoder recurses a level a frame, so a value nested deeper than the server's stack
allows does not encode (Scheme's lists between 1000 and 3000 deep with `:full`, between 3000 and 5000 without, on stage 0): the
reply then says `the reply does not encode: its value nests N deep, past what CR6's recursive encoder reaches here
(java.lang.StackOverflowError)`, N counted without recursion, where it said nothing after the colon; the in-process read gives the
value, so such an input is a recorded fail of the attachment, never a pass. An iterative encoder is CR6's to take, not CR10's. A
read's deadline (`arbace.attach/read-deadline`) is `ARBACE_ATTACH_DEADLINE_MS` (120 s) plus `ARBACE_ATTACH_DEADLINE_MS_PER_MIB`
(10 s) for each MiB of its input (the `:text`'s characters, the `:path`'s or `:jar`'s file), unless the request names
`:deadline-ms`: a 34.4 MB Scheme text, read attached in 186 s (review 769b), now has 448 s; both variables reach `bin/core-kernel
attach corpus`, whose reads go through `read`.

#### Scheme (repr/scheme)

- **The verbs:** `:read` `{:path P}` or `{:text T}`, with `:full`: `arbace.repr.scheme.read/read-all` in R6RS mode (with `:full`,
  `arbace.repr.scheme.full/read-full`), the file's text as `bin/repr-scheme read` takes it (`slurp`, UTF-8); its value
  `{:forms [FORM ...] :offsets [[START END] ...] :error E}`, and `:layer` with `:full` (read-all's `:data` split so that the forms
  are a unit of their own, CR10-A16). `:print` `{:forms}`: Chez's `write`, a datum a line; with `:layer`, the original text.
- **The finding, and its fix (CR10-A15):** the first sample's read was `=`, the same to CR6's judge and the same encoded, but its
  `.ae` text differed: CR6 writes a map's entries in the kernel printer's order (§16.5), so the layer `{:nodes ... :end ...}` came
  back `{:end ... :nodes ...}`, and `arbace.repr.scheme.full/ae-text` printed it with `pr-str`, in the map's own order. `ae-text`
  now prints the layer's two keys in a fixed order, `:nodes` then `:end`, the order read-all builds it in: every `.ae` text
  bin/repr-scheme writes is what it was, and one written from a value that crossed the pipe is the same.
- **The samples** (`attach check`, 2026-12-18 07:46-07:51 UTC): `scheme/vendor/chibi/chibi/test.scm` with `:full` and without (74
  forms), a vector, character, string and dotted tail (1 form), an unclosed list (an error both ways); the three reads with forms
  printed both ways the same, and with the layer the original text byte for byte (37910, 22840 and 37 characters); the control
  refused, `:malformed`, at byte 25985 of a 26 KB frame, in 259 ms.
- **The corpus** (`bin/core-kernel attach corpus scheme scheme both 1`, 07:50:21-07:52:47 UTC, stage 0, GOMAXPROCS=4): 1583
  items, every file of the 17 corpora (334) and every probe (1249), each read with `:full`: **1583 the same both ways**, 788 forms
  and 795 errors (the probes' token batteries mostly). In process 6.5 s (242 items a second); attached 54.5 s (29 a second; the
  server's reader 7.0 s of it, the rest the messages: a layer is the largest value of a Scheme read, and it travels in the head);
  the server's start-up 461 ms; the server's peak 1808 MiB, the client's 2345 MiB (it reads in process too, and judges).

#### Assembly (repr/asm)

- **The verbs:** `:read` `{:path P}` or `{:text T}`, with `:arch` (amd64, arm64, riscv64), `:syntax` (att, intel, gnu, apple,
  plan9, dis; absent, the architecture's GNU spelling), llvm-mc's lexer options `:masm-integers` and `:motorola-integers`,
  `:recover` (repr/asm's `gnu/*recover*`: an error test's statements refused one at a time; absent, false, CR10-A12) and `:full`:
  `arbace.repr.asm/read-text`, or `read-full` with `:full`, in the dialect `arbace.repr.asm/dialect` makes of them and the path (a
  `.S` the C preprocessor's), the file read as Latin-1 as bin/repr-asm reads it. Its value `{:forms :dialect}`, and `:layer` with
  `:full`. A statement the reader refuses throws `ex-info` (`{:at N :asm/refused CLASS}`), both ways. `:print` `{:forms :dialect}`:
  the canonical text, or with `:layer` the original.
- **A refusal judged with its data (every crop, since 740):** a read that throws is judged by its message and its `ex-data`, the
  keys the attachment adds (`:attach/...`) left out: `[:thrown M D]`.
- **No order to fix:** assembly's `.ae` writer is C's layout (`arbace.repr.c.layout/form-str`), which prints a map's entries sorted
  (CR10-A15 holds already).
- **The samples** (`attach check`, 07:59:22-08:00:03 UTC): riscv64's `test/asm/rv64i/misc.s` (:full, 22 forms) and
  `test/asm/obj-613/cfa1.s` (14), arm64's `test/asm/obj-arm64/relocs.s` (:full, 46), amd64's AT&T and Intel text, a memory operand
  left open (refused both ways, `expected , or ) in a memory operand (line 2)` with `{:at 7 :asm/refused :syntax}`) and the same
  text with `:recover` (3 forms); seven printed both ways the same, the original text byte for byte; the control refused,
  `:malformed`, in 22 ms.
- **The corpora** (`bin/core-kernel attach corpus asm asm:ARCH:LIST both 1`, each arch's lists concatenated, mode `:full`, as the
  round trip's check reads them; stage 0, GOMAXPROCS=4):

| arch (corpora) | when (UTC) | files | the same both ways | in process | attached (the server's reader) | start-up | peak: server, client |
|---|---|---:|---:|---|---|---|---|
| amd64 (musl, mc-asmparser, mc-x86) | 08:00:32-08:02:49 | 810 | 810 | 17.4 s, 47 a second | 50.9 s, 16 a second (17.6 s) | 949 ms | 1062, 1344 MiB |
| arm64 (a64-musl, mc-aarch64, mc-asmparser-aarch64, a64-box, a64-go-testdata) | 08:03:01-08:03:30 | 437 | 437 | 3.1 s, 141 a second | 10.4 s, 42 a second (3.4 s) | 725 ms | 872, 910 MiB |
| riscv64 (rv-musl, mc-riscv, mc-riscv-dis, lld-riscv, rv-go, rv-go-testdata) | 08:03:30-08:03:57 | 807 | 807 | 2.8 s, 289 a second | 10.0 s, 81 a second (3.1 s) | 776 ms | 833, 852 MiB |

  2054 files, 23.4 MB, every one the same both ways (=, CR6's difference, the encodings and the `.ae` texts byte for byte).
  Owed: a64-libgcc's 7 files (gcc 15.2.0's libgcc/config/aarch64/*.S), on a host with its tarball.

#### WebAssembly (repr/wasm)

- **The verbs:** `:read` `{:path :full}`, a binary module's file (CR6 carries no bytes, so the server reads the file, CR10-A22):
  `arbace.repr.wasm.binary/decode`, `{:forms ITEMS}`, and `:layer` with `:full`; `:read-text` `{:text}` or `{:path}`, a module in
  the text format (`arbace.repr.wasm.text/read-module`), `{:forms ITEMS}`; `:read-wast` `{:path}` or `{:text :name}`, a testsuite
  script: every command that holds a module read as bin/repr-wasm wast reads it (`arbace.repr.wasm.wast`'s `module-of` and
  `read-items`, under the script's profile), `{:forms [COMMAND ...]}`, a command `{:k :head}` with `:kind` and `:items` (a binary
  module's `:layer` beside) or `:malformed M` or `:crash M`, and an `assert_invalid_custom`'s `:custom-invalid`; `:print`
  `{:forms}`, the canonical text (`arbace.repr.wasm.print/module-text`). `:read` and `:read-text` take `:profile`, a testsuite
  script's path or id (`arbace.wasm.valid/profile-of`), the rules they read under, the default rules when absent: the reader's
  bindings (`valid/*profile*`, `text/*limits32*`) come from the request on both sides, never from the caller's (review 769b's
  M4, CR10-A20's rule; before, a caller's binding changed the in-process read and not the attached one). A malformed module given to `:read` or `:read-text` throws
  (`{:wasm/malformed M :at N}`), both ways. A crop of several readers: the request names its verb, `arbace.attach/read` takes
  `:verb` (CR10-A21).
- **CR10-A15 again, and its fix:** the first two samples were `=`, the same to CR6's judge and the same encoded, but their `.ae`
  texts differed: `arbace.repr.wasm/ae-text` printed items and layer with `pr-str`, and a module's small maps (`{:type f64 :mut
  false}`, a memory's limits) came back in CR6's order. `ae-text` now prints every map's entries sorted by key (`canon`, as C's
  layout prints them); its text reads back to the same items and layer and encodes to the same bytes (checked on the sample
  module). **Unlike Scheme's fix this changes the text bin/repr-wasm read writes** (the key order of a map whose keys were not
  sorted: `{:mut false, :type f64}` where it was `{:type f64, :mut false}`); no `.ae` of Wasm's is recorded in the tree, and the
  round trip compares forms read back, not texts, so no record moves. For the user's ruling with CR10-A15.
- **The samples** (`attach check`, 08:09:45-08:10:24 UTC): CR11's `test/core/kernel/wasm-sample.wast` (`:read-wast`, 5 module
  commands), its first module encoded into `.tmp/attach-check/wasm-sample.wasm` (`:read`, `:full`, 31 items: no `.wasm` module is
  in the tree), a 17-byte file that is not a module (refused both ways, `magic header not detected` with `{:wasm/malformed ... :at
  0}`), the text format (6 items) and a malformed one (refused both ways), a script with a binary module, an `assert_malformed` and
  an `assert_invalid` (3 commands); the two modules' canonical texts printed both ways the same; the control refused, `:malformed`,
  in 36 ms.
- **The corpus** (`bin/core-kernel attach corpus wasm wast:TESTSUITE both 1`, 08:10:44-08:11:43 UTC): the testsuite's 293 scripts,
  their 8274 module commands (the read level's rows, all of them): **293 the same both ways**. In process 17.0 s (17 scripts a
  second); attached 24.5 s (12 a second; the server's reader 16.4 s of it); the server's start-up 1252 ms; the server's peak 977
  MiB, the client's 993 MiB.
- **A wrong pass, found by review 769b (H1), and its fix:** the reader holds a function's local names in a sorted map
  (`binary.ae`'s `apply-names`); CR6 has no sorted map, so the attached value holds them in an array map in CR6's order (locals 2
  and 10 as `(10 2)`) or, past eight, a hash map. The value is `=` and judged the same, but `names-of` wrote the name section in
  the map's order, so the attached value encoded back to other bytes than the file's; nothing compared an attached value's print
  with the input. `names-of` now writes each function's local names in index order (`index-order`), whatever the map's kind.
  The fixtures, `test/core/kernel/wasm-names.wast`'s three binary modules (local names 0-3, 2 and 10, 0-11) written into
  `.tmp/attach-check/names-K.wasm`, are samples 7-10, and the row `wasm printed back` encodes each `.wasm` sample's attached value
  and in-process value and compares them with the file: with e899e08f5's `names-of` it fails (2026-12-18 11:11:57-11:12:57 UTC:
  samples 8 and 9 attached), with the fix it passes (11:10:36-11:11:54 UTC). The other crops have the same row: the JVM's class
  files printed back (the bare forms' aside), and the text crops' forms printed with their layer back to the text.
- **Owed:** the Go-built corpus (go-wasip1, go-js, 10 programs each; `bin/repr-wasm corpus build` runs TamaGo's go), read with
  `:read` both ways, on a host that builds it.

#### LLVM IR (repr/llvm)

- **The verbs:** `:read` `{:path}` or `{:text}`, with `:full`: `arbace.repr.llvm.read/read-module` over the file's text (Latin-1,
  as bin/repr-llvm reads it), `{:forms}`; with `:full` `arbace.repr.llvm.full/read-full`, `{:forms :layer}` (the text family's
  mode; its forms the plain mode's). A module the reader refuses throws (`{:llvm/refused CLASS :llvm/offset N}`), both ways.
  `:print` `{:forms}`: the IR text (`arbace.repr.llvm/print-ll`); with `:layer`, the original text (`print-full`).
- **No order to fix:** LLVM's `.ae` writer is C's layout, maps sorted (CR10-A15 holds); the judge's `.ae` text is
  `arbace.repr.llvm/module-text` under one namespace (`llvm.attached`) with the layer's line.
- **The samples** (`attach check`, 08:17:34-08:18:27 UTC): `test/llvm/hw/dbg.ll` (`:full`, 16 forms) and `hw/implicit.ll` (4),
  the probe `test/llvm/probes/verify/addf.ll` (`:full`), a module's text with a comment (2 forms), a definition left open (refused
  both ways, `llvm: line 2: expected a type` with `{:llvm/refused :parse :llvm/offset 17}`); four printed both ways the same, with
  the layer the original text byte for byte; the control refused, `:malformed`, in 39 ms.
- **The corpora** (`bin/core-kernel attach corpus llvm llvm:SRC:LIST,... both 1`, mode `:full`; stage 0, GOMAXPROCS=4):

| slice | when (UTC) | modules | the same both ways | in process | attached (the server's reader) | start-up | peak: server, client |
|---|---|---:|---:|---|---|---|---|
| repr/llvm's lists (valid, valid-wide, reject, reject-opt, reject-other, reject-av, probes, essential, hw) and the pack rt's 252 modules, a module in two lists once; 263 split-file sections left out | 08:18:59-08:20:28 | 2211 (2045 forms, 166 refused), 12.3 MB | 2211 | 6.9 s, 319 a second | 33.8 s, 65 a second (7.2 s) | 471 ms | 1293, 1405 MiB |
| llvm/test's .ll files, every 10th by sorted path | 08:20:41-08:24:26 | 4490 (4411 forms, 79 refused), 68 MB | 4490 | 17.6 s, 255 a second | 75.8 s, 59 a second (17.3 s) | 508 ms | 914, 999 MiB |

- **Owed:** the split-file sections (263 in the lists: the pin's split-file, an LLVM tool, makes them, `bin/llvm-corpus scan`);
  llvm/test whole (44893 files, about 40 min both ways at these rates on one thread: not light).

#### The JVM's class files (repr/jvm)

- **The verbs:** `:read` `{:path}` or `{:jar :entry}` (the server reads the bytes, CR10-A22), with `:mode`: `:full` (the default,
  `arbace.repr.jvm.full/decode`, the round trip's), `:symbolic` (`arbace.repr.jvm/symbolic`) or `:bare` (the symbolic forms without
  the producer's choices); its value `{:forms [FORM]}`. A file repr/jvm does not decode throws, both ways. `:print` `{:forms
  [FORM]}`: the class file's bytes, as hex (CR10-A23), a symbolic form assembled, a `:full` one encoded.
- **CR10-A15 a third time:** repr/jvm's `.ae` writer (`arbace.repr.jvm/layout`) printed a map's entries in their order;
  `emit-flat` now prints them sorted by key (`{:access 0x0021 :interfaces [] :super 4 :this 2}` where it was `{:access 0x0021
  :this 2 :super 4 :interfaces []}`). The text reads back to the same forms (repr/jvm's round trip and its unit tests compare forms
  read back, not texts; test/jvm/fixtures/J.ae is an input, unchanged). For the user's ruling with CR10-A15.
- **The samples** (`attach check`, 08:32:28-08:33:33 UTC): test/jvm/fixtures/J.ae printed into `.tmp/attach-check/J.class`, read
  in each mode, and from a jar (`J.jar!J.class`, `:symbolic`); a file that is no class file (refused both ways, `repr/jvm: constant
  pool tag 32 at entry 1` with `{:tag 32}`); four printed both ways the same, the `:full` and symbolic ones the original bytes; the
  control refused, `:malformed`, in 51 ms.
- **The corpora** (`bin/core-kernel attach corpus jvm classes:DIR,JAR,... both 1`, mode `:full`; stage 0, GOMAXPROCS=4):

| corpus | when (UTC) | class files | the same both ways | in process | attached (the server's reader) | start-up | peak: server, client |
|---|---|---:|---:|---|---|---|---|
| the essential pack (test/jvm/packs/essential.tar.xz, by `bin/repr-jvm corpus list`): bytecode-check 24, java-jls 230, javac-samples-java 63, -module 4 | 08:33:46-08:34:25 | 321 | 321 | 0.8 s, 405 a second | 13.3 s, 24 a second (0.9 s) | 1763 ms | 1012, 1085 MiB |
| the frozen jar arbace-for-java-26-v4 (test/oracle/frozen-jar.sha256's; its entries read from the jar) | 08:34:40-08:43:16 | 5781 | 5781 | 22.6 s, 256 a second | 198.6 s, 29 a second (25.9 s) | 1262 ms | 1224, 1411 MiB |

- **Owed:** the platform's 27598 class files and javac's 10564 (javac-baseline, javac-jdk, javac-java.base: `bin/javac-vendor`
  builds them; javac's tool executable is a build); and the symbolic mode over the corpora (here on the samples only).

#### C++ (repr/cpp's native reader, queue 760)

- **The reader:** repr/cpp's native reader (`arbace.repr.cpp/read-cpp-native`, CX11: the shared preprocessor in C++ mode and the
  native parser, no oracle), the reader of repr/cpp's own round trip (`bin/repr-cpp roundtrip --judge own`); the oracle's route
  (`read-cpp` over tools/cxxdump's dump of clang's AST) stays out, a host toolchain's output (CR10-A24).
- **The verbs:** `:read` `{:path :main :std :args :full}`: the file at `:path` read under the name `:main` (`__FILE__`'s, relative
  to the directory the path ends in; absent, the path), at the standard `:std` (absent, gnu++17, as `bin/repr-cpp read`), with the
  compiler options `:args` (`-D`, `-U`, `-I`, `-iquote` ...; absent, none), `:full` mode `:full` (each form's text and the file's
  head kept as metadata, so that the print is the original's bytes). Its value is read-cpp-native's map, `{:ns :file-form :forms
  :texts :native}` (`:native` the parser's declines and the preprocessor's errors), or `{:refused CLASS :message M}`; a file the
  preprocessor cannot open throws, both ways. A path, not a text: the preprocessor opens the file and its quoted headers by name
  (as C's `:read`). `:print` `{:file-form :forms}`: the unit's C++ text (`arbace.repr.cpp/print-cpp`: the original's bytes when the
  file form says `:positions :full`, else mode `:lines`).
- **The headers:** libstdc++'s, gcc's and clang's include directories are the tree `bin/lib/repr-cpp/sysroot.bash` makes from the
  pinned gcc-15.2.0 tarball (`test/cpp/corpora.edn` `[:pins :gcc-15.2.0 :sha256]`, 438fd996...d25e24e, the one repr-c pins) and
  the pinned llvm-project-23.1.5 tarball (`[:pins :llvmorg-23.1.5 :sha256]`, fb50b1ea...8d06a6e, clang's resource directory,
  P20 (b)), with musl 1.2.6's headers beside: an extraction and a derivation on stage 0, no compiler. `ARBACE_C_SYSROOT` names
  it; `bin/core-kernel attach corpus cpp` sets it (`cpp_sysroot`), and the server inherits it with the current directory, whose
  `cpp/target/host` the reader reads (CR10-A25). The APKBUILD pin (`:alpine-clang23`) is the oracle's provenance, not read.
- **No order to fix:** C++'s `.ae` writer is C's layout (`arbace.repr.cpp/unit-text`), maps sorted (CR10-A15 holds); the judge's
  `.ae` text is that unit text, the forms' and the file form's metadata included through CR6's difference and encoding. The
  forms hold no map but their metadata, which C's layout's `meta-str` writes sorted (its flags, then its entries): the
  `cpp canon-removed` control undoes that sort (queue 773).
- **The samples** (`attach check`, 11:14:35-11:15:27 UTC, its last run; CR10-A26): test/cpp/samples' `classes.cpp` (`:full`, 10 forms),
  `decls.cpp` (17), `vexing.cpp` with `-DN=2 -iquote test/cpp/samples` (`:full`, 3) and `auto.cpp` at gnu++17 (`:full`, 4), the
  tree's samples that include no header; a file that is not there (thrown both ways, its path); four printed both ways the same,
  the three `:full` ones the original text byte for byte; the control refused, `:malformed`, at byte 514, in 71 ms. 62 judged, 0
  failed (55 before). Under 740's judge (queue 773, 760 merged onto ec50708de; 11:59:14-12:00:12 UTC): 90 judged, 0 failed, C++'s
  ten rows the five samples, `cpp print`, `cpp printed back` (the three `:full` samples, in process and attached, the file's
  bytes), `cpp garbled-forms` (at byte 514, 86 ms), `cpp judge controls` (sample 1's value changed five ways of the six, no
  double in it, each refused) and `cpp canon-removed` (`meta-str`'s order undone: 2 of the 5 samples refused, sample 1 first,
  the `.ae` texts differ).
- **The corpora** (`bin/core-kernel attach corpus cpp cpp:LIST,... both 1`, mode `:full`: each file read as the round trip's own
  judge reads it at level 5, under its name, its modelled options and `-iquote` its directory, a coroutines file below C++20 at
  C++20 (CR10-A27); the lists `bin/lib/repr-cpp/pp-check --corpus C --sample N --lists-only` makes, `bin/cppi list samples`;
  the gcc tarball's testsuites extracted by pp-check into `.tmp/cpp-gcc`; stage 0, GOMAXPROCS=4):

| list (its files, bytes) | when (UTC) | files | the same both ways | in process | attached (the server's reader) | start-up | peak: server, client |
|---|---|---:|---:|---|---|---|---|
| test/cpp/samples (9) and gxx-dg-essential (33), 22 KB | 11:15:27-11:15:52 | 42 (212 forms) | 42 | 9.3 s, 4.5 a second | 9.8 s, 4.3 a second (9.5 s) | 2527 ms | 1960, 1959 MiB |
| gxx-old-deja-every-10, 134 KB | 09:22:04-09:23:18 | 323 (1343 forms) | 323 | 43.1 s, 7.5 a second | 22.5 s, 14.4 a second (20.9 s) | 2964 ms | 1540, 1743 MiB |
| c-c++-common-every-10, 462 KB | 09:23:18-09:24:19 | 326 (2954 forms) | 326 | 23.5 s, 13.9 a second | 25.9 s, 12.6 a second (22.9 s) | 3385 ms | 1266, 1272 MiB |
| gxx-dg-every-10, 1.1 MB | 09:24:19-09:29:30 | 1807 (9810 forms) | 1807 | 184.4 s, 9.8 a second | 107.5 s, 16.8 a second (98.1 s) | 2861 ms | 3047, 3095 MiB |
| libstdcxx-testsuite-every-40 (each test includes libstdc++'s headers), 515 KB | 09:29:30-09:59:28 | 244 (1593 forms) | 244 | 1355.5 s, 0.2 a second | 432.0 s, 0.6 a second (429.2 s) | 2407 ms | 3044, 3101 MiB |
| gxx-old-deja whole, 1.6 MB | 09:37:09-09:54:43 | 3229 (14352 forms; 2 thrown) | 3227, then 3229 (below) | 702.0 s, 4.6 a second | 312.0 s, 10.4 a second (291.0 s) | 4311 ms | 2468, 2749 MiB |
| c-c++-common whole, 4.8 MB | 09:54:43-10:04:12 | 3251 (28500 forms; 5 thrown) | 3251 | 241.2 s, 13.5 a second | 267.8 s, 12.1 a second (234.5 s) | 3701 ms | 2670, 2631 MiB |
| gxx-dg whole but 3, in three parts at once, 12.6 MB | 10:47:16-11:12:05 | 18063 (107460 forms; 4 thrown) | 18063 | 1627.2 s, 11.1 a second | 1739.6 s, 10.4 a second (1582.8 s) | 2988-3280 ms | 3319, 3312 MiB |
| gxx-dg's parse/limits-initializer1.C (a 262144-term initializer), its deadline 600 s | 11:08:25-11:14:16 | 1 (20 forms) | 1 | 154.6 s | 162.3 s (144.1 s) | 4554 ms | 3161, 3167 MiB |

  **24799 files read (of the 34280), every one the same both ways (=, CR6's difference, the encodings and the `.ae` texts byte
  for byte), but two of g++.dg on which the reader overflows its stack, the same way both ways (below).** The first five rows
  are the own round trip's recorded lists (`test/repr/cpp/roundtrip-results/own/`: the gate's cpp-essential, cpp-roundtrip and
  cpp-roundtrip-dg parts; gxx-modules' lists are the dg check's, not pp-check's, and not read here); the whole corpora are pp-check's `--sample 1` lists. In process is the slower side where the headers are read: each
  file is read in process first, which fills the header-skim cache (`.tmp/repr-cpp/skim-cache`, keyed by the headers' contents)
  that the attached read then finds (libstdcxx-testsuite's 5.6 s a file against 1.8 s); the values are the same either way, as
  the corpus shows. From 09:37 to 09:59 two runs went at once (libstdcxx-testsuite-every-40 beside gxx-old-deja whole, then
  c-c++-common whole): their times are not comparable with the others'.
- **The finding, and its fix (the judge):** gxx-old-deja's whole run judged 2 files "not =", on which the reader throws a
  NullPointerException: `g++.oliva/ctor1.C` (a dg-error's `A() : x;`, the parser's `skip-balanced!` past the last token, from
  `fn-body`) and `g++.pt/memtemp19.C` (`template S::operator int();`, an explicit instantiation of a conversion template:
  `arbace.repr.cpp.convert/decl-forms`'s `vary-meta` of nil). Both ways the same exception, but the judge took its message, nil
  in process, while the server's reply writes a message-less exception by its printed form (`arbace.attach.server/thrown-head`,
  "java.lang.NullPointerException"). `arbace.attach.check/thrown` now takes the message as the server writes it; the two files
  then judged the same both ways (09:56:58-09:57:08). The two exceptions are repr/cpp's own, outside its recorded lists (the own
  round trip's old-deja sampling holds neither), for repr/cpp's next task.
- **The reader's crashes and its slowest file (gxx-dg whole):** the first whole run (10:04:12-10:24:05) ended with the client's
  process: Go's `fatal error: stack overflow` (a goroutine's 1 GB) in an in-process read, which no handler catches. Read attached
  alone (`attached` mode, the list in three parts, 10:27:20-10:46:08, 18066 items), the server died on two files and the client
  refused each `:died` and attached again: `cpp0x/nsdmi-union6.C` (a union holding an array of itself; `arbace.repr.cpp.sema`'s
  `implicit-list` and `sub-elem` without end) and `cpp2a/paren-init38.C` (a derived aggregate initialized from its base); each
  read in a process of its own dies the same (exit status 2, `goroutine stack exceeds 1000000000-byte limit`, 10:47:24-10:47:37).
  The same crash both ways, judged by hand: a process's death is no value to compare. A third, `parse/limits-initializer1.C`,
  went past the attachment's deadline (120 s, `ARBACE_ATTACH_DEADLINE_MS`): it reads in 146 s in process, and both ways the same
  under a deadline of 600 s (the row above). The gxx-dg row is the rest. The crashes are repr/cpp's (the own round trip's
  gxx-dg-every-10 holds neither file), for its next task; `REPR_CPP_FILE_SECONDS` (300 s) is the round trip's own bound.
- **The judge's control (C++, by hand, 11:16:01):** classes.cpp's `:full` read against itself with its forms' texts dropped
  (`=` still) is refused by CR6's difference (`[:forms 0] "metadata on one side only"`), and with one item's text a byte longer
  (`[:forms 0 :meta :c/text] ...`): the texts are judged, not only the forms.
- **The VM's headers:** cpp/target/libraries.sha256 takes 26 headers from the host's packages at recorded digests; on the VM (arm64)
  6 differ (linux-headers' asm/ and linux/types.h, linux/random.h, which libstdc++'s src/c++11/random.cc reaches) and are left
  out of the tree, as sysroot.bash says: a file that reads them finds them absent on both paths alike; the main host (amd64) has
  them at their digests.
- **Again under 740's stricter judge (queue 773, 760 merged onto ec50708de, 2026-12-18 UTC):** the same lists, stage 0,
  GOMAXPROCS=4, at most three runs at once; `same` now also compares C++'s printed outputs (`prints`). gxx-dg whole but the
  three below, in three parts at once (12:01:12-12:26:14): 18063 files (107460 forms; 4 thrown), 18063 the same both ways;
  gxx-old-deja whole (12:25:34-12:39:03): 3229 (14352 forms; 2 thrown, ctor1.C's and memtemp19.C's NullPointerException), 3229
  the same; c-c++-common whole (12:25:34-12:32:37): 3251 (28500 forms; 5 thrown), 3251 the same; libstdcxx-testsuite-every-40
  (12:28:08-12:51:02): 244 (1593 forms), 244 the same; `parse/limits-initializer1.C` under a deadline of 600 s (12:34:12-12:38:02):
  the same both ways (96.6 s in process, 110.0 s attached). **No file's verdict moved: 24788 the same both ways.**
  `cpp0x/nsdmi-union6.C` and `cpp2a/paren-init38.C` read attached alone (12:40:21-12:40:32): the server dies on each (exit
  status 2), as before. Queue 771's fixes of the five files (`cpp-crashes-771-1218`) are not on this branch: here the five
  behave as in 760's run.
- **Owed:** libstdc++'s testsuite whole (9725 files: about 20 h both ways on one thread at the VM's 7.4 s a file, the headers'
  reads); the two crashes and the two exceptions, again once repr/cpp's next task fixes the reader; gxx-modules' lists (the dg check's);
  C++'s compiled server program (§17.9: `bin/heavy-lock bin/core-kernel attach build cpp`) and `attach check` and the corpora
  against it.

#### Python (repr/python's native reader, queue 786)

- **The reader:** repr/python's native reader (PY9b, no CPython: the native lexer and the generated parser,
  `arbace.repr.python.native/read-dump`, whose text is the helper's dump byte for byte), converted into Python forms
  (`arbace.repr.python.convert/convert`), as `bin/repr-python read` reads a file; the helper's route (tools/pydump's, CPython's)
  stays out, a host toolchain's (CR10-P1).
- **The verbs** (`arbace.attach.python`): `:read` `{:path :main :full :minor}`: the file at `:path` read under the name `:main`
  (absent, the path's last name, as `bin/repr-python read` copies it), `:full` mode `:full` (each node's `:pos`, the tokens,
  the file's `:encoding` and `:bom` in the module's map, so that the print is the file's bytes), `:minor` the grammar (14, the
  default, 3.14.10's; 15, 3.15.2's; another refused, thrown with `:class :minor`, the review's L2). Its value `{:forms [MODULE]}`, MODULE the `(python/module ...)` form, its map last, or
  `{:error ERROR}`, ERROR the `(python/error ...)` form of a file `ast.parse` rejects (CR10-P2); a file the runtime cannot
  decode is refused, thrown with its `:class`, both ways. `:print` `{:forms [MODULE]}`: the module's Python text, mode `:full`'s
  the file's bytes (`full-bytes`) as Latin-1 characters, one a byte, mode `:lines`' the printer's (`print-module`).
- **CR10-A15 (a), the user's rule of 2026-12-18 (no sorted map or set crosses the pipe; readers hand plain maps, printers
  sort):** the reader's maps are plain (`read-string`'s and `convert`'s `into {}`), no sorted collection, and the judge now refuses one
(`kind-refused`, before `python-sorted` runs; control `python judge sees a sorted map`: sample 1's module map made a sorted map,
refused, where b136791a0's judge took it for the same). Its `.ae` writer
  (`write-forms`) prints a map's entries in their order, and stays so; the judge's printer sorts (CR10-P3 (b), queue 786's
  fast-forward, at main's word of 2026-12-18): `arbace.attach.check/python-sorted` rebuilds the value's maps as array maps,
  their entries sorted by their keys' printed forms, before `write-forms` writes Python's `.ae` text for the comparison. Python's
  forms hold maps only as attributes (keyword keys); a dict or set display is a vector in its source's order (`(dict [KEYS]
  [VALUES])`, `(set [...])`) and is not reordered: `d = {'b': 1, 'a': 2, 'c': {'z': 0, 'y': 1}}` read, printed and run on pyi
  prints `['b', 'a', 'c'] ['z', 'y']`. The proof is the control: with `python-sorted` undone, `type_comments.py`'s attached
  value is refused (its module map's `:type-ignores` and `:tokens` come back from CR6 in another order); with it, every file
  below is the same. `bin/repr-python read`'s text and every record are unchanged (442e1dcef's writer sort is undone).
- **The samples** (`attach check`, 2026-12-18 14:11:31-14:13:17 UTC, at 442e1dcef): test/python/samples' `classes.py`, `literals.py`,
  `type_comments.py` (`:full`), `control.py` (`:lines`) and `patterns.py` under 3.15's grammar (`:full`); test/python/errors'
  `future-braces.py` (an error form both ways, "not a chance"); a file that is not there (thrown both ways). Twelve rows, each
  ok: the seven samples; `python print` (five printed both ways the same, the four `:full` ones the file's bytes); `python
  printed back` (the four `:full` samples, in process and attached); `python garbled-forms` (`:malformed` at byte 296, 103 ms);
  `python judge controls` (sample 1's value changed five ways of the six, no double in it, each refused); `python
  canon-removed` (442e1dcef's writer sort, `map-entries`, undone: 1 of the 7 refused, `type_comments.py`, the `.ae` texts
  differ). 102 judged, 0 failed (90 before). After the fast-forward (CR10-P3 (b), 2026-12-18 15:04:43-15:05:40 UTC, the VM): 102 judged, 0 failed, `python
  canon-removed` with `python-sorted` undone, 1 of 7 refused (`type_comments.py`, the `.ae` texts differ); samples, errors and
  synthetic both ways, 226 the same of 226. After the review's fixes (15:29:59-15:30:49 UTC): 108 judged, 0 failed; four more
  samples (M2, L2): test/core/kernel/python-315.py, 3.15-only (`lazy import`, an unpacking comprehension), under `:minor 15`
  forms and under the default an error form; functions.py under `:main "attach/renamed.py"`; classes.py under `:minor 13`,
  refused both ways; and two rows: `python request keys` (the 3.15 file forms with `:minor 15` and an error form without, the
  `:main` the module map's `:file`, the `:minor 13` refusal, each in process and attached: patterns.py reads alike under both
  grammars, so it showed nothing crossing) and `python judge sees a sorted map` (M3). `python canon-removed`: 1 of 11 refused.
- **The corpora** (`bin/core-kernel attach corpus python python:CORPUS[@ROOT],... both`, mode `:full`, the round trip's level 4
  read: test/python/corpora.edn's corpora by id, their files selected as tools/pydump/corpus.py selects them, each count its
  `:files`, refused otherwise since the review's M1 (the root normalized, each path relativized against it: a root with a
  trailing slash had cut every path's first character, a missing root read nothing, both judged rc 0), a read that throws both
  ways reported apart, not counted the same; CPython's Lib/ extracted from the pinned tarball, the site-packages apks fetched by their pins (tools/pydump/
  apks.sha256, aarch64) and extracted; stage 0, GOMAXPROCS=4, the large ones in three interleaved parts at once):

| corpus | when (UTC) | files | the same both ways | in process | attached (the server's reader) | peak: server, client |
|---|---|---:|---:|---|---|---|
| samples, errors, synthetic | 14:13:52-14:14:24 | 226 (2 errors) | 226 | 2.3 s, 97.6 a second | 11.0 s, 20.5 a second (2.4 s) | 835, 858 MiB |
| language-core (11 files, 28302 lines) | 14:14:27-14:16:58 | 11 | 11 | 11.9 s, 0.9 a second | 53.6 s, 0.2 a second (10.2 s) | 1197, 1331 MiB |
| stdlib (335637 lines) | 14:17:17-14:25:46 | 720 | 720 | 106.2 s, 6.8 a second | 506.3 s, 1.4 a second (108.7 s) | 1067, 1195 MiB |
| lib-test (667670 lines) | 14:26:12-14:41:08 | 1153 (4 errors) | 1153 | 200.6 s, 5.7 a second | 961.1 s, 1.2 a second (202.1 s) | 1663, 2090 MiB |
| site-packages (330603 lines, 20 apks) | 14:41:33-14:46:07 | 921 | 921 | 64.6 s, 14.3 a second | 284.4 s, 3.2 a second (65.4 s) | 1333, 1534 MiB |

  The rows above ran at 442e1dcef (its writer sorted, `map-entries`). At the tip after the review's fixes (no reader change):
  samples, errors and synthetic both ways (15:31:17-15:31:35 UTC): 226, the same 226; stdlib and lib-test every 37th
  (15:31:35-15:32:49): 51, the same 51, 0 thrown both ways. The reviewer's sparse runs at b136791a0 (15:20:21-15:22:28): stdlib and
  lib-test every 37th 51 of 51, site-packages every 31st 30 of 30, the small corpora 226 of 226.

  **3020 files read (every one of the corpora but language-core, which lib-test holds), every one the same both ways (CR6's
  difference, the encodings, the `.ae` texts and the printed outputs); none classed.** The errors are the files the corpora record as `ast.parse`'s
  rejections (`:rejected`: errors' two `__future__` programs, lib-test's four tokenizer data files), the same error form both
  ways. lib-test holds language-core, stdlib-tests and lib-test-asyncio. Attached is about 4.8 times the in-process time: the
  server's reader takes what the in-process read takes, the rest is CR6's encoding and decoding of a `:full` module, whose
  tokens (a kind and a text a token) make most of its values; the wall time (stdlib's parts 421-508 s) adds the judge's two encodings,
  `.ae` texts and prints a file.
- **Owed:** the compiled server (`bin/heavy-lock bin/core-kernel attach build python`) and `attach check` and the corpora
  against it; mode `:lines` over the corpora (its forms are `:full`'s without positions and tokens, `full->lines`, CR10-P4).

#### Haskell (repr/haskell's native reader, queue 787)

- **The reader:** repr/haskell's native reader (doc/haskell/NATIVE.md: GHC 9.14.1's lexer, its Happy grammar's tables and
  actions, the Haddock pass; unlit and GHC's C preprocessor natively, the GHC installation read as data), its dump converted into
  Haskell forms (`arbace.repr.haskell/convert-dump`) and written as the forms file `bin/repr-haskell read` writes
  (`arbace.repr.haskell.write/forms-text`), as the round trip reads a module; the helper's route (tools/hsdump on GHC) stays out,
  a host toolchain's (CR10-H2). The read is `native/dump-text`, read-files' body made a function (queue 787; the dumps byte for
  byte HEAD's on 33 modules of the corpus, CPP, .hsc, boot and literate ones among them, in both modes: 66 reads, 2026-12-18
  15:52 UTC), so the attached read and `bin/repr-haskell read --reader native` share it.
- **The verbs** (`arbace.attach.haskell`): `:read` `{:path :file :flags :inst :hspp :full}`: the module's file at `:path` read
  under `:file`, its name relative to the directory the read runs in, which is the path less it (the corpus's
  `src/GHC/Word.hs`; absent, the path's last name), `:flags` GHC's flags as the corpus plans them (absent, none: GHC2021),
  `:inst` the GHC installation's tree (`bin/repr-haskell target derive`'s, no GHC: its LIBDIR, its sysroot; absent, none, for a
  module that needs no preprocessing; a module CPP turns on is then refused, `{:class :request}`, queue 787c), `:hspp` an .hsc
  module's hsc2hs records, `:full` mode `:full`; `:inst` and `:hspp` absolute paths, a relative one refused (CR10-H7). Its value `{:forms FORMS}`,
  FORMS the forms file's text read back by Arbace's reader (what `bin/repr-haskell print` reads), with `:misread` when that text
  does not read back as the converter's forms, or `{:error TEXT}`, the messages `ghc -fno-code` prints for a module GHC rejects.
  The converter's own forms hold its literals as records (`arbace.repr.haskell.syntax/Lit`, a value with its spelling and line),
  which CR10-A15 (a) refuses; they never leave the reader (CR10-H1). `:print` `{:forms FORMS}`: the module's Haskell text
  (`print-module`: mode `:full`'s the original text, a CPP module's module view; else the braces layout).
- **CR10-A15 (a):** the forms' maps are the reader's, plain, no record; the judge refuses one (`kind-refused`; control `haskell
  judge sees a record`: sample 1's converter forms, their Lits, refused; its value, the forms file's read back, the same). The
  writer prints a map's entries in their order (the `hs/module` form's `:config`; a mode `:full` form's `:hs/text` in its
  metadata), which CR6 does not keep, so the judge's printer sorts (`haskell-sorted`, CR10-P3 (b)'s rule, CR10-H4), the maps
  of the metadata too (the first corpus run, with the metadata's maps unsorted, judged 6 modules' `.ae` texts different, their
  values `=`: `:hs/text {[145 7] "0xDC80" [145 26] "0xDD00"}`; sorted, the 6 the same, 16:14:15 UTC).
- **The samples** (`attach check`, 2026-12-18 16:44:17-16:45:36 UTC, 79 s for every crop): test/haskell's `Shape.hs` (`:full` and `:lines`),
  `full/Space.hs`, `r6/Bird.lhs` (literate), `r6/Str.hsig` (a signature), `r6/Boot.hs-boot` (a boot file), `r6/User.hs` read
  under `:file "r6/User.hs"`, `errors/ExtLambdaCase.hs` under Haskell2010 (the messages both ways) and with `-XLambdaCase`
  (forms), a file that is not there (thrown both ways); none needs preprocessing, so the gate's step needs no installation (the
  corpora's, .tmp's). Rows: the ten samples; `haskell print` (8 printed both ways the same, the `:full` ones the module's text);
  `haskell printed back` (5); `haskell garbled-forms`; `haskell judge controls` (6 ways of 6, a double among the forms);
  `haskell canon-removed` (`haskell-sorted` undone: 8 of 10 refused, the `.ae` texts differ); `haskell request keys` (`:file`
  the module's `:file` both ways; `:flags` the messages without `-XLambdaCase`, forms with it, both ways); `haskell judge sees a
  record`. 125 judged, 0 failed (108 before). Since queue 787c (CR10-H7), where the GHC installation is here (`ARBACE_HASKELL_INST`,
  else the checkout's `.tmp/repr-haskell/target/derived`), three samples more (`crop-extra`): test/haskell/cpp/Trad.hs (`#include`,
  `#define`, `#if`) with `:inst`, the same without (refused both ways, `{:class :request}`), and an .hsc module's hsc2hs output
  with its record (the installation's `hsc/ghci/GHCi/Utils.hs`, ghci's flags) with `:inst` and `:hspp`; and the row `haskell
  installation keys` (Trad.hs's options' `:cpp` both ways, the refusal both ways, Utils.hsc's options' `:hsc2hs` both ways).
  A module CPP turned on prints its module view, so `haskell print` and `printed back` compare it both ways only
  (`hs-original`). The gate's checkout has no installation: there the row says "not run" and the three are not read.
- **The corpora** (`bin/core-kernel attach corpus haskell haskell:CORPUS[@ROOT],... both`, mode `:full`, the text level's read,
  the installation `ARBACE_HASKELL_INST`, by default `bin/repr-haskell target derive`'s, made here in 8 s at 15:42 UTC, its
  .hsc outputs the pinned pack's (BORROWED, as the round trip's)): `ghc-9.14.1` is repr/haskell's corpus, its plan's 1345
  modules, .hsc modules and boot files under the extracted tarball, each under its package's flags, the installation's products
  placed first (`hs-place`, never into the checkout's tree); `samples`, `synthetic`, `nofib` and `testsuite` are
  test/haskell/eval-corpora.edn's, their files as `bin/hsi pins --count` measures them (`hs-measured`: nofib's whole tree, 628,
  its `:where`'s seven suites holding 611), read under GHC's default flags. Refused before any read (queue 787c's additions in
  CR10-H6): an installation without its LIBDIR and settings, a root that is not a directory, an `@ROOT` for a corpus of the
  checkout's (samples, synthetic), a selection whose count is not the plan's or `:files` or whose digest is not `:digest`
  (bin/hsi's files_measure), the boot libraries' tree whose extraction marker does not name the tarball's SHA-256, a planned
  module that is not there (before `hs-place` writes anything; the .hsc modules' outputs after). Stage 0,
  GOMAXPROCS=4, the large ones in three interleaved parts at once:

| corpus | when (UTC) | files | the same both ways (of them GHC's messages) | thrown both ways, classed | in process | attached (the server's reader) | peak: server, client |
|---|---|---:|---:|---:|---|---|---|
| samples, synthetic (12369 lines) | 15:52:36-15:57:18 | 63 | 63 (0) | 0 | 50.9 s, 1.2 a second | 105.6 s, 0.6 a second (49.9 s) | 1537, 1704 MiB |
| ghc-9.14.1, the boot libraries (338146 lines) | 16:45:54-17:01:21, at f452d373a | 1345 | 1339 (0) | 6 | 490.1 s, 2.7 a second | 912.7 s, 1.5 a second (481.8 s) | 2409, 2444 MiB |
| nofib (110659 lines) | 16:31:58-16:41:55 | 628 | 601 (21) | 27 | 126.0 s, 5.0 a second | 228.5 s, 2.7 a second (124.9 s) | 1327, 1315 MiB |
| testsuite (311309 lines) | 16:14:24-16:31:12 | 11227 | 10608 (336) | 619 | 717.4 s, 15.6 a second | 1146.5 s, 9.8 a second (692.2 s) | 2069, 2105 MiB |

  13263 files, 12611 the same both ways, 652 thrown both ways alike, 0 different. The boot libraries' row is its second run, at
  f452d373a (the first, 16:01:49-16:13:22, before the metadata's maps were sorted: 1333 the same, the 6 above different, the 6
  thrown; in process 368.0 s, attached 687.0 s); nofib's and the testsuite's ran with f452d373a's reader and judge before its
  commit; samples and synthetic before the metadata's sort (none of their 63 differed).

  **Every read judged is the same both ways; none differs.** A read that throws, in process and attached alike (the same
  message), is not judged and is classed (the `THROWN` lines, `.tmp/787/classify.py`'s classes): the boot libraries' 6 are R5's
  modules whose text is another file's (a CPP `#include` of Haskell source: bytestring's `ReadInt`, `ReadNat`, os-string's and
  filepath's `Posix`, `Windows`), which do not convert in mode `:full` (doc/haskell/HASKELL-NOTES.md, R5;
  roundtrip-ghc-9.14.1-text-tree-known.edn's header; `bin/repr-haskell read --full` of their native dumps fails the same way,
  2 of 2 tried): read in mode `:lines`, the 6 are the same both ways (16:32:07 UTC). The testsuite's 619 and nofib's 27, by class:

  - **Mode `:full` only, 284** (the testsuite's 257, nofib's 27): read again in mode `:lines` (16:42-16:44 UTC), each is the same
    both ways: mode `:full`'s token check refuses the conversion (`arbace.repr.haskell.full`, "the full layout prints X where the
    source has Y": 236, among them nofib's 14 hartel programs, generated code, and GenUtils.lhs), the converter's `not a name` in
    `:full` (36), a literate module's places in `:full` (nofib's 12 `.lhs`, "Range [A, B) out of bounds").
  - **In both modes, 362:** a construct the converter does not convert (332: Template Haskell quotes 166, an expression 77, a
    statement 46, a name 20, a type 9, a GADT telescope 9, record update fields 4, a splice declaration 1), an `ANN` pragma (16,
    "Don't know how to create ISeq from: arbace.lang.Symbol"), a forms text Arbace's reader refuses (2, `\x` escapes: printer
    tests), the preprocessing (7 a test's own header absent, the test's Makefile or flags make it; 3 an unterminated `#if`, an
    `#error`, unlit), the reader (a stack overflow on parsing001.hs, a range out of bounds on T3389.hs).

  These are the converter's and the preprocessing's limits over a corpus repr/haskell's round trip does not hold (its corpus is
  the boot libraries'), each the same in process as attached; none is CR10's. The `{:error}` values (the testsuite's 336, nofib's
  21) are modules GHC rejects under the default flags (should_fail tests; programs needing their Makefile's flags), the
  same messages both ways. Attached is about 1.9 times the in-process time on the boot libraries (1.6 on the testsuite, 1.8 on nofib): the
  server's reader takes the in-process time, the rest is CR6's encoding and decoding of mode `:full`'s forms, whose metadata
  (`:hs/pos`, the tokens' places) make most of a module's values.
- **The review's findings (queue 787c, `.tmp/worktrees/q/reports/787-review.md`):** H1, a corpus run passed when every read threw
  (a fake installation, a LIBDIR naming no tree: "0 the same both ways, 6 thrown both ways alike", status 0): the installation's
  settings checked before any read, and a run fails when it judges no value or when a corpus's thrown reads pass their bound
  (test/core/attach-thrown.edn, CR10-H6), for every crop's corpus run. M2, only the count checked: the digest (Haskell's eval
  corpora and Python's corpora, `sums-digest`: the `sha256sum` lines bin/hsi and tools/pydump/corpus.py hash) and the boot
  libraries' extraction marker. L1, a value with `:misread` counted the same: a `MISREAD` line, counted apart, the run failed.
  L2, a CPP module without `:inst` threw a NullPointerException: refused, `{:class :request}` (`arbace.repr.haskell.native/preprocess`
  throws `{:class :no-installation}`, the verb refuses). L3, `hs-place` wrote into a wrong root before the plan's check refused it,
  and its guard knew the worktree only: the modules checked first, and the main checkout (`git rev-parse --git-common-dir`'s
  parent) guarded too. L4, the gate never sent `:inst`, `:hspp` or CPP: the samples above, where the installation is. L5, the
  record row's "kind-refused undone" detail compared a value with itself: now the converter's forms against their CR6 round trip
  (the records become maps, which CR6's difference does not see; the printed outputs differ). L6, an `@ROOT` for samples or
  synthetic was ignored (refused, Python's corpora too) and a relative `:hspp` resolved against the process's directory
  (refused, CR10-H7). Each with its control, failing before and passing after (d6eabdea5's check.ae, haskell.ae and native.ae on
  ARBACE_PATH before the tree's, 2026-12-18 17:37:15-17:44:32 UTC; `.tmp/787c/`). `attach check` at 787c: 129 judged, 0 failed
  with the installation (17:37:15-17:38:38), 126 without (`haskell installation keys` not run, 17:44:52-17:46:13). Sparse runs
  under the new verdict (17:46:18-17:49:32, both ways): nofib every 4th, 157 files, 151 the same, 6 thrown (bound 27);
  ghc-9.14.1 and the testsuite every 40th, 315 files, 300 the same, 15 thrown; Python's stdlib every 30th and samples, 25 the
  same, none thrown: each status 0.
- **Owed:** the compiled server (`bin/heavy-lock bin/core-kernel attach build haskell`, its src/ a copy of arbace/repr/haskell,
  a crop path) and `attach check` and the corpora against it; mode `:lines` over the corpora; the testsuite and nofib under
  their tests' own flags (all.T's, the Makefiles').
- **Known reader limits (decision 42, (b), the user 2026-12-19, relayed by main).** The 652 thrown reads above are neither a
  justified rejection (no corpus expects them to fail; queue 815's rule lets a record justify only those) nor left as unjudged
  counts: they are a class of their own, the reader's known limits, recorded with their evidence and an upper bound, apart from
  the justified rejections, so that a new crash still fails by name. test/haskell/attach-limits.edn holds each as `[ID CLASS
  MESSAGE]`, CLASS one of its `:classes`, each with its `:evidence` (which limit, and where): `:full-include` 6 (the boot
  libraries' R5 modules), `:full-layout` 236, `:full-literate` 12, `:converter-not-a-name` 36 (mode `:full` only, above),
  `:converter-construct` 332, `:converter-ann` 16, `:forms-escape` 2, `:cpp-include` 7, `:cpp-directive` 3, `:reader-crash` 2
  (in both modes): ghc-9.14.1 6, testsuite 619, nofib 27, each corpus's count its bound in test/core/attach-thrown.edn, which
  stays the class's upper bound. Written from a read in process on stage 0 of every file of the three corpora (2026-12-19
  07:15:46-07:28:01 UTC: 1345, 11227 and 628 files, the derived installation of queue 787's worktree), each message classed by
  queue 787's patterns, the 652 the 787 run's (by class, the same counts). `arbace.attach.check/known-limits` (Haskell's
  `hs-known-limits`, which refuses a row of no class or no message, an id twice, and a corpus whose rows are not its bound): a
  corpus run counts a thrown read whose id and message are a row's (`LIMIT ID: CLASS`, the summary's "N known limits"), fails by
  name on any other (`UNRECORDED ID: not a recorded limit`, or the record's message where the id is a row's), and fails on a
  recorded limit whose read now gives a value (`LIMIT PASSES NOW ID`, as Java's records judge a known failure that passes: the
  row removed and the bound lowered with the fix). C's `:eval-limits` (item 31: stage 0's evaluated read past its stack) stays its
  own class, a host's limit, not merged. Controls: `attach check`'s `haskell known limits` row (with a stand-in record: a thrown
  read recorded, under its bound, passes both ways; over a bound of 0 it fails by BOUND; recorded with another message it fails
  by name; a recorded limit whose file reads fails as passing now; and the real record loads, 652 rows); an injected crash
  (an overlay of arbace/attach/haskell.ae throwing on nofib's imaginary/ programs; nofib every 5th, mode local): 017e1e4a0's
  check.ae status 0 (6 thrown, within 27), this tree's status 1, the 3 injected `UNRECORDED` by name and the 3 recorded
  `LIMIT`. Whole runs here: nofib both ways, 628 files, 601 the same, 27 known limits, status 0 (017e1e4a0's: status 0, by its
  bound only; 07:29:02-07:39:11 UTC); the testsuite in process, 11227 files, 619 known limits, status 0 (07:41:26-07:51:28);
  ghc-9.14.1 in process, 1345 files, 6 known limits, status 0 (08:06:36-08:12:30; its run both ways stopped at the kernel
  script's 1500 s timeout, status 124, the host shared with other runs: both ways, as for the testsuite's, the main host's).
  `attach check`: 217 judged, 0 failed (08:06:26-08:09:57, with the installation).
  - **Owed reader findings among the rows (815's second review, L2).** Fourteen rows are not limits of the converter but reader
    bugs, each owed a fix (after-tag 45): the 12 `:full-literate` rows (a literate module's unlit offsets mapped back reversed,
    "Range [A, B) out of bounds" with B < A), T3389.hs (an index out of bounds on an empty text's range) and parsing001.hs (a
    stack overflow). Each row carries `{:reader-bug "after-tag 45: ..."}`: still matched by id and its whole message (no
    rejection passes silently), its `LIMIT` line naming it an owed reader finding and the summary counting them ("N known
    limits (decision 42; R of them owed reader findings)"). parsing001.hs's row also carries `{:evaluated-only true}`: its
    overflow is an evaluated read's (stage 0's evaluator depth, as C's `:eval-limits`), so a read of it by a compiled server
    (`evaluated-read?`: attached only, to a compiled crop program) is not that row's and fails by name. The reader is not fixed
    here. "LIMIT PASSES NOW" now says the read "gives a value (forms or an error form)" (L3): a recorded limit whose module now
    gives GHC's rejection fails the same way.
  - **Haskell's error forms (815's second review, M1).** A module the reader newly rejects is a value `{:error TEXT}`, judged by
    equality alone while `error-records` had no `:haskell` (the review's probe: a `[d|` quote added to nofib's bernouilli,
    "1 error ... 0 thrown", status 0, nothing named). Now `:haskell`'s record has every corpus `:unchecked` (GHC's own
    rejections under each file's flags, the record, owed): each error form is `UNCHECKED ERROR ID` and a run without `--owed`
    fails (no gate step runs Haskell's corpora; a run by hand passes `--owed`).

#### OCaml (repr/ocaml's native reader, queue 788)

- **The reader:** repr/ocaml's native reader (arbace.repr.ocaml.native, the reader of the round trip since 2026-11-07, OC170:
  OCaml 5.5.0's lexer and parser ported, no ocamlc and no ocdump), the helper's dump text it writes
  (`arbace.repr.ocaml.parser/dump`, and in mode `:full` the layout's, `native/layout-text`) converted into OCaml forms
  (`arbace.repr.ocaml.convert/convert`, `convert-full`), written as the forms file `bin/repr-ocaml read` writes (`write-forms`,
  `read-check`) and read back (CR10-O1). The helper's route (tools/ocdump on the host's compiler-libs) stays out, a host
  toolchain's (CR10-A14 (c)).
- **The verbs** (`arbace.attach.ocaml`): `:read` `{:path :file :full :toplevel}`: the file at `:path` read under `:file` (the
  dump's file name, in the file form's metadata; absent, the path's last name, as `bin/repr-ocaml read` names it; a corpus's
  path relative to its base, as the round trip's native read names it), `:full` mode `:full` (the layout in the metadata's
  `:layout`, `bin/repr-ocaml read --full`), `:toplevel` a toplevel script (ocdump's `--use-file`; else an interface for an
  `.mli`, an implementation otherwise). Its value `{:forms [FILE]}`, FILE the `(ocaml/impl ...)`, `(ocaml/intf ...)` or
  `(ocaml/toplevel ...)` form, or `{:error ERROR}`, the `(ocaml/error KIND MESSAGE)` form of a file the parser (in mode
  `:full`, or the layout's lexer) rejects. `:print` `{:forms [FILE]}`: mode `:full`'s the file's bytes (`full-text`, a byte
  mark its byte) as Latin-1 characters, one a byte; else the printer's text (`print-file`). The contract, for a client: the
  string's encoding follows the file form's `:mode`. When it is `:full`, encode the string as ISO-8859-1 to get the file's
  bytes (as UTF-8 it would double every non-ASCII byte); otherwise it is decoded text, written as UTF-8. Python's crop
  (786) has the same rule (queue 788's review, L3).
- **CR10-A15 (a):** the forms' maps are the reader's, plain; the writer writes a map's entries in their order (the file form's
  `{:file :ocaml :mode :layout}`, a node's attributes), which CR6 does not keep, so the judge's printer sorts (`ocaml-sorted`,
  CR10-P3 (b), CR10-O4); the control `ocaml canon-removed` (the sort undone: 5 of 10 samples refused, the `.ae` texts differ).
  The forms hold no double (a float constant is its text, `(float "1.5")`): the judge's controls change sample 1's value 5
  ways of the 6, each refused.
- **The samples** (`attach check`, 2026-12-18 18:12:36-18:14:13 UTC): test/ocaml/samples' `core.ml` (`:full` and `:lines`),
  `core.mli`, `classes.ml`, `effects.ml` (`:full`), `modules.ml` (`:lines`), `ops.ml` read under `:file "attach/ops.ml"`
  (`:full`), `types.ml` read as a toplevel script (`:toplevel`), test/ocaml/errors/lexer_01.ml (the lexer's error form both
  ways), a file that is not there (thrown both ways). Rows: the ten samples; `ocaml print` (8 printed both ways the same, the
  `:full` ones the file's bytes); `ocaml printed back` (5); `ocaml garbled-forms`; `ocaml judge controls`; `ocaml
  canon-removed`; `ocaml request keys` (`:file` the file form's `:file` both ways, `:toplevel` an `ocaml/toplevel` form both
  ways). 145 judged, 0 failed (129 before, with the GHC installation here).
- **The corpora** (`bin/core-kernel attach corpus ocaml ocaml:CORPUS[@ROOT],... both`, mode `:full`, the text level's read;
  stage 0, GOMAXPROCS=4, the three parts at once): every corpus of test/ocaml/corpora.edn, its `.ml` and `.mli` files under its
  paths as `bin/repr-ocaml`'s corpus_list selects them, each read under its path relative to the base. Refused before any
  read: a base that is not a directory, an `@ROOT` for the samples (the checkout's), a selection whose count is not `:files` or
  whose digest is not test/core/attach-corpora.edn's (CR10-O2: measured from fresh extractions of the pins, the SHA-256 of
  ocaml-5.5.0.tar.xz and the ten opam tarballs checked first, go-whim's whiml at its commit and tree hash; every count and line
  count the corpora file's).

| corpus | when (UTC) | files | the same both ways (of them error forms) | thrown | in process | attached (the server's reader) | peak: server, client |
|---|---|---:|---:|---:|---|---|---|
| testsuite (179633 lines) | 18:15:54-18:22:55 | 1862 | 1862 (61) | 0 | 96.2 s, 19.3 a second | 161.4 s, 11.5 a second (95.1 s) | 1210, 1270 MiB |
| stdlib, compiler-sources, compiler-backend (227179 lines) | 18:15:54-18:25:28 | 744 | 744 (2) | 0 | 125.9 s, 5.9 a second | 222.5 s, 3.3 a second (124.3 s) | 1215, 1233 MiB |
| whiml, samples, the ten opam corpora (152744 lines) | 18:15:54-18:25:10 | 556 | 556 (17) | 0 | 120.2 s, 4.6 a second | 216.7 s, 2.6 a second (120.3 s) | 3422, 3631 MiB |

  **3162 files (559556 lines), every one the same both ways; none thrown, none different.** The 80 error forms (the
  testsuite's 61, yojson's 11, astring's and cmdliner's 2 each, fmt's and uutf's 1, the stdlib's 2 templates) are the files
  test/ocaml/read-results.edn records as the native parser's rejections, each passing there by its own verdict (OC213 (a): the
  testsuite's by their tests' references; the opam set's and the stdlib's as their builds read them, a toplevel script's or
  a template's read); read again as a list of those 80 (18:25:55-18:26:02 UTC), each an error form both ways, so the counts per corpus
  are the same files. OCaml's bounds in test/core/attach-thrown.edn are 0 for its 16 corpora. Attached is about 1.7 times
  the in-process time (1.8 on the compiler's sources): the server's reader takes the in-process time, the rest is CR6's
  encoding of mode `:full`'s layouts. The three parts ran at once on the VM's 8 cores (4 threads each): their rates are not
  one run's alone. whiml's files (7 of 58479 lines) make the third part's peak.
- **The controls (queue 788):** a stdlib tree of the same 150 files, `stdlib/list.ml` one line longer: refused by its digest
  (status 1), the pinned tree's accepted (status 0; 18:26:16-18:26:18 UTC); a list of two OCaml reads that throw: `BOUND ocaml allthrow` and
  `NOTHING JUDGED`, status 1 (18:26:18-18:26:23 UTC); a server that drops `:file` and `:toplevel` (an ARBACE_PATH overlay of
  server.ae, 18:26:33-18:28:07): `attach check` 145 judged, 7 failed, OCaml's `request keys` and its samples 7 (`[:forms 0 2
  :file] "attach/ops.ml" against "ops.ml"`) and 8 (`ocaml/toplevel against ocaml/impl`), and Haskell's four that send `:file`;
  the judge's controls and `canon-removed` above; `bin/core-kernel attach embedded` (18:28:07-18:29:37): PASS, 226 embedded
  namespaces, 214 loaded with them, none a crop path (arbace/attach/ is `excluded` and a crop path, CR10-A28 (a)).
- **The compiled server (CR10-A28 (a)):** `bin/core-kernel attach program ocaml DIR` (18:29:37-18:29:45) copies into src/ the
  16 files of `arbace_crop_paths` the server loads, each under one of OCaml's sources, the key's (`crop-sources*`'s `:ocaml`:
  arbace/repr/ocaml.ae, arbace/repr/ocaml/, arbace/attach/ocaml.ae, with `server-sources`): the attach layer's three
  (arbace/attach.ae, server.ae, ocaml.ae), the kernel's two and repr/ocaml's eleven (actions, ast, convert, doc, docstrings,
  lex, native, parser, print, report, tables; arbace/repr/ocaml.ae, the command line, is not loaded). OCaml's key at this
  tree: 5e166696800fc2a8e2f61eda9981316d74e495822c5a3f0b0c85d8b3362bfc16.
- **Owed, the main host's:** `bin/heavy-lock bin/core-kernel attach build ocaml`, then `attach check` and the corpora against
  the compiled program (`ARBACE_ATTACH_OCAML=$(bin/core-kernel attach path ocaml)`); the corpora in mode `:lines`.

#### Go (repr/go's native reader through `arbace.repr.go.annotate/read`, queue 789)

- **The entry** (CR10-G1, main's call, carried: the main session, 2026-12-19): attach go reaches repr/go's reader only through
  `arbace.repr.go.annotate/read`, a public function that does not exit. It is new in queue 789; `-main read`, what
  `bin/repr-go read` runs, is now a thin wrapper over it.
  - `read` takes one corpus spec (a map, as `-main read` reads its SPEC file) and returns data: `read-corpus`'s
    `{:status :corpus :dumps}`, with `:jobs`, one map per job in the spec's order. Each job map holds `:key`, `:package`,
    `:status` (`ok`, `errors` or `fail`), `:tsv` (the job's summary line, as `DIR.tsv` holds it), `:errors` (the count of the
    checker's errors), and `:fail`, `:rejected` and `:syntax-errors` when they apply.
  - A converted job (no `:fail`, no `:rejected`) also has `:forms`: the package file's forms but its `load` forms, then the forms
    of each file it loads, in order. Each file is read as `arbace.repr.go/read-all` reads it, so the forms keep their lines.
  - `read` writes into DIR only when asked (`:out`). Without `:out`, the forms files go into a temporary directory, which is
    removed before `read` returns.
  - `-main read` passes `:out`, its pool and `:values false` (no forms read back), so it writes the same files and `DIR.tsv` as
    before and exits as before.
  - The diff to annotate.ae is three changes: the new `read` (with `(:refer-clojure :exclude [read])` in the `ns` form);
    `read-corpus` returning its results as `:results`, which its docstring already promised; and `-main`'s read branch calling
    `read`. No other function is renamed or reformatted, and every private function stays private.
- **Why not a path of tamago/ or go/arbace/repr/go/internal/:** these are on CLAUDE.md's entangled list today: tamago/goroot's
  go/parser forms, the dumper generated from them, gc's syntax for its error words, and `arbace.box.plan` in the loader. The
  box's resolution (BX1-BX10 (a), ruled 2026-12-17) moves what repr/go reads there to golang/std and cmd after the tag and
  the re-seed.
  - Through the public entry, attach go names none of these. It does not pass even `:forms`; repr/go's own default stands.
  - So the dependency moves with repr/go when the box is resolved, and attach go does not change.
- **Stage 0 evaluates annotate.ae from the checkout.** repr/go is embedded in the base, and the checkout's annotate.ae now
  differs from stage 0's copy. So RT.toolSource loads the checkout's file and evaluates it, until the next re-seed compiles
  it again.
  - Only that file is affected. The loader, the converter, the layout, goi's checker, and the dumper and go/parser of goi's
    table stay compiled.
  - The cost is not seen: `-main read` of the six packages below took 9.9 s before and 10.4 s after.
- **Proof of no change** (2026-12-19 00:53-00:55 UTC): `-main read --full` was run with 650406526's annotate.ae (an
  ARBACE_PATH overlay) and with this tree's, on two specs:
  - six std packages for tamago/amd64 (unicode/utf8, strconv, errors, sort, container/list, encoding/hex);
  - twelve of $GOROOT/test's programs for linux/amd64. Five of them go/parser rejects (syntax/semi1, semi3, chan1, vareq,
    import), so their summary lines say `fail` in gc's words. syntax/typesw.go's conversion fails. Three programs have the
    checker's errors (alias2, assign, append1), and three are plain (235, 64bit, helloworld).

  In both runs, every file under DIR is the same byte for byte (22 files, and 12). `DIR.tsv` is the same byte for byte
  apart from its column of milliseconds. The logs are the same apart from times, and the exit statuses are the same (0, and 1
  for typesw's FAIL).

  strconv was read twice in one process (`read`, no `:out`, mode `:full` and `:lines`), with fmt, net/url and encoding/json read
  between. Its forms were the same both times, metadata included (200115 and 61705 characters printed with `*print-meta*`).
  The job maps differ only in `:tsv`'s milliseconds, so no state of the warm sessions leaks into a later read. The first read
  took 6.7 s and the second 0.4 s.

  `read` with `:out` wrote `go/strconv.ae` and returned the same forms. Without `:out`, it left nothing in the temporary
  directory.
- **The verbs** (`arbace.attach.go`):
  - `:read` reads one package or one program: `{:package | :path, :with :dir :goroot :goos :goarch :full}`.
    - `:package` is an import path of the standard library: the loader's mode `:packages`, in GOROOT/src. A pattern (`...`,
      `std`, `cmd`, `all`) is refused before any read (`{:class :request}`, 789's review, L3); before, the loader read every
      package it matched and the count refused them after (std: 379 packages, 159 s).
    - `:path` is a Go file read as a program: mode `:files`, as `bin/repr-go` reads $GOROOT/test's programs.
      - `:with` names the program's other files, relative to the file's directory, as a test's action line names them
        (cmplxdivide.go's `// run cmplxdivide1.go`; gocmp's rule, `go-with` in the check).
      - `:dir` is the load's directory, by default the file's own. $GOROOT/test's programs are read from GOROOT/test, as
        `bin/repr-go` reads them.
      - The forms do not name the directory (a program's namespace comes from the file's path), but the conversion can depend
        on it. codegen/fuse.go converts from GOROOT/test (57 forms) and fails from test/codegen (an empty
        IndexOutOfBoundsException, every time, in either order). That is repr/go's, noted for it, not 789's.
    - `:goroot` defaults to ARBACE_GOROOT, else /root/tamago-go. `:goos` and `:goarch` default to tamago and amd64. `:full`
      is mode `:full`.
  - Its value is one of three:
    - `{:forms FORMS}`, with `:checker-errors N` and `:first-error MESSAGE` when goi's checker reports type errors, as the
      summary line gives them;
    - `{:error (go/error :syntax TEXT)}` when go/parser rejects a file, TEXT gc's syntax errors as gc prints them, else
      go/parser's message;
    - a throw: a conversion that fails throws (`{:class :reader}`, CR10-G3), and so does a request the loader finds no package
      for. For an import path that does not exist, that is the loader's own NullPointerException, which is repr/go's
      behaviour.
  - `:print {:forms FORMS}` gives the package's Go files, `[[NAME TEXT] ...]` in their names' order (a vector, not
    `print-forms`' sorted map, CR10-A15 (a)). In mode `:full` each text is the original; in mode `:lines` each form is on its
    recorded line, as `bin/repr-go print` lays it out.
- **CR10-A15 (a):** the forms are read back, so their maps are the reader's (a go/package form's `:config`, and the metadata:
  `:line` and `:column`, `:go/comments`, `:go/pos` and the rest of mode `:full`). The judge's `.ae` text is the forms printed
  with their metadata, one form a line, after `go-sorted` (haskell-sorted's walk; CR10-P3 (b), CR10-G5).
  - The control `go canon-removed`: with the sort undone, 10 of 15 samples are refused, because the `.ae` texts differ (since
    789's review, 11 of 17).
  - The judge's controls change sample 1's value each way that applies, each refused. Sample 1 was unicode/utf8, which holds
    no double, so they ran 5 ways of the 6. The claim that Go's forms hold no double was wrong (789's review, L1): math holds
    200 and math/cmplx 33, the checker's constant values. Since the review, sample 1 is math/cmplx (`:full`), and all 6 ways
    run, the double's among them.
- **The samples** (`attach check`, 2026-12-19 01:56:27-01:59:01 UTC, 166 judged, 0 failed; 145 before):
  - std packages: math/cmplx (`:full`, its forms with doubles, since 789's review), unicode/utf8 (`:full` and `:lines`), strconv (`:full`, five files), errors (`:lines`), and container/list
    (`:full`) for linux/arm64;
  - a package the loader finds nothing of (thrown both ways), and since 789's review a pattern, unicode/... (refused both
    ways before any read);
  - $GOROOT/test's programs, read from GOROOT/test unless said:
    - helloworld.go (`:full` and `:lines`);
    - cmplxdivide.go `:with ["cmplxdivide1.go"]` (mode `:lines`; its `:full` forms are the largest);
    - codegen/fuse.go `:full`, from GOROOT/test (57 forms) and from its own directory (thrown both ways);
    - syntax/semi1.go, a `go/error` in gc's words both ways;
    - assign.go, whose value carries the checker's 6 errors;
    - syntax/typesw.go, whose conversion fails (thrown both ways, `{:class :reader}`);
    - a file that is not there (refused both ways, `{:class :request}`).

  The rows:
  - `go print`: 10 printed both ways the same, the `:full` ones the original text;
  - `go printed back`: 5 samples printed back to their files byte for byte, from the value read in process and from the
    attached one;
  - `go garbled-forms`, `go judge controls` and `go canon-removed` (10 of 15);
  - `go request keys`, each both ways: `:goos` and `:goarch` are the go/package's `:config`; `:full` gives `:positions
    :full`, else `:lines`; `:with` gives cmplxdivide's two files; `:dir` gives fuse.go's forms, and from its own directory a
    throw; assign.go's `:checker-errors` and semi1.go's error form match.

  The program samples need $GOROOT/test (`crop-extra`), which every repr/go step reads. core-attach now declares Go's inputs
  (`:repr-go`), the host `:go` and the two pins seed/goroot.sha256 and seed/goroot-test.sha256. The step took 154 s, against
  63 s without Go. Go's share is about 26 s of reads in process (strconv's `:full` 6.1 s cold, assign.go's 7.9 s for linux's
  std session), the same attached, and the judge's texts.
- **The corpora** (`bin/core-kernel attach corpus go go:CORPUS[@GOROOT],... both`, mode `:full`, stage 0, GOMAXPROCS=4, one
  run at a time):
  - std: the standard library's packages for tamago/amd64.
  - test: $GOROOT/test's programs for tamago/amd64.
  - linux-errtest: its error tests of one program for linux/amd64.

  Each corpus is test/repr/go/native-check-ids.edn's ids: bin/repr-go native-check's denominator, which needs no gocmp.

  Refused before any read: a GOROOT whose VERSION and src/ do not hash to seed/goroot.sha256's pin (std), or whose test/ does
  not hash to seed/goroot-test.sha256's (test, linux-errtest). The hash is computed as bin/lib/seed-go.bash computes it, in
  about a second here (CR10-G4).

| corpus | when (UTC) | reads | the same both ways (of them error forms) | thrown | in process | attached (the server's reader) | peak: server, client |
|---|---|---:|---:|---:|---|---|---|
| std, every 10th package | 01:14:34-01:16:45 | 38 | 38 (0) | 0 | 37.8 s, 1.0 a second | 54.9 s, 0.7 a second (37.7 s) | 1977, 2034 MiB |
| test, every 10th program | 01:28:05-01:29:48 | 171 | 171 (0) | 0 | 24.7 s, 6.9 a second | 41.3 s, 4.1 a second (24.8 s) | 2171, 2012 MiB |
| linux-errtest, every program, in two lists (234, 425) | 01:38:04-01:46:10 | 659 | 595 (73) | 64 | 114.2 s, 5.8 a second | 196.5 s, 3.4 a second (114.4 s) | 5218, 5462 MiB |

  **linux-errtest whole:** every read is the same both ways or thrown both ways alike, and none differs.
  - It was read as two lists (`list:FILE`, mode `list`'s items), split before fixedbugs/issue13559.go. A whole run in one
    process (01:29:48-01:35:57) ran out of memory: the client process, at 6.1 GB in use, needed a 256 MiB block while goi's
    checker folded issue13559's `1e10000000` (a MutableBigInteger shifted 2^31 bits). Run alone, the second list peaks at 2
    GiB. The VM's limits are `ulimit -v` 8 GiB and GOMEMLIMIT 6 GiB; the main host's whole runs have room.
  - An earlier whole run, reading each program from its own directory instead of GOROOT/test (01:05:39-01:11:59, before
    `:dir`), gave the same counts: 595 the same (73 error forms) and the same 64 thrown. It was faster (9.2 reads a second in
    process), because a program at a directory's top reads no others; the run here is the one as bin/repr-go reads.
  - The 73 error forms are the record's 73 rejected files (`:rejected 73 :rejected-agree 73`: gc's words from the native
    reader equal to gc's own).
  - The 64 thrown reads are test/repr/go/native-check-results.edn's linux-errtest `:raw-only` rows. Checked file by file, the
    same 64 files have the same messages, each `:same`: the helper's conversion fails alike. These are the converter's refusals
    of programs whose type errors leave an annotation missing ("selector: :selector-expr at ...", "not a numeric value: nil",
    "no conversion to symbol").
  - linux-errtest's bound in test/core/attach-thrown.edn is 64; std's and test's are 0 (their `:raw-only` is empty).

  std and test were run sampled, every 10th read (the whole runs are the main host's, below). std was run before `:with` and
  `:dir`, which a package's read does not use. The first sampled test run (01:18:51-01:19:44, before them) threw two reads
  both ways: cmplxdivide.go without its cmplxdivide1.go, and codegen/fuse.go from its own directory. With `:with` and `:dir`,
  as bin/repr-go reads them, the 171 are all forms. Attached took about 1.5 to 2 times the in-process time, because CR6
  encodes mode `:full`'s metadata.

  Both processes hold the checker's sessions for the reads' configurations, which is where the peaks come from (each about 5
  GiB on linux-errtest).
- **The controls (queue 789):**
  - A server that drops `:goos`, `:goarch` and `:full` (an ARBACE_PATH overlay of server.ae, 01:53:12-01:55:03 UTC): `attach
    check` gives 166 judged, 52 failed. Go's nine failures are samples 1, 3, 5, 7, 10, 11 and 13 (`[:forms 1 11] ":full against
    :lines"`, `[:forms 1 5 :goos] "\"linux\" against \"tamago\""`, fuse.go's throw become forms: `kind :vector against
    :map`), `go printed back` and `go request keys`. Every other crop's `:full` samples fail too.
  - The trees, each refused by its digest, status 1, before any read (01:55:03-01:55:05): GOROOT/test copied with one byte
    added to helloworld.go (`go:test@ALT`), and the same copy as a GOROOT for std, whose src/ it lacks (`go:std@ALT`). The
    pinned tree lists test's and std's 2086 items, status 0 (01:55:05-01:55:07).
  - A list of two Go reads that throw (01:55:07-01:55:09): `BOUND go allthrow` and `NOTHING JUDGED`, status 1.
  - `bin/core-kernel attach embedded` (01:55:09-01:56:15): PASS, 226 embedded namespaces, 214 loaded with them, none a crop
    path. For Go it shows only that the attach layer stays out of the base (789's review, L4, below).
  - `bin/core-kernel attach program go DIR` (01:56:15-01:56:26) copies the 5 files of `arbace_crop_paths` the server loads
    (arbace/attach.ae, arbace/attach/server.ae, arbace/attach/go.ae, arbace/kernel.ae, arbace/kernel/enc.ae), each under Go's
    sources. repr/go is the base's.
- **The key** (CR10-A28 (a), CR10-G6): crop-sources' `:go` is arbace/repr/go.ae, arbace/repr/go/ and arbace/attach/go.ae, with
  `server-sources`. Since 789's review (M2) it also names the checkout's other sources that shape the forms: goi's checker
  (arbace/go/check.ae and arbace/go/check/), the loader's arbace/box/plan.ae, the dumper's Go forms
  (go/arbace/repr/go/godump.ae and godump/) and gc's syntax driver (go/arbace/repr/go/gcsyntax.ae and gcsyntax/).
  - The first three are repr/go's reader as an input: its loader, native dump, raw forms, annotator and public read,
    converter, layout and printer. No tamago/ path is among them.
  - arbace/box/plan.ae is on CLAUDE.md's entangled list. The loader requires it, and load.ae loads the checkout's copy when it
    differs from the embedded one. Naming it in the key adds no code dependency: no code of attach's calls it.
  - The base embeds repr/go, so `attach program go` copies none of it. The program's own copies are the attach layer's.
  - A control on a copy of the sources (2026-12-19, during the first linux-errtest run, 01:05:39-01:11:59 UTC):
    - the copy's key equals the checkout's;
    - an edit to a tamago/goroot file leaves the key as it is;
    - an edit to arbace/repr/go/annotate.ae moves it, and a further edit to arbace/repr/go/load.ae moves it again.
  - What the key does not cover (789's review, M2), each code that can change the forms:
    - go/parser, go/ast, go/token and the standard library packages the dumper imports: tamago/goroot's forms, compiled into
      the base through goi's table, or interpreted from ARBACE_PATH on an executable whose table lacks them;
    - gc's syntax, go/arbace/repr/go/internal/syntax (tamago/cmd's renamed copy, kept equal to it by bin/generated-check),
      which gcsyntax calls for the error forms' words;
    - goi's interpreter and runtime (arbace/go/ but the checker: arbace.go.repl and what it loads), which runs the dumper and
      gcsyntax where the executable's table does not list them compiled;
    - the base's runtime and compiled code (jrt, the language), which every crop's forms rest on.
    The first two are the box's trees, which the key does not name (CR10-G1); they move to golang/std and cmd with the
    box's resolution after the re-seed. The Go tree a read loads is a request's `:goroot`, data outside the checkout at its
    pins.
  - The compiled program's store is looked up by the crop's key alone (`attach_build`, `attach_path`), for every crop, so a
    change to the base that the key does not name leaves `attach path go` on the program built before it. That is the attach
    layer's, not Go's, and is with main. Since CR10-A29 (queue 813, §17.9) the key names the base: of the four above, gc's
    syntax (internal/syntax), goi's interpreter and runtime and the base's runtime are in the base's key; tamago/goroot's
    go/parser, go/ast, go/token and standard library stay outside both parts.
  - Go's key at 300a229a1: 753479cf7941b60b4f72d4982d713d8eb5b855db2e68cb5fcdafed3bd3847252; at this tree, below.
- **Fixed (review 789):** Each finding failed first at 300a229a1 and passes after (2026-12-19, stage 0, GOMAXPROCS=4;
  logs in the worktree's .tmp/789r/).
  - **M1, Go's thrown reads checked by name.** `corpus` now checks each thrown read of a crop that has `thrown-records`
    (Go's: `go-thrown-records`, from test/repr/go/native-check-results.edn's `:raw-only` rows of amd64, test and
    linux-errtest) by its id and message. The message must be exactly `attach go: KEY: the conversion failed: MESSAGE`, the
    record's. A thrown read with no row, or with another message, prints `UNRECORDED` by name, and the run fails. The count bound
    of test/core/attach-thrown.edn stays. A sampled run therefore allows only its own sample's recorded reads.
    - The reviewer's bound.list (helloworld.go, codegen/fuse.go from its own directory, no/such/pkg, tagged linux-errtest):
      at 300a229a1 two THROWN, status 0 (02:18:26); after, both `UNRECORDED` ("no recorded failure of ..."), status 1
      (02:24:23).
    - An id that names a recorded row while the read throws another message (linux-errtest/blank1.go reading fuse.go): status
      0 before, `UNRECORDED` with the record's message after, status 1.
    - blank1.go itself, a recorded row: thrown and accepted, status 0, both ways and attached alone.
    - This holds whether or not queue 812's repr/go fixes make fuse.go and the missing package read: a throw is accepted only
      as a recorded row.
  - **M2, Go's key widened** (above, "The key"). The control, on a copy of the sources with one comment appended to each
    file in turn: at 300a229a1 the key stayed 753479cf... for arbace/go/check.ae, arbace/go/check/infer.ae,
    arbace/box/plan.ae, go/arbace/repr/go/gcsyntax.ae, gcsyntax/errors.ae and godump/dump.ae; after, it moves at each of
    the six. An edit to tamago/goroot/go/go/parser.ae or go/arbace/repr/go/internal/syntax.ae still leaves it unmoved, as the
    key's list of what it does not cover says. The core-attach step's inputs already hold these paths (`:tools`' arbace/,
    `:repr-go`'s go/arbace/repr/). The store's lookup by the crop key alone (`attach_build`, `attach_path`) is left as it is,
    with main.
  - **L1, a sample with doubles.** math/cmplx (`:full`, 60 forms, 33 doubles) is Go's sample 1. `go judge controls` now
    changes its value 6 ways of 6, the double's sign flipped among them (`"double bits"`), each refused.
  - **L2, no GOROOT/test is not a pass.** The program samples are listed whether GOROOT/test is there or not, and `go request
    keys` no longer passes a clause whose sample is missing. A new row, `go tree`, checks the samples' Go tree against both
    pins (go-tree-check!, as the corpora do: VERSION and src/ against seed/goroot.sha256, test/ against
    seed/goroot-test.sha256). With ARBACE_GOROOT a tree of VERSION and src/ alone: at 300a229a1 every Go row passed
    (`go request keys` said "(no GOROOT/test here)"); after, `go request keys` fails naming five clauses false, and `go tree`
    fails ("has none of test").
  - **L3, a pattern refused before any read.** A `:package` holding `...`, or `std`, `cmd` or `all`, is refused
    (`{:class :request}`). At 300a229a1 `unicode/...` was refused after reading 3 packages (3.2 s) and `std` after 379
    (159.4 s); after, in 10 ms and 0 ms. unicode/... is a sample, refused both ways, and `go request keys` checks it.
  - **L4, what `attach embedded` covers for Go.** It shows that no namespace of `arbace_crop_paths` is in the embedded set's
    load closure, so for Go only that arbace/attach/go.ae and the rest of the attach layer stay out of the base. It does not
    show that the base's embedded repr/go is the code Go's key names. On stage 0, RT.toolSource loads the checkout's
    arbace/repr/ and arbace/go/ wherever they differ from the embedded copies, load.ae loads the checkout's arbace/box/plan.ae,
    and gcsyntax is interpreted from ARBACE_PATH when its compiled Revision differs, so the reads are the checkout's. Whether
    the compiled program does the same is for the main host's `attach build go` (below). No cheap check of it was added.
  - **After the fixes:** `attach check` 169 judged, 0 failed (02:26:01-02:28:31, 150 s); go:std every 10th both ways 38 the
    same (02:28:31-02:31:01; in process 45.2 s, attached 62.8 s); go:linux-errtest every 10th both ways, 66 reads: 59 the same
    (6 error forms), 7 thrown both ways alike, each its recorded row, none `UNRECORDED` (02:31:01-02:32:23). Go's key at this
    tree: 76f02be4b3202674ddf8cafba86d29b1bb692b735e3f6ecbfe81461071515d95.
- **Owed, the main host's:**
  - `bin/heavy-lock bin/core-kernel attach build go`. Check that the program lists the dumper and go/parser in goi's table, as
    stage 0 does; one that did not would load tamago/goroot's forms from ARBACE_PATH.
  - Then `attach check` and the corpora against the compiled program (`ARBACE_ATTACH_GO=$(bin/core-kernel attach path go)`).
  - The whole std and test both ways (`bin/core-kernel attach corpus go go:std both 1`, and the same for `go:test`), and
    linux-errtest whole in one process (`go:linux-errtest`). The sampled std run of 38 packages took 129 s both ways, so std
    whole is about 20 minutes here; test's every-10th took 103 s, so test whole is about 17 minutes. Each process peaks at about
    5.5 GiB, and issue13559.go's constants need more beside.
  - The corpora in mode `:lines`.

#### Rust (repr/rust's native reader through `dump-forms` and `read-dump`, queue 790)

- **The entry** (CR10-R1): repr/rust is a crop's tool, evaluated from the checkout and embedded in no executable (it is in
  `arbace_crop_paths`). `bin/repr-rust read` (`--reader native`, its default) runs two public functions, and attach rust calls
  the same two, unchanged:
  - `arbace.repr.rust.native/dump-forms`: the native reader (ports of rustc 1.99.1's lexer and parser, no rustc), a file's dump
    as the helper's forms. `bin/repr-rust`'s dump verb writes them one a line, `pr-str`, from the file's directory, so the
    dump's `:file` is the name rustc is given. attach rust calls it with the absolute path and sets the configuration's `:file`
    to that name, as the dump verb's working directory would.
  - `arbace.repr.rust/read-dump`: the converter of one dump file, which writes the forms file, reads it back and compares (its
    `:misread`). attach rust writes the dump and the forms file into a temporary directory of its own, removed after.
  - Nothing of repr/rust is private to this path and nothing in repr/rust changed. The pin `tools/rsdump/RUSTC_VERSION` is read
    as the dump verb reads it (KEY VALUE lines).
  - **Proof:** `bin/repr-rust read -o DIR` of test/rust/sample's shapes.rs, constructs.rs, attrs.rs, space.rs and lowered.rs,
    and `read --full` of shapes.rs and constructs.rs (02:39:23-02:39:27 UTC): each forms file read back
    (`arbace.repr.rust.write/read-all`) equals `read-local`'s forms, metadata included (`*print-meta*`; 1095 to 30753
    characters).
- **The verbs** (`arbace.attach.rust`):
  - `:read` reads one file: `{:path :dir :corpus :edition :expr :full :crate :crate-type :ns-root}`.
    - `:dir` is the directory the file's name is relative to (the name rustc is given, every span's and the rs/file form's
      `:path`), by default the file's own. A corpus's tree is its `:dir`.
    - `:corpus` names a corpus of test/rust/ (test/rust/corpus-NAME.edn in the reader's checkout). Its crate that holds the
      file gives the crate, crate type, kind, edition and namespace, as `bin/repr-rust read --corpus` converts it
      (`arbace.repr.rust/crate-of`). Without it, `:crate` (default main), `:crate-type`, `:ns-root` and `:edition` (default
      2024), as `bin/repr-rust read FILE.rs`. Both together are refused.
    - `:expr` reads an expression file of include! (RR6); a corpus's `:include-expr-files` are so without it. `:full` is mode
      `:full`.
  - Its value is one of four:
    - `{:forms FORMS}`, the forms file's forms read back;
    - `{:error (rs/error MESSAGE {:message :code :span})}` when the native reader rejects the file: rustc's first error of the
      parse, as the dump's `rsdump/error` and `rsdump/diagnostic` give it (the round trip's own verdict for such a file,
      test/rust/roundtrip-rejects.edn);
    - `{:misread DIFF}` when the forms file does not read back as the forms (read-dump's own check; a corpus run fails on it);
    - a throw: a conversion that fails otherwise (`{:class :reader}`), or a request refused before any read (`{:class
      :request}`): no `:path`, a path that is not a file (a directory: a whole tree is no request), a path not under `:dir` (by
      its first segment), a key `:read` does not take, an `:edition` not the integer 2015, 2018, 2021 or 2024, a corpus not one
      of the key's five, a file the corpus does not list, `:corpus` with `:expr` (review 790's L1 to L4, below).
  - `:print {:forms FORMS}` gives the file's Rust text: mode `:full`'s the original (`print-full`), mode `:lines`' the
    printer's layout (`print-file`).
- **CR10-A15 (a):** the forms are read back, so their maps are the reader's (the rs/file form's `:config`, attributes' maps, the
  metadata). The judge's `.ae` text is the forms printed with their metadata, one form a line, after `rust-sorted`
  (haskell-sorted's walk; CR10-R5). repr/rust's writer (`forms-text`) writes the converter's forms (Lits and comments), not forms
  read back.
- **The samples** (`attach check`'s Rust rows; Rust's alone, 02:41:46-02:41:56 UTC, every row passing): test/rust/sample's
  - shapes.rs `:full` (sample 1: its forms hold doubles, 5, and a character, so the judge's controls change its value each of
    their 6 ways, the double's sign among them, each refused) and `:lines`;
  - constructs.rs `:full`, attrs.rs, edition2015.rs `:full` `:edition 2015`, behaviour.rs `:edition 2021`;
  - lowered_table.rs with `:expr` (its forms, `:kind :include-expr`) and without (an error form in rustc's words);
  - space.rs under a crate of its own (`:crate`, `:crate-type`), under a namespace root (`:ns-root`), and under its name
    relative to test/rust (`:dir`, `:path "sample/space.rs"`);
  - attrs.rs copied where rustc-1.99.1's corpus has core's root (`.tmp/attach-check/rust/corpus/core/src/lib.rs`, `:corpus`:
    crate core, kind `:root`, the config's `:corpus`; the copy made by `crop-prepare`, the tree the checkout's own);
  - bad.rs, an unclosed delimiter (`crop-prepare`'s): an `rs/error` both ways;
  - refused both ways before any read: test/rust/sample (a directory), absent.rs, `:corpus "absent"`; since review 790,
    shapes.rs with `:edition "2021"`, `:edition 1999` and `:editon 2015`, core/src/lib.rs with `:corpus` and `:expr`, and
    attrs.rs as core/src/notlisted.rs (a file rustc-1.99.1 does not list); and read, attrs.rs as `..x.rs` under `:dir`.

  The rows: 16 samples the same both ways; `rust print` (11 printed both ways the same, the `:full` ones the original text);
  `rust printed back` (4); `rust garbled-forms`; `rust judge controls` (6 of 6); `rust canon-removed` (10 of 16 refused);
  `rust request keys` (each key above both ways, each clause failing when its sample gave no value). Every input is in the
  checkout or made from it, so no row depends on a tree that may be missing. core-attach's inputs gain repr/rust's sources,
  tools/rsdump/RUSTC_VERSION, test/rust/sample/ and the corpus file the `:corpus` sample names (not the `:rust` group: rsi, the
  IR and LLVM's pins are not the reader's).
- **The corpora** (`bin/core-kernel attach corpus rust rust:CORPUS[@ROOT],... both`, mode `:full`, stage 0, GOMAXPROCS=4):
  test/rust/corpus-CORPUS.edn's files, each read with `:corpus` and `:dir` the tree, as `bin/repr-rust read --corpus` converts
  them. Refused before any read (CR10-R4): a tree that is not a directory, a file of the corpus not there, and a selection
  whose count, newline count or digest is not test/core/attach-corpora.edn's. The rows of rustc-1.99.1 and
  rustc-1.99.1-library were measured from a fresh extraction of rust-src-1.99.1-r0.apk, its SHA-256 checked against
  tools/rsdump/apks.sha256 first. rustc-1.99.1-compiler, crates-2026-10-18 and rustc-1.99.1-ui have no row: their pins (rustc-dev's
  apk, the crate set, the UI suite's tarball) are not on this host, so a run of them is refused until the main host measures
  them.

| corpus | when (UTC) | reads | the same both ways (of them error forms) | thrown | in process | attached (the server's reader) | peak: server, client |
|---|---|---:|---:|---:|---|---|---|
| rustc-1.99.1, every 10th file | 02:43:33-02:46:22 | 108 | 108 (0) | 0 | 34.8 s, 3.1 a second | 64.8 s, 1.7 a second (35.1 s) | 1339, 1330 MiB |
| rustc-1.99.1-library, every 10th file | 02:46:22-02:59:22 | 191 | 191 (0) | 0 | 173.6 s, 1.1 a second | 308.3 s, 0.6 a second (172.0 s) | 3600, 3343 MiB |

  Attached takes about 1.8 times the in-process time: CR6 encodes mode `:full`'s metadata (every token's position). The
  library's sample holds stdarch's generated intrinsics, whose files are the largest.
  - **Thrown reads, by name** (789's review, M1, applied from the start): `thrown-records` has Rust's corpora, each with no
    recorded failure. repr/rust records no read of them that throws: test/rust/roundtrip-CORPUS-known.edn lists the tree and
    interface levels' differences of files read, none a conversion that fails, and a file rustc's parser rejects is an error
    form, a value (test/rust/roundtrip-rejects.edn). So every thrown read fails by name, and the bounds in
    test/core/attach-thrown.edn are 0.
- **The controls (queue 790, 2026-12-19 UTC):**
  - A server that drops `:edition`, `:expr`, `:full`, `:corpus`, `:dir`, `:crate`, `:crate-type` and `:ns-root` (an ARBACE_PATH
    overlay of server.ae; Rust's rows, 02:42:21-02:42:29): samples 1, 3, 5, 6, 7, 9, 10, 13, 14 and 15 fail (`":full against
    :lines"`, `"2021 against 2024"`, `"rs.attached.space against rs.main.space"`, `"rs.core against rs.main.lib"`, ...), and so
    do `rust printed back` and `rust request keys` (every clause but bad.rs's).
  - The trees, each refused before any read, status 1: rustc-1.99.1 with one line added to core/src/any.rs (its lines), the same
    file with one byte changed and no line added (its digest), a tree that is not there, and rustc-1.99.1-ui at the library's
    tree (its first file not there). The pinned tree lists rustc-1.99.1's and the library's 2976 files, status 0.
  - A list of two reads that throw (a file not there, a directory): `UNRECORDED` both, `BOUND`, `NOTHING JUDGED`, status 1. A
    list of one read that gives forms and one that throws: `UNRECORDED` and `BOUND`, status 1.
  - `attach_copy rust DIR` (bin/lib/attach/program.bash's, sourced, as 5acbf9b6c left it): 16 files of `arbace_crop_paths`
    copied, each under Rust's sources: the attach layer, the kernel and repr/rust's 11 namespaces. Not copied:
    arbace/repr/rust/parse/expr.ae, pat.ae and item.ae, which parse.ae loads with `load` (not namespaces, which attach_copy
    followed). Rust is the first attached crop with such files. And `attach_crop_ok` did not list rust. Both are closed below
    ("program.bash's two gaps").
- **The key** (CR10-R6): crop-sources' `:rust` is arbace/repr/rust.ae, arbace/repr/rust/ (the native reader's lexer, parser and
  dump, the converter, the writer, the full layout, the printer), arbace/attach/rust.ae, tools/rsdump/RUSTC_VERSION (the rustc
  the reader ports, the rs/file form's `:config`) and the five corpus files of test/rust/ (a `:corpus` read's crate, kind,
  edition and namespace), with `server-sources`.
  - A control on a copy of the sources (02:43 UTC): the copy's key equals the checkout's, and an edit moves it at each of
    native.ae, parse/expr.ae, convert.ae, write.ae, rust.ae, attach/rust.ae, RUSTC_VERSION, corpus-rustc-1.99.1.edn and
    server.ae. It stays at test/rust/roundtrip-rejects.edn (a record, not read), arbace/rust/check.ae (rsi's) and
    arbace/string.ae.
  - What the key does not cover: arbace.string, the language and the base's runtime, which every crop's forms rest on; the file
    a read loads, a request's, data outside the checkout (a corpus's tree, at its row's digest).
  - Rust's source key at 5acbf9b6c: 42bcee2f61e145ece86f67119557852db5b34f53c19a026eb09dd262f462593b. Since 813's merge the
    store's key names the base too (CR10-A29): `arbace.attach key rust` at this tree gave
    ac0ddb2843929870a9fe6f77814c178115fd71d094bf359004ee55d1bf7c6bb9, and after review 790's fixes (attach/rust.ae)
    b1c8dfcd72e55fba30b32d6a3f545c1a1564ed801d4053145a11b186d1f4ee05 (Go's, attach/go.ae edited too,
    6b30ee9d248f4e79b881ebb6e209a543061776d6a1ca8079ae93f804ceb483a1).
- **The whole check** (`attach check`, 03:01:01-03:03:51 UTC): 191 judged, 0 failed (169 before; Rust's 22 rows). `bin/core-kernel
  attach embedded` (to 03:04:57): PASS, 226 embedded namespaces, none a crop path (arbace/attach/rust.ae and repr/rust stay out
  of the base).
- **program.bash's two gaps, closed** (main's word, after merging 813's tip 4ea63d787; 2026-12-19, stage 0; logs in the
  worktree's .tmp/790b/):
  - `attach_crop_ok` lists rust. At the merge, `bin/core-kernel attach program rust DIR` was refused ("attach: no crop rust",
    status 2, 03:12:59).
  - `attach_copy` follows the files the server's loads read with `load`, generically: `attach_loads` runs with RT.load's
    ARBACE_LOADED_LOG, and each logged file of `arbace_crop_paths` that is no namespace already copied is copied too, under the
    crop's sources as a namespace's file must be, or the program is refused. `attach_loads` itself, and so `attach embedded`,
    is unchanged.
  - The control, failing first. With `attach_crop_ok` alone (the old attach_copy, 03:14:35), rust's src/ holds 16 files of
    `arbace_crop_paths` and not parse/expr.ae, pat.ae or item.ae. Stage 0 standing in for the compiled program with ARBACE_PATH
    its src/ alone (no checkout, as CR10-A30 starts a compiled program; ARBACE_ROOT the checkout, as the client sets it),
    `read-local` of shapes.rs `:full` fails: "Could not locate arbace/repr/rust/parse/expr__init.class,
    arbace/repr/rust/parse/expr.ae, ..." at parse.ae:1932, status 1 (03:14:51). After (03:16:36), src/ holds the 3 more
    ("16 files of arbace_crop_paths copied into src/, and 3 files they load"), and the same stand-in reads shapes.rs: 16
    forms, status 0 (03:16:49).
  - No other crop moves: `attach program CROP DIR` for c, mlir, scheme, asm, wasm, llvm, jvm, cpp, python, haskell, ocaml and
    go, before and after, gives src/ with the same file lists and SHA-256s, every copied file byte for byte (6 to 107 files).
    attachexe/main.ae differs only in its `(def key ...)` line: program.bash is among every crop's sources (`server-sources`),
    so its edit moves every crop's key, as it must. No `attach build` ran.
  - After them (2026-12-19 UTC): `attach check` 195 judged, 0 failed (03:17:13-03:20:13; 813's controls `other-base-same-key`
    and `no-base-key` among them, Rust's 22 rows passing); `attach embedded` PASS (to 03:21:19); rustc-1.99.1 every 10th both
    ways, 108 the same, 0 thrown (03:21:19-03:23:53; in process 31.9 s, attached 59.1 s).
- **Fixed (review 790):** one M and five L (2026-12-19, stage 0, 4 cores; logs in the worktree's .tmp/790c/).
  - **M1, error forms checked against a record** (CR10-R8). Before, `corpus` counted a `{:error E}` value as judged and the same
    when both ways agreed, against no record. dump-forms turns any throw of the native lexer or parser into `rsdump/error
    "native reader failed: ..."`, so the reader's own crash, or a valid file rejected, passed. Now `error-records` (check.ae,
    beside `thrown-records`) gives a crop's error forms a record. In a corpus run, each error form of corpus C under id C/KEY
    must match its row, or fail by name (`UNRECORDED ERROR ID: ...`, the run's status 1).
    - Rust's record is test/rust/roundtrip-rejects.edn's entries of the files each corpus lists (today one, crates-2026-10-18's
      erased-serde-0.4.10/src/features_check/error.rs). The match is the message (`error: ` cut, as
      arbace.repr.rust's rejection-message cuts it) and the span. An error form with no diagnostic never matches.
    - Go's: test/repr/go/native-check-results.edn counts the files go/parser rejects (`:rejected`) and names none. So std
      and test, whose counts are 0, have the empty record: every error form fails by name. linux-errtest's 73 stay judged by
      equality alone (`:unchecked`). Before this, Go's error forms, those 73 among them, were judged only by equality both
      ways, never by record.
    - Failing first: the reviewer's overlay of native.ae (an NPE on INJECT_NPE, a diagnostic on INJECT_DIAG) and its three-item
      list. At 0474bed33: "3 the same both ways", status 0 (03:31:04). After: `UNRECORDED ERROR rustc-1.99.1/npe.rs` (no
      diagnostic) and `.../diag.rs`, "2 error forms checked against the record, 2 not its", status 1 (03:35:26).
    - The durable controls, rows `rust error records` and `go error records` of `attach check`, each one corpus run both
      ways:
      - Rust's reads bad.rs under id rustc-1.99.1/bad (not in the record), which must fail by name, and erased-serde's file
        under crates-2026-10-18/ (its text, one string literal, made by crop-prepare), which must match its record. The matcher
        must also refuse that rejection with its message changed or its diagnostic dropped.
      - Go's reads semi1.go under test/bad (it must fail by name) and under linux-errtest/bad (unchecked, it must not).
      - The same two lists under 0474bed33's check.ae (an ARBACE_PATH overlay) give status 0, "2 the same" (03:38:49,
        03:38:52), so both rows fail there.
  - **L1:** `:read` refuses a key it does not take (`:editon`), and an `:edition` that is not the integer 2015, 2018, 2021 or
    2024 (`"2021"` threw a ClassCastException with no ex-data; 1999 was read). Go's `:read` refuses an unknown key too
    (`request-keys`; the sample `{:package "errors" :gooss "linux"}`, `go request keys`).
  - **L2:** `:corpus` with `:expr` is refused (the corpus gives the file's kind).
  - **L3:** a `:corpus` read of a file the corpus does not list is refused before crate-of (whose longest-directory fallback
    took any file under a crate's directory), as this section said.
  - **L4:** "under `:dir`" is the relative path's first segment not `..`, so `..x.rs` directly under `:dir` is read. Go's
    `:path` had the same string test and has the same fix.
  - **L5:**
    - A corpus file is parsed once while its path, size and modification time stay (`corpus-of`), and the same map goes to
      crate-of, whose memo then hashes nothing again. Measured in process: rustc-1.99.1-ui's first read 118 ms, the next 100
      0 ms, against 364 ms for 3 reads the old way; crates-2026-10-18's, 37 ms and 0 ms, against 103 ms.
    - A server killed mid-read leaves its temporary directory. Each is now named `attach-rust-PID-...`, and when the namespace
      loads it removes those whose PID is not running. A probe: a directory of PID 999999 was removed, one of PID 1 kept.
    - The reviewer's note on the key: `:corpus` takes only the five corpora the key names (`corpora`), so a sixth file under
      test/rust/ cannot shape forms outside the key.
  - After them: `attach check` 204 judged, 0 failed (03:35:34-03:38:35; Rust's rows 22 samples, `rust error records`, and
    `go error records`; core-attach's inputs gain the four other corpus files and roundtrip-rejects.edn, which the rows and a
    `:corpus` read now read). rustc-1.99.1 every 10th both ways from a fresh extraction of rust-src-1.99.1-r0.apk (its SHA-256
    checked): 108 the same, 0 error forms, 0 thrown (03:39:13-03:42:04; in process 35.4 s, attached 65.4 s).
  - **M1 across CR10** (main's word: one CR10 task for the rest). How each attached crop's error forms are judged in a corpus
    run:
    - Against a record: Rust (roundtrip-rejects.edn) and Go (std's and test's, the empty record), both since this fix.
    - By equality both ways alone, where a reader gives error values: C (`{:error [...]}`), MLIR (`{:error {:line :col
      :msg}}`), Scheme (a value with `:error`), Wasm (a script's command with `:malformed M`, or `:crash M`, another exception's message:
      the reader's own failure as a value, as Rust's was), Python (`{:error (python/error ...)}`),
      Haskell (`{:error TEXT}`), OCaml (`{:error (ocaml/error ...)}`), and Go's linux-errtest.
    - No error value (a rejection throws, judged as thrown): assembly, LLVM, the JVM, C++.
    - None of them is one table line. Python has a record keyed by file with messages (test/python/corpora.edn's `:rejected`
      rows), but its rows hold `:type-comments` rejections a default read does not give, and its messages need a matcher of
      `python/error`. OCaml's corpora.edn names one corpus's `:ocdump-rejects` files without messages, and counts another's
      61. The others have no record of rejected files keyed by id.
- **Owed, the main host's:**
  - `bin/heavy-lock bin/core-kernel attach build rust`.
  - `attach check` and the corpora against the compiled program (`ARBACE_ATTACH_RUST=$(bin/core-kernel attach path rust)`).
  - The whole corpora both ways: `bin/core-kernel attach corpus rust rust:rustc-1.99.1 both 1` (about 28 minutes here, from
    the sample's 166 s) and rustc-1.99.1-library (about 2.2 hours here, from 775 s), with rust-src extracted
    (`bin/repr-rust src-take`); rustc-1.99.1-compiler, crates-2026-10-18 and rustc-1.99.1-ui after their rows in
    test/core/attach-corpora.edn, measured from their pins.
  - The corpora in mode `:lines`.

#### Java (repr/java's read without javac, queue 791)

- **The entry** (CR10-J1): `bin/repr-java read --no-javac` runs `arbace.repr.java/convert-units-nojavac` (the native parser,
  the native model's registry, each unit converted with the native provider's answers, JFS111 (b), "As built: JN9e") and
  `arbace.repr.java/write-output`; attach java calls the same two, unchanged, on stage 0. A unit whose read needs javac's
  answers falls back to javac's tool there, which this host has not (building it is the main host's): on stage 0 the fallback
  is a failure naming its reason (`:javac-needed`), as the shipped program's read gives it (JN10 part 3, JFS132 (a)).
  - The platform is the pack alone, `jdk/platform/java.base.decls` (`pf/default-platform` with no REPR_JAVA_PLATFORM, JFS131
    (b)): java.base's declarations. This host has no `.tmp/repr-java-platform` (javac's tool makes it), so a read naming a
    type of another module fails, by name (CR10-J6).
  - Nothing of repr/java changed. `cv/line-numbers` (a global atom) is set for the read and restored after; `rj/*full*` and
    `cv/*parameters*` are bound.
  - **Proof:** `read-local` of test/repr/java/java's 26 files (2026-12-19): 23 converted, 3 needing javac (BindingField,
    BindingField2: "a conditional's binding hiding a field, a local or a static import"; BindingImport: "a conditional's arm
    calling with its binding"), as test/repr/java/nojavac-check-known.edn's samples' 3 fallbacks. Each converted file's forms
    are javac's (test/repr/java/expected/java's, read back) and `bin/repr-java read --no-javac`'s output byte for byte apart
    from line 1's origin header; mode `:full`'s print gives each Java file byte for byte (23).
- **The verbs** (`arbace.attach.java`):
  - `:read` reads a source set: `{:root :paths :module :full :line-numbers :parameters}`.
    - `:root` is javac's source path (`-sourcepath`), `:paths` the files read, relative to it (CR10-J2). Names are per package
      (repr/java's naming over the units read), so a read keeps a package whole: jdk26u's package, a test's files.
    - `:module "java.base"` reads the files as a patch of java.base (`--patch-module java.base=DIR -implicit:none
      --enable-preview -source 26`, read-jdk's options), copied into a temporary directory of its own; no other module (the
      pack holds java.base alone).
    - `:full` is mode `:full` (the original text recorded, `:java/file`, `:java/at`), `:line-numbers` repr/java's
      `--line-numbers` (`:java/line`), `:parameters` javac's `-parameters`.
  - Its value is `{:forms [(java/file PATH {:radix [TOKEN ...] :origin REL} FORM ...) ...]}` (CR10-J3): each written file's
    forms read back (`arbace.repr.java.print/read-all`), PATH the written file's (`sample/Shape.ae`, the package's namespace
    file `sample.ae` with no `:origin`), `:radix` the source's literal tokens the forms do not keep (`0x7f`, which read back is
    127: the printer's `radix-map`), `:origin` the Java file.
  - A throw: a read the reader does not convert (`{:class :reader :files {REL REASON}}`, the reasons counted and sorted,
    java-check's "no javac:" form): "attach java: javac's tool needed: REASON N; ..." when each reason is repr/java's call for
    javac (a decline, a lean on javac's choice), "attach java: the reader failed: ..." with `:crash true` when one is an
    exception (since review 791's M2, below); or a request refused before any read (`{:class :request}`): a key `:read` does
    not take, a `:root` that is not a directory, `:paths` not a non-empty vector of strings, a path twice, a path out of
    `:root` (absolute, or its first segment `..`; `..Q.java` under `:root` is read, 790's L4), a path that is not a `.java`
    file there, a `:module` other than java.base; since review 791's L1 also a boolean key not a boolean, a `:root` not
    absolute, a path twice once normalized, a link out of `:root`, a module-info.java.
  - `:print {:forms FORMS}` gives the Java files, `[[PATH TEXT] ...]`, repr/java's printer (`print-units`, bin/repr-java
    print's layout) of the value with its maps sorted, which is not bin/repr-java print of the forms as written where a file
    is not in mode `:full`: there annotations, and an annotation's elements, print in their names' order (review 791, L2): each
    file form's unit rebuilt (package, imports, mode `:full`'s record from the in-ns's metadata, `:radix`), its maps sorted
    first (`sorted-forms`): the Java forms hold a declaration's annotations, and an annotation's elements, in maps, which the
    printer writes in the map's order, and CR6's decoding keeps its own. Found by sample 2's print: the attached value printed
    `@Target(...) @Retention(...)` where the one in process printed `@Retention(...) @Target(...)`. Mode `:full`'s record is
    hashed with maps sorted (arbace.repr.java.full/canon!), so its text is the original's either way.
- **CR10-A15 (a):** the judge's `.ae` text is each file form printed with its metadata, one form a line, after `java-sorted`
  (haskell-sorted's walk).
- **The samples** (`attach check`'s Java rows, every one passing, 24 rows): test/repr/java/java's
  - Features, Shape, Circle and Square in mode `:full` (sample 1: doubles, longs, strings, keywords and metadata, so the
    judge's controls change it each of their 6 ways, each refused) and without;
  - the 23 files read without javac (`java javac's forms`: each file's forms equal javac's, test/repr/java/expected/java's
    read back, 23 in process, 23 attached; sample.ae set apart: javac's loads BindingField, BindingField2 and BindingImport
    too);
  - Features with `:line-numbers` and with `:parameters`;
  - jdk26u's jdk/internal/access/foreign (MappedMemoryUtilsProxy.java, UnmapperProxy.java) with `:module "java.base"`, mode
    `:full`, from the tree at the pin (`java tree`);
  - BindingField.java, thrown both ways by its reason;
  - refused both ways before any read: no file, a directory, a path out of `:root`, a `:root` not there, a file not there,
    `:module "java.desktop"`, `:pathz`; and read, `p/..Q.java` under a root of crop-prepare's.

  The rows: 15 samples the same both ways; `java print` (7 printed both ways the same, the `:full` ones the original text);
  `java printed back` (2); `java garbled-forms`; `java judge controls` (6 of 6); `java canon-removed` (7 of 15 refused);
  `java request keys` (each key above both ways, each clause failing when its sample gave no value); `java javac's forms`;
  `java tree`; `java thrown records` (below). core-attach's inputs gain repr/java's sources, the pack, the samples and javac's
  forms of them, and the corpora's records (check-nread.edn, sources.edn, ref-jdk26.edn, attach-pack-only.edn); its pins
  jdk/javac/platform.sha256 (jdk26u's commit, the tree the corpora read).
- **The corpora** (`bin/core-kernel attach corpus java java:CORPUS[@ROOT],... MODE`, stage 0, GOMAXPROCS=4; ROOT a jdk26u
  tree, by default the store's at jdk/javac/platform.sha256's commit, its `.verified` stamp naming it; CR10-J4):
  - jdk26u-java.base: src/java.base/share/classes, one read a package (190), `:module "java.base"`, as read-jdk reads it;
    3088 files, 1157230 lines.
  - java-tests: test/java/check-nread.edn's 3323 tests, each its files as test/java/sources.edn renames them (`package ID;`
    before an unnamed file), written under the checkout's .tmp/attach-check/java-tests/ID, `:line-numbers`, and
    `:parameters` where test/java/ref-jdk26.edn's javac options have it; 3639 files, 525773 lines.
  - Refused before any read: a selection whose count, newline count or digest is not test/core/attach-corpora.edn's, a tree
    not there. The rows were measured from the store's tree (git HEAD baf63fbe..., tree 6620560f..., status clean, as
    bin/lib/jdk26u.bash pins them) and confirmed by find, sort and sha256sum.

| corpus | when (UTC) | reads | the same both ways | thrown | in process | attached (the server's reader) | peak: server, client |
|---|---|---:|---:|---:|---|---|---|
| java-tests, every 10th | 04:46:55-04:49:12 | 333 | 302 | 31 (each its record's) | 52.7 s, 6.3 a second | 57.6 s, 5.8 a second (52.5 s) | 2854, 2921 MiB |
| jdk26u-java.base, every 10th package | 04:49:15-04:50:57 | 19 (321 files) | 19 | 0 | 36.8 s | 40.5 s (36.1 s) | 1835, 1972 MiB |
| jdk26u-java.base, whole, in process | 04:51:09-05:02:12 | 190 (3088 files) | | 0 | 657.0 s, 4.7 files a second | | 5929 MiB |
| java-tests, whole, in process, in four parts | 04:21:02-04:43:08 | 3323 | | 312 (each its record's) | 469.0 s (117.5, 132.4, 115.9, 103.2) | | 5408-5725 MiB |

  Attached costs about 10% over in process (Rust's mode `:full`, every token's position encoded, 1.8 times).
  - **javac's forms of the tests** (05:05:21-05:05:57): test/java/forms holds javac's forms of 428 tests (880 files, java-check
    `--forms`, the javac-attributed read). The read here gives 864 of them equal, read back both; the 16 others are the 8
    tests whose read needs javac, each a check-nread fallback. So no file is read here to forms other than javac's, on the
    samples or the tests: a read without javac either equals javac's or throws by reason (repr/java's own invariant,
    nojavac-check's). Were one to differ, the judge would class it as repr/java's defect, not the crop's: nojavac-check refuses
    it (the "native = javac" check), and a package's namespace file differing only by the loads of the files that throw (as
    sample.ae) is that throw's consequence.
  - **Thrown reads, by name** (CR10-J6): `thrown-records`' java-tests are check-nread's 39 fallbacks, the reasons sorted, and
    test/java/attach-pack-only.edn's 274 tests, each a class with its evidence, their messages over check-nread's:
    - `:pack` (273): the test names a package of a jdk26u module other than java.base (an import or a qualified name, comments
      and strings left out), the module and packages recorded. By tests (a test may name several modules): java.management 72,
      java.logging 37, jdk.compiler 35, java.rmi 19, java.security.jgss 16, java.xml 15, ... (corrected by review 791's L4:
      the figures first given here, java.management 100 and the rest, counted packages). No test read to forms names one.
    - `:reason` (1): t04829 (AccessControlTest), recorded "failed :types/operator: ... no type BiFunction 1", throws here
      "arbace.lang.ExceptionInfo at arbace.repr.java.decls$type_of_tree.invoke 1": the same throw (type-of-tree's "no type"),
      raised outside a converter frame (decls' import scope) where check-nread's run had the platform's 68 modules. The
      files' order is not the cause (sources.edn's order gives the same).
    - The bound is 312 (38 fallbacks as recorded, 1 `:reason`, 273 `:pack`), jdk26u-java.base's 0. The 312 read again
      as a list (05:19:29): each its record's, no `UNRECORDED`.
  - **Memory** (CR10-J7): repr/java's read without javac keeps about 2 MiB a read in a process. A probe of
    `convert-units-nojavac` alone, the first 200 tests read twice: 762, 969, 1172, 1376 MiB every 100 reads after a GC; the
    parser alone stays at 730 MiB. The whole java-tests list in one process ran out of memory at 6.3 GB in use (GOMEMLIMIT
    6GiB, `ulimit -v` 8 GiB) at its 2347th test (04:10:41), so the whole runs here were in four parts. Clearing repr/java's
    process-wide maps keyed by a run (decls' member-clones, expr's array-clones, sig-poly-cache and op-cache, resolve's
    nregistries) after each read changed nothing (2409 against 2450 MiB after 800 reads), so attach java does not; the cause
    is not found.
- **The controls (2026-12-19 UTC):**
  - A server that drops `:full`, `:line-numbers`, `:parameters` and `:module` (an ARBACE_PATH overlay of server.ae, Java's
    rows, 05:06:12-05:06:43): samples 1, 4, 5, 6 and 13 fail ("metadata on one side only", "map sizes", "count 35 against
    33", "kind :vector against :map"), and so do `java printed back` and `java request keys`.
  - The trees, each refused before any read, status 1 (a copy of java.base's share/classes, 05:06:57-05:07:06): one line added
    to java/lang/Void.java (1157231 lines), one byte changed (the digest), a tree not there; the copy as it is lists 190
    items, status 0.
  - A list of three (05:07:15): BindingField.java's read under t99999 ("no recorded failure") and under t05172 ("the
    record's message is ..."), each `UNRECORDED`, and one read to forms; status 1. The durable control is the row `java
    thrown records`, the same run: with Java's entry taken out of `thrown-records` (an overlay of check.ae) the row fails.
  - Print, found first: sample 2's attached print differed from the one in process by annotation order (above), fixed by
    `sorted-forms`.
- **The program** (`attach program java DIR`): 5 files of `arbace_crop_paths` (the attach layer and the kernel); repr/java was
  not among them (it is no crop path). *Wrong, corrected by review 791's H1 (below):* this said "the build compiles it from the
  checkout"; `--build-program` compiles with `ARBACE_PATH=$ssrc:$src` (bin/arbace-go), no checkout, and no base embeds
  repr/java (arbace.j2g.embed/excluded), so the program could not load its reader. And the pack: a
  compiled program runs with no ARBACE_PATH (CR10-A30), and no executable embeds jdk/platform/ (bin/lib/version.bash), so
  `attach_copy` now copies `attach_resources`' files into src/, which the build embeds (`--resources`): Java's pack.
  - Failing first: stage 0 with ARBACE_PATH src/ and the checkout's arbace/ alone (a stand-in for the compiled program's
    embedded code without the pack): "repr/java: no platform: REPR_JAVA_PLATFORM unset and no pack
    jdk/platform/java.base.decls" (05:10:36); with the pack copied, 5 forms (05:11:05).
  - No other crop moves: `attach program CROP DIR` for the 13 others, at HEAD's tree and after (05:11:15-05:14:39), give
    src/ with the same file lists; the files that differ are arbace/attach.ae and arbace/attach/server.ae (this task's, in
    every crop's program) and attachexe/main.ae's `(def key ...)` line.
- **The key** (CR10-J8): crop-sources' `:java` is arbace/repr/java.ae, arbace/repr/java/ (the reader, the converter and
  printer, and javac's half, which the read without javac loads when it can), arbace/attach/java.ae and the pack, with
  `server-sources`. An edit moves it at repr/java/print.ae, decls.ae, repr/java.ae, attach/java.ae, the pack and server.ae;
  it stays at attach-pack-only.edn, check-nread.edn and expected/java's Shape.ae (records the judge reads, not the reader).
  `arbace.attach key java` at this tree: aa4f2afaeb150de2dc707ce054614831310618f4b6e24e5b370ed2eb90db959c.
- **The whole check** (`attach check`, 05:14:48-05:18:36 UTC): 228 judged, 0 failed (Java's 24 rows). `attach embedded`
  (05:20:20-05:21:25): PASS, 226 embedded namespaces, none a crop path.
- **Fixed (review 791):** one H, three M and four L (2026-12-19, stage 0, 4 cores; logs in the worktree's .tmp/791r/). Each
  control failed first, at 394a35afa (its java.ae and check.ae as an ARBACE_PATH overlay, or its tree).
  - **H1, the program had no repr/java.** `attach_copy` carries every loaded file under a path no base embeds
    (arbace.j2g.embed/excluded, less arbace/lang/, the runtime), as a file of `arbace_crop_paths`: it must lie under the
    crop's sources, or the program is refused by name ("which none of its sources holds: neither the base nor src/ would hold
    it"). Generic, for any crop.
    - Stand-ins with ARBACE_PATH src/ alone (ARBACE_PATH_FIRST, ARBACE_ROOT the checkout, no checkout on the path; 06:04-06:05):
      Java's program at 394a35afa fails, "Could not locate arbace/repr/java__init.class, arbace/repr/java.ae ..."; after, it
      reads Features, Shape, Circle and Square, 5 forms. Rust's reads shapes.rs, 16 forms, before and after.
    - The refusal: a tree whose crop-sources `:java` lacks repr/java's two entries refuses `attach program java`, status 1,
      naming each of repr/java's 24 namespaces.
    - Each crop's src/ before (394a35afa's tree) and after (06:00:18-06:04:01): c 7, mlir 108, scheme 7, asm 17, wasm 14,
      llvm 7, jvm 12, cpp 7, python 7, haskell 27, ocaml 18, go 7, rust 21 files, each list the same; the files that differ
      are arbace/attach.ae and arbace/attach/server.ae (this review's, in every program) and attachexe/main.ae's `(def key
      ...)` line. Java's 8 become 32: repr/java.ae and the 23 files of arbace/repr/java/ its server loads. No other crop's
      server loads a file no base embeds outside `arbace_crop_paths`.
    - Whether the no-javac path compiles into a program without javac's classes: its 24 namespaces load on stage 0, which has
      no javac class; repr/java's read closure names none (bin/repr-java closure-check, an essential gate step, passing);
      javac's half (javac-read, javac-tree, javac-model) loads only when `Class/forName` finds javac's JCTree
      (javac-hook/try-load-javac-half!). That c2j and j2g compile the 24 is the main host's build to show.
  - **M1, the platform pinned** (CR10-J9).
    - arbace.attach.java reads against the pack alone: REPR_JAVA_PLATFORM or REPR_JAVA_PACK in its environment (which
      `default-platform` would follow) refuses each read in process and the server's start, by name, before its hello (the
      verbs' `:start`; the client's start failure now carries the server's last "attach CROP: ..." line of stderr). Each
      variable set, in process and attached: "attach java: the platform is the java.base pack alone (jdk/platform/java.base.decls,
      CR10-J9); REPR_JAVA_PLATFORM=... in the environment would choose another: refused", status 1.
    - test/java/attach-pack-only.edn names its platform (`:platform`: the pack, its SHA-256, its modules), and
      `java-pack-record` refuses the record before a run when the checkout's pack differs from it or from
      jdk/platform/provenance.edn, when its modules differ, or when a `:pack` row names a module the pack holds (three
      changed copies, each refused).
    - Java's records are exact (`exact-records`): a read under a recorded id that gives forms fails by name, `PASSES NOW`.
      The control (main's): the record's 72 java.management tests with java.management linked into a platform (the
      reviewer's). At 394a35afa, 58 read to forms and passed silently; with the pin, the run is refused at the server's start;
      with the pin taken out (an overlay), 58 `PASSES NOW`, status 1.
  - **M2, messages without generated names, and a reader's failure apart.** A reason's generated class-name parts (`__N`)
    are left out (`plain-reason`), and `thrown-message` says "the reader failed" (`:crash true`) when a reason is an exception
    ("failed FRAME: ...", "CLASS at FRAME", the native parser's). A file with a byte order mark (crop-prepare's p/Bom.java):
    at 394a35afa "...$iter__15579__15583$fn__15584$fn__15585.invoke 1" against "...$iter__13207__13211$fn__13212$fn__13213...",
    judged not the same; now "attach java: the reader failed: java.lang.IllegalArgumentException at
    arbace.repr.java.convert$convert_unit$iter$fn$fn.invoke 1" both ways (row `java reader failures`). The record's
    messages follow: 226 of the 274 rows and check-nread's 16 "failed" fallbacks are "the reader failed"; a crash under a
    recorded id still fails by name unless its message is the row's.
  - **M3, the attached server restarted.** `corpus` restarts the server between two reads after N completed reads
    (ARBACE_ATTACH_RECYCLE=N for any crop, 0 never; Java's default 100, each crop's below, "Restarting a server"), reported
    ("N restarted"). A read that kills its
    server stays that read's failure: a read that exhausts memory on purpose (an overlay of java.ae, mode attached, N 2)
    fails by name, "FAIL java-tests/t03209: attachment: ... the server died during request 2 (read) (exit status 2)", and
    the next reads go to a fresh server, each judged. The in-process side is not restarted: a whole run in process still
    goes in parts (after-tag item 30).
  - **L1:** the five refusals above (samples 16 to 20 of `attach check`, each read at 394a35afa: forms 2, 2, 2, 2, 1).
    module-info.java is refused (read-jdk reads none).
  - **L2:** `:print`'s docstring and this section say what it prints (above).
  - **L3:** row `java unit-of`: `unit-of` of `file-form`'s form against `arbace.repr.java.print/unit` of the written text, on
    the samples' 29 written files (5 in mode `:full`, 24 without), each equal.
  - **L4:** the per-module figures (above).
  - After them (2026-12-19 UTC): `attach check` 236 judged, 0 failed (06:06:07-06:10:08; Java's 32 rows: 21 samples, `java
    thrown records`, `java reader failures`, `java unit-of` among them); `attach embedded` PASS (06:15:23-06:16:22); every
    10th both ways: java-tests (06:11:30-06:13:40) 333 reads, 302 the same, 31 thrown, each its record's, in process 44.3 s,
    attached 49.9 s, 3 restarts, the server's peak 1822 MiB (2854 MiB before, unrestarted); jdk26u-java.base (to 06:15:08)
    19 the same, 0 thrown, in process 32.0 s, attached 35.1 s. `arbace.attach key java`:
    ff71eb499451685929ded363c32f436b9a6dc4fe8ef93b8596df8c4a937fc819. fast5 passes.
- **Owed, the main host's:**
  - `bin/heavy-lock bin/core-kernel attach build java`, and `attach check` and the corpora against it
    (`ARBACE_ATTACH_JAVA=$(bin/core-kernel attach path java)`): the pack embedded from src/ is this task's reading of
    `--resources`, unproved by a build.
  - The javac-attributed read (CR10-J1 (b)): `:read` on javac's tool executable, its fallbacks javac's, against check-read.edn.
  - The platform's other modules (`.tmp/repr-java-platform`, javac's tool's): then the 273 `:pack` tests read, and their record
    retired.
  - The whole corpora both ways: `bin/core-kernel attach corpus java java:java-tests both 1` and `java:jdk26u-java.base both
    1` (here about 16 and 23 minutes, from the parts and the whole in process), with memory for repr/java's 2 MiB a read
    (CR10-J7) or the list in parts.
  - CR10-J7's cause, in repr/java.

#### JavaScript (repr/js, jsi's read, queue 792)

- **The entry** (CR10-JS1): `bin/repr-js read` runs jsi (`jsi dump`, the front end go/arbace/js: ECMA-262's lexer, parser and
  early errors, TypeScript's too) and `arbace.repr.js ae` (the dump read, written as `.ae` text, `ae-text`); attach js runs the
  same two, unchanged: jsi as bin/repr-js read runs it (its goal option, `--lines` unless mode `:full`), its dump read by
  `arbace.repr.js/read-dump`, written by `ae-text`, and that text read back (`read-ae`): the value is the `.ae` text
  bin/repr-js read writes, as Arbace's reader reads it (CR10-A15 (a)). Nothing of repr/js or jsi changed.
- **What the read needs** (CR10-JS2): **jsi's built executable, and stage 0.** jsi is not in stage 0 nor in any base: its Go
  forms are built by Go's toolchain into an executable of their own (`bin/repr-js build`, the crop's light build: about 40 s
  and 1 GB cold, kept by `jsi_key`, the SHA-256 of its forms and Go's VERSION). arbace.repr.js (and arbace.repr.js.print) run
  on stage 0; no base embeds them (arbace.j2g.embed/excluded). The server finds jsi once, at its start (`locate`):
  - a compiled program's: the resources `arbace/attach/js/jsi` and `arbace/attach/js/jsi.edn` (`{:key JSI-KEY :sha256 S}`),
    extracted into a directory of the server's own (`attach-js-PID-jsi-*`, removed when a later server finds its process
    gone), its bytes checked against `:sha256`; on a checkout (no build key) its `:key` against the checkout's `jsi_key` too;
  - else the checkout's `.tmp/repr-js/jsi/jsi`, whose key file must name the checkout's `jsi_key` (computed by
    bin/lib/repr-js/build.bash, as bin/repr-js build keys it) before and after its bytes are read, copied into a directory
    of the server's own as a program's is, and run from there, its SHA-256 in `locate`'s value (review 792's L2: before, the
    server ran the checkout's path, which jsi_build's `mv -f` replaces under it);
  - else the read and the server's start are refused, by name ("no jsi at ... (bin/repr-js build)", "is at key K, the
    checkout's jsi key is K2"). `bin/core-kernel attach check` and `attach corpus js` build jsi first (`jsi_build`, nothing
    when current).
  jsi runs with an empty environment, stdin /dev/null, its stdout read on a daemon thread of its own (not the agent pool, which
  kept a probe's process alive 60 s past its end), killed past 300 s.
- **What the compiled program must carry:** src/ with the attach layer, `arbace/attach/js.ae`, `arbace/repr/js.ae` and
  `arbace/repr/js/print.ae` (no base embeds repr/js: 791's rule, `attach_unembedded`), and jsi at the checkout's key as a
  resource with its record (`attach_built`, new in bin/lib/attach/program.bash: jsi built by `jsi_build`, copied into
  `src/arbace/attach/js/`, its SHA-256 and key written beside). `attach program js DIR` gives 11 files (program.edn, 10 in
  src/, jsi among them, 11 MB); every other crop's set is unchanged (c 7, mlir 108, scheme 7, asm 17, wasm 14, llvm 7, jvm 12,
  cpp 7, python 7, haskell 27, ocaml 18, go 7, rust 21, java 32, as after 791). crop-sources (the key): repr/js, attach/js.ae,
  jsi's Go forms (go/arbace/js, go/arbace/jsi) and its key's scripts (bin/lib/repr-js/build.bash, corpora.bash), so an edit of
  jsi's forms moves the program's key as it moves jsi's.
- **The src/-only stand-in** (ARBACE_PATH DIR/src alone, ARBACE_PATH_FIRST=1, ARBACE_ROOT the checkout, from DIR): jsi found
  as the program's (`:from :program`), arbace.repr.js loaded from src/, four reads (mode `:full`, `:strict`, `:ts`, a
  rejection) the same in process and attached, templates.js printed back byte for byte. Its controls: src/ without
  `arbace/repr/js/print.ae` does not load (FileNotFoundException); jsi with one byte changed is refused ("has SHA-256 ...,
  not its record's"); jsi.edn at another key is refused on a checkout ("is at key 11ba..., the checkout's jsi key is
  00ba..."; *the control failed first*: `locate` read `@(requiring-resolve 'arbace.attach/build-key)`, the atom, always true,
  and took the stand-in for a program; now `@@`), and accepted under `attachexe.main` (a program trusts its record, its
  key the program's).
- **The verbs** (`arbace.attach.js`):
  - `:read` reads one file (CR10-JS3): `{:root :path :goal :full}`, `:path` relative to `:root` (absolute), `:goal` jsi's goal
    (`:script` by default, `:strict`, `:module`, `:ts`, `:dts`: bin/repr-js read's options), `:full` mode `:full` (the
    positions and the layer, every token's text, in the metadata).
  - Its value `{:forms [PROGRAM]}`, the `js/Program` read back, or `{:error (js/error CONSTRUCTOR MESSAGE :pos [START END])}`,
    jsi's rejection (a SyntaxError of the grammar or an early error; a TypeScript code), a value. With `:full`, the crop's
    round-trip checks run on the read (review 792's L1; arbace.repr.js's `round-trip-checks`, the `.ae` text's read-back
    shared): the layer woven, its text the file's byte for byte, the `.ae` text read back the same forms with their
    metadata; a failure is `:misread` in the value (`"full: the :full print differs from the original"`), which the corpus
    counts apart and never judges the same.
  - A throw (CR10-JS5): a request refused before any read (`{:class :request}`): a key `:read` does not take, `:full` not a
    boolean, a goal not jsi's, a `:root` not absolute or not a directory, a `:path` not a string, empty, absolute, with a first
    segment `..`, not a file under `:root`, or whose real path leads out of it (a link); a read that fails otherwise
    (`{:class :reader :crash true}`, "attach js: the reader failed: ...": jsi's exit and its first line on stderr, a dump that
    does not read, a dump that is no program, jsi past its deadline), never a value. One file a request: "a file twice once
    normalized" does not arise.
  - `:print {:forms [PROGRAM]}` is the program's text: mode `:full`'s layer (the original, byte for byte) when the program has
    one, else mode `:lines`' layout (bin/repr-js print and print --full).
  - The environment (CR10-JS4): JSI_EXE (which bin/repr-js read follows) refuses the read and the server's start, by name.
- **CR10-A15 (a):** the judge's `.ae` text is `ae-text` of `js-sorted`'s value (haskell-sorted's walk), with the metadata when
  the program has a layer. JavaScript's forms hold no map CR6 reorders (their maps are the metadata's, {:pos} and {:pos
  :tokens}), so the generic canon-removed control has nothing to see (0 of 24 samples); `js canon-removed` changes sample 1's
  metadata's order itself: judged the same, and with js-sorted undone refused (the `.ae` texts differ).
- **The samples** (`attach check`'s JS rows, 40, every one passing): test/js's templates.js in mode `:full` and `:lines`
  (sample 1: doubles, strings, keywords and metadata: 5 of the 6 mutations apply, no long in the forms), classes.js in
  `:strict`, await-using-in-case.js as a module (an error form: a using declaration in a case clause), web/tiny/main.ts in
  `:ts`, dt.d.ts in `:dts`; crop-prepare's files under .tmp/attach-check/js: a grammar error, an early error (a redeclared
  let), a module's import in the script goal and as a module, a lone surrogate (`'\uD800'`: its string carried both ways, and
  printed back), a Latin-1 file (jsi: "invalid UTF-8 in the source text", an error form both ways), `..x.js`, a with
  statement (forms in the script goal, rejected in `:strict`), a type annotation (forms in `:ts`, rejected as a script); and
  the eleven refusals. Rows: `js print` (10 printed both ways the same, mode `:full`'s byte for byte), `js printed back`,
  `js garbled-forms`, `js judge controls`, `js request keys`, `js reader failures` (jsi stood in for by scripts, in process:
  a panic, a cut dump, a dump not a program, each thrown with `:crash`; a program with an empty layer, `:misread`),
  `js environment` (a server started with JSI_EXE refused at its start, the client's message carrying the server's line),
  `js jsi` (the checkout's jsi at its key, run from a copy of the server's own with the checkout's bytes; the checkout's key
  made another, refused), `js canon-removed`, `js lines round trip` (the attached `:lines` value printed and
  read again, the same forms: the crop's own round trip), `js front matter` (block lists, flow lists over lines, a negative's
  block and flow map, as the crop's lister reads them), `js error records` (below: .tmp/attach-check/js-t262, written afresh,
  with a fixtures' record of its own: a parse negative rejected, two recorded fixtures rejected with their messages, a valid
  file, all passing; rejected and UNRECORDED ERROR: a runtime negative, a resolution negative, a test with none, a fixture
  whose importer is a parse negative; ACCEPTED NEGATIVE: a parse negative read to forms; PASSES NOW: a recorded fixture that
  reads; UNRECORDED, thrown: a file not there).
- **The controls failing first**, each under a mutation of the code in an overlay (`attach check`'s JS rows, one failing
  each): JSI_EXE not checked: `js environment` ("NOT refused"); a jsi exit and an unreadable dump made error forms:
  `js reader failures` ({:error (js/error Crash "jsi exit 2")}); the goal not passed to jsi: `js request keys` (:goal false);
  the real path not checked: `js request keys` (the link out of `:root` read); a runtime negative accepted as a justification:
  `js error records` (one UNRECORDED ERROR, not two). Review 792's fixes, each failing `js error records` alone: a test's
  resolution negative accepted; a fixture's rejection inferred (every fixture not in the record taken as a parse negative's);
  a read to forms the record requires rejected not named (`:expected` off); `js reader failures` with the round-trip checks
  off (the empty layer read as forms); `js jsi` with the checkout's jsi run from its own path.
- **The corpus** (CR10-JS7): `attach corpus js js:test262[@ROOT]`, test262 at its pin (test/js/corpora.edn's
  3cd87557, the js-corpora store's stamp naming its commit and tree), test/ and harness/'s .js files as the crop's lister takes
  them (54330, test/core/attach-corpora.edn's count, newlines and digest checked before any read):
  - each test in the goals its flags give, as bin/lib/repr-js/test262-list.awk reads them (flow lists and block lists,
    `- noStrict`: `js-front-matter`; the goals of every test the lister's, compared file by file, the same but for
    line-terminator-normalisation-CR.js, whose lines end in CR alone: the lister sees no front matter there (its
    test262.bad.tsv), `js-front-matter` reads it, no flags, both goals); a test naming a feature test/js/features.edn puts out
    of scope (stage 3, JSS7 (a)) classed apart, not read (2597), as the crop's own check classes it; harness/'s in the
    script goal;
  - **the fixtures, a classing of attach's own** (review 792's L3): the crop's check reads each of the 294 in either goal
    (`"either"`) and classes the 30 that read in neither; attach reads a fixture as a module alone (a module a test imports),
    and classes apart a fixture every test reaching it is out of scope, by the specifiers' paths (`js-imports`: each string
    literal of a file naming a `_FIXTURE.js` by `./` or `../`, resolved against its directory; through the fixtures importing
    it): 87 classed, 207 read; a fixture whose specifier is built at run time has no importer found and is read. 98970 reads;
  - every read in mode `:full`, under its id `test262/PATH#GOAL`;
  - **error forms judged by test262's own expectation** (`error-records`, `js-error-records`; review 792's H1), both ways:
    - a test's rejection is justified by its own negative in **phase parse alone**, its constructor the error's, and a
      message (nil or empty never matches). A resolution negative fails at link, after the file parsed (the crop's own plan
      expects those 34 tests to read: arbace.repr.js.check/plan's `(if (= ph "parse") ty "ok")`), a runtime one later: the
      file's rejection is UNRECORDED ERROR, the phase named;
    - a fixture's rejection by its row of **test/js/attach-fixture-rejects.edn**, an explicit record: the 9 in-scope fixtures
      jsi rejects as modules (8 module-code/instn-resolve-*, whose importers' resolution negatives fail on the fixture's own
      early error, `0++;` or `break;`; dynamic-import/catch/script-code_FIXTURE.js, `var smoosh; function smoosh() {}`, which
      its 16 importers catch as a SyntaxError of `import()`), each with jsi's message (exact), the importer, the import naming
      it and why its text cannot parse. No importer is inferred: a fixture not there must read;
    - **required too** (`:expected`, review 792's M1): a test with a parse negative read to forms fails by name (ACCEPTED
      NEGATIVE: a reader finding), in every goal it is read in (test262 runs a negative test in each mode its flags allow, and
      expects the error in each; a negative of one mode alone is flagged onlyStrict or noStrict, so read in that goal alone);
      a recorded fixture read to forms fails (PASSES NOW: the row is stale). The summary counts them ("N read to forms where
      the record requires a rejection").
    Any other error form is UNRECORDED ERROR by name: a reader finding, never a row;
  - thrown reads: none recorded (`thrown-records` `{"test262" {}}`, the bound 0): each fails by name, a crash above all.
- **The runs** (2026-12-19 UTC, stage 0, the VM; jsi 00ba2ddaf1989b2e at jsi_key):
  - every 5th both ways (06:32:42-06:57:29, the selection before the fixes below): 19849 reads, all the same both ways, 1719
    error forms, 1703 their record's; the 16 others were the judge's selection, not the reader: 10 staging/sm tests whose
    `flags:` is a block list (`- noStrict`, `- module`), read in a goal they do not take (the strict goal's "'with' in strict
    mode", a module's import as a script), and 6 fixtures: 5 imported only by out-of-scope tests (import-defer,
    source-phase-imports), and dynamic-import's script-code_FIXTURE.js, its importers' evidence not yet read. Fixed:
    `js-front-matter`, the fixtures' importers one directory up and through fixtures, the out-of-scope fixtures classed.
    Then every fixture (208 read) both ways: all the same, 9 error forms, each its record's (8 resolution negatives of
    module-code/instn-resolve-*, script-code's dynamic import).
  - every 7th both ways (06:57:51-07:16:24, the selection as built): 14139 reads, all the same both ways, 1203 error forms,
    every one its record's, 0 thrown; in process 79.3 s (178 a second), attached 411.7 s (34.3 a second, the server's reader
    81.2 s of it), the server's start 692 ms, its peak 1222 MiB, the client's 1494 MiB, 1100.7 s in all.
  - every 7th attached alone, the server restarted every 1000 reads (ARBACE_ATTACH_RECYCLE=1000, 06:57:51-07:05:02): 14139
    reads, 1203 error forms each its record's, 14 restarts, the server's peak 1229 MiB.
  - `attach check` whole (07:06:42-07:10:32): 276 judged, 0 failed, JavaScript's 40 rows among them; `attach embedded`
    (07:12:15-07:13:26): PASS, 226 embedded namespaces, no crop's in their closure.
  - **After review 792's fixes** (H1, M1, L1, L2, L3):
    - the review's probes, as overlays of the new js.ae: seven wrong rejections injected (`list:inj7.list both 1`) each
      UNRECORDED ERROR by name, rc 1 (before: rc 0, "7 error forms checked against the record, 0 not its"; the two resolution
      tests named with their phase); S12.8_A1_T1.js, a parse negative, read to an empty program: ACCEPTED NEGATIVE in both
      goals, and MISREAD (before: rc 0, "2 the same"); instn-iee-bndng-cls.js read to an empty layer: MISREAD (before: "1 the
      same");
    - the whole corpus in process (`local 1`, 07:54:09-08:03:59): 98970 reads, 8500 error forms (8491 reads of parse
      negatives, the crop's own pass/rejected count, and the 9 recorded fixtures), every one its record's, **0
      parse negatives read to forms** (jsi accepts no read of an in-scope parse negative), 0 misread, 0
      thrown; 192.2 reads a second (the round-trip checks with it), the process's peak 3158 MiB;
    - every 7th both ways (07:54:09-08:15:45): 14139 reads, all the same both ways, 1202 error forms each its record's, 0 read
      to forms where the record requires a rejection, 0 misread; in process 91.8 s (153.9 a second: the round-trip checks
      cost about 14%), attached 475.8 s (29.7 a second, the server's reader 97.9 s); one item fewer classed as read (the
      fixtures' classing by specifier: dynamic-import/catch/empty_FIXTURE.js is reached only by source-phase-imports tests),
      so the 7th's selection shifts after it: 1202 error forms, not 1203, no new failure;
    - its server's peak 5075 MiB, its client's 5494: one file, test/staging/sm/String/string-upper-lower-mapping.js (3.2 MB,
      selected now, not before), read both ways alone: the server's peak 5135 MiB, 153 s attached for its two reads (27 s in
      process); the same file with 4de7646f6's js.ae, 4996 MiB and 145 s: CR6's encoding of a 3.2 MB mode `:full` value, not
      the round-trip checks and not growth with the reads (every 200th 801 MiB, every 50th 1119 MiB);
    - `attach check` whole (08:05:03-08:08:53): 276 judged, 0 failed, JavaScript's 40 rows among them.
- **Speed:** in process about 200 reads a second (jsi's dump about 5 ms of it), attached about 36 (the server's reader the
  same 5 ms; the rest CR6's encoding of mode `:full`'s values, the layer's tokens with them, the pipe and the decoding).
- **Memory, and the server's restart:** the server's peak does not grow with its reads: 806 MiB over 497 reads (every 200th),
  1229 MiB restarted every 1000 reads (every 7th attached, 14139 reads, 14 restarts, 06:57:51-07:05:02), 1208 MiB over
  19849 reads unrestarted (every 5th): Go's heap settling at its target, not a leak (jsi runs in a process of its own, a read
  at a time). JavaScript's default is 0, never (CR10-JS8).
- **Owed, the main host's:**
  - `bin/heavy-lock bin/core-kernel attach build js` (jsi carried as a resource: this task's reading of `--resources` for an
    11 MB executable, unproved by a build), and `attach check` and the corpus against it (`ARBACE_ATTACH_JS=$(bin/core-kernel
    attach path js)`).
  - The whole corpus both ways: `bin/core-kernel attach corpus js js:test262 both 1` (98970 reads; here about 2 hours from the
    sampled rates).
  - QuickJS's tests, Bun's test files and TypeScript's cases (the crop's other corpora): not attached here (Bun's TypeScript
    reads take tsc's options, `strict` and `force`, which `:read` does not; TypeScript's cases are units jsi splits).

#### Restarting a server (ARBACE_ATTACH_RECYCLE)

`corpus` restarts a crop's server after N completed reads (review 791's M3), N `ARBACE_ATTACH_RECYCLE`, else the crop's own
default, `arbace.attach.check/recycle-reads`, which names only a crop whose server was measured growing with its reads:
- **Java: 100** (repr/java keeps about 2 MiB a read, CR10-J7);
- **JavaScript: 0, never** (queue 792, measured: the server's peak 1208 MiB over 19849 reads unrestarted, 1229 MiB restarted
  every 1000; JavaScript's part above);
- **every other crop: 0, never**, unless measured otherwise (a restart costs a start-up, 0.6 to 2 s, for nothing).

#### Where 740 stops, and the readers after it

Seven crops are attached (C, MLIR, Scheme, assembly, Wasm, LLVM, the JVM); C++ the eighth since queue 760 (§17.11's C++). The
others, by what each needs:
- **A native reader of a large front end, not yet tried:** Haskell's (arbace.repr.haskell's native reader; 1989 modules extracted
  on the VM; *attached by queue 787*, §17.11's Haskell), Python's (arbace.repr.python.parser; CPython 3.14.10's tarball here, not extracted; *attached by queue 786*, §17.11's Python), Rust's (arbace.repr.rust.native;
  its crates here as packed crates; *attached by queue 790*, §17.11's Rust), OCaml's (its native reader to be confirmed; the 5.5.0 tarball here; *attached by queue 788*,
  §17.11's OCaml). Each fits the design
  (Arbace's own reader, text in) but is evaluated on stage 0 at the front ends' rates (the Rust front's 81% in the evaluator,
  CRS19), so its slices are the next task's, each with its corpus extracted first.
- **Data the VM lacks:** C++'s native reader (`read-cpp-native`, no oracle) reads libstdc++'s headers from the tree made from gcc
  15.2.0's tarball (bin/lib/repr-cpp/sysroot.bash), which is not here (nor are assembly's a64-libgcc files, the same tarball).
  *Corrected by queue 760:* the tarball was on the VM by 09:00 UTC, at repr-cpp's pin (the main checkout's `.tmp/c1/gcc/`, where
  sysroot.bash looks, sha256 438fd996...d25e24e, repr-c's pin too), and llvm-project 23.1.5's (`.tmp/llvm/`, the tree's other
  tarball) at its pin; C++ is attached below. Assembly's a64-libgcc files are now readable here too.
- **Java's, next with those:** repr/java's read on javac's tool executable is a build, but its read without javac
  (`--no-javac`, the native parser and provider, JN9e) runs on stage 0 and fits the design; its corpora (jdk26u's sources, the
  Java checks' tests) are here, and its reads are evaluated too. *Attached by queue 791* (§17.11's Java, CR10-J1).
- **A build:** JavaScript's (jsi's front end, `bin/repr-js build`; *attached by queue 792*, §17.11's JavaScript, CR10-JS2:
  jsi built and carried, its reader stage 0's), the
  JVM's absent corpora (bin/javac-vendor), Wasm's Go-built modules; and every crop's compiled server program (§17.9).
- **Not by this design:** Go's native reader (entangled, CR10-A8 (b); *attached by queue 789 through repr/go's public
  `arbace.repr.go.annotate/read`, CR10-G1, §17.11's Go*); the helper-dump readers' oracle routes (CR10-A14 (c));
  Clojure's, the core's own reader, in the REPL's process (CRS19 (b)).

The main host's runs, beside §17.9's (each crop's program built and `attach check` against it):

```
bin/core-kernel attach corpus scheme scheme both 1
for a in amd64 arm64 riscv64; do bin/repr-asm --arch $a corpus lists; done     # a64-libgcc with gcc 15.2.0's tarball
bin/core-kernel attach corpus asm asm:arm64:.tmp/repr-asm/lists/a64-libgcc.list both 1
bin/core-kernel attach corpus wasm wast:$MAIN/.tmp/wasm/tree/testsuite-92a3d806c7d70f5b63f125e6155b8d76304509f1 both 1
bin/repr-wasm corpus build                                                      # then :read over .tmp/wasm/go/GOOS/*.wasm
bin/llvm-corpus scan                                                            # the split-file sections, then llvm/test whole
bin/core-kernel attach corpus llvm llvm:SRC:LISTS both 1
bin/core-kernel attach corpus jvm classes:PLATFORM,JAVAC-CLASSES,... both 1     # after bin/javac-vendor
for c in gxx-dg gxx-old-deja c-c++-common libstdcxx-testsuite; do                # C++'s whole corpora (queue 760)
  REPR_CPP_CHECK_WORK=.tmp/attach-cpp/$c bin/lib/repr-cpp/pp-check --corpus $c --sample 1 --lists-only
  bin/core-kernel attach corpus cpp cpp:$PWD/.tmp/attach-cpp/$c/$c/roundtrip.list both 1
done
for c in scheme asm wasm llvm jvm cpp; do bin/heavy-lock bin/core-kernel attach build $c; done
```

#### Decisions 740 adds (CR10-A14 onwards; CR10-A11 to A13 are §17.10's)

**DECISION CR10-A14: which readers next, and in which order.**
- (a) **The readers the design allows as it stands (Arbace's own, text or bytes in, CR6's values out, no helper and no build),
  by the size of their read corpora on the host doing the work, smallest first**: each proof as whole as the host allows.
- (b) By the crop's use at the REPL (the readers people attach first).
- (c) The helper-dump readers too (Rust's, Haskell's, OCaml's, Python's, C++'s oracle route): their input is a host toolchain's
  dump, so the server would be a converter of the oracle tier's output, not a reader of the language.
- *Recommended: (a).* Carried.

**DECISION CR10-A15: a map's entry order across the pipe.** CR6 writes a map's entries in the kernel printer's order, so a decoded
value is `=`, has the same encoding and the same metadata, but a small (array) map holds its entries in that order, not the
reader's; a printer that prints a map in its own order prints the two differently.
- (a) **The crop's `.ae` writer prints such a map in a fixed order** (Scheme's layer: `:nodes` then `:end`, today's output
  unchanged): the text depends on the value, not on how its map was built.
- (b) The judge prints both values with the kernel printer (maps in its order) in place of the crop's writer: the crop's own `.ae`
  text left unproved.
- (c) CR6 keeps an array map's order (a container change, every encoded file's bytes).
- *Recommended: (a).* Carried; the next crops' writers are checked for the same (§17.11's judge compares their `.ae` texts).
  Assembly's (C's layout) sorts already; Wasm's did not and now does (a change of the text bin/repr-wasm read writes, §17.11's
  Wasm), so (a) asks the user's ruling for Wasm's writer as well as Scheme's.
- **Open, for the user (review 769b's H1):** (a) holds for printers, not for a value's consumers: where a reader builds a sorted
  map, its order is information CR6 does not keep (Wasm's `:local-names`). Wasm's encoder now sorts what it writes (§17.11's
  Wasm), so no record depends on the ruling; the clause to add is the user's: (d) readers give no sorted maps, or their consumers
  sort; or (c) above, CR6 keeps an array map's or a sorted map's order.

**DECISION CR10-A16: a reader whose forms are inside its value.** Scheme's read-all gives `{:data [{:off :form} ...]}`; §17.4 makes
`:forms` a unit of its own and keeps every other key in the head.
- (a) **The crop's verb gives `{:forms :offsets ...}`** (the same information, the forms a unit): the protocol unchanged.
- (b) The reader's map as it is: the forms in the head, one large unit.
- (c) §17.4 extended to name other keys as units (`:layer`, `:data`): every crop's messages change.
- *Recommended: (a)*; (c) if a layer's size makes the head the attachment's cost (Scheme's: §17.11's corpus numbers).

**DECISION CR10-A17: a crop's forms dialect.**
- (a) **One dialect a crop** (`scheme-forms` 1, ...), in `test/core/dialects.edn` with no table, raised by hand as `c-forms` is.
- (b) One `crop-forms` dialect for every crop's forms: one version for unrelated vocabularies.
- *Recommended: (a).* Carried.

**DECISION CR10-A18: the encodings in the judge.**
- (a) **Both values encoded as one CR6 unit of the crop's dialect, the bytes equal**, beside `=`, CR6's difference and the
  `.ae` texts: the claim "byte for byte" stated in CR6's own terms, for every crop, also one with no `.ae` writer.
- (b) As 681 judged (`=`, the difference, C's texts).
- *Recommended: (a).* Carried.

**DECISION CR10-A19: a file or its text.**
- (a) **Both**: `:path` (the server reads the file, as the crop's tools do: no text on the pipe) or `:text` (the REPL's text, a
  probe).
- (b) Text only, as MLIR's sections.
- *Recommended: (a).* Carried for Scheme, assembly and LLVM.

**DECISION CR10-A20: a reader's settings beyond the file (assembly's dialect).** A file's dialect (its syntax, llvm-mc's lexer
options) and the reader's recovery come from the corpus's list (a test's RUN lines), not from the file.
- (a) **The request names them** (`:arch :syntax :masm-integers :motorola-integers :recover`), each absent one the default, as
  CR10-A12 for C: the server's value never depends on a binding of the client's.
- (b) The request carries the dialect's map itself (`{:arch :syntax :cpp ...}`, the `.ae` header's): one argument, but the
  client then computes what `arbace.repr.asm/dialect` computes.
- *Recommended: (a).* Carried; and for Wasm's rules (review 769b's M4): `:read` and `:read-text` take `:profile`, as `:read-wast`
  takes its script's name, rather than a refusal of the caller's bindings (a request that cannot carry its reader's settings
  would leave the REPL's read different in process and attached).

**DECISION CR10-A21: a crop of several readers.** Wasm reads a binary module, a module's text and a testsuite script.
- (a) **One verb a reader** (`:read`, `:read-text`, `:read-wast`), the request naming it; `arbace.attach/read` takes `:verb`, the
  crop's first reader when absent (`read-verbs`), in process the crop's `verbs` map (`read-local`).
- (b) One `:read` dispatching on the argument's kind (a path's extension, a text's head).
- *Recommended: (a).* Carried.

**DECISION CR10-A22: bytes in.** CR6's values have no bytes (§16.5), so a binary module cannot travel in a request.
- (a) **The server reads the file** (`:path`), as C's and assembly's do; bytes the REPL holds are written to a file first.
- (b) The bytes as a string (Latin-1, one character a byte) or as hex, decoded by the verb.
- (c) A bytes tag in CR6 (a container change).
- *Recommended: (a)*; (b) if the REPL reads modules it holds in memory. Carried: (a).

**DECISION CR10-A23: bytes out.** The JVM's printer gives a class file's bytes, which a reply cannot carry either (CR10-A22).
- (a) **As hex** (lower case, two characters a byte): the reply a string, the client decodes it when it needs the bytes.
- (b) The server writes a file the request names (`:out`), the reply its path and length.
- (c) A bytes tag in CR6.
- *Recommended: (a)* (a class file is kilobytes); (b) if a printer's output is large. Carried: (a). (Wasm's printer here is the
  canonical text; its binary encoder, when attached, the same rule.)

#### Decisions 760 adds (CR10-A24 onwards)

**DECISION CR10-A24: C++'s reader, which route.** repr/cpp reads a file two ways: from tools/cxxdump's dump of clang's AST (the
oracle's route, `read-cpp`) or natively (`read-cpp-native`, CX11: the shared preprocessor and the native parser, whose tree is
clang's AST's shape, converted alike).
- (a) **The native reader alone**: Arbace's own reader, a file in and CR6's values out, the one the round trip's own judge reads
  with (CP243 (a)); no host toolchain at read time.
- (b) Both, the request naming the route: the dump route's input is a host toolchain's output, so its server would convert the
  oracle tier's dumps, not read C++ (CR10-A14 (c)).
- *Recommended: (a).* Carried.

**DECISION CR10-A25: the headers and the target a read depends on.** The native reader reads the headers' tree that
`ARBACE_C_SYSROOT` names (repr/c's preprocessor reads the variable) and Arbace's C++ target `cpp/target/host` relative to the
current directory (`arbace.repr.cpp.host/gxx-dir`; `REPR_CPP_HOST`, `REPR_CPP_TARGET` others), not a request's argument.
- (a) **The server inherits them from its client** (ProcessBuilder's environment and directory, as every server does): `bin/core-
  kernel attach corpus cpp` makes the tree (`cpp_sysroot`) and runs from the checkout's root, `attach check` too; both paths of a
  read see one tree, so the judge compares like with like. A REPL that attaches C++ sets them as the command does.
- (b) The request names the tree (`:sysroot`) and the server binds it: repr/c's preprocessor reads an environment variable, not a
  binding, so this changes repr/c (a dynamic variable beside the variable), every C and C++ read's code path.
- (c) The server makes the tree itself at its start: the tarballs then a condition of every attachment, also of one that reads no
  header.
- *Recommended: (a)*, the departure from CR10-A12's rule (the request names every setting) stated: the tree is the environment
  of both paths, not a setting of one read; (b) when a client attaches C++ from another directory or with another tree than
  its own. Carried: (a).

**DECISION CR10-A26: C++'s samples in attach check.**
- (a) **The tree's samples that include no header** (test/cpp/samples' classes, decls, vexing, auto): the gate's core-attach step
  needs neither tarball (gcc's 101 MB, llvm-project's 179 MB) and stays seconds; the headers' reads are the corpora's proof.
- (b) A sample with `<iostream>` (test/cpp/samples/io.cpp: 368455 tokens, 19 s, 1.9 GB on the VM), the step then needing both
  tarballs and the tree.
- *Recommended: (a).* Carried.

**DECISION CR10-A27: C++'s corpora, which reads.**
- (a) **Mode `:full`, as the own judge's level 5 reads** (the forms with each item's text and the file's head as metadata, which
  the judge compares through CR6's difference and encoding): mode `:lines`' forms are the same forms (`=`) without that
  metadata, and its file form the same less `:positions :full` (checked on classes.cpp, io.cpp and g++.dg's DRs/dr188.C), so one
  read proves both.
- (b) Both modes, each file twice: twice the time for no form `:full` lacks.
- *Recommended: (a).* Carried.

#### Decisions 786 adds (CR10-P1 onwards)

**DECISION CR10-P1: Python's reader, which route.** repr/python reads a file two ways: the helper's (tools/pydump/pydump.py on
CPython, the oracle's) or the native reader's (PY9b, the default of `bin/repr-python read` since PY9), whose dump is the
helper's text byte for byte.
- (a) **The native reader alone**: Arbace's own, a file in and CR6's values out, no host toolchain at read time, the reader of
  the round trip's records mode (queue 431).
- (b) Both, the request naming the route: the helper's would be CPython's output served, the oracle tier's (CR10-A14 (c), as
  CR10-A24 (b)).
- *Recommended: (a).* Carried.

**DECISION CR10-P2: the value of a read.**
- (a) **`{:forms [MODULE]}`, or `{:error ERROR}` for a file `ast.parse` rejects:** the shape the judge's tables take (`:forms`
  for the mutations, the prints and the samples' rows; `:error` a kind of its own in the corpus's counts), the module form as
  `bin/repr-python read` writes it.
- (b) The module or error form bare: every table of the judge would need a Python case.
- (c) The dump's text: a string, no forms crossing the pipe, CR10's point lost.
- *Recommended: (a).* Carried.

**DECISION CR10-P3: CR10-A15 (a) for Python's `.ae` text, where it sorts.** `write-forms` prints a map's entries in their
order, so a value read back from CR6 (its map entries in the kernel printer's order) wrote another `.ae` text:
`type_comments.py`'s module map.
- (a) The writer sorts a map's entries by their keys' printed forms (`map-entries`, as 442e1dcef built it first): the text of
  `bin/repr-python read`'s forms files changes in its maps' order (no record reads it), and repr/python's own writer changes
  for the attach judge's sake.
- (b) **The judge's printer sorts** (`arbace.attach.check/python-sorted`: the value's maps rebuilt as array maps, their
  entries sorted, before `write-forms`), the writer as it was: repr/python's text and records untouched; a later crop that
  needs the same does it in its own judge printer, not in its writer (main, 2026-12-18).
- (c) The judge leaves Python's `.ae` text out: the writer's own text unproved, as CR10-A15 (b).
- (d) CR6 keeps an array map's order: the encoder is queue 784's, not this one's.
- *Recommended: (b).* Built by queue 786's fast-forward (main's word, 2026-12-18), listed for the user.
- *Ruled (the user, 2026-12-18): (b).*

**DECISION CR10-P4: Python's corpora, which reads.**
- (a) **Mode `:full`, the round trip's level 4 read** (each node's `:pos`, the tokens, the encoding): mode `:lines`' forms are
  `:full`'s without positions and tokens (`full->lines`, which the round trip's convert-full checks on every file), so one read
  proves the forms of both; the samples read `:lines` too (`control.py`).
- (b) Both modes, each file twice: a second read and judge a file (not measured) for no form `:full` lacks.
- *Recommended: (a).* Carried; (b) owed as a run, not a decision.

**DECISION CR10-P5: Python's grammars.** The native reader has two generated parsers, 3.14.10's and 3.15.2's
(`arbace.repr.python.lex/*minor*`).
- (a) **`:minor` in the request, 14 the default:** the read names its grammar (CR10-A12's rule), the server binds it; the corpora
  are 3.14's, a sample reads under 3.15's.
- (b) One grammar a server, chosen at its start: a client reading both would attach twice.
- *Recommended: (a).* Carried.

#### Decisions 787 adds (CR10-H1 onwards)

**DECISION CR10-H1: the value of a Haskell read.** The converter's forms hold its literals as records
(`arbace.repr.haskell.syntax/Lit`: the value, its spelling, its line), which CR10-A15 (a) refuses and CR6 does not encode.
- (a) **The forms file's forms:** `forms-text`'s text read back by Arbace's reader, `{:forms FORMS}` (`:misread` beside when it
  does not read back as the forms), or `{:error TEXT}`: what `bin/repr-haskell read` writes and `print` reads, no record; the
  converter untouched.
- (b) The converter's forms: refused by the judge (the control `haskell judge sees a record`), and by 784's encoder.
- (c) The converter changed to hold no record (a literal's spelling as metadata): repr/haskell's forms and records change for
  the attachment's sake.
- (d) The forms file's text, a string: no forms crossing, CR10's point lost.
- *Recommended: (a).* Carried.

**DECISION CR10-H2: Haskell's reader, which route.**
- (a) **The native reader alone** (doc/haskell/NATIVE.md, the round trip's reader since 2026-11-07), the installation read as
  data (`:inst`, `bin/repr-haskell target derive`'s, made without GHC or a C compiler).
- (b) Both, the request naming the route: the helper's is GHC's, the oracle tier's (CR10-A14 (c), as CR10-P1 (b)).
- *Recommended: (a).* Carried.

**DECISION CR10-H3: the GHC installation of a read.**
- (a) **In the request (`:inst`), absent for a module that needs no preprocessing:** the read names what it reads (CR10-A12's
  rule); the gate's samples need none.
- (b) One installation a server, from its environment at its start: a client reading for two installations attaches twice, and
  a sample's read depends on the server's environment.
- *Recommended: (a).* Carried.

**DECISION CR10-H4: CR10-A15 (a) for Haskell's `.ae` text.** `forms-text` writes a map's entries in their order (the
`hs/module` form's `:config`, a mode `:full` form's `:hs/text` in its metadata), which CR6's decoding does not keep.
- (a) **The judge's printer sorts** (`haskell-sorted`: every map, the metadata's too, as array maps sorted by their keys'
  printed forms), the writer as it is: CR10-P3 (b), main's rule for every crop after Python.
- (b) The writer sorts: repr/haskell's forms files change (the round trip's records read them).
- *Recommended: (a).* Built.

**DECISION CR10-H5: Haskell's corpora, which reads.**
- (a) **Mode `:full`, the text level's read**, over repr/haskell's corpus (the boot libraries, the round trip's) and
  eval-corpora.edn's corpora with `:files` (samples, synthetic, nofib, the testsuite) under GHC's default flags, their
  selection `bin/hsi pins --count`'s; a module that does not convert in `:full` classed and read in `:lines`.
- (b) Both modes over every corpus: twice the reads for no form `:full` lacks (mode `:lines`' forms are `:full`'s less the
  places and tokens).
- (c) The testsuite and nofib under their tests' own flags (all.T's, the Makefiles'): a plan neither corpus has for the read
  level yet.
- *Recommended: (a).* Carried; (b) and (c) owed as runs.

**DECISION CR10-H6: when a corpus run fails** (queue 787c, the review's H1: the shared count let a run whose every read threw
pass).
- (a) **A declared bound:** a run fails on any read not the same, on a value with `:misread`, when it judges no value, and when a
  corpus's thrown reads (both ways alike in mode both, the one side's in mode local or attached) pass the bound
  test/core/attach-thrown.edn records for it (the crop's corpus by the item's `:corpus`, else its id's first name), each
  bound the count of a whole run whose reads are classed here; a corpus not there may throw none. Raised by hand with its run
  and classes, lowered when a reader's fix makes reads values.
- (b) Thrown reads never fail a run, the totals alone reporting them: 787's gap.
- (c) Any thrown read fails a run: the testsuite's 619 classed limits of the converter would fail every run, hiding a new one.
- *Recommended: (a).* Built: Haskell's ghc-9.14.1 6, testsuite 619, nofib 27, samples and synthetic 0; Python's corpora 0
  (786's runs); other crops' corpora none, so a thrown read there now fails the run until its bound is recorded (C++'s
  gxx-old-deja's 2 NullPointerExceptions of §17.11's C++ part, fixed by queue 771 on its branch, among them).
- *Ruled (the user, 2026-12-18): (a).*

**DECISION CR10-H7: the installation's keys, in the request and in the gate** (queue 787c, the review's L4 and L6).
- (a) **`:inst` and `:hspp` absolute, a relative one refused** (the server's directory is not the client's, and the read runs in
  the module's), **and the gate's samples read them where the installation is**: test/haskell/cpp/Trad.hs and an .hsc output with
  `:inst` and `:hspp`, the row `haskell installation keys`; where it is not (the gate's checkout, which derives none), the row
  says so. The trade: the gate's key does not hold `.tmp/`'s installation, so a server dropping `:inst` or `:hspp` is caught by a
  run where the installation is (hand runs, the corpora's hosts), not by the gate's own (a control: a server that drops both
  fails `attach check` at three rows, d6eabdea5's judge passed it).
- (b) Relative paths resolved against the module's directory: a request's meaning then depends on `:file`.
- (c) The gate derives the installation (8 s, the corpus's tarball fetched, about 34 MB): the gate's step would fetch.
- *Recommended: (a).* Built.
- *Ruled (the user, 2026-12-18): (a).*

#### Decisions 788 adds (CR10-O1 onwards)

**DECISION CR10-O1: the value of an OCaml read.**
- (a) **The forms file's form:** the converter's forms written by `write-forms`, checked by `read-check` and read back,
  `{:forms [FILE]}`, or `{:error ERROR}`: what `bin/repr-ocaml read` writes and `print` reads (CR10-H1 (a)'s rule).
- (b) The converter's forms as they are: `read-check` makes them `=` to the read back ones, but the round trip reads the file.
- (c) The dump's text, a string: no forms crossing.
- *Recommended: (a).* Built.

**DECISION CR10-O2: the identity of OCaml's corpora** (787c's rule: a corpus run refuses a tree that is not its pin's).
test/ocaml/corpora.edn records counts and lines, no digest; the tarball's tree has no marker naming its SHA-256 (its VERSION),
an opam package's an empty `.extracted`.
- (a) **The attach layer's table, test/core/attach-corpora.edn:** per corpus the count and the `sums-digest` of its selection,
  measured once from fresh extractions of the pins (their SHA-256 checked first), refused when either differs.
- (b) test/ocaml/corpora.edn gains `:digest`: repr/ocaml's record, every OCaml step's key moves, and its `corpus check` would
  not check it.
- (c) The count alone, and the markers: a tree of the same count and other content passes (787's M2).
- *Recommended: (a).* Built.

**DECISION CR10-O3: OCaml's corpora, which reads.**
- (a) **Mode `:full`, the text level's read, every file of the 16 corpora** (the round trip's and the opam set's), each under its
  path relative to the base, a file's kind by its extension.
- (b) Both modes: twice the reads for no form `:full` lacks (`:lines`' forms are `:full`'s less the layout).
- (c) The files the record passes by a toplevel's read (`own verdict: read as the toplevel reads ...`) read with `:toplevel`
  too: a second read of the 9 files the record passes so (12 with the 3 it passes "as the script reads it"), whose plain
  read the record classes already.
- *Recommended: (a).* Carried; (b) owed as a run.

**DECISION CR10-O4: CR10-A15 (a) for OCaml's `.ae` text.** `write-forms` writes a map's entries in their order.
- (a) **The judge's printer sorts** (`ocaml-sorted`, haskell-sorted's walk), the writer as it is: CR10-P3 (b).
- (b) The writer sorts: repr/ocaml's forms files change (its round trip's records read them).
- *Recommended: (a).* Built.

#### Decisions 789 adds (CR10-G1 onwards)

**DECISION CR10-G1: how attach go reaches repr/go's reader.** `bin/repr-go read`'s entry, `arbace.repr.go.annotate -main read`,
writes files and exits. Its work, `read-corpus`, `read-job` and `checked`, is private.
- (a) **A public `read` in annotate.ae, non-exiting**: one spec in, data out (each job's outcome, its forms, its summary line),
  DIR written only when asked. `-main read` becomes a thin wrapper over it, its files and `DIR.tsv` the same. attach go calls
  `read` alone, never a tamago/ or internal/ path.
  - The cost: annotate.ae is embedded, so the base's key moves, and stage 0 evaluates the file from the checkout until the
    re-seed.
- (b) The private functions through their vars: this reaches past the entry.
- (c) The read rebuilt from public pieces (`ld/jobs`, `load-sessions`, `annotate`, `rg/convert-data`): it still needs the
  private `checked`, and it duplicates `read-job`.
- (d) A process per request (`bin/repr-go read`): every read cold (no warm session: strconv 6.7 s cold, 0.4 s warm), and the
  speed both ways means nothing.
- *Recommended: (a).* Main's call (the main session, 2026-12-19), carried, not the user's ruling; built.

**DECISION CR10-G2: the unit of a Go read and its value.**
- (a) **One package or one program a request** (a program with the files its action line names, `:with`, read from its `:dir`,
  GOROOT/test for $GOROOT/test's, as bin/repr-go reads them), its value the forms files `read` writes, read back: the package file's forms
  but its `load` forms, then each file's, in a flat `:forms` vector that `print`'s `collect-forms` takes as it is. Type errors
  ride along as `:checker-errors` and `:first-error`; a file go/parser rejects is a `go/error` form in gc's words.
- (b) A whole spec a request (several jobs): a value of several packages, with no per-package verdict.
- (c) A file a request: the forms need the package's types (the annotations), so a file is not a unit of the reader.
- *Recommended: (a).* Built.

**DECISION CR10-G3: a conversion that fails** (linux-errtest's 64 programs: the converter refuses a program whose type errors
leave an annotation missing, and the helper's conversion fails alike).
- (a) **Thrown** (`{:class :reader}`, the message the converter's), counted and bounded per corpus. The bound is test/core/attach-thrown.edn's
  64, which equals the record's `:raw-only`. Since 789's review (M1) each thrown read is also checked against the record's row
  by its id and message, so a sampled run allows only its own sample's recorded reads.
- (b) A value, `(go/error :convert MESSAGE)`: the reader's own failure becomes a value a client might take for the program's.
- *Recommended: (a).* Built.

**DECISION CR10-G4: the identity of Go's corpora.**
- (a) **native-check's ids and the pins.** The ids come from test/repr/go/native-check-ids.edn (repr/go's denominator,
  committed, so no gocmp builds a list). The tree is checked against seed/goroot.sha256 (VERSION and src/) and
  seed/goroot-test.sha256 (test/), each hashed as bin/lib/seed-go.bash hashes it, before any read.
- (b) A digest per corpus in test/core/attach-corpora.edn (OCaml's CR10-O2): the pins already name the trees whole.
- (c) bin/repr-go's corpus lists (gocmp's): a build, and a TamaGo go run, for a list the ids already hold.
- *Recommended: (a).* Built.

**DECISION CR10-G5: CR10-A15 (a) for Go's `.ae` text.**
- (a) **The judge's own text**: the forms printed with their metadata, one a line, of `go-sorted`'s value (CR10-P3 (b)).
  repr/go's writer (`arbace.repr.go.layout`) lays out the converter's forms with their comments, not forms read back.
- (b) repr/go's layout writer made to take forms read back: a change to repr/go for the judge alone.
- *Recommended: (a).* Built.

**DECISION CR10-G6: Go's key.**
- (a) **repr/go's sources as the reader's input**: arbace/repr/go.ae, arbace/repr/go/ and arbace/attach/go.ae, with
  `server-sources`, and (789's review, M2) the checkout's other sources that shape the forms: goi's checker, the loader's
  arbace.box.plan, the dumper's Go forms and gc's syntax driver. A repr/go edit moves Go's key. The program copies none of them (the base embeds them), and no tamago/ path is
  among them (CR10-G1).
- (b) The tamago/ trees the reader loads when goi's table lacks the dumper: those are the box's, moving after the re-seed.
- *Recommended: (a).* Built.

**DECISION CR10-G7: Go's forms dialect.** test/core/dialects.edn has `"go-forms"` (version 1, "the Go forms
(doc/go/GOI-SPEC.md), tamago/"), the vocabulary repr/go writes (tamago/goroot's forms are its conversions).
- (a) **The same dialect, version 1**: no new entry (the table is append-only, and nothing new is meant).
- (b) A new entry, `"go-repr-forms"`: a second name for one vocabulary.
- *Recommended: (a).* Built.

#### Decisions 790 adds (CR10-R1 onwards)

**DECISION CR10-R1: how attach rust reaches repr/rust's reader.** `bin/repr-rust read` runs two public functions:
`arbace.repr.rust.native/dump-forms` (the native reader's dump) and `arbace.repr.rust/read-dump` (the converter of a dump file,
which writes the forms file and checks it reads back).
- (a) **The same two, through files of its own**: the dump written as the dump verb writes it, read-dump into a temporary
  directory, the forms file read back; nothing in repr/rust changes. The value is what `bin/repr-rust read` writes, byte for byte.
- (b) A new public `read` in arbace.repr.rust returning forms (as 789's `annotate/read`): a change to repr/rust for an entry
  its two functions already give.
- (c) The converter's pieces (`convert-file`, `forms-text`, `with-comments`, `check`) called in memory: it duplicates
  read-dump's configuration (crate-of, the namespace root, the source's lines), which would drift.
- *Recommended: (a).* Built.

**DECISION CR10-R2: the unit of a Rust read and its value.**
- (a) **One file a request**, with its corpus's crate (`:corpus`, `:dir`) or a crate of its own, its value the forms file read
  back; a file rustc's parser rejects an `rs/error` form with rustc's diagnostic; a misread a `:misread` value.
- (b) A crate a request: a value of many files, with no per-file verdict, and a crate is not a unit of the reader.
- *Recommended: (a).* Built.

**DECISION CR10-R3: a conversion that fails.**
- (a) **Thrown** (`{:class :reader}`), and checked by name against repr/rust's record (`thrown-records`): no read of the
  corpora is recorded thrown, so each fails by name, bounds 0.
- (b) A value: the reader's failure becomes a value a client might take for the file's.
- *Recommended: (a).* Built.

**DECISION CR10-R4: the identity of Rust's corpora.**
- (a) **test/rust/corpus-CORPUS.edn's files and a row of test/core/attach-corpora.edn** (count, newlines, digest, measured from
  the pin's extraction), checked before any read, as OCaml's (CR10-O2).
- (b) The apk's or tarball's SHA-256 alone: the extracted tree is what is read, and the pin does not name it.
- *Recommended: (a).* Built for rustc-1.99.1 and rustc-1.99.1-library; the other three rows owed by the main host.

**DECISION CR10-R5: CR10-A15 (a) for Rust's `.ae` text.**
- (a) **The judge's own text**: the forms printed with their metadata, one a line, of `rust-sorted`'s value (CR10-P3 (b)).
- (b) repr/rust's writer (`forms-text`): it writes the converter's forms (Lits, comments), not forms read back.
- *Recommended: (a).* Built.

**DECISION CR10-R6: Rust's key.**
- (a) **repr/rust's sources and what the reader reads from the checkout**: arbace/repr/rust.ae, arbace/repr/rust/,
  arbace/attach/rust.ae, tools/rsdump/RUSTC_VERSION and the five corpus files of test/rust/, with `server-sources`.
- (b) repr/rust's sources alone: a pin or corpus edit would change the forms (the `:config`, a crate) with the key unmoved.
- *Recommended: (a).* Built.

**DECISION CR10-R7: Rust's forms dialect.** test/core/dialects.edn had no Rust entry.
- (a) **A new entry, `"rust-forms"`, version 1** (appended, as `"ocaml-forms"` was): the forms file repr/rust writes, read back.
- (b) None: CR6 refuses a unit of a dialect it does not know.
- *Recommended: (a).* Built.

**DECISION CR10-R8: a corpus run's error forms (review 790's M1).** An error form judged the same both ways said nothing of
whether the file is one the reader should reject.
- (a) **Checked against a record, per crop** (`error-records`, as `thrown-records` checks throws): each error form must match
  its file's row, or fail by name. A corpus whose record only counts is `:unchecked`.
- (b) A bound per corpus, as attach-thrown.edn's: it counts, so one wrong rejection could hide behind another right one's
  absence.
- (c) Equality only, as before: the reader's own crash passes as a value.
- *Recommended: (a).* Built for Rust and Go; the other crops listed (§17.11's Rust, "Fixed (review 790)").

**DECISION CR10-R9: a killed Rust server's temporary directory (review 790's L5).**
- (a) **Named by the server's PID and removed when the namespace next loads, if that PID is not running**: no run of its own,
  no directory of a live server touched.
- (b) Left to the system's temporary directory cleaning: TMPDIR is the checkout's .tmp/tmp under bin/, which nothing cleans.
- (c) The dump kept in memory: read-dump takes a dump file and writes a forms file, and CR10-R1 (a) changes nothing in
  repr/rust.
- *Recommended: (a).* Built.

**Queue 815: every attached crop's failures judged against a record** (CR10-R10; 790's review's M1 across CR10; branch
cr10-error-records-815-1219 from 54c312c85; the VM, stage 0, 4 cores; logs in the worktree's .tmp/815/).
- **The rule, every crop and corpus:** a read's failure, an error form or a throw, passes a corpus run only when a record names it
  by its id with its message (and its span where the crop gives one); a corpus expected to read whole has the empty record (any
  failure fails); a nil message never matches. A record's row is justified by the corpus's own expectation (an expected-error
  file or section, a test the corpus marks invalid, the native toolchain's own rejection in the oracle records), cited in the
  record. A failure with no such justification is not recorded: it is a finding of the reader, and the corpus run it occurs
  in fails until it is fixed. Mechanics: `error-records` (each crop's `:records`, `:match`, and `:errors`, the error forms a
  value holds: `{:error E}` by default) and `thrown-records`; an unmatched error is `UNRECORDED ERROR ID`, a throw `UNRECORDED
  ID` (or over its bound, `BOUND`), each failing the run.

**DECISION CR10-R10: which record judges a crop's failures (queue 815, CR10-R8 (a) across CR10).**
- (a) **The crop's own check's record where it names the rejection with its message** (Wasm's wast-results.edn, C's round
  trip, MLIR's read-results.edn, Scheme's Chez dumps, Python's corpora.edn, LLVM's ref-opt23.edn), a new record only where
  none names it (Go's linux-errtest-rejects.edn), written from a run and each row justified by the corpus's expectation; a
  record's row the crop's check does not pass (its verdict not `:pass`) never matches.
- (b) A record of the attach layer's own for every crop (test/core/attach-errors.edn), written from a run: one place, but a
  second copy of each crop's verdicts that can drift from its check's.
- (c) Bounds only (attach-thrown.edn's shape, for error forms too): counts, CR10-R8 (b)'s weakness.
- *Recommended: (a).* Built for Wasm, C, MLIR, Scheme, Go, Python, OCaml and LLVM, with Rust's (790); asm and jvm record no
  throw (below).
  `:unchecked` is left only where a record is owed by the main host (Scheme's chez-mats and ecraven-r7rs).
- **Wasm** (the testsuite, `wast:`): a script's value holds each command's rejection as a value (`:malformed M`, the reader's;
  `:crash M`, another exception's, 790's M1 shape), keyed FILE#K. The record is test/wasm/wast-results.edn: a rejection passes
  only on a command the script expects rejected (an `assert_malformed`'s, its main row `testsuite/FILE#K` passing) with the
  message the script expects (its msg row: M starts with the script's string, the reference runner's rule, WAS8 (a); or, where
  the msg row is a recorded `:fail`, its recorded message, binary.wast#82 and its proposal's copy). A `:crash` never passes, nor
  a rejection of a command the script expects read. Throws: no bound, so any fails (as before).
  - The control `wasm error records` (`attach check`): testsuite/bad.wast (a module the reader rejects, then an
    `assert_malformed` whose message is not the script's) fails with bad.wast#1 and bad.wast#2 by name, and binary.wast#82's
    rejection matches its record but not as a `:crash` nor with another message; with Wasm's entry removed (54c312c85's
    behavior) the run passes, "1 the same", and the row is false.
  - Injected (an overlay of arbace/repr/wasm/wast.ae whose read-items throws an NPE on INJECT_NPE), a script of two modules:
    with 54c312c85's check.ae, status 0, "1 the same both ways" (03:54:35); after, status 1, `UNRECORDED ERROR
    testsuite/inj.wast#1: ... {:head "module", :crash "injected fault"}` (03:54:37).
  - The testsuite whole both ways, 54c312c85's check.ae against after: 293 scripts, 8274 commands, 293 the same both ways,
    status 0 both (03:54:44-03:55:36, 03:55:36-03:56:32); after, "2306 error forms checked against the record, 0 not its".
    No reader finding.
- **Scheme** (`scheme`: the corpora of test/scheme/corpora.edn that are here, whimsical by go-whim's tree, and the probes): a
  read's `{:error {:class :message :at}}`. The record is Chez Scheme 10.3.0's own rejections, its dumps' committed subset
  (test/scheme/records/essential, the pack scheme-chez-dumps' probes and essential corpora, read in `#!r6rs` mode as repr/scheme
  reads), with bin/repr-scheme check's verdict (test/scheme/check-read-results.edn): a probe's row always (its reference may be
  the report's grammar, SCS5 (b)), a corpus file's only where Chez rejects it. A rejection passes when its row's verdict is
  `:pass`, it has a message, and its class is the reference's: `chez-class` of Chez's message, or, for a probe, the report
  grammar's own reading of its text (arbace.repr.scheme.report's read-all, the check's `class-ok?`). The message and the offset
  were not compared at first (the check compares neither); since the review (M1, below) both are, against the reader's own
  recorded per id. A corpus Chez rejects
  nothing of (every corpus file read whole, whimsical among them) has the empty record.
  - Left for the main host: chez-mats (Chez's own dialect, 39 rejections: `#1=` labels, `1-` symbols in `#!r6rs` mode) and
    ecraven-r7rs (R7RS, 11), corpora.edn's `:check false`, whose Chez dumps are not in the pack: `:unchecked` here until the
    oracle tier records Chez's reads of them (the oracle toolchain, never on the VM).
  - The control `scheme error records`: probe/bad, `(a`, fails by name both ways ("no recorded rejection"); probe/tok-0004, the
    same text, is Chez's rejection and its record's; the matcher refuses that rejection with no message or another class. With
    Scheme's entry removed (54c312c85's behavior) the run passes and the row is false.
  - Injected (an overlay of arbace/repr/scheme/full.ae whose read-full answers `{:class :other :message nil}` on INJECT_REJECT),
    probe/inj and srfi-1/inj.scm: with 54c312c85's check.ae, status 0, "2 the same both ways" (04:00:14); after, status 1, both
    `UNRECORDED ERROR` (04:00:15).
  - The corpora and probes whole both ways (1583 items, 795 rejections), 54c312c85's check.ae against after: 1583 the same both
    ways, status 0 both (04:00:20-04:03:01, 04:03:01-04:05:55); after, "745 error forms checked against the record, 0 not its"
    (690 Chez's class, 45 the report's). No reader finding.
- **MLIR** (`tier:`, the core tier's sections, test/mlir/corpus-tier.tsv): a read's `{:error {:line :col :msg}}`, the line the
  section's. The record is test/mlir/read-results.edn (bin/repr-mlir roundtrip's): its rows whose reason is the reader's
  rejection of a section that expects errors, `read error at line L:C: MESSAGE (the section expects errors)` (an
  `expected-error` in the section, or its file's RUN line under `not`: arbace.repr.mlir's `expects-errors?`, the corpus's own
  expectation), keyed FILE#SECTION in the corpus of its first directory, the line made the section's by the tier's first line.
  A rejection passes when its line, column and message are the record's. A rejection of a section that does not expect errors
  is not recorded (read-results' one such row, samples/read-samples.mlir#9, is no tier section); a directory with none has the
  empty record.
  - The control `mlir error records`: IR/bad.mlir#0 (a use of an undeclared value) fails by name both ways; the matcher takes
    Dialect/Affine/invalid.mlir#27's recorded rejection and refuses it with another line, another message or none. With MLIR's
    entry removed the run passes and the row is false.
  - Injected (an overlay of arbace/repr/mlir.ae whose read-section rejects a section holding INJECT_REJECT), IR/inj.mlir#0 and
    Dialect/Affine/invalid.mlir#27: with 54c312c85's check.ae, status 0, "2 the same both ways" (04:07:44); after, status 1,
    `UNRECORDED ERROR IR/inj.mlir#0: no recorded rejection` and `UNRECORDED ERROR Dialect/Affine/invalid.mlir#27: the record's
    rejection is {:line 6, :col 78, ...}` (04:07:59).
  - The tier whole both ways (9343 sections, 564 rejections), 54c312c85's check.ae against after: 9343 the same both ways,
    status 0 both (04:08:44-04:14:22, 04:14:22-04:20:02); after, "564 error forms checked against the record, 0 not its". No
    reader finding.
- **C** (`torture:DIR`, core-kernel attach lists' torture-execute, torture-compile and torture-execute-mirror, the item's corpus
  now the list directory's name; `musl`, corpus musl): a read's `{:error [MESSAGE ...]}` (`:class :panic` for the reader's own
  crash) or `{:refused CLASS :message M}`. The record is test/repr/c/roundtrip-results.edn (bin/repr-c roundtrip's): its rows
  that pass with the reader's rejection, `pass: read error, ..., gcc BASIS: DETAIL`, DETAIL the read's first error and BASIS the
  expectation that justifies it, `both-reject` (the reference rejects it too: cc's, else gcc 15.2's recorded status,
  test/repr/c/parse-gcc.tsv), `own-rejects` (its dg-error directive at that line, in those words) or `own-invalid` (its recorded
  verdict, test/repr/c/print-own.edn). A rejection passes when its first message is the row's DETAIL; a panic or a refusal never
  does. musl, read whole, has the empty record.
  - The control `c error records`: torture-execute's bad.c (`return 1 +;`) fails by name both ways; the matcher takes
    20020404-1.c's recorded rejection (both-reject) and refuses it as a panic, with another message or none. With C's entry
    removed the run passes and the row is false.
  - Injected (an overlay of arbace/attach/c.ae whose read-local answers `{:error ["panic: injected fault"] :class :panic}` for a
    path holding INJECT), INJECT.c and 20020404-1.c in torture-execute: with 54c312c85's check.ae, status 0, "2 the same both
    ways" (04:38:42); after, status 1, both `UNRECORDED ERROR`, 20020404-1.c's with its recorded detail (04:38:45).
  - Local, every file (after): torture-execute 1672 files, 7 rejections, each its record's (04:23:00-04:27:46);
    torture-execute-mirror 101, none (04:38:14-04:38:35); torture-compile 1791, 7 rejections, 3 their record's and **4 reader
    findings** (04:27:46-04:38:14): limits-declparen.c, limits-exprparen.c, limits-pointer.c and limits-structnest.c answer
    `panic: stack overflow` on stage 0, where the round trip's record has them read (`read ok, l1 equal, l2 equal`, gcc agree).
    Before 815 they passed as the same panic both ways. *Corrected by the review (L1, item 31):* it is not the attached read's
    stack. The round trip's own read on stage 0 gives the same panic; its record's "read ok" is a compiled host's. Two limits
    stop an evaluated parse: the nesting bound `arbace.repr.c.parse/*max-nest*` (4,000 by default, where
    bin/lib/repr-c/roundtrip:73 exports `REPR_C_MAX_NEST=20000`, which the attach path did not pass), then stage 0's
    `Evaluator/MAX_DEPTH`, 10,000 calls (below 5,000 levels; the files nest 10,000). Their class since: below.
  - Both ways, 54c312c85's check.ae against after (samples): torture-execute every 4th (418), the same, status 0 both
    (04:38:52-04:41:40, 04:50:12-04:53:03); torture-execute-mirror whole (101), the same, status 0 both (04:46:26-04:47:13,
    04:57:57-04:58:44); musl every 10th (133), the same, status 0 both (04:47:13-04:50:12, 04:58:44-05:01:48);
    torture-compile every 8th (224), status 1 both: limits-externdecl.c past the attachment's deadline (120 s) both times, as
    before 815, and after, the new failure only, `UNRECORDED ERROR torture-compile/limits-structnest.c` (the finding above)
    (04:41:40-04:46:26, 04:53:03-04:57:57). The whole lists both ways are the main host's.
- **Go's linux-errtest** (`go:linux-errtest`; 790's review had left it `:unchecked`, its error forms judged by equality only):
  the record is test/repr/go/linux-errtest-rejects.edn, new, [KEY TEXT] for each of the 73 programs go/parser rejects, TEXT gc's
  syntax errors as the read gives them (`(go/error :syntax TEXT)`), written from a read of every program on stage 0
  (05:03:11-05:04:25: 659 programs, 73 rejected). Each row is justified by the program's own header (`// errorcheck`, 71;
  `// errorcheck -d=panic`, 2: the test expects gc to reject it) and by native-check's record of gc's own rejection with the same
  errors (test/repr/go/native-check-results.edn, `:rejected 73 :rejected-agree 73`); `go-error-records` refuses the record when
  its count is not both. A rejection passes when it is `(go/error :syntax TEXT)` with its row's TEXT. `:unchecked` is gone.
  - The control `go error records` now reads semi1.go under linux-errtest/syntax/semi1.go (its record's) beside test/bad (no
    record's): exactly test/bad fails by name, and the matcher refuses semi1.go's rejection with no text or another kind. With
    54c312c85's Go entry (linux-errtest `:unchecked`, no row matching) the row is false.
  - linux-errtest whole, local (both ways whole runs out of the 8 GiB limit on stage 0, at 54c312c85 as after: `fatal error:
    out of memory` in a BigInteger division, 05:09:00-05:14:41 and 05:15:03-05:20:53), 54c312c85's check.ae against after: 659
    programs (73 rejected, 64 thrown within their bound), status 0 both (05:22:17-05:23:37, 05:24:48-05:26:21); before "0 error
    forms checked", after "73 error forms checked against the record, 0 not its". Both ways every 10th (66): 59 the same, 7
    thrown alike, status 0 both (05:23:37-05:24:48, 05:26:21-05:27:45); after, 6 checked, 0 not its. No reader finding. The
    whole both ways is the main host's (its memory).
- **Python** (`python:`; corpora.edn's :rejected had no reader): the record is test/python/corpora.edn's `:rejected` rows,
  [REL KIND MESSAGE], tools/pydump/corpus.py's record of CPython 3.14.10's ast.parse rejecting the file (KIND its exception's
  class; `:type-comments` where only ast.parse(type_comments=True) rejects it, a SyntaxError), per corpus by REL. A rejection
  passes when its form `(python/error KIND MESSAGE ...)` has the row's kind and message (a HelperError, the dumper's own
  failure, never). A corpus with no row has the empty record.
  - The control `python error records`: errors/bad.py (`def f(:`) fails by name both ways; the matcher takes
    errors/future-braces.py's recorded rejection (`SyntaxError "not a chance"`) and refuses it as a HelperError, with another
    message or none. With Python's entry removed the run passes and the row is false.
  - errors, samples and synthetic (the checkout's, 226 files, 2 rejections) both ways, 54c312c85's check.ae against after: 226
    the same, status 0 both (05:14:41-05:14:59, 05:20:53-05:21:12); after, "2 error forms checked against the record, 0 not
    its". Left for the main host: stdlib, lib-test (its five rows, test_tarfile.py's the `:type-comments` one), language-core
    and site-packages, whose trees are not on the VM (CPython's tarball is, not extracted: the user's 2026-12-07 ruling).
- **The throwers** (asm, llvm, jvm: a rejection throws, both ways; LLVM's record since, below): their bound in test/core/attach-thrown.edn is none, 0, so a
  thrown read already failed the run by count (`BOUND`; asm's refusals kept as values since the review, H3, below); each now
  records none in `thrown-records`, so every thrown read also
  fails by name (`UNRECORDED ID: no record of corpus ...`), as Rust's do. The controls `asm thrown records`, `llvm thrown
  records` and `jvm thrown records`: a read of a file that is not there fails by name both ways; with the crop's entry removed
  it fails by count only and the row is false.
  - test/llvm's hw.list and probes.list both ways (482 modules), 54c312c85's check.ae against after: 477 the same, 5 thrown both
    ways alike, status 1 both, `BOUND` for each of the five (05:14:59-05:15:03, 05:21:12-05:21:16); after, each also
    `UNRECORDED` by name. The five are probes opt 23.1.5 rejects with the same first message (test/llvm/ref-opt23.edn,
    `:verdict :invalid`): justified rejections that fail by count since 787c, LLVM's record's since (below).
- **OCaml** (`ocaml:`; its 80 error forms judged by equality only before): the record is test/ocaml/attach-rejects.edn, new,
  [ID KIND MESSAGE] for each file the native parser rejects (`(ocaml/error KIND MESSAGE)`: the lexer's or the parser's words, no
  position), written from a read of every file of the 16 corpora on stage 0 (05:28:55-05:33:01: 3162 files, 80 rejected). Each
  row is justified by the file's own verdict in test/ocaml/read-results.edn (OC213 (a): a testsuite test whose reference holds
  the rejection; an opam package's or the stdlib's file its build reads otherwise), the same 80 ids; `oc-error-records` refuses a
  row with no such verdict and a count not theirs. A rejection passes when its kind and message are the row's. (30 of the 80
  were files the corpus reads as a toplevel phrase list: the review's H1, below.)
  - The control `ocaml error records`: samples/bad.ml (`let x = (1 +`) fails by name both ways; the matcher takes pr7847.ml's
    recorded rejection and refuses it with another kind, another message or none. With OCaml's entry removed the run passes
    and the row is false.
  - Injected (an overlay of arbace/attach/ocaml.ae whose read-local answers `(ocaml/error :syntax nil)` for a path holding
    INJECT), samples/INJECT.ml and pr7847.ml's text under its testsuite id: with 54c312c85's check.ae, status 0, "2 the same
    both ways" (05:35:54); after, status 1, both `UNRECORDED ERROR`, pr7847.ml's with its recorded rejection (05:35:57).
  - Local, every file of the 16 corpora (after): 3162, "80 error forms checked against the record, 0 not its", status 0
    (05:36:12-05:40:17). Both ways every 5th, 54c312c85's check.ae against after: the testsuite's 373 (13 rejected) the same,
    status 0 both (05:40:17-05:41:23, 05:43:47-05:44:48); the other 15 corpora's 260 (7 rejected) the same, status 0 both
    (05:41:23-05:43:47, 05:44:48-05:47:00); after, every rejection its record's. No reader finding. The whole corpora both ways
    are the main host's.
- **LLVM** (`llvm:SRC:LISTS`; a rejection throws; at 7ed50bf85 every throw failed by count and by name, its corpus the id):
  the record is test/llvm/ref-opt23.edn (bin/repr-llvm record-opt's record of opt 23.1.5 -passes=verify, the oracle's): its
  `:verdict :invalid` entries, opt's own rejection, by name, with `:first`, opt's first message as verify-check takes it. The
  items' corpus is now `llvm` (one record, by the lists' names), `thrown-records` takes a map `{:records :match}` (and an id
  without its corpus is its own key), and the bound is `:llvm {"llvm" 100}` in test/core/attach-thrown.edn.
  - **The matcher, and why not equality:** the reader throws LLParser's error as `llvm: line N: MESSAGE` (read.ae's `llerr`:
    the line, then `:llvm/message`, LLVM's words); opt's record holds the message without its line. A throw passes when it has
    that shape and MESSAGE equals opt's `:first` exactly: the comparison bin/repr-llvm verify-check itself makes (verify.ae's
    verify-file takes `:llvm/message` as the first message; `sm` is `m == $3`), the line being the reader's wrapping, not a
    normalization of the words. The reader's own refusals (`refuse`'s `(at "...")`, the lexer's `unexpected character ... at
    offset N`) never match: they are not LLVM's words.
  - The control `llvm thrown records` (replacing 815's missing-file row): attrs-p17 (opt's rejection, the reader's message) passes;
    attrs-p52's id over a module the reader rejects in other words fails (`the record's message is ...`), and bad, an id opt's
    record lacks, fails (`no recorded failure`), both ways; the matcher refuses p17's message with the reader's `(at ...)` or
    without its line. With LLVM's entry removed (or 7ed50bf85's empty record) the row is false.
  - Both ways, 7ed50bf85's check.ae against after: hw.list and probes.list (482, 5 thrown): status 1 before (`BOUND` and
    `UNRECORDED` for each of the five), **status 0 after** (06:02:25-06:02:29, 06:02:38-06:02:42); llvm-test-reject.list (200,
    46 thrown): status 1 both, before every throw, after 3 (06:02:29-06:02:32, 06:02:42-06:02:45); llvm-test-reject-opt.list
    (446, 99 thrown): status 1 both, before every throw, after 4 (06:02:32-06:02:38, 06:02:45-06:02:51).
  - Every list but the split sections, local, after (hw, probes, essential, valid, valid-wide, reject, reject-opt, reject-other,
    reject-av: 1959 modules, 06:02:51-06:02:54): 166 thrown, 100 their record's (the bound), 66 by name:
    - **4 reader findings**, a rejection in other words than opt's: Assembler-getelementptr_invalid_ptr (`expected instruction
      opcode`; opt `base of getelementptr must be a pointer`), Bitcode-blockaddress-addrspace (`expected top-level entity`; opt a
      constant expression's type mismatch), CodeGen-X86-GC-badwriteproto (the reader's own `expected a value (at "}")`; opt
      `invalid cast opcode ...`) and Assembler-invalid-inline-constraint (the lexer's `unexpected character "~"`; opt `failed to
      parse constraints`). They keep reject, reject-opt, reject-av and reject-other red until fixed.
    - **56 owed to the oracle tier:** reject-av's 39 and reject-other's 17 modules opt rejects (their verify records say
      invalid) with no entry in ref-opt23.edn, so no first message to name; `bin/repr-llvm record-opt` over those lists (opt at its
      pin, the main host) adds them, and the bound then rises to the count recorded.
    - **6 of valid-wide, reader findings or the item's:** five CodeGen-RISCV-rvv modules are templates their RUN lines pass
      through `sed 's/iXLen/i32/g'` (the read takes the file as written, `expected type`), and tools-llubi-divrem_ub3 (`expected
      instruction opcode`), which verify-check records valid both ways.
- **Left** (not built in 815; the rule holds where a run fails, not where it passes by equality):
  - **C++** (`{:refused CLASS :message M}` values judged by equality only, throws by count): its round trip's own records
    (test/repr/cpp/roundtrip-results/own/) and the gcc testsuite's dg-error lines are the justification to read; the corpora
    (pp-check's lists, .tmp/cpp-gcc) are not on the VM: the main host's.
  - **Haskell** (`{:error TEXT}`, GHC's rejection, judged by equality; throws counted within bounds of 6, 619 and 27, the native
    reader's refusals, §17.11's classes): its error forms want GHC's own rejections as a record, and its throws are converter
    limits, which the rule does not let a record justify: by the rule they are reader findings and ghc-9.14.1, testsuite and
    nofib go red until fixed or ruled otherwise. Ruled since: decision 42 (b), the throws a class of their own, known reader
    limits (§17.11's Haskell, "Known reader limits"); its error forms' record still owed, every corpus `:unchecked` since the
    second review (M1, below).
  - Scheme's two `:unchecked` corpora (above), and the whole corpora both ways named per crop above.
- **815's review and its fixes** (the VM's review, 2026-12-19 06:14-06:40 UTC, "not ready": H1-H3, M1-M4, L1-L6, item 31; fixed
  on the same branch, stage 0, logs in .tmp/815/; "before" is 93d0c6680's check.ae and attach/c.ae as an overlay, "after" the
  fixes'):
  - **H1, OCaml:** 30 of attach-rejects.edn's 80 rows were files the corpus reads as a toplevel phrase list (their own verdict:
    the expect tool's 18, the toplevel's 3, the script's 3, Toploop.use_file's input 1, the ocaml command's `#!` script 5), read
    as an implementation by `oc-items`. Now `oc-items` reads a file whose own verdict is "read as the expect tool|script|toplevel
    reads ..." with `:toplevel true` (the 25 read whole), and `oc-error-records` accepts only a verdict that is a rejection:
    a test's expected one (ocamlc.byte's 20, the toplevel's 15, the script's 2) or a file the build reads only as another tool's
    output (mucppo's output 8, a part of mucppo's outputs 3, sync_stdlib_docs's expansion 2: their own verdicts in
    read-results.edn, followed as they are, no ruling needed). The record holds those 50. **The 5 `#!` scripts** (astring's,
    cmdliner's 2, fmt's and uutf's pkg.ml or build.ml) still fail with `:toplevel` (the reader has no `Lexer.skip_hash_bang`;
    after-tag item 32, the printer must give the line back too): unrecorded reader findings, so **OCaml's opam corpora runs are
    red** on them. The control `ocaml error records` also checks that pr7847.ml's verdict sorts as a rejection and pr7060.ml's
    as a toplevel read. Local, every file of the 16 corpora: 3162, 3107 forms, "55 error forms checked, 5 not its" (the five),
    status 1 (06:41:31-06:45:35). L3: the error form `(ocaml/error KIND MESSAGE)` carries no position (the parser has one,
    the conversion drops it); adding it changes the crop's error form, bin/repr-ocaml read's too: not done here.
  - **H2, Python:** a module read only without type comments holds `:type-comments :rejected` in its map, inside `{:forms}`,
    never looked at. Python's `:errors` now yields it as the error `{:type-comments :rejected}`, matched only by a
    `:type-comments` row (corpora.edn's lib-test test_tarfile.py; kind only, the read carries no message), an error form only by
    a row that is not. The control `python error records` reads errors/tc.py (`x = 1` / `pass  # type: int`) beside bad.py: both
    fail by name; the matcher takes the error under test_tarfile.py's row, not under future-braces.py's.
  - **H3, assembly:** a refused statement inside a conditional block, or under `:recover`, is kept as `(asm/unread TEXT
    MESSAGE)` in the forms. Assembly's `:errors` (`asm-unread-errors`) now yields each, keyed `ID@LINE` (the file read again for
    the lines), with the round trip's own reason it is expected (arbace.repr.asm's check-one): outside a block, in an error test
    (`not llvm-mc`) at a line its CHECK lines state an error at (error-checks, or tolerated?), in an error test's input, or in a
    file no RUN line gives llvm-mc (the round trip judges those by nothing: its kept class); inside a block, at such a line, or in
    a block its condition leaves out (an integer literal's `.if 0`, `.ifeq 1`, the `.else` of `.if 1`; llvm-mc lexes it only).
    Anything else (an assembled block's refusal, a condition the judge does not evaluate) fails by name. The items' corpus is
    `asm` (its record a row `:*`, any key's, matched by that reason). **H3's size on the VM** (its corpora as `bin/repr-asm corpus
    lists` gives them, 2042 files: amd64 810, arm64 425 without a64-libgcc, whose gcc tree is not extracted here, riscv64 807):
    319 `asm/unread`, every one with a reason (an error the test states 205, a file no RUN line gives llvm-mc 113, an error
    test's input 1), none in a block left out, none unjustified. The control `asm error records`: five riscv64 texts both ways,
    `.if 1`'s refusal and a bare `:recover` refusal fail by name; `.if 0`'s, the `.else` of `.if 1`'s and an error test's at its
    CHECK line pass.
  - **M1, Scheme:** the matcher compared the class only. The record test/scheme/attach-rejects.edn (new) holds the reader's own
    message and offset of each of the 745 recorded rejections ([ID MESSAGE AT]), AT Chez's wherever Chez rejects the file, the 32
    probes where it is not marked `:chez-at` (recorded differences: the reader places the error at another character of the same
    datum, after Chez's in 29, before it in 3); `scheme-error-records` refuses a row whose AT is not Chez's without the mark. The
    matcher now also requires the message and the offset. Messages are the reader's words per id (Chez's in 167 of 730). The
    control adds: tok-0004's rejection with another message or offset refused, MIT.txt's recorded rejection taken and refused with
    its message changed. The review's injection (msg:MIT.txt, both ways): before status 0, after status 1, `UNRECORDED ERROR
    srfi-1/LICENSES/MIT.txt`.
  - **M2, `:unchecked`:** an error of a corpus whose record is owed (Scheme's chez-mats 39 and ecraven-r7rs 11, the main host's)
    is now named, `UNCHECKED ERROR ID`, counted in the summary ("N unchecked (corpus :unchecked: ...)"), and the run fails
    unless `--owed` (`bin/core-kernel attach corpus CROP SPEC MODE [STEP] --owed`) states that the record is owed. The control
    `unchecked corpora`: chez-mats/bad both ways fails without `--owed` and passes with it, named both times. The corpora both
    ways: status 1 without `--owed` (50 unchecked), 0 with it.
  - **M3, LLVM:** the record keeps ref-opt23.edn's `:ll` and the matcher (`llvm-thrown-match` with the item) requires the read
    module's SHA-256 to be it, else `UNRECORDED ID: the module is not the record's` (after its words: another message is named as
    such). The control adds attrs-p17's id over p17's text after a comment line (opt's words, another line): it fails by name.
    The line is not compared: record-opt would need to keep opt's first error line (its stderr's `FILE:LINE:COL: error:`) beside
    `:first`, the main host's to re-record.
  - **M4, MLIR:** a recorded rejection now also needs its message to hold the text of an `expected-error` directive of its
    section aimed at its line, or the next one (an operation continued on the next line), or the section to have none (its RUN
    line under `not`). Five recorded rejections are not (the reader rejecting for its own reason): Dialect/Arith/invalid.mlir#36,
    Dialect/Vector/invalid.mlir#161, #162 and #234, Dialect/LLVMIR/invalid.mlir#124; they fail by name ("no expected-error
    directive of the section aims these words at its line"), so **MLIR's tier run is red** on them, whole (local, 9343 sections,
    "564 checked, 5 not its", 06:52:39-06:53:26) and in any sample holding them (every 4th both ways holds none: status 0).
  - **L1, item 31:** corrected above (C). (a) Built: `arbace.attach.c/read-local` binds the request's `:max-nest` (an integer
    from 1 to 1,000,000, else refused `{:class :request}`; absent, the default), and torture-items pass 20,000. The control `c
    max-nest`: a declarator nested 50 levels read with `:max-nest 10` panics (by name, both ways), without it reads; `"10"`, 0
    and 1,000,001 refused. **The four limits-*.c files** (main's word, 2026-12-19) are recorded under test/repr/c/
    roundtrip-known.edn's `:eval-limits` class, scoped to an evaluated read: `c-eval-limits`'s rows, their cell citing the class,
    the nesting bound (4,000 against `REPR_C_MAX_NEST=20000`) and `Evaluator/MAX_DEPTH` (10,000); the judge takes the panic only
    when the read was an evaluated repr/c's (`:evaluated`: the in-process read always, no executable embedding a crop's code; the
    server unless it is a compiled crop program), never a compiled server's, which must read the file whole. The control (in `c
    error records`, judge-only, the VM building no compiled C server): the four panics taken as an evaluated read's, refused as a
    compiled host's, and limits-blockid.c's refused. In both ways on a compiled server the in-process side still panics, so the
    four are judged there in mode attached. torture-compile's four both ways on stage 0: before status 1 (each `UNRECORDED
    ERROR`), after status 0.
  - **L2:** Wasm's `:expect` only for an `assert_malformed` or `assert_malformed_custom`. **L5:** `wast-items` checks the
    testsuite's selection against test/core/attach-corpora.edn's new `:wasm` row (293 scripts, 194,483 lines, its digest,
    measured from a fresh extraction of the pinned tarball): a copy with one character changed is refused before any read (before
    it read, status 0).
  - **L4:** MLIR's `{:custom ...}` values are now errors that no row matches (none is live in the tier). Go's `:checker-errors`
    are not: they are goi's type checker's diagnostics on a package the reader read whole (errorcheck tests expect them), not
    the reader's rejection, and no record names them per package (native-check counts parse rejections); a record of them is
    the main host's.
  - **L3, OCaml's bare "Syntax error":** not tightened here. The error form is repr/ocaml's `(ocaml/error KIND MESSAGE)`, the
    shape ocdump's dumps and the round trip compare; the parser's generic error (arbace.repr.ocaml.actions' `syntax-error`, the
    escape of Menhir's error state) carries no location into the form, and read-results.edn records none for a rejection. A
    position needs repr/ocaml's error form changed (a crop path, the reader's change, not the attach layer's) and the oracle's
    dumps of the rejections re-recorded with it (the oracle tier's): owed. Until then 21 of the 50 rows match by id, kind and
    the bare message "Syntax error", which a rejection moving within its file still passes.
  - **Assembly's `:not-input` class** (main's word at the merge of 791 and 792, below): the 113 refusals in files no RUN line
    gives llvm-mc are not justified by any expectation of the corpus; the round trip keeps them as its `:not-input` class.
    `asm-unread-errors` marks them `:record-class :not-input`; they are recorded and do not fail, and the corpus run's summary
    counts them apart from the justified rejections ("N error forms checked against the record (J justified rejections, K the
    round trip's :not-input class: recorded, judged by no expectation, not failing), U not its"), so neither count hides the
    other.
    Every file of the three arches in process (09:07, the merged tree): amd64 118 (49 justified, 69 `:not-input`), arm64 93
    (all justified), riscv64 108 (64 justified, 44 `:not-input`): 206 and 113, as H3 counted, 0 not their record's.
  - **The merge of 791 and 792** (main's word: 815 moved onto the CR10 line's tip, cr10-js-792-1218 at 43710a2c9, by a merge
    commit). Both sides kept: 792's `record-want` (a record's corpus a map, its row `:*` any key's, or a function, Java's and
    JS's) serves `error-unrecorded` and the corpus run's `:expected` path (ACCEPTED NEGATIVE, PASSES NOW, NOT REJECTED); JS's
    entry takes the default `:errors` (`value-errors`, its `{:error (js/error ...)}`); Java's `thrown-records` and
    `exact-records` (PASSES NOW) and `recycle-reads` (`{:java 100}`) as 791 made them, beside 815's map entries (LLVM's
    `:records`/`:match`/`:why`) and decision 42's known limits. On the merged tree (stage 0, 2026-12-19 08:49-09:07 UTC):
    `attach check` 289 judged, 0 failed (791 and 792's rows among them; JS's jsi the checkout's key's, 00ba2dda...); JS every
    97th both ways, 1021 reads, 83 error forms checked, status 0; 792's review's injections, ported onto the merged
    arbace/attach/js.ae, red by name: inj7 (7 `UNRECORDED ERROR`, the 5 fixtures and the 2 resolution negatives) and neg (2
    `ACCEPTED NEGATIVE`, `NOT REJECTED`); Java's jdk26u-java.base every 10th (19 packages) and java-tests every 40th (84
    tests, 9 thrown, each recorded) both ways, status 0; the crops' samples both ways as before the merge (Wasm whole, MLIR
    every 4th, Scheme with `--owed`, Python, LLVM's hw and probes, C's execute every 4th and the four limits, assembly every
    4th, Go every 10th, OCaml's testsuite every 5th, nofib every 4th: status 0; Scheme without `--owed` status 1, its 50
    owed); Haskell's injected crash status 1 by name; fast5 clean.
- **815's second review and its fixes** (the VM's review, 2026-12-19 10:00-10:06 UTC, "ready with fixes": M1, L1-L3; fixed on
  8e986dc9d, stage 0, 10:10-10:25 UTC; logs in the worktree's .tmp/815/):
  - **M1, error forms with no record:** Haskell's (above) and C++'s: `:cpp`'s record has any corpus `:unchecked` (a record's
    corpus `:*`, `record-corpus`), its errors `{:refused CLASS :message M}` (`cpp-value-errors`; the preprocessor's errors and
    the parser's declines a value's `:native` holds are a read's diagnostics, as Go's `:checker-errors`, not errors). And for
    any crop with no `error-records` entry (the JVM's class files, LLVM IR and Java, whose readers throw rather than give an
    error value), a value `{:error ...}`, `{:refused ...}` or `{:custom ...}` is `UNCHECKED ERROR ID: CROP has no error record`
    and fails the run without `--owed`, so no error value passes by equality alone. Controls: the review's probe (hs2.list, the
    bernouilli module with its `[d|` quote under its real id): 8e986dc9d's check.ae status 0, nothing named; now status 1,
    `UNCHECKED ERROR nofib/imaginary/bernouilli/Main.hs`, and status 0 with `--owed`, the line printed; `attach check`'s
    `haskell unchecked errors` row (a module GHC's parser rejects, both ways: without `--owed` false and named, with it true).
  - **L1, assembly's `:not-input` class bounded:** test/asm/attach-not-input.edn bounds each file of the class by its id
    (pad-for-align-debug 69 on amd64; large-instructions.test 21, riscv-vendor-relocations2.test 8, twice.ll 15 on riscv64;
    arm64 none; measured over every file of the three arches' lists), a file not there 0; a run past a file's bound fails by
    name (`NOT-INPUT BOUND ID: N refusals ..., more than its bound B`). Controls: pad-for-align-debug.s with `movq %rax, )`
    prepended, under its id: 8e986dc9d's status 0 (70 counted); now status 1, 70 against 69; the copy alone 69, status 0; the
    review's asm.list (pad.s, pad-bad.s under ids of their own): both named, bound 0.
  - **L2 and L3:** the owed reader findings and the wording, above (§17.11's Haskell); `attach check`'s `haskell known
    limits` row adds an `:evaluated-only` limit read as a compiled server's (fails by name) and a `:reader-bug` row (named
    on its LIMIT line). The review's other probes (hs.list, hs3.list, hs4.list) stay red by name.

- **825: OCaml's hash-bang and MLIR's five** (the VM, 2026-12-19 11:12- UTC, cr10-red-825-1219 from f5007eb46; stage 0, logs in
  the worktree's .tmp/825/):
  - **OCaml's `#!` scripts (after-tag 32).** The reader now reads a toplevel script as toploop.ml's `use_lexbuf` does: lexer.mll's
    `skip_hash_bang` (parsing/lexer.mll:905-910 of the pinned 5.5.0: the three lines `#!...`, `...`, `!#` when they match, else
    the one line `#!...\n`, else nothing), then `Parse.use_file`. `arbace.repr.ocaml.lex`'s `hash-bang-length` and
    `blank-hash-bang` port it (prep.ae's own-read script read now calls them, the same bytes); `arbace.attach.ocaml/read-local`
    applies it to a `:toplevel` read only (`Parse.implementation`, `Parse.interface` and `ocdump --use-file` have no skip), holds
    the lines in the file form's map, `:hash-bang TEXT`, and in mode `:full` in the layout's first gap from the file's bytes
    (`native/layout-text`'s `:hash-bang N`); the printer of mode `:lines` writes them first (doc/ocaml/SPEC.md §9, S35, a
    decision ruled as built, the user, 2026-12-19). The five files (astring's, cmdliner's pkg.ml and build.ml, fmt's, uutf's) read now:
    the ten opam corpora both ways, 540 files, 529 forms and 11 error forms, every one the same both ways, "11 error forms checked
    against the record, 0 not its", status 0 (11:16:11-11:19:43); before (the branch's base as an overlay), local, 16 error forms,
    "5 not its", status 1 (11:16:11-11:17:03). The testsuite both ways: 1862, 37 error forms, 0 not its, status 0
    (11:24:34-11:29:30); the stdlib, the compiler's sources and backend, whiml and the samples both ways: 760, 2 error forms,
    0 not its, status 0 (11:30:03-11:40:01): the 16 corpora's 3162 files, 50 error forms, each its record's. test/ocaml/read-results.edn does not move: the round trip reads the five as implementations
    (natively and by ocdump, neither skipping) and passes them by their own verdict, the toplevel's script read, whose skip is
    the same. Fixtures test/ocaml/scripts/hashbang.ml (one line, mode `:full`) and hashbang3.ml (three lines, mode `:lines`)
    among `attach check`'s OCaml samples; the control `ocaml hash-bang`: each held both ways, its print beginning with the lines
    (`:full`'s the file's bytes, the print judge's), and its read with the skip removed (`hash-bang-length` 0) the parser's
    error form. With the base's arbace/attach/ocaml.ae as an overlay the row fails (both read as `(ocaml/error :syntax "Syntax
    error")`, nothing held).
  - **MLIR's five (815's review M4).** Not the reader's own rejections: each section is ill-formed past the construct its test
    targets (Arith/invalid#36's function is never closed before the next `// -----`; Vector/invalid#161 and #162 write `into
    vector<1xi32>` after maskedstore's last type; #234 uses `%b : i32` where from_elements resolves `f32`; LLVMIR/invalid#124
    defines `llvm.metadata`, an op LLVM 23.1.5 does not have), and the read level rejects it there, as mlir-opt's parser would
    with its parse-time checks off. mlir-opt stops earlier, at a parse-time ODS check of the generated parser
    (OpFormatGen.cpp:1631-1643, verifyInherentAttrs on the attr-dict: maskedstore's `alignment`, cmpxchg's `access_groups`;
    :1700-1727, genParserTypeResolution: cmpi's `'lhs' must be ...`, from_elements' `'dest' must be ...`), which is what the
    directive names. The read level (bin/repr-mlir roundtrip, ML3) makes none of those checks: they are track K's
    (arbace.mlir.verify-ods), made through the reader's `g/op-parsed-hook` by the diag level, where all five pass
    (test/mlir/diag-results.edn), and by the oracle judges, where mlir-opt and ours reject each at the same line and column
    (test/mlir/oracle-results.edn). So the reader is not changed, nor its record: the judge now also takes a recorded rejection
    after such a failure. `mlir-value-errors` gives a rejection that no directive aims at its line, in a section that has
    directives, `:parse-time`: the section read again with K's checks through the hook (arbace.mlir.oracle-canonical's
    `with-parse-time`, DECISION 633-M10: a reader error after one of their failures is that failure, at its place);
    `mlir-error-match` takes the record's rejection when a directive aims that failure at its line. Decision (ruled (a), the
    user, 2026-12-19): (a) this, the judge following MLIR's parse order with the existing hook; (b) the read level making K's
    checks and stopping at the first failure: read-results.edn re-recorded, and the read and print cells would lose the
    sections whose IR fails a parse-time check but reads (their round trips), which 633-M10 kept; (c) the five as a recorded
    class of exceptions, by id: a list where a check can decide. Fixtures test/mlir/attach-parse-time.edn (the five sections at
    the tier's offsets, each with its expected `:parse-time`), read in `mlir error records`' run under their tier ids, not named;
    the row also checks that each one's `:parse-time` is the fixture's and that the matcher refuses the rejection without it,
    with its message changed or two lines off. With the judge before 825 (the `:parse-time` clause removed, an overlay) the row
    fails, the five named `UNRECORDED ERROR`. MLIR's tier whole, local: 9343 sections, 564 error forms checked, "0 not its",
    status 0 (11:24:26-11:25:14; 815's run: "5 not its", status 1).
    Both ways: 9343 the same, 564 error forms checked, 0 not its, status 0 (11:41:42-11:46:30).
  - **825's review and its fixes** (the VM's review, "ready with fixes", no H: M1, L1-L3; fixed on 38236fef7, stage 0, 12:12- UTC):
    - **M1, the `ocaml hash-bang` row proved the skip there, not right:** its expected text came from `hash-bang-length`, the
      function under test, and no sample read a `#!` file without `:toplevel`. Now each fixture's lines are a literal
      (`ocaml-hash-bangs`, one character a byte), which the file must begin with; the row requires, for each script read with
      `:toplevel`, the held `:hash-bang` those bytes both ways, its forms (`:hash-bang` and `:layout` apart) both ways those of
      the same text with the lines made empty lines (a copy under .tmp/attach-check/ocaml-hb/, which has nothing to skip), its
      `:lines` print beginning with the bytes, and the read with the skip removed an error form; and hashbang.ml and
      hashbang3.ml read as implementations (two new samples, no `:toplevel`; hashbang3.ml's text after its lines a valid
      implementation) the parser's error form both ways. Under the review's mutations (its overlays ov/ma-md) the row fails
      under each: ma (print-file without the lines: the print), mb (the skip on every read kind: hashbang3.ml read as an
      implementation), mc (blanking stops after the first line: held, forms), md (one byte too many blanked: the forms; before,
      mb and md passed).
    - **L3:** the held text is compared as bytes (print.ae's `text-bytes`, a byte that is not UTF-8 a byte mark), and
      hashbang3.ml's second line carries a Latin-1 byte (0xE9): held, printed and its forms as above, both ways.
    - **L1, MLIR:** a parse-time failure is taken only at its directive's own line (no ±1 slack, which is for a rejection of an
      operation continued on the next line): mlir-opt -verify-diagnostics takes a diagnostic only at the line its directive
      names. The row's negatives add the failure one line off either way; with the slack (an overlay) each of the five's checks
      is false. What follows a parse-time failure in the section is not judged: the read level's later rejection is the
      record's, whatever it is, and MLIR never reaches it (the review's junk-after probes, by design).
    - **L2:** doc/ocaml/SPEC.md §9 says that `bin/repr-ocaml read` and `print` have no toplevel mode: a `#!` script is held only
      through attach's `:toplevel`.
    Runs (stage 0): `attach check` 292 judged (the two new samples), 0 failed (12:16:01-12:20:17); OCaml's ocaml-read-essential
    commands rc 0 (own-read --check, 0 rows changed); MLIR's tier whole, local, 564 error forms, 0 not its, status 0
    (12:17:55-12:18:43); the row under ma, mb, mc and md each FAIL, at the fixes' tip ok; mlir error records ok, with the slack
    false for each of the five. Nothing re-recorded.

#### Decisions 791 adds (CR10-J1 onwards)

**DECISION CR10-J1: which read of Java is attached.**
- (a) **repr/java's read without javac on stage 0** (`convert-units-nojavac`, the platform the java.base pack alone): a unit
  that needs javac throws by reason, as the shipped program's read gives it.
- (b) The javac-attributed read (`bin/repr-java read`, javac's trees) on javac's tool executable: a build (bin/javac-vendor),
  not this host's; the main host's, owed.
- (c) (a) with the platform's 68 modules (REPR_JAVA_PLATFORM): javac's tool makes that platform, so a build too.
- *Recommended: (a), the main session's call, carried.* Built. Where both exist, their forms are equal on every file compared
  (the 23 samples, 864 test files); a file only javac reads throws here by reason.

**DECISION CR10-J2: the unit of a Java read.**
- (a) **A source set: `:root` (javac's source path) and the files read**, a package whole (jdk26u's, one a read, as read-jdk's
  `--patch-module`) or a test's files: repr/java names per package over the units read, so a file's forms depend on its
  package's files read with it.
- (b) One file a request: its names would depend on what else was read before, not on the request.
- *Recommended: (a).* Built.

**DECISION CR10-J3: the value.**
- (a) **The files `bin/repr-java read --no-javac` writes, read back, each a `java/file` form** with the literal tokens the forms
  do not keep (`:radix`) and the Java file (`:origin`); `:print` rebuilds the units and prints them, maps sorted.
- (b) The units in memory (the converter's maps, its trees): not forms, and not what the reader writes.
- (c) The text written: no forms to judge.
- *Recommended: (a).* Built.

**DECISION CR10-J4: the identity of Java's corpora.** (a) **A row of test/core/attach-corpora.edn each** (count, newlines,
digest), jdk26u's tree at jdk/javac/platform.sha256's commit, its store's stamp naming it, checked before any read, as Rust's
(CR10-R4); (b) the commit alone: the files read are the tree's, which the commit names only through the stamp. *Recommended:
(a).* Built for both corpora.

**DECISION CR10-J5: the dialect.** (a) **test/core/dialects.edn's "java-forms" v1** (the Java forms, doc/classes/SPEC.md),
already there: the value's forms are exactly those; (b) a new entry for the `java/file` wrapper: it is the attach layer's
envelope, as other crops' file forms are theirs. *Recommended: (a).* No entry added.

**DECISION CR10-J6: tests that name a module the pack lacks.**
- (a) **Each recorded with its class and evidence** (test/java/attach-pack-only.edn: `:pack` with the modules and packages
  named; `:reason` with check-nread's recorded reason), its message checked by id, the bound the count; the record retired
  when the platform's other modules are read.
- (b) A rule judged at run time (a test naming another module's package passes whatever it throws): a message would go
  unchecked.
- (c) Such tests left out of the corpus: the corpus would no longer be check-nread's.
- *Recommended: (a).* Built (274 rows).

**DECISION CR10-J7: repr/java's memory over many reads.**
- (a) **Measured and named, the whole runs here in parts, the fix repr/java's** (owed): a change to the reader's tools is not
  this task's, and clearing its known caches did not help.
- (b) The server re-attached every N reads: the client's machinery for one reader's defect.
- *Recommended: (a).* Since review 791's M3, (a) and (b) for the attached side: `corpus` restarts a server between reads
  (generic, Java's default every 100 reads); the in-process side stays in parts.

**DECISION CR10-J8: Java's key and program.** (a) **crop-sources: repr/java whole (its javac half too, which the read loads
when it can), attach/java.ae and the pack**; `attach_copy` copies the pack into src/ (`attach_resources`), the program
embedding it as the stage-0 read finds it; (b) the pack left to the program's environment: a compiled program has none
(CR10-A30). *Recommended: (a).* Built; the build that proves it is owed. *Corrected by review 791's H1:* (a) said the
build compiles repr/java from the checkout; it does not, so `attach_copy` carries repr/java's loaded files too.

**DECISION CR10-J9: the platform of a Java read** (review 791's M1).
- (a) **The pack alone, pinned:** REPR_JAVA_PLATFORM or REPR_JAVA_PACK in the reader's environment refuses its reads and the
  server's start; the thrown record names the pack (SHA-256, modules) and is refused against another.
- (b) The platform a request key and part of the key: a second platform's reads are the main host's (javac's tool makes it),
  and the record would need one per platform.
- (c) The environment followed, as `bin/repr-java` follows it: the forms change with a variable no key names.
- *Recommended: (a).* Built.

#### Decisions 792 adds (CR10-JS1 onwards)

**DECISION CR10-JS1: which read of JavaScript is attached.**
- (a) **bin/repr-js read's: jsi's dump, read and written by arbace.repr.js, the `.ae` text read back**: the crop's own read,
  unchanged.
- (b) jsi's front end evaluated on stage 0 (goi over go/arbace/js's forms): no build, but an interpreter of a large front end
  at the evaluator's rates, and not the reader the crop runs.
- (c) jsi's front end compiled into a base: a base build, and repr/js is out of every base (arbace.j2g.embed/excluded).
- *Recommended: (a).* Built.

**DECISION CR10-JS2: where the server finds jsi.**
- (a) **The checkout's `.tmp/repr-js/jsi/jsi` at the checkout's jsi_key, or a compiled program's own as a resource with its
  SHA-256 and key, refused otherwise; `attach check` and `attach corpus js` build it first** (the crop's light build, kept by
  key).
- (b) Whatever `bin/repr-js build` left, or JSI_EXE: a stale jsi would read the forms of other sources than the key's.
- (c) jsi beside the program in the store (`.tmp/attach-exe/KEY24/jsi`): `attach build` would carry a second file, and the
  src/-only stand-in could not find it.
- *Recommended: (a).* Built; the program's half (the resource extracted at its start) proved by the stand-in on stage 0,
  its build the main host's.

**DECISION CR10-JS3: the unit and the value of a JavaScript read.** (a) **One file, `{:root :path :goal :full}`, its value
`{:forms [PROGRAM]}` or `{:error (js/error ...)}`, the program the `.ae` text bin/repr-js read writes, read back; `:print` the
layer's text when the program has one, else mode `:lines`'**; (b) several files a request: jsi reads one file at a time, and a
program's forms do not depend on another file. *Recommended: (a).* Built.

**DECISION CR10-JS4: the environment.** (a) **JSI_EXE refused, by name, at each read and at the server's start; jsi run with
an empty environment**; (b) JSI_EXE followed as bin/repr-js follows it: another executable, which no key names. *Recommended:
(a).* Built.

**DECISION CR10-JS5: a reader's failure.** (a) **Thrown, `{:class :reader :crash true}`, "attach js: the reader failed: ..."
(jsi's exit and first stderr line, a dump that does not read or is no program, the deadline)**, apart from a rejection, which is
jsi's own error form, a value; (b) every failure an error form: a crash would pass as a rejection where a record allows one.
*Recommended: (a).* Built; `js reader failures` and its mutated control.

**DECISION CR10-JS6: the dialect.** (a) **test/core/dialects.edn's new "js-forms" v1** (JavaScript's forms, TypeScript's among
them, the `js/` symbols); (b) none: the forms would cross the pipe under no declared dialect. *Recommended: (a).* Added
(appended, nothing else changed).

**DECISION CR10-JS7: test262, its selection and its records** (as review 792 corrected it, H1, M1, L3).
- (a) **test262 at its pin, its identity a row of test/core/attach-corpora.edn; each test in its flags' goals as the crop's
  lister reads them, the out-of-scope tests classed apart as the crop's check classes them, and the fixtures every test
  reaching them (by the specifiers' paths) is out of scope classed apart by attach's own rule; a fixture read as a module.
  A test's rejection justified by its own negative in phase parse alone (a resolution negative fails at link, after the
  parse; a runtime one later); a fixture's by an explicit row of test/js/attach-fixture-rejects.edn (jsi's message, the
  importer, the import, why its text cannot parse), no importer inferred. Both required: a parse negative read to forms
  fails (ACCEPTED NEGATIVE), a recorded fixture read to forms fails (PASSES NOW). Any other error form a reader finding, by
  name.**
- (b) As 4de7646f6 built it: a test's parse or resolution negative, a fixture's importer's (by its base name, two
  directories) or a caught SyntaxError of `import()` in an importer's text: seven wrong rejections passed (review 792's
  probe), and a parse negative read to forms passed silently.
- (c) A record of jsi's messages, by id, from a run: 8000 and more rows the reader wrote itself, no expectation of the corpus's.
- (d) Every file in both goals, a rejection in one justified by a read in the other: the reader justifying the reader.
- *Recommended: (a).* Built. The other corpora of the crop (QuickJS, Bun, TypeScript's cases) not attached (above).

**DECISION CR10-JS8: restarting the JS server.** (a) **Never by default (`recycle-reads` names Java alone): the server's memory
measured, flat (1208 MiB over 19849 reads, 1229 MiB restarted every 1000)**; (b) every 100 reads, as Java: a start-up for
nothing. *Recommended: (a).* Built.


### 17.12 The attach layer out of the executables (queue 807)

Review 787's M1: `arbace/attach/haskell.ae` was embedded (none of `arbace/j2g/embed.ae`'s `excluded`), and its namespace
requires repr/haskell, a crop path that `bin/lib/version.bash`'s `arbace_crop_paths` keeps out of every key. The base build's
`host_compile` (`bin/lib/program.bash`) requires every embedded namespace and c2j compiles every unit loaded, so the next base
build would have compiled repr/haskell into `aot/` while every key left it out: an executable holding a stale reader while
its key says it is current (CLAUDE.md, the crops' contract: a crop's "paths out of every key when no executable embeds them").

**The measurement** (no base build: the build's own list, `embedded_nss`, which `host_compile` now calls, each namespace
required in its order on stage 0 as `host_compile` requires it, `ARBACE_PATH_FIRST`, no compiled loader, no image; the files
of the namespaces loaded matched against `arbace_crop_paths`; 2026-12-18, d6eabdea5's tree): 239 embedded namespaces, 372
loaded with them, 145 of them crop paths, every one through the attach layer. Each attach namespace alone, in a fresh
process (files of `arbace_crop_paths` it loads; KiB of their sources):

| Namespace | Crop-path namespaces | KiB | Patterns |
|---|---|---|---|
| `arbace.attach` | 2 | 116 | `arbace/kernel.ae`, `arbace/kernel/*` (the kernel and CR6's encoding) |
| `arbace.attach.server`, `arbace.attach.check` | 2 each | 116 | the same, through `arbace.attach` |
| `arbace.attach.c`, `.cpp`, `.llvm`, `.python`, `.scheme` | 0 | 0 | their readers are embedded (repr/c since C9; repr/cpp, repr/llvm, repr/python, repr/scheme since W2) |
| `arbace.attach.asm` | 10 | 127 | `arbace/repr/asm.ae`, `arbace/repr/asm/*` (9) |
| `arbace.attach.wasm` | 7 | 246 | `arbace/repr/wasm/*` (6), `arbace/wasm/*` (1, the validator) |
| `arbace.attach.jvm` | 5 | 99 | `arbace/repr/jvm.ae`, `arbace/repr/jvm/*` (4) |
| `arbace.attach.mlir` | 101 | 2133 | `arbace/repr/mlir.ae`, `arbace/repr/mlir/*` (98), `arbace/mlir/*` (2) |
| `arbace.attach.haskell` | 20 | 914 | `arbace/repr/haskell.ae`, `arbace/repr/haskell/*` (19) |

So the finding was wider than Haskell and older than 740: MLIR's reader (the pilot, §17.8) and the kernel (`arbace.attach`
requires `arbace.kernel` and `arbace.kernel.enc`, and the embedded `arbace.c.repl` required `arbace.attach`) were already in
the embedded set's load closure; 740 added the assembly's, Wasm's and the JVM's readers, 787 Haskell's.

**DECISION CR10-A28: the attach layer and the crops' readers it loads, embedded or not.**
- (a) **Not embedded, loaded when used**: `arbace/attach.ae` and `arbace/attach/` (the client, the server, the check, the ten
  adapters) join `embed.ae`'s `excluded` and `arbace_crop_paths` (and the audit's `crop-rules`, which
  test/gate/gate-key-crops-test.bash checks alike), as the kernel they load is; `arbace.c.repl` resolves `arbace.attach/read`
  when a header is read (`requiring-resolve`), not at load, so C's REPL and the run level's `-m arbace.c.repl run-nodes` load
  no attach layer. The server and the in-process reads already resolve a crop's adapter by name (`crop-verbs`,
  `local-readers`). The server as a compiled program is its own program keyed by its own sources (§17.9): its `src/` holds a
  copy of every file of `arbace_crop_paths` the server loads (`attach_copy`: `attach_loads` over `arbace.main`,
  `arbace.attach`, `arbace.attach.server` and the crop's adapter), each under one of the crop's `crop-sources`, or the
  program is refused; `crop-sources` gains `server-sources`, the kernel and CR6's encoding with the client, the server and the
  maker, so an edit to the encoding moves every crop's key (at d6eabdea5 it moved none).
- (b) Embedded, the crops' paths leaving `arbace_crop_paths`: the attach layer, the kernel and MLIR's, assembly's, Wasm's, the
  JVM's and Haskell's readers (145 namespaces, about 3.6 MiB of sources) compiled into every executable and hashed by every key,
  so an edit to any of them rebuilds the executables and reruns the steps on them; the crops' readers would ship ahead of their
  re-seed windows.
- *Recommended: (a).* Carried; for the user.
- *Ruled (the user, 2026-12-18): (a).*

**The control** (`bin/core-kernel attach embedded`, `attach_embedded` in bin/lib/attach/program.bash; the full tier's step
core-attach-embedded): the embedded namespaces loaded as `host_compile` loads them, status 1 when a file of
`arbace_crop_paths` is among those they load (or one does not load). At d6eabdea5's tree (17:39:59-17:41:50 UTC, the new check
over the old sources): FAIL, 145 namespaces, the table's. At this commit's (17:41:54-17:43:19 UTC): PASS, 226 embedded
namespaces (the 13 of the attach layer out), 214 loaded with them, none a crop path; peak RSS 3.3 GiB. Its negative control:
the tree with `arbace.c.repl` requiring `arbace.attach` again fails, `arbace.attach`, `arbace.kernel` and
`arbace.kernel.enc` loaded by the embedded `arbace.c`. Every crop's program directory (`attach program CROP DIR`) made at
this commit: 5 files copied for C, C++, LLVM, Python and Scheme (the attach layer's three and the kernel's two), 15 for the
assembly, 12 for Wasm, 10 for the JVM, 106 for MLIR, 25 for Haskell; Haskell's and Wasm's attached evaluated on stage 0 from
their directories (their copies first on `ARBACE_PATH`), a read the same as in process. A namespace an adapter resolves only
when a read needs it (`requiring-resolve`: Haskell's errors, MLIR's verifier, ...) is not copied: the compiled program loads
it from the checkout, evaluated, and the crop's sources, the key, hold it.

**The main host's runs** (each from the checkout; none on the VM, the base build and the programs' builds heavy):

```
bin/heavy-lock bin/arbace-go --build          # the base: the shipped build's aot/ without the attach layer
grep -c '"arbace/\(attach\|kernel\|mlir\|wasm\|repr/\(haskell\|mlir\|asm\|wasm\|jvm\)\)[^"]*__init"' target/arbace-go/aot/packages.edn   # 0
bin/core-kernel attach embedded               # PASS
for c in c mlir scheme asm wasm llvm jvm cpp python haskell; do
  bin/core-kernel attach key $c; bin/heavy-lock bin/core-kernel attach build $c; done   # new keys: every crop's moves
```

The keys before (d6eabdea5) and after are in queue 807's report; every crop's key moves (`server-sources`), so every stored
program of `.tmp/attach-exe` is rebuilt at its new key, and the base's aot key and gate_key move once (the attach layer
leaves them).

## 18. The managed dialect (CR7)

CR7 of doc/core/PLAN.md §5, after D4 (the user, 2026-12-17: CRS7 (b), CRS12 (a) split; ANSWERS "The core's D4"). The managed
world of CRS3 (b): objects on Go's collected heap, reached by references, never by addresses. Its definitions are
`test/core/managed.edn` in §7's shape, each with its `:control` mark (§19.2); the dialects `obj`, `place` (its managed cells,
beside the flat dialect's frame slots), `unit` (a unit's late-bound globals) and `core` (calls, constants, a closure's return).
Scheme is the first crop lowered into it (§19.6).

### 18.1 Values and types

- **One representation type a world.** A managed value is `(dialect-type "obj" "any" {})`, written through the alias `any`
  (`(type-alias-def "any" (dialect-type "obj" "any" {}))` at the unit's top; block arguments `[%x (type-alias "any")]`): a
  reference to a heap object or an immediate (a fixnum, a character, a boolean, the empty list), the crop's tag deciding which
  (CRS8 (b): the representation is checked, the source type is the crop's attribute). A statically typed crop (CR9's Java) adds
  `(dialect-type "obj" "ref" {:class C})` and Go's scalar types beside it; nothing here depends on `any` being the only one.
- **Constants** are `core.const` with the crop's datum as its printed text (`:datum "#\\a"`, `:datum "1.5"`): a character or a
  double is not kernel data (§1), and the crop's printer is its datum's canonical text. A crop with a constants table (si's
  dumper numbers each unit's constants) keeps the index too (`:k N`), checked against the table.
- **The unspecified value** is `core.undef` (candidate `core/undef`): one defined value the crop gives (Scheme's void).

### 18.2 The two families, in the managed world

D1's rule holds unchanged: value operations are pure, place operations declare their effects. The managed world's one resource
is `:heap`, Go's collected heap, and its effects are on the operand that names the object (`[:operand 0]`) or the result that
is the new one (`[:result 0]`):

| family | operations |
|---|---|
| place: allocation, `[[:alloc :heap [:result 0]]]` | `obj.new` (an object of `:class` with its fields as operands; `:mutable [I ...]` the fields a later `obj.set` may write), `obj.array-new` (a managed array: a length and a fill, or its elements), `obj.closure` (a closure, §18.3), `place.cell` (a cell, §18.4) |
| place: read | `obj.get` (a mutable field by `:field I`), `obj.array-get`, `place.cell-get` (`:checked`: an unassigned cell traps, letrec's rule) |
| place: write | `obj.set`, `obj.array-set`, `place.cell-set` |
| value | `obj.field` (an immutable field: D1's "values immutable"), `obj.array-len`, `obj.is` (a type test by `:class`), `obj.eq` (identity), `core.const`, `core.fn-ref` (a primitive or a function as a value), `core.undef` |
| place, unknown | `core.call-indirect` (a call of a value: a closure, a primitive, a continuation; `:tail true` in tail position), `unit.global-get`, `unit.global-set` (a unit's late-bound global by `:name`, a REPL's redefinition visible: candidate `unit/var`) |

- **An allocation is a place operation** (CR7-M1): two allocations are never merged (identity is observable through `obj.eq`),
  and an allocation a proof shows unobserved is erased (escape analysis, scalar replacement), as §7's places allow.
- **A field's mutability is the definition's choice of operation**: `obj.field` reads a field no `obj.set` may write, and is a
  value operation a pass may move, merge and hoist; `obj.get` a mutable one. The `:mutable` attribute of `obj.new` says which.
- **Garbage collection is not an operation.** The heap's objects live while reachable (Go's collector); `obj/weak` and
  `obj/finalize` (candidates) wait for a crop that needs them (CR9's Java, CR11's OCaml). A boundary's handles are CR8's (§20).

### 18.3 Closures

```
(op [%c] obj.closure [] :regions [
  (region
    (block nil [[%x (type-alias "any")]] :id 7
      (op [%1] core.call-indirect [%f %x] :attrs {:tail true} :id 8)
      (op [] core.return [%1] :id 9)
    )
  )
] :attrs {:clauses [[1 false]]} :id 6)
```

- `obj.closure` makes a function value. Each region is a clause (`case-lambda`'s; one for a plain function), its entry block's
  arguments the clause's parameters, `:clauses [[REQUIRED REST?] ...]` the arity of each, chosen at the call by the arguments'
  count (candidate `core/params`); a rest parameter is the last argument.
- **Captures are implicit** (CR7-M2): a closure's regions use the values and cells of the regions around it, as MLIR's regions
  that are not `IsolatedFromAbove`; what a closure captures is what its regions use from outside, computed, never written.
  Closure conversion (explicit captures, a flat environment) is a lowering's choice per target, not the dialect's.
- A clause's region ends with `core.return` of its value. A call in tail position carries `:tail true` (candidate
  `core/tail-call`): it must not grow the stack (R6RS 5.11).
- `obj.closure`'s regions run nothing where the closure stands: its own effect is the allocation, its regions' effects are the
  calls'. It is not `:recursive` (§7).

### 18.4 Variables: values, and cells when assigned

- **A variable never assigned is a value**: a block argument, or the result that computes it, used directly (SSA).
- **An assigned variable is a cell** (CR7-M3, assignment conversion): `place.cell` makes it from its initial value (a
  parameter's, written once at the clause's entry), `place.cell-get` reads it, `place.cell-set` writes it. A closure that uses
  it captures the cell, so every closure and every re-entered continuation sees one variable (Scheme's semantics).
- **A recursive binding** (`letrec`, `letrec*`) is a region of cells: `scf.scope` with `:letrec N`, its first N operations
  `place.cell` with `:unassigned true`, then each init computed and written in order, then the body; a read before the write
  is `place.cell-get` with `:checked K` (the variable's name, constant K): it traps, as R6RS 11.4.6 requires of the
  implementation.

## 19. The control dialect (CR7)

D4's CRS7 (b): **delimited control is the core's one control primitive**. Exceptions, generators, coroutines, async, effects,
`call/cc`, `dynamic-wind` and setjmp are its uses, not further primitives. Its definitions are `test/core/control.edn`; its
operations are the dialect `dc` (the flat dialect's `dc.capture` and `dc.prompt`, setjmp's, are its first two, §10.3) and the
laziness dialect `lazy` (§19.5).

### 19.1 The operations

| operation | operands, regions | meaning |
|---|---|---|
| `dc.prompt` | one region; `:tag T` | runs its region delimited by a prompt tagged T (a string; a crop's own, `"scheme"`); its value is its region's, or the value an abort to it carries |
| `dc.capture` | one region, its block's one argument `%k`; `:tag T`, `:shots :one` or `:multi` | the continuation from here to the nearest prompt tagged T, as the value `%k`, its frames **left in place**; the region runs with it, and its value is the capture's (CR7-C2) |
| `dc.resume` | `%k`, the value sent | the frames of `%k` reinstated on top of the current stack, the value sent as the capture's value there; returns when those frames return to their prompt (composable, CR7-C3). A `:one` continuation resumed twice traps |
| `dc.abort` | one region; `:tag T` | the frames up to the nearest prompt tagged T discarded (their winds' after regions run, innermost first); the region then runs at the prompt, and its value is the prompt's |
| `dc.wind` | three regions: before, body, after | before runs, then the body with a wind frame pushed, then after; leaving the body by an abort runs after, entering it again by a resume runs before (CR7-C4: `dynamic-wind`, `finally`, Go's `defer` with `:reenter false`) |
| `lazy.thunk`, `lazy.force` | §19.5 | |

Every other control is these (candidates.edn's `dc/` set, INVENTORY §5):

| use | as `dc` |
|---|---|
| an exception (`dc/try`, `dc/throw`) | a prompt per handler; throw an abort to it carrying the exception, the handler's match the abort's region |
| a handler that does not unwind (Scheme's `with-exception-handler`, `dc/perform`) | a capture (`:one`) to the handler's prompt, the handler called in the raiser's context with `%k`; `raise-continuable`'s return a resume |
| a generator, async (`dc/suspend`) | a prompt around the body; a yield a capture `:one` whose region aborts to the prompt carrying `%k` and the value; next a resume |
| `call/cc` | a capture `:multi` to the program's prompt (§19.6); applying the continuation an abort to that prompt whose region resumes `%k` |
| setjmp, longjmp (`dc.capture`, `dc.prompt` of §10.3) | the body that calls setjmp a prompt, setjmp a capture whose continuation longjmp aborts to and resumes, as long as the frame lives |
| `dc/finally`, `defer` | `dc.wind` with an empty before |
| flat unwinding (`dc/unwind-check`) | an abort to the landing pad's prompt, compiled as the pending flag (C++'s and Rust's, §14.3) |

### 19.2 The control mark (`:control`)

Every operation's definition carries `:control`, a set of the ways control may leave or arrive other than by falling through
to the next operation (D4: "terminator / may unwind / may suspend / may capture"):

| mark | meaning | examples |
|---|---|---|
| `:terminator` | it ends its block: no fall-through | `core.return`, `cf.br`, `scf.yield`, `core.trap`, `dc.abort`, `scf.break` |
| `:unwind` | control may leave it to an enclosing handler or prompt (a throw, an abort, a trap, a fault) and never come back | a call, `num.int`'s division (SIGFPE), `flat.load`'s fault |
| `:suspend` | control may leave it and come back **at most once** (a one-shot capture beneath it: a yield, an await, a handler) | a call, `dc.capture :shots :one` |
| `:capture` | control may come back **more than once** (a multi-shot capture beneath it) | a call, `dc.capture :shots :multi`, setjmp's |
| `:join` | control may arrive here from elsewhere (CR7-C1: not one of the ruled four) | `cf.label`, `scf.case`, `dc.prompt` (an abort's arrival), setjmp's capture |

`#{}` is no control: the operation runs and falls through. **A definition without `:control`** is an unknown control point,
every mark at once, as a definition without effects is a place with `:effects :unknown` (§7). An operation that is
`:recursive` (§7) has its regions' marks too, except those its own regions delimit (a `dc.prompt`'s region's aborts to its tag).

The marks are filled in for every existing definition (test/core/flat.edn, test/core/cstruct.edn): the definitions and the
speculatable values `#{}`; a value that may trap (`num.int`, `num.arith`, `flat.ptr-diff`) `#{:unwind}`; a memory access that
may fault `#{:unwind}`; frame slots `#{}`; a call, an inline asm, a builtin and a form without a raising
`#{:unwind :suspend :capture}`; a return, a jump, a yield, a break `#{:terminator}`; a trap `#{:terminator :unwind}`; a label
`#{:join}`.

**The rule for passes.** An operation is a **control point** when its mark (with its regions', when recursive) is not empty.
An operation may move across a control point only when it is a value operation whose mark is `#{}`. So a place operation
never moves across a capture (a multi-shot re-entry would run it again or not at all), nor a trapping division across a call
that may unwind (the trap would happen where it did not). Two control points keep their order. Memory effects and control are
separate (MLIR keeps its terminator and memory-effect traits apart): a value operation with `#{:unwind}` still has no effect.
The checker (`arbace.kernel.control`, `bin/core-kernel control`) judges a pass's two versions of a unit (§6's succession):
every operation live in both, in the same block in both, keeps its order against every control point unless it may move.

### 19.3 One shot and multi-shot

- **`:shots` is an attribute of `dc.capture`** (D4), required. A `:one` continuation is **linear**: its `%k` is used exactly
  once, as `dc.resume`'s first operand, in the capture's own region, not under an `obj.closure`, a `lazy.thunk` or a loop
  (any of which could run the use twice or let it escape). The checker refuses any other use ("its continuation escapes");
  a `:one` continuation that escapes anyway at run time (through a crop's primitive) traps on its second resume (CR7-C5).
- **Compiled, one-shot** (and the evaluator's, §19.8, CR7-E3) runs on Go's coroutines through the public `iter.Pull`, as jsi's generators do
  (go/arbace/js/rt/coro.ae): the prompt's region is the pulled sequence's body on its own coroutine, a capture-then-abort
  (a suspend) its `yield`, a resume its `next`, the coroutine released by `stop` (its stack unwound by a recovered panic)
  when its continuation is collected (`runtime.AddCleanup`) or the run ends. No runtime patch (the survey's CRS7 (b) asked
  for one; jsi showed none is needed). Its costs, measured on the evaluator's route (queues 704 and 711, §19.8 "The one-shot
  route measured"; arm64, GOMAXPROCS 2): a suspended continuation holds a Go coroutine, **10.0 KB with nothing between its
  prompt and its capture** (1.9 KB of heap, an 8 KB stack of the evaluator's own Go frames) and **~1.4 KB more a core frame
  between them** (37.8 KB at 20), 1.45x an oi fiber; a suspend-and-resume round trip costs **0.54-0.59 µs with one live
  fiber and 1.2 µs among 100,000** (iter.Pull's own switch 26 ns, a goroutine hand-off's 103 ns: the rest is the
  evaluator's prompt, capture, abort and resume), 2.1x faster than oi's effects up to 1,000 live fibers, 1.3x at 100,000,
  and no CPU beside the wall time; a handler entered and left (a prompt whose region captures nothing) **0.39 µs**, its
  coroutine taken from a pool (1.6 µs before queue 711, two thirds of it a new coroutine's stack growing). The bounds CR11's
  OCaml slice carries (704-1): a round trip ≤ 0.6 µs at few fibers and ≤ 1.3 µs at 100k, about 100k shallow live fibers a
  GiB. amd64's figures are owed by the main host (§19.8).
- **Compiled, multi-shot** runs as `arbace.scheme.aot` runs `call/cc` today: a non-tail call's continuation a function of the
  values live after it, pushed as a heap frame before the call (si's `PushGo`), so a capture copies a list of heap frames and
  a resume reinstates them, as often as asked. The evaluator's is si's heap frames. Only Scheme and Haskell (`control0#`)
  need it; everything `:one` takes the coroutine route. The evaluator's heap route (also `--one-shot heap`, its control)
  holds 616 B a shallow suspended continuation and 3.8 KB at 20 frames, and since queue 711 keeps nothing a resume (it kept
  ~650 B a resume of a live one-shot generator before, CR7-OS1).
- **A capture across Go** (a continuation captured inside a Go primitive's callback, si's `Unimplemented`) stays refused, a
  recorded class, in both routes.

### 19.4 What the control dialect does not decide

Threads (CRS11 (a): Go's memory model; a continuation never crosses threads), a crop's lock handed over at a switch (oi's
rule, CR11's), asynchronous interrupts inside a force (CR11, with blackholing), and the own back end's stack switching (CR12:
Wasm's stack-switching proposal is its model, since iter.Pull is Go's).

### 19.5 Laziness: `lazy.thunk` and `lazy.force` (CRS12 (a), split)

- **A thunk is a write-once place** (D1's two families): `lazy.thunk` allocates it (`[[:alloc :heap [:result 0]]]`) with its
  code, a region run nothing where it stands (as a closure's); it holds either its code or, once forced, its value.
- **`lazy.force`** reads the thunk; written, its value; else its code runs and, when it returns a value, the thunk is written
  with it **unless a force inside the code wrote it first**, in which case that first value stays (R6RS's and R7RS's reentrancy
  rule; si's `forceStep`). The result is the written value. Its effects are its code's (`:unknown`), its mark
  `#{:unwind :suspend :capture}`. `:idempotent true` (CR7-L1): a force dominated by a force of the same thunk returns the same
  value without running anything, so a pass may replace the second by the first's result (the only merge allowed of a place
  operation here). `:non-thunk :identity` (CR7-L2): an operand that is not a thunk is the result (si's `force` of a
  non-promise); `:trap` the other crops'.
- **`lazy.value`**: a thunk already written (R7RS's `make-promise` of a value, Haskell's evaluated closure); a value
  operation.
- **Iterative forcing** (R7RS's `delay-force`): a thunk whose code ends by forcing another thunk in tail position is written
  with that thunk's value, the chain forced in a loop, not a growing stack; the force's tail call (`:tail true`) is the mark.
- **Split off to CR11** (the user's D4): blackholing (a thunk under evaluation marked, a re-entry detected as `<<loop>>`),
  STG's update frames, and a thunk frozen by an asynchronous exception (hsi). Until then a re-entered force is R7RS's rule
  above, never a loop error.

### 19.6 Scheme onto the core (`arbace.kernel.scheme`)

**The input** (CR7-S1): si's core forms **as si resolves them**, the dumper's (go/arbace/scm/aot.ae `DumpProgram`, the light
driver's `--aot-dump`): a program's units (each library it needs, then the program), each its constants as Scheme text and its
forms with variables resolved to lexical addresses. It is `arbace.scheme.aot`'s input, so the AOT reads what the core gives
back. Its heads are si's ten core forms resolved: constant `(k N)`; reference `(l D I)`, `(lc D I K)` (a letrec variable,
checked), `(g NAME)`, `(gp NAME UID)`; primitive `(pp NAME MIN MAX IMPL)`, `(pc NAME)`, `(pm NAME)`, `(pv NAME)`, `(pl NAME)`;
case-lambda `(lam (REQ REST? BODY) ...)`; if `(if T C A)` with `(u)` for no else; set! `(setl D I X)`, `(setg G X)`; begin
`(seq X ...)`; letrec and letrec* `(letrec N (INIT ...) BODY)`; application `(app F A ...)` and or's `(or X Y)`.

**The unit.** One core unit a dumped program (CR7-S3): its header `{:next-id N :source {:crop :scheme :dump ID}}`, the alias
`any`, then one `unit.scheme` operation a dumped unit (`:kind`, `:name`, its constants table `:consts`, and the dumper's
`:info`, `:visit`, `:late`, `:refused` as their text), its region's block holding the unit's forms, one operation tree each
(`unit.init`'s order: the forms run in turn).

**The lowering**, form by form:

| si's form | the core |
|---|---|
| `(k N)` | `core.const {:k N :datum TEXT}` |
| `(l D I)` | the variable's value (a block argument used directly), or `place.cell-get` of its cell when assigned |
| `(lc D I K)` | `place.cell-get {:checked K}` of the letrec's cell |
| `(g NAME)`, `(gp NAME UID)` | `unit.global-get {:name NAME}` (`:uid UID`) |
| `(pp ...)`, `(pc ...)`, `(pm ...)`, `(pv ...)`, `(pl ...)` | `core.fn-ref {:prim [HEAD NAME ...]}` |
| `(lam CLAUSE ...)` | `obj.closure {:clauses [[REQ REST?] ...]}`, a region a clause: `place.cell` of each assigned parameter, the body, `core.return` |
| `(if T C A)`, `(u)` | `scf.if {:truth :scheme}` over T's value, two regions yielding; `core.undef` |
| `(setl D I X)`, `(setg G X)` | `place.cell-set` of the variable's cell; `unit.global-set {:name ...}` |
| `(seq X ...)` | `scf.seq`, a region an expression, each yielding its value (the last the result) |
| `(letrec N (INIT ...) BODY)` | `scf.scope {:letrec N}` (§18.4) |
| `(app F A ...)` | `core.call-indirect [%f %a ...]`, `:tail true` in tail position |
| `(or X Y)` | `scf.elvis {:truth :scheme}`: X's value when true, else the region Y |
| `(app (pc "call/cc") F)` | `dc.capture {:tag "scheme" :shots :multi}`, its region: `%k`'s Scheme continuation made (`obj.closure`, any count of values, its clause `dc.abort {:tag "scheme"}` whose region resumes `%k` with them: `dc.resume {:spread true}`, the clause's rest list the values sent, CR7-E2), F called with it |
| `(app (pc "dynamic-wind") A B C)` | `dc.wind`, its three regions calling A, B and C |
| `(app (pp "make-promise" ...) F)` | `lazy.thunk`, its region calling F (when F is a literal thunk, `(lam (0 false BODY))`, its body inlined, `:inline true`) |
| `(app (pc "force") P)` | `lazy.force {:idempotent true :non-thunk :identity}` |

A program's forms run under one `dc.prompt {:tag "scheme"}` (si's top level: an escape through a continuation lands there);
the prompt is the unit's, implicit around each `unit.scheme` region. si's other control primitives (`call-with-values`,
`apply`, `with-exception-handler`, `raise`, the higher-order procedures that call back) stay calls of primitives in this
stage: CR7's plan lowers call/cc, dynamic-wind and promises, and conditions are §19.1's table when their turn comes.

**The lifting** (`lift`) reads a unit back into si's forms: each frame (a closure's clause, a letrec) its variables in order,
each use's lexical address recomputed from the frames around it, each pattern of the table taken back. **The judge** (per
program, in order): the dump read; lowered into a unit; printed; read back (`k/read-unit`, no problem); printed again, the same
bytes; the control checker's problems (§19.2, §19.3) none; lifted; the same forms as the dump's (`=`); printed as the dumper
prints, the dump's bytes. si's run and the AOT's both consume those bytes: a pass is si's verdict and the AOT's for the test,
by construction (as `bin/core-kernel c`'s node text is ci's). An evaluator of the managed and control dialects (CR3's step for
them) is the next proof (CR7-S2).

### 19.7 Decisions for the user (CR7-M1 to CR7-S3)

None is ruled; each carries its recommendation, as built.

**DECISION CR7-M1: an allocation's family.**
- (a) **A place operation with `:alloc` on its result**: never merged (identity is observable), erased when unobserved.
- (b) A value operation for an object with no mutable field (as a tuple): merged and hoisted freely, `obj.eq` on it then
  undefined (as Java's value classes).
- *Recommended: (a)*; (b) is a later optimisation's licence (an attribute), not the default. Carried: (a).

**DECISION CR7-M2: a closure's captures.**
- (a) **Implicit**: its regions use values and cells from around it (MLIR's regions not isolated from above); the captures are
  computed.
- (b) Explicit: the captured values as `obj.closure`'s operands, the regions isolated from above (closure conversion first).
- *Recommended: (a)*: the lowering stays a translation of the source, and a target converts when it needs to. Carried: (a).

**DECISION CR7-M3: lexical variables.**
- (a) **SSA values, a cell only when assigned or bound by letrec** (assignment conversion, as Chez and Guile do).
- (b) Every variable a slot of its frame's heap object (si's environments): one rule, no conversion, but every read a place.
- *Recommended: (a)*. Carried: (a).

**DECISION CR7-C1: the mark of a place control arrives at.** A label, a switch's case, setjmp's point and a prompt's exit are
not among the four kinds the user ruled.
- (a) **A fifth mark, `:join`**: control may arrive here from elsewhere.
- (b) The four only: such a point marked `:capture` (re-entered more than once), conservative.
- *Recommended: (a)*: a label is not a capture, and the checker reads them alike (both control points). Carried: (a).

**DECISION CR7-C2: the capture's shape.**
- (a) **The frames left in place, the region run on top of them** (`call/cc`'s and setjmp's shape); a capture that also leaves
  (OCaml's `perform`, a yield) is a capture whose region aborts.
- (b) `control0`: the capture removes the frames up to the prompt and runs its region at the prompt (OCaml 5's, Wasm's
  stack switching), `call/cc` then a capture followed by a resume.
- *Recommended: (a)*: si's and ci's shapes are kept, and (b) is (a) with an abort, one rule fewer. Carried: (a).

**DECISION CR7-C3: resumption.**
- (a) **Composable**: a resume returns when the frames it reinstated reach their prompt; an abortive resume is an abort whose
  region resumes.
- (b) Abortive only (call/cc's continuations): then generators and effect handlers need a second form.
- *Recommended: (a).* Carried: (a).

**DECISION CR7-C4: dynamic-wind.**
- (a) **`dc.wind`, an operation** whose frames aborts and resumes honour.
- (b) Derived: a winders list in a cell and `call/cc` rewritten to run the difference (R6RS's reference implementation).
- *Recommended: (a)*: the derivation makes every capture a call into a library, and `finally` and `defer` are the same frame.
  Carried: (a).

**DECISION CR7-C5: one-shot enforcement.**
- (a) **Both**: the checker's linearity rule (§19.3) and a trap on a second resume at run time.
- (b) The trap alone.
- *Recommended: (a)*: the checker gives the refusal the plan's control names, before anything runs. Carried: (a).

**DECISION CR7-L1: two forces of one thunk.**
- (a) **`:idempotent true` on `lazy.force`**: a dominated second force replaced by the first's result.
- (b) No mark: passes never merge forces.
- *Recommended: (a)* (the brief's CRS12 (a)). Carried: (a).

**DECISION CR7-L2: forcing what is not a thunk.**
- (a) **An attribute, `:non-thunk :identity` or `:trap`**, the crop's choice (si returns the value; R7RS leaves it open).
- (b) Always a trap, Scheme's lowering testing first.
- *Recommended: (a).* Carried: (a).

**DECISION CR7-S1: the lowering's input.**
- (a) **si's resolved forms (the dumper's)**: the AOT's input, lexical addresses resolved, one place where si's meaning is
  fixed.
- (b) psyntax's core forms (SPEC §5, names unresolved): the lowering would resolve names itself, a second resolver to keep
  equal to si's.
- *Recommended: (a).* Carried: (a).

**DECISION CR7-S2: the light proof's strength.**
- (a) **The round trip** (§19.6's judge): the dump's bytes given back, so si's and the AOT's verdicts hold by construction, as
  CR2's did for ci; the managed and control dialects' evaluator the next slice (CR3's order).
- (b) An evaluator of the two dialects now, its runs against si's per test.
- *Recommended: (a)* on this host; (b) is CR7's second slice. Carried: (a).

**DECISION CR7-S3: the unit.**
- (a) **One unit a dumped program**, an operation a dumped unit (library or program), as CR2's one unit a program.
- (b) One unit a library (CR6's units per key), linked as the dump's order says.
- *Recommended: (a)* until CRS21's keys reach Scheme. Carried: (a).

### 19.8 As built (2026-12-17, branch cr7-684-1217 from b5e4cc0b2, this host: arm64, stage 0, light runs)

The pieces: `test/core/managed.edn` (28 definitions: obj, place, unit, core, scf), `test/core/control.edn` (8: dc, lazy), the
`:control` mark on flat.edn's 60 and cstruct.edn's 66 definitions (§19.2's table; a name two tables define has one mark,
checked); `arbace/kernel/control.ae` (the marks, `mark`, `pure?`, `move-problems`, `capture-problems`), `arbace/kernel/scheme.ae`
(the lowering, the lifting, the dumper's printer, the judge), `bin/lib/core/scheme` (the corpora's driver), the verbs
`bin/core-kernel control`, `scheme-sample`, `scheme`, `scheme-dumps`; the samples `test/core/kernel/control-sample.core` and
`scheme-sample.{sps,dump,core}` (with its library `scheme-lib/cr7/gen.sls`: call/cc re-entered three times through a
dynamic-wind, a generator on call/cc, delay and force, letrec's check). arbace.kernel.enc hashes the two new tables; the
dialects whose definitions the marks changed (cf, core, dc, flat, mach, num, place, scf, type, unit) are at version 2, `obj`
and `lazy` at 1 (test/core/dialects.edn).

| check | result |
|---|---|
| `bin/core-kernel control` | the 4 tables marked; the sample; 9 controls: an unmarked obj.eq moved above the capture refused ("no :control mark (every mark assumed)") where the marked one is accepted, a place moved across it, two control points swapped, a capture without :shots, a one-shot continuation resumed twice and one escaping into a closure, an undefined operation, a table without a mark |
| `bin/core-kernel scheme-sample` | the dump lowered to scheme-sample.core byte for byte (383 operations: 6 captures, 1 wind, 1 thunk, 3 forces), judged, the ids' order; 8 controls: call/cc lowered under `:shots :one` refused (its continuation escapes under the obj.closure that makes Scheme's continuation), a capture without :shots, a constant's :datum, a constant's index, the wind's regions swapped, a space, `:next-id`, the dump's bytes |
| `bin/core-kernel scheme --corpus check --step 5` | 10 programs, 10 pass (9 of si's record pass, 1 non-pass carried: its classes stand); 63,516 operations, 606 captures, 9 winds; 20 s |
| `--corpus srfi --step 3` | 4 programs, 4 pass, 569 of the record's checks carried; 72,836 operations; 22 s |
| `--corpus r7rs` | Chibi's r7rs-tests.scm, 1 program, pass: the record's 1,234 tests carried; 34,014 operations; 10 s |
| `--corpus ecraven --step 8` | 8 benchmarks, 8 pass; 34,964 operations; 67 s (the corpus fetched by pin) |
| the AOT, by hand | scheme-sample, srfi-158 and larceny/earley: the lifted dump the dump, and `arbace.scheme.aot program` gives the same Go forms from both (4 files each, 27,671, 317,865 and 127,367 bytes) |

No program's expansion failed in the slices. The core's checks (`check`, `enc`, `units`, `c-sample`, `flat-sample`, `attach
check`, and `cstruct-sample`) pass before and after.

**The main host's runs** (x86_64; the records are linux-amd64's): `bin/si light`, then every corpus whole,
`bin/core-kernel scheme --corpus check`, `--corpus srfi`, `--corpus r7rs`, `--corpus ecraven`; the AOT's: `bin/si check --aot`,
`bin/si srfi --aot`, `bin/si r7rs --aot`, `bin/si ecraven --aot` leave each program's dump in `.tmp/si/aot/ir/`, and
`bin/core-kernel scheme-dumps .tmp/si/aot/ir` judges every one of them through the core.

**Bounds.** The proof is the round trip (CR7-S2 (a)): nothing evaluates the managed and control dialects yet, so the dialects'
meaning (§19.1, the move rule's soundness, a one-shot continuation's trap at run time) is stated, not yet run; that is the
evaluator's slice. Conditions, `call-with-values` and `apply` stay calls of si's primitives (§19.6). The compiled one-shot
route on iter.Pull is specified (§19.3), not built: no crop lowers a one-shot capture yet (CR11's OCaml and JavaScript).

#### The evaluator (CR7's second slice, 2026-12-17, branch cr7-eval-1217 from fd6bd742a, this host: arm64, light runs)

The managed and control dialects now run: si's programs, lowered by §19.6, run on the core's evaluator and are judged test by
test against si's own records, as CR3's evaluator (go/arbace/coreflat, tools/flatrun) runs the flat dialect.

**Where** (CR7-E1 (b)): the package `go/arbace/coremanaged` (`read.ae` the unit's text, `load.ae` the loader, `run.ae` the
steps, `coro.ae` the one-shot route) over si's machine (`go/arbace/scm`), whose own running is unchanged: a small exported
surface, `go/arbace/scm/core.ae` (the frames read and set, a barrier told apart, a run swapped, forked and rejoined, `Enter`,
`WindTo`, `ValuesOf`, and si's primitive fast paths `PrimOp`, `PrimApply1`, `PrimApply2`). `tools/managedrun` is the command
(`managedrun [--pp PSYNTAX.ss] [--lib DIR]... [--one-shot heap|coro] UNIT FILE [ARG...]`: status the program's; a refused unit
3, a trap of the dialects 72, an internal failure 70), built outside Arbace's executable by `bin/core-kernel managed-build`
(bin/lib/core/managed-build, as flat-build: repr/go prints the two packages, TamaGo's go builds them, keyed).

**How it runs.**

- *The loader* reads a unit (`unit.scheme-dump`, `unit.scheme`), refuses what it does not take (an unknown operation, an
  operand used out of its scope, a region's shape), and turns each function-like region (a form, a closure's clause, a wind's,
  a thunk's) into a function: its frame an `scm.Env` (slots; `Up` the frame its closure was made in), its blocks steps. A
  value is read by its frame's depth and slot. A function's values **share slots** by a linear scan of their ranges (definition
  to last use, inline regions in place); a parameter, a value a nested function reads, and a value live across a step that
  pushes a frame (a call, a prompt, a capture, a resume, a wind, a force: a point a continuation may re-enter, its frame copied
  as it then stands) keep their own. A step knows whether its value must be one (si's `Single`) and whether it is in tail
  position, through yields. Since queue 694 (below, "The evaluator's speed") a step without control effects whose one use is
  the next step's operand is fused into that operand, and the slots are allocated after.
- *Steps* run in a loop; a step that calls pushes si's heap frame (`resumeCall`: the value into its slot, the block continued;
  a frame resumed a second time copies its function's frame first, so multi-shot re-entry sees the values of its capture)
  unless it is in tail position, and transfers by si's `Apply` or, for the core's own closure of one clause, by `Enter`. So
  si's primitives (`for-each`, `apply`, `sort`, `call-with-values`, `with-exception-handler`, conditions), si's procedures and
  continuations and the core's closures call one another on one machine. A plain primitive of one or two operands takes si's
  `PrimApp1`/`PrimApp2` fast path. A unit runs as si's AOT runs a program's units (psyntax booted when the unit needs it, the
  libraries' units, their install with their visit code, the program).
- *obj, place, unit, core, scf*: `obj.new` an object of its class with its `:mutable` fields, `obj.get`, `obj.field`,
  `obj.set` (a field not `:mutable` traps), `obj.is`, `obj.eq` (si's `eq?`), `obj.array-*` (an index out of range traps),
  `obj.closure` an `scm.Closure` of the clauses; `place.cell*` (a checked read of a letrec's cell before its init raises si's
  condition); `unit.global-*` at si's locations (a gensym's by its uid); `scf.if`, `elvis`, `seq`, `scope`, `yield`.
- *dc, the heap route* (CR7-E3: a tag any of whose captures is `:multi`, Scheme's `"scheme"`): `dc.prompt` pushes a prompt
  frame (its tag, wind list and handler stack); `dc.capture` keeps the frames from its own to the nearest prompt of its tag,
  left in place; `dc.abort` drops the frames to the prompt (the winds' afters run by si's reinstate) and runs its region on it;
  `dc.resume` puts the kept frames back on the current ones (copied, each marked used, unless the current frames are their
  prompt's) and winds into them, the winds and handlers put on the resumer's (rebased); an abort whose region resumes at once
  is one transfer (call/cc's continuation: only the winds between the two lists run, R6RS's rule; the check slice's
  racket/exceptions found the two-step version running an after the target shares). `dc.wind` is si's `DynamicWind` of its
  three regions as procedures, so a first-class `call/cc` of si's and the core's dc operations share one wind list.
- *dc, the one-shot route* (CR7-E3 (a)): a tag every capture of which in the unit is `:one` (`Unit.CoroTags`) runs each
  prompt's region on a coroutine of Go's public `iter.Pull` (`coro.ae`), no runtime patch, as jsi's generators
  (go/arbace/js/rt/coro.ae). The machine is one: the coroutine runs on the machine's frames while its resumer waits in `next`,
  the runs swapped at each switch, its base (its prompt's frame) linked anew onto the resumer's frames at each resume and its
  barriers put on the resumer's (`Rejoin`), so a raise, a handler and si's own continuations see the resumer's context, and an
  escape out of it passes to the resumer as si's nested runs pass it. A capture leaves its frames in place and names its
  prompt's coroutine; an abort to the prompt runs the afters out to the prompt's list on the coroutine, marks the prompt left
  (a resumed segment comes back without it, CR7-C3), and suspends (`yield`), the resumer running the abort's region at the
  prompt. A prompt whose region resumes a continuation of its tag (a generator's next) drives that continuation's own
  coroutine again, its prompt live once more there: one coroutine a generator, not one a step. Otherwise an abort to a prompt
  further out passes through each coroutine between, and a resume drives the outermost, each driving the next. A coroutine
  whose prompt received an abort with no capture of it pending is stopped at once, and every one left when the run ends
  (`ReleaseCoroutines`); a stop unwinds its stack by a recovered panic, its run installed meanwhile. `--one-shot heap` puts
  every tag on the heap route: the two routes give the same output on the samples. Since queue 711 the Go coroutines are
  pooled (CR7-OS2, below): a prompt's coroutine (`coro`: its run, its captures, its end) runs on a worker, one `iter.Pull`
  whose body runs regions one after another, and a worker whose region ended goes back to a pool of at most 64 with its
  stack grown; each region keeps a `coro` of its own, so a continuation of an ended region still traps.
- *One shot* (CR7-C5): a `:one` continuation resumed a second time traps ("a one-shot continuation resumed twice", status 72),
  on both routes, wherever the continuation went (the checker refuses the shapes it can see, §19.3).
- *lazy*: `lazy.thunk` is si's promise of its region (`scm.Promise`), `lazy.value` a written one, `lazy.force` si's rule: a
  written thunk's value, else its code run and the thunk written with the value **unless a force within wrote it first**, the
  first value staying (§19.5; R7RS 4.2.5's reentrancy, no `<<loop>>` until CR11); `:non-thunk :identity` gives a value that is
  no thunk, `:trap` traps.

**The proof.**

| check | result |
|---|---|
| `bin/core-kernel managed-sample` (16:35:56Z–16:35:57Z) | 10 judged, 0 failed: `managed-sample.sps` (escapes out of three nested winds and a re-entry into one, a continuation re-entered into an argument, `call/cc` applied by `apply`, several and no values through a continuation, a re-entrant force whose inner value stays, a chain of forces, force of a value, raise-continuable, guard's re-raise re-entering the raise's wind, a generator on call/cc, a loop of 100,000 tail calls and a recursion 100,000 deep) gives si's 16 lines and status, si's run the same; `managed-oneshot.core` (a generator on `:one` captures inside a `dc.wind`, then obj's and lazy's families) on both routes `<>1<>2<>3<>done|7 #t #f 3 9|ran 42 42 5`, next as a prompt around more than a resume (the coroutine chain) the same |
| its controls, each found | a one-shot continuation resumed twice: trap, status 72, on iter.Pull's route and the heap's; the wind's after emptied (as an evaluator that does not run it when a yield leaves the wind): the output differs, both routes; `lazy.force :non-thunk :trap` of a value: trap; `obj.set` of a field not `:mutable`: trap; the re-entrant force's first value overwritten (`MANAGEDRUN_CONTROL=force-overwrite`, managedrun's control switch): `outer outer 2`, not `inner inner 2` |
| `bin/core-kernel scheme --corpus check --step 5 --run` (16:17:13Z–16:17:30Z) | 10 programs, all 10 with si's stdout and status byte for byte; judged by si's own judge (`arbace.scheme.check judge`): 9 pass, 1 non-pass (racket/exceptions' recorded item, in its class), regressions none against the record |
| `--corpus srfi --step 3 --run` (16:17:30Z–16:17:48Z) | 4 programs, 4 with si's output; 569 checks pass, 0 fail; regressions none |
| `--corpus r7rs --run` (16:17:48Z–16:18:01Z) | Chibi's r7rs-tests.scm: si's output; 1,234 tests, 1,234 pass; regressions none |
| `--corpus ecraven --step 8 --run` (16:18:09Z–16:33:33Z, then slatex alone 16:34:50Z–16:34:53Z) | 8 benchmarks, all 8 with si's stdout (its timing lines aside) and status; 8 pass by their own result checks, regressions none. In the first run slatex crashed under both si and the evaluator ("call-with-output-file: failed for outputs/z0.scm"): the run had no `outputs/` directory, which bin/si makes in the shared corpus. The driver now runs ecraven in a directory of its own (the corpus linked into it, `outputs/` made), and slatex ran again alone and passed |
| `bin/core-kernel check` | 10 samples (managed-oneshot.core one of them, printed back byte for byte), 2 pairs, 46 controls, 0 failed |

The core's checks pass before (the base fd6bd742a: 15:30Z–15:32Z) and after (16:35:12Z–16:35:57Z): `check` (10 samples, 2
pairs, 46 controls), `enc` (65), `units` (12), `c-sample` (20), `flat-sample` (5), `attach check` (18), `control` (11),
`scheme-sample` (11), and `managed-sample` (10).

**The mode** (CR7-E5 (a)): `bin/core-kernel scheme ... --run` evaluates instead of carrying: each dump lowered
(`arbace.kernel.scheme lower-all`), run by managedrun as bin/si runs the program (its directory, its input, its library path,
GOMEMLIMIT 1500MiB, earley's 3GiB), laid out as bin/si's runs (`NAME.out`, `.err`, `.rc`, `.stamp`) in
`.tmp/core-kernel/scheme/CORPUS/run/` and judged by si's judges against si's records (`arbace.scheme.check judge`,
`arbace.scheme.corpora srfi|r7rs|ecraven`, a partial run judged against the record's entries it ran: srfi's now as ecraven's);
si's light driver runs each program too, timed, its output beside (`run-si/`, `time.tsv`: each program's two times, statuses,
whether the stdout and status are si's byte for byte, ecraven's without its timing lines).

**Speed** (GOMAXPROCS 2; si's light driver expands the program with psyntax before it runs it, the evaluator starts from the
lowered unit, so the slices' totals favour the evaluator): check's slice 1.32 s against si's 4.59 s, srfi's 1.72 s against
4.51 s, r7rs's 0.17 s against 1.42 s. ecraven's eight benchmarks, where running dominates, took 621.9 s against si's 295.5 s
(2.10x): ack 122.0 s against 99.9 s, cpstak 164.4 against 89.9, ntakl 329.4 against 100.9, triangl 3.73 against 1.51; equal,
matrix, puzzle and slatex are short, so the time si spends expanding them dominates and the evaluator is faster. Running alone, the evaluator is slower: ecraven's ack at 3 10 (a call per
step) 7.35 s against si's 4.2 s. The profile: si runs compiled closure trees (`App`, `If`, `PrimApp2` with fixnum fast
paths; an `Env` of the variables alone); the evaluator interprets steps, a frame of its live values per call. The slot
sharing took ack from 8.9 s to 7.35 s (the frames' allocation 27 % of the time before); what remains is the loop's dispatch
and the frames' reads (`run`, `get`: 30 %) and the allocations of a call's frame and heap frame. Queue 694 closed the gap
(below, "The evaluator's speed": ecraven's slice 1.0x si's).

**The main host's runs** (x86_64; the records are linux-amd64's): `bin/si light`, `bin/core-kernel managed-build`,
`bin/core-kernel managed-sample`, then every corpus whole on the evaluator: `bin/core-kernel scheme --corpus check --run`,
`--corpus srfi --run`, `--corpus r7rs --run`, `--corpus ecraven --run` (each also runs si's light driver for the times; set
`SI_TIMEOUT` as bin/si's).

**Bounds.** The heap route's rebasing copies the winds and handlers a resumed segment carries onto the resumer's (§19.3's
composable resume): a `dc.wind` inside such a segment, left normally after the resume, restores the list its frame recorded
(the capture's), not the copy; Scheme's lowering resumes only at its prompt (no rebase), and no crop lowers that shape yet. A
one-shot continuation is resumed into the frames its abort left from: resumed after its capture's region returned, or across
a Go primitive's callback, it traps. A capture across a Go primitive's callback stays si's refused class on both routes. A
one-shot continuation whose coroutine ended (an escape left it, or it was stopped) traps when resumed. A `:multi` generator
built on a prompt a next (no crop lowers one: Scheme's captures reach the form's prompt) keeps every resumed frame while it
lives on the heap route, since its continuations are never used up (CR7-OS1's bound). The evaluator runs
what §19.6 lowers and the operations of `managed-oneshot.core`; `scf.loop`, `scf.for`, `scf.break` and the managed dialect's
operations no lowering emits yet are refused ("the evaluator has no step for ...").

**DECISION CR7-E1: where the evaluator lives.**
- (a) An extension of CR3's `go/arbace/coreflat`: one evaluator of the core; but the flat dialect's frames are memory and
  si's primitives would call into a second machine.
- (b) **Its own package over si's machine** (`go/arbace/coremanaged`), a small exported surface added to `go/arbace/scm`:
  si's primitives call the core's closures on one machine, si's heap frames give multi-shot re-entry, si's wind list serves
  `call/cc` and `dc.wind` alike.
- (c) Inside package `scm`: no exported surface, but the core's evaluator and si's interpreter mixed in one package.
- *Recommended: (b).* Carried: (b).

**DECISION CR7-E2: the values a Scheme continuation sends.** Its clause takes any count of values (a rest list).
- (a) **`dc.resume {:spread true}`**: the last operand a list whose elements are the values sent (as `apply`'s).
- (b) The clause's rest list as one value, the capture's site unpacking it (a lowering of the capture's result).
- *Recommended: (a)*: the continuation receives several values as si's does (`call-with-values` of a continuation), and the
  resume stays one operation. Carried: (a) (scheme-sample.core again, :spread on its two resumes).

**DECISION CR7-E3: the one-shot route.**
- (a) **iter.Pull's coroutines for a tag every capture of which is `:one`, the heap frames for the others** (§19.3's plan):
  a suspended generator keeps its Go stack, a step switches coroutines; `--one-shot heap` the other route, the same results.
- (b) The heap frames for every tag: one route, a one-shot continuation a copy of frames as a multi-shot one.
- *Recommended: (a)*: the compiled route is (a) (§19.3), and the evaluator proves it before the AOT takes it. Carried: (a).

**DECISION CR7-E4: a one-shot continuation carried out by an abort.** §19.3's linearity rule asks that `%k` be used once, by
a resume, in the capture's own region; a suspend (a yield: §19.1's dc/suspend) hands `%k` out through an abort to its tag.
- (a) **The checker admits a use under a `dc.abort` to the capture's own tag**, the one resume then counted at run time
  (CR7-C5's trap).
- (b) A suspend as an operation of its own (`dc.suspend`), the checker's rule unchanged.
- *Recommended: (a)*: the shape is §19.1's own, and the trap catches what the checker cannot see. Carried: (a)
  (`arbace.kernel.control`'s `capture-problems`).

**DECISION CR7-E5: the evaluator's mode in the corpora's driver.**
- (a) **A flag of `bin/core-kernel scheme`, `--run`**: the same corpora, slices and dumps, the evaluator's runs judged by
  si's judges instead of the round trip's.
- (b) A verb of its own (`bin/core-kernel scheme-run`).
- *Recommended: (a)*: one driver, one way to choose a slice. Carried: (a).

#### The evaluator's speed (queue 694, 2026-12-17, branch cr7-speed-694-1217 from 4a7b96387, this host: arm64, light runs)

ecraven's slice ran at 2.10x si's time (above). The profile (Go's pprof, `SI_CPUPROFILE`, on ack, cpstak and ntakl at small
sizes) put the time in the step loop (`run` 22-24 % flat), the frames' allocation (`makeslice` 25-30 % with its clearing: a
frame of every live value, values live across a primitive's call pinned, since such a call counted as a call), the operands'
reads (`get`, `arg` 8-11 %) and si's primitives through `callPrim` (5-7 %). si's closure trees evaluate an operand on Go's
stack and allocate an `Env` of the variables alone. Seven commits, each measured (the least of three interleaved runs of
each at small sizes, `.tmp/p694/bench.sh`, then ecraven's slice):

- *Plain primitives known when the unit loads* (`kPrim`): a call whose callee is a plain primitive's fn-ref (its arity right)
  pushes no frame, so it pins no value, and its primitive is not looked up at run time. A wrong arity stays a run-time call,
  si's error then.
- *Steps fused into their operands* (`expr.ae`): a step without control effects (a constant, a global's or a cell's read, a
  `kPrim`, `obj.eq`, `obj.closure`) whose one use is an operand of the step right after it becomes that operand's tree, as
  si's `Simple` nodes are evaluated. The operands are taken from the last back, the step before each fused and dropped, a
  frame read passed over, so the fused steps run in the order they ran as steps and a raise comes from the same one. The
  control dialect's operands (a resume's, a force's, a capture's) take no trees: an abort whose region resumes at once is told
  by its first step. Every operand is then one expr (`opc.ex`: a slot, the frame one up, an outer frame, a tree), si's fast
  paths exprs of their own (`exCar` ... `exNumEq`), a value checked as one where si's `PrimApp1`/`PrimApp2`/`PrimApp` check it.
- *Frames*: a frame and its slots are one allocation up to 16 slots (si's `newEnv` up to 4). A tail call's value, and a tail
  `scf.if`'s, `seq`'s or `scope`'s (its regions' yields return it), takes no slot; another `if`'s, `seq`'s or `scope`'s
  value is defined after its regions, so the calls inside them do not pin it.
- *A self tail call* (si's `frameSafe` and `markSelf`): the one clause of a closure of 1 to 4 parameters whose body leaves no
  reference to its frame (no closure, thunk, wind, prompt, capture, abort, resume or force; no call but in tail position)
  takes over its frame on its own tail call: the operands evaluated, the parameters replaced, the body run again in the same
  step loop, si's step hook ticked each turn (`scm.WatchdogTick`, an exported addition to `go/arbace/scm/core.ae`; si's own
  running unchanged). A spinning self loop under `(watchdog 200)` raises si's "time limit" condition on both.

| commit | ack 3 9 | cpstak 32 16 8 | ntakl 28 14 7 |
|---|---|---|---|
| 4a7b96387 (before) | 1.58 s | 8.82 s | 7.13 s |
| bc6788561 fused operands, `kPrim` | 1.50 | 8.06 | 5.54 |
| 2edc793fe one allocation a frame | 1.36 | 6.85 | 5.06 |
| 087416c94 self tail call | 1.40 | 6.63 | 3.32 |
| 114c0a49e operands as exprs | 1.27 | 6.27 | 2.76 |
| fe9a0acbe tail values no slot, region values late, `exUp` | 1.10 | 6.12 | 2.65 |
| a1e7bebd4 si's fast paths as exprs | 1.05 | 5.72 | 2.40 |
| 612f8096b the self loop in place | 1.04 | 5.90 | 2.29 |
| 50ea378f9 tail regions' yields return | 1.02 | 5.56 | 2.22 |
| si (the same hours; its psyntax expansion about 0.2 s of it) | 1.21-1.36 | 5.26-6.47 | 2.52-3.07 |

(Wall seconds, GOMAXPROCS 2, the host's load 2-8 on 8 cores from other work: each row against the one before it in the same
hour, the commits' messages give both with their CPU seconds.) The profile after (612f8096b), on ntakl at 40 20 12: `run` 27 % flat,
the operands (`arg` and its exprs) 49 % cumulative (`exCellGet` 13 %, `exRef` 13 %, `exNull` 11 %, `exCdr` 10 %), the
allocations 6 %; that run took 87.6 s, 136.9 s at fe9a0acbe, si 97.2 s.

ecraven's slice (`bin/core-kernel scheme --corpus ecraven --step 8 --run`, the eight programs with si's stdout and status, 8
pass, regressions none):

| run | ack | cpstak | ntakl | triangl | the eight | si's eight | ratio |
|---|---|---|---|---|---|---|---|
| 4a7b96387 (above) | 122.0 | 164.4 | 329.4 | 3.73 | 621.9 s | 295.5 s | 2.10x |
| fe9a0acbe (17:50:06Z–17:59:32Z) | 74.8 | 98.8 | 134.2 | 1.62 | 311.4 s | 248.9 s | 1.25x |
| 612f8096b (18:17:31Z–18:26:03Z) | 70.2 | 93.9 | 88.5 | 1.61 | 256.2 s | 250.3 s | 1.02x |
| 50ea378f9 (18:31:22Z–18:39:43Z) | 69.0 | 87.9 | 87.6 | 1.51 | 248.0 s | 246.9 s | 1.00x |

The proof at every commit: `managed-sample` 10/10 with its controls found, r7rs 1,234/1,234, check's `--step 5` slice 10/10
with si's stdout and status and srfi's `--step 3` (569 checks) where a commit touched the slots, `control` and
`scheme-sample`, no regressions against si's records. The core's checks after, at 50ea378f9 (18:30:35Z–18:31:19Z): `check`
(10 samples, 2 pairs, 46 controls), `enc` (65), `units` (12), `c-sample` (20), `flat-sample` (5), `attach check` (18),
`control` (11), `scheme-sample` (11), `managed-sample` (10), 0 failed.

**DECISION CR7-E6: how the evaluator meets si's closure trees.**
- (a) **Steps fused into operand trees inside the step machine**: a step that may push a frame stays a step (a resume point
  is still a block and a step, `resumeCall` and `coro.ae` unchanged), the rest becomes exprs as si's `Simple` nodes.
- (b) Every function compiled to a closure tree as si's compiler does, a continuation a closure of the rest of its block:
  the nearest to si, but `run.ae`'s resume points and `coro.ae`'s routes rewritten.
- (c) The managed dialect lowered to si's core forms and run by si's compiler: no evaluator of the core's own, and the
  dialects' traps and dc operations would need nodes in si's machine (si changed).
- *Recommended: (a)*: it reached si's time on ecraven's slice with the control dialect's machinery untouched. Carried: (a).

**DECISION CR7-E7: a call's frame.**
- (a) **One allocation a frame, slots shared, and a self tail call taking its frame over under si's frameSafe rule**, its
  loop run in place with si's step hook.
- (b) Frames pooled and reused on return: a frame may be kept by a closure, a thunk, a heap frame or a re-entered
  continuation (frames are copied when resumed a second time, not when captured), so a pool needs an escape analysis of
  every function.
- (c) Frames on Go's stack for calls whose callee cannot capture: the callee is known only at run time, and si's heap frames
  are what lets `call/cc` re-enter anywhere.
- *Recommended: (a)*: si's own rule, safe by construction. Carried: (a).

**DECISION CR7-E8: a primitive's fn-ref.**
- (a) **Resolved when the unit loads** (`kPrim`): the fn-ref names si's primitive, a constant of the unit (a `set!` of its
  name assigns a location, not the fn-ref); its arity checked then, a wrong one left to the run, si's error there.
- (b) Looked up at each call, as before: a type test and an arity check a call, and every value live across it pinned.
- *Recommended: (a)*. Carried: (a).

**DECISION CR7-E9: si's step hook in the evaluator's own loop.**
- (a) **An exported `scm.WatchdogTick`** in `go/arbace/scm/core.ae` (additive, as the surface CR7-E1 added), ticked at
  each turn of a self loop.
- (b) The self loop through the machine's `Enter` (si's way: a nested Go call every turn, a return to the machine's loop
  every 32): no addition to si's surface, but `enter` and `clauseNode.Run` were 18 % of ntakl's full run (fe9a0acbe's
  profile).
- *Recommended: (a)*. Carried: (a).

#### The one-shot route measured (queue 704), and its follow-ups (queue 711, 2026-12-17, branch oneshot-fu-711-1217 from a7f9efc25, this host: arm64, light runs)

§19.3 asked what a suspended continuation costs before CR11 moves OCaml's fibers off oi's goroutines. Queue 704 measured it
(its report, reports/704-one-shot-measurement.md in the queue's record; the probes `tools/oneshot/`: `oneshot.sh build`,
`run`, `analyze.py`'s tables); queue 711 fixed the two defects it found and measured again. The probes run one program a
route with four experiments: **switch** (one generator, M suspend-and-resume round trips), **rr** (N generators live,
rounds over all of them), **mem** (N generators left suspended at their first yield; D nested non-tail frames between the
prompt and the yield), **enter** (M prompts entered and left, nothing captured: a handler that performs nothing). The routes:
Go alone (`gofib`: `iter.Pull`, a goroutine and an unbuffered channel, oi's hand-off with its lock), the core's evaluator
on the one-shot route (cr7-coro: `gen-core.py`'s units, a yield a `:one` capture whose region aborts with `%k`, a next a
prompt around a tail resume, run by `probe`, managedrun's main with a measure) and on the heap route (cr7-heap:
`--one-shot heap`), oi's effects (`gen.ml`: `match_with`, `perform`, `continue`) and si's `call/cc` (`gen.sps`). Each timing
the least of 5 runs interleaved (run r of every configuration before run r+1 of any), its CPU beside, each timed loop ≥ 1 s,
memory the median of 3 (Go's heap after two collections and its stacks, over N); GOMAXPROCS 2, `taskset -c 0-3`, an 8 GiB
address-space limit, GOMEMLIMIT 6GiB.

**704's comparison** (20:12Z-20:27Z, the host's 1-minute load 2.1-5.3 from other agents; a round trip in ns, a fiber's
heap and stacks; oi's fiber its RSS, its stacks outside Go's heap):

| experiment | go-pull | go-chan | oi | cr7-coro | cr7-heap | si |
|---|---|---|---|---|---|---|
| switch, 1 fiber | 52 | 207 | 1,234 | 587 | 1,232 (672 B kept a round trip) | 519 |
| rr, 1,000 live | 60 | 219 | 1,416 | 678 | 795 (652 B kept) | 593 |
| rr, 10,000 live | 88 | 250 | 1,706 | 952 | 795 (648 B kept) | 546 |
| rr, 100,000 live | 149 | 313 | 1,592 | 1,207 | 916 (648 B kept) | 582 |
| a suspended fiber, depth 0 | 3.6 KB | 3.8 KB | 6.7-7.2 KB | 10.1 KB | 616 B | 744 B |
| a suspended fiber, depth 20 | 9.7 KB | 9.9 KB | 25.6-27.2 KB | 37.8 KB | 3.8 KB | 3.3 KB |
| a handler entered and left | 182 | 282 | 1,179 | 1,622 | 114 | - |

So the one-shot route answers §19.3 (704-1 (a)): 2.1x oi's speed from 1 to 1,000 live fibers, 1.8x at 10,000, 1.3x at
100,000, no CPU beside the wall time (oi's hand-off wakes a second P: +20 % CPU), 1.45x oi's memory a fiber; its switch is
9 % of its round trip (the evaluator's prompt, capture, abort and resume: 17 allocations, 824 B). It scales with the live
fibers (1.7x from 1 to 100,000: cold stacks), never with the switches, and keeps nothing a switch. OCaml's testsuite's
largest, evenodd.ml (50,000 handlers live), took 327 MB on oi; ~0.5 GB on the route by the mem rows (not run: nothing lowers
OCaml onto the core yet). It found two defects:

- **The heap route kept ~650 B a resume** while a one-shot generator lived (672 MB after 1M resumes, freed when it died).
  The chain (queue 711): each next pushes a prompt frame on the loop's frames; the new capture's continuation reaches that
  prompt frame, whose `Next` is the frame that resumed it (`resumeCall` of the next's prompt), whose function frame holds the
  record of the continuation before (the loop's slots, a cell's value read into one alike), and so back to the first
  resume. A `:one` continuation now lets its frames go once used (`resumeK`; a second resume traps before it reads them):
  the chain stops at the first used continuation (CR7-OS1 (a)). si's `call/cc` generator keeps nothing: its continuations
  are whole (no prompt a next), its frames bottom out at the first call, and each next's return continuation is replaced in
  its variable; nor does `gen.sps` lowered onto the core (its captures `:multi` to the form's prompt, a frame that does not
  move). The same unit with `:shots :multi` still keeps 672 B a resume (its continuations are never used up: §19.8's bound).
- **A handler cost 1.6 µs**, two thirds of it growing a new coroutine's stack (`runtime.newstack`, `copystack`: 2 KB to
  8 KB for the evaluator's frames): the coroutines are now pooled (CR7-OS2 (a), above).

**711's runs.** The pool: 22:03Z-22:06Z, load 0.93-1.54, before and after in one interleaving (cr7-coro0 is a314ba28d's
probe, before the pool), and the heap route fixed in the same runs. The heap route's fix: a7f9efc25's probe against
a314ba28d's, 1M round trips, 5 runs interleaved at 21:57Z, load 1.90-2.30 (the switch and rr 1,000 rows' first figures; the
heap route's other "before" figures are 704's, at its load):

| experiment | cr7-coro before the pool | cr7-coro pooled | cr7-heap before the fix | cr7-heap fixed |
|---|---|---|---|---|
| switch, 1 fiber | 534 ns, 0 B kept | 538 ns, 0 B | 1,186 ns, 672 B kept (21:57Z; fixed then 427 ns, 0 B) | 409 ns, 0 B |
| rr, 1 live | 675 | 681 | 1,550 (704) | 529 |
| rr, 1,000 live | 619 | 623 | 785, 652 B kept (21:57Z; fixed then 447 ns, 0 B) | 430, 0 B |
| rr, 10,000 live | 870 | 885 | 795 (704) | 439 |
| rr, 100,000 live | 1,140 | 1,161 | 916 (704) | 529 |
| a suspended fiber, depth 0 | 10,049 B (made in 4.6 µs) | 10,034 B (4.9 µs) | 616 B | 616 B (0.32 µs) |
| a suspended fiber, depth 20 | 37,830 B | 37,814 B | 3,816 B | 3,816 B (1.7 µs) |
| a handler entered and left | 1,542 ns | **393 ns** | 114 ns (704) | 105 ns |

The pool takes a handler from 1,542 to 393 ns (3.9x) and changes nothing else: a round trip is a generator's own coroutine
driven again, and a suspended fiber never frees its worker (its creation 5 % slower: a look into the pool, the region's job a
closure). The heap route without its chain is 2.8x faster a round trip (the collector no longer marks a million frames) and now
under the coroutine route at every N, 16x smaller a fiber and 3.7x cheaper a handler; the compiled route stays iter.Pull's
(§19.3: Go's own stack, no frames on the heap), so 704-1's comparison stands for what the AOT will run, and the evaluator's
choice of route is left to the user (704-1 (b) is cheaper now on this host).

**The checks** (tools/oneshot, by hand, not in the gate; CR7-OS3): `oneshot.sh retain [M]` resumes one generator 1M times while
it lives and requires the live heap flat (< 16 B a resume) on the heap route, its cell variant (`gen-core.py switchc`), the
coroutines, si and `gen.sps` lowered onto the core, and its negative control (`PROBE_CONTROL=keep-used`) to keep > 256 B: 21:57Z
(a314ba28d) and 22:02Z (with the pool) 6 judged, 0 failed (0.0 B a resume each; the control 672 B). `oneshot.sh pool` runs
`gen-core.py pool` (region A captures `:one` into a cell and ends, its worker pooled; region B and a prompt nested in it end; a
generator starts on a pooled worker; A's continuation resumed): pooled and not, `1 3 0` and the trap "a one-shot continuation
whose coroutine has ended"; its negative control (`PROBE_CONTROL=pool-share`: the pooled worker's next region given the last
region's `coro`) drives the generator instead and traps elsewhere: 22:07Z 3 judged, 0 failed. The core's checks after each
commit (a314ba28d: 21:58:08Z-21:58:56Z; a21e13efa: 22:07:09Z-22:07:48Z): `check` (12 samples, 2 pairs, 46 controls), `enc` (69),
`units` (12), `control` (11), `scheme-sample` (11), `managed-sample` (10), `bound` (18), `bound-sample`, and `scheme --corpus
check --run --step 10` (6 of 6 with si's stdout and status, regressions none), 0 failed. No dialect's definitions changed (no
version raised).

**The main host's runs** (x86_64), owed: in a checkout of this branch, quiet (the big-job lock held),
`tools/oneshot/oneshot.sh build`, then `bin/heavy-lock tools/oneshot/oneshot.sh run .tmp/oneshot/runs-amd64` (704's
experiments, ~30 minutes here) and `python3 tools/oneshot/analyze.py .tmp/oneshot/runs-amd64`; the pool's before and after
by `run.py`'s route cr7-coro0 (`ONESHOT_PROBE0` a probe built at a314ba28d, or the probe's `PROBE_CONTROL=no-pool`); then
`oneshot.sh retain` and `oneshot.sh pool`. The bounds are relative (route against oi, coroutine against heap, before against
after), so they hold on amd64 if its ratios do.

**DECISION CR7-OS1: the heap route's retention a resume** (704-4).
- (a) **A used `:one` continuation's frames let go** (`resumeK` clears `top` and `p` once `resumeArgs` counted the use; a
  second resume traps before reading them): the chain stops at the first used continuation; `:multi` unchanged.
- (b) The prompt frame's link cut when its region returns (`promptFrame` clearing `Next`): `:multi` too, but si's own
  continuations (a `call/cc` of si's taken inside the region) re-enter through that link, so multi-shot re-entry would break.
- (c) A capture copies its frames (the continuation shares nothing with the live frames): every capture pays a copy si's
  never pays.
- (d) Leave it, a bound of the control route.
- *Recommended: (a)*: one test a resume, the one-shot rule's own consequence; (b) and (c) are the remedies if a crop lowers
  a `:multi` generator on a prompt a next. Carried: (a).

**DECISION CR7-OS2: a handler's coroutine** (704-3).
- (a) **Workers pooled**: a Go coroutine runs prompts' regions in a loop, a region's end a suspension, a worker whose region
  ended kept for the next prompt (at most 64, the rest stopped; a worker left by a panic or a stop never pooled), each region
  a `coro` of its own.
- (b) Finished `coro`s reused whole, a generation count in each continuation to tell a stale one: one allocation fewer, but
  every continuation's check rests on the count (`pool-share`, the control, shows what a missing check does).
- (c) GODEBUG `adaptivestackstart=1` (704: -20 %): process-wide, and the new stack still grows.
- (d) An unbounded pool: idle workers hold up to 32 KB of stack each after deep regions.
- *Recommended: (a)*: 3.9x on a handler, the rest unchanged, the identity of a region kept by construction. Carried: (a).

**DECISION CR7-OS3: where the retention and the pool's checks live.**
- (a) **tools/oneshot** (`oneshot.sh retain`, `oneshot.sh pool`, `ControlKeepUsed`, `ControlNoPool` and `ControlPoolShare`
  set by the probe's `PROBE_CONTROL`): by hand with the measurements, not in the gate.
- (b) Rows of `bin/core-kernel managed-sample` (the pool's unit and its control through `MANAGEDRUN_CONTROL`; the retention
  through a measure primitive in managedrun): in the gate with CR7's checks, managed-sample's count raised.
- *Recommended: (a)* for this night's branch (managed-sample's record unchanged); (b) is cheap (seconds) and the stronger
  guard once the user wants it. Carried: (a).

## 20. CR8: the boundary dialect, and bzip2's bridge rewritten on it

CR8 of doc/core/PLAN.md §5, after the user's D4 (2026-12-17 ~13:47 UTC; queue 685): **CRS4 (b)**, interface types at
boundaries, values CR6's encoding carries, so that CR8's boundary and CR10's pipe share one vocabulary; **CRS5 (b)**, adapters
generated per signature, keyed by the declaration's unit; **CRS6 (a)**, handles in a boundary's table, `own` (freed explicitly)
and `borrow` (released when the call that lent it returns), pinned byte arrays the zero-copy case; **CRS10 (b)**, per-side
encodings, the boundary's string type WTF-8 beside a separate bytes type, a defined trap when a crop that requires scalar values
receives a lone surrogate; **CRS11 (a)**, Go's memory model, with boundary operations declaring the locks they hold and release.
(§18 and §19 are CR7's, queue 684, written beside this.) This section is the dialect's design (§20.1-§20.8), written before the
bridge, and its decisions (§20.9). **Nothing in a DECISION block is taken**: what is built carries the recommendations, marked
with their names.

### 20.1 The parts

- **A world** is one side of a boundary: a crop's code on its runtime. The flat world here is a flat-dialect unit (§10) on CR3's
  evaluator (`go/arbace/coreflat` over ci's program and crt's memory, §12), with one C thread; a managed world is a crop's
  runtime on Go's heap (Go's own values; si's `arbace/scm`).
- **The boundary unit** is a kernel unit (§2) of the dialect `bound`: the worlds, their locks, the resources, and each function
  that crosses, imported (a managed world calls a flat function) or exported (a flat world calls a managed procedure), with its
  signature in interface types (§20.2). It holds declarations only; it names the flat world's functions by symbol, as units name
  each other (§6, §16.8).
- **The adapters** are generated from the boundary unit, one a signature (§20.4): first as core forms (an adapter unit of `bound`
  operations: `bound.lower`, `bound.handle`, `bound.pin`, `bound.foreign-call`, `bound.lift`), then as Go forms from those
  operations, in `go/arbace/corebound/adapters.ae`, which the generator's text must equal byte for byte (as `table.ae` holds
  the flat dialect's bodies, §12.1).
- **The runtime**, `go/arbace/corebound` (hand-written Go forms): the boundary's table of handles (§20.5), its locks (§20.7), the
  strings' checks (§20.6), pinning, views of flat resources, and the flat world's calls with a fault turned into a trap.
- **A program across worlds** is one core program: a text of units (§16.8), the flat world's unit, the boundary unit and each
  managed world's unit, read by `k/read-units`, each a kernel unit.

### 20.2 Interface types (CRS4 (b))

Interface types are plain data (§1), so a signature and a value are what the kernel prints and CR6 encodes; the same forms are
what CR10's pipe would carry between processes. The component model's types, with CRS10's strings:

| type | values (as data) | lowered to the flat world (its classes, §10.2) |
|---|---|---|
| `bool` | `true`, `false` | i64: 0 or 1 |
| `s8` `s16` `s32` `s64` `u8` `u16` `u32` `u64` | an integer in the type's range (`u64` past 2^63 a big integer) | i64, the value's bits; a value out of range is refused when lowered, a flat result wrapped to the width when lifted (C's int result bits, as `clib`'s glue converts them) |
| `f32` `f64` | `(float "1.5" f64)`, the kernel's float attribute (§1: a double is no kernel datum) | f64 |
| `char` | `(char N)`, N a Unicode scalar value | i64 |
| `string` | a string: WTF-8 (§20.6) | i64 i64: the address and the length in bytes of a copy in flat memory, NUL-terminated, freed when the call returns |
| `cstring` | a string, received from the flat world | i64: the address of NUL-terminated bytes, read as WTF-8 when lifted |
| `bytes` | `(bytes "HEX")` (CR8-B5) | i64 i64: a copy's address and length, freed when the call returns |
| `(pinned bytes)` | the same | i64 i64: the managed byte array itself mapped into flat memory for the call (zero copy, CRS6), unmapped when the call returns; the flat code's writes are the managed array's |
| `(own R)`, `(borrow R)` | `(handle R N)`, N the handle's word (§20.5), meaningful in its table only | i64: for a flat resource the address its cell holds; for a managed resource the handle's word |
| `(list T)`, `(tuple [T ...])`, `(record [[NAME T] ...])`, `(option T)`, `(result T E)`, `(enum [NAME ...])` | a vector; a map; `nil` or the value; `[:ok V]` or `[:err E]`; a keyword | not lowered yet: no import of this stage takes one (§20.8) |

A signature is `(fn [PARAM-TYPES] [RESULT-TYPES])` over these, the same shape as the kernel's function types (§5), written in a
`bound.import`'s or `bound.export`'s `:sig`. On the representation side the handle's type is `type/handle`, written
`(dialect-type "type" "handle" {:kind own :resource "R"})` (or `borrow`): the type an adapter's block argument has (§20.4).

### 20.3 The boundary unit's operations (`test/core/bound.edn`)

| operation | family | attributes |
|---|---|---|
| `bound.world` | definition | `:sym_name`, `:crop` (`:c`, `:go`, `:scheme`, ...), `:strings` (the world's string representation: `:wtf8`, `:scalar` (scalar values required: Scheme's characters, Rust's `&str`), `:utf16`, `:bytes`), `:nodes` (a flat world's node program, a `.nodes` file or a library's `nodes.ae`, raised to its flat unit, §10), `:keep` (true: the raised unit is the program text's first unit), `:threads` (1 for a flat world's one C thread, `:many`) |
| `bound.lock` | definition | `:sym_name` (`"c/thread"`, `"py/gil"`, `"scheme/machine"`), `:order` (an integer: locks are taken in ascending order only, §20.7), `:world` |
| `bound.resource` | definition | `:sym_name`; `:world`, the world it lives in: a flat resource is bytes of flat memory (`:size`, `:new` and `:drop` the flat functions that make and free it, `:zero` true when made zeroed), a managed one is an object of its world (a Scheme procedure) |
| `bound.import` | definition | `:sym_name` (the flat function), `:world` (the flat world), `:from` (the calling world), `:decl` the declaration's unit name (`[:fn "BZ2_bzCompress"]`, §16.8) and `:decl-key` its by-name key, `:sig`, `:c.types` (the C types, for the printers; the node program carries none), `:adapter` (the signature's adapter, §20.4), `:locks` (§20.7) |
| `bound.export` | definition | `:sym_name` (the name the flat world calls, a native of its program), `:world` (the managed world that answers), `:sig`, `:adapter`, `:locks` |
| `bound.side` | definition | `:world`, `:crop`, `:forms`: a managed world's code as its crop's own forms (Scheme's core forms, doc/scheme/SPEC.md §5), run by its crop's evaluator, until the crop is lowered onto the core (Scheme: CR7) |
| `bound.adapter` | definition, one region | `:sym_name` (the adapter's name, a function of its signature), `:sig`, `:dir` (`:import`, `:export`); its region the adapter's operations (§20.4) |
| `bound.lower` | value (place for `string`, `bytes`: it writes flat memory) | `:itype`: an interface value written as flat values (the component model's `canon lower`) |
| `bound.lift` | value | `:itype`: flat values read as an interface value (`canon lift`), for the receiving world (`:strings`, §20.6) |
| `bound.handle` | place, resource `:handles` | `:op` (`:new`, `:get`, `:drop`, `:lend`), `:kind` (`own`, `borrow`), `:resource` |
| `bound.pin` | place, resource `:pins` | a byte array mapped into flat memory for the call |
| `bound.foreign-call` | place, `:effects :unknown` | `:callee`: the call into the other world |

`bound.lift`, `bound.lower` and `type/handle` were the three candidates no crop's head lowers to (INVENTORY §2): they are the
boundary's own, and every adapter has them.

### 20.4 Adapters per signature, keyed by the declaration's unit (CRS5 (b))

- **One adapter a signature.** The generator (`arbace.kernel.bound`) groups a boundary unit's imports and exports by `:sig`
  and gives each group one `bound.adapter`, its name a function of the signature (`imp_bbz_stream_s32_s32_s32__s32`: `imp`, a `b`orrow of `bz_stream` and three `s32`, one
  `s32` result), its region one
  block whose arguments are the signature's parameters in representation types (a handle `type/handle`, an integer `i64`, a
  string or bytes the managed side's reference) and whose operations are, in order: each parameter lowered (`bound.handle :get`
  for a handle, `bound.lower` for a scalar, a string or bytes, `bound.pin` for pinned bytes), the `bound.foreign-call` with
  the lowered values, each result lifted (`bound.lift`), `core.return`. An export's adapter is the mirror: the flat values
  lifted for the managed world, its procedure called, the result lowered.
- **The adapter unit** (`(core/unit {:source {:crop :bound :adapters NAME}})`) is generated, committed beside the boundary unit
  and checked byte for byte; the Go forms are generated from its operations, one template an operation (as §12.1's bodies, a
  second reading of the same forms), into `go/arbace/corebound/adapters.ae`, also checked byte for byte.
- **Keyed by the declaration's unit.** An import's `:decl` names the flat function's declaration unit, `[:fn NAME]` (the
  `core.func` command, §16.8), and `:decl-key` records its by-name key. The checker splits the flat world's program into its
  units (`arbace.kernel.units/split`), computes each named declaration's by-name key, and refuses an import whose key moved
  (a stale adapter), and an import whose function has no declaration. The key does not move when the body (`[:code NAME]`)
  moves: an edit of bzip2's `compress.c` keeps every adapter. A signature's flat classes are checked against the code's
  parameters (the `core.code`'s entry block's arguments, by class), since the declaration holds the name alone.

### 20.5 Handles (CRS6 (a))

- **The table.** A boundary has one table of cells; a cell holds a resource's name, its kind (`own` or `borrow`), its object
  (a managed world's value) or its flat address and size, and a generation. A **handle** is one 64-bit word, the cell's index in
  the low 32 bits, its generation in the next 31 and its kind in the top bit (1: a borrow) (CR8-B4): a freed cell's next handle
  has another generation, so a handle kept past its release is told from the cell's later handle, and a stale handle's message
  says whether it was an `own` or a `borrow` one. The table is a root of Go's heap: an object a flat world holds by
  handle stays alive until the handle is released.
- **`own`** handles are made by `bound.handle :new` (a flat resource's `:new` function called, or a managed object entered) and
  freed by `bound.handle :drop` (its `:drop` function called): exactly once. **A second drop is a defined trap**: `OP: own
  handle N (R) freed twice` (every message of the runtime is prefixed by the operation that raised it: `bound.import F`,
  `bound.export F`, or the glue's own name).
- **`borrow`** handles are lent by an adapter for one call (`bound.handle :lend`: a managed object passed to a flat function, a
  flat resource passed by `borrow`), and every borrow a call lent is released when that call returns, normally or by a trap.
  **A borrow used after its call returned is a defined trap**: `OP: borrow handle N (R) used after its call returned`. A
  borrow is never dropped (`OP: borrow handle N (R) cannot be dropped: it is released when its call returns`).
- **Pinned bytes** (`(pinned bytes)`, or a pin held by an `own` handle across several calls): a managed byte array's own memory
  mapped into flat memory as a slab of its own (crt's slabs are Go slices: `pyctypes`' `mapGo`, queue 261), no copy; unmapped
  when its call returns or its handle is dropped. No Go pointer is stored in flat memory (CR4b-Q7): the flat world holds an
  address of its own address space.
- **Views** (`bound/view`): a managed world reads and writes a flat resource only through its handle, within the resource's
  size (`OP: view of R: offset 76 + 8 past its 80 bytes`); a pointer to another resource is stored by its handle
  (`StoreAddr`), never by a number the managed side computed.
- **Every use is checked**: a handle of another resource, of a freed cell or of another generation is refused with its message.
  A use costs one bounds-checked slice index and two compares.

### 20.6 Strings (CRS10 (b))

- **The boundary's string is WTF-8** (§16.4's rule): UTF-8, an unpaired surrogate written as the three bytes its code unit
  would take, a pair always one four-byte code point. A crop's own representation stays its own (per-side encodings): Go's and
  pyi's strings are WTF-8 already, Java's and JavaScript's UTF-16 (transcoded at the boundary, losslessly both ways), Scheme's
  and Rust's scalar values. `bytes` is a separate type: bytes are never validated.
- **Lifting a string checks it**: malformed bytes (not WTF-8: an invalid sequence, an overlong form, a pair written as two
  halves) are a defined trap, `OP: string: malformed WTF-8 at byte N`.
- **A lone surrogate into a world that requires scalar values** (`:strings :scalar`) is a defined trap, CRS9 (b)'s rule for a
  result with no meaning: `bound.import F: a lone surrogate U+D800 at byte N of a string for WORLD, which requires Unicode
  scalar values` (CR8-B7). A world of `:wtf8` or `:utf16` receives it unchanged.

### 20.7 Locks (CRS11 (a))

- **The boundary's locks** are declared by `bound.lock`, each with an `:order`. Every import and export declares
  `:locks {:held [L ...] :enter [[:acquire L] ...] :exit [[:release L] ...]}`: the locks its caller must hold, and the events
  its adapter performs before and after the call (oicapi's rule made general: go/arbace/oicapi/threads.ae).
- **The checker** (static, over the boundary unit) runs each operation's events from its `:held` set: an `:acquire` of a lock
  held, or of a lock whose order is not above every lock held (the deadlock rule: oicapi's "no goroutine waits for the
  interpreter's lock while its C thread holds the baton"), a `:release` of a lock not held, and, at the end, a lock acquired
  and not released (`bound.import F: lock L acquired and not released`) or a held lock released and not taken again, are each
  refused.
- **The runtime** performs the events (a lock a `sync.Mutex`) and checks `:held` at each call (`bound.import F: called without
  lock L held`; an acquire out of order `OP: acquires lock L (order N) while holding M (order K)`), so a program that breaks the declaration traps where it breaks it.
- A place shared by two worlds runs under Go's memory model, whatever each world declares (the ruling); the bzip2 boundary
  shares none (its resources are reached through handles, its calls serialised by `c/thread`), so no difference is recorded yet.

### 20.8 The bridge: pyi's bzip2 through `clib`, on the boundary (CR8-B1 (a))

Today `go/arbace/clib` loads bzip2's node program (`go/arbace/clib/bzip2`, ci's builder's output with musl's parts) into a ci
program, and `go/arbace/pybz2` (Modules/_bz2module.c over pyi's objects) calls its functions by name with integer arguments,
reads and writes the `bz_stream`'s fields at offsets, copies the bytes in and out, and holds the GIL around every call. On the
boundary:

- the flat world is the same node program **raised into a flat unit** (`arbace.kernel.c/raise`, §10) and run by **CR3's
  evaluator** (`coreflat.LoadText`), its static initializers run and musl initialized as `clib.Open` does;
- the boundary unit `test/core/bound/bzip2.core` declares the worlds (`c`, `go`), the locks (`py/gil` 1, `c/thread` 2), the
  resources (`bz_stream`, 80 bytes zeroed, made by `malloc` and freed by `free`; `pin`, a pinned Go array) and
  the seven imports the module calls (`BZ2_bzCompressInit`, `BZ2_bzCompress`, `BZ2_bzCompressEnd`, `BZ2_bzDecompressInit`,
  `BZ2_bzDecompress`, `BZ2_bzDecompressEnd`, `pybz2_layout`), each `(borrow "bz_stream")` where the C takes a `bz_stream *`;
- the glue holds a `bz_stream` by an `own` handle, writes its fields through a view, gives `next_in` and `next_out` as the
  addresses of pinned arrays (the managed input and output blocks themselves, where `clib` copies), and drops the handle once
  `BZ2_bz*End` has run.

What is not on the boundary yet: `go/arbace/pybz2` itself still calls `clib` (moving it is the main host's step, §20.10's list),
and the aggregate types (lists, records) wait for an import that takes one.

### 20.9 Decisions for the user (CR8-B1 to CR8-B12)

**DECISION CR8-B1: which bridge.**
- (a) **pyi's bzip2 through `clib`**: a library with its own tests (bzip2 1.0.8's `make test`: three samples compressed at
  levels 1-3 and three decompressed, one in small mode, each compared byte for byte with the tarball's), a node program already
  committed (`go/arbace/clib/bzip2`), a glue of seven functions, one C thread under one lock; its C API proxies already behave as
  `borrow` (the brief). The flat world runs on CR3's evaluator as it is.
- (b) hsi's `cprog`: a C program loaded beside Haskell's RTS, its objects named by identity words that are never released
  (cprog.ae 351-377), its foreign calls through hsi's table, its threads hooked into the RTS's scheduler: the rewrite would
  carry hsi's machine along, and its tests are Haskell programs (hsi's records), not the library's.
- *Recommended: (a).* Carried.

**DECISION CR8-B2: the managed side of the rewritten bridge.**
- (a) **The boundary's Go side** (the glue's half in Go, as pybz2 is): the light proof's glue calls the generated imports; pybz2
  moves onto them at the main host's run, test_bz2 judged there.
- (b) pybz2 rewritten now on the boundary, test_bz2 (102 methods) its only proof: the VM cannot run it (32 minutes on goi,
  a compiled pyi heavy).
- *Recommended: (a).* Carried.

**DECISION CR8-B3: a flat resource held by a managed world.**
- (a) **A cell of the same table holding the flat address** (the component model's resources in both directions): the
  managed side never holds a raw address; its uses are checked (§20.5).
- (b) Raw addresses as `clib` gives them: no check, no table for flat objects.
- *Recommended: (a).* Carried.

**DECISION CR8-B4: a handle's word.**
- (a) **The index in the low 32 bits, a generation in the next 31, the kind (borrow) in the top bit**: a handle kept past its
  release is refused even when its cell was reused, its message naming its kind.
- (b) The index alone: a stale handle may name the cell's next object.
- *Recommended: (a).* Carried.

**DECISION CR8-B5: bytes as data.**
- (a) **The form `(bytes "HEX")`** in container 1: plain data the kernel prints and CR6 encodes today.
- (b) A new value tag for a byte string (container 2): smaller, a container version.
- *Recommended: (a)*, (b) when a pipe carries megabytes of bytes.

**DECISION CR8-B6: when a borrow is released.**
- (a) **When the call that lent it returns** (normally or by a trap), every borrow it lent; a use afterwards a defined trap.
- (b) Reference counts, as pyi's C API proxies: released at the count's zero, so a flat world may keep one by counting.
- *Recommended: (a)*: the ruling's `borrow`; a flat world that keeps a managed object asks for an `own` handle.

**DECISION CR8-B7: a lone surrogate where scalar values are required.**
- (a) **A defined trap at the lift**, its message naming the code unit, its byte offset and the receiving world.
- (b) Each lone surrogate replaced by U+FFFD (lossy, never a trap).
- *Recommended: (a)*, the ruling's.

**DECISION CR8-B8: how locks are declared and checked.**
- (a) **Per operation, `:held`, `:enter`, `:exit`; checked statically (balance and order) and performed and checked at run
  time.**
- (b) At run time only.
- *Recommended: (a).* Carried.

**DECISION CR8-B9: the mixed program's managed world.**
- (a) **C + Scheme**: Scheme's side as si's core forms (doc/scheme/SPEC.md §5) in a `bound.side` unit, run by si's evaluator
  (`arbace/scm`) in the same process as CR3's evaluator, until CR7 lowers Scheme onto the core (its §18-§19).
- (b) C + Clojure: Clojure's runtime on Go is jrt and the whole compiled executable (heavy on this VM).
- *Recommended: (a).* Carried.

**DECISION CR8-B10: where the adapters are generated.**
- (a) **One adapter unit a boundary unit, and one Go file for every boundary unit** (`adapters.ae`), each checked byte for byte.
- (b) A Go package a boundary unit.
- *Recommended: (a).* Carried.

**DECISION CR8-B11: the C types of a signature.**
- (a) **Declared in the boundary unit** (`:c.types`), the flat classes checked against the code's parameters: the node
  program carries no C type.
- (b) Taken from CR4a's structured unit (the checker's types) of the library's header.
- *Recommended: (a) now, (b)* when a boundary is raised from a header rather than written.

**DECISION CR8-B12: the boundary in the gate.**
- (a) **Its own step, `core-bound`, `:full`** (`bin/core-kernel bound && bin/core-kernel bound-sample`: the checker, the
  generated files, the library's tests both ways, the mixed program and the controls), as `core-attach` is.
- (b) Inside `core-kernel`'s default run.
- *Recommended: (a).*

### 20.10 As built, and the light proof (queue 685, 2026-12-17)

Built on branch `cr8-685-1217` (the VM, arm64, stage 0 the tools' host, every probe under `ulimit -v` 8 GiB and GOMEMLIMIT
3 GiB, at most 2 threads). Each choice of §20.9 carried is its recommendation; none is ruled.

- **The dialect's definitions**, `test/core/bound.edn` (12 operations, the interface types); `test/core/dialects.edn` has
  `"bound"` appended at its end, version 1 at its definitions' SHA-256. `arbace.kernel.enc` takes a table of
  `def-tables-own` into a dialect's definitions only when the dialect has operations there, so no other dialect's SHA-256 moved
  (`bin/core-kernel enc`: 61 checks, the one more the `bound` row).
- **The checker and generator**, `arbace/kernel/bound.ae` (`bin/core-kernel bound`, `bound-gen`, `bound-raise NAME OUT`).
- **The runtime**, `go/arbace/corebound/bound.ae` (hand-written), and **the generated adapters**,
  `go/arbace/corebound/adapters.ae`: 11 adapters (5 signatures of bzip2's, 6 of the mixed program's, one an export), then
  each boundary unit's type (`Bzip2`, `Mixed`): `NewX` (its locks declared, its flat resources' drops, its functions
  resolved), `New_R` per flat resource, `I_F` per import (its `:held` checked, its `:enter` events, its `:exit` events
  deferred), `X_F` per export, and `Imports`, `Sig`, `Invoke`, the generic call a managed world's glue makes.
- **The boundary programs**, `test/core/bound/`: `bzip2.core` (the boundary unit; its flat world the library's committed node
  program `go/arbace/clib/bzip2/nodes.ae`, raised at run time: 1,167 top-level operations, 7.5 MB of text, 4.8 s, 1.34 GB),
  `mixed.c` and its node program `mixed.nodes` (built without musl: `CI_NO_MUSL=1 bin/ci nodes`), `mixed.core` (three units:
  the C side raised, the boundary unit, the Scheme side's `bound.side`), `mixed.out` (the program's output), and each
  program's adapter unit `NAME-adapters.core`.
- **The driver**, `tools/boundrun/main.go`, built with the packages it needs by `bin/lib/core/bound-build` (repr/go's lines
  layout, TamaGo's go, `.tmp/core-bound`, keyed); `bin/lib/core/bound-sample` runs the proof (`bin/core-kernel
  bound-sample`). The gate step `core-bound` (`:full`, CR8-B12 (a)) is appended at the end of `test/gate/steps.edn`.

**The check** (`bin/core-kernel bound`, 2026-12-17 14:58:45-14:58:52 UTC, 7.1 s, 1.40 GB): 18 judged, 0 failed. Each program
whole (operations defined, keys current, classes, locks), its CR6 round trip (bzip2.core 3,375 bytes of text, 2,393 encoded;
mixed.core 37,974 and 13,976), its text, its adapter unit and adapters.ae the generator's byte for byte; nine static controls,
each refused with its message:

| control | the change | refused |
|---|---|---|
| lock-not-released | `BZ2_bzCompress`'s `:exit` emptied | `bound.import BZ2_bzCompress: lock c/thread acquired and not released` |
| lock-order | `scm_apply1` holding `c/thread`, acquiring `scheme/machine` | `acquires lock scheme/machine (order 1) while holding c/thread (order 2)` |
| release-not-held | `BZ2_bzCompressEnd` releasing `c/thread` | `releases lock c/thread, not held` |
| stale-key | `BZ2_bzDecompress`'s `:decl-key` zeros | `stale: its declaration's by-name key is b54f716a..., the import records 0000...` |
| no-declaration | an import of `pybz2_nope` | `the flat world has no declaration [:fn "pybz2_nope"]` |
| classes | `BZ2_bzCompressEnd` given a second parameter | `its signature lowers to 2 flat values [i64 i64], the code takes 1 [i64]` |
| not-an-itype | `c_use_kept`'s parameter `int` | `int is not an interface type` |
| defined-in-world | the export named `c_map_sum` | `the flat world defines c_map_sum: an export answers a declaration` |
| adapters-follow-signature | `BZ2_bzCompress`'s action declared `s64` | another adapter (`imp_bbz_stream_s64__s32`), so the committed adapters.ae is stale |

**The proof** (`bin/core-kernel bound-sample`, 14:58:52-14:59:18 UTC from a cold build and raising, 25.7 s, 1.38 GB the
raising's peak; the driver 174 MB). bzip2 1.0.8's own `make test` (its tarball by lib.conf's pin) and clib_test's case, through
today's bridge (`clib`: the node program on ci) and through the boundary (the raised unit on CR3's evaluator, its stream an own
handle, its input and output Go arrays pinned): 7 cases, 0 failed, each output byte for byte the other's and the tarball's.

| case | bytes | clib | the boundary on CR3 |
|---|---|---|---|
| compress sample1.ref -1 | 32,348 | 437 ms | 856 ms |
| compress sample2.ref -2 | 73,732 | 950 ms | 1,867 ms |
| compress sample3.ref -3 | 235 | 2,159 ms | 4,091 ms |
| decompress sample1.bz2 | 98,696 | 132 ms | 262 ms |
| decompress sample2.bz2 | 212,340 | 303 ms | 588 ms |
| decompress sample3.bz2 -s | 120,244 | 232 ms | 383 ms |
| clib_test's TestBzip2 (-9 and back) | 60 | 1 ms | 4 ms |

With `BOUND_VIA=clib,unit,nodes` (14:55:52-14:56:09 UTC) the boundary over the node program on ci gave the same bytes in
clib's times (418, 915, 2,133, 127, 292, 237 ms): the adapters cost nothing measurable; CR3's evaluator is the factor 2.
Then the table's controls (an own `bz_stream` freed twice, used after its free, an `s32` out of range, a view past the
resource's 80 bytes), each refused, and no handle live at the end.

The mixed program, C + Scheme as one core program: the Scheme side (si's runtime) calls six C functions through the boundary
(pinned bytes, copied bytes, a string in and a cstring out, a borrow of a Scheme procedure that C calls back through the export
`scm_apply1`); its output, 6 lines, is `mixed.out` byte for byte with the C side on CR3's evaluator and on ci. Then the runtime's
controls, each refused: a borrow kept by C and used after its call (`bound.export scm_apply1: borrow handle 1 (proc) used after
its call returned`), a lone surrogate into Scheme (`bound.import c_greeting: a lone surrogate U+D800 at byte 5 of a string for
scheme, which requires Unicode scalar values`), an own pin freed twice, a borrow dropped, an import called without
`scheme/machine` held, an acquire out of order; after them the program goes on (`c_map_sum` of the identity over 1..4 is 10)
and no handle is live.

**The core's checks** before and after, all green: `check` (7 samples, 2 pairs, 46 controls), `enc` (60 checks before, 61
after), `units` (12), `c-sample` (20), `flat-sample` (5), `attach check` (18); before 14:27:15-14:27:58 UTC, after
14:57:08-14:57:46 UTC.

**Not yet on the boundary**: `go/arbace/pybz2` still calls `clib` (CR8-B2 (a): the main host's step below); the aggregates;
`f32`, `f64` and `char` (lowered by the table, no import takes one); `(bytes "HEX")` as data (CR8-B5: no unit holds bytes yet);
an import's result of `string`, `bytes` or a handle; an export's parameters beyond integers, bools and borrows of managed
objects; a world of more than one thread. The Scheme side runs on si's runtime, not on the core (CR7, §18-§19).

**For the main host (x86_64)**: the step itself, `bin/core-kernel bound && bin/core-kernel bound-sample`, then
`BOUND_VIA=clib,unit,nodes bin/core-kernel bound-sample bzip2`; CR8-B2's move, `go/arbace/pybz2` onto `corebound.Bzip2` (its
seven calls the generated `I_` methods, its stream an own `bz_stream`, its blocks pinned, the GIL its `py/gil`), with test_bz2
compiled, `bin/pyi aot test/python/libtest_run.py test_bz2 SKIP`, against doc/python/PYTHON-SURVEY.md's record (97 equal, the 5
`:pyio-size-type`), once on the node program on ci (`OpenNodes`) and once on the raised unit (`OpenUnit`).

## 21. CR9: Clojure onto the core (the pilot, queue 693; phase 2, queue 697; the Go-forms twin, queue 700; phase 3, queue 705; phase 4, queue 733)

CR9 runs Clojure, then the Java forms, on the core: `Compiler`'s Expr trees lowered into the core's dialects, as c2j's
successor. Its brief (queue 693, 2026-12-17) set decisions CR9-1 to CR9-13 and the pilot's P1-P3; the user ruled them all as
recommended (2026-12-17): an evaluator over jrt's machine inside the executable (CR9-1 (a)); core to Java forms by a new
emitter now, j2g unchanged, core to Go the horizon (CR9-2 (a), (b)); one unit a namespace, a region a top-level form (CR9-3
(a)); `unit.global-get`/`-set` for vars' roots, binding under a `dc.wind` (CR9-4 (a)); host members by the managed `obj.call
{:member :desc :dispatch}` (CR9-5 (a)); the analyzer's primitive intrinsics as num's operations (CR9-6 (a)); try and throw on
`dc` under a "jvm" prompt (CR9-7 (a)); loop/recur as `scf.loop` (CR9-8 (a)); fns as `obj.closure` with their class's name,
deftype and reify as classes (CR9-9 (a)); LazySeq and Delay library classes (CR9-10 (a)); locals clearing as `:last-use`
(CR9-11 (a)); the Java forms after Clojure (CR9-12 (a)); the input `Compiler$AST/node` (CR9-13 (a)). The pilot: si's machine
with the JVM's statics (P1), jrt's java.lang.Math printed into the build (P2), `unit.clojure` and Clojure's constants (P3).

### 21.1 The pilot as built (branch cr9-pilot-693-1217, this host: arm64, stage 0, light runs)

Phase 2 (§21.2) retired the pilot's route (CR9-22): coremanaged takes no `unit.clojure` again, `tools/clojurerun`,
`bin/lib/core/clojure-build`, `go/arbace/coremanaged/clojure.ae` and the `"jvm"` head of `core.fn-ref` are gone, and
arbace.math runs on the evaluator over jrt's machine with the same verdicts. What follows is the pilot as it was.


- **The lowering**, `arbace/kernel/clojure.ae` (`arbace.kernel.clojure`): a namespace's source read in it, each top-level def
  analyzed (`Compiler/analyze`, `C/EVAL`) and its node lowered: a region a def (its init, `unit.global-set {:name "NS/NAME"}`,
  the value yielded), a fn an `obj.closure {:clauses :class "ns$name" :line}`, a fn method's region its parameters converted
  on entry as c2j's `method-body` does (`^double` by `RT/doubleCast(Object)`, `^long` by `RT/longCast(Object)`), a static's
  arguments as c2j's `typed-args` converts them (an unhinted one to `int` by `RT/intCast(Object)`), a primitive return boxed
  (`valueOf`, an `int` return as `Integer`, as c2j's). `ns` and `set!` are not lowered (`:setup`). The pilot takes the kinds
  arbace.math holds (def, fn, fn-method, do, local, static-method, static-field) and refuses any other.
- **The stopgap, the pilot's only (CR9-5 (b)):** a JVM member is `core.fn-ref {:prim ["jvm" MEMBER DESC] :stopgap "CR9-5
  (b)"}` called by `core.call-indirect` (a field: `:field true`, no argument). CR9 proper calls host members by the managed
  `obj.call` (CR9-5 (a)); the head `"jvm"` goes with the pilot.
- **`unit.clojure`** (test/core/managed.edn; the unit dialect raised to version 3): the namespace's operation, `:kind
  "clojure" :name :file :forms :setup`. CR7's loader takes it as a `unit.scheme` (its regions its forms, run in order);
  `core.const`'s datum in a Clojure unit is read as Clojure's (numbers, booleans, nil); `core.fn-ref`'s head `"jvm"` takes
  the member from `coremanaged.JVMStatics` (go/arbace/coremanaged/clojure.ae), which the program linking their code fills.
- **The evaluator,** `tools/clojurerun` (`bin/core-kernel clojure-build`): CR7's coremanaged over si's machine, with the JVM
  members arbace.math names: java.lang.Math's statics jrt's own (go/arbace/jrt/math.ae, fdlibm.ae, numconv.ae printed by
  repr/go into the package `arbace/jrtmath`, with `tools/clojurerun/jrtmath/stubs.go` for the few jrt names they use), RT's
  casts as arbace/lang/RT.ae's over si's numbers (int64 a Long, float64 a Double, an own type an Integer), their exceptions
  raised on si's machine as Java's (class and message; a Go division by zero ArithmeticException "/ by zero", as jrt's
  `FromRuntimeError`). An operand of the wrong type is a trap.
- **The diffcheck** (`bin/core-kernel clojure-sample`): every def's value through the core against c2j's compiled
  namespace on the tools' host, per form, over a grid (every one-argument fn over 40 special doubles and longs, every
  two-argument fn over 13 x 13; `random` by its range) and every call upstream's test file makes (test/core/clojure/
  math-test.pin, recorded on c2j's vars with `:inline` taken away), each result's bits or exception the same; then the
  test file run with the vars answering the core's results, each test's verdict as on c2j's and as the record. Probes are
  told apart by their bits (Clojure's `=` takes -0.0 for 0.0).
- **The result** (2026-12-17 17:38Z): 45 forms of 45, 3546 probes equal to c2j's, 0 different (from 1 to 188 a form); the
  test file on the core's results 41 tests, 262 pass, 0 fail, 0 error, each verdict as on c2j's and as
  test/arbace-go-results.edn's. The controls, each found: sin's static as cos's (37 probes, test-sin moved), a `^long`
  parameter converted by doubleCast (146, test-add-exact), exp's and log's roots swapped (74, test-exp and test-log),
  add-exact's static as subtract-exact's (78), round's static as rint's (121, test-round and
  test-radians-degrees-roundtrip).

### 21.2 Phase 2: the evaluator over jrt's machine (queue 697, branch cr9-p2-697-1217, this host: arm64, stage 0, light runs)

- **The evaluator,** `arbace/kernel/corejrt.ae` (`arbace.kernel.corejrt`), CR9-1 (a): coremanaged's twin (§19.8) written as an
  Arbace namespace (CR9-14), so it runs inside Arbace's executable and its values are the runtime's own: a long a
  `java.lang.Long`, a double a `Double`, an int an `Integer`, a char a `Character`, a fn an `IFn`, the persistent collections,
  vars. Its library is the runtime's compiled code (RT, Numbers, Util, the collections, arbace.core), called as it is. As
  coremanaged does, a unit is loaded once into steps, then run: an operation a step, a region a block, a region run as a
  procedure (a closure's clause, a top-level form) a function whose frame holds every value its operations define (slot 0 the
  frame around it, slot 1 its return), a value used by its frame's depth and slot. A region inline in its function (`scf.if`,
  `scf.loop`, `dc.prompt`'s two, `dc.wind`'s three) yields into its operation's result; `scf.continue` writes its loop's block
  arguments. The checks are shared with coremanaged's loader through the kernel: the unit read by `arbace.kernel`, every
  operation one the core's tables define (`arbace.kernel.control/defs`), its operands, regions and attributes as its
  definition says; a unit it does not take is refused at load, naming the operation.
- **Its steps:**
  - `obj.call {:member "C/name" :desc :dispatch}` (CR9-5 (a)): the member resolved at load by its descriptor, called by
    reflection on the runtime's classes; a member's throw unwrapped (InvocationTargetException's cause). A virtual or interface
    call's receiver: nil raises NullPointerException, one not of C raises jrt's ClassCastException (its message as jrt's
    `ClassCast` gives compiled code), unless `java.lang.Object` declares the member too (compiled code calls `toString` on any
    receiver). An argument of a public reference type is checked the same way. A box's `valueOf` of its own primitive is the
    value (every primitive is already its box). `obj.new {:member "C/<init>" :desc}`, `obj.get {:member :desc :static}`,
    `obj.cast {:class :non-null}`, `obj.is`, `obj.array-new {:class}` alike.
  - Vars (CR9-4): `unit.global-get {:name}` reads the var's root (`:dynamic true`: the thread's binding first), `unit.global-set
    {:name}` binds it (its second operand the metadata, `:dynamic` sets the flag). A unit's own names are, by the load's mode,
    vars of their own (`:private`, the diffcheck's, CR9-18) or the runtime's (`:install`); every other name is the runtime's.
  - `num.int`, `num.float`, `num.cmp`, `num.conv` (CR9-6) over the boxes: `:overflow "trap"` raises Numbers'
    ArithmeticException ("integer overflow", "Divide by zero"), `"wrap"` wraps.
  - `scf.loop` and `scf.continue` (CR9-8); `scf.if {:truth :clojure}` (nil and false false).
  - `dc.prompt {:tag "jvm"}` with its handler region and `dc.abort {:tag "jvm"}` carrying a throwable (CR9-7, CR9-15): the
    prompt is the runtime's try, any throwable of the region (a runtime exception, a member's, an abort) caught and its handler
    run at the prompt, after the region's frames are gone, so a throw in it goes further out; `dc.wind` (`:reenter false`) a
    try-finally. An abort of a value that is no throwable raises jrt's ClassCastException, as compiled code's cast.
  - `obj.closure {:clauses :class :self}` (CR9-9): an `IFn` of the runtime (a variadic fn of the evaluator), the clause chosen
    by the arguments' count (a fixed arity before the variadic one; a rest parameter a seq or nil, an infinite one not
    realized); a wrong count raises ArityException naming the fn by its `:class` demunged, as compiled code's.
- **The lowering** (`arbace.kernel.clojure`, CR9-13) now takes every kind these namespaces hold: constants, var, the-var,
  local, do, let, loop, recur (a fn's recur to its parameters a loop around its body, c2j's method-body), if, static and
  instance methods and fields (resolved, or Reflector's calls as c2j makes them), new, invoke, keyword-invoke, instance?,
  throw, try (catches and finally), with-meta, the collection literals (Tuple/create up to 6, RT's constructors), str-concat
  (`Compiler$AOT/strConcat`), fn (multiple arities, a rest parameter, its own name), and the top-level forms that are no def
  (their values yielded). A def's metadata is lowered with it (CR9-23). It refuses, naming the kind: case, letfn, set! of a
  field, monitor-enter and -exit, new-instance (deftype, reify), qualified-method, import, a def inside a fn, a fn argument
  adapted to a functional interface; none of them is in these namespaces. The order in which compiled code checks things is
  kept (CR9-19): a receiver, an argument of a reference type and an invoked fn are cast before a later argument's code runs
  (`obj.cast`), as c2j's code does.
- **The tables** (dialect versions raised by `bin/core-kernel enc`'s SHA-256): managed.edn gains `obj.call`, `obj.cast`,
  `scf.loop`, `scf.continue`, `num.int`, `num.float`, `num.cmp`, `num.conv` (their marks flat's and cstruct's, the checker
  requiring one mark a name), and the attributes `obj.new :member :desc`, `obj.get :member :desc :static`, `obj.closure :self
  :class`, `obj.array-new :class`, `scf.if :truth :clojure`; control.edn's `dc.prompt` a handler region, `dc.abort` an
  operand. Raised: obj 2, dc 3, num 3, scf 3, unit 4.

### 21.3 The diffcheck and its results

`bin/core-kernel clojure-sample [NS ...]` (`bin/lib/core/clojure-sample`, `arbace.kernel.clojure-check`) runs, per namespace,
in one process of the tools' host: the namespace lowered and judged (printed, read back, printed again, the control checker),
its unit loaded by the evaluator with private globals and run, and compared with c2j's compiled namespace (stage 0 holds
arbace.math, arbace.string, arbace.set and arbace.walk as c2j compiled them):
- **Per form:** a def's value, a fn's outcome over its probes: arbace.math's grid as the pilot's (§21.1), the others' a grid by
  arity over values of every kind they take (30 for one argument, 19 x 19 for two, 9^3 for three, a variadic fn at its
  required count and one more), and every call upstream's test file makes, recorded on c2j's vars. An outcome is a canonical
  text: the value's class and contents (a double's bits, a collection's class, elements and metadata, a fn `F`), or the
  exception's class and message, with what the call printed.
- **Per test:** upstream's test file (clojure/clojure at bin/clojure-tests' revision 98d735fab, fetched by pin,
  `test/core/clojure/NAME-test.pin`, renamed clojure.* to arbace.*) loaded once, the namespace's vars without `:inline`, and
  run test by test twice, their roots c2j's and the core's; each test's verdict the same both ways, and the sums the pin's
  record (test/arbace-go-results.edn's).
- **The controls:** each a unit lowered wrongly (a text change of the unit), found when probes differ and a test's verdict
  moves.
- **cr9.sample** (`test/core/clojure/cr9/sample.ae`) holds what the four do not: try with two catches and a finally, a throw
  out of a catch, a finally alone, a fn's own name, three arities with a rest parameter, closures, keyword invokes, the
  literals, a `^long` loop. Its reference is the same source loaded by the tools' host's closure compiler (no c2j build
  holds it); it has no test file.
- **A loop's inits in order** (queue 733): a loop's inits are lowered as let's are, each local bound to its init's value
  for the inits after it (Clojure's `loop` binds sequentially). The lowering before lowered them all in the loop's outer
  scope, so an init naming an earlier local was refused as "a local outside its scope" (pprint's justify-clauses).
  cr9.sample's `loop-inits` holds it (b's init `(inc a)` under an outer `a` of its own, f's init a fn closing over the
  loop's a and b, called in the body); its control `loop-init-outer` makes b's init read the outer a, as an outer-scope
  lowering would (3 probes differ). Its texts are found by the form's shape, not ids written in (the loop's first two operands,
  the let's init): a control's FROM may be a fn of the unit's text giving [FROM TO]. On the earlier lowering the form is refused and the control's text is not in the unit.

The results (2026-12-17, this host):

| namespace | forms | probes (grid + test file's) | equal | test file (tests, assertions) | verdicts as c2j's and the record | controls found |
|---|---|---|---|---|---|---|
| arbace.math | 45 | 3546 (3201 + 345) | 3546 | 41, 262 pass | yes | 5 of 5 |
| arbace.string | 25 | 9959 (9821 + 138) | 9959 | 23, 133 pass | yes | 4 of 4 |
| arbace.set | 13 | 7520 (7373 + 147) | 7520 | 12, 111 pass | yes | 3 of 3 |
| arbace.walk | 11 | 2909 (2689 + 220) | 2909 | 9, 31 pass | yes | 3 of 3 |
| cr9.sample | 16 | 2547 (grid; the reference the closure compiler's) | 2547 | none | (no record) | 3 of 3 |

The controls: arbace.math's five as the pilot's (sin as cos, 37 probes, test-sin; a `^long` parameter by doubleCast, 146,
test-add-exact; exp's and log's roots swapped, 74, test-exp and test-log; add-exact as subtract-exact, 78, test-add-exact;
round as rint, 121, test-round). arbace.string: upper-case's toUpperCase as toLowerCase (23 probes; t-upper-case, t-replace,
t-replace-first, char-sequence-handling), trim's loop step a decrement made an increment (8; t-trim, char-sequence-handling),
replace-by's loop init true made false (34; t-replace, char-sequence-handling), split's and join's roots swapped (1530; five
tests). arbace.set: union's and intersection's roots swapped (1271; test-union, test-intersection), union's conj made disj
(740; test-union), subset?'s `<=` made `>=` (60; test-subset?). arbace.walk: prewalk's and postwalk's roots swapped (17;
t-prewalk-order, t-postwalk-order), walk's IRecord test made IMapEntry (6; walk, retain-meta), stringify-keys' name made str
(4; t-stringify-keys). cr9.sample: safe-div's first catch's class (19), only-finally's finally (31: its output), rethrow's
ex-info made vector (1: a throw of no throwable).

What the diffcheck found and the lowering now keeps (CR9-19): c2j's code casts a receiver before its arguments' code runs
(537 probes of arbace.string/split differed before), each reference argument before the next argument's code (42 more), and an
invoked fn before its arguments (46 of arbace.walk/walk).

### 21.4 Decisions phase 2 adds (CR9-14 to CR9-23), not taken: what is built carries the recommended option

**DECISION CR9-14: the evaluator's form.**
- (a) **An Arbace namespace** (`arbace.kernel.corejrt`): it runs in Arbace's executable now (stage 0's own evaluator runs it)
  and compiled into it by c2j at the main host's build like the other tools' namespaces; its values and its library the
  runtime's with no binding layer. Light to build and to judge on this host.
- (b) A Go forms package (`go/arbace/corejrt`), coremanaged's sibling, linked into the executable and calling jrt's Go API and
  the runtime's printed packages directly: faster steps (no reflection), but every check needs an executable built with it
  (an arbace-go build, the main host's).
- (c) goi interpreting (b)'s forms over the executable's packages: no build, the slowest.
- *Recommended: (a) now, (b) when the eval level moves to the core* (CR9-1's "replaces the closure compiler's Code nodes"):
  (a)'s steps call members by reflection, which the closure compiler's speed bound (the brief's §7) will measure.

**DECISION CR9-15: try's shape in the control dialect.**
- (a) **`dc.prompt {:tag "jvm"}` with a second region, the handler** (its block's one argument the throwable; the catches a
  chain of `obj.is` matches; none matching `dc.abort` outward), **`dc.abort` with an operand and no region** for a throw;
  finally a `dc.wind`. One prompt a try, the handler run at the prompt after the frames are gone.
- (b) D4's letter: the abort's region is the handler's match. A throw does not know its handler (it may be in a caller), so
  the region would call a handler the prompt registered: a handler stack beside the prompts.
- (c) `dc.try`, `dc.throw` (CR9-7 (b), not ruled).
- *Recommended: (a).* It is CR9-7 (a) with the carried value explicit; dc's definitions changed (version 3).

**DECISION CR9-16: the setup forms.**
- (a) **Recorded in `:setup`, not lowered** (`ns`, `set!` of `*warn-on-reflection*` or `*unchecked-math*`, `in-ns`,
  `require`): the runtime runs them as it does; the lowering reads `*unchecked-math*` from them.
- (b) Lowered as the calls they expand to (in-ns, refer, require, `.set` of the var) once the core loads namespaces
  (`:install`).
- *Recommended: (a) until (b)'s install mode loads a namespace end to end.*

**DECISION CR9-17: checked conversions.**
- (a) **`num.conv` only for conversions that cannot fail** (a widening, an unchecked narrowing); RT's checked casts
  (`intCast(long)`, `longCast(Object)`) stay `obj.call`s of RT, its exceptions its own.
- (b) `num.conv {:trap true}`: the mark of `num.conv` becomes `#{:unwind}`, against flat's `#{}` (the checker requires one mark
  a name), so flat's definition would change too.
- *Recommended: (a).*

**DECISION CR9-18: the diffcheck's globals.**
- (a) **Private vars per unit** (`Var/create`, `:private`): the core's namespace runs beside c2j's in one process, every probe
  called on both, the test file run on each by rebinding the vars' roots.
- (b) The core's namespace installed into the runtime's vars, in a process of its own, its results compared by text (the
  pilot's way).
- *Recommended: (a).* No serialization of values (fns, records, metadata compared as they are).

**DECISION CR9-19: the order of compiled code's checks.**
- (a) **Explicit `obj.cast` where a later argument's code runs:** a receiver (`:non-null`), a reference argument, an invoked fn
  cast before it, as c2j's code (and jrt's) checks; the cast's class the member's, `java.lang.Object` for a member the root
  class declares.
- (b) The checks inside `obj.call` and `core.call-indirect` only: an exception's class differs when two operands are wrong.
- *Recommended: (a).* The diffcheck's probes found (b)'s differences (§21.3).

**DECISION CR9-20: what CR9-9 and CR9-11 leave to the emitter.**
- (a) **Kept as attributes, not acted on by the evaluator:** `:class "ns$name"` (an arity error names it; `(class f)` is the
  evaluator's fn class) and `:once` (a `^:once` fn); `:last-use` (locals clearing) not emitted yet. The AOT emitter (CR9-2 (a))
  makes the classes and clears the locals.
- (b) A class a closure in the evaluator (a proxy per `:class`) and its slots cleared at `:last-use` now.
- *Recommended: (a).* No test of these namespaces observes them; (b) costs the evaluator what the emitter does anyway.

**DECISION CR9-21: Integer, Short, Byte and Float constants.**
- (a) **`core.const {:datum "42" :type "java.lang.Integer"}`**: Clojure's reader reads `42` as a Long, so the box is named.
- (b) A `num.conv` of a long constant.
- *Recommended: (a).* One operation, the value c2j embeds.

**DECISION CR9-22: the pilot's route.**
- (a) **Retired:** coremanaged takes no `unit.clojure`, the `core.fn-ref {:prim ["jvm" ...]}` stopgap, its `JVMStatics`,
  `tools/clojurerun` and `bin/lib/core/clojure-build` removed (coremanaged as before the pilot).
- (b) Kept as a second evaluator of numeric namespaces over si.
- *Recommended: (a)*, as the ruling made CR9-5 (b) the pilot's only.

**DECISION CR9-23: a def's metadata.**
- (a) **Lowered with the def:** its map the second operand of `unit.global-set` (a constant, or built by RT's constructors
  when it holds classes, as `:tag`s do); the unit grows (arbace.math's 48,632 bytes to 233,023, the docstrings).
- (b) Left to the runtime (the var's metadata from c2j's load): the unit could not install a namespace alone.
- *Recommended: (a).*

### 21.5 The main host's runs (x86_64)

arbace/kernel/corejrt.ae, clojure.ae and clojure_check.ae are tools' namespaces, and coremanaged is back to its state before
the pilot, so the executable's records need: the Clojure suite on eval and AOT (`bin/clojure-tests`, `--aot --essential`),
`bin/diffcheck`, `bin/java-check --essential`, `--judge`, `--essential-compiled`, `bin/arbace-go --fixpoint`, programs,
suite-aot-essential and oracle-go, plus `bin/core-kernel clojure-sample` and `managed-sample` on linux-amd64.

### 21.6 The evaluator's Go-forms twin (queue 700, branch cr9-twin-700-1217 from 604d156fa, this host: arm64, light runs)

CR9-14 accepted `arbace/kernel/corejrt.ae` for now and asked for its twin in Go forms next; corejrt.ae stays, the twin's oracle.

- **The package** `go/arbace/corejrt` (`go.arbace.corejrt`, files fn, load, read, run; about 1,660 lines of Go as printed)
  imports `arbace/jrt` and `arbace/lang` and calls them directly: a long is a `*jrt.Long`, a fn a `lang.IFn`, a var a
  `*lang.Var`, RT's and Numbers' members by name (`RT.longCast`, `Numbers.add`, ...), the JDK's and RT's members of
  `obj.call`, `obj.new` and `obj.get` through jrt's member tables (`Method.Info().Invoke`, `Constructor.Info().New`,
  `Field.get`) with `Method.invoke`'s conversions, as corejrt.ae calls them by reflection. It shares coremanaged's shape
  (CR9-1 (a)), not its code past the reader: coremanaged runs over si's machine, the twin over jrt's. The reader is
  coremanaged's, copied (`corejrt/read.ae`, the package cannot import coremanaged's unexported reader); the loader is
  coremanaged's form (694's techniques that apply): a function's frame one allocation with its slots inline up to 6, operands
  as expressions (a slot, the frame up, a frame d up), constants inline (`exLit`, CR9-26), steps returning a signal (next,
  yield, return, continue) instead of corejrt.ae's keywords, `scf.if`'s regions pre-built, `dc.prompt "jvm"` a deferred
  `jrt.Catch`, `dc.wind` a deferred after-region.
- **Closures** (CR9-25): an `obj.closure` is a `Compiler$AOTRestFn` of required arity 0 whose body is the twin's Go struct
  (the clauses and the frame it closes over); the body implements c2j's `AOTF0` to `AOTF20` (a call of n arguments goes to
  the fixed clause of n directly) and `AOTR0` (`doInvoke` of the rest seq: corejrt.ae's `(fn closure [& args])`, its bounded
  count, its fixed clause or else the variadic one, else `ArityException` naming the demunged `:class`). A call
  (`core.call-indirect`) invokes up to 20 arguments by IFn's own arity (CR9-27), more by the 20-and-rest form. The class is
  nil (CR9-25): naming c2j's class would put the twin's fns on compiled code's linked fast path.
- **Load**: `corejrt.Install` (after `RT.init`) interns `arbace.kernel.corejrt-go/load-unit`, `(load-unit TEXT MODE)` giving
  what corejrt.ae's gives (`{:name NS :forms [FN ...] :globals {NAME VAR}}`, mode `:private` or `:install`, a refusal an
  ex-info `corejrt-go: ...` with `{:corejrt/refused true}`); the forms run as corejrt.ae's, each its own frame, its value the
  region's yield.
- **The executable** (CR9-24): `bin/core-kernel corejrt-build [--ensure]` (`bin/lib/core/corejrt-build`) unpacks the pinned
  seed's Go module (`bin/seed --fetch`, `.tmp/core-corejrt/seed`, once a pin), prints the package into it by repr/go
  (`--layout lines`), derives `cmd/corejrtrun` from the seed's `cmd/arbace` (stage 0's main, `corejrt.Install()` called first
  inside `jrt.RunMain`; the build refuses a main whose lines moved), and builds it as bin/seed builds stage 0: TamaGo's go,
  the seed's overlay, `CGO_ENABLED=0`, its image of prepared namespaces made by a first link (`Install` does nothing under
  `ARBACE_PREPARE`: the image is stage 0's namespaces alone), Go's cache private
  (`.tmp/core-corejrt/gocache`). The result `.tmp/core-corejrt/corejrtrun` is stage 0 with the twin. Its key: the package,
  repr/go's printer, the script, `bin/lib/seed-go.bash`, the seed's pin and Go's version; `--ensure` keeps a build at its key.
- **The check** (`arbace.kernel.clojure-check`, `check ROOT NS TEST OUT PIN [--twin] [--bench]`): with `--twin`, run in the
  twin's executable, the unit is also loaded by the twin (its globals private), every probe's outcome compared with
  corejrt.ae's and with c2j's (`diffs-twin.txt`), the test file run on the twin's roots (each test's verdict c2j's), and every
  control also loaded by the twin and required to be found there; `--bench` runs the probes on c2j's roots, corejrt.ae's and
  the twin's, three rounds interleaved, each evaluator's least (`NS/speed.edn`). `bin/core-kernel clojure-sample` builds the
  twin (`corejrt-build --ensure`) and runs the check in it (`ARBACE_HOST_EXE`) with `--twin` by default; `--no-twin` runs
  corejrt.ae alone on the tools' host, `--bench` adds the speed (CR9-28).
- **Tables**: none changed; no dialect's version raised.

**What this host could run.** The twin's executable links jrt and lang, and compiling jrt alone takes more than this host's
8 GiB (Go's compile of jrt stopped at 7.1 GB, GOMAXPROCS=2, `-p 1`), so the build, the twin's proof and its speed are the
main host's (§21.8). Here: the package printed by repr/go and type-checked against the seed's jrt and lang read from source
(`go/types` with bodies of the imports ignored: 0 errors); the derivation of `cmd/corejrtrun` applied to the seed's main;
`clojure-sample --no-twin --bench` (corejrt.ae against c2j's, below, every check as 697 left it).

Speed on this host (arm64, stage 0, 2026-12-17 19:28 UTC, `clojure-sample --no-twin --bench`): the probes of each
namespace run on each evaluator's roots, three rounds interleaved, each one's least.

| namespace | probes | c2j's (ms) | corejrt.ae (ms) | corejrt.ae / c2j's | the twin |
|---|---|---|---|---|---|
| arbace.math | 3,546 | 17.3 | 47.9 | 2.8x | the main host's |
| arbace.string | 9,959 | 196.0 | 378.1 | 1.9x | the main host's |
| arbace.set | 7,520 | 159.4 | 367.8 | 2.3x | the main host's |
| arbace.walk | 2,909 | 47.2 | 150.7 | 3.2x | the main host's |
| cr9.sample | 2,547 | 67.8 (the closure compiler's) | 113.5 | 1.7x | the main host's |

### 21.7 Decisions the twin adds (CR9-24 to CR9-28), not taken: what is built carries the recommended option

**DECISION CR9-24: where the twin's executable comes from.**
- (a) **Stage 0's program plus the twin:** the pinned seed's module with `arbace/corejrt` printed in and stage 0's main
  calling `corejrt.Install` first (`corejrt-build`), the tools' host's runtime and c2j's namespaces exactly (the check
  compares in one process); its first build compiles the runtime (the main host's), later ones take Go's cache.
- (b) Linked into Arbace's own executable (arbace-go's build, G1): every executable carries the twin, the twin the checkout's
  runtime, not the seed's; the gate's build grows a package, and the core's check waits on a whole build.
- (c) Reached through natives (a Java-forms class with `^:native` methods, as CInterp reaches arbace/cinterp): in the main
  executable too, but the package could not import lang (a cycle), so every call would cross a bridge interface.
- *Recommended: (a).* It is the shape managed-build gives managedrun, keyed and private, and stage 0 is already the host the
  reference (c2j's code) runs on; (b) when the twin replaces corejrt.ae in the tools.

**DECISION CR9-25: a closure's class.**
- (a) **`Compiler$AOTRestFn` of required 0 with the twin's body**, the class nil: the shape of corejrt.ae's `(fn [& args])`,
  with c2j's fixed-arity paths for direct calls.
- (b) A Go type of its own implementing `IFn` (a class of jrt's tables made for it).
- (c) The `AOTRestFn` with c2j's class for `:class` (`Compiler_AOT_FnClass`): compiled code would take its linked fast path
  for a body it does not know.
- *Recommended: (a).*

**DECISION CR9-26: constants.**
- (a) **Inline:** a `core.const` read once at load and given to every use (an `exLit`), a name defined twice refused.
- (b) A slot a frame, set each time its block runs (corejrt.ae's).
- *Recommended: (a)*, 694's technique; the lowering's names are the unit's, each defined once.

**DECISION CR9-27: a call's arguments.**
- (a) **Up to 20 by IFn's own arity**, more by the 20-and-rest form (c2j's limit).
- (b) Up to 5, more by `applyTo` (corejrt.ae's).
- *Recommended: (a).* No arity reaches `applyTo`'s seq when c2j's would not.

**DECISION CR9-28: the twin in clojure-sample.**
- (a) **By default:** `clojure-sample` builds the twin (`--ensure`) and runs in it with `--twin`; `--no-twin` for a host that
  cannot build it (this Mac VM, under 8 GiB).
- (b) Opt-in (`--twin`): clojure-sample as before, the twin a separate run.
- *Recommended: (a)*, as managed-sample builds managedrun; the first run on a host compiles the runtime.

### 21.8 The main host's runs for the twin (x86_64)

`bin/core-kernel corejrt-build` (its first build compiles the runtime), then `bin/core-kernel clojure-sample --bench`: every
form, probe and test of arbace.math, string, set and walk and of cr9.sample equal both ways (the twin against corejrt.ae, both
against c2j's), the 18 controls found on the twin, and the speed table's last column. The executable's own records are
unchanged by this branch (the twin is a package of its own executable, the tools' namespaces' change is clojure_check's), so
beside it: the gate's build as 697's runs name it (§21.5), and `clojure-sample` and `managed-sample` on linux-amd64.

### 21.9 Phase 3: the namespaces arbace.core loads, and arbace.test (queue 705, branch cr9-p3-705-1217 from e2418752a, this host: arm64, light runs)

**The order,** from the sources: arbace.core (arbace/core.ae) loads, besides its own files read into arbace.core (core_proxy,
core_bean, core_print, genclass, core_deftype, gvec, core_classes: `in-ns 'arbace.core`, not namespaces of their own), four
namespaces, in this order: `(load "core/protocols")` arbace.core.protocols, `(load "instant")` arbace.instant, `(load "uuid")`
arbace.uuid, `(require '[arbace.java.io :as jio])` arbace.java.io (which requires arbace.string, lowered in phase 2). arbace.test
requires arbace.template (which requires arbace.walk, phase 2), arbace.stacktrace and arbace.string. So: arbace.core.protocols,
arbace.instant, arbace.uuid, arbace.java.io, arbace.template, arbace.stacktrace, arbace.test; one commit each.

**The lowering takes** (arbace.kernel.clojure), beyond phase 2's kinds:
- a def wherever it stands (CR9-29): defonce, defmulti and defprotocol expand to a let or a do whose defs the analyzer puts in a
  `^:once` fn (a top-level let, loop or try is analyzed as a call of one); its var's root set by `unit.global-set` there too;
- `set!` (CR9-30): of a var, `Var.set`; of a host field not final, `obj.set {:member "C/f" :desc}` (a class's, `:static true`),
  the target cast to the field's class before the value's code runs, the value as the field's type, as c2j's emit-assign; a final
  one by Reflector's setters (defprotocol's method builders set `AFunction.__methodImplCache`);
- `case` (CR9-31): the switch's key (`Util.hash` of the value, or a number's `intValue`, shifted and masked, as a long), each
  test's key compared in the switch's order, its check (`Util.equiv`, identity, or the long values) choosing its then or the
  default, the default when no key is the value's (arbace.test's do-report).
- A form it refuses is left out of the unit, its var the runtime's, and recorded in `unit.clojure`'s `:refused` as [INDEX HEAD
  CLASS] (CR9-32): the class the kind not lowered (`case`, `letfn`, `monitor-enter`, `new-instance`, ...) or what cannot be kept
  (`fi-adapt`, `constant`, `reflective-field`). None of the seven namespaces has one.
- A member c2j's code reaches by reflection (CR9-36): a class the program does not register by name (java.net.URLClassLoader's,
  java.sql's), or a method jrt has not in Go (arbace.c2j.emit's `registered?` and `jrt-lacks?`, its scan of go/arbace/jrt), is
  lowered as c2j emits it: `Reflector.invokeInstanceMethodOfClass` (a method resolved), `invokeStaticMethod`, `invokeConstructor`,
  `getStaticField`, `invokeNoArgInstanceMember`; the exceptions are Reflector's, as on c2j's code (arbace.java.io/resource's
  `.getResource` of a loader of a number: c2j's Reflector message, the core's cast's before).

**The evaluators** (corejrt.ae and the twin, go/arbace/corejrt, kept in step): `obj.set` with `:member` (CR9-30); a virtual or
interface `obj.call`'s receiver checked as compiled code checks it (CR9-35): a class's member, a nil receiver at once (phase 2's);
an interface's, the receiver's class first (nil passing), then the arguments' casts, then a nil receiver's NullPointerException
at the call (the diffcheck found it: arbace.core.protocols' IReduceInit coll-reduce of a nil collection and a string raised
NullPointerException on the core, ClassCastException on c2j's code, while arbace.string/split of a nil pattern raises
NullPointerException on both); a
private global (the diffcheck's) named as the runtime's var of its name, not interned (CR9-33); a dynamic one the runtime's var
itself (CR9-37: arbace.test's `*report-counters*`, `*test-out*`, `report`: a binding of the name, by the check or by a test's
expansion, is the one the unit's code reads; the unit's def of it an effect, put back after).

**The diffcheck** (arbace.kernel.clojure-check), for what these namespaces do beyond defining vars:
- **The run** (CR9-33): a unit runs with `*ns*` its namespace, as the load binds it (defprotocol's `intern *ns*`), what it prints
  kept. The runtime's state is taken before and after: a runtime var whose root the run changed (a protocol's methods, interned
  by defprotocol and built by `-reset-methods`), and a method the run added to a runtime multimethod (a defmethod of
  `print-method`), is put back as it was and kept as an effect, a target of its own. A protocol the unit defines takes, after the
  run, the implementations other namespaces' loads add to the runtime's (arbace.core's extensions of IKVReduce, by their fns'
  classes), as their later loads would, its methods built again. What the run printed is reported: defprotocol warns that the
  protocol it defines takes over the runtime's methods, since the private protocol is not the runtime's.
- **Targets:** each var of the unit, each effect, and, as targets of their own, each method of a multimethod (NAME@DISPATCH) and
  each implementation of a protocol (NAME@CLASS#METHOD); a fn or multimethod probed over the grid by its arities (a macro with
  &form and &env nil; a multimethod's by its dispatch's arguments, `method-arglists`; a protocol's by its signature), a value by
  its canonical text. The numbers gensyms and anonymous fns' names carry are numbered by their first appearance in an outcome
  (the process's counter, not the code's).
- **The test files** (CR9-34): one or more pins a namespace; loaded on each side's values (so their macros are the side's),
  then each test run alone through `arbace.test/test-vars` (the namespace's fixtures), or, when the namespace has a
  `test-ns-hook`, the hook with the other tests hidden; each test's verdict the same both ways, each file's sums its pin's record.
  Every value of the unit and every effect is set while a side's tests run (phase 2 set the fns alone). The files a probe makes
  in the working directory (`.tmp/core-clojure/NS/cwd`) are removed before each side's run. A file is renamed as
  bin/clojure-tests renames the suite (arbace.repr.clojure.rename: `clojure/core.clj` as a resource is `arbace/core.ae`, the suite's
  own `clojure.test-clojure.*` kept), read once before any control and through no var of the namespace checked (a control's
  reader made a writer truncated it), from a copy in the namespace's directory; a file of helpers it uses (upstream's
  `clojure.test-helper`, by pin, no tests) loaded first and marked loaded. An object's identity hash in an outcome's text
  (`#object[C 0x1f "C@1f"]`) is left out. A test's :test count is its own and the nested runs' (test-fixtures' test-vars in a
  test): a file's sum its record's.
- **arbace.test's state** (CR9-37): each side's probes run in a namespace made anew (`*ns*`: add-ns-meta and use-fixtures change
  the current namespace's metadata); each probe with `*report-counters*` bound to a fresh ref of the initial counts, what it
  counted part of its outcome, as what it printed to `*test-out*`; a var's root set keeps its macro flag (Var.bindRoot drops
  it); a multimethod's methods the run added are the side's own, not the runtime's put back.
- **The class stack** (CR9-37): a probe whose outcomes are the same once what the stack gives is taken out (a printed trace's
  frames, an #error's, a report's `(FILE.ae:LINE)`, file-position's vector) counts as equal and in the class `stack`, reported
  by target: the core's frames are the evaluator's (corejrt$compile_op...), c2j's compiled code's; the test's own position
  (`NO_SOURCE_FILE:46`) is compared.

The results (2026-12-17, this host, `bin/core-kernel clojure-sample --no-twin`; the twin's run is the main host's):

| namespace | forms (lowered, refused) | vars, effects | targets | probes (grid + extra + test files') | equal | tests, assertions | controls found |
|---|---|---|---|---|---|---|---|
| arbace.core.protocols | 14, 0 | 10, 5 | 34 | 23,745 (23,745 + 0 + 0) | 23,745 | no test file | 3 of 3 |
| arbace.instant | 29, 0 | 23, 6 | 29 | 9,658 (9,372 + 286 + 0) | 9,658 | no test file | 3 of 3 |
| arbace.uuid | 3, 0 | 1, 2 | 3 | 770 (753 + 17 + 0) | 770 | no test file | 3 of 3 |
| arbace.template | 2, 0 | 2, 0 | 2 | 2,365 (1,819 + 546 + 0) | 2,365 | no test file (arbace.test's judge its macro through `are`) | 3 of 3 |
| arbace.stacktrace | 6, 0 | 6, 0 | 6 | 951 (878 + 73 + 0) | 951 | no test file | 3 of 3 |
| arbace.test | 59, 0 | 43, 12 | 59 | 10,165 (9,860 + 305 + 1,022) | 10,130, and 35 class stack | 19 tests, 66 pass (records 14, 58, 0, 0 and 6, 8, 0, 0), each the same | 3 of 3 |
| arbace.java.io | 58, 0 | 22, 6 | 124 | 46,488 (46,052 + 436 + 470) | 46,488 | 15 tests, 115 pass (record 15, 115, 0, 0), each the same | 3 of 3 |

Phase 2's namespaces under the new check (each verdict and control as before; more probes, from the calls the test files make
while they load): arbace.math 3,546, arbace.string 9,964, arbace.set 7,520, arbace.walk 3,077, cr9.sample 2,547, all equal.

The extra probes (a namespace's own values, `extra-probes`): arbace.instant's instants (RFC 3339 texts, valid and not, read by
its three readers and parse-timestamp; Dates, Calendars in three zones and Timestamps with nanoseconds printed by print-method
and print-dup into a fresh writer each, whose text is part of the outcome; the constructors' fields; civil days); arbace.uuid's
UUID texts, valid and not, and UUIDs printed by print-method and print-dup; arbace.java.io's coercible values (paths, file and
http URLs and URIs, Files), its streams, readers and writers made anew (copied from and to, in its options' encodings and buffer
sizes), files made, copied, read and deleted in the working directory, its options; arbace.template's argument vectors (repeated,
a keyword, a list), expressions with nested binding forms, and values in and out of step with them (do-template with an empty
argument vector not: `(partition 0 values)` is endless on both sides); arbace.stacktrace's throwables with causes, ex-data and
stack traces of the check's own elements (a trace made where the probe throws would be the side's), printed whole and to depths.
An instant's
canonical text is its time (and nanoseconds, zone), a UUID's, a file's, a URL's their text.

The controls: arbace.core.protocols: seq-reduce's first made second (366 probes), the first `reduced?` test made a truth test (270),
CollReduce's extension to ASeq made LazySeq's (1,091). arbace.instant: leap-year?'s 400 made 100 (2), print-date's and
print-calendar's roots swapped (2,256), the unit's first quot (print-date's hours) made rem (15). arbace.uuid:
default-uuid-reader's string? made keyword? (15), print-dup's defmethod made print-method's (365: print-dup's method missing),
print-method's text's first part made nil (4). arbace.java.io: as-relative-path's isAbsolute made isHidden (4; test-as-relative-path's
verdict moves), make-reader's calls made make-writer's (70; four tests' verdicts, slurp's among them), the default encoding UTF-8
made UTF-16 (12; test-as-file's). arbace.template: apply-template's zipmap made hash-map (170), the assertion `vector?` made
`sequential?` (72), do-template's partition made partition-all (234). arbace.stacktrace: root-cause's getCause made getMessage
(6), print-trace-element's line made its file (41), print-stack-trace's first made rest (60). arbace.test: report :pass's counter
:pass made :fail (69; every test's verdict, 19), assert-predicate's expansion's :pass made :fail (247; 9), assert-expr thrown?'s
expansion's :pass made :fail (232; can-test-thrown's).

arbace.test's 12 effects: the nine methods its defmethods add to `report` (dynamic, so the runtime's var, CR9-37; its defmulti,
a defonce, keeps the runtime's MultiFn) and the roots its defs give three dynamic vars (the runtime's), each put back after the
run; `assert-expr` and `use-fixtures` are its own multimethods, their methods probed as theirs.
CR9-20's `:last-use` is not emitted (CR9-38).

### 21.10 Decisions phase 3 adds (CR9-29 to CR9-38), not taken: what is built carries the recommended option

**DECISION CR9-29: a def that is not a top-level form.**
- (a) **Lowered where it stands** (`unit.global-set` inside the fn the analyzer makes of a top-level let, loop or try, or in any
  fn): defonce, defmulti and defprotocol lower as the analyzer leaves them; a def in a fn sets its var when the fn runs, as
  compiled code does.
- (b) The analyzer's `^:once` fn around a top-level form unwrapped by the lowering (its body lowered inline), a def in any other fn
  still refused.
- *Recommended: (a).* It is c2j's: a DefExpr anywhere is a var's bindRoot; the private mode collects every `unit.global-set`.

**DECISION CR9-30: set! of a host field.**
- (a) **`obj.set {:member "C/f" :desc}`** (`:static true` for a class's field), the managed dialect's write with a host member as
  `obj.get` reads one (obj version 3); a final field by Reflector's setters, as c2j sets it.
- (b) Reflector's `setInstanceField` and `setStaticField` always: no table change, but every write by name at run time, and
  their exceptions are not compiled code's.
- *Recommended: (a).*

**DECISION CR9-31: case.**
- (a) **A chain of `scf.if`s over the switch's key** (c2j's emit-case: the key computed once, each test key compared in order,
  its check, the default lowered once per arm that can fall to it): no table change.
- (b) A switch operation (`scf.switch` with a region per key and a default): one dispatch, but a new operation in the tables and
  in both evaluators.
- (c) Refused and counted.
- *Recommended: (a) now*; (b) when the emitter (CR9-2 (a)) wants a jump table.

**DECISION CR9-32: a refused form.**
- (a) **Left out and recorded:** `unit.clojure`'s `:refused [[INDEX HEAD CLASS] ...]` (unit version 5), its var the runtime's,
  the namespace's other forms lowered and checked; the check prints the count by class.
- (b) The namespace refused whole (phase 2's).
- *Recommended: (a).*

**DECISION CR9-33: what the diffcheck compares beyond a namespace's vars.**
- (a) **The run's effects on the runtime, captured and put back:** `*ns*` bound as the load binds it, the runtime's var roots and
  multimethods' methods taken before and after the run, each change a target; multimethods and protocols probed method by
  method; a protocol the unit defines given other namespaces' implementations; private vars named as the runtime's (not
  interned); gensyms' numbers renumbered in outcomes.
- (b) The core's namespace installed (`:install`) in a process of its own, compared with c2j's by text: no capture, but no
  values (fns, records) compared as they are (CR9-18 (b)).
- *Recommended: (a).*

**DECISION CR9-34: the test files.**
- (a) **Loaded on each side's values, each test through test-vars or the namespace's test-ns-hook:** the side's macros expand the
  file (arbace.test's and arbace.template's are judged by the verdicts), fixtures and hooks as Clojure runs them.
- (b) Phase 2's: loaded once on c2j's values, each test by test-var alone (no fixtures, no hook).
- *Recommended: (a).*

**DECISION CR9-35: the receiver's checks in `obj.call` and `obj.set`.**
- (a) **As compiled code checks:** a class's member (`:virtual`), a nil receiver first (phase 2's); an interface's
  (`:interface`) and a field's write, the receiver's class (a cast, nil passing), the arguments' (the value's) casts, then a nil
  receiver's NullPointerException at the call.
- (b) Phase 2's for both: a nil receiver first.
- *Recommended: (a).* The diffcheck found (b)'s difference for an interface (above); c2j's Go code calls an interface's method
  after its arguments are converted, a class's through its receiver checked first.

**DECISION CR9-36: a member compiled code reaches by reflection.**
- (a) **Lowered as c2j emits it:** the lowering asks c2j's own tests (`registered?`, `jrt-lacks?`) and lowers such a call, field
  or constructor as a call of Reflector's (no table change); the core's code does what c2j's does, its exceptions Reflector's.
- (b) A direct `obj.call`/`obj.get`/`obj.new` always (phase 2's): the core's evaluators reach the member themselves; the
  exceptions differ where c2j's falls back (the diffcheck's 380 differences of arbace.java.io/resource).
- (c) A flag on the op (`:reflective true`) that the evaluators read: the unit keeps the member, the evaluators choose; a table
  change, and the evaluators would need c2j's tests at run time.
- *Recommended: (a)* while c2j is the reference; (b) once the core's own back end (CR9-2) is, since registration and jrt's
  coverage are c2j's limits, not the language's.

**DECISION CR9-37: arbace.test's dynamic state and the stack it reads.**
- (a) **A dynamic global the runtime's var, the stack a class:** in the private mode a dynamic var is the runtime's own (both
  evaluators), so the check's and a test's bindings reach the unit's code; each side's probes in a fresh namespace, the report
  counters bound per probe and compared; outcomes that differ only in what the stack gives counted as class `stack` (35 of
  arbace.test's probes), the rest compared byte for byte.
- (b) Private dynamic vars, the check binding both the runtime's and the unit's: needs the unit's vars in every binding a test's
  expansion makes, which expands to the runtime's names.
- (c) The stack's differences left as failures, or corejrt made to push frames named as compiled code's (its fns' classes and the
  unit's `:line`s): exact, but the evaluator's frames are not compiled code's until the core has a back end of its own (CR9-2).
- *Recommended: (a).*

**DECISION CR9-38: CR9-20's `:last-use`.**
- (a) **Not emitted:** arbace.test's seqs (all-ns, ns-interns, a namespace's tests) are small; its runs and the test files held
  within the probes' limits (`ulimit -v` 8 GiB, GOMEMLIMIT) on both evaluators, no retention found.
- (b) Emitted for a local whose last use passes a lazy seq on (the head released), as CR9-20 (a) proposes.
- *Recommended: (a) now*; (b) with the first namespace whose run holds a seq's head (CR9-20 stays open).

### 21.11 The main host's runs for phase 3 (x86_64)

corejrt.ae, clojure.ae and clojure_check.ae are tools' namespaces and the twin's package changed (obj.set, the receiver's checks,
private vars' names, dynamic globals the runtime's), so: the twin's build (`bin/core-kernel corejrt-build`) and `bin/core-kernel clojure-sample --bench` (every
namespace on the twin and corejrt.ae against c2j's, the controls on the twin); the gate's build as §21.5 names it (the Clojure suite
on eval and AOT, `bin/diffcheck`, the java-check family, the fixpoint, programs, suite-aot-essential, oracle-go); `clojure-sample`
and `managed-sample` on linux-amd64.

### 21.12 Closures made in loops (queue 712, branch cr9-loopclo-712-1217 from 269ddabff, this host: arm64, light runs)

- **The finding** (queue 709, §24.3): corejrt.ae's `obj.closure` kept the live frame as its clause's parent. A function's frame
  holds every value of its body, one slot each, and a loop's block arguments are slots of that frame which each
  `scf.continue` writes again; so a closure made in a loop read the loop's later values: `(loop [i 0 acc []] (if (< i 3)
  (recur (inc i) (conj acc (fn [] i))) (mapv #(%) acc)))` gave [3 3 3], not [0 1 2]. doseq's and for's chunked loops, and a
  fn's recur to its parameters (a loop around its body), the same. None of the twelve namespaces' probes met it: their
  closures made in a loop (lazy-seq's thunks in `for`) leave the loop at once.
- **The rule** (CR9-39 (b)): a closure's captures are the values at its making. Inside a loop of its function (an
  `scf.loop`'s region, the regions inline in it included; known at load) the closure closes over a copy of the frame
  (`aclone`; the twin a new frame of the same slots, `stClosure`'s `cp`); elsewhere over the live frame, whose slots are each
  written once a call before the closure can read them, so the two are the same values there and nothing is copied. A
  closure's own name is its `:self` argument, not a slot. The Java forms' lambdas keep CR9b-18's copy at every making.
- **letfn** (CR9-40 (a)), refused until now: each local a cell (`place.cell :unassigned`, the managed dialect's, as Scheme's
  letrec), its uses `place.cell-get`, each fn made in order and written into its cell (`place.cell-set`), then the body; the
  fns reach each other through the cells, which every copy of the frame shares, as compiled code's fns have their fields set
  after all are made (LetFnExpr). Both evaluators run the three operations (a one-element array; the twin's `cell`), never a
  value the unit's code sees. No namespace of the twelve has a letfn: their units are as they were.
- **The probes** (`arbace.kernel.clojure-check`'s `loop-forms`): seven forms, each a fn of g, lowered in the namespace checked
  (one unit of seven forms, `loops.core`) and run on each side with g calling one of the namespace's targets on the loop's
  variable (`loop-targets`: arbace.math/sqrt, arbace.string/join, arbace.set/union, arbace.walk/stringify-keys,
  cr9.sample/count-down, arbace.core.protocols/seq-reduce, arbace.instant/leap-year?, arbace.uuid/default-uuid-reader,
  arbace.java.io/as-relative-path, arbace.template/apply-template, arbace.stacktrace/root-cause, arbace.test/function?), the
  side's own value: loop/recur over its variable; a fn's recur to its parameters; doseq building fns; for of two bindings
  building fns; a letfn in a loop, its two fns mutually recursive and over the loop's variable; a closure over an outer let
  the loop shadows; a fn made by a fn made in a loop. The reference: the forms evaluated by the closure compiler over c2j's
  target (CR9-41 (a)). In every namespace of the twelve, 7 of 7 equal (`loops.txt`).
- **The control live-frame**: load-unit's mode `:live-frame` (`:private`, the closure over the live frame, as before this
  queue; both evaluators), or `ARBACE_CORE_CONTROL=live-frame` whatever the mode (java-check's controls' variable; it makes
  the Java lambdas' captures the live frame too). In every namespace 7 of 7 loop probes differ (found); at java-check's core
  level t03213 moves (its runnables made in a loop print `r3 r3 r3`, the golden file `r0 r1 r2`), the Java lambda in a loop
  the jls 8 already carry (no other probe added for Java).
- **CR7's evaluator** (coremanaged, si's route): not affected. A Scheme probe (named let and do capturing their variable, a
  named let in a procedure returning its closures, letrec's mutual references in a loop, a set! after the capture) gives si's
  output on managedrun: Scheme's loops are calls (si's expansion: a named let a letrec'd procedure, each turn a call and a
  frame of its own), coremanaged has no `scf.loop`, and a frame taken over by its own tail call is never one a closure holds
  (frameSafe). Nothing changed there.
- **The cost** (corejrt.ae, `--bench --no-twin`, least of 3 interleaved rounds, before as the control live-frame): cr9.sample
  127.3 ms before and after, arbace.string 2014 → 2041 ms, arbace.walk 680 → 685 ms, arbace.core.protocols 990 → 1002 ms
  (within the rounds' noise: c2j's own time moved as much); a loop making one closure a turn, 200,000 turns: 1315 → 1291-1341
  ms with a small frame, 4132 → 4238-4317 ms with 40 more values in it (2 to 4%).
- **The proof** (2026-12-17, this host, stage 0, `taskset -c 0-3`, GOMAXPROCS 2): `bin/core-kernel clojure-sample --no-twin`,
  the twelve namespaces 0 failed, each 7 of 7 loop probes equal and the control found (21:47:03-21:49:25Z); check, enc, units,
  control, scheme-sample, managed-sample, bound, bound-sample, wasm-sample, ocaml-sample all 0 failed (21:46:35-21:49:28Z);
  java-check's core level 8 of 8 (21:41:32Z), under the control 7 of 8 (t03213); the twin printed by repr/go and type-checked
  against the seed's jrt and lang, 0 errors (21:50:15Z). The tables are unchanged (enc's SHA-256s as recorded): no dialect's version moves.
- **The main host's runs** (x86_64): the twin's build (`bin/core-kernel corejrt-build`) and `bin/core-kernel clojure-sample`
  with the twin (its loop probes and its control live-frame, `--bench`), and the gate's build as §21.11 names it.

### 21.13 Decisions queue 712 adds (CR9-39 to CR9-41), not taken: what is built carries the recommended option

**DECISION CR9-39: what a closure captures.**
- (a) A copy of the frame at every closure's making (CR9b-18's rule for the Java lambdas): one rule for both crops; a copy
  where none is needed (outside loops), its cost the frame's size each time.
- (b) **A copy only inside a loop of the closure's function, the live frame elsewhere** (decided at load): the same values as
  (a), since outside a loop each slot is written once a call before any closure reads it; nothing copied outside loops.
- (c) Explicit captures: the closure's operands the values its regions use (CR7-M2's "what its regions use"), a frame of
  their own: exact and the least memory held (compiled Clojure's closures hold only their free locals, not a whole frame), but
  a change to `obj.closure`'s form and both crops' lowerings (CR9b-18 (c)).
- (d) A frame of its own for each turn of a loop (the block arguments in a new frame): changes every loop's frame layout and
  costs a frame a turn whether a closure is made or not.
- *Recommended: (b) now*; (c) with CR9b-18 (c), when the frames' retention matters (CR9-20's `:last-use` the same concern).

**DECISION CR9-40: letfn.**
- (a) **Cells** (`place.cell :unassigned`, `place.cell-get`, `place.cell-set`, the managed dialect's operations Scheme's
  letrec uses): the fns' mutual references shared whatever the capture rule; a read per use of a letfn local.
- (b) One `obj.closure` of several fns (a group, each fn a clause set): no cell, but a new form of `obj.closure`.
- (c) Refused, as before (none of the twelve namespaces has a letfn): leaves CR9-39 unexercised on mutual references.
- *Recommended: (a).*

**DECISION CR9-41: the loop probes' reference.**
- (a) **The closure compiler's eval of the forms in the namespace, over c2j's target:** no build here (c2j's namespaces are
  stage 0's); the forms' code is the closure compiler's, the namespace's code c2j's.
- (b) The forms in the namespaces' sources, c2j-compiled: needs a stage 0 built from them (the main host's).
- *Recommended: (a)*; (b) if the forms move into a namespace c2j compiles.

### 21.14 Phase 4: the rest of Clojure's namespaces (queue 733, branch cr9-phase4-733-1218 from 0304f56c0, this host: arm64, light runs)

After phase 2's four and phase 3's seven, the vendored namespaces left, one a commit, smallest and likeliest first, each by
`bin/core-kernel clojure-sample NS` as phase 3 judges one: the unit lowered and judged, its probes (the grid, the extra ones,
the test files' calls) equal to c2j's compiled namespace (stage 0 holds every one of them compiled: each `require` a few ms),
its upstream test files (clojure/clojure 98d735fab, by pin `test/core/clojure/NAME-test.pin`, the record test/arbace-go-results.edn's)
each test's verdict the same on both sides, the seven loop-closure forms (§21.12) over one of its targets and the control
live-frame, and three controls of its own, each found and each moving a test's verdict where there is a test file.

| namespace | forms (lowered, refused) | vars, effects | targets | probes (grid + extra + test files') | equal | tests, assertions | loop probes | controls found |
|---|---|---|---|---|---|---|---|---|
| arbace.data | 14, 0 | 9, 2 | 21 | 5,056 (4,957 + 0 + 99) | 5,056 | 1 test, 17 pass (record 1, 17, 0, 0), the same | 7 of 7, live-frame found | 3 of 3 |
| arbace.zip | 29, 0 | 28, 0 | 28 | 6,029 (4,973 + 1,056 + 0) | 6,029 | no test file (upstream's clojure_zip.clj has no test) | 7 of 7, live-frame found | 3 of 3 |
| arbace.edn | 2, 0 | 2, 0 | 2 | 1,315 (785 + 530 + 0) | 1,315 | no test file (upstream's edn.clj is generative, test.generative's) | 7 of 7, live-frame found | 3 of 3 |
| arbace.datafy | 4, 0 | 3, 2 | 11 | 1,069 (1,009 + 60 + 0) | 1,069 | no test file upstream | 7 of 7, live-frame found | 3 of 3 |
| arbace.core.reducers | 27, 3 (new-instance: reducer, folder, deftype Cat) | 25, 1 | 30 | 17,940 (14,608 + 0 + 3,332) | 17,940 | 8 tests, 18 pass (record 9, 19, 0, 0 less test-closed-over-clearing, left out: class retention), the same | 7 of 7, live-frame found | 3 of 3 |
| arbace.repl | 15, 2 (reflective-field: source-fn, pst) | 15, 0 | 15 | 525 (437 + 88 + 0) | 525 | 7 tests, 22 pass (record 7, 22, 0, 0), the same | 7 of 7, live-frame found | 3 of 3 |
| arbace.xml | 16, 0 | 16, 0 | 16 | 1,269 (1,217 + 52 + 0) | 1,269 | not run here: upstream's clojure_xml.clj (1 test) parses, class host-lacks | 7 of 7, live-frame found | 3 of 3 |
| arbace.test.tap | 12, 0 | 7, 5 | 12 | 451 (373 + 78 + 0) | 451 | no test file (upstream's tap.clj tests clojure.core's tap>) | 7 of 7, live-frame found | 3 of 3 |
| arbace.test.junit | 28, 0 | 20, 8 | 28 | 4,999 (4,832 + 167 + 0) | 3,677, and 1,322 class stack | no test file upstream | 7 of 7, live-frame found | 3 of 3 |
| arbace.reflect (with reflect/java.ae, loaded) | 24, 5 (new-instance: defrecord Constructor, Method, Field; deftype JavaReflector, AsmReflector) | 21, 3 | 28 | 3,612 (3,420 + 192 + 0) | 3,612 | not run here: upstream's reflect.clj imports the suite's Java class reflector.IBar$Factory, class host-lacks | 7 of 7, live-frame found | 3 of 3 |
| arbace.inspector | 27, 0 | 13, 0 | 26 | 2,257 (2,126 + 131 + 0) | 2,257 | no test file upstream | 7 of 7, live-frame found | 3 of 3 |
| arbace.spec.gen.alpha | 21, 1 (monitor-enter: dynaload's locking) | 61, 0 | 61 | 1,819 (1,819 + 0 + 0) | 1,819 | no test file upstream | 7 of 7, live-frame found (5 of 7 differ) | 3 of 3 |

- **arbace.data** (its target `diff` in the loop probes): the two protocols' extensions (`extend` of nil and Object,
  `extend-protocol` of Set, List, Map) are the run's effects on its own protocols, probed implementation by implementation
  (NAME@CLASS#METHOD). Its controls: the Set diff's set/difference made set/intersection (147 probes), an array's equality
  partition :sequential made :atom (1), diff-associative's merge made conj (401); each moves diff-test's verdict.
- **arbace.zip** (its target `vector-zip`): the grid's values are no locations, so its extra probes (`zip-probes`) are every
  location `next` reaches in six trees of the three zippers, the end's too, made by c2j's constructors (a location's metadata
  holds its zipper's fns, which each side's navigation calls): each navigation over each, each edit with a node, a vector or a
  fn. Its controls: down's and up's roots swapped (241), a path's first :l made :r (20), next's test of the end marker :end made
  :done (6).
- **arbace.edn** (its target `read-string`): its extra probes (`edn-probes`) are 39 texts, valid and not (tags known, unknown
  and namespaced, reader conditionals, `#=`, discards, numbers past a long, the end of the text), read by read-string and by read
  over a fresh PushbackReader, without options and with each of six option maps (an :eof value, a tag's reader, a default).
  `read` of no argument reads `*in*`: each probe now runs with `*in*` an empty reader of its own (CR9-42), never the process's
  stdin. Its controls: read-string's default options {:eof nil} made {:eof :eof} (1), read's {} made {:eof nil} (2: no
  exception at the end), read-string of nil: nil made "" (20).
- **arbace.datafy** (its target `datafy`): its `extend-protocol` of arbace.core.protocols' Datafiable (Throwable, IRef,
  Namespace, Class) is an effect on the runtime's protocol, put back after the run, each implementation probed. Its extra probes
  (`datafy-probes`): throwables with data and causes (their traces set by the check), references of each kind, a namespace made
  for the probes and arbace.edn's, classes (reflected through arbace.reflect, which it requires at run time), each datafied;
  nav over collections, keys and values. Its controls: the metadata key ::obj made ::object (8), an IRef's deref made identity
  (31), sortmap's sorted-map made hash-map (10).
- **arbace.core.reducers** (its target `reduce`): three forms refused, class `new-instance` (reducer's and folder's reify, the
  deftype Cat: CR9-9's classes are not lowered yet); their vars stay the runtime's (c2j's), so the core's map, filter, take, ...
  hand their closures to c2j's reify, which calls them. A reducible is no collection: its text is now its class and what it
  reduces to (`into []`, CR9-45), so the probes see the core's transformers at work. Upstream's reducers.clj needs
  test.generative and data.generators, which the tools' host lacks: the check gives them as stubs (CR9-43). Its
  test-closed-over-clearing is left out by name on both sides, class `retention` (CR9-44): it reduces `(range 1e8)`, a
  Range that keeps its chunks, through r/map; the core's xf closure keeps r/map's frame, its `coll` (CR9-39 (b): the live frame
  outside a loop), so the range's head stays reachable while the reduction runs: 490 MB more than c2j's live at the peak over
  8e6 elements (a GC'd sample every 2e6), the check out of memory at 1e8 (6 GiB). The recorder of the test files' calls now
  keys an argument whose text throws (test-mapcat-obeys-reduced's lazy seq) by its identity. Its controls: reduce's
  java.util.Map test made java.util.List (3,340 probes; 3 tests), mapcat's reduced? test of a value made a truth test (7;
  test-mapcat), take's counter (atom n) made (volatile! n) (191; test-mapcat-obeys-reduced).
- **arbace.repl** (its target `demunge`): source-fn and pst refused, class `reflective-field` (a field c2j reaches by
  reflection: `.source` of a CompilerException, `.-line`); their vars stay the runtime's. The diffcheck found that a quoted
  constant lost its metadata: special-doc-map's quoted lists keep the reader's `{:line :column}` in compiled code, and the
  core's `core.const` printed none; a constant is now printed with its metadata (CR9-46), so the units of every namespace
  with a quoted list carry it. Upstream's repl.clj (by pin, with test-helper and its sample namespace repl/example.clj, a pin
  of no tests) needs: arbace.pprint loaded (test-doc expands `(doc clojure.pprint)`, a namespace's doc only when loaded; the
  check's `test-requires`), and the sample namespace loaded as a source on the path (`NS/path`, `-p`; the check's
  `test-resources`), so that source-fn reads `foo`'s source as the suite's does. Its extra probes (`repl-probes`): special
  forms' and namespaces' docs, printed; fn class names demunged; stack elements as text; CompilerExceptions' and others' root
  causes; apropos and dir-fn over names and patterns. find-doc walks `all-ns`, whose order moves as namespaces come and go (a
  test run makes some: test-dynamic-ns): its printed blocks are compared as a set (CR9-47). Its controls: doc's special names
  `{catch try}` made `{catch do}` (1; test-doc), apropos' string match contains made contentEquals (9; test-apropos), dir's
  expansion's println made print (32; test-dir).
- **arbace.xml** (its target `emit-element`): the tools' host has no `javax.xml.parsers` (stage 0's build: "SAXParserFactory.newInstance
  is not in the Go build"), so every parse raises that UnsupportedOperationException on both sides, equal but empty: the
  content handler's proxy, parse and the safe parser's features are lowered and loaded but not exercised here, and upstream's
  clojure_xml.clj (CLJ-2611, 1 test, 1 pass on the suite's build, which has the parsers) errs on both sides: no pin, class
  `host-lacks`; the main host's suite judges it. A var declared and never bound (`*stack*`, `*current*`, `*state*`, `*sb*`)
  is now unbound on the core's side as on c2j's (the check read the runtime var's raw root, an Unbound object). Its extra
  probes (`xml-probes`): eleven documents parsed both ways, elements and strings emitted (plain maps: a struct map made by one
  side's `element` is no struct of the other's). Its controls: emit-element's println of a string made print (18), (name (:tag
  e)) made (str (:tag e)) (58), an attribute's opening quote =' made =" (4).
- **arbace.test.tap** (its target `print-tap-plan`): `tap-report` is a dynamic multimethod, so the runtime's var (CR9-37);
  its five methods are the run's effects, each probed with arbace.test's reports (`report-maps`: each type, a throwable's
  trace the check's own) as `[data]` (`method-arglists`), and with what it counts. Its controls: print-tap-pass's "ok" made
  "OK" (72), print-diagnostics' `(= :pass (:type data))` made `:fail` (8: a passing report whose actual value is a
  throwable), print-tap-diagnostic's split at \n made at a space (196).
- **arbace.test.junit** (its target `package-class`): its fns `set!` and read `*depth*` and `*var-context*`, which
  with-junit-output binds; each probe now runs with the bindings its namespace's macro makes (`probe-bindings-of`, the
  runtime's dynamic vars, made anew each probe), so they print rather than fail. `junit-report`'s eight methods are effects,
  probed with `report-maps`. message-el prints `at: FILE:LINE` from `file-position 5`, a frame of the stack the probe runs on
  (the evaluator's on the core): 1,322 probes are equal once it is taken out, class `stack` (CR9-37's, the pattern added).
  Its controls: escape-xml-map's entities lt and gt swapped (17), package-class's lastIndexOf made indexOf (38; c2j reaches
  it by reflection, CR9-36, so the method's name is a Reflector call's constant), test-name's reverse made seq (2).
- **arbace.reflect** (its target `field-descriptor->class-symbol`): its source ends in `(load "reflect/java")`; the lowering
  now reads a loaded file's forms into the namespace's unit after the load form, which is a setup form (CR9-48), as is
  `import`. The diffcheck found that analysis itself changed the runtime: defprotocol's `gen-interface` defined a new
  interface `arbace.reflect.Reflector` in place of c2j's, which c2j's JavaReflector implements, so the core's `do-reflect`
  found no implementation (107 probes); and analysing a deftype or defrecord, even one then refused, defined its class anew.
  Now gen-interface gives the compiled interface of the name during the lowering, and a deftype or defrecord is refused
  before it is analysed (CR9-49): the classes stay c2j's. arbace.core.reducers had the same two (its CollFold interface, the
  deftype Cat), masked: fold of c2j's folder fell to CollFold's extension to Object, whose result is the same; it stays 0
  failed with its counts. Upstream's reflect.clj imports `reflector.IBar$Factory`, a Java class of the suite's build: not
  pinned here, class `host-lacks`. Its extra probes (`reflect-probes`): typerefs of each kind reflected with and without
  ancestors, descriptors and internal names converted, flags parsed in each context. Its controls: typename of a symbol, `<>`
  made `()` (1), access-flag's contexts made symbols (38), descriptor-class-name's I made long (5: case's default, its copy
  for a key past the last test, CR9-31).
- **arbace.inspector** (its target `collection-tag`): the tools' host has no Swing (JFrame's constructor "is not in the Go
  build"): inspect, inspect-tree and inspect-table raise the same UnsupportedOperationException on both sides, the proxies
  of TreeModel and AbstractTableModel are made but not shown. Its multimethods are the unit's own (none dynamic), each method
  probed (`method-arglists`); its extra probes (`inspector-probes`): map entries, maps, sets, seqs, vectors, Java collections
  and atoms by tag, leaf, child and count. Its controls: collection-tag's :entry made :seq (9), is-leaf :seqable's false made
  true (53), atom?'s coll? made seq? (41).
- **arbace.spec.gen.alpha** (its target `quick-check`): dynaload is refused, class `monitor-enter` (its `locking`), so it
  stays c2j's. Its generators load test.check, which the tools' host lacks: every generator's probe is the same
  FileNotFoundException on both sides, so the grid judges the unit's own code around them (the refs' delays, the macros'
  expansions: `delay`, `lazy-combinators`, `lazy-prims`). The loop probes' target throws whatever its argument, so the control
  live-frame moves 5 of the 7 (loop-recur's and doseq's outcomes do not show the loop's variable). Its controls:
  quick-check-ref's namespace made clojure.test.chek (32), for-all*-ref's made clojure.test.check.propertys (32), the delay
  macro's expansion's delay-impl made delay-impl2 (32).

**The namespaces not brought on in this phase, classed** (each loads in the tools' host, compiled by c2j; the lowering's
refusals as `bin/core-kernel`'s lowering reports them):
- **arbace.pprint** (with its seven loaded files, CR9-48): lowered and judged, a unit of 2.0 MB; refused: definterface
  PrettyFlush (class `import`, its ImportExpr), five deftypes (`new-instance`, CR9-49). The lowering refused justify-clauses
  (cl_format.ae) as "a local outside its scope": a loop's inits were lowered all in the loop's outer scope, while Clojure's are
  sequential (its `pad-only` reads the loop's `strs`); they are now lowered in order, each local bound to its init's value
  for the inits after it, as let's are. Its probes are not run: the grid's arguments make c2j's own parse-lb-options (a
  private fn) allocate without end, out of memory at 6 GiB in 14 s; class `grid-diverges`. Owed (a phase 4b): arguments of
  pprint's own for its private parsers (cl-format's directives, pretty-writer's state), its test files (pprint.clj and the
  files it loads, 58 tests, 474 pass on the suite).
- **arbace.spec.alpha**: the lowering stops (no refusal): analysing its reify at line 968, `if-let`'s macroexpansion fails
  its spec check ("did not conform to spec"), though the form is well formed: analysing spec.alpha's own earlier forms
  changes the spec machinery the macroexpansion runs on; class `analysis-state`, to be found in 4b.
  **arbace.core.specs.alpha** and **arbace.spec.test.alpha** lower (spec.test.alpha with two `monitor-enter`) but register
  specs in spec.alpha's registry, an atom's contents the run's capture does not put back (CR9-33 captures var roots and
  multimethods); class `registry-state`, after spec.alpha.
- **arbace.main**, **arbace.core.server**, **arbace.java.shell**, **arbace.java.process**, **arbace.java.browse**,
  **arbace.java.javadoc** lower (main with two `reflective-field`, server with a `monitor-enter`, process with three
  `new-instance`), but their fns act outside the process: main's options exit it (`System/exit`), the server opens sockets,
  shell and process start processes, browse and javadoc a browser. The grid would call them with any argument: class
  `outside-effects` (CR9-50).
- **arbace.java.api** is no Clojure: its loaded file is a Java forms class (`defclass Clojure`), its one form refused at its
  import; the Java forms are CR9b's.
- arbace/core_*.ae, gvec.ae and genclass.ae are arbace.core's own files (`in-ns 'arbace.core`), not namespaces of their own.

### 21.15 Decisions phase 4 adds (CR9-42 on), not taken: what is built carries the recommended option

**DECISION CR9-42: what a probe reads from `*in*`.**
- (a) **An empty reader of its own** (a `LineNumberingPushbackReader` over ""), bound for each probe as `*out*` and `*err*` are:
  a read of `*in*` (arbace.edn/read of no argument, a repl's reader) ends at once, the same on both sides, whatever the run's
  stdin (a terminal, a pipe, the gate's).
- (b) The process's stdin: a probe could block on a terminal or consume a pipe's input meant for another, and its outcome
  depends on how the check was started.
- *Recommended: (a).* No outcome of the twelve earlier namespaces moves (none reads `*in*`).

**DECISION CR9-43: a test file's libraries the tools' host lacks (test.generative, data.generators).**
- (a) **Stubs of the check's own:** `defspec` defines nothing and a generator is a fn no deftest calls; a spec is no deftest
  (the suite runs the specs in a phase of their own) and a record counts deftests, so the file's deftests run as upstream's.
- (b) The libraries' jars by pin, translated by repr/clojure as bin/clojure-tests does, and loaded: the specs' namespaces whole,
  a fetch and a translation for each check.
- (c) The test file left out (the grid alone judges the namespace).
- *Recommended: (a)*; (b) if a spec is ever to be judged per side.

**DECISION CR9-44: a test the core cannot pass for a reason of its own, known and measured.**
- (a) **Left out by name on both sides, with its class** (the pin's `:left-out {NAME {:class :record}}`; the record's sums
  less its record): reducers' test-closed-over-clearing, class `retention`, the first namespace whose run needs a closure to
  hold less than its frame (CR9-20's and CR9-38's open (b), CR9-39 (c)).
- (b) Explicit captures now (CR9-39 (c): a closure holds the values its regions use, not its maker's frame), in corejrt.ae and
  the twin: the test would pass; a change to both evaluators and the twin's build (the main host's), beyond this phase.
- (c) Run as it is: the check dies out of memory, every other verdict of the namespace lost with it.
- *Recommended: (a) now*; (b) as its own queue, which takes the test back.

**DECISION CR9-45: a reducible's text.**
- (a) **Its class and what it reduces to** (`into []` of it; an exception's text when the reduction throws): a reducer or
  folder (an object implementing `CollReduce` itself, never a collection) is judged by what it does.
- (b) Its class alone (phase 3's `:else`): every reducers transformer's probe equal whatever its closure does (the controls on
  take and mapcat found nothing).
- *Recommended: (a).* No earlier namespace's outcome holds such an object.

**DECISION CR9-46: a constant's metadata.**
- (a) **Printed with it** (`*print-meta*`; read back with it, its text the same printed again): a quoted list's `{:line
  :column}` and any `^{...}` of a quoted form are the constant's, as compiled code's constant keeps them (emitValue's
  withMeta).
- (b) Dropped (phases 2 and 3): equal by `=`, but a probe that sees metadata (special-doc-map's lists) differs from c2j's.
- *Recommended: (a).* The twelve earlier namespaces' probes stay equal with it (their units change where they quote a list).

**DECISION CR9-47: a probe whose output's order is the runtime's.**
- (a) **Compared as a set of its printed blocks** (arbace.repl/find-doc: its order `all-ns`'s, a table whose order moves as a
  test run adds namespaces; the numbers of gensyms taken out of each block), every other probe byte for byte.
- (b) Byte for byte: equal on the main run (the two sides' outcomes taken back to back), but a control's outcomes, taken after
  test runs, differ by order alone: a control "found" by noise.
- (c) find-doc left out of the probes.
- *Recommended: (a).*

**DECISION CR9-48: a namespace's loaded files, and import.**
- (a) **Read into the namespace's unit:** a top-level `(load "PATH" ...)` is a setup form (not lowered, recorded in
  `:setup`), the forms of its files following it, read in the namespace (PATH relative to its directory), as the closure
  compiler's load evaluates them there; `import` a setup form as `ns` and `require` are (CR9-16): the runtime's namespace
  has c2j's imports.
- (b) The load lowered as a call of `arbace.core/load`: the core's run would load the files through the closure compiler,
  redefining c2j's vars of the namespace in the runtime, the reference changed under the check.
- (c) The namespace refused: arbace.reflect and arbace.pprint (seven files) left out.
- *Recommended: (a).*

**DECISION CR9-49: what analysis may define.**
- (a) **Nothing c2j has already:** during the lowering `gen-interface` (defprotocol's, definterface's) gives the class of
  its name when it exists, and a top-level deftype or defrecord is refused before analysis (class `new-instance`, CR9-9's
  classes not lowered yet), so the runtime's classes stay c2j's for the unit's code and for c2j's.
- (b) As before: analysis defines a new interface or class of the name, which every lookup by name then finds; the core's
  protocol dispatch misses c2j's implementations (arbace.reflect's 107 probes).
- (c) Each check in a fresh process, the lowering in another: the classes are still the runtime's anew in the check.
- *Recommended: (a)*, until deftype and reify lower (CR9-9), when the unit defines its classes itself.

**DECISION CR9-50: a namespace whose fns act outside the process.**
- (a) **Not on the grid:** brought on with probes of their own only (no grid for those targets): commands of the check's own
  in its working directory, a server on port 0 stopped by the probe, main's options that return (no exit), no browser;
  arbace.main, arbace.core.server, arbace.java.shell, arbace.java.process, arbace.java.browse and arbace.java.javadoc wait for
  that (a phase 4b).
- (b) The grid as for the others: the check's process would exit at main's help option, and start processes and sockets
  from arbitrary arguments.
- (c) Refused as namespaces, left to the suite's tests on the main host.
- *Recommended: (a).*


## 22. CR11: the crops onto the core; Wasm's round trip (slice 1, queue 701) and evaluator (slice 2, queue 702)

CR11 (doc/core/PLAN.md §5; the brief reports/698-cr11-brief.md; CR11-1..16 ruled (a), the user 2026-12-17) moves the other
crops onto the core one at a time, each machine kept as its oracle: Wasm, then OCaml, Go, Python and Haskell. Each crop's first
slice is the round trip (CR11-3 (a)): the machine's own resolved IR (CR11-2 (a)) lowered into core units, printed, read back,
checked and lifted back to the IR, the input's bytes equal, so the crop's eval and AOT verdicts hold by construction (CR7-S2
(a)). The second slice is the evaluator, a twin over the crop's machine (CR11-4 (a)).

Built on branch cr11-wasm-701-1217 from 604d156fa (the core line's tip: CR6's flat dialect, CR7's managed and control
dialects, CR8's boundary, CR9's phase 2, 694's evaluator speed), this host (arm64, stage 0, light runs).

### 22.1 The lowering (`arbace.kernel.wasm`)

The input is wai's module forms (doc/wasm/SPEC.md §2-§3): the items repr/wasm reads from a binary or a text module, and a
binary module's layer (§5). One core unit a module, header `{:source {:crop :wasm :module ID}}`, ID the testsuite's case id
(`testsuite/PATH#K`, as `bin/repr-wasm wast` names it). Each item is one top-level operation, in the module's order:

| item | operation | attributes, regions |
|---|---|---|
| `wasm/func` | `core.func` | `:index`, `:decl` (the item's map: `:type`, `:locals`, the names); one region, its entry block's arguments the parameters (typed), its operations the body, its `scf.yield` the values left; `:type (fn [PARAMS] [RESULTS])` |
| `wasm/memory` | `flat.memory` (new) | `:index`, `:decl` |
| `wasm/table` | `obj.array-new` | `:index`, `:decl`; its initializer a region |
| `wasm/global` | `place.cell` | `:index`, `:decl`; its initializer a region |
| `wasm/import`, `wasm/export` | `unit.import`, `unit.export` (new) | `:module :name :kind :index :desc`; `:name :kind :index` |
| `wasm/start` | `unit.init` | `:func` |
| `wasm/elem` | `core.const` | `:elem`, `:mode` (the item's map, its offset `:region` and its expressions their count); a region each |
| `wasm/data` | `flat.data` | `:data`, `:mode`, `:bytes` (hex); its offset a region |
| `wasm/type`, `wasm/rec`, `wasm/tag`, `wasm/custom`, `wasm/names`, `wasm/datacount`; the layer | `unit.wasm` (new) | `:item` the form; `:layer` the layer, the unit's last operation |

**Values.** Every instruction is one operation, typed as the validator types it (arbace.wasm.valid's check_instr and its
operand stack, through `valid/context` and `valid/func-context`): its operands the values it pops, its results the values it
pushes, `:type (fn [INS] [OUTS])` the instruction's types (a reference `(ref null H)`, an unknown type in unreachable code
`bot`). In unreachable code (the stack's unknown bottom) an operation's operands are the values the stack holds. A
structured instruction's operands are its parameters (and `if`'s condition, last); its regions' entry blocks take them as
arguments, so a region uses no value from outside it. A function's locals are places: `place.get`/`place.set {:local I}`,
locals 0..N-1 the parameters, bound from the entry block's arguments. Linear memory (`flat.*`) and GC's objects (`obj.*`)
share the unit with no boundary between them (CR11-15 (a)).

### 22.2 The instruction table

`arbace.kernel.wasm/classify` maps each of ops.ae's instructions and the legacy `rethrow` (568) to an operation and the
attributes that say which instruction it is; the immediates are attributes of their own keys (`imm-keys`: `:local :global
:table :memory :data :elem :func :exn :depth :typeidx :src :field :count :align :offset :lane :lanes :depths :else :heap :ref
:value :bits :hex :types :cast-from :cast-to`). The lift inverts the table; `bin/core-kernel wasm-sample` checks it is one to one.

| Wasm | core | which |
|---|---|---|
| `iNN.const`, `fNN.const` (`:bits`, a float's bit pattern: the kernel's data has no floats), `v128.const` (`:hex`), `ref.null` (`:heap`) | `core.const` | `:ty`; `:null true` |
| `iNN.add` ... `shr_u`, `div`/`rem` | `num.int` | `:ty :op :signed`; `:msg` eval.ml's trap messages (CR11-11 (a)) |
| `add128`, `sub128`, `mul_wide_s/u` | `num.int` | two results |
| `clz ctz popcnt rotl rotr` | `num.bits` (new) | `:ty :op` |
| `fNN.add sub mul div` | `num.float` | `:ty :op` |
| `fNN.abs neg ceil floor trunc nearest sqrt min max copysign` | `num.math` (new) | `:ty :op` |
| `eqz`, comparisons | `num.cmp` | `:ty :pred :signed` |
| conversions, `extendN_s` | `num.conv` | `:ty :op :from :signed` (`:op :sext :width`); `trunc`'s `:msg` |
| SIMD | `num.vector` (new) | `:shape :op` (`:lane`, `:lanes`) |
| loads, stores (`v128`'s too) | `flat.load`, `flat.store` | `:ty :size :signed` (`v128`: `:op`); the memarg `:align :offset :memory` |
| `memory.fill copy init` | `flat.copy` | `:fill true`, `:from :data` |
| `memory.size`, `memory.grow`, `data.drop`, `table.grow`, `elem.drop` | `core.fn-ref {:prim ["wasm" NAME]}` and `core.call-indirect {:via :prim}` | CR11-6 (a): one crop's heads (flat/grow: Wasm alone, INVENTORY §9) |
| atomics, `wait`, `notify`, `atomic.fence` | `conc.atomic` (new) | `:op :ty :size :rmw` |
| `unreachable`; `nop`, `drop`; `select` | `core.trap {:msg "unreachable"}`; `core.nop` (`:discard true`); `core.select` (new) | |
| `block`, `loop`, `if` | `scf.block` (new), `scf.loop`, `scf.if` | `:bt` the block type; `if`'s else region when the form has one |
| `br`, `br_if` | `scf.break`, to a loop's label `scf.continue` | `:depth`, `:if true` |
| `br_table`, `br_on_null`, `br_on_non_null`, `br_on_cast(_fail)`, `br_on_cast_desc_eq(_fail)` | `scf.break` | `:switch true :depths :else`; `:on` |
| `return`; `call`, `return_call`; `call_indirect`, `call_ref` (and `return_`) | `core.return`; `core.call`; `core.call-indirect` | `:tail true`; `:via :table` or `:ref` |
| `local.*`; `global.*` | `place.get`, `place.set` (`:tee true`); `unit.global-get/-set` | |
| `table.get set size fill copy init` | `obj.array-get/-set/-len`, `obj.array-copy` (new) | `:of :table` |
| `struct.*`, `array.*`, `ref.get_desc` | `obj.new`, `obj.get`, `obj.set`, `obj.array-*` | `:default`, `:desc`, `:fill`, `:from`, `:signed` |
| `ref.is_null`, `ref.test`; `ref.cast`, `ref.as_non_null`; `ref.eq`; `ref.func` | `obj.is`; `obj.cast`; `obj.eq`; `core.fn-ref` | `:ref` the reference type |
| `ref.i31`, `i31.get_s/u` | `obj.box` (new) | `:box :i31`, `:unbox :i31 :signed` |
| `any.convert_extern`, `extern.convert_any` | `bound.handle` | `:to :any`, `:to :extern` (CRS6's host handle) |
| `throw`, `throw_ref`, `rethrow` | `dc.abort {:tag "wasm"}` | `:exn`, `:exnref true`, `:rethrow true` |
| `try_table`; legacy `try` | `dc.prompt {:tag "wasm"}` | `:catches`; `:handlers` (a region each) or `:delegate` |

**New operations** (CR11-5 (a), `test/core/cr11.edn`, each with its crops' count from INVENTORY §9): `unit.import` (12),
`unit.export` (6), `flat.memory` (3), `num.bits` (10), `num.math` (12), `num.vector` (9), `core.select` (12), `scf.block` (8),
`obj.box` (4), `obj.array-copy` (6), `conc.atomic` (12), and `unit.wasm`, the crop's unit-level holder as `unit.scheme` and
`unit.clojure` are. The table is one of arbace.kernel.enc's `def-tables-own` and arbace.kernel.control's `tables`. The dialects
whose definitions it changed are raised once each (the after-tag rehearsal's rule): core 3, flat 3, num 4, obj 3, scf 4, unit
5, and conc 1 (new); the boundary programs' keys regenerated (`bin/core-kernel bound-gen`: their declarations' keys name the
dialects' versions).

### 22.3 The judge

A module is read (`bin/repr-wasm wast`'s module cases: a module command, the modules of `assert_unlinkable`,
`assert_uninstantiable`, `assert_trap` and `assert_exception`; under the script's validation profile, doc/wasm/SPEC.md §9.1),
validated, its input bytes taken (a binary module's own, which repr/wasm must print back from its forms and layer; a text
module's canonical encoding), lowered, printed, and the text judged:

1. read back with no problem, printed again to the same bytes;
2. every operation defined by a table of the core (flat, cstruct, managed, control, cr11, bound);
3. the control checker's unit problems (§19.2);
4. CR11-15's worlds: no flat operation (`flat.*`, `conc.atomic`) whose type names a reference;
5. lifted (every operand defined in its region before its use; each region ending with its `scf.yield`; each operation an
   instruction of the table) to the module's forms, its layer the input's;
6. the lifted module encoded: the input's bytes;
7. (the controls' units, not made by the lowering) the unit is its lift's lowering, printed: a changed `:type`, a value's name
   or an operation's order is caught.

A module that is not judged is **refused** and counted by class: `not-read` (repr/wasm does not read it), `invalid` (the
validator rejects it: the lowering types each instruction by it), `input-bytes` (repr/wasm does not print it back), `lower`
(the lowering throws). A refusal is no failure; a failure is any step above.

**The sample and the controls** (`bin/core-kernel wasm-sample`): test/core/kernel/wasm-sample.wast's five modules (MVP code,
memory, tables and segments, the primitives, floats with a NaN and an infinity, unreachable code; GC's structs, arrays and
i31; exceptions; SIMD; a binary module with a padded LEB128 and a name section, so a layer), the first one's unit
test/core/kernel/wasm-sample.core byte for byte, and 13 controls, each refused by the step it names: a lowering that drops an
operation (its value then undefined), one that drops an operation of no result, one that changes a type (`:ty` i64); in the
unit, an operation's `:type` changed, an operation's line removed, an operation no table defines, an operand defined nowhere,
a flat store of a reference type (CR11-15), a memarg's offset changed, a region's `scf.yield` removed, a space added; the
input's bytes changed; the binary module's layer dropped.

### 22.4 As built, and the light proof (2026-12-17, this host)

- `bin/core-kernel wasm-sample`: 22 judged, 0 failed (the table's 568 instructions one to one, the sample byte for byte, the 5
  modules, the 13 controls).
- `bin/core-kernel wasm --step 3` (every third script of the 293, the root's then proposals/, legacy/ and custom/: 98
  scripts): **1,129 modules, 1,129 equal byte for byte, 0 failed, 0 refused**; 32,074 operations; 16.1 s, peak RSS 1.08 GB
  (GOMEMLIMIT 2GiB, GOMAXPROCS 2). `--step 10`: 30 scripts, 214 modules, all equal, 7.8 s, 1.05 GB.
- The core's checks after it: check, enc, units, control, scheme-sample, managed-sample, bound (after bound-gen),
  bound-sample, clojure-sample.

**The main host's runs:** the whole testsuite, `bin/core-kernel wasm --record` (writes test/core/kernel/wasm-results.edn:
the modules, the passes, the refusals by class, the failures' ids), and `bin/core-kernel wasm-sample`; then the gate's
records the touched paths key (the wasm crop's, since arbace/wasm/valid.ae gained `context` and `func-context`, a refactor
with no change of verdict: `bin/repr-wasm wast` and `bin/wai check`'s validator rows).

**The gate step, designed, not added** (CR11-3 (a): the crop's fragment test/gate/crops/wasm.edn, `:full`). Its memory from
the measurement above (one module at a time, 1.08 GB at most) with GOMEMLIMIT's 2 GiB:

```clojure
{:name core-wasm :mem-gib 2 :phase :full :cmd "bin/core-kernel wasm-sample && bin/core-kernel wasm"
 :hosts [:stage0] :never-loads [arbace.j2g] :pins ["test/wasm/corpora.edn"]
 :inputs [:lib-tools :tools :wasm "bin/core-kernel" "arbace/kernel.ae" "arbace/kernel/wasm.ae" "arbace/kernel/control.ae"
          "test/core/kernel/wasm-sample.wast" "test/core/kernel/wasm-sample.core" "test/core/kernel/wasm-results.edn"
          "test/core/flat.edn" "test/core/cstruct.edn" "test/core/managed.edn" "test/core/control.edn" "test/core/bound.edn"
          "test/core/cr11.edn"]
 :summary ["^core.wasm|^   FAIL|^   ok   control|^   (refused|fail) " 40]}
```

Its time: the third measured here took 16 s, so the whole testsuite about a minute here (ESTIMATED; the main host's run
measures it).

### 22.5 Decisions slice 1 adds (CR11-W1 to CR11-W9), not taken: what is built carries the recommended option

**DECISION CR11-W1: the lowering's values.**
- (a) **SSA typed by the validator:** an instruction one operation, its operands the values it pops, its results those it
  pushes, its `:type` the instruction's; in unreachable code the operands the stack holds.
- (b) A stack-explicit lowering: the operations in order with no operands, the stack implicit (a renaming; nothing for the
  core to check, nothing for the evaluator to run on).
- (c) The stack as places (`place.set`/`place.get` per slot): every value through a place.
- *Recommended: (a).* The validator already computes every type; the evaluator (slice 2) and CR12's back end read SSA.

**DECISION CR11-W2: where the new operations are defined.**
- (a) **A table of their own, test/core/cr11.edn**, one of enc's `def-tables-own`: it moves only the dialects it defines
  operations of.
- (b) Into flat.edn and managed.edn: flat.edn's definitions are checked against ci's loader's kinds (`c-sample`), and every
  flat or managed operation would sit beside the C or Scheme ones it has nothing to do with.
- *Recommended: (a).*

**DECISION CR11-W3: the instructions of Wasm alone (`memory.size`, `memory.grow`, `table.grow`, `data.drop`, `elem.drop`).**
- (a) **Calls of wai's primitives** (CR11-6 (a)): `core.fn-ref {:prim ["wasm" NAME]}` with its immediates, and
  `core.call-indirect {:via :prim}`.
- (b) Operations (`flat.grow`, `flat.size`, `unit.drop`), listed for the user as carrying semantics a call would hide.
- *Recommended: (a)* by CR11-5's count (flat/grow: Wasm alone); (b) if CR12's back end wants to inline memory.size.

**DECISION CR11-W4: the items with no operation of the core.**
- (a) **`unit.wasm` holding the item's form** (types, recursive groups, tags, custom sections, names, the data count), and the
  binary's layer, as `unit.scheme` and `unit.clojure` hold their crops' units.
- (b) Types into the type dialect now (`type-alias-def`s of `(dialect-type "type" "fn" ...)`, struct and array types),
  tags as `obj.class`.
- *Recommended: (a)* for slice 1; (b) with slice 2, when the evaluator reads them.

**DECISION CR11-W5: what "the input's bytes" are.**
- (a) **A binary module's own bytes (its layer kept in the unit); a text module's canonical encoding** (repr/wasm's
  cross-format judge), the forms equal too.
- (b) Also the canonical text (`print-items`) equal: implied by the forms.
- *Recommended: (a).*

**DECISION CR11-W6: which modules.**
- (a) **`bin/repr-wasm wast`'s module cases** (a module command, the modules of `assert_unlinkable`, `assert_uninstantiable`,
  `assert_trap`, `assert_exception`), each refusal classed.
- (b) Also the modules of `assert_invalid`, lowered as far as they type, a class of their own: no instruction past the first
  invalid one has a type.
- *Recommended: (a).* An invalid module is not a module of the crop's records.

**DECISION CR11-W7: branches to a loop.**
- (a) **`br` and `br_if` to a loop's label `scf.continue`, other branches `scf.break`, all by `:depth`** (br_table's and
  br_on_*'s targets may mix blocks and loops).
- (b) Every branch `scf.break`, the label's kind implied.
- *Recommended: (a)*, the brief's table.

**DECISION CR11-W8: the type check.**
- (a) **The canonical check** (a unit must be its lift's lowering, printed), the region-scoped operand check and CR11-15's.
- (b) Also a per-operand check (each operand's producer's type a subtype of its user's): Wasm's subtyping in the core.
- *Recommended: (a)* now, (b) with slice 2.

**DECISION CR11-W9: versions.**
- (a) **Each dialect whose definitions a commit changes raised once** (core 3, flat 3, num 4, obj 3, scf 4, unit 5, conc 1),
  however many operations it gained.
- (b) A version per operation added.
- *Recommended: (a)*: the rule is "any change of a dialect's recorded SHA bumps its version", once per recorded SHA.

### 22.6 Slice 2: the evaluator, a twin over wai's machine (queue 702)

Built on branch cr11-wasm2-702-1217 from 3ea89d2f2 (slice 1's tip), this host (arm64, stage 0, light runs, CPUs 0-3).

**What it is** (CR11-3 (a), CR11-4 (a)). `go/arbace/corewasm` (forms, `go/arbace/corewasm.ae`) reads a unit slice 1 lowered
(§22.2), loads each `core.func` into steps (Go closures over wai's value stack) and registers them as the module's functions,
keyed by the module's bytes' SHA-256, through `wai.RegisterAOT`: the registry w2g's AOT programs use. `bin/lib/core/wasm-build`
builds the package into wai's light driver (`bin/wai light`'s printed module, the package printed beside it, a file importing
it): `.tmp/core-wasm/waicore`, kept while its key holds (the package's forms, wai's driver key, repr/go, the script, Go's
version). The driver then runs a script's commands as wai's own driver does. Its stores, instances, linking, constant
expressions (globals', elements' and data's initialisers), host functions, spectest and the assertions' comparisons stay
wai's. Every Wasm function of a registered module is evaluated from its unit. wai's AOT check turns a function the evaluator
left to the interpreter into the command's failure `w2g: N calls on the interpreter`.

wai gains a small surface for it, `go/arbace/wai/twin.ae`: `Machine.ExecCode` (a code run as a frame with no call of its
own), `Machine.ExnRef`, `HeapCode`, `HExactBit`, `Machine.IndirectTarget` (call_indirect's table lookup and its three traps),
`Machine.RefTarget` (call_ref's null trap). Nothing in wai's machine changes. Its records' verdicts stay, but its key moves
(the main host's runs).

**The frame.** A function's locals sit at the frame pointer, as wai's interpreter puts them. Its SSA values follow in slots
from `max(locals, results)`, one slot a value. A callee's arguments are written past the frame, where wai's `X_run` takes
them. The function's results go to the frame's base, as wai's `OpReturn` puts them. A step returns `next`, `ret`, `thrown`,
`tailc` (a tail call handed to wai's trampoline, `X_tailTo`), or a branch depth. Each structured operation (`scf.block`,
`scf.loop`, `scf.if`, `dc.prompt`) consumes one level: a break moves its values to the target's slots, resolved at load time.

**The operations.** The evaluator itself runs the control flow (`scf.*`, `scf.break` with `:on` `:nonzero`, `:table`,
`:null`, `:non-null`, `:cast`, `:cast-fail`, `:cast-desc`, `:cast-desc-fail`; `scf.continue`; `core.return`), the exceptions
(`dc.prompt` with try_table's catches and the legacy handlers, `dc.abort` for throw, throw_ref, rethrow and delegate), calls
(`core.call`, `core.call-indirect` `:via :table`, `:ref`, `:prim`, and their tail forms), locals and globals (`place.get`,
`place.set`, `unit.global-get/set`), constants, `core.select`, `core.nop`, `core.trap`, integer arithmetic and comparisons (`num.int`,
`num.cmp` on i32 and i64), conversions (`num.conv`: wrap, extend, trunc) and the integer and float loads and stores
(`flat.load`, `flat.store`). The trapping ones raise their `:msg` (CR11-11 (a)): `num.int`'s div and rem
`[zero overflow]`, `num.conv`'s trunc `[overflow nan]`, `core.trap`'s. Every other operation (floats, SIMD, the GC
dialect's, the tables', bulk memory's, atomics) is a **leaf**: the instruction slice 1's table names it
(`go/arbace/corewasm/table.ae`, written by `bin/core-kernel wasm-twin-table` from `arbace.kernel.wasm`'s instruction
table: an operation and its attributes, the immediates and `:msg` aside, give an instruction), built once with its
immediates and run as a one-instruction code by wai's machine. Its traps are therefore wai's library's.

**Refusals.** A unit the evaluator cannot load (an operation, a branch target or an arity it does not take; none in the
slices below) is not registered. Its module's functions then stay on wai's interpreter, so its commands fail `w2g: ...`. The
judge counts them as refused, in the load's class (`core.log`).

**The verbs.**
- `bin/core-kernel wasm --run [--only LIST] [--step N] [--from K] [--record]`: the scripts planned as `bin/wai check` plans
  them; every module lowered (`arbace.kernel.wasm lower-list`, an invalid module refused by the validator first); the script
  run on the evaluator and on wai's driver, alternating, under the same CPU pin; every row judged against wai's record
  test/wasm/eval-results.edn as equal, different (unrecorded, or another verdict) or refused, by class. Also: the recorded
  rows not run, the rows equal to wai's run here, and the time on both sides. `--record` (the whole testsuite) writes
  test/core/kernel/wasm-run-results.edn: the counts, the refused rows and the times. A whole run is then judged against it: a
  refused row it does not name fails.
- `bin/core-kernel wasm-run-sample`: table.ae is the generator's text; test/core/kernel/wasm-run-sample.wast (4 modules: the
  numerics and their traps, a factorial, a loop, br_table, exhaustion, memory, globals, SIMD, select, call_indirect,
  return_call, try_table, an uncaught exception, GC struct and array, a null trap; 42 assertions) passes on the evaluator and
  on wai, every row; the 13 controls of test/core/kernel/wasm-run-controls.txt (a unit's text changed by a regex) each make
  their named row fail; test/core/kernel/wasm-run-speed.wast (fib 30, a 20M-iteration sum, a sieve, a float sum) is timed on
  both.
- The controls: a trap message changed (integer divide by zero); trunc's two messages swapped; unreachable's message
  changed; a sub's operands swapped; an op changed (add to sub); a local's index changed; a constant changed; br_table's
  depths changed; a load's offset changed; a lane changed (a leaf: the fallback's immediates); select's operands swapped;
  a tail callee's constant changed; the evaluator withheld (no unit registered: the AOT check fails the row).

**Measured (dev exe and the forms' build alike; the judge against test/wasm/eval-results.edn; times summed per script, CPUs
0-3, GOMAXPROCS 2):**

| slice | scripts | modules lowered | assertions (testsuite, msg) | equal | different | refused | evaluator / wai |
|---|---|---|---|---|---|---|---|
| `--step 10` | 30 | 214 of 726 | 10,219 (9,769, 450) | 10,219 | 0 | 0 | 0.52 / 0.31 s (1.70x) |
| `--step 3` | 98 | 1,129 of 2,038 | 17,861 (17,376, 485) | 17,861 | 0 | 0 | 0.95 / 0.58 s (1.64x) |
| `--step 5 --from 1` | 59 | 1,399 of 2,023 | 15,775 (15,474, 301) | 15,775 | 0 | 0 | 0.27 / 0.19 s (1.44x) |
| `--step 7 --from 2` | 42 | 571 of 1,109 | 13,032 (12,192, 840) | 13,032 | 0 | 0 | 0.32 / 0.24 s (1.33x) |
| control flow and exceptions (24 scripts: legacy/, try_table, throw, throw_ref, tag, the calls, br_on_*, block, loop, struct, array, ref_cast, linking) | 24 | 347 of 694 | 1,459 (1,202, 257) | 1,459 | 0 | 0 | 0.28 / 0.20 s (1.41x) |
| the speed script | 1 | 1 | 5 | 5 | 0 | 0 | 0.78 / 0.65 s (1.20x) |

The modules not lowered are those of `assert_invalid` and `assert_malformed` (no command runs them) and slice 1's refusals.
`--step 5 --from 1` first refused 134 rows (br_on_cast_desc_eq's `:on :cast-desc`, a branch the evaluator did not take); with
it taken, all were equal. The heaviest script of the testsuite here, skip-stack-guard-page.wast (exhaustion at wai's depth
limit), takes 0.45 s against 0.21 s (2.17x). Every slice is inside CR11-16 (a)'s stated factor 3.

**The main host's runs:** `bin/core-kernel wasm --run --record` (the whole testsuite: test/core/kernel/wasm-run-results.edn,
its time); `bin/core-kernel wasm-run-sample`; the records wai's key moves with `go/arbace/wai/twin.ae` (`bin/wai check`,
`bin/wai check --aot`; nothing in their verdicts changes). The gate step §22.4 designed gains the slice's verb and inputs:

```clojure
{:name core-wasm :mem-gib 2 :phase :full
 :cmd "bin/core-kernel wasm-sample && bin/core-kernel wasm && bin/core-kernel wasm-run-sample && bin/core-kernel wasm --run"
 :hosts [:stage0] :never-loads [arbace.j2g] :pins ["test/wasm/corpora.edn"]
 :inputs [:lib-tools :tools :wasm "bin/core-kernel" "bin/lib/core/wasm-run" "bin/lib/core/wasm-build" "arbace/kernel.ae"
          "arbace/kernel/wasm.ae" "arbace/kernel/control.ae" "go/arbace/corewasm.ae" "go/arbace/corewasm/"
          "test/core/kernel/wasm-sample.wast" "test/core/kernel/wasm-sample.core" "test/core/kernel/wasm-results.edn"
          "test/core/kernel/wasm-run-sample.wast" "test/core/kernel/wasm-run-controls.txt"
          "test/core/kernel/wasm-run-speed.wast" "test/core/kernel/wasm-run-results.edn" "test/core/flat.edn"
          "test/core/cstruct.edn" "test/core/managed.edn" "test/core/control.edn" "test/core/bound.edn" "test/core/cr11.edn"]
 :summary ["^core.wasm|^   FAIL|^   ok   control|^   (refused|fail|different) " 40]}
```

**No new operations, no version changes.** The slice adds no operation and changes no table of test/core/, so no dialect's
recorded SHA moves (CR11-5's rule and CR11-W9 untouched).

### 22.7 Decisions slice 2 adds (CR11-W10 to CR11-W17), not taken: what is built carries the recommended option

**DECISION CR11-W10: where the evaluator lives.**
- (a) **A package of its own, go/arbace/corewasm, registered through w2g's AOT registry**, with a small exported surface in
  wai (twin.ae) and nothing of wai's machine changed; built into wai's light driver by its own script.
- (b) Inside wai (an evaluator mode of the machine): fewer exports, but wai's records' key and its code move with every
  change of the twin.
- (c) On the core's own evaluator (go/arbace/coreflat's), with wai's store as a boundary: the twin would not be over wai's
  machine (CR11-4 (a) names wai's).
- *Recommended: (a).*

**DECISION CR11-W11: which operations the evaluator runs itself.**
- (a) **The control, calls, exceptions, locals, globals, integer arithmetic, comparisons, conversions and loads and stores
  itself; every other operation a leaf: its instruction run by wai's machine** as a one-instruction code (§22.6).
- (b) Every operation natively: the floats' NaN canonicalisation, SIMD's 200-odd lanes ops, the GC dialect's casts and
  subtyping duplicated from wai, each a place to differ.
- (c) Every leaf through wai, the control too: no evaluator left.
- *Recommended: (a).* What the core says (structure, values, traps by `:msg`) is the evaluator's; what is Wasm's library is
  wai's, as CR11-6 (a) makes memory.grow a primitive. The table that maps an operation back to its instruction is slice 1's,
  generated and checked.

**DECISION CR11-W12: which traps the evaluator raises.**
- (a) **The ones slice 1 lowers with `:msg` (div and rem, trunc, unreachable) by their `:msg`; call_indirect's and
  call_ref's by wai's surface (their messages wai's); a leaf's by wai's library.**
- (b) Every trap through `:msg`: slice 1 would mark the loads' out-of-bounds, the casts', the null dereferences', the
  tables' (a lowering change, versions moved).
- *Recommended: (a)* now; (b) when CR12's back end runs the loads itself.

**DECISION CR11-W13: branches to a loop.**
- (a) **`scf.continue` must target a loop; a plain `scf.break` to a loop's label is refused (slice 1 never emits one);
  br_table's and br_on_*'s targets follow the label's kind** (CR11-W7 (a)).
- (b) Every branch to a loop's label taken as a continue, whatever its head.
- *Recommended: (a):* the unit says what it means, and a lowering mistake shows as a refusal.

**DECISION CR11-W14: constant expressions.**
- (a) **wai's instantiation**, as w2g's AOT programs do: a global's, an element's and a data segment's initialiser are
  instantiation, not functions.
- (b) The evaluator's: slice 1 would lower each initialiser as a function of its own.
- *Recommended: (a).*

**DECISION CR11-W15: a unit the evaluator cannot run.**
- (a) **Not registered: its commands fail through wai's AOT check, the judge counting them as refused by the load's
  class.** A refusal never passes silently on wai's interpreter.
- (b) Fall back to wai's interpreter per function: the verdict right, the evaluator not tested.
- *Recommended: (a).*

**DECISION CR11-W16: the speed.**
- (a) **CR11-16 (a)'s stated factor: 3 against wai's interpreter, per slice and on the speed script**, measured alternately
  under the same CPU pin: 1.20x to 1.70x here; 2.17x on the exhaustion script, whose time is 20,000 frames' set-up.
- (b) A factor of 2: the exhaustion script exceeds it.
- *Recommended: (a).*

**DECISION CR11-W17: the record.**
- (a) **test/core/kernel/wasm-run-results.edn written by the main host's whole run (`--record`): the counts, the refused rows
  and the times**; a whole run is judged against wai's record row by row and against it for refusals.
- (b) No record of its own: wai's alone, every refusal a failure.
- *Recommended: (a)*, as slice 1's wasm-results.edn.

## 23. CR11: OCaml's round trip (slice 1, queue 703)

OCaml is CR11's second crop (CR11-1 (a)). Its first slice is the round trip (CR11-3 (a)) of oi's Lambda forms (CR11-2 (a):
the machine's own resolved IR): each compilation unit's Lambda lowered into one core unit, printed, read back, checked and
lifted back to the Lambda, whose forms must equal the input's and whose printed text must be the input's bytes. oi and o2j read
the same Lambda, so their verdicts hold by construction (CR7-S2 (a)). Built on branch cr11-ocaml-703-1217 from 3ea89d2f2 (§22's
tip), this host (arm64, stage 0, light runs).

### 23.1 The input and the unit (`arbace.kernel.ocaml`)

The input is a Lambda dump as doc/ocaml/SPEC.md §11.2 defines it, `(ocaml/lambda (lambda-program MODULE SIZE [REQUIRED...]
CODE) META)`, as oi runs it: the native typer's simplified translation (arbace.repr.ocaml.typer `lambda --simplify`, TY18),
for the stdlib and lib/testing the library `bin/oi stdlib` builds (.tmp/oi/lib/, .tmp/oi/testlib/), for a program the dump
`bin/oi run-native` makes. One core unit a dump, header `{:source {:crop :ocaml :unit ID}}`: the type alias `any` (as §19.6's),
then one `unit.ocaml` operation (new) whose attributes are the program's `:module :size :required :meta` and whose region is
CODE, ending with its `scf.yield`.

**Regions and values.** A node in value position is lowered to the operations that compute it, appended to the current block,
and the SSA value that is its result; a node in tail position of a region continues it. A binding (`let`, `mutlet`, `letrec`)
and a sequence's first part are statements: they take the values computed before them, and the rest of the block is their
body, so the chains of lets a module's initialisation is (hundreds deep) stay at one depth. The same nodes in value position
(an argument, a test) are an `scf.scope` whose region holds them. A raise and a static raise end their region (a
terminator, no `scf.yield`); in value position likewise in an `scf.scope`. A variable is an SSA value: a function's parameter
its region's block argument, a let's the binding's result, a try's exception, a static catch's variables and a for's counter
block arguments of their regions; a mutable variable and a letrec's function are cells. Every Lambda identifier, value kind
and kind of let is kept as an attribute (`:name`, `:vk`, `:let`, `:params`, `:vars`), so the lift writes the input's names
back.

| Lambda | core | attributes, regions |
|---|---|---|
| `(var ID)` | the variable's value (no operation); a letrec's function `place.cell-get` of its cell; a mutable variable read as `var` `place.cell-get {:var true}` | |
| `(mutvar ID)`, `(assign ID L)` | `place.cell-get`, `place.cell-set` of its cell | |
| `(const C)` | `core.const` | `(int N)` `:value N`, `(char N)` `:value N :char true`, any other (floats, boxed integers, strings, blocks of constants) `:datum C`, the constant's form |
| `(apply F [A...])` | `core.call-indirect [F A...]` | `:apply :curried` (CR11-7); the arguments evaluated right to left, then the function (ocamlc's order) |
| `(function KIND [[ID VK]...] VK BODY)` | `obj.closure` | `:apply :curried :clauses [[N false]] :params [[ID VK]...] :ret VK` (`:tupled true` for `:tupled`); one region, its block arguments the parameters, ending with `core.return` |
| `(let K VK ID DEF BODY)` | `scf.scope [DEF]` with no region, the rest of the block BODY | `:let K :vk VK :name ID` |
| `(mutlet VK ID DEF BODY)` | `place.cell [DEF]`, the rest of the block BODY | `:mutlet true :vk VK :name ID` |
| `(letrec [[ID FN]...] BODY)` | N `place.cell {:unassigned true :rec true :name ID}` (the first `:letrec N`), each FN then `place.cell-set {:init I}`, the rest of the block BODY (§18.4's order) | |
| `(sequence A B)` | A, then `core.nop [A] {:discard true}` (§22's drop), the rest of the block B | |
| `(ifthenelse C T F)` | `scf.if [C] {:truth :ocaml}` | two regions |
| `(switch L NC [[N L]...] NB [[N L]...] FAIL)` | `scf.switch [L] {:on :ocaml}` (managed: new in cr11.edn, managed.edn's since queue 713, §24.6) | `:numconsts :consts [N...] :numblocks :blocks [N...]`, `:default true` (`:fail true` before scf 7); a region a case, the fail last |
| `(stringswitch L [[S L]...] D)` | `scf.switch [L] {:on :string}` | `:cases [[S]...]` (`[S...]` before scf 7), `:default true` |
| `(staticcatch B [N [[ID VK]...]] H)`, `(staticraise N [A...])` | `scf.block {:label N :vars [...]}` (two regions: the body; the handler, its block arguments the variables), `scf.break [A...] {:label N}` | `:exit N` before scf 7 (§24.6) |
| `(trywith B ID H)` | `dc.prompt {:tag "ocaml" :name ID}`, its handler region's argument the exception (CR9-7's) | |
| `(prim "raise" [E])`, `reraise`, `raise_notrace` | `dc.abort [E] {:tag "ocaml" :raise :raise}` (`:reraise`, `:raise_notrace`) | |
| `(while C B)` | `scf.loop {:while true}` | two regions, the test and the body |
| `(for ID LO HI DIR B)` | `scf.loop [LO HI] {:for :to :name ID}` (`:downto`) | one region, its block argument the counter |
| `(send K M O [A...])` | `obj.send [O M A...] {:kind K}` (new) | |
| `(event L LOC?)` | `:loc [:event LOC?]` on the operation whose value is L's; an `scf.scope` around L when there is none (a variable) | CRS13: a location |
| `(ifused ID L)` | `scf.scope {:ifused ID}` around L | |
| `(prim NAME [A...])` | §23.2 | |

### 23.2 The primitives

`arbace.kernel.ocaml/classify` names each primitive's operation and the attributes that say which; `prim-name` inverts it,
and `bin/core-kernel ocaml-sample` checks the two one to one over the sample's names. The arguments of a primitive are
evaluated right to left.

| Lambda's primitive | core | which |
|---|---|---|
| `makeblock T [SHAPE]`, `makemutable T [SHAPE]` | `obj.new` | `:tag T` (CR11-8), `:shape "(int,*)"` when printed, `:mutable [0 ... N-1]` |
| `field_imm N`, `field_mut N`, `field_int N`, `floatfield N`, `field_computed` | `obj.field`; `obj.get` | `:field N`; `:imm true`, `:float true`, `:computed true` |
| `setfield_imm N`, `setfield_ptr N`, `setfield_ptr(heap-init) N`, `..._computed`, `setfloatfield N` | `obj.set` | `:value :imm/:ptr`, `:init "heap-init"`, `:field N` or `:computed true`, `:float true` |
| `global M!`, `setglobal M!` | `unit.global-get`, `unit.global-set` | `:name M` (`:local true` without the `!`) |
| `caml_obj_tag`; `isint`; `==`, `!=` | `obj.tag {:ocaml true}` (new); `obj.is {:immediate true}`; `obj.eq` (`:ocaml true`, `:not true`) | |
| `+ - * / mod and or xor lsl lsr asr ~`, `N+` | `num.int {:ty i63 :overflow "wrap"}` | `:op` (lsr `:ushr`, asr `:shr`); `/` and `mod` `:raise ["ocaml" "Division_by_zero"]` (CR11-11); `N+` `:op :add :imm N` |
| `< <= > >=` | `num.cmp {:ty i63}` | `:op` |
| `Int32.`, `Int64.`, `Nativeint.` `add sub mul div mod and or xor lsl lsr asr neg` | `obj.box {:unbox :int64}` of each boxed operand (a shift's count is an immediate), `num.int {:ty i64}` (`i32`), `obj.box {:box :int64}` of the result | `div`, `mod` `:raise` |
| `Int32.== ... >=` (the same for Int64, Nativeint) | the operands unboxed, `num.cmp` | |
| `+. -. *. /. ~. abs.`; `==. !=. <. <=. >. >=.`; `float_of_int` | `obj.box {:unbox :float}`, `num.float {:ty f64}`, `obj.box {:box :float}`; the comparisons `num.cmp {:ty f64}`; `num.conv {:ty f64 :from i63}` boxed | |
| `array.get[K]`, `array.set[K]`, `array.length[K]`, `array.unsafe_get[K]`, `array.unsafe_set[K]` | `obj.array-get`, `obj.array-set`, `obj.array-len` | `:kind K`; the checked ones `:raise ["ocaml" "Invalid_argument" "index out of bounds"]`, the others `:unsafe true` |
| `&&`, `\|\|` | `scf.and`, `scf.or {:truth :ocaml}` (managed: new in cr11.edn), the second operand a region | |
| `makelazyblock` | `lazy.thunk {:prim "makelazyblock"}`, its region the closure applied to the unit (CR11-12) | |
| Lazy.force: ocamlc's inline test (Matching's `inline_lazy_force_cond` after Simplif: `caml_obj_tag`, forward 250, lazy 246, forcing 244, CamlinternalLazy's `force_lazy_block`) | `lazy.force {:non-thunk :identity :reentry :raise :tag-var ID}` | the lift writes the test back with the tag's name |
| `runstack perform resume reperform caml_alloc_stack caml_continuation_use_noexc caml_continuation_use_and_update_handler_noexc caml_get_continuation_callstack` | refused: the unit's class `effects` | until queue 704's measurement (§19.3) |
| every other primitive and external (strings and bytes, `caml_compare`, `caml_hash`, I/O, `opaque`, `isout`, `makearray`, CamlinternalLazy's `caml_lazy_*`, domains, atomics, ...) | `core.fn-ref {:prim ["ocaml" NAME]}` and `core.call-indirect {:via :prim}` | CR11-6 (a): oi's primitive table |

### 23.3 The judge

A dump is read (Clojure's reader), lowered, printed, and the text judged:

1. read back with no problem, printed again to the same bytes;
2. every operation defined by a table of the core (flat, cstruct, managed, control, cr11);
3. the control checker's unit problems (§19.2);
4. lifted: each region's operations read in order, an expression's value pending until an operand takes it, a statement
   (a binding, a sequence's discard, a letrec's cells and inits, a terminator, the region's end) taking the pending values and
   leaving none; every operand pending in its region or a variable in scope (else "used before it is defined"); every
   operation one of §23.1's and §23.2's with exactly their attributes;
5. the lifted dump's forms equal the input's, and printed (`k/pr-data`, which prints every dump the typer writes byte for
   byte) the input's bytes;
6. the unit is its lift's lowering, printed: the lift does not see the order of independent operations, so a changed
   evaluation order, a moved operation or a changed attribute the lift ignores is caught here.

A dump that is not judged is **refused** and counted by class: `effects` (§23.2), `loc` (a node carrying a location map,
`--loc`'s dumps), `shape` (a node the table does not know), `lower` (any other refusal of the lowering), `not-read`,
`not-typed` (the typer's error form), and in the driver `no-dump` (the typer gives no Lambda: an error, no `.ml` source, a
unit it needs). A refusal is no failure; a failure is any step above.

**The sample and the controls** (`bin/core-kernel ocaml-sample`): test/core/kernel/ocaml_sample.ml (variants, floats, curried
and partial applications, letrec, string and variant matches, a static catch, exceptions, refs, for and while, Int64, Int32 and
Nativeint arithmetic, a record's mutable field, Lazy, an object and its messages, arrays, Obj.tag), its Lambda
ocaml_sample.ae, lowered to ocaml_sample.core byte for byte and judged; the primitive table one to one over its 57 names (52 of them operations);
ocaml_sample_fx.ae (an effect handler) refused as `effects`; and 19 controls, each refused by the step it names: a lowering
that drops an operation, one that evaluates arguments left to right, one that changes a block's tag; in the unit, a tag
changed, an application's `:apply :curried` made `:exact`, a closure's likewise, an operation's line removed, an operation no
table defines, an operand defined nowhere, two independent operations swapped, Lazy.force's `:reentry :raise` made
`:first-wins`, a raise's abort to another tag, a division's `:raise` dropped, an Int64 operand's unboxing removed, a
switch's case key changed, a let's name changed, a sequence's discard removed, a space added; and the dump's text with one
space more (its forms equal, its bytes not).

**New operations and versions** (CR11-5 (a), test/core/cr11.edn, each with its crops' count from INVENTORY §9): `obj.tag` (9),
`obj.send` (5), `unit.ocaml` (the crop's unit, as `unit.wasm`), and managed definitions of `scf.switch` (12) and `scf.and`,
`scf.or` (`scf/if`, 13), whose other definitions are C's (cstruct, flat). The attributes slice 1 adds are written into the
definitions they extend: `:apply :curried` (obj.closure, core.call-indirect), `:truth :ocaml` (scf.if), `:let` (scf.scope),
`:while` and `:for` (scf.loop), `:mutlet` and `:rec` (place.cell), `:raise` (num.int, obj.array-get, -set), `:value` and the
form `:datum` (core.const), `:reentry` (lazy.force), `:raise` (dc.abort), OCaml's boxes (obj.box), `:exit` (scf.block). The
dialects whose definitions changed are raised once each: core 4, dc 4, lazy 2, num 5, obj 4, place 3, scf 5, unit 6; the
boundary programs' keys regenerated (`bin/core-kernel bound-gen`).

### 23.4 As built, and the light proof (2026-12-17, this host)

- `bin/core-kernel ocaml-sample`: 24 judged, 0 failed (the sample byte for byte, the primitive table, the ids, the sample's
  433 operations equal, the effects sample refused, the 19 controls).
- **The stdlib** (bin/oi stdlib's native library, 71 units, and lib/testing), judged in two halves (every second unit of
  order.txt, then the others with Testing): **72 units, 71 equal byte for byte, 0 failed, 1 refused (effects:
  Stdlib__Effect)**; 61,795 operations; 9.9 s and 11.4 s, peak RSS 0.88 GB and 1.02 GB (GOMEMLIMIT 2GiB, GOMAXPROCS 2).
- **The testsuite** (the run corpus's plain programs, §23.6 CR11-O13: 271), `bin/core-kernel ocaml --testsuite --step 3`:
  91 programs, 89 typed (no-dump 2: tool-lexyacc/chars has no `.ml`, typing-labels/mixin2 the typer refuses); **89 units, 77
  equal byte for byte, 0 failed, 12 refused (effects)**; 53,460 operations; 318 s in all (the typer about 3.3 s a program, the
  judge 19 s for the 89), peak RSS 1.24 GB. `--step 10`: 28 programs, 27 units, 24 equal, 3 effects, 1 no-dump, 85 s.
- The calls of oi's table (`core.fn-ref`): 1,135 of the testsuite slice's 53,460 operations, 1,441 of the stdlib's 61,795.
- The core's checks after it: check, enc, units, control, scheme-sample, managed-sample, bound (after bound-gen),
  bound-sample, clojure-sample (its defaults: this base has no --no-twin, the twin is 700's), wasm-sample, wasm --step 10
  (214 modules equal), ocaml-sample, and `ocaml --step 10` (both lists: 36 rows, 32 equal, 3 effects, 1 no-dump; 87 s).

**The main host's runs:** `bin/oi stdlib` and `bin/oi corpus` (if stale), then `bin/core-kernel ocaml --record` (the stdlib,
lib/testing and the 271 plain programs; writes test/core/kernel/ocaml-results.edn, which later runs are judged against; about
15 minutes here by estimate, the typer's 3.3 s a program the most of it), and `bin/core-kernel ocaml-sample`.

### 23.5 The gate step, designed, not added

In the crop's fragment test/gate/crops/ocaml.edn, `:full` (CR11-3 (a)). Its memory from the measurements above (one typer or
one judge at a time, 1.24 GB at most) with the judge's GOMEMLIMIT 2 GiB and the typer's 1.5 GiB:

```clojure
{:name core-ocaml :mem-gib 2 :phase :full :chain ocaml-full
 :cmd "bin/core-kernel ocaml-sample && bin/oi stdlib > /dev/null && bin/oi corpus && bin/core-kernel ocaml"
 :hosts [:stage0] :never-loads [arbace.j2g] :pins ["test/ocaml/corpora.edn"]
 :inputs [:lib-tools :tools :ocaml "bin/core-kernel" "bin/lib/core/ocaml" "arbace/kernel.ae" "arbace/kernel/ocaml.ae"
          "arbace/kernel/control.ae" "test/core/kernel/ocaml_sample.ml" "test/core/kernel/ocaml_sample.ae"
          "test/core/kernel/ocaml_sample.core" "test/core/kernel/ocaml_sample_fx.ae" "test/core/kernel/ocaml-results.edn"
          "test/core/flat.edn" "test/core/cstruct.edn" "test/core/managed.edn" "test/core/control.edn" "test/core/cr11.edn"]
 :summary ["^core.ocaml|^   FAIL|^   ok   control|^   refused " 40]}
```

`:ocaml` names the typer (arbace/repr/ocaml/), bin/oi and its libraries and test/ocaml/; the step reads oi's library and the
corpus in the checkout's .tmp/oi and .tmp/repr-ocaml at their pins. Its time: about 15 minutes here (ESTIMATED from the step-3
slice; the main host's record run measures it), so a :full step, not :essential; a rotation (`--step` by the night) if the
:full tier wants it shorter.

### 23.6 Decisions slice 1 adds (CR11-O1 to CR11-O13), not taken: what is built carries the recommended option

**DECISION CR11-O1: the input.**
- (a) **The native typer's simplified Lambda, what oi runs** (bin/oi stdlib's library, run-native's dumps; TY24 (a)'s default
  path), no ocamlc at check time.
- (b) The oracle's dumps (ocdump `--simplify`, ocamlc's `-dlambda`): the oracle tier's, the host's compiler.
- (c) The raw translation (`-drawlambda`, before Simplif): not what oi runs.
- *Recommended: (a).* The two paths' Lambda are already equal up to stamps (bin/oi stdlib-check), so (a) loses nothing of (b).

**DECISION CR11-O2: a let.**
- (a) **A regionless `scf.scope [DEF] {:let K :vk VK :name ID}` whose result is the variable, bound for the rest of its
  block**, a region only when the let is in value position.
- (b) An `scf.scope` with a region per let: a module's chain of hundreds of lets nests as deep, the text quadratic in it.
- (c) No operation, the name a location of DEF's operation: an alias let (`(let :alias "" y (var x) ...)`) has no operation to
  carry it.
- *Recommended: (a).* CR7-M3 (a)'s SSA value, the name kept, the chains flat.

**DECISION CR11-O3: a sequence.**
- (a) **The first part's value taken by `core.nop {:discard true}`** (§22's drop), the rest of the block the second part.
- (b) An `scf.seq` of two regions: a chain of sequences nests as lets would.
- *Recommended: (a).*

**DECISION CR11-O4: a switch.**
- (a) **One `scf.switch {:on :ocaml}`** (a managed definition in cr11.edn): an immediate's value among the constant cases, a
  block's tag among the block cases, the fail region shared.
- (b) Written out: `obj.is {:immediate true}`, an `scf.if`, `obj.tag` and two switches, the fail region duplicated or an
  `scf.block` around them.
- *Recommended: (a)* for slice 1; (b) is the evaluator's or a back end's lowering, slice 2 decides.

**DECISION CR11-O5: which primitives are operations.**
- (a) **Blocks, fields, globals, tags, immediate and boxed arithmetic and comparisons, arrays' get, set and length, raise, the
  short circuits, lazy blocks and Lazy.force**; every other primitive and external a call of oi's table (CR11-6 (a)), so strings,
  bytes, compare, hash, I/O stay oi's until `str.*` and the rest enter by CR11-5's counts (with Go's and Python's slices).
- (b) Every one of INVENTORY's 128 primitive candidates an operation now.
- *Recommended: (a).* Each family mapped is one CR11-5 lists; the rest is one rule, and the census counts it.

**DECISION CR11-O6: boxed numbers.**
- (a) **Explicit: `obj.box {:unbox B}` of each boxed operand, the operation on the raw values, `obj.box {:box B}` of the
  result** (CR11-8); the lift requires the pattern.
- (b) Implicit: the operation `:boxed B`, the boxes the evaluator's.
- *Recommended: (a).* A box is an allocation an evaluator or a back end may remove; it is the core's to see.

**DECISION CR11-O7: Lazy.force.**
- (a) **ocamlc's inline test recognized as one `lazy.force {:non-thunk :identity :reentry :raise :tag-var ID}`**, the lift
  writing it back; CamlinternalLazy's own forcing (`caml_lazy_*`) stays calls of oi's table.
- (b) The inline test left as it is (`obj.tag`, `scf.if`, a call of `force_lazy_block`): the core never sees a force.
- *Recommended: (a)*, CR11-12 (a)'s `:reentry :raise`.

**DECISION CR11-O8: events (locations).**
- (a) **`:loc [:event ...]` on the operation whose value the event wraps**, an `scf.scope` around it when there is none.
- (b) An operation of its own.
- *Recommended: (a)*: CRS13's locations; the brief's "dropped" would lose the dump's bytes.

**DECISION CR11-O9: for and while.**
- (a) **`scf.loop {:for DIR :name ID}` (the bounds its operands, the counter its block argument) and `scf.loop {:while true}`
  (a test region and a body region)**, the counted loop's rule (no step past the bound) in scf.loop's definition.
- (b) Written out with `num.cmp`, `scf.if`, `num.int` and `scf.continue`.
- *Recommended: (a)* for slice 1, (b) the evaluator's choice.

**DECISION CR11-O10: effects.**
- (a) **The whole unit refused, class `effects`, at its first effect primitive**, until queue 704's measurement.
- (b) Only the function holding it refused, the rest lowered: a unit with a hole, no round trip.
- *Recommended: (a).*

**DECISION CR11-O11: the canonical check.**
- (a) **Every unit judged against its lift's lowering** (§23.3, step 6): the lift reads expressions by their values, not their
  order.
- (b) As Wasm, only the controls' units.
- *Recommended: (a).* It costs one lowering more a unit and is what catches an evaluation order changed.

**DECISION CR11-O12: where the new attributes are written.**
- (a) **In the definitions they extend** (managed.edn, control.edn, cr11.edn), so each dialect's recorded SHA moves and its
  version is raised once (CR11-W9 (a)): core 4, dc 4, lazy 2, num 5, obj 4, place 3, scf 5, unit 6.
- (b) In this section only, the tables unchanged: no bump, but a unit's meaning would change without its dialects' versions.
- *Recommended: (a).*

**DECISION CR11-O13: the testsuite's programs.**
- (a) **The run corpus's plain programs** (bin/oi corpus's rows of kind run with no flags, libraries, arguments or directives:
  271 of 487), each typed alone in a copy of its file.
- (b) Every program as `bin/oi check --native` types it (flags, libraries, modules, helpers): bin/oi's machinery in the driver.
- *Recommended: (a)* for slice 1; (b) with slice 2, whose judge is bin/oi's.

### 23.7 Slice 2: the evaluator, a twin over oi's machine (queue 707)

Built on branch cr11-ocaml2-707-1217 from 45dc94034 (703 merged onto 702), this host (arm64, stage 0, light runs, CPUs 0-3,
GOMAXPROCS 2).

**What it is** (CR11-3 (a), CR11-4 (a)). `go/arbace/coreocaml` (forms, `go/arbace/coreocaml.ae`) reads a unit slice 1 lowered
(§23.1) and loads it into a `*oi.Code`: oi's own node trees (`oi.Node`, a Go closure over oi's `Frame`), built from the unit's
operations as oi's compiler builds them from the Lambda (compile.go), so the code runs on oi's machine: oi's values, heap,
frames, tail-call trampoline, exceptions, poll points and backtrace slots. oi gains a small surface, `go/arbace/oi/twin.ae`:
the hook `oi.TwinCompile`, which `Program.Compile` consults first (a unit it takes is the evaluator's, every other oi's
compiler's), and the pieces the evaluator builds with (`TailCall`, `TailArgs`, `Thread.CallExact`, `Thread.Tick`,
`Thread.BtPush/BtPop`, `RunTry`, `Constant`, `GlobalName`, `Program.GlobalGet/GlobalSet`, `Program.PrimOp`, `FastPrim`,
`EventSlot`, `BtUnknown`). Nothing of oi's machine changes; its records' verdicts stay, its key moves (the main host's runs).
`bin/lib/core/ocaml-build` prints oi's packages, the driver (test/ocaml/oi/cmd.ae) and coreocaml into a copy of bin/oi build's
module, a file of the driver's package importing coreocaml, and builds `.tmp/core-ocaml/oicore` with TamaGo's go
(CGO_ENABLED=0), kept while its key holds. In it, `CORE_OCAML_UNITS` names the units the evaluator takes (NAME TAB UNIT a line,
or NAME - CLASS WHY for a unit the lowering refused) and `CORE_OCAML_LOG` gets a line a unit (`core NAME`, or `oi NAME WHY`);
without `CORE_OCAML_UNITS` the driver is oi's alone. A unit's `:module` and `:size` must be the dump's (else `stale`).

**The operations.** The evaluator itself runs the control (`scf.if`, `scf.switch` on OCaml's values and on strings, `scf.and`,
`scf.or`, `scf.block` and `scf.break`, `scf.loop` while and for, `scf.yield`, `core.return`), the variables (`scf.scope`'s
lets, `place.cell` and its get and set, the letrec's cells), closures (`obj.closure {:apply :curried}`: a function of oi's,
the variables it uses captured by value into its environment when it is made), calls (`core.call-indirect {:apply
:curried}` through oi's apply, a partial application or an over-application as OCaml's; `{:apply :exact}` the callee's arity
the arguments' number, else the call fails; a call in tail position a tail call on oi's trampoline), the exceptions
(`dc.prompt {:tag "ocaml"}` a try through oi's RunTry, `dc.abort` raise, reraise and raise_notrace with the slot of its
operand's event; another prompt tag the evaluator's own abort), the globals (`unit.global-get/set`), the constants
(`core.const`, a datum through oi's structured constants), Lazy (`lazy.thunk` oi's makelazyblock over the region's closure,
`lazy.force {:reentry :raise}` CR11-12's: a forward block its field, a lazy or forcing block CamlinternalLazy's
force_lazy_block, anything else itself), integer arithmetic and comparisons on 63 bits (`num.int`, `num.cmp`, the division's
trap its `:raise ["ocaml" "Division_by_zero"]`), `obj.tag`, `obj.is {:immediate}`, `obj.eq`, the arrays' checked get, set and
length (the trap its `:raise`, `Invalid_argument "index out of bounds"`), `obj.box` (the value itself on oi's machine,
CR11-8), `obj.send` and `core.nop`. The blocks (`obj.new`, `obj.field`, `obj.get`, `obj.set`), floats (`num.float`,
`num.conv`, f64's `num.cmp`), boxed integers (`num.int` and `num.cmp` on i32, i64 and the native integer, named by their
operand's unbox) and every call of oi's table (`core.call-indirect {:via :prim}` of a `core.fn-ref`) are **leaves**: oi's
primitive of that name over the operands the evaluator evaluated (`Program.PrimOp`, or oi's fast form `FastPrim` when the
operands need no order of their own), so the heap's words and floats' boxes are counted as oi counts them (CR11-O15).
Effects stay refused by the lowering (class effects, §23.6), their programs counted by class; queue 704 measures the
one-shot route. No operation or attribute is new, so no dialect's version moves.

**The frame.** A function's parameters are its frame's first slots, then its bindings (a let, a cell, a for's counter, a
static exit's handler values, a prompt's exception), one slot each, cleared at their block's end as oi clears a let's. An
SSA value a later operation of its region takes once is not stored: it is that operation's operand node, so the trees are
oi's (CR11-O16). The operands are evaluated in the order their computations start in the unit, that is the order slice 1
emitted them (ocamlc's, right to left, the callee last), an unbox starting where its operand starts (CR11-O17); a value
taken out of that order, twice, or across a statement is refused (class `order`; none in the slices). A static exit returns
its scf.block's token up the tree, checked only where an operand may hold one.

**Backtraces.** The `:loc` events give oi's backtrace slots by oi's rules (OC217 (a)): a call's slot entered once the callee
and arguments are evaluated (before them from four arguments), a primitive's around itself, a raise's its operand's event, a
non-tail call without an event a pc of unknown location in a unit with events, no slot in tail position (CR11-O19).

**Refusals.** A unit the evaluator cannot load is left to oi's compiler and logged with the class of its refusal; a program
whose own unit is not on the evaluator is a refused row, by that class (the lowering's: effects, no-dump; the evaluator's).
A library unit left to oi (the stdlib slice's Stdlib__Effect, effects) is listed beside the counts (CR11-O18).

**The verbs.**
- `bin/core-kernel ocaml --run [--stdlib] [--step N] [--from K] [--only LIST] [--reps R] [--record]` (bin/lib/core/ocaml-run):
  slice 1's programs (§23.6 CR11-O13, typed by the native typer, each dump kept by its source's digest in
  .tmp/core-ocaml/typed) lowered (`arbace.kernel.ocaml lower-list`) and run as bin/oi runs a plain program (`oi run LIB
  UNIT.ae --` in its directory, stdout and stderr one file, stdin /dev/null, 120 s), by the evaluator and by oi in the same
  driver, interleaved R times (the least time of each side kept); each run judged by the test's own verdict (oi's
  own-run-oi.tsv: the .reference's digest and the header's status, oi_check.ae's result-of). A row is **equal** when the
  evaluator's verdict, status and output bytes are oi's here, **different** otherwise, **refused** by class; oi's record
  test/ocaml/check-oi-native.edn is compared beside ("agrees"). `--stdlib` takes the stdlib's tests (lib-*) and puts every
  unit of the stdlib on the evaluator too (lowered once, keyed: .tmp/core-ocaml/lib). `--record` (the whole corpus) writes
  test/core/kernel/ocaml-run-results.edn; a later run fails on a recorded equal turned different.
- `bin/core-kernel ocaml-run-sample`: test/core/kernel/ocaml_sample.core (slice 1's sample unit) on the evaluator and on oi,
  output and status equal; the 8 controls of test/core/kernel/ocaml-run-controls.txt; the speed program
  test/core/kernel/ocaml_run_speed.ml (its dump ocaml_run_speed.ae: fib 25, a 3M-iteration tail loop, a 20,000-node tree, an
  exception out of Array.iteri 2,000 times, a sieve, a 100,000-element list mapped and folded) timed on both, interleaved, the
  least of five, which must stay within CR11-16's factor 3.
- The controls (each a unit changed by a literal replacement, the evaluator's run must differ from oi's): a wrong exception
  (the division's :raise Not_found: uncaught), a swapped operand (Int32.sub), a wrong tag (the record's obj.new tag 3, which
  Obj.tag prints), a curried application applied exactly (add3 4 6: the call fails), a constant changed, a switch's block
  cases swapped (a crash), a try's prompt tag changed (Division_by_zero escapes it), and the unit withheld (counted off the
  evaluator: `oi Ocaml_sample absent`).

**Measured** (oicore, this host: CPUs 0-3 shared with other agents, load 3.1 to 3.8, GOMAXPROCS 2; one run a side,
interleaved; the times summed over the slice's programs on the evaluator's side):

| slice | programs | units on the evaluator | equal | different | timeout | refused (class) | evaluator / oi |
|---|---|---|---|---|---|---|---|
| `--step 10` | 28 | 24 | 24 | 0 | 0 | 4 (effects 3, no-dump 1) | 41.5 / 42.3 s (0.98x) |
| `--step 5 --from 2` | 54 | 47 | 47 | 0 | 0 | 7 (effects 5, no-dump 2) | 46.7 / 50.3 s (0.93x) |
| `--stdlib --step 2` (lib-*, the stdlib's 70 units too) | 28 | 28 + 70 | 27 | 0 | 1 | 0 (Stdlib__Effect left to oi) | 150.5 / 144.7 s (1.04x); 29.4 / 24.4 s (1.21x) without the timeout |
| the speed program (`ocaml-run-sample`, least of 5) | 1 | 1 | 1 | 0 | 0 | 0 | 0.96 / 0.97 s (0.99x) |

Every equal row passes by its test's own verdict on both sides, and oi's record agrees on each. The timeout,
lib-format/mc_pr586_par2 (seven domains printing through a synchronized formatter), passes in 1.2 s or hangs from run to run on
either side alike (three runs each here: oi passed once, the evaluator none; earlier the evaluator passed once while oi hung):
the machine's scheduling of domains on a loaded host, not the evaluator's code. The stdlib slice's extra second a program
is loading the 70 units' text (about 50 ms a run). The first build ran lazy/lazy3 (a billion-step for loop of `incr r`) at
2.18x: place.cell-set and core.nop then evaluated their operands into a new slice each time; both now take their operands
directly (0.83x).

**The main host's runs:** `bin/core-kernel ocaml --run --record` (the 271 plain programs, each typed, lowered and run on both
sides; writes test/core/kernel/ocaml-run-results.edn; about 15 minutes by estimate from the slices, the typer's 3 s a program
and the long runs the most of it), `bin/core-kernel ocaml --run --stdlib` (the 56 lib-* programs with the stdlib on the
evaluator; about 10 minutes by estimate), `bin/core-kernel ocaml-run-sample`; and, as arbace/oi changed (the hook, CR11-O14),
the executables rebuilt and bin/oi's own checks (`bin/oi check --native`, the essential subset) at their new key: with no
units named the hook is never taken, so every verdict should stay.

### 23.8 Decisions slice 2 adds (CR11-O14 to CR11-O21), not taken: what is built carries the recommended option

**DECISION CR11-O14: where the evaluator meets oi.**
- (a) **Its own package, `go/arbace/coreocaml`, behind a hook oi's `Program.Compile` consults first (`oi.TwinCompile`) and a
  small surface (`go/arbace/oi/twin.ae`)**, built into oi's driver by its own script; with no units named the driver is oi's.
- (b) A registry keyed by the unit's digest, as wai's `RegisterAOT` (702): oi has no AOT registry to reuse, so it would be a
  new one, and the units would be told by bytes rather than by their globals' names.
- (c) The evaluator inside package oi: oi's internals reachable, but oi's package and key carry the core's code.
- *Recommended: (a).* The surface is 88 lines of forms, oi's machine unchanged. Its cost: arbace/oi is in goi's table
  (go/arbace/gotable.edn, OC165 (a)) and so compiled into the executables, whose keys move with it: the main host rebuilds
  them, and the table gains the surface's exported members (none of which Arbace's code calls). `bin/oi table-check` here
  (6 minutes, 4.4 GB peak): the table of arbace/oi grows from 88 functions, 20 variables, 30 types and 20 methods to 98, 21,
  31 and 27 (78 to 90 signatures; each configuration's digest 3.3 KB more, 1.1 KB compressed); goi's checker finds nothing in
  the new files. Its one error, the `:init-order` annotation's line of compile.go's blank variable (forms 950, checker 976),
  is the base's: the same check on 45dc94034's arbace/oi fails alike.

**DECISION CR11-O15: what the evaluator runs itself.**
- (a) **The control, the variables and cells, closures, calls, tail calls, exceptions, globals, constants, Lazy, integer
  arithmetic and comparisons on 63 bits, tags, immediates, physical equality and the arrays' checked access; the blocks,
  fields, floats, boxed integers and every call of oi's table as leaves, oi's primitive of that name over the evaluated
  operands**.
- (b) Every operation the evaluator's own, the blocks and floats included: it would have to repeat oi's accounting of the
  heap's words (Gc's counters, which tests print) and of floats' boxes, a second copy of the machine's policy.
- *Recommended: (a).* As 702's leaves; what the core decides (control, calls, exceptions, traps) is the evaluator's.

**DECISION CR11-O16: SSA values on oi's frame.**
- (a) **A value its region's later operation takes once is that operation's operand node; only bindings get a slot**: the
  trees are oi's compiler's, and so is the speed.
- (b) A slot a value, as 702's frame over wai: simpler, but every operand a store and a load, and oi's frames sized by the
  unit's values rather than its variables.
- *Recommended: (a).*

**DECISION CR11-O17: the operands' order.**
- (a) **The order their computations start in the unit** (slice 1's emission order, ocamlc's right to left), an unbox starting
  where its operand starts, so boxed arithmetic (`obj.box` of two operands, then `num.int`) keeps OCaml's order; anything else
  refused, class order.
- (b) The operands strictly in stack order: refuses every boxed binary operation (the unboxes follow both operands).
- (c) Left to right as written: a swapped evaluation order, which the testsuite's evaluation-order tests catch.
- *Recommended: (a).*

**DECISION CR11-O18: a library unit the evaluator does not take.**
- (a) **Left to oi's compiler, counted and listed; the program's row judged when the program's own unit is on the
  evaluator** (the stdlib slice's Stdlib__Effect, refused by the lowering as effects).
- (b) The row refused whenever any unit it links is not on the evaluator: every stdlib-slice program would be refused for
  Stdlib__Effect, which none of them calls.
- *Recommended: (a).*

**DECISION CR11-O19: backtraces.**
- (a) **The events' slots by oi's rules (OC217 (a))**, from slice 1's `:loc`, so a program that prints its backtrace prints
  oi's.
- (b) No slots: the backtrace tests would differ, and the judge would class them.
- *Recommended: (a).*

**DECISION CR11-O20: the judge.**
- (a) **Both runs in the same driver, interleaved, under bin/oi's limits (CPU 120 s or the program's cap, wall four times it);
  each run judged by the test's own verdict (oi's own-run-oi.tsv, oi_check.ae's rule); a row equal when the evaluator's
  verdict, status and output bytes are oi's here; oi's record test/ocaml/check-oi-native.edn compared beside**; a row where
  both runs pass the limit is counted apart (timeout), neither equal nor different.
- (b) oi_check.ae's judge-only over the record alone: the record's runs are the main host's, not this driver's, and a
  different verdict here could hide behind a known class.
- *Recommended: (a).*

**DECISION CR11-O21: the slices.**
- (a) **The testsuite's plain programs with the program's unit on the evaluator, the stdlib oi's; `--stdlib`: the stdlib's
  own tests (lib-*) with all 70 units of the stdlib on the evaluator as well.**
- (b) The stdlib on the evaluator in every run: the strongest, but about 50 ms more a run (loading 70 units' text), and a
  program's difference no longer told from the library's.
- *Recommended: (a).*

## 24. CR9b: the Java forms onto the core (the pilot, queue 709; phase 2, queue 718)

The brief (queue 706, `.tmp/worktrees/q/reports/706-cr9b-brief.md`, 2026-12-17) set CR9b-1 to CR9b-15, none ruled yet. The
pilot carries each recommended option (named below where it is used) and adds CR9b-16 to CR9b-23 (§24.4), also carried as
recommended and not taken as ruled. Branch cr9b-pilot-709-1217 from e2418752a (cr9-twin-700-1217's tip); this host arm64,
stage 0 (`ARBACE_HOST_EXE`, the seed's), light runs only.

### 24.1 As built

- **The lowering, `arbace.kernel.java`** (arbace/kernel/java.ae, a namespace of its own beside CR9's clojure.ae): the typed
  nodes of `arbace.classes.analyze` (the input interp turns into its CF nodes) lowered into managed (§18), control (§19) and
  the additions of §24.2, one region a body. CR9b-1 (a): the classes stay interp's (`define!`, `make-klass`, vtables, the
  host's Dyn); `install!` replaces interp's `build-method!`, `clinit!` and `define!` by `alter-var-root` (interp's code is
  unchanged): a Meth's body becomes a `CF$VarInvoke` of a var whose root is the region's function, its arguments the Meth's
  frame slots (the receiver, then the parameters), the Meth's slot layout set by the lowering; a class's `<clinit>` the same
  (built at the class's initialization when it names a sibling not defined yet, interp's `pending`). CR9b-2 (a): the regions
  of one `define!` call are one `unit.java` per nest (`:name` the nest host, `:methods [[CLASS NAME+DESC] ...]`), printed,
  read back, printed again and checked by the control checker (`arbace.kernel.clojure/judge-unit`), then loaded.
- **The evaluator, corejrt.ae's CR9b section** (`cr9b-step`, `compile-java-fn`, `load-java-unit`, at the file's end): each
  Java operation or attribute a step taken before CR9's; CR9's steps unchanged but `dc.wind` (dc 5, CR9b-7 (a)). Members
  resolve through the unit's world (`arbace.kernel.java/world`) at a step's first run (CR9b-2 (a)): static calls by the
  callee's Meth (`Meth.invoke`, which initializes its class: CR9b-10 (a)), virtual and interface calls by the receiver's
  Klass vtable, else the host's reflection (Object's members, `Rt/receiverMethod`, `Rt/cloneOf`); special calls by
  `ctor-meth`, `superCtor`, `superCall`, `objectMethod`; fields by interp's field index or `find-static` (the class
  initialized first), else reflection.
- **The proof, a java-check level `core`** (CR9b-13 (a)): `bin/java-check --levels core` runs test/java/run.ae `--core
  CHECKOUT` (the lowering installed, the checkout on `ARBACE_PATH`) from the committed forms, judged exactly as interp (the
  test's own verdict, `verdicts.edn`), its tests test/java/core.txt's (the 8 jls programs), recorded as
  test/java/check-core.edn (a partial record: its tests' lines). A body the lowering refuses exits 125 with `java-check:
  core-refused: KIND (...)`, the result `core-refused`, class `:core-refused` of test/java/divergences.edn (never a skip).
  `ARBACE_CORE_CONTROL=KIND` names a deliberately wrong lowering (§24.3), refused with `--record`.

### 24.2 The vocabulary the Java forms add

| node kind | lowered to |
|---|---|
| `const` | CR9's `core.const` (Integer, Short, Byte, Float by `:type`; long, double, boolean by `:datum`); a char an i32 `num.conv`'d to u16; a string literal `core.const` then `String.intern` (CR9b-20) |
| `local`, `set-local` | an SSA value; a local some `set-local` assigns a `place.local` with `place.get`/`place.set` (flat's and cstruct's names, CR9b-3 (a), CR9b-21); a pattern's binding a place declared at its function's entry |
| `arith`, `compare`, `convert`, `bool=` | `num.int`/`num.float`/`num.cmp`/`num.conv` at i32 i64 f32 f64 (num 6, CR9b-4 (a)): `:div-zero "/ by zero"`, `:mask true` on shifts, MIN/-1, float `rem` as fmod, `ne`, `:sat true`; boxing and unboxing the analyzer's `valueOf`/`xxxValue` calls, never short-cut (CR9b-5 (a)) |
| `if`, `and`, `or`, `not`, `nil?`, `identical?` | `scf.if {:truth :clojure}`, `obj.eq` |
| `let`, `loop`, `recur`, `label`, `break` | block values; `scf.loop {:label}`/`scf.continue {:label}`; `scf.block {:label}`/`scf.break {:label}` (CR9b-6 (a)) |
| `for-each` | a labelled `scf.block` (its break) around a labelled `scf.loop`, the body in an inner `scf.block` (its continue); arrays by index (`obj.array-len`, NPE on nil), iterables by `hasNext`/`next` |
| `try`, `throw` | `dc.prompt "jvm"` whose handler tests the catches by `obj.is` and rethrows by `dc.abort`; finally a `dc.wind` (dc 5); `:normal-finally` an inner `dc.wind` guarded by an i1 place (queue 718, CR9b-28, §24.8) |
| `monitor`, synchronized methods | `obj.monitor` (CR9b-8 (a)) on the lock, `this` or the class |
| `invoke`, `get-field`, `set-field`, `get-static`, `set-static` | `obj.call {:member :desc :dispatch :static\|:virtual\|:interface\|:special}` (`:array true` an array's clone), `obj.get`/`obj.set` (`:static`) |
| `new`, `ctor-call` | a crop class: `obj.new {:class C}` (its initialization, then the allocation), the implicit `this$0`/`val$x` fields by `obj.set`, then the constructor's `obj.call :special C/<init>` (CR9b-16); a world class `obj.new {:member "C/<init>" :desc}`; a constructor's super or this call the same special call, the instance initializers after a super call, a record's fields at the end |
| `new-array`, `array-init`, `aget`, `aset`, `alength` | `obj.array-new {:class :dims}`, `obj.array-new {:class}` with the elements, `obj.array-get`/`-set` (`:store-check` for references)/`-len` |
| `cast`, `instance?`, `null-checked`, `class-lit` | `obj.cast {:class}`, `obj.is`, a call of `Objects.requireNonNull` (queue 718, CR9b-26; the pilot's `obj.cast :non-null`), `core.const {:class}` through the world |
| `switch`, `if-instance` | `scf.switch {:cases :default}` on an i32 (CR9b-9 (a); `:default` true or a case's index since scf 7, §24.6): an int switch's labels, a string's (hashCode called for the NPE, then `equals`) and an enum's (`name()` then `equals`, interp's) the matching case's index; a pattern switch an `obj.is` chain with record accessors (an exception wrapped in MatchException), guards, the null label or an NPE |
| `java-str` | a StringBuilder's `append(Object)` per part in order, an eager part `String.valueOf`'d first (CR9b-19) |
| `lambda`, `method-ref` | `obj.closure {:iface :lambda}` (CR9b-12 (a)): its class interp's `new-lambda-klass`, made at lowering, its SAM's Meth a `CF$VarInvoke` calling the closure; the closure's captures a copy of the frame (CR9b-18); a bound receiver checked once before capture |
| derived bodies | bridges (`value-convert`'d arguments and result), record accessors and `equals`/`hashCode`/`toString` (ObjectMethods' rules), `values`/`valueOf`/`$values` |
| `fi-adapter`, `assert`, `var-deref`/`var-invoke` | refused; javac's `$assertionsDisabled` test (queue 718, CR9b-25, §24.8); `unit.global-get` (untested: none of the 428) |

The tables (test/core/managed.edn, control.edn) gain `scf.block`, `scf.break` and `scf.switch` in managed (cstruct's names,
the same control marks), `obj.monitor` (`#{:unwind}`, recursive), `unit.java`, and the attributes above in the docs of
`num.*`, `scf.loop`, `scf.continue`, `obj.call`, `obj.array-new`, `obj.array-set`, `obj.closure` and `dc.wind`. Dialect
versions (test/core/dialects.edn, the old ones kept): **dc 5, num 6, obj 6, scf 6, unit 8**; core and place unchanged (CR9b-20,
CR9b-21: the pilot reuses their operations as they are).

### 24.3 Results (this host, stage 0, 2026-12-17)

- The 8 jls programs at `core`: **8 pass**, each as its interp row (t03208 EnumsRecords, t03209 EvalOrder, t03211 Generics,
  t03212 InitOrder, t03213 Lambdas, t03214 Nested, t03215 Numbers, t03218 Switches); none refused. Recorded
  test/java/check-core.edn.
- Nodes lowered (the 8 together, counted at lowering by `ARBACE_CORE_CENSUS`; a coerced constant counted once): invoke 380,
  const 366, local 301, get-static 146, do 72, new 70, java-str 69, let 64, arith 58, this-path 43, ctor 38, convert 34,
  get-field 25, set-static 20, compare 19, set-local 19, cast 16, lambda 14, set-field 13, clinit 12, aget 10, for-each 10,
  array-init 9, if 9, switch 7, try 7, class-lit 6, method-ref 6, aset 5, new-array 5, identical? 4, throw 4, loop 4, recur
  4, alength 4, if-instance 3, null-checked 3, or 2, and 1, instance? 1, nil? 1; derived: record-object-method 18, bridge 9,
  record-accessor 9, enum-values 3, enum-valueOf 3, enum-$values 3. Refused: none. Not met by the 8: label, break, monitor, assert, fi-adapter, var-deref,
  var-invoke, outer-param-path, bool=, finally.
- Controls (`ARBACE_CORE_CONTROL`, each against the 8): arith (a subtraction's operands swapped) moves t03209, t03213;
  compare (`<` as `<=`) t03208, t03211, t03213, t03215; box (Integer.valueOf as a new Integer) t03215; catch (no catch
  matches) t03208, t03209, t03211; for-each (an array's first element skipped) t03208, t03213, t03215, t03218; switch (an int
  switch's labels off by one, a string's by identity) t03218; clinit (static initializers left out) t03208, t03209, t03212,
  t03218; refuse:try (the refusal's path) 4 core-refused rows, classified `:core-refused`. **finally** (dropped) and
  **new-order** (allocation after the arguments) move nothing: none of the 8 has a finally or observes the order (a gap of
  the 8, not of the controls).
- Wall time a run (stage 0, `taskset -c 0-3`, GOMAXPROCS 2): core 1.6 to 2.5 s, interp on the image 0.3 s, interp from the
  checkout's source 0.75 s: the core's time is mostly loading arbace.kernel.* and interp from source, these programs are short.
- `JAVA_CHECK_EXE`: arm64 stage 0 serves the core level (and the interp level of these 8). The core level loads
  `arbace.classes.interp` from the checkout (the root on `ARBACE_PATH`, for arbace.kernel), whose `define!` calls
  `CF$Host.permits` (JBS54), which the seed's runtime lacks: `install!` answers interp's `permitted` with nil when the host has
  no `permits` (CR9b-17), which only a test reading `Class.getPermittedSubclasses` of a crop class would see. Without the
  root on the path the image's older interp loads and arbace.kernel.corejrt is not in the image.
- A finding in CR9's part (not changed here): CR9's `obj.closure` keeps the live frame as its parent, so closures made in a
  `loop` see the loop's later values: `(loop [i 0 acc []] (if (< i 3) (recur (inc i) (conj acc (fn [] i))) (mapv #(%) acc)))`
  gives [0 1 2] on c2j and [3 3 3] on corejrt.ae (.tmp/p709/loopclo.ae). The Java closures copy the frame (CR9b-18); CR9's fix
  must keep letfn's mutual references (a copy at creation breaks them), queue 705's line. Fixed by queue 712 (§21.12,
  CR9-39 (b), letfn on cells CR9-40).

### 24.4 Decisions the pilot adds (CR9b-16 to CR9b-23), not taken: what is built carries the recommended option

**DECISION CR9b-16: `new` of a crop class.**
- (a) **`obj.new {:class C}` then `obj.call :special C/<init>`:** the class initialized and the object allocated before the
  arguments are evaluated (the JVM's `new`, `dup`, arguments, `invokespecial`), the implicit outer and captured fields set in
  between (interp's `NewI`).
- (b) One `obj.new {:member "C/<init>" :desc}` for crop classes too (the world class's form): the arguments first, then the
  initialization: interp's and the JVM's order differ (JLS 12.4.1: `new` initializes before the arguments).
- *Recommended: (a).*

**DECISION CR9b-17: stage 0 as `JAVA_CHECK_EXE` for the core level.**
- (a) **The `permits` shim:** interp's `permitted` answers nil when the host's runtime has no `permits` (the seed's, before
  JBS54); the checkout's interp otherwise as it is.
- (b) A stage 0 built from a later seed (a new seed release: the main host's).
- (c) The core level on the gate's executable only (the checkout's build), none on this VM.
- *Recommended: (a)* for the VM's runs, (c)'s executable for the main host's records; (b) at the next seed.

**DECISION CR9b-18: a Java closure's captures.**
- (a) **A copy of the frame at creation** (`aclone`): Java captures effectively final values (JLS 15.27.2), so a copy is
  exact, and a lambda made in a loop keeps its turn's values.
- (b) The live frame, as CR9's closures (wrong in a loop, §24.3's finding).
- (c) Explicit captures (the closure's operands): exact for both crops, a change to CR9's `obj.closure`.
- *Recommended: (a)* now, (c) when CR9 fixes its own (queue 705's line).

**DECISION CR9b-19: string concatenation.**
- (a) **A StringBuilder's `append(Object)` per part, in order, an eager part `String.valueOf`'d first:** javac's shape before
  indy concat, String.valueOf's rules ("null", a char as itself, Float's and Double's toString); no runtime change.
- (b) CR9b-11 (a)'s runtime static beside `Compiler$AOT/strConcat`: one call, but a runtime member (not light: the
  executable's build).
- (c) `str.concat` (CR9b-11 (b)).
- *Recommended: (a)* in the pilot, (b) if the twin's timings ask for it.

**DECISION CR9b-20: Java's constants.**
- (a) **CR9's `core.const` as it is:** `:type` for Integer, Short, Byte and Float, `:datum` for long, double and boolean, a
  char an i32 converted to u16, a string `String.intern`'d by a call; core keeps its version.
- (b) New `core.const` attributes (`:intern`, `:type` for every box), a new core version: one operation a constant, the doc naming them.
- *Recommended: (a).* Note: `core.const`'s doc does not name CR9's `:type`, `:class` and `:var` either; documenting them is a
  core bump whichever is taken, left to the merge with queue 705.

**DECISION CR9b-21: places.**
- (a) **flat's and cstruct's `place.local`, `place.get`, `place.set` as they are** (a frame slot), not defined again in
  managed: place keeps its version, and CR8's bound fixtures (whose keys hold the dialects' versions) stay valid.
- (b) CR9b-3 (a)'s wording, the three in managed.edn: a new place version, and `bin/core-kernel bound-gen` regenerates
  test/core/bound/*.core and go/arbace/corebound/adapters.ae.
- *Recommended: (a).*

**DECISION CR9b-22: the unit's grain in the pilot.**
- (a) **One `unit.java` per nest per `define!` call** (the classes javac compiles together), a body built later (a
  `<clinit>` whose class waited for a sibling) a unit of its own.
- (b) One unit per nest across the test, its regions added as built: a unit's text then changes after it is loaded.
- *Recommended: (a).*

**DECISION CR9b-23: what the pilot refuses.**
- (a) **Refused by name until a program needs them:** `:normal-finally` (try-with-resources' closing), `assert`,
  `fi-adapter`, serializable lambdas and method references (JCS169's `SerializedLambda`), a variable-arity method reference.
- (b) Lowered now, untested: a lowering no verdict holds.
- *Recommended: (a)*, each a `:core-refused` row when the level grows to the essential set (CR9b-14 (a)).

### 24.5 The main host's runs (x86_64)

The executable is unchanged by this branch (arbace.kernel.java and corejrt.ae are tools' namespaces, run.ae and java-check
scripts), but the tables changed (dc 5, num 6, obj 6, scf 6, unit 8) and `dc.wind`'s rule with them, so: `bin/java-check
--levels core` on the gate's executable (JAVA_CHECK_EXE unset), then `bin/java-check --essential` and `--judge` (run.ae's
other paths), `bin/core-kernel clojure-sample` with the twin (the twin does not carry dc 5's `dc.wind`, nor the Java steps:
the twin's own follow-up), `managed-sample`, `scheme-sample` and `bound` on linux-amd64, and the gate's java-check-judge and
claude-md steps. No fixpoint is needed for this branch alone (no Go forms changed). The next step, CR9b-14 (a): the core level
on the essential set, its refusals the next node kinds, then the twin.

### 24.6 `scf.block` and `scf.switch` defined once (queue 713, branch scf-unify-713-1217 from 512b4a0e3, this host: arm64, light runs)

When the CR11 line and CR9b's pilot merged, `scf.block` and `scf.switch` each had two definitions: cr11.edn's (Wasm's and
OCaml's: `:depth`, `:exit`, `:on :ocaml`) and managed.edn's (709's, Java's: `:label`, `:cases`). flat.edn and cstruct.edn
define `scf.switch` as well (C's). The survey, every table that defines one of them and every user:

| Operation, table | Attributes | Lowering (writes) | Evaluator (reads) |
|---|---|---|---|
| `scf.block`, cr11.edn (`:crops 8`) | operands the body's entry arguments, `:bt`; a break `:depth N` | arbace.kernel.wasm: `block` (one region, `:bt`), `br` and its forms `scf.break {:depth}` | corewasm: the region, a break's depth resolved at load |
| | `:exit N :vars`, two regions (body, handler); a break `{:exit N}` | arbace.kernel.ocaml: `staticcatch`, `staticraise` (and its lift) | coreocaml: `attrInt "exit"` on the block and the break |
| `scf.block`, managed.edn | `:label L`, one region; a break `{:label L}`, its operand the value | arbace.kernel.java: `label`/`break`, for-each, `recur` to a loop's block | corejrt.ae: `(:label a)`; corejrt's Go twin does not run the Java steps |
| `scf.switch`, cr11.edn (`:crops 12`) | `:on :ocaml`: `:numconsts :consts :numblocks :blocks`, `:fail true`; `:on :string`: `:cases [S...]`, `:default true` | arbace.kernel.ocaml: `switch`, `stringswitch` (and the lift) | coreocaml: `switchNode` |
| `scf.switch`, managed.edn | `:cases [[V...]...]`, the region after the cases the default, `:default I` a case's region | arbace.kernel.java: `switch` on an i32 | corejrt.ae: `:cases` (`:default I` not read: such a unit refused) |
| `scf.switch`, flat.edn (`:kinds [sw]`) | one region, the body; `:cases [[LO HI CODE]...]`, `:default CODE`, `:unsigned` | arbace.kernel.c (raising ci's `sw`) | coreflat's loader; flatc, c's checks |
| `scf.switch`, cstruct.edn (`:rule :switch`) | one region, the body holding `scf.case`/`scf.default`; the form's attributes | arbace.kernel.cstruct | cgo, c2r (their printers), the census |

Every definition has `:control #{}`, `:family :value` and `:recursive true`; the control checker took cr11.edn's where two
tables define a name (arbace.kernel.control/defs, the later table's), so no mark moves. coremanaged (Scheme's evaluator) and
the Clojure lowering use none of them.

**What differs, on the evidence.** Of `scf.block`: how a break names its block (Java's label, a string; OCaml's static exit
number, an integer; Wasm's relative depth, the block naming none) and whether a handler region takes the break's operands
(OCaml's static catch) or they are the block's results (Java's, Wasm's). The first is one need with two spellings, `:label`
and `:exit`, beside a second addressing, `:depth`; the second is the one-region form being the two-region form with the
identity for its handler. So one operation. Of `scf.switch`: the same names with different shapes, `:cases` a vector of key
vectors (Java) against a vector of strings (OCaml's `:on :string`), and `:default` an index (Java) against `true` (OCaml),
the region after the cases implicit in Java's and explicit in OCaml's, `:fail true` OCaml's name for the same region under
`:on :ocaml`. C's `scf.switch` is the candidate's other shape (candidates.edn's `scf/switch`: "fall-through an attribute"):
one region, its labels the cases, told apart from the managed form by its region count and its table.

**As built (CR11-U1 (a), CR11-U2 (a)).** One definition each in test/core/managed.edn, beside `scf.break` and `scf.loop`,
carrying cr11.edn's `:crops` (CR11-5's evidence); cr11.edn's two removed.
- `scf.block`: its first region the body, its operands the body's entry arguments (`:bt` their type); a break names it by
  `:label` (Java's label, OCaml's exit number) or reaches it by `:depth` (Wasm's); with a second region, the handler, a break's
  operands are the handler's block arguments (`:vars`) and the value the body's or the handler's. OCaml's `:exit N` is now
  `:label N` on the block and on its `scf.break`.
- `scf.switch`: `:cases [[K ...] ...]` each case region's keys, integers or, `:on :string`, strings (OCaml's
  `stringswitch` now writes `[[S] ...]`); `:on :ocaml` keeps `:consts`/`:blocks` (OCaml's two key spaces, CR11-O4 (a));
  `:default true` the region after the cases (OCaml's `:fail true` now `:default true`; Java's now writes it), `:default I`
  case region I (Java's default label on a case), no `:default` no such region.
- The users: arbace.kernel.ocaml's lowering and lift, coreocaml (`"label"`, `"default"`, a string case's key vector),
  arbace.kernel.java (`:default` always written), corejrt.ae (`:default` read, `true` or an index, a value no case takes an
  error; a block of another shape and a switch `:on` a kind other than integers refused by name). Wasm's lowering and corewasm
  are unchanged (`:bt`, `:depth`). test/core/kernel/ocaml_sample.core lowered anew: three lines (`:label 13` twice, the
  string cases).
- Versions (CR11-W9 (a)): only scf's definitions changed, **scf 7** (a0cc5ae0...); dialects.edn linear, the old ones kept;
  bound's keys held (no bound-gen).

**The proof** (this host, stage 0, taskset -c 0-3, GOMAXPROCS=2, ulimit -v 8 GiB): every check of both lines at 512b4a0e3
and after, the same: check, enc (69), units, control, scheme-sample, managed-sample, bound, bound-sample, wasm-sample,
wasm-run-sample, `wasm --step 10` (214 modules equal), `wasm --run --step 10`, ocaml-sample (24), `ocaml --step 10` (35 units:
32 equal, 3 refused effects), ocaml-run-sample (8 controls), `ocaml --run --step 10` (28 programs: 24 equal, 4 refused),
`clojure-sample --no-twin` (12 namespaces, 0 failed), `bin/java-check --levels core` (8 of 8). The OCaml evaluator built
afresh with the changed coreocaml (bin/lib/core/ocaml-build: printed by repr/go and compiled by TamaGo's go), its baseline
the same inputs' build. C's checks not run: flat.edn, cstruct.edn and their users unchanged.

**The main host's runs** (x86_64): the OCaml evaluator rebuilt (coreocaml changed) and `ocaml --run --record` judged against
its record, `ocaml-run-sample`; `bin/java-check --levels core` on the gate's executable; the core's steps whose keys moved
(scf 7). No fixpoint for this branch alone: corejrt's Go twin is unchanged and coreocaml is not in the executable.

### 24.7 Decisions queue 713 adds (CR11-U1 to CR11-U3), not taken: what is built carries the recommended option

**DECISION CR11-U1: `scf.block`.**
- (a) **One operation, one target attribute:** `:label` names the block for Java and OCaml (the static exit's number), `:depth`
  reaches it for Wasm; one region, or two with a handler that takes the break's operands. OCaml's units re-encoded (`:exit`
  to `:label`), its evaluator with them.
- (b) One definition, each crop's spelling kept (`:label`, `:exit`, `:depth`): the text unified, no unit changed, but two
  names for one need.
- (c) Two operations: `scf.block` (one region: Java's, Wasm's) and a `scf.catch` of two regions (OCaml's static catch): the
  handler's form kept apart, though Wasm writes the same thing as two nested blocks.
- *Recommended: (a)*: CR11-5's rule counts the candidate `scf/block` once (8 crops) and each need gets one name; the handler
  region is the one-region form's generalization, not another meaning.

**DECISION CR11-U2: `scf.switch` in the managed world.**
- (a) **One operation:** `:cases [[K ...] ...]` for every key kind (`:on` absent integers, `:on :string` strings),
  `:on :ocaml`'s `:consts`/`:blocks` kept as its two key spaces, `:default true` (the region after the cases) or `:default I`;
  OCaml's string cases and `:fail` re-encoded, Java's default region marked.
- (b) One definition with each crop's shapes kept, `:on` telling them apart: no unit changed, but `:cases` and `:default`
  each meaning two things.
- (c) `:on :ocaml` a name of its own (its two key spaces and `obj.is` inside the dispatch).
- *Recommended: (a)*: one candidate (12 crops), one attribute a need; OCaml's two key spaces are an attribute of the
  dispatch, as CR11-O4 (a) took.

**DECISION CR11-U3: C's `scf.switch` (flat.edn, cstruct.edn) beside the managed one.**
- (a) **Kept as the same operation's one-region form** (the body, its labels or `scf.case`/`scf.default` the cases,
  fall-through by the body's order), told apart by its region count and level; its tables and users unchanged.
- (b) A name of its own for one of the two shapes (Q6: where the shape differs, a name of its own), for instance MLIR's
  `scf.index_switch` for the region-per-case form: C's and the managed units re-encoded.
- (c) One shape for both, C's lowered to regions per case with fall-through an attribute (candidates.edn's wording).
- *Recommended: (a)* now, as the merge left it; (b) or (c) when one lowering must read both (CR12's back end), the user's to
  rule against Q6.

### 24.8 Phase 2: java-check's essential set on the core (queue 718, branch cr9b-p2-718-1217 from 41edd602f, this host: arm64, stage 0, light runs)

CR9b-14 (a)'s next step: the 428 tests of test/java/essential.txt (8 jls, 120 hotspot, 160 jdk, 140 langtools; every one
passing at interp) at the `core` level on corejrt.ae, each judged by its own verdict against its row, a refusal its class.

**The level.** `bin/java-check --levels core --essential` runs the essential list as a partial run (`--essential` was refused at
`core` before): a core-refused test is its recorded class `:core-refused`, not an essential failure (CR9b-29 (a)); every core
run is a partial one for `--save` too. test/java/check-core.edn now holds the 428 rows (the 8 jls rows among them, unchanged).

**The verdicts** (stage 0, `JAVA_CHECK_INTERP_CPUS=4`, `--jobs 2`, `taskset -c 0-3`, GOMAXPROCS 2):

| state | pass | core-refused | fail | timeout | load-failed | wall |
|---|---|---|---|---|---|---|
| 41edd602f with the level (8d247923a) | 411 | 14: try's `:normal-finally` 6, assert 4, set-local 2, a serializable lambda 2 | 1 (t05859) | 1 (t05534) | 1 (t06197) | 428 s |
| the lowering's gaps filled (0dfc5278a) | 428 | 0 | 0 | 0 | 0 | 327 s, 332 s |

Against the JDK's record (the oracle tier) 427 agree; t05384 (Bug4736959) passes by its own verdict, its stdout differing from
the JDK's record's (interp's row is a pass; its oracle-tier agreement was not run here).

**The gaps, biggest first**, each with its control (`ARBACE_CORE_CONTROL`, arbace.kernel.java's list) and the verdicts it moves:

| gap | programs | the change | control: verdicts moved |
|---|---|---|---|
| try's `:normal-finally` (with-resources' closing) | 6: t04593 t05583 t05976 t05977 t05980 t05981 | an inner `dc.wind` whose after region runs the closing when an i1 `place.local`, cleared first by the prompt's handler, still holds true: after the body's normal exit and its jumps, never after an exception; an exception of the closing leaves the try, the catches not around it (interp's `Try.nfin`; CR9b-28 (a)) | `nfin` (dropped): t05976 fail ("found 0" closed resources); `nfin-always` (run after an exception too): t05981 fail |
| assert | 4: t04573 t04579 t06154 t06155 | javac's shape: `obj.get {:member "C/$assertionsDisabled" :static true}`, `scf.if`, the test, an AssertionError `dc.abort`'d; the world answers the flag as interp's `AssertOn` (disabled once the class's initialization completed, enabled while it runs), with no initialization of its own; an interface's holder none, as interp (CR9b-25 (a)) | `assert` (the guard dropped, the error thrown): t06154, t06155 fail (t04573's and t04579's asserts are on paths not run) |
| a captured value's field index (a bug of the pilot's) | 2: t06155 (with assert), t06197 | `field-name` finds the field by interp's `:field-index` (the superclasses' fields counted first), not by its position among the class's own: a local or anonymous class whose superclass has fields | `capture-index` (the old lookup): t06155, t06197 load-failed |
| a `set!` as a call's receiver (a bug of the pilot's) | 2: t04894 t04908 | `mutables` walks an invoke's and a field's `:target` when it is a node (a loop's or a label's `:target` is its record), so the local is a place | `mutables`: both core-refused; `set-value` (a set!'s value the place's old one): both fail with an NPE |
| serializable lambdas and method references | 2: t04764 t06199 (neither serializes) | lowered as any lambda, the class implementing Serializable as interp's `lambda-markers` make it; its `writeReplace` (set as interp's `serial-lambda!` sets it, when the world has SerialLambdas) refuses at run time by name: `java-check: core-refused: serializable-lambda`, status 125, uncatchable (`refuse-at-run!`), since the closure's captures are a frame's copy, not SerializedLambda's captured arguments (CR9b-24 (a)). A probe that writes one (`.tmp/q718/probe/forms/p718`) gives the refusal on the core and "written" on interp | `serializable` (refused at lowering, the pilot's): both core-refused |
| a synthetic null check | 1: t05859 | `Objects.requireNonNull` called, its operand the value (javac's shape, interp's `NullChecked`), not `obj.cast :non-null`: the NullPointerException's trace holds requireNonNull's frame, which t05859 looks for; a bound method reference's receiver the same (CR9b-26 (a)) | `null-check` (the cast): t05859 fail |
| a value kept reachable by the frame | 1: t05534 (HashMapCloneLeak waits for a WeakReference cleared) | corejrt.ae clears, in a Java unit, the slot of each value a block defines after the operation that uses it last (in its operands or its regions', transitively), when that operation completes normally; a block's arguments are never cleared (scf.continue and a handler write them), and a Java closure's copy keeps what it captured (CR9b-27 (a)). The SSA frame held every value until the method returned, the clone's original map with it | `keep-values` (the evaluator's): t05534 timeout (20 s, then 40 s) |

**The paths no essential test had reached** (the census: `ARBACE_CORE_CENSUS` now also names a directory, one file a process;
the whole set's in .tmp/q718/census-sum.txt):
- `dc.wind` (a finally): lowered in 7 programs (t04271 t05003 t05570 t05592 t05594 t05987 t06075); the control `finally` moves
  t05987 (differ: "hello" for "x") and t06075 (timeout). These are its first verdicts.
- `obj.monitor`: 14 `locking`s in 8 programs and one synchronized method (t03413); the control `monitor` (the region run
  without the lock) moves none: no essential test calls wait or notify under a lock or depends on exclusion, a gap of the set.
- labels and breaks: `label` in 1 program, `break` 17 times in 12; the control `break` (a for-each's break its continue, a
  value-less loop's its next turn) moves t03867, t04302 and t04633 (timeouts): the first verdicts on Java's labelled `scf.break`.
- `scf.switch :default I` (713's path): no essential test has a default label in a case with others (the census counts
  `[:switch KIND :default-index]` 0, `:default-region` 59). A probe (`.tmp/q718/probe/forms2/p718b`: `(2 :default)` in an int
  switch, `("b" :default)`, `(GREEN :default)`, `(nil :default)` in a pattern switch) lowers all four kinds to `:default I`
  and prints interp's output exactly; no verdict holds it yet.
- Not met by the 428: `fi-adapter`, `var-deref`, `var-invoke`, a variable-arity method reference (still refused by name,
  CR9b-23 (a)).

**Nodes lowered** over the 428 (the census, a coerced constant once): const 10,364, local 7,755, invoke 5,733, new 2,552,
set-static 2,413, do 1,609, arith 1,515, get-static 1,306, if 1,303, let 1,090, compare 1,044, convert 916, ctor 815, set-local
767, this-path 712, get-field 666, throw 573, cast 511, java-str 485, recur 452, loop 423, aget 382, set-field 328, array-init
316, try 293, not 211, lambda 201, clinit 172, new-array 154, method-ref 114, aset 105, for-each 90, class-lit 85, identical?
80, alength 79, switch 59, nil? 58, and 57, return 46, or 42, null-checked 34, bool= 25, assert 20, break 17, monitor 14,
if-instance 13, instance? 12, outer-param-path 10, ctor-call 3, label 2; derived: bridge 43, record-object-method 27, the
enum's values, valueOf and $values 26 each, record-accessor 11.

**The tables are unchanged:** every change is the lowering's choice of existing operations (`place.local`, `dc.wind`, `obj.get`,
`obj.call`) or corejrt.ae's evaluation, so no dialect's SHA moved and no version was raised.

### 24.9 The twin and the main host's runs

**The twin** (go/arbace/corejrt, built into stage 0's program as .tmp/core-corejrt/corejrtrun on the main host) runs CR9's 24
operations and none of the Java steps. For the 428 on the twin it needs (items 1 to 4 written by queue 722, §24.11):
1. the Java steps of corejrt.ae's `cr9b-step` in Go forms: `core.const {:class}`, a value-less `core.return`, `place.local`,
   `place.get`, `place.set`; `scf.block` and `scf.break {:label}`, `scf.loop`/`scf.continue` with `:label`; `scf.switch`
   (`:cases`, `:default` true or I); num 6 at Java's types (`:div-zero`, `:mask`, `:sat`, fmod, i32 and f32, every `ne`);
   `obj.eq`, `obj.array-get`/`-set` (`:store-check`)/`-len`, `obj.array-new` (`:dims`); `obj.monitor`; and the world's
   `obj.call`, `obj.new`, `obj.get`, `obj.set`, `obj.cast`, `obj.is`, `obj.closure {:iface}`;
2. dc 5's `dc.wind` (the after region on every exit, an exit of its own replacing the pending one), which the twin lacks
   since 709;
3. a `load-java-unit` of a unit text and a world (the map of arbace.kernel.java's functions, called as IFns), interned as
   `arbace.kernel.corejrt-go/load-java-unit`, and arbace.kernel.java's `load-entries!` preferring it when present (as
   clojure_check's `twin-load`);
4. CR9b-18's frame copy at a Java closure's creation, and CR9b-27's dead values cleared;
5. then, on the main host: `bin/core-kernel corejrt-build`, and `bin/java-check --levels core --essential` with
   `JAVA_CHECK_EXE=.tmp/core-corejrt/corejrtrun`, every row against check-core.edn, the controls above on it, and its time
   per test against interp's.

**The main host's runs** (x86_64): the 428 at `core` on the gate's executable (JAVA_CHECK_EXE unset) and then on the twin (above);
java-check's other levels unchanged by this branch but run for the record: `bin/java-check --essential` (interp) and `--judge`,
`--essential-compiled`; the gate's java steps (java-check, java-check-judge, java-compiled) and claude-md. The executable's Go
forms are unchanged (arbace.kernel.java and corejrt.ae are tools' namespaces, run.ae and java-check scripts), so no fixpoint is
needed for this branch.

### 24.10 Decisions phase 2 adds (CR9b-24 to CR9b-29), not taken: what is built carries the recommended option

**DECISION CR9b-24: serializable lambdas and method references.**
- (a) **Made as any lambda** (the class Serializable as interp's markers make it), **their `writeReplace` refusing at run time
  by name** (`core-refused: serializable-lambda`, status 125, past any catch of the program's).
- (b) The JVM's SerializedLambda: explicit captures (the closure's operands, CR9b-18 (c)) and the body a region the unit names,
  registered with SerialLambdas (capturing class, implementation, captured arguments), its factory making a closure of the
  captured arguments.
- (c) Refused at lowering, the pilot's CR9b-23 (a): two essential tests refused that never serialize.
- *Recommended: (a)* now, (b) when a program of the record serializes one.

**DECISION CR9b-25: assert.**
- (a) **javac's shape,** `obj.get` of the class's `$assertionsDisabled` and the test, the world answering the flag as interp's
  AssertOn (disabled once the class is initialized).
- (b) A runtime call of the class's initialization state (a member of interp's Klass): the same answer, a member no Java code
  names.
- (c) Assertions dropped, as when disabled: wrong while `<clinit>` runs (interp's t06029, the user's 2026-11-23).
- *Recommended: (a).* When the classes are the core's (CR9b-1 (b)), `$assertionsDisabled` becomes a real static set by
  `<clinit>`, as javac's.

**DECISION CR9b-26: synthetic null checks.**
- (a) **`Objects.requireNonNull` called** (javac's, interp's `NullChecked`): its frame in the exception's trace.
- (b) The brief's `obj.cast {:non-null true}`, the evaluator adding requireNonNull's frame to the trace.
- *Recommended: (a).* (b) hides a call the program observes.

**DECISION CR9b-27: what a frame keeps reachable.**
- (a) **The evaluator clears a value's slot after its last use in its block** (Java units; block arguments kept; a closure's
  copy keeps its own), as a JVM frame pops its temporaries.
- (b) The lowering marks the last uses (an attribute, or a `core.drop` of the value): explicit in the unit, a new operation or
  attribute (a core bump) that every back end must honour.
- (c) Nothing cleared, t05534 a recorded class (`:core-reachability`): the frame's values live until the method returns.
- *Recommended: (a)* now, as an evaluator's freedom (JLS 12.6.1 lets an implementation drop what no later code reads); (b)
  when a compiled back end (CR9b-15) needs it stated. Clojure's units keep their slots (CR9's live-frame closures read them).

**DECISION CR9b-28: try-with-resources' closing (`:normal-finally`).**
- (a) **An inner `dc.wind`, its after region guarded by an i1 place the handler clears:** no table change.
- (b) A `dc.wind` attribute (`:normal true`: the after region on the body's yield and jumps, not on an abort): one operation,
  dc's version raised, every evaluator taking it.
- (c) javac's desugaring repeated by the lowering (the closing at each exit of the body): no new rule, the code repeated.
- *Recommended: (a);* (b) if a second crop needs the same exit set (Python's `with` is the candidate, CR11).

**DECISION CR9b-29: the essential set at `core`.**
- (a) **A partial run** (`--levels core --essential`): refusals recorded as `:core-refused`, regressions against
  check-core.edn; no gate step yet.
- (b) The essential gate's rule (every test must pass) at `core` now: a gate step `java-check-core` on the main host.
- *Recommended: (a)* until the twin holds the 428 (§24.9), then (b) on the twin.

### 24.11 The twin's Java steps (queue 722, branch cr9b-twin-java-722-1218 from a4f1f1c66, this host: arm64, light runs)

**What the twin now holds** (go/arbace/corejrt, a new file java.ae beside fn, load, read and run): §24.9's items 1 to 4, corejrt.ae's
CR9b section one step for one, each Go form naming its source there. As in corejrt.ae, load.ae's `op` asks the Java steps first
(`javaStep`, cr9b-step's twin: nil when the operation is CR9's alone), in every unit; the world's members only in a unit with a
world, the number rules only in a Java unit.

| corejrt.ae (arbace/kernel/corejrt.ae) | the twin (go/arbace/corejrt) |
|---|---|
| cr9b-step `core.const` (`:class` with a world) | `javaClassConst`, `stClassConst`: a step, the class resolved at its first run (a constant is otherwise inline, CR9-26) |
| cr9b-step `core.return` with no value | `stReturn` with no operand |
| `place.local`, `place.get`, `place.set` (`writer`) | `stPlaceLocal`, `stPlaceGet`, `stPlaceSet` (`placeOf`: the slot d frames up) |
| `scf.block`, `scf.break`; `scf.loop`, `scf.continue` with `:label` (cx `:labels`) | `stBlockL`, `stBreak`, `stLoopL`, `stContinueL`; cx `labels`, a chain of `label` (CR9b-31) |
| `scf.switch` (`:cases`, `:default` true or I, an error past every case) | `stSwitch` |
| `java-num-int`, `java-num-float` (`fmod`), `java-num-cmp`, `java-num-conv` (`d2l`, `d2i`), `int-box`, `float-box` | `javaNumInt`, `javaNumFloat` (`math.Mod`, CR9b-32), `javaNumCmp`, `javaNumConv` (`d2l`, `d2i`), `intBox`, `floatBox`; `jl`, `jd` Compiler$CF$Rt's toJ and toD |
| `obj.eq`, `obj.array-len`, `obj.array-get`, `obj.array-set` (`array-index`), `obj.array-new` (`:dims`) | `stEq`, `stArrayLen`, `stArrayGet`, `stArraySet` (`arrayIndex`), `stArrayDims`, `stArrayOf` |
| `obj.monitor` (`locking`) | `stMonitor` (jrt's MonitorEnter, MonitorExit deferred) |
| the world's `obj.call`, `obj.new`, `obj.get`, `obj.set`, `obj.cast`, `obj.is` (`lazy`, `world-class`) | `stWCall`, `stWAlloc`, `stWGet`, `stWSet`, `stWCast`, `stWIs` (`lazy`: a sync.Once, a throw kept and thrown again as a delay's; `worldClass`); the attributes the runtime's data (`cljOf`) |
| `obj.closure {:iface}` over `(aclone fr)` (CR9b-18); the control live-frame | `stJClosure` over a copy of the frame; `jlam`, a Compiler$AOTRestFn of no required arguments |
| `compile-java-fn` | `javaFn`, `jfn.invoke` |
| `dead-values-cleared` (CR9b-27 (a)); the control keep-values | `deadValuesCleared`, `stKill`, in `block` for a Java unit |
| `dc.wind`, dc 5 (CR9b-7 (a)) | run.ae's `stWind` (CR9b-33) |
| `load-java-unit` | `LoadJava`; the var `arbace.kernel.corejrt-go/load-java-unit` (`loadJavaFn`, each method's function a `jentry`), interned by `Install` |

try-with-resources' closing (CR9b-28 (a)) is the lowering's (an inner `dc.wind` guarded by an i1 `place.local`), so the places and
dc 5's wind are all the twin needs for it. arbace.kernel.java's `load-entries!` takes the twin's `load-java-unit` when the
executable interns it, corejrt.ae's otherwise, or always under `ARBACE_CORE_TWIN=off` (CR9b-30). No table changed, so no dialect
version moved; stage 0 has no `arbace.kernel.corejrt-go`, so every run here stays on corejrt.ae.

**Checked here:**
- The package printed by repr/go and type-checked (go/types, its imports jrt and lang read from the pinned seed's source):
  **0 errors** (`.tmp/p722/tc.sh`, queue 700's script).
- The twin's reader (read.go alone, compiled with the pinned toolchain) reads the 8 jls programs' units (queue 709's
  `ARBACE_CORE_UNITS` dumps) with no atom it would misread (a float, a character).
- The twin's build (`bin/core-kernel corejrt-build` under `ulimit -v 8388608`, GOMAXPROCS 2, 01:17:55 to 01:21:31 UTC, the seed
  unpacked from a pinned copy, no fetch): **stopped by the cap**, as queue 700's: Go's compile of `arbace/jrt` ran out of memory
  at 7.08 GB in use, before the twin's package was compiled. The build, and so every run of the Java steps on the twin, is the
  main host's. No smaller harness runs them: java.go calls jrt and lang throughout, so it links only with them.
- The core's checks against the chain's tip (721's run at a4f1f1c66), all 0 failed, the same lines but times: check, enc (80), units 12, control 11, managed-sample 10, bound 18, `clojure-sample
  --no-twin`, and `java-check --levels core` on the 8 jls programs 8/8 (01:13:45 to 01:17:12 UTC).

**What the main host runs** (x86_64; the twin is linked with jrt there):
1. `bin/core-kernel corejrt-build`.
2. `JAVA_CHECK_EXE=.tmp/core-corejrt/corejrtrun bin/java-check --levels core --essential`: the 428 on the twin, every row against
   test/java/check-core.edn, and its wall time against the same run with `ARBACE_CORE_TWIN=off` (corejrt.ae on the same
   executable) and against interp's.
3. The controls on the twin, each as `ARBACE_CORE_CONTROL=C` on the run of 2: the lowering's (arith, compare, box, catch,
   for-each, switch, clinit, finally, new-order, refuse:try, nfin, nfin-always, assert, capture-index, mutables, set-value,
   serializable, null-check, break, monitor) and the evaluator's (keep-values: t05534 times out; live-frame: t03213 differs), each
   moving the tests it moves on corejrt.ae (§24.3, §24.8).
4. `bin/core-kernel clojure-sample --bench`: the Clojure side of the twin, whose dc.wind and inline regions changed (CR9b-33).
5. Then CR9b-29 (b): `java-check --levels core --essential` on the twin as a must-pass step.

**DECISION CR9b-30: which evaluator arbace.kernel.java's units run on.**
- (a) **The twin's `load-java-unit` whenever the executable interns it** (§24.9 item 3), corejrt.ae's otherwise;
  `ARBACE_CORE_TWIN=off` runs corejrt.ae's on the twin's executable, so both run the same tests on one executable.
- (b) The twin only on request (an environment variable or a java-check flag), corejrt.ae's by default.
- (c) A java-check level of its own (`core-twin`), recorded apart from `core`.
- *Recommended: (a).* (c) if the two ever need separate records.

**DECISION CR9b-31: the twin's labelled break and continue.**
- (a) **A signal of its own for each label** (an int the loader gives, as run.ae's next, yield, return and continue), the label
  chain in the loader's cx: corejrt.ae's marker objects.
- (b) A Go panic recovered at the label: a recover per labelled region, the cost on every run.
- *Recommended: (a).*

**DECISION CR9b-32: Java's floating remainder in the twin.**
- (a) **Go's `math.Mod`:** exact (the dividend's sign, a zero remainder signed as the dividend), NaN for a zero divisor, an
  infinite dividend or a NaN, the dividend for an infinite divisor: corejrt.ae's `fmod` case by case.
- (b) `java.math.BigDecimal`'s remainder through jrt, as corejrt.ae computes it: an allocation per operation.
- *Recommended: (a);* the main host's 428 (t03215 Numbers among them) compare the two.

**DECISION CR9b-33: dc 5's wind in the twin's Clojure units.**
- (a) **One `dc.wind` step for every unit** (corejrt.ae's): a Clojure `finally` has no exit of its own, so its units see no
  change, and the labels are carried by every inline region (scf.if, scf.loop, dc.prompt, dc.wind) as corejrt.ae's `assoc` keeps
  `:labels`.
- (b) The old step (the after region deferred, its signal dropped) kept for Clojure units, dc 5's for Java units.
- *Recommended: (a).* clojure-sample's run on the twin (main host, item 4) shows it.

### 24.12 Monitors that matter, and `:default I` from Java (queue 725, branch cr9b-monitor-725-1218 from 3882b1e5f, this host: arm64, stage 0, light runs)

§24.8 found that no essential test depends on mutual exclusion, so the `monitor` control moved nothing. Six probes now do, in
`test/core/kernel/java_probes` (package `p725`, Java forms written by hand, each class's comment giving its Java, as the VM has no
javac tool executable to read Java; `MAIN.out` beside each is interp's output). They are probes, not essential tests: the
essential list is a record and stays as it was.

| probe | what a wrong monitor changes | interp, corejrt.ae | `ARBACE_CORE_CONTROL=monitor` on corejrt.ae (three runs) |
|---|---|---|---|
| `Counter`: two threads, 100000 each, `synchronized (lock) { n++; }`; `holdsLock` in a block | lost updates; holdsLock | `counter: 200000`, `holds: true` | 160563, 165987, 183511; `holds: false` |
| `Handoff`: one slot, `put`/`take` synchronized with `wait`/`notifyAll`, 2000 values | wait and notify outside the monitor | `taken: 2000 sum: 2001000 in order: true` | IllegalMonitorStateException in both threads, `taken: 0`, status 97 |
| `Reentrant`: synchronized `outer` calls synchronized `inner` and `synchronized (this) { inner(); }`, two threads, 50000 each | reentry; holdsLock in `inner`; lost updates | `reentrant: 200000 held: true` | 181795, 181476, 188119; `held: false` |
| `StaticSync`: a static synchronized method against `synchronized (StaticSync.class)` | the method's lock is the class | `static: 200000` | 154022, 151562, 152561 |
| `ThisVsMethod`: a synchronized method against `synchronized (o)` on the same object | the method's lock is `this` | `this: 200000` | 153425, 154263, 155841 |
| `Dflt`: `case null, default` in a pattern, String and Integer switch, a bare default in the middle of an int switch | (§24.12, `:default I`) | the same 15 lines | — |

Every probe's output on corejrt.ae equals interp's. The control is caught by all five monitor probes. corejrt.ae does not
serialize threads: a Java thread is the host's thread (a goroutine, GOMAXPROCS 2 here), and the counts lost under the control
show the regions interleave; `holdsLock` (Counter, Reentrant) and wait's IllegalMonitorStateException (Handoff) catch the
control even where threads would not interleave. The census of the five: `:monitor` 5, `[:method :synchronized]` 6.

**`:default I` from Java.** The converter (arbace/repr/java/convert.ae, `switch-arms`) writes a bare `default` as the switch's
trailing default wherever Java put it (`case 1: ...; default: ...; case 3: ...` reaches the default region), and an arm labelled
`case null, default` as the label `(nil :default)`, moved after the other arms. So `case null, default` is the one Java way to
`scf.switch`'s `:default I`. `Dflt`'s census: `[:switch :pattern :default-index]` 3 (a String or Integer selector with a `null`
label is a pattern switch), `[:switch :int :default-region]` 1; its 15 lines equal interp's.

**The twin.** Read against corejrt.ae, its monitor needs no fix: `stMonitor` enters with jrt's MonitorEnter and defers
MonitorExit, which runs on a panic (a throw) and on every signal out of the region; wait and notify are the world's calls into
jrt's Object, as on corejrt.ae; a static synchronized method's lock is `core.const {:class}`, the twin's `javaClassConst` through
the world's `class`, the object `synchronized (C.class)` locks. Nothing changed, so no type-check was run. The main host runs
the probes on the twin, after `bin/core-kernel corejrt-build`:

```
p=$PWD/test/core/kernel/java_probes
for m in Counter Handoff Reentrant StaticSync ThisVsMethod Dflt; do
  for c in none monitor; do
    ARBACE_CORE_CONTROL=$([ $c = none ] || echo $c) ARBACE_PATH=$p:$PWD JAVA_TOOL_OPTIONS=-Darbace.spec.skip-macros=true \
      timeout 300 .tmp/core-corejrt/corejrtrun test/java/run.ae --core $PWD --load files $p p725.$m >.tmp/p725-$m-$c.out
    echo "$m $c status $?"; [ $c = none ] && diff .tmp/p725-$m-$c.out $p/p725/$m.out && echo "$m equal"
  done
done
```

Every `none` run equal to its `.out` (status 0); every `monitor` run of the five monitor probes different (Handoff status 97);
then the same with `ARBACE_CORE_TWIN=off` (corejrt.ae on the twin's executable).

**DECISION CR9b-34: where the probes live and who runs them.**
- (a) **Probes in test/core/kernel/java_probes, with their expected output, run by hand** (this section's commands), no step of
  the gate.
- (b) A java-check corpus of its own (`core-probes`): the probes read as tests, recorded in a check file of their own, and the
  `monitor` control's moved verdicts recorded with the others' (`--control`).
- (c) Added to the essential list: refused here, the list is a record.
- *Recommended: (a)* until the twin runs them on the main host; then (b), so the control is checked as the others are.

**DECISION CR9b-35: one `monitor` control or two.**
- (a) **One control, as built:** both a `synchronized` block and a synchronized method lowered without the lock; every monitor
  probe catches it.
- (b) Two, each found apart: `monitor-block` (by reading, Counter, StaticSync and ThisVsMethod would catch it; Reentrant's block
  is inside a synchronized method) and `monitor-method` (Handoff, Reentrant, StaticSync, ThisVsMethod).
- *Recommended: (a);* (b) if a lowering of one ever diverges from the other's.

## 25. CR11: Go's round trip (slice 1, queue 708)

Go is CR11's third crop. Its first slice is the round trip (CR11-3 (a)) of the checked Go forms: each program of goi's corpus
read as Go forms, checked by goi's checker (arbace.go.check), lowered with the checker's types into one core unit, printed,
read back, checked and lifted back to the Go forms, whose forms must equal the input's and whose printed Go text (repr/go's
printer) must be the program's source bytes; the unit must also be its lift's lowering (§23.3's step 6). Built on branch
cr11-go-708-1217 from 45dc94034 (§22's and §23's tip), this host (arm64, stage 0, light runs). The section is §25, not §24:
§24 is left to CR9b, which another branch may write the same night.

### 25.1 The input and the unit (`arbace.kernel.go`)

The input is goi's corpus linux-test as repr/go's native reader converts it in mode `:full` (`bin/repr-go read --full
--corpus linux-test`, .tmp/repr-go/forms/linux-test-full: 1,713 programs, each a package file `go/test/ID.ae` and its files),
so that the forms print back to the Go source byte for byte (doc/go/SPEC.md §10.2). A program's package file is checked as
goi checks it (`arbace.go.check/check-package`, the trees kept), its imports against the standard library's forms of
tamago/goroot for tamago/amd64 (CR11-G2 (a)); a checker error, an unchecked declaration or a file the build constraints leave
out refuses the program (`not-checked`). The forms the checker saw are the ones lowered (the loader's read cache), so each
expression's node is found by the form's identity (§25.2).

One unit a program, header `{:source {:crop :go :unit ID}}`: the type alias `any`, then for each file its top-level forms in
order, the file's first operation carrying `:file` (its path under the corpus): `core.func {:go :func|:method :name N}` for a
function or a method (its region the body; `:extern true` and no region for a body-less declaration), `unit.go {:var true}`
for a package variable (a region an initializer, yielding its values) and `unit.go {:item FORM}` for every other top-level
form (the file's head, imports, types, constants, directives), which the core does not lower in slice 1 (CR11-G8 (a)).

**Variables and places** (CR11-G4 (a), CR11-G5 (a)). Every Go variable is a cell: a parameter's `place.cell {:param N}` of
its block argument, a named result's `place.cell {:result N}`, a local's `place.cell {:name N}` of its initial value; a read
`place.cell-get`, a write `place.cell-set`. A place (an assignment's target, `&`'s operand, a compound assignment's) is a
managed `place.ref` (CR11-9): an object and a path, never an address: `{:var true}` a local's cell, `{:global N}` a package
variable, `{:deref true}` a pointer's target, `{:field F :path P}` a field (P the checker's indices through embedded fields;
`:deref true` through a pointer), `{:index K}` an element (K `:array`, `:slice`, `:ptr-array`), `{:key true}` a map's entry.
`&x` is `place.ref {:addr true}` of x's place: a pointer is a place. Nil and bounds are checked before the place, explicitly:
`obj.cast {:non-null true :raise ...}` of a pointer, `obj.cast {:bounds K :raise ...}` of an array and an index (both its
results), so `place.ref` raises nothing and keeps cstruct's mark `#{}` (the control checker requires one mark a name).

| Go forms (doc/go/SPEC.md §5-§8) | core | attributes, regions |
|---|---|---|
| a literal, `(zero T)`, a constant's name | `core.const` | `:type` (types.TypeString's spelling), `:ty` the scalar (i8 ... u64, f32, f64, i1, str, untyped); `:zero true` (as many results as targets); `:const N` |
| a local's name; a package variable's; a function's | `place.cell-get`; `unit.global-get {:name N}`; `core.fn-ref {:fn N}` | |
| `(+ - * / % << >> bit-and bit-or bit-xor bit-and-not)` | integers `num.int {:op :ty :overflow "wrap"}` (`/` and `%` `:raise`, an unsigned `>>` `:ushr`), floats `num.float`, strings' `+` `str.concat`; n-ary forms chained | others (complex numbers) a call |
| `(== != < <= > >=)` | `num.cmp`, `str.compare`, `obj.eq {:go :ref}` (pointers, channels, maps, functions, slices against nil) | interfaces, structs, arrays a call |
| `and`, `or`, `not` | `scf.and`, `scf.or {:truth :go}` (the second operand a region), `num.not` | |
| a call | `core.call {:callee N}` (a package function), `core.call {:method M :recv ...}` (a method; `:recv-adjust`), `obj.call {:dispatch :interface :member M}`, `core.call-indirect` (any other value; `:spread true`) | |
| `(.-f x)` | `obj.get {:field :path :derefs}`; a method value `obj.closure {:method M :bound true}` | |
| `(aget x i)`, `(subslice x ...)` | `obj.array-get {:raise :kind}`, `obj.map {:op :get :ok}`, `str.index`; `obj.slice {:op :slice :parts}`, `str.slice` | |
| `(lit T ...)` | `obj.new {:go :lit}`, `obj.array-new {:go :lit}`, `obj.slice {:op :lit}`, `obj.map {:op :lit}` (`:keys` when keyed); `&T{...}` `place.cell {:addr :lit}` (`:elided` an element's) | |
| `(conv T x)` | `obj.box {:iface T}`, `num.conv`, `str.transcode {:from :to}` | others a call |
| an implicit conversion to an interface (the checker's) | `obj.box {:iface T :implicit true}` | |
| `(assert T x)` | `obj.cast {:assert T}` (`:ok true` two results) | |
| `(fn [...] ...)` | `obj.closure {:go :fn}`, its region the body | |
| `len cap append copy delete clear close make new` | `obj.slice`, `obj.map`, `conc.chan` by `:op`; `new` `place.cell {:new :type}` | `len` of a string, `min`, `max`, `print`, `complex` and the rest a call |
| `panic`, `recover` | `dc.abort {:tag "go" :raise :panic}`; a call `{:recover :deferred}` | CR11-G8 |
| `(<! ch)`, `(>! ch v)`, `(go call)` | `conc.chan {:op :recv}` (`:ok true`), `conc.chan {:op :send}`, `conc.spawn {:call K}` | CR11-13 (a) |
| `(select ...)` | a call of goi's runtime `["go" "select"]` (its results the chosen index, value and ok; `:select` the clause kinds), then `scf.switch {:on :select}`, `:cases` each clause's index (§25.9) | CR11-G6 |
| `(defer call)` | `dc.wind {:defer true :reenter false :call K}`, no region, its operands the call's; the function's body under `dc.prompt {:tag "go" :frame true}` | CR11-G7 |
| `let`, `let-type` | the bindings' operations, the rest of the block the body (§23's chains); `core.nop {:let-type}` | |
| `set!` (one, many, `op=`), `aset`, `inc!`, `dec!` | `place.cell-set` of a place (`:n N` a tuple assignment, `:with [OP ATTRS]` a compound one, `:imm 1`); `obj.array-set`, `obj.map {:op :set}` | |
| `if`, `when`, `cond` | `scf.if {:truth :go}` (`:when`, `:cond`), an init statement's `scf.scope {:init true}` | |
| `switch`, `type-switch` | `scf.switch {:on :go}` (the clauses' regions, then a key region a case expression, `:cases` their indices), `scf.switch {:on :type}` (`:cases` the checker's types); §25.9 | |
| `for`, `while`, `range` | `scf.loop {:go :for :parts}`, `{:while true}`, `{:range K}` (`:targets`) | |
| `return`, an implicit return | `core.return` (`:implicit true`) | |
| `break`, `continue`, `goto`, `fallthrough`, `label`, `do` | `scf.break`, `scf.continue`, `cf.br {:go :goto}`, `scf.break {:fallthrough true}`, `scf.block {:label L}` (`cf.label`), `scf.scope {:do true}`; L the label's name, a string, and a labelled break, continue or goto carries it as `:label` (§25.9) | |

Every other call (CR11-6 (a)) is `core.fn-ref {:prim ["go" NAME]}` and `core.call-indirect {:via :prim}`: goi's runtime.

### 25.2 The surface (CR11-G3 (a))

The lift does not rebuild Go's syntax from the operations: each operation that stands for a form carries `:form`, the form
with its operands' forms replaced by placeholders, as data (`core.go/arg I` an operand, `core.go/args I` a fragment's items,
`core.go/item I K`, `core.go/body R` a region's statements, `core.go/stmt R` one, `core.go/yield R` a region's value,
`core.go/with-init R` and `core.go/init` an init statement, `core.go/frag ...` several forms, `core.go/v K` a binding's value;
metadata as `(core.go/meta M FORM)`, characters, floats, ratios and decimals as `core.go/char`, `core.go/double`, `core.go/ratio`
and `core.go/decimal` of their text). An operation with no `:form` (a cell of a parameter, a runtime call's `core.fn-ref`) is
silent. A binding's targets carry `:tgt K` and the first `:bind`, the pair's surface, and `:let {:n :meta :vmeta :head}` on
a let's first. The forms' reader metadata (`:line`, `:column`) is kept (CR11-G15 (a)), so the lifted forms equal the input's
with it.

A literal value (a number, a string, `true`, `nil`) is shared by every occurrence, so its node is told by its parent form, then
by its line, then (one parent's twins, `Int64{0, 0}`) by the order the checker met them; when the nodes left disagree on the
type, the program is refused `typed` (CR11-G10).

### 25.3 The judge

1. the unit printed, read back with no problem and printed again to the same bytes;
2. every operation defined by a table of the core (flat, cstruct, managed, control, cr11);
3. the control checker's unit problems (§19.2);
4. lifted: each region's operations read in order, a value pending until an operand takes it (its form put in the taker's
   placeholder), a statement taking the pending values and leaving none, every operand pending or a variable in scope;
5. the lifted forms equal the input's (each form with its metadata), and the read cache's forms replaced by them, repr/go's
   printer (layout `:full`) gives the program's source bytes ($ARBACE_GOROOT/test);
6. the lifted forms checked again by goi's checker, and lowered: the unit printed is the judged text (an operation's name, a
   type, an attribute or an operand the lift does not see is caught here).

A program that is not judged is **refused**, by class: `not-checked` (the checker's error, a file the build constraints leave
out), `not-read` (no package file), `print` (the printer does not give the source: none seen), `typed` (a literal the checker
types two ways at one place, or a form the checker recorded no node for), `generic` (a type parameter's make or composite
literal), `shape` (a form the lowering does not take: `go/id`, a select's receive into a place), `lower` (any other refusal).

### 25.4 The sample and the controls (`bin/core-kernel go-sample`)

test/core/kernel/go_sample/go_sample.go (a struct and its pointer methods, an interface, interior pointers to a field and an
element, a type switch, a range, slices, a map, strings and their conversions, a goroutine, channels, a select, defer, panic by
division, recover, package variables), its forms of mode `:full` (go_sample/forms, read by `bin/repr-go`'s native reader with
a files-mode spec), lowered to go_sample.core byte for byte and judged (314 operations); the ids' order; and 25 controls,
each refused by the step it names: lowerings that drop an operation (the first num.int), change a field's name in its path,
make a send a receive; in the unit, an operation's line removed, a `:type` changed, a constant's `:ty`, a place's `:path`, its
`:field`, a pointer's `:deref` dropped, a send made a receive, a select's clause kinds changed, a `go` made a `defer`, a
defer's `:defer` dropped, the frame's `dc.prompt` made an `scf.scope`, an element's bounds check removed, a division's `:raise`
changed, a type switch made an expression switch, an implicit conversion's interface changed, an operation no table defines,
an operand defined nowhere, two operations swapped, a call's surface changed, an assignment removed (its place and value used
by nothing), a space added; and the Go source with one space more (its forms equal, its bytes not).

### 25.5 New operations and versions

In test/core/cr11.edn by CR11-5 (a) (each with its crops' count from INVENTORY §9): `unit.go` (the crop's unit, as
`unit.wasm`, `unit.ocaml`), `place.ref` (a managed definition, CR11-9: `place/ref`, 4), `obj.slice` (1) and `obj.map` (2)
(CR11-5's listed ones, for the user's ruling one by one: CR11-G9), `conc.chan` (2), `conc.spawn` (6), `str.concat` (5),
`str.index` (3), `str.slice` (2), `str.compare` (4), `str.transcode` (3); a new dialect `str` (version 1). Go's attributes are
written into the definitions they extend (CR11-O12 (a), CR11-G12 (a)): managed.edn's scf.if, scf.loop, scf.scope,
scf.continue, core.const, core.fn-ref, core.return, core.call-indirect, obj.new, obj.array-new, obj.get, obj.array-set,
obj.cast (`:non-null`, `:bounds`, `:assert`), obj.closure, obj.call, obj.eq, num.int, num.cmp, num.conv, place.cell,
place.cell-get and place.cell-set (a `place.ref` their operand); control.edn's dc.wind (`:defer`), dc.prompt (`:frame`),
dc.abort (`:raise :panic`); cr11.edn's scf.switch (`:on :go`, `:type`, `:select`), scf.and, scf.or, scf.block, obj.box
(`:iface`). The operations with no managed definition (core.call, core.nop, core.func, num.not, scf.break, cf.br, cf.label:
C's, in cstruct.edn and flat.edn) keep their definitions; their Go attributes are §25.1's. The dialects whose definitions
changed are raised once each: conc 2, core 5, dc 5, num 6, obj 5, place 4, scf 6, unit 7, str 1; the boundary programs' keys
regenerated (`bin/core-kernel bound-gen`). Merged onto queue 713's tip (§25.9) these became conc 2, core 5, dc 6, num 7, obj 7,
place 4, scf 8, unit 9, str 1, and cr11.edn's scf.switch and scf.block managed.edn's one definition each (§24.6).

### 25.6 As built, and the light proof (2026-12-17, this host)

- `bin/core-kernel go-sample`: 28 judged, 0 failed (the sample byte for byte, the ids, the sample's 314 operations equal, the
  25 controls).
- **Three slices of the corpus** (`bin/core-kernel go --step 5 --from K`, K = 0, 1, 2: 1,029 of the 1,713 programs, every
  fifth from three offsets), GOMAXPROCS 2, GOMEMLIMIT 2GiB:

  | slice | programs | equal | failed | refused | operations | judge | wall | peak RSS |
  |---|---|---|---|---|---|---|---|---|
  | `--from 0` | 343 | 340 | 0 | 3 (shape 2, generic 1) | 43,027 | 42.7 s | 104 s | 1.70 GB |
  | `--from 1` | 343 | 338 | 0 | 5 (not-checked 3, generic 2) | 105,579 | 194.8 s | 256 s | 2.21 GB |
  | `--from 2` | 343 | 337 | 0 | 6 (not-checked 4, generic 1, shape 1) | 48,597 | 47.3 s | 108 s | 1.97 GB |
  | all three | 1,029 | **1,015** | **0** | **14** | 197,203 | 284.8 s | | |

  The refusals: `not-checked` 7 (four programs use `syscall.Mmap`, which tamago's standard library has not, CR11-G2; three
  whose forms record an `:init-order` goi's checker computes otherwise); `generic` 4 (a type parameter's `make` or composite
  literal, CR11-G14); `shape` 3 (`go/id`, an identifier spelled as a universe name that names something else (2); a select's
  receive into a pointer's target, gcc61253). `print` and `typed`: none in these slices. cmplxdivide (15,000 calls of goi's complex division) is 148 s
  of slice 1's judge.
- The census of the three slices: core.const 29,719, unit.global-get 20,898, place.cell-get 19,284, scf.yield 16,894,
  core.call-indirect 15,429, core.fn-ref 15,084 (goi's runtime and function values), place.cell 9,299, unit.go 6,901,
  core.call 6,400, place.ref 5,445, obj.new 5,328, num.float 4,387, num.int 4,067, obj.box 3,936, place.cell-set 3,785,
  core.func 3,698, core.return 3,588, num.cmp 2,539, scf.if 2,379, obj.slice 1,853, obj.array-get 1,601, num.conv 1,347,
  core.nop 1,295, obj.cast 1,281, dc.abort 1,206, obj.get 1,185, obj.closure 1,009, scf.scope 989, scf.loop 951, obj.map 946,
  conc.chan 652, num.not 428, obj.array-set 342, obj.array-new 336, scf.or 333, dc.wind 272, str.concat 270, obj.call 269,
  str.compare 264, scf.switch 222, dc.prompt 213, scf.and 192, conc.spawn 173, obj.eq 147, str.transcode 138, scf.break 76,
  str.index 45, str.slice 33, cf.br 29 (and the rest fewer).
- The core's checks after it: check, enc, units, control, scheme-sample, managed-sample, bound (after bound-gen),
  bound-sample, clojure-sample (as it is), wasm-sample, wasm-run-sample, ocaml-sample, go-sample.

**The main host's runs:** `bin/goi check` or `bin/repr-go read --full --corpus linux-test` (if .tmp/repr-go/forms/linux-test-full
is stale), then
`bin/core-kernel go --record` (the whole corpus, 1,713 programs; writes test/core/kernel/go-results.edn, which later runs are
judged against; about 9 minutes here by estimate: the three slices' 285 s of judging scaled to 1,713 programs, and a minute to
load), and `bin/core-kernel go-sample`.

### 25.7 The gate step, designed, not added

In test/gate/steps.edn beside goi's steps (Go has no crop fragment: its steps are the core's), `:full` (CR11-3 (a)), after
goi-check-full, whose `bin/goi check` keeps .tmp/repr-go/forms/linux-test-full by its key (`refresh_corpora`). Its memory
from the slices above (one judge, 2.21 GB at most with GOMEMLIMIT 2 GiB):

```clojure
{:name core-go :mem-gib 3 :phase :full :chain repr-go :needs [goi-check-full]
 :cmd "bin/core-kernel go-sample && bin/core-kernel go"
 :hosts [:stage0] :never-loads [arbace.j2g]
 :inputs [:lib-tools :tools :repr-go :goi "bin/core-kernel" "bin/lib/core/go" "test/core/kernel/go_sample/"
          "test/core/kernel/go-results.edn" "test/core/flat.edn" "test/core/cstruct.edn" "test/core/managed.edn"
          "test/core/control.edn" "test/core/cr11.edn" "seed/goroot-test.sha256"]
 :summary ["^core.go|^   FAIL|^   ok   control|^   refused " 40]}
```

`:tools` holds arbace/ (arbace.kernel, arbace.kernel.go, the control checker, repr/go's printer, goi's checker), `:goi`
tamago/goroot's standard library forms, `:repr-go` the reader's scripts; the sources come from Go's test tree at its pin.
Its time: about 9 minutes here (ESTIMATED from the three slices; the main host's record run measures it), so a `:full` step;
`--step` by the night if the tier wants it shorter.

### 25.8 Decisions slice 1 adds (CR11-G1 to CR11-G16), not taken: what is built carries the recommended option

**DECISION CR11-G1: the input.**
- (a) **repr/go's forms of mode `:full` (the native reader's conversion), checked by goi's checker; the bytes the Go source's,
  printed by repr/go's printer from the lifted forms.**
- (b) The corpus of mode `:lines` (goi's own), the bytes the forms' printed text (`k/pr-data`): no Go text in the judge.
- (c) The Go source read by the native reader inside the judge: the reader's cost in every run.
- *Recommended: (a).* It is the crop's REAP round trip with the core between its read and its print.

**DECISION CR11-G2: the standard library the imports are checked against.**
- (a) **tamago/goroot's forms for tamago/amd64** (goi's table, the forms in the checkout), the programs' own files for
  linux/amd64; a program that needs what tamago's library has not (`syscall.Mmap`) refused `not-checked`.
- (b) linux/amd64's standard library as forms (`bin/repr-go read --full` of std for linux): a second tree of forms to keep.
- *Recommended: (a)* for slice 1: 4 of 1,029 programs refused.

**DECISION CR11-G3: how the lift rebuilds the forms.**
- (a) **A surface on each operation (`:form`, the form with placeholders), the lift a generic filling**; step 6 judges the
  semantics the surface does not show.
- (b) A rule a head (§23's tables): Go forms have about 60 heads and mode `:full`'s positions, comments and semicolons on
  every form, which the rules would have to carry anyway.
- (c) The input's forms kept beside the unit: no round trip.
- *Recommended: (a).*

**DECISION CR11-G4: Go's variables.**
- (a) **Every variable a `place.cell`** (parameters, results, locals, a range's, a select's, a type switch's), read and
  written by `place.cell-get` and `place.cell-set`.
- (b) An SSA value for a variable never addressed, captured or assigned (the checker knows which): fewer operations, the lift's
  names then on values.
- *Recommended: (a)* for slice 1; (b) a pass over the unit, or slice 2's choice.

**DECISION CR11-G5: interior pointers and their checks.**
- (a) **A managed `place.ref` (CR11-9), its nil and bounds checks explicit `obj.cast {:non-null}` and `obj.cast {:bounds}`
  before it**, so place.ref keeps cstruct's mark `#{}`.
- (b) `place.ref` carrying `:raise` with the mark `#{:unwind}`: the two definitions' marks would disagree (the control
  checker's rule of one mark a name), or C's place.ref would take a mark it does not need.
- *Recommended: (a).*

**DECISION CR11-G6: select.** (CR11-13 (a): a call unless the user lists it.)
- (a) **A call of goi's runtime (`["go" "select"]`, the comm clauses' channels and values its operands, `:select` their kinds),
  its results the chosen index, the value and ok, then `scf.switch {:on :select}`** whose receive regions take the value and ok
  as block arguments.
- (b) A `conc.select` operation with a region a clause.
- *Recommended: (a).*

**DECISION CR11-G7: defer.**
- (a) **`dc.wind {:defer true :reenter false}` with no region, its operands the deferred call's, pushed on the function's
  `dc.prompt {:tag "go" :frame true}`** (emitted only when the body defers), the calls made when the frame is left.
- (b) `dc.wind` with its three regions, the rest of the function its body: lexical, wrong for a defer in a loop or a branch.
- (c) A call of goi's runtime: the deferred list hidden from the core.
- *Recommended: (a).*

**DECISION CR11-G8: panic and recover.**
- (a) **panic `dc.abort {:tag "go" :raise :panic}`; recover a call of goi's runtime `{:recover :deferred}`** (it answers only
  in a deferred call, which the runtime knows).
- (b) recover as a dc operation (a capture of the aborting value at the frame's prompt).
- *Recommended: (a)* for slice 1; slice 2's evaluator decides (b).

**DECISION CR11-G9: Go's operations.**
- (a) **Operations: `place.ref`, `obj.slice`, `obj.map` (CR11-5's list, each for the user's ruling one by one), `conc.chan`,
  `conc.spawn`, `str.concat`, `str.index`, `str.slice`, `str.compare`, `str.transcode` (by the counts); calls: complex numbers,
  `unsafe`, `min`, `max`, `print`, a string's `len`, interface, struct and array equality, other conversions, select, recover.**
- (b) Slices and maps calls of goi's runtime too (obj.slice has one crop, Go).
- *Recommended: (a)*; the user rules obj.slice, obj.map and place.ref (CR11-5).

**DECISION CR11-G10: a literal's node.**
- (a) **Told by its parent form, its line, then one parent's order; refused `typed` when the nodes left disagree.**
- (b) goi's checker records each literal's node by its position (`:go/apos` or an occurrence index): exact, a change to
  arbace.go.check.
- *Recommended: (a)* for slice 1 (no `typed` refusal in the slices); (b) when the checker is next changed.

**DECISION CR11-G11: struct and array values.**
- (a) **A struct's or an array's value an object (`obj.new`, `obj.array-new`), its copies implied by its `:type`** (a read or
  a write of a value of struct or array type copies, as goi's machine does).
- (b) An explicit copy operation at each copy point.
- *Recommended: (a)* for slice 1; slice 2's evaluator decides.

**DECISION CR11-G12: where Go's attributes are written.**
- (a) **In the managed definitions they extend (CR11-O12 (a)); the operations with only C's definitions (core.call, core.nop,
  core.func, num.not, scf.break, cf.br, cf.label) described here** until a managed definition takes them.
- (b) Managed definitions of those seven now.
- *Recommended: (a).*

**DECISION CR11-G13: types.**
- (a) **`:type` the Go type's spelling (types.TypeString's, as goi's checker prints it), `:ty` the core's scalar where there is
  one, block arguments `any`.**
- (b) A dialect of Go's types (`type/struct`, `type/iface`, ...).
- *Recommended: (a)* for slice 1.

**DECISION CR11-G14: generic code.**
- (a) **Lowered with type parameters' spellings; a type parameter's `make` or composite literal refused `generic`.**
- (b) The checker's instances lowered (one unit a program, each instance a function).
- *Recommended: (a)* for slice 1 (4 of 1,029 refused).

**DECISION CR11-G15: the reader's metadata.**
- (a) **Kept in the surfaces (`:line`, `:column` of every form as read), so the lift's forms equal the input's with them.**
- (b) Stripped, the forms compared without them: smaller units, but the checker's lines and §25.2's lookup then from
  `:go/pos`.
- *Recommended: (a).*

**DECISION CR11-G16: per-iteration loop variables (Go 1.22's).**
- (a) **Not marked: the package's `:config :lang` (in its `unit.go` item) decides, as goi decides.**
- (b) Each for's variable's cell `{:per-iteration true}`.
- *Recommended: (a)* for slice 1; (b) if slice 2's evaluator wants it local.

### 25.9 Merged onto queue 713: Go's switches and labels in the one `scf.switch` and `scf.block` (branch cr11-go-708-on713-1217)

Queue 708 was built from 45dc94034, before queue 713 made `scf.block` and `scf.switch` one definition each in managed.edn
(§24.6, CR11-U1 (a), CR11-U2 (a)). Merged onto 713's tip (d201899de), Go's attributes are written into those definitions,
and Go's lowering (arbace.kernel.go) writes 713's shape; the lift reads only the surface (`:form`), so it is unchanged.

**What 708 wrote, and the evidence.** `scf.switch {:on :go :clauses [N ... :default]}` with a region a case expression and a
region a clause interleaved in source order; `{:on :type :clauses [...] :var B}`, a region a clause, the case types only in the
surface; `{:on :select}`, a region a clause, no keys. 713's shape says which region a value takes by `:cases [[K ...] ...]`
(case region I's keys), `:default I` or `:default true` (an empty region after the cases), and `:on` the key kind. Go's three
switches have three key kinds: an expression switch's keys are expressions evaluated in order until one equals the tag (or,
with no tag, is true), not constants; a type switch's keys are types, matched by the operand's dynamic type (identical, or
implementing an interface; `nil` the nil interface); a select's key is the index goi's runtime returns. The first cannot be
said by constant keys; the second and third can, given a key kind.

**As built (CR11-M1 (a)).**
- `:on :go`: the clauses' regions first, in source order (the default clause's region `:default I`; with no default clause
  `:default true` and an empty region after them), then a key region per case expression, in order; `:cases` each clause's key
  regions by index. The regions are lowered in source order as before (a clause's expressions, then its body), only placed so.
- `:on :type`: `:cases` each clause's types as goi's checker resolved them (`arbace.go.check`'s type-switch node, its clauses'
  `:types`, printed by `type-str`; `"nil"` the nil case), `:default` as above, `:var true` each region's first block argument
  the clause's variable (the empty default region takes it too). A type switch whose checker node is not found is refused
  (`typed`), never lowered without its keys.
- `:on :select`: `:cases` each clause's index (`[[0] [1] ...]`, the default clause's `[]` and `:default I`), its operands
  the runtime's index, value and ok, the regions' block arguments the value and ok.
- `:clauses` is gone; the key regions are `:cases`'s, the region count `(count :cases)` plus one with `:default true`, plus
  the key regions under `:on :go`.

**Labels (CR11-M2 (a)).** 708 already wrote `scf.block {:label L}` for a labelled statement, L the forms' keyword. L is now
the label's name, a string (Java's labels are strings, OCaml's exit numbers integers), and a labelled `break`, `continue` or
`goto` carries it as `:label` (`scf.break {:go :break :label L}`, `scf.continue {:go :continue :label L}`, `cf.br {:go :goto
:label L}`), so a break names its block by `:label` as CR11-U1 (a) requires, not only through its surface. Go's `continue L`
names the loop that the block of label L holds (the block wraps its statement); a plain break or continue (`:go :break`, no
`:label`) leaves the innermost for, switch or select, Go's rule, which neither `:label` nor Wasm's `:depth` says. `scf.break` and `scf.continue` now have a managed definition (709's, §24),
which takes Go's attributes (CR11-G12 (a) waited for one); `cf.br` and `cf.label` stay C's (flat.edn, cstruct.edn).

**Versions.** The chain's dialects.edn kept, one version appended per dialect whose SHA the merged tables move: core 5, dc 6,
num 7, obj 7, place 4, scf 8, unit 9; conc 2 and str 1 are 708's (new on this side, their SHAs unchanged by the merge). 708's
own dc 5, num 6, obj 5, scf 6 and unit 7 never shipped and are dropped (core 5 and place 4 have the SHAs 708 gave them).
Bound's keys held. test/core/kernel/go_sample/go_sample.core lowered anew (two lines: the type switch's and the select's
attributes).

**The proof** (this host, stage 0, taskset -c 0-3, GOMAXPROCS=2): go-sample 28 judged, 0 failed (25 controls);
`go --step 40 --from 7` 43 programs, 41 equal, 2 not-checked, as 708's record; and, for the shapes the slice lacks, 16
programs by `--only` (expression switches with and without a default, type switches, fallthrough, labelled break and
continue, goto): 15 equal. fixedbugs/bug118 (a select of only a default clause) fails the lift ("operand 0 of scf.switch is
used by nothing") with 708's own go.ae as well: its index is no comm's fragment; slice 4 of 708's `--step 5`, which 708 did
not run.

### 25.10 Decisions the merge adds (CR11-M1, CR11-M2), not taken: what is built carries the recommended option

**DECISION CR11-M1: Go's switches in the one `scf.switch`.**
- (a) **One definition, three key kinds by `:on`:** `:on :go` keys the indices of key regions (the case expressions, after
  the case regions), `:on :type` keys the checker's types, `:on :select` keys the runtime's clause indices; `:default` 713's
  (`I`, or `true` with an empty region); `:clauses` dropped.
- (b) 708's shape kept under `:on :go`/`:type`/`:select` (`:clauses`, regions interleaved, no keys): no unit changed, but
  `:cases` and `:default` would not say a Go switch's choice and the definition would hold two shapes.
- (c) Go's expression switch lowered to a chain of `scf.if` (its keys then compared by `num.cmp`/`obj.eq`): the core's other
  operations, but the surface's one statement spread over many operations, and the lift would rebuild it from the chain.
- *Recommended: (a)*: one candidate, one shape; the key regions are the only extension, and only expressions need them.

**DECISION CR11-M2: Go's labels.**
- (a) **The label's name a string on `scf.block`, and `:label` on a labelled break, continue and goto;** a plain break and
  continue Go's innermost rule (`:go :break`, `:go :continue`).
- (b) 708's keyword on the block, the break's target only in its surface.
- (c) Every Go break given a fresh label (Java's lowering resolves each break to a label): no innermost rule, but labels the
  source lacks, which the lift must leave out.
- *Recommended: (a)*: a break names its target as CR11-U1 (a) says when the source names one; (c) when Go's evaluator needs
  every target named.

## 26. CR11: Python's round trip (slice 1, queue 710)

(§25 is kept for queue 708's Go slice.) Python is CR11's crop of the unstructured kind (CR11-10 (a)). Its first slice is the
round trip (CR11-3 (a)) of pyi's IR: each module's code objects lowered into one core unit, printed, read back, checked and
lifted back to the code objects, whose printed text must be the IR's bytes, the unit its lift's lowering (703's judge, §23.3).
pyi and its AOT read the same IR, so their verdicts hold by construction (CR7-S2 (a)). Built on branch cr11-python-710-1217
from ea57a0ed1, this host (arm64, stage 0, light runs).

### 26.1 The input and the unit (`arbace.kernel.python`)

The input is a module's IR text as `bin/pyi ir FILE OUT` writes it (CR11-P1 (a)): the native reader in mode :full, the forms
converted, `arbace.python.compile/compile-module` in mode :exec, printed by `arbace.python/ir-text` (doc/python/PYI-SPEC.md §3:
a code object a map of 19 keys, `:code` its instructions `[OP ARG]`, `:handlers` the exception table's rows `[START END TARGET
DEPTH LASTI?]`, `:lines` and `:positions` an instruction each, nested code objects in `:consts` as `{:code {...}}`).
`arbace.kernel.python ir` makes it in the judging process as bin/pyi ir does (the python-sample check compares the two).

The unit: header `{:crop :python :unit ID}`, the type alias `any`, then one `unit.python` (new, test/core/cr11.edn) a code
object in preorder, `:sym` "co" and "co.I.J..." (I the constant's index), its attributes the code object's keys but `:code`,
`:handlers` and `:lines` (and `:positions` when it is a string), `:flags` a vector (CR11-P11), a nested code object in
`:consts` the symbol of its unit.python, a float `(float "TEXT" f64)` (§2: no doubles in the data). Its region holds the
instructions as blocks (CR11-10 (a)):

- **The stack as values** (CR11-P2 (a)): an instruction's operands the values it reads (those it leaves below, then those it
  pops), its results those it pushes. `copy N` and `swap N` rename the stack and leave a `core.nop {:copy N}` / `{:swap N}`
  with the values they touch, so every instruction keeps an operation carrying `:loc [:py INDEX LINE POSITION]` (CRS13).
- **Blocks**: `b<I>` a run of instructions entered at I, its arguments the stack there; a jump `cf.br`, a conditional jump
  `cf.cond-br [COND ARGS1.. ARGS2..] {:on :false|:true|:none|:not-none|:exhausted :args [N1 N2]}` (`:truth :python` where the
  condition is any object), a fall into the next block `cf.br {:fall true}`; every region entered by a block of no name that
  falls into the first instruction's. A block ends with a terminator (the flow check: cf.br, cf.cond-br, core.return,
  dc.abort, dc.prompt, scf.yield).
- **The exception table as prompts** (CR11-10 (a), CR11-P4 (a)): a row's range `p<S>` a block holding `dc.prompt [STACK..]
  :succ [HANDLER] {:tag "python" :row R :depth D :lasti L}` over a region of the range's blocks, in **pieces**: a piece is cut
  where control enters the range other than from inside the piece, and after an instruction that changes the stack below D.
  Its operands the stack at the piece's entry; its region's entry block takes the values at D and above; the values below D
  stay the p-block's arguments, so an abort to the prompt branches to HANDLER with the first D operands, the raising
  instruction's index when L, and the exception. Branches out of a piece go to the blocks of the regions around it.
- **Unreachable code** (two code objects of the corpus, synth/paths/finally-overrides): its stack depth the least its
  constraints allow (CR11-P10 (a)).

### 26.2 The instruction table

`arbace.kernel.python/table` maps each of the IR's 99 instructions to an operation, fixed attributes saying which instruction
it is, an ARG kind (none, a key, an optional value, a symbol, a count) and the stack effect; the lift inverts it, `python-sample`
checks it is one to one. Runtime calls are CR11-6 (a)'s: `core.fn-ref {:prim ["python" NAME]}` then `core.call-indirect
{:via :prim}`.

| IR | core | which |
|---|---|---|
| `load-fast`, `store-fast`, `delete-fast`, `load-fast-and-clear`, `load-deref`, `store-deref`, `delete-deref`, `load-closure`, `store-cell`, `load-cell-and-clear`, `load-dict-or-deref`, `load-locals` | `place.get`, `place.set` | `:local`, `:cell`, `:deref`, `:closure` I; `:locals`, `:clear`, `:delete`, `:dict`; `:raise` UnboundLocalError or NameError (CR11-11) |
| `load-global`, `store-global`, `delete-global`, `load-name`, `store-name`, `delete-name`, `load-dict-or-global`, `load-build-class` | `unit.global-get`, `unit.global-set` | `:names` I; `:locals`, `:builtins`, `:dict`, `:delete`, `:builtin "__build_class__"`, `:raise` |
| `const` | `core.const` | `:k` I |
| `binary`, `inplace`, `unary`, `not`, `to-bool`, `compare`, `contains`, the containers' appends, `load-attr`, `store-attr`, `delete-attr`, `subscr`, `store-subscr`, `delete-subscr`, `get-iter`, `get-aiter`, `get-anext`, `get-awaitable`, `with-enter`, `async-with-enter`, `with-except`, `format`, `get-len`, `match-class`, `match-keys`, `copy-dict-without-keys`, `unpack-sequence`, `unpack-ex` | `obj.send` | `:msg`, its operator or name index |
| `for-iter` | `obj.send {:msg :next :end true}` then `cf.cond-br {:on :exhausted}` (CR11-P5 (a)) | |
| `is` | `obj.eq {:python true}` | `:not` |
| `check-exc-match`, `match-mapping`, `match-sequence` | `obj.is` | `:except`, `:mapping`, `:sequence` |
| `build-tuple`, `list-to-tuple` | `core.tuple` (new) | `:spread` |
| `build-list`, `build-set`, `build-map`, `build-slice`, `build-interpolation`, `build-template` | `obj.new` | `:class` |
| `build-string` | `str.concat` (new, dialect str; one definition with Go's, §26.7) | |
| `call`, `call-ex` | `core.call-indirect {:apply :python}` (CR11-7) | `:kw` K; `:spread`, `:kw-dict` |
| `make-function` | `obj.closure {:apply :python :code (sym "co.I")}` | `:k`, `:parts` |
| `raise`, `reraise` | `dc.abort {:tag "python"}` | `:raise :raise`/`:reraise`, `:lasti` |
| `return` | `core.return` | |
| `yield-value` | `dc.capture {:shots :one :tag "python-gen"}`, its region aborting to the generator's prompt with `obj.new [K V] {:class "python-yield"}` (§19.1's suspend; CR11-P6 (a)) | |
| `import-name`, `import-from`, `import-star` | `unit.import {:python true}` | `:names`, `:lazy`; `:from`; `:star` |
| `jump`, `jump-if-*`, `nop`, `pop`, `copy`, `swap` | `cf.br`, `cf.cond-br`, `core.nop` | `:discard`, `:copy`, `:swap` |
| `call-intrinsic` | `["python" "intrinsic" NAME]` | |
| `end-async-for`, `get-yield-from-iter`, `yield-from`, `push-exc-info`, `pop-except`, `check-eg-match`, `prep-reraise-star`, `setup-annotations`, `print-expr`, `exit-init-check` | `["python" NAME]` (CR11-P7 (a)) | |

New operations by CR11-5 (a)'s rule (test/core/cr11.edn, each with its INVENTORY §9 count): `unit.python` (the code object;
definitions as `unit.wasm`, `unit.ocaml`), `cf.br` (13 crops) and `cf.cond-br` (8), `core.tuple` (10), `str.concat` (5, a new
dialect `str`). The attributes the table adds to existing operations are in their definitions' docs (flat.edn's place.get,
place.set, core.nop; managed.edn's obj.closure, obj.new, obj.is, obj.eq, core.call-indirect, unit.global-get/-set;
control.edn's dc.prompt, dc.abort; cr11.edn's unit.import, obj.send).

### 26.3 The judge

Per module (`arbace.kernel.python judge ROOT OUT LIST`): lowered (a refusal its class: not-read, invalid, op, arg, data, keys,
lines, positions, depth, unreachable, handler, shape, lower; the driver's no-ir when the reader or compiler refuses the
source), printed, read back and printed again (the same bytes), every operation defined by a table of the core, the control
checker (§17) and unit problems, the flow check (every block ended by a terminator; every operand defined before its use in its
block or a block around it; every branch to a block of its region or of one around it, passing as many values as it takes;
cf.cond-br's operands its `:args`), lifted back to the code objects (in the compiler's key order, CR11-P11), printed: the IR's
bytes; and the unit equal to its lift's lowering.

**The controls** (`python-sample`, each must be refused): faulty lowerings (an obj.send dropped, a call's arguments reversed,
every prompt's handler a block later); edits of the sample's unit (an operation removed, one renamed to an undefined one, an
operand undefined, a binary's operands swapped, a conditional branch's successors swapped, `:on :false` made `:true`, a
prompt's handler moved to a block of as many arguments outside, made a block inside another prompt, a prompt's `:depth` one
more, two prompts' rows exchanged, a call's `:apply :python` made `:exact`, a closure's made `:curried`, an instruction's index
or line changed in its `:loc`, a constant's index changed, a yield's capture `:shots :multi`, a raise aborting to "ocaml", a
fall into the next block removed, a space added); and the IR's text with a space more (its forms equal, its bytes not).

### 26.4 As built, and the light proof (2026-12-17, this host)

- `bin/core-kernel python-sample`: 29 judged, 0 failed. test/core/kernel/python_sample.py (try/except/else/finally, with,
  async for and with, generators, yield from, comprehensions, match, f- and t-strings, closures, nonlocal, classes, del, star
  arguments, except*, a type alias, generics: 96 of the 99 instructions; setup-annotations, print-expr and exit-init-check are
  the compiler's for future annotations, the REPL and none of the corpus) compiled again and equal to python_sample.ir;
  python_sample.core its lowering byte for byte (1,320 operations, 34 code objects); the table one to one; the 23 controls.
- **pyi-aot-essential's programs** (test/python/essential-aot.txt), `python --essential`: **21 units, 21 equal, 0 failed,
  0 refused**; 5,408 operations; 2.5 s the judge.
- **The AOT corpus** (test/python/samples and synth, 151), `python`: **151 units, 151 equal, 0 failed, 0 refused**; 32,075
  operations; 15.7 s the judge, 19 s in all.
- **The stdlib** (the pinned tarball's Lib less Lib/test, 720), two slices: `--step 3`, **240 units, 240 equal, 0 refused**;
  339,202 operations; 204 s in all, peak RSS 1.19 GB. `--step 4`, 180 units, 179 equal, 1 refused (positions:
  Lib/__phello__/ham/eggs.py, an empty module, `:positions nil`), fixed (a nil `:positions` kept as an attribute) and equal
  since. The two slices cover 360 of the 720.
- **Lib/test** (1,153 files), `--lib-test --step 20`: **58 units, 58 equal, 0 refused**; 184,733 operations; 103 s, peak RSS
  1.39 GB. Its badsyntax_ and bad_coding files are no-ir rows (four tried: all refused by the reader or the compiler).
- The operations of the core used (the Lib/test slice's census): obj.send 25,602, core.const 25,305, place.get 22,752,
  core.call-indirect 22,352, core.nop 18,051, cf.br 16,599, unit.global-get 12,565, place.set 6,933, unit.global-set 5,376,
  dc.prompt 5,011, core.fn-ref 3,866 (pyi's runtime calls), core.return 3,574, unit.python 3,145, obj.closure 3,087,
  dc.abort 2,877, cf.cond-br 2,555, obj.new 2,330, core.tuple 1,430, unit.import 700, str.concat 157, dc.capture and
  scf.yield 131, obj.eq 104, obj.is 100.
- The dialects' versions (their tables changed; merged after queue 708, §26.7: cf 3, core 6, dc 7, obj 8, place 5, unit 10, str 2): cf 3, core 5, dc 6, obj 7, place 4, unit 9, and str 1 (new); `bound-gen`
  rewrote test/core/bound/{bzip2,mixed}.core and go/arbace/corebound/adapters.ae (their dialect keys).

**The main host's runs:** `bin/core-kernel python --record` (the AOT corpus and all of Lib: the stdlib's 720 and Lib/test's
1,153, whole; writes test/core/kernel/python-results.edn, which later runs are judged against; about 45 minutes here by
ESTIMATE from the slices: the judge 0.7 s a stdlib module, 1.5 s a Lib/test file), `bin/core-kernel python-sample`, and the
core's checks on linux-amd64 (bound-sample and managed-sample with si's light driver, which this host has not built). No build
of the runtime is needed for this slice (no Go forms of pyi's changed; adapters.ae's keys only): pyi-aot-runtime and the
textsig build stay the main host's when their keys move.

### 26.5 The gate step, designed, not added

In test/gate/crops/python.edn, `:full` (CR11-3 (a)). Its memory: one process at a time (the IR, then the judge), 1.39 GB at
most measured, GOMEMLIMIT 2 GiB:

```clojure
{:name core-python :mem-gib 2 :phase :full :chain python-full
 :cmd "bin/core-kernel python-sample && bin/core-kernel python && bin/core-kernel python --stdlib"
 :hosts [:stage0] :never-loads [arbace.j2g] :pins ["test/python/corpora.edn"]
 :inputs [:lib-tools :tools "arbace/python.ae" "arbace/python/" "arbace/repr/python.ae" "arbace/repr/python/"
          "test/python/samples/" "test/python/synth/" "test/python/essential-aot.txt"
          "bin/core-kernel" "bin/lib/core/python" "arbace/kernel.ae" "arbace/kernel/python.ae" "arbace/kernel/control.ae"
          "test/core/kernel/python_sample.py" "test/core/kernel/python_sample.ir" "test/core/kernel/python_sample.core"
          "test/core/kernel/python-results.edn" "test/core/flat.edn" "test/core/cstruct.edn" "test/core/managed.edn"
          "test/core/control.edn" "test/core/cr11.edn" "test/core/dialects.edn"]
 :summary ["^core.python|^   FAIL|^   ok   control|^   refused " 40]}
```

The IR is the compiler's (arbace/python/) over the reader's forms (arbace/repr/python/), so those are its inputs, not pyi's
runtime (go/arbace/py) nor goi. The stdlib is read from the pinned tarball's extraction (`bin/repr-python pins --fetch`).
Time: about 10 minutes here (the AOT corpus 19 s, the stdlib by ESTIMATE from its step-3 slice), a :full step; Lib/test whole
(about 30 minutes) only in the record, or a `--lib-test --step N` rotation by the night.

### 26.6 Decisions slice 1 adds (CR11-P1 to CR11-P12), not taken: what is built carries the recommended option

**DECISION CR11-P1: the input.**
- (a) **The compiler's IR text, what pyi and its AOT run** (`bin/pyi ir`; made again in the judging process).
- (b) The reader's forms (repr/python's AST): a tree, not the unstructured crop CR11-10 names; the compiler's choices lost.
- (c) CPython's bytecode (dis): the oracle tier's, the host's interpreter.
- *Recommended: (a).*

**DECISION CR11-P2: the operand stack.**
- (a) **SSA values; copy and swap renamings, each kept as a `core.nop {:copy N}`/`{:swap N}` for its index and line.**
- (b) A stack place (`place.get`/`place.set` of slots): every instruction three operations, no data flow visible.
- (c) copy and swap dropped: the lift could not give the instruction back, the IR's bytes lost.
- *Recommended: (a).*

**DECISION CR11-P3: a code object.**
- (a) **One `unit.python` a code object, in preorder in the module's unit, a nested one named by `(sym "co.I")` in its
  parent's constants and in `obj.closure`'s `:code`.**
- (b) Nested regions (a function's code inside its parent's make-function): a closure's code is a constant, shared, not a
  region of one use.
- *Recommended: (a).* As unit.wasm's functions and unit.ocaml's.

**DECISION CR11-P4: the exception table.**
- (a) **A `dc.prompt` a row's piece, the handler its `:succ`, the depth's values the p-block's own, cut where the stack below
  the depth changes** (§26.1). An instruction that changes the stack below D and raises hands its handler the piece's entry
  stack: what the compiler's table means (CPython's: the stack is cut to D whatever the instruction did).
- (b) One prompt a row, its whole range: a range entered in its middle (a loop's back edge, a jump into a try's body) and
  push-exc-info at a cleanup range's start change the stack the handler takes (the first design, pinned to the range's
  entry, was wrong there).
- (c) The table kept as an attribute of the code object: no edge visible to the core's checks, the controls' changed edges
  unseen.
- *Recommended: (a).*

**DECISION CR11-P5: for-iter.**
- (a) **`obj.send {:msg :next :end true}` then `cf.cond-br {:on :exhausted}`.**
- (b) A new `scf.iterate` (Python's alone: CR11-5 (a) refuses it).
- *Recommended: (a).*

**DECISION CR11-P6: yield.**
- (a) **A one-shot `dc.capture` aborting to the generator's prompt "python-gen" with the continuation and the value** (§19.1's
  suspend, as 704's one-shot route; the generator's frame the prompt's).
- (b) A prim call (`["python" "yield"]`): the control the core cannot see.
- *Recommended: (a).*

**DECISION CR11-P7: what the core does not name.**
- (a) **Prims of pyi's runtime (CR11-6 (a)) for the instructions no core operation means**: end-async-for, get-yield-from-iter,
  yield-from, push-exc-info, pop-except, check-eg-match, prep-reraise-star, setup-annotations, print-expr, exit-init-check, and
  call-intrinsic's NAME.
- (b) New operations for them: Python's alone.
- *Recommended: (a).* yield-from and push-exc-info are the next to lower in the core's terms when the evaluator wants them.

**DECISION CR11-P8: frame slots.**
- (a) **`place.get`/`place.set` of the frame's slots (`:local`, `:cell`, `:deref`, `:closure`), as Wasm's locals.**
- (b) SSA values for the fast locals: a slot read after an exception's edge, a del, a cell shared with closures would need
  phi-like block arguments everywhere and the lift would lose which instruction it was.
- *Recommended: (a).*

**DECISION CR11-P9: names and attributes.**
- (a) **By the code object's tables' indices (`:names I`, `:k I`), the tables kept as the unit.python's attributes.**
- (b) By the names themselves: the lift could not give back the index when a name is in a table twice.
- *Recommended: (a).*

**DECISION CR11-P10: unreachable code.**
- (a) **Lowered with the least stack depth its constraints allow, blocks of no predecessor.**
- (b) Refused (class unreachable): 2 code objects of the AOT corpus (synth/paths/finally-overrides f and g).
- (c) Dropped: the IR's bytes lost.
- *Recommended: (a).*

**DECISION CR11-P11: maps' and sets' order.** Arbace's maps and sets keep their insertion order, so the IR's text carries it.
- (a) **The lift rebuilds a code object in the compiler's key order; `:flags` (a set) a vector in the unit; a constant map or
  set whose order the core's printer would change refused (class data); a code object of other key order refused (keys).**
- (b) Byte equality given up for form equality: the round trip's bytes are the record's.
- *Recommended: (a).* No refusal of either class in the corpora.

**DECISION CR11-P12: the versions.**
- (a) **One bump a dialect for the slice** (cf 3, core 5, dc 6, obj 7, place 4, unit 9; str 1 new).
- (b) A bump a table change.
- *Recommended: (a).*

### 26.7 Merged after queue 708: one `str.concat`, Python's `cf.br` beside C's and Go's (branch cr11-python-710-on708-1217)

Queue 710 was built from ea57a0ed1, beside queue 708 (both from CR11's line, neither with the other). Merged onto 708's merge
(§25.9, ae199c3cc), Python's attributes join the definitions Go's already extend, attribute by attribute (control.edn's
dc.prompt and dc.abort; managed.edn's obj.new, obj.closure, obj.is, obj.eq, core.call-indirect; cr11.edn's unit.python,
cf.br, cf.cond-br and core.tuple added after scf.or); flat.edn's Python clauses merged cleanly.

**`str.concat`, defined by both.** 708: `:family :value :effects [[:alloc :heap [:result 0]]] :control #{}` ("Go's +");
710: `:family :value :control #{:unwind}` (BUILD_STRING). The evidence:
- *What each lowering emits.* arbace.kernel.go: `str.concat {}` for `+` on strings (and `+=` through `place.cell-set {:with
  [str.concat {}]}`); arbace.kernel.python: `str.concat {}` for BUILD_STRING, its operands the formatted parts. Neither writes
  an attribute the other lacks.
- *What reads the definition.* arbace.kernel.control: the `:control` mark (`mark`, `pure?`: a value operation of no mark may
  move across a control point; the judges' `unit-problems` only ask that the operation be defined). arbace.kernel.enc: the
  definition's bytes (the dialect's SHA). No checker or evaluator reads a managed definition's `:effects`; flat.edn's table
  check (arbace.kernel.c) refuses a value operation with `:effects` there. There is no Go or Python evaluator of the core yet.
- *Can Python's unwind?* Yes. CPython 3.14.10 (the pinned tarball, sha256 de414a57...): `BUILD_STRING` (Python/bytecodes.c)
  calls `_PyUnicode_JoinArray` and jumps to the error path when it returns NULL; that raises `OverflowError` ("join() result
  is too long for a Python string"), `MemoryError` (`PyUnicode_New`) or, for a piece not a str, `TypeError` (unreachable
  after FORMAT_*): exceptions a `try` catches, through the code object's exception table.
- *Does Go's allocate, or unwind?* It allocates: `runtime.concatstrings` (TamaGo's go1.27.1, src/runtime/string.go) makes a
  new string by `rawstringtmp`, unless one operand alone is non-empty (that operand returned) or all are empty (""). It never
  unwinds: a result too long is `throw("string concatenation too long")` and a failed allocation is fatal, neither a panic
  `recover` sees. CPython likewise returns a lone exact str unchanged.
- *Is either mark wrong?* 708's `:effects` on a value operation is against §7 ("Value operations are pure: no effect"; a
  place operation declares its effects): an immutable string's allocation is not an observable effect (Go's strings have no
  identity, Python's `is` on strs is the implementation's), as `obj.box`'s boxes and 710's `core.tuple` are values with no
  `:effects`. 710's `:unwind` is right for Python; Go's `#{}` right for Go alone, so one definition needs the union.

**As built (CR11-M3 (a)).** One `str.concat` in cr11.edn: `:family :value :control #{:unwind}`, no `:effects`, its doc
naming both lowerings; **str 2** appended (d63516ab...). `str.transcode` (Go's) carries the same misplaced `:effects` and is
left as 708 wrote it (CR11-M3's note).

**`cf.br` and `cf.cond-br` (CR11-M4 (a)).** 713 and 708 define neither in the managed tables; C's `cf.br` and `cf.label`
are flat.edn's and cstruct.edn's (`:control #{:terminator}` and `#{:join}`), and 708's Go writes `cf.br {:go :goto}` and
`cf.label` under them. 710 adds `cf.br` (a branch to a block of a managed region, `:fall`) and `cf.cond-br` to cr11.edn. The
control checker takes the later table's definition (cr11.edn's, arbace.kernel.control's `tables`), with the same mark as C's,
so no mark moves; cr11.edn's `cf.br` now names Go's goto too (`:go :goto :label L`, no successor: a jump to its function's
`cf.label`, C's rule). No `cf.cond-br` elsewhere.

**Versions.** The chain's dialects.edn (§25.9's) kept, one version appended per dialect whose SHA the merged tables move: cf 3,
core 6, dc 7, obj 8, place 5, unit 10, str 2. 710's own cf 3, core 5, dc 6, obj 7, place 4, unit 9 and str 1 never shipped and
are dropped (cf 3's number is 710's, its SHA the merged table's). The boundary programs' keys went stale with the new
versions: `bin/core-kernel bound-gen` rewrote test/core/bound/bzip2.core, mixed.core and go/arbace/corebound/adapters.ae.

### 26.8 Decisions the merge adds (CR11-M3, CR11-M4), not taken: what is built carries the recommended option

**DECISION CR11-M3: one `str.concat` for Go and Python.**
- (a) **`:family :value :control #{:unwind}`, no `:effects`:** the union of the control marks (Python's may unwind, Go's never
  does: a mark is what may happen), the allocation not an effect of a value (§7). Python's lowering unchanged; Go's loses no
  claim a reader uses.
- (b) `:value`, `#{:unwind}` and 708's `[[:alloc :heap [:result 0]]]`: both sides' marks kept literally, but a value
  operation with effects, which §7 and flat.edn's check refuse.
- (c) `:family :place :effects [[:alloc :heap [:result 0]]] :control #{:unwind}`, as `obj.new`: the allocation explicit, but
  two concatenations of the same strings no longer interchangeable, against Go's semantics and CR11's other immutable values.
- (d) Two operations (`str.concat` Go's, `str.join` Python's) or a per-site mark (`:raise`): the checker reads marks from the
  definition alone, and CR11-5 counts the candidate `str/concat` once (5 crops).
- *Recommended: (a).* Note: `str.transcode` (Go's) also has `:effects` on a value; the same rule would drop them (str 3),
  left to the user with this decision.

**DECISION CR11-M4: `cf.br` in the managed world.**
- (a) **cr11.edn's one definition (Python's branches) names Go's goto as well; C's definitions in flat.edn and cstruct.edn
  stay** (CR11-U3 (a)'s rule: C's are the flat and structured worlds' forms), the control checker reading the last.
- (b) Go's goto and label given managed definitions of their own (a `cf.goto`): a name for a jump with no successor, but
  CR11-5's candidate `cf/br` counted twice.
- *Recommended: (a).*

### 26.9 Slice 2: the evaluator, a twin over pyi's machine (queue 717)

Built on branch cr11-python2-717-1217 from 8c3425e54, this host (arm64, stage 0, light runs, CPUs 0-3 shared with two other
agents, GOMAXPROCS 2, every probe under `ulimit -v 8 GiB` and GOMEMLIMIT).

**What it is** (CR11-3 (a), CR11-4 (a)). `go/arbace/corepy` (forms, `go/arbace/corepy.ae`: read.ae the units' reader, load.ae
the loader, run.ae the evaluator, twin.ae the driver's side) reads a unit slice 1 lowered (§26.1, one `unit.python` a code
object) and makes it the code object's native function (`py.NativeFunc`), registered for its IR text with pyi's own AOT
registry (`py.AotRegister`, the natives in the IR's preorder), so it runs on pyi's machine: pyi's frames, value stack, locals
and cells, objects, calls (a Python function's frame pushed and run by pyi's loop, which enters the callee's native at its
PC), exceptions (pyi's loop unwinds by the code object's exception table and enters the handler at its target), generators
(the frame suspended and resumed at its PC) and eval breaker. **Nothing of pyi changes**: the evaluator uses the helpers pyi
already exports for arbace.python.aot's compiled code (`AotCall`, `AotLoadAttr`, `AotForIter`, `AotExec`, `AotReraise`,
`AotTracing`, `AotToLoop`, ...), so pyi's records and keys stay. `bin/lib/core/python-build` prints py and the modules it
imports (libm, expat, pyexpat, pytls) and corepy into `.tmp/core-python/mod` and builds the driver `.tmp/core-python/pycore`
with TamaGo's go (CGO_ENABLED=0), kept while its key holds (about 26 s a build here). `pycore IR FILE [ARGS]` is a compiled
program's process (`py.AotMain`) whose main module's IR is IR; `CORE_PYTHON_UNITS` names an index (HASH COUNT unit, or HASH
COUNT CLASS:WHY for a text the lowering refused; the units beside it), whose texts the evaluator takes wherever pyi reads them
(the main module, the stdlib's imports through the IR cache); `CORE_PYTHON_LOG` gets a line a code object (`core QUAL`, or
`pyi QUAL CLASS WHY`, the code object left to pyi's loop). Without `CORE_PYTHON_UNITS` the driver is pyi's AOT program on its
loop alone (pyi's `PYI_AOT_LOOP`'s reference).

**The machine** (CR11-P15 (a)). The unit's SSA values live where pyi's code keeps them, on the frame's value stack: the loader
replays each block's abstract stack from its block arguments (a p-block's the whole stack, an inner piece's above its depth)
and checks that every operation's operands are the values at the slots the instruction reads; where they are not (a faulty
unit, the controls) it records the moves, and a fall-through that is not the identity is refused (`entry`). Each instruction
is one step of the evaluator's switch over its kinds: the control (`cf.br`, `cf.cond-br` on Python's truth and on None,
`obj.send {:msg :next}` with its exhausted edge as for-iter, `core.return`, `dc.capture` as yield, `dc.abort` as raise and
reraise, the prompts), the stack's own work (`core.nop`'s copy, swap and discard), the constants (`core.const`, the unit's
`:consts` entry put in the code object when it differs) and the locals, cells and globals (`place.*`, `unit.global-*`); the
rest are **leaves**, pyi's helper for that instruction over the operands at their slots (binary and unary operations,
comparisons, calls, attributes, subscripts, imports, with, format, the intrinsics, `core.call-indirect {:via :prim}`), and an
instruction slice 1 kept as a primitive without a helper of its own goes through `AotExec`. Entering a code object at a PC (a
call's return, a generator's resumption, a handler) jumps to that instruction's first step and checks the frame's stack depth
against the unit's (else SystemError, `corepy: QUAL entered at PC with N values, the unit's M`). At each instruction's start
the frame's Lasti and PC are set as pyi's loop sets them, and while a tracing or monitoring tool is set the frame goes on on
pyi's loop (`AotToLoop`), so sys.settrace and sys.monitoring see pyi's events (CR11-P17 (a)).

**The exception table as prompts** (CR11-P14 (a)). The handler table pyi unwinds by is the unit's: each `dc.prompt` gives the
rows of its piece's instructions, its handler the `:succ`'s first instruction, its `:depth` and `:lasti`; the lines come from
the operations' `:loc`. Each is put in the code object only when it differs from the IR's (a unit slice 1 lowered faithfully
changes nothing; a control's moved handler is run as moved). A `make-function` operand's `:code` must name the code object's
own nested unit (else refused).

**Generators as one-shot captures** (P6). `dc.capture {:shots :one :tag "python-gen"}` is yield-value: the value at its slot
returned to pyi's generator machinery with the frame's PC at the capture's continuation, which the next send enters (the
resumed value pushed by pyi, at the slot the capture's result names); yield-from and the async forms are pyi's helpers.

**CR11-P4's handler-stack case** (CR11-P16 (a)). P4 (a) cuts a prompt where the stack below its depth changes; an instruction
that consumes values below the depth D of the piece it is in and may still raise hands the handler, in the core's meaning, the
piece's entry stack (CPython's: the stack cut to D), while pyi's loop unwinds from the stack it left. The loader refuses such
an instruction by name (`handler-stack`: an instruction of a piece whose pops take the stack below D, other than the ones that
never raise: nop, pop, copy, swap, const, the local and cell moves, push-exc-info, pop-except), and the code object runs on
pyi's loop, counted. **The probe**, test/core/kernel/python_p4.py with its hand-edited IR python_p4.ir (CPython's compiler
emits no such table; g's `const` and `load-global` are pushed above a handler of depth 2, the call pops below it and raises):
pyi's loop answers `g raised SystemError pyi: Go panic: runtime error: index out of range [-1]` (its unwinding indexes below
the stack); the evaluator refuses g by name and the run is pyi's, equal; with the refusal left out (`CORE_PYTHON_P4=run`) the
evaluator runs g to `g returned entry`, the core's meaning (the handler's two values the piece's entry stack's). So the two
disagree on such a table, pyi's loop by a crash. The rule is static and conservative: in the corpora one code object meets
it, codeop's `_maybe_compile` (Lib/test's test_site), a `reraise` in a with's cleanup range; with the refusal left out it runs
on the evaluator and test_site's 43 tests stay equal.

**The judge** (CR11-P18 (a)). `bin/core-kernel python --run [--essential | --aot | --stdlib | --lib-test] [--step N] [--from
K] [--reps R] [--only LIST]` (bin/lib/core/python-run): each program's IR from pyi's compiler (the compile server, its IR
cache shared with pyi's), each IR text lowered once into a unit (`arbace.kernel.python units`, kept by the lowering's sources'
key), and each program run twice in the same driver, interleaved: pyi's loop (no units named) and the evaluator (its units,
the stdlib's too with `--stdlib` and `--lib-test`), under one limit (CORE_PYTHON_TIMEOUT, 120 s). A program's row is equal
when the evaluator's own verdict (`arbace.kernel.python run-judge`: the program's status, output and golden as pyi-aot's
check judges them) and its output bytes are the loop's here; pyi's record (test/python's) is compared beside. `--lib-test`
runs test/python/libtest_run.py MODULE on both sides and judges each test by its CASE line, check-lib-test-linux-amd64.edn's
column beside; a module that times out on either side is counted apart. `bin/core-kernel python-run-sample`: the runnable
sample test/core/kernel/python_run_sample.py (calls, closures, classes and super, with, generators with send, throw and close,
yield from, match, raise from, except*, loops, unpacking: 23 code objects) equal and all on the evaluator, the controls, the P4
probe, and the speed program test/core/kernel/python_run_speed.py.

**The controls** (test/core/kernel/python-run-controls.txt, 10, each caught: the run differs from the loop's, or the unit is
refused by name): a wrong exception (chained's `except KeyError` given ValueError), a swapped operand (`-7 // 2` as `2 // -7`),
a handler moved (the lowering's `:edge`), a handler's lasti changed (one value more than its block takes), a generator's
yielded value changed, a changed constant, a branch flipped, the calls' arguments swapped (`:swap-args`), an operation dropped
(`:drop-op`), and the unit withheld (every code object on pyi's loop, the run equal: counted off the evaluator).

**Measured** (pycore here; the times the least of each side's runs, the ratio the evaluator's over the loop's):

| slice | programs | code objects on the evaluator / loop | equal | different | timeout | refused (class) | evaluator / loop |
|---|---|---|---|---|---|---|---|
| `--essential` (00:32-00:33 UTC) | 21 | 277 / 0 | 21 | 0 | 0 | 0 | geomean 0.78, max 1.06 |
| `--aot` (00:33-00:35) | 151 | 1,602 / 0 | 151 | 0 | 0 | 0 | geomean 0.92, max 2.19 (global-nonlocal.py) |
| `--stdlib --step 5` (00:37-00:38; the AOT corpus, its imports on the evaluator too) | 31 | 6,980 / 0 | 31 | 0 | 0 | 0 | geomean 1.62, max 4.08 (and.py: 208 / 51 ms, the start) |
| `--lib-test --step 50 --from 7` (00:39-00:44) | 11 modules, 300 tests | 15,250 / 1 | 299 | 0 | 1 module (test_ftplib, both sides; 1 test counted apart) | 1 (handler-stack) | not measured (one run a side) |
| the speed program (00:58, least of 5) | 1 | all / 0 | 1 | 0 | 0 | 0 | 202 / 196 ms (1.03x) |

Every equal row of the first three passes by its own verdict on both sides, and pyi's record agrees on each (21/21, 151/151,
31/31). In the Lib/test slice the evaluator's outcome is the loop's on all 299 tests; pyi's record (linux-amd64) agrees on 268
of the 297 it holds, the other 29 the loop's here as well (test_ftplib 13 and test_site 14, the sandbox's network and site
directories; test_future_stmt 1, test_platform 1). The stdlib slice's ratio is startup: each run reads and parses the units of
the modules it imports (6,980 code objects in all), lazily, a unit when its code object is first loaded; the first build parsed
the whole store a run (geomean 2.24). Inside CR11-16's factor 3 on every slice's geometric mean and on the speed program; the
one program past it is a 51 ms run. At the commit (2d14b6cc9, 01:07-01:08 UTC) the same runs gave `--essential` 21/21 equal, geomean
1.12 (max 2.40, match.py), and `--aot` 151/151, geomean 1.02 (max 2.65, recursion-limit.py), the speed program 1.06x:
one run a side moves a slice's geomean by about a third on this shared host, so the speed claim is the speed program's
least of five and the slices' order of magnitude. A Lib/test row's time is one run a side, the first side paying the IR cache's first reads,
so it is no measure.

**The main host's runs:** `bin/core-kernel python --run --lib-test` (Lib/test whole: the record's 529 modules), `bin/core-kernel python --run --stdlib` (the AOT corpus's 151 programs with every
module they import on the evaluator), `python --run --aot --reps 5` for the speed, and the sample. No pyi file changed, so pyi's records and gate keys
stay.

### 26.10 Decisions slice 2 adds (CR11-P13 to CR11-P18), not taken: what is built carries the recommended option

**DECISION CR11-P13: where the evaluator meets pyi.**
- (a) **Its own package, `go/arbace/corepy`, given to pyi through its AOT registry (`py.AotRegister`: natives for an IR text's
  code objects in preorder) in its own driver (`pycore`, `py.AotMain`)**: pyi unchanged, its records and keys stay; the C
  libraries' modules pyi's executable links (pyssl, pysqlite3, the compressors' glue, clib, pyctypes) not linked, so a program importing them takes pyi's
  ImportError on both sides alike.
- (b) A hook in pyi's loop, as oi's `TwinCompile` (707): pyi's package and every executable that embeds it rebuilt, its key
  moved, for nothing the registry does not already give.
- (c) The evaluator inside package py: pyi's internals reachable, but pyi's key carries the core's code.
- *Recommended: (a).*

**DECISION CR11-P14: the exception table.**
- (a) **The prompts are the table: the rows, the handlers' targets, depths and lasti derived from the unit's `dc.prompt`s,
  the lines from `:loc`, put in the code object when they differ from the IR's**, so a unit's moved handler runs as moved.
- (b) The IR's table always: the controls' moved handlers unseen (handler-moved and handler-lasti would pass).
- (c) The evaluator's own unwinding: a second copy of pyi's tracebacks, lasti and f_lineno policy.
- *Recommended: (a).*

**DECISION CR11-P15: what the evaluator runs itself.**
- (a) **The values on pyi's frame stack (stack-resident SSA: an operation's operands checked to be at the slots the
  instruction reads, moves only for a unit that differs), the control, constants, locals, cells and globals the evaluator's;
  every instruction's work a leaf, pyi's exported helper for it (`AotExec` for the rest)**.
- (b) SSA values in Go locals, written back at calls and block ends (arbace.python.aot's register generator, queue 216):
  faster, but a second machine's spill rules, and a frame's stack no longer what pyi's loop takes over at a handler or trace.
- (c) Every instruction's work the evaluator's own: a second copy of pyi's object model.
- *Recommended: (a).* As 707's leaves: what the core decides (the dataflow, the control, the handlers, the constants) is
  the evaluator's, and each control changes one of those.

**DECISION CR11-P16: CR11-P4's handler-stack case.**
- (a) **Refused by name statically (`handler-stack`), the code object left to pyi's loop and counted**; `CORE_PYTHON_P4=run`
  leaves the refusal out (the probe's second run).
- (b) Run on the evaluator with the core's meaning (the handler takes the piece's entry stack, as CPython): the probe's row
  then differs from pyi's (pyi crashes), and so would any such program's.
- (c) pyi's loop changed to cut to the depth from the instruction's entry stack: pyi's runtime and records change, outside
  this slice.
- (d) A finer rule: only instructions that pop before they may raise (pyi's call does; `reraise`, which raises with its
  operand counted in CPython, not): `_maybe_compile` back on the evaluator, but each instruction's raising point a claim to
  keep in step with pyi.
- *Recommended: (a)*, (d) when a corpus needs it (one code object today).

**DECISION CR11-P17: tracing.**
- (a) **At an instruction's start, a set tracing or monitoring tool hands the frame to pyi's loop (`AotTracing`,
  `AotToLoop`)**, as pyi's compiled code does: the events are pyi's.
- (b) The events raised by the evaluator: a second copy of pyi's line and instruction events.
- *Recommended: (a).*

**DECISION CR11-P18: the judge and the slices.**
- (a) **Both runs in the same driver, interleaved, each judged by the program's own verdict (pyi-aot's golden and status;
  Lib/test per test by its CASE line), equal when the verdict and output bytes are the loop's; pyi's record beside; a timed-out
  module counted apart; the stdlib's and Lib/test's imports on the evaluator through pyi's IR cache**, each text lowered once.
- (b) Against pyi's record alone: the record is linux-amd64's (29 Lib/test rows differ here on both sides by the host), so a
  verdict could hide behind the host.
- *Recommended: (a).*

## 27. CR11: Haskell's round trip (slice 1, queue 715)

Haskell's first slice is the round trip (CR11-3 (a)) of hsi's STG forms (CR11-2 (a): GHC's final STG, doc/haskell/STG-SPEC.md,
what hsi's compiler and loader take): each module's STG lowered into one core unit, printed, read back, checked and lifted back
to the module's forms, which must equal the input's, and whose printed text must be the input's bytes. hsi reads the same forms,
so its verdicts hold by construction (CR7-S2 (a)). Built on branch cr11-haskell-715-1217 from 512b4a0e3, this host (arm64,
stage 0, light runs). §25 and §26 are left to the sibling slices (Go, queue 708; Python, queue 710); merged after them:
§27.8.

### 27.1 The input and the unit (`arbace.kernel.haskell`)

The input is a module's STG forms as tools/hsdump/Stg.hs writes them: `(stg/module {:unit :module :file :ghc :helper
:helper-hash :flags})`, its `(stg/data TYCON [(dc NAME TAG FIELD-REPS MARKS WORKER?) ...])` forms, then its top-level `string`,
`bind` and `rec` forms. They come from two pinned packs (bin/oracle-records, CR11-H1): haskell-stg-libs-O0-ghc-9.14.1, the
libraries' STG at -O0 (ghc-internal, base, ghc-prim, ghc-bignum; 510 modules, 32 MB), the reference the native front end's
lib-stg is judged against, and haskell-stg-progs, the run corpora's programs (849 programs, 972 modules, 44 MB), of which the
driver's `--own` keeps the 847 programs (970 modules) that test/haskell/check-hsi-own.edn runs on the own libraries (`--libs
own`).

**STG's printer.** `print-stg` writes forms as Stg.hs does, byte for byte: names escaped as Stg.hs's strB (`\uXXXX` for
controls, DEL, the surrogates and the C1 range, other code points as UTF-8), byte strings as bytesB (`\u00XX` outside 32..126),
float and double literals as `0x` hexadecimal, maps' keys in Stg.hs's order. The judge requires it to give each module's bytes.

**The unit.** Header `{:source {:crop :haskell :unit ID}}`, the type alias `any`, then one `unit.haskell` operation (new)
whose attributes are the header map and the module's data types as `[[TYCON [[DC TAG REPS MARKS WORKER?] ...]] ...]` (each
constructor's tag, CR11-8), and whose one region holds the top-level bindings: each a right-hand side's operations then
`unit.global-set {:name :reps}` (`:rec N` on the first of a recursive group, `:string true` an Addr# string's `flat.global
{:bytes}`). A name no local binder holds is read by `unit.global-get {:name}`.

**Right-hand sides.** A closure with no arguments is `lazy.thunk {:update true}` (`:u`, updatable) or `{:update false}` (`:r`),
`:single true` for `:s`, its region the body in tail mode; with arguments `obj.closure {:apply :eval-apply :clauses [[N false]]
:params :free}` (CR11-7 (a)); `rcon` is `obj.new {:tag DC}` (CR11-8 (a)), GHC's boxes (I#, W#, D#, F#, C#) `obj.box {:box K
:tag DC}` (CR11-H7). A let puts `:bind [NAME REP]` on its right-hand side's operation, the rest of the block its body; a let rec
is `place.cell {:unassigned true :rec true}` per binder (`:letrec N` on the first), each right-hand side then `place.cell-set
{:init I}`, a binder read inside a constructor of its own group `place.cell-get {:knot true}` (CR11-H9).

**Expressions.** A region in tail mode ends with `core.return` (a call, a primop or a constructor in tail position has one result
standing for its return, CR11-H4); in value mode (a case's scrutinee) with `scf.yield` of N values. `(app x [])` is
`lazy.force {:non-thunk :identity :reentry :blackhole :on-raise :rethrow :on-interrupt :freeze}` (CR11-12 (a)), `(app f args)`
`core.call-indirect {:apply :eval-apply}` (CR11-7 (a)), `:tail true` in tail position. An unboxed tuple returned is the
terminator `{:unboxed true}` over its components. A case is the scrutinee's operations then `scf.switch` over its values
(CR11-H5): `:on :con` (`:tycon`) the constructors' names among `:cases [[DC] ...]`, `:on :prim` (`:rep`) literals, `:on :multi`
(`:n`) an unboxed tuple, `:on :poly`; `:binder` the case binder, the alternatives' binders each case region's block arguments
(`:binders` their reps), `:default true` STG's DEFAULT the last region. A case of one alternative at a region's end has no
region (`:flat true`, CR11-H6): its results the alternative's binders, the rest of the block its body; a box's case (I# x) is
`obj.box {:unbox K}` so. A join point (`letne`) is `scf.block {:label J :vars :free :reps}` with two regions, the body and the
handler, a jump `scf.break {:label J}`; a recursive one's handler an `scf.loop {:label J}`, its jumps `scf.continue` (CR11-H8);
a tick `scf.scope {:tick T}`; a let, raise or unboxed tuple in a scrutinee a plain `scf.scope`. Literals are `core.const
{:datum L}`, Addr# strings `flat.global {:bytes}`, labels `flat.global {:label :kind}`, rubbish `core.undef {:datum}`.

### 27.2 The primops

`classify` maps each of GHC's 762 primops (arbace.repr.haskell.primops, GHC 9.14.1's primops.txt.pp): 392 operations, 364 calls
of hsi's table (`core.fn-ref {:prim ["haskell" NAME]}` and `core.call-indirect {:via :prim}`, CR11-6 (a)), 5 raises and catch#.
Every operation from a primop keeps `:primop NAME` (CR11-H3), its operands all the primop's atoms, the State# token included
(CR11-H15).

| primops | operation | attributes |
|---|---|---|
| `+# -# *#`, plus/minus/sub/times/quot/rem/negate of Int and Word (8 to 64), and/or/xor/not, the unchecked shifts | `num.int` | `:ty :op :overflow "wrap"` |
| `< <= > >= == /=` (`#`, `##`), gt/ge/eq/ne/lt/le of Char, Int, Word, Addr, Float, Double | `num.cmp` | `:ty :op` (an Int# 1 or 0) |
| `+## -## *## /##`, plus/minus/times/divide/negate/fabs of Float and Double; sqrt, min, max | `num.float`, `num.math` | `:ty :op` |
| int2Word#, int2Double#, chr#, ord#, ..., xToY#, narrowN#, castXToY# | `num.conv` | `:from :ty`, `:narrow true`, `:bits true` |
| popCnt, clz, ctz | `num.bits` | `:ty :op` |
| new/read/index/write/sizeof/copy (Small)Array# | `obj.array-new {:fill}`, `obj.array-get`, `obj.array-set`, `obj.array-len`, `obj.array-copy` | `:unsafe true` (GHC checks no bound) |
| newMutVar#, readMutVar#, writeMutVar# | `place.cell`, `place.cell-get`, `place.cell-set` | |
| plusAddr#, minusAddr# | `flat.offset {:scale 1}`, `flat.ptr-diff {:size 1}` | CR11-15 (a) |
| index/read/write X OffAddr#, X Word8OffAddrAs Y | `flat.load`, `flat.store` | `:ty :index true :scale` |
| (mutable)byteArrayContents# | `bound.pin {:pinned :haskell}` | |
| fork#, forkOn# | `conc.spawn {:call :indirect}` (`:on true`) | CR11-13 (a) |
| newMVar#, takeMVar#, putMVar# | `conc.chan {:mvar true :op :make/:recv/:send}` | CR11-13 (a) |
| dataToTagSmall#, dataToTagLarge# | `obj.tag {:con :ordinal}` | CR11-8 (a) |
| reallyUnsafePtrEquality#, eqStablePtr# | `obj.eq` | |
| catch# | `dc.prompt {:tag "haskell" :mask true}` | CR11-H10 |
| raise#, raiseIO#, raiseOverflow#, raiseUnderflow#, raiseDivZero# | `dc.abort {:tag "haskell"}` | CR11-H10 |
| every other (MVar's variants, STM, yield, delay, masking, byte arrays, compareByteArrays#, the rest) | a call of hsi's table | CR11-H11, CR11-H12 |

`ffi` is `bound.foreign-call {:ffi :static :symbol :conv :safety :reps}` (`:target-opts` when given) or `{:ffi :dynamic}`, a
`primcall` `bound.foreign-call {:primcall L :unit U :reps}`. No `str` dialect: an Addr# string is `flat.global {:bytes}`, the
string functions (unpackCString#, compareByteArrays#, ...) calls, as the brief asks.

### 27.3 The judge

For each module (`judge-module`): (1) `print-stg` of its forms must be its bytes; (2) lowered; (3) printed, read back, printed
again the same; (4) every operation defined by a table of the core (the control checker's and bound.edn), the control checker
passes; (5) CR11-15's worlds: no `flat.store` of `:L`; (6) lifted (`lift-unit`): the lift's forms equal the module's, and
`print-stg` of them is its bytes; (7) the unit printed is its lift's lowering printed (the canonical check). A failure is
`fail`; a module the lowering cannot hold is `refused` with its class: `shape` (a form of no shape the lowering knows),
`join-group` (several recursive join points in one group), `lower` (an exception of the lowering).

**Controls** (`bin/core-kernel haskell-sample`, each must be rejected with its message): a dropped operation, a thunk made
strict, two case alternatives swapped, a constructor's tag changed in the lowering and in the unit, an application's argument
dropped (eval/apply's arity), the application's and the closure's modes, a closure's arity, a thunk's update flag, the force's
reentry and on-raise, a case key, a line removed, an operation undefined, an operand undefined, two operations swapped, a tail
flag dropped, an Addr# load's type, a raise's and catch#'s prompt tags, catch# unmasked, takeMVar#'s direction, a flat store of a
managed value, a recursive join point's continue made a break, a box's kind, an unboxing's kind, a box made by obj.new, a space
in the unit, a space in the module.

### 27.4 As built, and the light proof (2026-12-17, this host)

- `bin/core-kernel haskell-sample`: 39 judged, 0 failed: the sample (GHC.Internal.Unicode.Bits, 16,725 bytes: Addr# reads,
  join points, a recursive one, a rec group, unboxed tuples) lowered to test/core/kernel/haskell_sample.core byte for byte
  (46,676 bytes, 320 operations), the ids, the primop table (762: 392 operations, 364 calls, 6 raises and catch#), the six
  samples judged equal (Err raise#, IO catch# and raiseIO#, MVar the MVar's operations, Storable Addr# writes, Debug ffi and
  recursive join points; 2,387 operations), and the 30 controls, each rejected with its message.
- **The libraries** (`bin/core-kernel haskell --libs --step 2`: every second module of the -O0 pack, from the first): **255
  modules, 255 equal byte for byte, 0 failed, 0 refused**; 359,558 operations; 129 s, peak RSS 2.03 GB (GOMEMLIMIT 2GiB,
  GOMAXPROCS 2), 23:15:20-23:17:29 UTC. The slowest GHC.Internal.Types (26.7 s) and GHC.Internal.Classes (15.7 s).
- **The programs** (`bin/core-kernel haskell --progs --own --step 2`: every second module of the 847 own programs' 970
  modules): **485 modules, 485 equal byte for byte, 0 failed, 0 refused**; 518,265 operations; 471 s, peak RSS 3.42 GB,
  23:17:29-23:25:20 UTC. The synthetic primop programs dominate: primops-word's Main (1.0 MB of STG, its `main` a chain of
  1,000 nested thunks) 115 s, primops-int's 55 s, primops-float's 46 s (CR11-H6).
- `--step 20` over both lists (75 modules: 26 of the libraries, 49 of the programs): 75 equal, 77 s.
- No refusal in either slice: no `join-group` (no group of several recursive join points), no `shape`.
- The operations of the two slices: `unit.global-get` 239,448, `core.return` 111,398, `core.call-indirect` 98,941,
  `lazy.thunk` 77,372, `obj.new` 66,135, `scf.switch` 56,046, `obj.box` 21,049, `lazy.force` 22,989, `obj.closure` 20,864,
  `flat.global` 20,413; the primops' operations `num.*` 14,886, `flat.load`/`store`/`offset`/`ptr-diff` 225, `obj.array-*` 114,
  `obj.tag` 750, `bound.foreign-call` 334, `bound.pin` 6, `dc.abort` 24, `dc.prompt` 12, `conc.chan` 9, `conc.spawn` 7; the
  calls of hsi's table (`core.fn-ref`) 2,382.
- The core's checks after it (23:27:03-23:27:43 UTC): check, enc, units, control, scheme-sample, managed-sample, bound (after
  bound-gen), bound-sample, wasm-sample, ocaml-sample and haskell-sample, each 0 failed.
- **New operations** (CR11-5 (a), test/core/cr11.edn): `unit.haskell` (the crop's unit, as unit.ocaml), and `conc.chan` (2
  crops) and `conc.spawn` (6) as queue 708 defined them for Go, each with Haskell's sentence; no `str` dialect.
- **Versions raised** (each definition's doc extended, CR11-H14): bound 2 to 3 (bound.foreign-call, bound.pin), conc 1 to 2
  (conc.chan, conc.spawn), core 4 to 5 (core.call-indirect, core.return), dc 5 to 6 (dc.prompt, dc.abort), flat 3 to 4
  (flat.global, flat.load, flat.store), lazy 2 to 3 (lazy.thunk, lazy.force), obj 6 to 7 (obj.closure, obj.new, obj.tag), place 3
  to 4 (place.cell, place.cell-get), scf 6 to 7 (scf.switch, scf.block, scf.scope), unit 8 to 9 (unit.haskell; merged, §27.8's
  versions instead); bound-gen run
  (go/arbace/corebound/adapters.ae, test/core/bound/bzip2.core and mixed.core: their keys moved with bound.edn).

### 27.5 The gate step, designed, not added

In Haskell's fragment test/gate/crops/haskell.edn, `:full` (CR11-3 (a)). Its memory: one judge at a time, 3.42 GB at most
(the programs' slice, its synthetic modules' units over 100 MB of text) with GOMEMLIMIT 2 GiB, so `:mem-gib 4`.

```clojure
{:name core-haskell :mem-gib 4 :phase :full :chain haskell-full
 :cmd "bin/core-kernel haskell-sample && bin/core-kernel haskell"
 :hosts [:stage0] :never-loads [arbace.j2g]
 :pins ["test/haskell/records/haskell-stg-libs-O0-ghc-9.14.1.sha256" "test/haskell/records/haskell-stg-progs.sha256"]
 :inputs [:lib-tools :tools "bin/core-kernel" "bin/lib/core/haskell" "bin/oracle-records" "arbace/kernel.ae"
          "arbace/kernel/haskell.ae" "arbace/kernel/control.ae" "arbace/repr/haskell/primops.ae"
          "test/haskell/check-hsi-own.edn" "test/core/kernel/haskell_sample.stg.ae" "test/core/kernel/haskell_sample.core"
          "test/core/kernel/haskell_sample_err.stg.ae" "test/core/kernel/haskell_sample_io.stg.ae"
          "test/core/kernel/haskell_sample_mvar.stg.ae" "test/core/kernel/haskell_sample_storable.stg.ae"
          "test/core/kernel/haskell_sample_debug.stg.ae" "test/core/kernel/haskell-results.edn"
          "test/core/flat.edn" "test/core/cstruct.edn" "test/core/managed.edn" "test/core/control.edn" "test/core/cr11.edn"
          "test/core/bound.edn"]
 :summary ["^core.haskell|^   FAIL|^   ok   control|^   refused " 50]}
```

The packs are read from the main checkout's store at their pins (`bin/oracle-records unpack`); no GHC at check time. Its time:
about 20 minutes here for both lists whole (MEASURED halves: 129 s and 471 s; the other halves alike by
estimate), so a :full step, not :essential; `--step` by the night if the :full tier wants it shorter.

### 27.6 Decisions slice 1 adds (CR11-H1 to CR11-H15), not taken: what is built carries the recommended option

**DECISION CR11-H1: the input.**
- (a) **GHC's STG from the pinned packs**: the libraries at -O0 (the reference lib-stg-own is judged equal to,
  test/haskell/lib-stg-own-results.edn) and the programs of `--libs own` (check-hsi-own.edn's rows) as GHC's helper dumped
  them; the native front end's own STG (lib-stg-own, the native program STG) round-tripped on the main host.
- (b) The native front end's STG here: `bin/hsi` builds it in heavy runs this host does not make.
- (c) The libraries at -O1 as well: GHC's optimized STG, which hsi does not run.
- *Recommended: (a).* The forms are the same grammar either way, and lib-stg-own equals the -O0 pack where it is judged.

**DECISION CR11-H2: a constructor's tag.**
- (a) **Its qualified name** (`obj.new {:tag DC}`), its number the module's `stg/data` (unit.haskell's `:data`), resolved by a
  loader across modules.
- (b) Its number, resolved here: an imported type's `stg/data` is another module's, so a unit would need its imports.
- *Recommended: (a)*, CR11-8 (a)'s tag as the crop names it.

**DECISION CR11-H3: a primop's name.**
- (a) **`:primop NAME` on each operation made from a primop**, the lift reading it back.
- (b) An inverse table from the operation and its attributes: ambiguous (Int# and Int64# are both i64; index and read).
- *Recommended: (a).*

**DECISION CR11-H4: tail position.**
- (a) **A call, primop or constructor in tail position has one result standing for the whole return** (a function's result
  may be an unboxed tuple of any arity), `core.return` of it; a structured operation in tail position has no results and
  `:tail true`, its regions returning.
- (b) A result per returned value: the arity of every call's return known at lowering, which STG does not say.
- *Recommended: (a).*

**DECISION CR11-H5: a case.**
- (a) **One `scf.switch` over the scrutinee's values** (`:on :con/:prim/:multi/:poly`), the alternatives' binders the case
  regions' block arguments, STG's DEFAULT the last region.
- (b) `obj.tag` of the value, then a switch on the numbers (needs CR11-H2 (b)), the fields read by `obj.field`.
- *Recommended: (a).* It extends the one `scf.switch`, test/core/managed.edn's since queue 713 (CR11-U2 (a)); merged, §27.8.

**DECISION CR11-H6: a case of one alternative.**
- (a) **No region (`:flat true`): its results the binders, the rest of the block the body**, as OCaml's let (CR11-O2).
- (b) A region as any case: a chain of cases (IO's sequencing) nests as deep, the text quadratic.
- *Recommended: (a).* The sample's unit is 46,676 bytes for 64,908 with regions. A chain of nested thunks still nests (STG's own
  depth): synthetic/primops-int's Main, 1,000 nested `let`s of thunks, is a 115 MB unit and 56 s.

**DECISION CR11-H7: boxes.**
- (a) **GHC's boxes (I#, W#, D#, F#, C#) `obj.box {:box K :tag DC}`, their one-alternative case `obj.box {:unbox K}`**
  (CR11-8 (a)); every other constructor `obj.new`.
- (b) Every constructor `obj.new`: a box only a constructor, as GHC holds it.
- *Recommended: (a).* The core sees the boxes OCaml's slice shows it (CR11-O6), an evaluator or back end free to remove them.

**DECISION CR11-H8: join points.**
- (a) **`scf.block {:label J}` with a handler** (queue 713's form, test/core/managed.edn's one definition), a jump
  `scf.break {:label J}`; a recursive join point an `scf.loop {:label J}` in the handler, its jumps `scf.continue`; a group
  of several recursive join points refused (`join-group`).
- (b) Closures called by `core.call`: a join point is no closure (no allocation, no return).
- *Recommended: (a).* The mutual groups (none in the slices measured) wait for a block of several labels.

**DECISION CR11-H9: let rec.**
- (a) **Cells**, as OCaml's (`place.cell {:unassigned :rec}`, `place.cell-set {:init}`), `:knot true` on a read inside the
  group's own constructors.
- (b) `scf.scope {:letrec N}` with regions: STG's rec groups of thunks and constructors tie a knot the scope does not say.
- *Recommended: (a).*

**DECISION CR11-H10: exceptions.**
- (a) **catch# `dc.prompt {:tag "haskell" :mask true}`**, its body the IO action applied to the token, its handler the handler
  applied to the exception and the token; the raises `dc.abort {:tag "haskell"}`.
- (b) Calls of hsi's table.
- *Recommended: (a)*, the brief's; maskAsyncExceptions# and the rest of the masking stay calls.

**DECISION CR11-H11: threads.**
- (a) **fork# and forkOn# `conc.spawn`, newMVar#, takeMVar#, putMVar# `conc.chan {:mvar true}`** (CR11-13 (a)), queue 708's
  definitions with Haskell's sentence; MVar's variants, STM, yield, delay, killThread#, the scheduler's queries calls.
- (b) Every one a call until CR12.
- *Recommended: (a).* The merge with 708 keeps one text of each definition.

**DECISION CR11-H12: strings.**
- (a) **No `str` dialect**: an Addr# string `flat.global {:bytes}`, the string functions calls (the brief).
- (b) `str.*` (queue 710's) for unpackCString# and the like: GHC's strings are lists of Char, not a string type.
- *Recommended: (a).*

**DECISION CR11-H13: the canonical check.**
- (a) **Every unit judged against its lift's lowering**, as CR11-O11.
- (b) Only the controls' units.
- *Recommended: (a).*

**DECISION CR11-H14: where the new attributes are written.**
- (a) **In the definitions they extend** (CR11-O12 (a)), each dialect's version raised once: bound 3, conc 2, core 5, dc 6,
  flat 4, lazy 3, obj 7, place 4, scf 7, unit 9 (the slice's own; merged, the versions are §27.8's); bound-gen run (its keys
  moved with bound.edn).
- (b) In this section only, the tables unchanged.
- *Recommended: (a).*

**DECISION CR11-H15: the State# token.**
- (a) **Kept as an operand** (`unit.global-get {:name ".../void#"}`), as STG writes it.
- (b) Dropped, the lift putting it back: the core would not see an effect's ordering token.
- *Recommended: (a).*

### 27.7 The main host's runs (x86_64)

- `bin/core-kernel haskell --record`: both lists whole (the 510 library modules and the 970 modules of the own programs; writes
  test/core/kernel/haskell-results.edn, which later runs are judged against); about 20 minutes here by estimate.
- `bin/core-kernel haskell-sample`.
- The native front end's STG (CR11-H1): `bin/hsi`'s lib-stg-own and the `--libs own` programs' native STG judged by the same
  judge (`arbace.kernel.haskell judge ROOT OUT LIST`, LIST one `ID<TAB>FILE` a line), a run this host does not make.

### 27.8 Merged after queue 710: Haskell's attributes in the one `scf.switch` and `scf.block` (branch cr11-haskell-715-on710-1217)

Queue 715 was built from 512b4a0e3, before queue 713 (§24.6), 708 (§25.9) and 710 (§26.7). Merged onto 710's merge
(41edd602f), its attributes join the definitions the chain already extends, attribute by attribute, each doc the chain's text
with Haskell's sentence after it: control.edn's dc.prompt and dc.abort (lazy.thunk and lazy.force merged cleanly);
managed.edn's obj.new, obj.closure, place.cell, place.cell-get, core.call-indirect, core.return and scf.scope; cr11.edn's
obj.tag; flat.edn's and bound.edn's merged cleanly.

- **`scf.switch` and `scf.block`, one definition each.** 715 extended cr11.edn's copies, which 713 had removed for
  managed.edn's single definitions. Its attributes are now in those: `scf.switch`'s Haskell sentence (`:on :con/:prim/:multi/
  :poly`, `:binder`, `:binders`, `:default true` the region after the cases, `:tail`, `:flat true`) after Go's; `scf.block`'s
  join point (`:label J`, the handler its body, `:vars`, `:free`, `:rec true` with an `scf.loop {:label J}`, `:tail`) after
  Go's labelled statement. 715 already wrote 713's conventions (`:label`, `:cases` and `:default true`), so no lowering
  changed; cr11.edn keeps no copy.
- **`conc.chan` and `conc.spawn`.** 715 carried 708's text with Haskell's sentence; the merged definitions are 708's, in
  cr11.edn, with that sentence appended (`:mvar true`; fork# and forkOn#), and `unit.haskell` follows them, after
  `str.transcode`.
- No other operation is defined by both: 715 adds no `str`, `cf.br` or `core.tuple`.

**Versions.** The chain's dialects.edn kept, one version appended per dialect whose SHA the merged tables move: bound 3, conc 3,
core 7, dc 8, flat 4, lazy 3, obj 9, place 6, scf 9, unit 11. 715's own core 5, dc 6, obj 7, place 4, scf 7, unit 9 and conc 2
never shipped and are dropped (conc 3's SHA is 715's conc 2's: both are 708's text with Haskell's sentence); its bound 3,
flat 4 and lazy 3 keep their numbers and SHAs, the chain having left those dialects' tables as 715 found them (bound.edn's
bound.pin and bound.foreign-call carry Haskell's sentences, so bound moves).
`bin/core-kernel bound-gen` rewrote test/core/bound/bzip2.core, mixed.core and go/arbace/corebound/adapters.ae.

### 27.9 Slice 2: the evaluator over hsi's machine (queue 724)

Built on branch cr11-haskell2-724-1218 from 3882b1e5f, this host (arm64, stage 0, light runs, CPUs 0-3 shared with three other
agents, GOMAXPROCS 2, every build and probe under `ulimit -v 8 GiB` and GOMEMLIMIT).

**What it is** (CR11-3 (a), CR11-4 (a)). `go/arbace/corehs` (forms, `go/arbace/corehs.ae`: read.ae the units' reader, lift.ae
the unit's region read back into STG's shapes, as `arbace.kernel.haskell`'s lift reads it, gen.ae the evaluator, twin.ae the
driver's side) takes the units slice 1 lowers (§27.1, one `unit.haskell` a module) and makes each top-level closure of a
program's module code over hsi's machine, given to hsi through **its own AOT registry** (`hs.AOTRegister`, the hook hsi's
compiled programs use, HE8): when hsi compiles a top-level closure whose key (`UNIT:MODULE NAME`) and tree shape are
registered, the installer's code replaces the closure's tree. **Nothing of hsi changes** (CR11-H16 (a)): the registration's
shape is the one hsi's own generator gives (`hscore aot`, its `hs.AOTRegister("KEY", 0xSHAPE, ...)` lines), and the evaluator
reads the tree hsi compiled from the same STG through reflection, read-only (each binder's frame slot, the liveness clearings,
a primop's implementation, a join point's slots), so hsi's records and gate keys stay. `bin/lib/core/haskell-build` prints hsi's
packages as `bin/hsi`'s runtime_print does (hs, libm, crt, ci, x86i, emu and hsi's driver test/haskell/hsi/cmd.ae) and corehs
beside them, adds one file of three lines to the driver's package (`import _ "arbace/corehs"`), and builds `.tmp/core-haskell/
hscore` with TamaGo's go (CGO_ENABLED=0; about 13 s a build here, kept while its key holds): hsi's driver, every command, plus
the evaluator. `CORE_HASKELL_UNITS` names a directory whose map.tsv gives each program's index (a `mod` line a module unit, a
`fn` line a top-level closure's key and shape), the program found from hsi run's `--prog` (its path holds `/ID/`);
`CORE_HASKELL_LOG` gets a line a closure (`core KEY`, or `hsi KEY CLASS WHY`, the closure left to hsi's interpreter). Without
`CORE_HASKELL_UNITS` the driver is hsi's alone.

**The code** (CR11-H17 (a)). Each unit expression is paired with the node hsi compiled from the same STG and made a Go function
of the frame returning the next code, hsi's AOT's kind under hsi's trampoline: the values live in hsi's frame slots (so hsi's
collector, liveness clearings, case frames and continuations see the frame as hsi's own), and the work is hsi's machine's
helpers: `Ret1`/`RetN`, `PushCase` with the node's case, `Enter` (blackholing, the update frame, the rethrow, the freeze),
`AotCallG`/`AotApp` (eval/apply, PAPs, over- and under-saturation), `NewCon0`/`NewConN`, `AllocClosure`. What runs is the
unit's: each operand read from the slot of the binder it names, the global it names or the literal it holds (the unit's
`core.const` datum, narrowed as hsi's loader narrows it); its constructors' tags (resolved among the closure's constructors and
their type's); a case's keys and dispatch (`:on :con` by constructor, `:prim` by key, `:poly` its DEFAULT, `:multi` the tuple's
binders, as hsi's `CaseE` continues), its continuation put on the node (`SetK`, as the AOT does) once the whole closure is made;
a let's closures with the unit's update flag (a flag that is not hsi's: the closure's code a lambda of its own); the join
points (`scf.block`'s label: the slots hsi's jumps assign, the body code of its own); the primops by the unit's `:primop` name
on the unit's operands (the node's implementation of that name; another name refused: `primop`; hsi's operand order for
min/maxDouble#/Float#), the conc operations checked against theirs (CR11-13 (a): `conc.chan {:op :make/:recv/:send :mvar
true}` newMVar#/takeMVar#/putMVar#, `conc.spawn` fork#/forkOn#), MVars and threads hsi's scheduler's; a foreign call's operands
must be hsi's (else `ffi`), then hsi's node. A unit whose shape is not hsi's tree (another construct where hsi has its node, a
binder count, an alternative count, a global the closure's tree does not name) is refused by name and the closure stays
hsi's, its tree untouched (the hooks applied only when the whole closure compiled). The library modules stay hsi's (-O2 pack),
and so do top-level constructors and strings (hsi's loader builds them, CR11-H18 (a)).

**Thunks, MVars, forkIO** (CR11-12 (a), CR11-13 (a); CR11-H18 (a), H19 (a)). `lazy.thunk {:update true}` is an updatable
closure (upd `u`), `{:update false :single true}` single-entry (`s`), else re-entrant (`r`); `lazy.force`'s exact attributes
(`:non-thunk :identity :reentry :blackhole :on-raise :rethrow :on-interrupt :freeze`) are hsi's `Enter`, and a force of other
attributes is refused (`force`). takeMVar#, putMVar#, readMVar#, fork# and the rest are hsi's primops under hsi's scheduler,
reached through the unit's `:primop` (their libraries' modules stay hsi's: at -O0 a program calls `GHC.Internal.MVar`'s
functions, so the hand-off a program makes is the unit's call, and the control below changes it).

**The judge** (CR11-H20 (a)). `bin/core-kernel haskell --run [--own] [--step N] [--from K] [--reps R] [--only LIST]`
(bin/lib/core/haskell-run): each program of the run corpora the tree holds (samples and synthetic, 63; `--own` check-hsi-own.edn's
`:libs :own` ones of them, the same 63), its modules lowered once (`arbace.kernel.haskell units OUT LIST`, kept by the module's
and the lowering's digest in .tmp/core-haskell/units, the unit text's indentation taken off: a module of deeply nested lets
prints a unit of 205 MB, 2.9 MB without it, its forms the same), its shapes by `hscore aot`, and run twice in the same driver,
interleaved (the sides' order alternating): hsi (no units named) and the evaluator, each as bin/hsi check's `one` runs it (a fresh
copy of its directory, `env -i`, its stdin and arguments, `ulimit -t` CORE_HASKELL_TIMEOUT, 60 s, a wall cap three times it),
the -O2 libraries' pack and their images. A program's row is equal when the evaluator's verdict by the program's own (its golden
status, stdout and stderr, test/haskell/own-verdicts.tsv; on an arm64 host the arm64 reference first, as bin/hsi check) and its
output bytes are hsi's here; check-hsi.edn's result beside; a run killed at the limits or out of memory at its cap is a timeout,
counted apart. `bin/core-kernel haskell-run-sample`: test/core/kernel/haskell-run-controls.txt's programs equal, its controls,
and the speed program samples/Nfib (`nfib 32`, the program's own recursion on the evaluator).

**The controls** (test/core/kernel/haskell-run-controls.txt, 11, each caught): a constructor's tag (Classes' `Flat` made `Nest`:
hsi's fatal), a swapped operand (Nfib's `n - 2` as `2 - n`), a case's alternatives moved (the lowering's `:swap-alts`: refused,
`shape`), a thunk not updated (runtime-laziness's `y = trace "shared" 2`, `:update false`: `y + y` traces twice), an MVar hand-off
broken (runtime-threads' `replicateM 5 (takeMVar mv)` reading: the sum 5 where 15), a changed literal (Nfib's `n < 2` as `n < 3`),
an application's argument dropped (`:arity`), a thunk made strict (`:strict`: refused, `lift`), a primop changed (Fma's
`timesFloat#` as `plusFloat#`: refused, `primop`), a primop's operands swapped (primops-double's `1.0 /## 0.0` as `0.0 /## 1.0`),
and the units withheld (every closure on hsi's interpreter, the run equal). Two of the lowering's faults are no control here:
`:drop-op` (no `num.int` in any -O0 program's unit) and `:tag` (its first `obj.new` is the module's `$trModule`, a top-level
constructor hsi's loader builds).

**Measured** (hscore here; the ratio the evaluator's seconds over hsi's):

| slice | programs | closures on the evaluator | equal | different | timeout | refused (class) | evaluator / hsi |
|---|---|---|---|---|---|---|---|
| samples and synthetic, all (01:55-01:59 UTC) | 63 | 521 | 63 | 0 | 0 | 0 | geomean 1.08, max 1.30 (class-integral, 0.13 / 0.10 s); 33.7 / 33.6 s in all |
| `haskell-run-sample` (02:09) | 7, 11 controls | 50 | 7 | 0 | 0 | 0 | Nfib 3.33 / 3.20 s (1.04x) |
| `--reps 5`, the four longest but Loop (02:10-02:11, least of five) | 4 | 19 | 4 | 0 | 0 | 0 | Nfib 3.06 / 2.98 s (1.03x), runtime-deep 3.95 / 4.06 s, StmBlock 0.90 / 0.90 s, primops-word 0.31 / 0.27 s; 8.22 / 8.21 s in all |

Inside CR11-16's factor 3 on every program (the largest ratio a 0.1 s run's) and on the speed program. Every row's verdicts
are equal and its outputs byte for byte. The evaluator's verdict is its own pass on 61 and hsi's record
agrees on each; primops-double and primops-float fail on both sides alike (their stdout is neither the golden nor the arm64
reference's: hsi's NaN sign on this arm64 host, the record's pass being the x86_64 host's). samples/Loop (7 GB of heap) ran out
of memory at the 8 GiB cap on hsi's side in one run and passed on both in the next: the cap's, counted as a timeout when it
happens. Before two fixes the first run refused 16 closures by name (`global`: GHC.Internal.Prim's `void#`, which hsi's loader
names `void#`; `literal`: a bignum literal's `N`; `case`: an unboxed tuple's alternative, which hsi keeps as its DEFAULT); now
none.

### 27.10 Decisions slice 2 adds (CR11-H16 to CR11-H20), not taken: what is built carries the recommended option

**DECISION CR11-H16: where the evaluator meets hsi.**
- (a) **Its own package, `go/arbace/corehs`, given to hsi through its AOT registry (`hs.AOTRegister`) in hsi's own driver plus
  one import (`hscore`); the shapes from hsi's own generator (`hscore aot`), hsi's compiled tree read through reflection,
  read-only**: hsi unchanged, its records and keys stay.
- (b) Exported accessors in package hs for the node fields the evaluator reads (slots, clearings, primop functions, join
  slots): no reflection, but hsi's key moves and every executable embedding hs rebuilds.
- (c) The slots and liveness recomputed from the STG by the evaluator: no reading of hsi's tree, but a second copy of hsi's
  compile.go and live.go, which must agree with hsi's for the collector and the continuations.
- *Recommended: (a).* As 717's CR11-P13 (a): the registry exists for compiled code, and reflection keeps hsi's key.

**DECISION CR11-H17: what the evaluator runs itself.**
- (a) **The dataflow (each operand the unit's), the control (cases, keys, joins, jumps, lets, update flags), the constructors'
  tags and the literals the evaluator's; every primop a leaf, hsi's implementation of the unit's `:primop` name; calls, entries,
  frames, the heap, exceptions and threads hsi's machine's**.
- (b) The primops the evaluator's own too: a second copy of hsi's primop table.
- (c) Only the closures' entry the evaluator's (the body hsi's node): nothing of the unit would run.
- *Recommended: (a).* As 707 and 717: what the core decides is the evaluator's, and each control changes one of those.

**DECISION CR11-H18: thunks and the top level.**
- (a) **A let's thunk updated as the unit says (`:update`, `:single`), entered by hsi's `Enter` (blackholing, the update, the
  rethrow, the freeze, CR11-12 (a)); a force of other attributes refused; top-level closures' code the unit's but their update
  flag, and the top-level constructors and strings, hsi's loader's** (the registry replaces a top-level closure's body only).
- (b) The top level the evaluator's as well (its own loader): a second copy of hsi's loader and its static data.
- *Recommended: (a).*

**DECISION CR11-H19: MVars and forkIO.**
- (a) **hsi's primops under hsi's scheduler, reached by the unit's `:primop`, `conc.chan`'s `:op` and `:mvar` and `conc.spawn`
  checked against the primop (else refused, `conc`)**.
- (b) The evaluator's own MVars and threads: a second scheduler beside hsi's, whose interleaving the verdicts would see.
- *Recommended: (a).*

**DECISION CR11-H20: the judge and the slices.**
- (a) **Both runs in the same driver, interleaved, each judged by the program's own verdict (as bin/hsi check: the golden files,
  the arm64 reference on an arm64 host), equal when the verdicts and outputs are hsi's here; check-hsi.edn's result beside; a
  side killed or out of memory at the limits counted apart; the corpora the tree holds (samples, synthetic) here, the
  testsuite's and nofib's on the main host** (their pinned trees; this host has none).
- (b) Through bin/hsi check with HSI_EXE swapped: its every path, but it needs the GHC source tree (`native-libdir`) even for
  the samples, and its run directory is shared by both sides.
- (c) Against hsi's record alone: the record is x86_64's (primops-double and primops-float differ here on both sides).
- *Recommended: (a)*, (b) on the main host once the driver takes `--run`'s units.

### 27.11 The main host's runs (x86_64), slice 2

- `bin/core-kernel haskell-run-sample` and `bin/core-kernel haskell --run --reps 5` (the 63 programs, the speed).
- The testsuite's and nofib's 894 programs (check-hsi-own.edn's `:libs :own` of those corpora; since queue 732, §27.13, the run
  plans them as bin/hsi check does, by its own code, with their arguments, stdin and C stubs). This host ran the testsuite's 737
  and every third of nofib's 157 (§27.13). On the main host, after `bin/hsi pins --fetch testsuite nofib`: `bin/core-kernel
  haskell --run --corpus nofib --own` (the 157, or `--step 3 --from 1` and `--step 3 --from 2` for the 104 this host did not run),
  `--corpus testsuite-core --own` again on x86_64 (T16846, out of this host's 8 GiB, and the arm64 references' programs judged by
  the amd64 record there), and `--corpus testsuite-core,nofib` (every program of the two corpora, check-hsi.edn's). The pack
  haskell-stg-progs holds the STG of 784 of the 894 (47 with their foreign stubs, which the run builds with ci as check does), 47
  a dump failure and 63 no entry: refused by name (`no-dump`, `unrecorded`). Here the testsuite's 737 took 19 min and nofib's 53
  11 min; check-hsi.edn's `:run` of nofib's 157 sum to 1,300 s of hsi, so the 104 left about 30 min on this host's pace.

### 27.12 The merge

Merged onto the chain at 2ade3ba78 (after queue 716's §28, 725's §24.12, d825a1389 and 727) on branch
cr11-haskell2-724-on727-1218. Against 724's own text: doc/LAYOUT.md's list of `arbace_crop_paths`' Go forms ends
`...,cix86,corewasm,coreocaml,corepy,corehs}` (the chain's d825a1389 named corewasm, coreocaml and corepy there), and
test/docs/claude-md-test.bash's one control on that phrase drops corehs from the merged list. bin/core-kernel keeps both sides'
verbs and help (`haskell --run` and `haskell-run-sample` beside `go --run`, `go-run-sample`, `python --run` and
`python-run-sample`), the no-verb list their union, and `-h` printed by its end marker (727); test/gate/core-kernel-help-test.bash
holds on it. §27.9 to §27.11 keep their numbers, inside §27 before §28. No dialect moves: `bin/core-kernel enc` names none.

### 27.13 The plan: bin/hsi check's arguments, stdin and C stubs (queue 732)

Built on branch haskell-run-plan-732-1218 from 0304f56c0 (this host, arm64, CPUs 0-3, GOMAXPROCS 2, under `ulimit -v 8 GiB`).

**What changed.** `bin/core-kernel haskell --run` planned the samples and the synthetic corpus by a copy of bin/hsi check's
loop (each NAME.args and NAME.stdin read again) and ran each program with none of the rest of check's inputs, so the
testsuite's and nofib's programs could not run. Now the plan is check's own: its plan loop and the parts of its `one` that make
a program's run inputs moved, as they were, from bin/lib/hsi/check into **bin/lib/hsi/plan.bash**, which check and
bin/lib/core/haskell-run both source; check calls each function where its code stood (the moved text compared with check's
before the move: equal but each `return 0` after a result line, now `return 1` with check's `|| return 0`), and the plan both
make of samples, synthetic and the testsuite (on a tree of its tests' files as testsuite-run.edn's `:files` name them, nofib
absent then; made before the trees were fetched) is the same 806 rows byte for byte. What the core's plan carries, from that code:

- `hsi_plan_corpus` (check's rows ID SRC MAIN FLAGS RUN-OPTS NAME STDIN KIND): **the arguments** (a sample's NAME.args, a test's
  extra_run_opts as test/haskell/eval/run_plan.ae plans them from testsuite-run.edn, nofib's PROG_ARGS and FAST_OPTS), **the
  stdin** (NAME.stdin, nofib's .faststdin, boot.edn's made input) and the flags (all.T's, nofib's SRC_HC_OPTS and its C);
- `hsi_run_flags`, `hsi_run_stubs` (**the foreign stubs** haskell-stg-progs records with the program's STG, taken when its source
  exports a function or imports a wrapper or a capi function; the pack lacking them: refused by name, check's `:unrecorded`),
  `hsi_run_native` (its own C and its stubs' built by ci, `--c`, `--c-main`; its Cmm, `--cmm`; its assembly, `--asm`),
  `hsi_run_rts` (`--threaded`, `--with-rtsopts`), `hsi_run_io` (the run's stdin and arguments in its directory: a made stdin
  copied in, /dev/null as the empty file, a `<` in the arguments the stdin's);
- `hsi_skipped`, `cpu_limit` and `wall_cap` (with `hsi_cpu_caps`: test/haskell/cpu-caps.tsv, CORE_HASKELL_TIMEOUT for
  HSI_TIMEOUT), `own_ref` and `ignore_stdout` (the judge, CR11-H22).

`--corpus C,...` names the corpora (default samples,synthetic); `--own` keeps check-hsi-own.edn's `:libs :own` among them. The
run guard of `hs_one` (§27.9's incident) admits the three trees' directories (test/haskell/eval, the testsuite's tests, nofib)
and the run's copy under the run's own work directory; `hs_prep` makes each program's inputs once (W/la/ID, W/stubs/ID) under
its work directory.

**The fix of queue 732's second commit.** The testsuite's ffi014 was refused (`c-build`: ci given `ffi014_cbits.c`, read from
the checkout's root). The cause was bin/hsi's, on a path only `haskell --run` takes: since the pinned GHC tree is taken
(bin/lib/repr-haskell/ghc-pin.bash), bin/hsi runs itself again in a mount namespace (`ghc_pin_ns`) and did so after its
`cd "$root"`, so a bin/hsi called outside the namespace (ARBACE_GHC_NS unset: bin/core-kernel's `hs_prep`) read `cnodes`' and
`cmm`'s relative files from $root. bin/hsi check is not affected: its own bin/hsi enters the namespace first, and its nested
`cnodes` and `cmm` calls inherit ARBACE_GHC_NS=1, which never re-runs (with ffi014's kept node program removed, check passes it
with bin/hsi before and after the fix; `haskell --run` refuses it before and is equal after). The fix is the Haskell crop's,
branch hsi-pin-cwd-1218, merged here: bin/hsi enters the namespace from the caller's directory, `$root/bin/hsi` its path, with
test/haskell/hsi/pin-cwd-test.bash (`bin/hsi cmm` from a scratch directory outside the namespace: fails before, passes after).
Two judging fixes beside it: a program whose stdout all.T ignores
(ignore_stdout) is equal without its stdout (conc065 and conc066 print "alive" as often as their timing allows); and a row whose
verdicts and statuses are alike but whose outputs are not has hsi's side run again: when hsi's own two runs differ it is
`unstable`, counted apart, not a failure (CR11-H25). `haskell --run`'s status no longer reads its rows through `grep -q` (under
pipefail awk's SIGPIPE let a different row pass; 724's code).

**Measured here** (the pinned trees fetched into the main checkout, 2026-12-18; GHC's source tree too, so the C is built):

| run (UTC) | programs | equal | different | unstable | timeout | refused (class) | evaluator / hsi |
|---|---|---|---|---|---|---|---|
| `haskell-run-sample` (05:09-05:10) | 11 (Echo, runtime-textio: arguments, stdin; ffi014: its C; conc040: its stub), 16 controls | 11 | 0 | 0 | 0 | 0 | Nfib 3.03 / 2.95 s (1.02x) |
| `haskell --run` (04:07-04:08, first commit) | the 63 | 62 | 0 | - | 1 (samples/Loop, the core's side out of memory at the 8 GiB cap, §27.9's) | 0 | 32.6 / 36.4 s |
| `--corpus testsuite-core --only` the essential list's 73 (04:20) | 73 | 73 | 0 | - | 0 | 0 (ffi014 equal) | 3.44 / 3.38 s |
| `--corpus testsuite-core --own` (04:20-04:40) | 737 | 691 | 5 | - | 1 (T16846: 9.7 GB, past the cap) | 40 `unrecorded` | 324.7 / 314.6 s (1.03x) |
| its 5 different again, with the fixes (04:53-04:58) | 5 | 2 (conc065, conc066: stdout ignored) | 0 | 3 (T21651, setnumcapabilities001: their stderr's count of warnings; T21305: an undefined behaviour's stack) | 0 | 0 | |
| `--corpus nofib --own --step 3` (04:58-05:09) | 53 | 29 | 0 | 0 | 1 (threads007, both sides; the record's fail) | 15 `no-dump`, 8 `unrecorded` | 332.4 / 318.7 s (1.04x) |
| the plans | 806 rows (63 and the testsuite's 743, on a tree of its `:files`) | check's plan before the move and plan.bash's equal byte for byte | | | | | |

The testsuite's core verdicts equal check-hsi.edn's result on 722 of the 737 (the 40 refused carry none; the arm64 references'
programs judged here by the arm64 run); hsi's three outputs that do not repeat were confirmed by hsi's side run twice alone
(T21651, setnumcapabilities001, T21305 differ in stderr between its own runs; conc065, conc066 repeat).

**The plan's controls** (test/core/kernel/haskell-run-controls.txt, `plan:`): `stdin-withheld` (Echo's stdin: its verdict fail,
status 3, where pass), `stdin-withheld-textio` (runtime-textio's: fail where pass), `arg-dropped` (Echo's `y`: its stderr
`Echo ["x"]`, fail where pass), each alike on both sides; `stubs-withheld` (a module with a foreign export, its pack holding its
STG and no stubs: refused by name, `control/stubs: its foreign stubs are not in haskell-stg-progs`) and `stubs-withheld-conc040`
(conc040's "wrapper" stub withheld from its pack entry: refused by name). The testsuite's programs (`;; testsuite programs:`
ffi014 and conc040) and controls run only when its pinned tree is here (bin/hsi pins --fetch testsuite's marker); on a host
without it the sample says so and leaves them out, never fetching.

### 27.14 Decisions queue 732 adds (CR11-H21 to CR11-H25), not taken: what is built carries the recommended option

**DECISION CR11-H21: where the run's plan comes from.**
- (a) **bin/hsi check's own code, moved into a library both source (bin/lib/hsi/plan.bash): its plan loop and the run inputs of
  its `one`, check calling them where they stood**: one code for the arguments, stdin, flags, stubs, C, RTS and limits. Its cost:
  bin/lib/hsi/ is in hsi's gate key (test/gate/crops/haskell.edn's `:hsi`), so hsi's steps run again once on the main host;
  hscore's key (bin/lib/core/haskell-build's) is unchanged.
- (b) A mode of bin/hsi check that writes each program's run line (its `hsi run` arguments, stdin, directory) for the core to read:
  hsi's plan exactly, but check's prelude (hsi's build, its libraries and images, GHC's source tree for the RTS headers) even for
  the samples, and the core's runs tied to check's work directory.
- (c) The core restating check's plan (as 724 did for the samples): two copies to keep in step, which this task's rule forbids.
- *Recommended: (a).*

**DECISION CR11-H22: the judge of a program.**
- (a) **As bin/hsi check judges it, by its moved code: on an arm64 host the arm64 reference, then `own_ref` (the golden files,
  `golden:`, `boot:`, `ignore`, a pending test's last newline), then GHC's record, all.T's ignore_stdout; no reference the verdict
  `no-ref`**; equal (§27.9) unchanged: the verdicts and the outputs both sides', byte for byte.
- (b) own-verdicts.tsv alone (724's, the samples'): the testsuite's and nofib's golden, boot, ignore and pending rows misread.
- *Recommended: (a).*

**DECISION CR11-H23: a program whose inputs cannot be made.**
- (a) **Refused by name before either side runs, a row `refused` with its class (`no-dump`, `unrecorded`, `stubs`, `c-build`,
  `cmm-main`, `skipped`), counted apart and not a failure**: as check's `:no-dump`, `:unrecorded`, `:hsi` (c-build) and
  `:skipped` results.
- (b) Run on hsi alone: a verdict nothing of the core made.
- (c) The run fails: 110 of the 894 have no STG in the pack today.
- *Recommended: (a).*

**DECISION CR11-H24: the plan's controls.**
- (a) **In haskell-run-sample, on the samples: a stdin withheld (Echo, runtime-textio) and an argument dropped (Echo), each
  verdict changed alike on both sides; a missing stub on a fixture (a module with a foreign export, its pack the STG and no
  stubs) refused by name**: a fixture runs on any host, the testsuite's stub programs only where its tree is.
- (b) The stub control on the testsuite's stub programs alone: no control on a host without the tree.
- *Recommended: (a)*, and (b) beside it where the testsuite's tree is (conc040's stub withheld, since the second commit).

**DECISION CR11-H25: outputs hsi itself does not repeat.**
- (a) **A row whose verdicts and statuses are alike and whose outputs are not has hsi's side run again; hsi's own two runs
  differing, the row is `unstable`, counted apart, not a failure; a stdout all.T ignores (ignore_stdout) not compared**: the core
  answers for what hsi repeats (T21651's and setnumcapabilities001's warnings counted by their timing, T21305's stack of an
  undefined behaviour do not repeat on hsi alone).
- (b) Every output byte for byte, always: these five fail the run on what neither side decides.
- (c) A list of such programs kept by hand: a second record to keep in step with the testsuite's.
- *Recommended: (a).*

## 28. CR11: Go's evaluator over goi's machine (slice 2, queue 716)

Built on branch cr11-go2-716-1217 from 41edd602f (slice 1, queue 708, merged after 713 and 710), this host (arm64, stage 0,
light runs, CPUs 0-3, GOMAXPROCS 2). §27 is kept for queue 715 (Haskell); merged after it and after 718, 721, 717 and 722,
§28.8.

### 28.1 What it is (CR11-3 (a), CR11-4 (a))

`arbace.kernel.corego` (arbace/kernel/corego.ae) runs a program's unit (slice 1's lowering, §25.1, read back from its text)
on goi's machine. It is goi's program mode (`arbace.go.run`, which bin/goi's check runs) with three of goi's vars held (each
call of goi's goes through its var, so stage 0 needs no new build, CR11-G17):

- `arbace.go.repl/define!`: each package goi defines of the program (its `:path` the unit's `go/package`'s) gives its checked
  trees and declarations to the evaluator's tables (CR11-G19);
- `arbace.go.build/build-func`: each function of the program goi builds (eagerly, in program mode) is asked of the evaluator
  first: its `core.func` (by name and line, the line its surface's, CR11-G15) compiled into the checked tree goi's builder
  takes (GOI-SPEC.md §3.7), and `build-code` makes goi's nodes of it; a function the evaluator refuses is built by goi from
  its own checked tree, the class logged (and so is a tree goi's builder refuses, class `build`); goi's liveness planner
  plans the evaluator's tree as goi's (CR11-G20);
- `arbace.go.build/op`: before `RunProgram`, the unit's functions goi never asked for (a generic function's body) logged.

`CORE_GO_LOG` gets a line a function: `core NAME LINE`, or `goi NAME LINE CLASS WHY`, and `goi var LINE var-init -` for each
package variable's initializer (goi's, CR11-G21).

**What the evaluator compiles.** Every operation of a function's regions, into the checker's node of the same meaning: variables
(`place.cell` and its bindings `:tgt`/`:n` into one declaration, a let's (`:let {:n K}`) K declarations and the rest of its
region the checker's block, `:param`, `:result`, `:range`, `:case-var`, `:recv`; a captured or addressed cell, which the unit
tells, a cell of goi's; a declared constant no variable, its reads its value), places (`place.ref` `:var`, `:global`, `:field`
by the checker's `:path`, `:index`, `:key`, `:deref`, `:addr`) and their reads and writes (`place.cell-get`, `place.cell-set`
plain, `:n` tuples, `:with` compound assignments and `:imm` increments), the control (`scf.if`, `scf.scope` `:init`, `scf.loop`
`:go :for`, `:while` and `:range` (new variables, assigned ones, and other places by `:targets`' regions), `scf.switch` `:on
:go`, `:type` and `:select`, `scf.block`, `scf.break` `:fallthrough`, `scf.continue`, `cf.br :goto`, `cf.label`, `scf.and`,
`scf.or`, `core.return`), calls (`core.call` `:callee` and `:method` with its `:recv-adjust`, `obj.call {:dispatch :interface}`,
`core.call-indirect`, `core.fn-ref`; a call of several results as operands or returned given as its results, CR11-G25),
goroutines, channels and select (`conc.spawn`, `conc.chan`, the select's runtime call and its `scf.switch`), defer, panic and
recover (`dc.wind {:defer}`, `dc.abort {:raise :panic}`, `dc.prompt {:tag "go" :frame true}` the function's frame, recover goi's
builtin), values (`core.const` by its `:val`, CR11-G18; `num.int`, `num.float`, `num.cmp`, `num.not`, `num.conv`, `str.*`,
`obj.eq`, `obj.box`, `obj.cast`, `obj.get`, `obj.array-get`, `obj.slice`, `obj.map`, `obj.new`, `obj.array-new`, `obj.closure`)
and `core.nop`'s discards. A function's tree has only the unit's operations in it: the surface (`:form`) is read for its
location alone (CR11-G15: an operation's line, a selector call's name's line, a select clause's line, a function literal's
closing brace, the lines `runtime.Caller` and a nil receiver's panic report). What runs is goi's: its nodes, frames, scheduler,
runtime and builtins, so a panic's value, a deferred call's order, a select's choice and a goroutine's run are goi's machine's
over the unit's operations.

**What stays goi's** (CR11-G21): the declarations (unit.go's items: types, constants, imports, CR11-G8 (a)), the package
variables' initializers (`unit.go {:var true}`'s regions, built by goi from its checked initializers), generic functions and
their instances (a call of one names its callee, the type arguments only in the surface), and every function the evaluator
refuses (an operation or a shape it does not take, a type the package does not spell once, CR11-G19). A row of the run is
`core` when every function of the program is the evaluator's; the variables' initializers are counted beside.

### 28.2 The run (`bin/core-kernel go --run`) and the verdicts (CR11-G22)

bin/lib/core/go-run: slice 1's programs (§25.1, `--step N --from K` alike), those whose action is `run` (bin/goi's
action_of; `-goexperiment` and `-godebug` skipped, `action`), each lowered (`arbace.kernel.go lower-list`) and run by the
evaluator and by goi, interleaved (`--reps R`), in $GOROOT/test with bin/goi's run_env and limited's limits, standard output
and error one stream. A program that runs a command (`os/exec`: Go's toolchain) is skipped (`go-command`) unless an importcfg
of std is here (bin/goi check's, `STDLIB_IMPORTCFG`): without it both runs fail alike and their outputs differ by their logs'
times. Each run is judged by the test's own verdict, Go's test driver's for a run test: status 0 and the stream the golden
.out, or empty without one. A row is **equal** (the evaluator's verdict, status and bytes goi's here), **different**,
**timeout** (both past the limit) or **refused** (by class); goi's record (test/goi/check-linux-amd64.edn, judged against gc on
amd64) beside, `agrees` or its own word. `--record` (the whole corpus) writes test/core/kernel/go-run-results.edn.

### 28.3 The light proof (2026-12-18, this host)

The round trip first (bug118's fix, 95c77bb92, then CR11-G18's `:val`): `bin/core-kernel go --step 5 --from 3`, 342 programs,
332 equal, 9 refused (generic 3, not-checked 2, typed 4), and issue28078 then failing (a literal keying two cases, fixed in
the same commit); `--from 4`, 342 programs, 338 equal, 4 refused (generic 2, shape 1, typed 1). After core 7, `--step 25
--from 0`: 69 equal.

The run, `bin/core-kernel go --run --step 5 --from K` at 6772a2b3a (logs .tmp/p716/logs/run-g{0,1,2}.*, under ulimit -v 8 GiB):

| slice | programs | equal | different | timeout | refused | skipped (action, go-command) | wall | peak RSS | speed (sum) |
|---|---|---|---|---|---|---|---|---|---|
| `--from 0` | 343 | 171 | 0 | 0 | 43 | 129 (126, 3) | 360 s | 1.49 GB | 1.96 |
| `--from 1` | 343 | 162 | 0 | 0 | 40 | 141 (136, 5) | 641 s | 3.21 GB | 1.58 |
| `--from 2` | 343 | 167 | 1 | 0 | 44 | 131 (127, 4) | 461 s | 1.73 GB | 1.76 |
| all three | 1029 | 500 | 1 | 0 | 127 | 401 (389, 12) | | | |

Every equal row's verdict is its own test's (498 pass on both, 2 fail on both: maymorestack and heapsampling, which goi's
record has passing and known, both runs failing alike here); goi's record agrees with goi's run here on 497. The one
different row is finprofiled (finalizers under a memory profile, `:known` in goi's record): goi runs it in 40 to 44 s, the
evaluator in 47 to 50 s, at its limit, so it is equal or past the limit by the host's load (equal in an earlier run of the
slice, 46.99 s; past it in this one and in two runs of its own). Its operations are the evaluator's and its output, when it
ends, goi's: a speed row, not a meaning one.

The refusals by class (127): `generic` 100 (a generic function's body, or a call of one, goi's: the type arguments are in the
surface alone, CR11-G21), `fn-ref` 7 (a method expression `T.M` as a value), `not-checked` 6 (goi's checker refuses the
program: `syscall.Mmap` 4, an `:init-order` annotation 2), `prim` 5 (`unsafe.Add`, `String`, `StringData`, `SliceData`:
goi's runtime calls the evaluator does not name), `type` 4 (an `obj.new` or `obj.array-new` the unit gives no `:type`, a
field the composite's spelling does not find, a spelling two types share), `shape` 2 (a `go/id` the unit keeps), `range` 1
(a range over a function), `absent` 1 (issue29504: a function at line 20001 the unit does not hold), `no-log` 1 (noinit: goi
refuses `go:linkname` before the evaluator is asked). The skipped (401): their action is not `run` (389) or they run Go's
command without an importcfg here (12, CR11-G24).

The core's checks after each commit (.tmp/p716/checks.sh, bin/core-kernel's check enc units control scheme-sample
managed-sample bound bound-sample go-sample wasm-sample ocaml-sample python-sample, then go-run-sample): all rc 0 at
23:23:15-23:25:02Z (c0, after 95c77bb92), 00:05:20-00:08:13Z (c2, 1daabb230), 00:27:10-00:30:03Z (c3, 1ddef63e7) and
01:00:10-01:03:02Z (c4, 6772a2b3a); after d31411d2f (c1, 23:39:42-23:41:40Z) bound failed by its keys until 85474ce06's
bound-gen (bound and bound-sample rc 0 at 23:41:59-23:42:26Z).

### 28.4 The controls and the speed (`bin/core-kernel go-run-sample`)

The samples: go_sample (slice 1's, its unit test/core/kernel/go_sample/go_sample.core: 9 functions on the evaluator, its 2
package variables' initializers goi's) and go_run_sample (test/core/kernel/go_run_sample: a panic's value through a deferred
recover, the defers' order, a select of two arms, directed channels between goroutines, a method through a pointer; 8
functions), each on the evaluator and on goi, output and status equal. The controls (test/core/kernel/go-run-controls.txt)
change go_run_sample's unit, and the evaluator's run must then differ from goi's, the changed function still the
evaluator's:

| control | the change | the evaluator's output |
|---|---|---|
| wrong-panic-value | panic's boxed operand `v`, not `v * 100` | `recovered 3` |
| swapped-operand | `st.size() - sum` | `-96` |
| channel-direction | produce's send a receive | blocked (the limit) |
| select-arm-order | the select's channels swapped between its arms | `b=A a=B` |
| defer-dropped | the deferred closure evaluated, not deferred | `d:` |
| changed-constant | `:val 100` made 101 | `recovered 303` |
| go-inline | `go produce(...)` a call | blocked (the limit) |
| withheld | no unit | every function goi's, counted |

Two controls block forever: goi detects no deadlock (its process has goroutines of its own), so the controls run at the
limit 1 (5 s of CPU, 20 s of wall time) and their row is the limit's.

The speed (CR11-16 (a)): test/core/kernel/go_run_speed (fib, a sieve, a map of strings, interface calls, a pipeline through a
goroutine), lowered, then five runs of each interleaved, the least of each: the evaluator 1.238 s, goi 0.746 s, ratio 1.66 (c4;
1.63 at c2). Over the slices' equal rows the sums' ratio is 1.58 to 1.96, small programs' cost being the load. The evaluator's
run is goi's nodes; its cost is a constant: loading arbace.kernel's namespaces and compiling the unit (about 0.5 s here), within
CR11-16's factor.

### 28.5 Versions

core 6 -> 7 (`:val` on `core.const`, managed.edn's doc; CR11-G18), and `bin/core-kernel bound-gen` after it (the boundary
units' keys). No other dialect changed; no new operation (CR11-5). (The slice's own; merged, core 7 -> 8, §28.8.)

### 28.6 The main host's runs

`bin/core-kernel go --run --record` (the whole corpus, after `bin/goi check`, whose importcfg lets the go-command programs
run; about 41 minutes here by estimate: the three fifths took 24.4) and `bin/core-kernel go-run-sample`; no executable is built.

### 28.7 Decisions slice 2 adds (CR11-G17 to CR11-G25), not taken: what is built carries the recommended option

**DECISION CR11-G17: where the evaluator meets goi.**
- (a) **An Arbace namespace on stage 0 (`arbace.kernel.corego`) holding three of goi's vars (build-func, define!, op): each
  function's operations compiled into the checked tree goi's builder takes, goi's builder making goi's nodes.** Nothing of goi
  changes, nothing is built: the evaluator is the tools' host's (stage 0 has goi), and goi's typed node kinds, frames, cells and
  scheduler are reached through the one interface goi already has.
- (b) A Go package beside goi's back end (`go/arbace/coregoi`, as 707's coreocaml) making goi's nodes through goi's
  factories (`b/op`'s natives) directly, built into an executable of its own: the factories' contracts (slot kinds, cells,
  liveness plans, defer's frames) repeated outside goi's builder, and an executable linking goi's machine to build (the
  8 GiB cap here, the main host's).
- (c) A tree-walking evaluator of its own in Arbace: goroutines, channels, select, defer and panic its own, not goi's
  machine's, and many times slower.
- *Recommended: (a).* Its cost: the tree goi's builder takes is the checker's shape, which the evaluator must keep in step
  with (GOI-SPEC.md §3.7); a node it makes wrong is caught by goi's builder (the function then goi's, class `build`).

**DECISION CR11-G18: a constant's value in the unit.**
- (a) **The lowering writes `:val` on the operation whose result is a constant expression's value, at its type (an integer,
  `(core.go/int TEXT)` beyond a long, `(core.go/double ...)`, `[:c RE IM]`, a string, a boolean); the evaluator takes it
  and evaluates none of its operands.** core 7.
- (b) The evaluator computes constants from their operations: Go's untyped arithmetic (exact rationals, then the type's
  rounding and overflow rules) and iota repeated outside the checker.
- (c) From the surface (`:form`): against §28.1's rule that the operations alone say what runs.
- *Recommended: (a).* A constant's value is the checker's (the lowering already reads it there for `:type`). Note: a zero
  value `(zero T)` keeps no `:type` of its own (its type form has no node of the checker's); the evaluator takes the
  variable's type from its reads, its address, else the checked declaration of its name on its line (CR11-G19).

**DECISION CR11-G19: types and names through goi's checked package.**
- (a) **By spelling and name: an operation's `:type` (types.TypeString's) through the types goi's checker gave the function's
  own tree first (its local types), then the package's; a callee, a package variable and a method by name through the
  package's checked trees and declarations; a variable the unit gives no type (a zero value never read) typed by the checked
  declaration of its name on its line; another package's declared constant (`core.const {:const "pkg/Name"}`) valued by
  goi's checked package, the platform's.** A spelling two types of one scope share is refused (`type`). The last is forced:
  the unit's `:val` of another package's constant is tamago's library's (CR11-G2 (a)), and tamago's syscall spells
  `SIGCHLD` 1 where linux's is 17 (sigchld.go sent itself SIGHUP on the evaluator).
- (b) The types in the unit (Go's types as the `type` dialect's definitions): the declarations moved into the core, a slice
  of its own (CR11-G8 (a) left them goi's).
- *Recommended: (a)* for slice 2; slice 1's CR11-G2 then wants (b) of its own (linux's library for the lowering's
  constants), or the lowering to write no `:val` on another package's constant.

**DECISION CR11-G20: goi's liveness plans.**
- (a) None for an evaluated function: its slots live to its end, goi's builder's behavior without a plan. stackobj3 (a
  finalizer that must run after a variable's last use) then fails on the evaluator and passes on goi.
- (b) **goi's planner over the evaluator's tree: a let's bindings and the rest of its region given as the checker's block
  (`:let true :decls :stmts`, the shape the planner reads), the variables the evaluator's own objects by identity.**
- *Recommended: (b).* The planner is goi's, unchanged; a tree it cannot read has no plan (goi's own rule), the slots then
  live to the end as in (a).

**DECISION CR11-G21: what stays goi's, and what a row counts.**
- (a) **Package variables' initializers, generic functions and their instances, and the functions the evaluator refuses are
  goi's; a row is `core` when every function of the program is the evaluator's, the initializers counted beside.**
- (b) The initializers on the evaluator too (goi's `build-inits` given the unit's `unit.go {:var true}` regions): the next
  step, a hook more.
- (c) A row `core` only when nothing is goi's: most programs with package variables refused.
- *Recommended: (a), then (b).*

**DECISION CR11-G22: the verdict and the comparison.**
- (a) **The test's own verdict (Go's test driver's for a run test) on both runs here; a row equal when the evaluator's
  verdict, status and bytes are goi's; goi's record beside, never the judge** (it is amd64's, judged against gc, and this
  host is arm64: a float's conversion differs, CR11-16).
- (b) Against goi's record alone: rows would differ by the host, not by the evaluator.
- *Recommended: (a).*

**DECISION CR11-G23: the speed.**
- (a) **Whole runs, five of each interleaved, the least of each (707's), the evaluator's cost of loading arbace.kernel and
  compiling the unit counted.**
- (b) Only the run after the load: the evaluator's code is goi's nodes, so it would read 1.0 by construction.
- *Recommended: (a).*

**DECISION CR11-G24: the go-command programs and the controls that block.**
- (a) **A program that runs a command is skipped here unless bin/goi check's importcfg of std exists (the main host's runs
  have it); the controls run at the limit 1, a blocked control's row the limit's.**
- (b) `go list -export std` made here: a build of std on this VM, against its rule.
- *Recommended: (a).*

**DECISION CR11-G25: the conversions the unit leaves implicit.**
- (a) **The evaluator adds the checker's conversion to an interface where a value of a non-interface type meets an
  interface-typed target and the unit has no `obj.box`: a call's several results passed (`fmt.Sprintf(fmter())`), returned
  (`return h()`) or assigned (`i, ok = <-c` into an interface), and a call of several results boxed as one (`obj.box` of a
  tuple: each value boxed).** Go's assignability, decided by the types alone.
- (b) The lowering writes an `obj.box` per value there (the unit then says it): slice 1's lowering changes, the units of
  the record move.
- *Recommended: (a)* for slice 2 (the evaluator's rule is the one the lowering's would be); (b) when slice 1's lowering is
  next changed, the evaluator's rule then unused.

### 28.8 The merge

Merged onto the chain's tip 3882b1e5f (715's §27, 718's §24, 721's table check, 717's §26.9, 722) as a fast-forward of the
chain. What changed against the text above:

- **core's version.** The chain already had core 7 (715's merge, §27.8), so this slice's core 7 never shipped and is dropped:
  the chain's dialects.edn is kept and one version appended, core 8, the SHA-256 of the merged tables (`:val` on `core.const`
  beside the chain's definitions). No other dialect moves: `bin/core-kernel enc` names core alone. §28.5's "core 6 -> 7" reads
  core 7 -> 8 on the chain.
- **The boundary units.** `bin/core-kernel bound-gen` run again on the merged tree (core 8 moves their by-name keys):
  test/core/bound/bzip2.core, mixed.core and go/arbace/corebound/adapters.ae rewritten.
- **The tables' docs.** `core.const`'s doc (managed.edn) is this slice's line, one string; 721's known-keys check holds on it
  (no key added, none refused), and the chain's escaped quotes elsewhere in managed.edn stay.
- **bin/core-kernel.** Both sides' verbs and help kept (`go --run`, `go-run-sample` beside `python --run`,
  `python-run-sample`, `haskell-sample`, `haskell`), the no-verb list their union, and `-h` printing the whole header again.
