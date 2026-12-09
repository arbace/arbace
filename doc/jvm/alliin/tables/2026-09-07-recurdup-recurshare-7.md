# `RECURDUP` and `RECURSHARE` at `class=2718 differing=164`: seven classes, a hand patch each (2026-09-07)

Branch `recurdup-third` off master `d6fec9be`, worktree
`agent-a405a697d8458dbb2`. **The base re-derived in this worktree is 164, not
the 165 the brief carried.** One whole-module decompile of this worktree's own
build plus `cljhalf.sh` over it; `test/classify/mass.py` over that differing
list gives `classes=164 total-delta=2042`:

| family | classes | delta |
| --- | ---: | ---: |
| `RECURDUP` | 6 | 983 |
| `META` | 4 | 650 |
| `OTHER` | 147 | 334 |
| `SLOTS` | 6 | 44 |
| `RECURSHARE` | 1 | 31 |

The population is the seven `RECURDUP`/`RECURSHARE` classes. `core$generate_class`
at 875 is 86% of it and is the settled write-off refuted from three directions;
the reachable remainder is **139 over six classes**, and every one of the six is
priced below by a hand patch to the emitted `.clj`, measured with `cljone.sh`
against `build/modules/alliin.cloiure` and then `cmp`d.

| mass | class | family | the hand patch | after |
| ---: | --- | --- | --- | --- |
| 875 | `cloiure/core$generate_class` | RECURDUP | -- | settled write-off |
| 42 | `cloiure/pprint$pprint_ns_reference$fn__1` | RECURDUP | hoist the shared `(recur (next args))` out of the two `(when (next args) …)` guards, then out of the `(if (sequential? arg) …)` and its `let` | **42 -> 26 -> 18**, no close: the residue is 18 units of pure slot difference at slots 3, 4 and 6 |
| 42 | `cloiure/core$destmap_STAR_$fn__4` | RECURDUP | hoist the binding rather than the `recur`: `(let [b->k (if (symbol? bb) (assoc b->k bb bk) b->k)] (recur …))` | **42 -> 0 and byte-identical** once the emitter rather than the hand patch places the lines |
| 31 | `cloiure/repl$find_doc` | RECURSHARE | write the `doseq`'s `:when` back | **31 -> 0, byte-identical** |
| 10 | `cloiure/string$escape` | RECURDUP | hoist the shared `(recur (inc index) buffer)` out of the `if-let` | **10 -> 0**, one `LineNumberTable` row |
| 9 | `cloiure/core$filter$fn__2` | RECURDUP | hoist out of the `dotimes` body's `when` | **9 -> 0** |
| 5 | `cloiure/main$repl` | RECURDUP | hoist out of `(when (need-prompt) (prompt) (flush))` | **5 -> 0**, one `LineNumberTable` row |

**Five of the six reach `delta 0` under a two-line rewrite of the emitted text,
and three of those five are the same rewrite.** The population is not a wall.

## What each of the six wants, and who owns it

| class | the rule | where it lives |
| --- | --- | --- |
| `repl$find_doc` | reconstruct the `doseq` `:when` | **blocked**: no text discriminator, and the bytecode fact (`armsRecur`) cannot cross into `CloiureSugar` without the fold being removed first, which breaks `doseq`'s `alike`. `doc/DEAD-ENDS.md` |
| `core$destmap_STAR_$fn__4` | drop `letBind`'s `readsFree` guard | landed here; the class closes |
| `core$filter$fn__2` | `splitRecur` accepts a bare `(recur …)` arm under `armsRecur` and `walkStep` | landed here; `delta 0` and the `dotimes` resugars, the class still differs on lines |
| `pprint$pprint_ns_reference$fn__1` | the same, three times over | landed here for two of the three; the class ends as `SLOTS` |
| `main$repl` | `splitRecur` descends a nested trailing `do` | priced, unbuilt |
| `string$escape` | lift `splitRecur`'s `__auto__` gate **and** widen `CloiureSugar`'s `if-let` matcher to `(let [temp X] (do (if temp …) TAIL))` | the sugar seam |

**The write-off this population had was from the continuation side and the
liveness side; this is the third direction and it does not confirm one.** Five
of the six emitted bodies are two lines away from the reference's instructions,
and the two that stay open stay open for a reason named in another agent's seam
rather than for a reason in this one.
