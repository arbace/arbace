# `cloiure/core__init`'s reader positions, 28 reference-only to 2

Base master `d7baacd7` (`class=2718 differing=3`), worktree `coreinit-nested`.
Every `{:line :column}` pair the class builds, extracted from
`javap -p -c -constants` by pairing each `String line` keyword with the
`Integer.valueOf` that follows it and the `String column` after that.

| | base | after |
| --- | ---: | ---: |
| pairs the reference builds | 622 | 622 |
| pairs we build | 631 | 631 |
| reference-only | **28** | **2** |
| ours-only | **37** | **11** |
| `mass.py` delta | **348** | **274** |
| `cljhalf.sh` | `class=2718 differing=3 round-only=0 reference-only=16 caused=0` | the same |

`cdelta.py` reads `0 classes, extra 0, missing 0` on both.
`cljround.sh` reads 117 of 117 byte identical, 100.00% inverted, `0 newly
differ` on both baselines. The emitted radius is `cloiure/core.clj` alone.

## What closed, per family

| n | family | base -> after | the rule |
| ---: | --- | --- | --- |
| 8 | a quoted list nested inside another | `(291,45) (451,46) (4629,47) (4665,13/42/52) (4723,47) (6686,27)` all closed | `CloiureNs.metaPins` + `CloiureWriter.pinCuts`/`bootPins` |
| 1 | `eduction`'s `:arglists` `(7935,15)` | closed | `attrs`'s `limit` is inert at or above the cursor |
| 17 | valueless `def` at column 1 | 16 closed, `(2783,1)` left | `CloiureWriter.bootOpen` |
| 1 | `dotimes` `(2714,1)` | closed | `bootOpen` (it was the same mechanism, not a `joined` question) |

## What is left

| position | side | fact |
| --- | --- | --- |
| `(2783,1)` | reference-only, and `(2783,29)` ours-only | `core.clj:2783` is `(declare cat select-keys)`; the two `def`s the macro builds carry no reader metadata of their own, so both inherit the `declare` form's `(2783,1)`. Two `def`s written out literally cannot both start at column 1 of one line, and writing them as `(declare …)` is a macro inverse over a file-local macro |
| `(6723,1)` | reference-only, and `(6723,7)` ours-only | `max-mask-bits` now opens at 6722 and closes at 6723, because `formClose` finds no span and the `cl == null` value is written on its own line; `max-switch-table-size` is then appended at column 7. At the base the same pair was wrong the other way round (`max-mask-bits` at 6721, `max-switch-table-size` right), so this family is a wash and not a regression |
| `(2714,19)` and the eight `(3953,125)` … `(3988,127)` | ours-only | the nine literal lists with no preimage: `dotimes`'s `:arglists` and the eight `aset-*` ones are built inside `defmacro`'s and `def-aset`'s own syntax quotes in the source, so the reference's constants carry no reader position, while we write the list literally and the reader stamps it. Closing them is the `defmacro`/`def-aset` inverse and nothing less |

So the class's reader-position front is **two questions**, both named, and its
348 opcodes of `META` are down to 274 of which the nine literal lists are the
irreducible part.

## The dead end that was paid for, and its price

`bootOpen` applied to `owns` rather than to the `else` arm's open is **15
classes lost, 0 gained**: `own` is "the line the value sits on", `bootCuts`
derives `rest` from it, and `rest == at[0]` flattens the whole form onto its
opening line. `assert-valid-fdecl` then closes on `core.clj:222` where the
source closes it on 223, and the next form's `SourceDebugExtension` is
`LINE_BEFORE` -- `core$sigs` 3 classes, `core$map` 10, `core$trampoline` 2,
`core$data_reader_urls` 1. That is the same 16-lost trap the earlier probes hit,
and the way past it is that the form's **open** and the line its **value** sits
on are two different facts: the class file records the first in `Var.setMeta`
and the second in `formClose`'s SMAP spans.

## A measurement trap paid for here

`nsdec.sh` `cd`s into `build/modules/alliin.cloiure` and then uses its `$3`
relatively, so a relative out-dir stages the namespace's classes **inside the
reference build**. The next module decompile then reads them, three
sub-namespace files gain a duplicated trailing line, and `cljhalf.sh` reports
`class=2768 differing=104 reference-only=185` -- which reads exactly like a
104-class regression. Pass an absolute path, and check
`ls -a build/modules/alliin.cloiure` is `cloiure` and `module-info.class` alone.
