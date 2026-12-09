# The clj-half front, 2026-09-03 to 2026-09-14

Moved out of `CLAUDE.md` on 2026-09-14, verbatim, when that file passed its size limit.
The front closed at `class=2718 differing=0` on 2026-09-14, so every count here is
history; the reasoning is why it is kept. Paragraphs keep the order they had in
`CLAUDE.md`, which is roughly newest first within each part. `doc/tables/` has the
per-class tables they cite and `doc/DEAD-ENDS.md` what each refusal cost.

## The front at 54 and 52 (from the head of CLAUDE.md)

**The front at 54 is placement rather than tokens, and eleven of the 54 close on
one line break each, measured on 2026-09-13.** Normalising the spelling half of
the token census away leaves `core$slurp` with **zero** structural token blocks;
read by class file instead, **16 of the 54 have no wrong `LineNumberTable` row at
all** -- `const__N` renumbering 7, pool content 3, instruction order 2, the reader
`:column` in three `__init`s -- and **22 of the remaining 38 share one symptom, a
line the reference records that our text never reaches**, 15 of them needing
exactly one. Sixteen hand edits moving a prefix or suffix of one emitted line
onto its neighbour, **changing no token**, read `class=2718 differing=43`, **11
gained and 0 lost**. So the previous round's reading of `lay47` -- "45 of the 47
need the source's tokens rather than its lines" -- is **refuted**: a whole-form
relayout is a lower bound on what placement can reach, not an upper one, and the
route from 54 to 27 is line placement with our own tokens. The rule that covers
the symptom rather than its causes -- look ahead before raising the forward-only
cursor -- is refused at **1 gained for 3 lost** strict and **2 for 553**
inclusive, the inclusive reading being the 10308 free no-ops from the other side.

**Three of those nine closed at 52 and no two share a mechanism, `52 -> 49`.**
A cut whose landing position is immediately after an open paren is never fired
-- **393 of 18552 cuts module-wide, 0 of the 3930 fires** -- and it is `hard`,
so the monotone floor pass makes it *live* and deletes the host's own cut one
character earlier for carrying a higher line: that is the whole of
`instant$validated$fn__1`, whose `(new-instance ...)` was already placed at 152.
`SECOND` is a `TreeSet<Integer>`, so **two sites recorded at the same line
collapse** and `hits()` reads three occurrences against two lines as a
duplicated emission and drops the first; a per-text tally of
`line -> {first offsets}`, filled where `expr()` already has the offset, gives
the real multiset and closes `pprint$pprint_cond$fn__1`. And
`CloiureSugar.dotimes` never set `out.line`, so `rekey` re-derived the placement
from the expansion's outer `let` whose first offset is the `iload` one
instruction before the row -- taking the absorbed loop test's line, which is
what `cond` already does with its `low`, closes `core$filter$fn__2`. **The
symptom was one and the producers were three**, which is the third consecutive
round in which reading a symptom population per class returned a set of
unrelated causes. `doc/tables/2026-09-13-nine-at-52.md` names the producer for
each of the six that remain; four readings were built and refused, including
**a call with no row of its own taking the first row inside its arguments, 0
gained and 7 lost**, and its narrow form -- dropping a soft cut pre-empted by a
nested exact cut on the same line -- at **49 -> 109**.
`doc/tables/2026-09-13-placement-census-at-54.md` has the per-class table and the
two causes worth a round next: `CloiureSugar.cond` computing `out.line = low` and
writing it nowhere `owned()` can see, and a placement inherited for a form the
class file records no row for.

## Tiers at 68 and 65 (from "The round-trip property")

**The `let` extent tier is censused and holds no hostage: 14 classes, 161
entries, 0 of them byte-identical**, taken by comparing every AOT class's
`LocalVariableTable` **length** at a matching `(start, slot, name)` -- and it is
not one mechanism, `core/Vec`, `pprint$exponential_float`, `main$repl` and
`repl$find_doc` between them holding 122 of the 161 as clearing-store and
arm-continuation questions already priced. **Where the `let` ends decides
constant-pool order**, because Clojure interns a `let`'s locals when its body
ends, and `CloiureBody.peeled` cannot decide it wherever the body is not yet a
`(do A B)` when the body is rendered: `core_proxy.clj`'s three `doseq` forms
arrive as one nested `loop` chain and the `(do <loop> <continuation>)` shape is
built afterwards by `CloiureSugar.doseq`. `CloiureSugar.shrunk` is the pass that
decides it there, beside `sunkScope` and reading the same `rows()`, and it closed
`core$generate_proxy` at 11 accepted sites of 338, 2 emitted files and 0
byte-identical classes moved -- `doc/tables/2026-09-09-peeled-extent-census.md`.

The AOT is sequential and all-or-nothing
across 45 namespaces, so while it was failing the round reported one bit and the
log named where it stopped: `grep -n 'Caused by'
build/rounds/1/build/aot.log | tail -2` is **empty now**, and read it every
round, because it is the first thing to move. It stopped inside `core.clj`,
then at `core_print.clj:335`, `:508`, `genclass.clj:671`, `core_print.clj:571`,
`core/protocols.clj:13`, `cl_format.clj:1158` and last on `Must assign primitive
to primitive mutable: __hasheq` -- `defrecord`'s generated `hasheq` assigning
`(int ...)` to an `^int` mutable with `int`'s `:inline` dropped from the emitted
`Var` metadata. **A firm walk-up must not carry an inner line out over an enclosing form's own
placement, `68 -> 65`.** `CloiureWriter.Fn.cuts` walks an exact placement's spot
outward with `up()` and merges with `Math::min`; it used to pass any enclosing
position whose own placement was on a *later* line, and the min then replaced
that correct placement with the inner one. `core$condp$emit__1` is the printed
case -- `RAWX spot=182 line=6517` for the `(cond`, `RAWX spot=192 line=6514
firm=true` for the literal `0` inside `(== 0 n)`, `CUTX spot=182 line=6514` --
and the atom carries 6514 because `core.clj:6514` is the destructuring
`(nth vec__2 0 nil)` the sugar consumed, whose line is still in `seconds`.
**The two joins disagree and the second decides**: breaking on *any* non-null
enclosing placement fires at **536** sites and gates `68 -> 66`, 3 gained and 1
lost, where breaking only when the enclosing line is **greater** fires at **56**
and gates **`68 -> 65`, 3 gained and 0 lost**. The 480 same-line walks are what
the walk exists for. **Count what moves, not what matches.**

**The `CODE` tier was re-derived at 65 and its largest live mechanism was one
nobody had named: the explicit `:arglists` we write and the source does not,
`65 -> 62`.** 20 classes, total mass 1331 of which `core$generate_class` 604 and
`core__init` 518 are **84.3%**, and **six carry no mass at all**.
`CloiureWriter` writes a `defn`'s `:arglists` back as an attr-map when
`order(want, heads)` cannot match the recovered arglists to the reconstructed
arities, and that map's `'( ... )` is a **list read from source** -- Clojure's
`ListReader`, and only `ListReader`, attaches `:line` and `:column`, so the
namespace's `__init` gains an `RT.map` plus `IObj.withMeta` block the reference
has not, `defn`'s own `sigs` having built the list at macroexpansion time with
no meta. **The keep decision fires 18 times module-wide and splits cleanly**:
fifteen are arglists that are *documentation* rather than a parameter vector --
`defmulti '([name docstring? attr-map? dispatch-fn & options])`, `ns`,
`eduction`, `defrecord`/`deftype`, `pprint-logical-block`, `vector-of` with two
items against six arities, the eight `aset-*` -- and the library writes every
one of those explicitly too, so keeping them is right. Three are the real
parameter vector, refused on nothing but the order of a destructuring map's
keys, and `destructure` dissocs `:as` and `:or` before it iterates, so that
order changes no bytecode at all. Sorting a map's entries in
`CloiureWriter.canon` is **18 sites seen, 2 moved**, and `main__init` and
`tools/deps/interop__init` close. `remote-prepl` does not move and it is not a
key-order question: its `:or` value carries an auto-gensym `fn*` that no shape
comparison reaches. **The residue is a tail** -- three write-offs with 84% of
the mass, four zero-mass declaration-order classes, three arm-continuation
classes already priced at 1 gained against 3 lost, three `:line`/`:column`
classes that are `preferred-line-length` seen from inside a constant, and three
clearing-store or evaluation-order singles.
`doc/tables/2026-09-09-code-tier-20.md`.

**And `(not (not X))` is `X`, for nothing.** `CloiureBody.negate` cancels a
leading `(not ` and `CloiureBody.not` does not, and `condition`'s `BOOL_NOT`
case called the second, so `repl.clj:167`'s
`(if (= :unknown *read-eval*) (throw ...) (read ...))` came back as
`(if (not (not (= ...))) ...)` -- boxed to `TRUE`/`FALSE`, two `cloiure.core/not`
calls and a truthy test, ten instructions and the whole of `repl$source_fn`'s
mass. A gated print fires **twice, both in that one class**; the emitted tree
carries exactly one `(not (not ` and the library none. **1 to gain, 0 at risk.**

**The `LINES` tier at 68 was re-derived per class and it is a tail.** 48
classes, of which **eleven have a byte-identical `LineNumberTable`** -- eight
`const__N` renumberings and three gensym numberings -- so the reachable tier is
**37 classes, 128 reference rows missing and 120 invented**, compared as ordered
multisets per method. Six mechanisms, largest live group **three**: the walk-up
above; nine classes where the placement is the wrong row before any cut runs
(`core$asm_type` reads `RAWX spot=198 line=664` for a `let` whose source line is
663, carrying its own body's row -- `lineAt`'s arm clause, censused at 677
decisions for two); six where the row cannot exist because `{}`, `()` and
`RT/aset` emit no line; three where a resugared choice form takes its first
clause's line (`repl$doc` has **no** hit for the `cond` it emits and the chain
carries 139 against the test's 138, exactly swapped); six priced refusals; and
the `doseq` both-arms emission in `core_proxy.clj`, 26 rows.
`doc/tables/2026-09-09-lines-tier-68.md` has the per-class table.

## The descent from 124 to 49, newest first as it was recorded (from "The round-trip property")

The reading at 96: `CODE` 33, `LINESONLY` 57, `POOLIDX` 6, `POOLONLY` 0, and
`POOLIDX` is an effect of what the emitted text mentions and in what order, never
a target of its own. The line tier is 58 classes and 255 multiset rows, from 84
and 814 at 123 -- the `defdirectives` resugar and the `cond` widening between
them took two thirds of its mass -- and the split by distance has **inverted**:
within three lines went 131 to 134 while further out went 274 to 125, so the two
`lineAt` readings are now the larger half and all three of their offsets are
refused.

**A core fn that inlines is written back from its runtime call, and the trace is
in the constant count.** `Compiler.isInline` resolves the head symbol with
`lookupVar((Symbol) op, false)` before it can read `:inline` off the var, and
`lookupVar` ends with `registerVar(var)` -- so **an inlined call registers a
constant the expansion never emits** and every constant after it shifts by one.
`cloiure/core/server$remote_prepl` carried `const__11` where the reference
carries `const__12`, instructions byte-identical, because the source writes
`(char-array 1024)` and we wrote `cloiure.lang.Numbers/char_array`. `aget` and
`aset` carry a second trace: their inlines wrap the index in `(int ~i)`, whose
nested `StaticMethodExpr` writes a `visitLineNumber` at a pc where no
instruction is emitted, so the source's form has one more `LineNumberTable` row
with identical bytecode. Both landed on 2026-09-09, `57 -> 54`, 3 gained and 0
lost over 53 sites of which 49 are in classes that already match. **The index
cast has to be stripped on the rendered text** -- `(int i__1__auto__)` is folded
into the var's `env` string and there is no `InvocationExprent` to match, which
an exprent-shaped test discovered at 8 classes lost. **And a set literal's
element order is not in the class file at all**: `SetExpr.parse` walks
`RT.seq(form)`, so `#{:ret :tap}` and `#{:tap :ret}` register the same
constants in the same order, and the census reading that named it as
`remote_prepl`'s cause was refuted by the arithmetic before it was refuted by a
measurement -- a swap cannot change a count.

**The front re-derived at 49 is 32 `LINESONLY` and 17 `CODE`, and 20 classes
close on line rows alone.** Comparing the ordered `line N: pc` sequence of every
differing class against the reference: 17 have no wrong row at all (pool or
instruction differences), 5 have a different *number* of rows, and of the 32 whose
`javap -p -c -constants` is identical once `#N` and `const__N` are normalised,
nine are pool-only and three have a differing row count -- so **20 close if their
rows are right**, against the 22 the 99% goal needs.
**Three kinds are not one-line moves and the row sequence says so without a
build**: a class wanting two rows on two lines out of one form we emit on one
(`java/io$escaped_utf8_urlstring__GT_str` `15:44` and `29:45`, `main$repl`
`745:458` and `758,761:459`, and the whole doubled-pc family); a class wanting a
row *before* a row already emitted (`core$generate_interface` `575:695` then
`589:694`, which closes exactly when the `dotimes` inverse fires at
`genclass.clj:694`; `core$slurp` `38,44:7146` then `69,85:7145`); and a `^tag`
carried up with a moved prefix, which `MetaReader` then reads as the decorated
form's own line. `doc/tables/2026-09-13-two-of-three-at-49.md` has the per-class
table.

**The line-row tranche was proved by hand edit at 44 and three of it closed,
`44 -> 41`, 98.49%.** Twenty of the 44 close on `LineNumberTable` rows alone
(28 `LINESONLY`, less 8 with no wrong row and 3 with a different row count);
relaying each one's form out to the reference's own line structure without
changing a token and AOT-compiling once says **six of the twenty close on line
moves alone**. Three of the six are one loop's guard being too narrow: the
nesting lowering in `CloiureWriter.Fn.cuts` demanded the cut's position be a
literal `(`, and a collection literal (26 decisions) and a `^tag `-prefixed form
(9) are the two shapes it missed; a reader-macro prefix is the third and is
**refused at 1 gained against 4 lost**, because lowering a syntax quote exposes
a `~@(for …)` whose head has no cut. `main$ex_str` wanted a different rule: a
`case` test keyword and a string literal have no bytecode of their own in the
arm, so `lineAt` on them is a next-row artefact, and lowering such a cut to the
line of the parenthesised form it introduces is 19 decisions and closes it.
**Taking the keyword without the string beside it reads `42 -> 42` with the tree
changed** -- metric-neutral, not inert, and half a rule.
`doc/tables/2026-09-13-line-tranche-at-44.md` has the per-class table, the
write-offs and what decides each.

**The `CODE` tier was re-censused at 97 and it is not finished.** The 39 classes
that are not `LINESONLY` are `META` 4 (402 of the 547 delta), the binding-scope
clear cluster 9 (88, of which `core$generate_class` is 47), other 3 (49), a
constant count crossing a push width 3 (8), order-only 6, `const__N`
renumbering 8 and pool index order 6 -- so **fourteen of the 39 have identical
instructions once the pool is normalised** and the reachable mass is **98 across
20 classes**. `doc/tables/2026-09-08-code-tier-39.md` has the per-class table and
the macro-expansion inventory. **That inventory is not a target list**: scored at
the seam, `binding` is 56 byte-identical classes carrying 151 sites against 6
differing carrying 30, and the reference bytecode of the 97 carries `LazySeq` in
**0** of them, `Delay` in 0, `future-call` in 1 and `StringWriter` in 2 -- so the
macros with the largest call-count deficits touch none of the differing
population. A call-count deficit measures how much of the library we emit
expanded, not how many classes would close; `doc/DEAD-ENDS.md` has it. The paragraph below is the reading at 124 and is kept as
history.

**The `CODE` tier is finished, with a ledger.** Two write-offs carry **85.2% of
its 1635 mass** -- `core$generate_class` 875 and `core__init` 518 -- and three
more `META` `__init` classes take the reachable mass to **126 across 29
classes**. **22 of the 34 carry no mass at all**, and `mass.py` and `cljone.sh`
read `delta 0` for every one, so this tier is read with `cmp` and
`javap -p -c -constants` with `#N` and `const__N` normalised away. Of those 22,
**twelve dissolve**: eight are pool renumbering with a stripped delta of **0**,
two are a reader `:line` *value* on a lifted quoted collection -- the line front
seen from inside `CODE` -- and two are the navigator clear, priced. The ten that
remain are three in the `sunk`/`CLEAR`/`NILPOP` cluster, the constant-ordering
question below, a `condp` that is not resugared at `pretty_writer.clj:131`, and
two ordering questions left unexplained.

**The constant-ordering question is closed at 1822 to 11.** Eight pool
renumberings plus three declaration orders looked like one cause -- the order our
emitted text mentions its constants -- and only five are an order or identity
difference at all: `const__N` counts every constant the analyser registers,
lifted or not, so a different *number* of registrations elsewhere renumbers the
rest. `core$with_open` is the worked case and it is **its own only witness**:
`core.clj:3852` writes `(= (count bindings) 0)` and we emit
`(zero? (count bindings))` with **byte-identical instructions**, the analyser
registering the literal `0` in one form and nothing in the other, so two
constants swap and that swap is the whole delta. The comparison resugar fires at
138 sites in 16 files and already matches the source at the aggregate --
`(zero? …)` 34 emitted against 34 written -- so no wholesale flip exists, and the
population behind those sites is **1913 classes, 91 differing, 1822
byte-identical and at risk**. Its sibling carries the same bound: `(== …)` 45
emitted against 11 written, `(= …)` 207 against 254.

**The line tier has no concentration left by form, measured at 97.** All 176
reference-only rows attributed to the top-level form containing their reference
line: **46 forms hold the 58 classes and 42 of the 46 hold exactly one**, the
largest being `genclass.clj:135`'s `generate-class` at 27 rows in 3 classes, and
**46 of the 58 classes carry four rows or fewer**. `defdirectives` was one form
with 130 rows and 30 classes; nothing of that shape remains, so the front's
remaining classes are about forty single-form questions and the only route
larger than that is a mechanism reaching many forms at once --
`doc/tables/2026-09-08-line-tier-concentration.md`. The paragraph below is the
reading at an earlier base and is kept as history.

**The line tier is characterised the same way.** Netting the write-offs leaves
**52 classes and 316 rows**, and over the 92 distinct wanted lines the split is
**52 the arbitration ceiling, 22 the deficit key -- both closed with measurements
behind them -- and 15 reachable in 11 classes**. Those fifteen are four
mechanisms: ten resugar orphans, three ambiguous short keys, two a neighbouring
cut, and the rest with no row or no placement at all. `doc/tables/` carries the
per-class tables and `doc/DEAD-ENDS.md` what each cost.

**A class closes only when every wrong row is right, and the popped binding is
the proof.** `pprint$base_str` needed **five** pieces -- the scan anchor, a
`keepArm` gate so an arm whose value is bound keeps it, undiscarded arms, a
`(let [name stmt] rest)` return at the statement-sequence join, and `bareRead`
-- and **four separate gates read `90 -> 90` on the way**, none of them wrong.
The last piece overturned the plan: `clearedRead` is the wrong shape there,
because instrumenting `value()` gives `st=BasicBlockStatement 93-94 exprents=0`
-- **the read is gone before the emitter runs** -- so `bareRead` recovers a lone
`aload N` from the instruction sequence the way `clearedRead` recovers the
three-instruction clearing shape.

**Heads are a symptom partition and reading the source per class has collapsed
one three times.** Six groups became three mechanisms at 96, eight became four at 94, and
at 84 the LINES tail's **seventeen distinct heads become five mechanisms**, the
largest holding **seven** classes: the form's head left at the end of the
previous line, because a cut fired for a *sub-form* at line N while the form
itself has no placement there -- `pprint$fn__26` emits `… (and` at the end of
1368 and `(:at params) (:colon params))` on 1369. **That is the `cond`-line
rule's question asked of every form**: a form with no placement of its own,
whose sub-form is cut to line N, belongs on N.
`doc/tables/2026-09-09-lines-tail-19.md` has the per-class table; two of the
five groups are closed by earlier measurement and only six of the nineteen
classes are one-of-a-kind.

**A flag that predicates on identity does not survive a rebuild that changes
identity.** The orphaning-rewrite family produced six rules by asking whether a
node is rebuilt or consumed, always about a *span*; `CloiureSugar.carry` copies
`split` and `join` on the same terms, and `split` says *this binding opens a
scope of its own* -- a fact about **which binding** it is. `folded` rebuilds a
`let` around a different symbol and carried it, which kept
`(let [gmap … defaults_as] (let [_ …] …))` from becoming the one `let` the
source writes. The evidence that the flag was wrong rather than inconvenient:
`SPLITS` simulated over the reference table gives **15 pairs and none mentions
`_`**, while `MERGES` has `defaults_as _` among 48 -- **the two sets agree and
the flag disagrees with both**. Refusing the carry when the bound symbols differ
is `87 -> 84`, 3 gained and 0 lost. `join` is copied on the same terms and is
the next thing to check.

**The `CODE` tier is 34 classes and about thirteen of them are reachable.**
Censused at 80: **14 POOL** -- identical once `#N` and `const__N` are normalised,
so downstream of what the emitted text mentions and in what order -- **14 INSN**,
of which six are `__init` classes carrying 408 of the 530 opcode delta and
`core__init` alone 288 (the `META` write-off), and **6 ORDER/NAME**, the
zero-mass family both `cljone.sh` and `mass.py` are blind to. With the `__init`
classes and `generate_class` removed the residue is **seven classes and 75
opcodes**. So `CODE` being 42% of the front overstates it, and the two write-off
`__init` classes hold more wrong rows between them than the whole `LINES` tier.
`doc/tables/2026-09-09-code-tier-34.md` has the table.

**The `let` extent behind `doseq`'s duplicated body is closed, `80 -> 79`.**
`CloiureBody.peeled` decides how far a `let` extends and gave two different
answers for the two copies `doseq` emits of one body, which made the inverse
refuse at `alike` and left both copies in the output -- 15 `(. gen newLabel)`
occurrences against 11 recorded lines in the one text all of `generate-class`'s
nested fns render into, so `hits()` refused the key whole. **The `end` semantics
were printed before anything moved and the comparison turned out to be right**;
three separate offset defects were not. `shorterInTail` was confounded by the
other copy's identically-named locals, since the walking copy sits later in the
method and every local of the chunked copy therefore "ends before mine" -- it
now requires `u.getEnd() > lv.getStart()`, because **a local whose scope closed
before this binding even opened cannot be one the tail is inside**. `contAt` is
keyed on the rendered tail text and was filled with `putIfAbsent`, so the two
copies shared one entry and one passed by accident while the other failed; it
keeps every offset now. And the residue was the discarded `nil`:
`4308: aconst_null  4309: pop  4310: aload 75`, with the chunked copy identical
at 2798/2800, so the tail's first real instruction is at exactly `lv.getEnd()`
and `outside` accepts that exact `nilPop` gap. **1 gained, 0 lost**;
`emit_get_var__1` closes, `emit_forwarding_method__1` goes 42 wrong rows to 6,
and `core$generate_class` halves its javap delta from 5243 lines to 2568 while
staying a write-off -- **a write-off says a class cannot be closed, not that its
defects cannot cost other classes.**

**A map keyed on rendered emitted text is unsound wherever one body can render
twice, and the audit is done.** `doseq` emits its body in both arms, `case`
duplicates an arm per key, and `ifCore` renders a continuation into each arm, so
one source form is rendered several times inside one method's text; a map from
that text to a per-occurrence fact then has one entry for several answers. Three
instances were found the expensive way -- `seconds` read live rather than from
the snapshot, `hits()`'s `at == text.lastIndexOf(key)` uniqueness test, and
`contAt` with `putIfAbsent`. **Most of the family already fails safe**: `SPANS`
and `ROWS` go through `note()`, which writes `{-1, -1}` when two writes
disagree, so the cost is a lost span and never a wrong one; `UNBOUND` collapses
to `"_"`; `EXACT`, `PINNED`, `SPLITS` and `MERGES` carry membership; `COLUMN` is
keyed on `line + " " + text`, which the line disambiguates; `operatorEnds` is
multi-valued. **Five are exposed and none has a symptom yet** -- `letPairs` and
`letOpens`, keyed on `name + " " + body` with `put` so the *last* write wins,
and `letSlots`, `letStarts` and `letEnds`, keyed on the bare binding name, which
shadowing collides even with no duplication.
`doc/tables/2026-09-09-text-keyed-maps.md` has the table and the fix pattern:
give the map every answer and let the reader choose by the fact it already has,
which is what `contAt` became in five lines.

**The five were then counted and the symptom arrived in a sixth the audit had
called safe, `62 -> 61`.** One instrumented module decompile, printing at every
`put` and every read: counting key strings rather than writes, `letStarts` has
**161 disagreeing keys of 665 colliding and 134 read while already
disagreeing**, `letSlots` 157 and 38, `letEnds` 98 and 70, `letOpens` 50 and
**1**, `letPairs` 49 and 30 -- so all five are genuinely reached and none reads
clean, and they stay documented rather than fixed. **The defect was in
`PLACED`/`SECOND`, which is "by design" only where the reader disambiguates**:
`record()` promotes a colliding key to `SECOND` and `hits()` pairs each recorded
line with an occurrence, and `CloiureSugar.earliest` -- the other reader with an
occurrence to pair with -- did not. `core_proxy.clj`'s `gen-bridge` and
`gen-method` render into one text, so `(count ptypes)` carries `places=77` with
`seconds=[77, 110]`, and `rekey`'s `folded` branch handed the `dotimes` of
`gen-method` the *other* body's 77. `ranked` gives it the line of its own
occurrence rank: **146 sites, 1 emitted file moved, 0 byte-identical classes**,
because 145 of the 146 are bare atoms whose disambiguated line never becomes a
folded form's earliest position. `doc/tables/2026-09-09-text-keyed-maps-census.md`.

**Group 3 re-derived at 79 is three kinds, not two, and the largest is neither
of them.** All fourteen classes where the form's head is left at the end of the
previous line still differ. A print inside `hits()` tagging every `places` entry
`ok`, `dup`, `bnd` or `skp`, joined on the **wanted line number** rather than on
text: **7 accepted by `hits()` and lost after it**, 3 refused as a duplicate, 4
with no placement for the form at all -- **and the first count is 5, not 7,
because that criterion was too weak**: it asked whether *any* key carried the
wanted line rather than whether the **form's own** key did, and
`pprint$pretty_character` and `pprint$inc_s` fail the stricter test, so the
kinds are **5, 3 and 6**. `pll_mod_body$inner__1` is the first kind
in one file -- the key is the whole `(condp = (first form) …)`, tagged `ok` at
376, and the emitted text still reads `… (condp = (first form) ` at the end of
374 with 375 blank -- so a cut for 376 fired and it was not the one that moves
the form's head. **No rule about recording, keying or arbitrating placements can
reach those seven**, and the print at `cuts()`'s three drop categories says why:
**none of them fires**. The cut is not dropped, its **line is lowered** --
`CUTX low from=376 to=374` on `(condp = (first form) …)` -- by the loop in
`CloiureWriter.Fn.cuts` that gives an outer cut the lowest line of the cuts
nested inside it. That loop is the `cond` rule of `d3673f37` generalised, right
when the outer form has no line of its own and wrong when it has one; its guard
is `outer[2] != 1 && outer[3] != 1`, and these forms are not marked exact
because `rekey` adds a rewritten form to `EXACT` only under `f.cond`. **Sized
module-wide it is 97 lowerings**, 29 by one line and 20 by two, so a narrowing
is small enough to score by gating a candidate.
`doc/tables/2026-09-09-the-seven-lowered.md` has both candidates and what each
disturbs -- widening `EXACT` moves the `firm` walk, the `live`/floor pass and
the arbitration study's `hard` signal, 93.2% against 66.0%.

**The loop now leaves a resugared choice form alone, `79 -> 78`, and the wider
version was measured and refused.** A call's row sits on its `invoke`, emitted
after its arguments, so its recorded line is an over-estimate and lowering it is
right; a special form's row is its own. Excluding every `UNSUNK` head on that
reasoning changes **26 of the 97** and gates at 80 -- **1 gained, 2 lost** --
because `core.clj:7376`'s `(if (or …) …)` is an `if` whose lowering is right
while `core_proxy.clj:231`'s is an `if` whose lowering is wrong. **Eleven `if`
lowerings and at least one of each, so the head does not decide it.** What pays
is one head test narrower: `cond`, `condp`, `cond->`, `case` and `case*` are
forms the **resugarer builds**, whose line is a decision already made from
evidence -- `cond` sets `out.line` from the `if`s it absorbs -- so the loop must
not overwrite it. That changes **one** of the 97 and closes
`pprint$pll_mod_body$inner__1`, 1 gained and 0 lost.

**The six left of the seven were then read per class, and the block does not
collapse: six classes, five mechanisms.**
`doc/tables/2026-09-09-the-six-per-class.md`. **The grouping criterion that
produced "seven accepted by `hits()`" was too weak** -- it asked whether *any*
key carried the wanted line, not whether the **form's own** key did. At
`cl_format.clj:497` the keys accepted are `32`, `64`, `"Control-"`,
`(+ base_char 64)`, `(char (+ base_char 64))` and
`(str "Control-" (char (+ base_char 64)))` -- every part of the clause except its
test `(< base-char 32)`, which is where the row is -- so `pprint$pretty_character`
and `pprint$inc_s` are "the clause test has no placement" and belong with the
macro-inverse kind. The two proxy classes need **two** decisions, the nesting
loop and then `CUTX floor line=231 floor=230`; `core$fn__82$fn__1` is discarded
wholesale by `settled()`, which raises the floor to 7265 and takes the whole low
half of the form with it; and `instant$validated$fn__1`'s key carries **151** in
its own body's `places`, the earlier 152 having come from a per-unit run in
which a *different* body's snapshot held it -- **a `places` reading has to be
taken from the body that renders the class.** **The predicate search over the 97
has now failed six times** -- `host == from`, `host == to`, `prev == to`,
`col > 0`, the head, and `settled()`'s suffix rule -- so **collapsing is a
property of the population, not of the method**, which is the opposite of what
the same reading did at 96, 94 and 84. **Reading per class and grouping by
mechanism is therefore a diagnostic that also reports whether a block exists at
all: a population that refuses to collapse is telling you it is a tail.**

**The front re-partitioned at 78: `CODE` 20, `LINES` 48, `ATTR` 10**, under the
convention that `CODE` means the instructions differ once `#N` and `const__N`
are normalised -- directly comparable to 14 `INSN` + 6 `ORDER/NAME` at 80.
`doc/tables/2026-09-09-front-at-78.md`. **The line tier is 62% of the front and
it is a tail**: 48 classes, 310 wrong rows, the largest holding 44, and
**sixteen classes at one placement or less**. **Nine of `CODE`'s twenty carry no
wrong rows at all**, five of them `__init` classes, and its mass halved on the
`doseq` round -- `core$generate_class` 863 wrong rows to 166 and 5243 javap
lines to 2568, still a write-off.

**The `CODE` tier's eleven with rows do collapse: nine live classes, four
mechanisms, largest five.** Netting `core__init` (502 rows) and
`core$generate_class` (166), the block is the binding-scope clearing cluster and
`cdelta.py` sizes it exactly -- **`5 classes, extra 2, missing 5, net -3`**,
seven decisions in all, against `60 classes, extra 114, missing 67` when the
family was first partitioned and `38, 112, 15` after the 2026-09-06 rule. The
four singles are each closed or priced: `core$fn__82` is the reader's own
`:line`/`:column` written back over a `def`'s metadata (`sipush 7263` against
our 7248, `iconst_3` against `sipush 769`), so it wants the `def` physically at
line 7263 **column 3** -- the column tax from inside;
`reflect/AsmReflector$fn__6` and `core$with_open` are `const__N` declaration
order, closed at 1822 to 11; and `main$repl` is two instructions of Clojure's
dead `nop; nop; athrow` tail arranged differently. **`core/Vec` needs three
things** -- a clearing store, an evaluation order where the reference reads `am`
and we read `cnt`, and **method order** (`reversed()` at a different index; both
builds declare it once and carry the same twenty interfaces, so an earlier
reading of "an extra method" was wrong) -- so the block is four classes a
clearing rule could close and one it could only improve.
`doc/tables/2026-09-09-code-tier-eleven.md`.

**The last group larger than one is four singles.** "The form's head left at the
end of the previous line" is a symptom label; probed, its four classes are four
mechanisms, three already closed elsewhere. `core$_cache_protocol_fn`'s
**placement itself is 598** where the reference wants 599 and nothing carries
599 -- the `lineAt`/`insideArm` inheritance, closed by census at 677 decisions
worth two. `pprint$capitalize_word_writer$fn__3` reads
`HITK dup line=1149 key=(char x)`, the only key at the line and refused by the
uniqueness test. `pprint$pprint_cond$fn__1` reads
`CUTX emitskip line=333 at=335`, a cut that exists with the cursor already past
it -- one of the **2130 genuinely lost**, 13.6% of the skipped.
`main$repl$fn__2` is the free-no-op carve-out. **And the change the carve-out
suggests cannot pay**: firing a class-form's cut when the cursor is already on
its line reaches only `main$repl$fn__2`, and there the cut's line is 416 with
the cursor on 416, so firing emits a newline and lands `(fn []` on 417 -- the
line the class already records. The class wants the whole form **on** 416, which
is a cut *suppressed*, not one fired. Refused in one probe run without a build;
`doc/DEAD-ENDS.md`. **So every population on the front has now been read per
class and nothing above size one is left unpriced.** **Two of the four singles
were then taken, one run each, and both fall to already-closed channels.**
`pprint$capitalize_word_writer$fn__3` is **not** the duplicate-key channel:
`CHX record line=1149 had=null sec=null` twice and `CHX hits all=null
place=1149` -- `cl_format.clj` writes `(char x)` at 1149, 1150 and 1152, our
text carries three occurrences, and `record()` fires twice with **both carrying
1149**, so it never promotes to `SECOND` and `hits()` demands uniqueness. Even a
perfect `seconds` of `{1149}` is refused: `spots 3`, `all 1`, `skip 2`, guard
`4 <= 3`. It is the "placement never happened" channel -- the third group label
corrected in this stretch -- **and the recording path is not starved**: a print
at `record`'s entry for every line in 1148-1153 shows the caller *does* compute
1150 and 1152 and offers them for the **enclosing** calls,
`(java.lang.Character/toUpperCase (char x))` and
`(java.lang.Character/isWhitespace (char x))`, together with the atoms `x`, `c`,
`mod_c`, `writer` and `last_was_whitespace?`. The inner `(char x)` at those two
sites is never offered at all. So there is no lost offer and this is not the
shape that produced the `seconds` and `contAt` rules; a nested argument whose
enclosing call carries the row is simply not placed separately. **What the class
actually wants is the `split`/`merge` question**: the row at 1149 belongs to
`(let [c (char x)] …)` and our text merges the two source `let`s into one
vector, putting it at the end of 1146. **The narrow guard for that is inert and
its premise was wrong**: instrumented at the `MERGES` loop, `SPLITS` and
`MERGES` are **disjoint over all 719 merged pairs** of `cl_format.clj`
(`BOTHX 0`, `ONLYM 719`), and `c mod_c` is not in `MERGES` at all -- the two
source `let`s are flattened by the sugar's own `let`-folding rather than by that
machinery. **And the narrow `set!` reading for `core$_cache_protocol_fn` prices
at 1 to gain against 44 at risk**: the emitted tree carries 45 `set!` sites
across 25 files, exactly as many as the library writes, and one is in a
differing class -- the `insideArm` census's arithmetic again, which was 594 of
677 sites in byte-identical classes for two classes gained. **The whole remaining front was then screened in one pass with no build**, by
counting each macro's sites in the library against the emitted tree and
splitting the small deficits per file --
`doc/tables/2026-09-09-macro-deficit-screen.md`. Nine forms are the general
family (`when` 241, `->` 60, `binding` 48, `lazy-seq` 42, `when-not` 37,
`if-not` 18, `doto` 13, `with-out-str` 9, `->>` 8); `with-open`'s deficit of 2
is **population 0**, both missing sites being inside macro *definitions* and
syntax-quoted rather than expanded. **And a macro deficit and a `loop` surplus are the same measurement**, which
gives a second and cheaper way to find an unrecovered expansion than counting
call sites: `loop` is the one form we emit *more* of than the library writes,
133 against 131, and every file's surplus matches its deficits one for one.

**Exactly one third-kind candidate exists:
`dotimes` in `genclass.clj`, 6 sites and 0 recovered** against 14 of 21
recovered elsewhere -- two in `emit-forwarding-method`, three in
`generate-class`'s body, one in `add-annotations`, so
`core$generate_class$emit_forwarding_method__1` (differing),
`core$generate_class` (write-off) and `core$add_annotations` (byte-identical,
the one at risk). **And it would close the class it reaches**: that class's three
remaining wrong rows are exactly those two sites -- `ref 220: 269` against our
221, `ref 241: 521, 575` against our 239 and 243. **1 to gain, 1 at risk** -- **and it landed, `77 -> 76`**. The
guard is `autoNamed`, which demands a `__auto__` local's name end with
`__auto__` exactly: the suffix is a **per-emitted-class counter**, and
`core$generate_class` binds six `dotimes` counters so the table names them
`n__2__auto__1` through `n__2__auto__6` -- `DTY avail=true named=false long=true
bound=n__2__auto__1`, ten refusals module-wide. `autoCounted` accepts a trailing
counter at the `dotimes` call site only. **Widening `autoNamed` itself for all
six of its stems was measured first and refused at 1 gained, 4 lost**, breaking
`pprint$unzip_map` and its three nested `iter__2__auto__N` classes. **And the
emitted text hides the cause**: `deauto` strips the counter *after* the sugar has
refused, so the tree shows `n__2__auto__` with no trace of the name that caused
it -- **a name read off the emitted text is the name after `deauto`, not the name
the sugar saw**. Its
cross-check is `loop`, **the one form we emit more of than the library writes**,
133 against 131, with `genclass.clj` alone **+6** -- exactly the six `dotimes` it
fails to recover, one for one. **Re-screened after the rule, the cross-check held
exactly**: `dotimes` went 7 to 2 and `loop` emitted 133 to 128, five against
five. Of the two left, `genclass.clj:694` is in the byte-identical
`core$add_annotations` and is a different shape again --
`(let [n__2__auto__ …] (do (loop …) (.visitEnd …)))`, the `peeled` extent
question -- so it is left alone; `repl.clj:160` is in `repl$source_fn` and its
`if` carries **the continuation in the else arm** instead of `nil`. Accepting
that is **one site in the library** and it lands the source's own shape:
`differing=` does not move, **76 to 76 with 0 gained and 0 lost**, while
`repl$source_fn` goes 12 wrong rows to 4 and 285 javap lines to 187 and the
`dotimes` deficit falls to 1. **That is metric-neutral and not inert**, which is
the distinction the atom-lift guard failed -- there the emitted tree was
byte-identical. **The cross-check now points at `for`**: `loop`'s remaining
surpluses, `core_proxy.clj` +3 and `utilities.clj` +4, match those files' `for`
deficits at two loops per `for`. **And it paid, `76 -> 74`.** Screened first,
the population splits at two different guards: `utilities.clj`'s two --
`pprint$unzip_map` and its three nested classes, all byte-identical -- refuse at
guard 1 on the `__auto__` **counter**, the relaxation already measured at 1 for
4, while `core_proxy.clj:230` refuses at guard **2** with no counter, so the two
questions are separable and only the second is payable. Guard 2 wants the `let`
body to be the bare call and the print names the shape --
`FC2 bound=iter__1__auto__ kids=3 body=(into1 {} (iter__1__auto__ interfaces))`
-- because the source writes the `for` as an **argument** to `into1` and the
emitter wraps the whole call in its `let`. `wrapped` finds the single
`(iter__N__auto__ coll)` among the host's arguments and the rewrite puts the
`for` back in that slot: **2 gained, 0 lost**, `for` deficit 4 to 3, `loop`
emitted 127 to 124 -- **three loops for one two-group `for`**, so a deficit and a
surplus are the same measurement at 1:1 for `dotimes` and 3:1 here -- **the
constant depends on the macro's nesting, so a surplus of three no longer implies
three unrecovered forms.**

**And the three `for` deficits left are two closed and one miscounted.**
`cl_format.clj`'s is a **comment** -- `;;; the argument list as well (for 'V'
and '#' parameter types)` -- so the screen counts prose and a form name in a
comment or docstring inflates the source side. `utilities.clj`'s two are closed
and **the counter is not the discriminator**: `autoCounted` at `forComp`'s stem
alone gates at **78 from 74, 0 gained and 4 lost**, and the emitted text is the
library's own -- `([m] [(into {} (for [[k [v1 v2]] m] [k v1])) (into {} (for [[k
[v1 v2]] m] [k v2]))])` against the source's identical two lines.
`pprint$unzip_map`'s javap output is identical **including pool indices** and its
whole difference is two rows, `line 59: 40` and `59: 46` against our 58, because
the source writes the two `for`s on separate lines and we write them on one.
**Correct source, wrong lines -- the `{}`-for-`EMPTY` shape**, closed on the same
terms. **That is the second family this stretch that turned out to be correct
emission at the wrong line rather than a missing inverse**, and both were caught
by reading the emitted text against the source rather than by a measure.

**Re-run with comments and string literals stripped from both sides, the screen
is exhausted.** Four counts move -- `for` 3 to 2, `doseq` 2 to 1, `loop` 4 to 7,
and `when-let` 6 to **8**, that one *up* because the **emitted** side carried the
comment hits -- so **every deficit is an upper bound rather than a count**. Two
further classes of miscount the stripper does not reach, both found per site:
**`#_`-discarded forms** (ten in the library, including two whole `#_(defn …)`
in `core.clj` and the block at `repl.clj:109` holding a `when-let` and a `doseq`
that no class file records) and **syntax-quoted `defmacro` bodies** (`core.clj`
carries 200 `` `( `` forms; `if-some`'s only missing site is
`` `(if-some ~bindings ~then nil) `` inside `when-some`'s own definition).
**And the cross-check has no reach left**: only `utilities.clj` (+4, closed) and
`genclass.clj` (+1, byte-identical) carry a `loop` surplus, and the instrument is
**silent by construction** for `cond`, `condp`, `case`, `if-let`, `when-let` and
`if-some`, whose expansions contain no `loop`. The last two real sites it can
name -- `core.clj:7985`'s `when-some` and `:7996`'s `if-some`, inside
`(defn iteration …)`'s `reify` -- are in **byte-identical** classes. **The screen
found five of the last six rules and has produced its last.**

**Back on the `LINES` tier, re-derived at 74 -- 44 classes, 292 rows -- the
largest mechanism with more than one class is the `cond` guard-B refusal, and it
landed at `74 -> 73`.** `CloiureSugar.cond` walks a chain of `if`s and refused
whenever the next read a placement **below** the current, `lineOf(rest, places)
< line`. Censused module-wide that is **19 refusals in about seven chains** --
`CBX line=74 rest=72`, `line=1853 rest=1851`, `line=1795 rest=1787`,
`line=1643 rest=1639`, `line=271 rest=269` -- gaps of one or two lines, one
refusal per level, and the count matches the `cond` deficit of 7. **It
contradicted the rule's own premise**: `cond` carries `low`, sets
`out.line = low`, and the made-cond branch already lowers it, so the plain `if`
branch now lowers `low` and continues. **1 gained, 0 lost**:
`pprint$collect_clauses$fn__1` closes, `pprint$translate_param` goes 10 wrong
rows to 2, `pprint$rtrim` 6 to 2, `pprint$compile_format$fn__1` 6 to 4, and
`pprint$format_logical_block` is untouched, which is right -- it is the
two-clause gate and is refused separately.

**And the three residues it left are one mechanism: a pc carrying two
`LineNumberTable` rows.** `pprint$rtrim`'s reference reads `line 72: 49` **and**
`line 73: 49` -- the `cond` form's own line and its first clause's, two
expressions beginning at one offset -- and we emit 72 twice, so the clause's row
comes out one low and every clause after it shifts. `translate_param` (1640
against 1639) and `compile_format$fn__1` (1852 and 1853 against 1851 and 1852)
are the same. **`lineAt` already keeps the later row at a pc**, so the second
line is available; what is missing is the **line break** that would let the
clause occupy it, and only a cut can make one.
**Sized over the front: 26 of the 73 differing classes carry a doubled pc, 67 in
all** -- more than a third of what is left, and a mechanism no partition had
named, because every earlier read asked which line a row wants and never how
many rows one offset carries. **It is not a one-round fix**: the inner form's cut
competes with the enclosing form's at the same position, which is
`preferred-line-length` showing through again -- the same root as the
`{}`-for-`EMPTY` write-off and `unzip_map`'s two `for`s.

**Scored, it is nine classes to gain against the family's own population.** Nine
would close outright, every wrong pc in them being a doubled one --
`format_logical_block` 4, `reducers$cat`, `compile_format$fn__1` and
`pretty_character` 2 each, `array_map`, `with_open`, `inc_s`, `rtrim` and
`translate_param` 1 each -- and **seven of the nine are `cond` forms**. But over
the whole AOT half, **26 differing classes carry 67 doubled pcs of which we get
33 wrong, while 393 matching classes carry 432 and we get every one right** --
447 was an instrument artifact, `javap` batched and split on `Compiled from `,
which merges every class that carries no `SourceFile` into its predecessor and
collides their `(method, pc)` keys. We already reproduce **93%** of doubled pcs,
so a cut conditioned on that fact alone touches 465 decisions to fix 33 -- the
`set!` reading's arithmetic at a larger scale, refused on the same terms.

**And what supplies the break at the 432 is four pins, not 432 accidents.**
Joined against the emitted text at both recorded lines, 289 of them are an
**arity** opening below a `defn` head, 59 a **fn body**, 35 a **spec method**
and 5 a **`#()` host** -- **388 of 432, 90%, one of four pins**, and all four are
the same mechanism: the emitter pins the sub-form as a whole and takes its line
from the class file's own row, `bodyLine`/`formLine`/`CloiureForms.specs`/the
arity pin. **The second line is read out of the class file rather than competed
for at a position**, which is why it is never lost. Only **15** of the 432 are a
choice clause, the mechanism the 33 need. **The 33 have no pin available**: 27 of
them are a `cond`/`if` clause test, an expression inside one method body with no
class-file anchor of its own, and the other six are the outer row missing
(`format_logical_block` 4, `find_doc` 1) or both rows elsewhere. **And the break
does happen there, one form too late** -- `rtrim` emits `(cond (neg? n)` then
`""`, `translate_param` `(cond (zero?` then `(.length ^String p)) nil`,
`pretty_character` `(< base_char` then `32) (str "Control-" …)` -- because the
cut carrying the wanted line fires at the earliest key holding it, which is a
form nested *inside* the test or the clause's *result*, the test itself having no
placement. So the population is **not** closed and the candidate is not a cut
condition: it is a **fifth pin**, `CloiureSugar.cond` pinning each clause at its
own line the way the arity pin supplies 289 of the 432. Sized without a build,
**88 `(cond` occurrences in the emitted tree, 54 with the first clause on the
head's own line**; the matching/differing split of those 54 is the number to take
before writing anything.
`doc/tables/2026-09-09-doubled-pc-break.md`.

**The fifth pin landed, `73 -> 68`, the largest single round of this stretch.**
Scored first, as the four refusals before it were: **55 `(cond` occurrences in
the emitted tree carry the first clause on the head's own line**, and joined to
the classes they render into that is **34 byte-identical against 21 differing**
-- which alone would have been refused. The join that decided it is the second
one: of the 34 byte-identical, **31 carry no second row at that line at all**
(one of the other three is a `(cond)` inside a docstring, which the regex counts
as a form -- the macro screen's own miscount), and of the 21 differing, **12
carry a doubled pc we get wrong**. A byte-identical class whose text puts the
clause on the head's line puts it there *because the source does*, so the clause
and the head share a placement and a placement-driven pin cannot fire: the live
population is **12 to gain against 2 at risk**, which is the arity pin's shape
and not the general family's. **And the pin had to be driven by the right line,
which is not the clause's own placement.** A print over the `cond` walk says the
first clause's test has **no placement at all** -- `tl=-1` on `(neg? n)`,
`(< base_char 32)`, `(neg? i)`, `(zero? (.length ^String p))`, `(neg? tilde)` --
while every *later* clause has one, because a later clause starts at its own pc
and the first starts at the `cond`'s. What carries it is the **level's own `if`
line**, which the walk already computes for `low`: `CLAUSEX low=72 line=73
key=(neg? n)`, `low=1639 line=1640 key=(zero? (.length ^String p))`,
`low=1851 line=1852 key=(neg? tilde)`. So the rule is four lines --
keep each clause's level line beside it, and after the guards
`places.putIfAbsent(clause text, level line)` for every clause whose level line
is **below** none and strictly above the form's own `low`. **5 gained, 0 lost**:
`pprint$rtrim`, `pprint$inc_s`, `pprint$compile_format$fn__1`,
`pprint$pretty_character` and `core/reducers$cat` close. The emitted tree is
**token-identical to master's in all 45 files** -- the change is line breaks and
nothing else -- placeholders 0, reflective sites 37 against 37, 2718 classes with
none renamed. Of the nine the scoring named, `pprint$translate_param` is now
`const__N` renumbering alone, the cause closed at 1822 to 11, and
`core$array_map`, `core$with_open` and `pprint$format_logical_block` want the
three shapes that are not a clause test: an arity row, a `const__N` order and the
**outer** row of the pair.

**The front re-derived at 68 as the pin question: `CODE` 20, `LINES` 48, and the
"told" half is six classes.** `doc/tables/2026-09-09-front-at-68.md`. Rows counted
as a **multiset per method** are 580 reference rows we do not emit against 559 we
emit that the reference has not. Asked which of the 68 want a line the class file
*states* -- a `pc 0` row, the form's own -- the answer is **6 classes and 11
rows**, and two of the six would close outright. **Neither is a pin question.**
`core$drop_while$fn__1$fn__1`, the lead, is **already closed by the arity pin**:
its `2968: 0` is right and its two remaining rows are elsewhere. And
`core$array_map`'s missing `line 4391: 0` is the **`{}`-for-`EMPTY` write-off from
a new side** -- our arity `([] {})` is physically on 4391, so it is not a
placement defect; the reference's body is
`(. cloiure.lang.PersistentArrayMap EMPTY)`, a `StaticFieldExpr` whose `emit`
calls `visitLineNumber`, and a lifted constant emits none. **A row can be missing
because the expression that would have carried it was replaced by one that emits
no line at all**, which is a third way to lose a row beside the placement and the
cut. `main$repl$fn__2` is the free-no-op carve-out, priced and refused.

**The doubled pc after the clause pin is 17 in 6 classes, from 33 in 13**, split
7 outer-row, 6 inner-row, 3 both elsewhere, 1 no rows at all. **The outer row is
one class**: `pprint$format_logical_block` holds 4 of the 7,
`core$condp$emit__1`'s two are an off-by-one rather than a loss
(`ref [6517, 6518] our [6516, 6518]`) and `repl$find_doc`'s one is the closed
`:when` question. It is the **two-clause `cond` gate** -- `(cond a b :else c)`
expands to `(if a b c)` and the sugar refuses at `depth < 2` -- and **what would
decide it is the doubled pc itself**, a written `cond` putting its own line and
its first clause's at one offset where a written `if` puts one row. That fact is
in the class file, visible in `CloiureBody` and not in the sugar, which is the
"a text carries no provenance" wall again.

**And comparing `LineNumberTable` rows through a map keyed on pc collapses a
doubled pc and manufactures mismatches.** The first pass of that census built
`{pc: line}` for our side and reported **21 classes missing a `pc 0` row, 45
rows**; as multisets it is **6 and 11**. `pprint$convert_ratio` carries
`line 652: 0` and `line 653: 0` on both sides, byte for byte, and the map kept
only the 653. Every class with a doubled pc was in the false population.

**`preferred-line-length` was recorded as the cause behind four families and it
is none of them, measured on 2026-09-13.** Three facts retire it. The wrapping
engine is **unreachable** from the Cloiure writer -- `reformatGroup` inserts a
newline only at a `Replacement` registered by `appendPossibleNewline` and
`main/cloiure/` calls it 0 times, so `-pll=60` gives byte-identical `.clj`. The
emitter **already breaks lines**, 16892 intra-form breaks against the source's
17442, **96.8%**, every one a placement cut firing; what the default disables is
the *width*-driven break, for which the class file carries no evidence. And the
missing 3.2% is worth **2 classes and costs 127**: re-laying our own tokens on
the source's own line structure over the 41 forms that host the 54 differing
classes reads `differing=179`, where replacing those forms with the source's own
*text* reads `differing=7`, 47 gained and 0 lost. All 127 losses are line rows
and `SourceDebugExtension` extents, 0 instructions and 0 pool. The
`{}`-for-`EMPTY` pair, the doubled pc and the reader `:column` all still differ
under the oracle layout and all close under the source text -- for `gvec.clj` and
`cloiure/core/server.clj` whole-file, layout is 0 gained and 52 lost against the
text's 3 and 0. So the column of a quoted collection differs because our
**tokens** are a different width, and the doubled pc is not the class file asking
for a second line: the second line was supplied and the pc stayed single.
`doc/tables/2026-09-13-front-at-54-and-the-pll-experiment.md`.

**But the route from 54 to 27 is not token-level either, and the mirror is what
says so.** `lay47` put our tokens on the source's lines -- 2 gained, 127 lost --
and that was read as "the tokens are what matter". Run the other way, **the
source's own tokens on our line structure close exactly one of the 47**:
`differing=158`, 1 gained and **105 lost**. Both directions cost about 115
byte-identical classes, so neither half of the source's text is worth anything
alone and the 47 close on its tokens and its lines together. Censused at the
token level -- 1495 difference blocks over the 41 forms, 12403 over the library's
1760 matched forms, 18 mechanisms -- and joined by reverting one mechanism at a
time out of the source-spliced tree, **the spelling half is necessary for 5 of the
47**: `DOCSTRING` (515 blocks library-wide), `DEFN-PRIVATE` (337) and `HINT-EXTRA`
(1244) re-open **nothing**, `QUALIFY-VAR` (1514) re-opens one class,
`QUALIFY-IMPORT`/`CLASS` one, `EQEQ`+`ZERO-EQ` three. Applied *forward* the only
one with a discriminator -- the `ns` form's own `:import`s, which the `__init`
records -- reads **0 gained, 15 lost**, the column tax at twelve characters.
`Intrinsics` gives `Numbers.equiv(long,long)` and `Util.equiv(long,long)` the
same op pair, so `==` against `=` is not in the class file at all, and **`MUNGE`
is provably inert** -- the `LocalVariableTable` carries `pos_arg` whether the
source writes `pos-arg` or `pos_arg`, 885 blocks and 0 classes. **43 of the 47
have no token mechanism above size seven**, and the largest named macro inverse
in the unnamed residue is `->`.
`doc/tables/2026-09-13-token-census-at-54.md`. Nine more forms have single-figure deficits and
want the same per-class split before any is worth a round.

**Both refusals are
the general family reasserting itself at the narrow scale**, which is what
separates them from the four narrow guards that paid: `borrowed` at one decision
of 97, `condpSunk` at one site of 31, `specLine` at four sites in two classes and
the arity pin at one assembly each had a property true of *its* site and false
elsewhere. And `core$_cache_protocol_fn` is the call row on its
argument seen from the statement side: the reference's `599` sits at **pc 216**,
the `dup_x1` after the arguments and after the `expand_method_impl_cache`
invoke at 213, while the `set!` statement's bytecode starts at **194** where the
last row is 598. A fifth `lineAt` reading against four refused.

**The block was read to its end and does not yield.** The discriminator is the
**back-edge count** and it is in the instruction sequence: a `doseq` gives three
back-edges to the loop head (chunked arm, walking arm, chunk refill) and a
`:when` modifier gives each body arm a second one for the skip path --
`repl$find_doc`'s reference has **5** `goto 90` where ours has 3, and
`test$test_vars$fn__2`, whose `when` is in the body, has 3 on both sides. So the
bytecode does distinguish them, at render time, through `expandData`. **And the
answer cannot reach the consumer**: `CloiureSugar.doseq` works on rendered text,
every channel into it is keyed on text or on names, and the two shapes render to
identical text by construction -- which is the very reason the sugar cannot
decide them. Moving the `doseq` inverse into `CloiureBody` is the only route and
the population is **one source site**, `repl.clj:126`. **And the "mirror was an over-reading" reading
was itself wrong, corrected on 2026-09-13 by printing both builds**:
`pprint$pprint_ns_reference$fn__1`'s reference carries **1** back-edge
(`534: goto 114`) against our **2** (`436`, `538`), so it *is* the `RECURDUP`
mirror. It is not a `doseq` at all -- `dispatch.clj:193` is a plain `loop`/`when`
whose shared `(recur (next args))` we render into both arms. The obvious
widening, `whenArms` at `ifCore`'s two `splitRecur` guards, is **completely
inert**, 0 gained and 0 lost with the trees `diff -rq` identical, so the refusal
is not the null arm; the next probe prints both `StartEndPair`s at that site.
`doc/tables/2026-09-09-front-at-77-final.md` has the whole front with every tier
read to its end.

**And the block is the arm continuation, duplicated or shared -- not a scope
rule.** `repl$find_doc` **shares** a recur the reference duplicates
(`repl.clj:126` writes `(doseq [m ms :when (and …)] …)`, and a `:when` modifier
compiles to a `recur` in each arm with the three missing clearing stores on the
skip path); `pprint$pprint_ns_reference$fn__1` **duplicates** one the reference
shares (`dispatch.clj:193`'s `(loop [args args] (when (seq args) … (recur (next
args))))`); `repl$source_fn` and `pprint$exponential_float` are ±1 each.
**Recovering `:when` in the sugar is nine lines and gates at 79 -- 1 gained, 3
lost.** `test.clj:711`'s `(doseq [v vars] (when … ))` -- a `when` in the **body**
-- and a `:when` **modifier** arrive at the sugar as the same tree, because
`ifCore` renders a continuation into each arm by design, so both read
`(if test (do B (recur …)) (recur …))` and `derecur` collapses both correctly.
**The distinction is destroyed before the sugar runs and the evidence is in the
bytecode** -- the reference for a real `:when` carries clearing stores in the
skip path, which is the `RECURSHARE` column itself -- so deciding it belongs in
`CloiureBody`, where the instruction sequence is still visible; a marker in the
rendered text is forbidden. `doc/DEAD-ENDS.md` has it.

**The sixteen classes at one placement or less are a tail, and the diagnostic
said so.** Sixteen, **six mechanisms, five already closed, largest live group
three** -- against 96, 94 and 84, where the same read collapsed a head partition
into a few mechanisms with the largest holding seven, ten and seven. **This is
the first time the per-class read has returned no block**, which is the second
output the method is now expected to give.
`doc/tables/2026-09-09-sixteen-one-placement.md`. The five closed are the
`EMPTY` pair, the call row on its argument twice, and `->`; three are the head
left on the previous line; **two have no row at all** -- `(aset t i c)` comes out
as `RT/aset` and a static call carries no row where a fn call does; and **four
open late for four different reasons**, which is what settles it: `core$asm_type`
has the placement **accepted** at 664 and a *later* cut splits the binding vector,
`cloiure/zip$up` has **no placement** (only `dup` atom keys at 130),
`core$derive` is the `or` resugar's `let` and `pprint$pprint` is
`with-pretty-writer`'s expansion. **A nested fn's arity is pinned as a whole form now, `78 -> 77`.**
`CloiureBody.closureForms` pinned an arity's *body* and not the arity, so the
arities of a multi-arity closure were assembled with no placement of their own
and landed wherever the fn's head opened; pinning the assembled arity at
`bodyLine(target, entry)` is one call and the analogue of
`CloiureForms.members`'s whole-form pin. `core$some_fn$sp1__1` closes -- its
`([x] (p x))` was emitted on 7679 beside the `fn` head and now opens 7681. **It
does not reach a fn class's own `pc 0` row**: `core$drop_while$fn__1$fn__1`
wants `2968: 0` and gets `2973: 0`, and three of its four methods already read
`2968: 0` with their arities on three different lines. **`main$repl$fn__2` is
not that question at all, and the print says why**: the whole-closure pin at
`formLine(target)` fires, its cut exists at position 414 with line 416, and the
**enclosing** `(if (instance? …)` cut reaches 416 first from position 352 --
`CUTX emitfire line=416 at=414 pos=352` then
`CUTX emitskip line=416 at=416 pos=414` -- so the fn's own cut is
`cut[1] <= out.line` and does nothing, `(fn []` opens at the end of 416, and the
compiler records 417. **That is the documented free-no-op case being not free**:
10308 of 12438 skipped cuts are a sub-form sharing its parent's line, and that
is free only when the sub-form's own line is not what the class file records --
for a `fn` it is. So `main$repl$fn__2` belongs to the head-left group and **the
group that grew when the population widened has collapsed to one**, which puts
the whole of the sixteen under the tail verdict. **The one thing worth carrying forward is a
`fn`'s own opening line** -- `core$drop_while$fn__1$fn__1` puts its `pc 0` row at
`core.clj:2973` where the reference writes `(fn` at 2968 -- because it is the
only mechanism in the sixteen that grows when the population widens, joining
`core$some_fn$sp1__1` and `main$repl$fn__2` at three classes and twelve rows.

**`8:7259h` is the atom lift overwriting a form's own exact row, and the guard
for it is inert.** `cuts()`'s lift raises a host cut to an atom's line when the
host's line equals its *enclosing* form's, reading that as "inherited"; for a
top-level `let` the emitter writes a synthetic `((fn [] …))` wrapper whose line
is **necessarily** the same, so the test is satisfied by construction --
`LIFTX put host=8 was=7248 now=7259` on a key placed correctly at 7248 with
`exact=true`. Guarding it with `!firm.contains(host)` gates at **78 with 0
gained, 0 lost and the emitted tree byte-identical**; not landed.
**And `core$fn__82$fn__1` is not a single decision after all** -- with the lift
refused, `359:7249`, `522:7248`, seven more at 7248 and `953:7264` still break
`rising`, so `settled()` still keeps one cut of thirty-one. "One out-of-order
cut near the front costs thirty" was an over-reading of a sequence skimmed for
its first offender.

**And `settled()`'s suffix is right in aggregate, at 1 gained against 12 lost.**
It keeps the first suffix of a cut list, by line, that is monotone
non-decreasing; on `core.clj:7246` that is **one cut of thirty-one**, because a
hard cut at position 8 -- the form's own `(let [` -- wants 7259 where the form
opens at 7248, so nothing below 7259 survives and the interior comes out on one
line. Replacing the choice with the **longest non-decreasing subsequence**, the
maximal alternative, gives that form the reference's shape exactly and gates at
**89**: `core$fn__82$fn__1` closes and `core$reify__1` through `__8` and
`java/io$fn__20` through `__23` break. **So the cuts it discards are wrong
rather than merely unreachable and its conservatism is load bearing**; the class
it fails wants its placement fixed instead. `doc/DEAD-ENDS.md` has it. **And the bit the
coordinator's rule wants is not available**: `EXACT` is the emitter's own record
of "this line is the form's own row" and it classifies the `condp` as
*inherited*, the 376 having come through `rekey` from the `let` it replaced. The other two kinds are the duplicate-key channel and a
macro-inverse question -- both `dotimes` cases want a form's own row where the
macro records it on the expansion. So the block is three targets of 7, 3 and 4
rather than one of 14, and the "widest risk" warning belongs to the third alone.
`doc/tables/2026-09-09-group-three-at-79.md` has the per-class table.

**The `LINES` tier is 44 classes and 286 wrong rows, and it is ten mechanisms
with three classes carrying a third of the mass.** Censused at 80 by reading the
source per class and then tracing the placement's provenance with a print at the
refusing guard: `doc/tables/2026-09-09-lines-tier-44.md`. **A repeated sibling
key in one `let` binding vector** loses five placements in `genclass.clj` -- the
three `(. gen (newLabel))` bindings at `:216-218` and two at `:188-189` -- and
**one lost placement drags every row below it**, so 52 rows in two classes sit
behind five decisions. **Two prints say this is a duplicated emission and not a
machinery gap, and name what duplicates it**: `HITX spots=15 all=[188, 189, 216,
217, 218, 323, 324, 325, 326, 463, 464]` -- the source writes 11 `newLabel`
calls and we emit 15, because `genclass.clj:313`'s `doseq` is emitted with
**both arms of its expansion**. `CloiureSugar.doseq` stops at its seventeenth
guard, `DSX 17 … alike=false`, and the only difference in 6596 characters is
that the walking copy's `dotimes` `let` swallows the statements after the loop
while the chunked copy's does not, at three sites. **The
`LocalVariableTable` settles it**: the two copies sit at a constant 1510-byte
offset with identical scopes -- `n__2__auto__` at 2517/64 against 4027/64,
2708/92 against 4218/92, 3147/64 against 4657/64 -- so a length of 64 covers the
loop and nothing after it in both, and the walking copy extends past its own
recorded range. All of `generate-class`'s nested fns render into one text, so
`skip = 4`, `repeated()` correctly refuses the scattered surplus, and 52 rows in
two classes that are **not** write-offs sit behind one `let`'s extent. **A
write-off says a class cannot be closed, not that its defects cannot cost other
classes** -- the first time that distinction has been forced here. **Two of the four `cond` refusals are the same channel from the other
side**: `pprint$rtrim` prints `CONDX B line=73 rest=72` because the outer `if`
of the chain reads a placement one line below the `if` nested inside it, and the
class records both 72 and 73 at pc 49 in two methods -- so which of a key's
recorded lines `lineOf` returns is the whole of it, 80 rows in four classes for
one reading. **The `true` last clause is not the discriminator** and the
two-clause gate stays closed. **`cond->` is blocked by the nested `let` chain**
-- `condThread` wants one flat binding vector and the flattening runs after it
-- and the whole remaining population is `main$ex_triage`, the library writing
five `cond->` forms of which the fifth already inverts. It was priced at 1 class
to gain and 0 at risk, built, and gated at **80 with 0 gained, 0 lost and
`ex_triage`'s rows 38 -> 74**: the inverse merges five textually distinct
clauses, `(assoc G__2 …)` through `(assoc G__8 …)`, into one text occurring five
times against two recorded lines, so `hits()` places it nowhere. **A macro
inverse can destroy the gensym that was disambiguating its own keys**, which is
a cost no ratio of sites to source uses shows. Reverted; `doc/DEAD-ENDS.md` has
the twenty lines. **`genclass__init`'s 16 rows are not a placement
question**: the `prim->class` map comes out in a hash order rather than the
source's, so its eight interior cuts arrive out of order and the forward-only
cursor keeps the first. Four groups are closed and hold 8 classes and 23 rows --
the `EMPTY` write-off, now three classes with `core/VecSeq` extending it to
`PersistentList/EMPTY`; the call row on its argument; `->`; and the `UNSUNK`
refusal handed on. **The form's head left at the end of the previous line is
still the largest group at 14 classes and the widest by risk**, and three of the
seven it held at 84 closed unbidden when the `seconds` snapshot landed.

**Ask of any macro inverse: what does the class file record that distinguishes
the macro from what it expands to?** Every one that has landed had an answer --
`defdirectives` a unique expansion shape, `when-let` a baked `temp__N__auto__`
whose stem names the macro, `loop` its discarded test-`destructure`, `cond->` a
`(gensym)` bound at expansion time and rebound through the chain. **`->` has
none**, being a pure syntactic rewrite, **so its inverse is not decidable
regardless of the ratio** -- the 3.1% precision, 2294 candidate sites against 60
source uses, is a consequence rather than the argument. `cond->` closed
`reflect$typesym` on its `G__N`; `->` is a write-off.

**And ask the second question beside it: does the expansion's gensym carry key
uniqueness that the resugared text loses?** `cond->` answers yes and it is what
made its inverse worth zero. `main.clj` renders five clauses as
`(assoc G__2 …)` through `(assoc G__8 …)` -- five distinct keys, each of which
places -- and the inverse collapses them into one text occurring five times
against two recorded lines, so `hits()` places none of them: built, gated at
**80 with 0 gained, 0 lost and `main$ex_triage`'s wrong rows 38 -> 74**, and
reverted. `defdirectives` had no such problem because its entries differ in
content. **The two questions together price an inverse before a line is
written**, and this one would have priced at zero.

**The front re-partitioned at 81 -- 97.02%, the first crossing of 97**: `CODE` 34,
`LINES` 45, `ATTR` 2, with **47 of 81 line-only**.
`doc/tables/2026-09-09-front-at-81.md` has the tables. **`CODE` has not moved
since 87** and every class taken since came out of the other two tiers, so it is
42% of the front against 39% then. **The `->` inverse is priced and refused**:
2294 candidate sites in the emitted tree against 60 real `(-> …)` forms, 3.1%
precision, and -- decisively -- **`->` leaves no trace in the class file**, where
every macro inverse that has landed had one. **`cond->` is the opposite**:
`core.clj:7782` binds `(gensym)`, so the expansion mints a `G__N` and rebinds it
through the chain, 18 sites against 5 source uses, and it reaches
`reflect$typesym` and `main$ex_triage`.

**The front re-partitioned at 87: `CODE` 34, `LINES` 49, `ATTR` 4**, with **53 of
the 87 line-only** and closing outright if their rows are right, and **19 a
single placement**, down from 26 at 97. `doc/tables/2026-09-09-front-at-87.md`
has the tables. **Both large tiers are now tails**: the nineteen one-placement
classes carry seventeen distinct source-line heads between them, no head reaches
five classes, and `CODE-insn` was already 82 opcode-delta signatures with the
largest holding four. **The block is `ATTR`'s three** -- `core$destmap_STAR_`,
`pprint$compile_directive`, `pprint$fixed_float` -- one mechanism,
`LocalVariableTable` order, **every instruction already matching**: our `let`
nesting differs from the source's, so the scopes open and close in a different
sequence. Three write-offs carry **1365 of the wrong rows** --
`core$generate_class` 863, `core__init` 502, `main$repl_opt$fn__1` 0 -- so read
every row count with them removed.

## The early line and name partitions, 94 to 91 (from "The round-trip property")

**A `cond` takes the lowest line of the `if`s it absorbs**, and that closed three
classes for nothing, `94 -> 91`. Every `if` a `cond` expands to inherits the
form's own line, so the reference carries that line at three or four pcs; the
matcher builds bottom up and the *outermost* level is the one placed wrong,
because its condition is a resugared `or` whose `let` is a separate statement and
`ifCore` placed the chain at the `or`'s row. The middle level already knows the
right line -- traced `CONDM depth=1 line=445 restLine=445` against the outer
446 -- so where the levels disagree the lowest is the form's own.

**The multi-row classes are the same decisions counted several times, and the
causes repeat.** Of the 94 differing, **55 are line-only** -- `javap -p -c
-constants` identical -- and 20 have a perfect `LineNumberTable` and differ
elsewhere. In **10 of the 17** line-only classes with three or four misplaced
rows, every wrong row carries the same source line in the reference and the same
wrong line in the round, so the row count is a multiplier on one decision:
`core$deref_as_map` is `445 -> 446` at three pcs, `repl$doc` `138 -> 139` at
four. **Ten of the seventeen are one family, the line a `cond` is written on** --
a `cond` expands to nested `if`s that each inherit the form's own line, and we
either open the form on its first clause's line or never resugar it at all.
Across all 52 line-only classes with a wrong row, `(cond` is the head of the
wanted source line in 8 classes and 28 rows, the largest by a wide margin.
**And all seven classes that lose a `LocalVariableTable` name are the
`poppedBinds` shape** -- no store to the slot inside the row's range, a `pop`
immediately before it -- with the *same* mechanism as their second cause:
restoring `xlated-val` by hand closes `pprint$base_str` outright.
`doc/tables/2026-09-08-multirow-census.md` has both tables.

**The `LocalVariableTable` name partition is closed too, at nine classes.** Of
the 94 differing, **86 have no name difference at all**, 9 have one, and only
**2 differ in nothing but names** -- against 41 classes at 435 and 13 at 158.
Three of the nine are gensym numbering and six are a binding whose name the
emitted text drops, none of which closes on names alone.
`core$add_annotations` closed and is a rule: `temp__N__auto__` is baked into the
macro at read time so **the stem number names the macro**, and the discriminator
was also demanding a `nil` else arm while the `doseq`'s own `recur` was still
folded into it -- `ifCore` puts it there and `derecur` takes it out again, after
the macro name has been chosen. `main$repl_opt$fn__1` is the other and it is
**unreachable**: `p1__N_SHARP_` is numbered per compilation unit and `main.clj`
mints `p1__4` and `p1__5` inside a **`#_`-discarded form**, which no class file
records. `doc/tables/2026-09-08-gensym-name-census.md` has the table.

**And `lineAt`'s arm clause is closed as a family, by census rather than by
argument.** `insideArm` is the only rule in the tree that answers what an
expression with no `LineNumberTable` row of its own inherits, and six of the
eight one-row classes of 2026-09-08 wanted that decision. It decides **677 sites
in 119 classes, 594 of them in classes that are already byte-identical**, and it
is worth **two**: disabling it entirely, bounding it to the exprent's own range,
and taking `next - 1` measure `97 (0/2)`, `97 (0/2)` and `95 (0/0)` against
master at 95. Joined to the shipped source, the 65 decidable decisions want the
preceding row **0** times, the next row 22, and a line strictly between the two
**43** -- and that in-between line carries no row anywhere in the class, which is
why it lies between two rows. There is nothing to recover it from.
`doc/tables/2026-09-08-insidearm-census.md` has the tables. **The corollary is
general: a wrong decision in a differing class is not that class's cause** --
`next - 1` puts `core$add_annotations`' rows exactly where the reference wants
them and the class still differs in its `LocalVariableTable` gensym names.

**The orphaning-rewrite family is the one that has paid.** Five members found,
two fixed: `hoisted`'s string surgery (`resite`, `p < at`), `armCall` rewriting
its own key (`repin`), the tagged form (`beforeTags`), `derecur` rebuilding a
`doseq` body without carrying (`kept`), and `quote` setting the span on the
outermost backquote form only (`carry`, lists alone -- carrying every shape
costs a class, because a vector or map in a template opens where its first
element is). **The discriminator is whether the node is rebuilt or consumed**: a
resugar consumes the inner nodes of an expansion and they are meant to
disappear, so carrying their spans is wrong, and the blanket rule measures
`126 -> 141`.

`./test/cljround.sh` does **not** rank any of this -- it sees 117 classes of four
namespaces and is at 100.00% inverted where this is at 124, so it is blind to
the whole front by construction. `./test/cljsubst.sh` and `./test/behave.sh` are
what say the emitted source is *right*, at **45 of 45** and
`differ=0 ph=0 meta=0 val=0` over 626 calls.

Keep the Java pair where it is. It is what makes the project meaningful, and it
doubles as a whole-program regression test on both halves at once.

## Operand-stack depth, reordering and the placement census (from "The corpora")

**The operand-stack record is built and it is not on the `RootStatement`.**
`decompiler/code/interpreter/StackDepths.java` is a worklist over the
instruction sequence stepping `InstructionImpact.stepTypes` over a `DataPoint`,
seeded at offset 0 and at every exception handler, and it returns offset ->
operand-stack depth for every reachable instruction. **The parse-time route
`IfHelper.recordJumpOffsets` set the precedent for does not reach a Cloiure body
at all**: `MethodProcessor.codeToJava` returns from the `spec != null` branch
before `markJumpFollows(root)` ever runs, so nothing recorded there is visible
to `CloiureBody`. It does not need to be. `StructMethod.expandData(cl)` re-parses
the code at render time -- which `CloiureBody.copyStores` already relies on --
so the record is built lazily per body, once, and costs a Java decompile
nothing.

**The walk agrees with the verifier at every frame it reaches, and that is the
free check.** Dumped over 443 classes of `alliin.decompiler` and 600 of
`alliin.cloiure` and compared against the depth the `StackMapTable` carries at
each frame offset -- long and double counted as two slots -- it is **33575
frames in 9010 methods, 0 disagreeing**. `core$cond` comes out `51:4 52:3 68:4
96:1 97:0 98:1`. The 209 frame offsets it never reaches are Clojure's dead
`nop; nop; athrow` tails after a `goto`: unreachable, and framed anyway because
the verifier demands it.

**Read the depth *after* the assignment's own bytecode range, not at its
start.** When the init is a bare local read the range is the `astore` alone, so
the depth at its first offset is 1 for the value being stored, with nothing
enclosing it -- `pprint$integral_QMARK_`'s `(let [^cloiure.lang.Ratio r x] ...)`
reads 1 there and 0 after. The truthy test's `dup` pollutes the same number a
second way. Both disappear when the question is "what is still on the stack once
the binding has been made".

**Of the two families this unblocked, the unused binding closed first and by
another route**: `be2e074f` reads the `aload N; aconst_null; astore N; pop` and
the `LocalVariableTable` row that opens after it through the same `expandData`,
`468 -> 463`. The `let`-inside-an-argument family is `CloiureBody.sunk`'s new
third arm -- `458 -> 456`, 2 gained and 0 lost, firing at **6 sites in 5
classes** out of 2234 `sunk` entries. It needed two guards beside the depth, and
neither is optional: an init that reads a destructuring temp is a link in the
chain `CloiureSugar` rebuilds `[a b]` from, and an init that is a bare symbol
moves no evaluation at all, so sinking either can only break a chain. Without
the first the rule cost 54 classes, without the second 11.
`doc/RULES.md` has the rule and `doc/DEAD-ENDS.md` the two wrong shapes of the
gate.

**The two instruments that rank this front are blind to reordering, by
construction.** `cljone.sh` prints the opcode *multiset* delta and `mass.py`
normalises jump targets, so a class whose only defect is the order of its
instructions reads `delta 0 plus 0 minus 0` on both -- before a fix and after.
On 2026-09-05 a hand patch that reproduced the reference's offsets **exactly**,
with `javap -p -c -constants` then reporting no difference at all, showed 0 on
`cljone.sh` at every stage. For any reordering question, `cmp` the class in the
work directory and read `javap -p -c -constants`; the verdict line will not tell
you.

**A byte-identical class is a loss by construction the moment a reordering rule
fires in it.** Our source already compiles to the reference bytes, so any change
of evaluation order there can only break it -- which is why the natural widening
of a sink gate dies at 21. On 2026-09-05 four gates were scored from one
instrumented decompile: an earlier exprent existing at all reached 94 classes,
its text being in `out` 72, being *before* the target 39 -- **21 of them already
byte-identical** -- and only the target's own shape separated the 5 real
candidates from them. No property of the moved value does: an enclosing binding,
a destructuring temp and a map key all look exactly like a hoisted argument.
**Score a reordering candidate against the classes that already match, not only
against the ones you mean to fix.**

**Confirm an order-dependence before sorting it away, because a sort that
changes a verdict is a behaviour change wearing a determinism fix's clothes.**
`CloiureBody.hits()` iterates a `HashMap`'s `entrySet` and `cuts()` updates
`raw`, `firm` and `nail` only under `was == null || line < was`, so a second key
tying on line at one position is skipped and the flags keep whatever the first
set. Read from the source that is a live iteration-order dependence and the
`Collections.sort(owners)` precedent above looks like it applies. Measured over a
whole-module decompile -- 18168 `raw` updates, the instrumented tree
`diff -rq`-identical to the round's -- **17587 positions are reached by one key,
322 by two or more, 34 have two tying on the winning line, and in all 34 the tied
keys agree on `(exact, nailed)`.** The tie never decides anything, so `cuts()` is
a function of `places`, `exact`, `nailed`, `text` and `bound`, and there was
nothing to sort.

**On the clj half the placement evidence is thin before any filter runs, and
the cut ordering is 86.4% right.** Of 35343 placements, 51.8% hit, 31.1% name
text that no longer occurs and 16.2% occur more than once, so **nearly half the
evidence is discarded before `cuts()` sees it**. Of the 17726 positions that do
reach it, 15683 become cuts -- 1113 not cuttable, 913 to the monotone floor, 17
to the reach filter.

**An earlier reading of that census said 79% of the surviving cuts die to
ordering. It was wrong and the correction is the point.** 3245 of the 15683
fire and 12438 are skipped, but **10308 of the 12438 want the line the cursor is
already on**: `emit` tests `cut[1] > out.line`, and a nested sub-form sharing its
parent's line needs no newline. Only **2130, 13.6%, are genuinely lost** -- cuts
wanting a line *above* text already emitted -- so 86.4% of cuts get the line they
asked for.

**The 10308 free no-ops have a carve-out, and it is exactly the forms that
become classes.** `emit` tests `cut[1] > out.line`, so a nested sub-form sharing
its parent's line needs no newline and costs nothing -- 10308 of the 12438
skipped cuts are that, and it is the reason breaking lines would make this front
worse rather than better. **It is free only when the sub-form's own line is not
what the class file records.** For a `fn` it is: the class's `pc 0` row is the
form's line, and a form sharing a line with text before it records the line its
body reaches. `main$repl$fn__2` is the worked case -- the whole-closure pin at
`formLine(target)` fires with line 416 at position 414, the enclosing
`(if (instance? …)` cut reaches 416 first from position 352, the fn's own cut is
then a no-op, and the compiler records 417.

**Those 2130 were scored against the shipped `.clj` and the arbitration is
81.9% right.** Over the 127 conflicts where both keys occur exactly once in the
source and the source decides, the earlier cut is right 104 times and the later
23; eleven candidate discriminators were scored and **none beats always
preferring the earlier**. `hard` is a real signal on the blocker -- 93.2% when
the blocker is an exact placement against 66.0% when it is not -- and still not
actionable, because the only move it licenses loses 35 to gain 18.
`doc/FRONT.md` has the tables. **And the 2183 is not one population, but where
the cursor is read decides the answer and the first reading was wrong.** Split
at the moment each cut is *declined*, a 962-class slice at `differing=159` gave
1180 of 1687 -- 69.9% -- blocked by no cut at all, which charges every loss
sitting behind an earlier *firing* cut to the head that opened the block. Split
at **`emit`'s own entry** it is **654 head-attributable (30.0%), 423 a no-op at
entry passed by a later firing cut, and 1106 blocked by a cut that fired in the
same block (50.7%)**. Tagging the cursor's last mover makes the mirror-image
mistake -- `emit`'s `out.to(cut[1])` does not retag, so 1347 losses read
`arityN` before a `"cut"` tag existed and 0 after. **And the whole of the 654 is
the monotone floor arriving rather than a head**: `arityLine` has 0 of 1605
placements with any cut below it, `topLine` for a `defn` is `at == fn.start` at
663 of 663, the landed plain-`def` rule transplanted onto the `closed` head has
radius 0 files and fires at 0 of 321 decisions, and 128 of the 146 that open at
or below the previous line read `previous == open` exactly. `to()` is
forward-only, so the population belongs to whoever raises the floor.
**Breaking lines would not dissolve this and
would make it worse**: the 10308 free no-ops are free precisely because a nested
sub-form shares its parent's line, and an emitter that broke lines would turn
every one of them into a decision.

**And Clojure's reader binds `LINE` after it has read a form, so a `def` is
recorded at the line where its form ends.** `topLine` hands the writer that line
and the form used to be opened there, which put the cursor past every cut inside
the value before a character was written: the plain-`def` path computed 255 cuts
across the module and **4 of them fired**. Opening the form at its first cut and
padding the close back to `topLine` keeps what the `__init` records -- the
line-after is a property of where the form *ends* -- and gives the interior its
own lines, `426 -> 414`. The same fact is why an `__init`'s own rows cannot be
placed by any cut: `defmacro`'s `(. (var name) (setMacro))` is built by the macro,
carries no `:line`, and inherits the `defmacro` form's.

**A form's placement is the line of its `^tag`, not of its own open paren,
wherever the emitter writes one.** Clojure's `MetaReader` overwrites the read
line of the form it decorates with the line the `^` sits on, so a cut that puts
`(proxy ...)` on the wanted line and leaves `^cloiure.asm.ClassVisitor ` behind
on the previous one places the form on the previous one. `cuts` already walks
`beforeTags` back over the tag, and `CloiureSugar.rekey` did not: a `Form`'s
`start` includes its `pre`, so a placement keyed on the bare text of a tagged
form was orphaned by every rewrite. That was the whole of the proxy family --
`414 -> 404` with `CloiureBody.proxyText` placing the form at its method fns'
own line and `CloiureForms.specs` pinning each `deftype`/`reify` method body at
`bodyLine`, and no class lost.

**Any rule whose emission is longer than what it replaces pays a column tax,
and it can be larger than the rule is worth.** `preferred-line-length` is
`Integer.MAX_VALUE` and one top-level form is one line, so every sub-form after a
lengthening on that line moves right -- and Clojure's reader attaches `:line`
**and `:column`** to a quoted collection, so constants that were shared stop
being shared and an extra `IObj.withMeta` block appears. On 2026-09-05 a correct
rule -- `{}` for a `getstatic` where `exactOf` says the source wrote
`cloiure.lang.PersistentArrayMap/EMPTY`, two characters against thirty-eight --
gained 5 classes on `iterate.sh` and took `cljround.sh` from 114 byte identical
to **104**, 97.44% to 88.89%, with the instructions unmoved. Reverted. Under an
emitter that broke lines it would be free, so this prices the line-width default
as much as the rule.

## Placeholders, wrong emissions and class names, 2026-09-02 to -08 (from "Where the front is")

**The placeholder census is the measure that moved on 2026-09-03: 564 in the
morning of 2026-09-02, 142 by that evening, 86 at the start of 2026-09-03 and
**1** by its end.** It is `grep -rho ':reason "[^"]*"' --include=*.clj` over a
round's emitted `.clj`, and it is the right target while `class=0` is one bit:
an `alliin: undecompiled body` is a `throw` that compiles, so the AOT only
notices one when a macro expands it, and the census sees all of them at once.
Eight families closed that day -- the missing `Reflector.invoke*` handler (23),
merges into a variable nothing reads (16), the keyword-lookup inline cache (12),
`proxy` (11), the truthy fold suppressing its own jump question (4), `locking`
(2), `promise`'s reify and a dashed `deftype` field (2), and a Java-owned static
field emitted by value (1), and finally the two families that were one need --
`ifCore` rendering an arm without the continuation the arm jumps into, worth 9.
**The census is 0 as of 2026-09-08**, verified by the grep itself over a round's
emitted tree. The last one was `closure cloiure/core/server$remote_prepl$fn__1`,
a break out of a loop inside a `try` where the `DoStatement` goes through
`loopValue` rather than `nested`. Note that a stale reading of it survives in
one agent's `ifarg` table, where it is listed as the remaining placeholder; the
grep is the authority and it reads 0. Two
shortcuts at the continuation are recorded in `doc/DEAD-ENDS.md` with what each
cost, and both produce wrong output that every count in this project calls
clean.

**Seven wrong emissions were retired the same day and none of them was a
placeholder.** `Integer.valueOf(String)` erased as if it were a box, so
`parse-long` came back `(try s (catch NumberFormatException _ nil))` and
`float-parts` handed `Numbers.minus` a String -- the descriptor is the
discriminator and `(Ljava/lang/String;)` is a parse, not a box;
`RT.intCast(char)` erased as if the compiler had inserted it, so `inc-s`'s
`(inc (int (.charAt s i)))` became `(inc (.charAt s i))` and `Numbers.inc` on a
`Character` throws -- `Compiler.MethodExpr.emitTypedArgs` inserts exactly one
primitive-descriptor cast, `intCast(long)`, and every other one is source-written;
`Reflector/invokeNoArgInstanceMember` emitted with `0` for a
`boolean`; `#()` resugared to `fn` inside a scope binding a local named `fn`;
`RT.intCast` erased over a variable, so `(bit-and \newline 127)` threw on every
character -- the discriminator is the `checkcast java/lang/Number`, not the
operand's spelling, since a source-written `(int x)` reaches a
`StaticMethodExpr` whose parameter is `Object` and carries no checkcast; a loop's
exit continuation rendered inside the loop's own `(loop [` wrapper, so a `recur`
bound to the wrong recursion point in 6 sites across 3 files; and
`cloiure.java.io/do-copy` emitting `(recur input output opts)` and re-entering
the whole method. Only `behave.sh` can see any of them, and only where its
battery reaches the function.

**The fn-class-name family closed on 2026-09-02, in two halves that had to
compose.** `RT.nextID()` is a global counter and every generated class is named
from it, so a source that consumes fewer gensyms than the original renames
everything after the first shortfall. `CloiureSugar` resugars `and`/`or`,
destructuring and `#()`, which is the read-time half; `CloiureNs` reconstructs
the `ns` form out of `__init.load()`'s `AReference.resetMeta` call and the
`loading__auto__` class beside it, which is the load-time half -- one extra
top-level sub-form is exactly 2 ids, one from `Compiler.eval`'s per-`do`-subform
`"eval" + RT.nextID()` and one from `FnExpr.parse`'s `constantsID`. Measured
with `(let [a (RT/nextID)] (load-file f) (- (RT/nextID) a))`, the deficits went
walk 10 -> 8 -> 0, set 25 -> 23 -> 0, zip 70 -> 68 -> 0, and
`renamed_or_absent` 29 -> 2.
`clojure.string` is 6 short, from its ns clauses and from the `or` and `if-let`
inside its four placeholder bodies.
**`alliin.cloiure`'s Java half is at 0 of 812, and its clj half is at

`class=2718 differing=0`** against the 2734 round 0 built. `test/corpus/cljround.baseline` and `cljround.semantic` are
what `--save` writes.

**`ATTR`'s `RANGE` is 10 classes and 16 entries, and every one has a cause** --
`doc/FRONT.md`, "`RANGE` at 469: 15 classes, 33 entries, a cause each" and its sequel at 466.
Four are a loop's own `recur` rendered inside the `let`, two a `peeled`
over-cut, two the argument hoist's near misses, and `the_array_class` and
`print_throwable` alone. **The one-byte `pprint` nest was the arm's own
`aconst_null` left outside the `let`** and is closed; it was not `peeled`, and
declining the peel on a bare `nil` tail touches one other file and costs a
class.
