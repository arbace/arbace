# Group 3 re-derived at 79: it is three kinds, and the largest is neither of the two (2026-09-09)

The fourteen classes where the form's head is left at the end of the previous
line, re-derived at `differing=79` with a print inside `hits()` rather than by
reading the emitted text. **All fourteen still differ** -- nothing in the
`doseq`/`peeled` round closed one -- and the two-way split the group carried
(*no placement* against *placement present but dropped as duplicate*) is wrong
in its proportions.

The instrument prints one line per `places` entry `hits()` considers, tagged
`ok`, `dup` (accepted line, refused by the `at == text.lastIndexOf(key)`
uniqueness test), `bnd` (out of bounds) or `skp` (the multi-spot branch's `skip`
guard), and the join is on the **wanted line number**, not on text. Run over
per-unit decompiles of the eight files holding the fourteen.

## The three kinds

| kind | classes | what the print says |
| --- | --- | --- |
| **accepted by `hits()` and lost after it** | **7** | a key at the wanted line is tagged `ok` |
| refused as a duplicate | 3 | the only keys at the wanted line are tagged `dup` |
| no placement for the form at all | 4 | no key carries the wanted line |

## Accepted and lost after `hits()` -- 7 classes

| class | wanted | the key `hits()` accepted |
| --- | --- | --- |
| `pprint$pll_mod_body$inner__1` | 376 | `(condp = (first form) 'loop* form 'recur (conc…` |
| `core$fn__82$fn__1` | 7249 | `(with-open [^java.io.InputStream version_strea…` |
| `core$generate_proxy$iter__1__1$fn__1$iter__2__1$fn__1` | 231 | `(if (not (considered msig)) (do (chunk-append …` |
| `core$generate_proxy$…$fn__1$fn__1` | 231 | the same |
| `instant$validated$fn__1` | 152 | `(new-instance years months days hours minutes …` |
| `pprint$pretty_character` | 497 | `(str "Control-" (char (+ base_char 64)))` |
| `pprint$inc_s` | 576 | `(apply str "1" (repeat (inc len_1) "0"))` |

`pll_mod_body$inner__1` is the shape in one file: the key **is** the whole
`condp` form, `hits()` accepts it at 376, and the emitted text still reads
`… (condp = (first form) ` at the end of 374 with `'loop* form 'recur …` on 376
and 375 blank. So a cut for that line fired -- the blank line is the evidence --
and it was not the cut that would have moved the form's head. **The loss is
between `hits()` and the emitted character**, in `cuts()`'s cuttability, monotone
floor and reach filters or in `emit`'s cursor, and none of those has been printed
for these lines.

## Refused as a duplicate -- 3 classes

| class | wanted | the keys, all `dup` |
| --- | --- | --- |
| `core$some_fn$sp1__1` | 7681 | `(p x)`, `p`, `x` |
| `pprint$capitalize_word_writer$fn__3` | 1149 | `(char x)` |
| `core/reducers$cat` | 270 | `right` |

These are the kind the group was thought to be mostly made of, and they are
three. `some_fn`'s arity `([x] (p x))` is the clearest: every key the line
offers occurs more than once in the text, so the uniqueness test declines all of
them. This is the same channel as the `genclass` labels and wants the same
answer -- an alignment of a key's recorded lines onto its occurrences -- which
`doc/OPEN-THREADS.md` records as unsafe in its naive forms.

## No placement for the form -- 4 classes

| class | wanted | what the source writes |
| --- | --- | --- |
| `core$filter$fn__2` | 2817 | `(dotimes [i size] …)` |
| `core$generate_proxy$gen_method__1` | 110 | `(dotimes [i (count ptypes)] …)` |
| `core$_cache_protocol_fn` | 599 | `(set! (.__methodImplCache pf) …)` |
| `pprint$pprint_cond$fn__1` | 333 | `(.write ^java.io.Writer *out* " ")` |

No key at the wanted line reaches `hits()` at all. Both `dotimes` cases are the
macro whose expansion carries the row on the `loop`'s `if`, not on the form; and
`_cache_protocol_fn` has nothing recorded at 599 in any form.

## The reading

**The block is not one mechanism and never was, and the half that matters is the
one no earlier scoring named.** Seven of the fourteen have a placement the
placement machinery *accepts*, so no rule about recording, keying or arbitrating
placements can reach them -- the next print goes at `cuts()`'s three drop
categories, joined on these seven lines, and it is one run.

**Three are the duplicate-key channel** and inherit its open question.
**Four want a form's own row where the macro records it on the expansion**,
which is a macro-inverse question rather than a placement one.

So group 3 is 7 + 3 + 4, the at-risk population is only as wide as whichever of
the three is attacked, and the "widest risk" warning attached to it belongs to
the third kind alone.
