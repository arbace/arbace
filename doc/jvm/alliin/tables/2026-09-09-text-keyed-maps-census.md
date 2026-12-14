# The text-keyed map family, counted (2026-09-09)

`doc/tables/2026-09-09-text-keyed-maps.md` enumerated every map in the Cloiure
emitter keyed on rendered text and named five as **exposed with no symptom**:
`letPairs` and `letOpens` (keyed on `name + " " + body`, `put`, last wins) and
`letSlots`, `letStarts` and `letEnds` (keyed on the bare binding name). This is
the census that puts numbers behind them, and the symptom that did arrive --
which turned out to be in a **sixth** map the audit had listed as *by design*.

## The five exposed maps, write side and read side

One instrumented whole-module decompile of `alliin.cloiure`
(`--thread-count=1`, a `getenv`-gated print at each `put` and each read). The
five are **instance** fields of `CloiureBody`, so a collision is always within
one rendered body; a key string is counted once per map.

| map | colliding keys | **disagreeing keys** | distinct keys read | **read while dirty** |
| --- | ---: | ---: | ---: | ---: |
| `letPairs` | 1339 | **49** | 847 | **30** |
| `letOpens` | 1339 | **50** | 48 | **1** |
| `letSlots` | 666 | **157** | 168 | **38** |
| `letStarts` | 665 | **161** | 777 | **134** |
| `letEnds` | 665 | **98** | 777 | **70** |

*Colliding* is a write over an existing entry, *disagreeing* a write of a
different value, *dirty* a read of a key that had already taken a disagreeing
write in that same body. Raw write collisions are 274656 and raw reads 107500,
both dominated by re-rendering rather than by duplication, which is why the
table counts keys.

**Every one of the five is genuinely exposed and none reads clean.** The
smallest, `letOpens`, is read at one dirty key module-wide; the largest,
`letStarts`, at 134. The mechanism the audit named is real and the population is
not empty -- but no defect has been attributed to any of the five yet, so they
stay documented rather than fixed, on the terms `spans()`, `rows()` and
`pinned()` are kept: **a latent defect with the mechanism named costs a lookup
when its symptom arrives, and the `seconds` diagnosis then cost one print.**

## The symptom that arrived is in `PLACED`/`SECOND`, which the audit called safe

`core$generate_proxy$gen_method__1`, four wrong rows, `110 -> 108`. The audit
marked `PLACED` **by design** -- `record()` promotes a colliding key to `SECOND`
and keeps the first line, and `hits()` disambiguates by occurrence. It is only
by design **where the reader disambiguates**, and `CloiureSugar.earliest` does
not.

`core_proxy.clj`'s `gen-bridge` (`:67`) and `gen-method` (`:85`) are two nested
fns of one `let` and render into one body text. `(count ptypes)` is written at
`:77` inside the first and at `:110` inside the second, so one key carries
`places=77` and `seconds=[77, 110]`; `(.loadArg gen i)` likewise carries
`places=78`, `seconds=[78, 111]`. A print at `earliest`'s lookup:

```
EARX start=4182 line=78 occ=2 sec=[78, 111] key=(.loadArg ^cloiure.asm.commons.GeneratorAdapter gen i)
WRX rekey.folded line=77 len=155 key=(dotimes [i (count ptypes)] (.loadArg … gen i) (…/emitBoxReturn …
```

`rekey`'s `folded` branch has no span of its own, so it descends into the
consumed expansion's surviving sub-forms and takes the line of the one at the
**earliest position**. That is `(count ptypes)` inside `gen-method`'s copy, and
`places.get` hands back **77** -- the *other* body's line. The `dotimes` head is
then cut to 77, which the cursor is already past, and it is left at the end of
108.

## The rule

`ranked(src, key, at)`: when a key has a `seconds` set and occurs in the body
text exactly as many times as it has recorded lines, the occurrence at `at`
takes the line of the same rank. That is `hits()`'s third branch, applied to the
one reader that had no disambiguation -- the `contAt` pattern, giving the reader
the fact it already has, which here is the sub-form's own offset. A key
disambiguated this way is also no longer ambiguous, so it becomes eligible for
`best[2]`, the unambiguous floor `rekey` compares against.

## Scoring, both joins

| join | count |
| --- | ---: |
| sites where `ranked` returns a different line from `places.get` | **146**, 114 distinct keys |
| emitted files whose text moves | **1** -- `cloiure/core_proxy.clj` |
| byte-identical classes moved | **0** |

145 of the 146 are bare atoms and short calls (`to_types` 8, `nil` 5, `send` 4,
`agents` 4) whose disambiguated line never becomes the earliest position of a
folded form, so the choice is taken and discarded. The one that propagates puts
`(dotimes [i (count ptypes)]` on 110, which is the source's own text:

```
< (.loadThis ^…GeneratorAdapter gen) (do (dotimes [i
< (count ptypes)]
---
> (.loadThis ^…GeneratorAdapter gen) (do
> (dotimes [i (count ptypes)]
```

Measured by decompiling the module twice from one build, the rule behind an
environment gate, and `diff -rq` between the two trees.
