# The continuation key sizes at one line; the `CODE` tier at 124 (2026-09-08)

Branch `contkey-aed29a` off master `b57f8beb`. **Base re-derived: `class=2718
differing=124 caused=0`.** No decompiler change.

## Sizing the continuation-keyed placement

`hits()` was instrumented to print every placement it evaluates as `HHIT` or
`HORPH` rather than only the misses. Over 45 per-unit decompiles: **111296
placements hit and 24973 orphaned**.

Of those, keys opening with a binding head -- `(let [`, `(loop [`, `(binding [`,
`(if-let [`, `(when-let [`, `(letfn [`, `(with-open [`, `(doseq [`, `(dotimes [`,
`(for [`:

| | hit | orphaned |
| --- | ---: | ---: |
| all binding-head keys | 486 | **338** |
| distinct | 464 | 249 |
| `(let [` | 269 | 267 |
| `(loop [` | 42 | 56 |
| `(when-let [` | 69 | 0 |
| `(if-let [` | 34 | 5 |
| `(doseq [` | 37 | 0 |
| `(with-open [` | 18 | 5 |
| `(dotimes [` | 11 | 5 |
| `(for [` | 6 | 0 |

**The continuation shape is narrower than that.** A continuation rendering is a
key whose *head* -- the binding form up to the close of its vector -- does occur
in the emitted file while the whole key does not. Of the 338, **122 in 10
files** are that shape, and 216 are orphans whose head is absent too.

**And 90 of the 122 are `gvec.clj` alone**, at lines 52, 66, 70, 89, 96, 121,
125, 140, 182, 189, 213, 216, 357, 371, 394, 441, 456 and 462. The next largest
is `java.clj` at 20; every other file is 3 or fewer.

**None of the 90 reaches a wanted line.** `cloiure/core/VecSeq` is the reachable
`LINESONLY` class in that unit and it wants 59, 90, 99 and 126; the
continuation-shaped orphans there fall on none of them. The orphans `VecSeq`
does have at 59, 90 and 99 are `(or s ())`, `or__1__auto__` and `(next s)` --
the `and`/`or` resugar, already characterised as a consumption.

**So the cause reaches exactly one of the fifteen reachable lines**:
`cloiure/core$asm_type`'s 664, whose placement is keyed on
`(let [strx (str c)] (.replace …))`. And closing it was already measured to
*move* the error rather than remove it -- `pc 188` becomes right and `pc 182`
becomes wrong. **One line, and it is the line already written off.** Stopping
here rather than building.

## The `CODE` tier at 124, which is where the classes now are

34 classes, **`mass.py` total-delta 1635**.

| family | classes | delta | share |
| --- | ---: | ---: | ---: |
| `RECURDUP` | 3 | 906 | 55.4% |
| `META` | 4 | 634 | 38.8% |
| `OTHER` | 26 | 64 | 3.9% |
| `RECURSHARE` | 1 | 31 | 1.9% |

| delta | class | family |
| ---: | --- | --- |
| 875 | `cloiure/core$generate_class` | `RECURDUP` -- **write-off**, refuted from three directions |
| 518 | `cloiure/core__init` | `META` -- **write-off**, 517 reader `{:line :column}` maps |
| 60 | `cloiure/core/server__init` | `META`, same write-off |
| 31 | `cloiure/repl$find_doc` | `RECURSHARE` |
| 28 | `cloiure/tools/deps/interop__init` | `META`, same |
| 28 | `cloiure/main__init` | `META`, same |
| 26 | `cloiure/pprint$pprint_ns_reference$fn__1` | `RECURDUP` |
| 13 | `cloiure/repl$source_fn` | `OTHER` |
| 13 | `cloiure/core$destmap_STAR_` | `OTHER` -- the `and` resugar, discriminator already in the input |
| 9 | `cloiure/core$proxy` | `OTHER` -- unknown after two wrong attributions |
| 8 | `cloiure/core_deftype__init` | `OTHER` |
| 5 | `cloiure/pprint$base_str` | `OTHER` |

**Netting the two named write-offs and the three other `META` `__init`s leaves
126 of reachable mass**, 7.7% of the tier, spread over 29 classes.

**And 22 of the 34 carry no mass at all** -- the instructions differ in order, in
a name or in a constant, which `mass.py` is blind to by construction:

`core$_SLASH_`, `core$condp$emit__1`, `core$emit_defrecord`,
`core$emit_defrecord$ilookup__1`, `core$emit_defrecord$imap__1$fn__3`,
`core$fn__82`, `core$load_one`, `core$print_throwable$print_via__1`,
`core$with_open`, `core/Vec`, `core/server$remote_prepl`, `gvec__init`,
`main$repl`, `pprint$convert_ratio`, `pprint$exponential_float`, `pprint$fn__7`,
`pprint$pprint_condp$fn__1`, `pprint$translate_param`, `pprint/cl_format__init`,
`reflect/AsmReflector$fn__6`, `test/junit$message_el`,
`tools/deps/interop$invoke_tool`.

That is the shape of the next front: **two write-offs carrying 85% of the mass,
a dozen classes carrying 126 between them, and 22 whose defect no mass measure
can see.** Ranking them wants `cmp` and `javap -p -c -constants` per class, not
`mass.py`.
