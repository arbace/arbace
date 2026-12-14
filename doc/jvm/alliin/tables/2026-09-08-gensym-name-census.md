# The `LocalVariableTable` name population at 95 (2026-09-08)

Taken over all 95 differing classes with `test/classify/lvtname.py` against
`build/modules/alliin.cloiure`, and a second pass that blanks the LVT name column
in `javap -p -c -l -constants` on both sides to say whether the names are the
*whole* of a class's difference.

| | |
| --- | --- |
| classes differing at 95 | **95** |
| no `LocalVariableTable` name difference at all | **86** |
| a name difference | **9** |
| of those, differing in **nothing but names** | **2** |
| of those, names plus `Code`/`LineNumberTable`/`LVT` structure | 7 |

**Classes fully covered by a name fix: 2.** The other seven have a placement or
instruction difference beside the name and would not close.

| class | kind | reference-only | round-only | else |
| --- | --- | --- | --- | --- |
| `core$add_annotations` | **names only** | `temp__2__auto__2,3` | `temp__1__auto__1,2` | -- |
| `main$repl_opt$fn__1` | **names only** | `p1__6_SHARP_` | `p1__4_SHARP_` | -- |
| `core$generate_class` | mixed | `_`, `_`, `seq_7`, `temp__2__auto__8` | `seq_3`, `temp__1__auto__1` | CODE, LNT, LVT |
| `core$fn__82` | mixed | `snapshot` | `_` | CODE, LNT, LVT |
| `core$destmap_STAR_` | mixed | `_` | -- | CODE, LNT, LVT |
| `core$print_throwable$print_via__1` | mixed | `at` | -- | CODE, LNT, LVT |
| `core$proxy` | mixed | `compile_effect` | -- | CODE, LNT, LVT |
| `pprint$base_str` | mixed | `xlated_val` | -- | CODE, LNT, LVT |
| `tools/deps/interop$invoke_tool` | mixed | `_`, `_` | -- | CODE, LNT, LVT |

**Gensym numbering against a different name entirely.** Three of the nine are a
numbering difference -- `add_annotations`, `generate_class`, `repl_opt$fn__1` --
and six are a binding whose name the emitted text drops, five of them losing it
outright (`_`, `at`, `compile_effect`, `xlated_val`) and one replacing `snapshot`
with `_`. The dropped-name family is `lvtname.py`'s own subject and none of its
six classes closes on names alone.

## The two that close, and only one of them is reachable

**`core$add_annotations` is a `when-let` rendered as `if-let`, and the stem
number says so.** `temp__N__auto__` is baked into the macro at read time, so the
stem *names the macro*: `cloiure/core$when_let`'s pool carries
`temp__2__auto__` and `cloiure/core$if_let`'s carries `temp__1__auto__`, which
is what `CloiureNames.macroTemp` already reads. The reference's three locals are
all `temp__2__auto__`; ours are two `temp__1__auto__` and one `temp__2__auto__`.

`CloiureSugar`'s discriminator was

```java
boolean when = isAtom(otherwise, "nil") && base(g).equals(CloiureNames.macroTemp("when_let"));
```

and instrumenting it over a per-unit decompile of `core.clj` gives **52
decisions, 41 `when=true`, 11 `when=false`**, of which the two with
`base=temp__2__auto__` are `add_annotations`. Both fail on `elseNil=false`, and
the else arm printed is

```
OTHERWISE=|(recur seq_1 chunk_1 count_1 (unchecked-inc i_1))|
OTHERWISE=|(recur (next seq_1) nil 0 0)|
```

-- the `doseq`'s own continuation, folded into the else by `ifCore` and removed
again by `derecur` afterwards, which is why the final text reads `(if-let … nil)`
with the recur already gone. **The macro choice was being made while the
continuation was still there.** Accepting a bare `recur` beside `nil` closes it:
`95 -> 94`, 1 gained, 0 lost, radius one emitted file and two lines.

**`main$repl_opt$fn__1` is not reachable and the arithmetic is exact.**
`p1__N_SHARP_` is the reader's `#()` argument gensym, numbered by position within
the compilation unit. `main.clj` reaches `repl-opt` at line 523 having read six
`#()` forms that use `%`: 202, 257, 258, **294**, **334**, 523 -- so the
reference's is `p1__6_SHARP_`. Lines 294 and 334 are both inside a
**`#_`-discarded form**:

```clojure
(if spec
  nil #_(format "Execution error - invalid arguments to %s at (%s).%n%s"
          … (fn [probs] (map #(dissoc % :in) probs)) …)
  (format "Execution error%s …"))
```

The reader reads them, mints `p1__4_SHARP_` and `p1__5_SHARP_`, and throws the
form away, so **no class file anywhere records that they existed**. Our emitted
`main.clj` has four such `#()` and gets `p1__4_SHARP_`. There is nothing to
recover, and this is the same shape as the `insideArm` overshoot: an absence of
information rather than a wrong rule.

## The reading

The gensym population at 95 is **9 classes and 2 fully covered**, against 41
classes at 435 and 13 at 158. One of the two is now closed by a rule and the
other cannot be. **This partition is finished as a source of classes** -- there is
no consumption mismatch of the `loop` kind left in it: the one consumption
mismatch found, `main.clj`'s two discarded `#()`, consumes from a form the
compiler never emits.
