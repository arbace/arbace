# `main$ex_triage` is a monotone-cursor write-off, and the two classes beside it close: the deep nested `let` and the `^{:once true}` wrapper's `if` (2026-09-13)

Base `44040370`, re-derived in this worktree with `cljhalf.sh`:
`class=2718 differing=20 round-only=0 reference-only=16`, **99.26%**. The brief
said 23. Two rules land, both with a module-wide population of one firing site,
and the class the round was named for is refused with its floor measured.

## 1. `main$ex_triage`: the `cond->` inverse is necessary, not optional

**Superseded framing.** What follows proves that no cut, placement or `lineAt`
rule reaches this class while the expansion is written out -- which under the
preimage frame of `.tmp/DOSSIER-frame.md` is not a write-off but a
*requirement*: the only preimage is `cond->` itself, because only
`macroexpand1` can give a form a line lower than its text position. The dossier
entry is in `doc/tables/2026-09-13-unsolvable-dossier.md`.

### Why no layout of the expansion reaches it

Priced with `cljone.sh` over the base decompile: `delta 0 plus 0 minus 0`, and
the whole `javap -p -c -constants -l` diff is **66 lines** -- 19
`LineNumberTable` rows and one `LocalVariableTable` block out of order. No
instruction, no pool index.

`cond->` expands to `(let [g expr g (if t1 …) …] (if tn …))`, and the generated
`if`s carry the **`cond->` form's own line** while a source-written test form
keeps its own. In the `:execution` clause that gives the reference

| pc | ref line | what |
| ---: | ---: | --- |
| 1637, 1676, 1715 | 260 | `(cond-> {:cloiure.error/class type}` and the `or`'s `let*` init |
| 1719, 1744, 1792 | **263** | `(or fn (and source method))`, the one clause test the reader kept |
| 1840, 1879 | 260 | `file (assoc :cloiure.error/source file)`, the next clause |

so the table goes 260 -> 263 -> **260** in text order, and the emitter's cursor
is forward-only. Keeping every clause on 260 is 3 rows wrong (1719, 1744,
1792); cutting only the `(or …)` sub-form to 263 is 2 rows wrong (1840, 1879).
**The floor is 2 and the class needs 0.** Refused without a build.

The other 16 rows are two known families, both counted here for the record:
the `(#{"NO_SOURCE_FILE" "NO_SOURCE_PATH"} source)` test wants its own line in
five places (8 rows at ref 242, 2 at ref 235) and `(and source method)` in two
(ref 252), while `case` renders the `(:read-eval-result :print-eval-result)`
body **twice** -- the second copy's `(let [[source method file line] …]` head
comes out at 249 where the reference wants 248 (4 rows) -- which is the
one-body-rendered-twice family.

The `LocalVariableTable` block is the nested `let` of `:read-source`:
`cl_format`-style, `map__5`/`line`/`column` enclose `G__6` and the reference
therefore emits `G__6` first. `CloiureSugar.mark` refuses it because `isLet`
demands a one-pair binding vector on **both** sides and the destructure is four
pairs. Generalising `mark` would fix the block and leave the class differing by
the 19 rows, so it is not worth the population it would touch.

## 2. `splitDeep`: a nested `let` whose outer vector has more than one pair

`CloiureBody.splitAbove` (2026-09-13) emits `(let [a A] (let [b B] …))` instead
of one vector when `above` holds **exactly one** pair and `SPLITS` contains
`a b`. `core$derive` is the same question with four pairs above:

```clojure
(let [tp (:parents h) td (:descendants h) ta (:ancestors h) tf (fn …)]
  (or (when-not (contains? (tp tag) parent) … ) h))
```

`CloiureBody.splitDeep` takes the same decision with the key on the **last**
bound name -- `recordSplits`' strict-enclosure loop puts `tf or__1__auto__2` in
`SPLITS`, because `LetExpr.doEmit` visits a nested `let`'s locals first.

**What it buys is not the split.** `CloiureSugar.andOr` matches
`(let [or__N__auto__ A] (if or__N__auto__ or__N__auto__ B))` through `isLet`,
which needs a one-pair vector; flattened into `(let [tp … tf … or__1__auto__ A]
(if …))` the `or` inverse cannot see its own shape. Split, it fires, and the
`(or …)` lands on 5784 where the reference's `or__1__auto__2` scope opens.
`core$derive` goes from one wrong row plus a `LocalVariableTable` block to
**byte-identical**.

**Both joins**, from an instrumented decompile of the `cloiure.core` group
(1340 classes, six files, `cmp`-identical to the module decompile) and of
`cloiure.main`:

| site | pairs | key | in `SPLITS` |
| --- | ---: | --- | --- |
| `core$derive` | 4 | `tf or__1__auto__2` | **yes** |
| `core$defmulti` | 6 | `options m` | no |
| `core$case` | 6 | `pairs mode` | no |
| `core$proxy$fn__2` | 8 | `seq__3 meths` | no |
| `core$load_lib` | 6, 4 | `need-ns load`, `as need-ns` | no |
| `core$generate_class` | 6 | `extends super` | no |
| `main$ex_triage` | 6, 6, 8 | `method G__9`, `method G__7`, `phase map__2` | no |
| `main$ex_str` | 4, 4 | `simple_class cause_type`, `class-name simple_class` | no |

**One site fires of eleven reached. Classes byte-identical and at risk: 0** --
the emitted radius over `cloiure.core`'s six files and `cloiure.main` is
`core.clj` alone, and a whole-library AOT with that one file substituted moves
`core$derive` and nothing else.

## 3. `ifOpen`: an `if` whose test is the `^{:once true}` wrapper opens where
the wrapper is constructed

`Compiler.IfExpr.emit` writes `visitLineNumber(if.line)` at the mark **before**
the test, and `InvokeExpr.emit` writes its own line **after** `fexpr.emit`. So
a `(when (try …))`, whose `try` in expression position Clojure wraps in
`((^{:once true} fn* [] …))`, records the `when`'s line at the `new` and the
wrapper's line at the `checkcast`:

```
        line 458: 745        745: new  cloiure/main$repl$fn__4
        line 459: 758        758: checkcast cloiure/lang/IFn
        line 459: 761        761: invokeinterface IFn.invoke
```

`CloiureBody` placed the `if` with `lineSpanning(is.getHeadexprent())`, which
is the **jump** -- `IfExprent`'s range is the `ifnull` at 767 alone, so it reads
459 and the `if` came out on the wrapper's line. `ifOpen` takes
`lineAt(is.getFirst().getStartEndRange().start)` instead, but **only when the
rendered test starts with `((^{:once true} fn* [] `** and only when that reading
is strictly lower. The emitted text then breaks

```
458| (if
459| ((^{:once true} fn* [] (try (identical? (read_eval_print) request-exit) …
```

and `cloiure/main$repl` is **byte-identical**.

**Both joins.** The wholesale reading is refused: over `cloiure/main.clj` alone
the two readings disagree at **38 of 76** `if` placements, eleven of them inside
the byte-identical `main$ex_str`. The guarded reading has a module-wide
population of **two** -- `ONCEX cls=cloiure/main$repl span=459 alt=458` and
`ONCEX cls=cloiure/core/server$prepl span=234 alt=234`, the latter
`(when (try` with both forms on one line, where the two readings agree and
nothing moves. **1 site changed, 0 byte-identical classes at risk.**

## 4. `main$repl$fn__2` is the `#()` spelling, and the arithmetic refuses it

`#(identity true)` at `main.clj:418` records `line 416: 0` in **every** method
of its class -- `FnReader` returns a bare `(fn* [] body)` with no metadata, so
`FnExpr` takes `lineDeref()`, the enclosing `(if (instance? …) …)` at 416. Its
sibling `#(.atLineStart *in*)` records `416: 0` and `417: 9`, so our text must
cut to 417 for that body and the second closure can never open on 416 again. We
write `(fn [] (identity true))`, which **does** carry its own reader line, and
the class records 417.

The class file does record which spelling was written, and the only way to use
it is to emit `#()` where a `(fn …)` pin cannot be honoured. The population:
the library writes **188** `#(` and **18** `(fn []`, and the emitted tree writes
**172** and **69** -- so **51 sites** would change spelling to gain this one
class. Refused on the same arithmetic as the `set!` reading and the doubled pc.

## The population at 20, every class with its cause

`LINESONLY` means `javap -p -c -constants` identical once `#N` and `const__N`
are normalised away; `rows` is the two-way `LineNumberTable` row difference
against the class's own row count. Taken over the base round's own
`cljhalf.sh` output.

| class | tier | rows | cause |
| --- | --- | ---: | --- |
| `core$condp$emit__1` | LINESONLY | 0 | `(== 0 n)` for `(= 0 n)`: opcode sequences are **identical**, and the analyser registers one constant more, renumbering `const__13`..`const__21`. The comparison-resugar family, 1822 byte-identical at risk |
| `core$derive` | LINESONLY | 2 | **closed this round** |
| `core$fn__82` | CODE | 0 | the column tax from inside: `sipush 7263` against 7262 and `iconst_3` for the `:column` in a `def`'s metadata map |
| `core$generate_class` | CODE | 42 | write-off, `SLOTS` 604 of the module's 1202 |
| `core$with_open` | CODE | 4 | `const__N` declaration order, the worked case, closed at 1822 to 11 |
| `core/Vec` | CODE | 78 | a clearing store, an evaluation order and method order -- three decisions |
| `core/VecSeq` | LINESONLY | 6 | another agent's |
| `core/server__init` | CODE | 0 | `__init` column tax, another agent's |
| `core__init` | CODE | 514 | `META` write-off, 518 of the module's 1202 |
| `core_deftype__init` | CODE | 0 | `__init` column tax, another agent's |
| `gvec__init` | CODE | 0 | `__init` column tax, another agent's |
| `java/io$escaped_utf8_urlstring__GT_str` | LINESONLY | 2 | `(-> (replace …) (URLDecoder/decode …))` across two lines; `->` leaves no trace in the class file and is a write-off |
| `main$ex_triage` | LINESONLY | 38 | **write-off, measured above**: the reference's own table is non-monotone in text order |
| `main$repl$fn__2` | LINESONLY | 6 | the `#()` spelling, 51 sites at risk to gain one |
| `main$repl` | LINESONLY | 2 | **closed this round** |
| `main$repl_opt$fn__1` | LINESONLY | 0 | `p1__6_SHARP_` against `p1__4_SHARP_`: `main.clj` mints two `p1__N#` inside a `#_`-discarded form no class file records. Unreachable |
| `pprint$exponential_float` | CODE | 8 | one **missing** clearing store -- `cdelta.py` reads `2 classes, extra 1, missing 1, net +0` for the whole module and this is the `-1` |
| `pprint$translate_param` | LINESONLY | **0** | no wrong row left: `const__7`..`const__12` are all one higher in the round, one extra registration and nothing else -- the same family as `core$condp$emit__1` |
| `pprint/cl_format__init` | CODE | 0 | `__init` column tax, another agent's |
| `reflect/AsmReflector$fn__6` | CODE | 14 | `const__N` declaration order, the same family as `core$with_open` |

Instruction mass at the base is `classes=20 total-delta=1202`, of which
`core$generate_class` 604 and `core__init` 518 are **93.4%** and both are
write-offs; the other eighteen carry **20** between them. `cdelta.py` is
`2 classes, extra 1, missing 1, net +0`.

## The measures

Base `44040370`, candidate = base + `splitDeep` + `ifOpen`, both measured with
`test/cljhalf.sh` over a whole-module decompile made in this worktree.

| | base | candidate |
| --- | --- | --- |
| `cljhalf.sh` | `class=2718 differing=20 round-only=0 reference-only=16 caused=0` | `class=2718 differing=18 round-only=0 reference-only=16 caused=0` |
| percent | 99.26% | **99.34%** |
| `mass.py` | `classes=20 total-delta=1202` | `classes=18 total-delta=1202` |
| `cdelta.py` | `2 classes, extra 1, missing 1, net +0` | `2 classes, extra 1, missing 1, net +0` |
| gained | | `core$derive`, `main$repl` |
| lost | | **none** |
| emitted radius | | **2 files, 2 hunks** (`cloiure/core.clj`, `cloiure/main.clj`) |

`cljround.sh` on the candidate: `117 classes, byte identical 117, differing 0`,
**100.00% inverted, 100.00% byte identical**, byte baseline `41: 41 now match,
0 newly differ`, instruction baseline `6: 6 now match, 0 newly differ`, control
floor `control byte differ=2 instruction differ=0`. `shape.sh` on
`decompiler/main/cloiure/CloiureBody` reads `shape ok`; `grep -rn 'getenv(' src`
reads 2. Mass unchanged at 1202 certifies both gains as line rows and
`LocalVariableTable` order only.

### The twelve call sites

`lineSpanning(is.getHeadexprent())` is replaced by `ifOpen(is, cond)` at twelve
sites. Eleven pass the rendered test; the twelfth (the `condPlace`-free `out`
path) passes `null` and is a no-op by construction. `ifOpen` returns
`lineSpanning(is.getHeadexprent())` unchanged unless the rendered test starts
with `((^{:once true} fn* [] `, so **the substitution is an identity at every
site whose test is not the once-wrapper**. Instrumented over a whole-module
decompile the guard is passed at **two** sites in two classes and the answer
changes at **one**, `cloiure/main$repl`, which was differing. The strongest form
of the join is the radius: **`ifOpen` moves exactly one line of the entire
emitted tree**, and `cljhalf.sh` confirms 0 lost.

### Re-verified on master `0e70c77f`

Merged into master (`CloiureBody.java` auto-merges; only the append-only docs
conflicted) and rebuilt, the two hunks are **character for character the same**
and both classes still close. Measured with `cljone.sh` against master's own
decompiler and against the merged one, and every class of the substituted file
compared:

| file | master's decompiler | merged | gained | lost |
| --- | --- | --- | --- | --- |
| `cloiure/core.clj` | `core$derive` differs | byte-identical | `core$derive` | **none** |
| `cloiure/main.clj` | `main$repl` differs | byte-identical | `main$repl` | **none** |
