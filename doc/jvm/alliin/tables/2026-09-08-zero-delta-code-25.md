# The `CODE` tier's zero-opcode-delta half at `class=2718 differing=154` (2026-09-08)

Branch `slots-order-agent`, base master `7f17b3a9`, worktree
`agent-a8ea2e98f6fbf9310`. Every number comes from `cljhalf.sh` over a
whole-module decompile of this worktree's own build. **The base is 154**, not
the 156 the brief carried; two more had closed on master since the gate that
produced that figure.

| tier | base 154 | after `leadSunk` + `bindSunk` |
| --- | ---: | ---: |
| CODE -- `javap -p -c -constants` differs past the pool indices | 50 | -- |
| ATTR -- `-c -constants` identical, `-c -l -constants` differs | 98 | -- |
| POOL -- identical mnemonics and operands, only the `#N` differ | 6 | -- |
| `differing=` | 154 | **149** |

**Twenty-five of the fifty CODE classes have a two-way opcode delta of zero**,
so `cljone.sh` and `mass.py` read `delta 0 plus 0 minus 0` for every one of them
before a fix and after. The verdicts below come from `javap -p -c -constants`
diffed as an ordered sequence with `#N` normalised away, and each row's family
is decided by what the differing hunks *are*: a moved run of the same
instructions is `ORDER`, a slot index is `SLOT`, an `ldc`/`sipush` operand is
`OPERAND`, and a hunk that is identical text with a different pool *comment* is
`NAME`.

| family | classes | closed here |
| --- | ---: | ---: |
| `ORDER` -- a statement or `let` on the wrong side of a call-argument boundary | 12 | **4** |
| `NAME` -- `const__N` renumbering only | 9 | 0 |
| `OPERAND` -- a `:line`/`:column` constant crossing 127 | 1 | 0 |
| `SLOT` -- a scope that closes later than the reference's | 1 | 0 |
| placement `__init` | 2 | 0 |

## `ORDER`: the boundary between a statement and the argument it belongs in

Every member is the same question asked at one call: **did the source write this
statement in front of the call, or inside one of its arguments?** Clojure emits
arguments left to right, so the answer is visible in the reference bytecode as
whether the earlier arguments are already on the stack when the statement runs,
and the emitter currently guesses -- wrongly in both directions.

| class | which way it is wrong | verdict |
| --- | --- | --- |
| `cloiure/test/junit$message_el` | ours sinks `(indent)` **into** `start-element`'s third argument | hand patch byte identical, 0 lost |
| `cloiure/test/tap$print_diagnostics` | ours lifts `with-out-str` **out of** `(str "  actual:" …)` | hand patch byte identical, 0 lost; `bindSunk` closes half |
| `cloiure/core$send_via` | `(binding [*agent* a] …)` is `.dispatch`'s 2nd argument | **closed**, `bindSunk` |
| `cloiure/core$load_all$fn__1` | `(binding [*loaded-libs* …] …)` is `commute`'s 3rd argument | **closed**, `bindSunk` |
| `cloiure/core$load_all$fn__1$fn__1` | the same site | **closed**, `bindSunk` |
| `cloiure/main$report_error` | `with-out-str`'s `s#` inside `report-str`'s initialiser | **closed**, `bindSunk` |
| `cloiure/core$rsubseq` | the `when-let`'s `[e :as s]` sunk into `take-while`'s 2nd argument | open -- `sunk` over-reaching |
| `cloiure/core$subseq` | the same | open -- `sunk` over-reaching |
| `cloiure/pprint$write` | `with-pretty-writer`'s `base-writer#` lifted out of its argument | open |
| `cloiure/core$emit_defrecord` | `aload 10; aload_0` against `aload_0; aload 10`, four lines | open, not isolated |
| `cloiure/core$emit_defrecord$ilookup__1` | a `getstatic; iconst_2; anewarray …` run moved, plus a `<clinit>` const block | open |
| `cloiure/pprint$compile_directive`, `cloiure/pprint$fn__7`, `cloiure/reflect/AsmReflector$fn__6` | a moved run with the branch targets shifted behind it | open |

`junit$message_el` is the whole family in one excerpt. Reference:

```
     0: invokestatic  #16   // Method cloiure/test/junit$indent.invokeStatic:()
     3: pop
     4: aload_0
     5: getstatic     #22   // Field java/lang/Boolean.FALSE
     8: iconst_1
     9: anewarray     #24   // class java/lang/Object
```

Ours:

```
     0: aload_0
     1: getstatic     #17   // Field java/lang/Boolean.FALSE
     4: iconst_1
     5: anewarray     #19   // class java/lang/Object
     8: dup
     9: iconst_0
    10: invokestatic  #24   // Method cloiure/test/junit$indent.invokeStatic:()
    13: pop
```

The stack is empty at the reference's `pop`, so `(indent)` is a statement; ours
renders `(start-element tag false (do (indent) (if message …)))`, which is the
merge value `(do (indent) (if …))` inlined whole into the argument that reads
it. Writing the source's own order by hand -- `(do (indent) (do (start-element
tag false (if message …)) (element-content (let …)) …))` -- takes
`cloiure/test/junit.clj` from `differing=1` to `differing=0` over the whole
library.

`tap$print_diagnostics` is the mirror image. Reference `ldc "  actual:";
iconst_1; anewarray` at 335 against ours at 375: the reference builds `str`'s
argument array *before* creating the `StringWriter`, because `with-out-str` is
inside `(str "  actual:" …)`. Moving the `(let [s#] (do (push-thread-bindings
…) …))` into that argument by hand takes `cloiure/test/tap.clj` from
`differing=1` to `differing=0`.

`core$send_via` and `core$load_all$fn__1` were hand-patched the same way in
`cloiure/core.clj` before any decompiler change: `differing=32 -> 29`, three
gained and none lost, which is what priced `bindSunk`.

**`rsubseq` and `subseq` are the third direction and are open.** Ours emits

```clojure
(take-while (mk-bound-fn sc end-test end-key)
            (let [[e :as s] temp__2__auto__] (if ((mk-bound-fn sc start-test start-key) e) s (next s))))
```

where the source's `when-let` binds `[e :as s]` around the whole `take-while`,
so the reference evaluates the destructuring first and ours evaluates
`(mk-bound-fn sc end-test end-key)` first. `javap` shows the run
`aload_0/aload_1/aconst_null/astore_1/aload_2/aconst_null/astore_2/invokestatic`
at reference pc60 and at our pc34. That is `sunk` sinking a `let` past an
earlier sibling argument, which is the widening `doc/DEAD-ENDS.md` prices at 54
classes without the destructuring-temp guard; the guard is doing its job at
other sites and declines nothing here, because the sunk binding *is* the
destructuring temp's consumer rather than a link in its chain.

## `NAME`: nine classes whose only difference is a `const__N` index

`cloiure/core$_SLASH_`, `core$condp$emit__1`, `core$emit_defrecord$imap__1$fn__3`,
`core$load_one`, `core$with_open`, `core/server$remote_prepl`,
`pprint$convert_ratio`, `pprint$pprint_condp$fn__1`, `pprint$translate_param`.
Every instruction and every operand agrees; only the pool *comment* moves --
`Field const__0` against `Field const__2`, `const__13` against `const__14`.
`core$with_open` is the same fact seen in `<clinit>`, where the const
initialisers are emitted in a different order.

This confirms the standing reading rather than opening anything: the index is a
function of the order the emitted text first mentions each constant, so it is an
**effect** of `ORDER` and `LINES`, never a fix of its own. There is no namer to
write here.

## `OPERAND` and the placement `__init`s

`cloiure/java/io$fn__46` is `sipush 301` against `sipush 298` and `bipush 17`
against `bipush 70` at four sites -- a reader `{:line :column}` pair on a lifted
constant. `cloiure/pprint/cl_format__init` is the zero-delta member of the
`sipush`/`bipush` group the brief names, and the seven with a delta are
`core/server__init` 58, `repl__init` 38, `main__init` 36, `pretty_writer__init`
30, `interop__init` 28, `core_deftype__init` 4 and `gvec__init` 2. All nine
close when the placement does and none is reachable from an instruction rule.

## `SLOT`: one class, and it is a scope that closes late

`cloiure/core$defn__1`. Sorted `LocalVariableTable` rows, reference against
ours:

```
    406   124   12  inline      /    406   266   12  inline
    532   140   12       m      /    532   140   13       m
    567   105   13       m      /    567   105   14       m
```

`inline` dies at 530 in the reference and at 672 in ours, so the reference
reuses slot 12 for the first `m` and we do not. That is a `peeled` refusal of
the same shape as `pprint$write_initial_lines$fn__1`
(`doc/tables/2026-09-07-slots-nine.md`), not a new cause.

## The `SLOTS` family with a delta

| mass | class | verdict |
| ---: | --- | --- |
| 8 | `cloiure/pprint$pprint_defn$fn__1` | **closed**, `leadSunk` |
| 6 | `cloiure/pprint$pprint_ns$fn__1` | slots closed by `leadSunk`; two `LineNumberTable` rows left (`line 231` against `230` at pc72 and pc93, `240/230/230` against `237/240/240` at pc426/464/473) |
| 20 | `cloiure/pprint$pprint_ns_reference$fn__1` | not reached |

`pprint_ns$fn__1` is now a `LINES` class and belongs to that front.
