# The sixteen at one placement or less, at 78: six mechanisms, largest three (2026-09-09)

The thirteen classes with two wrong rows and the three with one, read per class
against the shipped source and, where the source did not separate two, probed at
`hits()`. **They do not collapse.** Six mechanisms, five of the sixteen already
closed by measurement, and the largest live group is **three**.

## The table

| class | ref | our | mechanism |
| --- | --- | --- | --- |
| `core$array_map` | 4391 | none | `EMPTY` write-off |
| `core$seq_to_map_for_destructuring` | 4440 | none | `EMPTY` write-off |
| `core$generate_class$emit_unsupported__1` | 201 | 202 | the call row on its argument |
| `repl$pst` | 255 | 256 | the call row on its argument |
| `java/io$escaped_utf8_urlstring__GT_str` | 44 | 45 | `->`, no class-file trace |
| `core$_cache_protocol_fn` | 599 | 598 | head left on the previous line |
| `pprint$capitalize_word_writer$fn__3` | 1149 | 1146 | head left on the previous line |
| `pprint$pprint_cond$fn__1` | 333 | 332 | head left on the previous line |
| `core$Throwable__GT_map$base__1` | 491 | **absent** | the emitted form carries no row |
| `core$expand_method_impl_cache$fn__2` | 533, 534 | **absent** | `(aset t i c)` emitted as `RT/aset` |
| `core$asm_type` | 664 | 665 | opens late: a later cut splits the binding vector |
| `cloiure/zip$up` | 130 | 132 | opens late: no placement for the form |
| `core$derive` | 5784 | 5792 | opens late: the `or`'s `let` |
| `pprint$pprint` | 240 | 245 | opens late: the `with-pretty-writer` expansion |
| `core$drop_while$fn__1$fn__1` | 2968 | 2973 | a `fn`'s own opening line |
| `pprint$inc_s` | 576 | 575 | the clause test has no placement |

## The groups

**Five are closed by measurement and carry a price each.** The `EMPTY` pair is
`cljround.sh` 114 byte-identical to 104; the call row on its argument is a fifth
`lineAt` reading and all four are refused; `->` leaves no trace in the class file
where every macro inverse that has landed had one.

**Three are the head left at the end of the previous line**, group 3's largest
kind at 78, and the widest at risk: every form whose sub-form is cut is a
candidate.

**Two have no row at all**, which is a different question from any placement
rule: `Throwable__GT_map$base__1`'s `{:at (StackTraceElement->vec (aget st 0))}`
and `expand_method_impl_cache$fn__2`'s two `aset` calls, the second because
`(aset t i c)` comes out as `RT/aset` and a static call carries no row where a
fn call does.

**Four open late, and the four are four causes.** Probed at `hits()`:
`core$asm_type` has `HITK ok line=664 key=(let [strx (str c)] (cloiure.asm.Type/getObjec…`
-- the placement is accepted at the wanted line, and a **later** cut splits the
binding vector so `(str c)]` opens 665 and takes the call with it.
`cloiure/zip$up` has only `dup` keys at 130 -- `changed?`, `l`, `node`, `pnode`,
`ppath`, `r`, every one an atom occurring more than once -- so **no placement for
the form**. `core$derive` is the `or` resugar's `let`, eight lines late, and
`pprint$pprint` is `with-pretty-writer`'s expansion, five. Accepted, absent,
resugar, macro: nothing shared.

**One is new at this base**: `core$drop_while$fn__1$fn__1`. The reference puts
the class's `pc 0` row at `core.clj:2968`, where `(fn` is written, and its `pc 8`
at 2973; we put `pc 0` at 2973 and lose the second row. **A `fn`'s own opening
line**, which is the same question `core$some_fn$sp1__1` (the arity `([x] (p x))`)
and `main$repl$fn__2` ask with more rows.

**One is the clause test with no placement**, `pprint$inc_s`, which the six-class
read moved out of the `cuts()` kind and into the macro-inverse kind.

## The reading

**The diagnostic's second output fires: this population is a tail.** Sixteen
classes, six mechanisms, five already closed, and the largest live group is
three -- against 96, 94 and 84, where reading the source collapsed a head
partition into a few mechanisms with the largest holding seven, ten and seven.
Nothing here is worth building on its own terms.

**The one thing worth carrying forward is the `fn`-opening-line question**,
because it is the only mechanism here that also appears higher up the tier:
`drop_while$fn__1$fn__1` at 2 rows, `some_fn$sp1__1` at 4 and `main$repl$fn__2`
at 6 -- three classes and twelve rows, and the only group in the sixteen that
grows when the population is widened.
