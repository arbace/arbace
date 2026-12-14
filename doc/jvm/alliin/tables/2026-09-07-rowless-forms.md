# The rowless-form family, closed by census (2026-09-07)

Branch `lines-rowless-a43d67` off master `3c1afb73`, worktree
`agent-a43d67e2131f53a10`. Base re-derived in this worktree: **`class=2718
differing=178`**, not the 179 the brief carried and not the 189 before that.
Every number below is one decompile of this worktree's own build and the
`cljhalf.sh` AOT of it, so the emitted tree and the class files compared are the
same run.

## Which forms write a row, verified here rather than taken from a brief

`grep -n visitLineNumber Compiler.java` joined to the enclosing class
declaration gives thirty-one call sites in ten `Expr` types --
`InstanceFieldExpr`, `StaticFieldExpr`, `InstanceMethodExpr`, `StaticMethodExpr`,
`IfExpr`, `KeywordInvokeExpr`, `InvokeExpr`, `ObjExpr` (its own `<init>` and
`<clinit>`, never the enclosing method), `CaseExpr` -- plus `FnMethod`,
`ObjMethod` and `NewInstanceMethod`'s loop label. **`StaticInvokeExpr` is not
among them**, so a direct-linked call writes no row and the line in force at its
`invokestatic` is its last argument's.

Where each row lands matters as much as which type writes it. `IfExpr.doEmit`
marks **before** the test, so `lineSpanning` is right for a conditional.
`InstanceMethodExpr` and `StaticMethodExpr` mark after the target and the
arguments and immediately before the invoke, so `lineOf` is exactly right for
them. `InvokeExpr` marks twice, after the `fexpr` and again after the arguments.

## The rowless share is not a minority, and that is what closes the family

Over the 2734 AOT classes of the reference build:

| | count |
| --- | ---: |
| `LineNumberTable` rows | 24744 |
| direct-linked `invokeStatic` call sites (**no row**) | 13334 |
| `IFn.invoke` call sites (a row) | 2041 |

**87% of the var-call sites in the module write no row of their own.** A rule
that repairs a rowless form's placement therefore cannot borrow a line from its
sub-forms, because its sub-forms are overwhelmingly rowless too and carry the
same defect one level down.

## The worked case, and why it is not representative

`cloiure/data$diff_sequential`. `data.clj:64` is `(vec (map vectorize
(diff-associative` and its table is `62:0 65:6 66:29 67:55 67:62 67:66` -- six
rows for eight call sites, the two `(if (vector? _) ...)` at 65 and 66 and three
`RT.count`/`Numbers.max` at 67. `cloiure/core$map.invokeStatic` at pc 78 and
`cloiure/data$diff_associative.invokeStatic` at pc 75 write nothing, so
`lineOf` reads 67 for both and our text cut the whole `(map ...)` to 67, putting
the cursor past the 65 and 66 the two `if`s want. `my55.rows` charges both rows
`SKIPPED`.

`lineSpanning` does not fix it. The `(map ...)` exprent's `getBytecodeRange` is
`{62..80}`: the decompiler has already sunk the first two arguments into stack
temps, so the range starts at the *last* argument's `RT.count` and reads 67 as
well. Dumped: `RDUMP 67 67 span=62 own=78`.

## Four variants, priced

Each was built, `shape.sh` clean, and the first and fourth were measured with a
whole-module decompile and `cljhalf.sh`.

| variant | what it does | result |
| --- | --- | ---: |
| A: clamp to any descendant's `PLACED` line | a rowless call is placed no later than the lowest line recorded for any text placed inside it | **178 -> 185, +6 / -13** |
| B: clamp to the descendant's *occurrence* line | the same, reporting the line computed at this occurrence rather than the text's global minimum | inert on `diff_sequential`; the evidence is the sunk temp's earlier placement and the occurrence line does not carry it |
| C: clamp to *rowful descendants only* | only a ternary, or an invocation that is neither direct-linked nor on `cloiure/lang/Var` nor static on `cloiure/lang/*`, reports | inert on `diff_sequential`: the `(if ...)` reaches the frame as a `VarExprent` carrying the sunk text, indistinguishable by type from a bare local |
| D: clamp to `(if ` texts, propagated through rowless parents that themselves clamped | the chain is rooted only in conditionals | **178 -> 176, +2 / -0** |

**A's thirteen losses are one shape.** Eleven of the thirteen are inside a
syntax-quote construction or a `for` comprehension:
`core$maybe_min_hash` and five nested `iter__`, three
`core$build_positional_factory$iter__1__1*`, `core$for$emit_bind__1$do_mod__1`
and `$do_cmod__1`, `core$fn__88$fn__1`, `pprint$absolute_reposition`. The
instrumented dump names the culprit exactly: the clamp is driven by **bare atoms
and rowless sub-calls**. `(concat (list 'cloiure.core/defn) (list fn_name) ...)`
was clamped 303 -> 294 from `(list 'cloiure.core/defn)`, itself a rowless call
whose own 294 is noise; `(apply vector (seq (concat field_args ...)))` 298 -> 292
from the bare local `field_args`; `(range 0 (count over))` 303 -> 290 from the
constant `0`. The noise compounds, because every link in the chain is rowless.

The six gains were `core$filter_methods$fn__1`,
`core$generate_class$emit_unsupported__1`, `data$diff_sequential`,
`pprint$check_flags`, `pprint$format_simple_number` and `zip$up`.

**D is the one that lands.** Its two gains are `cloiure/data$diff_sequential` and
`cloiure/pprint$format_simple_number`, its radius is three emitted files --
`data.clj`, `main.clj`, `pprint/cl_format.clj` -- and it loses nothing. A
conditional is the only emitted form whose recorded line is reliably its own
(`IfExpr.doEmit` marks before the test), so rooting the chain there and
propagating it only through calls that were themselves clamped keeps the atoms
and the rowless sub-calls out of it. `doc/RULES.md` has the rule.

## The `#()` emission is worth exactly one class

`LispReader.FnReader` returns `RT.list(FN, args, form)`, a bare list with no
metadata, so a `#()` never rebinds `LINE` and its class records the **enclosing
analysed form's** line. Syntax quote strips `:line` and `:column`
(`syntaxQuote`'s `without(RT.LINE_KEY).without(RT.COLUMN_KEY)`), so every
macro-generated `(fn* [] ...)` is in the same position. We emit a zero-argument
`#()` as `(fn [] ...)` -- `CloiureSugar.literal` refuses at `n != 0` -- and a
written `(fn [] ...)` is a literal list that does carry its own reader line.

The size of that is a class-entry-line census rather than an argument. Taking the
`<init>`'s first `LineNumberTable` row for all 178 differing classes on both
sides: **21 differ, and 19 of the 21 are the `pprint` `DEFDIRECTIVES` write-off**
-- `pprint$fn__26$fn__1` through `pprint$fn__51$fn__2`, every one of them
recorded at 1327 by us against 1367 to 1591 in the reference, which a monotone
cursor cannot reach. Of the two that are left, `core$load_all$fn__1$fn__1` (6036
against 6037) is a **two**-argument `#(reduce1 conj %1 %2)` that we already
resugar, and its host is on the wrong line because the `binding` above it is
emitted unresugared. That leaves **`cloiure/main$repl$fn__2`**, `#(identity
true)` on `main.clj:418` inside an `(if (instance? ...))` on 416: the reference
records 416 and we record 417.

So the whole zero-argument `#()` emission question is worth **one class**, and
the change would move the recorded line of every zero-argument closure in the
module -- 74 `(fn [] ` occurrences in the emitted tree, against 20 zero-argument
`fn` forms in the shipped sources, of which about six are outside a syntax quote.
It is not worth a measurement at that price, and it is not the rowless-call
family.

## What is left of the family

Very little a placement rule can reach. The 34 over-cut rows of
`2026-09-07-lines-core-51.md` are forms that write no row, placed on a line read
off an offset inside themselves; D closes the two of them whose evidence is a
conditional, and for the rest the only evidence that could correct them -- the
lines of the forms nested inside -- is 87% noise by the census above. Six
variants have now been priced against this family: the nested-cut clamp (+4/-19
and +10/-243), the nested-descent filter (+9/-42), the five-character clamp
(+4/-19), and A (+6/-13) and D (+2/-0) here.
