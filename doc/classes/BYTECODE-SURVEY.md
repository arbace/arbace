# Classes defined from class-file bytes — design and stages

Status: design, 2026-11-22, for the user's decision JD3 of 2026-11-22 (doc/JOURNAL.md, "the user's decisions on
java-design's questions (JD1-JD9)"): "Java classes defined from class-file bytes are built in full: a class-file loader
with a bytecode interpreter and verifier, so that `ClassLoader.defineClass`, `Lookup.defineClass` and their kin work on
Arbace." It reverses JCS302 (a) (doc/classes/JAVA-DEFERRED-TRIAGE.md, "JCS302") and J2G-SPEC V9's "nothing can be
defined at run time but ..." for class files. Branch `java-bytecode-1122`. The stages' "As built" sections follow at
the end as they land.

## 1. The rows

java-check's records at mac/next 195fafabb (`test/java/check-{interp,compiled}.edn`), each test at both levels:

| test | file | what it needs |
|---|---|---|
| t04537 | jdk/java/lang/Class/getSimpleName/GetSimpleNameTest.java | `findClass` overridden and called by `loadClass`; InnerClasses and EnclosingMethod of a defined class (`getSimpleName`), two classes defined by name in one loader, the same names again in other loaders |
| t04712-t04715 | jdk/java/lang/annotation/AnnotationTypeMismatchException/*.java | a defined class's RuntimeVisibleAnnotations whose values mismatch the element types (AnnotationTypeMismatchException); compiled: `Class.describeConstable` |
| t04865 | jdk/java/lang/reflect/Method/invoke/TestPrivateInterfaceMethodReflect.java | an interface with a private instance method and a class implementing it, defined in `findClass`; `Method.invoke` of the private method runs its code (`ldc`, `ireturn`) |
| t04868 | jdk/java/lang/reflect/Parameter/BadClassFiles.java | MethodParameters read; `getParameters` throws MalformedParametersException for the bad ones |
| t04870 | jdk/java/lang/reflect/Parameter/NoName.java | MethodParameters with an absent name (`getParameters` synthesizes it) |
| t07735 | hotspot/jtreg/runtime/verifier/VerifyProtectedConstructor.java | the verifier (version 49 and 50): `new A.A()` of a protected constructor from another package is a VerifyError |
| t07736 | hotspot/jtreg/runtime/verifier/VerifyStackForExceptionHandlers.java | the verifier (version 49): a handler with max_stack 0 is a VerifyError; trailing bytes past the class file's end ignored by the length |
| t07737 | hotspot/jtreg/runtime/verifier/defaultMethods/DefaultMethodRegressionTests.java | an interface with a default method (version 52) and a class implementing it (version 49, the inference verifier), loaded by `Class.forName(name, true, loader)` |

They are in `test/java/divergences.edn`'s `:define-bytes` (t04537, t04712-t04715, t04865), `:classloading`'s match
(defineClass: t04868, t04870, t07735, t07736) and `:design-also` (t07737): 11 tests, 22 rows.

## 2. Where it goes

A class defined from bytes is an **interpreted class of the Java forms' interpreter** (`Compiler$CF`, doc/go/CLASSFORMS-REPL.md):
a `CF$Klass` made through the same host (`CF$Rt/HOST`, `Compiler$CFGo$GoHost` on Go: J2G-SPEC §5.12, §10.4), whose
methods are `CF$Meth`s whose body runs the method's bytecode. So it mixes with the Java forms' classes and the world's
through the one class model the interpreter already has: its objects are `Dyn` (or `DynSub_C` for a superclass of the
world on m/class-supers' list), its methods fill Dyn's slots and the member tables (reflection, interface calls from
translated code), its fields are the object's slots and the Klass's statics, its class initialization is
`CF$Klass.init` (JLS 12.4.2), its frames show in stack traces (queue 416's shadow stack). A bytecode method calls an
interpreted method (Java forms or bytecode) by its `Meth`, a method of the world by reflection (`java.lang.reflect`,
jrt's member tables: public members) or by the host's super calls (`superCall`, `superCtor`, `superField`: protected
members of a superclass of the world), as the Java forms' interpreter does (`CF$CallV`, `CF$CallR`, `CF$SuperCall`). Whether the
superclass has such a method is `superHas`'s answer, asked before the call: an UnsupportedOperationException of the method's own
(`AbstractQueuedSynchronizer.tryAcquire`'s) is the call's (the fixture `protected-world`, jvm-super-unsupported-1224). A protected method the superclass leaves abstract
(`RecursiveAction.compute`) resolves by `superAbstract`, the class that declares it (`abstract-world`, interp-super-default-1224).

The loader, the interpreter and the verifier are **Java forms** in `arbace/lang/Bytecode.ae` (package `arbace.lang`,
translated by j2g into the executable and into every program, as `Compiler.ae`'s interpreter is): the class model they
use (`CF$Klass`, `CF$Meth`, `CF$Frame`, `CF$Host`) is Java forms, and so is everything a program reaches. One node class
in `Compiler.ae`, `CF$Bytecode`, is a `CF$Node` whose evaluation runs its method's bytecode.

jrt (Go) gives `java.lang.ClassLoader` its loading model (JLS 12.2, JVMS 5.3): `loadClass` by delegation
(`findLoadedClass`, the parent's `loadClass`, `findClass`), the defining loader of a class (`getClassLoader`), the
classes a loader defined by name (`findLoadedClass`), `Class.forName(name, init, loader)` through the loader, and the
`defineClass` family (`defineClass(byte[],int,int)`, `(String,byte[],int,int)`, `(...,ProtectionDomain)`,
`(String,ByteBuffer,ProtectionDomain)`), which hands the bytes to `arbace.lang.Bytecode.define`, found by name in the
registry (jrt cannot name a translated class: no import cycle, and a program without the interpreter answers as now).
A class a loader defines is not entered in the closed world's registry by name (`Class.forName(name)` of another loader
does not see it); it is kept by its loader (J2G-SPEC V9 amended).

## 3. The loader (JVMS chapter 4 and 5.3.5)

`Bytecode$ClassFile` parses the bytes (JVMS 4.1-4.7): the constant pool (all 17 tags), access flags, this, super,
interfaces, fields, methods, attributes, with the format checks of JVMS 4.8 that raise `ClassFormatError`
(truncation, extra bytes, constant pool indices and tags, names, descriptors, flags' combinations, duplicate members,
the attributes' lengths) and `UnsupportedClassVersionError` (major beyond 70, the platform's: Java 26); a Code whose
max_locals cannot hold this and the parameters is not a format error (JVMS 4.7.3 and 4.8 state no such check): the
verifier refuses it (§5; JVS13 (a), where HotSpot's parser throws a ClassFormatError, "Arguments can't fit into locals"). The attributes
read: Code (max_stack, max_locals, code, exception table, StackMapTable, LineNumberTable), Exceptions, ConstantValue,
InnerClasses, EnclosingMethod, Signature, SourceFile, BootstrapMethods, MethodParameters, RuntimeVisibleAnnotations,
RuntimeVisibleParameterAnnotations, AnnotationDefault, Record (of a component its Signature and
RuntimeVisibleAnnotations), NestHost, NestMembers, PermittedSubclasses; the rest
are skipped as JVMS 4.7.1 allows.

Defining (JVMS 5.3.5): the name must match (`NoClassDefFoundError` "... (wrong name: ...)"), a class of the loader's
own of that name is `LinkageError` "duplicate class definition"; `java.*` names are refused (`SecurityException`
"Prohibited package name"); the superclass and interfaces are loaded through the defining loader (`loadClass`), checked
(`IncompatibleClassChangeError`: an interface as superclass, a class as interface; `ClassCircularityError`; `VerifyError`
"Cannot inherit from final class"), and the Klass is laid out as `arbace.classes.interp/layout!` lays out a Java forms
class: instance fields after the superclass's, statics with their ConstantValue, methods and constructors by key, the
vtable (superclass's, interfaces' defaults, own), published to the host with the reflection data: modifiers, members'
Class types (loaded through the defining loader when first published), the annotations and attributes as the data jrt
decodes (`T`, `M`, `C`, `F`, `P`, `D`, `K`, `Q`, `S`, `G`, `E`, `R` records: go/arbace/jrt/annotation.ae,
classdata.ae), and the MethodParameters records (`W`, new) for `getParameters`.

Linking (JVMS 5.4) happens before the class's initialization, its first instance, or its first method call: the
verifier runs over every method (§5); preparation is the layout above; resolution is lazy, per constant pool entry,
cached in the method's interpreter state, with `NoClassDefFoundError`, `NoSuchFieldError`, `NoSuchMethodError`,
`IllegalAccessError` and `IncompatibleClassChangeError` as JVMS 5.4.3 raises them.

## 4. The interpreter (JVMS chapter 6)

`Bytecode$Code` interprets one method: an operand stack of two arrays (`long[]` for int, long, float and double values,
as their bits; `Object[]` for references), the JVM's slot accounting (a long or double takes two slots), the locals in
the `CF$Frame`'s slots by local index. Every instruction of JVMS 6.5 (202 opcodes), with:
- arithmetic as Java's (int overflow, the shifts' masks, `idiv` by zero's ArithmeticException, `fcmpl`/`fcmpg`, NaN's
  conversions, `f2i` saturation, strictfp everywhere);
- `new` of an interpreted class allocates its object (`Host.alloc`), of a world class a placeholder replaced by the
  object `Constructor.newInstance` makes at its `invokespecial <init>`; a constructor's super call to a world class
  `Host.superCtor`;
- `invokevirtual`, `invokeinterface`: an interpreted receiver's method by its Klass's vtable, else reflection;
  `invokespecial` (private, super, constructors) and `invokestatic` without dispatch; JVMS 5.4.6's selection rules,
  `AbstractMethodError`, `IncompatibleClassChangeError`. Since jvm-link-loader-1224 one resolution serves the instructions,
  the method handles and the metafactories (`resolveMethod`, `resolveField`, each with the instruction or the handle's kind),
  in the order and with the texts of jdk26u's `linkResolver.cpp`, for a handle `MethodHandles.Lookup`'s: the class and its
  access; the entry's tag against class or interface; the member (a world class's method by its result's type too,
  jvm-resources-1224: `gives`); its access (a private one by the nest, a protected one of
  another package by the reference's class); static or not; a final field's store; `invokespecial`'s direct superinterface. A
  package-private method is overridden within its package alone (5.4.5: `select`). In a class's vtable a class's method hides
  the interfaces', the nearest superclass of the world's public ones too (`Bytecode/worldImplements`), and where two
  interfaces give a default the maximally specific one is taken, or the entry throws (`Bytecode/defaultMethod`, 5.4.6). Not
  done: a member of a world class that jrt's reflection does not list is missing (`NoSuchMethodError`, `NoSuchFieldError`)
  where HotSpot says `IllegalAccessError`; a world method named with a wider result than its own, no bridge of the JDK's, is
  called and its value given in silence, where HotSpot has `NoSuchMethodError` (`gives`: jrt's reflection lists no bridges, so
  the two are not told apart; `String.trim()` as a `CharSequence`'s); a module's exports are not asked; a world interface's default is not weighed
  against an interpreted one's;
- `invokedynamic` and dynamic constants by their bootstrap methods: `LambdaMetafactory.metafactory` and
  `altMetafactory` (a class made at run time implementing the interface, its method calling the implementation method,
  serializable ones too), `StringConcatFactory.makeConcatWithConstants` and `makeConcat`, `ObjectMethods.bootstrap`
  (records), `SwitchBootstraps.typeSwitch` and `enumSwitch`, and `ConstantBootstraps`' constants; since
  jv-deferred-1210 (2026-12-10) any other bootstrap method, the class file's own too, as JVMS 5.4.3.6 and jdk26u's
  `BootstrapMethodInvoker` invoke it: its handle resolved as its kind's instruction (`resolveMethod`), called with a
  `Lookup` on the class (`jdk.internal.jrt.Invokers.lookup`), the name, the call site's `MethodType` (a dynamic constant's
  `Class`) and the static arguments (`invokeWithArguments`' conversions, a variable arity bootstrap's trailing ones
  collected, an array or a null among them too, as `invokeWithArguments`' `Object`-typed call collects them: review 659's
  R2); an invokedynamic's value a `CallSite` of the site's type, its target invoked at each execution as by `invokeExact`
  with the `CallSite`'s type (`jdk.internal.jrt.Invokers.invokeExactL`, JVMS 6.5: a variable arity target's trailing array
  passed as it is; review 659's B1); the errors jdk26u's: an Error thrown as it is, the call's exception or a value that is
  not a `CallSite` in a `BootstrapMethodError` "bootstrap method initialization exception" (`BootstrapMethodInvoker`), a
  null or a `CallSite` of another type in "CallSite bootstrap method initialization exception" (`CallSite.makeSite`; review
  659's R1); a failed linkage kept for its site, a `LinkageError` thrown again at every later execution, the first of two
  threads linking at once giving every one its result (JVMS 5.4.3, HotSpot's `save_and_throw_indy_exc`; review 659's B2;
  since jvm-link-loader-1224 a new error of its class and message, without the cause, as HotSpot's); a method
  handle as a static argument, or a field's handle as the bootstrap, is still a `LinkageError` ("not in the Go build").
  The order of resolution differs from HotSpot's (review 659's R3, recorded): Arbace resolves the call site's `MethodType`
  (a dynamic constant's `Class`), then the static arguments, then the bootstrap's handle; HotSpot the handle, the name and
  type, then the arguments (`bootstrapInfo.cpp:88-113`). So a bootstrap handle that fails to resolve, with a dynamic
  constant among the static arguments, runs that constant's bootstrap where HotSpot never does, and an invokedynamic
  descriptor naming a missing class fails in a `BootstrapMethodError` whose cause is the class's error, where HotSpot gives
  `NoClassDefFoundError` itself (both kept for the site);
- exceptions by the exception table (the first handler whose range holds the pc and whose class the exception is an
  instance of), `athrow`, exceptions of the world caught alike; `monitorenter`/`monitorexit` on the world's monitors
  (`Evaluator.monitorEnter`), a synchronized method's monitor held around its body;
- `jsr`/`ret` (class files before version 51), `wide`, `tableswitch`, `lookupswitch`, `multianewarray`.

## 5. The verifier (JVMS 4.10)

`Bytecode$Verifier` checks every method's code before the class is initialized, raising `VerifyError` with HotSpot's
reason text where a test reads it:
- version 50 and later: **verification by type checking** (JVMS 4.10.1), its Prolog rules ported clause by clause: the
  type hierarchy (top, oneWord, twoWord, int, float, long, double, reference, uninitialized, uninitializedThis,
  uninitialized(Offset), class(N, L), arrayOf(T), null), `isAssignable` (classes loaded through the defining loader,
  interfaces as Object), the StackMapTable decoded into frames (JVMS 4.7.4), each instruction's rule
  (`instructionIsTypeSafe`), the exception handlers' rule, `protected` access (4.10.1.8), `<init>`'s rules; version 50
  falls back to inference when type checking fails, as HotSpot's `FailOverToOldVerifier`;
- before 50: **verification by type inference** (JVMS 4.10.2), the data-flow analyzer over the same per-instruction
  rules, merging frames at join points (references to their first common superclass, interfaces as Object), with
  `jsr`/`ret` subroutines.
Not ported from HotSpot (a reference only, no code copied): its error message formats beyond the reason's text.
Where HotSpot goes beyond the JVMS, the verifier follows the JVMS (JVS13 (a), the user's ruling of 2026-12-10; the 39
mutants of `test/jvm/bytecode-jvms-verdicts.edn`'s `:hotspot-differs`; branch `jvs13-loader-1210`), HotSpot's texts kept:
- this and the parameters past max_locals: a `VerifyError` at each method's start, before either verifier and with no
  failover (4.10.1.5's `methodInitialStackFrame`, 4.10.2.2's first frame), "Arguments can't fit into locals in class
  file NAME" (HotSpot: its parser's ClassFormatError at loading);
- a StackMapTable frame whose locals pass max_locals or whose stack passes max_stack, a verification type's bad tag or a
  reserved frame type (128-246): a `VerifyError` (4.7.4, 4.10.1; 4.8 exempts only StackMapTable's length, its checks not
  reaching a frame), "StackMapTable format error: bad type array size in method '...'", "... bad verification type tag
  ...", "... reserved frame type ..." (HotSpot: ClassFormatErrors from its verifier; the tag and the frame type queue
  660's C1);
- an exception table's start_pc, end_pc or handler_pc not at an instruction: a `VerifyError` (4.10.1.5 handlersAreLegal,
  4.10.2.2; not 4.8's), "Illegal exception table start_pc ..." (HotSpot: a ClassFormatError from its verifier; queue
  660's C2); and before them its range (start_pc before end_pc, end_pc at most code_length, handler_pc within the code):
  a `VerifyError` from `scan` too (4.7.3, 4.10.1.5 handlersAreLegal; not 4.8's, 5.3.5), "Illegal exception table range in
  class file NAME" (HotSpot: its parser's ClassFormatError at loading; moved out of BytecodeFile.ae's parse by the ruling on
  queue 660's C2, the own format corpus's `handler-empty` and `handler-past-end`, 10 cases, stated VerifyError since);
- every failure the verifier throws is now a `VerifyError`, so a version 50 class fails over to inference on each of them
  (4.10.1: "in all cases where verification by type checking fails"; queue 660's C3);
- the switches' padding bytes are not checked (6.5 gives them no value; HotSpot refuses nonzero ones before version 51).
But two such checks are HotSpot's (the user's decision of 2026-12-24, about 16:05 UTC, relayed by the coordinator: refused as java 26
does; JVS13 (a) keeps the points above and the 39 mutants):
- a handler of a range that holds an `<init>` is held to the frame after it as well as to the one before it, this still
  uninitialized in the one after a constructor's own (verifier.cpp:1818 and 2478, check_code.c's merge_into_successors; 4.10.1.4 and
  4.10.1.9 have the one before alone);
- a constructor's putfield before super() is of a field the class declares (verifier.cpp:2377, check_code.c:2173; 4.9.2's prose, where
  4.10.1.9 asks that the reference name the class).
The Go build's JDK is not whole. Where its copy of a class has cut the superclass, the verifier's table has java 26's (`CUTS`,
`tools/jdkcuts`); a question that a lacking class of the JDK's packages leaves open is taken for a yes, and verifyMethod gives the
first such (the core says and counts it; the loader goes on without a word: the class's code meets the lacking class when it runs).
An array: Object's clone may be called on it, and by type checking it goes for Cloneable and Serializable alone among interfaces
(by inference for each, as check_code.c). The rows: doc/core/SPEC.md §49.16, `silent-verify-init` and `silent-verify-jdk`.

## 6. Stages

1. **Loading and linking**: jrt's ClassLoader model and `defineClass` family; the parser with its format checks; the
   Klass, its members and reflection data; `Class.describeConstable`. Tests: a REPL harness over the gate executable
   (the Java forms of `Bytecode.ae` interpreted, `.tmp/dev/`) for the parser and the class model; the jrt unit tests.
2. **The interpreter**: the instruction set, invocation, exceptions, monitors, invokedynamic. Tests: class files built by
   `java.lang.classfile` and by javac (jdk26u's, its output committed as test data with its source), run on the REPL
   harness and the built executable against their expected output.
3. **The verifier**: type checking and inference. Tests: the rows' class files, good and bad, and mutants.
4. **The rows**: one build, `bin/java-check --levels interp,compiled --only LIST --judge --partial --record` with the
   controls; the divergence classes updated (`:define-bytes` left, `:classloading` narrowed), REAP and the scores.

## 7. What it does not do

- Class files of the platform's own classes (`java.*` defined by a user loader is refused, as the JVM refuses it).
- `MethodHandle` invocation beyond the bootstraps of §4 (J2G-SPEC §12: no `MethodHandle` machinery).
- Bytecode calling a world method that the program's reachability left out (a compiled program has the methods its
  code reaches, J2G-SPEC §4.1): `NoSuchMethodError`, as a closed world answers.
- JIT, class unloading, CDS, class redefinition (`java.lang.instrument`).

## As built: stages 1-3 (2026-11-22, write-ahead of the rows' build)

- **Where**: `arbace/lang/BytecodeFile.ae` (the parser: the constant pool's 17 tags, the members, the attributes of §3,
  JVMS 4.8's format checks with HotSpot's ClassFormatError texts), `arbace/lang/Bytecode.ae` (the loader and linker:
  `Bytecode.define`, the Klass and its layout, the vtable, publishing to the host, the attributes as jrt's data with W
  records for MethodParameters, `BytecodeAnnotations` (jdk26u's AnnotationParser over the class file's own constant
  pool, jrt's `SetAnnotationSource`), `BytecodeBody` (the method body node), linking on the Klass's `linker`, run by
  `CF$Klass.init`), `arbace/lang/BytecodeCode.ae` (the interpreter: all of JVMS 6.5's instructions, the resolution of
  classes, fields and methods, the bootstraps of §4, lambdas as Klasses made at run time) and
  `arbace/lang/BytecodeVerifier.ae` (type checking and inference by one transfer function per instruction, frames as
  strings, the StackMapTable, the protected check, jsr/ret by the locals a subroutine modifies).
- **jrt** (`go/arbace/jrt/defineclass.ae`, `classloader.ae`, `reflect.ae`, `annotation.ae`, `classdata.ae`): `loadClass`
  by delegation on the loader object (`ClassLoader.self`), `findClass`, the three `defineClass`, `resolveClass`,
  `Unsafe.defineClass`, the defining loaders (`Class.getClassLoader`), `Class.forName(name, init, loader)` through a
  loader that is not a built-in one, the built-in loaders blind to classes defined from bytes; annotations of a class
  defined from bytes by its source, an `ExceptionProxy` member value thrown as AnnotationParser's mismatch, a proxy over
  an `AnnotationInvocationHandler` recognized as an annotation; the W records and `executableParameters` (j2g's
  `getParameters`: jdk26u's `verifyParameters`). `MethodHandles.Lookup.defineClass` (overlay/jdk) defines through
  `Unsafe.defineClass` after jdk26u's PACKAGE and same-package checks.
- **j2g**: `Compiler$CFGo`'s natives `setAnnotationSource` and `setInit` (dyncf.ae); `Class.describeConstable` known to
  the call sites of a compiled program (main.ae) and its ClassDesc rooted; `getParameters` over the W records and
  MalformedParametersException rooted (out.ae).
- **Divergences** (§7, and): NoSuchFieldError, BootstrapMethodError, ClassCircularityError and
  UnsupportedClassVersionError are not in the world: their superclasses (IncompatibleClassChangeError, LinkageError,
  ClassFormatError) stand for them; a class defined from bytes stays in the closed world's registry by name (the latest
  definition), which jrt's own lookups by name read (annotation types, InnerClasses' outer class), while the built-in
  loaders and `findLoadedClass` see it only through its defining loader.
- **Tests**: `bin/bytecode-check` (`make bytecode-check`; test/bytecode): javac's programs (Hello, T2: records, enums,
  sealed types and pattern switches, lambdas and method references, string concatenation, inner and anonymous classes,
  exceptions, finally, synchronized, arrays) and a version 49 class (inference) and GenJsr's jsr/ret class, run against
  the JDK's results; the rows' verifier classes (VerifyStackForExceptionHandlers', VerifyProtectedConstructor's at
  versions 49 and 50, DefaultMethodRegressionTests' I and C); 900 mutants (one byte of a method's code or its
  max_stack or max_locals) of three class files, every verdict HotSpot's (`-Xverify:all`; the record
  test/bytecode/expected.edn, `--record-jdk`), with a negative control. (Since `jvs13-loader-1210` the mutants' verdicts are
  the JVMS's, `test/jvm/bytecode-jvms-verdicts.edn`, HotSpot's beside: §5.) On the REPL (the Java forms interpreted,
  .tmp/dev's harness) before the build: every result the JDK's; GetSimpleNameTest's twelve classes' simple names
  jdk26u's.

## As built: stage 4, the rows' first build (2026-11-23)

Build #2 of java-bytecode-1122 at 65c1bc58c (`bin/arbace-go --build` under the big lock in the build worktree; the
executable's `bin/bytecode-check`: every program, verifier case and mutant as the JDK, the control failing), then
`bin/java-check --levels interp` and `--levels compiled` of the 11 rows' tests and 60 regression tests (class loaders, type
annotations, the class-file tests), saved in `.tmp/res/{interp1,compiled1}`, not recorded (the records are the train's build's,
the user's rule of 2026-11-23):
- compiled: all 11 pass (t04537, t04712-t04715, t04865, t04868, t04870, t07735, t07736, t07737), and t04878, t07643 and t06005
  beside them; no regression.
- interp: 7 of the 11 pass (t04537, t04865, t04868, t04870, t07735-t07737), with t04878 and t07643; t04712-t04715 failed on
  `AnnotationTypeMismatchExceptionProxy.generateException` not translated (jrt's annotation members call it; no Java code of
  the world does), and t04538 (ExceptionHidingLoader) regressed: `Class.forName(name, false, loader)` through a loader whose
  `loadClass` returns null returned null. Fixed after the build (3860d35e1): j2g roots the three ExceptionProxies'
  `generateException`; jrt's forName throws ClassNotFoundException for a null, as HotSpot does.

## As built: JCS51's processors from their class files (2026-11-23, write-ahead of javac's tool build)

The user's decision of 2026-11-23: JCS51's annotation processors (`:diag-processors`, 25 diagnostics rows) are loaded from
their class files through this loader, AbstractProcessor a superclass the defined classes may extend in javac's tool world,
instead of JCS51 (a)'s processors given as sources.
- `overlay/jdk/javac/jdk.compiler/jdk/internal/jrt/javac/FileManager.java`: `getClassLoader(location)` returns a `DirLoader`
  (it returned null, so JavacProcessingEnvironment's NameProcessIterator failed on `loadClass`:
  `proc.processor.cant.instantiate`): a ClassLoader over the location's directories, the system loader its parent, whose
  `findClass` reads `NAME.class` below a directory and defines it by `defineClass` (jrt's, then `arbace.lang.Bytecode.define`),
  as javac's own JavacFileManager's URLClassLoader does. Its forms, `jdk/javac/forms/jdk/internal/jrt/javac/FileManager.ae`,
  read by `bin/repr-java read-jdk --check --no-javac` of the overlay's six files on javac's tool 60886b4973e7 (the other five
  byte for byte the committed forms; the night's `bin/javac-vendor verify` reads them all again).
- j2g: `javax/annotation/processing/AbstractProcessor` on `arbace.j2g.model/class-supers` (its DynSub_C; javac's tool world
  alone, as F6's javax.tools and com.sun.source classes): a processor defined from bytes extends it, and so does
  JavacTestingAbstractProcessor, a class file of the test library; its `processingEnv` is read through the host's
  `superField`, javac calls its `init`, `getSupported*` and `process` through the DynSub's slots.
- Not proved yet: javac's tool (`bin/javac-vendor tool` at the train's gate executable) and the diagnostics level of the 25
  tests (`bin/java-check --levels diagnostics --list`) are the next run.
