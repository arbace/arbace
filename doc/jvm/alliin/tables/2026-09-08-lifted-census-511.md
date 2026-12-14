# `lifted`'s non-inert prefix, the whole population (2026-09-08, base `27541414`, `differing=131`)

One instrumented whole-module decompile, `getenv`-gated print at `lifted`'s pair
loop, tree `diff -rq`-identical to the uninstrumented base. Every call in which
at least one part before the `(let [` is **not** `inert` -- the population the
`opensEmpty`/`opensBefore` rule of `doc/RULES.md` was built for.

| | sites |
| --- | --- |
| calls with a non-inert prefix (`loose > 0`) | **511** |
| some bound name does **not** open at operand-stack depth 0 | 103 |
| every bound name opens at depth 0 | **408** |
| a non-inert skipped part with no usable `SPANS` entry (`blind >= 1`) | 352 |
| all skipped parts have a known span, so `before` is usable | 159 |

**The exprent route is not a substitute for `SPANS`.** Deriving the bound from
`InvocationExprent.getLstParameters()` rather than from the skipped part's text
requires `parts.size() - 1 == lstParameters.size()`, and that holds at **16 of
511**; at the other 495 the emitted text's top-level parts and the invocation's
parameters do not correspond, so `argStart` returns -1. The text and the exprent
tree are not in one-to-one correspondence at a Cloiure call site and a rule
cannot assume they are.

## `sunk`'s own population, for comparison

Same method, dump at `sunk`'s firing site: **18 sites in 12 classes** over the
whole clj half, and the operand-stack depth at the sunk binding's row start is
**1 or more at every one** -- 1 at nine, 3 at three, 4 at two, and 2, 5, 6 and 21
at one each. A gate refusing at depth 0 is inert on that population by
construction, which is why the `sunk` mirror priced in `doc/OPEN-THREADS.md` was
never built.

## `spanMin`: the widening that reaches the 352, and reaches nothing

A part with no `SPANS` entry is assembled text rather than an exprent's
rendering, so its span can be recovered from its own sub-forms: take the minimum
known start over the top-level children, recursively. Built, `shape ok`, and
measured against a decompile made in the same worktree:

```
radius       0 emitted files
cljhalf      class=2718 differing=131  before and after
```

**Completely inert.** Either the recursion finds no known span inside the part,
or the candidates it unlocks fail `opensEmpty` or `opensBefore` anyway. Not
landed.
