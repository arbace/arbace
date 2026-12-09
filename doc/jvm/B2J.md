# b2j: class files lifted to Java forms

b2j is the JVM class-file crop's lifter (doc/classes/CLASSFILE-CROP-SURVEY.md §8.2, JV8; queue task 634): each class file becomes
one Java form (doc/classes/SPEC.md), each method's bytecode a body whose control flow is explicit, with no structuring
heuristics, and the lifted classes run in the Java forms' interpreter (`arbace.classes.interp`). It is the third way a class
file runs, beside the executable's loader (`bin/jvmi`, `arbace.lang.Bytecode`) and JV5's decompiled Java: the same class files,
the same executable, the same rules for status and output. Its namespaces are crop paths (`bin/lib/version.bash`'s
`arbace_crop_paths`, `arbace/jvm/*`): evaluated from the checkout on the executable under test, embedded by none, in no key.

- `arbace/jvm/b2j.ae` (`arbace.jvm.b2j`): the API, the class path, the closure, the run, the command.
- `arbace/jvm/b2j/klass.ae`: the class (flags, fields, constant values, methods, records) and the nests.
- `arbace/jvm/b2j/code.ae`: the method body (the blocks, the kinds' dataflow, each instruction, invokedynamic and dynamic
  constants).
- `arbace/jvm/b2j/types.ae`: descriptors, names, the kinds, the refusal.
- `arbace/jvm/b2j/rt.ae`: `arbace.jvm.b2j.Rt`, a Java form: the bootstraps whose semantics are not one form (SwitchBootstraps').
- `bin/b2j`: `lift`, `run`, `units`.

## 1. The API (fixed for the judge track)

All in `arbace.jvm.b2j`, on the executable under test (`ARBACE_PATH` the checkout).

| function | what |
|---|---|
| `(lift-class ^bytes b)` | the class file's Java form: a `defclass` form, its member classes not nested (`assemble` nests a set), or `{:refused KIND :class C :method M :why S}` (C the internal name, M `nameDESC` or nil) |
| `(lift-symbolic c)` | the same from `arbace.repr.jvm.symbolic/lift`'s form: `{:form F :info I}` or the refusal map |
| `(path-bytes cp)` | a reader of class path cp (a `:`-separated string or a seq of entries, directories and jars): `(f "a/b/C")` the bytes of `a/b/C.class`, nil when absent |
| `(path-classes cp)` | every class's internal name in cp |
| `(lift-closure find roots)` | the classes of reader `find` that roots (internal names) need, lifted: `{name {:form :info} or refusal}`, over every class name each mentions (descriptors and dotted strings too) |
| `(define-lifted lifted)` | `lift-closure`'s classes, none refused, defined in the interpreter as one compilation: `{internal-name Class}` |
| `(define-path cp roots)` | both: `{:classes {name Class} :refused [refusal ...]}`; nothing is defined when one class is refused |
| `(invoke-static cls name args & {:keys [types]})` | a lifted class's (a Class or a name define-path defined) static method by reflection, its parameter types args' classes unless `:types`; returns the result (an exception the method throws arrives as `InvocationTargetException`) |
| `(run-main cp main args)` | `define-path` then `arbace.jvm.run/run-main`'s rules (jtreg's: uncaught exception status 1 with the launcher's line, another thread's 97, a main that does not load 126); exits the process; a refused class: its line on stderr, status 3 |
| `(init-ns cp ns pre)` | `arbace.jvm.run/init-ns` after defining NS's (and PRE's) `__init` classes lifted from cp; exits |

The command, `bin/b2j` (the executable `B2J_EXE`, else `JVMI_EXE`, else `ARBACE_HOST_EXE`):

```
bin/b2j lift [-o DIR] PATH...                                   the forms, one a class (stdout or DIR/NAME.ae)
bin/b2j run [--child-first] [-cp CP] [-DNAME=VALUE]... MAIN [ARG...]
bin/b2j run [-cp CP] --init NS [PRE...]
bin/b2j units [--only NAME,...]                                 the unit cases (§6)
```

A class the run needs that b2j refuses: stderr's one line `b2j: refused KIND CLASS[.METHOD]: WHY` (CLASS dotted, METHOD
`nameDESC`), status 3 (no other status of the run is 3: jtreg's are 0, 1, 97 and the launcher's 126).

## 2. The method body

Every method with code is lifted the same way; nothing recognizes javac's shapes (§8.2's "no structuring heuristics").

```clojure
(let [^:mutable ^int pc 0  ^:mutable ^int l1_i a1  ^:mutable ^Object s0_a nil ...]
  (loop []
    (try
      (loop []
        (switch pc
          0 (do ... (set! pc 3))
          1 (do ... (if c (set! pc 4) (set! pc 2)))
          ...
          (throw (InternalError. "b2j: no block")))
        (recur))
      (catch Throwable b2j$ex
        (switch pc
          (1 2) (if (instance? java.io.IOException b2j$ex) (do (set! s0_a b2j$ex) (set! pc 7)) (throw b2j$ex))
          (throw b2j$ex))))
    (recur)))
```

- **Blocks.** A block starts at the first instruction, every branch target, every handler, every exception range's start and
  end, after every jump, return and throw, and in a constructor after each constructor call. So each block lies wholly inside
  or outside each range, and the block number in `pc` names the handlers of the instruction that raised. The census
  (doc/jvm/B2J-CENSUS.md, on branch jv8-census) found about half the ranges starting inside a block: they are split.
- **Variables.** A local is a variable per slot and kind (`l3_i`, `l3_a`, ...), an operand stack slot one per depth and kind
  (`s0_d`), a temporary `tN_K`: the kinds `i` (int, and boolean, byte, char, short), `j`, `f`, `d`, `a` (every reference,
  held as `Object`, cast at each use to the type the use's descriptor names) and `r` (a return address). Only the variables
  a method uses are declared. Parameters are `aN` (N the slot), copied into their locals.
- **Kinds by dataflow, not frames.** The kinds at each block's entry come from b2j's own abstract interpretation to a
  fixpoint (JVMS 4.10.2.2's, reduced to the kinds above: two references join to a reference, anything else that differs to
  unusable), so `StackMapTable` is not read and a version-49 class without frames (jsr/ret) lifts as any other. A reference's
  static type is tracked only to choose among `baload` and `bastore`'s two array types and `arraylength`'s; where it is not
  known the choice is made at run time (`instance? boolean/1`, `Array/getLength`).
- **The stack.** Within a block an entry is an expression: a constant or a local's variable stays one until a store to that
  local (then it is kept in a temporary first); every other instruction's value goes into its depth's variable at once, so
  evaluation order and the instruction that raises are the bytecode's. At a block's end the entries are left in their
  depths' variables (a parallel assignment through temporaries); every block starts from them. The census: 15,985 merge
  points of the frozen jar have a non-empty stack, up to depth 39; nothing special is needed.
- **Exceptions** (§8.2): one `try` around the dispatch; its `catch` switches on the block that raised to its handlers in the
  table's order (`instance?` of each type, a catch-all last), the exception in `s0_a`, `pc` the handler's block; else rethrows.
- **Monitors:** `arbace.lang.BytecodeCode/monitorEnter` and `monitorExit`, the loader's (its null check). Unstructured
  locking runs as the bytecode does.
- **jsr/ret:** `jsr` pushes the number of the block after it (kind `r`); `ret` sets `pc` from its local. The return block's
  entry state is the state before the `jsr` joined with the locals at the `ret`s.
- **Returns:** `(return x)` narrowed by the descriptor (a boolean's low bit, `unchecked-byte` and the like: JVMS 2.11.8 and
  6.5 ireturn); `<clinit>` is a `static-initializer`, which may not `return`: its body is `(label :b2j ...)` and returns
  are `(break :b2j)`.

## 3. Constructors

The JVM allows any code before a constructor's `invokespecial` of `this`'s or the superclass's `<init>`; the forms want
`(super. args)` or `(this. args)` as a statement of the body. b2j lifts the blocks up to that call (the prologue) before it,
straight when it is one block, else as a `(label :b2jp (loop [] (switch pc ...)))` left by `break` at the call, then
`(super. ...)`, then the rest. Refused (`:ctor`): no call or more than one call of `this`'s constructor, a prologue block
reached again after the call, a handler covering the prologue. The census: 4 constructors of the frozen jar branch before
the call. A `new` object not yet initialized is no variable: it is a marker on the stack and in the locals (`[:U i]`), and
its `<init>` call becomes `(C. args)` into a temporary that replaces every copy of the marker.

## 4. The class

- One `defclass` a class file: its flags (a member class's access from its `InnerClasses` entry), superclass, interfaces,
  `PermittedSubclasses` (`:permits`), its fields with their flags and a static field's `ConstantValue`, its methods with
  their flags and `Exceptions` (`:throws`), varargs (`&`), records (`^:record` with the `Record` attribute's components, the
  fields, accessors and methods all written, so the forms derive nothing).
- **Nests.** The forms' private access is the nest's, by the top-level `defclass` (env/accessible?): a class whose outer
  class (`InnerClasses`, else `EnclosingMethod`) is lifted with it becomes a member `defclass` of it, named by its binary
  name's suffix (an anonymous class `1`, a local one `1Local`), always `^:static` (an inner class's outer instance is the
  explicit `this$0` field the class file has). After the definition the class's enclosing class and simple name are set
  from `InnerClasses` (`""` for an anonymous class), as the interpreter does for its own member classes.
- **Enums.** A class file's enum is lifted as a class extending `java.lang.Enum` with its fields and methods as written
  (`^:enum` would derive `$VALUES`, `values`, `valueOf` and the constructor's name and ordinal parameters again). After the
  definition it is made an enum by the interpreter's host (`setEnum`: `Class.isEnum`, `Enum.valueOf`'s constants by its
  `values()`), as the loader does for an enum class file.
- **Names.** A field or method named a Java keyword or a name the forms give a meaning (`this`, `super`, `const`, `default`,
  ...: `types/reserved`) is renamed `NAME$b2j`, declaration and references alike; a method named `lambda$...` is renamed
  `b2j$lambda$...` (the forms' own lambdas take javac's names). Reflection sees the new names.
- **Synthetic methods** are lifted without `ACC_SYNTHETIC`: the forms' method lookup leaves synthetic methods out (a source
  cannot name them, env's member-methods), and a lifted body calls javac's (`lambda$`, `access$`, `$values`). Reflection's
  `isSynthetic` is false for them. Fields and classes keep the flag.

## 5. invokedynamic and dynamic constants

By the semantics of the bootstraps the loader resolves (arbace.lang.BytecodeCode's resolveIndy and ldcOther), each site as
forms; any other bootstrap is refused (`:indy`, `:condy`).

| bootstrap | lifted as |
|---|---|
| `StringConcatFactory.makeConcatWithConstants`, `makeConcat` | `(java-str ...)`, the recipe's constants as text, each argument by its descriptor |
| `LambdaMetafactory.metafactory`, `altMetafactory` | `(let [c0 captured ...] (lambda FI ^R [^P p0 ...] call))`, the implementation called by its kind (static, virtual, interface, special, `new`), LambdaMetafactory's conversions (boxing, unboxing, widening, casts); altMetafactory's marker interfaces and `Serializable` as an intersection type |
| `ObjectMethods.bootstrap` | `toString`, `hashCode`, `equals` written out (ObjectMethods' rules: `Simple[a=1, b=2]`, `31 * h + hash`, `Float.compare`/`Double.compare`, `Objects.equals`) |
| `SwitchBootstraps.typeSwitch`, `enumSwitch` | `arbace.jvm.b2j.Rt/typeSwitch`, `enumSwitch` (the loader's switchIndex; a primitive class label by JEP 455's exactness) |
| `arbace/lang/KeywordInvokeSite.bootstrap` (the frozen jar) | `(RT/get x (RT/keyword ns name))` |
| `arbace/lang/ReflectorCallSite.bootstrap` (the frozen jar) | `Reflector`'s call of the site's kind, as the loader's reflectorSite |
| condy `ConstantBootstraps.nullConstant`, `primitiveClass`, `enumConstant`, `getStaticFinal` | `nil`, `Integer/TYPE`, the constant's field, the field |

## 6. Refusals

A refusal is `{:refused KIND :class C :method M :why S}`; a class is lifted whole or refused (one refused method refuses it).

| kind | what |
|---|---|
| `:format` | the class file does not decode (arbace.repr.jvm.full) |
| `:module` | a `module-info` class |
| `:indy`, `:condy` | a bootstrap method the loader does not resolve, or a switch label of one (ConstantBootstraps.invoke) |
| `:invokespecial` | `invokespecial` of a method on another receiver than `this` (javac's old `access$001(o)` for `Outer.super.m()`): the forms' `super` is `this`'s |
| `:ctor` | a constructor's prologue the forms cannot hold (§3) |
| `:uninit` | an uninitialized object used other than by its `<init>`, `putfield` before the call and copies |
| `:stack-height`, `:stack-kinds` | two paths reach a block with stacks the JVM's verifier would refuse |
| `:falls-off` | the code falls off its end |
| `:locals`, `:stack`, `:descriptor`, `:labels`, `:opcode`, `:newarray`, `:ldc`, `:empty`, `:dataflow` | malformed code the verifier refuses |
| `:internal` | anything else (an exception of b2j itself or of the forms' analysis), with its message |

## 7. Divergences from the class file's run

- Every member class is `static` in the forms (`Modifier.isStatic` of an inner class's `getModifiers` true).
- Synthetic methods are not synthetic (§4); renamed members (§4).
- Generic signatures (`Signature`), annotations and parameter names are not carried yet: reflection's generic types and
  annotations of a lifted class are its erasure's and none.
