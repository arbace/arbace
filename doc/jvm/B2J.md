# b2j: class files lifted to Java forms
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
b2j is the JVM class-file crop's lifter (doc/classes/CLASSFILE-CROP-SURVEY.md §8.2, JV8; queue task 634): each class file becomes
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
one Java form (doc/classes/SPEC.md), each method's bytecode a body whose control flow is explicit, with no structuring
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
heuristics, and the lifted classes run in the Java forms' interpreter (`arbace.classes.interp`). It is the third way a class
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
file runs, beside the executable's loader (`bin/jvmi`, `arbace.lang.Bytecode`) and JV5's decompiled Java: the same class files,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
the same executable, the same rules for status and output. Its namespaces are crop paths (`bin/lib/version.bash`'s
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`arbace_crop_paths`, `arbace/jvm/*`): evaluated from the checkout on the executable under test, embedded by none, in no key.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `arbace/jvm/b2j.ae` (`arbace.jvm.b2j`): the API, the class path, the closure, the run, the command.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `arbace/jvm/b2j/klass.ae`: the class (flags, fields, constant values, methods, records) and the nests.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `arbace/jvm/b2j/code.ae`: the method body (the blocks, the kinds' dataflow, each instruction, invokedynamic and dynamic
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  constants).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `arbace/jvm/b2j/types.ae`: descriptors, names, the kinds, the refusal.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `arbace/jvm/b2j/attrs.ae`: the attributes reflection reads (Signature, InnerClasses, EnclosingMethod, Record, Exceptions,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  MethodParameters, the RUNTIME annotations, annotation defaults), as the data jrt decodes for an interpreted class.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `arbace/jvm/b2j/rt.ae`: `arbace.jvm.b2j.Rt` and `arbace.jvm.b2j.Loader`, Java forms: the bootstraps whose semantics are not
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  one form (SwitchBootstraps'), the linkage errors at an instruction (`link`, `need`), invokeinterface's receiver check
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`iface`), and the class loader that lifts on demand (§6).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `bin/b2j`: `lift`, `run`, `units`.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 1. The API (fixed for the judge track)
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
All in `arbace.jvm.b2j`, on the executable under test (`ARBACE_PATH` the checkout). Two ways to define lifted classes: lazily
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
through b2j's loader (what `bin/b2j run` does), or eagerly, a closure lifted and defined as one compilation.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| function | what |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
|---|---|
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(loader cp & {:keys [child-first]})` | an `arbace.jvm.b2j.Loader` over class path cp (a `:`-separated string or a seq of entries, directories and jars), parent the system class loader: each class lifted and defined when first loaded (§6) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(run-main cp main args & {:keys [child-first]})` | jtreg's rules (`arbace.jvm.run/run-main`'s: an uncaught exception status 1 with the launcher's line, another thread's 97, a main that does not load 126) over the lazy loader; exits; a class refused where the run needs it: its line on stderr, status 3 |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(init-ns cp ns pre & {:keys [child-first]})` | the frozen jar's namespaces as `arbace.jvm.run/init-ns` judges them: NS's (after PRE's) `__init` class through the lazy loader; one line `jvmi: init NS: N public vars, F fns, K from the class files` (K: the public fns whose class b2j's loader defined), exit 0 when K > 0 (or the file defines no fn), else 1; `failed: ...` exit 1; a refusal exit 3. A namespace's `load`ed parts and the namespaces it requires that the executable lacks come from the class path (§6.4) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(verify! l n)` | class n (internal name) of loader l through the executable's own loader and verifier (`arbace.lang.Bytecode`'s define and link): its `VerifyError`, `ClassFormatError` or own `NoClassDefFoundError` thrown, anything else left to b2j; the lazy loader calls it before lifting each class |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(lift-class ^bytes b)` | the class file's Java form: a `defclass` form, its member classes not nested, or `{:refused KIND :class C :method M :why S}` (C the internal name, M `nameDESC` or nil) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(lift-symbolic c)` | the same from `arbace.repr.jvm.symbolic/lift`'s form: `{:form F :info I :data D}` or the refusal map |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(path-bytes cp)` | a reader of class path cp: `(f "a/b/C")` the bytes of `a/b/C.class`, nil when absent |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(path-classes cp)` | every class's internal name in cp |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(lift-closure find roots)` | the classes of reader `find` that roots (internal names) need, lifted: `{name {:form :info :data} or refusal}`, over every class name each mentions (descriptors and dotted strings too); each lifted knowing the others (`code/*peers*`) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(define-lifted lifted)` | `lift-closure`'s classes, none refused, defined in the interpreter as one compilation: `{internal-name Class}` |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(define-path cp roots)` | both: `{:classes {name Class} :refused [refusal ...]}`; nothing is defined when one class is refused |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `(invoke-static cls name args & {:keys [types]})` | a lifted class's (a Class or a name define-path defined) static method by reflection, its parameter types args' classes unless `:types`; returns the result (an exception the method throws arrives as `InvocationTargetException`) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
The command, `bin/b2j` (the executable `B2J_EXE`, else `JVMI_EXE`, else `ARBACE_HOST_EXE`):
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
```
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
bin/b2j lift [-o DIR] PATH...                                   the forms, one a class on stdout; with -o a file a top-level class (below)
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
bin/b2j run [--child-first] [-cp CP] [-DNAME=VALUE]... MAIN [ARG...]
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
bin/b2j run [--child-first] [-cp CP] --init NS [PRE...]
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
bin/b2j units [NAME...]                                         the unit cases (§10)
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
```
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
A class the run needs that b2j refuses: stderr's one line `b2j: refused KIND CLASS[.METHOD]: WHY` (CLASS dotted, METHOD
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`nameDESC`), status 3 (no other status of the run is 3: jtreg's are 0, 1, 97 and the launcher's 126). Under an address-space
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
cap (`ulimit -v`, `bin/lib/limit.bash`'s) `bin/b2j` sets `GOMEMLIMIT` to what the cap leaves the heap (§9). `B2J_TRACE=1`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
traces each load, `B2J_HEAP=1` the live heap after each.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
### The forms on disk
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`bin/b2j lift -o DIR` writes what j2g reads (the AOT route, `bin/jvmi aot-b2j`): a directory's or a jar's classes, lifted
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
together, one file a top-level class, `DIR/p/q/C.ae`, the classes of its nest nested in it as member classes (the Java forms'
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
private access is the nest's, by the top-level class: an enum constant's body calling its enum's private constructor), and a
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
named package's file begins with `(in-ns 'p.q)`. Without the in-ns j2g's world takes a file as the unnamed package's (its
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`unnamed-package`) and declares `p/q/C` under the binary name `p.q.C`: every reference to it unresolved and, a root of the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
program, j2g dying with "root class not found" (2026-12-10, the batch's proof of aot-b2j). A member class is named by its binary
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
name's suffix after its nearest lifted enclosing class whose suffix reads back as a symbol (`EnumsRecords$Op$1` the member
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`Op$1` of `EnumsRecords`: `1`, printed, reads as a number, `1Local` not at all); an anonymous or local class of a top-level
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
class (`Main$1`, `Main$1Local`) keeps a top-level form of its own (`klass/assemble-printable`), with the option `:nest-host`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
of its class file's `NestHost` (doc/classes/SPEC.md §4.1; until 2026-12-11 none, its private access to its nestmates then
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
refused by j2g's analysis: the AOT route's t06103, t06392). What the interpreter's host gives a lifted class after its
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
definition (below: Enums, What reflection reads) the forms for j2g state (`klass/for-j2g`): an enum `^{:enum :as-written}`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
(an enum to j2g's registration, `Class.isEnum` and its constants from `$VALUES`, none of `^:enum`'s derived members), the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
class file's reflected attributes its `:class-data` (`b2j.attrs`' data, j2g's registration's in place of the data it derives:
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
a nested class's `InnerClasses` flags `Class.getModifiers`', not the forms' `^:static`). The AOT lift asks no `canExtend`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
(`*compiled*`): a world superclass the interpreter cannot extend (its dyn adapters') j2g compiles as repr/java's subclasses.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 2. The method body
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
Every method with code is lifted the same way; nothing recognizes javac's shapes (§8.2's "no structuring heuristics").
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
```clojure
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
(let [^:mutable ^int pc 0  ^:mutable ^int l1_i a1  ^:mutable ^Object s0_a nil ...]
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (loop []
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
    (try
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
      (loop []
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
        (switch pc
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
          0 (do ... (set! pc 3))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
          1 (do ... (if c (set! pc 4) (set! pc 2)))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
          ...
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
          (throw (InternalError. "b2j: no block")))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
        (recur))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
      (catch Throwable b2j$ex
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
        (switch pc
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
          (1 2) (if (instance? java.io.IOException b2j$ex) (do (set! s0_a b2j$ex) (set! pc 7)) (throw b2j$ex))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
          (throw b2j$ex))))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
    (recur)))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
```
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Blocks.** A block starts at the first instruction, every branch target, every handler, every exception range's start and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  end, after every jump, return and throw, and in a constructor after each constructor call. So each block lies wholly inside
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  or outside each range, and the block number in `pc` names the handlers of the instruction that raised. The census
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (doc/jvm/B2J-CENSUS.md, on branch jv8-census) found about half the ranges starting inside a block: they are split.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Variables.** A local is a variable per slot and kind (`l3_i`, `l3_a`, ...), an operand stack slot one per depth and kind
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`s0_d`), a temporary `tN_K`: the kinds `i` (int, and boolean, byte, char, short), `j`, `f`, `d`, `a` (every reference,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  held as `Object`, cast at each use to the type the use's descriptor names) and `r` (a return address). Only the variables
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  a method uses are declared. Parameters are `aN` (N the slot), copied into their locals.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Kinds by dataflow, not frames.** The kinds at each block's entry come from an abstract interpretation to a
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  fixpoint, repr/jvm's (arbace.repr.jvm.infer, SPEC.md §7.7; JVMS 4.10.2.2's, reduced to the kinds above: two references of two
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  classes join to a reference of a class not known, anything else that differs to unusable), so `StackMapTable` is not read and a version-49 class without frames (jsr/ret) lifts as any other. A reference's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  static type is tracked only to choose among `baload` and `bastore`'s two array types and `arraylength`'s; where it is not
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  known the choice is made at run time (`instance? boolean/1`, `Array/getLength`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **The stack.** Within a block an entry is an expression: a constant or a local's variable stays one until a store to that
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  local (then it is kept in a temporary first); every other instruction's value goes into its depth's variable at once, so
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  evaluation order and the instruction that raises are the bytecode's. At a block's end the entries are left in their
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  depths' variables (a parallel assignment through temporaries); every block starts from them. The census: 15,985 merge
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  points of the frozen jar have a non-empty stack, up to depth 39; nothing special is needed.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Folding.** A value computed into its depth's variable and consumed by the next consumer, with nothing emitted between and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  no other entry reading the variable, is taken back into the consumer's form (`fold`): `(set! s0_a (RT/keyword nil k))
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (set! C/const__4 (cast Keyword s0_a))` becomes `(set! C/const__4 (cast Keyword (RT/keyword nil k)))`. The consumers are
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  those whose one form evaluates each operand once, in stack order, before anything of their own: the invocations
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`invokestatic`, `invokevirtual`, `invokeinterface`: receiver and arguments), the field stores and loads, the array loads and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  stores, the arithmetic and conversions, the local stores, the returns, `athrow`, the conditional branches and the switches;
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  never `dup` and its kin, the compares that read an
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  operand twice, or a site the world lacks (its operands are still evaluated before the error). The order of evaluation and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the instruction that raises are the bytecode's; the lifted forms are smaller (the frozen jar's `arbace/classes/emit__init`,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  10,743 bytes of code: 35,647 form nodes before, 27,575 after; `emit$fn__20819`: 20,774 to 17,914), and so is the body the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  interpreter builds.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  A popped value left in its variable stays reachable, where the JVM's popped operand is not: folding the branches matters
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  there too (java t05534, `HashMapCloneLeak`: `while (wr.get() != null)` allocates until the weak referent is collected; with
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `.get`'s value in `s0_a` across the loop it never was, the run out of memory at 1.1 GB; folded into the `if`, 1.98 s, status
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  0). A value consumed by a consumer that does not fold still stays in its variable until the variable is written again (§11).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Exceptions** (§8.2): one `try` around the dispatch; its `catch` switches on the block that raised to its handlers in the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  table's order (`instance?` of each type, a catch-all last), the exception in `s0_a`, `pc` the handler's block; else rethrows.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Monitors** (jvm-left-1223): structured locking as HotSpot enforces it (JVMS 2.11.10 allows it; the fixture monitor-held, java
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  26's answers). A method with a `monitorenter` or `monitorexit` keeps the monitors its frame holds (`Rt$Held`, the variable
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `b2j$held`): a `monitorexit` of a monitor the frame does not hold throws `IllegalMonitorStateException` and leaves it locked;
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  a return, its value computed, throws it when the frame holds one, at the return instruction, so the method's own handlers
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  over it see it; an exception that leaves the frame with one held is replaced by it; the held ones are released as the frame
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  goes. A synchronized method's own monitor is the forms' method's and stands in the first of the frame's slots: its code may exit
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  it, a later `monitorenter`, of any object, then takes the slot, and the method's end exits what the slot holds, refused when it is
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  empty. When the slot holds another object at the end, the method's own monitor is entered again for the forms' method to exit, where
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the JVM has it free: a thread that holds it for ever then holds up the end. A method
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  without monitor instructions is lifted as before. A monitor entered or exited before the constructor call is refused
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`:ctor`: the forms' `super` cannot be inside a `try`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **jsr/ret:** `jsr` pushes the number of the block after it (kind `r`); `ret` sets `pc` from its local. The return block's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  entry state is the state before the `jsr` joined with the locals at the `ret`s.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Returns:** `(return x)` narrowed by the descriptor (a boolean's low bit, `unchecked-byte` and the like: JVMS 2.11.8 and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  6.5 ireturn); `<clinit>` is a `static-initializer`, which may not `return`: its body is `(label :b2j ...)` and returns
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  are `(break :b2j)`.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 3. Constructors
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
The JVM allows any code before a constructor's `invokespecial` of `this`'s or the superclass's `<init>`; the forms want
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`(super. args)` or `(this. args)` as a statement of the body. b2j lifts the blocks up to that call (the prologue) before it,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
straight when it is one block, else as a `(label :b2jp (loop [] (switch pc ...)))` left by `break` at the call, then
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`(super. ...)`, then the rest. Refused (`:ctor`): no call or more than one call of `this`'s constructor, a prologue block
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
reached again after the call, a handler covering the prologue. The census: 4 constructors of the frozen jar branch before
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
the call. A `new` object not yet initialized is no variable: it is a marker on the stack and in the locals (`[:U i]`), and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
its `<init>` call becomes `(C. args)` into a temporary that replaces every copy of the marker.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 4. The class
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- One `defclass` a class file: its flags (a member class's access from its `InnerClasses` entry), superclass, interfaces,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `PermittedSubclasses` (`^:sealed`, `:permits`: from version 61 on, the direct subtypes), its fields with their flags and a static field's `ConstantValue`, its methods with
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  their flags and `Exceptions` (`:throws`), varargs (`&`), records (`^:record` with the `Record` attribute's components, the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  fields, accessors and methods all written, so the forms derive nothing).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Nests.** The forms' private access is the nest's, by the top-level `defclass` (env/accessible?): a class whose outer
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  class (`InnerClasses`, else `EnclosingMethod`) is lifted with it becomes a member `defclass` of it, named by its binary
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  name's suffix (an anonymous class `1`, a local one `1Local`), always `^:static` in the forms (an inner class's outer instance
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  is the explicit `this$0` field the class file has); its modifiers as reflection reads them are its `InnerClasses` flags (`b2j.attrs`,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  below). After the definition the class's enclosing class and simple name are set
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  from `InnerClasses` (`""` for an anonymous class), as the interpreter does for its own member classes.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Enums.** A class file's enum is lifted as a class extending `java.lang.Enum` with its fields and methods as written
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`^:enum` would derive `$VALUES`, `values`, `valueOf` and the constructor's name and ordinal parameters again). After the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  definition it is made an enum by the interpreter's host (`setEnum`: `Class.isEnum`, `Enum.valueOf`'s constants by its
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `values()`), as the loader does for an enum class file.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Names.** A field or method named a Java keyword or a name the forms give a meaning (`this`, `super`, `const`, `default`,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  ...: `types/reserved`) is renamed `NAME$b2j`, declaration and references alike; a method named `lambda$...` is renamed
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `b2j$lambda$...` (the forms' own lambdas take javac's names). Reflection sees the new names.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Synthetic methods** are lifted without `ACC_SYNTHETIC`: the forms' method lookup leaves synthetic methods out (a source
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  cannot name them, env's member-methods), and a lifted body calls javac's (`lambda$`, `access$`, `$values`). Reflection's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `isSynthetic` is false for them. Fields and classes keep the flag.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **What reflection reads** (`b2j.attrs`): the class file's `Signature`, `InnerClasses`, `EnclosingMethod`, `Record`,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `Exceptions`, `MethodParameters`, RUNTIME-visible annotations of the class, its members and parameters and an annotation
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  type's defaults, given to jrt as the data it decodes for an interpreted class (the format `arbace.classes.annot` writes for
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the forms' own classes): generic types, annotations, parameter names, enclosing methods and record components as the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  loader's class of the same file answers them; the classes they name are loaded with the class. An annotation of a visible
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  attribute whose type is not RUNTIME-retained is left out, as jdk26u's AnnotationParser leaves it (the type's class file when
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the class path has it, else reflection; A10c, doc/core/SPEC.md §49.9).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **invokespecial on another receiver** (javac's `access$001(o)` for `Outer.super.m()` before nestmates): a private method of
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the class itself is called on the cast receiver (the method resolved is the one selected, JVMS 6.5); a superclass's or a
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  superinterface's method becomes the receiver's call of a private helper `b2j$super$N` the class gains, whose body is the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  forms' `super` call (`I/super` for an interface): invokespecial selects from the current class's superclass (ACC_SUPER),
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  as `super` does. The class's own method that a subclass may override (jvm-left-1223; no javac writes it: a private method
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  or `invokevirtual` instead), on `this` too, is called by a private copy `b2j$own$N` of it the class gains, as the forms call
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  an overridable method by the receiver's class.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 5. invokedynamic and dynamic constants
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
By the semantics of the bootstraps the loader resolves (arbace.lang.BytecodeCode's resolveIndy and ldcOther), each site as
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
forms; any other bootstrap is refused (`:indy`, `:condy`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| bootstrap | lifted as |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
|---|---|
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `StringConcatFactory.makeConcatWithConstants`, `makeConcat` | `(java-str ...)`, the recipe's constants as text, each argument by its descriptor |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `LambdaMetafactory.metafactory`, `altMetafactory` | `(let [c0 captured ...] (lambda FI ^R [^P p0 ...] call))`, the implementation called by its kind (static, virtual, interface, special, `new`; a special one of another class than the site's, `WrongMethodTypeException` at the call, `Rt/special`: the handle's receiver is the site's class, jvm-left-1223), LambdaMetafactory's conversions (boxing, unboxing, widening, casts); altMetafactory's marker interfaces and `Serializable` as an intersection type |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `ObjectMethods.bootstrap` | `toString`, `hashCode`, `equals` written out (ObjectMethods' rules: `Simple[a=1, b=2]`, `31 * h + hash`, `Float.compare`/`Double.compare`, `Objects.equals`) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `SwitchBootstraps.typeSwitch`, `enumSwitch` | `arbace.jvm.b2j.Rt/typeSwitch`, `enumSwitch` (the loader's switchIndex; a primitive class label by JEP 455's exactness) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `arbace/lang/KeywordInvokeSite.bootstrap` (the frozen jar) | `(RT/get x (RT/keyword ns name))` |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `arbace/lang/ReflectorCallSite.bootstrap` (the frozen jar) | `Reflector`'s call of the site's kind, as the loader's reflectorSite |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| condy `ConstantBootstraps.nullConstant`, `primitiveClass`, `enumConstant`, `getStaticFinal` | `nil`, `Integer/TYPE`, the constant's field, the field |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| condy `ConstantBootstraps.invoke` (queue 641) | `(Rt/condy C "KEY" (lambda Supplier [] call))`: the handle's method called with the other static arguments as `invokeWithArguments` converts them (`Rt/widen`, `Rt/check`; a variable arity method's trailing ones in an array), its value as the constant's type; resolved once per class and constant, the value or the `LinkageError` kept (JVMS 5.4.3), anything else the bootstrap throws in a `BootstrapMethodError`; a wrong count, a static argument that is no handle, a class or method the world lacks thrown at resolution (`Rt/fail`); a field's handle (kinds 1-4) or a handle among the arguments refused (`:condy`); an `EnumDesc` label matched by `Rt/typeSwitch` (the loader's rule) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 6. Loading
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`arbace.jvm.b2j.Loader` (rt.ae, a Java form) is a `ClassLoader` whose `findClass` calls b2j's definer (`define-on-demand`):
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
a class is lifted and defined when the loader is first asked for it (JVMS 5.3), as the executable's own loader
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
(`arbace.jvm.run.Loader`, `bin/jvmi`'s) defines a class file, so a run loads what it touches and no more. Its finder is a
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`run.Loader` over the same class path (the bytes, the verifier).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **The application class loader** (`app-loader`, `b2j run` without `--child-first`). As the class files' run gives its class
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  path to the application loader (`arbace.jvm.run/system-loader`, JV4), b2j's run does: `java.class.path` set, each entry
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  appended by `AppClassLoader.appendToClassPathForInstrumentation`, and the same definer registered with
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `AppClassLoader.setClassPathDefiner` (jrt's `jdk.internal.jrt.AppClassDefiner`, jvm-apploader-1211 `f143ae130`): jrt's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `appLoad` asks it, under the name's loading lock, for a class its class path holds (null: `ClassNotFoundException`, never
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the bytes), so the lifted classes are the application loader's, `getSystemClassLoader`'s answer and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `ModuleLayer.boot().findLoader`'s of an application module (jls/ModuleLayers). Its finder then lives in the loader's state,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  its parent the platform loader (never the application loader, whose class path classes are the definer's). An executable
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  without the hook (either method absent): `java.system.class.loader` names `arbace.jvm.b2j.Loader`, as before.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Which classes are its own** (`own?`): `ClassLoader.loadClass`'s rule, the parent first, then the class path; child first
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`--child-first`, the frozen jar's runs) every class the path has but those of `java.` and `arbace.lang.` the world has
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (the loader's rule: `arbace/lang/DynamicClassLoader` of the jar, which the executable lacks, is the path's).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **One nest a load.** A class is lifted with its nest (the classes nested in its outermost class, one `defclass` of members:
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  §4), its supertypes loaded through the loader first (JVMS 5.3.5), the element classes of the arrays it names loaded, and the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  class path's other classes it names entered as declarations only (`siblings`: the forms' analyzer resolves them; their
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  bodies come with their own load). A body that names a class is built on its first call (the interpreter's pending
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  builders), and b2j loads the classes the body names first; a name asked while a compilation is analyzed (`*defining*`) or
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  while its class loads answers nil, never a nested lift.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Verified first.** Each class of the nest goes through `verify!` before it is lifted: the executable's loader defines and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  links it (JVMS 4.10, 5.4.1), so a class the JVM rejects fails with the JVM's `VerifyError` or `ClassFormatError` where it
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  is loaded, b2j's own refusals never standing in for them; only the class's own rejection counts (a class the verifier
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  loads that the executable cannot define, `arbace/asm/ClassTooLargeException`'s `AbstractMethodError`, is the executable's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  limit, not this class's error).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Class.forName** (A10c, doc/core/SPEC.md §49.9). `forName(name)` is lifted as `forName(name, true, the caller's loader)`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (jdk26u's Class.forName), and both forms call `Rt/forName`: the given loader's class, else, when that loader is the caller's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  own, the class of the loader b2j lifts with (RT.baseLoader), so a class of the class path that no class names before (a
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  name made at run time) is lifted and defined then. On an executable without the class path definer a lifted class answers
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  getClassLoader with the application loader, whose registry holds the classes defined so far alone.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Names.** A file that holds another class than its name says: HotSpot's `NoClassDefFoundError` `B/B (wrong name: B49)`,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  before its supertypes are resolved. A class the path lacks never reaches the definer (`ClassNotFoundException`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **The lifter's world** (`in-world`). The lifter, the forms' analyzer and interpreter are the executable's namespaces,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  called through their vars. A lifted namespace rebinds those vars (the frozen jar's `arbace.core` and `arbace.core.protocols`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  set the roots of `arbace.core`'s vars to its lifted fns, and a var's meta before its macro flag), whose classes the lifter
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  would then need in order to define the classes they need: `arbace.core.protocols` overflowed the stack, `arbace.core`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  found `pc` unresolved. While the lifter runs, each var the executable had when the loader was made takes back its root and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  meta (`snapshot-world!`), and the program's are put back after (a var set meanwhile keeps its new root), as the JVM's class
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  loading is the VM's own. `in-world` is written in interop alone: `arbace.core`'s vars may be the program's when it starts.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Defining loader.** A namespace's classes (its fns and `__init`) answer `Class.getClassLoader` with b2j's loader
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`CFGo/setDefiningLoader`): the `ns` macro's `with-loading-context` binds `Compiler/LOADER` to its loading fn's loader,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  and the namespace's requires load through it. Other classes stay in jrt's registry: stage 0's jrt finds an array class by
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  name (`Class.forName("[LC;")`, an `__init`'s constants) only there.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **§6.4 The namespace's parts** (`init-ns`, `jvm-load`). The executable's `RT.load` reads sources alone (the `.ae`, `.clj`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  or `.cljc` it embeds or `ARBACE_PATH` holds), the JVM's the class path's `PATH__init.class`. `init-ns` puts the JVM's rule
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  in `arbace.core/load` for the run: a part a namespace loads by a relative path (`arbace.pprint`'s `(load
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  "pprint/cl_format")`) is the class path's when it holds it; a namespace required (an absolute path) is the executable's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  when it has its source, else the class path's (`arbace.classes.boot` requires `arbace.classes.shape`, which the executable
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  does not embed). So `arbace.pprint` counts 17 of its 17 fns from the class files, where `bin/jvmi`'s rule (the executable's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `RT.load`) gave 0.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 7. What the world lacks
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
The JVM resolves a class or a member when the instruction that names it first runs (JVMS 5.4.3); the forms' analyzer when the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
class is defined. b2j lifts each site whose class or member neither the classes lifted with it (`code/*peers*`: the class
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
path's, through the loader) nor the world has to the JVM's error, thrown where the instruction runs:
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Members** (`has-member?`): a method, constructor or field none of the class, its supertypes and the world declares
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (reflection's, then env's class infos, which hold the protected members jrt's reflection leaves out:
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `Observable.setChanged`, `ByteArrayOutputStream.buf`) is `(Rt/link "NoSuchMethodError" msg)` or `"NoSuchFieldError"`, the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  JVM's message; its operands are still evaluated first, its result a zero never reached.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Classes** (`missing-class`): `new`, `checkcast`, `instanceof`, `anewarray`, `multianewarray`, `ldc` of a class and the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  owner of a field or method instruction naming a class neither the class path nor the world has: `NoClassDefFoundError`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  naming it (HotSpot's internal name, `Rt/link`); `checkcast` and `instanceof` of null resolve nothing (HotSpot's interpreter
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  tests null first). A handler's catch type that is missing throws the error when the handler is chosen.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Descriptors.** A missing class in a field's, a method's or a local's type is never named: its variables and members are
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  typed `Object` (`types/*absent?*`), and a missing class is dropped from `throws` and `permits` (reflection's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `getPermittedSubclasses` omits a class it cannot load, as HotSpot's).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Unloadable classes** (`unloadable`): a class whose supertype nowhere exists (`missing-super`) cannot be loaded: its load
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  is the JVM's `NoClassDefFoundError` naming that supertype, and the classes that name it lift it as missing (that error at
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  their instructions). A class of the path whose world superclass the forms cannot extend (`.canExtend` false: the build's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `IndexOutOfBoundsException`, `ForkJoinPool`) is `:refused`: the instructions that name it load it (`Rt/need`), so its
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  refusal (`world`) comes where the JVM would load it, and a run that never reaches one runs (the frozen jar's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `arbace/asm/ClassTooLargeException`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 8. Refusals
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
A refusal is `{:refused KIND :class C :method M :why S}`; a class is lifted whole or refused (one refused method refuses it).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| kind | what |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
|---|---|
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:format` | the class file does not decode (arbace.repr.jvm.full) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:module` | a `module-info` class |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:world` | a superclass of the world the Java forms cannot extend, or a superclass or interface in neither the class path nor the world (the eager path; the lazy loader throws the JVM's `NoClassDefFoundError`, §7) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:verify` | b2j's own dataflow finds what the verifier rejects (the operand stack past max_stack, jsr in a class with frames); the lazy loader's `verify!` throws the JVM's `VerifyError` first |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:indy`, `:condy` | a bootstrap method the loader does not resolve, or a switch label of one; `ConstantBootstraps.invoke` of a field's handle or with a handle among its arguments |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:sealed` | a sealed class on an executable whose runtime cannot record it (stage 0 since before JBS54): its `Class.isSealed` would answer false. At the definition alone: `bin/b2j lift`'s forms are sealed on every host |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:invokespecial` | `invokespecial` of a method on another receiver than `this` that the class neither declares private nor inherits (§4) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:ctor` | a constructor's prologue the forms cannot hold (§3) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:uninit` | an uninitialized object used other than by its `<init>`, `putfield` before the call and copies |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:stack-height`, `:stack-kinds`, `:kinds` | two paths reach a block with stacks the JVM's verifier would refuse |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:falls-off` | the code falls off its end |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:locals`, `:stack`, `:descriptor`, `:labels`, `:opcode`, `:newarray`, `:ldc`, `:empty`, `:dataflow` | malformed code the verifier refuses |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `:internal` | anything else (an exception of b2j itself or of the forms' analysis), with its message |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 9. Memory and speed
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
Every number from a run on stage 0 (`/root/arbace-mac/.tmp/worktrees/q620/target/seed/arm64/arbace`, arm64, 8 cores), the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
frozen v4 jar of the pack, 2026-12-09.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **The heap's budget.** Stage 0 is an 803 MB file; at start its `VmSize` is 2.2 GB and its live heap about 530 MB. Under
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `bin/jvmi`'s `ulimit -v` of 3 GiB the mapping and the Go runtime's reservations leave the heap about 1.1 GB before `mmap`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  fails (`runtime: out of memory: cannot allocate 4194304-byte block (1097990144 in use)`, `arbace.core`), whatever
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `GOMEMLIMIT` says: at 2304 MiB the collector never works near the real limit. `bin/b2j` sets `GOMEMLIMIT` to the cap less
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the executable's size less 1300 MiB (1006 MiB under 3 GiB with stage 0), so the collector runs before the address space
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  ends. The address space the heap reaches is never given back, so under a cap it also sets `GOGC` to 50 (unless
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  set): java's t04911 (`BitLengthOverflow`, a 138 MB array) ran out at 963 MB in use with `GOGC` 100 and passes with 50 (1.70
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  s and status 2, then 2.01 s, 788 MB peak RSS, status 0; `bin/jvmi` 0.69 s, 877 MB); `arbace.core` under the cap with it 68.1 s
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  and 1.09 GB peak RSS (alone but for `bin/b2j units`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **What a lifted class holds.** The interpreter keeps each class's compilation with it (`Klass.info`'s `:compile-set`) and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  each method's analyzed body in its declaration's state (`:bodies`) after `build-method!` read it. A synthetic method of
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  20,000 statements: 171 MB live, 79 MB once its analyzed body is dropped. b2j drops a method's analyzed body once it is built
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`release-built!`, `release-on-build!`): `arbace.classes.emit`'s live heap after its last load 920 MB before, 880 MB after
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`B2J_HEAP=1`). Folding (§2) makes the bodies smaller still.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **The largest methods.** `arbace/classes/emit$fn__20819` (the census's 375 blocks, 126 slots): 6,027 bytes of code, lifted
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  in about 1.0 s to 17,914 form nodes, `invokeStatic` 563 variables (20,774 nodes before folding); defining it adds 12 MB to
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  the live heap. `arbace/classes/emit__init`: 10,743 bytes, 1.4 s, 27,575 nodes, its `load` 267 variables. The heap of
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `arbace.classes.emit`'s run grows by 200 MB over its 130 loads (731 MB after its `__init` to 920 MB), no load more than 74
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  MB (`arbace.asm.ClassReader`, 31 methods).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Under the judge's cap** (`ulimit -v 3145728`, `GOMEMLIMIT=2304MiB` given, `bin/b2j` lowering it): the frozen jar's 50 namespaces, `--child-first --init NS` each without PRE, three at a time (a sweep of
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `bin/b2j run` at 465fe3ef7, ended 20:28:44 UTC): 46 exit 0, each with its fns from the class files; `arbace.core` 112 s and 1.23 GB peak
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  RSS; again with `GOGC` 50, beside a sweep of the java corpus, ended 20:39:21 UTC: the same 46, `arbace.core` 92.6 s and 1.14 GB (722 public vars, 672 fns, 593 from the class files), `arbace.classes.analyze` 47.5 s and 1.14 GB, `arbace.classes.emit`
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  and `arbace.spec.alpha` about 25 s and 1.1 GB; the four others are `ModuleLayer.boot`, which the Go build lacks
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`arbace.inspector`, `arbace.java.browse-ui`, `arbace.xml`: the class files' run fails the same way) and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `arbace.classes.native` (§11). The same sweep one step before (the analyzed bodies dropped and `GOMEMLIMIT` lowered, no folding,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  no §6.4): 38 of 50, seven of the others a part or a required namespace the executable lacks, `arbace.core` out of memory at 85
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  s. Before both, `arbace.classes.emit`, `analyze` and `arbace.spec.alpha` out of memory at 1.08 to 1.14
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  GB in use, run alone.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **In one process.** The T2 program defined again and again in one process keeps about 7.8 MB a definition (heap 532 MB to
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  1,155 MB over 80); its lift alone 0.3 MB. What keeps it is outside b2j's paths: env's `reflect-cache` keyed by `Class`, jrt's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `dynamicClasses` (every class the interpreter defines, held strongly).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **Speed.** A program's start: `Hello` 0.74 s by `bin/jvmi`, 1.88 s by `bin/b2j` (b2j's namespaces evaluated from the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  checkout, then the lift); the jls programs alike (`Numbers` 0.74 and 1.94 s, `Lambdas` 0.76 and 1.90 s). Running: a loop of
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  30,000,000 static calls with an int multiply and add (`.tmp/b2j/bench/Bench.ae`, JVM forms): 4.81 s by `bin/jvmi`, 5.86 s by
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `bin/b2j`, so about 4.1 and 4.0 s past the start: the forms' interpreter runs the lifted loop as fast as the executable's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  bytecode interpreter runs the class file. The frozen namespaces cost the lift: `arbace.set` 0.77 s by `bin/jvmi`, 3.66 s by
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `bin/b2j`; `arbace.classes.types` 0.67 and 5.15 s. Lifting alone: `arbace/asm/ClassReader` (7,879 bytes of code) 0.4 s,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `arbace/classes/emit__init` (10,743) 1.4 s.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 10. The unit cases
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
`bin/b2j units` (`test/jvm/b2j/units.ae`, `units.bash`): the cases `test/jvm/b2j/cases/NAME.ae` (JVM forms assembled by
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
repr/jvm) run both ways on the same executable, by its loader (`arbace.jvm.run`, `bin/jvmi run`'s) and lifted by b2j, status,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
stdout and stderr equal (the stack frames set aside); where the loader departs from the JVMS, `NAME.jvms.edn` states the JVMS's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
run, which b2j's is judged against. The fixtures track's `test/jvm/fixtures/b2j/` against `expected.edn` (the JVMS's; a fixture
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
the JVMS rejects passes when b2j's run throws the rejection or refuses `verify`; one whose bootstrap the loader does not resolve
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
is REFUSED, classed, not a failure; where the lifted forms keep less than the class file and the spec allows their run, the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
fixture's `:b2j-differs` states it and b2j's run is judged against it when it misses the plain expectation, a run that meets
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
the plain one passing with a request to drop the key: line-numbers, §11). The negative controls: each case's lifted run judged against the next case's loader run
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
must fail. Every class is also lifted twice in the one process, the two texts equal: a name taken from the runtime's counter
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
(an unknown invokedynamic's `mt` and `cs`, until det-order-1224) would move with whatever was lifted before.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
It runs first in the gate's step `jvmi-b2j` (`--full`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| case | covers |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
|---|---|
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| arith | every arithmetic, logic, shift, compare and conversion opcode of int, long, float, double at the edges |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| arrays | newarray of each type, anewarray, multianewarray, every load and store, arraylength, the array exceptions |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| arrayrecv | an array creation as the receiver of Object's methods (`new T[n].getClass()`, `equals`): the forms' analyzer kept the creation's own type (jls-jb5-1211) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| cat2 | dup2, dup2_x1, dup2_x2, pop2, swap over longs and doubles mixed with category-1 values |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| condy | ConstantBootstraps' nullConstant, primitiveClass, enumConstant, getStaticFinal; ldc of array classes; condy-invoke and condy-unknown: ConstantBootstraps.invoke (queue 641) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| ctors | a prologue that branches before `super(...)`, a field stored before it, `this(...)`, a `new` whose arguments branch |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| exit | `System.exit` with a pending finally |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| finally | javac 1.5's try shapes, nested handlers, rethrow, return through finally, synchronized blocks entered and left by exceptions |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| jsr | jsr/ret: javac 1.4's finally from the normal path, a catch and the catch-all, two call sites with values beneath |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| link | members the world lacks: NoSuchMethodError, NoSuchFieldError at the instruction |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| nest | nestmates' private access, an anonymous class capturing, the names reflection gives |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| records | a record (ObjectMethods), an enum in javac's shape, lambdas (LambdaMetafactory), string concatenation, a type switch |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| refl | what reflection reads: annotations and defaults, generic signatures, Exceptions, MethodParameters |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| statics | `<clinit>` order, ConstantValue, interfaces' static fields, abstract methods, invokeinterface |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| uncaught | an exception with a cause escaping main: status 1, the launcher's lines |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
The run at the head (stage 0, `B2J_JOBS=3`, queue 641): 14 of 14 cases pass both ways; 23 of 25 fixtures pass, 1 pending (indy-arbace:
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
its expectation predates the loader's `KeywordInvokeSite`), 1 refused, classed (indy-unknown: its own bootstrap), none fails; 13 of
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
13 controls fail as they must.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 11. Divergences from the class file's run
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- Every member class is `static` in the forms; `Modifier`s read by reflection are the `InnerClasses` flags (§4).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- Synthetic methods are not synthetic (§4); renamed members (§4).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- A stack trace's file is made from the class's name (`Attr.java`), not the `SourceFile` attribute's, which the loader gives since
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  jvm-left-1223 (the fixture class-attributes, its `:b2j-differs`; the loader's half owed at a build).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- A namespace's parts come from the class path in `init-ns` (§6.4), where `bin/jvmi` takes the executable's.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- Classes other than a namespace's answer `Class.getClassLoader` with the application loader (§6).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- Sealed classes (jvm-left-1223; the fixture sealed, **owed at a build**: no executable of 2026-12-23 shows it whole). The
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  loader reads `PermittedSubclasses` from version 61 on and gives jrt the names (`Class.isSealed`, `getPermittedSubclasses`),
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  and a class a sealed supertype does not permit is the JVM's `IncompatibleClassChangeError` at its load; b2j takes that error
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  from the loader (`verify!`). The executables before it answer `isSealed` false for every class the loader defines, in silence. b2j
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  refuses a sealed class where the runtime cannot record it (stage 0; §8, `:sealed`). A sealed class's permitted subclasses are
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  loaded with it, where the JVM loads them at `getPermittedSubclasses`: one that b2j refuses ends the run there.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- The nest and the member classes by reflection (jvm-left-1223; the fixture nests, its `:b2j-differs`): the lifted nest is one
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `defclass` with member classes, so `getNestMembers` and `getDeclaredClasses` answer by name, not in the attributes' order (their
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  Javadoc gives none), a class file's below version 55 has a nest too (`getNestHost` its outermost class; the JVM reads the nest
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  attributes from version 55 on), and a member class `InnerClasses` names that no file has is left out, where the JVM throws
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `NoClassDefFoundError`. A class whose `NestHost`'s class does not name it is its own host in both.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- An operand popped by an instruction that does not fold it (§2) stays in its stack variable until that is written again:
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  reachable, where the JVM's popped operand is not (a weak reference's referent kept so is never cleared).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- A frame's line (jv-loader-1220; **ruled by the user**, 2026-12-21, decision 95 (a): recorded as the fixture's
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `:b2j-differs`): the lifted forms carry no `LineNumberTable`, so a stack trace's frame of a lifted method has no line
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`StackTraceElement.getLineNumber` negative, as its specification allows when the line is unavailable), where the loader
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  gives the table's line of the frame's pc (the fixture line-numbers: its `:b2j-differs`). Carrying the table into the forms'
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  line (the call nodes' `Node.line`) would close it: item 308, after the tag.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- `arbace.classes.native` of the frozen jar cannot be initialized: the namespace is the one b2j runs on (the forms'
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  interpreter's), whose alias `compiler` names `arbace.classes.interp`, and the jar's `ns` form aliases it again
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (`IllegalStateException: Alias compiler already exists`).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 12. The hard points and how they were settled
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| point | settled |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
|---|---|
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| unstructured control flow, exception ranges inside blocks | one `pc` loop over a `switch`, blocks split at every range boundary, one `try` whose `catch` dispatches on `pc` (§2) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| typed locals and stack without frames | repr/jvm's dataflow (arbace.repr.jvm.infer) to a fixpoint over the kinds; a variable per slot, depth and kind (§2) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| jsr/ret | return addresses are block numbers in `r` variables; the return block joins the states (§2) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| code before `super(...)` | the prologue lifted before the call as straight code or its own labelled loop; refused `:ctor` when the forms cannot hold it (§3) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| uninitialized objects | markers, never variables, replaced by the `new` object at its `<init>` (§3) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| private access across a nest | the nest lifted as one `defclass` of members (§4) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| `invokespecial` of a superclass's method on another receiver | a private helper with the `super` call (§4) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| indy and condy | each bootstrap the loader resolves written out as forms (§5); the others refused, classed |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| resolution at the instruction vs at definition | sites the world lacks lifted to the JVM's error at the instruction; missing classes typed `Object` (§7) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| the verifier's rejections | the executable's own verifier first, its error where the class loads (§6) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| whole-program lifting | the lazy loader: one nest a load, bodies built at their first call (§6) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| the lifter running on the vars the program rebinds | `in-world` (§6) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| the namespace's parts and the loading context | `jvm-load`, the defining loader (§6) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
| memory under the cap | analyzed bodies dropped, folding, `GOMEMLIMIT` from the cap (§9) |
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
## 13. Decisions of jvm-left-1223, not ruled
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
Each is built as recommended; the user has ruled none.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |

| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **JVL-1. A frame that ends with monitors held.** (a) Structured locking as HotSpot has it: the monitors released, an
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `IllegalMonitorStateException`, in the loader and in b2j (§2, "Monitors"); (b) as before, the monitor kept and the return
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  normal, which JVMS 2.11.10 permits. Evidence: java 26's answers in the seventeen arms of the fixture monitor-held. Recommended and
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  built: (a), so that a program sees one behaviour on the JVM and here.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **JVL-2. A method handle of kind 7 and `invokespecial` of the class's own overridable method.** (a) The JVM's rule at the call
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  (a receiver that is no instance of the caller's class is a `WrongMethodTypeException`; the class's own method by a private copy,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  `b2j$own$N`, §4, §5); (b) refused by name. Evidence: the fixture lambda-special's ten arms on java 26. Recommended and built: (a).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **JVL-3. The nest by reflection.** (a) The loader answers from `NestHost`, `NestMembers` and `InnerClasses` as the JVM; b2j,
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  whose nest is one `defclass`, differs where §11 says; (b) b2j's lift keeps the attributes beside the forms and jrt reads them.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  Recommended and built: (a); (b) if a program is found that reads the order.
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
- **JVL-4. A sealed class on stage 0.** (a) Refused by name (§8, `:sealed`), so that no `isSealed` is false in silence; (b)
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  defined unsealed, `isSealed` false there, as the loader's own class answers there. (b) was built first and withdrawn at the
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
  review. Recommended and built: (a).
| `finals` | final fields, one static, assigned in an ordinary method by a class file of version 50 (the JVM allows it before 53): `^:jvm/writes-finals` on the class, without which the forms' analysis refuses it (doc/classes/SPEC.md §5.14) |
