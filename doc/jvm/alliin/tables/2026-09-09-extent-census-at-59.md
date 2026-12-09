# The `LocalVariableTable` extent census re-derived at 59, and a cause per class (2026-09-09)

Base `227a051c`, `class=2718 differing=59`, decompile and AOT both made in this
worktree. `javap -p -v` over the 59 differing classes of both builds, keyed on
`(start, slot, name)` and compared on **length**:

```
lvtcensus   12 classes, 94 entries
```

It was 13 classes and 147 entries at 60 and 14 and 161 at 61; `main$main_opt`
left it to `sunkTail`. **A byte-identical class cannot carry an extent
disagreement by construction** -- the file is equal -- so the "0 byte-identical"
line of the earlier censuses is a tautology and is dropped here. What it costs
is on the other side: an extent rule that fires in a byte-identical class can
only break it, which is why every candidate below is scored against the classes
that already match.

## The 12, with the delta each carries and what it is

`code` is `javap -p -c -constants` with `#N` and `const__N` normalised away, so
`code=0` means the instructions are identical and the whole difference is pool
order and `LocalVariableTable` lengths -- which is one fact, not two: Clojure
interns a `let`'s local names when that `let`'s body ends.

| entries | class | code | full | mechanism | verdict |
| ---: | --- | ---: | ---: | --- | --- |
| 35 | `pprint$exponential_float` | 40 | 137 | the loop's exit continuation rendered inside the exiting arm | refused, `doc/DEAD-ENDS.md`: five builds and six probe decompiles found no hook |
| 22 | `main$repl` | 75 | 145 | 22 `default__N` rows one byte long each, plus the dead `nop; nop; athrow` tail | not extent-only |
| 10 | `pprint$pprint_ns_reference$fn__1` | 253 | 416 | `RECURDUP` arm continuation **and** two `formatter-out` sites | refused at 1 gained against 3 lost |
| 8 | `repl$find_doc` | 419 | 510 | `doseq`'s `:when`, `RECURSHARE` | refused |
| 5 | `core/Vec` | 250 | 560 | a clearing store **and** an evaluation order (`am` against `cnt`) **and** method order | a rule reaches at most one of the three |
| 4 | `pprint$pprint_ns_reference$fn__1$fn__3` | **0** | 54 | three `formatter-out` sites: one already right, one closed below, one in operator position | **54 -> 34 javap lines** |
| 2 | `core$generate_interface` | **0** | 54 | the `dotimes` `let` swallows `(. mv visitEnd)`, 11 bytes | hand patch **does not close it** -- see below |
| 2 | `pprint$fixed_float` | **0** | 58 | the `let`-merge, three rounds and three correct refinements | handed to the line tail |
| 2 | `pprint$pprint_condp$fn__1` | **0** | 50 | `formatter-out` in `apply`'s argument position, 8 bytes | **closed, `59 -> 58`** |
| 2 | `pprint$write` | **0** | 78 | `with-pretty-writer`'s `let` should wrap the whole `binding` `do`, 23 bytes | hand patch loses 20 classes -- see below |
| 1 | `core$drop_while$fn__1$fn__1` | **0** | 40 | the `let` is sunk into the `if`'s test where the source wraps the whole `if`, 46 bytes | hand patch **closes it**; the sinking rule is not `sunk` |
| 1 | `core$generate_class` | 2930 | 5692 | write-off | -- |

**Seven of the twelve have `code=0`**, and five of those seven are reachable
questions rather than refusals. That is the reading the round acted on.

## What landed: `CloiureBody.sunkArgument`, `59 -> 58`

`dispatch.clj:352` writes `(apply (formatter-out "~w ~@_~w ~@_~w ~_") alis)`.
`formatter-out` expands to `(let [format-in# ... cf# ...] (fn [& args#] ...))`,
so the `let` sits **in `apply`'s first argument**, and we wrapped the whole call
in it:

```clojure
(let [format_in__2__auto__ "~w ~@_~w ~@_~w ~_" cf__2__auto__ (if ...)] (apply (fn [& args] ...) alis))
```

The reference's `LocalVariableTable` says otherwise -- `format_in` 36/**46** and
`cf` 72/**10**, both ending at **82**, which is the `invokespecial` that finishes
building the `fn`, where ours run to 90, past the `apply` invoke at 86. The
instructions are identical either way, because a direct-linked `apply` is
`cloiure/core$apply.invokeStatic` with no operator load, so the only difference
is the interning order the scope end decides: the reference interns
`format_in__2__auto__1` and `cf__2__auto__1` **before** `cloiure/core$apply` and
we intern them after.

`CloiureBody.sunkOperator` is the existing rule for exactly this family and it
reaches only **operator** position: it tests `out.startsWith("((fn ")` or
`"((let ["`, and `operatorEnds` is filled only from the `IFn.invoke` branch, so a
`fn` that is an *argument* has no recorded end at all. `sunkArgument` is its
complement -- `call()` records `builtAt` for a first argument whose text starts
with `(fn ` in a separate `argumentEnds` map, and `sunkArgument` accepts
`(<symbol> <fn-form> args...)` when every bound name `closesAt` one of that
argument's recorded ends. `operatorEnds` has exactly one consumer, so keeping the
new map separate leaves `sunkOperator` unchanged bit for bit.

It also had to be wired into **two** callers. The first, beside `sunkOperator` in
the binding loop, reaches `dispatch.clj:209`'s
`(apply (formatter-out "~w ~:i~@{~w~^ ~:_~}") arg)` and nothing else; the site
that actually closes a class is built by `CloiureBody.opened`, which `peeled`
reaches at `oneExprentAt:2251` **before** the binding loop's rule chain runs.
A stack trace at the string that builds the `let` named it in one run; four
anchors had been guessed from the trace of `sunkOperator` before that, and every
one was wrong.

### Scoring, both joins

Module-wide, `--thread-count=1`, output `diff -rq`-identical to the
uninstrumented run apart from the one file the rule moves:

| | count |
| --- | ---: |
| walk positions the pass reaches | 58508 |
| positions with an `argumentEnds` entry for the first argument | 106 |
| accepted | **10** (2 distinct sites, each rendered five times) |
| refused: no name closes at any recorded end | 96 |
| **emitted files that move** | **1**, `cloiure/pprint/dispatch.clj` |
| **classes that move** | 2, both already differing |
| **byte-identical classes that move** | **0** |

`cljhalf.sh`: `class=2718 differing=59 -> 58`, **1 gained, 0 lost**.
`cloiure/pprint$pprint_condp$fn__1` closes -- 50 `javap -p -v` lines to 0 --
and `pprint$pprint_ns_reference$fn__1$fn__3` goes 54 to **34**.

### The population was screened before the rule was written

25 `formatter-out` expansions are emitted, all in `dispatch.clj`, and **13
classes** carry a `format_in__2__auto__` local of which **5 differ**. Comparing
the reference against ours per class, the canonical scope is `46`/`10` and the
byte-identical eight agree with us at every site: `sunkOperator` already places
the `let` in operator position wherever it fires. Only **five sites** disagree,
two of them `apply` and three of them operator position that `sunkOperator`
succeeds on and something downstream rebuilds. A hand patch of all five priced
the family at **1 gained, 0 lost** before a line of the rule was written, which
is what said the three operator-position sites are not worth chasing:
`pprint_ns_reference$fn__1` has 253 lines of instruction delta from the
`RECURDUP` family and cannot close, and `$fn__3` needs its third site as well.

## Two hand patches that price a class at less than zero

**`core$generate_interface`.** `genclass.clj:694`'s `(dotimes [i (count pmetas)]
...)` is followed by `(. mv visitEnd)`, and we emit
`(let [n__2__auto__ (long (count pmetas))] (do (loop [i 0] ...) (.visitEnd mv)))`
-- the `let` swallowing the statement after it, 11 bytes. That is `shrunk`'s
shape and `shrunk` does not fire on it. Lifting the tail out **by hand** does not
close the class and costs three: `core$gen_interface`,
`core$generate_interface$fn__1` and `$fn__2` newly differ, because the lift
changes what the `dotimes` resugar sees and with it the generated class names.
The correct target is the `dotimes` resugar recovering the form, not a bare lift.

**`pprint$write`.** `with-pretty-writer` should put its
`(let [base-writer# ... new-writer# ...])` around the whole `binding` -- the
`push-thread-bindings` **and** the `((^{:once true} fn* [] ...))` that follows it
-- and we put it inside `push-thread-bindings`'s argument, 23 bytes short. Hand
patched, `pprint$write` still does not close and **20 classes newly differ**,
`pprint/pprint_base__init` and nineteen `pprint` functions among them. The
`liftedPush`/`bindSunk` pair already exists for this shape and the patch is not
the shape they want.

## The one left that a hand patch does close

`core$drop_while$fn__1$fn__1`. `core.clj:2972` writes

```clojure
([result input] (let [drop? @dv] (if (and drop? (pred input)) result (do (vreset! dv nil) (rf result input)))))
```

and we emit the `let` **inside the `if`'s test**:
`(if (let [drop? (deref dv)] (and drop? (pred input))) result (do ...))`. The
reference's `drop?` runs 8/**85**, ours 8/**39** -- the test alone. Hand patched
to the source's shape the class closes, **1 gained and 0 lost**.

The sinking rule is **not `CloiureBody.sunk`**: instrumented at its accept point
over the whole module it fires **74** times, and the names it sinks are
`remainder` 16, `offset` 16, `iter__1__auto__` 14, `and__1__auto__` 8 and a tail
of `temp__N__auto__` -- `drop?` is in none of them. Nor is the natural guard
available there: of the 74, **48 have no `SPANS` entry at all** for the text they
sink into, and of the 26 that do, **none** ends more than two bytes before the
binding's `LocalVariableTable` end. So a "the target must not end before the
scope does" guard on `sunk` is worth **0** and would not reach this class either.
Whatever puts the `let` in the test is a third site, and finding it is the next
print rather than the next rule.
