# The unsolvable dossier

One entry per class the clj half cannot close, in the shape
`.tmp/DOSSIER-frame.md` asks for: the class, the exact difference,
whether a hand-written **preimage** exists, and the precise fact that blocks a
rule. "Write-off" is not an entry; the fact is.

Two classes were opened against the frame on 2026-09-13. **Both have
preimages** and the write-offs that stood over them were both taken against the
harder question. One became a rule the same day and is not in this file;
`doc/RULES.md`, "A `#()` whose reader id the unit cannot re-mint stays a `fn`".
The other is below.

## `cloiure/java/io$escaped_utf8_urlstring__GT_str`

### The difference: one byte

`cmp -l` against `build/modules/alliin.cloiure` reports **1** differing byte, at
offset 749. `javap -p -c -constants` is identical -- instructions, pool,
`LocalVariableTable`, `StackMapTable`, `SourceDebugExtension`. The byte is one
`LineNumberTable` row of `invokeStatic`:

| | pc 0 | pc 15 | pc 29 |
| --- | --- | --- | --- |
| reference | 43 | **44** | 45 |
| round | 43 | **45** | 45 |

pc 15 is `java/net/URLEncoder.encode`, pc 18 the direct-linked
`cloiure/string$replace.invokeStatic` on the same line, pc 29
`java/net/URLDecoder.decode`. The source is `io.clj:43-45`:

```clojure
(defn- escaped-utf8-urlstring->str [s]
  (-> (cloiure.string/replace s "+" (URLEncoder/encode "+" "UTF-8"))
      (URLDecoder/decode "UTF-8")))
```

and we emit the expansion on one line, opened at 45:

```
43|(defn ^{:private true} escaped-utf8-urlstring->str
44|  ([s]
45|(java.net.URLDecoder/decode ^java.lang.String (cloiure.string/replace s "+" (java.net.URLEncoder/encode "+" "UTF-8")) "UTF-8")))
```

### Why no layout can produce those rows

`ListReader` stamps a list with the line of its **opening paren**, before
reading its contents, so an enclosing form's line is always **less than or equal
to** the line of every form inside it. The reference wants the *enclosing*
`URLDecoder/decode` at 45 and the `URLEncoder/encode` it contains at 44. No
arrangement of newlines inside the form can do that, and `->` is the only
library form that can, because it rebuilds the call with
`(with-meta … (meta form))` and `(URLDecoder/decode "UTF-8")` is read on 45.
`->` leaves no trace in the class file, so its inverse is not decidable -- that
half of the old write-off is correct and stands.

### The preimage, verified

A preimage exists and it is **not** `->`. `MetaReader` *defaults* the line
rather than setting it -- `meta = RT.assoc(meta, LINE_KEY, RT.get(meta,
LINE_KEY, line))` -- so an explicit `:line` in the metadata map survives and
wins over the reader's own. Written into the emitted `io.clj`:

```
44|  ([s] ^{:line 45} (java.net.URLDecoder/decode ^java.lang.String (cloiure.string/replace s "+" (java.net.URLEncoder/encode "+" "UTF-8")) "UTF-8")
45|))
```

`./test/cljone.sh` over that tree gives `43:0 44:15 45:29` and the class is
**byte-identical**; `cmp` over the whole compiled library is
**3546 compared, 0 differing**. A two-namespace probe says the same thing away
from the library: `(-> (string/replace …) (URLDecoder/decode "UTF-8"))` and
`^{:line 6} (URLDecoder/decode (string/replace …) "UTF-8")` compile to class
files of **897 bytes that differ in nothing but the `SourceFile` name**.

### The trap the preimage found, worth more than the class

The first patch pulled the body up to 44 and left 45 blank. The class closed and
**ten** `cloiure/java/io$fn__N` classes newly differed, in three bytes each and
in nothing `javap -p -c -l -constants` prints. It is the
`SourceDebugExtension`: Clojure writes `*L <LINE_BEFORE>#1,<n>:<LINE_BEFORE>`
per class from the top-level form's own span, and `LINE_BEFORE` is where the
reader stood when that form began -- which is the line the **previous** top-level
form ended on. `*L 45#1,26:45` became `44#1,27:44` in every class of the
`extend-protocol` that follows. So **each top-level form's closing line is
recorded in the next form's classes**, and any line move that shortens a form is
paid for by its successor. Keeping the `))` on 45 is the whole of the fix.

### Why it is not a rule

1. **It is the class file's own `LineNumberTable` written back into the
   source.** Permitted generally, `^{:line N}` closes the entire `LINES` tier by
   construction and the line half of the round-trip stops measuring anything:
   the emitter would be copying the answer rather than reconstructing a layout
   that produces it.
2. **Bounded to the case where no layout exists** -- an enclosing call whose row
   is strictly greater than the row of a form nested inside it -- it is
   principled, and then the population is small and the wrong way round.
   Counting threading forms whose steps span more than one line over the whole
   library: `->` 11, `doto` 10, `cond->` 4, `->>` 2, **27** sites. Exactly
   **one** of them is in a class that differs today. So the rule is **1 to gain
   against 26 sites in byte-identical classes**, and every one of those 26 pays
   the column tax and the `SourceDebugExtension` span above.
3. The discriminator itself is free -- the wanted line is the row at pc 29 and
   the emitter already has it, `cuts()` lowers it to 44 by the nesting loop -- so
   what blocks this class is not evidence and not decidability. It is that the
   only text which produces the rows is the rows themselves.

**The precise fact:** `(f (g x))` with `f`'s row above `g`'s is unreachable by
any reader layout, because `ListReader` stamps the opening paren; the two source
shapes that compile to these bytes are `(-> (g x) (f …))`, whose macro leaves
nothing in the class file, and `^{:line N} (f (g x))`, which is the
`LineNumberTable` copied into the source. One byte, and both preimages are
outside what the emitter should be allowed to select.
# The unsolvable dossier, opened on the two standing write-offs (2026-09-13)

Base: master `44040370`, rebuilt in worktree `massive-two`. My own clj-half
reading of that build is `class=2718 differing=20 round-only=0
reference-only=16 caused=0` (`test/cljhalf.sh` over a module decompile), so the
banner's 23 is stale by three.

Both entries below were opened under `DOSSIER-frame.md`'s rule: ask for a
**preimage** -- any text that compiles to the reference bytes -- rather than for
the text the author wrote. **Neither class is unsolvable and neither entry stays
in this file as a write-off.** `cloiure/core$generate_class` reaches **byte
identity** under a hand-written preimage with **0 other classes moved**;
`cloiure/core__init` loses 71% of its opcode delta and 61 of its 98 wrong
constants to a hand-written preimage, also with 0 other classes moved, and the
residue is two named macro inverses and 37 more positions of the same kind.

Every measurement here is `test/cljone.sh` over one substituted `.clj` against
`build/modules/alliin.cloiure`, plus a whole-AOT `cmp` of every class the
substitution can reach (`ABSENT` rows are the 16 `core$evalNNN` classes
`definline` mints, which no class file records and which are absent in the base
too).

## 1. `cloiure/core$generate_class` -- closed by preimage, byte-identical

Written off for mass since 2026-09-07 at "875 opcodes", later "166 wrong rows
and 2568 javap lines". **Neither number survives measurement at this base.**

### The exact difference

`javap -p -c -constants` is **4126 lines on both sides**. With `#N` normalised
and every `aload/astore/iload/istore/lload/lstore` operand replaced by `N`, the
two instruction streams differ in **six lines -- one three-instruction move**:

```
> invokestatic  cloiure/core$seq__1.invokeStatic   (ours, at stream position 574)
> astore N
> aload N
< aload N                                          (reference, at position 591)
< invokestatic  cloiure/core$seq__1.invokeStatic
< astore N
```

Everything else is **slot numbering**: 807 of the 1292 load/store positions
carry a different slot, max slot 94 (reference) against 95 (ours); the first
divergence is at offset 2148, `genclass.clj:313`. Rows: 552 on both sides, **16
wrong, two distinct decisions** (`338 -> 336` and `385 -> 383`, each at four pcs
in each of the `doseq`'s two arms). `LocalVariableTable`: 227 entries against
our 225. Pool: no difference the normalisation does not remove.

### The preimage, and the ladder

Six edits to the emitted `cloiure/genclass.clj`, measured one at a time:

| # | edit | source | delta after |
| --- | --- | --- | --- |
| 0 | master's emission | | 604 |
| 1 | `(when-let [ifc (seq interfaces)] …)` put back **inside** `.visit`'s last argument instead of hoisted into a `let` above the call | `genclass.clj:270` | 604, and the instruction stream is now identical modulo slots |
| 2 | `(let [gen …] …)` closed at `(. gen (endMethod))` instead of running to the end of the method | `:289-310` | 362 |
| 3 | `(let [mm (non-private-methods super)] …)` closed at its own `(. gen (endMethod))` | `:414-457` | 190 |
| 4 | `_ (add-annotations gen constructor-annotations)` restored as a binding, **flat in the enclosing `let` vector** | `:322` | 0, rows still 16 wrong |
| 5 | the two `(dotimes [i (count pclasses)]` heads moved off the end of the previous line onto 338 and 385 | `:338`, `:385` | 0, rows 0 wrong, LVT order wrong |
| 6 | `no-main-label`/`end-label` flat in the `(when main (let […]))` vector, and that `let` extended over `(. gen (returnValue))` and `(. gen (endMethod))` | `:459-482` | **byte-identical** |

`cmp` against `build/modules/alliin.cloiure/cloiure/core$generate_class.class`
reports no difference, and a whole-AOT `cmp` of the substituted build reports
**0 differing classes** against the base's 1.

**At round scale it is 1 gained and 0 lost.** `test/cljhalf.sh` over the module
decompile with the two preimaged files swapped in reports `class=2718
differing=19 round-only=0 reference-only=16 caused=0` against the base's
`differing=20`, and the `comm` of the two differing lists is exactly
`cloiure/core$generate_class.class` in one direction and nothing in the other.
`core__init`'s own delta over the same two builds is 518 against **148**.

### What in the class file selects each edit

- **(1)** the instruction order itself: the `seq` call sits after the other five
  arguments are pushed, so it is evaluated in argument position.
- **(2) and (3)** the `LocalVariableTable` *length*. `gen` is slot 55, start
  1605, **length 535**; we render it with length 6893. `mm` is slot 55, start
  5108, **length 1527**; we render 3363. The class file states the extent.
- **(4)** the reference LVT carries a local literally named `_`, slot 87, start
  2374, length 1189 (and a second at 3884, slot 76), for which our emission has
  no entry at all. It has to be **flat**: `LetExpr.doEmit` visits locals at the
  body's end, so a nested `(let [_ …] (let [no-init-label …] …))` writes the two
  groups to the LVT inner-first and the entry order alone then differs -- that
  was measured, as the last two rows of the ladder.
- **(5)** the `LineNumberTable` rows.
- **(6)** LVT lengths 293/283 against our 274/264, and the same entry order.

### The precise fact that blocks a rule today

For (2) and (3) the machinery already exists and refuses for a stated reason.
`CloiureBody.peeled` reads exactly the LVT end the preimage needs, and walks the
body as a right-nested `(do A B)` chain looking for a tail that lies outside the
scope. Instrumented at its loop (`ALLIIN_PEEL`, a per-namespace decompile that
is `cmp`-identical to the module decompile on this file), the `gen` binding gets
**one** step and then stops:

```
PEELX step name=gen end=2140 out=false free=true recur=false short=false
      rest=(loop [chunk_7 (seq var_fields) chunk_6 nil i_7 0 i_6 0] (if …
```

The second statement of the `let` body is a `doseq`, which renders as a `(loop
…)` whose **exit continuation carries the rest of the body**, so the `(do A B)`
chain ends at the first `doseq` and the tail that lies outside the LVT scope is
never offered as a candidate. `readsFree` is correctly `true` for that `rest`,
because the loop does read `gen`. **The blocker is not the guard; it is that the
statement sequence after a `doseq` is not in the chain `peeled` walks.**

`mm` produces no `PEELX` line at all, so `peeled` is not reached for it.

## 2. `cloiure/core__init` -- the `META` write-off is 98 constants and two macro inverses

Written off as "517 reader `{:line :column}` maps" with a net delta of
`+17522/-125`. **At this base it is 9 extra maps and 98 wrong constants**; the
`defn` shape of 2026-09-06 took the rest.

### The exact difference

`test/cljone.sh`: `delta 518 plus 393 minus 125`. Constant use counts:

| | reference | ours |
| --- | --- | --- |
| `"line"` | 623 | 632 |
| `"column"` | 623 | 632 |
| `"file"` | 585 | 585 |
| `"arglists"` | 562 | 562 |
| `IObj.withMeta` | 212 | 221 |

Extracting every `{:line L :column C}` the class builds, as an ordered pair, and
taking the two-way multiset difference: **623 pairs against 632, of which 98 are
reference-only and 107 ours-only.** By column:

| column | reference | ours |
| --- | --- | --- |
| 1 (a top-level form's own opening paren) | 585 | 577 |
| 15 (the source's ` ^{:arglists '(`) | 30 | 0 |
| other | 8 | 55 |

So the delta is entirely **where our text puts a form and a quoted list**, plus
**nine literal lists we emit that the reference builds at run time**.

Two facts make the positions recoverable. A `def`'s Var metadata `:line`/
`:column` is the reader position of its **opening paren** -- `list` at
`core.clj:16` is recorded `(16,1)` where we emit `(20,1)`, because we write the
whole form on the line it closes. And the reader map on the quoted `:arglists`
list is the position of **that list's own paren** -- `(17,15)` against our
`(20,19)`. Both numbers are in the `__init` bytecode we already parse.

### The preimage, and the ladder

| # | edit to the emitted `cloiure/core.clj` | delta | ref-only / our-only pairs |
| --- | --- | --- | --- |
| 0 | master's emission | 518 | 98 / 107 |
| 1 | 25 bootstrap `(def …)` headers laid out so `(def` opens at the recorded line and `'(` lands at the recorded column (`(def ^{<pairs>` on the def's line, `<pad>:arglists '(…)}` on the arglists' line, the value left where it was) | 376 | 48 / 57 |
| 2 | 3 plain `(def ^{:macro true …} let/loop/fn …)` opened at their recorded lines, and the 8 `definline` forms written `(do` / newline / `(defn …` so the inner `(defn` starts at column 1 | 372 | 37 / 46 |
| 3 | the 8 `aset-*` defs written as the source's `(def-aset ^{…} aset-int setInt int)` macro calls | **148** | 37 / 38 |

After (2) the column-1 count matches exactly, 585 against 585. Throughout, the
whole-AOT `cmp` reports the **same 21 rows** as the base (5 real classes, 16
`ABSENT` eval classes): **0 gained, 0 lost, at every step.**

### The 37 that remain, attributed

Read off the shipped `core.clj` at each reference line. **Every one is the same
two kinds**, and nothing else hides in the residue.

**22 are a form's own opening line** (`[L,1]`): `core.clj:222`/`:225` (a
`^{:private true :dynamic true}` def and the `def` after it), `:1713` `(def
map)`, `:1727` `(def global-hierarchy)`, `:2686`/`:2705` (`not-every?` and
`not-any?`), `:2714` `(defmacro dotimes`, `:2783` `(declare cat select-keys)`,
`:3670`, `:3703`, `:4421` `(declare reduce-kv)`, `:5595` `(declare
process-annotation)`, `:5667`, `:5795` `(declare flatten)`, `:5866` `(declare
gen-class)`, `:6014` `(def ^:declared ^:redef load)`, `:6409`/`:6414`/`:6419`/
`:6424` (four `(def ^:dynamic` five lines apart, which we pack onto 6403, 6405,
6406 and 6407), `:6722`, `:8029`, `:8035`, `:8064`.

**15 are a quoted list's own position**: five `:arglists` we did not patch
(`:1752` `defmulti`, `:2690` `not-every?`, `:2709` `not-any?`, `:5898` `ns`,
`:7935` `eduction`), two nested lists *inside* `defn`'s and `defmacro`'s own
arglists (`[291,45]`, `[451,46]`), and eight inside a `:forms` vector --
`[4629,47]` `'[(let [bindings*] exprs*)]`, `[4665,13/42/52]` `'[(fn name?
[params* ] exprs*) (fn name? ([params* ] exprs*)+)]`, `[4723,47]`, `[6686,27]`.

**`declare` has a class-file trace of its own.** `(declare cat select-keys)` at
`core.clj:2783` gives **both** vars the pair `(2783,1)`; the reference carries
`(2783,1)` **twice** and we carry it once, because two top-level `(def ...)`
forms cannot both start at column 1 of one line. Two vars of one namespace whose
recorded `:line` and `:column` are identical is therefore the discriminator for
a `declare`, and there is no other way to produce those constants. The four
single-name `declare`s (`:4421`, `:5595`, `:5795`, `:5866`) carry no such
multiplicity and are plain placement.

### What blocks the rest

- **37 positions**, all of the same two kinds as (1) and (2) and all recorded --
  **22** a form's own opening line and **15** a quoted list's, attributed one by
  one in the table above. One of the 22 wants `declare` and one wants the
  `defmacro` shape for `dotimes`; the other twenty are pure placement.
- **The facts are read and thrown away in one place.** `CloiureNs.render`'s
  `withMeta` branch calls `tagMeta`, and `tagMeta` returns `null` whenever the
  map holds nothing but `POSITION` keys, so `render` returns the bare inner form
  and the `{:line :column}` is discarded. There is no second site.
- **Nine reader maps have no source-text preimage as a literal.** Clojure's
  `ListReader` attaches `{:line :column}` to **every** list it reads from a
  `LineNumberingPushbackReader`, and `MetaReader` overwrites rather than clears
  it (see `doc/DEAD-ENDS.md`, "`'^{:line L :column C} (...)` cannot mint a
  reader list's constant"). A metadata-free list *constant* can therefore only
  come from a form whose list is built during macroexpansion. Eight of the nine
  are the `aset-*` family, whose `:arglists` the `def-aset` macro builds inside
  a syntax quote; the ninth is `dotimes`, which we emit as
  `(def ^{:arglists '([bindings & body])} dotimes (fn* …))` where the source
  writes a `defmacro` and lets `defmacro` build the list. **So `core__init`
  cannot close on layout alone: it needs the `def-aset` inverse (or the
  `defmacro` shape for `dotimes`) as well.** The `def-aset` inverse has a
  class-file trace -- the eight defs share an `:arglists` constant naming
  `array`/`idx`/`val`, symbols that appear in none of their own parameter
  vectors, which are `array__1__auto__`/`idx__1__auto__`/`val__1__auto__`.

## What this changes

Neither class is "mass". `core$generate_class` is **four `let`-extent or
`let`-flattening decisions, one argument hoist and two line placements**, all
six selected by the `LocalVariableTable` and the `LineNumberTable`.
`core__init` is **one question asked 98 times** -- put the form and its quoted
list at the line and column the class file records -- plus three macro inverses
(`def-aset` for eight reader maps, the `defmacro` shape for `dotimes`'s ninth,
and `declare` for the one var that has to share another's `(line, column)`),
each with its own trace in the class file. A write-off says a class cannot be closed; these two say
only that nobody had asked the easier question of them.

## `cloiure/main$ex_triage` -- CLOSED 2026-09-13, the `cond->` inverse was necessary and sufficient

### The difference

`cljone.sh` reads `delta 0 plus 0 minus 0`; the whole `javap -p -c -constants
-l` diff against `build/modules/alliin.cloiure` is **66 lines**, 19
`LineNumberTable` rows and one `LocalVariableTable` block. No instruction, no
pool index.

`cond->` expands to `(let [g expr g (if t1 (-> g s1) g) …] (if tn …))`.
`macroexpand1` copies the **outer form's** meta onto the expansion, so every
generated `if` carries the `cond->` form's own line, while a test the source
wrote keeps the line `ListReader` stamped on it. In the `:execution` clause at
`main.clj:260-265` that gives

| pc | ref | our | what |
| ---: | ---: | ---: | --- |
| 1637, 1676 | 260 | 260 | `(cond-> {:cloiure.error/class type}` and two clauses |
| 1715 | **260** | 263 | `aload 15`, the `or` expansion's `let*` init reading `fn` |
| 1719, 1744, 1792 | 263 | 263 | `(or fn (and source method))`, the one test the reader kept |
| 1840, 1879 | **260** | 263 | `file (assoc :cloiure.error/source file)`, the next clause |

### Why no layout of the expansion can produce those rows

`ListReader` stamps every list with the line of its opening paren, so a form
written after text on line 263 has a line of at least 263. The reference wants
260 at pc 1840, which is emitted from a clause written **after** the one at 263.
Writing the expansion out -- which is what we do -- the best available is two of
those three rows: keeping the whole chain on 260 is three wrong (1719, 1744,
1792), cutting only the `(or …)` to 263 is two (1840, 1879). **The class needs
zero, so no cut rule, no placement rule and no `lineAt` reading reaches it.**

### The preimage exists and it is `cond->` itself

Only a macro can give a form a line lower than its text position, because only
`macroexpand1` re-stamps an expansion with the outer form's meta. The source's
own `(cond-> …)` is therefore a preimage, and the same argument makes it the
**only** one: the three interleaved rows are 260 / 263 / 260 and the 263 belongs
to a form the macro passes through unchanged.

### The blocking fact

The inverse was built on 2026-09-09 and gated at **0 gained, 0 lost with this
class's wrong rows going 38 to 74**: it merges five textually distinct
`(assoc G__2 …)` … `(assoc G__8 …)` keys into one text occurring five times
against two recorded lines, so `hits()` places none of them. That is a
**placement-model** fact rather than a decidability one, and the frame changes
what it implies: under a correct `cond->` emission the clauses need **no
placement of their own**, because the macro gives them the form's line. What
has to change is not the inverse but the machinery that tries to place its
clauses. The macro is decidable -- `core.clj:7782` binds `(gensym)`, so the
expansion mints a `G__N` the class file records in its `LocalVariableTable`
(`G__1` through `G__9` here) -- and `doc/DEAD-ENDS.md` keeps the twenty lines.

The remaining sixteen rows are two other families and both are subordinate to
the same inverse: `(#{"NO_SOURCE_FILE" "NO_SOURCE_PATH"} source)` wants its own
line in five places (8 rows at 242, 2 at 235) and `(and source method)` in two
(252), all of which the `cond->` emission gives for free; and `case` renders the
`(:read-eval-result :print-eval-result)` body **twice**, so the second copy's
`(let [[source method file line] …]` head comes out at 249 where the reference
wants 248. The `LocalVariableTable` block is `CloiureSugar.mark`'s `isLet`
demanding a one-pair binding vector on both sides of a nested `let`, which the
four-pair destructure of `:read-source` fails.

### Closed

All nineteen rows and the `LocalVariableTable` block are one fact and they went
together: the reference mints **nine** gensyms in that top-level form and we
minted eight, because the written-out `:read-source` expansion put a literal
`G__6` in the text where the source calls `gensym`. Three new functions in
`CloiureSugar` -- `condChains` (the matcher re-run after `merged`, with
`threadLow` giving the rebuilt form the lowest line of the `if`s it consumes),
`caseArms` (merge consecutive `case` arms whose sugared bodies are equal text),
`condSplit` (split a flattened `let` whose tail is a gensym chain) -- take
`class=2718 differing=14 -> 13`, 1 gained and 0 lost, radius one emitted file.
**The reading above under-stated one thing**: the sixteen rows attributed to the
other two families are not free under the inverse, they are free under the
**arm merge the inverse enables**, and the inverse alone makes the class worse
(400 javap lines against 66) by exactly the mechanism `doc/DEAD-ENDS.md`
recorded in 2026-09-09.

## `cloiure/main$repl$fn__2` -- CLOSED 2026-09-13, the pairwise fact is a parent-and-sibling fact

### The difference: three rows, all the same row

`#(identity true)` at `main.clj:418` records `line 416: 0` in **every** method of
its class -- `<init>`, `invoke()` and `getRequiredArity` -- and nothing else.
We emit `(fn [] (identity true))` at emitted line 417 and record 417 three
times. `javap -p -c -constants` is otherwise identical.

### Why

`FnReader` returns a bare `(fn* [] body)` with **no metadata**, so `FnExpr`
takes `lineDeref()`, the line of the innermost enclosing seq form -- here
`(if (instance? LineNumberingPushbackReader *in*) …)` at 416. An explicit
`(fn …)` is a list `ListReader` stamps, and carries its own.

### The preimage

Trivially available: emit `#(identity true)` and it records 416 wherever in the
form it is written, because the enclosing `if` is at 416. The class is
reachable.

### The blocking fact

For a closure with **no `%` parameters** there is no reader id to separate the
two spellings -- `#()` and `(fn [])` consume the same zero gensyms -- and the
line evidence is only *sometimes* a discriminator: a `(fn [])` written on the
enclosing form's own line records the same row a `#()` would. Here it does
decide, but only **pairwise**: the sibling `#(.atLineStart *in*)` records
`416: 0` and `417: 9`, so our text must cut to 417 for its body, and a
`(fn [])` opened after that cut can never record 416 again. Two sibling
closures of one form recording the same `pc 0` row, where the earlier one's body
row exceeds it, is a class-file fact -- and it is a fact about a *pair*, which
nothing in the emitter is shaped to consume. The blanket alternative is priced:
the library writes **188** `#(` against **18** `(fn [])` and the emitted tree
**172** against **69**, so changing the spelling of every zero-argument closure
is **51 sites** to gain this one class.

### Closed

The pair is reachable after all, because it is not a pair but a **parent and an
earlier sibling**, both of which `CloiureSugar` has in hand: the closure's
placement equals its parent's, and an earlier sibling's subtree already carries
a strictly greater placement, so the cursor has been driven past the line this
closure records. `bareClosures` converts on those three facts and fires at
**one site in the library**; 148 `#(` in the emitted tree become 149.
`class=2718 differing=14 -> 13`, 1 gained and 0 lost. **The blanket alternative
was built and is worse than priced**: it is not 51 sites of risk, it is
*invalid*, the reader refusing nested `#()` and the AOT dying at
`cloiure/core/reducers.clj:250:73` with 15 classes newly differing before it.
`doc/RULES.md`, "A zero-parameter closure the cursor cannot reach".
## 3. `cloiure/core/VecSeq` -- a preimage exists and the class needs two rules

Opened against the frame on 2026-09-13 at base `33aee7f3`, where the class
carries **three** wrong `LineNumberTable` rows and identical instructions, pool,
`LocalVariableTable` and `StackMapTable`.

| wanted | round | source |
| ---: | ---: | --- |
| `125:4` | `126:4` | `gvec.clj:125`, `(let [s (.chunkedNext this)]` |
| `104:20` | `103:20` | `gvec.clj:104`, `(or (instance? …Sequential o) (instance? java.util.List o))` |
| `99:46` | `98:46` | `gvec.clj:99`, `(recur (inc i) (next s))` |

### The preimage

Two newlines moved in the emitted `gvec.clj` -- the `recur` head brought down
from the end of 98 to 99 and the `or` head from 103 to 104 -- leaves the file
**token-identical** under `tr -d ' \n\r\t'` with its line count preserved, and
AOT'd on a `vecseq-rows` tree the class comes back **byte-identical**:
`class=2718 differing=15`, 99.45%. So the class is reachable and nothing about
it is ambiguous.

### What blocks it

Two different facts, and each is necessary:

- **`125:4`** is `hits()` dropping the emitter's `EXACT` record because the key
  `(.chunkedNext ^cloiure.lang.IChunkedSeq this)` is rendered twice in the
  `deftype`'s text. Fixed by `doc/tables/2026-09-13-paired-placement-exactness.md`,
  which is measured 0 gained / 0 lost on its own.
- **`104:20` and `99:46`** are the form's head left at the end of the previous
  line: a cut fires for a *sub-form* at the wanted line while the form itself has
  no placement there. That is the head hoist,
  `doc/tables/2026-09-09-lines-tail-19.md`'s largest and widest-risk group.

The same two head moves applied to a **master** tree leave `differing=16` and
`VecSeq` still wrong at `126:4`. So the head hoist alone is worth **0** here and
the pair is worth **1**: this class is the worked example of a defect that
cannot be scored by either of its halves alone.

### Closed 2026-09-13, and the second half was misnamed

The class is byte-identical at `8cdaa4ea` + the lowering guard of
`doc/tables/2026-09-13-lowering-fireability.md`. **`104:20` and `99:46` were not
the head hoist.** Both forms have a placement and a cut at their own opening
paren carrying the wanted line; the nesting lowering loop lowers those cuts to
56 and 102 -- lines the sub-forms are not written on -- and a lowered cut cannot
fire. The general head hoist, built, is 847 decisions in 29 files and moves
neither site. Refusing a lowering below the running maximum of the preceding
cuts' lines closes the class, **1 gained, 0 lost**, `differing` 14 -> 13.
## Addendum, 2026-09-13 evening: two of `generate_class`'s six edits are rules

Base `8cdaa4ea`, own module decompile: `class=2718 differing=15`. The preimage
still holds here -- `PREIMAGE-genclass.clj` gives `delta 0` and `cmp` reports
byte-identical -- and `core$generate_class`'s base delta is **604**,
`core__init`'s **510**.

**Landed.** Edit 2 (`(let [gen …])` closed at `(. gen (endMethod))`) and edit 4
(`_ (add-annotations …)` flat) are `CloiureBody.deepPeel` and the `_` case of
`poppedBind`; `doc/RULES.md` has them. `604 -> 200`, `differing=15 -> 14`, one
class gained and none lost.

**Edit 3, `mm`, is refused and the refusal is now located.** `peeled` *is*
reached -- `BRX name=mm cls=cloiure/core$generate_class rooted=false slot=mm
lvt=5108/6635`, `above=0`, `doto=false`, `led=false`, `inside=false`,
`reached outlen=13309`, so the dossier's "no `PEELX` line at all" was wrong. The
tail it wants is registered: `contAt` carries `(do (if main …) (loop [seq_7 (seq
exposes) …]))` at char 6110 of the body, length 7186, offsets `{6633, 6635}`,
occurring **once**, `free=false recur=false short=false`, and `mm`'s scope ends
at **6635**. What blocks it is the **surgery**, not the evidence: that tail is
the else arm of an `(if …)` rather than the `B` of a `(do A B)`, so the only
available removal is to write `nil` in its place, and that form of the surgery
measures `differing=20` against 14 -- **6 lost, 0 gained, and `mm` itself does
not move**. The six are `core$fn__58`, `core$parse_opts_PLUS_specs`,
`core$generate_proxy` and three of its nested classes.

**Edit 1 is refused upstream of where the reading said.** The `UNSUNK`
`return null` for `"if"` is not the guard that fires: relaxing it for the case
where the first free spot lies inside the `if`'s test is **inert**, and a trace
of every `sunk` call for `temp__2__auto__` module-wide ends `start=0
earlier=2147483647`, so the descent never happens at all. One of
`count(out, name) == 0`, `firstOffset(as) < 0` or an empty `freeSpots` refuses
first; which, is not yet measured.

**Edits 5 and 6 are untouched.** Edit 6 was read again and is **one** decision
rather than two: the reference LVT gives `m`(6661,347), `gen`(6705,303),
`no_main_label`(6715,293) and `end_label`(6725,283) all ending at **7008**, so
they are one binding group, and `CloiureSugar.merged` would fold the two `let`s
if the inner one ran to 7008. It does not -- our text is `(let [m … gen …] (do
(let [no_main_label … end_label …] BODY) (do (.returnValue gen) (.endMethod
gen))))` -- and `peeled` is not what split it: the tail `(do (.returnValue gen)
(.endMethod gen))` is registered at **6989**, inside `end_label`'s scope, so
`outside` reads false and `nilGap(6989, 7008)` reads false too (the instruction
at 6989 is `aload 56`, not `aconst_null`). Whatever puts the two statements
after the inner `let` has not been named.

**`core__init` re-censused at this base.** Extracting every `{:line :column}`
pair the class builds and taking the two-way multiset difference: **623 pairs
against 632, 96 reference-only and 105 ours-only**, from 98/107. By column the
reference-only are **60 at column 1** (a form's own opening paren), **28 at
column 15** (a hand-written `:arglists`) and 8 elsewhere; the ours-only are 52
at column 1, 19 at column 19 and 34 scattered. The eight at
`core.clj:5481,5486,…,5516`, five lines apart, are the `definline` block
(`booleans`, `bytes`, `chars`, `shorts`, `floats`, `ints`, `doubles`, `longs`),
not `def-aset`. Nothing of the ladder was built this round.

### Second addendum: `generate_class` after edit 6

The monotone-offset fix to `peeled` lands edit 6 whole (`doc/RULES.md`). What is
left of `cloiure/core$generate_class`, measured against
`build/modules/alliin.cloiure`:

| | reference | ours |
| --- | --- | --- |
| `javap -p -c -constants -l` lines | 4911 | 4911 |
| `LocalVariableTable` rows | 227 | 227, **one wrong** |
| `mm` | 5108 / **1527** | 5108 / 3363 |
| `gen`, `_` x2, `no_main_label`, `end_label` | | all exact |
| `LineNumberTable` rows | 552 | 552, **14 wrong** |
| `cljone.sh` delta | 0 | **200** |

The 14 rows are two decisions: five at `genclass.clj:268`/`:269` -- the pcs the
`when-let` in `.visit`'s argument moves, which is edit 1 -- and nine reading
**294** where the reference writes **295**, the `(. gen push impl-pkg-name)` of
`(doseq [v var-fields] …)`. The one LVT row is `mm`, and its being written last
shifts 41 row positions, which is the whole of the order difference.

So the class is three facts from byte identity: edit 1's argument sink, `mm`'s
extent, and one line. The two `dotimes` heads the original ladder listed as edit
5 are no longer wrong -- the `_` binding fixed the ctor `let`'s layout and took
them with it.

## Addendum, 2026-09-14: the comparison-spelling family bisected with the one-file AOT

Base for everything below is `3910dd0d` measured in this worktree:
`cljhalf.sh` `class=2718 differing=11 round-only=0 reference-only=16`.

### `cloiure/pprint$translate_param` -- preimage exists, no discriminator

**The difference is two bytes of field numbering and nothing else.**
`javap -p -c -constants` with `#N` and `const__N` normalised is **identical**;
the reference's first lifted constant is `const__7` and ours is `const__8`, and
every later field shifts by one. The `LineNumberTable` matches exactly.

**The preimage is the source's own spelling.** `cl_format.clj:1638` writes
`(= (.length p) 0)` and we emit `(zero? (.length ^java.lang.String p))`.
Hand-patched into the emitted `.clj` and AOT-ed: `differing 11 -> 10`,
**1 gained, 0 lost**.

**The blocking fact is a registration count.** A one-file scratch AOT settles
what each spelling costs, in five seconds:

```clojure
(defn a [^long x] (if (= x 0) :k1 :k2))    ; first field const__2
(defn b [^long x] (if (zero? x) :k1 :k2))  ; first field const__1
(defn c [^long x] (if (== x 0) :k1 :k2))   ; first field const__2
(defn d [^long x] (if (> x 0) :k1 :k2))    ; const__2
(defn e [^long x] (if (pos? x) :k1 :k2))   ; const__1
```

`cloiure/lang/Intrinsics` maps `Numbers.isZero(long)` and `Util.equiv(long,long)`
onto the same op pair, so the **instructions are identical**; the two-operand
form registers one constant more, the boxed `0`. That constant is never
*used* -- it compiles to `lconst_0` -- so it gets no `const__N` field and no
value in `<clinit>`. What the class file records is only that seven
registrations happened before the `#{\v \V}` set rather than eight. Recovering
that would mean modelling `Compiler.registerConstant` over the macroexpanded
form, including which vars direct linking registers without emitting. **The
used constants of this class are in monotone pc order, so there is no
ordering evidence either.** No rule.

### `cloiure/core$with_open` -- preimage exists, and the const half *does* have evidence

Two facts, both needed; the preimage is both together, measured at
`differing 10 -> 9`, **1 gained, 0 lost**.

1. `core.clj:3852` writes `(= (count bindings) 0)` where we emit
   `(zero? (count bindings))`. **Unlike `translate_param`, this one is
   recorded**: the reference's `const__9` is `Long 0` and `const__13` is
   `Symbol do`, and `const__9`'s first *use* is at pc 303 while `const__13`'s is
   at pc 276 -- an index/use inversion. The `0` was registered early, by the
   first clause's test, and used later by `(bindings 0)`. Ours registers `do` at
   12 and `Long 0` at 14, in use order, with no inversion. **A used constant
   whose index precedes its first use implies an earlier unused occurrence of
   that same value**, and here the only place it can sit is the `cond`'s first
   test. That is a real discriminator and it was not built this round.
2. With (1) applied the class is **two bytes**: `line 3857: 518` and
   `3857: 524` against our 3853. The source writes
   `(. ~(bindings 0) ~'close)` entirely on 3857; our text ends line 3853 with
   `... (finally (. ~(bindings 0) ~` and opens 3857 with `'close`. So the cut
   that fired is the one for `'close`, and the row belongs to the
   `(bindings 0)` **invoke**, which stays on 3853. Moving the cut back over the
   `~` does not help -- it would put `~'close` on 3857 and leave the invoke
   where it is. What is needed is a placement for the *second* occurrence of
   `(bindings 0)` at 3857; the key occurs twice in the body (the
   `(symbol? (bindings 0))` test is the other) and `hits()` did not place it.

   **Traced 2026-09-14, and `hits()` does place it.** A print at `cuts()`'s
   `raw` update, filtered to positions 300-340 of `with-open`'s body, gives
   four keys and three of them are right:

   ```
   RAWX at=300 line=3857 exact=false key=[(finally (. ~(bindings 0) ~'close))]
   RAWX at=309 line=3857 exact=false key=[(. ~(bindings 0) ~'close)]
   RAWX at=312 line=3853 exact=true  key=[~(bindings 0)]
   RAWX at=327 line=3857 exact=false key=['close]
   ```

   and the cut list `emit` actually receives has **no cut at 300 or 309 at
   all**, only `pos=312 line=3853 hard=1` and `pos=327 line=3857`. So the
   blocking fact is the **third** row: the key `~(bindings 0)` -- the unquote
   *with* its tilde, which occurs once, at 312 -- is placed at **3853**, the
   line the enclosing syntax-quote template opens on, and marked `EXACT`. Its
   two enclosing keys carry the right line and lose to it. `record()` writes
   the bare key `(bindings 0)` correctly, twice (`RECX line=3853 had=null`
   then `RECX line=3857 had=3853`), so `SECOND` holds `{3853, 3857}` and the
   spot pairing is available; it is the tilde-prefixed variant, placed
   separately at the template's own line, that decides the position. Fixing
   `with_open` is therefore that placement plus the `Long 0` inversion above --
   two rules for one class.

### `cloiure/core$condp$emit__1` -- preimage exists, no discriminator

Identical instructions, `const__13` onwards shifted by one; the rows match.
The preimage is `(= 0 n)` where we emit `(== 0 n)`, three times, at
`core.clj:6518-6520`. `=` and `==` cost the **same** registration in isolation
(probe `a` and `c` above); the shift exists only because `core.clj:6515`'s
`(= :>> (second args))` already registered `=`, so the source's three later `=`
dedup and our three `==` do not. **The blocking fact is that the dedup is
invisible**: it is a count, not an order, and the class carries no used
constant for either var under direct linking.

**A blanket `(== …)` -> `(= …)` flip was measured and refused.** Every `(== `
in the emitted tree rewritten by `sed` plus the two `zero?` sites patched:
`differing 11 -> 11`, **2 gained** (`condp$emit__1`, `translate_param`),
**2 lost** (`pprint$convert_ratio` at `cl_format.clj:658/662` and
`pprint$format_ordinal_english` at `:427-429`, the two places the library
really writes `==`). The library writes `==` eleven times and we emit it 45;
the aggregate is not a licence.

### `cloiure/reflect/AsmReflector$fn__6` is NOT const ordering -- correction

Recorded elsewhere as a `const__N` declaration-order class. It is not: the
**pcs differ** (reference rows at 64/79/105/112/139/158/171, ours at
33/48/74/81/108/127/140) and the reference carries a thirteen-instruction block
we do not. `reflect/java.clj:248` writes
`(swap! result update :members (fnil conj #{}) (let [...] (if constructor? ...)))`
-- the `let` is the **last argument** of the `swap!` -- and we hoist it out,
wrapping the `swap!` inside it. It belongs to the `let`-inside-an-argument
family (`CloiureBody.sunk`'s third arm), not to the pool.

### `cloiure/pprint$exponential_float` -- CLOSED 2026-09-14

Three bytes and six rows: the reference records **748** at pcs 751, 769 and 783
and we record 749. The preimage is the `cond` opened on its own line with the
first clause on 749, and the rule is `CloiureBody.choiceRow` -- see
`doc/RULES.md`, "A choice form takes the row at its own first instruction". Its
documented blocker ("a `(do (loop …) navigator)` shape **and** a line at
`cl_format.clj:748`", five compile cycles and six probe decompiles without
finding the hook) is superseded: at this base only the line is left, and the
hook was `ownLine`.

### `cloiure/core$fn__82` -- CLOSED 2026-09-14

One reader position: `(7263, 3)` against our `(7262, 47)`. Rule
`CloiureBody.defMark`. The class is the *inside* view of the same fact
`core__init` needs 96 times.

### The reader-position family is three classes, not one

`core__init`, `core$fn__82` and `core/server__init` are all "put the form and
its quoted list where the class file records them". `core$fn__82` closed on the
`def` half. `core/server__init` is **one** reference-only pair, `(313, 73)` --
`cl_format`-style: `server.clj:313` col 73 is the `(read %1 false %2)` list
inside `#(read %1 false %2)` in the `:or` map of `remote-prepl`'s parameter
vector -- against **three** of ours at `(301, 497)`, `(301, 592)` and
`(301, 613)`. Ours are three lists because we write the `:arglists` with the
`#()` **expanded** to `(fn* [p1__4# p2__1#] (read p1__4# false p2__1#))` on the
`defn`'s own line. Closing it needs the `#()` kept in the arglists *and* the
whole parameter vector laid out over lines 312-313 at the source's columns.

## Addendum, 2026-09-14: the three constant-registration classes, with the registration record found

Base `2da8d255`, own module decompile in worktree `constreg-three`:
`test/cljhalf.sh` reads `class=2718 differing=9 round-only=0 reference-only=16
caused=0`. The nine are `core__init`, `core$generate_class`, `core/Vec`,
`core/server__init`, `reflect/AsmReflector$fn__6`,
`java/io$escaped_utf8_urlstring__GT_str` and the three below.

**All three have preimages and all three were verified together in one run.**
Patched into the base decompile -- `(= (count bindings) 0)` plus the `with-open`
line move, `(= 0 n)` x3 in `condp`'s `emit`, `(= (.length ^String p) 0)` in
`translate-param` -- `cljhalf.sh` reads `class=2718 differing=6`, **3 gained, 0
lost**, `comm` naming exactly `core$condp$emit__1`, `core$with_open` and
`pprint$translate_param` in one direction and nothing in the other. So the
family is reachable in principle and the whole of what is missing is a
discriminator.

### The record the earlier entry said did not exist

`doc/tables/2026-09-13-*` closed this family with "that constant is never *used*
-- it compiles to `lconst_0` -- so it gets no `const__N` field and no value in
`<clinit>`. ... No rule." **The second sentence is right and the conclusion is
wrong.** `Compiler.ObjExpr` names a constant field `const__<i>` where `i` is the
constant's **index in the `constants` vector**, and `emitConstants` writes a
field only for `usedConstants`:

```
5697:  if (this.usedConstants.contains(Integer.valueOf(i)))
5698:      cv.visitField(25, this.constantName(i), ...)
6153:  String constantName(int id) { return "const__" + id; }
```

So an unused registration is recorded as a **gap in the `const__N` sequence**,
and the class file states the registration count exactly. Measured on the three:

| class | reference fields | ours |
| --- | --- | --- |
| `pprint$translate_param` | `7 8 9 10 12` | `8 9 10 11 13` |
| `core$condp$emit__1` | `2 4 5 13 14 15 16 17 18 20 21` | `2 4 5 14 15 …` |
| `core$with_open` | `3 **9** 13 15 17 18 19 20 21 22 23` | `3 **12** **14** 15 17 …` |

A one-file scratch AOT confirms the mechanism in five seconds -- `(defn a [^long
x] (if (= x 0) :k1 :k2))` gives `const__2 const__3`, `(zero? x)` gives `const__1
const__2`, `(== x 0)` gives `const__2 const__3` -- the two-operand form
registers the boxed literal and the one-argument predicate does not.

**So the difference is recorded. What blocks a rule is that reading it requires
modelling `Compiler.registerConstant` over the macroexpanded form**, and the
three classes differ in how much modelling:

### `cloiure/pprint$translate_param` -- no anchor at all

The reference's first used constant is `const__7` (`#{\v \V}`) and ours is
`const__8`; every later field shifts by one and the `LineNumberTable` and the
instructions are identical. The class has **no used numeric constant** -- the
`0`, `1` and `2` of `cl_format.clj:1638-1642` are all intrinsified -- so the
only record of the extra registration is the index 7 itself, and there is **no
used constant below it to anchor a differential count**. The emitter would have
to predict the absolute number of registrations its own text makes before
`#{\v \V}`, which is `registerConstant` reimplemented. Nothing weaker reaches it.

### `cloiure/core$condp$emit__1` -- an anchor, and a window with the whole body in it

`const__5` (`Long 2`) is used before the three comparisons and `const__13`
(`Symbol throw`) after them, so the reference registers **7** constants between
them and we register **8**. The one extra is the boxed `0` our `(== 0 n)` mints
and the source's `(= 0 n)` does not, because `core.clj:6515`'s
`(= :>> (second args))` already registered `=` while `==` is new. The window is
available; **counting it is not**, because the other seven registrations are
vars, keywords and symbols of the whole `let`/`cond` body and each has to be
counted the same way.

### `cloiure/core$with_open` -- the one with an index/use inversion, and the test is unsound

Here the extra registration is itself a *used* constant: `const__9` is `Long 0`,
first used at pc 303 (`(bindings 0)`), while `const__13` (`Symbol do`) is first
used at **276**. A used constant whose field index precedes the index of a
constant used earlier was registered earlier than its own use, and the only
place it can sit is the first `cond` test. Ours registers in use order --
`do` 12, `Long 0` 14 -- with no inversion.

**Scored, the inversion is not a discriminator.** Over all 2734 AOT classes,
82 carry some index/use inversion and **36** carry one whose earlier-indexed
member is a numeric literal; 33 of the 36 are byte-identical today. Tightened to
the local window the rule would actually use -- there is an intrinsic
zero-comparison at pcs `[s,e)`, the boxed `0`'s index lies strictly between the
index of the last constant used before `s` and the index of the constant with
the earliest use at or after `e`, and its own first use is at or after `e` -- it
fires in exactly **4 classes and 5 sites**:

| class | window | verdict |
| --- | --- | --- |
| `core$with_open` | 260-267 | the target, `before=3 after=13 z=9` |
| `pprint$convert_ratio` | 15-22 | `before=-1`, no anchor |
| `pprint$rtrim` | 44-53 | `before=-1`, no anchor |
| `pprint$float_parts_base` | 40-45, 45-52 | `before=2 after=10 z=8` -- **wrong** |

Requiring a real anchor (`before >= 0`) leaves **two** classes, and the second
is a loss: `cl_format.clj:546-547` writes `(neg? exploc)` and `(neg? dotloc)`,
one-argument, and its `Long 0` at index 8 is the `0` of `(subs s 0 dotloc)` on
line 549, registered in form order *after* the tests. The five indices between
`const__2` and `const__8` are the `neg?` and `subs` var registrations. **The
window cannot tell an unused boxed literal in the gap from unused var
registrations in the gap**, which is the modelling blocker in its smallest form.
Precision 1 of 2, and the byte-identical class it would break carries two sites.

### The spelling counts, for the record

Over the emitted tree against the shipped library, comments and namespaced
template occurrences aside: `(zero? ` 34 against 34, `(pos? ` 64 against 62,
`(neg? ` 40 against 37, `(= ` 206 against 254, `(== ` 45 against 11. The `zero?`
aggregate matches exactly and the **surplus is two real call sites** --
`core.clj:3852` and `cl_format.clj:1638` -- which are exactly the two differing
classes. So the population is 2 to gain and 0 at risk *if* a discriminator
existed; it is the discriminator that is missing, not the population.
(`core_deftype.clj`'s two library `(zero? ` are inside syntax quotes and come
back as `cloiure.core/zero?`, which is why a bare grep reads `lib=2 emit=0`.)

## `cloiure/core$with_open`, the line half: one wrong placement masking four

The const half above is only half of `with_open`. The other half is two rows,
`line 3857: 518` and `3857: 524` against our 3853, and it is now traced end to
end at the cut level.

**Three layouts close it**, all verified with `test/cljone.sh` against
`build/modules/alliin.cloiure`: breaking before `(. ~(bindings 0) ~'close)`,
before `~(bindings 0)`, or before `(finally (. …))`. Each gives a class whose
`javap -p -c -l -constants` differs from the reference in **nothing but the
const numbering** -- zero `line` rows. The base breaks before `'close` instead,
which leaves the `(bindings 0)` invoke on 3853.

**Why all three work, and it is a fact about syntax quotes worth stating
generally.** `SyntaxQuoteReader` builds the `(seq (concat (list …) …))`
structure with `RT.list`, which carries no reader metadata, so **only the
unquotes inside a template have `LineNumberTable` rows of their own**. The
reference proves it: the template occupies pcs 306-618 and its whole row set is
`3853: 306` then `3857: 518`, where 518 is the `checkcast IFn` of
`(bindings 0)`; `(list '.)` at pc 499 and `(list ''close)` at 548 carry 3853
even though the source writes them on 3857. So the template's layout is free and
only the unquotes must land on their own lines.

**The cut-level cause.** A print at `cuts()`'s `raw` update over a per-namespace
decompile gives, for `with-open`'s body:

```
RAWW at=200 line=3857 ex=false key=[`(cloiure.core/let ~(subvec bindings 0 2) …)]
RAWW at=219 line=3853 ex=false key=[~(subvec bindings 0 2)]
RAWW at=242 line=3857 ex=false key=[(try …)]
RAWW at=247 line=3853 ex=false key=[(cloiure.core/with-open ~(subvec bindings 2) ~@body)]
RAWW at=271 line=3853 ex=false key=[~(subvec bindings 2)]
RAWW at=300 line=3857 ex=false key=[(finally (. ~(bindings 0) ~'close))]
RAWW at=309 line=3857 ex=false key=[(. ~(bindings 0) ~'close)]
RAWW at=312 line=3853 ex=true  key=[~(bindings 0)]
RAWW at=327 line=3857 ex=false key=['close]
```

Five of those are wrong. `~(bindings 0)` at 312 should be 3857: the bare key
`(bindings 0)` occurs twice in the body, `record()` keeps the minimum in
`places` and both in `SECOND`, and `rekey` gives the marked variant
`places.get(was)` -- the *other* occurrence's line -- together with its `EXACT`
flag. And 200, 242, 300 and 309 should not be 3857 at all: they are template
structure, whose recorded line is the row the last unquote left behind.

**The base emission is right by accident.** The firm cut at 312 with line 3853
is what raises the `live`/floor pass's floor to 3853, and that is what
**deletes** the four 3857 cuts at 200, 242, 300 and 309. One wrong placement
masks four others, and fixing the one exposes the four.

**Both halves were built and the pair is refused at 0 gained, 2 lost.**
`CloiureSugar.ranked` gives a re-keyed form the line of *its own* occurrence, by
ordinal, when the bare key's occurrence count in `f.src` equals the size of its
`seconds()` set; `CloiureWriter.quoteOpen` lowers a cut whose text begins with
`` ` `` to the lowest line among the cuts inside its reach, which is its
earliest unquote. Together they produce the third correct layout. Measured over
a module decompile: `class=2718 differing=9 -> 11`, **0 gained** (with_open still
carries the const half) and **2 lost** -- `core$fn$psig__1$fn__1` and `$fn__2`,
where `quoteOpen` fires at `core.clj:4700` and leaves a bare `` ` `` at the end
of the line with `((cloiure.core/let …` beginning the next. The emitted radius
is four files: `core.clj` (7 syntax quotes moved -- `io!`, `with-open`, `psig`,
`condp`'s `emit`, `cond->`, `cond->>`), `core_deftype.clj`, `core_proxy.clj` and
`pprint/pprint_base.clj`. Reverted; `doc/DEAD-ENDS.md` has it.

**So `with_open` needs two rules and has one and a half.** The line half is
built, correct at its own site and two classes too wide; the const half has a
recorded discriminator that is unsound at the only scale anything has been able
to test it.
## `cloiure/core__init` re-measured at master `2da8d255` (2026-09-14): 510 -> 356 by rule, and the residue is four families

The 2026-09-13 entry above priced this class by hand at `518 -> 148`. Half of
that ladder is now a rule -- `doc/RULES.md`, "A bootstrap `def` opens at its Var
metadata's line and column" -- and this entry replaces the "what blocks the
rest" section with a partition that has a probe behind every row.

### Where it stands

| | base | after the rule |
| --- | ---: | ---: |
| `cloiure/core__init` opcode delta (`mass.py`) | 510 | **356** |
| whole clj half (`mass.py`, 9 classes) | 772 | **618** |
| reader `{:line :column}` pairs, reference-only | 96 | **40** |
| the same, ours-only | 105 | **49** |
| `differing=` | 9 | 9, same list |

Counts do not move and cannot: `"line"` and `"column"` are used 623 times by the
reference and 632 by us, `IObj.withMeta` 212 against 221, in both builds. The
nine are the literal lists below; everything else is *where* a form sits.

### The 40 reference-only positions, partitioned

Every position was read off the shipped `core.clj` at its own line, and the
refusal of each was taken from a print at `bootCuts`'s entry.

| n | family | positions | why the rule does not reach it |
| ---: | --- | --- | --- |
| **17** | a `def` with `owns.get(i) <= 0` | `222`, `1713`, `1727`, `3670`, `4421`, `5595`, `5795`, `5866`, `6014`, `6409`, `6414`, `6419`, `6424`, `6722`, `8029`, `8035`, `8064`, all at column 1 | refused, at **16 classes lost**; `doc/DEAD-ENDS.md`, "A valueless `def` cannot be moved to its metadata line". `6722` is the one that is not: its metadata line equals the floor, so nothing can be gained there. |
| **8** | `definline` | `5481`, `5486`, `5491`, `5496`, `5501`, `5506`, `5511`, `5516`, column 1 against our column **5** | we emit the expansion `(do (defn …) (alter-meta! … assoc :inline …))`, so the `defn`'s own reader position is column 5 inside the `(do `. `macroexpand1` stamps the expansion with the **outer** form's meta, so the reference's `(definline` at column 1 is what the `defn` inherits. No layout reaches it -- putting `(defn` at column 1 of that line means dropping the `(do `, and the `(do` is the form the class file's two sub-forms come from. **A `definline` inverse is the preimage**, and it is decidable: the shape is exactly `(do (defn N …) (alter-meta! #'N assoc :inline (fn N …)))` with the same `N`, which nothing else in the library writes. |
| **7** | a macro `def` carrying the `(. (var N) (setMacro))` tail | `284`+`290`+`291` (`defn`), `445`+`450`+`451` (`defn-`), `2714` (`dotimes`) | `tails.get(i) >= 0`, excluded by the rule's own guard: those three forms are placed by `writeBootstrap`'s tail branch, which splits the text at `formStart(unit, following)` and would have to be merged with `bootWrite`'s cut list. Not attempted. |
| **6** | a quoted list nested inside another quoted list | `(291,45)`, `(451,46)`, `(4629,47)`, `(4665,13/42/52)`, `(4723,47)`, `(6686,27)` | `arglistsAt` reads the **outer** list's position only. `(let [bindings*] exprs*)` inside `defn`'s `:forms` vector is a list of its own and carries its own `{:line :column}`; a rule would have to walk the `withMeta` tree and cut inside the rendered `'[…]`. |
| **1** | `declare` | `(2783,1)` twice in the reference, once in ours | two top-level `(def …)` forms cannot both open at column 1 of one line. `(declare cat select-keys)` gives both vars the pair, and the multiplicity is the trace. |
| **1** | `eduction`'s `:arglists` | `(7935,15)` | the `defn` path's `attrs()` placement, not `writeBootstrap`'s. |

### The nine reader maps with no literal preimage, confirmed

Eight are the `aset-*` family: we emit `'([array idx val] [array idx idx2 val] …)`
literally at `(3953,125)`, `(3958,127)`, `(3963,133)`, `(3968,129)`,
`(3973,131)`, `(3978,129)`, `(3983,127)`, `(3988,127)`, and the reference builds
those lists inside `def-aset`'s syntax quote, so they carry no reader metadata at
all. The ninth is `dotimes` at `(2712,19)`, whose `:arglists` the source lets
`defmacro` build. Those nine are the whole of the `623 -> 632` and `212 -> 221`
gaps, and no layout removes them.

### The precise fact

`cloiure/core__init` needs **three macro inverses and one placement family it
cannot have**: `definline` (8 positions), `def-aset` (8 literal lists),
`declare` (1 duplicate position) and the `dotimes` `defmacro` shape (1 position
and 1 list), plus 17 positions of valueless `def`s that cannot be moved without
taking the next form's `SourceDebugExtension` with them. It is not a mass class
and it is not a write-off; it is one placement question answered 56 times, of
which 32 are now answered, and four named macro shapes.
## Addendum, 2026-09-14: `generate_class`'s edit 1 and both of `core/Vec`'s emission causes are rules

Base `2da8d255`, worktree `genvec-two`, own module decompile:
`class=2718 differing=9 round-only=0 reference-only=16`. Three rules landed,
each **0 gained and 0 lost** with a radius of one emitted file;
`doc/RULES.md` has them.

### `generate_class` edit 1: the blocking fact was `peeled`, not `sunk`

The dossier recorded that "a trace of every `sunk` call for `temp__2__auto__`
module-wide ends `start=0 earlier=2147483647`, so the descent never happens at
all. One of `count(out, name) == 0`, `firstOffset(as) < 0` or an empty
`freeSpots` refuses first; which, is not yet measured." **None of them does.**
Instrumented, every `sunk` call for `temp__2__auto__1` in
`cloiure/core$generate_class` carries `out=(if temp__2__auto__1 (let [ifc
temp__2__auto__1] (into-array (map iname ifc))) nil)` -- the `if` alone, from
`ifHead`'s own render of the head block, which `nested` then discards. `sunk` is
**never** called with the `.visit` call as its continuation.

The text is built four branches earlier. A tripwire on every one of the 24 sites
in `CloiureBody` that concatenates a `"(let ["` string named
`oneExprentAt`'s `peeled` split in one run: `peeled` cuts the continuation at the
binding's `LocalVariableTable` end and returns `(do (let [name init] split[0])
split[1])`, with `split[0]` the whole `.visit` call. `sunk` sits after it and is
unreachable for this site.

`CloiureBody.argSunk` sinks the binding into the argument that reads it, from
that branch. The class file selects it twice -- `opensEmpty` false and
`stackBefore(1110) == 6` against six value-producing parts ahead of the argument
-- and a third gate, the `(if NAME ...)` shape, is **necessary**: without it the
rule sinks an `and__1__auto__` into `.setLineNumber`'s argument at `main.clj:150`
and `cloiure/main$renumbering_read` breaks, measured at `differing=10`.
`repin` is load bearing: without it two of the five rows at `genclass.clj:268`
land on 265.

**What is left of `cloiure/core$generate_class`**, normalised `javap -p -c
-constants -l` **1009 lines to 948** then **562** after the two `gvec` rules
changed nothing in it -- 948 was measured before the pool renumbering settled:

| | reference | ours |
| --- | --- | --- |
| `LocalVariableTable` rows | 227 | 227, **one wrong** |
| `mm` | 5108 / **1527** | 5108 / 3363 |
| wrong `LineNumberTable` rows | | **10**, one decision |

The 10 rows are `1 @294 + 9 @295` against our `10 @294`: `genclass.clj:294`
opens `(doseq [v var-fields]` and `:295` is `(. gen push impl-pkg-name)`, and our
emitted text leaves the `doseq` head at the end of the previous line, so both sit
one line early. The 544 non-row differences are **all** slot renumbering behind
`mm`'s extent. So the class is two facts from byte identity, and edit 1 is no
longer one of them.

### `core/Vec` is a `LineNumberTable` class now

Both emission causes are rules, `CloiureBody.dotoPeel`/`unCleared` and
`CloiureBody.doSunk`. The normalised `javap -p -c -constants -l` delta goes
**314 lines -> 230 -> 50**, and **all 50 are `LineNumberTable` rows**: under that
normalisation the class has no instruction, pool or `LocalVariableTable`
difference left. `cdelta.py` goes `1 classes, extra 1, missing 0` to **`0
classes, extra 0, missing 0`** -- the binding-scope clearing-store front, whose
whole content for nine rounds was this one invented store, is empty.

Hand-edited the same two ways the delta is **54**, so the rules are two points
better than the hand proof, because `repin` carries the host's placement.

**The 50 rows are one family, the `cond` clause's own line.** Every one:

| reference | ours | form |
| --- | --- | --- |
| `172` x4, `173`, `174` | `172` x6 | `equals`' `cond`, `gvec.clj:172-181` |
| `176`, `177` x3, `178` | `176` x4, `178` x2 | |
| `181` | -- | |
| `193` x2, `194`, `195`, `200` | `195` x5 | `hashCode` |
| `240` x3, `241` | `240` x4 | `equiv`'s `cond`, `:240-248` |
| `243`, `244` x3, `245` | `243` x4, `245` x2 | |
| `248` | -- | |
| `314` x2, `315` | `314` x3 | |
| `325` x2, `326` | `325` x3 | |
| `352` x6, `353` x2 | `353` x8 | |

which is the doubled-pc/`cond`-clause front CLAUDE.md prices at 26 differing
classes carrying 67 doubled pcs against 396 matching classes carrying 447. The
const-ordering causes (d), (e) and (f) of the 2026-09-13 census are invisible
under `const__N` normalisation and are still there; they are the family priced at
1822 byte-identical classes at risk for 11.

## Addendum, 2026-09-14: `cloiure/core__init` at 348, and the `definline` inverse priced and refused

Base master `1be1c6f6`, worktree `coreinit-inverses`. `cloiure/core__init`'s
`test/cljone.sh` delta is **510 -> 356** (the landed `varPosition`/`bootCuts`
rule) **-> 348** here, and its reader-position gap is **50/68 -> 37/55**
reference-only/ours-only over every `Integer.valueOf` constant the class builds.
Three rules; `doc/RULES.md` has them. The two the dossier named as needing macro
inverses -- `definline` and the `defn`/`defmacro` tails -- are **layout**, and
the inverse is priced below and is worth less than the layout.

### The `definline` inverse works, and costs 8 classes

A hand-written preimage was built: each of the eight
`(do (defn N …) (alter-meta! #'N assoc :inline (fn N …)))` blocks of
`cloiure/core.clj:5481-5519` rewritten as the source's
`(definline N <pre-args> <args> <expr>)`, on the same line and closing on the
same line. It closes all eight reference-only positions (ref-only 50 -> 42,
ours-only 68 -> 60) and it mints the eight `core$evalNNN` classes plus their
`$fn__1` -- the **16 reference-only classes** the round has carried since the
`__init` census, which `definline` creates by calling `eval` while the macro
expands.

**Their names do not line up.** The reference is `core$eval529` through
`core$eval536`; the preimage gives `core$eval533` through `core$eval540`. So
`529-532` stay reference-only, `537-540` become round-only, and `533-536` are
present on both sides with different contents: `test/cljhalf.sh` would read
`differing` **+8**. The layout rule gets the same eight positions with none of
that.

### Where the four ids go, measured

`RT.nextID()` has exactly two callers, `Compiler.nextIn`'s unbound fallback and
`Compiler.eval`'s `"eval" + RT.nextID()` wrapper, and the wrapper is taken only
for a form that is not an `IType`, is a collection, and whose head is not a
symbol starting with `def`. The AOT harness **source-loads** `cloiure/core.clj`
at RT init -- `RT.load` prefers the `__init` class only when it is newer than the
`.clj`, and the emitted tree is always newer -- so by the time the compile pass
reaches `:5481` the counter holds the number of non-`def`-headed forms in the
**whole** file.

Probed by inserting `(def prbNN (cloiure.lang.Compiler/eval (quote (fn* [] "PRBNN"))))`
before each of the first 36 top-level forms of the shipped source and of the
emitted file and reading the ids off the `PRB` strings in
`core$evalNNN$fn__1.class`: `PRB00` is **565** for the source and **570** for
ours and every one of the 36 gaps is 1, so the difference is entirely ahead of
the first form and is a whole-file property, not a local one.

The four are:

| ours-only form | why it burns an id |
| --- | --- |
| `(var defn)` at `:337` | appended to every `setMacro`; **closed** by the `macroVarReads` rule |
| `(var defmacro)` at `:491` | the same |
| `(cloiure.lang.Var/intern *ns* 'long)` at `:2711` | forward-declaration stub, head not `def` |
| `(cloiure.lang.Var/intern *ns* 'assert)` at `:4652` | the same |

**The stubs cannot be made `def`-headed.** `(def long)` is `def`-headed and
burns no id, and `Compiler.DefExpr.parse` always assembles `{:line :column :file}`
from the current reader position, so a valueless `def` emits a `Var.setMeta` the
reference does not have at that point. That is the same fact the valueless-`def`
placement dead end rests on, seen from the other side.

So the inverse is blocked not by decidability -- the shape
`(do (defn N …) (alter-meta! #'N assoc :inline (fn N …)))` with the same `N` is
unique in the library -- but by a **global counter whose value depends on the
whole file's form shapes**, two of which are the emitter's own forward
declarations. It should be re-priced only if the stub is ever replaced.

### The residue: 28 positions, five families

| n | family | positions | fact |
| ---: | --- | --- | --- |
| **17** | valueless `def` | `222`, `1713`, `1727`, `3670`, `4421`, `5595`, `5795`, `5866`, `6014`, `6409`, `6414`, `6419`, `6424`, `6722`, `8029`, `8035`, `8064` | refused at 16 classes lost, `doc/DEAD-ENDS.md` |
| **8** | a quoted list nested inside another | `(291,45)`, `(451,46)`, `(4629,47)`, `(4665,13/42/52)`, `(4723,47)`, `(6686,27)` | `arglistsAt` reads the outer list only; `291` and `451` are new, surfaced by the tail rule placing `defn`'s and `defmacro`'s own `:arglists` |
| **1** | `declare` | `(2783,1)` twice in the reference, once in ours | two top-level `def`s cannot both open at column 1 of one line |
| **1** | `dotimes` | `(2714,1)` | its value comes from `def.value`, so `splits.get(i) > 0` and `joined` refuses a fifteen-line text; the head path never calls `bootCuts` |
| **1** | `eduction` `:arglists` | `(7935,15)` | the `defn` path's `attrs()` placement, not `writeBootstrap`'s |

The nine ours-only literal lists -- the eight `aset-*` `:arglists` at
`(3953,125)` through `(3988,127)` and `dotimes`'s at `(2712,19)` -- are unchanged
and are still the whole of the `623 -> 632` and `212 -> 221` constant-use gaps.
## `cloiure/core/Vec` (2026-09-14)

### The difference

Normalised `javap -p -c -constants -l` is **86 lines and every one is a
`LineNumberTable` row** -- 25 rows in seven methods. Without `-l` the normalised
delta is **0**, and `cdelta.py` reads `0 classes, extra 0, missing 0`: no
instruction, pool or `LocalVariableTable` difference survives `#N` and
`const__N` normalisation. `doc/tables/2026-09-14-vec-rows-and-the-vague-chain.md`
has the row-by-row table and the mechanism behind each.

### The preimage, verified, and it is in two halves

Hand-edited into the emitted `gvec.clj`:

1. **Layout** -- each of the seven methods laid out so that every row lands where
   the class file records it. All 25 rows come right; the normalised `javap` delta
   is 0 and `cmp` still differs.
2. **Six spellings** -- five `(== …)` to `(= …)` at `gvec.clj:178`, `:190`,
   `:245`, `:261`, `:288` and one `(pos? (.count …))` to `(> (.count …) 0)` at
   `:294`.

With both, `cmp` is byte-identical and `cljcmp.py` over the whole library reads
`class=2734 differing=0`. With either half alone it reads `differing=1`, and the
one class is `Vec`. **So the rows are necessary and not sufficient**, which is
the opposite of what a `LINESONLY` partition implies.

### The blocking fact

After the rows are right the class differs in **six `const__N` field names and
nothing else** -- the pool indices `#188` and `#288` are identical on both sides,
and so is every instruction, every `LocalVariableTable` row and the whole
`clinit` instruction sequence:

| | ref | round |
| --- | --- | --- |
| `:else` keyword | `const__12` | `const__13` |
| `java.lang.Object` class | `const__28` | `const__29` |
| `EMPTY-NODE` var | `const__41` | `const__43` |

**The shift is +1 from `const__12` and +2 from `const__41`, and it is one extra
registration per resugared spelling, not an ordering.**
`Compiler.registerConstant` de-duplicates. The reference registers
`cloiure.core/=` once, at `gvec.clj:175`'s `(= cnt (count o))`, and every later
`(= i cnt)` reuses that registration; our `(== i cnt)` registers **a second
var** -- one extra before `const__12`. The same at `:294`: the reference's
`(> (.count this) 0)` reuses the `>` already registered at `:263` and `:273`,
while our `(pos? …)` registers a fresh one -- one more by `const__41`. Both
spellings compile to **identical instructions**, `lcmp; ifne` for `=` and `==` on
two primitive operands, so the only trace the class file keeps of which was
written is this numbering.

### Why it is not a rule

The discriminator that would decide it -- *prefer the comparison the form already
registers* -- is not a property of the site. It is a property of the whole
emitted class, and taking it means moving the comparison resugar, which CLAUDE.md
prices at **1822 byte-identical classes at risk for 11 gains**.

**But the population has moved and the price should be re-taken.** At master
`1be1c6f6` the clj half is `class=2718 differing=8`, and **three of the eight are
pure `const__N` renumbering with nothing else differing at all** --
`cloiure/core$condp$emit__1` (normalised delta 0 with and without `-l`, raw 89),
`cloiure/pprint$translate_param` (0 and 0, raw 60) and `cloiure/core$with_open`'s
residue. `core/Vec` is a fourth as soon as its rows are right. The
constant-registration family is now the largest single blocker on this front,
and "the sibling spelling is already registered in this form" is a discriminator
that has never been scored.

### The row half, for the record

The rows are reachable and ten of the 25 were taken on 2026-09-14 by
`doc/RULES.md`'s "A `cond` chain's `low` is not lowered by an ambiguous
sub-chain". Of the fifteen left, three want a **floor** on `hits()` -- a
placement below the form's own opening line belongs to another top-level form,
and `CloiureWriter.Fn` already carries `start` beside the `end` it passes as
`bound` -- three are the documented head-left-on-the-previous-line group, and
three are a call whose arguments span two source lines.
