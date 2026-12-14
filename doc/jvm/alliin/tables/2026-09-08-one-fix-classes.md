# The classes that are one fix from closing, at 97 (2026-09-08)

Master `168a6768`, `LINESONLY` 58. Cut by **class** rather than by cause, and
scored by *classes fully covered* rather than by rows moved.

| wrong rows at a shared pc | classes |
| --- | --- |
| 0 (the difference is elsewhere) | 8 |
| **1** | **15** |
| **2** | **12** |
| 3 | 8 |
| 4 | 8 |
| 5 to 8 | 5 |
| 19, 21 | 2 |

**The two-row classes are not two causes.** In **11 of the 12**, both rows carry
the *same* reference line -- 231/231, 8100/8100, 7145/7145, 7681/7681, 152/152,
279/279, 314/314, 262/262, 230/230 -- or two adjacent lines of one form
(298/299, 497/498). Only `core/VecSeq` has two rows in two different methods.

**So 26 classes are one placement away from closing**, not 15. That is the
population a single-cause rule can still reach, and it is why every cause-first
round came back 0-gained: a rule that moves rows in a class carrying four causes
closes nothing.

## The 26, grouped by cause

### A macro emitted as its expansion, the row landing on an inner line -- 7

| class | ref -> our | the macro |
| --- | --- | --- |
| `core$derive` | 5784 -> 5792 (+8) | `or`, `or__1__auto__` survives |
| `pprint$pprint` | 240 -> 245 (+5) | `with-pretty-writer`, `base_writer__1__auto__` |
| `pprint$pprint_let$fn__1` | 314 -> 320 (+6) | `pprint-logical-block` |
| `core$build_positional_factory` | 298 -> 303 (+5) | a syntax-quote template |
| `core$generate_proxy$iter__1__1$fn__1` | 231 -> 230 (-1) | `for`, `iter__1__auto__` |
| `…$fn__1$fn__1` | 231 -> 230 (-1) | the same `for` |
| `pprint$single_defn` | 262 -> 261 (-1) | `formatter-out`, `format_in__2__auto__` |

Six different macros, four of them local to `pprint`. `or` and `for` already
have matchers in `CloiureSugar` and are declining here.

### A threading macro never resugared -- 3

| class | ref -> our | source |
| --- | --- | --- |
| `java/io$escaped_utf8_urlstring__GT_str` | 44 -> 45 | `(-> (string/replace …) (URLDecoder/decode …))` |
| `reflect$typesym` | 40 -> 41 | `(cond-> (-> (typename t) …) …)` |
| `repl$pst` | 255 -> 256 | `(println (str (-> e class .getSimpleName) …))` |

`cond->` is 4 in the sources and 0 emitted. **A `->` resugar would over-fire on
every nested call in the module**, which is why this group is priced and not
built.

### A statement after the first in a body inherits the previous statement's line -- 6

`core$_cache_protocol_fn` 599->598, `core$print_throwable` 535->534,
`pprint$pprint_cond$fn__1` 333->332, `instant$validated$fn__1` 152->151,
`pprint$pretty_character` 497->495, `core$some_fn$sp1__1` 7681->7679. All
ours-low by one or two: our `(do a b)` puts `b` on `a`'s line.

### An enclosing form's row lands on its argument's line -- 6

`core$asm_type` 664->665, `core$generate_class$emit_unsupported__1` 201->202,
`core$load_data_reader_file$fn__1` 8100->8101, `pprint$format_integer` 279->280,
`core$slurp` 7145->7146, `zip$up` 130->132. All ours-high: the call or `let`
opens where its first argument does.

### A `cond` clause test spanning two lines -- 2

`pprint$fn__26` 1369->1368 and `pprint$fn__46` 1533->1532, both
`(and (:at params) (:colon params))` written across two lines. The residue of
the `cond` widening that closed five classes.

### A body pinned at the wrong arm or method -- 2

`core/Vec$reify__1` 477->474 (`nextIndex` reading the `next` body's line),
`pprint$capitalize_word_writer$fn__3` 1149->1146.

### Two causes -- 1

`core/VecSeq`, rows in two methods at 104 and 99.

## What it says

**Six groups cover 26 classes and the largest is seven** -- and that seven is six
different macros, so it is not one rule either. There is no group of ten. The two
groups that are single mechanisms are the statement-sequence one (6) and the
enclosing-form-on-its-argument one (6), and both are placement questions of the
kind whose four readings are already refused.

**And none of the 26 has its row in the `getstatic` bucket**, so the
`calleeLine` predicate -- 5-to-1 on rows, 0 gained and 1 lost as classes --
cannot close any of them either. The bucket's 18 rows sit in classes carrying
three or more wrong rows.

So the honest count for 98% is: **six rules would close at most 26 classes if
every one of them worked perfectly**, which is 43 short of nothing -- it would
take 97 to 71. Reaching 54 needs those six *and* the multi-row classes, which
are the ones with two to four unrelated causes each.
