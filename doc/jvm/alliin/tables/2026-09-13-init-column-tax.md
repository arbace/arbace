# The four `__init` classes and what their column difference is actually made of

Base `4f30108f`, worktree `/root/alliin-initcol`, branch `initcolumn`. Build,
module decompile and AOT made in this worktree.

## 0. The record was wrong: this is not one family and it is not
`preferred-line-length`

`doc/tables/2026-09-13-line-tier-at-31.md` put `core/server__init`,
`core_deftype__init`, `gvec__init` and `pprint/cl_format__init` together and
called the first two "`preferred-line-length` from the inside ... it cannot be
reached without breaking lines". Censused, they are **three different causes**
and only one of them is about line width at all.

The census is `initlc.py`: over every `*__init.class` of a build, every
`PersistentList.create`/`Tuple.create` immediately followed by `checkcast IObj`
and an `IObj.withMeta` of a `{:line N :column M}` map -- that is, every
collection the **reader** positioned that survives into a compiled constant.

| `__init` | reference pairs | ours |
| --- | --- | --- |
| `cloiure/core/server` | (313, 73) | (301, 613) (301, 592) (301, 497) |
| `cloiure/core_deftype` | (398, 15) (504, 15) | (327, 3145) (437, 3134) |
| `cloiure/gvec` | (530, 15) | (522, 361) |
| `cloiure/pprint/cl_format` | -- | -- |
| `cloiure/main` | (356,26) (357,34) (358,28) (359,31) | identical |
| `cloiure/reflect/java` | 5 pairs | identical |
| `cloiure/repl` | 20 pairs | identical |
| `cloiure/core` | 38 pairs | 47 pairs |

**Three of the seven classes that carry reader positions are byte-identical
today**, and they carry 29 pairs between them. So the emitter already places a
positioned collection at its recorded line *and column* -- `cuts()` carries the
column as `cut[5]` and `emit` pads with `" ".repeat(cut[5] - 1)`. What the
failing classes have in common is not the line width: it is that their
positioned list is in the **`defn` head**, which is written by
`CloiureWriter.Fn`'s `out.append(attrs)` and never passes through `cuts()`.

## 1. `gvec__init` -- one line break and three spaces

`gvec.clj:522-531`:

```
522 (defn vector-of
523   "Creates a new vector of a single primitive type t, where t is one
...
528   Optionally takes one or more elements to populate the vector."
529   {:added "1.2"
530    :arglists '([t] [t & elements])}
531   ([t]
```

`vector-of` has six arities and the written arglists has two, so
`CloiureWriter.order(want, heads)` cannot match and `splitMeta` keeps
`:arglists` as an attr-map entry. Our whole head is on 522 and the `(` of the
quoted list lands at column 361.

**What the 346 columns are made of**: the `(defn vector-of ` prefix (16), the
docstring rendered with `\n` escapes on one line (302 characters against six
source lines), `" "` and `{:added "1.2" ` (14), `:arglists '` (11). **None of it
has to go away.** The wanted column is **15** -- three spaces, `:arglists`, a
space and `'` -- which is the *start* of a line. A form wanted at a small column
needs a newline, not a shorter predecessor. The eight-line gap is the six
docstring lines plus `{:added "1.2"`, and `out.to()` crosses it for nothing.

## 2. `core_deftype__init` -- the same thing twice

`defrecord` at `core_deftype.clj:327` with a 69-line docstring and
`:arglists '([name [& fields] & opts+specs])}` at 398; `deftype` at 437 with the
same shape at 504. Both are written explicitly by the library because the
documentation arglist is not the real parameter vector, so `order` fails and
`splitMeta` keeps them. Wanted column **15** in both, ours 3145 and 3134 -- the
docstrings are 2800 and 2700 characters of `\n`-escaped text on one line. Again
the wanted column is the start of a line.

## 3. `pprint/cl_format__init` -- not a position at all; a quote that changes
the constant count

Every byte offset in `__init0` is identical to the reference's up to 530 and the
instructions never diverge; what differs is `const__N`. The reference assigns
`const__26` where we assign `const__24`, a shift of two that first appears
between `cl-format`'s `const__16` and the next field, and the whole 13382-line
`javap` delta is that shift plus the resulting `__init0`/`__init1` split moving
from pc 2745 to 2821.

`cl_format.clj:41` writes

```clojure
   :see-also [["http://...node200.html#SECTION002633000000000000000"
               "Common Lisp the Language"]
              ["http://...Body/22_c.htm"
               "Common Lisp HyperSpec"]]}
```

and we emit `:see-also '[[...] [...]]`. The value is the same either way -- a
vector of strings evaluates to itself -- but a **quoted** collection is one
`ConstantExpr` while an **unquoted** one is analysed element by element, so
`VectorExpr.parse` registers each of the two inner vectors as a constant of its
own. Two registrations, which is exactly the shift. `CloiureNs.metaValue`
quoted anything `CloiureBody.selfEvaluating` refused, and a collection is never
self-evaluating by that test.

It is the only site of its kind: over the whole emitted tree the metadata values
that come out quoted are `:arglists '(` 44, `:forms '[` 4, `:arglists '[` 3 and
`:see-also '[` 1, and every one of the first three holds symbols or lists and
must stay quoted. The library writes `:see-also` bare.

## 4. `core/server__init` -- three positioned lists where the reference has one

`server.clj:301-313`:

```
301 (defn remote-prepl
302   "Implements a prepl on in-reader and out-fn by forwarding to a
...
311   {:added "1.10"}
312   [^String host port ^Reader
313    in-reader out-fn & {:keys [valf readf] :or {valf read-string, readf #(read %1 false %2)}}]
```

The reference's only reader position is `(313, 73)`, on the **inner list**
`(read p1__4# false p2__1#)` of the `#()`. Column 73 is the `(` after
`   in-reader out-fn & {:keys [valf readf] :or {valf read-string, readf #`.

We carry three:

| ours | what it is | why the reference has none |
| --- | --- | --- |
| (301, 497) | the `'([...])` we write as an explicit `:arglists` | the library does not write one; `defn`'s `sigs` builds the list at expansion time and a built list has no reader meta |
| (301, 592) | the `(fn* [p1__4# p2__1#] ...)` we write out | the source writes `#(...)`, and `FnReader` builds `(fn* argv form)` itself, so that list has no reader meta either |
| (301, 613) | the inner `(read ...)` | this is the one the reference has, at the wrong place |

So the class needs **three** decisions and only the third is a placement: stop
keeping the arglists (the `order` comparison has to see through the `^String`
and `^Reader` tags that `merged` would put back), resugar the `fn*` in the
parameter-vector text to `#()`, and then place the inner list. Its column, 73,
is the only one of the four that is genuinely *inside* a line -- and even that
is synthesisable, by breaking immediately before the `#(` and padding 71 spaces,
since nothing constrains what precedes it. **It is the two extra positioned
lists that block it, not the width.**

## 5. The three rules built

**`CloiureBody.literalData`** -- a collection literal whose every leaf is
self-evaluating is itself self-evaluating, so `CloiureNs.metaValue` emits it
without the quote. One line changed at the call site, twenty-two added; the
recursion is the existing `brackets`/`dataForms` pair. Population: the one
`:see-also`.

**`CloiureWriter.attrs` and `CloiureNs.arglistsAt`** -- when `splitMeta` keeps
`:arglists` in the attr-map and the reference's arglists list carries a reader
`{:line :column}`, break the attr-map immediately before `:arglists` and pad to
the recorded column. `arglistsAt` reads the position off the `.withMeta` in the
`setMeta` map with the existing `CloiureNs.position(Exprent, String)`; `attrs`
does the line move with the same three calls the `:inline` placement already
uses (`out.nl(); out.to(line); out.append(pad)`), with the pad computed as
`column - 1 - (open - key)` so the `(` lands on the column and the text reads
`   :arglists '(...)` exactly as the library writes it.

Two guards, both needed:

- `at[0] < arityLine(arities.get(0))` -- the cursor is forward-only, so a
  placement at or past the first arity's line would take that arity's line away.
- no `:inline (fn ` in the attrs -- the `:inline` placement already owns the
  line move for that shape and the two must not both fire.

**`CloiureConstants.inlined` learns `RT.object_array`** -- found by the residue
`gvec__init` kept after the line move. With the arglists at (530, 15) the class
still differed, in **`const__N` alone**: every opcode of `__init0` identical
under `#N` normalisation, every string constant in the same order, and the field
list reading `const__11` in the reference against our `const__10` from the sixth
field on. A two-namespace probe settles it in ten seconds --

```clojure
(ns t.c) (def E (object-array 32))                      ; const__0 1 2 3 9 11 12 14
(ns t.d) (def E (cloiure.lang.RT/object_array 32))      ; const__0 1 2 3 9 10 11 13
```

-- one extra registration for the written form, because `Compiler.isInline`
resolves the head symbol with `lookupVar(op, false)` and `lookupVar` ends in
`registerVar`. It is the 2026-09-09 inline write-back rule with one entry
missing: `Numbers.*_array` was mapped, `RT.object_array` was not. Population
**3 sites, all in `gvec.clj` (20, 230, 388)**, against the library's 3 written
`(object-array …)`; the fourth emitted site is `core.clj:5463`, the body of
`defn object-array` itself, which the existing `sugared()` self-recursion guard
refuses.

## 6. What it measured

Base `4f30108f`, `test/cljhalf.sh` over a module decompile made in this
worktree: **`class=2718 differing=24`**, 99.12%. The banner said 27; it lagged
by three, which is the seventh round running.

| | differing | gained | lost |
| --- | ---: | --- | --- |
| base | 24 | | |
| hand patch, arglists move + `:see-also` | 22 | `core_deftype__init`, `cl_format__init` | none |
| hand patch, + `(object-array 32)` | **21** | and `gvec__init` | none |
| the three rules built | **21** | the same three | none |

The rules reproduce the hand patch class for class. Radius of the decompiler
change against the base decompile: **four files, 28 changed lines** --
`core.clj` (the `defmulti` and `ns` arglists, 4 lines), `core_deftype.clj` (4),
`gvec.clj` (the three `object-array` and the arglists, 10 lines counting both
sides) and `pprint/cl_format.clj` (the one `:see-also`).

## 7. `core/server__init` refused, with the arithmetic

It is the one of the four that does not close, and it is not the line width
either. Its three decisions, in the order they would have to land:

1. **Stop keeping the arglists.** `order(want, heads)` compares the shape of the
   written arglist against the shape of each arity's parameter vector and
   `remote-prepl`'s differ only by the `^String` and `^Reader` tags -- which
   `merged` puts back afterwards, so a tag-insensitive comparison is the fix.
   That is the "3 the real parameter vector" population of the 18 `keep`
   decisions and belongs to whoever owns that gate; it is not a `__init` column
   question.
2. **Resugar the `fn*` in the parameter-vector text to `#()`.** The library
   writes `#(read %1 false %2)` and `LispReader.FnReader` builds `(fn* argv
   form)` itself, so that list carries no reader meta; we write the `fn*` out and
   the reader positions it. `CloiureSugar` resugars `#()` in bodies, never in
   metadata text, and the auto-gensym names `p1__4#`/`p2__1#` would have to be
   minted by the reader at the same structural position.
3. **Then place the inner list at (313, 73).** This one is the cheapest of the
   three and is the same padding the rule above already does: break immediately
   before the `#(` and pad 71 spaces. Nothing constrains what precedes it.

So the class is blocked by two positioned lists the reference does not have,
not by 72 columns of text it cannot shed. **Left open with the population
behind it.**

## 8. What the round says about the write-off it inherited

Of the four classes the brief handed over as "`preferred-line-length` seen from
inside a constant", **three close and none of the three needed a line broken
inside a form**. Two wanted a newline the emitter already knows how to make --
the attr-map is the one part of a `defn` the writer appends verbatim instead of
cutting -- and one was not a position at all. The fourth is blocked by two
extra constants, not by width.

The general reading: **a reader position recorded in a constant is evidence the
decompiler already has in hand, and the question is only whether the text that
carries it goes through `cuts()`.** Three of the seven `__init` classes that
carry reader positions have always been byte-identical, and they carry 29 of the
pairs; the failing ones were exactly the `defn` head, which does not.

## 9. The gate

```
RESULT round 1 alliin.cloiure java half: class=812 differing=0  source=183 differing=0
RESULT round 1 alliin.cloiure clj half: class=2718 differing=21  source=45 differing=45
RESULT round 1: total=2155 differing_class=0 differing_java=0
class names  reference-only=16 round-only=0
reflection   reference=37 round=37
cljround     117 of 117, 100.00% inverted, 100.00% byte identical,
             byte baseline 41: 41 match, 0 newly differ
             instruction baseline 6: 6 match, 0 newly differ
cljsubst     45 of 45 namespaces stand in for their own original
behave       626 calls + 1518 var shapes, differ=0 ph=0 meta=0 val=0
sweeps       rt, rtg, cljaot, alliin-all: 0 files improved, 0 regressed
placeholders 0      aot 0 Caused by
mass         classes=24 total-delta=1202 -> classes=21 total-delta=1182
cdelta       2 classes, extra 1, missing 1, net +0, unchanged
== all clean
```

gained `cloiure/core_deftype__init`, `cloiure/gvec__init`,
`cloiure/pprint/cl_format__init`; lost none. The round's own differing list is
identical to the `cljhalf.sh` one class for class.
