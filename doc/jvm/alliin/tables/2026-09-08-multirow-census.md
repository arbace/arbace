# The multi-row classes at 94: the causes repeat (2026-09-08)

Two questions, both answered by counting rather than by reading: are the six
dropped bindings one mechanism, and do the multi-row classes' causes repeat.

## The six dropped bindings are one mechanism, and it is `poppedBinds`

Every one of the seven classes whose `LocalVariableTable` loses a name has the
shape `Compiler.LetExpr.doEmit` writes for an unread clearable binding -- a row
whose slot no instruction stores inside the row's own range, opening at the byte
after a `pop`:

| class | name | slot | row start | stores in range | instruction before |
| --- | --- | --- | --- | --- | --- |
| `core$destmap_STAR_` | `_` | 9, 27 | 172, 1357 | none | `pop` |
| `core$fn__82` | `snapshot` | 9 | 130 | none | `pop` |
| `core$print_throwable$print_via__1` | `at` | 3 | 307 | none | `pop` |
| `core$proxy` | `compile_effect` | 9 | 127 | none | `pop` |
| `pprint$base_str` | `xlated_val` | 2 | 100 | none | `pop` |
| `tools/deps/interop$invoke_tool` | `_` | 24, 25 | 405, 536 | none | `pop` |
| `core$generate_class` | `_` | 87, 76 | 2374, 3884 | none | `pop` |

**Seven classes, one mechanism.** And the second cause in each is the *same*
cause: hand-patching the emitted `cl_format.clj` so `base-str` reads

```clojure
(let [xlated-val (cond (float? val) (bigdec val)
                       (ratio? val) (let [r val] (/ (.numerator r) (.denominator r)))
                       :else val)]
  (apply str …))
```

instead of `(do (cond … :else nil) (apply str …))` **closes `pprint$base_str`
outright**, 1 gained and 0 lost. So the `Code` and `LineNumberTable` differences
these classes also carry are consequences of the missing binding, not a second
mechanism -- which is what the coordinator's question asked.

`core$print_throwable$print_via__1` shows the same thing from the other side: the
missing binding is `(let [at temp__2__auto__] …)`, and without it the `when-let`
matcher's `isLet(then)` test fails, so the class also emits the raw
`(let [temp__2__auto__ (:at %)] (if temp__2__auto__ … nil))` expansion. **One
mechanism, two symptoms.**

**The rule exists and its site is wrong for these.** `CloiureBody.poppedBind` is
reached from `oneExprentAt`'s single-*exprent* arm; in all seven the popped
initialiser is a *statement* -- a `cond`, an `if`-chain, a `when-let` expansion.
Two anchors were built and both measured **inert, 94 -> 94, radius 0**:
`is.getStartEndRange().end + 1` in `ifCore` (traced: the `if`s see ranges
[35,80] and [13,35] where the map key is 99) and the following statement's
`start - 1` (the continuation arrives as `after`, not as `stats.get(i+1)`).
Instrumented, the offset that matches is the **fall-to statement's** `end + 1`,
which is 99 at the inner level of the chain and not visible at the outer one.
The insertion point is the `joinArm`/`boundJoin` path, which `boundJoin` already
uses `at.end + 1` for -- that is the next round's build, not a one-line change.

## The multi-row classes

Rows counted as a multiset of `(method, pc, line)` in both directions, so one
misplaced row counts 2.

| wrong rows | classes | | wrong rows | classes |
| --- | --- | --- | --- | --- |
| 0 | 20 | | 12 | 5 |
| 1 | 3 | | 14 | 3 |
| 2 | 16 | | 16 | 1 |
| 4 | 12 | | 24-52 | 7 |
| 6 | 10 | | 128 | 1 |
| 8 | 10 | | 502, 863 | 2 |
| 9-10 | 4 | | | |

**55 of the 94 are line-only** -- `javap -p -c -constants` is byte-identical
between the reference and the round -- so those 55 close if their rows are put
right. 20 of the 94 have a perfect `LineNumberTable` and differ elsewhere.

**A multi-row class is usually one misplacement.** In 10 of the 17 line-only
classes with three or four misplaced rows, *every* wrong row carries the same
source line in the reference and the same wrong line in the round --
`core$deref_as_map` is `445 -> 446` at pc 119, 197 and 217; `repl$doc` is
`138 -> 139` at pc 213, 420, 590 and 821. The row count is a multiplier on one
decision, not a count of causes. That is the whole reason to census them.

### Mechanism per class, the 17 line-only three- and four-row classes

| mechanism | classes |
| --- | --- |
| **a `cond`'s own line, the form placed on its first clause's line** | **6** |
| **a `cond`'s own line, the form not resugared at all** | **4** |
| a `dotimes` placed on the previous statement's line | 2 |
| a `let` binding vector broken at the wrong init | 2 |
| a `#()` inheriting the wrong line | 1 |
| a repeated form text -- the duplicate-key channel | 1 |
| unclassified (`pprint$pprint_let$fn__1`) | 1 |

**Ten of the seventeen are one family: the line a `cond` form is written on.**
A `cond` expands to nested `if`s and every one of them inherits the `cond`
form's own line, so the reference carries that line at three or four pcs. The
source writes `(cond` alone on its line with the first clause below it; we open
the form on the first clause's line and every row moves with it --
`core$deref_as_map`, `core/reducers$cat`, `pprint$fn__50$fn__1`, `pprint$inc_s`,
`repl$doc`, `pprint$fn__41`. The other four never get a `cond` at all --
`pprint$rtrim`, `pprint$compile_format$fn__1`, `pprint$format_logical_block`,
`pprint$collect_clauses$fn__1` come back as nested `(if …)`, two of them because
the last clause is `true` rather than `:else` and one because it has only two
clauses, which is the three-clause gate `d08c5705` deliberately installed.

### And the family is the largest one across the whole line-only population

Taking the head of the *source* line each missing row wants, over all 52
line-only classes that have a wrong row:

| head of the wanted source line | classes | rows |
| --- | --- | --- |
| **`(cond`** | **8** | **28** |
| `(.` (a Java call) | 3 | 27 |
| `(let` | 3 | 8 |
| `(if`, `(or`, `(and`, `:let`, `(dotimes` | 2 each | 2-8 |
| eleven more heads | 1 each | 1-2 |

Twelve classes want a line whose head is in the `cond` family once `condp`
(`pprint$pll_mod_body$inner__1`) and `cond->` (`reflect$typesym`,
`main$ex_triage`) are counted. **No other head reaches three classes except
`(.` and `(let`.**

## The reading

The causes repeat and the repetition is concentrated: **one family covers 10 of
the 17 three- and four-row line-only classes and 12 of the 52**, and the
dropped-binding family covers 7 more with a single mechanism that has one class
already priced at a close. Between them that is 19 classes behind two rules,
against 40 to reach 98%. The multi-row set is not harder than the one-row set --
it is the same decisions counted several times each.
