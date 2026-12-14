# The four classes handed to the argument-hoist owner, one cause each (2026-09-08)

Re-derived at master `0d534c8d`: one decompile made in this worktree from that
build, `cljhalf.sh` over it reads **`class=2718 differing=148 caused=0`**. The
last green gate read 153 and the brief said 154; 148 is the merged state.

`cloiure/main$report_error` is **not in the differing list** -- it already
matches byte for byte -- so the population is four classes, not five.

| class | cause | whose |
| --- | --- | --- |
| `cloiure/core$defn__1` | a binding whose scope ends where the next binding's initialiser ends, merged in front of it instead of inside it | **closed here** |
| `cloiure/pprint$write` | `sunk` sinks `with-pretty-writer`'s `let` into `push-thread-bindings`' argument where the reference has it above the call | `sunk` |
| `cloiure/core$subseq` | `sunk` sinks the `when-let`'s `[e :as s]` past `take-while`'s earlier sibling argument | `sunk` |
| `cloiure/core$rsubseq` | the same, mirrored | `sunk` |

## `core$defn__1` -- closed

`doc/RULES.md`, "A binding whose scope ends where the next binding's initialiser
ends belongs inside it". `148 -> 147`, gained, none lost, radius one file and
three lines. It is **not** a `peeled` refusal in the sense of a predicate saying
no: `peeled` walks `out` only while `out` starts with `(do `, and here `out` is
a `let` chain, so it returns null on its first line -- and the shape wanted is a
move *into* the next initialiser rather than a tail peeled off.

## `pprint$write` -- `sunk`, and the operand stack is the discriminator

`pprint_base.clj:227`'s `(with-pretty-writer base-writer (write-out object))`
expands to `(let [base-writer# base-writer new-writer# (not (pretty-writer?
base-writer#))] (binding [*out* (if new-writer# …)] …))`. We emit the `let`
**inside** the `hash-map` argument of `push-thread-bindings`.

The reference's own bytecode says which was written, and it takes no new
instrument:

```
ref   321: aload 5; 323: astore 6; 325: aload 6; 327: pretty_writer_QMARK_;
      330: not; 333: astore 7;      335: iconst_2; 336: anewarray Object
ours  321: iconst_2; 322: anewarray Object; …; 333: aload 5; 335: astore 6; …
```

The reference creates the array **after** the two stores, so the operand stack
is empty when the `let` runs; ours has the array and its index on the stack.
That is `stackBefore` at the `let`'s first store offset -- 0 in the reference,
3 in ours -- the same number `argHoist`'s
`stackBefore(fallTo.getStartEndRange().start) > 1` reads for an `if`. 44 javap
lines differ and they are all this one hunk.

## `core$subseq` and `core$rsubseq` -- `sunk`, past an earlier sibling argument

`core.clj:5266` writes

```clojure
(when-let [[e :as s] (. sc seqFrom start-key true)]
  (take-while (mk-bound-fn sc end-test end-key)
              (if ((mk-bound-fn sc start-test start-key) e) s (next s))))
```

and we emit the `when-let`'s destructuring `let` inside `take-while`'s **second**
argument:

```clojure
(let [temp__2__auto__ (.seqFrom sc start-key true)]
  (if temp__2__auto__
    (take-while (mk-bound-fn sc end-test end-key)
                (let [[e :as s] temp__2__auto__] (if (…) s (next s))))
    nil))
```

so the destructuring runs *after* `(mk-bound-fn sc end-test end-key)` where the
reference runs it before, and the `when-let` does not resugar because its arm is
no longer the whole body.

**The guard that should have refused it is already in `sunk` and is bypassed.**
The init here is the bare symbol `temp__2__auto__`, which `aliasInit` names, and
the value is a destructuring chain, which `destructured` names -- but both sit
inside the `earlier >= mine && (…)` arm of the refusal, so when an earlier
exprent exists (`earlier < mine`) the sink proceeds without consulting either.
`take-while`'s first argument is exactly such an earlier exprent.

**Reported across rather than edited**: another agent is building a capture test
inside `CloiureBody.sunk` for `pprint$compile_directive`, and all three of these
land in the same predicate.
