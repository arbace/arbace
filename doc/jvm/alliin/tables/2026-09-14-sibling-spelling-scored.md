# The sibling-spelling discriminator, scored over all 78 ambiguous sites

Base: master `fc58fd85`, `test/cljhalf.sh` reads `class=2718 differing=5
round-only=0 reference-only=16 caused=0`. The five are `core$condp$emit__1`,
`core$with_open`, `core/Vec`, `core__init` and `pprint$translate_param`.

## The population

An **ambiguous site** is a place where the emitted tree spells an intrinsic
`lcmp` comparison `(== a b)` or `(zero? a)`, either of which the source could
equally have written as `(= …)`. Over the 45 emitted `.clj` there are **78**:
45 `(== ` and 33 `(zero? `.

Compared line by line against the shipped library -- comments and string
literals stripped, both sides' line numbers being the same by construction --
**40 sites are spelled differently from the source**: 35 `(== ` for `(= )`, 2
`(zero? )` for `(= … 0)`, 2 `(pos? )` for `(> … 0)`, 1 `(neg? )` for `(< … 0)`.
The aggregate matches the earlier count exactly: `(== ` 45 emitted against 11
written.

## The ceiling

Patching all 40 sites to the library's spelling in the emitted tree and
AOT-compiling reads **`class=2718 differing=3`, 2 gained, 0 lost** --
`core$condp$emit__1` and `pprint$translate_param`. `core$with_open` needs its
line move as well and `core/Vec` its fifteen rows, so the family's whole
reachable gain at this master is **two classes**.

## The four numbers, per gate

| gate | sites | classes | byte-identical today | right / wrong | AOT |
| --- | --- | --- | --- | --- | --- |
| A: class's pool has a real 2-arg `Util.equiv` | 26 | 6 | 3 | 12 / 14 | `5 -> 5`, **2 gained 2 lost** |
| B: A, and no real 2-arg `Numbers.equiv`, and `zero?` only over a call | **13** | **3** | **0** | **12 / 1** | **`5 -> 3`, 2 gained 0 lost** |

Gate A split by token is `(== )` 11 right / 4 wrong and `(zero? )` 1 right /
10 wrong. Its two losses are `core$mod` and `pprint$format_ordinal_english`;
its third byte-identical class, `string$trim_newline`, fires and **does not
change bytes**, which is the join that decides and cannot be reasoned out.

Gate B's one wrong is `gvec.clj:458`, where the library writes `(== i cnt)` and
`(= o (.nth this i))` in one `cond`; it is inside `core/Vec`, which differs
anyway, and no class-file fact separates the two clauses.

## What the class file records, and what it does not

`Compiler.ObjExpr` names a constant field `const__<i>` from the constant's index
in the `constants` vector and `emitConstants` writes a field only for a *used*
constant, so an unused var registration shows as a **gap**. `core/Vec` before
and after the rule, against the reference:

| | `const__N` fields |
| --- | --- |
| reference | `1 6 12 17 28 34 41 43` |
| round, master | `1 6 13 18 29 35 43 45` |
| round, with the rule | `1 6 12 17 28 34 42 44` |

Four of the six wrong field names close. The one extra registration left is
`gvec.clj:294`'s `(pos? (.count this))` for the source's `(> (.count this) 0)`,
and there is **no pool evidence for it**: every `>` in `Vec` is in test position
and intrinsifies, so the class registers `cloiure.core/>` with no methodref.

## `core/Vec`'s rows at this master

With the rule the wrong-row multiset is **15 ref-only and 15 round-only**, the
set `doc/tables/2026-09-14-vec-rows-and-the-vague-chain.md` names:
`equals` pc 2 (173) and 163 (181), `hasheq` pc 4 (200), `valAt` pc 10 (315),
`invoke` pc 10 (326), `hashCode` pc 52/58/61 (193/194/193), `arrayFor` pc
90-115 (352, six rows) and `equiv` pc 148 (248). Three mechanisms: `seconds`
polluted across top-level forms, the form's head left at the end of the previous
line, and a call whose arguments span two source lines.
