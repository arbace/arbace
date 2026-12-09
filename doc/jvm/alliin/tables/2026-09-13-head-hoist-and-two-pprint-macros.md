# The spliced head, the reader-macro lowering, and two pprint macro inverses: 44 -> 32 (2026-09-13)

Base `49cfc800`, re-derived in this worktree: `class=2718 differing=35`, 98.71%.
The banner said 38; 35 is what `test/cljhalf.sh` over this worktree's own module
decompile reports. Final: `class=2718 differing=32`, **98.82%**, 3 gained, 0
lost, radius **3 emitted files**.

## 1. The head hoist: a resugared `for` had no placement because the rewrite
dropped the span of the form it consumed

`CloiureSugar.forComp` rewrites `(let [iter__N__auto__ (fn iter [s] (lazy-seq
…))] (iter__N__auto__ COLL))` into `(for [x COLL] BODY)`. It returned a
`built('(' , …)` form, which is `made` and carries `src == null`, so
`rekey`'s rename branch (`f.src != null && f.end > f.start`) never ran and the
new text got **no key in `places` at all**. Three sites module-wide, all
`host == null`.

The instrument that named it was one print at `rekey`'s lookup:

```
RKDBG line=null made=true now=~@(for [i (range 0 (count over))] (list 'cloiure.core/nth 'overage i))
                             was=(let [iter__1__auto__ (fn iter__1 [s__1] (cloiure.lang.LazySeq. …
```

`line=null` is the whole finding: the **`let`** text is not in `places`. Dumping
every key mentioning `iter__1__auto__` says which one is:

```
RKDBG key line=303 k=(iter__1__auto__ (range 0 (count over)))
```

So the placement belongs to the **call**, not to the `let` the rewrite consumes.
Carrying `call.src/start/end` onto the built `for` gives `rekey` a key to rename
and the cut appears:

```
CUTDBG cut at=427 line=303 hard=1 reach=497 txt=~@(for [i (range 0 (count over))] (list …
```

Measured alone: `35 -> 35`, **0 gained, 0 lost**, radius **1 file** — a pure line
move in `pprint/cl_format.clj:1700` that no class records. **Metric-neutral and
not inert**; it is the enabler for §2.

## 2. Variant B of the nesting lowering, at last payable

`CloiureWriter.Fn.cuts` gives an outer cut the lowest line of the cuts nested
inside it, guarded by `bracketAt`. 2026-09-13 landed a collection-literal outer
(A, 26 decisions) and a `^tag `-prefixed outer (C, 9) and **refused** a
reader-macro outer (B, 6 decisions) at **1 gained, 4 lost**.

With the head hoist in front of it, B is **1 gained, 1 lost**: three of the four
losses were the `~@(for …)` head, which now has a cut of its own at 303 and fires
before the `(range 0 (count over))` cut inside the `for`'s binding vector.

The fourth loss is `core$for$emit_bind__1$do_cmod__1` and it is **a bad placement
that B exposes rather than a defect of B**. At `core.clj:4824` the source writes

```clojure
(= k :when) `(if ~v
               ~(do-cmod etc)
               (recur
                 (unchecked-inc ~gi)))
```

and our text carries `(= k :when)` at 4824 (hard) with the syntax quote's own raw
line 4825. Lowering walks its kids and finds `(recur (cloiure.core/unchecked-inc
~gi))` reading **4821** — the `cond`'s line, from a key that occurs twice in this
body (4826-4827 and 4832) — and lowers the syntax quote to 4821. A cut at 4821
sitting after a hard cut at 4824 can never fire, so the form stays on 4824 and
the base's correct 4825 is lost.

**The guard is that a lowering must leave a cut that can still fire**: a kid line
at or below the immediately preceding cut's line is refused. Taken **generally**
it is `35 -> 37`: **1 gained, 3 lost** (`pprint$format_integer` and
`core$generate_class$emit_unsupported__1` — the two classes A and C had just
closed — plus `core$_cache_protocol_fn`), radius **14 files**. Restricted to the
reader-macro position it is the six decisions B introduced and nothing else.

| step | differing | gained | lost | radius |
| --- | ---: | --- | --- | ---: |
| base `49cfc800` | 35 | | | |
| + `forComp` carries the call's span | 35 | 0 | 0 | 1 file |
| + B (reader-macro outer) | 35 | `build_positional_factory` | `for$emit_bind__1$do_cmod__1` | 3 files |
| + the fire-ability guard, general | 37 | `build_positional_factory` | 3 | 14 files |
| + the guard, reader-macro only | 33 | `build_positional_factory` | 0 | 3 files |

## 3. `binding-map` and `with-pretty-writer`, priced by the two questions and
then by hand

The 2026-09-13 table named three classes -- `pprint$pprint`, `pprint$write`,
`pprint$pprint_let$fn__1` -- as one unbuilt inverse. They are **two** inverses
and the third class is a different question (§5).

**Question 1, what does the class file record that distinguishes the macro from
its expansion.** `binding-map` expands to `(do (. cloiure.lang.Var
(pushThreadBindings AMAP)) (try BODY (finally (. cloiure.lang.Var
(popThreadBindings)))))` -- a **static** `Var.pushThreadBindings`, where
`cloiure.core/binding` expands to the *var* call `push-thread-bindings`. The two
are different instructions, so the shape is a discriminator.
`with-pretty-writer` bakes `base-writer#` and `new-writer#`, so the emitted text
carries `base_writer__N__auto__` and `new_writer__N__auto__` -- the `when-let`
`temp__N__auto__` evidence exactly.

**Question 2, does the resugared text lose gensym key uniqueness.** No: the
gensyms are not what disambiguates the keys. `binding-map` has **3 sites** and
`with-pretty-writer` **2**, all five in `pprint/pprint_base.clj`, in exactly two
functions, and the two amaps that repeat textually are in different bodies.

**Both joins.** Sites reached: 5. Classes reached: **2**, `pprint$write` (191)
and `pprint$pprint` (234). Classes byte-identical and at risk: **0** -- the whole
population is inside two classes that already differ. `Var/pushThreadBindings`
occurs in exactly one other emitted file, `core.clj:1933`, which is
`push-thread-bindings` itself and is outside `pprintNs()`.

**Hand-proved before a line was written.** Both expansions relaid by hand into
the macro calls at the reference's own line structure, one AOT: **35 -> 33, 2
gained, 0 lost.**

## 4. The built rule needed the macro's own line anchored on the code it generates

Built as matchers, the inverses gave **34: 2 gained (`build_positional_factory`,
`pprint$pprint`), 1 lost (`pprint$write$fn__1`)** -- `pprint$write` did not
close. `javap -l` on both sides is one fact repeated seven times: the reference
wants **227** at `pprint$write` pcs 347/412/415 and at all four rows of
`pprint$write$fn__1`, and we emit **226**.

One print at `rekey` says why:

```
RKDBG line=null folded=true was=(do (push-thread-bindings (let [base_writer__1__auto__ …
RKDBG kid base-writer                      line=226
RKDBG kid (cloiure.pprint/write-out object) line=227
```

`places` has no key for the consumed `do`, so `rekey` takes the `folded` branch,
which places the new text at the **earliest-positioned** kid carrying a line --
the bare symbol `base-writer`, whose 226 is the enclosing `if`'s line inherited.

`CloiureSugar.withLock` already has the answer: it sets `out.shut` to the
`.unlock` call, and `rekey` prefers `lineOf(f.shut, places)` over the kid scan.
The node that carries a macro's own line is **the code the macro generates after
the body**, so `with-pretty-writer`'s anchor is its `(.ppflush ^PrettyFlush
*out*)`. One line; `pprint$write` and `pprint$write$fn__1` both close.

## 5. What the round did not take

`pprint$pprint_let$fn__1` is **not** the macro-inverse family. `pprint-logical-block`
is already inverted and fires at **17 of its 18 sites**; the one refusal is
`dispatch.clj:314`, where the emitted text reads

```
(try (do (if (do (#'cloiure.pprint/start-block *out* "(" nil ")") (and (next alis) …))
```

-- the `start-block` statement has been **sunk into the `if`'s test** as
`(do S T)`, so `logicalBlock`'s `body.get(0)` is an `if` and not a `start-block`
and the matcher refuses. `(do S T)` in test position is the same instructions as
`S` then `T`, which is why the class is line-only. Unsinking it inside
`logicalBlock` is **1 site module-wide and 1 class**, not built here.

`logicalBlock` has the same missing-carry as `forComp` had: it returns a `built`
form with no `src`, so every one of its 17 firings loses the consumed `if`'s
placement. Nothing measured it; it is named here because §1 is the same defect.

## 6. The population after the round, 32 classes

```
core$array_map                     core$asm_type
core$condp$emit__1                 core$derive
core$fn__82                        core$fn__82$fn__1
core$generate_class                core$seq_to_map_for_destructuring
core$slurp                         core$with_open
core/Vec                           core/VecSeq
core/server__init                  core__init
core_deftype__init                 genclass__init
gvec__init                         java/io$escaped_utf8_urlstring__GT_str
main$ex_triage                     main$repl
main$repl$fn__2                    main$repl_opt$fn__1
pprint$capitalize_word_writer$fn__3  pprint$exponential_float
pprint$fixed_float                 pprint$pprint_let$fn__1
pprint$pprint_ns_reference$fn__1   pprint$pprint_ns_reference$fn__1$fn__3
pprint$translate_param             pprint/cl_format__init
reflect/AsmReflector$fn__6         repl$find_doc
```
