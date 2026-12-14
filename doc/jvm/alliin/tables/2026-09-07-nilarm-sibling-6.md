# The `ifCore` continuation population at 203: the six the brief named (2026-09-07)

Measured on a worktree decompile of `ad2b61d5` plus `CloiureBody.bareNil`
(`doc/RULES.md`, "The `if`'s own `nil` arm is a sibling statement"), against
`build/modules/alliin.cloiure`. `mass` is `test/classify/mass.py`'s normalised
two-way opcode delta at 203; the whole front is `classes=203 total-delta=2428`,
from `205 / 2432`.

| base | class | mass now | verdict | the probe behind it |
| --- | --- | ---: | --- | --- |
| differing | `cloiure/repl$print_doc` | **0** | **closed** | `bareNil` skip; the `nil` at 877..879 is the `if`'s else arm and `(when n nil)` at 879 is the continuation |
| differing | `cloiure/core$PrintWriter_on$fn__2` | **0** | **closed** | same rule, in the proxy's `close` method |
| differing | `cloiure/core$print_throwable$print_via__1` | 2 | open, rule fires and does not close it | `core_print.clj` is in the rule's radius and the class keeps a 2-opcode delta |
| differing | `cloiure/pprint$format_logical_block` | 2 | open | `bareNil` does not fire in `cl_format.clj` |
| differing | `cloiure/main$repl_opt` | **0** | **closed 2026-09-07**, and it was a wrong emission | an instrumented decompile of the `cloiure/main` group finds **no** site in `repl_opt` where `stats.get(i+1)` is a bare `nil`; the guard cut is never reached -- `ct.merge` is the `nil` arm's own discarded stack var -- and the defect was the continuation swallowed into the else arm; `doc/RULES.md`, "A `when`'s body is the head of the continuation" |
| differing | `cloiure/core$generate_class` | **875** | open, unmoved | `core.clj` is byte-identical to master's emission under the landed gate; the three states that did reach it are in `doc/DEAD-ENDS.md` and every one broke `core$filter$fn__2` or `pprint/dispatch.clj` |

## What the guard cut still refuses, and it is one condition

`ifCore`'s guard cut builds `(do (if c nil KEPT) TAIL)` and is gated on
`keptThrows != bareThrow(cut)` -- exactly one of the kept arm and the
continuation must be a bare `throw`. `main$repl_opt` reaches it with **neither**
being a throw, which is the arm-continuation generalisation
`doc/OPEN-THREADS.md` prices. Its emission is `aconst_null; goto <end>` where
the reference has `aconst_null; pop; goto <rest>`: our `nil` is in value
position and the reference's is in statement position. The role assignment the
block would need is the `keptThrows == true` one -- `armKeep = kept`,
`armFall = "nil"`, `tail = cut` -- applied when the kept arm *falls through* to
the continuation rather than diverging, and nothing in the block currently
distinguishes that from the kept arm being the continuation's tail.

## What did **not** move, checked rather than assumed

`grep -c 'goto  *0'` over `javap -p -c` of every class of both builds: **43
classes on each side, the same names and the same counts**, so no loop was
invented or lost. Reflective call sites `reference=37 round=37`. Class names
`reference-only=16 round-only=0`. Placeholder census 0 either way.
`behave.sh` `differ=0 ph=0 meta=0 val=0` over 479 calls and 1518 var shapes,
`cljsubst.sh` 45 of 45.
