# The column tier: nine classes, and every one is the column (2026-09-08)

**Re-derived at master `f92cd525` + this branch's rule: `class=2718
differing=141`**, where master's own last green gate read 143 -- so the rule is
worth **2** at the merged state, `cloiure/java/io$fn__46` and one more that the
day's other merges had left open. The tier is otherwise unchanged: `main__init`
`sipush` 32/34 where it was 32/38, `repl__init` 10/24 where it was 10/29, the
other seven exactly as below. The table's own numbers are the ones taken at base
`de7450da` and `differing=154`.

Branch `col-sipush-fnreader`, base `de7450da`, measured in the worktree with a
whole-module decompile and `cljhalf.sh`: `class=2718 differing=154 caused=0`,
which is the banner's own number re-derived rather than taken.

The reader attaches `:line` **and `:column`** to a list, the compiler lifts the
map into the owning class, and the operand widens the moment either number
passes 127. Nine classes in the 154 carry that width difference. **Eight are
`__init` classes and the ninth is not** -- `cloiure/java/io$fn__46` carries four
`{:line :column}` sites of its own -- so the cause is not confined to constant
lifting.

The instrument is `javap -p -c -constants`, taking the instruction **five slots
after** each `ldc_w // String line` and `ldc_w // String column`: the array-index
push sits between the keyword and its value, so the value is at a fixed offset
and never adjacent. Read the result as an **ordered multiset** of
`(line, column, lineOp, columnOp)`; a dict keyed on the constant collapses
exactly the shared maps this table is about.

| class | ref sipush | our sipush | axis | entries | cause |
| --- | ---: | ---: | --- | ---: | --- |
| `cloiure/java/io$fn__46` | 4 | 4 | **column** | 2 of 4 | `defmulti`'s `:arglists '([input output opts])`, `301:17` -> `298:70`. **Closed.** |
| `cloiure/main__init` | 32 | 38 | **column** | 4 | quoted lists inside a quoted *vector* (`repl-requires`), 26/34/28/31 -> 160/228/262/301. **Closed.** |
| `cloiure/repl__init` | 10 | 29 | **column** | 19 | quoted lists inside a quoted *map* (`special-doc-map`), 16-37 -> 193-2310. 5 of 19 closed; the rest die to the monotone floor, below. |
| `cloiure/pprint/pretty_writer__init` | 25 | 35 | **column** | 15 | `pprint`'s own `deftype` struct macro written out as its `do` expansion; the three defs inherit the macro form's column 1, ours get 5/160/294 |
| `cloiure/core_deftype__init` | 35 | 37 | **column** | 2 | explicit `:arglists '(...)` in a `def`'s metadata map, 15 -> 3145 and 15 -> 3134 |
| `cloiure/gvec__init` | 5 | 6 | **column** | 1 | the same, 15 -> 361 |
| `cloiure/core/server__init` | 12 | 17 | **column** | 3 | `#(read %1 false %2)` inside `:arglists` emitted as `(fn* [p1__4# p2__1#] ...)`: the `fn*` list is *read* rather than reader-built, so it takes a `{:line :column}` of its own and the one shared map at `313:73` becomes three at `301:497/592/613` |
| `cloiure/tools/deps/interop__init` | 0 | 1 | **column** | 1 | one extra quoted list, column 455 |
| `cloiure/core__init` | 595 | 621 | **column** | -- | the `META` write-off, 517 maps; excluded by the brief and not touched |
| `cloiure/pprint/cl_format__init` | 99 | 100 | **line** | 1 | one extra map at `(1327, 1)`; the `DEFDIRECTIVES` write-off. Its opcode delta is zero, which is why it reads as a different family on every ranking instrument. |

`cloiure/genclass__init` is the tenth `__init` in the 154 and its `(line,
column)` multiset is **identical** to the reference's; it differs elsewhere and
is not part of this tier.

## What the emitted text has to be, and why a column is a line break

For every column row the requirement is the same: the recorded column is 15 to
73, our text has the form 160 to 3145 characters into a single line, and the
only way to put a character at column 26 is to start a new line and pad 25
spaces. **The emitter already pads** -- `CloiureWriter.emit` writes
`" ".repeat(cut[5] - 1)` after `out.to(cut[1])` -- so the column is reproduced
for free wherever a cut fires. What was missing was the *placement*.

`CloiureBody.marked` supplies it. Wherever the constant renderer meets
`.withMeta ^cloiure.lang.IObj (list ...) {:line N :column M}` it records a
placement and a column, keyed on **both** the dequoted text `(items)` and the
quoted `'(items)` at column - 1, because a nested list inside a quoted
collection loses its quote and a standalone one keeps it. Recording both is
safe rather than sloppy: `cuttable` refuses a cut whose preceding character is
`'`, so exactly one of the two keys survives at each site and the other is
dropped by the filter that already existed.

Radius over the whole module: **3 files** -- `cloiure/java/io.clj`,
`cloiure/main.clj`, `cloiure/repl.clj`. `154 -> 153`, one gained
(`cloiure/java/io$fn__46`), none lost; instruction mass over the same 154-class
list `1907 -> 1859`.

## The five that a column rule cannot reach, with the probe for each

- **`pretty_writer__init`** wants `(deftype buffer-blob :data ...)` resugared
  out of its `do` expansion. Its three defs inherit the macro form's own line
  *and* column 1, and no cut can put a sub-form of a `(do ...)` at column 1.
  Probe: the three ref entries are `(92,1) (92,1) (92,1)` against our
  `(92,5) (92,160) (92,294)`, and the same at 95, 97, 99 and 101.
- **`core_deftype__init`, `gvec__init`, `core/server__init`** want a cut inside
  a `def`'s **metadata map**, and the metadata is written outside the region
  cuts apply to: `CloiureWriter` computes cuts over `def.value` (`held`) alone,
  so a placement recorded for `:arglists '(...)` can never fire. Measured, not
  argued: the recording was added at `CloiureNs.render`'s `withMeta` branch,
  built, and a per-namespace decompile of the whole `cloiure.core` group came
  back `diff -rq`-identical on all eight files. It also failed `shape.sh`, which
  is a second reason it is not in the commit.
- **`core/server__init`** additionally wants `#(read %1 false %2)` back.
  `CloiureSugar.closure` requires the head atom to be `fn` and the arglists data
  carries `fn*`, so the resugar never sees it. This is the **only** site in the
  whole emitted tree where a reader gensym reaches the text:
  `grep -oh 'p[0-9]*__[0-9]*#'` over all 45 emitted `.clj` returns **4
  occurrences, all in `cloiure/core/server.clj`**, against 0 in the shipped
  sources.
- **`repl__init`'s remaining 14** die to the monotone floor rather than to a
  missing placement. `special-doc-map` is a hash map, so the reference's own
  constant order is 19, 43, 66, 33, 36, 46, 46, 53, 57, 58, 58, 59, 59, 21, 22,
  23, 71, 51, 63, 40, 27 -- not monotone in the source either -- and our text
  writes the entries in our order. A forward-only cursor can satisfy only an
  increasing subsequence of that; with the rule the def opens at line 20 instead
  of 73 and five of the nineteen land.

## The `:arglists` metadata: the cut region was the wrong half of the answer

`core_deftype__init`, `gvec__init` and `core/server__init` want a cut inside a
`def`'s metadata, and the first reading of that -- "a def's cuts are computed
over `def.value` alone" -- is true and is not the blocker. Extending the region
was built and measured: `CloiureWriter.Fn.metaCuts` computes cuts over the
metadata text with the same `Fn.cuts` the body uses, and the three sites where
`Fn.write` appends metadata (`^meta[0]`, the `held` arglists of `meta[1]`, and
the `attrs` of `meta[2]`) each became a `CloiureWriter.emit`. The `:arglists`
text is `meta[2]`, not `meta[0]`: `splitMeta(def, true, keep)` puts it in `held`
only when the arity order did not already encode it, and otherwise the whole
`{:added ... :arglists ...}` map is the attrs blob.

With the region extended the rule is still **inert, radius 0 files** over the
whole `cloiure.core` group, and the reason is a *lifecycle* one rather than a
region one. Instrumented at both ends of one decompile:

| probe | count |
| --- | ---: |
| `CloiureNs.render`'s `withMeta` arm recording a position (`POS`) | **91** |
| marks still live when `Fn.write` reads them (`marks=`) | **2** |
| metadata texts reaching `metaCuts` that contain `:arglists` | 15 |
| of those, place keys contained in the text | 3 to 10 each |
| of those, keys that were marked | **0** |

So the `:arglists` position is recorded in a phase whose `PLACED` and `COLUMN`
state is cleared before the writer runs -- `CloiureBody.clearColumns()` is the
first line of `writeClassHeader` and 89 of the 91 marks precede it -- and the
key is absent from `def.places` as well, which is captured at `bindRoot`. **The
metadata head now has a cut region and no placement to put in it.** Whoever
takes this next wants the recording carried on the `Def` (a marked-key/column
pair beside `places`), not another recording site and not a wider region. The
experiment was reverted; only the landed `CloiureBody.marked` rule is in the
commit.

## `repl__init`: 14 of 19 die to the monotone floor, and the arrangement that
would dissolve it

`Lines` is a forward-only cursor and `settled`'s floor is the cursor itself, so
a cut wanting a line above one already emitted is lost. `special-doc-map`'s 19
positions are, in the order our text writes them, lines 43, 66, 33, 36, 46, 46,
53, 57, 58, 58, 59, 59, 21, 22, 23, 71, 51, 63, 40, 27 -- **our text order is
the constant's hash order**, because the emitter renders the map from the lifted
constant, while the source's text order is ascending by line by construction.
The longest increasing subsequence of that sequence is short, which is exactly
the 5 that land.

The arrangement that dissolves it is therefore to **emit a quoted map's entries
in recorded-line order rather than in the constant's iteration order**. It costs
nothing in identity -- a map literal's value does not depend on the order its
entries are written -- and it should not move pool order either, since the
compiler lifts a map constant's sub-forms in the map's own iteration order and
not in the text's. **This was not measured.** It is a change to how every quoted
map is rendered, so it wants its own radius before it is believed, and the
gate queue did not leave room for one.

## `pretty_writer__init` is a resugar and belongs with `CloiureSugar`'s macro
matchers

`pprint` defines its own `deftype` macro and we write out its `do` expansion.
The three defs inherit the macro form's line **and its column 1**, and no cut
can put a sub-form of a `(do ...)` at column 1, so no placement rule reaches it.
It wants `(deftype buffer-blob :data :trailing-white-space :start-pos :end-pos)`
reconstructed from the expansion, which is a matcher and not a placement.
