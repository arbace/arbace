# The `CODE` tier's eleven with rows, at 77: four mechanisms and a block of five (2026-09-09)

Nine of `CODE`'s twenty carry no wrong rows at all and five of those are
`__init` classes, so the eleven with rows are the whole of the tier. Read per
class from `javap -p -c -constants` with `#N` and `const__N` normalised.
**Net the two write-offs out and it is nine classes in four mechanisms, with the
largest holding five** -- the first population since the sixteen that does
collapse.

| rows | class | mechanism |
| --- | --- | --- |
| 502 | `core__init` | write-off: the reader `{:line :column}` maps on lifted constants |
| 166 | `core$generate_class` | write-off, 863 before the `doseq` round |
| 108 | `core/Vec` | clearing store, evaluation order, **and** method order |
| 33 | `repl$find_doc` | clearing stores |
| 28 | `pprint$pprint_ns_reference$fn__1` | clearing store and slot allocation |
| 24 | `core$fn__82` | the reader's `:line`/`:column` on a `def`'s metadata |
| 14 | `reflect/AsmReflector$fn__6` | `const__N` declaration order |
| 12 | `repl$source_fn` | clearing store |
| 8 | `pprint$exponential_float` | clearing store |
| 2 | `core$with_open` | `const__N` declaration order |
| 2 | `main$repl` | the dead `nop; nop; athrow` tail |

## The block: five classes, and `cdelta.py` sizes it exactly

```
 3 classes    -1 net (extra 1, missing 2)  OTHER
         +1 cloiure.core.Vec
         -1 cloiure.pprint$exponential_float
         -1 cloiure.repl$source_fn
 1 classes    +1 net (extra 1, missing 0)  RECURDUP
         +1 cloiure.pprint$pprint_ns_reference$fn__1
 1 classes    -3 net (extra 0, missing 3)  RECURSHARE
         -3 cloiure.repl$find_doc
total: 5 classes, extra 2, missing 5, net -3
```

**Five classes and seven stores in all**, against `60 classes, extra 114,
missing 67` when the family was first partitioned and `38, 112, 15` after the
2026-09-06 rule. `RECURDUP` and `RECURSHARE` are the arm continuation seen from
both sides -- the reference writes a `recur` we share, or the reverse -- and
`repl$find_doc` alone is three of the five missing:

```
R 323: aload_3   324: aconst_null   325: astore_3   326: aload 4   328: aconst_null
O 323: goto 329  326: pop           327: aconst_null  328: pop     329: aload_3
```

**This is the tier's only block and it is priced at seven decisions.**

## The four singles

**`core$fn__82` is the reader's own metadata**, and it is a *column* question
rather than a line one. `sipush 7263` against our `sipush 7248` and `iconst_3`
against `sipush 769`: the emitted text writes
`(def ^{:dynamic true :line 7263 :column 3 :file "…"} …)` literally, and
Clojure's reader **overwrites** `:line` and `:column` from where it actually
reads the form. Getting 7263 and 3 means the `def` has to sit physically at line
7263, column 3 -- two characters of indentation inside the `let` that wraps it.
`preferred-line-length` is `Integer.MAX_VALUE` and one top-level form is one
line, so this is the column tax from the inside.

**`reflect/AsmReflector$fn__6` and `core$with_open` are `const__N` declaration
order** -- a `Var` field and a `Keyword` field swapping places, and the
`AFn` field of `core$with_open` moving one slot. That question is closed at
**1822 to 11**: `const__N` counts every constant the analyser registers, so a
different *number* of registrations elsewhere renumbers the rest, and
`core$with_open` is its own only witness at `core.clj:3852`.

**`main$repl` is the dead tail.** The reference writes
`823: goto 829  826: pop  827: aconst_null  828: pop  829: goto 745` and we write
`823: goto 745  826: nop  827: nop  828: athrow  829: pop` -- Clojure's
unreachable `nop; nop; athrow` after a `goto`, framed because the verifier
demands it, in a different arrangement. Two instructions.

**`core/Vec` needs three things**, which is why 108 rows sit on it: a clearing
store (`+1` in `cdelta`'s `OTHER`), an evaluation order -- the reference reads
the `am` field where we read `cnt` and call `Numbers.inc` -- and **method
order**, `reversed()` appearing at a different index. Both builds declare
`reversed()` exactly once and the same twenty interfaces, so it is an ordering
difference and not an extra method; the first reading of the diff said "an extra
method we emit and the reference does not", and that was wrong.

## The reading

**Nine live classes, four mechanisms, largest five** -- so unlike the sixteen,
this population does collapse, and the block is the binding-scope clearing
cluster at its smallest recorded size: **5 classes and 7 stores**, against 60
classes and 181 stores when it was first partitioned. Two of the four singles
are a closed question (`const__N` order at 1822 to 11), one is the column tax
seen from inside a `def`'s metadata, and one is two dead instructions.

**And `core/Vec` will not close on the clearing store alone.** It is the largest
of the nine by rows and needs three separate things, so the block's five classes
are really four that a clearing rule could close and one that it could only
improve.
