# The last three classes of the clj half, at `class=2718 differing=3`

Base master `22664e99` plus the two rules of this round (`CloiureWriter.Fn
.rowless` and `CloiureBody.posSibling`/`gtSpelled`), own module decompile:
`class=2718 differing=3 round-only=0 reference-only=16 caused=0`,
`mass.py classes=3 total-delta=348`, `cdelta.py 0 classes, extra 0, missing 0`.
Two of the three carry **zero** instruction mass; the whole 348 is
`cloiure/core__init`.

| class | mass | the difference |
| --- | ---: | --- |
| `cloiure/core/Vec` | 0 | 3 `LineNumberTable` rows, nothing else |
| `cloiure/core$with_open` | 0 | 2 rows and 3 `const__N` field names |
| `cloiure/core__init` | 348 | 28 reader `{:line :column}` positions and 9 literal lists |

## 1. `cloiure/core/Vec` -- a preimage exists, it is two rules, and they cost 14

**The exact difference.** `javap -p -c -constants -l` with `#N` and `const__N`
normalised differs in **3 lines, all `LineNumberTable` rows**; without `-l` it is
**0**; `cdelta.py` reads `0 classes, extra 0, missing 0`; and the used constant
fields are now `1 6 12 17 28 34 41 43` on **both** sides, so there is no
constant, instruction, pool or `LocalVariableTable` difference left.

| method | pc | ref | ours | form |
| --- | ---: | ---: | ---: | --- |
| `valAt` | 10 | 315 | 314 | `(let [i (int k)]` left at the end of 314 |
| `invoke` | 10 | 326 | 325 | the same text in a second method |
| `equiv` | 174 | 249 | 248 | `(= (seq this) (seq o))` follows its clause test onto 248 |

**A preimage exists and it is not a hand edit.** Both mechanisms were built and
the class **closed in a real build**: `class=2718 differing=26` with
`comm` naming `cloiure/core/Vec` as the single gain. What refuses them is the
price -- 24 byte-identical classes in that configuration and **14** in the
cheapest one that still closes it. `doc/DEAD-ENDS.md`, "`cloiure/core/Vec`
closes by rule and the two rules that close it cost 14 to 24 byte-identical
classes", has the four measurements.

**The precise fact that blocks each.**

- The `let` head: `Compiler.LetExpr.doEmit` emits no `visitLineNumber`, so a
  `let`'s opening line is recorded only through its first init's row, and the
  writer has no cut there because `hits()` drops the bare key `(int k)` --
  **five occurrences in the `deftype Vec` text against four recorded lines**,
  the fifth being `gvec.clj:309`'s `(.nth this (int k))`, a nested argument
  whose enclosing call carries the row and which is never offered to `record()`.
  Supplying the placement works and every gate on it either loses byte-identical
  classes to the floor a firm cut raises, or -- restricted to a single binding --
  stops `Vec` closing, because `gvec.clj:267`'s two-binding `let` in `pop` needs
  it too.
- The `equiv` clause: the placement is **right** at 249 and the nesting loop in
  `CloiureWriter.Fn.cuts` lowers it to 248, taking the lowest line among the cuts
  nested inside it -- `(seq this)` and `(seq o)`, whose 248 is a line
  `lineAt` **inherited** from the clause test because `RT.seq` carries no row of
  its own. Requiring the kid to be `firm` is the principled guard and costs
  **5 classes for this one row**.

## 2. `cloiure/core$with_open` -- both halves have a preimage, neither has a sound discriminator

**The exact difference**, at this master: `javap -p -c -constants -l` differs in
58 lines, which are two rows and the constant numbering.

```
ref   line 3857: 518      ref   const__3  9 13 15 17 18 19 20 21 22 23
ours  line 3853: 518      ours  const__3 12 14 15 17 18 19 20 21 22 23
```

**The line half.** Three layouts close it, all verified with `test/cljone.sh`:
breaking before `(. ~(bindings 0) ~'close)`, before `~(bindings 0)`, or before
`(finally (. …))`. Only the unquotes inside a syntax-quote template have
`LineNumberTable` rows -- `SyntaxQuoteReader` builds the structure with
`RT.list`, which carries no reader metadata -- so the template's layout is free
and only `~(bindings 0)` must land on 3857.

The blocking fact is that the one wrong placement **masks four others**. The
cut at `~(bindings 0)` carries 3853 and is `EXACT`, because `record()` keeps the
minimum of the bare key `(bindings 0)`'s two occurrences and `rekey` hands the
marked variant that minimum together with the flag; that firm cut raises the
`live`/floor pass's floor and **deletes** the four template cuts at 3857, which
are themselves wrong. `CloiureSugar.ranked` plus `CloiureWriter.quoteOpen`
produce the correct layout and measure **0 gained, 2 lost**
(`core$fn$psig__1$fn__1` and `$fn__2`).

**The const half.** `const__9` is `Long 0`, first used at pc 303, while
`const__13` (`Symbol do`) is first used at **276**: a used constant whose field
index precedes the index of a constant used earlier was registered before its
own use, and the only place it can sit is the first `cond` test -- the source's
`(= (count bindings) 0)` against our `(zero? (count bindings))`. The record is
real and **the test is unsound**: tightened to the local window it fires in 4
classes and 5 sites, requiring a real anchor leaves 2, and the second is a loss
(`pprint$float_parts_base`, where the five indices in the gap are `neg?` and
`subs` var registrations rather than a boxed literal). **The window cannot tell
an unused boxed literal in a gap from unused var registrations in the same gap.**

## 3. `cloiure/core__init` -- four macro shapes and a placement family it cannot have

**The exact difference** is 348 opcodes of `mass.py`'s `META` family: a reader
`{:line :column}` pair our text writes where the reference writes another, or
none. Counts cannot move -- `"line"` and `"column"` are used 623 times by the
reference and 632 by us, `IObj.withMeta` 212 against 221 -- and the nine extra
uses are literal lists that have **no preimage at all**: the eight `aset-*`
`:arglists` at `(3953,125)` through `(3988,127)` and `dotimes`'s at `(2712,19)`
are built inside `def-aset`'s and `defmacro`'s own syntax quotes in the source
and therefore carry no reader metadata, while we emit them literally.

The 28 reference-only positions, unchanged at this master (this round's emitted
radius is `gvec.clj` and `core_print.clj` only, so `core.clj` is byte-identical
to the reading that produced this table):

| n | family | fact |
| ---: | --- | --- |
| 17 | a valueless `def` at column 1 | refused at **16 classes lost** in all four probed shapes: closing a form a line earlier moves the next form's `SourceDebugExtension` |
| 8 | a quoted list nested inside another | `arglistsAt` reads the outer list only; 2 are `:arglists` with a single inner list each and 6 are in `:forms` |
| 1 | `declare` at `(2783,1)`, twice in the reference and once in ours | two top-level `def` forms cannot both open at column 1 of one line |
| 1 | `dotimes` at `(2714,1)` | its value comes from `def.value`, so `splits.get(i) > 0` and `joined` refuses a fifteen-line text; the head path never calls `bootCuts` |
| 1 | `eduction`'s `:arglists` at `(7935,15)` | placed by the `defn` path's `attrs()`, not by `writeBootstrap` |

**The precise fact.** The class needs three macro inverses and one placement
family it cannot have. `definline` is decidable -- the shape
`(do (defn N …) (alter-meta! #'N assoc :inline (fn N …)))` with the same `N` is
unique in the library -- and **costs 8 classes**, because writing it mints
`core$eval533` through `core$eval540` against the reference's `core$eval529`
through `536`: `RT.nextID()` is a whole-file counter and two of our own forward
declaration stubs, `(cloiure.lang.Var/intern *ns* 'long)` at `:2711` and
`'assert` at `:4652`, burn an id each because their head is not `def`. A
valueless `def` cannot replace them: `Compiler.DefExpr.parse` always assembles
`{:line :column :file}` from the reader position, so `(def long)` emits a
`Var.setMeta` the reference does not have. `def-aset` is the second inverse and
is what the nine literal lists want; the `dotimes` `defmacro` shape is the third.
