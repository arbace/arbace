# The three "missing construct" classes are three known families (2026-09-08)

Branch `missing3-aed29a` off master `d4652a24`. **Base re-derived: `class=2718
differing=124 caused=0`.** No decompiler change and **no probe armed**: each of
the three was read as a possible wrong emission first, and none is one.

The instrument is a per-method `SequenceMatcher` over `javap -p -c -l
-constants` with `#N` and `const__N` normalised away, reporting each hunk the
reference has and we do not with the enclosing method and the source line in
force.

## `cloiure/core/Vec`, delta 238 -- the `let` in argument position

The missing `checkcast "[Ljava/lang/Object;"; lconst_1; RT.intCast(J)I` is at
`gvec.clj:233-236`, and **the coercion is not dropped**. The source writes

```
(new Vec am (inc cnt) shift (.pushTail this shift root tail-node)
     (let [tl (.array am 1)] (.aset am tl 0 val) tl) (meta this))
```

with the `let` **inline as the fifth argument**, and we emit

```
(let [tl (.array am 1)] (do (.aset am tl 0 val) (Vec. am (inc cnt) shift (.pushTail …) tl (meta this))))
```

with it hoisted above the constructor. Every instruction is present on both
sides -- our emitted text contains `(cloiure.lang.RT/aset ^objects G__1 1 …)`
with its cast, and `lconst_1; RT.intCast(J)I` is how Clojure compiles the
literal `1` to `RT.aset(Object[],int,Object)` -- and only the **order** differs.
That is `CloiureBody.sunk`'s `let`-in-an-argument family, whose third arm landed
at `458 -> 456` and whose natural widening dies at 21 byte-identical classes.

**This is the class the `gen-class` precedent warned about and it is clear**: a
dropped `RT.intCast` would show as a *missing* cast in the emitted text, and the
text has it.

## `cloiure/core$print_throwable$print_via__1`, delta 104 -- the clearing store

At `core_print.clj:517`, `(when-let [at (:at %)] …)`. The reference emits
`dup; ifnull; getstatic Boolean.FALSE; if_acmpeq; aload_2; aconst_null; astore_2;
pop` -- the clearing store **inside the truthy test's failing arm** -- and we
emit `aconst_null; astore_2` **before** the test. Same instructions, different
position. That is the `CLEAR` family that `clears.py` and `cdelta.py` measure,
and a scope question rather than a missing construct.

## `cloiure/tools/deps/interop$invoke_tool`, delta 632 -- an extra `pop`

At `interop.clj:59` and `:60`, `_ (when (:debug opts) (println …))`. The
reference has `goto 404` where we have **`pop; goto 406`**: we discard a value
the reference does not, and every later offset shifts by one, which is what
inflates the delta to 632 over what is really two sites. That is `NILPOP`, the
truthy fold's discarded `aconst_null; pop`, already a named family.

## What this leaves

**None of the three is a wrong emission**, so nothing was armed in `behave.sh`
and the battery stays at 626 calls, `differ=0 ph=0 meta=0 val=0`. Each belongs
to a family that already has a name and a measurement history:

| class | family | prior measurement |
| --- | --- | --- |
| `core/Vec` | `sunk`, the `let` in an argument | landed at `458 -> 456`; widening dies at 21 |
| `core$print_throwable$print_via__1` | `CLEAR` | `cdelta.py`'s two columns are the arbiter |
| `tools/deps/interop$invoke_tool` | `NILPOP` | written off alone once, reopened as a third disjunct |

So the ten "real" `CODE` targets are nine after this reading, and three of them
were already the `sunk`/`CLEAR`/`NILPOP` cluster rather than new ground. The
eleven-class ordering reading -- eight renumberings plus three declaration
orders, one cause seen twice -- remains the largest single prize in the tier.
