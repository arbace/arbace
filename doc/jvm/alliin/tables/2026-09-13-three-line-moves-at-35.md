# The three line-move singles re-run at 35, and the `with-open` close row

Base `8819a8fe`, `class=2718 differing=35`, 98.71%. Build, per-namespace
decompiles, the module decompile and both AOTs made in this worktree.

## 1. The hand patch re-run: two of the three had already closed

The 41-round's hand patch (`doc/tables/2026-09-13-hard-singles-at-41.md`)
named five classes that close on a pure line move. At this base only one of
the three handed to this round still differs:

| class | at 41 | at 35 |
| --- | --- | --- |
| `core$generate_class$emit_unsupported__1` | differing, `ln=2` | **byte identical** |
| `pprint$format_integer` | differing, `ln=4` | **byte identical** |
| `core$slurp` | differing, `ln=4` | differing, `ln=4` |

`javap -p -c -l` on the first two reads the same ordered row multiset on both
sides -- `line 200: 0 | 200: 0 | 201: 17 | 202: 57 | 201: 75 | 200: 0` for
`emit_unsupported` -- so they were closed by rules merged between the two
bases, not by anything here.

## 2. `core$slurp` is the `with-open` form's own row, and it is in the class file

`core.clj:7142-7147` has no `LineNumberTable` evidence for most of its body:
`normalize-slurp-opts` and `apply` are direct-linked static calls and emit no
row, so the whole prefix pc 0-37 lies under the fn's own `line 7137: 0`.
The rows are

```
line 7137: 0      the fn
line 7146: 38     (jio/copy r sw)
line 7146: 44
line 7147: 56     (.toString sw)
line 7145: 69     .close, in the finally
line 7145: 85     .close, on the throw path
```

and we emitted `7146` at pcs 69 and 85. **The `.close` call is built by the
`with-open` macro**, carries no reader `:line` of its own, and so is recorded
at the `with-open` form's own line -- the same fact as `defmacro`'s
`(. (var name) (setMacro))` inheriting the `defmacro` form's line. So pc 69
is direct evidence of where `(with-open` was written, and it is the only
evidence in the class.

`CloiureSugar.withOpen` already records that call as `out.shut`, and
`rekey`'s `folded` branch already reads `lineOf(f.shut, places)` -- but only
in the `line == null` arm, and only to `putIfAbsent` the line. Instrumented,
all four `with-open` forms of `core.clj` take that arm (`WO was=null
shut=7145`, `shut=7154`, `shut=7249`, `shut=8082`), so the line was already
right and was not `exact`.

Being `exact` is the whole of it. `cuts()` marks a cut `firm` only for an
exact key; the floor pass keeps the last `live` (firm or columned) cut's line
as a floor and **removes every non-firm cut above it**, walking backwards. In
`core$the_array_class` that is what already drops a binding init's cut:

```
raw at=11  line=7146  firm=false   (normalize-slurp-opts opts)
raw at=42  line=7146  firm=false   (java.io.StringWriter.)
raw at=67  line=7145  firm=false   (with-open [^java.io.Reader r ...
raw at=136 line=7146  firm=true    (cloiure.java.io/copy r sw)
raw at=164 line=7147  firm=true    (.toString ^java.io.StringWriter sw)
```

With `at=67` not firm the floor never falls to 7145, the two init cuts at
7146 fire, and `(with-open` opens on 7146. Marking the shut-derived line
`exact` makes `at=67` firm, the floor pass removes both init cuts, and the
form opens on 7145.

**Radius: one file, one form.** Over `cloiure.core` (1518 classes) and
`cloiure.pprint` (435) the emitted trees differ in `core.clj` alone and in one
hunk:

```
-   ([f & opts] (let [opts
- (normalize-slurp-opts opts) sw (java.io.StringWriter.)] (with-open [...] (cloiure.java.io/copy r sw)
+   ([f & opts] (let [opts (normalize-slurp-opts opts) sw (java.io.StringWriter.)] (with-open [^java.io.Reader r
+ (apply cloiure.java.io/reader f opts)] (cloiure.java.io/copy r sw)
```

`cljone.sh` on that tree gives `cloiure/core$slurp.class` **byte identical**
to the reference, rows `7137:0 | 7146:38 | 7146:44 | 7147:56 | 7145:69 |
7145:85`.

## 3. Refused: clamping a binding init to the line the body opens on

A `let`'s binding vector is emitted before its body and is written before it
in the source, so **no init can be on a later line than the body's first
form**. Built as a clamp in `cuts()` -- lower any non-firm cut inside a
`let`/`loop` binding vector to the line of the cut at the body's first
position, when that line is not below any cut earlier in the text -- it fires
at **7 of 902** in-vector non-firm entries over `cloiure.core` and
`cloiure.pprint`, and moves text in **5** places.

| site | class | base | clamped |
| --- | --- | --- | --- |
| `genclass.clj:105` `cn` | `core$the_array_class` (byte identical) | `(let [cn (namespace sym)]` on 105 | init pushed to 107 |
| `genclass.clj:265` `temp__2__auto__` | `core$generate_class` (write-off) | init on 265 | init pushed to 268 |
| `core.clj:4549` `_` | `core$destructure` (byte identical) | whole `(if ...)` on 4553 | `(if` left on 4549 |
| `core.clj:5784` `tp` | `core$derive` (differing) | `(if (contains? ...` on 5785 | `(if` on 5784 |
| `cl_format.clj:134` `[real_param` | `pprint$translate_param` (differing) | `(cond` on 135 | `(cond` on 134 |
| `core.clj:7145` `opts` x2 | `core$slurp` | -- | reached by the `with-open` rule instead |

Three of the five are in classes that already match, and in two of those the
clamped text is visibly worse than the base. The guard that kills the obvious
false fires is the `prior` test: without it `gvec.clj`'s
`(loop [i (int 0)] (cond ...))` at 176 and 243 clamps to **102**, the body
cut's line, a 74-line jump. Refused; the `with-open` rule reaches the one
class this was aimed at with a radius of one form.

Two earlier shapes of the same idea were refused before the `prior` guard was
found: taking the cap from *any* raw entry after the vector closes gives
`core$fn__82` a cap of 7248 against init lines 7254-7262, and the naive
"drop the cut" form is the rule already refused at 23 entries in 23 bodies,
21 of them in classes that already match.

## 4. `soleInit`'s `host > 0` excludes a `let` that is the whole body

`CloiureWriter.Fn.soleInit` computes `host = enclosing(text, spot)` and then
`bind = host > 0 ? binder(text, host) : -1`. When the `let` is at position 0
of the body text -- which is every single-form arity body, `core$slurp`
included -- `host == 0` and the test is false, so the rule cannot fire there
at all. Not changed here: on its own `>= 0` reaches `slurp` only together
with dropping the single-pair requirement, and the measured population of
`first init && !firm && line > own` over `cloiure.core` and `cloiure.pprint`
is **6 sites**, three of them already the `pairs == 2` case. Recorded so the
next round does not re-derive it.

## 5. The base is 34, not 35, and the shared round is why

`/root/alliin/build/rounds/1` read at 14:10, while the main checkout's own gate
was starting, gives `differing=35` over 3530 classes -- master's gated number
exactly -- and its `genclass.clj` is the **pre-`soleInit`** text at 664-665.
Measured against that tree the change reads `2 gained`, `core$asm_type` and
`core$slurp`. A module decompile made in this worktree with master's own
decompiler reads **34**, with `core$asm_type` already closed, and the change is
**1**. The count agreeing with the banner is not evidence the tree is current:
35 is 34 plus one stale file, and the two errors cancelled.

## 6. The gate

`CloiureSugar.rekey`'s new `pin`, ten lines; `doc/RULES.md` has it. Module
decompile and both AOTs made in this worktree with `test/cljhalf.sh`;
`cljhalf.sh` base **34**, candidate **33**, gained `cloiure/core$slurp.class`,
lost none.

```
RESULT round 1 alliin.cloiure java half: class=812 differing=0  source=183 differing=0
RESULT round 1 alliin.cloiure clj half: class=2718 differing=33  source=45 differing=45
RESULT round 1: total=2155 differing_class=0 differing_java=0
class names  reference-only=16 round-only=0
reflection   reference=37 round=37, and equal per class
cljround     100.00% inverted, 100.00% byte identical,
             byte baseline 41: 41 now match, 0 newly differ
             instruction baseline 6: 6 now match, 0 newly differ
sweeps       rt, rtg, cljaot, alliin-all: 0 errors, 0 regressed
placeholders 0
aot          0 Caused by
mass         classes=33 total-delta=1264, unchanged from 34's 1264
cdelta       4 classes, extra 2, missing 4, net -2, unchanged
== all clean
```

`cljsubst.sh` and `behave.sh` cannot move, and the cheap proof is that both
changed files are identical once whitespace is stripped, with the line count
preserved: `core.clj` and `main.clj` hash the same on both sides under
`tr -d ' \n\r\t'`, 8268 and 675 lines either way. The emitted program is the
same form tree and only the newlines differ, so a measure that reads forms
cannot see it. They were queued behind seven waiters on the gate lock when this
was written.
