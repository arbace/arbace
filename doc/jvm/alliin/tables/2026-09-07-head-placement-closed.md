# Head placement closed by census: three heads, 0 reachable cuts (2026-09-07)

Branch `lines-head-a1bd90` off master `5c70a5d4`, worktree
`agent-a1bd9064902829acf`. Base re-derived in this worktree with one whole-module
decompile of its own build and `cljhalf.sh` over that same tree: **`class=2718
differing=157`**, not the 158 the brief carried. Every number below comes from
that build; the two census decompiles were run `-thread-count=1` so the dump's
offsets index the text they describe, and the two emitted trees are `diff -rq`
identical.

## The lost-cut census re-derived, and the head share is 654 rather than 1180

`emit` is instrumented at its entry with the cursor line and the cut count, and
at every cut it declines with `cut[1] < out.line`. Build-wide over all 45
namespaces: **2064 placing `emit` calls, 2183 lost cuts** -- the same 2183 the
build-wide census reported, so the instrument reproduces it.

The three-way split is by where the cursor was **when `emit` began**, which is
the only test that separates a wrong head from an arbitration loss:

| | cuts | share |
| --- | ---: | ---: |
| `want < entry` -- the cursor was already past before a character was written | **654** | 30.0% |
| `want == entry` -- a no-op at entry, passed by a cut that fired later in the same `emit` | 423 | 19.4% |
| `want > entry` -- blocked by a cut that fired in the same `emit` | 1106 | 50.7% |

**The 69.9% the brief's slice attributed to head placement is 30.0%.** The slice
read the cursor at the moment each cut was declined rather than at `emit` entry,
so every cut lost behind an earlier *firing* cut was charged to the head that
opened the block. Tagging the cursor's last mover makes the same mistake in the
other direction: `emit`'s own `out.to(cut[1])` does not retag, so before the
`"cut"` tag was added 1347 losses read `arityN` and after it 0 did.

The 654 by writer: **441 top-level forms, 178 function bodies, 35 the file
header**. Their depth below the cursor is long-tailed -- 68 at one line, 318 at
twenty or more.

## Probe 1: `arityLine` is never above its own body's cuts -- 0 of 1605

At every `Fn.write` arity placement the dump records the class, the arity index,
`at` (post-`leading` decrement), `this.start`, `this.end`, the cursor, `leading
(cuts)`, the **minimum line any cut in the body asks for**, and the cut count.
Over **1605 arity placements**:

| | placements |
| --- | ---: |
| `lo >= at` -- no cut wants a line below the one the arity opens at | 1270 |
| no cuts at all | 335 |
| **`lo < at` -- the arity opens below a cut it could have served** | **0** |

`arityLine` has nothing to give. The reading holds either side of the `at--`
adjustment: where `at == leading(cuts)` fires the decrement, `lo` is `at + 1`;
where it does not, `lo >= at`.

Of the 1605, **75 open with `at <= out.line`** -- the cursor was already at or
past the arity's own line and the head joins it. That is the monotone floor
arriving at the arity, not a wrong `arityLine`.

## Probe 2: the landed `def` head rule transplanted to the `closed` path is inert -- 0 of 321

`CloiureWriter.write`'s plain-`def` arm opens the form at its first `settled`
cut when that is below `topLine`, above `previous` and above the cursor, and pads
the close back to `topLine`. The non-`def` top-level arm -- the one that calls
`closed(...)` -- has no such rule. Transplanting it verbatim (cuts computed
before the `gap`, `shut = Math.max(end, at)`, the settled list handed to `emit`)
compiles, is `shape ok`, and **changes not one file**: `diff -rq` over the two
whole-module decompiled trees names **0** differences.

A dump at the decision says why, over **321 `closed` placements**:

| | placements |
| --- | ---: |
| `open <= previous` -- the wanted line belongs to the previous top-level form | 146 |
| `open >= at` -- the first settled cut is not below the form's own line | 91 |
| the form has no cuts | 72 |
| `open <= out.line` -- the cursor is already there | 12 |
| **would fire** | **0** |

Using the raw minimum instead of `settled`'s first cut is also **0**: 44 of the
91 have a raw cut below `at`, and every one of the 44 fails `> previous` or
`> out.line`.

The 146 are not a head defect either. **128 of them read `previous == open`
exactly** -- the cut wants the line the previous form was opened on -- and 63
read `out.line == open`, where the cut would have been a same-line no-op.

## Probe 3: `topLine` never overshoots a `defn` -- `at == fn.start` at all 663

The reader binds `LINE` after it has read a form, so a `def`'s recorded line is
where its form **ends**; that is the fact the landed plain-`def` rule is built
on. It does not reach the `defn` path. A dump at the `fn != null` arm records
`at`, `top.line`, `fn.start`, `fn.end`, the cursor and `previous` for every
function written with a placement. Over **663 placements, `at == fn.start` at
663 of 663** -- `topLine` falls through to `fn.start` (or `top.line` equals it)
for every one, so the `gap` before `Fn.write` opens the form at the fn class's
own `SourceDebugExtension` start line and the `out.to(this.start)` inside
`Fn.write` never moves the cursor at all. The `"fnstart"` tag appears on **0**
lost cuts.

## So the whole of the 654 is the monotone floor

Three heads, three direct probes, 0 reachable placements between them. Every one
of the 654 head-attributable lost cuts is a cursor that a *previous* form,
arity or header left too low for the head to serve -- and `to()` is
forward-only by construction. The population belongs to whoever raises the
floor, not to `arityLine`, `bodyLine` or `topLine`.

## The class-entry line re-derived at 157: 25 classes, 21 of them the write-off

`javap -p -c -l -constants` over both builds, comparing the **pc-0 row of every
method** rather than only `<init>`'s, over the 157 differing classes: **25
classes**, down from the 27 recorded at base 166. The two that closed are
`core$fn__88$fn__1$fn__1$fn__1` and `$fn__2`, the `doseq` expansion's `try`
thunk. What is left is

| class | ref | our | cause |
| --- | ---: | ---: | --- |
| 21 `cloiure/pprint$fn__*` | 1367-1591 | 1327 | the `DEFDIRECTIVES` write-off, priced three ways |
| `core$destmap_STAR_$bk__1` | 4482 | 4487 | our nested `let` chain against the source's single `let` |
| `core$fn__82$fn__1` | 7249 | 7248 | the bootstrap version form; a forward-only cursor cannot serve both of `core$fn__82`'s 7250-before-7249 rows |
| `core$load_all$fn__1$fn__1` | 6036 | 6037 | `dosync`/`binding` emitted unexpanded |
| `main$repl$fn__2` | 416 | 417 | the zero-argument `#()` reader-metadata write-off |

Every one of the five causes is already priced in
`doc/tables/2026-09-07-class-entry-27.md`. Nothing in the class-entry population
is a head-placement question.
