# The closure capture order at 44, and the three probes behind it (2026-09-13)

Base `7fa6fa70`. Build, module decompile and AOT all made in this worktree;
`test/cljhalf.sh` over the base decompile reads `class=2718 differing=44`
exactly. The round is `class=2718 differing=42`, **98.45%**, **2 gained, 0
lost**, radius **1 emitted file** (`core_deftype.clj`).

| | classes |
| --- | ---: |
| base | 44 |
| a `let` sunk into a spliced argument of a syntax quote | **42** |

## 1. `core$emit_defrecord` and `$ilookup__1`: capture order is text order after all

The two classes are one mechanism and the field declaration names it:

```
ref  java.lang.Object base_fields;   java.lang.Object tagname;
our  java.lang.Object tagname;       java.lang.Object base_fields;
```

`ObjExpr` collects closed-overs in first-reference order, so the question is
which name our emitted form mentions first. **It is `tagname`, and the previous
round's measurement that said otherwise was taken over the wrong region.** The
source nests the binding inside the third template:

```clojure
`(getLookupThunk [this# k#]
   (let [~'gclass (class this#)]
     (case k#
           ~@(let [hinted-target (with-meta 'gtarget {:tag tagname})]
               (mapcat (fn [fld] ...) base-fields))
           nil)))
```

and we hoisted that `let` to wrap the whole `(conj m ...)`, which puts
`{:tag tagname}` ahead of the two `valAt` templates that mention `base-fields`.
A hand patch moving the `let` back around the `mapcat` closes **both** classes,
0 lost -- priced before any decompiler change.

### Why `CloiureBody.sunk` stopped one level short

A gated print of the descent, on the one body:

```
SUNKX enter name=hinted_target spots=1 earlier=550 mine=800
SUNKX step start=0    head=[      quoted=false
SUNKX step start=61   head=conj   quoted=false
SUNKX step start=664  head=seq    quoted=false
SUNKX step start=669  head=concat quoted=true
SUNKX step start=795  head=list   quoted=true
SUNKX step start=801  head=seq    quoted=true
SUNKX step start=806  head=concat quoted=true
SUNKX step start=964  head=list   quoted=true
SUNKX step start=970  head=seq    quoted=true
SUNKX step start=975  head=concat quoted=true
SUNKX step start=1030 head=mapcat quoted=true
SUNKX step start=1038 head=fn     quoted=true   -> UNSUNK, return null
```

So `sunk` **returns null**: it descends one level past the form it wants and
then refuses, because the `UNSUNK` test is applied to the form it has already
entered rather than to the child it is about to enter. The `let` in the output
therefore came from a different producer, not from a partial sink.

`QUOTED` is `{"seq", "concat", "list"}` -- the *raw* macroexpansion of a syntax
quote, because `sunk` runs in `CloiureBody`, before `CloiureSugar` puts the
backquote back. Every argument of a `concat` in that expansion is **evaluated**
code, so `~@(mapcat ...)` is an ordinary call and a `let` around it is legal.

**The rule is one condition wide.** `spliced` records that the descent has
passed from a quote-expansion head into a child that is not one, and when it
has, a child whose head is in `UNSUNK` stops the descent at the parent instead
of refusing the sink:

```java
boolean deep = spliced || QUOTED.contains(at) && !QUOTED.contains(kid);
if (UNSUNK.contains(at) || deep && start > 0 && UNSUNK.contains(kid)) {
    if (UNSUNK.contains(at) && (!"let".equals(at) || start == 0)) {
        return null;
    }
    break;
}
```

Outside a syntax-quote expansion nothing changes, which is why the radius is one
emitted file. The resugaring then writes it back as
`~@(let [hinted_target ...] (mapcat ...))` unaided.

## 2. The eleven raw `RT/aget`/`RT/aset` sites are not a `sugared()` refusal

Carried on the record as an unexplained residue of `sugared`'s
`name.equals(this.defined)` guard. It is neither that guard nor the
`AVAILABLE` one: **`runtime()` is never called for those eleven sites, and
neither is `invocation()`.** A print at `runtime`'s entry for every
`cloiure/lang/RT` `aget`/`aset` fires **38 times module-wide and 0 with
`boot=true`**; relaxed to every invocation named `aget`/`aset`, 18, still none
of them the eleven. A print of every invocation inside the bodies that carry
them names the cause in one line:

```
INVX cn=cloiure/lang/RT name=classForName args=1 boot=true defined=aget lit=cloiure.lang.RT
INVX cn=cloiure/lang/Reflector name=invokeStaticMethod args=3 boot=true defined=aget
```

`aget`'s `:inline` is `(. cloiure.lang.RT (aget ~a (int ~i)))`, `RT.aget` is
overloaded on its first parameter, and the argument is an untyped local, so the
call compiles **reflectively**. The text `(cloiure.lang.RT/aget array (int idx))`
comes out of `reflected()`, which never consults the `aget` sugar at all, and
the emission is correct: our slash form re-resolves to the same reflective call,
which is why the hand patch that rewrote all eleven gained and lost nothing.

`core$_SLASH_` is a different fact and stays open: `core.clj:1021` writes
`([x] (/ 1 x))` inside `/`'s own definition, `defined` is `/`, and the guard is
the one that exists because `unchecked-long` was left calling itself.

## 3. `core$slurp`: the third narrowing exists, at 23 decisions, and it is not enough

Scored offline against the previous round's whole-module `RAWX` dump (19502 raw
entries in 1942 bodies; the reconstruction reproduces both published figures
exactly).

| rule | entries | bodies |
| --- | ---: | ---: |
| R1 a non-firm placement consumes a line a later **firm** placement owns | 2396 | 595 |
| R2 R1 **and** a later placement wants a lower line | 857 | 239 |
| R3 R2 **and** it is the body's **first** raw entry | **23** | **23** |
| R3' R3 and the lower line is exactly one below | 10 | 10 |
| R4 every non-firm entry on that line before the victim, in an R3 body | 47 | 23 |

So the brief's bar is met -- under a hundred decisions -- and the rule still
should not be built as it stands, for two measured reasons.

**R3 alone does not give `core$slurp` the shape the hand patch proved.**
Dropping position 11 leaves position 42 claiming 7146 on the same terms, so the
cursor still reaches 7146 before the `with-open` form's 7145 and the class stays
wrong in a different place. R4 is the smallest rule that can reach it.

**And 21 of the 23 bodies are in classes that already match.** Only
`core$slurp` (7146) and `core$condp$emit__1` (6528) are in the differing 42 --
`test/junit$message_el` (the `element-content` body) closed last round -- so R4
changes 47 decisions across 23 bodies to gain at most two classes while putting
twenty-one byte-identical ones at risk. That is the `set!` reading's arithmetic
again and it is refused on the same terms. The 23 are listed in the run's
`score3.py` output; the largest cluster is six `cloiure.core.reducers`
folder/reducer bodies, all currently byte-identical.

## What this cost

Four `-only=cloiure/core` decompiles for the aget probes (one minute each), one
instrumented whole-module decompile for the `sunk` descent, one clean
whole-module decompile of the rule, two `cljhalf.sh` AOTs, and one hand patch.
Two shapes of the new condition were refused by `shape.sh` before any build:
both wrote two `break`s in one `if`-chain and came back as
`label135: if (...) ... break label135; ... break;`, whose labelled break
targets the `break` that follows it and so reads as non-equivalent to the
source. It was not probed further, because folding both exits into one `if`
with a single `break` is `shape ok` -- but **a second `break` in an if/else
chain inside a `while (true)` is a shape this decompiler does not reproduce**,
and that is worth knowing before writing one.
