# The clj half at 128, partitioned by what `javap -p -c -constants` says (2026-09-08, master `979e0241`)

Base re-derived in a worktree: `cljhalf.sh class=2718 differing=128 caused=0`.
Every differing class `javap`ed on both sides and sorted by whether the
instruction *multiset*, the instruction *order* and the *text* agree.

| | classes |
| --- | --- |
| `SAMEJAVAP` -- `javap` identical, so lines, pool bytes or `LocalVariableTable` only | **87** |
| `MASS` -- the opcode multiset differs | **19** |
| `ZERO-ORDER` -- same multiset, different order | **7** |
| `ZERO-NAME` -- same order, text differs in a name or index | **15** |

The zero-mass `CODE` block is **22**, not the 25 an earlier partition gave; the
merges since moved it.

## `ZERO-NAME` (15) is pool renumbering and one count, not a rule target

| class | javap lines | what differs |
| --- | --- | --- |
| `core$condp$emit__1` | 52 | `const__N` |
| `pprint$translate_param` | 30 | `const__N` |
| `pprint$write` | 12 | pool index on `push_thread_bindings`, `write$fn__1`, `IFn.invoke` |
| `core$generate_interface` | 8 | pool index on `MethodVisitor` |
| `main$main_opt` | 8 | `const__N` and a pool index |
| `pprint$pprint_condp$fn__1` | 8 | `const__N` |
| `core$_SLASH_`, `core$emit_defrecord$imap__1$fn__3`, `core$load_one`, `core.server$remote_prepl`, `pprint$convert_ratio` | 6 each | `const__N` |
| `core$drop_while$fn__1$fn__1`, `core$generate_proxy`, `pprint$pprint_ns_reference$fn__1$fn__3` | 4 each | pool index |
| `repl__init` | 4 | `bipush 19` against `bipush 21` |

Fourteen of the fifteen are the constant pool renumbering under a text that
mentions things in a different order, which CLAUDE.md already prices as **an
effect and never a fix of its own**. `repl__init`'s `bipush` is a count and is
owned by the `LINESONLY` agent. Only `pprint$write` has a named cause of its
own, and it does not close -- see below.

## `ZERO-ORDER` (7)

| class | javap lines |
| --- | --- |
| `pprint.cl_format__init` | 16318 |
| `core$emit_defrecord$ilookup__1` | 902 |
| `reflect.AsmReflector$fn__6` | 234 |
| `pprint$fn__7` | 100 |
| `core$with_open` | 56 |
| `test.junit$message_el` | 38 |
| `core$emit_defrecord` | 4 |

## `MASS` (19), for orientation

`core__init` 288, `core.server__init` 58, `core$generate_class` 47, `repl$find_doc`
31, `main__init` 28, `tools.deps.interop__init` 28, `pprint$pprint_ns_reference$fn__1`
20, `repl$source_fn` 13, `core.server`… and a tail of 1 to 5.
`pprint$exponential_float` is **2**.
