# `CloiureWriter.Fn.hits()`, every key evaluation partitioned (2026-09-06)

Master `0c2220ad`, base decompile of `build/modules/alliin.cloiure` taken in
worktree `agent-a7b8f53a57a0891db`, `cljhalf.sh` on it reporting
`class=2718 differing=247`. One instrumented whole-module decompile prints one
line per key `hits()` looks at: the token-occurrence count, the substring
occurrence count, the `seconds` set size with and without the `([{#` gate, the
number of times `record`/`pin` placed the text (the tally) and its distinct
count, the line, and the bound. 24310 evaluations. `in-differing` counts the
classes of the bucket that are in the base's differing list; every other class
of the bucket is byte-identical today and can only be lost.

| verdict | keys | classes | in-differing |
| --- | --- | --- | --- |
| FIRE-single (one occurrence, one line) | 18194 | 1178 | 111 |
| FIRE-seconds (counts agree, paired by position) | 601 | 250 | 45 |
| REFUSE atom, no `seconds` entry, tally != occurrences | 1520 | 562 | 77 |
| REFUSE atom, `seconds` entry, occurrences > distinct lines | 1484 | 465 | 77 |
| REFUSE at a `cuts()` site that passes `seconds = null` | 889 | 211 | 22 |
| REFUSE atom, occurrences == distinct lines (variant B fires these) | 585 | 329 | 59 |
| REFUSE atom, no `seconds` entry, tally == occurrences (multiset) | 285 | 189 | 28 |
| REFUSE on line <= 0 or line > bound | 239 | 74 | 5 |
| REFUSE bracketed, no `seconds` entry, tally != occurrences | 191 | 98 | 17 |
| REFUSE bracketed, `seconds` count != occurrences | 159 | 96 | 21 |
| REFUSE atom, `seconds` entry, tally == occurrences (multiset) | 112 | 88 | 15 |
| REFUSE bracketed, no `seconds` entry, tally == occurrences (multiset) | 48 | 28 | 1 |
| REFUSE bracketed, `seconds` count != occurrences, tally == occurrences | 3 | 3 | 0 |

Readings.

**The `seconds` channel is not passed at three of the four `cuts()` call
sites.** `CloiureWriter.Fn.write` is the only caller that hands `hits()` a
`seconds` map; the plain-`def` value path, `closed()` and the bootstrap
`rendered` path all pass `null`, because `CloiureNs.Top` carries `places` and
`exact` and no second-line map at all. That is 889 refusals in 211 classes, 22
of them differing. It belongs with `writeBootstrap` and the plain-`def` path
rather than with `hits()`.

**3005 keys are ambiguous by construction**, the first two REFUSE rows: their
occurrence count matches neither the number of distinct lines recorded nor the
number of placements, so no rule that pairs occurrences with placements by
counting can reach them.

**Every reachable bucket is dominated by classes that already match.** The
largest, 585 keys in 329 classes, has 59 differing and 270 byte-identical.
Measured, the widening that fires those 585 gains 3 classes and loses 12
(`doc/DEAD-ENDS.md`, "`hits()` and the `seconds` map").

**The monotone half of a token match is inert.** Keys with exactly one token
occurrence and more than one substring occurrence -- what master refuses and a
token match would fire -- are **469 firings in 309 classes**, and firing all of
them changed no verdict: variant A gained 0. `cloiure/math$sin`'s `a`,
`cloiure/main$repl` at 15 keys and `cloiure/main$script_opt` at 12 are the head
of that list.
