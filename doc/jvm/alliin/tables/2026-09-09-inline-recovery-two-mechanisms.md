# The two mechanisms at 57, established from the bytes: 57 -> 54 (2026-09-09)

Base `f018838f`, `class=2718 differing=57`. Both mechanisms are the same family
-- a core fn whose `:inline` expansion the emitter reproduces instead of the
call the source wrote -- and both were priced by hand-patching the emitted `.clj`
and re-running stage two, before a line of decompiler source was written.

## The instrument: one namespace, ten seconds

`cloiure.core.server` is a leaf namespace, so it AOT-compiles on its own against
the reference build:

```
java -XX:+UnlockExperimentalVMOptions -XX:hashCode=2 \
  -cp build/modules/alliin.cloiure:<tree> -Dcloiure.compile.path=<out> \
  -Dcloiure.compiler.direct-linking=true cloiure.lang.Compile cloiure.core.server
```

From the shipped sources it reproduces `server$remote_prepl` and `server__init`
**byte-identically**; from the emitted tree it reproduces the round's two
differing classes exactly. That is a ten-second bisect where `cljhalf.sh` is
three minutes, and it is what refuted the briefed mechanism in one run.

## Mechanism A as briefed -- the set literal -- is refuted

The brief read `core/server$remote_prepl`'s `const__12` against our `const__11`
as the source's `#{:ret :tap}` against our `#{:tap :ret}` swapping two keyword
registrations. It is not:

- a swap cannot change a *count*, and 12 against 11 is a count;
- `SetExpr.parse` walks `RT.seq(form)`, the set's own hash order, so both
  spellings register their keywords in the same order. Rewriting the emitted
  `#{:tap :ret}` to `#{:ret :tap}` and recompiling reads
  `__init=DIFF remote_prepl=DIFF` -- **inert**.

**A set literal's element order is not recorded anywhere in the class file**,
and it is not recoverable. Unwrapping the emitted `((^{:once true} fn* [] (try
…)))` back to a bare `(try …)` is inert on the same measurement.

## What the extra constant is: an inline call registers its var

Bisected to one token: `(char-array 1024)` in the source against our
`(cloiure.lang.Numbers/char_array 1024)`. Restoring it closes `remote_prepl`.

The cause is in `Compiler.isInline`, which resolves the head symbol with
`lookupVar((Symbol) op, false)` before it can read `:inline` off the var's
metadata -- and `lookupVar` ends with `registerVar(var)`, which calls
`registerConstant`. **So an inlined call registers a constant the expansion
never emits**, and every constant after it shifts by one. The Long `1024` is
`const__12` in the reference and `const__11` in ours, with the instructions
byte-identical.

That is a real class-file trace of an inline call, but only as a *gap* in the
used-`const__N` ids -- `remote_prepl` uses 0, 7, 8 and 12 of 13 -- so it is
evidence that a var was registered somewhere, never evidence of which call.
The rule is keyed on the runtime method instead.

## `server__init` is the column tax, not the set

With `char-array` restored, `server__init` still differs, and the whole delta is
inside the `:arglists` metadata: the reference writes
`sipush 313 … bipush 73` for the `#(read %1 false %2)` form's reader `:line` and
`:column`, we write `sipush 301 … sipush 613`, plus one `IObj.withMeta`. Our
`defn` is one line, so the column is the offset into that line. **`server__init`
is the `preferred-line-length` write-off**, the same cause as `gvec__init`, and
it closes only from a form splice that restores the source's line breaks.

## Mechanism B -- `aget`/`aset` -- established from the bytes

`aget`'s inline is `` `(. cloiure.lang.RT (aget ~a (int ~i))) ``, so the source's
`(aget st 0)` carries a nested `(int 0)` that our `(cloiure.lang.RT/aget
^objects st 0)` does not. A two-function probe compiled with the reference
build:

```
probe$f1  (aget st 0)                            line 6: 40   line 6: 43
probe$f2  (cloiure.lang.RT/aget ^objects st 0)                line 11: 43
```

`javap -p -c` of the two `invokeStatic` bodies is **identical** -- the extra row
is the nested `intCast`'s own `visitLineNumber`, at a pc where no instruction is
emitted. That is the row `core$Throwable__GT_map$base__1` and
`core$expand_method_impl_cache$fn__2` lose outright.

## The population, with both joins

Counted over the round's emitted tree (`dec0`, made in this worktree from this
build), then joined against the base differing list.

| head | emitted sites | files | in a differing class | in a byte-identical class |
| --- | ---: | ---: | ---: | ---: |
| `cloiure.lang.RT/aget` | 25 | 4 | 1 | 24 |
| `cloiure.lang.RT/aset` | 19 | 3 | 2 | 17 |
| `cloiure.lang.Numbers/<t>_array` outside `core.clj` | 9 | 2 | 1 | 8 |
| `cloiure.lang.Numbers/<t>_array` inside `core.clj` | 16 | 1 | 0 | 16 |
| `cloiure.lang.RT/object_array` | 4 | 2 | 0 | 4 |

**Would the rule move a site in a byte-identical class?** Yes -- 49 of the 53 it
fires on are in classes that already match, which is why every variant was
hand-patched and measured before anything was built:

```
base       class=2718 differing=57
+aget/aset class=2718 differing=55   gained 2, lost 0
+*-array   class=2718 differing=56   gained 1, lost 0
```

`object_array` is on `RT`, not `Numbers`, and its 4 sites were **not** measured;
the rule does not touch them.

## The index cast, and the eight classes it cost when it was missed

The first build resugared the head and left the index alone, and read
`differing=62`: **3 gained, 8 lost**, the eight being `cloiure/core$reify__1`
through `__8`, the `mk-am` `ArrayManager` reifies of `gvec.clj`. There the
source writes `(aget arr# i#)` with `i#` an `Object`, so the inline's `(int i#)`
survives into the emitted text; resugaring the head alone gives `(aget arr#
(int i#))`, which re-inlines to `(int (int i#))` -- one `RT.intCast` call too
many.

**The cast is not on the exprent.** A gated print at the site reads

```
AGX aget cls=VarExprent txt=(int i__1__auto__)
```

-- `args.get(1)` is a plain `VarExprent` whose `env` text already carries the
cast, so an exprent-shaped `indexArg` matched nothing and the rule measured as
if it were not there. The strip is on the rendered text, with the existing
`balanced()` scanner deciding that the `(int ` opens the whole of it.

## What landed, and the residue

`CloiureConstants.inlined` maps any `Numbers` method ending `_array` at arity 1
or 2 to `<t>-array`; `CloiureBody.runtime` handles `RT.aget`/`RT.aset` directly,
because the generic path drops the `^objects` hint the overload needs and keeps
the index cast the inline will re-add.

Eleven `core.clj` sites are still emitted raw, refused by `sugared()`: the two
inside `defn aget`/`defn aset` themselves, eight in the `def-aset` expansions
and one in `to-array-2d`. **Measured neutral** -- the `aget`/`aset` hand patch
rewrote all eleven and gained and lost nothing, and every one of their classes
is byte-identical with the raw head. Why `sugared()` refuses them is unresolved;
`this.defined` cannot be it for nine of the eleven.
