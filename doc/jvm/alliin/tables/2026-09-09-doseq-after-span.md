# `doseq`'s continuation wrapper takes the span the doseq consumed (2026-09-09)

`differing=62`, `class=2718`. The target was section 6 of
`doc/tables/2026-09-09-lines-tier-68.md`, "One source form rendered twice" --
`core$generate_proxy` (22 wrong rows) and `core$generate_proxy$gen_method__1`
(4), read there as the `core_proxy.clj` sibling of the `genclass.clj` `doseq`
duplication. **It is not a duplication and the `alike` guard never refuses**:
all four `doseq` forms of `generate-proxy` invert. The 22 rows are two
placements, and the cause is a span handed to the wrong node.

## The two decisions

`javap -p -v` of `cloiure/core$generate_proxy`, reference against the round, is
22 rows and two distinct values:

| pcs | reference | round |
| --- | ---: | ---: |
| 1887, 1887, 1905, 1919, 1934, 2197, 2224, 2243, 2280, 2283, 2288, 2321, 2336 | 251 | 249 |
| 2637, 2637, 2655, 2701, 2728, 2747, 2784, 2787, 2792 | 254 | 253 |

`core_proxy.clj:251` is `(doseq [[dest bridges] (sort-by …) meth (sort-by …)]
(gen-bridge meth dest))` and `:254` the `doseq` over `mm`. Both are emitted one
or two lines above where the source writes them, and everything below them
(`(gen-bridge …)` at 253, `(gen-method …)` at 255, the `ifaces-meths` `doseq` at
267) already lands right.

## The mechanism, printed at the deciding line

A `getenv`-gated print of every `places` key, every `hits()` entry and every
`emit` fire/skip over a `--thread-count=1` decompile:

```
KEYX line=205 at=12032 key=(do (doseq [[dest bridges] (sort-by (comp reflect_Method_keyfn first) …
KEYX line=251 at=12107 key=(doseq [meth (sort-by reflect_Method_keyfn bridges)] (gen_bridge meth dest))
KEYX line=253 at=12185 key=(do (doseq [meth (sort-by reflect_Method_keyfn mm)] (gen_method meth …
KEYX line=267 at=12665 key=(doseq [meth (sort-by reflect_Method_keyfn ifaces_meths)] (gen_method meth …
EMITX skip line=205 cur=249 at=12032 txt=(do (doseq [[dest bridges] (sort-by (comp reflect_
```

**Two of the four `doseq` forms have no `places` key of their own** -- the outer
one over `mb` and the one over `mm` -- and the `(do …)` that wraps each carries
205, the enclosing `let`'s own line, so the cut is skipped with the cursor
already past it. The other two do have a key and land correctly.

A print in `rekey` names which two and why:

```
RKX start=0     end=0     folded=false src=-                                        now=(doseq [[dest bridges] (sort-by …
RKX start=0     end=0     folded=false src=-                                        now=(doseq [meth (sort-by reflect_Method_keyfn mm)] …
RKX start=17014 end=17577 folded=true  src=(loop [seq_3 (seq (sort-by … bridges)) …  now=(doseq [meth (sort-by … bridges)] …
RKX start=18964 end=19930 folded=true  src=(loop [seq_6 (seq (sort-by … ifaces_meths)) … now=(doseq [meth (sort-by … ifaces_meths)] …
```

**`start=0 end=0` is the whole of it.** `CloiureSugar.doseq` ends with

```java
List<Form> seq = new ArrayList<>();
seq.add(made("do"));
seq.add(out);
seq.add(after);
return built('(', seq);
```

when the loop has a continuation -- the `(do <loop> <continuation>)` shape
`ec50ff17` introduced so a stranded outer `recur` is held outside the inner
`(loop [`. `rewrite`'s `folded(f, g)` then carries `f`'s span onto the **`do`
wrapper**, and the `doseq` that actually replaced the loop keeps `src == null`.
`rekey` reaches its span branch only for a form with a span, so the `doseq`
records nothing; the `do` reaches the `folded` branch, `earliest` descends into
the consumed loop's surviving sub-forms, and `(sort-by (comp
reflect_Method_keyfn first) mb)` -- which the reference itself records at 205,
its bytecode at pcs 1854-1873 sitting under the last row before the loop --
hands the wrapper 205.

This is the orphaning-rewrite family exactly: **the node that consumed the
original text is not the node that was given its span.**

## The rule

`seq.add(folded(f, out))` -- one call. The `doseq` gets the loop's span and is
marked folded, so `rekey` places it from `f.shut` (the loop's own `if` test,
which is where the class file records the form's line) and `earliest` stops
descending into the expansion the resugar consumed.

## Scoring, both joins

| join | count |
| --- | ---: |
| emitted sites where a `(do` is immediately followed by a `(doseq` | **21** in 6 files |
| files whose emitted text moves | **2** -- `core_proxy.clj`, `genclass.clj` |
| classes moved | 3 differing, **0 byte-identical** |

`core$generate_class$emit_forwarding_method__1` and `core$add_annotations` are
byte-identical and in `genclass.clj`; neither moves, because the lines that move
are the `doseq` heads of `generate-class` itself.

## What it is worth

| class | wrong rows before | after |
| --- | ---: | ---: |
| `core$generate_proxy` | 22 | **0** |
| `core$generate_class` (write-off) | 178 | **42** |
| `core$generate_proxy$gen_method__1` | 4 | 4 |
| `core$generate_interface` | 4 | 4 |
| `core$generate_class$emit_unsupported__1` | 2 | 2 |

**`differing=` does not move on this rule alone: 62 to 62, 0 gained, 0 lost.**
`core$generate_proxy`'s `LineNumberTable` becomes byte-identical and the class
still differs, in four `javap` lines that are two constant-pool indices, because
its `LocalVariableTable` swaps `seq_3` and `seq_4`.

## The gensym order is the discriminator, and it closes the class

The reference pool has `#406 = seq_4` and `#416 = seq_3`; the outer loop's
locals come first in the code, so the reference's **outer** loop is `seq_4` and
its inner is `seq_3`. Ours is the other way round, because we emit two nested
`doseq` forms where `core_proxy.clj:251` writes **one** `doseq` with two binding
groups: `doseq` reduces over `(reverse (partition 2 seq-exprs))`, so a
multi-group form mints the innermost group's gensyms first and a hand-written
nested pair mints the outer's first.

**So the class file records which was written**, which is the question every
macro inverse here has to answer. `stem(s)` reads the trailing counter off the
loop's own `seq_N` and the merge fires only when the outer's is **greater** than
the inner's.

Population, counted over the emitted tree and the shipped sources before the
rule was written: **one** site module-wide (`core_proxy.clj:251`; `repl.clj:125`
is a `:when` modifier, not a second group), 48 single-group `doseq` forms
untouched, and the one site is in an already-differing class. **1 to gain, 0 at
risk.**

## What the merge left, and it is not a line question

With both rules the emitted `core_proxy.clj:251-253` is the source's own text --
`(doseq [[dest bridges] (sort-by (comp reflect_Method_keyfn first) mb) meth
(sort-by reflect_Method_keyfn bridges)]` on 251 and `(gen_bridge meth dest))` on
253 -- the `LineNumberTable` is byte-identical, the `LocalVariableTable` is
byte-identical, and **`core$generate_proxy` still differs, in 66 `javap -v`
lines that are entirely constant-pool order**:

```
<   #451 = Utf8  vec__1 … #460 = Utf8 reflect_Method_keyfn ; #461 = Utf8 visitEnd
>   #451 = Utf8  visitEnd … #457 = Methodref ClassWriter.toByteArray ; #458 = Utf8 vec__1 …
```

Clojure interns a `let`'s local names when that `let`'s body **ends**, so the
reference has the `let [[mm considered] …]` locals before `visitEnd`, and we have
them after: **`(. cv (visitEnd))` and `[cname (. cv toByteArray)]` are inside our
`let` and outside the source's.** They are there because they are the last
`doseq`'s continuation, and `ec50ff17`'s `(do <loop> <continuation>)` holds a
continuation inside the enclosing form. That is the `peeled` extent family, not a
placement question, and it is what the class now waits on.

## `core$generate_proxy$gen_method__1` is one decision and a different mechanism

Its whole difference is 4 rows, `110 -> 108`, the `(dotimes [i (count ptypes)] …)`
at `core_proxy.clj:110` left at the end of 108. **`dotimes`'s `after` path is not
the cause**: `seq.add(folded(f, out))` there is `diff -rq`-identical over the
whole `cloiure.core` unit, 0 files, inert. The cause is upstream, in `places`:

```
KEYX line=77  at=1691 sec=[77, 110] key=(dotimes [i (count ptypes)] (.loadArg … gen i))
KEYX line=77  at=3806 sec=null      key=(dotimes [i (count ptypes)] (.loadArg … gen i) (cloiure.lang.Compiler$HostExpr/emitBoxReturn …
```

`gen-bridge` (`:67`) and `gen-method` (`:85`) are two nested fns of one `let` and
render into one text. The one-statement `dotimes` is `gen-bridge`'s at 77 and the
two-statement one is `gen-method`'s at **110**; the long key is recorded at **77**
and the short key's `seconds` carries **both** 77 and 110. So a line belonging to
one body reached the other body's key. It is one class and one decision, and it
is the text-keyed-map family of
`doc/tables/2026-09-09-text-keyed-maps.md` rather than anything in `doseq`.
