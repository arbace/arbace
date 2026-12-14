# The clj half re-partitioned at `differing=189` (2026-09-07)

Branch `tagkey-192` off master `af487576`, worktree `agent-aaa992fd6c8adaec2`.
One whole-module decompile of this worktree's own build and the `cljhalf.sh` AOT
of it -- the emitted tree and the class files compared are the same run.

**The base was 190 and not the 192 the banner carried**, and 189 after the two
fixes of this branch.

**The partition before this one was taken with `javap -l` and every class read
as line-identical.** `javap -l` without `-c` prints
`bad combination of options: -l without -c, line number and local variable
tables will not be printed` and then only the member signatures, on stdout, exit
status 0. That partition said 115 POOLONLY, 12 POOLIDX, 28 LINES, 35 CODE -- the
constant pool as two thirds of the front. It is not.

| family | classes | what it means |
| --- | ---: | --- |
| `CODE` | 63 | `javap -c -constants` differs in more than the pool indices |
| `LINESONLY` | 104 | `-c -constants` identical, `-c -l -constants` differs: a `LineNumberTable` or `LocalVariableTable` question and nothing else |
| `POOLIDX` | 12 | identical mnemonics and operands, only the `#N` differ |
| `POOLONLY` | 10 | `javap` identical on both, the class file differs -- pool order or attribute order |

`POOLIDX` and `POOLONLY` together are **22 classes**, not 127. They are an effect
of what the emitted text mentions and in what order, and no rule of their own.

## `LINESONLY`: 104 classes and 429 wrong line rows

Counted by `difflib` over `javap -c -l -constants`, one pair per wrong row.
5 of the 104 carry no line row at all and are a `LocalVariableTable` difference;
9 rows in the whole family are `LocalVariableTable` rather than
`LineNumberTable`.

By file: `pprint` 49, `core` 37, `main` 3, `test` 2, `core/reducers` 2, and one
each in `zip`, `repl`, `repl/deps`, `reflect`, `java/io`, `instant` and
`genclass__init`. **The `pprint` half is where the 25 `DEFDIRECTIVES` write-offs
live** and has to be netted before this is read as reachable.

By size the family is a tail with a short head: 40 classes carry one or two rows,
and the ten largest are

| rows | class |
| ---: | --- |
| 24 | `core$generate_class$emit_forwarding_method__1` |
| 16 | `pprint$fn__26` |
| 14 | `pprint$fn__34$fn__1` |
| 13 | `pprint$fn__46` |
| 13 | `pprint$fn__41` |
| 13 | `pprint$fn__27$fn__1` |
| 12 | `pprint$fn__51` |
| 12 | `core$load_lib` |
| 11 | `pprint$fn__33$fn__1` |
| 10 | `pprint$fn__39$fn__2` |

`.tmp/part189b.txt` and `rows189.txt` are what these came out of, and
`.tmp/part.py` and `rows.py` are the two scripts -- both take
`<reference module dir> <cljhalf mod dir> <list>`.
