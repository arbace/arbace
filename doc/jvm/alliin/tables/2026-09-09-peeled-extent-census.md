# The `let` extent census, and the continuation the sugar puts back inside it (2026-09-09)

Base `1ecb03d9`, `class=2718 differing=61`. The target was `core$generate_proxy`,
whose whole remaining difference was constant-pool order: Clojure interns a
`let`'s local names when that `let`'s body ends, so where the `let` ends decides
pool order, and `(. cv (visitEnd))` sat **inside** our `let` and **outside** the
source's.

## The bytes

`javap -p -v`, reference against the round, is **82 lines** and three groups:

| group | lines |
| --- | ---: |
| pool: 14 local-name `Utf8` against `visitEnd`/`toByteArray` and their two `Methodref` | 34 |
| the two `invokevirtual` operands that name them | 4 |
| `LocalVariableTable` **lengths** -- 14 entries, `1591 1541` against `1591 1565` | 28 |

Every start matches and every length is **24 bytes long**, which is exactly the
`aload cv; invokevirtual visitEnd; ... toByteArray` tail. So the LVT was *not*
byte-identical, as `doc/DEAD-ENDS.md` recorded on the placement round; only the
`LineNumberTable` was. The extent is the whole of it.

## The census: 14 classes, 161 entries, **0 byte-identical**

`javap -p -v` over all 2718 AOT classes of both builds, keyed on
`(start, slot, name)` and compared on **length**:

| entries | class |
| ---: | --- |
| 57 | `cloiure/core/Vec` |
| 35 | `cloiure/pprint$exponential_float` |
| 22 | `cloiure/main$repl` |
| 14 | `cloiure/core$generate_proxy` |
| 10 | `cloiure/pprint$pprint_ns_reference$fn__1` |
| 8 | `cloiure/repl$find_doc` |
| 4 | `cloiure/pprint$pprint_ns_reference$fn__1$fn__3` |
| 2 | `cloiure/pprint$write` |
| 2 | `cloiure/pprint$pprint_condp$fn__1` |
| 2 | `cloiure/pprint$fixed_float` |
| 2 | `cloiure/core$generate_interface` |
| 1 | `cloiure/main$main_opt` |
| 1 | `cloiure/core$generate_class` |
| 1 | `cloiure/core$drop_while$fn__1$fn__1` |

**Not one byte-identical class has an extent disagreement**, so the tier is
23% of the 61-class front and carries no hostage. It is also not one mechanism:
`Vec`, `exponential_float`, `main$repl`, `find_doc` and both
`pprint_ns_reference` classes are the clearing-store and arm-continuation
families already priced in `doc/DEAD-ENDS.md`.

## Why `CloiureBody.peeled` is blind to it

`peeled` walks a `(do A B)` chain and splits where the tail lies outside the
binding's `LocalVariableTable` scope. Printed at the deciding line over a
`cloiure.core` decompile:

```
PEELX none n=reflect_Method_keyfn s=1854 e=3132 last=3156 head=(loop [seq_6 (seq (sort-by (comp reflect_Method_keyfn first) ...
```

**The body is not a `do` when `peeled` runs.** `core_proxy.clj:250-269` is three
`doseq` forms and they arrive at `CloiureBody` as one nested `loop` chain whose
exit continuation `ifCore` has folded into an arm. The `(do <loop>
<continuation>)` shape only exists after `CloiureSugar.doseq` rebuilds it, and
`CloiureSugar` runs after the body is rendered. So the extent cannot be decided
where the extent is decided.

## The rule: `shrunk`, a post-`rewrite` pass beside `sunkScope`

`sunkScope` is the precedent -- a pass that runs after `rewrite` and before
`merged`, reads `CloiureBody.rows()` for a binding's `LocalVariableTable` range,
and **sinks** a `let` into the sub-form the range names. `shrunk` is its
complement: it walks the `do` chain of a `let` body and **lifts** the trailing
statements out when the class file says the scope closed before them.

Two pieces of evidence, neither of them a text key on the statement itself:

- `CloiureBody.rows().get(name)[1]` -- the binding's scope end. Keyed on the
  bound name, `{-1,-1}` when two bindings of that name disagree.
- `opens(rest)` -- the bytecode offset the tail begins at. `SPANS` holds
  **expression** texts, not statement sequences, so a `(do A B)` tail has no
  entry of its own and the walk descends the `do` chain to its first
  expression. That descent is the difference between splitting at
  `(do visitEnd [cname ...])` and splitting one level too deep at
  `[cname ...]`, which was the first shape built and which left `visitEnd`
  inside.

## The propagation, and the bound it needs

The 14 bindings of `generate-proxy`'s `let` are a chain of single-pair `let`s
that all close at the same offset, and only the innermost, `reflect_Method_keyfn`,
has a unique enough name for `rows()` to answer: `mm`, `considered` and
`ifaces_meths` are each bound three times and read `{-1,-1}`. So the lift
propagates -- a `let` whose body is the `(do (let ...) tail)` a deeper lift just
built lifts the same tail.

**Unbounded, that propagation loses more than it gains.** The first build
propagated at any position in the walk and the outer
`(let [cv ... gen-method ...] ...)` -- which in the source *does* contain
`(. cv (visitEnd))` -- lifted the tail out too: `generate_proxy` went from 82
`javap` lines to **96**, its 14 inner names now right and 17 outer names now
wrong, and `differing=` read **61 -> 61**. Requiring `at == f.kids.get(2)`, so
the propagation only fires when the lifted `do` **is** the `let`'s own body, is
the whole correction.

## Scoring, both joins

Module-wide with a print at the deciding line, `--thread-count=1`, output
`diff -rq`-identical to the uninstrumented run:

| | count |
| --- | ---: |
| walk positions the pass reaches | 338 |
| accepted | **11** |
| refused: the tail opens inside the scope | 85 |
| refused: `rows()` has no unambiguous end | 143 |
| refused: the tail has no span to compare | 96 |
| refused: the tail reads the binding | 1 |
| **emitted files that move** | **2** -- `core_proxy.clj`, `genclass.clj` |
| **classes that move** | 2, both already differing |
| **byte-identical classes that move** | **0** |

`cljhalf.sh` over a whole-module decompile: **`class=2718 differing=61 -> 60`,
1 gained, 0 lost.** `cloiure/core$generate_proxy` closes -- 82 `javap` lines to
**0**, byte-identical -- and `core$generate_class`, a write-off, is unchanged at
5700.

## What is left of the mechanism

The two refusal columns are the headroom and neither is worth a round on this
population. `rows()`'s 143 are 65 `gen`, 26 `end_label` and a tail of names
`genclass.clj` binds many times over -- the documented name-keyed-map hazard of
`doc/tables/2026-09-09-text-keyed-maps.md`, which would need a per-occurrence key
rather than a wider lookup. The 96 without a span are statement sequences
`SPANS` does not hold. And the census above says the remaining 13 classes with
an extent disagreement are other mechanisms, so there is no second class behind
this one.
