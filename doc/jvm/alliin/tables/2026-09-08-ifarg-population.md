# The `if` in argument position, after `core$cond` closed (2026-09-08)

`test/classify/ifarg.py <ref> <round>` counts, per method, the conditional
branch targets reached with a non-empty operand stack -- an `if` whose value is
being built onto a stack the enclosing expression owns. Taken over
`build/modules/alliin.cloiure` against `build/rounds/1/build/modules/alliin.cloiure`
at `class=2718 differing=153`:

```
ref classes=3546 sites=1254 ; round classes=3530 sites=1248
lost_sites=7 gained_sites=1
```

The 16 missing round classes are the known `core$eval5NN` that `definline`
creates and no class file records.

**The whole front is four methods.**

| sites | class | method | cause |
| --- | --- | --- | --- |
| ref 1 round 0 | `cloiure/core/server$remote_prepl$fn__1` | `invoke()` | **corrected 2026-09-08**: this row read "the one remaining placeholder" from a stale note. The census is **0** -- `grep -rho ':reason "[^"]*"' --include=*.clj` over a fresh decompile of master `0d534c8d`'s own build returns nothing. What is left in this method is not a placeholder; the lost site is uncharacterised. |
| ref 6 round 3 | `cloiure/pprint$compile_directive` | `invokeStatic` | `cl_format.clj:1708`'s outer `let` and its nested one. `params (if def …)` comes back right; three of the six targets are an `if` we write at binding or statement position where the source wrote it inside an expression. Uncharacterised beyond that. |
| ref 4 round 1 | `cloiure/reflect/AsmReflector$fn__6` | `invoke` | the same shape, uncharacterised. |
| ref 27 round 28 | `cloiure/pprint$exponential_float` | `invokeStatic` | the *other* direction -- one target we reach with a stack the reference reaches empty. This is `doc/OPEN-THREADS.md`'s "A leading exprent of an if-region rendered as a value belongs above the enclosing form", priced by hand patch at mass **86 -> 2** and closing **no** class, because the residue is a clearing store on the exit path. |

**`cloiure/core$cond` is off this list and it was on it.** It is byte identical
as of the `argHoist` rule (`doc/RULES.md`, "An `if` in argument position is
spliced into the continuation it was lifted out of"), which is why the four that
remain are the front. The rule fires at **exactly one site in the whole clj
half**: `diff -rq` of a base decompile against the ruled one over all 45 emitted
files names `cloiure/core.clj` and nothing else.

**The census of the reference alone is 3546 classes, 452 with sites, 1254
sites**, and 75 of the 153 differing classes carry at least one. That is a
containment count and not a reachable population -- 71 of the 75 have the same
site count on both sides, so their difference is elsewhere.

**Two gates on `argHoist` are deliberately tight and their populations are
unmeasured**: `bareThrow` on the arm that does not fall through, and
`count(cut, value) == 1` on the sub-form the `if` is spliced into. Widening
either is a reordering change, and a reordering rule that fires in a class that
already matches can only lose it.
