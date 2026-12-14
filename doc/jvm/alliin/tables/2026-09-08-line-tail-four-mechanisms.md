# The forward-reachable line tail, four mechanisms at 143 (2026-09-08)

Branch `lines-record-aed29a` off master `c7a785b2`, worktree
`agent-aed29abc635eef494`. Base re-derived here: **`class=2718 differing=143`**.
Every number below is one whole-module decompile of this worktree's own build
and the `cljhalf.sh` AOT of it, or 45 per-unit decompiles that reproduce it.

The five classes an earlier agent hand-patched to 138 partition into four
mechanisms, all on the **recording** side. Two are rules now.

| mechanism | classes | population build-wide | verdict |
| --- | --- | --- | --- |
| `hits()` drops a key on an occurrence-count mismatch | `core$generate_class$fn__5`, `$fn__6` | **100 keys**, 81 surplus / 19 deficit | rule, `143 -> 141`, 2 gained 0 lost; 1 of the 81 fires |
| a rowless parent takes the row at its own first offset | `core$seque` | 10 emitted files move | rule, `143 -> 142`, 1 gained 0 lost |
| a placement whose key stops occurring | `core$to_array_2d` | 31.1% of 35343 placements name text that no longer occurs | open |
| a placement never recorded | `core/reducers$fn__6` | not counted | open |

Composed: **`class=2718 differing=140`, 3 gained, 0 lost.**

## The occurrence-count mismatch, in full

Dumped from `hits()` behind `ALLIIN_HITS`, once over a whole-module decompile
and once over 45 per-unit decompiles; both give **100 distinct keys**, 81 with
more occurrences than recorded lines and 19 with fewer. Per file:

| file | keys | file | keys |
| --- | ---: | --- | ---: |
| `genclass.clj` | 27 | `core_proxy.clj` | 3 |
| `core.clj` | 13 | `pprint_base.clj` | 2 |
| `cl_format.clj` | 13 | `zip.clj` | 1 |
| `gvec.clj` | 12 | `core/server.clj` | 1 |
| `pretty_writer.clj` | 10 | `java/*.clj` | 3 |
| `main.clj` | 10 | `core_deftype.clj` | 1 |
| `pprint/dispatch.clj` | 4 | | |

The shapes run from `3 spots / 2 lines` (23 keys, the mode) to `12 / 4`. Only
one key -- `genclass.clj`'s `(.loadArgs ^cloiure.asm.commons.GeneratorAdapter
gen)` at `9 / 7` -- passes `repeated`, the test that the surplus occurrences are
a duplicated subtree rather than distinct sites sharing text.

**Aligning the rest is measured, not argued.** Unguarded tail alignment reads
`143 -> 149`: two gained and eight lost, the eight all `core.clj`
(`core$defmulti`, `core$reify__1` … `$reify__7`). `core.clj`'s thirteen keys are
`(first fd)`, `(next fd)`, `(first sigs)`, `(first fdecl)`, `(first options)`,
`(next options)`, `(first body)`, `(first references)`, `{}`, `[]` and `(% x)`
twice -- seven `(first fdecl)` sites for five lines is seven different sites,
and no ordinal alignment of them means anything. Head alignment is worse on the
one key that is a duplication: 2 of 7 right against 7 of 7.

## The rowless raise, and why it is not the clamp

`doc/tables/2026-09-07-rowless-forms.md` priced four ways of pushing a rowless
parent's line **down** to its children; the widest was `+6 / -13` and the one
that landed, variant D, gained 2. `core$seque` wants the opposite. The `new`
opcode of `(LinkedBlockingQueue. (int n-or-q))` inherits the enclosing `(if …)`'s
line 5541; the `(int n-or-q)` inside it writes 5543, which is the form's own
line in `core.clj`. `soleRow` raises to it only when **every** row strictly
inside the exprent's spanning range carries that one line -- one line means the
whole form sits on one source line, two means the arguments span lines and there
is no evidence left.

Radius: `core.clj`, `core_deftype.clj`, `core_proxy.clj`, `core/reducers.clj`,
`core/server.clj`, `genclass.clj`, `gvec.clj`, `java/browse.clj`, `java/io.clj`,
`string.clj`. One class gained, none lost.

## `core$to_array_2d`: the key that stops occurring

`core.clj:4020` is `(when xs`, and the placement is recorded at 4020 for the
whole `(if xs (do …) nil)` text. Our emitted text writes `(if xs` at the end of
4016 and `(do (cloiure.lang.RT/aset ret (int i) (to-array (first xs)))` at 4019,
so the reference's 4021 and 4022 land on 4019 and 4020. The placement is right
and `at = -1`: a `recur` rewrite changed the key's text and `rekey` is not
invoked for it. `rekey`'s ordinary path is healthy -- over `pprint` and `core`,
43051 forms carry a span, 758 go through `folded`, 599 hit their key, 51 of 51
forms opening `(cond ` hit, and `merged` orphans 2 -- so what is missing is a
`rekey` call on the rewrite, not a repair to `rekey`.

## `core/reducers$fn__6`: no placement at all

`(extend-protocol CollFold nil (coll-fold [coll n combinef reducef] (combinef)))`
at `core/reducers.clj:314-318`. The reference's `invokeStatic` carries
`314:0 318:3 318:6`; we place the arm only at 314, which is the
`extend-protocol` form's own line, and emit `(combinef)` on 314. **That is the
same shape `soleRow` closes for a `NewExprent`**: the exprent's first offset
carries the enclosing line and the rows strictly inside it agree on 318. Whether
extending `soleRow` past `NewExprent` pays is unmeasured; the radius will be far
wider than ten files.
