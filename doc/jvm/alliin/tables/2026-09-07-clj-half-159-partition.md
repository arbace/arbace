# The clj half re-partitioned at `class=2718 differing=159` (2026-09-07)

Branch `census-159` off master `7a9a138f`, worktree `agent-a8bc0d5de0747588c`.
One whole-module decompile of this worktree's own build and the `cljhalf.sh` AOT
of that same tree, so the emitted text and the class files compared come from
one run: `class=2718 differing=159 caused=0`, which is the banner exactly.
Nothing in `src/` was changed for it.

## The four-way partition

The criterion is the one the 189-era table set. `CODE` is `javap -c -constants`
differing in more than the pool indices; `LINESONLY` is `-c -constants`
identical with `-c -l -constants` differing; `POOLIDX` is identical mnemonics
and operands with only the `#N` moved; `POOLONLY` is `javap` identical on both
with the class file differing.

| family | classes at 174 | classes at 159 |
| --- | ---: | ---: |
| `CODE` | 60 | **53** |
| `LINESONLY` | 102 | **98** |
| `POOLIDX` | 12 | **8** |
| `POOLONLY` | 0 | **0** |

`javap -l` **without `-c`** prints no table at all, and every row here was taken
with both flags. A method's rows are compared as an ordered multiset, never
through a dict keyed by pc, and `<clinit>` -- whose javap header is
`public static {};` and has no `(` -- is matched by a header regex that ends at
`;` rather than at `)`.

## Netting the write-offs out

| write-off | family | classes | why |
| --- | --- | ---: | --- |
| `defdirectives` | `LINESONLY` | **30** | every line row the class gets wrong reads `our=1327`, and no other class in the 159 satisfies that. All 30 are `cloiure/pprint$fn__2x`/`$fn__3x`/`$fn__4x`/`$fn__5x` |
| `cloiure/core__init` | `CODE` | 1 | `core.clj` defines `dotimes` twice, both compile to one class, the emitter renders the later body at the earlier line, and the bootstrap body exists in no class file |
| `cloiure/core$generate_class` | `CODE` | 1 | refuted from three directions |
| `cloiure/genclass__init` | `LINESONLY` | 1 | the hash-order write-off |
| `cloiure/main$repl_opt$fn__1` | `LINESONLY` | 1 | the `#()` reader-metadata shift, priced at one class against a radius of 74 `(fn [] ` occurrences. It is the **only** class of the 98 whose `LINESONLY` verdict is a `LocalVariableTable` name (`p1__6#` against `p1__4#`) with no line row wrong at all |
| | | **34** | |

| | reachable | written off | total |
| --- | ---: | ---: | ---: |
| `CODE` | **51** | 2 | 53 |
| `LINESONLY` | **66** | 32 | 98 |
| `POOLIDX` | **8** | 0 | 8 |
| `POOLONLY` | 0 | 0 | 0 |
| | **125** | 34 | 159 |

## Instruction mass

`python3 test/classify/mass.py build/modules/alliin.cloiure <aot> <list>`, run
with no gate in flight: **`classes=159 total-delta=2032`**, and every one of the
2032 is inside the 53 `CODE` classes -- `LINESONLY` and `POOLIDX` are zero-mass
by construction. Two write-offs carry **1393 of it, 68.6%**:
`core$generate_class` 875 and `core__init` 518. **Reachable mass is 639.**

| family | classes | delta |
| --- | ---: | ---: |
| `OTHER` | 37 | 334 |
| `META` | 3 | 132 |
| `RECURDUP` | 4 | 98 |
| `SLOTS` | 6 | 44 |
| `RECURSHARE` | 1 | 31 |

The heads of the reachable mass are `pprint$exponential_float` 86,
`repl__init` 80, `core/server__init` 60, `core$destmap_STAR_` 59,
`main__init` 44, `pprint$pprint_ns_reference$fn__1` 42,
`core$destmap_STAR_$fn__4` 42, `repl$find_doc` 31,
`pprint/pretty_writer__init` 30, `tools/deps/interop__init` 28.

**20 of the 51 reachable `CODE` classes carry no mass at all**, which is the
part `mass.py` is blind to by construction -- they differ in the *order* of the
same instructions, or in a field or class name inside the `Code` text:

```
core$_SLASH_            core$condp$emit__1      core$emit_defrecord$ilookup__1
core$emit_defrecord$imap__1$fn__3   core$load_all$fn__1     core$load_one
core$rsubseq            core$send_via           core$subseq
core$with_open          core/server$remote_prepl            pprint$convert_ratio
pprint$fn__7            pprint$pprint_condp$fn__1           pprint$translate_param
pprint$write            pprint/cl_format__init  reflect/AsmReflector$fn__6
test/junit$message_el   test/tap$print_diagnostics
```

`cljone.sh` and `mass.py` both read `delta 0 plus 0 minus 0` on all twenty. For
any of them the arbiter is `cmp` on the class in the work directory and
`javap -p -c -constants` read side by side.

## Wrong line rows

430 rows over the 98 `LINESONLY` classes, of which **241 are `defdirectives`**
and 8 are `genclass__init`, leaving **181 reachable rows in 66 classes**.

| file | classes | rows |
| --- | ---: | ---: |
| `cloiure/core` | 34 | 94 |
| `cloiure/pprint` | 17 | 53 |
| `cloiure/main` | 2 | 7 |
| `cloiure/core/reducers` | 2 | 6 |
| `cloiure/core/server` | 2 | 4 |
| `cloiure/test` | 2 | 4 |
| `cloiure/repl` | 1 | 4 |
| `cloiure/core/VecSeq` | 1 | 3 |
| `cloiure/instant` | 1 | 2 |
| `cloiure/core/Vec`, `cloiure/java/io`, `cloiure/reflect`, `cloiure/zip` | 4 | 4 |

The head is `core$generate_class$emit_forwarding_method__1` at **24 rows**,
alone worth 13% of the reachable line front and four times the next class.
After it: `pprint$format_ordinal_english` 9, then
`pprint$collect_clauses$fn__1`, `pprint$check_flags`, `core$fn__82$fn__1` and
`core$add_annotations` at 6 each, `core$generate_proxy$gen_method__1` and
`core$generate_class$emit_get_var__1` at 5, and `repl$doc`,
`pprint$format_logical_block`, `pprint$format_integer`, `main$ex_str`,
`core/reducers$cat` and `core$destmap_STAR_$bk__1` at 4.

## `POOLIDX`, all eight

```
core$drop_while$fn__1$fn__1   core$emit_method_builder   core$fn$psig__1
core$generate_interface       core$generate_proxy        main$ex_triage
main$main_opt                 pprint$pprint_ns_reference$fn__1$fn__3
```

The instructions and their operands are identical on both sides; only the pool
indices moved. Pool order follows the order the emitted source mentions each
class, so this tier is an effect of what the text says and in what order, never
a target of its own.

## Which seam owns what

| population | classes | seam |
| --- | ---: | --- |
| `LINESONLY` reachable, `core` and `pprint` bodies | 51 | the placement-key lifecycle |
| `LINESONLY` reachable, rows wanting a line above text already emitted | (subset of the same 66) | the cut arbitration |
| `CODE` `RECURDUP` + `RECURSHARE` | 5 | the `recur` rendering and instruction tier |
| `CODE` `SLOTS` | 6 | binding scope and the `sunk` gates |
| `CODE` zero-mass (order or a name) | 20 | binding scope and the `sunk` gates -- an ordering question by elimination, since the multiset is identical |
| `CODE` `META` | 3 | the placement-key lifecycle: all three are `__init` classes whose lifted constants carry reader `{:line :column}` |
| `CODE` `OTHER` remainder | 17 | unassigned; `OTHER` is a bucket, not a cause -- price each before adopting one |
| `POOLIDX` | 8 | none: an effect of the other three |

The two `__init`-heavy `CODE` families -- `META` at 3 classes and the four
`__init` classes inside `OTHER` (`repl__init` 80, `pretty_writer__init` 30,
`cl_format__init` 0, `gvec__init` 4, `core_deftype__init` 8,
`interop__init` 28) -- are the same fact as the reachable line front seen from
the class-file side: what the emitted text says, and on which line, decides both.

## The four censuses

All four were taken over the same decompile and AOT, and all four are clean.

| census | expected | measured |
| --- | --- | --- |
| `goto 0` (an infinite loop the reference has not) | 0 delta | **0**: 32 classes carry one on both sides, the two sets identical, neither direction non-empty |
| `Reflector.invoke*` per class, the three entry points counted separately | identical | **identical**: 24 classes, `invokeStaticMethod` 14, `invokeInstanceMethod` 11, `invokeNoArgInstanceMember` 14, `diff` of the two per-class lists empty |
| placeholder, `:reason "…"` over the emitted `.clj` | 1 | **0** -- `closure cloiure/core/server$remote_prepl$fn__1` has closed since the count was written; `grep -rn alliin --include='*.clj'` over the tree is also empty |
| `$AL:` | 0 | **0** |
| class names, both directions | 0 / 16 | **round-only 0, reference-only 16**, all `core$eval5NN` |

The reflective census must be taken **per class**: the gate's `37 / 37` is a
`grep -rac` over the whole module, so it counts the Java half too and it does
not count `invokeNoArgInstanceMember` at all, which is exactly how a lost hint
and an invented one cancelled inside it for days. The script is
`awk` over one batched `javap -p -c` of all 2718 classes per side.

## Method

```sh
./make/make.sh
java -Xmx24g -p build/modules -m alliin.decompiler/decompiler.main.decompiler.ConsoleDecompiler \
     -g -s build/modules/alliin.cloiure <dec>/src/alliin.cloiure/share/classes
./test/cljhalf.sh <dec>/src/alliin.cloiure/share/classes <half>
```

then `javap -p -c -constants` and `javap -p -c -l -constants` per differing
class for the partition, one batched `javap -p -c` per side for the censuses,
and `mass.py` last, with nothing else running.

## What the battery could not reach, and the 111 probes that now do

`behave.sh` was 479 calls and read `differ=0 ph=0 meta=0 val=0` over all 45
namespaces. It is 590 now and reads the same. **Nothing was found**, which is
the honest answer, but three of the areas the new probes opened were reachable
by no call at all before, and each is demonstrated below by reverting one line
of an *original* source and showing which probes move.

| area | probes | was | demonstration: one line reverted in the original source |
| --- | ---: | --- | --- |
| `gen-class`'s emitted bytecode, loaded | 5 | one probe took the byte length and sum, which cannot say whether the class verifies | `(. gen push (int 0))` -> `(. gen push 0)` at `genclass.clj:346,354,361`, the documented `LDC2_W 0L` defect: `genclass/define-class-init-state` reads **`!java.lang.VerifyError`**, and the two byte-sum probes only change their checksum |
| `code-dispatch` beyond `defn` | 15 | one probe, `(defn f [x] (if x 1 2))` | `(if (vector? lis)` -> `(if (seq? lis)` and `(drop 3 alis)` -> `(drop 4 alis)` in `dispatch.clj`: `pprint/code-ns`, `code-ns-reference`, `code-condp` and `code-condp-ternary` all move, `pprint/pprint-code` does not |
| `junit`'s report bodies | 6 | `with-junit-output` was probed by `macroexpand-1`, so the 130 lines that write the XML were untested | the `(if message …)` arms swapped in `message-el`: `junit/failure-el`, `junit/error-el` and `junit/report-run` move, the five older `junit/*` probes do not |
| `AsmReflector` | 4 | the seven `reflect/*` probes all use `JavaReflector`; the whole `deftype` was unreached | `(remove nil?)` -> `(remove some?)` in the `visit` method: `reflect/asm-bases` reads `()` |
| `cloiure.core.server` | 2 | `meta/`-only: "start-server and remote-prepl open sockets" | `(alter-var-root #'servers dissoc name)` dropped from `stop-server`: `server/stop-server` reads `[true true true]` against `[true nil true]` |
| `cl-format` directives | 40 | 14 of about 30 directives | see below |
| `pprint/write` options and `*print-base*` | 12 | `:length`, base 16 and base 2 | reaches `base-str`, `convert_ratio`, `:suppress-namespaces`, `:miser-width`, `:right-margin`, `:level`, `:dispatch` |
| map destructuring | 10 | 6 probes | `core$destmap_STAR_` carries 111 of the reachable mass |
| `repl/find-doc`, `repl/dir`, `Throwable` printing | 6 | `repl$find_doc` is 31 of the reachable mass and was unreached | |
| per-type `gvec` hash | 4 | `:int` and `:long` only | `:double`, `:byte`, `:char` |

**One branch was found unreachable by the new probes themselves and then
covered.** `format-ordinal-english`'s `(not (empty? head-str))` arm -- the one
that appends `"th"` to a scale word -- is taken only when the *last* group of
three digits is zero. `~:r` on 42, 3, 21, 1990 and 1234567 all miss it: reverting
`"th"` to `"eth"` moved **nothing** in a 580-call battery. `~:r` on 1000 is
`"one thousandth"`, and `pprint/cl-format-english-scale` now reads it.
That is the `~,2e` lesson again: **the probe value decides the branch, not the
directive.**

Five probes throw on both sides and are kept as probes of the throw:
`pprint/pprint-tab` is `UnsupportedOperationException` upstream, and four
`genclass/define-class-*` variants would be `ExceptionInInitializerError` were
`:load-impl-ns` not set false -- which is the discrimination that makes the
`VerifyError` above legible.

Determinism was established by running the battery twice against the unmodified
sources with `diff` reporting nothing, and again across six substituted
namespaces; the socket probe is loopback with an ephemeral port and was stable
over all of them.
