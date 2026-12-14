# Every nesting lowering in the module, and the three guards priced on it

A print at `CloiureWriter.Fn.cuts`'s `if (low < outer[1])`, whole-module
decompile of `build/modules/alliin.cloiure` at master `d7baacd7`, instrumented
tree `diff -rq`-identical to the uninstrumented one.

`noop` is `low <= top` -- the lowering takes the cut to a line the cursor has
already reached, so the cut becomes a no-op. `kidfirm` is the chosen kid's
`cut[2]`, the emitter's record of "this line is the form's own `LineNumberTable`
row".

| | count |
| --- | ---: |
| lowerings in the module | **133** |
| `noop=false kidfirm=1` | 69 |
| `noop=true kidfirm=0` | **33** |
| `noop=true kidfirm=1` | 16 |
| `noop=false kidfirm=0` | 15 |

So `before = top` refuses 49, `kid[2] == 1` refuses 48, and the two together
refuse 33. `cloiure/core/Vec.equiv`'s is in the 33:
`NEST from=249 to=248 top=248 noop=true kidfirm=0 head=[(= (seq this) (seq o)) :else false)) clo]`

## The 33 by how far they lower

| distance | count |
| ---: | ---: |
| 1 | **16** |
| 2 | 6 |
| 3 | 4 |
| 4 | 1 |
| 5 | 4 |
| 10 | 1 |
| 15 | 1 |

The distance is what separates a real over-run from a kid that merely inherited
the current line. `core_deftype.clj:596`'s
`NEST from=598 to=596 top=596 noop=true kidfirm=0 head=[^java.lang.String (str "No implementatio]`
is distance 2 and the lowering is **right** -- the `str` call's arguments run to
598, so its recorded row over-runs the form by two lines. Vec's is distance 1
and there is nothing to correct.

## What each guard measured

| guard | refusals | `differing` | gained | lost |
| --- | ---: | ---: | ---: | ---: |
| `kid[2] == 1` | 48 | 8 | 0 | 5 |
| `kid[2] != 1 && kid[1] <= top` | 33 | 3 | 1 | 1 |
| the same plus `outer[1] <= top + 1` | **16** | **2** | **1** | **0** |

The first row is the 2026-09-14 reading carried forward; the second and third
were built on top of `CloiureBody.castRow`, whose own measurement is `3 -> 3`,
0 gained and 0 lost.

## The dropped keys, which is why `letOpen` is not the axis

A print at `hits()`'s `repeated()` refusal, same decompile: the whole module
drops **35 keys**. Walking back from each dropped occurrence over its binding
name to a `(let [`, only **two** of the 35 ever occur as a `let`'s first init:

```
DROP key=[(int k)]    spots=5 all=4 letfirst=2
DROP key=[(first fd)] spots=3 all=2 letfirst=1
```

All 33 others are `letfirst=0`. The `let`-placement family was priced at 14 to
24 byte-identical classes lost for a population of three sites, two of which
close for nothing once the missing `record()` offer is supplied.
