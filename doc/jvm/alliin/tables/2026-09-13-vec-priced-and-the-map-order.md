# `core/Vec` priced to six causes, the harness's missing control floor, and a
# map literal ordered by its own rows (2026-09-13)

Base `be80a540`, worktree `vec-order-census`, branch `vec-order-census`. Every
build, decompile and AOT in this worktree, against this worktree's own
`build/modules/alliin.cloiure` as the reference. **The base is
`class=2718 differing=33`, not the banner's 34** -- `be548fa9` and `13de1d86`
closed `core$asm_type` and `pprint$pprint_ns_reference$fn__1$fn__3` after the
banner was written.

| | classes | mass | cdelta |
| --- | ---: | ---: | --- |
| base `be80a540` | 33 | `classes=33 total-delta=1264` | 4 classes, extra 2, missing 4 |
| the map-order pair | **32** | `classes=32 total-delta=1264` | 4 classes, extra 2, missing 4 |

1 gained, 0 lost, `33 -> 32`, **98.82%**. The emitted radius over the whole
module is **one file**, `cloiure/genclass.clj`, one form.

## 1. A full AOT of the clj half is five seconds, not three minutes

`test/cljhalf.sh` is `tar`, one `cloiure.lang.Compile` and 2718 `cmp`
subprocesses. The `Compile` is **4.5 seconds** for all 32 namespaces; the rest
is the shell. Replacing the `cmp` loop with one Python pass makes a whole clj
half measurement -- `class=`, `differing=`, round-only and reference-only class
names -- cost **5.3 seconds** end to end, against the three to forty minutes
every previous round paid. That is what made everything below affordable: the
`core/Vec` cause list is six hand edits and six AOTs, and the hand-edit proof of
the rule is two more.

The script is `.tmp/fastaot.sh` plus `.tmp/cmpall.py` in this
worktree; it is four lines of `tar` and a `java`, and it belongs in `test/`
next round.

## 2. `iterate.sh` and `cljhalf.sh` compile the round with a different module
## graph than `make.sh` builds the reference with, and `core/Vec` is the one
## class that sees it

`make/make.sh` stage two passes **`--limit-modules java.base`**; so do
`cljone.sh`, `cljsubst.sh` and `behave.sh`. `iterate.sh` and `cljhalf.sh` do
not. **Compiling the shipped `.clj` sources without the flag gives
`class=2734 differing=1`, and the one class is `cloiure/core/Vec.class`;
with it, `differing=0`.** So the round-trip's clj half has had no zero control
floor, and one of the classes it reported was the flag.

The mechanism is `Compiler$NewInstanceExpr.emitMethods`, which emits the user
methods and then walks `this.covariants.entrySet()`. `Vec` has two covariant
bridges, `IPersistentCollection cons(Object)` and
`SequencedCollection reversed()`; with the full module graph resolved they come
out in the other order. **The previous round's reading -- that the carrier is
"why two covariant bridges leave a `HashMap` walk in the other order" -- is
answered: it is the walk, and what moves it is the flag rather than anything in
the emitted source.** `(deftype Vec ...)`'s declared interface order was already
eliminated; so is the emitted source, because compiling `cloiure.core` **from
the shipped sources** without the flag reproduces the round's order exactly.

Both scripts now pass it. **It changes nothing else**: over the emitted tree the
differing list is byte-for-byte the same list of 35 with and without, because
`core/Vec` differs for other reasons anyway.

## 3. `core/Vec` is six emission causes and none of them is reachable this round

Hand-edited cause by cause against the `javap -p -c -constants` delta, `#N` and
`const__N` normalised, each step one 5-second AOT:

| | delta |
| --- | ---: |
| base | 250 lines |
| (a) the `let` in argument position at `gvec.clj:234`/`:236` | |
| (b) the `doto`'s dropped trailing `G__1` at `:231` | 14 lines |
| (c) `--limit-modules java.base` | 0 lines of *method order*, 38 bytes |
| (d) eight `(== …)` where the source writes `(= …)` | |
| (e) `(pos? (.count this))` for `(> (.count this) 0)`, `(neg? i)` for `(< i 0)` | |
| (f) `(cloiure.lang.RT/object_array 32)` for `(object-array 32)`, four `RT/aclone` for `aclone` | **0 lines** |

With all six the `javap -p -c -constants` output is **identical**, and 108 lines
of `javap -l` remain: line rows only. So the class needs seven decisions, and
(d), (e) and (f) are the **comparison-resugar and inlined-var families**, which
carry no class-file evidence at all.

That last claim is now measured rather than argued. A `CONST` print in
`Compiler.registerConstant`, over a hybrid tree of the shipped sources with only
`gvec.clj` replaced, names every constant the analyser registers in order:
the reference registers `#'cloiure.core/=` where we register `#'cloiure.core/==`
**and then `=` as well**, `#'cloiure.core/>` where we register `pos?`,
`object-array` and `aclone` where we register nothing. The instructions are
identical at every one of those sites -- both spellings inline -- so the only
trace is the `const__N` **numbering**, which is exactly the family CLAUDE.md
prices at 1822 byte-identical classes at risk for 11.

**(a) and (b) were therefore not built.** They are correct and they gain
**0** classes: with both, and with the flag, `core/Vec` still differs on (d),
(e), (f) and its line rows. The brief asked for them; the measurement is the
reason not to spend a reordering rule's risk on them.

## 4. The rule: a map literal of more than eight pairs is ordered by its own
## line rows, even when some pairs have none

`CloiureBody` already reorders such a map -- `byLine(items, 2)` at the
`RT.map`/`mapUniqueKeys` render, gated on `items.size() > 16`, which is the
reader's array-map/hash-map threshold and therefore exactly the case where the
text order does not reach the class file. It **refused whenever any one pair had
no row of its own**:

```java
if (best == 0) {
    return items;
}
```

`genclass.clj:84`'s `prim->class` has 17 pairs, of which nine are
`Integer/TYPE`-shaped `getstatic`s with no row and eight are
`(Class/forName "[I")` calls with one each. One lineless pair refused the whole
map, so it came out in the reader's hash order on one line and `genclass__init`
carried **eight wrong rows**, every one of them 85 against a wanted 87, 89, 91,
93, 96, 98, 100 and 102.

Dropping the refusal lets a lineless pair sort as line 0, which the existing
insertion sort keeps stable, so the nine `TYPE` pairs stay in hash order at the
front and the eight calls come out in **exactly the source's order**. Proven by
hand edit before it was written: the emitted text with the pairs in that order
and a newline before each call closes the class, `33 -> 32`.

**That alone was still inert, and the second half is why.** The reorder landed
and the form still came out on one line. A gated print at the plain-`def` cut
path named it in one per-namespace decompile:

```
DEFCUT at=85 lim=103 declared=false valued=true raw=33 settled=4 rising=false
  [262,87] [287,85] [293,85] [300,89] [325,85] [331,85] [339,91]
  [364,85] [370,89] [379,93] [404,89] [418,96] ... [535,102] [560,85]
```

The eight call cuts are `87 89 91 93 96 98 100 102` and perfectly monotone; what
is not monotone is everything between them -- the map's own line 85 on each key,
and four stray placements at `'doubles`, `'bytes` and two string constants
carrying 89 and 96. `rising(raw)` is therefore false and the branch
`valueCuts = table != null || rising(raw) ? raw : Collections.emptyList()`
discards **every** cut in the form.

`emit` already skips a cut whose line is at or below the cursor, so passing the
raw list through a greedy monotone filter is what `emit` would have done anyway:

```java
valueCuts = table != null || rising(raw) ? raw : climbed(raw);
```

**Scored at the decisions it changes**: over the whole module the two changes
together alter **one emitted file and one form**, `diff -rq` between the base
decompile and the new one naming `cloiure/genclass.clj` and nothing else. So
`rising(raw)` is false with a non-empty `raw` in exactly one plain-`def` form in
the library, and the wide reading of this change -- "drop the `rising` gate" --
has a module-wide population of one.

## 5. The front re-censused at 32

Tiers: `CODE` means `javap -p -c -constants` differs once `#N` and `const__N`
are normalised; rows are an ordered multiset per method, never through a map
keyed on pc.

| tier | code | wrong rows | rows | class | cause |
| --- | ---: | ---: | ---: | --- | --- |
| CODE | 98210 | 250 | 283 | `core__init` | the `META` write-off |
| CODE | 13244 | 0 | 81 | `pprint/cl_format__init` | `DEFDIRECTIVES` write-off |
| CODE | 1658 | 21 | 552 | `core$generate_class` | write-off |
| CODE | 1642 | 0 | 9 | `core_deftype__init` | |
| CODE | 407 | 17 | 32 | `repl$find_doc` | arm continuation (owned) |
| CODE | 233 | 13 | 40 | `pprint$pprint_ns_reference$fn__1` | arm continuation (owned) |
| CODE | 228 | 39 | 414 | `core/Vec` | six causes, section 3 |
| CODE | 220 | 7 | 14 | `reflect/AsmReflector$fn__6` | `const__N` order |
| CODE | 206 | 0 | 15 | `core/server__init` | |
| CODE | 130 | 0 | 19 | `gvec__init` | |
| CODE | 67 | 1 | 39 | `main$repl` | Clojure's dead `nop; nop; athrow` tail |
| CODE | 48 | 12 | 23 | `core$fn__82` | the reader's `:line`/`:column` over a `def` |
| CODE | 36 | 4 | 106 | `pprint$exponential_float` | |
| CODE | 22 | 2 | 20 | `core$with_open` | `const__N` order, closed at 1822 to 11 |
| LINES | 0 | 19 | 116 | `main$ex_triage` | `cond->`, refused |
| LINES | 0 | 6 | 6 | `core$fn__82$fn__1` | the atom lift, `settled()` |
| LINES | 0 | 6 | 85 | `core/VecSeq` | two doubled pcs and three off-by-one |
| LINES | 0 | 4 | 31 | `pprint$write` | pool index order beside the rows |
| LINES | 0 | 3 | 3 | `main$repl$fn__2` | the free-no-op carve-out, a `fn`'s own line |
| LINES | 0 | 3 | 21 | `pprint$pprint_let$fn__1` | |
| LINES | 0 | 2 | 14 | `core$build_positional_factory` | syntax-quote template sub-form lines |
| LINES | 0 | 2 | 9 | `core$slurp` | owned |
| LINES | 0 | 1 | 10 | `core$array_map` | a doubled pc |
| LINES | 0 | 1 | 41 | `core$derive` | `or`'s `let` |
| LINES | 0 | 1 | 8 | `core$seq_to_map_for_destructuring` | a doubled pc |
| LINES | 0 | 1 | 6 | `java/io$escaped_utf8_urlstring__GT_str` | `->`, a write-off |
| LINES | 0 | 1 | 24 | `pprint$capitalize_word_writer$fn__3` | the two source `let`s merged |
| LINES | 0 | 1 | 16 | `pprint$pprint` | `with-pretty-writer`'s expansion |
| OTHER | 0 | 0 | 22 | `core$condp$emit__1` | `const__N` order, 54 javap lines |
| OTHER | 0 | 0 | 4 | `main$repl_opt$fn__1` | `p1__N_SHARP_` in a `#_` form, unreachable |
| OTHER | 0 | 0 | 79 | `pprint$fixed_float` | `LocalVariableTable` order |
| OTHER | 0 | 0 | 29 | `pprint$translate_param` | `const__N` order, 32 javap lines |

`genclass__init` closed and is gone from the table. Read the `OTHER` tier as
`const__N` and `LocalVariableTable`: three of its four are the constant-ordering
question, which is closed at 1822 byte-identical classes against 11.

**The one-row `LINES` classes are all pure**: for every class in the `LINES` and
`OTHER` tiers except `pprint$write`, `condp$emit__1` and `translate_param` the
**unnormalised** `javap -p -c -constants` is identical, so the pool order and
every instruction already match and the class closes the moment its rows land.

## 6. Two corrections to the record

**The per-namespace fast loop does not diverge on `pprint`.** The brief says
`pretty_writer.clj` is one of six files where a per-unit decompile says the
opposite of the truth. Staged as `cloiure/pprint*` -- 439 classes, 6.7 seconds
-- **all eight emitted `.clj` are `cmp`-identical to the module decompile**,
`pretty_writer.clj` included. The same staging for `cloiure.core` plus `repl`
(1544 classes) is identical on ten of eleven files, `genclass.clj` and
`gvec.clj` included; the one that differs is `instant.clj`, which has no
`__init` of its own in the group.

**A census taken while a gate is running is noise, and it does not look like
noise.** Re-running the census two minutes after `verify.sh --sweeps` started
moved eleven classes from `LINES` to `CODE` with four-figure deltas and `rows=0`
-- `javap` reading a `build/modules` that `make.sh` was rewriting underneath it.
`rows=0` on a class that had 552 is the tell.
