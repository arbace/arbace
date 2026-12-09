# The `LocalVariableTable` name partition re-derived at `differing=158` (2026-09-07)

Branch `macro-identity-a5f941`, base `04fafdde`, taken in the worktree from a
whole-module decompile of `build/modules/alliin.cloiure` and one `cljhalf.sh`:
`class=2718 differing=158`. `lvtname.py` over the **whole** differing list, not
over a symptom block -- running it over a block is what produced the wrong three
causes at 468 and the wrong fifteen at 435.

**13 classes carry a name difference**, down from 41 at 435. Five causes, and a
class can be in more than one:

| cause | classes | what the table says |
| --- | ---: | --- |
| a binding the reference names and we do not | 8 | `-_`, `-at`, `-compile_effect`, `-xlated_val`, `-snapshot` |
| a `temp__N__auto__` stem renumbering | 2 | `-temp__2__auto__2 +temp__1__auto__1` |
| a destructuring gensym renumbering | 2 | `-map__5 +map__4`, `-seq_7 +seq_3` |
| a name only we carry | 2 | `+b__GT_k`, `+_` |
| a reader gensym renumbering | 1 | `-p1__6_SHARP_ +p1__4_SHARP_` |

The per-class table, with the two-way `javap` delta beside each -- `insn` is
`javap -p -c` with pool indices stripped, `javap` is `javap -p -c -constants`
raw, so `insn=0 javap=0` means the class differs in **nothing but the names**:

| class | insn | javap | difference | cause |
| --- | ---: | ---: | --- | --- |
| `core$add_annotations` | 0 | 0 | `-temp__2__auto__2,3 +temp__1__auto__1,2` | temp stem |
| `main$repl_opt$fn__1` | 0 | 0 | `-p1__6_SHARP_ +p1__4_SHARP_` | reader gensym |
| `main$ex_triage` | 0 | 354 | `-map__5,map__5 +map__4,map__4` | map destructure — **closed**, see below |
| `core$fn$psig__1` | 0 | 66 | `-_` | arm continuation, `NILPOP` (priced at the pool tier) |
| `core$destmap_STAR_$fn__4$fn__1` | 34 | 88 | `-_` | reference-only binding |
| `core$fn__82` | 50 | 120 | `-snapshot +_` | reference-only binding, renamed |
| `core$print_throwable$print_via__1` | 108 | 172 | `-at` | reference-only binding |
| `pprint$base_str` | 117 | 133 | `-xlated_val` | reference-only binding |
| `core$destmap_STAR_$fn__4` | 266 | 266 | `+b__GT_k` | a name only we carry |
| `core$proxy` | 329 | 405 | `-compile_effect` | reference-only binding |
| `tools/deps/interop$invoke_tool` | 640 | 816 | `-_,_` | reference-only binding |
| `core$destmap_STAR_` | 1073 | 1441 | `-_,_` | reference-only binding |
| `core$generate_class` | 5151 | 5669 | `-_,_,seq_7,temp__2__auto__8 +seq_3,temp__1__auto__1` | four causes at once |

**Two of the 13 are a name difference and nothing else** -- `core$add_annotations`
and `main$repl_opt$fn__1` -- and they are the only two a naming rule alone can
close. Every other row carries an instruction or pool difference that has to go
first, so a name rule aimed at them would close nothing; the eight
reference-only bindings in particular are 34 to 5151 instruction lines apart and
their `_` rows are a symptom of that distance, not its cause.

`main$repl_opt$fn__1` is priced. `p1__N#` is numbered from its position within
the compilation unit, the reference reaches `p1__6#` at `repl-opt`'s
`#(= eval-opt (init-dispatch (first %)))` and we reach `p1__4#`, so two
`%`-taking `#()` forms above it in `cloiure/main.clj` are not resugared. The
file's source has 12 `#(` and the emitted tree has 5; of the five `%`-taking
ones before line 520, the two missing are both `#(dissoc % :in)` inside
`ex-triage`'s `(fn [probs] (map #(dissoc % :in) probs))` at `main.clj:294` and
`:334`. Zero-argument `#()` mints no `p1__` and is not in the count.

`core$add_annotations` is a `temp__N__auto__` *stem* rather than a counter: the
class carries two distinct `temp__NNNN__auto__` stems, `localName` renumbers
them 1 and 2 in order of appearance, and the reference's two rows are stem 2
where ours are stem 1 -- the `if-let`/`when-let` pair being read as the wrong
member.

## What closed

`main$ex_triage` -- `doc/RULES.md`, "A map destructuring whose chain the writer
already flattened is spread before it is matched". Its `javap -p -c -constants`
delta went **354 -> 0** and its names to identical; `differing=` did not move and
`mass.py` did not move, because the class was instruction-identical to begin
with. What is left is two constant-pool entries in the other order and four
`LineNumberTable` rows.
