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
  a unit's header, every operation's stable id and the ids it supersedes (§6), and the definitions' families and effects (§7).
  An MLIR section is a unit once its operations have ids; a unit is MLIR's generic text once they are dropped.
- **Plain data for the Clojure reader**, as MLIR's forms are (doc/mlir/SPEC.md §1): lists, vectors, maps, symbols, strings,
  numbers, booleans, keywords and nil; no data reader, no tagged literal, no `#` dispatch. go-whim's `#N` marks (its
  doc/GRAPH.md) are keys here: `:id N`.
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
    (block bb0 [[%a i32]]
      (op [%1] arith.addi [%a %a] :type (fn [i32 i32] [i32]) :id 3)
      (op [] func.return [%1] :type (fn [i32] []) :id 4)
    )
  )
] :attrs {:function_type (fn [i32] [i32]) :sym_name "f"} :id 2)
```

A unit is one text: a header, then its top-level forms. The header is `(core/unit H)`, H a map:

| key | value |
|---|---|
| `:next-id` | required: the id the unit's next new operation takes (§6), a positive integer above every id the unit has given |
| `:source` | optional: where the unit came from, a map (`:crop` a keyword, and the crop's own names for the place: a file, a section, a form) |

The top-level forms are operations (§3) and MLIR's top-level forms: `(attr-alias-def "n" A)`, `(type-alias-def "n" T)` and
`(file-metadata ...)` (doc/mlir/SPEC.md §5). A unit is MLIR's section: its operations are the implicit module's body.

**The layout** (the printer's, so the reader's input when the text is canonical): the header on the first line; each top-level
form from column 0; an operation without regions on one line; an operation with regions over lines, `(op RESULTS NAME OPERANDS`,
the keys before `:regions`, ` :regions [`, a newline, each region `(region` on a line of its own one depth in, each block
`(block NAME ARGS` one depth further, the block's operations one depth further still, each block's and region's `)` on a line of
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

The keys after the operands are present only when they hold something, in that order. A successor with arguments is not
MLIR's generic syntax and is not a kernel form either: a branch passes values through its operands, the definition saying which
go to which successor.

## 4. Regions, blocks, values and names

```
(region BLOCK ...)                       a region: its blocks, the first the entry; (region) has none
(block NAME [[%a T] [%b T L] ...] OP ...) a block: its name, its arguments (a type, a location third when written), its operations
```

A block's name is a symbol (`bb0`) or a string; an entry block written without a label is `nil`. Values are named by symbols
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

- **Every operation of a unit has an id**, `:id N`, a positive integer, unique in the unit and below the header's `:next-id`.
  go-whim's rule (its doc/GRAPH.md; doc/CORE-SURVEY.md, "The program as a graph"): an id survives every edit around its
  operation, and is never given twice. A new operation takes `:next-id`, which then grows by one; a removed operation's id is
  not given again, because `:next-id` never goes down.
- **Supersession.** An operation that replaces others (a pass's rewrite, a lowering's operation made from a crop's form, a split
  or a merge) names their ids in `:from`. Each is below `:next-id` and none is live in the unit: what is superseded is gone.
  Two operations may supersede the same id (a split). The chain of `:from` leads back to the operations a crop's import made;
  their locations lead to the crop's forms.
- **What has no id.** Regions and blocks are an operation's parts, addressed by its id with a region's index and a block's
  index; values are addressed by their names, or by an operation's id with a result's index. An id names an operation within
  its unit; another unit's operation is named by its symbol.
- **Locations** are MLIR's: a crop's import gives each operation its form's place in the crop's source (`(file-loc "f" L C)`,
  or `(name-loc ...)` and `(fused-loc ...)` where a form has more than one), and a pass keeps or fuses the locations of what it
  replaces.
- **The order of ids is the order of creation**, not of the text: an import gives ids in the order it meets the operations (the
  MLIR bridge: the text's, an operation before its regions' operations), and later operations take larger ones wherever they
  are put.

## 7. Definitions and the two families (D1)

An operation's definition is data:

```
{:name arith.addi :family :value}
{:name memref.load :family :place :effects [[:read :default [:operand 0]]]}
{:name scf.for :family :value :recursive true}
{:name func.call :family :place :effects :unknown}
```

| key | value |
|---|---|
| `:name` | the operation's name |
| `:family` | `:value` or `:place` |
| `:effects` | a place operation's effects: a vector of `[KIND RESOURCE ON]`, KIND `:read`, `:write`, `:alloc` or `:free`, RESOURCE a keyword (`:default`, the memory of the world its operand is in; a named resource), ON `:op`, `[:operand I]` or `[:result I]`; or `:unknown`, every effect on every resource |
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
- **An operation with regions** whose definition is `:recursive` has its regions' effects; a loop or a branch over value
  operations is a value operation.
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
| none of these | `:place`, `:effects :unknown`; counted apart when the operation is a symbol isolated from above (`Symbol` and `IsolatedFromAbove`: a function, a module, a global), which runs nothing where it stands |

The core's own dialects (flat, managed, places, control, numerics, ...) are defined in this shape by the stages that build
them, from the ruled vocabulary (test/core/candidates.edn): CR2 and CR3 the flat dialect, CR7 the managed and control ones.

## 8. The checks (`bin/core-kernel`)

- **`check`**: the samples (`test/core/kernel/*.core`) read and print back byte for byte, with no problem; then the negative
  controls (`test/core/kernel/controls.edn`): each a sample changed one way (an id given twice, an operation without an id, an
  id at or above `:next-id`, a superseded id still live, `:from` out of order, a key out of order, an unknown key, a block
  without its argument vector, a non-data value, a missing header, a changed form printed against the sample's bytes), each
  of which the reader or the judge must reject with the message the control names.
- **`mlir`**: every section of the MLIR crop's read corpora (its core tier, its core conversions' inputs and its samples,
  doc/mlir/SPEC.md §7.1) that MLIR's reader reads, as a unit: its forms given ids, printed, read back to the same unit,
  printed again the same bytes, with no problem; its ids dropped, the same forms as MLIR's reader gave; printed with its layer,
  the section's text byte for byte. Every section the read level passes (test/mlir/read-results.edn) must pass; the sections
  MLIR's reader does not read (custom forms not ported, the invalid cases) are counted and left to the MLIR crop's classes.
  Then MLIR's dialects' definitions from mlir/ods.edn by §7's table, and the census: every operation of the passing sections
  counted by its definition's family. The counts must equal the record, `test/core/kernel/mlir-results.edn` (`--record` writes
  it). Its negative controls, on the first three passing sections: an operation renamed in the unit's text, the header's
  `:next-id` lowered, a space added, the section's layer dropped, each rejected by the judge it names.

## 9. As built (2026-12-15, branch core-1215)

The pieces: `arbace/kernel.ae` (the forms' walks, `assign-ids` and `strip-ids`, the printer, the reader and its checks of shape,
data and identity, the samples and controls), `arbace/kernel/mlir.ae` (MLIR's forms as units and back, the corpus run, the
definitions from ODS and the census, the record), `bin/core-kernel` (`make core-kernel`), `test/core/kernel/`: three samples
(`mlir.core`, MLIR's dialects with branches, successors, properties, block arguments' locations and an alias; `flat.core`, a C
function lowered into would-be core dialects, with a source type, an overflow licence and `:from`; `top.core`, MLIR's top-level
forms, a module, an empty region, a big integer, a set and a map of ten keys), `controls.edn` (21 controls) and
`mlir-results.edn` (the record). The full tier's step `core-kernel`; the kernel's paths are out of every key until a stage embeds
them (`bin/lib/version.bash`, `arbace/j2g/embed.ae`, `test/gate/audit.ae`; `test/gate/gate-key-crops-test.bash`).

| level | judged | result |
|---|---|---|
| the samples | 3 | read with no problem, printed back byte for byte |
| the controls | 21 | each rejected with the message it names |
| MLIR's read corpora | 10,138 sections | 9,573 pass as units (91,389 operations, 2,301 names); 565 not read by MLIR's reader, all of them read errors (the invalid cases); 0 fail. Every one of the read level's 9,569 passes passes |
| the MLIR level's controls | 12 (4 on each of 3 sections) | each rejected by the judge it names |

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
speculatable); place 1,959 (191 with declared effects, 325 computed in C++, 33 definitions, 1,410 undeclared). **The corpus by
family** (the 91,389 operations of the passing sections):

| family | rule | operations | share | names |
|---|---|---|---|---|
| value | no effect | 47,403 | 51.9% | 751 |
| value | recursive | 4,343 | 4.8% | 33 |
| place | declared | 5,420 | 5.9% | 116 |
| place | computed (C++'s `getEffects`) | 9,569 | 10.5% | 236 |
| place | definition (a symbol isolated from above) | 16,093 | 17.6% | 12 |
| place | undeclared | 6,706 | 7.3% | 712 |
| place | unregistered (no definition) | 1,855 | 2.0% | 441 |

More than half of what MLIR's tests write is value operations. The place operations are of four kinds, and only one is a fact
about memory: the declared (memref's loads and stores, allocations). The computed (LLVM's load and store, the vector transfers,
Linalg's structured operations, the transform dialect) wait for their `getEffects` ports; the definitions (`func.func`,
`llvm.func`, `builtin.module`) run nothing where they stand and are unknown only by MLIR's rule; the undeclared are calls and
intrinsics (NVVM's, OpenMP's), which are unknown by nature. No operation needed a third family.

**Bounds** (doc/core/PLAN.md §1, rule 4). The MLIR level: 62 to 70 s for the 10,138 sections in one process on 4 threads (MLIR's
read, the unit's print, read and print again, the ids dropped, MLIR's print with the layer); the whole step 98 s, peak 1.6 GiB.
The crop's own read level on the same host the same day: `bin/repr-mlir roundtrip`, 6 min 13 s for the same three corpora with
its attributes' level and its controls, peak 2.5 GiB. The kernel's share of the 62 to 70 s (its print and read alone) was not
measured apart.

**Left for the stages that need it**: the core's own dialects' definitions in §7's shape (CR2, CR3, CR7); a structural check of
values (each name defined once in its scope, each use defined: MLIR's verifier in the crop, `arbace.mlir.verify`, does it for
MLIR's dialects); units across files and ids beyond a unit (D3, CRS21).
