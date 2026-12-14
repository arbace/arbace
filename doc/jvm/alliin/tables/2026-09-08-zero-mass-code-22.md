# The 22 zero-mass `CODE` classes, a cause each (2026-09-08)

Branch `zero22-aed29a` off master `fbc7c8bf`. **Base re-derived: `class=2718
differing=124 caused=0`**; the `CODE` tier is 34 classes and `mass.py`
total-delta 1635, of which **22 carry none at all**. `mass.py` is blind to
instruction order, to a name and to a constant by construction, so this is `cmp`
and `javap -p -c -constants` per class.

The delta below is the unified-diff line count of `javap -p -c -constants` with
`#N` and `const__N` normalised away, so a class reading **0** differs in nothing
but pool indices.

## The partition

| cause | classes | what it is |
| --- | ---: | --- |
| `ZERO-NAME` | **8** | constant-pool renumbering only -- an **effect** |
| `META` line value | **2** | a `sipush <line>` inside a lifted quoted collection |
| the navigator clear | **2** | already named and priced |
| declaration order | **3** | the order our text mentions constants and captured fields |
| a block present on one side | **3** | |
| argument order at a closure constructor | **1** | |
| a statement moved | **1** | |
| a missing keyword-lookup thunk | **1** | |
| `__init` method split | **1** | |

**Twelve of the twenty-two are effects or already priced**, so the real
population is **10 in six causes, the largest holding three.**

## The eight that are pool renumbering only

`core$_SLASH_`, `core$condp$emit__1`, `core$emit_defrecord$imap__1$fn__3`,
`core$load_one`, `core/server$remote_prepl`, `pprint$convert_ratio`,
`pprint$pprint_condp$fn__1`, `pprint$translate_param`.

Raw javap deltas of 6, 52, 6, 6, 6, 6, 8 and 30; **stripped, every one is 0**.
They are downstream of a text-order change somewhere else and are not targets.
That is the same reading a previous partition reached at 128, where fourteen of
fifteen `ZERO-NAME` classes dissolved the same way.

## The two that are the line front seen from the `CODE` tier

| class | delta | the constants |
| --- | ---: | --- |
| `cloiure/gvec__init` | 128 | 34 pushed constants, no jump targets; `sipush 530` against `522` |
| `cloiure/core$fn__82` | 46 | 13 pushed constants, no jump targets; `sipush 7263` against `7248` |

Clojure's reader attaches `:line` and `:column` to a quoted collection and the
`__init` lifts it, so the *value* of the constant is a line our emission got
wrong. `cloiure/core$fn__82$fn__1` is in the reachable `LINESONLY` block at 12
rows and wants 7249 where we give 7248, which is the same fact one class down.
These dissolve with the line front and are not independent.

## The two already priced

`cloiure/main$repl` (delta 65, 14 jump targets and nothing else) and
`cloiure/pprint$exponential_float` (delta 34, 8 jump targets) are the navigator
clear at the loop exit -- three routes eliminated (`hold`, `nilAtJoin`, the
`loopValue` peel at 0 gained 1 lost), and the peel it wants is from the loop
**body's** statement list, which `loopValue` does not own.

## The ten that are left

| class | delta | cause |
| --- | ---: | --- |
| `pprint/cl_format__init` | 13290 | the `__initN` **method split** moved -- a `return` where the reference has `bipush 10; anewarray Object; …`, the constant-index boundary |
| `core$emit_defrecord$ilookup__1` | 854 | **declaration order**: a `tagname` field and two `const__` fields declared in the other order |
| `reflect/AsmReflector$fn__6` | 218 | **declaration order**: three `Keyword const__` fields |
| `core$with_open` | 20 | **declaration order**: `AFn const__` before `Object const__`, and `<clinit>` initialises them in that order |
| `core$emit_defrecord` | 4 | **argument order at a closure constructor**: `aload 10; aload_0` against `aload_0; aload 10` before `invokespecial ilookup__1.<init>` |
| `test/junit$message_el` | 16 | **a statement moved**: the reference opens with `invokestatic junit$indent; pop` and ours does not, the same call appearing later |
| `pprint$fn__7` | 82 | **a missing keyword-lookup thunk**: the reference has `getstatic __thunk__1__; … ILookupThunk.get` at a site we emit without one |
| `core/Vec` | 238 | **a block**: `checkcast "[Ljava/lang/Object;"; lconst_1; RT.intCast(J)I` present in the reference and absent from ours, with the offsets shifted after it |
| `tools/deps/interop$invoke_tool` | 632 | **a block**: a truthy test's `pop; aconst_null; pop` present in the reference, offsets shifted by one |
| `core$print_throwable$print_via__1` | 104 | **a block**: a whole truthy test -- `dup; ifnull; getstatic Boolean.FALSE; if_acmpeq; aload_2; aconst_null` -- present in the reference |

**Three of the ten are declaration order**, which is the `const__N` renumbering
seen from the side where it survives normalisation: the fields' *types* differ,
so stripping `const__N` does not hide it. They are the same cause as the eight
above and a fix for them would close eleven classes, not three -- but the cause
is "the order our emitted text mentions its constants", which is an effect of
whatever writes that text, not a rule of its own.

**Three are a block present on one side** and are the only ones that name a
missing construct: an `intCast` triple, a truthy discard, and a whole truthy
test. Those are `CODE` work in the ordinary sense.

**And the bound applies to every ordering candidate here**: a byte-identical
class is a loss the moment an ordering rule fires in it, and that wall has been
hit at 21, 54, 0/5, 0/7 and 0/2. Score against the classes that already match
before the gate.
