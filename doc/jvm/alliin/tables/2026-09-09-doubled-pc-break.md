# What supplies the line break at a doubled pc, 2026-09-09, base 73

A doubled pc is one bytecode offset carrying two `LineNumberTable` rows: an
enclosing form and a sub-form whose first emitted instruction is the same
instruction. Reproducing one needs the sub-form to sit on a line of its own in
the emitted text. The question this table answers is what puts it there at the
sites we get right, and whether that supply is absent at the sites we get wrong.

One dump, no build: `javap -p -c -l` over the reference for every AOT class, and
over our build for the differing ones, joined against the emitted `.clj` at both
recorded lines. Scripts `.tmp/dblbreak.py`, `dbltally.py`.

## The count corrected: 432, not 447

`dblrisk.py` batched `javap` 120 classes at a time and split its output on
`Compiled from `. javap prints that line only for a class carrying a
`SourceFile` attribute, so classes without one were merged into the previous
class's table and their `(method, pc)` keys collided -- two classes with an
`invoke()` at the same pc read as one doubled pc. Splitting on the class
declaration instead gives **432 doubled pcs in 393 matching classes**. The wrong
side is unchanged: **33 in 13 of the 26 differing classes that carry any**.
So it is 432 right and 33 wrong, 92.9%.

## The 432, by what supplies the second line

| count | supply |
| ---: | --- |
| 289 | an **arity**: the `defn`/`fn` head and metadata end line N, `([args] …)` opens N+k |
| 59 | a **fn body**: L1 ends with a `fn`/`defmulti`/`defmethod`/`proxy` head, the body opens below |
| 35 | a **spec method**: `deftype`/`reify`/`proxy` method pinned at `bodyLine` |
| 5 | a **`#()` host**: the closure opens on its own line under `(map` etc. |
| 15 | a **choice clause**: L1 ends with a bare `(cond`, the first clause opens below |
| 29 | other -- mostly the same four seen through a hint or a docstring, plus `assert-args`' two-clause expansion (8) and `cl_format.clj:1327`'s `defmulti` dispatch (10) |

**388 of 432, 90%, are one of four pins**, and all four are the same mechanism:
the emitter pins the sub-form as a whole and takes its line from the class file's
own row for that method or arity -- `CloiureWriter.bodyLine`, `formLine`,
`CloiureForms.specs`, the arity pin of `c64e1d3a`. The break is not a cut that
fires for an unrelated reason; it is a line the emitter is told to open.

So the 432 do not break for 432 different reasons. They break for four, and the
four have a property no cut has: **the second line is read out of the class file
rather than competed for at a position.**

## The 33, by what is missing

| count | |
| ---: | --- |
| 22 | the inner (higher) row is missing |
| 5 | the outer (lower) row is missing -- `pprint$format_logical_block` 4, `repl$find_doc` 1 |
| 5 | both rows land on other lines |
| 1 | no rows at all at that pc |

**27 of the 33 are a `cond`/`if` clause test**, and none of them has a pin
available: the second row belongs to an expression inside one method body, which
has no separate class-file anchor of its own.

## The break happens at the 33 -- one form too late

This is the part the emitted text settles. At every one of the clause sites our
text *does* carry a break near the wanted position; it falls after the clause's
head instead of before it.

| class | our text | reference wants |
| --- | --- | --- |
| `pprint$rtrim` | `… (cond (neg? n)` / `""` | 73 on the clause, we record 72 twice |
| `pprint$translate_param` | `… (cond (zero?` / `(.length ^String p)) nil` | 1640 on the test |
| `core$with_open` | `… (cond (zero?` / `(count bindings)) …` | 3852 on the test |
| `pprint$pretty_character` | `… (print (cond special special (< base_char` / `32) (str "Control-" …)` | 497 on the test |
| `pprint$inc_s` | `… (cond (neg? i)` / `(apply str "1" …)` | 576 on the test |
| `pprint$compile_format$fn__1` | `… (cond (neg? tilde)` / `[(compile-raw-string s offset) …]` | 1852 on the test |

The cut carrying the wanted line fires at the earliest key in our text that holds
it, and that key is a form *nested inside* the test (`(count bindings)`,
`(.length p)`, `32`) or the clause's *result* (`""`, `(apply str …)`) -- never the
test itself, because the test has no placement of its own. That is the same
finding recorded for `pretty_character` and `inc_s` at 79 under "the clause test
has no placement", arrived at from the other side.

## What it names

Not a closed population. The 15 choice clauses we get right are the same
mechanism succeeding, and what separates them is whether the test's own text
carries a placement -- `(and (:at params) (:colon params))` at `cl_format.clj:1369`
does, `(neg? n)` does not. So the candidate is not a cut condition at all but a
**fifth pin**: `CloiureSugar.cond` knows its clause boundaries at the moment it
rebuilds the form, and pinning each clause at its own line is the analogue of the
arity pin that supplies 289 of the 432.

Sized on the emitted tree without a build: **88 `(cond` occurrences, 54 of which
carry the first clause on the head's own line** and are what such a pin would
move. The matching/differing split of those 54 is not measured, and it is the
number to take before writing anything -- the four refusals of this stretch all
died on exactly that arithmetic.

## The pin landed, 2026-09-09

Scored on the 55 sites whose first clause shares the head's line:

| | byte-identical class | differing class |
| --- | ---: | ---: |
| a doubled pc we get wrong at that line | 0 | **12** |
| a doubled pc we already reproduce | 3 | 0 |
| no second row at that line at all | 31 | 9 |
| total | 34 | 21 |

One of the three byte-identical "already reproduce" rows is `core.clj:573`,
a `(cond)` written inside a docstring -- the macro screen's miscount again.

The 31 are the argument that the pin is inert where it would be dangerous: a
byte-identical class whose emitted text puts the clause on the head's line does
so because the source does, so the clause and the head share one placement and a
pin keyed on the clause's own line cannot move it.

Built: **5 gained, 0 lost, `73 -> 68`** -- `pprint$rtrim`, `pprint$inc_s`,
`pprint$compile_format$fn__1`, `pprint$pretty_character`,
`cloiure/core/reducers$cat`.
