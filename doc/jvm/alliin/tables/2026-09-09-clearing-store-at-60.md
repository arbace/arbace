# The binding-scope clearing store re-derived at 60, and the extent tier beside it (2026-09-09)

Base `de16ac63`, `class=2718 differing=60`. Two censuses over the same 2734 AOT
classes, both run against a decompile made in this worktree:

```
cdelta.py   4 classes, extra 2, missing 4, net -2
lvtcensus   13 classes, 147 entries, 0 byte-identical
```

`cdelta.py` was `5 classes, extra 2, missing 5, net -3` at 77 and
`60 classes, extra 114, missing 67` when the family was first partitioned;
`repl$source_fn` left it on the `dotimes`/`for` rounds. The extent census was
14 classes and 161 entries at 61 and lost `core$generate_proxy` to `shrunk`.

## The clearing store is two decisions and the arm continuation is two

```
 2 classes    +0 net (extra 1, missing 1)  OTHER
         +1 cloiure.core.Vec
         -1 cloiure.pprint$exponential_float
 1 classes    +1 net (extra 1, missing 0)  RECURDUP
         +1 cloiure.pprint$pprint_ns_reference$fn__1
 1 classes    -3 net (extra 0, missing 3)  RECURSHARE
         -3 cloiure.repl$find_doc
```

`RECURDUP` and `RECURSHARE` are the arm continuation seen from both sides and
are **priced and refused** in `doc/DEAD-ENDS.md` at 1 gained against 3 lost:
`ifCore` renders a continuation into each arm by design, so a `:when` modifier
and a `when` in the body arrive at `CloiureSugar` as the same tree. Nothing here
re-attempts them.

So the reachable clearing-store population is **two**: `core/Vec`'s extra store
and `pprint$exponential_float`'s missing one.

## The 13 classes with an extent disagreement, per class

| entries | class | code | full | cdelta | mechanism |
| ---: | --- | ---: | ---: | --- | --- |
| 57 | `core/Vec` | 250 | 552 | `OTHER +1` | a clearing store, an evaluation order (`am` against `cnt`) **and** method order |
| 35 | `pprint$exponential_float` | 40 | 137 | `OTHER -1` | the loop's exit continuation rendered inside the exiting arm |
| 22 | `main$repl` | 75 | 120 | -- | 2 line rows, 8 pool, **50 LVT length rows**, and the dead `nop; nop; athrow` tail |
| 10 | `pprint$pprint_ns_reference$fn__1` | 253 | 408 | `RECURDUP +1` | arm continuation -- refused |
| 8 | `repl$find_doc` | 419 | 510 | `RECURSHARE -3` | `doseq`'s `:when` -- refused |
| 4 | `pprint$pprint_ns_reference$fn__1$fn__3` | **0** | 46 | -- | 26 pool, 8 LVT lengths |
| 2 | `pprint$write` | **0** | 70 | -- | 38 pool, 8 lines, 4 LVT |
| 2 | `pprint$pprint_condp$fn__1` | **0** | 42 | -- | 22 pool, 4 LVT |
| 2 | `pprint$fixed_float` | **0** | 50 | -- | 38 pool, 4 LVT: the same loop tail as `exponential_float`, 5 bytes |
| 2 | `core$generate_interface` | **0** | 46 | -- | 22 pool, 4 lines, 4 LVT: the `dotimes` `let` extent, 11 bytes |
| 1 | `main$main_opt` | **0** | 44 | -- | `doto` in argument position -- **closed, `60 -> 59`** |
| 1 | `core$generate_class` | 2930 | 5692 | -- | write-off |
| 1 | `core$drop_while$fn__1$fn__1` | **0** | 32 | -- | 18 pool, 2 lines, 2 LVT |

**Seven of the thirteen have identical instructions** and differ mostly in the
**constant pool**. That is not a second family: Clojure interns a `let`'s local
names when that `let`'s body ends, so the LVT length and the pool order are the
same fact, and this is `core$generate_proxy`'s mechanism with a `let` extent that
`shrunk` does not reach. The three read per class:

```
fixed_float          23 fixed_repr    ref 814/659   ours 814/664
generate_interface   20 n__2__auto__1 ref 555/47    ours 555/58
main_opt             10 G__1          ref 363/21    ours 363/35
```

## `pprint$exponential_float`: the bytes, and the hand patch that prices it

`cl_format.clj:716` writes the loop as a **statement** of the enclosing `let`
and `navigator` as that `let`'s value:

```clojure
(let [[arg navigator] (next-arg navigator) arg (convert-ratio arg)]
  (loop [[mantissa exp] (float-parts ...)]
    (let [...] (if (not incr-exp) (if w ... ...) (recur [rounded-mantissa (inc exp)]))))
  navigator)
```

The reference leaves the loop with an empty stack and reads `navigator` after it,
clearing slot 5; we read it inside the exiting arm and never clear:

```
R 1654: pop           1655: goto 1680  ...  1677: goto 101
  1680: aload 5       1682: aconst_null  1683: astore 5  1685: areturn
O 1654: pop           1655: aload 5      1657: goto 1682 ...  1679: goto 101
  1682: areturn
```

We emit `(if (not incr_exp) (do (if w …) navigator) (recur …))`.

**Hand-patched to `(do (loop …) navigator)`** -- the source's own shape -- the
class goes from **40 `javap -c` delta lines to 0** and from **35 LVT length
disagreements to 0**, and `cdelta.py`'s `OTHER` loses its `-1`. What is left is
**three `LineNumberTable` rows**: `line 748: 751`, `748: 769`, `748: 783` against
our 749, the `(cond (= k 0) …)` inside the `round-str` call at `cl_format.clj:747`
(the reference itself mixes 748 and 749 across the five pcs). `cljhalf.sh` reads
**`differing=60` either way**, so the whole clearing-store half of this class is
worth **0** on the metric and the class needs a second, line-tier decision.

## What landed: `CloiureSugar.sunkTail`, `60 -> 59`

`main.clj:511` writes `(apply (ns-resolve (doto (symbol main-ns) require) '-main) args)`.
`doto` expands to `(let [G__1 (symbol main-ns)] (require G__1) G__1)` **in
argument position**, and we wrapped the whole call in the `let`:

```clojure
(let [G__1 (symbol main-ns)] (do (require G__1) (apply (ns-resolve G__1 '-main) args)))
```

`shrunk` already computes the evidence and refuses: its 2026-09-09 census has a
column **"refused: the tail reads the binding -- 1"**, and that one site is this
class. `sunkTail` is `shrunk`'s complement for exactly that column -- when the
tail opens at or after `rows().get(name)[1]` **and** reads the name exactly once,
the `let` is put back into that argument slot with `(do head name)` as its body,
which is `wrapped`'s shape for `for` in argument position.

| | count |
| --- | ---: |
| emitted files that move | **1**, `cloiure/main.clj` |
| classes that move | **1**, already differing |
| byte-identical classes that move | **0** |
| `cljhalf.sh` | `class=2718 differing=60 -> 59`, 1 gained, 0 lost |
