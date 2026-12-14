# b2j's census

Queue task 634, JV8's light part (doc/classes/CLASSFILE-CROP-SURVEY.md §8.2, §9, §15's JV8 row). It counts which bytecode
features the corpora b2j must lift actually contain. The census is `test/jvm/b2j_census.ae`, a script on the tools' host over
repr/jvm's `:full` and symbolic forms (doc/jvm/SPEC.md). Its output is `test/jvm/b2j-census.edn`, and every number below comes
from that file.

```
EXE test/jvm/b2j_census.ae OUT java=DIR bytecode-classes=DIR java-jls=DIR jar=FILE.jar
```

The census was run 2026-12-09 on pack `jv8-inputs-1209` (main host, branch `jv4-1209` at `ec6ccde39`; see its PROVENANCE.md),
with a peak of about 0.95 GB and 34 s for all four corpora. It is deterministic: two runs give the same bytes. A chunked run gives
the same bytes as the whole run (`--part` per chunk, then `--merge`). Every class file of every corpus was read, and none failed.

2026-12-11: run again over the essential's pack `6994078a76fade1a6fca` (branch `jls-pkg-1211`): java-jls is now test/java/jls's 33
programs (228 classes; 182 on 2026-12-09), each compiled in its Java check's package as java-check compiles it (the 5 JB5s Java's
check does not run unpackaged). Only java-jls's entry changed: the java, bytecode-classes and jar entries and the largest methods
are byte for byte the 2026-12-09 run's. The java-jls rows below are the new run's.

2026-12-12: run again over the essential's pack `1ef0fa3c8a6e7ab5aa920f672109e7dbe859bdab58fbf3ca9299f80f7944076d` (branch `window3-1211`):
java-jls is now test/java/jls's 35 programs (230 classes), every one under its Java check id (the 5 JB5s t09936-t09940,
NativeProviders t10323 and ReflectedOwnFields t10706). Only java-jls's entry changed again; the java-jls rows below are this run's.

## What is counted, and how

- **Types** come from an inference by verification categories that every method runs on its own: int, long, float, double,
  reference, null, uninitialized (keyed by its `new`), uninitialized this, and return address. Stack and locals are counted
  in words. The inference does not trust the StackMapTable. Where a method has frames, the census checks the stack depth it
  infers at each frame against the frame's depth: **0 mismatches in every corpus**. Where frames exist, they also give the
  stack's reference and array types.
- **Basic blocks** have leaders at pc 0, at branch and switch targets, after any control transfer, and at handler entries.
  The bounds of exception ranges are not leaders, so the census can count the ranges that cut a block.
- **Stack at targets and merges**: the points counted are branch targets and blocks with two or more predecessors. Handler
  entries are excluded, because their stack is always the exception. A point is non-empty when the stack there holds anything.
- **Uninit across blocks**: a block entry (other than pc 0) whose state holds a `new`'s value that has not been initialized yet.
  **Prologue branches**: a constructor with a block entry where `this` is still uninitialized.
- **Monitors** fall into four classes:
  - `:javac`: a catch-all range starts at the instruction after `monitorenter`, and a catch-all covers its own handler.
  - `:try-finally`: a catch-all starts within the 3 instructions after `monitorenter`, and no handler covers itself. This is
    Clojure's `locking`, which emits `aconst_null pop` first.
  - `:enter-inside-catch-all`: the `monitorenter` lies inside a catch-all range.
  - `:unstructured`: anything else.
- **invokedynamic and condy**: each site is counted by its bootstrap's `CLASS.NAME`. The known lists are the loader's
  (`arbace/lang/BytecodeCode.ae`, `resolveIndy` and `ldcOther`). The condy count covers `ldc` of a dynamic constant and dynamic
  constants among the bootstrap arguments.
- **Signature polymorphic**: `invokevirtual` of `MethodHandle.invokeExact` or `invoke`, or of VarHandle's access-mode methods.
- **Illegal names**: a name is illegal when a segment of the binary name, a method name (not `<init>`/`<clinit>`) or a field name
  is not a Java identifier or is a keyword.
- **Locals reuse**:
  - *category reuse*: a slot that holds two categories (I, J, F, D, A), counting the parameters and every store or `iinc`.
  - *frame-type reuse*: a slot with two distinct verification types across the frames.
- **Producer split for the jar.** The census tells producers apart by what the file states, not by the name:
  - Arbace's Clojure compiler writes a SourceFile of a `.clj`/`.cljc`/`.ae` source, or a SourceDebugExtension. Its classes are
    split into `:clojure-fn` (super `AFunction`, `RestFn` or `AFn`), `:clojure-init` (`NS__init`) and `:clojure-other`
    (deftypes, records, reify, protocol interfaces).
  - Classes with no SourceFile are counted as `:java-forms`, the Java forms emitter's by elimination. That group includes
    `arbace/asm`.

## The numbers

Notation in the cells below: a/b means count/total; three numbers are p50/p99/max over the methods with code.

| corpus | classes | methods with code | versions | need inference (no frames, >1 block) | jsr/ret | methods with non-empty stack at targets/merges (points non-empty/all, max depth) | methods with uninit across blocks | ctors with prologue branches/ctors | monitors (methods) |
|---|---:|---:|---|---:|---|---|---:|---|---|
| java | 908 | 2,740 | 70: 908 | 0 | 0/0 | 166 (478/3,244, max 8) | 4 | 0/812 | javac 8 |
| bytecode-classes | 24 | 74 | 49: 6, 50: 2, 52: 1, 70: 15 | 2 | 2/1 | 6 (9/70, max 2) | 0 | 0/22 | javac 3 |
| java-jls | 230 | 2,366 | 70: 230 | 0 | 0/0 | 69 (182/585, max 8) | 0 | 0/190 | none |
| **jar** | 5,781 | 24,565 | 70: 5,781 | 0 | 0/0 | **3,295 (15,985/33,489, max 39)** | **161** | 4/5,437 | javac 7, try-finally 6 |
| jar: clojure-fn | 4,793 | 18,423 | 70 | 0 | 0/0 | 2,118 (13,741/23,091, max 39) | 136 | 0/4,793 | try-finally 6 |
| jar: clojure-init | 65 | 278 | 70 | 0 | 0/0 | 50 (108/176, max 31) | 0 | 0/0 | none |
| jar: clojure-other | 75 | 639 | 70 | 0 | 0/0 | 133 (395/751, max 5) | 3 | 0/107 | none |
| jar: java-forms | 848 | 5,225 | 70 | 0 | 0/0 | 994 (1,741/9,471, max 9) | 22 | 4/537 | javac 7 |

Exception tables are given as: methods/entries/catch-all entries/methods with nested ranges/methods with overlapping
ranges/range starts inside a block/range ends inside a block.

| corpus | exception tables | indy sites | condy | sig.-poly methods | native/abstract | illegal names class/method/field | code length | blocks (>100 blocks) | max_locals | locals reuse methods (category/frame type) |
|---|---|---:|---:|---:|---|---|---|---|---|---|
| java | 197/371/41/10/0/176/273 | 832 | 2 | 0 | 0/111 | 0/0/0 | 13/624/7,102 | 1/22/170 (2) | 1/12/2,003 | 62/38 |
| bytecode-classes | 7/23/13/1/0/14/22 | 27 | 0 | 0 | 0/2 | 0/0/0 | 10/931/931 | 1/28/28 (0) | 1/16/16 | 3/3 |
| java-jls | 56/142/20/1/0/81/130 | 3,266 | 4 | 1,228 | 0/30 | 0/0/0 | 15/593/2,450 | 1/12/54 (0) | 2/11/46 | 21/17 |
| **jar** | 441/637/464/33/0/321/465 | 4,330 | 0 | 2 | 0/599 | 0/0/26 | 13/1,197/29,096 | 1/41/412 (61) | 2/16/114 | 283/286 |
| jar: clojure-fn | 245/371/298/22/0/155/273 | 4,042 | 0 | 0 | 0/0 | 0/0/24 | 10/641/10,541 | 1/44/412 (56) | 1/15/114 | 171/173 |
| jar: clojure-init | 65/65/65/0/0/65/65 | 0 | 0 | 0 | 0/0 | 0/0/0 | 1,228/9,443/29,096 | 1/9/10 (0) | 0/0/0 | 0/0 |
| jar: clojure-other | 4/4/1/0/0/1/4 | 4 | 0 | 0 | 0/39 | 0/0/2 | 15/389/772 | 1/31/62 (0) | 2/17/44 | 7/5 |
| jar: java-forms | 127/197/100/11/0/100/123 | 284 | 0 | 2 | 0/560 | 0/0/0 | 20/618/5,502 | 1/34/219 (5) | 2/18/41 | 105/108 |

### Bootstraps, signature-polymorphic calls and names

**invokedynamic.** All 8,455 sites in the four corpora use a bootstrap on the loader's known list:
- jar: `KeywordInvokeSite.bootstrap` 3,334, `StringConcatFactory.makeConcatWithConstants` 939, `ReflectorCallSite.bootstrap` 48,
  `LambdaMetafactory.metafactory` 9;
- java: concat 483, `metafactory` 311, `ObjectMethods.bootstrap` 27, `altMetafactory` 7, `SwitchBootstraps.typeSwitch` 4;
- java-jls: `metafactory` 1,907, concat 1,289, `ObjectMethods` 57, `typeSwitch` 10, `altMetafactory` 3;
- bytecode-classes: concat 10, `ObjectMethods` 9, `metafactory` 6, `typeSwitch` 2.

**condy.** `ConstantBootstraps.primitiveClass` appears twice in java and twice in java-jls. java-jls also has
`ConstantBootstraps.invoke` twice, which is the only bootstrap in the corpora that is not on the known list.

**Signature-polymorphic calls.** The jar has two, both in its java-forms: `MethodHandle.invoke` and `invokeExact`. java-jls
(since its 228 classes, below; 230 since 2026-12-12) has them in 1,228 methods: `MethodHandle.invoke` 3, `invokeExact` 23, and every one of VarHandle's
access modes (`get` 136, `set` 124, `compareAndSet` 74 ...: InvokeCombinators, RuntimeBootstraps, VarHandleKinds, VarHandleViews).
`arbace/lang/Reflector.canAccess` is one of the two methods.

**Illegal names.** The jar has 26 fields named `this`, `const`, `super` or `default`. They are Clojure closed-overs, for
example `arbace/core/Vec$reify__10390.this` and `arbace/core$generate_proxy$fn__9084.super`. No class or method has an illegal
name.

### Non-empty stack at targets and merges, by type

Each count below is one stack item at a counted point.

| corpus | types |
|---|---|
| jar | ref 20,105, array 2,969, int 2,418, uninit 1,216, null 138, long 134, uninit-this 9, double 2, float 1 |
| java | int 381, ref 238, uninit 28, array 18, long 7, double 6, float 3 |
| java-jls | ref 230, int 180, null 6, array 1, double 1 |
| bytecode-classes | ref 7, int 3, retaddr 1 |

### The 20 largest methods by basic blocks (all corpora)

All 20 are in the jar. Every one is a Clojure fn's `invokeStatic` except `arbace/asm/ClassReader.readCode`, which is from the
Java forms emitter. None has an exception handler. The `blocks x slots` column is blocks times (max_locals + max_stack): it is
the growth measure for a switch dispatch.

| # | method | blocks | code bytes | max_locals | max_stack | blocks x slots | non-empty stack points |
|---:|---|---:|---:|---:|---:|---:|---:|
| 1 | `arbace/classes/analyze$add_bridges_BANG_.invokeStatic` | 412 | 7,541 | 46 | 10 | 23,072 | 87 |
| 2 | `arbace/core$generate_class.invokeStatic` | 377 | 8,695 | 98 | 16 | 42,978 | 100 |
| 3 | `arbace/classes/emit$fn__20819.invokeStatic` | 375 | 10,541 | 114 | 12 | 47,250 | 88 |
| 4 | `arbace/classes/emit$emit_expr.invokeStatic` | 306 | 8,722 | 26 | 8 | 10,404 | 74 |
| 5 | `arbace/main$ex_triage.invokeStatic` | 306 | 3,015 | 34 | 7 | 12,546 | 111 |
| 6 | `arbace/classes/emit$emit_cond.invokeStatic` | 277 | 3,956 | 20 | 8 | 7,756 | 76 |
| 7 | `arbace/classes/emit$emit_class.invokeStatic` | 275 | 4,076 | 15 | 8 | 6,325 | 72 |
| 8 | `arbace/classes/analyze$core_op_node.invokeStatic` | 275 | 2,900 | 15 | 7 | 6,050 | 76 |
| 9 | `arbace/classes/analyze$analyze_arith.invokeStatic` | 265 | 2,445 | 27 | 8 | 9,275 | 90 |
| 10 | `arbace/classes/analyze$convert_node.invokeStatic` | 224 | 2,851 | 24 | 10 | 7,616 | 71 |
| 11 | `arbace/classes/analyze$analyze_method_ref.invokeStatic` | 223 | 3,068 | 47 | 12 | 13,157 | 114 |
| 12 | `arbace/classes/emit$emit_const.invokeStatic` | 223 | 2,267 | 11 | 6 | 3,791 | 67 |
| 13 | `arbace/asm/ClassReader.readCode` | 219 | 5,502 | 41 | 9 | 10,950 | 7 |
| 14 | `arbace/pprint$exponential_float.invokeStatic` | 219 | 1,729 | 52 | 10 | 13,578 | 98 |
| 15 | `arbace/classes/emit$register_handlers.invokeStatic` | 214 | 3,187 | 60 | 8 | 14,552 | 54 |
| 16 | `arbace/classes/analyze$analyze_dot_STAR_.invokeStatic` | 206 | 2,129 | 27 | 11 | 7,828 | 74 |
| 17 | `arbace/classes/analyze$analyze_class_BANG_.invokeStatic` | 204 | 3,367 | 27 | 9 | 7,344 | 57 |
| 18 | `arbace/classes/analyze$analyze_op.invokeStatic` | 198 | 2,718 | 19 | 10 | 5,742 | 43 |
| 19 | `arbace/classes/analyze$resolve_class_sym.invokeStatic` | 185 | 1,180 | 11 | 5 | 2,960 | 70 |
| 20 | `arbace/pprint$fixed_float.invokeStatic` | 182 | 1,411 | 35 | 9 | 8,008 | 77 |

The javac corpora's largest methods by blocks:
- java: `t03508/TestAntiDependenciesHighMemUsage.test1` (170 blocks, 7,102 bytes, max_locals 2) and
  `t05479/CheckedListBash.main` (102 blocks).
- java-jls: `Exceptions.main` (54 blocks, 25 handlers).

By code length rather than blocks, the largest are the jar's `__init` methods: up to 29,096 bytes in at most 10 blocks.

## What the numbers imply for the lifter's order of work

This section is a reading of the numbers above. It proposes an order; it does not record a decision.

1. **Type inference can wait. The frames are enough for the corpora b2j is judged on.** Every class of the java, java-jls and
   jar corpora is version 70, and every method with more than one block has a StackMapTable. The only methods that need
   inference are bytecode-check's 2 hand-made methods (`B.f`, `J.f`, version 49). The category inference agrees with every frame
   (0 depth mismatches). §8.2 plans to reuse `BytecodeVerifier`'s inference. The census suggests reading types from the frames
   first and adding the verifier's inference later, for bytecode-check's 2 methods and the mutants.
2. **A non-empty operand stack at merges is a core case for the jar, not an edge case.** It covers:
   - 3,295 of the jar's 24,565 methods with code (13%);
   - 48% of the jar's target and merge points (15,985 of 33,489);
   - a depth of up to 39;
   - mostly references, then arrays, ints and uninitialized values.

   The source is Clojure's own shapes: `(if (seq x) ...)` compiles to `dup ifnull ... pop`, and branches are nested inside
   argument lists. The javac corpora have far less of it (166 java methods, 69 java-jls methods, depth at most 8). The lifter's
   first data model therefore needs block-entry stack slots as typed variables, keyed by depth and type, beside the locals keyed
   by slot and type. It cannot be added after a locals-only version.
3. **Exception ranges cut blocks almost everywhere**, so the dispatch's blocks must be split at range bounds.
   - In the jar, 321 of 637 ranges start inside a block and 465 end inside one; the javac corpora look the same.
   - No range in any corpus overlaps another without nesting. 33 jar methods and 12 javac-corpus methods have nested ranges.
   - The jar's catch-alls (464 of 637 entries) are Clojure's `finally` and each `__init`'s single catch-all.

   The `try` around the dispatch with a table lookup (§8.2) only has to handle nesting, never partial overlap.
4. **Uninitialized values across blocks come next.** They occur in 161 jar methods (949 block entries; 136 of the methods are
   Clojure fns) and 4 java methods. This is `new X; dup; <branching arguments>; invokespecial`. The lifter has to keep the
   `new` pending until its `<init>`, through blocks.
5. **Small, contained features:**
   - monitors: all structured (javac's, or Clojure's try/finally `locking`; 13 jar methods), so the world's
     `monitorEnter`/`monitorExit` are enough;
   - the 26 jar fields whose names are Java keywords need mangling;
   - 2 signature-polymorphic calls;
   - 599 abstract methods; no native methods.
6. **Last, or classed as refusals:**
   - 4 constructors with branches before `super`/`this`, all in the jar's java-forms: ASM's `Handle` and `GeneratorAdapter`,
     `ArityException`, `DynamicClassLoader`;
   - jsr/ret, in one method (bytecode-check's `J.f`);
   - the one bootstrap not on the known list, `ConstantBootstraps.invoke` (twice in java-jls).
7. **Go size.** Block counts are small for most methods: p50 is 1, the jar's p99 is 41, and 61 jar methods have more than 100
   blocks. Two kinds of method are worth measuring first:
   - The largest dispatches. They are Clojure fns with up to 412 blocks and up to 126 slots: `emit$fn__20819` has
     blocks x slots = 47,250, `generate_class` 42,978. These are the methods for which to measure j2g's Go and gc's compile
     time.
   - The `__init` methods: straight-line code of up to 29 KB in at most 10 blocks. Their size is in the cases, not the dispatch.

   One java test method has `max_locals` 2,003, which is 2,003 variables in one Go function.
