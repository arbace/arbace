# The 25 one-placement classes, a mechanism each (2026-09-08)

Master `34a3dc0a`, `class=2718 differing=96`, `LINESONLY` 57. The one-placement
population is **14 classes with one wrong row and 11 whose two rows carry the
same reference line** -- `core$print_throwable` left it when the `when-let` carry
landed. Each is named by reading the shipped source against the emitted text at
the reference line, not by its symptom.

| class | ref -> our | mechanism |
| --- | --- | --- |
| `core$derive` | 5784 -> 5792 | `or` not resugared; `or__1__auto__` survives |
| `pprint$pprint` | 240 -> 245 | `with-pretty-writer` expansion; `base_writer__1__auto__` |
| `pprint$pprint_let$fn__1` | 314 -> 320 | `pprint-logical-block` expansion |
| `pprint$single_defn` | 262 -> 261 | `formatter-out` expansion; `format_in__2__auto__` |
| `core$generate_proxy$…$fn__1` | 231 -> 230 | `for` expansion; `iter__1__auto__` |
| `core$generate_proxy$…$fn__1$fn__1` | 231 -> 230 | the same `for` |
| `core$build_positional_factory` | 298 -> 303 | a syntax-quote template, row on a later template line |
| `java/io$escaped_utf8_urlstring__GT_str` | 44 -> 45 | `->` not resugared |
| `reflect$typesym` | 40 -> 41 | `cond->` not resugared |
| `repl$pst` | 255 -> 256 | `->` not resugared |
| `core$asm_type` | 664 -> 665 | a `let` binding vector broken at its init, body inherits the init's line |
| `core$slurp` | 7145 -> 7146 | the same |
| `zip$up` | 130 -> 132 | the same, `let` + `with-meta` collapsed onto the binding's last line |
| `core$generate_class$emit_unsupported__1` | 201 -> 202 | a call's row on its argument's line |
| `pprint$format_integer` | 279 -> 280 | the same, the argument being a map literal |
| `core$load_data_reader_file$fn__1` | 8100 -> 8101 | the same, the argument being a two-line `and` |
| `pprint$fn__26` | 1369 -> 1368 | a `cond` clause test spanning two lines |
| `pprint$fn__46` | 1533 -> 1532 | the same |
| `pprint$pretty_character` | 497 -> 495 | a `cond` arm inside `(print (cond …))` |
| `pprint$capitalize_word_writer$fn__3` | 1149 -> 1146 | a `condp` arm body |
| `core/Vec$reify__1` | 477 -> 474 | a `reify` method body not pinned at its own line |
| `core$some_fn$sp1__1` | 7681 -> 7679 | an `fn` arity body not pinned at its own line |
| `core$_cache_protocol_fn` | 599 -> 598 | a statement of a `do` body inheriting the previous statement's line |
| `instant$validated$fn__1` | 152 -> 151 | the same |
| `pprint$pprint_cond$fn__1` | 333 -> 332 | a duplicate key: `(.write ^java.io.Writer *out* " ")` occurs several times in `dispatch.clj` |

## Grouped by mechanism

| mechanism | classes |
| --- | --- |
| a macro emitted as its expansion, row on an inner line | **7** |
| a `cond`/`condp` clause or arm spanning lines | **4** |
| a threading macro never resugared (`->`, `cond->`) | 3 |
| a `let` binding vector broken at its init | 3 |
| a call's row on its argument's line | 3 |
| a body not pinned at its own line (`reify` method, `fn` arity) | 2 |
| a statement of a `do` body inheriting the previous line | 2 |
| a duplicate key | 1 |

**Eight mechanisms for 25 classes**, largest seven. That is the answer to "twenty
mechanisms or five": neither.

## What each group is actually worth

**The seven-class macro group is six different macros** -- `or`, `for`,
`with-pretty-writer`, `pprint-logical-block`, `formatter-out` and a bare
syntax-quote template -- so it is six rules, not one. `or` and `for` already have
matchers in `CloiureSugar` that decline here; the three `pprint` ones are local
macros, which is the `defdirectives` shape at one class each.

**The threading group is refused** and priced: a `->` resugar over-fires on every
nested call in the module.

**Three groups of three are single mechanisms and untried**: the `let`-binding
break, the call-row-on-its-argument, and (with two) the unpinned body. Each is a
placement question, and all four `lineAt` readings are refused, so none of them
can be a fifth offset -- they would have to work on the cut list or on the
`bodyLine` pin.

**One class is the duplicate-key channel**, which has seven measurements and one
rule firing on one key.

**And none of the 25 is an orphaned rebuild.** The `when-let` carry that closed
`print_throwable` was the only one; the other five members of the orphaning
family -- `resite`, `repin`, `beforeTags`, `kept`, `quote`/`carry` -- have no
remaining class in this population. That is the check the round was for, and it
came back empty.

## The arithmetic

25 classes over eight mechanisms of which one is refused, one is six rules and
one is a single key. **Even if every remaining group landed perfectly it is 96 ->
71**, and the 42 classes 98% needs would still require the multi-row population,
which carries two to four unrelated causes per class. On this table, 98% is
between twelve and forty rules and nearer the top of that range.
