# The clj half re-partitioned at `class=2718 differing=134` (2026-09-08)

Branch `part5-a14c60` off master `ffcb0ba0`, worktree
`agent-a14c60ea5faf0825e`. One whole-module decompile of this worktree's own
build and the `cljhalf.sh` AOT of that same tree, so the emitted text and the
class files compared come from one run: **`class=2718 differing=134 caused=0`**,
which is the banner exactly. Nothing in `src/` was changed for it.

**`ffcb0ba0` does not carry `armCall`.** The `ifarg4-a14c60` rule that closes
`cloiure/core/server$remote_prepl$fn__1` was still unmerged when this was taken,
so that class is counted here as a live `CODE` member and will leave the tier on
the merge.

## The four-way partition

Same criterion as the 159-era and 189-era tables. `CODE` is
`javap -p -c -constants` differing in more than the pool indices, taken by
normalising `#\d+` to `#` and comparing; `POOLIDX` is that normalised form
identical with the raw one differing; `LINESONLY` is `-c -constants` identical
with `-c -l -constants` differing; `POOLONLY` is `javap` identical on both with
the class file differing.

| family | at 174 | at 159 | **at 134** |
| --- | ---: | ---: | ---: |
| `CODE` | 60 | 53 | **38** |
| `LINESONLY` | 102 | 98 | **90** |
| `POOLIDX` | 12 | 8 | **6** |
| `POOLONLY` | 0 | 0 | **0** |

## Netting the write-offs out

| write-off | family | classes | why |
| --- | --- | ---: | --- |
| `defdirectives` | `LINESONLY` | **30** | every line row the class gets wrong reads `our=1327`, and **no other class in the 134 satisfies it** -- the criterion still separates exactly this set. All 30 are `cloiure/pprint$fn__26..$fn__51` and their nested `$fn__N` |
| `cloiure/core__init` | `CODE` | 1 | `META`, mass 518 |
| `cloiure/core$generate_class` | `CODE` | 1 | `RECURDUP`, mass 875, refuted from three directions |
| `cloiure/genclass__init` | `LINESONLY` | 1 | the hash-order write-off, 8 rows |
| `cloiure/main$repl_opt$fn__1` | `LINESONLY` | 1 | the `#()` reader-metadata shift; still a `LocalVariableTable` name with **no** line row wrong |
| | | **34** | |

| | reachable | written off | total |
| --- | ---: | ---: | ---: |
| `CODE` | **36** | 2 | 38 |
| `LINESONLY` | **58** | 32 | 90 |
| `POOLIDX` | **6** | 0 | 6 |
| `POOLONLY` | 0 | 0 | 0 |
| | **100** | 34 | 134 |

## Instruction mass

`mass.py build/modules/alliin.cloiure <aot> <list>`: **`classes=134
total-delta=1728`**, all of it inside the 38 `CODE` classes. The two `CODE`
write-offs carry **1393, 80.6%**, so **reachable mass is 335**.

| family | classes | delta |
| --- | ---: | ---: |
| `RECURDUP` | 3 | 906 |
| `META` | 4 | 634 |
| `OTHER` | 126 | 157 |
| `RECURSHARE` | 1 | 31 |

**Only twelve classes carry any mass at all and ten of them are reachable:**

```
875 core$generate_class      RECURDUP   write-off
518 core__init               META       write-off
 86 pprint$exponential_float OTHER
 60 core/server__init        META
 31 repl$find_doc            RECURSHARE
 28 tools/deps/interop__init META
 28 main__init               META
 26 pprint$pprint_ns_reference$fn__1  RECURDUP
 13 repl$source_fn           OTHER
 13 core$destmap_STAR_       OTHER
  9 core$proxy               OTHER
  8 core_deftype__init       OTHER
```

**26 of the 36 reachable `CODE` classes carry no mass at all** -- they differ in
the *order* of the same instructions, or in a field or class name inside the
`Code` text, and `cljone.sh` and `mass.py` both read `delta 0 plus 0 minus 0` on
every one:

```
core$_SLASH_        core$condp$emit__1      core$emit_defrecord
core$emit_defrecord$ilookup__1              core$emit_defrecord$imap__1$fn__3
core$fn__82         core$load_one           core$print_throwable$print_via__1
core$rsubseq        core$subseq             core$with_open
core/Vec            core/server$remote_prepl            core/server$remote_prepl$fn__1
gvec__init          main$repl               pprint$base_str
pprint$convert_ratio                        pprint$fn__7
pprint$pprint_condp$fn__1                   pprint$translate_param
pprint/cl_format__init                      reflect/AsmReflector$fn__6
repl__init          test/junit$message_el   tools/deps/interop$invoke_tool
```

`core/server$remote_prepl$fn__1` leaves this list on the `armCall` merge, taking
it to 25. `test/tap$print_diagnostics` has left it since 159;
`test/junit$message_el` has **not** -- the note that both siblings closed on the
left-to-right argument fact is one class too generous.

## The line front

417 wrong rows over the 90 `LINESONLY` classes, of which **241 are
`defdirectives`** and 8 are `genclass__init`, leaving **168 reachable rows in 58
classes**.

| file | classes | rows |
| --- | ---: | ---: |
| `cloiure/core` | 27 | 75 |
| `cloiure/pprint` | 18 | 49 |
| `cloiure/main` | 4 | 25 |
| `cloiure/core/reducers` | 2 | 6 |
| `cloiure/repl` | 2 | 5 |
| `cloiure/core/VecSeq`, `cloiure/instant` | 2 | 4 |
| `cloiure/core/Vec`, `cloiure/java/io`, `cloiure/reflect`, `cloiure/zip` | 4 | 4 |

The head is `core$generate_class$emit_forwarding_method__1` at **24 rows**, as
it was at 159; **`main$ex_triage` is new at 19** and is now the second. After
them `pprint$format_ordinal_english` 7, then `core$fn__82$fn__1`,
`pprint$collect_clauses$fn__1` and `pprint$pll_mod_body$inner__1` at 6, and
`core$generate_class$emit_get_var__1` 5.

**Three `LINESONLY` classes have no wrong line row at all** and are a
`LocalVariableTable` question rather than a placement one:

- `main$repl_opt$fn__1` -- the `#()` reader-metadata write-off, unchanged.
- `pprint$compile_directive` -- **row order only**. The same two rows,
  `399 208 15 remainder` and `409 198 16 offset`, sit at a different position in
  the table. Its instruction half closed with the capture fix; this is what is
  left.
- `pprint$fixed_float` -- row order **and** a scope end: ours reads
  `814 659 23 fixed_repr` and `827 646 24 prepend_zero` against the reference's
  `814 664` and `827 651`, five bytes short on both.

## `POOLIDX`, all six

```
core$drop_while$fn__1$fn__1   core$generate_interface   core$generate_proxy
main$main_opt                 pprint$pprint_ns_reference$fn__1$fn__3   pprint$write
```

`pprint$write` is **new here and it is a promotion**: it was `CODE` at 159 and
its instruction half closed with "a binding whose store runs on an empty operand
stack was written in front of the call". Pool order follows the order the
emitted source mentions each class, so this tier is an effect of the other three
and never a target of its own.

## Which seam owns what

| population | classes | rows / mass | seam |
| --- | ---: | ---: | --- |
| `LINESONLY` reachable, `core` and `pprint` bodies | 45 | 124 rows | **the placement-recording side** -- `record()`, `hits()`, `places`, `rekey` |
| `LINESONLY` reachable, `main` | 4 | 25 rows | the same; `main$ex_triage`'s 19 are three quarters of it |
| `LINESONLY` reachable, the rest | 9 | 19 rows | the same |
| `LINESONLY` with no wrong row | 3 | 0 rows | **nothing yet** -- one write-off, one row order, one scope end; `sunk`/`lifted` owns the scope end |
| `CODE` `META` reachable | 3 | 116 | **the placement-recording side** -- all three are `__init` classes whose lifted constants carry reader `{:line :column}`, the same fact as the line front seen from the class-file side |
| `CODE` `RECURDUP` + `RECURSHARE` reachable | 2 | 57 | the `recur` rendering |
| `CODE` `OTHER` with mass | 5 | 129 | `pprint$exponential_float` 86 is re-priced below and is two facts; the other four unassigned |
| `CODE` zero-mass | 26 | 0 | **`sunk`/`lifted` and the arm/continuation seam** -- an ordering question by elimination, since the multiset is identical. `armCall` takes one of them |
| `POOLIDX` | 6 | 0 | none: an effect of the other three |
| the top-level open line | 0 | | no class in the 134 is attributable to it |

## `pprint$exponential_float` re-priced: two facts, and the residue is still a clearing store

It was recorded at a hand-patch delta of **86 -> 2** closing no class, the
residue named as "a clearing store on the exit path". Both halves re-measured
here with `cljone.sh` on the emitted `cl_format.clj` of this same decompile.

**The first fact is `sunk`'s and it is worth 86 -> 2, unchanged.**
`cl_format.clj:748` writes `w-mantissa (if w (- w exp-width))` as its own
binding and passes `(if w-mantissa (- w-mantissa (if add-sign 1 0)))` as
`round-str`'s fourth argument; we emit the whole `let` **inside** that argument.
Hoisting it by hand gives `delta 2 plus 0 minus 2` -- one `aconst_null` and one
`astore 5` the reference has and we do not.

**The second fact is the arm/continuation seam, and it closes the
instructions.** The residue is the `navigator` clear at the loop's exit join.
The source is `(let [[arg navigator] …] (loop […] …) navigator)`, so `navigator`
is read once **after** the loop and the reference emits
`1680: aload 5; 1682: aconst_null; 1683: astore 5; 1685: areturn` at the join.
We render it inside the `if`'s true arm -- `(do (if w … …) navigator)` -- so the
read is at 1655, before the `goto`, and the clearing store is never written at
all. Moving `navigator` out of the arm and after the loop by hand takes the
class to **`delta 0 plus 0 minus 0` with `javap -p -c -constants` identical**.

So the class is **two rules, not one**, and after both it is not closed but
**promoted**: `cmp` still differs and what is left is **5 `LineNumberTable`
rows** -- ours 744, 744, 749, 750, 751 against the reference's 745, 745, 748,
748, 748. It moves `CODE` -> `LINESONLY` and 86 of the reachable mass goes with
it.

**`cdelta.py` bins it wrongly and that is worth knowing.** On the unpatched
round it reads `1 classes -1 net (extra 0, missing 1) PRIM  the counter is int
on one side and long on the other`. The missing store is not a counter width; it
is the `navigator` clear. `cdelta.py`'s two columns are right -- `extra 0,
missing 1` is exactly the one store -- and its *label* is not. Read the
per-class javap before adopting the family name.

The whole-module `cdelta.py` at 134 is `total: 6 classes, extra 2, missing 17,
net -15`: `core$generate_class` -12 (`RECURDUP+PRIM`, the write-off),
`repl$find_doc` -3 (`RECURSHARE`), `pprint$exponential_float` -1,
`pprint$pprint_ns_reference$fn__1` +1 (`RECURDUP`), and `core.Vec` +1 against
`repl$source_fn` -1 netting to 0. **Five of the six are the `recur` family or a
write-off and the sixth is this class**, so there is no clearing-store
population outside them.

## The four unassigned `CODE OTHER` classes with mass, at 133 (2026-09-08)

Re-derived at master `232a109c`, which carries `armCall`:
**`class=2718 differing=133 caused=0`**. The four are 43 of the reachable mass
between them, and reading each one's `javap -p -c -constants` delta rather than
`mass.py`'s bucket **leaves only one genuinely unowned**.

| mass | class | what the javap says | seam |
| ---: | --- | --- | --- |
| 13 | `repl$source_fn` | the reference writes `232: aconst_null; 233: pop` and we do not, with a `const__14`/`const__15` pool shift behind it | **`NILPOP`** -- the discarded `nil`, already the largest of that family |
| 13 | `core$destmap_STAR_` | a truthy `dup; getstatic Boolean.FALSE` block over `(not= (count (select-keys …)) (count …))` and its `IllegalArgumentException`, present in the reference and shaped differently in ours | **unowned** -- the only one of the four, and it wants a probe before a family name |
| 9 | `core$proxy` | two `aconst_null; pop` pairs at 120 and 125 the reference writes and we do not | **`NILPOP`** |
| 8 | `core_deftype__init` | `sipush 398` against our `sipush 327`, then `bipush 15; Integer.valueOf; RT.map; IObj.withMeta` | **the column dimension** -- a reader `{:line :column}` map on a lifted constant, which is `META` and not `OTHER`. `mass.py` bins it `OTHER` because the delta does not match its `META` signature; the javap says otherwise |

So of the 43, **21 are `NILPOP`**, **8 belong with the eight `__init` classes the
column agent already owns**, and **13 are unowned**. `mass.py`'s family column is
a signature match on the delta and is not a cause; read the per-class javap
before adopting one, the same way `cdelta.py`'s `PRIM` label for
`exponential_float` is wrong while its columns are right.

## `w-mantissa` does not fit `opensEmpty`, and the refusal is upstream of it

`opensEmpty(name)` asks whether every `LocalVariableTable` row for `name` opens
at operand-stack depth 0, and for `w_mantissa` it **would hold**: the store is
`741: astore 26` with the row opening at 743, and the `(if w (- w exp-width))`
that feeds it starts at `716: aload 13` with an empty stack, `714: astore 25`
before it. So the operand-stack evidence is there.

**`lifted` never asks.** It walks the call's arguments from index 1 until it
finds one starting with `(let [`, and requires every argument before that one to
be `inert` -- an atom with no parenthesis, bracket, quote or space. For
`(round-str scaled_mantissa 0 (if (= k 0) …) (let [w_mantissa …] …))` the walk
passes `scaled_mantissa` and `0` and then stops at the `cond` chain, which is a
call, and returns null. `at` never reaches 4 and `opensEmpty` is never consulted.

So the hand-across to the `sunk`/`lifted` owner is: **the `inert` prefix
requirement, not `opensEmpty`, is what refuses `w-mantissa`**, and widening it
to "any argument, provided the `let`'s stores run at depth 0" is the same
operand-stack argument `opensEmpty` already makes. It is worth 86 -> 2 on this
class alone and its radius is unmeasured.

## `NILPOP` re-derived at 131, and `core$destmap_STAR_` probed (2026-09-08)

Re-derived at master `cdb1a289`: **`class=2718 differing=131 caused=0`**.

**The total is clean and the per-class counts are not.** Over the 131 differing
classes the reference carries **129** `aconst_null; pop` pairs and ours carries
**129**. Any census that sums them reads zero. **Six classes differ, net 0:**

| Δ | ref | our | class | direction |
| ---: | ---: | ---: | --- | --- |
| +3 | 24 | 21 | `core$generate_class` | missing (write-off) |
| +1 | 1 | 0 | `main$repl` | missing, at 827 |
| +1 | 1 | 0 | `repl$source_fn` | missing, at 232 |
| −1 | 1 | 2 | `pprint$base_str` | extra, ours at 95 and 101 against 98 |
| −2 | 1 | 3 | `core$destmap_STAR_` | extra, ours at 1348 and 1354 |
| −2 | 0 | 2 | `repl$find_doc` | extra, at 327 and 666 (`RECURSHARE`) |

**The membership has changed and two earlier entries were wrong.** The 44-era
count was `repl$source_fn` 13, `main$repl` 5, `pprint$base_str` 5,
`interop$invoke_tool` 2, `core$proxy` 1. `interop$invoke_tool` and `core$proxy`
now have **equal counts on both sides** and are not in the family;
`core$destmap_STAR_` and `repl$find_doc` are. My own reading of `core$proxy` in
the section above -- "two `aconst_null; pop` pairs at 120 and 125 the reference
writes and we do not" -- came from a `grep -v`-filtered diff that hid our
matching pairs and **is wrong**; the census is the arbiter.

### `repl$source_fn`'s missing pair is `exponential_float`'s seam from the other side

`repl.clj:160` is `(dotimes [_ (dec (:line (meta v)))] (.readLine rdr))` followed
by `(let [text (StringBuilder.) …] …)`, so the `dotimes` sits in statement
position and its `nil` is discarded -- `232: aconst_null; 233: pop` in the
reference, right after the loop's dead `nop; nop; athrow; athrow` tail. We
render the following `let` **inside the loop's non-recur arm**:

```clojure
(let [n__2__auto__ (long (dec (:line (meta v))))]
  (loop [_ 0] (if (< _ n__2__auto__) (do (.readLine rdr) (recur (unchecked-inc _)))
                                     (let [text (StringBuilder.) …] …))))
```

so the loop never has a discarded value and the pair is never written. It is the
same peel `pprint$exponential_float` wants.

### And the `nilAtJoin` evidence does not reach it -- the pair is not in the tree

`loopValue` was given a retry on `nilAtJoin(stats.get(i + 1))`, which is the
settled anchor for a discarded `nil` at a join. It fires at **zero sites**, and
an instrumented print says why:

```
GATE cloiure/repl$source_fn next=IfStatement[232,356] nilAtJoin=false topoffs=[] nextoffs=[]
```

`topoffs` is `nilOffsets` over the **whole root statement** and it is **empty**.
The input class has `aconst_null; pop` at 232--233 and the decompiler's
statement tree has no record of it anywhere: `nilOffsets` reads
`BasicBlockStatement.getBlock()`, which is post-structuring, and here 232 became
the head of an `IfStatement[232,356]` whose block no longer carries the pair.
That is also why `discards(d)` reads false at the same site.

**So the `nilAtJoin`/`nilBetween`/`nilGuard`/`discards` family of tests cannot
see this class at all**, and a rule for it has to read the **instruction
sequence** through `expandData` -- the route `stackAt`, `copyStores` and
`letfnRuns` already use -- rather than the block instructions. The settled
finding that the discarded pair "merges into the first basic block of the
fall-to statement at exactly `fallTo.getStartEndRange().start`" holds for the
`if` case and does **not** transfer to the loop case.

### `core$destmap_STAR_` is the `and` resugar, not a `nil`-pop question

`core.clj:4591` writes

```clojure
_ (and new-or-code (not= (count (select-keys dm sel)) (count defaults))
       (throw (new IllegalArgumentException (str "keys " … " appear only in :or"))))
```

and `and`'s expansion yields the **temp** in its falsy arms, so the reference
emits `1341: pop; 1342: aload 28; 1344: aconst_null; 1345: astore 28` and
`1350: pop; 1351: aload 27; 1353: aconst_null; 1355: astore 27` -- a local's
last read with its clearing store. We emit the raw expansion with **literal
`nil`** in both arms:

```clojure
(let [and__1__auto__ new_or_code]
  (if and__1__auto__ (let [and__1__auto__ (not= …)] (if and__1__auto__ (throw …) nil)) nil))
```

so `1347: pop; 1348: aconst_null; 1349: pop` and `1353: pop; 1354: aconst_null;
1355: pop`. The two "extra" pairs are the two `nil` arms.

**The family is `CloiureSugar`'s `and` matcher and not `NILPOP`**, and the
discriminator is in the input and needs no new instrument: the falsy arm is
`aload N; aconst_null; astore N` -- a local's last read -- where our `nil` arm
writes a bare `aconst_null`. That is the probe; the class belongs with the
macro-matcher seam.

**So of the 43 unassigned `CODE OTHER` mass, the honest split is: 13
`core$destmap_STAR_` to the `and` matcher, 13 `repl$source_fn` to the loop peel,
9 `core$proxy` still genuinely unknown, and 8 `core_deftype__init` to the column
dimension.** `core$proxy` and `core$destmap_STAR_` have swapped places against
the reading in the section above.
