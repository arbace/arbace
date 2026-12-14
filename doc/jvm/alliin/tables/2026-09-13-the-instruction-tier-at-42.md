# The instruction and constant-pool tier at 42, and the three it closed (2026-09-13)

Base `4a5aa0aa`. Build, module decompile and AOT all made in this worktree;
`test/cljhalf.sh` over the base decompile reads `class=2718 differing=42`
exactly. The round is `class=2718 differing=39`, **98.56%**, **3 gained, 0
lost**, radius **3 emitted files** (`core.clj`, `gvec.clj`,
`pprint/cl_format.clj`, `core_deftype.clj`).

| | classes |
| --- | ---: |
| base | 42 |
| `(/ 1 x)` inside `/`'s own definition | 41 |
| `RT/doubleCast` and its three siblings resugar | 40 |
| a quoted set inside a call's argument list | **39** |

## The tier re-derived at 42

`javap -p -c -constants` of both builds, with `#N` and `const__N` normalised
away. `POOLIDX` means the instructions are identical once both are normalised;
`CODE` means they are not; `LINESONLY` is the other agent's tranche.

| kind | wrong rows | class | cause |
| --- | ---: | --- | --- |
| POOLIDX | 0 | `core$_SLASH_` | **closed** -- `sugared`'s `defined` guard |
| POOLIDX | 0 | `pprint$convert_ratio` | **closed** -- `RT/doubleCast` not resugared |
| POOLIDX | 0 | `core$emit_defrecord$imap__1$fn__3` | **closed** -- `requote`'s gap heuristic |
| POOLIDX | 0 | `core$condp$emit__1` | EQ-intrinsic collision (write-off, below) |
| POOLIDX | 0 | `pprint$translate_param` | EQ-intrinsic collision (write-off, below) |
| POOLIDX | 0 | `pprint$pprint_ns_reference$fn__1$fn__3` | pool order: two LVT-name `Utf8` against one descriptor |
| POOLIDX | 4 | `pprint$write` | pool index +2 from `#170` on, plus four rows |
| CODE | 2 | `core$with_open` | EQ-intrinsic collision (write-off, below) |
| CODE | 1 | `main$repl` | Cloiure's dead `nop; nop; athrow` tail, arranged differently |
| CODE | 12 | `core$fn__82` | the reader's own `:line`/`:column` over a `def`'s metadata |
| CODE | 13 | `pprint$pprint_ns_reference$fn__1` | a clearing store before `next`, arm continuation shared |
| CODE | 17/16 | `repl$find_doc` | `:when` in a `doseq`, destroyed before the sugar runs |
| CODE | 4 | `pprint$exponential_float` | arm continuation ±1 |
| CODE | 7 | `reflect/AsmReflector$fn__6` | `const__N` reorder **and** instructions from pc 23 |
| CODE | 43 | `core/Vec` | clearing store **and** evaluation order **and** method order |
| CODE | 21 | `core$generate_class` | write-off |
| CODE | 250/252 | `core__init` | `META` write-off |
| CODE | 0 | `core/server__init` | `META`: `sipush 313` against `301`, a `:column` |
| CODE | 0 | `core_deftype__init` | `META`: `sipush 398` against `327`, a `:column` |
| CODE | 0 | `gvec__init` | `const__N` reorder across the whole `__init` |
| CODE | 0 | `pprint/cl_format__init` | `const__N` reorder across the whole `__init` |

Twenty-one classes, of which the four `__init` are the column tax and the
`META` write-off seen from inside `CODE`.

## 1. `core$_SLASH_`: a call with more arguments than the arity being defined

`core.clj:1021` writes `([x] (/ 1 x))` inside `/`'s own `defn` and we emitted
`(cloiure.lang.Numbers/divide 1 x)`. The instructions are identical --
`lconst_1; aload_0; …; Numbers.divide:(JLjava/lang/Object;)` either way,
because `cloiure.core` is already loaded when `core.clj` is AOT-compiled and
`/`'s `:inline` therefore applies. The whole difference is one constant:

```
ref  public static final cloiure.lang.Var const__0;
our  public static final cloiure.lang.Var const__2;
```

`(/ 1 x)` registers the var `/` before its arguments, so `/` is the *first*
constant of the class; `(cloiure.lang.Numbers/divide 1 x)` registers the
literal `1` and leaves `/` to be registered by the variadic arity's
`(reduce1 / …)`, two slots later.

The guard is `sugared`'s `name.equals(this.defined)`, which exists because a
coercion rewritten into the name of the var being defined once left
`unchecked-long` calling itself. **Censused module-wide it is 67 distinct
decisions in 45 classes**, of which **16 have an argument count different from
the arity's parameter count** and only **one has more arguments than the arity
takes**:

```
DEFX name=/ argc=2 mdesc=(Ljava/lang/Object;)Ljava/lang/Object;  cn=cloiure/core$_SLASH_
```

So `beyondArity` -- the call takes more arguments than the enclosing arity has
parameters -- reaches exactly that decision. It is sound rather than
convenient: a call with more arguments than this arity accepts cannot re-enter
this arity, and the parameter count is in the method descriptor.

**The `argc != params` form was scored first and refused.** It reaches 16
decisions in 15 classes, and six of them -- `=`, `==`, `<`, `<=`, `>`, `>=` --
write the *raw* call in their own variadic arity (`(if (cloiure.lang.Util/equiv
x y) …)`), so it would have emitted `(= x y)` where the library writes
`Util/equiv`. The `reduce1`-shaped variadics (`+`, `-`, `*`, `max`, `min`,
`bit-and`, `bit-or`, `bit-xor`) do write the sugar, so the split is real and
`argc > params` is the half that is right for a reason.

`AVAILABLE` had to be relaxed with it. The writer runs the unit twice and a
name enters `avail` only after its own top-level form; the print reads
`beyond=true boot=true avail=false` on the first pass and `avail=true` on the
second, and the pass that emits is the first. It is the right relaxation
anyway: when the name equals `defined` the var **is** the one being defined, so
availability is not in question.

## 2. `RT/doubleCast` and its three siblings

`CloiureConstants.inlined` mapped `booleanCast` and `charCast` to `boolean` and
`char` and left `doubleCast`, `floatCast`, `shortCast` and `byteCast`
unmapped, so `cl_format.clj:657` came out
`(let [d (cloiure.lang.RT/doubleCast x)] …)` where the source writes
`(let [d (double x)] …)`. `castName` already had the full table but is
consulted only when the call is an *argument*; a `let` init is not.

`(double x)` registers one constant more than `(cloiure.lang.RT/doubleCast x)`
-- measured, not deduced, with a five-second AOT of the one function --
so `pprint$convert_ratio`'s only const field moves `const__5` to `const__4`.

**The population is five sites and the census is exhaustive.** Grepping the
emitted tree for `RT/<x>Cast` gives thirteen occurrences: seven are the
`(defn double …)` family's own bodies, where the source writes the raw call too
and the `defined` guard keeps it; one is `cl_format.clj:657`; four are
`gvec.clj:509-512`, the `mk-am` reify bodies, where the source writes
`(~t val#)` and the four classes are byte-identical. The round moved all five
and lost none.

## 3. `requote`'s gap heuristic has exactly one collision

`core_deftype.clj:250` writes `(remove '#{__hash __hasheq} fields)` and we
emitted `(remove #{'__hash '__hasheq} fields)`. A quoted set is one
registration; a set of quoted symbols is three -- one per element and one for
the folded set -- so `core$emit_defrecord$imap__1$fn__3`'s
`#{__hash __hasheq}` moves `const__5` to `const__7`.

`CloiureBody.requote` already decides this from the **constant gap**: the
number of unused constant slots between this const field and the previous one.
If the gap is at least as large as the number of elements, the elements were
individually quoted. Censused over the module with a gated print it is **20
decisions**:

| class | field | wanted | gap | wanted |
| --- | --- | ---: | ---: | --- |
| `core$build_positional_factory` | `const__15` | 2 | 0 | quote |
| `core$destvec_STAR_` | `const__3` | 1 | 3 | bare |
| `core$emit_defrecord$imap__1` | `const__78` | 3 | 1 | quote |
| `core$emit_defrecord$imap__1` | `const__93` | 3 | 0 | quote |
| **`core$emit_defrecord$imap__1$fn__3`** | `const__5` | **2** | **2** | **quote** |
| `core$emit_protocol$fn__2` | `const__0` | 9 | 0 | quote |
| `core$resolve_unqualified_class_tag` | `const__0` | 9 | 0 | quote |
| `core$validate_fields` | `const__1` | 4 | 1 | quote |
| `core__init` | `const__2427` | 2 | 0 | quote |
| **`main$java_loc__GT_source`** | `const__2` | **2** | **2** | **bare** |
| `main__init` | `const__96` | 4 | 0 | quote |
| `pprint/cl_format__init` | `const__177` | 4 | 4 | bare |
| `pprint/cl_format__init` | `const__185` | 4 | 4 | bare |
| `pprint/dispatch__init` | `const__20` | 4 | 4 | bare |
| `reflect/java__init` | `const__3` | 2 | 0 | quote |
| `reflect/java__init` | `const__4` | 2 | 0 | quote |
| `reflect/java__init` | `const__5` | 2 | 0 | quote |
| `reflect/java__init` | `const__98` | 17 | 53 | bare |
| `test/junit__init` | `const__16` | 5 | 0 | quote |

Nineteen of the twenty are right and **the two `wanted=2 gap=2` rows want
opposite answers**, so neither `gap > wanted` nor `below == -1` separates them:
`gap > wanted` breaks four to gain one.

What separates them is **what fills the gap**. In `fn__3` the two unused slots
are the vars `replace` and `remove`, whose calls enclose the set --
`(list* 'new tagname (replace {fld gs} (remove '#{…} fields)))` -- and a var in
call position registers a constant even when direct linking leaves it unused.
In `java_loc->source` the set is the *operator* of `(#{'invoke 'invokeStatic}
method)`, nothing encloses it, and the two unused slots are the two symbols
themselves.

So the rule is: a lifted collection sitting inside a call's argument list has
that call's own var registered above it, and the gap must cover that too.
`CloiureBody.argDepth` counts the enclosing `call()` frames and `requote`
requires `gap >= wanted + (argDepth > 0 ? 1 : 0)`. Scored over all twenty rows
it changes exactly one, and the round's radius in `core_deftype.clj` is that
one site.

## The EQ intrinsic is a collision in the class file, and three classes die on it

`core$condp$emit__1`, `core$with_open` and `pprint$translate_param` are each a
single `const__N` shift with byte-identical instructions, and all three are the
same fact. `cloiure/lang/Intrinsics.java` maps

```
Numbers.equiv(long,long)  -> LCMP, IFNE
Util.equiv(long,long)     -> LCMP, IFNE
Numbers.isZero(long)      -> LCONST_0, LCMP, IFNE
```

so over primitive longs `(== a b)`, `(= a b)` and -- when the second operand is
the literal `0` -- `(zero? a)` all compile to **the same bytes**, and no
invocation survives for the decompiler to read. `CloiureBody.condition` emits
`zero?` when the `LCMP`'s second operand is a zero constant and `==` otherwise;
it never emits `=`, and the library writes `=` 225 times against `==` 11.

- `core.clj:6513-6525` writes `(= 0 n)` three times; we emit `(== 0 n)`, which
  is **+1 registration**, bisected in a five-second AOT that reproduces both
  the reference's `const__13 … const__21` and our `const__14 … const__22`.
- `core.clj:3852` writes `(= (count bindings) 0)`; we emit
  `(zero? (count bindings))`, which swaps two constants.
- `cl_format.clj:1639` writes `(= (.length p) 0)`; we emit
  `(zero? (.length ^java.lang.String p))`, a +1 shift.

**Flipping the intrinsic default is refused on its own numbers.** Per file,
`==` is 11 written against 44 emitted and `zero?` is 33 against 33; the 33
surplus `==` are concentrated in `core.clj` (+10), `gvec.clj` (+9) and
`string.clj` (+9), all three of whose classes are byte-identical today, and the
eleven genuine `==` are not all doubles -- `gvec.clj:458` `(== i cnt)`,
`cl_format.clj:427-429` `(== low-digit 1)` and `core.clj:6794`
`(== 1 (count bucket))` are long comparisons written `==`, and
`core.clj:6794` is constant-first, exactly the shape `condp`'s is. There is no
property of the instruction sequence that tells the three apart.

The only residue in the class file is the **constant gap itself**, which is
what `requote` reads. Recovering the spelling from it means simulating the
analyser's registration order over the whole emitted form, not one collection;
that is the general machine behind this whole tier and it is not a one-round
change.

## What this cost

Two `cljhalf.sh` AOTs to price the hand patches (42 -> 39 before any decompiler
change), three instrumented `-only=cloiure` decompiles for the `requote` and
`sugared` censuses, two whole-module decompiles and two more AOTs to land, and
about a dozen five-second AOTs of single functions in a scratch namespace.

**That scratch harness is the cheap instrument of this round.** A one-file
`.clj` compiled with `cloiure.lang.Compile` against the built module and
`javap`ed reproduces a real class's `const__N` numbering exactly -- it matched
`pprint$translate_param`'s `const__7/8/9/10/12` and `core$condp$emit__1`'s
`const__13 … const__21` on the first try -- so a const-numbering question can
be bisected in seconds instead of being deduced from `Compiler.java`. Every
deduction attempted from the source in this round was wrong; every
bisection was right.

## The tier as the round leaves it, at 39

`class=2718 differing=39` partitions **21 LINESONLY / 14 CODE / 4 POOLIDX**.
The eighteen that are not line rows:

| kind | wrong rows | class | what it wants |
| --- | ---: | --- | --- |
| POOLIDX | 0 | `core$condp$emit__1` | the EQ intrinsic -- write-off |
| POOLIDX | 0 | `pprint$translate_param` | the EQ intrinsic -- write-off |
| CODE | 2 | `core$with_open` | the EQ intrinsic -- write-off |
| POOLIDX | 0 | `pprint$pprint_ns_reference$fn__1$fn__3` | one `Utf8` pair ordered against a descriptor |
| POOLIDX | 4 | `pprint$write` | pool index +2 and four rows |
| CODE | 1 | `main$repl` | the dead `nop; nop; athrow` tail |
| CODE | 12 | `core$fn__82` | the reader's `:line`/`:column` over a `def`'s metadata -- the column tax |
| CODE | 13 | `pprint$pprint_ns_reference$fn__1` | a clearing store, arm continuation |
| CODE | 16 | `repl$find_doc` | `:when` in a `doseq` -- write-off, `doc/DEAD-ENDS.md` |
| CODE | 4 | `pprint$exponential_float` | arm continuation ±1 |
| CODE | 7 | `reflect/AsmReflector$fn__6` | `const__N` reorder **and** instructions from pc 23 |
| CODE | 43 | `core/Vec` | three independent decisions; a rule reaches at most one |
| CODE | 21 | `core$generate_class` | write-off |
| CODE | 250 | `core__init` | `META` write-off |
| CODE | 0 | `core/server__init` | `META`: `sipush 313` against `301` |
| CODE | 0 | `core_deftype__init` | `META`: `sipush 398` against `327` |
| CODE | 0 | `gvec__init` | `const__N` reorder across the whole `__init` |
| CODE | 0 | `pprint/cl_format__init` | `const__N` reorder across the whole `__init` |

Six are write-offs with a probe behind each, four are the `META`/column tax
seen from inside `CODE`, and `core/Vec` is priced at one of three.
**`pprint$pprint_ns_reference$fn__1$fn__3` is the only one in the tier that has
had no probe**: its single difference is `invokeinterface #103` against `#101`
for the same `IFn.invoke:(OO)O`, because the reference's pool carries the
`Utf8` for the locals `format_in__2__auto__1` and `cf__2__auto__1` **before**
the `(Object,Object)Object` descriptor and ours carries them after -- an
emission-order fact about which method requests the descriptor first, with
every instruction already identical.

### Gate

```
RESULT round 1 alliin.cloiure java half: class=812  differing=0  source=183 differing=0
RESULT round 1 alliin.cloiure clj half: class=2718 differing=39  source=45 differing=45
RESULT round 1: total=2155 differing_class=0 differing_java=0
class names reference-only=16 round-only=0      reflection 37 / 37
cljround 117 of 117 instruction identical, 117 byte identical, 100.00% inverted
         byte baseline 41: 41 match, 0 newly differ; instruction baseline 6: 6 match, 0 newly differ
cljsubst 45 of 45      behave differ=0 ph=0 meta=0 val=0 over 626 calls + 1518 var shapes
sweeps rt / rtg / cljaot / alliin-all: 0 errors across 0 files, 0 regressed
placeholder census 0
mass.py   classes=42 total-delta=1264  ->  classes=39 total-delta=1264
cdelta.py 4 classes, extra 2, missing 4, net -2  ->  unchanged
```

Mass and `cdelta` unchanged is the right report for this round: all three
classes closed carried **no opcode delta at all**.
