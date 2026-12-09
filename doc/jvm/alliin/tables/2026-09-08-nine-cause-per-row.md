# The nine `cl_format` classes left after the resugar, a cause each (2026-09-08)

Master `3bd8ca0d`, `class=2718 differing=102`. Thirty classes lived in the
`(defdirectives …)` form; the resugar closed 21 and left nine. Their 38
differing rows, joined to the pipeline stages by `(unit, reference line)` over a
single-threaded `PIPEDUMP` decompile whose tree is `diff -rq`-identical to the
uninstrumented one.

| class | rows | reference -> ours | stage |
| --- | --- | --- | --- |
| `pprint$fn__26` | 5 | 1367->1368, 1369->1368, 1367->1369, 1367->1370, 1367->1371 | `fire` |
| `pprint$fn__26$fn__2` | 3 | 1367->1368 | `fire` |
| `pprint$fn__26$fn__3` | 3 | 1367->1369 | `fire` |
| `pprint$fn__26$fn__4` | 3 | 1367->1370 | `fire` |
| `pprint$fn__26$fn__5` | 3 | 1367->1371 | `fire` |
| `pprint$fn__41` | 4 | 1495->1496 | `fire` |
| `pprint$fn__43` | 4 | 1515->1514, 1518->1514 | `floor` |
| `pprint$fn__46` | 9 | 1533->1532, 1536->1532, 1539->1532 | `floor` |
| `pprint$fn__50$fn__1` | 4 | 1563->1564 | `dup` |

| stage | rows |
| --- | --- |
| `fire` -- a cut with that line fired, and the row is still wrong | **21** |
| `floor` -- the cut was dropped at the monotone floor | **13** |
| `dup` -- the key occurs more than once and was dropped | 4 |

**Nothing here is a missing placement.** The prior distribution for the block
these came out of was no-placement 48.5%, dup 20%, miss 17%; the residue is the
opposite, and the reason is that the resugar gave the enclosing form its lines,
so the evidence now reaches `cuts()` and the question is what the emitted text
looks like.

## Eight of the nine are one cause: the `cond` chain is emitted as nested `if`

`cl_format.clj:1362` is

```
1366    (do
1367      (cond
1368        (first (:base params))     #(format-integer (:base %1) %1 %2 %3)
1369        (and (:at params) (:colon params))   #(format-old-roman %1 %2 %3)
1370        (:at params)               #(format-new-roman %1 %2 %3)
1371        (:colon params)            #(format-ordinal-english %1 %2 %3)
1372        true                       #(format-cardinal-english %1 %2 %3))))
```

and we emit `(if (first (:base params)) #(…) (if (and …) #(…) …))` broken across
1367-1371. The reference records **1367** for all five `#()` classes and for
four of `fn__26`'s own rows, because `cond`'s expansion carries the macro call's
line and a `#()` read by `FnReader` is built with `RT.list` and carries **no
`:line` of its own** -- it inherits whatever line is in effect. Our `if` chain
has no macro call, so every `if` we break onto a line owns that line. `fn__41`
is the same fact one line up: its `cond` sits on the `let`'s line 1495 and its
first clause on 1496, and we open the `cond` at 1496.

`fn__43` at 1514 and `fn__46` at 1532 are the same shape from the other side:
there the reference gives the *tests* their own lines -- 1515 and 1518, 1533,
1536 and 1539 -- and we put the whole chain on the `cond`'s line, with the cuts
for those lines dropped at the monotone floor.

`fn__50$fn__1` alone is a duplicate key at 1563.

## Why `cond` declines, and what a widening would reach

`CloiureSugar.cond` walks the `if` chain and refuses at

```java
if (!isCall(rest, "if", 4) || line <= 0 || lineOf(rest, places) != line) {
    return f;
}
```

-- every nested `if` must carry the *same* recorded line as the outer one. That
holds when the whole `cond` call is on one source line and fails when its
clauses are spread over several, because our placement for a nested `if` picks
up the clause's line rather than the `cond`'s.

**Instrumented over a whole-module decompile the refusal fires 59 times**, in
`cloiure.pprint` 39, `cloiure.core` 11, `cloiure.string` 4 and one each in
`zip`, `main`, `java.basis.impl`, `datafy` and `data`. By nested-minus-outer:

| delta | sites |
| --- | --- |
| +1 | 12 |
| +2 | 19 |
| +3 | 3 |
| +4 | 9 |
| +5 | 2 |
| +7, +11, +29 | 1 each |
| negative (-2, -4, -7, -8) | 9 |

So a widening to "the nested `if` may be at or below the outer's line" reaches
**48 sites in 8 namespaces**, of which the nine classes here are about five.
That is a module-wide radius against a nine-class target and it has not been
scored per class, which by the standing bound is what has to happen before it is
built.
