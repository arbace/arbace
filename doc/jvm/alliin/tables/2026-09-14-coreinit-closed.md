# `cloiure/core__init` closed: the preimage ladder, and the two that were not

Base master `07575910`, worktree `lastclass`. `test/cljhalf.sh` on master's own
emitted tree reads `class=2718 differing=1 round-only=0 reference-only=16
caused=0` and the one class is `cloiure/core__init`; `mass.py` reads
`classes=1 total-delta=274`, all `META`.

## The loop that made this affordable

`cloiure.lang.Compile cloiure.core` alone, over master's stage-one classes,
reproduces the round's `cloiure/core__init.class` **`cmp`-identically in 3.5
seconds** and writes all 2232 classes `core.clj` generates. A `cmp` of those
2232 against `build/modules/alliin.cloiure` is the collateral check. Forty
minutes for a round, five for `cljhalf.sh`, three and a half seconds for this.
Every row below was measured with it and confirmed afterwards with the full
`cljhalf.sh`.

## The ladder

Positions are every `{:line :column}` pair the class builds, extracted from
`javap -p -c -constants` by pairing each `String line` keyword with the
`Integer.valueOf` after it and the `String column` after that.

| | edit to the emitted `cloiure/core.clj` | ref-only | ours-only | `mass.py` | core classes differing |
| --- | --- | ---: | ---: | ---: | ---: |
| base | master's emission | 2 | 11 | 274 | 1 |
| a | the two forward-declaration stubs deleted | -- | -- | -- | **AOT fails** |
| b | them written `#_#=(var cloiure.core/long)` | 2 | 11 | 260 | 1 |
| c | `(declare cat select-keys)` at 2783 | 1 | 10 | 260 | 1 |
| d | `max-mask-bits` and `max-switch-table-size` one line each | 0 | 9 | 260 | 1 |
| k | the nine `:arglists` written `'#=(cloiure.core/list …)` | 0 | 0 | 0 | 1 |
| l | the `dotimes` tail on 2714, its last form closing on 2727 | 0 | 0 | 0 | **0** |

Steps (e) and (f) of an earlier ladder reached the same place through the
`def-aset` and `defmacro` inverses instead of (k) and (l), and also read
`differing=0`; (l) is the one kept, because the read-time list is one rule where
the two inverses are two and is not specific to those two macros.

`l` also carries, between (d) and the end, four edits that do not move a reader
position and were found by diffing the `LineNumberTable` row by row:

| n | edit | rows |
| ---: | --- | ---: |
| 8 | `definline`'s trailing `#'cloiure.core/N` | -- (8 opcodes) |
| 13 | the `{:inline (nary-inline …) …}` attr map moved to its own recorded line | 26 |
| 1 | `cloiure.lang.PersistentList/creator` written `(. cloiure.lang.PersistentList creator)` | 1 |
| 3 | `:doc` moved from the meta map to `def`'s third argument | -- (pool order) |

With all of them the whole-library `cljhalf.sh` reads **`class=2718
differing=0`**, and the emitter now produces that file character for character.

## The two edits that were wrong, and what they cost

**Blanking the line a form used to close on breaks nine classes with no
instruction changed.** A generated class's `SourceDebugExtension` is
`LINE_BEFORE#1,n:LINE_BEFORE`, and `Compiler.compile` sets `LINE_BEFORE` to the
reader's line *after* the previous top-level form. `core$map`'s SMAP is
`2727#1,50:2727` because the `dotimes` block ends on 2727. A preimage that put
`(defmacro dotimes …)` entirely on 2714 gave `2714#1,63:2714` and
`cloiure/core$map` plus eight nested classes went differing. The same mistake on
the eight `def-aset` calls cost `core$aset_*` and `core$make_array`, nine more.
`cljhalf.sh` read `differing=18` for a preimage whose `core__init` was
byte-identical.

**Rewriting `:arglists` in `metaPairs` rather than at render time emits an
explicit attr map on every `defn` in the library.** `CloiureWriter.arglists`
reads `metaPairs`, `order()` matches the parsed arglists against the arity
heads, and `splitMeta`'s `keep` is `want != null && order == null` -- so an
`:arglists` text that no longer parses makes `order` null, `keep` true, and the
map is written out. The emitted radius went from one file to **all 45**. The
rewrite belongs on the rendered text, in `CloiureWriter.bareList`.

## Why the forward-declaration stub cannot simply be deleted

The emitted `dotimes` at `core.clj:2714` is the body of the `dotimes` at
`:3315`, because AOT writes `core$dotimes.class` at both and the second write
wins. That body expands to `(cloiure.core/let [n# (cloiure.core/long ~n)] …)`,
and the first *use* of `dotimes` is at `:2754`, 736 lines before `long` is
defined at `:3490`. With the stubs removed the AOT stops at
`cloiure/core.clj:2754` with `No such var: cloiure.core/long`. The occurrences
`forwardDeclared` keys on are inside a syntax quote and are not themselves uses;
the use is created when the macro is expanded. So the stub is necessary and the
only question was its cost, which `#_#=(var …)` takes to nothing.
