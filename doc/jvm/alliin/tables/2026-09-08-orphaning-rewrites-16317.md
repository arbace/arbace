# Every orphaning rewrite, named and counted (2026-09-08)

Branch `orphans6-aed29a` off master `e699d689`. **Base re-derived: `class=2718
differing=126 caused=0`.**

`derecur` was found by identity hashes, one case at a time. This is the same
question asked of every rewrite at once. `CloiureSugar.folded(was, now)` is the
single point through which every fold in `rewrite` passes; walking `was` and
`now` for source spans and printing the difference, with
`getStackTrace()[2].getLineNumber()` naming the call site, attributes every
orphaned key to the matcher that ate it.

Over 45 per-unit decompiles: **16317 dropped spans**.

| matcher | call site | spans |
| --- | ---: | ---: |
| `destructure` | 884 | **5561** |
| `doseq` | 949 | 2459 |
| `andOr` | 934 | 2438 |
| `ifLet` | 894 | 1051 |
| `closure` | 963 | 670 |
| `forComp` | 959 | 609 |
| `pprintBlock` | 914 | 592 |
| `whenLoop` | 868 | 587 |
| `assertArgs` | 919 | 566 |
| `cond` | 939 | 480 |
| `dotimes` | 954 | 269 |
| `quoted` | 879 | 243 |
| `condp` | 944 | 190 |
| `withOpen` | 899 | 182 |
| `assertion` | 924 | 128 |
| `printLengthLoop` | 929 | 119 |
| `loopBind` | 889 | 104 |
| `threaded` | 909 | 43 |
| `withLock` | 904 | 26 |

**A dropped span is not by itself a defect.** A resugar consumes the inner nodes
of an expansion and they are meant to disappear; the question is only whether
the line one of them recorded is evidence the surviving form should have taken.
`derecur` was different in kind -- it *rebuilt* a form as a new object rather
than consuming it -- which is why carrying was unambiguously right there.

## The blanket rule, measured

"A folded form takes the lowest line among the spans it consumed, when that is
lower than its own" is the obvious generalisation. It is implemented in three
places -- `folded` stores the consumed spans on the form, `rekey` reads them --
and it is **wrong**:

| | `differing=` |
| --- | ---: |
| master | 126 |
| lowest consumed line | **141** |

**2 gained, 17 lost**, radius eleven emitted files. The gains are
`core$deref_as_map` and `core$load_data_reader_file$fn__1`; the losses run
across `core$case`, both `every_pred` arities, two `some_fn` arities, three
`generate_proxy` helpers, `core$when_first`,
`core$validate_generate_class_options`, `core/server$prepl$fn__3`,
`pprint$format_logical_block$fn__1`, `pprint$realize_parameter` and all three
`test$test_vars` classes. Reverted.

That is the bound the census predicts: 16317 dropped spans against six reachable
lines is almost all blast radius, and a rule that fires on all of them loses
eight classes for every one it gains.

## Two of the six are not rewrites at all

**`core/reducers$cat` is not a `cond` orphan.** It wants a row at 269 and we
give 270, and the orphaned key at 269 is indeed the inner `(if :else (Cat. …)
nil)` the `cond` fold consumed. But the cause is one level up: the source has
`([left right]` on **268** and `(cond` on 269, and our emission has
`([left right]` on **269** and `(cond` on 270. The whole form is shifted by one
at the *arity head*, and the `cond`'s line follows from it. Lowering the `cond`
to the consumed 269 is a no-op, because the cursor is already at 269 when the
cut is offered -- which is exactly what the measurement shows: `reducers.clj` is
not in the eleven-file radius of the blanket rule. The arity head is
`arityLine`'s seam, where the record already says 0 of 1605 placements have any
cut below them.

**`core/VecSeq` is half a row-count difference.** Of its four wrong rows, two
are pcs at which **we emit no row at all** -- `pc=0 ref=59 our=None` and
`pc=32 ref=90 our=None` -- because our text puts those forms on lines that
already carry a row. The other two are off-by-one openings: `pc=46 ref=99
our=98`, where `genclass`-style `(recur (inc i)` opens on 98 and `gvec.clj:99`
writes it, and `pc=20 ref=104 our=103`, where `(or (instance? …) …)` shares 103
with `(identical? this o) true` and the source puts it on 104.

So of the six, **two are misattributed** and the remaining four (`cond` in
`pretty_character`, the syntax quote in `for$emit_bind__1` and
`doseq$step__1`, and `fn__82$fn__1`'s `try`/`fn*`) each need the `derecur`
treatment -- an identity-hash probe at their own matcher -- rather than a shared
rule. The census above says which matcher to probe for each.
