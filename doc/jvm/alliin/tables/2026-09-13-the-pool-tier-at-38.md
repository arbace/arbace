# The constant-pool and instruction tier at 38, bisected three ways (2026-09-13)

Base `290c99ed`, worktree `pooltier-290`. Build, module decompile and AOT all
made in this worktree; `test/cljhalf.sh` over the base decompile reads
`class=2718 differing=38` -- **98.60%**, one below the banner's 39, because two
branches composed into the merge. Nothing landed: the round is **three targets
bisected, one rule built and refused with its measurement, and one hand patch
that closes the largest class on the front down to a single constant**.

| hand patch | classes |
| --- | ---: |
| base in this worktree | 38 |
| `let` in argument position (`gvec.clj`) + operator `let` (`dispatch.clj`) | 38 |
| operator `let` **with the cut one token earlier** | **37** |

The last row is the round's one proven close: **1 gained, 0 lost**,
`pprint$pprint_ns_reference$fn__1$fn__3`, from a hand patch of one line of
`dispatch.clj`. No decompiler rule produces it -- see below.

## 1. `pprint$pprint_ns_reference$fn__1$fn__3` -- the call sunk into the `let`

The class's whole difference is `invokeinterface #103` against `#101` for the
same `IFn.invoke:(OO)O`. **Bisected in five seconds with the scratch AOT**, not
deduced: a one-file `t.clj` carrying the `pprint-logical-block` body of
`dispatch.clj:199-209` reproduces the reference's pool **exactly** --
`#99 format_in__2__auto__1`, `#100 cf__2__auto__1`,
`#101 (Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;` -- and the same
file with our emitted text gives `#99` the descriptor and `#102/#103` the names.
One edit moves it back: `dispatch.clj:202` writes

```clojure
((formatter-out "~w ~w ") ns kw)
```

whose `formatter-out` expands to `(let [format-in# .. cf# ..] (fn [& args#] ..))`
in **operator** position, and we emit

```clojure
(let [format_in__2__auto__1 "~w ~w " cf__2__auto__ ..] ((fn [& args__2__auto__] ..) ns kw))
```

with the call sunk **into** the let. Clojure's `LetExpr.doEmit` calls
`visitLocalVariable` when the let body ends, so the source's order is
`names, then the descriptor of the enclosing invoke`, and ours is the reverse.
With the call moved back out, the two scratch classes are identical in
instructions, `LocalVariableTable` and pool.

**The population is one class and the reason is the descriptor.** The sunk shape
costs nothing wherever the call's descriptor is already in its class's pool --
from the class's own method declarations, or from an earlier call of the same
arity -- and `:202` is the first use of `(OO)O` in its class. That is why only
one of the four sunk sites differs.

**Scored module-wide over the emitted tree, the rule is 1 to gain against 3 at
risk.** `grep -ro '\] ((fn \['` over all 45 files finds the sunk shape at
**four** sites -- `core.clj:555` and `dispatch.clj:192`, `:195`, `:202` -- while
`((let [` , the shape the source writes, already appears **16** times. Three of
the four sites are in byte-identical classes, so any rule that reaches them has
to leave them alone or reproduce their pool exactly.

### The rule that should fire, and why it does not

`CloiureBody.sunkOperator` is exactly this transform and it refuses here.
Instrumented at its three refusal points over a per-namespace decompile of
`cloiure.pprint`:

```
SOPX enter name=cf__2__auto__ above=[vec__4 arg ] out=((fn [& args__2__auto__] ..) ns kw)
SOPX found=false name=cf__2__auto__ pairs=[vec__4, arg] ends=[305, 196]
      tbl= format_in__2__auto__1[142,196] cf__2__auto__[184,196] vec__4[103,332] ns[113,332] ..
```

against the site that works, 40 lines away:

```
SOPX found=true name=cf__2__auto__ pairs=[format_in__2__auto__2, (if (vector? lis) ..)]
      ends=[305, 196]   format_in__2__auto__2[251,305] cf__2__auto__[293,305]
```

`found` requires **every** pair in `above` to close at the offset where the `fn`
is constructed. At `:202` `above` is `vec__4 arg`, whose scope runs to 332,
because `CloiureBody.hoisted` unwrapped the first `let` of the chain that is
`cf`'s init -- `(let [vec__4 arg] (let [ns ..] (let [kw ..] (let [lis ..]
(let [format_in ..] (if (string? format_in) ..))))))` -- and stopped at `ns`,
whose name occurs in `out`. So the binding that *does* close at 196,
`format_in__2__auto__1`, never reaches `above` at all.

**A chained split was built and refused on its own evidence.** `chainPieces`
picks the smallest `end` at which `name` closes, peels the `let` chain out of
`body`, moves the longest **suffix** of the chain that closes at that `end`
inside the operator with `name`, and leaves the rest as an enclosing `let`. It
fires exactly where it should -- `CHNY name=cf__2__auto__ end=196 cut=6 size=8`,
16 renders, `outer=[vec__4 arg ns (nth vec__4 0 nil) kw (nth vec__4 1 nil) lis
(nth vec__4 2 nil)]` -- and `bind` returns the intended text:

```
RETX (do (let [vec__4 arg ns .. lis ..] ((let [format_in__2__auto__1 "~w ~w " cf__2__auto__ ..] (fn ..)) ns kw)) (if (sequential? lis) ..))
```

**and the emitted file is byte-identical to master's.** `diff -rq` over the
whole `cloiure.pprint` decompile reports no change. `bind`'s return is not what
is emitted at this site: master's own fall-through returns
`(let [vec__4 arg cf__2__auto__ (let [ns ..] .. )] (do ((fn ..) ns kw) ..))`,
in which `ns`, `kw` and `lis` are bound inside `cf`'s init and referenced in the
body -- a scope-inconsistent intermediate that a later stage repairs into the
nesting that is finally written. A rule placed in `bind` cannot reach a site
whose final shape a later stage rebuilds. Reverted; `doc/DEAD-ENDS.md`.

### And the line rows are a second decision

The hand patch was AOT'd: the class's pool comes out **right** and it still
differs, in two rows -- `line 201: 196` and `201: 205` against the reference's
`202`. Master's rows are right today by accident: the emitter breaks the line
after `cf__2__auto__`, so `((fn ..) ns kw)` opens on 202, which is the line the
class records. Move the operator `let` out and the call opens on 201 instead.
**So this class wants the operator shape *and* the cut one token earlier**, and
neither alone closes it. With both -- the newline moved from after
`cf__2__auto__` to before the `((let [` -- the AOT reads
`class=2718 differing=37 caused=0`, **1 gained, 0 lost**, and the class is
byte-identical to the reference. That is the exact emitted text a rule has to
produce, and the size of the prize: one class.

## 2. `core/Vec` -- two source shapes, not three

The three-way reading in `doc/tables/2026-09-13-the-instruction-tier-at-42.md`
(a clearing store, an evaluation order and a method order) is **one cause and a
second**, measured by hand patch:

**(a) A `let` in argument position.** `gvec.clj:234` and `:236` write

```clojure
(new Vec am (inc cnt) (+ shift (int 5)) new-root (let [tl (.array am 1)] (.aset am tl 0 val) tl) (meta this))
```

and we hoist the `let` above the `new`:

```clojure
(let [tl (.array am 1)] (do (.aset am tl 0 val) (Vec. am (inc cnt) (+ shift (int 5)) new_root tl (meta this))))
```

Patched by hand at both sites, the `cons` method's instruction sequence lines up
with the reference from `new Vec` onward -- the evaluation-order defect and the
`aload_3`/`aload 4` clearing-store difference are the same defect and both go.
`CloiureBody.sunk` is the rule and it refuses at `start == 0`: `tl` is used both
in the `(.aset ..)` statement and in the `(Vec. ..)` call, so the smallest form
covering every use is the whole `(do ..)` and there is nothing to sink into.
The shape the rule would need is a new arm -- `(do S.. T)` where `name` occurs in
`S..` and at one argument slot of the tail call `T`, sunk as
`(let [name init] S.. name)` into that slot.

**(b) The `doto`'s return value.** After (a), one instruction remains before the
reference's: `aconst_null; astore 4` at 275, a clearing store the reference does
not have. `gvec.clj:231` writes `(doto ^objects (.arr new-root) (aset 0 root)
(aset 1 ..))`, whose expansion ends in `G__1`; we emit
`(let [G__1 (.arr new_root)] (do (aset G__1 0 root) (aset G__1 1 ..)))` with the
trailing `G__1` **dropped**. Clojure's `LocalBindingExpr.emit` emits nothing at
all for a local read in statement context, so the source's last occurrence of
`G__1` neither loads nor clears; ours makes the `aset` argument at 273 the last
occurrence, and that one clears. **The dropped return value is the clearing
store**, which is why the class is the head of `cdelta.py`'s stuck population.

**The third thing is real and neither patch reaches it.** With (a) applied,
`javap -p -c -constants` with `#N` normalised still swaps
`public java.util.SequencedCollection reversed()` and
`public cloiure.lang.IPersistentCollection cons(java.lang.Object)`, the two
generated methods at the end of the class, and shifts every `const__N` from 12
up by one. The class-file `implements` list is **identical on both sides** in
order as well as in membership, so the interface declaration order is not the
carrier; our emitted `deftype Vec` does list the twenty interfaces in a
different order from the source's, and what decides the two generated methods'
order was not established. The AOT that would have priced (a)+(b) together was
queued behind the master gate's sweeps for fifty minutes and killed unfinished;
the expectation from the per-class javap is that Vec still differs on this
third thing.

## 3. `pprint$write` -- a `let` extent, not a line question

Instructions identical; `javap -p -c -constants` reports no difference at all.
The whole defect is the `LocalVariableTable` **extent**:

```
ref  325  96  6 base_writer__1__auto__1      ours  325  73  6
ref  335  86  7 new_writer__1__auto__1       ours  335  63  7
```

The reference's `let` closes at 421, one instruction past the
`IFn.invoke()`/`pop` of the `binding` body; ours closes at 398, immediately
before `push_thread_bindings`. `with-pretty-writer` is
`(let [base-writer# .. new-writer# ..] (binding [..] ~@body ..))` and we emit the
`binding` outside the `let`. The pool consequence follows: the reference interns
`cloiure/core$push_thread_bindings`, `cloiure/pprint$write$fn__1` and
`(Ljava/lang/Object;)V` **before** the two `__auto__` names and we intern them
after. That half is `bindSunk`'s extent and is not a line question.

**It has a second, separable half and that one is the line tranche's.** Four
rows are wrong and they are the only wrong rows in the class: the reference
carries `line 218: 498`, `218: 506`, `217: 515`, `217: 523` and we carry **232**
at all four -- `cl_format.clj`'s `pprint-base` region seen from `write`'s
`condp`, one placement standing in for four rows across two source lines. The
extent fix cannot reach those and the row fix cannot reach the extent, so
**closing `pprint$write` needs one decision from each tranche**; the rows are
handed to the line-row agent.
