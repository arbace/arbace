# No thunk is missing, and `cl_format__init` is the ordering write-off (2026-09-08)

Branch `thunk-aed29a` off master `b1c99137`. **Base re-derived: `class=2718
differing=124 caused=0`.** No decompiler change. Both remaining sized targets of
the `CODE` tier are read to the bottom and neither is a missing construct.

## `pprint$fn__7`, delta 82 -- six sites on both sides

The reading that this class lacks a keyword-lookup thunk came from a
`SequenceMatcher` hunk, and it is wrong. Counted directly:

| | reference | ours |
| --- | --- | --- |
| `__site__N__` fields | `0 1 2 3 4 5` | `0 1 2 3 4 5` |
| `__thunk__N__` uses, in order | `0 0 1 1 2 2 3 3 4 4 5 5 0 1 2 3 4 5` | identical |

**Nothing is missing and nothing is renumbered.** The class-name count is
`reference-only=16 round-only=0`, so no class failed to appear either -- the
distinction the nine lost `reify__N` thunks turned on, where the only measure
that saw the loss was that count.

**The real difference is the `condp` expansion's scope.**
`pretty_writer.clj:127-133` is

```
(defmethod write-token :indent-t [^Writer this token]
  (let [lb (:logical-block token)]
    (ref-set (:indent lb)
             (+ (:offset token)
                (condp = (:relative-to token)
                  :block @(:start-col lb)
                  :current (get-column (getf :base)))))))
```

and we emit the `condp` **expansion** with its `(let [pred__1 =] …)` hoisted
above the `(ref-set …)`:

```
(let [lb (:logical-block token)] (let [pred__1 =]
  (ref-set (:indent lb) (+ (:offset token)
    (let [expr__1 (:relative-to token)] (if (pred__1 :block expr__1) …))))))
```

The reference binds `=` immediately around the `condp`, which is why its
`getstatic const__:Var; invokevirtual Var.getRawRoot; astore_3` appears at pc
124 and ours does not. So `pprint$fn__7` is **`condp` not resugared**, plus the
expansion's binding at a wider scope than the form it came from -- a `sunk`-style
scope question, not a code-generation one.

## `pprint/cl_format__init`, delta 13290 -- the same constants in a different order

The seven `__initN` methods exist on both sides and the split is at the same
places by count; the boundaries move only because the constants before them are
of different sizes (`__init0` ends at pc 2745 in the reference and 2888 in
ours, `__init1` 4235 against 4176, and so on, with `__init3` and `__init6`
identical).

**Every kind of constant is built the same number of times on both sides**, which
is what makes it an ordering difference rather than a `META` presence one:

| constant | ref-only lines | our-only lines |
| --- | ---: | ---: |
| `RT.keyword(String,String)` | 421 | 421 |
| `class java/lang/Object` | 167 | 167 |
| `Integer.valueOf(I)` | 142 | 142 |
| `Symbol.intern(String,String)` | 138 | 138 |
| `class cloiure/lang/AFn` | 118 | 118 |
| `RT.map(Object[])` | 82 | 82 |

Symmetric to the line. So this is the same fact as `core__init`'s standing
write-off -- the same constants, registered in a different order, every
subsequent index shifted, and the whole method text moving with it. It is one
class, and it falls under the ordering bound priced this week at **1822
byte-identical classes at risk against eleven gains**.

## What the `CODE` tier is left with

Of the ten "real" targets, three were the `sunk`/`CLEAR`/`NILPOP` cluster, three
plus eight were the constant-ordering question now priced and closed, and these
two are a `condp` resugar and the ordering write-off. That leaves
`core$emit_defrecord` (delta 4, closure-constructor argument order) and
`test/junit$message_el` (16, a statement moved) as the only unexplained
members, both of them ordering questions under the same bound.
