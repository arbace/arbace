# A bare symbol has no reader line: `{}` against
# `cloiure.lang.PersistentArrayMap/EMPTY` against `(. C EMPTY)` (2026-09-13)

Base `59678a6f`, worktree `alliin-fastclj`, branch `fastclj-32`. Every build,
decompile and AOT in this worktree, against this worktree's own
`build/modules/alliin.cloiure`.

## 1. `cljhalf.sh` was 9.1 s, not forty minutes, and it is 5.1 s now

The previous round's note said "a full clj-half measurement is five seconds,
against the three to forty minutes every previous round paid", and located the
cost in `cljhalf.sh`'s 2718 `cmp` subprocesses. Timed back to back in one
worktree on the shipped sources, with the reference build warm:

| | wall |
| --- | ---: |
| `git show HEAD:test/cljhalf.sh` | **9.1 s** |
| the `cmp` loop alone, over the same output tree | 2.6 s |
| `cloiure.lang.Compile` over all 32 namespaces | 4.5 s |
| `test/cljhalf.sh` with `test/cljcmp.py` | **5.1 s** |

So the forty minutes is `iterate.sh`'s, not `cljhalf.sh`'s; the script was
already nine seconds and the rewrite buys four. What it also buys is the output
line, which now carries the two class-name counts the round gate previously
derived with a separate pass:

```
class=2734 differing=0 round-only=0 reference-only=0 caused=0
```

**That is the control-floor reading**, taken on the shipped `.clj` sources: all
four zeros. It is the line that separates a harness fault from an emitter
defect, and it read `differing=1` for as long as `--limit-modules java.base` was
missing. `cljcmp.py` also writes `<list>.round-only` and
`<list>.reference-only` beside the differing list, so
"reference-only rising means classes lost" is one `wc -l` rather than a census.

## 2. The measurement loop this round ran on

A **hybrid tree** -- the shipped sources with the emitted `.clj` swapped in --
plus two per-namespace decompiles staged outside the shared `flock`:

| staging | classes | decompile |
| --- | ---: | ---: |
| `cloiure/core*`, `cloiure/core/*`, `gvec`, `main`, `repl`, `genclass`, `instant`, `uuid`, `set`, `walk`, `string`, `template`, `edn` | 1718 | 31 s |
| everything else but `cloiure/asm/` and `cloiure/lang/` | 995 | 10 s |

Five files are put back from the shipped sources because a per-namespace
decompile is known to be wrong for them: `core/reducers.clj` (`cloiure.core.
reducers.Cat` is under `cloiure/core/reducers/`, which a `cloiure/core/*.class`
staging misses), `core/protocols.clj`, `core/server.clj`, `instant.clj` and
`datafy.clj` (`Throwable->map` demunges to `Throwable_>map` with no
`cloiure.core` `__init` in the group). With those five shipped the hybrid reads
`class=2718 differing=26` on master's own decompiler, against the round's own
number plus whatever those five hold -- the census at 32 put one class,
`core/server__init`, in them.

The whole edit-measure cycle is then **javac one module, two decompiles, one
AOT: about 55 seconds**, and the emitted radius of a change is a `diff -rq`
between two decompile trees.

## 3. The rule

`EmptyExpr.emit` in `Compiler.java` emits `getstatic
cloiure/lang/PersistentArrayMap.EMPTY` and **no line number**;
`StaticFieldExpr.emit` emits `gen.visitLineNumber(line, gen.mark())`
immediately before the same `getstatic`. So the class file records which of
`{}` and `cloiure.lang.PersistentArrayMap/EMPTY` the source wrote, and the
evidence is a `LineNumberTable` row at the getstatic's own offset.

A third case is separated by the row's *value*. A bare symbol carries no reader
`:line`, so `StaticFieldExpr` takes the line in effect -- the enclosing form's;
a `(. C EMPTY)` list is tagged by `LispReader.ListReader` with the line its own
open paren sits on. So where the row at the offset is **higher** than the row
before it, the source wrote the parenthesised form.

`CloiureBody.rowOpensAt(int)` returns 0, 1 or 2 for those three cases and the
`EMPTY` branch of `field` spells the field accordingly.

## 4. What it reaches, and the guard that made it safe

275 `getstatic cloiure/lang/*.EMPTY` sites in the 2718 AOT classes. Under the
rule's own index convention (`lines` from pair 1, so a lone pc-0 row -- the
method's own line -- is not read as a getstatic's):

| | sites |
| --- | ---: |
| no row at the offset: `{}` | 217 |
| row equal to the one before it: the bare symbol | 51 |
| row above the one before it: `(. C EMPTY)` | **7** |

The library writes the long form at exactly **six** source sites, and a `grep`
over `cloiure/**.clj` finds all of them: `gvec.clj:90`, `:113`, `:126`,
`core.clj:4391`, `:4440` and `:4510`.

**The blanket form of the rule loses nine classes, and the reason is the sixth
site.** `core.clj:4510`'s `cloiure.lang.PersistentArrayMap/EMPTY` is inside
`destructure`'s syntax-quoted template, so it is emitted into **every**
destructured map in the library -- 45 of the 48 sites whose previous instruction
is a `pop`. `CloiureSugar.normalised` matched that chain with
`empty.kind == '{' && plain(empty) && empty.kids.isEmpty()`, so spelling the
field long stopped the destructuring inverse firing and `zip.clj:127` came back
as `(let [[node map__1] loc map__1 (if (seq? map__1) ...`. Measured: **1 gained,
9 lost**, radius 15 files.

`CloiureSugar.emptyArrayMap` accepts either spelling, and the radius falls to
**two files**, `core.clj` and `gvec.clj` -- the five remaining ground-truth
sites and nothing else.

The seventh dot-form candidate is scored the same way. Seven sites have a row
above the one before it; six of them read *backwards* at pc 0 (`492` after
`494`, `1964` after `1966`, `676` after `677`, `206` after `227`, `6782` after
`6785`, `373` after `382`) and are macro-template lines in classes that are
already byte-identical. Only `core$array_map` reads forwards, `4391` after
`4386`, which is what a sub-form's own reader line must do: it cannot precede
the line its enclosing `fn` opens on. `own > before` is therefore 1 candidate
and 0 byte-identical classes touched.

## 5. Measured

| | classes | gained | lost | radius |
| --- | ---: | ---: | ---: | --- |
| base `59678a6f`, hybrid | 26 | -- | -- | -- |
| `rowOpensAt` alone | 34 | 1 | 9 | 15 files |
| with `emptyArrayMap` | 25 | 1 | 0 | 2 files |
| with the `(. C EMPTY)` branch | **24** | **2** | **0** | 2 files |

On the full round, against a module decompile made with a `git archive
59678a6f` build of the decompiler and put through the same `cljhalf.sh`:

| | class | differing | round-only | reference-only |
| --- | ---: | ---: | ---: | ---: |
| master `59678a6f` | 2718 | **27** (98.99%) | 0 | 16 |
| `fastclj-32` | 2718 | **25** (99.08%) | 0 | 16 |

`cloiure/core$array_map` and `cloiure/core$seq_to_map_for_destructuring` close
and nothing is lost. `cloiure/core/VecSeq` goes **6 wrong rows to 3**: its
`59:0`, `90:32` and `126:32` land and its three off-by-one placements remain.

Instruction mass is **unchanged at `total-delta=1233`** across the change
(`classes=27` to `classes=25`), which is what certifies the two classes closed
on line rows alone; `cdelta.py` is unchanged at `3 classes, extra 2, missing 1`.

**A regression the gate's own verdict line passed.** The first full gate read
`== all clean` with `cljround.sh` at `byte baseline 41: 30 now match, 0 newly
differ` -- and **90.60% byte identical**, where master reads **100.00%**. The
baseline file records a 41-class front long since closed, so a regression inside
those 41 never reports as "newly differ": read the percentage, or run
`ALLIIN_MODULES=<a master build> ./test/cljround.sh` for the comparison. The
cause was `emptyArrayMap` matching the literal `cloiure.` spelling while
`cljround.sh` decompiles upstream's `clojure.jar`, where the emitted runtime
name correctly carries `clojure.`; `isRuntimeAtom`, the atom analogue of the
existing `isRuntimeCall`, restores `117 of 117`.

## 6. `core/VecSeq`'s residue, priced

| wanted | ours | source | mechanism |
| ---: | ---: | --- | --- |
| `99:46` | `98:46` | `(recur (inc i) (next s))` | the head left at the end of the previous line |
| `104:20` | `103:20` | `(or (instance? ...Sequential o) (instance? java.util.List o))` | the same |
| `125:4` | `126:4` | `(let [s (.chunkedNext this)]` | the method head takes 125 and pushes the `let` to 126 |

The first two are the documented largest and widest-risk line group; the third
is a `deftype` method's own opening line, which `(more [this]` two methods
earlier already gets right, so the two are not one rule.

## 7. What the EMPTY census does *not* license

`core.clj:4510` is a syntax-quoted template and its 45 emitted sites are
invisible in the emitted text -- the sugar consumes the whole chain. A rule
counting call sites would have priced this family at 51 and it is 5. **A macro
template multiplies a source site into the class files without multiplying it in
the source**, which is the same miscount the 2026-09-09 macro-deficit screen
found from the other direction, where `#_`-discarded forms and syntax-quoted
`defmacro` bodies made every deficit an upper bound.
