# The `let` in operator position, and `core/Vec` priced to its last cause (2026-09-13)

Base `35bedb0c`, worktree `operator-let`. Build, module decompile and every AOT
made in this worktree against `/root/alliin/build/modules/alliin.cloiure` as the
reference; `test/cljhalf.sh` over the base decompile reads
`class=2718 differing=35 caused=0`, which is the banner exactly. One rule landed
and one owed measurement taken.

| | classes | mass | cdelta |
| --- | ---: | ---: | --- |
| base | 35 | 1264 | 4 classes, extra 2, missing 4 |
| the operator-`let` rule | **34** | 1264 | 4 classes, extra 2, missing 4 |
| hand patch: `core/Vec` (a)+(b) | 35 | - | **3 classes, extra 1, missing 4** |
| hand patch: (a)+(b) + source interface order | 35 | - | - |

## 1. The `let` in operator position -- `peeled` wins the race, not `hoisted`

**1 gained, 0 lost, `35 -> 34`**, closing
`pprint$pprint_ns_reference$fn__1$fn__3`. The emitted radius over the whole
module is **one file**, `cloiure/pprint/dispatch.clj`, three sites.

The previous round
(`doc/tables/2026-09-13-the-pool-tier-at-38.md`) found the class, hand-proved the
close, built a `chainPieces` transform inside `bind` that fired where intended,
returned the intended text, and changed nothing. It concluded that
`CloiureBody.sunkOperator` refuses because `hoisted` had peeled `vec__4 arg`
into `above`, whose scope runs to 332 while the `fn` is built at 196, so
`found` -- which demands every pair in `above` close where the `fn` is
constructed -- is false. **That reading was of a render that is thrown away.**

`CloiureBody.nested` renders a nested statement, binds its merge variable, and
then checks whether any binding made inside the nested value escapes into the
tail:

```java
for (String nm : bound) {
    if (count(tail[0], nm) > (inlined ? count(v, nm) : 0)) {
        return this.chain(st, stats, i, k, after, saved, before);
    }
}
```

`chain` restores the environment and re-renders the sequence flattened into the
enclosing one. **The text that reaches the emitter is `chain`'s, and in it
`above` is empty.** Printed at the seam -- a gated print of the `body` argument
of `CloiureSugar.arity` -- `cf__2__auto__`'s init at `dispatch.clj:202` is the
bare `(if (string? format_in__2__auto__1) ...)` with no `let` chain above it, and
the site reads

```clojure
(let [format_in__2__auto__1 "~w ~w "] (let [cf__2__auto__ (if ...)] ((fn [& args__2__auto__] ..) ns kw)))
```

-- two singly-bound `let`s that the sugar's own `let`-folding merges into the one
vector that appears in the file. So a rule in `bind` *is* the right place; the
previous round's `chainPieces` fired on the discarded render only.

**What blocks `sunkOperator` is `peeled`, which is tested four branches
earlier.** At this site `slotName(v)` is non-null and `peeled` splits the
continuation at the binding's LVT end, returning
`(do (let [cf ..] CALL) (if (sequential? lis) ..))` before `sunkOperator` is ever
reached. The fix is three lines: when the peel's own `opened` fails, offer
`split[0]` to `sunkOperator` before falling back to a plain `let`.

```java
String peel = this.opened(slot, name, init, out, split[0]);
String held = peel == null ? this.sunkOperator("", name, body, split[0]) : null;
String first = peel != null ? peel : (held != null ? held : "(let [" + name + " " + body + "] " + split[0] + ")");
return "(do " + first + " " + split[1] + ")";
```

**Scored before building, at the decisions it changes.** A gated print in the
`split` branch over a per-namespace decompile of `cloiure.pprint` reports **136
firings, 110 with `sunkOperator` returning null and 26 non-null**, and all 26 are
`cf__2__auto__` -- the `formatter-out` expansion and nothing else. The 26 are
re-renders of three source sites; module-wide the emitted tree carries the sunk
shape at exactly **three** places, all in `dispatch.clj` (`:192`, `:195`, `:202`).
The previous round's count of four included `core.clj:555`, which is a false
positive of `grep -o '\] ((fn \['`: it matches the parameter vector of
`(^String [x & ys] ((fn [sb more] ..) ..))`, a bare `fn` in operator position
that we already emit correctly.

**The line rows come free.** The previous round established that the shape alone
leaves the class differing in two rows and that the class also needs the newline
moved from after `cf__2__auto__` to before the `((let [`. Moving the operator out
in `bind` does exactly that, because the cut that used to fall inside the
binding vector now falls before the whole form:

```
-(let [[ns kw lis] arg] (do (let [format_in__2__auto__1 "~w ~w " cf__2__auto__
-(if (string? ..) ..)] ((fn ..) ns kw))
+(let [[ns kw lis] arg]
+(do ((let [format_in__2__auto__1 "~w ~w " cf__2__auto__ (if (string? ..) ..)] (fn ..)) ns kw)
```

so the call opens on emitted line 202, which is the line the class records. One
decision, not two.

**The other two sites are in `pprint$pprint_ns_reference$fn__1`, which does not
close.** Its `javap -p -c -constants` delta against the reference goes **269
lines to 257**; what is left is genuine instruction difference in the
`~_`/`~:_` arms of its `loop`, which is the arm-continuation agent's surface.
`pprint$pprint_ns_reference` itself is byte-identical before and after, so the
rule reached a byte-identical class and left it identical.

## 2. `core/Vec` -- the owed measurement, and the interface order refused

The hand patch of the two causes the previous round identified -- (a) the `let`
in argument position at `gvec.clj:234` and `:236`, and (b) the `doto`'s dropped
trailing `G__1` at `:231` -- was AOT'd. **It does not close the class**, and it
takes it almost all the way:

| | `javap -p -c -constants` delta, `#N` and `const__N` normalised |
| --- | ---: |
| base | 250 lines |
| (a) + (b) | **14 lines** |

The 14 are one thing: `public java.util.SequencedCollection reversed()` sits
before `cons(Object)` in our build and after it in the reference. Every
instruction, every constant and every other method matches. `cdelta.py` moves
`4 classes, extra 2, missing 4` to **`3 classes, extra 1, missing 4`** -- the
invented clearing store at 275 is gone, which is the reading that has been stuck
for nine rounds, and `differing=` does not move because the class still differs
on the method order.

**The declared interface order is not the carrier, measured.** Our emitted
`deftype Vec` names its 19 interfaces in a different order from the source's.
Prepending the source's order to the emitted form -- `java.lang.Object
cloiure.lang.IHashEq cloiure.lang.Counted ...  java.util.List` immediately after
the field vector, so `NewInstanceExpr`'s `interfaces` seq sees them in the
source's order first -- and AOT-compiling gives a `Vec` **byte-identical to the
(a)+(b) one**, the same 14-line residue. `class=2718 differing=35` either way.

So the carrier is elsewhere. `NewInstanceExpr.emitMethods` emits the user methods
in `this.methods` order and then walks `this.covariants.entrySet()`, a
`HashMap<IPersistentVector, Set<Class>>` keyed on `msig(m).pop()`. Both
generated methods are covariant bridges; with the same key set a `HashMap` of
two entries iterates identically, so **either the key sets differ or a hash does**,
and neither was established. That is the whole of what is left of `core/Vec`.

## 3. Method

Two corrections this round, both of the same kind. **A rule that fires where
intended and changes nothing means a later stage rebuilds its output** -- the
previous round's finding -- and the stage is `nested`'s escape check falling back
to `chain`. But the conclusion drawn from it, that a rule in `bind` cannot reach
the site, was the opposite of true: `bind` is reached twice and only the second
call's text survives, so the instrument has to be read on the render that is
kept. **Print the value at the seam the text actually crosses** -- one gated
print of `CloiureSugar.arity`'s `body` argument named the shape in one
nine-second per-namespace decompile, where three trace readings inside `bind`
had named a discarded one.
