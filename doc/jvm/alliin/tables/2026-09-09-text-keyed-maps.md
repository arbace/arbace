# Every map in the Cloiure emitter keyed on rendered text, and which are exposed (2026-09-09)

**A map keyed on rendered emitted text is unsound wherever one body can render
twice**, and three instances have now been found the expensive way: `seconds`
read live instead of from the snapshot (`46ed927c`, worth 3 classes),
`hits()`'s `at == text.lastIndexOf(key)` uniqueness test (the whole of the
`genclass` label family), and `contAt` keyed on the rendered tail with
`putIfAbsent` (`413d0e23`, worth 1 class and 46 rows). This is the audit that
enumerates the rest, in one pass and with no build.

**The hazard is precise.** `doseq` emits its body in both arms of its expansion,
`case` duplicates an arm per key, and `ifCore` renders a continuation into each
arm, so *one source form can be rendered two or more times inside one method's
text*. Any map from that text to a per-occurrence fact -- an offset, a slot, a
scope -- then has one entry for several answers.

## Keyed on rendered text

| map | value | on collision | verdict |
| --- | --- | --- | --- |
| `PLACED` | line | `record()` promotes to `SECOND`, keeps `first()` | **by design** -- this is the family's origin and its mitigation |
| `SECOND` | all lines | accumulates | by design |
| `EXACT`, `PINNED` | membership | idempotent add | **safe**: no per-occurrence value to lose |
| `SPANS` | `[from, length]` | `note()` writes `{-1, -1}` when they disagree | **fails safe**: the cost is a lost span, never a wrong one |
| `COLUMN` | column | keyed on `line + " " + text` | **safe**: the line disambiguates the copies |
| `letPairs` | slot | `put`, **last wins** | **exposed** -- the `contAt` shape exactly, first-wins replaced by last-wins |
| `letOpens` | LVT start | `put`, **last wins** | **exposed**, same key `name + " " + body` |
| `contAt` | continuation offset | keeps every offset, `outside` asks for a `ceiling` | fixed `413d0e23` |
| `operatorEnds` | `Set<Integer>` | `computeIfAbsent(...).add` | safe: multi-valued already |

## Keyed on a binding name

A name is not rendered text, but it recurs across copies for the same reason and
carries the same hazard.

| map | value | on collision | verdict |
| --- | --- | --- | --- |
| `letSlots` | slot | `put`, last wins | **exposed** -- `gen`, `pclasses`, `m` occur in both `doseq` copies with different slots |
| `letStarts`, `letEnds` | LVT start/end | `put`, last wins | **exposed**, same reason |
| `ROWS` | `[start, end]` | `note()` poisons to `{-1, -1}` | fails safe |
| `UNBOUND` | destructured name | a second differing write collapses to `"_"` | **fails safe, explicitly** -- `core.clj:7255`'s `snapshot` came back `_` |
| `SPLITS`, `MERGES` | membership of `"a b"` pairs | idempotent add | safe |
| `slotNames`, `loopNames`, `loopInits` | keyed on the **slot**, not the name | -- | safe |

## Not keyed on text at all

`env`, `envForms`, `proxyForms`, `proxyNews`, `defForms`, `sites`,
`breakRests`, `loopBindings` are `IdentityHashMap` on `Exprent`/`Statement`;
`reads`, `envHits`, `classVars`, `seqs`, `arrays`, `thunkVars` are keyed on
`VarVersionPair`; `basisNames`, `lvtNames`, `captureNames`, `thunks` and
`CloiureUnit.names` map class-file names to source names and have one answer by
construction. `CloiureWriter.Fn.table` is `unit.names`.

## The five that are exposed, and what each would cost

**`letPairs` and `letOpens`** are read at `CloiureBody:1013` and `:1019` to
recover the slot and the opening offset of a `let` binding from its rendered
`name + " " + body`. Two copies of one binding write the same key with different
slots and different starts, and the second write wins. That is the same defect
`contAt` had, differing only in which occurrence survives -- and `contAt`'s
first-wins version passed one site *by accident* for a whole session before it
was caught, so last-wins is no safer.

**`letSlots`, `letStarts` and `letEnds`** are read at `:713`, `:948`, `:1013`,
`:1019`, `:3742`, `:3815` and `:8645`, keyed on the bare binding name. Every
duplicated body writes them twice, and shadowing writes them twice without any
duplication at all.

**Counted on 2026-09-09**: `letStarts` 161 disagreeing keys of 665 colliding and
134 read while already disagreeing, `letSlots` 157 and 38, `letEnds` 98 and 70,
`letOpens` 50 and 1, `letPairs` 49 and 30 --
`doc/tables/2026-09-09-text-keyed-maps-census.md`. The symptom that arrived that
day was not in any of the five but in `PLACED`/`SECOND`, marked *by design*
above, which is safe only where the reader disambiguates: `CloiureSugar.earliest`
did not, and `ranked` is the fix.

**None of the five has a symptom yet**, which is exactly what was said of
`spans()`, `rows()` and `pinned()` when the live-read family was found -- and
`seconds` produced one two rounds later. They are recorded here as latent
defects with the mechanism named, so that the next symptom costs a lookup rather
than a session.

**The pattern to apply when one appears**: give the map every answer rather than
one, and let the reader choose by the fact it already has -- `contAt` became a
`Map<String, TreeSet<Integer>>` whose reader asks for a `ceiling` against the
scope end, and that is five lines.
