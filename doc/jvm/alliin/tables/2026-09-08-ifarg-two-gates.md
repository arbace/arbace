# `argHoist`'s two gates, measured, and the four `ifarg` methods characterised (2026-09-08)

Re-derived at master `6db46352`: one decompile of `build/modules/alliin.cloiure`
made in this worktree from that build, `cljhalf.sh` over it reads
**`class=2718 differing=153 caused=0`**. The banner read 154.

## `ifarg.py` counts the keyword-lookup inline cache, and that is 48% of its census

`test/classify/ifarg.py` calls a conditional branch whose target is reached with
a non-empty operand stack an `if` in argument position. Clojure's keyword-lookup
inline cache has exactly that shape and is not an `if`:

```
   313: dup
   314: aload 13
   316: dup_x2
   317: invokeinterface ILookupThunk.get
   322: dup_x2
   323: if_acmpeq 330          <- target 330, stack non-empty from the dup_x2
   326: pop
   327: goto 352
   330: swap; pop; dup; getstatic __site__0__; ILookupSite.fault; …
```

Counting `ILookupSite.fault` over the 452 classes that carry a site,
**605 of the 1254 reference sites are that cache**, in 219 of the 452 classes,
led by `pprint$justify_clauses` 18, `pprint$check_flags` 15 and
`pprint$write_initial_lines$fn__1` 12. The real argument-position population in
the reference is **649**. Any per-method `ref=`/`round=` line has to be read
against the class's own thunk count before it means anything.

## The four methods, one cause each

| sites | class | what it actually is |
| --- | --- | --- |
| ref 1 round 0 | `cloiure/core/server$remote_prepl$fn__1` | the one remaining placeholder. The emitted body is a `throw`, so there is no `if` to count. Not this family. |
| ref 6 round 3 | `cloiure/pprint$compile_directive` | **a `let` hoisted out of a vector literal, and a name capture with it -- a wrong emission.** Below. |
| ref 4 round 1 | `cloiure/reflect/AsmReflector$fn__6` | the same hoist without the capture. Below. |
| ref 27 round 28 | `cloiure/pprint$exponential_float` | the other direction, already priced at mass 86 -> 2 and closing no class. |

Neither of the two middle rows is `argHoist`'s family. Both are `sunk`'s -- a
`let` in argument position -- which is the shape `doc/OPEN-THREADS.md` records
under "A leading exprent of an if-region rendered as a value belongs above the
enclosing form" and which `pprint$exponential_float` is the binding form of.

### `pprint$compile_directive` is a wrong emission and every measure in the project calls it clean

`cl_format.clj:1708` ends with a two-element vector whose second element is a
`let`:

```clojure
[(struct compiled-directive ((:generator-fn def) params offset) def params offset)
 (let [remainder (subs rest 1)
       offset (inc offset)
       trim? (and (= \newline (:directive def)) (not (:colon params)))
       trim-count (if trim? (prefix-count remainder [\space \tab]) 0)
       remainder (subs remainder trim-count)
       offset (+ offset trim-count)]
   [remainder offset])]
```

We hoist the whole `let` above the vector and write the `struct` call **inside**
it, so `((:generator-fn def) params offset)` now reads the innermost `offset`.
The class file says so without any argument: the reference loads slot 10 at the
`IFn.invoke` and we load slot 20, which is `(+ offset trim-count)`.

```
$ java -cp build/modules/alliin.cloiure  cloiure.main probe.clj   ->  offset-in-struct 5 rest [a 9]
$ java -cp <emitted build>               cloiure.main probe.clj   ->  offset-in-struct 9 rest [a 9]
```

with `probe.clj` calling `(ns-resolve 'cloiure.pprint 'compile-directive)` on
`"\n   a"` at offset 5. **5 against 9.** `cljsubst.sh` 45 of 45, `behave.sh`
`differ=0 ph=0 meta=0 val=0`, the placeholder census and all four sweeps read
clean on it, because `:offset` on a compiled directive is only consumed by
`format-error`.

The mechanism is a **name capture**, and it is separable from the hoist: the
emitter names both slots `offset` from their `LocalVariableTable` rows, so
moving a form that reads the outer slot inside a `let` that rebinds the name
silently rebinds the read. A guard -- refuse the hoist, or rename, when the form
being moved inside reads a slot whose name the `let` rebinds -- is a real rule
and is not `argHoist`'s. **It is not armed in `behave.sh` deliberately**: adding
a probe that fails would turn every other agent's gate red for a defect none of
them owns.

### `cloiure/reflect/AsmReflector$fn__6` is the same hoist, order only

`java.clj:245`'s `visitMethod` proxy body writes

```clojure
(swap! result update :members (fnil conj #{})
  (let [{:keys [parameter-types return-type]} (parse-method-descriptor desc)
        flags (parse-flags access :method)]
    (if constructor? (Constructor. …) (Method. …))))
```

and we hoist the `let` above the `swap!`. The three lost sites are the map
destructuring's own `seq?`/`next`/`seq` chain at 112, 139 and 146; the one that
survives is `if constructor?` at 238, which stays inside the argument. No name
is rebound here and `swap!`'s earlier arguments are two var derefs, a keyword
and `(fnil conj #{})`, so this one is evaluation order only.

## The two gates on `argHoist`, and both are unreachable

`argHoist` was instrumented to record, at every site that reaches its depth gate,
what each of the two tight gates would have admitted, over one whole-module
decompile. Deduped by class, method and the `if`'s start offset:

**157 sites in the whole clj half reach the depth gate** -- `thenFalls !=
elseFalls`, the falling arm's text equal to the continuation, a fall-to with a
range, and `stackBefore(join) > 1`.

| population | sites | classes | already byte-identical | differing |
| --- | --- | --- | --- | --- |
| fires today (`bareThrow` and `count(cut, value) == 1`) | 1 | 1 | 1 | 0 |
| **drop `bareThrow` alone** | **0** | 0 | 0 | 0 |
| **drop `count(cut, value) == 1` alone** | **1** | 1 | 1 | 0 |
| drop both | 155 | 80 | 54 | 26 |

Dropping `bareThrow` admits **nothing**: every site whose kept arm is not a bare
throw also fails to find a value. Dropping `count == 1` admits **one** site, and
that site's window holds no `SPANS` entry at all (`wide = -1`), so it would
splice nothing.

The 155 behind both gates are killed by the **window**, not by either gate.
`argValue` looks for a rendered sub-form whose bytecode span lies between the
condition's last byte and the exiting arm's first, and

- **145 of the 155 have no `SPANS` entry in that window at all**, and
- the other **10 have one whose text occurs 0 times in the continuation** --
  `count(cut, widest) == 0`, so `count == 1` is not what refuses them.

Those 10 sit in 9 classes and **5 of the 9 already match byte for byte**:
`core$destmap_STAR_$fn__4$fn__1`, `core$destmap_STAR_$xf__1$fn__2`,
`core$some__GT_`, `core$some__GT__GT_` and `zip$xml_zip$fn__1`. Their kept arms
are `(str …)` 17, `(let …)` 10, `or__1__auto__` 9, `(apply …)` 9, `1` 8 and
`0` 8 -- an enclosing binding, a hoisted argument and a map key all look
identical from here, which is the same finding the sink gate produced at 21
already-identical classes.

**So both gates are a measured write-off.** Relaxing either buys 0 or 1 site
with nothing to splice at, and relaxing both puts 54 byte-identical classes at
risk of a reordering for a population whose candidate text is not in the
continuation. The seam's remaining value is in `sunk`, not in `argHoist`: the
two characterised methods above are `let`s in argument position, and the
`compile_directive` name capture is worth more than either gate.
