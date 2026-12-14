# Two sinks undone at 47, and the pool tier read for the first time (2026-09-13)

Base `82f0aeab`. Build, module decompile and AOT all made in this worktree;
`test/cljhalf.sh` over the base decompile reads `class=2718 differing=47`
exactly. The round is `class=2718 differing=44`, **98.38%**, **3 gained, 0
lost**, radius **3 emitted files** (`genclass.clj`, `core.clj`,
`test/junit.clj`), instruction mass unchanged at `classes=44 total-delta=1264`
and `cdelta.py` unchanged at `4 classes, extra 2, missing 4, net -2`.

| | classes |
| --- | ---: |
| base | 47 |
| `dotimes` accepts a tail after the loop inside the `let` | 46 |
| + a discarded statement is not a call's argument | **44** |

## 1. The `dotimes` inverse at `genclass.clj:694`, and the blocker was `SPANS`

`core$generate_interface` wants `575:695` then `589:694` -- the loop increment
carrying the macro call's own line while the body call is a line below -- and no
layout of a written-out `loop` can put the increment before the call it follows.
The class closes exactly when the `dotimes` inverse fires, and this was the
**last** `dotimes` deficit in the library.

**`CloiureBody.peeled` was not the blocker and `CloiureSugar.shrunk` was, for a
reason the census names in one line.** The emitted shape is
`(let [n__2__auto__ (long (count pmetas))] (do (loop …) (.visitEnd … mv)))`;
`shrunk` exists to split exactly that -- a `let` whose `do` tail opens past the
binding's LVT scope and uses none of its bindings. A gated print at its guard
over a whole-module decompile:

```
SHRX name=n__2__auto__2 end=973 opens=-1 lifted=false free=true rest=(.visitEnd ^cloiure.asm.MethodVisitor mv)
```

`end` is right (`n__2__auto__2` is `926/47` in the `LocalVariableTable`, so 973)
and **`opens(rest)` is -1**: `SPANS` is keyed on rendered text, the `doseq` in
`generate-interface` renders its body **twice**, both copies emit the identical
string `(.visitEnd ^cloiure.asm.MethodVisitor mv)`, and `note()` writes
`{-1, -1}` when two writes disagree. This is the documented text-keyed-map
family reaching its fail-safe, and both sides of `shrunk`'s comparison are
poisoned by it, so widening `shrunk` would have meant giving `SPANS` every
answer.

**Attacked in the resugar instead, as the brief's recorded conclusion said.**
`CloiureSugar.dotimes` already carries an `after` tail -- the `if`'s else arm --
and now takes a second one: when the `let` body is `(do (loop …) TAIL)` it
peels `TAIL` off before matching the loop and re-sequences it after the built
`dotimes`, refusing if `TAIL` mentions `i` or `n`. **Exposure is one decision
module-wide**: `grep -rno 'n__[0-9]*__auto__ (long'` over the whole emitted tree
finds exactly one site, `genclass.clj:694`, every other `dotimes` already being
recovered. Radius one emitted file. `differing` 47 -> 46.

## 2. A discarded statement is never a call's argument: 3 sites, 2 classes, 0 at risk

`doc/OPEN-THREADS.md`'s "A leading exprent of an if-region rendered as a value
belongs above the enclosing form" names `message_el`, `tap$print_diagnostics`
and `exponential_float` and says the missing piece is a seam -- `value()`
cannot emit above the form it is a value for. **It does not need one.** The
defect survives into the rendered text as `(f a b (do S X))`, and the sugar can
undo it there.

**The population is countable off both trees and the argument is one line.**
A scanner over the emitted `.clj` (s-expression parse; head a symbol, not a
special form or macro, no vector argument, some argument a binary `do`) finds
**3 sites in 2 classes**:

| file | head | argument |
| --- | --- | ---: |
| `core.clj` | `throw-if` | 1 of 4 |
| `test/junit.clj` | `cloiure.test.junit/element-content` | 1 of 1 |
| `test/junit.clj` | `cloiure.test.junit/start-element` | 3 of 3 |

The same scanner over `src/alliin.cloiure/share/classes/cloiure/**.clj` finds
**0**. The library never writes a `do` in argument position, so every site is
ours and every one is wrong; and both owning classes -- `core$load_one` and
`test/junit$message_el` -- were already differing, so **no byte-identical class
is at risk**. (The three the scanner still reports are `reify`/`deftype` method
bodies, `(deref [this] (do …))` and two `visitField`/`visitMethod`; the vector
guard declines them.)

**Only one of the three is an evaluation-order defect and the other two are
constant-registration order.** `junit.clj:115-116` writes `(indent)` then
`(start-element tag false (if message {:message message} {}))`; we sank the
`(indent)` into the third argument, so the reference runs `indent; pop` at pc 0
and we ran it at pc 10, after `tag` and `Boolean/FALSE` were pushed. The other
two preserve order exactly -- `(f (do S B) …)` compiles S, pop, B, rest, invoke,
which is what `(do S (f B …))` compiles to -- and still moved the class, because
analysing S in statement context rather than expression context registers a
different number of constants: `core$load_one` had **no wrong row and no
instruction difference**, only `const__0` against our `const__1`, and it closes
on the rewrite alone. `junit$message_el` needed **both** of its sites: with only
the `start-element` one undone its `javap -p -c -constants` and its whole
`LineNumberTable` matched the reference and it still differed, at `const__2`
against `const__3`.

`CloiureSugar.unsunkHead` walks the `do` chain out of the first such argument
and re-sequences the statements outside the call, splicing rather than nesting
so the result is the binary `do` chain the rest of the emitter writes. Built,
the radius is **2 emitted files** and `differing` is 46 -> 44.

## 3. `core$slurp` is priced at one class and refused: the producer is a cut, not `lineAt`

Its two wrong rows are the `with-open` macro's own `(. r close)` calls, pc 69
and 85, which the reference records at **7145** and we record at 7146.
`with-open` bakes its form's own line into those calls, so the whole of it is
where the `(with-open` token sits in our text. A hand patch moving
`(with-open [^java.io.Reader r (apply cloiure.java.io/reader f opts)]` up onto
line 7145 and leaving `(cloiure.java.io/copy r sw)` on 7146 **closes the class,
0 lost** -- so it is one line break in the wrong place and nothing else.

**And the placement it needs already exists.** A gated dump of `cuts()`'s `raw`
map for that body:

```
RAWX at=11  line=7146 firm=false  tx=[(normalize-slurp-opts opts) sw (java.io.StringWrit]
RAWX at=42  line=7146 firm=false  tx=[(java.io.StringWriter.)] (with-open [^java.io.Read]
RAWX at=67  line=7145 firm=false  tx=[(with-open [^java.io.Reader r (apply cloiure.java.]
RAWX at=97  line=7146 firm=false  tx=[(apply cloiure.java.io/reader f opts)] (cloiure.ja]
RAWX at=136 line=7146 firm=true   tx=[(cloiure.java.io/copy r sw) (.toString ^java.io.St]
RAWX at=164 line=7147 firm=true   tx=[(.toString ^java.io.StringWriter sw)))]
```

The `with-open` form carries **7145 at position 67**. What beats it is position
11 -- a `let` binding initialiser whose whole bytecode range lies inside the
`line 7137: 0` region -- claiming 7146, the line that position 136 owns
**exactly**. The cursor reaches 7146 before the form that wants 7145, and
`emit`'s `cut[1] > out.line` then makes position 67 a no-op.

**The obvious rule is refused on its own arithmetic.** "A non-`firm` placement
must not consume a line a later `firm` placement owns", scored offline over a
whole-module `RAWX` dump of **19502 raw entries in 1619 bodies**, drops **2396
entries in 595 bodies**. Narrowed to "and it blocks a later placement wanting a
lower line" it is still **857 entries in 239 bodies**. Either is the `set!`
reading's arithmetic at a larger scale -- hundreds of decisions changed to fix
one -- and neither was built. `core$slurp` stays priced at one class with the
hand patch as its proof.

## 4. The `CODE` and pool tiers read for the first time since 49

Of the 47, 30 were `LINESONLY` (`javap -p -c -constants` identical once `#N` and
`const__N` are normalised) and 17 `CODE`. **Nine of the 30 have no wrong row at
all** and are pool differences only; three more differ in row *count*. So
**18 classes close on line rows alone**, not the 20 the arithmetic wanted --
line placement alone was already two short of 99% before this round, which is
why the two rules that landed are both producer rules rather than placement
ones.

### The nine pool-only classes, cause each

`javap -v` over both builds with the pool index stripped and `#N`-normalised:

| class | pool | cause |
| --- | --- | --- |
| `core$_SLASH_` | 70/70, 3 names differ | `const__0` against `const__2` |
| `core$condp$emit__1` | 190/190, 12 | `const__13`… against `const__17`… |
| `core$emit_defrecord$imap__1$fn__3` | 88/88, 3 | `const__5` against `const__7` |
| `core$load_one` | 95/95, 3 | `const__0` against `const__1` -- **closed this round** |
| `pprint$convert_ratio` | 80/80, 3 | `const__5` against `const__4` |
| `pprint$translate_param` | 132/132, 12 | `const__7` against `const__8` |
| `main$repl_opt$fn__1` | 64/64, 1 | `p1__6_SHARP_` against `p1__4_SHARP_`, the `#_`-discarded form in `main.clj`; unreachable |
| `pprint$fixed_float` | 339/339, **multiset identical** | pure pool **order** |
| `pprint$pprint_ns_reference$fn__1$fn__3` | 171/171, 2 | two `NameAndType` in the other order |

**`const__N` renumbering is six of the nine and the offsets go both ways**
(+1, +2, -1), so it is not one cause; it is what CLAUDE.md already says it is --
an effect of what the emitted text mentions and in what order. `core$_SLASH_`
is the worked case and it is a **token** question, not a pool one:
`core.clj:1021` writes `([x] (/ 1 x))` inside the definition of `/` itself and
we write `([x] (cloiure.lang.Numbers/divide 1 x))`, because
`CloiureBody.sugared` refuses the inline write-back whenever
`name.equals(this.defined)` -- the guard that exists because a coercion
rewritten into the name of the var being defined left `unchecked-long` calling
itself on 2026-09-03. The class file proves the inline applied; recovering it
needs the `:inline` metadata, which lives in the `__init`.

**And `core$load_one` shows the group is not closed by a namer.** It was in this
table as a `const__N` renumbering and it closed on an **evaluation-shape** rule
with the pool untouched by anything aimed at pools.

### The seventeen `CODE` classes, cause each

| class | rows | javap delta | cause |
| --- | ---: | ---: | --- |
| `test/junit$message_el` | 0 | 18 | statement sunk into an argument -- **closed this round** |
| `core$emit_defrecord` | 0 | 6 | two `aload`s swapped: evaluation order, one decision |
| `core$emit_defrecord$ilookup__1` | 0 | 902 | field declaration order (`base_fields`) plus `const__N` type order |
| `core$with_open` | 2 | 24 | `const__N` declaration order; closed at 1822-to-11 |
| `reflect/AsmReflector$fn__6` | 7 | 222 | `const__N` declaration order |
| `core.server__init` | 0 | 210 | reader `:column` on a quoted collection: `sipush 313` against `301` |
| `core_deftype__init` | 0 | 1648 | the same: `sipush 398` against `327` |
| `gvec__init` | 0 | 132 | the same: `sipush 530` against `522` |
| `pprint.cl_format__init` | 0 | 13382 | the `__initN` split boundary moves: `load()` returns at 2745 in the reference and runs on in ours, both files 14759 javap lines |
| `core__init` | len | -- | the `META` write-off |
| `core$generate_class` | 17 | -- | write-off |
| `core$fn__82`, `$fn__1` | 12, 4 | -- | the reader's own `:line`/`:column` written back over a `def`'s metadata |
| `core.Vec` | 43 | -- | clearing store, evaluation order and method order |
| `main$repl` | 1 | -- | two rows on two lines from one form we emit on one |
| `pprint$exponential_float` | 4 | -- | the leading-exprent family in its binding form; priced at mass 86 -> 2, closes no class |
| `pprint$pprint_ns_reference$fn__1` | 13 | -- | `RECURDUP` |
| `repl$find_doc` | len | -- | `RECURSHARE`, the `:when` modifier; a documented dead end |

**`core$emit_defrecord` and `core$emit_defrecord$ilookup__1` are one mechanism**,
which the six-line class hides and the 902-line one names: the reference
declares the closure's captured fields `base_fields` then `tagname` and we
declare `tagname` then `base_fields`, and the six javap lines of the enclosing
class are the two `aload`s that construct it, in that same order. So the
reachable `CODE` residue is **one** mechanism in two classes, not two singles.
The cause is **not** textual mention order in the emitted body: measured over the
`ILookup` region of both trees, `base-fields` comes before `tagname` on both
sides (177 against 831 in ours, 247 against 511 in the source), so the capture
order follows the analyser's walk of the syntax-quoted template rather than the
text. Unresolved, and the next thing to print.

**Three of the four `sipush` classes are one fact** -- `preferred-line-length`
being `Integer.MAX_VALUE`, so a form's reader `:column` differs -- and they are
the write-off that paragraph already names. The reachable residue of the `CODE`
tier after this round is **`core$emit_defrecord` at six javap lines** and
nothing else below a hundred.

## What this cost

Five whole-module decompiles (base, the `dotimes` candidate, one instrumented
for `shrunk`, one for `cuts()`'s `raw` on slurp, one for the whole module's
`raw`), six `cljhalf.sh` AOTs, and four hand patches of the emitted `.clj`.
Two mistakes worth recording: one `shape.sh` failure on a `while` the decompiler
writes as a `for`, caught before any build; and one hand patch that lost a close
paren, which read as **`class=1732 differing=28` with eighteen classes gained**
until `caused=1` and `AOT FAILED` in the same four lines said what it was.
