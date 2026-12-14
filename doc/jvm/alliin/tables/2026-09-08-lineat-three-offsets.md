# The three offsets `lineAt` could be asked about, scored (2026-09-08)

Master `8c65d4ae`, `class=2718 differing=123`. Each candidate was priced from one
instrumented whole-module decompile before any build, and the two with a
population were then built and measured with `cljhalf.sh` against the same base.

## Where a placement's line comes from

| helper | offset asked about | call sites |
| --- | --- | --- |
| `lineOf(e)` | `e.bytecode.nextSetBit(0)` -- the exprent's **own** instruction | `expr()` for every non-ternary exprent |
| `lineSpanning(e)` | `getBytecodeRange(...)`.nextSetBit(0) -- the **union** with children | the `if` guards, the ternary heads, the switch heads |

`lineAt(offset)` then returns the line of the last row at or before that offset,
keeping the **last** row where several share one offset.

## The population at each site

`lineOf`, gated to `InvocationExprent`, over 297651 placement sites:

| | |
| --- | --- |
| sites where `lineAt(last own offset)` differs from today | **29 (0.0%)** |
| of those, in classes that already match byte-for-byte | **28 sites, 12 classes** |
| of those, in classes that already differ | **1 site, 1 class** (`cloiure/core__init`) |

An `InvocationExprent`'s own `bytecode` is the invoke instruction already, so
there is nothing at this site to move.

`lineSpanning`, by exprent kind, over 47550 sites:

| kind | sites |
| --- | --- |
| `IfExprent` | 43616 |
| `FunctionExprent` | 2641 |
| `AssignmentExprent` | 1235 |
| `SwitchHeadExprent` | 58 |
| `InvocationExprent` | **0** |

So a rule gated to `InvocationExprent` cannot fire here at all. Asking the head
exprent's **own** offset rather than the union's start:

| | |
| --- | --- |
| sites where the answer changes | **128 (0.27%)**, all `IfExprent` |
| in classes that already match | **113 sites, 28 classes** |
| in classes that already differ | **15 sites, 4 classes** |
| the four | `core/Vec` 6, `pprint$collect_clauses$fn__1` 6, `pprint$inc_s` 2, `core/VecSeq` 1 |
| delta, own minus range | +1 56, +2 40, +3 8, +5 7, +7 7, +4 4, +12 4, +29 2 |

## What each measured

| candidate | `differing=` | gained | lost | radius |
| --- | --- | --- | --- | --- |
| first row at a shared offset (`lines[i] > at`) | 123 -> **130** | 0 | 7 | 6 files |
| head exprent's own offset in `lineSpanning` | 123 -> **139** | 0 | 16 | 10 files |
| invoke offset in `lineOf` | not built -- 29 sites, 28 of them at risk | | | |

The sixteen losses of the second are `core$destvec_STAR_`, `core$doseq$step__1`,
`core$every_QMARK_`, `core$fn__58`, `core$for$emit_bind__1$do_cmod__1`,
`core$for$emit_bind__1$do_mod__1`, `core$spread`, `java/process$start`,
`java/shell$as_env_strings`, `main$skip_if_eol`, `main$skip_whitespace`,
`pprint$absolute_tabulation`, `pprint$ancestor_QMARK_`,
`pprint$pprint_simple_default`, `pprint$realize_parameter` and `test$run_test` --
macro expansions, every one, where the row before the branch belongs to an inner
piece of the expansion rather than to the test.

## What is left

The compiler fact behind all three is right: a call's row is written after its
arguments, so it sits on the `invoke`. What the class file does not record is
**which** of the rows inside a form's bytecode range belongs to the form itself,
and none of the three offsets is a proxy for it -- the range start is the
enclosing form's row, the branch is an inner expression's, and the exprent's own
offset is already what `lineOf` reads. The 27 off-by-one rows in `Vec` and the
131 within three lines across the tier want a different kind of evidence.
